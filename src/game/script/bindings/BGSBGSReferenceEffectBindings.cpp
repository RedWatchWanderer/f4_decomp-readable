// Functions of game/script/bindings/BGSBGSReferenceEffectBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <utility>
#include <intrin.h>

// @f4 0x1413b4c40
namespace ns_GameScript_BindBGSReferenceEffectTypeToScript {
// src: STRING "VisualEffect" (the script object type name it passes); reasoned name. It forwards the type id 0x3C and
// that name to virtual slot 7 of the object held at offset 0 (a script type registration shape).
void GameScript_BindBGSReferenceEffectTypeToScript(void** owner)
{
    void* vm = *owner;
    typedef void (*Fn)(void*, uint32_t, const char*);
    (*reinterpret_cast<Fn**>(vm))[7](vm, 0x3C, "VisualEffect");
}
}   // namespace ns_GameScript_BindBGSReferenceEffectTypeToScript

// @f4 0x1413b4db0
namespace ns_BGSBGSReferenceEffectBindings_lambda_caa65a6f_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool BGSBGSReferenceEffectBindings_lambda_caa65a6f_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_BGSBGSReferenceEffectBindings_lambda_caa65a6f_operator_call

// @f4 0x1413b4e30
namespace ns_BGSBGSReferenceEffectBindings_lambda_b1fc739e_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool BGSBGSReferenceEffectBindings_lambda_b1fc739e_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_BGSBGSReferenceEffectBindings_lambda_b1fc739e_operator_call

// @f4 0x1413b4ec0
namespace ns_BGSBGSReferenceEffectBindings_lambda_93ac342b_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSBGSReferenceEffectBindings_lambda_93ac342b_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_BGSBGSReferenceEffectBindings_lambda_93ac342b_operator_call

// @f4 0x1413b4f10
namespace ns_BGSBGSReferenceEffectBindings_lambda_93ac342b_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSBGSReferenceEffectBindings_lambda_93ac342b_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_BGSBGSReferenceEffectBindings_lambda_93ac342b_helper_func_cdecl

// @f4 0x1413b4f90
namespace ns_BGSBGSReferenceEffectBindings_lambda_718b3eff_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSBGSReferenceEffectBindings_lambda_718b3eff_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_BGSBGSReferenceEffectBindings_lambda_718b3eff_operator_call

// @f4 0x1413b4fb0
namespace ns_BGSBGSReferenceEffectBindings_lambda_718b3eff_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool BGSBGSReferenceEffectBindings_lambda_718b3eff_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, apArg);
	return true;
}
}   // namespace ns_BGSBGSReferenceEffectBindings_lambda_718b3eff_helper_func_cdecl

// @f4 0x1413b52b0
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_BGSReferenceEffect {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_dtor_BGSReferenceEffect(void* apArg1, int apArg2)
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
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_BGSReferenceEffect

// @f4 0x1413b5310
namespace ns_BSScript_NativeFunction3_scalar_deleting_dtor_BGSReferenceEffect {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction3_scalar_deleting_dtor_BGSReferenceEffect(void* apArg1, int apArg2)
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
}   // namespace ns_BSScript_NativeFunction3_scalar_deleting_dtor_BGSReferenceEffect

// @f4 0x1413b5370
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_BGSReferenceEffect {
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
struct ScriptArguments;

typedef void (*NativeCallback)(ScriptVm* vm, uint32_t stackId,
    ScriptObject* target, ScriptArguments* arguments);

extern ScriptValue BSScript_Variable_QNoneValue_noneVar;
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;

ScriptObject* BSScript_TypeTraits_BGSReferenceEffect_ExtractFromVariable(const ScriptValue* receiver, ScriptVm* vm);
void atexit_BSScript_Variable_QNoneValue_noneVar();
int atexit_atonexit(void (*cleanup)());
void BSScript_Variable_Assign(ScriptValue* destination, const ScriptValue* source);
void BSScript_Variable_Cleanup(ScriptValue* value);

bool BSScript_NativeFunction1_StubHandler_CallStub_BGSReferenceEffect(const ScriptValue* receiver, NativeCallback callback,
    ScriptArguments* arguments, ScriptVm* vm, uint32_t stackId, ScriptValue* result)
{
    bool invoked = true;
    ScriptObject* target = BSScript_TypeTraits_BGSReferenceEffect_ExtractFromVariable(receiver, vm);
    if (target)
        callback(vm, stackId, target, arguments);
    else
        invoked = false;

    const uint32_t flags = BSScript_Variable_QNoneValue_local_static_guard;
    if (!(static_cast<uint8_t>(flags) & 1))
    {
        BSScript_Variable_QNoneValue_noneVar.type.encoding = 0;
        BSScript_Variable_QNoneValue_noneVar.type.tag = 0;
        BSScript_Variable_QNoneValue_noneVar.payload = 0;
        BSScript_Variable_QNoneValue_local_static_guard = flags | 1;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }

    ScriptValue temporary;
    BSScript_Variable_Assign(&temporary, &BSScript_Variable_QNoneValue_noneVar);
    std::swap(result->type.encoding, temporary.type.encoding);
    std::swap(temporary.payload, result->payload);
    BSScript_Variable_Cleanup(&temporary);
    return invoked;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_BGSReferenceEffect

// @f4 0x1413b5450
namespace ns_BSScript_NativeFunction3_StubHandler_CallStub_BGSReferenceEffect {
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
extern "C" void* BSScript_TypeTraits_BGSReferenceEffect_ExtractFromVariable(void* stack, void* vm);
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction)(void* vm, uint32_t stackID, void* object, void* first, float second, void* third);

// src: reasoned name (unpacks the object, calls the native function pointer with 3 more arguments, then resets the result to none)
bool CallNativeFunction(void* stack, NativeFunction function, void* first, float second, void* third, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    bool succeeded = true;
    void* object = BSScript_TypeTraits_BGSReferenceEffect_ExtractFromVariable(stack, vm);
    if (object)
        function(vm, stackID, object, first, second, third);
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
}   // namespace ns_BSScript_NativeFunction3_StubHandler_CallStub_BGSReferenceEffect

// @f4 0x1413b5560
namespace ns_BSScript_TypeTraits_BGSReferenceEffect_ExtractFromVariable {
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
void* BSScript_TypeTraits_BGSReferenceEffect_ExtractFromVariable(const void* var) {
    void* result = 0;
    bool valid = IsObjectType(var);
    if (valid) {
        void* obj = BSScript_Variable_AsObjectReference(var)->obj;
        if (obj) {
            valid = BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(0x3cu, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(var)->obj;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->HandleIsType(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0x3cu, handle);
            }
        }
    }
    return result;
}
}   // namespace ns_BSScript_TypeTraits_BGSReferenceEffect_ExtractFromVariable

// @f4 0x1413b5620
namespace ns_BSScript_NativeFunction1_BGSReferenceEffect_void_TESObjectREFR_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_BGSReferenceEffect_void_TESObjectREFR_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_BGSReferenceEffect_void_TESObjectREFR_HasStub

// @f4 0x1413b5630
namespace ns_BSScript_NativeFunction3_HasStub_BGSReferenceEffect {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction3_HasStub_BGSReferenceEffect(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction3_HasStub_BGSReferenceEffect

// @f4 0x1413b5640
namespace ns_BSScript_SelfTraits_BGSReferenceEffect_IsValid {
class NiObject {
public:
    bool BSScript_SelfTraits_BGSReferenceEffect_IsValid();

    void* vtable;
};

bool NiObject::BSScript_SelfTraits_BGSReferenceEffect_IsValid()
{
    return vtable != 0;
}
}   // namespace ns_BSScript_SelfTraits_BGSReferenceEffect_IsValid

// @f4 0x1413b5650
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_BGSReferenceEffect {
class BGSReferenceEffect;
class TESObjectREFR;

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
bool BSScript_NativeFunction1_StubHandler_CallStub_BGSReferenceEffect(BSScript::Variable& baseValue, BSScript::NativeFunction1<BGSReferenceEffect, void, TESObjectREFR*>::Callback callback, TESObjectREFR* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page), vm) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_BGSReferenceEffect(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<BGSReferenceEffect, void, TESObjectREFR*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_BGSReferenceEffect

// @f4 0x1413b56f0
namespace ns_BSScript_NativeFunction3_MarshallAndDispatch_BGSReferenceEffect {
class BGSReferenceEffect;
class TESObjectREFR;

namespace BSScript
{
class Variable;
class IVirtualMachine;
namespace Internal { class VirtualMachine; }
}

// The stub handler's CallStub (NativeFunction3<...>::StubHandler<...>::CallStub).
bool BSScript_NativeFunction3_StubHandler_CallStub_BGSReferenceEffect(BSScript::Variable& arSelf, void (*apStub)(BSScript::IVirtualMachine*, unsigned int, BGSReferenceEffect*, TESObjectREFR*, float, TESObjectREFR*),
    TESObjectREFR* aArg1, float aArg2, TESObjectREFR* aArg3, BSScript::Internal::VirtualMachine* apVM, unsigned int auiStackID, BSScript::Variable& arRetVal);

namespace BSScript
{

class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();
};

struct StaticFunctionTag;

namespace Internal
{
class VirtualMachine : public IVirtualMachine
{
};
} // namespace Internal

class StackFrame;

// src: PC_PDB_2019 (BSScript::TypeInfo)
class TypeInfo
{
public:
    enum RawType
    {
        kNoType = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    RawType GetRawType() const;

    unsigned __int64 uiData;
};

// src: PC_PDB_2019 (BSScript::Variable)
class Variable
{
public:
    TypeInfo varType;
    union
    {
        int i;
        float f;
        bool b;
        unsigned __int64 u;
    } value;
};

// src: PC_PDB_2019 (BSScript::Stack)
class Stack
{
public:
    unsigned int GetPageForFrame(const StackFrame* apFrame) const;
    Variable& GetStackFrameVariable(const StackFrame* apFrame, unsigned int auiIndex, unsigned int auiPageHint);
};

// src: PC_PDB_2019 (BSScript::StackFrame)
class StackFrame
{
public:
    Stack* pParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    unsigned int uiIP;
    Variable kSelf;
    unsigned int uiSize;
    bool bInstructionsValid;
};

template <class T> struct TypeTraits;

template <> struct TypeTraits<TESObjectREFR*>
{
    static TESObjectREFR* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static TESObjectREFR* GetFromStackFrame(const StackFrame& akFrame, unsigned int auiIndex, unsigned int auiPageHint, IVirtualMachine& arVM)
    {
        if (auiIndex < akFrame.uiSize) {
            Variable& v = akFrame.pParent->GetStackFrameVariable(&akFrame, auiIndex, auiPageHint);
            return ExtractFromVariable(v, arVM);
        }
        return 0;
    }
};

template <> struct TypeTraits<float>
{
    static float ExtractFromVariable(const Variable& arVar)
    {
        if (arVar.varType.GetRawType() == TypeInfo::kFloat)
            return arVar.value.f;
        return 0.0f;
    }
    static float GetFromStackFrame(const StackFrame& akFrame, unsigned int auiIndex, unsigned int auiPageHint, IVirtualMachine&)
    {
        if (auiIndex < akFrame.uiSize)
            return ExtractFromVariable(akFrame.pParent->GetStackFrameVariable(&akFrame, auiIndex, auiPageHint));
        return 0.0f;
    }
};

// src: PC_PDB_2019 (NativeFunction3)
template <class Self, class R, class A1, class A2, class A3> class NativeFunction3
{
public:
    struct DummyStruct
    {
    };

protected:
    virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, unsigned int auiStackID, Variable& arRetVal, const StackFrame& arStackFrame) const;

    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    R (*pStub)(IVirtualMachine*, unsigned int, Self*, A1, A2, A3);
};

// src: PC_PDB_2019 0x1413b56f0
template <>
bool NativeFunction3<BGSReferenceEffect, void, TESObjectREFR*, float, TESObjectREFR*>::MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, unsigned int auiStackID, Variable& arRetVal,
    const StackFrame& arStackFrame) const
{
    unsigned int uiPage = arStackFrame.pParent->GetPageForFrame(&arStackFrame);
    TESObjectREFR* p1 = TypeTraits<TESObjectREFR*>::GetFromStackFrame(arStackFrame, 0, uiPage, arVM);
    float p2 = TypeTraits<float>::GetFromStackFrame(arStackFrame, 1, uiPage, arVM);
    TESObjectREFR* p3 = TypeTraits<TESObjectREFR*>::GetFromStackFrame(arStackFrame, 2, uiPage, arVM);
    return BSScript_NativeFunction3_StubHandler_CallStub_BGSReferenceEffect(arSelf, pStub, p1, p2, p3, &arVM, auiStackID, arRetVal);
}
} // namespace BSScript
}   // namespace ns_BSScript_NativeFunction3_MarshallAndDispatch_BGSReferenceEffect

// @f4 0x1413b5830
namespace ns_BSScript_TypeTraits_BGSReferenceEffect_TypeMatches {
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
        if (sub && BSScript_Object_pHandlePolicy->Check(0x3c, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSScript_TypeTraits_BGSReferenceEffect_TypeMatches

// @f4 0x142ad7cf0
namespace ns_init_BSAttachTechniques_AttachTechniqueM_BGSBGSReferenceEffectBindings {
void atexit_atonexit(void (*)());
void atexit_BSAttachTechniques_AttachTechniqueM_BGSBGSReferenceEffectBindings();

void init_BSAttachTechniques_AttachTechniqueM_BGSBGSReferenceEffectBindings()
{
    atexit_atonexit(atexit_BSAttachTechniques_AttachTechniqueM_BGSBGSReferenceEffectBindings);
}
}   // namespace ns_init_BSAttachTechniques_AttachTechniqueM_BGSBGSReferenceEffectBindings

// @f4 0x142ad7d00
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSBGSReferenceEffectBindings {
extern unsigned char EmptyIdentifierSC_BGSBGSReferenceEffectBindings[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSBGSReferenceEffectBindings()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSBGSReferenceEffectBindings, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSBGSReferenceEffectBindings

// @f4 0x142ad7d10
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSReferenceEffectBindings {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSBGSReferenceEffectBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSReferenceEffectBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSBGSReferenceEffectBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSBGSReferenceEffectBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSReferenceEffectBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSReferenceEffectBindings

// @f4 0x142ad7d40
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSBGSReferenceEffectBindings {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSBGSReferenceEffectBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSReferenceEffectBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSBGSReferenceEffectBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSBGSReferenceEffectBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSReferenceEffectBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSBGSReferenceEffectBindings

// @f4 0x142ad7d70
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSBGSReferenceEffectBindings {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSBGSReferenceEffectBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSReferenceEffectBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSBGSReferenceEffectBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSBGSReferenceEffectBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSBGSReferenceEffectBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSBGSReferenceEffectBindings

// @f4 0x142ad7da0
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSBGSReferenceEffectBindings {
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSBGSReferenceEffectBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sStateVarNameC_BGSBGSReferenceEffectBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSBGSReferenceEffectBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSBGSReferenceEffectBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSBGSReferenceEffectBindings);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSBGSReferenceEffectBindings

// @f4 0x142ad7dd0
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSReferenceEffectBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSBGSReferenceEffectBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSReferenceEffectBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSReferenceEffectBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSBGSReferenceEffectBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSReferenceEffectBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSReferenceEffectBindings

// @f4 0x142ad7e00
namespace ns_init_ScriptShared_sUserFlagConditional_BGSBGSReferenceEffectBindings {
class BSFixedString;
extern BSFixedString sUserFlagConditional_BGSBGSReferenceEffectBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_ScriptShared_sUserFlagConditional_BGSBGSReferenceEffectBindings();
int atexit_atonexit(void (*cleanup)());

void init_ScriptShared_sUserFlagConditional_BGSBGSReferenceEffectBindings()
{
    BSFixedString_ctor_char(&sUserFlagConditional_BGSBGSReferenceEffectBindings, "conditional");
    atexit_atonexit(atexit_ScriptShared_sUserFlagConditional_BGSBGSReferenceEffectBindings);
}
}   // namespace ns_init_ScriptShared_sUserFlagConditional_BGSBGSReferenceEffectBindings

// @f4 0x142bf8f20
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSBGSReferenceEffectBindings {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSBGSReferenceEffectBindings

// @f4 0x142bf8fa0
namespace ns_atexit_BSAttachTechniques_AttachTechniqueM_BGSBGSReferenceEffectBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AttachTechniqueM_at_8_BGSBGSReferenceEffectBindings;
void BSTScatterTableBase_dtor_BSAttachTechniques(void *object);

void atexit_BSAttachTechniques_AttachTechniqueM_BGSBGSReferenceEffectBindings() { BSTScatterTableBase_dtor_BSAttachTechniques(&AttachTechniqueM_at_8_BGSBGSReferenceEffectBindings); }
}   // namespace ns_atexit_BSAttachTechniques_AttachTechniqueM_BGSBGSReferenceEffectBindings

// @f4 0x142bf8fb0
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSReferenceEffectBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSBGSReferenceEffectBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSReferenceEffectBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSBGSReferenceEffectBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSReferenceEffectBindings

// @f4 0x142bf8fc0
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSReferenceEffectBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSBGSReferenceEffectBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSReferenceEffectBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSBGSReferenceEffectBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSReferenceEffectBindings

// @f4 0x142bf8fd0
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSBGSReferenceEffectBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSBGSReferenceEffectBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSReferenceEffectBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSBGSReferenceEffectBindings); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSBGSReferenceEffectBindings

// @f4 0x142bf8fe0
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSReferenceEffectBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSBGSReferenceEffectBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSBGSReferenceEffectBindings() { BSFixedString_dtor(&sStateVarNameC_BGSBGSReferenceEffectBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSReferenceEffectBindings

// @f4 0x142bf8ff0
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSReferenceEffectBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSBGSReferenceEffectBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSReferenceEffectBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSBGSReferenceEffectBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSReferenceEffectBindings

// @f4 0x142bf9000
namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSBGSReferenceEffectBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUserFlagConditional_BGSBGSReferenceEffectBindings;
void BSFixedString_dtor(void *object);

void atexit_ScriptShared_sUserFlagConditional_BGSBGSReferenceEffectBindings() { BSFixedString_dtor(&sUserFlagConditional_BGSBGSReferenceEffectBindings); }
}   // namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSBGSReferenceEffectBindings
