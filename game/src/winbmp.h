// ---- Overview (plain English) ----
// Declaration of CWinBMP, an AppWizard-style MFC document class whose only real job is to dump a rectangle of the
// 8-bit world view to a raw file (see winbmp.cpp).
// Creatures.exe (Creatures 1) bitmap document (reconstruction): a CDocument (AppWizard style, DECLARE_DYNCREATE, an
// empty message map) whose one real member writes a rectangle of an 8-bit DIB to a file (the caller, 0x00403585,
// constructs it on the stack and saves part of the world view). Members are in src/winbmp.cpp.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

// Plain English: a document class used only for its SaveBitmap helper.
class CWinBMP : public CDocument {  // 0x54 bytes, vtable 0x00433178, CRuntimeClass 0x00438f08
public:
    // DECLARE_DYNCREATE members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();        // 0x004093b0
    static const CRuntimeClass classCWinBMP;         // 0x00438f08 (schema 0xffff; its _GetBaseClass, 0x00409420, returns RUNTIME_CLASS(CDocument))
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, 0x00409450

    CWinBMP();                             // 0x00409460
    virtual ~CWinBMP();                    // 0x004094e0 (scalar deleting destructor 0x004094c0, vtable +0x04)
    virtual void Serialize(CArchive& ar);  // 0x00409550, vtable +0x08 (empty: if (ar.IsStoring()) {} else {})
    virtual BOOL OnNewDocument();          // 0x00409780, vtable +0x74
    // writes width4 / height / width4 (DWORDs) and the rect's rows (each width4 bytes) of an 8-bit DIB to path
    BOOL SaveBitmap(BITMAPINFOHEADER* header, BYTE* bits, RECT* rect, LPCSTR path);  // 0x00409560

    // DECLARE_MESSAGE_MAP (empty map; _GetBaseMessageMap 0x00409530 returns &CDocument::messageMap)
    static const AFX_MSGMAP messageMap;               // 0x00433158
    virtual const AFX_MSGMAP* GetMessageMap() const;  // vtable +0x30, 0x00409540
};
VALIDATE_SIZE(CWinBMP, 0x54);
