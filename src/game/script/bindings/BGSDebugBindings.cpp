// Functions of game/script/bindings/BGSDebugBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <utility>
#include "BSFixedString.h"
#include <intrin.h>
#include <windows.h>
#include <cstdlib>

// @f4 0x1413b8f60
namespace ns_BGSDebugBindings_lambda_3763db3e_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BGSDebugBindings_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_BGSDebugBindings_lambda_3763db3e_ctor

// @f4 0x1413b8f80
namespace ns_BGSDebugBindings_lambda_3763db3e_operator_call {
void BSTSmartPointerPrivate_IfHelperDummy();

typedef void (*BoolType)();

static inline BoolType ToBool(void* const* handle)
{
    return *handle == 0 ? 0 : &BSTSmartPointerPrivate_IfHelperDummy;
}

bool BGSDebugBindings_lambda_3763db3e_operator_call(void*** self, void** other)
{
    if (ToBool(other) == ToBool(self[0])) {
        *self[1] = other;
    }
    return *self[1] == 0;
}
}   // namespace ns_BGSDebugBindings_lambda_3763db3e_operator_call

// @f4 0x1413b8fc0
namespace ns_BGSDebugBindings_lambda_3917b636_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BGSDebugBindings_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_BGSDebugBindings_lambda_3917b636_ctor

// @f4 0x1413b8fd0
namespace ns_BGSDebugBindings_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool BGSDebugBindings_lambda_3917b636_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_BGSDebugBindings_lambda_3917b636_operator_call

// @f4 0x1413b9020
namespace ns_BGSDebugBindings_lambda_4b841932_operator_call {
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
bool BGSDebugBindings_lambda_4b841932_operator_call(void* context, Entry** item)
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
}   // namespace ns_BGSDebugBindings_lambda_4b841932_operator_call

// @f4 0x1413b9080
namespace ns_BGSDebugBindings_lambda_8e87a220_operator_call {
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* target);

int32_t BGSDebugBindings_lambda_8e87a220_operator_call(void** owner)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*owner);
    return true;
}
}   // namespace ns_BGSDebugBindings_lambda_8e87a220_operator_call

// @f4 0x1413b90b0
namespace ns_BGSDebugBindings_lambda_c418db3e_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* target);

int32_t BGSDebugBindings_lambda_c418db3e_operator_call(void** owner)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*owner);
    return true;
}
}   // namespace ns_BGSDebugBindings_lambda_c418db3e_operator_call

// @f4 0x1413b90d0
namespace ns_BGSDebugBindings_lambda_9cd50435_operator_call {
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// BGSDebugBindings_lambda_9cd50435_operator_call: notify the optional object, then report success.
int BGSDebugBindings_lambda_9cd50435_operator_call(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}
}   // namespace ns_BGSDebugBindings_lambda_9cd50435_operator_call

// @f4 0x1413b9100
namespace ns_BGSDebugBindings_lambda_9cd50435_helper_func_cdecl {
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
int BGSDebugBindings_lambda_9cd50435_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace ns_BGSDebugBindings_lambda_9cd50435_helper_func_cdecl

// @f4 0x1413b91f0
namespace ns_GameScript_latentST_Debug_CenterOnCellAndWait {
struct Variable;

struct Obj {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90() = 0;
    virtual void unk98() = 0;
    virtual void unka0() = 0;
    virtual void unka8() = 0;
    virtual void unkb0() = 0;
    virtual void unkb8() = 0;
    virtual void unkc0() = 0;
    virtual void unkc8() = 0;
    virtual void unkd0() = 0;
    virtual void unkd8() = 0;
    virtual void unke0() = 0;
    virtual void unke8() = 0;
    virtual void unkf0() = 0;
    virtual void unkf8() = 0;
    virtual void unk100() = 0;
    virtual void unk108() = 0;
    virtual void unk110() = 0;
    virtual void unk118() = 0;
    virtual void unk120() = 0;
    virtual void unk128() = 0;
    virtual void unk130() = 0;
    virtual void unk138() = 0;
    virtual void unk140() = 0;
    virtual void unk148() = 0;
    virtual void unk150() = 0;
    virtual void unk158() = 0;
    virtual void unk160() = 0;
    virtual void unk168() = 0;
    virtual void unk170() = 0;
    virtual void unk178() = 0;
    virtual void unk180() = 0;
    virtual void unk188(uint32_t arg, void* data) = 0;
};

union First {
    uint64_t packed;
    uint32_t tag;
    float number;
};

struct Block {
    First first;
    uint64_t unk08;
    uint64_t unk10;
};

void* BSTSingletonImplicit_GameScript_LatentPlayerMover_QInstance(Obj* obj, uint32_t arg2, void* arg3, void* arg4);
bool GameScript_LatentPlayerMover_TryMovePlayer(void* result, void* arg4, uint32_t zero, uint32_t arg2, Obj* obj);
int BSScript_TypeInfo_GetRawType(void* data);
void BSScript_Variable_Cleanup(Variable*);

bool GameScript_latentST_Debug_CenterOnCellAndWait(Obj* obj, uint32_t arg2, void* arg3, void* arg4)
{
    void* result = BSTSingletonImplicit_GameScript_LatentPlayerMover_QInstance(obj, arg2, arg3, arg4);
    if (GameScript_LatentPlayerMover_TryMovePlayer(result, arg4, 0, arg2, obj))
        return true;

    Block block;
    block.first.packed = 0;
    block.first.tag = 4;
    uint64_t bits = block.first.packed;
    block.first.number = 0.0f;
    block.unk10 = 0;
    block.unk08 = bits;

    if (BSScript_TypeInfo_GetRawType(&block.unk08) == 4)
        block.unk10 = block.first.tag;

    obj->unk188(arg2, &block.unk08);
    BSScript_Variable_Cleanup((Variable*)&block.unk08);
    return true;
}
}   // namespace ns_GameScript_latentST_Debug_CenterOnCellAndWait

// @f4 0x1413b92a0
namespace ns_GameScript_latentST_Debug_PlayerMoveToAndWait {
// src: PC_PDB_2019 0x1413b92a0
namespace BSScript {
class TypeInfo {
public:
    enum RawType { kNone = 0, kOther, kInt, kFloat = 4, kString, kBool };
    union { unsigned __int64 raw; struct { unsigned int type; unsigned int reserved; }; };
    RawType GetRawType() const;
};
class Variable {
public:
    TypeInfo VarType;
    unsigned __int64 uiValue;
private:
    void Cleanup();
    friend struct VariableAccess;
};
struct VariableAccess { static void cleanup(Variable& v) { v.Cleanup(); } };
} // namespace BSScript
extern "C" void* BSTSingletonImplicit_GameScript_LatentPlayerMover_QInstance(void);
extern "C" bool GameScript_LatentPlayerMover_TryMovePlayer(void* mover, void const* text, unsigned int one, unsigned int stackID, void* vm);
struct VmTable {
    void* pad[0x188 / 8];
    void (*setVariable)(void* vm, unsigned int stackID, BSScript::Variable* value);
};
struct Frame { BSScript::TypeInfo temp; BSScript::Variable var; };
extern "C" bool GameScript_latentST_Debug_PlayerMoveToAndWait(void* apVM, unsigned int auiStackID, void* a3, BSFixedString const& arg1)
{
    if (GameScript_LatentPlayerMover_TryMovePlayer(BSTSingletonImplicit_GameScript_LatentPlayerMover_QInstance(), (void const*)&arg1, 1, auiStackID, apVM))
        return true;
    Frame frame;
    frame.temp.raw = 0;
    frame.temp.type = BSScript::TypeInfo::kFloat;
    unsigned __int64 saved = frame.temp.raw;
    *(float*)&frame.temp = 0.0f;
    BSScript::Variable& var = frame.var;
    var.VarType.raw = saved;
    var.uiValue = 0;
    if (var.VarType.GetRawType() == BSScript::TypeInfo::kFloat)
        var.uiValue = *(unsigned int*)&frame.temp;
    VmTable* table = *(VmTable**)apVM;
    table->setVariable(apVM, auiStackID, &var);
    BSScript::VariableAccess::cleanup(var);
    return true;
}
}   // namespace ns_GameScript_latentST_Debug_PlayerMoveToAndWait

// @f4 0x1413b9350
namespace ns_GameScript_st_Debug_CloseUserLog {
namespace BSScript {
class IVirtualMachine;
struct StaticFunctionTag;
}

class GameVM
{
public:
    void CloseUserLog(const BSFixedString& arLogName);
};
extern GameVM* BSTSingletonSDMBase_pinstanceS_GameVM;   // the script virtual machine of the game

namespace GameScript {

// src: STRING "CloseUserLog" (native function of the script class Debug)
void CloseUserLog(BSScript::IVirtualMachine*, unsigned int, BSScript::StaticFunctionTag*, const BSFixedString& arLogName)
{
    BSTSingletonSDMBase_pinstanceS_GameVM->CloseUserLog(arLogName);
}

}
}   // namespace ns_GameScript_st_Debug_CloseUserLog

// @f4 0x1413b9650
namespace ns_GameScript_st_Debug_EnableAI {
namespace BSScript {
class IVirtualMachine;
struct StaticFunctionTag;
}

class ProcessLists
{
public:
    void EnableAI(bool abEnable);   // stores the switch and stops high-process movement when it is off
};
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;   // the actor process lists

namespace GameScript {

// src: STRING "EnableAI" (native function of the script class Debug)
void EnableAI(BSScript::IVirtualMachine*, unsigned int, BSScript::StaticFunctionTag*, bool abEnable)
{
    BSTSingletonSDMBase_pinstanceS_ProcessLists->EnableAI(abEnable);
}

}
}   // namespace ns_GameScript_st_Debug_EnableAI

// @f4 0x1413b9670
namespace ns_GameScript_st_Debug_EnableCollisions {
namespace BSScript {
class IVirtualMachine;
struct StaticFunctionTag;
}

class TES
{
public:
    void SetCollisionState(bool abDisabled);   // passes the switch to the physics world
};
extern TES* tes;
extern bool TES_bCollisionDisable;   // collisions are off

namespace GameScript {

// src: STRING "EnableCollisions" (native function of the script class Debug)
void EnableCollisions(BSScript::IVirtualMachine*, unsigned int, BSScript::StaticFunctionTag*, bool abEnable)
{
    TES_bCollisionDisable = !abEnable;
    tes->SetCollisionState(TES_bCollisionDisable);
}

}
}   // namespace ns_GameScript_st_Debug_EnableCollisions

// @f4 0x1413b9750
namespace ns_BGSDebugBindings_lambda_da6d0106_operator_call {
void ActorKnowledge_ClearDetectionState(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t BGSDebugBindings_lambda_da6d0106_operator_call(void* p0, void* p1, char* p2)
{
    char* v1 = *reinterpret_cast<char**>(p2);
    ActorKnowledge_ClearDetectionState(v1);
    return 1;
}
}   // namespace ns_BGSDebugBindings_lambda_da6d0106_operator_call

// @f4 0x1413b9770
namespace ns_BGSDebugBindings_lambda_da6d0106_helper_func_cdecl {
struct Arg1;

struct Arg1
{
	unsigned __int64 u0;
};

void ActorKnowledge_ClearDetectionState(unsigned __int64);

unsigned int BGSDebugBindings_lambda_da6d0106_helper_func_cdecl(void*, Arg1* apArg1)
{
	ActorKnowledge_ClearDetectionState(apArg1->u0);
	return 1;
}
}   // namespace ns_BGSDebugBindings_lambda_da6d0106_helper_func_cdecl

// @f4 0x1413b97b0
namespace ns_BGSDebugBindings_lambda_92bab009_operator_call {
struct RefBase {
    virtual void v0();
    virtual void Destroy();
    volatile long refCount;
    int pad;
};

struct Target {
    char pad[0x20];
    RefBase ref;
    char pad2[0x300 - 0x20 - 16];
    void* handler;
};

void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(const uint32_t* id, Target** out) throw();
void AIProcess_ForEachActorKnowledge_lambda_da6d0106(void* handler, void* arg) throw();

struct Visitor {
    void* arg;

    bool BGSDebugBindings_lambda_92bab009_operator_call(const uint32_t* id);
};

bool Visitor::BGSDebugBindings_lambda_92bab009_operator_call(const uint32_t* id)
{
    Target* found = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(id, &found);
    Target* obj = found;
    if (obj) {
        if (obj->handler)
            AIProcess_ForEachActorKnowledge_lambda_da6d0106(obj->handler, arg);
        RefBase* r = &obj->ref;
        if (((_InterlockedExchangeAdd(&r->refCount, -1) - 1) & 0x3ff) == 0)
            r->Destroy();
    }
    return true;
}
}   // namespace ns_BGSDebugBindings_lambda_92bab009_operator_call

// @f4 0x1413b9830
namespace ns_GameScript_st_Debug_EnableMenus {
namespace BSScript {
class IVirtualMachine;
struct StaticFunctionTag;
}

class UI
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unka0, unka8, unkb0, unkb8;
    uint64_t unkc0, unkc8, unkd0, unkd8, unke0, unke8, unkf0, unkf8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1a0, unk1a8, unk1b0, unk1b8;
    uint64_t unk1c0, unk1c8, unk1d0, unk1d8, unk1e0, unk1e8, unk1f0, unk1f8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240;
    bool bMenusEnabled;   // 0x248
};
extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;   // the menu system

namespace GameScript {

// src: STRING "EnableMenus" (native function of the script class Debug)
void EnableMenus(BSScript::IVirtualMachine*, unsigned int, BSScript::StaticFunctionTag*, bool abEnable)
{
    BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->bMenusEnabled = abEnable;
}

}
}   // namespace ns_GameScript_st_Debug_EnableMenus

// @f4 0x1413b9850
namespace ns_GameScript_st_Debug_GetConfigName {
char* BGSVersion_GetConfigName();
void BSFixedString_ctor_char(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* GameScript_st_Debug_GetConfigName(char* arg0)
{
    char* result1 = BGSVersion_GetConfigName();
    BSFixedString_ctor_char(arg0, result1);
    return arg0;
}
}   // namespace ns_GameScript_st_Debug_GetConfigName

// @f4 0x1413b9880
namespace ns_GameScript_st_Debug_GetPlatformName {
char* BGSVersion_GetTargetFileName();
void BSFixedString_ctor_char(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* GameScript_st_Debug_GetPlatformName(char* arg0)
{
    char* result1 = BGSVersion_GetTargetFileName();
    BSFixedString_ctor_char(arg0, result1);
    return arg0;
}
}   // namespace ns_GameScript_st_Debug_GetPlatformName

// @f4 0x1413b98b0
namespace ns_GameScript_st_Debug_GetVersionNumber {
char* BGSVersion_GetVersionNumber();
void BSFixedString_ctor_char(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* GameScript_st_Debug_GetVersionNumber(char* arg0)
{
    char* result1 = BGSVersion_GetVersionNumber();
    BSFixedString_ctor_char(arg0, result1);
    return arg0;
}
}   // namespace ns_GameScript_st_Debug_GetVersionNumber

// @f4 0x1413b98e0
namespace ns_GameScript_st_Debug_MessageBox {
extern void* BSTSingletonSDMBase_pinstanceS_MessageMenuManager;

void MessageMenuManager_CreateOKMessage(void*, const char*, void*, int, uint32_t, uint8_t);
void* BSFixedString_QString(void*);

void GameScript_st_Debug_MessageBox(void*, void*, void*, void* object)
{
    MessageMenuManager_CreateOKMessage(BSTSingletonSDMBase_pinstanceS_MessageMenuManager, "DEBUG", BSFixedString_QString(object), 0, 5, 0);
}
}   // namespace ns_GameScript_st_Debug_MessageBox

// @f4 0x1413b9920
namespace ns_GameScript_st_Debug_Notification {
void SendHUDMessage_ShowHUDMessage(void*, int, bool, bool);
void* BSFixedString_QString(void*);
uint32_t BSFixedString_QLength(void*);

void GameScript_st_Debug_Notification(void*, void*, void*, void* object)
{
    if (BSFixedString_QLength(object) != 0) {
        SendHUDMessage_ShowHUDMessage(BSFixedString_QString(object), 0, true, true);
    }
}
}   // namespace ns_GameScript_st_Debug_Notification

// @f4 0x1413b9960
namespace ns_GameScript_st_Debug_OpenUserLog {
namespace BSScript {
class IVirtualMachine;
struct StaticFunctionTag;
}

class GameVM
{
public:
    bool OpenUserLog(const BSFixedString& arLogName);
};
extern GameVM* BSTSingletonSDMBase_pinstanceS_GameVM;   // the script virtual machine of the game

namespace GameScript {

// src: STRING "OpenUserLog" (native function of the script class Debug)
bool OpenUserLog(BSScript::IVirtualMachine*, unsigned int, BSScript::StaticFunctionTag*, const BSFixedString& arLogName)
{
    return BSTSingletonSDMBase_pinstanceS_GameVM->OpenUserLog(arLogName);
}

}
}   // namespace ns_GameScript_st_Debug_OpenUserLog

// @f4 0x1413b9980
namespace ns_GameScript_st_Debug_QuitGame {
namespace BSScript {
class IVirtualMachine;
struct StaticFunctionTag;
}

class Main
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    unsigned int unk20;
    bool bQuitGame;   // 0x24
};
extern Main* appMain;   // the main program object

namespace GameScript {

// src: STRING "QuitGame" (native function of the script class Debug)
void QuitGame(BSScript::IVirtualMachine*, unsigned int, BSScript::StaticFunctionTag*)
{
    appMain->bQuitGame = true;
}

}
}   // namespace ns_GameScript_st_Debug_QuitGame

// @f4 0x1413b99a0
namespace ns_GameScript_st_Debug_SetGodMode {
class PlayerCharacter { public: static void SetGodMode(bool); };

void GameScript_st_Debug_SetGodMode(void*, void*, void*, bool enabled)
{
    PlayerCharacter::SetGodMode(enabled);
}
}   // namespace ns_GameScript_st_Debug_SetGodMode

// @f4 0x1413b9b80
namespace ns_GameScript_st_Debug_StartStackProfiling {
extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;
extern char str_Script_profiling_is_disabled_profiling_r;
extern void* BSTSingletonSDMBase_pinstanceS_GameVM;

void* GameVM_GetProfiler(void* object);
void GameScript_Profiler_RegisterStackForProfile(void* object, uint32_t stackId);
void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    const char* lambda;
    void* cachedMessage;
};

void GameScript_st_Debug_StartStackProfiling(void* vm, uint32_t stackId, void* base)
{
    void* gameVM = GameVM_GetProfiler(BSTSingletonSDMBase_pinstanceS_GameVM);
    if (gameVM != 0) {
        GameScript_Profiler_RegisterStackForProfile(gameVM, stackId);
    } else {
        CachedErrorMessageImpl message;
        BSScript_ICachedErrorMessage_ctor(&message);
        message.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        message.lambda = &str_Script_profiling_is_disabled_profiling_r;
        BSFixedString_ctor(&message.cachedMessage);

        void** vmVtable = *(void***)vm;
        typedef void (*ReportFn)(void*, void*, uint32_t, uint32_t);
        ReportFn report = (ReportFn)vmVtable[0x1e0 / 8];
        report(vm, &message, stackId, 1);

        BSFixedString_dtor(&message.cachedMessage);
        BSScript_ICachedErrorMessage_dtor(&message);
    }
}
}   // namespace ns_GameScript_st_Debug_StartStackProfiling

// @f4 0x1413b9c20
namespace ns_GameScript_st_Debug_StartStackRootProfiling {
// GameScript::`anonymous namespace'::st_Debug_StartStackRootProfiling  // src: PDB 1.10.155

struct BSIntrusiveRefCounted  // src: PDB 1.10.155
{
    virtual ~BSIntrusiveRefCounted() {}
    long refCount;
};

struct ObjectTypeInfo : BSIntrusiveRefCounted  // src: PDB 1.10.155
{
    char pad10[0x30];
    unsigned int eLinkedValid;
};

struct SmartTypePtr  // src: PDB 1.10.155
{
    ObjectTypeInfo* pPtr;
};

struct IObjectHandlePolicy;  // src: PDB 1.10.155

struct IObjectHandlePolicyVtbl  // src: PDB 1.10.155
{
    char pad0[0x30];
    unsigned __int64 (__fastcall *EmptyHandle)(IObjectHandlePolicy* self);
};

struct IObjectHandlePolicy  // src: PDB 1.10.155
{
    IObjectHandlePolicyVtbl* vftable;
};

struct IVirtualMachine;  // src: PDB 1.10.155

enum ErrorSeverity : unsigned int  // src: PDB 1.10.155
{
    ERR_WARNING = 1,
    ERR_ERROR = 2,
};

struct ICachedErrorMessage;  // src: PDB 1.10.155

struct IVirtualMachineVtbl  // src: PDB 1.10.155
{
    char pad0[0x40];
    bool (__fastcall *GetScriptObjectType)(IVirtualMachine* self, const BSFixedString* name, SmartTypePtr* out);
    char pad48[0x150];
    IObjectHandlePolicy* (__fastcall *GetObjectHandlePolicy)(IVirtualMachine* self);
    char pad198[0x40];
    void (__fastcall *PostCachedErrorToLogger)(IVirtualMachine* self, const void* msg, unsigned int stackID, ErrorSeverity severity);
};

struct IVirtualMachine  // src: PDB 1.10.155
{
    IVirtualMachineVtbl* vftable;
};

// BSScript::ICachedErrorMessage / CachedErrorMessageImpl: vftable, Message, sCachedValue.  // src: PDB 1.10.155
struct CachedErrorMessage
{
    const void* vftable;
    const void* Message;
    BSFixedString sCachedValue;
};

struct Profiler;  // src: PDB 1.10.155

struct StartRootFunctor  // src: PDB 1.10.155
{
    const BSFixedString* arg1;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_GameVM;
extern const unsigned char BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
extern const char str_Script_profiling_is_disabled_profiling_r[];
extern const unsigned char BSScript_Internal_CachedErrorMessageImpl_lambda_32cb6b89_vftable[];

extern "C" {
    Profiler* GameVM_GetProfiler(unsigned __int64 instance);
    void GameScript_Profiler_RegisterStackRootForProfile(Profiler* profiler, const BSFixedString* name, unsigned __int64 handle);
    unsigned __int64 BSScript_Object_GetHandle(const void* object);
    void BSScript_IVirtualMachine_PostErrorToLogger_lambda_68a6c319(IVirtualMachine* vm, const StartRootFunctor* functor, unsigned int stackID, ErrorSeverity severity);
    void BSFixedString_ctor(BSFixedString* self);
    void BSFixedString_dtor(BSFixedString* self);
    void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* self);
    void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* self);
}

void GameScript_st_Debug_StartStackRootProfiling(IVirtualMachine* apVM, unsigned int auiStackID, void* formal,
                   const BSFixedString* arg1, const void* arg2)
{
    SmartTypePtr objType;
    StartRootFunctor functor;
    const BSFixedString* messageArg;
    CachedErrorMessage typeError;
    const BSFixedString** typeMessage;
    CachedErrorMessage disabledError;
    const char* disabledText;
    Profiler* profiler;

    profiler = GameVM_GetProfiler(BSTSingletonSDMBase_pinstanceS_GameVM);
    if (profiler != nullptr)
    {
        objType.pPtr = nullptr;
        if (apVM->vftable->GetScriptObjectType(apVM, arg1, &objType) && objType.pPtr != nullptr)
        {
            if ((objType.pPtr->eLinkedValid & 3) == 3)
            {
                unsigned __int64 handle;
                if (arg2 != nullptr)
                {
                    handle = BSScript_Object_GetHandle(arg2);
                }
                else
                {
                    IObjectHandlePolicy* policy = apVM->vftable->GetObjectHandlePolicy(apVM);
                    handle = policy->vftable->EmptyHandle(policy);
                }
                GameScript_Profiler_RegisterStackRootForProfile(profiler, arg1, handle);
            }
            else
            {
                functor.arg1 = arg1;
                BSScript_IVirtualMachine_PostErrorToLogger_lambda_68a6c319(apVM, &functor, auiStackID, ERR_ERROR);
            }
        }
        else
        {
            messageArg = arg1;
            BSScript_ICachedErrorMessage_ctor(&typeError);
            typeError.vftable = BSScript_Internal_CachedErrorMessageImpl_lambda_32cb6b89_vftable;
            typeMessage = &messageArg;
            typeError.Message = typeMessage;
            BSFixedString_ctor(&typeError.sCachedValue);
            apVM->vftable->PostCachedErrorToLogger(apVM, &typeError, auiStackID, ERR_ERROR);
            BSFixedString_dtor(&typeError.sCachedValue);
            BSScript_ICachedErrorMessage_dtor(&typeError);
        }

        ObjectTypeInfo* pPtr = objType.pPtr;
        if (pPtr != nullptr && _InterlockedDecrement(&pPtr->refCount) == 0)
        {
            delete pPtr;
        }
    }
    else
    {
        BSScript_ICachedErrorMessage_ctor(&disabledError);
        disabledError.vftable = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        disabledText = str_Script_profiling_is_disabled_profiling_r;
        disabledError.Message = disabledText;
        BSFixedString_ctor(&disabledError.sCachedValue);
        apVM->vftable->PostCachedErrorToLogger(apVM, &disabledError, auiStackID, ERR_WARNING);
        BSFixedString_dtor(&disabledError.sCachedValue);
        BSScript_ICachedErrorMessage_dtor(&disabledError);
    }
}
}   // namespace ns_GameScript_st_Debug_StartStackRootProfiling

// @f4 0x1413b9df0
namespace ns_BGSDebugBindings_lambda_68a6c319_operator_call {
class BSFixedString
{
public:
    BSFixedString& operator=(const char* string);

    const char* data;
};

struct LocalString
{
    char buffer[0x400];
    char* text;
    uint32_t length;

    LocalString() : text(0), length(0) {}
    const char* c_str() const { return text ? text : ""; }
};

extern const char str_Script_s_is_not_valid_ignoring_profiling[];

void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(LocalString* string, const char* format, ...);
const char* BSFixedString_QString(void* name);

void BGSDebugBindings_lambda_68a6c319_operator_call(void** name, BSFixedString* result)
{
    LocalString text;
    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&text, str_Script_s_is_not_valid_ignoring_profiling, BSFixedString_QString(*name));
    *result = text.c_str();
}
}   // namespace ns_BGSDebugBindings_lambda_68a6c319_operator_call

// @f4 0x1413b9e70
namespace ns_BGSDebugBindings_lambda_32cb6b89_operator_call {
extern char str_empty[];
extern char str_Script_s_does_not_exist_ignoring_profili[];
struct Buffer {
    char data[0x400];
    char* text;       // 400
    uint32_t length;  // 408
};
const char* BSFixedString_QString(void* name);
void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(Buffer* buffer, const char* format, ...);
void BSFixedString_operator_shl(void* message, const char* text);

// Formats the heading (format at 0x14307efd0) for the name into a buffer and copies its text (empty when none) into the message.
void BGSDebugBindings_lambda_32cb6b89_operator_call(void** name, void* message)
{
    Buffer buffer;
    buffer.text = 0;
    buffer.length = 0;
    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&buffer, str_Script_s_does_not_exist_ignoring_profili, BSFixedString_QString(*name));
    BSFixedString_operator_shl(message, buffer.text ? buffer.text : str_empty);
}
}   // namespace ns_BGSDebugBindings_lambda_32cb6b89_operator_call

// @f4 0x1413b9fa0
namespace ns_GameScript_st_Debug_StopStackProfiling {
extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;
extern char str_Script_profiling_is_disabled_profiling_r;
extern void* BSTSingletonSDMBase_pinstanceS_GameVM;

void* GameVM_GetProfiler(void* object);
void GameScript_Profiler_UnregisterStackForProfile(void* object, uint32_t stackId);
void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    const char* lambda;
    void* cachedMessage;
};

void GameScript_st_Debug_StopStackProfiling(void* vm, uint32_t stackId, void* base)
{
    void* gameVM = GameVM_GetProfiler(BSTSingletonSDMBase_pinstanceS_GameVM);
    if (gameVM != 0) {
        GameScript_Profiler_UnregisterStackForProfile(gameVM, stackId);
    } else {
        CachedErrorMessageImpl message;
        BSScript_ICachedErrorMessage_ctor(&message);
        message.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        message.lambda = &str_Script_profiling_is_disabled_profiling_r;
        BSFixedString_ctor(&message.cachedMessage);

        void** vmVtable = *(void***)vm;
        typedef void (*ReportFn)(void*, void*, uint32_t, uint32_t);
        ReportFn report = (ReportFn)vmVtable[0x1e0 / 8];
        report(vm, &message, stackId, 1);

        BSFixedString_dtor(&message.cachedMessage);
        BSScript_ICachedErrorMessage_dtor(&message);
    }
}
}   // namespace ns_GameScript_st_Debug_StopStackProfiling

// @f4 0x1413ba040
namespace ns_GameScript_st_Debug_StopStackRootProfiling {
struct Object;
struct Object2;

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
    virtual Object2* vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void* vf60(void*, int, int);
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void* vf6();
};

struct StackObj20
{
    void* m0; // +0x0
    const char* m8; // +0x8
};

extern unsigned char BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_GameVM;
void* GameScript_Profiler_UnregisterStackRootForProfile(void*, void*, void*);
void* GameVM_GetProfiler(void*, int, void*);
void* BSFixedString_ctor(void*);
void* BSFixedString_dtor(void*);
void* BSScript_Object_GetHandle(void*);
void* BSScript_ICachedErrorMessage_ctor(void*);
void* BSScript_ICachedErrorMessage_dtor(void*);

void GameScript_st_Debug_StopStackRootProfiling(Object* apArg1, int apArg2, void* apArg3, void* apArg4, void* apArg5)
{
    StackObj20 tmp;
    unsigned char tmp2[16];
    void* result = GameVM_GetProfiler(BSTSingletonSDMBase_pinstanceS_GameVM, apArg2, apArg3);
    if (result != 0)
    {
        if (apArg5 != 0)
        {
            void* result2 = BSScript_Object_GetHandle(apArg5);
            GameScript_Profiler_UnregisterStackRootForProfile(result, apArg4, result2);
            return;
        }
        Object2* result4 = (Object2*)apArg1->vf51();
        void* result5 = result4->vf6();
        GameScript_Profiler_UnregisterStackRootForProfile(result, apArg4, result5);
    }
    else
    {
        BSScript_ICachedErrorMessage_ctor(&tmp);
        tmp.m0 = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        tmp.m8 = "Script profiling is disabled - profiling request ignored";
        BSFixedString_ctor(tmp2);
        apArg1->vf60(&tmp, apArg2, 1);
        BSFixedString_dtor(tmp2);
        BSScript_ICachedErrorMessage_dtor(&tmp);
    }
}
}   // namespace ns_GameScript_st_Debug_StopStackRootProfiling

// @f4 0x1413ba130
namespace ns_GameScript_st_Debug_Trace {
// Papyrus Debug.Trace native (name is context only). Severity 0 to 2 goes to the VM trace log;
// anything higher reports an out-of-range error through the VM first.

extern char bVMEnableTrace_uValue_str;        // trace enable flag
extern void *BSTSingletonSDMBase_pinstanceS_GameVM;       // VM singleton pointer
extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable_2;        // error message vtable

struct CachedErrorMessage {
    void *vtable;                 // +0x00
    char *message;                // +0x08
};

struct StringTemporary {
    void *field_00;
};

typedef void (*LogErrorFunction)(void *virtualMachine, CachedErrorMessage *message, uint32_t stackId, uint32_t category);

int BSsprintf_char_uint64(char *buffer, size_t size, const char *format, ...);
void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage *object);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage *object);
void BSFixedString_ctor(StringTemporary *string);
void BSFixedString_dtor(StringTemporary *string);
const char *BSFixedString_QString(const void *text);
void GameVM_LogMessage(void *virtualMachine, const char *message, uint32_t severity);

void GameScript_st_Debug_Trace(void *virtualMachine, uint32_t stackId, void *unused, const void *text, uint32_t severity)
{
    if (bVMEnableTrace_uValue_str != 0) {
        if (severity >= 3) {
            char buffer[0x80];
            BSsprintf_char_uint64(buffer, 0x80, "Trace error severity is out of range: %u", severity);
            CachedErrorMessage errorMessage;
            BSScript_ICachedErrorMessage_ctor(&errorMessage);
            errorMessage.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable_2;
            errorMessage.message = buffer;
            StringTemporary messageName;
            BSFixedString_ctor(&messageName);
            void **vtable = *reinterpret_cast<void ***>(virtualMachine);
            reinterpret_cast<LogErrorFunction>(vtable[60])(virtualMachine, &errorMessage, stackId, 2);
            BSFixedString_dtor(&messageName);
            BSScript_ICachedErrorMessage_dtor(&errorMessage);
        } else {
            const char *message = BSFixedString_QString(text);
            GameVM_LogMessage(BSTSingletonSDMBase_pinstanceS_GameVM, message, severity);
        }
    }
}
}   // namespace ns_GameScript_st_Debug_Trace

// @f4 0x1413ba220
namespace ns_GameScript_st_Debug_TraceFunction {
extern char bVMEnableTrace_uValue_str;
extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable_2;
extern void* BSTSingletonSDMBase_pinstanceS_GameVM;

struct CachedErrorMessage {
    void* vtable;
    char* text;
};

struct BSFixedString {
    void* handle;
};

struct StaticFunctionTag;

struct VirtualMachine {
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void TraceStack(const CachedErrorMessage& message, unsigned int stackId, int severity);
};

int BSsprintf_char_uint64(char* buffer, size_t size, const char* format, ...);
void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* message);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* message);
void BSFixedString_ctor(BSFixedString* temp);
void BSFixedString_dtor(BSFixedString* temp);
const char* BSFixedString_QString(const BSFixedString* text);
void GameVM_LogMessage(void* gameVM, const char* text, unsigned int severity);
void GameVM_DumpStackFrameToLog(void* gameVM, unsigned int stackId, int flag);

// Papyrus native body: traces a message through the game VM, or traces a range error when the severity is 3 or more.
void GameScript_st_Debug_TraceFunction(VirtualMachine* virtualMachine, unsigned int stackId, StaticFunctionTag* tag, const BSFixedString* text, unsigned int severity)
{
    if (bVMEnableTrace_uValue_str != 0) {
        if (severity >= 3) {
            char buffer[0x80];
            BSsprintf_char_uint64(buffer, 0x80, "Trace error severity is out of range: %u", severity);
            CachedErrorMessage message;
            BSScript_ICachedErrorMessage_ctor(&message);
            message.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable_2;
            message.text = buffer;
            BSFixedString temp;
            BSFixedString_ctor(&temp);
            virtualMachine->TraceStack(message, stackId, 2);
            BSFixedString_dtor(&temp);
            BSScript_ICachedErrorMessage_dtor(&message);
        } else {
            const char* plainText = BSFixedString_QString(text);
            GameVM_LogMessage(BSTSingletonSDMBase_pinstanceS_GameVM, plainText, severity);
            GameVM_DumpStackFrameToLog(BSTSingletonSDMBase_pinstanceS_GameVM, stackId, 1);
        }
    }
}
}   // namespace ns_GameScript_st_Debug_TraceFunction

// @f4 0x1413ba320
namespace ns_GameScript_st_Debug_TraceStack {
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
    virtual void* vf60(void*, int, uint32_t);
};

struct StackObj20
{
    void* m0;
    void* m8;
};

extern unsigned char BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
extern unsigned char BSScript_Internal_CachedErrorMessageImpl_char_vftable_2[];
extern unsigned char bVMEnableTrace_uValue_str;
void* BSsprintf_char_uint64(void*, int, const char*, uint32_t);
void* BSFixedString_ctor(void*);
void* BSFixedString_dtor(void*);
void* BSFixedString_QString(void*, int, void*, void*);
void* BSScript_ICachedErrorMessage_ctor(void*);
void* BSScript_ICachedErrorMessage_dtor(void*);

void GameScript_st_Debug_TraceStack(Object* apArg1, int apArg2, void* apArg3, void* apArg4, uint32_t apArg5)
{
    unsigned char tmp[128];
    StackObj20 tmp2;
    unsigned char tmp3[16];
    if (bVMEnableTrace_uValue_str != 0)
    {
        if (apArg5 >= 3)
        {
            BSsprintf_char_uint64(tmp, 0x80, "Trace error severity is out of range: %u", apArg5);
            BSScript_ICachedErrorMessage_ctor(&tmp2);
            tmp2.m0 = BSScript_Internal_CachedErrorMessageImpl_char_vftable_2;
            tmp2.m8 = tmp;
            BSFixedString_ctor(tmp3);
            apArg1->vf60(&tmp2, apArg2, 2);
            BSFixedString_dtor(tmp3);
            BSScript_ICachedErrorMessage_dtor(&tmp2);
            return;
        }
        void* result7 = BSFixedString_QString(apArg4, apArg2, apArg3, apArg4);
        BSScript_ICachedErrorMessage_ctor(&tmp2);
        tmp2.m8 = result7;
        tmp2.m0 = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        BSFixedString_ctor(tmp3);
        apArg1->vf60(&tmp2, apArg2, apArg5);
        BSFixedString_dtor(tmp3);
        BSScript_ICachedErrorMessage_dtor(&tmp2);
    }
}
}   // namespace ns_GameScript_st_Debug_TraceStack

// @f4 0x1413ba570
namespace ns_GameScript_BindDebugToScript {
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

// Dispatch tables of the BSScript native function classes used by the Debug script.
extern const void* const BSScript_NativeFunction0_BSScript_StaticFunctionTag_void_vftable[]; // NativeFunction0<StaticFunctionTag, void>
extern const void* const BSScript_NativeFunction1_vftable_StaticFunctionTag_BSFixedString[]; // NativeFunction1<StaticFunctionTag, void, const BSFixedString&>
extern const void* const BSScript_NativeFunction1_vftable_bool_BSFixedString[]; // NativeFunction1<StaticFunctionTag, bool, const BSFixedString&>
extern const void* const BSScript_NativeLatentFunction1_vftable_StaticFunctionTag_float_BSFixedString[]; // NativeLatentFunction1<StaticFunctionTag, float, const BSFixedString&>
extern const void* const BSScript_NativeFunction1_BSScript_StaticFunctionTag_void_bool_vftable[]; // NativeFunction1<StaticFunctionTag, void, bool>
extern const void* const BSScript_NativeFunction0_vftable[]; // NativeFunction0<StaticFunctionTag, BSFixedString>
extern const void* const BSScript_NativeFunction2_vftable_StaticFunctionTag_BSFixedString_uint[]; // NativeFunction2<StaticFunctionTag, void, const BSFixedString&, unsigned int>
extern const void* const BSScript_NativeFunction3_vftable_uint[]; // NativeFunction3<StaticFunctionTag, bool, const BSFixedString&, const BSFixedString&, unsigned int>

NativeFunction* BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(NativeFunction* function, const char* name, const char* scriptClass, bool isStatic,
                              uint32_t parameterCount);

// Out-of-line constructors of the functions whose parameter is a script object type.
NativeFunction* BSScript_NativeFunction1_BSScript_StaticFunctionTag_void_TESQuest_ctor(NativeFunction* function, const char* name, const char* scriptClass,
                              NativeCallback callback, VirtualMachine*& machine);
NativeFunction* BSScript_NativeFunction1_ctor_StaticFunctionTag_Object(NativeFunction* function, const char* name, const char* scriptClass,
                              NativeCallback callback, VirtualMachine*& machine);
NativeFunction* BSScript_NativeFunction1_ctor_StaticFunctionTag_TESObjectREFR(NativeFunction* function, const char* name, const char* scriptClass,
                              NativeCallback callback, VirtualMachine*& machine);
NativeFunction* BSScript_NativeFunction2_ctor_StaticFunctionTag_Object(NativeFunction* function, const char* name, const char* scriptClass,
                              NativeCallback callback, VirtualMachine*& machine);

// Native implementations of the Debug script functions.
void GameScript_st_Debug_CenterOnCell();
void GameScript_latentST_Debug_CenterOnCellAndWait();
void GameScript_latentST_Debug_PlayerMoveToAndWait();
void GameScript_st_Debug_CloseUserLog();
void GameScript_st_Debug_DumpAliasData();
void GameScript_st_Debug_DumpEventRegistrations();
void GameScript_st_Debug_EnableAI();
void GameScript_st_Debug_EnableCollisions();
void GameScript_st_Debug_EnableDetection();
void GameScript_st_Debug_EnableMenus();
void GameScript_st_Debug_GetConfigName();
void GameScript_st_Debug_GetPlatformName();
void GameScript_st_Debug_GetVersionNumber();
void GameScript_st_Debug_MessageBox();
void GameScript_st_Debug_Notification();
void GameScript_st_Debug_OpenUserLog();
void GameScript_st_Debug_QuitGame();
void GameScript_st_Debug_SetGodMode();
void GameScript_BindDebugToScript_st_Debug_ShowRefPosition_Debug_ShowRefPosition();
void GameScript_st_Debug_StartScriptProfiling();
void GameScript_st_Debug_StartStackProfiling();
void GameScript_st_Debug_StartStackRootProfiling();
void GameScript_st_Debug_StopScriptProfiling();
void GameScript_st_Debug_StopStackProfiling();
void GameScript_st_Debug_StopStackRootProfiling();
void GameScript_st_Debug_Trace();
void GameScript_st_Debug_TraceFunction();
void GameScript_st_Debug_TraceStack();
void GameScript_st_Debug_TraceUser();

inline NativeFunction* ConstructFunction0(NativeFunction* function, const char* name, const char* scriptClass,
                                          NativeCallback callback, const void* dispatch, ScriptType::Kind result)
{
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(function, name, scriptClass, true, 0);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    context.Leave();
    return function;
}

inline NativeFunction* ConstructFunction1(NativeFunction* function, const char* name, const char* scriptClass,
                                          NativeCallback callback, const void* dispatch, ScriptType::Kind result,
                                          ScriptType::Kind first)
{
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(function, name, scriptClass, true, 1);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    function->parameters[0].type = ScriptType(first);
    context.Leave();
    return function;
}

inline NativeFunction* ConstructLatentFunction1(NativeFunction* function, const char* name, const char* scriptClass,
                                                NativeCallback callback, const void* baseDispatch,
                                                const void* dispatch, ScriptType::Kind result, ScriptType::Kind first)
{
    ConstructFunction1(function, name, scriptClass, callback, baseDispatch, ScriptType::kBoolean, first);
    function->dispatch = dispatch;
    function->returnType = ScriptType(result);
    function->isLatent = true;
    return function;
}

inline NativeFunction* ConstructFunction2(NativeFunction* function, const char* name, const char* scriptClass,
                                          NativeCallback callback, const void* dispatch, ScriptType::Kind result,
                                          ScriptType::Kind first, ScriptType::Kind second)
{
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(function, name, scriptClass, true, 2);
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

inline NativeFunction* ConstructFunction3(NativeFunction* function, const char* name, const char* scriptClass,
                                          NativeCallback callback, const void* dispatch, ScriptType::Kind result,
                                          ScriptType::Kind first, ScriptType::Kind second, ScriptType::Kind third)
{
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(function, name, scriptClass, true, 3);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    function->parameters[0].type = ScriptType(first);
    function->parameters[1].type = ScriptType(second);
    function->parameters[2].type = ScriptType(third);
    context.Leave();
    return function;
}

inline NativeFunction* NewFunction0(const char* name, const char* scriptClass, NativeCallback callback,
                                    const void* dispatch, ScriptType::Kind result)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? ConstructFunction0(function, name, scriptClass, callback, dispatch, result) : 0;
}

inline NativeFunction* NewFunction1(const char* name, const char* scriptClass, NativeCallback callback,
                                    const void* dispatch, ScriptType::Kind result, ScriptType::Kind first)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? ConstructFunction1(function, name, scriptClass, callback, dispatch, result, first) : 0;
}

inline NativeFunction* NewLatentFunction1(const char* name, const char* scriptClass, NativeCallback callback,
                                          const void* baseDispatch, const void* dispatch, ScriptType::Kind result,
                                          ScriptType::Kind first)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function
        ? ConstructLatentFunction1(function, name, scriptClass, callback, baseDispatch, dispatch, result, first)
        : 0;
}

inline NativeFunction* NewFunction2(const char* name, const char* scriptClass, NativeCallback callback,
                                    const void* dispatch, ScriptType::Kind result, ScriptType::Kind first,
                                    ScriptType::Kind second)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? ConstructFunction2(function, name, scriptClass, callback, dispatch, result, first, second) : 0;
}

inline NativeFunction* NewFunction3(const char* name, const char* scriptClass, NativeCallback callback,
                                    const void* dispatch, ScriptType::Kind result, ScriptType::Kind first,
                                    ScriptType::Kind second, ScriptType::Kind third)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function
        ? ConstructFunction3(function, name, scriptClass, callback, dispatch, result, first, second, third)
        : 0;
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

// Registers the native functions of the Debug script with the virtual machine.
void GameScript_BindDebugToScript(VirtualMachine*& machine)
{
    AllocationContext context;
    context.Enter(0x17);

    machine->BindNativeMethod(NewFunction1("CenterOnCell", "Debug", GameScript_st_Debug_CenterOnCell, BSScript_NativeFunction1_vftable_StaticFunctionTag_BSFixedString,
                                           ScriptType::kNone, ScriptType::kString));
    machine->BindNativeMethod(NewLatentFunction1("CenterOnCellAndWait", "Debug", GameScript_latentST_Debug_CenterOnCellAndWait, BSScript_NativeFunction1_vftable_bool_BSFixedString,
                                                 BSScript_NativeLatentFunction1_vftable_StaticFunctionTag_float_BSFixedString, ScriptType::kFloat, ScriptType::kString));
    machine->BindNativeMethod(NewLatentFunction1("PlayerMoveToAndWait", "Debug", GameScript_latentST_Debug_PlayerMoveToAndWait, BSScript_NativeFunction1_vftable_bool_BSFixedString,
                                                 BSScript_NativeLatentFunction1_vftable_StaticFunctionTag_float_BSFixedString, ScriptType::kFloat, ScriptType::kString));
    machine->BindNativeMethod(NewFunction1("CloseUserLog", "Debug", GameScript_st_Debug_CloseUserLog, BSScript_NativeFunction1_vftable_StaticFunctionTag_BSFixedString,
                                           ScriptType::kNone, ScriptType::kString));
    machine->SetCallableFromTasklets("Debug", "CloseUserLog", true);
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction1_BSScript_StaticFunctionTag_void_TESQuest_ctor, "DumpAliasData", "Debug", GameScript_st_Debug_DumpAliasData, machine));
    machine->SetCallableFromTasklets("Debug", "DumpAliasData", true);
    machine->BindNativeMethod(
        NewObjectFunction(BSScript_NativeFunction1_ctor_StaticFunctionTag_Object, "DumpEventRegistrations", "Debug", GameScript_st_Debug_DumpEventRegistrations, machine));
    machine->SetCallableFromTasklets("Debug", "DumpEventRegistrations", true);
    machine->BindNativeMethod(NewFunction1("EnableAI", "Debug", GameScript_st_Debug_EnableAI, BSScript_NativeFunction1_BSScript_StaticFunctionTag_void_bool_vftable, ScriptType::kNone,
                                           ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction1("EnableCollisions", "Debug", GameScript_st_Debug_EnableCollisions, BSScript_NativeFunction1_BSScript_StaticFunctionTag_void_bool_vftable,
                                           ScriptType::kNone, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction1("EnableDetection", "Debug", GameScript_st_Debug_EnableDetection, BSScript_NativeFunction1_BSScript_StaticFunctionTag_void_bool_vftable,
                                           ScriptType::kNone, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction1("EnableMenus", "Debug", GameScript_st_Debug_EnableMenus, BSScript_NativeFunction1_BSScript_StaticFunctionTag_void_bool_vftable,
                                           ScriptType::kNone, ScriptType::kBoolean));
    machine->BindNativeMethod(
        NewFunction0("GetConfigName", "Debug", GameScript_st_Debug_GetConfigName, BSScript_NativeFunction0_vftable, ScriptType::kString));
    machine->SetCallableFromTasklets("Debug", "GetConfigName", true);
    machine->BindNativeMethod(
        NewFunction0("GetPlatformName", "Debug", GameScript_st_Debug_GetPlatformName, BSScript_NativeFunction0_vftable, ScriptType::kString));
    machine->SetCallableFromTasklets("Debug", "GetPlatformName", true);
    machine->BindNativeMethod(
        NewFunction0("GetVersionNumber", "Debug", GameScript_st_Debug_GetVersionNumber, BSScript_NativeFunction0_vftable, ScriptType::kString));
    machine->SetCallableFromTasklets("Debug", "GetVersionNumber", true);
    machine->BindNativeMethod(NewFunction1("MessageBox", "Debug", GameScript_st_Debug_MessageBox, BSScript_NativeFunction1_vftable_StaticFunctionTag_BSFixedString, ScriptType::kNone,
                                           ScriptType::kString));
    machine->BindNativeMethod(NewFunction1("Notification", "Debug", GameScript_st_Debug_Notification, BSScript_NativeFunction1_vftable_StaticFunctionTag_BSFixedString,
                                           ScriptType::kNone, ScriptType::kString));
    machine->BindNativeMethod(NewFunction1("OpenUserLog", "Debug", GameScript_st_Debug_OpenUserLog, BSScript_NativeFunction1_vftable_bool_BSFixedString,
                                           ScriptType::kBoolean, ScriptType::kString));
    machine->SetCallableFromTasklets("Debug", "OpenUserLog", true);
    machine->BindNativeMethod(NewFunction0("QuitGame", "Debug", GameScript_st_Debug_QuitGame, BSScript_NativeFunction0_BSScript_StaticFunctionTag_void_vftable, ScriptType::kNone));
    machine->BindNativeMethod(NewFunction1("SetGodMode", "Debug", GameScript_st_Debug_SetGodMode, BSScript_NativeFunction1_BSScript_StaticFunctionTag_void_bool_vftable, ScriptType::kNone,
                                           ScriptType::kBoolean));
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction1_ctor_StaticFunctionTag_TESObjectREFR, "ShowRefPosition", "Debug", GameScript_BindDebugToScript_st_Debug_ShowRefPosition_Debug_ShowRefPosition, machine));
    machine->BindNativeMethod(NewFunction1("StartScriptProfiling", "Debug", GameScript_st_Debug_StartScriptProfiling, BSScript_NativeFunction1_vftable_StaticFunctionTag_BSFixedString,
                                           ScriptType::kNone, ScriptType::kString));
    machine->SetCallableFromTasklets("Debug", "StartScriptProfiling", true);
    machine->BindNativeMethod(
        NewFunction0("StartStackProfiling", "Debug", GameScript_st_Debug_StartStackProfiling, BSScript_NativeFunction0_BSScript_StaticFunctionTag_void_vftable, ScriptType::kNone));
    machine->SetCallableFromTasklets("Debug", "StartStackProfiling", true);
    machine->BindNativeMethod(
        NewObjectFunction(BSScript_NativeFunction2_ctor_StaticFunctionTag_Object, "StartStackRootProfiling", "Debug", GameScript_st_Debug_StartStackRootProfiling, machine));
    machine->SetCallableFromTasklets("Debug", "StartStackRootProfiling", true);
    machine->BindNativeMethod(NewFunction1("StopScriptProfiling", "Debug", GameScript_st_Debug_StopScriptProfiling, BSScript_NativeFunction1_vftable_StaticFunctionTag_BSFixedString,
                                           ScriptType::kNone, ScriptType::kString));
    machine->SetCallableFromTasklets("Debug", "StopScriptProfiling", true);
    machine->BindNativeMethod(
        NewFunction0("StopStackProfiling", "Debug", GameScript_st_Debug_StopStackProfiling, BSScript_NativeFunction0_BSScript_StaticFunctionTag_void_vftable, ScriptType::kNone));
    machine->SetCallableFromTasklets("Debug", "StopStackProfiling", true);
    machine->BindNativeMethod(
        NewObjectFunction(BSScript_NativeFunction2_ctor_StaticFunctionTag_Object, "StopStackRootProfiling", "Debug", GameScript_st_Debug_StopStackRootProfiling, machine));
    machine->SetCallableFromTasklets("Debug", "StopStackRootProfiling", true);
    machine->BindNativeMethod(NewFunction2("Trace", "Debug", GameScript_st_Debug_Trace, BSScript_NativeFunction2_vftable_StaticFunctionTag_BSFixedString_uint, ScriptType::kNone,
                                           ScriptType::kString, ScriptType::kInteger));
    machine->SetCallableFromTasklets("Debug", "Trace", true);
    machine->BindNativeMethod(NewFunction2("TraceFunction", "Debug", GameScript_st_Debug_TraceFunction, BSScript_NativeFunction2_vftable_StaticFunctionTag_BSFixedString_uint,
                                           ScriptType::kNone, ScriptType::kString, ScriptType::kInteger));
    machine->SetCallableFromTasklets("Debug", "TraceFunction", true);
    machine->BindNativeMethod(NewFunction2("TraceStack", "Debug", GameScript_st_Debug_TraceStack, BSScript_NativeFunction2_vftable_StaticFunctionTag_BSFixedString_uint, ScriptType::kNone,
                                           ScriptType::kString, ScriptType::kInteger));
    machine->SetCallableFromTasklets("Debug", "TraceStack", true);
    machine->BindNativeMethod(NewFunction3("TraceUser", "Debug", GameScript_st_Debug_TraceUser, BSScript_NativeFunction3_vftable_uint,
                                           ScriptType::kBoolean, ScriptType::kString, ScriptType::kString,
                                           ScriptType::kInteger));
    machine->SetCallableFromTasklets("Debug", "TraceUser", true);

    context.Leave();
}
}   // namespace ns_GameScript_BindDebugToScript

// @f4 0x1413bbae0
namespace ns_GameScript_BindDebugToScript_st_Debug_ShowRefPosition_Debug_ShowRefPosition {
// Same code as 0x140043a30 (matched). Original name unknown.

void GameScript_BindDebugToScript_st_Debug_ShowRefPosition_Debug_ShowRefPosition()
{
}
}   // namespace ns_GameScript_BindDebugToScript_st_Debug_ShowRefPosition_Debug_ShowRefPosition

// @f4 0x1413bbaf0
namespace ns_GameScript_CleanupDebugBindings {
extern __declspec(thread) uint32_t etMemContextS;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    void Deallocate(void* apMemory, bool abAligned);

    // The heap manager lives in a static buffer and is set up on first use.
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

class BSLog
{
public:
    ~BSLog();

    static void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }
};

namespace BSScript
{
    class IVirtualMachine;
}

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;   // 0x00
};

extern BSLog* pAliasDumpLog;
extern BSSpinLock kAliasDumpLogLock;

// The memory context id of the calling thread, saved and restored around the cleanup.
struct SavedContext
{
    uint32_t value;
};

namespace GameScript
{
    // Deletes the alias dump log under its lock.
    // src: PC_PDB_2019 0x1413bbaf0
    void CleanupDebugBindings(const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount>&)
    {
        SavedContext saved = { etMemContextS };
        etMemContextS = 0x17;
        kAliasDumpLogLock.Lock();
        delete pAliasDumpLog;
        kAliasDumpLogLock.Unlock();
        etMemContextS = saved.value;
    }
}
}   // namespace ns_GameScript_CleanupDebugBindings

// @f4 0x1413bbbe0
namespace ns_BGSDebugBindings_lambda_af6afab6_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool BGSDebugBindings_lambda_af6afab6_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_BGSDebugBindings_lambda_af6afab6_operator_call

// @f4 0x1413bbc60
namespace ns_BGSDebugBindings_lambda_4eaa5818_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool BGSDebugBindings_lambda_4eaa5818_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_BGSDebugBindings_lambda_4eaa5818_operator_call

// @f4 0x1413bbd10
namespace ns_BGSDebugBindings_lambda_06c0e42b_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSDebugBindings_lambda_06c0e42b_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_BGSDebugBindings_lambda_06c0e42b_operator_call

// @f4 0x1413bbd30
namespace ns_BGSDebugBindings_lambda_06c0e42b_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool BGSDebugBindings_lambda_06c0e42b_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, apArg);
	return true;
}
}   // namespace ns_BGSDebugBindings_lambda_06c0e42b_helper_func_cdecl

// @f4 0x1413bbd80
namespace ns_BGSDebugBindings_lambda_1db732e0_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSDebugBindings_lambda_1db732e0_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_BGSDebugBindings_lambda_1db732e0_operator_call

// @f4 0x1413bbdd0
namespace ns_BGSDebugBindings_lambda_1db732e0_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSDebugBindings_lambda_1db732e0_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_BGSDebugBindings_lambda_1db732e0_helper_func_cdecl

// @f4 0x1413bbe90
namespace ns_BGSDebugBindings_lambda_e515f5b9_operator_call {
// src: modding community (TESForm, formType at 0x1A)
struct TESForm
{
    uint64_t vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint16_t unk18;
    uint8_t formType;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* array, TESForm* const& form);

struct FormTypeFilter
{
    const uint8_t* formType;
    void** array;
};

uint32_t BGSDebugBindings_lambda_e515f5b9_operator_call(const FormTypeFilter* filter, TESForm* const& form)
{
    if (form->formType == *filter->formType)
    {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*filter->array, form);
    }
    return 1;
}
}   // namespace ns_BGSDebugBindings_lambda_e515f5b9_operator_call

// @f4 0x1413bbed0
namespace ns_BGSDebugBindings_lambda_3c123966_operator_call {
// Callback: runs BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add on the object the captured reference points at; returns 1 (continue).

struct CallbackTarget
{
	void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add();
};

struct CallbackContext
{
	uint32_t BGSDebugBindings_lambda_3c123966_operator_call();

	CallbackTarget** target;  // 00
};

uint32_t CallbackContext::BGSDebugBindings_lambda_3c123966_operator_call()
{
	(*target)->BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add();
	return 1;
}
}   // namespace ns_BGSDebugBindings_lambda_3c123966_operator_call

// @f4 0x1413bbf00
namespace ns_BGSDebugBindings_lambda_e4ed6564_operator_call {
void ActorKnowledge_ClearDetectionState(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t BGSDebugBindings_lambda_e4ed6564_operator_call(void* p0, char* p1)
{
    char* v1 = *reinterpret_cast<char**>((p1 + 0x8));
    ActorKnowledge_ClearDetectionState(v1);
    return 1;
}
}   // namespace ns_BGSDebugBindings_lambda_e4ed6564_operator_call

// @f4 0x1413bbf40
namespace ns_BGSDebugBindings_lambda_7f52398e_operator_call {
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

uint32_t BGSDebugBindings_lambda_7f52398e_operator_call(Functor* self, Form** form)
{
    return (*self)(form);
}
}   // namespace ns_BGSDebugBindings_lambda_7f52398e_operator_call

// @f4 0x1413bbf70
namespace ns_BSTArray_ForEach_lambda_e4ed6564 {
struct MenuEntry;
void ActorKnowledge_ClearDetectionState(MenuEntry* entry);

struct MenuEntryRecord
{
    void* key;
    MenuEntry* entry;
};

struct MenuEntryArray
{
    MenuEntryRecord* entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    uint32_t BSTArray_ForEach_lambda_e4ed6564() const;
};

uint32_t MenuEntryArray::BSTArray_ForEach_lambda_e4ed6564() const
{
    MenuEntryRecord* end = 0;
    MenuEntryRecord* current = end;
    const uint32_t length = count;
    if (length)
        current = entries;
    if (count)
        end = entries + count;

    for (; current != end; ++current)
        ActorKnowledge_ClearDetectionState(current->entry);
    return 1;
}
}   // namespace ns_BSTArray_ForEach_lambda_e4ed6564

// @f4 0x1413bbfc0
namespace ns_BSTArray_ForEach_AliasDumpFunctor {
struct Item;
int GameScript_AliasDumpFunctor_operator_call(void* visitor, Item* item);

struct ItemList
{
    Item** data;      // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    Item** begin() { return size == 0 ? 0 : data; }
    Item** end() { return size == 0 ? 0 : data + size; }
};

// Visits every item; stops at the first result other than 1 and returns it.
int BSTArray_ForEach_AliasDumpFunctor(ItemList* list, void* visitor)
{
    Item** it = list->begin();
    Item** last = list->end();
    int result = 1;
    for (; it != last; ++it)
    {
        result = GameScript_AliasDumpFunctor_operator_call(visitor, *it);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_AliasDumpFunctor

// @f4 0x1413bc450
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_32cb6b89_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_32cb6b89_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_32cb6b89_ctor(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_32cb6b89_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_32cb6b89_ctor

// @f4 0x1413bc490
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_68a6c319_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_68a6c319_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_68a6c319_ctor(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_68a6c319_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_68a6c319_ctor

// @f4 0x1413bc4d0
namespace ns_BSScript_NativeFunction0_BSScript_StaticFunctionTag_BSFixedString_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction0_vftable[];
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

NativeFunction* BSScript_NativeFunction0_BSScript_StaticFunctionTag_BSFixedString_ctor(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, apName, apObject, true, 0);
	apThis->pCallback = apCallback;
	apThis->vptr = BSScript_NativeFunction0_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(2);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction0_BSScript_StaticFunctionTag_BSFixedString_ctor

// @f4 0x1413bc850
namespace ns_BSScript_NativeFunction1_BSScript_StaticFunctionTag_void_bool_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction1_BSScript_StaticFunctionTag_void_bool_vftable[];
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

NativeFunction* BSScript_NativeFunction1_BSScript_StaticFunctionTag_void_bool_ctor(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, apName, apObject, true, 1);
	apThis->pCallback = apCallback;
	apThis->vptr = BSScript_NativeFunction1_BSScript_StaticFunctionTag_void_bool_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(5);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction1_BSScript_StaticFunctionTag_void_bool_ctor

// @f4 0x1413bc8f0
namespace ns_BSScript_NativeFunction1_ctor_bool_BSFixedString {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction1_vftable_bool_BSFixedString[];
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

NativeFunction* BSScript_NativeFunction1_ctor_bool_BSFixedString(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, apName, apObject, true, 1);
	apThis->pCallback = apCallback;
	apThis->vptr = BSScript_NativeFunction1_vftable_bool_BSFixedString;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(5);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(2);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction1_ctor_bool_BSFixedString

// @f4 0x1413bc990
namespace ns_BSScript_NativeFunction2_ctor_BGSDebugBindings {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction2_vftable_StaticFunctionTag_BSFixedString_uint[];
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

NativeFunction* BSScript_NativeFunction2_ctor_BGSDebugBindings(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, apName, apObject, true, 2);
	apThis->pCallback = apCallback;
	apThis->vptr = BSScript_NativeFunction2_vftable_StaticFunctionTag_BSFixedString_uint;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(2);
		kArray[1].kType = TypeInfo(3);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction2_ctor_BGSDebugBindings

// @f4 0x1413bcb60
namespace ns_BSScript_NativeFunction3_ctor_StaticFunctionTag_BSFixedString {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction3_vftable_uint[];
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

NativeFunction* BSScript_NativeFunction3_ctor_StaticFunctionTag_BSFixedString(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, apName, apObject, true, 3);
	apThis->pCallback = apCallback;
	apThis->vptr = BSScript_NativeFunction3_vftable_uint;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(5);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(2);
		kArray[1].kType = TypeInfo(2);
		kArray[2].kType = TypeInfo(3);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction3_ctor_StaticFunctionTag_BSFixedString

// @f4 0x1413bcc30
namespace ns_BSScript_NativeLatentFunction1_ctor_StaticFunctionTag_float_BSFixedString {
extern const void* const BSScript_NativeLatentFunction1_vftable_StaticFunctionTag_float_BSFixedString; // ??_7?$NativeLatentFunction1@UStaticFunctionTag@BSScript@@MAEBVBSFixedString@@@BSScript@@6B@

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

// NativeLatentFunction1<BSScript::StaticFunctionTag, float, ...> (vtable ??_7?$NativeLatentFunction1@UStaticFunctionTag@BSScript@@MAEBVBSFixedString@@@BSScript@@6B@): a latent native member function of BSScript::StaticFunctionTag.
class StaticFunctionTagLatentNativeFunction1
{
public:
    typedef void* Callback;

    StaticFunctionTagLatentNativeFunction1(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

void BSScript_NativeFunction1_ctor_bool_BSFixedString(BSScript::StaticFunctionTagLatentNativeFunction1* function, const char* name, const char* className,
                   BSScript::StaticFunctionTagLatentNativeFunction1::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction1<BSScript::StaticFunctionTag, float, ...> vtable); float is script type 4
StaticFunctionTagLatentNativeFunction1::StaticFunctionTagLatentNativeFunction1(const char* name, const char* className, Callback callback, TypeInfo extra)
{
    BSScript_NativeFunction1_ctor_bool_BSFixedString(this, name, className, callback, extra);
    vtable = &BSScript_NativeLatentFunction1_vftable_StaticFunctionTag_float_BSFixedString;
    extra = TypeInfo(4); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = extra;
    isLatent = true;
}
}
}   // namespace ns_BSScript_NativeLatentFunction1_ctor_StaticFunctionTag_float_BSFixedString

// @f4 0x1413bcc90
namespace ns_GameScript_LatentPlayerMover_ctor {
struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned int u20;
	unsigned char u24;
};
extern void* GameScript_LatentPlayerMover_vftable[];
void BSPrecisionTimer_Initialize(Object* apThis);

Object* GameScript_LatentPlayerMover_ctor(Object* apThis)
{
	apThis->pVtable = GameScript_LatentPlayerMover_vftable;
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u24 = 0;
	BSPrecisionTimer_Initialize(apThis);
	return apThis;
}
}   // namespace ns_GameScript_LatentPlayerMover_ctor

// @f4 0x1413bcce0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_32cb6b89_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_32cb6b89_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_32cb6b89_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_32cb6b89_dtor

// @f4 0x1413bcd00
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_68a6c319_dtor {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

// Entry with a name after a 16-byte base part.
struct NamedEntry
{
    uint8_t baseData[0x10];
    FixedString name;  // 0x10
};

void BSFixedString_dtor(FixedString* string);
void BSScript_ICachedErrorMessage_dtor(NamedEntry* entry);

// Releases the name, then tears down the base part.
void BSScript_Internal_CachedErrorMessageImpl_lambda_68a6c319_dtor(NamedEntry* entry)
{
    BSFixedString_dtor(&entry->name);
    BSScript_ICachedErrorMessage_dtor(entry);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_68a6c319_dtor

// @f4 0x1413bcdc0
namespace ns_GameScript_LatentPlayerMover_dtor {
extern char BSTEventSink_BGSActorCellEvent_vftable[];
extern char GameScript_LatentPlayerMover_vftable[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void GameScript_LatentPlayerMover_dtor(char* arg0)
{
    *reinterpret_cast<char**>(arg0) = GameScript_LatentPlayerMover_vftable;
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x18));
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>((value1 + 0x8)));
        if (value2 == 0) {
            char* value3 = *reinterpret_cast<char**>(value1);
            (*reinterpret_cast<void (***)(char*, uint32_t)>(value1))[0](value1, 1);
        }
    }
    *reinterpret_cast<char**>(arg0) = BSTEventSink_BGSActorCellEvent_vftable;
}
}   // namespace ns_GameScript_LatentPlayerMover_dtor

// @f4 0x1413bcfd0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_32cb6b89 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_32cb6b89 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_32cb6b89* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_32cb6b89* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_32cb6b89* CachedErrorMessageImpl_32cb6b89::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_32cb6b89

// @f4 0x1413bd040
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_68a6c319 {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
void MemoryManager_Deallocate(MemoryManager*, void*, bool);

struct StringHandle
{
    const char* text;
};

struct ScriptObject
{
    const void* dispatch;
    uint32_t references;
    StringHandle name;

    ScriptObject* BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_68a6c319(uint32_t deletionFlags);
};

void BSFixedString_dtor(StringHandle*);
void BSScript_ICachedErrorMessage_dtor(ScriptObject*);

ScriptObject* ScriptObject::BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_68a6c319(uint32_t deletionFlags)
{
    BSFixedString_dtor(&name);
    BSScript_ICachedErrorMessage_dtor(this);
    if (deletionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_68a6c319

// @f4 0x1413bd0b0
namespace ns_BSScript_NativeFunction0_scalar_deleting_dtor_BSFixedString {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_scalar_deleting_dtor_BSFixedString(void* apArg1, int apArg2)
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
}   // namespace ns_BSScript_NativeFunction0_scalar_deleting_dtor_BSFixedString

// @f4 0x1413bd110
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_StaticFunctionTag_Object {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_dtor_StaticFunctionTag_Object(void* apArg1, int apArg2)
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
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_StaticFunctionTag_Object

// @f4 0x1413bd170
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_StaticFunctionTag_TESObjectREFR {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_dtor_StaticFunctionTag_TESObjectREFR(void* apArg1, int apArg2)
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
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_StaticFunctionTag_TESObjectREFR

// @f4 0x1413bd1d0
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_StaticFunctionTag_TESQuest {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_dtor_StaticFunctionTag_TESQuest(void* apArg1, int apArg2)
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
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_StaticFunctionTag_TESQuest

// @f4 0x1413bd230
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_BGSDebugBindings {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct NativeFunction;
void BSScript_NF_util_NativeFunctionBase_dtor(NativeFunction* function);

struct NativeFunction
{
    NativeFunction* BSScript_NativeFunction1_scalar_deleting_dtor_BGSDebugBindings(uint32_t deletionFlags);
};

NativeFunction* NativeFunction::BSScript_NativeFunction1_scalar_deleting_dtor_BGSDebugBindings(uint32_t deletionFlags)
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
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_BGSDebugBindings

// @f4 0x1413bd290
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_StaticFunctionTag_bool_BSFixedString {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_dtor_StaticFunctionTag_bool_BSFixedString(void* apArg1, int apArg2)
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
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_StaticFunctionTag_bool_BSFixedString

// @f4 0x1413bd2f0
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_BGSDebugBindings {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_dtor_BGSDebugBindings(void* apArg1, int apArg2)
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
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_BGSDebugBindings

// @f4 0x1413bd350
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_StaticFunctionTag_Object {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_dtor_StaticFunctionTag_Object(void* apArg1, int apArg2)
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
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_StaticFunctionTag_Object

// @f4 0x1413bd3b0
namespace ns_BSScript_NativeFunction3_scalar_deleting_dtor_StaticFunctionTag_BSFixedString {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction3_scalar_deleting_dtor_StaticFunctionTag_BSFixedString(void* apArg1, int apArg2)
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
}   // namespace ns_BSScript_NativeFunction3_scalar_deleting_dtor_StaticFunctionTag_BSFixedString

// @f4 0x1413bd410
namespace ns_BSScript_NativeLatentFunction1_scalar_deleting_dtor_StaticFunctionTag_float_BSFixedString {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeLatentFunction1_scalar_deleting_dtor_StaticFunctionTag_float_BSFixedString(void* apArg1, int apArg2)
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
}   // namespace ns_BSScript_NativeLatentFunction1_scalar_deleting_dtor_StaticFunctionTag_float_BSFixedString

// @f4 0x1413bd470
namespace ns_GameScript_LatentPlayerMover_scalar_deleting_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    Object2* m18; // +0x18
};

struct Object2
{
    virtual void* vf0(int);
    int m8; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSTEventSink_BGSActorCellEvent_vftable[];
extern unsigned char GameScript_LatentPlayerMover_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* GameScript_LatentPlayerMover_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = GameScript_LatentPlayerMover_vftable;
    if (apArg1->m18 != 0)
    {
        Object2* value = apArg1->m18;
        if (_InterlockedDecrement((long*)&apArg1->m18->m8) == 0)
        {
            value->vf0(1);
        }
    }
    apArg1->m0 = BSTEventSink_BGSActorCellEvent_vftable;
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
}   // namespace ns_GameScript_LatentPlayerMover_scalar_deleting_dtor

// @f4 0x1413bd4f0
namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_BSFixedString {
// A value's type: a small type code, or a pointer to a complex type.
union TypeInfo
{
    TypeInfo() {}
    TypeInfo(uint32_t code)
    {
        raw = 0;
        this->code = code;
    }

    uint32_t code;
    uint64_t raw;
};

struct Variable
{
    void BSScript_Variable_FromString(void* text); // stores a string
    void BSScript_Variable_Cleanup();           // destructor

    TypeInfo type;  // 0x00
    uint64_t           value; // 0x08
};

template <class T>
inline void Swap(T& left, T& right)
{
    T temp = left;
    left = right;
    right = temp;
}

struct Name
{
    uint64_t unk00;
};

void BSFixedString_dtor(Name* name); // destructor

typedef void* (*Getter)(Name* name, void* object, uint32_t index, uint32_t unk);

struct Owner
{
    bool BSScript_NativeFunction0_StubHandler_CallStub_BSFixedString(Getter getter, void* object, uint32_t index, Variable* result);
};

// Calls the getter and returns its text as a string variable.
bool Owner::BSScript_NativeFunction0_StubHandler_CallStub_BSFixedString(Getter getter, void* object, uint32_t index, Variable* result)
{
    Name name;
    void* text = getter(&name, object, index, 0);
    Variable variable;
    variable.type = TypeInfo(2);
    variable.value = 0;
    variable.BSScript_Variable_FromString(text);
    Swap(variable.type, result->type);
    Swap(variable.value, result->value);
    variable.BSScript_Variable_Cleanup();
    BSFixedString_dtor(&name);
    return true;
}
}   // namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_BSFixedString

// @f4 0x1413bd580
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_BGSDebugBindings {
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
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction)(void* vm, uint32_t stackID, void* base, void* first, uint32_t second);

// src: reasoned name (calls the static native function pointer with no base object and two arguments, then resets the result to none)
bool CallNativeFunction(void* stack, NativeFunction function, void* first, uint32_t second, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    function(vm, stackID, 0, first, second);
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
    return true;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_BGSDebugBindings

// @f4 0x1413bd630
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_StaticFunctionTag_Object {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction2_StubHandler_CallStub_StaticFunctionTag_Object: calls a callback that takes no item, with two extra values; then the script result is reset to a copy
// of the empty value (a static built on first use). Always returns true.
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

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, void* extra, void* secondExtra);

bool BSScript_NativeFunction2_StubHandler_CallStub_StaticFunctionTag_Object(ItemSource*, ItemCallback callback, void* extra, void* secondExtra, void* context, uint32_t argument,
                   Variable* result)
{
    callback(context, argument, 0, extra, secondExtra);
    Variable empty(EmptyVariable());
    empty.Swap(*result);
    return true;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_StaticFunctionTag_Object

// @f4 0x1413bd6e0
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_Object {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_Object: calls a callback that takes no item, with one extra value; then the script result is reset to a
// copy of the empty value (a static built on first use). Always returns true.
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

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, void* extra);

bool BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_Object(ItemSource*, ItemCallback callback, void* extra, void* context, uint32_t argument,
                   Variable* result)
{
    callback(context, argument, 0, extra);
    Variable empty(EmptyVariable());
    empty.Swap(*result);
    return true;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_Object

// @f4 0x1413bd790
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_TESObjectREFR_1 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_TESObjectREFR_1: calls a callback that takes no item, with one extra value; then the script result is reset to a
// copy of the empty value (a static built on first use). Always returns true.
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

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, void* extra);

bool BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_TESObjectREFR_1(ItemSource*, ItemCallback callback, void* extra, void* context, uint32_t argument,
                   Variable* result)
{
    callback(context, argument, 0, extra);
    Variable empty(EmptyVariable());
    empty.Swap(*result);
    return true;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_TESObjectREFR_1

// @f4 0x1413bd840
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_TESQuest {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_TESQuest: calls a callback that takes no item, with one extra value; then the script result is reset to a
// copy of the empty value (a static built on first use). Always returns true.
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

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, void* extra);

bool BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_TESQuest(ItemSource*, ItemCallback callback, void* extra, void* context, uint32_t argument,
                   Variable* result)
{
    callback(context, argument, 0, extra);
    Variable empty(EmptyVariable());
    empty.Swap(*result);
    return true;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_TESQuest

// @f4 0x1413bd8f0
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_BGSDebugBindings {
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
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction)(void* vm, uint32_t stackID, void* base, bool first);

// src: reasoned name (calls the static native function pointer with no base object and one argument, then resets the result to none)
bool CallNativeFunction(void* stack, NativeFunction function, bool first, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    function(vm, stackID, 0, first);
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
    return true;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_BGSDebugBindings

// @f4 0x1413bda40
namespace ns_BSScript_NativeFunction3_StubHandler_CallStub_StaticFunctionTag_BSFixedString_1 {
// src: PC_PDB_2019 0x1413bda40
typedef bool (*StubFn)(void*, unsigned int, void*, BSFixedString const&, BSFixedString const&, unsigned int);
namespace BSScript { class Variable; }
bool BSScript_NativeFunction3_StubHandler_CallStub_StaticFunctionTag_BSFixedString_1(void*, StubFn, BSFixedString const&, BSFixedString const&, unsigned int, void*, unsigned int, BSScript::Variable&);
namespace BSScript {
class TypeInfo {
public:
    union { unsigned __int64 raw; struct { unsigned int type; unsigned int reserved; }; };
    enum RawType { RT_Int = 5 };
    RawType GetRawType() const;
};
class Variable {
public:
    TypeInfo VarType;
    unsigned __int64 uiValue;
private:
    void Cleanup();
    friend bool ns_BSScript_NativeFunction3_StubHandler_CallStub_StaticFunctionTag_BSFixedString_1::BSScript_NativeFunction3_StubHandler_CallStub_StaticFunctionTag_BSFixedString_1(void*, StubFn, BSFixedString const&, BSFixedString const&, unsigned int, void*, unsigned int, BSScript::Variable&);
};
}
bool BSScript_NativeFunction3_StubHandler_CallStub_StaticFunctionTag_BSFixedString_1(void* formal, StubFn apStub, BSFixedString const& p1,
    BSFixedString const& p2, unsigned int p3, void* apVM, unsigned int auiStackID,
    BSScript::Variable& arRetValue)
{
    bool b = apStub(apVM, auiStackID, 0, p1, p2, p3);
    BSScript::TypeInfo ti;
    ti.raw = 0;
    ti.type = BSScript::TypeInfo::RT_Int;
    BSScript::Variable var;
    var.VarType = ti;
    var.uiValue = 0;
    unsigned __int64 result = (var.VarType.GetRawType() == BSScript::TypeInfo::RT_Int)
                            ? (b ? 1 : 0) : var.uiValue;
    unsigned __int64 oldType = arRetValue.VarType.raw;
    arRetValue.VarType.raw = var.VarType.raw;
    unsigned __int64 oldValue = arRetValue.uiValue;
    var.VarType.raw = oldType;
    var.uiValue = oldValue;
    arRetValue.uiValue = result;
    var.Cleanup();
    return true;
}
}   // namespace ns_BSScript_NativeFunction3_StubHandler_CallStub_StaticFunctionTag_BSFixedString_1

// @f4 0x1413bdaf0
namespace ns_BSScript_TypeTraits_BSScript_Object_ExtractFromVariable {
struct Ret {
    void* m_value;
};

extern "C" void* BSScript_Variable_AsObjectReference();
void* BSScript_TypeTraits_BSScript_Object_ExtractFromVariable() { return *(void**)((char*)BSScript_Variable_AsObjectReference() + 0x0); }
}   // namespace ns_BSScript_TypeTraits_BSScript_Object_ExtractFromVariable

// @f4 0x1413bdb10
namespace ns_BSScript_TypeTraits_TESQuest_ExtractFromVariable {
struct ScriptObjectRef {
    void* obj;
};

struct HandlePolicy {
    virtual void Slot0();
    virtual bool IsHandleObjectAvailable(uint32_t typeId, uint64_t handle);
    virtual void Slot2();
    virtual bool HandleIsType(uint64_t handle);
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void* GetObjectForHandle(uint32_t typeId, uint64_t handle);
};

extern HandlePolicy* BSScript_Object_pHandlePolicy;
extern uint32_t BSScript_TypeInfo_GetRawType(const void* var);
extern ScriptObjectRef* BSScript_Variable_AsObjectReference(const void* var);
extern uint64_t BSScript_Object_GetHandle(void* obj);

static inline bool IsObjectType(const void* var) {
    return BSScript_TypeInfo_GetRawType(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x93)
void* BSScript_TypeTraits_TESQuest_ExtractFromVariable(const void* var) {
    void* result = 0;
    bool valid = IsObjectType(var);
    if (valid) {
        void* obj = BSScript_Variable_AsObjectReference(var)->obj;
        if (obj) {
            valid = BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(0x50u, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(var)->obj;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->HandleIsType(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0x50u, handle);
            }
        }
    }
    return result;
}
}   // namespace ns_BSScript_TypeTraits_TESQuest_ExtractFromVariable

// @f4 0x1413bdbd0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_32cb6b89_GetErrorMsg {
struct BSStringPool {
    struct Entry; // src: PDB 1.10.155
};

struct BSStringT_char_1024 { // src: PDB 1.10.155
    char buffer[1024];
    char* pString;
    unsigned int sLen;
    unsigned int sMaxLen;
};

struct CachedErrorMessageImpl_lambda_65ce { // src: PDB 1.10.155
    void* vtable;
    BSStringPool::Entry** Functor; // src: PDB 1.10.155 (offset 0x8, double pointer)
    BSFixedString sCachedValue; // src: PDB 1.10.155 (offset 0x10)
};

// Callee declarations
extern "C" void BSFixedString_ctor_char(BSFixedString* dest, const void* src);
extern "C" void BSFixedString_operator_shl(BSFixedString* dest, const char* src);
extern "C" void BSFixedString_operator_assign(BSFixedString* dest, const BSFixedString* src);
extern "C" BSStringPool::Entry* BSFixedString_QString(BSStringPool::Entry* str);
extern "C" void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(BSStringT_char_1024* dest, const char* format, BSStringPool::Entry* arg);
extern "C" __int64 atexit_atonexit(void (*func)(void));
extern "C" void atexit_BSFixedString_QEmptyString_empty(void);

// Globals (from DECLS.txt)
extern const unsigned char str_empty[];
extern const char str_Script_s_does_not_exist_ignoring_profili[];
extern unsigned __int64 BSFixedString_QEmptyString_empty;
extern unsigned int BSFixedString_QEmptyString_local_static_guard;

// BSScript_Internal_CachedErrorMessageImpl_lambda_32cb6b89_GetErrorMsg: GetErrorMsg // src: PDB 1.10.155
void BSScript_Internal_CachedErrorMessageImpl_lambda_32cb6b89_GetErrorMsg(CachedErrorMessageImpl_lambda_65ce* self, BSFixedString* arMessage) {
    const char* pString = (char*)&str_empty;

    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1u;
        BSFixedString_ctor_char((BSFixedString*)&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }

    if (self->sCachedValue.pData == (void*)BSFixedString_QEmptyString_empty) {
        BSStringT_char_1024 v6;
        v6.pString = nullptr;
        v6.sLen = 0u;

        BSStringPool::Entry* pTypeName = *self->Functor;
        BSStringPool::Entry* v5 = BSFixedString_QString(pTypeName);
        BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&v6, str_Script_s_does_not_exist_ignoring_profili, v5);

        if (v6.pString != nullptr)
            pString = v6.pString;

        BSFixedString_operator_shl(&self->sCachedValue, pString);
    }

    BSFixedString_operator_assign(arMessage, &self->sCachedValue);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_32cb6b89_GetErrorMsg

// @f4 0x1413bdca0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_68a6c319_GetErrorMsg {
struct BSStringPool {
    struct Entry; // src: PDB 1.10.155
};

struct BSStringT_char_1024 { // src: PDB 1.10.155
    char buffer[1024];
    char* pString;
    unsigned int sLen;
    unsigned int sMaxLen;
};

struct CachedErrorMessageImpl_lambda_65ce { // src: PDB 1.10.155
    void* vtable;
    BSStringPool::Entry** Functor; // src: PDB 1.10.155 (offset 0x8, double pointer)
    BSFixedString sCachedValue; // src: PDB 1.10.155 (offset 0x10)
};

// Callee declarations
extern "C" void BSFixedString_ctor_char(BSFixedString* dest, const void* src);
extern "C" void BSFixedString_operator_shl(BSFixedString* dest, const char* src);
extern "C" void BSFixedString_operator_assign(BSFixedString* dest, const BSFixedString* src);
extern "C" BSStringPool::Entry* BSFixedString_QString(BSStringPool::Entry* str);
extern "C" void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(BSStringT_char_1024* dest, const char* format, BSStringPool::Entry* arg);
extern "C" __int64 atexit_atonexit(void (*func)(void));
extern "C" void atexit_BSFixedString_QEmptyString_empty(void);

// Globals (from DECLS.txt)
extern const unsigned char str_empty[];
extern const char str_Script_s_is_not_valid_ignoring_profiling[];
extern unsigned __int64 BSFixedString_QEmptyString_empty;
extern unsigned int BSFixedString_QEmptyString_local_static_guard;

// BSScript_Internal_CachedErrorMessageImpl_lambda_68a6c319_GetErrorMsg: GetErrorMsg // src: PDB 1.10.155
void BSScript_Internal_CachedErrorMessageImpl_lambda_68a6c319_GetErrorMsg(CachedErrorMessageImpl_lambda_65ce* self, BSFixedString* arMessage) {
    const char* pString = (char*)&str_empty;

    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1u;
        BSFixedString_ctor_char((BSFixedString*)&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }

    if (self->sCachedValue.pData == (void*)BSFixedString_QEmptyString_empty) {
        BSStringT_char_1024 v6;
        v6.pString = nullptr;
        v6.sLen = 0u;

        BSStringPool::Entry* pTypeName = *self->Functor;
        BSStringPool::Entry* v5 = BSFixedString_QString(pTypeName);
        BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&v6, str_Script_s_is_not_valid_ignoring_profiling, v5);

        if (v6.pString != nullptr)
            pString = v6.pString;

        BSFixedString_operator_shl(&self->sCachedValue, pString);
    }

    BSFixedString_operator_assign(arMessage, &self->sCachedValue);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_68a6c319_GetErrorMsg

// @f4 0x1413bdd70
namespace ns_BSScript_TypeTraits_BSScript_Object_GetFromStackFrame {
char* BSScript_Stack_GetStackFrameVariable(char*, char*, uint32_t, uint32_t);
char* BSScript_Variable_AsObjectReference(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSScript_TypeTraits_BSScript_Object_GetFromStackFrame(char* arg0, uint32_t arg1, uint32_t arg2)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x38));
    if (arg1 < value1) {
        char* value2 = *reinterpret_cast<char**>(arg0);
        char* result3 = BSScript_Stack_GetStackFrameVariable(value2, arg0, arg1, arg2);
        char* result4 = BSScript_Variable_AsObjectReference(result3);
        char* value5 = *reinterpret_cast<char**>(result4);
        return value5;
    }
    return 0;
}
}   // namespace ns_BSScript_TypeTraits_BSScript_Object_GetFromStackFrame

// @f4 0x1413bddb0
namespace ns_BSScript_TypeTraits_TESQuest_GetFromStackFrame {
// Looks up element a_index (when in range) through BSScript_Stack_GetStackFrameVariable and passes the result with a_arg to
// BSScript_TypeTraits_TESQuest_ExtractFromVariable; out-of-range indices give null.

struct ElementTable;

void* BSScript_Stack_GetStackFrameVariable(void* a_owner, ElementTable* a_table, uint32_t a_index, uint32_t a_flags);
void* BSScript_TypeTraits_TESQuest_ExtractFromVariable(void* a_element, void* a_arg);

struct ElementTable
{
	void* BSScript_TypeTraits_TESQuest_GetFromStackFrame(uint32_t a_index, uint32_t a_flags, void* a_arg);

	void* owner;      // 00
	uint64_t unk08;   // 08
	uint64_t unk10;   // 10
	uint64_t unk18;   // 18
	uint64_t unk20;   // 20
	uint64_t unk28;   // 28
	uint64_t unk30;   // 30
	uint32_t count;   // 38
};

void* ElementTable::BSScript_TypeTraits_TESQuest_GetFromStackFrame(uint32_t a_index, uint32_t a_flags, void* a_arg)
{
	if (a_index < count)
		return BSScript_TypeTraits_TESQuest_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(owner, this, a_index, a_flags), a_arg);
	return 0;
}
}   // namespace ns_BSScript_TypeTraits_TESQuest_GetFromStackFrame

// @f4 0x1413bddf0
namespace ns_BSScript_NativeFunction0_HasStub_BSFixedString {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_HasStub_BSFixedString(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction0_HasStub_BSFixedString

// @f4 0x1413bde00
namespace ns_BSScript_NativeFunction1_HasStub_StaticFunctionTag_Object {
struct Object
{
    bool BSScript_NativeFunction1_HasStub_StaticFunctionTag_Object() const;

    uint8_t unk00[0x50];
    void*   unk50; // 0x50
};

// Whether the pointer at 0x50 is set.
bool Object::BSScript_NativeFunction1_HasStub_StaticFunctionTag_Object() const
{
    return unk50 != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_HasStub_StaticFunctionTag_Object

// @f4 0x1413bde10
namespace ns_BSScript_NativeFunction1_HasStub_StaticFunctionTag_TESObjectREFR {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_HasStub_StaticFunctionTag_TESObjectREFR(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_HasStub_StaticFunctionTag_TESObjectREFR

// @f4 0x1413bde20
namespace ns_BSScript_NativeFunction1_HasStub_TESQuest {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_HasStub_TESQuest(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_HasStub_TESQuest

// @f4 0x1413bde30
namespace ns_BSScript_NativeFunction1_BSScript_StaticFunctionTag_void_bool_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_BSScript_StaticFunctionTag_void_bool_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_BSScript_StaticFunctionTag_void_bool_HasStub

// @f4 0x1413bde40
namespace ns_BSScript_NativeFunction1_HasStub_bool_BSFixedString {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_HasStub_bool_BSFixedString(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_HasStub_bool_BSFixedString

// @f4 0x1413bde50
namespace ns_BSScript_NativeFunction2_HasStub_StaticFunctionTag_BSFixedString_uint {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_HasStub_StaticFunctionTag_BSFixedString_uint(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_HasStub_StaticFunctionTag_BSFixedString_uint

// @f4 0x1413bde60
namespace ns_BSScript_NativeFunction2_HasStub_StaticFunctionTag_Object {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_HasStub_StaticFunctionTag_Object(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_HasStub_StaticFunctionTag_Object

// @f4 0x1413bde70
namespace ns_BSScript_NativeFunction3_HasStub_StaticFunctionTag_uint {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction3_HasStub_StaticFunctionTag_uint(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction3_HasStub_StaticFunctionTag_uint

// @f4 0x1413bde80
namespace ns_BGSLocAlias_IsLocAlias_BGSDebugBindings {
// Returns its argument when the object reached through the third virtual slot
// refers to the shared target, and null otherwise.
// src: no string or fourcc is loaded here and the pack gives no class/owner;
// the body only makes one vtable-slot call and compares one global, so the
// class name is unknown and the placeholder is kept.

struct Ref
{
    uint64_t field0;
};

extern uint64_t BGSLocAlias_Type;

struct Node
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual Ref* query();
};

Node* BGSLocAlias_IsLocAlias_BGSDebugBindings(Node* node)
{
    Node* result = 0;
    if (node != 0)
    {
        Ref* ref = node->query();
        if (ref->field0 == BGSLocAlias_Type)
            result = node;
    }
    return result;
}
}   // namespace ns_BGSLocAlias_IsLocAlias_BGSDebugBindings

// @f4 0x1413bdec0
namespace ns_GameVM_LogMessage {
struct ErrorLogger
{
    const void* dispatch;
};
struct StringReference
{
    const void* entry;
};

struct CachedMessage
{
    const void* dispatch;
    const char* text;
    StringReference cachedText;
};

struct ScriptContext
{
    uint8_t executionState[0x130];
    ErrorLogger logger;
};

extern const void* BSScript_Internal_CachedErrorMessageImpl_char_vftable[];

void BSScript_ICachedErrorMessage_ctor(CachedMessage* message);
void BSScript_ICachedErrorMessage_dtor(CachedMessage* message);
void BSFixedString_ctor(StringReference* string);
void BSFixedString_dtor(StringReference* string);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(ErrorLogger* logger, CachedMessage* message, uint32_t severity);

void GameVM_LogMessage(ScriptContext* context, const char* text, uint32_t severity)
{
    CachedMessage message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.text = text;
    message.dispatch = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    BSFixedString_ctor(&message.cachedText);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(&context->logger, &message, severity);
    BSFixedString_dtor(&message.cachedText);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_GameVM_LogMessage

// @f4 0x1413bdf40
namespace ns_BSScript_NativeFunction0_MarshallAndDispatch_BSFixedString {
class BSFixedString;
namespace BSScript {
struct StaticFunctionTag;
}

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
bool BSScript_NativeFunction0_StubHandler_CallStub_BSFixedString(BSScript::Variable& baseValue, BSScript::NativeFunction0<BSScript::StaticFunctionTag, BSFixedString>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    return BSScript_NativeFunction0_StubHandler_CallStub_BSFixedString(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<BSScript::StaticFunctionTag, BSFixedString>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_MarshallAndDispatch_BSFixedString

// @f4 0x1413bdfa0
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_StaticFunctionTag_Object {
namespace BSScript {

class Object;
struct StaticFunctionTag;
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
BSScript::Object** BSScript_Variable_AsObjectReference(const BSScript::Variable* var);
bool BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_Object(BSScript::Variable& baseValue, void* callback, BSScript::Object* arg1, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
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
bool BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, BSScript::Object*>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    BSScript::Object* arg1 = 0 < frame.size ? *BSScript_Variable_AsObjectReference(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page)) : nullptr;
    return BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_Object(baseValue, callback, arg1, vm, stackID, result);
}
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_StaticFunctionTag_Object

// @f4 0x1413be040
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_StaticFunctionTag_TESObjectREFR {
class TESObjectREFR;
namespace BSScript {
struct StaticFunctionTag;
}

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
TESObjectREFR* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_TESObjectREFR_1(BSScript::Variable& baseValue, BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, TESObjectREFR*>::Callback callback, TESObjectREFR* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page), vm) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_TESObjectREFR_1(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<BSScript::StaticFunctionTag, void, TESObjectREFR*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_StaticFunctionTag_TESObjectREFR

// @f4 0x1413be0e0
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_StaticFunctionTag_TESQuest {
class TESQuest;
namespace BSScript {
struct StaticFunctionTag;
}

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
TESQuest* BSScript_TypeTraits_TESQuest_ExtractFromVariable(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_TESQuest(BSScript::Variable& baseValue, BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, TESQuest*>::Callback callback, TESQuest* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? BSScript_TypeTraits_TESQuest_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page), vm) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_TESQuest(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<BSScript::StaticFunctionTag, void, TESQuest*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_StaticFunctionTag_TESQuest

// @f4 0x1413be180
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_BGSDebugBindings {
namespace BSScript {
struct StaticFunctionTag;
}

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

bool BSScript_NativeFunction1_StubHandler_CallStub_BGSDebugBindings(BSScript::Variable& baseValue, BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, bool>::Callback callback, bool arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the arguments from the caller's stack frame and calls the native function with them.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? UnpackBool(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page)) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_BGSDebugBindings(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<BSScript::StaticFunctionTag, void, bool>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_BGSDebugBindings

// @f4 0x1413be230
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_StaticFunctionTag_bool_BSFixedString {
struct BSFixedString {
    uint64_t field_00;
};

struct NativeFunctionOwner {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    uint64_t field_40;
    uint64_t field_48;
    void* handler;
};

struct ArgumentBlock {
    void* object;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint32_t count;
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(BSFixedString* name, const char* text);
void atexit_atonexit(void (*function)());
int32_t BSScript_Stack_GetPageForFrame(void* object, ArgumentBlock* block);
void* BSScript_Stack_GetStackFrameVariable(void* object, ArgumentBlock* block, int32_t zero, int32_t value);
void* BSScript_Variable_AsStringReference(void* object);
uint64_t BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_bool_BSFixedString_1(void* first, void* handler, void* name, void* second, int32_t flag, void* last);

uint64_t BSScript_NativeFunction1_MarshallAndDispatch_StaticFunctionTag_bool(NativeFunctionOwner* owner, void* first, void* second, int32_t flag, void* last, ArgumentBlock* block)
{
    int32_t value = BSScript_Stack_GetPageForFrame(block->object, block);
    BSFixedString* name;
    if (block->count > 0) {
        name = static_cast<BSFixedString*>(BSScript_Variable_AsStringReference(BSScript_Stack_GetStackFrameVariable(block->object, block, 0, value)));
    } else {
        if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
            atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
        }
        name = &BSFixedString_QEmptyString_empty;
    }
    return BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_bool_BSFixedString_1(first, owner->handler, name, second, flag, last);
}
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_StaticFunctionTag_bool_BSFixedString

// @f4 0x1413be300
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_BGSDebugBindings {
struct Record {
    void* manager;
    uint8_t unk08[0x30];
    uint32_t count;
};

struct Item {
    uint64_t unk00;
    int32_t value;
};

struct Context {
    uint8_t unk00[0x50];
    void* unk50;
};

struct Object {
    void* data;
};

extern "C" uint32_t BSFixedString_QEmptyString_local_static_guard;
extern "C" Object BSFixedString_QEmptyString_empty;
extern "C" const char str_empty[];
extern "C" uint8_t atexit_BSFixedString_QEmptyString_empty_address;

uint32_t BSScript_Stack_GetPageForFrame(void* manager, Record* record);
void* BSScript_Stack_GetStackFrameVariable(void* manager, Record* record, int kind, uint32_t index);
void* BSScript_Variable_AsStringReference(void* item);
void atexit_atonexit(uint8_t*);
int BSScript_TypeInfo_GetRawType(void*);
uint32_t BSScript_NativeFunction2_StubHandler_CallStub_BGSDebugBindings(void* target, void* field, Object* name, int32_t value, void* arg3, uint32_t arg4, void* arg5);
void BSFixedString_ctor_char(Object* str, const char* text);

uint32_t BSScript_NativeFunction2_MarshallAndDispatch_BGSDebugBindings(Context* context, void* target, void* arg3, uint32_t arg4, void* arg5, Record* record)
{
    uint32_t index = BSScript_Stack_GetPageForFrame(record->manager, record);

    Object* name;
    if (record->count > 0) {
        void* item = BSScript_Stack_GetStackFrameVariable(record->manager, record, 0, index);
        name = (Object*)BSScript_Variable_AsStringReference(item);
    } else {
        name = &BSFixedString_QEmptyString_empty;
        if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            BSFixedString_ctor_char(name, str_empty);
            atexit_atonexit((uint8_t*)&atexit_BSFixedString_QEmptyString_empty_address);
        }
    }

    int32_t value;
    if (record->count > 1) {
        Item* item = (Item*)BSScript_Stack_GetStackFrameVariable(record->manager, record, 1, index);
        if (BSScript_TypeInfo_GetRawType((void*)item) == 3) {
            int32_t raw = item->value;
            value = raw < 0 ? 0 : raw;
        } else {
            value = 0;
        }
    } else {
        value = 0;
    }

    return BSScript_NativeFunction2_StubHandler_CallStub_BGSDebugBindings(target, context->unk50, name, value, arg3, arg4, arg5);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_BGSDebugBindings

// @f4 0x1413be420
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_StaticFunctionTag_Object {
extern unsigned int BSScript_Stack_GetPageForFrame(void* context, void* arguments);
extern void* BSScript_Stack_GetStackFrameVariable(void* context, void* arguments, unsigned int index, unsigned int type);
extern void* BSScript_Variable_AsStringReference(void* argument);
extern void** BSScript_Variable_AsObjectReference(void* argument);
extern unsigned int BSFixedString_QEmptyString_local_static_guard;
extern void* BSFixedString_QEmptyString_empty;
extern const char str_empty[];
extern void BSFixedString_ctor_char(void* string, const char* text);
extern void atexit_BSFixedString_QEmptyString_empty();
extern int atexit_atonexit(void (*callback)());
extern bool BSScript_NativeFunction2_StubHandler_CallStub_StaticFunctionTag_Object(void* target, void* owner, void* name, void* object, void* context, unsigned int flags, void* result);
// src: reasoned name; unwraps optional string and object arguments for a native call.
bool InvokeNativeWithOptionalNameAndObject(void* self, void* target, void* context,
    unsigned int flags, void* result, void* arguments)
{
    char* values = static_cast<char*>(arguments);
    unsigned int type = BSScript_Stack_GetPageForFrame(*static_cast<void**>(arguments), arguments);
    void* name;
    if (*reinterpret_cast<unsigned int*>(values + 0x38) > 0) {
        void* argument = BSScript_Stack_GetStackFrameVariable(*static_cast<void**>(arguments), arguments, 0, type);
        name = BSScript_Variable_AsStringReference(argument);
    } else {
        name = &BSFixedString_QEmptyString_empty;
        if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, str_empty);
            atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
        }
    }
    void* object;
    if (*reinterpret_cast<unsigned int*>(values + 0x38) > 1) {
        void* argument = BSScript_Stack_GetStackFrameVariable(*static_cast<void**>(arguments), arguments, 1, type);
        object = *BSScript_Variable_AsObjectReference(argument);
    } else {
        object = 0;
    }
    return BSScript_NativeFunction2_StubHandler_CallStub_StaticFunctionTag_Object(target, *reinterpret_cast<void**>(static_cast<char*>(self) + 0x50),
        name, object, context, flags, result);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_StaticFunctionTag_Object

// @f4 0x1413be530
namespace ns_BSScript_NativeFunction3_MarshallAndDispatch_StaticFunctionTag_BSFixedString {
struct BSFixedString { const char* data; };

struct Variable {
    uint64_t type;
    union {
        int32_t intVal;
        uint8_t boolVal;
        uint64_t raw;
    };
};

struct StackFrame {
    void* parent;
    uint8_t pad8[0x30];
    uint32_t size;
};

struct NativeFunction {
    uint8_t pad0[0x50];
    void* callback;

    bool MarshallAndDispatch(
        Variable& self,
        void* vm,
        uint32_t stackId,
        Variable& outResult,
        const StackFrame& frame) const;
};

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(void* parent, const StackFrame* frame);
const Variable* BSScript_Stack_GetStackFrameVariable(void* parent, const StackFrame* frame, uint32_t idx, uint32_t baseIdx);
extern BSFixedString BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern const char str_empty;
extern void (*atexit_BSFixedString_QEmptyString_empty_address)();
const BSFixedString* BSScript_Variable_AsStringReference(const Variable* var);
void BSFixedString_ctor_char(BSFixedString* dst, const char* src);
int atexit_atonexit(void (*fn)());
uint32_t BSScript_TypeInfo_GetRawType(const Variable* var);
bool BSScript_NativeFunction3_StubHandler_CallStub_StaticFunctionTag_BSFixedString_1(Variable* self, void* callback, const BSFixedString* a0, const BSFixedString* a1, uint32_t a2, void* vm, uint32_t stackId, Variable* outResult);
}

static inline const BSFixedString* UnpackString(const StackFrame& frame, uint32_t idx, uint32_t baseIdx) {
    if (idx < frame.size) {
        return BSScript_Variable_AsStringReference(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, idx, baseIdx));
    }
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(reinterpret_cast<void (*)()>(&atexit_BSFixedString_QEmptyString_empty_address));
    }
    return &BSFixedString_QEmptyString_empty;
}

static inline uint32_t UnpackUInt(const StackFrame& frame, uint32_t idx, uint32_t baseIdx) {
    if (idx < frame.size) {
        const Variable* v = BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, idx, baseIdx);
        if (BSScript_TypeInfo_GetRawType(v) == 3) {
            int32_t raw = v->intVal;
            return raw < 0 ? 0 : static_cast<uint32_t>(raw);
        }
    }
    return 0;
}

// Marshals script arguments from the stack frame and dispatches to the native function stub.
// src: PC_PDB_2019 0x1413be530
bool NativeFunction::MarshallAndDispatch(
    Variable& self,
    void* vm,
    uint32_t stackId,
    Variable& outResult,
    const StackFrame& frame) const
{
    uint32_t baseIdx = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    const BSFixedString* a0 = UnpackString(frame, 0, baseIdx);
    const BSFixedString* a1 = UnpackString(frame, 1, baseIdx);
    uint32_t a2 = UnpackUInt(frame, 2, baseIdx);
    return BSScript_NativeFunction3_StubHandler_CallStub_StaticFunctionTag_BSFixedString_1(&self, this->callback, a0, a1, a2, vm, stackId, &outResult);
}
}   // namespace ns_BSScript_NativeFunction3_MarshallAndDispatch_StaticFunctionTag_BSFixedString

// @f4 0x1413bea10
namespace ns_BSTSingletonImplicit_GameScript_LatentPlayerMover_QInstance {
extern long BSTSingletonImplicit_GameScript_LatentPlayerMover_QInstance_initBarrier;
extern unsigned int BSTSingletonImplicit_local_static_guard_GameScript;
extern const void* GameScript_LatentPlayerMover_vftable;
void atexit_BSTSingletonImplicit_instance_GameScript();

class BSPrecisionTimer
{
public:
    static void Initialize() throw();
};

namespace GameScript
{
namespace
{
    class LatentPlayerMover : public BSPrecisionTimer
    {
    public:
        LatentPlayerMover()
            : m_vftable(&GameScript_LatentPlayerMover_vftable)
            , m_pUnk08(0)
            , m_pUnk10(0)
            , m_pUnk18(0)
            , m_iUnk20(0)
            , m_bUnk24(false)
        {
            Initialize();
        }

    private:
        const void* m_vftable;  // 0x00
        void* m_pUnk08;         // 0x08
        void* m_pUnk10;         // 0x10
        void* m_pUnk18;         // 0x18
        int m_iUnk20;           // 0x20
        bool m_bUnk24;          // 0x24
    };
}
}

extern GameScript::LatentPlayerMover BSTSingletonImplicit_GameScript_LatentPlayerMover_QInstance_instance;

// src: PC_PDB_2019 0x1413bea10
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance()
    {
        long& initBarrier = BSTSingletonImplicit_GameScript_LatentPlayerMover_QInstance_initBarrier;

        long state = initBarrier;
        if (state != 2)
        {
            state = _InterlockedCompareExchange(&initBarrier, 1, 0);
            if (state == 1)
            {
                unsigned int spin = 0;
                for (;;)
                {
                    if (spin < 10000)
                    {
                        ++spin;
                        Sleep(0);
                    }
                    else
                        Sleep(1);
                    const long newState = initBarrier;
                    state = newState;
                    if (newState != 1)
                        break;
                }
            }
        }

        if ((BSTSingletonImplicit_local_static_guard_GameScript & 1) == 0)
        {
            BSTSingletonImplicit_local_static_guard_GameScript |= 1;
            new (&BSTSingletonImplicit_GameScript_LatentPlayerMover_QInstance_instance) T();
            atexit(atexit_BSTSingletonImplicit_instance_GameScript);
        }

        if (state == 0)
        {
            _mm_mfence();
            initBarrier = 2;
        }
        return BSTSingletonImplicit_GameScript_LatentPlayerMover_QInstance_instance;
    }
};

template class BSTSingletonImplicit<GameScript::LatentPlayerMover>;
}   // namespace ns_BSTSingletonImplicit_GameScript_LatentPlayerMover_QInstance

// @f4 0x1413beb00
namespace ns_BSScript_TypeTraits_BSScript_Object_QTypeInfo {
struct RefCountedEntry
{
	void** vtable;
	long refCount;
};

struct ObjectTypeInfo;

struct SmartPointer
{
	RefCountedEntry* ptr;
};

struct TypeInfo
{
	uint64_t data;
};

struct VirtualMachineVTable
{
	void (*pad00[8])();
	bool (*GetObjectTypeInfo)(void* vm, void* type, SmartPointer* out);
};

struct VirtualMachine
{
	VirtualMachineVTable* vtable;
};

extern uint8_t sBaseObjectNameC_BGSDebugBindings;

extern "C" TypeInfo* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(TypeInfo* out, SmartPointer* ptr, bool flag);

TypeInfo* BSScript_TypeTraits_BSScript_Object_QTypeInfo(TypeInfo* out, VirtualMachine* vm)
{
	SmartPointer pobjType;
	pobjType.ptr = nullptr;
	TypeInfo converted;
	TypeInfo constant;
	TypeInfo* value;

	if (vm->vtable->GetObjectTypeInfo(vm, &sBaseObjectNameC_BGSDebugBindings, &pobjType))
		value = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&converted, &pobjType, false);
	else
	{
		constant.data = 0;
		*reinterpret_cast<uint32_t*>(&constant) = 1;
		value = &constant;
	}

	*reinterpret_cast<uint64_t*>(out) = *reinterpret_cast<uint64_t*>(value);

	RefCountedEntry* held = pobjType.ptr;
	if (held != nullptr && _InterlockedDecrement(&held->refCount) == 0)
		reinterpret_cast<void (*)(RefCountedEntry*, int)>(held->vtable[0])(held, 1);

	return out;
}
}   // namespace ns_BSScript_TypeTraits_BSScript_Object_QTypeInfo

// @f4 0x1413bec80
namespace ns_BSScript_TypeTraits_TESQuest_TypeMatches {
extern "C" {
    int __fastcall BSScript_TypeInfo_GetRawType(void* obj);
    void** __fastcall BSScript_Variable_AsObjectReference(void* obj);
    void* __fastcall BSScript_Object_GetHandle(void* sub);
}

struct Mgr {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" Mgr* BSScript_Object_pHandlePolicy;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot(void* obj) {
    bool ok = (BSScript_TypeInfo_GetRawType(obj) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *BSScript_Variable_AsObjectReference(obj);
        if (sub && BSScript_Object_pHandlePolicy->Check(0x50, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSScript_TypeTraits_TESQuest_TypeMatches

// @f4 0x142ad8800
namespace ns_init_DEG_15_BGSDebugBindings {
extern float DEG_1_BGSDebugBindings;
extern float DEG_15_BGSDebugBindings;

// Derives one global setting from another at startup.
void init_DEG_15_BGSDebugBindings()
{
    DEG_15_BGSDebugBindings = DEG_1_BGSDebugBindings * 15.0f;
}
}   // namespace ns_init_DEG_15_BGSDebugBindings

// @f4 0x142ad8820
namespace ns_init_DEG_1_BGSDebugBindings {
extern float DEG_TO_RAD_BGSDebugBindings;
extern float DEG_1_BGSDebugBindings;

void init_DEG_1_BGSDebugBindings()
{
    DEG_1_BGSDebugBindings = DEG_TO_RAD_BGSDebugBindings;
}
}   // namespace ns_init_DEG_1_BGSDebugBindings

// @f4 0x142ad8840
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSDebugBindings {
extern unsigned char EmptyIdentifierSC_BGSDebugBindings[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSDebugBindings()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSDebugBindings, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSDebugBindings

// @f4 0x142ad88b0
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSDebugBindings {
extern float fHk2BSScaleSC_BGSDebugBindings;
extern float fBS2HkScaleSC_BGSDebugBindings;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSDebugBindings()
{
    fBS2HkScaleSC_BGSDebugBindings = 1.0f / fHk2BSScaleSC_BGSDebugBindings;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSDebugBindings

// @f4 0x142ad88d0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSDebugBindings {
extern float DEG_15_BGSDebugBindings;
extern float fMaxAngleToConsiderForwardC_BGSDebugBindings;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSDebugBindings()
{
    fMaxAngleToConsiderForwardC_BGSDebugBindings = DEG_15_BGSDebugBindings;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSDebugBindings

// @f4 0x142ad88f0
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSDebugBindings {
extern float DEG_15_BGSDebugBindings;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSDebugBindings;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSDebugBindings()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSDebugBindings = DEG_15_BGSDebugBindings;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSDebugBindings

// @f4 0x142ad8910
namespace ns_init_Movement_Constants_fSmallAngleS_BGSDebugBindings {
extern float DEG_1_BGSDebugBindings;
extern float fSmallAngleS_BGSDebugBindings;

void init_Movement_Constants_fSmallAngleS_BGSDebugBindings()
{
    fSmallAngleS_BGSDebugBindings = DEG_1_BGSDebugBindings;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSDebugBindings

// @f4 0x142ad8930
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSDebugBindings {
extern float DEG_1_BGSDebugBindings;
extern float fSmallAngleSpeedS_BGSDebugBindings;

void init_Movement_Constants_fSmallAngleSpeedS_BGSDebugBindings()
{
    fSmallAngleSpeedS_BGSDebugBindings = DEG_1_BGSDebugBindings;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSDebugBindings

// @f4 0x142ad8950
namespace ns_init_GameScript_kAliasDumpLogLock {
extern uint32_t kAliasDumpLogLock_uiLockCount;

void init_GameScript_kAliasDumpLogLock()
{
    kAliasDumpLogLock_uiLockCount = 0;
}
}   // namespace ns_init_GameScript_kAliasDumpLogLock

// @f4 0x142ad8960
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSDebugBindings {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSDebugBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSDebugBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSDebugBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSDebugBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSDebugBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSDebugBindings

// @f4 0x142ad8990
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSDebugBindings {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSDebugBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSDebugBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSDebugBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSDebugBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSDebugBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSDebugBindings

// @f4 0x142ad89c0
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSDebugBindings {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSDebugBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sSelfVarNameC_BGSDebugBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSDebugBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSDebugBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSDebugBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSDebugBindings

// @f4 0x142ad89f0
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSDebugBindings {
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSDebugBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sStateVarNameC_BGSDebugBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSDebugBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSDebugBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSDebugBindings);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSDebugBindings

// @f4 0x142ad8a20
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSDebugBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSDebugBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSDebugBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSDebugBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSDebugBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSDebugBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSDebugBindings

// @f4 0x142ad8a50
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSDebugBindings {
extern float fBS2HkScaleSC_BGSDebugBindings;
extern float vBS2HkScaleSC_BGSDebugBindings;
extern float vBS2HkScaleSC_m128_f32_1_BGSDebugBindings;
extern float vBS2HkScaleSC_m128_f32_2_BGSDebugBindings;

void init_bhkConvert_vBS2HkScaleSC_BGSDebugBindings()
{
	vBS2HkScaleSC_BGSDebugBindings = fBS2HkScaleSC_BGSDebugBindings;
	vBS2HkScaleSC_m128_f32_1_BGSDebugBindings = fBS2HkScaleSC_BGSDebugBindings;
	vBS2HkScaleSC_m128_f32_2_BGSDebugBindings = fBS2HkScaleSC_BGSDebugBindings;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSDebugBindings

// @f4 0x142ad8a80
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSDebugBindings {
extern float fHk2BSScaleSC_BGSDebugBindings;
extern float vHk2BSScaleSC_BGSDebugBindings;
extern float vHk2BSScaleSC_m128_f32_1_BGSDebugBindings;
extern float vHk2BSScaleSC_m128_f32_2_BGSDebugBindings;

void init_bhkConvert_vHk2BSScaleSC_BGSDebugBindings() {
    float v = fHk2BSScaleSC_BGSDebugBindings;
    vHk2BSScaleSC_BGSDebugBindings = v;
    vHk2BSScaleSC_m128_f32_1_BGSDebugBindings = v;
    vHk2BSScaleSC_m128_f32_2_BGSDebugBindings = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSDebugBindings

// @f4 0x142bf9380
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSDebugBindings {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSDebugBindings

// @f4 0x142bf9480
namespace ns_atexit_BSTSingletonImplicit_instance_GameScript {
extern "C" void* instance_pVM_pPtr;
extern "C" void* BSTSingletonImplicit_GameScript_LatentPlayerMover_QInstance_instance;
extern "C" void* GameScript_LatentPlayerMover_vftable;
extern "C" void* BSTEventSink_BGSActorCellEvent_vftable;

struct RefCounted {
    virtual void Destroy(int flag);
    volatile long refCount;
};

extern "C" void atexit_BSTSingletonImplicit_instance_GameScript()
{
    RefCounted* obj = static_cast<RefCounted*>(instance_pVM_pPtr);
    BSTSingletonImplicit_GameScript_LatentPlayerMover_QInstance_instance = &GameScript_LatentPlayerMover_vftable;
    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            obj->Destroy(1);
        }
    }
    BSTSingletonImplicit_GameScript_LatentPlayerMover_QInstance_instance = &BSTEventSink_BGSActorCellEvent_vftable;
}
}   // namespace ns_atexit_BSTSingletonImplicit_instance_GameScript

// @f4 0x142bf94d0
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSDebugBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSDebugBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSDebugBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSDebugBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSDebugBindings

// @f4 0x142bf94e0
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSDebugBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSDebugBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSDebugBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSDebugBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSDebugBindings

// @f4 0x142bf94f0
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSDebugBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSDebugBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSDebugBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSDebugBindings); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSDebugBindings

// @f4 0x142bf9500
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSDebugBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSDebugBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSDebugBindings() { BSFixedString_dtor(&sStateVarNameC_BGSDebugBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSDebugBindings

// @f4 0x142bf9510
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSDebugBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSDebugBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSDebugBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSDebugBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSDebugBindings
