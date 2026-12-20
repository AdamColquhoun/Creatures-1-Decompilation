// ---- Overview (plain English) ----
// CShopItem: one injectable object from a .cob file (the "shop" of add-on objects). Besides CItem's
// picture and name it holds how many may still be injected, a "use by" date, the object scripts
// (CAOS SCRP commands that install the object's event scripts in the game) and the install scripts
// (CAOS that creates the object in the world). Serialize reads / writes one record of the file.
// Example (Cave Fly.COB): 10 left, no date, 4 object scripts "scrp 2 10 13 7, ...", one install
// script "inst,vrsn 2,sys: wtop,reps 6 ... new: simp mosq 6 0 8000 0 ... repe ...,endm".
// Injector.exe (Creatures 1 applet "Object Injector") injectable object CShopItem (reconstruction; tick 12 scaffold: every hooked member starts as
// the placeholder body, the reference bodies are in refs/items/shopitem_ref.cpp). Class declaration:
// src/shopitem.h. Expanded from IMPLEMENT_SERIAL(CShopItem, CItem, 1) (MFC 4.0, _AFXDLL; no operator>>(CArchive&, CShopItem*&) in the
// program). Compiler-generated or inline MFC code, not reconstructed as source: 0x004079c0 _GetBaseClass (the static function below),
// 0x004079d0 / 0x004079e0 the AFX_CLASSINIT initializer (static object 0x0040e7b4), 0x00407b30 the scalar deleting destructor, the EH
// funclets 0x004079b2 (CreateObject: CObject::operator delete 0x00401360), 0x00407ac4..0x00407b1b (constructor: ~CString
// m_installScript, ~CStringArray m_installScripts / m_objectScripts, ~CString m_unknown34 / 30 / 2c / m_objectScript, ~CItem 0x00401170),
// 0x00407bd7..0x00407c2e (destructor: the same), 0x00407e23 / 0x00407e35 (Serialize: ~CString of GetAt's copy); the out-of-line inline
// CArchive::operator<<(DWORD) 0x00408030 / operator>>(DWORD&) 0x00408060 (Serialize calls them for the first two / all three DWORDs of the
// date; the others are inlined). GetObjectScript / GetInstallScript (header-inline in the original) were emitted in the
// CObjectInjectorDlg file (0x00402990 / 0x00402a20, with their funclets 0x004029f5 / 0x00402a0e / 0x00402a85 / 0x00402a9e), as was the
// inline CStringArray::GetAt copy 0x00402ab0 (funclet 0x00402afe) they and Serialize call.
#include <windows.h>
#include "shopitem.h"

// RE_CLASS(CShopItem)
// RE_HOOK(GetObjectScript, 0x00402990)
// RE_HOOK(GetInstallScript, 0x00402a20)
// RE_HOOK(CreateObject, 0x00407950)
// RE_HOOK(GetRuntimeClass, 0x004079f0)
// RE_HOOK(CShopItem, 0x00407a00)
// RE_HOOK(~CShopItem, 0x00407b50)
// RE_HOOK(Serialize, 0x00407c40)

// MFC plumbing (IMPLEMENT_SERIAL): base class CItem and run-time class record, schema 1.
static CRuntimeClass* __stdcall CShopItem_GetBaseClass()  // 0x004079c0
{
    return RUNTIME_CLASS(CItem);  // 0x0040e058
}

const CRuntimeClass CShopItem::classCShopItem = {"CShopItem", sizeof(CShopItem), 1, &CShopItem::CreateObject, &CShopItem_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CShopItem(RUNTIME_CLASS(CShopItem));  // 0x0040e7b4

// Returns a copy of object script number nIndex (no range check).
// 0x00402990
CString CShopItem::GetObjectScript(int nIndex)
{
    // xpvalidate KF11 (as the game's F11 / Owner's Kit KF08): MSVC 4 elides no copy. The original calls the out-of-line
    // CStringArray::GetAt 0x00402ab0 into a temporary (its own copy, CString(const CString&) MFC40 #481), copy-constructs the
    // return value from it (#481) and destroys the temporary (~CString #706); `return m_objectScripts.GetAt(nIndex);` built the
    // element's copy in the return slot (one #481, no #706)
    CString element = m_objectScripts.GetAt(nIndex);
    return CString(element);
}

// Returns a copy of install script number nIndex (no range check: see R-INJ-15).
// 0x00402a20
CString CShopItem::GetInstallScript(int nIndex)
{
    // xpvalidate KF11: as GetObjectScript (GetAt into a temporary, a copy of it returned, the temporary destroyed)
    CString element = m_installScripts.GetAt(nIndex);
    return CString(element);
}

// Factory function used by MFC's run-time class system.
// 0x00407950
CObject* __stdcall CShopItem::CreateObject()
{
    return new CShopItem;
}

// MFC run-time type information: says "I am a CShopItem".
// 0x004079f0
CRuntimeClass* CShopItem::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CShopItem::classCShopItem;
}

// Constructor: nothing left, empty script lists (growing 4 at a time).
// 0x00407a00
CShopItem::CShopItem()
{
    m_quantity = 0;
    m_objectScripts.SetSize(0, 4);
    m_installScripts.SetSize(0, 4);
}

// Destructor: nothing by hand.
// 0x00407b50
CShopItem::~CShopItem()
{
}

// Writes or reads one object record. Layout (little-endian): WORD number left, DWORD expiry month,
// DWORD expiry day, DWORD expiry year, WORD object-script count, WORD install-script count, WORD
// install scripts used so far, WORD inject-all flag, the object scripts, the install scripts (MFC
// strings), then CItem's part (picture, name, description).
// 0x00407c40
void CShopItem::Serialize(CArchive& ar)
{
    if (ar.IsStoring())
    {
        WORD quantity = (WORD)m_quantity;
        // (These four-line blocks are MFC's inline CArchive "<< WORD" / ">> WORD": make room in the
        // archive's buffer if needed, then copy the value directly.)
        if (ar.m_lpBufMax < ar.m_lpBufCur + 2)
            ar.Flush();
        *(WORD*)ar.m_lpBufCur = quantity;
        ar.m_lpBufCur += 2;

        ar << m_expiryMonth;
        ar << m_expiryDay;

        DWORD year = m_expiryYear;
        if (ar.m_lpBufMax < ar.m_lpBufCur + 4)
            ar.Flush();
        *(DWORD*)ar.m_lpBufCur = year;
        ar.m_lpBufCur += 4;

        WORD numObjectScripts = (WORD)m_numObjectScripts;
        if (ar.m_lpBufMax < ar.m_lpBufCur + 2)
            ar.Flush();
        *(WORD*)ar.m_lpBufCur = numObjectScripts;
        ar.m_lpBufCur += 2;

        WORD numInstallScripts = (WORD)m_numInstallScripts;
        if (ar.m_lpBufMax < ar.m_lpBufCur + 2)
            ar.Flush();
        *(WORD*)ar.m_lpBufCur = numInstallScripts;
        ar.m_lpBufCur += 2;

        WORD used = (WORD)m_used;
        if (ar.m_lpBufMax < ar.m_lpBufCur + 2)
            ar.Flush();
        *(WORD*)ar.m_lpBufCur = used;
        ar.m_lpBufCur += 2;

        WORD injectAll = (WORD)m_injectAll;
        if (ar.m_lpBufMax < ar.m_lpBufCur + 2)
            ar.Flush();
        *(WORD*)ar.m_lpBufCur = injectAll;
        ar.m_lpBufCur += 2;

        int i = 0;
        if (0 < m_numObjectScripts)
        {
            do
            {
                // Saving uses the stored counts, not the arrays' real sizes; they always agree because both come from
                // the same load.
                ar << m_objectScripts.GetAt(i);
                i++;
            } while (i < m_numObjectScripts);
        }

        int j = 0;
        if (0 < m_numInstallScripts)
        {
            do
            {
                ar << m_installScripts.GetAt(j);
                j++;
            } while (j < m_numInstallScripts);
        }
    }
    else
    {
        WORD quantity;
        DWORD month, day, year;

        if (ar.m_lpBufMax < ar.m_lpBufCur + 2)
            ar.FillBuffer((UINT)(ar.m_lpBufCur - ar.m_lpBufMax) + 2);
        quantity = *(WORD*)ar.m_lpBufCur;
        ar.m_lpBufCur += 2;

        ar >> month;
        ar >> day;
        ar >> year;

        // The counts are stored as 16-bit numbers in the file but kept as ints here.
        m_quantity = quantity;
        m_expiryMonth = month;
        m_expiryDay = day;
        m_expiryYear = year;

        WORD numObjectScripts, numInstallScripts, used, injectAll;

        if (ar.m_lpBufMax < ar.m_lpBufCur + 2)
            ar.FillBuffer((UINT)(ar.m_lpBufCur - ar.m_lpBufMax) + 2);
        numObjectScripts = *(WORD*)ar.m_lpBufCur;
        ar.m_lpBufCur += 2;

        if (ar.m_lpBufMax < ar.m_lpBufCur + 2)
            ar.FillBuffer((UINT)(ar.m_lpBufCur - ar.m_lpBufMax) + 2);
        numInstallScripts = *(WORD*)ar.m_lpBufCur;
        ar.m_lpBufCur += 2;

        if (ar.m_lpBufMax < ar.m_lpBufCur + 2)
            ar.FillBuffer((UINT)(ar.m_lpBufCur - ar.m_lpBufMax) + 2);
        used = *(WORD*)ar.m_lpBufCur;
        ar.m_lpBufCur += 2;

        if (ar.m_lpBufMax < ar.m_lpBufCur + 2)
            ar.FillBuffer((UINT)(ar.m_lpBufCur - ar.m_lpBufMax) + 2);
        injectAll = *(WORD*)ar.m_lpBufCur;
        ar.m_lpBufCur += 2;

        m_numObjectScripts = numObjectScripts;
        m_numInstallScripts = numInstallScripts;
        m_used = used;
        m_injectAll = injectAll;

        int i = 0;
        // The scripts are read into a scratch string and appended to the array one by one. The counts come
        // straight from the file, so a damaged file can ask for up to 65535 scripts (reading then fails with
        // an MFC archive exception).
        if (numObjectScripts != 0)
        {
            do
            {
                i++;
                ar >> m_objectScript;
                m_objectScripts.Add(m_objectScript);
                m_objectScript.Empty();
            } while (i < m_numObjectScripts);
        }

        int j = 0;
        if (0 < m_numInstallScripts)
        {
            do
            {
                j++;
                ar >> m_installScript;
                m_installScripts.Add(m_installScript);
                m_installScript.Empty();
            } while (j < m_numInstallScripts);
        }
    }

    CItem::Serialize(ar);
}
