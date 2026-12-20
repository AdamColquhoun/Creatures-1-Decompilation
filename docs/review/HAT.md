# HAT: Hatchery (kits/hatchery/src)

## Summary
Hatchery.exe is the Creatures 1 egg hatchery applet: an MFC document / view program with OLE automation. The game starts it
by creating "Hatchery.OLE" (CToolOLE, applet slot 0, registry "Tool0" = "Hatchery.OLE|The Hatchery|Hatch a new norn|0");
run by hand it only registers itself and quits. The view (CHatcheryView) is the whole applet: a 320 x 240 animated scene
(background, fan, flickering light, up to six eggs, a disk scanner while loading) drawn by Blitmap into an off-screen 8-bit
DibSurface and blitted to the window. A one-shot timer connects to the game ("SFC.OLE", one mode-0 macro holder in
CHatcheryDoc) and loads the egg set from HKCU ...\Creatures 1\Hatchery\1.0 "Eggstra" (six characters: '0' male, '1' female,
other = no egg; "empty"/"xxxxxx" deal a fresh set of six with three of each sex, so eggs effectively never run out). The hidden
"Privileges" value "doctor" / "skirty" (stored scrambled) gives six random eggs that are never used up. Hovering an egg wobbles
it and shows a gender spinner with male/female sounds; double-clicking sends the CAOS script
"inst,sys: wtop,sys: cmra 2223 724,new: simp eggs 8 <egg*8> 2000 0,pose 3,setv clas 33882624,setv attr 67,new: gene tokn mumN
tokn dadN obv0,setv obv1 <1 male / 2 female>,tick 2400,dde: hatc,mvto <2408+40*egg> 870" (creates the egg object, crosses
over mumN.gen / dadN.gen into OBV0, sets the sex, starts its hatching timer, bumps the "hatched" score), then
"inst,app: quit 0,endm" so the game closes the Hatchery. The frame's WM_CLOSE also goes through the game; CToolOLE's
OnFinalRelease does the real close. An "egg disk" (drive A:) path exists but is unreachable.

## New findings
| ID | Kind (BUG/QUIRK) | File:function | Severity (high/medium/low) | Plain-English description |
|---|---|---|---|---|
| R-HAT-01 | BUG | hatcheryview.cpp:CHatcheryView (ctor) | medium | If the Creatures registry key cannot be opened, m_privileged is never set; leftover heap memory may grant the unlimited-eggs cheat. |
| R-HAT-02 | QUIRK | hatcheryview.cpp:OnDraw/OnTimer | low | m_animTimer is compared in OnTimer before the first paint sets it (benign because WM_PAINT comes before WM_TIMER). |
| R-HAT-03 | QUIRK | hatcheryview.cpp:DrawScene | low | Every caller sets m_redrawAll, so the dirty-egg rectangle path is dead; the full scene is redrawn 13 times a second. |
| R-HAT-04 | QUIRK | hatcheryview.cpp:DrawScene | low | Hover state is only updated by mouse moves inside the view; leaving the window over an egg keeps the spinner and egg sound going. |
| R-HAT-05 | QUIRK | hatcheryview.cpp:LoadPalette | low | Old palette deleted without clearing the pointer (dangling if the file failed); only called once, so harmless. |
| R-HAT-06 | QUIRK | hatcheryview.cpp:OnLButtonDblClk | low | "dde: hatc" counts the egg as hatched when it is placed, not when it hatches. |
| R-HAT-07 | QUIRK | hatcheryview.cpp:OnLButtonDblClk | low | The egg is removed from the registry before the script is sent; a failed send loses the egg. |
| R-HAT-08 | BUG | hatcheryview.cpp:CopyGenetics | low | m_mumFile / m_dadFile are never filled, so paths are built from uninitialised memory (possible overflow); CopyFile never throws, so TRY/CATCH is useless and it always reports success. Only reachable via dead code (R-HAT-11). |
| R-HAT-09 | QUIRK | hatcheryview.cpp:LoadEggstra | low | rand() is never seeded on this path, so deals repeat run to run; used-up sets refill automatically, so ordinary players never run out of eggs. |
| R-HAT-10 | QUIRK | hatcheryview.cpp:LoadEggstra | low | A stored string shorter than 6 characters is read past its terminator; leftover bytes may create phantom eggs. |
| R-HAT-11 | QUIRK | hatcheryview.cpp:HatchEgg | low | The egg-disk path (a:\header.dat, a:\eggN\) can never run: eggs only exist via the cheat or the registry. |
| R-HAT-12 | QUIRK | hatcheryview.cpp:OnQueryNewPalette | low | Returns Default()'s result instead of the realised-colour count, so the frame may broadcast WM_PALETTECHANGED needlessly. |
| R-HAT-13 | QUIRK | hatcheryapp.cpp:InitInstance | low | A local CRegistryHandler is constructed and never used. |
| R-HAT-14 | QUIRK | mainframe.cpp:OnCreate | low | Window height adds one dialog border instead of two; the 240-pixel scene may be clipped by a row or two. |
| R-HAT-15 | QUIRK | mainframe.cpp:OnDestroy | low | Saved position clamped to x 640 / y 330 (made for 640 x 480 screens). |
| R-HAT-16 | BUG | mainframe.cpp:OnClose | medium | Close goes through the game only; if the link was never made or is broken the window cannot be closed (close box and Exit do nothing). No NULL check on GetActiveDocument(). |
| R-HAT-17 | QUIRK | blitmap.cpp:Load | low | A missing picture only shows a message box with the bare file name. |
| R-HAT-18 | QUIRK | blitmap.cpp:Load/PixelAlloc | low | A full pixel pool silently returns the pool start, so new pictures would overwrite old ones (never happens with Hatchery's data). |
| R-HAT-19 | BUG | blitmap.cpp:DrawOpaque | low | Leftover-byte loop: width 4n+1 skips the last column; width 4n re-copies one byte. Latent (only the 320-wide background is opaque). |
| R-HAT-20 | BUG | dibsurface.cpp:DibSurface/SetPalette | low | On Win32s CreateDIBSection is not looked up, but SetPalette calls the unset function pointer anyway (crash). |
| R-HAT-21 | BUG | dibsurface.cpp:SetPalette | low | CreateDIBSection result unchecked; failure makes the screen pointer NULL and the next draw crashes. |
| R-HAT-22 | BUG | registryhandler.cpp:~CRegistryHandler | low | Key handles never initialised; RegCloseKey on random values after OpenUser or a failed Open. |
| R-HAT-23 | QUIRK | registryhandler.cpp:Open | low | Missing HKLM key makes Open fail although HKCU was opened. |
| R-HAT-24 | QUIRK | registryhandler.cpp:GetString | low | A string longer than the buffer is treated as missing and overwritten with the default. |
| R-HAT-25 | QUIRK | soundmanager.cpp:~SoundManager | low | Primary buffer never released; DirectSound object leaked if init failed half way. |
| R-HAT-26 | BUG | soundmanager.cpp:StartSlot | low | Slot returned as playing even if Duplicate/Play failed; use count stays raised after a failed duplicate. |
| R-HAT-27 | QUIRK | soundmanager.cpp:DeleteSample | low | Still-playing duplicates keep a pointer to the deleted sample. |
| R-HAT-28 | QUIRK | soundmanager.cpp:RemoveSample | low | Off-by-one range check (index == size passes). |
| R-HAT-29 | BUG | soundmanager.cpp:Stop | low | Stale handles not detected; a fade step of 0 near silence never ends. |
| R-HAT-30 | QUIRK | sample.cpp:~Sample | low | C++ delete on a COM buffer instead of Release (never reached). |

## Pre-existing tags / notes
No QUIRK / BUG tags existed in the Hatchery files. Existing plain notes that already flag issues (left untagged, not duplicated):
- toolole.cpp OnFinalRelease: "possible null dereference" of frame (clear enough).
- soundmanager.cpp LoadSample: "(the text is never shown)" and "(the buffer is not released)" (the leak on Lock failure).
- hatcheryview.h m_mumFile / m_dadFile "never written ... uninitialised" (now explained and tagged as R-HAT-08, with R-HAT-11 showing the path is unreachable).
Existing comments that are slightly inaccurate:
- hatcheryview.h overview: "Privileges" is read only from HKCU (GetString with machine = FALSE), not "HKLM / HKCU".
- hatcheryview.h overview: "xxxxxx" / "empty" deal six eggs (every character '0' or '1', exactly three '1' = female), not "a new set of three".

codegen unchanged (objects): hatchery
