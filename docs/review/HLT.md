# HLT - Health Kit (kits/healthkit/src, check_codegen target `healthkit`)

## What the unit does

HealthKit.exe is a small MFC program that plugs into Creatures 1 as one of its "kits". The game starts it
through OLE ("Health.OLE"). Run by hand, it only registers itself as registry value "Tool3" so that the
game's kit menu lists it. Once it is started, it opens a tabbed window (CHealthSheet, built on CPropSheet)
that connects back to the game's "SFC.OLE" object. Through that link it runs CAOS scripts in game-side
"macro holders" and reads their text replies:
- "dde: putv ownr" and "dde: getb cnam" give the selected creature and its name;
- "dde: putv chem N" gives chemical levels;
- "dde: lobe" and a mode-2 brain query give brain data.

It has four pages:
- **Fitness**: heart trace, heart and eye animation, and a thermometer, driven by chemicals 62, 59, 4 and 5.
- **Drives and needs**: five meters fed by chemicals 1..16.
- **Brain activity**: six lobes glow according to neuron activity.
- **Doctor's page**: a shop that hands the player Feverfew, Morning Glory or Cheese, from the "Health" item file, on the mouse pointer (CAOS EDIT). The stock left is saved back to that file.

The kit also loops a short tune, pauses with the game and when minimised, and sends "app: quit <slot>" when it closes.
The support classes are:
- picture, sprite and palette classes;
- the meter control;
- the registry helper;
- the shared DirectSound player.

## Findings

| ID | Kind | File:function | Severity | Plain-English description |
|----|------|---------------|----------|---------------------------|
| R-HLT-01 | BUG | propsheet.cpp:OnInitDialog / OnTimer / OnDestroy | low | `SetTimer(m_timerId++)` creates the timer with the old id, but OnTimer and KillTimer use the new one. As a result g_soundManager->Update() never runs: no fades, no queue, finished sounds are never freed. The music is unaffected. |
| R-HLT-02 | BUG | propsheet.cpp:OnEvent2 (case 9) | low-medium | While the window is minimised, a game pause or resume skips stopping or starting the music. Pause while minimised and then resume while restored, and a second looping copy starts; the first copy can never be stopped. In the opposite order the music never comes back. |
| R-HLT-03 | BUG | propsheet.cpp:LoadScript / SendMacro | low | The script is copied into the 4 KB m_buffer without checking its length, or whether the buffer is NULL after a failed allocation. OnClose still sends its quit macro in that case. |
| R-HLT-04 | QUIRK | propsheet.cpp:WindowProc | low | Switching to the kit by keyboard (WA_ACTIVE) freezes its pages and shows "Paused" until the mouse touches the window. Switching away leaves them running. |
| R-HLT-05 | BUG | propsheet.cpp:OpenLink | medium | QuerySubject's FALSE (the user pressed Cancel on "There is no subject") is ignored, so the pages run anyway. The Brain page's "dde: lobe" and the mode-2 holder then make the game use a NULL TARG, which can crash the game (game side: R-GC-37). |
| R-HLT-06 | QUIRK | propsheet.cpp:OnInitDialog | low | The saved "Page" is applied while only the cover page exists, so the kit always opens on the cover page, even though the last tab is saved every time. |
| R-HLT-07 | QUIRK | statepage.cpp:LoadDriveScript / InitLabels | medium | The "Drives and needs" meters read CHEM 1..16 (chemical levels), not DRIV 0..15. The chosen indexes 1, 3, 6, 7, 11 match the drive list counted from 1, so this looks like a logic error: the meters show unrelated chemicals. |
| R-HLT-08 | QUIRK | fitnesspage.cpp:ReadReply | low-medium | The thermometer uses chem 4 (down) and chem 5 (up). These numbers fit the drives "coldness" and "hotness" counted from 1, which is the same confusion as R-HLT-07. |
| R-HLT-09 | BUG | fitnesspage.cpp:FadeTrace | low | The fade loop runs over 195 rows (the whole picture above the trace bottom) instead of the 60-row trace band. Its third stripe blacks out the body picture in those columns, including parts of the thermometer and eye areas, until the next RestoreBackground. |
| R-HLT-10 | QUIRK | scannerpage.cpp:UpdateDisplay | low | A fully active lobe (average 15) maps to frame 8, but Lobes.spr only has frames 0..7, so the busiest lobe is drawn as idle. With flag bit 0 set, the raw sum overshoots almost always. |
| R-HLT-11 | BUG | phasedsprite.cpp:LoadFrames | low | When a frame fails to load, the CSprite leaks and the remaining frames stay NULL. This is dead code; only unreferenced developer tools call it. |
| R-HLT-12 | BUG | dibstatic.cpp:MakeBitmap | low | CreateDIBSection's result is unchecked. On failure, memcpy writes through NULL and the picture keeps NULL pixels. |
| R-HLT-13 | BUG | sprite.cpp:Draw | low | There is no clipping against the destination picture, and CDIB::GetPixelAddress does no range check. A sprite placed partly outside the picture writes outside its pixels. This can be reached with an oversized item picture in a modified "Health" file. |
| R-HLT-14 | QUIRK | dib.cpp:Load (and sprite.cpp:Load) | low | Both assume a full 256-colour table with the pixels directly after it; bfOffBits and biClrUsed are ignored. |
| R-HLT-15 | BUG | statepage.cpp:LoadPalette (same in fitnesspage / addobjectpage) | low | The path is a 96-byte stack buffer and strcat("palette.dta") is unchecked. A "Palette Directory" registry value longer than 84 characters overflows the stack. |
| R-HLT-16 | QUIRK | soundmanager.cpp:SoundManager | low | m_muted is left uninitialised when DirectSound setup fails, yet Play and Stop test it first. This is harmless because m_initialised is FALSE. |
| R-HLT-17 | QUIRK | addobjectpage.cpp:OnInject | low | Medicine stock only ever goes down and is saved to the "Health" file, so items run out for good. Nothing refills them except restoring the file (for example from HealthBU). |
| R-HLT-18 | QUIRK | healthsheet.cpp:OnSize | low | m_iconPaused is cleared only on restore. Pause the game while minimised, restore, then resume: the flag stays TRUE, and from then on minimising no longer pauses the pages. |
| R-HLT-19 | QUIRK | fitnesspage.cpp:OnTimer | low | The heart sprite pulses on its own fixed cycle of about 1.45 s, which is synced only at the first beat. It does not follow the heart rate shown by the trace. |
| R-HLT-20 | QUIRK | scannerpage.cpp:LoadLobeScript | low-medium | "inst,setv var0 1,endm" never runs, because mode-2 holders only call Query and LoadMacro only stores the text. VAR0 stays 0, so the page shows neuron outputs instead of the intended neuron states. |
| R-HLT-21 | BUG | scannerpage.cpp:ReadActivity / LoadLobes | medium | The game fixes the mode-2 holder's TARG to the creature that was selected when the holder was created, and the kit never recreates the holder. After the player selects another creature, the Brain page keeps showing the old creature's brain under the new name. If that creature is later removed, the game reads freed memory. |

That makes 21 new findings: 10 BUG and 11 QUIRK.

## Pre-existing tags that were unclear or worth explaining

- **addobjectpage.h**, ORIGINAL QUIRK "OnInject does not test m_pItem": explained in plain words. If the "Health" file is missing, there are no items and pressing the button crashes the kit.
- **registryhandler.h**, ORIGINAL QUIRK "the Set* members' result is ignored": in practice, every machine-key GetString ("Main Directory", "Palette Directory", "Image Directory") tries to write its default into the HKLM key, which was opened read-only, so the write always fails silently. A NULL default (CAddObjectPage::LoadPalette / AddSpriteItem, both dead code) would make the copy read through NULL.
- **propsheet.h**, m_buffer "freed but not set to NULL" (ORIGINAL QUIRK): noted at OnDestroy.
- **dibstatic.cpp**, FillBackground ORIGINAL BUG: the function is itself dead code (nothing calls it), so the bug cannot be reached.
- **phasedsprite / gauge / scannerpage / dib / sprite**: several helpers are never called (LoadLobeBitmaps, LoadLobeSprites, SaveLobeSprites, SaveSpriteFile, SaveGaugeSprite, LoadGaugeBitmaps, ClearDisplay, InitPage, ReloadScript, Unused5, SkipSubjectQuery, DecodeMoniker, CheckPrivileges, SaveDriveNames, CheckWindow, LoadPalette in addobjectpage, AddSpriteItem, RunScript, Mirror, FlipVertical (reached only from AddSpriteItem), ScrollBits, Save, ConvertToGrey, MakeGreyMap, CreateBySize, the 8 wide-string helpers, SfcDispatch::Method6, and the UINT constructors). Each is marked as dead code in its comment. The ORIGINAL BUGs in SaveGaugeSprite and Mirror can therefore never be reached.
- **No tag was found to be wrong.**

## Check

codegen unchanged (objects): healthkit
