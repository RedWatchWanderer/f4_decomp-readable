// Functions of shared/extradata/ExtraDataList in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <new>
#include "NiPoint3.h"
#include <cstdint>
#include "BSSimpleList.h"
#include <stdint.h>
#include "BSExtraData.h"
#include "TESForm.h"
#include <atomic>
#include "BSTArray.h"
#include "BSTSmallArrayHeapAllocator_16.h"
#include "BSTSmallArrayHeapAllocator_8.h"
#include "TESObjectREFR.h"
#include <string.h>
#include "BSFixedString.h"

// @f4 0x140099e90
namespace ns_ExtraDataList_GetWater {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t tag);
void* ExtraDataList_GetWater(void* a)
{
    void* r = ExtraDataList_GetExtraData(a, 0xaa);
    if (r) return *(void**)((char*)r + 0x18);
    return nullptr;
}
}   // namespace ns_ExtraDataList_GetWater

// @f4 0x14009a080
namespace ns_ExtraDataList_GetWaterCurrentLinearVelocity {
extern "C" void* ExtraDataList_GetExtraData(void*, uint8_t);
extern "C" void* BSCurrent_ActionArray_GetFirstActionOfType(void*, uint32_t, uint32_t);
extern "C" float NiPoint3_ZERO, NiPoint3_ZERO_y, NiPoint3_ZERO_z;
void ExtraDataList_GetWaterCurrentLinearVelocity(void* a1, float* out)
{
    void* p = ExtraDataList_GetExtraData(a1, 0xaa);
    if (p) {
        void* q = *(void**)((char*)p + 0x20);
        if (q) {
            void* r = BSCurrent_ActionArray_GetFirstActionOfType(q, 0, 0);
            if (r) {
                __m128 v = *(__m128*)r;
                _mm_store_ss(&out[0], v);
                _mm_store_ss(&out[1], _mm_shuffle_ps(v, v, 0x55));
                _mm_store_ss(&out[2], _mm_shuffle_ps(v, v, 0xaa));
                return;
            }
        }
    }
    out[0] = NiPoint3_ZERO;
    out[1] = NiPoint3_ZERO_y;
    out[2] = NiPoint3_ZERO_z;
}
}   // namespace ns_ExtraDataList_GetWaterCurrentLinearVelocity

// @f4 0x14009a110
namespace ns_ExtraDataList_GetWaterCurrentAngularVelocity {
extern "C" void* ExtraDataList_GetExtraData(void*, uint8_t);
extern "C" void* BSCurrent_ActionArray_GetFirstActionOfType(void*, uint32_t, uint32_t);
extern "C" float NiPoint3_ZERO, NiPoint3_ZERO_y, NiPoint3_ZERO_z;
void ExtraDataList_GetWaterCurrentAngularVelocity(void* a1, float* out)
{
    void* p = ExtraDataList_GetExtraData(a1, 0xaa);
    if (p) {
        void* q = *(void**)((char*)p + 0x20);
        if (q) {
            void* r = BSCurrent_ActionArray_GetFirstActionOfType(q, 0, 0);
            if (r) {
                __m128 v = *(__m128*)((char*)r + 0x10);
                _mm_store_ss(&out[0], v);
                _mm_store_ss(&out[1], _mm_shuffle_ps(v, v, 0x55));
                _mm_store_ss(&out[2], _mm_shuffle_ps(v, v, 0xaa));
                return;
            }
        }
    }
    out[0] = NiPoint3_ZERO;
    out[1] = NiPoint3_ZERO_y;
    out[2] = NiPoint3_ZERO_z;
}
}   // namespace ns_ExtraDataList_GetWaterCurrentAngularVelocity

// @f4 0x14009a1a0
#pragma push_macro("F4_UPDATE_INIT")
namespace ns_ExtraDataList_GetWaterCurrentActionArray {
// src: PC_PDB_2019 0x14009a1a0
// ExtraDataList::GetWaterCurrentActionArray

struct BSExtraData;
struct ExtraWaterData;
struct MemoryManager;

namespace BSCurrent {
class ActionArray {
public:
    ActionArray(unsigned int auiCreateSize);
    void* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiEffectiveSize;
    unsigned int uiCount;
};
}

struct ExtraDataList {
    BSCurrent::ActionArray* GetWaterCurrentActionArray(bool abCreate, unsigned int auiCreateSize);
};

struct ExtraWaterData {
    char pad[0x20];
    BSCurrent::ActionArray* pActionArray;
};

// Callees, by placeholder address (their real names are bound in the shared map).
BSExtraData* ExtraDataList_GetExtraData(ExtraDataList* self, unsigned char type);
BSExtraData* ExtraDataList_AddExtra(ExtraDataList* self, BSExtraData* extra);
ExtraWaterData* ExtraWaterData_ctor(void* memory, void* arg);
void MemoryManager_UpdateInitState(char* initState, int* fence);
void* MemoryManager_Allocate(MemoryManager* self, unsigned __int64 size, unsigned int tag, bool clear);
BSCurrent::ActionArray* BSCurrent_ActionArray_ctor(void* memory, unsigned int size);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

#define F4_UPDATE_INIT() do { if (MemoryManager_Instance_uiinitFence != 2u) MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), reinterpret_cast<int*>(&MemoryManager_Instance_uiinitFence)); } while (0)

BSCurrent::ActionArray* ExtraDataList::GetWaterCurrentActionArray(bool abCreate, unsigned int auiCreateSize)
{
    ExtraWaterData* water = reinterpret_cast<ExtraWaterData*>(ExtraDataList_GetExtraData(this, 0xaau));

    if (abCreate && !water)
    {
        F4_UPDATE_INIT();
        void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(ExtraWaterData), 0u, false);
        water = mem ? ExtraWaterData_ctor(mem, 0) : 0;
        ExtraDataList_AddExtra(this, reinterpret_cast<BSExtraData*>(water));
    }

    if (water)
    {
        if (!water->pActionArray && abCreate)
        {
            F4_UPDATE_INIT();
            void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(BSCurrent::ActionArray), 0u, false);
            water->pActionArray = mem ? BSCurrent_ActionArray_ctor(mem, auiCreateSize) : 0;
        }
    }
    return water ? water->pActionArray : 0;
}
}   // namespace ns_ExtraDataList_GetWaterCurrentActionArray
#pragma pop_macro("F4_UPDATE_INIT")

// @f4 0x14009a2b0
namespace ns_ExtraDataList_ClearWaterCurrentActionArray {
extern "C" void* ExtraDataList_GetExtraData(void*, uint8_t);
extern "C" void BSCurrent_ActionArray_dtor(void*);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;
extern "C" void MemoryManager_UpdateInitState(void*, void*);
extern "C" void MemoryManager_Deallocate(void*, void*, int);

void ExtraDataList_ClearWaterCurrentActionArray(void* a1)
{
    void* p = ExtraDataList_GetExtraData(a1, 0xaa);
    if (!p) return;
    void* q = *(void**)((char*)p + 0x20);
    if (q) {
        BSCurrent_ActionArray_dtor(q);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, q, 0);
    }
    *(void**)((char*)p + 0x20) = nullptr;
}
}   // namespace ns_ExtraDataList_ClearWaterCurrentActionArray

// @f4 0x14009a4d0
namespace ns_ExtraDataList_GetWaterCurrentZoneLinearVelocity {
extern "C" void* ExtraDataList_GetExtraData(void*, uint8_t);
extern "C" float NiPoint3_ZERO, NiPoint3_ZERO_y, NiPoint3_ZERO_z;
void ExtraDataList_GetWaterCurrentZoneLinearVelocity(void* a1, float* out)
{
    void* p = ExtraDataList_GetExtraData(a1, 0xab);
    if (p) {
        out[0] = *(float*)((char*)p + 0x64);
        out[1] = *(float*)((char*)p + 0x68);
        out[2] = *(float*)((char*)p + 0x6c);
    } else {
        out[0] = NiPoint3_ZERO;
        out[1] = NiPoint3_ZERO_y;
        out[2] = NiPoint3_ZERO_z;
    }
}
}   // namespace ns_ExtraDataList_GetWaterCurrentZoneLinearVelocity

// @f4 0x14009a530
namespace ns_ExtraDataList_GetWaterCurrentZoneAngularVelocity {
struct Point
{
    float x;
    float y;
    float z;
};

struct ExtraDataList;
struct ExtraPosition
{
    uint8_t recordData[0x58];
    Point position;
};

ExtraPosition* ExtraDataList_GetExtraData(ExtraDataList* list, uint8_t type);
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

void ExtraDataList_GetWaterCurrentZoneAngularVelocity(ExtraDataList* list, Point& position)
{
    ExtraPosition* extra = ExtraDataList_GetExtraData(list, 0xab);
    if (extra)
    {
        position = extra->position;
    }
    else
    {
        position.x = NiPoint3_ZERO;
        position.y = NiPoint3_ZERO_y;
        position.z = NiPoint3_ZERO_z;
    }
}
}   // namespace ns_ExtraDataList_GetWaterCurrentZoneAngularVelocity

// @f4 0x14009a590
namespace ns_ExtraDataList_AddGroupConstraint {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

static __forceinline void* MemoryManagerAllocate(size_t size) throw()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(size, 0, false);
}

template <int A, int B> class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;
};

template <class T, class H> class BSPointerHandle : public H
{
public:
    BSPointerHandle() throw() { this->uiHandle = 0; }
    BSPointerHandle(const BSPointerHandle& o) throw() { this->uiHandle = o.uiHandle; }
    BSPointerHandle& operator=(const BSPointerHandle& o) throw() { this->uiHandle = o.uiHandle; return *this; }
};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

class BSFixedString
{
public:
    BSFixedString& operator=(const BSFixedString& aRhs) throw();

    const char* data;
};

class NiPoint3
{
public:
    float x, y, z;
    NiPoint3& operator=(const NiPoint3& a) { x = a.x; y = a.y; z = a.z; return *this; }
};

class BSExtraData
{
public:
    void* vfptr;
    BSExtraData* next;
    uint32_t pad10;
    uint32_t pad14;
};

class ExtraGroupConstraint : public BSExtraData
{
public:
    ExtraGroupConstraint(int aiConstraintType, ObjectRefHandle ahEntityB, const BSFixedString& arAttachNodeNameA,
                         const BSFixedString& arAttachNodeNameB, const NiPoint3& arConstraintOffsetA,
                         const NiPoint3& arConstraintOffsetB, unsigned int auiOriginalCollisionGroupB,
                         float afDynamicMassScaleB) throw();
    static void* operator new(size_t size) throw() { return MemoryManagerAllocate(size); }

    int iConstraintType;
    ObjectRefHandle hEntityB;
    BSFixedString AttachNodeNameA;
    BSFixedString AttachNodeNameB;
    NiPoint3 ConstraintOffsetA;
    NiPoint3 ConstraintOffsetB;
    unsigned int uiOriginalCollisionGroupB;
    float fDynamicMassScaleB;
};

class ExtraDataList;
extern BSExtraData* ExtraDataList_GetExtraData(ExtraDataList const* self, unsigned char acType) throw();  // ExtraDataList::GetExtraData

class ExtraDataList
{
public:
    BSExtraData* AddExtra(BSExtraData* apExtra) throw();
    void AddGroupConstraint(int aiConstraintType, ObjectRefHandle ahEntityB, const BSFixedString& arAttachNodeNameA,
                            const BSFixedString& arAttachNodeNameB, const NiPoint3& arConstraintOffsetA,
                            const NiPoint3& arConstraintOffsetB, unsigned int auiOriginalCollisionGroupB,
                            float afDynamicMassScaleB);
};

// src: PC_PDB_2019 0x14009a590
void ExtraDataList::AddGroupConstraint(int aiConstraintType, ObjectRefHandle ahEntityB,
                                       const BSFixedString& arAttachNodeNameA, const BSFixedString& arAttachNodeNameB,
                                       const NiPoint3& arConstraintOffsetA, const NiPoint3& arConstraintOffsetB,
                                       unsigned int auiOriginalCollisionGroupB, float afDynamicMassScaleB)
{
    ScopedMemoryContext scope(0x5e);
    ExtraGroupConstraint* pextra = static_cast<ExtraGroupConstraint*>(ExtraDataList_GetExtraData(this, 0xae));
    if (!pextra) {
        AddExtra(new ExtraGroupConstraint(aiConstraintType, ahEntityB, arAttachNodeNameA, arAttachNodeNameB,
                                          arConstraintOffsetA, arConstraintOffsetB, auiOriginalCollisionGroupB,
                                          afDynamicMassScaleB));
    } else {
        pextra->iConstraintType = aiConstraintType;
        pextra->hEntityB = ahEntityB;
        pextra->AttachNodeNameA = arAttachNodeNameA;
        pextra->AttachNodeNameB = arAttachNodeNameB;
        pextra->ConstraintOffsetA = arConstraintOffsetA;
        pextra->ConstraintOffsetB = arConstraintOffsetB;
        pextra->uiOriginalCollisionGroupB = auiOriginalCollisionGroupB;
        pextra->fDynamicMassScaleB = afDynamicMassScaleB;
    }
}
}   // namespace ns_ExtraDataList_AddGroupConstraint

// @f4 0x14009a740
namespace ns_ExtraDataList_GetBendableSplineInfo {
// src: PC_PDB_2019 0x14009a740

struct BSExtraData {
    char          pad0[0x18];
    float         slack;          // +0x18
    float         thickness;      // +0x1c
    unsigned int  halfX;          // +0x20
    unsigned int  halfY;          // +0x24
    unsigned int  halfZ;          // +0x28
    bool          detached;       // +0x2c
};

struct ExtraDataList {
    char          pad0[8];
    void*         BaseExtraList;
    char          pad1[0x18];
    BSExtraData*  GetByType(unsigned char type);

    bool GetBendableSplineInfo(float* apfThickness, float* apfSlack, NiPoint3* apHalfExtents, bool* apDetachedEnd) const;
};

extern "C" {
    extern const float real_41200000;
    extern const unsigned int NiPoint3_ZERO;
}

bool ExtraDataList::GetBendableSplineInfo(float* apfThickness, float* apfSlack, NiPoint3* apHalfExtents, bool* apDetachedEnd) const
{
    BSExtraData* extra = const_cast<ExtraDataList*>(this)->GetByType(0xb4);

    if (apfThickness) {
        float t;
        if (extra)
            t = extra->thickness;
        else
            t = real_41200000;
        *apfThickness = t;
    }

    if (apfSlack) {
        float s;
        if (extra)
            s = extra->slack;
        else
            s = 0.0f;
        *apfSlack = s;
    }

    if (apHalfExtents) {
        const unsigned int* src;
        if (extra)
            src = &extra->halfX;
        else
            src = &NiPoint3_ZERO;
        memcpy(apHalfExtents, src, 12);
    }

    if (apDetachedEnd)
        *apDetachedEnd = extra ? extra->detached : false;

    return extra != 0;
}
}   // namespace ns_ExtraDataList_GetBendableSplineInfo

// @f4 0x14009a9c0
namespace ns_ExtraDataList_CopyBendableSplineInfo {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x100];
    void* m100; // +0x100
};

struct Object2
{
    uint8_t pad0[0x18];
    int m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
    int m24; // +0x24
    int m28; // +0x28
    unsigned char m2c; // +0x2c
};

struct Object3
{
    uint8_t pad0[0x18];
    int m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
    int m24; // +0x24
    int m28; // +0x28
    unsigned char m2c; // +0x2c
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* ExtraDataList_AddExtra(void*, Object3*);
Object2* ExtraDataList_GetExtraData(void*, unsigned char);
int ExtraDataList_RemoveExtra_uchar(void*, unsigned char);
Object3* ExtraBendableSplineParams_ctor(void*);
unsigned char ExtraBendableSplineParams_IsDefault(Object2*);
void* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*);

void ExtraDataList_CopyBendableSplineInfo(void* apThis, Object* arSource)
{
    Object2* result = (Object2*)(ExtraDataList_GetExtraData(arSource->m100, 0xb4));
    if (result != 0)
    {
        unsigned char result2 = ExtraBendableSplineParams_IsDefault(result);
        if (result2 == 0)
        {
            Object2* result3 = (Object2*)(ExtraDataList_GetExtraData(apThis, 0xb4));
            Object3* value10 = (Object3*)result3;
            if (result3 == 0)
            {
                if (MemoryManager_Instance_uiinitFence != 2)
                {
                    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                void* result5 = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0 + 0x30, 0, 0);
                Object3* value8;
                if (result5 != 0)
                {
                    Object3* result6 = (Object3*)ExtraBendableSplineParams_ctor(result5);
                    value8 = result6;
                }
                else
                {
                    value8 = 0;
                }
                ExtraDataList_AddExtra(apThis, value8);
                value10 = value8;
            }
            value10->m18 = result->m18;
            value10->m1c = result->m1c;
            value10->m20 = result->m20;
            value10->m24 = result->m24;
            value10->m28 = result->m28;
            value10->m2c = result->m2c;
            return;
        }
    }
    ExtraDataList_RemoveExtra_uchar(apThis, 0xb4);
}
}   // namespace ns_ExtraDataList_CopyBendableSplineInfo

// @f4 0x14009ab80
namespace ns_ExtraDataList_GetMaterialSwap {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t tag);
void* ExtraDataList_GetMaterialSwap(void* a)
{
    void* r = ExtraDataList_GetExtraData(a, 0xb9);
    if (r) return *(void**)((char*)r + 0x18);
    return nullptr;
}
}   // namespace ns_ExtraDataList_GetMaterialSwap

// @f4 0x14009abb0
namespace ns_ExtraDataList_SetInputEnableLayer {
struct MemoryManager;
struct BSExtraData;
struct BSInputEnableLayer;
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount>
struct BSTSmartPointer
{
    T* pObject;


};

typedef BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount> InputEnableLayerPtr;

// Extra-data record of type 0xBD holding the input enable layer.
struct ExtraInputEnableLayer
{
    void* vtable;
    BSExtraData* pNext;
    uint8_t ucType;
    InputEnableLayerPtr spLayer;
};

extern __declspec(thread) int32_t etMemContextS; // current allocation context of this thread
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
ExtraInputEnableLayer* ExtraInputEnableLayer_ctor(void* memory);
InputEnableLayerPtr& BSTSmartPointer_operator_assign_BSInputEnableLayer(InputEnableLayerPtr* self, const InputEnableLayerPtr& other);

inline void* AllocateExtra(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

// Remembers the thread's allocation context while another one is active.
struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

struct ExtraDataList
{
    void SetInputEnableLayer(const InputEnableLayerPtr& apLayer);
};

ExtraInputEnableLayer* ExtraDataList_GetExtraData(ExtraDataList* list, uint8_t type);
void ExtraDataList_RemoveExtra_uchar(ExtraDataList* list, uint8_t type);
void ExtraDataList_AddExtra(ExtraDataList* list, ExtraInputEnableLayer* extra);

// src: PC_PDB_2019 0x14009abb0
void ExtraDataList::SetInputEnableLayer(const InputEnableLayerPtr& apLayer)
{
    AllocationContextScope context;
    context.Enter(0x5e);
    if (apLayer.pObject)
    {
        ExtraInputEnableLayer* extra = ExtraDataList_GetExtraData(this, 0xbd);
        if (!extra)
        {
            void* memory = AllocateExtra(0x20);
            extra = memory ? ExtraInputEnableLayer_ctor(memory) : 0;
            ExtraDataList_AddExtra(this, extra);
        }
        BSTSmartPointer_operator_assign_BSInputEnableLayer(&extra->spLayer, apLayer);
    }
    else
    {
        ExtraDataList_RemoveExtra_uchar(this, 0xbd);
    }
    context.Leave();
}
}   // namespace ns_ExtraDataList_SetInputEnableLayer

// @f4 0x14009add0
namespace ns_ExtraDataList_SetDirectAtTarget {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

struct ScopedMemoryContext_14009add0
{
    explicit ScopedMemoryContext_14009add0(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_14009add0() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

struct BSExtraData
{
    char pad00[0x18];
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type) throw();
};

class ExtraDirectAtTarget : public BSExtraData
{
public:
    ExtraDirectAtTarget() throw();
    char pad18[8];
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;

void ExtraDataList_AddExtra(ExtraDataList* list, BSExtraData* extra) throw();
void ExtraDataList_RemoveExtra_uchar(ExtraDataList* list, uint8_t type) throw();

struct ExtraTarget_14009add0 : public BSExtraData
{
    uint32_t value;                   // 0x18
};

void ExtraDataList_SetDirectAtTarget(ExtraDataList* list, uint32_t* id)
{
    ScopedMemoryContext_14009add0 scope(0x5e);
    if (*id != BSUntypedPointerHandle_21_5_hNull)
    {
        BSExtraData* extra = list->GetByType(0xc3);
        if (!extra)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* memory = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0x20, 0, false);
            extra = memory ? new (memory) ExtraDirectAtTarget() : 0;
            ExtraDataList_AddExtra(list, extra);
        }
        ((ExtraTarget_14009add0*)extra)->value = *id;
    }
    else
    {
        ExtraDataList_RemoveExtra_uchar(list, 0xc3);
    }
}
}   // namespace ns_ExtraDataList_SetDirectAtTarget

// @f4 0x14009aec0
namespace ns_ExtraDataList_GetDirectAtTarget {
extern "C" { void* ExtraDataList_GetExtraData(void* a, uint8_t id); extern int32_t BSUntypedPointerHandle_21_5_hNull; }
void ExtraDataList_GetDirectAtTarget(void* unused, int32_t* out)
{
    void* p = ExtraDataList_GetExtraData(unused, 0xc3);
    *out = p ? *(int32_t*)((char*)p + 0x18) : BSUntypedPointerHandle_21_5_hNull;
}
}   // namespace ns_ExtraDataList_GetDirectAtTarget

// @f4 0x14009af00
namespace ns_ExtraDataList_GetProjectedDecalWidthScale {
extern "C" { void* ExtraDataList_GetExtraData(void* a, uint8_t id); extern float real_3f800000; }
float ExtraDataList_GetProjectedDecalWidthScale(void* unused)
{
    void* p = ExtraDataList_GetExtraData(unused, 0xbe);
    return p ? *(float*)((char*)p + 0x18) : real_3f800000;
}
}   // namespace ns_ExtraDataList_GetProjectedDecalWidthScale

// @f4 0x14009af30
namespace ns_ExtraDataList_GetProjectedDecalHeightScale {
extern "C" { void* ExtraDataList_GetExtraData(void* a, uint8_t id); extern float real_3f800000; }
float ExtraDataList_GetProjectedDecalHeightScale(void* unused)
{
    void* p = ExtraDataList_GetExtraData(unused, 0xbe);
    return p ? *(float*)((char*)p + 0x1c) : real_3f800000;
}
}   // namespace ns_ExtraDataList_GetProjectedDecalHeightScale

// @f4 0x14009b1a0
namespace ns_ExtraDataList_SetSavedDynamicIdles {
struct Arg2;

struct Arg2
{
	char pad00[0x38];
	unsigned int u38;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
unsigned __int64 ExtraDataList_GetExtraData(unsigned __int64, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
unsigned __int64 ExtraObjectSavedDynamicIdles_ctor(unsigned __int64);
void ExtraDataList_AddExtra(unsigned __int64, unsigned __int64);
void ExtraObjectSavedDynamicIdles_StoreSavedIdles(unsigned __int64, unsigned __int64, Arg2*);
void ExtraDataList_RemoveExtra_uchar(unsigned __int64, unsigned char);

void ExtraDataList_SetSavedDynamicIdles(unsigned __int64 auiArg0, unsigned __int64 auiArg1, Arg2* apArg2)
{
	if (apArg2->u38)
	{
	unsigned __int64 r0 = ExtraDataList_GetExtraData(auiArg0, 0xc7);
	unsigned __int64 v1;
	v1 = r0;
	if (!r0)
	{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	unsigned __int64 r2 = (unsigned __int64)MemoryManager_Instance_cbuffer.Allocate(0x38, 0, false);
	unsigned __int64 v0;
	if (r2)
	{
	unsigned __int64 r3 = ExtraObjectSavedDynamicIdles_ctor(r2);
	v0 = r3;
	}
	else
	{
	v0 = 0;
	}
	ExtraDataList_AddExtra(auiArg0, v0);
	v1 = v0;
	}
	ExtraObjectSavedDynamicIdles_StoreSavedIdles(v1, auiArg1, apArg2);
	return;
	}
	ExtraDataList_RemoveExtra_uchar(auiArg0, 0xc7);
}
}   // namespace ns_ExtraDataList_SetSavedDynamicIdles

// @f4 0x14009b270
namespace ns_ExtraDataList_GetSavedDynamicIdles {
extern "C" {
uint8_t* ExtraDataList_GetExtraData(void* owner, uint8_t type);
void BSFixedString_operator_assign(void* destination, const void* source);
void BSTArray_CopyTo_BSFixedString_32(void* record, void* output);
}

// src: reasoned name
bool ReadExtraDataC7(void* owner, void* firstOutput, void* secondOutput)
{
    uint8_t* entry = ExtraDataList_GetExtraData(owner, 0xc7);
    if (entry) {
        BSFixedString_operator_assign(firstOutput, entry + 0x30);
        BSTArray_CopyTo_BSFixedString_32(entry + 0x18, secondOutput);
        return true;
    }
    return false;
}
}   // namespace ns_ExtraDataList_GetSavedDynamicIdles

// @f4 0x14009b2e0
namespace ns_ExtraDataList_SetSavedUnrecoverableSubgraphs {
// src: PC_PDB_2019 0x14009b2e0
// ExtraDataList::SetSavedUnrecoverableSubgraphs

struct SubGraphData;
struct BSTObjectArenaScrapAlloc {
    void* pScrap;                                   // 0x00
};

template <class T, class Alloc, unsigned int N>
class BSTObjectArena : public Alloc {
public:
    void* pHead;                                    // 0x08
    void** ppTail;                                  // 0x10
    void* pCurr;                                    // 0x18
    void* pAvail;                                   // 0x20
    char* pCurrAddPos;                              // 0x28
    char* pCurrHeadPos;                             // 0x30
    unsigned int Size;                              // 0x38
};

typedef BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc, 32> SubgraphArena;

class ExtraDataList;

struct BSExtraData {
    virtual ~BSExtraData();

    void* pNext;                                    // 0x08
    uint16_t usUnk10;                               // 0x10
    unsigned char type;                             // 0x12
    unsigned char ucUnk13;                          // 0x13
    uint32_t uiUnk14;                               // 0x14
};

struct BaseExtraList {
    BSExtraData* pExtraData;                        // 0x00
    uint32_t uiUnk08;                               // 0x08
    uint64_t uiUnk10;                               // 0x10
};

struct BSReadWriteLock {
    uint32_t uiUnk00;                               // 0x00
    uint32_t uiUnk04;                               // 0x04
};

struct ExtraObjectSavedUnrecoverableSubgraphs : BSExtraData {
};

extern "C" BSExtraData* ExtraDataList_GetExtraData(ExtraDataList* pList, unsigned char aType);
extern "C" BSExtraData* BaseExtraList_UnlinkExtra(BaseExtraList* pList, unsigned char aType);
extern "C" void ExtraObjectSavedUnrecoverableSubgraphs_StoreSavedUnrecoverableSubgraphs(ExtraObjectSavedUnrecoverableSubgraphs* pExtra,
    const SubgraphArena& ar1, const SubgraphArena& ar2);
extern "C" void* ExtraObjectSavedUnrecoverableSubgraphs_ctor(void* pMem);
extern "C" void ExtraDataList_AddExtra(ExtraDataList* pList, BSExtraData* pExtra);
extern "C" void MemoryManager_UpdateInitState(char* pBuffer, unsigned int* pFence);
extern "C" void* MemoryManager_Allocate(void* pManager, unsigned __int64 aSize, unsigned int aAlign, bool aFlag);
extern "C" void BSReadWriteLock_LockForWrite(BSReadWriteLock* pLock);
extern "C" void BSReadWriteLock_UnlockWrite(BSReadWriteLock* pLock);

extern char MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

class ExtraDataList {
public:
    void SetSavedUnrecoverableSubgraphs(const SubgraphArena& arSaved, const SubgraphArena& arReplaced);

    uint32_t uiRefCount;                            // 0x00
    uint32_t uiUnk04;                               // 0x04
    BaseExtraList ExtraData;                        // 0x08
    BSReadWriteLock ExtraRWLock;                    // 0x20
};

void ExtraDataList::SetSavedUnrecoverableSubgraphs(
    const SubgraphArena& arSaved, const SubgraphArena& arReplaced)
{
    BSExtraData* pExtra = ExtraDataList_GetExtraData(this, 0xd1);
    if (pExtra)
    {
        if (arSaved.Size == 0 && arReplaced.Size == 0)
        {
            BSReadWriteLock* pLock = &ExtraRWLock;
            BSReadWriteLock_LockForWrite(pLock);
            BSExtraData* pRemoved = BaseExtraList_UnlinkExtra(&ExtraData, pExtra->type);
            if (pRemoved)
                delete pRemoved;
            if (pLock)
                BSReadWriteLock_UnlockWrite(pLock);
            return;
        }
        ExtraObjectSavedUnrecoverableSubgraphs_StoreSavedUnrecoverableSubgraphs((ExtraObjectSavedUnrecoverableSubgraphs*)pExtra, arSaved, arReplaced);
        return;
    }
    if (arSaved.Size == 0 && arReplaced.Size == 0)
        return;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* pMem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x130, 0, false);
    ExtraObjectSavedUnrecoverableSubgraphs* pNew = pMem
        ? (ExtraObjectSavedUnrecoverableSubgraphs*)ExtraObjectSavedUnrecoverableSubgraphs_ctor(pMem)
        : 0;
    ExtraObjectSavedUnrecoverableSubgraphs_StoreSavedUnrecoverableSubgraphs(pNew, arSaved, arReplaced);
    ExtraDataList_AddExtra(this, pNew);
}
}   // namespace ns_ExtraDataList_SetSavedUnrecoverableSubgraphs

// @f4 0x14009b3f0
namespace ns_ExtraDataList_GetSavedUnrecoverableSubgraphs {
extern "C" {
uint8_t* ExtraDataList_GetExtraData(void* object, uint8_t type);
void BSTObjectArena_SubGraphData_BSTObjectArenaScrapAlloc_32_Clear(void* destination, uint32_t mode);
void BSTArray_AppendTo_SubGraphData(void* source, void* destination);
}

// src: reasoned name
bool CopyObjectDataToOutputs(void* object, void* firstOutput, void* secondOutput)
{
    uint8_t* source = ExtraDataList_GetExtraData(object, 0xD1);
    if (source) {
        BSTObjectArena_SubGraphData_BSTObjectArenaScrapAlloc_32_Clear(firstOutput, 0);
        BSTArray_AppendTo_SubGraphData(source + 0x18, firstOutput);
        BSTObjectArena_SubGraphData_BSTObjectArenaScrapAlloc_32_Clear(secondOutput, 0);
        BSTArray_AppendTo_SubGraphData(source + 0xB0, secondOutput);
        return true;
    }
    return false;
}
}   // namespace ns_ExtraDataList_GetSavedUnrecoverableSubgraphs

// @f4 0x14009b470
namespace ns_ExtraDataList_SetSavedActiveButReleasedSubgraphHandles {
extern "C" {
    void* ExtraDataList_GetExtraData(void* a, uint8_t id);
    void ExtraObjectSavedUnrecoverableSubgraphs_StoreSavedActiveButReleasedSubgraphHandles(void* a, void* b);
}
void ExtraDataList_SetSavedActiveButReleasedSubgraphHandles(void* unused, void* out)
{
    void* p = ExtraDataList_GetExtraData(unused, 0xd1);
    if (p) ExtraObjectSavedUnrecoverableSubgraphs_StoreSavedActiveButReleasedSubgraphHandles(p, out);
}
}   // namespace ns_ExtraDataList_SetSavedActiveButReleasedSubgraphHandles

// @f4 0x14009b4b0
namespace ns_ExtraDataList_GetSavedActiveButReleasedSubgraphHandles {
// ExtraDataList_GetSavedActiveButReleasedSubgraphHandles: when the extra-data list holds an entry of type 0xD1, hands its payload to
// the output; returns whether one was found.

struct ExtraEntryD1
{
    unsigned char pad00[0x98];
    unsigned char payload[1];
};

void BSTArray_CopyTo_SubgraphHandle_8(void* a_payload, void* a_out);

struct ExtraDataHolder
{
    bool ExtraDataList_GetSavedActiveButReleasedSubgraphHandles(void* a_out);
    ExtraEntryD1* ExtraDataList_GetExtraData(unsigned char a_type);
};

bool ExtraDataHolder::ExtraDataList_GetSavedActiveButReleasedSubgraphHandles(void* a_out)
{
    ExtraEntryD1* extra = ExtraDataList_GetExtraData(0xd1);
    if (extra) {
        BSTArray_CopyTo_SubgraphHandle_8(extra->payload, a_out);
        return true;
    }
    return false;
}
}   // namespace ns_ExtraDataList_GetSavedActiveButReleasedSubgraphHandles

// @f4 0x14009b4f0
namespace ns_ExtraDataList_ClearUnrecoverableSubgraphs {
// Base of every extra-data entry attached to a reference.
class BSExtraData
{
public:
    virtual ~BSExtraData();

    BSExtraData* next;  // 0x08
    uint8_t pad10[2];
    uint8_t type;       // 0x12
};

void BSReadWriteLock_LockForWrite(BSSpinLock* lock);
void BSReadWriteLock_UnlockWrite(BSSpinLock* lock);

// Holds a spin lock for its lifetime.
struct BSSpinLockGuard
{
    BSSpinLockGuard(BSSpinLock* lock) : lock(lock) { BSReadWriteLock_LockForWrite(lock); }
    ~BSSpinLockGuard()
    {
        if (lock)
            BSReadWriteLock_UnlockWrite(lock);
    }

    BSSpinLock* lock;
};

// The list of entries with its presence bitfield.
struct ExtraDataData
{
    BSExtraData* head;
};

// A reference's extra data: the entries at 0x08, the lock at 0x20.
struct ExtraDataList
{
    uint64_t unk00;
    ExtraDataData data;  // 0x08
    uint8_t pad10[0x10];
    BSSpinLock lock;     // 0x20

    void ClearUnrecoverableSubgraphs() throw();
};

BSExtraData* ExtraDataList_GetExtraData(ExtraDataList* list, uint8_t type);
BSExtraData* BaseExtraList_UnlinkExtra(ExtraDataData* data, uint8_t type);

// Removes and deletes the entry of type 0xd1, if present.
void ExtraDataList::ClearUnrecoverableSubgraphs() throw()
{
    BSExtraData* extra = ExtraDataList_GetExtraData(this, 0xd1);
    if (extra)
    {
        BSSpinLockGuard guard(&lock);
        BSExtraData* removed = BaseExtraList_UnlinkExtra(&data, extra->type);
        if (removed)
            delete removed;
    }
}
}   // namespace ns_ExtraDataList_ClearUnrecoverableSubgraphs

// @f4 0x14009b560
namespace ns_ExtraDataList_QAttractionKeywordIgnored {
class BGSKeyword;

// One entry of an extra data list (only its size matters here).
struct BSExtraData
{
    virtual ~BSExtraData();

    BSExtraData* pNext;   // 0x08
    char cData10[0x18 - 0x10];
};

// A heap array of keywords.
template <class T>
class KeywordArray
{
public:
    unsigned int GetSize() const { return uiSize; }
    const T& operator[](unsigned int auiIndex) const { return pData[auiIndex]; }

    template <class K>
    unsigned int Find(const K& arKey) const
    {
        const unsigned int uiCount = uiSize;
        unsigned int uiIndex = static_cast<unsigned int>(-1);
        for (unsigned int i = 0; i < uiCount && uiIndex == static_cast<unsigned int>(-1); ++i)
        {
            if ((*this)[i] == arKey)
                uiIndex = i;
        }
        return uiIndex;
    }

    T* pData;                  // 0x00
    unsigned int uiCapacity;   // 0x08
    unsigned int uiPad0C;
    unsigned int uiSize;       // 0x10
};

// The extra (type 0xc8) holding the attraction keywords to ignore; the class name is not in the published symbols.
struct ExtraIgnoredAttractionKeywords : public BSExtraData
{
    KeywordArray<const BGSKeyword*> kKeywords;   // 0x18
};

enum
{
    EXTRA_IGNORED_ATTRACTION_KEYWORDS = 0xc8,
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    BSExtraData* GetByType(unsigned char aucType);
    bool QAttractionKeywordIgnored(const BGSKeyword* apKeyword) const;
};

// Whether the given keyword is on the list of attraction keywords to ignore.
// src: PC_PDB_2019 0x14009b560
bool ExtraDataList::QAttractionKeywordIgnored(const BGSKeyword* apKeyword) const
{
    const ExtraIgnoredAttractionKeywords* pExtra
        = static_cast<const ExtraIgnoredAttractionKeywords*>(const_cast<ExtraDataList*>(this)->GetByType(EXTRA_IGNORED_ATTRACTION_KEYWORDS));
    bool bIgnored = false;
    if (pExtra)
        bIgnored = pExtra->kKeywords.Find(apKeyword) != static_cast<unsigned int>(-1);
    return bIgnored;
}
}   // namespace ns_ExtraDataList_QAttractionKeywordIgnored

// @f4 0x14009b5d0
namespace ns_ExtraDataList_AddIgnoredAttractionKeyword {
struct BGSKeyword {};
struct ExtraIgnoredAttractKeywords {
    void* IgnoredKeywordsA; // offset 0x18 (BSTArray-like)
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

extern void* ExtraDataList_GetExtraData(void* aList, unsigned char aType);
extern void ExtraDataList_AddExtra(void* aList, void* aExtra);
extern void MemoryManager_UpdateInitState(void* aBuffer, void* aFence);
extern void* MemoryManager_Allocate(void* aPool, unsigned aSize, unsigned aAlign, bool aClear);
extern void* ExtraIgnoredAttractKeywords_ctor(void* aMemory);
extern void AddUnique_BGSKeyword_BSTArrayHeapAllocator_ExtraDataList(void* aArray, void* aKeyword);

void ExtraDataList_AddIgnoredAttractionKeyword(void* self, const BGSKeyword* apKeyword) // src: PDB 1.10.155
{
    if (apKeyword == nullptr) return;
    void* extraData = ExtraDataList_GetExtraData(self, 0xC8);
    if (extraData == nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* allocated = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x30, 0, false);
        if (allocated != nullptr) {
            extraData = ExtraIgnoredAttractKeywords_ctor(allocated);
        } else {
            extraData = nullptr;
        }
        ExtraDataList_AddExtra(self, extraData);
    }
    AddUnique_BGSKeyword_BSTArrayHeapAllocator_ExtraDataList((void*)((char*)extraData + 0x18), &apKeyword);
}
}   // namespace ns_ExtraDataList_AddIgnoredAttractionKeyword

// @f4 0x14009b700
namespace ns_ExtraDataList_ClearIgnoredAttractionKeywords {
class ExtraDataList;

bool ExtraDataList_RemoveExtra_uchar(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kIgnoredAttractKeywords type and the extra-data removal (ExtraDataList_RemoveExtra_uchar takes the write lock and unlinks the record).
bool RemoveIgnoredAttractKeywordsExtraData(ExtraDataList* list)
{
    const unsigned char ignoredAttractKeywordsType = 0xc8;
    return ExtraDataList_RemoveExtra_uchar(list, ignoredAttractKeywordsType);
}
}   // namespace ns_ExtraDataList_ClearIgnoredAttractionKeywords

// @f4 0x14009b710
namespace ns_ExtraDataList_GetInteriorLODWorldSpace {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t id);
void* ExtraDataList_GetInteriorLODWorldSpace(void* unused)
{
    void* p = ExtraDataList_GetExtraData(unused, 0xca);
    return p ? *(void**)((char*)p + 0x18) : nullptr;
}
}   // namespace ns_ExtraDataList_GetInteriorLODWorldSpace

// @f4 0x14009b740
namespace ns_ExtraDataList_SetInteriorLODWorldSpace {
class TESWorldSpace;

// NiPoint3::ZERO
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

// Shared header of every extra-data record: vtable, the next record, flags, then its type id.
class BSExtraData
{
public:
    BSExtraData(unsigned char ucExtraType) : pNext(0), usFlags(0), ucType(ucExtraType) {}
    virtual ~BSExtraData();

    BSExtraData* pNext;
    unsigned short usFlags;
    unsigned char ucType;
};

// Extra data record 0xca: the interior LOD worldspace a reference is standing in, plus its offset.
class ExtraInteriorLODWorldspace : public BSExtraData
{
public:
    ExtraInteriorLODWorldspace() : BSExtraData(0xca), pLODWorldspace(0) {}

    TESWorldSpace* pLODWorldspace;
    NiPoint3 kOffset;
};

class ExtraDataList
{
public:
    BSExtraData* GetExtraData(unsigned char ucType) const;
    BSExtraData* AddExtra(BSExtraData* pExtra);
    bool RemoveExtra(unsigned char ucType);

    void SetInteriorLODWorldSpace(TESWorldSpace* apWorldSpace);
};

// src: PC_PDB_2019 0x14009b740
void ExtraDataList::SetInteriorLODWorldSpace(TESWorldSpace* apWorldSpace)
{
    if (apWorldSpace)
    {
        ExtraInteriorLODWorldspace* pLODWorldspace = static_cast<ExtraInteriorLODWorldspace*>(GetExtraData(0xca));
        if (!pLODWorldspace)
        {
            void* pMemory = MemoryManager::Instance().Allocate(sizeof(ExtraInteriorLODWorldspace), 0, false);
            if (pMemory)
            {
                pLODWorldspace = ::new (pMemory) ExtraInteriorLODWorldspace();
                pLODWorldspace->kOffset.x = NiPoint3_ZERO;
                pLODWorldspace->kOffset.y = NiPoint3_ZERO_y;
                pLODWorldspace->kOffset.z = NiPoint3_ZERO_z;
            }
            else
            {
                pLODWorldspace = nullptr;
            }
            AddExtra(pLODWorldspace);
        }
        pLODWorldspace->pLODWorldspace = apWorldSpace;
    }
    else
    {
        RemoveExtra(0xca);
    }
}
}   // namespace ns_ExtraDataList_SetInteriorLODWorldSpace

// @f4 0x14009b830
namespace ns_ExtraDataList_GetInteriorLODWorldSpaceOffset {
extern "C" {
const uint32_t* ExtraDataList_GetExtraData(const void* object, uint8_t type);
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
}

// src: reasoned name based on the type 0xCA lookup and default vector.
void GetExtraDataVector(const void* object, void* output)
{
    const uint32_t* extra = ExtraDataList_GetExtraData(object, 0xca);
    if (extra) {
        uint32_t* components = static_cast<uint32_t*>(output);
        components[0] = extra[8];
        components[1] = extra[9];
        components[2] = extra[10];
    } else {
        float* components = static_cast<float*>(output);
        components[0] = NiPoint3_ZERO;
        components[1] = NiPoint3_ZERO_y;
        components[2] = NiPoint3_ZERO_z;
    }
}
}   // namespace ns_ExtraDataList_GetInteriorLODWorldSpaceOffset

// @f4 0x14009b890
namespace ns_ExtraDataList_SetInteriorLODWorldSpaceOffset {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t id);
void ExtraDataList_SetInteriorLODWorldSpaceOffset(void* unused, uint32_t* src)
{
    void* p = ExtraDataList_GetExtraData(unused, 0xca);
    if (p) {
        *(uint32_t*)((char*)p + 0x20) = src[0];
        *(uint32_t*)((char*)p + 0x24) = src[1];
        *(uint32_t*)((char*)p + 0x28) = src[2];
    }
}
}   // namespace ns_ExtraDataList_SetInteriorLODWorldSpaceOffset

// @f4 0x14009b8d0
namespace ns_ExtraDataList_IsUsingAnimPreloadData {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t id);
bool ExtraDataList_IsUsingAnimPreloadData(void* unused)
{
    void* p = ExtraDataList_GetExtraData(unused, 0xce);
    return p && *(uint8_t*)((char*)p + 0x156) != 0;
}
}   // namespace ns_ExtraDataList_IsUsingAnimPreloadData

// @f4 0x14009b900
namespace ns_ExtraDataList_GetEssentialOverridden {
extern "C" const uint8_t* ExtraDataList_GetExtraData(void* owner, uint8_t type);

// src: reasoned name
bool TryGetFlagFromExtraData17(void* owner, bool* flag)
{
    const uint8_t* extra = ExtraDataList_GetExtraData(owner, 0x17);
    uintptr_t value = reinterpret_cast<uintptr_t>(extra);
    if (extra)
        value = extra[0x18];

    const uint8_t state = static_cast<uint8_t>(value);
    const bool hasValue = state != 0;
    if (hasValue)
        *flag = state == 1;

    return hasValue;
}
}   // namespace ns_ExtraDataList_GetEssentialOverridden

// @f4 0x14009b940
namespace ns_ExtraDataList_GetProtectedOverridden {
// src: reasoned name unknown; kept as the placeholder.
struct Entry {
    uint8_t unk00[0x19];
    uint8_t unk19;
};

Entry* ExtraDataList_GetExtraData(void* owner, uint8_t kind);

// Looks up entry kind 0x17; reports whether its state byte is set and, if so, whether it equals 1.
bool ExtraDataList_GetProtectedOverridden(void* owner, bool* isOne)
{
    Entry* entry = ExtraDataList_GetExtraData(owner, 0x17);
    uint64_t wide = entry ? entry->unk19 : 0;
    uint8_t state = (uint8_t)wide;
    bool found = state != 0;
    if (found)
        *isOne = state == 1;
    return found;
}
}   // namespace ns_ExtraDataList_GetProtectedOverridden

// @f4 0x14009b980
namespace ns_ExtraDataList_OverrideEssential {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

struct BSExtraData
{
    virtual ~BSExtraData() throw();
    BSExtraData* next;   // 0x08
    uint16_t flags;      // 0x10
    uint8_t type;        // 0x12
    BSExtraData(uint8_t t) throw() : next(0), flags(0), type(t) {}
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type) throw();
    void OverrideEssential(bool aEssential);
};

// src: RTTI
class ExtraEssentialProtected : public BSExtraData
{
public:
    ExtraEssentialProtected() throw() : BSExtraData(0x17), state(0), other(0) { }
    uint8_t state;       // 0x18
    uint8_t other;       // 0x19
};
void ExtraDataList_AddExtra(ExtraDataList* list, BSExtraData* extra) throw();

// src: PC_PDB_2019 0x14009b980
void ExtraDataList::OverrideEssential(bool aEssential)
{
    ExtraEssentialProtected* extra = (ExtraEssentialProtected*)GetByType(0x17);
    if (!extra)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0x20, 0, false);
        extra = memory ? new (memory) ExtraEssentialProtected() : 0;
        ExtraDataList_AddExtra(this, extra);
    }
    extra->state = aEssential ? 1 : 2;
}
}   // namespace ns_ExtraDataList_OverrideEssential

// @f4 0x14009ba30
namespace ns_ExtraDataList_OverrideProtected {
class MemoryManager {
protected:
    static void UpdateInitState(char* mem, uint32_t* state);
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned);

    static MemoryManager* GetSingleton();
};

extern "C" char MemoryManager_Instance_cbuffer[1];
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

class BSExtraData {
public:
    virtual ~BSExtraData();
    BSExtraData* next;
    uint16_t pad10;
    uint8_t type;
    uint8_t pad13[5];

    BSExtraData(uint8_t t) : next(nullptr), pad10(0), type(t) {}
};

class ExtraEssentialProtected : public BSExtraData {
public:
    uint8_t f18;
    uint8_t f19;
    uint8_t pad1A[6];

    ExtraEssentialProtected() : BSExtraData(0x17), f18(0), f19(0) {}
};

class ExtraDataList;
extern "C" BSExtraData* ExtraDataList_GetExtraData(ExtraDataList* self, uint8_t type);

class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* extra);
};

struct MemHelper : public MemoryManager {
    static void* Alloc32() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Allocate(0x20, 0, false);
    }
};

extern "C" void ExtraDataList_OverrideProtected(ExtraDataList* self, bool flag) {
    ExtraEssentialProtected* ed = static_cast<ExtraEssentialProtected*>(ExtraDataList_GetExtraData(self, 0x17));
    if (!ed) {
        void* mem = MemHelper::Alloc32();
        ed = mem ? ::new (mem) ExtraEssentialProtected() : nullptr;
        self->AddExtra(ed);
    }
    ed->f19 = flag ? 1 : 2;
}
}   // namespace ns_ExtraDataList_OverrideProtected

// @f4 0x14009bae0
namespace ns_ExtraDataList_GetExtraInvestedGold {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t type);

uint64_t ExtraDataList_GetExtraInvestedGold(void* a)
{
    void* p = ExtraDataList_GetExtraData(a, 0xd3);
    if (p)
        return *(uint32_t*)((char*)p + 0x18);
    return 0;
}
}   // namespace ns_ExtraDataList_GetExtraInvestedGold

// @f4 0x14009bb10
namespace ns_ExtraDataList_AddExtraInvestedGold {
struct ExtraDataList;
struct MemoryManager;

class ExtraRecord
{
public:
    explicit ExtraRecord(uint8_t recordType)
        : next(0), flags(0), type(recordType)
    {
    }

    virtual ~ExtraRecord();

    ExtraRecord* next;
    uint16_t flags;
    uint8_t type;
    uint8_t state;
    uint32_t recordFlags;
};

class ExtraInvestedGold : public ExtraRecord
{
public:
    ExtraInvestedGold() : ExtraRecord(0xd3), gold(0) {}
    virtual ~ExtraInvestedGold();

    int32_t gold;
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

ExtraInvestedGold* ExtraDataList_GetExtraData(ExtraDataList* extras, uint8_t type);
void ExtraDataList_AddExtra(ExtraDataList* extras, ExtraInvestedGold* entry);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateExtra(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

void ExtraDataList_AddExtraInvestedGold(ExtraDataList* extras, int32_t amount)
{
    if (amount)
    {
        ExtraInvestedGold* entry = ExtraDataList_GetExtraData(extras, 0xd3);
        if (!entry)
        {
            void* memory = AllocateExtra(sizeof(ExtraInvestedGold));
            entry = memory ? new (memory) ExtraInvestedGold : 0;
            ExtraDataList_AddExtra(extras, entry);
        }
        entry->gold += amount;
    }
}
}   // namespace ns_ExtraDataList_AddExtraInvestedGold

// @f4 0x14009bbc0
namespace ns_ExtraDataList_CreateFurnitureEntryData_QueuedFile {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

struct Source
{
    char pad00[0xf];
    uint8_t type;           // 0x0f
};

class Node_ExtraFurnitureEntryData_ctor
{
public:
    Node_ExtraFurnitureEntryData_ctor(uint8_t type, void* name, Source* source) throw();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }

    char pad[0x20];
};

class Owner
{
public:
    bool ExtraDataList_HasExtra(uint8_t type);
    void ExtraDataList_AddExtra(Node_ExtraFurnitureEntryData_ctor* node);
    void ExtraDataList_CreateFurnitureEntryData_QueuedFile(void* name, Source* source);
};

void Owner::ExtraDataList_CreateFurnitureEntryData_QueuedFile(void* name, Source* source)
{
    if (!ExtraDataList_HasExtra(0xd4))
    {
        Node_ExtraFurnitureEntryData_ctor* node = new Node_ExtraFurnitureEntryData_ctor(source->type, name, source);
        ExtraDataList_AddExtra(node);
    }
}
}   // namespace ns_ExtraDataList_CreateFurnitureEntryData_QueuedFile

// @f4 0x14009bc50
namespace ns_ExtraDataList_CreateFurnitureEntryData_IO_TASK_PRIORITY {
// The global memory manager instance.  src: reasoned name
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// Its one-time-init state.  src: reasoned name
extern "C" int MemoryManager_Instance_uiinitFence;

// The one-time initialiser.  src: reasoned name
extern "C" void MemoryManager_UpdateInitState(void* aOnce, void* aState);

// Tests the object kind.  src: reasoned name
extern "C" bool ExtraDataList_HasExtra(void* aObject, unsigned char aKind);

// Constructs the object in the allocated memory.  src: reasoned name
extern "C" void* ExtraFurnitureEntryData_ctor(void* aMemory, unsigned int aA3, void* aA2, unsigned int aZero);

// Stores the result on the target.  src: reasoned name
extern "C" void ExtraDataList_AddExtra(void* aTarget, void* aValue);

// Creates the 0x20-byte object unless the target already has one.
// src: reasoned name
void ExtraDataList_CreateFurnitureEntryData_IO_TASK_PRIORITY(void* aTarget, void* a2, unsigned int a3)
{
    if (ExtraDataList_HasExtra(aTarget, 0xD4))
        return;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* memory = MemoryManager_Instance_cbuffer.Allocate(0x20, 0, false);
    if (memory)
        memory = ExtraFurnitureEntryData_ctor(memory, a3, a2, 0);

    ExtraDataList_AddExtra(aTarget, memory);
}
}   // namespace ns_ExtraDataList_CreateFurnitureEntryData_IO_TASK_PRIORITY

// @f4 0x14009bce0
namespace ns_ExtraDataList_SetOverrideVoiceType {
struct MemoryManager;
struct VoiceType;

// Common header of every extra-data record.
struct BSExtraData
{
    BSExtraData(uint8_t recordType) : next(0), linkFlags(0), type(recordType) {}
    virtual ~BSExtraData();

    BSExtraData* next;
    uint16_t linkFlags;
    uint8_t type;
};

// Extra-data record of type 0xd5 that names the voice type of a reference.
struct ExtraVoiceType : BSExtraData
{
    ExtraVoiceType() : BSExtraData(0xd5), voiceType(0) {}
    virtual ~ExtraVoiceType();

    VoiceType* voiceType;
};

struct ExtraDataList
{
    void* typePresence;
    BSExtraData* head;
    BSExtraData** tailLink;
    uint32_t presenceFlags;
    uint32_t recordCount;
    uint64_t lockState;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

ExtraVoiceType* ExtraDataList_GetExtraData(ExtraDataList* list, uint8_t type);
void ExtraDataList_AddExtra(ExtraDataList* list, BSExtraData* extra);
BSExtraData* BaseExtraList_UnlinkExtra(BSExtraData** head, uint8_t type);
void BSReadWriteLock_LockForWrite(uint64_t* lockState);
void BSReadWriteLock_UnlockWrite(uint64_t* lockState);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateExtra(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

inline ExtraVoiceType* ConstructVoiceType(void* memory)
{
    return new (memory) ExtraVoiceType();
}

// Holds the list's write lock between Enter and Leave.
struct ExtraDataWriteLock
{
    uint64_t* state;

    void Enter(uint64_t* target)
    {
        state = target;
        BSReadWriteLock_LockForWrite(state);
    }
    void Leave()
    {
        if (state)
            BSReadWriteLock_UnlockWrite(state);
    }
};

// Sets the voice type stored in the list, creating the record when missing; a null voice type removes it.
void ExtraDataList_SetOverrideVoiceType(ExtraDataList* list, VoiceType* voiceType)
{
    ExtraVoiceType* extra = ExtraDataList_GetExtraData(list, 0xd5);
    if (voiceType)
    {
        if (!extra)
        {
            void* memory = AllocateExtra(sizeof(ExtraVoiceType));
            extra = memory ? ConstructVoiceType(memory) : 0;
            ExtraDataList_AddExtra(list, extra);
        }
        extra->voiceType = voiceType;
    }
    else if (extra)
    {
        ExtraDataWriteLock lock;
        lock.Enter(&list->lockState);
        delete BaseExtraList_UnlinkExtra(&list->head, extra->type);
        lock.Leave();
    }
}
}   // namespace ns_ExtraDataList_SetOverrideVoiceType

// @f4 0x14009be00
namespace ns_ExtraDataList_GetOverrideVoiceType {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t type);

void* ExtraDataList_GetOverrideVoiceType(void* a)
{
    void* p = ExtraDataList_GetExtraData(a, 0xd5);
    if (p)
        return *(void**)((char*)p + 0x18);
    return 0;
}
}   // namespace ns_ExtraDataList_GetOverrideVoiceType

// @f4 0x14009be30
namespace ns_ExtraDataList_GetBoneScaleMap {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t type);

void* ExtraDataList_GetBoneScaleMap(void* a)
{
    void* p = ExtraDataList_GetExtraData(a, 0xcb);
    if (p)
        return *(void**)((char*)p + 0x18);
    return 0;
}
}   // namespace ns_ExtraDataList_GetBoneScaleMap

// @f4 0x14009be60
namespace ns_ExtraDataList_SetBoneScaleMap {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* manager, void* state);

struct BSExtraData {
    BSExtraData(uint8_t extraType) : next(0), flags(0), type(extraType) {}
    virtual ~BSExtraData();

    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

struct BoneScaleMap {
    uint64_t unk00;
    uint8_t table[0x30];
};

// src: RTTI
class ExtraBoneScaleMap : public BSExtraData {
public:
    ExtraBoneScaleMap() : BSExtraData(0xcb), boneScaleMap(0) {}
    virtual ~ExtraBoneScaleMap();

    BoneScaleMap* boneScaleMap;
};

class ExtraDataList {
public:
    BSExtraData* GetByType(uint8_t type);
};

void ExtraDataList_AddExtra(ExtraDataList* list, BSExtraData* extra);
void ExtraDataList_RemoveExtra_uchar(ExtraDataList* list, uint8_t type);
void BSTScatterTableBase_dtor_BSFixedString_NiPoint3(void* table);

void ExtraDataList_SetBoneScaleMap(ExtraDataList* list, BoneScaleMap* boneScaleMap)
{
    if (boneScaleMap) {
        ExtraBoneScaleMap* extra = static_cast<ExtraBoneScaleMap*>(list->GetByType(0xcb));
        if (!extra) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            void* memory = MemoryManager_Instance_cbuffer.Allocate(sizeof(ExtraBoneScaleMap), 0, false);
            extra = memory ? new (memory) ExtraBoneScaleMap : 0;
            ExtraDataList_AddExtra(list, extra);
        } else {
            BoneScaleMap* old = extra->boneScaleMap;
            if (old != boneScaleMap && old) {
                BSTScatterTableBase_dtor_BSFixedString_NiPoint3(old->table);
                if (MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Instance_cbuffer.Deallocate(old, false);
            }
        }
        extra->boneScaleMap = boneScaleMap;
    } else {
        ExtraDataList_RemoveExtra_uchar(list, 0xcb);
    }
}
}   // namespace ns_ExtraDataList_SetBoneScaleMap

// @f4 0x1400a1000
namespace ns_ExtraDataList_InitLoadGame {
// src: reasoned name (the invalid handle value a default handle copies)
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

// src: PC_PDB_2019
class BSExtraData
{
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;         // 08
    uint8_t pad10[0x18 - 0x10];
};

// src: symbol map (BSHandleRefObject)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    bool IsHandleValid() const { return (m_uiRefCount & 0x3ff) != 0; }

    // src: reasoned name (drops one reference; the low 10 bits count them)
    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;              // 08
};

class ExtraDataList;

// src: PC_PDB_2019
class TESForm
{
public:
    virtual ~TESForm();

    bool IsDeleted() const { return (iFormFlags >> 5) & 1; }     // src: reasoned name

    uint8_t pad08[0x10 - 0x08];
    uint32_t iFormFlags;        // 10
    uint32_t iFormID;           // 14
    uint8_t pad18[0x20 - 0x18];
};

// src: RTTI (TESObjectREFR)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    bool HasAlias() const;
    void MarkAsDeleted();

    uint8_t pad30[0x100 - 0x30];
    ExtraDataList* pExtraList;  // 100
};

// src: RTTI (Actor)
class Actor : public TESObjectREFR
{
};

class TESPackage;

// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

class HandleManager;

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() { m_handle.m_handle = BSUntypedPointerHandle_21_5_hNull; }
    BSPointerHandle(const BSPointerHandle& other) : m_handle(other.m_handle) {}
    BSPointerHandle(T* apPointer);

    Handle m_handle;
};

// src: symbol map (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: symbol map (BSPointerHandleManagerInterface<T, HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apPointer);
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arPointer);

    // A handle to the object, or the invalid handle when it cannot have one.  src: reasoned name
    static BSPointerHandle<T> GetHandle(T* apPointer)
    {
        if (!apPointer || apPointer->IsHandleValid())
            return CreateHandle(apPointer);
        return BSPointerHandle<T>();
    }
};

template <class T, class Handle>
inline BSPointerHandle<T, Handle>::BSPointerHandle(T* apPointer)
{
    if (!apPointer || apPointer->IsHandleValid()) {
        BSPointerHandle<T, Handle> handle = BSPointerHandleManagerInterface<T, HandleManager>::CreateHandle(apPointer);
        m_handle = handle.m_handle;
    } else {
        m_handle.m_handle = BSUntypedPointerHandle_21_5_hNull;
    }
}

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;
typedef BSPointerHandle<Actor> ActorHandle;

// src: PC_PDB_2019
class BGSLoadGameBuffer
{
public:
    uint8_t pad00[0x28];
};

// src: PC_PDB_2019
class BGSLoadFormData
{
public:
    TESObjectREFR* GetReference();
    Actor* GetActor();

    // src: reasoned name (bit 5 of the load flags)
    bool GetLoadFlag5() const { return (sLoadFlags >> 5) & 1; }
    // src: reasoned name
    void SetLoadFlag5(bool abSet)
    {
        if (abSet)
            sLoadFlags |= 0x20;
        else
            sLoadFlags &= ~0x20;
    }

    uint8_t pad00[0x18];
    uint32_t iChangeFlags;      // 18
    uint8_t pad1c[0x20 - 0x1c];
    uint16_t sLoadFlags;        // 20 src: reasoned name
    uint8_t pad22[0x28 - 0x22];
};

// src: PC_PDB_2019
class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData
{
};

// src: PC_PDB_2019
class ActorPackageLoadFormBuffer
{
public:
    ActorPackageLoadFormBuffer(BGSLoadFormBuffer* apBuffer, TESPackage* apPackage);

    BGSLoadFormBuffer* pBuffer;     // 00
    TESPackage* pPackage;           // 08
};

// src: PC_PDB_2019 (IPackageData; vtable slots from the code)
class IPackageData
{
public:
    virtual ~IPackageData();
    virtual void vp01();
    virtual void vp02();
    virtual void vp03();
    virtual void vp04();
    virtual void vp05();
    virtual void vp06();
    virtual void InitLoadGame(ActorPackageLoadFormBuffer* apBuffer);   // slot 7
    virtual void vp08(TESPackage* apPackage);                          // slot 8
};

// src: PC_PDB_2019 (Crime)
class Crime
{
public:
    void AddtoActorKnowList(ActorHandle aActor);
};

// src: PC_PDB_2019
class BGSObjectInstanceExtra : public BSExtraData
{
public:
    void InitLoadGame(BGSLoadFormBuffer* apBuffer);
};

// The extra data of type 0x38 (the reference this item was dropped from).  src: reasoned name (layout from the code)
struct ExtraDroppedFrom : BSExtraData
{
    ObjectRefHandle hOwner;     // 18
};

// The extra data of type 0x6c (the actor's package data).  src: reasoned name (layout from the code)
struct ExtraPackageData : BSExtraData
{
    IPackageData* pData;        // 18
};

// The extra data of type 0x19 (the running package).  src: reasoned name (layout from the code)
struct ExtraPackage : BSExtraData
{
    TESPackage* pPackage;       // 18
};

// The object loaded by the extra data of type 0x1a.  src: reasoned name (vtable slot from the code)
class ExtraLoadedObject
{
public:
    virtual ~ExtraLoadedObject();
    virtual void vo01(); virtual void vo02(); virtual void vo03(); virtual void vo04(); virtual void vo05();
    virtual void vo06(); virtual void vo07(); virtual void vo08(); virtual void vo09(); virtual void vo0a();
    virtual void vo0b(); virtual void vo0c(); virtual void vo0d(); virtual void vo0e(); virtual void vo0f();
    virtual void vo10(); virtual void vo11(); virtual void vo12();
    virtual void InitLoadGame(BGSLoadFormBuffer* apBuffer);   // slot 19
};

// The extra data of type 0x1a.  src: reasoned name (layout from the code)
struct ExtraLoadedObjectData : BSExtraData
{
    ExtraLoadedObject* pObject; // 18
};

// The extra data of type 0x34 (crimes the actor knows of).  src: reasoned name (layout from the code)
struct ExtraCrimeList : BSExtraData
{
    BSSimpleList<Crime*>* pCrimes;  // 18
};

// The change flag of each extra data type, indexed by type.  src: reasoned name
extern const uint32_t iExtraChangeFlags[];

// src: PC_PDB_2019
class ExtraDataList
{
public:
    void InitLoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    BSExtraData* GetExtraData(uint8_t aType) const;
    bool RemoveExtra(uint8_t aType);
    void AddDroppedItem(TESObjectREFR* apRef);

    uint8_t pad00[0x28];
};

// src: PC_PDB_2019 0x1400a1000
void ExtraDataList::InitLoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    TESObjectREFR* pRef = apLoadGameBuffer->GetReference();
    Actor* pActor = apLoadGameBuffer->GetActor();
    ObjectRefHandle hactor = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(pActor);
    NiPointer<TESObjectREFR> spactor;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hactor, spactor);
    NiPointer<TESObjectREFR> spActorRef;
    if (pRef) {
        if (apLoadGameBuffer->iChangeFlags & iExtraChangeFlags[0x38]) {
            ExtraDroppedFrom* pDropped = (ExtraDroppedFrom*)GetExtraData(0x38);
            if (pDropped) {
                NiPointer<TESObjectREFR> spref;
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(pDropped->hOwner, spref);
                TESObjectREFR* pOwner = spref.m_pObject;
                if (pOwner && !pOwner->IsDeleted()) {
                    pOwner->pExtraList->AddDroppedItem(pRef);
                } else {
                    RemoveExtra(0x38);
                    if (!pRef->HasAlias())
                        pRef->MarkAsDeleted();
                }
                if (pOwner)
                    pOwner->DecRefHandle();
            }
        }
        spActorRef = spactor;
        if (spActorRef.m_pObject) {
            if (apLoadGameBuffer->iChangeFlags & iExtraChangeFlags[0x6c]) {
                ExtraPackageData* pExtra = (ExtraPackageData*)GetExtraData(0x6c);
                if (pExtra && pExtra->pData) {
                    IPackageData* pData = pExtra->pData;
                    ExtraPackage* pPackage = (ExtraPackage*)GetExtraData(0x19);
                    if (pPackage) {
                        const bool bFlag = apLoadGameBuffer->GetLoadFlag5();
                        apLoadGameBuffer->SetLoadFlag5(true);
                        ActorPackageLoadFormBuffer loadGameBuffer(apLoadGameBuffer, pPackage->pPackage);
                        pData->InitLoadGame(&loadGameBuffer);
                        pPackage = (ExtraPackage*)GetExtraData(0x19);
                        pData->vp08(pPackage ? pPackage->pPackage : 0);
                        apLoadGameBuffer->SetLoadFlag5(bFlag);
                    } else {
                        RemoveExtra(0x6c);
                    }
                }
            }
            if (apLoadGameBuffer->iChangeFlags & iExtraChangeFlags[0x1a]) {
                ExtraLoadedObjectData* pExtra = (ExtraLoadedObjectData*)GetExtraData(0x1a);
                if (pExtra && pExtra->pObject)
                    pExtra->pObject->InitLoadGame(apLoadGameBuffer);
            }
            if (apLoadGameBuffer->iChangeFlags & iExtraChangeFlags[0x34]) {
                ExtraCrimeList* pExtra = (ExtraCrimeList*)GetExtraData(0x34);
                if (pExtra) {
                    for (BSSimpleList<Crime*>* pNode = pExtra->pCrimes; pNode; pNode = pNode->m_pkNext) {
                        Crime* pCrime = pNode->m_item;
                        if (pCrime)
                            pCrime->AddtoActorKnowList(BSPointerHandleManagerInterface<Actor, HandleManager>::GetHandle(pActor));
                    }
                }
            }
            if (apLoadGameBuffer->iChangeFlags & iExtraChangeFlags[0x35]) {
                BGSObjectInstanceExtra* pExtra = (BGSObjectInstanceExtra*)GetExtraData(0x35);
                if (pExtra)
                    pExtra->InitLoadGame(apLoadGameBuffer);
            }
        }
    } else {
        spActorRef = spactor;
    }
    if (spActorRef.m_pObject)
        spActorRef.m_pObject->DecRefHandle();
}
}   // namespace ns_ExtraDataList_InitLoadGame

// @f4 0x1400a1b60
namespace ns_ExtraDataList_RevertUnsavedExtra {
// A list of extra data, cleared of entries by type (stand-in).
struct ExtraDataStore;

void ExtraDataList_RemoveExtra_uchar(ExtraDataStore* a_store, unsigned char a_type);

// The object whose flags decide whether one more type is cleared (earlier fields not known here).
struct FlaggedObject
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	unsigned int unk40;
	unsigned int m_flags;
};

// Clears extra data of types 0x41, 0x3C and 0x40 from the store, and of type 0x12 too when the object's top flag bit
// is set.
void ExtraDataList_RevertUnsavedExtra(ExtraDataStore* a_store, FlaggedObject* a_object)
{
	ExtraDataList_RemoveExtra_uchar(a_store, 0x41);
	ExtraDataList_RemoveExtra_uchar(a_store, 0x3C);
	ExtraDataList_RemoveExtra_uchar(a_store, 0x40);
	if (a_object->m_flags & 0x80000000)
		ExtraDataList_RemoveExtra_uchar(a_store, 0x12);
}
}   // namespace ns_ExtraDataList_RevertUnsavedExtra

// @f4 0x1400a1bb0
namespace ns_ExtraDataList_VerifyExtraData {
struct BSReadWriteLock {
    volatile uint32_t writerThread;
    volatile uint32_t lock;
};

extern "C" void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
extern "C" void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);

struct BSAutoReadLockPtr {
    BSReadWriteLock* lock;
    BSAutoReadLockPtr(BSReadWriteLock* l) : lock(l) {
        BSReadWriteLock_LockForRead(lock);
    }
    ~BSAutoReadLockPtr() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

struct BSExtraData {
    uint64_t vftable;
    BSExtraData* next;
    uint16_t pad10;
    uint8_t type12;
};

struct ExtraDataList {
    uint64_t vftable;
    BSExtraData* head;
    uint64_t pad10;
    uint8_t* presence;
    BSReadWriteLock lock20;

    bool HasType(uint8_t type) const {
        bool result = false;
        if (presence) {
            uint32_t byteIdx = static_cast<uint32_t>(type) >> 3;
            if (byteIdx < 0x1b) {
                result = (presence[byteIdx] & (1 << (type & 7))) != 0;
            }
        }
        return result;
    }
};

extern "C" void ExtraDataList_GetExtraData(const ExtraDataList* self, uint8_t type);

// src: PC_PDB_2019 0x1400a1bb0
void fn_1400a1bb0(const ExtraDataList* self) {
    bool present[0xd6];
    uint32_t counts[0xd6] = {0};
    for (uint8_t i = 0; i < 0xd6; ++i) {
        bool has = false;
        {
            BSAutoReadLockPtr guard(const_cast<BSReadWriteLock*>(&self->lock20));
            has = self->HasType(i);
        }
        present[i] = has;
        if (has) {
            ExtraDataList_GetExtraData(self, i);
        }
    }
    for (BSExtraData* cur = self->head; cur; cur = cur->next) {
        ++counts[cur->type12];
    }
}
}   // namespace ns_ExtraDataList_VerifyExtraData

// @f4 0x1400a1f20
namespace ns_ExtraDataList_AddLinkedRefChildren {
struct ExtraDataStore;
struct VisitedObject;

// The extra data of type 0x50: a list of entries starts at +0x18.
struct ListExtra
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* m_entries;
};

// What the visit over the entries carries: the object looked for, the extra and the result flag.
struct EntryVisit
{
	VisitedObject** object;
	ListExtra* extra;
	bool* found;
};

ListExtra* ExtraDataList_GetExtraData(ExtraDataStore* a_store, unsigned char a_type);
void BSTArray_ForEach_lambda_f18c530f(void** a_entries, EntryVisit& a_visit);

// Looks the object up among the entries of the store's extra data of type 0x50.
void ExtraDataList_AddLinkedRefChildren(ExtraDataStore* a_store, VisitedObject* a_object)
{
	ListExtra* extra = ExtraDataList_GetExtraData(a_store, 0x50);
	if (extra && a_object)
	{
		VisitedObject* object = a_object;
		bool found = false;
		EntryVisit visit = { &object, extra, &found };
		BSTArray_ForEach_lambda_f18c530f(&extra->m_entries, visit);
	}
}
}   // namespace ns_ExtraDataList_AddLinkedRefChildren

// @f4 0x1400a1f80
namespace ns_ExtraEditorID_ctor {
extern "C" char ExtraEditorID_vftable[];
extern "C" void BSFixedString_ctor_char(void* p);

struct S {
    void* vtbl;    // +0
    void* f8;      // +8
    uint16_t f10;  // +0x10
    uint8_t type;  // +0x12
    char pad[5];   // +0x13
    char f18[8];   // +0x18
};

S* ExtraEditorID_ctor(S* self)
{
    self->type = 6;
    self->f8 = nullptr;
    self->f10 = 0;
    self->vtbl = ExtraEditorID_vftable;
    BSFixedString_ctor_char((char*)self + 0x18);
    return self;
}
}   // namespace ns_ExtraEditorID_ctor

// @f4 0x1400a1fc0
namespace ns_WORLD_LOCATION_LoadFrom {
// Reads a packed record from a byte stream: one 32-bit value widened into a
// 64-bit field, a byte header with three byte flags, and three 32-bit fields.
// src: reasoned name from the packed-record reader family

struct Record
{
    unsigned long long value;  // +0x00
    unsigned char header;      // +0x08
    unsigned char flag09;      // +0x09
    unsigned char flag0a;      // +0x0a
    unsigned char flag0b;      // +0x0b
    unsigned int field0c;      // +0x0c
    unsigned int field10;      // +0x10
    unsigned int field14;      // +0x14
};

struct Reader
{
    char pad00[0x10];
    unsigned char* cursor;  // +0x10

    void ReadBytes(void* dst, unsigned int count)
    {
        unsigned char* out = (unsigned char*)dst;
        for (unsigned int i = 0; i < count; ++i)
            out[i] = *cursor++;
    }
};

void WORLD_LOCATION_LoadFrom(Record* record, Reader* reader)
{
    unsigned int value = 0;
    reader->ReadBytes(&value, 4);

    record->header = *reader->cursor++;
    record->flag09 = *reader->cursor++;
    record->flag0a = *reader->cursor++;
    record->flag0b = *reader->cursor++;
    reader->ReadBytes(&record->field0c, 4);
    reader->ReadBytes(&record->field10, 4);
    reader->ReadBytes(&record->field14, 4);

    record->value = value;
}
}   // namespace ns_WORLD_LOCATION_LoadFrom

// @f4 0x1400a2110
namespace ns_ExtraPrimitive_dtor {
// The primitive an ExtraPrimitive owns (deleted through its virtual destructor).
struct ExtraPrimitiveShape
{
	virtual ~ExtraPrimitiveShape();
};

// The vtables of ExtraPrimitive and of its base BSExtraData.
extern const void* ExtraPrimitive_vftable;
extern const void* BSExtraData_vftable;

// ExtraPrimitive's layout: BSExtraData (vtable, next, type) then the owned primitive at +0x18.
struct ExtraPrimitiveLayout
{
	const void* m_vtable;
	void* m_next;
	void* m_type;
	ExtraPrimitiveShape* m_primitive;

	void ExtraPrimitive_dtor();
};

// ExtraPrimitive's destructor, written out because the target must carry the FUN_ name: deletes the owned
// primitive, then leaves the object as a BSExtraData.
void ExtraPrimitiveLayout::ExtraPrimitive_dtor()
{
	m_vtable = &ExtraPrimitive_vftable;
	delete m_primitive;
	m_vtable = &BSExtraData_vftable;
}
}   // namespace ns_ExtraPrimitive_dtor

// @f4 0x1400a2160
namespace ns_ExtraDataList_lambda_5b49e429_operator_call {
struct I { virtual void f0() = 0; virtual void f1(void*) = 0; };

bool ExtraDataList_lambda_5b49e429_operator_call(void** a, I* b)
{
    b->f1(*a);
    return true;
}
}   // namespace ns_ExtraDataList_lambda_5b49e429_operator_call

// @f4 0x1400a2190
namespace ns_ExtraDataList_lambda_98f8f6a6_operator_call {
// The object handed to the visitor (stand-in).
struct VisitTarget;

// A visitor whose third virtual takes the target.
struct TargetVisitor
{
	virtual void Unk00();
	virtual void Unk08();
	virtual void Visit(VisitTarget* a_target);
};

// A functor holding one target: hands it to the visitor and carries on.
struct VisitTargetFunctor
{
	VisitTarget* m_target;

	bool ExtraDataList_lambda_98f8f6a6_operator_call(TargetVisitor& a_visitor);
};

bool VisitTargetFunctor::ExtraDataList_lambda_98f8f6a6_operator_call(TargetVisitor& a_visitor)
{
	a_visitor.Visit(m_target);
	return true;
}
}   // namespace ns_ExtraDataList_lambda_98f8f6a6_operator_call

// @f4 0x1400a21c0
namespace ns_ExtraDataList_lambda_6300ceb8_operator_call {
// The object handed to the visitor (stand-in).
struct VisitTarget;

// A visitor whose sixth virtual takes the target.
struct TargetVisitor
{
	virtual void Unk00();
	virtual void Unk08();
	virtual void Unk10();
	virtual void Unk18();
	virtual void Unk20();
	virtual void Visit(VisitTarget* a_target);
};

// A functor holding one target: hands it to the visitor and carries on.
struct VisitTargetFunctor
{
	VisitTarget* m_target;

	bool ExtraDataList_lambda_6300ceb8_operator_call(TargetVisitor& a_visitor);
};

bool VisitTargetFunctor::ExtraDataList_lambda_6300ceb8_operator_call(TargetVisitor& a_visitor)
{
	a_visitor.Visit(m_target);
	return true;
}
}   // namespace ns_ExtraDataList_lambda_6300ceb8_operator_call

// @f4 0x1400a21e0
namespace ns_ExtraDataList_lambda_cff319de_operator_call {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int ExtraDataList_lambda_cff319de_operator_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace ns_ExtraDataList_lambda_cff319de_operator_call

// @f4 0x1400a2210
namespace ns_ExtraDataList_lambda_cff319de_helper_func_cdecl {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int ExtraDataList_lambda_cff319de_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace ns_ExtraDataList_lambda_cff319de_helper_func_cdecl

// @f4 0x1400a2280
namespace ns_ExtraDataList_lambda_e99f5746_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int ExtraDataList_lambda_e99f5746_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_ExtraDataList_lambda_e99f5746_operator_call

// @f4 0x1400a22b0
namespace ns_ExtraDataList_lambda_b6d4cfea_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int ExtraDataList_lambda_b6d4cfea_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_ExtraDataList_lambda_b6d4cfea_operator_call

// @f4 0x1400a22e0
namespace ns_ExtraDataList_lambda_92fe5861_operator_call {
extern "C" void ExtraDataList_SetLinkedRefData(void* a, void* b, void* c, int d);
int ExtraDataList_lambda_92fe5861_operator_call(void** a, void* b, void* c) {
    ExtraDataList_SetLinkedRefData(*a, c, b, 0);
    return 1;
}
}   // namespace ns_ExtraDataList_lambda_92fe5861_operator_call

// @f4 0x1400a2310
namespace ns_ComparisonQualifiers_ContainerQualifier {
// src: reasoned name (the filter ExtraDataList::CompareListForContainer hands to CompareList)
// Tells whether this kind of extra data counts when two items in a container are compared.
bool ShouldCompareForContainer(const BSExtraData* extra)
{
    bool counts = true;
    if (extra->cEtype == 0x24 || extra->cEtype == 0x49 || extra->cEtype == 0x70)
        counts = false;
    return counts;
}
}   // namespace ns_ComparisonQualifiers_ContainerQualifier

// @f4 0x1400a2330
namespace ns_ComparisonQualifiers_UIQualifier {
// src: reasoned name (the filter ExtraDataList::CompareListForUI hands to CompareList)
// Tells whether this kind of extra data counts when two items are compared for the menus.
bool ShouldCompareForUI(const BSExtraData* extra)
{
    if (!extra)
        return false;

    // these kinds never make two items look different
    switch (extra->cEtype)
    {
    case 0x0b:     // ExtraPersistentCell
    case 0x0c:     // ExtraKeywords
    case 0x0e:     // ExtraStartingPosition
    case 0x1c:     // ExtraReferenceHandles
    case 0x20:     // ExtraOriginalReference
    case 0x21:     // ExtraOwnership
    case 0x22:     // ExtraGlobal
    case 0x23:     // ExtraRank
    case 0x24:     // ExtraCount
    case 0x27:     // ExtraTimeLeft
    case 0x2e:     // ExtraLeveledItem
    case 0x2f:     // ExtraScale
    case 0x48:     // ExtraStartingWorldOrCell
    case 0x49:     // ExtraFavorite
    case 0x88:     // ExtraAliasInstanceArray
    case 0x8c:     // ExtraPromotedRef
    case 0x8e:     // ExtraOutfitItem
    case 0x95:     // ExtraFromAlias
    case 0x96:     // ExtraShouldWear
    case 0x9f:     // ExtraUniqueID
    case 0xa0:     // ExtraFlags
        return false;
    }

    // of the remaining kinds only these count
    switch (extra->cEtype)
    {
    case 0x0b:     // ExtraPersistentCell
    case 0x0c:     // ExtraKeywords
    case 0x0e:     // ExtraStartingPosition
    case 0x1c:     // ExtraReferenceHandles
    case 0x21:     // ExtraOwnership
    case 0x22:     // ExtraGlobal
    case 0x23:     // ExtraRank
    case 0x25:     // ExtraHealth
    case 0x27:     // ExtraTimeLeft
    case 0x28:     // ExtraCharge
    case 0x2e:     // ExtraLeveledItem
    case 0x2f:     // ExtraScale
    case 0x35:     // BGSObjectInstanceExtra
    case 0x3d:     // ExtraCannotWear
    case 0x3e:     // ExtraPoison
    case 0x46:
    case 0x48:     // ExtraStartingWorldOrCell
    case 0x49:     // ExtraFavorite
    case 0x88:     // ExtraAliasInstanceArray
    case 0x8c:     // ExtraPromotedRef
    case 0x8e:     // ExtraOutfitItem
    case 0x95:     // ExtraFromAlias
    case 0x96:     // ExtraShouldWear
    case 0x99:     // ExtraTextDisplayData
    case 0x9b:     // ExtraEnchantment
    case 0x9f:     // ExtraUniqueID
    case 0xa0:     // ExtraFlags
    case 0xba:     // ExtraInstanceData
    case 0xc9:     // ExtraModRank
        return true;
    case 0x91:     // ExtraLightData
        return false;
    }
    return false;
}
}   // namespace ns_ComparisonQualifiers_UIQualifier

// @f4 0x1400a2500
namespace ns_CheckOKtoStoreHandle {
// Handle-counted base embedded in references at +0x20; the low 10 bits of the count are the reference count.
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long refCount;
};

class TESObjectREFR
{
public:
    uint8_t unk00[0x20];
    BSHandleRefObject handleRefObject;
};

struct ObjectRefPointer
{
    TESObjectREFR* object;

    void Release()
    {
        if (object)
            object->handleRefObject.DecRefCount();
    }
};

void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(const uint32_t& handle, ObjectRefPointer& out);
bool TESObjectREFR_GetRefPersists(TESObjectREFR* ref);

bool CheckOKtoStoreHandle(const uint32_t& handle)
{
    ObjectRefPointer ref = { 0 };
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(handle, ref);
    ObjectRefPointer held = ref;
    bool result = !held.object || TESObjectREFR_GetRefPersists(held.object);
    held.Release();
    return result;
}
}   // namespace ns_CheckOKtoStoreHandle

// @f4 0x1400a2800
namespace ns_GetOrCreatePortalLinkedRefData {
// The game's shared memory heap and its mode word. The heap object is only ever passed by
// address here; the mode word decides whether the heap needs a refresh before allocating.
struct MemHeap {
};
extern MemHeap MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

// Allocator and heap helpers, and the owner-side hooks this function calls.
void* MemoryManager_Allocate(MemHeap* heap, int size, int a3, int a4);
void MemoryManager_UpdateInitState(MemHeap* heap, int* state);

struct Owner;
struct ExtraPortalRefData;

ExtraPortalRefData* ExtraDataList_GetExtraData(Owner* a1, unsigned char tag);
void ExtraDataList_AddExtra(Owner* a1, ExtraPortalRefData* obj);

// The shared fields every extra-data entry carries, initialized by the base constructor.
struct ExtraRefDataBase {
    void* field08;          // +0x08
    unsigned short field10; // +0x10
    unsigned char field12;  // +0x12
    ExtraRefDataBase();
};

// The portal-ref entry itself: its target-slot pointer and its own dispatch table.
struct ExtraPortalRefData : ExtraRefDataBase {
    virtual void V1();
    void* field18;          // +0x18
    ExtraPortalRefData();
};

ExtraPortalRefData::ExtraPortalRefData() : ExtraRefDataBase(), field18(0) {
}

ExtraRefDataBase::ExtraRefDataBase() : field08(0), field10(0), field12(0x73) {
}

// Returns the owner's portal-ref entry, creating it on the shared heap when missing: the
// entry is allocated, constructed, and handed to the owner. Then it makes sure the entry's
// target slot exists - an 8-byte block from the shared heap holding a null pointer, or nothing
// when the heap is out of memory - and returns whatever the slot holds.
void* GetOrCreatePortalLinkedRefData(Owner* a1) {
    ExtraPortalRefData* obj = ExtraDataList_GetExtraData(a1, 0x73);
    if (obj == 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        obj = (ExtraPortalRefData*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, 0);
        if (obj != 0) {
            new ((void*)obj) ExtraPortalRefData();
        } else {
            obj = 0;
        }
        ExtraDataList_AddExtra(a1, obj);
    }
    void* target = obj->field18;
    if (target == 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        target = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 8, 0, 0);
        if (target != 0) {
            *(void**)target = 0;
        } else {
            target = 0;
        }
        obj->field18 = target;
    }
    return target;
}
}   // namespace ns_GetOrCreatePortalLinkedRefData

// @f4 0x1400a2ac0
namespace ns_ExtraDataList_lambda_003bac73_operator_call {
struct InventoryOwner;
struct InventoryEntry;
struct ExtraDataList;

struct ObjectReference
{
    uint8_t referenceState[0x100];
    ExtraDataList* extras;
};

struct ReferenceHandle
{
    uint32_t value;
};

struct InventoryVisitor
{
    InventoryOwner* owner;
    const ReferenceHandle* handle;

    uint32_t ExtraDataList_lambda_003bac73_operator_call(InventoryEntry* entry, ObjectReference* target);
};

ObjectReference* ExtraDataList_GetLinkedRef(InventoryOwner* owner, InventoryEntry* entry, bool create);
void ExtraDataList_RemoveLinkedRefChild(ExtraDataList* extras, const ReferenceHandle* handle, InventoryEntry* entry);

uint32_t InventoryVisitor::ExtraDataList_lambda_003bac73_operator_call(InventoryEntry* entry, ObjectReference* target)
{
    if (target && ExtraDataList_GetLinkedRef(owner, entry, true) != target)
    {
        ReferenceHandle copy = *handle;
        ExtraDataList_RemoveLinkedRefChild(target->extras, &copy, entry);
    }
    return 1;
}
}   // namespace ns_ExtraDataList_lambda_003bac73_operator_call

// @f4 0x1400a2b40
namespace ns_ExtraDataList_lambda_89605ef7_operator_call {
struct LookupSource;
struct LookupKey;
struct EntryTarget;

// The object a visited entry belongs to; what is applied goes to the object at +0x100 (earlier fields not known here).
struct VisitedOwner
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	void* unk48;
	void* unk50;
	void* unk58;
	void* unk60;
	void* unk68;
	void* unk70;
	void* unk78;
	void* unk80;
	void* unk88;
	void* unk90;
	void* unk98;
	void* unkA0;
	void* unkA8;
	void* unkB0;
	void* unkB8;
	void* unkC0;
	void* unkC8;
	void* unkD0;
	void* unkD8;
	void* unkE0;
	void* unkE8;
	void* unkF0;
	void* unkF8;
	EntryTarget* m_target;
};

LookupKey* TESObjectREFR_GetHandle(LookupSource* a_source, void** a_scratch);
void ExtraDataList_AddLinkedRefChild(EntryTarget* a_target, LookupKey* a_key, void* a_value);

// A functor over (value, owner) pairs: for each owner, looks the key up from its source and applies the value to the
// owner's target; always carries on.
struct ApplyFunctor
{
	LookupSource* m_source;

	int ExtraDataList_lambda_89605ef7_operator_call(void* a_value, VisitedOwner* a_owner);
};

int ApplyFunctor::ExtraDataList_lambda_89605ef7_operator_call(void* a_value, VisitedOwner* a_owner)
{
	if (a_owner)
	{
		EntryTarget* target = a_owner->m_target;
		void* scratch;
		ExtraDataList_AddLinkedRefChild(target, TESObjectREFR_GetHandle(m_source, &scratch), a_value);
	}
	return 1;
}
}   // namespace ns_ExtraDataList_lambda_89605ef7_operator_call

// @f4 0x1400a2c90
namespace ns_ExtraDataList_lambda_edce3baf_operator_call {
extern "C" {
void* TESObjectREFR_GetHandle(void* source, void** result);
void ExtraDataList_RemoveLinkedRefChild(void* receiver, void* value, uint32_t flags);
}

// src: reasoned name
int ResolveAndApplyToReceiver(void** source, void*, const void* context)
{
    if (context) {
        void* result;
        void* receiver = *reinterpret_cast<void* const*>(
            static_cast<const uint8_t*>(context) + 0x100);
        void* value = TESObjectREFR_GetHandle(*source, &result);
        ExtraDataList_RemoveLinkedRefChild(receiver, value, 0);
    }
    return 1;
}
}   // namespace ns_ExtraDataList_lambda_edce3baf_operator_call

// @f4 0x1400a2d20
namespace ns_ExtraDataList_lambda_b8a9239f_operator_call {
// The object whose 0x100 field is the dispatch target.
struct DispatchTarget {
    char pad[0x100];
    void* handler;
};

// Source object: a pointer-sized handle at offset zero.
struct SourceHandle {
    void* handle;
};

bool ExtraLinkedRef_IsTransientLinkedRefKeyword(void* param);
void* TESObjectREFR_GetHandle(void* self, void* out);
void ExtraDataList_RemoveLinkedRefChild(void* self, void* value, void* reserved);
void ExtraDataList_RemovePromotedRefOwner(void* self, void* handle);

// Executes or skips a deferred operation on the dispatch target.  src: reasoned name
int ExtraDataList_lambda_b8a9239f_operator_call(SourceHandle* source, void* param, DispatchTarget* target)
{
    if (target == 0)
        return 1;

    if (!ExtraLinkedRef_IsTransientLinkedRefKeyword(param)) {
        char scratch[8];
        void* handler = target->handler;
        void* result = TESObjectREFR_GetHandle(source->handle, scratch);
        ExtraDataList_RemoveLinkedRefChild(handler, result, 0);
    }
    ExtraDataList_RemovePromotedRefOwner(target->handler, source->handle);
    return 1;
}
}   // namespace ns_ExtraDataList_lambda_b8a9239f_operator_call

// @f4 0x1400a2eb0
namespace ns_ExtraDataList_lambda_100f66eb_operator_call {
extern void* TESObjectREFR_GetHandle(void* context, void** value);
extern void ExtraDataList_AddLinkedRefChild(void* owner, void* value, void* argument);

// src: reasoned name; resolves a context value and dispatches it through an optional object's owner.
int DispatchResolvedValueToObjectOwner(void** context, void* argument, void* object)
{
    if (object) {
        void* owner = *reinterpret_cast<void**>(static_cast<char*>(object) + 0x100);
        void* value;
        void* resolved = TESObjectREFR_GetHandle(*context, &value);
        ExtraDataList_AddLinkedRefChild(owner, resolved, argument);
    }
    return 1;
}
}   // namespace ns_ExtraDataList_lambda_100f66eb_operator_call

// @f4 0x1400a2f10
namespace ns_ExtraDataList_lambda_aa2ddf94_operator_call {
struct Reference
{
    virtual ~Reference();
    long references;
    uint32_t state;
    uint32_t handle;
};

struct OwnedReference
{
    Reference* object;

    void Release()
    {
        Reference* previous = object;
        if (previous && _InterlockedDecrement(&previous->references) == 0)
        {
            delete previous;
        }
    }
};

struct HandleOwner
{
    void* handleSource;
};

const uint32_t* Actor_GetActorHandle(void* source, uint32_t* handle);
void RefrInteraction_Revert(Reference* object);

struct ReferenceVisitor
{
    HandleOwner* owner;
    uint32_t ExtraDataList_lambda_aa2ddf94_operator_call(OwnedReference& reference);
};

uint32_t ReferenceVisitor::ExtraDataList_lambda_aa2ddf94_operator_call(OwnedReference& reference)
{
    if (Reference* object = reference.object)
    {
        uint32_t currentHandle;
        const uint32_t referenceHandle = object->handle;
        if (referenceHandle == *Actor_GetActorHandle(owner->handleSource, &currentHandle))
        {
            RefrInteraction_Revert(reference.object);
        }
    }
    reference.Release();
    return 1;
}
}   // namespace ns_ExtraDataList_lambda_aa2ddf94_operator_call

// @f4 0x1400a3010
namespace ns_ExtraDataList_lambda_b3084ad0_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool ExtraDataList_lambda_b3084ad0_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_ExtraDataList_lambda_b3084ad0_operator_call

// @f4 0x1400a3090
namespace ns_ExtraDataList_lambda_7c692d47_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool ExtraDataList_lambda_7c692d47_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_ExtraDataList_lambda_7c692d47_operator_call

// @f4 0x1400a3110
namespace ns_ExtraDataList_lambda_31202f68_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool ExtraDataList_lambda_31202f68_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_ExtraDataList_lambda_31202f68_operator_call

// @f4 0x1400a31c0
namespace ns_ExtraDataList_lambda_5b3449ef_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ExtraDataList_lambda_5b3449ef_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_ExtraDataList_lambda_5b3449ef_operator_call

// @f4 0x1400a3210
namespace ns_ExtraDataList_lambda_5b3449ef_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ExtraDataList_lambda_5b3449ef_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_ExtraDataList_lambda_5b3449ef_helper_func_cdecl

// @f4 0x1400a3290
namespace ns_ExtraDataList_lambda_1ca9b53e_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool ExtraDataList_lambda_1ca9b53e_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_ExtraDataList_lambda_1ca9b53e_operator_call

// @f4 0x1400a32b0
namespace ns_ExtraDataList_lambda_1ca9b53e_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool ExtraDataList_lambda_1ca9b53e_helper_func_cdecl(void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_ExtraDataList_lambda_1ca9b53e_helper_func_cdecl

// @f4 0x1400a32e0
namespace ns_ExtraDataList_lambda_54d1f634_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ExtraDataList_lambda_54d1f634_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_ExtraDataList_lambda_54d1f634_operator_call

// @f4 0x1400a3330
namespace ns_ExtraDataList_lambda_54d1f634_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ExtraDataList_lambda_54d1f634_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_ExtraDataList_lambda_54d1f634_helper_func_cdecl

// @f4 0x1400a33f0
namespace ns_ExtraDataList_lambda_16843369_operator_call {
struct FormOutputArray;
struct FormFilterContext {
    const uint8_t* type;
    FormOutputArray** output;
};
extern void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(FormOutputArray* output, TESForm* const* form);

// src: reasoned name; appends each form of the requested type and continues traversal.
uint32_t CollectMatchingForms(FormFilterContext* context, TESForm* const* form)
{
    if ((*form)->cFormType == *context->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*context->output, form);
    return 1;
}
}   // namespace ns_ExtraDataList_lambda_16843369_operator_call

// @f4 0x1400a3430
namespace ns_ExtraDataList_lambda_2d75e761_operator_call {
extern "C" void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void*);
struct W { void* p; };
int ExtraDataList_lambda_2d75e761_operator_call(W* self)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*(void**)self->p);
    return 1;
}
}   // namespace ns_ExtraDataList_lambda_2d75e761_operator_call

// @f4 0x1400a3470
namespace ns_ExtraDataList_lambda_017f9f11_operator_call {
struct ExtraDataList;
struct FormResolver;
struct ObjectReference;
struct Keyword;

struct LinkedReferenceEntry
{
    Keyword* keyword;
};

ObjectReference* ExtraLinkedRef_GetReferenceFromData(FormResolver* resolver, LinkedReferenceEntry* entry, bool resolve);
void ExtraDataList_SetLinkedRefData(ExtraDataList* extras, ObjectReference* target, Keyword* keyword, bool persistent);

struct LinkedReferenceVisitor
{
    ExtraDataList* const* extras;
    FormResolver* resolver;
    const bool* resolve;

    uint32_t ExtraDataList_lambda_017f9f11_operator_call(LinkedReferenceEntry* entry);
};

uint32_t LinkedReferenceVisitor::ExtraDataList_lambda_017f9f11_operator_call(LinkedReferenceEntry* entry)
{
    ObjectReference* target = ExtraLinkedRef_GetReferenceFromData(resolver, entry, *resolve);
    ExtraDataList_SetLinkedRefData(*extras, target, entry->keyword, false);
    return 1;
}
}   // namespace ns_ExtraDataList_lambda_017f9f11_operator_call

// @f4 0x1400a34e0
namespace ns_ExtraDataList_lambda_348cf5da_operator_call {
// ExtraDataList_lambda_348cf5da_operator_call: search visitor: resolves the item; when it is the wanted target, reports the
// item through the optional output and marks the search done. Returns 1 to continue (not yet
// found), 0 to stop.

struct SearchState
{
    bool* found;
    void* target;
    void** output;
};

void* ExtraLinkedRef_GetReferenceFromData(void* a_context, void* const* a_item, unsigned char a_mode);

struct SearchVisitor
{
    unsigned int ExtraDataList_lambda_348cf5da_operator_call(void* const* a_item);

    SearchState* state;
    void* context;
    unsigned char* mode;
};

unsigned int SearchVisitor::ExtraDataList_lambda_348cf5da_operator_call(void* const* a_item)
{
    void* resolved = ExtraLinkedRef_GetReferenceFromData(context, a_item, *mode);
    SearchState* search = state;
    if (resolved == search->target) {
        if (search->output) {
            *search->output = *a_item;
        }
        *search->found = true;
    }
    return *search->found == false;
}
}   // namespace ns_ExtraDataList_lambda_348cf5da_operator_call

// @f4 0x1400a3560
namespace ns_ExtraDataList_lambda_1b8f1074_operator_call {
extern "C" {
void* ExtraLinkedRef_GetReferenceFromData(void* context, void** entry, uint32_t selector);
void* ExtraDataList_GetLinkedRef(void* owner, void* entry, bool resolve);
void ExtraDataList_RemoveLinkedRefChild(void* collection, uint32_t* key, void* entry);
}

// src: reasoned name
int AddEntryToResolvedCollection(void*** context, void** entry)
{
    void* resolved = ExtraLinkedRef_GetReferenceFromData(
        context[1], entry, *reinterpret_cast<const uint8_t*>(context[2]));
    void* value = *entry;
    void** source = context[0];

    if (resolved && ExtraDataList_GetLinkedRef(source[0], value, true) != resolved) {
        uint32_t key = *static_cast<const uint32_t*>(source[1]);
        ExtraDataList_RemoveLinkedRefChild(static_cast<void**>(resolved)[32], &key, value);
    }

    return 1;
}
}   // namespace ns_ExtraDataList_lambda_1b8f1074_operator_call

// @f4 0x1400a3600
namespace ns_ExtraDataList_lambda_ca04d696_operator_call {
struct Object;
struct Type1_10;
struct Arg1;
struct Type3_0;
struct Result0;
struct Local8;

struct Object
{
	Type3_0* p0;
	unsigned __int64 u8;
	Type1_10* p10;
};

struct Type1_10
{
	unsigned char u0;
};

struct Arg1
{
	unsigned __int64 u0;
};

struct Type3_0
{
	unsigned __int64 u0;
};

struct Result0
{
	char pad00[0x100];
	unsigned __int64 u100;
};

struct Local8
{
	char pad00[0x8];
};

Result0* ExtraLinkedRef_GetReferenceFromData(unsigned __int64, Arg1*, unsigned int);
unsigned __int64 TESObjectREFR_GetHandle(unsigned __int64, void*);
void ExtraDataList_AddLinkedRefChild(unsigned __int64, unsigned __int64, unsigned __int64);

unsigned int ExtraDataList_lambda_ca04d696_operator_call(Object* apThis, Arg1* apArg1)
{
	Local8 kLocal8;
	Result0* r0 = ExtraLinkedRef_GetReferenceFromData(apThis->u8, apArg1, apThis->p10->u0);
	unsigned __int64 v0 = apArg1->u0;
	Type3_0* v1 = apThis->p0;
	if (r0)
	{
	unsigned __int64 v2 = r0->u100;
	unsigned __int64 r1 = TESObjectREFR_GetHandle(v1->u0, &kLocal8);
	ExtraDataList_AddLinkedRefChild(v2, r1, v0);
	}
	return 1;
}
}   // namespace ns_ExtraDataList_lambda_ca04d696_operator_call

// @f4 0x1400a3690
namespace ns_ExtraDataList_lambda_6accfa94_operator_call {
struct ExtraDataList;
struct LookupContext;
struct LookupEntry;

struct ObjectReference
{
    ExtraDataList* GetExtraData() const
    {
        const size_t extraDataOffset = 0x100;
        return *reinterpret_cast<ExtraDataList* const*>(
            reinterpret_cast<const char*>(this) + extraDataOffset);
    }
};

struct ReferenceVisitor
{
    ObjectReference** selectedReference;
    LookupContext* lookupContext;
    const uint8_t* entryType;
};

struct ReferenceHandle
{
    uint32_t value;
};

ObjectReference* ExtraLinkedRef_GetReferenceFromData(LookupContext* context, LookupEntry* entry, uint8_t type);
const ReferenceHandle* TESObjectREFR_GetHandle(ObjectReference* reference, ReferenceHandle* handle);
void ExtraDataList_RemoveLinkedRefChild(ExtraDataList* extras, const ReferenceHandle* handle, const void* matchingEntry);

uint32_t ExtraDataList_lambda_6accfa94_operator_call(ReferenceVisitor* visitor, LookupEntry* entry)
{
    ObjectReference* target = ExtraLinkedRef_GetReferenceFromData(visitor->lookupContext, entry, *visitor->entryType);
    ObjectReference** selectedReference = visitor->selectedReference;
    if (target)
    {
        ExtraDataList* extras = target->GetExtraData();
        ReferenceHandle handle;
        ExtraDataList_RemoveLinkedRefChild(extras, TESObjectREFR_GetHandle(*selectedReference, &handle), 0);
    }
    return 1;
}
}   // namespace ns_ExtraDataList_lambda_6accfa94_operator_call

// @f4 0x1400a3710
namespace ns_ExtraDataList_lambda_fd7f5e64_operator_call {
void ExtraDataList_RemoveLinkedRefChild(__int64, __int64, int);
void ExtraDataList_RemovePromotedRefOwner(__int64, __int64);
unsigned char ExtraLinkedRef_IsTransientLinkedRefKeyword(__int64);
__int64 ExtraLinkedRef_GetReferenceFromData(__int64, __int64, int);
__int64 TESObjectREFR_GetHandle(__int64, __int64);

int ExtraDataList_lambda_fd7f5e64_operator_call(__int64 a0, __int64 a1)
{
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    unsigned int v1007;
    __int64 v1008;
    __int64 v1013;
    __int64 v1022;
    __int64 v1023;
    __int64 v1024;
    unsigned char v1029;
    __int64 v1038;
    __int64 v1039;
    __int64 v1040;

    unsigned int v1054;
    __int64 v1055;

    __int64 v1070;
    __int64 v1071;
    unsigned int v1087;
    __int64 v_lh0;
    v1004 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 16));
    v1005 = (__int64)((__int64)(a0));
    v1006 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 8));
    v1007 = (unsigned int)(*(unsigned char*)((char*)(v1004)));
    v1008 = (__int64)((__int64)(a1));
    v1013 = (__int64)ExtraLinkedRef_GetReferenceFromData((__int64)(v1006), (__int64)((__int64)(a1)), (int)((int)(v1007)));

    v1023 = (__int64)(v1013); v1024 = (__int64)(*(__int64*)((char*)(v1008))); v1022 = (__int64)(*(__int64*)((char*)(v1005)));
    if (v1013 != (__int64)0) {

        v1029 = (unsigned char)ExtraLinkedRef_IsTransientLinkedRefKeyword((__int64)(v1024));
        if (v1029 == (unsigned char)0) {
            v1038 = (__int64)(*(__int64*)((char*)(v1022)));
            v1039 = (__int64)(*(__int64*)((char*)(v1023) + 256));
            v1040 = (__int64)((__int64)&v_lh0);
            ;
            v1054 = (unsigned int)((unsigned int)0);
            v1055 = (__int64)(v1039);
            ;
            ExtraDataList_RemoveLinkedRefChild((__int64)(v1055), (__int64)(TESObjectREFR_GetHandle((__int64)(v1038), (__int64)(v1040))), (int)((int)(v1054)));
        }
        v1070 = (__int64)(*(__int64*)((char*)(v1022)));
        v1071 = (__int64)(*(__int64*)((char*)(v1023) + 256));
        ExtraDataList_RemovePromotedRefOwner((__int64)(v1071), (__int64)(v1070));
    }
    v1087 = (unsigned int)((int)1);
    return (int)((int)(v1087));
}
}   // namespace ns_ExtraDataList_lambda_fd7f5e64_operator_call

// @f4 0x1400a37c0
namespace ns_ExtraDataList_lambda_f18c530f_operator_call {
extern "C" {
void* ExtraLinkedRef_GetReferenceFromData(void* context, void** value, uint32_t index);
void* TESObjectREFR_GetHandle(void* source, void** result);
void ExtraDataList_AddLinkedRefChild(void* destination, void* result, void* value);
}

// src: reasoned name
int ForwardValueToIndexedDestination(void*** state, void** value)
{
    void* entry = ExtraLinkedRef_GetReferenceFromData(state[1], value,
                               *reinterpret_cast<const uint8_t*>(state[2]));
    void* savedValue = *value;
    void** source = state[0];

    if (entry) {
        void* destination = static_cast<void**>(entry)[0x100 / sizeof(void*)];
        void* result;
        ExtraDataList_AddLinkedRefChild(destination, TESObjectREFR_GetHandle(*source, &result), savedValue);
    }

    return 1;
}
}   // namespace ns_ExtraDataList_lambda_f18c530f_operator_call

// @f4 0x1400a38c0
namespace ns_ExtraDataList_lambda_34d1833a_operator_call {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int ExtraDataList_lambda_34d1833a_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, slot);
    return 1;
}
}   // namespace ns_ExtraDataList_lambda_34d1833a_operator_call

// @f4 0x1400a3910
namespace ns_ExtraDataList_lambda_1460dde6_operator_call {
// addr: 0x1400a3910
// src: reasoned

struct LocalTESForm
{
    uint8_t unk00[0x10];
    uint32_t flags;

    bool IsFlag7() const { return (flags >> 7) & 1; }
    bool IsFlag4() const { return (flags >> 4) & 1; }
};

LocalTESForm* BGSObjectInstanceExtra_GetModFromID(uint32_t formID);

struct FormEntry
{
    uint32_t formID;
    uint16_t unk04;
    uint8_t unk06;
};

struct VisitContext
{
    bool* skipFlagged;
    LocalTESForm*** out;

    int Visit(LocalTESForm* form, const FormEntry* entry)
    {
        int result = 1;
        if (!entry->unk06 && (!*skipFlagged || !form->IsFlag7()))
        {
            LocalTESForm*** target = out;
            if (form->IsFlag4())
                **target = form;
            result = **target == 0;
        }
        return result;
    }
};

struct EntryVisitor
{
    VisitContext* context;

    int ExtraDataList_lambda_1460dde6_operator_call(const FormEntry* entry);
};

int EntryVisitor::ExtraDataList_lambda_1460dde6_operator_call(const FormEntry* entry)
{
    int result = 1;
    LocalTESForm* form = BGSObjectInstanceExtra_GetModFromID(entry->formID);
    if (form)
        result = context->Visit(form, entry);
    return result;
}
}   // namespace ns_ExtraDataList_lambda_1460dde6_operator_call

// @f4 0x1400a39d0
namespace ns_BSTArray_Add_ExtraPowerLinks_Element_uint {
struct Pair {
    uint32_t first;
    uint32_t second;
};

struct PairArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t BSTArray_Add_ExtraPowerLinks_Element_uint(PairArray* self, uint32_t first, uint32_t second)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&self->allocator);
    uint32_t idx = self->base.AddUninitialized(functor, self->allocator.capacity, sizeof(Pair));
    if (idx != 0xFFFFFFFFu) {
        Pair* data = (Pair*)self->allocator.data;
        Pair* elem = &data[idx];
        if (elem) {
            elem->first = first;
            elem->second = second;
        }
    }
    return idx;
}
}   // namespace ns_BSTArray_Add_ExtraPowerLinks_Element_uint

// @f4 0x1400a3a40
namespace ns_BSTArray_Add_ExtraMissingRefIDs {
// One record of an ExtraMissingRefIDs list: the form id and its value.
struct MissingRefIDEntry {
    uint32_t formID;
    float value;
};

// The array's small-block allocator: a capacity word whose top bit marks that the single
// element lives in the block itself rather than in a heap allocation.  include/ does not
// model this allocator type yet.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlags;
    uint32_t pad0C;
    union {
        MissingRefIDEntry* heapData;
        MissingRefIDEntry inlineData;
    };
};

// The array itself: allocator first, then the shared element count.
struct MissingRefIDArray {
    BSTSmallArrayHeapAllocator<8> allocator;
    BSTArrayBase base;
};

uint32_t BSTArray_Add_ExtraMissingRefIDs(MissingRefIDArray* self, uint32_t formID, float value)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8>> functor(&self->allocator);
    uint32_t index = self->base.AddUninitialized(functor, self->allocator.capacityAndFlags & 0x7FFFFFFF, sizeof(MissingRefIDEntry));
    if (index != 0xFFFFFFFF) {
        MissingRefIDEntry* data = (self->allocator.capacityAndFlags & 0x80000000)
            ? &self->allocator.inlineData
            : self->allocator.heapData;
        MissingRefIDEntry* entry = data + index;
        if (entry) {
            entry->formID = formID;
            entry->value = value;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_ExtraMissingRefIDs

// @f4 0x1400a3ae0
namespace ns_AddUnique_BGSLocationRefType_BSTArrayHeapAllocator {
struct Element;

// An engine array of pointers laid out as the engine's arrays are.
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends the element unless an equal pointer is already present; returns its index.
uint32_t AddUnique_BGSLocationRefType_BSTArrayHeapAllocator(ElementArray* array, Element* const& element)
{
    uint32_t index = 0xFFFFFFFF;
    for (uint32_t i = 0; i < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<Element**>(array->allocator.data)[i] == element) {
            index = i;
        }
    }
    uint32_t result = index;
    if (index == 0xFFFFFFFF) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
        uint32_t slot = array->base.AddUninitialized(functor, array->allocator.capacity, sizeof(Element*));
        if (slot != 0xFFFFFFFF) {
            Element** entry = &static_cast<Element**>(array->allocator.data)[slot];
            if (entry) {
                *entry = element;
            }
        }
        result = slot;
    }
    return result;
}
}   // namespace ns_AddUnique_BGSLocationRefType_BSTArrayHeapAllocator

// @f4 0x1400a3b90
namespace ns_AddUnique_TESForm_BSTArrayHeapAllocator {
struct Element;

// An engine array of pointers laid out as the engine's arrays are.
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends the element unless an equal pointer is already present; returns its index.
uint32_t AddUnique_TESForm_BSTArrayHeapAllocator(ElementArray* array, Element* const& element)
{
    uint32_t index = 0xFFFFFFFF;
    for (uint32_t i = 0; i < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<Element**>(array->allocator.data)[i] == element) {
            index = i;
        }
    }
    uint32_t result = index;
    if (index == 0xFFFFFFFF) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
        uint32_t slot = array->base.AddUninitialized(functor, array->allocator.capacity, sizeof(Element*));
        if (slot != 0xFFFFFFFF) {
            Element** entry = &static_cast<Element**>(array->allocator.data)[slot];
            if (entry) {
                *entry = element;
            }
        }
        result = slot;
    }
    return result;
}
}   // namespace ns_AddUnique_TESForm_BSTArrayHeapAllocator

// @f4 0x1400a3c40
namespace ns_AddUnique_BGSKeyword_BSTArrayHeapAllocator_ExtraDataList {
struct Element;

// An engine array of pointers laid out as the engine's arrays are.
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends the element unless an equal pointer is already present; returns its index.
uint32_t AddUnique_BGSKeyword_BSTArrayHeapAllocator_ExtraDataList(ElementArray* array, Element* const& element)
{
    uint32_t index = 0xFFFFFFFF;
    for (uint32_t i = 0; i < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<Element**>(array->allocator.data)[i] == element) {
            index = i;
        }
    }
    uint32_t result = index;
    if (index == 0xFFFFFFFF) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
        uint32_t slot = array->base.AddUninitialized(functor, array->allocator.capacity, sizeof(Element*));
        if (slot != 0xFFFFFFFF) {
            Element** entry = &static_cast<Element**>(array->allocator.data)[slot];
            if (entry) {
                *entry = element;
            }
        }
        result = slot;
    }
    return result;
}
}   // namespace ns_AddUnique_BGSKeyword_BSTArrayHeapAllocator_ExtraDataList

// @f4 0x1400a3cf0
namespace ns_AddUnique_ExtraLinkedRefChildren {
struct Key {
    uint64_t id;        // 0x00
    uint32_t extra;     // 0x08
    uint32_t pad0c;
};

struct Entry {
    uint64_t id;
    uint32_t extra;
    uint32_t pad0c;
};

struct Table;
uint32_t BSTArray_Add_ExtraLinkedRefChildren(Table* table, Key* key);

struct Table {
    uint32_t flags;             // 0x00
    uint32_t pad04;
    union {
        Entry* external;  // 0x08
        char inlineData[16];
    };
    uint32_t size;              // 0x18

    uint32_t AddUnique_ExtraLinkedRefChildren(Key* key);
};

uint32_t Table::AddUnique_ExtraLinkedRefChildren(Key* key)
{
    uint32_t found = 0xffffffff;
    uint32_t n = size;
    for (uint32_t i = 0; i < n && found == 0xffffffff; ++i) {
        Entry* base = (flags & 0x80000000) ? (Entry*)inlineData : external;
        Entry* e = &base[i];
        if (e->id == key->id && e->extra == key->extra)
            found = i;
    }
    uint32_t result = found;
    if (found == 0xffffffff)
        result = BSTArray_Add_ExtraLinkedRefChildren(this, key);
    return result;
}
}   // namespace ns_AddUnique_ExtraLinkedRefChildren

// @f4 0x1400a3f80
namespace ns_BSTArray_AppendTo_BSFixedString_32 {
class ScrapHeap; // src: reasoned name for the arena's backing heap

// src: PC_PDB_2019 0x141b41d70
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other) throw(); // Q14: The copy constructor cannot throw.

private:
    const char* text; // src: reasoned name for the interned string pointer
};

// src: PC_PDB_2019 0x141b138a0
struct BSTObjectArenaScrapAlloc {
    void* Allocate(unsigned int size) const;

    ScrapHeap* heap; // src: reasoned name for the arena's backing heap
};

// src: PC_PDB_2019 0x1400a3f80
template <class T, class Allocator, unsigned int PageSize>
class BSTObjectArena : private Allocator {
    struct Page {
        T items[PageSize]; // src: reasoned name for the page's object storage
        Page* next;        // src: reasoned name for the page link
    };

public:
    unsigned int Add(const T& item) // src: PC_PDB_2019, member symbols
    {
        const unsigned int index = Size;
        new (Reserve()) T(item);
        return index;
    }

private:
    void* Reserve() // src: PC_PDB_2019, member symbol
    {
        if (!pCurr || pCurrAddPos == reinterpret_cast<char*>(pCurr->items + PageSize)) {
            Page* page = pAvail;
            if (page) {
                pAvail = page->next;
            } else {
                page = static_cast<Page*>(this->Allocate(sizeof(Page)));
            }

            if (page) {
                page->next = nullptr;
                *ppTail = page;
                ppTail = &page->next;
            } else {
                // Q14: Preserve the explicit null result when no page is available.
                page = nullptr;
            }

            pCurr = page;
            pCurrAddPos = reinterpret_cast<char*>(page);
            if (!pCurrHeadPos) {
                pCurrHeadPos = pCurrAddPos;
            }
        }

        char* position = pCurrAddPos;
        ++Size;
        pCurrAddPos += sizeof(T);
        return position;
    }

    // src: PC_PDB_2019 0x1400a3f80
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

// src: PC_PDB_2019, const return type of BSTArray::begin and BSTArray::end
template <class T>
class BSTArrayConstIterator {
public:
    explicit BSTArrayConstIterator(const T* item = nullptr) : item(item) {}

    const T& operator*() const { return *item; }
    bool operator!=(const BSTArrayConstIterator& other) const { return item != other.item; }

    BSTArrayConstIterator& operator++()
    {
        ++item;
        return *this;
    }

private:
    const T* item; // src: reasoned name for the current array element
};

// src: PC_PDB_2019 0x1400a3f80
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayConstIterator<T> begin() const
    {
        BSTArrayConstIterator<T> first;
        if (size) {
            first = BSTArrayConstIterator<T>(static_cast<const T*>(data));
        }
        return first;
    }

    BSTArrayConstIterator<T> end() const
    {
        // Q14: Choose the past-the-end pointer before constructing the iterator.
        const T* last;
        if (!size) {
            last = nullptr;
        } else {
            last = static_cast<const T*>(data) + size;
        }
        return BSTArrayConstIterator<T>(last);
    }

    template <class U, class ArenaAllocator, unsigned int PageSize>
    bool AppendTo(BSTObjectArena<U, ArenaAllocator, PageSize>& arDestObjectArena) const;
};

// src: PC_PDB_2019 0x1400a3f80
template <>
template <>
bool BSTArray<BSFixedString, BSTArrayHeapAllocator>::AppendTo(
    BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& arDestObjectArena) const
{
    BSTArrayConstIterator<BSFixedString> item = begin();
    const BSTArrayConstIterator<BSFixedString> last = end();

    for (; item != last; ++item) {
        arDestObjectArena.Add(*item);
    }

    return true;
}
}   // namespace ns_BSTArray_AppendTo_BSFixedString_32

// @f4 0x1400a4090
namespace ns_BSTBTreePolicy_ClearEachImpl_BSPointerHandle {
struct TreeNode;

struct ListNode
{
	uint8_t unk00[0x20];
	ListNode* next;
};

struct NodeContainer
{
	void* vtable;
	int32_t count;
	TreeNode* root;
	ListNode* pending;
};

void BSTBTreePolicy_ClearNode_BSPointerHandle(NodeContainer* container, TreeNode** root, void* context, bool releaseNodes);
void BSTObjectArenaScrapAlloc_Deallocate(NodeContainer* container, ListNode* node);

// Clears the tree, optionally releases the pending node list, then resets the count.
void BSTBTreePolicy_ClearEachImpl_BSPointerHandle(NodeContainer* container, void* context, bool releaseNodes)
{
	BSTBTreePolicy_ClearNode_BSPointerHandle(container, &container->root, context, releaseNodes);
	if (releaseNodes)
	{
		ListNode* node = container->pending;
		while (node)
		{
			ListNode* current = node;
			node = node->next;
			BSTObjectArenaScrapAlloc_Deallocate(container, current);
		}
	}
	container->count = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearEachImpl_BSPointerHandle

// @f4 0x1400a40f0
namespace ns_BSTBTreePolicy_ClearNode_BSPointerHandle {
struct Node;

struct Pool {
  unsigned int field_0x00;
  unsigned int field_0x04;
  unsigned int field_0x08;
  unsigned int used_bytes_0x0c;
  unsigned __int64 field_0x10;
  Node* free_head_0x18;
};

struct Node {
  unsigned __int64 field_0x00;
  unsigned __int64 field_0x08;
  unsigned __int64 field_0x10;
  unsigned __int64 field_0x18;
  Node* children_0x20[9];
  unsigned int count_0x68;
};

void BSTObjectArenaScrapAlloc_Deallocate(Pool* pool, Node* node);

// Releases the node held in *slot together with its children.
int BSTBTreePolicy_ClearNode_BSPointerHandle(Pool* pool, Node** slot, void* context, bool release) {
  Node* node = *slot;
  if (node != nullptr) {
    unsigned int count = node->count_0x68;
    if (count != 0) {
      Node** cursor = node->children_0x20;
      do {
        BSTBTreePolicy_ClearNode_BSPointerHandle(pool, cursor, context, release);
        ++cursor;
      } while (--count != 0);
      BSTBTreePolicy_ClearNode_BSPointerHandle(pool, cursor, context, release);
    }
    if (release) {
      BSTObjectArenaScrapAlloc_Deallocate(pool, node);
      pool->used_bytes_0x0c -= 8;
      *slot = nullptr;
      return 0;
    }
    node->children_0x20[0] = pool->free_head_0x18;
    node->count_0x68 = 0;
    pool->free_head_0x18 = node;
    *slot = nullptr;
    return 0;
  }
  *slot = nullptr;
  return 0;
}
}   // namespace ns_BSTBTreePolicy_ClearNode_BSPointerHandle

// @f4 0x1400a41d0
namespace ns_BSTArray_ConditionalRemove_ExtraLinkedRefChildren {
class BSTArrayBase {
public:
    uint32_t size;
};

extern "C" void BSTArrayBase_MoveItems(BSTArrayBase* arrayBase,
                              void* data,
                              uint32_t dstIndex,
                              uint32_t srcIndex,
                              uint32_t count,
                              uint32_t elemSize);

struct HandleRefObject {
    void* vtable;
    uint32_t refCountAndHandle;
};

struct HandleEntry {
    uint32_t flags;
    HandleRefObject* object;
};

extern "C" HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

struct ObjectRefHandle {
    uint32_t handle;

    bool IsValid() const {
        uint32_t h = handle;
        uint32_t index = h & 0x1FFFFFu;
        const HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        if ((entry.flags & (1u << 26)) != 0 && ((entry.flags ^ h) & 0x03E00000u) == 0) {
            return (entry.object->refCountAndHandle >> 11) == index;
        }
        return false;
    }
};

struct HandleListEntry {
    uint64_t key;
    ObjectRefHandle handle;
    uint32_t flags;
};

struct InvalidHandlePredicate {
    bool operator()(const HandleListEntry& entry) const {
        return !entry.handle.IsValid();
    }
};

template <class T>
class BSTSmallArray {
public:
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        T* heapData;
        T localData[1];
    };
    BSTArrayBase base;

    class Iterator {
    public:
        T* ptr;

        explicit Iterator(T* p) : ptr(p) {}
        Iterator(BSTSmallArray* arr, bool isEnd) {
            if (arr->base.size == 0) {
                ptr = nullptr;
            } else {
                ptr = isEnd ? (arr->Data() + arr->base.size) : arr->Data();
            }
        }
        ~Iterator() {}

        bool operator!=(const Iterator& rhs) const {
            return ptr != rhs.ptr;
        }

        Iterator& operator++() {
            ++ptr;
            return *this;
        }

        T& operator*() const {
            return *ptr;
        }
    };

    __forceinline T* Data() {
        return isLocal ? localData : heapData;
    }

    __forceinline void Clear() {
        if (Data()) {
            base.size = 0;
        }
    }

    template <bool StopOnFirst>
    __forceinline void RemoveIfImpl(InvalidHandlePredicate pred, bool unordered) {
        Iterator it(this, false);
        bool done = false;
        while (!done && it != Iterator(this, true)) {
            if (pred(*it)) {
                if (unordered) {
                    uint32_t idx = static_cast<uint32_t>(it.ptr - Data());
                    uint32_t tailCount = base.size - idx - 1;
                    uint32_t moveCount = (tailCount < 1) ? tailCount : 1;
                    uint32_t srcIdx = base.size - moveCount;
                    BSTArrayBase_MoveItems(&base, Data(), idx, srcIdx, moveCount, sizeof(T));
                    --base.size;
                    it.ptr = (base.size == 0) ? nullptr : (Data() + idx);
                } else {
                    uint32_t idx = static_cast<uint32_t>(it.ptr - Data());
                    if (base.size == 1) {
                        Clear();
                    } else {
                        uint32_t moveCount = base.size - idx - 1;
                        BSTArrayBase_MoveItems(&base, Data(), idx, idx + 1, moveCount, sizeof(T));
                        --base.size;
                    }
                    it.ptr = (base.size == 0) ? nullptr : (Data() + idx);
                }
                if (StopOnFirst) {
                    done = true;
                }
            } else {
                ++it;
            }
        }
    }

    // BSTSmallArray<T, 1>::RemoveIf  // src: reasoned
    void BSTArray_ConditionalRemove_ExtraLinkedRefChildren(InvalidHandlePredicate pred, bool unordered);
};

template <>
void BSTSmallArray<HandleListEntry>::BSTArray_ConditionalRemove_ExtraLinkedRefChildren(InvalidHandlePredicate pred, bool unordered) {
    RemoveIfImpl<false>(pred, unordered);
}
}   // namespace ns_BSTArray_ConditionalRemove_ExtraLinkedRefChildren

// @f4 0x1400a48b0
namespace ns_BSTArray_ConstructItems_BGSLocationRefType {
struct PointerEntry {
    PointerEntry(const PointerEntry& source) : value(source.value) {}
    void* value;
};

void BSTArray_ConstructItems_BGSLocationRefType(BSTArrayHeapAllocator* allocator, uint32_t start, uint32_t count, const PointerEntry* value)
{
    PointerEntry* destination = static_cast<PointerEntry*>(allocator->data) + start;
    if (count) {
        uint64_t remaining = count;
        do {
            new (destination) PointerEntry(*value);
            ++destination;
        } while (--remaining);
    }
}
}   // namespace ns_BSTArray_ConstructItems_BGSLocationRefType

// @f4 0x1400a48e0
namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_ConstructItems_NiAVObject {
struct PointerEntry {
    PointerEntry(const PointerEntry& source) : value(source.value) {}
    void* value;
};

void BSTArray_NiAVObject_BSTArrayHeapAllocator_ConstructItems_NiAVObject(BSTArrayHeapAllocator* allocator, uint32_t start, uint32_t count, const PointerEntry* value)
{
    PointerEntry* destination = static_cast<PointerEntry*>(allocator->data) + start;
    if (count) {
        uint64_t remaining = count;
        do {
            new (destination) PointerEntry(*value);
            ++destination;
        } while (--remaining);
    }
}
}   // namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_ConstructItems_NiAVObject

// @f4 0x1400a4910
namespace ns_BSTArray_TESForm_BSTArrayHeapAllocator_ConstructItems_TESForm {
struct PointerEntry {
    PointerEntry(const PointerEntry& source) : value(source.value) {}
    void* value;
};

void BSTArray_TESForm_BSTArrayHeapAllocator_ConstructItems_TESForm(BSTArrayHeapAllocator* allocator, uint32_t start, uint32_t count, const PointerEntry* value)
{
    PointerEntry* destination = static_cast<PointerEntry*>(allocator->data) + start;
    if (count) {
        uint64_t remaining = count;
        do {
            new (destination) PointerEntry(*value);
            ++destination;
        } while (--remaining);
    }
}
}   // namespace ns_BSTArray_TESForm_BSTArrayHeapAllocator_ConstructItems_TESForm

// @f4 0x1400a4940
namespace ns_BSTArray_BGSKeyword_BSTArrayHeapAllocator_ConstructItems_BGSKeyword {
struct PointerEntry {
    PointerEntry(const PointerEntry& source) : value(source.value) {}
    void* value;
};

void BSTArray_BGSKeyword_BSTArrayHeapAllocator_ConstructItems_BGSKeyword(BSTArrayHeapAllocator* allocator, uint32_t start, uint32_t count, const PointerEntry* value)
{
    PointerEntry* destination = static_cast<PointerEntry*>(allocator->data) + start;
    if (count) {
        uint64_t remaining = count;
        do {
            new (destination) PointerEntry(*value);
            ++destination;
        } while (--remaining);
    }
}
}   // namespace ns_BSTArray_BGSKeyword_BSTArrayHeapAllocator_ConstructItems_BGSKeyword

// @f4 0x1400a4970
namespace ns_BSTArray_ConstructItems_ExtraFollower {
class Actor;
template<unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned value;
};
template<class T, class Handle>
class BSPointerHandle {
public:
    Handle handle;
    BSPointerHandle(const BSPointerHandle& other) : handle(other.handle) {}
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
class ExtraFollower {
public:
    struct FollowerInfo {
        ActorHandle hActor;
        float fIntendedFollowDistance;
    };
};
typedef ExtraFollower::FollowerInfo FollowerInfo;

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0>
    void ConstructItems(unsigned, unsigned, P0);
};

template<> template<>
// src: PC_PDB_2019 0x1400a4970
void BSTArray<FollowerInfo, BSTArrayHeapAllocator>::ConstructItems<const FollowerInfo&>(
    unsigned aiStartIndex, unsigned aiCount, const FollowerInfo& aP0)
{
    FollowerInfo* next = static_cast<FollowerInfo*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) FollowerInfo(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_ExtraFollower

// @f4 0x1400a4b90
namespace ns_BSTArray_CopyTo_ExtraFollower {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown_Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A follower: its actor handle and how far behind it intends to follow.  src: PC_PDB_2019 ExtraFollower::FollowerInfo
struct FollowerInfo {
    FollowerInfo(const FollowerInfo& other) : hActor(other.hActor), fIntendedFollowDistance(other.fIntendedFollowDistance) {}
    FollowerInfo& operator=(const FollowerInfo& other)
    {
        hActor = other.hActor;
        fIntendedFollowDistance = other.fIntendedFollowDistance;
        return *this;
    }

    uint32_t hActor;
    float fIntendedFollowDistance;
};

// A position in the array.
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(FollowerInfo* item) : item(item) {}
    FollowerInfo& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    FollowerInfo* item;
};

class Unknown_Array;

bool BSTArray_ExtraFollower_FollowerInfo_BSTArrayHeapAllocator_SetSize(Unknown_Array* array, uint32_t size);

// A BSTArray of followers on the heap allocator.  src: PC_PDB_2019 0x1400a4b90
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown_Iterator begin()
    {
        FollowerInfo* first = nullptr;
        if (size) {
            first = static_cast<FollowerInfo*>(data);
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end()
    {
        FollowerInfo* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<FollowerInfo*>(data) + size;
        }
        return Unknown_Iterator(last);
    }

    FollowerInfo& operator[](uint32_t index) { return static_cast<FollowerInfo*>(data)[index]; }

    // Copies every item of this array into arDestArray; false when arDestArray cannot grow.
    bool BSTArray_CopyTo_ExtraFollower(Unknown_Array& arDestArray);
};

// src: PC_PDB_2019 0x1400a4b90
bool Unknown_Array::BSTArray_CopyTo_ExtraFollower(Unknown_Array& arDestArray)
{
    if (arDestArray.size >= size) {
        uint32_t index = 0;
        for (auto& item : *this) {
            arDestArray[index++] = item;
        }
        BSTArray_ExtraFollower_FollowerInfo_BSTArrayHeapAllocator_SetSize(&arDestArray, size);
        return true;
    } else {
        if (arDestArray.capacity < size) {
            Unknown_Functor functor;
            functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
            functor.allocator = &arDestArray;
            if (!BSTArrayBase_SetAllocSize(&arDestArray, functor, arDestArray.capacity, size, sizeof(FollowerInfo))) {
                return false;
            }
        }
        uint32_t index = 0;
        uint32_t oldSize = arDestArray.size;
        for (auto& item : *this) {
            if (index < oldSize) {
                arDestArray[index++] = item;
            } else {
                Unknown_Functor functor;
                functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
                functor.allocator = &arDestArray;
                uint32_t added = arDestArray.AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), arDestArray.capacity, sizeof(FollowerInfo));
                functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
                if (added != 0xffffffff) {
                    new (&arDestArray[added]) FollowerInfo(item);
                }
            }
        }
    }
    return true;
}
}   // namespace ns_BSTArray_CopyTo_ExtraFollower

// @f4 0x1400a4d20
namespace ns_BSTArray_CopyTo_SubGraphData {
void BSTArray_AppendTo_SubGraphData(void*, void*);
void BSTObjectArena_SubGraphData_BSTObjectArenaScrapAlloc_32_Clear(void*, int);

void BSTArray_CopyTo_SubGraphData(void* apArg1, void* apArg2)
{
    BSTObjectArena_SubGraphData_BSTObjectArenaScrapAlloc_32_Clear(apArg2, 0);
    BSTArray_AppendTo_SubGraphData(apArg1, apArg2);
}
}   // namespace ns_BSTArray_CopyTo_SubGraphData

// @f4 0x1400a4d50
namespace ns_BSTArray_CopyTo_SubgraphHandle_8 {
struct SubgraphHandle
{
    SubgraphHandle& operator=(const SubgraphHandle& arOther)
    {
        uiValue = arOther.uiValue;
        return *this;
    }

    uint64_t uiValue;
};

template <class T, class Allocator>
class BSTArray;

template <class T, int N>
class BSTArray<T, BSTSmallArrayHeapAllocator<N> > : public BSTSmallArrayHeapAllocator<N>, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    uint32_t QAllocFlags() const { return *reinterpret_cast<const uint32_t*>(this->ExtendedBuffer); }
    uint32_t QCapacity() const { return QAllocFlags() & 0x7FFFFFFF; }
    T* QData() { return (QAllocFlags() & 0x80000000) ? reinterpret_cast<T*>(this->ExtendedBuffer + 8) : *reinterpret_cast<T**>(this->ExtendedBuffer + 8); }
    const T* QData() const { return (QAllocFlags() & 0x80000000) ? reinterpret_cast<const T*>(this->ExtendedBuffer + 8) : *reinterpret_cast<T* const*>(this->ExtendedBuffer + 8); }

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : QData()); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : QData() + size); }
    T& operator[](uint32_t auiIndex) { return QData()[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x1400a4d50
template <>
template <>
bool BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<8> >::CopyTo<SubgraphHandle, BSTSmallArrayHeapAllocator<16> >(BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<16> >& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.QCapacity();
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> >(&arDestArray), uiCapacity, size, sizeof(SubgraphHandle)))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
            for (auto& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace ns_BSTArray_CopyTo_SubgraphHandle_8

// @f4 0x1400a4ed0
namespace ns_BSTArray_CopyTo_BSFixedString_32 {
// src: PC_PDB_2019 0x1400a4ed0
// BSTArray<BSFixedString, BSTArrayHeapAllocator>::CopyTo<BSFixedString, BSTObjectArenaScrapAlloc, 32>
// (Shared/ExtraData/ExtraDataList.cpp): empties the destination arena, then appends this array's strings to it.

// src: modding community (BSFixedString)
class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

// src: PC_PDB_2019 (BSTObjectArenaScrapAlloc)
struct BSTObjectArenaScrapAlloc
{
    void* pScrapHeap;   // 00
};

// src: PC_PDB_2019 (BSTObjectArena<T, Allocator, N>: a queue of T kept in pages of N items)
template <class T, class Allocator, unsigned int N>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        T Items[N];      // 000
        Page* pNext;     // N * sizeof(T)
    };

    __forceinline void Clear()
    {
        while (Size) {
            ((T*)pCurrHeadPos)->~T();
            Page* pPage = pHead;
            pCurrHeadPos += sizeof(T);
            if (pCurrHeadPos >= (char*)&pPage->pNext)
                ReleaseHeadPage(pPage);
            --Size;
        }
        while (pHead)
            ReleaseHeadPage(pHead, pHead->pNext);
        ppTail = &pHead;
        pCurr = 0;
        pCurrAddPos = 0;
        pCurrHeadPos = 0;
    }

private:
    void ReleaseHeadPage(Page* pPage)
    {
        ReleaseHeadPage(pPage, pPage->pNext);
    }

    void ReleaseHeadPage(Page* pPage, Page* pNext)
    {
        if (pPage == pCurr) {
            pCurrAddPos = 0;
            pCurrHeadPos = 0;
            ppTail = &pHead;
            pCurr = 0;
        } else {
            pCurrHeadPos = (char*)pNext;
        }
        pPage->pNext = pAvail;
        pAvail = pHead;
        pHead = pNext;
    }

public:
    Page* pHead;            // 08
    Page** ppTail;          // 10
    Page* pCurr;            // 18
    Page* pAvail;           // 20
    char* pCurrAddPos;      // 28
    char* pCurrHeadPos;     // 30
    unsigned int Size;      // 38
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>, reduced)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class U, class ArenaAllocator, unsigned int N>
    bool AppendTo(BSTObjectArena<U, ArenaAllocator, N>& arDestObjectArena) const;

    template <class U, class ArenaAllocator, unsigned int N>
    bool CopyTo(BSTObjectArena<U, ArenaAllocator, N>& arDestObjectArena) const
    {
        arDestObjectArena.Clear();
        return AppendTo(arDestObjectArena);
    }
};

template bool BSTArray<BSFixedString, BSTArrayHeapAllocator>::CopyTo<BSFixedString, BSTObjectArenaScrapAlloc, 32>(
    BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& arDestObjectArena) const;
}   // namespace ns_BSTArray_CopyTo_BSFixedString_32

// @f4 0x1400a4fd0
namespace ns_BSTObjectArena_CopyTo_NiAVObject {
class NiAVObject;
class ScrapHeap;

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayBase::SetAllocSize.  src: f4decomp_symbols.json
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, const Unknown_Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A BSTArray<NiAVObject*, BSTArrayHeapAllocator>.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // src: f4decomp_symbols.json (BSTArray<NiAVObject*,BSTArrayHeapAllocator>::SetSize)
    bool BSTArray_NiAVObject_BSTArrayHeapAllocator_SetSize_ExtraDataList(uint32_t auiSize);

    uint32_t GetSize() const { return size; }
    void Add(NiAVObject* const& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(NiAVObject*));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            NiAVObject** pSlot = static_cast<NiAVObject**>(data) + index;
            if (pSlot) {
                *pSlot = item;
            }
        }
    }
    bool SetAllocSize(uint32_t auiSize)
    {
        if (capacity < auiSize) {
            Unknown_Functor functor;
            functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
            functor.allocator = this;
            return BSTArrayBase_SetAllocSize(this, functor, capacity, auiSize, sizeof(NiAVObject*));
        }
        return true;
    }
    NiAVObject*& operator[](uint32_t auiIndex) { return static_cast<NiAVObject**>(data)[auiIndex]; }
};

// The scrap-heap allocator of an object arena.  src: PC_PDB_2019 BSTObjectArenaScrapAllocBase
class BSTObjectArenaScrapAllocBase {
public:
    ScrapHeap* pScrapHeap;
};

// src: PC_PDB_2019 BSTObjectArenaScrapAlloc
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
};

// BSTObjectArena<NiAVObject*, BSTObjectArenaScrapAlloc, 32>: objects kept in pages of 32.
// src: PC_PDB_2019 0x1400a4fd0
class Unknown_Arena : public BSTObjectArenaScrapAlloc {
public:
    // src: PC_PDB_2019 (BSTObjectArena<...>::Page)
    struct Page {
        NiAVObject* cBuffer[32];
        Page* pNext;
    };

    // A position in the arena: the item and its page.
    class const_iterator {
    public:
        const_iterator(NiAVObject** apPos, Page* apPage) : pPos(apPos), pPage(apPage) {}

        NiAVObject* const& operator*() const { return *pPos; }
        const_iterator& operator++()
        {
            NiAVObject** pEnd = pPage->cBuffer + 32;
            ++pPos;
            if (pPos >= pEnd) {
                pPage = pPage->pNext;
                if (pPage) {
                    pPos = pPage->cBuffer;
                }
            }
            return *this;
        }
        bool operator!=(const const_iterator& other) const { return pPos != other.pPos; }

        NiAVObject** pPos;
        Page* pPage;
    };

    const_iterator end() const
    {
        NiAVObject** pPos = pCurrAddPos;
        if (pCurr && pPos >= pCurr->cBuffer + 32) {
            Page* pNext = pCurr->pNext;
            if (pNext) {
                pPos = pNext->cBuffer;
            }
        }
        return const_iterator(pPos, nullptr);
    }
    const_iterator begin() const
    {
        return pCurrHeadPos == pCurrAddPos ? end() : const_iterator(pHead ? pCurrHeadPos : nullptr, pHead);
    }

    // Copies every object of the arena into arDestArray; false when arDestArray cannot grow.
    bool BSTObjectArena_CopyTo_NiAVObject(Unknown_Array& arDestArray) const;

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    NiAVObject** pCurrAddPos;
    NiAVObject** pCurrHeadPos;
    uint32_t Size;
};

bool Unknown_Arena::BSTObjectArena_CopyTo_NiAVObject(Unknown_Array& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.GetSize() >= Size) {
        uint32_t i = 0;
        for (const_iterator it = begin(), last = end(); it != last; ++it) {
            arDestArray[i++] = *it;
        }
        arDestArray.BSTArray_NiAVObject_BSTArrayHeapAllocator_SetSize_ExtraDataList(Size);
        bResult = true;
    } else if (arDestArray.SetAllocSize(Size)) {
        uint32_t i = 0;
        uint32_t uiOldSize = arDestArray.GetSize();
        for (const_iterator it = begin(), last = end(); it != last; ++it) {
            if (i < uiOldSize) {
                arDestArray[i++] = *it;
            } else {
                arDestArray.Add(*it);
            }
        }
        bResult = true;
    }
    return bResult;
}
}   // namespace ns_BSTObjectArena_CopyTo_NiAVObject

// @f4 0x1400a5250
namespace ns_Find_BGSLocationRefType_ArrayEqualFunctor_BSTArray_ExtraDataList {
struct BGSLocationRefType;  // BGSLocationRefType

// BSTArray<BGSLocationRefType*, BSTArrayHeapAllocator>
struct BGSLocationRefTypePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BGSLocationRefType*, BGSLocationRefType*>: tells whether two items are the same.
struct BGSLocationRefTypeEqualFunctor {
    bool operator()(const BGSLocationRefType* a, const BGSLocationRefType* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_BGSLocationRefType_ArrayEqualFunctor_BSTArray_ExtraDataList(BGSLocationRefTypePtrArray& array, BGSLocationRefType*& key, uint32_t start, BGSLocationRefTypeEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BGSLocationRefType**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSLocationRefType_ArrayEqualFunctor_BSTArray_ExtraDataList

// @f4 0x1400a52a0
namespace ns_Find_BGSLocationRefType_ArrayEqualFunctor_BSTArray_ExtraDataList_2 {
struct BGSLocationRefType;  // BGSLocationRefType

// BSTArray<BGSLocationRefType*, BSTArrayHeapAllocator>
struct BGSLocationRefTypePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BGSLocationRefType*, BGSLocationRefType*>: tells whether two items are the same.
struct BGSLocationRefTypeEqualFunctor {
    bool operator()(const BGSLocationRefType* a, const BGSLocationRefType* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_BGSLocationRefType_ArrayEqualFunctor_BSTArray_ExtraDataList_2(BGSLocationRefTypePtrArray& array, BGSLocationRefType*& key, uint32_t start, BGSLocationRefTypeEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BGSLocationRefType**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSLocationRefType_ArrayEqualFunctor_BSTArray_ExtraDataList_2

// @f4 0x1400a52f0
namespace ns_Find_BGSLocationRefType_BSTArrayHeapAllocator_BGSLocationRefType_ExtraDataList {
struct BGSLocationRefType;  // BGSLocationRefType

// BSTArray<BGSLocationRefType*, BSTArrayHeapAllocator>
struct BGSLocationRefTypePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BGSLocationRefType_BSTArrayHeapAllocator_BGSLocationRefType_ExtraDataList(BGSLocationRefTypePtrArray& array, BGSLocationRefType*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BGSLocationRefType**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSLocationRefType_BSTArrayHeapAllocator_BGSLocationRefType_ExtraDataList

// @f4 0x1400a5340
namespace ns_Find_BGSLocationRefType_BSTArrayHeapAllocator_BGSLocationRefType_ExtraDataList_2 {
struct BGSLocationRefType;  // BGSLocationRefType

// BSTArray<BGSLocationRefType*, BSTArrayHeapAllocator>
struct BGSLocationRefTypePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BGSLocationRefType_BSTArrayHeapAllocator_BGSLocationRefType_ExtraDataList_2(BGSLocationRefTypePtrArray& array, BGSLocationRefType*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BGSLocationRefType**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSLocationRefType_BSTArrayHeapAllocator_BGSLocationRefType_ExtraDataList_2

// @f4 0x1400a5390
namespace ns_Find_TESForm_ExtraDataList {
struct TESForm;  // TESForm

// BSTArray<TESForm*, BSTArrayHeapAllocator>
struct TESFormPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<TESForm*, TESForm*>: tells whether two items are the same.
struct TESFormEqualFunctor {
    bool operator()(const TESForm* a, const TESForm* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESForm_ExtraDataList(TESFormPtrArray& array, TESForm*& key, uint32_t start, TESFormEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<TESForm**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESForm_ExtraDataList

// @f4 0x1400a53e0
namespace ns_Find_TESForm_BSTArrayHeapAllocator_TESForm_ExtraDataList {
struct TESForm;  // TESForm

// BSTArray<TESForm*, BSTArrayHeapAllocator>
struct TESFormPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_TESForm_BSTArrayHeapAllocator_TESForm_ExtraDataList(TESFormPtrArray& array, TESForm*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<TESForm**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESForm_BSTArrayHeapAllocator_TESForm_ExtraDataList

// @f4 0x1400a5430
namespace ns_Find_BGSKeyword_ExtraDataList {
struct BGSKeyword;  // BGSKeyword

// BSTArray<BGSKeyword*, BSTArrayHeapAllocator>
struct BGSKeywordPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BGSKeyword*, BGSKeyword*>: tells whether two items are the same.
struct BGSKeywordEqualFunctor {
    bool operator()(const BGSKeyword* a, const BGSKeyword* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_BGSKeyword_ExtraDataList(BGSKeywordPtrArray& array, BGSKeyword*& key, uint32_t start, BGSKeywordEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BGSKeyword**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSKeyword_ExtraDataList

// @f4 0x1400a5480
namespace ns_Find_BGSKeyword_BSTArrayHeapAllocator_BGSKeyword_ExtraDataList {
struct BGSKeyword;  // BGSKeyword

// BSTArray<BGSKeyword*, BSTArrayHeapAllocator>
struct BGSKeywordPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BGSKeyword_BSTArrayHeapAllocator_BGSKeyword_ExtraDataList(BGSKeywordPtrArray& array, BGSKeyword*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BGSKeyword**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSKeyword_BSTArrayHeapAllocator_BGSKeyword_ExtraDataList

// @f4 0x1400a54d0
namespace ns_Find_BGSRefAliasInstanceData {
uint32_t Find_BGSRefAliasInstanceData(uint8_t* arr, const uint64_t* key, uint32_t start)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arr + 0x10);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = start; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint8_t* p = *reinterpret_cast<const uint8_t* const*>(arr) + i * 0x18ULL;
        if (*reinterpret_cast<const uint64_t*>(p + 8) == *key) {
            idx = i;
        }
    }
    return idx;
}
}   // namespace ns_Find_BGSRefAliasInstanceData

// @f4 0x1400a5520
namespace ns_Find_ExtraFollower {
// Linear search of a dynamic array of 8-byte entries for a 32-bit key held in
// each entry's first field, returning its index or -1.
// src: reasoned name (shape found on 530 template instantiations)

struct Entry {
    uint32_t value;
    uint32_t unknown4;
};

struct Arr : BSTArrayHeapAllocator, BSTArrayBase {};

int Find_ExtraFollower(const Arr* self, const uint32_t* key, uint32_t start)
{
    int index = -1;
    for (uint32_t i = start; i < self->size && index == -1; ++i) {
        if (((const Entry*)self->data)[i].value == *key)
            index = i;
    }
    return index;
}
}   // namespace ns_Find_ExtraFollower

// @f4 0x1400a5570
namespace ns_Find_ExtraLinkedRefChildren_LinkedRefChild_ArrayEqualFunctor {
// A key: an object pointer and a 32-bit discriminator.
struct PairKey
{
    void* object;
    uint32_t id;
};

// An array that keeps one entry inline; bit 31 of the capacity word says the inline slot is in use.
struct SmallPairKeyArray
{
    uint32_t capacity;
    union
    {
        PairKey* heapData;
        PairKey localData[1];
    };
    uint32_t size;

    uint32_t Find_ExtraLinkedRefChildren_LinkedRefChild_ArrayEqualFunctor(const PairKey& key, uint32_t start) const;
};

// Returns the index of the first entry from start on that equals key, or -1.
uint32_t SmallPairKeyArray::Find_ExtraLinkedRefChildren_LinkedRefChild_ArrayEqualFunctor(const PairKey& key, uint32_t start) const
{
    uint32_t found = (uint32_t)-1;
    for (uint32_t i = start; i < size && found == (uint32_t)-1; ++i)
    {
        const PairKey* data = (capacity & 0x80000000) ? localData : heapData;
        if (data[i].object == key.object && data[i].id == key.id)
            found = i;
    }
    return found;
}
}   // namespace ns_Find_ExtraLinkedRefChildren_LinkedRefChild_ArrayEqualFunctor

// @f4 0x1400a55e0
namespace ns_Find_ExtraLinkedRefChildren_LinkedRefChild_BSTSmallArrayHeapAllocator {
struct HandleKey {
    bool operator==(const HandleKey& other) const { return object == other.object && id == other.id; }

    void* object;
    uint32_t id;
};

struct HandleKeySmallArray {
    uint32_t Find_ExtraLinkedRefChildren_LinkedRefChild_BSTSmallArrayHeapAllocator(const HandleKey& key) const;

    const HandleKey* GetData() const {
        return (capacityAndFlags & 0x80000000) ? reinterpret_cast<const HandleKey*>(&storage) : *reinterpret_cast<HandleKey* const*>(&storage);
    }

    uint32_t capacityAndFlags;
    uint32_t unk04;
    uint8_t storage[0x10];
    uint32_t size;
};

// The index of the key, or -1.
uint32_t HandleKeySmallArray::Find_ExtraLinkedRefChildren_LinkedRefChild_BSTSmallArrayHeapAllocator(const HandleKey& key) const {
    uint32_t index = 0xffffffff;
    for (uint32_t i = 0; i < size; ++i) {
        if (index != 0xffffffff) {
            break;
        }
        const HandleKey* data = (capacityAndFlags & 0x80000000) ? reinterpret_cast<const HandleKey*>(&storage) : *reinterpret_cast<HandleKey* const*>(&storage);
        if (data[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_ExtraLinkedRefChildren_LinkedRefChild_BSTSmallArrayHeapAllocator

// @f4 0x1400a5730
namespace ns_BSTArray_ForEach_lambda_017f9f11 {
struct Array
{
    uint32_t flags;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t count;
    uint32_t unk1c;

    void* data()
    {
        if (flags & 0x80000000)
            return &unk08;
        return (void*)unk08;
    }
};

struct Element
{
    void* unk00;
    void* unk08;
};

struct Holder
{
    void** unk00;
    void* unk08;
    uint8_t* unk10;
};

void* ExtraLinkedRef_GetReferenceFromData(void* a, void* b, uint8_t c);
void ExtraDataList_SetLinkedRefData(void* a, void* b, void* c, bool d);

int BSTArray_ForEach_lambda_017f9f11(Array* array, Holder* holder)
{
    Element* begin;
    uint32_t count = array->count;
    if (count == 0) {
        begin = 0;
    } else {
        begin = (Element*)array->data();
    }

    Element* end = 0;
    if (count != 0) {
        end = (Element*)((uint64_t)count * 16 + (uint64_t)array->data());
    }

    while (begin != end) {
        uint8_t flag = *holder->unk10;
        void* result = ExtraLinkedRef_GetReferenceFromData(holder->unk08, begin, flag);
        void* target = *holder->unk00;
        void* ref = begin->unk00;
        ExtraDataList_SetLinkedRefData(target, result, ref, false);
        ++begin;
    }
    return 1;
}
}   // namespace ns_BSTArray_ForEach_lambda_017f9f11

// @f4 0x1400a57e0
namespace ns_BSTArray_ForEach_lambda_1b8f1074 {
struct Elem {
    void* record;
    uint64_t extra;
};

struct Arr {
    uint32_t flags;
    uint32_t pad0;
    void* data;
    uint64_t pad1;
    uint32_t count;
    uint32_t pad2;
};

struct Handler {
    void* lookup;
    void* table;
};

struct Big {
    uint8_t pad[0x100];
    void* field100;
};

struct Ctx {
    Handler* handler;
    void* search;
    uint8_t* flagByte;
};

void* ExtraLinkedRef_GetReferenceFromData(void* a, Elem* e, uint8_t b);
void* ExtraDataList_GetLinkedRef(void* a, void* b, bool c);
void ExtraDataList_RemoveLinkedRefChild(void* a, uint32_t* b, void* c);

int FUN_0x(Arr* arr, Ctx* ctx)
{
    uint32_t n = arr->count;
    Elem* begin;
    if (n == 0) {
        begin = 0;
    } else if ((arr->flags & 0x80000000u) != 0) {
        begin = (Elem*)((char*)arr + 8);
    } else {
        begin = (Elem*)arr->data;
    }

    Elem* end = 0;
    if (n != 0) {
        void* base;
        if ((arr->flags & 0x80000000u) != 0) {
            base = (char*)arr + 8;
        } else {
            base = arr->data;
        }
        end = (Elem*)((char*)base + (size_t)n * sizeof(Elem));
    }

    for (Elem* it = begin; it != end; ++it) {
        void* p1 = ExtraLinkedRef_GetReferenceFromData(ctx->search, it, *ctx->flagByte);
        void* rec = it->record;
        Handler* h = ctx->handler;
        if (p1 != 0) {
            void* p2 = ExtraDataList_GetLinkedRef(h->lookup, rec, true);
            if (p2 != p1) {
                uint32_t v = *(uint32_t*)h->table;
                Big* big = (Big*)p1;
                ExtraDataList_RemoveLinkedRefChild(big->field100, &v, rec);
            }
        }
    }
    return 1;
}
}   // namespace ns_BSTArray_ForEach_lambda_1b8f1074

// @f4 0x1400a58c0
namespace ns_BSTArray_ForEach_lambda_348cf5da {
namespace BSContainer {
enum ForEachResult : int32_t {
    kStop = 0,
    kContinue = 1
};
}

class TESObjectREFR;
struct LinkedRefSearchFunctor;

struct ExtraLinkedRef {
    struct LinkedRef {
        void* reference;
        void* keyword;
    };

protected:
    friend struct LinkedRefSearchFunctor;
    TESObjectREFR* GetReferenceFromData(const LinkedRef& entry, bool warn) const;
};

struct LinkedRefSearchData {
    bool* found;
    TESObjectREFR* wanted;
    void** outReference;
};

struct LinkedRefSearchFunctor {
    LinkedRefSearchData* data;
    const ExtraLinkedRef* owner;
    const bool* warn;

    BSContainer::ForEachResult operator()(const ExtraLinkedRef::LinkedRef& entry) const {
        TESObjectREFR* ref = owner->GetReferenceFromData(entry, *warn);
        LinkedRefSearchData* searchData = data;
        if (ref == searchData->wanted) {
            if (searchData->outReference != 0) {
                *searchData->outReference = entry.reference;
            }
            *searchData->found = true;
        }
        return *searchData->found ? BSContainer::kStop : BSContainer::kContinue;
    }
};

template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() {
        if ((capacity & 0x80000000u) != 0) {
            return local;
        }
        return heap;
    }

    uint32_t capacity;
    uint32_t pad04;
    union {
        void* heap;
        uint8_t local[LocalSize];
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin() {
        if (size == 0) {
            return 0;
        }
        return static_cast<T*>(Allocator::GetData());
    }

    T* end() {
        if (size == 0) {
            return 0;
        }
        return static_cast<T*>(Allocator::GetData()) + size;
    }

    BSContainer::ForEachResult ForEach(const LinkedRefSearchFunctor& functor);
};

BSContainer::ForEachResult BSTArray<ExtraLinkedRef::LinkedRef, BSTSmallArrayHeapAllocator<16> >::ForEach(
    const LinkedRefSearchFunctor& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (ExtraLinkedRef::LinkedRef* it = begin(), *last = end(); it != last; ++it) {
        result = functor(*it);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_348cf5da

// @f4 0x1400a5990
namespace ns_InitActionI_ForEach_lambda_6300ceb8 {
// Stand-in for a list node: the call goes through the sixth virtual slot and the forward
// link sits right after the table pointer.
class ListNode
{
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28(void* value);

    ListNode* next;
};

// Hands the value held by the caller's pointer to every node of the list.
void InitActionI_ForEach_lambda_6300ceb8(ListNode* node, void** value)
{
    while (node)
    {
        node->Unk28(*value);
        node = node->next;
    }
}
}   // namespace ns_InitActionI_ForEach_lambda_6300ceb8

// @f4 0x1400a59e0
namespace ns_BSTArray_ForEach_lambda_64c9473d {
struct Entry
{
    void* object;
    uint64_t metadata;
};
struct EntryArray
{
    uint32_t capacityAndFlags;
    union
    {
        Entry localEntry;
        Entry* allocation;
    };
    uint32_t count;

    Entry* Data()
    {
        return capacityAndFlags & 0x80000000u ? &localEntry : allocation;
    }
};
struct Visitor;
uint32_t ExtraDataList_lambda_64c9473d_operator_call(Visitor* visitor, Entry* entry);

uint32_t BSTArray_ForEach_lambda_64c9473d(EntryArray* entries, Visitor* visitor)
{
    Entry* current = entries->count == 0 ? 0 : entries->Data();
    Entry* end = 0;
    if (entries->count != 0)
        end = entries->Data() + entries->count;
    uint32_t result = 1;
    for (; current != end; ++current)
    {
        result = ExtraDataList_lambda_64c9473d_operator_call(visitor, current);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_64c9473d

// @f4 0x1400a5a80
namespace ns_BSTArray_ForEach_lambda_6accfa94 {
struct Target;
struct Lookup;

// An entry of the array: sixteen bytes.
struct Entry
{
    uint64_t unk00;
    uint64_t unk08;
};

// A small array: capacity word with the inline flag, inline storage or heap block, then the count.
struct SmallArray
{
    uint32_t capacityAndStorage; // 0x00
    uint32_t unk04;              // 0x04
    union
    {
        void* heapEntries;
        uint64_t inlineStorage[2];
    };                           // 0x08
    uint32_t count;              // 0x18

    Entry* begin()
    {
        if (!count)
            return 0;
        if (capacityAndStorage & 0x80000000)
            return (Entry*)inlineStorage;
        return (Entry*)heapEntries;
    }

    Entry* end()
    {
        if (!count)
            return 0;
        Entry* entries;
        if (capacityAndStorage & 0x80000000)
            entries = (Entry*)inlineStorage;
        else
            entries = (Entry*)heapEntries;
        return entries + count;
    }
};

struct Resolved
{
    uint8_t unk00[0x100];
    void* unk100;
};

struct Context
{
    Target** target; // 0x00
    Lookup* lookup;  // 0x08
    uint8_t* mode;             // 0x10
};

Resolved* ExtraLinkedRef_GetReferenceFromData(Lookup* lookup, Entry* entry, uint8_t mode);
uint32_t* TESObjectREFR_GetHandle(Target* target, uint32_t* handle);
void ExtraDataList_RemoveLinkedRefChild(void* owner, uint32_t* handle, uint32_t flags);

int BSTArray_ForEach_lambda_6accfa94(SmallArray* self, Context* context)
{
    Entry* it = self->begin();
    Entry* end = self->end();
    for (; it != end; ++it)
    {
        Resolved* resolved = ExtraLinkedRef_GetReferenceFromData(context->lookup, it, *context->mode);
        Target** targetSlot = context->target;
        if (resolved)
        {
            void* owner = resolved->unk100;
            uint32_t handle;
            ExtraDataList_RemoveLinkedRefChild(owner, TESObjectREFR_GetHandle(*targetSlot, &handle), 0);
        }
    }
    return 1;
}
}   // namespace ns_BSTArray_ForEach_lambda_6accfa94

// @f4 0x1400a5c10
namespace ns_BSTArray_ForEach_lambda_ca04d696 {
struct Target;
struct Lookup;

// An entry of the array: sixteen bytes.
struct Entry
{
    uint64_t unk00;
    uint64_t unk08;
};

// A small array: capacity word with the inline flag, inline storage or heap block, then the count.
struct SmallArray
{
    uint32_t capacityAndStorage; // 0x00
    uint32_t unk04;              // 0x04
    union
    {
        void* heapEntries;
        uint64_t inlineStorage[2];
    };                           // 0x08
    uint32_t count;              // 0x18

    Entry* begin()
    {
        if (!count)
            return 0;
        if (capacityAndStorage & 0x80000000)
            return (Entry*)inlineStorage;
        return (Entry*)heapEntries;
    }

    Entry* end()
    {
        if (!count)
            return 0;
        Entry* entries;
        if (capacityAndStorage & 0x80000000)
            entries = (Entry*)inlineStorage;
        else
            entries = (Entry*)heapEntries;
        return entries + count;
    }
};

struct Resolved
{
    uint8_t unk00[0x100];
    void* unk100;
};

struct Context
{
    Target** target; // 0x00
    Lookup* lookup;  // 0x08
    uint8_t* mode;             // 0x10
};

Resolved* ExtraLinkedRef_GetReferenceFromData(Lookup* lookup, Entry* entry, uint8_t mode);
uint32_t* TESObjectREFR_GetHandle(Target* target, uint32_t* handle);
void ExtraDataList_AddLinkedRefChild(void* owner, uint32_t* handle, uint64_t value);

int BSTArray_ForEach_lambda_ca04d696(SmallArray* self, Context* context)
{
    Entry* it = self->begin();
    Entry* end = self->end();
    for (; it != end; ++it)
    {
        Resolved* resolved = ExtraLinkedRef_GetReferenceFromData(context->lookup, it, *context->mode);
        uint64_t value = it->unk00;
        Target** targetSlot = context->target;
        if (resolved)
        {
            void* owner = resolved->unk100;
            uint32_t handle;
            ExtraDataList_AddLinkedRefChild(owner, TESObjectREFR_GetHandle(*targetSlot, &handle), value);
        }
    }
    return 1;
}
}   // namespace ns_BSTArray_ForEach_lambda_ca04d696

// @f4 0x1400a5ce0
namespace ns_BSTArray_ForEach_lambda_f18c530f {
struct Entry
{
    uint64_t key;
    uint64_t value;
};

struct EntryList
{
    uint32_t capacityAndFlags;      // 0x00
    uint32_t pad04;
    union
    {
        Entry local[1];   // 0x08
        Entry* heap;
    } storage;
    uint32_t size;                  // 0x18

    Entry* data()
    {
        return (capacityAndFlags & 0x80000000) ? storage.local : storage.heap;
    }
    Entry* begin() { return size == 0 ? 0 : data(); }
    Entry* end() { return size == 0 ? 0 : data() + size; }
};

struct Source
{
    char pad[0x100];
    void* target;
};

struct Context
{
    void* first;            // 0x00
    void* second;           // 0x08
    uint8_t* flag;          // 0x10
};

Source* ExtraLinkedRef_GetReferenceFromData(void* owner, Entry* entry, uint32_t flag);
void* TESObjectREFR_GetHandle(void* owner, void* tmp);
void ExtraDataList_AddLinkedRefChild(void* target, void* value, uint64_t key);

int BSTArray_ForEach_lambda_f18c530f(EntryList* list, Context* ctx)
{
    Entry* it = list->begin();
    Entry* last = list->end();
    for (; it != last; ++it)
    {
        Source* src = ExtraLinkedRef_GetReferenceFromData(ctx->second, it, *ctx->flag);
        uint64_t key = it->key;
        void* first = ctx->first;
        if (src)
        {
            char tmp[8];
            void* target = src->target;
            void* v = TESObjectREFR_GetHandle(*(void**)first, tmp);
            ExtraDataList_AddLinkedRefChild(target, v, key);
        }
    }
    return 1;
}
}   // namespace ns_BSTArray_ForEach_lambda_f18c530f

// @f4 0x1400a5db0
namespace ns_BSTArray_ForEach_lambda_fd7f5e64 {
namespace BSContainer {
// src: PDB 1.10.155 (BSVisit::BSVisitControl)
enum ForEachResult {
    kStop = 0,
    kContinue = 1,
};
}

struct BGSKeyword;     // src: PDB 1.10.155
struct TESObjectREFR;  // src: PDB 1.10.155
struct ExtraDataList;  // src: PDB 1.10.155

// One linked-reference entry.  src: PDB 1.10.155 ExtraLinkedRef::LinkedRef
struct LinkedRef {
    BGSKeyword* pKeyword;  // +0x00
    char pad[8];           // +0x08
};

// A 4-byte typed reference handle.  src: PDB 1.10.155
struct RefHandle {
    unsigned int iBits;
};

// The closure captured by the cleanup lambda.  src: PDB 1.10.155
struct ForEachLambda {
    struct OwnerInfo* arFunc;  // +0x00
    void* context;             // +0x08
    const bool* abWarn;        // +0x10
};

struct OwnerInfo {
    TESObjectREFR* apOwner;  // +0x00
};

struct TESObjectREFR {
    char pad[0x100];
    ExtraDataList* spExtraList;  // +0x100
};

// BSTArray<ExtraLinkedRef::LinkedRef,BSTSmallArrayHeapAllocator<16>>  src: PDB 1.10.155
struct LinkedRefArray {
    unsigned int flags;  // +0x00, bit 0x80000000 selects the internal buffer
    unsigned int pad0;   // +0x04
    union {
        LinkedRef* pExternal;   // +0x08
        LinkedRef internal[1];  // +0x08, 16 bytes of inline storage
    };
    unsigned int size;  // +0x18
    unsigned int pad1;  // +0x1C

    LinkedRef* data()
    {
        return (flags & 0x80000000u) ? internal : pExternal;
    }

    LinkedRef* begin()
    {
        if (size == 0)
            return nullptr;
        return (flags & 0x80000000u) ? internal : pExternal;
    }

    LinkedRef* end()
    {
        LinkedRef* p = nullptr;
        if (size != 0)
            p = data() + size;
        return p;
    }
};

extern TESObjectREFR* ExtraLinkedRef_GetReferenceFromData(void* context, const LinkedRef* ref, bool warn);
extern bool ExtraLinkedRef_IsTransientLinkedRefKeyword(BGSKeyword* keyword);
extern RefHandle* TESObjectREFR_GetHandle(TESObjectREFR* ref, RefHandle* out);
extern void ExtraDataList_RemoveLinkedRefChild(ExtraDataList* pExtraList, RefHandle* handle, void* arg);
extern void ExtraDataList_RemovePromotedRefOwner(ExtraDataList* pExtraList, TESObjectREFR* owner);

// BSTArray<ExtraLinkedRef::LinkedRef,BSTSmallArrayHeapAllocator<16> >::ForEach<<lambda_fd7f5e64f338004bc8004a46cf42557e> >  // src: PC_PDB_2019 0x1400a5db0
BSContainer::ForEachResult BSTArray_ForEach_lambda_fd7f5e64(LinkedRefArray* pArray, const ForEachLambda* functor)
{
    for (LinkedRef* it = pArray->begin(), *itEnd = pArray->end(); it != itEnd; ++it)
    {
        TESObjectREFR* ref = ExtraLinkedRef_GetReferenceFromData(functor->context, it, *functor->abWarn);
        OwnerInfo* arFunc = functor->arFunc;
        if (ref != nullptr)
        {
            if (!ExtraLinkedRef_IsTransientLinkedRefKeyword(it->pKeyword))
            {
                ExtraDataList* pExtraList = ref->spExtraList;
                RefHandle handle;
                RefHandle* pHandle = TESObjectREFR_GetHandle(arFunc->apOwner, &handle);
                ExtraDataList_RemoveLinkedRefChild(pExtraList, pHandle, nullptr);
            }
            ExtraDataList_RemovePromotedRefOwner(ref->spExtraList, arFunc->apOwner);
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BSTArray_ForEach_lambda_fd7f5e64

// @f4 0x1400a5ea0
namespace ns_BGSObjectInstanceExtra_ForEachAttachmentAndIndex_lambda_8163010a {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_1460dde6(void* object, Holder** holder);

void BGSObjectInstanceExtra_ForEachAttachmentAndIndex_lambda_8163010a(void* object, void* value, uint8_t flag)
{
    Holder holder;
    holder.flagPtr = &flag;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_1460dde6(object, &holderPtr);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachAttachmentAndIndex_lambda_8163010a

// @f4 0x1400a5ed0
namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_71801754 {
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_1460dde6(void* object, void*& value);

void BGSObjectInstanceExtra_ForEachMod_lambda_71801754(void* object, void* value)
{
    void* copy = value;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_1460dde6(object, copy);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_71801754

// @f4 0x1400a5ef0
namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_1460dde6 {
// src: reasoned names for the form flags and mod index records
class TESForm
{
public:
    virtual ~TESForm();

    struct SourceFiles* sourceFiles;
    unsigned int formFlags;

    bool IsDeleted() const
    {
        return (formFlags & (1u << 7)) != 0;
    }

    bool IsPlayable() const
    {
        return (formFlags & (1u << 4)) != 0;
    }
};

namespace BGSMod
{
namespace Attachment
{
class Mod : public TESForm
{};
}
}

struct ModIndexData
{
    unsigned int formID;
    unsigned short index;
    bool disabled;
};

// src: reasoned names for the data buffer's block directory
struct BSDataBufferHeapAllocator
{
    const unsigned char* buffer;
    unsigned int directoryOffset;
};

template <unsigned int BlockCount, class Allocator>
class BSTDataBuffer : public Allocator
{
    struct BlockInfo
    {
        unsigned int offset : 24;
        unsigned int type : 8;
    };

public:
    unsigned int GetBlock(unsigned int type, const ModIndexData*& entries) const
    {
        if (this->buffer)
        {
            const BlockInfo* block = reinterpret_cast<const BlockInfo*>(this->buffer + this->directoryOffset);
            if (block)
            {
                unsigned int offset = 0;
                for (unsigned int blockIndex = 0; blockIndex < BlockCount; ++blockIndex, ++block)
                {
                    unsigned char blockType = static_cast<unsigned char>(block->type);
                    if (blockType == type)
                    {
                        entries = reinterpret_cast<const ModIndexData*>(this->buffer + offset);
                        return block->offset / sizeof(ModIndexData);
                    }
                    if (blockType == 0xFF)
                        break;
                    offset += block->offset;
                }
            }
        }

        entries = nullptr;
        return 0;
    }
};

// src: PC_PDB_2019 0x1400a5ef0
class BSExtraData
{
public:
    virtual ~BSExtraData();

    BSExtraData* next;
    unsigned int type;
};

class BGSObjectInstanceExtra : public BSExtraData
{
public:
    static BGSMod::Attachment::Mod* GetModFromID(unsigned int formID);

    template <class Functor>
    void ForEachModIndexData(const Functor& arFunctor) const;

    const BSTDataBuffer<1, BSDataBufferHeapAllocator>* pValues;
    unsigned short usItemIndex;
};

// src: reasoned names for the captured mod search state
struct ModSearchResult
{
    BGSMod::Attachment::Mod** mod;
};

struct ModSearch
{
    const bool* excludeDeleted;
    const ModSearchResult* result;
};

struct FindModIndexFunctor
{
    const ModSearch* search;

    int operator()(BGSMod::Attachment::Mod* mod, const ModIndexData& entry) const
    {
        const ModSearch& context = *search;
        if (entry.disabled || (*context.excludeDeleted && mod->IsDeleted()))
            return true;

        const ModSearchResult* result = context.result;
        if (mod->IsPlayable())
            *result->mod = mod;

        return *result->mod == nullptr;
    }
};

// src: PC_PDB_2019 0x1400a5ef0
template <>
void BGSObjectInstanceExtra::ForEachModIndexData(const FindModIndexFunctor& arFunctor) const
{
    if (pValues)
    {
        const ModIndexData* entries;
        unsigned int count = pValues->GetBlock(0, entries);
        for (unsigned int index = 0; index < count; ++index, ++entries)
        {
            BGSMod::Attachment::Mod* mod = GetModFromID(entries->formID);
            if (mod && !arFunctor(mod, *entries))
                break;
        }
    }
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_1460dde6

// @f4 0x1400a5ff0
namespace ns_ExtraLinkedRef_ForEachPair_lambda_003bac73 {
struct TraversalOwner;
struct TraversalCollection;
struct TraversalContext {
    void* target;
    TraversalOwner* owner;
    bool* state;
};
extern void BSTArray_ForEach_lambda_1b8f1074(TraversalCollection* collection, TraversalContext* context);

void ExtraLinkedRef_ForEachPair_lambda_003bac73(TraversalOwner* owner, void* target, bool state)
{
    TraversalContext context = {target, owner, &state};
    TraversalCollection* collection = reinterpret_cast<TraversalCollection*>(reinterpret_cast<uint8_t*>(owner) + 0x18);
    BSTArray_ForEach_lambda_1b8f1074(collection, &context);
}
}   // namespace ns_ExtraLinkedRef_ForEachPair_lambda_003bac73

// @f4 0x1400a6020
namespace ns_ExtraLinkedRef_ForEachPair_lambda_100f66eb {
struct TraversalOwner;
struct TraversalCollection;
struct TraversalContext {
    void* target;
    TraversalOwner* owner;
    bool* state;
};
extern void BSTArray_ForEach_lambda_f18c530f(TraversalCollection* collection, TraversalContext* context);

void ExtraLinkedRef_ForEachPair_lambda_100f66eb(TraversalOwner* owner, void* target, bool state)
{
    TraversalContext context = {target, owner, &state};
    TraversalCollection* collection = reinterpret_cast<TraversalCollection*>(reinterpret_cast<uint8_t*>(owner) + 0x18);
    BSTArray_ForEach_lambda_f18c530f(collection, &context);
}
}   // namespace ns_ExtraLinkedRef_ForEachPair_lambda_100f66eb

// @f4 0x1400a6050
namespace ns_ExtraLinkedRef_ForEachPair_lambda_331f88f9 {
struct TraversalOwner;
struct TraversalCollection;
struct TraversalContext {
    void* target;
    TraversalOwner* owner;
    bool* state;
};
extern void BSTArray_ForEach_lambda_348cf5da(TraversalCollection* collection, TraversalContext* context);

void ExtraLinkedRef_ForEachPair_lambda_331f88f9(TraversalOwner* owner, void* target, bool state)
{
    TraversalContext context = {target, owner, &state};
    TraversalCollection* collection = reinterpret_cast<TraversalCollection*>(reinterpret_cast<uint8_t*>(owner) + 0x18);
    BSTArray_ForEach_lambda_348cf5da(collection, &context);
}
}   // namespace ns_ExtraLinkedRef_ForEachPair_lambda_331f88f9

// @f4 0x1400a6080
namespace ns_ExtraLinkedRef_ForEachPair_lambda_89605ef7 {
struct TraversalOwner;
struct TraversalCollection;
struct TraversalContext {
    void* target;
    TraversalOwner* owner;
    bool* state;
};
extern void BSTArray_ForEach_lambda_ca04d696(TraversalCollection* collection, TraversalContext* context);

void ExtraLinkedRef_ForEachPair_lambda_89605ef7(TraversalOwner* owner, void* target, bool state)
{
    TraversalContext context = {target, owner, &state};
    TraversalCollection* collection = reinterpret_cast<TraversalCollection*>(reinterpret_cast<uint8_t*>(owner) + 0x18);
    BSTArray_ForEach_lambda_ca04d696(collection, &context);
}
}   // namespace ns_ExtraLinkedRef_ForEachPair_lambda_89605ef7

// @f4 0x1400a60b0
namespace ns_ExtraLinkedRef_ForEachPair_lambda_92fe5861 {
struct Entry
{
    void* first;
    void* second;
};

struct Group
{
    char pad00[0x18];
    uint32_t flags;                 // 0x18
    uint32_t pad1c;
    union { Entry inlineEntries[1]; Entry* heapEntries; char storage[0x10]; };   // 0x20
    uint32_t count;                 // 0x30

    Entry* data() { return (flags & 0x80000000) ? inlineEntries : heapEntries; }
    Entry* begin() { return count == 0 ? 0 : data(); }
    Entry* end() { return count == 0 ? 0 : data() + count; }

    void ExtraLinkedRef_ForEachPair_lambda_92fe5861(void** target, bool flag);
};

void* ExtraLinkedRef_GetReferenceFromData(Group* group, Entry* entry, bool flag);
void ExtraDataList_SetLinkedRefData(void* a, void* b, void* c, bool d);

void Group::ExtraLinkedRef_ForEachPair_lambda_92fe5861(void** target, bool flag)
{
    Entry* it = begin();
    Entry* last = end();
    for (; it != last; ++it)
    {
        void* resolved = ExtraLinkedRef_GetReferenceFromData(this, it, flag);
        ExtraDataList_SetLinkedRefData(*target, resolved, it->first, false);
    }
}
}   // namespace ns_ExtraLinkedRef_ForEachPair_lambda_92fe5861

// @f4 0x1400a6170
namespace ns_ExtraLinkedRef_ForEachPair_lambda_b8a9239f {
struct TraversalOwner;
struct TraversalCollection;
struct TraversalContext {
    void* target;
    TraversalOwner* owner;
    bool* state;
};
extern void BSTArray_ForEach_lambda_fd7f5e64(TraversalCollection* collection, TraversalContext* context);

void ExtraLinkedRef_ForEachPair_lambda_b8a9239f(TraversalOwner* owner, void* target, bool state)
{
    TraversalContext context = {target, owner, &state};
    TraversalCollection* collection = reinterpret_cast<TraversalCollection*>(reinterpret_cast<uint8_t*>(owner) + 0x18);
    BSTArray_ForEach_lambda_fd7f5e64(collection, &context);
}
}   // namespace ns_ExtraLinkedRef_ForEachPair_lambda_b8a9239f

// @f4 0x1400a61a0
namespace ns_ExtraLinkedRef_ForEachPair_lambda_edce3baf {
struct TraversalOwner;
struct TraversalCollection;
struct TraversalContext {
    void* target;
    TraversalOwner* owner;
    bool* state;
};
extern void BSTArray_ForEach_lambda_6accfa94(TraversalCollection* collection, TraversalContext* context);

void ExtraLinkedRef_ForEachPair_lambda_edce3baf(TraversalOwner* owner, void* target, bool state)
{
    TraversalContext context = {target, owner, &state};
    TraversalCollection* collection = reinterpret_cast<TraversalCollection*>(reinterpret_cast<uint8_t*>(owner) + 0x18);
    BSTArray_ForEach_lambda_6accfa94(collection, &context);
}
}   // namespace ns_ExtraLinkedRef_ForEachPair_lambda_edce3baf

// @f4 0x1400a6390
namespace ns_TESForm_InitItemT_TESObjectREFR {
extern "C" bool TESForm_InitItemTT_TESObjectREFR(void** data, unsigned int& id, void* owner);
// src: PC_PDB_2019 0x1400a6390
bool TESForm_InitItemT_TESObjectREFR(void** data, unsigned int& id, void* owner) { return TESForm_InitItemTT_TESObjectREFR(data, id, owner); }
}   // namespace ns_TESForm_InitItemT_TESObjectREFR

// @f4 0x1400a63b0
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSGodRays_DEFINED")
namespace ns_TESForm_InitItemTT_BGSGodRays_TESForm_DefaultFormIDResolver_BGSGodRays {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSGodRays_DEFINED
#define F4_FORM_REFERENCE_BGSGodRays_DEFINED
class BGSGodRays : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_BGSGodRays_TESForm_DefaultFormIDResolver_BGSGodRays(FormReference<BGSGodRays>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(id);
        reference.form = dynamic_cast<BGSGodRays*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace ns_TESForm_InitItemTT_BGSGodRays_TESForm_DefaultFormIDResolver_BGSGodRays
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSGodRays_DEFINED")

// @f4 0x1400a6430
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_TESObjectREFR_DEFINED")
namespace ns_TESForm_InitItemTT_TESObjectREFR {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_TESObjectREFR_DEFINED
#define F4_FORM_REFERENCE_TESObjectREFR_DEFINED
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_TESObjectREFR(FormReference<TESObjectREFR>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(id);
        reference.form = dynamic_cast<TESObjectREFR*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace ns_TESForm_InitItemTT_TESObjectREFR
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_TESObjectREFR_DEFINED")

// @f4 0x1400a64b0
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_TESWorldSpace_DEFINED")
namespace ns_TESForm_InitItemTT_TESWorldSpace {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_TESWorldSpace_DEFINED
#define F4_FORM_REFERENCE_TESWorldSpace_DEFINED
class TESWorldSpace : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_TESWorldSpace(FormReference<TESWorldSpace>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(id);
        reference.form = dynamic_cast<TESWorldSpace*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace ns_TESForm_InitItemTT_TESWorldSpace
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_TESWorldSpace_DEFINED")

// @f4 0x1400a6530
namespace ns_BSTBTreePolicy_InsertEntry_ExtraDataList {
namespace ReferenceHandleSet {
typedef unsigned Key;
struct Entry {
  Key key;
  Entry() : key(0) {}
  Entry(const Entry &o) : key(o.key) {}
  Entry(Key v) : key(v) {}
  operator Key() const { return key; }
};
struct TreeNode {
  Entry keys[8];
  TreeNode *children[9];
  unsigned size;
  void BSTBTreePolicy_ShiftRight_BSPointerHandle(unsigned, unsigned);
  void BSTBTreePolicy_MoveToNode_BSPointerHandle(unsigned, TreeNode *, unsigned, unsigned);
};
struct Promotion {
  Entry key;
  TreeNode *right;
  void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSPointerHandle(TreeNode *, unsigned);
};
struct ExistingValue {
  void *visitor;
  unsigned countAdded;
};
struct ScrapTree {
  TreeNode *BSTBTreePolicy_NewNode_BSPointerHandle();
  bool BSTBTreePolicy_InsertEntry_ExtraDataList(TreeNode *, unsigned &, Promotion &, const Entry &, void *,
                     ExistingValue &, bool);
};
bool ScrapTree::BSTBTreePolicy_InsertEntry_ExtraDataList(TreeNode *node, unsigned &split,
                              Promotion &result, const Entry &key, void *value,
                              ExistingValue &existing, bool unique) {
  unsigned size = node->size;
  unsigned lo = 0, hi = size;
  while (lo < hi) {
    unsigned mid = (lo + hi) >> 1;
    if (key.key <= node->keys[mid].key)
      hi = mid;
    else
      lo = mid + 1;
  }
  if (hi < size && node->keys[hi] == key) {
    if (!unique) {
      existing.countAdded = 0;
      return true;
    }
    existing.countAdded = 0;
    return false;
  }
  Promotion incoming;
  incoming.right = 0;
  TreeNode *child = node->children[hi];
  if (child) {
    bool ok =
        BSTBTreePolicy_InsertEntry_ExtraDataList(child, split, incoming, key, value, existing, unique);
    if (!split)
      return ok;
  } else {
    incoming.key = key;
    split = 1;
  }
  if (size < 8) {
    node->BSTBTreePolicy_ShiftRight_BSPointerHandle(hi, size);
    new (node->keys + hi) Entry(incoming.key);
    node->children[hi + 1] = incoming.right;
    node->size = size + 1;
    split = 0;
    return true;
  }
  TreeNode *right = BSTBTreePolicy_NewNode_BSPointerHandle();
  if (hi < 4) {
    result.BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSPointerHandle(node, 3);
    unsigned n = 3 - hi;
    if (n) {
      size_t bytes = n * sizeof(Key);
      memmove_s(node->keys + hi + 1, bytes, node->keys + hi, bytes);
      bytes = n * sizeof(TreeNode *);
      memmove_s(node->children + hi + 2, bytes, node->children + hi + 1, bytes);
    }
    new (node->keys + hi) Entry(incoming.key);
    node->children[hi + 1] = incoming.right;
    memcpy_s(right->keys, sizeof(Key) * 4, node->keys + 4, sizeof(Key) * 4);
    memcpy_s(right->children + 1, sizeof(TreeNode *) * 4, node->children + 5,
             sizeof(TreeNode *) * 4);
  } else {
    unsigned dest = 0;
    unsigned shift = hi - 4;
    if (shift) {
      result.BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSPointerHandle(node, 4);
      unsigned prefix = shift - 1;
      right->BSTBTreePolicy_MoveToNode_BSPointerHandle(0, node, 5, prefix);
      new (right->keys + prefix) Entry(incoming.key);
      right->children[prefix + 1] = incoming.right;
      dest = shift;
    } else {
      result.key.key = incoming.key.key;
      result.right = incoming.right;
    }
    if (dest < 4)
      right->BSTBTreePolicy_MoveToNode_BSPointerHandle(dest, node, 4 + dest, 4 - dest);
  }
  node->size = 4;
  right->size = 4;
  right->children[0] = result.right;
  result.right = right;
  return true;
}

} // namespace ReferenceHandleSet
}   // namespace ns_BSTBTreePolicy_InsertEntry_ExtraDataList

// @f4 0x1400a6810
namespace ns_BSTBTreePolicy_InsertEntry_ExtraDataList_2 {
class TESObjectREFR;
template<unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : handle(0) {}
private:
    unsigned handle;
};
template<class T, class Untyped> class BSPointerHandle : public Untyped {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

struct BSTObjectArenaScrapAlloc {
    void* arena;
};
template <class Key> class BSTScrapSet {
public:
    struct Entry { Key key; Entry() {} Entry(const Entry& rhs) : key(rhs.key) {} };
};

extern bool BSTBTreePolicy_InsertEntry_ExtraDataList(void *self, void *apNode, unsigned &aruiHeightModified,
    void *arAccum, RefHandle const &arKey, RefHandle const &arValue,
    void *arPreviousValue, bool abRequireUnique);
extern void *BSTObjectArenaScrapAlloc_Allocate(BSTObjectArenaScrapAlloc const *self, unsigned auiSize);

template <class Key, class Value, class Entry, class Allocator, unsigned PageBytes, bool IsMap>
class BSTBTreePolicy;

typedef BSTBTreePolicy<RefHandle, RefHandle, BSTScrapSet<RefHandle>::Entry,
                       BSTObjectArenaScrapAlloc, 128, false> HandleTree;
template <>
class BSTBTreePolicy<RefHandle, RefHandle, BSTScrapSet<RefHandle>::Entry,
                     BSTObjectArenaScrapAlloc, 128, false> : public BSTObjectArenaScrapAlloc {
    typedef BSTScrapSet<RefHandle>::Entry Entry;
    struct Node {
        Entry keys[8];
        Node *children[9];
        unsigned size;
    };
    struct EntryAccum { Entry entry; Node *right; EntryAccum() : right(0) {} };
    struct NoOpFunctor {};
    template <class Visitor> struct PreviousValueInvokedDetect {
        Visitor &visitor;
        unsigned countAdded;
        PreviousValueInvokedDetect(Visitor& previous) : visitor(previous), countAdded(1) {}
    };
    unsigned uiActiveEntry, uiAllocatedSize;
    Node *pRoot, *pAvailNodes;
    template <class Visitor>
    bool InsertEntry(Node *&arpNode, const RefHandle &arKey, const RefHandle &arValue,
                     Visitor &arPreviousValue, bool abRequireUnique);
};

template <>
// src: PC_PDB_2019 0x1400a6810
bool HandleTree::InsertEntry(Node *&arpNode, const RefHandle &arKey, const RefHandle &arValue,
                          NoOpFunctor &arPreviousValue, bool abRequireUnique)
{
    Node *oldRoot = arpNode;
    EntryAccum accum;
    unsigned uiheightModified = 0;
    PreviousValueInvokedDetect<NoOpFunctor> pvhid(arPreviousValue);
    bool inserted = BSTBTreePolicy_InsertEntry_ExtraDataList(this, oldRoot, uiheightModified, &accum,
                                  arKey, arValue, &pvhid, abRequireUnique);
    if (uiheightModified) {
        Node *root = pAvailNodes;
        if (root) {
            pAvailNodes = root->children[0];
        } else {
            root = static_cast<Node*>(BSTObjectArenaScrapAlloc_Allocate(this, 128));
            uiAllocatedSize += 8;
        }
        root->size = 1;
        root->children[0] = oldRoot;
        root->keys[0] = accum.entry;
        root->children[1] = accum.right;
        arpNode = root;
    }
    uiActiveEntry += pvhid.countAdded;
    return inserted;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_ExtraDataList_2

// @f4 0x1400a68f0
namespace ns_BSTBTreePolicy_InsertEntryAtRoot_BSPointerHandle {
extern "C" void *BSTObjectArenaScrapAlloc_Allocate(void *pool, unsigned int size);
extern "C" void BSTBTreePolicy_InsertEntry_ExtraDataList_2(void *pool, void *slot, unsigned long long a3,
                              unsigned long long a4, unsigned long long a5, bool a6);

// Pool node handed out by the allocator; links via the next pointer.
struct PoolNode {
    char pad_00[0x20];
    PoolNode *next;
    char pad_28[0x40];
    unsigned int state;
};

// Owner holding the active slot and the free list head.
struct SlotPool {
    char pad_00[0xc];
    unsigned int node_count;
    PoolNode *slot;
    PoolNode *free_list;
};

// Acquires the pool slot from the free list or a fresh allocation,
// then forwards the arguments to the per-type handler.
// src: reasoned name
void AcquireSlotAndDispatch(SlotPool *pool, unsigned long long a2,
                                      unsigned long long a3, unsigned long long a4, bool a5) {
    if (pool->slot == 0) {
        PoolNode *node = pool->free_list;
        if (node != 0) {
            pool->free_list = node->next;
        } else {
            node = (PoolNode *)BSTObjectArenaScrapAlloc_Allocate(pool, 0x80);
            pool->node_count += 8;
        }
        node->state = 0;
        pool->slot = node;
        node->next = 0;
    }
    BSTBTreePolicy_InsertEntry_ExtraDataList_2(pool, (void *)&pool->slot, a2, a3, a4, a5);
}
}   // namespace ns_BSTBTreePolicy_InsertEntryAtRoot_BSPointerHandle

// @f4 0x1400a6990
namespace ns_IsInArray_BGSKeyword {
struct BGSKeyword;  // BGSKeyword

// BSTArray<BGSKeyword*, BSTArrayHeapAllocator>
struct BGSKeywordPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BGSKeyword*, BGSKeyword*>: tells whether two items are the same.
struct BGSKeywordEqualFunctor {
    bool operator()(const BGSKeyword* a, const BGSKeyword* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_BGSKeyword(BGSKeywordPtrArray& array, BGSKeyword*& key, BGSKeywordEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BGSKeyword**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BGSKeyword

// @f4 0x1400a69f0
namespace ns_IsInArray_BGSKeyword_BSTArrayHeapAllocator_BGSKeyword {
struct BGSKeyword;  // BGSKeyword

// BSTArray<BGSKeyword*, BSTArrayHeapAllocator>
struct BGSKeywordPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BGSKeyword_BSTArrayHeapAllocator_BGSKeyword(BGSKeywordPtrArray& array, BGSKeyword*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BGSKeyword**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BGSKeyword_BSTArrayHeapAllocator_BGSKeyword

// @f4 0x1400a6a50
namespace ns_IsInArray_BGSRefAliasInstanceData {
bool IsInArray_BGSRefAliasInstanceData(const void* arr, const uint64_t* key)
{
    const uint8_t* base = static_cast<const uint8_t*>(arr);
    uint32_t size = *reinterpret_cast<const uint32_t*>(base + 0x10);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = 0; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint8_t* p = *reinterpret_cast<const uint8_t* const*>(base) + i * 0x18ULL;
        if (*reinterpret_cast<const uint64_t*>(p + 8) == *key) {
            idx = i;
        }
    }
    return idx != static_cast<uint32_t>(-1);
}
}   // namespace ns_IsInArray_BGSRefAliasInstanceData

// @f4 0x1400a6ab0
namespace ns_IsInArray_ExtraFollower {
// src: REASONED reports whether an entry has a matching key.
bool ContainsDwordKeyAt0Stride8(const BSTArrayHeapAllocator* entries, const uint32_t* key) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = 0; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 2 + 0] == *key) {
            result = i;
        }
    }
    return result != UINT32_MAX;
}
}   // namespace ns_IsInArray_ExtraFollower

// @f4 0x1400a6b10
namespace ns_BSTScatterTableBase_KillTable_uint_BSTSetKeyValuePolicy {
struct Entry {
    void* field_00;
    void* payload;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern uint32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback on every occupied entry, clears it, and optionally frees the storage.
void BSTScatterTableBase_KillTable_uint_BSTSetKeyValuePolicy(EntryTable* table, void (*callback)(Entry*, Entry*), bool freeStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->payload) {
                    callback(entry, entry);
                    entry->payload = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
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
}   // namespace ns_BSTScatterTableBase_KillTable_uint_BSTSetKeyValuePolicy

// @f4 0x1400a6bd0
namespace ns_BSTScatterTableBase_KillTable_TESObjectREFR_BSTSetKeyValuePolicy {
struct Entry {
    void* field_00;
    void* payload;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern uint32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback on every occupied entry, clears it, and optionally frees the storage.
void BSTScatterTableBase_KillTable_TESObjectREFR_BSTSetKeyValuePolicy(EntryTable* table, void (*callback)(Entry*, Entry*), bool freeStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->payload) {
                    callback(entry, entry);
                    entry->payload = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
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
}   // namespace ns_BSTScatterTableBase_KillTable_TESObjectREFR_BSTSetKeyValuePolicy

// @f4 0x1400a6c90
namespace ns_BSTScatterTableBase_KillTable_BSCurrent {
struct Entry {
    uint32_t key;
    uint32_t field_04;
    uint64_t value;
    void* occupied;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Visits every occupied entry with a callback, optionally releases the storage, and resets the counters.
void BSTScatterTableBase_KillTable_BSCurrent(Table* table, void (*callback)(uint32_t* key, void* value), bool releaseStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->occupied) {
                    uint32_t key = entry->key;
                    callback(&key, &entry->value);
                    entry->occupied = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (releaseStorage) {
            Entry* storage = table->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, false);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSCurrent

// @f4 0x1400a6d50
namespace ns_BSTScatterTableBase_KillTable_ExtraAnimSounds {
struct RefSlot;
struct MapEntry;
struct MapEntryObject;
void MemoryManager_Deallocate(void*,void*,bool);
void MemoryManager_UpdateInitState(void*,int*);
void BSFixedString_dtor(RefSlot*);

extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

struct MapTable {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    MapEntry* entries;
};

struct MapEntry {
    void* slot;
    MapEntryObject* object;
    int64_t unk10;
};

struct MapEntryObject {
    long refCount;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* unk30;
};

int BSTScatterTableBase_KillTable_ExtraAnimSounds(MapTable* self, void (*callback)(MapEntry*, void*), bool freeAll)
{
    MapEntry* entry = self->entries;
    if (entry != nullptr)
    {
        uint32_t remaining = self->count;
        while (remaining--)
        {
            if (entry->unk10 != 0)
            {
                callback(entry, &entry->object);
                MapEntryObject* object = entry->object;
                entry->unk10 = 0;
                if (object != nullptr)
                {
                    if (_InterlockedDecrement(&object->refCount) == 0)
                    {
                        BSFixedString_dtor((RefSlot*)&object->unk08);
                        if (MemoryManager_Instance_uiinitFence != 2)
                        {
                            MemoryManager_UpdateInitState((void*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        }
                        MemoryManager_Deallocate((void*)&MemoryManager_Instance_cbuffer, object, 0);
                    }
                }
                BSFixedString_dtor((RefSlot*)&entry->slot);
            }
            ++entry;
        }
        if (freeAll)
        {
            MapEntry* released = self->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState((void*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate((void*)&MemoryManager_Instance_cbuffer, released, 0);
            self->count = 0;
            self->entries = nullptr;
        }
    }
    else
    {
        self->count = 0;
    }
    self->unk08 = self->count;
    self->unk0c = self->count;
    return self->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_ExtraAnimSounds

// @f4 0x1400a6e70
namespace ns_BSTScatterTableBase_KillTable_BSFixedString_NiPoint3 {
struct HashSlot
{
    const char* key;
    uint64_t value[2];
    HashSlot* next;
};

struct HashTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    HashSlot* endOfChain;
    void* allocator;
    HashSlot* slots;
};

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline void FreeSlots(HashSlot* slots)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, slots, false);
}

void BSFixedString_dtor(const char** key);

typedef void (*ClearSlot)(const char** key, uint64_t* value);

void BSTScatterTableBase_KillTable_BSFixedString_NiPoint3(HashTable* table, ClearSlot clear, bool releaseStorage)
{
    HashSlot* slot = table->slots;
    if (slot)
    {
        uint32_t remaining = table->capacity;
        while (remaining != 0)
        {
            --remaining;
            if (slot->next)
            {
                clear(&slot->key, slot->value);
                slot->next = 0;
                BSFixedString_dtor(&slot->key);
            }
            ++slot;
        }

        if (releaseStorage)
        {
            FreeSlots(table->slots);
            table->capacity = 0;
            table->slots = 0;
        }
    }
    else
    {
        table->capacity = 0;
    }

    table->freeCount = table->capacity;
    table->nextFree = table->capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSFixedString_NiPoint3

// @f4 0x1400a6f30
namespace ns_BGSLoadGameBuffer_LoadFormID_BGSSoundCategory {
extern "C" bool BGSLoadGameBuffer_LoadFormID(void* self, int* out);
extern "C" void* TESForm_GetFormByNumericID(int x);
extern "C" void* __RTDynamicCast(void* p, long off, void* src, void* dst, int flags);
extern "C" char TESForm_RTTI_Type_Descriptor;
extern "C" char BGSSoundCategory_RTTI_Type_Descriptor;
uint8_t BGSLoadGameBuffer_LoadFormID_BGSSoundCategory(void* self, void** out)
{
    int x = 0;
    bool ok = BGSLoadGameBuffer_LoadFormID(self, &x);
    void* p = TESForm_GetFormByNumericID(x);
    void* r = __RTDynamicCast(p, 0, &TESForm_RTTI_Type_Descriptor, &BGSSoundCategory_RTTI_Type_Descriptor, 0);
    *out = r;
    return ok;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_BGSSoundCategory

// @f4 0x1400a6f90
namespace ns_BGSLoadGameBuffer_LoadFormID_BGSSoundOutput_ExtraDataList {
extern "C" bool BGSLoadGameBuffer_LoadFormID(void* self, int* out);
extern "C" void* TESForm_GetFormByNumericID(int x);
extern "C" void* __RTDynamicCast(void* p, long off, void* src, void* dst, int flags);
extern "C" char TESForm_RTTI_Type_Descriptor;
extern "C" char BGSSoundOutput_RTTI_Type_Descriptor;
uint8_t BGSLoadGameBuffer_LoadFormID_BGSSoundOutput_ExtraDataList(void* self, void** out)
{
    int x = 0;
    bool ok = BGSLoadGameBuffer_LoadFormID(self, &x);
    void* p = TESForm_GetFormByNumericID(x);
    void* r = __RTDynamicCast(p, 0, &TESForm_RTTI_Type_Descriptor, &BGSSoundOutput_RTTI_Type_Descriptor, 0);
    *out = r;
    return ok;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_BGSSoundOutput_ExtraDataList

// @f4 0x1400a6ff0
namespace ns_BGSLoadGameBuffer_LoadFormID_AlchemyItem {
extern "C" bool BGSLoadGameBuffer_LoadFormID(void* self, int* out);
extern "C" void* TESForm_GetFormByNumericID(int x);
extern "C" void* __RTDynamicCast(void* p, long off, void* src, void* dst, int flags);
extern "C" char TESForm_RTTI_Type_Descriptor;
extern "C" char AlchemyItem_RTTI_Type_Descriptor;
uint8_t BGSLoadGameBuffer_LoadFormID_AlchemyItem(void* self, void** out)
{
    int x = 0;
    bool ok = BGSLoadGameBuffer_LoadFormID(self, &x);
    void* p = TESForm_GetFormByNumericID(x);
    void* r = __RTDynamicCast(p, 0, &TESForm_RTTI_Type_Descriptor, &AlchemyItem_RTTI_Type_Descriptor, 0);
    *out = r;
    return ok;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_AlchemyItem

// @f4 0x1400a7050
namespace ns_BGSLoadGameBuffer_LoadFormID_BGSDialogueBranch {
struct LoadBuffer;

// Dialogue branch form.  src: RTTI
class BGSDialogueBranch : public TESForm
{
public:
};

bool BGSLoadGameBuffer_LoadFormID(LoadBuffer* buffer, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form ID from the save and resolves it to a dialogue branch (null when it is not one); returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_BGSDialogueBranch(LoadBuffer* buffer, BGSDialogueBranch** branch)
{
    uint32_t formID = 0;
    bool read = BGSLoadGameBuffer_LoadFormID(buffer, &formID);
    *branch = dynamic_cast<BGSDialogueBranch*>(TESForm_GetFormByNumericID(formID));
    return read;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_BGSDialogueBranch

// @f4 0x1400a70b0
namespace ns_BGSLoadGameBuffer_LoadFormID_BGSEncounterZone {
class BGSEncounterZone : public TESForm
{
};

bool BGSLoadGameBuffer_LoadFormID(void* stream, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// src: RTTI (BGSEncounterZone): reads a form ID and resolves it to an encounter zone.
bool ReadEncounterZone(void* stream, BGSEncounterZone** zone)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID(stream, &formID);
    *zone = dynamic_cast<BGSEncounterZone*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_BGSEncounterZone

// @f4 0x1400a7110
namespace ns_BGSLoadGameBuffer_LoadFormID_BGSLocation {
extern "C" bool BGSLoadGameBuffer_LoadFormID(void* self, int* out);
extern "C" void* TESForm_GetFormByNumericID(int x);
extern "C" void* __RTDynamicCast(void* p, long off, void* src, void* dst, int flags);
extern "C" char TESForm_RTTI_Type_Descriptor;
extern "C" char BGSLocation_RTTI_Type_Descriptor;
uint8_t BGSLoadGameBuffer_LoadFormID_BGSLocation(void* self, void** out)
{
    int x = 0;
    bool ok = BGSLoadGameBuffer_LoadFormID(self, &x);
    void* p = TESForm_GetFormByNumericID(x);
    void* r = __RTDynamicCast(p, 0, &TESForm_RTTI_Type_Descriptor, &BGSLocation_RTTI_Type_Descriptor, 0);
    *out = r;
    return ok;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_BGSLocation

// @f4 0x1400a7170
namespace ns_BGSLoadGameBuffer_LoadFormID_BGSLocationRefType {
extern "C" bool BGSLoadGameBuffer_LoadFormID(void* self, int* out);
extern "C" void* TESForm_GetFormByNumericID(int x);
extern "C" void* __RTDynamicCast(void* p, long off, void* src, void* dst, int flags);
extern "C" char TESForm_RTTI_Type_Descriptor;
extern "C" char BGSLocationRefType_RTTI_Type_Descriptor;
uint8_t BGSLoadGameBuffer_LoadFormID_BGSLocationRefType(void* self, void** out)
{
    int x = 0;
    bool ok = BGSLoadGameBuffer_LoadFormID(self, &x);
    void* p = TESForm_GetFormByNumericID(x);
    void* r = __RTDynamicCast(p, 0, &TESForm_RTTI_Type_Descriptor, &BGSLocationRefType_RTTI_Type_Descriptor, 0);
    *out = r;
    return ok;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_BGSLocationRefType

// @f4 0x1400a71d0
namespace ns_BGSLoadGameBuffer_LoadFormID_BGSMessage_ExtraDataList {
extern "C" bool BGSLoadGameBuffer_LoadFormID(void* self, int* out);
extern "C" void* TESForm_GetFormByNumericID(int x);
extern "C" void* __RTDynamicCast(void* p, long off, void* src, void* dst, int flags);
extern "C" char TESForm_RTTI_Type_Descriptor;
extern "C" char BGSMessage_RTTI_Type_Descriptor;
uint8_t BGSLoadGameBuffer_LoadFormID_BGSMessage_ExtraDataList(void* self, void** out)
{
    int x = 0;
    bool ok = BGSLoadGameBuffer_LoadFormID(self, &x);
    void* p = TESForm_GetFormByNumericID(x);
    void* r = __RTDynamicCast(p, 0, &TESForm_RTTI_Type_Descriptor, &BGSMessage_RTTI_Type_Descriptor, 0);
    *out = r;
    return ok;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_BGSMessage_ExtraDataList

// @f4 0x1400a7230
namespace ns_BGSLoadGameBuffer_LoadFormID_BGSScene {
extern "C" bool BGSLoadGameBuffer_LoadFormID(void* self, int* out);
extern "C" void* TESForm_GetFormByNumericID(int x);
extern "C" void* __RTDynamicCast(void* p, long off, void* src, void* dst, int flags);
extern "C" char TESForm_RTTI_Type_Descriptor;
extern "C" char BGSScene_RTTI_Type_Descriptor;
uint8_t BGSLoadGameBuffer_LoadFormID_BGSScene(void* self, void** out)
{
    int x = 0;
    bool ok = BGSLoadGameBuffer_LoadFormID(self, &x);
    void* p = TESForm_GetFormByNumericID(x);
    void* r = __RTDynamicCast(p, 0, &TESForm_RTTI_Type_Descriptor, &BGSScene_RTTI_Type_Descriptor, 0);
    *out = r;
    return ok;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_BGSScene

// @f4 0x1400a7290
namespace ns_BGSLoadGameBuffer_LoadFormID_EnchantmentItem {
extern bool BGSLoadGameBuffer_LoadFormID(void*, uint32_t*);
extern void* TESForm_GetFormByNumericID(uint32_t);
extern char TESForm_RTTI_Type_Descriptor;
extern char EnchantmentItem_RTTI_Type_Descriptor;

bool BGSLoadGameBuffer_LoadFormID_EnchantmentItem(void* self, void** out)
{
    uint32_t x = 0;
    bool ok = BGSLoadGameBuffer_LoadFormID(self, &x);
    void* p = TESForm_GetFormByNumericID(x);
    *out = __RTDynamicCast(p, 0, &TESForm_RTTI_Type_Descriptor, &EnchantmentItem_RTTI_Type_Descriptor, 0);
    return ok;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_EnchantmentItem

// @f4 0x1400a72f0
namespace ns_BGSLoadGameBuffer_LoadFormID_TESActorBase {
class TESActorBase : public TESForm
{
};

struct FormReader;
bool BGSLoadGameBuffer_LoadFormID(FormReader* reader, uint32_t* formId);
TESForm* TESForm_GetFormByNumericID(uint32_t formId);

bool BGSLoadGameBuffer_LoadFormID_TESActorBase(FormReader* reader, TESActorBase** actor)
{
    uint32_t formId = 0;
    bool read = BGSLoadGameBuffer_LoadFormID(reader, &formId);
    *actor = dynamic_cast<TESActorBase*>(TESForm_GetFormByNumericID(formId));
    return read;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_TESActorBase

// @f4 0x1400a7350
namespace ns_BGSLoadGameBuffer_LoadFormID_TESCombatStyle {
extern bool BGSLoadGameBuffer_LoadFormID(void*, uint32_t*);
extern void* TESForm_GetFormByNumericID(uint32_t);
extern char TESForm_RTTI_Type_Descriptor;
extern char TESCombatStyle_RTTI_Type_Descriptor;

bool BGSLoadGameBuffer_LoadFormID_TESCombatStyle(void* self, void** out)
{
    uint32_t x = 0;
    bool ok = BGSLoadGameBuffer_LoadFormID(self, &x);
    void* p = TESForm_GetFormByNumericID(x);
    *out = __RTDynamicCast(p, 0, &TESForm_RTTI_Type_Descriptor, &TESCombatStyle_RTTI_Type_Descriptor, 0);
    return ok;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_TESCombatStyle

// @f4 0x1400a73b0
namespace ns_BGSLoadGameBuffer_LoadFormID_TESFaction_ExtraDataList {
extern bool BGSLoadGameBuffer_LoadFormID(void*, uint32_t*);
extern void* TESForm_GetFormByNumericID(uint32_t);
extern char TESForm_RTTI_Type_Descriptor;
extern char TESFaction_RTTI_Type_Descriptor;

bool BGSLoadGameBuffer_LoadFormID_TESFaction_ExtraDataList(void* self, void** out)
{
    uint32_t x = 0;
    bool ok = BGSLoadGameBuffer_LoadFormID(self, &x);
    void* p = TESForm_GetFormByNumericID(x);
    *out = __RTDynamicCast(p, 0, &TESForm_RTTI_Type_Descriptor, &TESFaction_RTTI_Type_Descriptor, 0);
    return ok;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_TESFaction_ExtraDataList

// @f4 0x1400a7410
namespace ns_BGSLoadGameBuffer_LoadFormID_TESForm {
extern bool BGSLoadGameBuffer_LoadFormID(void*, uint32_t*);
extern void* TESForm_GetFormByNumericID(uint32_t);
extern char TESForm_RTTI_Type_Descriptor;

bool BGSLoadGameBuffer_LoadFormID_TESForm(void* self, void** out)
{
    uint32_t x = 0;
    bool ok = BGSLoadGameBuffer_LoadFormID(self, &x);
    *out = TESForm_GetFormByNumericID(x);
    return ok;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_TESForm

// @f4 0x1400a7450
namespace ns_BGSLoadGameBuffer_LoadFormID_TESGlobal_ExtraDataList {
// src: PDB 1.10.155
class TESGlobal : public TESForm {
public:
    virtual ~TESGlobal();
};

struct BGSLoadGameBuffer;

// Callees
extern bool BGSLoadGameBuffer_LoadFormID(BGSLoadGameBuffer* buffer, uint32_t* formID); // src: PDB 1.10.155 BGSLoadGameBuffer::LoadFormID
extern TESForm* TESForm_GetFormByNumericID(uint32_t formID); // src: PDB 1.10.155 TESForm::GetFormByNumericID

// BGSLoadGameBuffer_LoadFormID_TESGlobal_ExtraDataList // src: PDB 1.10.155 BGSLoadGameBuffer::LoadFormID<TESGlobal>
bool BGSLoadGameBuffer_LoadFormID_TESGlobal_ExtraDataList(BGSLoadGameBuffer* buffer, TESGlobal** form) {
    uint32_t formID = 0;
    bool success = BGSLoadGameBuffer_LoadFormID(buffer, &formID);
    TESForm* formObj = TESForm_GetFormByNumericID(formID);
    *form = dynamic_cast<TESGlobal*>(formObj);
    return success;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_TESGlobal_ExtraDataList

// @f4 0x1400a74b0
namespace ns_BGSLoadGameBuffer_LoadFormID_TESKey {
struct TESForm; // src: PDB 1.10.155
struct TESKey; // src: PDB 1.10.155

// Load a uint32 form ID from the save buffer // src: PDB 1.10.155
int8_t __fastcall BGSLoadGameBuffer_LoadFormID(void *thisPtr, uint32_t *outFormID);

// Look up a TESForm pointer by numeric form ID // src: PDB 1.10.155
TESForm * __fastcall TESForm_GetFormByNumericID(uint32_t formID);

// Runtime dynamic cast helper // src: reasoned
TESKey * __fastcall RTDynamicCast(void *obj, void *unused1, void *srcType, void *dstType, uint32_t unused2);

// RTTI type descriptors
extern void * TESForm_RTTI_Type_Descriptor; // TESForm RTTI Type Descriptor
extern void * TESKey_RTTI_Type_Descriptor; // TESKey RTTI Type Descriptor

// Load a TESKey form ID from the save buffer and dynamic-cast the result // src: PDB 1.10.155
int8_t __fastcall BGSLoadGameBuffer_LoadFormID_TESKey(void *thisPtr, TESKey **arpForm) // src: PDB 1.10.155
{
    uint32_t iformID;
    iformID = 0;
    int8_t result = BGSLoadGameBuffer_LoadFormID(thisPtr, &iformID);
    TESForm *formByNumericID = TESForm_GetFormByNumericID(iformID);
    *arpForm = RTDynamicCast(formByNumericID, 0, (void *)&TESForm_RTTI_Type_Descriptor, (void *)&TESKey_RTTI_Type_Descriptor, 0);
    return result;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_TESKey

// @f4 0x1400a7510
namespace ns_BGSLoadGameBuffer_LoadFormID_TESPackage {
// src: RTTI (the cast target's type descriptor)
class TESPackage : public TESForm {};

struct FormReader;

bool BGSLoadGameBuffer_LoadFormID(FormReader* reader, unsigned int* formId);
TESForm* TESForm_GetFormByNumericID(unsigned int formId);

// Reads a form id and resolves it as a package, reporting whether the read succeeded.
bool BGSLoadGameBuffer_LoadFormID_TESPackage(FormReader* reader, TESPackage** result)
{
    unsigned int formId = 0;
    bool success = BGSLoadGameBuffer_LoadFormID(reader, &formId);
    *result = dynamic_cast<TESPackage*>(TESForm_GetFormByNumericID(formId));
    return success;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_TESPackage

// @f4 0x1400a7570
namespace ns_BGSLoadGameBuffer_LoadFormID_TESQuest {
extern bool BGSLoadGameBuffer_LoadFormID(void*, uint32_t*);
extern void* TESForm_GetFormByNumericID(uint32_t);
extern char TESForm_RTTI_Type_Descriptor;
extern char TESQuest_RTTI_Type_Descriptor;

bool BGSLoadGameBuffer_LoadFormID_TESQuest(void* self, void** out)
{
    uint32_t x = 0;
    bool ok = BGSLoadGameBuffer_LoadFormID(self, &x);
    void* p = TESForm_GetFormByNumericID(x);
    *out = __RTDynamicCast(p, 0, &TESForm_RTTI_Type_Descriptor, &TESQuest_RTTI_Type_Descriptor, 0);
    return ok;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_TESQuest

// @f4 0x1400a75d0
namespace ns_BGSLoadGameBuffer_LoadFormID_TESTopic {
class TESTopic : public TESForm
{
public:
    virtual ~TESTopic();
};

bool BGSLoadGameBuffer_LoadFormID(void* stream, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id from the stream and resolves it to a topic.
bool BGSLoadGameBuffer_LoadFormID_TESTopic(void* stream, TESTopic*& topic)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID(stream, &formID);
    topic = dynamic_cast<TESTopic*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_TESTopic

// @f4 0x1400a7630
namespace ns_BGSLoadGameBuffer_LoadFormID_TESTopicInfo_ExtraDataList {
struct FormReader;

class TESTopicInfo : public TESForm
{
};

bool BGSLoadGameBuffer_LoadFormID(FormReader* reader, uint32_t* formId);
TESForm* TESForm_GetFormByNumericID(uint32_t formId);

bool BGSLoadGameBuffer_LoadFormID_TESTopicInfo_ExtraDataList(FormReader* reader, TESTopicInfo*& topicInfo)
{
    uint32_t formId = 0;
    const bool read = BGSLoadGameBuffer_LoadFormID(reader, &formId);
    topicInfo = dynamic_cast<TESTopicInfo*>(TESForm_GetFormByNumericID(formId));
    return read;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_TESTopicInfo_ExtraDataList

// @f4 0x1400a7690
namespace ns_RemoveFirstEqualFast_TESForm {
struct ListedObject;

// A pointer array laid out as the engine's arrays are.
struct ObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the first entry equal to the given pointer; returns whether one was found.
bool RemoveFirstEqualFast_TESForm(ObjectArray* array, ListedObject** object)
{
    uint32_t index = 0xFFFFFFFF;
    for (int i = 0; static_cast<uint32_t>(i) < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<ListedObject**>(array->allocator.data)[i] == *object) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = array->base.size - index - 1;
        if (tail < count) {
            count = tail;
        }
        array->base.MoveItems(array->allocator.data, index, array->base.size - count, count, sizeof(ListedObject*));
        --array->base.size;
    }
    return index != 0xFFFFFFFF;
}
}   // namespace ns_RemoveFirstEqualFast_TESForm

// @f4 0x1400a7730
namespace ns_RemoveFirstEqualFast_TESForm_BSTArrayHeapAllocator_TESForm {
struct ListedObject;

// A pointer array laid out as the engine's arrays are.
struct ObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the first entry equal to the given pointer; returns whether one was found.
bool RemoveFirstEqualFast_TESForm_BSTArrayHeapAllocator_TESForm(ObjectArray* array, ListedObject** object)
{
    uint32_t index = 0xFFFFFFFF;
    for (int i = 0; static_cast<uint32_t>(i) < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<ListedObject**>(array->allocator.data)[i] == *object) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = array->base.size - index - 1;
        if (tail < count) {
            count = tail;
        }
        array->base.MoveItems(array->allocator.data, index, array->base.size - count, count, sizeof(ListedObject*));
        --array->base.size;
    }
    return index != 0xFFFFFFFF;
}
}   // namespace ns_RemoveFirstEqualFast_TESForm_BSTArrayHeapAllocator_TESForm

// @f4 0x1400a77d0
namespace ns_RemoveFirstEqualFast_BGSKeyword_ArrayEqualFunctor {
struct ListedObject;

// A pointer array laid out as the engine's arrays are.
struct ObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the first entry equal to the given pointer; returns whether one was found.
bool RemoveFirstEqualFast_BGSKeyword_ArrayEqualFunctor(ObjectArray* array, ListedObject** object)
{
    uint32_t index = 0xFFFFFFFF;
    for (int i = 0; static_cast<uint32_t>(i) < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<ListedObject**>(array->allocator.data)[i] == *object) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = array->base.size - index - 1;
        if (tail < count) {
            count = tail;
        }
        array->base.MoveItems(array->allocator.data, index, array->base.size - count, count, sizeof(ListedObject*));
        --array->base.size;
    }
    return index != 0xFFFFFFFF;
}
}   // namespace ns_RemoveFirstEqualFast_BGSKeyword_ArrayEqualFunctor

// @f4 0x1400a7870
namespace ns_RemoveFirstEqualFast_BGSKeyword_BSTArrayHeapAllocator_BGSKeyword {
struct ListedObject;

// A pointer array laid out as the engine's arrays are.
struct ObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the first entry equal to the given pointer; returns whether one was found.
bool RemoveFirstEqualFast_BGSKeyword_BSTArrayHeapAllocator_BGSKeyword(ObjectArray* array, ListedObject** object)
{
    uint32_t index = 0xFFFFFFFF;
    for (int i = 0; static_cast<uint32_t>(i) < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<ListedObject**>(array->allocator.data)[i] == *object) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = array->base.size - index - 1;
        if (tail < count) {
            count = tail;
        }
        array->base.MoveItems(array->allocator.data, index, array->base.size - count, count, sizeof(ListedObject*));
        --array->base.size;
    }
    return index != 0xFFFFFFFF;
}
}   // namespace ns_RemoveFirstEqualFast_BGSKeyword_BSTArrayHeapAllocator_BGSKeyword

// @f4 0x1400a7910
namespace ns_BGSSaveGameBuffer_SaveSimpleData_char {
struct BufferHolder;

// Grows the holder's block so that it can hold at least requiredCount bytes.
void BGSSaveGameBuffer_ExpandBuffer(BufferHolder* holder, uint32_t requiredCount);

// A growable block of bytes with the element count it currently holds.
struct BufferHolder {
    void* unk00;
    char* data;
    uint32_t capacity;
    uint32_t count;
};

// src: reasoned name (appends one byte to a growing byte buffer)
void BGSSaveGameBuffer_SaveSimpleData_char(BufferHolder* holder, unsigned char value)
{
    uint32_t nextCount = holder->count + 1;
    if (nextCount > holder->capacity)
        BGSSaveGameBuffer_ExpandBuffer(holder, nextCount);
    holder->data[holder->count] = value;
    holder->count = nextCount;
}
}   // namespace ns_BGSSaveGameBuffer_SaveSimpleData_char

// @f4 0x1400a7960
namespace ns_BGSSaveGameBuffer_SaveSimpleData_short {
// BGSSaveGameBuffer_SaveSimpleData_short: appends a 16-bit value to a byte buffer, growing it first when needed.

struct ByteBuffer
{
    void BGSSaveGameBuffer_SaveSimpleData_short(unsigned short a_value);
    void BGSSaveGameBuffer_ExpandBuffer(unsigned int a_size);

    void* unk00;
    unsigned char* data;
    unsigned int capacity;
    unsigned int size;
};

void ByteBuffer::BGSSaveGameBuffer_SaveSimpleData_short(unsigned short a_value)
{
    unsigned int newSize = size + 2;
    if (newSize > capacity) {
        BGSSaveGameBuffer_ExpandBuffer(newSize);
    }
    *reinterpret_cast<unsigned short*>(data + size) = a_value;
    size = newSize;
}
}   // namespace ns_BGSSaveGameBuffer_SaveSimpleData_short

// @f4 0x1400a79b0
namespace ns_BSTScatterTableKernel_SetAt_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor {
struct ScatterEntry {
    uint32_t key;
    ScatterEntry* next;
    ScatterEntry(const uint32_t& newKey, ScatterEntry* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_uint_BSTSetKeyValuePolicy(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool SetAt(ScatterEntry* entries, uint32_t hash, const uint32_t* key);
};

// src: PC_PDB_2019 0x1400a79b0
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, const uint32_t* key) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*key, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_uint_BSTSetKeyValuePolicy(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*key, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*key, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor

// @f4 0x1400a7ae0
namespace ns_BSTBTreePolicy_SetAtIfNotPresentImpl_ExtraDataList {
void BSTBTreePolicy_InsertEntryAtRoot_BSPointerHandle(void* first, void* second, void* third, void* fourth, uint8_t fifth);

void BSTBTreePolicy_SetAtIfNotPresentImpl_ExtraDataList(void* first, void* second, void* third, void* fourth)
{
    BSTBTreePolicy_InsertEntryAtRoot_BSPointerHandle(first, second, third, fourth, 1);
}
}   // namespace ns_BSTBTreePolicy_SetAtIfNotPresentImpl_ExtraDataList

// @f4 0x1400a7b00
namespace ns_BSTScatterTableBase_SetAtImpl_uint_BSTSetKeyValuePolicy_BSTScatterTableKernel {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_uint_BSTSetKeyValuePolicy(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_uint_BSTSetKeyValuePolicy_BSTScatterTableKernel(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_uint_BSTSetKeyValuePolicy(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_BSTSetKeyValuePolicy_BSTScatterTableKernel

// @f4 0x1400a7ca0
namespace ns_BSTArray_unsigned_int_BSTArrayHeapAllocator_ctor_ExtraDataList {
extern "C" void BSTArrayHeapAllocator_ctor(void* self);
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" void BSTArrayBase_InitialReserve(void* self, void* functor, uint32_t count, uint32_t itemSize);
extern "C" void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;

struct LocalBSTArray {
    void* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
    uint32_t pad14;
    void* allocator;
};

extern "C" LocalBSTArray* BSTArray_unsigned_int_BSTArrayHeapAllocator_ctor_ExtraDataList(LocalBSTArray* self, uint32_t count)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->size);
    struct {
        void* vtable;
        void* allocator;
    } functor;
    functor.vtable = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = self;
    BSTArrayBase_InitialReserve(&self->size, &functor, count, 4);
    return self;
}
}   // namespace ns_BSTArray_unsigned_int_BSTArrayHeapAllocator_ctor_ExtraDataList

// @f4 0x1400a7d00
namespace ns_BSTArray_float_BSTArrayHeapAllocator_ctor_ExtraDataList {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_float_BSTArrayHeapAllocator_ctor_ExtraDataList(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_float_BSTArrayHeapAllocator_ctor_ExtraDataList

// @f4 0x1400a7d20
namespace ns_BSTArray_Workshop_DeletedItemInfo_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_Workshop_DeletedItemInfo_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_Workshop_DeletedItemInfo_BSTArrayHeapAllocator_ctor

// @f4 0x1400a7d40
namespace ns_BSTArray_BGSLocationRefType_BSTArrayHeapAllocator_ctor_ExtraDataList {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BGSLocationRefType_BSTArrayHeapAllocator_ctor_ExtraDataList(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BGSLocationRefType_BSTArrayHeapAllocator_ctor_ExtraDataList

// @f4 0x1400a7d60
namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_ctor_ExtraDataList {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_NiAVObject_BSTArrayHeapAllocator_ctor_ExtraDataList(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_ctor_ExtraDataList

// @f4 0x1400a7d80
namespace ns_BSTArray_PowerUtils_PowerGrid_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_PowerUtils_PowerGrid_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_PowerUtils_PowerGrid_BSTArrayHeapAllocator_ctor

// @f4 0x1400a7da0
namespace ns_BSTArray_TESForm_BSTArrayHeapAllocator_ctor_ExtraDataList {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_TESForm_BSTArrayHeapAllocator_ctor_ExtraDataList(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_TESForm_BSTArrayHeapAllocator_ctor_ExtraDataList

// @f4 0x1400a7dc0
namespace ns_BSTArray_BGSKeyword_BSTArrayHeapAllocator_ctor_ExtraDataList {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BGSKeyword_BSTArrayHeapAllocator_ctor_ExtraDataList(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BGSKeyword_BSTArrayHeapAllocator_ctor_ExtraDataList

// @f4 0x1400a7de0
namespace ns_BSTArray_BSTTuple_BGSKeyword_bool_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTTuple_BGSKeyword_bool_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTTuple_BGSKeyword_bool_BSTArrayHeapAllocator_ctor

// @f4 0x1400a7e00
namespace ns_BSTArray_BSTTuple_BSFixedString_BSFixedString_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTTuple_BSFixedString_BSFixedString_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTTuple_BSFixedString_BSFixedString_BSTArrayHeapAllocator_ctor

// @f4 0x1400a7e20
namespace ns_BSTArray_ctor_ExtraMissingRefIDs {
extern "C" void BSTArrayBase_ctor(void* a);
char* BSTArray_ctor_ExtraMissingRefIDs(char* self)
{
    *(uint32_t*)self = 0x80000000;
    BSTArrayBase_ctor(self + 0x10);
    return self;
}
}   // namespace ns_BSTArray_ctor_ExtraMissingRefIDs

// @f4 0x1400a7e50
namespace ns_BSTArray_ExtraPowerLinks_Element_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ExtraPowerLinks_Element_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ExtraPowerLinks_Element_BSTArrayHeapAllocator_ctor

// @f4 0x1400a7e70
namespace ns_BSTArray_ExtraFollower_FollowerInfo_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ExtraFollower_FollowerInfo_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ExtraFollower_FollowerInfo_BSTArrayHeapAllocator_ctor

// @f4 0x1400a7e90
namespace ns_BSTArray_SubGraphData_BSTSmallArrayHeapAllocator_112_ctor {
extern "C" void BSTArrayBase_ctor(void* a);
char* BSTArray_SubGraphData_BSTSmallArrayHeapAllocator_112_ctor(char* self)
{
    *(uint32_t*)self = 0x80000000;
    BSTArrayBase_ctor(self + 0x78);
    return self;
}
}   // namespace ns_BSTArray_SubGraphData_BSTSmallArrayHeapAllocator_112_ctor

// @f4 0x1400a7ec0
namespace ns_BSTArray_SubgraphHandle_BSTSmallArrayHeapAllocator_8_ctor {
extern "C" void BSTArrayBase_ctor(void* a);
char* BSTArray_SubgraphHandle_BSTSmallArrayHeapAllocator_8_ctor(char* self)
{
    *(uint32_t*)self = 0x80000000;
    BSTArrayBase_ctor(self + 0x10);
    return self;
}
}   // namespace ns_BSTArray_SubgraphHandle_BSTSmallArrayHeapAllocator_8_ctor

// @f4 0x1400a7ef0
namespace ns_BSTArray_ctor_ExtraDataList {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_ExtraDataList(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_ExtraDataList

// @f4 0x1400a7f10
namespace ns_BSTArray_BGSObjectInstance_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BGSObjectInstance_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BGSObjectInstance_BSTArrayHeapAllocator_ctor

// @f4 0x1400a7f30
namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_ctor_ExtraDataList {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSFixedString_BSTArrayHeapAllocator_ctor_ExtraDataList(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_ctor_ExtraDataList

// @f4 0x1400a7f50
namespace ns_BSTArray_ExtraAttachedArrows3D_DataItem_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ExtraAttachedArrows3D_DataItem_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ExtraAttachedArrows3D_DataItem_BSTArrayHeapAllocator_ctor

// @f4 0x1400a7f70
namespace ns_BSTArray_bool_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_bool_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_bool_BSTArrayHeapAllocator_ctor

// @f4 0x1400a8150
namespace ns_BSTBTree_ctor_ExtraDataList {
struct Result
{
    uint8_t unknown000[0x20];
    void* unknown020;
    uint8_t unknown028[0x40];
    uint32_t unknown068;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint32_t unknown008;
    uint32_t unknown00c;
    Result* unknown010;
    void* unknown018;
};

void BSTObjectArenaScrapAllocBase_ctor(Object* object);
Result* BSTObjectArenaScrapAlloc_Allocate(Object* object, uint32_t size);

Object* BSTBTree_ctor_ExtraDataList(Object* object)
{
    BSTObjectArenaScrapAllocBase_ctor(object);
    object->unknown00c = 8;
    object->unknown008 = 0;
    object->unknown010 = nullptr;
    object->unknown018 = nullptr;
    Result* result = BSTObjectArenaScrapAlloc_Allocate(object, 0x80);
    result->unknown068 = 0;
    result->unknown020 = nullptr;
    object->unknown010 = result;
    return object;
}
}   // namespace ns_BSTBTree_ctor_ExtraDataList

// @f4 0x1400a81a0
namespace ns_BSTBTreePolicy_ctor_ExtraDataList {
struct ScrapBlock
{
    char pad00[0x20];
    ScrapBlock* next;
    char pad28[0x40];
    uint32_t used;
};

struct ScrapBlockPool
{
    void* base;
    uint32_t count;
    uint32_t alignment;
    ScrapBlock* head;
    ScrapBlock* tail;
};

void BSTObjectArenaScrapAllocBase_ctor(ScrapBlockPool* pool);
ScrapBlock* BSTObjectArenaScrapAlloc_Allocate(ScrapBlockPool* pool, uint32_t size);

// src: reasoned name (initialises the pool and allocates its first block)
ScrapBlockPool* InitScrapBlockPool(ScrapBlockPool* pool)
{
    BSTObjectArenaScrapAllocBase_ctor(pool);
    pool->alignment = 8;
    pool->count = 0;
    pool->head = 0;
    pool->tail = 0;
    ScrapBlock* block = BSTObjectArenaScrapAlloc_Allocate(pool, 0x80);
    block->used = 0;
    block->next = 0;
    pool->head = block;
    return pool;
}
}   // namespace ns_BSTBTreePolicy_ctor_ExtraDataList

// @f4 0x1400a81f0
namespace ns_BSTDefaultScatterTable_unsigned_int_unsigned_int_ctor {
void BSTScatterTableBase_ctor_uint_BSTScatterTableHeapAllocator(void* apThis);

void* BSTDefaultScatterTable_unsigned_int_unsigned_int_ctor(void* apThis)
{
	BSTScatterTableBase_ctor_uint_BSTScatterTableHeapAllocator(apThis);
	return apThis;
}
}   // namespace ns_BSTDefaultScatterTable_unsigned_int_unsigned_int_ctor

// @f4 0x1400a8250
namespace ns_BSTHashMap_unsigned_int_unsigned_int_BSTDefaultScatterTable_ctor {
struct Object
{
    uint8_t unknown000[0x8];
    uint8_t unknown008;
};

void BSTScatterTableBase_ctor_uint_BSTScatterTableHeapAllocator(uint8_t* data);

Object* BSTHashMap_unsigned_int_unsigned_int_BSTDefaultScatterTable_ctor(Object* object)
{
    BSTScatterTableBase_ctor_uint_BSTScatterTableHeapAllocator(&object->unknown008);
    return object;
}
}   // namespace ns_BSTHashMap_unsigned_int_unsigned_int_BSTDefaultScatterTable_ctor

// @f4 0x1400a82b0
namespace ns_BSTHashMapBase_ctor_uint_BSTDefaultScatterTable {
extern "C" void BSTScatterTableBase_ctor_uint_BSTScatterTableHeapAllocator(void* p);
void* BSTHashMapBase_ctor_uint_BSTDefaultScatterTable(void* self) { BSTScatterTableBase_ctor_uint_BSTScatterTableHeapAllocator((char*)self + 8); return self; }
}   // namespace ns_BSTHashMapBase_ctor_uint_BSTDefaultScatterTable

// @f4 0x1400a82f0
namespace ns_BSTHashMapBase_ctor_ExtraDataList {
struct Result
{
    uint8_t unknown000[0x20];
    void* unknown020;
    uint8_t unknown028[0x40];
    uint32_t unknown068;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint32_t unknown008;
    uint32_t unknown00c;
    Result* unknown010;
    void* unknown018;
};

void BSTObjectArenaScrapAllocBase_ctor(Object* object);
Result* BSTObjectArenaScrapAlloc_Allocate(Object* object, uint32_t size);

Object* BSTHashMapBase_ctor_ExtraDataList(Object* object)
{
    BSTObjectArenaScrapAllocBase_ctor(object);
    object->unknown00c = 8;
    object->unknown008 = 0;
    object->unknown010 = nullptr;
    object->unknown018 = nullptr;
    Result* result = BSTObjectArenaScrapAlloc_Allocate(object, 0x80);
    result->unknown068 = 0;
    result->unknown020 = nullptr;
    object->unknown010 = result;
    return object;
}
}   // namespace ns_BSTHashMapBase_ctor_ExtraDataList

// @f4 0x1400a8360
namespace ns_BSTScatterTable_ctor_uint_BSTScatterTableDefaultKVStorage {
void BSTScatterTableBase_ctor_uint_BSTScatterTableHeapAllocator(void* apThis);

void* BSTScatterTable_ctor_uint_BSTScatterTableDefaultKVStorage(void* apThis)
{
	BSTScatterTableBase_ctor_uint_BSTScatterTableHeapAllocator(apThis);
	return apThis;
}
}   // namespace ns_BSTScatterTable_ctor_uint_BSTScatterTableDefaultKVStorage

// @f4 0x1400a8380
namespace ns_BSTScatterTable_ctor_uint_BSTSetKeyValuePolicy {
void BSTScatterTableBase_ctor_uint_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(void* apThis);

void* BSTScatterTable_ctor_uint_BSTSetKeyValuePolicy(void* apThis)
{
	BSTScatterTableBase_ctor_uint_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(apThis);
	return apThis;
}
}   // namespace ns_BSTScatterTable_ctor_uint_BSTSetKeyValuePolicy

// @f4 0x1400a8400
namespace ns_BSTScatterTableBase_ctor_uint_BSTScatterTableHeapAllocator {
struct HashEntry
{
    uint64_t key;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    uint64_t field_18;
    HashEntry* entries;
};

extern char BSTScatterTableKernel_deadbeef;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* heap, int* state);
extern void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

// Initializes an empty scatter table with its capacity rounded up to a power of two and every entry marked free.
HashTable* BSTScatterTableBase_ctor_uint_BSTScatterTableHeapAllocator(HashTable* table, uint32_t count)
{
    uint32_t capacity;
    if (count != 0) {
        capacity = 1;
        int bits = 31;
        while (capacity < count) {
            if (bits-- == 0)
                break;
            capacity += capacity;
        }
    } else {
        capacity = 0;
    }
    table->capacity = capacity;
    table->freeCount = capacity;
    table->freeCursor = capacity;
    table->chainEnd = reinterpret_cast<HashEntry*>(&BSTScatterTableKernel_deadbeef);
    HashEntry* entries;
    if (count != 0) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        entries = static_cast<HashEntry*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size_t(capacity) << 4, 0, false));
    } else {
        entries = 0;
    }
    table->entries = entries;
    if (count != 0 && entries && table->capacity) {
        uint32_t remaining = table->capacity;
        for (HashEntry* entry = entries; remaining; --remaining, ++entry)
            entry->next = 0;
    }
    return table;
}
}   // namespace ns_BSTScatterTableBase_ctor_uint_BSTScatterTableHeapAllocator

// @f4 0x1400a84e0
namespace ns_BSTScatterTableBase_ctor_uint_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator {
struct HashEntry
{
    uint64_t key;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    uint64_t field_18;
    HashEntry* entries;
};

extern char BSTScatterTableKernel_deadbeef_uint_BSTSetKeyValuePolicy;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* heap, int* state);
extern void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

// Initializes an empty scatter table with its capacity rounded up to a power of two and every entry marked free.
HashTable* BSTScatterTableBase_ctor_uint_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(HashTable* table, uint32_t count)
{
    uint32_t capacity;
    if (count != 0) {
        capacity = 1;
        int bits = 31;
        while (capacity < count) {
            if (bits-- == 0)
                break;
            capacity += capacity;
        }
    } else {
        capacity = 0;
    }
    table->capacity = capacity;
    table->freeCount = capacity;
    table->freeCursor = capacity;
    table->chainEnd = reinterpret_cast<HashEntry*>(&BSTScatterTableKernel_deadbeef_uint_BSTSetKeyValuePolicy);
    HashEntry* entries;
    if (count != 0) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        entries = static_cast<HashEntry*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size_t(capacity) << 4, 0, false));
    } else {
        entries = 0;
    }
    table->entries = entries;
    if (count != 0 && entries && table->capacity) {
        uint32_t remaining = table->capacity;
        for (HashEntry* entry = entries; remaining; --remaining, ++entry)
            entry->next = 0;
    }
    return table;
}
}   // namespace ns_BSTScatterTableBase_ctor_uint_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator

// @f4 0x1400a8790
namespace ns_BSTScrapSet_ctor_BSPointerHandle_TESObjectREFR {
struct Result
{
    uint8_t unknown000[0x20];
    void* unknown020;
    uint8_t unknown028[0x40];
    uint32_t unknown068;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint32_t unknown008;
    uint32_t unknown00c;
    Result* unknown010;
    void* unknown018;
};

void BSTObjectArenaScrapAllocBase_ctor(Object* object);
Result* BSTObjectArenaScrapAlloc_Allocate(Object* object, uint32_t size);

Object* BSTScrapSet_ctor_ExtraDataList(Object* object)
{
    BSTObjectArenaScrapAllocBase_ctor(object);
    object->unknown00c = 8;
    object->unknown008 = 0;
    object->unknown010 = nullptr;
    object->unknown018 = nullptr;
    Result* result = BSTObjectArenaScrapAlloc_Allocate(object, 0x80);
    result->unknown068 = 0;
    result->unknown020 = nullptr;
    object->unknown010 = result;
    return object;
}
}   // namespace ns_BSTScrapSet_ctor_BSPointerHandle_TESObjectREFR

// @f4 0x1400a87e0
namespace ns_BSTSet_unsigned_int_BSTScatterTableDefaultHashPolicy_ctor {
extern "C" void BSTScatterTableBase_ctor_uint_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(void* p);
void* BSTSet_unsigned_int_BSTScatterTableDefaultHashPolicy_ctor(void* self) { BSTScatterTableBase_ctor_uint_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator((char*)self + 8); return self; }
}   // namespace ns_BSTSet_unsigned_int_BSTScatterTableDefaultHashPolicy_ctor

// @f4 0x1400a8820
namespace ns_BSTSetBase_ctor_uint_BSTScatterTableDefaultHashPolicy {
extern "C" void BSTScatterTableBase_ctor_uint_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(void* p);
void* BSTSetBase_ctor_uint_BSTScatterTableDefaultHashPolicy(void* self) { BSTScatterTableBase_ctor_uint_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator((char*)self + 8); return self; }
}   // namespace ns_BSTSetBase_ctor_uint_BSTScatterTableDefaultHashPolicy

// @f4 0x1400a8870
namespace ns_BSTSmallArray_ExtraMissingRefIDs_ActivateParentID_1_ctor {
extern "C" void BSTArrayBase_ctor(void* p);
struct S { uint32_t f0; char pad[4]; char field[0x10]; };
S* BSTSmallArray_ExtraMissingRefIDs_ActivateParentID_1_ctor(S* self) { self->f0 = 0x80000000u; BSTArrayBase_ctor((char*)self + 0x10); return self; }
}   // namespace ns_BSTSmallArray_ExtraMissingRefIDs_ActivateParentID_1_ctor

// @f4 0x1400a88a0
namespace ns_BSTSmallArray_SubGraphData_1_ctor {
extern "C" void BSTArrayBase_ctor(void* p);
struct S { uint32_t f0; char pad[4]; char field[0x78]; };
S* BSTSmallArray_SubGraphData_1_ctor(S* self) { self->f0 = 0x80000000u; BSTArrayBase_ctor((char*)self + 0x78); return self; }
}   // namespace ns_BSTSmallArray_SubGraphData_1_ctor

// @f4 0x1400a88d0
namespace ns_BSTSmallArray_SubgraphHandle_1_ctor {
extern "C" void BSTArrayBase_ctor(void* p);
struct S { uint32_t f0; char pad[4]; char field[0x10]; };
S* BSTSmallArray_SubgraphHandle_1_ctor(S* self) { self->f0 = 0x80000000u; BSTArrayBase_ctor((char*)self + 0x10); return self; }
}   // namespace ns_BSTSmallArray_SubgraphHandle_1_ctor

// @f4 0x1400a8bb0
namespace ns_DismemberedLimb_ctor {
struct Member10
{
	char data[0x8];
};

struct Member18
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10 k10;
	Member18 k18;
	unsigned __int64 u20;
	unsigned char u28;
};
void BSTArrayHeapAllocator_ctor(Object* apThis);
void BSTArrayBase_ctor(void* apThis);
void BSFixedString_ctor(void* apThis);

Object* DismemberedLimb_ctor(Object* apThis)
{
	BSTArrayHeapAllocator_ctor(apThis);
	BSTArrayBase_ctor(&apThis->k10);
	BSFixedString_ctor(&apThis->k18);
	apThis->u20 = 0;
	apThis->u28 = 0;
	return apThis;
}
}   // namespace ns_DismemberedLimb_ctor

// @f4 0x1400a8c70
namespace ns_ExtraActorValueStorage_ctor {
// src: RTTI (class key ??_R0?AVExtraActorValueStorage@@@8 and vtable ??_7ExtraActorValueStorage@@6B@)

extern "C" void ActorValueStorage_ctor(void* object);

struct ExtraActorValueStorageData {
    uint8_t storage[0x80];
};

struct StorageBase {
    virtual void interfaceMethod() = 0;
    void* m_owner;
    uint16_t m_count;
    uint8_t m_flags;

    StorageBase() : m_owner(nullptr), m_count(0), m_flags(0xc2) {}
};

class ExtraActorValueStorage : public StorageBase {
public:
    ExtraActorValueStorage();

    void interfaceMethod() override {}

private:
    ExtraActorValueStorageData m_values;
};

ExtraActorValueStorage::ExtraActorValueStorage() {
    ActorValueStorage_ctor(&m_values);
}
}   // namespace ns_ExtraActorValueStorage_ctor

// @f4 0x1400a8e10
namespace ns_ExtraAttachedArrows3D_ctor_uint {
struct Object;

struct Member18_Object
{
	char data[0x10];
};

struct Member28_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned short u10;
	unsigned char u12;
	char pad13[0x5];
	Member18_Object k18;
	Member28_Object k28;
	unsigned int u30;
};

extern void* ExtraAttachedArrows3D_vftable[];
void BSTArrayHeapAllocator_ctor(void*);
void BSTArrayBase_ctor(void*);
void BSTArray_ExtraAttachedArrows3D_DataItem_BSTArrayHeapAllocator_SetSize(void*, unsigned int);

Object* ExtraAttachedArrows3D_ctor(Object* apThis, unsigned int auiArg1)
{
	apThis->u12 = 0x98;
	apThis->pVtable = ExtraAttachedArrows3D_vftable;
	apThis->u8 = 0;
	apThis->u10 = 0;
	BSTArrayHeapAllocator_ctor(&apThis->k18);
	BSTArrayBase_ctor(&apThis->k28);
	apThis->u30 = 0;
	BSTArray_ExtraAttachedArrows3D_DataItem_BSTArrayHeapAllocator_SetSize(&apThis->k18, (unsigned int)auiArg1);
	return apThis;
}
}   // namespace ns_ExtraAttachedArrows3D_ctor_uint

// @f4 0x1400a8f20
namespace ns_ExtraCellWaterEnvMap_ctor {
struct Member18
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned short u10;
	unsigned char u12;
	char pad13[0x5];
	Member18 k18;
};
extern void* ExtraCellWaterEnvMap_vftable[];
void TESTexture_ctor(void* apThis);

Object* ExtraCellWaterEnvMap_ctor(Object* apThis)
{
	apThis->u12 = 0xa6;
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->pVtable = ExtraCellWaterEnvMap_vftable;
	TESTexture_ctor(&apThis->k18);
	return apThis;
}
}   // namespace ns_ExtraCellWaterEnvMap_ctor

// @f4 0x1400a9140
namespace ns_ExtraCulledBone_ctor_ExtraDataList {
// The BSTArray constructors, called by placeholder as BSTArray.h says (not declared there yet).
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);
void BSTArrayBase_ctor(BSTArrayBase* a_array);

// The class's vtable. src: RTTI (??_7ExtraCulledBone@@6B@ at ExtraCulledBone_vftable)
extern const void* ExtraCulledBone_vftable;

// A BSTArray: its heap block and its count, each built by its own constructor.
struct ExtraArray104
{
	BSTArrayHeapAllocator m_allocator;  // 00
	BSTArrayBase          m_base;       // 10

	ExtraArray104* Init()
	{
		BSTArrayHeapAllocator_ctor(&m_allocator);
		BSTArrayBase_ctor(&m_base);
		return this;
	}
};

// ExtraCulledBone's layout: BSExtraData (vtable, next, flags, type) then a BSTArray at +0x18.
struct ExtraCulledBoneLayout
{
	const void*           m_vtable;     // 00
	void*                 m_next;       // 08
	uint16_t              m_flags;      // 10
	uint8_t               m_type;       // 12
	ExtraArray104         m_array;      // 18

	ExtraCulledBoneLayout* ExtraCulledBone_ctor_ExtraDataList();
};

// ExtraCulledBone's constructor, written out because the target must carry the FUN_ name: the BSExtraData part
// (no next, no flags, type 0xC1), the class's vtable, then the empty array.
ExtraCulledBoneLayout* ExtraCulledBoneLayout::ExtraCulledBone_ctor_ExtraDataList()
{
	m_type = 0xC1;
	m_next = 0;
	m_flags = 0;
	m_vtable = &ExtraCulledBone_vftable;
	m_array.Init();
	return this;
}
}   // namespace ns_ExtraCulledBone_ctor_ExtraDataList

// @f4 0x1400a9290
namespace ns_ExtraFXPickNodes_ctor {
struct HeapAllocator_BSTArrayHeapAllocator_ctor {
    HeapAllocator_BSTArrayHeapAllocator_ctor() throw();
    void* data;
    uint32_t capacity;
};

struct ArrayBase_BSTArrayBase_ctor {
    ArrayBase_BSTArrayBase_ctor() throw();
    uint32_t size;
};

struct NodeArray {
    HeapAllocator_BSTArrayHeapAllocator_ctor allocator;
    ArrayBase_BSTArrayBase_ctor base;
};

struct BSExtraData {
    BSExtraData() throw()
    {
        type = 0xcc;
        next = 0;
        flags = 0;
    }
    virtual ~BSExtraData();
    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

// src: RTTI (class name)
class ExtraFXPickNodes : public BSExtraData {
public:
    ExtraFXPickNodes() throw();
    virtual ~ExtraFXPickNodes();
    NodeArray first;
    NodeArray second;
    NodeArray third;
    NodeArray fourth;
};

ExtraFXPickNodes::ExtraFXPickNodes() throw()
{
}
}   // namespace ns_ExtraFXPickNodes_ctor

// @f4 0x1400a95f0
namespace ns_ExtraIgnoredAttractKeywords_ctor {
class BSTArrayHeapAllocator_ctor_ : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_ctor_() throw();
};

struct BSTArrayBase_ctor_ : public BSTArrayBase
{
    BSTArrayBase_ctor_() throw();
};

template <class T>
class LocalBSTArray : public BSTArrayHeapAllocator_ctor_, public BSTArrayBase_ctor_
{
public:
    LocalBSTArray() throw() {}
};
class ExtraDataBase
{
public:
    explicit ExtraDataBase(uint8_t extraType) : next(0), flags(0), type(extraType) {}
    virtual ~ExtraDataBase();
    ExtraDataBase* next;   // 0x08
    uint16_t flags;                  // 0x10
    uint8_t type;                    // 0x12
};
class ExtraIgnoredAttractKeywords : public ExtraDataBase
{
public:
    ExtraIgnoredAttractKeywords();
    virtual ~ExtraIgnoredAttractKeywords();
    LocalBSTArray<void*> keywords;      // 0x18
};
ExtraIgnoredAttractKeywords::ExtraIgnoredAttractKeywords() : ExtraDataBase(0xc8)
{
}
}   // namespace ns_ExtraIgnoredAttractKeywords_ctor

// @f4 0x1400a98a0
namespace ns_ExtraLock_ctor_ExtraDataList {
struct MemoryManager;
struct LockKey;

struct LockData
{
    uint8_t level;
    LockKey* key;
    uint8_t flags;
    uint32_t attemptCount;

    LockData() : level(0), key(0), flags(0), attemptCount(0) {}
};

struct ExtraLock
{
    const void* vtable;

    ExtraLock* next;
    uint16_t linkFlags;
    uint8_t type;
    LockData* lock;
};

extern const void* ExtraLock_vftable[];
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, uint32_t size, uint32_t alignment, bool aligned);

ExtraLock* ExtraLock_ctor_ExtraDataList(ExtraLock* extra)
{
    extra->type = 0x2a;
    extra->vtable = ExtraLock_vftable;
    extra->next = 0;
    extra->linkFlags = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(LockData), 0, false);
    if (memory)
    {
        extra->lock = new (memory) LockData();
        return extra;
    }
    extra->lock = 0;
    return extra;
}
}   // namespace ns_ExtraLock_ctor_ExtraDataList

// @f4 0x1400a9950
namespace ns_ExtraMissingRefIDs_ctor {
extern uint8_t ExtraMissingRefIDs_vftable[];
void BSTArrayBase_ctor(uint64_t);

uint64_t * ExtraMissingRefIDs_ctor(uint64_t *argument1)

{
  *(uint8_t *)((int64_t)argument1 + 0x12) = 0xb3;
  *argument1 = (uint64_t)ExtraMissingRefIDs_vftable;
  argument1[1] = 0;
  *(uint16_t *)(argument1 + 2) = 0;
  *(uint32_t *)(argument1 + 3) = 0x80000000;
  BSTArrayBase_ctor((uint64_t)(argument1 + 5));
  argument1[6] = 0;
  return argument1;
}
}   // namespace ns_ExtraMissingRefIDs_ctor

// @f4 0x1400a9db0
namespace ns_ExtraPreVisRefs_ctor {
extern "C" char ExtraPreVisRefs_vftable[];
extern "C" void BSTScatterTableBase_ctor_uint_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(void* p);

struct S {
    void* vtbl;    // +0
    void* f8;      // +8
    uint16_t f10;  // +0x10
    uint8_t type;  // +0x12
    char pad[0xd]; // +0x13
};

S* ExtraPreVisRefs_ctor(S* self)
{
    self->type = 0x15;
    self->f8 = nullptr;
    self->f10 = 0;
    self->vtbl = ExtraPreVisRefs_vftable;
    BSTScatterTableBase_ctor_uint_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator((char*)self + 0x20);
    return self;
}
}   // namespace ns_ExtraPreVisRefs_ctor

// @f4 0x1400aa190
namespace ns_ExtraTextDisplayData_ctor_BGSMessage {
struct Object;

struct Member18_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned short u10;
	unsigned char u12;
	char pad13[0x5];
	Member18_Object k18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned int u30;
	char pad34[0x4];
	unsigned __int64 u38;
	unsigned short u40;
};

extern void* ExtraTextDisplayData_vftable[];
void BSFixedStringCS_ctor(void*);

Object* ExtraTextDisplayData_ctor_BGSMessage(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned int auiArg3)
{
	apThis->u12 = 0x99;
	apThis->pVtable = ExtraTextDisplayData_vftable;
	apThis->u8 = 0;
	apThis->u10 = 0;
	BSFixedStringCS_ctor(&apThis->k18);
	apThis->u20 = auiArg1;
	apThis->u28 = auiArg2;
	apThis->u30 = (unsigned int)auiArg3;
	apThis->u38 = 0;
	apThis->u40 = 0;
	return apThis;
}
}   // namespace ns_ExtraTextDisplayData_ctor_BGSMessage

// @f4 0x1400aa210
namespace ns_ExtraTextDisplayData_ctor_ExtraDataList {
// ExtraTextDisplayData (src: RTTI — ??_7ExtraTextDisplayData@@6B@ and
// ??_R0?AVExtraTextDisplayData@@@8 in the executable's symbol map).
struct ExtraTextDisplayData {
    ExtraTextDisplayData();

    virtual void vfunc0() = 0;      // 0x00 — vtable pointer via virtual slot

    void*  field_08;                // 0x08
    uint16_t field_10;              // 0x10
    uint8_t  field_12;              // 0x12
    void*  ref_18;                  // 0x18 — initialised through the helper below

    void*  field_20;                // 0x20
    void*  field_28;                // 0x28
    int32_t field_30;               // 0x30
    void*  field_38;                // 0x38
    uint16_t field_40;              // 0x40
};

// Lazily-built static string attached to the object (src: disassembly of the callee).
extern "C" void BSFixedStringCS_ctor(void* p);

ExtraTextDisplayData::ExtraTextDisplayData()
{
    field_08 = nullptr;
    field_10 = 0;
    field_12 = 0x99;
    BSFixedStringCS_ctor(&ref_18);
    field_20 = nullptr;
    field_28 = nullptr;
    field_30 = -1;
    field_38 = nullptr;
    field_40 = 0;
}
}   // namespace ns_ExtraTextDisplayData_ctor_ExtraDataList

// @f4 0x1400aa320
namespace ns_ExtraWaterCurrentZoneData_ctor {
struct WaterCurrentZone;
struct WaterCurrentEntry;

struct Position
{
    float x;
    float y;
    float z;
};

struct ExtraData
{
    const void* vtable;
    ExtraData* next;
    uint16_t linkFlags;
    uint8_t type;
};

extern const WaterCurrentEntry BSTScatterTableKernel_deadbeef_BSCurrent;

struct WaterCurrentTable
{
    uint32_t tableState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSearchIndex;
    const WaterCurrentEntry* chainEnd;
    void* allocator;
    WaterCurrentEntry* buckets;

    void Initialize()
    {
        capacity = 0;
        freeCount = 0;
        freeSearchIndex = 0;
        buckets = 0;
        chainEnd = &BSTScatterTableKernel_deadbeef_BSCurrent;
    }
};

struct ExtraWaterCurrentZoneData : ExtraData
{
    uintptr_t zoneData18;
    WaterCurrentTable currents;
    WaterCurrentEntry* lastEntry;
    WaterCurrentZone* zone;
    Position minimum;
    Position maximum;
};

extern const void* ExtraWaterCurrentZoneData_vftable[];
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

ExtraWaterCurrentZoneData* ExtraWaterCurrentZoneData_ctor(ExtraWaterCurrentZoneData* extra)
{
    extra->type = 0xab;
    extra->vtable = ExtraWaterCurrentZoneData_vftable;
    extra->next = 0;
    extra->linkFlags = 0;
    extra->currents.Initialize();
    extra->lastEntry = 0;
    extra->zone = 0;

    extra->minimum.x = NiPoint3_ZERO;
    extra->minimum.y = NiPoint3_ZERO_y;
    extra->minimum.z = NiPoint3_ZERO_z;
    extra->maximum.x = NiPoint3_ZERO;
    extra->maximum.y = NiPoint3_ZERO_y;
    extra->maximum.z = NiPoint3_ZERO_z;
    return extra;
}
}   // namespace ns_ExtraWaterCurrentZoneData_ctor

// @f4 0x1400aa3b0
namespace ns_ExtraWaterLightRefs_ctor {
struct S { void* a; void* b; S() : a(0), b(0) {} };
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraWaterLightRefs : BSExtraData { S s; ExtraWaterLightRefs(); virtual ~ExtraWaterLightRefs(); };
ExtraWaterLightRefs::ExtraWaterLightRefs() : BSExtraData(0x80) {}
}   // namespace ns_ExtraWaterLightRefs_ctor

// @f4 0x1400aa3e0
namespace ns_FACTION_RANK_ctor {
// A pointer at +0x0 and an 8-bit value at +0x8.
struct PointerAndByte
{
	void* m_pointer;       // 00
	unsigned char m_byte;  // 08

	PointerAndByte* FACTION_RANK_ctor(void* a_pointer, unsigned char a_byte);
};

// Sets both and returns the object.
PointerAndByte* PointerAndByte::FACTION_RANK_ctor(void* a_pointer, unsigned char a_byte)
{
	m_pointer = a_pointer;
	m_byte = a_byte;
	return this;
}
}   // namespace ns_FACTION_RANK_ctor

// @f4 0x1400aa3f0
namespace ns_FILE_POS_ROT_ctor {
// Returns the object it is given unchanged.
void* FILE_POS_ROT_ctor(void* object)
{
    return object;
}
}   // namespace ns_FILE_POS_ROT_ctor

// @f4 0x1400aa400
namespace ns_ExtraFollower_FollowerInfo_ctor_ExtraDataList {
// src: REASONED copies the observed fields in order.
uint32_t* CopyDword0To0And4To4(uint32_t* dest, const uint32_t* src) {
    dest[0] = src[0];
    dest[1] = src[1];
    return dest;
}
}   // namespace ns_ExtraFollower_FollowerInfo_ctor_ExtraDataList

// @f4 0x1400aa410
namespace ns_ExtraFollower_FollowerInfo_ctor_ExtraDataList_2 {
struct Integer {
    int value;
};

Integer* ExtraFollower_FollowerInfo_ctor(Integer* integer)
{
    integer->value = 0;
    return integer;
}
}   // namespace ns_ExtraFollower_FollowerInfo_ctor_ExtraDataList_2

// @f4 0x1400aa420
namespace ns_ForEachLinkedRefChildFunctor_ctor {
void* ForEachLinkedRefChildFunctor_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace ns_ForEachLinkedRefChildFunctor_ctor

// @f4 0x1400aa430
namespace ns_TESObjectREFRDef_IAliasFunctor_ctor {
struct DispatchObject { const void* dispatch; };
extern const char TESObjectREFRDef_IAliasFunctor_vftable[];

DispatchObject* TESObjectREFRDef_IAliasFunctor_ctor(DispatchObject* self)
{
    self->dispatch = TESObjectREFRDef_IAliasFunctor_vftable;
    return self;
}
}   // namespace ns_TESObjectREFRDef_IAliasFunctor_ctor

// @f4 0x1400aa440
namespace ns_TESObjectREFRDef_ILinkedReferenceFunctor_ctor {
namespace TESObjectREFRDef {

// Interface of the functors applied to linked references.  src: RTTI
class ILinkedReferenceFunctor {
public:
    ILinkedReferenceFunctor();

    virtual void Unknown0() = 0;
};

// src: RTTI (the vtable this constructor installs)
ILinkedReferenceFunctor::ILinkedReferenceFunctor()
{
}

}
}   // namespace ns_TESObjectREFRDef_ILinkedReferenceFunctor_ctor

// @f4 0x1400aa450
namespace ns_BSTObjectArena_Iterator_ctor_NiAVObject_Page {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BSTObjectArena_Iterator_ctor_NiAVObject_Page(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_BSTObjectArena_Iterator_ctor_NiAVObject_Page

// @f4 0x1400aa460
namespace ns_BSTObjectArena_Iterator_ctor_NiAVObject_32 {
struct Pair16 {
    uint64_t a;
    uint64_t b;
};

Pair16* BSTObjectArena_Iterator_ctor_NiAVObject_32(Pair16* self, const Pair16* src)
{
    self->a = src->a;
    self->b = src->b;
    return self;
}
}   // namespace ns_BSTObjectArena_Iterator_ctor_NiAVObject_32

// @f4 0x1400aa480
namespace ns_ExtraLinkedRefChildren_LinkedRefChild_ctor_ExtraDataList {
struct Pair12 {
    uint64_t a;
    uint32_t b;
};

Pair12* ExtraLinkedRefChildren_LinkedRefChild_ctor(Pair12* self, const Pair12* src)
{
    self->a = src->a;
    self->b = src->b;
    return self;
}
}   // namespace ns_ExtraLinkedRefChildren_LinkedRefChild_ctor_ExtraDataList

// @f4 0x1400aa490
namespace ns_ExtraLinkedRefChildren_LinkedRefChild_ctor_BGSKeyword {
// src: REASONED initializes a value field and copies a dword from the caller-provided source.
uint8_t* InitializeValueAt0AndDwordAt8(uint8_t* fields, uint64_t value, const uint32_t* source) {
    *reinterpret_cast<uint64_t*>(fields + 0) = value;
    *reinterpret_cast<uint32_t*>(fields + 8) = source[0];
    return fields;
}
}   // namespace ns_ExtraLinkedRefChildren_LinkedRefChild_ctor_BGSKeyword

// @f4 0x1400aa4a0
namespace ns_LinkedRefFinder_ctor {
extern "C" char LinkedRefFinder_vftable;

struct LinkedRefFinderCtor {
    void* vtable;
    void* unk08;
    void* unk10;

    LinkedRefFinderCtor* LinkedRefFinder_ctor(void* p);
};

LinkedRefFinderCtor* LinkedRefFinderCtor::LinkedRefFinder_ctor(void* p)
{
    vtable = &LinkedRefFinder_vftable;
    unk08 = 0;
    unk10 = p;
    return this;
}
}   // namespace ns_LinkedRefFinder_ctor

// @f4 0x1400aa4c0
namespace ns_NAVMESH_PORTAL_ctor_NAVMESH_PORTAL {
struct Data {
  uint64_t first;
  uint16_t second;
};

Data *NAVMESH_PORTAL_ctor(Data *destination, const Data *source) {
  destination->first = source->first;
  destination->second = source->second;
  return destination;
}
}   // namespace ns_NAVMESH_PORTAL_ctor_NAVMESH_PORTAL

// @f4 0x1400aa4e0
namespace ns_NAVMESH_PORTAL_ctor_ExtraDataList {
// src: REASONED initializes the selected object fields to their observed default values.
uint8_t* InitializeFields0And8(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 0) = 0;
    *reinterpret_cast<uint16_t*>(fields + 8) = 0;
    return fields;
}
}   // namespace ns_NAVMESH_PORTAL_ctor_ExtraDataList

// @f4 0x1400aa4f0
namespace ns_NiColorA_ctor {
struct FourFloats {
    float a;
    float b;
    float c;
    float d;
};

FourFloats* NiColorA_ctor(FourFloats* self, float a, float b, float c, float d)
{
    self->a = a;
    self->b = b;
    self->c = c;
    self->d = d;
    return self;
}
}   // namespace ns_NiColorA_ctor

// @f4 0x1400aa510
namespace ns_NonActorMagicCaster_ctor_ExtraDataList {
// src: RTTI vtable ??_7NonActorMagicCaster@@6B@
class NonActorMagicCaster { public: virtual void f() {} };
extern void ExtraMagicCaster_ctor(void*);
extern char NonActorMagicCaster_vftable[];
void* NonActorMagicCaster_ctor(uint8_t* self)
{
    ExtraMagicCaster_ctor(self);
    ((NonActorMagicCaster*)self)->NonActorMagicCaster::NonActorMagicCaster();
    *(void**)(self + 0x18) = NonActorMagicCaster_vftable;
    *(uint64_t*)(self + 0x60) = 0;
    *(uint32_t*)(self + 0x68) = 0;
    return self;
}
}   // namespace ns_NonActorMagicCaster_ctor_ExtraDataList

// @f4 0x1400aa6f0
namespace ns_BSSimpleList_ExtraFollowerSwimBreadcrumb_dtor {
void BSSimpleList_ExtraFollowerSwimBreadcrumb_RemoveAll(void*, int, int);

void BSSimpleList_ExtraFollowerSwimBreadcrumb_dtor(void* apArg1)
{
    BSSimpleList_ExtraFollowerSwimBreadcrumb_RemoveAll(apArg1, 0, 0);
}
}   // namespace ns_BSSimpleList_ExtraFollowerSwimBreadcrumb_dtor

// @f4 0x1400aa700
namespace ns_BSSimpleList_REF_ACTIVATE_DATA_dtor {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct ListNode
{
    void* value;
    ListNode* next;

    void BSSimpleList_REF_ACTIVATE_DATA_dtor();
};

void ListNode::BSSimpleList_REF_ACTIVATE_DATA_dtor()
{
    while (next)
    {
        ListNode* successor = next->next;
        next->next = 0;
        ListNode* node = next;
        if (node)
        {
            node->BSSimpleList_REF_ACTIVATE_DATA_dtor();
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
        }
        next = successor;
    }
    value = 0;
}
}   // namespace ns_BSSimpleList_REF_ACTIVATE_DATA_dtor

// @f4 0x1400aa7a0
namespace ns_BSSimpleList_RunOncePackage_dtor {
struct ListNode {
    void* field_0;
    ListNode* next;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void BSSimpleList_RunOncePackage_dtor(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            BSSimpleList_RunOncePackage_dtor(node);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace ns_BSSimpleList_RunOncePackage_dtor

// @f4 0x1400aa840
namespace ns_BSSimpleList_Crime_dtor {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct PointerList
{
    void* value;
    PointerList* next;

    void BSSimpleList_Crime_dtor();
};

inline void ReleaseListNode(void* node)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
}

void PointerList::BSSimpleList_Crime_dtor()
{
    while (next)
    {
        PointerList* remaining = next->next;
        next->next = 0;
        PointerList* detached = next;
        if (detached)
        {
            detached->BSSimpleList_Crime_dtor();
            ReleaseListNode(detached);
        }
        next = remaining;
    }
    value = 0;
}
}   // namespace ns_BSSimpleList_Crime_dtor

// @f4 0x1400aa8e0
namespace ns_BSSimpleList_TESObjectREFR_dtor {
struct ListNode {
    void* field_0;
    ListNode* next;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void BSSimpleList_TESObjectREFR_dtor(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            BSSimpleList_TESObjectREFR_dtor(node);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace ns_BSSimpleList_TESObjectREFR_dtor

// @f4 0x1400aa980
namespace ns_BSSimpleList_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);

struct List {
    int count;
    uint8_t pad4[0x4];
    List* head;
};

void BSSimpleList_dtor(List* list)
{
    if (list->head != nullptr)
    {
        do
        {
            List* next = list->head->head;
            list->head->head = nullptr;
            List* obj = list->head;
            if (obj)
            {
                BSSimpleList_dtor(obj);
                if (MemoryManager_Instance_uiinitFence != 2)
                {
                    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, obj, 0);
            }
            list->head = next;
        } while (list->head != nullptr);
    }
    list->count = 0;
}
}   // namespace ns_BSSimpleList_dtor

// @f4 0x1400aaa20
namespace ns_BSTArray_float_BSTArrayHeapAllocator_dtor {
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<float, BSTArrayHeapAllocator>
struct FloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_float_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void FloatArray::BSTArray_float_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_float_BSTArrayHeapAllocator_dtor

// @f4 0x1400aaa60
namespace ns_BSTArray_Workshop_DeletedItemInfo_BSTArrayHeapAllocator_dtor {
struct Workshop_DeletedItemInfo;  // Workshop::DeletedItemInfo
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<Workshop::DeletedItemInfo*, BSTArrayHeapAllocator>
struct Workshop_DeletedItemInfoPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_Workshop_DeletedItemInfo_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void Workshop_DeletedItemInfoPtrArray::BSTArray_Workshop_DeletedItemInfo_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_Workshop_DeletedItemInfo_BSTArrayHeapAllocator_dtor

// @f4 0x1400aaaa0
namespace ns_BSTArray_BGSLocationRefType_BSTArrayHeapAllocator_dtor {
struct BGSLocationRefType;  // BGSLocationRefType
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSLocationRefType*, BSTArrayHeapAllocator>
struct BGSLocationRefTypePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BGSLocationRefType_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSLocationRefTypePtrArray::BSTArray_BGSLocationRefType_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BGSLocationRefType_BSTArrayHeapAllocator_dtor

// @f4 0x1400aaae0
namespace ns_BSTArray_DECAL_CREATION_DATA_BSTArrayHeapAllocator_dtor {
struct DECAL_CREATION_DATA;  // DECAL_CREATION_DATA
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<DECAL_CREATION_DATA*, BSTArrayHeapAllocator>
struct DECAL_CREATION_DATAPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_DECAL_CREATION_DATA_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void DECAL_CREATION_DATAPtrArray::BSTArray_DECAL_CREATION_DATA_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_DECAL_CREATION_DATA_BSTArrayHeapAllocator_dtor

// @f4 0x1400aab20
namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_dtor_ExtraDataList {
struct NiAVObject;  // NiAVObject
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<NiAVObject*, BSTArrayHeapAllocator>
struct NiAVObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_NiAVObject_BSTArrayHeapAllocator_dtor_ExtraDataList();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NiAVObjectPtrArray::BSTArray_NiAVObject_BSTArrayHeapAllocator_dtor_ExtraDataList()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_dtor_ExtraDataList

// @f4 0x1400aab60
namespace ns_BSTArray_PowerUtils_PowerGrid_BSTArrayHeapAllocator_dtor {
struct PowerUtils_PowerGrid;  // PowerUtils::PowerGrid
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<PowerUtils::PowerGrid*, BSTArrayHeapAllocator>
struct PowerUtils_PowerGridPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_PowerUtils_PowerGrid_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void PowerUtils_PowerGridPtrArray::BSTArray_PowerUtils_PowerGrid_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_PowerUtils_PowerGrid_BSTArrayHeapAllocator_dtor

// @f4 0x1400aaba0
namespace ns_BSTArray_TESForm_BSTArrayHeapAllocator_dtor {
struct TESForm;  // TESForm
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<TESForm*, BSTArrayHeapAllocator>
struct TESFormPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_TESForm_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESFormPtrArray::BSTArray_TESForm_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_TESForm_BSTArrayHeapAllocator_dtor

// @f4 0x1400aabe0
namespace ns_BSTArray_BGSKeyword_BSTArrayHeapAllocator_dtor_ExtraDataList {
struct BGSKeyword;  // BGSKeyword
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSKeyword*, BSTArrayHeapAllocator>
struct BGSKeywordPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BGSKeyword_BSTArrayHeapAllocator_dtor_ExtraDataList();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSKeywordPtrArray::BSTArray_BGSKeyword_BSTArrayHeapAllocator_dtor_ExtraDataList()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BGSKeyword_BSTArrayHeapAllocator_dtor_ExtraDataList

// @f4 0x1400aac20
namespace ns_BSTArray_BSTTuple_BGSKeyword_bool_BSTArrayHeapAllocator_dtor {
struct BSTTupleBGSKeywordBool;  // BSTTuple<BGSKeyword*,bool>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<BGSKeyword*,bool>, BSTArrayHeapAllocator>
struct BSTTupleBGSKeywordBoolArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTTuple_BGSKeyword_bool_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleBGSKeywordBoolArray::BSTArray_BSTTuple_BGSKeyword_bool_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTTuple_BGSKeyword_bool_BSTArrayHeapAllocator_dtor

// @f4 0x1400aac60
namespace ns_BSTArray_BSTTuple_BSFixedString_BSFixedString_BSTArrayHeapAllocator_dtor {
void BSFixedString_dtor(uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);
void BSTArrayBase_dtor(uint64_t);
void BSTArrayHeapAllocator_dtor(uint64_t);

void BSTArray_BSTTuple_BSFixedString_BSFixedString_BSTArrayHeapAllocator_dtor(int64_t *argument1)

{
  int64_t value1;
  uint64_t value2;

  value1 = *argument1;
  if (value1 != 0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        BSFixedString_dtor((uint64_t)(value1 + 8));
        BSFixedString_dtor((uint64_t)(value1));
        value1 = value1 + 0x10;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1));
    *(uint32_t *)(argument1 + 2) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(argument1 + 2));
  BSTArrayHeapAllocator_dtor((uint64_t)(argument1));
  return;
}
}   // namespace ns_BSTArray_BSTTuple_BSFixedString_BSFixedString_BSTArrayHeapAllocator_dtor

// @f4 0x1400aacd0
namespace ns_BSTArray_dtor_ExtraMissingRefIDs {
// An array that keeps a few items inline: the top bit of the first word says which storage is live.  src: modding community (BSTSmallArray)
struct SmallArray {
    uint32_t capacity;
    uint32_t unknown004;
    union {
        void* heap;
        char local[8];
    } storage;
    BSTArrayBase base;

    void BSTArray_dtor_ExtraMissingRefIDs();
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallArray* array);
// The count's destructor.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);

// Frees the storage if there is any, empties the array and destroys the count.
void SmallArray::BSTArray_dtor_ExtraMissingRefIDs()
{
    void* data = (capacity & 0x80000000) ? storage.local : storage.heap;
    if (data) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTArray_dtor_ExtraMissingRefIDs

// @f4 0x1400aad10
namespace ns_BSTArray_ExtraPowerLinks_Element_BSTArrayHeapAllocator_dtor {
struct ExtraPowerLinks_Element;  // ExtraPowerLinks::Element
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<ExtraPowerLinks::Element, BSTArrayHeapAllocator>
struct ExtraPowerLinks_ElementArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_ExtraPowerLinks_Element_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void ExtraPowerLinks_ElementArray::BSTArray_ExtraPowerLinks_Element_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_ExtraPowerLinks_Element_BSTArrayHeapAllocator_dtor

// @f4 0x1400aad50
namespace ns_BSTArray_ExtraFollower_FollowerInfo_BSTArrayHeapAllocator_dtor {
struct ExtraFollower_FollowerInfo;  // ExtraFollower::FollowerInfo
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<ExtraFollower::FollowerInfo, BSTArrayHeapAllocator>
struct ExtraFollower_FollowerInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_ExtraFollower_FollowerInfo_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void ExtraFollower_FollowerInfoArray::BSTArray_ExtraFollower_FollowerInfo_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_ExtraFollower_FollowerInfo_BSTArrayHeapAllocator_dtor

// @f4 0x1400aad90
namespace ns_BSTArray_SubGraphData_BSTSmallArrayHeapAllocator_112_dtor {
struct ReferencePtr;

struct InlineArrayStorage
{
    uint32_t capacityAndFlags;
    union
    {
        void* heap;
        uint64_t inlineValue;
    };
    uint32_t count;
};

struct ReferenceGroup
{
    uint64_t groupKey;
    InlineArrayStorage keys;
    InlineArrayStorage values;
    InlineArrayStorage references;
    uint64_t groupFlags;
    ReferencePtr* owner;
    uint64_t groupState60;
    uint64_t groupState68;
};

struct ReferenceGroupStorage
{
    uint32_t capacityAndFlags;
    union
    {
        ReferenceGroup* heap;
        ReferenceGroup inlineGroup;
    };

    ReferenceGroup* Data()
    {
        return (capacityAndFlags & 0x80000000u) ? &inlineGroup : heap;
    }
};

struct ReferenceGroups
{
    ReferenceGroupStorage storage;
    uint32_t count;

    void BSTArray_SubGraphData_BSTSmallArrayHeapAllocator_112_dtor();
};

void BSTArray_SubGraphData_BSTSmallArrayHeapAllocator_112_DestructItems(ReferenceGroups* groups, uint32_t first, uint32_t count);
void BSTSmallArrayHeapAllocatorCore_Deallocate(ReferenceGroupStorage* storage);
void BSTArrayBase_dtor(uint32_t* count);

void ReferenceGroups::BSTArray_SubGraphData_BSTSmallArrayHeapAllocator_112_dtor()
{
    if (storage.Data())
    {
        BSTArray_SubGraphData_BSTSmallArrayHeapAllocator_112_DestructItems(this, 0, count);
        BSTSmallArrayHeapAllocatorCore_Deallocate(&storage);
        count = 0;
    }
    return BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_SubGraphData_BSTSmallArrayHeapAllocator_112_dtor

// @f4 0x1400aade0
namespace ns_BSTArray_SubgraphHandle_BSTSmallArrayHeapAllocator_8_dtor {
extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void*);
extern "C" void BSTArrayBase_dtor(void*);
struct S { uint32_t flags; char pad04[4]; void* field08; uint32_t field10; };
void BSTArray_SubgraphHandle_BSTSmallArrayHeapAllocator_8_dtor(S* self)
{
    void* p = (self->flags & 0x80000000) ? (void*)&self->field08 : self->field08;
    if (p) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(self);
        self->field10 = 0;
    }
    return BSTArrayBase_dtor(&self->field10);
}
}   // namespace ns_BSTArray_SubgraphHandle_BSTSmallArrayHeapAllocator_8_dtor

// @f4 0x1400aae20
namespace ns_BSTArray_BGSObjectInstance_BSTArrayHeapAllocator_dtor {
struct RefCountedObject {
    virtual void DeleteThis(uint32_t flags);
    uint32_t refCount;
};

struct RefCountedEntry {
    void* key;
    RefCountedObject* value;
};

struct RefCountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

void BSTArray_BGSObjectInstance_BSTArrayHeapAllocator_dtor(RefCountedArray* array)
{
    if (array->allocator.data) {
        uint32_t count = array->base.size;
        if (count != 0) {
            size_t remaining = count;
            RefCountedEntry* entry = static_cast<RefCountedEntry*>(array->allocator.data);
            do {
                RefCountedObject* object = entry->value;
                if (object && _InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0) {
                    object->DeleteThis(1);
                }
                ++entry;
            } while (--remaining != 0);
        }
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}
}   // namespace ns_BSTArray_BGSObjectInstance_BSTArrayHeapAllocator_dtor

// @f4 0x1400aaea0
namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_dtor {
extern void BSFixedString_dtor(void* elem);
extern void BSTArrayBase_dtor(void* base);
extern void BSTArrayHeapAllocator_dtor(void* alloc);

void BSTArray_BSFixedString_BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                BSFixedString_dtor(data);
                data += 8;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_dtor

// @f4 0x1400aaf10
namespace ns_BSTArray_ExtraAttachedArrows3D_DataItem_BSTArrayHeapAllocator_dtor {
struct RefBase {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem { RefBase* obj; uint64_t unk08; uint64_t unk10; };

struct ScrapArr {
    Elem* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_ExtraAttachedArrows3D_DataItem_BSTArrayHeapAllocator_dtor();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr::BSTArray_ExtraAttachedArrows3D_DataItem_BSTArrayHeapAllocator_dtor() {
    Elem* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(&size);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace ns_BSTArray_ExtraAttachedArrows3D_DataItem_BSTArrayHeapAllocator_dtor

// @f4 0x1400aaf80
namespace ns_BSTArray_bool_BSTArrayHeapAllocator_dtor {
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<bool, BSTArrayHeapAllocator>
struct BoolArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_bool_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BoolArray::BSTArray_bool_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_bool_BSTArrayHeapAllocator_dtor

// @f4 0x1400ab100
namespace ns_BSTBTreePolicy_dtor_BSPointerHandle {
struct TreeNode
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    TreeNode* children[9];
    uint32_t keyCount;
};

struct NodePool
{
    void* vtable;
    uint32_t freeCount;
    uint32_t usedCount;
    TreeNode* root;
    TreeNode* freeList;
};

void BSTBTreePolicy_ClearNode_BSPointerHandle(NodePool* pool, TreeNode** slot, void* context, bool recurse);
void BSTObjectArenaScrapAlloc_Deallocate(NodePool* pool, TreeNode* node);
void BSTObjectArenaScrapAllocBase_dtor(NodePool* pool);

void BSTBTreePolicy_dtor_BSPointerHandle(NodePool* pool)
{
    TreeNode** rootSlot = &pool->root;
    TreeNode* root = *rootSlot;
    if (root) {
        uint32_t count = root->keyCount;
        if (count) {
            uint64_t context;
            TreeNode** slot = root->children;
            do {
                BSTBTreePolicy_ClearNode_BSPointerHandle(pool, slot, &context, true);
                ++slot;
            } while (--count);
            BSTBTreePolicy_ClearNode_BSPointerHandle(pool, slot, &context, true);
        }
        BSTObjectArenaScrapAlloc_Deallocate(pool, root);
        pool->usedCount -= 8;
    }
    *rootSlot = 0;
    TreeNode* next = pool->freeList;
    while (next) {
        TreeNode* node = next;
        next = node->children[0];
        BSTObjectArenaScrapAlloc_Deallocate(pool, node);
    }
    pool->freeCount = 0;
    BSTObjectArenaScrapAllocBase_dtor(pool);
}
}   // namespace ns_BSTBTreePolicy_dtor_BSPointerHandle

// @f4 0x1400ab2d0
namespace ns_BSTScatterTableBase_dtor_uint_BSTSetKeyValuePolicy {
struct Entry {
    uint64_t field_00;
    void* resource;
};

struct Counts {
    uint32_t count;
    uint32_t field_08;
};

struct Container {
    uint32_t field_00;
    Counts counts;
    uint32_t field_0c;
    uint8_t field_10[16];
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_uint_BSTSetKeyValuePolicy(Entry* entry, Entry* source);
void MemoryManager_UpdateInitState(void* heap, void* guard);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

// Releases every entry's resource, frees the entry block and clears the counts.
void BSTScatterTableBase_dtor_uint_BSTSetKeyValuePolicy(Container* container)
{
    Entry* entries = container->entries;
    if (entries) {
        Entry* entry = entries;
        uint32_t remaining = container->counts.count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->resource) {
                    BSTScatterTableKernel_NoOpFunctor_uint_BSTSetKeyValuePolicy(entry, entry);
                    entry->resource = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        void* block = container->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->entries = 0;
        container->field_0c = 0;
    } else {
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->field_0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_uint_BSTSetKeyValuePolicy

// @f4 0x1400ab390
namespace ns_BSTScatterTableBase_dtor_TESObjectREFR_BSTSetKeyValuePolicy {
struct Entry {
    uint64_t field_00;
    void* resource;
};

struct Counts {
    uint32_t count;
    uint32_t field_08;
};

struct Container {
    uint32_t field_00;
    Counts counts;
    uint32_t field_0c;
    uint8_t field_10[16];
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_TESObjectREFR_BSTSetKeyValuePolicy(Entry* entry, Entry* source);
void MemoryManager_UpdateInitState(void* heap, void* guard);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

// Releases every entry's resource, frees the entry block and clears the counts.
void BSTScatterTableBase_dtor_TESObjectREFR_BSTSetKeyValuePolicy(Container* container)
{
    Entry* entries = container->entries;
    if (entries) {
        Entry* entry = entries;
        uint32_t remaining = container->counts.count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->resource) {
                    BSTScatterTableKernel_NoOpFunctor_TESObjectREFR_BSTSetKeyValuePolicy(entry, entry);
                    entry->resource = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        void* block = container->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->entries = 0;
        container->field_0c = 0;
    } else {
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->field_0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_TESObjectREFR_BSTSetKeyValuePolicy

// @f4 0x1400ab450
namespace ns_BSTScatterTableBase_dtor_BSCurrent {
struct Entry {
    uint32_t key;
    uint32_t field_04;
    uint64_t value;
    void* owned;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint8_t field_10[0x10];
    Entry* entries;
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void BSTScatterTableKernel_NoOpFunctor_BSCurrent(uint32_t* key, uint64_t* value);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void MemoryManager_UpdateInitState(void* heap, void* flag);

// Releases the owned pointer of every entry, frees the entry block and resets the table.
void BSTScatterTableBase_dtor_BSCurrent(EntryTable* table)
{
    Entry* entries = table->entries;
    if (entries) {
        uint32_t remaining = table->count;
        while (remaining != 0) {
            --remaining;
            if (entries->owned) {
                uint32_t key = entries->key;
                BSTScatterTableKernel_NoOpFunctor_BSCurrent(&key, &entries->value);
                entries->owned = 0;
            }
            ++entries;
        }
        void* block = table->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
        table->count = 0;
        table->field_08 = 0;
        table->entries = 0;
        table->field_0c = 0;
    } else {
        table->count = 0;
        table->field_08 = 0;
        table->field_0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BSCurrent

// @f4 0x1400ab530
namespace ns_BSTScatterTableBase_dtor_BSFixedString_NiPoint3 {
// src: symbol map (destructor symbol)
struct BSFixedString
{
    ~BSFixedString();
    const char* data;   // 0x00
};

// One chained hash-map slot.  src: reasoned name
struct MapEntry
{
    BSFixedString key;              // 0x00
    uint64_t value;                 // 0x08
    uint64_t unk10;                 // 0x10
    MapEntry* next;       // 0x18
};

// src: reasoned name
struct HashMap
{
    uint32_t unk00;                 // 0x00
    uint32_t count;                 // 0x04
    uint32_t unk08;                 // 0x08
    uint32_t unk0c;                 // 0x0c
    uint32_t unk10;                 // 0x10
    uint32_t unk14;                 // 0x14
    void* allocator;                // 0x18
    MapEntry* buckets;    // 0x20
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSTScatterTableKernel_NoOpFunctor_BSFixedString_NiPoint3(MapEntry* entry, uint64_t* value);
void MemoryManager_UpdateInitState(void* global, int* flag);
void MemoryManager_Deallocate(void* global, void* block, bool mode);

void BSTScatterTableBase_dtor_BSFixedString_NiPoint3(HashMap* map)
{
    MapEntry* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    BSTScatterTableKernel_NoOpFunctor_BSFixedString_NiPoint3(entry, &entry->value);
                    entry->next = 0;
                    entry->key.~BSFixedString();
                }
                ++entry;
            } while (remaining != 0);
        }
        entry = map->buckets;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, entry, false);
        map->count = 0;
        map->unk08 = 0;
        map->buckets = 0;
        map->unk0c = 0;
    } else {
        map->count = 0;
        map->unk08 = 0;
        map->unk0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BSFixedString_NiPoint3

// @f4 0x1400ab630
namespace ns_BSTScatterTableDefaultKVStorage_dtor_ExtraAnimSounds {
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" void MemoryManager_UpdateInitState(void*, void*);
extern "C" void MemoryManager_Deallocate(void*, void*, void*);
extern "C" void BSFixedString_dtor(void*);
struct Ref { volatile long refs; };
struct S { char pad0[8]; Ref* field8; void* field10; };

void BSTScatterTableDefaultKVStorage_dtor_ExtraAnimSounds(S* self)
{
        Ref* p = self->field8;
    if (p && _InterlockedDecrement(&p->refs) == 0) {
        BSFixedString_dtor((char*)p + 8);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, nullptr);
    }
    return BSFixedString_dtor(self);
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_ExtraAnimSounds

// @f4 0x1400ab6e0
namespace ns_BSTScatterTableEntry_dtor_ExtraAnimSounds {
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" void MemoryManager_UpdateInitState(void*, void*);
extern "C" void MemoryManager_Deallocate(void*, void*, void*);
extern "C" void BSFixedString_dtor(void*);
struct Ref { volatile long refs; };
struct S { char pad0[8]; Ref* field8; void* field10; };

void BSTScatterTableEntry_dtor_ExtraAnimSounds(S* self)
{
        self->field10 = nullptr;
    Ref* p = self->field8;
    if (p && _InterlockedDecrement(&p->refs) == 0) {
        BSFixedString_dtor((char*)p + 8);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, nullptr);
    }
    return BSFixedString_dtor(self);
}
}   // namespace ns_BSTScatterTableEntry_dtor_ExtraAnimSounds

// @f4 0x1400ab870
namespace ns_BSTSmallArray_ExtraMissingRefIDs_ActivateParentID_1_dtor {
extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void*);
extern "C" void BSTArrayBase_dtor(void*);
struct S { uint32_t flags; char pad04[4]; void* field08; uint32_t field10; };
void BSTSmallArray_ExtraMissingRefIDs_ActivateParentID_1_dtor(S* self)
{
    void* p = (self->flags & 0x80000000) ? (void*)&self->field08 : self->field08;
    if (p) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(self);
        self->field10 = 0;
    }
    return BSTArrayBase_dtor(&self->field10);
}
}   // namespace ns_BSTSmallArray_ExtraMissingRefIDs_ActivateParentID_1_dtor

// @f4 0x1400ab8b0
namespace ns_BSTSmallArray_SubGraphData_1_dtor {
extern "C" void BSTArray_SubGraphData_BSTSmallArrayHeapAllocator_112_DestructItems(void* self, uint32_t flags, uint32_t count);
extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void* self);
extern "C" void BSTArrayBase_dtor(void* self);

struct BSTSmallArray_SubGraphData_1_dtor_Struct {
    uint32_t flags;
    uint32_t unk04;
    void* data;
    uint8_t unk10[0x68];
    uint32_t count;
};

extern "C" void BSTSmallArray_SubGraphData_1_dtor(BSTSmallArray_SubGraphData_1_dtor_Struct* self)
{
    void* data;
    if ((self->flags & 0x80000000U) != 0) {
        data = reinterpret_cast<void*>(reinterpret_cast<uint8_t*>(self) + 8);
    } else {
        data = self->data;
    }
    if (data != nullptr) {
        BSTArray_SubGraphData_BSTSmallArrayHeapAllocator_112_DestructItems(self, 0, self->count);
        BSTSmallArrayHeapAllocatorCore_Deallocate(self);
        self->count = 0;
    }
    BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(self) + 0x78);
}
}   // namespace ns_BSTSmallArray_SubGraphData_1_dtor

// @f4 0x1400ab900
namespace ns_BSTSmallArray_SubgraphHandle_1_dtor {
extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void*);
extern "C" void BSTArrayBase_dtor(void*);
struct S { uint32_t flags; char pad04[4]; void* field08; uint32_t field10; };
void BSTSmallArray_SubgraphHandle_1_dtor(S* self)
{
    void* p = (self->flags & 0x80000000) ? (void*)&self->field08 : self->field08;
    if (p) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(self);
        self->field10 = 0;
    }
    return BSTArrayBase_dtor(&self->field10);
}
}   // namespace ns_BSTSmallArray_SubgraphHandle_1_dtor

// @f4 0x1400ab960
namespace ns_BSTSmartPointer_BSInputEnableLayer_BSTSmartPointerIntrusiveRefCount_dtor {
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" void MemoryManager_UpdateInitState(void*, void*);
extern "C" void MemoryManager_Deallocate(void*, void*, void*);
extern "C" uint32_t BSInputEnableLayer_DecRef(void*);
struct S { void* field0; };
void BSTSmartPointer_BSInputEnableLayer_BSTSmartPointerIntrusiveRefCount_dtor(S* self)
{
    void* p = self->field0;
    if (p && BSInputEnableLayer_DecRef(p) == 0) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, nullptr);
    }
}
}   // namespace ns_BSTSmartPointer_BSInputEnableLayer_BSTSmartPointerIntrusiveRefCount_dtor

// @f4 0x1400ab9c0
namespace ns_BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount_dtor {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

// Intrusive reference count of the block released below.
struct RefCountedBlock
{
    volatile long refCount;
};

void BipedAnim_dtor(RefCountedBlock* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

// Drops the count of the held block; the last owner runs its finaliser and
// hands the block to the default allocator.
void BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount_dtor(RefCountedBlock** slot)
{
    RefCountedBlock* object = *slot;
    if (object == nullptr)
        return;

    if (_InterlockedDecrement(&object->refCount) != 0)
        return;

    BipedAnim_dtor(object);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
}
}   // namespace ns_BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount_dtor

// @f4 0x1400aba40
namespace ns_BSTSmartPointer_dtor_ExtraAnimSounds {
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" void MemoryManager_UpdateInitState(void*, void*);
extern "C" void MemoryManager_Deallocate(void*, void*, void*);
extern "C" void BSFixedString_dtor(void*);
struct Ref { volatile long refs; };
struct S { Ref* field0; };

void BSTSmartPointer_dtor_ExtraAnimSounds(S* self)
{
    Ref* p = self->field0;
    if (p && _InterlockedDecrement(&p->refs) == 0) {
        BSFixedString_dtor((char*)p + 8);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, nullptr);
    }
}
}   // namespace ns_BSTSmartPointer_dtor_ExtraAnimSounds

// @f4 0x1400abaa0
namespace ns_BSTTuple_BSFixedString_BSFixedString_dtor {
extern "C" void BSFixedString_dtor(void*);
struct S { char pad[8]; char field8; };
void BSTTuple_BSFixedString_BSFixedString_dtor(S* self)
{
    BSFixedString_dtor(&self->field8);
    return BSFixedString_dtor(self);
}
}   // namespace ns_BSTTuple_BSFixedString_BSFixedString_dtor

// @f4 0x1400abb50
namespace ns_BGSDecalGroup_dtor {
class PtrArr : public BSTArrayHeapAllocator, public BSTArrayBase {
};

struct Holder {
    uint8_t pad0[8];
    PtrArr arrA;
    PtrArr arrB;
};

void BSTArrayBase_dtor(BSTArrayBase*);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);

static inline void ClearArr(PtrArr* a)
{
    if (a->data != 0)
    {
        a->Deallocate();
        a->size = 0;
    }
}

static inline void DestroyArr(PtrArr* a)
{
    ClearArr(a);
    BSTArrayBase_dtor(a);
    BSTArrayHeapAllocator_dtor(a);
}

void BGSDecalGroup_dtor(Holder* h)
{
    ClearArr(&h->arrA);
    DestroyArr(&h->arrB);
    DestroyArr(&h->arrA);
}
}   // namespace ns_BGSDecalGroup_dtor

// @f4 0x1400abc20
namespace ns_ExtraActorCause_dtor {
extern "C" void* ExtraActorCause_vftable;
extern "C" void* BSExtraData_vftable;
extern "C" void ActorCause_DecRefCount(void* ptr);

struct ExtraActorCause {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

extern "C" void ExtraActorCause_dtor(ExtraActorCause* self)
{
    void* ptr;
    self->vtable = &ExtraActorCause_vftable;
    ptr = self->unk18;
    if (ptr != nullptr) {
        self->unk18 = nullptr;
        ActorCause_DecRefCount(ptr);
    }
    ptr = self->unk18;
    if (ptr != nullptr) {
        ActorCause_DecRefCount(ptr);
    }
    self->vtable = &BSExtraData_vftable;
}
}   // namespace ns_ExtraActorCause_dtor

// @f4 0x1400abc70
namespace ns_ExtraActorValueStorage_dtor {
extern "C" void ActorValueStorage_dtor(void* p);
extern "C" void* BSExtraData_vftable;
void ExtraActorValueStorage_dtor(void* self)
{
    ActorValueStorage_dtor((char*)self + 0x18);
    *(void**)self = &BSExtraData_vftable;
}
}   // namespace ns_ExtraActorValueStorage_dtor

// @f4 0x1400abcc0
namespace ns_ExtraAnimSounds_dtor {
extern "C" void BSTScatterTableBase_KillTable_ExtraAnimSounds(void* p, void* fn, bool flag);
extern "C" char BSTScatterTableKernel_NoOpFunctor_ExtraAnimSounds;
extern "C" void* BSExtraData_vftable;
void ExtraAnimSounds_dtor(void* self)
{
    BSTScatterTableBase_KillTable_ExtraAnimSounds((char*)self + 0x20, &BSTScatterTableKernel_NoOpFunctor_ExtraAnimSounds, true);
    *(void**)self = &BSExtraData_vftable;
}
}   // namespace ns_ExtraAnimSounds_dtor

// @f4 0x1400abd00
namespace ns_ExtraAttachRefChildren_dtor {
extern "C" void BSSimpleList_dtor(void* p);
extern "C" void* BSExtraData_vftable;
void ExtraAttachRefChildren_dtor(void* self)
{
    BSSimpleList_dtor((char*)self + 0x60);
    *(void**)self = &BSExtraData_vftable;
}
}   // namespace ns_ExtraAttachRefChildren_dtor

// @f4 0x1400abd50
namespace ns_ExtraBoneScaleMap_dtor {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
void MemoryManager_Deallocate(MemoryManager*, void*, bool);

struct BoneScaleEntries
{
    void* entries;
};
struct BoneScaleMap
{
    void* skeleton;
    BoneScaleEntries scales;
};
struct ExtraBoneScaleMap
{
    const void* dispatch;
    void* next;
    uint32_t type;
    BoneScaleMap* map;
};

extern const char ExtraBoneScaleMap_vftable;
extern const char BSExtraData_vftable;
void BSTScatterTableBase_dtor_BSFixedString_NiPoint3(BoneScaleEntries*);

void ExtraBoneScaleMap_dtor(ExtraBoneScaleMap* extra)
{
    BoneScaleMap* map = extra->map;
    extra->dispatch = &ExtraBoneScaleMap_vftable;
    if (map)
    {
        BSTScatterTableBase_dtor_BSFixedString_NiPoint3(&map->scales);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, map, false);
    }
    extra->dispatch = &BSExtraData_vftable;
}
}   // namespace ns_ExtraBoneScaleMap_dtor

// @f4 0x1400abdf0
namespace ns_ExtraCellWaterEnvMap_dtor {
extern "C" void TESTexture_dtor(void* p);
extern "C" void* BSExtraData_vftable;
void ExtraCellWaterEnvMap_dtor(void* self)
{
    TESTexture_dtor((char*)self + 0x18);
    *(void**)self = &BSExtraData_vftable;
}
}   // namespace ns_ExtraCellWaterEnvMap_dtor

// @f4 0x1400abe30
namespace ns_ExtraCollisionData_dtor {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* ExtraCollisionData_vftable;
extern "C" void* BSExtraData_vftable;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

struct ExtraCollisionData {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    void* ptr18;
};

extern "C" void ExtraCollisionData_dtor(ExtraCollisionData* self)
{
    void* p = self->ptr18;
    self->vtable = &ExtraCollisionData_vftable;
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
    self->vtable = &BSExtraData_vftable;
}
}   // namespace ns_ExtraCollisionData_dtor

// @f4 0x1400abf20
namespace ns_ExtraEditorID_dtor {
extern "C" void BSFixedString_dtor(void* p);
extern "C" void* BSExtraData_vftable;
void ExtraEditorID_dtor(void* self)
{
    BSFixedString_dtor((char*)self + 0x18);
    *(void**)self = &BSExtraData_vftable;
}
}   // namespace ns_ExtraEditorID_dtor

// @f4 0x1400abf70
namespace ns_ExtraFXPickNodes_dtor {
void BSTArrayBase_dtor(void* base);
void BSTArrayHeapAllocator_dtor(void* allocator);

struct ItemArray : BSTArrayHeapAllocator {
    BSTArrayBase items;

    void Destroy()
    {
        if (data) {
            Deallocate();
            items.size = 0;
        }
        BSTArrayBase_dtor(&items);
        BSTArrayHeapAllocator_dtor(this);
    }
};

struct ExtraData {
    void* vtable;
    uint8_t unk08[0x10];
    ItemArray array18;
    ItemArray array30;
    ItemArray array48;
    ItemArray array60;
};

extern void* BSExtraData_vftable[];

void ExtraFXPickNodes_dtor(ExtraData* data)
{
    data->array60.Destroy();
    data->array48.Destroy();
    data->array30.Destroy();
    data->array18.Destroy();
    data->vtable = BSExtraData_vftable;
}
}   // namespace ns_ExtraFXPickNodes_dtor

// @f4 0x1400ac060
namespace ns_ExtraFollower_dtor {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Extra data attached to a form reference.  src: RTTI (vtable)
class BSExtraData {
public:
    virtual ~BSExtraData() {}

    BSExtraData* next;
    uint8_t type;
};

// A BSTArray whose element type needs no destruction.
struct ExtraFollower_dtor_Array {
    ~ExtraFollower_dtor_Array()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An extra data entry holding a BSTArray.
class ExtraFollower_dtor_ExtraData : public BSExtraData {
public:
    ExtraFollower_dtor_Array array;
};

void ExtraFollower_dtor(ExtraFollower_dtor_ExtraData* data)
{
    data->array.~ExtraFollower_dtor_Array();
    data->BSExtraData::~BSExtraData();
}
}   // namespace ns_ExtraFollower_dtor

// @f4 0x1400ac0e0
namespace ns_ExtraGIDBuffer_dtor {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned __int64 u18;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* ExtraGIDBuffer_vftable[];
extern void* BSExtraData_vftable[];
void MemoryManager_UpdateInitState(void*, void*);

void ExtraGIDBuffer_dtor(Object* apThis)
{
	unsigned __int64 v0 = apThis->u18;
	apThis->pVtable = ExtraGIDBuffer_vftable;
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate((void*)v0, false);
	apThis->pVtable = BSExtraData_vftable;
}
}   // namespace ns_ExtraGIDBuffer_dtor

// @f4 0x1400ac1a0
namespace ns_ExtraIgnoredAttractKeywords_dtor {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Extra data attached to a form reference.  src: RTTI (vtable)
class BSExtraData {
public:
    virtual ~BSExtraData() {}

    BSExtraData* next;
    uint8_t type;
};

// A BSTArray whose element type needs no destruction.
struct ExtraIgnoredAttractKeywords_dtor_Array {
    ~ExtraIgnoredAttractKeywords_dtor_Array()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An extra data entry holding a BSTArray.
class ExtraIgnoredAttractKeywords_dtor_ExtraData : public BSExtraData {
public:
    ExtraIgnoredAttractKeywords_dtor_Array array;
};

void ExtraIgnoredAttractKeywords_dtor(ExtraIgnoredAttractKeywords_dtor_ExtraData* data)
{
    data->array.~ExtraIgnoredAttractKeywords_dtor_Array();
    data->BSExtraData::~BSExtraData();
}
}   // namespace ns_ExtraIgnoredAttractKeywords_dtor

// @f4 0x1400ac210
namespace ns_ExtraKeywords_dtor {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Extra data attached to a form reference.  src: RTTI (vtable)
class BSExtraData {
public:
    virtual ~BSExtraData() {}

    BSExtraData* next;
    uint8_t type;
};

// A BSTArray whose element type needs no destruction.
struct ExtraKeywords_dtor_Array {
    ~ExtraKeywords_dtor_Array()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An extra data entry holding a BSTArray.
class ExtraKeywords_dtor_ExtraData : public BSExtraData {
public:
    ExtraKeywords_dtor_Array array;
};

void ExtraKeywords_dtor(ExtraKeywords_dtor_ExtraData* data)
{
    data->array.~ExtraKeywords_dtor_Array();
    data->BSExtraData::~BSExtraData();
}
}   // namespace ns_ExtraKeywords_dtor

// @f4 0x1400ac260
namespace ns_ExtraLargeRefOwnerCells_dtor {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Extra data attached to a form reference.  src: RTTI (vtable)
class BSExtraData {
public:
    virtual ~BSExtraData() {}

    BSExtraData* next;
    uint8_t type;
};

// A BSTArray whose element type needs no destruction.
struct ExtraLargeRefOwnerCells_dtor_Array {
    ~ExtraLargeRefOwnerCells_dtor_Array()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An extra data entry holding a BSTArray.
class ExtraLargeRefOwnerCells_dtor_ExtraData : public BSExtraData {
public:
    ExtraLargeRefOwnerCells_dtor_Array array;
};

void ExtraLargeRefOwnerCells_dtor(ExtraLargeRefOwnerCells_dtor_ExtraData* data)
{
    data->array.~ExtraLargeRefOwnerCells_dtor_Array();
    data->BSExtraData::~BSExtraData();
}
}   // namespace ns_ExtraLargeRefOwnerCells_dtor

// @f4 0x1400ac2f0
namespace ns_ExtraMissingRefIDs_dtor {
// BSExtraData vtable.
extern const void* BSExtraData_vftable[];

// Small-buffer array allocator: bit 31 of capacity says the element lives in place of the heap pointer.
struct SmallArrayAllocator {
    void* GetData() { return (capacity & 0x80000000) ? &heapData : heapData; }

    // Frees the heap block (when there is one) and switches back to the in-place buffer.
    void BSTSmallArrayHeapAllocatorCore_Deallocate();

    uint32_t capacity;
    void* heapData;
};

// Destroys the element count of a BSTArray.
void BSTArrayBase_dtor(BSTArrayBase* base);

// Array with one element of in-place storage.
struct SmallArray {
    void Destroy()
    {
        if (allocator.GetData()) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    SmallArrayAllocator allocator;
    BSTArrayBase base;
};

// Extra-data entry holding a small array.
struct SmallArrayExtraData {
    void ExtraMissingRefIDs_dtor();

    const void* const* vtable;
    SmallArrayExtraData* next;
    uint64_t unk10;
    SmallArray entries;
};

// Destructor body: releases the array, then restores the base class vtable.
void SmallArrayExtraData::ExtraMissingRefIDs_dtor()
{
    entries.Destroy();
    vtable = BSExtraData_vftable;
}
}   // namespace ns_ExtraMissingRefIDs_dtor

// @f4 0x1400ac380
namespace ns_ExtraObjectBreakable_dtor {
// src: RTTI (??_7BSExtraData@@6B@ at 0x142c4bdf0) — destructor of an extra-data
// record that owns an element array.

extern "C" char BSExtraData_vftable[];  // ??_7BSExtraData@@6B@
extern "C" void BSTArrayBase_dtor(void* base);
extern "C" void BSTArrayHeapAllocator_dtor(void* allocator);

// The record's element array: the heap allocator and the element count.
// src: reasoned name
struct ExtraElementArray
{
    BSTArrayHeapAllocator m_kAlloc;  // 0x00
    BSTArrayBase m_kBase;            // 0x10

    ~ExtraElementArray() throw()
    {
        if (m_kAlloc.data != 0)
        {
            m_kAlloc.Deallocate();
            m_kBase.size = 0;
        }
        BSTArrayBase_dtor(&m_kBase);
        BSTArrayHeapAllocator_dtor(&m_kAlloc);
    }
};

// The extra-data base; its teardown only restores the base vtable.
// src: reasoned name
struct ExtraDataBase
{
    void* m_pVtable;  // 0x00

    ~ExtraDataBase() throw()
    {
        m_pVtable = BSExtraData_vftable;
    }
};

// An extra-data record carrying an array of referenced objects.
// src: RTTI (base vtable)
struct ExtraDataRecord : ExtraDataBase
{
    uint8_t m_auGap08[0x10];      // 0x08
    ExtraElementArray m_kArray;   // 0x18

    ~ExtraDataRecord() throw();
};

ExtraDataRecord::~ExtraDataRecord() throw()
{
}
}   // namespace ns_ExtraObjectBreakable_dtor

// @f4 0x1400ac3e0
namespace ns_ExtraObjectSavedDynamicIdles_dtor {
extern const unsigned char BSExtraData_vftable[];   // BSExtraData vftable  // src: reasoned

extern "C" void BSTArrayBase_dtor(BSTArrayBase* array);               // BSTArrayBase::~BSTArrayBase  // src: PDB 1.10.155
extern "C" void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator* allocator);  // BSTArrayHeapAllocator::Deallocate  // src: PDB 1.10.155
extern "C" void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: PDB 1.10.155
extern "C" void BSFixedString_dtor(void* str);                         // BSFixedString::~BSFixedString  // src: PDB 1.10.155

struct BSExtraDataVtbl;

// Shared extra-data record header carried by every extra-data entry.  src: PDB 1.10.155
struct BSExtraData
{
    BSExtraDataVtbl* __vftable;   // 00
    BSExtraData* pNext;           // 08
    unsigned __int16 usFlags;     // 10
    unsigned __int8 cEtype;       // 12
};

// BSTArray<BSFixedString, BSTArrayHeapAllocator>: heap block first, then the element count.
// src: PDB 1.10.155
struct SavedIdleArray : BSTArrayHeapAllocator, BSTArrayBase
{
    ~SavedIdleArray();
};

// Releases the strings of the array, its heap block, then the two array bases.  src: PDB 1.10.155
inline SavedIdleArray::~SavedIdleArray()
{
    if (data != nullptr)
    {
        uint32_t count = size;
        if (count != 0)
        {
            __int64 remaining = count;
            BSFixedString* element = reinterpret_cast<BSFixedString*>(data);
            do
            {
                BSFixedString_dtor(element);
                ++element;
            } while (--remaining != 0);
        }
        BSTArrayHeapAllocator_Deallocate(this);
        size = 0;
    }
    BSTArrayBase_dtor(static_cast<BSTArrayBase*>(this));
    BSTArrayHeapAllocator_dtor(this);
}

// The idle names an object saved in the save game.  src: PDB 1.10.155
struct ExtraObjectSavedDynamicIdles : BSExtraData
{
    SavedIdleArray SavedIdleA;     // 18
    BSFixedString ProjectName;     // 30

    // ExtraObjectSavedDynamicIdles::~ExtraObjectSavedDynamicIdles  src: PDB 1.10.155
    void ExtraObjectSavedDynamicIdles_dtor();
};

// Destroys the members in reverse declaration order, then restores the base vtable.
// src: PC_PDB_2019 0x1400ac3e0
void ExtraObjectSavedDynamicIdles::ExtraObjectSavedDynamicIdles_dtor()
{
    BSFixedString_dtor(&ProjectName);
    SavedIdleA.~SavedIdleArray();
    BSExtraData::__vftable = (BSExtraDataVtbl*)BSExtraData_vftable;
}
}   // namespace ns_ExtraObjectSavedDynamicIdles_dtor

// @f4 0x1400ac470
namespace ns_ExtraObjectSavedUnrecoverableSubgraphs_dtor {
struct ArraySize {
    void BSTArrayBase_dtor();

    uint32_t size;
};

template <uint32_t N>
struct SmallStorage {
    __forceinline void* Data() {
        return (capacityFlags & 0x80000000) ? static_cast<void*>(local) : heap;
    }

    void BSTArray_SubGraphData_BSTSmallArrayHeapAllocator_112_DestructItems(uint32_t start, uint32_t count);
    void BSTSmallArrayHeapAllocatorCore_Deallocate();

    uint32_t capacityFlags;
    uint32_t pad04;
    union {
        void* heap;
        uint8_t local[N];
    };
};

template <uint32_t N>
struct ObjectSmallArray {
    __forceinline void Destroy() {
        if (storage.Data()) {
            storage.BSTArray_SubGraphData_BSTSmallArrayHeapAllocator_112_DestructItems(0, count.size);
            storage.BSTSmallArrayHeapAllocatorCore_Deallocate();
            count.size = 0;
        }
        count.BSTArrayBase_dtor();
    }

    SmallStorage<N> storage;
    ArraySize count;
    uint32_t pad;
};

template <uint32_t N>
struct PlainSmallArray {
    __forceinline void Destroy() {
        if (storage.Data()) {
            storage.BSTSmallArrayHeapAllocatorCore_Deallocate();
            count.size = 0;
        }
        count.BSTArrayBase_dtor();
    }

    SmallStorage<N> storage;
    ArraySize count;
    uint32_t pad;
};

class BSExtraData {
public:
    virtual ~BSExtraData() {}

    BSExtraData* next;
    uint64_t unk10;
};

class ExtraDataLists : public BSExtraData {
public:
    void ExtraObjectSavedUnrecoverableSubgraphs_dtor();

    ObjectSmallArray<0x70> first;
    PlainSmallArray<8> second;
    ObjectSmallArray<0x70> third;
};

// Destroys the three lists and resets to the base vtable.
void ExtraDataLists::ExtraObjectSavedUnrecoverableSubgraphs_dtor() {
    third.Destroy();
    second.Destroy();
    first.Destroy();
    this->BSExtraData::~BSExtraData();
}
}   // namespace ns_ExtraObjectSavedUnrecoverableSubgraphs_dtor

// @f4 0x1400ac550
namespace ns_ExtraOcclusionPlaneRefData_dtor {
// ExtraOcclusionPlaneRefData destructor: 40 bytes.
// Class and base names are the game's own (src: RTTI): the destructor
// installs this class's vtable, runs its cleanup call, and the base
// destructor then installs BSExtraData's vtable. The shared headers
// do not define either class yet, so only what this function needs
// is declared here.

struct ExtraOcclusionPlaneRefData;

void ExtraOcclusionPlaneRefData_Clear(ExtraOcclusionPlaneRefData* self) throw();

struct BSExtraData
{
    virtual ~BSExtraData() {}
};

struct ExtraOcclusionPlaneRefData : BSExtraData
{
    ~ExtraOcclusionPlaneRefData();
};

ExtraOcclusionPlaneRefData::~ExtraOcclusionPlaneRefData()
{
    ExtraOcclusionPlaneRefData_Clear(this);
}
}   // namespace ns_ExtraOcclusionPlaneRefData_dtor

// @f4 0x1400ac5c0
namespace ns_ExtraPortalRefData_dtor {
// ExtraPortalRefData destructor: 40 bytes.
// Class and base names are the game's own (src: RTTI): the destructor
// installs this class's vtable, runs its cleanup call, and the base
// destructor then installs BSExtraData's vtable. The shared headers
// do not define either class yet, so only what this function needs
// is declared here.

struct ExtraPortalRefData;

void ExtraPortalRefData_Clear(ExtraPortalRefData* self) throw();

struct BSExtraData
{
    virtual ~BSExtraData() {}
};

struct ExtraPortalRefData : BSExtraData
{
    ~ExtraPortalRefData();
};

ExtraPortalRefData::~ExtraPortalRefData()
{
    ExtraPortalRefData_Clear(this);
}
}   // namespace ns_ExtraPortalRefData_dtor

// @f4 0x1400ac5f0
namespace ns_ExtraPowerLinks_dtor {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Extra data attached to a form reference.  src: RTTI (vtable)
class BSExtraData {
public:
    virtual ~BSExtraData() {}

    BSExtraData* next;
    uint8_t type;
};

// A BSTArray whose element type needs no destruction.
struct ExtraPowerLinks_dtor_Array {
    ~ExtraPowerLinks_dtor_Array()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An extra data entry holding a BSTArray.
class ExtraPowerLinks_dtor_ExtraData : public BSExtraData {
public:
    ExtraPowerLinks_dtor_Array array;
};

void ExtraPowerLinks_dtor(ExtraPowerLinks_dtor_ExtraData* data)
{
    data->array.~ExtraPowerLinks_dtor_Array();
    data->BSExtraData::~BSExtraData();
}
}   // namespace ns_ExtraPowerLinks_dtor

// @f4 0x1400ac640
namespace ns_ExtraPreVisRefs_dtor {
extern "C" char BSExtraData_vftable[];
extern "C" void BSTScatterTableBase_dtor_uint_BSTSetKeyValuePolicy(void* p);
struct S { void* vtbl; };
void ExtraPreVisRefs_dtor(S* self) { BSTScatterTableBase_dtor_uint_BSTSetKeyValuePolicy((char*)self + 0x20); self->vtbl = BSExtraData_vftable;  }
}   // namespace ns_ExtraPreVisRefs_dtor

// @f4 0x1400ac6f0
namespace ns_ExtraReflectedRefs_dtor {
extern const void* BSExtraData_vftable[];
extern void BSTArrayBase_dtor(BSTArrayBase* array);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

struct ExtraArrayBase
{
    const void* vtable;
    void* next;
    unsigned __int64 typeState;
    ~ExtraArrayBase() throw()
    {
        vtable = BSExtraData_vftable;
    }
};

struct ExtraArrayPayload
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    ~ExtraArrayPayload() throw()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};

struct ExtraArrayStorage : ExtraArrayBase
{
    ExtraArrayPayload payload;
    ~ExtraArrayStorage();
};

// src: RTTI BSExtraData; reasoned cleanup name for its heap-backed array payload.
ExtraArrayStorage::~ExtraArrayStorage()
{
}
}   // namespace ns_ExtraReflectedRefs_dtor

// @f4 0x1400ac740
namespace ns_ExtraReflectorRefs_dtor {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Extra data attached to a form reference.  src: RTTI (vtable)
class BSExtraData {
public:
    virtual ~BSExtraData() {}

    BSExtraData* next;
    uint8_t type;
};

// A BSTArray whose element type needs no destruction.
struct ExtraReflectorRefs_dtor_Array {
    ~ExtraReflectorRefs_dtor_Array()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An extra data entry holding a BSTArray.
class ExtraReflectorRefs_dtor_ExtraData : public BSExtraData {
public:
    ExtraReflectorRefs_dtor_Array array;
};

void ExtraReflectorRefs_dtor(ExtraReflectorRefs_dtor_ExtraData* data)
{
    data->array.~ExtraReflectorRefs_dtor_Array();
    data->BSExtraData::~BSExtraData();
}
}   // namespace ns_ExtraReflectorRefs_dtor

// @f4 0x1400ac7e0
namespace ns_ExtraTextDisplayData_dtor {
extern "C" char BSExtraData_vftable[];
extern "C" void BSFixedStringCS_dtor(void* p);
struct S { void* vtbl; };
void ExtraTextDisplayData_dtor(S* self) { BSFixedStringCS_dtor((char*)self + 0x18); self->vtbl = BSExtraData_vftable;  }
}   // namespace ns_ExtraTextDisplayData_dtor

// @f4 0x1400ac850
namespace ns_ExtraWaterCurrentZoneData_dtor {
extern "C" char BSExtraData_vftable[];
extern "C" void BSTScatterTableBase_dtor_BSCurrent(void* p);
struct S { void* vtbl; };
void ExtraWaterCurrentZoneData_dtor(S* self) { BSTScatterTableBase_dtor_BSCurrent((char*)self + 0x20); self->vtbl = BSExtraData_vftable;  }
}   // namespace ns_ExtraWaterCurrentZoneData_dtor

// @f4 0x1400ac8b0
namespace ns_RoomRefData_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void RoomRefData_dtor();
};

void BSSimpleList_dtor(void* object);

// Tears down the member, then the object itself.
void Holder::RoomRefData_dtor()
{
    BSSimpleList_dtor(&member);
    BSSimpleList_dtor(this);
}
}   // namespace ns_RoomRefData_dtor

// @f4 0x1400ac920
namespace ns_BSPointerHandleSmartPointer_operator_assign_ExtraDataList {
struct FirstBase {
    virtual void unk00();

    char unk08[0x18];
};

// Reference-counted base; the count keeps its own 10-bit field, so dropping to zero is a masked test.
struct CountedBase {
    virtual void unk00();
    virtual void release();

    long volatile refCount;    // 0x08

    void ReleaseReference()
    {
        if ((_InterlockedDecrement(&this->refCount) & 0x3ff) != 0)
            return;
        release();
    }
};

struct RefObject : FirstBase, CountedBase {
};

struct PtrHolder {
    RefObject* ptr;

    PtrHolder* BSPointerHandleSmartPointer_operator_assign_ExtraDataList(RefObject* rhs);
};

PtrHolder* PtrHolder::BSPointerHandleSmartPointer_operator_assign_ExtraDataList(RefObject* rhs)
{
    RefObject* prev = this->ptr;
    if (prev != rhs) {
        if (rhs != 0) {
            _InterlockedIncrement(&rhs->refCount);
        }
        this->ptr = rhs;
        if (prev != 0) {
            prev->ReleaseReference();
        }
    }
    return this;
}
}   // namespace ns_BSPointerHandleSmartPointer_operator_assign_ExtraDataList

// @f4 0x1400ac9b0
namespace ns_BSTSmartPointer_operator_assign_BGSWaterUpdateI {
struct Counted { void* vtbl; volatile long refs; };
struct Holder { Counted* ptr; };
Holder* BSTSmartPointer_operator_assign_BGSWaterUpdateI(Holder* self, Counted* n) {
    Counted* o = self->ptr;
    if (n == o) return self;
    if (n) _InterlockedIncrement(&n->refs);
    self->ptr = n;
    if (o && _InterlockedDecrement(&o->refs) == 0) {
        void** vt = (void**)o->vtbl;
        ((void(*)(Counted*, int))vt[0])(o, 1);
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BGSWaterUpdateI

// @f4 0x1400ac9f0
namespace ns_BSTSmartPointer_operator_assign_BSAnimationGraphManager_ExtraDataList {
struct Counted { void* vtbl; volatile long refs; };
struct Holder { Counted* ptr; };
Holder* BSTSmartPointer_operator_assign_BSAnimationGraphManager_ExtraDataList(Holder* self, Holder* src) {
    Counted* n = src->ptr;
    Counted* o = self->ptr;
    if (n == o) return self;
    if (n) _InterlockedIncrement(&n->refs);
    self->ptr = n;
    if (o && _InterlockedDecrement(&o->refs) == 0) {
        void** vt = (void**)o->vtbl;
        ((void(*)(Counted*, int))vt[0])(o, 1);
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSAnimationGraphManager_ExtraDataList

// @f4 0x1400aca50
namespace ns_BSTSmartPointer_operator_assign_BSInputEnableLayer_ExtraDataList {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
int BSInputEnableLayer_DecRef(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void** BSTSmartPointer_operator_assign_BSInputEnableLayer(void** self, long** rhsPtr) {
    long* rhs = *rhsPtr;
    long* old = static_cast<long*>(*self);
    if (rhs != old) {
        if (rhs != nullptr) {
            _InterlockedIncrement(rhs + 1);
        }
        *self = rhs;
        if (old != nullptr && BSInputEnableLayer_DecRef(old) == 0) {
            HeapFree(old);
        }
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSInputEnableLayer_ExtraDataList

// @f4 0x1400acad0
namespace ns_BSTSmartPointer_operator_assign_BipedAnim_ExtraDataList {
struct Counted {
    uint32_t refCount;
};

struct Handle {
    Counted* pointer;
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void BipedAnim_dtor(Counted* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Reference-counted handle assignment: shares the other handle's object and releases the old one.
Handle* BSTSmartPointer_operator_assign_BipedAnim_ExtraDataList(Handle* handle, Handle* other)
{
    Counted* incoming = other->pointer;
    Counted* previous = handle->pointer;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(reinterpret_cast<long*>(&incoming->refCount));
        handle->pointer = incoming;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            BipedAnim_dtor(previous);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(previous, false);
        }
    }
    return handle;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BipedAnim_ExtraDataList

// @f4 0x1400acb50
namespace ns_BSTSmartPointer_operator_assign_RefrInteraction_ExtraDataList {
struct Counted { void* vtbl; volatile long refs; };
struct Holder { Counted* ptr; };
Holder* BSTSmartPointer_operator_assign_RefrInteraction_ExtraDataList(Holder* self, Holder* src) {
    Counted* n = src->ptr;
    Counted* o = self->ptr;
    if (n == o) return self;
    if (n) _InterlockedIncrement(&n->refs);
    self->ptr = n;
    if (o && _InterlockedDecrement(&o->refs) == 0) {
        void** vt = (void**)o->vtbl;
        ((void(*)(Counted*, int))vt[0])(o, 1);
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_RefrInteraction_ExtraDataList

// @f4 0x1400acb90
namespace ns_BSTSmartPointer_operator_assign_TBO_InstanceData_ExtraDataList {
struct Counted { void* vtbl; volatile long refs; };
struct Holder { Counted* ptr; };
Holder* BSTSmartPointer_operator_assign_TBO_InstanceData_ExtraDataList(Holder* self, Counted* n) {
    Counted* o = self->ptr;
    if (n == o) return self;
    if (n) _InterlockedIncrement(&n->refs);
    self->ptr = n;
    if (o && _InterlockedDecrement(&o->refs) == 0) {
        void** vt = (void**)o->vtbl;
        ((void(*)(Counted*, int))vt[0])(o, 1);
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_TBO_InstanceData_ExtraDataList

// @f4 0x1400acbe0
namespace ns_NiPointer_ActorCause_operator_assign {
struct IntrusiveResource;
struct ResourceHandle {
    IntrusiveResource* resource;
};
extern void ActorCause_DecRefCount(IntrusiveResource* resource);

// src: reasoned name; acquires the replacement before releasing the previous resource.
ResourceHandle* AssignResourceHandle(ResourceHandle* handle, IntrusiveResource* replacement)
{
    IntrusiveResource* previous = handle->resource;
    if (previous != replacement) {
        if (replacement)
            _InterlockedIncrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(replacement) + 0x14));
        handle->resource = replacement;
        if (previous)
            ActorCause_DecRefCount(previous);
    }
    return handle;
}
}   // namespace ns_NiPointer_ActorCause_operator_assign

// @f4 0x1400acc10
namespace ns_NiPointer_AddCellGrassTask_operator_assign_ExtraDataList {
struct Counted { void* vtbl; char pad[0x28]; volatile long refs; };
struct Holder { Counted* ptr; };
Holder* NiPointer_AddCellGrassTask_operator_assign_ExtraDataList(Holder* self, Holder* src) {
    Counted* n = src->ptr;
    Counted* o = self->ptr;
    if (o == n) return self;
    if (n) _InterlockedIncrement(&n->refs);
    self->ptr = n;
    if (o && _InterlockedDecrement(&o->refs) == 0) {
        void** vt = (void**)o->vtbl;
        ((void(*)(Counted*, int))vt[0])(o, 1);
    }
    return self;
}
}   // namespace ns_NiPointer_AddCellGrassTask_operator_assign_ExtraDataList

// @f4 0x1400acc50
namespace ns_NiPointer_AddCellGrassTask_operator_assign_ExtraDataList_2 {
struct Counted { void* vtbl; char pad[0x28]; volatile long refs; };
struct Holder { Counted* ptr; };
Holder* NiPointer_AddCellGrassTask_operator_assign_ExtraDataList_2(Holder* self, Counted* n) {
    Counted* o = self->ptr;
    if (o == n) return self;
    if (n) _InterlockedIncrement(&n->refs);
    self->ptr = n;
    if (o && _InterlockedDecrement(&o->refs) == 0) {
        void** vt = (void**)o->vtbl;
        ((void(*)(Counted*, int))vt[0])(o, 1);
    }
    return self;
}
}   // namespace ns_NiPointer_AddCellGrassTask_operator_assign_ExtraDataList_2

// @f4 0x1400acc90
namespace ns_NiPointer_BSLight_operator_assign_ExtraDataList {
struct RefCounted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
};

struct RefPtr
{
    RefCounted* object;
};

RefPtr& NiPointer_BSLight_operator_assign_ExtraDataList(RefPtr* self, RefPtr* source)
{
    RefCounted* next = source->object;
    RefCounted* previous = self->object;
    if (previous != next)
    {
        if (next != NULL)
            _InterlockedIncrement(&next->refCount);
        self->object = next;
        if (previous != NULL)
        {
            if (_InterlockedDecrement(&previous->refCount) == 0)
                previous->unknown008();
        }
    }
    return *self;
}
}   // namespace ns_NiPointer_BSLight_operator_assign_ExtraDataList

// @f4 0x1400accd0
namespace ns_NiPointer_BSMultiBound_operator_assign_ExtraDataList {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_BSMultiBound_operator_assign_ExtraDataList(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_BSMultiBound_operator_assign_ExtraDataList

// @f4 0x1400acd10
namespace ns_NiPointer_BSMultiBoundRoom_operator_assign_ExtraDataList {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_BSMultiBoundRoom_operator_assign_ExtraDataList(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_BSMultiBoundRoom_operator_assign_ExtraDataList

// @f4 0x1400acd50
namespace ns_NiPointer_BSOcclusionShape_operator_assign {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_BSOcclusionShape_operator_assign(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_BSOcclusionShape_operator_assign

// @f4 0x1400acd90
namespace ns_NiPointer_BSPortal_operator_assign {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_BSPortal_operator_assign(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_BSPortal_operator_assign

// @f4 0x1400acdd0
namespace ns_NiPointer_NiLight_operator_assign_ExtraDataList {
struct Ref {
    virtual void f0();
    virtual void f1();
    long ref;
};
struct S { Ref* ptr; };

S* NiPointer_NiLight_operator_assign_ExtraDataList(S* self, Ref** pp)
{
    Ref* p = *pp;
    Ref* old = self->ptr;
    if (old == p)
        return self;
    if (p)
        _InterlockedIncrement(&p->ref);
    self->ptr = p;
    if (old) {
        if (_InterlockedDecrement(&old->ref) == 0)
            old->f1();
    }
    return self;
}
}   // namespace ns_NiPointer_NiLight_operator_assign_ExtraDataList

// @f4 0x1400ace10
namespace ns_NiPointer_NiNode_operator_assign_ExtraDataList {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_NiNode_operator_assign_ExtraDataList(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_NiNode_operator_assign_ExtraDataList

// @f4 0x1400acef0
namespace ns_NiTransform_operator_assign {
// A matrix row. Assignment goes through the by-value setter: the game copies the first component through a general
// register and the other three through SSE registers, which is how this forwarding compiles.
class NiPoint4
{
public:
    NiPoint4& operator=(const NiPoint4& src)
    {
        Set(src.x, src.y, src.z, src.w);
        return *this;
    }

    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }

    float x;
    float y;
    float z;
    float w;
};

class NiMatrix3
{
public:
    NiMatrix3& operator=(const NiMatrix3& __that)
    {
        for (int i = 0; i < 3; i++)
            m_pEntry[i] = __that.m_pEntry[i];
        return *this;
    }

    NiPoint4 m_pEntry[3];
};

class NiTransform
{
public:
    NiTransform& operator=(const NiTransform& __that);

    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

// src: PC_PDB_2019 0x1400acef0
NiTransform& NiTransform::operator=(const NiTransform& __that)
{
    m_Rotate = __that.m_Rotate;
    m_Translate = __that.m_Translate;
    m_fScale = __that.m_fScale;
    return *this;
}
}   // namespace ns_NiTransform_operator_assign

// @f4 0x1400acf80
namespace ns_BSTBTreePolicy_NoOpFunctor_operator_assign {
// Does nothing (an empty override or callback).
void BSTBTreePolicy_NoOpFunctor_operator_assign()
{
}
}   // namespace ns_BSTBTreePolicy_NoOpFunctor_operator_assign

// @f4 0x1400acf90
namespace ns_BSTScatterTableKernel_NoOpPreviousValueFunctor_operator_assign_uint_BSTSetKeyValuePolicy {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpPreviousValueFunctor_operator_assign_uint_BSTSetKeyValuePolicy()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpPreviousValueFunctor_operator_assign_uint_BSTSetKeyValuePolicy

// @f4 0x1400acfa0
namespace ns_REFR_LIGHT_operator_assign {
struct RefCounted {
    virtual void Vfn0();
    virtual void Vfn8();
    long refCount;
};

template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer& operator=(const BSTSmartPointer& rhs) {
        T* oldPtr = ptr;
        T* newPtr = rhs.ptr;
        if (oldPtr != newPtr) {
            if (newPtr) {
                _InterlockedIncrement(&newPtr->refCount);
            }
            ptr = newPtr;
            if (oldPtr) {
                long count = _InterlockedDecrement(&oldPtr->refCount);
                if (count == 0)
                    oldPtr->Vfn8();
            }
        }
        return *this;
    }
    T* ptr;
};

struct PairObj {
    BSTSmartPointer<RefCounted> a;
    BSTSmartPointer<RefCounted> b;
    uint32_t c;

    PairObj& REFR_LIGHT_operator_assign(const PairObj& rhs);
};

PairObj& PairObj::REFR_LIGHT_operator_assign(const PairObj& rhs) {
    a = rhs.a;
    b = rhs.b;
    c = rhs.c;
    return *this;
}
}   // namespace ns_REFR_LIGHT_operator_assign

// @f4 0x1400ad110
namespace ns_BSTArrayConstIterator_BGSLocationRefType_operator_ne {
bool BSTArrayConstIterator_BGSLocationRefType_operator_ne(const void *const *left, const void *const *right) {
  return *left != *right;
}
}   // namespace ns_BSTArrayConstIterator_BGSLocationRefType_operator_ne

// @f4 0x1400ad120
namespace ns_BSTArrayConstIterator_NiAVObject_operator_ne {
class NiObject {
public:
    bool BSTArrayConstIterator_NiAVObject_operator_ne(const NiObject* other);

    void* vtable;
};

bool NiObject::BSTArrayConstIterator_NiAVObject_operator_ne(const NiObject* other)
{
    return vtable != other->vtable;
}
}   // namespace ns_BSTArrayConstIterator_NiAVObject_operator_ne

// @f4 0x1400ad130
namespace ns_BSTArrayConstIterator_BSTTuple_BSFixedString_BSFixedString_operator_ne {
class NiObject {
public:
    bool BSTArrayConstIterator_BSTTuple_BSFixedString_BSFixedString_operator_ne(const NiObject* other);

    void* vtable;
};

bool NiObject::BSTArrayConstIterator_BSTTuple_BSFixedString_BSFixedString_operator_ne(const NiObject* other)
{
    return vtable != other->vtable;
}
}   // namespace ns_BSTArrayConstIterator_BSTTuple_BSFixedString_BSFixedString_operator_ne

// @f4 0x1400ad140
namespace ns_BSTArrayConstIterator_ExtraPowerLinks_Element_operator_ne {
class NiObject {
public:
    bool BSTArrayConstIterator_ExtraPowerLinks_Element_operator_ne(const NiObject* other);

    void* vtable;
};

bool NiObject::BSTArrayConstIterator_ExtraPowerLinks_Element_operator_ne(const NiObject* other)
{
    return vtable != other->vtable;
}
}   // namespace ns_BSTArrayConstIterator_ExtraPowerLinks_Element_operator_ne

// @f4 0x1400ad150
namespace ns_BSTArrayConstIterator_FACTION_RANK_operator_ne {
class NiObject {
public:
    bool BSTArrayConstIterator_FACTION_RANK_operator_ne(const NiObject* other);

    void* vtable;
};

bool NiObject::BSTArrayConstIterator_FACTION_RANK_operator_ne(const NiObject* other)
{
    return vtable != other->vtable;
}
}   // namespace ns_BSTArrayConstIterator_FACTION_RANK_operator_ne

// @f4 0x1400ad160
namespace ns_BSTArrayConstIterator_ExtraFollower_FollowerInfo_operator_ne {
class NiObject {
public:
    bool BSTArrayConstIterator_ExtraFollower_FollowerInfo_operator_ne(const NiObject* other);

    void* vtable;
};

bool NiObject::BSTArrayConstIterator_ExtraFollower_FollowerInfo_operator_ne(const NiObject* other)
{
    return vtable != other->vtable;
}
}   // namespace ns_BSTArrayConstIterator_ExtraFollower_FollowerInfo_operator_ne

// @f4 0x1400ad170
namespace ns_BSTArrayConstIterator_ExtraLinkedRef_LinkedRef_operator_ne {
class NiObject {
public:
    bool BSTArrayConstIterator_ExtraLinkedRef_LinkedRef_operator_ne(const NiObject* other);

    void* vtable;
};

bool NiObject::BSTArrayConstIterator_ExtraLinkedRef_LinkedRef_operator_ne(const NiObject* other)
{
    return vtable != other->vtable;
}
}   // namespace ns_BSTArrayConstIterator_ExtraLinkedRef_LinkedRef_operator_ne

// @f4 0x1400ad180
namespace ns_BSTArrayConstIterator_ExtraLinkedRefChildren_LinkedRefChild_operator_ne {
class NiObject {
public:
    bool BSTArrayConstIterator_ExtraLinkedRefChildren_LinkedRefChild_operator_ne(const NiObject* other);

    void* vtable;
};

bool NiObject::BSTArrayConstIterator_ExtraLinkedRefChildren_LinkedRefChild_operator_ne(const NiObject* other)
{
    return vtable != other->vtable;
}
}   // namespace ns_BSTArrayConstIterator_ExtraLinkedRefChildren_LinkedRefChild_operator_ne

// @f4 0x1400ad190
namespace ns_BSTArrayConstIterator_SubgraphHandle_operator_ne {
class NiObject {
public:
    bool BSTArrayConstIterator_SubgraphHandle_operator_ne(const NiObject* other);

    void* vtable;
};

bool NiObject::BSTArrayConstIterator_SubgraphHandle_operator_ne(const NiObject* other)
{
    return vtable != other->vtable;
}
}   // namespace ns_BSTArrayConstIterator_SubgraphHandle_operator_ne

// @f4 0x1400ad1a0
namespace ns_BSTArrayConstIterator_operator_ne_BSTSmartPointer {
class NiObject {
public:
    bool BSTArrayConstIterator_operator_ne_BSTSmartPointer(const NiObject* other);

    void* vtable;
};

bool NiObject::BSTArrayConstIterator_operator_ne_BSTSmartPointer(const NiObject* other)
{
    return vtable != other->vtable;
}
}   // namespace ns_BSTArrayConstIterator_operator_ne_BSTSmartPointer

// @f4 0x1400ad1b0
namespace ns_BSTSmartPointer_operator_ne_BSAnimationGraphManager {
struct PointerAtStart {
  void *pointer;
};

bool BSTSmartPointer_operator_ne_BSAnimationGraphManager(PointerAtStart *object, void *value) {
  return object->pointer != value;
}
}   // namespace ns_BSTSmartPointer_operator_ne_BSAnimationGraphManager

// @f4 0x1400ad1c0
namespace ns_BSUntypedPointerHandle_21_5_operator_ne_ExtraDataList {
// BSUntypedPointerHandle_21_5_operator_ne_ExtraDataList: reports whether the two referenced values differ.
bool BSUntypedPointerHandle_21_5_operator_ne_ExtraDataList(int *a, int *b) {
  return *a != *b;
}
}   // namespace ns_BSUntypedPointerHandle_21_5_operator_ne_ExtraDataList

// @f4 0x1400ad1d0
namespace ns_BSUntypedPointerHandle_21_5_operator_ne_int {
unsigned int BSUntypedPointerHandle_21_5_operator_ne_int(const unsigned int* value)
{
    return *value != 0;
}
}   // namespace ns_BSUntypedPointerHandle_21_5_operator_ne_int

// @f4 0x1400ad1e0
namespace ns_BSSoundHandle_operator_ne {
bool BSSoundHandle_operator_ne(const unsigned int* left, const unsigned int* right)
{
    return *right != *left;
}
}   // namespace ns_BSSoundHandle_operator_ne

// @f4 0x1400ad1f0
namespace ns_BSTObjectArena_Iterator_operator_ne_NiAVObject {
class NiObject {
public:
    bool BSTObjectArena_Iterator_operator_ne_NiAVObject(const NiObject* other);

    void* vtable;
};

bool NiObject::BSTObjectArena_Iterator_operator_ne_NiAVObject(const NiObject* other)
{
    return vtable != other->vtable;
}
}   // namespace ns_BSTObjectArena_Iterator_operator_ne_NiAVObject

// @f4 0x1400ad230
namespace ns_BSTArray_float_BSTArrayHeapAllocator_operator_index {
struct Object
{
    uint32_t* BSTArray_float_BSTArrayHeapAllocator_operator_index(uint32_t index) const;

    uint32_t* items; // 0x00
};

// The address of the item at the index.
uint32_t* Object::BSTArray_float_BSTArrayHeapAllocator_operator_index(uint32_t index) const
{
    return &items[index];
}
}   // namespace ns_BSTArray_float_BSTArrayHeapAllocator_operator_index

// @f4 0x1400ad240
namespace ns_BSTArray_BGSLocationRefType_BSTArrayHeapAllocator_operator_index_ExtraDataList {
// BSTArray_BGSLocationRefType_BSTArrayHeapAllocator_operator_index_ExtraDataList: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object {
    uint64_t* data;  // 00

    uint64_t* BSTArray_BGSLocationRefType_BSTArrayHeapAllocator_operator_index_ExtraDataList(uint32_t a_index);
};

uint64_t* Object::BSTArray_BGSLocationRefType_BSTArrayHeapAllocator_operator_index_ExtraDataList(uint32_t a_index)
{
    return &data[a_index];
}
}   // namespace ns_BSTArray_BGSLocationRefType_BSTArrayHeapAllocator_operator_index_ExtraDataList

// @f4 0x1400ad250
namespace ns_BSTArray_BGSLocationRefType_BSTArrayHeapAllocator_operator_index_ExtraDataList_2 {
// BSTArray_BGSLocationRefType_BSTArrayHeapAllocator_operator_index_ExtraDataList_2: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object {
    uint64_t* data;  // 00

    uint64_t* BSTArray_BGSLocationRefType_BSTArrayHeapAllocator_operator_index_ExtraDataList_2(uint32_t a_index);
};

uint64_t* Object::BSTArray_BGSLocationRefType_BSTArrayHeapAllocator_operator_index_ExtraDataList_2(uint32_t a_index)
{
    return &data[a_index];
}
}   // namespace ns_BSTArray_BGSLocationRefType_BSTArrayHeapAllocator_operator_index_ExtraDataList_2

// @f4 0x1400ad260
namespace ns_BSTArray_DismemberedLimb_BSTArrayHeapAllocator_operator_index {
// BSTArray_DismemberedLimb_BSTArrayHeapAllocator_operator_index: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object {
    uint64_t* data;  // 00

    uint64_t* BSTArray_DismemberedLimb_BSTArrayHeapAllocator_operator_index(uint32_t a_index);
};

uint64_t* Object::BSTArray_DismemberedLimb_BSTArrayHeapAllocator_operator_index(uint32_t a_index)
{
    return &data[a_index];
}
}   // namespace ns_BSTArray_DismemberedLimb_BSTArrayHeapAllocator_operator_index

// @f4 0x1400ad270
namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_operator_index {
// BSTArray_NiAVObject_BSTArrayHeapAllocator_operator_index: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object {
    uint64_t* data;  // 00

    uint64_t* BSTArray_NiAVObject_BSTArrayHeapAllocator_operator_index(uint32_t a_index);
};

uint64_t* Object::BSTArray_NiAVObject_BSTArrayHeapAllocator_operator_index(uint32_t a_index)
{
    return &data[a_index];
}
}   // namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_operator_index

// @f4 0x1400ad280
namespace ns_BSTArray_TESForm_BSTArrayHeapAllocator_operator_index_ExtraDataList {
// BSTArray_TESForm_BSTArrayHeapAllocator_operator_index_ExtraDataList: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object {
    uint64_t* data;  // 00

    uint64_t* BSTArray_TESForm_BSTArrayHeapAllocator_operator_index_ExtraDataList(uint32_t a_index);
};

uint64_t* Object::BSTArray_TESForm_BSTArrayHeapAllocator_operator_index_ExtraDataList(uint32_t a_index)
{
    return &data[a_index];
}
}   // namespace ns_BSTArray_TESForm_BSTArrayHeapAllocator_operator_index_ExtraDataList

// @f4 0x1400ad290
namespace ns_BSTArray_TESForm_BSTArrayHeapAllocator_operator_index_ExtraDataList_2 {
// BSTArray_TESForm_BSTArrayHeapAllocator_operator_index_ExtraDataList_2: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object {
    uint64_t* data;  // 00

    uint64_t* BSTArray_TESForm_BSTArrayHeapAllocator_operator_index_ExtraDataList_2(uint32_t a_index);
};

uint64_t* Object::BSTArray_TESForm_BSTArrayHeapAllocator_operator_index_ExtraDataList_2(uint32_t a_index)
{
    return &data[a_index];
}
}   // namespace ns_BSTArray_TESForm_BSTArrayHeapAllocator_operator_index_ExtraDataList_2

// @f4 0x1400ad2a0
namespace ns_BSTArray_BGSKeyword_BSTArrayHeapAllocator_operator_index {
// BSTArray_BGSKeyword_BSTArrayHeapAllocator_operator_index: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object {
    uint64_t* data;  // 00

    uint64_t* BSTArray_BGSKeyword_BSTArrayHeapAllocator_operator_index(uint32_t a_index);
};

uint64_t* Object::BSTArray_BGSKeyword_BSTArrayHeapAllocator_operator_index(uint32_t a_index)
{
    return &data[a_index];
}
}   // namespace ns_BSTArray_BGSKeyword_BSTArrayHeapAllocator_operator_index

// @f4 0x1400ad2b0
namespace ns_BSTArray_operator_index_ExtraMissingRefIDs {
// Array of 8-byte entries kept inline while the top bit of the header is set, else on the heap.
struct SmallEntryArray
{
    uint32_t header;
    uint32_t pad04;
    union
    {
        uint64_t inlineEntries[1];  // 0x08
        uint64_t* heapEntries;      // 0x08
    };

    uint64_t* BSTArray_operator_index_ExtraMissingRefIDs(uint32_t index);
};

// Returns the address of the entry at index, wherever the entries are stored.
uint64_t* SmallEntryArray::BSTArray_operator_index_ExtraMissingRefIDs(uint32_t index)
{
    uint64_t* entries = (header & 0x80000000) ? inlineEntries : heapEntries;
    return &entries[index];
}
}   // namespace ns_BSTArray_operator_index_ExtraMissingRefIDs

// @f4 0x1400ad2d0
namespace ns_BSTArray_BGSRefAliasInstanceData_BSTArrayHeapAllocator_operator_index {
struct Entry
{
    uint8_t unknown000[0x18];
};

Entry* BSTArray_BGSRefAliasInstanceData_BSTArrayHeapAllocator_operator_index(Entry* const& object, uint32_t index)
{
    return object + index;
}
}   // namespace ns_BSTArray_BGSRefAliasInstanceData_BSTArrayHeapAllocator_operator_index

// @f4 0x1400ad2e0
namespace ns_BSTArray_FACTION_RANK_BSTArrayHeapAllocator_operator_index_ExtraDataList {
struct Item
{
    uint64_t unk00;
    uint64_t unk08;
};

struct Object
{
    Item* BSTArray_FACTION_RANK_BSTArrayHeapAllocator_operator_index_ExtraDataList(uint32_t index) const;

    Item* items; // 0x00
};

// The address of the item at the index.
Item* Object::BSTArray_FACTION_RANK_BSTArrayHeapAllocator_operator_index_ExtraDataList(uint32_t index) const
{
    return &items[index];
}
}   // namespace ns_BSTArray_FACTION_RANK_BSTArrayHeapAllocator_operator_index_ExtraDataList

// @f4 0x1400ad2f0
namespace ns_BSTArray_FACTION_RANK_BSTArrayHeapAllocator_operator_index_ExtraDataList_2 {
struct Item
{
    uint64_t unk00;
    uint64_t unk08;
};

struct Object
{
    Item* BSTArray_FACTION_RANK_BSTArrayHeapAllocator_operator_index_ExtraDataList_2(uint32_t index) const;

    Item* items; // 0x00
};

// The address of the item at the index.
Item* Object::BSTArray_FACTION_RANK_BSTArrayHeapAllocator_operator_index_ExtraDataList_2(uint32_t index) const
{
    return &items[index];
}
}   // namespace ns_BSTArray_FACTION_RANK_BSTArrayHeapAllocator_operator_index_ExtraDataList_2

// @f4 0x1400ad300
namespace ns_BSTArray_ExtraFollower_FollowerInfo_BSTArrayHeapAllocator_operator_index_ExtraDataList {
// BSTArray_ExtraFollower_FollowerInfo_BSTArrayHeapAllocator_operator_index_ExtraDataList: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object {
    uint64_t* data;  // 00

    uint64_t* BSTArray_ExtraFollower_FollowerInfo_BSTArrayHeapAllocator_operator_index_ExtraDataList(uint32_t a_index);
};

uint64_t* Object::BSTArray_ExtraFollower_FollowerInfo_BSTArrayHeapAllocator_operator_index_ExtraDataList(uint32_t a_index)
{
    return &data[a_index];
}
}   // namespace ns_BSTArray_ExtraFollower_FollowerInfo_BSTArrayHeapAllocator_operator_index_ExtraDataList

// @f4 0x1400ad310
namespace ns_BSTArray_ExtraFollower_FollowerInfo_BSTArrayHeapAllocator_operator_index_ExtraDataList_2 {
// BSTArray_ExtraFollower_FollowerInfo_BSTArrayHeapAllocator_operator_index_ExtraDataList_2: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object {
    uint64_t* data;  // 00

    uint64_t* BSTArray_ExtraFollower_FollowerInfo_BSTArrayHeapAllocator_operator_index_ExtraDataList_2(uint32_t a_index);
};

uint64_t* Object::BSTArray_ExtraFollower_FollowerInfo_BSTArrayHeapAllocator_operator_index_ExtraDataList_2(uint32_t a_index)
{
    return &data[a_index];
}
}   // namespace ns_BSTArray_ExtraFollower_FollowerInfo_BSTArrayHeapAllocator_operator_index_ExtraDataList_2

// @f4 0x1400ad320
namespace ns_BSTArray_operator_index_ExtraGuardedRefData {
struct Entry {
  uint64_t first;
  uint64_t second;
  uint64_t third;
};

const Entry *BSTArray_operator_index_ExtraGuardedRefData(const Entry *const *entries, uint32_t index) {
  return *entries + index;
}
}   // namespace ns_BSTArray_operator_index_ExtraGuardedRefData

// @f4 0x1400ad330
namespace ns_BSTArray_operator_index_ExtraDataList {
struct SmallArray16 {
    uint32_t flags;
    uint32_t unk04;
    void* data;
};

void* BSTArray_operator_index_ExtraDataList(SmallArray16* self, uint32_t index)
{
    void* base = (self->flags & 0x80000000u) ? (void*)((char*)self + 8) : self->data;
    return (char*)base + (uint64_t)index * 16;
}
}   // namespace ns_BSTArray_operator_index_ExtraDataList

// @f4 0x1400ad360
namespace ns_BSTArray_operator_index_ExtraDataList_2 {
struct SmallArray16b {
    uint32_t flags;
    uint32_t unk04;
    void* data;
};

void* BSTArray_operator_index_ExtraDataList_2(SmallArray16b* self, uint32_t index)
{
    void* base = (self->flags & 0x80000000u) ? (void*)((char*)self + 8) : self->data;
    return (char*)base + (uint64_t)index * 16;
}
}   // namespace ns_BSTArray_operator_index_ExtraDataList_2

// @f4 0x1400ad390
namespace ns_BSTArray_SubgraphHandle_BSTSmallArrayHeapAllocator_16_operator_index {
struct SmallArray8b {
    uint32_t flags;
    uint32_t unk04;
    void* data;
};

void* BSTArray_SubgraphHandle_BSTSmallArrayHeapAllocator_16_operator_index(SmallArray8b* self, uint32_t index)
{
    void* base = (self->flags & 0x80000000u) ? (void*)((char*)self + 8) : self->data;
    return (char*)base + (uint64_t)index * 8;
}
}   // namespace ns_BSTArray_SubgraphHandle_BSTSmallArrayHeapAllocator_16_operator_index

// @f4 0x1400ad3b0
namespace ns_BSTArray_operator_index_RefrInteraction {
// BSTArray_operator_index_RefrInteraction: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object {
    uint64_t* data;  // 00

    uint64_t* BSTArray_operator_index_RefrInteraction(uint32_t a_index);
};

uint64_t* Object::BSTArray_operator_index_RefrInteraction(uint32_t a_index)
{
    return &data[a_index];
}
}   // namespace ns_BSTArray_operator_index_RefrInteraction

// @f4 0x1400ad3c0
namespace ns_BSTArray_AITimeStamp_BSTArrayHeapAllocator_operator_index {
// src: PDB 1.10.155
struct AITimeStamp {
    uint32_t value;
};

// BSTArray<AITimeStamp, BSTArrayHeapAllocator>: the buffer pointer is the first member.  src: PDB 1.10.155
struct AITimeStampArray {
    AITimeStamp* pBuffer; // +0
};

// BSTArray<AITimeStamp, BSTArrayHeapAllocator>::operator[]  src: PDB 1.10.155
AITimeStamp* BSTArray_AITimeStamp_BSTArrayHeapAllocator_operator_index(AITimeStampArray* this_, unsigned int aiIndex)
{
    return &this_->pBuffer[aiIndex];
}
}   // namespace ns_BSTArray_AITimeStamp_BSTArrayHeapAllocator_operator_index

// @f4 0x1400ad3d0
namespace ns_BSTArray_BGSObjectInstance_BSTArrayHeapAllocator_operator_index {
struct Item
{
    uint64_t unk00;
    uint64_t unk08;
};

struct Object
{
    Item* BSTArray_BGSObjectInstance_BSTArrayHeapAllocator_operator_index(uint32_t index) const;

    Item* items; // 0x00
};

// The address of the item at the index.
Item* Object::BSTArray_BGSObjectInstance_BSTArrayHeapAllocator_operator_index(uint32_t index) const
{
    return &items[index];
}
}   // namespace ns_BSTArray_BGSObjectInstance_BSTArrayHeapAllocator_operator_index

// @f4 0x1400ad3e0
namespace ns_BSTSmartPointer_operator_cast_void_cdecl_void_BSInputEnableLayer {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderPtr {
    void* ptr;
};

void* BSTSmartPointer_operator_cast_void_cdecl_void_BSInputEnableLayer(HolderPtr* self)
{
    return !self->ptr ? nullptr : (void*)&BSTSmartPointerPrivate_IfHelperDummy;
}
}   // namespace ns_BSTSmartPointer_operator_cast_void_cdecl_void_BSInputEnableLayer

// @f4 0x1400ad400
namespace ns_BSTSmartPointer_operator_cast_void_cdecl_void_RefrInteraction {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderPtr2 {
    void* ptr;
};

void* BSTSmartPointer_operator_cast_void_cdecl_void_RefrInteraction(HolderPtr2* self)
{
    return !self->ptr ? nullptr : (void*)&BSTSmartPointerPrivate_IfHelperDummy;
}
}   // namespace ns_BSTSmartPointer_operator_cast_void_cdecl_void_RefrInteraction

// @f4 0x1400ad420
namespace ns_BSTSmartPointer_operator_cast_void_cdecl_void_TBO_InstanceData {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderPtr3 {
    void* ptr;
};

void* BSTSmartPointer_operator_cast_void_cdecl_void_TBO_InstanceData(HolderPtr3* self)
{
    return !self->ptr ? nullptr : (void*)&BSTSmartPointerPrivate_IfHelperDummy;
}
}   // namespace ns_BSTSmartPointer_operator_cast_void_cdecl_void_TBO_InstanceData

// @f4 0x1400ad440
namespace ns_BSUntypedPointerHandle_21_5_operator_cast_unsigned_int {
// BSUntypedPointerHandle_21_5_operator_cast_unsigned_int: reads a 32-bit value at the object's first field and
// returns it.
int BSUntypedPointerHandle_21_5_operator_cast_unsigned_int(int* self)
{
    return *self;
}
}   // namespace ns_BSUntypedPointerHandle_21_5_operator_cast_unsigned_int

// @f4 0x1400ad450
namespace ns_NiPointer_ActorCause_operator_cast_ActorCause {
struct FirstWordHolder
{
    void* first;    // 0x00
};

// Returns the pointer held in the object's first field.
void* NiPointer_ActorCause_operator_cast_ActorCause(FirstWordHolder* object)
{
    return object->first;
}
}   // namespace ns_NiPointer_ActorCause_operator_cast_ActorCause

// @f4 0x1400ad460
namespace ns_NiPointer_BSMultiBound_operator_cast_BSMultiBound {
struct FirstWordHolderB
{
    void* first;    // 0x00
};

// Returns the pointer held in the object's first field.
void* NiPointer_BSMultiBound_operator_cast_BSMultiBound(FirstWordHolderB* object)
{
    return object->first;
}
}   // namespace ns_NiPointer_BSMultiBound_operator_cast_BSMultiBound

// @f4 0x1400ad470
namespace ns_NiPointer_BSMultiBoundRoom_operator_cast_BSMultiBoundRoom {
void* NiPointer_BSMultiBoundRoom_operator_cast_BSMultiBoundRoom(void** slot)
{
    return *slot;
}
}   // namespace ns_NiPointer_BSMultiBoundRoom_operator_cast_BSMultiBoundRoom

// @f4 0x1400ad480
namespace ns_NiPointer_BSOcclusionShape_operator_cast_BSOcclusionShape {
// An object whose first member is a pointer.
struct FirstPointerHolderB
{
    void* pointer;                   // 0x00
};

// Returns the pointer stored at the start of the object.
void* NiPointer_BSOcclusionShape_operator_cast_BSOcclusionShape(const FirstPointerHolderB* holder)
{
    return holder->pointer;
}
}   // namespace ns_NiPointer_BSOcclusionShape_operator_cast_BSOcclusionShape

// @f4 0x1400ad490
namespace ns_NiPointer_BSPortal_operator_cast_BSPortal {
void* NiPointer_BSPortal_operator_cast_BSPortal(void** slot)
{
    return *slot;
}
}   // namespace ns_NiPointer_BSPortal_operator_cast_BSPortal

// @f4 0x1400ad4a0
namespace ns_NiPointer_CellHfCollision_operator_cast_CellHfCollision {
// An object whose first member is a pointer.
struct FirstPointerHolder
{
    void* pointer;                   // 0x00
};

// Returns the pointer stored at the start of the object.
void* NiPointer_CellHfCollision_operator_cast_CellHfCollision(const FirstPointerHolder* holder)
{
    return holder->pointer;
}
}   // namespace ns_NiPointer_CellHfCollision_operator_cast_CellHfCollision

// @f4 0x1400ad4b0
namespace ns_NiPointer_NiNode_operator_cast_NiNode {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t NiPointer_NiNode_operator_cast_NiNode(Owner* p) { return p->value; }
}   // namespace ns_NiPointer_NiNode_operator_cast_NiNode

// @f4 0x1400ad4c0
namespace ns_NiPointer_bhkWorld_operator_cast_bhkWorld {
// An object whose first member is a pointer.
struct FirstPointerHolderC
{
    void* pointer;                   // 0x00
};

// Returns the pointer stored at the start of the object.
void* NiPointer_bhkWorld_operator_cast_bhkWorld(const FirstPointerHolderC* holder)
{
    return holder->pointer;
}
}   // namespace ns_NiPointer_bhkWorld_operator_cast_bhkWorld

// @f4 0x1400ad4d0
namespace ns_BGSLoadGameSubBuffer_operator_cast_bool {
bool BGSLoadGameSubBuffer_operator_cast_bool(void* const* block)
{
    return block[0] != NULL;
}
}   // namespace ns_BGSLoadGameSubBuffer_operator_cast_bool

// @f4 0x1400ad4e0
namespace ns_Setting_operator_cast_unsigned_int {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint8_t unknown0[8];
    int value;
};

// Reads the value through argument 1.
int Setting_operator_cast_unsigned_int(Owner* p) { return p->value; }
}   // namespace ns_Setting_operator_cast_unsigned_int

// @f4 0x1400ad4f0
namespace ns_Setting_operator_cast_char {
// Hands back the pointer held at offset 8 of the object in rcx.
struct SecondPointerHolder
{
    void *unk00;
    void *unk08;
};

void *Setting_operator_cast_char(SecondPointerHolder *self)
{
    return self->unk08;
}
}   // namespace ns_Setting_operator_cast_char

// @f4 0x1400ad500
namespace ns_BSTSmartPointer_operator_arrow_RefrInteraction {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTSmartPointer_operator_arrow_RefrInteraction(Owner* p) { return p->value; }
}   // namespace ns_BSTSmartPointer_operator_arrow_RefrInteraction

// @f4 0x1400ad510
namespace ns_NiPointer_ActorCause_operator_arrow {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t NiPointer_ActorCause_operator_arrow(Owner* p) { return p->value; }
}   // namespace ns_NiPointer_ActorCause_operator_arrow

// @f4 0x1400ad520
namespace ns_BSTArrayConstIterator_ExtraFollower_FollowerInfo_operator_mul {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTArrayConstIterator_ExtraFollower_FollowerInfo_operator_mul(Owner* p) { return p->value; }
}   // namespace ns_BSTArrayConstIterator_ExtraFollower_FollowerInfo_operator_mul

// @f4 0x1400ad530
namespace ns_BSTArrayConstIterator_SubgraphHandle_operator_mul {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTArrayConstIterator_SubgraphHandle_operator_mul(Owner* p) { return p->value; }
}   // namespace ns_BSTArrayConstIterator_SubgraphHandle_operator_mul

// @f4 0x1400ad540
namespace ns_BSTArrayIterator_BGSLocationRefType_operator_mul {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTArrayIterator_BGSLocationRefType_operator_mul(Owner* p) { return p->value; }
}   // namespace ns_BSTArrayIterator_BGSLocationRefType_operator_mul

// @f4 0x1400ad550
namespace ns_BSTArrayIterator_NiAVObject_operator_mul {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTArrayIterator_NiAVObject_operator_mul(Owner* p) { return p->value; }
}   // namespace ns_BSTArrayIterator_NiAVObject_operator_mul

// @f4 0x1400ad560
namespace ns_BSTArrayIterator_BSTTuple_BSFixedString_BSFixedString_operator_mul {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTArrayIterator_BSTTuple_BSFixedString_BSFixedString_operator_mul(Owner* p) { return p->value; }
}   // namespace ns_BSTArrayIterator_BSTTuple_BSFixedString_BSFixedString_operator_mul

// @f4 0x1400ad570
namespace ns_BSTArrayIterator_ExtraPowerLinks_Element_operator_mul {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTArrayIterator_ExtraPowerLinks_Element_operator_mul(Owner* p) { return p->value; }
}   // namespace ns_BSTArrayIterator_ExtraPowerLinks_Element_operator_mul

// @f4 0x1400ad580
namespace ns_BSTArrayIterator_FACTION_RANK_operator_mul {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTArrayIterator_FACTION_RANK_operator_mul(Owner* p) { return p->value; }
}   // namespace ns_BSTArrayIterator_FACTION_RANK_operator_mul

// @f4 0x1400ad590
namespace ns_BSTArrayIterator_ExtraLinkedRef_LinkedRef_operator_mul {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTArrayIterator_ExtraLinkedRef_LinkedRef_operator_mul(Owner* p) { return p->value; }
}   // namespace ns_BSTArrayIterator_ExtraLinkedRef_LinkedRef_operator_mul

// @f4 0x1400ad5a0
namespace ns_BSTArrayIterator_ExtraLinkedRefChildren_LinkedRefChild_operator_mul {
// Returns the pointer stored at the start of the object.
void* BSTArrayIterator_ExtraLinkedRefChildren_LinkedRefChild_operator_mul(void** object)
{
    return *object;
}
}   // namespace ns_BSTArrayIterator_ExtraLinkedRefChildren_LinkedRefChild_operator_mul
