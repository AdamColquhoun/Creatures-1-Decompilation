# OWN: Owner's Kit (kits/ownerskit/src, check_codegen target `ownerskit`)

## Summary

OwnersKit.exe is the Creatures 1 "Owner's Kit" applet: a small MFC program whose main window (COwnerSheet, built on the shared CPropSheet) is a tabbed property sheet. The game starts it as the OLE server "Owner.OLE" (CToolOLE) and sends it events: new creature selected, creature renamed, close, pause. The kit talks back through the game's "SFC.OLE" automation object (SfcDispatch). It sends short CAOS scripts in "reply mode" macro holders, which run with OWNR = the selected creature:
- `dde: putv ownr`: is a creature selected? ("0|" = no);
- `dde: getb cnam` / `getb monk` / `getb ctim` / `putv gend`: name, moniker (hex), age, sex;
- `dde: getb data` / `dde: putb [f0|...|f9|] data,endm`: read / write the creature's ten register strings;
- `rmev norn`: remove the creature from the event bar;
- `inst,dde: panc,dde: pict x|<0x8c>,endm`: centre the camera and save a 120 x 140 picture;
- `inst,app: quit <n>,endm`: close this applet.

Pages:
- a cover picture ("Owner.bmp");
- "Register the birth" (COwnerPage): sex and age, plus editable name, owner, address, phone and e-mail. These go in register slots 1 and 6..9; the other slots are the moniker, the parents and the birth time;
- a birth certificate (CCertificatePage): text printed onto "birth.bmp", parents looked up in the kit's register;
- a per-creature photo album (CPhotoPage / CPhotoItem): "<moniker>.Photo Album" in the Creatures folder.

The kit keeps its own birth register, "The Register" (a 16-bit count plus CCreatureRegister records of ten strings). A pedigree (family-tree) page and box (CPedigreePage / CPedigreeStatic) are compiled in but unfinished and never created. Shared support classes:
- CDIB / CDIBPal / CDIBStatic: 8-bit bitmaps, an identity palette and a picture control backed by a DIB section;
- CSprite / CItem: pictures and archived picture items;
- SoundManager: DirectSound with a cache and 32 slots; this kit only uses its looping "kito" music;
- CRegistryHandler, CWeightFont, CCoverPage.

## New findings

| ID | Kind | File:function | Severity | Plain-English description |
|----|------|---------------|----------|---------------------------|
| R-OWN-01 | BUG | propsheet.cpp:CPropSheet::OnInitDialog / OnTimer / OnDestroy | low | The 90 ms timer is started with the old value of m_timerId (post-increment). OnTimer and OnDestroy use the new value, so the ids never match and g_soundManager->Update() is never called (and the wrong timer id is killed). Delayed sounds, fades and freeing of finished one-off sounds never happen. This kit only plays looping music stopped without a fade, so nothing is audible here. |
| R-OWN-02 | BUG | ownersheet.cpp:COwnerSheet::OnPauseChange | medium | It only acts while m_unknown220 == 0, but m_unknown220 keeps the start timer's id (1) forever (OnTimer kills the timer without clearing it). So the pages are never told about pauses, m_pagePaused never toggles, and OnSize's "restore" branch never runs. The pages keep the pause state they read once at OnInitDialog, and the paused title after restoring the window stays until the mouse is moved. |
| R-OWN-03 | QUIRK | ownersheet.cpp:LoadRegister / SaveRegister, photopage.cpp:LoadAlbum | medium | "Main Directory" is read from HKCU (normally empty) instead of HKLM. The register and album file names therefore end up relative to the current folder, so they work only while the Creatures folder is current (see R-OWN-06). If the registry key fails to open, the path is built from an uninitialised stack buffer. |
| R-OWN-04 | BUG | ownerpage.cpp:COwnerPage::ExchangeRecord | medium | The user's text goes into "dde: putb [...] data" unchecked. A ']' ends the text early (the rest becomes script garbage), and a '\|' shifts later fields into the wrong register slots. The game copies the bracketed text into a 256-byte stack buffer without a check, and owner, address, phone and e-mail have no length limit, so a long entry can overflow it and crash Creatures.exe. |
| R-OWN-05 | QUIRK | photopage.cpp:CPhotoPage::LoadAlbum | low | m_index (the shown photo) is not reset when another creature's album is loaded; it also survives sessions through the registry. If the new album is shorter, the blank page is shown although photos exist, until NEXT / PREV is pressed. |
| R-OWN-06 | BUG | photopage.cpp:CPhotoPage::OnSavePhoto | medium | The file dialog may change the current folder (no OFN_NOCHANGEDIR), but the saved folder is only restored after a successful save. After browsing and then cancelling, relative file names stop resolving: "birth.bmp", "Blank.bmp", "photograph.bmp", and the register and albums through R-OWN-03. m_cwd is only 96 bytes, so _getcwd fails on long paths. |
| R-OWN-07 | BUG | photopage.cpp:CPhotoPage::ShowPhoto | medium | The photo's own description and date are never copied into the page's m_description / m_date (Funeral Kit's ShowPhoto does copy them). The date box is always empty and saved descriptions are never shown again. While browsing, the box keeps the last text typed, and editing it then stores that text into whichever photo is on screen. |
| R-OWN-08 | BUG | dibstatic.cpp:CDIBStatic::MakeBitmap | low | CreateDIBSection's result is not checked. If it fails, pBits is NULL and the following memcpy crashes. |
| R-OWN-09 | BUG | propsheet.cpp:CPropSheet::OnEvent2 (case 9) | low | When the game pauses, the music is stopped only if the window is not minimized. On un-pause it is restarted whenever the window is visible. Pausing while minimized and un-pausing after restoring therefore starts a second, layered copy of the looping music; m_music only remembers the new one, so the first can never be stopped. |

## Pre-existing tags that were wrong or needed explaining

- ownersheet.cpp header, ORIGINAL QUIRK: "OnPauseChange does nothing while the start timer (m_unknown220) is pending". This understates it. m_unknown220 is never cleared, so OnPauseChange does nothing for the whole life of the window, not just while the timer is pending. This is now R-OWN-02.
- ownersheet.cpp header, ORIGINAL QUIRK: "SaveRegister opens an existing file without truncating it". I added a plain-English note at the line explaining the effect (stale trailing bytes that are never read). I did not give it a new tag.
- propsheet.cpp header, ORIGINAL QUIRK: m_timerId is uninitialised. That is correct, but it misses the more important post-increment mismatch, which means OnTimer never matches (now R-OWN-01).
- certificatepage.h names: register slot 2 is read into a variable called "father" and slot 3 into "mother", and slot 3's name is printed on the first parent line. I noted that these names are only the reconstruction's guesses.
- ownerpage.h and the game's R-GC-14: the age from "dde: getb ctim" is really hours:minutes of game time. That matches the page's "Age (hh:mm)" label, so it is not a problem in this kit.

codegen unchanged (objects): ownerskit
