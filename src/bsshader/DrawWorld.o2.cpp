// Functions of bsshader/DrawWorld in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdlib.h>
#include <windows.h>

// @f4 0x142b4c260
namespace ns_init_DrawWorld_decalBufferManager {
struct GlobalObject;
extern GlobalObject DrawWorld_decalBufferManager;
void BSDecalStructuredBufferManager_ctor(GlobalObject* object);
void atexit_DrawWorld_decalBufferManager();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_DrawWorld_decalBufferManager()
{
    BSDecalStructuredBufferManager_ctor(&DrawWorld_decalBufferManager);
    return atexit_atonexit(atexit_DrawWorld_decalBufferManager);
}
}   // namespace ns_init_DrawWorld_decalBufferManager

// @f4 0x142b4c410
namespace ns_init_DrawWorld_k1stPersonCameraLocation {
extern float NiPoint3_ZERO_2;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern float DrawWorld_k1stPersonCameraLocation;
extern float DrawWorld_k1stPersonCameraLocation_y;
extern float DrawWorld_k1stPersonCameraLocation_z;

void init_DrawWorld_k1stPersonCameraLocation()
{
    DrawWorld_k1stPersonCameraLocation = NiPoint3_ZERO_2;
    DrawWorld_k1stPersonCameraLocation_y = NiPoint3_ZERO_y;
    DrawWorld_k1stPersonCameraLocation_z = NiPoint3_ZERO_z;
}
}   // namespace ns_init_DrawWorld_k1stPersonCameraLocation

// @f4 0x142b4c450
namespace ns_init_DrawWorld_k1stPersonCullingGroup {
// DrawWorld::`dynamic initializer for 'k1stPersonCullingGroup''
// src: PC_PDB_2019 0x142b4c450

namespace DirectX
{
    struct __declspec(align(16)) XMFLOAT4A
    {
        float x;
        float y;
        float z;
        float w;
    };
}

struct CullingJob_SubGroup;
struct BSCuller;
struct BSCompoundFrustum;
struct NiCamera;

// Arena of culling records, page based.
struct BSTObjectArena  // src: PDB 1.10.155
{
    void* pHead;
    void** ppTail;
    void* pCurr;
    void* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

struct BSCullingGroup  // src: PDB 1.10.155
{
    DirectX::XMFLOAT4A pCullingPlanes[6];
    BSTObjectArena kP1SubGroupA;
    BSTObjectArena kNodeCuller;
    BSCuller* pCurN;
    BSTObjectArena kP1GeomCuller;
    BSCuller* pCurP1;
    BSTObjectArena kP2GeomCuller;
    BSCuller* pCurP2;
    BSCompoundFrustum* pCompoundFrustum;
    const NiCamera* pCamera;
    bool bUseExistingVis;
    bool bCallFadeNodeOnVisible;
    bool bIgnorePrecull;
};

extern "C" BSCullingGroup DrawWorld_k1stPersonCullingGroup;

extern "C" void DirectX_XMFLOAT4A_ctor(DirectX::XMFLOAT4A* planes);  // DirectX::XMFLOAT4A::XMFLOAT4A
extern "C" void atexit_atonexit(void(__cdecl* pfn)(void));    // atexit
extern "C" void atexit_DrawWorld_k1stPersonCullingGroup();                            // dynamic atexit destructor for the group

namespace DrawWorld
{
    void InitializerForK1stPersonCullingGroup()
    {
        BSCullingGroup& group = DrawWorld_k1stPersonCullingGroup;
        DirectX::XMFLOAT4A* pPlane = group.pCullingPlanes;

        for (int remaining = 5; remaining >= 0; --remaining)
        {
            DirectX_XMFLOAT4A_ctor(pPlane);
            ++pPlane;
        }

        // Every culling arena starts out empty with its tail pointing at its own head.
        group.kP1SubGroupA.ppTail = &group.kP1SubGroupA.pHead;
        group.kP1SubGroupA.pHead = nullptr;
        group.kP1SubGroupA.pCurr = nullptr;
        group.kP1SubGroupA.pAvail = nullptr;
        group.kP1SubGroupA.pCurrAddPos = nullptr;
        group.kP1SubGroupA.pCurrHeadPos = nullptr;
        group.kP1SubGroupA.Size = 0;
        group.kNodeCuller.ppTail = &group.kNodeCuller.pHead;
        group.kNodeCuller.pHead = nullptr;
        group.kNodeCuller.pCurr = nullptr;
        group.kNodeCuller.pAvail = nullptr;
        group.kNodeCuller.pCurrAddPos = nullptr;
        group.kNodeCuller.pCurrHeadPos = nullptr;
        group.kNodeCuller.Size = 0;
        group.pCurN = nullptr;
        group.kP1GeomCuller.pHead = nullptr;
        group.kP1GeomCuller.ppTail = &group.kP1GeomCuller.pHead;
        group.kP1GeomCuller.pCurr = nullptr;
        group.kP1GeomCuller.pAvail = nullptr;
        group.kP1GeomCuller.pCurrAddPos = nullptr;
        group.kP1GeomCuller.pCurrHeadPos = nullptr;
        group.kP1GeomCuller.Size = 0;
        group.pCurP1 = nullptr;
        group.kP2GeomCuller.pHead = nullptr;
        group.kP2GeomCuller.ppTail = &group.kP2GeomCuller.pHead;
        group.kP2GeomCuller.pCurr = nullptr;
        group.kP2GeomCuller.pAvail = nullptr;
        group.kP2GeomCuller.pCurrAddPos = nullptr;
        group.kP2GeomCuller.pCurrHeadPos = nullptr;
        group.kP2GeomCuller.Size = 0;
        group.pCurP2 = nullptr;
        group.pCompoundFrustum = nullptr;
        group.pCamera = nullptr;
        group.bUseExistingVis = false;
        group.bCallFadeNodeOnVisible = false;
        group.bIgnorePrecull = false;
        atexit_atonexit(atexit_DrawWorld_k1stPersonCullingGroup);
    }
}
}   // namespace ns_init_DrawWorld_k1stPersonCullingGroup

// @f4 0x142b4c570
namespace ns_init_DrawWorld_kAccumNonShadowA {
extern unsigned char DrawWorld_kAccumNonShadowA[];
extern unsigned char DrawWorld_kAccumNonShadowA_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_DrawWorld_kAccumNonShadowA();

void init_DrawWorld_kAccumNonShadowA()
{
    BSTArrayHeapAllocator_ctor(DrawWorld_kAccumNonShadowA);
    BSTArrayBase_ctor(DrawWorld_kAccumNonShadowA_iSize);
    atexit_atonexit(atexit_DrawWorld_kAccumNonShadowA);
}
}   // namespace ns_init_DrawWorld_kAccumNonShadowA

// @f4 0x142b4c5a0
namespace ns_init_DrawWorld_kAccumOneA {
extern unsigned char DrawWorld_kAccumOneA[];
extern unsigned char DrawWorld_kAccumOneA_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_DrawWorld_kAccumOneA();

void init_DrawWorld_kAccumOneA()
{
    BSTArrayHeapAllocator_ctor(DrawWorld_kAccumOneA);
    BSTArrayBase_ctor(DrawWorld_kAccumOneA_iSize);
    atexit_atonexit(atexit_DrawWorld_kAccumOneA);
}
}   // namespace ns_init_DrawWorld_kAccumOneA

// @f4 0x142b4c5d0
namespace ns_init_DrawWorld_kAccumTwoA {
extern unsigned char DrawWorld_kAccumTwoA[];
extern unsigned char DrawWorld_kAccumTwoA_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_DrawWorld_kAccumTwoA();

void init_DrawWorld_kAccumTwoA()
{
    BSTArrayHeapAllocator_ctor(DrawWorld_kAccumTwoA);
    BSTArrayBase_ctor(DrawWorld_kAccumTwoA_iSize);
    atexit_atonexit(atexit_DrawWorld_kAccumTwoA);
}
}   // namespace ns_init_DrawWorld_kAccumTwoA

// @f4 0x142b4c600
namespace ns_init_DrawWorld_kCullingGroup {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// DrawWorld::`dynamic initializer for 'k1stPersonCullingGroup''
// src: PC_PDB_2019 0x142b4c600

namespace DirectX
{
    struct __declspec(align(16)) XMFLOAT4A
    {
        float x;
        float y;
        float z;
        float w;
    };
}

struct CullingJob_SubGroup;
struct BSCuller;
struct BSCompoundFrustum;
struct NiCamera;

// Arena of culling records, page based.
struct BSTObjectArena  // src: PDB 1.10.155
{
    void* pHead;
    void** ppTail;
    void* pCurr;
    void* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

struct BSCullingGroup  // src: PDB 1.10.155
{
    DirectX::XMFLOAT4A pCullingPlanes[6];
    BSTObjectArena kP1SubGroupA;
    BSTObjectArena kNodeCuller;
    BSCuller* pCurN;
    BSTObjectArena kP1GeomCuller;
    BSCuller* pCurP1;
    BSTObjectArena kP2GeomCuller;
    BSCuller* pCurP2;
    BSCompoundFrustum* pCompoundFrustum;
    const NiCamera* pCamera;
    bool bUseExistingVis;
    bool bCallFadeNodeOnVisible;
    bool bIgnorePrecull;
};

extern "C" BSCullingGroup DrawWorld_kCullingGroup;

extern "C" void DirectX_XMFLOAT4A_ctor(DirectX::XMFLOAT4A* planes);  // DirectX::XMFLOAT4A::XMFLOAT4A
extern "C" void atexit_atonexit(void(__cdecl* pfn)(void));    // atexit
extern "C" void atexit_DrawWorld_kCullingGroup();                            // dynamic atexit destructor for the group

namespace DrawWorld
{
    void init_DrawWorld_kCullingGroup()
    {
        BSCullingGroup& group = DrawWorld_kCullingGroup;
        DirectX::XMFLOAT4A* pPlane = group.pCullingPlanes;

        for (int remaining = 5; remaining >= 0; --remaining)
        {
            DirectX_XMFLOAT4A_ctor(pPlane);
            ++pPlane;
        }

        // Every culling arena starts out empty with its tail pointing at its own head.
        group.kP1SubGroupA.ppTail = &group.kP1SubGroupA.pHead;
        group.kP1SubGroupA.pHead = nullptr;
        group.kP1SubGroupA.pCurr = nullptr;
        group.kP1SubGroupA.pAvail = nullptr;
        group.kP1SubGroupA.pCurrAddPos = nullptr;
        group.kP1SubGroupA.pCurrHeadPos = nullptr;
        group.kP1SubGroupA.Size = 0;
        group.kNodeCuller.ppTail = &group.kNodeCuller.pHead;
        group.kNodeCuller.pHead = nullptr;
        group.kNodeCuller.pCurr = nullptr;
        group.kNodeCuller.pAvail = nullptr;
        group.kNodeCuller.pCurrAddPos = nullptr;
        group.kNodeCuller.pCurrHeadPos = nullptr;
        group.kNodeCuller.Size = 0;
        group.pCurN = nullptr;
        group.kP1GeomCuller.pHead = nullptr;
        group.kP1GeomCuller.ppTail = &group.kP1GeomCuller.pHead;
        group.kP1GeomCuller.pCurr = nullptr;
        group.kP1GeomCuller.pAvail = nullptr;
        group.kP1GeomCuller.pCurrAddPos = nullptr;
        group.kP1GeomCuller.pCurrHeadPos = nullptr;
        group.kP1GeomCuller.Size = 0;
        group.pCurP1 = nullptr;
        group.kP2GeomCuller.pHead = nullptr;
        group.kP2GeomCuller.ppTail = &group.kP2GeomCuller.pHead;
        group.kP2GeomCuller.pCurr = nullptr;
        group.kP2GeomCuller.pAvail = nullptr;
        group.kP2GeomCuller.pCurrAddPos = nullptr;
        group.kP2GeomCuller.pCurrHeadPos = nullptr;
        group.kP2GeomCuller.Size = 0;
        group.pCurP2 = nullptr;
        group.pCompoundFrustum = nullptr;
        group.pCamera = nullptr;
        group.bUseExistingVis = false;
        group.bCallFadeNodeOnVisible = false;
        group.bIgnorePrecull = false;
        atexit_atonexit(atexit_DrawWorld_kCullingGroup);
    }
}
}   // namespace ns_init_DrawWorld_kCullingGroup

// @f4 0x142b4c720
namespace ns_init_DrawWorld_kNonShadowCullingGroup {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// DrawWorld::`dynamic initializer for 'k1stPersonCullingGroup''
// src: PC_PDB_2019 0x142b4c720

namespace DirectX
{
    struct __declspec(align(16)) XMFLOAT4A
    {
        float x;
        float y;
        float z;
        float w;
    };
}

struct CullingJob_SubGroup;
struct BSCuller;
struct BSCompoundFrustum;
struct NiCamera;

// Arena of culling records, page based.
struct BSTObjectArena  // src: PDB 1.10.155
{
    void* pHead;
    void** ppTail;
    void* pCurr;
    void* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

struct BSCullingGroup  // src: PDB 1.10.155
{
    DirectX::XMFLOAT4A pCullingPlanes[6];
    BSTObjectArena kP1SubGroupA;
    BSTObjectArena kNodeCuller;
    BSCuller* pCurN;
    BSTObjectArena kP1GeomCuller;
    BSCuller* pCurP1;
    BSTObjectArena kP2GeomCuller;
    BSCuller* pCurP2;
    BSCompoundFrustum* pCompoundFrustum;
    const NiCamera* pCamera;
    bool bUseExistingVis;
    bool bCallFadeNodeOnVisible;
    bool bIgnorePrecull;
};

extern "C" BSCullingGroup DrawWorld_kNonShadowCullingGroup;

extern "C" void DirectX_XMFLOAT4A_ctor(DirectX::XMFLOAT4A* planes);  // DirectX::XMFLOAT4A::XMFLOAT4A
extern "C" void atexit_atonexit(void(__cdecl* pfn)(void));    // atexit
extern "C" void atexit_DrawWorld_kNonShadowCullingGroup();                            // dynamic atexit destructor for the group

namespace DrawWorld
{
    void init_DrawWorld_kNonShadowCullingGroup()
    {
        BSCullingGroup& group = DrawWorld_kNonShadowCullingGroup;
        DirectX::XMFLOAT4A* pPlane = group.pCullingPlanes;

        for (int remaining = 5; remaining >= 0; --remaining)
        {
            DirectX_XMFLOAT4A_ctor(pPlane);
            ++pPlane;
        }

        // Every culling arena starts out empty with its tail pointing at its own head.
        group.kP1SubGroupA.ppTail = &group.kP1SubGroupA.pHead;
        group.kP1SubGroupA.pHead = nullptr;
        group.kP1SubGroupA.pCurr = nullptr;
        group.kP1SubGroupA.pAvail = nullptr;
        group.kP1SubGroupA.pCurrAddPos = nullptr;
        group.kP1SubGroupA.pCurrHeadPos = nullptr;
        group.kP1SubGroupA.Size = 0;
        group.kNodeCuller.ppTail = &group.kNodeCuller.pHead;
        group.kNodeCuller.pHead = nullptr;
        group.kNodeCuller.pCurr = nullptr;
        group.kNodeCuller.pAvail = nullptr;
        group.kNodeCuller.pCurrAddPos = nullptr;
        group.kNodeCuller.pCurrHeadPos = nullptr;
        group.kNodeCuller.Size = 0;
        group.pCurN = nullptr;
        group.kP1GeomCuller.pHead = nullptr;
        group.kP1GeomCuller.ppTail = &group.kP1GeomCuller.pHead;
        group.kP1GeomCuller.pCurr = nullptr;
        group.kP1GeomCuller.pAvail = nullptr;
        group.kP1GeomCuller.pCurrAddPos = nullptr;
        group.kP1GeomCuller.pCurrHeadPos = nullptr;
        group.kP1GeomCuller.Size = 0;
        group.pCurP1 = nullptr;
        group.kP2GeomCuller.pHead = nullptr;
        group.kP2GeomCuller.ppTail = &group.kP2GeomCuller.pHead;
        group.kP2GeomCuller.pCurr = nullptr;
        group.kP2GeomCuller.pAvail = nullptr;
        group.kP2GeomCuller.pCurrAddPos = nullptr;
        group.kP2GeomCuller.pCurrHeadPos = nullptr;
        group.kP2GeomCuller.Size = 0;
        group.pCurP2 = nullptr;
        group.pCompoundFrustum = nullptr;
        group.pCamera = nullptr;
        group.bUseExistingVis = false;
        group.bCallFadeNodeOnVisible = false;
        group.bIgnorePrecull = false;
        atexit_atonexit(atexit_DrawWorld_kNonShadowCullingGroup);
    }
}
}   // namespace ns_init_DrawWorld_kNonShadowCullingGroup

// @f4 0x142b4c840
namespace ns_init_DrawWorld_kRoomAndPortalGroups {
extern unsigned char DrawWorld_kRoomAndPortalGroups[];
extern unsigned char DrawWorld_kRoomAndPortalGroups_iSize[];
void BSTArrayBase_ctor(void*);
void BSTAlignedHeapArrayAllocatorBase_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_DrawWorld_kRoomAndPortalGroups();

void init_DrawWorld_kRoomAndPortalGroups()
{
    BSTAlignedHeapArrayAllocatorBase_ctor(DrawWorld_kRoomAndPortalGroups);
    BSTArrayBase_ctor(DrawWorld_kRoomAndPortalGroups_iSize);
    atexit_atonexit(atexit_DrawWorld_kRoomAndPortalGroups);
}
}   // namespace ns_init_DrawWorld_kRoomAndPortalGroups

// @f4 0x142b4c870
namespace ns_init_DrawWorld_kUmbraCullingGroup {
// DrawWorld::`dynamic initializer for 'k1stPersonCullingGroup''
// src: PC_PDB_2019 0x142b4c450

namespace DirectX
{
    struct __declspec(align(16)) XMFLOAT4A
    {
        float x;
        float y;
        float z;
        float w;
    };
}

struct CullingJob_SubGroup;
struct BSCuller;
struct BSCompoundFrustum;
struct NiCamera;

// Arena of culling records, page based.
struct BSTObjectArena  // src: PDB 1.10.155
{
    void* pHead;
    void** ppTail;
    void* pCurr;
    void* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

struct BSCullingGroup  // src: PDB 1.10.155
{
    DirectX::XMFLOAT4A pCullingPlanes[6];
    BSTObjectArena kP1SubGroupA;
    BSTObjectArena kNodeCuller;
    BSCuller* pCurN;
    BSTObjectArena kP1GeomCuller;
    BSCuller* pCurP1;
    BSTObjectArena kP2GeomCuller;
    BSCuller* pCurP2;
    BSCompoundFrustum* pCompoundFrustum;
    const NiCamera* pCamera;
    bool bUseExistingVis;
    bool bCallFadeNodeOnVisible;
    bool bIgnorePrecull;
};

extern "C" BSCullingGroup DrawWorld_kUmbraCullingGroup;

extern "C" void DirectX_XMFLOAT4A_ctor(DirectX::XMFLOAT4A* planes);  // DirectX::XMFLOAT4A::XMFLOAT4A
extern "C" void atexit_atonexit(void(__cdecl* pfn)(void));    // atexit
extern "C" void atexit_DrawWorld_kUmbraCullingGroup();                            // dynamic atexit destructor for the group

namespace DrawWorld
{
    void init_DrawWorld_kUmbraCullingGroup()
    {
        BSCullingGroup& group = DrawWorld_kUmbraCullingGroup;
        DirectX::XMFLOAT4A* pPlane = group.pCullingPlanes;

        for (int remaining = 5; 0 <= remaining; --remaining)
        {
            DirectX_XMFLOAT4A_ctor(pPlane);
            ++pPlane;
        }

        // Every culling arena starts out empty with its tail pointing at its own head.
        group.kP1SubGroupA.ppTail = &group.kP1SubGroupA.pHead;
        group.kP1SubGroupA.pHead = nullptr;
        group.kP1SubGroupA.pCurr = nullptr;
        group.kP1SubGroupA.pAvail = nullptr;
        group.kP1SubGroupA.pCurrAddPos = nullptr;
        group.kP1SubGroupA.pCurrHeadPos = nullptr;
        group.kP1SubGroupA.Size = 0;
        group.kNodeCuller.ppTail = &group.kNodeCuller.pHead;
        group.kNodeCuller.pHead = nullptr;
        group.kNodeCuller.pCurr = nullptr;
        group.kNodeCuller.pAvail = nullptr;
        group.kNodeCuller.pCurrAddPos = nullptr;
        group.kNodeCuller.pCurrHeadPos = nullptr;
        group.kNodeCuller.Size = 0;
        group.pCurN = nullptr;
        group.kP1GeomCuller.pHead = nullptr;
        group.kP1GeomCuller.ppTail = &group.kP1GeomCuller.pHead;
        group.kP1GeomCuller.pCurr = nullptr;
        group.kP1GeomCuller.pAvail = nullptr;
        group.kP1GeomCuller.pCurrAddPos = nullptr;
        group.kP1GeomCuller.pCurrHeadPos = nullptr;
        group.kP1GeomCuller.Size = 0;
        group.pCurP1 = nullptr;
        group.kP2GeomCuller.pHead = nullptr;
        (&group.kP2GeomCuller.ppTail)[0] = &group.kP2GeomCuller.pHead;
        (&group.kP2GeomCuller.pCurr)[0] = nullptr;
        group.kP2GeomCuller.pAvail = nullptr;
        group.kP2GeomCuller.pCurrAddPos = nullptr;
        group.kP2GeomCuller.pCurrHeadPos = nullptr;
        group.kP2GeomCuller.Size = 0;
        group.pCurP2 = nullptr;
        group.pCompoundFrustum = nullptr;
        group.pCamera = nullptr;
        group.bUseExistingVis = false;
        group.bCallFadeNodeOnVisible = false;
        group.bIgnorePrecull = false;
        atexit_atonexit(atexit_DrawWorld_kUmbraCullingGroup);
    }
}
}   // namespace ns_init_DrawWorld_kUmbraCullingGroup

// @f4 0x142b4c990
namespace ns_init_DrawWorld_sp1stPersonCamera {
void atexit_atonexit(void (*)());
void atexit_DrawWorld_sp1stPersonCamera();

void init_DrawWorld_sp1stPersonCamera()
{
    atexit_atonexit(atexit_DrawWorld_sp1stPersonCamera);
}
}   // namespace ns_init_DrawWorld_sp1stPersonCamera

// @f4 0x142b4c9a0
namespace ns_init_DrawWorld_spCombatDebugAccum {
void atexit_atonexit(void (*)());
void atexit_DrawWorld_spCombatDebugAccum();

void init_DrawWorld_spCombatDebugAccum()
{
    atexit_atonexit(atexit_DrawWorld_spCombatDebugAccum);
}
}   // namespace ns_init_DrawWorld_spCombatDebugAccum

// @f4 0x142b4c9b0
namespace ns_init_DrawWorld_spDraw1stPersonAccum {
void atexit_atonexit(void (*)());
void atexit_DrawWorld_spDraw1stPersonAccum();

void init_DrawWorld_spDraw1stPersonAccum()
{
    atexit_atonexit(atexit_DrawWorld_spDraw1stPersonAccum);
}
}   // namespace ns_init_DrawWorld_spDraw1stPersonAccum

// @f4 0x142b4c9c0
namespace ns_init_DrawWorld_spDrawWorldAccum {
void atexit_atonexit(void (*)());
void atexit_DrawWorld_spDrawWorldAccum();

void init_DrawWorld_spDrawWorldAccum()
{
    atexit_atonexit(atexit_DrawWorld_spDrawWorldAccum);
}
}   // namespace ns_init_DrawWorld_spDrawWorldAccum

// @f4 0x142b4c9d0
namespace ns_init_DrawWorld_spLookAtDebugAccum {
void atexit_atonexit(void (*)());
void atexit_DrawWorld_spLookAtDebugAccum();

void init_DrawWorld_spLookAtDebugAccum()
{
    atexit_atonexit(atexit_DrawWorld_spLookAtDebugAccum);
}
}   // namespace ns_init_DrawWorld_spLookAtDebugAccum

// @f4 0x142b4c9e0
namespace ns_init_DrawWorld_spPathingDebugAccum {
void atexit_atonexit(void (*)());
void atexit_DrawWorld_spPathingDebugAccum();

void init_DrawWorld_spPathingDebugAccum()
{
    atexit_atonexit(atexit_DrawWorld_spPathingDebugAccum);
}
}   // namespace ns_init_DrawWorld_spPathingDebugAccum

// @f4 0x142b4c9f0
namespace ns_init_DrawWorld_spScreenSplatterAccum {
void atexit_atonexit(void (*)());
void atexit_DrawWorld_spScreenSplatterAccum();

void init_DrawWorld_spScreenSplatterAccum()
{
    atexit_atonexit(atexit_DrawWorld_spScreenSplatterAccum);
}
}   // namespace ns_init_DrawWorld_spScreenSplatterAccum

// @f4 0x142b4ca00
namespace ns_init_DrawWorld_spUnitBox {
void atexit_atonexit(void (*)());
void atexit_DrawWorld_spUnitBox();

void init_DrawWorld_spUnitBox()
{
    atexit_atonexit(atexit_DrawWorld_spUnitBox);
}
}   // namespace ns_init_DrawWorld_spUnitBox
