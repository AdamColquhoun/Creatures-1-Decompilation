// ---- Overview (plain English) ----
// The "Vivarium" DDE server that lets outside programs drive the game with CAOS
// scripts (see ddeserver.h). The server is a global object, so it registers itself
// with Windows while the program is still starting up. Windows then calls
// DdeCallback for each DDE event: a program connects, disconnects, sends a script
// (POKE / EXECUTE) or asks for data (REQUEST). Each REQUEST is answered by the handler
// of the requested item, using the connection's own Macro.
// Creatures.exe (Creatures 1) DDE server (reconstruction): the "Vivarium" service. Declarations: src/ddeserver.h.
// Not source: the compiler-generated static construction / destruction of the globals below (0x0042ebe0..0x0042ecdf for
// the topics, compiler-generated 0x0042ed00 / 0x0042ed10 / 0x0042ed20 / 0x0042ed50 / 0x0042ed60 for the server).
#include <windows.h>
#include <ddeml.h>
#include <stdio.h>
#include "ddeserver.h"
#include "macro.h"
#include "creature.h"
#include "brain.h"
#include "mainframe.h"
#include "mapdata.h"
#include "object.h"
#include "entity.h"
#include "gallery.h"

// RE_HOOK(DdeServer::DdeServer, 0x0042edb0)
// RE_HOOK(DdeServer::~DdeServer, 0x0042eed0)
// RE_HOOK(DdeServer::DdeCallback, 0x0042ed70)
// RE_HOOK(DdeServer::Callback, 0x0042ef00)
// RE_HOOK(DdeServer::FindConversation, 0x0042f040)
// RE_HOOK(DdeServer::Connect, 0x0042f080)
// RE_HOOK(DdeServer::Disconnect, 0x0042f120)
// RE_HOOK(DdeServer::FindTopic, 0x0042f190)
// RE_HOOK(DdeServer::CreateStringHandle, 0x0042f1d0)
// RE_HOOK(DdeServer::QueryString, 0x0042f1f0)
// RE_HOOK(DdeServer::FreeStringHandle, 0x0042f220)
// RE_HOOK(DdeTopic::DdeTopic, 0x0042f240)
// RE_HOOK(DdeTopic::~DdeTopic, 0x0042f260)
// RE_HOOK(DdeTopic::Register, 0x0042f270)
// RE_HOOK(DdeTopic::MakeData, 0x0042f290)
// RE_HOOK(DdeTopic::RunMacro, 0x0042f2c0)
// RE_HOOK(DdeTopic::BrainActivity, 0x0042f370)
// RE_HOOK(DdeTopic::BrainWiring, 0x0042f3c0)
// RE_HOOK(DdeTopic::SysInfo, 0x0042f3d0)
// RE_HOOK(DdeConversation::DdeConversation, 0x0042f480)
// RE_HOOK(DdeConversation::~DdeConversation, 0x0042f530)
// RE_HOOK(DdeConversation::Poke, 0x0042f560)
// RE_HOOK(DdeConversation::Execute, 0x0042f590)
// RE_HOOK(DdeConversation::Request, 0x0042f5c0)

// The four request items and the server. The constructor of g_ddeServer registers
// them, which is why the topics are defined first.
DdeTopic g_macroTopic("Macro", &DdeTopic::RunMacro);                          // 0x0043e920
DdeTopic g_brainActivityTopic("BrainActivity", &DdeTopic::BrainActivity);    // 0x0043e9c8
DdeTopic g_brainWiringTopic("BrainWiring", &DdeTopic::BrainWiring);          // 0x0043e9d8
DdeTopic g_sysInfoTopic("SysInfo", &DdeTopic::SysInfo);                      // 0x0043e9b8
DdeServer g_ddeServer("Vivarium", &g_macroTopic, &g_brainActivityTopic, &g_brainWiringTopic, &g_sysInfoTopic,
                      NULL, NULL, NULL, NULL);                                // 0x0043e930

// The plain function Windows calls; passes every event on to the one global server.
// 0x0042ed70
HDDEDATA CALLBACK DdeServer::DdeCallback(UINT type, UINT format, HCONV hconv, HSZ hsz1, HSZ hsz2, HDDEDATA data,
                                         ULONG_PTR data1, ULONG_PTR data2)
{
    return g_ddeServer.Callback(type, format, hconv, hsz1, hsz2, data, data1, data2);
}

// Registers the service: collects the non-NULL items, starts DDE (DdeInitialize),
// announces the name "Vivarium" so clients can find it, and creates the items'
// string handles. Runs before WinMain because g_ddeServer is a global.
// 0x0042edb0
DdeServer::DdeServer(const char* name, DdeTopic* t1, DdeTopic* t2, DdeTopic* t3, DdeTopic* t4, DdeTopic* t5,
                     DdeTopic* t6, DdeTopic* t7, DdeTopic* t8)
{
    // m_topicCount starts at 0 because the server is a (zero-initialised) global
    if (t1 != NULL)
        m_topics[m_topicCount++] = t1;
    if (t2 != NULL)
        m_topics[m_topicCount++] = t2;
    if (t3 != NULL)
        m_topics[m_topicCount++] = t3;
    if (t4 != NULL)
        m_topics[m_topicCount++] = t4;
    if (t5 != NULL)
        m_topics[m_topicCount++] = t5;
    if (t6 != NULL)
        m_topics[m_topicCount++] = t6;
    if (t7 != NULL)
        m_topics[m_topicCount++] = t7;
    if (t8 != NULL)
        m_topics[m_topicCount++] = t8;
    m_conversationCount = 0;
    m_idInst = 0;
// 0x184000 = CBF_SKIP_UNREGISTRATIONS | CBF_SKIP_REGISTRATIONS | CBF_FAIL_ADVISES:
// a standard server that does not want to hear about other servers and refuses
// "advise" (hot link) requests.
    DdeInitialize(&m_idInst, (PFNCALLBACK)DdeCallback, 0x184000, 0);
    m_name = name;
    m_hsz = NULL;
    m_hsz = CreateStringHandle(name);
// DNS_FILTERON: only connections asking for our own service name reach us.
    DdeNameService(m_idInst, m_hsz, NULL, DNS_REGISTER | DNS_FILTERON);
    for (int i = 0; i < m_topicCount; i++)
        m_topics[i]->Register();
}

// Unregisters the service name and shuts DDE down (at program exit).
// REVIEW-QUIRK R-GE-22: globals are destroyed in reverse order, so this runs before
// the four DdeTopic destructors, which then free their string handles with a DDE
// instance that is already shut down (the calls just fail). Open conversations are
// not deleted either. Harmless at exit.
// 0x0042eed0
DdeServer::~DdeServer()
{
    DdeNameService(m_idInst, NULL, NULL, DNS_UNREGISTER);
    FreeStringHandle(m_hsz);
    DdeUninitialize(m_idInst);
}

// Handles one DDE event:
//   CONNECT: accept if fewer than 20 programs are connected and they asked for our
//            service (any topic name is accepted; it becomes the kit's name);
//   CONNECT_CONFIRM / DISCONNECT: create / delete the conversation;
//   REQUEST: answer with the handler of the requested item;
//   POKE: store a script; EXECUTE: store it and start it running in the world.
// Hot-link (advise) and error events are ignored.
// 0x0042ef00
HDDEDATA DdeServer::Callback(UINT type, UINT format, HCONV hconv, HSZ hsz1, HSZ hsz2, HDDEDATA data, ULONG_PTR data1,
                             ULONG_PTR data2)
{
    switch (type) {
    case XTYP_CONNECT:  // hsz1 the topic, hsz2 the service
        if (m_conversationCount < 20 && hsz2 == m_hsz)
            return (HDDEDATA)TRUE;
        return NULL;
    case XTYP_CONNECT_CONFIRM:
        Connect(hconv, hsz1);
        return NULL;
    case XTYP_DISCONNECT:
        Disconnect(hconv);
        return NULL;
    case XTYP_REQUEST:  // hsz2 the item
        return FindConversation(hconv)->Request(hsz2);
    // F14 (2026-12-20, xpvalidate NOTES.md): the hook names Poke / Execute are the other way round from the DDE
    // transactions. The original sends XTYP_POKE (0x4090) to 0x0042f590 (sets the script only: a later XTYP_REQUEST
    // runs it into a buffer) and XTYP_EXECUTE (0x4050) to 0x0042f560 (sets and starts it as a running macro):
    // 0x0042efda-0x0042efeb `call 0x42f560` for 0x4050, 0x0042eff8-0x0042f009 `call 0x42f590` for 0x4090.
    case XTYP_POKE:
        FindConversation(hconv)->Execute(data);
        return (HDDEDATA)DDE_FACK;
    case XTYP_EXECUTE:
        FindConversation(hconv)->Poke(data);
        return (HDDEDATA)DDE_FACK;
    case XTYP_ADVSTART:
    case XTYP_ADVREQ:
    case XTYP_ADVDATA:
    case XTYP_ERROR:
        return NULL;
    }
    return NULL;
}

// Finds the conversation of a DDE connection handle, NULL if unknown.
// 0x0042f040
DdeConversation* DdeServer::FindConversation(HCONV hconv)
{
    for (int i = 0; i < m_conversationCount; i++) {
        if (m_conversations[i]->m_hconv == hconv)
            return m_conversations[i];
    }
    return NULL;
}

// A program has connected: makes a conversation object and adds it to the list.
// (Room is guaranteed by the "fewer than 20" test at CONNECT time.)
// 0x0042f080
void DdeServer::Connect(HCONV hconv, HSZ topic)
{
    DdeConversation* conversation = new DdeConversation(hconv, topic);
    m_conversations[m_conversationCount] = conversation;
    m_conversationCount++;
}

// A program has disconnected: deletes its conversation and closes the gap in the list.
// 0x0042f120
void DdeServer::Disconnect(HCONV hconv)
{
    for (int i = 0; i < m_conversationCount; i++) {
        if (m_conversations[i]->m_hconv == hconv) {
            delete m_conversations[i];
            m_conversationCount--;
            // the shift reuses i, so only the first match is removed
            for (; i < m_conversationCount; i++)
                m_conversations[i] = m_conversations[i + 1];
        }
    }
}

// Finds the request item with this DDE string handle, NULL if there is none.
// 0x0042f190
DdeTopic* DdeServer::FindTopic(HSZ hsz)
{
    for (int i = 0; i < m_topicCount; i++) {
        if (m_topics[i]->m_hsz == hsz)
            return m_topics[i];
    }
    return NULL;
}

// DDE string helpers (Windows ANSI code page): create, read back, free.
// 0x0042f1d0
HSZ DdeServer::CreateStringHandle(const char* text)
{
    return DdeCreateStringHandle(m_idInst, text, CP_WINANSI);
}

// Copies the text of a DDE string handle into buffer.
// 0x0042f1f0
DWORD DdeServer::QueryString(HSZ hsz, char* buffer, DWORD size)
{
    return DdeQueryStringA(m_idInst, hsz, buffer, size, CP_WINANSI);
}

// Frees a DDE string handle.
// 0x0042f220
BOOL DdeServer::FreeStringHandle(HSZ hsz)
{
    return DdeFreeStringHandle(m_idInst, hsz);
}

// Remembers the item's name and handler; the string handle is made later by Register.
// 0x0042f240
DdeTopic::DdeTopic(const char* name, DdeHandler handler)
{
    m_name = name;
    m_handler = handler;
}

// Frees the item's DDE string handle.
// 0x0042f260
DdeTopic::~DdeTopic()
{
    g_ddeServer.FreeStringHandle(m_hsz);
}

// Creates the item's DDE string handle (called from the server's constructor).
// 0x0042f270
void DdeTopic::Register()
{
    m_hsz = NULL;
    m_hsz = g_ddeServer.CreateStringHandle(m_name);
}

// Wraps a reply in a DDE data block, marked as plain text (CF_TEXT) for this item.
// 0x0042f290
HDDEDATA DdeTopic::MakeData(BYTE* data, DWORD size)
{
    return DdeCreateDataHandle(g_ddeServer.m_idInst, data, size, 0, m_hsz, CF_TEXT, 0);
}

// "Macro" item: runs the conversation's stored script at once, all the way through,
// and replies with the text the script produced (in a 4 KB buffer). If running it
// throws, the player is warned and the reply is empty.
// 0x0042f2c0
HDDEDATA DdeTopic::RunMacro(Macro* macro)
{
    char* buffer = new char[0x1000];
    unsigned int size;
    try {
        size = macro->ExecuteToBuffer(buffer);
    } catch (...) {
        AfxMessageBox("An exception was encountered during a DDE (iMacro) command.\n You are advised to exit Creatures now and restart it.\n", MB_ICONEXCLAMATION, 0);
        size = 0;
    }
    HDDEDATA result = MakeData((BYTE*)buffer, size);
    delete[] buffer;
    return result;
}

// "BrainActivity" item: asks the brain of the script's target creature (TARG) for
// a text dump, with the script variables VAR0 and VAR1 as parameters (which part of
// the brain; used by the Science kit's brain views). Up to 9000 bytes.
// REVIEW-BUG R-GE-21: m_targ is not checked. If the stored script left TARG unset
// (NULL) or pointing at an object that is not a creature, m_brain is read from the
// wrong place and the game crashes.
// 0x0042f370
HDDEDATA DdeTopic::BrainActivity(Macro* macro)
{
    char text[0x2328];
    int length = ((Creature*)macro->m_targ)->m_brain->Query(text, macro->m_vars[0], macro->m_vars[1]);
    return MakeData((BYTE*)text, length);
}

// "BrainWiring" item: never implemented, always answers nothing.
// 0x0042f3c0
HDDEDATA DdeTopic::BrainWiring(Macro* macro)
{
    return NULL;
}

// "SysInfo" item: one line of 14 numbers separated by '|': objects, entities,
// creatures, scripts, running macros, image galleries, cached images, cached image
// bytes, rooms, climate, the selected creature's current action, its action boost,
// its target object (as a raw address), and the smoothed idle count (a CPU speed
// measure).
// REVIEW-BUG R-GE-20: g_pointer (the selected creature) is not checked. With no
// creature selected, the three creature fields read through a NULL pointer and the
// game crashes when a program asks for SysInfo.
// 0x0042f3d0
HDDEDATA DdeTopic::SysInfo(Macro* macro)
{
    // The call to FUN_00431710 at 0x42f3d5 is the compiler's __chkstk stack
    // probe, emitted because text[] is 0x1000 bytes. It is generated, so no
    // explicit call is written here.
    char text[0x1000];
    Creature* creature = (Creature*)g_pointer;

    // GetSize() inlines to a load of m_nSize (+8 of each array global):
    // g_objects 0x43aab8 -> 0x43aac0, g_entityList 0x43b068 -> 0x43b070,
    // g_creatures 0x43b088 -> 0x43b090, g_galleries 0x43c310 -> 0x43c318.
    // m_action (+0x833) is signed char (sign-extended in the binary);
    // m_actionBoost (+0x834) and m_target (+0x7e6) follow the packed layout.
    int length = sprintf(text, "%d|%d|%d|%d|%d|%d|%d|%d|%d|%d|%d|%d|%d|%d|",
                         g_objects.GetSize(),
                         g_entityList.GetSize(),
                         g_creatures.GetSize(),
                         g_scriptCount,
                         g_macroCount,
                         g_galleries.GetSize(),
                         g_cachedImages,
                         g_cachedBytes,
                         g_mapData->m_roomCount,
                         g_mapData->m_climate,
                         (int)(signed char)creature->m_action,
                         (int)(signed char)creature->m_actionBoost,
                         (int)(INT_PTR)creature->m_target,
                         g_idleAverage);
    return MakeData((BYTE*)text, length + 1);
}

// A program connected: remembers the handle and the topic name (the kit's name),
// marks that kit as open in the kit table, and gives it a fresh script runner.
// 0x0042f480
DdeConversation::DdeConversation(HCONV hconv, HSZ topic)
{
    m_hconv = hconv;
    m_name[0] = '\0';
    g_ddeServer.QueryString(topic, m_name, sizeof(m_name));
    g_mainFrame->SetAppletState(m_name, 1);
    m_macro = new Macro(FALSE);
}

// The program disconnected: ends the DDE conversation, marks the kit as closed and
// stops its script runner (Kill also frees it).
// 0x0042f530
DdeConversation::~DdeConversation()
{
    DdeDisconnect(m_hconv);
    if (m_name[0] != 0) {
        g_mainFrame->SetAppletState(m_name, 0);
    }
    m_macro->Kill();
}

// (Hooked as "Poke", but reached from XTYP_EXECUTE, see F14 above.) Stores the sent
// text as the script and starts it running as a normal world script.
// 0x0042f560
void DdeConversation::Poke(HDDEDATA data)
{
    char* text = (char*)DdeAccessData(data, NULL);
    m_macro->SetScript(text);
    m_macro->Start();
    DdeUnaccessData(data);
}

// (Hooked as "Execute", but reached from XTYP_POKE.) Stores the sent text as the
// script without running it; a later "Macro" request runs it and returns the reply.
// 0x0042f590
void DdeConversation::Execute(HDDEDATA data)
{
    char* text = (char*)DdeAccessData(data, NULL);
    m_macro->SetScript(text);
    DdeUnaccessData(data);
}

// Answers a request by calling the handler of the requested item.
// REVIEW-BUG R-GE-19: FindTopic returns NULL for an item name that is not one of the
// four, and the handler is then called through a NULL object. Any program that
// requests an unknown item crashes the game.
// 0x0042f5c0
HDDEDATA DdeConversation::Request(HSZ item)
{
    Macro* macro = m_macro;
    DdeTopic* topic = g_ddeServer.FindTopic(item);
    return (topic->*topic->m_handler)(macro);
}
