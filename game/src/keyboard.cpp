// ---- Overview (plain English) ----
// Keyboard input and the world timer. Typed characters are stored in a small ring buffer as they arrive from
// Windows, and handed out one per tick to the "keyboard focus" object: normally the hand, which shows the text
// in a speech bubble and says it to the creatures when Return is pressed (this is how the player teaches
// words); while a blackboard is being edited, the text goes to the blackboard instead. The focus decides the
// maximum length and which kinds of characters are allowed.
//
// Creatures.exe (Creatures 1) the world timer, the keyboard ring buffer and the typed text of the keyboard-focus object
// (reconstruction). Declarations: src/display.h. Free functions only.
#include <windows.h>
#include "display.h"
#include "blackboard.h"
#include "sfcdoc.h"

// RE_HOOK(StartWorldTimer, 0x00412090)
// RE_HOOK(StopWorldTimer, 0x004120b0)
// RE_HOOK(HasKey, 0x004120d0)
// RE_HOOK(PopKey, 0x004120f0)
// RE_HOOK(PushKey, 0x00412130)
// RE_HOOK(SetKeyboardFocus, 0x00412160)
// RE_HOOK(ResetKeyboardFocus, 0x00412190)
// RE_HOOK(HandleKeyboard, 0x004121c0)

// The ring holds at most 15 characters (head == tail means empty).
char g_keyBuffer[16];             // 0x0043c118 typed characters (ring)
char* g_keyHead = g_keyBuffer;    // 0x004391a8 where the next key goes
char* g_keyTail = g_keyBuffer;    // 0x004391ac the next key to read
Object* g_keyboardFocus;          // 0x0043c128 the object the typed text goes to
// Maximum length of the typed text (24 for the hand: what fits in a speech bubble) and how many characters
// have been typed so far.
int g_keyboardMaxLength = 0x18;   // 0x004391a0
int g_keyboardLength;             // 0x0043919c
BYTE g_keyboardAllowed = 0x2f;    // 0x004391a4 1 letters, 2 space, 4 '?', 8 '!', 0x10 punctuation, 0x20 digits
char g_keyboardText[96];          // 0x0043c1b0
static const char s_digits[] = "0123456789";                                              // 0x004391cc
static const char s_punctuation[] = "?!.,:/\\\x9c$%&*";                                   // 0x004391d8
static const char s_letters[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";  // 0x004391e8

// Starts the game's heartbeat: a Windows timer (id 1) every 90 ms, i.e. about 11 game ticks per second.
// 0x00412090
void StartWorldTimer()
{
    if (g_mainFrame != NULL) {
        SetTimer(g_mainFrame->m_hWnd, 1, 90, NULL);
    }
}

// Stops the game's heartbeat (used while a message box is shown, so the world does not run on behind it).
// 0x004120b0
void StopWorldTimer()
{
    if (g_mainFrame != NULL)
        KillTimer(g_mainFrame->m_hWnd, 1);
}

// TRUE if a typed character is waiting.
// 0x004120d0
BOOL HasKey()
{
    return g_keyTail != g_keyHead;
}

// Takes the oldest typed character from the ring (0 if empty).
// 0x004120f0
int PopKey()
{
    if (g_keyTail == g_keyHead)
        return 0;

    char key = *g_keyTail++;
    if (g_keyTail >= g_keyBuffer + 16)
        g_keyTail = g_keyBuffer;
    return key;
}

// Stores a typed character in the ring; it is dropped if the ring is full.
// 0x00412130
void PushKey(char key)
{
    char* next = g_keyHead + 1;
    if (next >= g_keyBuffer + 16)
        next = g_keyBuffer;
    if (next == g_keyTail)
        return;
    *g_keyHead = key;
    g_keyHead = next;
}

// Sends the typed text to another object (e.g. a blackboard being edited), with its own length limit and set of
// allowed characters, starting from an empty text.
// 0x00412160
void SetKeyboardFocus(Object* object, int maxLength, BYTE allowed)
{
    g_keyboardFocus = object;
    g_keyboardMaxLength = maxLength;
    g_keyboardLength = 0;
    g_keyboardText[0] = 0;
    g_keyboardAllowed = allowed;
}

// Gives the keyboard back to the hand: up to 24 characters, letters, space, '?', '!' and digits allowed.
// 0x00412190
void ResetKeyboardFocus()
{
    g_keyboardMaxLength = 0x18;
    g_keyboardAllowed = 0x2f;
    g_keyboardFocus = (Object*)g_pointerTool;
    g_keyboardLength = 0;
    g_keyboardText[0] = 0;
}

// Called every tick: handles one typed character. Return sends the finished text to the focus object (SetText);
// Backspace removes the last character; an allowed character is appended. After any key the text so far is
// shown through the focus object's Say.
// 0x004121c0
void HandleKeyboard()
{
    if (!HasKey()) {
        return;
    }

    char key = (char)PopKey();

    if (key == '\r') {
        // REVIEW-BUG R-GC-63: g_keyboardFocus is never checked. It is NULL until the first ResetKeyboardFocus,
        // and nothing resets it when the focus object is deleted (e.g. a blackboard killed while being edited),
        // so a key press then calls through a NULL or dangling pointer.
        g_keyboardFocus->SetText(g_keyboardText);
        g_keyboardLength = 0;
        g_keyboardText[0] = 0;
        return;
    }

    if (key == '\b' && g_keyboardLength != 0) {
        g_keyboardLength--;
    } else {
        // Only plain characters from ' ' to 'z' are accepted, so '{', '|', '}', '~' and accented characters never are.
        // REVIEW-QUIRK R-GC-64: the pound sign (0x9c) in s_punctuation can never be typed: as a signed char it is
        // negative, so the "key < ' '" test rejects it first.
        if (key < ' ' || key > 'z' || g_keyboardLength >= g_keyboardMaxLength ||
            !(((g_keyboardAllowed & 1) && _mbschr((const unsigned char*)s_letters, key)) ||
              ((g_keyboardAllowed & 2) && key == ' ') ||
              ((g_keyboardAllowed & 4) && key == '?') ||
              ((g_keyboardAllowed & 8) && key == '!') ||
              ((g_keyboardAllowed & 0x10) && _mbschr((const unsigned char*)s_punctuation, key)) ||
              ((g_keyboardAllowed & 0x20) && _mbschr((const unsigned char*)s_digits, key)))) {
            g_keyboardFocus->Say(g_keyboardText);
            return;
        }
        g_keyboardText[g_keyboardLength] = key;
        g_keyboardLength++;
    }

    g_keyboardText[g_keyboardLength] = 0;
    g_keyboardFocus->Say(g_keyboardText);
}
