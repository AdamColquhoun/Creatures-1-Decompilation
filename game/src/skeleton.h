// ---- Overview (plain English) ----
// Declaration of Skeleton, the "puppet" half of a creature: a body sprite plus six chains of limb sprites that are
// posed and animated together, walking by keeping one foot planted on the floor. Creature (creature.h) derives from
// it and adds the brain, biochemistry and behaviour. A pose is a 15-character string of digits, one per joint:
//   [0] direction (0 facing away, 1 facing the viewer, 2 right, 3 left), [1] head, [2] body, [3..5] left leg
//   (thigh, shin, foot), [6..8] right leg, [9..10] left arm, [11..12] right arm, [13..14] tail;
// each limb digit is the segment's tilt angle (0..3, or 4 / 5 for "turned to face the viewer / away").
// 'X' means "leave this joint alone"; in a target pose '?' / '!' mean "towards / away from the target object".
// The header also declares the palette classes (implemented in palette.cpp) and the file-path helpers used to find
// a creature's sprite and attachment files.
// Creatures.exe (Creatures 1) skeleton (reconstruction): the Object base of Creature. A Body and six chains of Limbs
// (head, left leg, right leg, left arm, right arm, tail), posed by 15-digit pose strings (direction, head, body, then
// the limb parts; 'X' leaves a digit alone) and animated by strings of two-digit pose numbers ('R' repeats). The down
// foot is at (m_footX, m_footY); the parts are arranged from it. Members are in src/skeleton.cpp; the DECLARE_SERIAL
// members are written out. Stage A (class 30): construction, the pose and animation strings, moving, the target and
// the inline virtuals; stage B: Serialize and the geometry (UpdateGeometry, ChangeFoot, KeepInLimits,
// ApproachTargetPose); stage C: building from the genome and the attachment files.
#pragma once
#include "object.h"

class Body;  // src/body.h
class Limb;  // src/limb.h
struct BodyData;  // src/body.h
struct LimbData;  // src/limb.h
class CGenome;    // src/genome.h

#pragma pack(push, 1)
// Plain English: a posable, walking puppet made of a body and limb chains (see skeleton.cpp).
class Skeleton : public Object {  // 0x7f7 bytes, vtable 0x004345f8, CRuntimeClass 0x0043a470
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();        // 0x0042c400
    static const CRuntimeClass classSkeleton;        // 0x0043a470 (its _GetBaseClass, 0x0042c470, returns RUNTIME_CLASS(Object))
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, 0x0042c4a0

    DWORD m_moniker;           // +0x048 the genome moniker (file names)
        // m_value4c / m_value50: the monikers of the two parents, from the genus gene (shown as hex in the kits)
    int m_value4c;             // +0x04c
    int m_value50;             // +0x050
    Body* m_body;              // +0x054
    Limb* m_limbs[6];          // +0x058 chains: head, left leg, right leg, left arm, right arm, tail
    BYTE m_direction;          // +0x070 0..3, the view of every part
    BYTE m_foot;               // +0x071 the down foot: 0 left, 1 right
    int m_footX;               // +0x072 where the down foot is
    int m_footY;               // +0x076
        // the creature's normal drawing plane (chosen at random by ChooseFreePlane); restored after being carried
    int m_value7a;             // +0x07a 100 after Init
    char m_pose[16];           // +0x07e the current pose (15 digits)
    char m_targetPose[16];     // +0x08e the pose it moves towards ('X' any digit; '?' / '!' towards / away from m_target)
    char m_animation[32];      // +0x09e two-digit pose numbers, 'R' repeats
    char* m_animCursor;        // +0x0be the next pose number of m_animation
    int m_limbEndX[6];         // +0x0c2 the free end of each limb chain
    int m_limbEndY[6];         // +0x0da
    RECT m_rect;               // +0x0f2 the bounding rectangle of all parts
    RECT m_oldRect;            // +0x102 before the last change (redraws)
        // set when KeepInLimits had to push the skeleton back inside its room; Creature reads and clears it
    BYTE m_atLimit;            // +0x112
        // m_expression: facial expression shown when the head faces the viewer (0 neutral); m_eyesOpen: 0 = closed
    BYTE m_expression;         // +0x113
    BYTE m_eyesOpen;           // +0x114
        // non-zero while the creature is asleep (set by Creature)
    BYTE m_value115;           // +0x115
    char m_poses[100][16];     // +0x116 the pose strings by number
    char m_gaits[8][18];       // +0x756 walking animations
    Object* m_target;          // +0x7e6 what it reaches for / looks at
    int m_targetX;             // +0x7ea its centre (UpdateTargetPosition)
    int m_targetY;             // +0x7ee
        // which part of a compound target object to aim at
    int m_targetPart;          // +0x7f2
    BYTE m_poseSteps;          // +0x7f6 digits changed by ApproachTargetPose

    Skeleton();                // 0x0042c4b0
    Skeleton(DWORD moniker);   // 0x0042c540
    virtual ~Skeleton();       // 0x0042c5b0 (scalar deleting destructor 0x0042c520, vtable +0x04)
    virtual void Serialize(CArchive& ar);                  // 0x0042c7a0, vtable +0x08 (stage B)
    virtual BOOL References(Object* object);               // +0x48 0x0042eb50
    virtual void ForgetReferences(Object* object);         // +0x4c 0x0042eba0
    virtual void MoveBy(int dx, int dy);                   // +0x50 0x0042d980
    virtual void MoveTo(int x, int y);                     // +0x54 0x0042d950 the down foot to (x, y)
    virtual void MoveByAndRedraw(int dx, int dy);          // +0x58 0x0042dbb0
    virtual void MoveToAndRedraw(int x, int y);            // +0x5c 0x0042dae0
    virtual void GetRect(RECT* rect);                      // +0x68 0x004226b0
    virtual int GetPlane();                                // +0x6c 0x004226e0 the body's plane
    virtual int GetX();                                    // +0x78 0x004226f0
    virtual int GetY();                                    // +0x7c 0x00422700
    virtual int GetWidth();                                // +0x80 0x00422690
    virtual int GetHeight();                               // +0x84 0x004226a0
    virtual char* SetAnimation(char* text, int part);      // +0x88 0x0042d740 "[digits]": returns the text after "] "
    virtual BOOL IsAnimationDone(int part);                // +0x8c 0x0042d790
    virtual BOOL SetPose(BYTE pose, int part);             // +0x90 0x0042d7a0 aims at pose string `pose`
    void Init();                         // 0x0042c610
    void UpdateGeometry();               // 0x0042ce10 places the parts from the down foot (stage B)
    void ChangeFoot();                   // 0x0042d0f0 (stage B)
    void KeepInLimits();                 // 0x0042d150 (stage B)
    void SetLimbPlanes();                // 0x0042d1d0 the limbs' planes around the body's, by direction
    void Arrange();                      // 0x0042d220 UpdateGeometry, ChangeFoot, KeepInLimits
    void ApplyPose(char* pose);          // 0x0042d240
    void ApproachTargetPose();           // 0x0042d2e0 one step of every digit towards m_targetPose (stage B)
    BOOL SetTargetPose(char* pose);      // 0x0042d590 TRUE when it is already the target and reached
    BOOL IsPoseReached();                // 0x0042d600
    void Animate();                      // 0x0042d630 one step, then the next pose of the animation
    void StartAnimation(char* text);     // 0x0042d6c0
    virtual int ReachForTarget(BOOL headDown);  // +0xb0 0x0042d7d0 (introduced by Skeleton; Creature overrides it) -1: no target below its feet; 1: carrying it; else SetTargetPose's
    void RedrawChanged();                // 0x0042d8e0 redraws the union of m_rect and m_oldRect
    void SetTarget(Object* target);      // 0x0042dc10
    void UpdateTargetPosition();         // 0x0042dc30
    int ChooseFreePlane();               // 0x0042dfd0 a random plane 1000..3000 clear of the other creatures'
    void DestroyParts();                 // 0x0042ead0 deletes the limbs (each chain from its end), the body; releases the gallery
    void DeleteSpriteFile();             // 0x0042eb80 (stage B)
    // stage C: the attachment files (static, cdecl)
    static DWORD FindPartFile(int part, int genus, int sex, int age, int breed, const char* ext, int dir);  // 0x0042dca0
    static BodyData* LoadBodyData(int part, int genus, int sex, int age, int breed);  // 0x0042ddc0 (into s_bodyData)
    static LimbData* LoadLimbData(int part, int genus, int sex, int age, int breed);  // 0x0042dec0 (into s_limbData)
    // stage C2: builds the creature from its genome (genus, appearance and pigment genes): writes its own tinted
    // sprite file, then makes the body and the limbs
    void BuildFromGenome(CGenome* genome, int age);  // 0x0042e060
};
#pragma pack(pop)
// Pose-string layout tables: chain i owns g_limbPoseCounts[i] digits starting at g_limbPoseOffsets[i].
extern const signed char g_limbPlaneOffsets[4][6];  // 0x0043a498 by direction: the first limb's plane offset from the body's (the sign steps the rest)
extern const int g_limbPoseCounts[6];               // 0x0043a4b0 pose digits of each chain
extern const int g_limbPoseOffsets[6];              // 0x0043a4c8 where they start in a pose string
char* MakeFilePath(DWORD moniker, const char* ext, int dir, BOOL flag);  // 0x00411b30 (filepaths.cpp): g_filePath = the
                                                                       // directory `dir` (SFCApp::CopyPath) + "####." + ext
BOOL IsFileLocal(DWORD moniker, const char* ext, int dir, BOOL flag);   // 0x00411a10 (filepaths.cpp): TRUE if the file
                                                                       // opens in directory `dir` (only probed when flag)
extern char g_localFileName[];  // 0x00439180 "####.SPR": IsFileLocal's file name (moniker bytes, '.', extension)
extern char g_fileName[];       // 0x00439190 "####.SPR": MakeFilePath's
extern char g_filePath[128];    // 0x0043bf10 MakeFilePath's result
extern char g_localFilePath[128];  // 0x0043bf90 IsFileLocal's path (only the directory when it returns TRUE)
extern char g_localTestPath[260];  // 0x0043c010 IsFileLocal's probe
extern char g_locatedPath[128];    // 0x0043c130 LocateFile's result (data audit D14: 0x80 bytes)
// --- palettes (palette.cpp): the 236 game colours, per-norn tint tables and the Windows palette ---
struct TintPalette {  // 0x0043b0c0 the RGB triples of the game palette's colors 10..245 (src/palette.cpp)
    BYTE rgb[236][3];
#ifdef _MSC_VER  // data audit D10: the static objects' initialisers call it (0x004016d0 ..: `mov ecx, 0x43b0c0; jmp 0x4200f0`)
    TintPalette();                               // 0x004200f0 (empty: `mov eax, ecx; ret`)
#endif
    BOOL Load(LPCSTR name);                      // 0x00420100 colors 10..245 of a palette file (from offset 0x1e, each byte << 2)
    int FindNearest(int red, int green, int blue);  // 0x004201e0 the index (0..235) of the nearest color
    // 0x00420250: table[s * 64 + i] = c_s + i * (c_(s+1) - c_s) / 64 for the four segments (this is not used)
    void MakeRamp(BYTE* table, int c0, int c1, int c2, int c3, int c4);
    // 0x00420340: table = the palette remapped by the tints, the rotation and the swap
    void MakeTintTable(BYTE* table, BYTE red, BYTE green, BYTE blue, BYTE rotation, BYTE swap);
};
extern TintPalette g_tintPalette;  // 0x0043b0c0
extern TintPalette g_palette0043a7f0;  // 0x0043a7f0 (the other palette tables, not identified yet)
extern TintPalette g_palette0043ada0;  // 0x0043ada0
extern TintPalette g_palette0043aad8;  // 0x0043aad8
extern int g_tintTables;  // 0x00439af8 MakeTintTable counts its tables
struct LogPalette {  // a LOGPALETTE with 256 entries (0x404 bytes, on the stack in GamePalette::Create)
    WORD palVersion;
    WORD palNumEntries;
    PALETTEENTRY entries[256];
    LogPalette();  // 0x00420620 the system's 20 static colors at both ends, PC_NOCOLLAPSE between
};
struct GamePalette {  // 0x0043aacc the Windows palette
    HPALETTE m_palette;
#ifdef _MSC_VER  // data audit D10: g_gamePalette's initialiser 0x00401750 calls it and registers 0x00401780 (the destructor)
    GamePalette();                               // 0x004206f0 (empty: `mov eax, ecx; ret`)
    ~GamePalette();                              // 0x00420700 DeleteObject(m_palette)
#endif
    BOOL Create(const TintPalette* colors);  // 0x00420710 CreatePalette from the colors (10..245)
};
extern GamePalette g_gamePalette;  // 0x0043aacc
char* LocateFile(const char* path, BOOL quiet);                         // 0x00411bc0 (filepaths.cpp): the path where the
                                                                       // file was found, else on the CD ("CD Drive"), else NULL
VALIDATE_OFFSET(Skeleton, m_moniker, 0x48);
VALIDATE_OFFSET(Skeleton, m_limbs, 0x58);
VALIDATE_OFFSET(Skeleton, m_footX, 0x72);
VALIDATE_OFFSET(Skeleton, m_pose, 0x7e);
VALIDATE_OFFSET(Skeleton, m_animCursor, 0xbe);
VALIDATE_OFFSET(Skeleton, m_rect, 0xf2);
VALIDATE_OFFSET(Skeleton, m_poses, 0x116);
VALIDATE_OFFSET(Skeleton, m_gaits, 0x756);
VALIDATE_OFFSET(Skeleton, m_target, 0x7e6);
VALIDATE_OFFSET(Skeleton, m_poseSteps, 0x7f6);
VALIDATE_SIZE(Skeleton, 0x7f7);
