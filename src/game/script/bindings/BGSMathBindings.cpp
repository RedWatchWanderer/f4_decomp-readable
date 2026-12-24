// Functions of game/script/bindings/BGSMathBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <utility>
#include "MemoryManager.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x1413d4f40
namespace ns_GameScript_st_Math_atan {
extern float RAD_TO_DEG_BGSMathBindings;
float atanf_2(float);

// src: PDB 1.10.155 -- GameScript::`anonymous namespace'::st_Math_atan
float GameScript_st_Math_atan(void* apVM, unsigned int auiStackID, void* formal, float arg1)
{
    return atanf_2(arg1) * RAD_TO_DEG_BGSMathBindings;
}
}   // namespace ns_GameScript_st_Math_atan

// @f4 0x1413d5050
namespace ns_GameScript_st_Math_DegreesToRadians {
extern const float DEG_TO_RAD_BGSMathBindings;

float GameScript_st_Math_DegreesToRadians(void*, void*, void*, float value)
{
    return DEG_TO_RAD_BGSMathBindings * value;
}
}   // namespace ns_GameScript_st_Math_DegreesToRadians

// @f4 0x1413d5120
namespace ns_GameScript_st_Math_RadiansToDegrees {
extern const float RAD_TO_DEG_BGSMathBindings;

float GameScript_st_Math_RadiansToDegrees(void*, void*, void*, float value)
{
    return RAD_TO_DEG_BGSMathBindings * value;
}
}   // namespace ns_GameScript_st_Math_RadiansToDegrees

// @f4 0x1413d52a0
namespace ns_GameScript_BindMathToScript {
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

extern const void* const BSScript_NativeFunction1_BSScript_StaticFunctionTag_float_float_vftable[]; // float(float)
extern const void* const BSScript_NativeFunction1_BSScript_StaticFunctionTag_int_float_vftable[]; // int(float)
extern const void* const BSScript_NativeFunction2_vftable_StaticFunctionTag_float[]; // float(float, float)

void GameScript_BindMathToScript_st_Math_abs_Math_abs();
void GameScript_st_Math_acos();
void GameScript_st_Math_asin();
void GameScript_st_Math_atan();
void GameScript_st_Math_Ceiling();
void GameScript_st_Math_cos();
void GameScript_st_Math_DegreesToRadians_address();
void GameScript_st_Math_Floor();
void GameScript_st_Math_pow();
void GameScript_st_Math_RadiansToDegrees_address();
void GameScript_st_Math_sin();
void GameScript_BindMathToScript_st_Math_sqrt_Math_sqrt();
void GameScript_st_Math_tan();

NativeFunction* BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(NativeFunction* function, const char* name, const char* scriptClass, bool isStatic,
                              uint32_t parameterCount);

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

inline NativeFunction* NewFunction1(const char* name, const char* scriptClass, NativeCallback callback,
                                    const void* dispatch, ScriptType::Kind result, ScriptType::Kind first)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? ConstructFunction1(function, name, scriptClass, callback, dispatch, result, first) : 0;
}

inline NativeFunction* NewFunction2(const char* name, const char* scriptClass, NativeCallback callback,
                                    const void* dispatch, ScriptType::Kind result, ScriptType::Kind first,
                                    ScriptType::Kind second)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? ConstructFunction2(function, name, scriptClass, callback, dispatch, result, first, second) : 0;
}

// Registers the native Math functions and enables each for tasklets.
void GameScript_BindMathToScript(VirtualMachine*& machine)
{
    AllocationContext context;
    context.Enter(0x12);

    machine->BindNativeMethod(NewFunction1("abs", "Math", GameScript_BindMathToScript_st_Math_abs_Math_abs, BSScript_NativeFunction1_BSScript_StaticFunctionTag_float_float_vftable,
                                           ScriptType::kFloat, ScriptType::kFloat));
    machine->SetCallableFromTasklets("Math", "abs", true);
    machine->BindNativeMethod(NewFunction1("acos", "Math", GameScript_st_Math_acos, BSScript_NativeFunction1_BSScript_StaticFunctionTag_float_float_vftable,
                                           ScriptType::kFloat, ScriptType::kFloat));
    machine->SetCallableFromTasklets("Math", "acos", true);
    machine->BindNativeMethod(NewFunction1("asin", "Math", GameScript_st_Math_asin, BSScript_NativeFunction1_BSScript_StaticFunctionTag_float_float_vftable,
                                           ScriptType::kFloat, ScriptType::kFloat));
    machine->SetCallableFromTasklets("Math", "asin", true);
    machine->BindNativeMethod(NewFunction1("atan", "Math", GameScript_st_Math_atan, BSScript_NativeFunction1_BSScript_StaticFunctionTag_float_float_vftable,
                                           ScriptType::kFloat, ScriptType::kFloat));
    machine->SetCallableFromTasklets("Math", "atan", true);
    machine->BindNativeMethod(NewFunction1("Ceiling", "Math", GameScript_st_Math_Ceiling, BSScript_NativeFunction1_BSScript_StaticFunctionTag_int_float_vftable,
                                           ScriptType::kInteger, ScriptType::kFloat));
    machine->SetCallableFromTasklets("Math", "Ceiling", true);
    machine->BindNativeMethod(NewFunction1("cos", "Math", GameScript_st_Math_cos, BSScript_NativeFunction1_BSScript_StaticFunctionTag_float_float_vftable,
                                           ScriptType::kFloat, ScriptType::kFloat));
    machine->SetCallableFromTasklets("Math", "cos", true);
    machine->BindNativeMethod(NewFunction1("DegreesToRadians", "Math", GameScript_st_Math_DegreesToRadians_address, BSScript_NativeFunction1_BSScript_StaticFunctionTag_float_float_vftable,
                                           ScriptType::kFloat, ScriptType::kFloat));
    machine->SetCallableFromTasklets("Math", "DegreesToRadians", true);
    machine->BindNativeMethod(NewFunction1("Floor", "Math", GameScript_st_Math_Floor, BSScript_NativeFunction1_BSScript_StaticFunctionTag_int_float_vftable,
                                           ScriptType::kInteger, ScriptType::kFloat));
    machine->SetCallableFromTasklets("Math", "Floor", true);
    machine->BindNativeMethod(NewFunction2("pow", "Math", GameScript_st_Math_pow, BSScript_NativeFunction2_vftable_StaticFunctionTag_float,
                                           ScriptType::kFloat, ScriptType::kFloat, ScriptType::kFloat));
    machine->SetCallableFromTasklets("Math", "pow", true);
    machine->BindNativeMethod(NewFunction1("RadiansToDegrees", "Math", GameScript_st_Math_RadiansToDegrees_address, BSScript_NativeFunction1_BSScript_StaticFunctionTag_float_float_vftable,
                                           ScriptType::kFloat, ScriptType::kFloat));
    machine->SetCallableFromTasklets("Math", "RadiansToDegrees", true);
    machine->BindNativeMethod(NewFunction1("sin", "Math", GameScript_st_Math_sin, BSScript_NativeFunction1_BSScript_StaticFunctionTag_float_float_vftable,
                                           ScriptType::kFloat, ScriptType::kFloat));
    machine->SetCallableFromTasklets("Math", "sin", true);
    machine->BindNativeMethod(NewFunction1("sqrt", "Math", GameScript_BindMathToScript_st_Math_sqrt_Math_sqrt, BSScript_NativeFunction1_BSScript_StaticFunctionTag_float_float_vftable,
                                           ScriptType::kFloat, ScriptType::kFloat));
    machine->SetCallableFromTasklets("Math", "sqrt", true);
    machine->BindNativeMethod(NewFunction1("tan", "Math", GameScript_st_Math_tan, BSScript_NativeFunction1_BSScript_StaticFunctionTag_float_float_vftable,
                                           ScriptType::kFloat, ScriptType::kFloat));
    machine->SetCallableFromTasklets("Math", "tan", true);
    context.Leave();
}
}   // namespace ns_GameScript_BindMathToScript

// @f4 0x1413d5df0
namespace ns_BSScript_NativeFunction1_BSScript_StaticFunctionTag_int_float_ctor {
class TESFaction;
typedef void (*StaticFloatCallback)(TESFaction*, uint32_t);

extern void* BSScript_NativeFunction1_BSScript_StaticFunctionTag_int_float_vftable;
extern __declspec(thread) int32_t etMemContextS;

struct NativeFloatFunction;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(NativeFloatFunction* function, const char* name,
                    const char* scriptClass, bool isStatic, uint32_t parameterCount);

struct ScriptType
{
    enum Kind { kInteger = 3, kFloat = 4 };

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

struct NativeFloatFunction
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
    StaticFloatCallback callback;

    NativeFloatFunction* BSScript_NativeFunction1_BSScript_StaticFunctionTag_int_float_ctor(const char* name, const char* scriptClass, StaticFloatCallback function);
};

NativeFloatFunction* NativeFloatFunction::BSScript_NativeFunction1_BSScript_StaticFunctionTag_int_float_ctor(const char* name, const char* scriptClass,
                                                            StaticFloatCallback function)
{
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(this, name, scriptClass, true, 1);
    callback = function;
    dispatch = &BSScript_NativeFunction1_BSScript_StaticFunctionTag_int_float_vftable;

    AllocationContextScope scope;
    scope.Enter(0x12);
    returnType = ScriptType(ScriptType::kInteger);
    parameters[0].type = ScriptType(ScriptType::kFloat);
    scope.Leave();
    return this;
}
}   // namespace ns_BSScript_NativeFunction1_BSScript_StaticFunctionTag_int_float_ctor

// @f4 0x1413d5e90
namespace ns_BSScript_NativeFunction1_BSScript_StaticFunctionTag_float_float_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction1_BSScript_StaticFunctionTag_float_float_vftable[];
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

NativeFunction* BSScript_NativeFunction1_BSScript_StaticFunctionTag_float_float_ctor(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, apName, apObject, true, 1);
	apThis->pCallback = apCallback;
	apThis->vptr = BSScript_NativeFunction1_BSScript_StaticFunctionTag_float_float_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(4);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(4);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction1_BSScript_StaticFunctionTag_float_float_ctor

// @f4 0x1413d5f30
namespace ns_BSScript_NativeFunction2_ctor_BGSMathBindings {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction2_vftable_StaticFunctionTag_float[];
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

NativeFunction* BSScript_NativeFunction2_ctor_BGSMathBindings(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, apName, apObject, true, 2);
	apThis->pCallback = apCallback;
	apThis->vptr = BSScript_NativeFunction2_vftable_StaticFunctionTag_float;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(4);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(4);
		kArray[1].kType = TypeInfo(4);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction2_ctor_BGSMathBindings

// @f4 0x1413d6020
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_int_float {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_dtor_int_float(void* apArg1, int apArg2)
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
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_int_float

// @f4 0x1413d6080
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_BGSMathBindings {
// BSScript_NativeFunction1_scalar_deleting_dtor_BGSMathBindings: deleting destructor. Runs the destructor body, then returns the object to its pool when bit 0 of
// a_flags asks for it, setting the pool up first if that has not happened yet.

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

class CombatValueNode
{
public:
    virtual CombatValueNode* BSScript_NativeFunction1_scalar_deleting_dtor_BGSMathBindings(unsigned int a_flags);

    void BSScript_NF_util_NativeFunctionBase_dtor();
};

CombatValueNode* CombatValueNode::BSScript_NativeFunction1_scalar_deleting_dtor_BGSMathBindings(unsigned int a_flags)
{
    BSScript_NF_util_NativeFunctionBase_dtor();
    if (a_flags & 1) {
        if (MemoryManager_Instance_uiinitFence.state != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_BGSMathBindings

// @f4 0x1413d60e0
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_BGSMathBindings {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_dtor_BGSMathBindings(void* apArg1, int apArg2)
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
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_BGSMathBindings

// @f4 0x1413d6140
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_int_float {
// src: PC_PDB_2019 BSScript::Variable
struct Variable;

struct TypeFields {
    uint32_t rawType;
    uint32_t unk04;
};

union TypeInfo {
    uint64_t bits;
    TypeFields fields;
};

struct LocalVariable {
    TypeInfo type;
    uint64_t value;
};

extern uint32_t BSScript_TypeInfo_GetRawType(const TypeInfo* info);
void BSScript_Variable_Cleanup(Variable*);

typedef int (*StubProc)(void* vm, uint32_t stackId, void* unused, float arg);

// src: PC_PDB_2019 0x1413d6140
bool BSScript_NativeFunction1_StubHandler_CallStub_int_float(
    void* formal,
    StubProc stub,
    float p1,
    void* vm,
    uint32_t stackId,
    LocalVariable* retValue)
{
    int result = stub(vm, stackId, 0, p1);

    TypeInfo info = {};
    info.fields.rawType = 3;
    LocalVariable local;
    local.type = info;
    (&local.value)[0] = 0;

    uint64_t packed;
    if (BSScript_TypeInfo_GetRawType(&local.type) == 3)
        packed = (uint32_t)result;
    else
        packed = local.value;

    uint64_t oldType = retValue->type.bits;
    retValue->type.bits = local.type.bits;
    uint64_t oldValue = retValue->value;
    local.type.bits = oldType;
    local.value = oldValue;
    retValue->value = packed;
    BSScript_Variable_Cleanup((Variable*)&local);

    return true;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_int_float

// @f4 0x1413d6300
namespace ns_BSScript_NativeFunction1_BSScript_StaticFunctionTag_int_float_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_BSScript_StaticFunctionTag_int_float_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_BSScript_StaticFunctionTag_int_float_HasStub

// @f4 0x1413d6310
namespace ns_BSScript_NativeFunction1_BSScript_StaticFunctionTag_float_float_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_BSScript_StaticFunctionTag_float_float_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_BSScript_StaticFunctionTag_float_float_HasStub

// @f4 0x1413d6320
namespace ns_BSScript_NativeFunction2_HasStub_StaticFunctionTag_float {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_HasStub_StaticFunctionTag_float(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_HasStub_StaticFunctionTag_float

// @f4 0x1413d6330
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_int_float {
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

inline float UnpackFloat(BSScript::Variable* variable)
{
    return BSScript_TypeInfo_GetRawType(variable) == 4 ? variable->value.f : 0.0f;
}

bool BSScript_NativeFunction1_StubHandler_CallStub_int_float(BSScript::Variable& baseValue, BSScript::NativeFunction1<BSScript::StaticFunctionTag, int, float>::Callback callback, float arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the arguments from the caller's stack frame and calls the native function with them.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? UnpackFloat(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page)) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_int_float(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<BSScript::StaticFunctionTag, int, float>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_int_float

// @f4 0x1413d63d0
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_BGSMathBindings {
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

inline float UnpackFloat(BSScript::Variable* variable)
{
    return BSScript_TypeInfo_GetRawType(variable) == 4 ? variable->value.f : 0.0f;
}

bool BSScript_NativeFunction1_StubHandler_CallStub_BGSMathBindings(BSScript::Variable& baseValue, BSScript::NativeFunction1<BSScript::StaticFunctionTag, float, float>::Callback callback, float arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the arguments from the caller's stack frame and calls the native function with them.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? UnpackFloat(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page)) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_BGSMathBindings(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<BSScript::StaticFunctionTag, float, float>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_BGSMathBindings

// @f4 0x1413d6470
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_BGSMathBindings {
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

// src: PC_PDB_2019 0x1413d6470 (StaticFunctionTag float specialization; stub dispatch bound by address)
extern "C" bool BSScript_NativeFunction2_StubHandler_CallStub_BGSMathBindings(Variable& arSelf, void* apStub, float a1, float a2,
                               Internal::VirtualMachine* apVM, uint32_t auiStackID,
                               Variable& arResultValue);

template <>
bool NativeFunction2<StaticFunctionTag, float, float, float >::MarshallAndDispatch(
    Variable& arSelf,
    Internal::VirtualMachine& arVM,
    uint32_t auiStackID,
    Variable& arRetVal,
    const StackFrame& arStackFrame) const {
    uint32_t page = arStackFrame.rkParent.GetPageForFrame(&arStackFrame);
    float arg1 = TypeTraits<float >::GetFromStackFrame(arStackFrame, 0, page, arVM);
    float arg2 = TypeTraits<float >::GetFromStackFrame(arStackFrame, 1, page, arVM);
    return BSScript_NativeFunction2_StubHandler_CallStub_BGSMathBindings(arSelf, pStub, arg1, arg2, &arVM, auiStackID, arRetVal);
}

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_BGSMathBindings

// @f4 0x142ad9520
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSMathBindings {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSMathBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSMathBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSMathBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSMathBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSMathBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSMathBindings

// @f4 0x142ad9550
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSMathBindings {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSMathBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSMathBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSMathBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSMathBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSMathBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSMathBindings

// @f4 0x142ad9580
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSMathBindings {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSMathBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sSelfVarNameC_BGSMathBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSMathBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSMathBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSMathBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSMathBindings

// @f4 0x142ad95b0
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSMathBindings {
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSMathBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sStateVarNameC_BGSMathBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSMathBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSMathBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSMathBindings);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSMathBindings

// @f4 0x142ad95e0
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSMathBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSMathBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSMathBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSMathBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSMathBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSMathBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSMathBindings

// @f4 0x142bf9900
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSMathBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSMathBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSMathBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSMathBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSMathBindings

// @f4 0x142bf9910
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSMathBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSMathBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSMathBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSMathBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSMathBindings

// @f4 0x142bf9920
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSMathBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSMathBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSMathBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSMathBindings); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSMathBindings

// @f4 0x142bf9930
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSMathBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSMathBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSMathBindings() { BSFixedString_dtor(&sStateVarNameC_BGSMathBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSMathBindings

// @f4 0x142bf9940
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSMathBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSMathBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSMathBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSMathBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSMathBindings
