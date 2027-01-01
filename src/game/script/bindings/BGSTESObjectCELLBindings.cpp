// Functions of game/script/bindings/BGSTESObjectCELLBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <cstdint>
#include <stdint.h>
#include <utility>
#include <new>
#include "shared/PapyrusVariable.h"
#include "shared/Form.h"
#include "MemoryManager.h"
#include "BSScript_ErrorLogger.h"
#include "enums/BSScript_TypeInfo_RawType.h"
#include "layout/BSResource_RHandleType_Entry_CpuBuffer.h"
#include "layout/BSTSmartPointer_IVirtualMachine.h"

// @f4 0x1413f7b70  game/script/bindings/BGSTESObjectCELLBindings.cpp:30
namespace ns_GameScript_mem_Cell_EnableFastTravel {
void TESObjectCELL_SetCantTravelFrom(char*, bool);

// src: PDB 1.10.155 (name); a short helper written out from its behaviour.
void GameScript_mem_Cell_EnableFastTravel(char* apVM, char* auiStackID, char* apSelf, uint8_t arg1)
{
    bool value1 = arg1 == 0;
    TESObjectCELL_SetCantTravelFrom(apSelf, value1);
}
}   // namespace ns_GameScript_mem_Cell_EnableFastTravel

// @f4 0x1413f7b90  game/script/bindings/BGSTESObjectCELLBindings.cpp:43
namespace ns_GameScript_mem_Cell_GetActorOwner {

Form* TESObjectCELL_GetOwner(void* key);

// GameScript_mem_Cell_GetActorOwner: looks up a form by its third argument and returns it only when its type is 0x2d.  src: reasoned name (placeholder kept)
Form* GameScript_mem_Cell_GetActorOwner(void* apVM, void* auiStackID, void* apSelf)
{
    Form* pretVal = 0;
    Form* powner = TESObjectCELL_GetOwner(apSelf);
    if (powner && powner->formType == 0x2d)
        pretVal = powner;
    return pretVal;
}
}   // namespace ns_GameScript_mem_Cell_GetActorOwner

// @f4 0x1413f7bc0  game/script/bindings/BGSTESObjectCELLBindings.cpp:60
namespace ns_GameScript_mem_Cell_GetFactionOwner {
struct Form
{
    char pad00[0x1a];
    uint8_t cFormType;
};

Form* TESObjectCELL_GetOwner(void* id);

Form* GameScript_mem_Cell_GetFactionOwner(void* apVM, void* auiStackID, void* apSelf)
{
    Form* pretVal = 0;
    Form* powner = TESObjectCELL_GetOwner(apSelf);
    if (powner && powner->cFormType == 0xe)
        pretVal = powner;
    return pretVal;
}
}   // namespace ns_GameScript_mem_Cell_GetFactionOwner

// @f4 0x1413f7bf0  game/script/bindings/BGSTESObjectCELLBindings.cpp:77
namespace ns_GameScript_mem_Cell_IsLoaded {
namespace BSScript { class IVirtualMachine; }
class TESObjectCELL;
class TES
{
public:
    bool IsCellLoaded(TESObjectCELL* apCell, bool abIncludeBuffered);
};
extern TES* tes;

namespace GameScript {

// src: STRING "IsLoaded" (native function of the script class Cell)
bool mem_Cell_IsLoaded(BSScript::IVirtualMachine*, unsigned int, TESObjectCELL* apSelf)
{
    return tes->IsCellLoaded(apSelf, false);
}

}
}   // namespace ns_GameScript_mem_Cell_IsLoaded

// @f4 0x1413f7c10  game/script/bindings/BGSTESObjectCELLBindings.cpp:89
namespace ns_GameScript_mem_Cell_Reset {
uint8_t TES_IsCellLoaded(char*, char*, uint32_t);
void GameScript_LogFormError_TESForm(char*, const char*, char*, uint32_t, uint32_t);
void TESObjectCELL_SetDetachTime_uint(char*, uint32_t, uint32_t);
extern char* tes;

// src: PDB 1.10.155 (name); a short helper written out from its behaviour.
void GameScript_mem_Cell_Reset(char* apVM, uint32_t auiStackID, char* apSelf)
{
    char* value1 = tes;
    uint8_t result2 = TES_IsCellLoaded(value1, apSelf, 0);
    if (result2 != 0) {
        GameScript_LogFormError_TESForm(apSelf, "is loaded or buffered to be loaded - resetting will be postponed and odd things may happen", apVM, auiStackID, BSScript::ErrorLogger::ERR_WARNING);
    }
    uint32_t value5 = auiStackID | 0xffffffff;
    TESObjectCELL_SetDetachTime_uint(apSelf, value5, 0);
}
}   // namespace ns_GameScript_mem_Cell_Reset

// @f4 0x1413f7c80  game/script/bindings/BGSTESObjectCELLBindings.cpp:111
extern "C" void TESObjectCELL_SetDataFogNear(void* self, uint32_t color);
extern "C" void TESObjectCELL_SetDataFogFar(void* self, uint32_t color);

static inline uint8_t ClampComponent(uint32_t value)
{
    return (uint8_t)(value > 255u ? 255u : value);
}

// src: PC_PDB_2019 0x1413f7c80
void GameScript_mem_Cell_SetFogColor(void* apVM, uint32_t auiStackID, void* apSelf,
                   uint32_t arg1, uint32_t arg2, uint32_t arg3,
                   uint32_t arg4, uint32_t arg5, uint32_t arg6)
{
    uint32_t firstColor = (uint32_t)ClampComponent(arg2) * 0x100;
    firstColor |= (uint32_t)ClampComponent(arg3) * 0x10000;
    firstColor |= ClampComponent(arg1);
    TESObjectCELL_SetDataFogNear(apSelf, firstColor);

    uint32_t secondColor = (uint32_t)ClampComponent(arg5) * 0x100;
    secondColor |= (uint32_t)ClampComponent(arg6) * 0x10000;
    secondColor |= ClampComponent(arg4);
    return TESObjectCELL_SetDataFogFar(apSelf, secondColor);
}

// @f4 0x1413f7d70  game/script/bindings/BGSTESObjectCELLBindings.cpp:146
struct VirtualObject {
  virtual void Unknown00();
  virtual void Unknown08();
  virtual void Unknown10();
  virtual void Unknown18();
  virtual void Unknown20();
  virtual void Unknown28();
  virtual void Unknown30();
  virtual bool RegisterObjectType(int value, const char *text);
};

void GameScript_BindTESObjectCELLTypeToScript(layout::BSTSmartPointer_IVirtualMachine* object) {
  VirtualObject *nested = reinterpret_cast<VirtualObject*>(object->pPtr);
  nested->RegisterObjectType(0x3f, "Cell");
}

// @f4 0x1413f7d90  game/script/bindings/BGSTESObjectCELLBindings.cpp:153
namespace ns_GameScript_BindTESObjectCELLToScript {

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

struct BSTTuple_BSFixedString_BSScript_TypeInfo
{
    const char* First;
    ScriptType Second;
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
    BSTTuple_BSFixedString_BSScript_TypeInfo* parameters;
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

struct IVirtualMachine
{
    virtual void Method00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Method08();
    virtual void Method09();
    virtual void Method10();
    virtual void Method11();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void Method22();
    virtual void Method23();
    virtual void CreateStruct();
    virtual void Method25();
    virtual void Method26();
    virtual void BindNativeMethod(NativeFunction* function);
    virtual void Method28();
    virtual void SetCallableFromTasklets(const char* scriptClass, const char* name, bool callable);
};

NativeFunction* BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(NativeFunction* function, const char* name, const char* scriptClass, bool isStatic,
                              uint32_t parameterCount);
extern const void* const BSScript_NativeFunction1_TESObjectCELL_void_bool_vftable[];
void GameScript_mem_Cell_EnableFastTravel();
NativeFunction* BSScript_NativeFunction0_TESObjectCELL_TESNPC_ctor(NativeFunction*, const char* name, const char* scriptClass, NativeCallback callback, IVirtualMachine*& machine);
void GameScript_mem_Cell_GetActorOwner();
NativeFunction* BSScript_NativeFunction0_TESObjectCELL_TESFaction_ctor(NativeFunction*, const char* name, const char* scriptClass, NativeCallback callback, IVirtualMachine*& machine);
void GameScript_mem_Cell_GetFactionOwner();
extern const void* const BSScript_NativeFunction0_TESObjectCELL_bool_vftable[];
void GameScript_BindTESObjectCELLToScript_mem_Cell_IsAttached_Cell_IsAttached();
void GameScript_BindTESObjectCELLToScript_mem_Cell_IsInterior_Cell_IsInterior();
void GameScript_mem_Cell_IsLoaded();
extern const void* const BSScript_NativeFunction0_TESObjectCELL_void_vftable[];
void GameScript_mem_Cell_Reset();
NativeFunction* BSScript_NativeFunction1_TESObjectCELL_void_TESNPC_ctor(NativeFunction*, const char* name, const char* scriptClass, NativeCallback callback, IVirtualMachine*& machine);
void GameScript_BindTESObjectCELLToScript_mem_Cell_SetActorOwner_Cell_SetActorOwner();
NativeFunction* BSScript_NativeFunction1_TESObjectCELL_void_TESFaction_ctor(NativeFunction*, const char* name, const char* scriptClass, NativeCallback callback, IVirtualMachine*& machine);
void GameScript_BindTESObjectCELLToScript_mem_Cell_SetFactionOwner_Cell_SetFactionOwner();
NativeFunction* BSScript_NativeFunction6_ctor_TESObjectCELL(NativeFunction*, const char* name, const char* scriptClass, NativeCallback callback, IVirtualMachine*& machine);
void GameScript_mem_Cell_SetFogColor();
extern const void* const BSScript_NativeFunction2_TESObjectCELL_void_float_float_vftable[];
void GameScript_mem_Cell_SetFogPlanes();
extern const void* const BSScript_NativeFunction1_TESObjectCELL_void_float_vftable[];
void GameScript_BindTESObjectCELLToScript_mem_Cell_SetFogPower_Cell_SetFogPower();
void GameScript_BindTESObjectCELLToScript_mem_Cell_SetPublic_Cell_SetPublic();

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
    function->parameters[0].Second = ScriptType(first);
    context.Leave();
    return function;
}

inline NativeFunction* NewFunction1(const char* name, const char* scriptClass, bool isStatic, NativeCallback callback,
                                    const void* dispatch, ScriptType::Kind result, ScriptType::Kind first)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? ConstructFunction1(function, name, scriptClass, isStatic, callback, dispatch, result, first) : 0;
}

typedef NativeFunction* (*ObjectFunctionConstructor)(NativeFunction* function, const char* name,
                                                     const char* scriptClass, NativeCallback callback,
                                                     IVirtualMachine*& machine);

inline NativeFunction* NewObjectFunction(ObjectFunctionConstructor construct, const char* name,
                                         const char* scriptClass, NativeCallback callback, IVirtualMachine*& machine)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? construct(function, name, scriptClass, callback, machine) : 0;
}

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
    function->parameters[0].Second = ScriptType(first);
    function->parameters[1].Second = ScriptType(second);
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

void GameScript_BindTESObjectCELLToScript(IVirtualMachine*& apVM)
{
    AllocationContext context;
    context.Enter(0x17);

    apVM->BindNativeMethod(NewFunction1("EnableFastTravel", "Cell", false, GameScript_mem_Cell_EnableFastTravel, BSScript_NativeFunction1_TESObjectCELL_void_bool_vftable, ScriptType::kNone, ScriptType::kBoolean));
    apVM->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction0_TESObjectCELL_TESNPC_ctor, "GetActorOwner", "Cell", GameScript_mem_Cell_GetActorOwner, apVM));
    apVM->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction0_TESObjectCELL_TESFaction_ctor, "GetFactionOwner", "Cell", GameScript_mem_Cell_GetFactionOwner, apVM));
    apVM->BindNativeMethod(NewFunction0("IsAttached", "Cell", false, GameScript_BindTESObjectCELLToScript_mem_Cell_IsAttached_Cell_IsAttached, BSScript_NativeFunction0_TESObjectCELL_bool_vftable, ScriptType::kBoolean));
    apVM->BindNativeMethod(NewFunction0("IsInterior", "Cell", false, GameScript_BindTESObjectCELLToScript_mem_Cell_IsInterior_Cell_IsInterior, BSScript_NativeFunction0_TESObjectCELL_bool_vftable, ScriptType::kBoolean));
    apVM->BindNativeMethod(NewFunction0("IsLoaded", "Cell", false, GameScript_mem_Cell_IsLoaded, BSScript_NativeFunction0_TESObjectCELL_bool_vftable, ScriptType::kBoolean));
    apVM->BindNativeMethod(NewFunction0("Reset", "Cell", false, GameScript_mem_Cell_Reset, BSScript_NativeFunction0_TESObjectCELL_void_vftable, ScriptType::kNone));
    apVM->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction1_TESObjectCELL_void_TESNPC_ctor, "SetActorOwner", "Cell", GameScript_BindTESObjectCELLToScript_mem_Cell_SetActorOwner_Cell_SetActorOwner, apVM));
    apVM->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction1_TESObjectCELL_void_TESFaction_ctor, "SetFactionOwner", "Cell", GameScript_BindTESObjectCELLToScript_mem_Cell_SetFactionOwner_Cell_SetFactionOwner, apVM));
    apVM->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction6_ctor_TESObjectCELL, "SetFogColor", "Cell", GameScript_mem_Cell_SetFogColor, apVM));
    apVM->BindNativeMethod(NewFunction2("SetFogPlanes", "Cell", false, GameScript_mem_Cell_SetFogPlanes, BSScript_NativeFunction2_TESObjectCELL_void_float_float_vftable, ScriptType::kNone, ScriptType::kFloat, ScriptType::kFloat));
    apVM->BindNativeMethod(NewFunction1("SetFogPower", "Cell", false, GameScript_BindTESObjectCELLToScript_mem_Cell_SetFogPower_Cell_SetFogPower, BSScript_NativeFunction1_TESObjectCELL_void_float_vftable, ScriptType::kNone, ScriptType::kFloat));
    apVM->BindNativeMethod(NewFunction1("SetPublic", "Cell", false, GameScript_BindTESObjectCELLToScript_mem_Cell_SetPublic_Cell_SetPublic, BSScript_NativeFunction1_TESObjectCELL_void_bool_vftable, ScriptType::kNone, ScriptType::kBoolean));

    context.Leave();
}
}   // namespace ns_GameScript_BindTESObjectCELLToScript

// @f4 0x1413f8570  game/script/bindings/BGSTESObjectCELLBindings.cpp:158
namespace ns_GameScript_BindTESObjectCELLToScript_mem_Cell_IsAttached_Cell_IsAttached {
struct TESObjectCELL
{
    unsigned char unknown[0x44];
    unsigned char cCellState;
};

bool GameScript_BindTESObjectCELLToScript_mem_Cell_IsAttached_Cell_IsAttached(void*, void*, const TESObjectCELL* apSelf)
{
    return apSelf->cCellState == 8;
}
}   // namespace ns_GameScript_BindTESObjectCELLToScript_mem_Cell_IsAttached_Cell_IsAttached

// @f4 0x1413f8580  game/script/bindings/BGSTESObjectCELLBindings.cpp:159
namespace ns_GameScript_BindTESObjectCELLToScript_mem_Cell_IsInterior_Cell_IsInterior {
struct Record
{
    unsigned char unknown[0x40];
    unsigned char value;
};

unsigned char GameScript_BindTESObjectCELLToScript_mem_Cell_IsInterior_Cell_IsInterior(void*, void*, const Record* apSelf)
{
    return (apSelf->value & 0x1u) != 0;
}
}   // namespace ns_GameScript_BindTESObjectCELLToScript_mem_Cell_IsInterior_Cell_IsInterior

// @f4 0x1413f8590  game/script/bindings/BGSTESObjectCELLBindings.cpp:162
namespace ns_GameScript_BindTESObjectCELLToScript_mem_Cell_SetActorOwner_Cell_SetActorOwner {
class TESNPC;
class TESObjectCELL;
void TESObjectCELL_SetCellOwnership(void*, void*);

void GameScript_BindTESObjectCELLToScript_mem_Cell_SetActorOwner_Cell_SetActorOwner(void*, void*, TESObjectCELL* apSelf, TESNPC* arg1)
{
    TESObjectCELL_SetCellOwnership(apSelf, arg1);
}
}   // namespace ns_GameScript_BindTESObjectCELLToScript_mem_Cell_SetActorOwner_Cell_SetActorOwner

// @f4 0x1413f85b0  game/script/bindings/BGSTESObjectCELLBindings.cpp:163
namespace ns_GameScript_BindTESObjectCELLToScript_mem_Cell_SetFactionOwner_Cell_SetFactionOwner {
class TESFaction;
class TESObjectCELL;
void TESObjectCELL_SetCellOwnership(void*, void*);

void GameScript_BindTESObjectCELLToScript_mem_Cell_SetFactionOwner_Cell_SetFactionOwner(void*, void*, TESObjectCELL* apSelf, TESFaction* arg1)
{
    TESObjectCELL_SetCellOwnership(apSelf, arg1);
}
}   // namespace ns_GameScript_BindTESObjectCELLToScript_mem_Cell_SetFactionOwner_Cell_SetFactionOwner

// @f4 0x1413f85d0  game/script/bindings/BGSTESObjectCELLBindings.cpp:166
namespace ns_GameScript_BindTESObjectCELLToScript_mem_Cell_SetFogPower_Cell_SetFogPower {
class TESObjectCELL;
// Same code as 0x1413f1340 (matched). Original: GameScript::BindTESObjectCELLToScript::mem_Cell_SetFogPower::Cell_SetFogPower

void TESObjectCELL_SetDataFogPower(void* a_target, float a_value);

void GameScript_BindTESObjectCELLToScript_mem_Cell_SetFogPower_Cell_SetFogPower(void* a_context, void* a_source, TESObjectCELL* apSelf, float arg1)
{
	TESObjectCELL_SetDataFogPower(apSelf, arg1);
}
}   // namespace ns_GameScript_BindTESObjectCELLToScript_mem_Cell_SetFogPower_Cell_SetFogPower

// @f4 0x1413f85f0  game/script/bindings/BGSTESObjectCELLBindings.cpp:167
void TESObjectCELL_SetPublic(void*, bool);

void GameScript_BindTESObjectCELLToScript_mem_Cell_SetPublic_Cell_SetPublic(void*, void*, void* apSelf, bool value)
{
    TESObjectCELL_SetPublic(apSelf, value);
}

// @f4 0x1413f8620  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSTESObjectCELLBindings_lambda_0e82ed1b_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool BGSTESObjectCELLBindings_lambda_0e82ed1b_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_CpuBuffer* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_BGSTESObjectCELLBindings_lambda_0e82ed1b_operator_call

// @f4 0x1413f86b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSTESObjectCELLBindings_lambda_c2207de8_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSTESObjectCELLBindings_lambda_c2207de8_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSTESObjectCELLBindings_lambda_c2207de8_operator_call

// @f4 0x1413f86d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSTESObjectCELLBindings_lambda_c2207de8_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool BGSTESObjectCELLBindings_lambda_c2207de8_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSTESObjectCELLBindings_lambda_c2207de8_helper_func_cdecl

// @f4 0x1413f8ba0  bsscript/bsscripttypetraitsobject.inl:21
namespace ns_BSScript_Internal_BindCObject_TESNPC_BGSTESObjectCELLBindings {
// src: reasoned from the code. Reference-counted payload: the vtable pointer sits at +0,
// the atomic reference count at +0x08 and the value the source validates at +0x10.
struct ObjectTypeInfo {
    virtual ~ObjectTypeInfo();
    volatile long references;   // +0x08
    int pad0c;
    void* sName;                // +0x10
};

// src: reasoned from the code. The owner's link keeps the payload pointer at +0x08.
struct PayloadLink {
    void* unk00;
    ObjectTypeInfo* payload;           // +0x08
};

// src: reasoned from the code. Resolver: slot 1 accepts an id plus a payload handle,
// slot 6 returns the default handle, slot 7 resolves a payload id (0x2B here).
struct IObjectHandlePolicy {
    virtual void vm00();
    virtual bool HandleIsType(int id, void* payload);   // +0x08
    virtual void GetHandleType();
    virtual void IsHandleLoaded();
    virtual void IsHandleObjectAvailable();
    virtual void ShouldAttemptToCleanHandle();
    virtual void* EmptyHandle();                        // +0x30
    virtual void* GetHandleForObject(int kind, void* key);     // +0x38
};

// src: reasoned from the code. Source: slot 12 reads the payload value into an id,
// slot 53 returns the service the dispatch is forwarded to.
struct IVirtualMachine {
    virtual void vm00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void vm08();
    virtual void vm09();
    virtual void vm10();
    virtual void vm11();
    virtual bool GetTypeIDForScriptObject(void* value, int* id);     // +0x60
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void vm22();
    virtual void vm23();
    virtual void CreateStruct();
    virtual void vm25();
    virtual void vm26();
    virtual void BindNativeMethod();
    virtual void vm28();
    virtual void vm29();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void vm37();
    virtual void vm38();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void vm45();
    virtual void vm46();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual void vm51();
    virtual void vm52();
    virtual void* GetObjectBindPolicy();                        // +0x1a8
};

extern void BSScript_ObjectBindPolicy_BindObject(void* service, PayloadLink** owner, void* handle);

// src: reasoned name. Resolves the payload held by the owner's link, validates it against
// the owning object, and forwards the resolved handle to the service when it is accepted.
void BSScript_Internal_BindCObject_TESNPC_BGSTESObjectCELLBindings(PayloadLink** self, void* akCObj, IObjectHandlePolicy* akHandlePolicy,
                   IVirtualMachine* arVM)
{
    int id = 0;
    ObjectTypeInfo* held = 0;
    if ((*self)->payload) {
        held = (*self)->payload;
        _InterlockedIncrement(&held->references);
    }

    if (arVM->GetTypeIDForScriptObject(&held->sName, &id)) {
        void* handle = akHandlePolicy->GetHandleForObject(0x2d, akCObj);
        if (akHandlePolicy->HandleIsType(id, handle) || handle == akHandlePolicy->EmptyHandle()) {
            BSScript_ObjectBindPolicy_BindObject(arVM->GetObjectBindPolicy(), self, handle);
        }
    }

    if (held && _InterlockedDecrement(&held->references) == 0) {
        delete held;
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_TESNPC_BGSTESObjectCELLBindings

// @f4 0x1413f8c70  bsscript/bsscripttypetraitsobject.inl:21
namespace ns_BSScript_Internal_BindCObject_TESFaction_BGSTESObjectCELLBindings {
// src: reasoned from the code. Reference-counted payload: the vtable pointer sits at +0,
// the atomic reference count at +0x08 and the value the source validates at +0x10.
struct ObjectTypeInfo {
    virtual ~ObjectTypeInfo();
    volatile long references;   // +0x08
    int pad0c;
    void* sName;                // +0x10
};

// src: reasoned from the code. The owner's link keeps the payload pointer at +0x08.
struct PayloadLink {
    void* unk00;
    ObjectTypeInfo* payload;           // +0x08
};

// src: reasoned from the code. Resolver: slot 1 accepts an id plus a payload handle,
// slot 6 returns the default handle, slot 7 resolves a payload id (0x2B here).
struct IObjectHandlePolicy {
    virtual void vm00();
    virtual bool HandleIsType(int id, void* payload);   // +0x08
    virtual void GetHandleType();
    virtual void IsHandleLoaded();
    virtual void IsHandleObjectAvailable();
    virtual void ShouldAttemptToCleanHandle();
    virtual void* EmptyHandle();                        // +0x30
    virtual void* GetHandleForObject(int kind, void* key);     // +0x38
};

// src: reasoned from the code. Source: slot 12 reads the payload value into an id,
// slot 53 returns the service the dispatch is forwarded to.
struct IVirtualMachine {
    virtual void vm00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void vm08();
    virtual void vm09();
    virtual void vm10();
    virtual void vm11();
    virtual bool GetTypeIDForScriptObject(void* value, int* id);     // +0x60
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void vm22();
    virtual void vm23();
    virtual void CreateStruct();
    virtual void vm25();
    virtual void vm26();
    virtual void BindNativeMethod();
    virtual void vm28();
    virtual void vm29();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void vm37();
    virtual void vm38();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void vm45();
    virtual void vm46();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual void vm51();
    virtual void vm52();
    virtual void* GetObjectBindPolicy();                        // +0x1a8
};

extern void BSScript_ObjectBindPolicy_BindObject(void* service, PayloadLink** owner, void* handle);

// src: reasoned name. Resolves the payload held by the owner's link, validates it against
// the owning object, and forwards the resolved handle to the service when it is accepted.
void BSScript_Internal_BindCObject_TESFaction_BGSTESObjectCELLBindings(PayloadLink** self, void* akCObj, IObjectHandlePolicy* akHandlePolicy,
                   IVirtualMachine* arVM)
{
    int id = 0;
    ObjectTypeInfo* held = 0;
    if ((*self)->payload) {
        held = (*self)->payload;
        _InterlockedIncrement(&held->references);
    }

    if (arVM->GetTypeIDForScriptObject(&held->sName, &id)) {
        void* handle = akHandlePolicy->GetHandleForObject(0xe, akCObj);
        if (akHandlePolicy->HandleIsType(id, handle) || handle == akHandlePolicy->EmptyHandle()) {
            BSScript_ObjectBindPolicy_BindObject(arVM->GetObjectBindPolicy(), self, handle);
        }
    }

    if (held && _InterlockedDecrement(&held->references) == 0) {
        delete held;
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_TESFaction_BGSTESObjectCELLBindings

// @f4 0x1413f8f00  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction0_TESObjectCELL_void_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction0_TESObjectCELL_void_vftable[];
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
struct VDescTable
{
	Param* pEntries;
	Param& operator[](unsigned int i) { return pEntries[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kRetType;
	VDescTable kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction0_TESObjectCELL_void_ctor(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, false, 0);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction0_TESObjectCELL_void_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kRetType = TypeInfo(0);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction0_TESObjectCELL_void_ctor

// @f4 0x1413f8f80  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction0_TESObjectCELL_bool_ctor {
extern char BSScript_NativeFunction0_TESObjectCELL_bool_vftable;
extern __declspec(thread) int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* object, void* first, void* second, int third, int fourth);

struct TypeInfo {
    struct Fields {
        uint32_t type;
        uint32_t field_04;
    };
    TypeInfo() { raw = 0; }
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
    TypeInfo kRetType;
    char field_30[0x20];
    void* callback;
};

// Constructs a function object: base setup, vtable, callback and return type.
Function* BSScript_NativeFunction0_TESObjectCELL_bool_ctor(Function* object, void* asName, void* asObjName, void* apStub) {
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(object, asName, asObjName, 0, 0);
    object->callback = apStub;
    object->vtable = &BSScript_NativeFunction0_TESObjectCELL_bool_vftable;
    TypeInfo code;
    code.fields.type = 5;
    ScopedTag scope(5);
    object->kRetType = code;
    return object;
}
}   // namespace ns_BSScript_NativeFunction0_TESObjectCELL_bool_ctor

// @f4 0x1413f9000  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction1_TESObjectCELL_void_float_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction1_TESObjectCELL_void_float_vftable[];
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
struct VDescTable
{
	Param* pEntries;
	Param& operator[](unsigned int i) { return pEntries[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kRetType;
	VDescTable kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction1_TESObjectCELL_void_float_ctor(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, false, 1);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction1_TESObjectCELL_void_float_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kRetType = TypeInfo(0);
		VDescTable& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(4);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction1_TESObjectCELL_void_float_ctor

// @f4 0x1413f92a0  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction1_TESObjectCELL_void_bool_ctor {
extern char BSScript_NativeFunction1_TESObjectCELL_void_bool_vftable;
extern __declspec(thread) int etMemContextS;

// An eight byte type descriptor: the type code and a reserved word.
union TypeInfo {
    uint64_t uData;

    struct {
        uint32_t type;
        uint32_t reserved;
    } value;

    explicit TypeInfo(uint32_t code) {
        uData = 0;
        value.type = code;
    }

    ~TypeInfo() { uData = 0; }
    TypeInfo& operator=(const TypeInfo& other) { uData = other.uData; return *this; }
};

struct BSTTuple_BSFixedString_BSScript_TypeInfo {
    uint64_t First;
    TypeInfo Second;
};

struct ScopeObject {
    void* vtable;
    uint8_t field_08[0x20];
    TypeInfo kRetType;
    BSTTuple_BSFixedString_BSScript_TypeInfo* kDescTable_pEntries;
    uint8_t field_38[0x18];
    void* pStub;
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
ScopeObject* BSScript_NativeFunction1_TESObjectCELL_void_bool_ctor(ScopeObject* object, void* asName, void* asObjName, void* apStub)
{
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(object, asName, asObjName, 0, 1);
    object->vtable = &BSScript_NativeFunction1_TESObjectCELL_void_bool_vftable;
    object->pStub = apStub;
    AllocationTagScope scope(0x12);
    object->kRetType = TypeInfo(0);
    BSTTuple_BSFixedString_BSScript_TypeInfo* owner = object->kDescTable_pEntries;
    owner->Second = TypeInfo(5);
    return object;
}
}   // namespace ns_BSScript_NativeFunction1_TESObjectCELL_void_bool_ctor

// @f4 0x1413f9340  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction2_TESObjectCELL_void_float_float_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction2_TESObjectCELL_void_float_float_vftable[];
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
struct VDescTable
{
	Param* pEntries;
	Param& operator[](unsigned int i) { return pEntries[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kRetType;
	VDescTable kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction2_TESObjectCELL_void_float_float_ctor(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, false, 2);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction2_TESObjectCELL_void_float_float_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kRetType = TypeInfo(0);
		VDescTable& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(4);
		kArray[1].kType = TypeInfo(4);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction2_TESObjectCELL_void_float_float_ctor

// @f4 0x1413f93f0  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction6_ctor_TESObjectCELL {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction6_vftable_TESObjectCELL[];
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
struct VDescTable
{
	Param* pEntries;
	Param& operator[](unsigned int i) { return pEntries[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kRetType;
	VDescTable kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction6_ctor_TESObjectCELL(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, false, 6);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction6_vftable_TESObjectCELL;
	{
		ContextScope kScope(0x12);
		apThis->kRetType = TypeInfo(0);
		VDescTable& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(3);
		kArray[1].kType = TypeInfo(3);
		kArray[2].kType = TypeInfo(3);
		kArray[3].kType = TypeInfo(3);
		kArray[4].kType = TypeInfo(3);
		kArray[5].kType = TypeInfo(3);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction6_ctor_TESObjectCELL

// @f4 0x1413f95b0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_TESObjectCELL_TESFaction_scalar_deleting_dtor(void* apArg1, int apArg2)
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

// @f4 0x1413f9610
namespace ns_BSScript_NativeFunction0_TESObjectCELL_TESNPC_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_TESObjectCELL_TESNPC_scalar_deleting_dtor(void* apArg1, int apArg2)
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
}   // namespace ns_BSScript_NativeFunction0_TESObjectCELL_TESNPC_scalar_deleting_dtor

// @f4 0x1413f9670
namespace ns_BSScript_NativeFunction0_TESObjectCELL_void_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_TESObjectCELL_void_scalar_deleting_dtor(void* apArg1, int apArg2)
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
}   // namespace ns_BSScript_NativeFunction0_TESObjectCELL_void_scalar_deleting_dtor

// @f4 0x1413f96d0
namespace ns_BSScript_NativeFunction0_TESObjectCELL_bool_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_TESObjectCELL_bool_scalar_deleting_dtor(void* apArg1, int apArg2)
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
}   // namespace ns_BSScript_NativeFunction0_TESObjectCELL_bool_scalar_deleting_dtor

// @f4 0x1413f9730
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_TESObjectCELL_void_float_scalar_deleting_dtor(void* apArg1, int apArg2)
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

// @f4 0x1413f9790
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_TESObjectCELL {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_dtor_TESObjectCELL(void* apArg1, int apArg2)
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
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_TESObjectCELL

// @f4 0x1413f97f0
namespace ns_BSScript_NativeFunction1_TESObjectCELL_void_TESNPC_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_TESObjectCELL_void_TESNPC_scalar_deleting_dtor(void* apArg1, int apArg2)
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
}   // namespace ns_BSScript_NativeFunction1_TESObjectCELL_void_TESNPC_scalar_deleting_dtor

// @f4 0x1413f9850
namespace ns_BSScript_NativeFunction1_TESObjectCELL_void_bool_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* address, bool aligned);

struct ManagedObject
{
    ManagedObject* BSScript_NativeFunction1_TESObjectCELL_void_bool_scalar_deleting_dtor(uint32_t deletionFlags);
};

void BSScript_NF_util_NativeFunctionBase_dtor(ManagedObject* object);

ManagedObject* ManagedObject::BSScript_NativeFunction1_TESObjectCELL_void_bool_scalar_deleting_dtor(uint32_t deletionFlags)
{
    BSScript_NF_util_NativeFunctionBase_dtor(this);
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
}   // namespace ns_BSScript_NativeFunction1_TESObjectCELL_void_bool_scalar_deleting_dtor

// @f4 0x1413f98b0
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_TESObjectCELL {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_dtor_TESObjectCELL(void* apArg1, int apArg2)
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
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_TESObjectCELL

// @f4 0x1413f9910
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction6_scalar_deleting_dtor_TESObjectCELL(void* apArg1, int apArg2)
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

// @f4 0x1413f9ab0  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_TESObjectCELL_0 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction0_StubHandler_CallStub_TESObjectCELL_0: looks up the item for a context and hands it to a callback; then the script result is reset to a
// copy of the empty value (a static built on first use). Returns false when no item is found.
// Variable and TypeInfo are private stand-ins after CommonLibF4 (BSScript.h); the item and its source are opaque.

class Item;
class ItemSource;

class TypeInfo
{
public:
    TypeInfo(uint32_t type) { data.rawType = type; }

    union D
    {
        D() : uData(0) {}

        uint32_t rawType;
        void* uData;
    } data;
};

class Variable;
void BSScript_Variable_Assign(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void BSScript_Variable_Cleanup(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : VarType(0) { uiValue.p = 0; }
    Variable(const Variable& source) : VarType(0) { uiValue.p = 0; BSScript_Variable_Assign(this, &source); }
    ~Variable() { BSScript_Variable_Cleanup(this); }

    void Swap(Variable& other)
    {
        TypeInfo type = VarType;
        VarType = other.VarType;
        other.VarType = type;
        void* p = uiValue.p;
        uiValue.p = other.uiValue.p;
        other.uiValue.p = p;
    }

    TypeInfo VarType;
    union
    {
        void* p;
    } uiValue;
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

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item);

Item* BSScript_TypeTraits_TESObjectCELL_ExtractFromVariable(ItemSource* source, void* context);

bool BSScript_NativeFunction0_StubHandler_CallStub_TESObjectCELL_0(ItemSource* arSelf, ItemCallback apStub, void* apVM, uint32_t auiStackID, Variable* arRetValue)
{
    bool found = true;
    Item* self = BSScript_TypeTraits_TESObjectCELL_ExtractFromVariable(arSelf, apVM);
    if (self)
        apStub(apVM, auiStackID, self);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*arRetValue);
    return found;
}
}   // namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_TESObjectCELL_0

// @f4 0x1413f9b90  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction6_StubHandler_CallStub_TESObjectCELL {
extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern PapyrusVariable BSScript_Variable_QNoneValue_noneVar;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();
extern "C" int atexit_atonexit(void (*func)());
extern "C" void* BSScript_TypeTraits_TESObjectCELL_ExtractFromVariable(void* stack, void* vm);
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction)(void* vm, uint32_t stackID, void* object, uint32_t first, uint32_t second, uint32_t third, uint32_t fourth, uint32_t fifth, uint32_t sixth);

// src: reasoned name (unpacks the object, calls the native function pointer with 6 more arguments, then resets the result to none)
bool CallNativeFunction(void* arSelf, NativeFunction apStub, uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4, uint32_t p5, uint32_t p6, void* apVM, uint32_t auiStackID, PapyrusVariable* arRetValue)
{
    bool succeeded = true;
    void* self = BSScript_TypeTraits_TESObjectCELL_ExtractFromVariable(arSelf, apVM);
    if (self)
        apStub(apVM, auiStackID, self, p1, p2, p3, p4, p5, p6);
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
    uint64_t swapped = arRetValue->rawType;
    arRetValue->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = arRetValue->value;
    arRetValue->value = swapped;
    BSScript_Variable_Cleanup(&none);
    return succeeded;
}
}   // namespace ns_BSScript_NativeFunction6_StubHandler_CallStub_TESObjectCELL

// @f4 0x1413f9cc0  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_TESObjectCELL_float {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction1_StubHandler_CallStub_TESObjectCELL_float: looks up the item for a context and hands it to a callback with one extra float; then the script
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
        D() : uData(0) {}

        uint32_t rawType;
        void* uData;
    } data;
};

class Variable;
void BSScript_Variable_Assign(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void BSScript_Variable_Cleanup(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : VarType(0) { uiValue.p = 0; }
    Variable(const Variable& source) : VarType(0) { uiValue.p = 0; BSScript_Variable_Assign(this, &source); }
    ~Variable() { BSScript_Variable_Cleanup(this); }

    void Swap(Variable& other)
    {
        TypeInfo type = VarType;
        VarType = other.VarType;
        other.VarType = type;
        void* p = uiValue.p;
        uiValue.p = other.uiValue.p;
        other.uiValue.p = p;
    }

    TypeInfo VarType;
    union
    {
        void* p;
    } uiValue;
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

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, float extra);

Item* BSScript_TypeTraits_TESObjectCELL_ExtractFromVariable(ItemSource* source, void* context);

bool BSScript_NativeFunction1_StubHandler_CallStub_TESObjectCELL_float(ItemSource* arSelf, ItemCallback apStub, float p1, void* apVM, uint32_t auiStackID,
                   Variable* arRetValue)
{
    bool found = true;
    Item* self = BSScript_TypeTraits_TESObjectCELL_ExtractFromVariable(arSelf, apVM);
    if (self)
        apStub(apVM, auiStackID, self, p1);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*arRetValue);
    return found;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_TESObjectCELL_float

// @f4 0x1413f9da0  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_TESObjectCELL {
// A two-word value: a type word whose low half is the kind, and the payload.
struct BSScript_Variable {
    union {
        uint64_t raw;
        uint32_t kind;
    } VarType;
    void* uiValue;
};

typedef void (*TypedValueHandler)(void* context, uint32_t arg, void* entry, float x, float y);

extern BSScript_Variable BSScript_Variable_QNoneValue_noneVar;   // the shared empty value
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;     // its initialization guard
void atexit_BSScript_Variable_QNoneValue_noneVar_address();              // destroys the empty value at exit
void* BSScript_TypeTraits_TESObjectCELL_ExtractFromVariable(void* owner, void* context);
int atexit_atonexit(void (*func)());
void BSScript_Variable_Assign(BSScript_Variable* dest, const BSScript_Variable* source);   // assigns a value
void BSScript_Variable_Cleanup(BSScript_Variable* value);                            // releases a value

// src: reasoned name (looks up the entry for a context, runs the handler on it, then resets the result to the empty value)
bool InvokeEntryHandlerAndResetResult(void* arSelf, TypedValueHandler apStub, float p1, float p2, void* apVM, uint32_t auiStackID, BSScript_Variable* arRetValue)
{
    bool found = true;
    void* self = BSScript_TypeTraits_TESObjectCELL_ExtractFromVariable(arSelf, apVM);
    if (self) {
        apStub(apVM, auiStackID, self, p1, p2);
    } else {
        found = false;
    }
    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.VarType.raw = 0;
        BSScript_Variable_QNoneValue_noneVar.VarType.kind = 0;
        BSScript_Variable_QNoneValue_noneVar.uiValue = nullptr;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar_address);
    }
    BSScript_Variable empty;
    empty.VarType.raw = 0;
    empty.VarType.kind = 0;
    empty.uiValue = nullptr;
    BSScript_Variable_Assign(&empty, &BSScript_Variable_QNoneValue_noneVar);
    uint64_t previousType = arRetValue->VarType.raw;
    arRetValue->VarType.raw = empty.VarType.raw;
    empty.VarType.raw = previousType;
    void* emptyPayload = empty.uiValue;
    empty.uiValue = arRetValue->uiValue;
    arRetValue->uiValue = emptyPayload;
    BSScript_Variable_Cleanup(&empty);
    return found;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_TESObjectCELL

// @f4 0x1413f9ea0  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_TESObjectCELL_TESFaction {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction1_StubHandler_CallStub_TESObjectCELL_TESFaction: looks up the item for a context and hands it to a callback with one extra value; then the script result is reset to a
// copy of the empty value (a static built on first use). Returns false when no item is found.
// Variable and TypeInfo are private stand-ins after CommonLibF4 (BSScript.h); the item and its source are opaque.

class Item;
class ItemSource;

class TypeInfo
{
public:
    TypeInfo(uint32_t type) { data.rawType = type; }

    union D
    {
        D() : uData(0) {}

        uint32_t rawType;
        void* uData;
    } data;
};

class Variable;
void BSScript_Variable_Assign(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void BSScript_Variable_Cleanup(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : VarType(0) { uiValue.p = 0; }
    Variable(const Variable& source) : VarType(0) { uiValue.p = 0; BSScript_Variable_Assign(this, &source); }
    ~Variable() { BSScript_Variable_Cleanup(this); }

    void Swap(Variable& other)
    {
        TypeInfo type = VarType;
        VarType = other.VarType;
        other.VarType = type;
        void* p = uiValue.p;
        uiValue.p = other.uiValue.p;
        other.uiValue.p = p;
    }

    TypeInfo VarType;
    union
    {
        void* p;
    } uiValue;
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

Item* BSScript_TypeTraits_TESObjectCELL_ExtractFromVariable(ItemSource* source, void* context);

bool BSScript_NativeFunction1_StubHandler_CallStub_TESObjectCELL_TESFaction(ItemSource* arSelf, ItemCallback apStub, void* p1, void* apVM, uint32_t auiStackID,
                   Variable* arRetValue)
{
    bool found = true;
    Item* self = BSScript_TypeTraits_TESObjectCELL_ExtractFromVariable(arSelf, apVM);
    if (self)
        apStub(apVM, auiStackID, self, p1);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*arRetValue);
    return found;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_TESObjectCELL_TESFaction

// @f4 0x1413f9f80  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_TESObjectCELL_TESNPC {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction1_StubHandler_CallStub_TESObjectCELL_TESNPC: looks up the item for a context and hands it to a callback with one extra value; then the script result is reset to a
// copy of the empty value (a static built on first use). Returns false when no item is found.
// Variable and TypeInfo are private stand-ins after CommonLibF4 (BSScript.h); the item and its source are opaque.

class Item;
class ItemSource;

class TypeInfo
{
public:
    TypeInfo(uint32_t type) { data.rawType = type; }

    union D
    {
        D() : uData(0) {}

        uint32_t rawType;
        void* uData;
    } data;
};

class Variable;
void BSScript_Variable_Assign(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void BSScript_Variable_Cleanup(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : VarType(0) { uiValue.p = 0; }
    Variable(const Variable& source) : VarType(0) { uiValue.p = 0; BSScript_Variable_Assign(this, &source); }
    ~Variable() { BSScript_Variable_Cleanup(this); }

    void Swap(Variable& other)
    {
        TypeInfo type = VarType;
        VarType = other.VarType;
        other.VarType = type;
        void* p = uiValue.p;
        uiValue.p = other.uiValue.p;
        other.uiValue.p = p;
    }

    TypeInfo VarType;
    union
    {
        void* p;
    } uiValue;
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

Item* BSScript_TypeTraits_TESObjectCELL_ExtractFromVariable(ItemSource* source, void* context);

bool BSScript_NativeFunction1_StubHandler_CallStub_TESObjectCELL_TESNPC(ItemSource* arSelf, ItemCallback apStub, void* p1, void* apVM, uint32_t auiStackID,
                   Variable* arRetValue)
{
    bool found = true;
    Item* self = BSScript_TypeTraits_TESObjectCELL_ExtractFromVariable(arSelf, apVM);
    if (self)
        apStub(apVM, auiStackID, self, p1);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*arRetValue);
    return found;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_TESObjectCELL_TESNPC

// @f4 0x1413fa060  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_TESObjectCELL_bool {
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
        D() : uData(0) {}

        uint32_t rawType;
        void* uData;
    } data;
};

class Variable;
void BSScript_Variable_Assign(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void BSScript_Variable_Cleanup(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : VarType(0) { uiValue.p = 0; }
    Variable(const Variable& source) : VarType(0) { uiValue.p = 0; BSScript_Variable_Assign(this, &source); }
    ~Variable() { BSScript_Variable_Cleanup(this); }

    void Swap(Variable& other)
    {
        TypeInfo type = VarType;
        VarType = other.VarType;
        other.VarType = type;
        void* p = uiValue.p;
        uiValue.p = other.uiValue.p;
        other.uiValue.p = p;
    }

    TypeInfo VarType;
    union
    {
        void* p;
    } uiValue;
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

Item* BSScript_TypeTraits_TESObjectCELL_ExtractFromVariable(ItemSource* source, void* context);

bool BSScript_NativeFunction1_StubHandler_CallStub_TESObjectCELL_bool(ItemSource* arSelf, ItemCallback apStub, bool p1, void* apVM, uint32_t auiStackID,
                   Variable* arRetValue)
{
    bool found = true;
    Item* self = BSScript_TypeTraits_TESObjectCELL_ExtractFromVariable(arSelf, apVM);
    if (self)
        apStub(apVM, auiStackID, self, p1);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*arRetValue);
    return found;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_TESObjectCELL_bool

// @f4 0x1413fa140  bsscript/bsscriptnativefunctionimpl.inl:83
namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_TESObjectCELL_bool {
// src: RTTI
class Actor;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// The script virtual machine's interface as the native stubs see it; only passed on here.
struct IVirtualMachine;

// The script variable as the unit's object lookup takes it; only passed on by reference here.
struct LocalVariable;

namespace BSScript
{
	namespace Internal
	{
		class VirtualMachine;
	}
}

// A script variable's type word: a raw type code in the low half.
struct TypeInfo
{
	TypeInfo() {}
	explicit TypeInfo(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t BSScript_TypeInfo_GetRawType() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct BSScript_Variable
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit BSScript_Variable(int abValue)
	{
		uiValue = 0;
		VarType = TypeInfo(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~BSScript_Variable() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (VarType.BSScript_TypeInfo_GetRawType() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	BSScript_Variable& operator=(BSScript_Variable&& arOther)
	{
		std::swap(arOther.VarType, VarType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	// src: PC_PDB_2019 BSScript::Variable
	TypeInfo VarType;  // 00
	// src: PC_PDB_2019 BSScript::Variable
	uint64_t uiValue;            // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* BSScript_TypeTraits_TESObjectCELL_ExtractFromVariable(const LocalVariable& arVariable, IVirtualMachine& arVM);

// The native call stub for a no-argument script function on an actor that returns a boolean.
// Resolves the bound object, calls the native stub on it and stores the boolean result in arRetValue.
// Returns false when the object cannot be resolved.
bool BSScript_NativeFunction0_StubHandler_CallStub_TESObjectCELL_bool(LocalVariable& arSelf, bool (*apStub)(IVirtualMachine*, unsigned int, Actor*),
	BSScript::Internal::VirtualMachine* apVM, unsigned int auiStackID, BSScript_Variable& arRetValue)
{
	Actor* pSelf = BSScript_TypeTraits_TESObjectCELL_ExtractFromVariable(arSelf, *reinterpret_cast<IVirtualMachine*>(apVM));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		BSScript_Variable kResult(apStub(reinterpret_cast<IVirtualMachine*>(apVM), auiStackID, pSelf));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_TESObjectCELL_bool

// @f4 0x1413fa200  bsscript/bsscripttypetraitsobject.inl:318
namespace ns_BSScript_TypeTraits_TESObjectCELL_ExtractFromVariable {
// The component handed between the validation calls.  src: reasoned name
struct BSScript_Object {
    uint64_t unknown;
};

// The object being validated.  src: reasoned name
struct ValidationTarget {
    uint64_t VarType;
};

// The global manager the checks run through.  Its slots are called at +0x08,
// +0x18 and +0x60 of the vtable.  src: reasoned name
struct IObjectHandlePolicy {
    virtual void slot0();
    virtual bool HandleIsType(int32_t code, uint64_t value);     // 0x08
    virtual void GetHandleType();
    virtual bool IsHandleLoaded(uint64_t value);                  // 0x18
    virtual void IsHandleObjectAvailable();
    virtual void ShouldAttemptToCleanHandle();
    virtual void EmptyHandle();
    virtual void GetHandleForObject();
    virtual void HasParent();
    virtual void GetParentHandle();
    virtual void GetHandleScriptsMovedFrom();
    virtual void GetSaveRemappedHandle();
    virtual void* GetObjectForHandle(int32_t code, uint64_t value);     // 0x60
};

extern "C" int32_t BSScript_TypeInfo_GetRawType(ValidationTarget* target);
extern "C" BSScript_Object** BSScript_Variable_AsObjectReference(ValidationTarget* target);
extern "C" uint64_t BSScript_Object_GetHandle(BSScript_Object* component);
extern IObjectHandlePolicy* BSScript_Object_pHandlePolicy;

// Runs the target through the manager's validation steps.  src: reasoned name
void* ValidationTarget_Validate(ValidationTarget* akVar)
{
    bool valid = BSScript_TypeInfo_GetRawType(akVar) == BSScript::TypeInfo_RawType::OBJECT;
    if (valid)
    {
        BSScript_Object* component = *BSScript_Variable_AsObjectReference(akVar);
        if (component != 0)
        {
            if (!BSScript_Object_pHandlePolicy->HandleIsType(0x3f, BSScript_Object_GetHandle(component)))
                return 0;
            component = *BSScript_Variable_AsObjectReference(akVar);
            if (component == 0)
                return 0;
            uint64_t value = BSScript_Object_GetHandle(component);
            if (BSScript_Object_pHandlePolicy->IsHandleLoaded(value))
                return BSScript_Object_pHandlePolicy->GetObjectForHandle(0x3f, value);
            else
                return 0;
        }
        return 0;
    }
    return (void*)valid;
}
}   // namespace ns_BSScript_TypeTraits_TESObjectCELL_ExtractFromVariable

// @f4 0x1413fa2c0  bsscript/bsscripttypetraitsobject.inl:340
namespace ns_BSScript_TypeTraits_TESNPC_GetFromStackFrame {
struct Entry;

struct StackFrame
{
    void* rkParent;               // 0x00
    char pad08[0x38 - 0x8];
    uint32_t uiSize;         // 0x38

    void* BSScript_TypeTraits_TESNPC_GetFromStackFrame(uint32_t index, uint32_t a, void* b);
};

Entry* BSScript_Stack_GetStackFrameVariable(void* vm, StackFrame* owner, uint32_t index, uint32_t a);
void* BSScript_TypeTraits_TESNPC_ExtractFromVariable(Entry* entry, void* b);

void* StackFrame::BSScript_TypeTraits_TESNPC_GetFromStackFrame(uint32_t auiIndex, uint32_t auiPageHint, void* arVM)
{
    if (auiIndex < uiSize)
        return BSScript_TypeTraits_TESNPC_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(rkParent, this, auiIndex, auiPageHint), arVM);
    return 0;
}
}   // namespace ns_BSScript_TypeTraits_TESNPC_GetFromStackFrame

// @f4 0x1413fa300  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_TESObjectCELL_TESFaction_HasStub {
class BSFile;
class NativeFunction0 {
public:
    bool BSScript_NativeFunction0_TESObjectCELL_TESFaction_HasStub();

    void* vtable;

    uint8_t pad8[0x48];
    BSFile* pStub;
};

bool NativeFunction0::BSScript_NativeFunction0_TESObjectCELL_TESFaction_HasStub()
{
    return pStub != 0;
}
}   // namespace ns_BSScript_NativeFunction0_TESObjectCELL_TESFaction_HasStub

// @f4 0x1413fa310  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_TESObjectCELL_TESNPC_HasStub {
class BSFile;
class NativeFunction0 {
public:
    bool BSScript_NativeFunction0_TESObjectCELL_TESNPC_HasStub();

    void* vtable;

    uint8_t pad8[0x48];
    BSFile* pStub;
};

bool NativeFunction0::BSScript_NativeFunction0_TESObjectCELL_TESNPC_HasStub()
{
    return pStub != 0;
}
}   // namespace ns_BSScript_NativeFunction0_TESObjectCELL_TESNPC_HasStub

// @f4 0x1413fa320  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_TESObjectCELL_void_HasStub {
class BSFile;
class NativeFunction0 {
public:
    bool BSScript_NativeFunction0_TESObjectCELL_void_HasStub();

    void* vtable;

    uint8_t pad8[0x48];
    BSFile* pStub;
};

bool NativeFunction0::BSScript_NativeFunction0_TESObjectCELL_void_HasStub()
{
    return pStub != 0;
}
}   // namespace ns_BSScript_NativeFunction0_TESObjectCELL_void_HasStub

// @f4 0x1413fa330  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_TESObjectCELL_bool_HasStub {
class BSFile;
class NativeFunction0 {
public:
    bool BSScript_NativeFunction0_TESObjectCELL_bool_HasStub();

    void* vtable;

    uint8_t pad8[0x48];
    BSFile* pStub;
};

bool NativeFunction0::BSScript_NativeFunction0_TESObjectCELL_bool_HasStub()
{
    return pStub != 0;
}
}   // namespace ns_BSScript_NativeFunction0_TESObjectCELL_bool_HasStub

// @f4 0x1413fa340  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_TESObjectCELL_void_float_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction1_TESObjectCELL_void_float {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_TESObjectCELL_void_float_HasStub(BSScript_NativeFunction1_TESObjectCELL_void_float* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_TESObjectCELL_void_float_HasStub

// @f4 0x1413fa350  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_TESObjectCELL_void_TESFaction_HasStub {
class BSFile;
class NativeFunction1 {
public:
    bool BSScript_NativeFunction1_TESObjectCELL_void_TESFaction_HasStub();

    void* vtable;

    uint8_t pad8[0x48];
    BSFile* pStub;
};

bool NativeFunction1::BSScript_NativeFunction1_TESObjectCELL_void_TESFaction_HasStub()
{
    return pStub != 0;
}
}   // namespace ns_BSScript_NativeFunction1_TESObjectCELL_void_TESFaction_HasStub

// @f4 0x1413fa360  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_TESObjectCELL_void_TESNPC_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction1_TESObjectCELL_void_TESNPC_ptr {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_TESObjectCELL_void_TESNPC_HasStub(BSScript_NativeFunction1_TESObjectCELL_void_TESNPC_ptr* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_TESObjectCELL_void_TESNPC_HasStub

// @f4 0x1413fa370  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_TESObjectCELL_void_bool_HasStub {
class BSFile;
class NativeFunction1 {
public:
    bool BSScript_NativeFunction1_TESObjectCELL_void_bool_HasStub();

    void* vtable;

    uint8_t pad8[0x48];
    BSFile* pStub;
};

bool NativeFunction1::BSScript_NativeFunction1_TESObjectCELL_void_bool_HasStub()
{
    return pStub != 0;
}
}   // namespace ns_BSScript_NativeFunction1_TESObjectCELL_void_bool_HasStub

// @f4 0x1413fa380  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_TESObjectCELL_void_float_float_HasStub {
class BSFile;
class NativeFunction2 {
public:
    bool BSScript_NativeFunction2_TESObjectCELL_void_float_float_HasStub();

    void* vtable;

    uint8_t pad8[0x48];
    BSFile* pStub;
};

bool NativeFunction2::BSScript_NativeFunction2_TESObjectCELL_void_float_float_HasStub()
{
    return pStub != 0;
}
}   // namespace ns_BSScript_NativeFunction2_TESObjectCELL_void_float_float_HasStub

// @f4 0x1413fa390  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction6_HasStub_TESObjectCELL {
class BSFile;
class NativeFunction6 {
public:
    bool BSScript_NativeFunction6_HasStub_TESObjectCELL();

    void* vtable;

    uint8_t pad8[0x48];
    BSFile* pStub;
};

bool NativeFunction6::BSScript_NativeFunction6_HasStub_TESObjectCELL()
{
    return pStub != 0;
}
}   // namespace ns_BSScript_NativeFunction6_HasStub_TESObjectCELL

// @f4 0x1413fa3a0  bsscript/bsscripttypetraits.h:94
class NiObject {
public:
    bool BSScript_SelfTraits_TESObjectCELL_IsValid();

    void* vtable;
};

bool NiObject::BSScript_SelfTraits_TESObjectCELL_IsValid()
{
    return vtable != 0;
}

// @f4 0x1413fa3b0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_TESObjectCELL_TESFaction_MarshallAndDispatch {
class TESFaction;
class TESObjectCELL;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* rkParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    uint32_t uiIP;
    uint64_t kSelf_VarType;
    uint64_t kSelf_uiValue;
    uint32_t uiSize;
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
    uint64_t sName;
    uint64_t sObjName;
    uint64_t sStateName;
    uint64_t kRetType;
    uint64_t kDescTable_pEntries;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t sDocString;
    Callback pStub;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool BSScript_NativeFunction0_StubHandler_CallStub_TESObjectCELL_TESFaction(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESObjectCELL, TESFaction*>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_TESObjectCELL_TESFaction(arSelf, pStub, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<TESObjectCELL, TESFaction*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_TESObjectCELL_TESFaction_MarshallAndDispatch

// @f4 0x1413fa410  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_TESObjectCELL_TESNPC_MarshallAndDispatch {
class TESNPC;
class TESObjectCELL;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* rkParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    uint32_t uiIP;
    uint64_t kSelf_VarType;
    uint64_t kSelf_uiValue;
    uint32_t uiSize;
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
    uint64_t sName;
    uint64_t sObjName;
    uint64_t sStateName;
    uint64_t kRetType;
    uint64_t kDescTable_pEntries;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t sDocString;
    Callback pStub;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool BSScript_NativeFunction0_StubHandler_CallStub_TESObjectCELL_TESNPC(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESObjectCELL, TESNPC*>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_TESObjectCELL_TESNPC(arSelf, pStub, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<TESObjectCELL, TESNPC*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_TESObjectCELL_TESNPC_MarshallAndDispatch

// @f4 0x1413fa470  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_TESObjectCELL_void_MarshallAndDispatch {
class TESObjectCELL;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* rkParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    uint32_t uiIP;
    uint64_t kSelf_VarType;
    uint64_t kSelf_uiValue;
    uint32_t uiSize;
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
    uint64_t sName;
    uint64_t sObjName;
    uint64_t sStateName;
    uint64_t kRetType;
    uint64_t kDescTable_pEntries;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t sDocString;
    Callback pStub;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool BSScript_NativeFunction0_StubHandler_CallStub_TESObjectCELL_0(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESObjectCELL, void>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_TESObjectCELL_0(arSelf, pStub, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<TESObjectCELL, void>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_TESObjectCELL_void_MarshallAndDispatch

// @f4 0x1413fa4d0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_TESObjectCELL_bool_MarshallAndDispatch {
namespace BSScript {
struct Variable;
}
struct VirtualMachine;
struct ScriptObject;
struct ScriptValue;
struct ScriptStack;

typedef bool (*NativeCallback)(VirtualMachine*, uint32_t, ScriptObject*);

struct BSScript_NativeFunction0_TESObjectCELL_bool {
    unsigned char targetState[0x50];
    NativeCallback pStub;
};

struct StackFrame {
    ScriptStack* rkParent;
};

extern "C" {
    uint32_t BSScript_Stack_GetPageForFrame(ScriptStack*, StackFrame*);
    bool BSScript_NativeFunction0_StubHandler_CallStub_TESObjectCELL_bool(BSScript::Variable*, NativeCallback, VirtualMachine*, uint32_t, ScriptValue*);
}

bool BSScript_NativeFunction0_TESObjectCELL_bool_MarshallAndDispatch(const BSScript_NativeFunction0_TESObjectCELL_bool* target, BSScript::Variable* arSelf, VirtualMachine* arVM,
                   uint32_t auiStackID, ScriptValue* arRetVal, StackFrame* arStackFrame)
{
    BSScript_Stack_GetPageForFrame(arStackFrame->rkParent, arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_TESObjectCELL_bool(arSelf, target->pStub, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction0_TESObjectCELL_bool_MarshallAndDispatch

// @f4 0x1413fa530  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_TESObjectCELL_void_float_MarshallAndDispatch {
class TESObjectCELL;

namespace BSScript {

// A script value: its raw type, then the value.  src: modding community (CommonLibF4 BSScript::Variable layout)
class Variable {
public:
    uint64_t VarType;
    union {
        int32_t i;
        uint32_t u;
        float f;
        uint64_t raw;
    } uiValue;
};

class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* rkParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    uint32_t uiIP;
    uint64_t kSelf_VarType;
    uint64_t kSelf_uiValue;
    uint32_t uiSize;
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
    uint64_t sName;
    uint64_t sObjName;
    uint64_t sStateName;
    uint64_t kRetType;
    uint64_t kDescTable_pEntries;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t sDocString;
    Callback pStub;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
uint32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* variable);

inline float UnpackFloat(BSScript::Variable* variable)
{
    return BSScript_TypeInfo_GetRawType(variable) == ::BSScript::TypeInfo_RawType::FLOAT ? variable->uiValue.f : 0.0f;
}

bool BSScript_NativeFunction1_StubHandler_CallStub_TESObjectCELL_float(BSScript::Variable& baseValue, BSScript::NativeFunction1<TESObjectCELL, void, float>::Callback callback, float arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the arguments from the caller's stack frame and calls the native function with them.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t uipageHint = BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    A1 p1 = 0 < arStackFrame.uiSize ? UnpackFloat(BSScript_Stack_GetStackFrameVariable(arStackFrame.rkParent, &arStackFrame, 0, uipageHint)) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_TESObjectCELL_float(arSelf, pStub, p1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<TESObjectCELL, void, float>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_TESObjectCELL_void_float_MarshallAndDispatch

// @f4 0x1413fa5d0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_TESObjectCELL {
struct VirtualMachine;
struct ScriptValue;
struct ScriptObject;
namespace BSScript {
struct Variable;
}
struct BSScript_NativeFunction1_TESObjectCELL_void_TESFaction_ptr
{
    virtual ~BSScript_NativeFunction1_TESObjectCELL_void_TESFaction_ptr();
    void* scriptClass;
    void* sName;
    void* sObjName;
    void* sStateName;
    void* kRetType;
    void* kDescTable_pEntries;
    void* source;
    void* documentation;
    void* sDocString;
    void* pStub;
};

struct StackFrame
{
    ScriptValue& GetVariable(uint32_t auiIndex, uint32_t auiPageHint);
    void* rkParent;
    void* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    void* frame;
    void* kSelf_VarType;
    void* kSelf_uiValue;
    uint32_t uiSize;
};

uint32_t BSScript_Stack_GetPageForFrame(void* storage, StackFrame* arguments);
ScriptValue* BSScript_Stack_GetStackFrameVariable(void* storage, StackFrame* arguments, uint32_t index, uint32_t cursor);
inline ScriptValue& StackFrame::GetVariable(uint32_t auiIndex, uint32_t auiPageHint) { return *BSScript_Stack_GetStackFrameVariable(rkParent, this, auiIndex, auiPageHint); }
ScriptObject* BSScript_TypeTraits_TESFaction_ExtractFromVariable(ScriptValue* value, VirtualMachine* machine);
bool BSScript_NativeFunction1_StubHandler_CallStub_TESObjectCELL_TESFaction(BSScript::Variable* context, void* binding, ScriptObject* object,
    VirtualMachine* machine, uint32_t stackId, ScriptValue* result);

bool BSScript_NativeFunction1_MarshallAndDispatch_TESObjectCELL(BSScript_NativeFunction1_TESObjectCELL_void_TESFaction_ptr* target, BSScript::Variable* arSelf, VirtualMachine* arVM,
    uint32_t auiStackID, ScriptValue* arRetVal, StackFrame* arStackFrame)
{
    const uint32_t uipageHint = BSScript_Stack_GetPageForFrame(arStackFrame->rkParent, arStackFrame);
    ScriptObject* p1;
    if (arStackFrame->uiSize > 0)
    {
        ScriptValue* value = &arStackFrame->GetVariable(0, uipageHint);
        p1 = BSScript_TypeTraits_TESFaction_ExtractFromVariable(value, arVM);
    }
    else
    {
        p1 = 0;
    }
    return BSScript_NativeFunction1_StubHandler_CallStub_TESObjectCELL_TESFaction(arSelf, target->pStub, p1, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_TESObjectCELL

// @f4 0x1413fa670  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_TESObjectCELL_void_TESNPC_MarshallAndDispatch {
class TESNPC;
class TESObjectCELL;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Variable& GetVariable(uint32_t auiIndex, uint32_t auiPageHint) const;
    Stack* rkParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    uint32_t uiIP;
    uint64_t kSelf_VarType;
    uint64_t kSelf_uiValue;
    uint32_t uiSize;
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
    uint64_t sName;
    uint64_t sObjName;
    uint64_t sStateName;
    uint64_t kRetType;
    uint64_t kDescTable_pEntries;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t sDocString;
    Callback pStub;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
inline BSScript::Variable& BSScript::StackFrame::GetVariable(uint32_t auiIndex, uint32_t auiPageHint) const { return *BSScript_Stack_GetStackFrameVariable(rkParent, this, auiIndex, auiPageHint); }
TESNPC* BSScript_TypeTraits_TESNPC_ExtractFromVariable(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction1_StubHandler_CallStub_TESObjectCELL_TESNPC(BSScript::Variable& baseValue, BSScript::NativeFunction1<TESObjectCELL, void, TESNPC*>::Callback callback, TESNPC* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t uipageHint = BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    A1 p1 = 0 < arStackFrame.uiSize ? BSScript_TypeTraits_TESNPC_ExtractFromVariable(&arStackFrame.GetVariable(0, uipageHint), arVM) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_TESObjectCELL_TESNPC(arSelf, pStub, p1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<TESObjectCELL, void, TESNPC*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_TESObjectCELL_void_TESNPC_MarshallAndDispatch

// @f4 0x1413fa710  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_TESObjectCELL_void_bool_MarshallAndDispatch {
class TESObjectCELL;

namespace BSScript {

// A script value: its raw type, then the value.  src: modding community (CommonLibF4 BSScript::Variable layout)
class Variable {
public:
    uint64_t VarType;
    union {
        int32_t i;
        uint32_t u;
        float f;
        uint64_t raw;
    } uiValue;
};

class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* rkParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    uint32_t uiIP;
    uint64_t kSelf_VarType;
    uint64_t kSelf_uiValue;
    uint32_t uiSize;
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
    uint64_t sName;
    uint64_t sObjName;
    uint64_t sStateName;
    uint64_t kRetType;
    uint64_t kDescTable_pEntries;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t sDocString;
    Callback pStub;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
uint32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* variable);

inline bool UnpackBool(BSScript::Variable* variable)
{
    return BSScript_TypeInfo_GetRawType(variable) == ::BSScript::TypeInfo_RawType::BOOL ? variable->uiValue.raw != 0 : false;
}

bool BSScript_NativeFunction1_StubHandler_CallStub_TESObjectCELL_bool(BSScript::Variable& baseValue, BSScript::NativeFunction1<TESObjectCELL, void, bool>::Callback callback, bool arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the arguments from the caller's stack frame and calls the native function with them.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t uipageHint = BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    A1 p1 = 0 < arStackFrame.uiSize ? UnpackBool(BSScript_Stack_GetStackFrameVariable(arStackFrame.rkParent, &arStackFrame, 0, uipageHint)) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_TESObjectCELL_bool(arSelf, pStub, p1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<TESObjectCELL, void, bool>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_TESObjectCELL_void_bool_MarshallAndDispatch

// @f4 0x1413fa7c0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_TESObjectCELL {
class Actor;
class BGSEncounterZone;
class BGSKeyword;
class BGSLocation;
class BGSSoundOutput;
class TESForm;
class TESNPC;
class TESObjectCELL;
class TESObjectREFR;

namespace GameScript {

class FormOrInventoryObj {
public:
    TESForm* pFormOrContainer;
    uint16_t usUniqueID;
};

class RefrOrInventoryObj {
public:
    RefrOrInventoryObj();

    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    uint16_t usUniqueID;
};

}  // namespace GameScript

namespace BSScript {

struct StaticFunctionTag {};

template <class T>
class ArrayWrapper {
public:
    uint64_t data;
};

class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
};

namespace Internal {
class VirtualMachine : public IVirtualMachine {};
}  // namespace Internal

class Stack;

class TypeInfo {
public:
    enum RawType : int32_t {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    RawType GetRawType() const;
    uint64_t uData;
};

class Variable {
public:
    TypeInfo VarType;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } uiValue;
};

class StackFrame {
public:
    Stack& rkParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    uint32_t uiIP;
    Variable kSelf;
    uint32_t uiSize;
    bool bInstructionsValid;
};

class Stack {
public:
    uint32_t GetPageForFrame(const StackFrame* apFrame) const;
    Variable& GetStackFrameVariable(const StackFrame* apFrame, uint32_t auiIndex, uint32_t auiPageHint);
};

class IFunction {
public:
    virtual ~IFunction();
    uint64_t unk08;
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
public:
    virtual ~NativeFunctionBase();
protected:
    virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, uint32_t auiStackID, Variable& arResultValue, const StackFrame& arStackFrame) const = 0;
public:
    void* sName;
    void* sObjName;
    void* sStateName;
    TypeInfo kRetType;
    void* pEntries;
    uint64_t descCounts;
    uint64_t flagsAndUser;
    void* sDocString;
};
}  // namespace NF_util

template <class T>
struct TypeTraits {
    static T ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static T GetFromStackFrame(const StackFrame& arFrame, uint32_t auiArg, uint32_t auiPage, IVirtualMachine& arVM) {
        if (auiArg < arFrame.uiSize) {
            return ExtractFromVariable(arFrame.rkParent.GetStackFrameVariable(&arFrame, auiArg, auiPage), arVM);
        }
        return T();
    }
};

template <>
inline float TypeTraits<float>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.VarType.GetRawType() == TypeInfo::kFloat) {
        return arVar.uiValue.f;
    }
    return 0.0f;
}

template <>
inline bool TypeTraits<bool>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.VarType.GetRawType() == TypeInfo::kBool) {
        return arVar.uiValue.raw != 0;
    }
    return false;
}

template <>
inline int32_t TypeTraits<int32_t>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.VarType.GetRawType() == TypeInfo::kInt) {
        return arVar.uiValue.i;
    }
    return 0;
}

template <>
inline uint32_t TypeTraits<uint32_t>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.VarType.GetRawType() == TypeInfo::kInt) {
        return arVar.uiValue.i < 0 ? 0U : static_cast<uint32_t>(arVar.uiValue.i);
    }
    return 0U;
}

template <>
struct TypeTraits<GameScript::FormOrInventoryObj> {
    static GameScript::FormOrInventoryObj GetFromStackFrame(const StackFrame& arFrame, uint32_t auiArg, uint32_t auiPage, IVirtualMachine& arVM);
};

template <class Base, class R, class A1, class A2>
class NativeFunction2 : public NF_util::NativeFunctionBase {
public:
    typedef R (*CallbackType)(IVirtualMachine*, uint32_t, Base*, A1, A2);

    struct DummyStruct {};

    template <class RetT, class P1, class P2, int N, class DummyT>
    struct StubHandler {
        static bool CallStub(Variable& arSelf, CallbackType apStub, P1 a1, P2 a2, Internal::VirtualMachine* apVM, uint32_t auiStackID, Variable& arResultValue);
    };

protected:
    virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, uint32_t auiStackID, Variable& arRetVal, const StackFrame& arStackFrame) const;

    CallbackType pStub;
};

// src: PC_PDB_2019 0x1413fa7c0
template <>
bool NativeFunction2<TESObjectCELL, void, float, float >::MarshallAndDispatch(
    Variable& arSelf,
    Internal::VirtualMachine& arVM,
    uint32_t auiStackID,
    Variable& arRetVal,
    const StackFrame& arStackFrame) const {
    uint32_t uipageHint = arStackFrame.rkParent.GetPageForFrame(&arStackFrame);
    float p1 = TypeTraits<float >::GetFromStackFrame(arStackFrame, 0, uipageHint, arVM);
    float p2 = TypeTraits<float >::GetFromStackFrame(arStackFrame, 1, uipageHint, arVM);
    return StubHandler<void, float, float, 0, DummyStruct >::CallStub(arSelf, pStub, p1, p2, &arVM, auiStackID, arRetVal);
}

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_TESObjectCELL

// @f4 0x1413fa8e0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction6_MarshallAndDispatch_TESObjectCELL {
class TESObjectCELL;

namespace BSScript {

class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t VarType;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } uiValue;
};

class StackFrame {
public:
    Stack* rkParent;
    void* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t kSelf_uiValue;
    uint32_t uiSize;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
int32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* var);
bool BSScript_NativeFunction6_StubHandler_CallStub_TESObjectCELL(BSScript::Variable& baseValue, void* callback, unsigned int arg1, unsigned int arg2, unsigned int arg3, unsigned int arg4, unsigned int arg5, unsigned int arg6, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline uint32_t UnpackUInt(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == ::BSScript::TypeInfo_RawType::INT ? (v->uiValue.i < 0 ? 0 : v->uiValue.i) : 0;
}

namespace BSScript {

template <class Base, class R, class A1, class A2, class A3, class A4, class A5, class A6>
class NativeFunction6 {
public:
    virtual ~NativeFunction6() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* pStub;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction6<TESObjectCELL, void, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t uipageHint = BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    uint32_t p1 = 0 < arStackFrame.uiSize ? UnpackUInt(BSScript_Stack_GetStackFrameVariable(arStackFrame.rkParent, &arStackFrame, 0, uipageHint)) : 0u;
    uint32_t p2 = 1 < arStackFrame.uiSize ? UnpackUInt(BSScript_Stack_GetStackFrameVariable(arStackFrame.rkParent, &arStackFrame, 1, uipageHint)) : 0u;
    uint32_t p3 = 2 < arStackFrame.uiSize ? UnpackUInt(BSScript_Stack_GetStackFrameVariable(arStackFrame.rkParent, &arStackFrame, 2, uipageHint)) : 0u;
    uint32_t p4 = 3 < arStackFrame.uiSize ? UnpackUInt(BSScript_Stack_GetStackFrameVariable(arStackFrame.rkParent, &arStackFrame, 3, uipageHint)) : 0u;
    uint32_t p5 = 4 < arStackFrame.uiSize ? UnpackUInt(BSScript_Stack_GetStackFrameVariable(arStackFrame.rkParent, &arStackFrame, 4, uipageHint)) : 0u;
    uint32_t p6 = 5 < arStackFrame.uiSize ? UnpackUInt(BSScript_Stack_GetStackFrameVariable(arStackFrame.rkParent, &arStackFrame, 5, uipageHint)) : 0u;
    return BSScript_NativeFunction6_StubHandler_CallStub_TESObjectCELL(arSelf, pStub, p1, p2, p3, p4, p5, p6, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction6_MarshallAndDispatch_TESObjectCELL

// @f4 0x1413faae0  bsscript/bsscripttypetraitsobject.inl:299
namespace ns_BSScript_TypeTraits_TESObjectCELL_TypeMatches {
extern "C" {
    int __fastcall BSScript_TypeInfo_GetRawType(void* obj);
    void** __fastcall BSScript_Variable_AsObjectReference(void* obj);
    void* __fastcall BSScript_Object_GetHandle(void* sub);
}

struct IObjectHandlePolicy {
    virtual void v0();
    virtual bool HandleIsType(uint32_t id, void* val);
};

extern "C" IObjectHandlePolicy* BSScript_Object_pHandlePolicy;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot(void* akVar) {
    bool bisObj = (BSScript_TypeInfo_GetRawType(akVar) == BSScript::TypeInfo_RawType::OBJECT);
    const bool& cond = bisObj;
    if (cond) {
        void* sub = *BSScript_Variable_AsObjectReference(akVar);
        if (sub && BSScript_Object_pHandlePolicy->HandleIsType(0x3f, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSScript_TypeTraits_TESObjectCELL_TypeMatches

// @f4 0x142adb700  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESObjectCELLBindings {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BGSTESObjectCELLBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESObjectCELLBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSTESObjectCELLBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSTESObjectCELLBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSTESObjectCELLBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESObjectCELLBindings

// @f4 0x142adb730  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSTESObjectCELLBindings {
extern unsigned char sEmptyStateNameC_BGSTESObjectCELLBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESObjectCELLBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSTESObjectCELLBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSTESObjectCELLBindings, "");
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSTESObjectCELLBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSTESObjectCELLBindings

// @f4 0x142adb760  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSTESObjectCELLBindings {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BGSTESObjectCELLBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BGSTESObjectCELLBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSTESObjectCELLBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSTESObjectCELLBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSTESObjectCELLBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSTESObjectCELLBindings

// @f4 0x142adb790  bsscript/bsscriptconstants.h:44
class BSFixedString;

extern BSFixedString sStateVarNameC_BGSTESObjectCELLBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BGSTESObjectCELLBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSTESObjectCELLBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSTESObjectCELLBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSTESObjectCELLBindings);
}

// @f4 0x142adb7c0  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectCELLBindings {
extern unsigned char sUngroupedPropertyGroupNameC_BGSTESObjectCELLBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectCELLBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectCELLBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSTESObjectCELLBindings, "");
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectCELLBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectCELLBindings

// @f4 0x142adb7f0  game/script/BGSGameScriptUtils.h:49
namespace ns_init_ScriptShared_sUserFlagConditional_BGSTESObjectCELLBindings {
class BSFixedString;

extern BSFixedString sUserFlagConditional_BGSTESObjectCELLBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_ScriptShared_sUserFlagConditional_BGSTESObjectCELLBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_ScriptShared_sUserFlagConditional_BGSTESObjectCELLBindings()
{
    BSFixedString_ctor_char(&sUserFlagConditional_BGSTESObjectCELLBindings, "conditional");
    atexit_atonexit(atexit_ScriptShared_sUserFlagConditional_BGSTESObjectCELLBindings);
}
}   // namespace ns_init_ScriptShared_sUserFlagConditional_BGSTESObjectCELLBindings

// @f4 0x142bfa550
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSTESObjectCELLBindings {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSScript::Constants::sBaseObjectNameC'

extern char sBaseObjectNameC_BGSTESObjectCELLBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESObjectCELLBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSTESObjectCELLBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSTESObjectCELLBindings

// @f4 0x142bfa560
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSScript::Constants::sEmptyStateNameC'

extern char sEmptyStateNameC_BGSTESObjectCELLBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESObjectCELLBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSTESObjectCELLBindings); }

// @f4 0x142bfa570
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSTESObjectCELLBindings {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSScript::Constants::sSelfVarNameC'

extern char sSelfVarNameC_BGSTESObjectCELLBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSTESObjectCELLBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSTESObjectCELLBindings); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSTESObjectCELLBindings

// @f4 0x142bfa580
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESObjectCELLBindings {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSScript::Constants::sStateVarNameC'

extern char sStateVarNameC_BGSTESObjectCELLBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSTESObjectCELLBindings() { BSFixedString_dtor(&sStateVarNameC_BGSTESObjectCELLBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESObjectCELLBindings

// @f4 0x142bfa590
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectCELLBindings {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSScript::Constants::sUngroupedPropertyGroupNameC'

extern char sUngroupedPropertyGroupNameC_BGSTESObjectCELLBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectCELLBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSTESObjectCELLBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectCELLBindings

// @f4 0x142bfa5a0
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'ScriptShared::sUserFlagConditional'

extern char sUserFlagConditional_BGSTESObjectCELLBindings;
void BSFixedString_dtor(void *object);

void atexit_ScriptShared_sUserFlagConditional_BGSTESObjectCELLBindings() { BSFixedString_dtor(&sUserFlagConditional_BGSTESObjectCELLBindings); }
