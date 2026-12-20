// ---- Overview (plain English) ----
// Creatures (1996) was built on Microsoft Foundation Classes (MFC) 4.0. The game
// calls the real MFC40.DLL at run time; this header re-declares just the basic MFC
// pieces the reconstructed code uses, with exactly the same memory layout, so it
// compiles to the same machine code. Here: CObject (the root class), exceptions,
// time and files, CArchive (MFC's save/load stream; many classes write to its
// buffer directly through inlined code), the GDI drawing wrappers, an OLE
// automation client, the pointer/object arrays, and the old Microsoft iostreams.
// The window / application classes are in mfc_app.h.
// Minimal stand-in for the parts of MFC that Creatures.exe (Creatures 1, MFC40.DLL) uses (copied from creatures2's MFC 4.2 version).
// Ordinals: MFC40 ordinals are noted as "MFC40 ordinal N" / "(MFC40: N)" (shared/mfc40_ordinals.tsv); "MFC42 (ChroniclesKit.exe)
// ordinal N" / "MFC42 ordinal N" notes are left from the Creatures 2 header (MFC42.DLL numbers, not Creatures.exe's).
// This is NOT the MFC header: it declares only the members the reconstructed code calls,
// with the 32-bit layouts the binary relies on. Out-of-line members are MFC40.DLL imports
// (ordinals noted); inline members reproduce code the binary shows as inlined.
#pragma once
#include <windows.h>
#include <string.h>

#ifndef AFXAPI
#define AFXAPI __stdcall  // afxver_.h
#endif

class CArchive;
class CString;
struct CRuntimeClass;

// ---- Plain English: CObject, the root of almost every MFC class (run-time type,
// virtual destructor, Serialize for saving and loading).
class CObject {  // vtable: GetRuntimeClass +0x00, destructor +0x04, Serialize +0x08, AssertValid +0x0c, Dump +0x10
public:
#ifdef _MSC_VER  // xpvalidate F04: MFC40's first CObject virtual (slot 0); without it the destructor sits in slot 0
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, MFC40 ordinal 3185
#endif
    virtual ~CObject() {}
    virtual void Serialize(CArchive& ar) {}  // afx.inl: CObject serializes nothing (exe copy 0x00401070)
    virtual void AssertValid() const {}      // release build: empty (exe copy 0x004010e0)
    virtual void Dump(void* dc) const {}     // CDumpContext&; release build: empty (exe copy 0x004010f0)
    static const CRuntimeClass classCObject;  // MFC40 data import, ordinal 1627
};

// ---- Plain English: errors are reported by throwing CException objects.
// ---- exceptions ---------------------------------------------------------------------
class CException : public CObject {
public:
    BOOL m_bAutoDelete;
#ifdef _MSC_VER  // data audit D17: MFC40 exports CException's constructor (#336; CWinBMP::SaveBitmap's inline
    // CFileException construction calls it at 0x004095ff, ConnectApplet's COleException at 0x0041483f) and its own
    // GetRuntimeClass (#3148, slot 0 of the program's CException vtable copy 0x00433280: `mov eax, <classCException>`)
    CException();                                                   // MFC40 ordinal 336
    virtual CRuntimeClass* GetRuntimeClass() const;                 // vtable +0x00, MFC40 ordinal 3148
#endif
    void Delete();                                                  // MFC42 (ChroniclesKit.exe) ordinal 2393
#ifdef _MSC_VER  // xpvalidate F04: MFC40 CException adds two virtuals after Dump
    virtual BOOL GetErrorMessage(LPSTR lpszError, UINT nMaxError, UINT* pnHelpContext = NULL);  // vtable +0x14, MFC40 ordinal 2735
#endif
    virtual int ReportError(UINT nType = 0 /* MB_OK */, UINT nMessageID = 0);  // vtable +0x18
};
// MFC 4.0 exception macros (afx.h, C++ exceptions): TRY declares an AFX_EXCEPTION_LINK (MFC40 ordinals 267 ctor /
// 1359 dtor) around a try block; CATCH stores the caught exception in it.
struct AFX_EXCEPTION_LINK {
    AFX_EXCEPTION_LINK* m_pLinkPrev;
    CException* m_pException;
    AFX_EXCEPTION_LINK();   // MFC40 ordinal 267
    ~AFX_EXCEPTION_LINK();  // MFC40 ordinal 1359
};
#define TRY { AFX_EXCEPTION_LINK _afxExceptionLink; try {
#define CATCH(class, e) } catch (class* e) { _afxExceptionLink.m_pException = e;
#define END_CATCH } }

class CFileException : public CException {  // 0x14 bytes (vtable 0x00433230 in Creatures 1: the compiler instantiates its members)
public:
    int m_cause;               // +0x08
    LONG m_lOsError;           // +0x0c
    void* m_strFileName;       // +0x10 CString (mfc_app.h)
    // MFC 4.0 inline: CException() (MFC40 ordinal 336), m_strFileName = pstrFileName (CString::operator=(LPCSTR))
#ifndef _MSC_VER
    CFileException(int cause = 0, LONG lOsError = -1, LPCSTR pstrFileName = NULL);
#else  // xpvalidate F06: MFC 4.0's constructor is inline (afx.inl); defined in mfc_app.h after CString
    inline CFileException(int cause = 0, LONG lOsError = -1, LPCSTR pstrFileName = NULL);
#endif
    virtual ~CFileException();  // instantiated in the program: 0x004098d0 (scalar deleting 0x00409850)
#ifdef _MSC_VER  // data audit D04: MFC40's own overrides (vtable 0x00433230 slots 0 and +0x14; #3151 returns classCFileException)
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, MFC40 ordinal 3151
    virtual BOOL GetErrorMessage(LPSTR lpszError, UINT nMaxError, UINT* pnHelpContext = NULL);  // +0x14, MFC40 ordinal 2736 (ret 0xc)
#endif
};
class CMemoryException : public CException {};
class COleException : public CException {  // vtable 0x00433cd8 in Creatures 1 (the compiler instantiates its destructor)
public:
    SCODE m_sc;                // +0x08
#ifdef _MSC_VER  // data audit D17: MFC 4.0's constructor is inline (afxdisp.h): CException() (#336), then the
    // program's vptr 0x00433cd8 and m_sc = S_OK (ConnectApplet 0x0041483c-0x00414852). Until 2026-12-19 the import
    // builder took the "#336" note of the declaration for COleException's own constructor, so the standalone object kept
    // CException's vtable and an unset m_sc
    COleException() : m_sc(S_OK) {}
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, MFC40 ordinal 3197 (returns classCOleException)
    virtual BOOL GetErrorMessage(LPSTR lpszError, UINT nMaxError, UINT* pnHelpContext = NULL);  // +0x14, MFC40 ordinal 2738
#else
    COleException();           // MFC 4.0 inline: CException() (MFC40 #336), m_sc = S_OK
#endif
    virtual ~COleException();  // instantiated in the program: 0x00414bc0 (scalar deleting 0x00414b50)
};
class COleDispatchException : public CException {
public:
    WORD m_wCode;
};

// ---- Plain English: time stamps, file status and the CFile family.
// ---- files --------------------------------------------------------------------------
#ifdef GetCurrentTime
#undef GetCurrentTime  // winbase.h maps it to GetTickCount (MFC's afx.h undefines it too)
#endif
struct CTime {
    long m_time;  // time_t (32-bit in MSVC 6)
#ifdef _MSC_VER
    // xpvalidate D19 (XP run of the standalone exe): afx.h's CTime has user-declared constructors, so MSVC returns
    // it through a hidden result pointer: MFC40 #3326 GetCurrentTime is `push 0; call time; mov ecx, [esp+8];
    // mov [ecx], eax; mov eax, ecx; ret 4`, and the original's COwner ctor pushes &local first (0x00409235 lea edx,
    // [ebp-0x18]; push edx; call #3326). Without a constructor clang's MSVC ABI returned the struct in EAX and passed
    // no pointer: the standalone exe faulted in mfc40.dll+0x2472d when the world's first COwner was built.
    CTime() {}
#endif
    static CTime __stdcall GetCurrentTime();   // MFC42 ordinal 3811 (MFC40: 3326)
    CString Format(LPCSTR pFormat) const;      // MFC42 (ChroniclesKit.exe) ordinal 2820 (MFC40: 2473)
};

struct CFileStatus {
    CTime m_ctime;           // +0x00
    CTime m_mtime;           // +0x04
    CTime m_atime;           // +0x08
    LONG m_size;             // +0x0c
    BYTE m_attribute;        // +0x10
    BYTE m_padding;
    char m_szFullName[260];  // _MAX_PATH
};

// MSVCRT multibyte string compare (tchar.h maps _tcscmp / _tcsicmp to these under _MBCS)
#ifdef _MSC_VER
extern "C" {  // mbstring.h: C linkage (the MSVCRT40 exports _mbscmp ...)
#endif
int __cdecl _mbscmp(const unsigned char* a, const unsigned char* b);
int __cdecl _mbsicmp(const unsigned char* a, const unsigned char* b);
unsigned char* __cdecl _mbsinc(const unsigned char* p);
unsigned char* __cdecl _mbschr(const unsigned char* s, unsigned int c);
unsigned char* __cdecl _mbsstr(const unsigned char* s, const unsigned char* sub);
char* __cdecl _itoa(int value, char* buffer, int radix);  // MSVCRT40
#ifdef _MSC_VER
}
#endif

class CFile : public CObject {
public:
    enum OpenFlags { modeRead = 0x0000, modeWrite = 0x0001, shareExclusive = 0x0010, shareDenyWrite = 0x0020, shareDenyNone = 0x0040, modeCreate = 0x1000, typeBinary = 0x8000 };
    enum SeekPosition { begin = 0x0, current = 0x1, end = 0x2 };

    UINT m_hFile;            // +0x04
    BOOL m_bCloseOnDelete;   // +0x08
    void* m_strFileName;     // +0x0c CString
    CFile();                                      // MFC42 ordinal 354
    CFile(LPCSTR lpszFileName, UINT nOpenFlags);  // MFC42 ordinal 353 (MFC40: 339)
#ifndef _MSC_VER  // xpvalidate F04: declared in the MFC40 virtual block below
    BOOL Open(LPCSTR lpszFileName, UINT nOpenFlags, CFileException* pError = NULL);  // MFC42 (ChroniclesKit.exe) ordinal 5186
#endif
    virtual ~CFile();                             // MFC42 (ChroniclesKit.exe) ordinal 665 (MFC40: 592)
#ifndef _MSC_VER  // xpvalidate F04: declared in the MFC40 virtual block below
    DWORD GetLength() const;                      // MFC42 (ChroniclesKit.exe) ordinal 3318
    virtual UINT Read(void* lpBuf, UINT nCount);  // MFC42 (ChroniclesKit.exe) ordinal 5442 (MFC40: 4819; Creatures 1 also calls it through the vtable, +0x3c)
    virtual LONG Seek(LONG lOff, UINT nFrom);     // MFC42 (ChroniclesKit.exe) ordinal 5773 (MFC40: 5110; vtable +0x30)
#endif
    void SeekToBegin() { Seek(0, begin); }        // inline in MFC: a virtual Seek call
#ifndef _MSC_VER  // xpvalidate F04: declared in the MFC40 virtual block below
    void Write(const void* lpBuf, UINT nCount);   // MFC40 ordinal 5658 (virtual in MFC, vtable +0x40; called directly on a local CFile)
    virtual void Close();                         // MFC42 (ChroniclesKit.exe) ordinal 1979 (MFC40: 1725; vtable +0x54)
#else  // xpvalidate F04: MFC40 CFile virtual layout (mfc40.dll's CFile vtable, constructor #340)
    virtual DWORD GetPosition() const;                                      // +0x14, MFC40 ordinal 3054
    virtual CString GetFileName() const;                                    // +0x18, MFC40 ordinal 2777
    virtual CString GetFileTitle() const;                                   // +0x1c, MFC40 ordinal 2780
    virtual CString GetFilePath() const;                                    // +0x20, MFC40 ordinal 2779
    virtual void SetFilePath(LPCSTR lpszNewName);                           // +0x24, MFC40 ordinal 5294
    virtual BOOL Open(LPCSTR lpszFileName, UINT nOpenFlags, CFileException* pError = NULL);  // +0x28, MFC40 ordinal 4619
    virtual CFile* Duplicate() const;                                       // +0x2c, MFC40 ordinal 2281
    virtual LONG Seek(LONG lOff, UINT nFrom);                               // +0x30, MFC40 ordinal 5110
    virtual void SetLength(DWORD dwNewLen);                                 // +0x34, MFC40 ordinal 5322
    virtual DWORD GetLength() const;                                        // +0x38, MFC40 ordinal 2891
    virtual UINT Read(void* lpBuf, UINT nCount);                            // +0x3c, MFC40 ordinal 4819
    virtual void Write(const void* lpBuf, UINT nCount);                     // +0x40, MFC40 ordinal 5658
    virtual void LockRange(DWORD dwPos, DWORD dwCount);                     // +0x44, MFC40 ordinal 3671
    virtual void UnlockRange(DWORD dwPos, DWORD dwCount);                   // +0x48, MFC40 ordinal 5593
    virtual void Abort();                                                   // +0x4c, MFC40 ordinal 850
    virtual void Flush();                                                   // +0x50, MFC40 ordinal 2458
    virtual void Close();                                                   // +0x54, MFC40 ordinal 1725
    virtual UINT GetBufferPtr(UINT nCommand, UINT nCount = 0, void** ppBufStart = NULL, void** ppBufMax = NULL);  // +0x58, MFC40 ordinal 2559
#endif
    BOOL GetStatus(CFileStatus& rStatus) const;   // MFC42 (ChroniclesKit.exe) ordinal 3789
    static BOOL __stdcall GetStatus(LPCSTR lpszFileName, CFileStatus& rStatus);  // MFC40 ordinal 3307 (LocateFile)
    static void __stdcall Remove(LPCSTR lpszFileName);  // MFC40 ordinal 4940 (Skeleton::DeleteSpriteFile)
};

class CStdioFile : public CFile {
public:
    void* m_pStream;                                 // +0x10 FILE*
    CStdioFile();                                    // MFC42 ordinal 533
    CStdioFile(LPCSTR lpszFileName, UINT nOpenFlags);  // MFC42 ordinal 532
    BOOL Open(LPCSTR lpszFileName, UINT nOpenFlags, CFileException* pError = NULL);  // MFC42 (ChroniclesKit.exe) ordinal 5194
    void WriteString(LPCSTR lpsz);                   // MFC42 (ChroniclesKit.exe) ordinal 6407
    virtual ~CStdioFile();                           // MFC42 (ChroniclesKit.exe) ordinal 798
    UINT Read(void* lpBuf, UINT nCount);             // MFC42 (ChroniclesKit.exe) ordinal 5448
    LONG Seek(LONG lOff, UINT nFrom);                // MFC42 (ChroniclesKit.exe) ordinal 5778
    void Write(const void* lpBuf, UINT nCount);      // MFC42 (ChroniclesKit.exe) ordinal 6392
    void Close();                                    // MFC42 (ChroniclesKit.exe) ordinal 1997
};

// ---- Plain English: CArchive, the buffered stream that Serialize functions read
// from and write to when a world or creature file is loaded or saved.
// ---- archives (afx.h / afx.inl; the insertion and extraction operators of the simple types are
// inline and work on the buffer directly) ----------------------------------------------------
class CArchive {  // 0x44 bytes, no vtable
public:
    enum Mode { store = 0, load = 1, bNoFlushOnDelete = 2, bNoByteSwap = 4 };

    void* m_pDocument;       // +0x00 CDocument*
    BOOL m_bForceFlat;       // +0x04
    BOOL m_bDirectBuffer;    // +0x08
    UINT m_nObjectSchema;    // +0x0c
    void* m_strFileName;     // +0x10 CString
    UINT m_nMode;            // +0x14 load = 1
    BOOL m_bUserBuf;         // +0x18
    int m_nBufSize;          // +0x1c
    CFile* m_pFile;          // +0x20
    BYTE* m_lpBufCur;        // +0x24
    BYTE* m_lpBufMax;        // +0x28
    BYTE* m_lpBufStart;      // +0x2c
    UINT m_nMapCount;        // +0x30
    void* m_pLoadArray;      // +0x34 (union with m_pStoreMap)
    void* m_pSchemaMap;      // +0x38
    UINT m_nGrowSize;        // +0x3c
    UINT m_nHashSize;        // +0x40

    CArchive(CFile* pFile, UINT nMode, int nBufSize = 4096, void* lpBuf = NULL);  // MFC42 ordinal 273
    ~CArchive();                                   // MFC42 (ChroniclesKit.exe) ordinal 603
    void Close();                                  // MFC42 (ChroniclesKit.exe) ordinal 1969
    void Flush();                                  // MFC40 ordinal 2456
    void FillBuffer(UINT nBytesNeeded);            // MFC40 ordinal 2403
    UINT Read(void* lpBuf, UINT nMax);             // MFC42 (ChroniclesKit.exe) ordinal 5440 (MFC40: 4817)
    void Write(const void* lpBuf, UINT nMax);      // MFC42 (ChroniclesKit.exe) ordinal 6383 (MFC40: 5656)
    DWORD ReadCount();                             // MFC42 (ChroniclesKit.exe) ordinal 5450
    CObject* ReadObject(const CRuntimeClass* pClass);  // MFC42 (ChroniclesKit.exe) ordinal 5460 (MFC40: 4836)
    void WriteObject(const CObject* pOb);          // MFC42 (ChroniclesKit.exe) ordinal 6400 (MFC40: 5671)
    void WriteCount(DWORD dwCount);                // MFC42 (ChroniclesKit.exe) ordinal 6394

    BOOL IsLoading() const { return (m_nMode & load) != 0; }
    BOOL IsStoring() const { return (m_nMode & load) == 0; }

    CArchive& operator<<(BYTE by)
    {
        if (m_lpBufCur + sizeof(BYTE) > m_lpBufMax)
            Flush();
        *(BYTE*)m_lpBufCur = by;
        m_lpBufCur += sizeof(BYTE);
        return *this;
    }
    CArchive& operator<<(WORD w)
    {
        if (m_lpBufCur + sizeof(WORD) > m_lpBufMax)
            Flush();
        *(WORD*)m_lpBufCur = w;
        m_lpBufCur += sizeof(WORD);
        return *this;
    }
    CArchive& operator<<(LONG l)
    {
        if (m_lpBufCur + sizeof(LONG) > m_lpBufMax)
            Flush();
        *(LONG*)m_lpBufCur = l;
        m_lpBufCur += sizeof(LONG);
        return *this;
    }
    CArchive& operator<<(DWORD dw)
    {
        if (m_lpBufCur + sizeof(DWORD) > m_lpBufMax)
            Flush();
        *(DWORD*)m_lpBufCur = dw;
        m_lpBufCur += sizeof(DWORD);
        return *this;
    }
    CArchive& operator>>(BYTE& by)
    {
        if (m_lpBufCur + sizeof(BYTE) > m_lpBufMax)
            FillBuffer(sizeof(BYTE) - (UINT)(m_lpBufMax - m_lpBufCur));
        by = *(BYTE*)m_lpBufCur;
        m_lpBufCur += sizeof(BYTE);
        return *this;
    }
    CArchive& operator>>(WORD& w)
    {
        if (m_lpBufCur + sizeof(WORD) > m_lpBufMax)
            FillBuffer(sizeof(WORD) - (UINT)(m_lpBufMax - m_lpBufCur));
        w = *(WORD*)m_lpBufCur;
        m_lpBufCur += sizeof(WORD);
        return *this;
    }
    CArchive& operator>>(LONG& l)
    {
        if (m_lpBufCur + sizeof(LONG) > m_lpBufMax)
            FillBuffer(sizeof(LONG) - (UINT)(m_lpBufMax - m_lpBufCur));
        l = *(LONG*)m_lpBufCur;
        m_lpBufCur += sizeof(LONG);
        return *this;
    }
    CArchive& operator>>(DWORD& dw)
    {
        if (m_lpBufCur + sizeof(DWORD) > m_lpBufMax)
            FillBuffer(sizeof(DWORD) - (UINT)(m_lpBufMax - m_lpBufCur));
        dw = *(DWORD*)m_lpBufCur;
        m_lpBufCur += sizeof(DWORD);
        return *this;
    }
    CArchive& operator<<(const CObject* pOb) { WriteObject(pOb); return *this; }
#ifndef KIT_FAKE_WIN  // in the native tests int is LONG and UINT is DWORD already
    CArchive& operator<<(int i) { return *this << (LONG)i; }
    CArchive& operator<<(UINT u) { return *this << (LONG)u; }
    CArchive& operator>>(int& i) { return *this >> (LONG&)i; }
    CArchive& operator>>(UINT& u) { return *this >> (LONG&)u; }
#endif
};

class CWnd;
class CDialog;  // mfc_app.h

// ---- Plain English: GDI (drawing) objects: fonts, pens, brushes, bitmaps, device contexts.
// ---- GDI wrappers -------------------------------------------------------------------
HINSTANCE __stdcall AfxFindResourceHandle(LPCSTR lpszName, LPCSTR lpszType);  // MFC40 ordinal 1014 (also in mfc_app.h)
class CGdiObject : public CObject {  // vtable 0x00433268
public:
    HGDIOBJ m_hObject;  // +0x04
    CGdiObject() : m_hObject(NULL) {}
#ifdef _MSC_VER  // data audit D04: MFC40's own override (mfc40.dll #3158: `mov eax, <classCGdiObject>; ret`), slot 0 of the program's CGdiObject vtable
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, MFC40 ordinal 3158
#endif
    virtual ~CGdiObject() { DeleteObject(); }  // emitted out of line at 0x004099c0
    BOOL Attach(HGDIOBJ hObject);  // MFC40 ordinal 1426
    HGDIOBJ Detach();              // MFC42 (ChroniclesKit.exe) ordinal 2452
    BOOL DeleteObject();           // MFC40 ordinal 2115
    HGDIOBJ GetSafeHandle() const { return this == NULL ? NULL : m_hObject; }
    BOOL CreateStockObject(int nIndex) { return (m_hObject = ::GetStockObject(nIndex)) != NULL; }
    int GetObject(int nCount, LPVOID lpObject) const { return ::GetObject(m_hObject, nCount, lpObject); }
    static CGdiObject* __stdcall FromHandle(HGDIOBJ hObject);  // MFC42 (ChroniclesKit.exe) ordinal 2860
};

class CFont : public CGdiObject {};
class CPen : public CGdiObject {  // inline in MFC 4.0 (vtable 0x004341a8 in Creatures 1)
public:
    CPen() {}
#ifdef _MSC_VER  // data audit D04: MFC40's own override (mfc40.dll #3214: `mov eax, <classCPen>; ret`), slot 0 of the program's CPen vtable
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, MFC40 ordinal 3214
#endif
    BOOL CreatePen(int nPenStyle, int nWidth, COLORREF crColor) { return Attach(::CreatePen(nPenStyle, nWidth, crColor)); }  // afxwin1.inl
};

class CBrush : public CGdiObject {  // vtable 0x00433c38 (destructor emitted at 0x004115a0)
public:
    CBrush() {}
#ifdef _MSC_VER  // data audit D04: MFC40's own override (mfc40.dll #3112: `mov eax, <classCBrush>; ret`), slot 0 of the program's CBrush vtable
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, MFC40 ordinal 3112
#endif
    virtual ~CBrush() {}
};

class CBitmap : public CGdiObject {  // vtable 0x00433250 (destructor emitted at 0x00409a90)
public:
    CBitmap() {}
#ifdef _MSC_VER  // data audit D04: MFC40's own override (mfc40.dll #3110: `mov eax, <classCBitmap>; ret`), slot 0 of the program's CBitmap vtable
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, MFC40 ordinal 3110
#endif
    virtual ~CBitmap() {}
    static CBitmap* FromHandle(HBITMAP hBitmap) { return (CBitmap*)CGdiObject::FromHandle(hBitmap); }
    BOOL LoadBitmap(UINT nIDResource)
    {
        return Attach(::LoadBitmap(AfxFindResourceHandle(MAKEINTRESOURCE(nIDResource), RT_BITMAP), MAKEINTRESOURCE(nIDResource)));
    }
    int GetBitmap(BITMAP* pBitMap) { return ::GetObject(m_hObject, sizeof(BITMAP), pBitMap); }
};

class CDC : public CObject {
public:
    HDC m_hDC;        // +0x04
    HDC m_hAttribDC;  // +0x08
    BOOL m_bPrinting; // +0x0c
    CDC();                                                  // MFC40 ordinal 314
    virtual ~CDC();                                         // MFC40 ordinal 569
    BOOL Attach(HDC hDC);                                   // MFC40 ordinal 1425
    static CGdiObject* __stdcall SelectGdiObject(HDC hDC, HGDIOBJ h);  // MFC40 ordinal 5121
    HDC GetSafeHdc() const { return this == NULL ? NULL : m_hDC; }
    BOOL CreateCompatibleDC(CDC* pDC) { return Attach(::CreateCompatibleDC(pDC->GetSafeHdc())); }
    CBitmap* SelectObject(CBitmap* pBitmap) { return (CBitmap*)SelectGdiObject(m_hDC, pBitmap->GetSafeHandle()); }
    CFont* SelectObject(CFont* pFont);                      // MFC42 (ChroniclesKit.exe) ordinal 5789
    CPen* SelectObject(CPen* pPen);                         // MFC40 ordinal 5124
    int SetBkMode(int nBkMode);                             // MFC42 (ChroniclesKit.exe) ordinal 5875
    COLORREF SetTextColor(COLORREF crColor);                // MFC42 (ChroniclesKit.exe) ordinal 6172 (virtual in MFC; called directly here)
    void FillRect(LPCRECT lpRect, CBrush* pBrush) { ::FillRect(m_hDC, lpRect, (HBRUSH)pBrush->GetSafeHandle()); }
    int DrawText(LPCSTR lpszString, int nCount, LPRECT lpRect, UINT nFormat)  // MFC40: inline
    {
        return ::DrawText(m_hDC, lpszString, nCount, lpRect, nFormat);
    }
    inline int DrawText(const CString& str, LPRECT lpRect, UINT nFormat);  // afxwin1.inl, defined after CString (mfc_app.h)
    BOOL BitBlt(int x, int y, int nWidth, int nHeight, CDC* pSrcDC, int xSrc, int ySrc, DWORD dwRop)
    {
        return ::BitBlt(m_hDC, x, y, nWidth, nHeight, pSrcDC->GetSafeHdc(), xSrc, ySrc, dwRop);
    }
};
class CClientDC : public CDC {  // afxwin.h
public:
    HWND m_hWnd;                   // +0x10
    CClientDC(CWnd* pWnd);         // MFC40 ordinal 285 (thunk 0x004310ec)
    virtual ~CClientDC();          // MFC40 ordinal 545 (thunk 0x00431326)
};

// ---- Plain English: calling methods on another program through OLE automation.
// ---- OLE automation client ------------------------------------------------------------
// Parameter-type bytes for InvokeHelper (afxdisp.h, ANSI build: VTS_BSTR is VT_BSTRA = 14).
#define VTS_I2 "\x02"
#define VTS_BSTR "\x0E"
#define VTS_PBSTR "\x48"
#define VTS_PVARIANT "\x4C"

class COleDispatchDriver {  // no vtable
public:
    LPDISPATCH m_lpDispatch;  // +0x00
    BOOL m_bAutoRelease;      // +0x04
    COleDispatchDriver();                         // MFC42 ordinal 434
    ~COleDispatchDriver() { ReleaseDispatch(); }  // afxdisp.inl
    BOOL CreateDispatch(LPCSTR lpszProgID, COleException* pError = NULL);  // MFC42 ordinal 2141
    void ReleaseDispatch();                                                // MFC42 (ChroniclesKit.exe) ordinal 5575
    void __cdecl InvokeHelper(DISPID dwDispID, WORD wFlags, VARTYPE vtRet, void* pvRet,
                              const BYTE* pbParamInfo, ...);               // MFC42 (ChroniclesKit.exe) ordinal 4033
};

// ---- Plain English: growable arrays of pointers / objects (g_objects, g_galleries...).
// ---- CPtrArray (MFC42 exports: constructor ordinal 500, destructor ordinal 772) -----------------
class CPtrArray : public CObject {  // vtable: MFC42's
public:
    void** m_pData;   // +0x04
    int m_nSize;      // +0x08
    int m_nMaxSize;   // +0x0c
    int m_nGrowBy;    // +0x10
    CPtrArray();
    virtual ~CPtrArray();
    int GetSize() const { return m_nSize; }
    void* GetAt(int nIndex) const { return m_pData[nIndex]; }
    void SetSize(int nNewSize, int nGrowBy = -1);  // MFC42 ordinal 6142 (MFC40: 5440)
    void SetAtGrow(int nIndex, void* newElement);  // MFC42 ordinal 5860 (MFC40: 5192)
    int Add(void* newElement) { int nIndex = m_nSize; SetAtGrow(nIndex, newElement); return nIndex; }  // afxcoll.inl
    void RemoveAt(int nIndex, int nCount = 1);     // MFC42 ordinal 5606 (MFC40: 4962)
    void*& ElementAt(int nIndex) { return m_pData[nIndex]; }
    void*& operator[](int nIndex) { return m_pData[nIndex]; }
    void* operator[](int nIndex) const { return m_pData[nIndex]; }
};

// ---- CObArray (MFC40 exports: SetAtGrow ordinal 5191, RemoveAt ordinal 4960) ------------------
class CObArray : public CObject {  // vtable: MFC40's
public:
    CObject** m_pData;  // +0x04
    int m_nSize;        // +0x08
    int m_nMaxSize;     // +0x0c
    int m_nGrowBy;      // +0x10
    CObArray();
    virtual ~CObArray();
    int GetSize() const { return m_nSize; }
    CObject* GetAt(int nIndex) const { return m_pData[nIndex]; }
    void SetAtGrow(int nIndex, CObject* newElement);  // MFC40 ordinal 5191
    int Add(CObject* newElement) { int nIndex = m_nSize; SetAtGrow(nIndex, newElement); return nIndex; }  // afxcoll.inl
    void RemoveAt(int nIndex, int nCount = 1);        // MFC40 ordinal 4960
    void SetSize(int nNewSize, int nGrowBy = -1);     // MFC40 ordinal 5439
    void RemoveAll() { SetSize(0); }                  // afxcoll.inl
    CObject*& ElementAt(int nIndex) { return m_pData[nIndex]; }
    CObject*& operator[](int nIndex) { return m_pData[nIndex]; }
    CObject* operator[](int nIndex) const { return m_pData[nIndex]; }
};

// ---- CArray (afxtempl.h template; its members are inlined into the callers) ------------
template <class TYPE, class ARG_TYPE>
class CArray : public CObject {
public:
    TYPE* m_pData;    // +0x04
    int m_nSize;      // +0x08
    int m_nMaxSize;   // +0x0c
    int m_nGrowBy;    // +0x10

    CArray() : m_pData(NULL), m_nSize(0), m_nMaxSize(0), m_nGrowBy(0) {}
    virtual ~CArray()
    {
        if (m_pData != NULL)
            operator delete(m_pData);
    }
    int GetSize() const { return m_nSize; }
    TYPE& operator[](int nIndex) { return m_pData[nIndex]; }
    TYPE GetAt(int nIndex) const { return m_pData[nIndex]; }
    void SetAt(int nIndex, ARG_TYPE newElement) { m_pData[nIndex] = newElement; }
    void RemoveAll() { SetSize(0, -1); }
    int Add(ARG_TYPE newElement)
    {
        int nIndex = m_nSize;
        SetSize(nIndex + 1, -1);  // out-of-line in ChroniclesKit.exe (CArray<int,int>::SetSize, ChroniclesKit.exe 0x00404c30; in Creatures.exe 0x00404c30 is inside another function)
        m_pData[nIndex] = newElement;
        return nIndex;
    }
    void RemoveAt(int nIndex, int nCount = 1)
    {
        int nMoveCount = m_nSize - (nIndex + nCount);
        if (nMoveCount)
            memmove(&m_pData[nIndex], &m_pData[nIndex + nCount], nMoveCount * sizeof(TYPE));
        m_nSize -= nCount;
    }

    // Behaviour as inlined in ChroniclesKit.exe's SpriteFile::Load (ChroniclesKit.exe 0x00407880; in Creatures.exe 0x00407880 is
    // SFCView::GetRuntimeClass): new elements are zeroed;
    // growing past m_nMaxSize reallocates by max(m_nGrowBy or clamp(m_nSize / 8, 4, 1024), needed).
    void SetSize(int nNewSize, int nGrowBy = -1)
    {
        if (nGrowBy != -1)
            m_nGrowBy = nGrowBy;
        if (nNewSize == 0) {
            if (m_pData != NULL) {
                operator delete(m_pData);
                m_pData = NULL;
            }
            m_nMaxSize = 0;
            m_nSize = 0;
        } else if (m_pData == NULL) {
            m_pData = (TYPE*)operator new(nNewSize * sizeof(TYPE));
            memset(m_pData, 0, nNewSize * sizeof(TYPE));
            m_nMaxSize = nNewSize;
            m_nSize = nNewSize;
        } else if (nNewSize <= m_nMaxSize) {
            if (nNewSize > m_nSize)
                memset(&m_pData[m_nSize], 0, (nNewSize - m_nSize) * sizeof(TYPE));
            m_nSize = nNewSize;
        } else {
            int grow = m_nGrowBy;
            if (grow == 0) {
                grow = m_nSize / 8;
                grow = grow < 4 ? 4 : (grow > 1024 ? 1024 : grow);
            }
            int newMax = m_nMaxSize + grow;
            if (newMax < nNewSize)
                newMax = nNewSize;
            TYPE* newData = (TYPE*)operator new(newMax * sizeof(TYPE));
            memcpy(newData, m_pData, m_nSize * sizeof(TYPE));
            memset(&newData[m_nSize], 0, (nNewSize - m_nSize) * sizeof(TYPE));
            operator delete(m_pData);
            m_pData = newData;
            m_nSize = nNewSize;
            m_nMaxSize = newMax;
        }
    }
};

// ---- Plain English: the pre-standard iostream classes of Visual C++ 4's runtime.
// ---- MSVCRT40 old iostreams (msvcrt40.dll imports) ----------------------------------------------------------------
class ios {
public:
    enum open_mode { in = 0x01, out = 0x02, ate = 0x04, app = 0x08, trunc = 0x10, nocreate = 0x20, noreplace = 0x40, binary = 0x80 };
    virtual ~ios();  // ??1ios@@UAE@XZ
#ifdef _MSC_VER  // xpvalidate F09: MSVCIRT's ios is 0x50 bytes (??0ios@@IAE@XZ writes up to +0x34 and a CRITICAL_SECTION at +0x38)
    BYTE m_iosData[0x50 - 4];  // +0x04 bp, state, ispecial, ospecial, ..., x_flags, x_precision, x_fill, x_width, lock
#endif
};
class filebuf {
public:
    static const int openprot;  // ?openprot@filebuf@@2HB
    static const int sh_read;   // ?sh_read@filebuf@@2HB
    // inline in MSVCRT40's fstream.h (reads x_fd, filebuf +0x4c); modelled out of line for the native harnesses
    int fd() const;
    int is_open() const;  // x_fd != -1
};
class istream : virtual public ios {
public:
#ifdef _MSC_VER  // xpvalidate F09: MSVCIRT layout: vbptr, _fGline, x_gcount, then ios at +0x0c (??_8istream@@7B@ = {0, 12})
    int _fGline;   // +0x04
    int x_gcount;  // +0x08
#endif
    istream& operator>>(int& n);  // ??5istream@@QAEAAV0@AAH@Z
};
class ostream : virtual public ios {
#ifdef _MSC_VER  // xpvalidate F09: MSVCIRT layout: vbptr, x_floatused, then ios at +0x08 (??_8ofstream@@7B@ = {0, 8})
public:
    int x_floatused;  // +0x04
#endif
};
class ofstream : public ostream {
public:
    ofstream();   // ??0ofstream@@QAE@XZ
    ~ofstream();  // ??1ofstream@@UAE@XZ (a static one is destroyed through it at exit)
    void open(const char* name, int mode = ios::out, int prot = filebuf::openprot);  // ?open@ofstream@@QAEXPBDHH@Z
    void close();  // ?close@ofstream@@QAEXXZ
    // inline in MSVCRT40's fstream.h ((filebuf*)ios::bp: the vbase pointer read); modelled out of line natively
    filebuf* rdbuf() const;
    int is_open() const { return rdbuf()->is_open(); }
};
class ifstream : public istream {
public:
    ifstream(const char* name, int mode = ios::in, int prot = filebuf::openprot);  // ??0ifstream@@QAE@PBDHH@Z
    ~ifstream();  // destroyed through ??_Difstream@@QAEXXZ (the vbase destructor)
};
#ifdef _MSC_VER  // xpvalidate F09: the sizes MSVCIRT's constructors fill (Skeleton::LoadLimbData's local ifstream spans 0x5c bytes)
static_assert(sizeof(ifstream) == 0x5c, "MSVCIRT ifstream");
static_assert(sizeof(ofstream) == 0x58, "MSVCIRT ofstream");
#endif
