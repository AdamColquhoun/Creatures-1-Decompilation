// ---- Overview (plain English) ----
// The main window's toolbar. Besides the usual picture buttons (speak, help,
// web site, play, pause, follow creature, ...) it has a drop-down text box at the
// left where the player types words for the hand to "say" to the creatures. The
// last 10 phrases are kept in the drop-down list and saved with the world. Buttons
// 15 and up are filled in by LoadApplets with the installed kits.
// Creatures.exe (Creatures 1) main toolbar (reconstruction): the single MyToolBar (g_toolBar) is the CToolBar of
// the main frame. Besides its buttons it holds the speech combo box (the texts typed for the hand to say, the
// last 10 kept and saved with the world) in the place of button 0.
// Members are in src/mytoolbar.cpp; the DECLARE_SERIAL members are written out.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

// The toolbar with the speech drop-down box.
class MyToolBar : public CToolBar {  // 0xe8 bytes, vtable 0x00433fd8, CRuntimeClass 0x004399a8 (schema 1)
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();          // 0x0041dc20
    static const CRuntimeClass classMyToolBar;         // 0x004399a8 (its _GetBaseClass, 0x0041dc90, returns RUNTIME_CLASS(CToolBar))
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x0041dcc0

    CComboBox m_comboBox;   // +0xa0 the speech history (control ID 0xe803)
    CFont m_font;           // +0xe0 the combo box's font

    MyToolBar();                                       // 0x0041dcd0 sets g_toolBar (the destructor is implicit: scalar deleting destructor 0x0041dde0)
    virtual void Serialize(CArchive& ar);              // vtable +0x08, 0x0041e170 the history (a WORD count, then the strings)

    BOOL Create(CWnd* pParentWnd);                     // 0x0041de80 the buttons, the combo box and its font
    void GetSpeechText(CString& text);                 // 0x0041e0c0 the combo box's text, moved to the front of the history
};
#ifdef _MSC_VER
VALIDATE_SIZE(MyToolBar, 0xe8);
VALIDATE_OFFSET(MyToolBar, m_comboBox, 0xa0);
VALIDATE_OFFSET(MyToolBar, m_font, 0xe0);
#endif
extern MyToolBar* g_toolBar;  // 0x0043a144
void InstallApplet(char* name, char* a, char* b, int flag);  // 0x004142b0 (src/applet.cpp) CAOS TOOL: a new registry Tool<count> entry, then LoadApplets
extern char g_toolKey[];  // 0x004393fc "Tool#": InstallApplet overwrites the # with the tool count digit
void LoadApplets();  // 0x00414510 (src/applet.cpp) the registry's Tool<i> entries become applet slots, toolbar buttons and applet menu commands
