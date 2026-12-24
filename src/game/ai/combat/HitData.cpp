// Functions of game/ai/combat/HitData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "MemoryManager.h"
#include <new>
#include <stdint.h>

// @f4 0x140fbdd80
namespace ns_lambda_3917b636_operator_call_HitData {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_operator_call_HitData(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_3917b636_operator_call_HitData

// @f4 0x140fbddd0
namespace ns_lambda_4b841932_operator_call_HitData {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_HitData(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_HitData

// @f4 0x140fbde20
namespace ns_HitData_ctor_void {
struct TimerBlock;
struct TrackedObject;

void DamageImpactData_ctor(TrackedObject* object);
void BGSObjectInstance_ctor_TESForm_TBO_InstanceData(TimerBlock* block, void* first, void* second);
void HitData_ClearData(TrackedObject* object);

// Reference to another object by pointer and ID.
struct ObjectRef
{
    void* object;
    uint32_t id;

    void Clear()
    {
        object = 0;
        id = 0;
    }
};

// Pair of links with a count between them.
struct LinkPair
{
    void* first;
    uint64_t count;
    void* second;

    void Clear()
    {
        first = 0;
        second = 0;
    }
};

struct TrackedObject
{
    uint8_t base[0x40];
    ObjectRef target;    // 0x40
    void* source;        // 0x50
    uint8_t timer[0x20]; // 0x58
    LinkPair links;      // 0x78
    uint8_t pad90[0x38];
    int32_t index;       // 0xc8

    TrackedObject* HitData_ctor_void();
};

// Constructs the object: base part, cleared references, the timer, no index, then the shared reset.
TrackedObject* TrackedObject::HitData_ctor_void()
{
    DamageImpactData_ctor(this);
    target.Clear();
    source = 0;
    BGSObjectInstance_ctor_TESForm_TBO_InstanceData((TimerBlock*)timer, 0, 0);
    links.Clear();
    index = -1;
    HitData_ClearData(this);
    return this;
}
}   // namespace ns_HitData_ctor_void

// @f4 0x140fbde80
namespace ns_HitData_ctor_HitData {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
    int m48; // +0x48
    uint8_t pad4c[0x4];
    void* m50; // +0x50
    unsigned char m58; // +0x58
    uint8_t pad59[0x1f];
    void* m78; // +0x78
    uint8_t pad80[0x8];
    void* m88; // +0x88
    uint8_t pad90[0x38];
    unsigned int mc8; // +0xc8
};

void BGSObjectInstance_ctor_TESForm_TBO_InstanceData(void*, int, int);
void HitData_Copy(void*, void*);
void DamageImpactData_ctor(void*, void*);

void* HitData_ctor_HitData(Object* apArg1, void* apArg2)
{
    DamageImpactData_ctor(apArg1, apArg2);
    apArg1->m40 = 0;
    (&apArg1->m48)[0] = 0;
    apArg1->m50 = 0;
    BGSObjectInstance_ctor_TESForm_TBO_InstanceData(&apArg1->m58, 0, 0);
    apArg1->m78 = 0;
    (&apArg1->m88)[0] = 0;
    apArg1->mc8 = 0xffffffff;
    HitData_Copy(apArg1, apArg2);
    return apArg1;
}
}   // namespace ns_HitData_ctor_HitData

// @f4 0x140fbdef0
namespace ns_HitData_dtor {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x30];
    Object5* m30; // +0x30
    uint8_t pad38[0x18];
    Object4* m50; // +0x50
    uint8_t pad58[0x8];
    Object3* m60; // +0x60
    uint8_t pad68[0x10];
    void* m78; // +0x78
    uint8_t pad80[0x8];
    unsigned char m88; // +0x88
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    virtual void vf0(int);
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


void BGSTypedFormValuePair_Clear(Object2*);
void BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(void*);

void HitData_dtor(Object* apArg1)
{
    Object2* sub = (Object2*)&apArg1->m88;
    if (sub->m0 != 0)
    {
        BGSTypedFormValuePair_Clear(sub);
    }
    BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(apArg1->m78);
    if (apArg1->m60 != 0)
    {
        Object3* value4 = apArg1->m60;
        if (_InterlockedDecrement((long*)&apArg1->m60->m8) == 0)
        {
            value4->vf0(1);
        }
    }
    if (apArg1->m50 != 0)
    {
        Object4* value6 = apArg1->m50;
        if (_InterlockedDecrement((long*)&apArg1->m50->m8) == 0)
        {
            value6->vf1();
        }
    }
    if (apArg1->m30 != 0)
    {
        Object5* value8 = apArg1->m30;
        long count2 = _InterlockedDecrement((long*)&apArg1->m30->m8);
        if (count2 == 0)
        {
            value8->vf1();
        }
    }
}
}   // namespace ns_HitData_dtor

// @f4 0x140fbdf70
namespace ns_HitData_ClearData {
struct RefObject
{
    virtual void Destroy(uint32_t flags) throw();
    volatile long refCount;     // 0x08
};

// A temporary holding a counted reference; releases it on destruction.
struct Handle
{
    ~Handle() throw()
    {
        RefObject* p = object;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
            p->Destroy(1);
    }

    void* pad00;
    RefObject* object;    // 0x08
};

void BGSObjectInstance_ctor_TESForm_TBO_InstanceData(Handle* out, void* a, void* b) throw();
void BGSObjectInstance_operator_assign(void* out, const Handle& handle) throw();
void BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(void* p) throw();
void BGSTypedFormValuePair_Clear(void* p) throw();

struct Thing
{
    char pad00[0x58];
    char field58[0x10];
    void* p68;                      // 0x68
    void* p70;                      // 0x70
    void* p78;                      // 0x78
    void* p80;                      // 0x80
    char field88[0x8];              // 0x88
    void* p90;                      // 0x90
    void* p98;                      // 0x98
    void* pa0;                      // 0xa0
    void* pa8;                      // 0xa8
    float fb0;                      // 0xb0
    float fb4;                      // 0xb4
    uint64_t pb8;                   // 0xb8
    uint64_t pc0;                   // 0xc0
    char padc8[4];
    uint32_t pcc;                   // 0xcc
    int32_t pd0;                    // 0xd0

    void HitData_ClearData();
};

void Thing::HitData_ClearData()
{
    pd0 = -1;
    p90 = 0;
    p98 = 0;
    pa0 = 0;
    pa8 = 0;
    {
        Handle h;
        BGSObjectInstance_ctor_TESForm_TBO_InstanceData(&h, 0, 0);
        BGSObjectInstance_operator_assign(&field58, h);
    }
    void** q = &p68;
    q[0] = 0;
    q[1] = 0;
    void* p = p78;
    if (p)
    {
        p78 = 0;
        BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(p);
    }
    p80 = 0;
    BGSTypedFormValuePair_Clear(&field88);
    pb8 = 0;
    pcc = 0;
    pc0 = 0x3f800000;
    fb4 = 1.0f;
    fb0 = 1.0f;
}
}   // namespace ns_HitData_ClearData

// @f4 0x140fbf360
namespace ns_HitData_SetAllDamageToZero {
struct Object;

#pragma pack(push, 1)
struct Object
{
	char pad00[0x90];
	unsigned __int64 u90;
	char pad98[0x4];
	unsigned int u9c;
	char pada0[0x4];
	unsigned __int64 ua4;
	unsigned int uac;
	char padb0[0x14];
	unsigned int uc4;
};
#pragma pack(pop)

void HitData_SetAllDamageToZero(Object* apThis)
{
	apThis->uc4 = apThis->uc4 & 0xfffffe07;
	apThis->u90 = 0;
	apThis->u9c = 0;
	apThis->ua4 = 0;
	apThis->uac = 0;
}
}   // namespace ns_HitData_SetAllDamageToZero

// @f4 0x140fbfc00
namespace ns_HitData_ApplyTypedDamageToDestructibleRef {
// src: PC_PDB_2019 0x140fbfc00
class ActorValueInfo;
class TESForm {
public:
    char header[0x1a];
    unsigned char type;
};
struct DamageType : TESForm {
    char alignment[5];
    ActorValueInfo* resistance;
};
struct DamageValue { DamageType* type; unsigned value; };
struct Damages : BSTArrayHeapAllocator, BSTArrayBase {};
struct InstanceData { char properties[0xb0]; Damages* damages; };
struct Weapon {
    struct Methods { void* slots[87]; InstanceData* (*GetInstanceData)(Weapon*); };
    Methods* methods;
};
class TESObjectREFR {
public:
    char refState[0xe0];
    TESForm* baseForm;
};
class BGSDestructibleObjectForm {
public:
    static BGSDestructibleObjectForm* GetDestructionForm(TESForm*);
};
class TaskQueueInterface {
public:
    void QueueUpdateDestructibleObject(TESObjectREFR*, float, const ActorValueInfo*, bool);
};
extern TaskQueueInterface* TaskQueueInterface_pInstance;
class HitData {
    char hitState[0x58];
    Weapon* weapon;
    InstanceData* instance;
public:
    void ApplyTypedDamageToDestructibleRef(TESObjectREFR* target, float multiplier);
};
void HitData::ApplyTypedDamageToDestructibleRef(TESObjectREFR* target, float multiplier) {
    BGSDestructibleObjectForm* destruction = target ? BGSDestructibleObjectForm::GetDestructionForm(target->baseForm) : 0;
    InstanceData* data = instance ? instance : weapon ? weapon->methods->GetInstanceData(weapon) : 0;
    if (destruction && data && data->damages) {
        Damages* values = data->damages;
        DamageValue* it = 0;
        if (values->size) it = static_cast<DamageValue*>(values->data);
        DamageValue* end = values->size ? static_cast<DamageValue*>(values->data) + values->size : 0;
        for (; it != end; ++it) {
            DamageType* type = it->type;
            unsigned value = it->value;
            if (type && value && type->type == 12)
                TaskQueueInterface_pInstance->QueueUpdateDestructibleObject(target, value * multiplier, type->resistance, false);
        }
    }
}
}   // namespace ns_HitData_ApplyTypedDamageToDestructibleRef

// @f4 0x140fbfd40
namespace ns_HitData_ClearVATSCommand {
struct HitData_ClearVATSCommand_Object
{
    uint8_t unk00[0x78];
    void* target;
};

extern "C" void BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(void* rcx);

extern "C" void HitData_ClearVATSCommand(void* rcx)
{
    HitData_ClearVATSCommand_Object* self = (HitData_ClearVATSCommand_Object*)rcx;
    void* target = self->target;

    if (target != nullptr)
    {
        self->target = nullptr;
        BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(target);
    }
}
}   // namespace ns_HitData_ClearVATSCommand

// @f4 0x140fbfd70
namespace ns_HitData_SetAttackData {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long refCount;
};

// A counted pointer.  src: modding community (NiPointer)
class NiObjectPointer {
public:
    NiObjectPointer& operator=(const NiObjectPointer& other) {
        NiRefObject* old = object;
        NiRefObject* incoming = other.object;
        if (old != incoming) {
            if (incoming) {
                _InterlockedIncrement(&incoming->refCount);
            }
            object = incoming;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis();
            }
        }
        return *this;
    }

    NiRefObject* object;
};

struct ObjectSlot {
    uint8_t unk00[0x50];
    NiObjectPointer object;

    void HitData_SetAttackData(const NiObjectPointer& incoming);
};

// Replaces the slot's object.
void ObjectSlot::HitData_SetAttackData(const NiObjectPointer& incoming) {
    object = incoming;
}
}   // namespace ns_HitData_SetAttackData

// @f4 0x140fbfdb0
namespace ns_HitData_SetVATSCommand {
struct Counted {
    volatile long refCount;
};

void BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(Counted* object);  // drops one reference

// Assigns a reference-counted pointer to the member at +0x78: takes a reference on the new pointee and drops the old one.
void HitData_SetVATSCommand(char* object, Counted* const* source)
{
    Counted* incoming = *source;
    Counted* old = *reinterpret_cast<Counted**>(object + 0x78);
    if (incoming != old) {
        if (incoming) {
            _InterlockedIncrement(&incoming->refCount);
        }
        *reinterpret_cast<Counted**>(object + 0x78) = incoming;
        BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(old);
    }
}
}   // namespace ns_HitData_SetVATSCommand

// @f4 0x140fbfde0
namespace ns_HitData_Copy {
// src: PC_PDB_2019 0x140fbfde0 (declaration types; members are read and written at byte offsets)

uint8_t* BGSObjectInstance_operator_assign(uint8_t*, uint8_t*);
uint8_t* DamageImpactData_operator_assign(uint8_t*, uint8_t*);
void BGSTypedFormValuePair_Copy(uint8_t*, uint8_t*);
void BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(uint8_t*);

void HitData_Copy(uint8_t* self, uint8_t* a1)
{
    uint64_t v0;
    uint64_t v1;
    uint64_t t0;
    uint64_t t1;
    int32_t r2;
    uint64_t t3;
    uint64_t t4;
    DamageImpactData_operator_assign(self, a1);
    *(uint32_t*)(self + 0x40) = *(uint32_t*)(a1 + 0x40);
    *(uint32_t*)(self + 0x44) = *(uint32_t*)(a1 + 0x44);
    *(uint32_t*)(self + 0x48) = *(uint32_t*)(a1 + 0x48);
    t0 = ((uint64_t*)(self + 0x50))[0];
    t1 = *(uint64_t*)(a1 + 0x50);
    if ((t0 != t1)) {
        if ((t1 != (uint64_t)0)) {
            _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)t1 + 0x8));
            v0 = t1;
        } else {
            v0 = (uint64_t)0;
        }
        *(uint64_t*)(self + 0x50) = v0;
        if ((t0 != (uint64_t)0)) {
            r2 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t0 + 0x8));
            if ((r2 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t0) + 0x8))();
            }
        }
    }
    BGSObjectInstance_operator_assign((self + 0x58), (a1 + 0x58));
    *(uint64_t*)(self + 0x68) = *(uint64_t*)(a1 + 0x68);
    *(uint64_t*)(self + 0x70) = *(uint64_t*)(a1 + 0x70);
    t3 = *(uint64_t*)(a1 + 0x78);
    t4 = ((uint64_t*)(self + 0x78))[0];
    if ((t3 != t4)) {
        if ((t3 != (uint64_t)0)) {
            _InterlockedIncrement((long*)(uint8_t*)t3);
            v1 = t3;
        } else {
            v1 = (uint64_t)0;
        }
        *(uint64_t*)(self + 0x78) = v1;
        BSTSmartPointerIntrusiveRefCount_VATSCommand_Release((uint8_t*)t4);
    }
    *(uint64_t*)(self + 0x80) = *(uint64_t*)(a1 + 0x80);
    BGSTypedFormValuePair_Copy((self + 0x88), (uint8_t*)*(uint64_t*)(a1 + 0x88));
    *(uint32_t*)(self + 0x90) = *(uint32_t*)(a1 + 0x90);
    *(uint32_t*)(self + 0x94) = *(uint32_t*)(a1 + 0x94);
    *(uint32_t*)(self + 0x98) = *(uint32_t*)(a1 + 0x98);
    *(uint32_t*)(self + 0x9c) = *(uint32_t*)(a1 + 0x9c);
    *(uint32_t*)(self + 0xa0) = *(uint32_t*)(a1 + 0xa0);
    *(uint32_t*)(self + 0xa4) = *(uint32_t*)(a1 + 0xa4);
    *(uint32_t*)(self + 0xa8) = *(uint32_t*)(a1 + 0xa8);
    *(uint32_t*)(self + 0xac) = *(uint32_t*)(a1 + 0xac);
    *(uint32_t*)(self + 0xb0) = *(uint32_t*)(a1 + 0xb0);
    *(uint32_t*)(self + 0xb4) = *(uint32_t*)(a1 + 0xb4);
    *(uint32_t*)(self + 0xb8) = *(uint32_t*)(a1 + 0xb8);
    *(uint32_t*)(self + 0xbc) = *(uint32_t*)(a1 + 0xbc);
    *(uint32_t*)(self + 0xc0) = *(uint32_t*)(a1 + 0xc0);
    *(uint32_t*)(self + 0xc4) = *(uint32_t*)(a1 + 0xc4);
    *(uint32_t*)(self + 0xc8) = *(uint32_t*)(a1 + 0xc8);
    *(uint32_t*)(self + 0xcc) = *(uint32_t*)(a1 + 0xcc);
    *(uint32_t*)(self + 0xd0) = *(uint32_t*)(a1 + 0xd0);
}
}   // namespace ns_HitData_Copy

// @f4 0x140fc1b00
namespace ns_HitData_DetermineCriticalDamage {

struct BSPHandle
{
    unsigned int iBits;
};

struct HandleRefVtbl
{
    void* destructor;
    void (*deleteThis)(void* self);
};

struct HandleRef
{
    HandleRefVtbl* vtable;
    volatile long count;
};

struct ActorMethods
{
    void* base[182];
    void* (*isProjectile)(void* self);
};

struct Actor
{
    ActorMethods* vtable;
    char pad0[0x20 - 8];
    HandleRef handleRef;
    char pad1[0x260 - 0x30];
    unsigned int formFlags;
};

struct TESObjectREFR
{
    ActorMethods* vtable;
    char pad0[0x20 - 8];
    HandleRef handleRef;
    char pad1[0x260 - 0x30];
    unsigned long long formFlags;
};

struct ActorRef
{
    Actor* ptr;
};

struct RefrRef
{
    TESObjectREFR* ptr;
};

struct TESObjectWEAP
{
    char pad0[0x210];
    void* criticalEffect;
    char pad1[0x29c - 0x218];
    float criticalMultiplier;
    char pad2[0x2a8 - 0x2a0];
    unsigned int flags2a8;
    char pad3[0x2cf - 0x2ac];
    unsigned char type;
};

struct TBO_InstanceDataVtbl
{
    void (*destructor)(void* self, int flag);
};

struct TBO_InstanceData
{
    TBO_InstanceDataVtbl* vtable;
    volatile long refCount;
    char pad0[0x78 - 0x10];
    void* criticalEffect;
    char pad1[0x104 - 0x80];
    float criticalMultiplier;
    char pad2[0x110 - 0x108];
    unsigned int flags;
};

struct BGSObjectInstance
{
    void* pObject;
    TBO_InstanceData* spInstanceData;
};

struct VATSCommand
{
    char pad0[0x122];
    unsigned char criticalAttack;
};

struct HitData
{
    char pad0[0x40];
    BSPHandle hAggressor;
    BSPHandle hTarget;
    BSPHandle hSourceRef;
    char pad1[0x58 - 0x4c];
    TESObjectWEAP* pWeapon;
    TBO_InstanceData* pInstanceData;
    void* pCriticalEffect;
    char pad2[0x78 - 0x70];
    VATSCommand* pVATSCommand;
    char pad3[0x90 - 0x80];
    float fHealthDamage;
    char pad4[0xc0 - 0x94];
    float fCriticalDamageMult;
    unsigned int uiFlags;

    float DetermineCriticalDamage();  // src: PC_PDB_2019 0x140fc1b00
};

extern "C" __declspec(noalias) bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const BSPHandle* handle, Actor** out);
extern "C" __declspec(noalias) bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(BSPHandle* handle, TESObjectREFR** out);
extern "C" void BGSObjectInstance_ctor_TESForm_TBO_InstanceData(BGSObjectInstance* self, void* form, TBO_InstanceData* instance);
extern "C" float CombatFormulas_GetCriticalChance(Actor* actor);
extern "C" bool BGSEntryPoint_HandleEntryPoint(int entry, void* actor, ...);
extern "C" float BSRandom_Float0To1();

float HitData::DetermineCriticalDamage()  // src: PC_PDB_2019 0x140fc1b00
{
    bool bCritical = false;

    ActorRef spaggressor;
    spaggressor.ptr = nullptr;
    BSPHandle aggressorHandle;
    aggressorHandle.iBits = hAggressor.iBits;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(&aggressorHandle, &spaggressor.ptr);

    ActorRef sptarget;
    sptarget.ptr = nullptr;
    BSPHandle targetHandle;
    targetHandle.iBits = hTarget.iBits;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(&targetHandle, &sptarget.ptr);

    BGSObjectInstance aggressorInstance;
    BGSObjectInstance_ctor_TESForm_TBO_InstanceData(&aggressorInstance, spaggressor.ptr, nullptr);
    BGSObjectInstance targetInstance;
    BGSObjectInstance_ctor_TESForm_TBO_InstanceData(&targetInstance, sptarget.ptr, nullptr);

    if (!(((unsigned char)(uiFlags >> 12) & 1) ||
          ((unsigned char)(uiFlags >> 14) & 1) ||
          ((unsigned char)(uiFlags >> 13) & 1)))
    {
        float fchance = CombatFormulas_GetCriticalChance(spaggressor.ptr);
        BGSEntryPoint_HandleEntryPoint(1, spaggressor.ptr, &pWeapon, &targetInstance, &fchance);
        BGSEntryPoint_HandleEntryPoint(17, sptarget.ptr, &pWeapon, &aggressorInstance, &fchance);
        if (((unsigned char)(uiFlags >> 18) & 1) && pWeapon != nullptr && pWeapon->type == 9)
            BGSEntryPoint_HandleEntryPoint(154, spaggressor.ptr, &pWeapon, &fchance);

        float chance = fchance * 0.01f;
        bCritical = chance >= BSRandom_Float0To1();

        RefrRef spsource;
        spsource.ptr = nullptr;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&hSourceRef, &spsource.ptr);
        if (spsource.ptr != nullptr)
        {
            if (spsource.ptr->vtable->isProjectile(spsource.ptr) != nullptr &&
                (bCritical || (((unsigned char)(spsource.ptr->formFlags >> 24) & 1) != 0)))
                bCritical = true;
            HandleRef* ref = &spsource.ptr->handleRef;
            if ((_InterlockedDecrement(&ref->count) & 0x3ff) == 0)
                ref->vtable->deleteThis(ref);
        }
    }

    if (!bCritical && pVATSCommand != nullptr)
        bCritical = ((unsigned char)(pVATSCommand->criticalAttack >> 1) & 1) != 0;

    float result = 0.0f;
    if (bCritical)
    {
        uiFlags |= 8;
        if (pWeapon != nullptr)
        {
            float mult = (pInstanceData != nullptr) ? pInstanceData->criticalMultiplier : pWeapon->criticalMultiplier;
            fCriticalDamageMult = mult;
            BGSEntryPoint_HandleEntryPoint(2, spaggressor.ptr, &pWeapon, &targetInstance, &fCriticalDamageMult);
            result = (fCriticalDamageMult - 1.0f) * fHealthDamage;
            if (pWeapon->type != 9 || !((unsigned char)(uiFlags >> 18) & 1))
            {
                bool significant = (pInstanceData != nullptr)
                    ? (((pInstanceData->flags >> 8) & 1) != 0)
                    : (((pWeapon->flags2a8 >> 8) & 1) != 0);
                if (significant)
                    uiFlags |= 0x10;
                else
                    uiFlags &= ~0x10u;
                pCriticalEffect = (pInstanceData != nullptr) ? pInstanceData->criticalEffect : pWeapon->criticalEffect;
            }
        }
    }

    TBO_InstanceData* targetInst = targetInstance.spInstanceData;
    if (targetInst != nullptr && _InterlockedDecrement(&targetInst->refCount) == 0)
        targetInst->vtable->destructor(targetInst, 1);

    TBO_InstanceData* aggressorInst = aggressorInstance.spInstanceData;
    if (aggressorInst != nullptr && _InterlockedDecrement(&aggressorInst->refCount) == 0)
        aggressorInst->vtable->destructor(aggressorInst, 1);

    if (sptarget.ptr != nullptr)
    {
        HandleRef* ref = &sptarget.ptr->handleRef;
        if ((_InterlockedDecrement(&ref->count) & 0x3ff) == 0)
            ref->vtable->deleteThis(ref);
    }

    if (spaggressor.ptr != nullptr)
    {
        HandleRef* ref = &spaggressor.ptr->handleRef;
        if ((_InterlockedDecrement(&ref->count) & 0x3ff) == 0)
            ref->vtable->deleteThis(ref);
    }

    return result;
}
}   // namespace ns_HitData_DetermineCriticalDamage

// @f4 0x140fc1e70
namespace ns_lambda_31dc6531_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_31dc6531_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_lambda_31dc6531_operator_call

// @f4 0x140fc1ea0
namespace ns_lambda_52b39d6e_operator_call {
// Appends an element to the container held by the wrapper. src: reasoned name
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* array, const void* element);

int WrapperArrayAppend(void** owner, const void* element)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*owner, element);
    return 1;
}
}   // namespace ns_lambda_52b39d6e_operator_call

// @f4 0x140fc2030
namespace ns_lambda_268abb99_operator_call {
class ActorValueInfo;

class ActorValue
{
public:
    char pad00[0xd8];
    ActorValueInfo* avA;            // 0xd8
    char padE0[0x1d0 - 0xe0];
    ActorValueInfo* avB;            // 0x1d0
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class EffectSetting
{
public:
    char pad00[0x70];
    uint32_t flags;                 // 0x70
    char pad74[0xd0 - 0x74];
    int archetype;                  // 0xd0
    char padD4[4];
    ActorValueInfo* primaryAV;      // 0xd8

    bool HasFlag() const { return (flags >> 2) & 1; }
};

class EffectItem
{
public:
    char pad00[0x10];
    EffectSetting* pEffectSetting;  // 0x10

    float GetMagnitude() const;
    int GetDuration() const;
};

struct Lambda
{
    float* total;

    int operator()(EffectItem* apEffect) const;
};

int Lambda::operator()(EffectItem* apEffect) const
{
    if (apEffect)
    {
        EffectSetting* setting = apEffect->pEffectSetting;
        if (setting->archetype == 0 && setting->HasFlag())
        {
            ActorValueInfo* av = setting->primaryAV;
            if (av == BSTSingletonImplicit<ActorValue>::QInstance().avA ||
                (av = apEffect->pEffectSetting->primaryAV) == BSTSingletonImplicit<ActorValue>::QInstance().avB)
            {
                int duration = apEffect->GetDuration();
                float* sum = total;
                int count = duration > 1 ? duration : 1;
                *sum += apEffect->GetMagnitude() * (float)count;
            }
        }
    }
    return 1;
}
}   // namespace ns_lambda_268abb99_operator_call

// @f4 0x140fc24c0
namespace ns_lambda_591cfa57_operator_call {
uint64_t TaskQueueInterface_QueueUpdateDestructibleObject(uint64_t, uint64_t, float, uint64_t, uint8_t);

extern uint64_t TaskQueueInterface_pInstance;

uint32_t lambda_591cfa57_operator_call(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    if (!(arg2 == 0)) {
        if (!(static_cast<uint32_t>(arg3) == 0)) {
            const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg2 + 0x1a);
            if (!(value1 != 12)) {
                const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
                const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1);
                const uint64_t value4 = TaskQueueInterface_pInstance;
                const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value3);
                const float value6 = *reinterpret_cast<const float*>(value2);
                const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg2 + 0x20);
                TaskQueueInterface_QueueUpdateDestructibleObject(value4, value5, (static_cast<float>(static_cast<int64_t>(static_cast<uint64_t>(static_cast<uint32_t>(arg3)))) * value6), value7, 0);
                return 1;
            }
            return 1;
        }
        return 1;
    }
    return 1;
}
}   // namespace ns_lambda_591cfa57_operator_call

// @f4 0x140fc2530
namespace ns_lambda_a0a3f5ed_operator_call {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_a0a3f5ed_operator_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2((char*)BSTSingletonSDMBase_pinstanceS + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_lambda_a0a3f5ed_operator_call

// @f4 0x140fc25b0
namespace ns_lambda_b8f09657_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* apList, void* apObject, unsigned int auiValue);

bool lambda_b8f09657_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(BSTSingletonSDMBase_pinstanceS_2 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_b8f09657_operator_call

// @f4 0x140fc2630
namespace ns_lambda_9544e600_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_9544e600_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_9544e600_operator_call

// @f4 0x140fc26c0
namespace ns_lambda_3dbcd7a6_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_3dbcd7a6_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_3dbcd7a6_operator_call

// @f4 0x140fc2710
namespace ns_lambda_3dbcd7a6_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_3dbcd7a6_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_3dbcd7a6_helper_func_cdecl

// @f4 0x140fc2790
namespace ns_lambda_f0a9df85_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_f0a9df85_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_f0a9df85_operator_call

// @f4 0x140fc27b0
namespace ns_lambda_f0a9df85_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool lambda_f0a9df85_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_f0a9df85_helper_func_cdecl

// @f4 0x140fc2800
namespace ns_lambda_2916f4c0_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_2916f4c0_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_2916f4c0_operator_call

// @f4 0x140fc2850
namespace ns_lambda_2916f4c0_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_2916f4c0_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_2916f4c0_helper_func_cdecl

// @f4 0x140fc28d0
namespace ns_lambda_6e2fd0db_operator_call {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_6e2fd0db_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, slot);
    return 1;
}
}   // namespace ns_lambda_6e2fd0db_operator_call

// @f4 0x140fc2910
namespace ns_lambda_697a13eb_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int lambda_697a13eb_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}
}   // namespace ns_lambda_697a13eb_operator_call

// @f4 0x140fc2950
namespace ns_lambda_a8ec8d4f_operator_call {
struct Form
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector
{
    void* unk00;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* collector, Form** form);

struct Functor
{
    const uint8_t* formType;
    Collector** collector;

    uint32_t operator()(Form** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_a8ec8d4f_operator_call(Functor* self, Form** form)
{
    return (*self)(form);
}
}   // namespace ns_lambda_a8ec8d4f_operator_call

// @f4 0x140fc2980
namespace ns_BSTArray_EffectItem_BSTArrayHeapAllocator_ForEach_lambda_268abb99 {
struct Item;
struct Context;

uint32_t lambda_268abb99_operator_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_EffectItem_BSTArrayHeapAllocator_ForEach_lambda_268abb99(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = lambda_268abb99_operator_call(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_EffectItem_BSTArrayHeapAllocator_ForEach_lambda_268abb99

// @f4 0x140fc29f0
namespace ns_BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_a2ad2d38 {
struct Item;
struct Context;

uint32_t lambda_a2ad2d38_operator_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_a2ad2d38(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = lambda_a2ad2d38_operator_call(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_a2ad2d38

// @f4 0x140fc2ab0
namespace ns_TESEnchantableForm_ForEachEnchantingOnForm_lambda_a2ad2d38 {
class TESEnchantableForm {public:
    virtual ~TESEnchantableForm();
    void* field_08;
};

struct Node {
    virtual void* slot_00();
    virtual void* slot_01();
    virtual void* slot_02();
    virtual void* slot_03();
    virtual void* slot_04();
    virtual void* slot_05();
    virtual void* slot_06();
    virtual void* GetTarget();
};

struct Owner {};
struct Output {};

Node* ExtraDataList_GetInstanceData(Owner* owner);
void* ExtraDataList_GetEnchantment(Owner* owner);
void BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_a2ad2d38(void* target, Output* output);
void lambda_a2ad2d38_operator_call(Output* output, void* value);

// Casts the form, passes a target and a value to the output.
void TESEnchantableForm_ForEachEnchantingOnForm_lambda_a2ad2d38(TESForm* form, Owner* owner, Node* node, Output* output)
{
    TESEnchantableForm* enchantable = dynamic_cast<TESEnchantableForm*>(form);
    if (enchantable) {
        if (!node && owner) {
            node = ExtraDataList_GetInstanceData(owner);
        }
        if (node) {
            void* target = node->GetTarget();
            if (target) {
                BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_a2ad2d38(target, output);
            }
        }
        void* value = enchantable->field_08;
        if (!value && owner) {
            value = ExtraDataList_GetEnchantment(owner);
        }
        lambda_a2ad2d38_operator_call(output, value);
    }
}
}   // namespace ns_TESEnchantableForm_ForEachEnchantingOnForm_lambda_a2ad2d38

// @f4 0x140fc2b60
namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_591cfa57 {
// BGSTypedFormValuePair::ForEachPair<lambda>: src: PC_PDB_2019 0x140fc2b60. The lambda (Game/AI/Combat/HitData.cpp)
// queues destructible-object damage on the hit reference for each damage type of the hit, scaled by its value; it is
// written here as a named functor with the same by-reference captures.

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T* begin() const
    {
        const T* p = 0;
        if (this->size)
            p = (const T*)this->data;
        return p;
    }

    const T* end() const
    {
        const T* p = 0;
        if (this->size)
            p = (const T*)this->data + this->size;
        return p;
    }
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

class ActorValueInfo;
class TESObjectREFR;
class SpellItem;

enum { kFormType_DMGT = 0x0C };

// src: RTTI (BGSDamageType: the resisting actor value and an optional spell)
class BGSDamageType : public TESForm
{
public:
    struct Data
    {
        ActorValueInfo* pResistance;   // 20
        SpellItem* pSpell;             // 28
    };

    Data data;
};

class TaskQueueInterface
{
public:
    void QueueUpdateDestructibleObject(TESObjectREFR* __restrict apRef, float afDamage, const ActorValueInfo* apDamageAV, bool abUnused);
};

extern TaskQueueInterface* TaskQueueInterface_pInstance;   // TaskQueueInterface singleton

class BGSTypedFormValuePair
{
public:
    union SharedVal
    {
        uint32_t i;
        float f;
    };

    template <class F>
    static void ForEachPair(const F& arFunc, const BSTArray<BSTTuple<TESForm*, SharedVal>, BSTArrayHeapAllocator>* apPairs);
};

template <class F>
void BGSTypedFormValuePair::ForEachPair(const F& arFunc, const BSTArray<BSTTuple<TESForm*, SharedVal>, BSTArrayHeapAllocator>* apPairs)
{
    if (apPairs) {
        for (const BSTTuple<TESForm*, SharedVal>* it = apPairs->begin(), *last = apPairs->end(); it != last; ++it)
            arFunc(it->first, it->second.i);
    }
}

// src: reasoned (stand-in for the HitData.cpp lambda)
struct QueueDestructibleDamageFunctor
{
    void operator()(TESForm* apForm, uint32_t auiValue) const
    {
        if (apForm && auiValue && apForm->cFormType == kFormType_DMGT) {
            const BGSDamageType* pDamageType = static_cast<const BGSDamageType*>(apForm);
            TaskQueueInterface_pInstance->QueueUpdateDestructibleObject(rpTarget, (float)auiValue * rfScale, pDamageType->data.pResistance, false);
        }
    }

    TESObjectREFR* const& rpTarget;
    const float& rfScale;
};

template void BGSTypedFormValuePair::ForEachPair<QueueDestructibleDamageFunctor>(const QueueDestructibleDamageFunctor&,
    const BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>*);
}   // namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_591cfa57

// @f4 0x140fc2c00
namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_86cde355 {
extern "C" int lambda_86cde355_operator_call(void* self, void* a, uint32_t b);
struct Pair {
    void* first;
    uint32_t second;
};
struct Arr {
    Pair* data;
    uint32_t cap;
    uint32_t unk;
    uint32_t size;
};
void BGSTypedFormValuePair_ForEachPair_lambda_86cde355(void* self, Arr* arr) {
    if (!arr) return;
    Pair* end = 0;
    Pair* begin = 0;
    uint32_t n = arr->size;
    if (n) {
        begin = arr->data;
        end = begin + n;
    }
    for (Pair* it = begin; it != end; ++it) {
        if (!lambda_86cde355_operator_call(self, it->first, it->second)) break;
    }
}
}   // namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_86cde355

// @f4 0x140fc2d60
namespace ns_HitData_MultLimbDamage {
class Actor;
class BGSBodyPartData;

struct BGSBodyPart
{
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    float fDamageMult;
    uint32_t unk84, unk88, unk8c, unk90, unk94, unk98, unk9c;
    uint64_t unka0, unka8, unkb0, unkb8, unkc0, unkc8, unkd0, unkd8;
    uint64_t unke0, unke8, unkf0, unkf8, unk100, unk108;
    uint32_t unk110;
    uint8_t unk114;
    uint8_t flags115;
};

struct HandleRefObject
{
    void* vtable;
    long uiRefCount;
};

struct Actor_140fc2d60
{
    uint64_t unk00, unk08, unk10, unk18;
    HandleRefObject refObject;
};

struct NiPointerActor
{
    Actor_140fc2d60* pObject;
};

bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const uint32_t* a_handle, NiPointerActor* a_pointer);
BGSBodyPartData* Actor_GetBodyPartData(const Actor_140fc2d60* a_actor);
BGSBodyPart* BGSBodyPartData_GetBodyPart_BGSBodyPartDefs_LIMB_ENUM(const BGSBodyPartData* a_data, uint32_t a_limb);

extern Actor_140fc2d60* TESObjectREFR_pPlayerRefr;
extern float real_3f800000;
extern float fCombatPlayerBodyPartDamageMult_uValue_str;

class HitData
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint32_t hAggressor;
    uint32_t hTarget;
    uint32_t hSourceRef;
    void* spAttackData;
    uint64_t Weapon0, Weapon1;
    void* pCriticalEffect;
    void* pHitEffect;
    void* spVATSCommand;
    void* pAmmo;
    void* pDamageTypesA;
    float fHealthDamage;
    float fTotalDamage;
    float fPhysicalDamage;
    float fTargetedLimbDamage;
    float fPercentBlocked;
    float fResistedPhysicalDamage;
    float fResistedTypedDamage;
    uint32_t eStagger;
    float fSneakAttackBonus;
    float fBonusHealthDamageMult;
    float fPushBack;
    float fReflectedDamage;
    float fCriticalDamageMult;
    uint32_t uiFlags;
    uint32_t EquipIndex;
    uint32_t uiMaterial;
    uint32_t eDamageLimb;

    void MultLimbDamage();
};

// src: PC_PDB_2019 0x140fc2d60
void HitData::MultLimbDamage()
{
    NiPointerActor spTarget = { 0 };
    uint32_t handle = hTarget;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(&handle, &spTarget);
    NiPointerActor target = spTarget;
    if (target.pObject)
    {
        if (eDamageLimb != 0xFFFFFFFFu)
        {
            BGSBodyPartData* data = Actor_GetBodyPartData(target.pObject);
            if (data)
            {
                BGSBodyPart* part = BGSBodyPartData_GetBodyPart_BGSBodyPartDefs_LIMB_ENUM(data, eDamageLimb);
                if (part)
                {
                    float mult = part->fDamageMult;
                    if (target.pObject == TESObjectREFR_pPlayerRefr)
                    {
                        if (part->flags115 == 1)
                            mult = real_3f800000;
                        mult *= fCombatPlayerBodyPartDamageMult_uValue_str;
                    }
                    fHealthDamage *= mult;
                    fTargetedLimbDamage *= mult;
                }
            }
        }
        HandleRefObject* ref = &target.pObject->refObject;
        long count = _InterlockedExchangeAdd(&ref->uiRefCount, -1) - 1;
        if ((count & 0x3FF) == 0)
            (*reinterpret_cast<void (**)(HandleRefObject*)>(reinterpret_cast<void**>(ref->vtable) + 1))(ref);
    }
}
}   // namespace ns_HitData_MultLimbDamage

// @f4 0x140fc2e40
namespace ns_BSWeightedRandom_BGSBodyPart_26_PickResult {
extern "C" uint32_t BSRandom_UnsignedInt_u_int(uint32_t selector);

// Object holding a table of entries and the run length of each entry.
struct EntryTable {
    void* entries[26];       // 0x000
    uint32_t runs[26];       // 0x0d0
    uint32_t selector;       // 0x138
    uint32_t runCount;       // 0x13c
};

// src: reasoned name - resolves an entry by walking the run-length table.
void* BSWeightedRandom_BGSBodyPart_26_PickResult(EntryTable* table) {
    uint32_t selector = table->selector;
    uint32_t index = BSRandom_UnsignedInt_u_int(selector);
    uint32_t count = table->runCount;
    for (uint32_t i = 0; i < count; ++i) {
        uint32_t run = table->runs[i];
        if (index < run)
            return table->entries[i];
        index -= run;
    }
    return nullptr;
}
}   // namespace ns_BSWeightedRandom_BGSBodyPart_26_PickResult

// @f4 0x140fc2f10
namespace ns_ActorValue_QREFLECT_DAMAGE {
extern const uint64_t* BSTSingletonImplicit_ActorValue_QInstance();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlot1E8() {
    return BSTSingletonImplicit_ActorValue_QInstance()[61];
}
}   // namespace ns_ActorValue_QREFLECT_DAMAGE

// @f4 0x140fc2f30
namespace ns_ActorValue_QSHIELD_PERKS {
extern const uint64_t* BSTSingletonImplicit_ActorValue_QInstance();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlot218() {
    return BSTSingletonImplicit_ActorValue_QInstance()[67];
}
}   // namespace ns_ActorValue_QSHIELD_PERKS

// @f4 0x142ab55b0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HitData {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HitData();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HitData() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HitData);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HitData

// @f4 0x142ab55e0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_HitData {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_HitData()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_HitData

// @f4 0x142ab55f0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_HitData {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_HitData();

void init_BSResource_StreamerTraits_MaxKeyValue_HitData()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_HitData);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_HitData

// @f4 0x142ab5600
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_HitData_2 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_HitData_2();

void init_BSResource_StreamerTraits_MaxKeyValue_HitData_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_HitData_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_HitData_2

// @f4 0x142ab5610
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_HitData_3 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_HitData_3();

void init_BSResource_StreamerTraits_MaxKeyValue_HitData_3()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_HitData_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_HitData_3

// @f4 0x142ab5620
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_HitData_4 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_HitData_4();

void init_BSResource_StreamerTraits_MaxKeyValue_HitData_4()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_HitData_4);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_HitData_4

// @f4 0x142ab5630
namespace ns_init_DEG_15_HitData {
extern float DEG_1_HitData;
extern float DEG_15_HitData;

// Derives one global setting from another at startup.
void init_DEG_15_HitData()
{
    DEG_15_HitData = DEG_1_HitData * 15.0f;
}
}   // namespace ns_init_DEG_15_HitData

// @f4 0x142ab5650
namespace ns_init_DEG_1_HitData {
extern float DEG_TO_RAD_HitData;
extern float DEG_1_HitData;

void init_DEG_1_HitData()
{
    DEG_1_HitData = DEG_TO_RAD_HitData;
}
}   // namespace ns_init_DEG_1_HitData

// @f4 0x142ab5670
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_HitData {
extern unsigned char EmptyIdentifierSC_HitData[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_HitData()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_HitData, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_HitData

// @f4 0x142ab5680
namespace ns_init_bhkConvert_fBS2HkScaleSC_HitData {
extern float fHk2BSScaleSC_HitData;
extern float fBS2HkScaleSC_HitData;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_HitData()
{
    fBS2HkScaleSC_HitData = 1.0f / fHk2BSScaleSC_HitData;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_HitData

// @f4 0x142ab56a0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_HitData {
extern float DEG_15_HitData;
extern float fMaxAngleToConsiderForwardC_HitData;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_HitData()
{
    fMaxAngleToConsiderForwardC_HitData = DEG_15_HitData;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_HitData

// @f4 0x142ab56c0
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_HitData {
extern float DEG_15_HitData;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_HitData;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_HitData()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_HitData = DEG_15_HitData;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_HitData

// @f4 0x142ab56e0
namespace ns_init_Movement_Constants_fSmallAngleS_HitData {
extern float DEG_1_HitData;
extern float fSmallAngleS_HitData;

void init_Movement_Constants_fSmallAngleS_HitData()
{
    fSmallAngleS_HitData = DEG_1_HitData;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_HitData

// @f4 0x142ab5700
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_HitData {
extern float DEG_1_HitData;
extern float fSmallAngleSpeedS_HitData;

void init_Movement_Constants_fSmallAngleSpeedS_HitData()
{
    fSmallAngleSpeedS_HitData = DEG_1_HitData;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_HitData

// @f4 0x142ab5720
namespace ns_init_bhkConvert_vBS2HkScaleSC_HitData {
extern float fBS2HkScaleSC_HitData;
extern float vBS2HkScaleSC_HitData;
extern float vBS2HkScaleSC_m128_f32_1_HitData;
extern float vBS2HkScaleSC_m128_f32_2_HitData;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_HitData()
{
    vBS2HkScaleSC_HitData = fBS2HkScaleSC_HitData;
    vBS2HkScaleSC_m128_f32_1_HitData = fBS2HkScaleSC_HitData;
    vBS2HkScaleSC_m128_f32_2_HitData = fBS2HkScaleSC_HitData;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_HitData

// @f4 0x142ab5750
namespace ns_init_bhkConvert_vHk2BSScaleSC_HitData {
extern float fHk2BSScaleSC_HitData;
extern float vHk2BSScaleSC_HitData;
extern float vHk2BSScaleSC_m128_f32_1_HitData;
extern float vHk2BSScaleSC_m128_f32_2_HitData;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_HitData()
{
    vHk2BSScaleSC_HitData = fHk2BSScaleSC_HitData;
    vHk2BSScaleSC_m128_f32_1_HitData = fHk2BSScaleSC_HitData;
    vHk2BSScaleSC_m128_f32_2_HitData = fHk2BSScaleSC_HitData;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_HitData

// @f4 0x142be8990
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HitData {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_3[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_3;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HitData

// @f4 0x142be89f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_HitData {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_HitData()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_HitData

// @f4 0x142be8a00
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_HitData_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_HitData_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_HitData_2

// @f4 0x142be8a10
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_HitData_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_HitData_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_HitData_3

// @f4 0x142be8a20
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_HitData_4 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_HitData_4()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_HitData_4
