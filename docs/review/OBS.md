# OBS: Observation Kit (observation.exe), kits/observation/src/

## Summary

observation.exe is the Creatures 1 "Observation Kit" (window title "Overview"). Creatures.exe opens
it through OLE: it creates the kit's "OVERVIEW.OLE" object (CToolOLE) and sends it 4-byte event
codes. The kit's main window, COverviewSheet, connects back to the game's "SFC.OLE" object 30 ms
after start-up and adds two pages: the creature list (CDetailsPage) and the alert options
(COptionsPage).
Every 3 s the list sends "inst,dde: getb ovvd,endm" through a mode-1 macro holder. The game replies
with one '&'-separated record per creature, each with ten '|'-separated fields: name, moniker,
sex, age, pregnancy, life force, medical, room, x, y. The kit keeps eight fields of at most 13
creatures, matches the rows by moniker, and shows optional alert boxes (pregnancy, birth soon,
life force below the warn level).
Closing sends "inst,app: quit 6,endm". The rest is shared plumbing: CRegistryHandler, SfcDispatch,
CPaletteBitmap, and some AppWizard left-overs that never run (CAboutDlg, CObservationDlg).
Main problems:
- RefreshList fills rows from the wrong array index. It can show wrong data, never insert new
  creatures and finally corrupt memory.
- The kit closes itself whenever the selected creature dies.
- The 1 KB reply buffer lets GETB OVVD overflow inside the game once there are many creatures.
- The saved alert settings are ignored until the Options tab has been opened.

## New findings

| ID | Kind (BUG/QUIRK) | File:function | Severity (high/medium/low) | Plain-English description |
|----|------|---------------|----------|---------------------------|
| R-OBS-01 | BUG | detailspage.cpp:CDetailsPage::RefreshList | high | Rows are filled from m_creatures[item] (row number) instead of m_creatures[r] (matching record), and new rows are inserted from m_creatures[row count]. When the creature order changes, rows show other creatures' data and alerts name the wrong creature. A new creature out of row order is never inserted, and a wrong row is added each poll. Past 13 rows, reads and writes go beyond the 13-entry arrays (memory corruption). |
| R-OBS-02 | BUG | overviewsheet.cpp:COverviewSheet::OnEvent2 | medium | Event 2/8 (nothing selected, or the selected creature died) closes the kit, copied from the per-creature kits. The Observation Kit watches all creatures, yet it vanishes exactly when the selected norn dies. |
| R-OBS-03 | BUG | overviewsheet.cpp:COverviewSheet::OpenLink | medium | The reply buffer is only 0x400 bytes. GETB OVVD writes roughly 45 bytes plus the name per creature, unchecked (game R-GC-13), so with about 18-20 creatures the game's copy of the string overflows: heap corruption in Creatures.exe. |
| R-OBS-04 | BUG | optionspage.cpp:COptionsPage::COptionsPage / OnInitDialog | medium | The list reads the alert flags from the options page, which holds hard-coded defaults until its tab is first opened. Saved settings (e.g. Message Box on) are therefore ignored in a new session. When the tab is first shown, the check boxes are filled before the saved values are loaded, so a box and its setting can be opposite after a click. |
| R-OBS-05 | BUG | overviewsheet.cpp:COverviewSheet::OnDestroy | low | m_buffer is never initialised. If the window closes before OpenLink allocates it (within 30 ms, or after a failed connect), SysFreeString frees a garbage pointer. |
| R-OBS-06 | BUG | overviewsheet.cpp:COverviewSheet::OnClose | low | If the game closes the kit while an alert box is open, the disabled main window survives the OLE release. Closing it later sends APP: QUIT 6 for an already closed slot, so the game's open-kit counter drifts (as R-INJ-02). |
| R-OBS-07 | BUG | overviewsheet.cpp:COverviewSheet::OnEvent2 | low | While auto-paused (window activation), the game's pause toggle is dropped, so m_paused gets out of step. The next "play" event then freezes the list and shows the paused title while the game runs. |
| R-OBS-08 | BUG | registryhandler.cpp:CRegistryHandler::~CRegistryHandler | low | Key handles are not initialised; after OpenUser (the sheet) or a failed Open, RegCloseKey gets garbage (as R-INJ-32). |
| R-OBS-09 | QUIRK | detailspage.cpp:CDetailsPage::RefreshList | low | A dead creature's life-force field is the "dead" text. atoi gives 0, so with message boxes on it raises a near-death alert every 30 s while its body remains. |
| R-OBS-10 | QUIRK | detailspage.cpp:CDetailsPage::RefreshList | low | Pregnancy is tested against the English strings "N/A" / "No". With a translated game, every creature counts as pregnant. A zero pregnancy chemical (game R-GA-33) also counts as pregnant. |
| R-OBS-11 | QUIRK | detailspage.cpp:CDetailsPage::RefreshList | low | Alert flags are kept per list row, not per creature, so they shift when rows are deleted. The delete loop also skips the row after each deleted one. |
| R-OBS-12 | QUIRK | detailspage.cpp:CDetailsPage::RefreshList | low | Alert boxes run DoModal inside WM_TIMER. The poll timer keeps firing in their message loop, so the refresh re-enters itself and boxes can stack; only the near-death box has a guard. |
| R-OBS-13 | QUIRK | detailspage.cpp:CDetailsPage::ReadCreatures | low | At most 13 creatures are read; the rest are silently missing from the list and get no alerts. |
| R-OBS-14 | QUIRK | detailspage.cpp:CDetailsPage::RefreshList | low | The pregnancy / birth flags are only reset inside the "alert on pregnancy" test (at stage "2"). With that alert off, each row gets the birth alert only once. A stage skipped between polls means no alert. |
| R-OBS-15 | QUIRK | overviewsheet.cpp:COverviewSheet::OnInitDialog | low | The saved active page is restored before the list and options pages exist, so it never applies and the kit always opens on the cover. |
| R-OBS-16 | QUIRK | overviewsheet.cpp:COverviewSheet::WindowProc | low | Activating the kit with the keyboard "pauses" it: the list and alerts stop and the title says paused until the mouse moves over it (visible here, unlike the Injector's R-INJ-08). |
| R-OBS-17 | QUIRK | detailspage.cpp:CDetailsPage::OnTimer | low | Every timer, including the per-row 30 s re-arm timers, triggers a full poll. While frozen, re-arm timers keep firing and rows stay disarmed. |
| R-OBS-18 | QUIRK | detailspage.cpp:CDetailsPage::ReadCreatures | low | A failed script load (or closing) yields an empty reply, which clears the whole list. A failed request keeps the old data. A new macro holder is made for every poll. |
| R-OBS-19 | QUIRK | overviewsheet.cpp:COverviewSheet::OnTimer | low | OpenLink's result is ignored: after a failed connection the kit stays open with only the cover page. |
| R-OBS-20 | QUIRK | observationapp.cpp:CObservationApp::CObservationApp | low | Changes directory (with a possible message box) during global construction, for no purpose. The 'wait' string and m_unknownD4 are unused, and the sheet's pages are never deleted. |
| R-OBS-21 | QUIRK | registryhandler.cpp:CRegistryHandler::GetString | low | A value longer than the buffer reads as missing and is replaced by the default (as R-INJ-33). |
| R-OBS-22 | QUIRK | alertdlg.cpp:CAlertDlg::CAlertDlg (also CCoverPage) | low | m_bitmap is not initialised but always deleted. The NULL test in OnPaint comes after the pointer is used. |

## Pre-existing comments that seemed wrong or needed explaining

- There were no pre-existing REVIEW / QUIRK / ORIGINAL BUG tags in this kit.
- detailspage.h (file header and CCreatureInfo) says the reply has "eight '|'-separated fields" and
  that m_extra is "the eighth field". The game's Creature::GetStatusText actually sends ten fields
  (... medical, room, x, y): m_extra receives the room number, and x and y are dropped by NextToken.
- detailspage.h CCreatureInfo::m_lifeForce says "a number and one more character". That is only
  true for a live creature; dead creatures (or 0%) get the game's "dead" text, which leads to
  R-OBS-09.
- overviewsheet.h m_buffer says "RequestReply replaces it with the reply BSTR". This is correct,
  and in fact needed: the kit is out of process, so COM may hand back a new string. LoadScript and
  SendMacro do not re-read the pointer, which only works because a same-size string is reallocated
  in place (explained in the comments).
- optionspage.h says "CDetailsPage reads them through the four getters". That is the root of
  R-OBS-04: the getters return the page's own copy, which only holds the saved values after the
  tab was opened.

## Check

codegen unchanged (objects): observation
