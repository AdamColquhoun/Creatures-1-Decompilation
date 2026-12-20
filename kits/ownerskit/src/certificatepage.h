// ---- Overview (plain English) ----
// The birth certificate tab. It only appears once the selected norn is in the kit's birth register.
// It shows the picture "birth.bmp" from the Creatures folder with text printed onto it: the norn's
// name, its two parents' names (looked up in the register; "Unregistered" if a parent is not in it,
// or "Unknown" for both if the norn came from one of the game's built-in starter eggs), and the date
// and time of birth.
//
// OwnersKit.exe (Creatures 1 applet "Owner's Kit") birth certificate page CCertificatePage (reconstruction; members in
// src/certificatepage.cpp; queue 17, tick 17 prep 2026-12-11). A NEW page class of its own source file (0x0040c560..0x0040cf5b) with a
// DYNCREATE runtime class ("CCertificatePage"); no sibling kit has it. Its frame is the siblings' page frame (Funeral Kit's CPhotoPage /
// CUnMarkedPage / CGravePage, this exe's locked CCoverPage / CPedigreePage: archive/logs/verify-ported-g17.log, 6 one-line members
// masked-identical to Funeral Kit's, the adapted ones diffed line by line), everything else read from OwnersKit.exe's bytes.
// This full declaration replaces the MINIMAL one the ticks 14-15 prep wrote for COwnerSheet (constructor, virtual destructor, Setup,
// virtual PostNcDestroy, padding to 0x180; backup archive/backups/certificatepage.h.pre-g17): those signatures and sizeof 0x180 are
// unchanged. COwnerSheet (src/ownersheet.h) holds the page as its member +0x538 (its constructor 0x00401090 builds it), adds it with
// Setup(this, string 0x75 "Certificate") in AddCertificatePage 0x00401570 and removes it with RemovePage + PostNcDestroy (vtable +0xa8).
// Dialog 141 (0x8d) "Certificate": the static control 0x451 (m_frame, DDX_Control; the picture is created inside it) and the button
// 0x45c "Close" (ON_COMMAND -> OnCmdClose -> the sheet's CPropSheet::OnClose).
// The page shows the selected creature's birth certificate: OnInitDialog copies the ten strings of a register record (the sheet's
// m_register, or, when its first string is empty, the sheet's record of the current moniker: FindRecord(ReadMoniker())) into
// m_strings, creates m_picture (CDIBStatic, "birth.bmp", id 0x474, style 1 = centred) inside m_frame and calls DrawCertificate, which
// writes the texts into the picture's DIB section through a memory DC: the name m_strings[1] at (90, 116); the parents at (90, 141) and
// (90, 165): "Unknown" (strings 0x71 / 0x72) when the first parent's moniker DecodeMoniker(m_strings[2]) is one of the built-in
// "dad1".."dad6", else the sheet's register names of m_strings[3] and m_strings[2] (string 0x6d "Unregistered" when the sheet has no record
// of it); then m_strings[4] (the record's time "%H:%M %b %d %Y") split: the date part (characters 6.., TrimLeft) at (90, 188) and the
// time part (characters 0..4) at (90, 258). The record's string meanings beyond these uses are not visible in this class.
// Names: the class name is the runtime-class record's; Setup, OnCmdClose and the MFC handler names are the siblings' / MFC's;
// DrawCertificate, DecodeMoniker and the data member names are INVENTED here (from their uses).
// ORIGINAL BUGs (reproduced, tested as such): DecodeMoniker passes sscanf's "%lx" target uninitialised and ignores sscanf's result: when
// the string holds no hex digits the four "moniker" bytes are the stack's leftovers (modelled: the value the emulator leaves there,
// 0x0000005a, the x coordinate of the TextOut call before it; see re-agent.yaml's Semantics rule); OnInitDialog does not test
// FindRecord's result for NULL (a moniker without a record crashes: not tested, it crashes the original); DrawCertificate's SetAt loop
// assumes m_strings[4] has at least 6 characters (it reads characters 0..4 directly and SetAt(5) writes past a 5-character string's end
// in release MFC; the suite's CString::SetAt ignores out-of-range indexes, and its strings are long enough). ORIGINAL QUIRKs: OnSetFont
// ignores its argument and forwards m_pFont (never set in OwnersKit.exe); OnCreate creates m_font as Create(15, 4 = FW_BOLD, style 1 (no
// effect), VARIABLE_PITCH, FF_ROMAN, NULL) and returns 0 / -1 from its BOOL; OnInitDialog ignores CDialog::OnInitDialog's and
// m_picture.Create's results; DrawCertificate evaluates all six "dad" comparisons (no short-circuit), decodes only m_strings[2] for the
// test, constructs an unused CString ("    "), restores the old bitmap only when it was not NULL and ignores every GDI result;
// PostNcDestroy detaches the font handle from m_font (the font is never deleted) before the base call; OnDestroy empties m_strings.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "dibstatic.h"
#include "weightfont.h"

class COwnerSheet;  // src/ownersheet.h

// The certificate page; see the overview above.
class CCertificatePage : public CPropertyPage {  // 0x180 bytes, vtable 0x0040f478 (61 slots, CCoverPage's layout), CRuntimeClass
                                                 // 0x00412748 (schema 0xffff, CreateObject), AFX_CLASSINIT object 0x0041292c
public:
    // DECLARE_DYNCREATE members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCCertificatePage;  // 0x00412748 (its _GetBaseClass, 0x0040c5d0, returns RUNTIME_CLASS(CPropertyPage))
    static CObject* __stdcall CreateObject();          // 0x0040c560
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x0040c600

    enum { IDD = 141 };                                // the dialog template (0x8d "Certificate")
    CCertificatePage();                                // 0x0040c630 (callers: CreateObject, COwnerSheet's constructor 0x00401090)
    virtual ~CCertificatePage();                       // 0x0040c790 (scalar deleting destructor 0x0040c770, vtable +0x04; empty body,
                                                       // then ~CStatic m_frame, ~CWeightFont m_font, ~CDIBStatic m_picture, ~CString
                                                       // m_strings[9..0], ~CString m_title, ~CPropertyPage)
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30, 0x0040c620
    virtual void DoDataExchange(CDataExchange* pDX);   // vtable +0x88, 0x0040c870 DDX_Control(pDX, 0x451, m_frame)
    // CWnd::PostNcDestroy (MFC40 vtable +0xa8, ordinal 4657) overridden: vtable 0x0040f478 +0xa8 = 0x0040cf30; COwnerSheet calls it
    // through the vtable right after CPropertySheet::RemovePage (0x00401900 / 0x00401930). mfc_app.h models CWnd::PostNcDestroy
    // non-virtual, so this class declares its own virtual.
    virtual void PostNcDestroy();                      // 0x0040cf30 m_font.Detach(); CWnd::PostNcDestroy()
    virtual BOOL OnInitDialog();                       // vtable +0xc0, 0x0040c940
    virtual void OnSetFont(CFont* pFont);              // vtable +0xc4, 0x0040c930 (CDialog's virtual; ignores pFont)
    virtual BOOL OnSetActive();                        // vtable +0xdc, 0x0040cf20
    virtual BOOL OnKillActive();                       // vtable +0xe0, 0x0040cf10

    // COwnerSheet::AddCertificatePage 0x00401570: (this sheet, string 0x75); m_pSheet, m_title, the tab title (PSP_USETITLE) and no icon
    // (PSP_USEHICON with hIcon NULL); RET 8; returns TRUE
    BOOL Setup(COwnerSheet* sheet, LPCSTR title);      // 0x0040ca40
    BOOL DrawCertificate();                            // 0x0040ca90 (invented name; only caller OnInitDialog) the texts into
                                                       //        m_picture's DIB section; returns TRUE
    void DecodeMoniker(LPCSTR hex, char* moniker);     // 0x0040ced0 (invented name; only caller DrawCertificate; does not use this)
                                                       //        sscanf(hex, "%lx") -> 4 characters, low byte first, + NUL

    // message handlers (message map 0x0040f3c8, entries 0x0040f3d0)
    int OnCreate(LPCREATESTRUCT lpCreateStruct);       // 0x0040c890 WM_CREATE (AfxSig_is)
    void OnDestroy();                                  // 0x0040c900 WM_DESTROY (AfxSig_vv) m_strings[i].Empty(); CWnd::Default
    void OnPaint();                                    // 0x0040ca10 WM_PAINT (AfxSig_vv; jmp CWnd::Default)
    void OnPaletteChanged(CWnd* pFocusWnd);            // 0x0040ca20 WM_PALETTECHANGED (AfxSig_vW)
    BOOL OnQueryNewPalette();                          // 0x0040ca30 WM_QUERYNEWPALETTE (AfxSig_bv) m_picture's (jmp with this + 0xbc)
    void OnCmdClose();                                 // 0x0040cf50 ON_COMMAND(0x45c "Close") m_pSheet->CPropSheet::OnClose()

    static const AFX_MSGMAP messageMap;                // 0x0040f3c8 (entries 0x0040f3d0)

// ---- data ----
    COwnerSheet* m_pSheet;   // +0x8c the owning sheet (Setup; OnCreate fails without it)
    CString m_title;         // +0x90 the tab title (Setup; m_psp.pszTitle points at its buffer)
    CString m_strings[10];   // +0x94 the shown register record's ten strings (OnInitDialog; emptied by OnDestroy): [1] the name, [2] /
                             //       [3] the parents' monikers, [4] the time "%H:%M %b %d %Y"
    CDIBStatic m_picture;    // +0xbc the certificate picture ("birth.bmp"; created in OnInitDialog inside m_frame)
    CFont* m_pFont;          // +0x120 the sheet's font (WM_SETFONT in OnCreate, OnSetFont); never set in OwnersKit.exe
    CWeightFont m_font;      // +0x124 the certificate font (created in OnCreate, selected by DrawCertificate, detached by PostNcDestroy)
    CStatic m_frame;         // +0x140 the dialog's static control 0x451 (DDX_Control)
};
VALIDATE_SIZE(CCertificatePage, 0x180);
VALIDATE_OFFSET(CCertificatePage, m_pSheet, 0x8c);
VALIDATE_OFFSET(CCertificatePage, m_title, 0x90);
VALIDATE_OFFSET(CCertificatePage, m_strings, 0x94);
VALIDATE_OFFSET(CCertificatePage, m_picture, 0xbc);
VALIDATE_OFFSET(CCertificatePage, m_pFont, 0x120);
VALIDATE_OFFSET(CCertificatePage, m_font, 0x124);
VALIDATE_OFFSET(CCertificatePage, m_frame, 0x140);
