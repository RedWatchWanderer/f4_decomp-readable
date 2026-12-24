// Functions of game/script/bindings/BGSTESFactionBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <utility>
#include "MemoryManager.h"

// @f4 0x1413e9df0
namespace ns_BGSTESFactionBindings_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool BGSTESFactionBindings_lambda_3917b636_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_BGSTESFactionBindings_lambda_3917b636_operator_call

// @f4 0x1413e9e40
namespace ns_BGSTESFactionBindings_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSTESFactionBindings_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_BGSTESFactionBindings_lambda_4b841932_operator_call

// @f4 0x1413e9ea0
namespace ns_BGSTESFactionBindings_lambda_51b7987e_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSTESFactionBindings_lambda_51b7987e_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_BGSTESFactionBindings_lambda_51b7987e_operator_call

// @f4 0x1413e9ed0
namespace ns_BGSTESFactionBindings_lambda_a9e6a75a_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSTESFactionBindings_lambda_a9e6a75a_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_BGSTESFactionBindings_lambda_a9e6a75a_operator_call

// @f4 0x1413e9ef0
namespace ns_GameScript_SendPlayerToJailFunctor_operator_call {
struct Form {
    uint8_t unk00[0x1a];
    uint8_t type;
};

struct Dispatcher;

struct DispatcherVtable {
    uint8_t unk00[0x6d0];
    void (*unk6d0)(Dispatcher* self, Form* form, bool flag0, bool flag1);
};

struct Dispatcher {
    DispatcherVtable* vtbl;
};

struct Logger;

struct LoggerVtable {
    uint8_t unk00[0x1e0];
    void (*unk1e0)(Logger* self, void* message, uint32_t id, uint32_t severity);
};

struct Logger {
    LoggerVtable* vtbl;
};

struct ErrorMessage {
    void* vtbl;
    const char* text;
};

struct LocalString {
    void* unk00;
    uint64_t unk08;
};

struct Request {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t count;
    uint32_t formId;
    uint8_t flags;
    uint8_t unk15;
    uint8_t unk16;
    uint8_t unk17;
    void* data;
};

struct InitState {
    union {
        uint64_t unk00;
        uint32_t unk00_32;
    };
    uint64_t unk08;
};

struct Out {
    uint64_t unk00;
    uint64_t unk08;
};

struct OutNarrow {
    uint32_t unk00;
};

extern "C" {
Form* TESForm_GetFormByNumericID(uint32_t formId);
void GameScript_LogFormError_TESForm(Form* form, const char* name, void* data, uint32_t count, int mode);
void BSScript_ICachedErrorMessage_ctor(void* message);
void BSFixedString_ctor(void* str);
void BSFixedString_dtor(void* str);
void BSScript_ICachedErrorMessage_dtor(void* message);
void atexit_atonexit(void* arg);
void BSScript_Variable_Assign(Out* out, InitState* state);

extern const char str_is_not_a_faction_and_so_the_player_can_t[];
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_char_vftable;
extern const char str_Can_t_send_the_player_to_a_None_faction[];
extern uint8_t atexit_BSScript_Variable_QNoneValue_noneVar_address;
extern Dispatcher* pPlayer_2;
extern InitState BSScript_Variable_QNoneValue_noneVar;
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
}

Out* GameScript_SendPlayerToJailFunctor_operator_call(Request* request, Out* out)
{
    Form* form = TESForm_GetFormByNumericID(request->formId);
    if (form != 0) {
        if (form->type == 0xe) {
            uint8_t flags = request->flags;
            Dispatcher* dispatcher = pPlayer_2;
            DispatcherVtable* vtbl = dispatcher->vtbl;
            vtbl->unk6d0(dispatcher, form, (flags & 1) != 0, ((flags >> 1) & 1) != 0);
        } else {
            GameScript_LogFormError_TESForm(form, str_is_not_a_faction_and_so_the_player_can_t, request->data, request->count, 2);
        }
    } else {
        uint32_t id = request->count;
        Logger* logger = (Logger*)request->data;
        ErrorMessage message;
        BSScript_ICachedErrorMessage_ctor(&message);
        message.vtbl = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        message.text = str_Can_t_send_the_player_to_a_None_faction;
        LocalString str;
        BSFixedString_ctor(&str);
        logger->vtbl->unk1e0(logger, &message, id, 2);
        BSFixedString_dtor(&str);
        BSScript_ICachedErrorMessage_dtor(&message);
    }

    uint32_t globalFlags = BSScript_Variable_QNoneValue_local_static_guard;
    uint64_t zero = 0;
    if ((globalFlags & 1) == 0) {
        globalFlags |= 1;
        BSScript_Variable_QNoneValue_noneVar.unk00 = zero;
        void* initArg = &atexit_BSScript_Variable_QNoneValue_noneVar_address;
        BSScript_Variable_QNoneValue_noneVar.unk00_32 = (uint32_t)zero;
        BSScript_Variable_QNoneValue_noneVar.unk08 = zero;
        BSScript_Variable_QNoneValue_local_static_guard = globalFlags;
        atexit_atonexit(initArg);
    }

    Out* wide = out;
    OutNarrow* narrow = (OutNarrow*)out;
    wide->unk00 = zero;
    (&narrow->unk00)[0] = (uint32_t)zero;
    InitState* state = &BSScript_Variable_QNoneValue_noneVar;
    wide->unk08 = zero;
    BSScript_Variable_Assign(out, state);
    return out;
}
}   // namespace ns_GameScript_SendPlayerToJailFunctor_operator_call

// @f4 0x1413ea030
namespace ns_GameScript_SendPlayerToJailFunctor_SaveImpl {
struct Object
{
    uint64_t unk00;
    uint64_t unk08;
    uint8_t* writePtr;
};

struct Target
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual int unk28(int arg, uint8_t* out) = 0;

    uint64_t unk08Data;
    Object* buffer;
    uint8_t flag;
};

struct Source
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t id;
    uint8_t byteValue;
};

bool GameScript_WriteFormIDToSave(Target* target, uint32_t id);
int BSStorage_PrepareStreamBuffer(Target* target, int arg);

bool GameScript_SendPlayerToJailFunctor_SaveImpl(Source* source, Target* target)
{
    if (GameScript_WriteFormIDToSave(target, source->id))
    {
        uint8_t value = source->byteValue;
        if (target->flag && target->buffer)
        {
            if (BSStorage_PrepareStreamBuffer(target, 1) != 0)
                return false;
            Object* buffer = target->buffer;
            *buffer->writePtr = value;
            ++buffer->writePtr;
        }
        else
        {
            if (target->unk28(1, &value) != 0)
                return false;
        }
        return true;
    }
    return false;
}
}   // namespace ns_GameScript_SendPlayerToJailFunctor_SaveImpl

// @f4 0x1413ea0d0
namespace ns_GameScript_SendPlayerToJailFunctor_LoadImpl {
uint64_t GameScript_ReadFormIDFromSave(uint64_t, uint64_t, uint64_t, uint64_t);
class DispatchInterface_30 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint32_t, uint64_t) = 0;
};

uint8_t GameScript_SendPlayerToJailFunctor_LoadImpl(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    uint8_t outputValue1;
    const uint64_t callResult1 = GameScript_ReadFormIDFromSave(arg2, arg1 + 0x10, arg3, arg4);
    if (!(static_cast<uint8_t>(callResult1) == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2);
        const uint64_t callResult2 = reinterpret_cast<DispatchInterface_30*>(arg2)->Invoke(1, reinterpret_cast<uintptr_t>(&outputValue1));
        if (!(static_cast<uint32_t>(callResult2) != 0)) {
            const uint8_t value4 = outputValue1;
            *reinterpret_cast<uint8_t*>(arg1 + 0x14) = static_cast<uint8_t>(static_cast<uint32_t>(value4));
            return 1;
        }
        return 0;
    }
    return 0;
}
}   // namespace ns_GameScript_SendPlayerToJailFunctor_LoadImpl

// @f4 0x1413ea130
namespace ns_GameScript_mem_Faction_CanPayCrimeGold {
uint32_t TESObjectREFR_GetGoldAmount(char*);
extern char* pPlayer_2;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool GameScript_mem_Faction_CanPayCrimeGold(char* arg0, char* arg1, char* arg2)
{
    char* value1 = pPlayer_2;
    char* value2 = *reinterpret_cast<char**>(value1);
    uint32_t result3 = (*reinterpret_cast<uint32_t (***)(char*, char*)>(value1))[217](value1, arg2);
    uint32_t result4 = TESObjectREFR_GetGoldAmount(value1);
    bool value5 = result4 >= result3;
    return value5;
}
}   // namespace ns_GameScript_mem_Faction_CanPayCrimeGold

// @f4 0x1413ea170
namespace ns_GameScript_mem_Faction_GetCrimeGold {
struct Service;
struct Operations
{
    void* preceding[217];
    void (*invoke)(Service*, void*);
};
struct Service { Operations* operations; };
extern void* pPlayer_2;

void GameScript_mem_Faction_GetCrimeGold(void*, void*, void* value)
{
    Service* service = static_cast<Service*>(pPlayer_2);
    service->operations->invoke(service, value);
}
}   // namespace ns_GameScript_mem_Faction_GetCrimeGold

// @f4 0x1413ea190
namespace ns_GameScript_mem_Faction_GetCrimeGoldNonViolent {
struct Service;
struct Operations
{
    void* preceding[309];
    void (*invoke)(Service*, void*);
};
struct Service { Operations* operations; };
extern void* pPlayer_2;

void GameScript_mem_Faction_GetCrimeGoldNonViolent(void*, void*, void* value)
{
    Service* service = static_cast<Service*>(pPlayer_2);
    service->operations->invoke(service, value);
}
}   // namespace ns_GameScript_mem_Faction_GetCrimeGoldNonViolent

// @f4 0x1413ea1b0
namespace ns_GameScript_mem_Faction_GetCrimeGoldViolent {
struct Service;
struct Operations
{
    void* preceding[308];
    void (*invoke)(Service*, void*);
};
struct Service { Operations* operations; };
extern void* pPlayer_2;

void GameScript_mem_Faction_GetCrimeGoldViolent(void*, void*, void* value)
{
    Service* service = static_cast<Service*>(pPlayer_2);
    service->operations->invoke(service, value);
}
}   // namespace ns_GameScript_mem_Faction_GetCrimeGoldViolent

// @f4 0x1413ea1d0
namespace ns_GameScript_mem_Faction_GetInfamy {
// Same code as 0x1413b11e0 (matched). Original name unknown.

extern void* pPlayer_2;
void PlayerCharacter_GetTotalAccumulatedCrimeGold(void*, void*, void*);

void GameScript_mem_Faction_GetInfamy(void* apArg1, void* apArg2, void* apArg3)
{
    PlayerCharacter_GetTotalAccumulatedCrimeGold(pPlayer_2, apArg3, apArg3);
}
}   // namespace ns_GameScript_mem_Faction_GetInfamy

// @f4 0x1413ea1f0
namespace ns_GameScript_mem_Faction_GetInfamyNonViolent {
// Same code as 0x1413b11e0 (matched). Original name unknown.

extern void* pPlayer_2;
void PlayerCharacter_GetNonViolentAccumulatedCrimeGoldValue(void*, void*, void*);

void GameScript_mem_Faction_GetInfamyNonViolent(void* apArg1, void* apArg2, void* apArg3)
{
    PlayerCharacter_GetNonViolentAccumulatedCrimeGoldValue(pPlayer_2, apArg3, apArg3);
}
}   // namespace ns_GameScript_mem_Faction_GetInfamyNonViolent

// @f4 0x1413ea210
namespace ns_GameScript_mem_Faction_GetInfamyViolent {
// Same code as 0x1413b11e0 (matched). Original name unknown.

extern void* pPlayer_2;
void PlayerCharacter_GetViolentAccumulatedCrimeGoldValue(void*, void*, void*);

void GameScript_mem_Faction_GetInfamyViolent(void* apArg1, void* apArg2, void* apArg3)
{
    PlayerCharacter_GetViolentAccumulatedCrimeGoldValue(pPlayer_2, apArg3, apArg3);
}
}   // namespace ns_GameScript_mem_Faction_GetInfamyViolent

// @f4 0x1413ea230
namespace ns_GameScript_mem_Faction_GetFactionReaction {
class Actor;
class TESFaction;

extern const void* BSScript_Internal_CachedErrorMessageImpl_char_vftable[];  // CachedErrorMessageImpl<const char*> vtable
extern const char str_Cannot_get_faction_reaction_against_a_No[];

// Cached error message posted to the virtual machine.
struct CachedStringMessage {
    const void* const* vtable;
    const char* text;
    void* message;
};

class VirtualMachine {
public:
    void PostError(CachedStringMessage* error, uint32_t stackID, uint32_t severity) {
        PostErrorImpl(error, stackID, severity);
    }

private:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void PostErrorImpl(CachedStringMessage* error, uint32_t stackID, uint32_t severity);  // slot 60
};

void BSScript_ICachedErrorMessage_ctor(CachedStringMessage* message);
void BSScript_ICachedErrorMessage_dtor(CachedStringMessage* message);
void BSFixedString_ctor(void** text);
void BSFixedString_dtor(void** text);
uint32_t Actor_GetFactionFightReaction_TESFaction(Actor* actor, TESFaction* faction);

uint32_t GameScript_mem_Faction_GetFactionReaction(VirtualMachine* vm, uint32_t stackID, TESFaction* faction, Actor* actor)
{
    uint32_t result = 0;
    if (actor) {
        result = Actor_GetFactionFightReaction_TESFaction(actor, faction);
    } else {
        CachedStringMessage error;
        BSScript_ICachedErrorMessage_ctor(&error);
        error.vtable = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        error.text = str_Cannot_get_faction_reaction_against_a_No;
        BSFixedString_ctor(&error.message);
        vm->PostError(&error, stackID, 2);
        BSFixedString_dtor(&error.message);
        BSScript_ICachedErrorMessage_dtor(&error);
    }
    return result;
}
}   // namespace ns_GameScript_mem_Faction_GetFactionReaction

// @f4 0x1413ea2d0
namespace ns_GameScript_mem_Faction_GetStolenItemValueCrime {
// Same code as 0x1413b11e0 (matched). Original name unknown.

extern void* pPlayer_2;
void PlayerCharacter_GetStolenItemValueCrime(void*, void*, void*);

void GameScript_mem_Faction_GetStolenItemValueCrime(void* apArg1, void* apArg2, void* apArg3)
{
    PlayerCharacter_GetStolenItemValueCrime(pPlayer_2, apArg3, apArg3);
}
}   // namespace ns_GameScript_mem_Faction_GetStolenItemValueCrime

// @f4 0x1413ea2f0
namespace ns_GameScript_mem_Faction_GetStolenItemValueNoCrime {
// Same code as 0x1413b11e0 (matched). Original name unknown.

extern void* pPlayer_2;
void PlayerCharacter_GetStolenItemValueNoCrime(void*, void*, void*);

void GameScript_mem_Faction_GetStolenItemValueNoCrime(void* apArg1, void* apArg2, void* apArg3)
{
    PlayerCharacter_GetStolenItemValueNoCrime(pPlayer_2, apArg3, apArg3);
}
}   // namespace ns_GameScript_mem_Faction_GetStolenItemValueNoCrime

// @f4 0x1413ea310
namespace ns_GameScript_mem_Faction_ModCrimeGold {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object;

struct Object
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
    virtual void vf192();
    virtual void vf193();
    virtual void vf194();
    virtual void vf195();
    virtual void vf196();
    virtual void vf197();
    virtual void vf198();
    virtual void vf199();
    virtual void vf200();
    virtual void vf201();
    virtual void vf202();
    virtual void vf203();
    virtual void vf204();
    virtual void vf205();
    virtual void vf206();
    virtual void vf207();
    virtual void vf208();
    virtual void vf209();
    virtual void vf210();
    virtual void vf211();
    virtual void vf212();
    virtual void vf213();
    virtual void vf214();
    virtual void vf215(void*, int, void*);
};

extern Object* pPlayer_2;

void GameScript_mem_Faction_ModCrimeGold(void* apArg1, void* apArg2, void* apArg3, void* apArg4, unsigned char apArg5)
{
    pPlayer_2->vf215(apArg3, apArg5, apArg4);
}
}   // namespace ns_GameScript_mem_Faction_ModCrimeGold

// @f4 0x1413ea330
namespace ns_GameScript_mem_Faction_PlayerPayCrimeGold {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object;

struct Object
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
    virtual void vf192();
    virtual void vf193();
    virtual void vf194();
    virtual void vf195();
    virtual void vf196();
    virtual void vf197();
    virtual void vf198();
    virtual void vf199();
    virtual void vf200();
    virtual void vf201();
    virtual void vf202();
    virtual void vf203();
    virtual void vf204();
    virtual void vf205();
    virtual void vf206();
    virtual void vf207();
    virtual void vf208();
    virtual void vf209();
    virtual void vf210();
    virtual void vf211();
    virtual void vf212();
    virtual void vf213();
    virtual void vf214();
    virtual void vf215();
    virtual void vf216();
    virtual void vf217();
    virtual void vf218();
    virtual void vf219();
    virtual void vf220(void*, int, void*);
};

extern Object* pPlayer_2;

void GameScript_mem_Faction_PlayerPayCrimeGold(void* apArg1, void* apArg2, void* apArg3, void* apArg4, unsigned char apArg5)
{
    pPlayer_2->vf220(apArg3, apArg5, apArg4);
}
}   // namespace ns_GameScript_mem_Faction_PlayerPayCrimeGold

// @f4 0x1413ea660
namespace ns_GameScript_mem_Faction_SetCrimeGold {
struct Service;
struct Operations { void* preceding[214]; void (*set)(Service*, void*, bool); };
struct Service { Operations* operations; };
extern void* pPlayer_2;

void GameScript_mem_Faction_SetCrimeGold(void*, void*, void* value)
{
    Service* service = static_cast<Service*>(pPlayer_2);
    service->operations->set(service, value, false);
}
}   // namespace ns_GameScript_mem_Faction_SetCrimeGold

// @f4 0x1413ea680
namespace ns_GameScript_mem_Faction_SetCrimeGoldViolent {
struct Service;
struct Operations { void* preceding[214]; void (*set)(Service*, void*, bool); };
struct Service { Operations* operations; };
extern void* pPlayer_2;

void GameScript_mem_Faction_SetCrimeGoldViolent(void*, void*, void* value)
{
    Service* service = static_cast<Service*>(pPlayer_2);
    service->operations->set(service, value, true);
}
}   // namespace ns_GameScript_mem_Faction_SetCrimeGoldViolent

// @f4 0x1413ea6a0
namespace ns_GameScript_mem_Faction_SetEnemy {
// Papyrus Faction.SetEnemy: records the relation from this faction to the other one, and from the
// other one back, then tells the process lists. A None other faction posts a Papyrus error.

struct GameScript_mem_Faction_SetEnemy_Faction;
struct GameScript_mem_Faction_SetEnemy_VM;
struct GameScript_mem_Faction_SetEnemy_ProcessLists;

struct GameScript_mem_Faction_SetEnemy_ErrorMessage {
    const void* vtable;
    const char* message;
};

struct GameScript_mem_Faction_SetEnemy_String {
    const char* text;
};

struct GameScript_mem_Faction_SetEnemy_ErrorState {
    GameScript_mem_Faction_SetEnemy_ErrorMessage message;
    GameScript_mem_Faction_SetEnemy_String text;
};

void TESFaction_SetFactionFightReaction(GameScript_mem_Faction_SetEnemy_Faction* faction, GameScript_mem_Faction_SetEnemy_Faction* other, uint32_t neutral);
void ProcessLists_ClearCachedFactionFightReactions(GameScript_mem_Faction_SetEnemy_ProcessLists* lists);
void BSScript_ICachedErrorMessage_ctor(GameScript_mem_Faction_SetEnemy_ErrorMessage* message);
void BSScript_ICachedErrorMessage_dtor(GameScript_mem_Faction_SetEnemy_ErrorMessage* message);
void BSFixedString_ctor(GameScript_mem_Faction_SetEnemy_String* text);
void BSFixedString_dtor(GameScript_mem_Faction_SetEnemy_String* text);

extern const char BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
extern GameScript_mem_Faction_SetEnemy_ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;

typedef void (*GameScript_mem_Faction_SetEnemy_PostError)(GameScript_mem_Faction_SetEnemy_VM* vm, GameScript_mem_Faction_SetEnemy_ErrorMessage* message, uint32_t stackId, int severity);

void GameScript_mem_Faction_SetEnemy(GameScript_mem_Faction_SetEnemy_VM* vm, uint32_t stackId, GameScript_mem_Faction_SetEnemy_Faction* self, GameScript_mem_Faction_SetEnemy_Faction* akOther, bool abSelfIsNeutralToOther, bool abOtherIsNeutralToSelf)
{
    if (akOther != 0) {
        if (!abSelfIsNeutralToOther) {
            TESFaction_SetFactionFightReaction(self, akOther, true);
        } else {
            TESFaction_SetFactionFightReaction(self, akOther, false);
        }
        if (!abOtherIsNeutralToSelf) {
            TESFaction_SetFactionFightReaction(akOther, self, true);
        } else {
            TESFaction_SetFactionFightReaction(akOther, self, false);
        }
        ProcessLists_ClearCachedFactionFightReactions(BSTSingletonSDMBase_pinstanceS_ProcessLists);
    } else {
        GameScript_mem_Faction_SetEnemy_ErrorState error;
        BSScript_ICachedErrorMessage_ctor(&error.message);
        error.message.vtable = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        error.message.message = "Cannot be an ally of a None faction";
        BSFixedString_ctor(&error.text);
        GameScript_mem_Faction_SetEnemy_PostError post = *reinterpret_cast<GameScript_mem_Faction_SetEnemy_PostError*>(
            reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(vm)) + 0x1e0);
        post(vm, &error.message, stackId, 2);
        BSFixedString_dtor(&error.text);
        BSScript_ICachedErrorMessage_dtor(&error.message);
    }
}
}   // namespace ns_GameScript_mem_Faction_SetEnemy

// @f4 0x1413ea790
namespace ns_GameScript_BindTESFactionTypeToScript {
// Receives named entries by id.  src: reasoned name
struct Sink {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Report(uint32_t id, const char* name) = 0;  // vtable +0x38
};

struct Holder {
    Sink* sink;
};

// Reports entry 14 as "Faction".  src: STRING "Faction"
void GameScript_BindTESFactionTypeToScript(Holder* holder)
{
    holder->sink->Report(14, "Faction");
}
}   // namespace ns_GameScript_BindTESFactionTypeToScript

// @f4 0x1413ea7b0
namespace ns_GameScript_BindTESFactionToScript {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised
extern __declspec(thread) int32_t etMemContextS; // allocation context of the current thread

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateScriptMemory(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

// Saves the thread's allocation context on entry and puts it back on exit.
struct AllocationContext
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};

// Type descriptor of a script value: a primitive kind, or a pointer to a complex type.
struct ScriptType
{
    enum Kind
    {
        kNone = 0,
        kString = 2,
        kInteger = 3,
        kFloat = 4,
        kBoolean = 5
    };

    struct Primitive
    {
        uint32_t kind;
        uint32_t detail;
    };

    union
    {
        uint64_t encoding;
        Primitive primitive;
    };

    explicit ScriptType(Kind kind) : encoding(0) { primitive.kind = kind; }
    ScriptType& operator=(const ScriptType& other)
    {
        encoding = other.encoding;
        return *this;
    }
};

struct ScriptParameter
{
    const char* name;
    ScriptType type;
};

typedef void (*NativeCallback)();

// Layout of BSScript::NF_util::NativeFunctionBase followed by the callback of the NativeFunction classes.
struct NativeFunction
{
    const void* dispatch;
    uint32_t references;
    const char* name;
    const char* scriptClass;
    const char* stateName;
    ScriptType returnType;
    ScriptParameter* parameters;
    uint16_t parameterCount;
    uint16_t parameterCapacity;
    uint32_t parameterFlags;
    bool isStatic;
    bool isCallableFromTasklets;
    bool isLatent;
    uint32_t userFlags;
    const char* documentation;
    NativeCallback callback;
};

struct VirtualMachine
{
    virtual void Method00();
    virtual void Method01();
    virtual void Method02();
    virtual void Method03();
    virtual void Method04();
    virtual void Method05();
    virtual void Method06();
    virtual void Method07();
    virtual void Method08();
    virtual void Method09();
    virtual void Method10();
    virtual void Method11();
    virtual void Method12();
    virtual void Method13();
    virtual void Method14();
    virtual void Method15();
    virtual void Method16();
    virtual void Method17();
    virtual void Method18();
    virtual void Method19();
    virtual void Method20();
    virtual void Method21();
    virtual void Method22();
    virtual void Method23();
    virtual void Method24();
    virtual void Method25();
    virtual void Method26();
    virtual void BindNativeMethod(NativeFunction* function);
    virtual void Method28();
    virtual void SetCallableFromTasklets(const char* scriptClass, const char* name, bool callable);
};

NativeFunction* BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(NativeFunction* function, const char* name, const char* scriptClass, bool isStatic,
                              uint32_t parameterCount);
extern const void* const BSScript_NativeFunction0_TESFaction_bool_vftable[];
void GameScript_mem_Faction_CanPayCrimeGold();
extern const void* const BSScript_NativeFunction0_TESFaction_unsigned_int_vftable[];
void GameScript_mem_Faction_GetCrimeGold_address();
void GameScript_mem_Faction_GetCrimeGoldNonViolent_address();
void GameScript_mem_Faction_GetCrimeGoldViolent_address();
void GameScript_mem_Faction_GetInfamy_address();
void GameScript_mem_Faction_GetInfamyNonViolent_address();
void GameScript_mem_Faction_GetInfamyViolent_address();
NativeFunction* BSScript_NativeFunction1_TESFaction_unsigned_int_Actor_ctor(NativeFunction*, const char* name, const char* scriptClass, NativeCallback callback, VirtualMachine*& machine);
void GameScript_mem_Faction_GetFactionReaction();
void GameScript_mem_Faction_GetStolenItemValueCrime_address();
void GameScript_mem_Faction_GetStolenItemValueNoCrime_address();
NativeFunction* BSScript_NativeFunction1_TESFaction_bool_TESFaction_ctor(NativeFunction*, const char* name, const char* scriptClass, NativeCallback callback, VirtualMachine*& machine);
void GameScript_BindTESFactionToScript_mem_Faction_IsFactionInCrimeGroup_Faction_IsFactionInCrimeGroup();
void GameScript_BindTESFactionToScript_mem_Faction_IsPlayerEnemy_Faction_IsPlayerEnemy();
void GameScript_BindTESFactionToScript_mem_Faction_IsPlayerExpelled_Faction_IsPlayerExpelled();
extern const void* const BSScript_NativeFunction2_TESFaction_void_int_bool_vftable[];
void GameScript_mem_Faction_ModCrimeGold_address();
extern const void* const BSScript_NativeFunction2_TESFaction_void_bool_bool_vftable[];
void GameScript_mem_Faction_PlayerPayCrimeGold_address();
extern const void* const BSScript_NativeFunction0_TESFaction_void_vftable[];
void GameScript_mem_Faction_SendAssaultAlarm();
extern const void* const BSScript_NativeFunction2_TESFaction_bool_bool_bool_vftable[];
extern const void* const BSScript_NativeLatentFunction2_TESFaction_void_bool_bool_vftable[];
void GameScript_latentMem_Faction_SendPlayerToJail();
NativeFunction* BSScript_NativeFunction3_TESFaction_void_TESFaction_bool_bool_ctor(NativeFunction*, const char* name, const char* scriptClass, NativeCallback callback, VirtualMachine*& machine);
void GameScript_mem_Faction_SetAlly();
extern const void* const BSScript_NativeFunction1_TESFaction_void_unsigned_int_vftable[];
void GameScript_mem_Faction_SetCrimeGold_address();
void GameScript_mem_Faction_SetCrimeGoldViolent_address();
void GameScript_mem_Faction_SetEnemy();
extern const void* const BSScript_NativeFunction1_TESFaction_void_bool_vftable[];
void GameScript_BindTESFactionToScript_mem_Faction_SetPlayerEnemy_Faction_SetPlayerEnemy();
void GameScript_BindTESFactionToScript_mem_Faction_SetPlayerExpelled_Faction_SetPlayerExpelled();

inline NativeFunction* ConstructFunction0(NativeFunction* function, const char* name, const char* scriptClass,
                                          bool isStatic, NativeCallback callback, const void* dispatch, ScriptType::Kind result)
{
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(function, name, scriptClass, isStatic, 0);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    context.Leave();
    return function;
}

inline NativeFunction* NewFunction0(const char* name, const char* scriptClass, bool isStatic, NativeCallback callback,
                                    const void* dispatch, ScriptType::Kind result)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? ConstructFunction0(function, name, scriptClass, isStatic, callback, dispatch, result) : 0;
}

typedef NativeFunction* (*ObjectFunctionConstructor)(NativeFunction* function, const char* name,
                                                     const char* scriptClass, NativeCallback callback,
                                                     VirtualMachine*& machine);

inline NativeFunction* NewObjectFunction(ObjectFunctionConstructor construct, const char* name,
                                         const char* scriptClass, NativeCallback callback, VirtualMachine*& machine)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? construct(function, name, scriptClass, callback, machine) : 0;
}

inline NativeFunction* ConstructFunction2(NativeFunction* function, const char* name, const char* scriptClass,
                                          bool isStatic, NativeCallback callback, const void* dispatch, ScriptType::Kind result,
                                          ScriptType::Kind first, ScriptType::Kind second)
{
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(function, name, scriptClass, isStatic, 2);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    function->parameters[0].type = ScriptType(first);
    function->parameters[1].type = ScriptType(second);
    context.Leave();
    return function;
}

inline NativeFunction* NewFunction2(const char* name, const char* scriptClass, bool isStatic, NativeCallback callback,
                                    const void* dispatch, ScriptType::Kind result, ScriptType::Kind first,
                                    ScriptType::Kind second)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? ConstructFunction2(function, name, scriptClass, isStatic, callback, dispatch, result, first, second) : 0;
}

inline NativeFunction* ConstructLatentFunction2(NativeFunction* function, const char* name, const char* scriptClass, bool isStatic,
                                           NativeCallback callback, const void* base, const void* dispatch,
                                           ScriptType::Kind result, ScriptType::Kind first, ScriptType::Kind second)
{
    ConstructFunction2(function, name, scriptClass, isStatic, callback, base, ScriptType::kBoolean, first, second);
    function->dispatch = dispatch;
    function->returnType = ScriptType(result);
    function->isLatent = true;
    return function;
}

inline NativeFunction* NewLatentFunction2(const char* name, const char* scriptClass, bool isStatic,
                                           NativeCallback callback, const void* base, const void* dispatch,
                                           ScriptType::Kind result, ScriptType::Kind first, ScriptType::Kind second)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? ConstructLatentFunction2(function, name, scriptClass, isStatic, callback, base, dispatch, result, first, second) : 0;
}

inline NativeFunction* ConstructFunction1(NativeFunction* function, const char* name, const char* scriptClass,
                                          bool isStatic, NativeCallback callback, const void* dispatch, ScriptType::Kind result,
                                          ScriptType::Kind first)
{
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(function, name, scriptClass, isStatic, 1);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    function->parameters[0].type = ScriptType(first);
    context.Leave();
    return function;
}

inline NativeFunction* NewFunction1(const char* name, const char* scriptClass, bool isStatic, NativeCallback callback,
                                    const void* dispatch, ScriptType::Kind result, ScriptType::Kind first)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? ConstructFunction1(function, name, scriptClass, isStatic, callback, dispatch, result, first) : 0;
}

void GameScript_BindTESFactionToScript(VirtualMachine*& machine)
{
    AllocationContext context;
    context.Enter(0x17);

    machine->BindNativeMethod(NewFunction0("CanPayCrimeGold", "Faction", false, GameScript_mem_Faction_CanPayCrimeGold, BSScript_NativeFunction0_TESFaction_bool_vftable, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction0("GetCrimeGold", "Faction", false, GameScript_mem_Faction_GetCrimeGold_address, BSScript_NativeFunction0_TESFaction_unsigned_int_vftable, ScriptType::kInteger));
    machine->BindNativeMethod(NewFunction0("GetCrimeGoldNonViolent", "Faction", false, GameScript_mem_Faction_GetCrimeGoldNonViolent_address, BSScript_NativeFunction0_TESFaction_unsigned_int_vftable, ScriptType::kInteger));
    machine->BindNativeMethod(NewFunction0("GetCrimeGoldViolent", "Faction", false, GameScript_mem_Faction_GetCrimeGoldViolent_address, BSScript_NativeFunction0_TESFaction_unsigned_int_vftable, ScriptType::kInteger));
    machine->BindNativeMethod(NewFunction0("GetInfamy", "Faction", false, GameScript_mem_Faction_GetInfamy_address, BSScript_NativeFunction0_TESFaction_unsigned_int_vftable, ScriptType::kInteger));
    machine->BindNativeMethod(NewFunction0("GetInfamyNonViolent", "Faction", false, GameScript_mem_Faction_GetInfamyNonViolent_address, BSScript_NativeFunction0_TESFaction_unsigned_int_vftable, ScriptType::kInteger));
    machine->BindNativeMethod(NewFunction0("GetInfamyViolent", "Faction", false, GameScript_mem_Faction_GetInfamyViolent_address, BSScript_NativeFunction0_TESFaction_unsigned_int_vftable, ScriptType::kInteger));
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction1_TESFaction_unsigned_int_Actor_ctor, "GetFactionReaction", "Faction", GameScript_mem_Faction_GetFactionReaction, machine));
    machine->BindNativeMethod(NewFunction0("GetStolenItemValueCrime", "Faction", false, GameScript_mem_Faction_GetStolenItemValueCrime_address, BSScript_NativeFunction0_TESFaction_unsigned_int_vftable, ScriptType::kInteger));
    machine->BindNativeMethod(NewFunction0("GetStolenItemValueNoCrime", "Faction", false, GameScript_mem_Faction_GetStolenItemValueNoCrime_address, BSScript_NativeFunction0_TESFaction_unsigned_int_vftable, ScriptType::kInteger));
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction1_TESFaction_bool_TESFaction_ctor, "IsFactionInCrimeGroup", "Faction", GameScript_BindTESFactionToScript_mem_Faction_IsFactionInCrimeGroup_Faction_IsFactionInCrimeGroup, machine));
    machine->BindNativeMethod(NewFunction0("IsPlayerEnemy", "Faction", false, GameScript_BindTESFactionToScript_mem_Faction_IsPlayerEnemy_Faction_IsPlayerEnemy, BSScript_NativeFunction0_TESFaction_bool_vftable, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction0("IsPlayerExpelled", "Faction", false, GameScript_BindTESFactionToScript_mem_Faction_IsPlayerExpelled_Faction_IsPlayerExpelled, BSScript_NativeFunction0_TESFaction_bool_vftable, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction2("ModCrimeGold", "Faction", false, GameScript_mem_Faction_ModCrimeGold_address, BSScript_NativeFunction2_TESFaction_void_int_bool_vftable, ScriptType::kNone, ScriptType::kInteger, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction2("PlayerPayCrimeGold", "Faction", false, GameScript_mem_Faction_PlayerPayCrimeGold_address, BSScript_NativeFunction2_TESFaction_void_bool_bool_vftable, ScriptType::kNone, ScriptType::kBoolean, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction0("SendAssaultAlarm", "Faction", false, GameScript_mem_Faction_SendAssaultAlarm, BSScript_NativeFunction0_TESFaction_void_vftable, ScriptType::kNone));
    machine->BindNativeMethod(NewLatentFunction2("SendPlayerToJail", "Faction", false, GameScript_latentMem_Faction_SendPlayerToJail, BSScript_NativeFunction2_TESFaction_bool_bool_bool_vftable, BSScript_NativeLatentFunction2_TESFaction_void_bool_bool_vftable, ScriptType::kNone, ScriptType::kBoolean, ScriptType::kBoolean));
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction3_TESFaction_void_TESFaction_bool_bool_ctor, "SetAlly", "Faction", GameScript_mem_Faction_SetAlly, machine));
    machine->BindNativeMethod(NewFunction1("SetCrimeGold", "Faction", false, GameScript_mem_Faction_SetCrimeGold_address, BSScript_NativeFunction1_TESFaction_void_unsigned_int_vftable, ScriptType::kNone, ScriptType::kInteger));
    machine->BindNativeMethod(NewFunction1("SetCrimeGoldViolent", "Faction", false, GameScript_mem_Faction_SetCrimeGoldViolent_address, BSScript_NativeFunction1_TESFaction_void_unsigned_int_vftable, ScriptType::kNone, ScriptType::kInteger));
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction3_TESFaction_void_TESFaction_bool_bool_ctor, "SetEnemy", "Faction", GameScript_mem_Faction_SetEnemy, machine));
    machine->BindNativeMethod(NewFunction1("SetPlayerEnemy", "Faction", false, GameScript_BindTESFactionToScript_mem_Faction_SetPlayerEnemy_Faction_SetPlayerEnemy, BSScript_NativeFunction1_TESFaction_void_bool_vftable, ScriptType::kNone, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction1("SetPlayerExpelled", "Faction", false, GameScript_BindTESFactionToScript_mem_Faction_SetPlayerExpelled_Faction_SetPlayerExpelled, BSScript_NativeFunction1_TESFaction_void_bool_vftable, ScriptType::kNone, ScriptType::kBoolean));

    context.Leave();
}
}   // namespace ns_GameScript_BindTESFactionToScript

// @f4 0x1413eb5f0
namespace ns_GameScript_BindTESFactionToScript_mem_Faction_IsFactionInCrimeGroup_Faction_IsFactionInCrimeGroup {
class TESFaction { public: bool IsFactionInCrimeGroup(TESFaction*) const; };

bool GameScript_BindTESFactionToScript_mem_Faction_IsFactionInCrimeGroup_Faction_IsFactionInCrimeGroup(void*, void*, const TESFaction* self, TESFaction* other)
{
    return self->IsFactionInCrimeGroup(other);
}
}   // namespace ns_GameScript_BindTESFactionToScript_mem_Faction_IsFactionInCrimeGroup_Faction_IsFactionInCrimeGroup

// @f4 0x1413eb610
namespace ns_GameScript_BindTESFactionToScript_mem_Faction_IsPlayerEnemy_Faction_IsPlayerEnemy {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void TESFaction_GetPCAnEnemy(void*, void*, void*);

void GameScript_BindTESFactionToScript_mem_Faction_IsPlayerEnemy_Faction_IsPlayerEnemy(void* apArg1, void* apArg2, void* apArg3)
{
    TESFaction_GetPCAnEnemy(apArg3, apArg2, apArg3);
}
}   // namespace ns_GameScript_BindTESFactionToScript_mem_Faction_IsPlayerEnemy_Faction_IsPlayerEnemy

// @f4 0x1413eb620
namespace ns_GameScript_BindTESFactionToScript_mem_Faction_IsPlayerExpelled_Faction_IsPlayerExpelled {
struct Record
{
    unsigned char unknown[0x58];
    unsigned value;
};

unsigned char GameScript_BindTESFactionToScript_mem_Faction_IsPlayerExpelled_Faction_IsPlayerExpelled(void*, void*, const Record* self)
{
    return (self->value & 0x4u) != 0;
}
}   // namespace ns_GameScript_BindTESFactionToScript_mem_Faction_IsPlayerExpelled_Faction_IsPlayerExpelled

// @f4 0x1413eb630
namespace ns_GameScript_BindTESFactionToScript_mem_Faction_SetPlayerEnemy_Faction_SetPlayerEnemy {
class TESFaction { public: void SetPCAnEnemy(bool, bool); };

void GameScript_BindTESFactionToScript_mem_Faction_SetPlayerEnemy_Faction_SetPlayerEnemy(void*, void*, TESFaction* faction, bool enabled)
{
    faction->SetPCAnEnemy(enabled, true);
}
}   // namespace ns_GameScript_BindTESFactionToScript_mem_Faction_SetPlayerEnemy_Faction_SetPlayerEnemy

// @f4 0x1413eb650
namespace ns_GameScript_BindTESFactionToScript_mem_Faction_SetPlayerExpelled_Faction_SetPlayerExpelled {
void TESFaction_SetFlag(void*, unsigned, bool);

void GameScript_BindTESFactionToScript_mem_Faction_SetPlayerExpelled_Faction_SetPlayerExpelled(void*, void*, void* faction, bool enabled)
{
    TESFaction_SetFlag(faction, 4, enabled);
}
}   // namespace ns_GameScript_BindTESFactionToScript_mem_Faction_SetPlayerExpelled_Faction_SetPlayerExpelled

// @f4 0x1413eb680
namespace ns_BGSTESFactionBindings_lambda_9ab90ed0_operator_call {
struct Entry;

struct EntryDB {
    char pad[0x200];
    char EStreamer[1];
};

extern EntryDB* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* streamer, Entry* entry, unsigned int id);

// <lambda_9ab90ed0b7bc99b7fe48bcb1807068f4>::operator() // src: PDB 1.10.155
bool BGSTESFactionBindings_lambda_9ab90ed0_operator_call(const unsigned int* aHandle, Entry** a2) {
    Entry* entry = *a2;
    if (entry != nullptr) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->EStreamer, entry, *aHandle);
    }
    return false;
}
}   // namespace ns_BGSTESFactionBindings_lambda_9ab90ed0_operator_call

// @f4 0x1413eb700
namespace ns_BGSTESFactionBindings_lambda_24ae73b9_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool BGSTESFactionBindings_lambda_24ae73b9_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_BGSTESFactionBindings_lambda_24ae73b9_operator_call

// @f4 0x1413eb7b0
namespace ns_BGSTESFactionBindings_lambda_7335dc2d_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSTESFactionBindings_lambda_7335dc2d_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_BGSTESFactionBindings_lambda_7335dc2d_operator_call

// @f4 0x1413eb7d0
namespace ns_BGSTESFactionBindings_lambda_7335dc2d_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool BGSTESFactionBindings_lambda_7335dc2d_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_BGSTESFactionBindings_lambda_7335dc2d_helper_func_cdecl

// @f4 0x1413eb820
namespace ns_BGSTESFactionBindings_lambda_9b229e82_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSTESFactionBindings_lambda_9b229e82_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_BGSTESFactionBindings_lambda_9b229e82_operator_call

// @f4 0x1413eb870
namespace ns_BGSTESFactionBindings_lambda_9b229e82_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSTESFactionBindings_lambda_9b229e82_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_BGSTESFactionBindings_lambda_9b229e82_helper_func_cdecl

// @f4 0x1413eb8f0
namespace ns_BGSTESFactionBindings_lambda_0814f81a_operator_call {
struct EntryFilter { const uint8_t* acceptedType; void** receiver; };
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* receiver, const void* const* entry);

int BGSTESFactionBindings_lambda_0814f81a_operator_call(const EntryFilter* self, const void* const* entry)
{
    const void* incoming = *entry;
    uint8_t expected = *self->acceptedType;
    uint8_t actual = static_cast<const uint8_t*>(incoming)[0x1a];
    if (actual == expected) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*self->receiver, entry);
    }
    return 1;
}
}   // namespace ns_BGSTESFactionBindings_lambda_0814f81a_operator_call

// @f4 0x1413eb930
namespace ns_BGSTESFactionBindings_lambda_f5fcbb33_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int BGSTESFactionBindings_lambda_f5fcbb33_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}
}   // namespace ns_BGSTESFactionBindings_lambda_f5fcbb33_operator_call

// @f4 0x1413eb970
namespace ns_BGSTESFactionBindings_lambda_84840066_operator_call {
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

uint32_t BGSTESFactionBindings_lambda_84840066_operator_call(Functor* self, Form** form)
{
    return (*self)(form);
}
}   // namespace ns_BGSTESFactionBindings_lambda_84840066_operator_call

// @f4 0x1413eb9c0
namespace ns_GameScript_ConcreteDelayFunctorFactory_ctor_SendPlayerToJailFunctor {
// GameScript::ConcreteDelayFunctorFactory<SendPlayerToJailFunctor, 18>
struct SendPlayerToJailFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_SendPlayerToJailFunctor[];  // ConcreteDelayFunctorFactory<SendPlayerToJailFunctor, 18> vftable

void GameScript_DelayFunctorFactory_RegisterFactory(uint32_t functorType, SendPlayerToJailFunctorFactory* factory);  // DelayFunctorFactory registry: register type

// src: RTTI ConcreteDelayFunctorFactory<SendPlayerToJailFunctor,18> (constructor: vtable store, then registers the factory)
SendPlayerToJailFunctorFactory* SendPlayerToJailFunctorFactory_Construct(SendPlayerToJailFunctorFactory* factory)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_SendPlayerToJailFunctor;
    GameScript_DelayFunctorFactory_RegisterFactory(0x12, factory);
    return factory;
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_ctor_SendPlayerToJailFunctor

// @f4 0x1413eb9f0
namespace ns_BSScript_NativeFunction0_TESFaction_unsigned_int_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction0_TESFaction_unsigned_int_vftable[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct ParamArray
{
	Param* pData;
	Param& operator[](unsigned int i) { return pData[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	ParamArray kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction0_TESFaction_unsigned_int_ctor(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, apName, apObject, false, 0);
	apThis->pCallback = apCallback;
	apThis->vptr = BSScript_NativeFunction0_TESFaction_unsigned_int_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(3);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction0_TESFaction_unsigned_int_ctor

// @f4 0x1413eba70
namespace ns_BSScript_NativeFunction0_TESFaction_void_ctor {
class TESFaction;
struct NativeFactionFunction;
typedef void (*FactionCallback)(TESFaction*);

extern void* BSScript_NativeFunction0_TESFaction_void_vftable;
extern __declspec(thread) int32_t etMemContextS;

NativeFactionFunction* BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(NativeFactionFunction* function, const char* name,
                                   const char* scriptClass, bool isStatic, uint32_t parameterCount);

struct ScriptType
{
    enum PrimitiveKind { kNone = 0 };

    struct Primitive
    {
        uint32_t kind;
        uint32_t detail;
    };

    union
    {
        uint64_t encoding;
        Primitive primitive;
    };

    explicit ScriptType(PrimitiveKind kind)
        : encoding(0)
    {
        primitive.kind = kind;
    }
};

struct AllocationContextScope
{
    int32_t previous;

    void Enter() { previous = etMemContextS; }
    void Leave() { etMemContextS = previous; }
};

struct NativeFactionFunction
{
    void** dispatch;
    uint32_t references;
    const char* name;
    const char* scriptClass;
    const char* stateName;
    ScriptType returnType;
    void* parameters;
    uint32_t parameterCount;
    uint32_t parameterCapacity;
    uint32_t flags;
    uint32_t callFlags;
    const char* documentation;
    FactionCallback callback;

    NativeFactionFunction* BSScript_NativeFunction0_TESFaction_void_ctor(const char* name, const char* scriptClass, FactionCallback invoke);
};

NativeFactionFunction* NativeFactionFunction::BSScript_NativeFunction0_TESFaction_void_ctor(const char* name, const char* scriptClass,
                                                           FactionCallback invoke)
{
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(this, name, scriptClass, false, 0);
    callback = invoke;
    dispatch = &BSScript_NativeFunction0_TESFaction_void_vftable;

    AllocationContextScope scope;
    scope.Enter();
    returnType = ScriptType(ScriptType::kNone);
    scope.Leave();
    return this;
}
}   // namespace ns_BSScript_NativeFunction0_TESFaction_void_ctor

// @f4 0x1413ebaf0
namespace ns_BSScript_NativeFunction0_TESFaction_bool_ctor {
extern char BSScript_NativeFunction0_TESFaction_bool_vftable;
extern __declspec(thread) int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* object, void* first, void* second, int third, int fourth);

struct TypeCode {
    struct Fields {
        uint32_t type;
        uint32_t field_04;
    };
    TypeCode() { raw = 0; }
    union {
        uint64_t raw;
        Fields fields;
    };
};

struct ScopedTag {
    int previous;
    ScopedTag(int tag) {
        previous = etMemContextS;
        etMemContextS = tag;
    }
    ~ScopedTag() { etMemContextS = previous; }
};

struct Function {
    void* vtable;
    char field_08[0x20];
    TypeCode returnType;
    char field_30[0x20];
    void* callback;
};

// Constructs a function object: base setup, vtable, callback and return type.
Function* BSScript_NativeFunction0_TESFaction_bool_ctor(Function* object, void* first, void* second, void* callback) {
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(object, first, second, 0, 0);
    object->callback = callback;
    object->vtable = &BSScript_NativeFunction0_TESFaction_bool_vftable;
    TypeCode code;
    code.fields.type = 5;
    ScopedTag scope(5);
    object->returnType = code;
    return object;
}
}   // namespace ns_BSScript_NativeFunction0_TESFaction_bool_ctor

// @f4 0x1413ebc70
namespace ns_BSScript_NativeFunction1_TESFaction_void_unsigned_int_ctor {
class TESFaction;
typedef void (*FactionCallback)(TESFaction*, uint32_t);

extern void* BSScript_NativeFunction1_TESFaction_void_unsigned_int_vftable;
extern __declspec(thread) int32_t etMemContextS;

struct NativeFactionFunction;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(NativeFactionFunction* function, const char* name,
                    const char* scriptClass, bool isStatic, uint32_t parameterCount);

struct ScriptType
{
    enum Kind { kNone = 0, kInteger = 3 };

    struct Primitive
    {
        uint32_t kind;
        uint32_t detail;
    };

    union
    {
        uint64_t encoding;
        Primitive primitive;
    };

    ScriptType& operator=(const ScriptType& other)
    {
        encoding = other.encoding;
        return *this;
    }

    explicit ScriptType(Kind kind) : encoding(0)
    {
        primitive.kind = kind;
    }
};

struct ScriptParameter
{
    const char* name;
    ScriptType type;
};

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

struct NativeFactionFunction
{
    void** dispatch;
    uint32_t references;
    const char* name;
    const char* scriptClass;
    const char* stateName;
    ScriptType returnType;
    ScriptParameter* parameters;
    uint32_t parameterCount;
    uint32_t parameterCapacity;
    uint32_t flags;
    uint32_t callFlags;
    const char* documentation;
    FactionCallback callback;

    NativeFactionFunction* BSScript_NativeFunction1_TESFaction_void_unsigned_int_ctor(const char* name, const char* scriptClass, FactionCallback function);
};

NativeFactionFunction* NativeFactionFunction::BSScript_NativeFunction1_TESFaction_void_unsigned_int_ctor(const char* name, const char* scriptClass,
                                                            FactionCallback function)
{
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(this, name, scriptClass, false, 1);
    callback = function;
    dispatch = &BSScript_NativeFunction1_TESFaction_void_unsigned_int_vftable;

    AllocationContextScope scope;
    scope.Enter(0x12);
    returnType = ScriptType(ScriptType::kNone);
    parameters[0].type = ScriptType(ScriptType::kInteger);
    scope.Leave();
    return this;
}
}   // namespace ns_BSScript_NativeFunction1_TESFaction_void_unsigned_int_ctor

// @f4 0x1413ebd10
namespace ns_BSScript_NativeFunction1_TESFaction_void_bool_ctor {
extern char BSScript_NativeFunction1_TESFaction_void_bool_vftable;
extern __declspec(thread) int etMemContextS;

// An eight byte type descriptor: the type code and a reserved word.
union TypeDesc {
    uint64_t raw;

    struct {
        uint32_t type;
        uint32_t reserved;
    } value;

    explicit TypeDesc(uint32_t code) {
        raw = 0;
        value.type = code;
    }

    ~TypeDesc() { raw = 0; }
    TypeDesc& operator=(const TypeDesc& other) { raw = other.raw; return *this; }
};

struct SlotOwner {
    uint64_t field_00;
    TypeDesc type;
};

struct ScopeObject {
    void* vtable;
    uint8_t field_08[0x20];
    TypeDesc field_28;
    SlotOwner* field_30;
    uint8_t field_38[0x18];
    void* field_50;
};

struct AllocationTagScope {
    int previous;
    explicit AllocationTagScope(int tag) {
        previous = etMemContextS;
        etMemContextS = tag;
    }
    ~AllocationTagScope() { etMemContextS = previous; }
};

void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(ScopeObject* object, void* first, void* second, void* third, int flag);

// Constructs the object, then fills two type descriptors under a tag scope.
ScopeObject* BSScript_NativeFunction1_TESFaction_void_bool_ctor(ScopeObject* object, void* first, void* second, void* extra)
{
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(object, first, second, 0, 1);
    object->vtable = &BSScript_NativeFunction1_TESFaction_void_bool_vftable;
    object->field_50 = extra;
    AllocationTagScope scope(0x12);
    object->field_28 = TypeDesc(0);
    SlotOwner* owner = object->field_30;
    owner->type = TypeDesc(5);
    return object;
}
}   // namespace ns_BSScript_NativeFunction1_TESFaction_void_bool_ctor

// @f4 0x1413ebeb0
namespace ns_BSScript_NativeFunction2_TESFaction_void_int_bool_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction2_TESFaction_void_int_bool_vftable[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct ParamArray
{
	Param* pData;
	Param& operator[](unsigned int i) { return pData[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	ParamArray kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction2_TESFaction_void_int_bool_ctor(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, apName, apObject, false, 2);
	apThis->pCallback = apCallback;
	apThis->vptr = BSScript_NativeFunction2_TESFaction_void_int_bool_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(3);
		kArray[1].kType = TypeInfo(5);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction2_TESFaction_void_int_bool_ctor

// @f4 0x1413ebf60
namespace ns_BSScript_NativeFunction2_TESFaction_void_bool_bool_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction2_TESFaction_void_bool_bool_vftable[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct ParamArray
{
	Param* pData;
	Param& operator[](unsigned int i) { return pData[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	ParamArray kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction2_TESFaction_void_bool_bool_ctor(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, apName, apObject, false, 2);
	apThis->pCallback = apCallback;
	apThis->vptr = BSScript_NativeFunction2_TESFaction_void_bool_bool_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(5);
		kArray[1].kType = TypeInfo(5);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction2_TESFaction_void_bool_bool_ctor

// @f4 0x1413ec010
namespace ns_BSScript_NativeFunction2_TESFaction_bool_bool_bool_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction2_TESFaction_bool_bool_bool_vftable[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct ParamArray
{
	Param* pData;
	Param& operator[](unsigned int i) { return pData[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	ParamArray kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction2_TESFaction_bool_bool_bool_ctor(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, apName, apObject, false, 2);
	apThis->pCallback = apCallback;
	apThis->vptr = BSScript_NativeFunction2_TESFaction_bool_bool_bool_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(5);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(5);
		kArray[1].kType = TypeInfo(5);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction2_TESFaction_bool_bool_bool_ctor

// @f4 0x1413ec220
namespace ns_BSScript_NativeLatentFunction2_TESFaction_void_bool_bool_ctor {
extern const void* const BSScript_NativeLatentFunction2_TESFaction_void_bool_bool_vftable; // ??_7?$NativeLatentFunction2@VTESFaction@@X_N_N@BSScript@@6B@

namespace BSScript {

// A script variable type; the raw value holds either a basic type id or a class pointer.
struct TypeInfo {
    TypeInfo() {}
    explicit TypeInfo(uint32_t type)
    {
        raw = 0;
        basicType = type;
    }
    TypeInfo& operator=(const TypeInfo& other)
    {
        raw = other.raw;
        return *this;
    }
    union {
        uint64_t raw;
        uint32_t basicType;
    };
};

// NativeLatentFunction2<TESFaction, void, ...> (vtable ??_7?$NativeLatentFunction2@VTESFaction@@X_N_N@BSScript@@6B@): a latent native member function of TESFaction.
class TESFactionLatentNativeFunction2
{
public:
    typedef void* Callback;

    TESFactionLatentNativeFunction2(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

void BSScript_NativeFunction2_TESFaction_bool_bool_bool_ctor(BSScript::TESFactionLatentNativeFunction2* function, const char* name, const char* className,
                   BSScript::TESFactionLatentNativeFunction2::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction2<TESFaction, void, ...> vtable); void is script type 0
TESFactionLatentNativeFunction2::TESFactionLatentNativeFunction2(const char* name, const char* className, Callback callback, TypeInfo extra)
{
    BSScript_NativeFunction2_TESFaction_bool_bool_bool_ctor(this, name, className, callback, extra);
    vtable = &BSScript_NativeLatentFunction2_TESFaction_void_bool_bool_vftable;
    extra = TypeInfo(0); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = extra;
    isLatent = true;
}
}
}   // namespace ns_BSScript_NativeLatentFunction2_TESFaction_void_bool_bool_ctor

// @f4 0x1413ec2e0
namespace ns_GameScript_ConcreteDelayFunctorFactory_dtor_SendPlayerToJailFunctor {
// GameScript::ConcreteDelayFunctorFactory<SendPlayerToJailFunctor, 18>
struct SendPlayerToJailFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_SendPlayerToJailFunctor[];  // ConcreteDelayFunctorFactory<SendPlayerToJailFunctor, 18> vftable

void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(SendPlayerToJailFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<SendPlayerToJailFunctor,18> (destructor: unregisters the type, then the base destructor)
void SendPlayerToJailFunctorFactory_Destruct(SendPlayerToJailFunctorFactory* factory)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_SendPlayerToJailFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x12);
    GameScript_DelayFunctorFactory_dtor(factory);
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_dtor_SendPlayerToJailFunctor

// @f4 0x1413ec3d0
namespace ns_GameScript_SendPlayerToJailFunctor_dtor {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// An object holding a counted pointer at +0x18.  src: reasoned name
struct Holder {
    char unknown000[0x18];
    RefObject* object;

    void GameScript_SendPlayerToJailFunctor_dtor();
};

void GameScript_DelayFunctor_dtor(Holder* holder);

// Drops the held reference, then finishes the teardown.
void Holder::GameScript_SendPlayerToJailFunctor_dtor()
{
    if (RefObject* held = object) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    GameScript_DelayFunctor_dtor(this);
}
}   // namespace ns_GameScript_SendPlayerToJailFunctor_dtor

// @f4 0x1413ec400
namespace ns_GameScript_ConcreteDelayFunctorFactory_scalar_deleting_dtor_SendPlayerToJailFunctor {
// GameScript::ConcreteDelayFunctorFactory<SendPlayerToJailFunctor, 18>
struct SendPlayerToJailFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_SendPlayerToJailFunctor[];  // ConcreteDelayFunctorFactory<SendPlayerToJailFunctor, 18> vftable

extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);
void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(SendPlayerToJailFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<SendPlayerToJailFunctor,18>, virtual slot 0 (scalar deleting destructor)
SendPlayerToJailFunctorFactory* SendPlayerToJailFunctorFactory_ScalarDeletingDestructor(SendPlayerToJailFunctorFactory* factory, uint32_t flags)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_SendPlayerToJailFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x12);
    GameScript_DelayFunctorFactory_dtor(factory);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, factory, false);
    }
    return factory;
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_scalar_deleting_dtor_SendPlayerToJailFunctor

// @f4 0x1413ec470
namespace ns_BSScript_NativeFunction0_TESFaction_unsigned_int_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_TESFaction_unsigned_int_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace ns_BSScript_NativeFunction0_TESFaction_unsigned_int_scalar_deleting_dtor

// @f4 0x1413ec4d0
namespace ns_BSScript_NativeFunction0_TESFaction_void_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_TESFaction_void_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace ns_BSScript_NativeFunction0_TESFaction_void_scalar_deleting_dtor

// @f4 0x1413ec530
namespace ns_BSScript_NativeFunction0_TESFaction_bool_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_TESFaction_bool_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace ns_BSScript_NativeFunction0_TESFaction_bool_scalar_deleting_dtor

// @f4 0x1413ec590
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_TESFaction_Actor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_dtor_TESFaction_Actor(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_TESFaction_Actor

// @f4 0x1413ec5f0
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_TESFaction {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct NativeFunction;
void BSScript_NF_util_NativeFunctionBase_dtor(NativeFunction* function);

struct NativeFunction
{
    NativeFunction* BSScript_NativeFunction1_scalar_deleting_dtor_TESFaction(uint32_t deletionFlags);
};

NativeFunction* NativeFunction::BSScript_NativeFunction1_scalar_deleting_dtor_TESFaction(uint32_t deletionFlags)
{
    BSScript_NF_util_NativeFunctionBase_dtor(this);
    if (deletionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_TESFaction

// @f4 0x1413ec650
namespace ns_BSScript_NativeFunction1_TESFaction_void_bool_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_TESFaction_void_bool_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace ns_BSScript_NativeFunction1_TESFaction_void_bool_scalar_deleting_dtor

// @f4 0x1413ec6b0
namespace ns_BSScript_NativeFunction1_TESFaction_bool_TESFaction_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_TESFaction_bool_TESFaction_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace ns_BSScript_NativeFunction1_TESFaction_bool_TESFaction_scalar_deleting_dtor

// @f4 0x1413ec710
namespace ns_BSScript_NativeFunction2_TESFaction_void_int_bool_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_TESFaction_void_int_bool_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace ns_BSScript_NativeFunction2_TESFaction_void_int_bool_scalar_deleting_dtor

// @f4 0x1413ec770
namespace ns_BSScript_NativeFunction2_TESFaction_void_bool_bool_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_TESFaction_void_bool_bool_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace ns_BSScript_NativeFunction2_TESFaction_void_bool_bool_scalar_deleting_dtor

// @f4 0x1413ec7d0
namespace ns_BSScript_NativeFunction2_TESFaction_bool_bool_bool_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_TESFaction_bool_bool_bool_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace ns_BSScript_NativeFunction2_TESFaction_bool_bool_bool_scalar_deleting_dtor

// @f4 0x1413ec830
namespace ns_BSScript_NativeFunction3_scalar_deleting_dtor_TESFaction {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction3_scalar_deleting_dtor_TESFaction(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace ns_BSScript_NativeFunction3_scalar_deleting_dtor_TESFaction

// @f4 0x1413ec890
namespace ns_BSScript_NativeLatentFunction2_scalar_deleting_dtor_TESFaction {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeLatentFunction2_scalar_deleting_dtor_TESFaction(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace ns_BSScript_NativeLatentFunction2_scalar_deleting_dtor_TESFaction

// @f4 0x1413ec8f0
namespace ns_GameScript_SendPlayerToJailFunctor_scalar_deleting_dtor {
struct RefCounted
{
    void** vtable;
    long   count;
};

struct ManagedObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    RefCounted* ref;
};

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void*, int*);
void MemoryManager_Deallocate(void*, void*, bool);
void GameScript_DelayFunctor_dtor(ManagedObject*);

ManagedObject* GameScript_SendPlayerToJailFunctor_scalar_deleting_dtor(ManagedObject* object, uint32_t flags)
{
    RefCounted* ref = object->ref;
    if (ref != nullptr)
    {
        if (_InterlockedDecrement(&ref->count) == 0)
            ((void (*)(RefCounted*, int))ref->vtable[0])(ref, 1);
    }

    GameScript_DelayFunctor_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }

    return object;
}
}   // namespace ns_GameScript_SendPlayerToJailFunctor_scalar_deleting_dtor

// @f4 0x1413ecb00
namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_TESFaction_0_BGSTESFactionBindings_2 {
union ScriptType
{
    uint64_t encoding;
    uint32_t tag;

    ScriptType() : encoding(0) { tag = 0; }
};

struct ScriptValue
{
    ScriptType type;
    uint64_t payload;

    ScriptValue() : type(), payload(0) {}
};

struct ScriptObject;
struct ScriptVm;

typedef void (*NativeCallback)(ScriptVm* vm, uint32_t stackId, ScriptObject* target);

extern ScriptValue BSScript_Variable_QNoneValue_noneVar;
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;

ScriptObject* BSScript_TypeTraits_TESFaction_ExtractFromVariable(const ScriptValue* receiver, ScriptVm* vm);
void atexit_BSScript_Variable_QNoneValue_noneVar_address();
int atexit_atonexit(void (*cleanup)());
void BSScript_Variable_Assign(ScriptValue* destination, const ScriptValue* source);
void BSScript_Variable_Cleanup(ScriptValue* value);

bool BSScript_NativeFunction0_StubHandler_CallStub_TESFaction_0_BGSTESFactionBindings_2(const ScriptValue* receiver, NativeCallback callback,
    ScriptVm* vm, uint32_t stackId, ScriptValue* result)
{
    bool invoked = true;
    ScriptObject* target = BSScript_TypeTraits_TESFaction_ExtractFromVariable(receiver, vm);
    if (target)
        callback(vm, stackId, target);
    else
        invoked = false;

    const uint32_t flags = BSScript_Variable_QNoneValue_local_static_guard;
    if (!(static_cast<uint8_t>(flags) & 1))
    {
        BSScript_Variable_QNoneValue_noneVar.type.encoding = 0;
        BSScript_Variable_QNoneValue_noneVar.type.tag = 0;
        BSScript_Variable_QNoneValue_noneVar.payload = 0;
        BSScript_Variable_QNoneValue_local_static_guard = flags | 1;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar_address);
    }

    ScriptValue temporary;
    BSScript_Variable_Assign(&temporary, &BSScript_Variable_QNoneValue_noneVar);
    std::swap(result->type.encoding, temporary.type.encoding);
    std::swap(temporary.payload, result->payload);
    BSScript_Variable_Cleanup(&temporary);
    return invoked;
}
}   // namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_TESFaction_0_BGSTESFactionBindings_2

// @f4 0x1413ecbe0
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_TESFaction_int_bool {
struct PapyrusVariable
{
    union
    {
        uint64_t rawType;
        uint32_t type;
    };
    uint64_t value;

    PapyrusVariable()
    {
        rawType = 0;
        type = 0;
        value = 0;
    }
};

extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern PapyrusVariable BSScript_Variable_QNoneValue_noneVar;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();
extern "C" int atexit_atonexit(void (*func)());
extern "C" void* BSScript_TypeTraits_TESFaction_ExtractFromVariable(void* stack, void* vm);
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction)(void* vm, uint32_t stackID, void* object, uint32_t first, bool second);

// src: reasoned name (unpacks the object, calls the native function pointer with 2 more arguments, then resets the result to none)
bool CallNativeFunction(void* stack, NativeFunction function, uint32_t first, bool second, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    bool succeeded = true;
    void* object = BSScript_TypeTraits_TESFaction_ExtractFromVariable(stack, vm);
    if (object)
        function(vm, stackID, object, first, second);
    else
        succeeded = false;
    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.rawType = 0;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        BSScript_Variable_QNoneValue_noneVar.value = 0;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    PapyrusVariable none;
    BSScript_Variable_Assign(&none, &BSScript_Variable_QNoneValue_noneVar);
    uint64_t swapped = result->rawType;
    result->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = result->value;
    result->value = swapped;
    BSScript_Variable_Cleanup(&none);
    return succeeded;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_TESFaction_int_bool

// @f4 0x1413ecce0
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_TESFaction_0 {
// Native function call for a method with no return value: resolves the bound object, calls the native callback
// with the machine, stack and object, and leaves the none value in the result.

struct ScriptVariable
{
	ScriptVariable() :
		rawType(0)
	{
		type = 0;
		value = 0;
	}

	void BSScript_Variable_Assign(const ScriptVariable& a_rhs);
	void BSScript_Variable_Cleanup();

	void Swap(ScriptVariable& a_rhs)
	{
		uint64_t oldType = rawType;
		rawType = a_rhs.rawType;
		a_rhs.rawType = oldType;
		uint64_t otherValue = a_rhs.value;
		a_rhs.value = value;
		value = otherValue;
	}

	union
	{
		uint64_t rawType;  // 00
		uint32_t type;
	};
	uint64_t value;  // 08
};

extern ScriptVariable BSScript_Variable_QNoneValue_noneVar;
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;

void atexit_BSScript_Variable_QNoneValue_noneVar();
int atexit_atonexit(void (*a_func)());

struct VirtualMachine;
struct BoundObject;

typedef void (*NativeCallback)(VirtualMachine* a_vm, uint32_t a_stackID, BoundObject* a_object,
	uint32_t a_extra);

struct NativeBinding
{
	BoundObject* BSScript_TypeTraits_TESFaction_ExtractFromVariable(VirtualMachine* a_vm);
	bool BSScript_NativeFunction1_StubHandler_CallStub_TESFaction_0(NativeCallback a_callback, uint32_t a_extra, VirtualMachine* a_vm,
		uint32_t a_stackID, ScriptVariable& a_result);

	uint64_t unk00;  // 00
};

bool NativeBinding::BSScript_NativeFunction1_StubHandler_CallStub_TESFaction_0(NativeCallback a_callback, uint32_t a_extra,
	VirtualMachine* a_vm, uint32_t a_stackID, ScriptVariable& a_result)
{
	bool succeeded = true;
	BoundObject* object = BSScript_TypeTraits_TESFaction_ExtractFromVariable(a_vm);
	if (object)
		a_callback(a_vm, a_stackID, object, a_extra);
	else
		succeeded = false;

	if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
		BSScript_Variable_QNoneValue_local_static_guard |= 1;
		new (&BSScript_Variable_QNoneValue_noneVar) ScriptVariable();
		atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
	}
	ScriptVariable none;
	none.BSScript_Variable_Assign(BSScript_Variable_QNoneValue_noneVar);
	a_result.Swap(none);
	none.BSScript_Variable_Cleanup();
	return succeeded;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_TESFaction_0

// @f4 0x1413ecdc0
namespace ns_BSScript_NativeFunction3_StubHandler_CallStub_TESFaction {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction3_StubHandler_CallStub_TESFaction: looks up the item for a context and hands it to a callback with a value and two flags; then the script
// result is reset to a copy of the empty value (a static built on first use). Returns false when no item is found.
// Variable and TypeInfo are private stand-ins after CommonLibF4 (BSScript.h); the item and its source are opaque.

class Item;
class ItemSource;

class TypeInfo
{
public:
    TypeInfo(uint32_t type) { data.rawType = type; }

    union D
    {
        D() : complexTypeInfo(0) {}

        uint32_t rawType;
        void* complexTypeInfo;
    } data;
};

class Variable;
void BSScript_Variable_Assign(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void BSScript_Variable_Cleanup(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : varType(0) { value.p = 0; }
    Variable(const Variable& source) : varType(0) { value.p = 0; BSScript_Variable_Assign(this, &source); }
    ~Variable() { BSScript_Variable_Cleanup(this); }

    void Swap(Variable& other)
    {
        TypeInfo type = varType;
        varType = other.varType;
        other.varType = type;
        void* p = value.p;
        value.p = other.value.p;
        other.value.p = p;
    }

    TypeInfo varType;
    union
    {
        void* p;
    } value;
};

extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;   // guard bit of the empty value
extern Variable BSScript_Variable_QNoneValue_noneVar;   // the empty value
void atexit_BSScript_Variable_QNoneValue_noneVar();            // its destructor, run at exit
int atexit_atonexit(void (*function)());   // atexit

static inline const Variable& EmptyVariable()
{
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0)
    {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        new (&BSScript_Variable_QNoneValue_noneVar) Variable;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    return BSScript_Variable_QNoneValue_noneVar;
}

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, void* extra, bool secondExtra, bool thirdExtra);

Item* BSScript_TypeTraits_TESFaction_ExtractFromVariable(ItemSource* source, void* context);

bool BSScript_NativeFunction3_StubHandler_CallStub_TESFaction(ItemSource* source, ItemCallback callback, void* extra, bool secondExtra, bool thirdExtra, void* context, uint32_t argument,
                   Variable* result)
{
    bool found = true;
    Item* item = BSScript_TypeTraits_TESFaction_ExtractFromVariable(source, context);
    if (item)
        callback(context, argument, item, extra, secondExtra, thirdExtra);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*result);
    return found;
}
}   // namespace ns_BSScript_NativeFunction3_StubHandler_CallStub_TESFaction

// @f4 0x1413eced0
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_TESFaction_bool_0_BGSTESFactionBindings {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction1_StubHandler_CallStub_BGSSoundCategorySnapshot: looks up the item for a context and hands it to a callback with one extra float; then the script
// result is reset to a copy of the empty value (a static built on first use). Returns false when no item is found.
// Variable and TypeInfo are private stand-ins after CommonLibF4 (BSScript.h); the item and its source are opaque.

class Item;
class ItemSource;

class TypeInfo
{
public:
    TypeInfo(uint32_t type) { data.rawType = type; }

    union D
    {
        D() : complexTypeInfo(0) {}

        uint32_t rawType;
        void* complexTypeInfo;
    } data;
};

class Variable;
void BSScript_Variable_Assign(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void BSScript_Variable_Cleanup(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : varType(0) { value.p = 0; }
    Variable(const Variable& source) : varType(0) { value.p = 0; BSScript_Variable_Assign(this, &source); }
    ~Variable() { BSScript_Variable_Cleanup(this); }

    void Swap(Variable& other)
    {
        TypeInfo type = varType;
        varType = other.varType;
        other.varType = type;
        void* p = value.p;
        value.p = other.value.p;
        other.value.p = p;
    }

    TypeInfo varType;
    union
    {
        void* p;
    } value;
};

extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;   // guard bit of the empty value
extern Variable BSScript_Variable_QNoneValue_noneVar;   // the empty value
void atexit_BSScript_Variable_QNoneValue_noneVar();            // its destructor, run at exit
int atexit_atonexit(void (*function)());   // atexit

static inline const Variable& EmptyVariable()
{
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0)
    {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        new (&BSScript_Variable_QNoneValue_noneVar) Variable;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    return BSScript_Variable_QNoneValue_noneVar;
}

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, bool extra);

Item* BSScript_TypeTraits_TESFaction_ExtractFromVariable(ItemSource* source, void* context);

bool BSScript_NativeFunction1_StubHandler_CallStub_TESFaction_bool_0_BGSTESFactionBindings(ItemSource* source, ItemCallback callback, bool extra, void* context, uint32_t argument,
                   Variable* result)
{
    bool found = true;
    Item* item = BSScript_TypeTraits_TESFaction_ExtractFromVariable(source, context);
    if (item)
        callback(context, argument, item, extra);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*result);
    return found;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_TESFaction_bool_0_BGSTESFactionBindings

// @f4 0x1413ecfb0
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_TESFaction_bool_0_BGSTESFactionBindings {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction2_StubHandler_CallStub_TESFaction_bool_0_BGSTESFactionBindings: looks up the item for a context and hands it to a callback with two extra flags; then the script
// result is reset to a copy of the empty value (a static built on first use). Returns false when no item is found.
// Variable and TypeInfo are private stand-ins after CommonLibF4 (BSScript.h); the item and its source are opaque.

class Item;
class ItemSource;

class TypeInfo
{
public:
    TypeInfo(uint32_t type) { data.rawType = type; }

    union D
    {
        D() : complexTypeInfo(0) {}

        uint32_t rawType;
        void* complexTypeInfo;
    } data;
};

class Variable;
void BSScript_Variable_Assign(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void BSScript_Variable_Cleanup(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : varType(0) { value.p = 0; }
    Variable(const Variable& source) : varType(0) { value.p = 0; BSScript_Variable_Assign(this, &source); }
    ~Variable() { BSScript_Variable_Cleanup(this); }

    void Swap(Variable& other)
    {
        TypeInfo type = varType;
        varType = other.varType;
        other.varType = type;
        void* p = value.p;
        value.p = other.value.p;
        other.value.p = p;
    }

    TypeInfo varType;
    union
    {
        void* p;
    } value;
};

extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;   // guard bit of the empty value
extern Variable BSScript_Variable_QNoneValue_noneVar;   // the empty value
void atexit_BSScript_Variable_QNoneValue_noneVar();            // its destructor, run at exit
int atexit_atonexit(void (*function)());   // atexit

static inline const Variable& EmptyVariable()
{
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0)
    {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        new (&BSScript_Variable_QNoneValue_noneVar) Variable;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    return BSScript_Variable_QNoneValue_noneVar;
}

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, bool extra, bool secondExtra);

Item* BSScript_TypeTraits_TESFaction_ExtractFromVariable(ItemSource* source, void* context);

bool BSScript_NativeFunction2_StubHandler_CallStub_TESFaction_bool_0_BGSTESFactionBindings(ItemSource* source, ItemCallback callback, bool extra, bool secondExtra, void* context, uint32_t argument,
                   Variable* result)
{
    bool found = true;
    Item* item = BSScript_TypeTraits_TESFaction_ExtractFromVariable(source, context);
    if (item)
        callback(context, argument, item, extra, secondExtra);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*result);
    return found;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_TESFaction_bool_0_BGSTESFactionBindings

// @f4 0x1413ed0b0
namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_TESFaction_bool {
// src: RTTI
class Actor;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// The script virtual machine's interface as the native stubs see it; only passed on here.
struct IVirtualMachine_14139e0e0;

// The script variable as the unit's object lookup takes it; only passed on by reference here.
struct Variable_14139e0e0;

namespace BSScript
{
	namespace Internal
	{
		class VirtualMachine;
	}
}

// A script variable's type word: a raw type code in the low half.
struct TypeInfo_1413ed0b0
{
	TypeInfo_1413ed0b0() {}
	explicit TypeInfo_1413ed0b0(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t BSScript_TypeInfo_GetRawType() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_1413ed0b0
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_1413ed0b0(int abValue)
	{
		uiValue = 0;
		VarType = TypeInfo_1413ed0b0(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_1413ed0b0() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (VarType.BSScript_TypeInfo_GetRawType() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_1413ed0b0& operator=(Variable_1413ed0b0&& arOther)
	{
		std::swap(arOther.VarType, VarType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	// src: PC_PDB_2019 BSScript::Variable
	TypeInfo_1413ed0b0 VarType;  // 00
	// src: PC_PDB_2019 BSScript::Variable
	uint64_t uiValue;            // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* BSScript_TypeTraits_TESFaction_ExtractFromVariable(const Variable_14139e0e0& arVariable, IVirtualMachine_14139e0e0& arVM);

// The native call stub for a no-argument script function on an actor that returns a boolean.
// Resolves the bound object, calls the native stub on it and stores the boolean result in arRetValue.
// Returns false when the object cannot be resolved.
bool BSScript_NativeFunction0_StubHandler_CallStub_TESFaction_bool(Variable_14139e0e0& arSelf, bool (*apStub)(IVirtualMachine_14139e0e0*, unsigned int, Actor*),
	BSScript::Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable_1413ed0b0& arRetValue)
{
	Actor* pSelf = BSScript_TypeTraits_TESFaction_ExtractFromVariable(arSelf, *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_1413ed0b0 kResult(apStub(reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM), auiStackID, pSelf));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_TESFaction_bool

// @f4 0x1413ed170
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_TESFaction_bool_0_BGSTESFactionBindings_2 {
// The object the native function is bound to.
struct Self_1413ed170;
// The native function's one argument; only passed on by reference here.
struct Param_1413ed170;
// The virtual machine as the native stubs see it; only passed on here.
struct IVirtualMachine_1413ed170;
struct VirtualMachine_1413ed170;

// src: RTTI
class Actor;
struct Variable_14139e0e0;
struct IVirtualMachine_14139e0e0;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// A script variable's type word: a raw type code in the low half.
struct TypeInfo_1413ed170
{
	TypeInfo_1413ed170() {}
	explicit TypeInfo_1413ed170(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t BSScript_TypeInfo_GetRawType() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_1413ed170
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_1413ed170(int abValue)
	{
		uiValue = 0;
		kType = TypeInfo_1413ed170(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_1413ed170() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (kType.BSScript_TypeInfo_GetRawType() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_1413ed170& operator=(Variable_1413ed170&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_1413ed170 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* BSScript_TypeTraits_TESFaction_ExtractFromVariable(const Variable_14139e0e0& apVariable, IVirtualMachine_14139e0e0& apVM);

// Resolves the bound object, calls the native stub on it with the one argument and stores the boolean
// result in arRetValue. Returns false when the object cannot be resolved.
bool BSScript_NativeFunction1_StubHandler_CallStub_TESFaction_bool_0_BGSTESFactionBindings_2(Variable_1413ed170& arSelf,
	bool (*apStub)(IVirtualMachine_1413ed170*, unsigned int, Self_1413ed170*, const Param_1413ed170&), const Param_1413ed170& p1,
	VirtualMachine_1413ed170* apVM, unsigned int auiStackID, Variable_1413ed170& arRetValue)
{
	Self_1413ed170* pSelf = reinterpret_cast<Self_1413ed170*>(BSScript_TypeTraits_TESFaction_ExtractFromVariable(*reinterpret_cast<const Variable_14139e0e0*>(&arSelf), *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM)));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_1413ed170 kResult(apStub(reinterpret_cast<IVirtualMachine_1413ed170*>(apVM), auiStackID, pSelf, p1));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_TESFaction_bool_0_BGSTESFactionBindings_2

// @f4 0x1413ed320
namespace ns_GameScript_ConcreteDelayFunctorFactory_Create_SendPlayerToJailFunctor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
// MemoryManager::UpdateInitState (protected static in the game)
void MemoryManager_UpdateInitState(MemoryManager* apManager, unsigned int* apInitState);

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T> static void Acquire(T* apObject) { _InterlockedIncrement(&apObject->iRefCount); }
    template <class T> static void Release(T* apObject)
    {
        if (_InterlockedDecrement(&apObject->iRefCount) == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject = 0) : pObject(apObject) { if (pObject) RefManager::Acquire(pObject); }
    ~BSTSmartPointer() { if (pObject) RefManager::Release(pObject); }
    BSTSmartPointer& operator=(T* apObject)
    {
        BSTSmartPointer kTemp(apObject);
        if (pObject != kTemp.pObject)
        {
            T* pOld = pObject;
            pObject = kTemp.pObject;
            kTemp.pObject = pOld;
        }
        return *this;
    }
    T* pObject;
};

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : iRefCount(0) {}
    long iRefCount;
};

// A reference handle; its default constructor clears it.
struct ObjectRefHandle
{
    ObjectRefHandle() : uiHandle(0) {}
    unsigned int uiHandle;
};

namespace BSScript { class Variable; }

namespace GameScript
{
class DelayFunctor : public BSIntrusiveRefCounted
{
public:
    DelayFunctor() : uiStackID(0) {}
    virtual ~DelayFunctor();
    virtual void Run(BSScript::Variable& arResult) = 0;
    void* operator new(size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory) { GetMemoryManager().Deallocate(apMemory, false); }
    unsigned int uiStackID;
};

class DelayFunctorFactory
{
public:
    virtual ~DelayFunctorFactory();
    virtual void Create(BSTSmartPointer<DelayFunctor>& apNewObj) const = 0;
};

template <class T, unsigned int ID>
class ConcreteDelayFunctorFactory : public DelayFunctorFactory
{
public:
    virtual void Create(BSTSmartPointer<DelayFunctor>& apNewObj) const;
};

template <class T, unsigned int ID>
void ConcreteDelayFunctorFactory<T, ID>::Create(BSTSmartPointer<DelayFunctor>& apNewObj) const
{
    apNewObj = new T();
}

// A pointer member whose default constructor clears it.
struct ObjectPointer
{
    ObjectPointer() : pObject(0) {}
    void* pObject;
};

namespace
{
class SendPlayerToJailFunctor : public DelayFunctor
{
public:
    SendPlayerToJailFunctor() : uiUnk10(0), bUnk14(false) {}
    virtual ~SendPlayerToJailFunctor();
    virtual void Run(BSScript::Variable& arResult);
    unsigned int uiUnk10;
    bool bUnk14;
    ObjectPointer kUnk18;
};
}

// src: PC_PDB_2019 0x1413ed320
template class ConcreteDelayFunctorFactory<SendPlayerToJailFunctor, 18>;
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_Create_SendPlayerToJailFunctor

// @f4 0x1413ed3c0
namespace ns_GameScript_ConcreteDelayFunctorFactory_GetFunctorType_SendPlayerToJailFunctor {
namespace GameScript {
namespace {
class SendPlayerToJailFunctor;
}

template <class Functor, uint32_t TypeID>
class ConcreteDelayFunctorFactory;

const uint32_t kSendPlayerToJailFunctorTypeID = 18;

// src: RTTI identifies the functor and its type ID in the factory specialization.
uint32_t GetFunctorTypeID(const ConcreteDelayFunctorFactory<SendPlayerToJailFunctor, kSendPlayerToJailFunctorTypeID>*)
{
    return kSendPlayerToJailFunctorTypeID;
}
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_GetFunctorType_SendPlayerToJailFunctor

// @f4 0x1413ed3d0
namespace ns_GameScript_SendPlayerToJailFunctor_GetType {
namespace GameScript {
namespace {
class SendPlayerToJailFunctor;
}

// src: RTTI identifies the functor and the matching ID in its factory specialization.
uint32_t GetFunctorTypeID(const SendPlayerToJailFunctor*)
{
    return 18;
}
}
}   // namespace ns_GameScript_SendPlayerToJailFunctor_GetType

// @f4 0x1413ed3e0
namespace ns_BSScript_NativeFunction0_TESFaction_unsigned_int_HasStub {
class TESFile {
public:
    bool BSScript_NativeFunction0_TESFaction_unsigned_int_HasStub();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::BSScript_NativeFunction0_TESFaction_unsigned_int_HasStub()
{
    return handle != 0;
}
}   // namespace ns_BSScript_NativeFunction0_TESFaction_unsigned_int_HasStub

// @f4 0x1413ed3f0
namespace ns_BSScript_NativeFunction0_TESFaction_void_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_TESFaction_void_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction0_TESFaction_void_HasStub

// @f4 0x1413ed400
namespace ns_BSScript_NativeFunction0_TESFaction_bool_HasStub {
class TESFile {
public:
    bool BSScript_NativeFunction0_TESFaction_bool_HasStub();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::BSScript_NativeFunction0_TESFaction_bool_HasStub()
{
    return handle != 0;
}
}   // namespace ns_BSScript_NativeFunction0_TESFaction_bool_HasStub

// @f4 0x1413ed410
namespace ns_BSScript_NativeFunction1_TESFaction_unsigned_int_Actor_HasStub {
class TESFile {
public:
    bool BSScript_NativeFunction1_TESFaction_unsigned_int_Actor_HasStub();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::BSScript_NativeFunction1_TESFaction_unsigned_int_Actor_HasStub()
{
    return handle != 0;
}
}   // namespace ns_BSScript_NativeFunction1_TESFaction_unsigned_int_Actor_HasStub

// @f4 0x1413ed420
namespace ns_BSScript_NativeFunction1_TESFaction_void_unsigned_int_HasStub {
class TESFile {
public:
    bool BSScript_NativeFunction1_TESFaction_void_unsigned_int_HasStub();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::BSScript_NativeFunction1_TESFaction_void_unsigned_int_HasStub()
{
    return handle != 0;
}
}   // namespace ns_BSScript_NativeFunction1_TESFaction_void_unsigned_int_HasStub

// @f4 0x1413ed430
namespace ns_BSScript_NativeFunction1_TESFaction_void_bool_HasStub {
class TESFile {
public:
    bool BSScript_NativeFunction1_TESFaction_void_bool_HasStub();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::BSScript_NativeFunction1_TESFaction_void_bool_HasStub()
{
    return handle != 0;
}
}   // namespace ns_BSScript_NativeFunction1_TESFaction_void_bool_HasStub

// @f4 0x1413ed440
namespace ns_BSScript_NativeFunction1_TESFaction_bool_TESFaction_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_TESFaction_bool_TESFaction_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_TESFaction_bool_TESFaction_HasStub

// @f4 0x1413ed450
namespace ns_BSScript_NativeFunction2_TESFaction_void_int_bool_HasStub {
class TESFile {
public:
    bool BSScript_NativeFunction2_TESFaction_void_int_bool_HasStub();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::BSScript_NativeFunction2_TESFaction_void_int_bool_HasStub()
{
    return handle != 0;
}
}   // namespace ns_BSScript_NativeFunction2_TESFaction_void_int_bool_HasStub

// @f4 0x1413ed460
namespace ns_BSScript_NativeFunction2_TESFaction_void_bool_bool_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_TESFaction_void_bool_bool_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_TESFaction_void_bool_bool_HasStub

// @f4 0x1413ed470
namespace ns_BSScript_NativeFunction2_TESFaction_bool_bool_bool_HasStub {
class TESFile {
public:
    bool BSScript_NativeFunction2_TESFaction_bool_bool_bool_HasStub();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::BSScript_NativeFunction2_TESFaction_bool_bool_bool_HasStub()
{
    return handle != 0;
}
}   // namespace ns_BSScript_NativeFunction2_TESFaction_bool_bool_bool_HasStub

// @f4 0x1413ed480
namespace ns_BSScript_NativeFunction3_TESFaction_void_TESFaction_bool_bool_HasStub {
class TESFile {
public:
    bool BSScript_NativeFunction3_TESFaction_void_TESFaction_bool_bool_HasStub();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::BSScript_NativeFunction3_TESFaction_void_TESFaction_bool_bool_HasStub()
{
    return handle != 0;
}
}   // namespace ns_BSScript_NativeFunction3_TESFaction_void_TESFaction_bool_bool_HasStub

// @f4 0x1413ed490
namespace ns_GameScript_SendPlayerToJailFunctor_IsLatent {
// Always true (a trivial override).
bool GameScript_SendPlayerToJailFunctor_IsLatent()
{
    return true;
}
}   // namespace ns_GameScript_SendPlayerToJailFunctor_IsLatent

// @f4 0x1413ed4a0
namespace ns_BSScript_SelfTraits_TESFaction_IsValid {
class NiObject {
public:
    bool BSScript_SelfTraits_TESFaction_IsValid();

    void* vtable;
};

bool NiObject::BSScript_SelfTraits_TESFaction_IsValid()
{
    return vtable != 0;
}
}   // namespace ns_BSScript_SelfTraits_TESFaction_IsValid

// @f4 0x1413ed4b0
namespace ns_BSScript_NativeFunction0_TESFaction_unsigned_int_MarshallAndDispatch {
class TESFaction;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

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
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool BSScript_NativeFunction0_StubHandler_CallStub_TESFaction_0_BGSTESFactionBindings(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESFaction, unsigned int>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    return BSScript_NativeFunction0_StubHandler_CallStub_TESFaction_0_BGSTESFactionBindings(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<TESFaction, unsigned int>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_TESFaction_unsigned_int_MarshallAndDispatch

// @f4 0x1413ed510
namespace ns_BSScript_NativeFunction0_TESFaction_void_MarshallAndDispatch {
class TESFaction;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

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
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool BSScript_NativeFunction0_StubHandler_CallStub_TESFaction_0_BGSTESFactionBindings_2(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESFaction, void>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    return BSScript_NativeFunction0_StubHandler_CallStub_TESFaction_0_BGSTESFactionBindings_2(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<TESFaction, void>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_TESFaction_void_MarshallAndDispatch

// @f4 0x1413ed570
namespace ns_BSScript_NativeFunction0_TESFaction_bool_MarshallAndDispatch {
struct ScriptStackFrameArgs
{
    void* first;
};

struct ScriptNativeCall
{
    char pad00[0x50];
    void* callback;

    bool Run(void* vm, void* stack, uint32_t stackId, void* policy, ScriptStackFrameArgs* args);
};

void BSScript_Stack_GetPageForFrame(void* first, ScriptStackFrameArgs* args);
bool BSScript_NativeFunction0_StubHandler_CallStub_TESFaction_bool(void* vm, void* callback, void* stack, uint32_t stackId, void* policy);

// src: reasoned name (prepares the argument frame, then forwards to the callback dispatcher)
bool ScriptNativeCall::Run(void* vm, void* stack, uint32_t stackId, void* policy, ScriptStackFrameArgs* args)
{
    BSScript_Stack_GetPageForFrame(args->first, args);
    return BSScript_NativeFunction0_StubHandler_CallStub_TESFaction_bool(vm, callback, stack, stackId, policy);
}
}   // namespace ns_BSScript_NativeFunction0_TESFaction_bool_MarshallAndDispatch

// @f4 0x1413ed5d0
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_TESFaction_Actor {
class Actor;
class TESFaction;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with one argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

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
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
Actor* BSScript_TypeTraits_Actor_ExtractFromVariable(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction1_StubHandler_CallStub_TESFaction_Actor(BSScript::Variable& baseValue, BSScript::NativeFunction1<TESFaction, unsigned int, Actor*>::Callback callback, Actor* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? BSScript_TypeTraits_Actor_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page), vm) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_TESFaction_Actor(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<TESFaction, unsigned int, Actor*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_TESFaction_Actor

// @f4 0x1413ed670
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_TESFaction {
class TESFaction;

namespace BSScript {

class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
int32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* var);
bool BSScript_NativeFunction1_StubHandler_CallStub_TESFaction_0(BSScript::Variable& baseValue, void* callback, unsigned int arg1, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline uint32_t UnpackUInt(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == 3 ? (v->value.i < 0 ? 0 : v->value.i) : 0;
}

namespace BSScript {

template <class Base, class R, class A1>
class NativeFunction1 {
public:
    virtual ~NativeFunction1() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction1<TESFaction, void, unsigned int>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    uint32_t arg1 = 0 < frame.size ? UnpackUInt(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page)) : 0u;
    return BSScript_NativeFunction1_StubHandler_CallStub_TESFaction_0(baseValue, callback, arg1, vm, stackID, result);
}
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_TESFaction

// @f4 0x1413ed720
namespace ns_BSScript_NativeFunction1_TESFaction_void_bool_MarshallAndDispatch {
class TESFaction;

namespace BSScript {

// A script value: its raw type, then the value.  src: modding community (CommonLibF4 BSScript::Variable layout)
class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        uint64_t raw;
    } value;
};

class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 1 argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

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
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
uint32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* variable);

inline bool UnpackBool(BSScript::Variable* variable)
{
    return BSScript_TypeInfo_GetRawType(variable) == 5 ? variable->value.raw != 0 : false;
}

bool BSScript_NativeFunction1_StubHandler_CallStub_TESFaction_bool_0_BGSTESFactionBindings(BSScript::Variable& baseValue, BSScript::NativeFunction1<TESFaction, void, bool>::Callback callback, bool arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the arguments from the caller's stack frame and calls the native function with them.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? UnpackBool(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page)) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_TESFaction_bool_0_BGSTESFactionBindings(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<TESFaction, void, bool>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_TESFaction_void_bool_MarshallAndDispatch

// @f4 0x1413ed7d0
namespace ns_BSScript_NativeFunction1_TESFaction_bool_TESFaction_MarshallAndDispatch {
class TESFaction;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with one argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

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
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
TESFaction* BSScript_TypeTraits_TESFaction_ExtractFromVariable(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction1_StubHandler_CallStub_TESFaction_bool_0_BGSTESFactionBindings_2(BSScript::Variable& baseValue, BSScript::NativeFunction1<TESFaction, bool, TESFaction*>::Callback callback, TESFaction* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? BSScript_TypeTraits_TESFaction_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page), vm) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_TESFaction_bool_0_BGSTESFactionBindings_2(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<TESFaction, bool, TESFaction*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_TESFaction_bool_TESFaction_MarshallAndDispatch

// @f4 0x1413ed870
namespace ns_BSScript_NativeFunction2_TESFaction_void_int_bool_MarshallAndDispatch {
class TESFaction;

namespace BSScript {

class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
int32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* var);
bool BSScript_NativeFunction2_StubHandler_CallStub_TESFaction_int_bool(BSScript::Variable& baseValue, void* callback, int arg1, bool arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline bool UnpackBool(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == 5 ? (v->value.raw != 0) : false;
}

static inline int32_t UnpackInt(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == 3 ? v->value.i : 0;
}

namespace BSScript {

template <class Base, class R, class A1, class A2>
class NativeFunction2 {
public:
    virtual ~NativeFunction2() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction2<TESFaction, void, int, bool>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    int32_t arg1 = 0 < frame.size ? UnpackInt(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page)) : 0;
    bool arg2 = 1 < frame.size ? UnpackBool(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 1, page)) : false;
    return BSScript_NativeFunction2_StubHandler_CallStub_TESFaction_int_bool(baseValue, callback, arg1, arg2, vm, stackID, result);
}
}   // namespace ns_BSScript_NativeFunction2_TESFaction_void_int_bool_MarshallAndDispatch

// @f4 0x1413ed960
namespace ns_BSScript_NativeFunction2_TESFaction_void_bool_bool_MarshallAndDispatch {
class TESFaction;

namespace BSScript {

class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
int32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* var);
bool BSScript_NativeFunction2_StubHandler_CallStub_TESFaction_bool_0_BGSTESFactionBindings(BSScript::Variable& baseValue, void* callback, bool arg1, bool arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline bool UnpackBool(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == 5 ? (v->value.raw != 0) : false;
}

namespace BSScript {

template <class Base, class R, class A1, class A2>
class NativeFunction2 {
public:
    virtual ~NativeFunction2() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction2<TESFaction, void, bool, bool>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    bool arg1 = 0 < frame.size ? UnpackBool(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page)) : false;
    bool arg2 = 1 < frame.size ? UnpackBool(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 1, page)) : false;
    return BSScript_NativeFunction2_StubHandler_CallStub_TESFaction_bool_0_BGSTESFactionBindings(baseValue, callback, arg1, arg2, vm, stackID, result);
}
}   // namespace ns_BSScript_NativeFunction2_TESFaction_void_bool_bool_MarshallAndDispatch

// @f4 0x1413eda60
namespace ns_BSScript_NativeFunction2_TESFaction_bool_bool_bool_MarshallAndDispatch {
class TESFaction;

namespace BSScript {

class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
int32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* var);
bool BSScript_NativeFunction2_StubHandler_CallStub_TESFaction_bool_0_BGSTESFactionBindings_2(BSScript::Variable& baseValue, void* callback, bool arg1, bool arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline bool UnpackBool(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == 5 ? (v->value.raw != 0) : false;
}

namespace BSScript {

template <class Base, class R, class A1, class A2>
class NativeFunction2 {
public:
    virtual ~NativeFunction2() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction2<TESFaction, bool, bool, bool>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    bool arg1 = 0 < frame.size ? UnpackBool(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page)) : false;
    bool arg2 = 1 < frame.size ? UnpackBool(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 1, page)) : false;
    return BSScript_NativeFunction2_StubHandler_CallStub_TESFaction_bool_0_BGSTESFactionBindings_2(baseValue, callback, arg1, arg2, vm, stackID, result);
}
}   // namespace ns_BSScript_NativeFunction2_TESFaction_bool_bool_bool_MarshallAndDispatch

// @f4 0x1413edb60
namespace ns_BSScript_NativeFunction3_MarshallAndDispatch_TESFaction {
class TESFaction;

namespace BSScript {

class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
int32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* var);
TESFaction* BSScript_TypeTraits_TESFaction_ExtractFromVariable(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction3_StubHandler_CallStub_TESFaction(BSScript::Variable& baseValue, void* callback, TESFaction* arg1, bool arg2, bool arg3, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline bool UnpackBool(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == 5 ? (v->value.raw != 0) : false;
}

namespace BSScript {

template <class Base, class R, class A1, class A2, class A3>
class NativeFunction3 {
public:
    virtual ~NativeFunction3() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction3<TESFaction, void, TESFaction*, bool, bool>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    TESFaction* arg1 = 0 < frame.size ? BSScript_TypeTraits_TESFaction_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page), vm) : nullptr;
    bool arg2 = 1 < frame.size ? UnpackBool(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 1, page)) : false;
    bool arg3 = 2 < frame.size ? UnpackBool(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 2, page)) : false;
    return BSScript_NativeFunction3_StubHandler_CallStub_TESFaction(baseValue, callback, arg1, arg2, arg3, vm, stackID, result);
}
}   // namespace ns_BSScript_NativeFunction3_MarshallAndDispatch_TESFaction

// @f4 0x142ada480
namespace ns_init_DEG_15_BGSTESFactionBindings {
extern float DEG_1_BGSTESFactionBindings;
extern float real_41700000;
extern float DEG_15_BGSTESFactionBindings;
// src: reasoned name; initializes a scaled floating-point setting.
void InitializeScaledFloatSetting()
{
    DEG_15_BGSTESFactionBindings = real_41700000 * DEG_1_BGSTESFactionBindings;
}
}   // namespace ns_init_DEG_15_BGSTESFactionBindings

// @f4 0x142ada4a0
namespace ns_init_DEG_1_BGSTESFactionBindings {
extern float DEG_TO_RAD_BGSTESFactionBindings;
extern float DEG_1_BGSTESFactionBindings;

void init_DEG_1_BGSTESFactionBindings()
{
    DEG_1_BGSTESFactionBindings = DEG_TO_RAD_BGSTESFactionBindings;
}
}   // namespace ns_init_DEG_1_BGSTESFactionBindings

// @f4 0x142ada4c0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSTESFactionBindings {
extern unsigned char EmptyIdentifierSC_BGSTESFactionBindings[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSTESFactionBindings()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSTESFactionBindings, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSTESFactionBindings

// @f4 0x142ada4d0
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSTESFactionBindings {
extern float fHk2BSScaleSC_BGSTESFactionBindings;
extern float fBS2HkScaleSC_BGSTESFactionBindings;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSTESFactionBindings()
{
    fBS2HkScaleSC_BGSTESFactionBindings = 1.0f / fHk2BSScaleSC_BGSTESFactionBindings;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSTESFactionBindings

// @f4 0x142ada4f0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSTESFactionBindings {
extern float DEG_15_BGSTESFactionBindings;
extern float fMaxAngleToConsiderForwardC_BGSTESFactionBindings;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSTESFactionBindings()
{
    fMaxAngleToConsiderForwardC_BGSTESFactionBindings = DEG_15_BGSTESFactionBindings;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSTESFactionBindings

// @f4 0x142ada510
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSTESFactionBindings {
extern float DEG_15_BGSTESFactionBindings;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSTESFactionBindings;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSTESFactionBindings()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSTESFactionBindings = DEG_15_BGSTESFactionBindings;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSTESFactionBindings

// @f4 0x142ada530
namespace ns_init_Movement_Constants_fSmallAngleS_BGSTESFactionBindings {
extern float DEG_1_BGSTESFactionBindings;
extern float fSmallAngleS_BGSTESFactionBindings;

void init_Movement_Constants_fSmallAngleS_BGSTESFactionBindings()
{
    fSmallAngleS_BGSTESFactionBindings = DEG_1_BGSTESFactionBindings;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSTESFactionBindings

// @f4 0x142ada550
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSTESFactionBindings {
extern float DEG_1_BGSTESFactionBindings;
extern float fSmallAngleSpeedS_BGSTESFactionBindings;

void init_Movement_Constants_fSmallAngleSpeedS_BGSTESFactionBindings()
{
    fSmallAngleSpeedS_BGSTESFactionBindings = DEG_1_BGSTESFactionBindings;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSTESFactionBindings

// @f4 0x142ada570
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESFactionBindings {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSTESFactionBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESFactionBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSTESFactionBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSTESFactionBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSTESFactionBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESFactionBindings

// @f4 0x142ada5a0
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSTESFactionBindings {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSTESFactionBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESFactionBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSTESFactionBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSTESFactionBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSTESFactionBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSTESFactionBindings

// @f4 0x142ada5d0
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSTESFactionBindings {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSTESFactionBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sSelfVarNameC_BGSTESFactionBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSTESFactionBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSTESFactionBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSTESFactionBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSTESFactionBindings

// @f4 0x142ada600
namespace ns_init_GameScript_sSendPlayerToJailFunctorFactory {
extern unsigned char sSendPlayerToJailFunctorFactory[];
void GameScript_DelayFunctorFactory_RegisterFactory(int, void*);
void atexit_atonexit(void (*)());
void atexit_GameScript_sSendPlayerToJailFunctorFactory();

void init_GameScript_sSendPlayerToJailFunctorFactory()
{
    GameScript_DelayFunctorFactory_RegisterFactory(0x12, sSendPlayerToJailFunctorFactory);
    atexit_atonexit(atexit_GameScript_sSendPlayerToJailFunctorFactory);
}
}   // namespace ns_init_GameScript_sSendPlayerToJailFunctorFactory

// @f4 0x142ada630
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSTESFactionBindings {
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSTESFactionBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sStateVarNameC_BGSTESFactionBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSTESFactionBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSTESFactionBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSTESFactionBindings);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSTESFactionBindings

// @f4 0x142ada660
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESFactionBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSTESFactionBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESFactionBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESFactionBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSTESFactionBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESFactionBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESFactionBindings

// @f4 0x142ada690
namespace ns_init_ScriptShared_sUserFlagConditional_BGSTESFactionBindings {
class BSFixedString;
extern BSFixedString sUserFlagConditional_BGSTESFactionBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_ScriptShared_sUserFlagConditional_BGSTESFactionBindings();
int atexit_atonexit(void (*cleanup)());

void init_ScriptShared_sUserFlagConditional_BGSTESFactionBindings()
{
    BSFixedString_ctor_char(&sUserFlagConditional_BGSTESFactionBindings, "conditional");
    atexit_atonexit(atexit_ScriptShared_sUserFlagConditional_BGSTESFactionBindings);
}
}   // namespace ns_init_ScriptShared_sUserFlagConditional_BGSTESFactionBindings

// @f4 0x142ada6c0
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSTESFactionBindings {
extern float fBS2HkScaleSC_BGSTESFactionBindings;
extern float vBS2HkScaleSC_BGSTESFactionBindings;
extern float vBS2HkScaleSC_m128_f32_1_BGSTESFactionBindings;
extern float vBS2HkScaleSC_m128_f32_2_BGSTESFactionBindings;

void init_bhkConvert_vBS2HkScaleSC_BGSTESFactionBindings()
{
	vBS2HkScaleSC_BGSTESFactionBindings = fBS2HkScaleSC_BGSTESFactionBindings;
	vBS2HkScaleSC_m128_f32_1_BGSTESFactionBindings = fBS2HkScaleSC_BGSTESFactionBindings;
	vBS2HkScaleSC_m128_f32_2_BGSTESFactionBindings = fBS2HkScaleSC_BGSTESFactionBindings;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSTESFactionBindings

// @f4 0x142ada6f0
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSTESFactionBindings {
extern float fHk2BSScaleSC_BGSTESFactionBindings;
extern float vHk2BSScaleSC_BGSTESFactionBindings;
extern float vHk2BSScaleSC_m128_f32_1_BGSTESFactionBindings;
extern float vHk2BSScaleSC_m128_f32_2_BGSTESFactionBindings;

void init_bhkConvert_vHk2BSScaleSC_BGSTESFactionBindings()
{
	vHk2BSScaleSC_BGSTESFactionBindings = fHk2BSScaleSC_BGSTESFactionBindings;
	vHk2BSScaleSC_m128_f32_1_BGSTESFactionBindings = fHk2BSScaleSC_BGSTESFactionBindings;
	vHk2BSScaleSC_m128_f32_2_BGSTESFactionBindings = fHk2BSScaleSC_BGSTESFactionBindings;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSTESFactionBindings

// @f4 0x142bf9ea0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSTESFactionBindings {
namespace {

// A locked object whose release callback lives in its vtable's second slot.
struct SlotObject {
    void* vtable;
    volatile long useCount;
    uint32_t reserved;
};

// A table slot holding a pointer to the locked object.
struct Slot {
    SlotObject* object;
    uint64_t reserved;
};

// Slots are laid out backwards from this one-past-the-end address.
extern Slot BSTSingletonSDMBase_pinstanceS_Pathing[1];

} // namespace

// Walks the slot table and releases every outstanding lock; when a slot's
// count reaches zero, its release callback runs.  // src: reasoned name
void ReleaseSlotLocks()
{
    int index = 0x1fffff;
    Slot* cursor = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; index >= 0; --index) {
        Slot* slot = cursor - 1;
        SlotObject* object = slot->object;
        cursor = slot;
        if (!object) {
            continue;
        }
        long previous = _InterlockedExchangeAdd(&object->useCount, -1);
        if (((previous - 1) & 0x3ff) == 0) {
            void** vtable = static_cast<void**>(object->vtable);
            reinterpret_cast<void (__fastcall *)(SlotObject*)>(vtable[1])(object);
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSTESFactionBindings

// @f4 0x142bf9f40
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSTESFactionBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSTESFactionBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESFactionBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSTESFactionBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSTESFactionBindings

// @f4 0x142bf9f50
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSTESFactionBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSTESFactionBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESFactionBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSTESFactionBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSTESFactionBindings

// @f4 0x142bf9f60
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSTESFactionBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSTESFactionBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSTESFactionBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSTESFactionBindings); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSTESFactionBindings

// @f4 0x142bf9f70
namespace ns_atexit_GameScript_sSendPlayerToJailFunctorFactory {
struct DelayFunctorFactory
{
    const void* vtable;
};

extern DelayFunctorFactory sSendPlayerToJailFunctorFactory;
extern const char GameScript_ConcreteDelayFunctorFactory_vftable_SendPlayerToJailFunctor;
void GameScript_DelayFunctorFactory_UnregisterFactory(int32_t functorType);
void GameScript_DelayFunctorFactory_dtor(DelayFunctorFactory* factory);

void atexit_GameScript_sSendPlayerToJailFunctorFactory()
{
    const int32_t sendPlayerToJail = 0x12;
    sSendPlayerToJailFunctorFactory.vtable = &GameScript_ConcreteDelayFunctorFactory_vftable_SendPlayerToJailFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(sendPlayerToJail);
    return GameScript_DelayFunctorFactory_dtor(&sSendPlayerToJailFunctorFactory);
}
}   // namespace ns_atexit_GameScript_sSendPlayerToJailFunctorFactory

// @f4 0x142bf9fa0
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESFactionBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSTESFactionBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSTESFactionBindings() { BSFixedString_dtor(&sStateVarNameC_BGSTESFactionBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESFactionBindings

// @f4 0x142bf9fb0
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESFactionBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSTESFactionBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESFactionBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSTESFactionBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESFactionBindings

// @f4 0x142bf9fc0
namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSTESFactionBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUserFlagConditional_BGSTESFactionBindings;
void BSFixedString_dtor(void *object);

void atexit_ScriptShared_sUserFlagConditional_BGSTESFactionBindings() { BSFixedString_dtor(&sUserFlagConditional_BGSTESFactionBindings); }
}   // namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSTESFactionBindings
