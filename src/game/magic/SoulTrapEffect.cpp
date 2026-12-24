// Functions of game/magic/SoulTrapEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <new>
#include "Setting.h"
#include <atomic>
#include "BSTArray.h"

// @f4 0x140c839d0
namespace ns_SoulTrapEffect_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool SoulTrapEffect_lambda_3917b636_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_SoulTrapEffect_lambda_3917b636_operator_call

// @f4 0x140c83a20
namespace ns_SoulTrapEffect_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool SoulTrapEffect_lambda_4b841932_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_SoulTrapEffect_lambda_4b841932_operator_call

// @f4 0x140c83a70
namespace ns_SoulTrapEffect_Instantiate {
extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern uint8_t MemoryManager_Instance_cbuffer[];
    extern void* SoulTrapEffect_vftable[];
    void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
    void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
    void* ActiveEffect_ctor(void* mem, void* a, void* b, void* c);
}

struct Tls {
    uint32_t prev;
    Tls(uint32_t v) : prev(etMemContextS) { etMemContextS = v; }
    ~Tls() { etMemContextS = prev; }
};

struct Obj {
    void* vtbl;
};

// Allocates and constructs an active effect instance under guarded TLS state.
// src: reasoned name
void* CreateEffect(void* a, void* b, void* c) {
    Tls guard(0x5c);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Obj* obj = (Obj*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x98, 0, false);
    if (obj) {
        ActiveEffect_ctor(obj, a, b, c);
        obj->vtbl = SoulTrapEffect_vftable;
    } else {
        obj = 0;
    }
    return obj;
}
}   // namespace ns_SoulTrapEffect_Instantiate

// @f4 0x140c83b30
namespace ns_SoulTrapEffect_CheckTarget {
// src: PC_PDB_2019 0x140c83b30 (SoulTrapEffect::CheckTarget); stand-in types are private.

struct LocalActor;
extern LocalActor* TESObjectREFR_pPlayerRefr;        // the player

struct ActorHandle {
    ActorHandle() : handle(0) {}
    ActorHandle(const ActorHandle& other) : handle(other.handle) {}
    uint32_t handle;
};

struct LocalMagicTarget {
    uint64_t unk00;
};

struct HandleRefObject {
    struct VTable { void* unk00; void (*DeleteThis)(HandleRefObject* self); };
    VTable* vtable;
    long refCount;
};

struct LocalActor {
    bool IsPlayerRef() const { return this == TESObjectREFR_pPlayerRefr; }
    ActorHandle Actor_GetActorHandle();   // Actor::GetActorHandle
    void** vtable;
    uint64_t unk08, unk10, unk18;
    HandleRefObject handleRef;  // +0x20
    uint64_t unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unka0, unka8, unkb0, unkb8;
    uint64_t unkc0, unkc8, unkd0, unkd8, unke0, unke8, unkf0, unkf8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128;
    uint32_t flags;                       // +0x130
};

struct CheckTargetArgs {
    LocalMagicTarget* target;
    LocalActor* caster;
};

struct NiPointer {
    LocalActor* m_pObject;
    NiPointer() : m_pObject(0) {}
    operator LocalActor*() const { return m_pObject; }
};

typedef bool (*IsDead)(LocalActor* self, bool arg);

extern ActorHandle BSUntypedPointerHandle_21_5_hNull;   // the invalid handle
extern LocalActor* TESObjectREFR_pPlayerRefr;        // the player

LocalActor* MagicTarget_GetTargetAsActor(LocalMagicTarget* target);                 // MagicTarget::GetTargetAsActor
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle& handle, NiPointer& out); // GetSmartPointer
bool Actor_GetEssential(LocalActor* actor, bool arg);                           // Actor::GetEssential
int Actor_GetSoulLevel(LocalActor* actor);                                      // Actor::GetSoulLevel

bool SoulTrapEffect_CheckTarget(CheckTargetArgs* args)
{
    LocalActor* target = args->target ? MagicTarget_GetTargetAsActor(args->target) : 0;
    ActorHandle casterHandle = args->caster ? ActorHandle(args->caster->Actor_GetActorHandle()) : BSUntypedPointerHandle_21_5_hNull;

    NiPointer found;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(casterHandle, found);
    NiPointer caster = found;

    bool result = target != 0
        && caster != 0
        && target != TESObjectREFR_pPlayerRefr
        && !((IsDead)target->vtable[0xc0])(target, false)
        && (target->flags & 0x1e0000) != 0x20000
        && !Actor_GetEssential(target, !caster.m_pObject->IsPlayerRef())
        && Actor_GetSoulLevel(target) != 0;

    if (caster != 0) {
        HandleRefObject* ref = &caster.m_pObject->handleRef;
        if ((_InterlockedDecrement(&ref->refCount) & 0x3ff) == 0)
            ref->vtable->DeleteThis(ref);
    }

    return result;
}
}   // namespace ns_SoulTrapEffect_CheckTarget

// @f4 0x140c83c40
namespace ns_SoulTrapEffect_Update {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x38];
    int m38;
    uint8_t pad3c[0x1c];
    void* m58;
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
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf151();
    virtual void vf152();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void vf158();
    virtual void vf159();
    virtual void vf160();
    virtual void vf161();
    virtual void vf162();
    virtual void vf163();
    virtual void vf164();
    virtual void vf165();
    virtual void vf166();
    virtual void vf167();
    virtual void vf168();
    virtual void vf169();
    virtual void vf170();
    virtual void vf171();
    virtual void vf172();
    virtual void vf173();
    virtual void vf174();
    virtual void vf175();
    virtual void vf176();
    virtual void vf177();
    virtual void vf178();
    virtual void vf179();
    virtual void vf180();
    virtual void vf181();
    virtual void vf182();
    virtual void vf183();
    virtual void vf184();
    virtual void vf185();
    virtual void vf186();
    virtual void vf187();
    virtual void vf188();
    virtual void vf189();
    virtual void vf190();
    virtual void vf191();
    virtual unsigned char vf192(int);
};

struct Object3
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
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf151();
    virtual void vf152();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void vf158();
    virtual void vf159();
    virtual void vf160();
    virtual void vf161();
    virtual void vf162();
    virtual void vf163();
    virtual void vf164();
    virtual void vf165();
    virtual void vf166();
    virtual void vf167();
    virtual void vf168();
    virtual void vf169();
    virtual void vf170();
    virtual void vf171();
    virtual void vf172();
    virtual void vf173();
    virtual void vf174();
    virtual void vf175();
    virtual void vf176();
    virtual void vf177();
    virtual void vf178();
    virtual void vf179();
    virtual void vf180();
    virtual void vf181();
    virtual void vf182();
    virtual void vf183();
    virtual void vf184();
    virtual void vf185();
    virtual void vf186();
    virtual void vf187();
    virtual void vf188();
    virtual void vf189();
    virtual void vf190();
    virtual void vf191();
    virtual unsigned char vf192(int);
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

void* BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(void*, void*);
void* ActiveEffect_Dispel(void*, int);
Object2* MagicTarget_GetTargetAsActor(void*);

void SoulTrapEffect_Update(Object* apArg1, float delta)
{
    void* tmp;
    int tmp2;
    Object4* value10;
    Object2* result;
    int value3;
    void* result2;
    void* value8;
    Object3* value5;
    unsigned char result3;
    unsigned char result4;
    void* result5;
    Object5* sub;
    long result6;
    void* result7;
    Object2* value2;
    if (apArg1->m58 != 0)
    {
        result = (Object2*)MagicTarget_GetTargetAsActor(apArg1->m58);
        value2 = result;
    }
    else
    {
        value2 = 0;
    }
    tmp2 = apArg1->m38;
    value3 = apArg1->m38;
    tmp = 0;
    result2 = BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(&tmp2, &tmp);
    value8 = tmp;
    if (value2 != 0)
    {
        value5 = (Object3*)tmp;
        result3 = value2->vf192(0);
        if (result3 == 0 && value5 != 0)
        {
            result4 = value5->vf192(0);
            if (result4 == 0)
            {
                value10 = (Object4*)value5;
                goto L_83;
            }
        }
        value8 = value5;
    }
    result5 = ActiveEffect_Dispel(apArg1, 0);
    value10 = (Object4*)value8;
L_83: ;
    if (value10 != 0)
    {
        sub = (Object5*)&value10->m20;
        result6 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result6 - 1) & 0x3ff) == 0)
        {
            result7 = sub->vf1();
        }
    }
}
}   // namespace ns_SoulTrapEffect_Update

// @f4 0x140c83d00
namespace ns_SoulTrapEffect_Finish {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x38];
    int m38; // +0x38
    uint8_t pad3c[0x1c];
    void* m58; // +0x58
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


void* BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(void*, void*);
void* MagicTarget_GetTargetAsActor(void*);
void* Actor_TrapSoul(void*, void*);

void SoulTrapEffect_Finish(Object* apArg1)
{
    void* tmp;
    int tmp2;
    void* value2;
    if (apArg1->m58 != 0)
    {
        void* result = MagicTarget_GetTargetAsActor(apArg1->m58);
        value2 = result;
    }
    else
    {
        value2 = 0;
    }
    tmp2 = apArg1->m38;
    tmp = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(&tmp2, &tmp);
    void* value11 = tmp;
    if (tmp != 0)
    {
        Object2* value7 = (Object2*)tmp;
        if (value2 != 0)
        {
            void* value5 = tmp;
            Actor_TrapSoul(tmp, value2);
            value7 = (Object2*)value5;
        }
        Object3* sub = (Object3*)&value7->m20;
        long result4 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result4 - 1) & 0x3ff) == 0)
        {
            sub->vf1();
        }
        value11 = value7;
    }
}
}   // namespace ns_SoulTrapEffect_Finish

// @f4 0x140c83da0
namespace ns_SoulTrapEffect_lambda_801d60e2_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool SoulTrapEffect_lambda_801d60e2_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_SoulTrapEffect_lambda_801d60e2_operator_call

// @f4 0x140c83e20
namespace ns_SoulTrapEffect_lambda_e96c2e6e_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool SoulTrapEffect_lambda_e96c2e6e_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_SoulTrapEffect_lambda_e96c2e6e_operator_call

// @f4 0x140c83eb0
namespace ns_SoulTrapEffect_lambda_22611a03_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool SoulTrapEffect_lambda_22611a03_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_SoulTrapEffect_lambda_22611a03_operator_call

// @f4 0x140c83f00
namespace ns_SoulTrapEffect_lambda_22611a03_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool SoulTrapEffect_lambda_22611a03_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_SoulTrapEffect_lambda_22611a03_helper_func_cdecl

// @f4 0x140c83f80
namespace ns_SoulTrapEffect_lambda_6d1ff493_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool SoulTrapEffect_lambda_6d1ff493_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_SoulTrapEffect_lambda_6d1ff493_operator_call

// @f4 0x140c83fa0
namespace ns_SoulTrapEffect_lambda_6d1ff493_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool SoulTrapEffect_lambda_6d1ff493_helper_func_cdecl(EventSink* sink)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, sink);
    return true;
}
}   // namespace ns_SoulTrapEffect_lambda_6d1ff493_helper_func_cdecl

// @f4 0x140c83fd0
namespace ns_SoulTrapEffect_ctor {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void ActiveEffect_ctor(ConstructedObject* object);

extern const char SoulTrapEffect_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* SoulTrapEffect_ctor(ConstructedObject* object)
{
    ActiveEffect_ctor(object);
    object->vtable = &SoulTrapEffect_vftable;
    return object;
}
}   // namespace ns_SoulTrapEffect_ctor

// @f4 0x140c84010
namespace ns_SoulTrapEffect_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class SoulTrapEffect;

void ActiveEffect_dtor(SoulTrapEffect* object);  // SoulTrapEffect's destructor

// src: RTTI (slot 0 of SoulTrapEffect's vtable, .?AVSoulTrapEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(SoulTrapEffect* object, unsigned int flags)
{
    ActiveEffect_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_SoulTrapEffect_scalar_deleting_dtor

// @f4 0x142a98700
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SoulTrapEffect {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SoulTrapEffect();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SoulTrapEffect() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SoulTrapEffect);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SoulTrapEffect

// @f4 0x142a98730
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_SoulTrapEffect {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_SoulTrapEffect()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_SoulTrapEffect

// @f4 0x142a98740
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SoulTrapEffect {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SoulTrapEffect();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SoulTrapEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SoulTrapEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SoulTrapEffect

// @f4 0x142a98750
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SoulTrapEffect {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SoulTrapEffect();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SoulTrapEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SoulTrapEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SoulTrapEffect

// @f4 0x142a98760
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_SoulTrapEffect {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_SoulTrapEffect();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_SoulTrapEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_SoulTrapEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_SoulTrapEffect

// @f4 0x142a98770
namespace ns_init_DEG_15_SoulTrapEffect {
extern float DEG_1_SoulTrapEffect;
extern float real_41700000;
extern float DEG_15_SoulTrapEffect;

void init_DEG_15_SoulTrapEffect()
{
	DEG_15_SoulTrapEffect = real_41700000 * DEG_1_SoulTrapEffect;
}
}   // namespace ns_init_DEG_15_SoulTrapEffect

// @f4 0x142a98790
namespace ns_init_DEG_1_SoulTrapEffect {
extern float DEG_TO_RAD_SoulTrapEffect;
extern float DEG_1_SoulTrapEffect;

void init_DEG_1_SoulTrapEffect()
{
    DEG_1_SoulTrapEffect = DEG_TO_RAD_SoulTrapEffect;
}
}   // namespace ns_init_DEG_1_SoulTrapEffect

// @f4 0x142a987b0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_SoulTrapEffect {
extern unsigned char EmptyIdentifierSC_SoulTrapEffect[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_SoulTrapEffect()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_SoulTrapEffect, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_SoulTrapEffect

// @f4 0x142a987c0
namespace ns_init_bhkConvert_fBS2HkScaleSC_SoulTrapEffect {
extern float fHk2BSScaleSC_SoulTrapEffect;
extern float fBS2HkScaleSC_SoulTrapEffect;

float init_bhkConvert_fBS2HkScaleSC_SoulTrapEffect()
{
    fBS2HkScaleSC_SoulTrapEffect = 1.0f / fHk2BSScaleSC_SoulTrapEffect;
    return 1.0f / fHk2BSScaleSC_SoulTrapEffect;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_SoulTrapEffect

// @f4 0x142a987e0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_SoulTrapEffect {
extern float DEG_15_SoulTrapEffect;
extern float fMaxAngleToConsiderForwardC_SoulTrapEffect;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_SoulTrapEffect()
{
    fMaxAngleToConsiderForwardC_SoulTrapEffect = DEG_15_SoulTrapEffect;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_SoulTrapEffect

// @f4 0x142a98800
namespace ns_init_Movement_Constants_fSmallAngleS_SoulTrapEffect {
extern float DEG_1_SoulTrapEffect;
extern float fSmallAngleS_SoulTrapEffect;

void init_Movement_Constants_fSmallAngleS_SoulTrapEffect()
{
    fSmallAngleS_SoulTrapEffect = DEG_1_SoulTrapEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_SoulTrapEffect

// @f4 0x142a98820
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_SoulTrapEffect {
extern float DEG_1_SoulTrapEffect;
extern float fSmallAngleSpeedS_SoulTrapEffect;

void init_Movement_Constants_fSmallAngleSpeedS_SoulTrapEffect()
{
    fSmallAngleSpeedS_SoulTrapEffect = DEG_1_SoulTrapEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_SoulTrapEffect

// @f4 0x142a98840
namespace ns_init_soultrapRegistrar {
extern unsigned char soultrapRegistrar[];

void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());
void SoulTrapEffect_Instantiate();
void SoulTrapEffect_CheckTarget();

void init_soultrapRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(soultrapRegistrar, 23, SoulTrapEffect_Instantiate, 0, SoulTrapEffect_CheckTarget);
}
}   // namespace ns_init_soultrapRegistrar

// @f4 0x142a98870
namespace ns_init_bhkConvert_vBS2HkScaleSC_SoulTrapEffect {
extern float fBS2HkScaleSC_SoulTrapEffect;
extern float vBS2HkScaleSC_SoulTrapEffect;
extern float vBS2HkScaleSC_m128_f32_1_SoulTrapEffect;
extern float vBS2HkScaleSC_m128_f32_2_SoulTrapEffect;

void init_bhkConvert_vBS2HkScaleSC_SoulTrapEffect()
{
	vBS2HkScaleSC_SoulTrapEffect = fBS2HkScaleSC_SoulTrapEffect;
	vBS2HkScaleSC_m128_f32_1_SoulTrapEffect = fBS2HkScaleSC_SoulTrapEffect;
	vBS2HkScaleSC_m128_f32_2_SoulTrapEffect = fBS2HkScaleSC_SoulTrapEffect;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_SoulTrapEffect

// @f4 0x142a988a0
namespace ns_init_bhkConvert_vHk2BSScaleSC_SoulTrapEffect {
extern float fHk2BSScaleSC_SoulTrapEffect;
extern float vHk2BSScaleSC_SoulTrapEffect;
extern float vHk2BSScaleSC_m128_f32_1_SoulTrapEffect;
extern float vHk2BSScaleSC_m128_f32_2_SoulTrapEffect;

void init_bhkConvert_vHk2BSScaleSC_SoulTrapEffect()
{
	vHk2BSScaleSC_SoulTrapEffect = fHk2BSScaleSC_SoulTrapEffect;
	vHk2BSScaleSC_m128_f32_1_SoulTrapEffect = fHk2BSScaleSC_SoulTrapEffect;
	vHk2BSScaleSC_m128_f32_2_SoulTrapEffect = fHk2BSScaleSC_SoulTrapEffect;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_SoulTrapEffect

// @f4 0x142bd6080
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SoulTrapEffect {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SoulTrapEffect

// @f4 0x142bd60e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SoulTrapEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SoulTrapEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SoulTrapEffect

// @f4 0x142bd60f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SoulTrapEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SoulTrapEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SoulTrapEffect

// @f4 0x142bd6100
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_SoulTrapEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_SoulTrapEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_SoulTrapEffect
