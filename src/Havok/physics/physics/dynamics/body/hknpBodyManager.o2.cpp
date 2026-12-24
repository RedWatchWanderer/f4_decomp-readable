// Functions of Havok/physics/physics/dynamics/body/hknpBodyManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <new>
#include <stdint.h>
#include <string.h>
#include "BSFixedString.h"
#include <cstdint>

// @f4 0x1416e36f0
namespace ns_hknpBodyManager_PropertyBuffer_construct {
extern int hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(int) throw();
void hkString_memCpy(void*, void*, int);
void hkString_memSet(void*, int, int);

void Help_1(int* rdx, int ebp, int a2)
{
    *(3 + rdx) = ebp | 0x80000000;
    rdx[4] = a2;
}

void* hknpBodyManager_PropertyBuffer_construct(int a1, int a2, void* a3)
{
    int ebp = (a2 + 0x1f) >> 5;
    int r13d = ebp * 4;
    int eax = r13d + 0x28;
    int edi = 0x10;
    {
        int t = eax & 0x8000000f;
        if (t < 0) { t = (t - 1) | 0xfffffff0; t++; }
        edi = (edi - t) & 0x8000000f;
        if (edi < 0) { edi = (edi - 0x1) | 0xfffffff0; edi++; }
    }
    int ebx = r13d + 0x28 + a1 * a2 + edi;
    void* rax = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* rcx = *(void**)((uint8_t*)rax + 0x58);
    void* rsi = ((void*(*)(void*, int))(*(void***)rcx)[1])(rcx, ebx);
    hkString_memSet(rsi, 0, ebx);

    *(int*)rsi = ebx;

    *((int*)rsi + 1) = a1;
    int* rdx = (int*)((uint8_t*)rsi + 8);
    if (rdx != 0)
    {
        *(2 + rdx) = ebp;
        *(void**)rdx = (bool*)rsi + 0x28;
        Help_1(rdx, ebp, a2);
    }
    *(void**)((uint8_t*)rsi + 0x20) = (uint8_t*)rsi + (int64_t)edi + (int64_t)r13d + 0x28;
    if (a3 != 0)
    {
        uint32_t* pu6 = *(unsigned int**)((uint8_t*)a3 + 8);
        int count = (int)*(uint32_t*)((uint8_t*)a3 + 0x10);
        if (rdx[2] < count) count = rdx[2];
        {
          int* srcPtr = (int*)pu6;
          int* destPtr = *(int**)rdx;
          for (int i = 0; i < count; i++)
          {
              *destPtr = *srcPtr;
              destPtr++;
              srcPtr++;
          }
        }
        int i10 = *(int*)((uint8_t*)a3 + 0x18);
        if (*((int*)rsi + 6) < i10) i10 = *((uint32_t*)rsi + 6);
        hkString_memCpy(*(void**)((uint8_t*)rsi + 0x20), *(void**)((uint8_t*)a3 + 0x20), i10 * a1);
    }
    return rsi;
}
}   // namespace ns_hknpBodyManager_PropertyBuffer_construct

// @f4 0x1416e3840
namespace ns_hknpBodyManager_PropertyBuffer_destruct {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

class Allocator {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02(void* block, unsigned int size);
};

struct ThreadContext {
    char unk00[0x58];
    Allocator* allocator;  // 58
};

// src: reasoned; a block that starts with its own size
struct Block {
    unsigned int size;  // 00
};

// src: Windows import (TlsGetValue); returns the block (with its recorded size) to this thread allocator (slot 2). Name unknown.
void hknpBodyManager_PropertyBuffer_destruct(Block* block)
{
    unsigned int size = block->size;
    ThreadContext* context = static_cast<ThreadContext*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    context->allocator->Slot02(block, size);
}
}   // namespace ns_hknpBodyManager_PropertyBuffer_destruct

// @f4 0x1416e4330
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpBodyManager_initializeStaticBody {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?initializeStaticBody@hknpBodyManager@@QEAAXPEIAVhknpBody@@UhknpBodyId@@AEBUhknpBodyCinfo@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Dynamics/Body/hknpBodyManager.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
template<class T0> class hkBitFieldBase;
template<class T0> struct hkBitFieldStorage;
template<class T0> class hkBlockStream;
template<class T0, class T1, int V2, class T3> struct hkFreeListArray;
template<class T0> struct hkFreeListArrayElement;
template<class T0, class T1, int V2> class hkPtrAndInt;
template<class T0> struct hkSignal1;
template<class T0, class T1> struct hkSignal2;
template<class T0, class T1, class T2> struct hkSignal3;
template<class T0> class hknpGrid;
struct _LIST_ENTRY;
struct _RTL_CRITICAL_SECTION;
struct _RTL_CRITICAL_SECTION_DEBUG;
struct hkAabb16;
class hkBitField;
class hkBlockStreamAllocator;
namespace hkBlockStreamBase {
	struct Block;
}
namespace hkBlockStreamBase {
	class LinkedRange;
}
namespace hkBlockStreamBase {
	class Range;
}
namespace hkBlockStreamBase {
	class Stream;
}
namespace hkBlockStreamBase {
	class Writer;
}
class hkBlockStreamCommandWriter;
class hkCommand;
class hkCriticalSection;
class hkIntSpaceUtil;
class hkLocalFrame;
class hkPrimaryCommandDispatcher;
class hkRefCountedProperties;
class hkSecondaryCommandDispatcher;
struct hkSignal;
struct hkSignal0;
struct hkSlot;
class hkTask;
struct hkTaskGraph;
class hkThreadLocalBlockStreamAllocator;
class hknpAction;
class hknpActionManager;
class hknpBody;
struct hknpBodyCinfo;
struct hknpBodyId;
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyIdPair;
class hknpBodyManager;
class hknpBodyQuality;
struct hknpBodyQualityId;
struct hknpBodyQualityIdBaseDiscriminant;
class hknpBodyQualityLibrary;
class hknpBroadPhase;
class hknpBroadPhaseConfig;
struct hknpClosestPointsQuery;
struct hknpCollisionCache;
class hknpCollisionCacheManager;
class hknpCollisionCacheRange;
class hknpCollisionCacheStream;
struct hknpCollisionCacheType;
class hknpCollisionDetector;
struct hknpCollisionDispatchType;
class hknpCollisionDispatcher;
class hknpCollisionFilter;
struct hknpCollisionFlags;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryContext;
class hknpCollisionQueryDispatcherBase;
class hknpCommandGrid;
class hknpConstraint;
class hknpConstraintAtomSolver;
class hknpConstraintCinfo;
struct hknpConstraintIdDiscriminant;
class hknpConstraintManager;
class hknpConstraintSolver;
class hknpContactConstraintSolver;
struct hknpContactSolverType;
class hknpCsAtomJacGrid;
class hknpCsAtomJacRange;
class hknpCsContactJacGrid;
struct hknpCsContactJacInjector;
class hknpCsContactJacRange;
class hknpCsContactJacWriter;
class hknpCsJacAndTempsRange;
class hknpCsJacRange;
class hknpDeactivatedIsland;
class hknpDeactivationManager;
struct hknpDeactivationState;
class hknpDeactivationStepInfo;
struct hknpDeactivationThreadData;
class hknpEventDispatcher;
struct hknpIdxRange;
struct hknpImmediateConstraintIdDiscriminant;
class hknpInplaceTriangleShape;
class hknpInternalCommandProcessor;
struct hknpIslandIdDiscriminant;
class hknpMaterial;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
class hknpMaterialLibrary;
class hknpModifier;
class hknpModifierManager;
class hknpMotion;
struct hknpMotionCinfo;
struct hknpMotionId;
struct hknpMotionIdBaseDiscriminant;
class hknpMotionManager;
class hknpMotionProperties;
struct hknpMotionPropertiesId;
struct hknpMotionPropertiesIdBaseDiscriminant;
class hknpMotionPropertiesLibrary;
class hknpNullShapeTagCodec;
class hknpPostCollideTask;
class hknpPostSolveTask;
struct hknpQueryFilterData;
class hknpShape;
struct hknpShapeCastQuery;
class hknpShapeManager;
struct hknpShapeQueryInfo;
class hknpShapeSignals;
class hknpShapeTagCodec;
class hknpSimulation;
class hknpSimulationContext;
class hknpSimulationThreadContext;
class hknpSolverData;
struct hknpSolverIdDiscriminant;
struct hknpSolverInfo;
class hknpSolverStepInfo;
class hknpSolverSumVelocity;
class hknpSolverVelocity;
class hknpSpaceSplitter;
struct hknpSpaceSplitterData;
struct hknpStepInput;
class hknpSurfaceVelocity;
class hknpThreadSafetyCheck;
class hknpTriangleShape;
class hknpWeldingModifier;
class hknpWorld;
struct hknpWorldCinfo;
struct hknpWorldSignals;
struct hkpConstraintAtom;
class hkpConstraintData;
struct hkpConstraintRuntime;
struct hknpBodyId : public hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>
{
	hknpBodyId() {}
	explicit hknpBodyId(int value) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(value) {}
	hknpBodyId(const hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(handle) {}
};
class hknpBodyManager
{
public:
	struct PropertyBuffer;
	struct ScheduledBodyChange;
	enum ScheduledBodyFlagsEnum {};
	void initializeStaticBody(hknpBody * __restrict body, hknpBodyId bodyId, hknpBodyCinfo const & cInfo);
	void setBodyName(hknpBodyId bodyId, char const * name);
	void clearAllPropertiesFromBody(hknpBodyId bodyId);
	hknpWorld* m_world;
	hknpMotionManager* m_motionManager;
	hkArray<hknpBody,hkContainerHeapAllocator> m_bodies;
	hkBool m_bodyBufferIsUserOwned;
	hknpBodyId m_firstFreeBodyId;
	hkArray<hkAabb16,hkContainerHeapAllocator> m_previousAabbs;
	hkArray<hkStringPtr,hkContainerHeapAllocator> m_bodyNames;
	hkMap<unsigned short,hknpBodyManager::PropertyBuffer *,hkMapOperations<unsigned short>,hkContainerHeapAllocator> m_propertyMap;
	unsigned int m_numAllocatedBodies;
	unsigned int m_numMarkedBodies;
	unsigned int m_peakBodyIndex;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_activeBodyIds;
	hkArray<unsigned char,hkContainerHeapAllocator> m_bodyIdToCellIndexMap;
	hkArray<hknpBodyManager::ScheduledBodyChange,hkContainerHeapAllocator> m_scheduledBodyChanges;
	hkArray<unsigned int,hkContainerHeapAllocator> m_scheduledBodyChangeIndices;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodiesToAddAsActive;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodiesToAddAsInactive;
};
struct hknpMotionId : public hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>
{
	hknpMotionId() {}
	explicit hknpMotionId(int value) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(value) {}
	hknpMotionId(const hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(handle) {}
};
struct hknpMotionIdBaseDiscriminant
{
};
struct hknpCollisionFlags : public hkFlags<void,int>
{
};
struct hkAabb16
{
	unsigned short m_min[3];
	unsigned short m_key;
	unsigned short m_max[3];
	unsigned short m_key1;
};
struct hknpBodyQualityId : public hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>
{
	hknpBodyQualityId() {}
	explicit hknpBodyQualityId(int value) : hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>(value) {}
	hknpBodyQualityId(const hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>& handle) : hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>(handle) {}
};
struct hknpMaterialId : public hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>
{
	hknpMaterialId() {}
	explicit hknpMaterialId(int value) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(value) {}
	hknpMaterialId(const hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>& handle) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(handle) {}
};
class hknpBody
{
public:
	enum SpuFlagsEnum {};
	void initialize(hknpBodyId id, hknpBodyCinfo const & cInfo);
	hkTransformf m_transform;
	hknpCollisionFlags m_flags;
	unsigned int m_collisionFilterInfo;
	const hknpShape* m_shape;
	hkAabb16 m_aabb;
	hknpBodyId m_id;
	hknpBodyId m_nextAttachedBodyId;
	hknpMotionId m_motionId;
	unsigned int m_broadPhaseId;
	hknpMaterialId m_materialId;
	hknpBodyQualityId m_qualityId;
	unsigned char m_timAngle;
	unsigned short m_maxTimDistance;
	unsigned short m_maxContactDistance;
	unsigned int m_indexIntoActiveListOrDeactivatedIslandId;
	hkHalf m_radiusOfComCenteredBoundingSphere;
	hkFlags<hknpBody::SpuFlagsEnum,unsigned char> m_spuFlags;
	unsigned char m_shapeSizeDiv16;
	hkPackedUnitVector<4> m_motionToBodyRotation;
	unsigned __int64 m_userData;
};
struct hknpBodyCinfo
{
	const hknpShape* m_shape;
	hknpBodyId m_reservedBodyId;
	hknpMotionId m_motionId;
	hknpBodyQualityId m_qualityId;
	hknpMaterialId m_materialId;
	unsigned int m_collisionFilterInfo;
	hknpCollisionFlags m_flags;
	float m_collisionLookAheadDistance;
	hkStringPtr m_name;
	unsigned __int64 m_userData;
	hkVector4f m_position;
	hkQuaternionf m_orientation;
	hkFlags<hknpBody::SpuFlagsEnum,unsigned char> m_spuFlags;
	hkRefPtr<hkLocalFrame> m_localFrame;
};
struct hknpBodyIdBaseDiscriminant
{
};
struct hknpMaterialIdBaseDiscriminant
{
};
struct hknpBodyQualityIdBaseDiscriminant
{
};
void hknpBodyManager::initializeStaticBody(hknpBody * __restrict body, hknpBodyId bodyId, hknpBodyCinfo const & cInfo)
{
    body->initialize(bodyId, cInfo);
    body->m_qualityId = (cInfo.m_qualityId != hknpBodyQualityId(0xff)) ? cInfo.m_qualityId : hknpBodyQualityId(0);
    body->m_motionId = hknpMotionId(0);
    body->m_flags.orWith(1);
    setBodyName(bodyId, cInfo.m_name.cString());
    clearAllPropertiesFromBody(bodyId);
}
}   // namespace ns_hknpBodyManager_initializeStaticBody
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416e43c0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpBodyManager_initializeDynamicBody {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?initializeDynamicBody@hknpBodyManager@@QEAAXPEIAVhknpBody@@UhknpBodyId@@AEBUhknpBodyCinfo@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Dynamics/Body/hknpBodyManager.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
template<class T0> class hkBitFieldBase;
template<class T0> struct hkBitFieldStorage;
template<class T0> class hkBlockStream;
template<class T0, class T1, int V2, class T3> struct hkFreeListArray;
template<class T0> struct hkFreeListArrayElement;
template<class T0, class T1, int V2> class hkPtrAndInt;
template<class T0> struct hkSignal1;
template<class T0, class T1> struct hkSignal2;
template<class T0, class T1, class T2> struct hkSignal3;
template<class T0> class hknpGrid;
struct _LIST_ENTRY;
struct _RTL_CRITICAL_SECTION;
struct _RTL_CRITICAL_SECTION_DEBUG;
struct hkAabb16;
class hkBitField;
class hkBlockStreamAllocator;
namespace hkBlockStreamBase {
	struct Block;
}
namespace hkBlockStreamBase {
	class LinkedRange;
}
namespace hkBlockStreamBase {
	class Range;
}
namespace hkBlockStreamBase {
	class Stream;
}
namespace hkBlockStreamBase {
	class Writer;
}
class hkBlockStreamCommandWriter;
class hkCommand;
class hkCriticalSection;
class hkIntSpaceUtil;
class hkLocalFrame;
class hkPrimaryCommandDispatcher;
class hkRefCountedProperties;
class hkSecondaryCommandDispatcher;
struct hkSignal;
struct hkSignal0;
struct hkSlot;
class hkTask;
struct hkTaskGraph;
class hkThreadLocalBlockStreamAllocator;
class hknpAction;
class hknpActionManager;
class hknpBody;
struct hknpBodyCinfo;
struct hknpBodyId;
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyIdPair;
class hknpBodyManager;
class hknpBodyQuality;
struct hknpBodyQualityId;
struct hknpBodyQualityIdBaseDiscriminant;
class hknpBodyQualityLibrary;
class hknpBroadPhase;
class hknpBroadPhaseConfig;
struct hknpClosestPointsQuery;
struct hknpCollisionCache;
class hknpCollisionCacheManager;
class hknpCollisionCacheRange;
class hknpCollisionCacheStream;
struct hknpCollisionCacheType;
class hknpCollisionDetector;
struct hknpCollisionDispatchType;
class hknpCollisionDispatcher;
class hknpCollisionFilter;
struct hknpCollisionFlags;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryContext;
class hknpCollisionQueryDispatcherBase;
class hknpCommandGrid;
class hknpConstraint;
class hknpConstraintAtomSolver;
class hknpConstraintCinfo;
struct hknpConstraintIdDiscriminant;
class hknpConstraintManager;
class hknpConstraintSolver;
class hknpContactConstraintSolver;
struct hknpContactSolverType;
class hknpCsAtomJacGrid;
class hknpCsAtomJacRange;
class hknpCsContactJacGrid;
struct hknpCsContactJacInjector;
class hknpCsContactJacRange;
class hknpCsContactJacWriter;
class hknpCsJacAndTempsRange;
class hknpCsJacRange;
class hknpDeactivatedIsland;
class hknpDeactivationManager;
struct hknpDeactivationState;
class hknpDeactivationStepInfo;
struct hknpDeactivationThreadData;
class hknpEventDispatcher;
struct hknpIdxRange;
struct hknpImmediateConstraintIdDiscriminant;
class hknpInplaceTriangleShape;
class hknpInternalCommandProcessor;
struct hknpIslandIdDiscriminant;
class hknpMaterial;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
class hknpMaterialLibrary;
class hknpModifier;
class hknpModifierManager;
class hknpMotion;
struct hknpMotionCinfo;
struct hknpMotionId;
struct hknpMotionIdBaseDiscriminant;
class hknpMotionManager;
class hknpMotionProperties;
struct hknpMotionPropertiesId;
struct hknpMotionPropertiesIdBaseDiscriminant;
class hknpMotionPropertiesLibrary;
class hknpNullShapeTagCodec;
class hknpPostCollideTask;
class hknpPostSolveTask;
struct hknpQueryFilterData;
class hknpShape;
struct hknpShapeCastQuery;
class hknpShapeManager;
struct hknpShapeQueryInfo;
class hknpShapeSignals;
class hknpShapeTagCodec;
class hknpSimulation;
class hknpSimulationContext;
class hknpSimulationThreadContext;
class hknpSolverData;
struct hknpSolverIdDiscriminant;
struct hknpSolverInfo;
class hknpSolverStepInfo;
class hknpSolverSumVelocity;
class hknpSolverVelocity;
class hknpSpaceSplitter;
struct hknpSpaceSplitterData;
struct hknpStepInput;
class hknpSurfaceVelocity;
class hknpThreadSafetyCheck;
class hknpTriangleShape;
class hknpWeldingModifier;
class hknpWorld;
struct hknpWorldCinfo;
struct hknpWorldSignals;
struct hkpConstraintAtom;
class hkpConstraintData;
struct hkpConstraintRuntime;
struct hknpBodyId : public hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>
{
	hknpBodyId() {}
	explicit hknpBodyId(int value) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(value) {}
	hknpBodyId(const hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(handle) {}
};
class hknpBodyManager
{
public:
	struct PropertyBuffer;
	struct ScheduledBodyChange;
	enum ScheduledBodyFlagsEnum {};
	void initializeDynamicBody(hknpBody * __restrict body, hknpBodyId bodyId, hknpBodyCinfo const & cInfo);
	void setBodyName(hknpBodyId bodyId, char const * name);
	void clearAllPropertiesFromBody(hknpBodyId bodyId);
	hknpWorld* m_world;
	hknpMotionManager* m_motionManager;
	hkArray<hknpBody,hkContainerHeapAllocator> m_bodies;
	hkBool m_bodyBufferIsUserOwned;
	hknpBodyId m_firstFreeBodyId;
	hkArray<hkAabb16,hkContainerHeapAllocator> m_previousAabbs;
	hkArray<hkStringPtr,hkContainerHeapAllocator> m_bodyNames;
	hkMap<unsigned short,hknpBodyManager::PropertyBuffer *,hkMapOperations<unsigned short>,hkContainerHeapAllocator> m_propertyMap;
	unsigned int m_numAllocatedBodies;
	unsigned int m_numMarkedBodies;
	unsigned int m_peakBodyIndex;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_activeBodyIds;
	hkArray<unsigned char,hkContainerHeapAllocator> m_bodyIdToCellIndexMap;
	hkArray<hknpBodyManager::ScheduledBodyChange,hkContainerHeapAllocator> m_scheduledBodyChanges;
	hkArray<unsigned int,hkContainerHeapAllocator> m_scheduledBodyChangeIndices;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodiesToAddAsActive;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodiesToAddAsInactive;
};
struct hknpMotionId : public hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>
{
	hknpMotionId() {}
	explicit hknpMotionId(int value) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(value) {}
	hknpMotionId(const hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(handle) {}
};
struct hknpMotionIdBaseDiscriminant
{
};
struct hknpCollisionFlags : public hkFlags<void,int>
{
};
struct hkAabb16
{
	unsigned short m_min[3];
	unsigned short m_key;
	unsigned short m_max[3];
	unsigned short m_key1;
};
struct hknpBodyQualityId : public hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>
{
	hknpBodyQualityId() {}
	explicit hknpBodyQualityId(int value) : hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>(value) {}
	hknpBodyQualityId(const hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>& handle) : hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>(handle) {}
};
struct hknpMaterialId : public hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>
{
	hknpMaterialId() {}
	explicit hknpMaterialId(int value) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(value) {}
	hknpMaterialId(const hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>& handle) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(handle) {}
};
class hknpBody
{
public:
	enum SpuFlagsEnum {};
	void initialize(hknpBodyId id, hknpBodyCinfo const & cInfo);
	hkTransformf m_transform;
	hknpCollisionFlags m_flags;
	unsigned int m_collisionFilterInfo;
	const hknpShape* m_shape;
	hkAabb16 m_aabb;
	hknpBodyId m_id;
	hknpBodyId m_nextAttachedBodyId;
	hknpMotionId m_motionId;
	unsigned int m_broadPhaseId;
	hknpMaterialId m_materialId;
	hknpBodyQualityId m_qualityId;
	unsigned char m_timAngle;
	unsigned short m_maxTimDistance;
	unsigned short m_maxContactDistance;
	unsigned int m_indexIntoActiveListOrDeactivatedIslandId;
	hkHalf m_radiusOfComCenteredBoundingSphere;
	hkFlags<hknpBody::SpuFlagsEnum,unsigned char> m_spuFlags;
	unsigned char m_shapeSizeDiv16;
	hkPackedUnitVector<4> m_motionToBodyRotation;
	unsigned __int64 m_userData;
};
struct hknpBodyCinfo
{
	const hknpShape* m_shape;
	hknpBodyId m_reservedBodyId;
	hknpMotionId m_motionId;
	hknpBodyQualityId m_qualityId;
	hknpMaterialId m_materialId;
	unsigned int m_collisionFilterInfo;
	hknpCollisionFlags m_flags;
	float m_collisionLookAheadDistance;
	hkStringPtr m_name;
	unsigned __int64 m_userData;
	hkVector4f m_position;
	hkQuaternionf m_orientation;
	hkFlags<hknpBody::SpuFlagsEnum,unsigned char> m_spuFlags;
	hkRefPtr<hkLocalFrame> m_localFrame;
};
struct hknpBodyIdBaseDiscriminant
{
};
struct hknpMaterialIdBaseDiscriminant
{
};
struct hknpBodyQualityIdBaseDiscriminant
{
};
void hknpBodyManager::initializeDynamicBody(hknpBody * __restrict body, hknpBodyId bodyId, hknpBodyCinfo const & cInfo)
{
    body->initialize(bodyId, cInfo);
    body->m_qualityId = (cInfo.m_qualityId != hknpBodyQualityId(0xff)) ? cInfo.m_qualityId : hknpBodyQualityId(3);
    body->m_flags.orWith(2);
    setBodyName(bodyId, cInfo.m_name.cString());
    clearAllPropertiesFromBody(bodyId);
}
}   // namespace ns_hknpBodyManager_initializeDynamicBody
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416e4450
namespace ns_hknpBodyManager_freeDestroyedBodyIds {
struct hknpBodyId
{
    int32_t m_serialAndIndex;
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

class hknpEventDispatcher
{
public:
    void unsubscribeAllSignals(hknpBodyId bodyId);
};

struct hknpReadAccessGuard
{
    hknpThreadSafetyCheck& m_check;

    hknpReadAccessGuard(hknpThreadSafetyCheck& arCheck)
        : m_check(arCheck)
    {
        m_check.acquireReadAccess();
    }

    ~hknpReadAccessGuard()
    {
        m_check.releaseReadAccess();
    }
};

class hknpWorld
{
public:
    char m_pad000[0x648];
    hknpEventDispatcher* m_eventDispatcher;
    char m_pad650[0x40];
    hknpThreadSafetyCheck m_threadSafetyCheck;

    hknpEventDispatcher* getEventDispatcher()
    {
        hknpReadAccessGuard guard(m_threadSafetyCheck);
        return m_eventDispatcher;
    }
};

struct hknpBody
{
    hknpBodyId m_nextFreeBodyId;
    char m_pad04[0x64];
    int32_t m_id;
    char m_pad6c[0x24];
};

struct hknpMotionManager;

class hknpBodyManager
{
public:
    struct ScheduledBodyChange
    {
        hknpBodyId m_bodyId;
        uint16_t m_flags;
        uint16_t m_pad06;
        uint32_t m_pad08;
    };

    int freeDestroyedBodyIds();

    hknpWorld* m_world;
    hknpMotionManager* m_motionManager;
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
    bool m_bodyBufferIsUserOwned;
    hknpBodyId m_firstFreeBodyId;
    char m_pad28[0x30];
    uint32_t m_numAllocatedBodies;
    uint32_t m_numMarkedBodies;
    uint32_t m_peakBodyIndex;
    char m_pad64[0x24];
    hkArray<ScheduledBodyChange, hkContainerHeapAllocator> m_scheduledBodyChanges;
};

static inline void PushFreeBodyId(hknpBody* apBodies, hknpBodyId& arFirstFree, hknpBodyId aBodyId, uint32_t& aruiNumAllocated)
{
    apBodies[aBodyId.m_serialAndIndex].m_nextFreeBodyId = arFirstFree;
    arFirstFree = aBodyId;
    --aruiNumAllocated;
}

// src: PC_PDB_2019 0x1416e4450
int hknpBodyManager::freeDestroyedBodyIds()
{
    int iNumChanges = m_scheduledBodyChanges.getSize();
    int iNumFreed = static_cast<int>(m_numMarkedBodies);
    for (int i = 0; i < iNumChanges; ++i)
    {
        if (m_scheduledBodyChanges[i].m_flags & 0x10)
        {
            hknpBodyId bodyId = m_scheduledBodyChanges[i].m_bodyId;
            m_bodies[bodyId.m_serialAndIndex].m_id = 0x7fffffff;
            PushFreeBodyId(m_bodies.begin(), m_firstFreeBodyId, bodyId, m_numAllocatedBodies);
            m_scheduledBodyChanges[i].m_flags = 0;
            if (m_world)
            {
                hknpEventDispatcher* pDispatcher = m_world->getEventDispatcher();
                pDispatcher->unsubscribeAllSignals(bodyId);
            }
        }
    }
    m_numMarkedBodies = 0;
    return iNumFreed;
}
}   // namespace ns_hknpBodyManager_freeDestroyedBodyIds

// @f4 0x1416e4550
namespace ns_hknpBodyManager_rebuildFreeList {
struct Object {
    uint32_t next;
    uint8_t unk04[0x3c];
    uint8_t flags;
    uint8_t unk41[0x4f];
};

struct Table {
    uint8_t unk00[0x10];
    Object* entries;
    uint8_t unk18[4];
    uint32_t count;
    uint32_t unk20;
    uint32_t unk24;
    uint8_t unk28[0x38];
    uint32_t unk60;
};

void hknpBodyManager_rebuildFreeList(Table* table)
{
    uint32_t* maxSlot = &table->unk24;
    *maxSlot = 0x7fffffff;
    uint32_t limit = table->count & 0x3fffffff;
    int index = 0;
    table->unk60 = 0;

    for (uint32_t i = 1; i < limit; ++i) {
        if ((table->entries[i].flags & 3) != 0) {
            table->unk60 = i;
            continue;
        }

        if (table->unk24 != 0x7fffffff)
            table->entries[index].next = i;
        else
            table->unk24 = i;

        index = (int)i;
    }

    if (index != 0)
        table->entries[index].next = 0x7fffffff;
}
}   // namespace ns_hknpBodyManager_rebuildFreeList

// @f4 0x1416e45e0
namespace ns_hknpBodyManager_getBodyCinfo {
class hknpShape;
class hknpWorld;
class hknpMotionManager;
class hkAabb16;

struct hknpBodyId
{
    unsigned int value;
};

class hkLocalFrame : public hkReferencedObject
{
};

struct hknpBody
{
    hkRotationf rotation;
    hkVector4f position;
    unsigned int flags;
    unsigned int collisionFilterInfo;
    const hknpShape* shape;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    unsigned int motionId;
    unsigned int broadPhaseId;
    unsigned short materialId;
    unsigned char qualityId;
    unsigned char unk73;
    unsigned int unk74;
    unsigned int unk78;
    unsigned short unk7c;
    unsigned char spuFlags;
    unsigned char unk7f;
    uint64_t unk80;
    uint64_t unk88;
};

struct hknpBodyCinfo
{
    const hknpShape* m_shape;
    hknpBodyId m_reservedBodyId;
    unsigned int m_motionId;
    unsigned char m_qualityId;
    unsigned short m_materialId;
    unsigned int m_collisionFilterInfo;
    unsigned int m_flags;
    float m_collisionLookAheadDistance;
    hkStringPtr m_name;
    uint64_t m_userData;
    hkVector4f m_position;
    hkQuaternionf m_orientation;
    unsigned char m_spuFlags;
    hkRefPtr<hkLocalFrame> m_localFrame;
};

class hknpBodyManager
{
public:
    hknpWorld* m_world;
    hknpMotionManager* m_motionManager;
    hkArray<hknpBody> m_bodies;
    hkBool m_bodyBufferIsUserOwned;
    hknpBodyId m_firstFreeBodyId;
    hkArray<hkAabb16> m_previousAabbs;
    hkArray<hkStringPtr> m_bodyNames;

    void getBodyCinfo(hknpBodyId bodyId, hknpBodyCinfo& cinfoOut) const;
};

// src: PC_PDB_2019 0x1416e45e0
void hknpBodyManager::getBodyCinfo(hknpBodyId bodyId, hknpBodyCinfo& cinfoOut) const
{
    const hknpBody& body = m_bodies[static_cast<int>(bodyId.value)];
    cinfoOut.m_shape = body.shape;
    cinfoOut.m_qualityId = body.qualityId;
    cinfoOut.m_materialId = body.materialId;
    cinfoOut.m_motionId = body.motionId;
    cinfoOut.m_collisionFilterInfo = body.collisionFilterInfo;
    cinfoOut.m_flags = body.flags & ~15u;
    cinfoOut.m_spuFlags = body.spuFlags;
    cinfoOut.m_collisionLookAheadDistance = body.position.m_quad.m128_f32[3];
    cinfoOut.m_position = body.position;
    cinfoOut.m_orientation.set(body.rotation);

    cinfoOut.m_name = bodyId.value < static_cast<unsigned int>(m_bodyNames.getSize())
        ? m_bodyNames[static_cast<int>(bodyId.value)].cString()
        : 0;

    cinfoOut.m_localFrame = 0;
}
}   // namespace ns_hknpBodyManager_getBodyCinfo

// @f4 0x1416e4820
namespace ns_hknpBodyManager_findBodyByName {
int32_t hkString_strCmp(const char* a, const char* b);

__forceinline int32_t CompareNames(const char* a, const char* b) {
    if (a) {
        if (!b) {
            return 1;
        }
        return hkString_strCmp(a, b);
    }
    return b ? -1 : 0;
}

struct SlotInfo {
    uint8_t unk00[0x40];
    uint8_t flags;
    uint8_t unk41[0x4f];
};

struct SlotIndex {
    int32_t value;
};

struct SlotTable {
    SlotIndex hknpBodyManager_findBodyByName(const char* name) const;

    uint8_t unk00[0x10];
    SlotInfo* slots;
    int32_t slotCount;
    uint8_t unk1c[0x1c];
    uintptr_t* names;
    int32_t nameCount;
};

// Finds the active slot with the given name.
SlotIndex SlotTable::hknpBodyManager_findBodyByName(const char* name) const {
    int32_t count = nameCount;
    if (slotCount < count) {
        count = slotCount;
    }
    for (int32_t i = 0; i < count; ++i) {
        if (slots[i].flags & 3) {
            const char* slotName = reinterpret_cast<const char*>(names[i] & ~static_cast<uintptr_t>(1));
            if (CompareNames(slotName, name) == 0) {
                SlotIndex result = { i };
                return result;
            }
        }
    }
    SlotIndex result = { 0x7fffffff };
    return result;
}
}   // namespace ns_hknpBodyManager_findBodyByName

// @f4 0x1416e48e0
namespace ns_hknpBodyManager_clearProperty {
// src: PC_PDB_2019 0x1416e48e0
// hknpBodyManager::clearProperty: drops the body's property of the given key (clears its occupancy bit), when the
// key has a property buffer that covers the body.

struct hknpBodyId
{
    hkUint32 value() const { return m_serialAndIndex; }

    hkUint32 m_serialAndIndex;
};

class hkBitField
{
public:
    int getSize() const { return m_numBits; }
    void clear(int index) { m_words.begin()[index >> 5] &= ~(1 << (index & 31)); }

    hkArray<hkUint32, hkContainerHeapAllocator> m_words;
    int m_numBits;
};

class hknpBodyManager
{
public:
    struct PropertyBuffer
    {
        int m_bufferSize;
        int m_propertySize;
        hkBitField m_occupancy;
        void* m_properties;
    };

    void clearProperty(hknpBodyId bodyId, hkUint16 key);

    char pad00[0x48];
    hkMap<hkUint16, PropertyBuffer*, hkMapOperations<hkUint16>, hkContainerHeapAllocator> m_propertyMap;
};

void hknpBodyManager::clearProperty(hknpBodyId bodyId, hkUint16 key)
{
    const int index = bodyId.value();
    PropertyBuffer* buf;
    if (m_propertyMap.get(key, &buf) == HK_SUCCESS)
    {
        if ((hkUint32)index < (hkUint32)buf->m_occupancy.getSize())
            buf->m_occupancy.clear(index);
    }
}
}   // namespace ns_hknpBodyManager_clearProperty

// @f4 0x1416e4940
namespace ns_hknpBodyManager_clearPropertyFromAllBodies {
struct Key {
    uint32_t unk00;
};

struct Table {
    uint8_t unk00[0x48];
    uint8_t lookup[1];
};

struct Entry {
    uint64_t unk00;
};

Key* hkMapBase_get(void* table, uint32_t* keyOut, uint16_t key, Entry** entryOut);
void hkMapBase_remove_u_short(void* table, uint32_t* keyOut, uint16_t key);
void hknpBodyManager_PropertyBuffer_destruct(Entry* entry);

void hknpBodyManager_clearPropertyFromAllBodies(Table* table, uint16_t key)
{
    uint32_t keyValue;
    Entry* entry;

    Key* found = hkMapBase_get(&table->lookup, &keyValue, key, &entry);
    if (found->unk00 == 0) {
        hkMapBase_remove_u_short(&table->lookup, &keyValue, key);
        hknpBodyManager_PropertyBuffer_destruct(entry);
    }
}
}   // namespace ns_hknpBodyManager_clearPropertyFromAllBodies

// @f4 0x1416e49a0
namespace ns_hknpBodyManager_clearAllPropertiesFromBody {
class hknpWorld;
class hknpMotionManager;
struct hknpBody;
struct hkAabb16;
struct hknpBodyIdBaseDiscriminant;

struct hknpBodyId : hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant> {};

class hknpBodyManager
{
    struct PropertyBuffer
    {
        // Names inferred from buffer allocation and initialization.
        int m_allocationSize;
        int m_propertySize;
        hkArray<hkUint32> m_words;
        int m_numBits;
    };

    hknpWorld* m_world;
    hknpMotionManager* m_motionManager;
    hkArray<hknpBody> m_bodies;
    hkBool m_bodyBufferIsUserOwned;
    hknpBodyId m_firstFreeBodyId;
    hkArray<hkAabb16> m_previousAabbs;
    hkArray<hkStringPtr> m_bodyNames;
    hkMap<unsigned short, PropertyBuffer*> m_propertyMap;

public:
    void clearAllPropertiesFromBody(hknpBodyId bodyId);
};

// src: PC_PDB_2019 0x1416e49a0
void hknpBodyManager::clearAllPropertiesFromBody(hknpBodyId bodyId)
{
    for (auto it = m_propertyMap.getIterator(); m_propertyMap.isValid(it);
         it = m_propertyMap.getNext(it))
    {
        PropertyBuffer* buffer = m_propertyMap.getValue(it);
        if (bodyId.value() < static_cast<unsigned>(buffer->m_numBits))
        {
            int index = static_cast<int>(bodyId.value());
            buffer->m_words[index >> 5] &= ~(1u << (index & 31));
        }
    }
}
}   // namespace ns_hknpBodyManager_clearAllPropertiesFromBody

// @f4 0x1416e4a60
namespace ns_hknpBodyManager_clearAllPropertiesFromAllBodies {
struct hknpBodyManager {
  struct PropertyBuffer {
    static void destruct(PropertyBuffer* buffer);
  };

  char pad[72];
  hkMap<unsigned short, PropertyBuffer*> m_propertyMap;

  void clearAllPropertiesFromAllBodies();
};

// src: PC_PDB_2019 0x1416e4a60
void hknpBodyManager::clearAllPropertiesFromAllBodies() {
  for (hkMap<unsigned short, PropertyBuffer*>::Iterator it =
           m_propertyMap.getIterator();
       m_propertyMap.isValid(it); it = m_propertyMap.getNext(it)) {
    PropertyBuffer::destruct(m_propertyMap.getValue(it));
  }
  m_propertyMap.clear();
}
}   // namespace ns_hknpBodyManager_clearAllPropertiesFromAllBodies

// @f4 0x1416e4b20
namespace ns_hknpBodyManager_getActiveBodies {
// The active-body array held at +0x68 in hknpBodyManager.  // src: PDB 1.10.155
struct ActiveBodyArray
{
    int32_t* m_data; // 0x00
    int32_t m_size;  // 0x08
};

struct BodyManager
{
    uint8_t pad00[0x68];             // 0x00
    ActiveBodyArray m_activeBodyIds; // 0x68
};

// hknpBodyManager::getActiveBodies  // src: PDB 1.10.155
// Temporarily grows the active-body array, zeroes four slots, then shrinks it back.
ActiveBodyArray* hknpBodyManager_getActiveBodies(BodyManager* self)
{
    int32_t size = self->m_activeBodyIds.m_size;
    ActiveBodyArray* array = &self->m_activeBodyIds;
    array->m_size = size + 4;
    memset(&array->m_data[size], 0, 4 * sizeof(int32_t));
    array->m_size -= 4;
    return array;
}
}   // namespace ns_hknpBodyManager_getActiveBodies

// @f4 0x1416e4b50
namespace ns_hknpBodyManager_prefetchActiveBodies {
struct Element
{
    uint8_t unknown000[0x90];
};

struct Object
{
    uint8_t unknown000[0x10];
    Element* array;
    uint8_t unknown018[0x50];
    uint32_t* indices;
    int32_t count;
};

void hknpBodyManager_prefetchActiveBodies(Object* object)
{
    int64_t remaining = object->count;
    Element* array = object->array;
    if (remaining <= 0)
        return;
    uint32_t* indices = object->indices;
    do
    {
        uint32_t index = *indices;
        _mm_prefetch((const char*)&array[index], _MM_HINT_NTA);
        ++indices;
    } while (--remaining != 0);
}
}   // namespace ns_hknpBodyManager_prefetchActiveBodies

// @f4 0x1416e4b80
namespace ns_hknpBodyManager_rebuildActiveBodyArray {
struct SlotEntry {
    uint8_t unk00[0x40];
    uint8_t flags;
    uint8_t unk41[0x2b];
    int32_t tag;
    uint8_t unk70[0x08];
    int32_t index;
    uint8_t unk7c[0x14];
};

struct SlotTable {
    uint8_t unk00[0x10];
    SlotEntry* entries;
    int32_t count;
    uint8_t unk1c[0x4c];
    int32_t* output;
    int32_t outputCount;
};

void hknpBodyManager_rebuildActiveBodyArray(SlotTable* table)
{
    table->outputCount = 0;
    for (int32_t i = 0; i < table->count; ++i)
    {
        SlotEntry* entry = &table->entries[i];
        if (entry->tag + 1 != 0 && (entry->flags & 8))
        {
            entry->index = table->outputCount;
            int32_t* slot = &table->output[table->outputCount];
            if (slot)
                *slot = i;
            ++table->outputCount;
        }
    }
}
}   // namespace ns_hknpBodyManager_rebuildActiveBodyArray

// @f4 0x1416e4be0
namespace ns_hknpBodyManager_rebuildBodyIdToCellIndexMap {
struct Slot
{
    char pad00[0x40];
    uint32_t flags;         // 0x40
    char pad44[0x24];
    int index;              // 0x68
    uint32_t link;             // 0x6c
    char pad70[0x20];
};

struct Entry
{
    char pad00[0x3e];
    uint8_t value;          // 0x3e
    char pad3f[0x41];
};

struct Table
{
    char pad00[8];
    Entry* entries;   // 0x08
};

struct Owner
{
    char pad00[8];
    Table* table;     // 0x08
    Slot* slots;      // 0x10
    int count;                  // 0x18
    char pad1c[0x5c];
    uint8_t* output;            // 0x78

    void hknpBodyManager_rebuildBodyIdToCellIndexMap();
};

void Owner::hknpBodyManager_rebuildBodyIdToCellIndexMap()
{
    for (int i = 0; i < count; ++i)
    {
        Slot& slot = slots[i];
        if (slot.link + 1 && (slot.flags & 8))
            output[i] = table->entries[slot.index].value;
    }
}
}   // namespace ns_hknpBodyManager_rebuildBodyIdToCellIndexMap

// @f4 0x1416e4c60
namespace ns_hknpBodyManager_updatePreviousAabbsOfActiveBodies {
struct Vector4
{
	__m128 m_quad;
};

// A 144-byte source record; its vector at +0x50 is gathered.
struct SourceRecord
{
	Vector4 m_vec00;
	Vector4 m_vec10;
	Vector4 m_vec20;
	Vector4 m_vec30;
	Vector4 m_vec40;
	Vector4 m_vec50;
	Vector4 m_vec60;
	Vector4 m_vec70;
	Vector4 m_vec80;
};

struct Gatherer
{
	void* m_vtable;
	unsigned long long m_unk08;
	SourceRecord* m_sources;
	unsigned long long m_unk18;
	unsigned long long m_unk20;
	Vector4* m_targets;
	unsigned long long m_unk30;
	unsigned long long m_unk38;
	unsigned long long m_unk40;
	unsigned long long m_unk48;
	unsigned long long m_unk50;
	unsigned long long m_unk58;
	unsigned long long m_unk60;
	int* m_indices;
	int m_count;

	void hknpBodyManager_updatePreviousAabbsOfActiveBodies();
};

void Gatherer::hknpBodyManager_updatePreviousAabbsOfActiveBodies()
{
	int count = m_count;
	const SourceRecord* __restrict sources = m_sources;
	Vector4* __restrict targets = m_targets;
	int i = 0;
	for (; i < count - 8; i++)
	{
		targets[m_indices[i]] = sources[m_indices[i]].m_vec50;
		_mm_prefetch((const char*)&sources[m_indices[i + 8]], _MM_HINT_NTA);
		_mm_prefetch((const char*)&targets[m_indices[i + 8]], _MM_HINT_NTA);
	}
	for (; i < count; i++)
	{
		targets[m_indices[i]] = sources[m_indices[i]].m_vec50;
	}
}
}   // namespace ns_hknpBodyManager_updatePreviousAabbsOfActiveBodies

// @f4 0x1416e4d20
namespace ns_hknpBodyManager_resetPreviousAabbsAndFlagsOfStaticBodies {
struct Body
{
	char pad00[0x40];
	uint32_t flags;             // 0x40
	char pad44[0x50 - 0x44];
	__m128 value;               // 0x50
	char pad60[0x73 - 0x60];
	uint8_t state;              // 0x73
	uint16_t extra;             // 0x74
	char pad76[0x90 - 0x76];
};

struct Link
{
	int index;                  // 0x00
	uint8_t flags;              // 0x04
	char pad05[0xc - 0x5];
};

struct World
{
	void hknpBodyManager_resetPreviousAabbsAndFlagsOfStaticBodies();

	char pad00[0x10];
	Body* bodies;     // 0x10
	char pad18[0x28 - 0x18];
	__m128i* output;            // 0x28
	char pad30[0x88 - 0x30];
	Link* links;      // 0x88
	int linkCount;              // 0x90
};

void World::hknpBodyManager_resetPreviousAabbsAndFlagsOfStaticBodies()
{
	Body* body = bodies;
	__m128i* out = output;
	int count = linkCount;
	for (int i = 0; i < count; ++i)
	{
		if (links[i].flags & 0x20)
		{
			int index = links[i].index;
			uint32_t f = body[index].flags;
			if (f & 1)
			{
				__m128 value = body[index].value;
				f &= 0xffffc3ff;
				body[index].extra = 0;
				body[index].state = 0;
				out[index] = *(__m128i*)&value;
				body[index].flags = f;
			}
		}
	}
}
}   // namespace ns_hknpBodyManager_resetPreviousAabbsAndFlagsOfStaticBodies

// @f4 0x1416e4db0
namespace ns_hknpBodyManager_checkConsistency {
// Does nothing (an empty override or callback).
void hknpBodyManager_checkConsistency()
{
}
}   // namespace ns_hknpBodyManager_checkConsistency

// @f4 0x1416e4dc0
namespace ns_hknpBodyManager_ScheduledBodyChange_clear {
struct Object
{
	volatile unsigned int u0;
	volatile unsigned short u4;
	char pad06[0x2];
	volatile unsigned int u8;
};


void hknpBodyManager_ScheduledBodyChange_clear(Object* apThis)
{
	apThis->u0 = 0x7fffffff;
	apThis->u8 = 0x7fffffff;
	apThis->u4 = 0;
}
}   // namespace ns_hknpBodyManager_ScheduledBodyChange_clear

// @f4 0x1416e4de0
namespace ns_hknpBodyManager_addActiveBodyGroup {
struct hknpBodyId
{
    unsigned int m_value;
};

struct hknpMotionId
{
    unsigned int m_value;
};

class hknpBody
{
public:
    char m_transformAndBounds[0x40];
    unsigned int m_flags;
    char m_properties[0x20];
    hknpBodyId m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    unsigned int m_broadPhaseId;
    char m_collisionData[8];
    unsigned int m_activeListIndex;
    char m_remainingData[0x14];
};

class hknpMotion
{
public:
    char m_motionState[0x3e];
    unsigned char m_cellIndex;
    char m_remainingState[0x41];
};

class hknpMotionManager
{
public:
    void addActiveMotion(hknpMotion& motion, hknpMotionId motionId);

    void* m_world;
    hkArray<hknpMotion> m_motions;
};

class hknpBodyManager
{
protected:
    void addActiveBodyGroup(hknpBodyId firstId);

    void* m_world;
    hknpMotionManager* m_motionManager;
    hkArray<hknpBody> m_bodies;
    char m_bodyStorage[0x48];
    hkArray<hknpBodyId> m_activeBodyIds;
    hkArray<unsigned char> m_bodyIdToCellIndexMap;
};

// src: PC_PDB_2019 0x1416e4de0
void hknpBodyManager::addActiveBodyGroup(hknpBodyId firstId)
{
    hknpBodyId bodyId = firstId;
    hknpMotionId motionId = m_bodies[firstId.m_value].m_motionId;
    hknpMotion& motion = m_motionManager->m_motions[motionId.m_value];

    do
    {
        hknpBody& body = m_bodies[bodyId.m_value];
        if (body.m_broadPhaseId + 1u != 0)
        {
            body.m_flags |= 8;
            body.m_activeListIndex = m_activeBodyIds.getSize();
            m_activeBodyIds.pushBackUnchecked(bodyId);
            m_bodyIdToCellIndexMap[bodyId.m_value] = motion.m_cellIndex;
        }
        else
        {
            body.m_activeListIndex = 0x7fffffffu;
        }
        bodyId = body.m_nextAttachedBodyId;
    } while (bodyId.m_value != firstId.m_value);

    m_motionManager->addActiveMotion(motion, motionId);
}
}   // namespace ns_hknpBodyManager_addActiveBodyGroup

// @f4 0x1416e4e80
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpBodyManager_removeActiveBodyGroup {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hknpBodyManager::removeActiveBodyGroup (0x1416e4e80, 127 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ?removeActiveBodyGroup@hknpBodyManager@@IEAAXUhknpBodyId@@@Z
// signature:  protected: void __cdecl hknpBodyManager::removeActiveBodyGroup(struct hknpBodyId)
// params:     hknpBodyId firstId
// locals:     (none)  (names only: the PDB facts carry no local types)
// inlined:    (none recorded)
// object:     hknpBodyManager.obj  (module hknpBodyManager.obj, compiler 17.0.61030.0, build_diff identical, tier high)
// source:     Havok/Physics/Physics/Dynamics/Body/hknpBodyManager.cpp
// flags:      -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_PHYSICS_BUILD HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION HK_DISABLE_OLD_VECTOR4_INTERFACE _UNICODE UNICODE
// class hdr:  havok/source/physics/physics/dynamics/body/hknpbodymanager.h:23
// types:      9 defined here, 8 forward-declared, 2 enums
// enums:      hknpBody::SpuFlagsEnum, hknpBodyManager::ScheduledBodyFlagsEnum (no class record: taken as enums, 4 bytes; enumerators not in the facts)
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

struct hkAabb16;
class hknpBody;
struct hknpBodyId;
struct hknpBodyIdBaseDiscriminant;
class hknpBodyManager;
struct hknpBodyQualityId;
struct hknpBodyQualityIdBaseDiscriminant;
struct hknpCollisionFlags;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
struct hknpMotionId;
struct hknpMotionIdBaseDiscriminant;
class hknpMotionManager;
class hknpShape;
class hknpWorld;
// havok/source/physics/physics/dynamics/body/hknpbodyid.h:18  (size 0x4)
struct hknpBodyId : public hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>
{
};
// havok/source/physics/physics/dynamics/body/hknpbodymanager.h:23  (size 0xc8)
class hknpBodyManager
{
public:
protected:
    void removeSingleBodyFromActiveList(hknpBodyId id);
public:
    struct PropertyBuffer;
    struct ScheduledBodyChange;
    enum ScheduledBodyFlagsEnum {};   // enumerators are not in the PDB facts
    // havok/source/physics/physics/dynamics/body/hknpbodymanager.h:232  (size 0xc)
    struct ScheduledBodyChange
    {
        hknpBodyId m_bodyId;   // 0x0
        hkFlags<hknpBodyManager::ScheduledBodyFlagsEnum,unsigned short> m_scheduledBodyFlags;   // 0x4
        unsigned int m_pendingAddIndex;   // 0x8
    };
protected:
    void removeActiveBodyGroup(hknpBodyId firstId);   // the target
public:
    hknpWorld* m_world;   // 0x0
    hknpMotionManager* m_motionManager;   // 0x8
    hkArray<hknpBody,hkContainerHeapAllocator> m_bodies;   // 0x10
    hkBool m_bodyBufferIsUserOwned;   // 0x20
    hknpBodyId m_firstFreeBodyId;   // 0x24
    hkArray<hkAabb16,hkContainerHeapAllocator> m_previousAabbs;   // 0x28
    hkArray<hkStringPtr,hkContainerHeapAllocator> m_bodyNames;   // 0x38
    hkMap<unsigned short,hknpBodyManager::PropertyBuffer *,hkMapOperations<unsigned short>,hkContainerHeapAllocator> m_propertyMap;   // 0x48
    unsigned int m_numAllocatedBodies;   // 0x58
    unsigned int m_numMarkedBodies;   // 0x5c
    unsigned int m_peakBodyIndex;   // 0x60
    hkArray<hknpBodyId,hkContainerHeapAllocator> m_activeBodyIds;   // 0x68
    hkArray<unsigned char,hkContainerHeapAllocator> m_bodyIdToCellIndexMap;   // 0x78
    hkArray<hknpBodyManager::ScheduledBodyChange,hkContainerHeapAllocator> m_scheduledBodyChanges;   // 0x88
    hkArray<unsigned int,hkContainerHeapAllocator> m_scheduledBodyChangeIndices;   // 0x98
    hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodiesToAddAsActive;   // 0xa8
    hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodiesToAddAsInactive;   // 0xb8
};
// havok/source/common/base/types/geometry/aabb16/hkaabb16.h:19  (size 0x10)
struct hkAabb16
{
    unsigned short m_min[3];   // 0x0
    unsigned short m_key;   // 0x6
    unsigned short m_max[3];   // 0x8
    unsigned short m_key1;   // 0xe
};
// havok/source/physics/physics/dynamics/body/hknpbodyqualityid.h:18  (size 0x1)
struct hknpBodyQualityId : public hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>
{
};
// havok/source/physics/physics/collide/hknpcollisionflags.h:20  (size 0x4)
struct hknpCollisionFlags : public hkFlags<void,int>
{
};
// havok/source/physics/physics/dynamics/material/hknpmaterialid.h:18  (size 0x2)
struct hknpMaterialId : public hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>
{
};
// havok/source/physics/physics/dynamics/motion/hknpmotionid.h:18  (size 0x4)
struct hknpMotionId : public hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>
{
};
// havok/source/physics/physics/dynamics/body/hknpbody.h:33  (size 0x90)
class hknpBody
{
public:
    enum SpuFlagsEnum {};   // enumerators are not in the PDB facts
    hkTransformf m_transform;   // 0x0
    hknpCollisionFlags m_flags;   // 0x40
    unsigned int m_collisionFilterInfo;   // 0x44
    const hknpShape* m_shape;   // 0x48
    hkAabb16 m_aabb;   // 0x50
    hknpBodyId m_id;   // 0x60
    hknpBodyId m_nextAttachedBodyId;   // 0x64
    hknpMotionId m_motionId;   // 0x68
    unsigned int m_broadPhaseId;   // 0x6c
    hknpMaterialId m_materialId;   // 0x70
    hknpBodyQualityId m_qualityId;   // 0x72
    unsigned char m_timAngle;   // 0x73
    unsigned short m_maxTimDistance;   // 0x74
    unsigned short m_maxContactDistance;   // 0x76
    unsigned int m_indexIntoActiveListOrDeactivatedIslandId;   // 0x78
    hkHalf m_radiusOfComCenteredBoundingSphere;   // 0x7c
    hkFlags<hknpBody::SpuFlagsEnum,unsigned char> m_spuFlags;   // 0x7e
    unsigned char m_shapeSizeDiv16;   // 0x7f
    hkPackedUnitVector<4> m_motionToBodyRotation;   // 0x80
    unsigned __int64 m_userData;   // 0x88
};

// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.
typedef hknpBodyManager hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 200 ? 1 : -1];
typedef char hkl_off0_m_world[offsetof(hkl_t0, m_world) == 0 ? 1 : -1];
typedef char hkl_off0_m_motionManager[offsetof(hkl_t0, m_motionManager) == 8 ? 1 : -1];
typedef char hkl_off0_m_bodies[offsetof(hkl_t0, m_bodies) == 16 ? 1 : -1];
typedef char hkl_off0_m_bodyBufferIsUserOwned[offsetof(hkl_t0, m_bodyBufferIsUserOwned) == 32 ? 1 : -1];
typedef char hkl_off0_m_firstFreeBodyId[offsetof(hkl_t0, m_firstFreeBodyId) == 36 ? 1 : -1];
typedef char hkl_off0_m_previousAabbs[offsetof(hkl_t0, m_previousAabbs) == 40 ? 1 : -1];
typedef char hkl_off0_m_bodyNames[offsetof(hkl_t0, m_bodyNames) == 56 ? 1 : -1];
typedef char hkl_off0_m_propertyMap[offsetof(hkl_t0, m_propertyMap) == 72 ? 1 : -1];
typedef char hkl_off0_m_numAllocatedBodies[offsetof(hkl_t0, m_numAllocatedBodies) == 88 ? 1 : -1];
typedef char hkl_off0_m_numMarkedBodies[offsetof(hkl_t0, m_numMarkedBodies) == 92 ? 1 : -1];
typedef char hkl_off0_m_peakBodyIndex[offsetof(hkl_t0, m_peakBodyIndex) == 96 ? 1 : -1];
typedef char hkl_off0_m_activeBodyIds[offsetof(hkl_t0, m_activeBodyIds) == 104 ? 1 : -1];
typedef char hkl_off0_m_bodyIdToCellIndexMap[offsetof(hkl_t0, m_bodyIdToCellIndexMap) == 120 ? 1 : -1];
typedef char hkl_off0_m_scheduledBodyChanges[offsetof(hkl_t0, m_scheduledBodyChanges) == 136 ? 1 : -1];
typedef char hkl_off0_m_scheduledBodyChangeIndices[offsetof(hkl_t0, m_scheduledBodyChangeIndices) == 152 ? 1 : -1];
typedef char hkl_off0_m_bodiesToAddAsActive[offsetof(hkl_t0, m_bodiesToAddAsActive) == 168 ? 1 : -1];
typedef char hkl_off0_m_bodiesToAddAsInactive[offsetof(hkl_t0, m_bodiesToAddAsInactive) == 184 ? 1 : -1];
typedef hknpBodyId hkl_t1;
typedef char hkl_size1[sizeof(hkl_t1) == 4 ? 1 : -1];
typedef hknpBody hkl_t2;
typedef char hkl_size2[sizeof(hkl_t2) == 144 ? 1 : -1];
typedef char hkl_off2_m_transform[offsetof(hkl_t2, m_transform) == 0 ? 1 : -1];
typedef char hkl_off2_m_flags[offsetof(hkl_t2, m_flags) == 64 ? 1 : -1];
typedef char hkl_off2_m_collisionFilterInfo[offsetof(hkl_t2, m_collisionFilterInfo) == 68 ? 1 : -1];
typedef char hkl_off2_m_shape[offsetof(hkl_t2, m_shape) == 72 ? 1 : -1];
typedef char hkl_off2_m_aabb[offsetof(hkl_t2, m_aabb) == 80 ? 1 : -1];
typedef char hkl_off2_m_id[offsetof(hkl_t2, m_id) == 96 ? 1 : -1];
typedef char hkl_off2_m_nextAttachedBodyId[offsetof(hkl_t2, m_nextAttachedBodyId) == 100 ? 1 : -1];
typedef char hkl_off2_m_motionId[offsetof(hkl_t2, m_motionId) == 104 ? 1 : -1];
typedef char hkl_off2_m_broadPhaseId[offsetof(hkl_t2, m_broadPhaseId) == 108 ? 1 : -1];
typedef char hkl_off2_m_materialId[offsetof(hkl_t2, m_materialId) == 112 ? 1 : -1];
typedef char hkl_off2_m_qualityId[offsetof(hkl_t2, m_qualityId) == 114 ? 1 : -1];
typedef char hkl_off2_m_timAngle[offsetof(hkl_t2, m_timAngle) == 115 ? 1 : -1];
typedef char hkl_off2_m_maxTimDistance[offsetof(hkl_t2, m_maxTimDistance) == 116 ? 1 : -1];
typedef char hkl_off2_m_maxContactDistance[offsetof(hkl_t2, m_maxContactDistance) == 118 ? 1 : -1];
typedef char hkl_off2_m_indexIntoActiveListOrDeactivatedIslandId[offsetof(hkl_t2, m_indexIntoActiveListOrDeactivatedIslandId) == 120 ? 1 : -1];
typedef char hkl_off2_m_radiusOfComCenteredBoundingSphere[offsetof(hkl_t2, m_radiusOfComCenteredBoundingSphere) == 124 ? 1 : -1];
typedef char hkl_off2_m_spuFlags[offsetof(hkl_t2, m_spuFlags) == 126 ? 1 : -1];
typedef char hkl_off2_m_shapeSizeDiv16[offsetof(hkl_t2, m_shapeSizeDiv16) == 127 ? 1 : -1];
typedef char hkl_off2_m_motionToBodyRotation[offsetof(hkl_t2, m_motionToBodyRotation) == 128 ? 1 : -1];
typedef char hkl_off2_m_userData[offsetof(hkl_t2, m_userData) == 136 ? 1 : -1];
typedef hknpCollisionFlags hkl_t3;
typedef char hkl_size3[sizeof(hkl_t3) == 4 ? 1 : -1];
typedef hkAabb16 hkl_t4;
typedef char hkl_size4[sizeof(hkl_t4) == 16 ? 1 : -1];
typedef char hkl_off4_m_min[offsetof(hkl_t4, m_min) == 0 ? 1 : -1];
typedef char hkl_off4_m_key[offsetof(hkl_t4, m_key) == 6 ? 1 : -1];
typedef char hkl_off4_m_max[offsetof(hkl_t4, m_max) == 8 ? 1 : -1];
typedef char hkl_off4_m_key1[offsetof(hkl_t4, m_key1) == 14 ? 1 : -1];
typedef hknpMotionId hkl_t5;
typedef char hkl_size5[sizeof(hkl_t5) == 4 ? 1 : -1];
typedef hknpMaterialId hkl_t6;
typedef char hkl_size6[sizeof(hkl_t6) == 2 ? 1 : -1];
typedef hknpBodyQualityId hkl_t7;
typedef char hkl_size7[sizeof(hkl_t7) == 1 ? 1 : -1];
typedef hknpBodyManager::ScheduledBodyChange hkl_t8;
typedef char hkl_size8[sizeof(hkl_t8) == 12 ? 1 : -1];
typedef char hkl_off8_m_bodyId[offsetof(hkl_t8, m_bodyId) == 0 ? 1 : -1];
typedef char hkl_off8_m_scheduledBodyFlags[offsetof(hkl_t8, m_scheduledBodyFlags) == 4 ? 1 : -1];
typedef char hkl_off8_m_pendingAddIndex[offsetof(hkl_t8, m_pendingAddIndex) == 8 ? 1 : -1];

// src: PC_PDB_2019 0x1416e4e80
// hknpMotionManager and hknpMotion are only forward-declared in the layout: stand-ins with the field the call reaches.
class hknpMotion
{
public:
    unsigned char m_bytes[128];
};

class hknpMotionManager
{
public:
    unsigned char m_reserved[8];
    hknpMotion* m_motions;   // 0x8
    void removeActiveMotion(hknpMotion& motion, hknpMotionId id);
};

void hknpBodyManager::removeActiveBodyGroup(hknpBodyId firstId)
{
    hknpBodyId current = firstId;
    do
    {
        hknpBody& body = m_bodies[current.value()];
        if ((int)body.m_broadPhaseId + 1 != 0)
        {
            removeSingleBodyFromActiveList(current);
        }
        current = body.m_nextAttachedBodyId;
    } while (current.value() != firstId.value());
    const int firstIndex = (int)firstId.value();
    const hknpMotionId motionId = m_bodies[firstIndex].m_motionId;
    m_motionManager->removeActiveMotion(m_motionManager->m_motions[(int)motionId.value()], motionId);
}
}   // namespace ns_hknpBodyManager_removeActiveBodyGroup
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416e4f10
namespace ns_hknpBodyManager_addSingleBodyToActiveGroup {
// src: PC_PDB_2019 0x1416e4f10
template <class T, T INVALID, class D> struct hkHandle
{
    T value() const { return m_value; }
    T m_value;
};
struct hknpBodyIdBaseDiscriminant {};
struct hknpBodyId : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant> {};

template <class T> class hkArray
{
public:
    T& operator[](int i) { return m_data[i]; }
    int getSize() const { return m_size; }
    void pushBackUnchecked(const T& e)
    {
        new (m_data + m_size) T(e);
        m_size++;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hknpBody
{
    char pad00[0x40];
    unsigned int m_flags;                                 // +0x40
    char pad44[0x24];
    int m_motionId;                                       // +0x68
    char pad6c[0x0c];
    unsigned int m_indexIntoActiveListOrDeactivatedIslandId; // +0x78
    char pad7c[0x14];
};

struct hknpMotion
{
    char pad00[0x3e];
    unsigned char m_cellIndex; // +0x3e
    char pad3f[0x41];
};

class hknpMotionManager
{
public:
    char pad00[0x8];
    hkArray<hknpMotion> m_motions; // +0x08
};

class hknpBodyManager
{
public:
    void addSingleBodyToActiveGroup(hknpBodyId bodyId);
    void* m_world;                                   // +0x00
    hknpMotionManager* m_motionManager;              // +0x08
    hkArray<hknpBody> m_bodies;                      // +0x10
    char pad20[0x48];
    hkArray<hknpBodyId> m_activeBodyIds;             // +0x68
    hkArray<unsigned char> m_bodyIdToCellIndexMap;   // +0x78
};

void hknpBodyManager::addSingleBodyToActiveGroup(hknpBodyId bodyId)
{
    hknpBody& body = m_bodies[(int)bodyId.value()];
    body.m_flags |= 0x1008;
    body.m_indexIntoActiveListOrDeactivatedIslandId = m_activeBodyIds.getSize();
    m_activeBodyIds.pushBackUnchecked(bodyId);
    const hknpMotion& motion = m_motionManager->m_motions[body.m_motionId];
    m_bodyIdToCellIndexMap[(int)bodyId.value()] = motion.m_cellIndex;
}
}   // namespace ns_hknpBodyManager_addSingleBodyToActiveGroup

// @f4 0x1416e4f80
namespace ns_hknpBodyManager_addBodyGroupToActiveGroup {
struct Node
{
    char pad00[0x40];
    uint32_t flags;             // 0x40
    char pad44[0x60 - 0x44];
    int32_t id;                 // 0x60
    int32_t next;               // 0x64
    int32_t item;               // 0x68
    char pad6c[0x78 - 0x6c];
    int32_t order;              // 0x78
    char pad7c[0x90 - 0x7c];
};

struct Item
{
    char pad00[0x3e];
    uint8_t value;              // 0x3e
    char pad3f[0x80 - 0x3f];
};

struct Holder
{
    char pad00[8];
    Item* items;      // 0x08
};

struct NodeIndex
{
    int32_t value;
};

struct Mesh
{
    char pad00[8];
    Holder* holder;   // 0x08
    Node* nodes;      // 0x10
    char pad18[0x68 - 0x18];
    int32_t* ids;               // 0x68
    int32_t idCount;            // 0x70
    char pad74[4];
    uint8_t* bytes;             // 0x78

    void hknpBodyManager_addBodyGroupToActiveGroup(NodeIndex start);
};

void Mesh::hknpBodyManager_addBodyGroupToActiveGroup(NodeIndex start)
{
    Item* item = &holder->items[nodes[start.value].item];
    int32_t index = start.value;
    do
    {
        Node* node = &nodes[index];
        node->flags |= 0x1008;
        node->order = idCount;
        int32_t* slot = &ids[idCount];
        if (slot)
            *slot = node->id;
        ++idCount;
        bytes[node->id] = item->value;
        index = node->next;
    } while (index != start.value);
}
}   // namespace ns_hknpBodyManager_addBodyGroupToActiveGroup

// @f4 0x1416e6080
namespace ns_hkMapBase_getWithDefault_u_short_hknpBodyManager_PropertyBuffer {
struct HashEntry {
    uint16_t key;
    uint8_t pad02[6];
    void* value;
};

struct HashTable {
    void* hkMapBase_getWithDefault_u_short_hknpBodyManager_PropertyBuffer(uint16_t key, void* defaultValue) const;

    HashEntry* entries;
    uint32_t unk08;
    int32_t mask;
};

// Returns the value stored for key, or defaultValue.
void* HashTable::hkMapBase_getWithDefault_u_short_hknpBodyManager_PropertyBuffer(uint16_t key, void* defaultValue) const {
    if (mask > 0) {
        uint32_t index = ((key >> 4) * 0x9e3779b1) & mask;
        uint16_t current = entries[index].key;
        while (current != 0xffff) {
            if (current == key) {
                return entries[index].value;
            }
            index = (index + 1) & mask;
            current = entries[index].key;
        }
    }
    return defaultValue;
}
}   // namespace ns_hkMapBase_getWithDefault_u_short_hknpBodyManager_PropertyBuffer

// @f4 0x1416e6110
namespace ns_hkMapBase_hasKey_u_short {
uint64_t hkMapBase_findKey_u_short(uint64_t, uint32_t);

uint64_t hkMapBase_hasKey_u_short(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t callResult1 = hkMapBase_findKey_u_short(arg1, static_cast<uint32_t>(static_cast<uint16_t>(arg3)));
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    *reinterpret_cast<uint8_t*>(arg2) = static_cast<uint8_t>(static_cast<int32_t>(static_cast<uint32_t>(callResult1)) <= static_cast<int32_t>(value2));
    return arg2;
}
}   // namespace ns_hkMapBase_hasKey_u_short

// @f4 0x1416e6150
namespace ns_hkMapBase_init_hknpBodyManager {
struct Entry
{
    uint16_t unknown000;
    uint8_t unknown002[0xe];
};

struct Result
{
    Entry* entries;
    uint32_t unknown008;
    uint32_t unknown00c;
};

void hkMapBase_init_hknpBodyManager(Result* result, Entry* entries, uint32_t byteCount)
{
    int32_t count = byteCount >> 4;
    result->entries = entries;
    result->unknown008 = 0x80000000;
    uint64_t remaining = count;
    result->unknown00c = count - 1;
    if (count > 0)
    {
        uint64_t index = 0;
        do
        {
            result->entries[index].unknown000 = 0xffff;
            ++index;
            --remaining;
        } while (remaining != 0);
    }
}
}   // namespace ns_hkMapBase_init_hknpBodyManager

// @f4 0x1416e61a0
namespace ns_hkMapBase_insert_hkMemoryAllocator_u_short_hknpBodyManager_PropertyBuffer {
// Reference: FNV hkarrayutil.cpp open-addressed map insertion; target ushort keys and 64-bit values.
struct Allocator;
struct Entry {unsigned short key,field2;unsigned int field4;unsigned __int64 value;};
struct Map {Entry* entries;int countFlags,mask;void hkMapBase_resizeTable_hknpBodyManager(int*,Allocator&,int);int hkMapBase_insert_hkMemoryAllocator_u_short_hknpBodyManager_PropertyBuffer(Allocator&,unsigned short,unsigned __int64);};
int Map::hkMapBase_insert_hkMemoryAllocator_u_short_hknpBodyManager_PropertyBuffer(Allocator& allocator,unsigned short key,unsigned __int64 value){int count=countFlags&0x7fffffff;if(count+count>mask){int result;hkMapBase_resizeTable_hknpBodyManager(&result,allocator,mask+mask+2);}unsigned int i;int newKey=1;for(i=((unsigned int)(key>>4)*0x9e3779b1)&mask;entries[i].key!=0xffff;i=(i+1)&mask){if(entries[i].key==key){newKey=0;break;}}countFlags+=newKey;entries[i].key=key;entries[i].value=value;return newKey;}
}   // namespace ns_hkMapBase_insert_hkMemoryAllocator_u_short_hknpBodyManager_PropertyBuffer

// @f4 0x1416e6270
namespace ns_hkMapBase_isOk_hknpBodyManager {
// src: Havok (hkBool: a bool stored in a char)
class hkBool
{
public:
    hkBool(bool b) : m_bool((char)b) {}

    char m_bool;
};

// src: Havok (hkMapOperations<K>: keys of all ones are empty slots)
template <typename KEY>
struct hkMapOperations
{
    static unsigned hash(KEY key, unsigned mod) { return (unsigned(key) >> 4) * 2654435761U & mod; }
    static void invalidate(KEY& key) { key = KEY(-1); }
    static int isValid(KEY key) { return key != KEY(-1); }
    static int equal(KEY key0, KEY key1) { return key0 == key1; }
};

// src: Havok (hkMapBase<KEY, VAL, OPS>, open-addressing hash map)
template <typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    hkBool isOk() const;

    Pair* m_elem;      // 00
    int m_numElems;    // 08
    int m_hashMod;     // 0c
};

template <typename KEY, typename VAL, typename OPS>
// Walks the table: counts the used slots and checks every key can be found again from its hash slot.
hkBool hkMapBase<KEY, VAL, OPS>::isOk() const
{
    int count = 0;
    int i;
    for (i = 0; i <= m_hashMod; ++i)
        count += OPS::isValid(m_elem[i].key);

    for (i = 0; i <= m_hashMod; ++i)
    {
        if (OPS::isValid(m_elem[i].key))
        {
            unsigned j = OPS::hash(m_elem[i].key, m_hashMod);
            while (!OPS::equal(m_elem[j].key, m_elem[i].key))
                j = (j + 1) & m_hashMod;
        }
    }
    return true;
}

// src: PC_PDB_2019 (hknpBodyManager::PropertyBuffer)
class hknpBodyManager
{
public:
    struct PropertyBuffer;
};

// src: PC_PDB_2019 0x1416e6270
template hkBool hkMapBase<unsigned short, hknpBodyManager::PropertyBuffer*, hkMapOperations<unsigned short> >::isOk() const;
}   // namespace ns_hkMapBase_isOk_hknpBodyManager

// @f4 0x1416e6360
namespace ns_hkMapBase_remove_u_short {
// The container this function works on: an open-addressed table whose buckets are 16 bytes
// (a 16-bit key at +0, where 0xffff marks an empty bucket, and a payload at +8), with an
// entry count at +8 and the bucket mask at +0xC. Both helpers reach for those fields, and
// this function compares the lookup's result against the mask. Modelling: nothing in the
// executable names this type, the pack carries no class, and only the fields used here are
// declared.
struct KeyTable
{
    void* entries;
    int count;
    int mask;
};

// Finds the bucket holding a key. The helper widens its answer to 64 bits on the path where
// the key is absent, which is why the bucket is carried around at that width here, and it
// answers with one past the last bucket index when there is no such key.
unsigned long long hkMapBase_findKey_u_short(KeyTable* table, unsigned short key);

// Takes the entry in the given bucket out of the table, closing the gap behind it. The
// caller hands the bucket over at the full width of the lookup's answer; inside, only the
// low 32 bits are used as an index.
void hkMapBase_remove_hknpBodyManager(KeyTable* table, unsigned long long bucket);

// Removes a key from the table and reports through the caller's word whether the key was
// missing: 0 once the entry has been taken out, 1 when there was nothing to remove. The
// caller's word is also what comes back.
//
// src: hkMapBase_remove_u_short - nothing in the executable names it: no symbol at this address, no
// string or fourcc loaded here, no vtable pointing at it, and its only caller is unnamed too.
unsigned int* hkMapBase_remove_u_short(KeyTable* table, unsigned int* report, unsigned short key)
{
    unsigned long long bucket = hkMapBase_findKey_u_short(table, key);
    if ((int)bucket <= table->mask)
    {
        hkMapBase_remove_hknpBodyManager(table, bucket);
        *report = 0;
        return report;
    }

    *report = 1;
    return report;
}
}   // namespace ns_hkMapBase_remove_u_short

// @f4 0x1416e63c0
namespace ns_hkMapBase_remove_hknpBodyManager {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;

template<typename KEY>
struct hkMapOperations
{
    static hkUint32 hash(KEY key, hkUint32 mod)
    {
        return hkUint32(hkUlong(key) >> 4) * 2654435761U & mod;
    }

    static void invalidate(KEY& key)
    {
        key = KEY(-1);
    }

    static hkBool32 isValid(KEY key)
    {
        return key != KEY(-1);
    }

    static hkBool32 equal(KEY key0, KEY key1)
    {
        return key0 == key1;
    }
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    typedef class Dummy* Iterator;

    // Removes the entry at it, shifting later entries of the same run back to close the gap.
    // src: PC_PDB_2019 0x1416e63c0
    void remove(Iterator it)
    {
        hkUint32 i = static_cast<hkUint32>(reinterpret_cast<hkUlong>(it));

        --m_numElems;
        OPS::invalidate(m_elem[i].key);

        // find lowest free slot
        hkUint32 lo = (i + m_hashMod) & m_hashMod;
        while (OPS::isValid(m_elem[lo].key))
        {
            lo = (lo + m_hashMod) & m_hashMod;
        }
        lo = (lo + 1) & m_hashMod;

        // the slot which has become empty
        hkUint32 empty = i;

        // shift up, closing any gaps we find
        for (i = (i + 1) & m_hashMod; OPS::isValid(m_elem[i].key); i = (i + 1) & m_hashMod)
        {
            hkUint32 hash = OPS::hash(m_elem[i].key, m_hashMod);
            if ((i >= lo) && (hash > empty))
            {
                continue;
            }
            else if ((i < empty) && (hash > empty || hash <= i))
            {
                continue;
            }
            else if (hash > empty && hash < lo)
            {
                continue;
            }
            m_elem[empty].key = m_elem[i].key;
            m_elem[empty].val = m_elem[i].val;
            OPS::invalidate(m_elem[i].key);
            empty = i;
        }
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

class hknpBodyManager
{
public:
    struct PropertyBuffer;
};

template void hkMapBase<unsigned short, hknpBodyManager::PropertyBuffer*, hkMapOperations<unsigned short> >::remove(Dummy* it);
}   // namespace ns_hkMapBase_remove_hknpBodyManager

// @f4 0x1416e64b0
namespace ns_hkArray_hknpBodyId_hkContainerHeapAllocator_reserve {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray32 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* hkArray_hknpBodyId_hkContainerHeapAllocator_reserve(hkArray32* self, int32_t* res, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, hkContainerHeapAllocator_s_alloc, self, (numElem < cap2) ? cap2 : numElem, 4);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArray_hknpBodyId_hkContainerHeapAllocator_reserve

// @f4 0x1416e6520
namespace ns_hkMapBase_reserve_hknpBodyManager {
void* hkMapBase_resizeTable_hknpBodyManager(void* a1, int* out, void* a2, int cap);

void* hkMapBase_reserve_hknpBodyManager(void* a1, void* a2, int a3)
{
    int n = a3 * 2;
    int cap = 8;
    while (cap < n)
        cap *= 2;
    int out;
    return hkMapBase_resizeTable_hknpBodyManager(a1, &out, a2, cap);
}
}   // namespace ns_hkMapBase_reserve_hknpBodyManager

// @f4 0x1416e6550
namespace ns_hkMapBase_resizeTable_hknpBodyManager {
// src: PC_PDB_2019 0x1416e6550 hkMapBase<u16,PropertyBuffer*,...>::resizeTable
struct hkResult { int res; };
struct hkAllocObj;
struct hkAllocVT { void* v0; void* (*bufAlloc)(hkAllocObj*, int); void (*bufFree)(hkAllocObj*, void*, int); };
struct hkAllocObj { hkAllocVT* vt; };
struct hkPair { uint16_t key; uint64_t value; };
struct hkMapU16 { hkPair* m_elem; int m_numElems; int m_hashMod; };
void hkMapBase_insert_hkMemoryAllocator_u_short_hknpBodyManager_PropertyBuffer(hkMapU16* self, hkAllocObj* alloc, uint16_t key, uint64_t value);
hkResult* hkMapBase_resizeTable_hknpBodyManager(hkMapU16* self, hkResult* ret, hkAllocObj* alloc, int newcap)
{
  int flags = self->m_numElems;
  int hashMod = self->m_hashMod;
  hkPair* oldElem = self->m_elem;
  int cap = newcap > 8 ? newcap : 8;
  int numElems = flags & 0x80000000;
  int oldcap = hashMod + 1;
  hkPair* e = (hkPair*)alloc->vt->bufAlloc(alloc, cap * 16);
  if (!e) { ret->res = 1; return ret; }
  self->m_elem = e;
  for (int i = 0; i < cap; i++) self->m_elem[i].key = 0xffff;
  self->m_numElems = 0;
  self->m_hashMod = cap - 1;
  for (int i = 0; i < oldcap; i++) {
    if (oldElem[i].key != 0xffff) hkMapBase_insert_hkMemoryAllocator_u_short_hknpBodyManager_PropertyBuffer(self, alloc, oldElem[i].key, oldElem[i].value);
  }
  if (!numElems) alloc->vt->bufFree(alloc, oldElem, oldcap * 16);
  ret->res = 0;
  return ret;
}
}   // namespace ns_hkMapBase_resizeTable_hknpBodyManager

// @f4 0x1416e66b0
namespace ns_hkArray_hkAabb16_hkContainerHeapAllocator_setSize {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray16 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void hkArray_hkAabb16_hkContainerHeapAllocator_setSize(hkArray16* self, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int32_t res;
        int cap2 = cap + cap;
        hkArrayUtil_reserve(&res, hkContainerHeapAllocator_s_alloc, self, (numElem < cap2) ? cap2 : numElem, 0x10);
    }
    self->m_size = numElem;
}
}   // namespace ns_hkArray_hkAabb16_hkContainerHeapAllocator_setSize

// @f4 0x1416e6710
namespace ns_hkArray_hkStringPtr_hkContainerHeapAllocator_setSize_int_hkStringPtr {
struct Elem {
    void* ptr;
};

struct hkArray {
    Elem* data;        // 0x00
    int32_t size;                // 0x08
    uint32_t capacityAndFlags;   // 0x0c
};

extern char hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(uint32_t* result, void* info, hkArray* self, int newCapacity, int elemSize);
void hkStringPtr_ctor_hkStringPtr(Elem* self, const Elem* other) throw();
void hkStringPtr_dtor(Elem* self) throw();

void hkArray_hkStringPtr_hkContainerHeapAllocator_setSize(hkArray* self, int newSize, const Elem* fill)
{
    int capacity = self->capacityAndFlags & 0x3fffffff;
    if (capacity < newSize)
    {
        int grown = capacity * 2;
        int newCapacity = newSize < grown ? grown : newSize;
        uint32_t result;
        hkArrayUtil_reserve(&result, &hkContainerHeapAllocator_s_alloc, self, newCapacity, 8);
    }
    int last = self->size - newSize - 1;
    Elem* tail = self->data + newSize;
    for (int i = last; i >= 0; --i)
        hkStringPtr_dtor(&tail[i]);
    int oldSize = self->size;
    int count = newSize - oldSize;
    Elem* e = self->data + oldSize;
    if (count > 0) {
        uint64_t n = (uint32_t)count;
        do {
            if (e)
                hkStringPtr_ctor_hkStringPtr(e, fill);
            ++e;
            --n;
        } while (n != 0);
    }
    self->size = newSize;
}
}   // namespace ns_hkArray_hkStringPtr_hkContainerHeapAllocator_setSize_int_hkStringPtr

// @f4 0x1416e67e0
namespace ns_hkMapBase_tryInsert_hknpBodyManager {
class hkMemoryAllocator;
struct hknpBodyManager { struct PropertyBuffer; };

struct hkResult
{
    int m_enum;
    hkResult() {}
    hkResult(int e) : m_enum(e) {}
};

template <typename K, typename V, typename Ops>
class hkMapBase
{
public:
    unsigned int tryInsert(hkMemoryAllocator& alloc, K key, V val, hkResult& res);
    unsigned int insert(hkMemoryAllocator& alloc, K key, V val);

protected:
    hkResult resizeTable(hkMemoryAllocator& alloc, int numElems);

public:
    void* m_elem;
    unsigned int m_numElems;
    unsigned int m_hashMod;
};

template <typename K> struct hkMapOperations {};

// src: PC_PDB_2019 0x1416e67e0
template <>
unsigned int hkMapBase<unsigned short, hknpBodyManager::PropertyBuffer*, hkMapOperations<unsigned short> >::tryInsert(hkMemoryAllocator& alloc, unsigned short key, hknpBodyManager::PropertyBuffer* val, hkResult& res)
{
    if ((int)((m_numElems & 0x7fffffff) * 2) > (int)m_hashMod)
    {
        res = resizeTable(alloc, m_hashMod * 2 + 2);
        if (res.m_enum != 0)
            return 0;
    }
    else
        res.m_enum = 0;
    return insert(alloc, key, val);
}
}   // namespace ns_hkMapBase_tryInsert_hknpBodyManager
