# Unit GC: CAOS engine, object hierarchy, bubbles / blackboards / scenery / rooms, messages, keyboard, hand

## Summary

- **macro.cpp / macro.h / scriptentry.cpp**: the CAOS interpreter. Every object behaviour is an event script kept in a 600-entry dictionary (g_scripts), keyed by family/genus/species/event. `Macro::Fire` picks the best match (exact, then any species, then any genus) and starts a `Macro`, one running script with its own instruction pointer, a 20-word stack, VAR0-9 and the OWNR/FROM/TARG/_IT_/EXEC registers. Up to 320 macros run "in parallel": each tick every macro runs until a command that takes time. Tokens are 4 characters plus a separator, read as one little-endian int (so cases are spelled backwards). The same class answers DDE requests from the kit applets (`ExecuteToBuffer`, the DDE: commands).
- **macroholder.cpp/.h**: wraps a Macro for DDE requests in one of 5 modes (run, run-to-buffer, ask the brain, two no-ops).
- **object.cpp/.h**: `Object`, the base of everything in the world: classifier, movement status and limits, gallery, OBV0-2, timer, controlled sound with distance-based volume and pan, kill/deferred delete, the global object list.
- **simpleobject.cpp/.h, compoundobject.cpp/.h**: a one-sprite object (toys, food) with activation states, click behaviour sets (BHVR), and pick-up/drop by creatures or the hand; a multi-sprite object (machines) with hotspots and per-function hotspot tables.
- **vehicle.cpp/.h, lift.cpp/.h, callbutton.cpp**: moving compound objects with a cabin for passengers, 8.8 fixed-point movement and bump detection (room limits or the ground profile); the lift serves call-button requests between up to 8 floors.
- **bubble.cpp, blackboard.cpp/.h, scenery.cpp/.h, room.cpp**: speech bubbles that follow their speaker and time out; the teaching blackboard (16 words, OBV0 selects one, keyboard editing); decorative scenery kept out of g_objects; the empty Room constructor.
- **message.cpp, messages.cpp**: the 40-slot message ring plus 40 delayed slots, the stimulus ring, purge-on-delete, and the "to every creature that sees / hears / touches" helpers.
- **keyboard.cpp, pointertool.cpp**: the world timer (90 ms), the 16-byte key ring and the keyboard-focus object; the hand (PointerTool): following the mouse, its inverted pick-up/drop messages, speech (typing bubble, spoken bubble, toolbar history) and its click scripts (events 50-54).

## New findings

| ID | Kind | File:function | Severity | Description |
|---|---|---|---|---|
| R-GC-01 | QUIRK | macro.cpp:RunAll | low | A macro that finishes during its turn removes itself and the list shifts, so the next macro is skipped that tick. |
| R-GC-02 | BUG | macro.cpp:Fire | low | If 320 macros are already running, the new event macro is never added or deleted: a memory leak. |
| R-GC-03 | BUG | macro.cpp:SetScript | low | The "ends with endm" test reads up to 3 bytes before the buffer for scripts of 1-3 characters. |
| R-GC-04 | BUG | macro.cpp:ReadString | medium | No length limit: a long [string] overflows the caller's stack buffer (32-256 bytes); a missing ']' runs on through memory. |
| R-GC-05 | BUG | macro.cpp:BlackboardCommand | medium | TARG is not checked to be a Blackboard (or non-NULL). |
| R-GC-06 | BUG | macro.cpp:BlackboardCommand | medium | BBD: WORD has no index check (16 words), and copies up to 99 characters into an 11-byte slot. |
| R-GC-07 | QUIRK | macro.cpp:SyntaxError | medium | Says "will be aborted", but only an unknown command kills the macro. Errors in sub-commands and rvalues/lvalues let the script carry on. |
| R-GC-08 | BUG | macro.cpp:SetVariable / ReadValue | low | The VARn/OBVn digit is not checked, so any byte indexes m_vars/m_objectVars. SetVariable's OBVn does not check that TARG is non-NULL. |
| R-GC-09 | QUIRK | macro.cpp:SetVariable | low | WINH/WINW clamp oddly: 1199 is kept as it is but 1200 becomes 1184 (the same for the width). |
| R-GC-10 | BUG | macro.cpp:SystemCommand / ReadValue | low | The SYS: GRND / GRND column is not range-checked (read and write). |
| R-GC-11 | BUG | macro.cpp:SystemCommand | low | SYS: WPOS passes right/bottom to MoveWindow as width/height, so the window is too big when left/top is not 0. |
| R-GC-12 | QUIRK | macro.cpp:SystemCommand | low | SYS: ABRT is the same as QUIT. |
| R-GC-13 | BUG | macro.cpp:DdeCommand | medium | No DDE reply checks the 0x1000-byte output buffer (GETB OVVD, SCRP, several replies). |
| R-GC-14 | QUIRK | macro.cpp:DdeCommand (GETB CTIM) | low | Labelled minutes:seconds but it is actually hours:minutes (600 ticks = 1 game minute). Only the second field is zero-padded, and the length is +2 instead of +1. |
| R-GC-15 | BUG | macro.cpp:DdeCommand (LOBE) | medium | Writes 5 bytes per lobe + 2 but reports count*4+1. The reply is truncated and the NUL terminator lands inside the data. |
| R-GC-16 | QUIRK | macro.cpp:ReadValue | low | The number parser accepts any char >= '0' (letters) as a digit. |
| R-GC-17 | BUG | macro.cpp:ReadValue (TOUC) | medium | Neither object is checked for NULL, so it crashes (caught) on a 0 argument. |
| R-GC-18 | BUG | macro.cpp:ReadValue (GEND) | low | Reads OWNR as a Creature with no type or NULL check. |
| R-GC-19 | BUG | macro.cpp:ReadValue (ROOM) | low | A negative room index is not rejected. |
| R-GC-20 | BUG | macro.cpp:ReadValue (CHEM, DRIV) | low | The chemical/drive index is not range-checked. |
| R-GC-21 | BUG | macro.cpp:Run (SNDV) | low | Reads uninitialised stack bytes when the sound name is shorter than 3 characters. |
| R-GC-22 | BUG | macro.cpp:Run (PLDS) | medium | When TARG is invisible, the sound-name token is not skipped and is then executed as a command. |
| R-GC-23 | BUG | macro.cpp:Run (GSUB/LOOP/REPS/ENUM/RETN) | medium | The 20-entry stack is never bounds-checked (overflow and underflow). |
| R-GC-24 | BUG | macro.cpp:Run (GSUB) | medium | A missing SUBR label makes the scan run off the end of the script. |
| R-GC-25 | QUIRK | macro.cpp:Run (DOIF/ELSE) | low | The skip scans byte by byte (it matches inside strings or names) with no end-of-script check. |
| R-GC-26 | QUIRK | macro.cpp:Run (DBUG) | low | DBUG discards its text but turns on "never yield" mode (like INST) for the rest of the run. |
| R-GC-27 | QUIRK | macro.cpp:Run (CHEM) | low | Only the low byte of the amount is added: negative amounts fill the chemical instead of reducing it. No NULL check on TARG. |
| R-GC-28 | QUIRK | macro.cpp:Run (ENUM/NEXT) | low | Creating or killing objects inside the loop shifts g_objects, so objects are skipped or repeated. |
| R-GC-29 | QUIRK | macro.cpp:Run (ENUM) | low | With no match, it skips to the first "next" byte sequence, which breaks nested ENUMs. |
| R-GC-30 | BUG | macro.cpp:Run (ROOM) | medium | The room index is not range-checked at all when writing a room. |
| R-GC-31 | QUIRK | macro.cpp:Run (SCRX) | low | Unlike SCRP it does not end the macro; it only yields for the tick. |
| R-GC-32 | BUG | macro.cpp:Run (WAIT) | low | WAIT 0 (or a negative value) never finishes (the counter goes below 0). |
| R-GC-33 | QUIRK | macro.cpp:Run (INST) | medium | There is no way back to normal mode. Waiting commands (OVER, APPR, TOUC, POSE) inside INST spin forever and the game freezes. |
| R-GC-34 | QUIRK | macro.cpp:Run (RNDV/LCTY) | low | high = low-1 gives a modulo by 0; a smaller high gives results outside the range. |
| R-GC-35 | BUG | macro.cpp:Run (default, VRSN) | high | Kill() deletes even non-event macros. The DDE macros (DdeConversation / CMacroHolder) are then used after free and later double-deleted after one bad command. |
| R-GC-36 | BUG | macro.cpp:ScriptException | low | portion[48] is never initialised (strncpy without a terminator), so a stray character can appear in the message box. |
| R-GC-37 | QUIRK | macroholder.cpp:AskBrain | low | TARG is not checked to be a creature, and the int result is compared with NULL. |
| R-GC-38 | QUIRK | object.cpp:~Object | low | The sound handle is passed as StopSound's "fade" flag. |
| R-GC-39 | QUIRK | object.cpp:Initialise (and SimpleObject::Initialise) | low | Initialising any object clears g_freeObject (the edit object). |
| R-GC-40 | BUG | object.cpp:RecalcLimits | low | Statuses 3/4 dereference m_carrier without a check (it is NULL after ForgetReferences). |
| R-GC-41 | BUG | simpleobject.cpp:GetActivePose | low | m_value22 (ACTV, any byte) indexes the 3-byte action table. |
| R-GC-42 | BUG | simpleobject.cpp:SetStatePoses | low | The BHVR set index is not range-checked (there are 5 sets). |
| R-GC-43 | BUG | compoundobject.cpp:Serialize | low | The part count from the file is trusted (more than 10 overflows m_parts). |
| R-GC-44 | BUG | compoundobject.cpp:AddPart | low | No index check, and replacing a part leaks the old sprite (which also stays on screen). |
| R-GC-45 | QUIRK | compoundobject.cpp:MoveByAndRedraw / MoveToAndRedraw | low | Only part 0's area is repainted, so other parts can leave trails. |
| R-GC-46 | BUG | compoundobject.cpp:SetAnimation...SetBasePose | medium | PART n for a part that does not exist calls through a NULL sprite. |
| R-GC-47 | BUG | vehicle.cpp:GetDropPlane | low | Assumes part 1 exists; a one-part vehicle crashes when something is dropped in. |
| R-GC-48 | QUIRK | vehicle.cpp:UpdateSound | medium | It stops only when the bump flags change, so a vehicle restarted into the same wall or ground drives through it. |
| R-GC-49 | BUG | lift.cpp:AddFloor | medium | No NULL check on RoomAt and no 8-floor limit (a 9th floor overwrites m_floorCount). |
| R-GC-50 | BUG | lift.cpp:UpdateSound | low | The "reached the floor" band test can be jumped over at non-integer downward speeds, so the lift misses its floor. |
| R-GC-51 | BUG | lift.cpp:UpdateSound (also CallButton) | medium | Lift and CallButton do not report their pointers to each other in References / ForgetReferences, so a deleted button or lift is used after free. |
| R-GC-52 | QUIRK | lift.cpp:HandleActivate2 | low | Going down sets state 1, not 2. |
| R-GC-53 | BUG | lift.cpp:ServeNextCall | medium | Only slots 0-3 are scanned but AddCall uses 8, so calls in slots 4-7 are never served (the button stays lit). |
| R-GC-54 | QUIRK | lift.cpp:ServeNextCall | low | A call for the current floor takes the "down" branch, so the lift starts and stops at once. |
| R-GC-55 | BUG | callbutton.cpp:CallButton | low | g_lastLift may be NULL (a button built before any lift), so Initialise crashes. |
| R-GC-56 | BUG | bubble.cpp:Kill | medium | Deletes immediately, skipping the reference wait (TARG, PointerTool::m_bubble left dangling). The object after it in the per-tick pass is skipped. |
| R-GC-57 | QUIRK | bubble.cpp:ChangeText | low | Centring uses the width of the full text, not the cut one, so long text is drawn too far left. |
| R-GC-58 | BUG | blackboard.cpp:Draw / Say / SetEditing / TellCreatures / GetWordId | medium | OBV0 indexes the 16 words unchecked. Long words overflow Draw's 16-byte buffer. |
| R-GC-59 | QUIRK | messages.cpp:PopMessage | low | The delayed slot is freed before its message is handled, so a delayed post during handling can overwrite it. |
| R-GC-60 | BUG | messages.cpp:PurgeMessages / PurgeStimuli | medium | If the head is at slot 0 and everything is purged, the tail becomes ring+40 and PopMessage delivers a bogus entry (g_delayedMessages[0]). |
| R-GC-61 | QUIRK | messages.cpp:PostMessageToTouchingCreatures | low | IntersectRect ignores the world's horizontal wrap. |
| R-GC-62 | BUG | messages.cpp:StimulateCreature | low | A negative stimulus index is not rejected, and there is no NULL check on the creature. |
| R-GC-63 | BUG | keyboard.cpp:HandleKeyboard | medium | g_keyboardFocus is never checked: it is NULL at start and dangles when the focus object (a blackboard) is deleted. |
| R-GC-64 | QUIRK | keyboard.cpp:HandleKeyboard | low | The pound sign in s_punctuation can never be typed (as a signed char it fails the < ' ' test). |
| R-GC-65 | QUIRK | pointertool.cpp:Say | low | Creates an empty bubble when the first key is rejected. |
| R-GC-66 | BUG | pointertool.cpp:SetTextNoHistory | medium | No length limit: the toolbar's speak button passes up to 127 characters into the 25-byte m_text. |
| R-GC-67 | QUIRK | pointertool.cpp:FindObjectAtHotspot | low | Picks the first object in the list rather than the front-most one; ignores the horizontal wrap. |

## Pre-existing tags and comments that were wrong or needed explaining

- `simpleobject.h` `m_statePoses` ("the pose for each activation state") and `g_statePoseSets`: in practice these bytes are the click **action** (the message a click sends: 0 activate 1, 1 activate 2, 2 deactivate, 0xff none) for each state, as `GetActivePose` / `HandlePointerClicks` show. I added a NOTE next to the member and a plain-English description of the 5 BHVR sets.
- `macro.h`: `m_loopCount` / `m_loopStart` are not loop state. They cache the last GSUB label and its position. I added a note.
- `macro.cpp` DDE GETB CTIM, existing comment "the age as minutes:seconds": with 600 ticks per game minute this shows hours:minutes (R-GC-14).
- `macro.cpp` DDE LOBE, existing comment "(length count * 4 + 1)": correctly describes the code, but the code writes 5 bytes per lobe. That is now flagged as R-GC-15.
- `object.h` `m_value3f` / `m_value43`: undocumented. They are the timer rate (TICK, 0 = off) and its countdown. I added a comment.
- `object.h` PointerTool HandlePickup / HandleDrop: for the hand these messages have inverted meanings (4 = hand empty again, 5 = hand now holding something). I explained this in pointertool.cpp.
- The `Censor` comment is accurate. I added that "f**k" is really accepted as a synonym of MATE by Run.

codegen unchanged (objects): game
