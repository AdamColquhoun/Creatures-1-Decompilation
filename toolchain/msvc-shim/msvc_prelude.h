// Forced include for the xpvalidate MSVC-ABI build: MFC's message-map member pointers are single-inheritance
// (4 bytes) in the original; the reconstruction typedefs AFX_PMSG while CCmdTarget is still incomplete.
#pragma once
class __single_inheritance CObject;
class __single_inheritance CCmdTarget;
class __single_inheritance CWnd;
