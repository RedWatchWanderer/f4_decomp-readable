// Functions of bsshader/visibility/BSPrecomputedVisibility in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiBound.h"
#include "MemoryManager.h"
#include <new>
#include <stdlib.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include <string.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "NiTransform.h"
#include "NiPoint3.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include <memory>
#include "BSSimpleList.h"
#include "Setting.h"
#include "shared/ArrayCount.h"
#include "shared/Counts.h"
#include "shared/HashMap.h"
#include "shared/LookupKey.h"
#include "shared/RefBase.h"
#include "shared/RefCountedBlock.h"
#include "NiPointer.h"
#include "shared/NiTFlags.h"
#include "NiObjectNET.h"
#include "NiAVObject.h"
#include "shared/HashEntry.h"
#include "types/NiCollisionObject.h"
#include "types/NiExtraDataContainer.h"
#include "types/NiNode.h"
#include "types/NiTimeController.h"
#include "types/ScrapHeap.h"
#include "shared/Vector3.h"
#include "enums/BSContainer.h"
#include "enums/Umbra.h"
#include "enums/Umbra_OcclusionBuffer_VisibilityTestResult.h"
#include "layout/BSTScatterTableKernel_NiAVObject_NiAVObject.h"
#include "layout/NiPointer_NiAVObject.h"

template <class L, class R> struct ArrayEqualFunctor;
namespace Umbra { class Tome; }

// @f4 0x1427acf10  bsshader/visibility/BSPrecomputedVisibility.cpp:2082
namespace ns_BSPrecomputedVisibility_InitSDM {
extern float BSPrecomputedVisibility_fAccurateOcclusionThreshold;
extern uint8_t BSPrecomputedVisibility_bPreCulledObjectsEnabled_uValue_str;
extern float BSPrecomputedVisibility_fAccurateOcclusionThresholdDefault_uValue_str;
extern void* BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData;
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_MultiCellVisibilityData[];

void* BSPrecomputedVisibility_MultiCellVisibilityData_ctor(void*);
void BSPrecomputedVisibility_BSVisDB_InitSDM();
void BSPreCulledObjects_SetWantEnabled(uint32_t);

void BSPrecomputedVisibility_InitSDM()
{
    BSPreCulledObjects_SetWantEnabled(BSPrecomputedVisibility_bPreCulledObjectsEnabled_uValue_str);
    BSPrecomputedVisibility_fAccurateOcclusionThreshold = BSPrecomputedVisibility_fAccurateOcclusionThresholdDefault_uValue_str;
    BSPrecomputedVisibility_BSVisDB_InitSDM();
    if (BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData == 0) {
        BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData = BSPrecomputedVisibility_MultiCellVisibilityData_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_MultiCellVisibilityData);
    }
}
}   // namespace ns_BSPrecomputedVisibility_InitSDM

// @f4 0x1427acf60  bsshader/visibility/BSPrecomputedVisibility.cpp:2093
namespace ns_BSPrecomputedVisibility_KillSDM {
extern void* BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData;
void BSPrecomputedVisibility_MultiCellVisibilityData_dtor(void*);
void BSPrecomputedVisibility_DoorStateData_ClearData();
void BSPrecomputedVisibility_BSVisDB_KillSDM();

void BSPrecomputedVisibility_KillSDM()
{
    BSPrecomputedVisibility_DoorStateData_ClearData();
    if (BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData != 0)
    {
        BSPrecomputedVisibility_MultiCellVisibilityData_dtor(BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData);
        BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData = 0;
    }
    BSPrecomputedVisibility_BSVisDB_KillSDM();
}
}   // namespace ns_BSPrecomputedVisibility_KillSDM

// @f4 0x1427acfa0  bsshader/visibility/BSPrecomputedVisibility.cpp:701
namespace ns_BSPrecomputedVisibility_CellVisibilityData_ctor {
struct CellVisibilityData {
    uint32_t uiRefCount;  // 00
    void* pUmbraTome;     // 08
};

// Initializes to kind 0 with no data.
CellVisibilityData* BSPrecomputedVisibility_CellVisibilityData_ctor(CellVisibilityData* object)
{
    object->uiRefCount = 0;
    object->pUmbraTome = 0;
    return object;
}
}   // namespace ns_BSPrecomputedVisibility_CellVisibilityData_ctor

// @f4 0x1427acfc0  bsshader/visibility/BSPrecomputedVisibility.cpp:708
namespace ns_BSPrecomputedVisibility_CellVisibilityData_ctor_Umbra {
struct CellVisibilityData {
    uint32_t uiRefCount;  // 00
    void* pUmbraTome;     // 08
};

// Initializes to kind 0 with the given data.
CellVisibilityData* BSPrecomputedVisibility_CellVisibilityData_ctor_Umbra(CellVisibilityData* object, void* apUmbraTome)
{
    object->uiRefCount = 0;
    object->pUmbraTome = apUmbraTome;
    return object;
}
}   // namespace ns_BSPrecomputedVisibility_CellVisibilityData_ctor_Umbra

// @f4 0x1427acfe0  bsshader/visibility/BSPrecomputedVisibility.cpp:713
namespace ns_BSPrecomputedVisibility_CellVisibilityData_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

struct CellVisibilityData {
    char pad00[8];
    void* pUmbraTome;  // 08
};

// Frees the block at +8 on the engine heap and clears it.
void BSPrecomputedVisibility_CellVisibilityData_dtor(CellVisibilityData* object)
{
    if (object->pUmbraTome) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object->pUmbraTome, true);
        object->pUmbraTome = 0;
    }
}
}   // namespace ns_BSPrecomputedVisibility_CellVisibilityData_dtor

// @f4 0x1427ae2d0  bsshader/visibility/BSPrecomputedVisibility.cpp:1113
namespace ns_BSPrecomputedVisibility_MultiCellVisibilityData_GetQueryLaunched {
struct BSPrecomputedVisibility_MultiCellVisibilityData_GetQueryLaunched_Object;
bool BSJobs_JobList_IsSubmitted(BSPrecomputedVisibility_MultiCellVisibilityData_GetQueryLaunched_Object* object);

// Reasoned: BSJobs_JobList_IsSubmitted of the object at 0x48, or false.
struct MultiCellVisibilityData
{
    bool BSPrecomputedVisibility_MultiCellVisibilityData_GetQueryLaunched() const;

    uint8_t               unk00[0x48];
    BSPrecomputedVisibility_MultiCellVisibilityData_GetQueryLaunched_Object* pQueryJobList; // 0x48
};

bool MultiCellVisibilityData::BSPrecomputedVisibility_MultiCellVisibilityData_GetQueryLaunched() const
{
    return pQueryJobList ? BSJobs_JobList_IsSubmitted(pQueryJobList) : false;
}
}   // namespace ns_BSPrecomputedVisibility_MultiCellVisibilityData_GetQueryLaunched

// @f4 0x1427af3c0  bsshader/visibility/BSPrecomputedVisibility.cpp:2044
namespace ns_BSPrecomputedVisibility_MultiCellVisibilityData_IsDynamicObject {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

struct BSTScatterTableEntry { uint64_t Item; BSTScatterTableEntry* pNext; };

struct BSTScatterTable {
    uint8_t pad0[0x4];
    uint32_t uiSize;
    uint8_t pad8[0x8];
    BSTScatterTableEntry* pTerminator;
    uint8_t pad18[0x8];
    BSTScatterTableEntry* pTable;

    __forceinline BSTScatterTableEntry* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        BSTScatterTableEntry* result = 0;
        if (pTable) {
            BSTScatterTableEntry* e = &pTable[hash & (uiSize - 1)];
            if (e && e->pNext) {
                do {
                    if (e->Item == key) { result = e; break; }
                    e = e->pNext;
                } while (e && e != pTerminator);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x90];
    BSTScatterTable table;
};

// src: reasoned name (hash-table membership test)
bool ScatterSetContains(Owner* table, uint64_t ap3D)
{
    return table->table.find(ap3D) ? true : false;
}
}   // namespace ns_BSPrecomputedVisibility_MultiCellVisibilityData_IsDynamicObject

// @f4 0x1427afb90  bsshader/visibility/BSPrecomputedVisibility.cpp:1903
namespace ns_BSPrecomputedVisibility_MultiCellVisibilityData_Pause {
struct CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION*);

class CriticalSectionGuard
{
public:
    explicit CriticalSectionGuard(CRITICAL_SECTION* section) : section(section)
    {
        EnterCriticalSection(section);
    }
    ~CriticalSectionGuard()
    {
        if (section)
            LeaveCriticalSection(section);
    }

private:
    CRITICAL_SECTION* section;
};

// src: reasoned name; sets a state flag while holding the object's critical section.
void SetSynchronizedStateFlag(void* state)
{
    CriticalSectionGuard guard(reinterpret_cast<CRITICAL_SECTION*>(
        static_cast<char*>(state) + 8));
    *(static_cast<char*>(state) + 0x104) = true;
}
}   // namespace ns_BSPrecomputedVisibility_MultiCellVisibilityData_Pause

// @f4 0x1427afbd0  bsshader/visibility/BSPrecomputedVisibility.cpp:1911
namespace ns_BSPrecomputedVisibility_MultiCellVisibilityData_Resume {
struct MultiCellVisibilityData {
    char m_pad_0x0[0x104];
    unsigned char bIsPaused;
    void Resume();
};

void MultiCellVisibilityData::Resume() { bIsPaused = 0; }
}   // namespace ns_BSPrecomputedVisibility_MultiCellVisibilityData_Resume

// @f4 0x1427afbe0  bsshader/visibility/BSPrecomputedVisibility.cpp:1919
namespace ns_BSPrecomputedVisibility_MultiCellVisibilityData_IsCellVisibilityActive {
struct MultiCellVisibilityData;
struct BSPrecomputedVisibility_CellVisibilityDataRecord;

struct MultiCellVisibilityData
{
	char pad00[0x70];
	BSPrecomputedVisibility_CellVisibilityDataRecord* ActiveCellVisibilityDataA_pBuffer;
	char pad78[0x8];
	unsigned int ActiveCellVisibilityDataA_iSize;
	char pad84[0x5c];
	unsigned __int64 spUmbraTomeCollection;
    unsigned char IsCellVisibilityActive(unsigned int auiArg1);
};

struct BSPrecomputedVisibility_CellVisibilityDataRecord
{
	char pad00[0x8];
	unsigned int CellID;
};

unsigned char BSPrecomputedVisibility_TomeCollection_UsesCellVisibilityData(unsigned __int64);

unsigned char MultiCellVisibilityData::IsCellVisibilityActive(unsigned int aCellID)
{
	unsigned __int64 ue02 = spUmbraTomeCollection;
	if (ue02)
	{
	return BSPrecomputedVisibility_TomeCollection_UsesCellVisibilityData(ue02);

	}
	if (ActiveCellVisibilityDataA_iSize == 1)
	{
	return ActiveCellVisibilityDataA_pBuffer->CellID == (unsigned int)aCellID;
	}
	return 0;
}
}   // namespace ns_BSPrecomputedVisibility_MultiCellVisibilityData_IsCellVisibilityActive

// @f4 0x1427afc20  bsshader/visibility/BSPrecomputedVisibility.cpp:1362
namespace ns_BSPrecomputedVisibility_MultiCellVisibilityData_ExecuteDynamicObjectQuery_OcclusionBuffer {
class NiAVObject;
class NiCamera;
void BSPrecomputedVisibility_ExecuteDynamicObjectQueryImpl_OcclusionBuffer_BSTObjectArena(void* object, void* context, void* source, uint8_t firstFlag, uint8_t secondFlag, uint64_t value, uint64_t count);

void BSPrecomputedVisibility_MultiCellVisibilityData_ExecuteDynamicObjectQuery_OcclusionBuffer(void* userData, void* ap3D, void* apCamera, void* apUmbraObject, bool abUpdateFadeNodes, bool aUpdateTrackVisibility, uint64_t apOUTVisibleObjects, uint64_t apOUTDynamicObjectBoundsA)
{
    BSPrecomputedVisibility_ExecuteDynamicObjectQueryImpl_OcclusionBuffer_BSTObjectArena(ap3D, apCamera, apUmbraObject, abUpdateFadeNodes, aUpdateTrackVisibility, apOUTVisibleObjects, apOUTDynamicObjectBoundsA);
}
}   // namespace ns_BSPrecomputedVisibility_MultiCellVisibilityData_ExecuteDynamicObjectQuery_OcclusionBuffer

// @f4 0x1427afc70  bsshader/visibility/BSPrecomputedVisibility.cpp:1378
namespace ns_BSPrecomputedVisibility_MultiCellVisibilityData_ExecuteDynamicObjectQuery_OcclusionBuffer_BSTArray {
class NiAVObject;
class NiCamera;
void BSPrecomputedVisibility_ExecuteDynamicObjectQueryImpl_OcclusionBuffer_BSTArray(void* object, void* context, void* source, uint8_t firstFlag, uint8_t secondFlag, uint64_t value, uint64_t count);

void BSPrecomputedVisibility_MultiCellVisibilityData_ExecuteDynamicObjectQuery_OcclusionBuffer_BSTArray(void* userData, void* ap3D, void* apCamera, void* apUmbraObject, bool abUpdateFadeNodes, bool aUpdateTrackVisibility, uint64_t apOUTVisibleObjects, uint64_t apOUTDynamicObjectBoundsA)
{
    BSPrecomputedVisibility_ExecuteDynamicObjectQueryImpl_OcclusionBuffer_BSTArray(ap3D, apCamera, apUmbraObject, abUpdateFadeNodes, aUpdateTrackVisibility, apOUTVisibleObjects, apOUTDynamicObjectBoundsA);
}
}   // namespace ns_BSPrecomputedVisibility_MultiCellVisibilityData_ExecuteDynamicObjectQuery_OcclusionBuffer_BSTArray

// @f4 0x1427afcc0  bsshader/visibility/BSPrecomputedVisibility.cpp:1394
namespace ns_BSPrecomputedVisibility_MultiCellVisibilityData_ExecuteDynamicObjectQuery_ShadowCullerExt {
class NiAVObject;
class NiCamera;
void BSPrecomputedVisibility_ExecuteDynamicObjectQueryImpl_ShadowCullerExt_BSTObjectArena(void* object, void* context, void* source, uint8_t firstFlag, uint8_t secondFlag, uint64_t value, uint64_t count);

void BSPrecomputedVisibility_MultiCellVisibilityData_ExecuteDynamicObjectQuery_ShadowCullerExt(void* userData, void* ap3D, void* apCamera, void* apUmbraObject, bool abUpdateFadeNodes, bool aUpdateTrackVisibility, uint64_t apOUTVisibleObjects, uint64_t apOUTDynamicObjectBoundsA)
{
    BSPrecomputedVisibility_ExecuteDynamicObjectQueryImpl_ShadowCullerExt_BSTObjectArena(ap3D, apCamera, apUmbraObject, abUpdateFadeNodes, aUpdateTrackVisibility, apOUTVisibleObjects, apOUTDynamicObjectBoundsA);
}
}   // namespace ns_BSPrecomputedVisibility_MultiCellVisibilityData_ExecuteDynamicObjectQuery_ShadowCullerExt

// @f4 0x1427afd10  bsshader/visibility/BSPrecomputedVisibility.cpp:1410
namespace ns_BSPrecomputedVisibility_MultiCellVisibilityData_ExecuteDynamicObjectQuery_ShadowCullerExt_BSTArray {
struct NiAVObject;
struct VisibilityQuery;
struct VisibilityContext;
struct VisibilityBounds;
struct VisibilityResult;

bool BSPrecomputedVisibility_ExecuteDynamicObjectQueryImpl_ShadowCullerExt_BSTArray(NiAVObject* object, VisibilityQuery* query, VisibilityContext* context,
                   bool updateFlags, bool updateChildren, const VisibilityBounds* bounds, VisibilityResult* result);

bool BSPrecomputedVisibility_MultiCellVisibilityData_ExecuteDynamicObjectQuery_ShadowCullerExt_BSTArray(void*, NiAVObject* ap3D, VisibilityQuery* apCamera, VisibilityContext* apUmbraObject,
                   bool abUpdateFadeNodes, bool aUpdateTrackVisibility, const VisibilityBounds* apOUTVisibleObjects, VisibilityResult* apOUTDynamicObjectBoundsA)
{
    return BSPrecomputedVisibility_ExecuteDynamicObjectQueryImpl_ShadowCullerExt_BSTArray(ap3D, apCamera, apUmbraObject, abUpdateFadeNodes, aUpdateTrackVisibility, apOUTVisibleObjects, apOUTDynamicObjectBoundsA);
}
}   // namespace ns_BSPrecomputedVisibility_MultiCellVisibilityData_ExecuteDynamicObjectQuery_ShadowCullerExt_BSTArray

// @f4 0x1427afd60  bsshader/visibility/BSPrecomputedVisibility.cpp:1423
namespace ns_BSPrecomputedVisibility_MultiCellVisibilityData_DoDynamicObjectQuery_OcclusionBuffer {
struct MultiCellVisibilityData;

struct Member88_Object
{
	char data[0x8];
};

struct MultiCellVisibilityData
{
	char pad00[0x88];
	Member88_Object DynamicObjectsA;
    void DoDynamicObjectQuery_OcclusionBuffer(unsigned __int64 auiArg1, unsigned __int64 auiArg2, bool auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5);
};

unsigned char BSDynamicObjectQueryManager_QEnabled();
void BSDynamicObjectQueryManager_ExecuteQuery_OcclusionBuffer(void*, unsigned __int64, unsigned __int64, unsigned int, unsigned __int64, unsigned __int64);
void BSPrecomputedVisibility_MultiCellVisibilityData_DoDynamicObjectQuery_OcclusionBuffer_2(MultiCellVisibilityData*, unsigned __int64, unsigned __int64, unsigned int, unsigned __int64, unsigned __int64);

void MultiCellVisibilityData::DoDynamicObjectQuery_OcclusionBuffer(unsigned __int64 apCamera, unsigned __int64 apUmbraObject, bool abUpdateFadeNodes, unsigned __int64 apOUTVisibleObjects, unsigned __int64 apOUTDynamicObjectBoundsA)
{
	unsigned char enabled = BSDynamicObjectQueryManager_QEnabled();
	if ((unsigned char)enabled)
	{
	BSDynamicObjectQueryManager_ExecuteQuery_OcclusionBuffer(&DynamicObjectsA, apCamera, apUmbraObject, (unsigned char)((unsigned char)abUpdateFadeNodes), apOUTVisibleObjects, apOUTDynamicObjectBoundsA);
	}
	else
	{
	BSPrecomputedVisibility_MultiCellVisibilityData_DoDynamicObjectQuery_OcclusionBuffer_2(this, apCamera, apUmbraObject, (unsigned char)((unsigned char)abUpdateFadeNodes), apOUTVisibleObjects, apOUTDynamicObjectBoundsA);
	}
}
}   // namespace ns_BSPrecomputedVisibility_MultiCellVisibilityData_DoDynamicObjectQuery_OcclusionBuffer

// @f4 0x1427afde0  bsshader/visibility/BSPrecomputedVisibility.cpp:1443
namespace ns_BSPrecomputedVisibility_MultiCellVisibilityData_DoDynamicObjectQuery_ShadowCullerExt {
struct MultiCellVisibilityData;

struct Member88_Object
{
	char data[0x8];
};

struct MultiCellVisibilityData
{
	char pad00[0x88];
	Member88_Object k88;
    void DoDynamicObjectQuery_ShadowCullerExt(unsigned __int64 auiArg1, unsigned __int64 auiArg2, bool auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5);
};

unsigned char BSDynamicObjectQueryManager_QEnabled();
void BSDynamicObjectQueryManager_ExecuteQuery_ShadowCullerExt(void*, unsigned __int64, unsigned __int64, unsigned int, unsigned __int64, unsigned __int64);
void BSPrecomputedVisibility_MultiCellVisibilityData_DoDynamicObjectQuery_ShadowCullerExt_2(MultiCellVisibilityData*, unsigned __int64, unsigned __int64, unsigned int, unsigned __int64, unsigned __int64);

void MultiCellVisibilityData::DoDynamicObjectQuery_ShadowCullerExt(unsigned __int64 apCamera, unsigned __int64 apUmbraObject, bool abUpdateFadeNodes, unsigned __int64 apOUTVisibleObjects, unsigned __int64 apOUTDynamicObjectBoundsA)
{
	unsigned char enabled = BSDynamicObjectQueryManager_QEnabled();
	if ((unsigned char)enabled)
	{
	BSDynamicObjectQueryManager_ExecuteQuery_ShadowCullerExt(&k88, apCamera, apUmbraObject, (unsigned char)((unsigned char)abUpdateFadeNodes), apOUTVisibleObjects, apOUTDynamicObjectBoundsA);
	}
	else
	{
	BSPrecomputedVisibility_MultiCellVisibilityData_DoDynamicObjectQuery_ShadowCullerExt_2(this, apCamera, apUmbraObject, (unsigned char)((unsigned char)abUpdateFadeNodes), apOUTVisibleObjects, apOUTDynamicObjectBoundsA);
	}
}
}   // namespace ns_BSPrecomputedVisibility_MultiCellVisibilityData_DoDynamicObjectQuery_ShadowCullerExt

// @f4 0x1427afe60  bsshader/visibility/BSPrecomputedVisibility.cpp:1093
namespace ns_BSPrecomputedVisibility_MultiCellVisibilityData_LaunchQueryFn {
// Same code as 0x14019c020 (matched). Original name unknown.
void BSPrecomputedVisibility_BackgroundQuery_Query();

void BSPrecomputedVisibility_MultiCellVisibilityData_LaunchQueryFn(void)
{
    BSPrecomputedVisibility_BackgroundQuery_Query();
    return;
}
}   // namespace ns_BSPrecomputedVisibility_MultiCellVisibilityData_LaunchQueryFn

// @f4 0x1427afe70  bsshader/visibility/BSPrecomputedVisibility.cpp:1102
extern "C" void Umbra_QueryExt_queryStaticShadowCasters(void* self, void* a2, void* a3, uint32_t a4, uint32_t a5, uint32_t a6, uint64_t a7);

extern "C" void BSPrecomputedVisibility_MultiCellVisibilityData_LaunchShadowQueryFn(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    uint32_t v = *reinterpret_cast<uint32_t*>(p + 0x19034);
    void* q = *reinterpret_cast<void**>(p + 0x19000);
    Umbra_QueryExt_queryStaticShadowCasters(self, q, p + 0x19008, 0, v, 5, 0);
}

// @f4 0x1427afeb0  bsshader/visibility/BSPrecomputedVisibility.cpp:2004
namespace ns_BSPrecomputedVisibility_MultiCellVisibilityData_SubmitTomeCollectionBuildJob {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence) throw();

static __forceinline MemoryManager* GetMemoryManager() throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self) throw();  // BSTArrayHeapAllocator::BSTArrayHeapAllocator
extern void BSTArrayBase_ctor(BSTArrayBase* self) throw();           // BSTArrayBase::BSTArrayBase
extern bool BSTArrayBase_SetAllocSize(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& arFunctor, uint32_t auiAllocSize,
                          uint32_t auiNewAllocSize, uint32_t auiElemSize) throw();  // BSTArrayBase::SetAllocSize

template <class T, class Allocator>
class BSTArray {
public:
    BSTArray() throw() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    void SetAllocSize(uint32_t auiNewAllocSize) throw() {
        BSTArrayAllocatorFunctor<Allocator> functor(&allocator);
        BSTArrayBase_SetAllocSize(&base, functor, allocator.capacity, auiNewAllocSize, sizeof(T));
    }
    uint32_t GetSize() const throw() { return base.size; }
    template <class U, class A>
    bool CopyTo(BSTArray<U, A>& arDestArray) const throw();

    Allocator allocator;
    BSTArrayBase base;
};

enum IO_TASK_PRIORITY { IO_TASK_PRIORITY_3 = 3 };
enum BS_TASK_STATE : long { TASK_QUEUED = 0, TASK_FINISHED = 5 };

class IOTask {
public:
    IOTask(IO_TASK_PRIORITY aePriority, bool abPausable) throw();
    virtual ~IOTask();
    virtual void GetDescription();
    virtual void DoTask();
    union {
        unsigned __int64 iKey;
        char cKeyBytes[8];
    };
    IOTask *pLeft, *pRight, **ppRoot;
    unsigned __int64 uiParentAndBlack;
    volatile long iRefCount;
    BS_TASK_STATE eState;
    const bool bPausable;
    void IncRefCount() throw() { _InterlockedIncrement(&iRefCount); }
    void DecRefCount() throw() {
        unsigned int uiCount = _InterlockedDecrement(&iRefCount);
        if (uiCount == 0)
            delete this;
    }
    void Run() throw() { DoTask(); }
};

class IOManager {
public:
    bool AddTask(IOTask* apTask) throw();
};
extern IOManager* pIOManager;


struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() throw() : pPtr(0) {}
    const BSTSmartPointer& operator=(const BSTSmartPointer& aRhs) throw();
    T* pPtr;
};

namespace BSPrecomputedVisibility {
class TomeCollection;
struct CellVisibilityDataRecord {
    void* pCell;
    void* pData;
};

class MultiCellVisibilityData {
public:
    class TomeCollectionBuildTask : public IOTask {
    public:
        static void* operator new(size_t aSize) throw() { return GetMemoryManager()->Allocate(aSize, 0, false); }
        static void operator delete(void*) throw() {}
        TomeCollectionBuildTask() throw() : IOTask(IO_TASK_PRIORITY_3, false) {}
        virtual ~TomeCollectionBuildTask();
        virtual void DoTask();

        BSTSmartPointer<TomeCollection, BSTSmartPointerIntrusiveRefCount> spTomeCollection;
        BSTSmartPointer<TomeCollection, BSTSmartPointerIntrusiveRefCount> spCollection;
        BSTArray<CellVisibilityDataRecord, BSTArrayHeapAllocator> CellVisibilityDataA;
    };

private:
    void SubmitTomeCollectionBuildJob(bool aBuildImmediately);

    char pad00[0x70];
    BSTArray<CellVisibilityDataRecord, BSTArrayHeapAllocator> ActiveCellVisibilityDataA;
    char pad88[0xd0 - 0x88];
    NiPointer<TomeCollectionBuildTask> spTomeCollectionBuildTask;
    const void* pSingleCellUmbraTome;
    BSTSmartPointer<TomeCollection, BSTSmartPointerIntrusiveRefCount> spUmbraTomeCollection;
};

// src: PC_PDB_2019 0x1427afeb0
void MultiCellVisibilityData::SubmitTomeCollectionBuildJob(bool aBuildImmediately)
{
    if (ActiveCellVisibilityDataA.GetSize() > 0) {
        spTomeCollectionBuildTask = new TomeCollectionBuildTask();
        spTomeCollectionBuildTask->cKeyBytes[7] = 0;
        spTomeCollectionBuildTask->spCollection = spUmbraTomeCollection;
        spTomeCollectionBuildTask->CellVisibilityDataA.SetAllocSize(ActiveCellVisibilityDataA.GetSize());
        ActiveCellVisibilityDataA.CopyTo(spTomeCollectionBuildTask->CellVisibilityDataA);
        if (!aBuildImmediately) {
            pIOManager->AddTask(spTomeCollectionBuildTask);
        } else {
            spTomeCollectionBuildTask->Run();
            spTomeCollectionBuildTask->eState = TASK_FINISHED;
        }
    }
}
}
}   // namespace ns_BSPrecomputedVisibility_MultiCellVisibilityData_SubmitTomeCollectionBuildJob

// @f4 0x1427b0290  bsshader/visibility/BSPrecomputedVisibility.cpp:2191
namespace ns_BSPrecomputedVisibility_MultiCellVisibilityData_TomeCollectionBuildTask_Finish {
// Does nothing (an empty override or callback).
void BSPrecomputedVisibility_MultiCellVisibilityData_TomeCollectionBuildTask_Finish()
{
}
}   // namespace ns_BSPrecomputedVisibility_MultiCellVisibilityData_TomeCollectionBuildTask_Finish

// @f4 0x1427b02a0  bsshader/visibility/BSPrecomputedVisibility.cpp:2186
namespace ns_BSPrecomputedVisibility_MultiCellVisibilityData_TomeCollectionBuildTask_GenerateKey {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

extern "C" long volatile IOTask_iStaticCounter;
extern "C" long volatile IOTask_iStaticOffset;

enum BS_TASK_STATE : int;

class IOTask {
public:
    virtual void GenerateKey();

protected:
    union {
        uint64_t iKey;
        struct {
            uint16_t sequence;
            uint16_t serialLow;
            uint16_t serialHigh;
            uint8_t type;
            uint8_t priority;
        } keyFields;
    };
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    uint64_t uiParentAndBlack;
    volatile int iRefCount;
    BS_TASK_STATE eState;
    const bool bPausable;
};

class CellLoaderTask : public IOTask {
public:
    void GenerateKey() override;
};

// src: PC_PDB_2019 0x1427b02a0
void CellLoaderTask::GenerateKey()
{
    const unsigned int sequence = _InterlockedIncrement(&IOTask_iStaticCounter);
    const unsigned char priority = keyFields.priority;
    const unsigned int serial = _InterlockedIncrement(&IOTask_iStaticOffset);
    iKey = (int64_t(serial) << 16) + (uint64_t(priority) << 56) + static_cast<unsigned short>(sequence);
}
}   // namespace ns_BSPrecomputedVisibility_MultiCellVisibilityData_TomeCollectionBuildTask_GenerateKey

// @f4 0x1427b02e0  bsshader/visibility/BSPrecomputedVisibility.cpp:657
namespace ns_BSPrecomputedVisibility_EnableCameraBufferZone {
// mov byte ptr [rip -> BSPrecomputedVisibility_bUseCameraBufferZone], cl. // src: reasoned name

extern "C" { extern unsigned char BSPrecomputedVisibility_bUseCameraBufferZone; }

void BSPrecomputedVisibility_EnableCameraBufferZone(bool abEnable)
{
    BSPrecomputedVisibility_bUseCameraBufferZone = abEnable;
}
}   // namespace ns_BSPrecomputedVisibility_EnableCameraBufferZone

// @f4 0x1427b02f0  bsshader/visibility/BSPrecomputedVisibility.cpp:664
namespace ns_BSPrecomputedVisibility_EnableCameraZShift {
// mov byte ptr [rip -> BSPrecomputedVisibility_bUseCameraZShift], cl. // src: reasoned name

extern "C" { extern unsigned char BSPrecomputedVisibility_bUseCameraZShift; }

void BSPrecomputedVisibility_EnableCameraZShift(bool abEnable)
{
    BSPrecomputedVisibility_bUseCameraZShift = abEnable;
}
}   // namespace ns_BSPrecomputedVisibility_EnableCameraZShift

// @f4 0x1427b0300  bsshader/visibility/BSPrecomputedVisibility.cpp:670
namespace ns_BSPrecomputedVisibility_QDefaultAccurateOcclusionThreshold {
extern float BSPrecomputedVisibility_fAccurateOcclusionThresholdDefault_uValue_str;

float BSPrecomputedVisibility_QDefaultAccurateOcclusionThreshold()
{
    return BSPrecomputedVisibility_fAccurateOcclusionThresholdDefault_uValue_str;
}
}   // namespace ns_BSPrecomputedVisibility_QDefaultAccurateOcclusionThreshold

// @f4 0x1427b0310  bsshader/visibility/BSPrecomputedVisibility.cpp:677
namespace ns_BSPrecomputedVisibility_SetAccurateOcclusionThreshold {
extern float BSPrecomputedVisibility_fAccurateOcclusionThreshold;

void BSPrecomputedVisibility_SetAccurateOcclusionThreshold(float aVal)
{
    BSPrecomputedVisibility_fAccurateOcclusionThreshold = aVal;
}
}   // namespace ns_BSPrecomputedVisibility_SetAccurateOcclusionThreshold

// @f4 0x1427b0320  bsshader/visibility/BSPrecomputedVisibility.cpp:818
namespace ns_BSPrecomputedVisibility_DoorStateData_SetDoorIDOpen {
struct FormIdEntry {
  unsigned id;
  FormIdEntry *next;
  void set(unsigned value, FormIdEntry *following) {
    id = value;
    next = following;
  }
};
extern void BSCRC32_GenerateCRC_2(unsigned *result, unsigned id, unsigned seed);
struct FormIdSet {
  unsigned state, capacity, freeCount, lastFree;
  FormIdEntry *end;
  void *allocator;
  FormIdEntry *entries;
  void BSTScatterTableBase_Rehash_uint_BSTSetKeyValuePolicy();
  static unsigned hash(unsigned id) {
    unsigned result;
    BSCRC32_GenerateCRC_2(&result, id, 0);
    return result;
  }
  FormIdEntry *getFree(FormIdEntry *table, unsigned mask) {
    FormIdEntry *slot = 0;
    unsigned remaining = freeCount;
    if (!remaining)
      return 0;
    while (!slot) {
      lastFree = (lastFree - 1) & mask;
      FormIdEntry *probe = table + lastFree;
      if (!probe->next)
        slot = probe;
    }
    --freeCount;
    return slot;
  }
};
extern FormIdSet BSPrecomputedVisibility_DoorStateData_ClosedDoorSet_at_8;
extern unsigned char BSPrecomputedVisibility_DoorStateData_bDoorStateChanged;

struct FormId {
  unsigned value;
};
void BSPrecomputedVisibility_DoorStateData_SetDoorIDOpen(FormId auiID, bool abOpen) {
  const unsigned id = (auiID.value & 0x00ffffff) | 0xfe000000;
  if (abOpen) {
    size_t keyHash = BSPrecomputedVisibility_DoorStateData_ClosedDoorSet_at_8.hash(id);
    bool removed = false;
    FormIdEntry *table = BSPrecomputedVisibility_DoorStateData_ClosedDoorSet_at_8.entries;
    if (table) {
      FormIdEntry *entry = table + ((BSPrecomputedVisibility_DoorStateData_ClosedDoorSet_at_8.capacity - 1) & keyHash);
      if (entry->next) {
        FormIdEntry *previous = 0;
        do {
          if (entry->id == id) {
            removed = true;
            FormIdEntry *following = entry->next;
            if (following == BSPrecomputedVisibility_DoorStateData_ClosedDoorSet_at_8.end) {
              if (previous)
                previous->next = BSPrecomputedVisibility_DoorStateData_ClosedDoorSet_at_8.end;
              entry->next = 0;
            } else {
              entry->next = 0;
              memcpy_s(entry, sizeof(*entry), following, sizeof(*following));
              following->next = 0;
            }
            ++BSPrecomputedVisibility_DoorStateData_ClosedDoorSet_at_8.freeCount;
            break;
          }
          previous = entry;
          entry = entry->next;
        } while (entry != BSPrecomputedVisibility_DoorStateData_ClosedDoorSet_at_8.end);
      }
    }
    BSPrecomputedVisibility_DoorStateData_bDoorStateChanged |= static_cast<unsigned char>(removed);
  } else {
    size_t keyHash = FormIdSet::hash(id);
    int result = 0;
    for (;;) {
      FormIdEntry *table = BSPrecomputedVisibility_DoorStateData_ClosedDoorSet_at_8.entries;
      if (table) {
        const size_t mask = BSPrecomputedVisibility_DoorStateData_ClosedDoorSet_at_8.capacity - 1;
        FormIdEntry *bucket = table + (mask & keyHash);
        if (!bucket->next) {
          bucket->set(id, BSPrecomputedVisibility_DoorStateData_ClosedDoorSet_at_8.end);
          --BSPrecomputedVisibility_DoorStateData_ClosedDoorSet_at_8.freeCount;
          result = 1;
          break;
        }
        FormIdEntry *found = bucket;
        do {
          if (found->id == id) {
            result = -1;
            break;
          }
          found = found->next;
        } while (found != BSPrecomputedVisibility_DoorStateData_ClosedDoorSet_at_8.end);
        if (result)
          break;
        FormIdEntry *slot =
            BSPrecomputedVisibility_DoorStateData_ClosedDoorSet_at_8.getFree(table, BSPrecomputedVisibility_DoorStateData_ClosedDoorSet_at_8.capacity - 1);
        if (slot) {
          FormIdEntry *home = table + ((BSPrecomputedVisibility_DoorStateData_ClosedDoorSet_at_8.capacity - 1) &
                                       size_t(BSPrecomputedVisibility_DoorStateData_ClosedDoorSet_at_8.hash(bucket->id)));

          if (bucket == home) {
            slot->set(id, bucket->next);
            bucket->next = slot;
          } else {
            while (home->next != bucket)
              home = home->next;
            memcpy_s(slot, sizeof(*slot), bucket, sizeof(*bucket));
            home->next = slot;
            bucket->set(id, BSPrecomputedVisibility_DoorStateData_ClosedDoorSet_at_8.end);
          }

          result = 1;
          break;
        }
      }
      BSPrecomputedVisibility_DoorStateData_ClosedDoorSet_at_8.BSTScatterTableBase_Rehash_uint_BSTSetKeyValuePolicy();
    }
    BSPrecomputedVisibility_DoorStateData_bDoorStateChanged |= static_cast<unsigned char>(result == 1);
  }
}
}   // namespace ns_BSPrecomputedVisibility_DoorStateData_SetDoorIDOpen

// @f4 0x1427b05f0  bsshader/visibility/BSPrecomputedVisibility.cpp:126
namespace ns_IsAABBVisible_Umbra_OcclusionBuffer {
int32_t Umbra_OcclusionBuffer_testAABBVisibility(void* a, void* b, void* c, void* d, void* e);

// True when Umbra_OcclusionBuffer_testAABBVisibility with two null trailing arguments returns non-zero.
bool IsAABBVisible_Umbra_OcclusionBuffer(void* apUmbraObject, void* arWorldAABBMin, void* arWorldAABBMax)
{
    return Umbra_OcclusionBuffer_testAABBVisibility(apUmbraObject, arWorldAABBMin, arWorldAABBMax, 0, 0) != Umbra::OcclusionBuffer_VisibilityTestResult::OCCLUDED;
}
}   // namespace ns_IsAABBVisible_Umbra_OcclusionBuffer

// @f4 0x1427b0630  bsshader/visibility/BSPrecomputedVisibility.cpp:783
namespace ns_BSPrecomputedVisibility_SetupUmbraCameraTransform {


class NiFrustum
{
public:
    float m_fLeft;  // meaning unknown
    float m_fRight;  // meaning unknown
    float m_fTop;  // meaning unknown
    float m_fBottom;  // meaning unknown
    float m_fNear;  // meaning unknown
    float m_fFar;  // meaning unknown
};

class NiCamera : public NiAVObject
{
public:
    float m_aafWorldToCam[4][4];  // World-to-camera matrix.
    NiFrustum m_kViewFrustum;
};

namespace Umbra
{
    enum MatrixFormat : int;

    class Matrix4x4
    {
    public:
        // Four columns of the camera matrix.
        float m[4][4];  // meaning unknown
    };

    class Frustum
    {
    public:
        float left;  // meaning unknown
        float right;  // meaning unknown
        float top;  // meaning unknown
        float bottom;  // meaning unknown
        float zNear;  // meaning unknown
        float zFar;  // meaning unknown
        int type;  // meaning unknown
    };

    class CameraTransform
    {
    public:
        CameraTransform(const Matrix4x4&, const Frustum&, MatrixFormat);

        unsigned char m_mem[512];  // Camera transform storage.
    };
}

extern Umbra::CameraTransform& Umbra_CameraTransform_operator_assign(Umbra::CameraTransform*, const Umbra::CameraTransform&);
extern float BSPrecomputedVisibility_fPreVisCameraBufferNear_uValue_str;
extern float BSPrecomputedVisibility_fPreVisCameraZShift_uValue_str;
extern bool BSPrecomputedVisibility_bUseCameraBufferZone;
extern bool BSPrecomputedVisibility_bUseCameraZShift;

namespace BSPrecomputedVisibility
{
    // src: PC_PDB_2019 0x1427b0630
    void SetupUmbraCameraTransform(NiCamera* apCamera, Umbra::CameraTransform& arOUTUmbraCameraTransform)
    {
        const NiFrustum& rViewFrustum = apCamera->m_kViewFrustum;
        const NiTransform& rWorld = apCamera->m_kWorld;
        float fNear = rViewFrustum.m_fNear;
        if (BSPrecomputedVisibility_bUseCameraBufferZone)
            fNear += BSPrecomputedVisibility_fPreVisCameraBufferNear_uValue_str;
        Umbra::Frustum frust = {
            fNear * rViewFrustum.m_fLeft, fNear * rViewFrustum.m_fRight,
            fNear * rViewFrustum.m_fTop, fNear * rViewFrustum.m_fBottom,
            fNear, rViewFrustum.m_fFar, 0
        };
        const NiPoint4* pEntry = rWorld.m_Rotate.m_pEntry;
        const NiPoint3 entry0 = {pEntry[0].v.x, pEntry[0].v.y, pEntry[0].v.z};  // Q14: Preserve grouped rotation loads.
        const NiPoint3 entry1 = {pEntry[1].v.x, pEntry[1].v.y, pEntry[1].v.z};  // Q14: Preserve grouped rotation loads.
        const NiPoint3 entry2 = {pEntry[2].v.x, pEntry[2].v.y, pEntry[2].v.z};  // Q14: Preserve grouped rotation loads.
        // Umbra uses the camera basis in reverse order and keeps the world translation.
        Umbra::Matrix4x4 cameraToWorld = {{
            {entry2.x, entry2.y, entry2.z, 0.0f},
            {entry1.x, entry1.y, entry1.z, 0.0f},
            {entry0.x, entry0.y, entry0.z, 0.0f},
            {rWorld.m_Translate.x, rWorld.m_Translate.y, rWorld.m_Translate.z, 1.0f},
        }};
        if (BSPrecomputedVisibility_bUseCameraZShift)
            cameraToWorld.m[3][2] -= BSPrecomputedVisibility_fPreVisCameraZShift_uValue_str;

        // The constructor takes the matrix format for column-major storage.
        Umbra_CameraTransform_operator_assign(&arOUTUmbraCameraTransform,
                     Umbra::CameraTransform(cameraToWorld, frust, static_cast<Umbra::MatrixFormat>(::Umbra::MF_COLUMN_MAJOR)));
    }
}
}   // namespace ns_BSPrecomputedVisibility_SetupUmbraCameraTransform

// @f4 0x1427b0800  bsshader/visibility/BSPrecomputedVisibility.cpp:829
namespace ns_BSPrecomputedVisibility_DoorStateData_IsDoorIDOpen {
struct FormEntry {
    uint32_t key;
    uint32_t unk04;
    FormEntry* next;
};

extern FormEntry* BSPrecomputedVisibility_DoorStateData_ClosedDoorSet_pTable;
extern uint32_t BSPrecomputedVisibility_DoorStateData_ClosedDoorSet_uiSize;
extern FormEntry* BSPrecomputedVisibility_DoorStateData_ClosedDoorSet_pTerminator;

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

bool BSPrecomputedVisibility_DoorStateData_IsDoorIDOpen(uint32_t formId)
{
    uint32_t key = (formId & 0xffffff) | 0xfe000000;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    FormEntry* found = 0;
    FormEntry* table = BSPrecomputedVisibility_DoorStateData_ClosedDoorSet_pTable;
    if (table) {
        FormEntry* e = table + ((BSPrecomputedVisibility_DoorStateData_ClosedDoorSet_uiSize - 1) & hash);
        if (e && e->next) {
            FormEntry* sentinel = BSPrecomputedVisibility_DoorStateData_ClosedDoorSet_pTerminator;
            do {
                if (e->key == key) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != sentinel);
        }
    }
    return found == 0;
}
}   // namespace ns_BSPrecomputedVisibility_DoorStateData_IsDoorIDOpen

// @f4 0x1427b08d0  bsshader/visibility/BSPrecomputedVisibility.cpp:853
namespace ns_BSPrecomputedVisibility_DoorStateData_ClearData {
// The memory manager's deallocation entry.  src: symbol
// (?Deallocate@MemoryManager@@QEAAXPEAX_N@Z)
extern "C" void MemoryManager_Deallocate(void* manager, void* memory, bool flag);

// Reads the pointer the gate vector holds.  src: symbol
// (?getPtr@GateStateVector@Umbra@@QEBAPEAXXZ)
extern "C" void* Umbra_GateStateVector_getPtr(void* stateVector);

// Initialises the memory manager once.  src: reasoned name
extern "C" void MemoryManager_UpdateInitState(void* manager, uint32_t* state);

// The memory manager and its initialisation guard.  src: reasoned name
extern "C" uint8_t MemoryManager_Instance_cbuffer[];
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// The Umbra gate-state vector and the gate count that goes with it.
// src: symbol (Umbra::GateStateVector)
namespace Umbra { class GateStateVector; }
extern "C" Umbra::GateStateVector* BSPrecomputedVisibility_DoorStateData_pDoors;
extern "C" uint32_t BSPrecomputedVisibility_DoorStateData_uiDoorCount;

// Releases the Umbra gate-state vector and its storage.  src: reasoned name
void BSPrecomputedVisibility_DoorStateData_ClearData(void)
{
    if (BSPrecomputedVisibility_DoorStateData_pDoors != NULL) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        void* gates = Umbra_GateStateVector_getPtr(BSPrecomputedVisibility_DoorStateData_pDoors);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, gates, true);

        void* storage = BSPrecomputedVisibility_DoorStateData_pDoors;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, storage, false);

        BSPrecomputedVisibility_DoorStateData_pDoors = NULL;
        BSPrecomputedVisibility_DoorStateData_uiDoorCount = 0;
    }
}
}   // namespace ns_BSPrecomputedVisibility_DoorStateData_ClearData

// @f4 0x1427b09d0  bsshader/visibility/BSPrecomputedVisibility.cpp:1464
namespace ns_BSPrecomputedVisibility_lambda_bc86ad17_operator_call {
struct Object {
    uint8_t pad0[0x108];
    uint64_t m_uFlags;
};

struct Closure {
    void** apCamera;
    void** apUmbraObject;
    uint8_t* abUpdateFadeNodes;
    void** apOUTVisibleObjects;
    void** apOUTDynamicObjectBoundsA;
};

extern "C" bool GatherVisible3D_Recursive_OcclusionBuffer_BSTObjectArena(void* a, Object* obj, void* b, uint8_t flag, void* d, void* e);
extern "C" void BSPreCulledObjects_TrackVisibility_NiAVObject(Object* obj);

int BSPrecomputedVisibility_lambda_bc86ad17_operator_call(Closure* self, Object* ap3D)
{
    void* e = *self->apOUTDynamicObjectBoundsA;
    void* d = *self->apOUTVisibleObjects;
    uint8_t flag = *self->abUpdateFadeNodes;
    void* b = *self->apUmbraObject;
    void* a = *self->apCamera;
    bool result = GatherVisible3D_Recursive_OcclusionBuffer_BSTObjectArena(a, ap3D, b, flag, d, e);
    if (flag)
    {
        if (result)
            ap3D->m_uFlags |= 0x40000000000ULL;
        else
            ap3D->m_uFlags &= 0xfffffbffffffffffULL;
    }
    if (result)
        BSPreCulledObjects_TrackVisibility_NiAVObject(ap3D);
    return BSContainer::Continue;
}
}   // namespace ns_BSPrecomputedVisibility_lambda_bc86ad17_operator_call

// @f4 0x1427b0aa0  bsshader/visibility/BSPrecomputedVisibility.cpp:1464
namespace ns_BSPrecomputedVisibility_lambda_e62ec2e0_operator_call {
// src: reasoned
class NiAVObject { public: char pad[0x108]; unsigned __int64 m_uFlags; };
struct Lam {
    void** apCamera; void** apUmbraObject; unsigned char* abUpdateFadeNodes; void** apOUTVisibleObjects; void** apOUTDynamicObjectBoundsA;
};
bool GatherVisible3D_Recursive_ShadowCullerExt_BSTObjectArena(void* a, NiAVObject* obj, void* b, unsigned char c, void* d, void* e);
void BSPreCulledObjects_TrackVisibility_NiAVObject(NiAVObject* obj);
int BSPrecomputedVisibility_lambda_e62ec2e0_operator_call(Lam* self, NiAVObject* ap3D)
{
    void* e = *self->apOUTDynamicObjectBoundsA;
    void* d = *self->apOUTVisibleObjects;
    unsigned char b = *self->abUpdateFadeNodes;
    void* p1 = *self->apUmbraObject;
    void* p0 = *self->apCamera;
    bool r = GatherVisible3D_Recursive_ShadowCullerExt_BSTObjectArena(p0, ap3D, p1, b, d, e);
    if (b) {
        if (r) {
            ap3D->m_uFlags |= 0x40000000000ULL;
        } else {
            ap3D->m_uFlags &= 0xfffffbffffffffffULL;
            return BSContainer::Continue;
        }
    }
    if (r)
        BSPreCulledObjects_TrackVisibility_NiAVObject(ap3D);
    return BSContainer::Continue;
}
}   // namespace ns_BSPrecomputedVisibility_lambda_e62ec2e0_operator_call

// @f4 0x1427b0b70  bsshader/visibility/BSPrecomputedVisibility.cpp:189
namespace ns_BSPrecomputedVisibility_lambda_19e804ba_operator_call {
class NiAVObject;

namespace Umbra {

class OcclusionBuffer;

// src: PC_PDB_2019 (type name), reasoned component names
class Vector3 {
public:
    float x;
    float y;
    float z;
};

}  // namespace Umbra

namespace BSPreCulledObjects {

// src: PC_PDB_2019 (type name), reasoned member names
struct ObjectRecord {
    NiAVObject* object;
    uint32_t flags;
};

}  // namespace BSPreCulledObjects

// src: PC_PDB_2019
struct BSTObjectArenaScrapAlloc;

// src: PC_PDB_2019
template <class T, class Allocator, unsigned int PageSize>
class BSTObjectArena {
    void* Reserve();

public:
    void Add(const T& item)
    {
        if (void* storage = Reserve())
            ::new (storage) T(item);
    }
};

uint32_t BSTArray_Umbra_Vector3_BSScrapArrayAllocator_Add(BSTArray<Umbra::Vector3, BSScrapArrayAllocator>* array,
                        const Umbra::Vector3& item);

int Umbra_OcclusionBuffer_testAABBVisibility(const Umbra::OcclusionBuffer* buffer, const Umbra::Vector3& minimum,
                  const Umbra::Vector3& maximum, uint32_t flags, float* contribution);

// src: reasoned from the sphere and object data consumed by the query
struct BSFadeNode_FlattenedGeometryData {
    NiPoint3 kBound_m_kCenter;
    float radius;
    BSPreCulledObjects::ObjectRecord record;
};

enum { kCulled = 1 };  // src: reasoned from the flag set when visibility fails

// src: PC_PDB_2019 (closure name), reasoned capture names
struct lambda_19e804bac9710f6c4d44edf136a92d57 {
    Umbra::Vector3& umbraAABBMin;
    Umbra::Vector3& umbraAABBMax;
    const Umbra::OcclusionBuffer*& apUmbraObject;
    BSTObjectArena<BSPreCulledObjects::ObjectRecord, BSTObjectArenaScrapAlloc, 512>*& apOUTVisibleObjects;
    BSTArray<Umbra::Vector3, BSScrapArrayAllocator>*& apOUTDynamicObjectBoundsA;
    bool& isVisible;

    bool operator()(const BSFadeNode_FlattenedGeometryData& rdata) const;
};

// src: PC_PDB_2019 0x1427b0b70
bool lambda_19e804bac9710f6c4d44edf136a92d57::operator()(const BSFadeNode_FlattenedGeometryData& rdata) const
{
    bool visible;
    if (!(rdata.record.flags & kCulled) && rdata.radius > 0.0f) {
        const float radius = rdata.radius;
        Umbra::Vector3& boundsMin = umbraAABBMin;
        Umbra::Vector3& boundsMax = umbraAABBMax;
        boundsMin.x = rdata.kBound_m_kCenter.x - radius;
        boundsMin.y = rdata.kBound_m_kCenter.y - radius;
        boundsMin.z = rdata.kBound_m_kCenter.z - radius;
        boundsMax.x = radius + rdata.kBound_m_kCenter.x;
        boundsMax.y = radius + rdata.kBound_m_kCenter.y;
        boundsMax.z = radius + rdata.kBound_m_kCenter.z;
        visible = Umbra_OcclusionBuffer_testAABBVisibility(std::addressof(*apUmbraObject), boundsMin, boundsMax, 0, 0) != 0;
    } else {
        visible = false;
    }

    BSPreCulledObjects::ObjectRecord newRecord;
    newRecord.object = rdata.record.object;
    newRecord.flags = rdata.record.flags;
    if (!visible)
        newRecord.flags |= kCulled;

    apOUTVisibleObjects->Add(newRecord);
    BSTArray<Umbra::Vector3, BSScrapArrayAllocator>* const noBounds = nullptr;
    if (visible && memcmp(&apOUTDynamicObjectBoundsA, &noBounds, sizeof noBounds) != 0) {
        BSTArray_Umbra_Vector3_BSScrapArrayAllocator_Add(apOUTDynamicObjectBoundsA, umbraAABBMin);
        BSTArray_Umbra_Vector3_BSScrapArrayAllocator_Add(apOUTDynamicObjectBoundsA, umbraAABBMax);
    }
    isVisible = isVisible || visible;
    return true;
}
}   // namespace ns_BSPrecomputedVisibility_lambda_19e804ba_operator_call

// @f4 0x1427b0ce0  bsshader/visibility/BSPrecomputedVisibility.cpp:189
namespace ns_BSPrecomputedVisibility_lambda_bc444eb2_operator_call {
// src: Umbra vector array symbol and coordinate accesses.
struct Umbra_Vector3
{
    float x;
    float y;
    float z;
};

// src: Add symbol for the array of bounding-box corners.
class Umbra_Vector3Array
{
public:
    uint32_t Add(const Umbra_Vector3& point);
};

// src: sibling object visibility callback.
namespace BSPreCulledObjects
{
    struct ObjectRecord
    {
        const void* object;
        uint32_t flags;
    };
}

// src: sibling object visibility callback.
struct BSFadeNode_FlattenedGeometryData
{
    Umbra_Vector3 kBound_m_kCenter;
    float radius;
    BSPreCulledObjects::ObjectRecord record;
};

// src: reasoned name for the output array of object records.
struct VisibilityRecordArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// src: sibling object visibility callback.
struct UmbraVisibilityQuery;
extern "C" int Umbra_OcclusionBuffer_testAABBVisibility(UmbraVisibilityQuery* query, const Umbra_Vector3& minimum,
                             const Umbra_Vector3& maximum, void* firstOutput, void* secondOutput);

// src: PC_PDB_2019 0x1427b0ce0
struct lambda_bc444eb2347b2f877a69513b65529770
{
    Umbra_Vector3& umbraAABBMin;
    Umbra_Vector3& umbraAABBMax;
    UmbraVisibilityQuery*& apUmbraObject;
    VisibilityRecordArray*& apOUTVisibleObjects;
    Umbra_Vector3Array*& apOUTDynamicObjectBoundsA;
    bool& isVisible;

    bool operator()(const BSFadeNode_FlattenedGeometryData& rdata) const;
};

// src: PC_PDB_2019 0x1427b0ce0
bool lambda_bc444eb2347b2f877a69513b65529770::operator()(const BSFadeNode_FlattenedGeometryData& rdata) const
{
    bool visible;
    if (!(rdata.record.flags & 1) && rdata.radius > 0.0f)
    {
        const float radius = rdata.radius;
        Umbra_Vector3& lower = umbraAABBMin;
        Umbra_Vector3& upper = umbraAABBMax;
        UmbraVisibilityQuery* activeQuery = apUmbraObject;
        lower.x = rdata.kBound_m_kCenter.x - radius;
        lower.y = rdata.kBound_m_kCenter.y - radius;
        lower.z = rdata.kBound_m_kCenter.z - radius;
        upper.x = radius + rdata.kBound_m_kCenter.x;
        upper.y = radius + rdata.kBound_m_kCenter.y;
        upper.z = radius + rdata.kBound_m_kCenter.z;
        visible = Umbra_OcclusionBuffer_testAABBVisibility(activeQuery, lower, upper, nullptr, nullptr) != 0;
    }
    else
    {
        visible = false;
    }

    BSPreCulledObjects::ObjectRecord newRecord = {rdata.record.object, rdata.record.flags};
    if (!visible)
        newRecord.flags |= 1;

    VisibilityRecordArray* output = apOUTVisibleObjects;
    const uint32_t capacity = output->capacity;
    BSTArrayBase& base = *output;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(output);
    uint32_t index = base.AddUninitialized(allocator, capacity, sizeof(BSPreCulledObjects::ObjectRecord));
    if (index != UINT32_MAX)
        new (static_cast<BSPreCulledObjects::ObjectRecord*>(output->data) + index) BSPreCulledObjects::ObjectRecord(newRecord);

    if (visible && apOUTDynamicObjectBoundsA)
    {
        umbraAABBMin = umbraAABBMin; // Q14: Retain the separate read of the optional array pointer.
        apOUTDynamicObjectBoundsA->Add(umbraAABBMin);
        apOUTDynamicObjectBoundsA->Add(umbraAABBMax);
    }

    if (isVisible || visible)
        isVisible = true;
    else
        isVisible = visible;
    return true;
}
}   // namespace ns_BSPrecomputedVisibility_lambda_bc444eb2_operator_call

// @f4 0x1427b0e80  bsshader/visibility/BSPrecomputedVisibility.cpp:189
namespace ns_BSPrecomputedVisibility_lambda_1b5e2df3_operator_call {
struct Umbra_Vector3
{
    float x, y, z;
};

struct Umbra_Vector3ArrayScrap
{
    unsigned int Add(const Umbra_Vector3& point);
};

struct UmbraVisibilityQuery;
extern "C" bool Umbra_ShadowCullerExt_isAABBActive(UmbraVisibilityQuery* query, const Umbra_Vector3& minimum,
                              const Umbra_Vector3& maximum);

namespace BSPreCulledObjects
{
    struct ObjectRecord
    {
        const void* object;
        uint32_t flags;
    };
}

struct BSTObjectArenaScrapAlloc;

template <class T, class Alloc, unsigned int PageSize>
class BSTObjectArena
{
    void* Reserve();

public:
    void Add(T item)
    {
        new (Reserve()) T(item);
    }
};

struct BSFadeNode_FlattenedGeometryData
{
    Umbra_Vector3 kBound_m_kCenter;
    float radius;
    BSPreCulledObjects::ObjectRecord record;
};

class lambda_1b5e2df3ec943d514550d93ec9b8cbb2
{
    typedef BSTObjectArena<BSPreCulledObjects::ObjectRecord, BSTObjectArenaScrapAlloc, 512> ObjectArena;

    Umbra_Vector3& umbraAABBMin;
    Umbra_Vector3& umbraAABBMax;
    UmbraVisibilityQuery*& apUmbraObject;
    ObjectArena*& apOUTVisibleObjects;
    Umbra_Vector3ArrayScrap*& apOUTDynamicObjectBoundsA;
    bool& isVisible;

public:
    bool operator()(const BSFadeNode_FlattenedGeometryData& rdata) const;
};

// src: PC_PDB_2019 0x1427b0e80
bool lambda_1b5e2df3ec943d514550d93ec9b8cbb2::operator()(const BSFadeNode_FlattenedGeometryData& rdata) const
{
    bool visible;
    if (!(rdata.record.flags & 1) && rdata.radius > 0.0f)
    {
        const float radius = rdata.radius;
        Umbra_Vector3& lower = umbraAABBMin;
        Umbra_Vector3& upper = umbraAABBMax;
        UmbraVisibilityQuery* visibilityQuery = apUmbraObject;
        lower.x = rdata.kBound_m_kCenter.x - radius;
        lower.y = rdata.kBound_m_kCenter.y - radius;
        lower.z = rdata.kBound_m_kCenter.z - radius;
        upper.x = radius + rdata.kBound_m_kCenter.x;
        upper.y = radius + rdata.kBound_m_kCenter.y;
        upper.z = radius + rdata.kBound_m_kCenter.z;
        visible = Umbra_ShadowCullerExt_isAABBActive(visibilityQuery, lower, upper);
    }
    else
    {
        visible = false;
    }

    BSPreCulledObjects::ObjectRecord newRecord;
    newRecord.object = rdata.record.object;
    newRecord.flags = rdata.record.flags;
    if (!visible)
        newRecord.flags |= 1;
    apOUTVisibleObjects->Add(newRecord);

    if (visible && apOUTDynamicObjectBoundsA)
    {
        umbraAABBMin = umbraAABBMin;
        apOUTDynamicObjectBoundsA->Add(umbraAABBMin);
        apOUTDynamicObjectBoundsA->Add(umbraAABBMax);
    }

    isVisible = isVisible || visible;
    return true;
}
}   // namespace ns_BSPrecomputedVisibility_lambda_1b5e2df3_operator_call

// @f4 0x1427b0fe0  bsshader/visibility/BSPrecomputedVisibility.cpp:189
namespace ns_BSPrecomputedVisibility_lambda_c57c01cd_operator_call {
// src: PC_PDB_2019 (array element in the Add declaration)
struct Umbra_Vector3
{
    float x;
    float y;
    float z;
};

// src: PC_PDB_2019 0x1427b4d90
class Umbra_Vector3Array
{
public:
    unsigned int Add(const Umbra_Vector3& point);
};

namespace Umbra
{
    class OcclusionBuffer;
}

extern "C" bool Umbra_ShadowCullerExt_isAABBActive(const Umbra::OcclusionBuffer* query, const Umbra_Vector3& minimum,
                             const Umbra_Vector3& maximum);

namespace BSPreCulledObjects
{
    // src: PC_PDB_2019 (record array element)
    struct ObjectRecord
    {
        const void* object;
        uint32_t flags;
    };
}

// src: reasoned name for the input sphere and its object record
struct BSFadeNode_FlattenedGeometryData
{
    Umbra_Vector3 kBound_m_kCenter;
    float radius;
    BSPreCulledObjects::ObjectRecord record;
};

struct lambda_c57c01cdcf7597103e6d09a2b57f4430
{
    typedef BSTArray<BSPreCulledObjects::ObjectRecord, BSTArrayHeapAllocator> ObjectArray;

    Umbra_Vector3& umbraAABBMin;
    Umbra_Vector3& umbraAABBMax;
    const Umbra::OcclusionBuffer*& apUmbraObject;
    ObjectArray* const& apOUTVisibleObjects;
    Umbra_Vector3Array* const& apOUTDynamicObjectBoundsA;
    bool& isVisible;

    bool operator()(const BSFadeNode_FlattenedGeometryData& rdata) const;
};

// src: PC_PDB_2019 0x1427b0fe0
bool lambda_c57c01cdcf7597103e6d09a2b57f4430::operator()(const BSFadeNode_FlattenedGeometryData& rdata) const
{
    const uint32_t kSkipBoundsTest = 1;
    bool visible;
    if (!(rdata.record.flags & kSkipBoundsTest) && rdata.radius > 0.0f)
    {
        const float radius = rdata.radius;
        Umbra_Vector3& lower = umbraAABBMin;
        Umbra_Vector3& upper = umbraAABBMax;
        const Umbra::OcclusionBuffer* visibilityQuery = apUmbraObject;
        lower.x = rdata.kBound_m_kCenter.x - radius;
        lower.y = rdata.kBound_m_kCenter.y - radius;
        lower.z = rdata.kBound_m_kCenter.z - radius;
        upper.x = radius + rdata.kBound_m_kCenter.x;
        upper.y = radius + rdata.kBound_m_kCenter.y;
        upper.z = radius + rdata.kBound_m_kCenter.z;
        visible = Umbra_ShadowCullerExt_isAABBActive(visibilityQuery, lower, upper);
    }
    else
    {
        visible = false;
    }

    BSPreCulledObjects::ObjectRecord newRecord;
    newRecord.object = rdata.record.object;
    newRecord.flags = rdata.record.flags;
    if (!visible)
        newRecord.flags |= kSkipBoundsTest;

    ObjectArray* output = apOUTVisibleObjects;
    // Q14: Read the capacity before constructing the allocator functor.
    const uint32_t capacity = output->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(output);
    const uint32_t index = output->AddUninitialized(allocator, capacity, sizeof(newRecord));
    if (index != UINT32_MAX)
        new (static_cast<BSPreCulledObjects::ObjectRecord*>(output->data) + index)
            BSPreCulledObjects::ObjectRecord(newRecord);

    if (visible && apOUTDynamicObjectBoundsA)
    {
        // Q14: Preserve separate evaluation of the bounds capture for the first append.
        umbraAABBMin = umbraAABBMin;
        apOUTDynamicObjectBoundsA->Add(umbraAABBMin);
        apOUTDynamicObjectBoundsA->Add(umbraAABBMax);
    }

    isVisible = isVisible || visible;
    return true;
}
}   // namespace ns_BSPrecomputedVisibility_lambda_c57c01cd_operator_call

// @f4 0x1427b1150  bscore/bstarrayalg.h:351
namespace ns_AddUnique_Umbra_Tome_BSScrapArrayAllocator {
// The array allocator that hands out blocks from a scrap heap.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    ScrapHeap* scrapHeap;      // 0x00
    void* items;          // 0x08
    uint32_t capacity;    // 0x10
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapArrayAllocatorFunctor;

// One script functor the array keeps.  src: reasoned name
class ScriptFunctor;

// The array of script functors whose storage comes from a scrap heap.  src: reasoned name
class FunctorArray : public BSScrapArrayAllocator {
public:
    BSTArrayBase base;    // 0x18

    inline uint32_t Find(ScriptFunctor* const& entry) const
    {
        uint32_t found = UINT32_MAX;
        for (uint32_t index = 0; index < base.size && found == UINT32_MAX; ++index)
        {
            if (static_cast<ScriptFunctor**>(items)[index] == entry)
                found = index;
        }
        return found;
    }

    inline uint32_t Append(ScriptFunctor* const& entry)
    {
        ScrapArrayAllocatorFunctor allocator(this);
        uint32_t index = base.AddUninitialized(allocator, capacity, sizeof(ScriptFunctor*));
        if (index != UINT32_MAX)
        {
            ScriptFunctor** slot = static_cast<ScriptFunctor**>(items) + index;
            if (slot)
                *slot = entry;
        }
        return index;
    }
};

uint32_t AddUnique_Umbra_Tome_BSScrapArrayAllocator(FunctorArray* arArray, ScriptFunctor* const& arValue)
{
    uint32_t found = arArray->Find(arValue);
    if (found == UINT32_MAX)
        found = arArray->Append(arValue);
    return found;
}
}   // namespace ns_AddUnique_Umbra_Tome_BSScrapArrayAllocator

// @f4 0x1427b1200  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_NiAVObject_BSTSetKeyValuePolicy {
struct BSTScatterTableEntry
{
    uint64_t Item;
    BSTScatterTableEntry* pNext;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    BSTScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks it)
bool ScatterTable_Remove(ScatterTable* table, BSTScatterTableEntry* apTable, uint32_t auiHashValue, const uint64_t* arKey)
{
    bool removed = false;
    if (apTable) {
        BSTScatterTableEntry* pentry = &apTable[auiHashValue & (table->capacity - 1)];
        if (pentry->pNext) {
            BSTScatterTableEntry* pprev = 0;
            do {
                if (pentry->Item == *arKey) {
                    removed = true;
                    BSTScatterTableEntry* pfree = pentry->pNext;
                    if (pfree == table->sentinel) {
                        if (pprev)
                            pprev->pNext = table->sentinel;
                        pentry->pNext = 0;
                    } else {
                        pentry->pNext = 0;
                        memcpy_s(pentry, sizeof(*pentry), pfree, sizeof(*pentry));
                        pfree->pNext = 0;
                    }
                    ++table->free;
                } else {
                    pprev = pentry;
                    pentry = pentry->pNext;
                }
            } while (!removed && pentry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_NiAVObject_BSTSetKeyValuePolicy

// @f4 0x1427b15b0  bsshader/visibility/BSPrecomputedVisibility.cpp:1461
namespace ns_BSPrecomputedVisibility_MultiCellVisibilityData_DoDynamicObjectQuery_OcclusionBuffer_2 {
struct Params {
    uint64_t* apCamera;
    uint64_t* apUmbraObject;
    uint8_t* abUpdateFadeNodes;
    uint64_t* apOUTVisibleObjects;
    uint64_t* apOUTDynamicObjectBoundsA;
};

int BSPrecomputedVisibility_lambda_bc86ad17_operator_call(Params* p, uint64_t key);

struct BSTScatterTableEntry {
    uint64_t Item;
    BSTScatterTableEntry* pNext;
};

struct TableIterator {
    BSTScatterTableEntry* cur;
    BSTScatterTableEntry* end;

    TableIterator(BSTScatterTableEntry* c, BSTScatterTableEntry* e) : cur(c), end(e) {}

    TableIterator& operator++() {
        do {
            ++cur;
        } while (cur < end && !cur->pNext);
        return *this;
    }

    bool operator!=(const TableIterator& rhs) const {
        return cur != rhs.cur;
    }
};

struct MultiCellVisibilityData {
    uint32_t pad0[37];
    uint32_t DynamicObjectsA_uiSize;
    uint32_t pad98[6];
    BSTScatterTableEntry* DynamicObjectsA_pTable;

    TableIterator begin() const {
        TableIterator it(0, 0);
        if (DynamicObjectsA_pTable) {
            it.cur = DynamicObjectsA_pTable;
            it.end = DynamicObjectsA_pTable + DynamicObjectsA_uiSize;
            while (it.cur < it.end ? !it.cur->pNext : false) {
                ++it.cur;
            }
        }
        return it;
    }

    TableIterator end() const {
        if (!DynamicObjectsA_pTable) {
            return TableIterator(0, 0);
        }
        BSTScatterTableEntry* last = DynamicObjectsA_pTable + DynamicObjectsA_uiSize;
        return TableIterator(last, last);
    }
};

int BSPrecomputedVisibility_MultiCellVisibilityData_DoDynamicObjectQuery_OcclusionBuffer_2(MultiCellVisibilityData* table, uint64_t apCamera, uint64_t apUmbraObject, uint8_t abUpdateFadeNodes, uint64_t apOUTVisibleObjects, uint64_t apOUTDynamicObjectBoundsA)
{
    Params p;
    p.apCamera = &apCamera;
    p.apUmbraObject = &apUmbraObject;
    p.abUpdateFadeNodes = &abUpdateFadeNodes;
    p.apOUTVisibleObjects = &apOUTVisibleObjects;
    p.apOUTDynamicObjectBoundsA = &apOUTDynamicObjectBoundsA;

    TableIterator it = table->begin();
    TableIterator last = table->end();
    int result = 1;
    while (it != last && result == 1) {
        result = BSPrecomputedVisibility_lambda_bc86ad17_operator_call(&p, it.cur->Item);
        ++it;
    }
    return result;
}
}   // namespace ns_BSPrecomputedVisibility_MultiCellVisibilityData_DoDynamicObjectQuery_OcclusionBuffer_2

// @f4 0x1427b1670  bsshader/visibility/BSPrecomputedVisibility.cpp:1461
namespace ns_BSPrecomputedVisibility_MultiCellVisibilityData_DoDynamicObjectQuery_ShadowCullerExt_2 {
struct Params {
    uint64_t* apCamera;
    uint64_t* apUmbraObject;
    uint8_t* abUpdateFadeNodes;
    uint64_t* apOUTVisibleObjects;
    uint64_t* apOUTDynamicObjectBoundsA;
};

int BSPrecomputedVisibility_lambda_e62ec2e0_operator_call(Params* p, uint64_t key);

struct BSTScatterTableEntry {
    uint64_t Item;
    BSTScatterTableEntry* pNext;
};

struct TableIterator {
    BSTScatterTableEntry* cur;
    BSTScatterTableEntry* end;

    TableIterator(BSTScatterTableEntry* c, BSTScatterTableEntry* e) : cur(c), end(e) {}

    TableIterator& operator++() {
        do {
            ++cur;
        } while (cur < end && !cur->pNext);
        return *this;
    }

    bool operator!=(const TableIterator& rhs) const {
        return cur != rhs.cur;
    }
};

struct MultiCellVisibilityData {
    uint32_t pad0[37];
    uint32_t DynamicObjectsA_uiSize;
    uint32_t pad98[6];
    BSTScatterTableEntry* DynamicObjectsA_pTable;

    TableIterator begin() const {
        TableIterator it(0, 0);
        if (DynamicObjectsA_pTable) {
            it.cur = DynamicObjectsA_pTable;
            it.end = DynamicObjectsA_pTable + DynamicObjectsA_uiSize;
            while (it.cur < it.end ? !it.cur->pNext : false) {
                ++it.cur;
            }
        }
        return it;
    }

    TableIterator end() const {
        if (!DynamicObjectsA_pTable) {
            return TableIterator(0, 0);
        }
        BSTScatterTableEntry* last = DynamicObjectsA_pTable + DynamicObjectsA_uiSize;
        return TableIterator(last, last);
    }
};

int BSPrecomputedVisibility_MultiCellVisibilityData_DoDynamicObjectQuery_ShadowCullerExt_2(MultiCellVisibilityData* table, uint64_t apCamera, uint64_t apUmbraObject, uint8_t abUpdateFadeNodes, uint64_t apOUTVisibleObjects, uint64_t apOUTDynamicObjectBoundsA)
{
    Params p;
    p.apCamera = &apCamera;
    p.apUmbraObject = &apUmbraObject;
    p.abUpdateFadeNodes = &abUpdateFadeNodes;
    p.apOUTVisibleObjects = &apOUTVisibleObjects;
    p.apOUTDynamicObjectBoundsA = &apOUTDynamicObjectBoundsA;

    TableIterator it = table->begin();
    TableIterator last = table->end();
    int result = 1;
    while (it != last && result == 1) {
        result = BSPrecomputedVisibility_lambda_e62ec2e0_operator_call(&p, it.cur->Item);
        ++it;
    }
    return result;
}
}   // namespace ns_BSPrecomputedVisibility_MultiCellVisibilityData_DoDynamicObjectQuery_ShadowCullerExt_2

// @f4 0x1427b1730  bsshader/visibility/BSPrecomputedVisibility.cpp:1335
namespace ns_BSPrecomputedVisibility_ExecuteDynamicObjectQueryImpl_OcclusionBuffer_BSTArray {

bool GatherVisible3D_Recursive_OcclusionBuffer_BSTArray(void* a_arg, NiAVObject* a_obj, void* a_data, bool a_update, void* a_extra1, void* a_extra2);
void BSPreCulledObjects_TrackVisibility_NiAVObject(NiAVObject* a_obj);

bool BSPrecomputedVisibility_ExecuteDynamicObjectQueryImpl_OcclusionBuffer_BSTArray(NiAVObject* ap3D, void* apCamera, void* apUmbraObject, bool abUpdateFadeNodes, bool aUpdateTrackVisibility, void* apOUTVisibleObjects, void* apOUTDynamicObjectBoundsA)
{
    bool anyVisible = GatherVisible3D_Recursive_OcclusionBuffer_BSTArray(apCamera, ap3D, apUmbraObject, abUpdateFadeNodes, apOUTVisibleObjects, apOUTDynamicObjectBoundsA);
    if (abUpdateFadeNodes) {
        if (anyVisible) {
            ap3D->m_uFlags |= 1ull << 42;
        } else {
            ap3D->m_uFlags &= ~(1ull << 42);
        }
    }
    if (anyVisible && aUpdateTrackVisibility) {
        BSPreCulledObjects_TrackVisibility_NiAVObject(ap3D);
    }
    return anyVisible;
}
}   // namespace ns_BSPrecomputedVisibility_ExecuteDynamicObjectQueryImpl_OcclusionBuffer_BSTArray

// @f4 0x1427b17e0  bsshader/visibility/BSPrecomputedVisibility.cpp:1335
namespace ns_BSPrecomputedVisibility_ExecuteDynamicObjectQueryImpl_OcclusionBuffer_BSTObjectArena {

bool GatherVisible3D_Recursive_OcclusionBuffer_BSTObjectArena(void* a_arg, NiAVObject* a_obj, void* a_data, bool a_update, void* a_extra1, void* a_extra2);
void BSPreCulledObjects_TrackVisibility_NiAVObject(NiAVObject* a_obj);

bool BSPrecomputedVisibility_ExecuteDynamicObjectQueryImpl_OcclusionBuffer_BSTObjectArena(NiAVObject* ap3D, void* apCamera, void* apUmbraObject, bool abUpdateFadeNodes, bool aUpdateTrackVisibility, void* apOUTVisibleObjects, void* apOUTDynamicObjectBoundsA)
{
    bool anyVisible = GatherVisible3D_Recursive_OcclusionBuffer_BSTObjectArena(apCamera, ap3D, apUmbraObject, abUpdateFadeNodes, apOUTVisibleObjects, apOUTDynamicObjectBoundsA);
    if (abUpdateFadeNodes) {
        if (anyVisible) {
            ap3D->m_uFlags |= 1ull << 42;
        } else {
            ap3D->m_uFlags &= ~(1ull << 42);
        }
    }
    if (anyVisible && aUpdateTrackVisibility) {
        BSPreCulledObjects_TrackVisibility_NiAVObject(ap3D);
    }
    return anyVisible;
}
}   // namespace ns_BSPrecomputedVisibility_ExecuteDynamicObjectQueryImpl_OcclusionBuffer_BSTObjectArena

// @f4 0x1427b1890  bsshader/visibility/BSPrecomputedVisibility.cpp:1335
namespace ns_BSPrecomputedVisibility_ExecuteDynamicObjectQueryImpl_ShadowCullerExt_BSTArray {

bool GatherVisible3D_Recursive_ShadowCullerExt_BSTArray(void* a, NiAVObject* self, void* c, bool flag, void* d, void* e);
void BSPreCulledObjects_TrackVisibility_NiAVObject(NiAVObject* self);

bool BSPrecomputedVisibility_ExecuteDynamicObjectQueryImpl_ShadowCullerExt_BSTArray(NiAVObject* ap3D, void* apCamera, void* apUmbraObject, bool abUpdateFadeNodes, bool aUpdateTrackVisibility, void* apOUTVisibleObjects, void* apOUTDynamicObjectBoundsA)
{
    bool anyVisible = GatherVisible3D_Recursive_ShadowCullerExt_BSTArray(apCamera, ap3D, apUmbraObject, abUpdateFadeNodes, apOUTVisibleObjects, apOUTDynamicObjectBoundsA);
    if (abUpdateFadeNodes) {
        if (anyVisible)
            ap3D->m_uFlags |= 0x40000000000ULL;
        else {
            ap3D->m_uFlags &= 0xfffffbffffffffffULL;
        }
    }
    if (anyVisible && aUpdateTrackVisibility)
        BSPreCulledObjects_TrackVisibility_NiAVObject(ap3D);
    return anyVisible;
}
}   // namespace ns_BSPrecomputedVisibility_ExecuteDynamicObjectQueryImpl_ShadowCullerExt_BSTArray

// @f4 0x1427b1940  bsshader/visibility/BSPrecomputedVisibility.cpp:1335
namespace ns_BSPrecomputedVisibility_ExecuteDynamicObjectQueryImpl_ShadowCullerExt_BSTObjectArena {

bool GatherVisible3D_Recursive_ShadowCullerExt_BSTObjectArena(void* a_arg, NiAVObject* a_obj, void* a_data, bool a_update, void* a_extra1, void* a_extra2);
void BSPreCulledObjects_TrackVisibility_NiAVObject(NiAVObject* a_obj);

bool BSPrecomputedVisibility_ExecuteDynamicObjectQueryImpl_ShadowCullerExt_BSTObjectArena(NiAVObject* ap3D, void* apCamera, void* apUmbraObject, bool abUpdateFadeNodes, bool aUpdateTrackVisibility, void* apOUTVisibleObjects, void* apOUTDynamicObjectBoundsA)
{
    bool anyVisible = GatherVisible3D_Recursive_ShadowCullerExt_BSTObjectArena(apCamera, ap3D, apUmbraObject, abUpdateFadeNodes, apOUTVisibleObjects, apOUTDynamicObjectBoundsA);
    if (abUpdateFadeNodes) {
        if (anyVisible) {
            ap3D->m_uFlags |= 1ull << 42;
        } else {
            ap3D->m_uFlags &= ~(1ull << 42);
        }
    }
    if (anyVisible && aUpdateTrackVisibility) {
        BSPreCulledObjects_TrackVisibility_NiAVObject(ap3D);
    }
    return anyVisible;
}
}   // namespace ns_BSPrecomputedVisibility_ExecuteDynamicObjectQueryImpl_ShadowCullerExt_BSTObjectArena

// @f4 0x1427b19f0  bscore/bstarrayalg.h:197
int32_t Find_Umbra(const void* self, const uint64_t* val, uint32_t startIdx, const ArrayEqualFunctor<Umbra::Tome const*,Umbra::Tome const*>& arFunctor) {
    const uint32_t isize = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < isize && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}

// @f4 0x1427b1a40  bscore/bstarrayalg.h:220
namespace ns_Find_Umbra_Tome_BSScrapArrayAllocator_Umbra_Tome {
struct BSTArray_Umbra_Tome_ptr_BSScrapArrayAllocator {
    void* pScrapHeap;
    const void** pBuffer;
    signed char pad10[8];
    uint32_t iSize;
};

int Find_Umbra_Tome_BSScrapArrayAllocator_Umbra_Tome(BSTArray_Umbra_Tome_ptr_BSScrapArrayAllocator* arArray, LookupKey* arValue)
{
    int found = -1;
    for (unsigned int index = 0; index < arArray->iSize; ++index)
    {
        if (found != -1)
            break;
        const void** slot = arArray->pBuffer + index;
        if (*slot == arValue->object)
            found = index;
    }
    return found;
}
}   // namespace ns_Find_Umbra_Tome_BSScrapArrayAllocator_Umbra_Tome

// @f4 0x1427b1a90  bscore/bstset.h:102
namespace ns_BSTSetBase_ForEach_lambda_bc86ad17 {
extern "C" uint32_t BSPrecomputedVisibility_lambda_bc86ad17_operator_call(void* visitor, uint64_t key);

struct BSTScatterTableEntry {
    uint64_t Item;
    BSTScatterTableEntry* pNext;
};

struct Iter {
    BSTScatterTableEntry* cur;
    BSTScatterTableEntry* end;

    Iter(BSTScatterTableEntry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->pNext) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->pNext);
    }
};

struct BSTSetBase {
    uint8_t pad0[0xC];
    uint32_t uiSize;
    uint8_t pad1[0x18];
    BSTScatterTableEntry* pTable;

    Iter Begin() const {
        return Iter(pTable, uiSize);
    }

    BSTScatterTableEntry* End() const {
        return pTable ? pTable + uiSize : 0;
    }
};

// Iterates occupied hash-table entries until visitor returns 0.
// src: reasoned name
void TraverseEntries(BSTSetBase* table, void* arFunctor) {
    Iter it = table->Begin();
    BSTScatterTableEntry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = BSPrecomputedVisibility_lambda_bc86ad17_operator_call(arFunctor, it.cur->Item);
        it.Advance();
    }
}
}   // namespace ns_BSTSetBase_ForEach_lambda_bc86ad17

// @f4 0x1427b1b30  bscore/bstset.h:102
namespace ns_BSTSetBase_ForEach_lambda_e62ec2e0 {
// src: modding community (BSTScatterTable layout)
struct ScatterTableEntry {
    void* value;
    ScatterTableEntry* next;
};

struct ScatterTableAllocator {
    uintptr_t state;
    ScatterTableEntry* entries;
};

struct ScatterTable {
    uintptr_t allocatorState;
    uint32_t sizePolicy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    const ScatterTableEntry* sentinel;
    ScatterTableAllocator allocator;

    ScatterTableEntry* End() const
    {
        return allocator.entries ? allocator.entries + capacity : nullptr;
    }
};

// src: modding community (container traversal result)
enum ForEachResult {
    kStop,
    kContinue
};

// src: reasoned name (receives the value in each occupied entry)
struct EntryVisitor;
ForEachResult BSPrecomputedVisibility_lambda_e62ec2e0_operator_call(EntryVisitor& visitor, void* value);

// src: reasoned name (visits occupied entries until the visitor stops)
ForEachResult ForEachOccupiedEntry(const ScatterTable& table, EntryVisitor& arFunctor)
{
    ScatterTableEntry* entry = nullptr;
    ScatterTableEntry* entryLimit = nullptr;
    if (table.allocator.entries) {
        entry = table.allocator.entries;
        entryLimit = entry + table.capacity;
        while (entry < entryLimit ? entry->next == nullptr : false)
            ++entry;
    }

    ScatterTableEntry* end = table.End();
    ForEachResult result = kContinue;
    for (; entry != end && result == kContinue;) {
        result = BSPrecomputedVisibility_lambda_e62ec2e0_operator_call(arFunctor, entry->value);
        do {
            ++entry;
        } while (entry < entryLimit && !entry->next);
    }
    return result;
}
}   // namespace ns_BSTSetBase_ForEach_lambda_e62ec2e0

// @f4 0x1427b1bd0  bsshader/BSFadeNode.h:327
namespace ns_BSFadeNode_ForEachGeomArrayItem_lambda_1b5e2df3 {
struct Element
{
    uint8_t unknown000[0x20];
};

class Visitor
{
public:
    bool BSPrecomputedVisibility_lambda_1b5e2df3_operator_call(Element* element);
};

class BSFadeNode
{
public:
    void BSFadeNode_ForEachGeomArrayItem_lambda_1b5e2df3(Visitor* visitor);

    uint8_t unknown000[0x168];
    Element* kGeomArray_pBuffer;
    uint8_t unknown170[0x8];
    uint32_t kGeomArray_iSize;
};

void BSFadeNode::BSFadeNode_ForEachGeomArrayItem_lambda_1b5e2df3(Visitor* aFunc)
{
    Element* begin = kGeomArray_iSize == 0 ? 0 : kGeomArray_pBuffer;
    Element* end = kGeomArray_iSize == 0 ? 0 : kGeomArray_pBuffer + kGeomArray_iSize;
    for (Element* element = begin; element != end; ++element)
    {
        if (!aFunc->BSPrecomputedVisibility_lambda_1b5e2df3_operator_call(element))
            break;
    }
}
}   // namespace ns_BSFadeNode_ForEachGeomArrayItem_lambda_1b5e2df3

// @f4 0x1427b1c30  bsshader/BSFadeNode.h:327
namespace ns_BSFadeNode_ForEachGeomArrayItem_lambda_c57c01cd {
struct Element
{
    uint8_t unknown000[0x20];
};

class Visitor
{
public:
    bool BSPrecomputedVisibility_lambda_c57c01cd_operator_call(Element* element);
};

class BSFadeNode
{
public:
    void BSFadeNode_ForEachGeomArrayItem_lambda_c57c01cd(Visitor* visitor);

    uint8_t unknown000[0x168];
    Element* kGeomArray_pBuffer;
    uint8_t unknown170[0x8];
    uint32_t kGeomArray_iSize;
};

void BSFadeNode::BSFadeNode_ForEachGeomArrayItem_lambda_c57c01cd(Visitor* aFunc)
{
    Element* begin = kGeomArray_iSize == 0 ? 0 : kGeomArray_pBuffer;
    Element* end = kGeomArray_iSize == 0 ? 0 : kGeomArray_pBuffer + kGeomArray_iSize;
    for (Element* element = begin; element != end; ++element)
    {
        if (!aFunc->BSPrecomputedVisibility_lambda_c57c01cd_operator_call(element))
            break;
    }
}
}   // namespace ns_BSFadeNode_ForEachGeomArrayItem_lambda_c57c01cd

// @f4 0x1427b1c90  bsshader/BSFadeNode.h:327
namespace ns_BSFadeNode_ForEachGeomArrayItem_lambda_bc444eb2 {
struct Element
{
    uint8_t unknown000[0x20];
};

class Visitor
{
public:
    bool BSPrecomputedVisibility_lambda_bc444eb2_operator_call(Element* element);
};

class BSFadeNode
{
public:
    void BSFadeNode_ForEachGeomArrayItem_lambda_bc444eb2(Visitor* visitor);

    uint8_t unknown000[0x168];
    Element* kGeomArray_pBuffer;
    uint8_t unknown170[0x8];
    uint32_t kGeomArray_iSize;
};

void BSFadeNode::BSFadeNode_ForEachGeomArrayItem_lambda_bc444eb2(Visitor* aFunc)
{
    Element* begin = kGeomArray_iSize == 0 ? 0 : kGeomArray_pBuffer;
    Element* end = kGeomArray_iSize == 0 ? 0 : kGeomArray_pBuffer + kGeomArray_iSize;
    for (Element* element = begin; element != end; ++element)
    {
        if (!aFunc->BSPrecomputedVisibility_lambda_bc444eb2_operator_call(element))
            break;
    }
}
}   // namespace ns_BSFadeNode_ForEachGeomArrayItem_lambda_bc444eb2

// @f4 0x1427b1cf0  bsshader/BSFadeNode.h:327
namespace ns_BSFadeNode_ForEachGeomArrayItem_lambda_19e804ba {
struct Element
{
    uint8_t unknown000[0x20];
};

class Visitor
{
public:
    bool BSPrecomputedVisibility_lambda_19e804ba_operator_call(Element* element);
};

class BSFadeNode
{
public:
    void BSFadeNode_ForEachGeomArrayItem_lambda_19e804ba(Visitor* visitor);

    uint8_t unknown000[0x168];
    Element* kGeomArray_pBuffer;
    uint8_t unknown170[0x8];
    uint32_t kGeomArray_iSize;
};

void BSFadeNode::BSFadeNode_ForEachGeomArrayItem_lambda_19e804ba(Visitor* aFunc)
{
    Element* begin = kGeomArray_iSize == 0 ? 0 : kGeomArray_pBuffer;
    Element* end = kGeomArray_iSize == 0 ? 0 : kGeomArray_pBuffer + kGeomArray_iSize;
    for (Element* element = begin; element != end; ++element)
    {
        if (!aFunc->BSPrecomputedVisibility_lambda_19e804ba_operator_call(element))
            break;
    }
}
}   // namespace ns_BSFadeNode_ForEachGeomArrayItem_lambda_19e804ba

// @f4 0x1427b1d50  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_bc86ad17 {
extern "C" uint32_t BSPrecomputedVisibility_lambda_bc86ad17_operator_call(void* visitor, uint64_t key);

struct BSTScatterTableEntry {
    uint64_t Item;
    BSTScatterTableEntry* pNext;
};

struct Iter {
    BSTScatterTableEntry* cur;
    BSTScatterTableEntry* end;

    Iter(BSTScatterTableEntry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->pNext) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->pNext);
    }
};

struct BSTScatterTableBase {
    uint32_t pad0;
    uint32_t uiSize;
    uint8_t pad1[0x18];
    BSTScatterTableEntry* pTable;

    Iter Begin() const {
        return Iter(pTable, uiSize);
    }

    BSTScatterTableEntry* End() const {
        return pTable ? pTable + uiSize : 0;
    }
};

// Iterates occupied hash-table entries until indirect visitor returns 0.
// src: reasoned name
void TraverseEntries(BSTScatterTableBase* table, void** aFunctor) {
    Iter it = table->Begin();
    BSTScatterTableEntry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = BSPrecomputedVisibility_lambda_bc86ad17_operator_call(*aFunctor, it.cur->Item);
        it.Advance();
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_bc86ad17

// @f4 0x1427b1df0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_e62ec2e0 {
extern "C" uint32_t BSPrecomputedVisibility_lambda_e62ec2e0_operator_call(void* visitor, uint64_t key);

struct BSTScatterTableEntry {
    uint64_t Item;
    BSTScatterTableEntry* pNext;
};

struct Iter {
    BSTScatterTableEntry* cur;
    BSTScatterTableEntry* end;

    Iter(BSTScatterTableEntry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->pNext) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->pNext);
    }
};

struct BSTScatterTableBase {
    uint32_t pad0;
    uint32_t uiSize;
    uint8_t pad1[0x18];
    BSTScatterTableEntry* pTable;

    Iter Begin() const {
        return Iter(pTable, uiSize);
    }

    BSTScatterTableEntry* End() const {
        return pTable ? pTable + uiSize : 0;
    }
};

// Iterates occupied hash-table entries until indirect visitor returns 0.
// src: reasoned name
void TraverseEntries(BSTScatterTableBase* table, void** aFunctor) {
    Iter it = table->Begin();
    BSTScatterTableEntry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = BSPrecomputedVisibility_lambda_e62ec2e0_operator_call(*aFunctor, it.cur->Item);
        it.Advance();
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_e62ec2e0

// @f4 0x1427b2c70  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_NiAVObject_BSTSetKeyValuePolicy {
struct BSTScatterTableEntry {
    void* Item;
    void* pNext;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t EntryPages_Root_pVoidPrev;
    uint64_t EntryPages_Root_pVoidNext;
    BSTScatterTableEntry* entries;
};

extern uint32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback on every occupied entry, clears it, and optionally frees the storage.
void BSTScatterTableBase_KillTable_NiAVObject_BSTSetKeyValuePolicy(EntryTable* table, void (*aFunctor)(BSTScatterTableEntry*, BSTScatterTableEntry*), bool abFreeMemory)
{
    BSTScatterTableEntry* pentry = table->entries;
    if (pentry) {
        uint32_t uisize = table->count;
        if (uisize != 0) {
            do {
                --uisize;
                if (pentry->pNext) {
                    aFunctor(pentry, pentry);
                    pentry->pNext = 0;
                }
                ++pentry;
            } while (uisize != 0);
        }
        if (abFreeMemory) {
            void* memory = table->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_NiAVObject_BSTSetKeyValuePolicy

// @f4 0x1427b2d30  bsshader/visibility/BSPrecomputedVisibility.cpp:981
namespace ns_BSPrecomputedVisibility_BackgroundQuery_PrepareForQuery_Umbra_Tome {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);

void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

namespace Umbra
{
    class Tome
    {
    public:
        int getObjectCount() const;
    };
}

struct BackgroundQuery
{
    char pad[0x19000];
    char CameraTransform[0x200];
    uint32_t* pBitMask;      // 0x19200
    char pad2[0x10];
    int ObjectCount;        // 0x19218

    void BSPrecomputedVisibility_BackgroundQuery_PrepareForQuery_Umbra_Tome(void* a, Umbra::Tome* c);
};

void Umbra_Query_init_Tome(BackgroundQuery* self, Umbra::Tome* c);
void BSPrecomputedVisibility_SetupUmbraCameraTransform(void* a, void* block);

static void* AllocBits(int n)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    size_t words = (size_t)(int64_t)(n + 31);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (words * 4) >> 5, 16, true);
}

static void FreeBits(uint32_t*& p)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, true);
}

void BackgroundQuery::BSPrecomputedVisibility_BackgroundQuery_PrepareForQuery_Umbra_Tome(void* apCamera, Umbra::Tome* apTome)
{
    Umbra_Query_init_Tome(this, apTome);
    int newObjectCount = apTome->getObjectCount();
    BSPrecomputedVisibility_SetupUmbraCameraTransform(apCamera, CameraTransform);
    if (ObjectCount < newObjectCount || !pBitMask) {
        if (pBitMask)
            FreeBits(pBitMask);
        pBitMask = (uint32_t*)AllocBits(newObjectCount);
    }
    ObjectCount = newObjectCount;
}
}   // namespace ns_BSPrecomputedVisibility_BackgroundQuery_PrepareForQuery_Umbra_Tome

// @f4 0x1427b2e20  bsshader/visibility/BSPrecomputedVisibility.cpp:932
namespace ns_BSPrecomputedVisibility_BackgroundShadowQuery_PrepareForQuery_Umbra_Tome {
// src: PC_PDB_2019 0x1427b2e20 (declaration types; members are read and written at byte offsets)

extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t MemoryManager_Instance_uiinitFence[];
int32_t Umbra_Tome_getObjectCount(uint8_t*);
uint64_t Umbra_IndexList_ctor_int(uint8_t*, uint8_t*, uint32_t, uint32_t);
uint8_t* MemoryManager_Allocate(uint8_t*, uint64_t, uint32_t, bool);
void MemoryManager_Deallocate(uint8_t*, uint8_t*, bool);
void MemoryManager_UpdateInitState(uint8_t*, uint8_t*);
void Umbra_IndexList_operator_assign(uint8_t*, uint64_t);
void Umbra_Query_init_Tome();

void BSPrecomputedVisibility_BackgroundShadowQuery_PrepareForQuery_Umbra_Tome(uint8_t* self, uint8_t* apTome, uint8_t* apShadowCuller)
{
    uint64_t l28[4];
    int32_t newObjectCount;
    uint8_t* allocate;
    uint64_t r2;
    Umbra_Query_init_Tome();
    newObjectCount = Umbra_Tome_getObjectCount(apTome);
    if (((int32_t)newObjectCount > (int32_t)*(uint32_t*)(self + 0x19030))) {
        if ((*(uint64_t*)(self + 0x19028) != (uint64_t)0)) {
            if ((*(uint32_t*)MemoryManager_Instance_uiinitFence != 2)) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, (uint8_t*)*(uint64_t*)(self + 0x19028), true);
        }
        if ((*(uint32_t*)MemoryManager_Instance_uiinitFence != 2)) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, MemoryManager_Instance_uiinitFence);
        }
        allocate = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, ((uint64_t)(int64_t)newObjectCount << (uint8_t)0x2), 0x10, true);
        *(uint64_t*)(self + 0x19028) = (uint64_t)allocate;
        r2 = Umbra_IndexList_ctor_int(((uint8_t*)l28), allocate, (uint32_t)newObjectCount, 0);
        Umbra_IndexList_operator_assign((self + 0x19008), r2);
    }
    *(uint64_t*)(self + 0x19000) = (uint64_t)apShadowCuller;
    ((uint32_t*)(self + 0x19030))[0] = (uint32_t)newObjectCount;
}
}   // namespace ns_BSPrecomputedVisibility_BackgroundShadowQuery_PrepareForQuery_Umbra_Tome

// @f4 0x1427b2f10  bsshader/visibility/BSPrecomputedVisibility.cpp:981
namespace ns_BSPrecomputedVisibility_BackgroundQuery_PrepareForQuery {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);

void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

struct BackgroundQuery
{
    char pad[0x19000];
    char CameraTransform[0x200];
    uint32_t* pBitMask;      // 0x19200
    char pad2[0x10];
    int ObjectCount;        // 0x19218

    void BSPrecomputedVisibility_BackgroundQuery_PrepareForQuery(void* a, void* c);
};

void Umbra_Query_init_TomeCollection(BackgroundQuery* self, void* c);
int Umbra_TomeCollection_getObjectCount(void* c);
void BSPrecomputedVisibility_SetupUmbraCameraTransform(void* a, void* block);

static void* AllocBits(int n)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    size_t words = (size_t)(int64_t)(n + 31);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (words * 4) >> 5, 16, true);
}

static void FreeBits(uint32_t*& p)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, true);
}

void BackgroundQuery::BSPrecomputedVisibility_BackgroundQuery_PrepareForQuery(void* apCamera, void* apTome)
{
    Umbra_Query_init_TomeCollection(this, apTome);
    int newObjectCount = Umbra_TomeCollection_getObjectCount(apTome);
    BSPrecomputedVisibility_SetupUmbraCameraTransform(apCamera, CameraTransform);
    if (ObjectCount < newObjectCount || !pBitMask) {
        if (pBitMask)
            FreeBits(pBitMask);
        pBitMask = (uint32_t*)AllocBits(newObjectCount);
    }
    ObjectCount = newObjectCount;
}
}   // namespace ns_BSPrecomputedVisibility_BackgroundQuery_PrepareForQuery

// @f4 0x1427b30f0  bsresource/bsresourceentryqueue.h:275
namespace ns_BSResource_EntryBucketQueue_Process_lambda_6ffcadb8 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct BSResource_Entry {
    uint8_t field_00[0x18];
    BSResource_Entry* pNext;
};

struct BSResource_EntryQueue {
    long Lock;
    BSResource_Entry* pHead;
    BSResource_Entry** ppTail;
};

struct BSResource_EntryBucketQueue {
    BSResource_EntryQueue Buckets[32];
    long uiStep;
};

struct NodeSink {
    void* target;
};

void BSResource_EntryDBBase_ReleaseEntry_BSPrecomputedVisibility(void* target, BSResource_Entry* node, uint32_t index);

// Takes the next slot of a ring, pops one node under that slot's lock and hands it on; repeats while nodes remain.
void BSResource_EntryBucketQueue_Process_lambda_6ffcadb8(BSResource_EntryBucketQueue* ring, NodeSink* aFunctor)
{
    long oldValue;
    do {
        oldValue = ring->uiStep;
    } while (_InterlockedCompareExchange(&ring->uiStep, (oldValue + 1) & 0x1f, oldValue) != oldValue);

    uint32_t index = oldValue;
    BSResource_EntryQueue* bucket = &ring->Buckets[index];
    BSResource_Entry* node = 0;
    for (;;) {
        unsigned int spins = 0;
        while (_InterlockedCompareExchange(&bucket->Lock, 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
        BSResource_Entry* first = bucket->pHead;
        bool found;
        if (first) {
            node = first;
            bucket->pHead = first->pNext;
            first->pNext = 0;
            found = true;
            if (!bucket->pHead)
                bucket->ppTail = &bucket->pHead;
        } else {
            found = false;
        }
        _mm_mfence();
        _InterlockedExchange(&bucket->Lock, 0);
        if (!found)
            break;
        BSResource_EntryDBBase_ReleaseEntry_BSPrecomputedVisibility(aFunctor->target, node, index);
    }
}
}   // namespace ns_BSResource_EntryBucketQueue_Process_lambda_6ffcadb8

// @f4 0x1427b31e0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_NiAVObject_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor {
struct BSTScatterTableEntry {
    uint64_t Item;
    BSTScatterTableEntry* pNext;

    BSTScatterTableEntry(const uint64_t& newKey, BSTScatterTableEntry* nextEntry)
        : Item(newKey), pNext(nextEntry) {}
};

struct ScatterTable;
extern BSTScatterTableEntry* BSTScatterTableKernel_GetNewEntry_NiAVObject_BSTSetKeyValuePolicy(ScatterTable* table, BSTScatterTableEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    BSTScatterTableEntry* sentinel;

    // src: reasoned name (insert 8-byte key into scatter set without growing)
    bool InsertEntry(BSTScatterTableEntry* entries, uint32_t hash, const uint64_t* key);
};

bool ScatterTable::InsertEntry(BSTScatterTableEntry* entries, uint32_t auiHashValue, const uint64_t* aKey) {
    bool result = false;
    if (entries) {
        BSTScatterTableEntry* phead = &entries[auiHashValue & (capacity - 1)];
        if (!phead->pNext) {
            new (phead) BSTScatterTableEntry(*aKey, sentinel);
            --freeCount;
            result = true;
        } else {
            BSTScatterTableEntry* cur = phead;
            do {
                if (cur->Item == *aKey) {
                    result = true;
                    break;
                }
                cur = cur->pNext;
            } while (cur != sentinel);

            if (!result) {
                BSTScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_NiAVObject_BSTSetKeyValuePolicy(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, phead->Item, 0);
                    BSTScatterTableEntry* pcoll = &entries[existingHash & (capacity - 1)];
                    if (phead == pcoll) {
                        new (freeEntry) BSTScatterTableEntry(*aKey, phead->pNext);
                        phead->pNext = freeEntry;
                    } else {
                        while (pcoll->pNext != phead) {
                            pcoll = pcoll->pNext;
                        }
                        memcpy_s(freeEntry, sizeof(BSTScatterTableEntry), phead, sizeof(BSTScatterTableEntry));
                        pcoll->pNext = freeEntry;
                        new (phead) BSTScatterTableEntry(*aKey, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_NiAVObject_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor

// @f4 0x1427b3310  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_NiAVObject_BSTSetKeyValuePolicy_BSTScatterTableKernel {
struct HashPolicy;
struct EqualityPolicy;


struct HashTable
{
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    void* allocator;
    HashEntry* entries;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* result, uintptr_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_NiAVObject_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(HashTable* table, HashEntry* entries, uint32_t hash, const uintptr_t& key,
                   const HashPolicy* hashPolicy, const EqualityPolicy* equalityPolicy);
void BSTScatterTableBase_Rehash_NiAVObject_BSTSetKeyValuePolicy(HashTable* table);

void BSTScatterTableBase_SetAtImpl_NiAVObject_BSTSetKeyValuePolicy_BSTScatterTableKernel(HashTable* table, const uintptr_t& aKey, const HashPolicy* aValue,
                   const EqualityPolicy* arPreviousValue)
{
    uint32_t computedHash;
    BSCRC32_GenerateCRC_uint64(&computedHash, aKey, 0);
    const uint32_t hash = computedHash;
    while (!BSTScatterTableKernel_SetAt_NiAVObject_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(table, table->entries, hash, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_NiAVObject_BSTSetKeyValuePolicy(table);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_NiAVObject_BSTSetKeyValuePolicy_BSTScatterTableKernel

// @f4 0x1427b3660  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_Umbra_Tome_ctor {
// Two pointers and a count, then a member at +0x18.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct BSScrapArray_Umbra_Tome_ptr {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unknown014;
    Member member;

    BSScrapArray_Umbra_Tome_ptr* BSScrapArray_Umbra_Tome_ctor();
};

void BSTArrayBase_ctor(Member* member);

// Starts empty and constructs the member.
BSScrapArray_Umbra_Tome_ptr* BSScrapArray_Umbra_Tome_ptr::BSScrapArray_Umbra_Tome_ctor()
{
    pScrapHeap = 0;
    pBuffer = 0;
    uiAllocSize = 0;
    BSTArrayBase_ctor(&member);
    return this;
}
}   // namespace ns_BSScrapArray_Umbra_Tome_ctor

// @f4 0x1427b3690  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_Umbra_Vector3_ctor {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<Umbra::Vector3>: a BSTArray<Umbra::Vector3, BSScrapArrayAllocator>.
class Umbra_Vector3ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    Umbra_Vector3ScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
Umbra_Vector3ScrapArray* Umbra_Vector3ScrapArray::BSScrapArray(uint32_t auiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, auiReserveSize, 12  /* sizeof(Umbra::Vector3) */);
    return this;
}
}   // namespace ns_BSScrapArray_Umbra_Vector3_ctor

// @f4 0x1427b3700  bscore/BSTArray.inl:43
namespace ns_BSTArray_Umbra_Tome_BSScrapArrayAllocator_ctor {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct BSTArray_Umbra_Tome_ptr_BSScrapArrayAllocator {
    void* pScrapHeap;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* BSTArrayBase_ctor(BSTArrayBase* base);

BSTArray_Umbra_Tome_ptr_BSScrapArrayAllocator* BSTArray_Umbra_Tome_BSScrapArrayAllocator_ctor(BSTArray_Umbra_Tome_ptr_BSScrapArrayAllocator* self)
{
    self->pScrapHeap = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_Umbra_Tome_BSScrapArrayAllocator_ctor

// @f4 0x1427b3730  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_CellVisibilityDataRecord {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_CellVisibilityDataRecord: construct the array allocator and base, then return it.
void* BSTArray_ctor_CellVisibilityDataRecord(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_CellVisibilityDataRecord

// @f4 0x1427b3750  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_MultiCellVisibilityData {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_MultiCellVisibilityData: construct the array allocator and base, then return it.
void* BSTArray_ctor_MultiCellVisibilityData(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_MultiCellVisibilityData

// @f4 0x1427b3770  bscore/BSTArray.inl:56
namespace ns_BSTArray_Umbra_Vector3_BSScrapArrayAllocator_ctor {
extern const void* const BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED initializes scrap-backed storage and reserves the requested element count.
uint8_t* InitializeScrapArrayForCByteEntries(uint8_t* fields, uint32_t aiReserveSize) {
    *reinterpret_cast<uint64_t*>(fields) = 0;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint32_t*>(fields + 0x10) = 0;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    BSTArrayBase_ctor(entries);
    const void* callback[] = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, fields};
    BSTArrayBase_InitialReserve(entries, callback, aiReserveSize, 0xc);
    return fields;
}
}   // namespace ns_BSTArray_Umbra_Vector3_BSScrapArrayAllocator_ctor

// @f4 0x1427b3990  bsshader/visibility/BSPrecomputedVisibility.cpp:972
namespace ns_BSPrecomputedVisibility_BackgroundQuery_ctor {
struct BackgroundQuery;

struct CameraTransform
{
	char m_mem[0x200];
};

struct BackgroundQuery
{
	char pad00[0x19000];
	CameraTransform k19000;
	unsigned __int64 pBitMask;
	unsigned __int64 pOcclusionBuffer;
	char pad19210[0x8];
	unsigned int ObjectCount;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void Umbra_QueryExt_ctor();
void Umbra_CameraTransform_ctor_2(void*);
void MemoryManager_UpdateInitState(void*, void*);
unsigned __int64 Umbra_OcclusionBuffer_ctor_2(unsigned __int64);

BackgroundQuery* BSPrecomputedVisibility_BackgroundQuery_ctor(BackgroundQuery* apThis)
{
	Umbra_QueryExt_ctor();
	Umbra_CameraTransform_ctor_2(&apThis->k19000);
	apThis->pBitMask = 0;
	apThis->ObjectCount = 0;
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	unsigned __int64 r3 = (unsigned __int64)MemoryManager_Instance_cbuffer.Allocate(0x10800, 0, false);
	if (r3)
	{
	unsigned __int64 r4 = Umbra_OcclusionBuffer_ctor_2(r3);
	apThis->pOcclusionBuffer = r4;
	return apThis;
	}
	apThis->pOcclusionBuffer = 0;
	return apThis;
}
}   // namespace ns_BSPrecomputedVisibility_BackgroundQuery_ctor

// @f4 0x1427b3a30  bsshader/visibility/BSPrecomputedVisibility.cpp:909
namespace ns_BSPrecomputedVisibility_BackgroundShadowQuery_ctor {
struct IndexList
{
	char m_mem[0x20];
};

struct BackgroundShadowQuery
{
	char pad00[0x19000];
	unsigned __int64 pShadowCuller;
	IndexList StaticCasters;
	unsigned __int64 pStaticCasterBuffer;
	unsigned int ObjectCount;
	unsigned int JobIndex;
};
void Umbra_QueryExt_ctor(BackgroundShadowQuery* apThis);
void Umbra_IndexList_ctor(void* apThis);

BackgroundShadowQuery* BSPrecomputedVisibility_BackgroundShadowQuery_ctor(BackgroundShadowQuery* apThis)
{
	Umbra_QueryExt_ctor(apThis);
	apThis->pShadowCuller = 0;
	Umbra_IndexList_ctor(&apThis->StaticCasters);
	apThis->pStaticCasterBuffer = 0;
	apThis->ObjectCount = 0;
	apThis->JobIndex = 0xffffffff;
	return apThis;
}
}   // namespace ns_BSPrecomputedVisibility_BackgroundShadowQuery_ctor

// @f4 0x1427b3b40  bsshader/visibility/BSPrecomputedVisibility.h:298
namespace ns_BSPrecomputedVisibility_MultiCellVisibilityData_TomeCollectionBuildTask_ctor {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);

enum IO_TASK_PRIORITY {
    IO_TASK_PRIORITY_MID = 3
};

class IOTask {
public:
    IOTask(IO_TASK_PRIORITY priority, bool init);
    virtual void GenerateKey();
    char pad[0x38];
};

struct CellArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
    CellArray() {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

namespace BSPrecomputedVisibility {
namespace MultiCellVisibilityData {

class TomeCollectionBuildTask : public IOTask {
public:
    void* spTomeCollection;
    void* spPreviousTomeCollection;
    CellArray CellVisibilityDataA;
    TomeCollectionBuildTask();
    virtual void GenerateKey() {}
};

// src: PC_PDB_2019 0x1427b3b40
TomeCollectionBuildTask::TomeCollectionBuildTask()
    : IOTask(IO_TASK_PRIORITY_MID, false), spTomeCollection(0), spPreviousTomeCollection(0) {
}

} // namespace MultiCellVisibilityData
} // namespace BSPrecomputedVisibility
}   // namespace ns_BSPrecomputedVisibility_MultiCellVisibilityData_TomeCollectionBuildTask_ctor

// @f4 0x1427b3b90
namespace ns_BSScrapArray_Umbra_Tome_dtor {
struct BSScrapArray_Umbra_Tome_ptr {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_Umbra_Tome_dtor();
};

void BSScrapArrayAllocator_Deallocate(BSScrapArray_Umbra_Tome_ptr* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void BSScrapArray_Umbra_Tome_ptr::BSScrapArray_Umbra_Tome_dtor()
{
    if (pBuffer) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_Umbra_Tome_dtor

// @f4 0x1427b3bc0
namespace ns_BSScrapArray_Umbra_Vector3_dtor {
struct BSScrapArray_Umbra_Vector3 {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_Umbra_Vector3_dtor();
};

void BSScrapArrayAllocator_Deallocate(BSScrapArray_Umbra_Vector3* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void BSScrapArray_Umbra_Vector3::BSScrapArray_Umbra_Vector3_dtor()
{
    if (pBuffer) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_Umbra_Vector3_dtor

// @f4 0x1427b3bf0  bscore/BSTArray.inl:155
namespace ns_BSTArray_Umbra_Tome_BSScrapArrayAllocator_dtor {
struct BSTArray_Umbra_Tome_ptr_BSScrapArrayAllocator {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_Umbra_Tome_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(BSTArray_Umbra_Tome_ptr_BSScrapArrayAllocator* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void BSTArray_Umbra_Tome_ptr_BSScrapArrayAllocator::BSTArray_Umbra_Tome_BSScrapArrayAllocator_dtor()
{
    if (pBuffer) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_Umbra_Tome_BSScrapArrayAllocator_dtor

// @f4 0x1427b3c20  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_CellVisibilityDataRecord {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};

void BSTArray_DestructItems_CellVisibilityDataRecord(Array* apThis, uint32_t auiStart, uint32_t auiCount);
void BSTArrayBase_dtor(BSTArrayBase* apThis);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apThis);

void BSTArray_dtor_CellVisibilityDataRecord(Array* apThis)
{
	if (apThis->kAlloc.data)
	{
		BSTArray_DestructItems_CellVisibilityDataRecord(apThis, 0, apThis->kBase.size);
		apThis->kAlloc.Deallocate();
		apThis->kBase.size = 0;
	}
	BSTArrayBase_dtor(&apThis->kBase);
	BSTArrayHeapAllocator_dtor(&apThis->kAlloc);
}
}   // namespace ns_BSTArray_dtor_CellVisibilityDataRecord

// @f4 0x1427b3c60  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_MultiCellVisibilityData {
struct Elem { RefBase* spObj; uint64_t unk08; };

struct BSTArray {
    Elem* pBuffer;
    uint64_t cap;
    uint32_t iSize;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_dtor_MultiCellVisibilityData();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void BSTArray::BSTArray_dtor_MultiCellVisibilityData() {
    Elem* p = pBuffer;
    if (p) {
        if (iSize) {
            size_t i = iSize;
            do {
                if (p->spObj) {
                    p->spObj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        iSize = 0;
    }
    BSTArrayBase_dtor(&iSize);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace ns_BSTArray_dtor_MultiCellVisibilityData

// @f4 0x1427b3cd0  bscore/BSTArray.inl:155
namespace ns_BSTArray_Umbra_Vector3_BSScrapArrayAllocator_dtor {
struct BSTArray_Umbra_Vector3_BSScrapArrayAllocator {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_Umbra_Vector3_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(BSTArray_Umbra_Vector3_BSScrapArrayAllocator* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void BSTArray_Umbra_Vector3_BSScrapArrayAllocator::BSTArray_Umbra_Vector3_BSScrapArrayAllocator_dtor()
{
    if (pBuffer) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_Umbra_Vector3_BSScrapArrayAllocator_dtor

// @f4 0x1427b3d50  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_NiAVObject_BSTSetKeyValuePolicy {
struct Entry {
    uint64_t field_00;
    void* resource;
};

struct BSTScatterTableBase {
    uint32_t field_00;
    Counts counts;
    uint32_t uiLastFree;
    uint8_t field_10[16];
    Entry* pTable;
};

void BSTScatterTableKernel_NoOpFunctor_NiAVObject_BSTSetKeyValuePolicy(Entry* entry, Entry* source);
void MemoryManager_UpdateInitState(void* heap, void* guard);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

// Releases every entry's resource, frees the entry block and clears the counts.
void BSTScatterTableBase_dtor_NiAVObject_BSTSetKeyValuePolicy(BSTScatterTableBase* container)
{
    Entry* entries = container->pTable;
    if (entries) {
        Entry* entry = entries;
        uint32_t remaining = container->counts.count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->resource) {
                    BSTScatterTableKernel_NoOpFunctor_NiAVObject_BSTSetKeyValuePolicy(entry, entry);
                    entry->resource = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        void* block = container->pTable;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->pTable = 0;
        container->uiLastFree = 0;
    } else {
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->uiLastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_NiAVObject_BSTSetKeyValuePolicy

// @f4 0x1427b3ea0  bssystem/BSTSmartPointer.h:165
namespace ns_BSTSmartPointer_dtor_TomeCollection {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSPrecomputedVisibility_TomeCollection_dtor(RefCountedBlock* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

// Drops the count of the held block; the last owner runs its finaliser and
// hands the block to the default allocator.
void BSTSmartPointer_dtor_TomeCollection(RefCountedBlock** slot)
{
    RefCountedBlock* object = *slot;
    if (object == nullptr)
        return;

    if (_InterlockedDecrement(&object->refCount) != 0)
        return;

    BSPrecomputedVisibility_TomeCollection_dtor(object);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
}
}   // namespace ns_BSTSmartPointer_dtor_TomeCollection

// @f4 0x1427b3f20  bsshader/visibility/BSPrecomputedVisibility.cpp:1006
namespace ns_BSPrecomputedVisibility_BackgroundQuery_dtor {
struct BackgroundQuery;

struct BackgroundQuery
{
	char pad00[0x19200];
	unsigned __int64 pBitMask;
	unsigned __int64 pOcclusionBuffer;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void*, void*);
void Umbra_Query_dtor(BackgroundQuery*);

void BSPrecomputedVisibility_BackgroundQuery_dtor(BackgroundQuery* apThis)
{
	unsigned __int64 u192082 = apThis->pOcclusionBuffer;
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate((void*)u192082, false);
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate((void*)(apThis->pBitMask), true);
	Umbra_Query_dtor(apThis);
}
}   // namespace ns_BSPrecomputedVisibility_BackgroundQuery_dtor

// @f4 0x1427b3fb0  bsshader/visibility/BSPrecomputedVisibility.cpp:914
namespace ns_BSPrecomputedVisibility_BackgroundShadowQuery_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

struct BackgroundShadowQuery {
    char pad00[0x19000];
    void* pShadowCuller;   // 19000
    char StaticCasters[0x20];  // 19008
    void* pStaticCasterBuffer;     // 19028
    uint32_t ObjectCount;  // 19030
    int32_t JobIndex;   // 19034
};
void Umbra_Query_dtor(BackgroundShadowQuery* object);

// Frees the block at +0x19028 on the engine heap, then destroys the rest (Umbra_Query_dtor).
void BSPrecomputedVisibility_BackgroundShadowQuery_dtor(BackgroundShadowQuery* object)
{
    if (object->pStaticCasterBuffer) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object->pStaticCasterBuffer, true);
    }
    Umbra_Query_dtor(object);
}
}   // namespace ns_BSPrecomputedVisibility_BackgroundShadowQuery_dtor

// @f4 0x1427b4010  bsshader/visibility/BSPrecomputedVisibility.h:76
namespace ns_BitBuffer_dtor {
struct BitBuffer { unsigned int* pBuffer; };   // the members used here

extern "C" void MemoryManager_UpdateInitState(void* self, void* arg);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, uint8_t flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

extern "C" void BitBuffer_dtor(BitBuffer* self)
{
    if (self->pBuffer != nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self->pBuffer, 1);
    }
}
}   // namespace ns_BitBuffer_dtor

// @f4 0x1427b40c0
namespace ns_BSPrecomputedVisibility_MultiCellVisibilityData_TomeCollectionBuildTask_dtor {
class MemoryManager;
void BSPrecomputedVisibility_MultiCellVisibilityData_TomeCollectionBuildTask_dtor(uint8_t *self);
class MemoryManager {
    friend void BSPrecomputedVisibility_MultiCellVisibilityData_TomeCollectionBuildTask_dtor(uint8_t *self);
public:
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void BSTArrayBase_dtor(uint8_t *);
void BSTArrayHeapAllocator_Deallocate(uint8_t *);
void BSTArrayHeapAllocator_dtor(uint8_t *);
void IOTask_dtor(uint8_t *);
void BSPrecomputedVisibility_TomeCollection_dtor(uint8_t *);
void BSTArray_DestructItems_CellVisibilityDataRecord(uint8_t *, uint32_t, uint32_t);

void BSPrecomputedVisibility_MultiCellVisibilityData_TomeCollectionBuildTask_dtor(uint8_t *self)
{
    struct { uint8_t *v; } w_v1;

    if (*(int64_t *)(self + 0x50) != 0) {
        BSTArray_DestructItems_CellVisibilityDataRecord((uint8_t *)(self + 0x50),0,*(uint32_t *)(self + 0x60));
        BSTArrayHeapAllocator_Deallocate((uint8_t *)(self + 0x50));
        *(uint32_t *)(self + 0x60) = 0;
    }
    BSTArrayBase_dtor((uint8_t *)(self + 0x60));
    BSTArrayHeapAllocator_dtor((uint8_t *)(self + 0x50));
    w_v1.v = *(uint8_t **)(self + 0x48);
    if (w_v1.v != (uint8_t *)0x0) {
        if (_InterlockedDecrement((long *)&*w_v1.v) == 0) {
            BSPrecomputedVisibility_TomeCollection_dtor(w_v1.v);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
            }
            ((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Deallocate((void *)(w_v1.v), false);
        }
    }
    w_v1.v = *(uint8_t **)(self + 0x40);
    if (w_v1.v != (uint8_t *)0x0) {
        if (_InterlockedDecrement((long *)&*w_v1.v) == 0) {
            BSPrecomputedVisibility_TomeCollection_dtor(w_v1.v);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
            }
            ((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Deallocate((void *)(w_v1.v), false);
        }
    }
    IOTask_dtor(self);
    return;
}
}   // namespace ns_BSPrecomputedVisibility_MultiCellVisibilityData_TomeCollectionBuildTask_dtor

// @f4 0x1427b41b0  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_BSPrecomputedVisibility {
struct BSPrecomputedVisibility_TomeCollection {
    uint32_t uiRefCount;
};

struct BSTSmartPointer_BSPrecomputedVisibility_TomeCollection {
    BSPrecomputedVisibility_TomeCollection* pPtr;
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void BSPrecomputedVisibility_TomeCollection_dtor(BSPrecomputedVisibility_TomeCollection* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Reference-counted handle assignment: shares the other handle's object and releases the old one.
BSTSmartPointer_BSPrecomputedVisibility_TomeCollection* BSTSmartPointer_operator_assign_BSPrecomputedVisibility(BSTSmartPointer_BSPrecomputedVisibility_TomeCollection* handle, BSTSmartPointer_BSPrecomputedVisibility_TomeCollection* aRhs)
{
    BSPrecomputedVisibility_TomeCollection* incoming = aRhs->pPtr;
    BSPrecomputedVisibility_TomeCollection* previous = handle->pPtr;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(reinterpret_cast<long*>(&incoming->uiRefCount));
        handle->pPtr = incoming;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->uiRefCount)) == 0) {
            BSPrecomputedVisibility_TomeCollection_dtor(previous);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(previous, false);
        }
    }
    return handle;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSPrecomputedVisibility

// @f4 0x1427b4230  bssystem/BSTSmartPointer.h:175
namespace ns_BSTSmartPointer_operator_assign_BSPrecomputedVisibility_2 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void BSPrecomputedVisibility_TomeCollection_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void** BSTSmartPointer_operator_assign_BSPrecomputedVisibility_2(void** self, long* apRhs) {
    long* old = static_cast<long*>(*self);
    if (apRhs != old) {
        if (apRhs != nullptr) {
            _InterlockedIncrement(apRhs);
        }
        *self = apRhs;
        if (old != nullptr && _InterlockedDecrement(old) == 0) {
            BSPrecomputedVisibility_TomeCollection_dtor(old);
            HeapFree(old);
        }
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSPrecomputedVisibility_2

// @f4 0x1427b42a0  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_operator_assign_BSPrecomputedVisibility {
struct IOTask
{
	virtual ~IOTask();
	char pad08[0x28];
	long iRefCount;
};

IOTask** NiPointer_operator_assign_BSPrecomputedVisibility(IOTask** apThis, IOTask* apObject)
{
	IOTask* pOld = *apThis;
	if (pOld != apObject)
	{
		if (apObject)
			_InterlockedIncrement(&apObject->iRefCount);
		*apThis = apObject;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			delete pOld;
	}
	return apThis;
}
}   // namespace ns_NiPointer_operator_assign_BSPrecomputedVisibility

// @f4 0x1427b42e0
namespace ns_BSPrecomputedVisibility_CellVisibilityDataRecord_operator_assign {
struct BSPrecomputedVisibility_CellVisibilityData
{
    long uiRefCount;
};

struct BSPrecomputedVisibility_CellVisibilityDataRecord
{
    BSPrecomputedVisibility_CellVisibilityData* spVisData;
    uint32_t CellID;
};

void BSPrecomputedVisibility_CellVisibilityData_scalar_deleting_dtor(BSPrecomputedVisibility_CellVisibilityData* object, int destroy);

BSPrecomputedVisibility_CellVisibilityDataRecord* BSPrecomputedVisibility_CellVisibilityDataRecord_operator_assign(BSPrecomputedVisibility_CellVisibilityDataRecord* self, BSPrecomputedVisibility_CellVisibilityDataRecord* source)
{
    BSPrecomputedVisibility_CellVisibilityData* previous = self->spVisData;
    BSPrecomputedVisibility_CellVisibilityData* incoming = source->spVisData;

    if (incoming != previous)
    {
        if (incoming != 0)
            _InterlockedIncrement(&incoming->uiRefCount);

        self->spVisData = incoming;

        if (previous != 0 && _InterlockedDecrement(&previous->uiRefCount) == 0)
            BSPrecomputedVisibility_CellVisibilityData_scalar_deleting_dtor(previous, 1);
    }

    self->CellID = source->CellID;
    return self;
}
}   // namespace ns_BSPrecomputedVisibility_CellVisibilityDataRecord_operator_assign

// @f4 0x1427b4500
namespace ns_BSPrecomputedVisibility_BackgroundQuery_vector_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void*,int*);
void MemoryManager_Deallocate(void*,void*,bool);

struct BackgroundQuery
{
    uint8_t unk00[0x19200];
    void* pBitMask;
    void* pOcclusionBuffer;
    uint8_t unk19210[0x10];
};

struct Header
{
    int32_t count;
    int32_t unk04;
};

void Umbra_Query_dtor(BackgroundQuery* object);
void BSPrecomputedVisibility_BackgroundQuery_dtor(BackgroundQuery* objects, uint32_t flags);

static inline void EnsureAllocator()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState((void*)(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
}

void* BSPrecomputedVisibility_BackgroundQuery_vector_deleting_dtor(BackgroundQuery* objects, uint32_t flags)
{
    if (flags & 2)
    {
        int32_t count = ((Header*)objects)[-1].count;
        Header* header = (Header*)objects - 1;
        BackgroundQuery* object = objects + count;
        while (--count >= 0)
        {
            --object;
            void* second = object->pOcclusionBuffer;
            EnsureAllocator();
            MemoryManager_Deallocate((void*)(&MemoryManager_Instance_cbuffer), second, false);
            EnsureAllocator();
            MemoryManager_Deallocate((void*)(&MemoryManager_Instance_cbuffer), object->pBitMask, true);
            Umbra_Query_dtor(object);
        }
        if (flags & 1)
        {
            EnsureAllocator();
            MemoryManager_Deallocate((void*)(&MemoryManager_Instance_cbuffer), header, false);
        }
        return header;
    }
    BSPrecomputedVisibility_BackgroundQuery_dtor(objects, flags);
    if (flags & 1)
    {
        EnsureAllocator();
        MemoryManager_Deallocate((void*)(&MemoryManager_Instance_cbuffer), objects, false);
    }
    return objects;
}
}   // namespace ns_BSPrecomputedVisibility_BackgroundQuery_vector_deleting_dtor

// @f4 0x1427b47c0
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_NiAVObject_BSTSetKeyValuePolicy(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}

// @f4 0x1427b4810
namespace ns_BSPrecomputedVisibility_CellVisibilityDataRecord_scalar_deleting_dtor {
extern "C" void BSPrecomputedVisibility_CellVisibilityData_scalar_deleting_dtor(void* self, int flag);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct CellVisibilityDataRecord
{
    long* spVisData;
};

extern "C" CellVisibilityDataRecord* BSPrecomputedVisibility_CellVisibilityDataRecord_scalar_deleting_dtor(CellVisibilityDataRecord* self, int flags)
{
    long* rc = self->spVisData;
    if (rc != nullptr) {
        if (_InterlockedDecrement(rc) == 0) {
            BSPrecomputedVisibility_CellVisibilityData_scalar_deleting_dtor(rc, 1);
        }
    }
    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BSPrecomputedVisibility_CellVisibilityDataRecord_scalar_deleting_dtor

// @f4 0x1427b4880
namespace ns_BSPrecomputedVisibility_MultiCellVisibilityData_scalar_deleting_dtor {
extern "C" {
void BSPrecomputedVisibility_MultiCellVisibilityData_dtor(void* self, uint32_t flags);
void MemoryManager_UpdateInitState(void* a, uint32_t* b);
void MemoryManager_Deallocate(void* a, void* sink, uint32_t c);
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

// BSPrecomputedVisibility_MultiCellVisibilityData_scalar_deleting_dtor: constructor with optional event registration.
void* BSPrecomputedVisibility_MultiCellVisibilityData_scalar_deleting_dtor(void* self, uint32_t flags)
{
    BSPrecomputedVisibility_MultiCellVisibilityData_dtor(self, flags);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSPrecomputedVisibility_MultiCellVisibilityData_scalar_deleting_dtor

// @f4 0x1427b48e0
namespace ns_BSPrecomputedVisibility_MultiCellVisibilityData_PendingDynamicObjectUpdate_scalar_deleting_dtor {
struct PendingDynamicObjectUpdate { layout::NiPointer_NiAVObject spObj; };   // the members used here

extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSPrecomputedVisibility_MultiCellVisibilityData_PendingDynamicObjectUpdate_scalar_deleting_dtor(PendingDynamicObjectUpdate* self, uint32_t flags) {
    NiAVObject* ref = self->spObj.m_pObject;
    if (ref != nullptr) {
        reinterpret_cast<NiRefObject*>(ref)->DecRefCount();
    }
    if (flags & 1) {
        HeapFree(reinterpret_cast<void**>(self));
    }
    return self;
}
}   // namespace ns_BSPrecomputedVisibility_MultiCellVisibilityData_PendingDynamicObjectUpdate_scalar_deleting_dtor

// @f4 0x1427b4950
namespace ns_Umbra_QueryExt_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void Umbra_Query_dtor(void*, int);

void* Umbra_QueryExt_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Umbra_Query_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_Umbra_QueryExt_scalar_deleting_dtor

// @f4 0x1427b49b0
namespace ns_BSPrecomputedVisibility_TomeCollection_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSPrecomputedVisibility_TomeCollection_dtor(void*, int);

void* BSPrecomputedVisibility_TomeCollection_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSPrecomputedVisibility_TomeCollection_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSPrecomputedVisibility_TomeCollection_scalar_deleting_dtor

// @f4 0x1427b4a10
namespace ns_Umbra_TomeCollection_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void Umbra_TomeCollection_dtor(void*, int);

void* Umbra_TomeCollection_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Umbra_TomeCollection_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_Umbra_TomeCollection_scalar_deleting_dtor

// @f4 0x1427b4a70
namespace ns_BSPrecomputedVisibility_MultiCellVisibilityData_TomeCollectionBuildTask_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSPrecomputedVisibility_MultiCellVisibilityData_TomeCollectionBuildTask_dtor(void*, int);

void* BSPrecomputedVisibility_MultiCellVisibilityData_TomeCollectionBuildTask_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSPrecomputedVisibility_MultiCellVisibilityData_TomeCollectionBuildTask_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSPrecomputedVisibility_MultiCellVisibilityData_TomeCollectionBuildTask_scalar_deleting_dtor

// @f4 0x1427b4af0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Umbra_Tome_BSScrapArrayAllocator_Add {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t BSTArray_Umbra_Tome_BSScrapArrayAllocator_Add(ScrapArray* array, void** aValue)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t iindex = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (iindex != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[iindex];
        if (slot) {
            *slot = *aValue;
        }
    }
    return iindex;
}
}   // namespace ns_BSTArray_Umbra_Tome_BSScrapArrayAllocator_Add

// @f4 0x1427b4b50  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BSPrecomputedVisibility_CellVisibilityDataRecord_BSPrecomputedVisibility {
struct Object;
struct CellVisibilityDataRecord;
struct Elem2_0;
struct CellVisibilityData;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct CellVisibilityDataRecord
{
	CellVisibilityData* spVisData;
	unsigned int CellID;
};

struct Elem2_0
{
	CellVisibilityData* p0;
	unsigned int u8;
	char pad0c[0x4];
};

struct CellVisibilityData
{
	volatile long uiRefCount;
};

unsigned int BSTArray_Add_CellVisibilityDataRecord(Object* apThis, CellVisibilityDataRecord* aValue)
{
	unsigned int capacity2 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int iindex = apThis->k10.AddUninitialized(kLocalm18, capacity2, 0x10);
	unsigned int v1 = (unsigned int)iindex;
	if ((unsigned int)iindex != 0xffffffff)
	{
	Elem2_0* v2 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)v1];
	if (v2)
	{
	v2->p0 = aValue->spVisData;
	CellVisibilityData* v3 = aValue->spVisData;
	if (v3)
	{
	_InterlockedIncrement(&v3->uiRefCount);
	}
	v2->u8 = aValue->CellID;
	}
	}
	return v1;
}
}   // namespace ns_BSTArray_Add_BSPrecomputedVisibility_CellVisibilityDataRecord_BSPrecomputedVisibility

// @f4 0x1427b4bd0  bscore/BSTArray.inl:616
namespace ns_BSTArray_Add_BSPrecomputedVisibility_CellVisibilityDataRecord_BSPrecomputedVisibility_2 {
// BSPrecomputedVisibility::CellVisibilityDataRecord  src: modding community (Buffout 4 PDB, name); layout src: reasoned (from the default constructor)
struct CellVisibilityDataRecord {
    CellVisibilityDataRecord() : data(0) {}

    void* data;  // src: reasoned (cleared by the constructor)
    uint64_t unset08;  // src: reasoned (not set by the constructor)
};

// BSTArray<BSPrecomputedVisibility::CellVisibilityDataRecord, BSTArrayHeapAllocator>
struct CellVisibilityDataRecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add();  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a default item at the end; returns its index, or -1 when the block could not grow.
uint32_t CellVisibilityDataRecordArray::Add()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(CellVisibilityDataRecord));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<CellVisibilityDataRecord*>(data)[iindex]) CellVisibilityDataRecord;
    }
    return iindex;
}
}   // namespace ns_BSTArray_Add_BSPrecomputedVisibility_CellVisibilityDataRecord_BSPrecomputedVisibility_2

// @f4 0x1427b4c20  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSPreCulledObjects_ObjectRecord_BSTArrayHeapAllocator_Add {
// One element of the array: two words.  src: reasoned name
struct ObjectRecord
{
    void* pObj;
    void* second;
};

// BSTArray<PairEntry, BSTArrayHeapAllocator>
struct PairEntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// Appends a copy of the element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_BSPreCulledObjects_ObjectRecord_BSTArrayHeapAllocator_Add(PairEntryArray* array, const ObjectRecord& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t iindex = array->AddUninitialized(allocator, array->capacity, sizeof(aValue));
    if (iindex != uint32_t(-1))
        ::new (static_cast<ObjectRecord*>(array->data) + iindex) ObjectRecord(aValue);
    return iindex;
}
}   // namespace ns_BSTArray_BSPreCulledObjects_ObjectRecord_BSTArrayHeapAllocator_Add

// @f4 0x1427b4c90  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_MultiCellVisibilityData {
struct Object;
struct PendingDynamicObjectUpdate;
struct Elem2_0;
struct NiAVObject;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct PendingDynamicObjectUpdate
{
	NiAVObject* spObj;
	unsigned char bIsRemoval;
};

struct Elem2_0
{
	NiAVObject* p0;
	unsigned char u8;
	char pad09[0x7];
};

struct NiAVObject
{
	char pad00[0x8];
	volatile long m_uiRefCount;
};

unsigned int BSTArray_Add_MultiCellVisibilityData(Object* apThis, PendingDynamicObjectUpdate* aValue)
{
	unsigned int capacity2 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int iindex = apThis->k10.AddUninitialized(kLocalm18, capacity2, 0x10);
	unsigned int v1 = (unsigned int)iindex;
	if ((unsigned int)iindex != 0xffffffff)
	{
	Elem2_0* v2 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)v1];
	if (v2)
	{
	v2->p0 = aValue->spObj;
	NiAVObject* v3 = aValue->spObj;
	if (v3)
	{
	_InterlockedIncrement(&v3->m_uiRefCount);
	}
	v2->p0 = v3;
	v2->u8 = (unsigned char)aValue->bIsRemoval;
	}
	}
	return v1;
}
}   // namespace ns_BSTArray_Add_MultiCellVisibilityData

// @f4 0x1427b4d10  bscore/BSTArray.inl:584
namespace ns_BSTArray_Umbra_Vector3_BSScrapArrayAllocator_Add {

// BSTArray<Umbra::Vector3, BSScrapArrayAllocator>
struct Umbra_Vector3ArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(const Vector3& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t Umbra_Vector3ArrayScrap::Add(const Vector3& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t iindex = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(Vector3));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<Vector3*>(data)[iindex]) Vector3(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_Umbra_Vector3_BSScrapArrayAllocator_Add

// @f4 0x1427b4d90  bscore/BSTArray.inl:584
namespace ns_BSTArray_Umbra_Vector3_BSTArrayHeapAllocator_Add {

// BSTArray<Umbra::Vector3, BSTArrayHeapAllocator>
struct Umbra_Vector3Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const Vector3& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t Umbra_Vector3Array::Add(const Vector3& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(Vector3));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<Vector3*>(data)[iindex]) Vector3(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_Umbra_Vector3_BSTArrayHeapAllocator_Add

// @f4 0x1427b4e10  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_Add_BSPreCulledObjects {
struct ObjectRecord
{
    uint64_t pObj;
    uint64_t second;
};

struct BSTObjectArena
{
    char pad00[0x38];
    uint32_t Size;         // 0x38

    uint32_t BSTObjectArena_Add_BSPreCulledObjects(const ObjectRecord* value);
};

ObjectRecord* BSTObjectArena_Reserve_BSPreCulledObjects(BSTObjectArena* self);

uint32_t BSTObjectArena::BSTObjectArena_Add_BSPreCulledObjects(const ObjectRecord* arElem)
{
    ObjectRecord* slot = BSTObjectArena_Reserve_BSPreCulledObjects(this);
    if (slot)
    {
        slot->pObj = arElem->pObj;
        slot->second = arElem->second;
    }
    return Size - 1;
}
}   // namespace ns_BSTObjectArena_Add_BSPreCulledObjects

// @f4 0x1427b4e60  bscore/BSTArray.inl:731
namespace ns_BSTArray_Umbra_Tome_BSScrapArrayAllocator_AddUninitialized {
struct Umbra_Tome;  // Umbra::Tome
class ScrapHeap;

// BSTArray<Umbra::Tome*, BSScrapArrayAllocator>
struct Umbra_TomePtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Umbra_TomePtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(Umbra_Tome*));
}
}   // namespace ns_BSTArray_Umbra_Tome_BSScrapArrayAllocator_AddUninitialized

// @f4 0x1427b4ea0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_CellVisibilityDataRecord {
struct BSPrecomputedVisibility_CellVisibilityDataRecord;  // BSPrecomputedVisibility::CellVisibilityDataRecord

// BSTArray<BSPrecomputedVisibility::CellVisibilityDataRecord, BSTArrayHeapAllocator>
struct BSPrecomputedVisibility_CellVisibilityDataRecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPrecomputedVisibility_CellVisibilityDataRecordArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSPrecomputedVisibility::CellVisibilityDataRecord) */);
}
}   // namespace ns_BSTArray_AddUninitialized_CellVisibilityDataRecord

// @f4 0x1427b4ee0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSPreCulledObjects {
struct BSPreCulledObjects_ObjectRecord;  // BSPreCulledObjects::ObjectRecord

// BSTArray<BSPreCulledObjects::ObjectRecord, BSTArrayHeapAllocator>
struct BSPreCulledObjects_ObjectRecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPreCulledObjects_ObjectRecordArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSPreCulledObjects::ObjectRecord) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSPreCulledObjects

// @f4 0x1427b4f20  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_MultiCellVisibilityData {
struct BSPrecomputedVisibility_MultiCellVisibilityData_PendingDynamicObjectUpdate;  // BSPrecomputedVisibility::MultiCellVisibilityData::PendingDynamicObjectUpdate

// BSTArray<BSPrecomputedVisibility::MultiCellVisibilityData::PendingDynamicObjectUpdate, BSTArrayHeapAllocator>
struct BSPrecomputedVisibility_MultiCellVisibilityData_PendingDynamicObjectUpdateArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPrecomputedVisibility_MultiCellVisibilityData_PendingDynamicObjectUpdateArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSPrecomputedVisibility::MultiCellVisibilityData::PendingDynamicObjectUpdate) */);
}
}   // namespace ns_BSTArray_AddUninitialized_MultiCellVisibilityData

// @f4 0x1427b4f60  bscore/BSTArray.inl:731
namespace ns_BSTArray_Umbra_Vector3_BSScrapArrayAllocator_AddUninitialized {
struct Umbra_Vector3;  // Umbra::Vector3
class ScrapHeap;

// BSTArray<Umbra::Vector3, BSScrapArrayAllocator>
struct Umbra_Vector3ArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Umbra_Vector3ArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 12  /* sizeof(Umbra::Vector3) */);
}
}   // namespace ns_BSTArray_Umbra_Vector3_BSScrapArrayAllocator_AddUninitialized

// @f4 0x1427b4fa0  bscore/BSTArray.inl:731
namespace ns_BSTArray_Umbra_Vector3_BSTArrayHeapAllocator_AddUninitialized {
struct Umbra_Vector3;  // Umbra::Vector3

// BSTArray<Umbra::Vector3, BSTArrayHeapAllocator>
struct Umbra_Vector3Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Umbra_Vector3Array::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 12  /* sizeof(Umbra::Vector3) */);
}
}   // namespace ns_BSTArray_Umbra_Vector3_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1427b4fe0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_NiAVObject_BSTSetKeyValuePolicy {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_NiAVObject_BSTSetKeyValuePolicy(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_NiAVObject_BSTSetKeyValuePolicy

// @f4 0x1427b5070  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Umbra_Tome_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Umbra_Tome_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_Umbra_Tome_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_Umbra_Tome_BSScrapArrayAllocator_Clear

// @f4 0x1427b50a0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_CellVisibilityDataRecord {
// BSTArray_Clear_CellVisibilityDataRecord: empties a heap array: when it has a buffer, destroys its elements (BSTArray_DestructItems_CellVisibilityDataRecord over the whole
// range), gives the buffer back when asked, and sets the size to 0. The array uses include/ BSTArray.h; the owning
// struct is a private stand-in in own words.

struct ElementArray
{
    void BSTArray_Clear_CellVisibilityDataRecord(bool release);
    void BSTArray_DestructItems_CellVisibilityDataRecord(uint32_t first, uint32_t count);   // destroys a range of elements

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void ElementArray::BSTArray_Clear_CellVisibilityDataRecord(bool abFreeMemory)
{
    if (allocator.data)
    {
        BSTArray_DestructItems_CellVisibilityDataRecord(0, base.size);
        if (abFreeMemory)
            allocator.Deallocate();
        base.size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_CellVisibilityDataRecord

// @f4 0x1427b50e0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_MultiCellVisibilityData {
struct Elem8 {
    RefBase* obj;
};
struct Elem16 {
    RefBase* spObj;
    uint64_t unk08;
};

struct BSTArray {
    Elem16* pBuffer;
    uint64_t cap;
    uint32_t iSize;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_Clear_MultiCellVisibilityData(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void BSTArray::BSTArray_Clear_MultiCellVisibilityData(bool abFreeMemory) {
    Elem16* p = pBuffer;
    if (p) {
        if (iSize) {
            size_t i = iSize;
            do {
                if (p->spObj) {
                    p->spObj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (abFreeMemory) {
            BSTArrayHeapAllocator_Deallocate();
        }
        iSize = 0;
    }
}
}   // namespace ns_BSTArray_Clear_MultiCellVisibilityData

// @f4 0x1427b5160  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Umbra_Vector3_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Umbra_Vector3_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_Umbra_Vector3_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_Umbra_Vector3_BSScrapArrayAllocator_Clear

// @f4 0x1427b51e0  bsshader/visibility/BSPrecomputedVisibility.cpp:1032
namespace ns_BSPrecomputedVisibility_BackgroundQuery_CombineResult {
class BackgroundQuery
{
public:
    void BSPrecomputedVisibility_BackgroundQuery_CombineResult(const BackgroundQuery* other);

    char pad00[0x19200];
    uint32_t* pBitMask;            // 0x19200
    void* pOcclusionBuffer;                 // 0x19208
    uint32_t LastError;             // 0x19210
    uint32_t JobIndex;
    int ObjectCount;                // 0x19218
};

void Umbra_OcclusionBuffer_combine(void* dst, void* src) throw();

void BackgroundQuery::BSPrecomputedVisibility_BackgroundQuery_CombineResult(const BackgroundQuery* arOtherQuery)
{
    Umbra_OcclusionBuffer_combine(pOcclusionBuffer, arOtherQuery->pOcclusionBuffer);
    uint32_t* pbitVector0 = pBitMask;
    const uint32_t* pbitVector1 = arOtherQuery->pBitMask;
    for (int bitIndex = 0; bitIndex < (ObjectCount + 31) / 32; ++bitIndex)
        pbitVector0[bitIndex] |= pbitVector1[bitIndex];
    if (arOtherQuery->LastError)
        LastError = arOtherQuery->LastError;
}
}   // namespace ns_BSPrecomputedVisibility_BackgroundQuery_CombineResult

// @f4 0x1427b52d0  bsshader/visibility/BSPrecomputedVisibility.cpp:686
namespace ns_BSPrecomputedVisibility_ConvertNiTransformToUmbra4x4 {
struct NiMatrix3
{
    float x;
    float y;
    float z;
    float w;
};

struct NiTransform
{
    NiMatrix3 m_Rotate[3];
    NiPoint3 m_Translate;
};

struct Matrix4x4
{
    NiMatrix3 rows[3];
    NiMatrix3 position;
};

// Copies a transform into a 4x4 form with rows 0 and 2 exchanged; rows get w = 0, the position w = 1.
void BSPrecomputedVisibility_ConvertNiTransformToUmbra4x4(const NiTransform& arTransform, Matrix4x4* arOUTMatrix)
{
    float x0 = arTransform.m_Rotate[0].x;
    float y0 = arTransform.m_Rotate[0].y;
    float z0 = arTransform.m_Rotate[0].z;
    float x1 = arTransform.m_Rotate[1].x;
    float y1 = arTransform.m_Rotate[1].y;
    float z1 = arTransform.m_Rotate[1].z;
    float x2 = arTransform.m_Rotate[2].x;
    float y2 = arTransform.m_Rotate[2].y;
    float z2 = arTransform.m_Rotate[2].z;
    arOUTMatrix->rows[0].w = 0.0f;
    arOUTMatrix->rows[1].w = 0.0f;
    arOUTMatrix->rows[2].w = 0.0f;
    arOUTMatrix->rows[0].x = x2;
    arOUTMatrix->rows[0].y = y2;
    arOUTMatrix->rows[0].z = z2;
    arOUTMatrix->rows[1].x = x1;
    arOUTMatrix->rows[1].y = y1;
    arOUTMatrix->rows[1].z = z1;
    arOUTMatrix->rows[2].x = x0;
    arOUTMatrix->rows[2].y = y0;
    arOUTMatrix->rows[2].z = z0;
    arOUTMatrix->position.x = arTransform.m_Translate.x;
    arOUTMatrix->position.y = arTransform.m_Translate.y;
    arOUTMatrix->position.z = arTransform.m_Translate.z;
    arOUTMatrix->position.w = 1.0f;

}
}   // namespace ns_BSPrecomputedVisibility_ConvertNiTransformToUmbra4x4

// @f4 0x1427b5390  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_NiAVObject_BSTSetKeyValuePolicy {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_NiAVObject_BSTSetKeyValuePolicy(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_NiAVObject_BSTSetKeyValuePolicy

// @f4 0x1427b5400  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_CellVisibilityDataRecord {
class MemoryManager {
public:
    void Deallocate(void*, bool);
    static MemoryManager& GetSingleton();
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence);

inline MemoryManager& MemoryManager::GetSingleton() {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

namespace Umbra { class Tome; }
namespace BSPrecomputedVisibility {
class CellVisibilityData {
public:
    long uiRefCount;
    Umbra::Tome* pUmbraTome;
    ~CellVisibilityData() {
        if (pUmbraTome) {
            MemoryManager::GetSingleton().Deallocate(pUmbraTome, true);
            pUmbraTome = 0;
        }
    }
    static void operator delete(void* p) {
        MemoryManager::GetSingleton().Deallocate(p, false);
    }
};
struct CellVisibilityDataRecord {
    CellVisibilityData* spVisData;
    unsigned CellID;
    ~CellVisibilityDataRecord() {
        CellVisibilityData* old = spVisData;
        if (old && _InterlockedDecrement(&old->uiRefCount) == 0)
            delete old;
    }
};
}

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x1427b5400
void BSTArray<BSPrecomputedVisibility::CellVisibilityDataRecord, BSTArrayHeapAllocator>::DestructItems(
    unsigned aiStartIndex, unsigned aiCount)
{
    typedef BSPrecomputedVisibility::CellVisibilityDataRecord Record;
    Record* ploc = static_cast<Record*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++ploc)
        ploc->~Record();
}
}   // namespace ns_BSTArray_DestructItems_CellVisibilityDataRecord

// @f4 0x1427b54d0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_MultiCellVisibilityData {
// BSTArray<BSPrecomputedVisibility::MultiCellVisibilityData::PendingDynamicObjectUpdate,
// BSTArrayHeapAllocator>::DestructItems  // src: PDB 1.10.155
// Releases the intrusive reference held by each pending dynamic-object update.

// Object referenced by a pending update: vtable, intrusive reference count, then payload.  // src: PDB 1.10.155
struct NiRefObject  // src: PDB 1.10.155
{
    virtual void firstVirtual();
    virtual void DeleteThis();
    volatile long m_uiRefCount;  // src: PDB 1.10.155
};

void BSTArray_DestructItems_MultiCellVisibilityData(BSTArrayHeapAllocator* pArray, unsigned int aiStartIndex, unsigned int aiCount)
{
    // One pending update is 16 bytes: an intrusive object pointer and a removal flag.  // src: PDB 1.10.155
    NiRefObject** pUpdate = reinterpret_cast<NiRefObject**>((char*)pArray->data + (size_t)aiStartIndex * 16);
    if (aiCount != 0)
    {
        unsigned __int64 remaining = aiCount;
        do
        {
            NiRefObject* pObject = *pUpdate;
            if (pObject != nullptr && _InterlockedDecrement(&pObject->m_uiRefCount) == 0)
                pObject->DeleteThis();
            pUpdate += 2;
        } while (--remaining != 0);
    }
}
}   // namespace ns_BSTArray_DestructItems_MultiCellVisibilityData

// @f4 0x1427b55c0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_NiAVObject_BSTSetKeyValuePolicy {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTableEntry {
    uint64_t Item;
    BSTScatterTableEntry* pNext;
};

struct BSTScatterTableBase {
    uint32_t f00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry* pTerminator;
    uint64_t f18;
    BSTScatterTableEntry* pTable;

    // Looks up a 64-bit key in the scatter table and stores it on hit.
    // src: reasoned name
    bool Find(const uint64_t* key, uint64_t* out);
};

bool BSTScatterTableBase::Find(const uint64_t* aKey, uint64_t* aValue) {
    uint32_t h;
    BSCRC32_GenerateCRC_uint64(&h, *aKey, 0);
    BSTScatterTableEntry* found = 0;
    if (pTable) {
        BSTScatterTableEntry* cur = &pTable[h & (uiSize - 1)];
        if (cur && cur->pNext) {
            uint64_t k = *aKey;
            do {
                if (cur->Item == k) {
                    found = cur;
                    break;
                }
                cur = cur->pNext;
            } while (cur && cur != pTerminator);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *aValue = found->Item;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_NiAVObject_BSTSetKeyValuePolicy

// @f4 0x1427b5650  bscore/bstset.h:68
namespace ns_BSTSetBase_GetIsElement_NiAVObject {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

struct BSTScatterTableEntry { uint64_t Item; BSTScatterTableEntry* pNext; };

struct BSTScatterTable {
    uint32_t pad0;
    uint32_t uiSize;
    uint8_t pad8[8];
    BSTScatterTableEntry* pTerminator;
    uint8_t pad18[8];
    BSTScatterTableEntry* pTable;

    __forceinline BSTScatterTableEntry* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        BSTScatterTableEntry* result = 0;
        if (pTable) {
            BSTScatterTableEntry* e = &pTable[hash & (uiSize - 1)];
            if (e && e->pNext) {
                do {
                    if (e->Item == key) { result = e; break; }
                    e = e->pNext;
                } while (e && e != pTerminator);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x8];
    BSTScatterTable table;
};

// src: reasoned name (hash-set membership test)
bool ScatterSetContains(Owner* owner, const uint64_t& arElem)
{
    return owner->table.find(arElem) ? true : false;
}
}   // namespace ns_BSTSetBase_GetIsElement_NiAVObject

// @f4 0x1427b56f0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_NiAVObject_BSTSetKeyValuePolicy {
struct BSTScatterTableEntry
{
    uint64_t Item;     // 00
    BSTScatterTableEntry* pNext;    // 08
};

struct BSTScatterTableKernel
{
    uint32_t unk00;       // 00
    uint32_t uiSize;    // 04
    uint32_t uiFree;   // 08
    uint32_t uiLastFree;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
BSTScatterTableEntry* BSTScatterTableKernel_GetNewEntry_NiAVObject_BSTSetKeyValuePolicy(BSTScatterTableKernel* table, BSTScatterTableEntry* apTable)
{
    BSTScatterTableEntry* presult = 0;
    if (table->uiFree != 0) {
        uint32_t mask = table->uiSize - 1;
        do {
            table->uiLastFree = (table->uiLastFree - 1) & mask;
            BSTScatterTableEntry* pentry = &apTable[table->uiLastFree];
            if (pentry->pNext == 0) {
                presult = pentry;
            }
        } while (presult == 0);
        --table->uiFree;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_NiAVObject_BSTSetKeyValuePolicy

// @f4 0x1427b5740  bsshader/visibility/BSPrecomputedVisibility.h:330
// Keeps the low 24 bits and sets the top seven.
uint32_t BSPrecomputedVisibility_GetOcclusionObjectID(uint32_t auiID)
{
    return (auiID & 0xFFFFFF) | 0xFE000000;
}

// @f4 0x1427b5750  bscore/BSTScatterTable.h:171
namespace ns_BSTScatterTableKernel_GetOccupied_NiAVObject_BSTSetKeyValuePolicy {
// BSTScatterTableKernel_GetOccupied_NiAVObject_BSTSetKeyValuePolicy: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct BSTScatterTableEntry {
    uint64_t Item;  // 00
    void*    pNext;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty(const BSTScatterTableEntry* a_it, const BSTScatterTableEntry* a_end)
{
    return a_it < a_end && a_it->pNext == 0;
}

BSTScatterTableEntry* BSTScatterTableKernel_GetOccupied_NiAVObject_BSTSetKeyValuePolicy(BSTScatterTableEntry* apStart, BSTScatterTableEntry* apEnd)
{
    while (IsEmpty(apStart, apEnd)) {
        ++apStart;
    }
    return apStart;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_NiAVObject_BSTSetKeyValuePolicy

// @f4 0x1427b5770  bsshader/visibility/BSPrecomputedVisibility.h:169
namespace ns_BSPrecomputedVisibility_CellVisibilityData_GetUmbraTome {
// Answers the block's secondary link.
void* BSPrecomputedVisibility_CellVisibilityData_GetUmbraTome(void** block)
{
    return block[1];
}
}   // namespace ns_BSPrecomputedVisibility_CellVisibilityData_GetUmbraTome

// @f4 0x1427b5780  bscore/BSTScatterTable.h:217
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSPrecomputedVisibility(layout::BSTScatterTableKernel_NiAVObject_NiAVObject* rcx, uint64_t apTable, uint32_t auiHashValue)
{
    uint32_t val = rcx->uiSize;
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= auiHashValue;
    result <<= 4;
    result += apTable;

    return result;
}

// @f4 0x1427b57a0  bscore/BSTScatterTable.h:215
namespace ns_BSTScatterTableKernel_HashToEntry_BSPrecomputedVisibility_2 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSPrecomputedVisibility_2(layout::BSTScatterTableKernel_NiAVObject_NiAVObject* rcx, uint64_t apTable, uint32_t auiHashValue)
{
    uint32_t val = rcx->uiSize;
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= auiHashValue;
    result <<= 4;
    result += apTable;

    return result;
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BSPrecomputedVisibility_2

// @f4 0x1427b57c0  bscore/BSTScatterTable.h:213
namespace ns_BSTScatterTableKernel_HashToIndex_NiAVObject_BSTSetKeyValuePolicy {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_NiAVObject_BSTSetKeyValuePolicy(layout::BSTScatterTableKernel_NiAVObject_NiAVObject* ring, unsigned int auiHashValue)
{
    return (ring->uiSize - 1) & auiHashValue;
}
}   // namespace ns_BSTScatterTableKernel_HashToIndex_NiAVObject_BSTSetKeyValuePolicy

// @f4 0x1427b57d0  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_MultiCellVisibilityData {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_MultiCellVisibilityData[];
extern void* BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData;
void* BSPrecomputedVisibility_MultiCellVisibilityData_ctor(void*);

void BSTSingletonSDM_InitSDM_MultiCellVisibilityData()
{
    if (BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData == 0)
    {
        BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData = BSPrecomputedVisibility_MultiCellVisibilityData_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_MultiCellVisibilityData);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_MultiCellVisibilityData

// @f4 0x1427b5800  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_MultiCellVisibilityData {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_MultiCellVisibilityData[];
extern void* BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData;
void* BSPrecomputedVisibility_MultiCellVisibilityData_ctor(void*);

void BSTSingletonSDMBase_InitSDM_MultiCellVisibilityData()
{
    if (BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData == 0)
    {
        BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData = BSPrecomputedVisibility_MultiCellVisibilityData_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_MultiCellVisibilityData);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_MultiCellVisibilityData

// @f4 0x1427b5830  bscore/BSTArray.inl:1486
namespace ns_BSTArray_Umbra_Vector3_BSScrapArrayAllocator_InitialReserve {
// BSTArray_Umbra_Vector3_BSScrapArrayAllocator_InitialReserve: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 12-byte items, with a functor
// that lets it grow or free the array's BSScrapArrayAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array {
    void BSTArray_Umbra_Vector3_BSScrapArrayAllocator_InitialReserve(uint32_t a_count);

    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;  // 18
};

void Array::BSTArray_Umbra_Vector3_BSScrapArrayAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 12);
}
}   // namespace ns_BSTArray_Umbra_Vector3_BSScrapArrayAllocator_InitialReserve

// @f4 0x1427b5890  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_MultiCellVisibilityData {
extern void* BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData;
void BSPrecomputedVisibility_MultiCellVisibilityData_dtor(void*);

void BSTSingletonSDM_KillSDM_BSPrecomputedVisibility()
{
    if (BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData != 0)
    {
        BSPrecomputedVisibility_MultiCellVisibilityData_dtor(BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData);
        BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_MultiCellVisibilityData

// @f4 0x1427b58c0  bscore/bstsingleton.h:128
extern void* BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData;
void BSPrecomputedVisibility_MultiCellVisibilityData_dtor(void*);

void BSTSingletonSDMBase_KillSDM_BSPrecomputedVisibility()
{
    if (BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData != 0)
    {
        BSPrecomputedVisibility_MultiCellVisibilityData_dtor(BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData);
        BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData = 0;
    }
}

// @f4 0x1427b58f0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSPrecomputedVisibility {
struct BSPrecomputedVisibility_CellVisibilityDataRecord;  // BSPrecomputedVisibility::CellVisibilityDataRecord

// BSTArray<BSPrecomputedVisibility::CellVisibilityDataRecord, BSTArrayHeapAllocator>
struct BSPrecomputedVisibility_CellVisibilityDataRecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSPrecomputedVisibility_CellVisibilityDataRecordArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 16  /* sizeof(BSPrecomputedVisibility::CellVisibilityDataRecord) */);
}
}   // namespace ns_BSTArray_MoveItems_BSPrecomputedVisibility

// @f4 0x1427b5920  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_NiAVObject_BSTSetKeyValuePolicy {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_NiAVObject_BSTSetKeyValuePolicy()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_NiAVObject_BSTSetKeyValuePolicy

// @f4 0x1427b5930  bscore/BSTObjectArena.h:66
namespace ns_BSTObjectArena_PageEnd_BSPreCulledObjects {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_PageEnd_BSPreCulledObjects(Obj* apPage) { return (Obj*)(apPage + 0x2000); }
}   // namespace ns_BSTObjectArena_PageEnd_BSPreCulledObjects

// @f4 0x1427b5940  bsshader/visibility/BSPrecomputedVisibility.cpp:1052
namespace ns_BSPrecomputedVisibility_BackgroundQuery_PopulateObjects {
extern "C" int Umbra_IndexList_getSize(void* self);
extern "C" void Umbra_IndexList_setSize(void* self, int count);
extern "C" void* Umbra_IndexList_getPtr(void* self);

struct BackgroundQuery {
    uint8_t unk00[0x19200];
    uint32_t* pBitMask;
    uint8_t unk_19208[0x10];
    int ObjectCount;
};

extern "C" void BSPrecomputedVisibility_BackgroundQuery_PopulateObjects(BackgroundQuery* self, void* arObjects)
{
    uint32_t* bitVector = self->pBitMask;
    int objectIndex = 0;
    if (self->ObjectCount > 0) {
        do {
            int64_t word = (int64_t)objectIndex >> 5;
            uint32_t mask = 1U << (objectIndex & 0x1f);
            if (bitVector[word] & mask) {
                int n = Umbra_IndexList_getSize(arObjects);
                Umbra_IndexList_setSize(arObjects, n + 1);
                int m = Umbra_IndexList_getSize(arObjects);
                int64_t off = (int64_t)m * 4 - 4;
                uint8_t* arr = static_cast<uint8_t*>(Umbra_IndexList_getPtr(arObjects));
                *reinterpret_cast<int*>(arr + off) = objectIndex;
            }
            ++objectIndex;
        } while (objectIndex < self->ObjectCount);
    }
}
}   // namespace ns_BSPrecomputedVisibility_BackgroundQuery_PopulateObjects

// @f4 0x1427b5a90  bsshader/visibility/BSPrecomputedVisibility.cpp:1013
namespace ns_BSPrecomputedVisibility_BackgroundQuery_Query {
namespace Umbra { class GateStateVector; }
extern Umbra::GateStateVector* BSPrecomputedVisibility_DoorStateData_pDoors;
extern uint8_t BSPrecomputedVisibility_bUseCameraBufferZone;
extern uint8_t BSPrecomputedVisibility_bUseCameraZShift;
extern float BSPrecomputedVisibility_fUncertaintyDistance;
extern float BSPrecomputedVisibility_fPreVisCameraZShift_uValue_str;
extern float BSPrecomputedVisibility_fAccurateOcclusionThreshold;

void Umbra_Query_setGateStates(void* self, void* arg);
void Umbra_Visibility_ctor(void* state);
void Umbra_Visibility_setOutputBuffer(void* state, void* value);
void Umbra_Visibility_setOutputObjectMask(void* state, void* value);
int Umbra_Query_queryPortalVisibility(void* self, int mode, void* state, void* block, float a, float b, void* c, uint32_t d, int e, int f);

int BSPrecomputedVisibility_BackgroundQuery_Query(uint8_t* self)
{
    uint8_t visibility[0x80];
    if (BSPrecomputedVisibility_DoorStateData_pDoors) {
        Umbra_Query_setGateStates(self, BSPrecomputedVisibility_DoorStateData_pDoors);
    }
    Umbra_Visibility_ctor(visibility);
    Umbra_Visibility_setOutputBuffer(visibility, *(void**)(self + 0x19208));
    Umbra_Visibility_setOutputObjectMask(visibility, *(void**)(self + 0x19200));
    int mode = BSPrecomputedVisibility_bUseCameraBufferZone ? 2 : 0;
    float a = BSPrecomputedVisibility_bUseCameraZShift ? BSPrecomputedVisibility_fPreVisCameraZShift_uValue_str : BSPrecomputedVisibility_fUncertaintyDistance;
    int result = Umbra_Query_queryPortalVisibility(self, mode, visibility, self + 0x19000, a, BSPrecomputedVisibility_fAccurateOcclusionThreshold, 0, *(uint32_t*)(self + 0x19214), 4, 0);
    *(int*)(self + 0x19210) = result;
    return result;
}
}   // namespace ns_BSPrecomputedVisibility_BackgroundQuery_Query

// @f4 0x1427b5b60  bsshader/visibility/BSPrecomputedVisibility.cpp:950
namespace ns_BSPrecomputedVisibility_BackgroundShadowQuery_Query {
extern "C" void Umbra_QueryExt_queryStaticShadowCasters(void* self, void* a2, void* a3, uint32_t a4, uint32_t a5, uint32_t a6, uint64_t a7);

extern "C" void BSPrecomputedVisibility_BackgroundShadowQuery_Query(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    uint32_t v = *reinterpret_cast<uint32_t*>(p + 0x19034);
    void* q = *reinterpret_cast<void**>(p + 0x19000);
    Umbra_QueryExt_queryStaticShadowCasters(self, q, p + 0x19008, 0, v, 5, 0);
}
}   // namespace ns_BSPrecomputedVisibility_BackgroundShadowQuery_Query

// @f4 0x1427b5ba0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_NiAVObject_BSTSetKeyValuePolicy {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(unsigned int* hash, unsigned __int64 key, unsigned int seed);

struct BSTScatterTableEntry
{
    unsigned __int64 Item;
    BSTScatterTableEntry* pNext;
};

struct Table_BSTScatterTableBase_Rehash_NiAVObject_BSTSetKeyValuePolicy
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    BSTScatterTableEntry* entries;
};

void BSTScatterTableKernel_SetAt_NiAVObject_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(Table_BSTScatterTableBase_Rehash_NiAVObject_BSTSetKeyValuePolicy* table, BSTScatterTableEntry* entries, unsigned int hash, BSTScatterTableEntry* source);

void BSTScatterTableBase_Rehash_NiAVObject_BSTSetKeyValuePolicy(Table_BSTScatterTableBase_Rehash_NiAVObject_BSTSetKeyValuePolicy* table)
{
    unsigned int uioldsize = table->capacity;
    BSTScatterTableEntry* poldTable = table->entries;
    unsigned int uinewsize = uioldsize ? uioldsize * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    BSTScatterTableEntry* entries = (BSTScatterTableEntry*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)uinewsize * sizeof(BSTScatterTableEntry), 0, false);
    table->capacity = uinewsize;
    table->freeCount = uinewsize;
    table->entries = entries;
    table->freeIndex = uinewsize;

    if (entries)
    {
        for (unsigned int n = uinewsize; n; --n)
        {
            entries->pNext = 0;
            ++entries;
        }
    }

    if (poldTable)
    {
        BSTScatterTableEntry* pentry = poldTable;
        while (uioldsize)
        {
            --uioldsize;
            if (pentry->pNext)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_uint64(&hash, pentry->Item, 0);
                BSTScatterTableKernel_SetAt_NiAVObject_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(table, table->entries, hash, pentry);
            }
            ++pentry;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_NiAVObject_BSTSetKeyValuePolicy

// @f4 0x1427b5cb0  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_Release_TomeCollection {
class MemoryManager;

struct TomeCollection {
    volatile long uiRefCount;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void BSPrecomputedVisibility_TomeCollection_dtor(TomeCollection* resource);
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from destroying and freeing the resource after its last reference.
void ReleaseReferencedResourceStorage(TomeCollection* apPtr)
{
    if (apPtr && _InterlockedDecrement(&apPtr->uiRefCount) == 0) {
        BSPrecomputedVisibility_TomeCollection_dtor(apPtr);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apPtr, false);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_Release_TomeCollection

// @f4 0x1427b5d20  bscore/BSTArray.inl:1040
namespace ns_BSTArray_Remove_BSPrecomputedVisibility {
struct BSTArray_BSPrecomputedVisibility_CellVisibilityDataRecord {
    void* pBuffer;
    uint32_t iAllocSize;
    uint32_t pad;
    BSTArrayBase base;
};

void BSTArray_DestructItems_CellVisibilityDataRecord(BSTArray_BSPrecomputedVisibility_CellVisibilityDataRecord* array, uint32_t index, uint32_t count);

// Destroys and removes a range of 16-byte elements, shifting the tail down.
void BSTArray_Remove_BSPrecomputedVisibility(BSTArray_BSPrecomputedVisibility_CellVisibilityDataRecord* array, uint32_t aiIndex, uint32_t aiHowMany)
{
    if (aiHowMany == array->base.size) {
        if (array->pBuffer) {
            BSTArray_DestructItems_CellVisibilityDataRecord(array, 0, array->base.size);
            array->base.size = 0;
        }
    } else {
        BSTArray_DestructItems_CellVisibilityDataRecord(array, aiIndex, aiHowMany);
        array->base.MoveItems(array->pBuffer, aiIndex, aiIndex + aiHowMany, array->base.size - aiIndex - aiHowMany, 0x10);
        array->base.size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_Remove_BSPrecomputedVisibility

// @f4 0x1427b5db0  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_NiAVObject_BSTSetKeyValuePolicy {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_NiAVObject_BSTSetKeyValuePolicy(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_NiAVObject_BSTSetKeyValuePolicy(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_NiAVObject_BSTSetKeyValuePolicy(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_NiAVObject_BSTSetKeyValuePolicy

// @f4 0x1427b5dd0  bscore/bstset.h:84
namespace ns_BSTSetBase_RemoveElement_NiAVObject {
struct UnkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* pTable;
};

struct UnkOwner
{
    uint64_t unk00;
    UnkTable table;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_NiAVObject_BSTSetKeyValuePolicy(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTSetBase_RemoveElement_NiAVObject(UnkOwner* owner, uint64_t* arElem)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *arElem, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_NiAVObject_BSTSetKeyValuePolicy(table, table->pTable, hash, arElem, &result);
}
}   // namespace ns_BSTSetBase_RemoveElement_NiAVObject

// @f4 0x1427b5e20  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_NiAVObject_BSTSetKeyValuePolicy {
// The owning hash table; its entry block hangs off the object.  src: reasoned name
struct BSTScatterTableBase {
    uint8_t unknown00[0x20];
    void* pTable;   // 0x20
};

// The tag the removal helper takes but does not use.  src: reasoned name
struct RemoveTag {
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_NiAVObject_BSTSetKeyValuePolicy(BSTScatterTableBase* owner, void* entries, uint32_t hash, const uint64_t* key, const RemoveTag& tag);

// Hashes the key and erases its entry.  src: reasoned name
void eraseEntry(BSTScatterTableBase* owner, const uint64_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    RemoveTag tag;
    BSTScatterTableKernel_ConditionalRemoveAt_NiAVObject_BSTSetKeyValuePolicy(owner, owner->pTable, hash, aKey, tag);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_NiAVObject_BSTSetKeyValuePolicy

// @f4 0x1427b5e70  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_BSPreCulledObjects {
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void*, uint32_t sz);
struct BSTObjectArena_Page {
    char cBuffer[0x2000];
    BSTObjectArena_Page* pNext;
};
struct BSTObjectArena {
    uint64_t pScrapHeap;
    BSTObjectArena_Page* pHead;
    BSTObjectArena_Page** ppTail;
    BSTObjectArena_Page* pCurr;
    BSTObjectArena_Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    uint32_t Size;
};
void* BSTObjectArena_Reserve_BSPreCulledObjects(BSTObjectArena* q) {
    BSTObjectArena_Page* t = q->pCurr;
    if (!t || q->pCurrAddPos == (char*)t + 0x2000) {
        BSTObjectArena_Page* blk = q->pAvail;
        if (blk) {
            q->pAvail = blk->pNext;
        } else {
            blk = (BSTObjectArena_Page*)BSTObjectArenaScrapAlloc_Allocate(q, 0x2008);
        }
        if (blk) {
            blk->pNext = 0;
            *q->ppTail = blk;
            q->ppTail = &blk->pNext;
        }
        q->pCurr = blk;
        q->pCurrAddPos = (char*)blk;
        if (!q->pCurrHeadPos) {
            q->pCurrHeadPos = (char*)blk;
        }
    }
    void* presult = q->pCurrAddPos;
    q->Size++;
    q->pCurrAddPos += 0x10;
    return presult;
}
}   // namespace ns_BSTObjectArena_Reserve_BSPreCulledObjects

// @f4 0x1427b5f00  bscore/BSTArray.inl:451
namespace ns_BSTArray_SetAllocSize_BSPrecomputedVisibility {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_BSPrecomputedVisibility(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_BSPrecomputedVisibility(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 16);
}
}   // namespace ns_BSTArray_SetAllocSize_BSPrecomputedVisibility

// @f4 0x1427b5f40  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_NiAVObject_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator {
struct BSTScatterTableEntry
{
    uint64_t Item;
    BSTScatterTableEntry* pNext;
};

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry* pTerminator;
};

extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline BSTScatterTableEntry* GetFreeEntry(BSTScatterTableKernel* table, BSTScatterTableEntry* entries)
{
    BSTScatterTableEntry* result = 0;
    if (table->uiFree) {
        do {
            table->uiLastFree = (table->uiLastFree - 1) & (table->uiSize - 1);
            BSTScatterTableEntry* entry = &entries[table->uiLastFree];
            if (!entry->pNext) {
                result = entry;
            }
        } while (!result);
        --table->uiFree;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_NiAVObject_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(BSTScatterTableKernel* table, BSTScatterTableEntry* entries, uint32_t auiHashValue, const BSTScatterTableEntry* apEntry)
{
    if (entries) {
    BSTScatterTableEntry* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
    if (!phead->pNext) {
        memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
        phead->pNext = table->pTerminator;
        --table->uiFree;
        return true;
    }
    BSTScatterTableEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_uint64(&residentHash, phead->Item, 0);
    BSTScatterTableEntry* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
    if (phead == pcoll) {
        memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
        freeEntry->pNext = phead->pNext;
        phead->pNext = freeEntry;
    } else {
        while (pcoll->pNext != phead) {
            pcoll = pcoll->pNext;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), phead, sizeof(*phead));
        pcoll->pNext = freeEntry;
        memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
        phead->pNext = table->pTerminator;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_NiAVObject_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator

// @f4 0x1427b60e0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_NiAVObject_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_NiAVObject_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_NiAVObject_BSTSetKeyValuePolicy(HashMap* map);

void BSTScatterTableBase_SetAtImpl_NiAVObject_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_NiAVObject_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_NiAVObject_BSTSetKeyValuePolicy(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_NiAVObject_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator

// @f4 0x1427b61c0  bscore/BSTArray.inl:380
namespace ns_BSTArray_SetSize_BSPrecomputedVisibility {
namespace BSPrecomputedVisibility
{
    struct CellVisibilityDataRecord
    {
        CellVisibilityDataRecord() : first(0) {}

        uint64_t first;
        uint64_t second;
    };
}

bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* a, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* a, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetSize(uint32_t aiNewSize);
private:
    void ConstructDefaultItems(uint32_t index, uint32_t count)
    {
        T* p = (T*)data + index;
        if (count) {
            size_t i = count;
            do {
                new (p) T;
                ++p;
            } while (--i);
        }
    }
    void DestructItems(uint32_t index, uint32_t count);
};

// src: PC_PDB_2019 0x1427b61c0
template <>
bool BSTArray<BSPrecomputedVisibility::CellVisibilityDataRecord, BSTArrayHeapAllocator>::SetSize(uint32_t aiNewSize)
{
    bool bres = true;
    if (aiNewSize == 0) {
        if (data) {
            DestructItems(0, size);
            size = 0;
        }
    } else if (aiNewSize == size) {
        bres = true;
    } else {
        if (aiNewSize > capacity) {
            if (capacity == 0)
                bres = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(BSPrecomputedVisibility::CellVisibilityDataRecord));
            else
                bres = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(BSPrecomputedVisibility::CellVisibilityDataRecord));
            if (bres)
                ConstructDefaultItems(size, aiNewSize - size);
        } else if (aiNewSize < size) {
            DestructItems(aiNewSize, size - aiNewSize);
        } else {
            ConstructDefaultItems(size, aiNewSize - size);
        }
    }
    if (bres)
        size = aiNewSize;
    return bres;
}
}   // namespace ns_BSTArray_SetSize_BSPrecomputedVisibility

// @f4 0x1427b62c0  bsshader/visibility/BSPrecomputedVisibility.h:85
namespace ns_BitBuffer_SetSize {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

inline MemoryManager* GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return &MemoryManager_Instance_cbuffer;
}

struct BitBuffer
{
    void* pBuffer;
    int32_t CurrentBufferSize;

    void BitBuffer_SetSize(int32_t count);
};

void BitBuffer::BitBuffer_SetSize(int32_t aSize)
{
    int32_t bytes = static_cast<int32_t>((static_cast<uint64_t>(aSize) + 3) >> 2);
    if (bytes > CurrentBufferSize || !pBuffer)
    {
        if (pBuffer)
            MemoryManager_Deallocate(GetMemoryManager(), pBuffer, true);
        void* replacement = MemoryManager_Allocate(GetMemoryManager(), bytes, 16, true);
        CurrentBufferSize = bytes;
        pBuffer = replacement;
    }
    if (pBuffer)
        memset(pBuffer, 0, CurrentBufferSize);
}
}   // namespace ns_BitBuffer_SetSize

// @f4 0x1427b64d0  sdk/umbra/interface/runtime/umbraquery.hpp:576
namespace ns_Umbra_OcclusionBuffer_isAABBVisible {
int32_t Umbra_OcclusionBuffer_testAABBVisibility(void* a, void* b, void* c, void* d, void* e);

// True when Umbra_OcclusionBuffer_testAABBVisibility with two null trailing arguments returns non-zero.
bool Umbra_OcclusionBuffer_isAABBVisible(void* a, void* mn, void* mx)
{
    return Umbra_OcclusionBuffer_testAABBVisibility(a, mn, mx, 0, 0) != Umbra::OcclusionBuffer_VisibilityTestResult::OCCLUDED;
}
}   // namespace ns_Umbra_OcclusionBuffer_isAABBVisible

// @f4 0x142b49920  bsshader/visibility/BSPrecomputedVisibility.cpp:812
namespace ns_init_BSPrecomputedVisibility_DoorStateData_ClosedDoorSet {
void atexit_atonexit(void (*)());
void atexit_BSPrecomputedVisibility_DoorStateData_ClosedDoorSet();

void init_BSPrecomputedVisibility_DoorStateData_ClosedDoorSet()
{
    atexit_atonexit(atexit_BSPrecomputedVisibility_DoorStateData_ClosedDoorSet);
}
}   // namespace ns_init_BSPrecomputedVisibility_DoorStateData_ClosedDoorSet

// @f4 0x142b49930  bsshader/visibility/BSPrecomputedVisibility.cpp:268


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting BSPrecomputedVisibility_DoMultithreadedVisQuery;   // INISetting "bDoMultithreadedVisQuery:General"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_BSPrecomputedVisibility_DoMultithreadedVisQuery();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDoMultithreadedVisQuery:General": registers it with the INISettingCollection.
// src: STRING "bDoMultithreadedVisQuery:General" (the key of the setting at BSPrecomputedVisibility_DoMultithreadedVisQuery)
void InitINISetting_bDoMultithreadedVisQuery_General()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&BSPrecomputedVisibility_DoMultithreadedVisQuery);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_BSPrecomputedVisibility_DoMultithreadedVisQuery);
}

// @f4 0x142b49990  bsshader/visibility/BSPrecomputedVisibility.cpp:265
namespace ns_init_BSPrecomputedVisibility_bPreCulledObjectsEnabled {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting BSPrecomputedVisibility_bPreCulledObjectsEnabled;   // INISetting "bPreCulledObjectsEnabled:General"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_BSPrecomputedVisibility_bPreCulledObjectsEnabled();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bPreCulledObjectsEnabled:General": registers it with the INISettingCollection.
// src: STRING "bPreCulledObjectsEnabled:General" (the key of the setting at BSPrecomputedVisibility_bPreCulledObjectsEnabled)
void InitINISetting_bPreCulledObjectsEnabled_General()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&BSPrecomputedVisibility_bPreCulledObjectsEnabled);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_BSPrecomputedVisibility_bPreCulledObjectsEnabled);
}
}   // namespace ns_init_BSPrecomputedVisibility_bPreCulledObjectsEnabled

// @f4 0x142c07e50
namespace ns_atexit_BSPrecomputedVisibility_DoorStateData_ClosedDoorSet {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSPrecomputedVisibility_DoorStateData_ClosedDoorSet_at_8;
void BSTScatterTableBase_dtor_uint_BSTSetKeyValuePolicy(void *object);

void atexit_BSPrecomputedVisibility_DoorStateData_ClosedDoorSet() { BSTScatterTableBase_dtor_uint_BSTSetKeyValuePolicy(&BSPrecomputedVisibility_DoorStateData_ClosedDoorSet_at_8); }
}   // namespace ns_atexit_BSPrecomputedVisibility_DoorStateData_ClosedDoorSet

// @f4 0x142c07e60
namespace ns_atexit_BSPrecomputedVisibility_DoMultithreadedVisQuery {
struct Setting
{
    const void* const* vtable;
};

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void AddSetting(Setting* setting);
    virtual void Remove(Setting* setting);
};

extern const void* SettingT_INISettingCollection_vftable[];
extern Setting BSPrecomputedVisibility_DoMultithreadedVisQuery;
extern INISettingCollection* SettingT_INISettingCollection_pCollection;
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// Unregisters the static INI setting from the collection and destroys it.
void atexit_BSPrecomputedVisibility_DoMultithreadedVisQuery()
{
    BSPrecomputedVisibility_DoMultithreadedVisQuery.vtable = SettingT_INISettingCollection_vftable;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&BSPrecomputedVisibility_DoMultithreadedVisQuery);
    Setting_dtor(&BSPrecomputedVisibility_DoMultithreadedVisQuery);
}
}   // namespace ns_atexit_BSPrecomputedVisibility_DoMultithreadedVisQuery

// @f4 0x142c07ea0
namespace ns_atexit_BSPrecomputedVisibility_bPreCulledObjectsEnabled {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* BSPrecomputedVisibility_bPreCulledObjectsEnabled;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bPreCulledObjectsEnabled:General" (the key of the setting at BSPrecomputedVisibility_bPreCulledObjectsEnabled)
void DestroyINISetting_bPreCulledObjectsEnabled_General()
{
	BSPrecomputedVisibility_bPreCulledObjectsEnabled = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&BSPrecomputedVisibility_bPreCulledObjectsEnabled));
	Setting_dtor(&BSPrecomputedVisibility_bPreCulledObjectsEnabled);
}
}   // namespace ns_atexit_BSPrecomputedVisibility_bPreCulledObjectsEnabled

// @f4 0x142c07ee0
namespace ns_atexit_BSPrecomputedVisibility_fAccurateOcclusionThresholdDefault {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* BSPrecomputedVisibility_fAccurateOcclusionThresholdDefault;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fAccurateOcclusionThreshold:General" (the key of the setting at BSPrecomputedVisibility_fAccurateOcclusionThresholdDefault)
void DestroyINISetting_fAccurateOcclusionThreshold_General()
{
	BSPrecomputedVisibility_fAccurateOcclusionThresholdDefault = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&BSPrecomputedVisibility_fAccurateOcclusionThresholdDefault));
	Setting_dtor(&BSPrecomputedVisibility_fAccurateOcclusionThresholdDefault);
}
}   // namespace ns_atexit_BSPrecomputedVisibility_fAccurateOcclusionThresholdDefault

// @f4 0x142c07f20
namespace ns_atexit_BSPrecomputedVisibility_fPreVisCameraBufferNear {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* BSPrecomputedVisibility_fPreVisCameraBufferNear;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fPreVisCameraBufferNear:General" (the key of the setting at BSPrecomputedVisibility_fPreVisCameraBufferNear)
void DestroyINISetting_fPreVisCameraBufferNear_General()
{
	BSPrecomputedVisibility_fPreVisCameraBufferNear = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&BSPrecomputedVisibility_fPreVisCameraBufferNear));
	Setting_dtor(&BSPrecomputedVisibility_fPreVisCameraBufferNear);
}
}   // namespace ns_atexit_BSPrecomputedVisibility_fPreVisCameraBufferNear

// @f4 0x142c07f60
namespace ns_atexit_BSPrecomputedVisibility_fPreVisCameraZShift {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* BSPrecomputedVisibility_fPreVisCameraZShift;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fPreVisCameraZShift:General" (the key of the setting at BSPrecomputedVisibility_fPreVisCameraZShift)
void DestroyINISetting_fPreVisCameraZShift_General()
{
	BSPrecomputedVisibility_fPreVisCameraZShift = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&BSPrecomputedVisibility_fPreVisCameraZShift));
	Setting_dtor(&BSPrecomputedVisibility_fPreVisCameraZShift);
}
}   // namespace ns_atexit_BSPrecomputedVisibility_fPreVisCameraZShift
