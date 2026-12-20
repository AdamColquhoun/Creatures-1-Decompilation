# INJ: Object Injector kit (Injector.exe), kits/injector/src/

## Summary

Injector.exe is the Creatures 1 "Object Injector" applet. Creatures.exe opens it through OLE: the
game creates the kit's "ObjectInjector.OLE" object (CToolOLE) and sends it short event codes.
The kit talks back through the game's "SFC.OLE" object (SfcDispatch / CPropSheet), sending CAOS
scripts as text.
The main window (CInjectorSheet on top of the shared CPropSheet base) first shows a cover picture.
A one-shot timer then connects to the game, asks which creature is selected ("dde: putv ownr") and
what it is called ("dde: getb cnam"), and adds the one working page, CObjectInjectorDlg.
That page loads a .cob object file chosen with "Select". The file holds a WORD count of CShopItem
records, each with: a count left, a "use by" date, object scripts (CAOS SCRP commands that install
the object's event scripts), install scripts ("inst, new: simp ..., endm", which create the object
in the world), a sprite, a name and a description. The page shows the first item's picture and name.
"Inject" sends the item's scripts through SendMacro (a short-lived mode-0 macro holder, freed right
away, hence the "inst" prefix) and lowers the count. The items are written back to the .cob file
when another file is selected or the kit closes, so object packs run out.
Closing the kit sends "inst,app: quit 7,endm" so the game drops the link.
The rest is shared plumbing copied from the Score Kit: CDIB / CDIBPal / CDIBStatic (256-colour
pictures and palettes), CSprite / CPhasedSprite, CCoverPage, CWeightFont, CRegistryHandler (window
position, Tool7 registration, game folders), and the DirectSound SoundManager that plays the looping
"kito" / "kith" background tunes.

## New findings

| ID | Kind | File:function | Severity | Plain-English description |
|----|------|---------------|----------|---------------------------|
| R-INJ-01 | BUG | propsheet.cpp:CPropSheet::OnInitDialog | low | The sound timer's id is uninitialised and post-incremented, so OnTimer never recognises it and SoundManager::Update never runs. OnDestroy also kills the wrong id. Inaudible here (only a looping tune). If the garbage id is 1, the timer is replaced by the start timer. |
| R-INJ-02 | BUG | propsheet.cpp:CPropSheet::OnClose | low | If the game closes the kit while a message box or the Open dialog is showing, the window survives the OLE release, then handles the delayed WM_CLOSE and sends APP: QUIT 7 for a slot already closed. The game runs CloseApplet twice and its open-kit counter drifts, loosening the "max 4 kits" limit. |
| R-INJ-03 | BUG | propsheet.cpp:CPropSheet::OpenLink | medium | QuerySubject's failure is ignored. Pressing Cancel at "There is no subject" still sends "dde: getb cnam" with no creature, and the game shows its "exception during a DDE command, exit Creatures" box. If the holder could not be created, a 0 handle is sent and the game crashes. |
| R-INJ-04 | QUIRK | propsheet.cpp:CPropSheet::QuerySubject | low | The Injector demands a selected creature ("There is no subject" Retry/Cancel) but never uses it or its name. The game only enables the Injector button with a live creature selected. |
| R-INJ-05 | BUG | propsheet.cpp:LoadScript / SendMacro | medium | Scripts are strcpy'd into the 4 KB buffer with no length or NULL check. Scripts from a .cob file longer than 4095 characters overflow the heap. The buffer is NULL if its allocation failed. |
| R-INJ-06 | QUIRK | propsheet.cpp:CPropSheet::OnEvent2 | medium | Event 2/8 (selected creature died, or nothing selected) closes the Injector, although injecting objects needs no creature. |
| R-INJ-07 | BUG | propsheet.cpp:CPropSheet::OnEvent2 | low | Pausing or resuming while minimised flips m_paused but skips the music calls. If the game is paused while the kit is open and resumed while it is minimised, the music never comes back. The opposite case only works because the 64 KB cache cannot hold both tunes. |
| R-INJ-08 | QUIRK | propsheet.cpp:CPropSheet::WindowProc | low | The window "auto-pauses" on activation, not deactivation; WM_CONTEXTMENU is tested twice. In the Injector the auto pause is invisible: the hooks only flip a flag and the paused title equals the normal one. |
| R-INJ-09 | QUIRK | injectorsheet.cpp:CInjectorSheet::OnInitDialog | low | The "not linked yet" flag m_unlinked doubles as the start timer's id and is incremented. Id 1 may collide with the sound timer's garbage id. |
| R-INJ-10 | QUIRK | injectorsheet.cpp:AddInjectorPage | low | If the link or page set-up fails, the window just stays on the cover picture captioned "Object Injector..." with nothing to do. |
| R-INJ-11 | QUIRK | injectorsheet.cpp:CInjectorSheet::OnSize | low | Minimising "pauses" only a flag (music keeps playing). The flag is shared with the activation auto-pause, so the two can get out of step. |
| R-INJ-12 | QUIRK | injectorapp.cpp:RegisterTool | low | Slot "Tool7" is hard-coded and overwritten whatever was registered there. Failure is ignored. |
| R-INJ-13 | BUG | objectinjectordlg.cpp:BrowseFile / OnSelect | medium | m_fileName is kept even when loading failed, and m_saved never returns to TRUE. So the next Select "saves" an empty list into that file: an expired or damaged .cob is truncated, and a mistyped name creates an empty .cob. |
| R-INJ-14 | BUG | objectinjectordlg.cpp:LoadItems | low | An item rejected by the date check is never added or deleted (leak). An archive exception from a corrupt file leaks the half-read item the same way. |
| R-INJ-15 | BUG | objectinjectordlg.cpp:Inject | low | An item with zero install scripts (inject-all off) reads element 0 of an empty CStringArray through a NULL data pointer, which crashes. Only a malformed .cob does this. |
| R-INJ-16 | BUG | objectinjectordlg.cpp:Inject / ShowItem | low | wsprintf of the .cob-supplied name into a 256-byte stack buffer, no length check. |
| R-INJ-17 | QUIRK | objectinjectordlg.cpp:Inject | low | Object scripts are re-sent on every injection. A failure part-way leaves scripts installed without lowering the count. Install scripts are used from last to first, and the first is then reused forever. |
| R-INJ-18 | QUIRK | objectinjectordlg.cpp:LoadPalette / CreatePictures | low | palette.dta is loaded only to be thrown away; its only effect is that a missing file means no pictures at all. LoadPalette returns -1 (TRUE) when the registry key cannot be opened. |
| R-INJ-19 | BUG | objectinjectordlg.cpp:LoadPalette | low | A 96-byte path from the registry, plus strcat "palette.dta", can overflow the stack buffer. |
| R-INJ-20 | QUIRK | objectinjectordlg.cpp:OnInitDialog / OnPaint | low | WM_SETFONT and Invalidate are sent to the name control twice; the planet frame and the "Three" picture are skipped. |
| R-INJ-21 | QUIRK | objectinjectordlg.cpp:OnQueryDragIcon | low | m_hIcon is never set (garbage). The message never reaches a child page. |
| R-INJ-22 | QUIRK | objectinjectordlg.cpp:OnCreate / OnInitDialog | low | Two mode-1 macro holders are created one after the other. m_macro is never used or freed. OnInitDialog's failure path returns -1 (TRUE). |
| R-INJ-23 | BUG | objectinjectordlg.cpp:DrawItem + sprite.cpp:CSprite::Draw | medium | There is no clipping against the 312x211 canvas. A taller sprite writes through a NULL row pointer (crash); a wider one overruns the rows and the end of the canvas. The m_pItem NULL test comes after the first use. Shipped sprites fit (at most 208x128). |
| R-INJ-24 | BUG | objectinjectordlg.cpp:TrimFileName | low | It acts on the last dot of the whole path. For an extension-less file in a dotted folder, spaces before the folder's dot are removed, giving a wrong path (which R-INJ-13 may then create). |
| R-INJ-25 | QUIRK | objectinjectordlg.cpp:IsInDate | low | The "use by" check trusts the PC clock, and one expired item rejects the whole file. The message has a typo ("it's"). |
| R-INJ-26 | BUG | dibstatic.cpp:CDIBStatic::MakeBitmap | low | CreateDIBSection is unchecked; on failure memcpy writes through NULL. |
| R-INJ-27 | QUIRK | sprite.cpp:CSprite::Load (and dib.cpp:CDIB::Load) | low | These assume exactly 256 palette entries and pixels right after them (bfOffBits ignored), size the pixels from bfSize, and ignore top-down BMPs. Other .bmp files come out garbled or are over-read. |
| R-INJ-28 | BUG | soundmanager.cpp:StartSlot | low | A failed duplicate or Play still returns the slot number as success. A failed duplicate leaves the sample's use count raised for good, so it can never be evicted. |
| R-INJ-29 | BUG | soundmanager.cpp:LoadSample | low | When Lock fails, the new DirectSound buffer leaks. |
| R-INJ-30 | QUIRK | soundmanager.cpp:LoadSample | low | shareExclusive\|shareDenyWrite = shareDenyRead. Read results are unchecked, "fact" is assumed to be 4 bytes, other chunks (LIST) make the sound fail, and the error text is dead code. |
| R-INJ-31 | QUIRK | soundmanager.cpp:SoundManager::SoundManager | low | m_muted is left uninitialised when DirectSound set-up fails (harmless: m_initialised blocks everything). |
| R-INJ-32 | BUG | registryhandler.cpp:~CRegistryHandler | low | RegCloseKey is called on uninitialised handles (after OpenUser, a failed Open, or no Open). |
| R-INJ-33 | QUIRK | registryhandler.cpp:GetString | low | A value longer than the buffer counts as missing and is replaced by the default. |
| R-INJ-34 | QUIRK | item.cpp:CItem::Serialize | low | The old sprite is freed only "if m_pCanvas is set", which is always NULL during a load (probably meant m_pSprite). |
| R-INJ-35 | QUIRK | sprite.cpp:CSprite::SerializeBits | low | Stride, height and width come from the file unchecked. A failed allocation leaves the archive out of step. |
| R-INJ-36 | QUIRK | sample.cpp:Sample::~Sample | low | It would `delete` a COM interface instead of Release(). Unreachable, because DeleteSample releases it and clears the pointer first. |

16 BUG, 20 QUIRK.

## Pre-existing tags

The Injector files had no QUIRK / ORIGINAL BUG / KQUIRK tags. Existing technical notes that needed
explaining in plain words:
- objectinjectordlg.cpp: the "dead test" of m_pItem in Inject was already noted. The same late NULL
  test in DrawItem was not; it is now part of R-INJ-23.
- propsheet.h already notes that m_timerId is "never initialised in this class". R-INJ-01 explains
  the consequence: the sound timer never fires Update.
- injectorsheet.h notes that string 0x67 is missing. The comments now explain that the paused title
  therefore equals the normal one, which makes the whole pause machinery invisible.

codegen unchanged (objects): injector
