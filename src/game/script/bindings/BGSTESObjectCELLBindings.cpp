// Functions of game/script/bindings/BGSTESObjectCELLBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <cstdint>
#include <stdint.h>
#include <utility>
#include <new>

// @f4 0x1413f7b70
namespace ns_GameScript_mem_Cell_EnableFastTravel {
void TESObjectCELL_SetCantTravelFrom(char*, bool);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void GameScript_mem_Cell_EnableFastTravel(char* arg0, char* arg1, char* arg2, uint8_t arg3)
{
    bool value1 = arg3 == 0;
    TESObjectCELL_SetCantTravelFrom(arg2, value1);
}
}   // namespace ns_GameScript_mem_Cell_EnableFastTravel

// @f4 0x1413f7b90
namespace ns_GameScript_mem_Cell_GetActorOwner {
struct Form {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
    uint8_t unk19;
    uint8_t formType;
};

Form* TESObjectCELL_GetOwner(void* key);

// GameScript_mem_Cell_GetActorOwner: looks up a form by its third argument and returns it only when its type is 0x2d.  src: reasoned name (placeholder kept)
Form* GameScript_mem_Cell_GetActorOwner(void* unused1, void* unused2, void* key)
{
    Form* result = 0;
    Form* form = TESObjectCELL_GetOwner(key);
    if (form && form->formType == 0x2d)
        result = form;
    return result;
}
}   // namespace ns_GameScript_mem_Cell_GetActorOwner

// @f4 0x1413f7bc0
namespace ns_GameScript_mem_Cell_GetFactionOwner {
struct Form
{
    char pad00[0x1a];
    uint8_t type;
};

Form* TESObjectCELL_GetOwner(void* id);

Form* GameScript_mem_Cell_GetFactionOwner(void* a, void* b, void* id)
{
    Form* result = 0;
    Form* form = TESObjectCELL_GetOwner(id);
    if (form && form->type == 0xe)
        result = form;
    return result;
}
}   // namespace ns_GameScript_mem_Cell_GetFactionOwner

// @f4 0x1413f7bf0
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
bool mem_Cell_IsLoaded(BSScript::IVirtualMachine*, unsigned int, TESObjectCELL* apCell)
{
    return tes->IsCellLoaded(apCell, false);
}

}
}   // namespace ns_GameScript_mem_Cell_IsLoaded

// @f4 0x1413f7c10
namespace ns_GameScript_mem_Cell_Reset {
uint8_t TES_IsCellLoaded(char*, char*, uint32_t);
void GameScript_LogFormError_BGSGameScriptUtils(char*, const char*, char*, uint32_t, uint32_t);
void TESObjectCELL_SetDetachTime_u_int_bool(char*, uint32_t, uint32_t);
extern char* tes_2;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void GameScript_mem_Cell_Reset(char* arg0, uint32_t arg1, char* arg2)
{
    char* value1 = tes_2;
    uint8_t result2 = TES_IsCellLoaded(value1, arg2, 0);
    if (result2 != 0) {
        GameScript_LogFormError_BGSGameScriptUtils(arg2, "is loaded or buffered to be loaded - resetting will be postponed and odd things may happen", arg0, arg1, 0x1);
    }
    uint32_t value5 = arg1 | 0xffffffff;
    TESObjectCELL_SetDetachTime_u_int_bool(arg2, value5, 0);
}
}   // namespace ns_GameScript_mem_Cell_Reset

// @f4 0x1413f7c80
namespace ns_GameScript_mem_Cell_SetFogColor {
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
}   // namespace ns_GameScript_mem_Cell_SetFogColor

// @f4 0x1413f7d70
namespace ns_GameScript_BindTESObjectCELLTypeToScript {
struct VirtualObject {
  virtual void Unknown00();
  virtual void Unknown08();
  virtual void Unknown10();
  virtual void Unknown18();
  virtual void Unknown20();
  virtual void Unknown28();
  virtual void Unknown30();
  virtual void GetName(int value, const char *text);
};

void GameScript_BindTESObjectCELLTypeToScript(void *object) {
  VirtualObject *nested = *reinterpret_cast<VirtualObject **>(object);
  nested->GetName(0x3f, "Cell");
}
}   // namespace ns_GameScript_BindTESObjectCELLTypeToScript

// @f4 0x1413f7d90
namespace ns_GameScript_BindTESObjectCELLToScript {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised
extern __declspec(thread) int32_t etMemContextS_2; // allocation context of the current thread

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
        previous = etMemContextS_2;
        etMemContextS_2 = context;
    }
    void Leave() { etMemContextS_2 = previous; }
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

NativeFunction* BSScript_NF_util_NativeFunctionBase_ctor_char_char_bool_u_int(NativeFunction* function, const char* name, const char* scriptClass, bool isStatic,
                              uint32_t parameterCount);
extern const void* const BSScript_NativeFunction1_TESObjectCELL_void_bool_vftable[];
void GameScript_mem_Cell_EnableFastTravel();
NativeFunction* BSScript_NativeFunction0_TESObjectCELL_TESNPC_ctor(NativeFunction*, const char* name, const char* scriptClass, NativeCallback callback, VirtualMachine*& machine);
void GameScript_mem_Cell_GetActorOwner();
NativeFunction* BSScript_NativeFunction0_TESObjectCELL_TESFaction_ctor(NativeFunction*, const char* name, const char* scriptClass, NativeCallback callback, VirtualMachine*& machine);
void GameScript_mem_Cell_GetFactionOwner();
extern const void* const BSScript_NativeFunction0_TESObjectCELL_bool_vftable[];
void GameScript_BindTESObjectCELLToScript_mem_Cell_IsAttached_Cell_IsAttached();
void GameScript_BindTESObjectCELLToScript_mem_Cell_IsInterior_Cell_IsInterior();
void GameScript_mem_Cell_IsLoaded();
extern const void* const BSScript_NativeFunction0_TESObjectCELL_void_vftable[];
void GameScript_mem_Cell_Reset();
NativeFunction* BSScript_NativeFunction1_TESObjectCELL_void_TESNPC_ctor(NativeFunction*, const char* name, const char* scriptClass, NativeCallback callback, VirtualMachine*& machine);
void GameScript_BindTESObjectCELLToScript_mem_Cell_SetActorOwner_Cell_SetActorOwner();
NativeFunction* BSScript_NativeFunction1_TESObjectCELL_void_TESFaction_ctor(NativeFunction*, const char* name, const char* scriptClass, NativeCallback callback, VirtualMachine*& machine);
void GameScript_BindTESObjectCELLToScript_mem_Cell_SetFactionOwner_Cell_SetFactionOwner();
NativeFunction* BSScript_NativeFunction6_ctor_BGSTESObjectCELLBindings(NativeFunction*, const char* name, const char* scriptClass, NativeCallback callback, VirtualMachine*& machine);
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
    BSScript_NF_util_NativeFunctionBase_ctor_char_char_bool_u_int(function, name, scriptClass, isStatic, 1);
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

typedef NativeFunction* (*ObjectFunctionConstructor)(NativeFunction* function, const char* name,
                                                     const char* scriptClass, NativeCallback callback,
                                                     VirtualMachine*& machine);

inline NativeFunction* NewObjectFunction(ObjectFunctionConstructor construct, const char* name,
                                         const char* scriptClass, NativeCallback callback, VirtualMachine*& machine)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? construct(function, name, scriptClass, callback, machine) : 0;
}

inline NativeFunction* ConstructFunction0(NativeFunction* function, const char* name, const char* scriptClass,
                                          bool isStatic, NativeCallback callback, const void* dispatch, ScriptType::Kind result)
{
    BSScript_NF_util_NativeFunctionBase_ctor_char_char_bool_u_int(function, name, scriptClass, isStatic, 0);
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
    BSScript_NF_util_NativeFunctionBase_ctor_char_char_bool_u_int(function, name, scriptClass, isStatic, 2);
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

void GameScript_BindTESObjectCELLToScript(VirtualMachine*& machine)
{
    AllocationContext context;
    context.Enter(0x17);

    machine->BindNativeMethod(NewFunction1("EnableFastTravel", "Cell", false, GameScript_mem_Cell_EnableFastTravel, BSScript_NativeFunction1_TESObjectCELL_void_bool_vftable, ScriptType::kNone, ScriptType::kBoolean));
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction0_TESObjectCELL_TESNPC_ctor, "GetActorOwner", "Cell", GameScript_mem_Cell_GetActorOwner, machine));
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction0_TESObjectCELL_TESFaction_ctor, "GetFactionOwner", "Cell", GameScript_mem_Cell_GetFactionOwner, machine));
    machine->BindNativeMethod(NewFunction0("IsAttached", "Cell", false, GameScript_BindTESObjectCELLToScript_mem_Cell_IsAttached_Cell_IsAttached, BSScript_NativeFunction0_TESObjectCELL_bool_vftable, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction0("IsInterior", "Cell", false, GameScript_BindTESObjectCELLToScript_mem_Cell_IsInterior_Cell_IsInterior, BSScript_NativeFunction0_TESObjectCELL_bool_vftable, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction0("IsLoaded", "Cell", false, GameScript_mem_Cell_IsLoaded, BSScript_NativeFunction0_TESObjectCELL_bool_vftable, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction0("Reset", "Cell", false, GameScript_mem_Cell_Reset, BSScript_NativeFunction0_TESObjectCELL_void_vftable, ScriptType::kNone));
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction1_TESObjectCELL_void_TESNPC_ctor, "SetActorOwner", "Cell", GameScript_BindTESObjectCELLToScript_mem_Cell_SetActorOwner_Cell_SetActorOwner, machine));
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction1_TESObjectCELL_void_TESFaction_ctor, "SetFactionOwner", "Cell", GameScript_BindTESObjectCELLToScript_mem_Cell_SetFactionOwner_Cell_SetFactionOwner, machine));
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction6_ctor_BGSTESObjectCELLBindings, "SetFogColor", "Cell", GameScript_mem_Cell_SetFogColor, machine));
    machine->BindNativeMethod(NewFunction2("SetFogPlanes", "Cell", false, GameScript_mem_Cell_SetFogPlanes, BSScript_NativeFunction2_TESObjectCELL_void_float_float_vftable, ScriptType::kNone, ScriptType::kFloat, ScriptType::kFloat));
    machine->BindNativeMethod(NewFunction1("SetFogPower", "Cell", false, GameScript_BindTESObjectCELLToScript_mem_Cell_SetFogPower_Cell_SetFogPower, BSScript_NativeFunction1_TESObjectCELL_void_float_vftable, ScriptType::kNone, ScriptType::kFloat));
    machine->BindNativeMethod(NewFunction1("SetPublic", "Cell", false, GameScript_BindTESObjectCELLToScript_mem_Cell_SetPublic_Cell_SetPublic, BSScript_NativeFunction1_TESObjectCELL_void_bool_vftable, ScriptType::kNone, ScriptType::kBoolean));

    context.Leave();
}
}   // namespace ns_GameScript_BindTESObjectCELLToScript

// @f4 0x1413f8570
namespace ns_GameScript_BindTESObjectCELLToScript_mem_Cell_IsAttached_Cell_IsAttached {
struct Record
{
    unsigned char unknown[0x44];
    unsigned char value;
};

bool GameScript_BindTESObjectCELLToScript_mem_Cell_IsAttached_Cell_IsAttached(void*, void*, const Record* self)
{
    return self->value == 8;
}
}   // namespace ns_GameScript_BindTESObjectCELLToScript_mem_Cell_IsAttached_Cell_IsAttached

// @f4 0x1413f8580
namespace ns_GameScript_BindTESObjectCELLToScript_mem_Cell_IsInterior_Cell_IsInterior {
struct Record
{
    unsigned char unknown[0x40];
    unsigned char value;
};

unsigned char GameScript_BindTESObjectCELLToScript_mem_Cell_IsInterior_Cell_IsInterior(void*, void*, const Record* self)
{
    return (self->value & 0x1u) != 0;
}
}   // namespace ns_GameScript_BindTESObjectCELLToScript_mem_Cell_IsInterior_Cell_IsInterior

// @f4 0x1413f8590
namespace ns_GameScript_BindTESObjectCELLToScript_mem_Cell_SetActorOwner_Cell_SetActorOwner {
void TESObjectCELL_SetCellOwnership(void*, void*);

void GameScript_BindTESObjectCELLToScript_mem_Cell_SetActorOwner_Cell_SetActorOwner(void*, void*, void* object, void* value)
{
    TESObjectCELL_SetCellOwnership(object, value);
}
}   // namespace ns_GameScript_BindTESObjectCELLToScript_mem_Cell_SetActorOwner_Cell_SetActorOwner

// @f4 0x1413f85b0
namespace ns_GameScript_BindTESObjectCELLToScript_mem_Cell_SetFactionOwner_Cell_SetFactionOwner {
void TESObjectCELL_SetCellOwnership(void*, void*);

void GameScript_BindTESObjectCELLToScript_mem_Cell_SetFactionOwner_Cell_SetFactionOwner(void*, void*, void* object, void* value)
{
    TESObjectCELL_SetCellOwnership(object, value);
}
}   // namespace ns_GameScript_BindTESObjectCELLToScript_mem_Cell_SetFactionOwner_Cell_SetFactionOwner

// @f4 0x1413f85d0
namespace ns_GameScript_BindTESObjectCELLToScript_mem_Cell_SetFogPower_Cell_SetFogPower {
// Same code as 0x1413f1340 (matched). Original name unknown.

void TESObjectCELL_SetDataFogPower(void* a_target, float a_value);

void GameScript_BindTESObjectCELLToScript_mem_Cell_SetFogPower_Cell_SetFogPower(void* a_context, void* a_source, void* a_target, float a_value)
{
	TESObjectCELL_SetDataFogPower(a_target, a_value);
}
}   // namespace ns_GameScript_BindTESObjectCELLToScript_mem_Cell_SetFogPower_Cell_SetFogPower

// @f4 0x1413f85f0
namespace ns_GameScript_BindTESObjectCELLToScript_mem_Cell_SetPublic_Cell_SetPublic {
void TESObjectCELL_SetPublic(void*, bool);

void GameScript_BindTESObjectCELLToScript_mem_Cell_SetPublic_Cell_SetPublic(void*, void*, void* object, bool value)
{
    TESObjectCELL_SetPublic(object, value);
}
}   // namespace ns_GameScript_BindTESObjectCELLToScript_mem_Cell_SetPublic_Cell_SetPublic

// @f4 0x1413f8620
namespace ns_lambda_0e82ed1b_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* apList, void* apObject, unsigned int auiValue);

bool lambda_0e82ed1b_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(BSTSingletonSDMBase_pinstanceS_2 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_0e82ed1b_operator_call

// @f4 0x1413f86b0
namespace ns_lambda_c2207de8_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_c2207de8_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_c2207de8_operator_call

// @f4 0x1413f86d0
namespace ns_lambda_c2207de8_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool lambda_c2207de8_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_c2207de8_helper_func_cdecl

// @f4 0x1413f8ba0
namespace ns_BSScript_Internal_BindCObject_TESNPC_BGSTESObjectCELLBindings {
// src: reasoned from the code. Reference-counted payload: the vtable pointer sits at +0,
// the atomic reference count at +0x08 and the value the source validates at +0x10.
struct Payload {
    virtual ~Payload();
    volatile long references;   // +0x08
    int pad0c;
    void* value;                // +0x10
};

// src: reasoned from the code. The owner's link keeps the payload pointer at +0x08.
struct PayloadLink {
    void* unk00;
    Payload* payload;           // +0x08
};

// src: reasoned from the code. Resolver: slot 1 accepts an id plus a payload handle,
// slot 6 returns the default handle, slot 7 resolves a payload id (0x2B here).
struct PayloadResolver {
    virtual void vm00();
    virtual bool vm01(int id, void* payload);   // +0x08
    virtual void vm02();
    virtual void vm03();
    virtual void vm04();
    virtual void vm05();
    virtual void* vm06();                        // +0x30
    virtual void* vm07(int kind, void* key);     // +0x38
};

// src: reasoned from the code. Source: slot 12 reads the payload value into an id,
// slot 53 returns the service the dispatch is forwarded to.
struct PayloadSource {
    virtual void vm00();
    virtual void vm01();
    virtual void vm02();
    virtual void vm03();
    virtual void vm04();
    virtual void vm05();
    virtual void vm06();
    virtual void vm07();
    virtual void vm08();
    virtual void vm09();
    virtual void vm10();
    virtual void vm11();
    virtual bool vm12(void* value, int* id);     // +0x60
    virtual void vm13();
    virtual void vm14();
    virtual void vm15();
    virtual void vm16();
    virtual void vm17();
    virtual void vm18();
    virtual void vm19();
    virtual void vm20();
    virtual void vm21();
    virtual void vm22();
    virtual void vm23();
    virtual void vm24();
    virtual void vm25();
    virtual void vm26();
    virtual void vm27();
    virtual void vm28();
    virtual void vm29();
    virtual void vm30();
    virtual void vm31();
    virtual void vm32();
    virtual void vm33();
    virtual void vm34();
    virtual void vm35();
    virtual void vm36();
    virtual void vm37();
    virtual void vm38();
    virtual void vm39();
    virtual void vm40();
    virtual void vm41();
    virtual void vm42();
    virtual void vm43();
    virtual void vm44();
    virtual void vm45();
    virtual void vm46();
    virtual void vm47();
    virtual void vm48();
    virtual void vm49();
    virtual void vm50();
    virtual void vm51();
    virtual void vm52();
    virtual void* vm53();                        // +0x1a8
};

extern void BSScript_ObjectBindPolicy_BindObject(void* service, PayloadLink** owner, void* handle);

// src: reasoned name. Resolves the payload held by the owner's link, validates it against
// the owning object, and forwards the resolved handle to the service when it is accepted.
void BSScript_Internal_BindCObject_TESNPC_BGSTESObjectCELLBindings(PayloadLink** self, void* key, PayloadResolver* resolver,
                   PayloadSource* source)
{
    int id = 0;
    Payload* held = 0;
    if ((*self)->payload) {
        held = (*self)->payload;
        _InterlockedIncrement(&held->references);
    }

    if (source->vm12(&held->value, &id)) {
        void* handle = resolver->vm07(0x2d, key);
        if (resolver->vm01(id, handle) || handle == resolver->vm06()) {
            BSScript_ObjectBindPolicy_BindObject(source->vm53(), self, handle);
        }
    }

    if (held && _InterlockedDecrement(&held->references) == 0) {
        delete held;
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_TESNPC_BGSTESObjectCELLBindings

// @f4 0x1413f8c70
namespace ns_BSScript_Internal_BindCObject_TESFaction_BGSTESObjectCELLBindings {
// src: reasoned from the code. Reference-counted payload: the vtable pointer sits at +0,
// the atomic reference count at +0x08 and the value the source validates at +0x10.
struct Payload {
    virtual ~Payload();
    volatile long references;   // +0x08
    int pad0c;
    void* value;                // +0x10
};

// src: reasoned from the code. The owner's link keeps the payload pointer at +0x08.
struct PayloadLink {
    void* unk00;
    Payload* payload;           // +0x08
};

// src: reasoned from the code. Resolver: slot 1 accepts an id plus a payload handle,
// slot 6 returns the default handle, slot 7 resolves a payload id (0x2B here).
struct PayloadResolver {
    virtual void vm00();
    virtual bool vm01(int id, void* payload);   // +0x08
    virtual void vm02();
    virtual void vm03();
    virtual void vm04();
    virtual void vm05();
    virtual void* vm06();                        // +0x30
    virtual void* vm07(int kind, void* key);     // +0x38
};

// src: reasoned from the code. Source: slot 12 reads the payload value into an id,
// slot 53 returns the service the dispatch is forwarded to.
struct PayloadSource {
    virtual void vm00();
    virtual void vm01();
    virtual void vm02();
    virtual void vm03();
    virtual void vm04();
    virtual void vm05();
    virtual void vm06();
    virtual void vm07();
    virtual void vm08();
    virtual void vm09();
    virtual void vm10();
    virtual void vm11();
    virtual bool vm12(void* value, int* id);     // +0x60
    virtual void vm13();
    virtual void vm14();
    virtual void vm15();
    virtual void vm16();
    virtual void vm17();
    virtual void vm18();
    virtual void vm19();
    virtual void vm20();
    virtual void vm21();
    virtual void vm22();
    virtual void vm23();
    virtual void vm24();
    virtual void vm25();
    virtual void vm26();
    virtual void vm27();
    virtual void vm28();
    virtual void vm29();
    virtual void vm30();
    virtual void vm31();
    virtual void vm32();
    virtual void vm33();
    virtual void vm34();
    virtual void vm35();
    virtual void vm36();
    virtual void vm37();
    virtual void vm38();
    virtual void vm39();
    virtual void vm40();
    virtual void vm41();
    virtual void vm42();
    virtual void vm43();
    virtual void vm44();
    virtual void vm45();
    virtual void vm46();
    virtual void vm47();
    virtual void vm48();
    virtual void vm49();
    virtual void vm50();
    virtual void vm51();
    virtual void vm52();
    virtual void* vm53();                        // +0x1a8
};

extern void BSScript_ObjectBindPolicy_BindObject(void* service, PayloadLink** owner, void* handle);

// src: reasoned name. Resolves the payload held by the owner's link, validates it against
// the owning object, and forwards the resolved handle to the service when it is accepted.
void BSScript_Internal_BindCObject_TESFaction_BGSTESObjectCELLBindings(PayloadLink** self, void* key, PayloadResolver* resolver,
                   PayloadSource* source)
{
    int id = 0;
    Payload* held = 0;
    if ((*self)->payload) {
        held = (*self)->payload;
        _InterlockedIncrement(&held->references);
    }

    if (source->vm12(&held->value, &id)) {
        void* handle = resolver->vm07(0xe, key);
        if (resolver->vm01(id, handle) || handle == resolver->vm06()) {
            BSScript_ObjectBindPolicy_BindObject(source->vm53(), self, handle);
        }
    }

    if (held && _InterlockedDecrement(&held->references) == 0) {
        delete held;
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_TESFaction_BGSTESObjectCELLBindings

// @f4 0x1413f8f00
namespace ns_BSScript_NativeFunction0_TESObjectCELL_void_ctor {
extern __declspec(thread) unsigned int etMemContextS_2;
void BSScript_NF_util_NativeFunctionBase_ctor_char_char_bool_u_int(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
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
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS_2; etMemContextS_2 = auiContext; }
	~ContextScope() { etMemContextS_2 = uiSaved; }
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

NativeFunction* BSScript_NativeFunction0_TESObjectCELL_void_ctor(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	BSScript_NF_util_NativeFunctionBase_ctor_char_char_bool_u_int(apThis, apName, apObject, false, 0);
	apThis->pCallback = apCallback;
	apThis->vptr = BSScript_NativeFunction0_TESObjectCELL_void_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction0_TESObjectCELL_void_ctor

// @f4 0x1413f8f80
namespace ns_BSScript_NativeFunction0_TESObjectCELL_bool_ctor {
extern char BSScript_NativeFunction0_TESObjectCELL_bool_vftable;
extern __declspec(thread) int etMemContextS_2;
void BSScript_NF_util_NativeFunctionBase_ctor_char_char_bool_u_int(void* object, void* first, void* second, int third, int fourth);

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
        previous = etMemContextS_2;
        etMemContextS_2 = tag;
    }
    ~ScopedTag() { etMemContextS_2 = previous; }
};

struct Function {
    void* vtable;
    char field_08[0x20];
    TypeCode returnType;
    char field_30[0x20];
    void* callback;
};

// Constructs a function object: base setup, vtable, callback and return type.
Function* BSScript_NativeFunction0_TESObjectCELL_bool_ctor(Function* object, void* first, void* second, void* callback) {
    BSScript_NF_util_NativeFunctionBase_ctor_char_char_bool_u_int(object, first, second, 0, 0);
    object->callback = callback;
    object->vtable = &BSScript_NativeFunction0_TESObjectCELL_bool_vftable;
    TypeCode code;
    code.fields.type = 5;
    ScopedTag scope(5);
    object->returnType = code;
    return object;
}
}   // namespace ns_BSScript_NativeFunction0_TESObjectCELL_bool_ctor

// @f4 0x1413f9000
namespace ns_BSScript_NativeFunction1_TESObjectCELL_void_float_ctor {
extern __declspec(thread) unsigned int etMemContextS_2;
void BSScript_NF_util_NativeFunctionBase_ctor_char_char_bool_u_int(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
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
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS_2; etMemContextS_2 = auiContext; }
	~ContextScope() { etMemContextS_2 = uiSaved; }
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

NativeFunction* BSScript_NativeFunction1_TESObjectCELL_void_float_ctor(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	BSScript_NF_util_NativeFunctionBase_ctor_char_char_bool_u_int(apThis, apName, apObject, false, 1);
	apThis->pCallback = apCallback;
	apThis->vptr = BSScript_NativeFunction1_TESObjectCELL_void_float_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(4);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction1_TESObjectCELL_void_float_ctor

// @f4 0x1413f92a0
namespace ns_BSScript_NativeFunction1_TESObjectCELL_void_bool_ctor {
extern char BSScript_NativeFunction1_TESObjectCELL_void_bool_vftable;
extern __declspec(thread) int etMemContextS_2;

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
        previous = etMemContextS_2;
        etMemContextS_2 = tag;
    }
    ~AllocationTagScope() { etMemContextS_2 = previous; }
};

void BSScript_NF_util_NativeFunctionBase_ctor_char_char_bool_u_int(ScopeObject* object, void* first, void* second, void* third, int flag);

// Constructs the object, then fills two type descriptors under a tag scope.
ScopeObject* BSScript_NativeFunction1_TESObjectCELL_void_bool_ctor(ScopeObject* object, void* first, void* second, void* extra)
{
    BSScript_NF_util_NativeFunctionBase_ctor_char_char_bool_u_int(object, first, second, 0, 1);
    object->vtable = &BSScript_NativeFunction1_TESObjectCELL_void_bool_vftable;
    object->field_50 = extra;
    AllocationTagScope scope(0x12);
    object->field_28 = TypeDesc(0);
    SlotOwner* owner = object->field_30;
    owner->type = TypeDesc(5);
    return object;
}
}   // namespace ns_BSScript_NativeFunction1_TESObjectCELL_void_bool_ctor

// @f4 0x1413f9340
namespace ns_BSScript_NativeFunction2_TESObjectCELL_void_float_float_ctor {
extern __declspec(thread) unsigned int etMemContextS_2;
void BSScript_NF_util_NativeFunctionBase_ctor_char_char_bool_u_int(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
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
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS_2; etMemContextS_2 = auiContext; }
	~ContextScope() { etMemContextS_2 = uiSaved; }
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

NativeFunction* BSScript_NativeFunction2_TESObjectCELL_void_float_float_ctor(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	BSScript_NF_util_NativeFunctionBase_ctor_char_char_bool_u_int(apThis, apName, apObject, false, 2);
	apThis->pCallback = apCallback;
	apThis->vptr = BSScript_NativeFunction2_TESObjectCELL_void_float_float_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(4);
		kArray[1].kType = TypeInfo(4);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction2_TESObjectCELL_void_float_float_ctor

// @f4 0x1413f93f0
namespace ns_BSScript_NativeFunction6_ctor_BGSTESObjectCELLBindings {
extern __declspec(thread) unsigned int etMemContextS_2;
void BSScript_NF_util_NativeFunctionBase_ctor_char_char_bool_u_int(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction6_vftable_3[];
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
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS_2; etMemContextS_2 = auiContext; }
	~ContextScope() { etMemContextS_2 = uiSaved; }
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

NativeFunction* BSScript_NativeFunction6_ctor_BGSTESObjectCELLBindings(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	BSScript_NF_util_NativeFunctionBase_ctor_char_char_bool_u_int(apThis, apName, apObject, false, 6);
	apThis->pCallback = apCallback;
	apThis->vptr = BSScript_NativeFunction6_vftable_3;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(3);
		kArray[1].kType = TypeInfo(3);
		kArray[2].kType = TypeInfo(3);
		kArray[3].kType = TypeInfo(3);
		kArray[4].kType = TypeInfo(3);
		kArray[5].kType = TypeInfo(3);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction6_ctor_BGSTESObjectCELLBindings

// @f4 0x1413f95b0
namespace ns_BSScript_NativeFunction0_TESObjectCELL_TESFaction_scalar_deleting_dtor {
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
}   // namespace ns_BSScript_NativeFunction0_TESObjectCELL_TESFaction_scalar_deleting_dtor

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
namespace ns_BSScript_NativeFunction1_TESObjectCELL_void_float_scalar_deleting_dtor {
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
}   // namespace ns_BSScript_NativeFunction1_TESObjectCELL_void_float_scalar_deleting_dtor

// @f4 0x1413f9790
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_BGSTESObjectCELLBindings {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_dtor_BGSTESObjectCELLBindings(void* apArg1, int apArg2)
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
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_BGSTESObjectCELLBindings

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
struct MemoryManager;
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
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_BGSTESObjectCELLBindings {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_dtor_BGSTESObjectCELLBindings(void* apArg1, int apArg2)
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
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_BGSTESObjectCELLBindings

// @f4 0x1413f9910
namespace ns_BSScript_NativeFunction6_scalar_deleting_dtor_BGSTESObjectCELLBindings {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction6_scalar_deleting_dtor_BGSTESObjectCELLBindings(void* apArg1, int apArg2)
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
}   // namespace ns_BSScript_NativeFunction6_scalar_deleting_dtor_BGSTESObjectCELLBindings

// @f4 0x1413f9ab0
namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_BGSTESObjectCELLBindings_3 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction0_StubHandler_CallStub_BGSTESObjectCELLBindings_3: looks up the item for a context and hands it to a callback; then the script result is reset to a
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

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item);

Item* BSScript_TypeTraits_TESObjectCELL_ExtractFromVariable(ItemSource* source, void* context);

bool BSScript_NativeFunction0_StubHandler_CallStub_BGSTESObjectCELLBindings_3(ItemSource* source, ItemCallback callback, void* context, uint32_t argument, Variable* result)
{
    bool found = true;
    Item* item = BSScript_TypeTraits_TESObjectCELL_ExtractFromVariable(source, context);
    if (item)
        callback(context, argument, item);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*result);
    return found;
}
}   // namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_BGSTESObjectCELLBindings_3

// @f4 0x1413f9b90
namespace ns_BSScript_NativeFunction6_StubHandler_CallStub_BGSTESObjectCELLBindings {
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
extern "C" void* BSScript_TypeTraits_TESObjectCELL_ExtractFromVariable(void* stack, void* vm);
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction)(void* vm, uint32_t stackID, void* object, uint32_t first, uint32_t second, uint32_t third, uint32_t fourth, uint32_t fifth, uint32_t sixth);

// src: reasoned name (unpacks the object, calls the native function pointer with 6 more arguments, then resets the result to none)
bool CallNativeFunction(void* stack, NativeFunction function, uint32_t first, uint32_t second, uint32_t third, uint32_t fourth, uint32_t fifth, uint32_t sixth, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    bool succeeded = true;
    void* object = BSScript_TypeTraits_TESObjectCELL_ExtractFromVariable(stack, vm);
    if (object)
        function(vm, stackID, object, first, second, third, fourth, fifth, sixth);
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
}   // namespace ns_BSScript_NativeFunction6_StubHandler_CallStub_BGSTESObjectCELLBindings

// @f4 0x1413f9cc0
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_BGSTESObjectCELLBindings {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction1_StubHandler_CallStub_BGSTESObjectCELLBindings: looks up the item for a context and hands it to a callback with one extra float; then the script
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

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, float extra);

Item* BSScript_TypeTraits_TESObjectCELL_ExtractFromVariable(ItemSource* source, void* context);

bool BSScript_NativeFunction1_StubHandler_CallStub_BGSTESObjectCELLBindings(ItemSource* source, ItemCallback callback, float extra, void* context, uint32_t argument,
                   Variable* result)
{
    bool found = true;
    Item* item = BSScript_TypeTraits_TESObjectCELL_ExtractFromVariable(source, context);
    if (item)
        callback(context, argument, item, extra);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*result);
    return found;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_BGSTESObjectCELLBindings

// @f4 0x1413f9da0
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_BGSTESObjectCELLBindings {
// A two-word value: a type word whose low half is the kind, and the payload.
struct TypedValue {
    union {
        uint64_t raw;
        uint32_t kind;
    } type;
    void* payload;
};

typedef void (*TypedValueHandler)(void* context, uint32_t arg, void* entry, float x, float y);

extern TypedValue BSScript_Variable_QNoneValue_noneVar;   // the shared empty value
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;     // its initialization guard
void atexit_BSScript_Variable_QNoneValue_noneVar_address();              // destroys the empty value at exit
void* BSScript_TypeTraits_TESObjectCELL_ExtractFromVariable(void* owner, void* context);
int atexit_atonexit(void (*func)());
void BSScript_Variable_Assign(TypedValue* dest, const TypedValue* source);   // assigns a value
void BSScript_Variable_Cleanup(TypedValue* value);                            // releases a value

// src: reasoned name (looks up the entry for a context, runs the handler on it, then resets the result to the empty value)
bool InvokeEntryHandlerAndResetResult(void* owner, TypedValueHandler handler, float x, float y, void* context, uint32_t arg, TypedValue* result)
{
    bool found = true;
    void* entry = BSScript_TypeTraits_TESObjectCELL_ExtractFromVariable(owner, context);
    if (entry) {
        handler(context, arg, entry, x, y);
    } else {
        found = false;
    }
    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.type.raw = 0;
        BSScript_Variable_QNoneValue_noneVar.type.kind = 0;
        BSScript_Variable_QNoneValue_noneVar.payload = nullptr;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar_address);
    }
    TypedValue empty;
    empty.type.raw = 0;
    empty.type.kind = 0;
    empty.payload = nullptr;
    BSScript_Variable_Assign(&empty, &BSScript_Variable_QNoneValue_noneVar);
    uint64_t previousType = result->type.raw;
    result->type.raw = empty.type.raw;
    empty.type.raw = previousType;
    void* emptyPayload = empty.payload;
    empty.payload = result->payload;
    result->payload = emptyPayload;
    BSScript_Variable_Cleanup(&empty);
    return found;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_BGSTESObjectCELLBindings

// @f4 0x1413f9ea0
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_BGSTESObjectCELLBindings_2 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction1_StubHandler_CallStub_BGSTESObjectCELLBindings_2: looks up the item for a context and hands it to a callback with one extra value; then the script result is reset to a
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

Item* BSScript_TypeTraits_TESObjectCELL_ExtractFromVariable(ItemSource* source, void* context);

bool BSScript_NativeFunction1_StubHandler_CallStub_BGSTESObjectCELLBindings_2(ItemSource* source, ItemCallback callback, void* extra, void* context, uint32_t argument,
                   Variable* result)
{
    bool found = true;
    Item* item = BSScript_TypeTraits_TESObjectCELL_ExtractFromVariable(source, context);
    if (item)
        callback(context, argument, item, extra);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*result);
    return found;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_BGSTESObjectCELLBindings_2

// @f4 0x1413f9f80
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_BGSTESObjectCELLBindings_3 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction1_StubHandler_CallStub_BGSTESObjectCELLBindings_3: looks up the item for a context and hands it to a callback with one extra value; then the script result is reset to a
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

Item* BSScript_TypeTraits_TESObjectCELL_ExtractFromVariable(ItemSource* source, void* context);

bool BSScript_NativeFunction1_StubHandler_CallStub_BGSTESObjectCELLBindings_3(ItemSource* source, ItemCallback callback, void* extra, void* context, uint32_t argument,
                   Variable* result)
{
    bool found = true;
    Item* item = BSScript_TypeTraits_TESObjectCELL_ExtractFromVariable(source, context);
    if (item)
        callback(context, argument, item, extra);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*result);
    return found;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_BGSTESObjectCELLBindings_3

// @f4 0x1413fa060
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_BGSTESObjectCELLBindings_4 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction1_StubHandler_CallStub_BGSBGSSoundCategorySnapshotBindings: looks up the item for a context and hands it to a callback with one extra float; then the script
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

Item* BSScript_TypeTraits_TESObjectCELL_ExtractFromVariable(ItemSource* source, void* context);

bool BSScript_NativeFunction1_StubHandler_CallStub_BGSTESObjectCELLBindings_4(ItemSource* source, ItemCallback callback, bool extra, void* context, uint32_t argument,
                   Variable* result)
{
    bool found = true;
    Item* item = BSScript_TypeTraits_TESObjectCELL_ExtractFromVariable(source, context);
    if (item)
        callback(context, argument, item, extra);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*result);
    return found;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_BGSTESObjectCELLBindings_4

// @f4 0x1413fa140
namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_BGSTESObjectCELLBindings_4 {
// src: RTTI
class Actor;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// The script virtual machine's interface as the native stubs see it; only passed on here.
struct IVirtualMachine;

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
struct Variable_1413fa140
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_1413fa140(int abValue)
	{
		uiValue = 0;
		VarType = TypeInfo(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_1413fa140() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (VarType.BSScript_TypeInfo_GetRawType() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_1413fa140& operator=(Variable_1413fa140&& arOther)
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
Actor* BSScript_TypeTraits_TESObjectCELL_ExtractFromVariable(const Variable_14139e0e0& arVariable, IVirtualMachine& arVM);

// The native call stub for a no-argument script function on an actor that returns a boolean.
// Resolves the bound object, calls the native stub on it and stores the boolean result in arRetValue.
// Returns false when the object cannot be resolved.
bool BSScript_NativeFunction0_StubHandler_CallStub_BGSTESObjectCELLBindings_4(Variable_14139e0e0& arSelf, bool (*apStub)(IVirtualMachine*, unsigned int, Actor*),
	BSScript::Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable_1413fa140& arRetValue)
{
	Actor* pSelf = BSScript_TypeTraits_TESObjectCELL_ExtractFromVariable(arSelf, *reinterpret_cast<IVirtualMachine*>(apVM));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_1413fa140 kResult(apStub(reinterpret_cast<IVirtualMachine*>(apVM), auiStackID, pSelf));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_BGSTESObjectCELLBindings_4

// @f4 0x1413fa200
namespace ns_BSScript_TypeTraits_TESObjectCELL_ExtractFromVariable {
// The component handed between the validation calls.  src: reasoned name
struct ValidationComponent {
    uint64_t unknown;
};

// The object being validated.  src: reasoned name
struct ValidationTarget {
    uint64_t unknown;
};

// The global manager the checks run through.  Its slots are called at +0x08,
// +0x18 and +0x60 of the vtable.  src: reasoned name
struct ValidationManager {
    virtual void slot0();
    virtual bool checkCode(int32_t code, uint64_t value);     // 0x08
    virtual void slot2();
    virtual bool checkValue(uint64_t value);                  // 0x18
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual int32_t finish(int32_t code, uint64_t value);     // 0x60
};

extern "C" int32_t BSScript_TypeInfo_GetRawType(ValidationTarget* target);
extern "C" ValidationComponent** BSScript_Variable_AsObjectReference(ValidationTarget* target);
extern "C" uint64_t BSScript_Object_GetHandle(ValidationComponent* component);
extern ValidationManager* BSScript_Object_pHandlePolicy;

// Runs the target through the manager's validation steps.  src: reasoned name
int32_t ValidationTarget_Validate(ValidationTarget* target)
{
    bool valid = BSScript_TypeInfo_GetRawType(target) == 1;
    if (valid)
    {
        ValidationComponent* component = *BSScript_Variable_AsObjectReference(target);
        if (component != 0)
        {
            if (!BSScript_Object_pHandlePolicy->checkCode(0x3f, BSScript_Object_GetHandle(component)))
                return false;
            component = *BSScript_Variable_AsObjectReference(target);
            if (component == 0)
                return false;
            uint64_t value = BSScript_Object_GetHandle(component);
            if (BSScript_Object_pHandlePolicy->checkValue(value))
                return BSScript_Object_pHandlePolicy->finish(0x3f, value);
            else
                return false;
        }
        return false;
    }
    return valid;
}
}   // namespace ns_BSScript_TypeTraits_TESObjectCELL_ExtractFromVariable

// @f4 0x1413fa2c0
namespace ns_BSScript_TypeTraits_TESNPC_GetFromStackFrame {
struct Entry;

struct Owner
{
    void* vm;               // 0x00
    char pad08[0x38 - 0x8];
    uint32_t count;         // 0x38

    void* BSScript_TypeTraits_TESNPC_GetFromStackFrame(uint32_t index, uint32_t a, void* b);
};

Entry* BSScript_Stack_GetStackFrameVariable(void* vm, Owner* owner, uint32_t index, uint32_t a);
void* BSScript_TypeTraits_TESNPC_ExtractFromVariable(Entry* entry, void* b);

void* Owner::BSScript_TypeTraits_TESNPC_GetFromStackFrame(uint32_t index, uint32_t a, void* b)
{
    if (index < count)
        return BSScript_TypeTraits_TESNPC_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(vm, this, index, a), b);
    return 0;
}
}   // namespace ns_BSScript_TypeTraits_TESNPC_GetFromStackFrame

// @f4 0x1413fa300
namespace ns_BSScript_NativeFunction0_TESObjectCELL_TESFaction_HasStub {
class TESFile {
public:
    bool BSScript_NativeFunction0_TESObjectCELL_TESFaction_HasStub();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::BSScript_NativeFunction0_TESObjectCELL_TESFaction_HasStub()
{
    return handle != 0;
}
}   // namespace ns_BSScript_NativeFunction0_TESObjectCELL_TESFaction_HasStub

// @f4 0x1413fa310
namespace ns_BSScript_NativeFunction0_TESObjectCELL_TESNPC_HasStub {
class TESFile {
public:
    bool BSScript_NativeFunction0_TESObjectCELL_TESNPC_HasStub();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::BSScript_NativeFunction0_TESObjectCELL_TESNPC_HasStub()
{
    return handle != 0;
}
}   // namespace ns_BSScript_NativeFunction0_TESObjectCELL_TESNPC_HasStub

// @f4 0x1413fa320
namespace ns_BSScript_NativeFunction0_TESObjectCELL_void_HasStub {
class TESFile {
public:
    bool BSScript_NativeFunction0_TESObjectCELL_void_HasStub();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::BSScript_NativeFunction0_TESObjectCELL_void_HasStub()
{
    return handle != 0;
}
}   // namespace ns_BSScript_NativeFunction0_TESObjectCELL_void_HasStub

// @f4 0x1413fa330
namespace ns_BSScript_NativeFunction0_TESObjectCELL_bool_HasStub {
class TESFile {
public:
    bool BSScript_NativeFunction0_TESObjectCELL_bool_HasStub();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::BSScript_NativeFunction0_TESObjectCELL_bool_HasStub()
{
    return handle != 0;
}
}   // namespace ns_BSScript_NativeFunction0_TESObjectCELL_bool_HasStub

// @f4 0x1413fa340
namespace ns_BSScript_NativeFunction1_TESObjectCELL_void_float_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_TESObjectCELL_void_float_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_TESObjectCELL_void_float_HasStub

// @f4 0x1413fa350
namespace ns_BSScript_NativeFunction1_TESObjectCELL_void_TESFaction_HasStub {
class TESFile {
public:
    bool BSScript_NativeFunction1_TESObjectCELL_void_TESFaction_HasStub();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::BSScript_NativeFunction1_TESObjectCELL_void_TESFaction_HasStub()
{
    return handle != 0;
}
}   // namespace ns_BSScript_NativeFunction1_TESObjectCELL_void_TESFaction_HasStub

// @f4 0x1413fa360
namespace ns_BSScript_NativeFunction1_TESObjectCELL_void_TESNPC_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_TESObjectCELL_void_TESNPC_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_TESObjectCELL_void_TESNPC_HasStub

// @f4 0x1413fa370
namespace ns_BSScript_NativeFunction1_TESObjectCELL_void_bool_HasStub {
class TESFile {
public:
    bool BSScript_NativeFunction1_TESObjectCELL_void_bool_HasStub();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::BSScript_NativeFunction1_TESObjectCELL_void_bool_HasStub()
{
    return handle != 0;
}
}   // namespace ns_BSScript_NativeFunction1_TESObjectCELL_void_bool_HasStub

// @f4 0x1413fa380
namespace ns_BSScript_NativeFunction2_TESObjectCELL_void_float_float_HasStub {
class TESFile {
public:
    bool BSScript_NativeFunction2_TESObjectCELL_void_float_float_HasStub();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::BSScript_NativeFunction2_TESObjectCELL_void_float_float_HasStub()
{
    return handle != 0;
}
}   // namespace ns_BSScript_NativeFunction2_TESObjectCELL_void_float_float_HasStub

// @f4 0x1413fa390
namespace ns_BSScript_NativeFunction6_HasStub_BGSTESObjectCELLBindings {
class TESFile {
public:
    bool BSScript_NativeFunction6_HasStub_BGSTESObjectCELLBindings();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::BSScript_NativeFunction6_HasStub_BGSTESObjectCELLBindings()
{
    return handle != 0;
}
}   // namespace ns_BSScript_NativeFunction6_HasStub_BGSTESObjectCELLBindings

// @f4 0x1413fa3a0
namespace ns_BSScript_SelfTraits_TESObjectCELL_IsValid {
class NiObject {
public:
    bool BSScript_SelfTraits_TESObjectCELL_IsValid();

    void* vtable;
};

bool NiObject::BSScript_SelfTraits_TESObjectCELL_IsValid()
{
    return vtable != 0;
}
}   // namespace ns_BSScript_SelfTraits_TESObjectCELL_IsValid

// @f4 0x1413fa3b0
namespace ns_BSScript_NativeFunction0_TESObjectCELL_TESFaction_MarshallAndDispatch {
class TESFaction;
class TESObjectCELL;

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
bool BSScript_NativeFunction0_StubHandler_CallStub_BGSTESObjectCELLBindings(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESObjectCELL, TESFaction*>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    return BSScript_NativeFunction0_StubHandler_CallStub_BGSTESObjectCELLBindings(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<TESObjectCELL, TESFaction*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_TESObjectCELL_TESFaction_MarshallAndDispatch

// @f4 0x1413fa410
namespace ns_BSScript_NativeFunction0_TESObjectCELL_TESNPC_MarshallAndDispatch {
class TESNPC;
class TESObjectCELL;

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
bool BSScript_NativeFunction0_StubHandler_CallStub_BGSTESObjectCELLBindings_2(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESObjectCELL, TESNPC*>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    return BSScript_NativeFunction0_StubHandler_CallStub_BGSTESObjectCELLBindings_2(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<TESObjectCELL, TESNPC*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_TESObjectCELL_TESNPC_MarshallAndDispatch

// @f4 0x1413fa470
namespace ns_BSScript_NativeFunction0_TESObjectCELL_void_MarshallAndDispatch {
class TESObjectCELL;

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
bool BSScript_NativeFunction0_StubHandler_CallStub_BGSTESObjectCELLBindings_3(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESObjectCELL, void>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    return BSScript_NativeFunction0_StubHandler_CallStub_BGSTESObjectCELLBindings_3(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<TESObjectCELL, void>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_TESObjectCELL_void_MarshallAndDispatch

// @f4 0x1413fa4d0
namespace ns_BSScript_NativeFunction0_TESObjectCELL_bool_MarshallAndDispatch {
struct CallContext;
struct VirtualMachine;
struct ScriptObject;
struct ScriptValue;
struct ScriptStack;

typedef bool (*NativeCallback)(VirtualMachine*, uint32_t, ScriptObject*);

struct NativeTarget {
    unsigned char targetState[0x50];
    NativeCallback callback;
};

struct ScriptArguments {
    ScriptStack* stack;
};

extern "C" {
    uint32_t BSScript_Stack_GetPageForFrame(ScriptStack*, ScriptArguments*);
    bool BSScript_NativeFunction0_StubHandler_CallStub_BGSTESObjectCELLBindings_4(CallContext*, NativeCallback, VirtualMachine*, uint32_t, ScriptValue*);
}

bool BSScript_NativeFunction0_TESObjectCELL_bool_MarshallAndDispatch(const NativeTarget* target, CallContext* context, VirtualMachine* machine,
                   uint32_t stackId, ScriptValue* result, ScriptArguments* arguments)
{
    BSScript_Stack_GetPageForFrame(arguments->stack, arguments);
    return BSScript_NativeFunction0_StubHandler_CallStub_BGSTESObjectCELLBindings_4(context, target->callback, machine, stackId, result);
}
}   // namespace ns_BSScript_NativeFunction0_TESObjectCELL_bool_MarshallAndDispatch

// @f4 0x1413fa530
namespace ns_BSScript_NativeFunction1_TESObjectCELL_void_float_MarshallAndDispatch {
class TESObjectCELL;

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

inline float UnpackFloat(BSScript::Variable* variable)
{
    return BSScript_TypeInfo_GetRawType(variable) == 4 ? variable->value.f : 0.0f;
}

bool BSScript_NativeFunction1_StubHandler_CallStub_BGSTESObjectCELLBindings(BSScript::Variable& baseValue, BSScript::NativeFunction1<TESObjectCELL, void, float>::Callback callback, float arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the arguments from the caller's stack frame and calls the native function with them.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? UnpackFloat(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page)) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_BGSTESObjectCELLBindings(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<TESObjectCELL, void, float>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_TESObjectCELL_void_float_MarshallAndDispatch

// @f4 0x1413fa5d0
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_BGSTESObjectCELLBindings {
struct VirtualMachine;
struct ScriptValue;
struct ScriptObject;
struct CallContext;
struct CallTarget
{
    virtual ~CallTarget();
    void* scriptClass;
    void* functionName;
    void* stateName;
    void* returnType;
    void* parameters;
    void* owner;
    void* source;
    void* documentation;
    void* dispatchData;
    void* binding;
};

struct ScriptArguments
{
    void* storage;
    void* owner;
    void* values;
    void* types;
    void* frame;
    void* next;
    void* context;
    uint32_t count;
};

uint32_t BSScript_Stack_GetPageForFrame(void* storage, ScriptArguments* arguments);
ScriptValue* BSScript_Stack_GetStackFrameVariable(void* storage, ScriptArguments* arguments, uint32_t index, uint32_t cursor);
ScriptObject* BSScript_TypeTraits_TESFaction_ExtractFromVariable(ScriptValue* value, VirtualMachine* machine);
bool BSScript_NativeFunction1_StubHandler_CallStub_BGSTESObjectCELLBindings_2(CallContext* context, void* binding, ScriptObject* object,
    VirtualMachine* machine, uint32_t stackId, ScriptValue* result);

bool BSScript_NativeFunction1_MarshallAndDispatch_BGSTESObjectCELLBindings(CallTarget* target, CallContext* context, VirtualMachine* machine,
    uint32_t stackId, ScriptValue* result, ScriptArguments* arguments)
{
    const uint32_t cursor = BSScript_Stack_GetPageForFrame(arguments->storage, arguments);
    ScriptObject* object;
    if (arguments->count > 0)
    {
        ScriptValue* value = BSScript_Stack_GetStackFrameVariable(arguments->storage, arguments, 0, cursor);
        object = BSScript_TypeTraits_TESFaction_ExtractFromVariable(value, machine);
    }
    else
    {
        object = 0;
    }
    return BSScript_NativeFunction1_StubHandler_CallStub_BGSTESObjectCELLBindings_2(context, target->binding, object, machine, stackId, result);
}
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_BGSTESObjectCELLBindings

// @f4 0x1413fa670
namespace ns_BSScript_NativeFunction1_TESObjectCELL_void_TESNPC_MarshallAndDispatch {
class TESNPC;
class TESObjectCELL;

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
TESNPC* BSScript_TypeTraits_TESNPC_ExtractFromVariable(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction1_StubHandler_CallStub_BGSTESObjectCELLBindings_3(BSScript::Variable& baseValue, BSScript::NativeFunction1<TESObjectCELL, void, TESNPC*>::Callback callback, TESNPC* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? BSScript_TypeTraits_TESNPC_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page), vm) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_BGSTESObjectCELLBindings_3(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<TESObjectCELL, void, TESNPC*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_TESObjectCELL_void_TESNPC_MarshallAndDispatch

// @f4 0x1413fa710
namespace ns_BSScript_NativeFunction1_TESObjectCELL_void_bool_MarshallAndDispatch {
class TESObjectCELL;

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

bool BSScript_NativeFunction1_StubHandler_CallStub_BGSTESObjectCELLBindings_4(BSScript::Variable& baseValue, BSScript::NativeFunction1<TESObjectCELL, void, bool>::Callback callback, bool arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the arguments from the caller's stack frame and calls the native function with them.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? UnpackBool(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page)) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_BGSTESObjectCELLBindings_4(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<TESObjectCELL, void, bool>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_TESObjectCELL_void_bool_MarshallAndDispatch

// @f4 0x1413fa7c0
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_BGSTESObjectCELLBindings {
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
    uint64_t data;
};

class Variable {
public:
    TypeInfo varType;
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
    if (arVar.varType.GetRawType() == TypeInfo::kFloat) {
        return arVar.value.f;
    }
    return 0.0f;
}

template <>
inline bool TypeTraits<bool>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kBool) {
        return arVar.value.raw != 0;
    }
    return false;
}

template <>
inline int32_t TypeTraits<int32_t>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kInt) {
        return arVar.value.i;
    }
    return 0;
}

template <>
inline uint32_t TypeTraits<uint32_t>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kInt) {
        return arVar.value.i < 0 ? 0U : static_cast<uint32_t>(arVar.value.i);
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
    uint32_t page = arStackFrame.rkParent.GetPageForFrame(&arStackFrame);
    float arg1 = TypeTraits<float >::GetFromStackFrame(arStackFrame, 0, page, arVM);
    float arg2 = TypeTraits<float >::GetFromStackFrame(arStackFrame, 1, page, arVM);
    return StubHandler<void, float, float, 0, DummyStruct >::CallStub(arSelf, pStub, arg1, arg2, &arVM, auiStackID, arRetVal);
}

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_BGSTESObjectCELLBindings

// @f4 0x1413fa8e0
namespace ns_BSScript_NativeFunction6_MarshallAndDispatch_BGSTESObjectCELLBindings {
class TESObjectCELL;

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
bool BSScript_NativeFunction6_StubHandler_CallStub_BGSTESObjectCELLBindings(BSScript::Variable& baseValue, void* callback, unsigned int arg1, unsigned int arg2, unsigned int arg3, unsigned int arg4, unsigned int arg5, unsigned int arg6, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline uint32_t UnpackUInt(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == 3 ? (v->value.i < 0 ? 0 : v->value.i) : 0;
}

namespace BSScript {

template <class Base, class R, class A1, class A2, class A3, class A4, class A5, class A6>
class NativeFunction6 {
public:
    virtual ~NativeFunction6() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction6<TESObjectCELL, void, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    uint32_t arg1 = 0 < frame.size ? UnpackUInt(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page)) : 0u;
    uint32_t arg2 = 1 < frame.size ? UnpackUInt(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 1, page)) : 0u;
    uint32_t arg3 = 2 < frame.size ? UnpackUInt(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 2, page)) : 0u;
    uint32_t arg4 = 3 < frame.size ? UnpackUInt(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 3, page)) : 0u;
    uint32_t arg5 = 4 < frame.size ? UnpackUInt(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 4, page)) : 0u;
    uint32_t arg6 = 5 < frame.size ? UnpackUInt(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 5, page)) : 0u;
    return BSScript_NativeFunction6_StubHandler_CallStub_BGSTESObjectCELLBindings(baseValue, callback, arg1, arg2, arg3, arg4, arg5, arg6, vm, stackID, result);
}
}   // namespace ns_BSScript_NativeFunction6_MarshallAndDispatch_BGSTESObjectCELLBindings

// @f4 0x1413faae0
namespace ns_BSScript_TypeTraits_TESObjectCELL_TypeMatches {
extern "C" {
    int __fastcall BSScript_TypeInfo_GetRawType(void* obj);
    void** __fastcall BSScript_Variable_AsObjectReference(void* obj);
    void* __fastcall BSScript_Object_GetHandle(void* sub);
}

struct _1413faae0_Mgr {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" _1413faae0_Mgr* BSScript_Object_pHandlePolicy;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot(void* obj) {
    bool ok = (BSScript_TypeInfo_GetRawType(obj) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *BSScript_Variable_AsObjectReference(obj);
        if (sub && BSScript_Object_pHandlePolicy->Check(0x3f, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSScript_TypeTraits_TESObjectCELL_TypeMatches

// @f4 0x142adb700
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

// @f4 0x142adb730
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSTESObjectCELLBindings {
extern unsigned char string_2[];
extern unsigned char sEmptyStateNameC_BGSTESObjectCELLBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESObjectCELLBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSTESObjectCELLBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSTESObjectCELLBindings, string_2);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSTESObjectCELLBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSTESObjectCELLBindings

// @f4 0x142adb760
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

// @f4 0x142adb790
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSTESObjectCELLBindings {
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
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSTESObjectCELLBindings

// @f4 0x142adb7c0
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectCELLBindings {
extern unsigned char string_2[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSTESObjectCELLBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectCELLBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectCELLBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSTESObjectCELLBindings, string_2);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectCELLBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectCELLBindings

// @f4 0x142adb7f0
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
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSTESObjectCELLBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESObjectCELLBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSTESObjectCELLBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSTESObjectCELLBindings

// @f4 0x142bfa560
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSTESObjectCELLBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSTESObjectCELLBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESObjectCELLBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSTESObjectCELLBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSTESObjectCELLBindings

// @f4 0x142bfa570
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSTESObjectCELLBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSTESObjectCELLBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSTESObjectCELLBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSTESObjectCELLBindings); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSTESObjectCELLBindings

// @f4 0x142bfa580
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESObjectCELLBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSTESObjectCELLBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSTESObjectCELLBindings() { BSFixedString_dtor(&sStateVarNameC_BGSTESObjectCELLBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESObjectCELLBindings

// @f4 0x142bfa590
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectCELLBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSTESObjectCELLBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectCELLBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSTESObjectCELLBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectCELLBindings

// @f4 0x142bfa5a0
namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSTESObjectCELLBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUserFlagConditional_BGSTESObjectCELLBindings;
void BSFixedString_dtor(void *object);

void atexit_ScriptShared_sUserFlagConditional_BGSTESObjectCELLBindings() { BSFixedString_dtor(&sUserFlagConditional_BGSTESObjectCELLBindings); }
}   // namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSTESObjectCELLBindings
