// Functions of gamebryo/corelibs/nicollision/NiCollisionSDM in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x141bdfa50  gamebryo/corelibs/nicollision/NiCollisionSDM.cpp:20
extern int siCounter_NiCollisionSDM;

void NiCollisionSDM_Init();
void NiCollisionSDM_Shutdown();
void NiStaticDataManager_AddLibrary(void (*init)(), void (*shutdown)());

// src: reasoned; registers the init and shutdown functions on the first use (a reference-counted static setup). Name unknown.
void* NiCollisionSDM_ctor(void* object)
{
    if (siCounter_NiCollisionSDM++ == 0) {
        NiStaticDataManager_AddLibrary(NiCollisionSDM_Init, NiCollisionSDM_Shutdown);
    }
    return object;
}

// @f4 0x141bdfa90  gamebryo/corelibs/nicollision/NiCollisionSDM.cpp:28
namespace ns_NiCollisionSDM_Init {
// These routines are registered by address. Their call signatures belong to the dispatch sites.
typedef void (*CollisionRoutine)();
enum VolumeKind { Sphere, Box, Capsule, Lozenge, Union, HalfSpace, VolumeCount };

typedef CollisionRoutine VolumeRow[VolumeCount];

typedef VolumeRow VolumePairs[VolumeCount];
void* NiMalloc_uint64(size_t bytes);
void NiStream_RegisterLoader(const char* name, CollisionRoutine factory);
extern bool NiCollisionSDM_ms_bInitialized;
extern VolumeRow* NiBoundingVolume_ms_pfnTestFuncTable;
extern VolumeRow* NiBoundingVolume_ms_pfnFindFuncTable;
extern VolumeRow* NiBoundingVolume_ms_pfnTriTestFuncTable;
extern VolumeRow* NiBoundingVolume_ms_pfnTriFindFuncTable;
extern CollisionRoutine NiBoundingVolume_ms_pfnConvertToSphereBV_Fast;
extern CollisionRoutine NiBoundingVolume_ms_pfnConvertToSphereBV_Safe;
extern CollisionRoutine NiBoundingVolume_ms_pfnConvertToBoxBV;
extern CollisionRoutine NiBoundingVolume_ms_apfnLoaders_1;
extern CollisionRoutine NiBoundingVolume_ms_apfnLoaders_2;
extern CollisionRoutine NiBoundingVolume_ms_apfnLoaders_5;
extern CollisionRoutine NiBoundingVolume_ms_apfnLoaders_3;
extern CollisionRoutine NiBoundingVolume_ms_apfnLoaders;
extern CollisionRoutine NiBoundingVolume_ms_apfnLoaders_4;
void NiCollisionData_CreateObject();
void NiBoxBV_CreateFromStream();
void NiBoxBV_BoxSphereTestIntersect();
void NiBoxBV_BoxBoxTestIntersect();
void NiBoxBV_BoxCapsuleTestIntersect();
void NiBoxBV_BoxTriTestIntersect();
void NiCapsuleBV_CreateFromStream();
void NiCapsuleBV_CapsuleSphereTestIntersect();
void NiCapsuleBV_CapsuleCapsuleTestIntersect();
void NiCapsuleBV_CapsuleTriTestIntersect();
void NiHalfSpaceBV_CreateFromStream();
void NiHalfSpaceBV_HalfSpaceSphereTestIntersect();
void NiHalfSpaceBV_HalfSpaceBoxTestIntersect();
void NiHalfSpaceBV_HalfSpaceCapsuleTestIntersect();
void NiHalfSpaceBV_HalfSpaceHalfSpaceTestIntersect();
void NiHalfSpaceBV_HalfSpaceTriTestIntersect();
void NiSphereBV_CreateFromStream();
void NiSphereBV_ConvertLozengeToSphereBoundingVolume();
void NiSphereBV_SphereSphereTestIntersect();
void NiSphereBV_SphereTriTestIntersect();
void NiSphereBV_SphereSphereFindIntersect();
void NiUnionBV_CreateFromStream();
void NiUnionBV_UnionOtherTestIntersect();
void NiUnionBV_UnionUnionTestIntersect();
void NiUnionBV_UnionTriTestIntersect();
void NiCollisionConvert_ConvertToSphereBV_Fast();
void NiCollisionConvert_ConvertToSphereBV_Safe();
void NiCollisionConvert_ConvertToBoxBV();

// src: NiCollisionData stream registration and the six-by-six volume dispatch tables.
void InitializeCollisionTypes()
{
    if (NiCollisionSDM_ms_bInitialized)
        return;
    NiCollisionSDM_ms_bInitialized = true;
    NiStream_RegisterLoader("NiCollisionData", NiCollisionData_CreateObject);

    NiBoundingVolume_ms_apfnLoaders_1 = NiBoxBV_CreateFromStream;
    NiBoundingVolume_ms_apfnLoaders_2 = NiCapsuleBV_CreateFromStream;
    NiBoundingVolume_ms_apfnLoaders_5 = NiHalfSpaceBV_CreateFromStream;
    NiBoundingVolume_ms_apfnLoaders_3 = NiSphereBV_ConvertLozengeToSphereBoundingVolume;
    NiBoundingVolume_ms_apfnLoaders = NiSphereBV_CreateFromStream;
    NiBoundingVolume_ms_apfnLoaders_4 = NiUnionBV_CreateFromStream;

    VolumeRow* pTIF = static_cast<VolumeRow*>(NiMalloc_uint64(sizeof(VolumePairs)));
    pTIF[Sphere][Sphere] = NiSphereBV_SphereSphereTestIntersect;
    pTIF[Sphere][Box] = 0;
    pTIF[Sphere][Capsule] = 0;
    pTIF[Sphere][Lozenge] = 0;
    pTIF[Sphere][Union] = 0;
    pTIF[Sphere][HalfSpace] = 0;

    pTIF[Box][Sphere] = NiBoxBV_BoxSphereTestIntersect;
    pTIF[Box][Box] = NiBoxBV_BoxBoxTestIntersect;
    pTIF[Box][Capsule] = NiBoxBV_BoxCapsuleTestIntersect;
    pTIF[Box][Lozenge] = 0;
    pTIF[Box][Union] = 0;
    pTIF[Box][HalfSpace] = 0;

    pTIF[Capsule][Sphere] = NiCapsuleBV_CapsuleSphereTestIntersect;
    pTIF[Capsule][Box] = 0;
    pTIF[Capsule][Capsule] = NiCapsuleBV_CapsuleCapsuleTestIntersect;
    pTIF[Capsule][Lozenge] = 0;
    pTIF[Capsule][Union] = 0;
    pTIF[Capsule][HalfSpace] = 0;

    pTIF[Lozenge][Sphere] = 0;
    pTIF[Lozenge][Box] = 0;
    pTIF[Lozenge][Capsule] = 0;
    pTIF[Lozenge][Lozenge] = 0;
    pTIF[Lozenge][Union] = 0;
    pTIF[Lozenge][HalfSpace] = 0;

    pTIF[Union][Sphere] = NiUnionBV_UnionOtherTestIntersect;
    pTIF[Union][Box] = NiUnionBV_UnionOtherTestIntersect;
    pTIF[Union][Capsule] = NiUnionBV_UnionOtherTestIntersect;
    pTIF[Union][Lozenge] = 0;
    pTIF[Union][Union] = NiUnionBV_UnionUnionTestIntersect;
    pTIF[Union][HalfSpace] = NiUnionBV_UnionOtherTestIntersect;

    pTIF[HalfSpace][Sphere] = NiHalfSpaceBV_HalfSpaceSphereTestIntersect;
    pTIF[HalfSpace][Box] = NiHalfSpaceBV_HalfSpaceBoxTestIntersect;
    pTIF[HalfSpace][Capsule] = NiHalfSpaceBV_HalfSpaceCapsuleTestIntersect;
    pTIF[HalfSpace][Lozenge] = 0;
    pTIF[HalfSpace][Union] = 0;
    pTIF[HalfSpace][HalfSpace] = NiHalfSpaceBV_HalfSpaceHalfSpaceTestIntersect;

    VolumeRow* pFIF = static_cast<VolumeRow*>(NiMalloc_uint64(sizeof(VolumePairs)));
    pFIF[Sphere][Sphere] = NiSphereBV_SphereSphereFindIntersect;
    pFIF[Sphere][Box] = 0;
    pFIF[Sphere][Capsule] = 0;
    pFIF[Sphere][Lozenge] = 0;
    pFIF[Sphere][Union] = 0;
    pFIF[Sphere][HalfSpace] = 0;

    pFIF[Box][Sphere] = 0;
    pFIF[Box][Box] = 0;
    pFIF[Box][Capsule] = 0;
    pFIF[Box][Lozenge] = 0;
    pFIF[Box][Union] = 0;
    pFIF[Box][HalfSpace] = 0;

    pFIF[Capsule][Sphere] = 0;
    pFIF[Capsule][Box] = 0;
    pFIF[Capsule][Capsule] = 0;
    pFIF[Capsule][Lozenge] = 0;
    pFIF[Capsule][Union] = 0;
    pFIF[Capsule][HalfSpace] = 0;

    pFIF[Lozenge][Sphere] = 0;
    pFIF[Lozenge][Box] = 0;
    pFIF[Lozenge][Capsule] = 0;
    pFIF[Lozenge][Lozenge] = 0;
    pFIF[Lozenge][Union] = 0;
    pFIF[Lozenge][HalfSpace] = 0;

    pFIF[Union][Sphere] = 0;
    pFIF[Union][Box] = 0;
    pFIF[Union][Capsule] = 0;
    pFIF[Union][Lozenge] = 0;
    pFIF[Union][Union] = 0;
    pFIF[Union][HalfSpace] = 0;

    pFIF[HalfSpace][Sphere] = 0;
    pFIF[HalfSpace][Box] = 0;
    pFIF[HalfSpace][Capsule] = 0;
    pFIF[HalfSpace][Lozenge] = 0;
    pFIF[HalfSpace][Union] = 0;
    pFIF[HalfSpace][HalfSpace] = 0;

    VolumeRow* pTTF = static_cast<VolumeRow*>(NiMalloc_uint64(sizeof(VolumeRow)));
    (*pTTF)[Sphere] = NiSphereBV_SphereTriTestIntersect;
    (*pTTF)[Box] = NiBoxBV_BoxTriTestIntersect;
    (*pTTF)[Capsule] = NiCapsuleBV_CapsuleTriTestIntersect;
    (*pTTF)[Lozenge] = 0;
    (*pTTF)[Union] = NiUnionBV_UnionTriTestIntersect;
    (*pTTF)[HalfSpace] = NiHalfSpaceBV_HalfSpaceTriTestIntersect;
    VolumeRow* pFTF = static_cast<VolumeRow*>(NiMalloc_uint64(sizeof(VolumeRow)));
    (*pFTF)[Sphere] = 0;
    (*pFTF)[Box] = 0;
    (*pFTF)[Capsule] = 0;
    (*pFTF)[Lozenge] = 0;
    (*pFTF)[Union] = 0;
    (*pFTF)[HalfSpace] = 0;

    NiBoundingVolume_ms_pfnTestFuncTable = pTIF;
    NiBoundingVolume_ms_pfnFindFuncTable = pFIF;
    NiBoundingVolume_ms_pfnTriTestFuncTable = pTTF;
    NiBoundingVolume_ms_pfnTriFindFuncTable = pFTF;
    NiBoundingVolume_ms_pfnConvertToSphereBV_Fast = NiCollisionConvert_ConvertToSphereBV_Fast;
    NiBoundingVolume_ms_pfnConvertToSphereBV_Safe = NiCollisionConvert_ConvertToSphereBV_Safe;
    NiBoundingVolume_ms_pfnConvertToBoxBV = NiCollisionConvert_ConvertToBoxBV;
}
}   // namespace ns_NiCollisionSDM_Init

// @f4 0x141bdfe00  gamebryo/corelibs/nicollision/NiCollisionSDM.cpp:178
extern unsigned char NiCollisionSDM_ms_bInitialized;
extern void* NiBoundingVolume_ms_pfnTestFuncTable;
extern void* NiBoundingVolume_ms_pfnFindFuncTable;
extern void* NiBoundingVolume_ms_pfnTriTestFuncTable;
extern void* NiBoundingVolume_ms_pfnTriFindFuncTable;
extern void* NiBoundingVolume_ms_pfnConvertToSphereBV_Fast;
extern void* NiBoundingVolume_ms_pfnConvertToSphereBV_Safe;
extern void* NiBoundingVolume_ms_pfnConvertToBoxBV;
extern void* NiBoundingVolume_ms_apfnLoaders;
extern void* NiBoundingVolume_ms_apfnLoaders_1;
extern void* NiBoundingVolume_ms_apfnLoaders_2;
extern void* NiBoundingVolume_ms_apfnLoaders_3;
extern void* NiBoundingVolume_ms_apfnLoaders_4;
extern void* NiBoundingVolume_ms_apfnLoaders_5;
void NiFree_NiMemoryDefines(void*);
void NiStream_UnregisterLoader(const char*);

void NiCollisionSDM_Shutdown()
{
    if (NiCollisionSDM_ms_bInitialized != 0)
    {
        NiCollisionSDM_ms_bInitialized = 0;
        NiStream_UnregisterLoader("NiCollisionData");
        NiBoundingVolume_ms_apfnLoaders_1 = 0;
        NiBoundingVolume_ms_apfnLoaders_2 = 0;
        NiBoundingVolume_ms_apfnLoaders_5 = 0;
        NiBoundingVolume_ms_apfnLoaders_3 = 0;
        NiBoundingVolume_ms_apfnLoaders = 0;
        NiBoundingVolume_ms_apfnLoaders_4 = 0;
        NiFree_NiMemoryDefines(NiBoundingVolume_ms_pfnTestFuncTable);
        NiFree_NiMemoryDefines(NiBoundingVolume_ms_pfnFindFuncTable);
        NiFree_NiMemoryDefines(NiBoundingVolume_ms_pfnTriTestFuncTable);
        NiFree_NiMemoryDefines(NiBoundingVolume_ms_pfnTriFindFuncTable);
        NiBoundingVolume_ms_pfnTestFuncTable = 0;
        NiBoundingVolume_ms_pfnFindFuncTable = 0;
        NiBoundingVolume_ms_pfnTriTestFuncTable = 0;
        NiBoundingVolume_ms_pfnTriFindFuncTable = 0;
        NiBoundingVolume_ms_pfnConvertToSphereBV_Fast = 0;
        NiBoundingVolume_ms_pfnConvertToSphereBV_Safe = 0;
        NiBoundingVolume_ms_pfnConvertToBoxBV = 0;
    }
}
