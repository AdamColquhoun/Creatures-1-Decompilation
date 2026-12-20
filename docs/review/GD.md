# Unit GD: the MFC application framework (game/src)

Files: sfcdoc.cpp/.h, sfcapp.cpp/.h, sfcview.cpp/.h, sfcole.cpp/.h, mainframe.cpp/.h, worldwnd.cpp, worldrect.cpp, mapdata.cpp/.h

## Summary

- **SFCApp** is the program object. It reads the registry settings: speech sounds, the hidden "Privileges" switch ("doctor" turns on developer mode, "skirty" gives level 1), and the "Sonic" voice set (barney / bibble / nilnil). It finds the 8 game folders and creates the document template. Run on its own, Creatures.exe only registers its OLE server and quits; the world runs only when the game is started through OLE. OnIdle never sleeps, so the idle count measures spare CPU speed.
- **SFCDoc** is the world. It owns the global object lists and the game loop: Tick() runs on every 90 ms timer tick. Scripts, brains (every 4th creature per tick) and instincts run on every tick. The rest is spread over a 16-step cycle: message / stimulus queues, senses, attention, object updates, and a "slow tick". The slow tick runs infections and the biochemistry every 128 ticks.
- SFCDoc also loads and saves world.sfc (its layout is documented in Serialize) and keeps two backups: TempBu\ holds the latest save and Backup\ the one before. It auto-saves every 6000 ticks (about 9 minutes). It exports creatures to .exp files (the creature leaves this world) and imports them back (the file is then deleted). It handles most world menu commands and builds the default scripts of a new world.
- **SFCView / CWorldWnd** show the world. CWorldWnd draws into an off-screen 8-bit DIB and copies it to the window. The world is 8352 x 1200 pixels and wraps around left to right. The view can follow the selected creature, smoothly or by jumping. The scroll bars work as "nudge" controls centred on the current position. The game mutes itself in the background unless CAOS asked for sound always.
- **worldrect.cpp** has the rectangle helpers for the wrap-around world.
- **CMainFrame** is the main window. Its WM_TIMER drives Tick(). It keeps the applet-kit table, rebuilds the Creatures menu, localises the menu titles and hides the developer menus.
- **CSfcOLE** ("SFC.OLE") is the automation object the kits use to create script runners ("macro holders"), load CAOS into them and run them. A holder's handle is its raw memory address.
- **MapData** holds the rooms (floor areas), ground heights, the 100 bacteria strains, the climate tables and the background gallery.

## New findings

| ID | Kind | File:function | Severity | Description |
|---|---|---|---|---|
| R-GD-01 | BUG | sfcdoc.cpp:SaveObjectPicture | low | With object NULL and no creature selected, GetRect is called through a NULL pointer (DDE PICT request). |
| R-GD-02 | BUG | sfcdoc.cpp:SelectPopulation | low | Index is not checked against g_population's size, and UpdatePopulation returns without disabling an out-of-range item, so a stale Creatures-menu item can read past the end of the array. |
| R-GD-03 | QUIRK | sfcdoc.cpp:OnUpdateImport | low | Import is limited to 8 creatures although the menu has 13 slots; ImportCreature itself does not check the limit. |
| R-GD-04 | QUIRK | sfcdoc.cpp:OnWhichNorn | low | Fires the script with a NULL owner when no creature is selected. |
| R-GD-05 | BUG | sfcdoc.cpp:OnInfect | low | No check that a creature is selected: Infect(NULL) dereferences NULL. |
| R-GD-06 | BUG | sfcdoc.cpp:AddFavourite / RemoveFavourite | low | The result of GetFavouriteMenu() is used without a NULL check. |
| R-GD-07 | QUIRK | sfcdoc.cpp:BuildFavouriteMenu (also mainframe.cpp:LocaliseMenu) | low | In this build the exit stub returns, so execution carries on and uses the NULL menu (the original exited). |
| R-GD-08 | BUG | sfcdoc.cpp:RunBrains | medium | g_brainSlot takes 5 values (0..4) with a stride of 4: creatures at index 4, 8, 12 run their brain twice per cycle, the others once. Brain speed depends on a creature's place in the list. |
| R-GD-09 | BUG | sfcdoc.cpp:On59394 | medium | The speech text (combo box with no length limit) is wsprintf'd into a 128-byte stack buffer: typing more than 127 characters overflows it. |
| R-GD-10 | QUIRK | sfcdoc.cpp:CopyFiles | low | ::CopyFile never throws, so the CATCH block is dead and backup copy failures go unnoticed. |
| R-GD-11 | QUIRK | sfcdoc.cpp:AutoSave | low | RotateBackup runs twice per auto-save (OnSaveDocument calls it too). |
| R-GD-12 | QUIRK | sfcdoc.cpp:OnWeb | low | The last character of the install folder is always cut off, backslash or not, so the working folder is wrong if the registry value lacks the trailing backslash. |
| R-GD-13 | QUIRK | sfcdoc.cpp:DeleteContents | low | A NULL entry in g_objects or g_sceneryList would make the delete loop spin for ever. |
| R-GD-14 | QUIRK | sfcdoc.cpp:DeleteContents | low | g_mapData is deleted but not set to NULL (dangling until replaced). |
| R-GD-15 | BUG | sfcdoc.cpp:OnSaveDocument | medium | The result of CDocument::OnSaveDocument (which catches its own errors and returns FALSE) is ignored and TRUE is always returned. Failed saves count as successes: OnCloseDocument never warns, and AutoSave copies the bad file into TempBu\. |
| R-GD-16 | QUIRK | sfcdoc.cpp:OnOpenDocument | low | The failure paths do not undo the set-up (timer stays stopped, m_ready stays FALSE); harmless in practice. |
| R-GD-17 | QUIRK | sfcdoc.cpp:OnSaveDocument | low | Developer save blanks favourite names 1..5 but not m_favouriteCount or the menu. |
| R-GD-18 | QUIRK | sfcdoc.cpp:Serialize | low | m_favouriteCount is only ever raised on load, never reset, so it carries over from a previously loaded world. |
| R-GD-19 | BUG | sfcdoc.cpp:Serialize | low | Counts read from the file are not checked against the arrays (320 g_macros, 16 m_list54): a damaged world file overflows them. |
| R-GD-20 | QUIRK | sfcapp.cpp:message map | low | The Tip of the Day command is listed twice; the second entry is dead. |
| R-GD-21 | BUG | sfcapp.cpp:InitInstance | medium | If the Shell Folders key or the "Personal" value can't be read, an uninitialised stack buffer becomes the game folder; strcat has no room check either. |
| R-GD-22 | QUIRK | sfcapp.cpp:WriteUninstallString | low | No length check when appending "\Remove.exe" to the 256-byte buffer; a trailing backslash gives a double backslash. |
| R-GD-23 | QUIRK | sfcapp.cpp:SetupDirectories | low | The write branch is dead code (the only call passes FALSE), and fragile: unchecked strcpy, cut at the first '.', and a backwards loop with no lower limit. |
| R-GD-24 | QUIRK | sfcapp.cpp:OnIdle | low | Always returns TRUE, so the program never sleeps and keeps a CPU core busy (this is what makes the idle count a speed measure). |
| R-GD-25 | QUIRK | sfcview.cpp:~SFCView | low | m_worldWnd is dereferenced before its NULL check. |
| R-GD-26 | BUG | sfcole.cpp:CreateMacro | medium | The mode from the kit is not range-checked, but it indexes a 5-entry handler table (a call through a garbage pointer). A holder without a macro is leaked. |
| R-GD-27 | BUG | sfcole.cpp:LoadMacro / RequestMacro / ExecuteMacro | medium | The holder handle (a raw pointer) is trusted without a lookup: a stale or wrong handle means use-after-free or a wild pointer. |
| R-GD-28 | BUG | sfcole.cpp:ExecuteMacro | medium | Calls Handle(NULL); for mode 1 or 2 holders the handler reads request->m_text through NULL and the game crashes. |
| R-GD-29 | QUIRK | mainframe.cpp:message map | low | The applet command range is 0x8086..0x808f (10 ids), but the applet table and GetMessageString handle 20. |
| R-GD-30 | BUG | mainframe.cpp:OnLearnAllWords | low | g_pointer is not checked and there is no update handler: a NULL dereference when no creature is selected. |
| R-GD-31 | BUG | worldwnd.cpp:Resize | low | If CreateDIBSection fails, the view rectangle still grows, and rendering writes outside the (NULL or old, smaller) bitmap. |
| R-GD-32 | BUG | worldwnd.cpp:Resize / RenderWorld | low | A window taller than the world gives a negative view top; below -150 the background row index becomes -1 (out-of-bounds tile read). |
| R-GD-33 | BUG | worldwnd.cpp:RealizePalette | low | GetDC is not released when the palette handle is NULL (a DC leak). |
| R-GD-34 | BUG | worldwnd.cpp:RenderWorld | medium | index[640] / plane[640] are filled without a bound check: more than 640 visible entities overflow the stack arrays. |
| R-GD-35 | QUIRK | worldwnd.cpp:ScrollTo | low | No return after JumpTo when smooth scrolling is off, so a stale smooth-scroll state is set up. |
| R-GD-36 | QUIRK | worldrect.cpp:IntersectWorldRect | low | In the case "only b crosses the seam", the horizontal clip is written to b, so the callers redraw the full view width (correct but slower). |
| R-GD-37 | BUG | mapdata.cpp:~MapData | low | m_background->Release() has no NULL check; uninitialised after a failed load through the empty constructor. |
| R-GD-38 | BUG | mapdata.cpp:Serialize | low | The room count read from the file is not checked against the 40 room slots. |
| R-GD-39 | BUG | mapdata.cpp:GetBand | medium | `x < s_bands[0]` with s_bands[0] = 0 means band 0 for every real x, so the climate never varies across the world. A negative x walks past the end of s_bands. |
| R-GD-40 | QUIRK | mapdata.cpp:FindRoomIndexUnder | low | Compares against a fixed 9999 instead of the best so far, so it returns the first room spanning x, not the nearest (the room number in the kits' status text). |

Totals: 21 BUG, 19 QUIRK.

## Pre-existing tags / notes that needed explaining

- sfcdoc.h, `g_brainSlot`: "which quarter of g_creatures RunBrains handles (0..4)". The range 0..4 is five slots, not four; this is the root of R-GD-08 and is not flagged as a bug there.
- sfcdoc.h, `g_0043b064 = atoi("4")`: still unidentified. I noted that it may be the same "4" as g_versionMinor; this is a guess.
- worldrect.cpp, IntersectWorldRect, "(as the original does)": correct, but it did not say what this causes; R-GD-36 explains it.
- worldwnd.cpp, QUIRK-6 (SyncPalette reads junk on the first call): fine as it is. CreateBitmap has the same unchecked GetPaletteEntries pattern.
- mainframe.cpp, QUIRK-3 (menu ids past 13 norns): fine as it is.

codegen unchanged (objects): game
