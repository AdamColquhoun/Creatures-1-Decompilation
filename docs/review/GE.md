# Unit GE: the rest of the game (game/src)

Files: aboutdlg, applet, cgallery/gallery, creaturedlg, creatureregister, ddeserver, eventbar, favnamedlg, favouriteplace, filedialog, filepaths, layout_check.h, logdialog, mfc_app.h, mfc_min.h, mytoolbar, owner, registry, remfavdlg, score, soundmanager, tipdlg

## Summary

- **Dialogs:** the About box (version "1.0.4 (Release)"), Tip of the Day (reads tips.txt line by line and remembers its place in the registry), the two favourite-place dialogs (name a bookmark of the view position; remove one from a sorted list), and an unused developer log window (nothing ever opens it).
- **Creature's eye** (creaturedlg.cpp): a floating 128 x 96 close-up that glides 16 px per tick towards what the selected creature is looking at. Its position is saved as "EyePosn".
- **Applets / kits** (applet.cpp): registry values Tool0..Tool19 ("OLE name|menu text|prompt|image digit") become kit menu items and toolbar buttons. Opening one connects through OLE automation. Game events go to the open kits as a 4-byte code (GetAppletEvent). CAOS TOOL registers a kit and APP: QUIT closes one.
- **DDE server "Vivarium"** (ddeserver.cpp): outside programs connect, send CAOS (EXECUTE runs it at once, POKE stores it), and request "Macro" (run the stored script and return its text output), "BrainActivity" (a brain dump of TARG) or "SysInfo" (14 statistics). Each connection has its own Macro.
- **Sprite galleries** (gallery.h, cgallery.cpp, gallery.cpp): pictures come from <id>.SPR files. Galleries are shared and reference-counted, unless "locked", which makes a private copy an object can draw on. Pixels load on demand into a 700000-byte LRU cache, with up to 10 files kept open. CImage draws with world wrap-around, fills, and writes text in the built-in 6x12 CHARSET.DTA font.
- **Sound manager** (soundmanager.cpp): DirectSound at 22 kHz 16-bit stereo, 32 slots (the slot number is the handle), a 512 KB LRU cache of WAV samples, delayed one-off sounds, controlled (looping) sounds with fade-out, and mute when the window loses focus. Hidden "Sonic" registry joke: every sound is replaced by one sample.
- **Event bar** (eventbar.cpp): the status bar. Panes 1-4 hold up to four CAOS "EVNT" alerts (double-click to scroll to the object and select it), pane 6 shows the selected creature's health % (chemical 59), and pane 7 the score.
- **Score** (score.cpp): hatched, laid, died, alive, plus a "population sum" (the population size added every 1200 ticks). The displayed score is laid*256 + sum, capped at 99999. Each change is sent to the kit in slot 8.
- **Records:** CCreatureRegister holds the ten strings of a creature's birth register (moniker, name, parents, birth time, birthplace, kit fields). COwner is an unused six-string record. CFavouritePlace stores a name and a view position.
- **Utilities:** CRegistry (HKCU read/write, HKLM read-only; Get* write defaults back), the moniker file paths (user folder first, then the main one; a "insert CD" fallback), the file Open/Save dialog for .exp files, and MyToolBar (buttons plus the speech combo box with a history of 10 phrases, saved with the world).
- **mfc_min.h / mfc_app.h:** stand-in declarations of MFC 4.0 with layouts that match MFC40.DLL byte for byte. **layout_check.h:** static_assert macros for sizes and offsets.

## New findings

| ID | Kind | File:function | Severity | Description |
|---|---|---|---|---|
| R-GE-01 | QUIRK | owner.cpp:COwner::COwner | low | Time format "%H:%S" is hours:seconds, not hours:minutes (typo; the register uses %H:%M). Nothing reads it. |
| R-GE-02 | QUIRK | filepaths.cpp:IsFileLocal | low | g_localFilePath is completed but never read; only the BOOL result is used. |
| R-GE-03 | QUIRK | filepaths.cpp:LocateFile | low | Every caller passes quiet = TRUE, so the whole "insert the CD" fallback is dead code. |
| R-GE-04 | BUG | registry.cpp:GetString | low | A value longer than the buffer counts as missing and is silently overwritten with the default. |
| R-GE-05 | QUIRK | registry.cpp:Set* / Get* | low | The HKLM key is opened KEY_READ, so every machine write (including the Get* "store default") fails silently. |
| R-GE-06 | QUIRK | score.cpp:Get | low | The `index == 4` branch does the same as the default (dead code). |
| R-GE-07 | BUG | applet.cpp:InstallApplet | medium | CAOS TOOL writes a 0xae-byte binary record, but LoadApplets reads "Tool<n>" as at most 64 bytes of '|' text, so the query fails and the kit never appears. The slot digit is count+'0', so from the 11th kit the name is "Tool:", "Tool;"..., which is never read. |
| R-GE-08 | BUG | applet.cpp:ParseAppletEntry | medium | No limit on the number or length of fields. More than 4 parts write through fields[4] (past the array). A long last part overruns the 1-byte m_image into m_state and the OLE pointer. Fewer than 4 parts leave m_image uninitialised. A bad registry entry can crash the game at start-up. |
| R-GE-09 | QUIRK | applet.cpp:LoadApplets (mainframe SetAppletState) | low | m_appletCount is never updated (always 0), so SetAppletState (used by TOOL and DDE) never finds any kit. |
| R-GE-10 | QUIRK | applet.cpp:ConnectApplet | low | The ShellExecute branch (program != NULL) is never used. It does not check the result and would count the program as open for ever. |
| R-GE-11 | QUIRK | applet.cpp:ConnectApplet | low | If the kit answers FALSE to the "opened" event, the OLE link stays connected but is not counted; closing it later decrements anyway, so m_openApplets can drift or go negative. |
| R-GE-12 | BUG | applet.cpp:CloseApplet | medium | APP: QUIT passes a script value with no range check (out-of-bounds m_applets access), and m_openApplets is decremented even for a closed slot, which bypasses the 4-kit limit. |
| R-GE-13 | BUG | logdialog.cpp:OnClose | low | The test is inverted (fd() == EOF means not open): an open Log.txt and the flash timer are left running. The code is unreachable (the dialog is never created). |
| R-GE-14 | QUIRK | logdialog.cpp:OnCopyLast | low | "Copy last" copies from the first visible line, not the last line. |
| R-GE-15 | BUG | tipdlg.cpp:GetNextTipString | low | A tips.txt that is empty or holds only comment lines (or a failing rewind) makes the loop spin for ever and freezes start-up. |
| R-GE-16 | QUIRK | creaturedlg.cpp:Update_0040a000 | low | Only dx is wrapped. Near the world seam m_x is compared with the unwrapped x, so the close-up snaps instead of gliding. |
| R-GE-17 | BUG | eventbar.cpp:Serialize | low | The loaded count is not checked against the 4 slots: a damaged world file overflows m_objects. |
| R-GE-18 | BUG | eventbar.cpp:AddObject | low | Not checked for NULL: "EVNT" with a null target stores NULL, and UpdatePanes dereferences it (crash). |
| R-GE-19 | BUG | ddeserver.cpp:DdeConversation::Request | medium | An unknown item name gives FindTopic NULL, and the handler is called through NULL. Any DDE client can crash the game. |
| R-GE-20 | BUG | ddeserver.cpp:SysInfo | medium | g_pointer is not checked: a SysInfo request with no creature selected dereferences NULL. |
| R-GE-21 | BUG | ddeserver.cpp:BrainActivity | medium | m_targ is not checked for NULL or for being a creature before ->m_brain. |
| R-GE-22 | QUIRK | ddeserver.cpp:~DdeServer | low | Globals are destroyed in reverse order, so the topics free their HSZs after DdeUninitialize, and open conversations are leaked at exit. Harmless. |
| R-GE-23 | BUG | cgallery.cpp:CGallery::Get | low | Galleries are shared by file + first index only: count is ignored (a smaller gallery is returned, so picture numbers past its end index out of bounds), and locked (private, drawn-on) galleries are not skipped. |
| R-GE-24 | BUG | gallery.cpp:AllocBits / PurgeOldest | medium | If no unlocked, not-just-used picture is cached, PurgeOldest calls PurgeBits on an uninitialised `victim`. A picture larger than 700000 bytes, or a cache full of locked pictures, makes AllocBits loop for ever. |
| R-GE-25 | QUIRK | gallery.cpp:FreeBits / Serialize | low | BITS_OWNED is never set anywhere, so the owned branches are dead code. |
| R-GE-26 | BUG | gallery.cpp:DrawString | low | No clipping: text running past the picture's edges writes outside its pixel buffer (heap corruption). |
| R-GE-27 | BUG | gallery.cpp:DrawString / TextWidth | medium | Characters are indexed as signed char, so codes 128..255 (accented letters in localised text) read glyphs and widths from before g_charset / g_charWidths. |
| R-GE-28 | BUG | soundmanager.cpp:LoadSample | low | If Lock fails, the newly created DirectSound buffer is leaked. |
| R-GE-29 | BUG | soundmanager.cpp:StartSlot | low | When DuplicateSoundBuffer or Play fails, the slot index is still returned as if the sound played (Play then marks a free slot as controlled). A failed duplicate leaves m_useCount raised for ever, so the sample can never leave the cache. |
| R-GE-30 | QUIRK | soundmanager.cpp:RemoveSample | low | Off-by-one check (`size < index` should be `>=`). Never triggered by the only caller. |
| R-GE-31 | BUG | soundmanager.cpp:SetLevels / IsFinished / Stop | low | Handles are bare slot numbers; the per-slot unique id is never compared. After StopAll/Mute a handle can point to an empty slot with a released buffer, or to another sound that later reused the slot. |
| R-GE-32 | BUG | soundmanager.cpp:Stop (fade) | low | For a volume within 14 units of silence, the fade step (-10000 - vol) / 15 is 0, so a looping sound never stops and holds its slot until StopAll. |

## Pre-existing tags / comments that are wrong or need explaining

- **ddeserver.h header (line 2)** says "POKE sets and starts its script, EXECUTE only sets it". The F14 note in ddeserver.cpp shows it is the other way round: XTYP_EXECUTE starts the script and XTYP_POKE only stores it. The member comments on DdeConversation::Poke/Execute follow the (swapped) function names.
- **score.h**: "Notify ... (not reconstructed yet, declared only)" is out of date; score.cpp reconstructs it.
- **soundmanager.h**: "reconstruction in progress" and several "(not reconstructed yet)" notes (Sample, SoundSlot, SoundManager ctor/dtor, LoadSample, StartSlot, SampleFileSize) are out of date; all are in soundmanager.cpp.
- **sfcapp.cpp InitSound** (not my file) says "512-sound cache". SetCacheSize takes kilobytes, so it is a 512 KB cache.
- **sfcdoc.cpp UpdatePopulationScore** (not my file) says it "records" the population as score item 4. It *adds* it (Add), so item 4 is a running sum.
- **favouriteplace.h**: "two WORDs (probably the position)" is confirmed: they are the view scroll position passed to CWorldWnd::ScrollTo.
- **gallery.h CGallery::m_index**: "gallery number in the file" is really the index of the gallery's first picture (the constructor seeks to index*8+2).
- **creatureregister.h m_unknown04**: "not touched by any CCreatureRegister member" is true, but Creature's constructor stores the creature's own address there (it is never saved).
- **mfc_min.h CTime note (D19)** mentions a crash "when the world's first COwner was built". Nothing in the game names COwner (MFC could only create one from a file that names the class). The constructor in question was probably CCreatureRegister's, which also calls CTime::GetCurrentTime. Worth checking.
- **QUIRK-9** (applet.cpp): besides the copied stack garbage, the InstallApplet binary record cannot be read back by LoadApplets at all (see R-GE-07).

codegen unchanged (objects): game
