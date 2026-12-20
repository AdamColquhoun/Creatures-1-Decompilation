// ---- Overview (plain English) ----
// Declaration of SFCDoc, the world "document" (see sfcdoc.cpp for the full story). Besides the MFC
// document duties (new / open / save), it carries the game loop (Tick and its phase functions),
// creature export / import, the backups, the favourite places and the many menu command handlers.
// The numbered handlers (On32838 and so on) are named after their menu command ids, because the
// original names are unknown; the comments say what each one does.
//
// Creatures.exe (Creatures 1) world document (reconstruction): the single SFCDoc (g_doc) holds the favourite
// places, the score and the menu commands that act on the world (creature selection, favourites, export / import,
// ...). Members are in src/sfcdoc.cpp. Stage A: records, maps, constructor / destructor, the selection and favourite
// helpers and the small command / update handlers.
#pragma once
#include "mfc_app.h"
#include "favouriteplace.h"
#include "score.h"
#include "object.h"
#include "display.h"
#include "mapdata.h"
#include "layout_check.h"

#include "favnamedlg.h"  // FavouriteNameDialog
#include "remfavdlg.h"   // RemoveFavouriteDialog


// The world. One instance only, reached through the global g_doc.
class SFCDoc : public CDocument {  // 0xfc bytes, vtable 0x00432810, CRuntimeClass 0x004381b8 (schema 0xffff)
public:
    // DECLARE_DYNCREATE members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();          // 0x00401790
    static const CRuntimeClass classSFCDoc;            // 0x004381b8 (its _GetBaseClass, 0x00401810, returns RUNTIME_CLASS(CDocument))
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x00401840

    // A small queue (up to 16 values) waiting to be sent to the applet on applet slot 9; it is
    // saved with the world. See AddToList54 / NotifyList54.
    void* m_list54[16];               // +0x54 (appended by 0x00404dc0)
    int m_count94;                    // +0x94 entries in m_list54
    // Up to 6 favourite places (a name and a world position each); entry 0 is the home place.
    CFavouritePlace m_favourites[6];  // +0x98
    // Number of favourite places in use (1 + the last used slot).
    int m_favouriteCount;             // +0xe0
    // The player's score table (population size, etc.), saved with the world.
    CScore m_score;                   // +0xe4

    SFCDoc();                                          // 0x004018b0
    virtual ~SFCDoc();                                 // 0x00401ab0 (scalar deleting destructor 0x004019a0)
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30, 0x00401860
    virtual const AFX_DISPMAP* GetDispatchMap() const; // vtable +0x34, 0x00401880
    virtual const AFX_INTERFACEMAP* GetInterfaceMap() const;  // vtable +0x3c, 0x004018a0

    BOOL SaveObjectPicture(BYTE width, BYTE height, Object* object, LPCSTR path);  // 0x00403560 the view around the object as a sprite file (DDE PICT)
    void SelectCreature(Object* creature, BOOL update); // 0x004036d0 sets g_pointer (stage B)
    void SelectPopulation(int index);                  // 0x004037b0
    void UpdatePopulation(CCmdUI* pCmdUI, int index);  // 0x004037e0
    void GoToFavourite(int index);                     // 0x004042e0
    void SetPaused(BOOL paused);                       // 0x00404e80 On32838 (pause) / On32837 (play)
    void UpdatePopulationScore();                      // 0x00404500 score 4 = the population size
    void AddToList54(void* item);                      // 0x00404dc0
    void NotifyList54();                               // 0x00404df0 applet notification of m_list54, then empties it
    CMenu* GetFavouriteMenu();                         // 0x00403e80 the main menu's favourites submenu (string 61223)
    BOOL AddFavourite(LPCSTR name, int x, int y);      // 0x00403fb0
    void RemoveFavourite(int index);                   // 0x004040d0
    void BuildFavouriteMenu();                         // 0x00404200
    virtual void Serialize(CArchive& ar);              // vtable +0x08, 0x004022c0 saves / loads the world
    virtual void DeleteContents();                     // vtable +0x70, 0x00401f60 deletes the world's objects
    virtual BOOL OnNewDocument();                      // vtable +0x74, 0x00401b50 starts a new world (map, hand, built-in scripts)
    virtual BOOL OnOpenDocument(LPCSTR path);          // vtable +0x78, 0x00401e60 loads a world
    BOOL LoadPalettes();                               // 0x00401ef0 the four palette tables and the Windows palette
    virtual BOOL OnSaveDocument(LPCSTR path);          // vtable +0x7c, 0x004020d0 deletes the dead objects, then saves
    virtual void OnCloseDocument();                    // vtable +0x80, 0x00402060 saves the world first (unless m_privileges)
    virtual void OnFileSave();                         // vtable +0xb4, 0x00403ba0 (new virtual) the world timer stops while saving
    virtual void OnFileSaveAs();                       // vtable +0xb8, 0x00403bc0 (new virtual)
    void DeleteFiles(LPCSTR directory, LPCSTR pattern);  // 0x00404570 deletes directory + each match of pattern
    void CopyFiles(LPCSTR from, LPCSTR to, LPCSTR pattern);  // 0x004046c0 copies each match of pattern from one directory to another
    void SaveTempBackup();                             // 0x00404870 copies the world and the creatures' sprites into TempBu\ (after a save)
    void RotateBackup();                               // 0x00404a20 replaces Backup\ with the previous TempBu\ copy
    void ExportCreature(LPCSTR path, Object* creature);  // 0x004028a0 writes the creature (and its genomes) to path, then kills it
    void ImportCreature(LPCSTR path);                  // 0x004029a0 reads a creature back from path and deletes the file
    void Tick();                                       // 0x00402f10 one world tick (the world timer / single step)
    void PlayRandomMusic();                            // 0x00404480 counts g_musicDelay down, then plays a random 'MUnn' track
    void AutoSave();                                   // 0x00404b80 every 6000 ticks: backups, then saves the world
    static void IdlePhase();                           // 0x00403010 (empty) a tick phase that does nothing
    static void UpdateObjectSounds();                  // 0x00403020 each live object's UpdateSound
    static void UpdateObjects();                       // 0x00403060 each live object's Update
    static void ProcessQueues();                       // 0x004030a0 delivers the queued messages and stimuli
    static void UpdateCreatureSenses();                // 0x00403100 each live creature's UpdateSenses
    static void UpdateCreatureAttention();             // 0x00403140 each live creature's hearing / attention / memory
    static void RunBrains();                           // 0x00403190 BrainTick for every 4th creature (round robin)
    static void RunInstincts();                        // 0x004031f0 each live creature's InstinctTick
    static void SlowTick();                            // 0x00403290 an 8-step cycle: infection, biochemistry
    static void MoveFreeObject();                      // 0x004032b0 g_freeObject follows the mouse until a click
    static void (*const s_tickPhases[16])();           // 0x004381d8 the phase functions Tick calls in turn

    // Menu / toolbar command ids, as far as can be told from the code: 32771 creature view,
    // 32832 web page, 32837 play, 32838 pause (or single step for developers), 32804 / 32805 new
    // male / female, 32807 infect, 32840 kill, 32839 add favourite, 32851..32856 the favourites,
    // 32863 / 32864 export / import, 32865 age up, 32867 remove favourite, 113..116 the four
    // "which norn" buttons, 59394 the toolbar's speak button, 32788..32800 the Creatures menu.
    // message-map handlers (address order)
    void OnExport();                                 // 0x00402a80
    void OnUpdateExport(CCmdUI* pCmdUI);             // 0x00402bb0
    void OnImport();                                 // 0x00402be0
    void OnCreatureView();                           // 0x00402cd0
    void OnUpdateCreatureView(CCmdUI* pCmdUI);       // 0x00402dc0
    void On32772();                                  // 0x00402e10
    void OnUpdate32772(CCmdUI* pCmdUI);              // 0x00402e20
    void On59394();                                  // 0x00402e30
    void OnWhichNorn(UINT nID);                      // 0x00402ef0
    void OnWeb();                                    // 0x00403310
    void On32838();                                  // 0x00403470
    void On32837();                                  // 0x00403500
    void On32782();                                  // 0x00403540
    void On32784();                                  // 0x00403550
    void OnCreature0();                              // 0x00403840
    void OnCreature1();                              // 0x00403850
    void OnCreature2();                              // 0x00403860
    void OnCreature3();                              // 0x00403870
    void OnCreature4();                              // 0x00403880
    void OnCreature5();                              // 0x00403890
    void OnCreature6();                              // 0x004038a0
    void OnCreature7();                              // 0x004038b0
    void OnCreature8();                              // 0x004038c0
    void OnCreature9();                              // 0x004038d0
    void OnCreature10();                             // 0x004038e0
    void OnCreature11();                             // 0x004038f0
    void OnCreature12();                             // 0x00403900
    void OnUpdateCreature0(CCmdUI* pCmdUI);          // 0x00403910
    void OnUpdateCreature1(CCmdUI* pCmdUI);          // 0x00403920
    void OnUpdateCreature2(CCmdUI* pCmdUI);          // 0x00403930
    void OnUpdateCreature3(CCmdUI* pCmdUI);          // 0x00403940
    void OnUpdateCreature4(CCmdUI* pCmdUI);          // 0x00403950
    void OnUpdateCreature5(CCmdUI* pCmdUI);          // 0x00403960
    void OnUpdateCreature6(CCmdUI* pCmdUI);          // 0x00403970
    void OnUpdateCreature7(CCmdUI* pCmdUI);          // 0x00403980
    void OnUpdateCreature8(CCmdUI* pCmdUI);          // 0x00403990
    void OnUpdateCreature9(CCmdUI* pCmdUI);          // 0x004039a0
    void OnUpdateCreature10(CCmdUI* pCmdUI);         // 0x004039b0
    void OnUpdateCreature11(CCmdUI* pCmdUI);         // 0x004039c0
    void OnUpdateCreature12(CCmdUI* pCmdUI);         // 0x004039d0
    void OnNewMale();                                // 0x004039e0
    void OnNewFemale();                              // 0x00403a90
    void OnInfect();                                 // 0x00403b40
    void OnEuthanasia();                             // 0x00403b70
    void OnUpdate32838(CCmdUI* pCmdUI);              // 0x00403be0
    void OnUpdate32837(CCmdUI* pCmdUI);              // 0x00403c00
    void OnUpdateWeb(CCmdUI* pCmdUI);                // 0x00403c20
    void OnUpdateWhichNorn(CCmdUI* pCmdUI);          // 0x00403c40
    void OnUpdate32780(CCmdUI* pCmdUI);              // 0x00403c60
    void OnUpdateNewMale(CCmdUI* pCmdUI);            // 0x00403c80
    void OnUpdateNewFemale(CCmdUI* pCmdUI);          // 0x00403ca0
    void OnUpdateVerbs(CCmdUI* pCmdUI);              // 0x00403cc0
    void OnUpdateInfect(CCmdUI* pCmdUI);             // 0x00403ce0
    void OnUpdateEuthanasia(CCmdUI* pCmdUI);         // 0x00403d00
    void OnUpdate57669(CCmdUI* pCmdUI);              // 0x00403d20
    void OnUpdate59394(CCmdUI* pCmdUI);              // 0x00403d40
    void OnUpdate59395(CCmdUI* pCmdUI);              // 0x00403d60
    void OnAddFavourite();                           // 0x00403d80
    void OnFavourite0();                             // 0x00404330
    void OnFavourite1();                             // 0x00404340
    void OnFavourite2();                             // 0x00404350
    void OnFavourite3();                             // 0x00404360
    void OnFavourite4();                             // 0x00404370
    void OnFavourite5();                             // 0x00404380
    void OnUpdateAddFavourite(CCmdUI* pCmdUI);       // 0x00404390
    void OnUpdateFavourite0(CCmdUI* pCmdUI);         // 0x004043c0
    void OnUpdateFavourite1(CCmdUI* pCmdUI);         // 0x004043e0
    void OnUpdateFavourite2(CCmdUI* pCmdUI);         // 0x00404400
    void OnUpdateFavourite3(CCmdUI* pCmdUI);         // 0x00404420
    void OnUpdateFavourite4(CCmdUI* pCmdUI);         // 0x00404440
    void OnUpdateFavourite5(CCmdUI* pCmdUI);         // 0x00404460
    void OnUpdateImport(CCmdUI* pCmdUI);             // 0x00404520
    void OnAccelerateAging();                        // 0x00404550
    void OnRemoveFavourite();                        // 0x00404cb0
    void OnUpdateRemoveFavourite(CCmdUI* pCmdUI);    // 0x00404d90

    static const AFX_MSGMAP messageMap;                // 0x00432000
    static const AFX_DISPMAP dispatchMap;              // 0x00432758 (no entries)
    static const AFX_INTERFACEMAP interfaceMap;        // 0x00432798
};
#ifdef _MSC_VER
VALIDATE_SIZE(SFCDoc, 0xfc);
#endif
VALIDATE_OFFSET(SFCDoc, m_favourites, 0x98);
VALIDATE_OFFSET(SFCDoc, m_score, 0xe4);

extern int g_0043a15c;        // 0x0043a15c the world is paused (On32838 sets it, On32837 clears it); most world commands are disabled
extern int g_0043b064;        // 0x0043b064 atoi("4") in the constructor (not identified yet)
void Exit_004ead0c(int code);
extern unsigned int g_nextStatusTick;  // 0x004381d4 the tick before which On59394 does not show the status text again
extern int g_inTick;          // 0x00438240 Tick is running (re-entry guard)
extern int g_tickPhase;       // 0x0043823c the index into SFCDoc::s_tickPhases (0..15)
extern int g_brainSlot;       // 0x00438244 which quarter of g_creatures RunBrains handles (0..4)
extern int g_slowPhase;       // 0x00438248 SlowTick's step (0..7)
extern int g_musicDelay;      // 0x0043824c ticks until PlayRandomMusic plays the next track
extern unsigned int g_tickCount;  // 0x004391b4 the world ticks so far (the message queue compares delays with it)
BOOL ShowFileDialog(BOOL open, char* path, LPCSTR filter, LPCSTR defExt, LPCSTR title);  // 0x00411ea0 (filedialog.cpp) CFileDialog, path in / out
CString TrimSpacesBeforeExtension(CString name);  // 0x00411d90 (filedialog.cpp) "abc  .gen" -> "abc.gen" (spaces before the last dot)
void HandleKeyboard();        // 0x004121c0 (keyboard.cpp) the typed text of the keyboard-focus object  // 0x004ead0c (the DRM wrapper's, outside Creatures.exe's own code): exit(code) in the original source; this build calls an empty stub there
