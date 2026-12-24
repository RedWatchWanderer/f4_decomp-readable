// Functions of game/interface/menus/GenericMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <stdint.h>

// @f4 0x140b331e0
namespace ns_lambda_3917b636_operator_call_GenericMenu {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_operator_call_GenericMenu(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(&BSTSingletonSDMBase_pinstanceS_4->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_lambda_3917b636_operator_call_GenericMenu

// @f4 0x140b33230
namespace ns_lambda_4b841932_operator_call_GenericMenu {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_4;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_operator_call_GenericMenu(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_4;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_GenericMenu

// @f4 0x140b33420
namespace ns_GenericMenu_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

char* HUDMode_QPipboy();
void SendHUDMessage_PopHudMode(char*);
void ScriptCompiler_dtor(char*);
void GameMenuBase_dtor(char*);
extern char GenericMenu_vftable[];
extern char GenericMenu_vftable_2[];
extern uint8_t GenericMenu_bSkipPipboyDefaultClose_S;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void GenericMenu_dtor(char* arg0)
{
    *reinterpret_cast<char**>(arg0) = GenericMenu_vftable;
    *reinterpret_cast<char**>((arg0 + 0x10)) = GenericMenu_vftable_2;
    uint8_t value1 = GenericMenu_bSkipPipboyDefaultClose_S;
    if (value1 == 0) {
        char* result2 = HUDMode_QPipboy();
        SendHUDMessage_PopHudMode(result2);
    }
    char* value5 = *reinterpret_cast<char**>((arg0 + 0xE0));
    if (value5 != 0) {
        ScriptCompiler_dtor(value5);
        int value7 = MemoryManager_Instance_uiinitFence;
        if (value7 != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(value5, false);
    }
    GameMenuBase_dtor(arg0);
}
}   // namespace ns_GenericMenu_dtor

// @f4 0x140b335f0
namespace ns_GenericMenu_MapCodeObjectFunctions {
void SWFToCodeFunctionHandler_MapCodeMethodToASFunction(void*, const char*, int);

void GenericMenu_MapCodeObjectFunctions(void* apArg1)
{
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "HideMenu", 0);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "ExecuteCommand", 1);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "PlaySound", 3);
}
}   // namespace ns_GenericMenu_MapCodeObjectFunctions

// @f4 0x140b33710
namespace ns_GenericMenu_PreDisplay {
extern uint8_t GenericMenu_bRendersOnGeometry;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void GenericMenu_PreDisplay(char* arg0)
{
    uint8_t value1 = GenericMenu_bRendersOnGeometry;
    if (value1 != 0) {
        uint8_t value2 = *reinterpret_cast<uint8_t*>((arg0 + 0xE8));
        if (value2 == 0) {
            *reinterpret_cast<uint8_t*>((arg0 + 0xE8)) = 1;
        }
    }
}
}   // namespace ns_GenericMenu_PreDisplay

// @f4 0x140b33740
namespace ns_GenericMenu_HideGenericMenu {
extern __declspec(thread) uint32_t etMemContextS_2;

struct Scope
{
    explicit Scope(uint32_t a_context) : saved(etMemContextS_2) { etMemContextS_2 = a_context; }
    void Leave() { etMemContextS_2 = saved; }
    uint32_t saved;
};

class UIMessageQueue;

extern "C" BSFixedString* InterfaceStrings_QGenericMenu();
extern "C" void UIMessageQueue_AddMessage(UIMessageQueue* queue, const BSFixedString& message, int type);
extern "C" void BSFixedString_ctor_char(void* str, const char* text);
extern "C" int atexit(void (*func)());

class UIMessageQueue
{
public:
    virtual void Unk00();
    virtual void Push(const BSFixedString& message);
};

class Base48
{
public:
    virtual void Unk00();
    virtual void Push(const BSFixedString& message);
};

class FullObject
{
public:
    uint8_t pad0[0x48];
    Base48 base; // +0x48
};

extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_35;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern BSFixedString GenericMenu_strAnimClose;
extern FullObject* pPlayer_2;
extern char string_2[];
void atexit_BSFixedString_QEmptyString_empty();

void GenericMenu_HideGenericMenu()
{
    Scope scope(0x42);

    UIMessageQueue* queue = BSTSingletonSDMBase_pinstanceS_35;
    UIMessageQueue_AddMessage(queue, *InterfaceStrings_QGenericMenu(), 3);

    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, string_2);
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }

    if (GenericMenu_strAnimClose.pData != BSFixedString_QEmptyString_empty.pData)
        pPlayer_2->base.Push(GenericMenu_strAnimClose);

    scope.Leave();
}
}   // namespace ns_GenericMenu_HideGenericMenu

// @f4 0x140b33a90
namespace ns_GenericMenu_ShowGenericMenu_char_char {
uint64_t GenericMenu_ShowGenericMenu_char_char_char_u_int_u_int_TESObjectREFR_char_bool_bool(uint64_t, uint64_t, uint64_t, uint32_t, uint32_t, uint64_t, uint64_t, uint8_t, uint8_t);

extern unsigned char string_2[];

uint64_t GenericMenu_ShowGenericMenu_char_char(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = GenericMenu_ShowGenericMenu_char_char_char_u_int_u_int_TESObjectREFR_char_bool_bool(arg1, arg2, reinterpret_cast<uintptr_t>(string_2), static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x1), 0, static_cast<uint64_t>(0), static_cast<uint64_t>(0), 0, 0);
    return callResult1;
}
}   // namespace ns_GenericMenu_ShowGenericMenu_char_char

// @f4 0x140b33ad0
namespace ns_GenericMenu_ShowPipboyPlugin {
extern uint32_t GenericMenu_uiOverrideFlags;

void GenericMenu_ShowGenericMenu_char_char_char_u_int_u_int_TESObjectREFR_char_bool_bool(const char*, int, int, uint32_t, int, int64_t, int64_t, bool, uint8_t);

void GenericMenu_ShowPipboyPlugin()
{
    GenericMenu_ShowGenericMenu_char_char_char_u_int_u_int_TESObjectREFR_char_bool_bool("remoteaccess", 0, 0, 1, 0, 0, 0, true, 0);
    GenericMenu_uiOverrideFlags = 0x1300;
}
}   // namespace ns_GenericMenu_ShowPipboyPlugin

// @f4 0x140b33b20
namespace ns_GenericMenu_ShowPipboyBootSequence {
extern const char string_2[];

void GenericMenu_ShowGenericMenu_char_char_char_u_int_u_int_TESObjectREFR_char_bool_bool(const char*, void*, const char*, uint32_t, int, int64_t, const char*, bool, bool);
void* BSFixedString_QString();

void GenericMenu_ShowPipboyBootSequence()
{
    GenericMenu_ShowGenericMenu_char_char_char_u_int_u_int_TESObjectREFR_char_bool_bool("pipboybootsequence", BSFixedString_QString(), string_2, 1, 0, 0, "PipboyOpeningSequenceMenu", true, true);
}
}   // namespace ns_GenericMenu_ShowPipboyBootSequence

// @f4 0x140b33b70
namespace ns_GenericMenu_ProcessConsoleLog {
extern void* BSTSingletonSDMBase_pinstanceS_35;

void* InterfaceStrings_QGenericMenu();
void UIMessageQueue_AddMessage(void*, void*, int);

void GenericMenu_ProcessConsoleLog()
{
    void* value = BSTSingletonSDMBase_pinstanceS_35;
    UIMessageQueue_AddMessage(value, InterfaceStrings_QGenericMenu(), 0);
}
}   // namespace ns_GenericMenu_ProcessConsoleLog

// @f4 0x140b33ba0
namespace ns_GenericMenu_ExecuteCommand {
extern "C" void Script_ctor(void* self);
extern "C" void TESForm_SetTemporary(void* self);
extern "C" void Script_SetText(void* self, void* arg);
extern "C" void Script_CompileAndRun(void* self, void* a, uint32_t b, void* c);
extern "C" void Script_dtor(void* self);
extern "C" void* GenericMenu_pScopeQuest;
extern "C" void* GenericMenu_spPickRef;

struct Cls {
    uint8_t unk00[0xe0];
    void* unk_e0;
};

extern "C" void GenericMenu_ExecuteCommand(Cls* self, void* arg)
{
    uint8_t buf[0x78];
    Script_ctor(buf);
    TESForm_SetTemporary(buf);
    Script_SetText(buf, arg);
    void* rax = GenericMenu_pScopeQuest;
    void* r9 = GenericMenu_spPickRef;
    void* rdx = self->unk_e0;
    *reinterpret_cast<void**>(buf + 0x58) = rax;
    Script_CompileAndRun(buf, rdx, 1, r9);
    Script_dtor(buf);
}
}   // namespace ns_GenericMenu_ExecuteCommand

// @f4 0x140b33c20
namespace ns_PipboyOpeningSequenceMenu_dtor {
extern "C" void* PipboyOpeningSequenceMenu_vftable;
extern "C" void* PipboyOpeningSequenceMenu_vftable_2;
extern "C" char TES_bLoadingMenuOpen;
extern "C" void* BSTSingletonSDMBase_pinstanceS_35;
extern "C" void* InterfaceStrings_QPipboyMenu();
extern "C" void UIMessageQueue_AddMessage(void* a, void* b, int c);
extern "C" void GenericMenu_dtor(void* self);

struct PipboyOpeningSequenceMenu {
    void* vtable;
    uint64_t unk08;
    void* vtable10;
};

extern "C" void PipboyOpeningSequenceMenu_dtor(PipboyOpeningSequenceMenu* self)
{
    self->vtable = &PipboyOpeningSequenceMenu_vftable;
    self->vtable10 = &PipboyOpeningSequenceMenu_vftable_2;
    if (TES_bLoadingMenuOpen == 0) {
        void* rbx = BSTSingletonSDMBase_pinstanceS_35;
        void* rax = InterfaceStrings_QPipboyMenu();
        UIMessageQueue_AddMessage(rbx, rax, 1);
    }
    GenericMenu_dtor(self);
}
}   // namespace ns_PipboyOpeningSequenceMenu_dtor

// @f4 0x140b33d10
namespace ns_lambda_57425a1d_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_57425a1d_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(&BSTSingletonSDMBase_pinstanceS_4->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_lambda_57425a1d_operator_call

// @f4 0x140b33d90
namespace ns_lambda_2dbc8b53_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_23;
void BSResource_Streamer_RescheduleEntry_TES_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_2dbc8b53_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_TES_2(&BSTSingletonSDMBase_pinstanceS_23->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_lambda_2dbc8b53_operator_call

// @f4 0x140b33e10
namespace ns_lambda_30b4cc80_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_16;
void BSResource_Streamer_RescheduleEntry_TES(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_30b4cc80_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_TES(&BSTSingletonSDMBase_pinstanceS_16->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_lambda_30b4cc80_operator_call

// @f4 0x140b33e90
namespace ns_lambda_7485ae99_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_7485ae99_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(&BSTSingletonSDMBase_pinstanceS->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_lambda_7485ae99_operator_call

// @f4 0x140b33f10
namespace ns_lambda_0ed49d34_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_0ed49d34_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(&BSTSingletonSDMBase_pinstanceS_2->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_lambda_0ed49d34_operator_call

// @f4 0x140b33f80
namespace ns_lambda_656d89e1_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_4;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_656d89e1_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_4;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_lambda_656d89e1_operator_call

// @f4 0x140b33fd0
namespace ns_lambda_656d89e1_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_656d89e1_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_656d89e1_helper_func_cdecl
