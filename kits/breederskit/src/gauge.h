// ---- Overview (plain English) ----
// CGauge is the meter used on the kit's pages (for example to show how fertile or how far pregnant a
// norn is): a picture of a dial with a needle that slides left/right. Both pictures come from the
// two-frame animation file "Gauge.spr" (frame 0 the dial, frame 1 the needle). SetValue(0..255)
// moves the needle: the dial is redrawn under the old needle, the needle drawn at its new place,
// and only that area is copied to the screen.
//
// BreedersKit.exe (Creatures 1 applet "Breeder's Kit") needle gauge control CGauge (reconstruction; members in src/gauge.cpp; queue 15,
// tick 15 prep 2026-12-06, written from BreedersKit.exe's bytes: archive/match/verify_gauge_g15.py -> archive/logs/verify-gauge-bytes-g15.log).
// A NEW class (no sibling kit has it): a CDIBStatic (src/dibstatic.h) whose picture is a dial with a needle, both frames of one
// CPhasedSprite (frame 0 = the dial, frame 1 = the needle; loaded from "Gauge.spr", or handed in by Create's seventh argument).
// OnCreate builds a 256-entry table of needle x positions over the dial (m_xTable[i] = i * (dial width - 20) / 256 + needle width / 2),
// SetValue(0..255) moves the needle to m_xTable[value] (redraws the dial under the old needle, draws the needle, blits the union).
// Users (Breeder's Kit callers, checked in the bytes): member objects at +0x94 of CPregnancyPage (constructor 0x0040239f) and of
// CFertilityPage (0x00408610), destroyed by their destructors' funclets (0x00402550 / 0x004026a1 / 0x00408a27 / 0x00408c6b);
// CPregnancyPage's wrapper 0x004036b0 calls SetValue on this + 0x94; the pages create their gauges through CDIBStatic::Create (+0xbc)
// (Create(..., pSprite) +0xc4 has no caller in the program); CPregnancyPage 0x004029a0 keeps &gauge in a table at +0x580.
// IMPLEMENT_DYNCREATE(CGauge, CDIBStatic) and the message map (ON_WM_CREATE, ON_WM_DESTROY) are written out in src/gauge.cpp.
// ORIGINAL QUIRK: OnCreate returns 1 (not -1) when LoadSprites fails, so the window is still created. ORIGINAL BUG: SetValue only
// rejects value > 256 (signed): 256 reads m_ownsSprite (+0x480) as a table entry and negative values read the fields before the table.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "dibstatic.h"
class CPhasedSprite;  // src/phasedsprite.h

#pragma pack(push, 1)
// A picture control showing a dial and a needle positioned by a 0..255 value.
class CGauge : public CDIBStatic {  // 0x484 bytes, vtable 0x0040fa50 (50 slots = CDIBStatic's 49 (vtable 0x0040f650) with +0x00 / +0x04 /
                                    // +0x30 / +0xc0 overridden + the new +0xc4 Create), CRuntimeClass 0x00412470 (schema 0xffff, CreateObject)
public:
    // DECLARE_DYNCREATE members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCGauge;            // 0x00412470 ("CGauge" 0x00412464; its _GetBaseClass, 0x00406d20, returns
                                                       // RUNTIME_CLASS(CDIBStatic) 0x004122e0)
    static CObject* __stdcall CreateObject();          // 0x00406cb0
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x00406d50
    CGauge();                                          // 0x00406d80
    virtual ~CGauge();                                 // 0x00406e10 (scalar deleting destructor 0x00406df0, vtable +0x04; then ~CDIBStatic)
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30, 0x00406d70
    // CDIBStatic virtuals
    using CDIBStatic::Create;                          // +0xbc, 0x00404c50 (not overridden: what the pages call on their gauges)
    virtual int OnCreate(LPCREATESTRUCT lpCreateStruct);  // +0xc0, 0x00406e60 (WM_CREATE, reached through CDIBStatic's vcall thunk
                                                       // 0x00405250)
    // new virtual
    virtual BOOL Create(CWnd* pParentWnd, const RECT& rect, LPCSTR fileName, UINT nID, DWORD style, RGBQUAD* pColors,
                        CPhasedSprite* pSprite);       // +0xc4, 0x00406fd0 (m_pSprite = pSprite, then CDIBStatic::Create)
    // message handler (message map 0x0040fa00, entries 0x0040fa08: WM_CREATE -> the vcall thunk 0x00405250, WM_DESTROY)
    void OnDestroy();                                  // 0x00406fa0 WM_DESTROY
    BOOL LoadSprites();                                // 0x00407000 (invented name) jmp-only: LoadGaugeSprite()
    BOOL LoadGaugeSprite();                            // 0x00407010 (invented name) "Gauge.spr" -> m_pSprite->SerializeFrames
    void Reset();                                      // 0x00407180 (invented name) m_pos = m_drawnPos = 0, the dial drawn whole
    void SetValue(int value);                          // 0x004071b0 (invented name) moves the needle to m_xTable[value]
    static const AFX_MSGMAP messageMap;                // 0x0040fa00 (entries 0x0040fa08)

    CPhasedSprite* m_pSprite;  // +0x64 frame 0 = the dial, frame 1 = the needle (constructor: NULL)
    RECT m_needleRect;         // +0x68 (0, 0, needle width, needle height) (OnCreate; NOT set by the constructor)
    int m_pos;                 // +0x78 the needle's x position SetValue asked for (Reset: 0; NOT set by the constructor)
    int m_drawnPos;            // +0x7c the needle's x position on the picture (Reset: 0; NOT set by the constructor)
    int m_xTable[256];         // +0x80 needle x position per value (OnCreate; NOT set by the constructor)
    BOOL m_ownsSprite;         // +0x480 TRUE: OnDestroy deletes m_pSprite (constructor: TRUE; OnCreate: FALSE when the sprite was
                               // handed in by Create); SetValue(256) reads it as m_xTable[256] (ORIGINAL BUG)
};
#pragma pack(pop)
VALIDATE_SIZE(CGauge, 0x484);
VALIDATE_OFFSET(CGauge, m_pSprite, 0x64);
VALIDATE_OFFSET(CGauge, m_needleRect, 0x68);
VALIDATE_OFFSET(CGauge, m_pos, 0x78);
VALIDATE_OFFSET(CGauge, m_drawnPos, 0x7c);
VALIDATE_OFFSET(CGauge, m_xTable, 0x80);
VALIDATE_OFFSET(CGauge, m_ownsSprite, 0x480);
