// ---- Overview (plain English) ----
// The Open/Save file box used when exporting and importing creatures (.exp files).
// ShowFileDialog wraps Windows' standard file dialog, refuses paths of 256 characters
// or more, and tidies the chosen name with TrimSpacesBeforeExtension, which removes
// stray spaces typed just before the extension ("Fred   .exp" becomes "Fred.exp").
// Creatures.exe (Creatures 1) the file dialog helper and its file name tidying (reconstruction).
// Declarations: src/sfcdoc.h. Free functions only.
#include <windows.h>
#include <string.h>
#include "sfcdoc.h"

// RE_HOOK(TrimSpacesBeforeExtension, 0x00411d90)
// RE_HOOK(ShowFileDialog, 0x00411ea0)
// Compiler-generated, not source: 0x00412020 (the inline ~CFileDialog) and 0x004122f0 (its base destructor call, reached from the EH funclet 0x0041207c).

// Removes the spaces directly before the last '.' of a file name.
// Works on the reversed string: copy the extension and the dot as they are, then
// skip spaces until the first other character, then copy the rest. With no '.'
// at all (Find returns -1, so extension = 0) it removes trailing spaces instead.
// 0x00411d90
CString TrimSpacesBeforeExtension(CString name)
{
    CString result;
    BOOL skipping = TRUE;
    int i;

    name.MakeReverse();
    result.Empty();
// Number of characters up to and including the last '.' (counted from the end).
    int extension = name.Find('.') + 1;
    for (i = 0; i < extension; i++)
        result += name[i];
    for (i = extension; i < name.GetLength(); i++) {
        if (!skipping || name[i] != ' ') {
            skipping = FALSE;
            result += name[i];
        }
    }
    result.MakeReverse();
    return CString(result);  // xpvalidate F11: MSVC 4 has no NRVO: the original copy-constructs the return value from result (MFC40 #481, 0x411e35) and then destroys result (#706, 0x411e47); `return result;` let clang build result in the return slot
}

// Shows the standard Open (open = TRUE) or Save As dialog. path holds the starting
// name and receives the chosen full path. Returns TRUE if the player picked a file,
// FALSE on Cancel. A path that is too long shows message 0xef18 and the dialog again.
// OFN flags: no Network button, don't change the current folder, hide the
// read-only box, ask before overwriting a file.
// 0x00411ea0
BOOL ShowFileDialog(BOOL open, char* path, LPCSTR filter, LPCSTR defExt, LPCSTR title)
{
    CFileDialog dialog(open, defExt, path, OFN_NONETWORKBUTTON | OFN_NOCHANGEDIR | OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, filter, NULL);
    dialog.m_ofn.lpstrTitle = title;
    while (dialog.DoModal() == IDOK) {
        CString name = dialog.GetPathName();
        if (name.GetLength() < 0x100) {  // the caller's buffer is 256 bytes or more
            name = TrimSpacesBeforeExtension(name);
            strcpy(path, name);
            return TRUE;
        }
        AfxMessageBox(0xef18, MB_OK, (UINT)-1);
    }
    return FALSE;
}
