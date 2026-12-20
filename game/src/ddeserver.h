// ---- Overview (plain English) ----
// DDE (Dynamic Data Exchange) is an old Windows way for programs to talk to each
// other. The game registers itself as the DDE service "Vivarium". An external
// program (the kits, or any tool) connects to it and can then:
//   - send a CAOS script (the game's scripting language) to run in the world, or to
//     keep for later;
//   - request data: run the kept script and get its text reply ("Macro"), get a
//     dump of the target creature's brain ("BrainActivity"), or general statistics
//     ("SysInfo").
// Each connection gets its own Macro (script runner) that lives as long as the connection.
// Creatures.exe (Creatures 1) DDE server (reconstruction): the "Vivarium" service the applets talk to. Each applet's
// conversation owns a Macro: XTYP_EXECUTE sets and starts its script, XTYP_POKE only sets it (the members are named the
// other way round, Poke / Execute: see F14 in ddeserver.cpp), REQUEST on a topic item runs the
// topic's handler (Macro runs the script and returns its output, BrainActivity the brain of TARG, SysInfo a status
// line). Members are in src/ddeserver.cpp.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

class Macro;
class DdeTopic;
typedef HDDEDATA (DdeTopic::*DdeHandler)(Macro* macro);

// One request item the service answers (m_name is its text, e.g. "SysInfo"), with
// the member function that builds the answer.
class DdeTopic {  // 0xc bytes: a topic / request item of the service
public:
    const char* m_name;     // +0x0
    HSZ m_hsz;              // +0x4 (Register)
    DdeHandler m_handler;   // +0x8 answers XTYP_REQUEST

    DdeTopic(const char* name, DdeHandler handler);  // 0x0042f240
    ~DdeTopic();                                     // 0x0042f260 frees m_hsz
    void Register();                                 // 0x0042f270 m_hsz = g_ddeServer.CreateStringHandle(m_name)
    HDDEDATA MakeData(BYTE* data, DWORD size);       // 0x0042f290 a CF_TEXT data handle for this item
    HDDEDATA RunMacro(Macro* macro);                 // 0x0042f2c0 "Macro": the script's output
    HDDEDATA BrainActivity(Macro* macro);            // 0x0042f370 "BrainActivity": CBrain::Query of TARG
    HDDEDATA BrainWiring(Macro* macro);              // 0x0042f3c0 "BrainWiring": NULL
    HDDEDATA SysInfo(Macro* macro);                  // 0x0042f3d0 "SysInfo": 14 counters, '|'-separated
};

// One connected program. The topic name it connected with is taken as the kit's name.
class DdeConversation {  // 0x28 bytes: one applet connected to the service
public:
    HCONV m_hconv;     // +0x00
    Macro* m_macro;    // +0x04 its own (persistent) macro
    char m_name[0x20]; // +0x08 the topic name, which is the applet's name

    DdeConversation(HCONV hconv, HSZ topic);  // 0x0042f480 marks the applet open (SetAppletState(name, 1))
    ~DdeConversation();                       // 0x0042f530 disconnects, marks it closed, kills the macro
    void Poke(HDDEDATA data);                 // 0x0042f560 sets and starts the script
    void Execute(HDDEDATA data);              // 0x0042f590 sets the script
    HDDEDATA Request(HSZ item);               // 0x0042f5c0 the item's topic handler
};

// The DDE service itself: its name, its DDE instance, the request items and the open
// conversations (at most 20).
class DdeServer {  // 0x84 bytes (g_ddeServer)
public:
    const char* m_name;                         // +0x00 "Vivarium"
    HSZ m_hsz;                                  // +0x04
    DWORD m_idInst;                             // +0x08
    DdeTopic* m_topics[8];                      // +0x0c
    int m_topicCount;                           // +0x2c (zero-initialised global, not set by the constructor)
    DdeConversation* m_conversations[20];       // +0x30
    int m_conversationCount;                    // +0x80

    DdeServer(const char* name, DdeTopic* t1, DdeTopic* t2, DdeTopic* t3, DdeTopic* t4, DdeTopic* t5, DdeTopic* t6,
              DdeTopic* t7, DdeTopic* t8);      // 0x0042edb0 the non-NULL topics; DdeInitialize, DdeNameService
    ~DdeServer();                               // 0x0042eed0
    static HDDEDATA CALLBACK DdeCallback(UINT type, UINT format, HCONV hconv, HSZ hsz1, HSZ hsz2, HDDEDATA data,
                                         ULONG_PTR data1, ULONG_PTR data2);  // 0x0042ed70 -> g_ddeServer.Callback
    HDDEDATA Callback(UINT type, UINT format, HCONV hconv, HSZ hsz1, HSZ hsz2, HDDEDATA data, ULONG_PTR data1,
                      ULONG_PTR data2);         // 0x0042ef00
    DdeConversation* FindConversation(HCONV hconv);  // 0x0042f040
    void Connect(HCONV hconv, HSZ topic);           // 0x0042f080
    void Disconnect(HCONV hconv);                   // 0x0042f120
    DdeTopic* FindTopic(HSZ hsz);                   // 0x0042f190
    HSZ CreateStringHandle(const char* text);       // 0x0042f1d0 (CP_WINANSI)
    DWORD QueryString(HSZ hsz, char* buffer, DWORD size);  // 0x0042f1f0
    BOOL FreeStringHandle(HSZ hsz);                 // 0x0042f220
};

extern DdeTopic g_macroTopic;          // 0x0043e920 "Macro"
extern DdeServer g_ddeServer;          // 0x0043e930
extern DdeTopic g_sysInfoTopic;        // 0x0043e9b8 "SysInfo"
extern DdeTopic g_brainActivityTopic;  // 0x0043e9c8 "BrainActivity"
extern DdeTopic g_brainWiringTopic;    // 0x0043e9d8 "BrainWiring"

#ifdef _MSC_VER
VALIDATE_SIZE(DdeTopic, 0xc);
VALIDATE_SIZE(DdeConversation, 0x28);
VALIDATE_SIZE(DdeServer, 0x84);
VALIDATE_OFFSET(DdeServer, m_conversationCount, 0x80);
#endif
