// Functions of game/ai/PlayerCharacter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <cstdint>
#include <stdint.h>
#include "BSSpinLock.h"
#include "TESForm.h"
#include "BSScrapArray.h"
#include <new>
#include "MemoryManager.h"
#include <string.h>
#include "BSTArray_inst.h"
#include "TESObjectREFR.h"

// @f4 0x140ec4310
namespace ns_PerkUtilities_ClearHighlightedObjects {
namespace PerkUtilities {
void ClearHighlightedObjects();
}

struct VatsEffectTarget {
    volatile long refCount;
    ~VatsEffectTarget();
};

struct HighlightEntry {
    uint32_t key;
    uint32_t pad;
    VatsEffectTarget* value;
    void* next;
};

struct VatsEffectControl {
    static void Disable(bool clear);
};

struct MemoryManager {
public:
    void Deallocate(void* memory, bool align);

protected:
    static void UpdateInitState(char* buffer, uint32_t* fence);
    friend void PerkUtilities::ClearHighlightedObjects();
};

extern "C" uint32_t PerkUtilities_HighlightedObjectMap_uiSize;
extern "C" uint32_t PerkUtilities_HighlightedObjectMap_uiFree;
extern "C" uint32_t PerkUtilities_HighlightedObjectMap_uiLastFree;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" float real_3f800000;
extern "C" float ImageSpaceEffectVatsTarget_fBurstAmount;
extern "C" float ImageSpaceEffectVatsTarget_fBrightness;
extern "C" HighlightEntry* PerkUtilities_HighlightedObjectMap_pTable;
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" void BSTScatterTableKernel_NoOpFunctor_PlayerCharacter(const uint32_t* key, VatsEffectTarget* const* value);

namespace PerkUtilities {

// src: PC_PDB_2019 0x140ec4310
void ClearHighlightedObjects()
{
    // Only do work when the table holds targets that have not been processed yet.
    if (PerkUtilities_HighlightedObjectMap_uiSize - PerkUtilities_HighlightedObjectMap_uiFree != 0) {
        ImageSpaceEffectVatsTarget_fBurstAmount = 0.0f;
        ImageSpaceEffectVatsTarget_fBrightness = real_3f800000;
        VatsEffectControl::Disable(true);

        HighlightEntry* entry = PerkUtilities_HighlightedObjectMap_pTable;
        if (entry != 0) {
            uint32_t count = PerkUtilities_HighlightedObjectMap_uiSize;
            if (count != 0) {
                do {
                    --count;
                    if (entry->next != 0) {
                        uint32_t key = entry->key;
                        BSTScatterTableKernel_NoOpFunctor_PlayerCharacter(&key, &entry->value);
                        VatsEffectTarget* target = entry->value;
                        entry->next = 0;
                        // Release the target and free it when the last reference goes away.
                        if (target != 0 && _InterlockedDecrement(&target->refCount) == 0) {
                            target->~VatsEffectTarget();
                            if (MemoryManager_Instance_uiinitFence != 2)
                                MemoryManager::UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
                            MemoryManager_Instance_cbuffer.Deallocate(target, false);
                        }
                    }
                    ++entry;
                } while (count != 0);
            }
        } else {
            PerkUtilities_HighlightedObjectMap_uiSize = 0;
        }

        PerkUtilities_HighlightedObjectMap_uiFree = PerkUtilities_HighlightedObjectMap_uiSize;
        PerkUtilities_HighlightedObjectMap_uiLastFree = PerkUtilities_HighlightedObjectMap_uiSize;
    }
}

} // namespace PerkUtilities
}   // namespace ns_PerkUtilities_ClearHighlightedObjects

// @f4 0x140ec4930
namespace ns_PerkUtilities_RemoveGrenadeTrajectory {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0xb8];
    void* mb8; // +0xb8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void* vf136(int, unsigned char);
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern Object3* PerkUtilities_spGrenadeTrajectoryEffect;
extern int BGSEquipIndex_INVALID;
extern int BSUntypedPointerHandle_21_5_hNull;
extern int PerkUtilities_hGrenadeTrajectory;
extern int PerkUtilities_GrenadeEquipIndex;
extern void* PerkUtilities_pGrenadeProjectile;
void* BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void*, void*);
void* TESObjectCELL_RemoveReference_TESObjectREFR(void*, void*);
void* DeferredDeleter_Add_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5(void*);

void PerkUtilities_RemoveGrenadeTrajectory()
{
    Object* tmp;
    tmp = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&PerkUtilities_hGrenadeTrajectory, &tmp);
    void* value7 = tmp;
    if (tmp != 0)
    {
        Object2* value4 = (Object2*)tmp;
        if (tmp->mb8 != 0)
        {
            void* value2 = tmp;
            TESObjectCELL_RemoveReference_TESObjectREFR(tmp->mb8, tmp);
            value4 = (Object2*)value2;
        }
        value4->vf136(0, 1);
        DeferredDeleter_Add_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5(&PerkUtilities_hGrenadeTrajectory);
        value7 = value4;
    }
    PerkUtilities_hGrenadeTrajectory = BSUntypedPointerHandle_21_5_hNull;
    PerkUtilities_pGrenadeProjectile = 0;
    PerkUtilities_GrenadeEquipIndex = BGSEquipIndex_INVALID;
    Object4* value10 = (Object4*)value7;
    if (PerkUtilities_spGrenadeTrajectoryEffect != 0)
    {
        Object3* value8 = PerkUtilities_spGrenadeTrajectoryEffect;
        PerkUtilities_spGrenadeTrajectoryEffect = 0;
        long count0 = _InterlockedDecrement((long*)&value8->m8);
        if (count0 == 0)
        {
            value8->vf1();
        }
        value10 = (Object4*)tmp;
    }
    int value14 = -1;
    if (value10 != 0)
    {
        Object5* sub = (Object5*)&value10->m20;
        long result6 = _InterlockedDecrement((long*)&sub->m8);
        if (((result6) & 0x3ff) == 0)
        {
            sub->vf1();
        }
        value14 = result6;
    }
}
}   // namespace ns_PerkUtilities_RemoveGrenadeTrajectory

// @f4 0x140ec4d50
namespace ns_ClearAllWaterEffects {
// BSTArrayBase constructor, InitialReserve and destructor (not declared by the shared header yet).
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();

// src: PC_PDB_2019 (BSScrapArrayAllocator)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pScrapHeap(0), pData(0), uiCapacity(0) {}
    void* GetBuffer() const { return pData; }
    void Deallocate() throw();

    void* pScrapHeap;           // 00
    void* pData;                // 08
    unsigned int uiCapacity;    // 10
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() { BSTArrayBase_ctor(this); }
    ~BSTArray()
    {
        if (this->GetBuffer()) {
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    void Reserve(uint32_t auiCount)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        BSTArrayBase_InitialReserve(this, functor, auiCount, sizeof(T));
    }

    T* begin() { T* p = (T*)this->pData; if (!this->size) p = 0; return p; }
    T* end() { return !this->size ? 0 : (T*)this->pData + this->size; }
};

// src: PC_PDB_2019 (BSScrapArray<T>)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

// src: PC_PDB_2019 (Actor, reduced)
class Actor {
public:
    void ClearWaterEffects() throw();
    bool CollectFollowers(BSScrapArray<Actor*>& arFollowers) throw();
};

// The player character singleton.
extern Actor* pPlayer_2;

namespace {

// src: PC_PDB_2019 0x140ec4d50
void ClearAllWaterEffects()
{
    Actor* pPlayer = pPlayer_2;
    if (pPlayer) {
        pPlayer->ClearWaterEffects();
        BSScrapArray<Actor*> followersA;
        followersA.Reserve(5);
        pPlayer_2->CollectFollowers(followersA);
        for (Actor** ppIter = followersA.begin(), **ppEnd = followersA.end(); ppIter != ppEnd; ++ppIter) {
            if (*ppIter)
                (*ppIter)->ClearWaterEffects();
        }
    }
}

}
}   // namespace ns_ClearAllWaterEffects

// @f4 0x140ec4e50
namespace ns_SetZoneAttachDetachTimes {
class BGSEncounterZone;
class Calendar;
class TESObjectCELL;
class TESObjectREFR;
class TESWorldSpace;
void SetZoneAttachDetachTimes_BGSEncounterZone(uint8_t *a1);
class BGSEncounterZone {
public:
    void SetDetachTime(unsigned int);
    void SetAttachTime(unsigned int);
};
class Calendar {
public:
    unsigned int GetHoursPassed() const;
};
class TESObjectCELL {
public:
    BGSEncounterZone * GetEncounterZone();
};
class TESObjectREFR {
public:
    TESWorldSpace * GetWorldSpace() const;
};
class TESWorldSpace {
public:
    BGSEncounterZone * GetEncounterZone() const;
};

extern uint8_t * BSTSingletonSDMBase_pinstanceS_34;
extern uint8_t * pPlayer_2;

inline uint8_t * acc_0xb8_0(uint8_t *r) { return *(uint8_t * *)(r + 0xb8); }

void SetZoneAttachDetachTimes_BGSEncounterZone(uint8_t *a1)
{
    uint32_t v1;
    uint8_t *self;
    uint8_t *v2;

    self = (uint8_t *)0x0;
    if (*(uint8_t **)(pPlayer_2 + 0xb8) != (uint8_t *)0x0) {
        self = ((uint8_t *)(((TESObjectCELL *)(acc_0xb8_0((uint8_t *)(pPlayer_2))))->GetEncounterZone()));
    }
    else {
        v2 = ((uint8_t *)(((TESObjectREFR *)(pPlayer_2))->GetWorldSpace()));
        if (v2 != (uint8_t *)0x0) {
            v2 = ((uint8_t *)(((TESObjectREFR *)(pPlayer_2))->GetWorldSpace()));
            self = ((uint8_t *)(((TESWorldSpace *)(v2))->GetEncounterZone()));
        }
    }
    if (self != a1) {
        v1 = ((Calendar *)(BSTSingletonSDMBase_pinstanceS_34))->GetHoursPassed();
        if (self != (uint8_t *)0x0) {
            ((BGSEncounterZone *)(self))->SetDetachTime(v1);
        }
        if (a1 != (uint8_t *)0x0) {
            ((BGSEncounterZone *)(a1))->SetAttachTime(v1);
        }
    }
    return;
}
}   // namespace ns_SetZoneAttachDetachTimes

// @f4 0x140ec4f10
namespace ns_lambda_247a5d98_operator_call {
// src: PC_PDB_2019 0x140ec4f10 (declaration types; members are read and written at byte offsets)

extern uint64_t pPlayer_2;
uint8_t* ExtraDataList_GetInstanceData(uint8_t*);
uint8_t* ActiveEffect_QEffectSetting(uint8_t*);
void MagicTarget_Dispel_EffectSetting_Actor(uint8_t*, uint8_t*, uint8_t*);

struct Acc48_uint64_t {
    uint8_t pad[0x48];
    uint64_t f;
    uint64_t Get() const { return f; }
};

uint32_t lambda_247a5d98_operator_call(uint8_t* a0, uint8_t* a1)
{
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t t0;
    uint64_t t1;
    uint8_t* r2;
    uint64_t t3;
    uint64_t t4;
    uint64_t t5;
    uint64_t r6;
    uint64_t t7;
    uint64_t t8;
    uint8_t* r9;
        v0 = (*(uint64_t*)(a1) != (uint64_t)0) ? ((const Acc48_uint64_t*)(*(uint64_t*)(a1)))->Get() : (uint64_t)0;
    if ((v0 != (uint64_t)0)) {
        t0 = *(uint64_t*)(a0 + 0x8);
        t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x100);
        r2 = ExtraDataList_GetInstanceData((uint8_t*)t1);
        t3 = *(uint64_t*)(a0);
        t4 = *(uint64_t*)((uint8_t*)(uint8_t*)(v0 + (uint64_t)0x80));
        t5 = *(uint64_t*)((uint8_t*)(uint8_t*)t3);
        r6 = ((uint64_t (*)(uint64_t, uint64_t, uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t4 + 0x8))((v0 + (uint64_t)0x80), t5, r2);
        if (((uint8_t)r6 != (uint8_t)0x0)) {
            t7 = *(uint64_t*)(a1);
            t8 = pPlayer_2;
            r9 = ActiveEffect_QEffectSetting((uint8_t*)t7);
            MagicTarget_Dispel_EffectSetting_Actor((uint8_t*)(t8 + (uint64_t)0x110), r9, 0);
            v1 = t8;
        } else {
            v1 = v0;
        }
        v2 = v1;
    } else {
        v2 = (uint64_t)0;
    }
    return 1;
}
}   // namespace ns_lambda_247a5d98_operator_call

// @f4 0x140ec5090
namespace ns_lambda_22a6eea3_operator_call {
extern "C" int CombatGroup_ForEachMemberT_lambda_620b808c(void* self, void* out, uint32_t flags);
extern "C" void CombatGroup_RemoveTarget_Actor(void* self, void* arg);
extern "C" void* pPlayer_2;

extern "C" int lambda_22a6eea3_operator_call(void* self, void* arg)
{
    void* local;
    if (CombatGroup_ForEachMemberT_lambda_620b808c(arg, &local, 0)) {
        CombatGroup_RemoveTarget_Actor(arg, pPlayer_2);
    }
    return 1;
}
}   // namespace ns_lambda_22a6eea3_operator_call

// @f4 0x140ec50d0
namespace ns_lambda_22a6eea3_helper_func_cdecl {
extern "C" int CombatGroup_ForEachMemberT_lambda_620b808c(void* self, void* out, uint32_t flags);
extern "C" void CombatGroup_RemoveTarget_Actor(void* self, void* arg);
extern "C" void* pPlayer_2;

extern "C" int lambda_22a6eea3_helper_func_cdecl(void* self)
{
    void* local;
    if (CombatGroup_ForEachMemberT_lambda_620b808c(self, &local, 0)) {
        CombatGroup_RemoveTarget_Actor(self, pPlayer_2);
    }
    return 1;
}
}   // namespace ns_lambda_22a6eea3_helper_func_cdecl

// @f4 0x140ec5120
namespace ns_lambda_620b808c_operator_call {
class NegatedCheckSubject;
bool TESObjectREFR_IsCellAttached(NegatedCheckSubject* subject);   // the check

// src: the function's name is not known. Returns 1 when TESObjectREFR_IsCellAttached fails for the second argument, else 0.
uint32_t lambda_620b808c_operator_call(void* owner, NegatedCheckSubject* subject)
{
    return TESObjectREFR_IsCellAttached(subject) ? 0 : 1;
}
}   // namespace ns_lambda_620b808c_operator_call

// @f4 0x140ec5140
namespace ns_lambda_620b808c_helper_func_cdecl {
class NegatedCheckSubject;
bool TESObjectREFR_IsCellAttached(NegatedCheckSubject* subject);   // the check

// src: the function's name is not known. Returns 1 when TESObjectREFR_IsCellAttached fails for the argument, else 0.
uint32_t lambda_620b808c_helper_func_cdecl(NegatedCheckSubject* subject)
{
    return TESObjectREFR_IsCellAttached(subject) ? 0 : 1;
}
}   // namespace ns_lambda_620b808c_helper_func_cdecl

// @f4 0x140ec51e0
namespace ns_lambda_53935fb6_operator_call {
extern "C" {
    void MuzzleFlash_Update(void* param_rcx, float param_xmm1, void* param_r8);
}

int32_t lambda_53935fb6_operator_call(void* param_rcx, void* param_rdx)
{
    void* param_rax = *(void**)param_rcx;
    void* param_r8 = *(void**)((uint8_t*)param_rcx + 8);
    float param_xmm1 = *(float*)param_rax;

    MuzzleFlash_Update(param_rdx, param_xmm1, param_r8);

    return 1;
}
}   // namespace ns_lambda_53935fb6_operator_call

// @f4 0x140ec56a0
namespace ns_lambda_2a26719a_operator_call {
extern unsigned __int64 pPlayer_2;
float TESObjectREFR_GetDistanceSqFromReference(unsigned __int64, unsigned __int64, unsigned int, unsigned int, unsigned char);

unsigned int lambda_2a26719a_operator_call(void*, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	unsigned __int64 v0 = pPlayer_2;
	float r0 = TESObjectREFR_GetDistanceSqFromReference(auiArg1, v0, 0, 0, 1);
	float r1 = TESObjectREFR_GetDistanceSqFromReference(auiArg2, v0, 0, 0, 1);
	return (int)(r0 - r1);
}
}   // namespace ns_lambda_2a26719a_operator_call

// @f4 0x140ec5710
namespace ns_lambda_2a26719a_helper_func_cdecl {
extern "C" float TESObjectREFR_GetDistanceSqFromReference(void* self, void* a, int b, int c, uint8_t d);
extern "C" void* pPlayer_2;

extern "C" int lambda_2a26719a_helper_func_cdecl(void* self, void* arg)
{
    void* g = pPlayer_2;
    float f1 = TESObjectREFR_GetDistanceSqFromReference(self, g, 0, 0, 1);
    float f2 = TESObjectREFR_GetDistanceSqFromReference(arg, g, 0, 0, 1);
    return static_cast<int>(f1 - f2);
}
}   // namespace ns_lambda_2a26719a_helper_func_cdecl

// @f4 0x140ec57b0
namespace ns_lambda_00600dc5_operator_call {
extern "C" {
    void MuzzleFlash_Update(void* param_rcx, float param_xmm1, void* param_r8);
}

int32_t lambda_00600dc5_operator_call(void* param_rcx, void* param_rdx)
{
    void* param_rax = *(void**)param_rcx;
    void* param_r8 = *(void**)((uint8_t*)param_rcx + 8);
    float param_xmm1 = *(float*)param_rax;

    MuzzleFlash_Update(param_rdx, param_xmm1, param_r8);

    return 1;
}
}   // namespace ns_lambda_00600dc5_operator_call

// @f4 0x140ec57e0
namespace ns_SetStartSpellFunctor {
struct Obj;

// Return value of the 0x400 slot.  src: reasoned name
struct A {
    char pad000[4];
    uint32_t flags;     // +4
};

// Return value of the 0x3d0 slot.  src: reasoned name
struct B {
    char pad000[0x170];
    int32_t field170;   // +0x170
};

// Virtual table of the object (slots 0x3d0 and 0x400).  src: reasoned name
struct Vtbl {
    char pad000[0x3d0];
    B* (*slot3d0)(Obj* self);       // +0x3d0
    char pad3d8[0x28];
    A* (*slot400)(Obj* self);       // +0x400
};

struct Obj {
    Vtbl* vtbl;         // +0
};

// Interface method used to read the scalar value.  src: reasoned name
struct SubVtbl {
    char pad000[8];
    float (*get)(void* sub, B* b);  // +8
};

struct Sub {
    SubVtbl* vtbl;      // +0
};

// Global interface object with the sub-object at +0x58.  src: reasoned name
struct Iface {
    char pad000[0x58];
    Sub sub;            // +0x58
};

extern "C" Iface* pPlayer_2;
extern "C" int32_t iPCStartSpellSkillLevel_uValue_str;
extern "C" void Actor_AddSpell(void* iface, Obj* self);

// Tests the flag and distance before reporting the object.  src: reasoned name
int SetStartSpellFunctor(Obj* self)
{
    A* a = self->vtbl->slot400(self);
    if ((a->flags & 0x20000) == 0)
        return 1;

    B* b = self->vtbl->slot3d0(self);
    if (b->field170 == 2) {
        Iface* iface = pPlayer_2;
        Sub* sub = (Sub*)((char*)iface + 0x58);
        float value = sub->vtbl->get(sub, b);
        if ((int)value < iPCStartSpellSkillLevel_uValue_str)
            return 1;
    }

    Actor_AddSpell(pPlayer_2, self);
    return 1;
}
}   // namespace ns_SetStartSpellFunctor

// @f4 0x140ec5860
namespace ns_GetPlayerVoiceNode {
class NiNode;

class NiAVObject {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual NiNode* IsNode(); // 0x20
};

class NiNode : public NiAVObject {
public:
    uint8_t pad08[0x120];
    NiAVObject** children;
    uint16_t pad130;
    uint16_t childCount;
};

static __forceinline NiAVObject* GetFirstChild(NiAVObject* obj) {
    if (!obj) {
        return nullptr;
    }
    NiNode* node = obj->IsNode();
    if (node && node->childCount > 0) {
        return node->children[0];
    }
    return nullptr;
}

extern "C" NiAVObject* GetPlayerVoiceNode(NiAVObject* obj) {
    NiAVObject* first = GetFirstChild(obj);
    return first ? first : obj;
}
}   // namespace ns_GetPlayerVoiceNode

// @f4 0x140ec5aa0
namespace ns_ClearPlayerAudioOverrides {
// src: PC_PDB_2019 0x140ec5aa0

class NiAVObject
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual NiAVObject* GetAudioObject();
};

class BSAudioManager
{
public:
    void UnRegisterObjectOutputOverride(const NiAVObject* apObject);
    void ClearLocationOverride(const NiAVObject* apObject);
};

BSAudioManager* BSAudioManager_QInstance();


namespace {
 NiAVObject* FindAudioObject(NiAVObject* apObject)
{
    NiAVObject* pFound;
    if (apObject == 0)
        return 0;
    pFound = apObject->GetAudioObject();
    if (pFound == 0 || *(unsigned short*)((char*)pFound + 0x132) <= 0)
        return 0;
    return **(NiAVObject***)((char*)pFound + 0x128);
}
} // namespace

void ClearPlayerAudioOverrides(NiAVObject* apFirst, NiAVObject* apThird)
{
    NiAVObject* pFirst = FindAudioObject(apFirst);
    BSAudioManager_QInstance()->UnRegisterObjectOutputOverride(pFirst ? pFirst : apFirst);
    NiAVObject* pThird = FindAudioObject(apThird);
    BSAudioManager_QInstance()->UnRegisterObjectOutputOverride(pThird ? pThird : apThird);
    BSAudioManager_QInstance()->UnRegisterObjectOutputOverride(apFirst);
    BSAudioManager_QInstance()->UnRegisterObjectOutputOverride(apThird);
    NiAVObject* pLast = FindAudioObject(apFirst);
    BSAudioManager_QInstance()->ClearLocationOverride(pLast ? pLast : apFirst);
    BSAudioManager_QInstance()->ClearLocationOverride(apFirst);
}
}   // namespace ns_ClearPlayerAudioOverrides

// @f4 0x140ec5bd0
namespace ns_SwapPlayerFollowObjects {
// The element list a node hands out.
struct ElementList
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    void** items;          // 0x128
    uint16_t unk130;
    uint16_t count;        // 0x132

    // The element at index, or null when index is out of range.
    void* GetAt(uint32_t index) const { return count > index ? items[index] : 0; }
};

struct Node
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual ElementList* unk20();
};

struct Manager;

Manager* BSAudioManager_QInstance();
void BSAudioManager_FollowedObjectSwap(Manager* manager, Node* first, Node* second);

// The first element of the node's list, or null.
static inline Node* FirstElement(Node* node)
{
    if (node != 0)
    {
        ElementList* list = node->unk20();
        if (list != 0)
            return (Node*)list->GetAt(0);
    }
    return 0;
}

// Links the two nodes' first elements (or the nodes themselves when they have none), then the nodes.
void SwapPlayerFollowObjects_NiAVObject_NiAVObject(Node* first, Node* second)
{
    Node* secondInner = FirstElement(second);
    Node* firstInner = FirstElement(first);
    Node* a = secondInner ? secondInner : second;
    Node* b = firstInner ? firstInner : first;
    BSAudioManager_FollowedObjectSwap(BSAudioManager_QInstance(), b, a);
    BSAudioManager_FollowedObjectSwap(BSAudioManager_QInstance(), first, second);
}
}   // namespace ns_SwapPlayerFollowObjects

// @f4 0x140ec5ca0
namespace ns_GetAddonLightHelper {
uint64_t BSVisit_TraverseScenegraphNodes_lambda_72a26a41(uint64_t, uint64_t);

uint64_t GetAddonLightHelper_NiAVObject_TESObjectLIGH(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    uint64_t localState2;
    localState2 = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1) = static_cast<uint64_t>(0);
    localState1.value1 = reinterpret_cast<uintptr_t>(&localState2);
    localState1.value2 = arg1;
    BSVisit_TraverseScenegraphNodes_lambda_72a26a41(arg2, reinterpret_cast<uintptr_t>(&localState1));
    if (arg3 == 0) {
        return arg1;
    }
    const uint64_t value6 = localState2;
    if (value6 == 0) {
        return arg1;
    }
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1);
    if (value7 == 0) {
        return arg1;
    }
    *reinterpret_cast<uint64_t*>(arg3) = value6;
    return arg1;
}
}   // namespace ns_GetAddonLightHelper

// @f4 0x140ec5d30
namespace ns_lambda_72a26a41_operator_call {
// <lambda_72a26a413cb70dcf0f29017c9129f7af>::operator()
// src: PC_PDB_2019 0x140ec5d30
class NiRTTI
{
public:
    const char* pcName;
    const NiRTTI* pBaseRTTI;
};

extern NiRTTI BSValueNode_ms_RTTI; // BSValueNode::ms_RTTI

namespace BSVisit { enum BSVisitControl { kContinue = 0, kStop = 1 }; }

class NiAVObject
{
public:
    virtual void Fn00();
    virtual void Fn01();
    virtual const NiRTTI* GetRTTI() const;
    char pad08[0x13c];
    unsigned int uiValue; // +0x144
};

class NiNode;
template <class T> class NiPointer
{
public:
    NiPointer& operator=(T* p); // NiPointer_NiNode_operator_assign_NiNode
    T* pObject;
};

struct AddonTarget
{
    char pad[0x154];
    unsigned int uiFlags; // +0x154
    bool IsFlag5() const { return (uiFlags >> 5) & 1; }
};

class BGSAddonNode
{
public:
    char pad[0xb8];
    AddonTarget* pTarget; // +0xb8
};

class TESDataHandler
{
public:
    BGSAddonNode* GetAddonNode(unsigned int auiIndex);
};
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_17; // TESDataHandler::pinstanceS

struct Lambda
{
    AddonTarget*& rpTarget;
    NiPointer<NiNode>& rspNode;
    BSVisit::BSVisitControl operator()(NiAVObject* apObject) const;
};

BSVisit::BSVisitControl Lambda::operator()(NiAVObject* apObject) const
{
    if (apObject)
    {
        for (const NiRTTI* rtti = apObject->GetRTTI(); rtti; rtti = rtti->pBaseRTTI)
        {
            if (rtti == &BSValueNode_ms_RTTI)
            {
                BGSAddonNode* addon = BSTSingletonSDMBase_pinstanceS_17->GetAddonNode(apObject->uiValue);
                if (addon)
                {
                    rpTarget = addon->pTarget;
                    if (rpTarget && rpTarget->IsFlag5())
                        rspNode = (NiNode*)apObject;
                }
                break;
            }
        }
    }
    return rpTarget ? BSVisit::kStop : BSVisit::kContinue;
}
}   // namespace ns_lambda_72a26a41_operator_call

// @f4 0x140ec5e40
namespace ns_lambda_f2efa159_operator_call {
struct Vtbl {
    uint8_t unk00[0x470];
    bool (__fastcall* fn470)(void* self);
};

struct Obj {
    void* vtable;
};

struct Arg {
    uint8_t unk00[0x18];
    uint8_t flag18;
};

extern "C" uint32_t lambda_f2efa159_operator_call(Obj* self, Arg* arg, uint8_t* out)
{
    void* inner = *reinterpret_cast<void**>(self);
    Vtbl* vtbl = *reinterpret_cast<Vtbl**>(inner);
    bool r = vtbl->fn470(inner);
    uint32_t expected = r ? 0U : 1U;
    *out = (arg->flag18 != expected) ? 1 : 0;
    return 1;
}
}   // namespace ns_lambda_f2efa159_operator_call

// @f4 0x140ec5eb0
namespace ns_lambda_3ab28a41_operator_call {
struct Object;
struct Type1_18;
struct Type2_10;
struct Type3_8;

struct Object
{
	unsigned __int64 u0;
	Type3_8* p8;
	Type2_10* p10;
	Type1_18* p18;
};

struct Type1_18
{
	unsigned __int64 u0;
};

struct Type2_10
{
	unsigned __int64 u0;
};

struct Type3_8
{
	unsigned __int64 u0;
};

void PlayerCharacter_Generate1stTo3rdBoneMap(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

unsigned int lambda_3ab28a41_operator_call(Object* apThis, unsigned __int64 auiArg1)
{
	PlayerCharacter_Generate1stTo3rdBoneMap(apThis->u0, auiArg1, apThis->p8->u0, apThis->p10->u0, apThis->p18->u0);
	return 1;
}
}   // namespace ns_lambda_3ab28a41_operator_call

// @f4 0x140ec7090
namespace ns_lambda_6dd04e6c_operator_call {
extern "C" uint32_t BGSInventoryItem_SumStackCounts(void* self);

struct lambda_6dd04e6c_operator_call_Inner {
    uint32_t unk00;
};

struct lambda_6dd04e6c_operator_call_Arg1 {
    lambda_6dd04e6c_operator_call_Inner* unk00;
    uint32_t* unk08;
};

struct lambda_6dd04e6c_operator_call_Arg2 {
    uint8_t* unk00;
};

extern "C" int lambda_6dd04e6c_operator_call(lambda_6dd04e6c_operator_call_Arg1* self, lambda_6dd04e6c_operator_call_Arg2* arg)
{
    uint8_t* p = arg->unk00;
    if (p != nullptr) {
        uint32_t value = p[0x1A];
        if (value == self->unk00->unk00) {
            uint32_t* counter = self->unk08;
            uint32_t result = BGSInventoryItem_SumStackCounts(arg);
            *counter += result;
        }
    }
    return 1;
}
}   // namespace ns_lambda_6dd04e6c_operator_call

// @f4 0x140ec7170
namespace ns_lambda_b3adb1ec_operator_call {
void TESObjectCELL_QueueReferences(void*, int);
void TESObjectCELL_QueueGrassData(void*);

int lambda_b3adb1ec_operator_call(void* apArg1, void* apArg2)
{
    TESObjectCELL_QueueReferences(apArg2, 0);
    TESObjectCELL_QueueGrassData(apArg2);
    return 1;
}
}   // namespace ns_lambda_b3adb1ec_operator_call

// @f4 0x140ec71a0
namespace ns_lambda_b3adb1ec_helper_func_cdecl {
// lambda_b3adb1ec_helper_func_cdecl: resets the object's state (with option 0), refreshes it and reports success.

struct ResettableObject
{
    unsigned int lambda_b3adb1ec_helper_func_cdecl();
    void TESObjectCELL_QueueReferences(int a_option);
    void TESObjectCELL_QueueGrassData();
};

unsigned int ResettableObject::lambda_b3adb1ec_helper_func_cdecl()
{
    TESObjectCELL_QueueReferences(0);
    TESObjectCELL_QueueGrassData();
    return 1;
}
}   // namespace ns_lambda_b3adb1ec_helper_func_cdecl

// @f4 0x140ec7280
namespace ns_EnableLightEffects {
// Processes the two byte arguments through a context.  src: traced callee
extern "C" void NiNode_ForEachChild_lambda_81515686(void* self, void* pContext);

// The context holding the two argument addresses.  src: reasoned name
struct ByteContext {
    uint8_t* m_pArg3;   // +0x00
    uint8_t* m_pArg2;   // +0x08
};

// Forwards the two byte arguments to the processor.  src: reasoned name
void EnableLightEffects_NiNode_bool_bool(void* self, uint8_t arg2, uint8_t arg3)
{
    if (!self)
        return;

    ByteContext context;
    context.m_pArg3 = &arg3;
    context.m_pArg2 = &arg2;

    NiNode_ForEachChild_lambda_81515686(self, &context);
}
}   // namespace ns_EnableLightEffects

// @f4 0x140ec7530
namespace ns_lambda_06eeb997_operator_call {
class lambda_06eeb997_operator_call_Target
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();    virtual void SetEnabled(bool enabled); // 0x168
};

// Reasoned: functor; enables the target when the setting is clear; continues.
struct lambda_06eeb997_operator_call_Functor
{
    int32_t lambda_06eeb997_operator_call(lambda_06eeb997_operator_call_Target* target);
    const bool* disabled; // 0x00
};

int32_t lambda_06eeb997_operator_call_Functor::lambda_06eeb997_operator_call(lambda_06eeb997_operator_call_Target* target)
{
    target->SetEnabled(*disabled == 0);
    return 0;
}
}   // namespace ns_lambda_06eeb997_operator_call

// @f4 0x140ec76a0
namespace ns_PerkUtilities_GatherHighlightObjects {
// addr: 0x140ec76a0
// src: public symbol PC_PDB_2019 0x140ec76a0
// PerkUtilities::GatherHighlightObjects(arHighlightObjectArena)

struct Actor;
struct TESObjectREFR;
struct BSTObjectArenaScrapAlloc;

template <class T, class Alloc, uint32_t N>
struct BSTObjectArena
{
};

typedef BSTObjectArena<TESObjectREFR*, BSTObjectArenaScrapAlloc, 32> HighlightArena;

// BGSEntryPoint::HandleEntryPoint
void BGSEntryPoint_HandleEntryPoint(uint32_t entryPoint, Actor* actor, float* outValue) throw();

struct BSReadWriteLock
{
    void BSReadWriteLock_LockForRead() throw();   // LockForRead
    void BSReadWriteLock_UnlockRead() throw();   // UnlockRead
    uint32_t data[4];
};

struct BSAutoReadLock
{
    explicit BSAutoReadLock(BSReadWriteLock* l) throw() : lock(l) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoReadLock() throw() { if (lock) lock->BSReadWriteLock_UnlockRead(); }
    BSReadWriteLock* lock;
};

struct GatherFunctor
{
    float* pDistance;
    HighlightArena* pArena;
};

struct GatherFunctorRef
{
    GatherFunctor* pFunctor;
};

struct HighlightMapA
{
    char pad[0x98];
};

struct HighlightMapB
{
    char pad[0x98];
};

void BSTScatterTableBase_ForEachImpl_lambda_e15454ee(HighlightMapA* map, GatherFunctorRef* functor) throw();
void BSTScatterTableBase_ForEachImpl_lambda_8e9c9783(HighlightMapB* map, GatherFunctorRef* functor) throw();

struct LockedMapA
{
    BSReadWriteLock lock;
    HighlightMapA map;

    void ForEach(GatherFunctor& f)
    {
        BSAutoReadLock guard(&lock);
        GatherFunctorRef ref = { &f };
        BSTScatterTableBase_ForEachImpl_lambda_e15454ee(&map, &ref);
    }
};

struct LockedMapB
{
    BSReadWriteLock lock;
    HighlightMapB map;

    void ForEach(GatherFunctor& f)
    {
        BSAutoReadLock guard(&lock);
        GatherFunctorRef ref = { &f };
        BSTScatterTableBase_ForEachImpl_lambda_8e9c9783(&map, &ref);
    }
};

struct HighlightManager
{
    LockedMapA mapA;
    LockedMapB mapB;
};

struct BSTHashMapBase
{
    uint32_t pad00;
    uint32_t pad04;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad14;
    void* sentinel;
    void* pad20;
    void* entries;
    uint32_t size() const { return capacity - freeCount; }
};

struct PlayerCharacterGlobals
{
    char pad00[0x180];
    BSTHashMapBase map;
};

extern Actor* pPlayer_2;
extern PlayerCharacterGlobals* BSTSingletonSDMBase_pinstanceS_121;
extern HighlightManager* pLoadedReferenceCollection;

struct PerkUtilities_140ec76a0
{
    static void PerkUtilities_GatherHighlightObjects(HighlightArena& arHighlightObjectArena);   // GatherHighlightObjects
};

void PerkUtilities_140ec76a0::PerkUtilities_GatherHighlightObjects(HighlightArena& arHighlightObjectArena)
{
    float fcomponentRadarDistance = 0.0f;
    BGSEntryPoint_HandleEntryPoint(0x84, pPlayer_2, &fcomponentRadarDistance);
    if (fcomponentRadarDistance > 0.0f && BSTSingletonSDMBase_pinstanceS_121->map.size() != 0)
    {
        {
            GatherFunctor f = { &fcomponentRadarDistance, &arHighlightObjectArena };
            pLoadedReferenceCollection->mapA.ForEach(f);
        }
        {
            GatherFunctor f = { &fcomponentRadarDistance, &arHighlightObjectArena };
            pLoadedReferenceCollection->mapB.ForEach(f);
        }
    }
}
}   // namespace ns_PerkUtilities_GatherHighlightObjects

// @f4 0x140ec77c0
namespace ns_lambda_e51f56fd_operator_call {
// The object whose value is looked up.  src: reasoned name
struct LookupSource {
    float* value;  // +0x00
    void* table;   // +0x08
};

// The object the slot receives.  src: reasoned name
struct TargetObject {
    char pad00[0xE0];
    void* fieldE0;  // +0xE0
};

// The global registration context.  src: reasoned name
extern "C" void* BSTSingletonSDMBase_pinstanceS_121;

// Whether the reference passes the value test.  src: reasoned name
extern "C" bool PerkUtilities_CheckComponentRadarDistance(TargetObject* target, float value);

// Whether the object is registered in the context.  src: reasoned name
extern "C" bool FavoritesManager_DoesItemProvideComponentForFavoritedItem(void* context, void* object);

// Returns the slot owned by the table entry.  src: reasoned name
extern "C" void** BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_Workshop(void* table);

// Stores the reference in the slot its value selects.  src: reasoned name
int32_t lambda_e51f56fd_operator_call(LookupSource* self, TargetObject* target)
{
    float value = *self->value;

    if (PerkUtilities_CheckComponentRadarDistance(target, value))
    {
        if (FavoritesManager_DoesItemProvideComponentForFavoritedItem(BSTSingletonSDMBase_pinstanceS_121, target->fieldE0))
        {
            void** slot = BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_Workshop(self->table);
            if (slot != NULL)
                *slot = target;
        }
    }

    return true;
}
}   // namespace ns_lambda_e51f56fd_operator_call

// @f4 0x140ec7850
namespace ns_lambda_b9221fcd_operator_call {
struct Source
{
    float* values;
    void* unk08;
};

struct Node
{
    uint8_t unk00[0x58];
    void* unk58;
    uint8_t unk60[0x18];
    void* unk78;
    uint8_t unk80[0x78];
    void* unkF8;
};

struct Object
{
    void* first;
    void* second;
};

extern "C" bool PerkUtilities_CheckComponentRadarDistance(void* object, float value);
extern "C" void BSReadWriteLock_LockForRead(void* array);
extern "C" void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_f1ce30c4(void* target, Object* pair);
extern "C" void BSReadWriteLock_UnlockRead(void* array);
extern "C" void* TESObjectREFR_HasContainer(void* object);
extern "C" void* BGSInventoryItem_GetScratchItem();
extern "C" void TESContainer_ForEachContainerObject_lambda_1027b657(void* object, void** args);

int lambda_b9221fcd_operator_call(Source* source, Node* node)
{
    if (PerkUtilities_CheckComponentRadarDistance(node, source->values[0]))
    {
        Object pair;
        pair.first = source->unk08;
        pair.second = node;

        void* existing = node->unkF8;
        if (existing != 0)
        {
            void* array = (char*)existing + 0x78;
            BSReadWriteLock_LockForRead(array);
            BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_f1ce30c4((char*)existing + 0x58, &pair);
            if (array != 0)
                BSReadWriteLock_UnlockRead(array);
            return 1;
        }

        void* created = TESObjectREFR_HasContainer(node);
        if (created != 0)
        {
            void* value = BGSInventoryItem_GetScratchItem();
            void* args[2];
            args[0] = value;
            args[1] = &pair;
            TESContainer_ForEachContainerObject_lambda_1027b657(created, args);
        }
    }
    return 1;
}
}   // namespace ns_lambda_b9221fcd_operator_call

// @f4 0x140ec7930
namespace ns_lambda_f1ce30c4_operator_call {
extern "C" {
bool FavoritesManager_DoesItemProvideComponentForFavoritedItem(void* a1, void* a2);
void* BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_Workshop(void* a1);
}

extern void* BSTSingletonSDMBase_pinstanceS_121;

struct Holder {
    void* field0;
    void* field8;
};

int lambda_f1ce30c4_operator_call(Holder* a1, void** a2) {
    if (FavoritesManager_DoesItemProvideComponentForFavoritedItem(BSTSingletonSDMBase_pinstanceS_121, *a2)) {
        void* value = a1->field8;
        void* p = BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_Workshop(a1->field0);
        if (p)
            *(void**)p = value;
        return 0;
    }
    return 1;
}
}   // namespace ns_lambda_f1ce30c4_operator_call

// @f4 0x140ec79f0
namespace ns_PerkUtilities_CanHighlightObjects {
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_26;
unsigned __int64 InterfaceStrings_QVATSMenu();
unsigned char UI_GetMenuOpen_BSFixedString(unsigned __int64, unsigned __int64);
unsigned __int64 InterfaceStrings_QExamineMenu();
unsigned __int64 InterfaceStrings_QCookingMenu();
unsigned __int64 InterfaceStrings_QPowerArmorModMenu();
unsigned char Workshop_QEnabled();

unsigned char PerkUtilities_CanHighlightObjects()
{
	unsigned __int64 v0 = BSTSingletonSDMBase_pinstanceS_26;
	unsigned __int64 r0 = InterfaceStrings_QVATSMenu();
	unsigned char r1 = UI_GetMenuOpen_BSFixedString(v0, r0);
	if (!(unsigned char)r1)
	{
	unsigned __int64 v1 = BSTSingletonSDMBase_pinstanceS_26;
	unsigned __int64 r2 = InterfaceStrings_QExamineMenu();
	unsigned char r3 = UI_GetMenuOpen_BSFixedString(v1, r2);
	if (!(unsigned char)r3)
	{
	unsigned __int64 v2 = BSTSingletonSDMBase_pinstanceS_26;
	unsigned __int64 r4 = InterfaceStrings_QCookingMenu();
	unsigned char r5 = UI_GetMenuOpen_BSFixedString(v2, r4);
	if (!(unsigned char)r5)
	{
	unsigned __int64 v3 = BSTSingletonSDMBase_pinstanceS_26;
	unsigned __int64 r6 = InterfaceStrings_QPowerArmorModMenu();
	unsigned char r7 = UI_GetMenuOpen_BSFixedString(v3, r6);
	if (!(unsigned char)r7)
	{
	unsigned char r8 = Workshop_QEnabled();
	if (!(unsigned char)r8)
	{
	return 1;
	}
	}
	}
	}
	}
	return 0;
}
}   // namespace ns_PerkUtilities_CanHighlightObjects

// @f4 0x140ec7a90
namespace ns_lambda_be787e3e_operator_call {
void VatsEffectControl_AddTarget(void*, void*, void*);

int lambda_be787e3e_operator_call(void* apArg1, void* apArg2, void* apArg3)
{
    VatsEffectControl_AddTarget(apArg3, apArg2, apArg3);
    return 1;
}
}   // namespace ns_lambda_be787e3e_operator_call

// @f4 0x140ec7ab0
namespace ns_lambda_be787e3e_helper_func_cdecl {
void VatsEffectControl_AddTarget(void*, void*);

int lambda_be787e3e_helper_func_cdecl(void* apArg1, void* apArg2)
{
    VatsEffectControl_AddTarget(apArg2, apArg2);
    return 1;
}
}   // namespace ns_lambda_be787e3e_helper_func_cdecl

// @f4 0x140ec7ae0
namespace ns_lambda_2dc2248e_operator_call {
extern uint8_t PerkUtilities_HighlightedObjectMap_at_8[];
extern uint64_t PerkUtilities_HighlightedObjectMap_pTable;
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint64_t, uint32_t, uint64_t);
void BSTScatterTableKernel_ConditionalRemoveAt_PlayerCharacter_3(uint64_t, uint64_t, uint32_t, uint64_t, uint64_t);
void VatsEffectControl_RemoveTarget(uint64_t);

uint64_t lambda_2dc2248e_operator_call(uint64_t argument1,uint32_t *argument2,uint64_t argument3)

{
  uint8_t auStackX_20 [8];
  uint32_t value1 [4];

  BSCRC32_GenerateCRC_u_int_u_int_u_int((uint64_t)(value1),(uint32_t)(*argument2),(uint64_t)(0));
  BSTScatterTableKernel_ConditionalRemoveAt_PlayerCharacter_3((uint64_t)(reinterpret_cast<uintptr_t>(PerkUtilities_HighlightedObjectMap_at_8)),(uint64_t)(PerkUtilities_HighlightedObjectMap_pTable),(uint32_t)(value1[0]),(uint64_t)(argument2),(uint64_t)(auStackX_20));
  VatsEffectControl_RemoveTarget((uint64_t)(argument3));
  return 1;
}
}   // namespace ns_lambda_2dc2248e_operator_call

// @f4 0x140ec7b50
namespace ns_lambda_2dc2248e_helper_func_cdecl {
// lambda_2dc2248e_helper_func_cdecl (Game/AI/PlayerCharacter.cpp): drops a VATS effect target: takes its reference handle out of the
// handle -> target map at PerkUtilities_HighlightedObjectMap_at_8, then removes the target from VatsEffectControl. Returns true so a
// for-each over targets carries on.
// src: PC_PDB_2019 0x140ec7b50

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR>, reduced)
class ObjectRefHandle
{
public:
    unsigned int uiHandle;
};

// src: PC_PDB_2019 (BSCRC32)
namespace BSCRC32
{
    void GenerateCRC(unsigned int& result, unsigned int data, unsigned int seed);
}

class VatsEffectTarget;

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount, the default reference policy)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PC_PDB_2019 (BSTSmartPointer<T, RefManager>, reduced)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pObject;
};

// src: PC_PDB_2019 (VatsEffectControl::RemoveTarget)
class VatsEffectControl
{
public:
    static void RemoveTarget(const BSTSmartPointer<VatsEffectTarget>& aspTarget);
};

// src: PC_PDB_2019 (BSTHashMap<ObjectRefHandle, BSTSmartPointer<VatsEffectTarget>>, reduced to its erase)
struct VatsTargetMap
{
    struct AlwaysMatchFunctor
    {
    };

    // src: PC_PDB_2019 (BSTScatterTableKernel<...>::ConditionalRemoveAt<AlwaysMatchFunctor>)
    bool BSTScatterTableKernel_ConditionalRemoveAt_PlayerCharacter_3_(void* apEntries, unsigned int auiHash, const ObjectRefHandle& akKey,
                                           const AlwaysMatchFunctor& akFunctor);

    bool erase(ObjectRefHandle akKey)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, akKey.uiHandle, 0);
        AlwaysMatchFunctor functor;
        return BSTScatterTableKernel_ConditionalRemoveAt_PlayerCharacter_3_(pEntries, hash, akKey, functor);
    }

    char unk00[0x20];
    void* pEntries;   // 20
};

extern VatsTargetMap PerkUtilities_HighlightedObjectMap_at_8;

// src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1
    };
}

// a lambda of PlayerCharacter.cpp (<helper_func_cdecl>), written as a free function
BSContainer::ForEachResult lambda_2dc2248e_helper_func_cdecl(const ObjectRefHandle& ahRef, const BSTSmartPointer<VatsEffectTarget>& aspTarget)
{
    PerkUtilities_HighlightedObjectMap_at_8.erase(ahRef);
    VatsEffectControl::RemoveTarget(aspTarget);
    return BSContainer::Continue;
}
}   // namespace ns_lambda_2dc2248e_helper_func_cdecl

// @f4 0x140ec7d10
namespace ns_PerkUtilities_CanShowTrajectory {
class BSFixedString;

namespace InterfaceStrings
{
    // src: PC_PDB_2019 0x14204ab90
    const BSFixedString& QContainerMenu();
    // src: PC_PDB_2019 0x14204abf0
    const BSFixedString& QCookingMenu();
    // src: PC_PDB_2019 0x14204ac50
    const BSFixedString& QCraftingMenu();
    // src: PC_PDB_2019 0x14204beb0
    const BSFixedString& QPowerArmorModMenu();
    // src: PC_PDB_2019 0x14204c870
    const BSFixedString& QVATSMenu();
}

class UI // src: RTTI
{
public:
    // src: PC_PDB_2019 0x142042160
    bool GetMenuOpen(const BSFixedString& menuName);
};

namespace Workshop
{
    // src: PC_PDB_2019 0x1401ef270
    bool QEnabled();
}

struct MenuModeState // src: reasoned from the menu mode checks
{
    // Only the menu mode flag is known here.
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    bool inMenuMode;
};

class ActorState // src: RTTI
{
public:
    // Other virtual functions precede and separate these movement queries.
    virtual void UnidentifiedSlot0();
    virtual void UnidentifiedSlot1();
    virtual void UnidentifiedSlot2();
    virtual void UnidentifiedSlot3();
    virtual void UnidentifiedSlot4();
    virtual void UnidentifiedSlot5();
    virtual void UnidentifiedSlot6();
    virtual void UnidentifiedSlot7();
    virtual void UnidentifiedSlot8();
    virtual void UnidentifiedSlot9();
    virtual void UnidentifiedSlot10();
    virtual void UnidentifiedSlot11();
    virtual void UnidentifiedSlot12();
    virtual void UnidentifiedSlot13();
    virtual void UnidentifiedSlot14();
    virtual void UnidentifiedSlot15();
    virtual void UnidentifiedSlot16();
    virtual void UnidentifiedSlot17();
    virtual void UnidentifiedSlot18();
    virtual void UnidentifiedSlot19();
    virtual void UnidentifiedSlot20();
    virtual void UnidentifiedSlot21();
    virtual void UnidentifiedSlot22();
    virtual void UnidentifiedSlot23();
    virtual void UnidentifiedSlot24();
    virtual void UnidentifiedSlot25();
    virtual void UnidentifiedSlot26();
    virtual void UnidentifiedSlot27();
    virtual void UnidentifiedSlot28();
    virtual void UnidentifiedSlot29();
    virtual void UnidentifiedSlot30();
    virtual bool IsSprinting() const; // src: reasoned from the movement checks
    virtual void UnidentifiedSlot32();
    virtual void UnidentifiedSlot33();
    virtual void UnidentifiedSlot34();
    virtual void UnidentifiedSlot35();
    virtual int GetFlyState() const; // src: reasoned from the movement checks

    bool IsSwimming() const // src: reasoned from the move mode bit
    {
        const unsigned short swimming = 0x400;
        return DoGetMoveModeBits(swimming);
    }

protected:
    // src: PC_PDB_2019 0x140e23070
    bool DoGetMoveModeBits(unsigned short moveModeBits) const;
};

class Actor // src: RTTI
{
public:
    // src: PC_PDB_2019 0x140e00c10
    bool IsMeleeAttacking() const;
    // src: PC_PDB_2019 0x140d72930
    bool IsJumping();

    // Only the ActorState subobject is modeled here.
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    ActorState actorState;
};

extern MenuModeState* appMain_2;
extern UI* BSTSingletonSDMBase_pinstanceS_26; // src: PC_PDB_2019 pinstanceS
extern Actor* pPlayer_2;
extern bool bwasInMenuModeS_PlayerCharacter; // src: PC_PDB_2019 bwasInMenuModeS

namespace
{
    // src: reasoned from the repeated menu queries
    bool IsMenuOpen(const BSFixedString& (*getMenuName)())
    {
        UI* const ui = BSTSingletonSDMBase_pinstanceS_26;
        const BSFixedString& menuName = getMenuName();
        return ui->GetMenuOpen(menuName);
    }
}

namespace PerkUtilities
{
    // src: PC_PDB_2019 0x140ec7d10
    bool CanShowTrajectory()
    {
        const bool inMenuMode = appMain_2->inMenuMode
            || IsMenuOpen(InterfaceStrings::QContainerMenu)
            || IsMenuOpen(InterfaceStrings::QCookingMenu)
            || IsMenuOpen(InterfaceStrings::QCraftingMenu)
            || IsMenuOpen(InterfaceStrings::QPowerArmorModMenu)
            || IsMenuOpen(InterfaceStrings::QVATSMenu);

        const bool canShow = !pPlayer_2->actorState.IsSprinting()
            && !pPlayer_2->IsMeleeAttacking()
            && !pPlayer_2->IsJumping()
            && !pPlayer_2->actorState.IsSwimming()
            && pPlayer_2->actorState.GetFlyState() == 0
            && !inMenuMode
            && bwasInMenuModeS_PlayerCharacter == inMenuMode
            && !Workshop::QEnabled();

        bwasInMenuModeS_PlayerCharacter = inMenuMode;
        return canShow;
    }
}
}   // namespace ns_PerkUtilities_CanShowTrajectory

// @f4 0x140ec8730
namespace ns_SpellExpiredFeedback_Process {
extern uint8_t SpellExpiredFeedback_RWLock[];   // handled first and last
extern uint8_t SpellExpiredFeedback_DataA[];   // the list taken from

void BSReadWriteLock_LockForWrite(void* value);                              // the first step
void BSTArray_ConditionalRemove_lambda_ea09930a_bool(void* list, void** removed, void* extra);  // takes from the list
void BSReadWriteLock_UnlockWrite(void* value);                              // the last step

// src: the function's name is not known. Runs BSReadWriteLock_LockForWrite on SpellExpiredFeedback_RWLock, takes from the SpellExpiredFeedback_DataA list into a local, then
// runs BSReadWriteLock_UnlockWrite on SpellExpiredFeedback_RWLock.
void SpellExpiredFeedback_Process()
{
    BSReadWriteLock_LockForWrite(SpellExpiredFeedback_RWLock);
    {
        void* removed;
        BSTArray_ConditionalRemove_lambda_ea09930a_bool(SpellExpiredFeedback_DataA, &removed, 0);
    }
    BSReadWriteLock_UnlockWrite(SpellExpiredFeedback_RWLock);
}
}   // namespace ns_SpellExpiredFeedback_Process

// @f4 0x140ec8770
namespace ns_lambda_ea09930a_operator_call {
// src: PC_PDB_2019 0x140ec8770

class MemoryManager;
class PlayerCharacter;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
extern const char* sMiscUnknownEffect_uValue_str;
extern const char* sChemsWornOff_uValue_str;
extern const char string_2[];
extern PlayerCharacter* pPlayer_2;

class MagicItem;

class TESFullName
{
public:
    static const char* GetFullName(TESForm const* apForm);
};

class MagicItem : public TESForm
{
};

class MagicTarget
{
public:
    bool IsSpellTarget(MagicItem* apItem);
};

class MemoryManager
{
public:
    void Deallocate(void* apData, bool abFree);

protected:
    static void UpdateInitState(char* apState, unsigned int* apValue);
};

struct StringBufferReleaser : public MemoryManager
{
    static void Release(char* apData)
    {
        if (apData)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);

            MemoryManager_Instance_cbuffer.Deallocate(apData, false);
        }
    }
};

class BSString
{
public:
    BSString() : m_data(nullptr), m_size(0), m_capacity(0) {}

    char* m_data;
    unsigned short m_size;
    unsigned short m_capacity;
};

class PlayerCharacter
{
public:
    unsigned char m_reserved[0x110];
    MagicTarget m_magicTarget;
};

int FormatBSString(BSString* apString, const char* apFormat, ...);

namespace UIUtils
{
    void PlayMenuSound(const char* apSound);
}

namespace SendHUDMessage
{
    void ShowHUDMessage(const char* apText, const char* apSound, bool abFlag, bool abPriority);
}


class WornOffChemNotifier
{
public:
    int operator()(MagicItem* apItem, bool* apOut) const;
};

int WornOffChemNotifier::operator()(MagicItem* apItem, bool* apOut) const
{
    if (!pPlayer_2->m_magicTarget.IsSpellTarget(apItem))
    {
        UIUtils::PlayMenuSound("UIHealthChemsWearOff");

        BSString message;

        const char* pName = TESFullName::GetFullName(apItem);
        if (!pName || !*pName)
            pName = sMiscUnknownEffect_uValue_str;

        FormatBSString(&message, sChemsWornOff_uValue_str, pName);

        char* pText = message.m_data;
        SendHUDMessage::ShowHUDMessage(pText ? pText : string_2, nullptr, true, true);

        *apOut = true;

        StringBufferReleaser::Release(pText);
    }

    return 1;
}
}   // namespace ns_lambda_ea09930a_operator_call

// @f4 0x140ec8890
namespace ns_lambda_cbfdd822_operator_call {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_cbfdd822_operator_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation((char*)BSTSingletonSDMBase_pinstanceS_2 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_lambda_cbfdd822_operator_call

// @f4 0x140ec8910
namespace ns_lambda_c8a37555_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_c8a37555_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(BSTSingletonSDMBase_pinstanceS + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_c8a37555_operator_call

// @f4 0x140ec8990
namespace ns_lambda_9e2a24c8_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_9e2a24c8_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_9e2a24c8_operator_call

// @f4 0x140ec8a10
namespace ns_lambda_7726eda2_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_23;
void BSResource_Streamer_RescheduleEntry_TES_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_7726eda2_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_TES_2(BSTSingletonSDMBase_pinstanceS_23 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_7726eda2_operator_call

// @f4 0x140ec8a90
namespace ns_lambda_e440df91_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_16;
void BSResource_Streamer_RescheduleEntry_TES(void* apList, void* apObject, unsigned int auiValue);

bool lambda_e440df91_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_TES(BSTSingletonSDMBase_pinstanceS_16 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_e440df91_operator_call

// @f4 0x140ec8b20
namespace ns_lambda_a65e0e57_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_a65e0e57_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_a65e0e57_operator_call

// @f4 0x140ec8b40
namespace ns_lambda_a65e0e57_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool lambda_a65e0e57_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, apArg);
	return true;
}
}   // namespace ns_lambda_a65e0e57_helper_func_cdecl

// @f4 0x140ec8b90
namespace ns_lambda_bd1639cd_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_bd1639cd_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_bd1639cd_operator_call

// @f4 0x140ec8be0
namespace ns_lambda_bd1639cd_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_bd1639cd_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_bd1639cd_helper_func_cdecl

// @f4 0x140ec8c60
namespace ns_lambda_4310a0a2_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4310a0a2_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_4310a0a2_operator_call

// @f4 0x140ec8cb0
namespace ns_lambda_4310a0a2_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4310a0a2_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_4310a0a2_helper_func_cdecl

// @f4 0x140ec8d10
namespace ns_lambda_0556d7b9_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_23;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool lambda_0556d7b9_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_23, handle);
    return true;
}
}   // namespace ns_lambda_0556d7b9_operator_call

// @f4 0x140ec8d30
namespace ns_lambda_0556d7b9_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_23;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool lambda_0556d7b9_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_23, apArg);
	return true;
}
}   // namespace ns_lambda_0556d7b9_helper_func_cdecl

// @f4 0x140ec8d60
namespace ns_lambda_f598849e_operator_call {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_16;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool lambda_f598849e_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_16, handle);
    return true;
}
}   // namespace ns_lambda_f598849e_operator_call

// @f4 0x140ec8d80
namespace ns_lambda_f598849e_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_16;
void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* apManager, void* apArg);

bool lambda_f598849e_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_16, apArg);
	return true;
}
}   // namespace ns_lambda_f598849e_helper_func_cdecl

// @f4 0x140ec8e10
namespace ns_lambda_af2fce2c_operator_call {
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
int lambda_af2fce2c_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, slot);
    return 1;
}
}   // namespace ns_lambda_af2fce2c_operator_call

// @f4 0x140ec8e50
namespace ns_lambda_1a2c2fe9_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int lambda_1a2c2fe9_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}
}   // namespace ns_lambda_1a2c2fe9_operator_call

// @f4 0x140ec8f60
namespace ns_lambda_12f48140_operator_call {
// src: reasoned layout from this function: the functor's arguments (a float by address, then a pointer)
struct FloatTargetArguments {
    const float* value;   // 00
    void* other;          // 08
};

// src: reasoned layout from this function: the functor (its arguments first)
struct FloatTargetFunctor {
    FloatTargetArguments* arguments;   // 00
};

// src: reasoned layout from this function: the holder (the target at +0x28)
struct FloatTargetHolder {
    uint8_t unk00[0x28];
    void* target;   // 28
};

// src: reasoned layout from this function: the second argument (the holder at +0x20)
struct FloatTargetEvent {
    uint8_t unk00[0x20];
    FloatTargetHolder* holder;   // 20
};

void MuzzleFlash_Update(void* target, float value, void* other);   // the handling

// src: the function's name is not known. Passes the functor's float and pointer to MuzzleFlash_Update for the event's target
// when there is one; returns 1.
uint32_t lambda_12f48140_operator_call(FloatTargetFunctor* functor, FloatTargetEvent* event)
{
    void* target = event->holder->target;
    if (target) {
        FloatTargetArguments* arguments = functor->arguments;
        MuzzleFlash_Update(target, *arguments->value, arguments->other);
    }
    return 1;
}
}   // namespace ns_lambda_12f48140_operator_call

// @f4 0x140ec8fb0
namespace ns_lambda_2e48f3f6_operator_call {
// src: reasoned layout from this function: the functor's arguments (a float by address, then a pointer)
struct FloatTargetArguments {
    const float* value;   // 00
    void* other;          // 08
};

// src: reasoned layout from this function: the functor (its arguments first)
struct FloatTargetFunctor {
    FloatTargetArguments* arguments;   // 00
};

// src: reasoned layout from this function: the holder (the target at +0x28)
struct FloatTargetHolder {
    uint8_t unk00[0x28];
    void* target;   // 28
};

// src: reasoned layout from this function: the second argument (the holder at +0x20)
struct FloatTargetEvent {
    uint8_t unk00[0x20];
    FloatTargetHolder* holder;   // 20
};

void MuzzleFlash_Update(void* target, float value, void* other);   // the handling

// src: the function's name is not known. Passes the functor's float and pointer to MuzzleFlash_Update for the event's target
// when there is one; returns 1.
uint32_t lambda_2e48f3f6_operator_call(FloatTargetFunctor* functor, FloatTargetEvent* event)
{
    void* target = event->holder->target;
    if (target) {
        FloatTargetArguments* arguments = functor->arguments;
        MuzzleFlash_Update(target, *arguments->value, arguments->other);
    }
    return 1;
}
}   // namespace ns_lambda_2e48f3f6_operator_call

// @f4 0x140ec9210
namespace ns_lambda_1a84d0e7_operator_call {
uint64_t BGSInventoryItem_SumStackCounts(uint64_t);

uint32_t lambda_1a84d0e7_operator_call(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint64_t value111 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint64_t value141 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
        const uint32_t value181 = *reinterpret_cast<const uint32_t*>(arg2);
        *reinterpret_cast<uint64_t*>(value111) = value141;
        const uint64_t value241 = *reinterpret_cast<const uint64_t*>(value111 + 0x8);
        if (!(value241 == 0)) {
            *reinterpret_cast<uint32_t*>(value241 + 0x20) = (value181 < 1) ? 1 : value181;
        }
        const uint64_t value541 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint64_t value571 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        const uint64_t value611 = *reinterpret_cast<const uint64_t*>(value541);
        if (!(value611 == 0)) {
            const uint64_t value691 = *reinterpret_cast<const uint64_t*>(value571);
            const uint8_t value721 = *reinterpret_cast<const uint8_t*>(value611 + 0x1a);
            const uint32_t value771 = *reinterpret_cast<const uint32_t*>(value691);
            if (!(static_cast<uint32_t>(value721) != value771)) {
                const uint64_t value821 = *reinterpret_cast<const uint64_t*>(value571 + 0x8);
                const uint64_t callResult891 = BGSInventoryItem_SumStackCounts(value541);
                *reinterpret_cast<uint32_t*>(value821) = (*reinterpret_cast<const uint32_t*>(value821) + static_cast<uint32_t>(callResult891));
            }
        }
    }
    return 1;
}
}   // namespace ns_lambda_1a84d0e7_operator_call

// @f4 0x140ec9310
namespace ns_lambda_e15454ee_operator_call {
struct HandleRefObject
{
    virtual void Unknown00();
    virtual void DeleteThis();
    volatile long refCount;
};

struct Reference
{
    char pad000[0x20];
    HandleRefObject handleRef;   // 0x20
    char pad030[0xe0 - 0x30];
    void* field_e0;
};

struct Target
{
    void* slot;     // 0
    void* sink;     // 8
};

struct Ctx
{
    float* value;
    void* sink;
};

struct Visitor
{
    Ctx* ctx;

    int lambda_e15454ee_operator_call(void* unused, const uint32_t* handle);
};

void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(const uint32_t* handle, Reference** reference);
bool PerkUtilities_CheckComponentRadarDistance(Reference* ref, float value);
bool FavoritesManager_DoesItemProvideComponentForFavoritedItem(void* a, void* b);
Reference** BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_Workshop(void* sink);
extern void* BSTSingletonSDMBase_pinstanceS_121;

int Visitor::lambda_e15454ee_operator_call(void* unused, const uint32_t* handle)
{
    Reference* found = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(handle, &found);
    Reference* reference = found;
    if (reference)
    {
        Ctx* c = ctx;
        if (PerkUtilities_CheckComponentRadarDistance(reference, *c->value) && FavoritesManager_DoesItemProvideComponentForFavoritedItem(BSTSingletonSDMBase_pinstanceS_121, reference->field_e0))
        {
            Reference** slot = BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_Workshop(c->sink);
            if (slot)
                *slot = reference;
        }
        HandleRefObject* ref = &reference->handleRef;
        if ((_InterlockedDecrement(&ref->refCount) & 0x3ff) == 0)
            ref->DeleteThis();
    }
    return 1;
}
}   // namespace ns_lambda_e15454ee_operator_call

// @f4 0x140ec9460
namespace ns_lambda_1027b657_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    Object3* m0;
    Object5* m8;
};

struct Object2
{
    int m0;
    uint8_t pad4[0x4];
    void* m8;
};

struct Object3
{
    void* m0;
    Object4* m8;
};

struct Object4
{
    uint8_t pad0[0x20];
    int m20;
};

struct Object5
{
    void* m0;
    void* m8;
};

struct Object6
{
    void* m0;
};

extern void* BSTSingletonSDMBase_pinstanceS_121;
Object6* BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_Workshop(void*);
extern "C" unsigned char FavoritesManager_DoesItemProvideComponentForFavoritedItem(void*, void*, void*);

int lambda_1027b657_operator_call(Object* apArg1, Object2* apArg2)
{
    int value9 = 1;
    if (apArg2 != 0)
    {
        Object3* value = apArg1->m0;
        int value2 = apArg2->m0;
        apArg1->m0->m0 = apArg2->m8;
        if (value->m8 != 0)
        {
            value->m8->m20 = ((unsigned int)value2 < 1 ? 1 : value2);
        }
        Object5* value4 = apArg1->m8;
        Object3* value5 = apArg1->m0;
        void* arg2 = value5->m0;
        unsigned char result = FavoritesManager_DoesItemProvideComponentForFavoritedItem(BSTSingletonSDMBase_pinstanceS_121, arg2, value);
        int value8 = 1;
        if (result != 0)
        {
            void* value6 = value4->m8;
            Object6* result2 = (Object6*)BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_Workshop(value4->m0);
            if (result2 != 0)
            {
                result2->m0 = value6;
            }
            value8 = 0;
        }
        value9 = value8;
    }
    return value9;
}
}   // namespace ns_lambda_1027b657_operator_call

// @f4 0x140ec9500
namespace ns_lambda_3f8bb3c3_operator_call {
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

uint32_t lambda_3f8bb3c3_operator_call(Functor* self, Form** form)
{
    return (*self)(form);
}
}   // namespace ns_lambda_3f8bb3c3_operator_call

// @f4 0x140ec9590
namespace ns_lambda_65b6c220_operator_call {
// src: reasoned layout from this function: the functor's arguments (a float by address, then a pointer)
struct FloatTargetArguments {
    const float* value;   // 00
    void* other;          // 08
};

// src: reasoned layout from this function: the functor's capture (the arguments first)
struct FloatTargetCapture {
    FloatTargetArguments* arguments;   // 00
};

// src: reasoned layout from this function: the functor (its capture first)
struct FloatTargetFunctor2 {
    FloatTargetCapture* capture;   // 00
};

// src: reasoned layout from this function: the holder (the target at +0x28)
struct FloatTargetHolder {
    uint8_t unk00[0x28];
    void* target;   // 28
};

// src: reasoned layout from this function: the second argument (the holder at +0x20)
struct FloatTargetEvent {
    uint8_t unk00[0x20];
    FloatTargetHolder* holder;   // 20
};

void MuzzleFlash_Update(void* target, float value, void* other);   // the handling

// src: the function's name is not known. Passes the captured float and pointer to MuzzleFlash_Update for the event's target
// when there is one; returns 1.
uint32_t lambda_65b6c220_operator_call(FloatTargetFunctor2* functor, FloatTargetEvent* event)
{
    void* target = event->holder->target;
    if (target) {
        FloatTargetArguments* arguments = functor->capture->arguments;
        MuzzleFlash_Update(target, *arguments->value, arguments->other);
    }
    return 1;
}
}   // namespace ns_lambda_65b6c220_operator_call

// @f4 0x140ec95e0
namespace ns_lambda_bb364c99_operator_call {
// src: reasoned layout from this function: the functor's arguments (a float by address, then a pointer)
struct FloatTargetArguments {
    const float* value;   // 00
    void* other;          // 08
};

// src: reasoned layout from this function: the functor's capture (the arguments first)
struct FloatTargetCapture {
    FloatTargetArguments* arguments;   // 00
};

// src: reasoned layout from this function: the functor (its capture first)
struct FloatTargetFunctor2 {
    FloatTargetCapture* capture;   // 00
};

// src: reasoned layout from this function: the holder (the target at +0x28)
struct FloatTargetHolder {
    uint8_t unk00[0x28];
    void* target;   // 28
};

// src: reasoned layout from this function: the second argument (the holder at +0x20)
struct FloatTargetEvent {
    uint8_t unk00[0x20];
    FloatTargetHolder* holder;   // 20
};

void MuzzleFlash_Update(void* target, float value, void* other);   // the handling

// src: the function's name is not known. Passes the captured float and pointer to MuzzleFlash_Update for the event's target
// when there is one; returns 1.
uint32_t lambda_bb364c99_operator_call(FloatTargetFunctor2* functor, FloatTargetEvent* event)
{
    void* target = event->holder->target;
    if (target) {
        FloatTargetArguments* arguments = functor->capture->arguments;
        MuzzleFlash_Update(target, *arguments->value, arguments->other);
    }
    return 1;
}
}   // namespace ns_lambda_bb364c99_operator_call

// @f4 0x140ec9720
namespace ns_lambda_649e3229_operator_call {
struct CodeValue
{
    uint8_t value;
};

struct SourceCode
{
    uint8_t unknown000[0x1a];
    uint8_t value;
};

struct TargetHolder
{
    uint8_t unknown000[0x28];
    void* target;
};

struct FloatValue
{
    float value;
};

struct ValueNode
{
    FloatValue* floatValue;
    void* unknown008;
};

struct ChainHead
{
    ValueNode* unknown000;
};

struct NodeLink
{
    ChainHead* unknown000;
};

struct ObjectData
{
    CodeValue* code;
    NodeLink* unknown008;
};

struct SourceData
{
    SourceCode* code;
    uint8_t unknown008[0x18];
    TargetHolder* unknown020;
};

extern "C" void MuzzleFlash_Update(void* first, float value, void* third);

int lambda_649e3229_operator_call(ObjectData* object, SourceData* source)
{
    if (source->code->value == object->code->value)
    {
        void* target = source->unknown020->target;
        if (target != NULL)
        {
            ValueNode* node = object->unknown008->unknown000->unknown000;
            FloatValue* floatValue = node->floatValue;
            MuzzleFlash_Update(target, floatValue->value, node->unknown008);
        }
    }
    return 1;
}
}   // namespace ns_lambda_649e3229_operator_call

// @f4 0x140ec9790
namespace ns_lambda_8f0ff677_operator_call {
struct CodeValue
{
    uint8_t value;
};

struct SourceCode
{
    uint8_t unknown000[0x1a];
    uint8_t value;
};

struct TargetHolder
{
    uint8_t unknown000[0x28];
    void* target;
};

struct FloatValue
{
    float value;
};

struct ValueNode
{
    FloatValue* floatValue;
    void* unknown008;
};

struct ChainHead
{
    ValueNode* unknown000;
};

struct NodeLink
{
    ChainHead* unknown000;
};

struct ObjectData
{
    CodeValue* code;
    NodeLink* unknown008;
};

struct SourceData
{
    SourceCode* code;
    uint8_t unknown008[0x18];
    TargetHolder* unknown020;
};

extern "C" void MuzzleFlash_Update(void* first, float value, void* third);

int lambda_8f0ff677_operator_call(ObjectData* object, SourceData* source)
{
    if (source->code->value == object->code->value)
    {
        void* target = source->unknown020->target;
        if (target != NULL)
        {
            ValueNode* node = object->unknown008->unknown000->unknown000;
            FloatValue* floatValue = node->floatValue;
            MuzzleFlash_Update(target, floatValue->value, node->unknown008);
        }
    }
    return 1;
}
}   // namespace ns_lambda_8f0ff677_operator_call

// @f4 0x140ec9a30
namespace ns_BSTArray_Add_PlayerCharacter {
template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    template <class Arg>
    uint32_t push_back(Arg value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};

// A reference-counted object: the count follows the vtable.
struct RefCountedObject {
    void* vtable;
    volatile long refCount;
};

// Holds a reference on a reference-counted object.
struct RefPointer {
    RefPointer(RefCountedObject* object) : object(object)
    {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }

    RefCountedObject* object;
};

uint32_t BSTArray_Add_PlayerCharacter(ScrapArray<RefPointer>* array, RefCountedObject* object)
{
    return array->push_back(object);
}
}   // namespace ns_BSTArray_Add_PlayerCharacter

// @f4 0x140ec9aa0
namespace ns_BSTArray_Add_PlayerCharacter_2 {
template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    template <class Arg>
    uint32_t push_back(Arg value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};

// A reference-counted object: the count follows the vtable.
struct RefCountedObject {
    void* vtable;
    volatile long refCount;
};

// Holds a reference on a reference-counted object.
struct RefPointer {
    RefPointer(RefCountedObject* object) : object(object)
    {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }

    RefCountedObject* object;
};

uint32_t BSTArray_Add_PlayerCharacter_2(ScrapArray<RefPointer>* array, RefCountedObject* object)
{
    return array->push_back(object);
}
}   // namespace ns_BSTArray_Add_PlayerCharacter_2

// @f4 0x140ec9b10
namespace ns_BSTArray_Add_PlayerCharacter_3 {
template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    template <class Arg>
    uint32_t push_back(Arg value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};

// A reference-counted object: the count follows the vtable.
struct RefCountedObject {
    void* vtable;
    volatile long refCount;
};

// Holds a reference on a reference-counted object.
struct RefPointer {
    RefPointer(RefCountedObject* object) : object(object)
    {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }

    RefCountedObject* object;
};

uint32_t BSTArray_Add_PlayerCharacter_3(ScrapArray<RefPointer>* array, RefCountedObject* object)
{
    return array->push_back(object);
}
}   // namespace ns_BSTArray_Add_PlayerCharacter_3

// @f4 0x140ec9b80
namespace ns_BSTArray_Add_PlayerCharacter_4 {
template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    template <class Arg>
    uint32_t push_back(Arg value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};

// A reference-counted object: the count follows the vtable.
struct RefCountedObject {
    void* vtable;
    volatile long refCount;
};

// Holds a reference on a reference-counted object.
struct RefPointer {
    RefPointer(RefCountedObject* object) : object(object)
    {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }

    RefCountedObject* object;
};

uint32_t BSTArray_Add_PlayerCharacter_4(ScrapArray<RefPointer>* array, RefCountedObject* object)
{
    return array->push_back(object);
}
}   // namespace ns_BSTArray_Add_PlayerCharacter_4

// @f4 0x140ec9bf0
namespace ns_BSTArray_Add_PlayerCharacter_5 {
template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    template <class Arg>
    uint32_t push_back(Arg value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};

// A reference-counted object: the count follows the vtable.
struct RefCountedObject {
    void* vtable;
    volatile long refCount;
};

// Holds a reference on a reference-counted object.
struct RefPointer {
    RefPointer(RefCountedObject* object) : object(object)
    {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }

    RefCountedObject* object;
};

uint32_t BSTArray_Add_PlayerCharacter_5(ScrapArray<RefPointer>* array, RefCountedObject* object)
{
    return array->push_back(object);
}
}   // namespace ns_BSTArray_Add_PlayerCharacter_5

// @f4 0x140ec9c60
namespace ns_BSTArray_Add_PlayerCharacter_6 {
template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    template <class Arg>
    uint32_t push_back(Arg value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};

// A reference-counted object: the count follows the vtable.
struct RefCountedObject {
    void* vtable;
    volatile long refCount;
};

// Holds a reference on a reference-counted object.
struct RefPointer {
    RefPointer(RefCountedObject* object) : object(object)
    {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }

    RefCountedObject* object;
};

uint32_t BSTArray_Add_PlayerCharacter_6(ScrapArray<RefPointer>* array, RefCountedObject* object)
{
    return array->push_back(object);
}
}   // namespace ns_BSTArray_Add_PlayerCharacter_6

// @f4 0x140ec9cd0
namespace ns_BSTArray_Add_PlayerCharacter_7 {
template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    template <class Arg>
    uint32_t push_back(Arg value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};

// A reference-counted object: the count follows the vtable.
struct RefCountedObject {
    void* vtable;
    volatile long refCount;
};

// Holds a reference on a reference-counted object.
struct RefPointer {
    RefPointer(RefCountedObject* object) : object(object)
    {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }

    RefCountedObject* object;
};

uint32_t BSTArray_Add_PlayerCharacter_7(ScrapArray<RefPointer>* array, RefCountedObject* object)
{
    return array->push_back(object);
}
}   // namespace ns_BSTArray_Add_PlayerCharacter_7

// @f4 0x140ec9d40
namespace ns_BSTArray_Add_PlayerCharacter_8 {
template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    template <class Arg>
    uint32_t push_back(Arg value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};

// A reference-counted object: the count follows the vtable.
struct RefCountedObject {
    void* vtable;
    volatile long refCount;
};

// Holds a reference on a reference-counted object.
struct RefPointer {
    RefPointer(RefCountedObject* object) : object(object)
    {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }

    RefCountedObject* object;
};

uint32_t BSTArray_Add_PlayerCharacter_8(ScrapArray<RefPointer>* array, RefCountedObject* object)
{
    return array->push_back(object);
}
}   // namespace ns_BSTArray_Add_PlayerCharacter_8

// @f4 0x140ec9db0
namespace ns_BSTArray_Add_PlayerCharacter_9 {
template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    template <class Arg>
    uint32_t push_back(Arg value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};

// A reference-counted object: the count follows the vtable.
struct RefCountedObject {
    void* vtable;
    volatile long refCount;
};

// Holds a reference on a reference-counted object.
struct RefPointer {
    RefPointer(RefCountedObject* object) : object(object)
    {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }

    RefCountedObject* object;
};

uint32_t BSTArray_Add_PlayerCharacter_9(ScrapArray<RefPointer>* array, RefCountedObject* object)
{
    return array->push_back(object);
}
}   // namespace ns_BSTArray_Add_PlayerCharacter_9

// @f4 0x140ec9e20
namespace ns_BSTArray_Add_PlayerCharacter_10 {
// src: PC_PDB_2019 0x140ec9e20
// BSTArray<BSTEventSource<BSMovementDataChangedEvent>*, BSScrapArrayAllocator>::Add<BShkbAnimationGraph*>(
//     BShkbAnimationGraph* aP0) (Game/AI/PlayerCharacter.cpp): appends the graph's movement-data event source.

class BSMovementDataChangedEvent;


// src: PC_PDB_2019 (BSTArray<BSTEventSink<Event>*, BSTArrayHeapAllocator>, layout only)
class EventSinkArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

// src: PC_PDB_2019 (BSTEventSource<Event>)
template <class Event>
class BSTEventSource
{
public:
    EventSinkArray Sinks;                 // 00
    EventSinkArray PendingRegisters;      // 18
    EventSinkArray PendingUnregisters;    // 30
    BSSpinLock SinksLock;                 // 48
    bool bNotifying;                      // 50
};

class BSActiveGraphIfInactiveEvent;

// src: PC_PDB_2019 (BSIRagdollDriver + BSIntrusiveRefCounted, the leading bases of BShkbAnimationGraph)
class BSIRagdollDriver
{
public:
    virtual ~BSIRagdollDriver();
};

class BSIntrusiveRefCounted
{
public:
    volatile unsigned int uiRefCount;   // 00
};
class BSAnimationGraphEvent;

// src: PC_PDB_2019 (BShkbAnimationGraph), its bases up to the movement-data event source at +0xc0
class BShkbAnimationGraph
    : public BSIRagdollDriver
    , public BSIntrusiveRefCounted
    , public BSTEventSource<BSActiveGraphIfInactiveEvent>
    , public BSTEventSource<BSAnimationGraphEvent>
    , public BSTEventSource<BSMovementDataChangedEvent>
{
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class U>
    unsigned int Add(U aP0)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        unsigned int uiIndex = AddUninitialized(functor, this->capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
            new (&((T*)this->data)[uiIndex]) T(aP0);
        return uiIndex;
    }
};

template unsigned int BSTArray<BSTEventSource<BSMovementDataChangedEvent>*, BSScrapArrayAllocator>
    ::Add<BShkbAnimationGraph*>(BShkbAnimationGraph* aP0);
}   // namespace ns_BSTArray_Add_PlayerCharacter_10

// @f4 0x140ec9ea0
namespace ns_BSTArray_Add_PlayerCharacter_11 {
// Stand-ins for the game types used by this array's element conversion.
class BSScrapArrayAllocator {
public:
    void* data;
};

class BSTransformDeltaEvent {};

template <class T>
class BSTEventSource {
public:
    void* vftable;
    unsigned char rest[0x50];
};

class BShkbAnimationGraph {};

// The array object's fields at their observed offsets.
struct EventSourceArray {
    BSScrapArrayAllocator allocator;                                // +0x00
    BSTEventSource<BSTransformDeltaEvent>** data;                   // +0x08
    uint32_t capacity;                                              // +0x10
    uint32_t pad14;                                                 // +0x14
    BSTArrayBase base;                                              // +0x18
};

unsigned int BSTArray_Add_PlayerCharacter_11(EventSourceArray* pthis, BShkbAnimationGraph* aP0) {
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&pthis->allocator);
    uint32_t index = pthis->base.AddUninitialized(functor, pthis->capacity, 8);

    if (index != (uint32_t)-1) {
        BSTEventSource<BSTransformDeltaEvent>** slot = pthis->data + index;
        if (slot) {
            BSTEventSource<BSTransformDeltaEvent>* value = aP0
                ? reinterpret_cast<BSTEventSource<BSTransformDeltaEvent>*>(reinterpret_cast<char*>(aP0) + 0x170)
                : 0;
            *slot = value;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_PlayerCharacter_11

// @f4 0x140ec9f20
namespace ns_BSTArray_Add_hknpBSMouseSpringAction {
// A reference-counted object's count word: the count sits in the low half and the handle
// flag word above it.  src: reasoned name
union RefWord {
    uint32_t raw;
    struct {
        uint16_t count;
        uint16_t handleFlags;
    };
};

struct RefObject {
    void* typeInfo;  // 0x00
    RefWord word;    // 0x08
};

// The dynamic array of object pointers, held as a heap allocator block plus the element count.
struct RefObjectArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_hknpBSMouseSpringAction(RefObject* object);
};

// Appends a pointer to the array, taking a handle reference on the object first.
uint32_t RefObjectArray::BSTArray_Add_hknpBSMouseSpringAction(RefObject* object) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(RefObject*));
    if (index != (uint32_t)-1) {
        RefObject** slot = static_cast<RefObject**>(data) + index;
        if (slot) {
            if (object != 0 && object->word.handleFlags != 0) {
                uint32_t old, next;
                do {
                    old = object->word.raw;
                    next = (old & 0xFFFF0000u) | ((old + 1) & 0xFFFFu);
                } while (_InterlockedCompareExchange((long*)&object->word.raw, next, old) != (long)old);
            }
            *slot = object;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_hknpBSMouseSpringAction

// @f4 0x140ec9fb0
namespace ns_BSTArray_Add_PlayerCharacter_12 {
// BSTArray_Add_PlayerCharacter_12: appends a pair of a 32-bit value and a float to a BSTArray.
struct PointerHandle {
    PointerHandle() : value(0) {}
    PointerHandle(const PointerHandle& rhs) : value(rhs.value) {}
    PointerHandle& operator=(const PointerHandle& rhs)
    {
        value = rhs.value;
        return *this;
    }

    uint32_t value;
};

struct ArrayElement {
    ArrayElement(const PointerHandle& a_first, float a_second)
        : first(a_first)
        , second(a_second)
    {
    }

    PointerHandle first;
    float second;
};

class ElementArray {
public:
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

static inline void ConstructElement(ArrayElement* element, PointerHandle a_first, float a_second)
{
    if (element) {
        element->first = a_first;
        element->second = a_second;
    }
}

uint32_t BSTArray_Add_PlayerCharacter_12(ElementArray* array, const PointerHandle& value, float f)
{
    uint32_t capacity = array->allocator.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, capacity, sizeof(ArrayElement));
    if (index != 0xFFFFFFFF) {
        ConstructElement(static_cast<ArrayElement*>(array->allocator.data) + index, value, f);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_PlayerCharacter_12

// @f4 0x140eca020
namespace ns_BSTArray_NiAVObject_BSScrapArrayAllocator_Add_NiPointer_NiNode {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class RefCounted
{
public:
    virtual void Slot0();
    virtual void DeleteThis();
    volatile long refCount;         // 0x08
};

struct Ref
{
    Ref(const Ref& other) throw() : ptr(other.ptr)
    {
        if (ptr)
            _InterlockedIncrement(&ptr->refCount);
    }
    ~Ref() throw()
    {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0)
            ptr->DeleteThis();
    }
    RefCounted* ptr;
};

class BSScrapArrayAllocator
{
public:
    void* heap;                 // 0x00
    RefCounted** data;// 0x08
    uint32_t capacity;          // 0x10
};

class ScrapArray : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;          // 0x18
    uint32_t BSTArray_NiAVObject_BSScrapArrayAllocator_Add_NiPointer_NiNode(Ref* item);
};

uint32_t ScrapArray::BSTArray_NiAVObject_BSScrapArrayAllocator_Add_NiPointer_NiNode(Ref* item)
{
    uint32_t cap = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, cap, sizeof(void*));
    if (index != 0xffffffff)
    {
        RefCounted* c = item->ptr;
        if (c)
            _InterlockedIncrement(&c->refCount);
        RefCounted** slot = &data[index];
        if (slot)
            *slot = c;
        if (c && AtomicDecrement(&c->refCount) == 0)
            c->DeleteThis();
    }
    RefCounted* p = item->ptr;
    if (p && AtomicDecrement(&p->refCount) == 0)
        p->DeleteThis();
    return index;
}
}   // namespace ns_BSTArray_NiAVObject_BSScrapArrayAllocator_Add_NiPointer_NiNode

// @f4 0x140eca160
namespace ns_AddUnique_MagicItem_BSTSmallArrayHeapAllocator_32 {
// addr: 0x140eca160
// src: public symbol PC_PDB_2019 0x140eca160
// AddUnique for a small array of MagicItem pointers: find the value, append it when absent

class MagicItem;

class BSTSmallArrayHeapAllocator
{
public:
    uint32_t uiCapacity; // 0x00, high bit set while the local buffer is in use
    union
    {
        MagicItem** pHeapBuffer; // 0x08
        MagicItem* LocalBuffer[4];
    };
};

class BSTArray_140eca160 : public BSTSmallArrayHeapAllocator
{
public:
    // BSTArray::Add
    uint32_t BSTArray_MagicItem_BSTSmallArrayHeapAllocator_32_Add(MagicItem* const& arValue);

    uint32_t uiSize; // 0x28
};

uint32_t AddUnique_MagicItem_BSTSmallArrayHeapAllocator_32(BSTArray_140eca160& arArray, MagicItem* const& arValue)
{
    uint32_t uiFound = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.uiSize && uiFound == (uint32_t)-1; ++i)
    {
        MagicItem* const* pBuffer = (arArray.uiCapacity & 0x80000000) ? arArray.LocalBuffer : arArray.pHeapBuffer;
        if (pBuffer[i] == arValue)
            uiFound = i;
    }
    uint32_t uiIndex = uiFound;
    if (uiIndex == (uint32_t)-1)
        uiIndex = arArray.BSTArray_MagicItem_BSTSmallArrayHeapAllocator_32_Add(arValue);
    return uiIndex;
}
}   // namespace ns_AddUnique_MagicItem_BSTSmallArrayHeapAllocator_32

// @f4 0x140eca1d0
namespace ns_AddUnique_TESQuest_BSScrapArrayAllocator {
// The array allocator that hands out blocks from a scrap heap.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    void* scrapHeap;      // 0x00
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

uint32_t AddUnique_TESQuest_BSScrapArrayAllocator(FunctorArray* array, ScriptFunctor* const& entry)
{
    uint32_t found = array->Find(entry);
    if (found == UINT32_MAX)
        found = array->Append(entry);
    return found;
}
}   // namespace ns_AddUnique_TESQuest_BSScrapArrayAllocator

// @f4 0x140eca280
namespace ns_AddUnique_BSTTuple_NiPointer_NiLight_bool_BSTArrayHeapAllocator {
struct Entry {
    uint64_t key;
    uint8_t tag;
};

struct EntryArray {
    Entry* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
    uint32_t AddUnique_BSTTuple_NiPointer_NiLight_bool_BSTArrayHeapAllocator(const Entry* wanted);
};

uint32_t BSTArray_BSTTuple_NiPointer_NiLight_bool_BSTArrayHeapAllocator_Add(EntryArray* self, const Entry* wanted);

// Returns the index of the entry equal to *wanted, adding it when it is not present.
uint32_t EntryArray::AddUnique_BSTTuple_NiPointer_NiLight_bool_BSTArrayHeapAllocator(const Entry* wanted)
{
    uint32_t found = 0xFFFFFFFF;
    uint32_t i = 0;
    for (; i < size; ++i) {
        if (found != 0xFFFFFFFF) break;
        if (data[i].key == wanted->key && data[i].tag == wanted->tag) found = i;
    }
    uint32_t result = found;
    if (found == 0xFFFFFFFF) result = BSTArray_BSTTuple_NiPointer_NiLight_bool_BSTArrayHeapAllocator_Add(this, wanted);
    return result;
}
}   // namespace ns_AddUnique_BSTTuple_NiPointer_NiLight_bool_BSTArrayHeapAllocator

// @f4 0x140eca320
namespace ns_BSCRC32_CRC_TESFaction_TESFaction_u_int {
extern "C" {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_TESFaction_TESFaction_u_int: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_TESFaction_TESFaction_u_int(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *value, seed);
    return hash;
}
}   // namespace ns_BSCRC32_CRC_TESFaction_TESFaction_u_int

// @f4 0x140eca340
namespace ns_BSCRC32_CRC_TESFaction_TESFaction_u_int_BSIntToType_8 {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_TESFaction_TESFaction_u_int_BSIntToType_8(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&value, *source, scale);
    return value;
}
}   // namespace ns_BSCRC32_CRC_TESFaction_TESFaction_u_int_BSIntToType_8

// @f4 0x140eca360
namespace ns_CombatUtilities_CheckBoundDistance_PlayerCharacter_TESObjectREFR {
extern "C" {
    float CombatUtilities_CalculateBoundDistanceSquared_TESObjectREFR_TESObjectREFR(void* param1, void* param2);
}

struct TargetObject {
    float unk_field_0;
    uint32_t unk_field_1;
};

TargetObject* CombatUtilities_CheckBoundDistance_PlayerCharacter_TESObjectREFR(TargetObject* self, void* param_rdx, void* param_r8) {
    float result_xmm0 = CombatUtilities_CalculateBoundDistanceSquared_TESObjectREFR_TESObjectREFR(param_rdx, param_r8);
    self->unk_field_1 = 0;
    self->unk_field_0 = result_xmm0;
    return self;
}
}   // namespace ns_CombatUtilities_CheckBoundDistance_PlayerCharacter_TESObjectREFR

// @f4 0x140eca390
namespace ns_CombatUtilities_CheckDistance_TESObjectREFR_NiPoint3A {
extern "C" {
    float CombatUtilities_CalculateDistanceSquared_TESObjectREFR_NiPoint3(void* param1, void* param2);
}

struct TargetObject {
    float unk_field_0;
    uint32_t unk_field_4;
};

void* CombatUtilities_CheckDistance_TESObjectREFR_NiPoint3A(TargetObject* self, void* param_rdx, void* param_r8) {
    void* param_rax = *(void**)param_rdx;
    float result_xmm0 = CombatUtilities_CalculateDistanceSquared_TESObjectREFR_NiPoint3(param_rax, param_r8);
    self->unk_field_4 = 0;
    self->unk_field_0 = result_xmm0;
    return self;
}
}   // namespace ns_CombatUtilities_CheckDistance_TESObjectREFR_NiPoint3A

// @f4 0x140eca730
namespace ns_BSTArray_ConditionalRemove_lambda_ea09930a_bool {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager *, unsigned *);

class BSString {
public:
  char *data;
  unsigned short length, capacity;
  BSString() : data(0), length(0), capacity(0) {}
};
extern int FormatBSString(BSString *, const char *, ...);
extern const char *sMiscUnknownEffect_uValue_str;
extern const char *sChemsWornOff_uValue_str;
class MagicItem;
class MagicTarget {};
struct PlayerCharacter {
  char referenceState[0x110];
  MagicTarget magicTarget;
};
extern PlayerCharacter *pPlayer_2;
extern bool MagicTarget_IsSpellTarget(MagicTarget *, MagicItem *);
extern void UIUtils_PlayMenuSound_char(const char *);
extern const char *TESFullName_GetFullName_TESForm(const MagicItem *);
extern void SendHUDMessage_ShowHUDMessage(const char *, const char *, bool, bool);

enum VisitAction { Stop, Continue };
struct WornOffChem {
  VisitAction operator()(MagicItem *item, bool &remove) const {
    remove = !MagicTarget_IsSpellTarget(&pPlayer_2->magicTarget, item);
    return Continue;
  }
};

template <unsigned N> class BSTSmallArrayHeapAllocator {
protected:
  unsigned capacity : 31;
  unsigned local : 1;
  union {
    void *heap;
    unsigned char buffer[N];
  };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
  struct Iterator {
    T *current;
    Iterator(BSTArray &array, unsigned index) {
      current = !array.size ? 0
                            : (array.local ? reinterpret_cast<T *>(array.buffer)
                                           : static_cast<T *>(array.heap)) +
                                  index;
    }
    Iterator(const Iterator &other) : current(other.current) {}
    ~Iterator() {}
    Iterator &operator=(const Iterator &rhs) {
      if (this != &rhs)
        current = rhs.current;
      return *this;
    }
    bool operator!=(const Iterator &rhs) const {
      return current != rhs.current;
    }
  };

public:
  template <class F>
  void ConditionalRemove(const F &aFunctor, bool abRemoveFast);
};

// src: PC_PDB_2019 0x140eca730
template <>
template <>
void BSTArray<MagicItem *, BSTSmallArrayHeapAllocator<32>>::ConditionalRemove<
    WornOffChem>(const WornOffChem &aFunctor, bool abRemoveFast) {
  VisitAction action = Continue;
  Iterator it(*this, 0);
  while (it != Iterator(*this, size) && action == Continue) {
    MagicItem *item = *it.current;
    bool remove;
    action = aFunctor(item, remove);
    if (remove) {
      {
        UIUtils_PlayMenuSound_char("UIHealthChemsWearOff");
        BSString message;
        const char *name = TESFullName_GetFullName_TESForm(item);
        FormatBSString(&message, sChemsWornOff_uValue_str,
                       name && *name ? name : sMiscUnknownEffect_uValue_str);
        char *text = message.data;
        SendHUDMessage_ShowHUDMessage(text ? text : "", 0, true, true);
        if (text) {
          if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
          MemoryManager_Instance_cbuffer.Deallocate(text, false);
          message.data = 0;
        }
      }
      if (abRemoveFast) {
        unsigned index = static_cast<unsigned>(
            it.current - (local ? reinterpret_cast<MagicItem **>(buffer)
                                : static_cast<MagicItem **>(heap)));
        unsigned after = size - index - 1;
        unsigned moved = after < 1 ? after : 1;
        unsigned source = size - moved;
        MoveItems((local ? reinterpret_cast<MagicItem **>(buffer)
                         : static_cast<MagicItem **>(heap)),
                  index, source, moved, sizeof(MagicItem *));
        --size;
        it = Iterator(*this, index);
      } else {
        unsigned index = static_cast<unsigned>(
            it.current - (local ? reinterpret_cast<MagicItem **>(buffer)
                                : static_cast<MagicItem **>(heap)));
        if (size == 1) {
          if ((local ? reinterpret_cast<MagicItem **>(buffer)
                     : static_cast<MagicItem **>(heap)))
            size = 0;
        } else {
          unsigned remaining = size - index - 1;
          MoveItems((local ? reinterpret_cast<MagicItem **>(buffer)
                           : static_cast<MagicItem **>(heap)),
                    index, index + 1, remaining, sizeof(MagicItem *));
          --size;
        }
        it = Iterator(*this, index);
      }
    } else {
      ++it.current;
    }
  }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_ea09930a_bool

// @f4 0x140ecab10
namespace ns_BSTArray_ConditionalRemove_lambda_f7a89a05_bool {
struct Elem {
    uint64_t words[2];
};

extern "C" bool BGSInstancedQuestObjective_IsValid(Elem* item);

struct Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    Elem* Data() const { return static_cast<Elem*>(data); }

    Elem* RemoveFastAt(uint32_t idx) {
        uint32_t count = 1;
        uint32_t remain = size - idx - 1;
        if (remain < count) {
            count = remain;
        }
        MoveItems(data, idx, size - count, count, sizeof(Elem));
        if (--size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    Elem* RemoveOrderedAt(uint32_t idx) {
        if (size == 1) {
            if (data) {
                size = 0;
                return 0;
            }
        } else {
            MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(Elem));
            --size;
        }
        if (size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    void ForEachRemovable(void* ctx, bool fastRemove);
};

struct EndIter {
    Elem* ptr;
    EndIter(const Array* arr)
        : ptr(!arr->size ? 0 : (arr->Data() + arr->size)) {}
    ~EndIter() {}
};

// Iterates array elements and removes entries flagged by the predicate.
// src: PC_PDB_2019 0x140ecab10
void Array::ForEachRemovable(void* ctx, bool fastRemove) {
    (void)ctx;
    Elem* it;
    if (size == 0) {
        it = 0;
    } else {
        it = Data();
    }
    int result = 1;
    while (it != EndIter(this).ptr && result == 1) {
        bool removeItem = !BGSInstancedQuestObjective_IsValid(it);
        if (removeItem) {
            uint32_t idx = static_cast<uint32_t>(it - Data());
            if (fastRemove) {
                it = RemoveFastAt(idx);
            } else {
                it = RemoveOrderedAt(idx);
            }
        } else {
            ++it;
        }
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_f7a89a05_bool

// @f4 0x140ecac60
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_PlayerCharacter {
struct ScatterTableEntry
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry* next;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_PlayerCharacter

// @f4 0x140ecad30
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_PlayerCharacter_2 {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_PlayerCharacter_2

// @f4 0x140ecae00
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_PlayerCharacter_3 {
struct HandleMapEntry
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HandleMapEntry* next;
};

struct HandleMap
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    HandleMapEntry* sentinel;
};

void BSTScatterTableEntry_scalar_deleting_dtor_PlayerCharacter_6(HandleMapEntry* entry, int flags);

// src: reasoned name (removes the entry with the given key from a chained hash map)
bool RemoveHandleMapEntryByKey(HandleMap* map, HandleMapEntry* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        HandleMapEntry* entry = &entries[hash & (map->capacity - 1)];
        if (entry->next) {
            HandleMapEntry* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    HandleMapEntry* next = entry->next;
                    if (next == map->sentinel) {
                        if (previous)
                            previous->next = map->sentinel;
                        BSTScatterTableEntry_scalar_deleting_dtor_PlayerCharacter_6(entry, 0);
                    } else {
                        BSTScatterTableEntry_scalar_deleting_dtor_PlayerCharacter_6(entry, 0);
                        memcpy_s(entry, sizeof(HandleMapEntry), next, sizeof(HandleMapEntry));
                        next->next = 0;
                    }
                    ++map->freeCount;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != map->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_PlayerCharacter_3

// @f4 0x140ecaef0
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_PlayerCharacter_4 {
struct HandleMapEntry
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HandleMapEntry* next;
};

struct HandleMap
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    HandleMapEntry* sentinel;
};

void BSTScatterTableEntry_scalar_deleting_dtor_PlayerCharacter_6(HandleMapEntry* entry, int flags);

// src: reasoned name (removes the entry with the given key from a chained hash map)
bool RemoveHandleMapEntryByKey(HandleMap* map, HandleMapEntry* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        HandleMapEntry* entry = &entries[hash & (map->capacity - 1)];
        if (entry->next) {
            HandleMapEntry* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    HandleMapEntry* next = entry->next;
                    if (next == map->sentinel) {
                        if (previous)
                            previous->next = map->sentinel;
                        BSTScatterTableEntry_scalar_deleting_dtor_PlayerCharacter_6(entry, 0);
                    } else {
                        BSTScatterTableEntry_scalar_deleting_dtor_PlayerCharacter_6(entry, 0);
                        memcpy_s(entry, sizeof(HandleMapEntry), next, sizeof(HandleMapEntry));
                        next->next = 0;
                    }
                    ++map->freeCount;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != map->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_PlayerCharacter_4

// @f4 0x140ecba40
namespace ns_BSTArray_ConstructItems_PlayerCharacter {
struct Val {
    Val(const Val& o) : v(o.v) {}
    uint32_t v;
};

struct Entry {
    Entry(const Val& _a, float _b) : a(_a), b(_b) {}
    Val a;
    float b;
};

class Array {
public:
    Entry* data;
    void BSTArray_ConstructItems_PlayerCharacter(uint32_t start, uint32_t count, const Val& val, float fval);
};

void Array::BSTArray_ConstructItems_PlayerCharacter(uint32_t start, uint32_t count, const Val& val, float fval)
{
    Entry* p = data + start;
    for (uint32_t i = 0; i < count; ++i) {
        new (p) Entry(val, fval);
        ++p;
    }
}
}   // namespace ns_BSTArray_ConstructItems_PlayerCharacter

// @f4 0x140ecbcb0
namespace ns_BSTHashMapBase_CopyTo_PlayerCharacter {
extern "C" void BSTScatterTableKernel_NoOpFunctor_PlayerCharacter_2();
extern "C" void BSTScatterTableBase_KillTable_PlayerCharacter_2(void* self, void* fn, bool flag);
extern "C" void BSTScatterTableBase_ForEachImpl_PlayerCharacter(void* self, void* ptr);

extern "C" void BSTHashMapBase_CopyTo_PlayerCharacter(void* self, void* other)
{
    if (self == other) {
        return;
    }
    BSTScatterTableBase_KillTable_PlayerCharacter_2(reinterpret_cast<uint8_t*>(other) + 8, reinterpret_cast<void*>(&BSTScatterTableKernel_NoOpFunctor_PlayerCharacter_2), true);
    void* tmp = other;
    BSTScatterTableBase_ForEachImpl_PlayerCharacter(reinterpret_cast<uint8_t*>(self) + 8, &tmp);
}
}   // namespace ns_BSTHashMapBase_CopyTo_PlayerCharacter

// @f4 0x140ecbd00
namespace ns_BSTArray_CopyTo_PlayerCharacter {
class ScrapHeap;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// src: f4decomp_symbols.json (BSTArrayBase::SetAllocSize)
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown_Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A handle to a reference.  src: PC_PDB_2019 BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >
class Unknown_Handle {
public:
    Unknown_Handle(const Unknown_Handle& arHandle) : iBits(arHandle.iBits) {}
    Unknown_Handle& operator=(const Unknown_Handle& arHandle)
    {
        iBits = arHandle.iBits;
        return *this;
    }

    uint32_t iBits;
};

// A position in an array.
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(Unknown_Handle* item) : item(item) {}
    Unknown_Handle& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    Unknown_Handle* item;
};

// A BSTArray of reference handles on the scrap heap.  src: PC_PDB_2019 BSScrapArray
class Unknown_ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    Unknown_Handle& operator[](uint32_t index) { return static_cast<Unknown_Handle*>(pBuffer)[index]; }

    // src: f4decomp_symbols.json (BSTArray<BSPointerHandle<TESObjectREFR,...>,BSScrapArrayAllocator>::SetSize)
    bool BSTArray_SetSize_BGSAcousticSpaceListener(uint32_t auiSize);
};

// A BSTArray of reference handles on the heap allocator.  src: PC_PDB_2019 0x140ecbd00
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown_Iterator begin()
    {
        Unknown_Handle* first = nullptr;
        if (size) {
            first = static_cast<Unknown_Handle*>(data);
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end()
    {
        Unknown_Handle* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown_Handle*>(data) + size;
        }
        return Unknown_Iterator(last);
    }

    // Copies every handle of this array into arDestArray; false when arDestArray cannot grow.
    bool BSTArray_CopyTo_PlayerCharacter(Unknown_ScrapArray& arDestArray);
};

bool Unknown_Array::BSTArray_CopyTo_PlayerCharacter(Unknown_ScrapArray& arDestArray)
{
    if (arDestArray.size >= size) {
        uint32_t index = 0;
        for (auto& item : *this) {
            arDestArray[index++] = item;
        }
        arDestArray.BSTArray_SetSize_BGSAcousticSpaceListener(size);
        return true;
    } else {
        if (arDestArray.uiAllocSize < size) {
            Unknown_Functor functor;
            functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
            functor.allocator = &arDestArray;
            if (!BSTArrayBase_SetAllocSize(&arDestArray, functor, arDestArray.uiAllocSize, size, sizeof(Unknown_Handle))) {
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
                functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
                functor.allocator = &arDestArray;
                uint32_t added = arDestArray.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), arDestArray.uiAllocSize, sizeof(Unknown_Handle));
                functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
                if (added != 0xffffffff) {
                    new (&arDestArray[added]) Unknown_Handle(item);
                }
            }
        }
    }
    return true;
}
}   // namespace ns_BSTArray_CopyTo_PlayerCharacter

// @f4 0x140ecbe90
namespace ns_Find_PlayerCharacter {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_PlayerCharacter(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_PlayerCharacter

// @f4 0x140ecbee0
namespace ns_Find_PlayerCharacter_2 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_PlayerCharacter_2(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_PlayerCharacter_2

// @f4 0x140ecbf30
namespace ns_Find_PlayerCharacter_3 {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_PlayerCharacter_3(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_PlayerCharacter_3

// @f4 0x140ecbf80
namespace ns_Find_PlayerCharacter_4 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_PlayerCharacter_4(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_PlayerCharacter_4

// @f4 0x140ecbfd0
namespace ns_Find_PlayerCharacter_5 {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_PlayerCharacter_5(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_PlayerCharacter_5

// @f4 0x140ecc020
namespace ns_Find_PlayerCharacter_6 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_PlayerCharacter_6(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_PlayerCharacter_6

// @f4 0x140ecc070
namespace ns_Find_PlayerCharacter_7 {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_PlayerCharacter_7(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_PlayerCharacter_7

// @f4 0x140ecc0c0
namespace ns_Find_PlayerCharacter_8 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_PlayerCharacter_8(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_PlayerCharacter_8

// @f4 0x140ecc110
namespace ns_Find_PlayerCharacter_9 {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_PlayerCharacter_9(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_PlayerCharacter_9

// @f4 0x140ecc160
namespace ns_Find_PlayerCharacter_10 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_PlayerCharacter_10(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_PlayerCharacter_10

// @f4 0x140ecc1b0
namespace ns_Find_PlayerCharacter_11 {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_PlayerCharacter_11(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_PlayerCharacter_11

// @f4 0x140ecc200
namespace ns_Find_PlayerCharacter_12 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_PlayerCharacter_12(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_PlayerCharacter_12

// @f4 0x140ecc250
namespace ns_Find_PlayerCharacter_13 {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_PlayerCharacter_13(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_PlayerCharacter_13

// @f4 0x140ecc2a0
namespace ns_Find_PlayerCharacter_14 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_PlayerCharacter_14(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_PlayerCharacter_14

// @f4 0x140ecc2f0
namespace ns_Find_PlayerCharacter_15 {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_PlayerCharacter_15(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_PlayerCharacter_15

// @f4 0x140ecc340
namespace ns_Find_PlayerCharacter_16 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_PlayerCharacter_16(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_PlayerCharacter_16

// @f4 0x140ecc390
namespace ns_Find_PlayerCharacter_17 {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_PlayerCharacter_17(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_PlayerCharacter_17

// @f4 0x140ecc3e0
namespace ns_Find_PlayerCharacter_18 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_PlayerCharacter_18(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_PlayerCharacter_18

// @f4 0x140ecc430
namespace ns_Find_PlayerCharacter_19 {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_PlayerCharacter_19(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_PlayerCharacter_19

// @f4 0x140ecc480
namespace ns_Find_PlayerCharacter_20 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_PlayerCharacter_20(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_PlayerCharacter_20

// @f4 0x140ecc4d0
namespace ns_Find_PlayerCharacter_21 {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_PlayerCharacter_21(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_PlayerCharacter_21

// @f4 0x140ecc520
namespace ns_Find_PlayerCharacter_22 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_PlayerCharacter_22(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_PlayerCharacter_22

// @f4 0x140ecc570
namespace ns_Find_PlayerCharacter_23 {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_PlayerCharacter_23(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_PlayerCharacter_23

// @f4 0x140ecc5c0
namespace ns_Find_PlayerCharacter_24 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_PlayerCharacter_24(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_PlayerCharacter_24

// @f4 0x140ecc610
namespace ns_Find_PlayerCharacter_25 {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_PlayerCharacter_25(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_PlayerCharacter_25

// @f4 0x140ecc660
namespace ns_Find_PlayerCharacter_26 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_PlayerCharacter_26(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_PlayerCharacter_26

// @f4 0x140ecc6b0
namespace ns_Find_PlayerCharacter_27 {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_PlayerCharacter_27(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_PlayerCharacter_27

// @f4 0x140ecc700
namespace ns_Find_PlayerCharacter_28 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_PlayerCharacter_28(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}

}   // namespace ns_Find_PlayerCharacter_28

// @f4 0x140ecc750
namespace ns_Find_PlayerCharacter_29 {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_PlayerCharacter_29(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_PlayerCharacter_29

// @f4 0x140ecc7a0
namespace ns_Find_PlayerCharacter_30 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_PlayerCharacter_30(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}

}   // namespace ns_Find_PlayerCharacter_30

// @f4 0x140ecc7f0
namespace ns_Find_PlayerCharacter_31 {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_PlayerCharacter_31(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_PlayerCharacter_31

// @f4 0x140ecc840
namespace ns_Find_PlayerCharacter_32 {
struct Form;

struct FormArray
{
    Form** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;
};

int32_t Find_PlayerCharacter_32(const FormArray* forms, Form* const& form)
{
    const uint32_t count = forms->count;
    int32_t found = -1;
    uint32_t index = 0;
    if (count)
    {
        size_t byteOffset = 0;
        do
        {
            if (found != -1)
            {
                break;
            }
            Form* const* entry = reinterpret_cast<Form* const*>(
                reinterpret_cast<const unsigned char*>(forms->entries) + byteOffset);
            if (*entry == form)
            {
                found = index;
            }
            ++index;
            byteOffset += sizeof(Form*);
        } while (index < count);
    }
    return found;
}
}   // namespace ns_Find_PlayerCharacter_32

// @f4 0x140ecc890
namespace ns_Find_PlayerCharacter_33 {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_PlayerCharacter_33(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_PlayerCharacter_33

// @f4 0x140ecc8e0
namespace ns_Find_PlayerCharacter_34 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_PlayerCharacter_34(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}

}   // namespace ns_Find_PlayerCharacter_34

// @f4 0x140ecc930
namespace ns_Find_PlayerCharacter_35 {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_PlayerCharacter_35(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_PlayerCharacter_35

// @f4 0x140ecc980
namespace ns_Find_PlayerCharacter_36 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_PlayerCharacter_36(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}

}   // namespace ns_Find_PlayerCharacter_36

// @f4 0x140ecc9d0
namespace ns_Find_PlayerCharacter_37 {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_PlayerCharacter_37(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_PlayerCharacter_37

// @f4 0x140ecca20
namespace ns_Find_PlayerCharacter_38 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_PlayerCharacter_38(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}

}   // namespace ns_Find_PlayerCharacter_38

// @f4 0x140ecca70
namespace ns_Find_PlayerCharacter_39 {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_PlayerCharacter_39(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_PlayerCharacter_39

// @f4 0x140eccac0
namespace ns_Find_PlayerCharacter_40 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_PlayerCharacter_40(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}

}   // namespace ns_Find_PlayerCharacter_40

// @f4 0x140eccb10
namespace ns_Find_PlayerCharacter_41 {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_PlayerCharacter_41(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_PlayerCharacter_41

// @f4 0x140eccb60
namespace ns_Find_PlayerCharacter_42 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_PlayerCharacter_42(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}

}   // namespace ns_Find_PlayerCharacter_42

// @f4 0x140eccbb0
namespace ns_Find_PlayerCharacter_43 {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_PlayerCharacter_43(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_PlayerCharacter_43

// @f4 0x140eccc00
namespace ns_Find_PlayerCharacter_44 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_PlayerCharacter_44(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}

}   // namespace ns_Find_PlayerCharacter_44

// @f4 0x140eccc50
namespace ns_Find_PlayerCharacter_45 {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_PlayerCharacter_45(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_PlayerCharacter_45

// @f4 0x140eccca0
namespace ns_Find_PlayerCharacter_46 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_PlayerCharacter_46(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}

}   // namespace ns_Find_PlayerCharacter_46

// @f4 0x140ecccf0
namespace ns_Find_PlayerCharacter_47 {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_PlayerCharacter_47(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_PlayerCharacter_47

// @f4 0x140eccd40
namespace ns_Find_PlayerCharacter_48 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_PlayerCharacter_48(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}

}   // namespace ns_Find_PlayerCharacter_48

// @f4 0x140eccd90
namespace ns_Find_PlayerCharacter_49 {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_PlayerCharacter_49(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_PlayerCharacter_49

// @f4 0x140eccde0
namespace ns_Find_PlayerCharacter_50 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_PlayerCharacter_50(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}

}   // namespace ns_Find_PlayerCharacter_50

// @f4 0x140ecce30
namespace ns_Find_PlayerCharacter_51 {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_PlayerCharacter_51(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_PlayerCharacter_51

// @f4 0x140ecce80
namespace ns_Find_PlayerCharacter_52 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_PlayerCharacter_52(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}

}   // namespace ns_Find_PlayerCharacter_52

// @f4 0x140ecced0
namespace ns_Find_PlayerCharacter_53 {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_PlayerCharacter_53(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_PlayerCharacter_53

// @f4 0x140eccf20
namespace ns_Find_PlayerCharacter_54 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_PlayerCharacter_54(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}

}   // namespace ns_Find_PlayerCharacter_54

// @f4 0x140eccf70
namespace ns_Find_PlayerCharacter_55 {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_PlayerCharacter_55(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_PlayerCharacter_55

// @f4 0x140eccfc0
namespace ns_Find_PlayerCharacter_56 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_PlayerCharacter_56(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}

}   // namespace ns_Find_PlayerCharacter_56

// @f4 0x140ecd010
namespace ns_Find_PlayerCharacter_57 {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_PlayerCharacter_57(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_PlayerCharacter_57

// @f4 0x140ecd060
namespace ns_Find_PlayerCharacter_58 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_PlayerCharacter_58(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_PlayerCharacter_58

// @f4 0x140ecd0b0
namespace ns_Find_PlayerCharacter_59 {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_PlayerCharacter_59(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_PlayerCharacter_59

// @f4 0x140ecd100
namespace ns_Find_PlayerCharacter_60 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_PlayerCharacter_60(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_PlayerCharacter_60

// @f4 0x140ecd150
namespace ns_Find_PlayerCharacter_61 {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_PlayerCharacter_61(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_PlayerCharacter_61

// @f4 0x140ecd1a0
namespace ns_Find_PlayerCharacter_62 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_PlayerCharacter_62(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_PlayerCharacter_62

// @f4 0x140ecd1f0
namespace ns_Find_PlayerCharacter_63 {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_PlayerCharacter_63(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_PlayerCharacter_63

// @f4 0x140ecd240
namespace ns_Find_PlayerCharacter_64 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_PlayerCharacter_64(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_PlayerCharacter_64

// @f4 0x140ecd290
namespace ns_Find_PlayerCharacter_65 {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_PlayerCharacter_65(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_PlayerCharacter_65

// @f4 0x140ecd2e0
namespace ns_Find_PlayerCharacter_66 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_PlayerCharacter_66(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_PlayerCharacter_66

// @f4 0x140ecd330
namespace ns_Find_PlayerCharacter_67 {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_PlayerCharacter_67(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_PlayerCharacter_67

// @f4 0x140ecd380
namespace ns_Find_PlayerCharacter_68 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_PlayerCharacter_68(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_PlayerCharacter_68

// @f4 0x140ecd3d0
namespace ns_Find_PlayerCharacter_69 {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_PlayerCharacter_69(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_PlayerCharacter_69

// @f4 0x140ecd420
namespace ns_Find_PlayerCharacter_70 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_PlayerCharacter_70(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_PlayerCharacter_70

// @f4 0x140ecd470
namespace ns_Find_PlayerCharacter_71 {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_PlayerCharacter_71(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_PlayerCharacter_71

// @f4 0x140ecd4c0
namespace ns_Find_PlayerCharacter_72 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_PlayerCharacter_72(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_PlayerCharacter_72

// @f4 0x140ecd510
namespace ns_Find_PlayerCharacter_73 {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_PlayerCharacter_73(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_PlayerCharacter_73

// @f4 0x140ecd560
namespace ns_Find_PlayerCharacter_74 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_PlayerCharacter_74(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_PlayerCharacter_74

// @f4 0x140ecd5b0
namespace ns_Find_PlayerCharacter_75 {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_PlayerCharacter_75(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_PlayerCharacter_75

// @f4 0x140ecd600
namespace ns_Find_PlayerCharacter_76 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_PlayerCharacter_76(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_PlayerCharacter_76

// @f4 0x140ecd650
namespace ns_Find_PlayerCharacter_77 {
uint32_t Find_PlayerCharacter_77(uint8_t* arr, const uint64_t* key, uint32_t start)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arr + 40);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = start; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint64_t* buf = (*reinterpret_cast<uint32_t*>(arr) & 0x80000000)
            ? reinterpret_cast<const uint64_t*>(arr + 8)
            : *reinterpret_cast<const uint64_t* const*>(arr + 8);
        if (buf[i] == *key) {
            idx = i;
        }
    }
    return idx;
}
}   // namespace ns_Find_PlayerCharacter_77

// @f4 0x140ecd6b0
namespace ns_Find_MagicItem_BSTSmallArrayHeapAllocator_32_MagicItem {
typedef uint64_t _Elem_140ecd6b0;
struct _SmallArr_140ecd6b0 {
    uint32_t capFlags;
    uint32_t pad04;
    union {
        _Elem_140ecd6b0 inlineBuf[1];
        _Elem_140ecd6b0* heapPtr;
    };
    uint8_t pad10[0x18];
    uint32_t size;

    int32_t Find(const uint64_t* key) {
        int32_t idx = -1;
        for (uint32_t i = 0; i < size && idx == -1; ++i) {
            _Elem_140ecd6b0* data = (capFlags & 0x80000000) ? inlineBuf : heapPtr;
            if (data[i] == *key) {
                idx = i;
            }
        }
        return idx;
    }
};

// Scans inline-or-heap array storage linearly for *key and returns its index or -1.
// src: reasoned name
int32_t FindKey(_SmallArr_140ecd6b0* arr, const uint64_t* key) {
    return arr->Find(key);
}
}   // namespace ns_Find_MagicItem_BSTSmallArrayHeapAllocator_32_MagicItem

// @f4 0x140ecd710
namespace ns_Find_PlayerCharacter_78 {
int32_t Find_PlayerCharacter_78(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}
}   // namespace ns_Find_PlayerCharacter_78

// @f4 0x140ecd760
namespace ns_Find_TESQuest_BSScrapArrayAllocator_TESQuest {
struct ScrapHeap;

struct ScratchPointerArray
{
    ScrapHeap* heap;
    void** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    uint32_t Find_TESQuest_BSScrapArrayAllocator_TESQuest(void* const& key) const;
};

uint32_t ScratchPointerArray::Find_TESQuest_BSScrapArrayAllocator_TESQuest(void* const& key) const
{
    uint32_t position = UINT32_MAX;
    const uint32_t length = count;
    for (uint32_t index = 0; index < length; ++index)
    {
        if (position != UINT32_MAX)
            break;
        if (entries[index] == key)
            position = index;
    }
    return position;
}
}   // namespace ns_Find_TESQuest_BSScrapArrayAllocator_TESQuest

// @f4 0x140ecd7b0
namespace ns_Find_PlayerCharacter_79 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindDwordKeyAt0Stride8FromIndex(const BSTArrayHeapAllocator* entries, const uint32_t* key, uint32_t start) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 2 + 0] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace ns_Find_PlayerCharacter_79

// @f4 0x140ecd800
namespace ns_Find_PlayerCharacter_80 {
struct Entry
{
    void* value;
    uint8_t unknown008;
    uint8_t unknown009[0x7];
};

struct Container
{
    Entry* entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

struct SearchValue
{
    void* value;
    uint8_t unknown008;
};

int Find_PlayerCharacter_79(Container* object, SearchValue* target, unsigned int startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    unsigned int index = startIndex;
    for (; index < count; ++index)
    {
        if (result != -1)
            break;
        if (object->entries[index].value == target->value &&
            object->entries[index].unknown008 == target->unknown008)
            result = (int)index;
    }
    return result;
}
}   // namespace ns_Find_PlayerCharacter_80

// @f4 0x140ecd860
namespace ns_Find_PlayerCharacter_81 {
struct Pair
{
    void* object;               // 0x00
    uint8_t kind;               // 0x08
};

struct PairArray
{
    Pair* data;       // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0C;
    uint32_t size;              // 0x10
};

// Returns the index of the entry equal to the key, or -1.
int Find_PlayerCharacter_80(PairArray* array, const Pair* key)
{
    int index = -1;
    uint32_t count = array->size;
    for (uint32_t i = 0; i < count; ++i)
    {
        if (index != -1)
            break;
        if (array->data[i].object == key->object && array->data[i].kind == key->kind)
            index = i;
    }
    return index;
}
}   // namespace ns_Find_PlayerCharacter_81

// @f4 0x140ecd8c0
namespace ns_Find_BGSBehaviorRootData_lambda_066cde1d_BSScrapArrayAllocator_bool {
struct SearchEntry
{
    uint8_t unknown000[0x18];
    uint8_t key;
    uint8_t unknown019[0x7];
};

struct SearchObject
{
    uint8_t unknown000[0x8];
    SearchEntry* entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

struct SearchValue
{
    uint8_t key;
};

int Find_BGSBehaviorRootData_lambda_066cde1d_BSScrapArrayAllocator_bool(SearchObject* object, SearchValue* target, uint32_t startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    for (; startIndex < count; ++startIndex)
    {
        if (result != -1)
            break;
        if (object->entries[startIndex].key == target->key)
            result = (int)startIndex;
    }
    return result;
}
}   // namespace ns_Find_BGSBehaviorRootData_lambda_066cde1d_BSScrapArrayAllocator_bool

// @f4 0x140ecd910
namespace ns_Find_PlayerCharacter_82 {
uint32_t Find_PlayerCharacter_81(uint8_t* arr, const uint64_t* key, uint32_t start)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arr + 112);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = start; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint64_t* buf = (*reinterpret_cast<uint32_t*>(arr) & 0x80000000)
            ? reinterpret_cast<const uint64_t*>(arr + 8)
            : *reinterpret_cast<const uint64_t* const*>(arr + 8);
        if (buf[i] == *key) {
            idx = i;
        }
    }
    return idx;
}
}   // namespace ns_Find_PlayerCharacter_82

// @f4 0x140ecd970
namespace ns_FindFirstGreaterEqualSorted_PlayerCharacter {
void FindFirstGreaterEqualSorted_PlayerCharacter_2(void* apA, void* apB, void* apC, void* apOut);

void FindFirstGreaterEqualSorted_PlayerCharacter(void* apA, void* apB, void* apC)
{
	char acBuffer[8];
	FindFirstGreaterEqualSorted_PlayerCharacter_2(apA, apB, apC, acBuffer);
}
}   // namespace ns_FindFirstGreaterEqualSorted_PlayerCharacter

// @f4 0x140ecd990
namespace ns_FindFirstGreaterEqualSorted_PlayerCharacter_2 {
// src: PC_PDB_2019 0x140ecd990
// Donor: 0x1400cdf30 (FindFirstGreaterEqualSorted)

extern "C" TESObjectREFR* pPlayer_2;
extern "C" float TESObjectREFR_GetDistanceSqFromReference(const TESObjectREFR* apThis, const TESObjectREFR* apTarget, bool abA, bool abB, bool abC);

struct Lambda_2a26719a3a9a1578481f7fae8dc7df56
{
    int operator()(const TESObjectREFR* apA, const TESObjectREFR* apB) const
    {
        TESObjectREFR* pPlayer = pPlayer_2;
        float fDistA = TESObjectREFR_GetDistanceSqFromReference(apA, pPlayer, false, false, true);
        float fDistB = TESObjectREFR_GetDistanceSqFromReference(apB, pPlayer, false, false, true);
        return static_cast<int>(fDistA - fDistB);
    }
};

unsigned int FindFirstGreaterEqualSorted_PlayerCharacter_2(
    const BSTArray<TESObjectREFR*, BSScrapArrayAllocator>& arArray,
    TESObjectREFR* const& arValue,
    const Lambda_2a26719a3a9a1578481f7fae8dc7df56& arFunctor,
    bool& arbFoundExact)
{
    int iFound = -1;
    arbFoundExact = false;

    if (arArray.size == 0) {
        iFound = 0;
    } else {
        int iLow = 0;
        int iHigh = static_cast<int>(arArray.size) - 1;

        while (iLow <= iHigh && iFound == -1) {
            int iMid = ((iHigh - iLow) >> 1) + iLow;
            TESObjectREFR* const* pData = static_cast<TESObjectREFR* const*>(arArray.data);
            int iComp = arFunctor(arValue, pData[static_cast<unsigned int>(iMid)]);
            if (iComp > 0) {
                iLow = iMid + 1;
            } else if (iComp < 0) {
                iHigh = iMid - 1;
            } else {
                iFound = iMid;
                arbFoundExact = true;
            }
        }

        if (iFound == -1) {
            iFound = iLow;
        }
    }

    return static_cast<unsigned int>(iFound);
}
}   // namespace ns_FindFirstGreaterEqualSorted_PlayerCharacter_2

// @f4 0x140ecdba0
namespace ns_BSTArray_ForEach_lambda_247a5d98 {
namespace BSContainer {enum ForEachResult {Stop,Continue};}
class BGSKeyword;class TBO_InstanceData;class EffectSetting;class Actor;
class IKeywordFormBase {public:virtual ~IKeywordFormBase();virtual bool HasKeyword(const BGSKeyword*,const TBO_InstanceData*)const=0;};
class MagicItem {public:const IKeywordFormBase& Keywords()const{return *reinterpret_cast<const IKeywordFormBase*>(reinterpret_cast<const char*>(this)+128);}};
class ActiveEffect {public:
 MagicItem* Spell()const{return *reinterpret_cast<MagicItem*const*>(reinterpret_cast<const char*>(this)+72);}
 EffectSetting* QEffectSetting()const;
};
class ExtraDataList {public:TBO_InstanceData* GetInstanceData()const;};
class TESObjectREFR {public:ExtraDataList* ExtraData()const{return *reinterpret_cast<ExtraDataList*const*>(reinterpret_cast<const char*>(this)+256);}};
class MagicTarget {public:void Dispel(const EffectSetting*,Actor*);};
class PlayerCharacter {public:MagicTarget& Target(){return *reinterpret_cast<MagicTarget*>(reinterpret_cast<char*>(this)+272);}};
extern PlayerCharacter* pPlayer_2;struct BSTSmartPointerIntrusiveRefCount;
template<class T,class P=BSTSmartPointerIntrusiveRefCount>class BSTSmartPointer {T* pPtr;public:T* get()const{return pPtr;}};
template<class T>class BSTArrayConstIterator {
 const T* item;
public:BSTArrayConstIterator():item(0){}explicit BSTArrayConstIterator(const T* p):item(p){}
 const T& operator*()const{return *item;}bool operator!=(const T* end)const{return item!=end;}
 BSTArrayConstIterator& operator++(){++item;return *this;}
};
template<class T,class A=BSTArrayHeapAllocator>class BSTArray:public A,public BSTArrayBase {
public:BSTArrayConstIterator<T> begin()const{if(size==0)return BSTArrayConstIterator<T>();return BSTArrayConstIterator<T>(static_cast<const T*>(this->data));}
 const T* end()const{if(size==0)return 0;return static_cast<const T*>(this->data)+size;}
 template<class F>BSContainer::ForEachResult ForEach(const F&);
};
struct KeywordEffectDispelVisitor {
 BGSKeyword* const& keyword;TESObjectREFR* owner;
 BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect>& entry)const {
  MagicItem* item=entry.get()?entry.get()->Spell():0;
  if(item){
   TBO_InstanceData* instance=owner->ExtraData()->GetInstanceData();
   if(item->Keywords().HasKeyword(keyword,instance)){
    ActiveEffect* effect=entry.get();PlayerCharacter* player=pPlayer_2;
    EffectSetting* setting=effect->QEffectSetting();player->Target().Dispel(setting,0);
   }
  }
  return BSContainer::Continue;
 }
};
// src: PC_PDB_2019 0x140ecdba0
// src: reasoned name for the keyword effect callback captures
template<>
template<>
BSContainer::ForEachResult BSTArray<BSTSmartPointer<ActiveEffect>,BSTArrayHeapAllocator>::ForEach<KeywordEffectDispelVisitor>(const KeywordEffectDispelVisitor& functor) {
 BSTArrayConstIterator<BSTSmartPointer<ActiveEffect> > current=begin();const BSTSmartPointer<ActiveEffect>* finish=end();
 BSContainer::ForEachResult result=BSContainer::Continue;
 for(;current!=finish;++current){result=functor(*current);if(result!=BSContainer::Continue)break;}
 return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_247a5d98

// @f4 0x140ecdc70
namespace ns_ActiveEffectList_ForEach_lambda_247a5d98 {
class TESObjectREFR;

void BSTArray_ForEach_lambda_247a5d98(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_lambda_247a5d98();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_lambda_247a5d98()
{
    unk18++;
    BSTArray_ForEach_lambda_247a5d98(this);
    unk18--;
}
}   // namespace ns_ActiveEffectList_ForEach_lambda_247a5d98

// @f4 0x140ecdca0
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_30fee536 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// The base object of an equipped item; only the form type byte is read here.
struct EquippedObject
{
    uint8_t pad00[0x1a];
    uint8_t formType;
};

// One entry of the equipped item list (40 bytes).
struct EquippedItem
{
    EquippedObject* pObject;
    uint8_t pad08[0x20];
};

struct EquipVisitContext;

// Visits one equipped item that passed the form type filter.
BSContainer::ForEachResult lambda_f601dcb3_operator_call(EquipVisitContext* pContext, const EquippedItem* pItem);

// The closure that forwards every equipped item of the requested form type.
struct EquippedItemTypeFilter
{
    const uint8_t* pFormType;
    EquipVisitContext* pContext;

    BSContainer::ForEachResult operator()(const EquippedItem& item) const
    {
        if (item.pObject->formType == *pFormType)
            return lambda_f601dcb3_operator_call(pContext, &item);
        return BSContainer::kContinue;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        const_iterator(const T* apEntry) : pEntry(apEntry) {}
        const T& operator*() const { return *pEntry; }
        const_iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const const_iterator& arOther) const { return pEntry != arOther.pEntry; }

    private:
        const T* pEntry;
    };

    const_iterator begin() const { return size == 0 ? 0 : static_cast<const T*>(data); }
    const_iterator end() const { return size == 0 ? 0 : static_cast<const T*>(data) + size; }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const;
};

// src: PC_PDB_2019 0x140ecdca0
template <>
template <>
BSContainer::ForEachResult BSTArray<EquippedItem, BSTArrayHeapAllocator>::ForEach<EquippedItemTypeFilter>(const EquippedItemTypeFilter& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (const EquippedItem& item : *this)
    {
        eResult = functor(item);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_30fee536

// @f4 0x140ecdd40
namespace ns_BSTArray_ForEach_lambda_4d534566 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int lambda_4d534566_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_lambda_4d534566(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = lambda_4d534566_operator_call(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_4d534566

// @f4 0x140ecded0
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_649e3229 {
struct TypedFormEntry { void* form; void* owner; void* extra; void* metadata; void* state; };
struct TypedFormArray { BSTArrayHeapAllocator allocator; BSTArrayBase base; };
struct FormVisitorValue { const float* amount; void* context; };
struct TypedFormVisitor { const unsigned char* type; FormVisitorValue*** value; };
extern void MuzzleFlash_Update(void* target, float amount, void* context);
// src: reasoned name; applies a supplied value to targets on matching form-type entries.
int ApplyValueToMatchingForms(TypedFormArray* array, TypedFormVisitor* visitor)
{
    TypedFormEntry* entry = !array->base.size ? 0 : static_cast<TypedFormEntry*>(array->allocator.data);
    TypedFormEntry* end = !array->base.size ? 0 : static_cast<TypedFormEntry*>(array->allocator.data) + array->base.size;
    for (; entry != end; ++entry) {
        if (*(static_cast<unsigned char*>(entry->form) + 0x1a) == *visitor->type) {
            void* target = *reinterpret_cast<void**>(static_cast<char*>(entry->state) + 0x28);
            if (target) {
                FormVisitorValue* value = **visitor->value;
                MuzzleFlash_Update(target, *value->amount, value->context);
            }
        }
    }
    return 1;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_649e3229

// @f4 0x140ecdf80
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_6dd04e6c {
struct Item
{
    char pad00[0x1a];
    uint8_t kind;               // 0x1a
};

struct Element
{
    Item* item;       // 0x00
    void* extra;                // 0x08
};

struct Context
{
    const uint32_t* kind;       // 0x00
    int* total;                 // 0x08
};

int BGSInventoryItem_SumStackCounts(Element* e);

class Array
{
public:
    Element* data;    // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    Element* begin() { return size == 0 ? 0 : data; }
    Element* end() { return size == 0 ? 0 : data + size; }

    int BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_6dd04e6c(Context* ctx);
};

int Array::BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_6dd04e6c(Context* ctx)
{
    Element* it = begin();
    Element* last = end();
    for (; it != last; ++it)
    {
        if (it->item && it->item->kind == *ctx->kind)
            *ctx->total += BGSInventoryItem_SumStackCounts(it);
    }
    return 1;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_6dd04e6c

// @f4 0x140ece000
namespace ns_BGSInventoryList_ForEach_lambda_6dd04e6c {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct Collection {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_6dd04e6c(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_6dd04e6c(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_6dd04e6c on the items under the read lock.
void Collection::BGSInventoryList_ForEach_lambda_6dd04e6c(void* argument)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_6dd04e6c(items, argument);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_6dd04e6c

// @f4 0x140ece0b0
namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_ForEach_lambda_81847629 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class BSScrapArrayAllocator
{
public:
    void* pHeap;
    uint8_t* pBuffer;
    uint32_t uiCapacity;
};

class BGSEquipSlot;

// Object and instance data of one equipped item.
class BGSObjectInstance
{
public:
    void* pObject;
    void* pInstanceData;
};

// One entry of the equipped item list (40 bytes).
struct EquippedItem
{
    BGSObjectInstance Item;
    const BGSEquipSlot* pSlot;
    uint8_t pad18[0x10];
};

class TESObjectREFR
{
public:
    bool CanUnequipObject(const BGSObjectInstance& arItem, const BGSEquipSlot* apSlot) const;
};

class Actor : public TESObjectREFR
{
};

class ActorEquipManager
{
public:
    bool UnequipObject(Actor* apActor, const BGSObjectInstance& arItem, uint32_t auiNumber, const BGSEquipSlot* apSlot,
                       uint32_t auiStackID, bool abQueueEquip, bool abForceEquip, bool abPlaySounds, bool abApplyNow,
                       const BGSEquipSlot* apSlotBeingReplaced);
};

extern ActorEquipManager* BSTSingletonSDMBase_pinstanceS_71;

// Unequips every item of the actor that the game allows to be taken off.
struct UnequipAllFunctor
{
    Actor* pActor;

    BSContainer::ForEachResult operator()(const EquippedItem& arItem) const
    {
        if (pActor->CanUnequipObject(arItem.Item, arItem.pSlot))
            BSTSingletonSDMBase_pinstanceS_71->UnequipObject(pActor, arItem.Item, 1, arItem.pSlot, 0xFFFFFFFF, true, false, true, false, 0);
        return BSContainer::kContinue;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        const_iterator(const T* apEntry) : pEntry(apEntry) {}
        const T& operator*() const { return *pEntry; }
        const_iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const const_iterator& arOther) const { return pEntry != arOther.pEntry; }

    private:
        const T* pEntry;
    };

    const T* GetData() const { return reinterpret_cast<const T*>(this->pBuffer); }
    const_iterator begin() const { return size == 0 ? 0 : GetData(); }
    const_iterator end() const { return size == 0 ? 0 : GetData() + size; }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const;
};

// src: PC_PDB_2019 0x140ece0b0
template <>
template <>
BSContainer::ForEachResult BSTArray<EquippedItem, BSScrapArrayAllocator>::ForEach<UnequipAllFunctor>(const UnequipAllFunctor& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (const EquippedItem& item : *this)
    {
        eResult = functor(item);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_ForEach_lambda_81847629

// @f4 0x140ece190
namespace ns_LoadedReferenceMap_ForEach_lambda_81a98a73 {
void BSReadWriteLock_LockForRead(void*);
void BSTScatterTableBase_ForEachImpl_lambda_81a98a73(void*, void*);
void BSReadWriteLock_UnlockRead(void*);

void LoadedReferenceMap_ForEach_lambda_81a98a73(void* apArg1, void* apArg2)
{
    BSReadWriteLock_LockForRead(apArg1);
    BSTScatterTableBase_ForEachImpl_lambda_81a98a73((uint8_t*)apArg1 + 0x10, apArg2);
    if (apArg1 != 0)
    {
        BSReadWriteLock_UnlockRead(apArg1);
    }
}
}   // namespace ns_LoadedReferenceMap_ForEach_lambda_81a98a73

// @f4 0x140ece1e0
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_8f0ff677 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)
struct TypedFormEntry { void* form; void* owner; void* extra; void* metadata; void* state; };
struct TypedFormArray { BSTArrayHeapAllocator allocator; BSTArrayBase base; };
struct FormVisitorValue { const float* amount; void* context; };
struct TypedFormVisitor { const unsigned char* type; FormVisitorValue*** value; };
extern void MuzzleFlash_Update(void* target, float amount, void* context);
// src: reasoned name; applies a supplied value to targets on matching form-type entries.
int ApplyValueToMatchingForms(TypedFormArray* array, TypedFormVisitor* visitor)
{
    TypedFormEntry* entry = !array->base.size ? 0 : static_cast<TypedFormEntry*>(array->allocator.data);
    TypedFormEntry* end = !array->base.size ? 0 : static_cast<TypedFormEntry*>(array->allocator.data) + array->base.size;
    for (; entry != end; ++entry) {
        if (*(static_cast<unsigned char*>(entry->form) + 0x1a) == *visitor->type) {
            void* target = *reinterpret_cast<void**>(static_cast<char*>(entry->state) + 0x28);
            if (target) {
                FormVisitorValue* value = **visitor->value;
                MuzzleFlash_Update(target, *value->amount, value->context);
            }
        }
    }
    return 1;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_8f0ff677

// @f4 0x140ece280
namespace ns_BSTArray_ForEach_lambda_9c36b870 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int lambda_9c36b870_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_lambda_9c36b870(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = lambda_9c36b870_operator_call(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_9c36b870

// @f4 0x140ece2f0
namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_a34b04ad {
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot_lambda_8d8ba3eb_lambda_0a768029(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_a34b04ad(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot_lambda_8d8ba3eb_lambda_0a768029(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_a34b04ad

// @f4 0x140ece370
namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_ForEach_lambda_a9a889ce {
// A 40-byte array entry; its fields are not known yet.
struct Entry_140ece370 {
    uint64_t data[5];
};

// The owner: an array of entries after an 8-byte header.
struct Owner_140ece370 {
    void* header;
    BSTArrayHeapAllocator entries;
    BSTArrayBase entryCount;
};

int lambda_a9a889ce_operator_call(void* context, Entry_140ece370* entry);

int BSTArray_EquippedItem_BSScrapArrayAllocator_ForEach_lambda_a9a889ce(Owner_140ece370* owner, void* context) {
    Entry_140ece370* last = 0;
    Entry_140ece370* it = 0;
    if (owner->entryCount.size) {
        it = static_cast<Entry_140ece370*>(owner->entries.data);
    }
    if (owner->entryCount.size) {
        last = static_cast<Entry_140ece370*>(owner->entries.data) + owner->entryCount.size;
    }
    int result = 1;
    for (; it != last; ++it) {
        result = lambda_a9a889ce_operator_call(context, it);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_ForEach_lambda_a9a889ce

// @f4 0x140ece3f0
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_af2fce2c {
struct Record
{
    uint8_t unknown000[0x1a];
    uint8_t unknown01a;
};

struct Element
{
    Record* record;
    uint8_t unknown008[0x20];
};

struct ElementArray
{
    Element* begin() const { return count == 0 ? 0 : data; }
    Element* end() const { return count == 0 ? 0 : data + count; }

    Element* data;
    uint8_t unknown008[8];
    uint32_t count;
};

struct Context
{
    const uint8_t* key;
    void** receiver;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* receiver, Element& element);

int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_af2fce2c(ElementArray* array, Context* context)
{
    for (Element& element : *array)
    {
        if (element.record->unknown01a == *context->key)
            BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*context->receiver, element);
    }
    return 1;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_af2fce2c

// @f4 0x140ece490
namespace ns_BSTArray_TESObjectREFR_BSScrapArrayAllocator_ForEach_lambda_c4e693f9 {
class Item;

class ItemVisitor
{
public:
    uint32_t lambda_c4e693f9_operator_call(Item* item);
};

class ItemArray
{
public:
    bool empty() const { return count == 0; }
    Item** begin() const { return empty() ? 0 : data; }
    Item** end() const { return empty() ? 0 : data + count; }

    uint32_t BSTArray_TESObjectREFR_BSScrapArrayAllocator_ForEach_lambda_c4e693f9(ItemVisitor* visitor);

    uint8_t unknown000[0x8];
    Item** data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ItemArray::BSTArray_TESObjectREFR_BSScrapArrayAllocator_ForEach_lambda_c4e693f9(ItemVisitor* visitor)
{
    uint32_t result = 1;
    for (Item* item : *this)
    {
        result = visitor->lambda_c4e693f9_operator_call(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_TESObjectREFR_BSScrapArrayAllocator_ForEach_lambda_c4e693f9

// @f4 0x140ece500
namespace ns_BSTObjectArena_ForEach_lambda_cf5ab2fa {
// src: PC_PDB_2019 0x140ece500 (BSTObjectArena<BGSQuestObjective*,BSTObjectArenaScrapAlloc,32>::ForEach<lambda>)

// Stand-in declarations for the types this function needs; include/ does not define them yet.

namespace BSContainer
{
enum ForEachResult
{
    FOR_EACH_STOP = 0,
    FOR_EACH_CONTINUE = 1
};
}

class TESQuest;
class TESQuestTarget;
class ScrapHeap;

// src: PC_PDB_2019 (BGSQuestObjective)
class BGSQuestObjective
{
public:
    const char* pDisplayText;        // 0x00
    TESQuest* pOwnerQuest;           // 0x08
    TESQuestTarget** pTargetsA;      // 0x10
    unsigned int uiNumTargets;       // 0x18
    unsigned short usIndex;          // 0x1c
};

// src: PC_PDB_2019 (BGSInstancedQuestObjective)
class BGSInstancedQuestObjective
{
public:
    BGSQuestObjective* pObjective;   // 0x00
    unsigned int uiInstanceID;       // 0x08
    unsigned int eInstanceState;     // 0x0c
};

// src: PC_PDB_2019 (BSTArray)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](unsigned int uiIndex) const { return static_cast<const T*>(this->data)[uiIndex]; }
};

class PlayerCharacter
{
public:
    unsigned char pad000[0x7d8];
    BSTArray<BGSInstancedQuestObjective> ObjectiveA;   // 0x7d8 (src: PC_PDB_2019 field offset 2008)
};

// src: PC_PDB_2019 (BSTObjectArenaScrapAlloc)
class BSTObjectArenaScrapAlloc
{
public:
    ScrapHeap* pScrapHeap;
};

// src: PC_PDB_2019 (BSTObjectArena): pages of Count objects, each page followed by the next page's address
template <class T, class Allocator, unsigned int Count>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        T Buffer[Count];
        Page* pNext;
    };

    Page* pHead;           // 0x08
    Page** ppTail;         // 0x10
    Page* pCurr;           // 0x18
    Page* pAvail;          // 0x20
    T* pCurrAddPos;        // 0x28
    T* pCurrHeadPos;       // 0x30
    unsigned int uiSize;   // 0x38
};

// The objective-insertion test of the player's quest objective list: stops at the instanced
// objective at the current index and says where a new one goes.
struct FindObjectiveInsertion
{
    BSContainer::ForEachResult operator()(BGSQuestObjective* apObjective) const
    {
        if (rPlayer.ObjectiveA[ruiCurrentIndex].pObjective != apObjective || rPlayer.ObjectiveA[ruiCurrentIndex].uiInstanceID != ruiInstanceID)
            return BSContainer::FOR_EACH_CONTINUE;
        if (rpSelectedObjective->usIndex > apObjective->usIndex)
        {
            ruiInsertionIndex = ruiCurrentIndex + 1;
        }
        else
        {
            ruiInsertionIndex = ruiCurrentIndex;
            rbInsertNew = false;
        }
        return BSContainer::FOR_EACH_STOP;
    }

    const PlayerCharacter& rPlayer;
    const unsigned int& ruiCurrentIndex;
    const unsigned int& ruiInstanceID;
    BGSQuestObjective* const& rpSelectedObjective;
    unsigned int& ruiInsertionIndex;
    bool& rbInsertNew;
};

class QuestObjectiveArena : public BSTObjectArena<BGSQuestObjective*, BSTObjectArenaScrapAlloc, 32>
{
public:
    BSContainer::ForEachResult BSTObjectArena_ForEach_lambda_cf5ab2fa(const FindObjectiveInsertion& aFunctor) const;
};

// Calls the functor on each object in order until it says stop.
BSContainer::ForEachResult QuestObjectiveArena::BSTObjectArena_ForEach_lambda_cf5ab2fa(const FindObjectiveInsertion& aFunctor) const
{
    BSContainer::ForEachResult eResult = BSContainer::FOR_EACH_CONTINUE;
    Page* pPage = pHead;
    BGSQuestObjective** ppEnd = pPage->Buffer + 32;
    BGSQuestObjective** ppIter = pCurrHeadPos;
    unsigned int uiRemaining = uiSize;
    while (uiRemaining)
    {
        --uiRemaining;
        if (eResult != BSContainer::FOR_EACH_CONTINUE)
            break;
        eResult = aFunctor(*ppIter);
        ++ppIter;
        if (ppIter >= ppEnd)
        {
            pPage = pPage->pNext;
            if (pPage)
            {
                ppIter = pPage->Buffer;
                ppEnd = pPage->Buffer + 32;
            }
        }
    }
    return eResult;
}
}   // namespace ns_BSTObjectArena_ForEach_lambda_cf5ab2fa

// @f4 0x140ece640
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_f1ce30c4 {
struct Entry {
    void* key;
    void* value;
};

struct EntryList {
    Entry* data;      // 0x00
    uint32_t pad08[2];
    uint32_t size;              // 0x10

    Entry* begin() { return size == 0 ? 0 : data; }
    Entry* end() { return size == 0 ? 0 : data + size; }
};

struct Sink {
    void* a;
    void* b;
};

extern void* BSTSingletonSDMBase_pinstanceS_121;
bool FavoritesManager_DoesItemProvideComponentForFavoritedItem(void* a, void* b);
void** BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_Workshop(void* sink);

static int Visit(Entry* e, Sink* sink)
{
    int result = 1;
    if (FavoritesManager_DoesItemProvideComponentForFavoritedItem(BSTSingletonSDMBase_pinstanceS_121, e->key))
    {
        void* v = sink->b;
        void** slot = BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_Workshop(sink->a);
        if (slot)
            *slot = v;
        result = 0;
    }
    return result;
}

int BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_f1ce30c4(EntryList* list, Sink* sink)
{
    Entry* it = list->begin();
    Entry* last = list->end();
    int result = 1;
    for (; it != last; ++it)
    {
        result = Visit(it, sink);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_f1ce30c4

// @f4 0x140ece6f0
namespace ns_BGSInventoryList_ForEach_lambda_f1ce30c4 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct Collection {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_f1ce30c4(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_f1ce30c4(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_f1ce30c4 on the items under the read lock.
void Collection::BGSInventoryList_ForEach_lambda_f1ce30c4(void* argument)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_f1ce30c4(items, argument);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_f1ce30c4

// @f4 0x140ece900
namespace ns_BSTArray_ForEach_StatInventoryVisitor {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}

// src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    T* pCurrent;
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<const T> begin() const { return BSTArrayIterator<const T>(size == 0 ? 0 : static_cast<const T*>(this->data)); }
    BSTArrayIterator<const T> end() const { return BSTArrayIterator<const T>(size == 0 ? 0 : static_cast<const T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor) const;
};

class TESBoundObject;
class ExtraDataList;

// src: PC_PDB_2019 (class and member names).  Reasoned layout of a stack.
class BGSInventoryItem {
public:
    class Stack {
    public:
        enum {
            kFlag_EquippedMask = 7
        };

        uint8_t unk00[0x10];
        Stack* pNextStack;
        ExtraDataList* pExtra;
        unsigned int uiCount;
        uint8_t cFlags;
    };

    unsigned int SumStackCounts() const;

    TESBoundObject* pObject;
    Stack* pStackData;
};

// src: PC_PDB_2019 (class names)
template <int Bits, int Age>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiHandle(arHandle.uiHandle) {}

    bool operator==(const BSUntypedPointerHandle& arRhs) const { return uiHandle == arRhs.uiHandle; }
    bool operator!=(const BSUntypedPointerHandle& arRhs) const { return uiHandle != arRhs.uiHandle; }

    uint32_t uiHandle;
};

class TESObjectREFR;

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : Handle(arHandle) {}
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

// src: PC_PDB_2019 (class and member names).  Reasoned field.
class TESForm {
public:
    uint8_t unk00[0x14];
    unsigned int uiFormID;
};

extern TESForm* pPlayer_2;                 // the player character
extern const ObjectRefHandle hPlayer_2;    // the player's handle

namespace InventoryInterface {
    // src: PC_PDB_2019 (class and member names).  Reasoned field.
    class Handle {
    public:
        Handle(ObjectRefHandle ahOwner, TESBoundObject* apObject);

        unsigned int uiID;
    };

    // src: PC_PDB_2019 (class name).  Reasoned fields.
    struct CountChangedEvent {
        CountChangedEvent(unsigned int auiOwnerFormID, unsigned int auiItemID, unsigned int auiNewCount, unsigned int auiOldCount) :
            uiOwnerFormID(auiOwnerFormID), uiItemID(auiItemID), uiNewCount(auiNewCount), uiOldCount(auiOldCount)
        {
        }

        unsigned int uiOwnerFormID;
        unsigned int uiItemID;
        unsigned int uiNewCount;
        unsigned int uiOldCount;
    };
}

// InventoryInterface::Handle::~Handle (bound in the shared symbol map under another name)
void InventoryInterface_Handle_dtor(InventoryInterface::Handle* apHandle);

// src: PC_PDB_2019 (class and member names)
template <class Event>
class BSTEventSource {
public:
    void Notify(const Event& arEvent);
};

// src: PC_PDB_2019 (class name).  Reasoned field.
class BGSInventoryInterface {
public:
    uint8_t unk00[0x08];
    BSTEventSource<InventoryInterface::CountChangedEvent> kCountChangedSource;
};

extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_49;   // BGSInventoryInterface::pinstanceS

// Reports every item the player holds as a count change.  src: PC_PDB_2019 (class name)
class StatInventoryVisitor {
public:
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem)
    {
        InventoryInterface::Handle kHandle(hPlayer_2, arItem.pObject);
        const unsigned int uiOwnerFormID = pPlayer_2->uiFormID;
        InventoryInterface::CountChangedEvent kEvent(uiOwnerFormID, kHandle.uiID, arItem.SumStackCounts(), 0);
        BSTSingletonSDMBase_pinstanceS_49->kCountChangedSource.Notify(kEvent);
        InventoryInterface_Handle_dtor(&kHandle);
        return BSContainer::Continue;
    }
};

// src: PC_PDB_2019 0x140ece900
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor) const
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    auto current = begin();
    const auto last = end();
    while (current != last) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
        ++current;
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach(StatInventoryVisitor&) const;
}   // namespace ns_BSTArray_ForEach_StatInventoryVisitor

// @f4 0x140ece9c0
namespace ns_BGSInventoryList_ForEach_StatInventoryVisitor {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct Collection {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_StatInventoryVisitor(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_StatInventoryVisitor(void* items, void* argument) throw();

// Run BSTArray_ForEach_StatInventoryVisitor on the items under the read lock.
void Collection::BGSInventoryList_ForEach_StatInventoryVisitor(void* argument)
{
    ReadLockGuard guard(&lock);
    BSTArray_ForEach_StatInventoryVisitor(items, argument);
}
}   // namespace ns_BGSInventoryList_ForEach_StatInventoryVisitor

// @f4 0x140ecea10
namespace ns_MagicTarget_ForEachActiveEffect_lambda_247a5d98 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void BSTArray_ForEach_lambda_247a5d98(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget_ForEachActiveEffect_lambda_247a5d98(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        BSTArray_ForEach_lambda_247a5d98(node, arg);
        --node->busy;
    }
}
}   // namespace ns_MagicTarget_ForEachActiveEffect_lambda_247a5d98

// @f4 0x140eced80
namespace ns_GridCellArray_ForEachAttachedCell_lambda_09d1b657 {
// GridCellArray_ForEachAttachedCell_lambda_09d1b657: walks every cell of a square grid, column by column, and hands each occupant of kind 8 to lambda_09d1b657_operator_call
// with the visitor, as long as it answers 1. When a start occupant is given, the walk begins at it (the occupants
// before it are passed over). Returns the last answer, 1 when the grid is empty. The grid, its occupants and the
// visitor are private stand-ins in own words.

struct Occupant
{
    uint8_t unknown000[0x44];
    uint8_t kind;
};

struct Grid
{
    uint8_t unknown000[0x10];
    uint32_t dimension;
};

class Visitor;

Occupant** GridCellArray_Get(Grid* grid, uint32_t column, uint32_t row);
uint32_t lambda_09d1b657_operator_call(Visitor* visitor, Occupant* occupant);

uint32_t GridCellArray_ForEachAttachedCell_lambda_09d1b657(Grid* grid, Visitor* visitor, Occupant* start)
{
    uint32_t result = 1;
    for (uint32_t column = 0; column < grid->dimension && result == 1; ++column)
    {
        for (uint32_t row = 0; row < grid->dimension && result == 1; ++row)
        {
            Occupant* occupant = *GridCellArray_Get(grid, column, row);
            if (occupant && occupant->kind == 8)
            {
                if (start)
                {
                    if (start != occupant)
                        continue;
                    start = 0;
                }
                result = lambda_09d1b657_operator_call(visitor, occupant);
            }
        }
    }
    return result;
}
}   // namespace ns_GridCellArray_ForEachAttachedCell_lambda_09d1b657

// @f4 0x140ecee30
namespace ns_GridCellArray_ForEachAttachedCell_lambda_b3adb1ec {
uint64_t GridCellArray_Get(uint64_t, uint32_t, uint32_t);
void TESObjectCELL_QueueReferences(uint64_t, uint64_t);
void TESObjectCELL_QueueGrassData(uint64_t);

uint64_t GridCellArray_ForEachAttachedCell_lambda_b3adb1ec(int64_t argument1,uint64_t argument2,int64_t argument3)

{
  int64_t value1;
  uint32_t value2;
  int64_t *value3;
  uint32_t value4;
  uint32_t value5;

  value2 = *(uint32_t *)(argument1 + 0x10);
  value5 = 0;
  if (value2 != 0) {
    do {
      value4 = 0;
      if (value2 != 0) {
        do {
          value3 = (int64_t *)GridCellArray_Get((uint64_t)(argument1),(uint32_t)(value5),(uint32_t)(value4));
          value1 = *value3;
          if ((value1 != 0) && (*(char *)(value1 + 0x44) == '\b')) {
            if (argument3 != 0) {
              if (argument3 != value1) goto finish;
              argument3 = 0;
            }
            TESObjectCELL_QueueReferences((uint64_t)(value1),(uint64_t)(0));
            TESObjectCELL_QueueGrassData((uint64_t)(value1));
          }
finish:
          value4 = value4 + 1;
        } while (value4 < *(uint32_t *)(argument1 + 0x10));
      }
      value2 = *(uint32_t *)(argument1 + 0x10);
      value5 = value5 + 1;
    } while (value5 < value2);
  }
  return 1;
}
}   // namespace ns_GridCellArray_ForEachAttachedCell_lambda_b3adb1ec

// @f4 0x140eceee0
namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_8d8ba3eb_lambda_0a768029 {
struct ItemList;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ItemList** begin() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data); }
    ItemList** end() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data) + base.size; }
};

struct ItemList {
    void* field_00[4];
    ItemArray entries;
    uint32_t flags;
    uint32_t field_3c;
    Key* key;

    bool IsNotFlagged() const { return ((~(flags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t BGSEquipSlot_ForEachBaseSlot_lambda_8d8ba3eb_lambda_0a768029(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = BGSEquipSlot_ForEachBaseSlot_lambda_8d8ba3eb_lambda_0a768029(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_8d8ba3eb_lambda_0a768029

// @f4 0x140ecf290
namespace ns_NiNode_ForEachChild_lambda_3ab28a41 {
struct Node
{
    char pad[0x128];
    void** children;        // 0x128
    uint16_t pad130;
    uint16_t childCount;    // 0x132
};

struct Args
{
    void* a;
    void** b;
    void** c;
    void** d;
};

void PlayerCharacter_Generate1stTo3rdBoneMap(void* a, void* child, void* b, void* c, void* d);

int NiNode_ForEachChild_lambda_3ab28a41(Node* node, Args* args)
{
    uint32_t i = 0;
    bool done = false;
    while (!done)
    {
        if (i >= node->childCount)
            done = true;
        else
        {
            void* child = node->children[i];
            if (child)
                PlayerCharacter_Generate1stTo3rdBoneMap(args->a, child, *args->b, *args->c, *args->d);
            ++i;
        }
    }
    return 1;
}
}   // namespace ns_NiNode_ForEachChild_lambda_3ab28a41

// @f4 0x140ecf360
namespace ns_CombatManager_ForEachCombatGroupTargetingActor_CombatingAGuardFunctor {
struct Item;
struct Arg;
struct Target;

bool CombatGroup_IsTarget(Item* item, Arg* arg);
int CombatingAGuardFunctor_operator_call(Target* target, Item* item);

class Holder {
public:
    int Visit(Target* target, Arg* arg);

    uint8_t pad0[0x10];
    Item** items;
    uint16_t pad2;
    uint16_t count;
};

int Holder::Visit(Target* target, Arg* arg)
{
    int result = 1;
    for (uint32_t i = 0; i < count; i++)
    {
        if (result != 1)
        {
            break;
        }
        Item* item = items[i];
        if (item && CombatGroup_IsTarget(item, arg))
        {
            result = CombatingAGuardFunctor_operator_call(target, item);
        }
        else
        {
            result = 1;
        }
    }
    return result;
}
}   // namespace ns_CombatManager_ForEachCombatGroupTargetingActor_CombatingAGuardFunctor

// @f4 0x140ecf3f0
namespace ns_CombatManager_ForEachCombatGroupTargetingActor_lambda_22a6eea3 {
struct Actor;
struct PlayerCharacter;
extern PlayerCharacter* pPlayer_2;

struct QuestTarget;
bool CombatGroup_IsTarget(QuestTarget* target, void* data);
int32_t CombatGroup_ForEachMemberT_lambda_620b808c(QuestTarget* target, void* out, uint32_t flags);
void CombatGroup_RemoveTarget_Actor(QuestTarget* target, PlayerCharacter* player);

struct TargetArray {
    QuestTarget* GetAt(uint32_t index) const { return data[index]; }
    uint16_t GetSize() const { return size; }

    void* vtable;
    QuestTarget** data;
    uint16_t capacity;
    uint16_t size;
};

struct TargetOwner {
    uint32_t CombatManager_ForEachCombatGroupTargetingActor_lambda_22a6eea3(void* data);

    uint64_t unk00;
    TargetArray targets;
};

// Updates every target that accepts the data and has a valid location.
uint32_t TargetOwner::CombatManager_ForEachCombatGroupTargetingActor_lambda_22a6eea3(void* data) {
    for (uint32_t i = 0; i < targets.GetSize(); ++i) {
        QuestTarget* target = targets.GetAt(i);
        if (target && CombatGroup_IsTarget(target, data)) {
            uint8_t location[8];
            if (CombatGroup_ForEachMemberT_lambda_620b808c(target, location, 0)) {
                CombatGroup_RemoveTarget_Actor(target, pPlayer_2);
            }
        }
    }
    return 1;
}
}   // namespace ns_CombatManager_ForEachCombatGroupTargetingActor_lambda_22a6eea3

// @f4 0x140ecf480
namespace ns_TESContainer_ForEachContainerObject_lambda_1027b657 {
struct Rec24 { uint32_t count; uint32_t flagsB; void* value; };
struct Sink { void* slot; void* target; };
struct Dest { void* first; Sink* sink; };
struct Pair { Dest* dest; Dest* extra; };
struct RecArray { void* vtbl; Rec24** data; uint32_t size; };

extern void* BSTSingletonSDMBase_pinstanceS_121;
bool FavoritesManager_DoesItemProvideComponentForFavoritedItem(void* a, void* b);
void** BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_Workshop(void* a);

static uint32_t StepRec(Rec24* e, Pair* pr)
{
    uint32_t r = 1;
    if (e) {
        uint32_t n = e->count;
        Dest* d = pr->dest;
        *(void**)d = e->value;
        if (d->sink) {
            if (n < 1) n = 1;
            *(uint32_t*)((char*)d->sink + 0x20) = n;
        }
        void* key = *(void**)pr->dest;
        Dest* x = pr->extra;
        if (FavoritesManager_DoesItemProvideComponentForFavoritedItem(BSTSingletonSDMBase_pinstanceS_121, key)) {
            void* t = *(void**)x;
            void* v = *((void**)x + 1);
            void** p = BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_Workshop(t);
            if (p) *p = v;
            r = 0;
        }
    }
    return r;
}

uint32_t TESContainer_ForEachContainerObject_lambda_1027b657(RecArray* arr, Pair* pr)
{
    uint32_t result = 1;
    for (uint32_t i = 0; i < arr->size; ++i) {
        result = StepRec(arr->data[i], pr);
        if (result != 1) i = arr->size;
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_1027b657

// @f4 0x140ecf550
namespace ns_TESContainer_ForEachContainerObject_lambda_1a84d0e7 {
// addr: 0x140ecf550
// src: PC_PDB_2019 0x140ecf550
// src: public symbol name, PC_PDB_2019 0x140ecf550
// TESContainer::ForEachContainerObject for a functor that records each object
// into an inventory entry and sums stack counts of matching form types.

struct ContainerObject {
    uint32_t iCount;
    void* pObj;
};

struct StackData {
    uint8_t pad[0x20];
    uint32_t uiCount;
};

struct Form {
    uint8_t pad[0x1A];
    uint8_t eType;
};

struct InventoryItemData {
    Form* pObject;
    StackData* pStack;
};

struct BGSInventoryItem : InventoryItemData {
    uint32_t SumStackCounts() const;
};

struct TypeRef {
    uint32_t* pType;
    uint32_t* pTotal;
};

struct ContainerFunc {
    BGSInventoryItem* pItem;
    TypeRef* pRef;
};

struct TESContainer_140ecf550 {
    void* vtbl;
    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;
};

uint32_t TESContainer_ForEachContainerObject_lambda_1a84d0e7(TESContainer_140ecf550* self, ContainerFunc& arFunc) {
    for (uint32_t i = 0; i < self->uiNumContainerObjects; ++i) {
        ContainerObject* pObject = self->pContainerObjectsA[i];
        if (pObject) {
            uint32_t uiCount = pObject->iCount;
            BGSInventoryItem* pItem = arFunc.pItem;
            pItem->pObject = (Form*)pObject->pObj;
            if (pItem->pStack) pItem->pStack->uiCount = uiCount < 1u ? 1u : uiCount;
            BGSInventoryItem* p2 = arFunc.pItem;
            TypeRef* pRef = arFunc.pRef;
            if (p2->pObject && p2->pObject->eType == *pRef->pType)
                *pRef->pTotal += p2->SumStackCounts();
        }
    }
    return 1;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_1a84d0e7

// @f4 0x140ecf600
namespace ns_TESContainer_ForEachContainerObject_lambda_b3337e21 {
class TESBoundObject;
class TESObjectREFR;

template <int iFreeListBits, int iRefCountBits>
class BSUntypedPointerHandle
{
public:
    unsigned int iBits;
};

template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) { this->iBits = arHandle.iBits; }
};

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

namespace InventoryInterface
{
    struct CountChangedEvent
    {
        CountChangedEvent(unsigned int auiInventoryOwnerID, unsigned int auiItemID, int aiNewCount, int aiOldCount) :
            uiInventoryOwnerID(auiInventoryOwnerID), uiItemID(auiItemID), iNewCount(aiNewCount), iOldCount(aiOldCount)
        {
        }

        unsigned int uiInventoryOwnerID;
        unsigned int uiItemID;
        int iNewCount;
        int iOldCount;
    };

    class Handle
    {
    public:
        Handle(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > aOwner, TESBoundObject* apObject) throw();
        ~Handle() throw();

        unsigned int uiID;
    };
}

template <class T>
class BSTEventSource
{
public:
    void Notify(const T& arEvent) throw();
};

class BGSInventoryInterface
{
public:
    unsigned char pad0[8];
    BSTEventSource<InventoryInterface::CountChangedEvent> CountChangedEventSource;

};

extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_49;

class BGSInventoryItem
{
public:
    struct Stack
    {
        unsigned char pad0[0x20];
        unsigned int uiCount;
    };

    unsigned int SumStackCounts() const throw();

    TESBoundObject* pObject;
    Stack* spStackData;
};

struct ContainerObject
{
    int i_count;
    TESBoundObject* pObj;
    void* pItemExtra;
};

class BaseFormComponentStandIn
{
public:
    void* pVTable;
};

extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hPlayer_2;
extern TESForm* pPlayer_2;

struct NotifyPlayerItemCounts
{
    BGSInventoryItem* pItem;

    BSContainer::ForEachResult operator()(ContainerObject* apObject) const
    {
        const unsigned int uiCount = apObject->i_count;
        BGSInventoryItem& item = *pItem;
        item.pObject = apObject->pObj;
        if (item.spStackData)
            item.spStackData->uiCount = uiCount < 1 ? 1 : uiCount;

        const BGSInventoryItem& rItem = *pItem;
        InventoryInterface::Handle handle(hPlayer_2, rItem.pObject);
        const unsigned int uiOwnerID = pPlayer_2->iFormID;
        InventoryInterface::CountChangedEvent event(uiOwnerID, handle.uiID, rItem.SumStackCounts(), 0);
        BSTSingletonSDMBase_pinstanceS_49->CountChangedEventSource.Notify(event);
        return BSContainer::kContinue;
    }
};

class TESContainer : public BaseFormComponentStandIn
{
public:
    BSContainer::ForEachResult ForEachContainerObject(const NotifyPlayerItemCounts& arFunc);

    ContainerObject** pContainerObjectsA;
    unsigned int uiNumContainerObjects;
};

// Applies the functor to each container object until it asks to stop.
BSContainer::ForEachResult TESContainer::ForEachContainerObject(const NotifyPlayerItemCounts& arFunc)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (unsigned int i = 0; i < uiNumContainerObjects && eResult == BSContainer::kContinue; ++i) {
        ContainerObject* pObject = pContainerObjectsA[i];
        if (pObject)
            eResult = arFunc(pObject);
    }
    return eResult;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_b3337e21

// @f4 0x140ecf7d0
namespace ns_AIProcess_ForEachEquippedItem_lambda_65b6c220 {
// src: PC_PDB_2019 0x140ecf7d0
// AIProcess::ForEachEquippedItem<lambda> (Game/AI/PlayerCharacter.cpp): under the equipped-items lock, calls the
// functor for each equipped item of the given form type. This instance is the player's muzzle flash update, which
// advances the muzzle flash of every equipped weapon. Defined under its placeholder name: the lambda's type cannot be
// named in source.

class TESObjectREFR;

// src: PC_PDB_2019
namespace BSContainer
{
    enum ForEachResult
    {
        kStop,
        kContinue
    };
}

// src: PC_PDB_2019 (TESForm, reduced)
class TESForm
{
public:
    char unk00[0x1a];
    unsigned char formType;         // 1a
};

// src: PC_PDB_2019 (MuzzleFlash)
class MuzzleFlash
{
public:
    void Update(float afDelta, TESObjectREFR* apRef);
};

// src: PC_PDB_2019 (EquippedItemData, reduced)
class EquippedItemData
{
public:
    char unk00[0x28];
    MuzzleFlash* pMuzzleFlash;      // 28
};

// src: PC_PDB_2019 (EquippedItem, reduced)
struct EquippedItem
{
    TESForm* pItem;                 // 00
    char unk08[0x20 - 0x08];
    EquippedItemData* pData;        // 20
};

// src: PC_PDB_2019 (BSTArray<EquippedItem>, reduced)
struct EquippedItemArray
{
    struct Allocator
    {
        EquippedItem* data;         // 00
        unsigned int capacity;      // 08
    };

    Allocator allocator;            // 00
    unsigned int size;              // 10
};

// The captures of the player's muzzle flash update: the frame time and the player.
struct MuzzleFlashUpdateArgs
{
    const float& fDelta;            // 00
    TESObjectREFR* pRef;            // 08
};

// The lambda's closure: the update arguments, captured by reference through the enclosing lambda.
struct MuzzleFlashUpdateOuter
{
    const MuzzleFlashUpdateArgs& rArgs;
};

struct MuzzleFlashUpdateFunctor
{
    void operator()(const EquippedItem& arItem) const
    {
        MuzzleFlash* pMuzzleFlash = arItem.pData->pMuzzleFlash;
        if (pMuzzleFlash)
            pMuzzleFlash->Update(rOuter.rArgs.fDelta, rOuter.rArgs.pRef);
    }

    const MuzzleFlashUpdateOuter& rOuter;
};

class AIProcess;

// AIProcess::GetEquippedItemArray (the lock overload and the array overload; bound under the same name, so called by address).
BSSpinLock* AIProcess_GetEquippedItemArrayLock(const AIProcess* apProcess);
const EquippedItemArray* AIProcess_GetEquippedItemArray(const AIProcess* apProcess);

BSContainer::ForEachResult AIProcess_ForEachEquippedItem_lambda_65b6c220(const AIProcess* apProcess, unsigned char aeFormType, const MuzzleFlashUpdateFunctor& arFunctor)
{
    BSSpinLock* pLock = AIProcess_GetEquippedItemArrayLock(apProcess);
    if (pLock)
        pLock->Lock();
    const EquippedItemArray* pArray = AIProcess_GetEquippedItemArray(apProcess);
    if (pArray)
    {
        EquippedItem* pIter = !pArray->size ? 0 : pArray->allocator.data;
        EquippedItem* pEnd = !pArray->size ? 0 : pArray->allocator.data + pArray->size;
        for (; pIter != pEnd; ++pIter)
        {
            if (pIter->pItem->formType == aeFormType)
                arFunctor(*pIter);
        }
    }
    if (pLock)
        pLock->Unlock();
    return BSContainer::kContinue;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_65b6c220

// @f4 0x140ecf8d0
namespace ns_AIProcess_ForEachEquippedItem_lambda_8f10229b {
struct FlagValue;
struct PointerPair {
    FlagValue* first;
    void* second;
};

struct FlagValue {
    uint8_t value;
    FlagValue(bool flag) : value(flag ? 1 : 0) {}
};

BSSpinLock* AIProcess_GetEquippedItemArrayLock(void* object);
void* AIProcess_GetEquippedItemArray(void* object);
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_ffecb75a(void* object, PointerPair* pair);

uint32_t AIProcess_ForEachEquippedItem_lambda_8f10229b(void* object, FlagValue flag, void* input)
{
    BSSpinLock* lock = AIProcess_GetEquippedItemArrayLock(object);
    if (lock) {
        BSSpinLock_Lock(lock, NULL);
    }
    uint32_t result;
    void* target = AIProcess_GetEquippedItemArray(object);
    if (target) {
        PointerPair pair = { &flag, input };
        result = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_ffecb75a(target, &pair);
    } else {
        result = 1;
    }
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_8f10229b

// @f4 0x140ecf980
namespace ns_AIProcess_ForEachEquippedItem_lambda_bb364c99 {
// src: PC_PDB_2019 0x140ecf980
// AIProcess::ForEachEquippedItem<lambda> (Game/AI/PlayerCharacter.cpp): under the equipped-items lock, calls the
// functor for each equipped item of the given form type. This instance is the player's muzzle flash update, which
// advances the muzzle flash of every equipped weapon. Defined under its placeholder name: the lambda's type cannot be
// named in source.

class TESObjectREFR;

// src: PC_PDB_2019
namespace BSContainer
{
    enum ForEachResult
    {
        kStop,
        kContinue
    };
}

// src: PC_PDB_2019 (TESForm, reduced)
class TESForm
{
public:
    char unk00[0x1a];
    unsigned char formType;         // 1a
};

// src: PC_PDB_2019 (MuzzleFlash)
class MuzzleFlash
{
public:
    void Update(float afDelta, TESObjectREFR* apRef);
};

// src: PC_PDB_2019 (EquippedItemData, reduced)
class EquippedItemData
{
public:
    char unk00[0x28];
    MuzzleFlash* pMuzzleFlash;      // 28
};

// src: PC_PDB_2019 (EquippedItem, reduced)
struct EquippedItem
{
    TESForm* pItem;                 // 00
    char unk08[0x20 - 0x08];
    EquippedItemData* pData;        // 20
};

// src: PC_PDB_2019 (BSTArray<EquippedItem>)
struct EquippedItemArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

// The captures of the player's muzzle flash update: the frame time and the player.
struct MuzzleFlashUpdateArgs
{
    const float& fDelta;            // 00
    TESObjectREFR* pRef;            // 08
};

// The lambda's closure: the update arguments, captured by reference through the enclosing lambda.
struct MuzzleFlashUpdateOuter
{
    const MuzzleFlashUpdateArgs& rArgs;
};

struct MuzzleFlashUpdateFunctor
{
    void operator()(const EquippedItem& arItem) const
    {
        MuzzleFlash* pMuzzleFlash = arItem.pData->pMuzzleFlash;
        if (pMuzzleFlash)
            pMuzzleFlash->Update(rOuter.rArgs.fDelta, rOuter.rArgs.pRef);
    }

    const MuzzleFlashUpdateOuter& rOuter;
};

class AIProcess;

// AIProcess::GetEquippedItemArray (the lock overload and the array overload; bound under the same name, so called by address).
BSSpinLock* AIProcess_GetEquippedItemArrayLock(const AIProcess* apProcess);
const EquippedItemArray* AIProcess_GetEquippedItemArray(const AIProcess* apProcess);

BSContainer::ForEachResult AIProcess_ForEachEquippedItem_lambda_bb364c99(const AIProcess* apProcess, unsigned char aeFormType, const MuzzleFlashUpdateFunctor& arFunctor)
{
    BSSpinLock* pLock = AIProcess_GetEquippedItemArrayLock(apProcess);
    if (pLock)
        pLock->Lock();
    const EquippedItemArray* pArray = AIProcess_GetEquippedItemArray(apProcess);
    if (pArray)
    {
        EquippedItem* pIter = !pArray->size ? 0 : static_cast<EquippedItem*>(pArray->data);
        EquippedItem* pEnd = !pArray->size ? 0 : static_cast<EquippedItem*>(pArray->data) + pArray->size;
        for (; pIter != pEnd; ++pIter)
        {
            if (pIter->pItem->formType == aeFormType)
                arFunctor(*pIter);
        }
    }
    if (pLock)
        pLock->Unlock();
    return BSContainer::kContinue;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_bb364c99

// @f4 0x140ecfa80
namespace ns_AIProcess_ForEachEquippedItem_lambda_d835c3fd {
struct EntryTarget {
    char field_00[0x1a];
    uint8_t kind;
};

struct ListEntry {
    EntryTarget* target;
    char field_08[0x20];
};

// A BSTArray<ListEntry> laid out as the engine's arrays are.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ListEntry* begin() const {
        return base.size == 0 ? 0 : static_cast<ListEntry*>(allocator.data);
    }
    ListEntry* end() const {
        return base.size == 0 ? 0 : static_cast<ListEntry*>(allocator.data) + base.size;
    }
};

BSSpinLock* AIProcess_GetEquippedItemArrayLock(void* container);
EntryArray* AIProcess_GetEquippedItemArray(void* container);
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* target, ListEntry* entry);

int AIProcess_ForEachEquippedItem_lambda_d835c3fd(void* container, uint8_t kind, void* const* context)
{
    BSSpinLock* lock = AIProcess_GetEquippedItemArrayLock(container);
    if (lock) {
        BSSpinLock_Lock(lock, NULL);
    }
    EntryArray* entries = AIProcess_GetEquippedItemArray(container);
    if (entries) {
        for (ListEntry& entry : *entries) {
            if (entry.target->kind == kind) {
                BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*context, &entry);
            }
        }
    }
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        uint32_t newCount = lockCount - 1;
        if (newCount == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
            return newCount + 1;
        }
        _InterlockedDecrement((long*)&lock->lockCount);
    }
    return 1;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_d835c3fd

// @f4 0x140ecfc20
namespace ns_AIProcess_ForEachEquippedItem_lambda_f601dcb3 {
// addr: 0x140e676f0
// src: PC_PDB_2019 0x140e676f0
// src: public symbol name, PC_PDB_2019 0x140e676f0
// AIProcess::ForEachEquippedItem<lambda>(aeFormType, arFunctor): walks the equipped
// items under the equip lock and calls the functor for every item of the given form type.

struct EquippedItemInfo {
    uint8_t unknown00[0x1a];
    uint8_t formType;
};

struct EquippedItem {
    EquippedItemInfo* pInfo;
    uint8_t unknown08[0x20];
};

struct EquippedItemArray {
    EquippedItem* pData;
    uint32_t uiCapacity;
    uint32_t pad0c;
    uint32_t uiSize;
};

struct Functor;
struct AIProcess_140e676f0;

uint32_t lambda_f601dcb3_operator_call(const Functor& arFunctor, EquippedItem* apItem);
BSSpinLock* AIProcess_GetEquippedItemArrayLock(const AIProcess_140e676f0* apProcess);
EquippedItemArray* AIProcess_GetEquippedItemArray(const AIProcess_140e676f0* apProcess);

uint32_t AIProcess_ForEachEquippedItem_lambda_f601dcb3(const AIProcess_140e676f0* apProcess, uint8_t aeFormType, const Functor& arFunctor)
{
    BSSpinLock* pLock = AIProcess_GetEquippedItemArrayLock(apProcess);
    if (pLock)
        pLock->Lock();
    EquippedItemArray* pArray = AIProcess_GetEquippedItemArray(apProcess);
    uint32_t eResult;
    if (!pArray) {
        eResult = 1;
    } else {
        eResult = 1;
        EquippedItem* pIter = 0;
        if (pArray->uiSize)
            pIter = pArray->pData;
        EquippedItem* pEnd = !pArray->uiSize ? 0 : pArray->pData + pArray->uiSize;
        for (; pIter != pEnd; ++pIter) {
            if (pIter->pInfo->formType == aeFormType) {
                eResult = lambda_f601dcb3_operator_call(arFunctor, pIter);
                if (eResult != 1)
                    break;
            } else {
                eResult = 1;
            }
        }
    }
    if (pLock)
        pLock->Unlock();
    return eResult;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_f601dcb3

// @f4 0x140ecfd10
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_12f48140 {
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem_lambda_65b6c220(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon_lambda_12f48140(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem_lambda_65b6c220(process, 0x2b, &slot);
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_12f48140

// @f4 0x140ecfd30
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_2e48f3f6 {
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem_lambda_bb364c99(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon_lambda_2e48f3f6(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem_lambda_bb364c99(process, 0x2b, &slot);
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_2e48f3f6

// @f4 0x140ecfd50
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_382ea6cf {
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem_lambda_dce27d52(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon_lambda_382ea6cf(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem_lambda_dce27d52(process, 0x2b, &slot);
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_382ea6cf

// @f4 0x140ecfd70
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_4c0ecf2a {
// Stand-in (Q5 flagged until include/ has the class).
class Rel {
public:
    uint32_t f00;       // +0x00
    long refc;          // +0x04
};

extern void* AIProcess_GetEquippedItemArrayLock(void*);
extern void BSSpinLock_Lock(void*, int);
extern void* AIProcess_GetEquippedItemArray(void*);
extern int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_ffecb75a(void*, void**);

int AIProcess_ForEachEquippedWeapon_lambda_4c0ecf2a(Rel* self, void* p2)
{
    void* q = p2;
    char c = '+';
    Rel* obj = (Rel*)AIProcess_GetEquippedItemArrayLock(self);
    if (obj) {
        BSSpinLock_Lock(obj, 0);
    }
    int res;
    void* t = AIProcess_GetEquippedItemArray(self);
    if (t) {
        void* pr[2] = { &c, &q };
        res = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_ffecb75a(t, pr);
    } else {
        res = 1;
    }
    if (obj) {
        long old = obj->refc;
        long nw = old - 1;
        if (nw == 0) {
            obj->f00 = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&obj->refc, 0, old);
        } else {
            _InterlockedDecrement(&obj->refc);
        }
    }
    return res;
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_4c0ecf2a

// @f4 0x140ecfe10
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_a463d1e9 {
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem_lambda_3ca1d188(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon_lambda_a463d1e9(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem_lambda_3ca1d188(process, 0x2b, &slot);
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_a463d1e9

// @f4 0x140ecfe30
namespace ns_ProcessLists_ForEachHighActor_lambda_e5433ec1 {
struct Arg;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x40.  src: reasoned name
struct Owner {
    char unknown000[0x40];
    Member member;

    void ProcessLists_ForEachHighActor_lambda_e5433ec1(Arg* arg);
};

void BSTArray_ForEach_lambda_5f30213e(Member* member, Arg** arg);

// Hands the member a copy of the argument by address.
void Owner::ProcessLists_ForEachHighActor_lambda_e5433ec1(Arg* arg)
{
    Arg* copy = arg;
    BSTArray_ForEach_lambda_5f30213e(&member, &copy);
}
}   // namespace ns_ProcessLists_ForEachHighActor_lambda_e5433ec1

// @f4 0x140ecfe50
namespace ns_BSTScatterTableBase_ForEachImpl_PlayerCharacter {
// src: PDB 1.10.155 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
struct VatsTargetHandle {
	unsigned int iBits;  // 00
};

// src: PDB 1.10.155 (BSTSmartPointer<VatsEffectTarget,BSTSmartPointerIntrusiveRefCount>)
struct VatsEffectTargetPtr {
	void* pTarget;  // 00
};

// src: PDB 1.10.155 (BSTScatterTableEntry<...>)
struct VatsTargetEntry {
	VatsTargetHandle Key;        // 00
	VatsEffectTargetPtr Value;   // 08
	VatsTargetEntry* pNext;      // 10
};

// src: PDB 1.10.155 (BSTScatterTableBase<...>)
struct VatsTargetScatterTable {
	unsigned char gap00[4];      // 00
	unsigned int uiSize;         // 04
	unsigned char gap08[0x18];   // 08
	VatsTargetEntry* pTable;     // 20
};

// src: PDB 1.10.155 (BSTHashMapBase<...>)
struct VatsTargetScatterMap {
	unsigned char gap00[8];      // 00
	VatsTargetScatterTable table;  // 08
};

// src: PDB 1.10.155 (BSTHashMapBase<...>::CopyKV<...>)
struct VatsTargetCopyFunctor {
	VatsTargetScatterMap* pTarget;  // 00
};

// src: PDB 1.10.155 (BSTScatterTableKernel<...>::NoOpPreviousValueFunctor)
struct NoOpPreviousValueFunctor {
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned int* pResult, unsigned int uiData, unsigned int uiSeed);  // BSCRC32::GenerateCRC
bool BSTScatterTableKernel_SetAt_PlayerCharacter_7(VatsTargetScatterTable* table, VatsTargetEntry* pEntries, unsigned int uiHash,
                   const VatsTargetHandle* aKey, VatsEffectTargetPtr* aValue,
                   NoOpPreviousValueFunctor* previousValue);  // SetAt
void BSTScatterTableBase_Rehash_PlayerCharacter_7(VatsTargetScatterTable* table);            // Rehash

struct ScatterIterator {
	VatsTargetEntry* entry;  // 00
	VatsTargetEntry* stop;   // 08

	ScatterIterator() : entry(nullptr), stop(nullptr) {}

	void seek()
	{
		while (keepSeeking(entry, stop))
			++entry;
	}

private:
	static bool keepSeeking(VatsTargetEntry* current, VatsTargetEntry* stop)
	{
		return current < stop && current->pNext == nullptr;
	}
};

static ScatterIterator tableBegin(VatsTargetScatterTable* table)
{
	VatsTargetEntry* entries = table->pTable;
	ScatterIterator it;
	if (entries != nullptr) {
		it.entry = entries;
		it.stop = entries + table->uiSize;
		it.seek();
	}
	return it;
}

static ScatterIterator tableEnd(VatsTargetScatterTable* table)
{
	VatsTargetEntry* entries = table->pTable;
	ScatterIterator it;
	if (entries != nullptr) {
		it.entry = entries + table->uiSize;
		it.stop = it.entry;
	}
	return it;
}

// Copies every occupied entry of the source table into the target map.
void BSTScatterTableBase_ForEachImpl_PlayerCharacter(VatsTargetScatterTable* table, const VatsTargetCopyFunctor* aFunctor)
{
	ScatterIterator current = tableBegin(table);
	ScatterIterator last = tableEnd(table);
	VatsTargetHandle aKey;
	unsigned int aiCRC;
	unsigned int uiHash;
	NoOpPreviousValueFunctor previous;
	for (;;) {
		if (current.entry == last.entry)
			break;
		aKey = current.entry->Key;
		VatsTargetScatterTable* dest = &aFunctor->pTarget->table;
		VatsEffectTargetPtr* aValue = &current.entry->Value;
		BSCRC32_GenerateCRC_u_int_u_int_u_int(&aiCRC, aKey.iBits, 0);
		uiHash = aiCRC;
		while (!BSTScatterTableKernel_SetAt_PlayerCharacter_7(dest, dest->pTable, uiHash, &aKey, aValue, &previous))
			BSTScatterTableBase_Rehash_PlayerCharacter_7(dest);
		do {
			++current.entry;
		} while (current.entry < current.stop && current.entry->pNext == nullptr);
	}
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_PlayerCharacter

// @f4 0x140ecff90
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_093ec977 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// When a say-once topic was last said.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (12 bytes)
struct SayOnceTimeStampStruct {
    uint32_t data[3];
};

// A hash table: topic ids to their last times.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class SayOnceTable {
public:
    struct Entry {
        uint32_t key;
        SayOnceTimeStampStruct value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_093ec977db1ba9adb2da2755132eb589_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_lambda_093ec977(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_093ec977db1ba9adb2da2755132eb589_: the work done on each entry (its type has no name in C++).
struct Work093ec977 {
    // _lambda_093ec977db1ba9adb2da2755132eb589_::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult lambda_093ec977_operator_call(uint32_t& key, SayOnceTimeStampStruct& value);

    BSContainer::ForEachResult operator()(uint32_t& key, SayOnceTimeStampStruct& value) { return lambda_093ec977_operator_call(key, value); }
};

// Calls the functor on each used entry until it says to stop.
template <>
void SayOnceTable::BSTScatterTableBase_ForEachImpl_lambda_093ec977<Work093ec977>(Work093ec977& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_093ec977

// @f4 0x140ed1090
namespace ns_BSTScatterTableKernel_GetAt_PlayerCharacter_2 {
struct BucketNode {
    unsigned long long key;                   // +0x00
    unsigned long long value;                 // +0x08
    BucketNode* next;                         // +0x10
};

struct HashMapCtl {
    unsigned int f0;                          // +0x00
    unsigned int bucketCount;                 // +0x04
    unsigned int pad0;                        // +0x08
    unsigned int pad1;                        // +0x0c
    BucketNode* end;                          // +0x10
};

bool BSTScatterTableKernel_GetAt_PlayerCharacter_2(HashMapCtl* map, BucketNode** table, unsigned int want,
                   const unsigned long long* keyp, unsigned long long* outValue)
{
    BucketNode* hit = NULL;
    if (table != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & want);
        BucketNode* nd = (BucketNode*)((unsigned char*)table + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *keyp;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *outValue = hit->value;
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_PlayerCharacter_2

// @f4 0x140ed1100
namespace ns_BSTScatterTableKernel_GetAt_PlayerCharacter_3 {
struct HashEntry
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int free;
    unsigned int pad0C;
    HashEntry* sentinel;
};

bool BSTScatterTableKernel_GetAt_PlayerCharacter_3(HashTable* table, HashEntry* entries, unsigned int hash, const unsigned int* key)
{
    HashEntry* found = 0;
    HashEntry* entry;
    if (entries) {
        entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next != 0) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_PlayerCharacter_3

// @f4 0x140ed1160
namespace ns_BSTScatterTableKernel_GetAt_PlayerCharacter_4 {
struct HashEntry
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int free;
    unsigned int pad0C;
    HashEntry* sentinel;
};

bool BSTScatterTableKernel_GetAt_PlayerCharacter_4(HashTable* table, HashEntry* entries, unsigned int hash, const unsigned int* key)
{
    HashEntry* found = 0;
    HashEntry* entry;
    if (entries) {
        entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next != 0) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_PlayerCharacter_4

// @f4 0x140ed11c0
namespace ns_BSTScatterTableKernel_GetAt_PlayerCharacter_5 {
struct BucketNode {
    unsigned long long key;                   // +0x00
    unsigned long long value;                 // +0x08
    BucketNode* next;                         // +0x10
};

struct HashMapCtl {
    unsigned int f0;                          // +0x00
    unsigned int bucketCount;                 // +0x04
    unsigned int pad0;                        // +0x08
    unsigned int pad1;                        // +0x0c
    BucketNode* end;                          // +0x10
};

bool BSTScatterTableKernel_GetAt_PlayerCharacter_5(HashMapCtl* map, BucketNode** table, unsigned int want,
                   const unsigned long long* keyp, unsigned long long* outValue)
{
    BucketNode* hit = NULL;
    if (table != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & want);
        BucketNode* nd = (BucketNode*)((unsigned char*)table + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *keyp;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *outValue = hit->value;
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_PlayerCharacter_5

// @f4 0x140ed1230
namespace ns_AnimationSystemUtils_GetEventSourcePointerFromGraph_PlayerCharacter {
struct Inventory;
struct Form;
struct ScrapHeap;

struct ScrapAllocator
{
    ScrapHeap* heap;
    Form** entries;
    uint32_t capacity;

    ScrapAllocator() : heap(0), entries(0), capacity(0) {}
};

struct ReserveFunctor
{
    const void* dispatch;
    ScrapAllocator* allocator;
};

struct InventoryVisitor
{
    ScrapAllocator* allocator;
    bool includeEquipped;
};

extern const char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;

void BSTArrayBase_ctor(uint32_t* count);
bool BSTArrayBase_InitialReserve(uint32_t* count, ReserveFunctor* reserve, uint32_t capacity, uint32_t entrySize);
void BSAnimationGraphManager_ForEachAnimationGraph_TESObjectREFR(Inventory* inventory, InventoryVisitor* visitor);
void BSScrapArrayAllocator_Deallocate(ScrapAllocator* allocator);
void BSTArrayBase_dtor(uint32_t* count);

struct FormArray
{
    ScrapAllocator allocator;
    uint32_t count;

    FormArray() : allocator()
    {
        BSTArrayBase_ctor(&count);
        ReserveFunctor reserve = {&BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, &allocator};
        BSTArrayBase_InitialReserve(&count, &reserve, 2, sizeof(Form*));
    }

    bool GetAt(uint32_t index, Form*& result) const
    {
        if (index >= count)
            return false;
        result = allocator.entries[index];
        return true;
    }

    void Release(Form** entries)
    {
        if (entries)
        {
            BSScrapArrayAllocator_Deallocate(&allocator);
            count = 0;
        }
        BSTArrayBase_dtor(&count);
    }
};

bool AnimationSystemUtils_GetEventSourcePointerFromGraph_PlayerCharacter(Inventory* const* inventory, uint32_t index, Form** result)
{
    bool found = false;
    FormArray forms;
    if (*inventory)
    {
        InventoryVisitor visitor = {&forms.allocator, false};
        BSAnimationGraphManager_ForEachAnimationGraph_TESObjectREFR(*inventory, &visitor);
    }
    if (forms.GetAt(index, *result))
        found = true;
    forms.Release(forms.allocator.entries);
    return found;
}
}   // namespace ns_AnimationSystemUtils_GetEventSourcePointerFromGraph_PlayerCharacter

// @f4 0x140ed13a0
namespace ns_AnimationSystemUtils_GetEventSourcePointerFromGraph_PlayerCharacter_2 {
// The scrap-heap block of a BSTArray.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArray of 8-byte items on the scrap heap.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Collects items into an array; the flag is passed to the walk.
struct ItemCollector {
    ScrapPointerArray* array;
    bool flag;
};

void BSTArrayBase_ctor(BSTArrayBase* base);
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);
void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* allocator);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSAnimationGraphManager_ForEachAnimationGraph_PlayerCharacter(void* source, ItemCollector& collector);

struct ItemOwner {
    void* source;
};

bool AnimationSystemUtils_GetEventSourcePointerFromGraph_PlayerCharacter_2(ItemOwner* owner, uint32_t index, void** result)
{
    bool found = false;
    ScrapPointerArray items;
    items.allocator.heap = 0;
    items.allocator.data = 0;
    items.allocator.capacity = 0;
    BSTArrayBase_ctor(&items.base);
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&items.allocator);
        BSTArrayBase_InitialReserve(&items.base, functor, 2, 8);
    }
    if (owner->source) {
        ItemCollector collector;
        collector.array = &items;
        collector.flag = false;
        BSAnimationGraphManager_ForEachAnimationGraph_PlayerCharacter(owner->source, collector);
    }
    if (index < items.base.size) {
        *result = static_cast<void**>(items.allocator.data)[index];
        found = true;
    }
    if (items.allocator.data) {
        BSScrapArrayAllocator_Deallocate(&items.allocator);
        items.base.size = 0;
    }
    BSTArrayBase_dtor(&items.base);
    return found;
}
}   // namespace ns_AnimationSystemUtils_GetEventSourcePointerFromGraph_PlayerCharacter_2

// @f4 0x140ed1510
namespace ns_AnimationSystemUtils_GetEventSourcePointerFromGraph_PlayerCharacter_4 {

// The scrap-heap block of a BSTArray.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArray of 8-byte items on the scrap heap.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Collects items into an array; the flag is passed to the walk.
struct ItemCollector {
    ScrapPointerArray* array;
    bool flag;
};

void BSTArrayBase_ctor(BSTArrayBase* base);
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);
void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* allocator);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSAnimationGraphManager_ForEachAnimationGraph_PlayerCharacter_2(void* source, ItemCollector& collector);

struct ItemOwner {
    void* source;
};

bool AnimationSystemUtils_GetEventSourcePointerFromGraph_PlayerCharacter_4(ItemOwner* owner, uint32_t index, void** result)
{
    bool found = false;
    ScrapPointerArray items;
    items.allocator.heap = 0;
    items.allocator.data = 0;
    items.allocator.capacity = 0;
    BSTArrayBase_ctor(&items.base);
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&items.allocator);
        BSTArrayBase_InitialReserve(&items.base, functor, 2, 8);
    }
    if (owner->source) {
        ItemCollector collector;
        collector.array = &items;
        collector.flag = false;
        BSAnimationGraphManager_ForEachAnimationGraph_PlayerCharacter_2(owner->source, collector);
    }
    if (index < items.base.size) {
        *result = static_cast<void**>(items.allocator.data)[index];
        found = true;
    }
    if (items.allocator.data) {
        BSScrapArrayAllocator_Deallocate(&items.allocator);
        items.base.size = 0;
    }
    BSTArrayBase_dtor(&items.base);
    return found;
}
}   // namespace ns_AnimationSystemUtils_GetEventSourcePointerFromGraph_PlayerCharacter_4

// @f4 0x140ed15f0
namespace ns_AnimationSystemUtils_GetEventSourcePointerFromGraph_TESObjectREFR_BSTEventSource_BSTransformDeltaEvent_u_int {
class RefObject
{
public:
    virtual void Destroy(uint32_t flags) throw();
    char pad08[0x08];
    int32_t pad10;
};

struct Target
{
    virtual void Destroy(uint32_t flags);
    volatile long refCount;     // 0x08
    char pad0c[0xd8 - 0x0c];
    uint32_t id;                // 0xd8
};

struct TargetPtr
{
    Target* target;
};

class Provider
{
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void GetTarget(TargetPtr* out);   // 0x20
};

struct Owner
{
    char pad00[0x48];
    Provider provider;    // 0x48

    bool AnimationSystemUtils_GetEventSourcePointerFromGraph_TESObjectREFR_BSTEventSource_BSTransformDeltaEvent_u_int(void* arg, int id);
};

bool AnimationSystemUtils_GetEventSourcePointerFromGraph_PlayerCharacter_4(TargetPtr* target, uint32_t id, void* arg) throw();

bool Owner::AnimationSystemUtils_GetEventSourcePointerFromGraph_TESObjectREFR_BSTEventSource_BSTransformDeltaEvent_u_int(void* arg, int id)
{
    TargetPtr ptr;
    uint32_t targetId = 0;
    ptr.target = 0;
    provider.GetTarget(&ptr);
    if (id == -1)
    {
        if (ptr.target)
            targetId = ptr.target->id;
        id = targetId;
    }
    bool result = AnimationSystemUtils_GetEventSourcePointerFromGraph_PlayerCharacter_4(&ptr, id, arg);
    Target* t = ptr.target;
    if (t && _InterlockedDecrement(&t->refCount) == 0)
        t->Destroy(1);
    return result;
}
}   // namespace ns_AnimationSystemUtils_GetEventSourcePointerFromGraph_TESObjectREFR_BSTEventSource_BSTransformDeltaEvent_u_int

// @f4 0x140ed1680
namespace ns_AnimationSystemUtils_GetEventSourcePointersFromGraph_PlayerCharacter {
struct Result
{
    void* unknown000;
    bool unknown008;
};

void BSAnimationGraphManager_ForEachAnimationGraph_PlayerCharacter(void* object, Result* result);

bool AnimationSystemUtils_GetEventSourcePointersFromGraph_PlayerCharacter(void* const& holder, void* value)
{
    void* object = holder;
    if (object != NULL)
    {
        Result result;
        result.unknown000 = value;
        Result* resultPtr = &result;
        result.unknown008 = false;
        BSAnimationGraphManager_ForEachAnimationGraph_PlayerCharacter(object, resultPtr);
        return result.unknown008;
    }
    return false;
}
}   // namespace ns_AnimationSystemUtils_GetEventSourcePointersFromGraph_PlayerCharacter

// @f4 0x140ed16c0
namespace ns_AnimationSystemUtils_GetEventSourcePointersFromGraph_PlayerCharacter_2 {
struct Inner;

struct Query
{
    void* argument;     // 0x00
    bool result;        // 0x08
};

struct Outer
{
    bool AnimationSystemUtils_GetEventSourcePointersFromGraph_PlayerCharacter_2(void* argument);

    Inner* inner;     // 0x00
};

void BSAnimationGraphManager_ForEachAnimationGraph_PlayerCharacter_2(Inner* inner, Query* query);

bool Outer::AnimationSystemUtils_GetEventSourcePointersFromGraph_PlayerCharacter_2(void* argument)
{
    if (inner)
    {
        Query query;
        query.argument = argument;
        query.result = false;
        BSAnimationGraphManager_ForEachAnimationGraph_PlayerCharacter_2(inner, &query);
        return query.result;
    }
    return false;
}
}   // namespace ns_AnimationSystemUtils_GetEventSourcePointersFromGraph_PlayerCharacter_2

// @f4 0x140ed1720
namespace ns_IsInArray_PlayerCharacter {
struct Item;

// A BSTArray<Item*> on the heap allocator.
struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool IsInArray_PlayerCharacter(Item* const& item);
};

// Returns whether the array holds the given pointer.
bool ItemArray::IsInArray_PlayerCharacter(Item* const& item)
{
    uint32_t index = 0xFFFFFFFF;
    for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<Item**>(data)[i] == item)
            index = i;
    }
    return index != 0xFFFFFFFF;
}
}   // namespace ns_IsInArray_PlayerCharacter

// @f4 0x140ed1780
namespace ns_IsInArray_PlayerCharacter_2 {
struct BSTEventSinkBobbleheadCollected_Event;  // BSTEventSink<BobbleheadCollected::Event>

// BSTArray<BSTEventSink<BobbleheadCollected::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBobbleheadCollected_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBobbleheadCollected_EventPtrArray& array, BSTEventSinkBobbleheadCollected_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBobbleheadCollected_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerCharacter_2

// @f4 0x140ed17e0
namespace ns_IsInArray_PlayerCharacter_3 {
struct BSTEventSinkBounty_Event;  // BSTEventSink<Bounty::Event>

// BSTArray<BSTEventSink<Bounty::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBounty_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<Bounty::Event>*, BSTEventSink<Bounty::Event>*>: tells whether two items are the same.
struct BSTEventSinkBounty_EventEqualFunctor {
    bool operator()(const BSTEventSinkBounty_Event* a, const BSTEventSinkBounty_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBounty_EventPtrArray& array, BSTEventSinkBounty_Event*& key, BSTEventSinkBounty_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBounty_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerCharacter_3

// @f4 0x140ed1840
namespace ns_IsInArray_PlayerCharacter_4 {
struct BSTEventSinkBounty_Event;  // BSTEventSink<Bounty::Event>

// BSTArray<BSTEventSink<Bounty::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBounty_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBounty_EventPtrArray& array, BSTEventSinkBounty_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBounty_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerCharacter_4

// @f4 0x140ed18a0
namespace ns_IsInArray_PlayerCharacter_5 {
struct BSTEventSinkChestLooted_Event;  // BSTEventSink<ChestLooted::Event>

// BSTArray<BSTEventSink<ChestLooted::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkChestLooted_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<ChestLooted::Event>*, BSTEventSink<ChestLooted::Event>*>: tells whether two items are the same.
struct BSTEventSinkChestLooted_EventEqualFunctor {
    bool operator()(const BSTEventSinkChestLooted_Event* a, const BSTEventSinkChestLooted_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkChestLooted_EventPtrArray& array, BSTEventSinkChestLooted_Event*& key, BSTEventSinkChestLooted_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkChestLooted_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerCharacter_5

// @f4 0x140ed1900
namespace ns_IsInArray_PlayerCharacter_6 {
struct BSTEventSinkChestLooted_Event;  // BSTEventSink<ChestLooted::Event>

// BSTArray<BSTEventSink<ChestLooted::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkChestLooted_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkChestLooted_EventPtrArray& array, BSTEventSinkChestLooted_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkChestLooted_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerCharacter_6

// @f4 0x140ed1960
namespace ns_IsInArray_PlayerCharacter_7 {
struct BSTEventSinkCorpseEaten_Event;  // BSTEventSink<CorpseEaten::Event>

// BSTArray<BSTEventSink<CorpseEaten::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkCorpseEaten_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<CorpseEaten::Event>*, BSTEventSink<CorpseEaten::Event>*>: tells whether two items are the same.
struct BSTEventSinkCorpseEaten_EventEqualFunctor {
    bool operator()(const BSTEventSinkCorpseEaten_Event* a, const BSTEventSinkCorpseEaten_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkCorpseEaten_EventPtrArray& array, BSTEventSinkCorpseEaten_Event*& key, BSTEventSinkCorpseEaten_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkCorpseEaten_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerCharacter_7

// @f4 0x140ed19c0
namespace ns_IsInArray_PlayerCharacter_8 {
struct BSTEventSinkCorpseEaten_Event;  // BSTEventSink<CorpseEaten::Event>

// BSTArray<BSTEventSink<CorpseEaten::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkCorpseEaten_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkCorpseEaten_EventPtrArray& array, BSTEventSinkCorpseEaten_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkCorpseEaten_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerCharacter_8

// @f4 0x140ed1a20
namespace ns_IsInArray_PlayerCharacter_9 {
struct BSTEventSinkCriticalHitEvent_Event;  // BSTEventSink<CriticalHitEvent::Event>

// BSTArray<BSTEventSink<CriticalHitEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkCriticalHitEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<CriticalHitEvent::Event>*, BSTEventSink<CriticalHitEvent::Event>*>: tells whether two items are the same.
struct BSTEventSinkCriticalHitEvent_EventEqualFunctor {
    bool operator()(const BSTEventSinkCriticalHitEvent_Event* a, const BSTEventSinkCriticalHitEvent_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkCriticalHitEvent_EventPtrArray& array, BSTEventSinkCriticalHitEvent_Event*& key, BSTEventSinkCriticalHitEvent_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkCriticalHitEvent_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerCharacter_9

// @f4 0x140ed1a80
namespace ns_IsInArray_PlayerCharacter_10 {
struct BSTEventSinkCriticalHitEvent_Event;  // BSTEventSink<CriticalHitEvent::Event>

// BSTArray<BSTEventSink<CriticalHitEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkCriticalHitEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkCriticalHitEvent_EventPtrArray& array, BSTEventSinkCriticalHitEvent_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkCriticalHitEvent_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerCharacter_10

// @f4 0x140ed1ae0
namespace ns_IsInArray_PlayerCharacter_11 {
struct BSTEventSinkCustomMarkerUpdate_Event;  // BSTEventSink<CustomMarkerUpdate::Event>

// BSTArray<BSTEventSink<CustomMarkerUpdate::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkCustomMarkerUpdate_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<CustomMarkerUpdate::Event>*, BSTEventSink<CustomMarkerUpdate::Event>*>: tells whether two items are the same.
struct BSTEventSinkCustomMarkerUpdate_EventEqualFunctor {
    bool operator()(const BSTEventSinkCustomMarkerUpdate_Event* a, const BSTEventSinkCustomMarkerUpdate_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkCustomMarkerUpdate_EventPtrArray& array, BSTEventSinkCustomMarkerUpdate_Event*& key, BSTEventSinkCustomMarkerUpdate_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkCustomMarkerUpdate_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerCharacter_11

// @f4 0x140ed1b40
namespace ns_IsInArray_PlayerCharacter_12 {
struct BSTEventSinkCustomMarkerUpdate_Event;  // BSTEventSink<CustomMarkerUpdate::Event>

// BSTArray<BSTEventSink<CustomMarkerUpdate::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkCustomMarkerUpdate_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkCustomMarkerUpdate_EventPtrArray& array, BSTEventSinkCustomMarkerUpdate_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkCustomMarkerUpdate_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerCharacter_12

// @f4 0x140ed1ba0
namespace ns_IsInArray_PlayerCharacter_13 {
struct BSTEventSinkDaysJailed_Event;  // BSTEventSink<DaysJailed::Event>

// BSTArray<BSTEventSink<DaysJailed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDaysJailed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<DaysJailed::Event>*, BSTEventSink<DaysJailed::Event>*>: tells whether two items are the same.
struct BSTEventSinkDaysJailed_EventEqualFunctor {
    bool operator()(const BSTEventSinkDaysJailed_Event* a, const BSTEventSinkDaysJailed_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkDaysJailed_EventPtrArray& array, BSTEventSinkDaysJailed_Event*& key, BSTEventSinkDaysJailed_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkDaysJailed_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerCharacter_13

// @f4 0x140ed1c00
namespace ns_IsInArray_PlayerCharacter_14 {
struct BSTEventSinkDaysJailed_Event;  // BSTEventSink<DaysJailed::Event>

// BSTArray<BSTEventSink<DaysJailed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDaysJailed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkDaysJailed_EventPtrArray& array, BSTEventSinkDaysJailed_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkDaysJailed_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerCharacter_14

// @f4 0x140ed1c60
namespace ns_IsInArray_PlayerCharacter_15 {
struct BSTEventSinkFatmanDeaths_Event;  // BSTEventSink<FatmanDeaths::Event>

// BSTArray<BSTEventSink<FatmanDeaths::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFatmanDeaths_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<FatmanDeaths::Event>*, BSTEventSink<FatmanDeaths::Event>*>: tells whether two items are the same.
struct BSTEventSinkFatmanDeaths_EventEqualFunctor {
    bool operator()(const BSTEventSinkFatmanDeaths_Event* a, const BSTEventSinkFatmanDeaths_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkFatmanDeaths_EventPtrArray& array, BSTEventSinkFatmanDeaths_Event*& key, BSTEventSinkFatmanDeaths_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkFatmanDeaths_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerCharacter_15

// @f4 0x140ed1cc0
namespace ns_IsInArray_PlayerCharacter_16 {
struct BSTEventSinkFatmanDeaths_Event;  // BSTEventSink<FatmanDeaths::Event>

// BSTArray<BSTEventSink<FatmanDeaths::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFatmanDeaths_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkFatmanDeaths_EventPtrArray& array, BSTEventSinkFatmanDeaths_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkFatmanDeaths_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerCharacter_16

// @f4 0x140ed1d20
namespace ns_IsInArray_PlayerCharacter_17 {
struct BSTEventSinkFinePaid_Event;  // BSTEventSink<FinePaid::Event>

// BSTArray<BSTEventSink<FinePaid::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFinePaid_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<FinePaid::Event>*, BSTEventSink<FinePaid::Event>*>: tells whether two items are the same.
struct BSTEventSinkFinePaid_EventEqualFunctor {
    bool operator()(const BSTEventSinkFinePaid_Event* a, const BSTEventSinkFinePaid_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkFinePaid_EventPtrArray& array, BSTEventSinkFinePaid_Event*& key, BSTEventSinkFinePaid_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkFinePaid_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerCharacter_17

// @f4 0x140ed1d80
namespace ns_IsInArray_PlayerCharacter_18 {
struct BSTEventSinkFinePaid_Event;  // BSTEventSink<FinePaid::Event>

// BSTArray<BSTEventSink<FinePaid::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFinePaid_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkFinePaid_EventPtrArray& array, BSTEventSinkFinePaid_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkFinePaid_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerCharacter_18

// @f4 0x140ed1de0
namespace ns_IsInArray_PlayerCharacter_19 {
struct BSTEventSinkFirstThirdPersonSwitch_Event;  // BSTEventSink<FirstThirdPersonSwitch::Event>

// BSTArray<BSTEventSink<FirstThirdPersonSwitch::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFirstThirdPersonSwitch_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<FirstThirdPersonSwitch::Event>*, BSTEventSink<FirstThirdPersonSwitch::Event>*>: tells whether two items are the same.
struct BSTEventSinkFirstThirdPersonSwitch_EventEqualFunctor {
    bool operator()(const BSTEventSinkFirstThirdPersonSwitch_Event* a, const BSTEventSinkFirstThirdPersonSwitch_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkFirstThirdPersonSwitch_EventPtrArray& array, BSTEventSinkFirstThirdPersonSwitch_Event*& key, BSTEventSinkFirstThirdPersonSwitch_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkFirstThirdPersonSwitch_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerCharacter_19

// @f4 0x140ed1e40
namespace ns_IsInArray_PlayerCharacter_20 {
// Private type for IsInArray_PlayerCharacter_2 (shared headers do not define it yet — Q5 debt).
struct PointerArray {
    void** items;              // 0x000
    char pad0008[8];
    unsigned int count;        // 0x010
};

// True when one of the array's entries equals the referenced candidate;
// reports the first index in found.
bool IsInArray_PlayerCharacter_2(PointerArray* self, void* const* candidate)
{
    int found = -1;

    for (unsigned int i = 0; i < self->count; ++i) {
        if (found != -1) {
            break;
        }
        if (self->items[i] == *candidate) {
            found = i;
        }
    }

    return found != -1;
}
}   // namespace ns_IsInArray_PlayerCharacter_20

// @f4 0x140ed1ea0
namespace ns_IsInArray_PlayerCharacter_21 {
struct BSTEventSinkFusionCoreConsumed_Event;  // BSTEventSink<FusionCoreConsumed::Event>

// BSTArray<BSTEventSink<FusionCoreConsumed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFusionCoreConsumed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<FusionCoreConsumed::Event>*, BSTEventSink<FusionCoreConsumed::Event>*>: tells whether two items are the same.
struct BSTEventSinkFusionCoreConsumed_EventEqualFunctor {
    bool operator()(const BSTEventSinkFusionCoreConsumed_Event* a, const BSTEventSinkFusionCoreConsumed_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkFusionCoreConsumed_EventPtrArray& array, BSTEventSinkFusionCoreConsumed_Event*& key, BSTEventSinkFusionCoreConsumed_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkFusionCoreConsumed_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerCharacter_21

// @f4 0x140ed1f00
namespace ns_IsInArray_PlayerCharacter_22 {
struct BSTEventSinkFusionCoreConsumed_Event;  // BSTEventSink<FusionCoreConsumed::Event>

// BSTArray<BSTEventSink<FusionCoreConsumed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFusionCoreConsumed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkFusionCoreConsumed_EventPtrArray& array, BSTEventSinkFusionCoreConsumed_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkFusionCoreConsumed_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerCharacter_22

// @f4 0x140ed1f60
namespace ns_IsInArray_PlayerCharacter_23 {
struct BSTEventSinkFusionCoreEjected_Event;  // BSTEventSink<FusionCoreEjected::Event>

// BSTArray<BSTEventSink<FusionCoreEjected::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFusionCoreEjected_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<FusionCoreEjected::Event>*, BSTEventSink<FusionCoreEjected::Event>*>: tells whether two items are the same.
struct BSTEventSinkFusionCoreEjected_EventEqualFunctor {
    bool operator()(const BSTEventSinkFusionCoreEjected_Event* a, const BSTEventSinkFusionCoreEjected_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkFusionCoreEjected_EventPtrArray& array, BSTEventSinkFusionCoreEjected_Event*& key, BSTEventSinkFusionCoreEjected_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkFusionCoreEjected_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerCharacter_23

// @f4 0x140ed1fc0
namespace ns_IsInArray_PlayerCharacter_24 {
struct BSTEventSinkFusionCoreEjected_Event;  // BSTEventSink<FusionCoreEjected::Event>

// BSTArray<BSTEventSink<FusionCoreEjected::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFusionCoreEjected_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkFusionCoreEjected_EventPtrArray& array, BSTEventSinkFusionCoreEjected_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkFusionCoreEjected_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerCharacter_24

// @f4 0x140ed2020
namespace ns_IsInArray_PlayerCharacter_25 {
struct BSTEventSinkHolotapeStateChanged_Event;  // BSTEventSink<HolotapeStateChanged::Event>

// BSTArray<BSTEventSink<HolotapeStateChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkHolotapeStateChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<HolotapeStateChanged::Event>*, BSTEventSink<HolotapeStateChanged::Event>*>: tells whether two items are the same.
struct BSTEventSinkHolotapeStateChanged_EventEqualFunctor {
    bool operator()(const BSTEventSinkHolotapeStateChanged_Event* a, const BSTEventSinkHolotapeStateChanged_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkHolotapeStateChanged_EventPtrArray& array, BSTEventSinkHolotapeStateChanged_Event*& key, BSTEventSinkHolotapeStateChanged_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkHolotapeStateChanged_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerCharacter_25

// @f4 0x140ed2080
namespace ns_IsInArray_PlayerCharacter_26 {
struct BSTEventSinkHolotapeStateChanged_Event;  // BSTEventSink<HolotapeStateChanged::Event>

// BSTArray<BSTEventSink<HolotapeStateChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkHolotapeStateChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkHolotapeStateChanged_EventPtrArray& array, BSTEventSinkHolotapeStateChanged_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkHolotapeStateChanged_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerCharacter_26

// @f4 0x140ed20e0
namespace ns_IsInArray_PlayerCharacter_27 {
struct BSTEventSinkInvestmentMade_Event;  // BSTEventSink<InvestmentMade::Event>

// BSTArray<BSTEventSink<InvestmentMade::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkInvestmentMade_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<InvestmentMade::Event>*, BSTEventSink<InvestmentMade::Event>*>: tells whether two items are the same.
struct BSTEventSinkInvestmentMade_EventEqualFunctor {
    bool operator()(const BSTEventSinkInvestmentMade_Event* a, const BSTEventSinkInvestmentMade_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkInvestmentMade_EventPtrArray& array, BSTEventSinkInvestmentMade_Event*& key, BSTEventSinkInvestmentMade_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkInvestmentMade_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerCharacter_27

// @f4 0x140ed2140
namespace ns_IsInArray_PlayerCharacter_28 {
struct BSTEventSinkInvestmentMade_Event;  // BSTEventSink<InvestmentMade::Event>

// BSTArray<BSTEventSink<InvestmentMade::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkInvestmentMade_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkInvestmentMade_EventPtrArray& array, BSTEventSinkInvestmentMade_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkInvestmentMade_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerCharacter_28

// @f4 0x140ed21a0
namespace ns_IsInArray_PlayerCharacter_29 {
struct BSTEventSinkItemCrafted_Event;  // BSTEventSink<ItemCrafted::Event>

// BSTArray<BSTEventSink<ItemCrafted::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkItemCrafted_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<ItemCrafted::Event>*, BSTEventSink<ItemCrafted::Event>*>: tells whether two items are the same.
struct BSTEventSinkItemCrafted_EventEqualFunctor {
    bool operator()(const BSTEventSinkItemCrafted_Event* a, const BSTEventSinkItemCrafted_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkItemCrafted_EventPtrArray& array, BSTEventSinkItemCrafted_Event*& key, BSTEventSinkItemCrafted_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkItemCrafted_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerCharacter_29

// @f4 0x140ed2200
namespace ns_IsInArray_PlayerCharacter_30 {
struct BSTEventSinkItemCrafted_Event;  // BSTEventSink<ItemCrafted::Event>

// BSTArray<BSTEventSink<ItemCrafted::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkItemCrafted_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkItemCrafted_EventPtrArray& array, BSTEventSinkItemCrafted_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkItemCrafted_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerCharacter_30

// @f4 0x140ed2260
namespace ns_IsInArray_PlayerCharacter_31 {
struct BSTEventSinkItemPickpocketed_Event;  // BSTEventSink<ItemPickpocketed::Event>

// BSTArray<BSTEventSink<ItemPickpocketed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkItemPickpocketed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<ItemPickpocketed::Event>*, BSTEventSink<ItemPickpocketed::Event>*>: tells whether two items are the same.
struct BSTEventSinkItemPickpocketed_EventEqualFunctor {
    bool operator()(const BSTEventSinkItemPickpocketed_Event* a, const BSTEventSinkItemPickpocketed_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkItemPickpocketed_EventPtrArray& array, BSTEventSinkItemPickpocketed_Event*& key, BSTEventSinkItemPickpocketed_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkItemPickpocketed_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerCharacter_31

// @f4 0x140ed22c0
namespace ns_IsInArray_PlayerCharacter_32 {
struct BSTEventSinkItemPickpocketed_Event;  // BSTEventSink<ItemPickpocketed::Event>

// BSTArray<BSTEventSink<ItemPickpocketed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkItemPickpocketed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkItemPickpocketed_EventPtrArray& array, BSTEventSinkItemPickpocketed_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkItemPickpocketed_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerCharacter_32

// @f4 0x140ed2320
namespace ns_IsInArray_PlayerCharacter_33 {
// Returns whether the pointer array holds the given pointer.

struct PointerArray
{
	bool IsInArray_PlayerCharacter_3(void* const& a_item);

	uint32_t IndexOf(void* const& a_item) const
	{
		uint32_t found = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && found == 0xFFFFFFFF; ++i) {
			if (static_cast<void**>(allocator.data)[i] == a_item)
				found = i;
		}
		return found;
	}

	BSTArrayHeapAllocator allocator;  // 00
	BSTArrayBase base;                // 10
};

bool PointerArray::IsInArray_PlayerCharacter_3(void* const& a_item)
{
	return IndexOf(a_item) != 0xFFFFFFFF;
}
}   // namespace ns_IsInArray_PlayerCharacter_33

// @f4 0x140ed2380
namespace ns_IsInArray_PlayerCharacter_34 {
// Private type for IsInArray_PlayerCharacter_4 (shared headers do not define it yet — Q5 debt).
struct PointerArray {
    void** items;              // 0x000
    char pad0008[8];
    unsigned int count;        // 0x010
};

// True when one of the array's entries equals the referenced candidate;
// reports the first index in found.
bool IsInArray_PlayerCharacter_4(PointerArray* self, void* const* candidate)
{
    int found = -1;

    for (unsigned int i = 0; i < self->count; ++i) {
        if (found != -1) {
            break;
        }
        if (self->items[i] == *candidate) {
            found = i;
        }
    }

    return found != -1;
}
}   // namespace ns_IsInArray_PlayerCharacter_34

// @f4 0x140ed23e0
namespace ns_IsInArray_PlayerCharacter_35 {
struct BSTEventSinkJailEscape_Event;  // BSTEventSink<JailEscape::Event>

// BSTArray<BSTEventSink<JailEscape::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkJailEscape_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<JailEscape::Event>*, BSTEventSink<JailEscape::Event>*>: tells whether two items are the same.
struct BSTEventSinkJailEscape_EventEqualFunctor {
    bool operator()(const BSTEventSinkJailEscape_Event* a, const BSTEventSinkJailEscape_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkJailEscape_EventPtrArray& array, BSTEventSinkJailEscape_Event*& key, BSTEventSinkJailEscape_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkJailEscape_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerCharacter_35

// @f4 0x140ed2440
namespace ns_IsInArray_PlayerCharacter_36 {
struct BSTEventSinkJailEscape_Event;  // BSTEventSink<JailEscape::Event>

// BSTArray<BSTEventSink<JailEscape::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkJailEscape_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkJailEscape_EventPtrArray& array, BSTEventSinkJailEscape_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkJailEscape_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerCharacter_36

// @f4 0x140ed24a0
namespace ns_IsInArray_PlayerCharacter_37 {
struct BSTEventSinkJailing_Event;  // BSTEventSink<Jailing::Event>

// BSTArray<BSTEventSink<Jailing::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkJailing_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<Jailing::Event>*, BSTEventSink<Jailing::Event>*>: tells whether two items are the same.
struct BSTEventSinkJailing_EventEqualFunctor {
    bool operator()(const BSTEventSinkJailing_Event* a, const BSTEventSinkJailing_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkJailing_EventPtrArray& array, BSTEventSinkJailing_Event*& key, BSTEventSinkJailing_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkJailing_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerCharacter_37

// @f4 0x140ed2500
namespace ns_IsInArray_PlayerCharacter_38 {
struct BSTEventSinkJailing_Event;  // BSTEventSink<Jailing::Event>

// BSTArray<BSTEventSink<Jailing::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkJailing_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkJailing_EventPtrArray& array, BSTEventSinkJailing_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkJailing_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerCharacter_38

// @f4 0x140ed2560
namespace ns_IsInArray_PlayerCharacter_39 {
struct BSTEventSinkJunkItemFound_Event;  // BSTEventSink<JunkItemFound::Event>

// BSTArray<BSTEventSink<JunkItemFound::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkJunkItemFound_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<JunkItemFound::Event>*, BSTEventSink<JunkItemFound::Event>*>: tells whether two items are the same.
struct BSTEventSinkJunkItemFound_EventEqualFunctor {
    bool operator()(const BSTEventSinkJunkItemFound_Event* a, const BSTEventSinkJunkItemFound_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkJunkItemFound_EventPtrArray& array, BSTEventSinkJunkItemFound_Event*& key, BSTEventSinkJunkItemFound_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkJunkItemFound_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerCharacter_39

// @f4 0x140ed25c0
namespace ns_IsInArray_PlayerCharacter_40 {
struct BSTEventSinkJunkItemFound_Event;  // BSTEventSink<JunkItemFound::Event>

// BSTArray<BSTEventSink<JunkItemFound::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkJunkItemFound_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkJunkItemFound_EventPtrArray& array, BSTEventSinkJunkItemFound_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkJunkItemFound_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerCharacter_40

// @f4 0x140ed2620
namespace ns_IsInArray_PlayerCharacter_41 {
struct BSTEventSinkLevelIncrease_Event;  // BSTEventSink<LevelIncrease::Event>

// BSTArray<BSTEventSink<LevelIncrease::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLevelIncrease_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<LevelIncrease::Event>*, BSTEventSink<LevelIncrease::Event>*>: tells whether two items are the same.
struct BSTEventSinkLevelIncrease_EventEqualFunctor {
    bool operator()(const BSTEventSinkLevelIncrease_Event* a, const BSTEventSinkLevelIncrease_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkLevelIncrease_EventPtrArray& array, BSTEventSinkLevelIncrease_Event*& key, BSTEventSinkLevelIncrease_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkLevelIncrease_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerCharacter_41

// @f4 0x140ed2680
namespace ns_IsInArray_PlayerCharacter_42 {
struct BSTEventSinkLevelIncrease_Event;  // BSTEventSink<LevelIncrease::Event>

// BSTArray<BSTEventSink<LevelIncrease::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLevelIncrease_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkLevelIncrease_EventPtrArray& array, BSTEventSinkLevelIncrease_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkLevelIncrease_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerCharacter_42

// @f4 0x140ed26e0
namespace ns_IsInArray_PlayerCharacter_43 {
struct BSTEventSinkLocationMarkerArrayUpdate_Event;  // BSTEventSink<LocationMarkerArrayUpdate::Event>

// BSTArray<BSTEventSink<LocationMarkerArrayUpdate::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocationMarkerArrayUpdate_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<LocationMarkerArrayUpdate::Event>*, BSTEventSink<LocationMarkerArrayUpdate::Event>*>: tells whether two items are the same.
struct BSTEventSinkLocationMarkerArrayUpdate_EventEqualFunctor {
    bool operator()(const BSTEventSinkLocationMarkerArrayUpdate_Event* a, const BSTEventSinkLocationMarkerArrayUpdate_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkLocationMarkerArrayUpdate_EventPtrArray& array, BSTEventSinkLocationMarkerArrayUpdate_Event*& key, BSTEventSinkLocationMarkerArrayUpdate_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkLocationMarkerArrayUpdate_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerCharacter_43

// @f4 0x140ed2740
namespace ns_IsInArray_PlayerCharacter_44 {
struct BSTEventSinkLocationMarkerArrayUpdate_Event;  // BSTEventSink<LocationMarkerArrayUpdate::Event>

// BSTArray<BSTEventSink<LocationMarkerArrayUpdate::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocationMarkerArrayUpdate_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkLocationMarkerArrayUpdate_EventPtrArray& array, BSTEventSinkLocationMarkerArrayUpdate_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkLocationMarkerArrayUpdate_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerCharacter_44

// @f4 0x140ed27a0
namespace ns_IsInArray_PlayerCharacter_45 {
struct BSTEventSinkMineDisarmed_Event;  // BSTEventSink<MineDisarmed::Event>

// BSTArray<BSTEventSink<MineDisarmed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkMineDisarmed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<MineDisarmed::Event>*, BSTEventSink<MineDisarmed::Event>*>: tells whether two items are the same.
struct BSTEventSinkMineDisarmed_EventEqualFunctor {
    bool operator()(const BSTEventSinkMineDisarmed_Event* a, const BSTEventSinkMineDisarmed_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkMineDisarmed_EventPtrArray& array, BSTEventSinkMineDisarmed_Event*& key, BSTEventSinkMineDisarmed_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkMineDisarmed_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerCharacter_45

// @f4 0x140ed2800
namespace ns_IsInArray_PlayerCharacter_46 {
struct BSTEventSinkMineDisarmed_Event;  // BSTEventSink<MineDisarmed::Event>

// BSTArray<BSTEventSink<MineDisarmed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkMineDisarmed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkMineDisarmed_EventPtrArray& array, BSTEventSinkMineDisarmed_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkMineDisarmed_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerCharacter_46

// @f4 0x140ed2860
namespace ns_IsInArray_PlayerCharacter_47 {
struct BSTEventSinkMysteriousStrangerVisits_Event;  // BSTEventSink<MysteriousStrangerVisits::Event>

// BSTArray<BSTEventSink<MysteriousStrangerVisits::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkMysteriousStrangerVisits_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<MysteriousStrangerVisits::Event>*, BSTEventSink<MysteriousStrangerVisits::Event>*>: tells whether two items are the same.
struct BSTEventSinkMysteriousStrangerVisits_EventEqualFunctor {
    bool operator()(const BSTEventSinkMysteriousStrangerVisits_Event* a, const BSTEventSinkMysteriousStrangerVisits_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkMysteriousStrangerVisits_EventPtrArray& array, BSTEventSinkMysteriousStrangerVisits_Event*& key, BSTEventSinkMysteriousStrangerVisits_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkMysteriousStrangerVisits_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerCharacter_47

// @f4 0x140ed28c0
namespace ns_IsInArray_PlayerCharacter_48 {
struct BSTEventSinkMysteriousStrangerVisits_Event;  // BSTEventSink<MysteriousStrangerVisits::Event>

// BSTArray<BSTEventSink<MysteriousStrangerVisits::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkMysteriousStrangerVisits_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkMysteriousStrangerVisits_EventPtrArray& array, BSTEventSinkMysteriousStrangerVisits_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkMysteriousStrangerVisits_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerCharacter_48

// @f4 0x140ed2920
namespace ns_IsInArray_PlayerCharacter_49 {
struct BSTEventSinkPlayerActiveEffectChanged_Event;  // BSTEventSink<PlayerActiveEffectChanged::Event>

// BSTArray<BSTEventSink<PlayerActiveEffectChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerActiveEffectChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<PlayerActiveEffectChanged::Event>*, BSTEventSink<PlayerActiveEffectChanged::Event>*>: tells whether two items are the same.
struct BSTEventSinkPlayerActiveEffectChanged_EventEqualFunctor {
    bool operator()(const BSTEventSinkPlayerActiveEffectChanged_Event* a, const BSTEventSinkPlayerActiveEffectChanged_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkPlayerActiveEffectChanged_EventPtrArray& array, BSTEventSinkPlayerActiveEffectChanged_Event*& key, BSTEventSinkPlayerActiveEffectChanged_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkPlayerActiveEffectChanged_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerCharacter_49

// @f4 0x140ed2980
namespace ns_IsInArray_PlayerCharacter_50 {
struct BSTEventSinkPlayerActiveEffectChanged_Event;  // BSTEventSink<PlayerActiveEffectChanged::Event>

// BSTArray<BSTEventSink<PlayerActiveEffectChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerActiveEffectChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkPlayerActiveEffectChanged_EventPtrArray& array, BSTEventSinkPlayerActiveEffectChanged_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkPlayerActiveEffectChanged_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerCharacter_50

// @f4 0x140ed29e0
namespace ns_IsInArray_PlayerCharacter_51 {
struct BSTEventSinkPlayerAddicted_Event;  // BSTEventSink<PlayerAddicted::Event>

// BSTArray<BSTEventSink<PlayerAddicted::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerAddicted_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<PlayerAddicted::Event>*, BSTEventSink<PlayerAddicted::Event>*>: tells whether two items are the same.
struct BSTEventSinkPlayerAddicted_EventEqualFunctor {
    bool operator()(const BSTEventSinkPlayerAddicted_Event* a, const BSTEventSinkPlayerAddicted_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkPlayerAddicted_EventPtrArray& array, BSTEventSinkPlayerAddicted_Event*& key, BSTEventSinkPlayerAddicted_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkPlayerAddicted_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerCharacter_51

// @f4 0x140ed2a40
namespace ns_IsInArray_PlayerCharacter_52 {
struct BSTEventSinkPlayerAddicted_Event;  // BSTEventSink<PlayerAddicted::Event>

// BSTArray<BSTEventSink<PlayerAddicted::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerAddicted_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkPlayerAddicted_EventPtrArray& array, BSTEventSinkPlayerAddicted_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkPlayerAddicted_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerCharacter_52

// @f4 0x140ed2aa0
namespace ns_IsInArray_PlayerCharacter_53 {
struct BSTEventSinkPlayerCharacterQuestEvent_Event;  // BSTEventSink<PlayerCharacterQuestEvent::Event>

// BSTArray<BSTEventSink<PlayerCharacterQuestEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerCharacterQuestEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<PlayerCharacterQuestEvent::Event>*, BSTEventSink<PlayerCharacterQuestEvent::Event>*>: tells whether two items are the same.
struct BSTEventSinkPlayerCharacterQuestEvent_EventEqualFunctor {
    bool operator()(const BSTEventSinkPlayerCharacterQuestEvent_Event* a, const BSTEventSinkPlayerCharacterQuestEvent_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkPlayerCharacterQuestEvent_EventPtrArray& array, BSTEventSinkPlayerCharacterQuestEvent_Event*& key, BSTEventSinkPlayerCharacterQuestEvent_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkPlayerCharacterQuestEvent_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerCharacter_53

// @f4 0x140ed2b00
namespace ns_IsInArray_PlayerCharacter_54 {
struct BSTEventSinkPlayerCharacterQuestEvent_Event;  // BSTEventSink<PlayerCharacterQuestEvent::Event>

// BSTArray<BSTEventSink<PlayerCharacterQuestEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerCharacterQuestEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkPlayerCharacterQuestEvent_EventPtrArray& array, BSTEventSinkPlayerCharacterQuestEvent_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkPlayerCharacterQuestEvent_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerCharacter_54

// @f4 0x140ed2b60
namespace ns_IsInArray_PlayerCharacter_55 {
struct BSTEventSinkPlayerDifficultySettingChanged_Event;  // BSTEventSink<PlayerDifficultySettingChanged::Event>

// BSTArray<BSTEventSink<PlayerDifficultySettingChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerDifficultySettingChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<PlayerDifficultySettingChanged::Event>*, BSTEventSink<PlayerDifficultySettingChanged::Event>*>: tells whether two items are the same.
struct BSTEventSinkPlayerDifficultySettingChanged_EventEqualFunctor {
    bool operator()(const BSTEventSinkPlayerDifficultySettingChanged_Event* a, const BSTEventSinkPlayerDifficultySettingChanged_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkPlayerDifficultySettingChanged_EventPtrArray& array, BSTEventSinkPlayerDifficultySettingChanged_Event*& key, BSTEventSinkPlayerDifficultySettingChanged_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkPlayerDifficultySettingChanged_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerCharacter_55

// @f4 0x140ed2bc0
namespace ns_IsInArray_PlayerCharacter_56 {
struct BSTEventSinkPlayerDifficultySettingChanged_Event;  // BSTEventSink<PlayerDifficultySettingChanged::Event>

// BSTArray<BSTEventSink<PlayerDifficultySettingChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerDifficultySettingChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkPlayerDifficultySettingChanged_EventPtrArray& array, BSTEventSinkPlayerDifficultySettingChanged_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkPlayerDifficultySettingChanged_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerCharacter_56

// @f4 0x140ed2c20
namespace ns_IsInArray_PlayerCharacter_57 {
struct BSTEventSinkPlayerInDialogueChanged_Event;  // BSTEventSink<PlayerInDialogueChanged::Event>

// BSTArray<BSTEventSink<PlayerInDialogueChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerInDialogueChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<PlayerInDialogueChanged::Event>*, BSTEventSink<PlayerInDialogueChanged::Event>*>: tells whether two items are the same.
struct BSTEventSinkPlayerInDialogueChanged_EventEqualFunctor {
    bool operator()(const BSTEventSinkPlayerInDialogueChanged_Event* a, const BSTEventSinkPlayerInDialogueChanged_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkPlayerInDialogueChanged_EventPtrArray& array, BSTEventSinkPlayerInDialogueChanged_Event*& key, BSTEventSinkPlayerInDialogueChanged_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkPlayerInDialogueChanged_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerCharacter_57

// @f4 0x140ed2c80
namespace ns_IsInArray_PlayerCharacter_58 {
struct BSTEventSinkPlayerInDialogueChanged_Event;  // BSTEventSink<PlayerInDialogueChanged::Event>

// BSTArray<BSTEventSink<PlayerInDialogueChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerInDialogueChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkPlayerInDialogueChanged_EventPtrArray& array, BSTEventSinkPlayerInDialogueChanged_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkPlayerInDialogueChanged_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerCharacter_58

// @f4 0x140ed2ce0
namespace ns_IsInArray_PlayerCharacter_59 {
struct BSTEventSinkPlayerLifeStateChanged_Event;  // BSTEventSink<PlayerLifeStateChanged::Event>

// BSTArray<BSTEventSink<PlayerLifeStateChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerLifeStateChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<PlayerLifeStateChanged::Event>*, BSTEventSink<PlayerLifeStateChanged::Event>*>: tells whether two items are the same.
struct BSTEventSinkPlayerLifeStateChanged_EventEqualFunctor {
    bool operator()(const BSTEventSinkPlayerLifeStateChanged_Event* a, const BSTEventSinkPlayerLifeStateChanged_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkPlayerLifeStateChanged_EventPtrArray& array, BSTEventSinkPlayerLifeStateChanged_Event*& key, BSTEventSinkPlayerLifeStateChanged_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkPlayerLifeStateChanged_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerCharacter_59

// @f4 0x140ed2d40
namespace ns_IsInArray_PlayerCharacter_60 {
struct BSTEventSinkPlayerLifeStateChanged_Event;  // BSTEventSink<PlayerLifeStateChanged::Event>

// BSTArray<BSTEventSink<PlayerLifeStateChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerLifeStateChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkPlayerLifeStateChanged_EventPtrArray& array, BSTEventSinkPlayerLifeStateChanged_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkPlayerLifeStateChanged_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerCharacter_60

// @f4 0x140ed2da0
namespace ns_IsInArray_PlayerCharacter_61 {
struct BSTEventSinkPoisonedWeapon_Event;  // BSTEventSink<PoisonedWeapon::Event>

// BSTArray<BSTEventSink<PoisonedWeapon::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPoisonedWeapon_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<PoisonedWeapon::Event>*, BSTEventSink<PoisonedWeapon::Event>*>: tells whether two items are the same.
struct BSTEventSinkPoisonedWeapon_EventEqualFunctor {
    bool operator()(const BSTEventSinkPoisonedWeapon_Event* a, const BSTEventSinkPoisonedWeapon_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkPoisonedWeapon_EventPtrArray& array, BSTEventSinkPoisonedWeapon_Event*& key, BSTEventSinkPoisonedWeapon_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkPoisonedWeapon_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerCharacter_61

// @f4 0x140ed2e00
namespace ns_IsInArray_PlayerCharacter_62 {
struct BSTEventSinkPoisonedWeapon_Event;  // BSTEventSink<PoisonedWeapon::Event>

// BSTArray<BSTEventSink<PoisonedWeapon::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPoisonedWeapon_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkPoisonedWeapon_EventPtrArray& array, BSTEventSinkPoisonedWeapon_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkPoisonedWeapon_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerCharacter_62

// @f4 0x140ed2e60
namespace ns_IsInArray_PlayerCharacter_63 {
struct BSTEventSinkRelationshipChange_Event;  // BSTEventSink<RelationshipChange::Event>

// BSTArray<BSTEventSink<RelationshipChange::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkRelationshipChange_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<RelationshipChange::Event>*, BSTEventSink<RelationshipChange::Event>*>: tells whether two items are the same.
struct BSTEventSinkRelationshipChange_EventEqualFunctor {
    bool operator()(const BSTEventSinkRelationshipChange_Event* a, const BSTEventSinkRelationshipChange_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkRelationshipChange_EventPtrArray& array, BSTEventSinkRelationshipChange_Event*& key, BSTEventSinkRelationshipChange_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkRelationshipChange_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerCharacter_63

// @f4 0x140ed2ec0
namespace ns_IsInArray_PlayerCharacter_64 {
struct BSTEventSinkRelationshipChange_Event;  // BSTEventSink<RelationshipChange::Event>

// BSTArray<BSTEventSink<RelationshipChange::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkRelationshipChange_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkRelationshipChange_EventPtrArray& array, BSTEventSinkRelationshipChange_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkRelationshipChange_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerCharacter_64

// @f4 0x140ed2f20
namespace ns_IsInArray_PlayerCharacter_65 {
struct BSTEventSinkRicochetHit_Event;  // BSTEventSink<RicochetHit::Event>

// BSTArray<BSTEventSink<RicochetHit::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkRicochetHit_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<RicochetHit::Event>*, BSTEventSink<RicochetHit::Event>*>: tells whether two items are the same.
struct BSTEventSinkRicochetHit_EventEqualFunctor {
    bool operator()(const BSTEventSinkRicochetHit_Event* a, const BSTEventSinkRicochetHit_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkRicochetHit_EventPtrArray& array, BSTEventSinkRicochetHit_Event*& key, BSTEventSinkRicochetHit_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkRicochetHit_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerCharacter_65

// @f4 0x140ed2f80
namespace ns_IsInArray_PlayerCharacter_66 {
struct BSTEventSinkRicochetHit_Event;  // BSTEventSink<RicochetHit::Event>

// BSTArray<BSTEventSink<RicochetHit::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkRicochetHit_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkRicochetHit_EventPtrArray& array, BSTEventSinkRicochetHit_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkRicochetHit_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerCharacter_66

// @f4 0x140ed2fe0
namespace ns_IsInArray_PlayerCharacter_67 {
struct BSTEventSinkSandmanKill_Event;  // BSTEventSink<SandmanKill::Event>

// BSTArray<BSTEventSink<SandmanKill::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkSandmanKill_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<SandmanKill::Event>*, BSTEventSink<SandmanKill::Event>*>: tells whether two items are the same.
struct BSTEventSinkSandmanKill_EventEqualFunctor {
    bool operator()(const BSTEventSinkSandmanKill_Event* a, const BSTEventSinkSandmanKill_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkSandmanKill_EventPtrArray& array, BSTEventSinkSandmanKill_Event*& key, BSTEventSinkSandmanKill_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkSandmanKill_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerCharacter_67

// @f4 0x140ed3040
namespace ns_IsInArray_PlayerCharacter_68 {
struct BSTEventSinkSandmanKill_Event;  // BSTEventSink<SandmanKill::Event>

// BSTArray<BSTEventSink<SandmanKill::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkSandmanKill_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkSandmanKill_EventPtrArray& array, BSTEventSinkSandmanKill_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkSandmanKill_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerCharacter_68

// @f4 0x140ed30a0
namespace ns_IsInArray_PlayerCharacter_69 {
// Private type for IsInArray_PlayerCharacter_5 (shared headers do not define it yet — Q5 debt).
struct PointerArray {
    void** items;              // 0x000
    char pad0008[8];
    unsigned int count;        // 0x010
};

// True when one of the array's entries equals the referenced candidate;
// reports the first index in found.
bool IsInArray_PlayerCharacter_5(PointerArray* self, void* const* candidate)
{
    int found = -1;

    for (unsigned int i = 0; i < self->count; ++i) {
        if (found != -1) {
            break;
        }
        if (self->items[i] == *candidate) {
            found = i;
        }
    }

    return found != -1;
}
}   // namespace ns_IsInArray_PlayerCharacter_69

// @f4 0x140ed3100
namespace ns_IsInArray_PlayerCharacter_70 {
struct BSTEventSinkSpeechChallengeSucceeded_Event;  // BSTEventSink<SpeechChallengeSucceeded::Event>

// BSTArray<BSTEventSink<SpeechChallengeSucceeded::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkSpeechChallengeSucceeded_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkSpeechChallengeSucceeded_EventPtrArray& array, BSTEventSinkSpeechChallengeSucceeded_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkSpeechChallengeSucceeded_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerCharacter_70

// @f4 0x140ed3160
namespace ns_IsInArray_PlayerCharacter_71 {
struct BSTEventSinkTerminalHacked_Event;  // BSTEventSink<TerminalHacked::Event>

// BSTArray<BSTEventSink<TerminalHacked::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkTerminalHacked_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TerminalHacked::Event>*, BSTEventSink<TerminalHacked::Event>*>: tells whether two items are the same.
struct BSTEventSinkTerminalHacked_EventEqualFunctor {
    bool operator()(const BSTEventSinkTerminalHacked_Event* a, const BSTEventSinkTerminalHacked_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkTerminalHacked_EventPtrArray& array, BSTEventSinkTerminalHacked_Event*& key, BSTEventSinkTerminalHacked_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTerminalHacked_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerCharacter_71

// @f4 0x140ed31c0
namespace ns_IsInArray_PlayerCharacter_72 {
struct BSTEventSinkTerminalHacked_Event;  // BSTEventSink<TerminalHacked::Event>

// BSTArray<BSTEventSink<TerminalHacked::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkTerminalHacked_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkTerminalHacked_EventPtrArray& array, BSTEventSinkTerminalHacked_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTerminalHacked_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerCharacter_72

// @f4 0x140ed3220
namespace ns_IsInArray_PlayerCharacter_73 {
struct BSTEventSinkTravelMarkerStateChange_Event;  // BSTEventSink<TravelMarkerStateChange::Event>

// BSTArray<BSTEventSink<TravelMarkerStateChange::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkTravelMarkerStateChange_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TravelMarkerStateChange::Event>*, BSTEventSink<TravelMarkerStateChange::Event>*>: tells whether two items are the same.
struct BSTEventSinkTravelMarkerStateChange_EventEqualFunctor {
    bool operator()(const BSTEventSinkTravelMarkerStateChange_Event* a, const BSTEventSinkTravelMarkerStateChange_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkTravelMarkerStateChange_EventPtrArray& array, BSTEventSinkTravelMarkerStateChange_Event*& key, BSTEventSinkTravelMarkerStateChange_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTravelMarkerStateChange_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerCharacter_73

// @f4 0x140ed3280
namespace ns_IsInArray_PlayerCharacter_74 {
struct BSTEventSinkTravelMarkerStateChange_Event;  // BSTEventSink<TravelMarkerStateChange::Event>

// BSTArray<BSTEventSink<TravelMarkerStateChange::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkTravelMarkerStateChange_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkTravelMarkerStateChange_EventPtrArray& array, BSTEventSinkTravelMarkerStateChange_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTravelMarkerStateChange_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerCharacter_74

// @f4 0x140ed32e0
namespace ns_IsInArray_PlayerCharacter_75 {
struct BSTEventSinkWeaponAttack_Event;  // BSTEventSink<WeaponAttack::Event>

// BSTArray<BSTEventSink<WeaponAttack::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkWeaponAttack_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<WeaponAttack::Event>*, BSTEventSink<WeaponAttack::Event>*>: tells whether two items are the same.
struct BSTEventSinkWeaponAttack_EventEqualFunctor {
    bool operator()(const BSTEventSinkWeaponAttack_Event* a, const BSTEventSinkWeaponAttack_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkWeaponAttack_EventPtrArray& array, BSTEventSinkWeaponAttack_Event*& key, BSTEventSinkWeaponAttack_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkWeaponAttack_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerCharacter_75

// @f4 0x140ed3340
namespace ns_IsInArray_PlayerCharacter_76 {
struct BSTEventSinkWeaponAttack_Event;  // BSTEventSink<WeaponAttack::Event>

// BSTArray<BSTEventSink<WeaponAttack::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkWeaponAttack_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkWeaponAttack_EventPtrArray& array, BSTEventSinkWeaponAttack_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWeaponAttack_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerCharacter_76

// @f4 0x140ed33a0
namespace ns_IsInArray_PlayerCharacter_77 {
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
}   // namespace ns_IsInArray_PlayerCharacter_77

// @f4 0x140ed3400
namespace ns_IsInArray_PlayerCharacter_78 {
bool IsInArray_PlayerCharacter_6(uint8_t* arr, const uint64_t* key)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arr + 112);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = 0; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint64_t* buf = (*reinterpret_cast<uint32_t*>(arr) & 0x80000000)
            ? reinterpret_cast<const uint64_t*>(arr + 8)
            : *reinterpret_cast<const uint64_t* const*>(arr + 8);
        if (buf[i] == *key) {
            idx = i;
        }
    }
    return idx != static_cast<uint32_t>(-1);
}
}   // namespace ns_IsInArray_PlayerCharacter_78

// @f4 0x140ed3470
namespace ns_IsInArray_PlayerCharacter_79 {
bool IsInArray_PlayerCharacter_7(uint8_t* arr, const uint64_t* key)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arr + 112);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = 0; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint64_t* buf = (*reinterpret_cast<uint32_t*>(arr) & 0x80000000)
            ? reinterpret_cast<const uint64_t*>(arr + 8)
            : *reinterpret_cast<const uint64_t* const*>(arr + 8);
        if (buf[i] == *key) {
            idx = i;
        }
    }
    return idx != static_cast<uint32_t>(-1);
}
}   // namespace ns_IsInArray_PlayerCharacter_79

// @f4 0x140ed34e0
namespace ns_BSTScatterTableBase_KillTable_void_u_int_SayOnceTimeStampStruct_bool {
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

void BSTScatterTableBase_KillTable_void_u_int_SayOnceTimeStampStruct_bool(uint8_t* self, void (*fn)(void*, void*), bool freeTable) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 16) != nullptr) {
                fn(table, table + 4);
                *reinterpret_cast<void**>(table + 16) = nullptr;
            }
            table += 24;
        }
        if (freeTable) {
            HeapFree(*reinterpret_cast<void**>(self + 0x20));
            *reinterpret_cast<uint32_t*>(self + 4) = 0;
            *reinterpret_cast<void**>(self + 0x20) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(self + 4) = 0;
    }
    uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
    *reinterpret_cast<uint32_t*>(self + 8) = cap;
    *reinterpret_cast<uint32_t*>(self + 0xc) = cap;
}
}   // namespace ns_BSTScatterTableBase_KillTable_void_u_int_SayOnceTimeStampStruct_bool

// @f4 0x140ed35a0
namespace ns_BSTScatterTableBase_KillTable_void_TESQuest_QuestTargetArray_bool {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_void_TESQuest_QuestTargetArray_bool(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_void_TESQuest_QuestTargetArray_bool

// @f4 0x140ed3660
namespace ns_BSTScatterTableBase_KillTable_void_TESFaction_CrimeGoldStruct_bool {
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

void BSTScatterTableBase_KillTable_void_TESFaction_CrimeGoldStruct_bool(uint8_t* self, void (*fn)(void*, void*), bool freeTable) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 24) != nullptr) {
                fn(table, table + 8);
                *reinterpret_cast<void**>(table + 24) = nullptr;
            }
            table += 32;
        }
        if (freeTable) {
            HeapFree(*reinterpret_cast<void**>(self + 0x20));
            *reinterpret_cast<uint32_t*>(self + 4) = 0;
            *reinterpret_cast<void**>(self + 0x20) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(self + 4) = 0;
    }
    uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
    *reinterpret_cast<uint32_t*>(self + 8) = cap;
    *reinterpret_cast<uint32_t*>(self + 0xc) = cap;
}
}   // namespace ns_BSTScatterTableBase_KillTable_void_TESFaction_CrimeGoldStruct_bool

// @f4 0x140ed3720
namespace ns_BSTScatterTableBase_KillTable_void_TESFaction_FriendshipFactionsStruct_bool {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_void_TESFaction_FriendshipFactionsStruct_bool(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_void_TESFaction_FriendshipFactionsStruct_bool

// @f4 0x140ed37e0
namespace ns_BSTScatterTableBase_KillTable_void_TESFaction_StolenItemValueStruct_bool {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_void_TESFaction_StolenItemValueStruct_bool(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_void_TESFaction_StolenItemValueStruct_bool

// @f4 0x140ed38a0
namespace ns_BSTScatterTableBase_KillTable_PlayerCharacter {
// src: PC_PDB_2019 0x140ed38a0
// BSTScatterTableBase<... BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >,
// BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount> ...>::KillTable
//
// Empty every slot of the player's VATS effect-target table: hand each occupied
// key/value pair to the caller's functor, release the target stored in the slot
// and clear the slot's chain link; optionally give the slot array back to the
// memory manager. Either way the table ends up with no entries left.

extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

extern "C" {
void MemoryManager_Deallocate(void* apManager, void* apBlock, bool abFree);
void MemoryManager_UpdateInitState(void* apManager, unsigned int* apFence);
}

class TESObjectREFR;

// A reference handle: the 32-bit encoded form of a reference.
class BSPointerHandle
{
public:
    unsigned int uiHandle;   // 0x00
};

// src: PC_PDB_2019
class VatsEffectTarget
{
public:
    volatile long uiRefCount;   // 0x00
    ~VatsEffectTarget();
};

// src: PC_PDB_2019
template <class T>
class BSTSmartPointer
{
public:
    T* pObject;   // 0x00
};

// The memory manager's release path, as the smart pointer and the table use it.
inline void ReleaseBlock(void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apBlock, false);
}

inline void ReleaseTarget(VatsEffectTarget* apTarget)
{
    if (_InterlockedDecrement(&apTarget->uiRefCount) == 0)
    {
        apTarget->~VatsEffectTarget();
        ReleaseBlock(apTarget);
    }
}

typedef void VatsEffectVisitor(BSPointerHandle const&, BSTSmartPointer<VatsEffectTarget> const&);

// One slot of the table: the key, the target it maps to and the link that
// chains the slot to the next one. A null link marks a free slot.
struct VatsEffectTableEntry
{
    BSPointerHandle key;                        // 0x00
    char pad04[4];                              // 0x04
    BSTSmartPointer<VatsEffectTarget> value;    // 0x08
    VatsEffectTableEntry* pNext;                // 0x10
};

// The table: its counters, the end-of-chain sentinel and the slot array.
struct VatsEffectTable
{
    char pad00[4];                     // 0x00
    unsigned int uiSize;               // 0x04
    unsigned int uiFree;               // 0x08
    unsigned int uiLastFree;           // 0x0c
    VatsEffectTableEntry* pChainEnd;   // 0x10
    char pad18[8];                     // 0x18
    VatsEffectTableEntry* pTable;      // 0x20

    void KillTable(VatsEffectVisitor& aFunctor, bool abFreeMemory);
};

void VatsEffectTable::KillTable(VatsEffectVisitor& aFunctor, bool abFreeMemory)
{
    VatsEffectTableEntry* pEntry = this->pTable;
    if (pEntry != 0)
    {
        unsigned int uiSize = this->uiSize;
        if (uiSize != 0)
        {
            do
            {
                --uiSize;
                if (pEntry->pNext != 0)
                {
                    aFunctor(BSPointerHandle(pEntry->key), pEntry->value);
                    pEntry->pNext = 0;
                    VatsEffectTarget* pTarget = pEntry->value.pObject;
                    if (pTarget != 0)
                        ReleaseTarget(pTarget);
                }
                ++pEntry;
            } while (uiSize != 0);
        }
        if (abFreeMemory)
        {
            VatsEffectTableEntry* pBlock = this->pTable;
            ReleaseBlock(pBlock);
            this->uiSize = 0;
            this->pTable = 0;
        }
    }
    else
    {
        this->uiSize = 0;
    }
    unsigned int uiRemaining = this->uiSize;
    this->uiFree = uiRemaining;
    this->uiLastFree = uiRemaining;
}
}   // namespace ns_BSTScatterTableBase_KillTable_PlayerCharacter

// @f4 0x140ed39b0
namespace ns_BSTScatterTableBase_KillTable_PlayerCharacter_2 {
// Forward declarations
struct VatsEffectTarget;
struct ScrapHeap;

// Scatter table entry: 0x18 bytes total
// Layout from disassembly: [0]=Key(dword), [8]=Value(qword), [0x10]=pNext(qword)
struct ScatterEntry_Vats {
    unsigned int key;       // +0
    char pad[4];
    VatsEffectTarget* value; // +8
    void* pNext;            // +0x10
};

// BSTScatterTableBase for this template instantiation (size 40)
// Kernel base (offset 0): pad[4], uiSize(+4), uiFree(+8), uiLastFree(+0xc)
// ScrapAllocator base (offset 24): pThreadScrapHeap at +0x18
// Fields: pTable at +0x20
struct ScatterTable_Vats {
    char pad[4];            // +0
    unsigned int uiSize;    // +4
    unsigned int uiFree;    // +8
    unsigned int uiLastFree; // +0xc
    char padc[4];           // +0x10
    ScrapHeap* pThreadScrapHeap; // +0x18
    ScatterEntry_Vats* pTable;   // +0x20
};

// Callee declarations
extern "C" {
    void VatsEffectTarget_dtor(VatsEffectTarget* pPtr);
    void MemoryManager_Deallocate(void* cbuffer, void* pPtr, bool arg);
    void MemoryManager_UpdateInitState(char* cbuffer, unsigned* uiinitFence);
    void ScrapHeap_Deallocate(ScrapHeap* heap, void* pTable);
}

// Globals — extern "C" for correct RIP-relative relocations
extern "C" {
    extern unsigned char MemoryManager_Instance_cbuffer[];
    extern unsigned MemoryManager_Instance_uiinitFence;
}

typedef void (*KillFunctor_Vats)(unsigned* key, VatsEffectTarget** value);

void BSTScatterTableBase_KillTable_PlayerCharacter_2(
    ScatterTable_Vats* pTableBase,
    KillFunctor_Vats aFunctor,
    bool abFreeMemory)
{
    ScatterEntry_Vats* pEntry = pTableBase->pTable;
    if (pEntry != nullptr) {
        unsigned int i = pTableBase->uiSize;
        for (; i != 0;) {
            --i;
            if (pEntry->pNext != nullptr) {
                unsigned keyCopy = pEntry->key;
                aFunctor(&keyCopy, &pEntry->value);
                VatsEffectTarget* pPtr = pEntry->value;
                pEntry->pNext = nullptr;
                if (pPtr != nullptr && _InterlockedDecrement((long*)pPtr) == 0) {
                    VatsEffectTarget_dtor(pPtr);
                    if (MemoryManager_Instance_uiinitFence != 2) {
                        MemoryManager_UpdateInitState((char*)MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    }
                    MemoryManager_Deallocate((void*)MemoryManager_Instance_cbuffer, pPtr, false);
                }
            }
            pEntry += 1;
        }
        if (abFreeMemory) {
            ScrapHeap_Deallocate(pTableBase->pThreadScrapHeap, pTableBase->pTable);
            pTableBase->uiSize = 0;
            pTableBase->pTable = nullptr;
        }
    } else {
        pTableBase->uiSize = 0;
    }
    unsigned int uiSize = pTableBase->uiSize;
    pTableBase->uiFree = uiSize;
    pTableBase->uiLastFree = uiSize;
}
}   // namespace ns_BSTScatterTableBase_KillTable_PlayerCharacter_2

// @f4 0x140ed3aa0
namespace ns_BSTScatterTableBase_KillTable_BSContainer_HashMapDeleter_TESQuest_QuestTargetArray_bool {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

struct ArrayHolder {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct TableEntry {
    uint64_t field_00;
    ArrayHolder* holder;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    TableEntry* entries;
};

// Releases the arrays owned by the table's entries and optionally the entry storage.
void BSTScatterTableBase_KillTable_BSContainer_HashMapDeleter_TESQuest_QuestTargetArray_bool(Table* table, int unused, bool freeEntries) {
    TableEntry* entries = table->entries;
    if (entries) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            TableEntry* entry = entries;
            do {
                --remaining;
                if (entry->field_10) {
                    ArrayHolder* holder = entry->holder;
                    if (holder) {
                        if (holder->allocator.data) {
                            holder->allocator.Deallocate();
                            holder->base.size = 0;
                        }
                        BSTArrayBase_dtor(&holder->base);
                        BSTArrayHeapAllocator_dtor(&holder->allocator);
                        if (MemoryManager_Instance_uiinitFence != 2)
                            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, holder, false);
                    }
                    entry->field_10 = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeEntries) {
            void* memory = table->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSContainer_HashMapDeleter_TESQuest_QuestTargetArray_bool

// @f4 0x140ed3bc0
namespace ns_BGSLoadGameBuffer_LoadFormID_TESFaction_PlayerCharacter {
// src: RTTI
class TESFaction : public TESForm {
};

struct Reader;
bool BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a TESFaction; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_TESFaction_PlayerCharacter(Reader* reader, TESFaction** out)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID(reader, &formID);
    *out = dynamic_cast<TESFaction*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_TESFaction_PlayerCharacter

// @f4 0x140ed3c20
namespace ns_BSTGlobalEvent_Notify_PerkPointIncreaseEvent {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* BSTSingletonSDMBase_pinstanceS_260;
extern Owner* BSTSingletonSDMBase_pinstanceS_8;
extern Pool BSTSingletonSDMOpStaticBuffer_cBuffer_154;
Owner* BSTGlobalEvent_EventSource_PerkPointIncreaseEvent_ctor(Pool* pool, Part* part);
void BSTEventSource_PerkPointIncreaseEvent_Notify(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_PerkPointIncreaseEvent(Item* item)
{
    if (!BSTSingletonSDMBase_pinstanceS_260)
        BSTSingletonSDMBase_pinstanceS_260 = BSTGlobalEvent_EventSource_PerkPointIncreaseEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_154, &BSTSingletonSDMBase_pinstanceS_8->part);
    BSTEventSource_PerkPointIncreaseEvent_Notify(&BSTSingletonSDMBase_pinstanceS_260->part, item);
}
}   // namespace ns_BSTGlobalEvent_Notify_PerkPointIncreaseEvent

// @f4 0x140ed3c70
namespace ns_BSTGlobalEvent_Notify_QueueSurvivalBumpDownMessage {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* BSTSingletonSDMBase_pinstanceS_177;
extern Owner* BSTSingletonSDMBase_pinstanceS_8;
extern Pool BSTSingletonSDMOpStaticBuffer_cBuffer_76;
Owner* BSTGlobalEvent_EventSource_QueueSurvivalBumpDownMessage_ctor(Pool* pool, Part* part);
void BSTEventSource_QueueSurvivalBumpDownMessage_Notify(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_QueueSurvivalBumpDownMessage(Item* item)
{
    if (!BSTSingletonSDMBase_pinstanceS_177)
        BSTSingletonSDMBase_pinstanceS_177 = BSTGlobalEvent_EventSource_QueueSurvivalBumpDownMessage_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_76, &BSTSingletonSDMBase_pinstanceS_8->part);
    BSTEventSource_QueueSurvivalBumpDownMessage_Notify(&BSTSingletonSDMBase_pinstanceS_177->part, item);
}
}   // namespace ns_BSTGlobalEvent_Notify_QueueSurvivalBumpDownMessage

// @f4 0x140ed3cc0
namespace ns_BSTGlobalEvent_Notify_RevertPlayerCharacterEvent {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* BSTSingletonSDMBase_pinstanceS_175;
extern Owner* BSTSingletonSDMBase_pinstanceS_8;
extern Pool BSTSingletonSDMOpStaticBuffer_cBuffer_74;
Owner* BSTGlobalEvent_EventSource_RevertPlayerCharacterEvent_ctor(Pool* pool, Part* part);
void BSTEventSource_RevertPlayerCharacterEvent_Notify(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_RevertPlayerCharacterEvent(Item* item)
{
    if (!BSTSingletonSDMBase_pinstanceS_175)
        BSTSingletonSDMBase_pinstanceS_175 = BSTGlobalEvent_EventSource_RevertPlayerCharacterEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_74, &BSTSingletonSDMBase_pinstanceS_8->part);
    BSTEventSource_RevertPlayerCharacterEvent_Notify(&BSTSingletonSDMBase_pinstanceS_175->part, item);
}
}   // namespace ns_BSTGlobalEvent_Notify_RevertPlayerCharacterEvent

// @f4 0x140ed3d10
namespace ns_BSTGlobalEvent_Notify_HUDExperienceUpdateEvent {
struct Manager {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager* BSTSingletonSDMBase_pinstanceS_192;
extern Source* BSTSingletonSDMBase_pinstanceS_8;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_91[];
Manager* BSTGlobalEvent_EventSource_HUDExperienceUpdateEvent_ctor(void* storage, void* source);
void BSTEventSource_HUDExperienceUpdateEvent_Notify(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_HUDExperienceUpdateEvent(void* item)
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_192;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_HUDExperienceUpdateEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_91, BSTSingletonSDMBase_pinstanceS_8->data);
        BSTSingletonSDMBase_pinstanceS_192 = manager;
    }
    BSTEventSource_HUDExperienceUpdateEvent_Notify(manager->items, item);
}
}   // namespace ns_BSTGlobalEvent_Notify_HUDExperienceUpdateEvent

// @f4 0x140ed3d60
namespace ns_BSTGlobalEvent_Notify_PlayerAutoAimActorEvent {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* BSTSingletonSDMBase_pinstanceS_181;
extern Owner* BSTSingletonSDMBase_pinstanceS_8;
extern Pool BSTSingletonSDMOpStaticBuffer_cBuffer_80;
Owner* BSTGlobalEvent_EventSource_PlayerAutoAimActorEvent_ctor(Pool* pool, Part* part);
void BSTEventSource_PlayerAutoAimActorEvent_Notify(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_PlayerAutoAimActorEvent(Item* item)
{
    if (!BSTSingletonSDMBase_pinstanceS_181)
        BSTSingletonSDMBase_pinstanceS_181 = BSTGlobalEvent_EventSource_PlayerAutoAimActorEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_80, &BSTSingletonSDMBase_pinstanceS_8->part);
    BSTEventSource_PlayerAutoAimActorEvent_Notify(&BSTSingletonSDMBase_pinstanceS_181->part, item);
}
}   // namespace ns_BSTGlobalEvent_Notify_PlayerAutoAimActorEvent

// @f4 0x140ed3db0
namespace ns_MemoryLevelManager_OnMemoryFree_lambda_7cb54840 {
// The object reinitialised here.  src: reasoned name
struct Object
{
    uint8_t pad000[8];
};

// The status block shared by the setup and teardown calls.  src: reasoned name
struct Status
{
    uint8_t first;
    uint8_t second;
};

extern "C" void MemoryLevelManager_BeginMemoryFree(Object* self, Status* status, bool a, bool b);
extern "C" void TES_ClearAllCells(void* object, bool a, bool b);
extern "C" void MemoryLevelManager_FreeReleasedObjects(Object* self);
extern "C" void MemoryLevelManager_EndMemoryFree(Object* self, Status* status);

// The global whose subsystem is reinitialised.  src: reasoned name
extern "C" void* tes_2;

// Reinitialises the subsystem and its status block.  src: reasoned name
void MemoryLevelManager_OnMemoryFree_lambda_7cb54840(Object* self, void* unused)
{
    Status status;
    MemoryLevelManager_BeginMemoryFree(self, &status, false, true);
    TES_ClearAllCells(tes_2, false, true);
    MemoryLevelManager_FreeReleasedObjects(self);
    MemoryLevelManager_EndMemoryFree(self, &status);
}
}   // namespace ns_MemoryLevelManager_OnMemoryFree_lambda_7cb54840

// @f4 0x140ed3e70
namespace ns_BSTGlobalEvent_RegisterSink_BSTValueRequestEvent_PlayerCommandTypeEvent {
struct Manager {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager* BSTSingletonSDMBase_pinstanceS_239;
extern Source* BSTSingletonSDMBase_pinstanceS_8;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_137[];
Manager* BSTGlobalEvent_EventSource_ctor_HUDRolloverModel_7(void* storage, void* source);
void BSTEventSource_BSTValueRequestEvent_PlayerCommandTypeEvent_RegisterSink(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_RegisterSink_BSTValueRequestEvent_PlayerCommandTypeEvent(void* item)
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_239;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor_HUDRolloverModel_7(BSTSingletonSDMOpStaticBuffer_cBuffer_137, BSTSingletonSDMBase_pinstanceS_8->data);
        BSTSingletonSDMBase_pinstanceS_239 = manager;
    }
    BSTEventSource_BSTValueRequestEvent_PlayerCommandTypeEvent_RegisterSink(manager->items, item);
}
}   // namespace ns_BSTGlobalEvent_RegisterSink_BSTValueRequestEvent_PlayerCommandTypeEvent

// @f4 0x140ed3ec0
namespace ns_RemoveFirstEqual_PlayerCharacter {
// src: reasoned name (BSTArray<T>::Remove shape): finds the first entry equal to the given {pointer, flag} pair and
// removes it (BSTArray_BSTTuple_NiPointer_NiLight_bool_BSTArrayHeapAllocator_Remove, one item); returns whether it was found.

struct KeyFlagPair
{
    bool operator==(const KeyFlagPair& rhs) const { return key == rhs.key && flag == rhs.flag; }

    void* key;      // 00
    uint8_t flag;   // 08
};

class KeyFlagPairArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t GetItemIndex(const KeyFlagPair& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (((KeyFlagPair*)data)[i] == item)
                index = i;
        }
        return index;
    }

    void BSTArray_BSTTuple_NiPointer_NiLight_bool_BSTArrayHeapAllocator_Remove(uint32_t index, uint32_t count);   // RemoveAt
    bool Remove(const KeyFlagPair& item);
};

bool KeyFlagPairArray::Remove(const KeyFlagPair& item)
{
    uint32_t index = GetItemIndex(item);
    if (index != (uint32_t)-1)
        BSTArray_BSTTuple_NiPointer_NiLight_bool_BSTArrayHeapAllocator_Remove(index, 1);
    return index != (uint32_t)-1;
}
}   // namespace ns_RemoveFirstEqual_PlayerCharacter

// @f4 0x140ed3f40
namespace ns_RemoveFirstEqual_PlayerCharacter_2 {
extern "C" void BSTArray_BSTTuple_NiPointer_NiLight_bool_BSTArrayHeapAllocator_Remove(void* self, uint32_t index, int flag);

struct Cls {
    void* data;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t count;
};

extern "C" bool RemoveFirstEqual_PlayerCharacter(Cls* self, void* key)
{
    uint32_t count = self->count;
    uint32_t idx = 0xFFFFFFFF;
    uint32_t i = 0;
    if (count != 0) {
        uint64_t offset = 0;
        for (; i < count && idx == 0xFFFFFFFF; ++i, offset += 0x10) {
            uint8_t* base = static_cast<uint8_t*>(self->data);
            if (*reinterpret_cast<uint64_t*>(base + offset) == *reinterpret_cast<uint64_t*>(key)) {
                if (base[offset + 8] == *reinterpret_cast<uint8_t*>(static_cast<uint8_t*>(key) + 8)) {
                    idx = i;
                }
            }
        }
        if (idx != 0xFFFFFFFF) {
            BSTArray_BSTTuple_NiPointer_NiLight_bool_BSTArrayHeapAllocator_Remove(self, idx, 1);
        }
    }
    return idx != 0xFFFFFFFF;
}
}   // namespace ns_RemoveFirstEqual_PlayerCharacter_2

// @f4 0x140ed3fc0
namespace ns_BSTScatterTableKernel_SetAt_PlayerCharacter {
struct Val8 { uint32_t lo; uint32_t hi; };

struct ScatterEntry {
    uint32_t key;
    Val8 value;
    ScatterEntry* next;

    void Set(const uint32_t& newKey, const Val8& newValue, ScatterEntry* nextEntry) {
        key = newKey;
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_PlayerCharacter(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const Val8* value);
};

bool ScatterTable::InsertEntry(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const Val8* value) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_PlayerCharacter(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int_u_int(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_PlayerCharacter

// @f4 0x140ed4130
namespace ns_BSTScatterTableKernel_SetAt_PlayerCharacter_2 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_PlayerCharacter_2(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_PlayerCharacter_2(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_PlayerCharacter_2(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_PlayerCharacter_2(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_PlayerCharacter_2

// @f4 0x140ed47c0
namespace ns_BSTScatterTableKernel_SetAt_PlayerCharacter_6 {
struct RefCounted {
    volatile long refCount;
};

extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(MemoryManager* mm, uint32_t* state);
void VatsEffectTarget_dtor(RefCounted* obj);
}

struct SmartPtr {
    RefCounted* ptr;

    __forceinline SmartPtr& operator=(const SmartPtr& other) {
        RefCounted* old = ptr;
        RefCounted* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                VatsEffectTarget_dtor(old);
                if (MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Instance_cbuffer.Deallocate(old, false);
            }
        }
        return *this;
    }

    SmartPtr(const SmartPtr& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    SmartPtr value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry* next;

    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry(const uint32_t& newKey, const SmartPtr& newValue, BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntryKernel;
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* outHash, uint32_t key, uint32_t seed);

struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry* sentinel;

    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry* entries);

    // src: reasoned name (insert key / smart-pointer entry into scatter table without growing)
    bool InsertEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr* value);
};

bool BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntryKernel::InsertEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr* value) {
    bool result = false;
    if (entries) {
        BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry* freeEntry = GetNewEntry(entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int_u_int(&existingHash, entry->key, 0);
                    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry), entry, sizeof(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry));
                        home->next = freeEntry;
                        new (entry) BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_PlayerCharacter_6

// @f4 0x140ed49a0
namespace ns_BSTScatterTableKernel_SetAt_PlayerCharacter_7 {
struct RefCounted {
    volatile long refCount;
};

extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(MemoryManager* mm, uint32_t* state);
void VatsEffectTarget_dtor(RefCounted* obj);
}

struct SmartPtr {
    RefCounted* ptr;

    __forceinline SmartPtr& operator=(const SmartPtr& other) {
        RefCounted* old = ptr;
        RefCounted* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                VatsEffectTarget_dtor(old);
                if (MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Instance_cbuffer.Deallocate(old, false);
            }
        }
        return *this;
    }

    SmartPtr(const SmartPtr& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry {
    uint32_t key;
    SmartPtr value;
    ScatterEntry* next;

    ScatterEntry(const uint32_t& newKey, const SmartPtr& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_PlayerCharacter_7(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    // src: reasoned name (insert key / smart-pointer entry into scatter table without growing)
    bool InsertEntry(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr* value);
};

bool ScatterTable::InsertEntry(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr* value) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_PlayerCharacter_7(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int_u_int(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_PlayerCharacter_7

// @f4 0x140ed4b80
namespace ns_BSTScatterTableBase_SetAtImpl_PlayerCharacter {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_PlayerCharacter(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_PlayerCharacter(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_PlayerCharacter(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_PlayerCharacter(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_PlayerCharacter(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_PlayerCharacter

// @f4 0x140ed4c10
namespace ns_BSTScatterTableBase_SetAtImpl_PlayerCharacter_2 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_PlayerCharacter_2(ScatterTable* table);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_PlayerCharacter_2(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_PlayerCharacter_2(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_PlayerCharacter_2(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_PlayerCharacter_2(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_PlayerCharacter_2

// @f4 0x140ed4ca0
namespace ns_BSTScatterTableBase_SetAtImpl_PlayerCharacter_3 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_PlayerCharacter_3(ScatterTable* table);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_PlayerCharacter_3(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_PlayerCharacter_3(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_PlayerCharacter_3(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_PlayerCharacter_3(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_PlayerCharacter_3

// @f4 0x140ed4d30
namespace ns_BSTScatterTableBase_SetAtImpl_PlayerCharacter_4 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_PlayerCharacter_4(ScatterTable* table);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_PlayerCharacter_4(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_PlayerCharacter_4(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_PlayerCharacter_4(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_PlayerCharacter_4(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_PlayerCharacter_4

// @f4 0x140ed4dc0
namespace ns_BSTScatterTableBase_SetAtImpl_PlayerCharacter_5 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_PlayerCharacter_5(ScatterTable* table);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_PlayerCharacter_5(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_PlayerCharacter_5(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_PlayerCharacter_5(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_PlayerCharacter_5(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_PlayerCharacter_5

// @f4 0x140ed4e50
namespace ns_BSTScatterTableBase_SetAtImpl_PlayerCharacter_6 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_PlayerCharacter_6(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_PlayerCharacter_6(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_PlayerCharacter_6(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_PlayerCharacter_6(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_PlayerCharacter_6(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_PlayerCharacter_6

// @f4 0x140ed4ee0
namespace ns_BSTScatterTableBase_SetAtImpl_PlayerCharacter_7 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_PlayerCharacter_7(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_PlayerCharacter_7(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_PlayerCharacter_7(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_PlayerCharacter_7(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_PlayerCharacter_7(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_PlayerCharacter_7

// @f4 0x140ed4f70
namespace ns_SortedInsert_TESObjectREFR_lambda_2a26719a_BSScrapArrayAllocator {
extern "C" int32_t FindFirstGreaterEqualSorted_PlayerCharacter_2(void* self, void* param_rdx, void* param_r8, void** out);
extern "C" void BSTArray_TESObjectREFR_BSScrapArrayAllocator_Insert(void* self, uint32_t index, void* value);

extern "C" int32_t SortedInsert_TESObjectREFR_lambda_2a26719a_BSScrapArrayAllocator(void* self, void* param_rdx, void* param_r8)
{
    void* local;
    int32_t index = FindFirstGreaterEqualSorted_PlayerCharacter_2(self, param_rdx, param_r8, &local);
    if (index != -1) {
        BSTArray_TESObjectREFR_BSScrapArrayAllocator_Insert(self, (uint32_t)index, param_rdx);
    }
    return index;
}
}   // namespace ns_SortedInsert_TESObjectREFR_lambda_2a26719a_BSScrapArrayAllocator

// @f4 0x140ed4fc0
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_06eeb997 {
struct Node;

class Object {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual Node* unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168(bool flag);
};

struct Node {
    uint8_t unk00[0x128];
    Object** children;
    uint16_t capacity;
    uint16_t count;
};

struct Visitor {
    uint8_t* bytePtr;
};

int BSVisit_TraverseScenegraphAVObjects_lambda_06eeb997(Object* object, Visitor* visitor)
{
    int result = 0;
    if (object) {
        bool flag = (visitor->bytePtr[0] == 0);
        object->unk168(flag);
        Node* node = object->unk20();
        if (node) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object* child = node->children[i];
                result = BSVisit_TraverseScenegraphAVObjects_lambda_06eeb997(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_06eeb997

// @f4 0x140ed5070
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_505fc073 {
// addr: 0x140ed5070
// src: public symbol name, PC_PDB_2019 0x140ed5070

struct NPColl
{
    virtual void v00();
};

struct Lambda
{
    NPColl** m_best;
    float* m_mass;
};

struct Node;

struct AVObj
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual Node* IsNode();
};

struct Node : AVObj
{
};

struct Obj
{
    char pad[0x100];
    NPColl* m_coll;
};

struct Node2
{
    char pad[0x128];
    AVObj** m_data;
    char pad2[0x132 - 0x130];
    unsigned short m_count;
};

extern "C" float bhkNPCollisionObject_GetMass(NPColl* c);

int BSVisit_TraverseScenegraphNPCollision_lambda_505fc073(AVObj* o, const Lambda& v)
{
    unsigned int i = 0;
    int r = i;
    if (o)
    {
        NPColl* c = ((Obj*)o)->m_coll;
        if (c)
        {
            if (((void* (*)(NPColl*))(*(void***)c)[25])(c))
            {
                float m = bhkNPCollisionObject_GetMass(c);
                if (m > *v.m_mass)
                {
                    *v.m_mass = m;
                    *v.m_best = c;
                }
            }
        }
        Node2* n = (Node2*)o->IsNode();
        if (n)
        {
            unsigned int count = n->m_count;
            if (count)
            {
                unsigned long long off = i;
                do
                {
                    if (r == 1)
                        break;
                    AVObj* ch = *(AVObj**)(off + (unsigned long long)n->m_data);
                    r = BSVisit_TraverseScenegraphNPCollision_lambda_505fc073(ch, v);
                    ++i;
                    off += 8;
                } while (i < count);
            }
        }
    }
    return r;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_505fc073

// @f4 0x140ed5140
namespace ns_BSVisit_TraverseScenegraphNodes_lambda_72a26a41 {
// BSVisit_TraverseScenegraphNodes_lambda_72a26a41: walks a scene graph depth first. Each node is handed to lambda_72a26a41_operator_call with the visitor; its result 0
// goes on, 1 stops the whole walk and 2 skips the node's children. Objects that are not nodes are passed over.
// NiObject's slots follow CommonLibF4 NiObject.h (overloads declared in reverse); NiNode and its child array are
// private stand-ins with CommonLibF4's field names (NiNode.h, NiTArray.h); the visitor is opaque.

class NiRTTI;
class NiNode;

class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

class NiAVObject : public NiObject
{
};

struct NiTObjectArray
{
    uint8_t unknown000[0x8];
    NiAVObject** _data;
    uint8_t unknown010[0x2];
    uint16_t _freeIdx;
};

class NiNode : public NiAVObject
{
public:
    uint8_t unknown008[0x118];
    NiTObjectArray children;
};

class Visitor;

uint32_t lambda_72a26a41_operator_call(Visitor* visitor, NiNode* node);

uint32_t BSVisit_TraverseScenegraphNodes_lambda_72a26a41(NiAVObject* object, Visitor* visitor)
{
    uint32_t result = 0;
    if (object)
    {
        NiNode* node = object->IsNode();
        if (node)
        {
            result = lambda_72a26a41_operator_call(visitor, node);
            if (result == 2)
            {
                result = 0;
            }
            else
            {
                uint32_t count = node->children._freeIdx;
                for (uint32_t i = 0; i < count && result != 1; ++i)
                {
                    NiAVObject* child = node->children._data[i];
                    if (child)
                        result = BSVisit_TraverseScenegraphNodes_lambda_72a26a41(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNodes_lambda_72a26a41

// @f4 0x140ed5330
namespace ns_IAnimationGraphManagerHolder_VisitActiveGraph {
// IAnimationGraphManagerHolder_VisitActiveGraph: asks the object for a reference-counted result (its virtual function 4 fills a pointer); when it
// gives one, hands it with a_arg to BSAnimationGraphManager_VisitActiveGraph_PlayerCharacter, then drops the reference (deleting the result at zero).
// src: reasoned (the shape of a smart pointer local; name unknown)

class Result {
public:
    virtual ~Result();

    volatile long refCount;  // 08
};

void BSAnimationGraphManager_VisitActiveGraph_PlayerCharacter(Result* a_result, void* a_arg);

class Object {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Result** a_result);  // 20

    void IAnimationGraphManagerHolder_VisitActiveGraph(void* a_arg);
};

void Object::IAnimationGraphManagerHolder_VisitActiveGraph(void* a_arg)
{
    Result* result = 0;
    if (Unk04(&result)) {
        BSAnimationGraphManager_VisitActiveGraph_PlayerCharacter(result, a_arg);
    }
    Result* held = result;
    if (held && _InterlockedDecrement(&held->refCount) == 0) {
        delete held;
    }
}
}   // namespace ns_IAnimationGraphManagerHolder_VisitActiveGraph

// @f4 0x140ed53b0
namespace ns_BSScrapArray_BSTEventSource_BSMovementDataChangedEvent_ctor {
class BSTEventSourceBSMovementDataChangedEvent;  // BSTEventSource<BSMovementDataChangedEvent>
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSTEventSource<BSMovementDataChangedEvent>*>: a BSTArray<BSTEventSource<BSMovementDataChangedEvent>*, BSScrapArrayAllocator>.
class BSTEventSourceBSMovementDataChangedEventPtrScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTEventSourceBSMovementDataChangedEventPtrScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTEventSourceBSMovementDataChangedEventPtrScrapArray* BSTEventSourceBSMovementDataChangedEventPtrScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, sizeof(BSTEventSourceBSMovementDataChangedEvent*));
    return this;
}
}   // namespace ns_BSScrapArray_BSTEventSource_BSMovementDataChangedEvent_ctor

// @f4 0x140ed5420
namespace ns_BSScrapArray_BSTEventSource_BSTransformDeltaEvent_ctor {
class BSTEventSourceBSTransformDeltaEvent;  // BSTEventSource<BSTransformDeltaEvent>
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSTEventSource<BSTransformDeltaEvent>*>: a BSTArray<BSTEventSource<BSTransformDeltaEvent>*, BSScrapArrayAllocator>.
class BSTEventSourceBSTransformDeltaEventPtrScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTEventSourceBSTransformDeltaEventPtrScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTEventSourceBSTransformDeltaEventPtrScrapArray* BSTEventSourceBSTransformDeltaEventPtrScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, sizeof(BSTEventSourceBSTransformDeltaEvent*));
    return this;
}
}   // namespace ns_BSScrapArray_BSTEventSource_BSTransformDeltaEvent_ctor

// @f4 0x140ed5490
namespace ns_BSScrapArray_TESQuestTarget_ctor {
class TESQuestTarget;
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<TESQuestTarget*>: a BSTArray<TESQuestTarget*, BSScrapArrayAllocator>.
class TESQuestTargetPtrScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    TESQuestTargetPtrScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
TESQuestTargetPtrScrapArray* TESQuestTargetPtrScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, sizeof(TESQuestTarget*));
    return this;
}
}   // namespace ns_BSScrapArray_TESQuestTarget_ctor

// @f4 0x140ed5500
namespace ns_BSScrapArray_BGSBehaviorRootData_ctor_void {
struct InitializedOwner { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void BSTArrayBase_ctor(void* child);

InitializedOwner* BSScrapArray_BGSBehaviorRootData_ctor_void(InitializedOwner* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace ns_BSScrapArray_BGSBehaviorRootData_ctor_void

// @f4 0x140ed5530
namespace ns_BSTAnimationGraphDataChannel_ctor_PlayerCharacter {
// BSFixedString: one pooled string pointer.  src: symbol map (copy constructor name)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    const char* data;
};

class Actor;
class PlayerControllerXRawChannel;

// Intrusive reference count base.  src: reasoned (zeroed before the vtable store, i.e. by a base constructor)
struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}
    uint32_t refCount;
};

// src: RTTI (BSAnimationGraphChannel): a named, reference-counted channel feeding a value into an animation graph
class BSAnimationGraphChannel : public BSIntrusiveRefCounted {
public:
    // Copies the name; the count is zeroed by the base.
    BSAnimationGraphChannel(const BSFixedString& name) : name(name) {}
    virtual ~BSAnimationGraphChannel();

    BSFixedString name;
};

// src: RTTI (BSTAnimationGraphDataChannel<Ref, T, Channel>): the channel's value and the object it reads it from
template <class Ref, class T, class Channel>
class BSTAnimationGraphDataChannel : public BSAnimationGraphChannel {
public:
    // Zeroes the value before copying the initial one.
    BSTAnimationGraphDataChannel(const BSFixedString& name, Ref* ref, const T& initial)
        : BSAnimationGraphChannel(name), value(0), ref(ref)
    {
        value = initial;
    }
    virtual ~BSTAnimationGraphDataChannel();

    T value;
    Ref* ref;
};

// src: RTTI (constructor of the BSTAnimationGraphDataChannel whose vtable it stores)
template BSTAnimationGraphDataChannel<Actor, float, PlayerControllerXRawChannel>::BSTAnimationGraphDataChannel(
    const BSFixedString& name, Actor* ref, const float& initial);
}   // namespace ns_BSTAnimationGraphDataChannel_ctor_PlayerCharacter

// @f4 0x140ed5590
namespace ns_BSTAnimationGraphDataChannel_ctor_PlayerCharacter_2 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    int m18; // +0x18
    uint8_t pad1c[0x4];
    void* m20; // +0x20
    uint8_t pad28[0x18];
    void* m40; // +0x40
};

struct Object2
{
    int m0; // +0x0
};

extern unsigned char BSAnimationGraphChannel_vftable[];
extern unsigned char BSTAnimationGraphDataChannel_vftable_7[];
extern unsigned char BSTAnimationGraphDataChannel_vftable_8[];
void PlayerControllerXSmoothedChannel_Actor_float_ctor(void*);
void BSFixedString_ctor_BSFixedString(void*, void*, void*, void*);

void* BSTAnimationGraphDataChannel_ctor_PlayerCharacter(Object* arChannelName, void* arObject, void* arInitialVal, Object2* apArg1)
{
    arChannelName->m8 = 0;
    (&arChannelName->m0)[0] = BSAnimationGraphChannel_vftable;
    BSFixedString_ctor_BSFixedString(&arChannelName->m10, arObject, arInitialVal, apArg1);
    arChannelName->m18 = 0;
    PlayerControllerXSmoothedChannel_Actor_float_ctor(&arChannelName->m20);
    arChannelName->m40 = arInitialVal;
    arChannelName->m0 = BSTAnimationGraphDataChannel_vftable_7;
    arChannelName->m20 = BSTAnimationGraphDataChannel_vftable_8;
    arChannelName->m18 = apArg1->m0;
    return arChannelName;
}
}   // namespace ns_BSTAnimationGraphDataChannel_ctor_PlayerCharacter_2

// @f4 0x140ed5680
namespace ns_BSTAnimationGraphDataChannel_ctor_PlayerCharacter_4 {
// BSFixedString: one pooled string pointer.  src: symbol map (copy constructor name)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    const char* data;
};

class Actor;
class PlayerControllerYRawChannel;

// Intrusive reference count base.  src: reasoned (zeroed before the vtable store, i.e. by a base constructor)
struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}
    uint32_t refCount;
};

// src: RTTI (BSAnimationGraphChannel): a named, reference-counted channel feeding a value into an animation graph
class BSAnimationGraphChannel : public BSIntrusiveRefCounted {
public:
    // Copies the name; the count is zeroed by the base.
    BSAnimationGraphChannel(const BSFixedString& name) : name(name) {}
    virtual ~BSAnimationGraphChannel();

    BSFixedString name;
};

// src: RTTI (BSTAnimationGraphDataChannel<Ref, T, Channel>): the channel's value and the object it reads it from
template <class Ref, class T, class Channel>
class BSTAnimationGraphDataChannel : public BSAnimationGraphChannel {
public:
    // Zeroes the value before copying the initial one.
    BSTAnimationGraphDataChannel(const BSFixedString& name, Ref* ref, const T& initial)
        : BSAnimationGraphChannel(name), value(0), ref(ref)
    {
        value = initial;
    }
    virtual ~BSTAnimationGraphDataChannel();

    T value;
    Ref* ref;
};

// src: RTTI (constructor of the BSTAnimationGraphDataChannel whose vtable it stores)
template BSTAnimationGraphDataChannel<Actor, float, PlayerControllerYRawChannel>::BSTAnimationGraphDataChannel(
    const BSFixedString& name, Actor* ref, const float& initial);
}   // namespace ns_BSTAnimationGraphDataChannel_ctor_PlayerCharacter_4

// @f4 0x140ed56e0
namespace ns_BSTAnimationGraphDataChannel_ctor_PlayerCharacter_5 {
// The smoothed channel constructed inside the data channel.  src: RTTI
struct SmoothedChannel {
    void* vtbl;      // 0x00
    void* field08;   // 0x08
    uint32_t field10;// 0x10
    float field14;   // 0x14
    float field18;   // 0x18
    float field1c;   // 0x1c
};

// A channel of an animation graph: its vtable, the cached name and the smoothed channel.  src: RTTI
struct AnimationGraphDataChannel {
    void* vtbl;                    // 0x00
    uint32_t field08;              // 0x08
    void* name;                    // 0x10  BSFixedString
    uint32_t field18;              // 0x18
    SmoothedChannel smoothed;      // 0x20
    void* owner;                   // 0x40
};

extern "C" void* BSAnimationGraphChannel_vftable;  // ??_7BSAnimationGraphChannel@@6B@
extern "C" void* BSTAnimationGraphDataChannel_vftable_5;  // ??_7?$BSTAnimationGraphDataChannel@VActor@@MVPlayerControllerYSmoothedChannel@@@@6B@
extern "C" void* BSTAnimationGraphDataChannel_vftable_6;  // ??_7?$BSTAnimationGraphDataChannel@...+...@@6B?$PlayerControllerYSmoothedChannel...
extern "C" void BSFixedString_ctor_BSFixedString(void* dst, const void* src);   // BSFixedString copy constructor
extern "C" void PlayerControllerYSmoothedChannel_Actor_float_ctor(SmoothedChannel* channel);      // PlayerControllerYSmoothedChannel constructor

// Builds a smoothed animation graph data channel.  src: RTTI
AnimationGraphDataChannel* BSTAnimationGraphDataChannel_ctor_PlayerCharacter_2(AnimationGraphDataChannel* self, const void* name,
                                         void* owner, const uint32_t* value)
{
    void** vt = &self->vtbl;
    self->field08 = 0;
    *vt = &BSAnimationGraphChannel_vftable;
    BSFixedString_ctor_BSFixedString(&self->name, name);
    self->field18 = 0;
    PlayerControllerYSmoothedChannel_Actor_float_ctor(&self->smoothed);
    self->owner = owner;
    self->vtbl = &BSTAnimationGraphDataChannel_vftable_5;
    self->smoothed.vtbl = &BSTAnimationGraphDataChannel_vftable_6;
    self->field18 = *value;
    return self;
}
}   // namespace ns_BSTAnimationGraphDataChannel_ctor_PlayerCharacter_5

// @f4 0x140ed5840
#pragma push_macro("BSTAnimationGraphDataChannel_ctor_PlayerCharacter_3")
namespace ns_BSTAnimationGraphDataChannel_ctor_PlayerCharacter_8 {
// addr: 0x140ed5840
// src: PC_PDB_2019 0x140ed5840
// src: public symbol name, PC_PDB_2019 0x140ed5840

class Actor;

class BSFixedString // size 0x8
{
public:
    BSFixedString(const BSFixedString& arOther) throw();
    ~BSFixedString() throw();

    void* pData;
};

// BSIntrusiveRefCounted
struct BSIntrusiveRefCounted_140ed5840
{
    BSIntrusiveRefCounted_140ed5840() : uiRefCount(0) {}

    uint32_t uiRefCount;
};

class BSAnimationGraphChannel : public BSIntrusiveRefCounted_140ed5840
{
public:
    BSAnimationGraphChannel(const BSFixedString& arChannelName) : ChannelName(arChannelName), iValue(0) {}
    virtual ~BSAnimationGraphChannel();
    virtual void PollChannelUpdateImpl(bool abForce) = 0;
    virtual void ResetImpl() = 0;

    BSFixedString ChannelName;
    int32_t iValue;
};

template <class T, class Val>
class PlayerFirstSpeedSmoothedChannel // size 0x28
{
public:
    PlayerFirstSpeedSmoothedChannel() throw();
    virtual ~PlayerFirstSpeedSmoothedChannel();

    uint8_t pad08[0x20];
};

template <class T, class Val, template <class, class> class Channel>
class BSTAnimationGraphDataChannel : public BSAnimationGraphChannel, public Channel<T, Val>
{
public:
    BSTAnimationGraphDataChannel(const BSFixedString& arChannelName, const T& arObject, const Val& arInitialVal);
    virtual ~BSTAnimationGraphDataChannel();
    virtual void PollChannelUpdateImpl(bool abForce);
    virtual void ResetImpl();

    const T& rotObject;
};

typedef BSTAnimationGraphDataChannel<Actor, float, PlayerFirstSpeedSmoothedChannel> PlayerFirstSpeedChannel;

#define BSTAnimationGraphDataChannel_ctor_PlayerCharacter_3 BSTAnimationGraphDataChannel

template <>
PlayerFirstSpeedChannel::BSTAnimationGraphDataChannel_ctor_PlayerCharacter_3(const BSFixedString& arChannelName, const Actor& arObject, const float& arInitialVal)
    : BSAnimationGraphChannel(arChannelName), rotObject(arObject)
{
    iValue = *(const int32_t*)&arInitialVal;
}
}   // namespace ns_BSTAnimationGraphDataChannel_ctor_PlayerCharacter_8
#pragma pop_macro("BSTAnimationGraphDataChannel_ctor_PlayerCharacter_3")

// @f4 0x140ed58c0
namespace ns_BSTAnimationGraphDataChannel_ctor_PlayerCharacter_9 {
// src: RTTI (vtable symbol names these classes)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& copy);
    void* data;
};

// src: RTTI
class Actor {};

// src: RTTI
struct BSAnimationGraphChannelData {
    BSAnimationGraphChannelData() : field8(0) {}
    uint32_t field8;
};

// src: RTTI
class BSAnimationGraphChannel : public BSAnimationGraphChannelData {
public:
    BSAnimationGraphChannel(const BSFixedString& name) : name(name), field18(0) {}
    virtual void ChannelVirtual() {}
    virtual void SmoothedVirtual() {}

    BSFixedString name;
    uint32_t field18;
};

// src: RTTI
template <class T, class U>
class PlayerPitchDeltaSmoothedChannel {
public:
    PlayerPitchDeltaSmoothedChannel();
    virtual void SmoothedVirtual() {}
    void* data[3];
};

// src: RTTI
template <class T1, class T2, template <class, class> class Channel>
class BSTAnimationGraphDataChannel : public BSAnimationGraphChannel, public Channel<T1, T2> {
public:
    BSTAnimationGraphDataChannel(const BSFixedString& name, void* field40, const uint32_t* value);
    virtual void ChannelVirtual() {}
    virtual void SmoothedVirtual() {}

    void* field40;
};

// src: RTTI
template <class T1, class T2, template <class, class> class Channel>
BSTAnimationGraphDataChannel<T1, T2, Channel>::BSTAnimationGraphDataChannel(
    const BSFixedString& name, void* a_field40, const uint32_t* a_value)
    : BSAnimationGraphChannel(name),
      Channel<T1, T2>(),
      field40(a_field40)
{
    this->field18 = *a_value;
}

template class BSTAnimationGraphDataChannel<Actor, float, PlayerPitchDeltaSmoothedChannel>;
}   // namespace ns_BSTAnimationGraphDataChannel_ctor_PlayerCharacter_9

// @f4 0x140ed5940
namespace ns_BSTArray_BSTEventSink_BGSActorCellEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_BGSActorCellEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_BGSActorCellEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140ed5960
namespace ns_BSTArray_BSTEventSink_BGSActorDeathEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_BGSActorDeathEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_BGSActorDeathEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140ed5980
namespace ns_BSTArray_ctor_PlayerCharacter {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_PlayerCharacter(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_PlayerCharacter

// @f4 0x140ed59a0
namespace ns_BSTArray_BSTEventSink_Bounty_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_Bounty_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_Bounty_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140ed59c0
namespace ns_BSTArray_BSTEventSink_ChestLooted_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_ChestLooted_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_ChestLooted_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140ed59e0
namespace ns_BSTArray_BSTEventSink_CorpseEaten_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_CorpseEaten_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_CorpseEaten_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140ed5a00
namespace ns_BSTArray_BSTEventSink_CriticalHitEvent_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_CriticalHitEvent_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_CriticalHitEvent_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140ed5a20
namespace ns_BSTArray_ctor_PlayerCharacter_2 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_PlayerCharacter_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_PlayerCharacter_2

// @f4 0x140ed5a40
namespace ns_BSTArray_BSTEventSink_DaysJailed_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_DaysJailed_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_DaysJailed_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140ed5a60
namespace ns_BSTArray_BSTEventSink_FatmanDeaths_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_FatmanDeaths_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_FatmanDeaths_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140ed5a80
namespace ns_BSTArray_BSTEventSink_FinePaid_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_FinePaid_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_FinePaid_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140ed5aa0
namespace ns_BSTArray_ctor_PlayerCharacter_3 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_PlayerCharacter_3(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_PlayerCharacter_3

// @f4 0x140ed5ac0
namespace ns_BSTArray_ctor_PlayerCharacter_4 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_PlayerCharacter_4(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_PlayerCharacter_4

// @f4 0x140ed5ae0
namespace ns_BSTArray_BSTEventSink_FusionCoreEjected_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_FusionCoreEjected_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_FusionCoreEjected_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140ed5b00
namespace ns_BSTArray_ctor_PlayerCharacter_5 {
struct ArrayStorage
{
    void* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
};

struct ArrayCount
{
    uint32_t length;
};

ArrayStorage* BSTArrayHeapAllocator_ctor(ArrayStorage* storage);
ArrayCount* BSTArrayBase_ctor(ArrayCount* count);

struct Array
{
    ArrayStorage storage;
    ArrayCount count;

    Array* BSTArray_ctor_PlayerCharacter_5();
};

Array* Array::BSTArray_ctor_PlayerCharacter_5()
{
    BSTArrayHeapAllocator_ctor(&storage);
    BSTArrayBase_ctor(&count);
    return this;
}
}   // namespace ns_BSTArray_ctor_PlayerCharacter_5

// @f4 0x140ed5b20
namespace ns_BSTArray_BSTEventSink_InvestmentMade_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_InvestmentMade_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_InvestmentMade_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140ed5b40
namespace ns_BSTArray_BSTEventSink_ItemCrafted_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_ItemCrafted_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_ItemCrafted_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140ed5b60
namespace ns_BSTArray_BSTEventSink_ItemPickpocketed_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_ItemPickpocketed_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_ItemPickpocketed_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140ed5b80
namespace ns_BSTArray_BSTEventSink_ItemSteal_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_ItemSteal_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_ItemSteal_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140ed5ba0
namespace ns_BSTArray_BSTEventSink_JailEscape_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_JailEscape_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_JailEscape_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140ed5bc0
namespace ns_BSTArray_BSTEventSink_Jailing_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_Jailing_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_Jailing_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140ed5be0
namespace ns_BSTArray_BSTEventSink_JunkItemFound_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_JunkItemFound_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_JunkItemFound_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140ed5c00
namespace ns_BSTArray_BSTEventSink_LevelIncrease_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_LevelIncrease_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_LevelIncrease_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140ed5c20
namespace ns_BSTArray_ctor_PlayerCharacter_6 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_PlayerCharacter_6(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_PlayerCharacter_6

// @f4 0x140ed5c40
namespace ns_BSTArray_BSTEventSink_MineDisarmed_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_MineDisarmed_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_MineDisarmed_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140ed5c60
namespace ns_BSTArray_ctor_PlayerCharacter_7 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_PlayerCharacter_7(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_PlayerCharacter_7

// @f4 0x140ed5c80
namespace ns_BSTArray_ctor_PlayerCharacter_8 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_PlayerCharacter_8(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_PlayerCharacter_8

// @f4 0x140ed5ca0
namespace ns_BSTArray_BSTEventSink_PlayerAddicted_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_PlayerAddicted_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_PlayerAddicted_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140ed5cc0
namespace ns_BSTArray_ctor_PlayerCharacter_9 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_PlayerCharacter_9(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_PlayerCharacter_9

// @f4 0x140ed5ce0
namespace ns_BSTArray_ctor_PlayerCharacter_10 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_PlayerCharacter_10(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_PlayerCharacter_10

// @f4 0x140ed5d00
namespace ns_BSTArray_ctor_PlayerCharacter_11 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_PlayerCharacter_11(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_PlayerCharacter_11

// @f4 0x140ed5d20
namespace ns_BSTArray_ctor_PlayerCharacter_12 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_PlayerCharacter_12(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_PlayerCharacter_12

// @f4 0x140ed5d40
namespace ns_BSTArray_BSTEventSink_PoisonedWeapon_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_PoisonedWeapon_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_PoisonedWeapon_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140ed5d60
namespace ns_BSTArray_ctor_PlayerCharacter_13 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_PlayerCharacter_13(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_PlayerCharacter_13

// @f4 0x140ed5d80
namespace ns_BSTArray_BSTEventSink_RicochetHit_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_RicochetHit_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_RicochetHit_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140ed5da0
namespace ns_BSTArray_BSTEventSink_SandmanKill_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_SandmanKill_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_SandmanKill_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140ed5dc0
namespace ns_BSTArray_ctor_PlayerCharacter_14 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_PlayerCharacter_14(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_PlayerCharacter_14

// @f4 0x140ed5de0
namespace ns_BSTArray_BSTEventSink_TerminalHacked_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TerminalHacked_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TerminalHacked_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140ed5e00
namespace ns_BSTArray_ctor_PlayerCharacter_15 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_PlayerCharacter_15(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_PlayerCharacter_15

// @f4 0x140ed5e20
namespace ns_BSTArray_BSTEventSink_WeaponAttack_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_WeaponAttack_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_WeaponAttack_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140ed5e40
namespace ns_BSTArray_BSTEventSink_PositionPlayerEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_PositionPlayerEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_PositionPlayerEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140ed5e60
namespace ns_BSTArray_ctor_u_int_PlayerCharacter {
// A scratch-memory allocator: a block pointer, a second pointer and a capacity.
class BSScrapArrayAllocator {
public:
    void* field_00;
    void* field_08;
    uint32_t field_10;
};

struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t itemSize);

// Constructs an empty scratch array and reserves room for the requested number of eight byte items.
ScrapArray* BSTArray_ctor_u_int_PlayerCharacter(ScrapArray* array, uint32_t capacity)
{
    array->allocator.field_00 = 0;
    array->allocator.field_08 = 0;
    array->allocator.field_10 = 0;
    BSTArrayBase_ctor(&array->base);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    BSTArrayBase_InitialReserve(&array->base, functor, capacity, 8);
    return array;
}
}   // namespace ns_BSTArray_ctor_u_int_PlayerCharacter
