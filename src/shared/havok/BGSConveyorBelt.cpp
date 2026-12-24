// Functions of shared/havok/BGSConveyorBelt in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <typeinfo>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESObjectREFR.h"
#include <xmmintrin.h>
#include <stdint.h>
#include <intrin.h>
#include <atomic>
#include "BSFixedString.h"

// @f4 0x140056dc0
namespace ns_BGSConveyorBelt_ContainsConveyorBelt {
extern "C" void* BSUtilities_GetObjectByName(void* a, void* b, bool c, bool d);
extern "C" char ConveyorBeltsNodeNameSC;
bool BGSConveyorBelt_ContainsConveyorBelt(void* a)
{
    void* r = BSUtilities_GetObjectByName(a, &ConveyorBeltsNodeNameSC, true, true);
    return r != nullptr;
}
}   // namespace ns_BGSConveyorBelt_ContainsConveyorBelt

// @f4 0x140056df0
namespace ns_BGSConveyorBelt_Add_TESObjectREFR_NiAVObject {
class BSFixedString { public: const char* p; };
class NiAVObject { public: char unk00[0x60]; float tx, ty, tz; };
class hkVector4f { public: __m128 v; };
class InitActionI;
class ExtraInitActions
{
public:
    static ExtraInitActions* GetOrCreate(TESObjectREFR& r);
    InitActionI* Find(unsigned int id) const;
};
class BSUtilities { public: static NiAVObject* GetObjectByName(NiAVObject* root, const BSFixedString& name, bool a, bool b); };
extern BSFixedString ConveyorBeltsNodeNameSC;
extern BSFixedString ConveyorBeltVelocityNodeNameSC;
extern float fBS2HkScaleSC_BGSConveyorBelt;
extern hkVector4f g_vectorfConstants_2_m128_f32_0;
namespace BGSConveyorBelt
{
enum Errors { E0 };
Errors Add(TESObjectREFR& r, const BSFixedString& n, const hkVector4f& v, bool a, bool b);
// src: PC_PDB_2019 0x140056df0
Errors Add(TESObjectREFR& arReference, NiAVObject& ar3d)
{
    NiAVObject* belt = BSUtilities::GetObjectByName(&ar3d, ConveyorBeltsNodeNameSC, true, true);
    NiAVObject* dir = BSUtilities::GetObjectByName(&ar3d, ConveyorBeltVelocityNodeNameSC, true, true);
    if (belt)
    {
        hkVector4f linVel; linVel.v = _mm_load_ps((const float*)&g_vectorfConstants_2_m128_f32_0);
        if (dir)
        {
            float* f = (float*)&linVel;
            f[0] = fBS2HkScaleSC_BGSConveyorBelt * dir->tx;
            f[1] = fBS2HkScaleSC_BGSConveyorBelt * dir->ty;
            f[2] = fBS2HkScaleSC_BGSConveyorBelt * dir->tz;
            f[3] = 0.0f;
        }
        if (!ExtraInitActions::GetOrCreate(arReference)->Find(2))
            return Add(arReference, ConveyorBeltsNodeNameSC, linVel, true, false);
    }
    return (Errors)0;
}
}
}   // namespace ns_BGSConveyorBelt_Add_TESObjectREFR_NiAVObject

// @f4 0x140058030
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_9ecf11c3 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int lambda_9ecf11c3_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_9ecf11c3(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_9ecf11c3_operator_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_9ecf11c3(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_9ecf11c3

// @f4 0x140058110
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_fc2cdbda {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int lambda_fc2cdbda_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_fc2cdbda(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_fc2cdbda_operator_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_fc2cdbda(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_fc2cdbda

// @f4 0x140058260
namespace ns_hknpThreadSafetyCheck_Accessor_1_ctor {
extern "C" void hknpThreadSafetyCheck_acquireWriteAccess(void*);
struct S { void* field0; };
S* hknpThreadSafetyCheck_Accessor_1_ctor(S* self, void* p)
{
    self->field0 = p;
    hknpThreadSafetyCheck_acquireWriteAccess(p);
    return self;
}
}   // namespace ns_hknpThreadSafetyCheck_Accessor_1_ctor

// @f4 0x140058280
namespace ns_hknpThreadSafetyCheck_Accessor_0_ctor {
extern "C" void hknpThreadSafetyCheck_acquireReadAccess(void*);
struct S { void* field0; };
S* hknpThreadSafetyCheck_Accessor_0_ctor(S* self, void* p)
{
    self->field0 = p;
    hknpThreadSafetyCheck_acquireReadAccess(p);
    return self;
}
}   // namespace ns_hknpThreadSafetyCheck_Accessor_0_ctor

// @f4 0x1400582a0
namespace ns_AutoRegisterCreator_ctor_BGSConveyorBelt {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSConveyorBelt::ConveyorBelt, InitActionI>, BSTCreateFactoryManager<unsigned int, InitActionI, 16>>
extern const void* const AutoRegisterFactory_vftable_5;
// vtable of AutoRegisterCreator<BGSConveyorBelt::ConveyorBelt, BSTCreateFactoryManager<unsigned int, InitActionI, 16>>
extern const void* const AutoRegisterCreator_vftable_5;

void* BSTSingletonImplicit_QInstance_ExtraInitActions();
void BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_InitActionI(void* creators, const unsigned int& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSConveyorBelt::ConveyorBelt, BSTCreateFactoryManager<unsigned int, InitActionI, 16>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the InitActionI
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSConveyorBeltConveyorBelt(const void** creator, const unsigned int& key)
{
    *creator = &AutoRegisterFactory_vftable_5;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_InitActionI(static_cast<char*>(BSTSingletonImplicit_QInstance_ExtraInitActions()) + 8, key, &self);
    *creator = &AutoRegisterCreator_vftable_5;
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSConveyorBelt

// @f4 0x1400582f0
namespace ns_AutoRegisterFactory_ctor_BGSConveyorBelt {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSConveyorBelt::ConveyorBelt, InitActionI>, BSTCreateFactoryManager<unsigned int, InitActionI, 16>>
extern const void* const AutoRegisterFactory_vftable_5;

void* BSTSingletonImplicit_QInstance_ExtraInitActions();
void BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_InitActionI(void* creators, const unsigned int& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSConveyorBelt::ConveyorBelt, InitActionI>, BSTCreateFactoryManager<unsigned int, InitActionI, 16>>
// (constructor): registers the creator under its key with the InitActionI factory manager.
const void** AutoRegisterFactory_BGSConveyorBeltConveyorBelt(const void** creator, const unsigned int& key)
{
    *creator = &AutoRegisterFactory_vftable_5;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_InitActionI(static_cast<char*>(BSTSingletonImplicit_QInstance_ExtraInitActions()) + 8, key, &self);
    return creator;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSConveyorBelt

// @f4 0x140058430
namespace ns_BGSConveyorBelt_ConveyorBelt_ctor_void {
// src: PC_PDB_2019 0x140058430 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

extern char BGSConveyorBelt_ConveyorBelt_vftable[];

extern __m128 xmm_00000000000000003f80000000000000;
void* BSFixedString_ctor_void(void* self);

namespace BGSConveyorBelt {
class ConveyorBelt
{
public:
    ConveyorBelt();

    void* vtable00;
    uint64_t unk08;   // 08
    struct { uint64_t unk00; } spSurfVel;   // 10 hkRefPtr<hknpLinearSurfaceVelocity>
    uint8_t Target[0x8];   // 18 BSFixedString
    struct { __m128 unk00; } LinVelLS;   // 20 hkVector4f
    bool On;   // 30
    bool Reverse;   // 31
};
}


BGSConveyorBelt::ConveyorBelt::ConveyorBelt()
{
    unk08 = 0;
    ((void**)this)[0] = (void*)BGSConveyorBelt_ConveyorBelt_vftable;
    spSurfVel.unk00 = 0;
    BSFixedString_ctor_void(&Target);
    (&LinVelLS.unk00)[0] = xmm_00000000000000003f80000000000000;
    On = false;
    Reverse = false;
}
}   // namespace ns_BGSConveyorBelt_ConveyorBelt_ctor_void

// @f4 0x140058490
namespace ns_bhkAutoWorldMark_ctor_hknpBSWorld_bhkAutoWorldMark_MarkType {
uint64_t hknpBSWorld_markForWrite(uint64_t);
uint64_t hknpBSWorld_markForRead(uint64_t);

extern __declspec(thread) uint8_t bhkAutoWorldMark_UseEmptyMarks;

uint64_t bhkAutoWorldMark_ctor_hknpBSWorld_bhkAutoWorldMark_MarkType(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    *reinterpret_cast<uint64_t*>(arg1) = arg2;
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = static_cast<uint32_t>(arg3);
    const uint8_t value411 = bhkAutoWorldMark_UseEmptyMarks;
    if (!(value411 != 0)) {
        if (!(arg2 == 0)) {
            if (!(static_cast<uint32_t>(arg3) != 0)) {
                hknpBSWorld_markForRead(arg2);
            } else {
                hknpBSWorld_markForWrite(arg2);
            }
        }
    } else {
        *reinterpret_cast<uint64_t*>(arg1) = 0;
        *reinterpret_cast<uint32_t*>(arg1 + 0x8) = 2;
    }
    return arg1;
}
}   // namespace ns_bhkAutoWorldMark_ctor_hknpBSWorld_bhkAutoWorldMark_MarkType

// @f4 0x140058590
namespace ns_hkRefPtr_hknpLinearSurfaceVelocity_dtor {
class hkClass;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot(hkReferencedObject*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace ns_hkRefPtr_hknpLinearSurfaceVelocity_dtor

// @f4 0x140058610
namespace ns_BGSConveyorBelt_ConveyorBelt_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
    void* m10; // +0x10
    unsigned char m18; // +0x18
};

struct Object2
{
    virtual void vf0(int);
};


extern unsigned char InitActionI_vftable[];
void* BSFixedString_dtor(void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void BGSConveyorBelt_ConveyorBelt_dtor(Object* apArg1)
{
    BSFixedString_dtor(&apArg1->m18);
    if (apArg1->m10 != 0)
    {
        HkRemoveReference(apArg1->m10);
    }
    apArg1->m10 = 0;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    (&apArg1->m0)[0] = InitActionI_vftable;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf0(1);
        return;
    }
}
}   // namespace ns_BGSConveyorBelt_ConveyorBelt_dtor

// @f4 0x1400586c0
namespace ns_bhkAutoWorldMark_dtor {
extern "C" void hknpBSWorld_unmarkForRead(void*);
extern "C" void hknpBSWorld_unmarkForWrite(void*);
struct S { void* field0; uint32_t field8; };
void bhkAutoWorldMark_dtor(S* self)
{
    void* p = self->field0;
    if (p) {
        if (self->field8 == 0) hknpBSWorld_unmarkForRead(p);
        else hknpBSWorld_unmarkForWrite(p);
        self->field0 = nullptr;
        self->field8 = 2;
    }
}
}   // namespace ns_bhkAutoWorldMark_dtor

// @f4 0x140058710
namespace ns_BGSConveyorBelt_ConveyorBelt_operator_new {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* BGSConveyorBelt_ConveyorBelt_operator_new(uint64_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 16, true);
}
}   // namespace ns_BGSConveyorBelt_ConveyorBelt_operator_new

// @f4 0x140058760
namespace ns_hknpLinearSurfaceVelocity_operator_new_u_int64 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hknpLinearSurfaceVelocity_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hknpLinearSurfaceVelocity_operator_new_u_int64

// @f4 0x140058790
namespace ns_BGSConveyorBelt_ConveyorBelt_operator_delete {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

// src: uses the global memory manager's deallocator with the aligned flag set.
void FreeAlignedAllocation(void* allocation)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, allocation, true);
}
}   // namespace ns_BGSConveyorBelt_ConveyorBelt_operator_delete

// @f4 0x1400587e0
namespace ns_hkRefPtr_hknpLinearSurfaceVelocity_operator_assign {
struct RefObj {
    void** vt;
    volatile long ref;
};

struct Holder {
    RefObj* ptr;
};

void hkRefPtr_hknpLinearSurfaceVelocity_operator_assign(Holder* self, RefObj* obj)
{
    if (obj && *(uint16_t*)((char*)obj + 0xa) != 0) {
        long old, nv;
        for (;;) {
            old = obj->ref;
            nv = (long)(((((uint32_t)old + 1u) ^ (uint32_t)old) & 0xffffu) ^ (uint32_t)old);
            if (_InterlockedCompareExchange(&obj->ref, nv, old) == old)
                break;
        }
    }
    RefObj* old = self->ptr;
    if (old && *(uint16_t*)((char*)old + 0xa) != 0) {
        long o, nv;
        for (;;) {
            o = old->ref;
            nv = (long)(((((uint32_t)o - 1u) ^ (uint32_t)o) & 0xffffu) ^ (uint32_t)o);
            if (_InterlockedCompareExchange(&old->ref, nv, o) == o)
                break;
        }
        if ((uint16_t)nv == 0) {
            void** vt = old->vt;
            ((void(*)(RefObj*))vt[3])(old);
        }
    }
    self->ptr = obj;
}
}   // namespace ns_hkRefPtr_hknpLinearSurfaceVelocity_operator_assign

// @f4 0x1400588f0
#pragma push_macro("IBST_CREATOR_DECLARED")
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSConveyorBelt {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

class InitActionI;
#ifndef IBST_CREATOR_DECLARED
#define IBST_CREATOR_DECLARED
template<class Product>
class IBSTCreator {
public:
    virtual ~IBSTCreator() {}
};
#endif

IBSTCreator<InitActionI>* AutoRegisterCreator_scalar_deleting_dtor_BGSConveyorBelt(IBSTCreator<InitActionI>* object, unsigned int flags)
{
    object->IBSTCreator<InitActionI>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSConveyorBelt
#pragma pop_macro("IBST_CREATOR_DECLARED")

// @f4 0x140058940
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSConveyorBelt {
class InitActionI;

template <class Product>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

struct ConveyorBeltActionRegistrar : IBSTCreator<InitActionI>
{
    ConveyorBeltActionRegistrar* AutoRegisterFactory_scalar_deleting_dtor_BGSConveyorBelt(uint32_t deletionFlags);
};

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

ConveyorBeltActionRegistrar* ConveyorBeltActionRegistrar::AutoRegisterFactory_scalar_deleting_dtor_BGSConveyorBelt(uint32_t deletionFlags)
{
    IBSTCreator<InitActionI>::~IBSTCreator();
    if (deletionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSConveyorBelt

// @f4 0x140058990
#pragma push_macro("IBST_CREATOR_DECLARED")
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSConveyorBelt {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

class InitActionI;
#ifndef IBST_CREATOR_DECLARED
#define IBST_CREATOR_DECLARED
template<class Product>
class IBSTCreator {
public:
    virtual ~IBSTCreator() {}
};
#endif

IBSTCreator<InitActionI>* BSTDerivedCreator_scalar_deleting_dtor_BGSConveyorBelt(IBSTCreator<InitActionI>* object, unsigned int flags)
{
    object->IBSTCreator<InitActionI>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSConveyorBelt
#pragma pop_macro("IBST_CREATOR_DECLARED")

// @f4 0x1400589e0
#pragma push_macro("IBST_CREATOR_DECLARED")
namespace ns_IBSTCreator_InitActionI_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

class InitActionI;
#ifndef IBST_CREATOR_DECLARED
#define IBST_CREATOR_DECLARED
template<class Product>
class IBSTCreator {
public:
    virtual ~IBSTCreator() {}
};
#endif

IBSTCreator<InitActionI>* IBSTCreator_InitActionI_scalar_deleting_dtor(IBSTCreator<InitActionI>* object, unsigned int flags)
{
    object->IBSTCreator<InitActionI>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_IBSTCreator_InitActionI_scalar_deleting_dtor
#pragma pop_macro("IBST_CREATOR_DECLARED")

// @f4 0x140058a30
namespace ns_BGSConveyorBelt_ConveyorBelt_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSConveyorBelt_ConveyorBelt_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSConveyorBelt_ConveyorBelt_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BGSConveyorBelt_ConveyorBelt_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 1);
    }
    return apArg1;
}
}   // namespace ns_BGSConveyorBelt_ConveyorBelt_scalar_deleting_dtor

// @f4 0x140058a90
namespace ns_InitActionI_scalar_deleting_dtor {
// InitActionI_scalar_deleting_dtor: InitActionI, virtual function slot 0 (the deleting destructor). Deletes the
// owned action, then returns the object to its pool when bit 0 of a_flags asks for it.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool MemoryManager_Instance_cbuffer;
extern PoolState MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

class OwnedAction
{
public:
    virtual ~OwnedAction();
};

class InitActionI
{
public:
    virtual ~InitActionI()
    {
        delete action;
    }

    InitActionI* InitActionI_scalar_deleting_dtor(unsigned int a_flags);

    OwnedAction* action;
};

InitActionI* InitActionI::InitActionI_scalar_deleting_dtor(unsigned int a_flags)
{
    this->InitActionI::~InitActionI();
    if (a_flags & 1) {
        if (MemoryManager_Instance_uiinitFence.state != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_InitActionI_scalar_deleting_dtor

// @f4 0x140058bd0
#pragma push_macro("InitActionI_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_BGSConveyorBelt_ConveyorBelt_InitActionI_Destroy {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef InitActionI_DESTRUCTOR_DECLARED
#define InitActionI_DESTRUCTOR_DECLARED
class InitActionI {
public:
    virtual ~InitActionI();
};
#endif

void BSTDerivedCreator_BGSConveyorBelt_ConveyorBelt_InitActionI_Destroy(void*, InitActionI* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_BGSConveyorBelt_ConveyorBelt_InitActionI_Destroy
#pragma pop_macro("InitActionI_DESTRUCTOR_DECLARED")

// @f4 0x140058bf0
namespace ns_NiAVObject_GetCollisionObject {
// An object holding a pointer member at offset 0x100.
struct Object {
    uint8_t unk000[0x100];
    void* unk100;

    void* NiAVObject_GetCollisionObject();
};

// Returns the pointer stored at 0x100.
void* Object::NiAVObject_GetCollisionObject()
{
    return unk100;
}
}   // namespace ns_NiAVObject_GetCollisionObject

// @f4 0x140058c00
namespace ns_LOADED_REF_DATA_GetFlag {
struct Obj {
    char pad[0x20];
    uint16_t flags;
};

bool LOADED_REF_DATA_GetFlag(const Obj* self, uint32_t mask)
{
    return (mask & self->flags) != 0;
}
}   // namespace ns_LOADED_REF_DATA_GetFlag

// @f4 0x140058c10
namespace ns_TESObjectREFR_GetLoadedDataFlag {
struct Sub58c10 {
    char pad[0x20];
    uint16_t flags;
};
struct T58c10 {
    char pad[0xf0];
    Sub58c10* sub;
};

bool TESObjectREFR_GetLoadedDataFlag(T58c10* self, uint32_t mask) {
    Sub58c10* s = self->sub;
    bool result = false;
    if (s)
        result = (mask & s->flags) != 0;
    return result;
}
}   // namespace ns_TESObjectREFR_GetLoadedDataFlag

// @f4 0x140058c30
namespace ns_NiAVObject_GetLocalTransform {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* NiAVObject_GetLocalTransform(UnkObject* self) {
    return &self->unk30;
}
}   // namespace ns_NiAVObject_GetLocalTransform

// @f4 0x140058c40
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSConveyorBelt {
// BSTScatterTableEntry<uint, IBSTCreator<InitActionI>*>: one slot of the hash table.
struct UintIBSTCreatorInitActionIEntry {
    uint32_t key;
    void* value;
    UintIBSTCreatorInitActionIEntry* next;
};

// BSTScatterTableKernel for keys uint and values IBSTCreator<InitActionI>*: the counts of a hash table.
struct UintIBSTCreatorInitActionIEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintIBSTCreatorInitActionIEntry* BSTScatterTableKernel_GetNewEntry_BGSConveyorBelt(UintIBSTCreatorInitActionIEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintIBSTCreatorInitActionIEntry* UintIBSTCreatorInitActionIEntryKernel::BSTScatterTableKernel_GetNewEntry_BGSConveyorBelt(UintIBSTCreatorInitActionIEntry* entries)
{
    UintIBSTCreatorInitActionIEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSConveyorBelt

// @f4 0x140058cb0
namespace ns_BGSConveyorBelt_ConveyorBelt_GetType {
// BGSConveyorBelt_ConveyorBelt_GetType: returns the constant 2.
// src: reasoned â€” immediate-return shape.
int BGSConveyorBelt_ConveyorBelt_GetType(void* self) { return 2; }
}   // namespace ns_BGSConveyorBelt_ConveyorBelt_GetType

// @f4 0x140058cc0
namespace ns_InitActionI_GetType {
class InitActionI {
public:
    uint32_t GetType() const;
};

uint32_t InitActionI::GetType() const
{
    return 0;
}
}   // namespace ns_InitActionI_GetType

// @f4 0x140058cd0
namespace ns_BSTScatterTableKernel_HashToEntry_BGSConveyorBelt {
struct T58cd0 {
    char pad[4];
    uint32_t count;
};

void* BSTScatterTableKernel_HashToEntry_BGSConveyorBelt(T58cd0* self, void* base, uint32_t arg) {
    uint64_t idx = (uint64_t)(self->count - 1) & (uint64_t)arg;
    return (char*)base + idx * 24;
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BGSConveyorBelt

// @f4 0x140058cf0
namespace ns_BSTScatterTableKernel_InitializeTable_BGSConveyorBelt {
struct ArrayObject
{
    int32_t unk0;
    int32_t count;
};

void BSTScatterTableKernel_InitializeTable_BGSConveyorBelt(ArrayObject* obj, void** data)
{
    if (!data)
        return;
    if (obj->count == 0)
        return;

    void** p = (void**)((uint8_t*)data + 0x10);
    int count = obj->count;
    while (count--)
    {
        *p = nullptr;
        p = (void**)((uint8_t*)p + 0x18);
    }
}
}   // namespace ns_BSTScatterTableKernel_InitializeTable_BGSConveyorBelt

// @f4 0x140058d10
namespace ns_BGSConveyorBelt_ConveyorBelt_LoadGame {
// src: symbol map (BGSLoadGameBuffer)
class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    void LoadStringA(BSFixedString& string);     // loads a pooled string

    uint8_t pad00[0x28];
};

// src: PC_PDB_2019 (BGSLoadFormBuffer)
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
public:
    uint8_t pad28[0x50 - 0x28];
};

// src: Havok (hkVector4f)
class hkVector4f
{
public:
    void set(float x, float y, float z, float w) { m_quad = _mm_setr_ps(x, y, z, w); }

    __m128 m_quad;
};

class ExtraInitActions;

// src: RTTI (InitActionI)
class InitActionI
{
public:
    virtual ~InitActionI();
    virtual void vf01();
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, ExtraInitActions& arActions);   // slot 2

    uint8_t pad08[0x10 - 0x08];
};

// src: PC_PDB_2019 (ExtraInitActions)
class ExtraInitActions
{
public:
    InitActionI* Find(uint32_t type) const;
    bool Remove(InitActionI* action);

    uint8_t pad00[0x18];
    InitActionI* upHead;    // 18
};

namespace BGSConveyorBelt
{
    // src: PC_PDB_2019 (BGSConveyorBelt::ConveyorBelt)
    class ConveyorBelt : public InitActionI
    {
    public:
        virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, ExtraInitActions& arActions);

        void* spSurfVel;        // 10
        BSFixedString Target;   // 18
        hkVector4f LinVelLS;    // 20
        bool On;                // 30
        bool Reverse;           // 31
    };
}

// src: PC_PDB_2019 0x140058d10
void BGSConveyorBelt::ConveyorBelt::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, ExtraInitActions& arActions)
{
    while (InitActionI* action = arActions.Find(2))
        arActions.Remove(action);
    apLoadGameBuffer->LoadStringA(Target);
    float z, x, y, w;
    apLoadGameBuffer->LoadDataEndian(&x, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&y, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&z, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&w, 4, 4);
    LinVelLS.set(x, y, z, w);
    apLoadGameBuffer->LoadDataEndian(&On, 1, 1);
    apLoadGameBuffer->LoadDataEndian(&Reverse, 1, 1);
}
}   // namespace ns_BGSConveyorBelt_ConveyorBelt_LoadGame

// @f4 0x140058e20
namespace ns_InitActionI_LoadGame {
// Does nothing (an empty override or callback).
void InitActionI_LoadGame()
{
}
}   // namespace ns_InitActionI_LoadGame

// @f4 0x140058e30
namespace ns_bhkAutoWorldMark_MarkWorld {
void hknpBSWorld_markForRead(void* p);
void hknpBSWorld_markForWrite(void* p);

struct T58e30 {
    void* ptr;
    uint32_t flag;
};

void bhkAutoWorldMark_MarkWorld(T58e30* self) {
    void* p = self->ptr;
    if (!p)
        return;
    if (self->flag == 0)
        return hknpBSWorld_markForRead(p);
    return hknpBSWorld_markForWrite(p);
}
}   // namespace ns_bhkAutoWorldMark_MarkWorld

// @f4 0x140058e50
namespace ns_BGSConveyorBelt_ConveyorBelt_OnDetach {
// addr: 0x140058e50
// src: public PC_PDB_2019 0x140058e50

class BSFixedString_140058e50 {
public:
    void* pData;
};

class NiAVObject {
public:
    virtual void unk00();
    virtual void DeleteThis() throw();
    volatile long m_refCount;  // 0x08
};

class BSFlattenedBoneRef {
public:
    BSFlattenedBoneRef() : spNode(0), unk08(-1) {}
    ~BSFlattenedBoneRef() throw()
    {
        NiAVObject* pObject = spNode;
        if (pObject && _InterlockedDecrement(&pObject->m_refCount) == 0)
            pObject->DeleteThis();
    }

    NiAVObject* spNode;  // 0x00
    int unk08;                     // 0x08
};

class TESObjectREFR {
public:
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk0A();
    virtual void unk0B();
    virtual void unk0C();
    virtual void unk0D();
    virtual void unk0E();
    virtual void unk0F();
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void unk13();
    virtual void unk14();
    virtual void unk15();
    virtual void unk16();
    virtual void unk17();
    virtual void unk18();
    virtual void unk19();
    virtual void unk1A();
    virtual void unk1B();
    virtual void unk1C();
    virtual void unk1D();
    virtual void unk1E();
    virtual void unk1F();
    virtual void unk20();
    virtual void unk21();
    virtual void unk22();
    virtual void unk23();
    virtual void unk24();
    virtual void unk25();
    virtual void unk26();
    virtual void unk27();
    virtual void unk28();
    virtual void unk29();
    virtual void unk2A();
    virtual void unk2B();
    virtual void unk2C();
    virtual void unk2D();
    virtual void unk2E();
    virtual void unk2F();
    virtual void unk30();
    virtual void unk31();
    virtual void unk32();
    virtual void unk33();
    virtual void unk34();
    virtual void unk35();
    virtual void unk36();
    virtual void unk37();
    virtual void unk38();
    virtual void unk39();
    virtual void unk3A();
    virtual void unk3B();
    virtual void unk3C();
    virtual void unk3D();
    virtual void unk3E();
    virtual void unk3F();
    virtual void unk40();
    virtual void unk41();
    virtual void unk42();
    virtual void unk43();
    virtual void unk44();
    virtual void unk45();
    virtual void unk46();
    virtual void unk47();
    virtual void unk48();
    virtual void unk49();
    virtual void unk4A();
    virtual void unk4B();
    virtual void unk4C();
    virtual void unk4D();
    virtual void unk4E();
    virtual void unk4F();
    virtual void unk50();
    virtual void unk51();
    virtual void unk52();
    virtual void unk53();
    virtual void unk54();
    virtual void unk55();
    virtual void unk56();
    virtual void unk57();
    virtual void unk58();
    virtual void unk59();
    virtual void unk5A();
    virtual void unk5B();
    virtual void unk5C();
    virtual void unk5D();
    virtual void unk5E();
    virtual void unk5F();
    virtual void unk60();
    virtual void unk61();
    virtual void unk62();
    virtual void unk63();
    virtual void unk64();
    virtual void unk65();
    virtual void unk66();
    virtual void unk67();
    virtual void unk68();
    virtual void unk69();
    virtual void unk6A();
    virtual void unk6B();
    virtual void unk6C();
    virtual void unk6D();
    virtual void unk6E();
    virtual void unk6F();
    virtual void unk70();
    virtual void unk71();
    virtual void unk72();
    virtual void unk73();
    virtual void unk74();
    virtual void unk75();
    virtual void unk76();
    virtual void unk77();
    virtual void unk78();
    virtual void unk79();
    virtual void unk7A();
    virtual void unk7B();
    virtual void unk7C();
    virtual void unk7D();
    virtual void unk7E();
    virtual void unk7F();
    virtual void unk80();
    virtual void unk81();
    virtual void unk82();
    virtual void unk83();
    virtual void unk84();
    virtual void unk85();
    virtual void unk86();
    virtual void unk87();
    virtual void unk88();
    virtual void unk89();
    virtual void unk8A();
    virtual void unk8B();
    virtual NiAVObject* Get3D() throw();
};

class ConveyorBelt {
public:
    unsigned int BGSConveyorBelt_ConveyorBelt_OnDetach(TESObjectREFR& arReference);
    virtual void unk00();
    virtual void unk08();
    void* unk08_pad;                       // 0x08
    void* spSurfVel;                       // 0x10
    BSFixedString_140058e50 Target;        // 0x18
    __m128 LinVelLS;                       // 0x20
    bool On;                               // 0x30
    bool Reverse;                          // 0x31
};

struct CollisionFunctor {
    ConveyorBelt* pBelt;
    unsigned int* pResult;

    CollisionFunctor(ConveyorBelt* apBelt, unsigned int* apResult)
        : pBelt(apBelt), pResult(apResult) {}
    void operator()(NiAVObject* apObject) const;
};

extern "C" bool BSFlattenedBoneTree_GetBoneByName(NiAVObject* apRoot, BSFixedString_140058e50 const& arName, BSFlattenedBoneRef& arRef) throw();
extern "C" void BSVisit_TraverseScenegraphNPCollision_lambda_9ecf11c3(NiAVObject* apRoot, CollisionFunctor& arFunctor) throw();

unsigned int ConveyorBelt::BGSConveyorBelt_ConveyorBelt_OnDetach(TESObjectREFR& arReference)
{
    unsigned int res = 5;
    if (spSurfVel)
    {
        NiAVObject* pRoot = arReference.Get3D();
        if (pRoot)
        {
            BSFlattenedBoneRef refData;
            if (BSFlattenedBoneTree_GetBoneByName(pRoot, Target, refData))
            {
                CollisionFunctor functor(this, &res);
                BSVisit_TraverseScenegraphNPCollision_lambda_9ecf11c3(refData.spNode, functor);
            }
            else
            {
                res = 2;
            }
        }
        else
        {
            res = 1;
        }
    }
    return res;
}
}   // namespace ns_BGSConveyorBelt_ConveyorBelt_OnDetach

// @f4 0x140058f10
namespace ns_BGSConveyorBelt_ConveyorBelt_OnFinishLoadGame {
struct SubData {
    uint8_t pad0[0x20];
    uint8_t flags;
};

struct Target {
    uint8_t pad0[0xf0];
    SubData* subData;
};

class Handler {
public:
    virtual void VFunc0();
    virtual void Process(Target* target);
};

static inline bool HasFlag(Target* target)
{
    SubData* sub = target->subData;
    if (sub) {
        return sub->flags & 1;
    }
    return false;
}

void BGSConveyorBelt_ConveyorBelt_OnFinishLoadGame(Handler* handler, Target* target)
{
    if (HasFlag(target)) {
        handler->Process(target);
    }
}
}   // namespace ns_BGSConveyorBelt_ConveyorBelt_OnFinishLoadGame
