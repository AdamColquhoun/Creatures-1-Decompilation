// ---- Overview (plain English) ----
// SFCDoc is the "document" in MFC's document/view design, and in Creatures the document IS the world.
// There is exactly one of it (g_doc). This file holds:
//   - the global lists every part of the game shares: all objects (g_objects), the creatures
//     (g_creatures), the creatures shown in the Creatures menu (g_population), the background scenery,
//     and the objects that have died but may still be referred to (g_deadObjects);
//   - the game loop: Tick() runs every timer tick and calls, in turn, the scripts, the brains, the
//     instincts, the senses, the biochemistry and so on (see s_tickPhases below);
//   - loading, saving and backing up the world file (world.sfc), and the periodic auto-save;
//   - exporting a creature to a .exp file (it leaves this world) and importing one back;
//   - the menu commands that act on the world: pick a creature, favourite places, pause / play,
//     new male / female test norns, infect, kill, the web-page link, and so on.
// The window side (scrolling, drawing) lives in SFCView / CWorldWnd; the application object in SFCApp.
//
// Creatures.exe (Creatures 1) world document (reconstruction). Class declaration: src/sfcdoc.h.
// IMPLEMENT_DYNCREATE(SFCDoc, CDocument), its message map, (empty) dispatch map and interface map expanded (MFC 4.0,
// _AFXDLL). Compiler-generated, not reconstructed as source: 0x00401820 / 0x00401830 the AFX_CLASSINIT initializer
// (static object below), 0x004019a0 scalar deleting destructor, 0x004019c0 / 0x00401a60 the inline destructors of
// CFavouritePlace / CScore the member destruction uses, 0x00401800 and the EH funclets. Stage A members only: the
// other handlers are declared in sfcdoc.h and reconstructed in later stages.
// The module's global arrays and palettes (defined below for the MSVC build, data audit D05; the gate's drivers define
// their own) are built and torn down by compiler-generated code that comes first in .text, just before SFCDoc's code;
// not source (the initialiser-table entry / the constructor call it makes / the atexit destructor; the program's own
// copy of the array class's vtable / its scalar deleting destructor; data audit 2026-12-19 corrected this list):
//   g_entityList 0x0043b068: 0x00401000 / 0x00401010 / 0x00401090; vtable copy 0x004327b0 / 0x00401100
//   g_objects 0x0043aab8: 0x00401170 / 0x00401180 / 0x004011f0; 0x004327c8 / 0x00401240
//   g_creatures 0x0043b088: 0x004012b0 / 0x004012c0 / 0x00401330; 0x004327e0 / 0x00401380
//   g_population 0x0043b0a8: 0x004013f0 / 0x00401400 / 0x00401470; 0x004327e0
//   g_sceneryList 0x0043a7c0: 0x004014c0 / 0x004014d0 / 0x00401540; 0x004327f8 / 0x00401590
//   g_deadObjects 0x0043a7d8: 0x00401600 / 0x00401610 / 0x00401680; 0x004327c8
//   the TintPalettes 0x0043b0c0 / 0x0043a7f0 / 0x0043ada0 / 0x0043aad8: 0x004016d0 / 0x004016f0 / 0x00401710 / 0x00401730
//   g_gamePalette 0x0043aacc: 0x00401750 / 0x00401760 / 0x00401780
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "sfcdoc.h"
#include "creature.h"
#include "macro.h"
#include "soundmanager.h"
#include "genome.h"
#include "simpleobject.h"
#include "registry.h"
#include "entity.h"
#include "scenery.h"
#include "gallery.h"
#include "winbmp.h"
#include <stdio.h>
#include <time.h>

// Below: the actual storage for the game-wide global variables. Most of the game reaches the world
// through these globals rather than through g_doc.
#ifdef _MSC_VER  // data audit D05: the program's globals with no definition in src/ until 2026-12-19 (the gate's drivers
// define their own, so the definitions are for the MSVC build). The constructed ones run first in Creatures.exe, from
// this unit's initialisers 0x00401000-0x00401780 (C++ initialiser table 0x00438004-0x0043802c, before SFCDoc's
// AFX_CLASSINIT 0x00401820), in this order; each array also registers its atexit destructor.
#include "skeleton.h"
#include "mapdata.h"
#include "object.h"
#include "display.h"
#include "eventbar.h"
#include "mytoolbar.h"
#include "sfcview.h"
CPtrArray g_entityList;          // 0x0043b068 (initialiser 0x00401000, atexit 0x00401090)
CObArray g_objects;              // 0x0043aab8 (0x00401170, atexit 0x004011f0)
CObArray g_creatures;            // 0x0043b088 (0x004012b0, atexit 0x00401330)
CObArray g_population;           // 0x0043b0a8 (0x004013f0, atexit 0x00401470)
CObArray g_sceneryList;          // 0x0043a7c0 (0x004014c0, atexit 0x00401540)
CObArray g_deadObjects;          // 0x0043a7d8 (0x00401600, atexit 0x00401680)
TintPalette g_tintPalette;       // 0x0043b0c0 (0x004016d0: TintPalette() 0x004200f0)
TintPalette g_palette0043a7f0;   // 0x0043a7f0 (0x004016f0)
TintPalette g_palette0043ada0;   // 0x0043ada0 (0x00401710)
TintPalette g_palette0043aad8;   // 0x0043aad8 (0x00401730)
GamePalette g_gamePalette;       // 0x0043aacc (0x00401750: GamePalette() 0x004206f0, atexit 0x00401780 ~GamePalette)
// zero-initialised (.bss, all 0 in the file); their units are not recoverable from the image
// Pointers to the single instance of each main piece of the program, filled in as each one is created.
// Note: g_pointer is NOT the mouse pointer. It is the currently selected creature (the one the hand
// is "looking after", shown in the title bar); the hand/mouse pointer object is g_pointerTool.
SFCDoc* g_doc;                   // 0x0043a13c
MyToolBar* g_toolBar;            // 0x0043a144
SFCView* g_view;                 // 0x0043a148
CreatureDialog* g_creatureDialog;  // 0x0043a14c
SoundManager* g_soundManager;    // 0x0043a150
CEventBar* g_eventBar;           // 0x0043a154
int g_0043a15c;                  // 0x0043a15c
int g_0043b064;                  // 0x0043b064
Object* g_pointer;               // 0x0043b080
MapData* g_mapData;              // 0x0043b09c
PointerTool* g_pointerTool;      // 0x0043bf04
#endif

// RE_CLASS(SFCDoc)
// RE_HOOK(CreateObject, 0x00401790)
// RE_HOOK(GetRuntimeClass, 0x00401840)
// RE_HOOK(GetMessageMap, 0x00401860)
// RE_HOOK(GetDispatchMap, 0x00401880)
// RE_HOOK(GetInterfaceMap, 0x004018a0)
// RE_HOOK(SFCDoc, 0x004018b0)
// RE_HOOK(~SFCDoc, 0x00401ab0)
// RE_HOOK(SelectPopulation, 0x004037b0)
// RE_HOOK(UpdatePopulation, 0x004037e0)
// RE_HOOK(OnCreature0, 0x00403840)
// RE_HOOK(OnCreature1, 0x00403850)
// RE_HOOK(OnCreature2, 0x00403860)
// RE_HOOK(OnCreature3, 0x00403870)
// RE_HOOK(OnCreature4, 0x00403880)
// RE_HOOK(OnCreature5, 0x00403890)
// RE_HOOK(OnCreature6, 0x004038a0)
// RE_HOOK(OnCreature7, 0x004038b0)
// RE_HOOK(OnCreature8, 0x004038c0)
// RE_HOOK(OnCreature9, 0x004038d0)
// RE_HOOK(OnCreature10, 0x004038e0)
// RE_HOOK(OnCreature11, 0x004038f0)
// RE_HOOK(OnCreature12, 0x00403900)
// RE_HOOK(OnUpdateCreature0, 0x00403910)
// RE_HOOK(OnUpdateCreature1, 0x00403920)
// RE_HOOK(OnUpdateCreature2, 0x00403930)
// RE_HOOK(OnUpdateCreature3, 0x00403940)
// RE_HOOK(OnUpdateCreature4, 0x00403950)
// RE_HOOK(OnUpdateCreature5, 0x00403960)
// RE_HOOK(OnUpdateCreature6, 0x00403970)
// RE_HOOK(OnUpdateCreature7, 0x00403980)
// RE_HOOK(OnUpdateCreature8, 0x00403990)
// RE_HOOK(OnUpdateCreature9, 0x004039a0)
// RE_HOOK(OnUpdateCreature10, 0x004039b0)
// RE_HOOK(OnUpdateCreature11, 0x004039c0)
// RE_HOOK(OnUpdateCreature12, 0x004039d0)
// RE_HOOK(GoToFavourite, 0x004042e0)
// RE_HOOK(OnFavourite0, 0x00404330)
// RE_HOOK(OnFavourite1, 0x00404340)
// RE_HOOK(OnFavourite2, 0x00404350)
// RE_HOOK(OnFavourite3, 0x00404360)
// RE_HOOK(OnFavourite4, 0x00404370)
// RE_HOOK(OnFavourite5, 0x00404380)
// RE_HOOK(OnUpdateAddFavourite, 0x00404390)
// RE_HOOK(OnUpdateFavourite0, 0x004043c0)
// RE_HOOK(OnUpdateFavourite1, 0x004043e0)
// RE_HOOK(OnUpdateFavourite2, 0x00404400)
// RE_HOOK(OnUpdateFavourite3, 0x00404420)
// RE_HOOK(OnUpdateFavourite4, 0x00404440)
// RE_HOOK(OnUpdateFavourite5, 0x00404460)
// RE_HOOK(OnUpdate32838, 0x00403be0)
// RE_HOOK(OnUpdate32837, 0x00403c00)
// RE_HOOK(OnUpdateWeb, 0x00403c20)
// RE_HOOK(OnUpdateWhichNorn, 0x00403c40)
// RE_HOOK(OnUpdate32780, 0x00403c60)
// RE_HOOK(OnUpdateNewMale, 0x00403c80)
// RE_HOOK(OnUpdateNewFemale, 0x00403ca0)
// RE_HOOK(OnUpdateVerbs, 0x00403cc0)
// RE_HOOK(OnUpdateInfect, 0x00403ce0)
// RE_HOOK(OnUpdateEuthanasia, 0x00403d00)
// RE_HOOK(OnUpdate57669, 0x00403d20)
// RE_HOOK(OnUpdate59394, 0x00403d40)
// RE_HOOK(OnUpdate59395, 0x00403d60)
// RE_HOOK(OnUpdateImport, 0x00404520)
// RE_HOOK(On32772, 0x00402e10)
// RE_HOOK(OnUpdate32772, 0x00402e20)
// RE_HOOK(On32782, 0x00403540)
// RE_HOOK(On32784, 0x00403550)
// RE_HOOK(SelectCreature, 0x004036d0)
// RE_HOOK(OnUpdateCreatureView, 0x00402dc0)
// RE_HOOK(OnUpdateExport, 0x00402bb0)
// RE_HOOK(OnUpdateRemoveFavourite, 0x00404d90)
// RE_HOOK(OnWhichNorn, 0x00402ef0)
// RE_HOOK(SetPaused, 0x00404e80)
// RE_HOOK(On32837, 0x00403500)
// RE_HOOK(OnEuthanasia, 0x00403b70)
// RE_HOOK(OnInfect, 0x00403b40)
// RE_HOOK(UpdatePopulationScore, 0x00404500)
// RE_HOOK(OnAccelerateAging, 0x00404550)
// RE_HOOK(AddToList54, 0x00404dc0)
// RE_HOOK(GetFavouriteMenu, 0x00403e80)
// RE_HOOK(AddFavourite, 0x00403fb0)
// RE_HOOK(RemoveFavourite, 0x004040d0)
// RE_HOOK(BuildFavouriteMenu, 0x00404200)
// RE_HOOK(NotifyList54, 0x00404df0)
// RE_HOOK(Tick, 0x00402f10)
// RE_HOOK(IdlePhase, 0x00403010)
// RE_HOOK(UpdateObjectSounds, 0x00403020)
// RE_HOOK(UpdateObjects, 0x00403060)
// RE_HOOK(ProcessQueues, 0x004030a0)
// RE_HOOK(UpdateCreatureSenses, 0x00403100)
// RE_HOOK(UpdateCreatureAttention, 0x00403140)
// RE_HOOK(RunBrains, 0x00403190)
// RE_HOOK(RunInstincts, 0x004031f0)
// RE_HOOK(SlowTick, 0x00403290)
// RE_HOOK(MoveFreeObject, 0x004032b0)
// RE_HOOK(On32838, 0x00403470)
// RE_HOOK(PlayRandomMusic, 0x00404480)
// RE_HOOK(ExportCreature, 0x004028a0)
// RE_HOOK(ImportCreature, 0x004029a0)
// RE_HOOK(OnExport, 0x00402a80)
// RE_HOOK(OnImport, 0x00402be0)
// RE_HOOK(OnCreatureView, 0x00402cd0)
// RE_HOOK(OnNewMale, 0x004039e0)
// RE_HOOK(OnNewFemale, 0x00403a90)
// RE_HOOK(OnAddFavourite, 0x00403d80)
// RE_HOOK(OnRemoveFavourite, 0x00404cb0)
// RE_HOOK(On59394, 0x00402e30)
// RE_HOOK(DeleteFiles, 0x00404570)
// RE_HOOK(CopyFiles, 0x004046c0)
// RE_HOOK(SaveTempBackup, 0x00404870)
// RE_HOOK(RotateBackup, 0x00404a20)
// RE_HOOK(AutoSave, 0x00404b80)
// RE_HOOK(OnWeb, 0x00403310)
// RE_HOOK(DeleteContents, 0x00401f60)
// RE_HOOK(OnCloseDocument, 0x00402060)
// RE_HOOK(OnFileSave, 0x00403ba0)
// RE_HOOK(OnFileSaveAs, 0x00403bc0)
// RE_HOOK(OnOpenDocument, 0x00401e60)
// RE_HOOK(LoadPalettes, 0x00401ef0)
// RE_HOOK(OnSaveDocument, 0x004020d0)
// RE_HOOK(SaveObjectPicture, 0x00403560)

// MFC run-time class plumbing (what IMPLEMENT_DYNCREATE would generate): lets MFC create an SFCDoc
// by class name and know that its base class is CDocument.
static CRuntimeClass* __stdcall SFCDoc_GetBaseClass()  // 0x00401810
{
    return RUNTIME_CLASS(CDocument);
}

const CRuntimeClass SFCDoc::classSFCDoc = {"SFCDoc", sizeof(SFCDoc), 0xFFFF, &SFCDoc::CreateObject, &SFCDoc_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_SFCDoc(RUNTIME_CLASS(SFCDoc));

// MFC message-map plumbing: the table below maps menu / toolbar command ids to the SFCDoc handlers.
// Each command id usually has two rows: CN_COMMAND (the item was clicked) and CN_UPDATE_COMMAND_UI
// (MFC asks whether to grey out / tick the item, which is how pausing greys out most of the menu).
static const AFX_MSGMAP* __stdcall SFCDoc_GetBaseMessageMap()  // 0x00401850
{
    return &CDocument::messageMap;
}

// 0x00432008
static const AFX_MSGMAP_ENTRY SFCDoc_messageEntries[] = {
    {WM_COMMAND, CN_COMMAND, 32771, 32771, AfxSig_vv, (AFX_PMSG)&SFCDoc::OnCreatureView},
    {WM_COMMAND, CN_COMMAND, 32832, 32832, AfxSig_vv, (AFX_PMSG)&SFCDoc::OnWeb},
    {WM_COMMAND, CN_COMMAND, 32838, 32838, AfxSig_vv, (AFX_PMSG)&SFCDoc::On32838},
    {WM_COMMAND, CN_COMMAND, 32837, 32837, AfxSig_vv, (AFX_PMSG)&SFCDoc::On32837},
    {WM_COMMAND, (UINT)CN_UPDATE_COMMAND_UI, 32771, 32771, AfxSig_cmdui, (AFX_PMSG)(void (CCmdTarget::*)(CCmdUI*))&SFCDoc::OnUpdateCreatureView},
    {WM_COMMAND, CN_COMMAND, 32772, 32772, AfxSig_vv, (AFX_PMSG)&SFCDoc::On32772},
    {WM_COMMAND, (UINT)CN_UPDATE_COMMAND_UI, 32772, 32772, AfxSig_cmdui, (AFX_PMSG)(void (CCmdTarget::*)(CCmdUI*))&SFCDoc::OnUpdate32772},
    {WM_COMMAND, CN_COMMAND, 32782, 32782, AfxSig_vv, (AFX_PMSG)&SFCDoc::On32782},
    {WM_COMMAND, CN_COMMAND, 59394, 59394, AfxSig_vv, (AFX_PMSG)&SFCDoc::On59394},
    {WM_COMMAND, CN_COMMAND, 32784, 32784, AfxSig_vv, (AFX_PMSG)&SFCDoc::On32784},
    {WM_COMMAND, CN_COMMAND, 32788, 32788, AfxSig_vv, (AFX_PMSG)&SFCDoc::OnCreature0},
    {WM_COMMAND, (UINT)CN_UPDATE_COMMAND_UI, 32788, 32788, AfxSig_cmdui, (AFX_PMSG)(void (CCmdTarget::*)(CCmdUI*))&SFCDoc::OnUpdateCreature0},
    {WM_COMMAND, CN_COMMAND, 32789, 32789, AfxSig_vv, (AFX_PMSG)&SFCDoc::OnCreature1},
    {WM_COMMAND, (UINT)CN_UPDATE_COMMAND_UI, 32789, 32789, AfxSig_cmdui, (AFX_PMSG)(void (CCmdTarget::*)(CCmdUI*))&SFCDoc::OnUpdateCreature1},
    {WM_COMMAND, CN_COMMAND, 32790, 32790, AfxSig_vv, (AFX_PMSG)&SFCDoc::OnCreature2},
    {WM_COMMAND, (UINT)CN_UPDATE_COMMAND_UI, 32790, 32790, AfxSig_cmdui, (AFX_PMSG)(void (CCmdTarget::*)(CCmdUI*))&SFCDoc::OnUpdateCreature2},
    {WM_COMMAND, CN_COMMAND, 32791, 32791, AfxSig_vv, (AFX_PMSG)&SFCDoc::OnCreature3},
    {WM_COMMAND, (UINT)CN_UPDATE_COMMAND_UI, 32791, 32791, AfxSig_cmdui, (AFX_PMSG)(void (CCmdTarget::*)(CCmdUI*))&SFCDoc::OnUpdateCreature3},
    {WM_COMMAND, CN_COMMAND, 32792, 32792, AfxSig_vv, (AFX_PMSG)&SFCDoc::OnCreature4},
    {WM_COMMAND, (UINT)CN_UPDATE_COMMAND_UI, 32792, 32792, AfxSig_cmdui, (AFX_PMSG)(void (CCmdTarget::*)(CCmdUI*))&SFCDoc::OnUpdateCreature4},
    {WM_COMMAND, CN_COMMAND, 32793, 32793, AfxSig_vv, (AFX_PMSG)&SFCDoc::OnCreature5},
    {WM_COMMAND, (UINT)CN_UPDATE_COMMAND_UI, 32793, 32793, AfxSig_cmdui, (AFX_PMSG)(void (CCmdTarget::*)(CCmdUI*))&SFCDoc::OnUpdateCreature5},
    {WM_COMMAND, CN_COMMAND, 32794, 32794, AfxSig_vv, (AFX_PMSG)&SFCDoc::OnCreature6},
    {WM_COMMAND, (UINT)CN_UPDATE_COMMAND_UI, 32794, 32794, AfxSig_cmdui, (AFX_PMSG)(void (CCmdTarget::*)(CCmdUI*))&SFCDoc::OnUpdateCreature6},
    {WM_COMMAND, CN_COMMAND, 32795, 32795, AfxSig_vv, (AFX_PMSG)&SFCDoc::OnCreature7},
    {WM_COMMAND, (UINT)CN_UPDATE_COMMAND_UI, 32795, 32795, AfxSig_cmdui, (AFX_PMSG)(void (CCmdTarget::*)(CCmdUI*))&SFCDoc::OnUpdateCreature7},
    {WM_COMMAND, CN_COMMAND, 32796, 32796, AfxSig_vv, (AFX_PMSG)&SFCDoc::OnCreature8},
    {WM_COMMAND, (UINT)CN_UPDATE_COMMAND_UI, 32796, 32796, AfxSig_cmdui, (AFX_PMSG)(void (CCmdTarget::*)(CCmdUI*))&SFCDoc::OnUpdateCreature8},
    {WM_COMMAND, CN_COMMAND, 32797, 32797, AfxSig_vv, (AFX_PMSG)&SFCDoc::OnCreature9},
    {WM_COMMAND, (UINT)CN_UPDATE_COMMAND_UI, 32797, 32797, AfxSig_cmdui, (AFX_PMSG)(void (CCmdTarget::*)(CCmdUI*))&SFCDoc::OnUpdateCreature9},
    {WM_COMMAND, CN_COMMAND, 32798, 32798, AfxSig_vv, (AFX_PMSG)&SFCDoc::OnCreature10},
    {WM_COMMAND, (UINT)CN_UPDATE_COMMAND_UI, 32798, 32798, AfxSig_cmdui, (AFX_PMSG)(void (CCmdTarget::*)(CCmdUI*))&SFCDoc::OnUpdateCreature10},
    {WM_COMMAND, CN_COMMAND, 32799, 32799, AfxSig_vv, (AFX_PMSG)&SFCDoc::OnCreature11},
    {WM_COMMAND, (UINT)CN_UPDATE_COMMAND_UI, 32799, 32799, AfxSig_cmdui, (AFX_PMSG)(void (CCmdTarget::*)(CCmdUI*))&SFCDoc::OnUpdateCreature11},
    {WM_COMMAND, CN_COMMAND, 32800, 32800, AfxSig_vv, (AFX_PMSG)&SFCDoc::OnCreature12},
    {WM_COMMAND, (UINT)CN_UPDATE_COMMAND_UI, 32800, 32800, AfxSig_cmdui, (AFX_PMSG)(void (CCmdTarget::*)(CCmdUI*))&SFCDoc::OnUpdateCreature12},
    {WM_COMMAND, CN_COMMAND, 32804, 32804, AfxSig_vv, (AFX_PMSG)&SFCDoc::OnNewMale},
    {WM_COMMAND, CN_COMMAND, 32805, 32805, AfxSig_vv, (AFX_PMSG)&SFCDoc::OnNewFemale},
    {WM_COMMAND, CN_COMMAND, 32807, 32807, AfxSig_vv, (AFX_PMSG)&SFCDoc::OnInfect},
    {WM_COMMAND, CN_COMMAND, 32840, 32840, AfxSig_vv, (AFX_PMSG)&SFCDoc::OnEuthanasia},
    {WM_COMMAND, CN_COMMAND, 32839, 32839, AfxSig_vv, (AFX_PMSG)&SFCDoc::OnAddFavourite},
    {WM_COMMAND, CN_COMMAND, 32851, 32851, AfxSig_vv, (AFX_PMSG)&SFCDoc::OnFavourite0},
    {WM_COMMAND, CN_COMMAND, 32852, 32852, AfxSig_vv, (AFX_PMSG)&SFCDoc::OnFavourite1},
    {WM_COMMAND, CN_COMMAND, 32853, 32853, AfxSig_vv, (AFX_PMSG)&SFCDoc::OnFavourite2},
    {WM_COMMAND, CN_COMMAND, 32854, 32854, AfxSig_vv, (AFX_PMSG)&SFCDoc::OnFavourite3},
    {WM_COMMAND, CN_COMMAND, 32855, 32855, AfxSig_vv, (AFX_PMSG)&SFCDoc::OnFavourite4},
    {WM_COMMAND, CN_COMMAND, 32856, 32856, AfxSig_vv, (AFX_PMSG)&SFCDoc::OnFavourite5},
    {WM_COMMAND, (UINT)CN_UPDATE_COMMAND_UI, 32838, 32838, AfxSig_cmdui, (AFX_PMSG)(void (CCmdTarget::*)(CCmdUI*))&SFCDoc::OnUpdate32838},
    {WM_COMMAND, (UINT)CN_UPDATE_COMMAND_UI, 32837, 32837, AfxSig_cmdui, (AFX_PMSG)(void (CCmdTarget::*)(CCmdUI*))&SFCDoc::OnUpdate32837},
    {WM_COMMAND, (UINT)CN_UPDATE_COMMAND_UI, 32832, 32832, AfxSig_cmdui, (AFX_PMSG)(void (CCmdTarget::*)(CCmdUI*))&SFCDoc::OnUpdateWeb},
    {WM_COMMAND, (UINT)CN_UPDATE_COMMAND_UI, 113, 113, AfxSig_cmdui, (AFX_PMSG)(void (CCmdTarget::*)(CCmdUI*))&SFCDoc::OnUpdateWhichNorn},
    {WM_COMMAND, (UINT)CN_UPDATE_COMMAND_UI, 32780, 32780, AfxSig_cmdui, (AFX_PMSG)(void (CCmdTarget::*)(CCmdUI*))&SFCDoc::OnUpdate32780},
    {WM_COMMAND, (UINT)CN_UPDATE_COMMAND_UI, 32804, 32804, AfxSig_cmdui, (AFX_PMSG)(void (CCmdTarget::*)(CCmdUI*))&SFCDoc::OnUpdateNewMale},
    {WM_COMMAND, (UINT)CN_UPDATE_COMMAND_UI, 32805, 32805, AfxSig_cmdui, (AFX_PMSG)(void (CCmdTarget::*)(CCmdUI*))&SFCDoc::OnUpdateNewFemale},
    {WM_COMMAND, (UINT)CN_UPDATE_COMMAND_UI, 32777, 32777, AfxSig_cmdui, (AFX_PMSG)(void (CCmdTarget::*)(CCmdUI*))&SFCDoc::OnUpdateVerbs},
    {WM_COMMAND, (UINT)CN_UPDATE_COMMAND_UI, 32807, 32807, AfxSig_cmdui, (AFX_PMSG)(void (CCmdTarget::*)(CCmdUI*))&SFCDoc::OnUpdateInfect},
    {WM_COMMAND, (UINT)CN_UPDATE_COMMAND_UI, 32840, 32840, AfxSig_cmdui, (AFX_PMSG)(void (CCmdTarget::*)(CCmdUI*))&SFCDoc::OnUpdateEuthanasia},
    {WM_COMMAND, (UINT)CN_UPDATE_COMMAND_UI, 57669, 57669, AfxSig_cmdui, (AFX_PMSG)(void (CCmdTarget::*)(CCmdUI*))&SFCDoc::OnUpdate57669},
    {WM_COMMAND, (UINT)CN_UPDATE_COMMAND_UI, 59394, 59394, AfxSig_cmdui, (AFX_PMSG)(void (CCmdTarget::*)(CCmdUI*))&SFCDoc::OnUpdate59394},
    {WM_COMMAND, (UINT)CN_UPDATE_COMMAND_UI, 59395, 59395, AfxSig_cmdui, (AFX_PMSG)(void (CCmdTarget::*)(CCmdUI*))&SFCDoc::OnUpdate59395},
    {WM_COMMAND, (UINT)CN_UPDATE_COMMAND_UI, 32839, 32839, AfxSig_cmdui, (AFX_PMSG)(void (CCmdTarget::*)(CCmdUI*))&SFCDoc::OnUpdateAddFavourite},
    {WM_COMMAND, (UINT)CN_UPDATE_COMMAND_UI, 32851, 32851, AfxSig_cmdui, (AFX_PMSG)(void (CCmdTarget::*)(CCmdUI*))&SFCDoc::OnUpdateFavourite0},
    {WM_COMMAND, (UINT)CN_UPDATE_COMMAND_UI, 32852, 32852, AfxSig_cmdui, (AFX_PMSG)(void (CCmdTarget::*)(CCmdUI*))&SFCDoc::OnUpdateFavourite1},
    {WM_COMMAND, (UINT)CN_UPDATE_COMMAND_UI, 32853, 32853, AfxSig_cmdui, (AFX_PMSG)(void (CCmdTarget::*)(CCmdUI*))&SFCDoc::OnUpdateFavourite2},
    {WM_COMMAND, (UINT)CN_UPDATE_COMMAND_UI, 32854, 32854, AfxSig_cmdui, (AFX_PMSG)(void (CCmdTarget::*)(CCmdUI*))&SFCDoc::OnUpdateFavourite3},
    {WM_COMMAND, (UINT)CN_UPDATE_COMMAND_UI, 32855, 32855, AfxSig_cmdui, (AFX_PMSG)(void (CCmdTarget::*)(CCmdUI*))&SFCDoc::OnUpdateFavourite4},
    {WM_COMMAND, (UINT)CN_UPDATE_COMMAND_UI, 32856, 32856, AfxSig_cmdui, (AFX_PMSG)(void (CCmdTarget::*)(CCmdUI*))&SFCDoc::OnUpdateFavourite5},
    {WM_COMMAND, CN_COMMAND, 32863, 32863, AfxSig_vv, (AFX_PMSG)&SFCDoc::OnExport},
    {WM_COMMAND, CN_COMMAND, 32864, 32864, AfxSig_vv, (AFX_PMSG)&SFCDoc::OnImport},
    {WM_COMMAND, (UINT)CN_UPDATE_COMMAND_UI, 32863, 32863, AfxSig_cmdui, (AFX_PMSG)(void (CCmdTarget::*)(CCmdUI*))&SFCDoc::OnUpdateExport},
    {WM_COMMAND, (UINT)CN_UPDATE_COMMAND_UI, 32864, 32864, AfxSig_cmdui, (AFX_PMSG)(void (CCmdTarget::*)(CCmdUI*))&SFCDoc::OnUpdateImport},
    {WM_COMMAND, CN_COMMAND, 32865, 32865, AfxSig_vv, (AFX_PMSG)&SFCDoc::OnAccelerateAging},
    {WM_COMMAND, CN_COMMAND, 32867, 32867, AfxSig_vv, (AFX_PMSG)&SFCDoc::OnRemoveFavourite},
    {WM_COMMAND, (UINT)CN_UPDATE_COMMAND_UI, 32867, 32867, AfxSig_cmdui, (AFX_PMSG)(void (CCmdTarget::*)(CCmdUI*))&SFCDoc::OnUpdateRemoveFavourite},
    {WM_COMMAND, CN_COMMAND, 113, 116, AfxSig_vw, (AFX_PMSG)(void (CCmdTarget::*)(UINT))&SFCDoc::OnWhichNorn},
    {WM_COMMAND, CN_COMMAND, 57612, 57612, AfxSig_vv, (AFX_PMSG)&CDocument::OnFileSendMail},
    {WM_COMMAND, (UINT)CN_UPDATE_COMMAND_UI, 57612, 57612, AfxSig_cmdui, (AFX_PMSG)(void (CCmdTarget::*)(CCmdUI*))&CDocument::OnUpdateFileSendMail},
    {0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0}};
const AFX_MSGMAP SFCDoc::messageMap = {&SFCDoc_GetBaseMessageMap, SFCDoc_messageEntries};

// The dispatch (OLE automation) map is empty: the document exposes no automation methods itself;
// the applet kits talk to SFCOle instead (see sfcole.cpp).
static const AFX_DISPMAP* __stdcall SFCDoc_GetBaseDispatchMap()  // 0x00401870
{
    return &CCmdTarget::dispatchMap;
}

// 0x00432768 (no entries)
static const AFX_DISPMAP_ENTRY SFCDoc_dispatchEntries[] = {
    {NULL, -1, NULL, 24 /* VT_VOID */, (AFX_PMSG)0, (AFX_PMSG)0, (size_t)-1, afxDispCustom}};
static UINT SFCDoc_dispatchEntryCount = (UINT)-1;  // 0x004381d0
const AFX_DISPMAP SFCDoc::dispatchMap = {&SFCDoc_GetBaseDispatchMap, SFCDoc_dispatchEntries, &SFCDoc_dispatchEntryCount, NULL};

// {380459A2-3587-11CF-94B8-444553540000} the document's dispatch interface (0x00432788)
static const GUID IID_ISFCDoc = {0x380459a2, 0x3587, 0x11cf, {0x94, 0xb8, 0x44, 0x45, 0x53, 0x54, 0x00, 0x00}};

static const AFX_INTERFACEMAP* __stdcall SFCDoc_GetBaseInterfaceMap()  // 0x00401890
{
    return &CCmdTarget::interfaceMap;
}

// 0x004327a0: INTERFACE_PART(SFCDoc, IID_ISFCDoc, Dispatch)
static const AFX_INTERFACEMAP_ENTRY SFCDoc_interfaceEntries[] = {
    {&IID_ISFCDoc, offsetof(SFCDoc, m_xDispatch)},
    {NULL, (size_t)-1}};
const AFX_INTERFACEMAP SFCDoc::interfaceMap = {&SFCDoc_GetBaseInterfaceMap, SFCDoc_interfaceEntries};

// Factory used by MFC's document template to create the world document.
// 0x00401790
CObject* __stdcall SFCDoc::CreateObject()
{
    return new SFCDoc;
}

// Returns the run-time class description (name, size, base class) of SFCDoc.
// 0x00401840
CRuntimeClass* SFCDoc::GetRuntimeClass() const
{
    return (CRuntimeClass*)&SFCDoc::classSFCDoc;
}

// Returns this class's command table, so MFC can route menu commands here.
// 0x00401860
const AFX_MSGMAP* SFCDoc::GetMessageMap() const
{
    return &SFCDoc::messageMap;
}

// Returns this class's (empty) automation table.
// 0x00401880
const AFX_DISPMAP* SFCDoc::GetDispatchMap() const
{
    return &SFCDoc::dispatchMap;
}

// Returns this class's COM interface table (only the plain IDispatch).
// 0x004018a0
const AFX_INTERFACEMAP* SFCDoc::GetInterfaceMap() const
{
    return &SFCDoc::interfaceMap;
}

// Constructor: turns on OLE automation, keeps the application alive while the document exists,
// starts with no favourite places, and publishes itself as the global g_doc.
// 0x004018b0
SFCDoc::SFCDoc()
{
    EnableAutomation();
    AfxOleLockApp();
    m_favouriteCount = 0;
    m_count94 = 0;
    g_doc = this;
    // Always 4 (atoi of a constant string). Its use is not identified; it may be the same "4" as the
    // minor version string g_versionMinor further down.
    g_0043b064 = atoi("4");
}

// Destructor: releases the OLE lock taken in the constructor so the application may close.
// 0x00401ab0
SFCDoc::~SFCDoc()
{
    AfxOleUnlockApp();
}

// Saves a width x height picture of the screen centred on an object (the selected creature if
// object is NULL) as a .bmp file. Used by the DDE "PICT" request from the applet kits. Only works
// when the whole rectangle is currently visible in the world window; otherwise returns FALSE.
// 0x00403560
BOOL SFCDoc::SaveObjectPicture(BYTE width, BYTE height, Object* object, LPCSTR path)
{
    CWinBMP bitmap;
    // REVIEW-BUG R-GD-01: if object is NULL and no creature is selected (g_pointer NULL), the next
    // line calls GetRect through a NULL pointer and the game crashes.
    if (object == NULL) {
        object = g_pointer;
    }
    RECT rect;
    object->GetRect(&rect);
    // Centre a width-wide box on the object: move left by half of (box width - object width),
    // rounding up. The same is done vertically on the next lines.
    rect.left -= (rect.left - rect.right + width + 1) >> 1;
    rect.right = rect.left + width;
    rect.top -= (rect.top - rect.bottom + height + 1) >> 1;
    rect.bottom = rect.top + height;
    RECT view;
    CopyRect(&view, &g_view->m_worldWnd->m_viewRect);
    RECT clipped;
    // Only save if the box lies entirely inside the visible part of the world (the intersection
    // equals the box). The pixels come straight from the world window's off-screen bitmap.
    if (IntersectRect(&clipped, &rect, &view) && EqualRect(&clipped, &rect)) {
        RECT out;
        rect = *g_view->m_worldWnd->WorldToView(&out, &rect);
        return bitmap.SaveBitmap(&g_view->m_worldWnd->m_bmiHeader, g_view->m_worldWnd->m_bits, &rect, path);
    }
    return FALSE;
}

// Selects the creature in slot "index" of the Creatures menu and scrolls the view to follow it.
// 0x004037b0
void SFCDoc::SelectPopulation(int index)
{
    // REVIEW-BUG R-GD-02: no check that index < g_population.GetSize(). UpdatePopulation (below)
    // returns early for such an index without disabling the menu item, so a menu slot that is still
    // shown after the population shrank could read past the end of the array.
    SelectCreature((Object*)g_population.m_pData[index], TRUE);
    g_view->FollowSelection();
}

// Greys out / ticks a Creatures-menu entry: enabled only when the world is running and the creature
// is not "below the world" (in transit / hidden); ticked if it is the selected creature.
// 0x004037e0
void SFCDoc::UpdatePopulation(CCmdUI* pCmdUI, int index)
{
    if (index >= g_population.GetSize()) {
        return;
    }
    Object* creature = (Object*)g_population[index];
    BOOL enable = FALSE;
    if (creature != NULL) {
        if (g_0043a15c == 0) {
            // vtable +0x64 (slot 25) is Object::IsBelowWorld per the Object virtual layout in the project notes
            if (creature->IsBelowWorld() == 0) {
                enable = TRUE;
            }
        }
    }
    pCmdUI->Enable(enable);
    pCmdUI->SetCheck(g_pointer == creature);
}

// The thirteen Creatures-menu commands: each selects the creature in its slot.
// 0x00403840
void SFCDoc::OnCreature0()
{
    SelectPopulation(0);
}

// 0x00403850
void SFCDoc::OnCreature1()
{
    SelectPopulation(1);
}

// 0x00403860
void SFCDoc::OnCreature2()
{
    SelectPopulation(2);
}

// 0x00403870
void SFCDoc::OnCreature3()
{
    SelectPopulation(3);
}

// 0x00403880
void SFCDoc::OnCreature4()
{
    SelectPopulation(4);
}

// 0x00403890
void SFCDoc::OnCreature5()
{
    SelectPopulation(5);
}

// 0x004038a0
void SFCDoc::OnCreature6()
{
    SelectPopulation(6);
}

// 0x004038b0
void SFCDoc::OnCreature7()
{
    SelectPopulation(7);
}

// 0x004038c0
void SFCDoc::OnCreature8()
{
    SelectPopulation(8);
}

// 0x004038d0
void SFCDoc::OnCreature9()
{
    SelectPopulation(9);
}

// 0x004038e0
void SFCDoc::OnCreature10()
{
    SelectPopulation(10);
}

// 0x004038f0
void SFCDoc::OnCreature11()
{
    SelectPopulation(11);
}

// 0x00403900
void SFCDoc::OnCreature12()
{
    SelectPopulation(12);
}

// The thirteen matching "update UI" handlers: enable / tick each Creatures-menu entry.
// 0x00403910
void SFCDoc::OnUpdateCreature0(CCmdUI* pCmdUI)
{
    UpdatePopulation(pCmdUI, 0);
}

// 0x00403920
void SFCDoc::OnUpdateCreature1(CCmdUI* pCmdUI)
{
    UpdatePopulation(pCmdUI, 1);
}

// 0x00403930
void SFCDoc::OnUpdateCreature2(CCmdUI* pCmdUI)
{
    UpdatePopulation(pCmdUI, 2);
}

// 0x00403940
void SFCDoc::OnUpdateCreature3(CCmdUI* pCmdUI)
{
    UpdatePopulation(pCmdUI, 3);
}

// 0x00403950
void SFCDoc::OnUpdateCreature4(CCmdUI* pCmdUI)
{
    UpdatePopulation(pCmdUI, 4);
}

// 0x00403960
void SFCDoc::OnUpdateCreature5(CCmdUI* pCmdUI)
{
    UpdatePopulation(pCmdUI, 5);
}

// 0x00403970
void SFCDoc::OnUpdateCreature6(CCmdUI* pCmdUI)
{
    UpdatePopulation(pCmdUI, 6);
}

// 0x00403980
void SFCDoc::OnUpdateCreature7(CCmdUI* pCmdUI)
{
    UpdatePopulation(pCmdUI, 7);
}

// 0x00403990
void SFCDoc::OnUpdateCreature8(CCmdUI* pCmdUI)
{
    UpdatePopulation(pCmdUI, 8);
}

// 0x004039a0
void SFCDoc::OnUpdateCreature9(CCmdUI* pCmdUI)
{
    UpdatePopulation(pCmdUI, 9);
}

// 0x004039b0
void SFCDoc::OnUpdateCreature10(CCmdUI* pCmdUI)
{
    UpdatePopulation(pCmdUI, 10);
}

// 0x004039c0
void SFCDoc::OnUpdateCreature11(CCmdUI* pCmdUI)
{
    UpdatePopulation(pCmdUI, 11);
}

// 0x004039d0
void SFCDoc::OnUpdateCreature12(CCmdUI* pCmdUI)
{
    UpdatePopulation(pCmdUI, 12);
}

// Jumps the view to a favourite place, and stops the view from following the selected creature
// (otherwise it would scroll straight back).
// 0x004042e0
void SFCDoc::GoToFavourite(int index)
{
    g_view->SuspendFollowing(TRUE);
    g_view->m_worldWnd->ScrollTo(m_favourites[index].m_x, m_favourites[index].m_y);
}

// Favourite Places menu items 0..5: each jumps to its stored place.
// 0x00404330
void SFCDoc::OnFavourite0()
{
    GoToFavourite(0);
}

// 0x00404340
void SFCDoc::OnFavourite1()
{
    GoToFavourite(1);
}

// 0x00404350
void SFCDoc::OnFavourite2()
{
    GoToFavourite(2);
}

// 0x00404360
void SFCDoc::OnFavourite3()
{
    GoToFavourite(3);
}

// 0x00404370
void SFCDoc::OnFavourite4()
{
    GoToFavourite(4);
}

// 0x00404380
void SFCDoc::OnFavourite5()
{
    GoToFavourite(5);
}

// "Add favourite place" is allowed while there is room (fewer than 6) and the world is not paused.
// 0x00404390
void SFCDoc::OnUpdateAddFavourite(CCmdUI* pCmdUI)
{
    pCmdUI->Enable(m_favouriteCount <= 5 && !g_0043a15c);
}

// Favourite places can be visited only while the world is running.
// 0x004043c0
void SFCDoc::OnUpdateFavourite0(CCmdUI* pCmdUI)
{
    pCmdUI->Enable(!g_0043a15c);
}

// 0x004043e0
void SFCDoc::OnUpdateFavourite1(CCmdUI* pCmdUI)
{
    pCmdUI->Enable(!g_0043a15c);
}

// 0x00404400
void SFCDoc::OnUpdateFavourite2(CCmdUI* pCmdUI)
{
    pCmdUI->Enable(!g_0043a15c);
}

// 0x00404420
void SFCDoc::OnUpdateFavourite3(CCmdUI* pCmdUI)
{
    pCmdUI->Enable(!g_0043a15c);
}

// 0x00404440
void SFCDoc::OnUpdateFavourite4(CCmdUI* pCmdUI)
{
    pCmdUI->Enable(!g_0043a15c);
}

// 0x00404460
void SFCDoc::OnUpdateFavourite5(CCmdUI* pCmdUI)
{
    pCmdUI->Enable(!g_0043a15c);
}

// Pause button / menu item (32838): ticked while paused.
// 0x00403be0
void SFCDoc::OnUpdate32838(CCmdUI* pCmdUI)
{
    pCmdUI->SetCheck(g_0043a15c);
}

// Play button / menu item (32837): ticked while running.
// 0x00403c00
void SFCDoc::OnUpdate32837(CCmdUI* pCmdUI)
{
    pCmdUI->SetCheck(!g_0043a15c);
}

// The rest of these "update UI" handlers simply grey their command out while the world is paused.
// 0x00403c20
void SFCDoc::OnUpdateWeb(CCmdUI* pCmdUI)
{
    pCmdUI->Enable(!g_0043a15c);
}

// 0x00403c40
void SFCDoc::OnUpdateWhichNorn(CCmdUI* pCmdUI)
{
    pCmdUI->Enable(!g_0043a15c);
}

// 0x00403c60
void SFCDoc::OnUpdate32780(CCmdUI* pCmdUI)
{
    pCmdUI->Enable(!g_0043a15c);
}

// 0x00403c80
void SFCDoc::OnUpdateNewMale(CCmdUI* pCmdUI)
{
    pCmdUI->Enable(!g_0043a15c);
}

// 0x00403ca0
void SFCDoc::OnUpdateNewFemale(CCmdUI* pCmdUI)
{
    pCmdUI->Enable(!g_0043a15c);
}

// 0x00403cc0
void SFCDoc::OnUpdateVerbs(CCmdUI* pCmdUI)
{
    pCmdUI->Enable(!g_0043a15c);
}

// 0x00403ce0
void SFCDoc::OnUpdateInfect(CCmdUI* pCmdUI)
{
    pCmdUI->Enable(!g_0043a15c);
}

// 0x00403d00
void SFCDoc::OnUpdateEuthanasia(CCmdUI* pCmdUI)
{
    pCmdUI->Enable(!g_0043a15c);
}

// 0x00403d20
void SFCDoc::OnUpdate57669(CCmdUI* pCmdUI)
{
    pCmdUI->Enable(!g_0043a15c);
}

// 0x00403d40
void SFCDoc::OnUpdate59394(CCmdUI* pCmdUI)
{
    pCmdUI->Enable(!g_0043a15c);
}

// 0x00403d60
void SFCDoc::OnUpdate59395(CCmdUI* pCmdUI)
{
    pCmdUI->Enable(!g_0043a15c);
}

// Import is allowed when not paused and there are at most 7 creatures in the world.
// 0x00404520
void SFCDoc::OnUpdateImport(CCmdUI* pCmdUI)
{
    // REVIEW-QUIRK R-GD-03: the limit here is 8 creatures (size <= 7), but the Creatures menu has
    // 13 slots and nothing else stops the population from growing past 8 by breeding or hatching.
    // ImportCreature itself does not re-check the limit.
    pCmdUI->Enable(!g_0043a15c && g_population.m_nSize <= 7);
}

// Empty command handlers left in the original program (their menu items do nothing).
// 0x00402e10
void SFCDoc::On32772()
{
}

// 0x00402e20
void SFCDoc::OnUpdate32772(CCmdUI* pCmdUI)
{
}

// 0x00403540
void SFCDoc::On32782()
{
}

// 0x00403550
void SFCDoc::On32784()
{
}

// Makes "creature" the selected creature (g_pointer). Tells the applet kits (event 6 = a creature
// was selected, 8 = nothing / a dead creature selected), updates the title bar, refreshes or closes
// the creature-view dialog, optionally scrolls to follow the creature, and repaints the status bar
// and toolbar. Does nothing if the creature is already selected.
// 0x004036d0
void SFCDoc::SelectCreature(Object* creature, BOOL update)
{
    int notifyCode;

    if (creature != g_pointer) {
        g_pointer = creature;
        if (creature == NULL) {
            notifyCode = 8;
        } else {
            notifyCode = 6;
        }
        NotifyApplets(2, notifyCode, 0, 0);
        g_mainFrame->UpdateTitle();
        if (g_creatureDialog != NULL) {
            if (g_pointer == NULL) {
                if (g_creatureDialog != NULL) {
                    delete g_creatureDialog;
                }
                g_creatureDialog = NULL;
            } else if (((Creature*)g_pointer)->m_dead != 0) {
                if (g_creatureDialog != NULL) {
                    delete g_creatureDialog;
                }
                g_creatureDialog = NULL;
            } else {
                g_creatureDialog->Refresh();
            }
        }
        if (g_pointer != NULL) {
            if (((Creature*)g_pointer)->m_dead != 0) {
                NotifyApplets(2, 8, 0, 0);
            }
        }
        if (update != 0) {
            g_view->FollowSelection();
        }
        g_eventBar->UpdatePanes();
        InvalidateRect(g_toolBar->m_hWnd, NULL, FALSE);
    }
}

// The "creature view" command is available only for a live selected creature in a running world;
// it is ticked while the dialog is open.
// 0x00402dc0
void SFCDoc::OnUpdateCreatureView(CCmdUI* pCmdUI)
{
    pCmdUI->Enable(g_pointer != NULL && !((Creature*)g_pointer)->m_dead && !g_0043a15c);
    pCmdUI->SetCheck(g_creatureDialog != NULL);
}

// Export is available only for a live selected creature in a running world.
// 0x00402bb0
void SFCDoc::OnUpdateExport(CCmdUI* pCmdUI)
{
    pCmdUI->Enable(!g_0043a15c && g_pointer != NULL && !((Creature*)g_pointer)->m_dead);
}

// "Remove favourite" needs at least two entries: entry 0 (the home place) can never be removed.
// 0x00404d90
void SFCDoc::OnUpdateRemoveFavourite(CCmdUI* pCmdUI)
{
    pCmdUI->Enable(m_favouriteCount >= 2 && !g_0043a15c);
}

// Toolbar buttons 113..116: fire one of four global scripts on the selected creature. nID + 0xff8f
// is nID - 113 + 0x10000, i.e. classifier 0x00010000 plus a button index 0..3.
// 0x00402ef0
void SFCDoc::OnWhichNorn(UINT nID)
{
    // REVIEW-QUIRK R-GD-04: no check that a creature is selected; with none, the script is fired
    // with a NULL owner (OnUpdateWhichNorn only checks the pause flag). Macro::Fire then decides.
    Macro::Fire((Object*)g_pointer, (Object*)g_pointer, nID + 0xff8f, TRUE);
}

// Pauses (paused != 0) or resumes the world; used by the OLE / DDE interface.
// 0x00404e80
void SFCDoc::SetPaused(BOOL paused)
{
    if (paused == 0) {
        On32837();
        return;
    }
    On32838();
}

// Play: if paused, tells the applets (event 9 = world state changed), restarts the world timer and
// clears the pause flag. The toolbar is repainted either way.
// 0x00403500
void SFCDoc::On32837()
{
    if (g_0043a15c) {
        NotifyApplets(2, 9, 0, 0);
        StartWorldTimer();
        g_0043a15c = 0;
    }
    InvalidateRect(g_toolBar->m_hWnd, NULL, FALSE);
}

// Kill the selected norn, after asking.
// 0x00403b70
void SFCDoc::OnEuthanasia()
{
    // Cancel and No both do nothing; the message box simply offers three buttons.
    if (AfxMessageBox("Kill current Norn?", MB_YESNOCANCEL | MB_ICONQUESTION, 0) == IDYES && g_pointer != NULL)
        ((Creature*)g_pointer)->Die();
}

// Debug command: infects the selected creature with one of the world's 100 random bacteria.
// 0x00403b40
void SFCDoc::OnInfect()
{
    Creature* creature = (Creature*)g_pointer;
    // REVIEW-BUG R-GD-05: g_pointer is not checked; with no creature selected, Infect reads
    // creature->m_bacterium through a NULL pointer. OnUpdateInfect only checks the pause flag.
    g_mapData->m_bacteria[rand() % 100].Infect(creature);
}

// Adds the current population size to score item 4 (a running total, not a snapshot: CScore::Add
// sums) and tells the score's listeners.
// 0x00404500
void SFCDoc::UpdatePopulationScore()
{
    theScore->Add(4, g_population.m_nSize);
    theScore->Notify();
}

// Debug command: makes the selected creature grow up to its next life stage.
// 0x00404550
void SFCDoc::OnAccelerateAging()
{
    if (g_pointer != NULL)
        ((Creature*)g_pointer)->AgeUp();
}

// Queues a value for the applet that listens on applet slot 9 (at most 16 queued), then tries to
// send the queue straight away (see NotifyList54).
// 0x00404dc0
void SFCDoc::AddToList54(void* item)
{
    if (m_count94 < 16) {
        m_list54[m_count94] = item;
        m_count94++;
        NotifyList54();
    }
}

// Finds the "Favourite Places" submenu in the main window's menu bar, by comparing each top-level
// menu title with string resource 61223. Returns NULL if it is not there.
// 0x00403e80
CMenu* SFCDoc::GetFavouriteMenu()
{
    CWnd* mainWnd = AfxGetApp()->m_pMainWnd;
    if (mainWnd == NULL)
        return NULL;

    CMenu* menu = CMenu::FromHandle(::GetMenu(mainWnd->m_hWnd));
    if (menu == NULL)
        return NULL;

    BOOL found = FALSE;
    UINT i = 0;
    CString title;
    title.LoadString(61223);

    if (::GetMenuItemCount(menu->m_hMenu) != 0) {
        do {
            char text[64];
            const BYTE* a;
            const BYTE* b;
            BYTE c;
            BOOL less;
            int cmp;

            ::GetMenuStringA(menu->m_hMenu, i, text, 63, MF_BYPOSITION);

            // What follows is strcmp(text, title) expanded inline by the compiler, two bytes per pass;
            // cmp ends up -1, 0 or +1.
            a = (const BYTE*)text;
            b = (const BYTE*)(LPCSTR)title;
            do {
                c = *a;
                less = c < *b;
                if (c != *b) {
                    cmp = (1 - (UINT)less) - (UINT)(less != 0);
                    goto compared;
                }
                if (c == 0)
                    break;
                c = a[1];
                less = c < b[1];
                if (c != b[1]) {
                    cmp = (1 - (UINT)less) - (UINT)(less != 0);
                    goto compared;
                }
                a += 2;
                b += 2;
            } while (c != 0);
            cmp = 0;
        compared:
            if (cmp == 0) {
                found = TRUE;
                break;
            }
            i++;
        } while (i < (UINT)::GetMenuItemCount(menu->m_hMenu));
    }

    if (found) {
        CMenu* sub = CMenu::FromHandle(::GetSubMenu(menu->m_hMenu, i));
        return sub;
    }

    return NULL;
}

// Stores a new favourite place (name and the world coordinates of the view's top-left corner) and
// adds it to the Favourite Places menu. Fails if all 6 slots are used or the menu item can't be added.
// 0x00403fb0
BOOL SFCDoc::AddFavourite(LPCSTR name, int x, int y)
{
    // Menu command ids 32851..32862. Only the first 6 are ever used (there are only 6 favourites).
    UINT ids[12] = { 0x8053, 0x8054, 0x8055, 0x8056, 0x8057, 0x8058,
                     0x8059, 0x805a, 0x805b, 0x805c, 0x805d, 0x805e };

    if (m_favouriteCount == 6)
        return FALSE;

    m_favourites[m_favouriteCount].m_name = name;
    m_favourites[m_favouriteCount].m_x = (WORD)x;
    m_favourites[m_favouriteCount].m_y = (WORD)y;

    // REVIEW-BUG R-GD-06: GetFavouriteMenu() can return NULL (menu not found), and its m_hMenu is
    // then read through a NULL pointer. The same applies in RemoveFavourite below.
    if (!::AppendMenuA(GetFavouriteMenu()->m_hMenu, MF_STRING, ids[m_favouriteCount], name))
    {
        m_favourites[m_favouriteCount].m_name = "";
        return FALSE;
    }

    m_favouriteCount++;
    return TRUE;
}

// Removes favourite "index": shifts the later entries down one place, renames their menu items to
// match, removes the last menu item and blanks the now unused name slots.
// 0x004040d0
void SFCDoc::RemoveFavourite(int index)
{
    UINT ids[12] = { 0x8053, 0x8054, 0x8055, 0x8056, 0x8057, 0x8058,
                     0x8059, 0x805a, 0x805b, 0x805c, 0x805d, 0x805e };

    CMenu* menu = GetFavouriteMenu();
    m_favouriteCount--;

    if (index < m_favouriteCount)
    {
        do
        {
            m_favourites[index].m_name = m_favourites[index + 1].m_name;
            m_favourites[index].m_x = m_favourites[index + 1].m_x;
            m_favourites[index].m_y = m_favourites[index + 1].m_y;
            ::ModifyMenuA(menu->m_hMenu, ids[index], MF_BYCOMMAND, ids[index],
                          m_favourites[index].m_name);
            index++;
        } while (index < m_favouriteCount);
    }

    ::RemoveMenu(menu->m_hMenu, ids[m_favouriteCount], MF_BYCOMMAND);

    if (m_favouriteCount < 6)
    {
        int i = m_favouriteCount;
        int remaining = 6 - m_favouriteCount;
        do
        {
            m_favourites[i].m_name = "";
            i++;
            remaining--;
        } while (remaining != 0);
    }
}

// Adds a menu item for each stored favourite place (after a world is loaded). If the menu is
// missing the game shows an error and exits.
// 0x00404200
void SFCDoc::BuildFavouriteMenu()
{
    UINT ids[12] = { 0x8053, 0x8054, 0x8055, 0x8056, 0x8057, 0x8058,
                     0x8059, 0x805a, 0x805b, 0x805c, 0x805d, 0x805e };

    CMenu* menu = GetFavouriteMenu();
    if (menu == NULL && m_favouriteCount > 0)
    {
        AfxMessageBox("Creatures cannot locate the FavouritePlaces menu.\n", MB_ICONEXCLAMATION, 0);
        // REVIEW-QUIRK R-GD-07: in the original exit() never returned. In this reconstruction the call
        // is an empty stub, so execution carries on and the loop below uses the NULL menu pointer.
        Exit_004ead0c(1);
    }

    int i = 0;
    if (m_favouriteCount > 0)
    {
        do
        {
            ::AppendMenuA(menu->m_hMenu, MF_STRING, ids[i], m_favourites[i].m_name);
            i++;
        } while (i < m_favouriteCount);
    }
}

// Sends each queued value (see AddToList54) to the applet connected on slot 9 as event (1,4), then
// empties the queue. If no applet is connected on that slot, the queue is kept for later.
// 0x00404df0
void SFCDoc::NotifyList54()
{
    if (g_mainFrame->m_applets[9].m_dispatch.m_lpDispatch != NULL)
    {
        int i = 0;
        if (0 < m_count94)
        {
            void** item = m_list54;
            do
            {
                AppletArg event;
                AppletArg arg;

                i = i + 1;
                event.m_value = GetAppletEvent(1, 4, 0, 0);
                event.m_type = 3;
                arg.m_type = 3;
                arg.m_value = (long)(intptr_t)*item;
                g_mainFrame->m_applets[9].m_dispatch.Notify(&event, &arg);
                item = item + 1;
            } while (i < m_count94);
        }
        m_count94 = 0;
    }
}

// The game loop. The world timer (see SFCApp) calls Tick() regularly. Some work is done on every
// tick, and the rest is spread over a 16-step cycle (s_tickPhases) so that each tick costs about
// the same. With the table below, over 16 ticks: the message queues are processed 4 times, creature
// senses 4 times, hearing / attention 2 times, all objects' Update once, and SlowTick once.
// ---- stage B2: the world tick ----
int g_inTick;               // 0x00438240
int g_tickPhase;            // 0x0043823c
int g_brainSlot;            // 0x00438244
int g_slowPhase;            // 0x00438248
int g_musicDelay = 20;      // 0x0043824c data audit D06: 0x14 in Creatures.exe's .data (bytes 14 00 00 00), not 0
#ifdef _MSC_VER  // data audit D05 (see the top of the unit): .data next to this unit's tick globals
Object* g_freeObject = NULL;  // 0x00438238 (initialised data, 0)
char g_versionMinor[] = "4";  // 0x00438250 (bytes 34 00 00 00, then a string of another unit)
#endif
unsigned int g_tickCount;   // 0x004391b4

// The 16 phases of the tick cycle; Tick() moves to the next entry each time and calls it.
void (*const SFCDoc::s_tickPhases[16])() = {  // 0x004381d8
    &SFCDoc::ProcessQueues, &SFCDoc::UpdateCreatureSenses, &SFCDoc::UpdateCreatureAttention, &SFCDoc::IdlePhase,
    &SFCDoc::ProcessQueues, &SFCDoc::UpdateCreatureSenses, &SFCDoc::IdlePhase, &SFCDoc::UpdateObjects,
    &SFCDoc::ProcessQueues, &SFCDoc::UpdateCreatureSenses, &SFCDoc::UpdateCreatureAttention, &SFCDoc::IdlePhase,
    &SFCDoc::ProcessQueues, &SFCDoc::UpdateCreatureSenses, &SFCDoc::IdlePhase, &SFCDoc::SlowTick};

// One tick of the world. In order: move the object being placed with the mouse (if any), update
// object sounds, handle typing, refresh the creature-view dialog, run all running scripts, run a
// quarter-ish of the brains and every creature's instincts, update music, keep the view following
// the selected creature, then the phase of the 16-step cycle. Every 1200 ticks the population score
// is updated, every 6000 ticks the world is auto-saved, every 100 ticks the status bar figures.
// (With the 90 ms timer that is about every 1.8 minutes, 9 minutes and 9 seconds.)
// 0x00402f10
void SFCDoc::Tick()
{
    // Guard against re-entry: a modal dialog opened from inside a tick (a message box, the save
    // dialog) keeps pumping messages, so the timer could otherwise call Tick() again.
    if (g_inTick)
        return;

    g_inTick = 1;

    if (g_freeObject)
        MoveFreeObject();

    UpdateObjectSounds();
    HandleKeyboard();

    if (g_creatureDialog)
        g_creatureDialog->Update_0040a000();

    Macro::RunAll();
    RunBrains();
    RunInstincts();

    if (g_soundManager) {
        g_soundManager->Update();
        PlayRandomMusic();
    }

    g_view->TickFollowing();

    // The counter is advanced before the call, so the very first tick runs phase 1, not phase 0.
    g_tickPhase++;
    if (g_tickPhase >= 16)
        g_tickPhase = 0;

    s_tickPhases[g_tickPhase]();

    if (g_tickCount % 1200 == 1199)
        UpdatePopulationScore();

    if (g_tickCount % 6000 == 5999)
        AutoSave();

    if (g_tickCount % 100 == 99)
        g_eventBar->UpdateFigures();

    g_inTick = 0;
    g_tickCount++;
}

// A phase that does nothing (a free slot in the 16-step cycle).
// 0x00403010
void SFCDoc::IdlePhase()
{
}

// Lets every live object update its looping / controlled sound (volume and pan follow its position).
// 0x00403020
void SFCDoc::UpdateObjectSounds()
{
    int i = 0;
    if (0 < g_objects.GetSize())
    {
        do
        {
            Object* object = (Object*)g_objects[i];
            if (object->m_alive != 0)
            {
                object->UpdateSound();
            }
            i++;
        } while (i < g_objects.GetSize());
    }
}

// Lets every live object run its per-tick behaviour (physics, timers, lift movement, ...).
// 0x00403060
void SFCDoc::UpdateObjects()
{
    int i = 0;
    if (0 < g_objects.GetSize())
    {
        do
        {
            Object* object = (Object*)g_objects[i];
            if (object->m_alive != 0)
                object->Update();
            i++;
        } while (i < g_objects.GetSize());
    }
}

// Delivers everything waiting in the two queues: object messages (activate, pick up, drop, ...) and
// stimuli for creatures (things that happened to them, which feed their brain and chemistry).
// Messages to objects that died meanwhile are silently dropped.
// 0x004030a0
void SFCDoc::ProcessQueues()
{
    Message* message;
    while ((message = PopMessage()) != NULL)
    {
        if (message->m_to->m_alive)
            message->m_to->HandleMessage(message);
    }

    Stimulus* stimulus;
    while ((stimulus = PopStimulus()) != NULL)
    {
        Creature* creature = stimulus->m_to;
        if (creature->m_alive)
            creature->ApplyStimulus(*stimulus, 0);
    }
}

// Every live creature looks around: updates what it can see / is near.
// 0x00403100
void SFCDoc::UpdateCreatureSenses()
{
    int i = 0;
    if (0 < g_creatures.m_nSize) {
        do {
            Creature* creature = (Creature*)g_creatures.m_pData[i];
            if (creature->m_alive != 0) {
                creature->UpdateSenses();
            }
            i++;
        } while (i < g_creatures.m_nSize);
    }
}

// Every live creature updates what it hears, chooses what to pay attention to, and forgets objects
// it can no longer reach.
// 0x00403140
void SFCDoc::UpdateCreatureAttention()
{
    int i = 0;
    if (0 < g_creatures.GetSize()) {
        do {
            Creature* creature = (Creature*)g_creatures[i];
            if (creature->m_alive != 0) {
                creature->UpdateHearing();
                creature->ChooseAttention();
                creature->ForgetUnreachable();
            }
            i++;
        } while (i < g_creatures.GetSize());
    }
}

// Runs the brain of every 4th creature (starting at g_brainSlot), so each brain gets roughly one
// update in four ticks and the cost is spread out.
// 0x00403190
void SFCDoc::RunBrains()
{
    if (g_brainSlot < g_creatures.m_nSize)
    {
        int i = g_brainSlot;
        do
        {
            Creature* creature = (Creature*)g_creatures.m_pData[i];
            if (creature->m_alive)
                creature->BrainTick();
            i += 4;
        } while (i < g_creatures.m_nSize);
    }

    // REVIEW-BUG R-GD-08: the slot counts 0,1,2,3,4 and only then wraps (5 values) while the stride
    // is 4. Slot 4 repeats creatures 4, 8, 12, ... which slot 0 already ran, so over each 5-tick cycle
    // the creatures at index 4, 8, 12 think twice, the others once, and creature 0 once. Brain speed
    // therefore depends on a creature's position in g_creatures. (The intended wrap was probably 3.)
    bool wrap = g_brainSlot == 4;
    g_brainSlot = g_brainSlot + 1;
    if (wrap)
        g_brainSlot = 0;
}

// Every live creature runs its instincts (the pre-wired lessons fed to a young brain).
// 0x004031f0
void SFCDoc::RunInstincts()
{
    int i = 0;
    if (0 < g_creatures.m_nSize)
    {
        do
        {
            Creature* creature = (Creature*)g_creatures.m_pData[i];
            if (creature->m_alive != 0)
                creature->InstinctTick();
            i++;
        } while (i < g_creatures.m_nSize);
    }
}

// Called once per 16-tick cycle and itself cycles through 8 steps (so one full turn = 128 ticks):
// step 1 lets the world infect a random creature with a bacterium, step 7 runs the biochemistry of
// every live creature; the other steps are idle.
// 0x00403290
void SFCDoc::SlowTick()
{
    int step = g_slowPhase;
    g_slowPhase = g_slowPhase + 1;
    if (g_slowPhase > 7)
        g_slowPhase = 0;

    switch (step) {
    case 0:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        return;
    case 1:
        g_mapData->InfectRandomCreature();
        return;
    }

    int i = 0;
    if (g_creatures.GetSize() > 0) {
        do {
            Creature* creature = (Creature*)g_creatures[i];
            if (creature->m_alive != 0)
                creature->BiochemTick();
            i++;
        } while (i < g_creatures.GetSize());
    }
}

// Called each tick while an object is being placed by hand (for example a new test norn): moves
// the object to the mouse position and, on a right-click (bit 1 of m_clicks), drops it there,
// initialises it and stops following the mouse.
// 0x004032b0
void SFCDoc::MoveFreeObject()
{
    int x, y;

    g_view->GetMouseWorldPos(&x, &y);
    g_freeObject->MoveToAndRedraw(x, y);
    if (g_view->m_clicks & 2)
    {
        g_view->m_clicks = 0;
        g_freeObject->Initialise();
        g_freeObject = NULL;
    }
}

// Pause: if running, tells the applets, stops the world timer, silences every object's controlled
// sound and all other sounds, and sets the pause flag. If already paused and the user has developer
// privileges, a press advances the world by a single tick instead (a "single step" button).
// 0x00403470
void SFCDoc::On32838()
{
    // i and n are two copies of the same counter (it is how the original code was compiled).
    int i = 0;
    if (g_0043a15c == 0) {
        int n = 0;
        NotifyApplets(2, 9, 0, 0);
        StopWorldTimer();
        if (0 < g_objects.GetSize()) {
            do {
                ((Object*)g_objects[i])->StopControlledSound();
                i++;
                n++;
            } while (n < g_objects.GetSize());
        }
        g_soundManager->StopAll();
        g_0043a15c = 1;
    }
    else if (g_app->m_privileges != 0) {
        Tick();
    }
    ::InvalidateRect(g_toolBar->m_hWnd, NULL, FALSE);
}

// Background music: counts g_musicDelay down once per tick; when it reaches 0 plays a random track
// MU01..MU28 and waits a random 50..99 ticks before trying again.
// 0x00404480
void SFCDoc::PlayRandomMusic()
{
    if (g_musicDelay == 0) {
        int track = rand() % 28 + 1;
            // 0x3030554d is the four characters "MU00" packed into a DWORD (lowest byte first); the
            // tens digit is added to the third character and the units digit to the fourth.
            // -2000 is the volume passed to the sound manager.
        g_soundManager->PlayOrQueue(0x3030554d + ((track / 10) << 16 | (track % 10) << 24), 0, -2000, 0);
        g_musicDelay = rand() % 50 + 50;
        return;
    }
    g_musicDelay--;
    return;
}

// ---- stage B3a: creature export / import, the creature view ----

// Writes one creature (or other object) to an export file and removes it from this world. For a
// creature (family 4, top byte of the classifier) its genomes follow the object in the file.
// The file is a standard MFC archive.
// 0x004028a0
void SFCDoc::ExportCreature(LPCSTR path, Object* creature)
{
    CFile file(path, CFile::modeCreate | CFile::modeWrite);
    CArchive ar(&file, CArchive::store, 0x1000, NULL);

    // Let go of it first (if the hand was holding it), so it is not saved in a "carried" state.
    creature->Dropped();
    ar.WriteObject(creature);
    if ((creature->m_classifier & 0xff000000) == 0x04000000)
        ((Creature*)creature)->ExportGenomes(ar);
    // Exporting moves the creature out of the world: it is killed here. The file then becomes the
    // only copy, which is why ImportCreature deletes the file afterwards.
    creature->Kill();
}

// Reads a creature back from an export file into this world, initialises it, reads its genomes
// (for creatures) and then deletes the file, so the same creature can't be imported twice.
// Reading a corrupt file throws an MFC archive exception, which MFC reports to the user.
// 0x004029a0
void SFCDoc::ImportCreature(LPCSTR path)
{
    CFile file;
    if (file.Open(path, CFile::modeRead, NULL))
    {
        CArchive ar(&file, CArchive::load, 0x1000, NULL);

        Creature* creature;
        ar >> (Object*&)creature;

        creature->HandleInitialise();

        if ((creature->m_classifier & 0xff000000) == 0x04000000)
            creature->ImportGenomes(ar);

        file.Close();
        CFile::Remove(path);
    }
}

// Menu Export: asks for a file name (default "Creature.exp") and exports the selected creature.
// 0x00402a80
void SFCDoc::OnExport()
{
    if (g_pointer == NULL)
        return;

    // The path buffer is 280 bytes here but 256 in OnImport; ShowFileDialog refuses names of 256
    // characters or more, so both are large enough.
    char path[280] = "Creature.exp";

    CString filter;
    filter.LoadString(0xef15);

    CString title;
    title.LoadString(0xef17);

    if (ShowFileDialog(FALSE, path, filter, "exp", title))
        ExportCreature(path, g_pointer);
}

// Menu Import: asks for an .exp file and brings its creature into the world.
// 0x00402be0
void SFCDoc::OnImport()
{
    char path[256] = "";

    CString filter;
    filter.LoadString(0xef15);

    CString title;
    title.LoadString(0xef16);

    if (ShowFileDialog(TRUE, path, filter, "exp", title))
        ImportCreature(path);
}

// Opens the creature-view dialog (details of the selected creature) or closes it if already open.
// 0x00402cd0
void SFCDoc::OnCreatureView()
{
    if (g_creatureDialog == NULL) {
        // This is "new CreatureDialog" written out the way the compiler did it: raw memory of
        // 0x50 bytes, then the constructor placed into it.
        CreatureDialog* memory = (CreatureDialog*)::operator new(0x50);
        CreatureDialog* dialog = NULL;
        if (memory != NULL)
            dialog = new (memory) CreatureDialog();
        g_creatureDialog = dialog;

        alignas(CString) char titleStorage[sizeof(CString)];
        CString* title = new (titleStorage) CString();
        title->LoadString(0xef26);
        g_creatureDialog->Create_bc(*title);
        title->~CString();
    } else {
        g_creatureDialog->Close();
        if (g_creatureDialog != NULL)
            delete g_creatureDialog;
        g_creatureDialog = NULL;
    }
}

// The tick before which On59394 refuses to send speech again (a simple rate limit).
// ---- stage B3b: new creatures, the favourite dialogs, the status text ----
unsigned int g_nextStatusTick;  // 0x004381d4

// Debug command: creates a male test norn from the genome file "test" (0x74736574 is the four
// characters "test" packed into a DWORD), selects it and attaches it to the mouse so the player can
// place it (see MoveFreeObject). m_instinctsToProcess = 1 makes it start on its instincts.
// 0x004039e0
void SFCDoc::OnNewMale()
{
    DWORD moniker = CGenome::Crossover(0x74736574, 0);
    SelectCreature(new Creature(moniker, 1), FALSE);
    g_freeObject = g_pointer;
    ((Creature*)g_pointer)->m_instinctsToProcess = 1;
}

// Same as OnNewMale, for a female (sex 2).
// 0x00403a90
void SFCDoc::OnNewFemale()
{
    DWORD moniker = CGenome::Crossover(0x74736574, 0);
    SelectCreature(new Creature(moniker, 2), FALSE);
    g_freeObject = g_pointer;
    ((Creature*)g_pointer)->m_instinctsToProcess = 1;
}

// Asks for a name and adds the current view position as a favourite place.
// 0x00403d80
void SFCDoc::OnAddFavourite()
{
    FavouriteNameDialog dialog(NULL);
    if (dialog.DoModal() == IDOK)
        AddFavourite(dialog.m_name, g_view->m_worldWnd->m_viewRect.left, g_view->m_worldWnd->m_viewRect.top);
}

// Shows the dialog that lets the player pick a favourite place to remove.
// 0x00404cb0
void SFCDoc::OnRemoveFavourite()
{
    RemoveFavouriteDialog dialog(NULL);
    dialog.DoModal();
}

// The "speak" button of the toolbar: takes the text typed into the speech box and makes the hand
// say it (creatures hear it and can learn words). Rate-limited to once per 10 ticks.
// 0x00402e30
void SFCDoc::On59394()
{
    if (g_tickCount >= g_nextStatusTick)
    {
        CString text;
        g_toolBar->GetSpeechText(text);
        // REVIEW-BUG R-GD-09: the speech combo box has no length limit, and wsprintf copies the whole
        // text into a 128-byte buffer. Typing more than 127 characters overflows the stack buffer.
        char buf[128];
        wsprintf(buf, "%s", (LPCSTR)text);
        g_pointerTool->SetTextNoHistory(buf);
        g_nextStatusTick = g_tickCount + 10;
    }
}

// ---- stage B3c: backups and the auto-save ----

// Deletes every file in "directory" that matches "pattern" (directory must end with a backslash).
// A failure shows a message box naming the file.
// 0x00404570
void SFCDoc::DeleteFiles(LPCSTR directory, LPCSTR pattern)
{
    CString spec(directory);
    spec += pattern;

    WIN32_FIND_DATA found;
    HANDLE find = ::FindFirstFile(spec, &found);
    if (find == INVALID_HANDLE_VALUE)
        return;

    do
    {
        CString path(directory);
        path += found.cFileName;

        TRY
        {
            CFile::Remove(path);
        }
        CATCH(CFileException, e)
        {
            CString message("Deleting");
            message += path;
            AfxMessageBox(message, 0, 0);
        }
        END_CATCH
    } while (::FindNextFile(find, &found));

    ::FindClose(find);
}

// Copies every file matching "pattern" from one directory to another, overwriting.
// 0x004046c0
void SFCDoc::CopyFiles(LPCSTR from, LPCSTR to, LPCSTR pattern)
{
    CString spec(from);
    spec += pattern;

    WIN32_FIND_DATA found;
    HANDLE find = ::FindFirstFile(spec, &found);
    if (find == INVALID_HANDLE_VALUE)
        return;

    do
    {
        CString source(from);
        source += found.cFileName;
        CString target(to);
        target += found.cFileName;

        TRY
        // REVIEW-QUIRK R-GD-10: ::CopyFile is a plain Windows call and never throws a CFileException,
        // so this CATCH block is dead code: a failed copy (full disk, missing folder) goes unnoticed.
        {
            ::CopyFile(source, target, FALSE);
        }
        CATCH(CFileException, e)
        {
            CString message("Copying");
            message += source;
            message += " to ";
            message += target;
            AfxMessageBox(message, 0, 0);
        }
        END_CATCH
    } while (::FindNextFile(find, &found));

    ::FindClose(find);
}

// After a successful save: replaces the TempBu\ folder's copy with the newly saved world.sfc plus
// the sprite file (.spr) of each creature (creature sprites are generated per creature, so they
// must be backed up with the world).
// 0x00404870
void SFCDoc::SaveTempBackup()
{
    CString directory;
    CString temp;
    CString sprites;

    directory.operator=(g_app->m_directory);
    sprites.operator=(g_app->GetPath(4, FALSE));
    temp.operator=(operator+(directory, "TempBu\\"));

    DeleteFiles(temp, "world.sfc");
    DeleteFiles(temp, "*.spr");
    CopyFiles(directory, temp, "world.sfc");

    int i = 0;
    if (0 < g_creatures.GetSize())
    {
        do
        {
            CString name(MakeFilePath(((Skeleton*)g_creatures[i])->m_moniker, "spr", -1, FALSE));
            CopyFiles(sprites, temp, name);
            i++;
        } while (i < g_creatures.GetSize());
    }
}

// Moves the previous safe copy along: Backup\ gets what was in TempBu\ (world plus sprites).
// So Backup\ always holds the save before the latest one, in case the latest is damaged.
// 0x00404a20
void SFCDoc::RotateBackup()
{
    CString directory;
    CString temp;
    CString backup;

    directory = g_app->m_directory;
    temp = directory + "TempBu\\";
    backup = directory + "Backup\\";

    DeleteFiles(backup, "world.sfc");
    DeleteFiles(backup, "*.spr");
    CopyFiles(temp, backup, "world.sfc");
    CopyFiles(temp, backup, "*.spr");
}

// Auto-save every 6000 ticks (skipped for developers): shows "Saving..." in the title bar, moves
// TempBu\ to Backup\, saves the world and, if that worked, refreshes TempBu\. The applets are told
// (event 9) before and after.
// 0x00404b80
void SFCDoc::AutoSave()
{
    if (g_app->m_privileges)
        return;

    NotifyApplets(2, 9, 0, 0);

    // The CStrings are constructed in raw buffers and destroyed by hand, which is how the compiler
    // laid this function out; the effect is two ordinary local CStrings.
    alignas(CString) char titleStorage[sizeof(CString)];
    CString* title = new (titleStorage) CString();
    ((CWnd*)g_mainFrame)->GetWindowText(*title);

    alignas(CString) char savingStorage[sizeof(CString)];
    CString* saving = new (savingStorage) CString();
    saving->LoadString(0xef23);
    ((CWnd*)g_mainFrame)->SetWindowText(*saving);

    ((CWinApp*)g_app)->DoWaitCursor(1);

    // REVIEW-QUIRK R-GD-11: OnSaveDocument (below) also calls RotateBackup, so the rotation is done
    // twice in a row here; the second copy is redundant but harmless.
    RotateBackup();
    if (OnSaveDocument(g_app->m_worldPath))
        SaveTempBackup();

    ((CWinApp*)g_app)->DoWaitCursor(-1);
    ((CWnd*)g_mainFrame)->SetWindowText(*title);

    NotifyApplets(2, 9, 0, 0);

    saving->~CString();
    title->~CString();
}

// ---- stage B3d: the web page ----

// Help menu "web page": reads the game's install folder from the registry and opens the internet
// shortcut "webpage.url" from it with the default program. Shows "Oops" with the path on failure.
// 0x00403310
void SFCDoc::OnWeb()
{
    char message[1024];
    char url[1024];
    char directory[264];
    char c;
    char* dst;
    const char* src;
    const char* scan;
    const char* end;
    unsigned int count;
    unsigned int n;
    int icount;

    // HKEY_..\Software\Gameware Development\Creatures 1\1.0, value "Main Directory".
    CRegistry registry("Gameware Development", "Creatures 1", "1.0");

    registry.GetString(TRUE, "Main Directory", directory, 260, "");

    // The three blocks below are strcpy, strcat and strlen as the compiler expanded them inline.
    // The count = 0xffffffff / ~count pattern is the "repne scasb" string-length idiom.
    // strcpy(url, directory)
    count = 0xffffffff;
    scan = directory;
    do {
        end = scan;
        if (count == 0) break;
        count = count - 1;
        end = scan + 1;
        c = *scan;
        scan = end;
    } while (c != '\0');
    count = ~count;
    src = end - count;
    dst = url;
    for (n = count >> 2; n != 0; n = n - 1) {
        *(DWORD*)dst = *(const DWORD*)src;
        src = src + 4;
        dst = dst + 4;
    }
    for (n = count & 3; n != 0; n = n - 1) {
        *dst = *src;
        src = src + 1;
        dst = dst + 1;
    }

    // strcat(url, "\\webpage.url")
    count = 0xffffffff;
    scan = "\\webpage.url";
    do {
        end = scan;
        if (count == 0) break;
        count = count - 1;
        end = scan + 1;
        c = *scan;
        scan = end;
    } while (c != '\0');
    count = ~count;
    icount = -1;
    scan = url;
    const char* urlEnd;
    do {
        urlEnd = scan;
        if (icount == 0) break;
        icount = icount - 1;
        urlEnd = scan + 1;
        c = *scan;
        scan = urlEnd;
    } while (c != '\0');
    src = end - count;
    dst = (char*)(urlEnd - 1);
    for (n = count >> 2; n != 0; n = n - 1) {
        *(DWORD*)dst = *(const DWORD*)src;
        src = src + 4;
        dst = dst + 4;
    }
    for (n = count & 3; n != 0; n = n - 1) {
        *dst = *src;
        src = src + 1;
        dst = dst + 1;
    }

    // strlen(directory)
    count = 0xffffffff;
    scan = directory;
    do {
        if (count == 0) break;
        count = count - 1;
        c = *scan;
        scan = scan + 1;
    } while (c != '\0');

    // Drop the last character of the folder (expected to be a trailing backslash) to give the
    // working directory. ShellExecute returns a value of 32 or less on failure (0x21 = 33).
    // REVIEW-QUIRK R-GD-12: the last character is cut off whether or not it is a backslash, so a
    // registry value without a trailing backslash gives a wrong working folder (and url then holds
    // "folder\webpage.url" while a value with the backslash gives "folder\\webpage.url"; Windows
    // accepts both).
    if (0 < (int)(~count - 1))
    {
        directory[~count - 2] = '\0';
        if ((int)(INT_PTR)::ShellExecute(NULL, "open", url, NULL, directory, SW_SHOWNORMAL) < 0x21)
        {
            sprintf(message, "%s", url);
            ::MessageBox(NULL, message, "Oops", MB_OK);
        }
    }
}

// ---- stage C1a: the CDocument overrides ----

// Empties the world before a new one is created or loaded: closes the creature dialog, deletes
// every object and every piece of scenery, the map, the sprite galleries and all scripts, and
// clears the global lists and pointers.
// QUIRK-7 (candidate, not reproduced; xpvalidate NOTES-data.md): the message queues (g_messages /
// g_delayedMessages) are NOT emptied here, and deleting an object does not purge its messages (only
// Creature::Kill calls PurgeMessages). A message queued for a non-creature object can therefore survive a
// world switch and be delivered to freed memory: the original crashed once this way on real XP (access
// violation in Object::HandleMessage under CMainFrame::OnTimer, a few seconds after File > Open).
// 0x00401f60
void SFCDoc::DeleteContents()
{
    if (g_creatureDialog != NULL) {
        g_creatureDialog->Close();
        if (g_creatureDialog != NULL)
            delete g_creatureDialog;
        g_creatureDialog = NULL;
    }

    // Deleting an object removes it from g_objects (its destructor does that), so element 0 is
    // always a new object until the list is empty.
    // REVIEW-QUIRK R-GD-13: if an entry were ever NULL, it is never removed and this loop (and the
    // scenery loop below) would spin for ever.
    while (g_objects.m_nSize != 0) {
        if (g_objects.m_pData[0] != NULL)
            delete g_objects.m_pData[0];
    }

    while (g_sceneryList.m_nSize != 0) {
        if (g_sceneryList.m_pData[0] != NULL)
            delete g_sceneryList.m_pData[0];
    }

    // REVIEW-QUIRK R-GD-14: g_mapData is deleted but not set to NULL here; it dangles until the next
    // OnNewDocument / Serialize replaces it. Anything touching the map in between would use freed
    // memory.
    if (g_mapData != NULL)
        delete g_mapData;

    CGallery::FreeAll();
    Macro::KillAll();

    g_entityList.SetSize(0, 50);
    g_objects.SetSize(0, 50);
    g_sceneryList.SetSize(0, 50);
    g_creatures.SetSize(0, 10);
    g_deadObjects.SetSize(0, -1);

    CDocument::DeleteContents();

    g_freeObject = NULL;
    g_pointer = NULL;
    g_pointerTool = NULL;
}

// Closing the world (on exit): stops the timer, closes the creature dialog and, unless the user has
// developer privileges, saves the world to its usual path. Shows an error if the save failed.
// 0x00402060
void SFCDoc::OnCloseDocument()
{
    StopWorldTimer();

    if (g_creatureDialog != NULL)
    {
        g_creatureDialog->Close();
        if (g_creatureDialog != NULL)
            delete g_creatureDialog;
        g_creatureDialog = NULL;
    }

    if (g_app->m_privileges == 0)
    {
        // Because OnSaveDocument returns TRUE even when the save failed (see R-GD-15), this error
        // message never actually appears.
        if (!OnSaveDocument(g_app->m_worldPath))
            AfxMessageBox(0xef24, MB_OK, (UINT)-1);
    }

    CDocument::OnCloseDocument();
}

// File / Save: stops the world timer for the duration of the save.
// 0x00403ba0
void SFCDoc::OnFileSave()
{
    StopWorldTimer();
    CDocument::OnFileSave();
    StartWorldTimer();
}

// File / Save As: same, around the MFC Save As dialog.
// 0x00403bc0
void SFCDoc::OnFileSaveAs()
{
    StopWorldTimer();
    CDocument::OnFileSaveAs();
    StartWorldTimer();
}

// ---- stage C1b: opening and saving a world ----

// Loads a world file. The timer is stopped and the window told not to draw while the file is read
// (MFC calls DeleteContents and then Serialize). Then the palettes, a fresh safe copy in TempBu\,
// the sprite galleries and the status bar are set up and the world starts running.
// 0x00401e60
BOOL SFCDoc::OnOpenDocument(LPCSTR path)
{
    StopWorldTimer();
    g_view->m_worldWnd->m_ready = FALSE;

    // REVIEW-QUIRK R-GD-16: on either failure the function returns with the world timer stopped and
    // m_ready still FALSE, i.e. it does not undo its own set-up. Harmless in practice: File / Open
    // (SFCApp::OnFileOpen) restarts the timer, the next repaint sets m_ready again, and a failure at
    // start-up ends the program anyway.
    if (!CDocument::OnOpenDocument(path))
        return FALSE;

    if (!LoadPalettes())
        return FALSE;

    SaveTempBackup();
    CGallery::InitAll();
    g_eventBar->UpdatePanes();
    g_eventBar->UpdateFigures();
    StartWorldTimer();
    g_view->m_worldWnd->m_ready = TRUE;
    g_mainFrame->UpdateTitle();
    return TRUE;
}

// Loads the colour palette file PALETTE.DTA into the four tint palettes, then builds the Windows
// palette from the first. Returns FALSE if any step fails.
// 0x00401ef0
BOOL SFCDoc::LoadPalettes()
{
    int result;

    result = g_tintPalette.Load("PALETTE.DTA");
    if (result != 0) {
        result = g_palette0043a7f0.Load("PALETTE.DTA");
        if (result != 0) {
            result = g_palette0043ada0.Load("PALETTE.DTA");
            if (result != 0) {
                result = g_palette0043aad8.Load("PALETTE.DTA");
                if (result != 0) {
                    result = g_gamePalette.Create(&g_tintPalette);
                    return result != 0;
                }
            }
        }
    }
    return 0;
}

// Saves the world to "path". First permanently deletes dead objects that nothing points to any more
// (and the sprite file of each dead creature), then rotates the backups and lets MFC write the file
// via Serialize. In developer mode the tick counter and favourite places 1..5 are cleared first, so
// the saved file can be shipped as a fresh starting world.
// 0x004020d0
BOOL SFCDoc::OnSaveDocument(LPCSTR path)
{
    CGallery::CloseFiles();
    int i;
    TRY
    {
        // Walk backwards so RemoveAt does not shift entries not yet visited.
        for (i = g_deadObjects.m_nSize - 1; i >= 0; i--) {  // delete the dead objects nothing refers to any more
            Object* object = (Object*)g_deadObjects.m_pData[i];
            if (object != NULL) {
                if (!object->IsUnreferenced())
                    continue;
                if ((((Object*)g_deadObjects.m_pData[i])->m_classifier & 0xff000000) == 0x04000000)
                    ((Skeleton*)g_deadObjects.m_pData[i])->DeleteSpriteFile();
                delete g_deadObjects.m_pData[i];
            }
            g_deadObjects.RemoveAt(i, 1);
        }
    }
    CATCH(CException, e)
    {
        CString message;
        message.LoadString(0xef35);
        AfxMessageBox(message, 0, 0);
        // If an exception interrupted the loop, the offending entry is dropped and the remaining
        // dead objects are left for the next save.
        g_deadObjects.RemoveAt(i, 1);
    }
    END_CATCH
    if (g_app->m_privileges) {
        g_tickCount = 0;
        // REVIEW-QUIRK R-GD-17: the names are blanked but m_favouriteCount and the Favourite Places
        // menu are not updated, so in the current session the menu still lists the places.
        for (int k = 1; k < 6; k++)
            m_favourites[k].m_name = "";
    }
    RotateBackup();
    TRY
    {
        // REVIEW-BUG R-GD-15: CDocument::OnSaveDocument catches its own exceptions and reports a
        // failure by returning FALSE, but its result is ignored and TRUE is returned. A failed save
        // (disk full, read-only file) is therefore reported as a success: OnCloseDocument shows no
        // error and AutoSave copies the damaged file into TempBu\.
        CDocument::OnSaveDocument(path);
    }
    CATCH(CException, e)
    {
        return FALSE;
    }
    END_CATCH
    return TRUE;
}

// ---- stage C2: a new world, saving and loading the world ----

// Creates a brand new world (used when there is no world file): palettes, random seed, sprite
// galleries, a new map, the hand (pointer tool) and the built-in scripts, then starts the timer.
// 0x00401b50
BOOL SFCDoc::OnNewDocument()
{
    StopWorldTimer();

    if (CDocument::OnNewDocument())
    {
        if (LoadPalettes())
        {
            srand((unsigned)time(NULL));
            CGallery::InitAll();

            MapData* mapData = NULL;
            // "new MapData(TRUE)" written out as raw memory (0xbf8 bytes) plus the constructor.
            void* memory = ::operator new(0xbf8);
            if (memory != NULL)
                mapData = new (memory) MapData(TRUE);
            g_mapData = mapData;

            CreatePointerTool();

            // Built-in scripts. The first number is a classifier: family, genus, species, event, one
            // byte each. Family 2 genus 1 species 1 is the hand; events 0x32..0x36 are the hand's
            // own click animations. Family 4 is a creature: events 0 / 1 are being slapped / tickled
            // by the hand or another creature, 0x10..0x1b are the voluntary actions a brain can choose
            // (quiescent, activate 1/2, deactivate, approach, retreat, get, drop, say need, rest,
            // walk left / right), 0x2x the same actions done involuntarily, 0x40 / 0x48 are dying and
            // death (which runs the Funeral Kit), and 0x32 / 0x34 are the hand's tickle / slap animations
            // when it clicks on a creature.
            // "stm# writ targ N" sends stimulus number N to the creature, which is how each action
            // feeds back into the brain and chemistry.
            Macro::AddScript(0x2010132, "anim [233320]");
            Macro::AddScript(0x2010133, "anim [233320]");
            Macro::AddScript(0x2010134, "anim [233320]");
            Macro::AddScript(0x2010135, "pose 6");
            Macro::AddScript(0x2010136, "pose 0");
            Macro::AddScript(0x2020001, "pose 1,sndv [Bing]");
            Macro::AddScript(0x2020000, "pose 0,sndv [Bing]");
            Macro::AddScript(0x4000001, "doif from eq pntr,stm# writ targ 1,else,stm# writ targ 2,endi,doif aslp eq 0,say$ [Ooh!],endi");
            Macro::AddScript(0x4000000, "doif from eq pntr,stm# writ targ 3,else,stm# writ targ 4,endi,doif aslp eq 0,say$ [Ouch!],endi");
            Macro::AddScript(0x4000010, "impt 0,aim: 0,pose 12,loop,wait 50,stm# writ targ 12,ever");
            Macro::AddScript(0x4000020, "impt 0,loop,rndv var0 0 1,doif var0 eq 0,pose 57,rndv var0 20 40,wait var0,else,pose 59,rndv var0 1 10,wait var0,pose 60,rndv var0 1 10,wait var0,endi,stm# writ targ 12,ever");
            Macro::AddScript(0x4000011, "impt 3,aim: 0,appr,touc,wait 4,mesg writ _it_ 0,stm# writ targ 13,wait 4,pose 12,wait 20,done");
            Macro::AddScript(0x2060011, "impt 4,aim: 0,appr,touc,mesg writ _it_ 4,wait 2,reps 3,pose 73,mesg writ _it_ 0,pose 74,wait 4,repe,pose 74,stm# writ targ 13,wait 20,done");
            Macro::AddScript(0x20d0211, "impt 3,aim: 0,appr,touc,mesg writ _it_ 4,wait 4,pose 66,mesg writ _it_ 5,wait 4,pose 12,stm# writ targ 13,wait 20,done");
            Macro::AddScript(0x4000012, "impt 3,aim: 1,appr,touc,wait 4,mesg writ _it_ 1,stm# writ targ 14,wait 4,pose 12,wait 20,done");
            Macro::AddScript(0x4000013, "impt 3,aim: 2,appr,touc,wait 4,mesg writ _it_ 2,stm# writ targ 15,wait 4,pose 12,wait 20,done");
            Macro::AddScript(0x4000014, "impt 2,aim: 0,loop,appr,stim writ targ 0 255 0 0 0 0 0 0 0 0 0 0,impt 1,pose 12,wait 30,stm# writ targ 16,ever");
            Macro::AddScript(0x4000015, "doif driv 0 le 0,doif driv 8 gt 0,impt 4,aim: 0,anim [49505152R],stm# writ targ 17,stop,endi,else,impt 4,pose 39,wait 7,doif driv 9 gt 0,anim [53545556R],wait 40,endi,pose 12,endi,stm# writ targ 17,wait 20,done");
            Macro::AddScript(0x4000016, "impt 3,aim: 0,appr,touc,wait 4,mesg writ _it_ 4,stm# writ targ 18,wait 4,pose 12,wait 20,done");
            Macro::AddScript(0x4000017, "appr,drop,stm# writ targ 19,wait 20,done");
            Macro::AddScript(0x4000027, "drop,stm# writ targ 19,wait 20,done");
            Macro::AddScript(0x4000018, "impt 2,aim: 0,sayn,pose 12,stm# writ targ 20,wait 20,done");
            Macro::AddScript(0x4000028, "impt 3,sayn,pose 34,stm# writ targ 20,wait 40,done");
            Macro::AddScript(0x4000029, "loop,doif driv 6 gt 0,impt 3,pose 57,wait 25,stm# writ targ 21,impt 4,aslp 1,pose 58,wait 60,stm# writ targ 22,impt 15,pose 58,wait 255,stm# writ targ 22,impt 5,pose 58,wait 200,stm# writ targ 22,impt 4,aslp 0,pose 58,wait 25,stm# writ targ 22,else,doif driv 5 gt 0,impt 3,pose 58,wait 120,stm# writ targ 21,else,impt 1,pose 57,wait 50,stm# writ targ 21,endi,endi,ever");
            Macro::AddScript(0x400002a, "loop,impt 1,pose 60,anim [61626364R],wait 20,stm# writ targ 23,ever");
            Macro::AddScript(0x400001a, "loop,impt 1,pose 60,anim [61626364R],wait 20,stm# writ targ 23,ever");
            Macro::AddScript(0x400002b, "loop,impt 1,pose 59,anim [61626364R],wait 20,stm# writ targ 23,ever");
            Macro::AddScript(0x400001b, "loop,impt 1,pose 59,anim [61626364R],wait 20,stm# writ targ 23,ever");
            Macro::AddScript(0x4000040, "pose 75,wait 8");
            Macro::AddScript(0x4000048, "setv norn targ,sys: wtop,pose 77,sndv [dead.wav],wait 50,exec [Funeral Kit.exe] [new],wait 3000,kill ownr");
            Macro::AddScript(0x4000032, "anim [232323230],sndv [Tckl]");
            Macro::AddScript(0x4000034, "anim [1710],sndv [Spnk]");

            StartWorldTimer();
            return TRUE;
        }
    }
    return FALSE;
}

// Writes or reads the whole world (world.sfc). The layout, in order:
//   map; object count + objects; scenery count + scenery; all scripts; view position x, y;
//   selected creature; 6 favourite places; toolbar state; running-macro count + macros;
//   dead-object count + dead objects; status bar; score; tick count; slot-9 applet queue.
// Objects are written with MFC's WriteObject, so an object referred to more than once (for example
// the selected creature, or a macro's owner) is stored once and later references point back to it.
// 0x004022c0
void SFCDoc::Serialize(CArchive& ar)
{
    if (ar.IsStoring()) {
        ar << g_mapData;
        ar << g_objects.GetSize();
        for (int i = 0; i < g_objects.GetSize(); i++)
            ar << g_objects[i];
        ar << g_sceneryList.GetSize();
        for (int i = 0; i < g_sceneryList.GetSize(); i++)
            ar << g_sceneryList[i];
        Macro::SaveScripts(ar);
        ar << g_view->m_worldWnd->m_viewRect.left;
        ar << g_view->m_worldWnd->m_viewRect.top;
        ar << g_pointer;
        for (int i = 0; i < 6; i++)
            m_favourites[i].Serialize(ar);
        g_toolBar->Serialize(ar);
        ar << g_macroCount;
        for (int i = 0; i < g_macroCount; i++)
            ar << g_macros[i];
        ar << g_deadObjects.GetSize();
        for (int i = 0; i < g_deadObjects.GetSize(); i++)
            ar << g_deadObjects[i];
        g_eventBar->Serialize(ar);
        m_score.Serialize(ar);
        ar << g_tickCount;
        ar << m_count94;
        for (int i = 0; i < m_count94; i++)
            ar << (DWORD)(DWORD_PTR)m_list54[i];
        // Saving can be triggered by many things; refresh the Creatures menu afterwards.
        g_mainFrame->UpdateCreatureMenu();
        return;
    }

    ar >> g_mapData;
    // Loading. Each object, as it is read, adds itself to g_objects / g_creatures / g_sceneryList, so
    // the returned pointers can be thrown away.
    Object* object;  // the objects and the scenery add themselves to their lists
    int count;
    ar >> count;
    for (int i = count; i > 0; i--)
        ar >> object;
    ar >> count;
    for (int i = count; i > 0; i--)
        ar >> object;
    Macro::LoadScripts(ar);
    int x, y;
    ar >> x >> y;
    ar >> (Creature*&)g_pointer;
    g_view->SuspendFollowing(TRUE);
    g_view->m_worldWnd->ScrollTo(x, y);
    // m_favouriteCount becomes 1 + the last slot with a name.
    // REVIEW-QUIRK R-GD-18: m_favouriteCount is only ever raised here, never reset first (nor by
    // DeleteContents), so loading a world with fewer favourites than the previous one in the same
    // session keeps the larger count.
    for (int i = 0; i < 6; i++) {
        m_favourites[i].Serialize(ar);
        if (m_favourites[i].m_name != "")
            m_favouriteCount = i + 1;
    }
    // Favourite 0 is always the home place; its name is re-read from the resources so it appears in
    // the user's language whatever the file says.
    m_favourites[0].m_name.LoadString(0xef31);
    g_toolBar->Serialize(ar);
    ar >> count;
    // REVIEW-BUG R-GD-19: count comes from the file and is not checked against the 320 slots of
    // g_macros; a damaged world file writes past the end of the array. The same applies below to
    // m_count94 and the 16-entry m_list54.
    for (int i = count; i > 0; i--)
        ar >> g_macros[g_macroCount++];
    UINT dead;
    ar >> dead;
    g_deadObjects.SetSize(dead);
    for (UINT i = 0; i < dead; i++) {
        ar >> (Object*&)g_deadObjects[i];
        // Dead objects are kept (other things may still refer to them) but never updated.
        ((Object*)g_deadObjects[i])->m_alive = FALSE;
    }
    g_eventBar->Serialize(ar);
    // Now that everything is loaded and references are resolved, each object finishes setting up.
    for (int i = 0; i < g_objects.GetSize(); i++)
        ((Object*)g_objects[i])->HandleInitialise();
    m_score.Serialize(ar);
    ar >> g_tickCount;
    ar >> m_count94;
    for (int i = 0; i < m_count94; i++)
        ar >> (DWORD&)m_list54[i];
    // m_movementStatus 1 means "carried by the mouse". If no object is in that state, send the
    // hand a pick-up message (type 4), which makes the hand itself follow the mouse again.
    BOOL held = FALSE;  // an object the mouse drives
    for (int i = 0; i < g_objects.GetSize(); i++)
        if (((Object*)g_objects[i])->m_movementStatus == 1)
            held = TRUE;
    if (!held)
        PostObjectMessage(g_pointerTool, g_pointerTool, 4, 0, 0, 0);
}
