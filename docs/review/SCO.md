# SCO: Score Kit (kits/scorekit/src)

## Summary
Score Kit ("Score Kit.exe", German title "Leistungs-Set") is a small MFC applet that shows the world's score.
The game starts it through OLE ("Score.OLE", applet slot 8, registry entry "Tool8"). Its main window is a modeless
property sheet (CPropSheet / CScoreSheet) with a cover tab (Score.bmp) and the score tab (CScorePage).
The sheet connects back to the game's "SFC.OLE" object and runs short CAOS scripts in a mode-1 macro holder:
"inst,dde: putv scor 0,...,dde: putv scor 4,endm" returns the five CScore counters as "hatched|laid|died|alive|popsum|",
and "dde: putv hour,endm" / "dde: putv mins,endm" return the game clock (total hours, minutes 0..59). Replies are
parsed with a digits-only number reader. The page draws four 4-digit boards, a total (laid * 256 + population sum,
capped at 99999, the same as the game's status bar), a clock with a blinking indicator, and a 700-pixel bar graph
(up to 20 bars per counter). It refreshes every 50 seconds and whenever the game's CScore::Notify sends event 1/4.
Pause events (2/9), keyboard activation (auto-pause) and minimizing pause the page; the looping tune "kitp" is
stopped / restarted on game pause. Closing sends "inst,app: quit <slot>,endm". Shared helper classes (CDIB, CDIBPal,
CDIBStatic, CSprite, CPhasedSprite, CRegistryHandler, SoundManager, CWeightFont) are this kit's own copies.
Checked against the game's data files: AllNumbers.spr and Time.spr store their header twice (the page reads one
copy itself, SerializeFrames the other); Score.spr has it once.

## New findings
| ID | Kind (BUG/QUIRK) | File:function | Severity (high/medium/low) | Plain-English description |
|---|---|---|---|---|
| R-SCO-01 | QUIRK | scorepage.cpp:OnCreate | low | A 16-pixel bold font is created but never used. |
| R-SCO-02 | BUG | scorepage.cpp:OnDestroy | medium | m_timer, m_blinkBits, m_digitBits are only set late in OnInitDialog; if a picture or sprite file is missing, OnDestroy kills a random timer and deletes random pointers (possible crash on close). |
| R-SCO-03 | BUG | scorepage.cpp:CreatePictures | low | The 1 KB colour table leaks when any picture fails to be created. |
| R-SCO-04 | QUIRK | scorepage.cpp:CreatePictures | low | CDIBStatic keeps a pointer to the colour table that is freed right after; dangling but unused. All pictures share control id 0x474. |
| R-SCO-05 | QUIRK | scorepage.cpp:UpdateScores | low | Digits-only parsing: a negative counter ("-1|") parses as 0 and shifts all following values; on a failed first request m_scores[0..3] are uninitialised. |
| R-SCO-06 | QUIRK | scorepage.cpp:UpdateScores | low | If the HOUR/MINS request fails, the function returns before the graph, total and clock are shown and before m_old[3] is updated. |
| R-SCO-07 | QUIRK | scorepage.cpp:InitScrollBar | low | Scroll range is 0..700 instead of 0..700 minus the visible width; positions near the end scroll past the graph. |
| R-SCO-08 | BUG | scorepage.cpp:LoadPalette | medium | Returns -1 (treated as success) when the registry key cannot be opened, so the graph is built from an uninitialised colour table. |
| R-SCO-09 | BUG | scorepage.cpp:LoadPalette | low | 96-byte path buffer; a Palette Directory of 85+ characters overflows the stack when "palette.dta" is appended. |
| R-SCO-10 | QUIRK | scorepage.cpp:LoadDigitSprites | low | The pixel block size is taken from the file and frames are read into it unchecked. |
| R-SCO-11 | QUIRK | scorepage.cpp:OnHScroll | low | Page clicks move only 10 pixels like the arrows; thumb dragging (SB_THUMBTRACK) is ignored. |
| R-SCO-12 | QUIRK | propsheet.cpp:Init | low | m_timerId and m_skipSubject are never initialised before use. |
| R-SCO-13 | BUG | propsheet.cpp:OnDestroy | low | Kills timer m_timerId, but the timer was started with the pre-increment value: wrong id (harmless, window is going away). |
| R-SCO-14 | BUG | propsheet.cpp:OnInitDialog/OnTimer | low | SetTimer(m_timerId++) with an uninitialised id; OnTimer compares with the incremented value, so SoundManager::Update is never called (no queue, fades or slot cleanup; unnoticed because only looping music is used). |
| R-SCO-15 | QUIRK | propsheet.cpp:InitMacro | low | If destroying the old holder fails, no new holder is created and 0 is returned. |
| R-SCO-16 | BUG | propsheet.cpp:LoadScript | low | strcpy into the 4 KB buffer with no length check, and crashes if m_buffer is NULL (OpenLink failed). |
| R-SCO-17 | QUIRK | propsheet.cpp:OnEvent2 | low | Event 6 (new creature) re-queries the subject even though Score Kit skips that query; may pop up "There is no subject". |
| R-SCO-18 | BUG | propsheet.cpp:OnEvent2 | medium | Game pause while minimized does not stop the music, but resume after restore starts a second copy of the looping tune and loses the first handle (cannot be stopped). Pause flags are toggled, not set. |
| R-SCO-19 | QUIRK | propsheet.cpp:WindowProc | low | WM_CONTEXTMENU tested twice; merely moving the mouse ends the auto-pause. |
| R-SCO-20 | QUIRK | scoresheet.cpp:OnSize | low | m_pagePaused is toggled by every pause source; e.g. auto-pause then minimize un-pauses the page; any resize resumes it. |
| R-SCO-21 | QUIRK | toolole.cpp:Communicate | low | No NULL check on m_sheet; after a failed OpenLink, score events still reach a never-created score page. |
| R-SCO-22 | QUIRK | weightfont.cpp:Create | low | Weight index not range-checked (only caller passes 4). |
| R-SCO-23 | QUIRK | dib.cpp:Load | low | Ignores bfOffBits and assumes a 40-byte header plus 256 colours; other .bmp layouts load shifted. |
| R-SCO-24 | QUIRK | dib.cpp:Load | low | Failure paths leave the object half-built (header allocated, pixels gone). |
| R-SCO-25 | QUIRK | dib.cpp:Fill | low | Leftover-byte loop starts at 0 and never runs (dead code). |
| R-SCO-26 | BUG | sprite.cpp:Draw | low | Without a clip rectangle there is no bounds check; a sprite sticking out of the target writes through NULL / wrong rows. |
| R-SCO-27 | QUIRK | phasedsprite.cpp:SerializeFrames | low | Old frames are not deleted before re-loading (would leak; never re-loaded). |
| R-SCO-28 | QUIRK | phasedsprite.cpp:Draw | low | Negative frame numbers other than -1 read before the frame array. |
| R-SCO-29 | BUG | registryhandler.cpp:~CRegistryHandler | low | Key handles never initialised; RegCloseKey on random values when Open failed or OpenUser was used. |
| R-SCO-30 | QUIRK | registryhandler.cpp:Open | low | Missing HKLM key makes the whole Open fail, losing HKCU access too. |
| R-SCO-31 | QUIRK | registryhandler.cpp:GetString | low | A stored string longer than the buffer is treated as missing and overwritten by the default. |
| R-SCO-32 | QUIRK | sample.cpp:~Sample | low | Uses C++ delete on a COM buffer instead of Release (never reached: DeleteSample releases first). |
| R-SCO-33 | QUIRK | soundmanager.cpp:~SoundManager | low | Primary buffer never released; DirectSound object leaked if init failed half way. |
| R-SCO-34 | QUIRK | soundmanager.cpp:LoadSample | low | Error text built for CreateSoundBuffer failures is never shown (dead code). |
| R-SCO-35 | BUG | soundmanager.cpp:LoadSample | low | Buffer leaked if Lock fails; file read results unchecked. |
| R-SCO-36 | BUG | soundmanager.cpp:StartSlot | low | Slot returned as playing even if Duplicate/Play failed; use count stays raised after failed duplicate. |
| R-SCO-37 | QUIRK | soundmanager.cpp:DeleteSample | low | Still-playing duplicates keep a pointer to the deleted sample. |
| R-SCO-38 | QUIRK | soundmanager.cpp:RemoveSample | low | Off-by-one range check (index == size passes); callers always valid. |
| R-SCO-39 | BUG | soundmanager.cpp:Stop | low | Stale handles not detected; fade step 0 near silence never ends; faded slots only freed by Update (never run here). |
| R-SCO-40 | BUG | dibstatic.cpp:MakeBitmap | low | CreateDIBSection result not checked; failure means copying pixels through NULL (crash). m_hBitmap not cleared after DeleteObject. |

## Pre-existing tags
The Score Kit files had no QUIRK / BUG / ORIGINAL BUG tags before this pass. No existing comment was found to be wrong.
Header note worth knowing: CPropSheet's "m_timerId ... never initialised in this class" (propsheet.h) is the root of R-SCO-13 / R-SCO-14.

codegen unchanged (objects): scorekit
