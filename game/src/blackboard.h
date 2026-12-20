// ---- Overview (plain English) ----
// Declares Blackboard: the teaching board that shows one of 16 words and teaches it to the creatures that
// see or hear it. The player can type a new word into it.
//
// Creatures.exe (Creatures 1) blackboard (reconstruction): a CompoundObject that shows one of 16 words (OBV0 picks it)
// in a text box drawn into part 0's image; creatures learn the word's id when it tells them, and the keyboard can type
// a new word into it. Members are in src/blackboard.cpp; the DECLARE_SERIAL members are written out.
#pragma once
#include "compoundobject.h"

#pragma pack(push, 1)
// Blackboard: see blackboard.cpp.
class Blackboard : public CompoundObject {  // 0x232 bytes, vtable 0x00433a30, CRuntimeClass 0x004390b8
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();        // 0x0040ae50
    static const CRuntimeClass classBlackboard;      // 0x004390b8 (its _GetBaseClass, 0x0040aec0, returns RUNTIME_CLASS(CompoundObject))
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, 0x0040aef0

    char m_words[16][11];  // +0x13c up to 10 characters each
    // The vocabulary word id that each of the 16 words teaches.
    int m_wordIds[16];     // +0x1ec
    BYTE m_background;     // +0x22c the text box colour
    BYTE m_colour1;        // +0x22d the text colours
    BYTE m_colour2;        // +0x22e
    BYTE m_textX;          // +0x22f the text box position in part 0's image
    BYTE m_textY;          // +0x230
    BYTE m_editing;        // +0x231 the keyboard types into the shown word

    Blackboard();  // 0x00410750
    Blackboard(int fileId, int index, int count, BYTE background, BYTE colour1, BYTE colour2, BYTE textX,
               BYTE textY);  // 0x00410830
    // no destructor of its own: the scalar deleting destructor 0x004107c0 (vtable +0x04) only runs ~CompoundObject
    virtual void Serialize(CArchive& ar);  // 0x0040bc70, vtable +0x08
    virtual void Update();                 // +0xa4 0x00410b80 stops editing when it goes off screen
    virtual void SetText(char* text);      // +0xa8 0x00410b00 the keyboard's Return: keeps the word, stops editing
    virtual void Say(char* text);          // +0xac 0x00410b30 the keyboard's text so far
    void Init();                         // 0x00410700
    void Draw(BOOL withText);            // 0x004108e0 clears the text box (and draws the word), then redraws
    void TellCreatures(BOOL withBubble); // 0x00410a30 message 7 to the creatures that see it (and a bubble) or hear it
    int GetWordId();                     // 0x00410a90 the id of the shown word
    void SetEditing(BOOL editing);       // 0x00410aa0 takes the keyboard (clearing the word) or gives it back
};
#pragma pack(pop)
// Helper functions from other files used by the blackboard (keyboard focus and messages).
// not reconstructed yet (placeholders)
void PostMessageToCreaturesInEarshot(Object* from, int type, int param1, int param2, int delay);  // 0x00407200 to each creature (not from) that CanHear(from) (src/messages.cpp)
void PushKey(char key);     // 0x00412130 (keyboard.cpp) puts a typed character into the 16-byte keyboard ring buffer (0x0043c118, head 0x004391a8, tail 0x004391ac)
void ResetKeyboardFocus();  // 0x00412190 (keyboard.cpp) gives the keyboard back to the hand (focus g_pointerTool, 0x18, 0x2f)
VALIDATE_OFFSET(Blackboard, m_words, 0x13c);
VALIDATE_OFFSET(Blackboard, m_wordIds, 0x1ec);
VALIDATE_OFFSET(Blackboard, m_background, 0x22c);
VALIDATE_OFFSET(Blackboard, m_editing, 0x231);
VALIDATE_SIZE(Blackboard, 0x232);
