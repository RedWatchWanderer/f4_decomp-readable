// Functions of shared/misc/BGSDecalManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <xmmintrin.h>
#include <stdint.h>
#include <intrin.h>
#include <new>
#include "NiRefObject.h"
#include <string.h>
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include <emmintrin.h>
#include "MemoryManager.h"
#include <cstdint>
#include <cstring>
#include <immintrin.h>

// @f4 0x140183860
namespace ns_BGSDecalGroup_RemoveAllDecals {
// src: PC_PDB_2019 0x140183860

class TaskQueueInterface
{
public:
    void QueueRemoveDecal(unsigned int uiDecal, bool abPermanent);
};

// The engine's dynamic array: the allocator's block, then the element count.
template <class T, class Alloc>
class BSTArray : public Alloc, public BSTArrayBase
{
public:
    // Frees the element block and forgets the contents.
    void Release()
    {
        if (this->data)
        {
            BSTArrayHeapAllocator::Deallocate();
            this->size = 0;
        }
    }
};

struct DECAL_CREATION_DATA;

class BGSDecalGroup
{
public:
    void RemoveAllDecals();

private:
    bool bPermanentGroup;   // +0x00
    bool bManualSaveLoad;   // +0x01
    char m_pad02[0x06];     // +0x02

    BSTArray<unsigned int, BSTArrayHeapAllocator> kDecalGroupA;                 // +0x08
    BSTArray<DECAL_CREATION_DATA*, BSTArrayHeapAllocator> PendingDecalsA;       // +0x20
};

extern "C" void* BSTSingletonSDMBase_pinstanceS_48;
extern "C" TaskQueueInterface* TaskQueueInterface_pInstance;

// Queues every decal of this group for removal and frees the group's list.
void BGSDecalGroup::RemoveAllDecals()
{
    if (BSTSingletonSDMBase_pinstanceS_48 != 0)
    {
        for (unsigned int i = 0; i < kDecalGroupA.size; ++i)
            TaskQueueInterface_pInstance->QueueRemoveDecal(((unsigned int*)kDecalGroupA.data)[i],
                bPermanentGroup);
    }

    kDecalGroupA.Release();
}
}   // namespace ns_BGSDecalGroup_RemoveAllDecals

// @f4 0x1401838d0
namespace ns_BGSDecalGroup_SaveDecalGroup {
// Does nothing (an empty override or callback).
void BGSDecalGroup_SaveDecalGroup()
{
}
}   // namespace ns_BGSDecalGroup_SaveDecalGroup

// @f4 0x1401838e0
namespace ns_BGSDecalGroup_LoadDecalGroup {
// Does nothing (an empty override or callback).
void BGSDecalGroup_LoadDecalGroup()
{
}
}   // namespace ns_BGSDecalGroup_LoadDecalGroup

// @f4 0x1401838f0
namespace ns_lambda_71b4343a_operator_call {
struct UpdateVisitor;
struct UpdateOwner;
struct UpdateEvent;

struct UpdateState
{
    uint8_t updateScratch[0xe8];
    UpdateEvent* pendingEvent;
};
struct UpdateEvent
{
    int32_t remainingUpdates;
    bool completed;
    UpdateOwner* owner;
    UpdateState* state;
};

void BGSDecalEmitter_Update(UpdateEvent* event);
void BGSDecalEmitter_scalar_deleting_dtor(UpdateEvent* event, uint32_t flags);

int lambda_71b4343a_operator_call(UpdateVisitor* visitor, UpdateEvent** event, bool* removed)
{
    if (*event)
    {
        BGSDecalEmitter_Update(*event);
        if ((*event)->completed)
        {
            (*event)->state->pendingEvent = 0;
            if (*event)
                BGSDecalEmitter_scalar_deleting_dtor(*event, 1);
            *removed = true;
        }
    }
    return 1;
}
}   // namespace ns_lambda_71b4343a_operator_call

// @f4 0x140183950
namespace ns_lambda_71b4343a_helper_func_cdecl {
extern "C" void BGSDecalEmitter_Update(void* self);
extern "C" void BGSDecalEmitter_scalar_deleting_dtor(void* self, int flag);

struct Cls {
    void* ptr;
};

extern "C" int lambda_71b4343a_helper_func_cdecl(Cls* self, uint8_t* out)
{
    void* p = self->ptr;
    if (p != nullptr) {
        BGSDecalEmitter_Update(p);
        void* q = self->ptr;
        if (*reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(q) + 4) != 0) {
            void* r = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(q) + 0x10);
            *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(r) + 0xe8) = 0;
            void* s = self->ptr;
            if (s != nullptr) {
                BGSDecalEmitter_scalar_deleting_dtor(s, 1);
            }
            *out = 1;
        }
    }
    return 1;
}
}   // namespace ns_lambda_71b4343a_helper_func_cdecl

// @f4 0x1401839e0
namespace ns_lambda_021bdc3a_operator_call {
struct C_1401839e0
{
    char pad0[0xa0];
    __m128 pos;         // 0xa0
    float radiusA;      // 0xb0
    float radiusB;      // 0xb4
    char pad1[0xc4 - 0xb8];
    uint16_t count;     // 0xc4
};

struct B_1401839e0
{
    char pad[0x38];
    C_1401839e0* target;
};

struct A_1401839e0
{
    char pad0[0x30];
    __m128 pos;         // 0x30
    char pad1[0x8c - 0x40];
    float rA;           // 0x8c
    float rB;           // 0x90
    char pad2[0xb8 - 0x94];
    float divisor;      // 0xb8
    char pad3[0xe0 - 0xbc];
    uint8_t flag;       // 0xe0
};

struct Closure
{
    A_1401839e0* a;
    bool* result;

    int lambda_021bdc3a_operator_call(B_1401839e0* b);
};

static float Max_(float a, float b) { return a > b ? a : b; }
int Closure::lambda_021bdc3a_operator_call(B_1401839e0* b)
{
    C_1401839e0* c = b->target;
    if (c)
    {
        A_1401839e0* self = a;
        if ((c->count > 0) == self->flag)
        {
            float r1 = Max_(c->radiusA, c->radiusB);
            __m128 d = _mm_sub_ps(self->pos, c->pos);
            d = _mm_mul_ps(d, d);
            float r2 = Max_(self->rA, self->rB);
            float lim = (r2 + r1) * (r2 + r1) / self->divisor;
            float dist = d.m128_f32[0] + d.m128_f32[1] + d.m128_f32[2];
            if (!(dist > lim)) { *result = 0; return 0; }
        }
    }
    return 1;
}
}   // namespace ns_lambda_021bdc3a_operator_call

// @f4 0x140183ac0
namespace ns_lambda_25264f67_operator_call {
extern uint8_t BSLightingShaderProperty_ms_RTTI;

class ShaderProperty
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual const void* GetRTTI() const;

    uint8_t pad08[0xE2 - 0x08];
    uint16_t count;
};

struct Leaf
{
    uint8_t pad000[0x138];
    ShaderProperty* shaderProperty;
};

struct Captures
{
    uint16_t* count;
    uint32_t* last;
};

// src: PC_PDB_2019 0x140183ac0
int lambda_25264f67_operator_call(void* self, Leaf* apGeometry)
{
    Captures* captures = (Captures*)self;
    ShaderProperty* property = apGeometry->shaderProperty;
    bool sameType = false;
    if (property)
    {
        sameType = property->GetRTTI() == &BSLightingShaderProperty_ms_RTTI;
    }
    if (sameType && property->count > 1)
    {
        *captures->count = property->count;
        *captures->last = (*captures->count >> 1) - 1;
        return 1;
    }
    return 0;
}
}   // namespace ns_lambda_25264f67_operator_call

// @f4 0x140183b50
namespace ns_lambda_09e6c714_operator_call {
struct NiRTTI;

extern NiRTTI BSLightingShaderProperty_ms_RTTI;

class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
};

class RenderPassTarget : public NiObject
{
public:
    uint8_t unk08[0xda];
    uint16_t passIndex;
};

struct VisitedObject
{
    uint8_t unk000[0x138];
    RenderPassTarget* target;
};

void BSLightingShaderProperty_UpdateStencilRef(RenderPassTarget* target, uint16_t passIndex);

inline bool IsExactKindOf(const NiRTTI& rtti, const NiObject* object)
{
    bool result = false;
    if (object)
        result = object->GetRTTI() == &rtti;
    return result;
}

struct SetPassIndexVisitor
{
    const uint16_t* passIndex;

    int lambda_09e6c714_operator_call(VisitedObject* object);
};

int SetPassIndexVisitor::lambda_09e6c714_operator_call(VisitedObject* object)
{
    RenderPassTarget* target = object->target;
    if (IsExactKindOf(BSLightingShaderProperty_ms_RTTI, target) && target->passIndex != *passIndex)
    {
        target->passIndex = *passIndex;
        BSLightingShaderProperty_UpdateStencilRef(target, *passIndex);
    }
    return 0;
}
}   // namespace ns_lambda_09e6c714_operator_call

// @f4 0x140183d80
namespace ns_lambda_c8617226_operator_call {
extern "C" void* BSTempEffectScreenSpaceDecal_ms_RTTI;

struct lambda_c8617226_operator_call_Obj {
    void** vtable;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

struct lambda_c8617226_operator_call_Src {
    void** vtable;
};

extern "C" int32_t lambda_c8617226_operator_call(lambda_c8617226_operator_call_Src* self, lambda_c8617226_operator_call_Obj* obj, uint8_t* out)
{
    if (obj != nullptr) {
        void** vtable = obj->vtable;
        typedef void* (*GetTypeFn)(void*);
        void* type = reinterpret_cast<GetTypeFn>(vtable[2])(obj);
        if (type == &BSTempEffectScreenSpaceDecal_ms_RTTI) {
            void** srcVtable = self->vtable;
            void* expected = srcVtable[0];
            if (obj->unk18 == expected) {
                *out = 1;
            }
        }
    }
    return 1;
}
}   // namespace ns_lambda_c8617226_operator_call

// @f4 0x140183e00
namespace ns_lambda_1a4c5243_operator_call {
extern "C" void* BSTempEffectScreenSpaceDecal_ms_RTTI;

struct lambda_c8617226_operator_call_Obj {
    void** vtable;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

struct lambda_c8617226_operator_call_Src {
    void** vtable;
};

extern "C" int32_t lambda_1a4c5243_operator_call(lambda_c8617226_operator_call_Src* self, lambda_c8617226_operator_call_Obj* obj, uint8_t* out)
{
    if (obj != nullptr) {
        void** vtable = obj->vtable;
        typedef void* (*GetTypeFn)(void*);
        void* type = reinterpret_cast<GetTypeFn>(vtable[2])(obj);
        if (type == &BSTempEffectScreenSpaceDecal_ms_RTTI) {
            void** srcVtable = self->vtable;
            void* expected = srcVtable[0];
            if (obj->unk18 == expected) {
                *out = 1;
            }
        }
    }
    return 1;
}
}   // namespace ns_lambda_1a4c5243_operator_call

// @f4 0x140183e80
namespace ns_lambda_5b5d2d1a_operator_call {
extern "C" void BGSDecalEmitter_scalar_deleting_dtor(void* self, int flag);

struct Cls {
    void* unk00;
    uint8_t unk08[0x08];
    void* unk10;
    uint8_t unk18[0xd0];
    uint64_t unkE8;
};

extern "C" int lambda_5b5d2d1a_operator_call(void** self, Cls* a2, uint8_t* a3)
{
    Cls* r10 = a2;
    if (a2 != nullptr) {
        void* r9 = a2->unk10;
        if (r9 != nullptr) {
            void* v = *self;
            void* v2 = *static_cast<void**>(v);
            if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r9) + 0x18) == v2) {
                *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(r9) + 0xe8) = 0;
                BGSDecalEmitter_scalar_deleting_dtor(r10, 1);
                *a3 = 1;
            }
        }
    }
    return 1;
}
}   // namespace ns_lambda_5b5d2d1a_operator_call

// @f4 0x140183ef0
namespace ns_lambda_144a85a2_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_144a85a2_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(static_cast<char*>(BSTSingletonSDMBase_pinstanceS) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_144a85a2_operator_call

// @f4 0x140183f70
namespace ns_lambda_e90f5a9a_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_e90f5a9a_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_2) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_e90f5a9a_operator_call

// @f4 0x140184040
namespace ns_lambda_87099b0d_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_87099b0d_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_87099b0d_operator_call

// @f4 0x140184090
namespace ns_lambda_87099b0d_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_87099b0d_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_87099b0d_helper_func_cdecl

// @f4 0x140184110
namespace ns_lambda_e22655ed_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool lambda_e22655ed_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_e22655ed_operator_call

// @f4 0x140184130
namespace ns_lambda_e22655ed_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_e22655ed_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, item);
    return true;
}
}   // namespace ns_lambda_e22655ed_helper_func_cdecl

// @f4 0x140184160
namespace ns_BSTArray_Add_BSTempEffectScreenSpaceDecal {
struct RefCounted {
    void* field_00;
    unsigned int refCount;
};

struct RefPointer {
    RefPointer(RefCounted* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    RefCounted* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int BSTArray_Add_BSTempEffectScreenSpaceDecal(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSTempEffectScreenSpaceDecal

// @f4 0x1401841d0
namespace ns_BSLoadGameAVObject_NiAVObject {
class NiRefObject {
public:
    virtual void v00();
    virtual void DeleteThis();
    volatile long refCount;
};

template <class T>
struct NiPointer {
    __forceinline NiPointer& operator=(T* rhs) {
        T* old = object;
        if (old != rhs) {
            if (rhs) {
                _InterlockedIncrement(&rhs->refCount);
            }
            object = rhs;
            if (old) {
                if (_InterlockedDecrement(&old->refCount) == 0) {
                    old->DeleteThis();
                }
            }
        }
        return *this;
    }
    T* object;
};

struct Source;
struct RawHolder {
    NiRefObject* object;
    uint64_t extra;
};
bool BSLoadGameAVObject_BGSLoadGameBuffer_NiAVObject_bool_bool(Source* source, RawHolder* result);

// Fetches the object into result.
bool BSLoadGameAVObject_NiAVObject(Source* source, NiPointer<NiRefObject>& result) {
    RawHolder holder;
    holder.object = 0;
    bool found = BSLoadGameAVObject_BGSLoadGameBuffer_NiAVObject_bool_bool(source, &holder);
    result = holder.object;
    return found;
}
}   // namespace ns_BSLoadGameAVObject_NiAVObject

// @f4 0x140184240
namespace ns_ClearArray_BGSDecalEmitter_BSTArrayHeapAllocator {
// Clears an array of owned records: destroys every element, then frees the block when asked.

// The empty functor handed to the element-destroy pass.
struct DestroyFunctor {
};

// An array of record pointers: heap block, then the element count.
struct RecordArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

void BSTArray_ForEach_BSContainer_ArrayElementDeleter_BGSDecalEmitter(RecordArray* array, DestroyFunctor* functor);

void ClearArray_BGSDecalEmitter_BSTArrayHeapAllocator(RecordArray* array, bool freeMemory)
{
    DestroyFunctor functor;
    BSTArray_ForEach_BSContainer_ArrayElementDeleter_BGSDecalEmitter(array, &functor);
    if (array->heap.data) {
        if (freeMemory) {
            array->heap.Deallocate();
        }
        array->base.size = 0;
    }
}
}   // namespace ns_ClearArray_BGSDecalEmitter_BSTArrayHeapAllocator

// @f4 0x140184ea0
namespace ns_BSTArray_ForEach_lambda_021bdc3a {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// The placement a temporary decal effect was created with; only the members the overlap test reads (names assumed).
struct DecalPlacement
{
    unsigned char aucUnknown00[0xa0];   // +0x00
    __m128 kPosition;                   // +0xa0
    float fWidth;                       // +0xb0
    float fHeight;                      // +0xb4
    unsigned char aucUnknownB8[0x0c];   // +0xb8
    unsigned short usSubTextures;       // +0xc4
};

// src: PC_PDB_2019 (BSTempEffect: the manager's temporary effects; the decal placement pointer at 0x38 is assumed)
class BSTempEffect : public NiRefObject
{
public:
    unsigned char aucUnknown10[0x28];   // +0x10
    DecalPlacement* pPlacement;         // +0x38
};

// The decal being placed, compared against the existing ones (names assumed).
struct DecalQuery
{
    unsigned char aucUnknown00[0x30];   // +0x00
    __m128 kPosition;                   // +0x30
    unsigned char aucUnknown40[0x4c];   // +0x40
    float fWidth;                       // +0x8c
    float fHeight;                      // +0x90
    unsigned char aucUnknown94[0x24];   // +0x94
    float fSpacing;                     // +0xb8
    unsigned char aucUnknownBC[0x24];   // +0xbc
    bool bHasSubTextures;               // +0xe0
};

struct DecalOverlapLambda;
static BSContainer::ForEachResult lambda_021bdc3a_operator_call(const DecalOverlapLambda* apLambda, BSTempEffect* apEffect);

// Closure of the overlap test lambda: the query and the "may place" result.
struct DecalOverlapLambda
{
    BSContainer::ForEachResult operator()(BSTempEffect* apEffect) const { return lambda_021bdc3a_operator_call(this, apEffect); }

    const DecalQuery* pQuery;   // +0x00
    bool* pbCanPlace;           // +0x08
};

// src: RTTI (BSTArray<NiPointer<BSTempEffect>,BSTArrayHeapAllocator>; only the iteration this file needs)
template <class T>
class BSTArray
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        const T& operator*() const { return *pItem; }
        const_iterator& operator++() { ++pItem; return *this; }
        bool operator!=(const const_iterator& arOther) const { return pItem != arOther.pItem; }

    private:
        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(uiSize == 0 ? 0 : pData); }
    const_iterator end() const { return const_iterator(uiSize == 0 ? 0 : pData + uiSize); }

    // Calls the functor on each item until it returns something other than Continue.
    template <class F>
    BSContainer::ForEachResult ForEach(const F& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = arFunctor(*it);
            if (eResult != BSContainer::kContinue)
                break;
        }
        return eResult;
    }

    T* pData;                 // +0x00
    unsigned int uiCapacity;  // +0x08
    unsigned int uiPad0C;     // +0x0c
    unsigned int uiSize;      // +0x10
};

// BSTArray<NiPointer<BSTempEffect>,BSTArrayHeapAllocator>::ForEach<lambda> for the decal overlap lambda: the
// array is the first parameter, then the lambda.
// src: PC_PDB_2019 0x140184ea0
BSContainer::ForEachResult BSTArray_ForEach_lambda_021bdc3a(const BSTArray<NiPointer<BSTempEffect> >& arArray, const DecalOverlapLambda& arFunctor)
{
    return arArray.ForEach(arFunctor);
}

// The lambda body: stops at the first existing decal that overlaps the query.
static BSContainer::ForEachResult lambda_021bdc3a_operator_call(const DecalOverlapLambda* apLambda, BSTempEffect* apEffect)
{
    const DecalPlacement* pPlacement = apEffect->pPlacement;
    if (pPlacement)
    {
        const DecalQuery* pQuery = apLambda->pQuery;
        if ((pPlacement->usSubTextures > 0) == pQuery->bHasSubTextures)
        {
            const float fExtent = pPlacement->fWidth > pPlacement->fHeight ? pPlacement->fWidth : pPlacement->fHeight;
            __m128 kDelta = _mm_sub_ps(pQuery->kPosition, pPlacement->kPosition);
            kDelta = _mm_mul_ps(kDelta, kDelta);
            float afDelta[4];
            _mm_storeu_ps(afDelta, kDelta);
            const float fQueryExtent = pQuery->fWidth > pQuery->fHeight ? pQuery->fWidth : pQuery->fHeight;
            const float fReach = fQueryExtent + fExtent;
            const float fLimit = fReach * fReach / pQuery->fSpacing;
            if (!(afDelta[1] + afDelta[0] + afDelta[2] > fLimit))
            {
                *apLambda->pbCanPlace = false;
                return BSContainer::kStop;
            }
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BSTArray_ForEach_lambda_021bdc3a

// @f4 0x140184f00
namespace ns_BGSDecalManager_ForEachDecal_lambda_021bdc3a {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// The placement a temporary decal effect was created with; only the members the overlap test reads (names assumed).
struct DecalPlacement
{
    unsigned char aucUnknown00[0xa0];   // +0x00
    __m128 kPosition;                   // +0xa0
    float fWidth;                       // +0xb0
    float fHeight;                      // +0xb4
    unsigned char aucUnknownB8[0x0c];   // +0xb8
    unsigned short usSubTextures;       // +0xc4
};

// src: PC_PDB_2019 (BSTempEffect: the manager's temporary effects; the decal placement pointer at 0x38 is assumed)
class BSTempEffect : public NiRefObject
{
public:
    unsigned char aucUnknown10[0x28];   // +0x10
    DecalPlacement* pPlacement;         // +0x38
};

// The decal being placed, compared against the existing ones (names assumed).
struct DecalQuery
{
    unsigned char aucUnknown00[0x30];   // +0x00
    __m128 kPosition;                   // +0x30
    unsigned char aucUnknown40[0x4c];   // +0x40
    float fWidth;                       // +0x8c
    float fHeight;                      // +0x90
    unsigned char aucUnknown94[0x24];   // +0x94
    float fSpacing;                     // +0xb8
    unsigned char aucUnknownBC[0x24];   // +0xbc
    bool bHasSubTextures;               // +0xe0
};

struct DecalOverlapLambda;
static BSContainer::ForEachResult lambda_021bdc3a_operator_call(const DecalOverlapLambda* apLambda, BSTempEffect* apEffect);

// Closure of the overlap test lambda: the query and the "may place" result.
struct DecalOverlapLambda
{
    BSContainer::ForEachResult operator()(BSTempEffect* apEffect) const { return lambda_021bdc3a_operator_call(this, apEffect); }

    const DecalQuery* pQuery;   // +0x00
    bool* pbCanPlace;           // +0x08
};

// src: RTTI (BSTArray<NiPointer<BSTempEffect>,BSTArrayHeapAllocator>; only the iteration this file needs)
template <class T>
class BSTArray
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        const T& operator*() const { return *pItem; }
        const_iterator& operator++() { ++pItem; return *this; }
        bool operator!=(const const_iterator& arOther) const { return pItem != arOther.pItem; }

    private:
        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(uiSize == 0 ? 0 : pData); }
    const_iterator end() const { return const_iterator(uiSize == 0 ? 0 : pData + uiSize); }

    // Calls the functor on each item until it returns something other than Continue.
    template <class F>
    BSContainer::ForEachResult ForEach(const F& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = arFunctor(*it);
            if (eResult != BSContainer::kContinue)
                break;
        }
        return eResult;
    }

    T* pData;                 // +0x00
    unsigned int uiCapacity;  // +0x08
    unsigned int uiPad0C;     // +0x0c
    unsigned int uiSize;      // +0x10
};

class BGSDecalManager
{
public:
    unsigned char aucUnknown000[0x21b8];          // +0x00
    BSTArray<NiPointer<BSTempEffect> > kDecals;   // +0x21b8

    template <class FUNCTOR>
    void ForEachDecal(const FUNCTOR& arFunctor) const;
};

// src: PC_PDB_2019 0x140184f00
template <>
void BGSDecalManager::ForEachDecal<DecalOverlapLambda>(const DecalOverlapLambda& arFunctor) const
{
    kDecals.ForEach(arFunctor);
}

// The lambda body: stops at the first existing decal that overlaps the query.
static BSContainer::ForEachResult lambda_021bdc3a_operator_call(const DecalOverlapLambda* apLambda, BSTempEffect* apEffect)
{
    const DecalPlacement* pPlacement = apEffect->pPlacement;
    if (pPlacement)
    {
        const DecalQuery* pQuery = apLambda->pQuery;
        if ((pPlacement->usSubTextures > 0) == pQuery->bHasSubTextures)
        {
            const float fExtent = pPlacement->fWidth > pPlacement->fHeight ? pPlacement->fWidth : pPlacement->fHeight;
            __m128 kDelta = _mm_sub_ps(pQuery->kPosition, pPlacement->kPosition);
            kDelta = _mm_mul_ps(kDelta, kDelta);
            float afDelta[4];
            _mm_storeu_ps(afDelta, kDelta);
            const float fQueryExtent = pQuery->fWidth > pQuery->fHeight ? pQuery->fWidth : pQuery->fHeight;
            const float fReach = fQueryExtent + fExtent;
            const float fLimit = fReach * fReach / pQuery->fSpacing;
            if (!(afDelta[1] + afDelta[0] + afDelta[2] > fLimit))
            {
                *apLambda->pbCanPlace = false;
                return BSContainer::kStop;
            }
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BGSDecalManager_ForEachDecal_lambda_021bdc3a

// @f4 0x140184f50
namespace ns_BSVisit_TraverseScenegraphAVObjects_DoAddDecal {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int DoAddDecal_operator_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_DoAddDecal(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = DoAddDecal_operator_call(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects_DoAddDecal(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_DoAddDecal

// @f4 0x140185020
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_09e6c714 {
class Unknown_Node;
class Unknown_Leaf;

// A scene-graph object: slot 4 returns it as a node with children, slot 8 as a leaf.
class Unknown_Object {
public:
    virtual ~Unknown_Object();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual Unknown_Node* AsNode();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual Unknown_Leaf* AsLeaf();
};

typedef unsigned short ChildCount;
typedef Unknown_Object* ChildPointer;

// A node with an array of children and a 16-bit child count.
class Unknown_Node {
public:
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
    void* unka0;
    void* unka8;
    void* unkb0;
    void* unkb8;
    void* unkc0;
    void* unkc8;
    void* unkd0;
    void* unkd8;
    void* unke0;
    void* unke8;
    void* unkf0;
    void* unkf8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    ChildPointer* unk128;
    short unk130;
    ChildCount unk132;
};

// Called for every leaf; a result of 1 stops the walk.
int lambda_09e6c714_operator_call(void* context, Unknown_Leaf* leaf);

// Visits every leaf under object; stops as soon as a visit returns 1.
int BSVisit_TraverseScenegraphGeometries_lambda_09e6c714(Unknown_Object* object, void* context)
{
    int result = 0;
    if (object) {
        Unknown_Leaf* leaf = object->AsLeaf();
        if (leaf) {
            result = lambda_09e6c714_operator_call(context, leaf);
        } else {
            Unknown_Node* node = object->AsNode();
            if (node) {
                unsigned int count = node->unk132;
                for (unsigned int i = 0; i < count && result != 1; ++i) {
                    Unknown_Object* child = node->unk128[i];
                    result = BSVisit_TraverseScenegraphGeometries_lambda_09e6c714(child, context);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_09e6c714

// @f4 0x1401850e0
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_25264f67 {
struct Node;
struct Leaf;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf* AsLeaf();
};

struct Node {
    uint8_t unk00[0x128];
    Object** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int lambda_25264f67_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_lambda_25264f67(Object* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf* leaf = object->AsLeaf()) {
            result = lambda_25264f67_operator_call(visitor, leaf);
        } else if (Node* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_lambda_25264f67(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_25264f67

// @f4 0x1401851f0
namespace ns_BSTArray_BGSDecalEmitter_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BGSDecalEmitter_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BGSDecalEmitter_BSTArrayHeapAllocator_ctor

// @f4 0x140185210
namespace ns_BSTArray_NiPointer_BGSDecalNode_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_NiPointer_BGSDecalNode_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_NiPointer_BGSDecalNode_BSTArrayHeapAllocator_ctor

// @f4 0x140185230
namespace ns_BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_ctor

// @f4 0x140185310
namespace ns_BSTCommonStaticMessageQueue_BGSDecalManager_PendingSkinnedDecal_128_ctor {
extern "C" void BSTLocklessQueue_ObjQueueBase_ctor_BGSDecalManager(void* self);
extern "C" void* BSTCommonStaticMessageQueue_vftable;

struct BSTCommonStaticMessageQueue {
    void* vtable;
    uint8_t unk08[0x2078];
    void* unk2080;
};

extern "C" BSTCommonStaticMessageQueue* BSTCommonStaticMessageQueue_BGSDecalManager_PendingSkinnedDecal_128_ctor(BSTCommonStaticMessageQueue* self)
{
    void* inner = reinterpret_cast<uint8_t*>(self) + 0x80;
    self->vtable = &BSTCommonStaticMessageQueue_vftable;
    if (inner != nullptr) {
        BSTLocklessQueue_ObjQueueBase_ctor_BGSDecalManager(inner);
        self->unk2080 = inner;
    } else {
        self->unk2080 = nullptr;
    }
    return self;
}
}   // namespace ns_BSTCommonStaticMessageQueue_BGSDecalManager_PendingSkinnedDecal_128_ctor

// @f4 0x1401853b0
namespace ns_ConcreteTempEffectFactory_BSTempEffectScreenSpaceDecal_2_ctor {
uint64_t ITempEffectFactory_RegisterFactory(uint8_t, uint64_t);

extern unsigned char ConcreteTempEffectFactory_BSTempEffectScreenSpaceDecal_2_vftable[];

uint64_t ConcreteTempEffectFactory_BSTempEffectScreenSpaceDecal_2_ctor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(ConcreteTempEffectFactory_BSTempEffectScreenSpaceDecal_2_vftable);
    ITempEffectFactory_RegisterFactory(2, arg1);
    return arg1;
}
}   // namespace ns_ConcreteTempEffectFactory_BSTempEffectScreenSpaceDecal_2_ctor

// @f4 0x140185500
namespace ns_BSTLocklessQueue_ObjMultiProdCons_ctor_BGSDecalManager {
void BSTLocklessQueue_ObjQueueBase_ctor_BGSDecalManager(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor_BGSDecalManager(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_BGSDecalManager(apThis);
	return apThis;
}
}   // namespace ns_BSTLocklessQueue_ObjMultiProdCons_ctor_BGSDecalManager

// @f4 0x140185520
namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_BGSDecalManager {
class BGSDecalManager {
public:
    struct PendingSkinnedDecal {
        void* geometry;
        void* decal;
        unsigned char parameters[8];
        PendingSkinnedDecal() : geometry(0), decal(0) {}
    };
};
extern void BSTLocklessQueue_PtrMultiProdCons_Add_BGSDecalManager_PendingSkinnedDecal(void* self, void* apElement);

namespace BSTLocklessQueue {
template<class T, int Capacity, int Mode>
class PtrMultiProdCons {
    __declspec(align(64)) T* QueueA[Capacity];
    volatile unsigned uiQueueStart;
    char startIsolation[124];
    volatile unsigned uiQueueFetched;
    char fetchedIsolation[124];
    volatile unsigned uiQueueEnd;
    char endIsolation[124];
    volatile unsigned uiQueueAlloced;
    char allocationIsolation[124];

public:
    PtrMultiProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
        uiQueueFetched = 0;
        uiQueueAlloced = 0;
    }
};
template<class Queue, class T, int Count, int Mode> class ObjQueueBase {
    T ObjectA[Count];
    __declspec(align(128)) Queue Queued;
    Queue Free;
    ObjQueueBase();
};
typedef PtrMultiProdCons<BGSDecalManager::PendingSkinnedDecal, 256, 0> PointerQueue;

template <>
// src: PC_PDB_2019 0x140185520
ObjQueueBase<PointerQueue, BGSDecalManager::PendingSkinnedDecal, 128, 0>::ObjQueueBase() {
    for (unsigned i = 0; i < 128; ++i)
        BSTLocklessQueue_PtrMultiProdCons_Add_BGSDecalManager_PendingSkinnedDecal(&Free, &ObjectA[i]);
}
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_BGSDecalManager

// @f4 0x140185710
namespace ns_BSTLocklessQueue_PtrMultiProdCons_ctor_BGSDecalManager {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x800];
    uint32_t count800;
    char unknown804[0x7c];
    uint32_t count880;
    char unknown884[0x7c];
    uint32_t count900;
    char unknown904[0x7c];
    uint32_t count980;

    Buffers* BSTLocklessQueue_PtrMultiProdCons_ctor_BGSDecalManager();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::BSTLocklessQueue_PtrMultiProdCons_ctor_BGSDecalManager()
{
    memset(data, 0, sizeof(data));
    count800 = 0;
    count900 = 0;
    count880 = 0;
    count980 = 0;
    return this;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_ctor_BGSDecalManager

// @f4 0x140185760
namespace ns_SettingT_INIPrefSettingCollection_ctor_char_int {
extern "C" {
    extern void* SettingT_INIPrefSettingCollection_vftable[];
    extern __declspec(thread) uint32_t etMemContextS_2;
    extern void __fastcall SettingT_INIPrefSettingCollection_InitCollection();
}

struct _140185760_Coll {
    virtual void v0() = 0;
    virtual void __fastcall Register(void* setting) = 0;
};

extern "C" _140185760_Coll* SettingT_INIPrefSettingCollection_pCollection;

struct _140185760_Setting {
    void* vtbl;
    uint32_t name;
    uint32_t pad0c;
    void* defVal;

    // src: reasoned name
    _140185760_Setting(void* a2, uint32_t a3);
};

_140185760_Setting::_140185760_Setting(void* a2, uint32_t a3)
    : defVal(a2), name(a3), vtbl(SettingT_INIPrefSettingCollection_vftable)
{
    uint32_t saved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INIPrefSettingCollection_InitCollection();
    SettingT_INIPrefSettingCollection_pCollection->Register(this);
    etMemContextS_2 = saved;
}
}   // namespace ns_SettingT_INIPrefSettingCollection_ctor_char_int

// @f4 0x1401857e0
namespace ns_SettingT_INIPrefSettingCollection_ctor_char_u_int {
extern "C" {
    extern void* SettingT_INIPrefSettingCollection_vftable[];
    extern __declspec(thread) uint32_t etMemContextS_2;
    extern void __fastcall SettingT_INIPrefSettingCollection_InitCollection();
}

struct _1401857e0_Coll {
    virtual void v0() = 0;
    virtual void __fastcall Register(void* setting) = 0;
};

extern "C" _1401857e0_Coll* SettingT_INIPrefSettingCollection_pCollection;

struct _1401857e0_Setting {
    void* vtbl;
    uint32_t name;
    uint32_t pad0c;
    void* defVal;

    // src: reasoned name
    _1401857e0_Setting(void* a2, uint32_t a3);
};

_1401857e0_Setting::_1401857e0_Setting(void* a2, uint32_t a3)
    : defVal(a2), name(a3), vtbl(SettingT_INIPrefSettingCollection_vftable)
{
    uint32_t saved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INIPrefSettingCollection_InitCollection();
    SettingT_INIPrefSettingCollection_pCollection->Register(this);
    etMemContextS_2 = saved;
}
}   // namespace ns_SettingT_INIPrefSettingCollection_ctor_char_u_int

// @f4 0x140185860
namespace ns_BSMultiBoundAABB_ctor_NiPoint3_NiPoint3 {
struct BoundsVTable;

struct Point3
{
    float x;
    float y;
    float z;
};

struct __declspec(align(16)) AlignedPoint3
{
    Point3 position;
};

struct __declspec(align(16)) MultiBoundShape
{
    const BoundsVTable* vtable;
    uint32_t referenceCount;
    uint64_t boundFlags;
    uint32_t updateCount;
};

struct MultiBoundBox : MultiBoundShape
{
    AlignedPoint3 center;
    AlignedPoint3 extent;
};

extern const BoundsVTable BSMultiBoundAABB_vftable;
void BSMultiBoundShape_ctor(MultiBoundShape* bounds);

MultiBoundBox* BSMultiBoundAABB_ctor_NiPoint3_NiPoint3(MultiBoundBox* box, const Point3& center, const Point3& extent)
{
    BSMultiBoundShape_ctor(box);
    box->vtable = &BSMultiBoundAABB_vftable;
    box->center.position = center;
    box->extent.position = extent;
    return box;
}
}   // namespace ns_BSMultiBoundAABB_ctor_NiPoint3_NiPoint3

// @f4 0x1401858c0
namespace ns_BSMultiBoundOBB_ctor_NiPoint3_NiPoint3_NiMatrix3 {
// A 3x3 rotation stored as three 16-byte rows.  src: modding community
__declspec(align(16)) struct NiMatrix3
{
    float entry[3][4];
};

extern const void* BSMultiBoundAABB_vftable[];  // BSMultiBoundAABB vtable  src: RTTI
extern const void* BSMultiBoundOBB_vftable[];  // BSMultiBoundOBB vtable  src: RTTI

void BSMultiBoundShape_ctor(void* shape);

// An oriented bounding box for a multibound.  src: RTTI
struct BSMultiBoundOBB
{
    const void* const* vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    NiPoint3 center;
    float unk2c;
    NiPoint3 size;
    float unk3c;
    NiMatrix3 rotation;

    BSMultiBoundOBB* BSMultiBoundOBB_ctor_NiPoint3_NiPoint3_NiMatrix3(const NiPoint3& boxCenter, const NiPoint3& boxSize, const NiMatrix3& boxRotation);
};

// Builds the box: the shape base, then the axis-aligned part (center and size), then the rotation.
BSMultiBoundOBB* BSMultiBoundOBB::BSMultiBoundOBB_ctor_NiPoint3_NiPoint3_NiMatrix3(const NiPoint3& boxCenter, const NiPoint3& boxSize, const NiMatrix3& boxRotation)
{
    BSMultiBoundShape_ctor(this);
    vtable = BSMultiBoundAABB_vftable;
    center.x = boxCenter.x;
    center.y = boxCenter.y;
    center.z = boxCenter.z;
    size.x = boxSize.x;
    size.y = boxSize.y;
    size.z = boxSize.z;
    vtable = BSMultiBoundOBB_vftable;
    _mm_store_ps(rotation.entry[0], _mm_load_ps(boxRotation.entry[0]));
    _mm_store_ps(rotation.entry[1], _mm_load_ps(boxRotation.entry[1]));
    _mm_store_ps(rotation.entry[2], _mm_load_ps(boxRotation.entry[2]));
    return this;
}
}   // namespace ns_BSMultiBoundOBB_ctor_NiPoint3_NiPoint3_NiMatrix3

// @f4 0x140185950
namespace ns_BSTempEffectScreenSpaceDecal_ctor_BSDeferredDecal_BSDFDecal_DECAL_CREATION_DATA {
struct Object;
struct BSTempEffectScreenSpaceDecal;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x98];
    void* m98; // +0x98
    uint8_t pada0[0x2d];
    unsigned char mcd; // +0xcd
    uint8_t padce[0xe];
    float mdc; // +0xdc
};

struct BSTempEffectScreenSpaceDecal
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    unsigned char m30; // +0x30
    uint8_t pad31[0x7];
    Object4* m38; // +0x38
};

struct Object3
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern unsigned char BSTempEffectScreenSpaceDecal_vftable[];
extern void* BSShaderManager_St;
void BSTempEffect_ctor_TESObjectCELL_float(void*, void*, float);
void ShadowSceneNode_AddDecal(void*, void*);

void* BSTempEffectScreenSpaceDecal_ctor_BSDeferredDecal_BSDFDecal_DECAL_CREATION_DATA(BSTempEffectScreenSpaceDecal* apThis, Object3* apDecal, Object* arDecalData)
{
    BSTempEffect_ctor_TESObjectCELL_float(apThis, arDecalData->m98, arDecalData->mdc);
    apThis->m0 = BSTempEffectScreenSpaceDecal_vftable;
    apThis->m30 = arDecalData->mcd;
    (&apThis->m38)[0] = 0;
    ShadowSceneNode_AddDecal(BSShaderManager_St, apDecal);
    if ((void*)apThis->m38 != (void*)apDecal)
    {
        Object4* value5 = apThis->m38;
        if (apDecal != 0)
        {
            void* value4 = apThis->m38;
            _InterlockedIncrement((long*)&apDecal->m8);
            value5 = (Object4*)value4;
        }
        apThis->m38 = (Object4*)apDecal;
        if (value5 != 0)
        {
            long count0 = _InterlockedDecrement((long*)&value5->m8);
            if (count0 == 0)
            {
                value5->vf1();
            }
        }
    }
    return apThis;
}
}   // namespace ns_BSTempEffectScreenSpaceDecal_ctor_BSDeferredDecal_BSDFDecal_DECAL_CREATION_DATA

// @f4 0x1401859f0
namespace ns_BSTempEffectScreenSpaceDecal_ctor_void {
struct Object
{
	void** pVtable;
	char pad08[0x28];
	unsigned char u30;
	char pad31[0x7];
	unsigned __int64 u38;
};
extern void* BSTempEffectScreenSpaceDecal_vftable[];
void BSTempEffect_ctor_void(Object* apThis);

Object* BSTempEffectScreenSpaceDecal_ctor_void(Object* apThis)
{
	BSTempEffect_ctor_void(apThis);
	apThis->pVtable = BSTempEffectScreenSpaceDecal_vftable;
	apThis->u30 = 0;
	apThis->u38 = 0;
	return apThis;
}
}   // namespace ns_BSTempEffectScreenSpaceDecal_ctor_void

// @f4 0x140185a20
namespace ns_DECAL_CREATION_DATA_ctor {
// src: PC_PDB_2019 (class name)
class NiPoint3 {
public:
    NiPoint3& operator=(const NiPoint3& pt)
    {
        x = pt.x;
        y = pt.y;
        z = pt.z;
        return *this;
    }
    float x;
    float y;
    float z;
};
// One row of a rotation.  src: reasoned (four floats, as CommonLibF4's NiMatrix3 rows)
struct NiMatrixRow {
    NiMatrixRow& operator=(const NiMatrixRow& row)
    {
        Set(row.x, row.y, row.z, row.w);
        return *this;
    }
    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }
    float x, y, z, w;
};
// A rotation: three rows of four floats.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class NiMatrix3 {
public:
    NiMatrix3& operator=(const NiMatrix3& mat)
    {
        for (int i = 0; i < 3; ++i)
            rows[i] = mat.rows[i];
        return *this;
    }
    NiMatrixRow rows[3];
};
// A colour.  src: PC_PDB_2019 (class name); layout src: modding community (Gamebryo)
class NiColor {
public:
    NiColor() : r(0), g(0), b(0) {}
    NiColor(float fR, float fG, float fB) : r(fR), g(fG), b(fB) {}
    float r;
    float g;
    float b;
};
// NiPoint3::ZERO and NiMatrix3::IDENTITY.  src: modding community (Gamebryo)
extern const NiPoint3 NiPoint3_ZERO_2;
extern const NiMatrix3 NiMatrix3_IDENTITY;

// A handle to a reference.  src: PC_PDB_2019 (class name BSPointerHandle); layout src: reasoned
struct RefHandle {
    RefHandle() : iHandle(0) {}
    RefHandle& operator=(const RefHandle& other) { iHandle = other.iHandle; return *this; }
    uint32_t iHandle;
};
// The empty handle.  src: reasoned
extern const RefHandle BSUntypedPointerHandle_21_5_hNull;
// A counted pointer.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    NiPointer() : pObject(0) {}
    T* pObject;
};
class NiAVObject;

class NiNode;
class BGSTextureSet;
class TESObjectCELL;
// What a new decal is placed on and how it looks.  src: PC_PDB_2019 (class name, field names and types; NiPoint3A
// written as NiPoint3 and its padding)
class DECAL_CREATION_DATA {
public:
    // src: PC_PDB_2019 (bound name)
    DECAL_CREATION_DATA();

    NiMatrix3 kProjection;                 // +00
    NiPoint3 pOrigin;                      // +30
    float fOriginPad;
    NiPoint3 pDirection;                   // +40
    float fDirectionPad;
    NiPoint3 pSurfaceNormal;               // +50
    float fSurfaceNormalPad;
    RefHandle hObjRefr;                    // +60
    NiPointer<NiAVObject> spAVObj;         // +68
    NiNode* pClone;                        // +70
    BGSTextureSet* pTexSet;                // +78
    BGSTextureSet* pTexSet2;               // +80
    int iIndex;                            // +88
    float fDecalWidth;                     // +8C
    float fDecalHeight;                    // +90
    float fDecalDepth;                     // +94
    TESObjectCELL* pParentCell;            // +98
    float fParallaxOcclusionScale;         // +A0
    NiNode* pSkinnedDecalNode;             // +A8
    float fSpecular;                       // +B0
    float fDecalEpsilon;                   // +B4
    float fPlacementRadius;                // +B8
    NiColor fVertexColor;                  // +BC
    unsigned int iBodyParts;               // +C8
    unsigned char cSubTex;                 // +CC
    bool bPermanent;                       // +CD
    bool bParallaxOcclusionShadows;        // +CE
    bool bAlphaTesting;                    // +CF
    bool bAlphaBlending;                   // +D0
    bool bMultiplicativeBlending;          // +D1
    unsigned char ucParallaxOcclusionMaxPasses;   // +D2
    bool bModelSpace;                      // +D3
    bool bForceFade;                       // +D4
    bool bTwoSided;                        // +D5
    bool bPreprocessed;                    // +D6
    bool bManualSaveLoad;                  // +D7
    unsigned int uiSceneGraphIndex;        // +D8
    float fDecalLifetime;                  // +DC
    bool bDynamic;                         // +E0
    bool bUseGbufferNormal;                // +E1
};

// Builds empty decal data: no reference or object, the identity projection, white, and the default sizes.
// src: PC_PDB_2019 0x140185a20
DECAL_CREATION_DATA::DECAL_CREATION_DATA()
{
    pOrigin = NiPoint3_ZERO_2;
    pDirection = NiPoint3_ZERO_2;
    pSurfaceNormal = NiPoint3_ZERO_2;
    hObjRefr = BSUntypedPointerHandle_21_5_hNull;
    pClone = 0;
    pTexSet = 0;
    pTexSet2 = 0;
    iIndex = -1;
    fDecalWidth = 0;
    fDecalHeight = 0;
    fDecalDepth = 0;
    kProjection = NiMatrix3_IDENTITY;
    fVertexColor = NiColor(1.0f, 1.0f, 1.0f);
    cSubTex = 0;
    bPermanent = false;
    bParallaxOcclusionShadows = true;
    bAlphaTesting = true;
    pParentCell = 0;
    fParallaxOcclusionScale = 0;
    bMultiplicativeBlending = false;
    ucParallaxOcclusionMaxPasses = 0;
    bModelSpace = false;
    bForceFade = false;
    pSkinnedDecalNode = 0;
    bAlphaBlending = false;
    fSpecular = 4.0f;
    fDecalEpsilon = 15.0f;
    fPlacementRadius = 16.0f;
    bTwoSided = false;
    bPreprocessed = false;
    iBodyParts = 0;
    bManualSaveLoad = false;
    uiSceneGraphIndex = 0;
    fDecalLifetime = 30.0f;
    bDynamic = false;
    bUseGbufferNormal = true;
}
}   // namespace ns_DECAL_CREATION_DATA_ctor

// @f4 0x140185c10
namespace ns_DoAddDecal_ctor {
extern uint8_t BGSDecalManager_bForceAllDecals_uValue_str;

uint64_t DoAddDecal_ctor(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    *reinterpret_cast<uint64_t*>(arg1) = arg2;
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = static_cast<uint32_t>(arg4);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = 0;
    const uint8_t value4 = BGSDecalManager_bForceAllDecals_uValue_str;
    *reinterpret_cast<uint8_t*>(arg1 + 0x10) = (static_cast<uint8_t>(static_cast<uint32_t>(value4)) | static_cast<uint8_t>(arg3));
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(arg2 + 0xd8);
    *reinterpret_cast<uint8_t*>(arg1 + 0x11) = static_cast<uint8_t>(value6 > 0);
    return arg1;
}
}   // namespace ns_DoAddDecal_ctor

// @f4 0x140185c40
namespace ns_ITempEffectFactory_ctor {
struct DispatchObject { const void* dispatch; };
extern const char ITempEffectFactory_vftable[];

DispatchObject* ITempEffectFactory_ctor(DispatchObject* self)
{
    self->dispatch = ITempEffectFactory_vftable;
    return self;
}
}   // namespace ns_ITempEffectFactory_ctor

// @f4 0x140185c50
namespace ns_NiColor_ctor {
// Three floats.
struct Point3
{
	float m_x;  // 00
	float m_y;  // 04
	float m_z;  // 08
};

// Makes a point of the three coordinates (returned by value).
Point3 NiColor_ctor(float a_x, float a_y, float a_z)
{
	Point3 result;
	result.m_x = a_x;
	result.m_y = a_y;
	result.m_z = a_z;
	return result;
}
}   // namespace ns_NiColor_ctor

// @f4 0x140185c70
namespace ns_BGSDecalManager_PendingSkinnedDecal_ctor_BGSDecalManager_PendingSkinnedDecal {
// Copies a pair of counted references and a 32-bit value from a_source, adding a reference to each object.

class RefCounted
{
public:
	virtual void Unk00();

	long refCount;  // 08
};

struct CountedRef
{
	void Assign(const CountedRef& a_rhs)
	{
		ptr = a_rhs.ptr;
		RefCounted* object = a_rhs.ptr;
		if (object)
			_InterlockedIncrement(&object->refCount);
		ptr = object;
	}

	RefCounted* ptr;  // 00
};

struct RefPair
{
	RefPair* BGSDecalManager_PendingSkinnedDecal_ctor_BGSDecalManager_PendingSkinnedDecal(const RefPair& a_source);

	CountedRef first;   // 00
	CountedRef second;  // 08
	uint32_t value;     // 10
};

RefPair* RefPair::BGSDecalManager_PendingSkinnedDecal_ctor_BGSDecalManager_PendingSkinnedDecal(const RefPair& a_source)
{
	first.Assign(a_source.first);
	second.Assign(a_source.second);
	value = a_source.value;
	return this;
}
}   // namespace ns_BGSDecalManager_PendingSkinnedDecal_ctor_BGSDecalManager_PendingSkinnedDecal

// @f4 0x140185cb0
namespace ns_BGSDecalManager_PendingSkinnedDecal_ctor_void {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* BGSDecalManager_PendingSkinnedDecal_ctor_void(TwoPointers* ptr)
{
    ptr->first = nullptr;
    ptr->second = nullptr;
    return ptr;
}
}   // namespace ns_BGSDecalManager_PendingSkinnedDecal_ctor_void

// @f4 0x140185cc0
namespace ns_RemoveTempDecalNodeFunctor_ctor {
// Returns the object itself.
void* RemoveTempDecalNodeFunctor_ctor(void* self) { return self; }
}   // namespace ns_RemoveTempDecalNodeFunctor_ctor

// @f4 0x140185cd0
namespace ns_DirectX_XMMATRIX_ctor_m128_m128_m128_m128 {
struct Matrix4x4
{
    __m128 rows[4];
};

Matrix4x4* DirectX_XMMATRIX_ctor_m128_m128_m128_m128(Matrix4x4* result, const __m128& source1, const __m128& source2, const __m128& source3, const __m128& source4)
{
    result->rows[0] = source1;
    result->rows[1] = source2;
    result->rows[2] = source3;
    result->rows[3] = source4;
    return result;
}
}   // namespace ns_DirectX_XMMATRIX_ctor_m128_m128_m128_m128

// @f4 0x140185d00
namespace ns_DirectX_XMMATRIX_ctor_void {
// Returns the object itself.
void* DirectX_XMMATRIX_ctor_void(void* self) { return self; }
}   // namespace ns_DirectX_XMMATRIX_ctor_void

// @f4 0x140185d10
namespace ns_BSTArray_BGSDecalEmitter_BSTArrayHeapAllocator_dtor {
struct BGSDecalEmitter;  // BGSDecalEmitter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSDecalEmitter*, BSTArrayHeapAllocator>
struct BGSDecalEmitterPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BGSDecalEmitter_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSDecalEmitterPtrArray::BSTArray_BGSDecalEmitter_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BGSDecalEmitter_BSTArrayHeapAllocator_dtor

// @f4 0x140185d50
namespace ns_BSTArray_NiPointer_BGSDecalNode_BSTArrayHeapAllocator_dtor {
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

struct Elem { RefBase* obj; };

struct ScrapArr {
    Elem* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_NiPointer_BGSDecalNode_BSTArrayHeapAllocator_dtor();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr::BSTArray_NiPointer_BGSDecalNode_BSTArrayHeapAllocator_dtor() {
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
}   // namespace ns_BSTArray_NiPointer_BGSDecalNode_BSTArrayHeapAllocator_dtor

// @f4 0x140185dc0
namespace ns_BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_dtor {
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

struct Elem { RefBase* obj; };

struct ScrapArr {
    Elem* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_dtor();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr::BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_dtor() {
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
}   // namespace ns_BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_dtor

// @f4 0x140185ef0
namespace ns_ConcreteTempEffectFactory_BSTempEffectScreenSpaceDecal_2_dtor {
uint64_t ITempEffectFactory_UnregisterFactory(uint8_t);

extern unsigned char ConcreteTempEffectFactory_BSTempEffectScreenSpaceDecal_2_vftable[];
extern unsigned char ITempEffectFactory_vftable[];

uint64_t ConcreteTempEffectFactory_BSTempEffectScreenSpaceDecal_2_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(ConcreteTempEffectFactory_BSTempEffectScreenSpaceDecal_2_vftable);
    ITempEffectFactory_UnregisterFactory(2);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(ITempEffectFactory_vftable);
    return reinterpret_cast<uintptr_t>(ITempEffectFactory_vftable);
}
}   // namespace ns_ConcreteTempEffectFactory_BSTempEffectScreenSpaceDecal_2_dtor

// @f4 0x140185fe0
namespace ns_BSTLocklessQueue_ObjQueueBase_dtor_BGSDecalManager {
struct RefObj {
    virtual void v0();
    virtual void DeleteThis();
    volatile long refCount;
};

inline uint32_t DecRefCount(RefObj* object) {
    uint32_t count = _InterlockedDecrement(&object->refCount);
    if (count == 0) object->DeleteThis();
    return count;
}

struct Elem {
    RefObj* a;
    RefObj* b;
    uint64_t pad;
};

struct Table {
    Elem elems[128];
    void BSTLocklessQueue_ObjQueueBase_dtor_BGSDecalManager();
};

void Table::BSTLocklessQueue_ObjQueueBase_dtor_BGSDecalManager() {
    Elem* p = elems + 128;
    for (int i = 127; i >= 0; --i) {
        --p;
        RefObj* o = p->b;
        if (o) DecRefCount(o);
        o = p->a;
        if (o) DecRefCount(o);
    }
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_dtor_BGSDecalManager

// @f4 0x1401860a0
namespace ns_BSTempEffectScreenSpaceDecal_dtor {
// A reference-counted object; the count sits after the vtable pointer.  src: reasoned name
class RefObject {
public:
    virtual void Destroy();     // vtable +0
    virtual void Release();     // vtable +8
    volatile long refCount;     // +0x08
};

// A screen-space decal effect.  src: reasoned name
struct ScreenSpaceDecal {
    void* vtable;           // +0x00
    char pad08[0x30];
    RefObject* payload;     // +0x38
};

// The decal vtable.  src: RTTI
extern "C" char BSTempEffectScreenSpaceDecal_vftable[];

// The decal manager.  src: reasoned name
extern "C" void* BSShaderManager_St;

extern "C" void ShadowSceneNode_RemoveDecal(void* manager, RefObject* payload);
extern "C" void BSTempEffect_dtor(void* self);

// Releases the decal's payload and then destroys the base object.
void BSTempEffectScreenSpaceDecal_dtor(ScreenSpaceDecal* self)
{
    RefObject* payload = self->payload;
    self->vtable = BSTempEffectScreenSpaceDecal_vftable;
    if (payload != NULL)
        ShadowSceneNode_RemoveDecal(BSShaderManager_St, payload);

    RefObject* current = self->payload;
    if (current != NULL) {
        long count = _InterlockedDecrement(&current->refCount);
        if (count == 0)
            current->Release();
    }

    BSTempEffect_dtor(self);
}
}   // namespace ns_BSTempEffectScreenSpaceDecal_dtor

// @f4 0x140186120
namespace ns_NiObject_dtor {
struct Obj {
    void* m_vt;
};
extern "C" char NiRefObject_vftable;
extern "C" long NiRefObject_ms_uiObjects;
extern "C" long __cdecl _InterlockedDecrement(long volatile*);
void NiObject_dtor(Obj* self) { self->m_vt = &NiRefObject_vftable; _InterlockedDecrement(&NiRefObject_ms_uiObjects); }
}   // namespace ns_NiObject_dtor

// @f4 0x140186140
namespace ns_BGSDecalManager_PendingSkinnedDecal_dtor {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// Two reference-counted pointers; BGSDecalManager_PendingSkinnedDecal_dtor releases both, the second first.
struct PointerPair
{
	NiPointer<NiRefObject> m_first;   // 00
	NiPointer<NiRefObject> m_second;  // 08

	void BGSDecalManager_PendingSkinnedDecal_dtor();
};

void PointerPair::BGSDecalManager_PendingSkinnedDecal_dtor()
{
	m_second.Release();
	m_first.Release();
}
}   // namespace ns_BGSDecalManager_PendingSkinnedDecal_dtor

// @f4 0x140186190
namespace ns_BSDeferredDecal_BSDFDecal_operator_new {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* BSDeferredDecal_BSDFDecal_operator_new(uint64_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 16, true);
}
}   // namespace ns_BSDeferredDecal_BSDFDecal_operator_new

// @f4 0x1401861e0
namespace ns_BSMultiBoundAABB_operator_delete {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSMultiBoundAABB_operator_delete(void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, true);
}
}   // namespace ns_BSMultiBoundAABB_operator_delete

// @f4 0x140186250
namespace ns_NiPointer_BSDeferredDecal_BSDFDecal_operator_assign {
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
RefCell42a* NiPointer_BSDeferredDecal_BSDFDecal_operator_assign(RefCell42a* self, RefCounted42a* next)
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
}   // namespace ns_NiPointer_BSDeferredDecal_BSDFDecal_operator_assign

// @f4 0x140186290
namespace ns_NiPointer_BSTempEffect_operator_assign_NiPointer_BSTempEffect {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_BSTempEffect_operator_assign_NiPointer_BSTempEffect(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace ns_NiPointer_BSTempEffect_operator_assign_NiPointer_BSTempEffect

// @f4 0x1401862d0
namespace ns_NiPointer_BSTempEffect_operator_assign_BSTempEffect {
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
RefCell42a* NiPointer_BSTempEffect_operator_assign_BSTempEffect(RefCell42a* self, RefCounted42a* next)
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
}   // namespace ns_NiPointer_BSTempEffect_operator_assign_BSTempEffect

// @f4 0x140186310
namespace ns_NiPointer_BSTempEffectParticle_operator_assign {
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
RefCell42a* NiPointer_BSTempEffectParticle_operator_assign(RefCell42a* self, RefCounted42a* next)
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
}   // namespace ns_NiPointer_BSTempEffectParticle_operator_assign

// @f4 0x140186350
namespace ns_NiPointer_BSTriShape_operator_assign_NiPointer_BSTriShape {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_BSTriShape_operator_assign_NiPointer_BSTriShape(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace ns_NiPointer_BSTriShape_operator_assign_NiPointer_BSTriShape

// @f4 0x140186390
namespace ns_NiPointer_BSTriShape_operator_assign_BSTriShape {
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
RefCell42a* NiPointer_BSTriShape_operator_assign_BSTriShape(RefCell42a* self, RefCounted42a* next)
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
}   // namespace ns_NiPointer_BSTriShape_operator_assign_BSTriShape

// @f4 0x1401863e0
namespace ns_NiPoint3A_operator_assign {
// Four floats held as one 16-byte vector.
struct Quad
{
	__m128 m_value;  // 00

	Quad* NiPoint3A_operator_assign(const Quad& a_other);
};

// Copies the other vector and returns this.
Quad* Quad::NiPoint3A_operator_assign(const Quad& a_other)
{
	m_value = a_other.m_value;
	return this;
}
}   // namespace ns_NiPoint3A_operator_assign

// @f4 0x1401863f0
namespace ns_BGSDecalManager_PendingSkinnedDecal_operator_assign {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long refCount;      // 0x08
};

struct Pointer
{
    NiRefObject* object;

    void Assign(NiRefObject* other)
    {
        NiRefObject* old = object;
        if (old != other)
        {
            if (other)
                _InterlockedIncrement(&other->refCount);
            object = other;
            if (old)
            {
                if (AtomicDecrement(&old->refCount) == 0)
                    old->DeleteThis();
            }
        }
    }

    void AssignFrom(const Pointer& src)
    {
        NiRefObject* old = object;
        NiRefObject* other = src.object;
        if (old != other)
        {
            if (other)
                _InterlockedIncrement(&other->refCount);
            object = other;
            if (old)
            {
                if (AtomicDecrement(&old->refCount) == 0)
                    old->DeleteThis();
            }
        }
    }
};

struct Pair
{
    Pointer first;        // 0x00
    Pointer second;       // 0x08
    uint32_t value;                 // 0x10

    Pair* BGSDecalManager_PendingSkinnedDecal_operator_assign(const Pair* other);
};

//@@BODY
Pair* Pair::BGSDecalManager_PendingSkinnedDecal_operator_assign(const Pair* other)
{
    first.Assign(other->first.object);
    second.AssignFrom(other->second);
    value = other->value;
    return this;
}
}   // namespace ns_BGSDecalManager_PendingSkinnedDecal_operator_assign

// @f4 0x140186630
namespace ns_DirectX_XMMATRIX_operator_mul {
void DirectX_XMMatrixMultiply(void*, void*);

void* DirectX_XMMATRIX_operator_mul(void* apArg1, void* apArg2)
{
    DirectX_XMMatrixMultiply(apArg2, apArg1);
    return apArg2;
}
}   // namespace ns_DirectX_XMMATRIX_operator_mul

// @f4 0x140186690
namespace ns_NiPoint3A_operator_sub {
// src: Havok hkVector4 (returned through memory)
struct hkVector4_140186690
{
    hkVector4_140186690 NiPoint3A_operator_sub() const; // negated copy
    __m128 quad;
};

hkVector4_140186690 hkVector4_140186690::NiPoint3A_operator_sub() const
{
    hkVector4_140186690 result;
    result.quad = _mm_sub_ps(_mm_setzero_ps(), quad);
    return result;
}
}   // namespace ns_NiPoint3A_operator_sub

// @f4 0x1401866a0
namespace ns_BSContainer_ArrayElementDeleter_BGSDecalEmitter_operator_call {
class RefCounted
{
public:
    virtual void v0();
    virtual void Destroy() throw();
    volatile long count;        // 0x08
};

struct RefPtr
{
    RefCounted* value;

    void Reset() throw()
    {
        RefCounted* old = value;
        if (old)
        {
            value = 0;
            if (_InterlockedDecrement(&old->count) == 0)
                old->Destroy();
        }
    }
    ~RefPtr() throw()
    {
        RefCounted* old = value;
        if (old && _InterlockedDecrement(&old->count) == 0)
            old->Destroy();
    }
};

struct Entry
{
    char pad00[0x10];
    RefPtr ref;       // 0x10
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, uint32_t*) throw();

struct Owner
{
    int BSContainer_ArrayElementDeleter_BGSDecalEmitter_operator_call(Entry* entry);
};

int Owner::BSContainer_ArrayElementDeleter_BGSDecalEmitter_operator_call(Entry* entry)
{
    if (entry)
    {
        entry->ref.Reset();
        entry->~Entry();
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(entry, false);
    }
    return 1;
}
}   // namespace ns_BSContainer_ArrayElementDeleter_BGSDecalEmitter_operator_call

// @f4 0x140186730
namespace ns_DoAddDecal_operator_call {
// 0x140186730

class BSFixedString {
public:
    const char* data;
    const char* QString() const;
};

class IntrusiveSharedObject {
public:
    virtual ~IntrusiveSharedObject();
};

class IntrusiveObjectPtr {
public:
    IntrusiveSharedObject* ptr;
    IntrusiveObjectPtr& operator=(IntrusiveSharedObject* rhs);
};

class DECAL_CREATION_DATA {
public:
    char pad00[0x68];
    IntrusiveObjectPtr target;
    char pad70[0x68];
    unsigned int targetIndex;
};

class BGSDecalManager {
public:
    void InitializeSkinnedDecal(DECAL_CREATION_DATA& data);
};

struct NiRTTI {};
extern NiRTTI BGSDecalNode_ms_RTTI;
extern NiRTTI BSFaceGenNiNode_ms_RTTI;
extern bool BGSDecalManager_bAllowDecalsOnAlpha_uValue_str;
extern unsigned int BGSDecalManager_iMaxSkinDecalsPerFrame_uValue_str;
extern BGSDecalManager* BSTSingletonSDMBase_pinstanceS_48;

struct ShaderProp {
    char pad00[0x30];
    uint64_t flags;
};

struct AlphaProp {
    char pad00[0x28];
    uint16_t flags;
    bool GetAlphaTesting() const { return ((flags >> 9) & 1) != 0; }
    bool GetAlphaBlending() const { return (flags & 1) != 0; }
};

class NiAVObject : public IntrusiveSharedObject {
public:
    virtual void v08();
    virtual const NiRTTI* GetRTTI() const;
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void* IsTriShape();
    virtual void* IsDynamicTriShape();
    char pad08[8];
    BSFixedString name;
    char pad18[0xF0];
    uint64_t flags;
    char pad110[0x20];
    AlphaProp* alphaProp;
    ShaderProp* shaderProp;
    void* skinInstance;

    bool GetAppCulled() const { return (flags & 1) != 0; }
    bool GetFlag10() const { return ((flags >> 10) & 1) != 0; }
};

struct DecalVisitor {
    DECAL_CREATION_DATA* data;
    unsigned int decalCount;
    unsigned int geomCount;
    bool ignoreLimit;
    bool matchIndex;
};

extern "C" unsigned int DoAddDecal_operator_call(DecalVisitor* self, NiAVObject* obj) {
    unsigned int result = 0;
    if (obj->GetAppCulled() || obj->GetFlag10() ||
        obj->GetRTTI() == &BGSDecalNode_ms_RTTI || obj->GetRTTI() == &BSFaceGenNiNode_ms_RTTI) {
        result = 2;
    } else if (obj->IsTriShape() && !obj->IsDynamicTriShape() &&
               std::strncmp(obj->name.QString(), "MeatCuff_", 9) != 0 &&
               std::strncmp(obj->name.QString(), "Stump_", 6) != 0) {
        ++self->geomCount;
        if (self->matchIndex && self->geomCount != self->data->targetIndex) {
            return 0;
        }
        ShaderProp* shader = obj->shaderProp;
        AlphaProp* alpha = obj->alphaProp;
        if (!shader || !(((shader->flags & 0xFFFFFFFFULL) & 0x4000000ULL) > 0)) {
            if (alpha && (alpha->GetAlphaTesting() || alpha->GetAlphaBlending()) && !BGSDecalManager_bAllowDecalsOnAlpha_uValue_str) {
                return 0;
            }
            self->data->target = obj;
            if (obj->skinInstance) {
                if (self->decalCount < BGSDecalManager_iMaxSkinDecalsPerFrame_uValue_str || self->ignoreLimit) {
                    BSTSingletonSDMBase_pinstanceS_48->InitializeSkinnedDecal(*self->data);
                    ++self->decalCount;
                } else {
                    result = 1;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_DoAddDecal_operator_call

// @f4 0x1401868d0
namespace ns_RemoveTempDecalNodeFunctor_operator_call {
struct NiNodeVTable {
    char pad[0x1e8];
    void (*DetachChild_2)(void* aParent, void* aChild);
};

struct NiNode {
    NiNodeVTable* vtable;
};

struct FadeNodeVTable {
    char pad[8];
    void (*DeleteThis)(void* aNode);
};

struct BSFadeNode {
    FadeNodeVTable* vtable;        // 0x00
    long m_uiRefCount;                      // 0x08
    char pad0[0x108 - 0x0C];                // 0x0C
    unsigned __int64 m_uFlags;              // 0x108
};

struct BGSDecalNode {
    void* vtable;                           // 0x00
    char pad0[0x28 - 0x08];                 // 0x08
    NiNode* m_pkParent;           // 0x28
    char pad1[0x150 - 0x30];                // 0x30
    int m_iDecalSize;                       // 0x150
};

struct NiPointerDecalNode {
    BGSDecalNode* m_pObject;      // 0x00
};

extern "C" {
    void BGSDecalNode_RemoveTempDecals(void* aObject, void* aSecond);
    void* BSFadeNode_FindParentFadeNode(void* aObject);
    void BSFadeNode_UpdateGeomArray(void* aFadeNode, unsigned int aFlags);
}

// RemoveTempDecalNodeFunctor_operator_call  // src: PC_PDB_2019 0x1401868d0
// Removes temporary decals from a node and detaches it from its parent.
int RemoveTempDecalNodeFunctor_operator_call(void* aThis, const NiPointerDecalNode& arNodePtr, bool& arbShouldDelete)
{
    BGSDecalNode* m_pObject = arNodePtr.m_pObject;
    if (m_pObject == nullptr)
        return 1;
    if (m_pObject->m_pkParent != nullptr) {
        BGSDecalNode_RemoveTempDecals(m_pObject, nullptr);
        if (arNodePtr.m_pObject->m_iDecalSize != 0)
            return 1;
        BSFadeNode* parentFadeNode = (BSFadeNode*)BSFadeNode_FindParentFadeNode(arNodePtr.m_pObject);
        if (parentFadeNode != nullptr)
            _InterlockedIncrement(&parentFadeNode->m_uiRefCount);
        NiNode* parent = arNodePtr.m_pObject->m_pkParent;
        parent->vtable->DetachChild_2(parent, arNodePtr.m_pObject);
        if (parentFadeNode != nullptr) {
            parentFadeNode->m_uFlags &= ~0x40000000ULL;
            BSFadeNode_UpdateGeomArray(parentFadeNode, 0xFFFFFFFFu);
        }
        arbShouldDelete = true;
        unsigned int newRefCount = 0;
        if (parentFadeNode != nullptr && (newRefCount = _InterlockedDecrement(&parentFadeNode->m_uiRefCount)) == 0) {
            parentFadeNode->vtable->DeleteThis(parentFadeNode);
            return 1;
        }
        return 1;
    }
    arbShouldDelete = true;
    return 1;
}
}   // namespace ns_RemoveTempDecalNodeFunctor_operator_call

// @f4 0x140186990
namespace ns_BSTCommonStaticMessageQueue_scalar_deleting_dtor_BGSDecalManager {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSTMessageQueue_BGSDecalManager_PendingSkinnedDecal_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTCommonStaticMessageQueue_scalar_deleting_dtor_BGSDecalManager(void** self, uint32_t flags) {
    self[0x2080 / 8] = nullptr;
    self[0] = BSTMessageQueue_BGSDecalManager_PendingSkinnedDecal_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTCommonStaticMessageQueue_scalar_deleting_dtor_BGSDecalManager

// @f4 0x1401869f0
namespace ns_BSTMessageQueue_BGSDecalManager_PendingSkinnedDecal_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSTMessageQueue_BGSDecalManager_PendingSkinnedDecal_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTMessageQueue_BGSDecalManager_PendingSkinnedDecal_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSTMessageQueue_BGSDecalManager_PendingSkinnedDecal_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BSTMessageQueue_BGSDecalManager_PendingSkinnedDecal_scalar_deleting_dtor

// @f4 0x140186a40
namespace ns_ConcreteTempEffectFactory_scalar_deleting_dtor_BGSDecalManager {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char ITempEffectFactory_vftable[];
extern unsigned char ConcreteTempEffectFactory_BSTempEffectScreenSpaceDecal_2_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* ITempEffectFactory_UnregisterFactory(unsigned char, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* ConcreteTempEffectFactory_scalar_deleting_dtor_BGSDecalManager(Object* apArg1, int apArg2)
{
    apArg1->m0 = ConcreteTempEffectFactory_BSTempEffectScreenSpaceDecal_2_vftable;
    ITempEffectFactory_UnregisterFactory(2, apArg2);
    apArg1->m0 = ITempEffectFactory_vftable;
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
}   // namespace ns_ConcreteTempEffectFactory_scalar_deleting_dtor_BGSDecalManager

// @f4 0x140186ab0
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace ns_NiPointer_BGSDecalNode_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef NI_REF_OBJECT_DECLARED
#define NI_REF_OBJECT_DECLARED
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};
#endif

NiRefObject** NiPointer_BGSDecalNode_scalar_deleting_dtor(NiRefObject** object, unsigned int flags)
{
    NiRefObject* referenced = *object;
    if (referenced && _InterlockedDecrement(&referenced->refCount) == 0) {
        referenced->DeleteThis();
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_NiPointer_BGSDecalNode_scalar_deleting_dtor
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x140186b20
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace ns_NiPointer_BSTempEffect_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef NI_REF_OBJECT_DECLARED
#define NI_REF_OBJECT_DECLARED
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};
#endif

NiRefObject** NiPointer_BSTempEffect_scalar_deleting_dtor(NiRefObject** object, unsigned int flags)
{
    NiRefObject* referenced = *object;
    if (referenced && _InterlockedDecrement(&referenced->refCount) == 0) {
        referenced->DeleteThis();
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_NiPointer_BSTempEffect_scalar_deleting_dtor
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x140186b90
namespace ns_BGSDecalEmitter_scalar_deleting_dtor {
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;

extern "C" void MemoryManager_UpdateInitState(void* pool, int* initState);
extern "C" void MemoryManager_Deallocate(void* pool, void* block, bool aligned);

class BSTempEffectParticle
{
public:
    virtual void DeleteThis0() throw();
    virtual void DeleteThis() throw();

    volatile long refCount;
};

class NiPointer
{
public:
    BSTempEffectParticle* ptr;
};

class BGSDecalEmitter
{
public:
    int iDecalsToEmit;
    bool bFinished;
    void* pDecalImpactData;
    NiPointer spParticleData;
};

// src: PC_PDB_2019 0x140186b90
void* BGSDecalEmitter_scalar_deleting_dtor(BGSDecalEmitter* obj, unsigned int flags)
{
    BSTempEffectParticle* particle = obj->spParticleData.ptr;
    if (particle) {
        obj->spParticleData.ptr = nullptr;
        long count0 = _InterlockedDecrement(&particle->refCount);
        if (count0 == 0)
            particle->DeleteThis();
    }

    particle = obj->spParticleData.ptr;
    if (particle) {
        if (_InterlockedDecrement(&particle->refCount) == 0)
            particle->DeleteThis();
    }

    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, obj, false);
    }
    return obj;
}
}   // namespace ns_BGSDecalEmitter_scalar_deleting_dtor

// @f4 0x140186c20
namespace ns_BSMultiBoundAABB_scalar_deleting_dtor {
extern "C" void* NiRefObject_vftable;
extern "C" volatile long NiRefObject_ms_uiObjects;
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);

extern "C" void* BSMultiBoundAABB_scalar_deleting_dtor(void* self, uint8_t flags)
{
    *(void**)self = &NiRefObject_vftable;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, true);
    }
    return self;
}
}   // namespace ns_BSMultiBoundAABB_scalar_deleting_dtor

// @f4 0x140186c80
namespace ns_BSMultiBoundOBB_scalar_deleting_dtor {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern long NiRefObject_ms_uiObjects;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* object, bool aligned);

class NiRefObject
{
public:
    virtual ~NiRefObject()
    {
        _InterlockedDecrement(&NiRefObject_ms_uiObjects);
    }
};

NiRefObject* BSMultiBoundOBB_scalar_deleting_dtor(NiRefObject* object, unsigned int flags)
{
    object->NiRefObject::~NiRefObject();
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, true);
    }
    return object;
}
}   // namespace ns_BSMultiBoundOBB_scalar_deleting_dtor

// @f4 0x140186ce0
namespace ns_BSTempEffectScreenSpaceDecal_scalar_deleting_dtor {
extern "C" {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;
extern void* BSShaderManager_St;
extern const void* const BSTempEffectScreenSpaceDecal_vftable[];
}

struct RefCountedHandle
{
    virtual void unk00();
    virtual void unk08();

    long refCount;
};

struct Object
{
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    RefCountedHandle* effect;
};

void ShadowSceneNode_RemoveDecal(void* manager, RefCountedHandle* effect);
void BSTempEffect_dtor(Object* object);
void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, void* object, int mode);

void* BSTempEffectScreenSpaceDecal_scalar_deleting_dtor(Object* object, uint32_t flags)
{
    RefCountedHandle* effect = object->effect;

    object->vtable = BSTempEffectScreenSpaceDecal_vftable;

    if (effect)
        ShadowSceneNode_RemoveDecal(BSShaderManager_St, effect);

    RefCountedHandle* handle = object->effect;
    if (handle && _InterlockedDecrement(&handle->refCount) == 0)
        handle->unk08();

    BSTempEffect_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BSTempEffectScreenSpaceDecal_scalar_deleting_dtor

// @f4 0x140186d70
namespace ns_ITempEffectFactory_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char ITempEffectFactory_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* ITempEffectFactory_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &ITempEffectFactory_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_ITempEffectFactory_scalar_deleting_dtor

// @f4 0x140186dc0
namespace ns_BGSDecalManager_PendingSkinnedDecal_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object3* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(int);
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSDecalManager_PendingSkinnedDecal_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    if (apArg1->m8 != 0)
    {
        Object2* value = apArg1->m8;
        long count0 = _InterlockedDecrement((long*)&apArg1->m8->m8);
        if (count0 == 0)
        {
            value->vf1(apArg2);
        }
    }
    if (apArg1->m0 != 0)
    {
        Object3* value2 = apArg1->m0;
        if (_InterlockedDecrement((long*)&apArg1->m0->m8) == 0)
        {
            value2->vf1();
        }
    }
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
}   // namespace ns_BGSDecalManager_PendingSkinnedDecal_scalar_deleting_dtor

// @f4 0x140186eb0
namespace ns_BSTArray_BGSDecalEmitter_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BGSDecalEmitter_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BGSDecalEmitter_BSTArrayHeapAllocator_Add

// @f4 0x140186f10
namespace ns_BSTArray_NiPointer_BGSDecalNode_BSTArrayHeapAllocator_Add {
// The allocator functor passed to BSTArrayBase::AddUninitialized. // src: PDB 1.10.155
struct DecalArrayAllocatorFunctor {
    const void* vftable;
    void* owner;
};

struct BGSDecalNode { // src: PDB 1.10.155
    char pad[8];
    volatile long refCount; // +8 m_uiRefCount
};

// NiPointer<BGSDecalNode> keeps its object pointer in the first field. // src: PDB 1.10.155
struct NiPointerDecalNode {
    BGSDecalNode* object;
};

// BSTArray<NiPointer<BGSDecalNode>,BSTArrayHeapAllocator> // src: PDB 1.10.155
struct DecalNodeArray {
    NiPointerDecalNode* buffer; // +0x00 pBuffer
    unsigned int allocSize;     // +0x08 iAllocSize
    unsigned int pad;           // +0x0c
    char base;                  // +0x10 BSTArrayBase
};

extern const unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[]; // allocator functor vftable

unsigned int BSTArrayBase_AddUninitialized(void* base, void* functor, unsigned int allocSize, unsigned int elemSize); // src: PDB 1.10.155

unsigned int BSTArray_NiPointer_BGSDecalNode_BSTArrayHeapAllocator_Add(DecalNodeArray* array, NiPointerDecalNode* value) // src: PDB 1.10.155
{
    DecalArrayAllocatorFunctor functor;
    functor.vftable = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.owner = array;
    unsigned int index = BSTArrayBase_AddUninitialized(&array->base, &functor, array->allocSize, 8u);
    goto checkSlot;
checkSlot:
    if (NiPointerDecalNode* elem = &array->buffer[index]) {
        elem->object = value->object;
        BGSDecalNode* object = value->object;
        if (object)
            _InterlockedIncrement(&object->refCount);
        elem->object = object;
    }
    return index;
}
}   // namespace ns_BSTArray_NiPointer_BGSDecalNode_BSTArrayHeapAllocator_Add

// @f4 0x140186f80
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BGSDecalManager_PendingSkinnedDecal {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// Lock-free ring of 256 pointers with separate reserve and publish cursors.
struct LockFreePointerRing {
    void* slots[256];
    char pad800[0x80];
    volatile long readIndex;
    char pad884[0x7c];
    volatile long publishIndex;
    char pad904[0x7c];
    volatile long reserveIndex;
};

// src: reasoned name (reserves a slot, stores the item, then advances the publish cursor over filled slots)
void PushPointer(LockFreePointerRing* ring, void* item)
{
    long reserved = ring->reserveIndex;
    for (;;) {
        if (((ring->readIndex ^ (reserved + 1)) & 0xff) == 0) {
            Sleep(0);
            reserved = ring->reserveIndex;
            continue;
        }
        if (_InterlockedCompareExchange(&ring->reserveIndex, reserved + 1, reserved) == reserved) {
            break;
        }
        reserved = ring->reserveIndex;
    }
    ring->slots[reserved & 0xff] = item;
    long published = ring->publishIndex;
    while (ring->slots[published & 0xff]) {
        if (ring->publishIndex == ring->reserveIndex) {
            break;
        }
        if (_InterlockedCompareExchange(&ring->publishIndex, published + 1, published) != published) {
            break;
        }
        published = ring->publishIndex;
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BGSDecalManager_PendingSkinnedDecal

// @f4 0x14018a040
namespace ns_DirectX_XMQuaternionRotationMatrix {
// DirectXMath: quaternion from the rotation part of a matrix (SSE path).

namespace DirectX
{
    struct XMMATRIX
    {
        __m128 r[4];
    };

    __m128 XMQuaternionRotationMatrix(const XMMATRIX& M);
}

extern const __m128 DirectX_g_XMZero;  // g_XMZero
extern const __m128 DirectX_g_XMOne;  // g_XMOne
extern const __m128 DirectX_XMQuaternionRotationMatrix_XMPMMP;  // XMPMMP { +1, -1, -1, +1 }
extern const __m128 DirectX_XMQuaternionRotationMatrix_XMMPMP;  // XMMPMP { -1, +1, -1, +1 }
extern const __m128 DirectX_XMQuaternionRotationMatrix_XMMMPP;  // XMMMPP { -1, -1, +1, +1 }

// src: PC_PDB_2019 0x14018a040
__m128 DirectX::XMQuaternionRotationMatrix(const XMMATRIX& M)
{
    __m128 r0 = M.r[0];  // (r00, r01, r02, 0)
    __m128 r1 = M.r[1];  // (r10, r11, r12, 0)
    __m128 r2 = M.r[2];  // (r20, r21, r22, 0)

    __m128 r00 = _mm_shuffle_ps(r0, r0, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 r11 = _mm_shuffle_ps(r1, r1, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 r22 = _mm_shuffle_ps(r2, r2, _MM_SHUFFLE(2, 2, 2, 2));

    // x^2 >= y^2 equivalent to r11 - r00 <= 0
    __m128 r11mr00 = _mm_sub_ps(r11, r00);
    __m128 x2gey2 = _mm_cmple_ps(r11mr00, DirectX_g_XMZero);

    // z^2 >= w^2 equivalent to r11 + r00 <= 0
    __m128 r11pr00 = _mm_add_ps(r11, r00);
    __m128 z2gew2 = _mm_cmple_ps(r11pr00, DirectX_g_XMZero);

    // x^2 + y^2 >= z^2 + w^2 equivalent to r22 <= 0
    __m128 x2py2gez2pw2 = _mm_cmple_ps(r22, DirectX_g_XMZero);

    // (+r00, -r00, -r00, +r00)
    __m128 t0 = _mm_mul_ps(DirectX_XMQuaternionRotationMatrix_XMPMMP, r00);
    // (-r11, +r11, -r11, +r11)
    __m128 t1 = _mm_mul_ps(DirectX_XMQuaternionRotationMatrix_XMMPMP, r11);
    // (-r22, -r22, +r22, +r22)
    __m128 t2 = _mm_mul_ps(DirectX_XMQuaternionRotationMatrix_XMMMPP, r22);

    // (4*x^2, 4*y^2, 4*z^2, 4*w^2)
    __m128 x2y2z2w2 = _mm_add_ps(t0, t1);
    x2y2z2w2 = _mm_add_ps(t2, x2y2z2w2);
    x2y2z2w2 = _mm_add_ps(x2y2z2w2, DirectX_g_XMOne);

    // (r01, r02, r12, r11)
    t0 = _mm_shuffle_ps(r0, r1, _MM_SHUFFLE(1, 2, 2, 1));
    // (r10, r10, r20, r21)
    t1 = _mm_shuffle_ps(r1, r2, _MM_SHUFFLE(1, 0, 0, 0));
    // (r10, r20, r21, r10)
    t1 = _mm_shuffle_ps(t1, t1, _MM_SHUFFLE(1, 3, 2, 0));
    // (4*x*y, 4*x*z, 4*y*z, unused)
    __m128 xyxzyz = _mm_add_ps(t0, t1);

    // (r21, r20, r10, r10)
    t0 = _mm_shuffle_ps(r2, r1, _MM_SHUFFLE(0, 0, 0, 1));
    // (r12, r12, r02, r01)
    t1 = _mm_shuffle_ps(r1, r0, _MM_SHUFFLE(1, 2, 2, 2));
    // (r12, r02, r01, r12)
    t1 = _mm_shuffle_ps(t1, t1, _MM_SHUFFLE(1, 3, 2, 0));
    // (4*x*w, 4*y*w, 4*z*w, unused)
    __m128 xwywzw = _mm_sub_ps(t0, t1);
    xwywzw = _mm_mul_ps(DirectX_XMQuaternionRotationMatrix_XMMPMP, xwywzw);

    // (4*x^2, 4*y^2, 4*x*y, unused)
    t0 = _mm_shuffle_ps(x2y2z2w2, xyxzyz, _MM_SHUFFLE(0, 0, 1, 0));
    // (4*z^2, 4*w^2, 4*z*w, unused)
    t1 = _mm_shuffle_ps(x2y2z2w2, xwywzw, _MM_SHUFFLE(0, 2, 3, 2));
    // (4*x*z, 4*y*z, 4*x*w, 4*y*w)
    t2 = _mm_shuffle_ps(xyxzyz, xwywzw, _MM_SHUFFLE(1, 0, 2, 1));

    // (4*x*x, 4*x*y, 4*x*z, 4*x*w)
    __m128 tensor0 = _mm_shuffle_ps(t0, t2, _MM_SHUFFLE(2, 0, 2, 0));
    // (4*y*x, 4*y*y, 4*y*z, 4*y*w)
    __m128 tensor1 = _mm_shuffle_ps(t0, t2, _MM_SHUFFLE(3, 1, 1, 2));
    // (4*z*x, 4*z*y, 4*z*z, 4*z*w)
    __m128 tensor2 = _mm_shuffle_ps(t2, t1, _MM_SHUFFLE(2, 0, 1, 0));
    // (4*w*x, 4*w*y, 4*w*z, 4*w*w)
    __m128 tensor3 = _mm_shuffle_ps(t2, t1, _MM_SHUFFLE(1, 2, 3, 2));

    // Select the row of the tensor-product matrix that has the largest magnitude.
    t0 = _mm_and_ps(x2gey2, tensor0);
    t1 = _mm_andnot_ps(x2gey2, tensor1);
    t0 = _mm_or_ps(t0, t1);
    t1 = _mm_and_ps(z2gew2, tensor2);
    t2 = _mm_andnot_ps(z2gew2, tensor3);
    t1 = _mm_or_ps(t1, t2);
    t0 = _mm_and_ps(x2py2gez2pw2, t0);
    t1 = _mm_andnot_ps(x2py2gez2pw2, t1);
    t2 = _mm_or_ps(t0, t1);

    // Normalize the row (XMVector4Length). The row is a nonzero multiple of a unit quaternion.
    __m128 lengthSq = _mm_mul_ps(t2, t2);
    __m128 temp = _mm_shuffle_ps(lengthSq, lengthSq, _MM_SHUFFLE(3, 2, 3, 2));
    lengthSq = _mm_add_ps(lengthSq, temp);
    lengthSq = _mm_shuffle_ps(lengthSq, lengthSq, _MM_SHUFFLE(1, 0, 0, 0));
    temp = _mm_shuffle_ps(temp, lengthSq, _MM_SHUFFLE(3, 3, 0, 0));
    lengthSq = _mm_add_ps(lengthSq, temp);
    lengthSq = _mm_shuffle_ps(lengthSq, lengthSq, _MM_SHUFFLE(2, 2, 2, 2));
    __m128 length = _mm_sqrt_ps(lengthSq);
    return _mm_div_ps(t2, length);
}
}   // namespace ns_DirectX_XMQuaternionRotationMatrix

// @f4 0x14018a2e0
namespace ns_NiMatrix3_XMStore {
struct __declspec(align(16)) Value
{
    uint32_t elements[12];
};

void NiMatrix3_XMStore(Value* destination, const Value* source)
{
    *destination = *source;
}
}   // namespace ns_NiMatrix3_XMStore

// @f4 0x14018a350
namespace ns_DirectX_XMVector4Dot {
// Returns the dot product of two four-component float vectors.  src: reasoned name
float Dot(const __m128& a, const __m128& b)
{
    __m128 products = _mm_mul_ps(a, b);
    __m128 partial = _mm_shuffle_ps(b, products, _MM_SHUFFLE(1, 0, 0, 0));
    partial = _mm_add_ps(partial, products);
    __m128 total = _mm_shuffle_ps(products, partial, _MM_SHUFFLE(0, 3, 0, 0));
    total = _mm_add_ps(total, partial);
    return _mm_cvtss_f32(_mm_shuffle_ps(total, total, 0xAA));
}
}   // namespace ns_DirectX_XMVector4Dot

// @f4 0x14018a370
namespace ns_DirectX_XMVector4Length {
__m128 DirectX_XMVector4Length(__m128* object)
{
    __m128 value = _mm_load_ps((float*)object);
    value = _mm_mul_ps(value, value);
    __m128 swapped = _mm_shuffle_ps(value, value, 0xee);
    value = _mm_add_ps(value, swapped);
    value = _mm_shuffle_ps(value, value, 0x40);
    swapped = _mm_shuffle_ps(swapped, value, 0xf0);
    value = _mm_add_ps(value, swapped);
    value = _mm_shuffle_ps(value, value, 0xaa);
    return _mm_sqrt_ps(value);
}
}   // namespace ns_DirectX_XMVector4Length

// @f4 0x14018a3a0
namespace ns_DirectX_XMVectorGetXPtr {
void DirectX_XMVectorGetXPtr(float* a1, const __m128* a2)
{
    __m128 v = *a2;
    *a1 = v.m128_f32[0];
}
}   // namespace ns_DirectX_XMVectorGetXPtr

// @f4 0x14018a3b0
namespace ns_DirectX_XMVectorGetY {
struct C {
    unsigned char pad00;
    unsigned char pad01;
    unsigned char pad02;
    unsigned char pad03;
    float unk04;
};

float DirectX_XMVectorGetY(C* self)
{
    return self->unk04;
}
}   // namespace ns_DirectX_XMVectorGetY

// @f4 0x14018a3c0
namespace ns_DirectX_XMVectorGetZ {
// Returns the float stored at offset 0x08 of the object.
float DirectX_XMVectorGetZ(float* self)
{
    return self[2];
}
}   // namespace ns_DirectX_XMVectorGetZ

// @f4 0x14018a3d0
namespace ns_DirectX_XMVectorMultiplyAdd {
// Reasoned: a * b + c on four floats.
__m128 DirectX_XMVectorMultiplyAdd(const __m128& a, const __m128& b, const __m128& c)
{
    return _mm_add_ps(_mm_mul_ps(a, b), c);
}
}   // namespace ns_DirectX_XMVectorMultiplyAdd

// @f4 0x14018a3e0
namespace ns_DirectX_XMVectorNegate {
__m128 DirectX_XMVectorNegate(const __m128* value) {
    return _mm_sub_ps(_mm_setzero_ps(), *value);
}
}   // namespace ns_DirectX_XMVectorNegate

// @f4 0x14018a3f0
namespace ns_DirectX_XMVectorNegativeMultiplySubtract {
// Reasoned: c - a * b on four floats.
__m128 DirectX_XMVectorNegativeMultiplySubtract(const __m128& a, const __m128& b, const __m128& c)
{
    return _mm_sub_ps(c, _mm_mul_ps(a, b));
}
}   // namespace ns_DirectX_XMVectorNegativeMultiplySubtract

// @f4 0x14018a400
namespace ns_DirectX_XMVectorOrInt {
// Bitwise-ors two 128-bit values and returns the result.
// src: reasoned name

__m128i VectorOr(const __m128i* left, const __m128i* right)
{
    return _mm_or_si128(_mm_load_si128(left), _mm_load_si128(right));
}
}   // namespace ns_DirectX_XMVectorOrInt

// @f4 0x14018a410
namespace ns_DirectX_XMVectorSelect {
// Lane select: the second value's bits where the mask is set, the first value's elsewhere.
__m128 DirectX_XMVectorSelect(const __m128& a_first, const __m128& a_second, const __m128& a_mask)
{
	return _mm_or_ps(_mm_andnot_ps(a_mask, a_first), _mm_and_ps(a_second, a_mask));
}
}   // namespace ns_DirectX_XMVectorSelect

// @f4 0x14018a430
namespace ns_DirectX_XMVectorSplatW {
__m128 DirectX_XMVectorSplatW(const __m128* value)
{
    __m128 components = *value;
    return _mm_shuffle_ps(components, components, _MM_SHUFFLE(3, 3, 3, 3));
}
}   // namespace ns_DirectX_XMVectorSplatW

// @f4 0x14018a440
namespace ns_hknpCollisionResult_asRayCast {
// Returns the object itself.
void* hknpCollisionResult_asRayCast(void* self) { return self; }
}   // namespace ns_hknpCollisionResult_asRayCast

// @f4 0x14018a450
namespace ns_BSTArray_BGSDecalEmitter_BSTArrayHeapAllocator_begin {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* BSTArray_BGSDecalEmitter_BSTArrayHeapAllocator_begin(Owner* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace ns_BSTArray_BGSDecalEmitter_BSTArrayHeapAllocator_begin

// @f4 0x14018a470
namespace ns_BSTArray_NiPointer_BGSDecalNode_BSTArrayHeapAllocator_begin {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* BSTArray_NiPointer_BGSDecalNode_BSTArrayHeapAllocator_begin(Owner* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace ns_BSTArray_NiPointer_BGSDecalNode_BSTArrayHeapAllocator_begin

// @f4 0x14018a490
namespace ns_BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_begin_BGSDecalManager {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_begin_BGSDecalManager(Owner* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace ns_BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_begin_BGSDecalManager

// @f4 0x14018a4b0
namespace ns_BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_begin_BGSDecalManager_2 {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_begin_BGSDecalManager_2(Owner* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace ns_BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_begin_BGSDecalManager_2

// @f4 0x14018a4d0
namespace ns_BSTArray_BGSDecalEmitter_BSTArrayHeapAllocator_end {
// Private stand-ins (Q5 debt): the table root pointer lives at +0x00 and its
// element index at +0x10; the addressed cell (not its value) is written out.
struct RootObj {
    unsigned long long base;       // 0x00 — qword array pointer
    unsigned long long f08;        // 0x08
    unsigned int index;            // 0x10
};

unsigned long long* BSTArray_BGSDecalEmitter_BSTArrayHeapAllocator_end(RootObj* src, unsigned long long* dst)
{
    if (src->index == 0) {
        *dst = 0;
        return dst;
    }
    unsigned long long* cells = reinterpret_cast<unsigned long long*>(src->base);
    *dst = reinterpret_cast<unsigned long long>(cells + src->index);
    return dst;
}
}   // namespace ns_BSTArray_BGSDecalEmitter_BSTArrayHeapAllocator_end

// @f4 0x14018a500
namespace ns_BSTArray_NiPointer_BGSDecalNode_BSTArrayHeapAllocator_end {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_NiPointer_BGSDecalNode_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_NiPointer_BGSDecalNode_BSTArrayHeapAllocator_end

// @f4 0x14018a530
namespace ns_BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_end_BGSDecalManager {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_end_BGSDecalManager(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_end_BGSDecalManager

// @f4 0x14018a560
namespace ns_BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_end_BGSDecalManager_2 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_end_BGSDecalManager_2(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_end_BGSDecalManager_2

// @f4 0x14018a590
namespace ns_hknpRayCastQueryResult_getBodyId {
// hknpRayCastQueryResult_getBodyId: returns the 32-bit handle at +0x40 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle {
    Handle(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint32_t handle;  // 40

    Handle hknpRayCastQueryResult_getBodyId();
};

Handle Object::hknpRayCastQueryResult_getBodyId()
{
    return Handle(handle);
}
}   // namespace ns_hknpRayCastQueryResult_getBodyId

// @f4 0x14018a5a0
namespace ns_hknpRayCastQueryResult_getPosition {
// Returns the object itself.
void* hknpRayCastQueryResult_getPosition(void* self) { return self; }
}   // namespace ns_hknpRayCastQueryResult_getPosition

// @f4 0x14018a5b0
namespace ns_NiPointer_BSTempEffect_getPtr {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t NiPointer_BSTempEffect_getPtr(Owner* p) { return p->value; }
}   // namespace ns_NiPointer_BSTempEffect_getPtr

// @f4 0x14018a5c0
namespace ns_hknpRayCastQueryResult_getSurfaceNormal {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* hknpRayCastQueryResult_getSurfaceNormal(UnkObject* self) {
    return &self->unk10;
}
}   // namespace ns_hknpRayCastQueryResult_getSurfaceNormal
