// ---- Overview (plain English) ----
// A cut-down replacement for Microsoft's MFC library headers (MFC is the C++
// class library the Science Kit was written with in 1996). It declares only
// the classes and members the kit's code uses, laid out byte for byte like
// the real MFC 4.0 so the rebuilt program matches the original. This file has
// the basic pieces: the root CObject class, error (exception) classes, files
// and archives (CFile / CArchive read and write the kit's data files),
// drawing objects (fonts, palettes, pens, brushes, bitmaps, device contexts),
// the OLE automation client used to talk to the game, simple arrays, and
// Microsoft's old C++ file streams. Lines marked _MSC_VER apply only to the
// real Microsoft compiler build; the other branch is for native test builds.
//
// Minimal stand-in for the parts of MFC that Creatures.exe (Creatures 1, MFC40.DLL) uses (copied from creatures2's MFC 4.2 version).
// Ordinals: MFC40 ordinals are noted as "MFC40 ordinal N" (shared/mfc40_ordinals.tsv); other ordinal notes are still MFC42's.
// This is NOT the MFC header: it declares only the members the reconstructed code calls,
// with the 32-bit layouts the binary relies on. Out-of-line members are MFC42.DLL imports
// (ordinals noted); inline members reproduce code the binary shows as inlined.
#pragma once
#include <windows.h>
#include <string.h>
#include <time.h>  // struct tm (CTime::GetLocalTm)

#ifndef AFXAPI
#define AFXAPI __stdcall  // afxver_.h
#endif

class CArchive;
class CString;
struct CRuntimeClass;

// Root class: almost every MFC object derives from it (run-time type info,
// saving/loading through Serialize).
class CObject {  // vtable: GetRuntimeClass +0x00, destructor +0x04, Serialize +0x08, AssertValid +0x0c, Dump +0x10
public:
#ifdef _MSC_VER  // xpvalidate KF01 (the game's F04): MFC40's first CObject virtual (slot 0); without it the destructor sits in slot 0
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, MFC40 ordinal 3185
#endif
    virtual ~CObject() {}
    virtual void Serialize(CArchive& ar) {}  // afx.inl: CObject serializes nothing (exe copy 0x00401070)
    virtual void AssertValid() const {}      // release build: empty (exe copy 0x004010e0)
    virtual void Dump(void* dc) const {}     // CDumpContext&; release build: empty (exe copy 0x004010f0)
    static const CRuntimeClass classCObject;  // MFC40 data import, ordinal 1627
};

// Error objects thrown by MFC (e.g. a file that cannot be opened), and the
// TRY / CATCH macros.
// ---- exceptions ---------------------------------------------------------------------
class CException : public CObject {
public:
    BOOL m_bAutoDelete;
#ifdef _MSC_VER  // xpvalidate KF01 (the game's F04 / D17): MFC40 exports CException's constructor (#336) and its own
    // GetRuntimeClass (#3148); MFC40 CException adds GetErrorMessage (+0x14) and ReportError (+0x18) after Dump
    CException();                                                   // MFC40 ordinal 336
    virtual CRuntimeClass* GetRuntimeClass() const;                 // vtable +0x00, MFC40 ordinal 3148
    virtual BOOL GetErrorMessage(LPSTR lpszError, UINT nMaxError, UINT* pnHelpContext = NULL);  // vtable +0x14, MFC40 ordinal 2735
    virtual int ReportError(UINT nType = 0 /* MB_OK */, UINT nMessageID = 0);  // vtable +0x18, MFC40 ordinal 5003
#endif
    void Delete();                                                  // ordinal 2393
#ifndef _MSC_VER  // xpvalidate KF01: declared in the MFC40 virtual block
    virtual int ReportError(UINT nType = 0 /* MB_OK */, UINT nMessageID = 0);  // vtable +0x18
#endif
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
#else  // xpvalidate KF04 (the game's F06): MFC 4.0's constructor is inline (afx.inl); defined in mfc_app.h after CString
    inline CFileException(int cause = 0, LONG lOsError = -1, LPCSTR pstrFileName = NULL);
#endif
    virtual ~CFileException();  // instantiated in the program: Creatures.exe 0x004098d0 (scalar deleting Creatures.exe 0x00409850)
#ifdef _MSC_VER  // xpvalidate KF01 (the game's D04): MFC40's own overrides (#3151 returns classCFileException)
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, MFC40 ordinal 3151
    virtual BOOL GetErrorMessage(LPSTR lpszError, UINT nMaxError, UINT* pnHelpContext = NULL);  // +0x14, MFC40 ordinal 2736 (ret 0xc)
#endif
};
class CMemoryException : public CException {};
class COleException : public CException {  // vtable 0x00433cd8 in Creatures 1 (the compiler instantiates its destructor)
public:
    SCODE m_sc;                // +0x08
#ifdef _MSC_VER  // xpvalidate KF13 (the game's D17): MFC 4.0's constructor is inline (afxdisp.inl): CException() (#336),
    // then the exe's COleException vptr and m_sc = S_OK (Hatchery.exe CHatcheryDoc::Connect 0x004053aa-0x004053bd: call #336,
    // mov [ebp-0x10], 0; mov [ebp-0x18], Hatchery.exe 0x00408820). The "ordinal 336" note below bound COleException() itself to
    // CException's constructor, so the object kept CException's vptr and an unset m_sc
    COleException() : m_sc(S_OK) {}
#else
    COleException();           // MFC 4.0 inline: CException() (MFC40 ordinal 336), m_sc = S_OK
#endif
    virtual ~COleException();  // instantiated in the program: 0x00414bc0 (scalar deleting 0x00414b50)
#ifdef _MSC_VER  // xpvalidate KF01 (the game's D04 / D17): MFC40's own overrides (#3197 returns classCOleException)
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, MFC40 ordinal 3197
    virtual BOOL GetErrorMessage(LPSTR lpszError, UINT nMaxError, UINT* pnHelpContext = NULL);  // +0x14, MFC40 ordinal 2738
#endif
};
class COleDispatchException : public CException {
public:
    WORD m_wCode;
};

// Time stamps, file status and disk files.
// ---- files --------------------------------------------------------------------------
#ifdef GetCurrentTime
#undef GetCurrentTime  // winbase.h maps it to GetTickCount (MFC's afx.h undefines it too)
#endif
struct CTime {
    long m_time;  // time_t (32-bit in MSVC 6)
#ifdef _MSC_VER
    // xpvalidate KF05 (the game's D19): afx.h's CTime has user-declared constructors, so MSVC returns it through a hidden
    // result pointer: MFC40 #3326 GetCurrentTime is `push 0; call time; mov ecx, [esp+8]; mov [ecx], eax; mov eax, ecx; ret 4`,
    // and e.g. Owner's Kit's CCreatureRegister constructor 0x00407060 pushes &local first (0x004070a5 lea edx, [ebp-0x18]; push edx;
    // call #3326). Without a constructor clang's MSVC ABI returns the struct in EAX and passes no pointer.
    CTime() {}
#endif
    static CTime __stdcall GetCurrentTime();   // MFC42 ordinal 3811 (MFC40: 3326)
    CString Format(LPCSTR pFormat) const;      // ordinal 2820 (MFC40: 2473)
    // Injector ticks 13 / 14 (CObjectInjectorDlg::IsInDate 0x00403990): GetLocalTm is the import, the date parts its afx.inl inlines
    struct tm* GetLocalTm(struct tm* ptm = NULL) const;  // MFC40 ordinal 2905 (inferred)
    int GetYear() const { return GetLocalTm(NULL)->tm_year + 1900; }  // afx.inl
    int GetMonth() const { return GetLocalTm(NULL)->tm_mon + 1; }     // afx.inl
    int GetDay() const { return GetLocalTm(NULL)->tm_mday; }          // afx.inl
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
#ifdef _MSC_VER  // xpvalidate KF03 (the game's F03): mbstring.h / stdlib.h have C linkage (the MSVCRT40 exports)
extern "C" {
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
#ifndef _MSC_VER  // xpvalidate KF01: declared in the MFC40 virtual block
    BOOL Open(LPCSTR lpszFileName, UINT nOpenFlags, CFileException* pError = NULL);  // ordinal 5186
#endif
    virtual ~CFile();                             // ordinal 665 (MFC40: 592)
#ifdef _MSC_VER  // xpvalidate KF01 (the game's F04): MFC40 CFile virtual layout (mfc40.dll's CFile vtable, constructor #340)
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
#ifndef _MSC_VER  // xpvalidate KF01: declared in the MFC40 virtual block
    DWORD GetLength() const;                      // ordinal 3318
#endif
#ifndef _MSC_VER  // xpvalidate KF01: declared in the MFC40 virtual block
    virtual UINT Read(void* lpBuf, UINT nCount);  // ordinal 5442 (MFC40: 4819; Creatures 1 also calls it through the vtable, +0x3c)
#endif
#ifndef _MSC_VER  // xpvalidate KF01: declared in the MFC40 virtual block
    virtual LONG Seek(LONG lOff, UINT nFrom);     // ordinal 5773 (MFC40: 5110; vtable +0x30)
#endif
    void SeekToBegin() { Seek(0, begin); }        // inline in MFC: a virtual Seek call
#ifndef _MSC_VER  // xpvalidate KF01: declared in the MFC40 virtual block
    void Write(const void* lpBuf, UINT nCount);   // MFC40 ordinal 5658 (virtual in MFC, vtable +0x40; called directly on a local CFile)
#endif
#ifndef _MSC_VER  // xpvalidate KF01: declared in the MFC40 virtual block
    virtual void Close();                         // ordinal 1979 (MFC40: 1725; vtable +0x54)
#endif
    BOOL GetStatus(CFileStatus& rStatus) const;   // ordinal 3789
    static BOOL __stdcall GetStatus(LPCSTR lpszFileName, CFileStatus& rStatus);  // MFC40 ordinal 3307 (LocateFile)
    static void __stdcall Remove(LPCSTR lpszFileName);  // MFC40 ordinal 4940 (Skeleton::DeleteSpriteFile)
#ifdef _MSC_VER  // xpvalidate KF01: MFC40's own override (mfc40.dll #3149: `mov eax, <classCFile>; ret`), slot 0 of the kit's vtable copy
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, MFC40 ordinal 3149
#endif
};

class CStdioFile : public CFile {
public:
    void* m_pStream;                                 // +0x10 FILE*
    CStdioFile();                                    // MFC42 ordinal 533
    CStdioFile(LPCSTR lpszFileName, UINT nOpenFlags);  // MFC42 ordinal 532
    BOOL Open(LPCSTR lpszFileName, UINT nOpenFlags, CFileException* pError = NULL);  // ordinal 5194
    void WriteString(LPCSTR lpsz);                   // ordinal 6407
    virtual ~CStdioFile();                           // ordinal 798
    UINT Read(void* lpBuf, UINT nCount);             // ordinal 5448
    LONG Seek(LONG lOff, UINT nFrom);                // ordinal 5778
    void Write(const void* lpBuf, UINT nCount);      // ordinal 6392
    void Close();                                    // ordinal 1997
#ifdef _MSC_VER  // xpvalidate KF01: MFC40's own override (mfc40.dll #3245: `mov eax, <classCStdioFile>; ret`), slot 0 of the kit's vtable copy
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, MFC40 ordinal 3245
#endif
};

// CArchive: reads and writes values to a file in MFC's binary format (used for
// the .spr, .str and settings files).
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
    ~CArchive();                                   // ordinal 603
    void Close();                                  // ordinal 1969
    void Flush();                                  // MFC40 ordinal 2456
    void FillBuffer(UINT nBytesNeeded);            // MFC40 ordinal 2403
    UINT Read(void* lpBuf, UINT nMax);             // ordinal 5440 (MFC40: 4817)
    void Write(const void* lpBuf, UINT nMax);      // ordinal 6383 (MFC40: 5656)
    DWORD ReadCount();                             // ordinal 5450
    CObject* ReadObject(const CRuntimeClass* pClass);  // ordinal 5460 (MFC40: 4836)
    void WriteObject(const CObject* pOb);          // ordinal 6400 (MFC40: 5671)
    void WriteCount(DWORD dwCount);                // ordinal 6394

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

// Drawing objects and device contexts (the things Windows draws with).
// ---- GDI wrappers -------------------------------------------------------------------
HINSTANCE __stdcall AfxFindResourceHandle(LPCSTR lpszName, LPCSTR lpszType);  // MFC40 ordinal 1014 (also in mfc_app.h)
class CGdiObject : public CObject {  // vtable 0x00433268
public:
    HGDIOBJ m_hObject;  // +0x04
    CGdiObject() : m_hObject(NULL) {}
    virtual ~CGdiObject() { DeleteObject(); }  // emitted out of line at 0x004099c0
#ifdef _MSC_VER  // xpvalidate KF01 (the game's D04): MFC40's own override (mfc40.dll #3158: `mov eax, <classCGdiObject>; ret`)
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, MFC40 ordinal 3158
#endif
    BOOL Attach(HGDIOBJ hObject);  // MFC40 ordinal 1426
    HGDIOBJ Detach();              // ordinal 2452 (MFC40: 2146, inferred: Owner's Kit 0x0040cf30)
    BOOL DeleteObject();           // MFC40 ordinal 2115
    HGDIOBJ GetSafeHandle() const { return this == NULL ? NULL : m_hObject; }
    BOOL CreateStockObject(int nIndex) { return (m_hObject = ::GetStockObject(nIndex)) != NULL; }
    int GetObject(int nCount, LPVOID lpObject) const { return ::GetObject(m_hObject, nCount, lpObject); }
    static CGdiObject* __stdcall FromHandle(HGDIOBJ hObject);  // ordinal 2860
};

class CFont : public CGdiObject {
#ifdef _MSC_VER  // xpvalidate KD03: MFC40's own override (mfc40.dll #3153: `mov eax, <classCFont>; ret`), slot 0 of the
    // kit's CFont vtable copies (e.g. OwnersKit.exe 0x0040eeb0 / 0x0040eec8)
public:
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, MFC40 ordinal 3153
#endif
};
class CPalette : public CGdiObject {  // inline in MFC 4.0 (Hatchery: vtable 0x004086c0, scalar deleting destructor 0x00404fb0;
public:                               // CGdiObject's vtable Hatchery.exe 0x004086d8, its destructor Creatures.exe 0x00404f50)
    CPalette() {}
    virtual ~CPalette() {}
    BOOL CreatePalette(LPLOGPALETTE lpLogPalette) { return Attach(::CreatePalette(lpLogPalette)); }  // afxwin1.inl
    static const CRuntimeClass classCPalette;  // MFC40 data import, ordinal 1655 (inferred; Score Kit CDIBPal's _GetBaseClass 0x00401070)
#ifdef _MSC_VER  // xpvalidate KF01: MFC40's own override (mfc40.dll #3213: `mov eax, <classCPalette>; ret`), slot 0 of the kit's vtable copy
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, MFC40 ordinal 3213
#endif
};
class CPen : public CGdiObject {  // inline in MFC 4.0 (vtable 0x004341a8 in Creatures 1)
public:
    CPen() {}
    BOOL CreatePen(int nPenStyle, int nWidth, COLORREF crColor) { return Attach(::CreatePen(nPenStyle, nWidth, crColor)); }  // afxwin1.inl
#ifdef _MSC_VER  // xpvalidate KF01: MFC40's own override (mfc40.dll #3214: `mov eax, <classCPen>; ret`), slot 0 of the kit's vtable copy
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, MFC40 ordinal 3214
#endif
};

class CBrush : public CGdiObject {  // vtable 0x00433c38 (destructor emitted at Creatures.exe 0x004115a0)
public:
    CBrush() {}
    virtual ~CBrush() {}
#ifdef _MSC_VER  // xpvalidate KF01: MFC40's own override (mfc40.dll #3112: `mov eax, <classCBrush>; ret`), slot 0 of the kit's vtable copy
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, MFC40 ordinal 3112
#endif
};

class CBitmap : public CGdiObject {  // vtable 0x00433250 (destructor emitted at 0x00409a90)
public:
    CBitmap() {}
    virtual ~CBitmap() {}
    static CBitmap* FromHandle(HBITMAP hBitmap) { return (CBitmap*)CGdiObject::FromHandle(hBitmap); }
    BOOL LoadBitmap(UINT nIDResource)
    {
        return Attach(::LoadBitmap(AfxFindResourceHandle(MAKEINTRESOURCE(nIDResource), RT_BITMAP), MAKEINTRESOURCE(nIDResource)));
    }
    int GetBitmap(BITMAP* pBitMap) { return ::GetObject(m_hObject, sizeof(BITMAP), pBitMap); }
#ifdef _MSC_VER  // xpvalidate KF01: MFC40's own override (mfc40.dll #3110: `mov eax, <classCBitmap>; ret`), slot 0 of the kit's vtable copy
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, MFC40 ordinal 3110
#endif
};

struct CPoint;  // mfc_app.h (CDC::MoveTo's result)
class CDC : public CObject {
public:
    HDC m_hDC;        // +0x04
    HDC m_hAttribDC;  // +0x08
    BOOL m_bPrinting; // +0x0c
    CDC();                                                  // MFC40 ordinal 314
    virtual ~CDC();                                         // MFC40 ordinal 569
#ifdef _MSC_VER  // xpvalidate KF01: MFC40 CDC virtual layout (mfc40.dll's CDC vtable 0x61b2afec, constructor #314; slot -> ordinal
    // from the vtable, names by MFC 4.0's afxwin.h declaration order checked against the ordinals' alphabetical order; TextOut +0x64
    // is called through the vtable by the kits, e.g. Owner's Kit 0x0040ca90)
    virtual CRuntimeClass* GetRuntimeClass() const;                         // +0x00, MFC40 ordinal 3133
    virtual void SetAttribDC(HDC hDC);                                      // +0x14, MFC40 ordinal 5196
    virtual void SetOutputDC(HDC hDC);                                      // +0x18, MFC40 ordinal 5366
    virtual void ReleaseAttribDC();                                         // +0x1c, MFC40 ordinal 4930
    virtual void ReleaseOutputDC();                                         // +0x20, MFC40 ordinal 4936
    virtual int SaveDC();                                                   // +0x24, MFC40 ordinal 5075
    virtual BOOL RestoreDC(int nSavedDC);                                   // +0x28, MFC40 ordinal 5026
    virtual CGdiObject* SelectStockObject(int nIndex);                      // +0x2c, MFC40 ordinal 5130
    virtual CFont* SelectObject(CFont* pFont);                              // +0x30, MFC40 ordinal 5125
    virtual COLORREF SetBkColor(COLORREF crColor);                          // +0x34, MFC40 ordinal 5205
    virtual COLORREF SetTextColor(COLORREF crColor);                        // +0x38, MFC40 ordinal 5467
    virtual int SetMapMode(int nMapMode);                                   // +0x3c, MFC40 ordinal 5332
    virtual POINT SetViewportOrg(int x, int y);                             // +0x40, MFC40 ordinal 5482
    virtual POINT OffsetViewportOrg(int nWidth, int nHeight);               // +0x44, MFC40 ordinal 3816
    virtual SIZE SetViewportExt(int cx, int cy);                            // +0x48, MFC40 ordinal 5479
    virtual SIZE ScaleViewportExt(int xNum, int xDenom, int yNum, int yDenom);  // +0x4c, MFC40 ordinal 5094
    virtual SIZE SetWindowExt(int cx, int cy);                              // +0x50, MFC40 ordinal 5485
    virtual SIZE ScaleWindowExt(int xNum, int xDenom, int yNum, int yDenom);  // +0x54, MFC40 ordinal 5097
    virtual int GetClipBox(LPRECT lpRect) const;                            // +0x58, MFC40 ordinal 2608
    virtual BOOL PtVisible(int x, int y) const;                             // +0x5c, MFC40 ordinal 4717
    virtual BOOL RectVisible(LPCRECT lpRect) const;                         // +0x60, MFC40 ordinal 4857
    virtual BOOL TextOut(int x, int y, LPCSTR lpszString, int nCount);     // +0x64, MFC40 ordinal 5538
    virtual BOOL ExtTextOut(int x, int y, UINT nOptions, LPCRECT lpRect, LPCSTR lpszString, UINT nCount, LPINT lpDxWidths);  // +0x68, MFC40 ordinal 2396
    virtual SIZE TabbedTextOut(int x, int y, LPCSTR lpszString, int nCount, int nTabPositions, LPINT lpnTabStopPositions, int nTabOrigin);  // +0x6c, MFC40 ordinal 5534
    virtual int DrawText_slot(LPCSTR lpszString, int nCount, LPRECT lpRect, UINT nFormat);  // +0x70, MFC40 ordinal 2270 (CDC::DrawText's slot; the kits call the afxwin1.inl inline below)
    virtual BOOL GrayString(CBrush* pBrush, BOOL (CALLBACK* lpfnOutput)(HDC, LPARAM, int), LPARAM lpData, int nCount, int x, int y, int nWidth, int nHeight);  // +0x74, MFC40 ordinal 3394
    virtual int Escape(int nEscape, int nCount, LPCSTR lpszInData, LPVOID lpOutData);  // +0x78, MFC40 ordinal 2355
#endif
    BOOL Attach(HDC hDC);                                   // MFC40 ordinal 1425
    static CDC* __stdcall FromHandle(HDC hDC);              // MFC40 ordinal 2510 (inferred: Hatchery CHatcheryView 0x004039c0 / 0x00404df0)
    CPalette* SelectPalette(CPalette* pPalette, BOOL bForceBackground);  // MFC40 ordinal 5127 (inferred: the same + DrawScene 0x004035e0)
    UINT RealizePalette() { return ::RealizePalette(m_hDC); }            // afxwin1.inl
    int GetDeviceCaps(int nIndex) const { return ::GetDeviceCaps(m_hAttribDC, nIndex); }  // afxwin1.inl
    static CGdiObject* __stdcall SelectGdiObject(HDC hDC, HGDIOBJ h);  // MFC40 ordinal 5121
    HDC GetSafeHdc() const { return this == NULL ? NULL : m_hDC; }
    BOOL CreateCompatibleDC(CDC* pDC) { return Attach(::CreateCompatibleDC(pDC->GetSafeHdc())); }
    CBitmap* SelectObject(CBitmap* pBitmap) { return (CBitmap*)SelectGdiObject(m_hDC, pBitmap->GetSafeHandle()); }
#ifndef _MSC_VER  // xpvalidate KF01: declared in the MFC40 virtual block
    CFont* SelectObject(CFont* pFont);                      // ordinal 5789
#endif
    CPen* SelectObject(CPen* pPen);                         // MFC40 ordinal 5124
    CPoint MoveTo(int x, int y);                            // MFC40 ordinal 3784 (the CPoint through a hidden result pointer)
    BOOL LineTo(int x, int y);                              // MFC40 ordinal 3630
    UINT SetTextAlign(UINT nFlags);                         // MFC40 ordinal 5465
    // afxwin1.inl (CRgn is not modelled: the update region is any GDI object; Science Kit CMonitorPage::ScrollTrace passes NULL)
    BOOL ScrollDC(int dx, int dy, LPCRECT lpRectScroll, LPCRECT lpRectClip, CGdiObject* pRgnUpdate, LPRECT lpRectUpdate)
    {
        return ::ScrollDC(m_hDC, dx, dy, lpRectScroll, lpRectClip, pRgnUpdate == NULL ? NULL : (HRGN)pRgnUpdate->m_hObject, lpRectUpdate);
    }
    int SetBkMode(int nBkMode);                             // ordinal 5875 (MFC40: 5207, inferred: Owner's Kit 0x0040ca90)
    BOOL DeleteDC();                                        // MFC40 ordinal 2106 (inferred: Owner's Kit 0x0040ca90)
    // virtual in MFC (CDC vtable +0x64 in MFC40, called through the vtable: Owner's Kit 0x0040ca90); modelled non-virtual so the drivers
    // that define CDC's key function need not define it (as CWnd::WindowProc in mfc_app.h)
#ifndef _MSC_VER  // xpvalidate KF01: declared in the MFC40 virtual block
    BOOL TextOut(int x, int y, LPCSTR lpszString, int nCount);
#endif
    inline BOOL TextOut(int x, int y, const CString& str);  // afxwin1.inl, defined after CString (mfc_app.h)
#ifndef _MSC_VER  // xpvalidate KF01: declared in the MFC40 virtual block
    COLORREF SetTextColor(COLORREF crColor);                // ordinal 6172 (virtual in MFC; called directly here)
#endif
    void FillRect(LPCRECT lpRect, CBrush* pBrush) { ::FillRect(m_hDC, lpRect, (HBRUSH)pBrush->GetSafeHandle()); }
    BOOL DrawIcon(int x, int y, HICON hIcon) { return ::DrawIcon(m_hDC, x, y, hIcon); }  // afxwin1.inl (Observation CObservationDlg::OnPaint 0x004025b0)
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
#ifdef _MSC_VER  // xpvalidate KF01: MFC40's own override (mfc40.dll #3116: `mov eax, <classCClientDC>; ret`), slot 0 of the kit's vtable copy
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, MFC40 ordinal 3116
#endif
};

// Talking to another program through OLE automation: the kit uses this to send
// CAOS scripts to the game (see sfcdispatch.h).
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
    void ReleaseDispatch();                                                // ordinal 5575
    void __cdecl InvokeHelper(DISPID dwDispID, WORD wFlags, VARTYPE vtRet, void* pvRet,
                              const BYTE* pbParamInfo, ...);               // ordinal 4033
};

// Arrays of pointers / objects that grow as needed.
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
#ifdef _MSC_VER  // xpvalidate KF01: MFC40's own override (mfc40.dll #3222: `mov eax, <classCPtrArray>; ret`), slot 0 of the kit's vtable copy
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, MFC40 ordinal 3222
#endif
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
#ifdef _MSC_VER  // xpvalidate KF01: MFC40's own override (mfc40.dll #3184: `mov eax, <classCObArray>; ret`), slot 0 of the kit's vtable copy
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, MFC40 ordinal 3184
#endif
};

// Typed array template.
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
        SetSize(nIndex + 1, -1);  // out-of-line in the binary (CArray<int,int>::SetSize 0x00404c30)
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

    // Behaviour as inlined in SpriteFile::Load (Creatures.exe 0x00407880): new elements are zeroed;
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

// Microsoft's old C++ stream classes (file input/output).
// ---- MSVCRT40 old iostreams (msvcrt40.dll imports) ----------------------------------------------------------------
class ios {
public:
#ifdef _MSC_VER  // xpvalidate KF07 (the game's F09): MSVCIRT's ios is 0x50 bytes (??0ios@@IAE@XZ writes up to +0x34 and a CRITICAL_SECTION at +0x38)
    BYTE m_iosData[0x50 - 4];
#endif
    enum open_mode { in = 0x01, out = 0x02, ate = 0x04, app = 0x08, trunc = 0x10, nocreate = 0x20, noreplace = 0x40, binary = 0x80 };
    virtual ~ios();  // ??1ios@@UAE@XZ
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
#ifdef _MSC_VER  // xpvalidate KF07: MSVCIRT layout (istream): vbptr, then these, then ios (the game's F09)
    int _fGline, x_gcount;
#endif
    istream& operator>>(int& n);  // ??5istream@@QAEAAV0@AAH@Z
};
class ostream : virtual public ios {
#ifdef _MSC_VER  // xpvalidate KF07: MSVCIRT layout (ostream): vbptr, then these, then ios (the game's F09)
public:
    int x_floatused;
private:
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
