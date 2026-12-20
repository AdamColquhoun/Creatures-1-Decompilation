// ---- Overview (plain English) ----
// CGauge is one meter on the "Drives and needs" page: a picture control showing a horizontal scale
// (frame 0 of "Gauge.spr") with a pointer (frame 1) that slides from left (0) to right (255). Gauges can
// share one sprite: the first loads it, the others borrow it.
//
// HealthKit.exe (Creatures 1 applet "Health Kit") needle gauge control CGauge (reconstruction; members in src/gauge.cpp; queue 17, queue
// groups 16-17 prep 2026-12-12). Ported from applets/breederskit src/gauge.h (its FINAL version, read-only; Breeder's Kit's queue 15),
// every address re-keyed from archive/match/verify_ported_g16_17.py's segment map (archive/logs/verify-ported-g16-17.log: Breeder's Kit
// BreedersKit.exe 0x00406cb0..BreedersKit.exe 0x0040700f -> 0x0040dce0 (+0x7030), 0x00407010..BreedersKit.exe 0x0040717f -> 0x0040e050 (+0x7040), BreedersKit.exe 0x00407180..BreedersKit.exe 0x004072cf -> 0x0040e310
// (+0x7190)); its 12 members identical (masked); Health Kit adds two NEW unreferenced members, LoadGaugeBitmaps 0x0040e040 and
// SaveGaugeSprite 0x0040e1c0 (invented names; read end to end, same log section 3).
// A CDIBStatic (src/dibstatic.h) whose picture is a dial with a needle, both frames of one CPhasedSprite (frame 0 = the dial, frame 1 =
// the needle; loaded from "Gauge.spr", or handed in by Create's seventh argument). OnCreate builds a 256-entry table of needle x positions
// over the dial (m_xTable[i] = i * (dial width - 20) / 256 + needle width / 2), SetValue(0..255) moves the needle to m_xTable[value]
// (redraws the dial under the old needle, draws the needle, blits the union).
// Users here (HealthKit.exe's bytes, the same log section 4): an array of CGauges in CStatePage (its constructor 0x00402d30 passes the
// constructor 0x0040ddb0 / destructor 0x0040de40 to the EH vector constructor / destructor iterators: 0x00402d92, Hatchery.exe 0x00402d89 / OwnersKit.exe 0x00403050 /
// 0x0040320a), CStatePage's wrapper 0x00403db0 calls SetValue; Create(..., pSprite) +0xc4 has no caller in the program.
// IMPLEMENT_DYNCREATE(CGauge, CDIBStatic) and the message map (ON_WM_CREATE, ON_WM_DESTROY) are written out in src/gauge.cpp.
// ORIGINAL QUIRK: OnCreate returns 1 (not -1) when LoadSprites fails, so the window is still created. ORIGINAL BUG: SetValue only
// rejects value > 256 (signed): 256 reads m_ownsSprite (+0x480) as a table entry and negative values read the fields before the table.
// ORIGINAL BUG (SaveGaugeSprite): a failed Open is reported but not returned from: the archive is built on the unopened CFile.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "dibstatic.h"
class CPhasedSprite;  // src/phasedsprite.h

#pragma pack(push, 1)
// A sliding-pointer meter; m_xTable maps a value 0..255 to the pointer's x position.
class CGauge : public CDIBStatic {  // 0x484 bytes, vtable 0x00413268 (50 slots = CDIBStatic's 49 (vtable 0x00412db8) with +0x00 / +0x04 /
                                    // +0x30 / +0xc0 overridden + the new +0xc4 Create; CSprite's vtable 0x00413330 follows), CRuntimeClass
                                    // 0x004166a8 (schema 0xffff, CreateObject)
public:
    // DECLARE_DYNCREATE members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCGauge;            // 0x004166a8 ("CGauge" 0x0041669c; its _GetBaseClass, 0x0040dd50, returns
                                                       // RUNTIME_CLASS(CDIBStatic) 0x00416538)
    static CObject* __stdcall CreateObject();          // 0x0040dce0
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x0040dd80
    CGauge();                                          // 0x0040ddb0
    virtual ~CGauge();                                 // 0x0040de40 (scalar deleting destructor 0x0040de20, vtable +0x04; then ~CDIBStatic)
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30, 0x0040dda0
    // CDIBStatic virtuals
    using CDIBStatic::Create;                          // +0xbc, 0x0040a600 (not overridden)
    virtual int OnCreate(LPCREATESTRUCT lpCreateStruct);  // +0xc0, 0x0040de90 (WM_CREATE, reached through CDIBStatic's vcall thunk
                                                       // 0x0040ac80)
    // new virtual
    virtual BOOL Create(CWnd* pParentWnd, const RECT& rect, LPCSTR fileName, UINT nID, DWORD style, RGBQUAD* pColors,
                        CPhasedSprite* pSprite);       // +0xc4, 0x0040e000 (m_pSprite = pSprite, then CDIBStatic::Create)
    // message handler (message map 0x00413218, entries 0x00413220: WM_CREATE -> the vcall thunk 0x0040ac80, WM_DESTROY)
    void OnDestroy();                                  // 0x0040dfd0 WM_DESTROY
    BOOL LoadSprites();                                // 0x0040e030 (invented name) jmp-only: LoadGaugeSprite()
    BOOL LoadGaugeBitmaps();                           // 0x0040e040 (invented name; NEW, unreferenced) m_pSprite->LoadFrames("Gauge", 2)
    BOOL LoadGaugeSprite();                            // 0x0040e050 (invented name) "Gauge.spr" -> m_pSprite->SerializeFrames
    void SaveGaugeSprite();                            // 0x0040e1c0 (invented name; NEW, unreferenced) m_pSprite -> "Gauge.spr"
    void Reset();                                      // 0x0040e310 (invented name) m_pos = m_drawnPos = 0, the dial drawn whole
    void SetValue(int value);                          // 0x0040e340 (invented name) moves the needle to m_xTable[value]
    static const AFX_MSGMAP messageMap;                // 0x00413218 (entries 0x00413220)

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
