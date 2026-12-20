// ---- Overview (plain English) ----
// The cover tab of the Observation Kit (icon and picture).
// observation.exe (Creatures 1 applet "Observation Kit") cover page (reconstruction; members in src/coverpage.cpp): CCoverPage, the first
// page of the main window COverviewSheet (CObservationApp::InitInstance makes it with new 0x90 and AddPage; ExitInstance deletes it):
// dialog template IDD 0x81, the application icon 0x80 in its tab (PSP_USEHICON) and the bitmap 0x88 painted with its own palette at
// (7, 7). The same class name as the siblings' (Funeral Kit's is 0x148 with a CDIBStatic), another body: only CreateObject /
// GetRuntimeClass / GetMessageMap are shaped like theirs.
// FULL DECLARATION (tick 7-9 prep, queue 9; the minimal tick 4 one, constructor + destructor only, is in archive/backups/src.pre-g7/).
// IMPLEMENT_DYNCREATE(CCoverPage, CPropertyPage) and the message map are written out in src/coverpage.cpp.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

class CPaletteBitmap;  // src/palettebitmap.h

// Cover page. m_bitmap: the cover picture with its palette.
class CCoverPage : public CPropertyPage {  // 0x90 bytes, vtable 0x00408778 (61 slots), CRuntimeClass 0x0040a1d0 (schema 0xffff, CreateObject)
public:
    // DECLARE_DYNCREATE members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCCoverPage;        // 0x0040a1d0 (its _GetBaseClass, 0x00402c10, returns RUNTIME_CLASS(CPropertyPage))
    static CObject* __stdcall CreateObject();          // 0x00402ba0
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x00402c40

    enum { IDD = 0x81 };                               // the dialog template
    CCoverPage();                                      // 0x00402c50 (CPropertyPage(0x81, 0); tab title / icon flags, the icon 0x80)
    virtual ~CCoverPage();                             // 0x00402d10 (scalar deleting destructor 0x00402cf0, vtable +0x04; deletes
                                                       // m_bitmap, then ~CPropertyPage)
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30, 0x00402de0
    virtual void DoDataExchange(CDataExchange* pDX);   // vtable +0x88, 0x00402dc0 (ClassWizard's empty body)
    virtual BOOL OnInitDialog();                       // vtable +0xc0, 0x00402df0

    // message handlers (message map 0x00408740, entries 0x00408748)
    void OnPaint();                                    // 0x00402ed0 WM_PAINT

    static const AFX_MSGMAP messageMap;                // 0x00408740

    CPaletteBitmap* m_bitmap;  // +0x8c the cover bitmap 0x88 (OnInitDialog; NOT initialised by the constructor; deleted by the destructor)
};
VALIDATE_SIZE(CCoverPage, 0x90);
VALIDATE_OFFSET(CCoverPage, m_bitmap, 0x8c);
