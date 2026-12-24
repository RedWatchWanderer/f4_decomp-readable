// Functions of game/magic/DisguiseEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include "MemoryManager.h"
#include <intrin.h>
#include <type_traits>

// @f4 0x140c5b200
namespace ns_DisguiseEffect_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool DisguiseEffect_lambda_3917b636_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_DisguiseEffect_lambda_3917b636_operator_call

// @f4 0x140c5b250
namespace ns_DisguiseEffect_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool DisguiseEffect_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_DisguiseEffect_lambda_4b841932_operator_call

// @f4 0x140c5b2a0
namespace ns_DisguiseEffect_EvaluateActiveStatus {
// src: PC_PDB_2019 0x140c5b2a0

class DisguiseEffect;

class EffectListener
{
public:
    virtual void Unused00();
    virtual void Unused01();
    virtual void Unused02();
    virtual void Unused03();
    virtual void Unused04();
    virtual void Unused05();
    virtual void Unused06();
    virtual void Unused07();
    virtual void Unused08();
    virtual void Unused09();
    virtual void Unused10();
    virtual void OnActiveStatusChanged(DisguiseEffect* apEffect);   // 11
};

struct EFFECT_STATUS
{
    unsigned int uiStatus : 15;          // 0x00  bits 0-14
    unsigned int bInactive : 1;          // bit 15
    unsigned int uiStatus2 : 16;         // bits 16-31
};

class ActiveEffect
{
public:
    virtual void Unused00();                                             // 0
    virtual void Unused01();                                             // 1
    virtual void Unused02();                                             // 2
    virtual void Unused03();                                             // 3
    virtual void Unused04();                                             // 4
    virtual void Unused05();                                             // 5
    virtual void Unused06();                                             // 6
    virtual void EvaluateActiveStatus(float afTimeDelta, bool abForceUpdate);   // 7

    uint8_t pad08[0x50];                 // 0x08
    EffectListener* pListener;           // 0x58
    uint8_t pad60[0x24];                 // 0x60
    EFFECT_STATUS status;                // 0x84
};

class DisguiseEffect : public ActiveEffect
{
public:
    virtual void EvaluateActiveStatus(float afTimeDelta, bool abForceUpdate);

    uint8_t pad88[0x10];                 // 0x88
    int eState;                          // 0x98
};

void DisguiseEffect::EvaluateActiveStatus(float afTimeDelta, bool abForceUpdate)
{
    bool bWasActive = !status.bInactive;

    ActiveEffect::EvaluateActiveStatus(afTimeDelta, abForceUpdate);

    bool bIsActive = !status.bInactive;
    if (bIsActive && eState == 2)
        status.bInactive = false;
    else
        status.bInactive = true;

    bool bNowActive = !status.bInactive;
    if (pListener != 0 && bNowActive != bWasActive)
        pListener->OnActiveStatusChanged(this);
}
}   // namespace ns_DisguiseEffect_EvaluateActiveStatus

// @f4 0x140c5b330
namespace ns_DisguiseEffect_SaveGame {
// Saves the effect as any active effect, then the value at +0x98.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (BGSSaveFormBuffer)
class BGSSaveFormBuffer
{
public:
    void BGSSaveGameBuffer_SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t option);   // writes data
};

// src: RTTI (ActiveEffect)
class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    void SaveGame(BGSSaveFormBuffer* buffer) const;   // the active effect's own SaveGame
};

// src: RTTI (DisguiseEffect); the value is named by its offset
class DisguiseEffect : public ActiveEffect
{
public:
    void SaveGame(BGSSaveFormBuffer* buffer) const;   // SaveGame

    unsigned char unknown008[0x90];
    uint32_t unknown098;   // 098
};

void DisguiseEffect::SaveGame(BGSSaveFormBuffer* buffer) const
{
    ActiveEffect::SaveGame(buffer);
    buffer->BGSSaveGameBuffer_SaveDataEndian(&unknown098, 4, 4, 0);
}
}   // namespace ns_DisguiseEffect_SaveGame

// @f4 0x140c5b380
namespace ns_DisguiseEffect_LoadGame {
struct Object;

struct Member98_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x98];
	Member98_Object k98;
};

void ActiveEffect_LoadGame();
void BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);

void DisguiseEffect_LoadGame(Object* apThis, unsigned __int64 auiArg1)
{
	ActiveEffect_LoadGame();
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k98, 4, 4);
}
}   // namespace ns_DisguiseEffect_LoadGame

// @f4 0x140c5b3c0
namespace ns_DisguiseEffect_FinishLoadGame {
void ActiveEffect_FinishLoadGame();
void DisguiseEffect_InitiateDetectionCheck(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void DisguiseEffect_FinishLoadGame(char* arg0)
{
    ActiveEffect_FinishLoadGame();
    uint32_t value2 = *reinterpret_cast<uint32_t*>((arg0 + 0x98));
    if (value2 <= 1) {
        DisguiseEffect_InitiateDetectionCheck(arg0);
    }
}
}   // namespace ns_DisguiseEffect_FinishLoadGame

// @f4 0x140c5b3f0
namespace ns_DisguiseEffect_InitiateDetectionCheck {
struct Object;
class Result2;
struct Local8;
struct Result5;

struct Object
{
	char pad00[0x48];
	unsigned __int64 u48;
	unsigned __int64 u50;
	char pad58[0x40];
	unsigned int u98;
};

class Result2
{

public:
	virtual void V0();
	virtual void V1();
	volatile long u8;
	char pad0c[0x24];
	unsigned __int64 u30;
};

struct Local8
{
	unsigned __int64 u0;
};

struct Member110_Result5
{
	char data[0x8];
};

struct Result5
{
	char pad00[0x110];
	Member110_Result5 k110;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern unsigned __int64 pPlayer_2;
void MemoryManager_UpdateInitState(void*, void*);
Result2* DisguiseEffect_DetectionChecker_ctor(unsigned __int64, Object*);
void ProcessLists_ForHighProcessArray_DisguiseEffect(unsigned __int64, void*);
void DetectionCollector_Start(Result2*);
Result5* PlayerCharacter_GetAssumedIdentity(unsigned __int64);
void MagicTarget_Dispel_EffectItem(void*, unsigned __int64, unsigned __int64, unsigned __int64, unsigned char);

void DisguiseEffect_InitiateDetectionCheck(Object* apThis)
{
	Local8 kLocal8;
	apThis->u98 = 0;
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	unsigned __int64 r1 = (unsigned __int64)MemoryManager_Instance_cbuffer.Allocate(0x40, 0, false);
	Result2* v0;
	if (r1)
	{
	Result2* r2 = DisguiseEffect_DetectionChecker_ctor(r1, apThis);
	if (r2)
	{
	_InterlockedIncrement(&r2->u8);
	}
	v0 = (Result2*)r2;
	}
	else
	{
	v0 = 0;
	}
	unsigned __int64 v1 = BSTSingletonSDMBase_pinstanceS_ProcessLists;
	kLocal8.u0 = (unsigned __int64)v0;
	ProcessLists_ForHighProcessArray_DisguiseEffect(v1, &kLocal8);
	DetectionCollector_Start(v0);
	v0->u30 = 0;
	Result5* r5 = PlayerCharacter_GetAssumedIdentity(pPlayer_2);
	if (r5)
	{
	MagicTarget_Dispel_EffectItem(&r5->k110, apThis->u50, apThis->u48, pPlayer_2, 0);
	}
	if (!apThis->u98)
	{
	apThis->u98 = 1;
	}
	if (!_InterlockedDecrement(&v0->u8))
	{
	v0->V1();
	}
}
}   // namespace ns_DisguiseEffect_InitiateDetectionCheck

// @f4 0x140c5b4f0
namespace ns_DisguiseEffect_Instantiate {
extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern void* DisguiseEffect_vftable[];
void __fastcall MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
void __fastcall ActiveEffect_ctor(void* mem, void* a, void* b, void* c);
void __fastcall DisguiseEffect_InitiateDetectionCheck(void* obj);
}

struct AutoTag {
    uint32_t prev;
    AutoTag(uint32_t v) : prev(etMemContextS) { etMemContextS = v; }
    ~AutoTag() { etMemContextS = prev; }
};

struct Effect {
    void* vtbl;
    uint8_t pad08[0x90];
    uint32_t f98;
};

// Allocates, constructs, and initializes an active effect instance under guarded TLS tag 0x5c.
// src: PC_PDB_2019 0x140c5b4f0
void* CreateEffect(void* a, void* b, void* c) {
    AutoTag guard(0x5c);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Effect* obj = reinterpret_cast<Effect*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0xa0, 0, false));
    if (obj) {
        ActiveEffect_ctor(obj, a, b, c);
        obj->f98 = 0;
        obj->vtbl = DisguiseEffect_vftable;
    } else {
        obj = 0;
    }
    DisguiseEffect_InitiateDetectionCheck(obj);
    return obj;
}
}   // namespace ns_DisguiseEffect_Instantiate

// @f4 0x140c5b6b0
namespace ns_DisguiseEffect_DetectionChecker_ctor {
extern "C" void DetectionCollector_ctor(void* self, int a);
extern "C" void* MagicTarget_GetTargetAsActor(void* self);
extern "C" void BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(void* out, void* self);
extern "C" void* DisguiseEffect_DetectionChecker_vftable;
extern "C" uint32_t BSUntypedPointerHandle_21_5_hNull;

struct Cls {
    void* vftable;
    uint8_t unk08[0x28];
    void* unk30;
    uint32_t unk38;
};

extern "C" Cls* DisguiseEffect_DetectionChecker_ctor(Cls* self, void* arg)
{
    DetectionCollector_ctor(self, 8);
    self->unk30 = arg;
    self->vftable = &DisguiseEffect_DetectionChecker_vftable;
    self->unk38 = 0;
    if (arg != nullptr) {
        void* rcx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(arg) + 0x58);
        if (rcx != nullptr) {
            void* rax = MagicTarget_GetTargetAsActor(rcx);
            if (rax != nullptr && (*(reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rax) + 0x28)) & 0x3ff) == 0) {
                self->unk38 = BSUntypedPointerHandle_21_5_hNull;
                return self;
            }
            uint32_t out;
            BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(&out, rax);
            self->unk38 = out;
        }
    }
    return self;
}
}   // namespace ns_DisguiseEffect_DetectionChecker_ctor

// @f4 0x140c5b740
namespace ns_DisguiseEffect_DetectionChecker_DetectionFinished {
struct DetectionChecker;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct DetectionChecker
{
    uint8_t pad0[0x2c];
    unsigned int m2c; // +0x2c
    Object5* m30; // +0x30
    unsigned char m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x110];
    unsigned char m110; // +0x110
};

struct Object3
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object5
{
    uint8_t pad0[0x48];
    Object6* m48; // +0x48
    uint8_t pad50[0x48];
    int m98; // +0x98
};

struct Object6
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
    virtual int vf103();
};


extern void* pPlayer_2;
void* BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(void*, void*);
void* ActiveEffect_Dispel(void*, int);
void* MagicTarget_FindEffect(void*, int, unsigned char);
void PlayerCharacter_PlayMagicFailureSound(void*, int);

void DisguiseEffect_DetectionChecker_DetectionFinished(DetectionChecker* apThis)
{
    {
        Object2* tmp;
        if (apThis->m30 == 0)
        {
            tmp = 0;
            BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&apThis->m38, &tmp);
            void* value7 = tmp;
            if (tmp != 0)
            {
                Object3* value2 = (Object3*)tmp;
                void* result2 = MagicTarget_FindEffect(&tmp->m110, 0x2c, 1);
                apThis->m30 = (Object5*)result2;
                Object4* sub = (Object4*)&value2->m20;
                long result3 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
                if (((result3 - 1) & 0x3ff) == 0)
                {
                    sub->vf1();
                }
                value7 = value2;
            }
        }
    }
    if (apThis->m30 != 0)
    {
        if ((((uint8_t)(apThis->m2c >> 2) & 1)) != 0)
        {
            if (apThis->m30->m98 == 1)
            {
                ActiveEffect_Dispel(apThis->m30, 0);
            }
            apThis->m30->m98 = 3;
            void* value10 = pPlayer_2;
            int result6 = apThis->m30->m48->vf103();
            PlayerCharacter_PlayMagicFailureSound(value10, result6);
            return;
        }
        apThis->m30->m98 = 2;
    }
}
}   // namespace ns_DisguiseEffect_DetectionChecker_DetectionFinished

// @f4 0x140c5b820
namespace ns_DisguiseEffect_InitiatePlayerDetectionFunctor_operator_call {
extern "C" void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(void* self, void** out);
extern "C" void Actor_AddDetectionListener(void* self, void* a, void* b, int c);
extern "C" void* pPlayer_2;

struct Cls {
    void* unk00;
};

struct RefCounted {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" bool DisguiseEffect_InitiatePlayerDetectionFunctor_operator_call(Cls* self, void* obj)
{
    void* result = nullptr;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(obj, &result);
    void* ptr = result;
    if (ptr != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(ptr);
        bool r = reinterpret_cast<bool(*)(void*, int)>(vtbl[0xc0])(ptr, 0);
        if (!r) {
            Actor_AddDetectionListener(ptr, pPlayer_2, self->unk00, 3);
        }
        RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl2 = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl2[1])(rc);
        }
    }
    return true;
}
}   // namespace ns_DisguiseEffect_InitiatePlayerDetectionFunctor_operator_call

// @f4 0x140c5b8b0
namespace ns_DisguiseEffect_Start {
extern "C" void* MagicTarget_GetTargetAsActor(void* self);
extern "C" void PlayerCharacter_SetAssumedIdentity(void* a, void* b);
extern "C" bool Actor_IsInCombatWithActor(void* self, void* a);
extern "C" void* pPlayer_2;

struct Cls {
    uint8_t unk00[0x58];
    void* unk58;
};

extern "C" void DisguiseEffect_Start(Cls* self)
{
    void* rcx = self->unk58;
    if (rcx == nullptr) {
        return;
    }
    void* rbx = MagicTarget_GetTargetAsActor(rcx);
    if (rbx == nullptr) {
        return;
    }
    PlayerCharacter_SetAssumedIdentity(pPlayer_2, rbx);
    if (!Actor_IsInCombatWithActor(rbx, pPlayer_2)) {
        return;
    }
    void** vtbl = *reinterpret_cast<void***>(rbx);
    reinterpret_cast<void(*)(void*)>(vtbl[0x100])(rbx);
}
}   // namespace ns_DisguiseEffect_Start

// @f4 0x140c5b920
namespace ns_DisguiseEffect_Finish {
uint64_t MagicTarget_GetTargetAsActor(uint64_t);
uint64_t PlayerCharacter_ClearAssumedIdentity(uint64_t, uint64_t);

extern uint64_t pPlayer_2;

void DisguiseEffect_Finish(uint64_t arg1)
{
    const uint64_t value41 = *reinterpret_cast<const uint64_t*>(arg1 + 0x58);
    if (!(value41 == 0)) {
        const uint64_t value181 = pPlayer_2;
        const uint64_t callResult251 = MagicTarget_GetTargetAsActor(value41);
        PlayerCharacter_ClearAssumedIdentity(value181, callResult251);
    }
}
}   // namespace ns_DisguiseEffect_Finish

// @f4 0x140c5b980
namespace ns_DisguiseEffect_lambda_fa607854_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool DisguiseEffect_lambda_fa607854_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_DisguiseEffect_lambda_fa607854_operator_call

// @f4 0x140c5ba00
namespace ns_DisguiseEffect_lambda_ae603fb1_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool DisguiseEffect_lambda_ae603fb1_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_DisguiseEffect_lambda_ae603fb1_operator_call

// @f4 0x140c5ba80
namespace ns_DisguiseEffect_lambda_9ef6b578_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool DisguiseEffect_lambda_9ef6b578_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_DisguiseEffect_lambda_9ef6b578_operator_call

// @f4 0x140c5bb10
namespace ns_DisguiseEffect_lambda_0cb161a9_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool DisguiseEffect_lambda_0cb161a9_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_DisguiseEffect_lambda_0cb161a9_operator_call

// @f4 0x140c5bb60
namespace ns_DisguiseEffect_lambda_0cb161a9_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool DisguiseEffect_lambda_0cb161a9_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_DisguiseEffect_lambda_0cb161a9_helper_func_cdecl

// @f4 0x140c5bbe0
namespace ns_DisguiseEffect_lambda_77bbf315_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool DisguiseEffect_lambda_77bbf315_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_DisguiseEffect_lambda_77bbf315_operator_call

// @f4 0x140c5bc00
namespace ns_DisguiseEffect_lambda_77bbf315_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool DisguiseEffect_lambda_77bbf315_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, apArg);
	return true;
}
}   // namespace ns_DisguiseEffect_lambda_77bbf315_helper_func_cdecl

// @f4 0x140c5bc30
namespace ns_DisguiseEffect_lambda_2b534564_operator_call {
struct Asset
{
    void* vtable;
    uint32_t resourceMetadata;
    volatile uint32_t referenceState;
};

struct AssetRegistry
{
    void* registryState;
};

struct AssetManager
{
    std::aligned_storage<0x100, 8>::type managerState;
    AssetRegistry registry;
};

extern AssetManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(AssetRegistry* registry, Asset* asset);

bool DisguiseEffect_lambda_2b534564_operator_call(const void*, Asset* const& entry)
{
    Asset* asset = entry;
    AssetManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    const uint32_t kindMask = 0x70000000u;
    const uint32_t kind = asset->referenceState & kindMask;
    // The first two reference states can be registered.
    if (kind == 0x10000000u || kind == 0x20000000u)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&manager->registry, asset);
        (void)asset->referenceState;
    }
    return true;
}
}   // namespace ns_DisguiseEffect_lambda_2b534564_operator_call

// @f4 0x140c5bc80
namespace ns_DisguiseEffect_lambda_2b534564_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool DisguiseEffect_lambda_2b534564_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_DisguiseEffect_lambda_2b534564_helper_func_cdecl

// @f4 0x140c5bdc0
namespace ns_DisguiseEffect_ctor {
// The constructor of DisguiseEffect: builds the base part, sets its own vtable and clears the 32-bit value at +0x98.
// src: RTTI (the vtable it stores)

// The base part. Its out-of-line constructor (0x140c4e360, which also sets the base's vtable) has no bound name yet, so
// this stand-in only forwards to it.
class __declspec(novtable) Base {
public:
    Base() { ActiveEffect_ctor(); }
    virtual ~Base();

    void ActiveEffect_ctor();  // the base part's constructor body

    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
};

// src: RTTI
class DisguiseEffect : public Base {
public:
    DisguiseEffect();
    virtual ~DisguiseEffect();

    uint32_t value;  // 98
};

DisguiseEffect::DisguiseEffect() : value(0)
{
}
}   // namespace ns_DisguiseEffect_ctor

// @f4 0x140c5be60
namespace ns_DisguiseEffect_DetectionChecker_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void DetectionCollector_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* DisguiseEffect_DetectionChecker_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    DetectionCollector_dtor(apArg1, apArg2);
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
}   // namespace ns_DisguiseEffect_DetectionChecker_scalar_deleting_dtor

// @f4 0x140c5bec0
namespace ns_DisguiseEffect_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class DisguiseEffect;

void ActiveEffect_dtor(DisguiseEffect* object);  // DisguiseEffect's destructor

// src: RTTI (slot 0 of DisguiseEffect's vtable, .?AVDisguiseEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(DisguiseEffect* object, unsigned int flags)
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
}   // namespace ns_DisguiseEffect_scalar_deleting_dtor

// @f4 0x140c5bf30
namespace ns_DetectionListener_DetectionListenerRemoved {
class DetectionListener;

// src: RTTI (slot 4 of DetectionListener's vtable, shared with 3 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void DetectionListener_DetectionListenerRemoved(DetectionListener* object)
{
}
}   // namespace ns_DetectionListener_DetectionListenerRemoved

// @f4 0x140c5bf40
namespace ns_DisguiseEffect_DetectionChecker_InvalidateStoredEffect {
// DisguiseEffect_DetectionChecker_InvalidateStoredEffect: clears the pointer at +0x30.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    void*    value;  // 30

    void DisguiseEffect_DetectionChecker_InvalidateStoredEffect();
};

void Object::DisguiseEffect_DetectionChecker_InvalidateStoredEffect()
{
    value = 0;
}
}   // namespace ns_DisguiseEffect_DetectionChecker_InvalidateStoredEffect

// @f4 0x140c5bf50
namespace ns_DetectionCollector_QFlag {
struct Record
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
};
bool DetectionCollector_QFlag(const Record* record, unsigned int mask)
{
    return (record->unk2c & mask) != 0;
}
}   // namespace ns_DetectionCollector_QFlag

// @f4 0x140c5bf60
namespace ns_NiPointer_DisguiseEffect_DetectionChecker_Release {
// NiPointer_DisguiseEffect_DetectionChecker_Release: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object {
    uint64_t unk00;  // 00

    void NiPointer_DisguiseEffect_DetectionChecker_Release(Inner* a_object);
};

void Object::NiPointer_DisguiseEffect_DetectionChecker_Release(Inner* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace ns_NiPointer_DisguiseEffect_DetectionChecker_Release

// @f4 0x142a95830
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DisguiseEffect {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DisguiseEffect();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DisguiseEffect() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DisguiseEffect);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DisguiseEffect

// @f4 0x142a95860
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_DisguiseEffect {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_DisguiseEffect()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_DisguiseEffect

// @f4 0x142a95870
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DisguiseEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DisguiseEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DisguiseEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DisguiseEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DisguiseEffect

// @f4 0x142a95880
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DisguiseEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DisguiseEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DisguiseEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DisguiseEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DisguiseEffect

// @f4 0x142a95890
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DisguiseEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DisguiseEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DisguiseEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DisguiseEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DisguiseEffect

// @f4 0x142a958a0
namespace ns_init_DEG_15_DisguiseEffect {
extern float DEG_1_DisguiseEffect;
extern float real_41700000;
extern float DEG_15_DisguiseEffect;

void init_DEG_15_DisguiseEffect()
{
	DEG_15_DisguiseEffect = real_41700000 * DEG_1_DisguiseEffect;
}
}   // namespace ns_init_DEG_15_DisguiseEffect

// @f4 0x142a958c0
namespace ns_init_DEG_1_DisguiseEffect {
extern float DEG_TO_RAD_DisguiseEffect;
extern float DEG_1_DisguiseEffect;

void init_DEG_1_DisguiseEffect()
{
    DEG_1_DisguiseEffect = DEG_TO_RAD_DisguiseEffect;
}
}   // namespace ns_init_DEG_1_DisguiseEffect

// @f4 0x142a958e0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_DisguiseEffect {
extern unsigned char EmptyIdentifierSC_DisguiseEffect[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_DisguiseEffect()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_DisguiseEffect, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_DisguiseEffect

// @f4 0x142a958f0
namespace ns_init_disguiseRegistrar {
extern unsigned char disguiseRegistrar[];

void DisguiseEffect_Instantiate();
void DisguiseEffect_CheckTarget();
void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());

void init_disguiseRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(disguiseRegistrar, 44, DisguiseEffect_Instantiate, 0, DisguiseEffect_CheckTarget);
}
}   // namespace ns_init_disguiseRegistrar

// @f4 0x142a95920
namespace ns_init_bhkConvert_fBS2HkScaleSC_DisguiseEffect {
extern float fHk2BSScaleSC_DisguiseEffect;
extern float fBS2HkScaleSC_DisguiseEffect;

float init_bhkConvert_fBS2HkScaleSC_DisguiseEffect()
{
    fBS2HkScaleSC_DisguiseEffect = 1.0f / fHk2BSScaleSC_DisguiseEffect;
    return 1.0f / fHk2BSScaleSC_DisguiseEffect;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_DisguiseEffect

// @f4 0x142a95940
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_DisguiseEffect {
extern float DEG_15_DisguiseEffect;
extern float fMaxAngleToConsiderForwardC_DisguiseEffect;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_DisguiseEffect()
{
    fMaxAngleToConsiderForwardC_DisguiseEffect = DEG_15_DisguiseEffect;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_DisguiseEffect

// @f4 0x142a95960
namespace ns_init_Movement_Constants_fSmallAngleS_DisguiseEffect {
extern float DEG_1_DisguiseEffect;
extern float fSmallAngleS_DisguiseEffect;

void init_Movement_Constants_fSmallAngleS_DisguiseEffect()
{
    fSmallAngleS_DisguiseEffect = DEG_1_DisguiseEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_DisguiseEffect

// @f4 0x142a95980
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_DisguiseEffect {
extern float DEG_1_DisguiseEffect;
extern float fSmallAngleSpeedS_DisguiseEffect;

void init_Movement_Constants_fSmallAngleSpeedS_DisguiseEffect()
{
    fSmallAngleSpeedS_DisguiseEffect = DEG_1_DisguiseEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_DisguiseEffect

// @f4 0x142a959a0
namespace ns_init_bhkConvert_vBS2HkScaleSC_DisguiseEffect {
extern float fBS2HkScaleSC_DisguiseEffect;
extern float vBS2HkScaleSC_DisguiseEffect;
extern float vBS2HkScaleSC_m128_f32_1_DisguiseEffect;
extern float vBS2HkScaleSC_m128_f32_2_DisguiseEffect;

void init_bhkConvert_vBS2HkScaleSC_DisguiseEffect()
{
	vBS2HkScaleSC_DisguiseEffect = fBS2HkScaleSC_DisguiseEffect;
	vBS2HkScaleSC_m128_f32_1_DisguiseEffect = fBS2HkScaleSC_DisguiseEffect;
	vBS2HkScaleSC_m128_f32_2_DisguiseEffect = fBS2HkScaleSC_DisguiseEffect;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_DisguiseEffect

// @f4 0x142a959d0
namespace ns_init_bhkConvert_vHk2BSScaleSC_DisguiseEffect {
extern float fHk2BSScaleSC_DisguiseEffect;
extern float vHk2BSScaleSC_DisguiseEffect;
extern float vHk2BSScaleSC_m128_f32_1_DisguiseEffect;
extern float vHk2BSScaleSC_m128_f32_2_DisguiseEffect;

void init_bhkConvert_vHk2BSScaleSC_DisguiseEffect()
{
	vHk2BSScaleSC_DisguiseEffect = fHk2BSScaleSC_DisguiseEffect;
	vHk2BSScaleSC_m128_f32_1_DisguiseEffect = fHk2BSScaleSC_DisguiseEffect;
	vHk2BSScaleSC_m128_f32_2_DisguiseEffect = fHk2BSScaleSC_DisguiseEffect;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_DisguiseEffect

// @f4 0x142bd4ed0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DisguiseEffect {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DisguiseEffect

// @f4 0x142bd4f30
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DisguiseEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DisguiseEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DisguiseEffect

// @f4 0x142bd4f40
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DisguiseEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DisguiseEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DisguiseEffect

// @f4 0x142bd4f50
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DisguiseEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DisguiseEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DisguiseEffect
