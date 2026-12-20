# FUN: Funeral Kit (kits/funeralkit/src)

## Summary

FuneralKit.exe ("Funeral Kit.exe") is the Creatures 1 graveyard applet. The game starts it through OLE (applet slot 9,
"Funeral.OLE") when a norn dies, and sends it the dead creature's moniker as an applet event (class 1, code 4). If the
game connects while the kit is closed, it queues these events. Run by hand, the exe only registers its OLE server and
the "Tool9" kit-menu entry, then exits.
The main window (CFuneralSheet, derived from the shared CPropSheet) is a property sheet with these tabs: the cover
picture; a photo album of creatures buried in earlier sessions (CPhotoPage, only if "The Graveyard" has entries); and
one CGravePage per creature that died this session. A creature that is not in the Owner's Kit birth register ("The
Register") gets a CUnMarkedPage ("No Record") instead.
On a grave page the player browses the creature's photos (from "<moniker>.Photo Album", or the stand-in
"48574f32.Photo Album"), types an epitaph and makes the gravestone. When the kit closes, the sheet rewrites "The
Graveyard" (a WORD count, then CPhotoItems: date, sprite, name, epitaph) and the "Album" index (a DWORD count, then marks
meaning "had own photos", then names).
The only CAOS the kit sends is "inst,app: quit %d,endm" on close (it asks the game to close applet slot n). The
base-class queries "dde: putv ownr" (is a creature selected) and "dde: getb cnam" (its name) are skipped through
SkipSubjectQuery. Shared support classes: CDIB / CDIBPal / CDIBStatic (256-colour pictures in DIB sections), CSprite
(pictures pasted with no clipping), SoundManager (DirectSound, used only for the looping "kitf" music),
CRegistryHandler, CCoverPage, CItem.

## New findings

| ID | Kind | File:function | Severity | Description |
|---|---|---|---|---|
| R-FUN-01 | BUG | funeralsheet.cpp:CFuneralSheet::SaveGraveyard | medium | The unmarked-page test (`m_unmarkedIndices[k] - first == page`) is only right when there is no photo-album tab. With the album tab it skips the real grave just before each unmarked tab (that gravestone and its album entry are lost). It also calls CGravePage::SaveGrave on the CUnMarkedPage, which reads a field inside its CStatic. That field is normally NULL, so by luck nothing happens. |
| R-FUN-02 | BUG | funeralsheet.cpp:CFuneralSheet::AddGravePage | low | After a failed grave Setup, the code tests the deleted `page` pointer instead of the new `unmarked` one. A failed allocation of the unmarked page is then dereferenced. |
| R-FUN-03 | BUG | photopage.cpp:CPhotoPage::SaveDescription | medium | The album tab lets the player edit old epitaphs, but the edits only change the page's own copy of the items. The sheet saves its own separate copy (and only when a new grave was added), so the edits are always lost. |
| R-FUN-04 | BUG | photopage.cpp:CPhotoPage::ShowPhoto | medium | m_albumMarks / m_albumNames are indexed by the grave index with no length check. If "Album" is shorter than "The Graveyard" (file deleted, one save failed, crash between the two saves), this reads out of bounds and can crash. If the files are only out of order, graves show the wrong names. |
| R-FUN-05 | BUG | gravepage.cpp:CGravePage::LoadPhotos | medium | The fallback file.Open calls are not checked. If the stand-in album "48574f32.Photo Album" is missing (it is not in the reference install), the archive reads an unopened file, MFC throws and OnInitDialog is aborted. The page is left without a photo, and making the gravestone then leads to the KQUIRK-3 crash. |
| R-FUN-06 | BUG | gravepage.cpp:CGravePage::FormatDates | low | Blanks the last 4 characters with no length check. A birth string shorter than 4 characters makes CString::SetAt write before the string data (memory corruption). |
| R-FUN-07 | QUIRK | gravepage.cpp:CGravePage::OnInitDialog | low | The `m_pPhoto != NULL` branch is dead: m_pPhoto is always NULL when OnInitDialog runs. |
| R-FUN-08 | QUIRK | gravepage.cpp:Setup / FormatDates | low | The "death" date is when the kit is told, not when the creature died (deaths the game queued get a later date). The birth date has its year dropped. |
| R-FUN-09 | BUG | propsheet.cpp:CPropSheet::OnInitDialog / OnTimer / OnDestroy | low | m_timerId is never initialised and is post-incremented, so OnTimer compares (and OnDestroy kills) id + 1. SoundManager::Update never runs from this timer. With id 0, the next id (1) is the same as CFuneralSheet's start timer. |
| R-FUN-10 | BUG | toolole.cpp:CToolOLE::Communicate | low | m_sheet is not NULL-checked. A game event that arrives while the sheet is still being built (for example during the "Unable to locate Creatures directory" message box in CPropSheet::Init, which pumps messages) crashes the kit. |
| R-FUN-11 | QUIRK | propsheet.cpp:CPropSheet::WindowProc | low | WM_CONTEXTMENU is tested twice in the same condition. |
| R-FUN-12 | BUG | funeralsheet.cpp:CFuneralSheet::OnSize / OnEvent2 | low | One flag (m_pagePaused) records both "game paused" and "window minimised". Minimising and restoring the window while the game is paused inverts the music: it stays off while the game runs and plays while the game is paused. |
| R-FUN-13 | QUIRK | funeralsheet.cpp:CFuneralSheet::OnSize | low | IsPaused() is always FALSE, because the overridden OnEvent2 never sets CPropSheet::m_paused. Pausing by minimising changes only a flag nobody reads, so the music keeps playing. |
| R-FUN-14 | QUIRK | photopage.cpp:CPhotoPage::ShowPhoto | low | The "past the end" rectangle is 250x299, but Unknown.bmp is 240x302. CSprite::Draw does not clip, so each row overruns by 10 bytes. The top row reads 10 bytes past the sprite and writes 10 bytes past the DIB section, but this lands in page slack and nothing visible happens. The bottom 3 rows are not redrawn. |
| R-FUN-15 | BUG | sprite.cpp:CSprite::Draw (and GetPixelAddress) | low | No clipping against the sprite or the target. A NULL from GetPixelAddress is used as is, and negative coordinates are not caught. Out-of-range sizes crash or write past the bitmap. |
| R-FUN-16 | BUG | dibstatic.cpp:CDIBStatic::MakeBitmap | low | The CreateDIBSection result is not checked. On failure the pixel copy writes through NULL. |
| R-FUN-17 | BUG | registryhandler.cpp:~CRegistryHandler | low | RegCloseKey is called on handles that may never have been set (the constructor leaves them uninitialised; OpenUser never sets m_hMachine). |
| R-FUN-18 | BUG | funeralsheet.cpp:LoadAlbum (and SaveAlbum, LoadGraveyard, SaveGraveyard, CPhotoPage::LoadAlbum/LoadPhotos, CGravePage::Setup/LoadRegister) | low | The registry Open result is ignored. If Open fails (it needs both the HKCU and the HKLM key), GetString writes nothing, and strcat appends to an uninitialised path[] (garbage path, possible overflow). |
| R-FUN-19 | QUIRK | registryhandler.cpp:CRegistryHandler::GetString | low | Any query failure, including "value too long for the buffer", counts as missing: the default is returned and written over the real value. GetMainDirectory has only 96 bytes. |
| R-FUN-20 | QUIRK | funeralsheet.cpp:LoadAlbum (file paths) | low | The data files use "Main Directory" from HKCU, but the working directory comes from HKLM. If the HKCU value is missing, "" is written and the relative paths only work because of the working directory. |
| R-FUN-21 | QUIRK | photopage.cpp:CPhotoPage::LoadAlbum | low | file.Close() is called before ar.Close(). It would throw if the archive held unread bytes, and works only because the album has no trailing data. |
| R-FUN-22 | BUG | soundmanager.cpp:SoundManager::StartSlot | low | A failed DuplicateSoundBuffer / Play still returns the slot as success. A failed duplicate leaves the sample's m_useCount raised for ever, so the cache can never evict it. |
| R-FUN-23 | QUIRK | soundmanager.cpp:SoundManager::RemoveSample | low | Off-by-one range check (`index > size`); the only caller passes valid indices. |
| R-FUN-24 | QUIRK | sample.cpp:Sample::~Sample | low | Uses `delete` on a COM DirectSound buffer instead of Release(). Unreachable, because DeleteSample clears the pointer first. |
| R-FUN-25 | BUG | item.cpp:CItem::Serialize | low | Storing an item with no sprite crashes (no NULL check). On load, the old sprite is freed only when the unrelated m_pCanvas is set (a leak otherwise). If the sprite allocation fails, the strings are not read and the rest of the archive is misread. |
| R-FUN-26 | QUIRK | dib.cpp:CDIB::Load (and CSprite::Load) | low | Assumes a 40-byte header followed by exactly 256 colours. bfOffBits and biClrUsed are ignored, so other valid .bmp layouts load shifted. |
| R-FUN-27 | QUIRK | funeralsheet.cpp:CFuneralSheet::SaveGraveyard | low | On the early return (first == count), on a failed open, or when there is no album tab, m_graveItems are never deleted (OnDestroy only calls RemoveAll). A leak at exit. |
| R-FUN-28 | QUIRK | gravepage.cpp:LoadSettings / SaveSettings (and CPhotoPage's) | low | `&m_pSheet->m_registry != NULL` is always true, so the check is dead. |

## Pre-existing tags / notes worth a remark

- KQUIRK-3 (gravepage.cpp SaveGrave): the tag is correct. I added a plain-English explanation. OnMakeGrave sets m_hasGrave even when m_pPhoto is NULL, and R-FUN-05 (missing stand-in album) is a likely way to reach that state. With the shipped files, any creature without its own photos may hit it.
- funeralsheet.h, m_unmarkedIndices: "SaveGraveyard skips those pages" is only true when there is no photo-album tab (see R-FUN-01).
- propsheet.h, m_timerId "(never initialised in this class)": correct, but it misses the off-by-one effect of the post-increment (R-FUN-09).
- soundmanager.cpp LoadSample "(the buffer is not released)": this is a real leak of a DirectSound buffer when Lock fails, noted but not tagged. "(the text is never shown)": the error strings are dead code.
- gravepage.h describes LoadRegister as FALSE "only when the file cannot be opened / is empty / new fails". That is accurate, and the caller ignores the return value anyway: Setup only tests the pointer.

codegen unchanged (objects): funeralkit
