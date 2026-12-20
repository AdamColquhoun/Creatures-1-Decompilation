# SCI - Science Kit (kits/sciencekit/src)

## Summary
The Science Kit is a Creatures 1 applet: a tabbed window (MFC property sheet) that
talks to the running game through OLE automation (SfcDispatch -> "SFC.OLE"; the game
calls back through CToolOLE "Science.OLE" when another creature is selected). Each tab
owns one or more game "macros" (CAOS script runners) and sends short CAOS scripts:
- Genetics: "dde: getb monk" (moniker as hex, decoded to 4 letters), "dde: putv gend"
  ("1|" male / "2|" female), "dde: gene" (14 gene counts "n|..." from Creature::GetGeneCounts).
- Scanner / Decision: brain queries in macro mode 2 (CBrain::Query; the script text is
  not run), replies are one character per neuron offset by '0'; "dde: cell ..." for one neuron.
- Monitor: "inst,dde: putv chem N,...,endm" polls chemical levels (one "n|" per line); chemical themes kept in the registry.
- Injections: "inst,chem <100+medicine> <dose/8>,endm" adds a medicine chemical (100-106).
Shared helpers: DIB / palette / sprite drawing, DirectSound sound manager, registry
wrapper, number parser. mfc_min.h / mfc_app.h are a layout-exact MFC 4.0 subset.
All 47 files got an overview, per-function comments and inline notes; mfc_*.h only got
an overview and section comments.

## Findings
| ID | Kind | File:function | Severity | Plain-English description |
|----|------|---------------|----------|---------------------------|
| R-SCI-01 | QUIRK | propsheet.cpp:OpenLink | low | Result of the "no creature selected" question is ignored; pressing Cancel still sets the pages up. |
| R-SCI-02 | QUIRK | propsheet.cpp:InitMacro | low | If destroying the old macro fails it returns 0 and forgets the old macro (left in the game). |
| R-SCI-03 | QUIRK | propsheet.cpp:WindowProc | low | Activation by keyboard pauses the kit until the mouse touches it; losing focus pauses nothing. |
| R-SCI-04 | QUIRK | sciencesheet.cpp:OnSize | low | Restore branch tests m_pagePaused instead of m_iconPaused, so minimise/restore pausing can get out of step. |
| R-SCI-05 | QUIRK | dib.cpp:Load | low | Assumes a 40-byte header and 256 colours; ignores the file's pixel offset. |
| R-SCI-06 | BUG | dib.cpp:GetPixelAddress | low | Negative x / y are not rejected; returns an address outside the picture. |
| R-SCI-07 | BUG | dibstatic.cpp:MakeBitmap | low/medium | CreateDIBSection result not checked; on failure pixels are written through NULL. |
| R-SCI-08 | BUG | phasedsprite.cpp:SerializeFrames | low | Frame sizes from the file are not checked against the buffer; a bad file overflows it. |
| R-SCI-09 | BUG | sprite.cpp:Draw | low | No check that the sprite fits in the destination picture. |
| R-SCI-10 | QUIRK | registryhandler.cpp:Get* (machine TRUE) | low | Writing the default back to the read-only machine key silently fails. |
| R-SCI-11 | QUIRK | soundmanager.cpp:~SoundManager | low | Primary sound buffer never released; DirectSound not released if set-up failed half way. |
| R-SCI-12 | QUIRK | soundmanager.cpp:Stop | low | Fade step uses integer division and can be 0, so the sound never fades out or is freed. |
| R-SCI-13 | QUIRK | scannerpage.cpp:LoadLobeScript | low/medium | The script "inst,setv var0 1,endm" never runs in mode 2; brain is queried for outputs, not states. |
| R-SCI-14 | BUG | monitorpage.cpp:OnInitDialog | low | m_selection is uninitialised and used as list indices; a garbage chemical number may be sent. |
| R-SCI-15 | QUIRK | monitorpage.cpp:OnRemove | low | Theme 0 (the custom slot) can be removed; the next theme then gets overwritten. |
| R-SCI-16 | BUG | monitorpage.cpp:MakeChemicalsFile (also SaveThemes, LoadChemicals) | low | Registry Open not checked; an uninitialised path buffer is then used with strcat. |
| R-SCI-17 | QUIRK | injectpage.cpp:LoadSettings | low | Default for "Chemical" is the never-initialised m_chemical, so garbage is written to the registry on first run (then clamped to 0 for the session). |
| R-SCI-18 | QUIRK | chromosonepage.cpp:UpdateBrain | low | "Total genes" leaves out lobe, half-life, initial-concentration, stimulus and genus genes, so it is lower than the real total. |
| R-SCI-19 | QUIRK | chromosonepage.cpp:LoadPicture | low | Called before LoadSpriteFile, so the first animation frame is drawn from an empty sprite; it appears 85 ms later. |

## Pre-existing tags
- monitorpage.h "OnAdd ignores DoModal's result (a cancelled dialog's text counts too)": wrong in practice - MFC does not run UpdateData on Cancel, so m_name stays "" and nothing is added. Explained in monitorpage.cpp.
- injectpage KQUIRK-2 (OnVScroll NULL pScrollBar): correct; added a plain explanation (only a synthetic WM_VSCROLL with no control crashes; the real slider always passes itself).
- injectpage ORIGINAL BUG "LoadInjectScript shifts m_amount in place": real but harmless in practice ("Go" needs a fresh slider drag, which resets m_amount); explained.
- chromosonepage "ReadMoniker makes a NEW macro each call": explained (one leaked script runner per creature change until the kit closes).
- Sample::~Sample / DeleteSample notes: explained; the DeleteSample dangling-pointer consequence is unreachable.

codegen unchanged (objects): sciencekit
