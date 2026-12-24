// Functions of bsmain/BSCompoundFrustum in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <string.h>
#include "Setting.h"
#include <stdlib.h>

// @f4 0x141cf06f0
namespace ns_BSCompoundFrustum_ctor {
class NiPlane {
    float normal[3];
    float constant;
public:
    NiPlane();
};

class __declspec(align(16)) NiFrustumPlanes {
    NiPlane m_akCullingPlanes[6];
    unsigned m_uiActivePlanes;
    unsigned m_uiBaseActivePlanes;
public:
    NiFrustumPlanes() : m_uiActivePlanes(63), m_uiBaseActivePlanes(63) {}
};

struct NiPoint3 {
    float x, y, z;
    NiPoint3 &operator=(const NiPoint3 &p) {
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }
};
extern const NiPoint3 NiPoint3_ZERO_2;

namespace BSCoreUtils { struct BSCPUFeatures; }
extern const BSCoreUtils::BSCPUFeatures *BSGetCPUFeatures_void();
class NiCamera;

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *) throw();
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator *, unsigned, unsigned);
extern bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator *, unsigned, unsigned, unsigned, unsigned, unsigned);

struct HeapAllocator : BSTArrayHeapAllocator {
    HeapAllocator() { BSTArrayHeapAllocator_ctor(this); }
};
struct ArrayBase : BSTArrayBase {
    ArrayBase() { BSTArrayBase_ctor(this); }
};
template <class T, class Allocator>
class BSTArray : public Allocator, public ArrayBase {
    void ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount);
public:
    void SetSize(unsigned count) {
        if (count != size) {
            bool resized = true;
            if (count > capacity) {
                if (capacity == 0)
                    resized = BSTArrayHeapAllocator_Allocate(this, count, sizeof(T));
                else
                    resized = BSTArrayHeapAllocator_Reallocate(this, count, size, 0, 0, sizeof(T));
                if (!resized)
                    return;
                ConstructDefaultItems(size, count - size);
            } else if (count >= size) {
                ConstructDefaultItems(size, count - size);
            }
        }
        size = count;
    }
};

class BSCompoundFrustum {
public:
    struct FunctionOp {
        int eOp, iPass, iFail;
    };
    BSCompoundFrustum();

    BSTArray<NiFrustumPlanes, HeapAllocator> kPlanes;
    BSTArray<FunctionOp, HeapAllocator> kFunctionOperators;
    NiFrustumPlanes kViewFrustum;
    NiPoint3 kViewPosition;
    const NiCamera *pCamera;
    const BSCoreUtils::BSCPUFeatures *pCPUFeatures;
    int iFreePlane;
    int iFreeOp;
    int iFirstOp;
    bool bSkipViewFrustum;
    bool bPrethreaded;
};

extern void BSTArray_NiFrustumPlanes_BSTArrayHeapAllocator_ConstructDefaultItems(void *self, unsigned aiStartIndex, unsigned aiCount);
template <>
inline void BSTArray<NiFrustumPlanes, HeapAllocator>::ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount) {
    BSTArray_NiFrustumPlanes_BSTArrayHeapAllocator_ConstructDefaultItems(this, aiStartIndex, aiCount);
}
template <>
inline void BSTArray<BSCompoundFrustum::FunctionOp, HeapAllocator>::ConstructDefaultItems(unsigned, unsigned) {}

// src: PC_PDB_2019 0x141cf06f0
BSCompoundFrustum::BSCompoundFrustum() {
    pCPUFeatures = BSGetCPUFeatures_void();
    iFreePlane = 0;
    iFreeOp = 0;
    kViewPosition = NiPoint3_ZERO_2;
    kPlanes.SetSize(4);
    kFunctionOperators.SetSize(10);
    bSkipViewFrustum = false;
    bPrethreaded = false;
    iFirstOp = 0;
    pCamera = 0;
}
}   // namespace ns_BSCompoundFrustum_ctor

// @f4 0x141cf08a0
namespace ns_BSCompoundFrustum_dtor {
struct Array
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Pair
{
    Array first;
    Array second;
};

void BSTArrayBase_dtor(BSTArrayBase *base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator *allocator);

void BSCompoundFrustum_dtor(Pair *pair)
{
    if (pair->first.allocator.data) {
        pair->first.allocator.Deallocate();
        pair->first.base.size = 0;
    }
    if (pair->second.allocator.data) {
        pair->second.allocator.Deallocate();
        pair->second.base.size = 0;
    }
    if (pair->second.allocator.data) {
        pair->second.allocator.Deallocate();
        pair->second.base.size = 0;
    }
    BSTArrayBase_dtor(&pair->second.base);
    BSTArrayHeapAllocator_dtor(&pair->second.allocator);
    if (pair->first.allocator.data) {
        pair->first.allocator.Deallocate();
        pair->first.base.size = 0;
    }
    BSTArrayBase_dtor(&pair->first.base);
    BSTArrayHeapAllocator_dtor(&pair->first.allocator);
}
}   // namespace ns_BSCompoundFrustum_dtor

// @f4 0x141cf0930
namespace ns_BSCompoundFrustum_Allocate {
// src: PC_PDB_2019 0x141cf0930
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
extern "C" __declspec(thread) unsigned int etMemContextS_2;

struct ContextGuard {
    unsigned int uiPrevious;
    ContextGuard() throw() : uiPrevious(etMemContextS_2) { etMemContextS_2 = 0x18; }
    ~ContextGuard() throw() { etMemContextS_2 = uiPrevious; }
};
struct SpinCount { unsigned int ui; };

extern volatile long CacheLock_2;   // BSCompoundFrustum::CacheLock
extern bool BSCompoundFrustum_bAllocateFromCache;
extern unsigned int BSCompoundFrustum_uiCompoundFrustumCacheFreeFlags;

struct MemoryManager {
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);
protected:
    static void UpdateInitState(char* apManager, unsigned int* apState);
public:
    static MemoryManager& GetSingleton();
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

class BSCompoundFrustum;
extern BSCompoundFrustum BSCompoundFrustum_CompoundFrustumCache[];

class BSCompoundFrustum {
public:
    BSCompoundFrustum();
    static void* operator new(size_t uiSize) { return MemoryManager::GetSingleton().Allocate(uiSize, 0, false); }
    static BSCompoundFrustum* Allocate() throw();
    unsigned char data[0xd0];
};

BSCompoundFrustum* BSCompoundFrustum::Allocate() throw()
{
    ContextGuard guard;
    SpinCount kSpin = { 0 };
    while (_InterlockedCompareExchange(&CacheLock_2, 1, 0) != 0)
    {
        if (kSpin.ui < 10000)
        {
            ++kSpin.ui;
            Sleep(0);
        }
        else
            Sleep(1);
    }
    _mm_mfence();

    BSCompoundFrustum* pResult;
    if (BSCompoundFrustum_bAllocateFromCache && BSCompoundFrustum_uiCompoundFrustumCacheFreeFlags)
    {
        unsigned long uiindex = 0;
        _BitScanReverse(&uiindex, BSCompoundFrustum_uiCompoundFrustumCacheFreeFlags);
        BSCompoundFrustum_uiCompoundFrustumCacheFreeFlags &= ~(1u << uiindex);
        pResult = &BSCompoundFrustum_CompoundFrustumCache[uiindex];
    }
    else
        pResult = new BSCompoundFrustum;

    _mm_mfence();
    _InterlockedExchange(&CacheLock_2, 0);
    return pResult;
}
}   // namespace ns_BSCompoundFrustum_Allocate

// @f4 0x141cf0a50
namespace ns_BSCompoundFrustum_Free {
extern "C" volatile long CacheLock_2;
extern "C" unsigned char BSCompoundFrustum_CompoundFrustumCache[];
extern "C" uint32_t BSCompoundFrustum_uiCompoundFrustumCacheFreeFlags;
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" int32_t MemoryManager_Instance_uiinitFence;
extern "C" void BSCompoundFrustum_dtor(void* block);
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
extern "C" void (__stdcall* imp_Sleep)(uint32_t milliseconds);
struct PoolBlock { unsigned char bytes[0xd0]; };
extern "C" void BSCompoundFrustum_Free(PoolBlock* block)
{
    uint32_t spins = 0;
    while (_InterlockedCompareExchange(&CacheLock_2, 1, 0) != 0)
    {
        if (spins < 10000)
        {
            ++spins;
            imp_Sleep(0);
        }
        else
        {
            imp_Sleep(1);
        }
    }
    _mm_mfence();

    uintptr_t difference = (uintptr_t)block - (uintptr_t)BSCompoundFrustum_CompoundFrustumCache;
    uintptr_t index = difference / sizeof(PoolBlock);
    if (index < 0x20)
    {
        BSCompoundFrustum_uiCompoundFrustumCacheFreeFlags |= 1u << index;
    }
    else if (block != 0)
    {
        BSCompoundFrustum_dtor(block);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(block, false);
    }

    _mm_mfence();
    _InterlockedExchange(&CacheLock_2, 0);
}
}   // namespace ns_BSCompoundFrustum_Free

// @f4 0x141cf0b40
namespace ns_BSCompoundFrustum_CopyMembers {
struct FrustumPoint {
    float x, y, z;
    FrustumPoint& operator=(const FrustumPoint& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};
struct FrustumPlane {
    FrustumPoint normal;
    float constant;
};
struct FrustumPlaneSet {
    FrustumPlane planes[6];
    unsigned activePlanes, state[3];
    FrustumPlaneSet& operator=(const FrustumPlaneSet& other) {
        for (unsigned i = 0; i < 6; ++i) planes[i] = other.planes[i];
        activePlanes = other.activePlanes;
        for (unsigned i = 0; i < 3; ++i) state[i] = other.state[i];
        return *this;
    }
};
struct FrustumOp {
    int operation, onPass, onFail;
};
struct FrustumPlaneArray {
    FrustumPlaneSet* entries;
    unsigned capacity, growth, size;
};
struct FrustumOpArray {
    FrustumOp* entries;
    unsigned capacity, growth, size;
};
struct CompoundFrustum {
    FrustumPlaneArray planeSets;
    FrustumOpArray ops;
    FrustumPlaneSet viewPlanes;
    FrustumPoint viewPosition;
    float cache[5];
    unsigned freePlane, freeOp, initialOp;
    bool viewEnabled, prethreaded;
};
extern void BSTArray_BSCompoundFrustum_FunctionOp_BSTArrayHeapAllocator_SetSize(FrustumOpArray*, unsigned);
extern void BSTArray_NiFrustumPlanes_BSTArrayHeapAllocator_SetSize(FrustumPlaneArray*, unsigned);

void BSCompoundFrustum_CopyMembers(const CompoundFrustum* src, CompoundFrustum* dest) {
    dest->freeOp = src->freeOp;
    dest->freePlane = src->freePlane;
    dest->initialOp = src->initialOp;
    dest->viewPosition = src->viewPosition;
    dest->viewPlanes = src->viewPlanes;
    dest->prethreaded = src->prethreaded;
    BSTArray_BSCompoundFrustum_FunctionOp_BSTArrayHeapAllocator_SetSize(&dest->ops, src->ops.size);
    for (unsigned i = 0; i < src->ops.size; ++i) {
        dest->ops.entries[i].operation = src->ops.entries[i].operation;
        dest->ops.entries[i].onPass = src->ops.entries[i].onPass;
        dest->ops.entries[i].onFail = src->ops.entries[i].onFail;
    }
    BSTArray_NiFrustumPlanes_BSTArrayHeapAllocator_SetSize(&dest->planeSets, src->planeSets.size);
    for (unsigned i = 0; i < src->planeSets.size; ++i)
        dest->planeSets.entries[i] = src->planeSets.entries[i];
}
}   // namespace ns_BSCompoundFrustum_CopyMembers

// @f4 0x141cf0e40
namespace ns_BSCompoundFrustum_Reset {
extern float NiPoint3_ZERO_2;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

struct Object
{
    void* unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    void* unk18;
    uint64_t unk20;
    uint32_t unk28;
    uint32_t unk2c;
    uint8_t unk30[0x70];
    float unkA0;
    float unkA4;
    float unkA8;
    uint8_t unkAC[4];
    void* unkB0;
    uint8_t unkB8[8];
    void* unkC0;
    uint32_t unkC8;
    uint16_t unkCC;
};

void BSCompoundFrustum_Reset(Object* object)
{
    object->unkC0 = 0;
    object->unkA0 = NiPoint3_ZERO_2;
    object->unkA4 = NiPoint3_ZERO_y;
    object->unkA8 = NiPoint3_ZERO_z;
    if (object->unk00 != 0)
        object->unk10 = 0;
    if (object->unk18 != 0)
        object->unk28 = 0;
    object->unkCC = 0;
    object->unkC8 = 0;
    object->unkB0 = 0;
}
}   // namespace ns_BSCompoundFrustum_Reset

// @f4 0x141cf0eb0
namespace ns_BSCompoundFrustum_Process_NiAVObject {
bool BSCompoundFrustum_Process_NiBound(void* a, void* part);

struct Object {
    char unk00[0xb0];
    char part[0xc];   // b0
    int count;        // bc
};

// src: reasoned; BSCompoundFrustum_Process_NiBound on the +0xb0 part when the count is set, else false. Name unknown.
bool BSCompoundFrustum_Process_NiAVObject(void* a, Object* object)
{
    if (object->count) {
        return BSCompoundFrustum_Process_NiBound(a, object->part);
    }
    return false;
}
}   // namespace ns_BSCompoundFrustum_Process_NiAVObject

// @f4 0x141cf0ed0
namespace ns_BSCompoundFrustum_Process_NiBound {
// src: PC_PDB_2019
class NiBound
{
public:
    NiPoint3 m_kCenter;
    union
    {
        float m_fRadius;
        int m_iRadiusAsInt;
    };
};

// src: PC_PDB_2019
class NiPlane
{
public:
    NiPoint3 m_kNormal;
    float m_fConstant;
};

// src: PC_PDB_2019, with plane storage and active mask inferred from their use
class __declspec(align(16)) NiFrustumPlanes
{
public:
    NiPlane m_akPlanes[6];
    uint32_t m_uiActivePlanes;
};

// src: PC_PDB_2019 (array type and allocator)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* Items() { return static_cast<T*>(this->data); }
};

class NiCamera;
namespace BSCoreUtils
{
struct BSCPUFeatures;
}

// src: PC_PDB_2019
class BSCompoundFrustum
{
public:
    bool Process(const NiBound& aBound);

protected:
    // src: PC_PDB_2019 0x141cf34e0
    bool TestNotContained(const NiBound& aBound, NiFrustumPlanes& aPlanes);

    // src: PC_PDB_2019 (type), reasoned names for the opcode and branch destinations
    struct FunctionOp
    {
        int opcode;
        uint32_t onTrue;
        uint32_t onFalse;
    };

    // src: reasoned names for the terminal and plane-test operations
    enum
    {
        Accept = 2,
        Reject = 3,
        TestOverlap = 7,
        TestContainment = 8
    };

    BSTArray<NiFrustumPlanes, BSTArrayHeapAllocator> kPlanes;
    BSTArray<FunctionOp, BSTArrayHeapAllocator> kFunctionOperators;
    NiFrustumPlanes kViewFrustum;
    NiPoint3 kViewPosition;
    const NiCamera* pCamera;
    const BSCoreUtils::BSCPUFeatures* pCPUFeatures;
    int iFreePlane;
    int iFreeOp;
    int iFirstOp;
    bool bSkipViewFrustum;
    bool bPrethreaded;
};

// src: reasoned name for testing a bound against the frustum's active planes
static inline bool OverlapsActivePlanes(const NiBound& aBound, const NiFrustumPlanes& planes)
{
    bool passed = true;
    if (planes.m_uiActivePlanes)
    {
        const NiPlane* plane = planes.m_akPlanes;
        int planeIndex = 0;
        uint32_t planeBit = 1;
        do
        {
            if (planeBit & planes.m_uiActivePlanes)
            {
                const NiPoint3& center = aBound.m_kCenter;
                const NiPoint3& normal = plane->m_kNormal;
                const float distance = normal.x * center.x + normal.y * center.y +
                                       normal.z * center.z - plane->m_fConstant;
                if (!(distance > -aBound.m_fRadius))
                    break;
            }
            planeBit = _rotl(planeBit, 1);
            ++planeIndex;
            ++plane;
        } while (planeIndex < 6);
        passed = planeIndex == 6;
    }
    return passed;
}

// src: PC_PDB_2019 0x141cf0ed0
bool BSCompoundFrustum::Process(const NiBound& aBound)
{
    bool passed = true;
    if (iFreeOp > 0)
    {
        uint32_t opIndex = iFirstOp;
        const FunctionOp* ops = kFunctionOperators.Items();
        const FunctionOp* op = &ops[opIndex];
        int opcode = op->opcode;
        while (opcode != Accept)
        {
            if (opcode == Reject)
                break;

            switch (opcode)
            {
            case TestContainment:
                passed = TestNotContained(aBound, kPlanes.Items()[static_cast<uint32_t>(ops[opIndex + 1].opcode)]);
                break;
            case TestOverlap:
            {
                const NiFrustumPlanes& planes = kPlanes.Items()[static_cast<uint32_t>(ops[opIndex + 1].opcode)];
                passed = OverlapsActivePlanes(aBound, planes);
                break;
            }
            default:
                passed = false;
                break;
            }

            if (passed)
                opIndex = op->onTrue;
            else
                opIndex = op->onFalse;

            op = &ops[opIndex];
            opcode = op->opcode;
        }
        passed = ops[opIndex].opcode == Accept;
    }
    return passed;
}
}   // namespace ns_BSCompoundFrustum_Process_NiBound

// @f4 0x141cf3170
namespace ns_BSTArray_BSCompoundFrustum_FunctionOp_BSTArrayHeapAllocator_Clear {
struct BSCompoundFrustum_FunctionOp;  // BSCompoundFrustum::FunctionOp

// BSTArray<BSCompoundFrustum::FunctionOp, BSTArrayHeapAllocator>
struct BSCompoundFrustum_FunctionOpArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSCompoundFrustum_FunctionOpArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSCompoundFrustum_FunctionOp_BSTArrayHeapAllocator_Clear

// @f4 0x141cf31a0
namespace ns_BSTArray_NiFrustumPlanes_BSTArrayHeapAllocator_Clear {
struct NiFrustumPlanes;  // NiFrustumPlanes

// BSTArray<NiFrustumPlanes, BSTArrayHeapAllocator>
struct NiFrustumPlanesArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NiFrustumPlanesArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_NiFrustumPlanes_BSTArrayHeapAllocator_Clear

// @f4 0x141cf31e0
namespace ns_BSTArray_NiFrustumPlanes_BSTArrayHeapAllocator_ConstructDefaultItems {
class NiPlane;
extern NiPlane* NiPlane_ctor_void(NiPlane*) throw();

class NiPlane {
    float normal[3];
    float constant;
public:
    NiPlane() { NiPlane_ctor_void(this); }
};

class __declspec(align(16)) NiFrustumPlanes {
    NiPlane m_akCullingPlanes[6];
    unsigned m_uiActivePlanes;
    unsigned m_uiBaseActivePlanes;
public:
    NiFrustumPlanes() : m_uiActivePlanes(63), m_uiBaseActivePlanes(63) {}
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x141cf31e0
void BSTArray<NiFrustumPlanes, BSTArrayHeapAllocator>::ConstructDefaultItems(
    unsigned aiStartIndex, unsigned aiCount)
{
    NiFrustumPlanes* next = static_cast<NiFrustumPlanes*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) NiFrustumPlanes;
}
}   // namespace ns_BSTArray_NiFrustumPlanes_BSTArrayHeapAllocator_ConstructDefaultItems

// @f4 0x141cf3250
namespace ns_BSTArray_DestructItems_BSCompoundFrustum {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_BSCompoundFrustum()
{
}
}   // namespace ns_BSTArray_DestructItems_BSCompoundFrustum

// @f4 0x141cf3260
namespace ns_BSTArray_NiFrustumPlanes_BSTArrayHeapAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_NiFrustumPlanes_BSTArrayHeapAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_NiFrustumPlanes_BSTArrayHeapAllocator_DestructItems

// @f4 0x141cf3270
namespace ns_BSOcclusionPlane_GetChildSide {
struct BSOcclusionPlane_GetChildSide_Struct
{
    uint8_t unk00[0x118];
    uint64_t unk118;
};

extern "C" uint32_t BSOcclusionPlane_GetChildSide(BSOcclusionPlane_GetChildSide_Struct* self)
{
    uint32_t result = 3;
    if (self->unk118 != 0)
    {
        result = 1;
    }
    return result;
}
}   // namespace ns_BSOcclusionPlane_GetChildSide

// @f4 0x141cf3290
namespace ns_BSOcclusionPlane_GetLinkedPlane {
struct Object
{
    void* BSOcclusionPlane_GetLinkedPlane(int32_t index) const;

    uint8_t unk00[0x110];
    void* items[1]; // 0x110
};

// Returns the item at the index.
void* Object::BSOcclusionPlane_GetLinkedPlane(int32_t index) const
{
    return items[index];
}
}   // namespace ns_BSOcclusionPlane_GetLinkedPlane

// @f4 0x141cf32a0
namespace ns_BSOcclusionPlane_GetParentSide {
// Reasoned: 2 while the object at 0x110 is missing, else 0.
struct BSOcclusionPlane_GetParentSide_Object
{
    uint32_t BSOcclusionPlane_GetParentSide() const;

    uint8_t unk000[0x110];
    void*   object; // 0x110
};

uint32_t BSOcclusionPlane_GetParentSide_Object::BSOcclusionPlane_GetParentSide() const
{
    return object ? 0 : 2;
}
}   // namespace ns_BSOcclusionPlane_GetParentSide

// @f4 0x141cf32c0
namespace ns_BSOcclusionPlane_QEdgeVisibleState {
struct FlagsObject {
    uint64_t unk000; uint64_t unk008; uint64_t unk010; uint64_t unk018;
    uint64_t unk020; uint64_t unk028; uint64_t unk030; uint64_t unk038;
    uint64_t unk040; uint64_t unk048; uint64_t unk050; uint64_t unk058;
    uint64_t unk060; uint64_t unk068; uint64_t unk070; uint64_t unk078;
    uint64_t unk080; uint64_t unk088; uint64_t unk090; uint64_t unk098;
    uint64_t unk0A0; uint64_t unk0A8; uint64_t unk0B0; uint64_t unk0B8;
    uint64_t unk0C0; uint64_t unk0C8; uint64_t unk0D0; uint64_t unk0D8;
    uint64_t unk0E0; uint64_t unk0E8; uint64_t unk0F0; uint64_t unk0F8;
    uint64_t unk100;
    uint8_t f108;
    uint8_t f109;
    uint8_t f10a;
    uint8_t f10b;

    int GetMask() const;
};

// src: reasoned name - packs four zero-tests into a four-bit mask
int FlagsObject::GetMask() const {
    int mask = (f10b == 0);
    mask = (mask << 1) | (f10a == 0);
    mask = (mask << 1) | (f109 == 0);
    mask = (mask << 1) | (f108 == 0);
    return mask;
}
}   // namespace ns_BSOcclusionPlane_QEdgeVisibleState

// @f4 0x141cf3310
namespace ns_BSOcclusionBox_QMBShape {
struct Obj {
    char m_pad_0x0[0x1d0];
    void* m_value;
};

void* BSOcclusionBox_QMBShape(Obj* self) { return self->m_value; }
}   // namespace ns_BSOcclusionBox_QMBShape

// @f4 0x141cf3320
namespace ns_BSCompoundFrustum_QOpCount {
struct Obj {
    char m_pad[0xc4];
    int m_value;
};

int BSCompoundFrustum_QOpCount(Obj* self) { return self->m_value; }
}   // namespace ns_BSCompoundFrustum_QOpCount

// @f4 0x141cf3330
namespace ns_BSTArray_BSCompoundFrustum_FunctionOp_BSTArrayHeapAllocator_SetSize {
struct BSCompoundFrustum_FunctionOp;  // BSCompoundFrustum::FunctionOp
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSCompoundFrustum::FunctionOp, BSTArrayHeapAllocator>
struct BSCompoundFrustum_FunctionOpArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSCompoundFrustum_FunctionOpArray::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, newSize, 12  /* sizeof(BSCompoundFrustum::FunctionOp) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, 12  /* sizeof(BSCompoundFrustum::FunctionOp) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace ns_BSTArray_BSCompoundFrustum_FunctionOp_BSTArrayHeapAllocator_SetSize

// @f4 0x141cf33c0
namespace ns_BSTArray_NiFrustumPlanes_BSTArrayHeapAllocator_SetSize {
struct NiFrustumPlanes;  // NiFrustumPlanes
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<NiFrustumPlanes, BSTArrayHeapAllocator>
struct NiFrustumPlanesArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
    // BSTArray::ConstructItems  // src: modding community (Buffout 4 PDB)
    void BSTArray_NiFrustumPlanes_BSTArrayHeapAllocator_ConstructDefaultItems(uint32_t start, uint32_t count);
};

// Sets the item count, growing the block when needed and constructing the new items (the items need no
// destructor); false when the block could not grow.
bool NiFrustumPlanesArray::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, newSize, 112  /* sizeof(NiFrustumPlanes) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, 112  /* sizeof(NiFrustumPlanes) */);
        }
        if (result) {
            BSTArray_NiFrustumPlanes_BSTArrayHeapAllocator_ConstructDefaultItems(size, newSize - size);
        }
    } else if (newSize >= size) {
        BSTArray_NiFrustumPlanes_BSTArrayHeapAllocator_ConstructDefaultItems(size, newSize - size);
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace ns_BSTArray_NiFrustumPlanes_BSTArrayHeapAllocator_SetSize

// @f4 0x142af5480
namespace ns_init_BSCompoundFrustum_CompoundFrustumCache {
extern "C" void BSCompoundFrustum_ctor(void* self);
extern "C" void atexit_atonexit(void* fn);
extern "C" void atexit_BSCompoundFrustum_CompoundFrustumCache();
extern "C" uint8_t BSCompoundFrustum_CompoundFrustumCache;

extern "C" void init_BSCompoundFrustum_CompoundFrustumCache()
{
    uint8_t* p = &BSCompoundFrustum_CompoundFrustumCache;
    int32_t count = 0x1F;
    do {
        BSCompoundFrustum_ctor(p);
        p += 0xD0;
        --count;
    } while (count >= 0);
    atexit_atonexit(reinterpret_cast<void*>(&atexit_BSCompoundFrustum_CompoundFrustumCache));
}
}   // namespace ns_init_BSCompoundFrustum_CompoundFrustumCache

// @f4 0x142af54c0
namespace ns_init_CacheLock {
void atexit_CacheLock();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_CacheLock()
{
    atexit_atonexit(atexit_CacheLock);
}
}   // namespace ns_init_CacheLock

// @f4 0x142bfeac0
namespace ns_atexit_BSCompoundFrustum_CompoundFrustumCache {
// BSTArrayBase / BSTArrayHeapAllocator destructors (not declared in BSTArray.h yet).
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<T>::DestroyItems for the two element types (trivial element destructors).
void BSTArray_NiFrustumPlanes_BSTArrayHeapAllocator_DestructItems(void* array, uint32_t first, uint32_t count);
void BSTArray_DestructItems_BSCompoundFrustum(void* array, uint32_t first, uint32_t count);

struct FirstArray : BSTArrayHeapAllocator, BSTArrayBase
{
    ~FirstArray()
    {
        Clear();
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
    void Clear()
    {
        if (data)
        {
            BSTArray_NiFrustumPlanes_BSTArrayHeapAllocator_DestructItems(this, 0, size);
            Deallocate();
            size = 0;
        }
    }
};

struct SecondArray : BSTArrayHeapAllocator, BSTArrayBase
{
    ~SecondArray()
    {
        Clear();
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
    void Clear()
    {
        if (data)
        {
            BSTArray_DestructItems_BSCompoundFrustum(this, 0, size);
            Deallocate();
            size = 0;
        }
    }
};

// One 0xD0-byte entry of the table; only the two arrays need cleanup.
struct TableEntry
{
    FirstArray first;    // 00
    SecondArray second;  // 18
    float values[40];    // 30
};

extern TableEntry BSCompoundFrustum_CompoundFrustumCache[32];

// Destroys the 32-entry table at exit.
void atexit_BSCompoundFrustum_CompoundFrustumCache()
{
    TableEntry* entry = BSCompoundFrustum_CompoundFrustumCache + 32;
    int count = 32;
    while (--count >= 0)
    {
        --entry;
        entry->first.Clear();
        entry->second.Clear();
        entry->second.~SecondArray();
        entry->first.~FirstArray();
    }
}
}   // namespace ns_atexit_BSCompoundFrustum_CompoundFrustumCache

// @f4 0x142bfebb0
namespace ns_atexit_CacheLock {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_CacheLock()
{
}
}   // namespace ns_atexit_CacheLock
