# BRK - Breeder's Kit (kits/breederskit/src, 46 files)

## Summary

Breeder's Kit (BreedersKit.exe) is a small MFC program that the game starts through OLE. It opens a tabbed
window (CSexSheet, derived from the shared CPropSheet). The window starts with a cover picture, then connects to the
game's "SFC.OLE" automation object and adds two tabs:
- **Fertility page.** Every second it runs a CAOS script ("inst,dde: putv chem A,dde: putv chem 13,dde: putv chem C,
  dde: putv chem 65,dde: putv chem 59,endm", where A/C depend on the sex: female 63/66, male 64/59) in a mode-1 script
  holder. It shows the five chemical levels as a scrolling graph, three marker bars and a growing-baby animation
  for a pregnant female (chemical 66 is the pregnancy chemical). The sex comes from "dde: putv gend". A change of
  selected creature is detected by polling "dde: getb monk".
- **Aphrodisiac shop page.** It reads a catalogue file "Aphro" (CShopItem records: stock, CAOS script, picture,
  name, description). Inject sends the product's script with SendMacro (a mode-0 holder) and uses up one unit
  of stock. The catalogue is written back when the page closes.

A third page, CPregnancyPage, is built but never added. It is a developer test bench that rebuilds Preg1.spr and
Pregnancy.spr and sweeps a demo level. The kit also exposes its own OLE object "Sex.OLE" (CToolOLE), through which
the game sends events (pause toggle, new creature, close, applet number). Closing sends "inst,app: quit <n>,endm".
The support classes are the same as in the other kits: CDIB/CDIBPal/CDIBStatic (bitmaps and palettes), CSprite/CPhasedSprite,
CGauge (a needle meter that is new in this kit but unused in the visible pages), SoundManager (loops the "kitb" theme
only) and CRegistryHandler (HKCU settings, HKLM game paths).

## New findings

| ID | Kind | File:function | Severity | Description |
|----|------|---------------|----------|-------------|
| R-BRK-01 | QUIRK | breederskitapp.cpp:PlayMusic | low | It does not check whether the music is already playing. Two resume events in a row start a second copy, and that copy's handle is lost, so it can never be stopped. |
| R-BRK-02 | BUG | toolole.cpp:Communicate | low | The app's m_sheet is used without a check. A game event that arrives before the sheet exists, or after ExitInstance deleted it, calls through a NULL or freed pointer. |
| R-BRK-03 | BUG | propsheet.cpp:OnInitDialog / OnTimer / OnDestroy | low | SetTimer(m_timerId++) creates the timer with the old id, but OnTimer compares against the incremented id. So g_soundManager->Update() never runs, and OnDestroy kills the wrong id. Nothing audible is lost in this kit, because it only plays looping music that it stops itself. |
| R-BRK-04 | QUIRK | propsheet.cpp:OnClose/SendMacro | low | While closing, SendMacro keeps its temporary game-side script holder, and nobody ever frees it. |
| R-BRK-05 | QUIRK | propsheet.cpp:GetMainDirectory | low | The path buffer is only 96 bytes. A longer install path makes the query fail, the kit falls back to C:\ without any warning, and it cannot find its art or sounds. |
| R-BRK-06 | QUIRK | propsheet.cpp:InitMacro | low | If DestroyMacro fails, InitMacro returns 0 and the caller loses its only copy of the old handle, so that holder leaks in the game. |
| R-BRK-07 | BUG | propsheet.cpp:LoadScript | low | strcpy into m_buffer without a NULL check or length check. If OpenLink failed after connecting, the buffer was never allocated and this writes through a NULL pointer. |
| R-BRK-08 | BUG | propsheet.cpp:SendMacro | low | Same unchecked strcpy. OnClose calls it whenever the OLE link exists, even if the buffer was never allocated. After OnDestroy the pointer is left dangling. |
| R-BRK-09 | QUIRK | propsheet.cpp:OnEvent2 | medium | The game's pause toggle (event 9) is ignored while the window has paused itself. After that, m_paused can be the opposite of the game's real state. |
| R-BRK-10 | QUIRK | sexsheet.cpp:OnSize | medium | Any resize or restore that is not a minimize un-pauses the pages, even when the pause came from WindowProc's auto-pause. The next mouse move then toggles them back to paused while the caption says they are running, and the shop's Inject button silently stops working. |
| R-BRK-11 | BUG | dibstatic.cpp:MakeBitmap | medium | The result of CreateDIBSection is not checked. On failure the memcpy writes to address 0, and the function returns TRUE anyway. |
| R-BRK-12 | BUG | dib.cpp:Load | low | The loader assumes a full 256-entry palette right after a 40-byte header and never seeks to bfOffBits. It also does not check "BM" or the compression field. A valid .bmp with a shorter palette loads with the wrong pixels. |
| R-BRK-13 | QUIRK | dib.cpp:GetPixelAddress | low | Negative x or y are not rejected, so the function returns an address outside the buffer instead of NULL. |
| R-BRK-14 | QUIRK | dib.cpp:ScrollBits | low | Both branches end up identical, so the image always shifts left whatever the sign of the offset. |
| R-BRK-15 | BUG | dib.cpp:FillRect | low | A rectangle that runs past the right or bottom edge makes GetPixelAddress return NULL, and memset then writes to address 0. |
| R-BRK-16 | QUIRK | weightfont.cpp:Create | low | The weight index is not range-checked: anything above 4 reads past m_weights. |
| R-BRK-17 | QUIRK | sprite.cpp:LoadFile | low | The extension test is case-sensitive, so ".BMP" is rejected. |
| R-BRK-18 | QUIRK | sprite.cpp:LoadSerialized | low | It always returns TRUE. A truncated file throws an exception that is not caught here, and the sizes read from the file are trusted. |
| R-BRK-19 | BUG | sprite.cpp:Draw | medium | There is no clipping or bounds check against either image. A sprite that sticks out of the destination, or a clip rectangle larger than the sprite, causes a NULL dereference or reads and writes outside the buffers. |
| R-BRK-20 | QUIRK | phasedsprite.cpp:SerializeFrames | low | The frames are read into the shared block without checking that they fit in m_bitsSize. |
| R-BRK-21 | BUG | phasedsprite.cpp:LoadFrames | low | A frame that fails to load is neither stored nor deleted, so it leaks. Its slot stays NULL, and a later Draw of that frame crashes. |
| R-BRK-22 | QUIRK | phasedsprite.cpp:Draw | low | Only the upper bound of the frame number is checked. A negative frame other than -1, or Draw(-1) on an empty animation, reads outside the list. |
| R-BRK-23 | BUG | registryhandler.cpp:~CRegistryHandler | low | m_hMachine and m_hUser are never initialised, but the destructor always passes both to RegCloseKey. This affects objects that only used OpenUser (CPropSheet's m_registry) or whose Open failed. |
| R-BRK-24 | QUIRK | registryhandler.cpp:Open | low | When the user key opens but the machine key does not, Open returns FALSE and leaves the user key open. |
| R-BRK-25 | QUIRK | sample.cpp:~Sample | low | The destructor would free a COM DirectSound buffer with operator delete instead of Release(). It never runs on a live buffer, because DeleteSample clears m_buffer first. |
| R-BRK-26 | QUIRK | soundmanager.cpp:~SoundManager | low | The primary buffer is never released explicitly. If initialisation fails partway, the DirectSound device is never released either. |
| R-BRK-27 | BUG | soundmanager.cpp:LoadSample | low | When Lock fails, the new DirectSound buffer is never released (a leak). |
| R-BRK-28 | QUIRK | soundmanager.cpp:DeleteSample | low | Duplicates that are still playing keep a pointer to the deleted sample. A later StopSlot then decrements m_useCount in freed memory. The current callers avoid this. |
| R-BRK-29 | QUIRK | soundmanager.cpp:RemoveSample | low | Off-by-one bound check: index == size is accepted. No caller passes it. |
| R-BRK-30 | QUIRK | gauge.cpp:OnCreate | low | Assumes the sprite has at least two frames. |
| R-BRK-31 | QUIRK | fertilitypage.cpp:OnInitDialog | low | In the frame table, heights 96..99 map to frame 9 but 100 and above map to frame 8, so the baby picture can step back one frame. |
| R-BRK-32 | QUIRK | fertilitypage.cpp:CreatePictures | low | Each picture keeps a pointer (m_pColors) to the colour table, which is deleted right afterwards. The pointer dangles but is not used again. |
| R-BRK-33 | BUG | fertilitypage.cpp:LoadPalette | medium | It returns -1 when the registry key cannot be opened, which counts as success, so the pictures get an unfilled colour table with random colours. The same code is in pregnancypage.cpp, where it is already tagged as an ORIGINAL QUIRK. |
| R-BRK-34 | BUG | fertilitypage.cpp:LoadPalette (and pregnancypage.cpp) | medium | strcat of "palette.dta" into the 96-byte path overflows the stack buffer when the palette folder path is longer than 84 characters. |
| R-BRK-35 | QUIRK | fertilitypage.cpp:DrawGraph/UpdateValues | low | The pregnant-female graph value is scaled with bar 3's table (table 4), not the graph's (table 0). It can exceed the graph height and give a clip rectangle with a negative top. |
| R-BRK-36 | QUIRK | fertilitypage.cpp:UpdateValues | low | The bar 2 formula mixes pixel heights from different scales and then scales them a second time, so the bar never gets near the top. |
| R-BRK-37 | QUIRK | fertilitypage.cpp:UpdateValues | low | Pregnancy is detected only when bar 3 rises above its all-time maximum since InitDisplay. A later pregnancy is not shown until it beats the earlier peak. |
| R-BRK-38 | QUIRK | pregnancypage.cpp:LoadSprites | low (dormant) | Each time the page opens it would overwrite Preg1.spr and Pregnancy.spr, and with Preg1.spr missing it would corrupt the file the Fertility page needs. Dormant because the page is never added. |
| R-BRK-39 | QUIRK | pregnancypage.cpp:LoadPregSprites | low (dormant) | SerializeFrames replaces the ten frames from LoadBitmaps without deleting them, so they leak. |
| R-BRK-40 | QUIRK | pregnancypage.cpp:SaveSpriteFile | low | The header count is written as 2 although only one animation follows. Readers skip the count. |
| R-BRK-41 | BUG | addobjectpage.cpp:SaveItems | medium | The "Aphro" catalogue is rewritten from memory even if LoadItems failed or stopped partway, so products are lost for good when the kit closes. |
| R-BRK-42 | QUIRK | addobjectpage.cpp:OnInitDialog/LoadItems | low | OnPaint is called directly, outside WM_PAINT, and its Default() passes the current message (WM_INITDIALOG) on to DefWindowProc again. Harmless. |

14 BUG, 28 QUIRK.

## Pre-existing tags that were wrong or needed explaining

- propsheet.cpp / propsheet.h ORIGINAL QUIRK on m_timerId ("never initialised ... OnTimer compares it"): this note misses the more important effect. Because of the post-increment, OnTimer can never match the timer, so the sound manager's Update never runs (now R-BRK-03).
- pregnancypage ORIGINAL QUIRK "CreatePictures takes LoadPalette's -1 as success": the effect is a palette of uninitialised memory, which is better classed as a bug. I flagged the identical code in fertilitypage as R-BRK-33 and added a plain-English note in pregnancypage.
- fertilitypage ORIGINAL QUIRK "LoadSprites ignores both results": in practice a missing Fertility.spr or Pregnancy.spr makes CreatePictures read empty frame lists and crash. I added an explanation in OnInitDialog.
- dibstatic.cpp ORIGINAL BUG in FillBackground: correct. In plain words, the fill rectangle is always empty, so the function draws nothing.
- soundmanager.cpp KQUIRK-1 is labelled "(ORIGINAL BUG, kept)": the bug label fits, because writing past m_slots[31] corrupts m_nextId, m_initialised and m_queue.

codegen unchanged (objects): breederskit
