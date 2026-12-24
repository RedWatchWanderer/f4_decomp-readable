// Functions of game/script/bindings/BGSTESLevCharacterBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSFixedString.h"
#include <new>

// @f4 0x1413f2200
namespace ns_lambda_e192f167_ctor {
void* lambda_e192f167_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace ns_lambda_e192f167_ctor

// @f4 0x1413f2210
namespace ns_lambda_e192f167_operator_call {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_e192f167_operator_call(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    uint32_t value2 = *reinterpret_cast<uint32_t*>(value1);
    uint32_t value3 = *reinterpret_cast<uint32_t*>((arg1 + 0x14));
    bool value4 = value3 != value2;
    return value4;
}
}   // namespace ns_lambda_e192f167_operator_call

// @f4 0x1413f2230
namespace ns_GameScript_mem_LeveledActor_AddForm {
// Stand-in for the script VM. Virtual slots 0-59 are not used by this function.
struct VirtualMachine {
    virtual void Slot00() {}
    virtual void Slot01() {}
    virtual void Slot02() {}
    virtual void Slot03() {}
    virtual void Slot04() {}
    virtual void Slot05() {}
    virtual void Slot06() {}
    virtual void Slot07() {}
    virtual void Slot08() {}
    virtual void Slot09() {}
    virtual void Slot10() {}
    virtual void Slot11() {}
    virtual void Slot12() {}
    virtual void Slot13() {}
    virtual void Slot14() {}
    virtual void Slot15() {}
    virtual void Slot16() {}
    virtual void Slot17() {}
    virtual void Slot18() {}
    virtual void Slot19() {}
    virtual void Slot20() {}
    virtual void Slot21() {}
    virtual void Slot22() {}
    virtual void Slot23() {}
    virtual void Slot24() {}
    virtual void Slot25() {}
    virtual void Slot26() {}
    virtual void Slot27() {}
    virtual void Slot28() {}
    virtual void Slot29() {}
    virtual void Slot30() {}
    virtual void Slot31() {}
    virtual void Slot32() {}
    virtual void Slot33() {}
    virtual void Slot34() {}
    virtual void Slot35() {}
    virtual void Slot36() {}
    virtual void Slot37() {}
    virtual void Slot38() {}
    virtual void Slot39() {}
    virtual void Slot40() {}
    virtual void Slot41() {}
    virtual void Slot42() {}
    virtual void Slot43() {}
    virtual void Slot44() {}
    virtual void Slot45() {}
    virtual void Slot46() {}
    virtual void Slot47() {}
    virtual void Slot48() {}
    virtual void Slot49() {}
    virtual void Slot50() {}
    virtual void Slot51() {}
    virtual void Slot52() {}
    virtual void Slot53() {}
    virtual void Slot54() {}
    virtual void Slot55() {}
    virtual void Slot56() {}
    virtual void Slot57() {}
    virtual void Slot58() {}
    virtual void Slot59() {}
    virtual void LogError(void* errorMessage, unsigned int stackId, int severity) {}
};

struct LeveledList {
    virtual void Slot00() {}
    virtual void Slot01() {}
    virtual void Slot02() {}
    virtual void Slot03() {}
    virtual void Slot04() {}
    virtual void Slot05() {}
    virtual void Slot06() {}
    virtual void Slot07() {}
    virtual void Slot08() {}
    virtual void Slot09() {}
    virtual void Slot10() {}
    virtual bool AcceptsFormType(unsigned char formType) { return false; }
};

struct TESLevCharacter {
    unsigned char field_00[0x68];
    LeveledList leveledList;
};

struct TESForm {
    unsigned char field_00[0x1a];
    unsigned char formType;
};

struct CachedErrorMessageBase {
    void* vtable;
};

struct CachedErrorMessageImpl : CachedErrorMessageBase {
    const char* message;
    BSFixedString name;
};

void TESLeveledList_AddScriptAddedLeveledObject(LeveledList* list, TESLevCharacter* leveledActor, uint16_t level, int flag, TESForm* form);
void GameScript_LogFormError_BGSGameScriptUtils(TESForm* form, const char* message, VirtualMachine* vm, unsigned int stackId, int severity);
void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageBase* object);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageBase* object);
void BSFixedString_ctor_void(BSFixedString* name);
void BSFixedString_dtor(BSFixedString* name);
extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;

// Papyrus native: adds a form to a leveled actor at the given level.
void GameScript_mem_LeveledActor_AddForm(VirtualMachine* vm, unsigned int stackId, TESLevCharacter* leveledActor, TESForm* form, uint16_t level)
{
    if (form != 0) {
        if (leveledActor->leveledList.AcceptsFormType(form->formType)) {
            TESLeveledList_AddScriptAddedLeveledObject(&leveledActor->leveledList, leveledActor, level, 1, form);
        } else {
            GameScript_LogFormError_BGSGameScriptUtils(form, "Cannot add invalid form to leveled actor", vm, stackId, 2);
        }
    } else {
        CachedErrorMessageImpl errorMessage;
        BSScript_ICachedErrorMessage_ctor(&errorMessage);
        errorMessage.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        errorMessage.message = "Cannot add form None to leveled list";
        BSFixedString_ctor_void(&errorMessage.name);
        vm->LogError(&errorMessage, stackId, 2);
        BSFixedString_dtor(&errorMessage.name);
        BSScript_ICachedErrorMessage_dtor(&errorMessage);
    }
}
}   // namespace ns_GameScript_mem_LeveledActor_AddForm

// @f4 0x1413f2330
namespace ns_GameScript_BindTESLevCharacterTypeToScript {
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

// Reports entry 46 as "LeveledActor".  src: STRING "LeveledActor"
void GameScript_BindTESLevCharacterTypeToScript(Holder* holder)
{
    holder->sink->Report(46, "LeveledActor");
}
}   // namespace ns_GameScript_BindTESLevCharacterTypeToScript

// @f4 0x1413f24c0
#pragma push_macro("F4_LEVELED_LIST_DECL")
namespace ns_GameScript_BindTESLevCharacterToScript_mem_LeveledActor_Revert_LeveledActor_Revert {
#ifndef F4_LEVELED_LIST_DECL
#define F4_LEVELED_LIST_DECL
class TESLeveledList { public: void RemoveAllScriptAddedLeveledObjects(); };
#endif
struct ListOwner { unsigned char unknown[0x68]; TESLeveledList list; };

void GameScript_BindTESLevCharacterToScript_mem_LeveledActor_Revert_LeveledActor_Revert(void*, void*, ListOwner* owner)
{
    owner->list.RemoveAllScriptAddedLeveledObjects();
}
}   // namespace ns_GameScript_BindTESLevCharacterToScript_mem_LeveledActor_Revert_LeveledActor_Revert
#pragma pop_macro("F4_LEVELED_LIST_DECL")

// @f4 0x1413f24d0
namespace ns_BSScript_NativeFunction0_TESLevCharacter_void_ctor {
extern __declspec(thread) unsigned int etMemContextS_2;
void BSScript_NF_util_NativeFunctionBase_ctor_char_char_bool_u_int(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction0_TESLevCharacter_void_vftable[];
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

NativeFunction* BSScript_NativeFunction0_TESLevCharacter_void_ctor(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	BSScript_NF_util_NativeFunctionBase_ctor_char_char_bool_u_int(apThis, apName, apObject, false, 0);
	apThis->pCallback = apCallback;
	apThis->vptr = BSScript_NativeFunction0_TESLevCharacter_void_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction0_TESLevCharacter_void_ctor

// @f4 0x1413f2690
namespace ns_BSScript_NativeFunction0_TESLevCharacter_void_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_TESLevCharacter_void_scalar_deleting_dtor(void* apArg1, int apArg2)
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
}   // namespace ns_BSScript_NativeFunction0_TESLevCharacter_void_scalar_deleting_dtor

// @f4 0x1413f26f0
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_BGSTESLevCharacterBindings {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_dtor_BGSTESLevCharacterBindings(void* apArg1, int apArg2)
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
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_BGSTESLevCharacterBindings

// @f4 0x1413f2750
namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_BGSTESLevCharacterBindings {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction0_StubHandler_CallStub_BGSTESLevCharacterBindings: looks up the item for a context and hands it to a callback; then the script result is reset to a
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

Item* BSScript_TypeTraits_TESLevCharacter_ExtractFromVariable(ItemSource* source, void* context);

bool BSScript_NativeFunction0_StubHandler_CallStub_BGSTESLevCharacterBindings(ItemSource* source, ItemCallback callback, void* context, uint32_t argument, Variable* result)
{
    bool found = true;
    Item* item = BSScript_TypeTraits_TESLevCharacter_ExtractFromVariable(source, context);
    if (item)
        callback(context, argument, item);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*result);
    return found;
}
}   // namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_BGSTESLevCharacterBindings

// @f4 0x1413f2830
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_BGSTESLevCharacterBindings {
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

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, void* extra, uint32_t secondExtra);

Item* BSScript_TypeTraits_TESLevCharacter_ExtractFromVariable(ItemSource* source, void* context);

bool BSScript_NativeFunction2_StubHandler_CallStub_BGSTESLevCharacterBindings(ItemSource* source, ItemCallback callback, void* extra, uint32_t secondExtra, void* context, uint32_t argument,
                   Variable* result)
{
    bool found = true;
    Item* item = BSScript_TypeTraits_TESLevCharacter_ExtractFromVariable(source, context);
    if (item)
        callback(context, argument, item, extra, secondExtra);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*result);
    return found;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_BGSTESLevCharacterBindings

// @f4 0x1413f2930
namespace ns_BSScript_TypeTraits_TESLevCharacter_ExtractFromVariable {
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

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x2e)
void* UnpackScriptForm(const void* var) {
    void* result = 0;
    bool valid = IsObjectType(var);
    if (valid) {
        void* obj = BSScript_Variable_AsObjectReference(var)->obj;
        if (obj) {
            valid = BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(0x2eu, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(var)->obj;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->HandleIsType(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0x2eu, handle);
            }
        }
    }
    return result;
}
}   // namespace ns_BSScript_TypeTraits_TESLevCharacter_ExtractFromVariable

// @f4 0x1413f29f0
namespace ns_BSScript_NativeFunction0_TESLevCharacter_void_HasStub {
class TESFile {
public:
    bool BSScript_NativeFunction0_TESLevCharacter_void_HasStub();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::BSScript_NativeFunction0_TESLevCharacter_void_HasStub()
{
    return handle != 0;
}
}   // namespace ns_BSScript_NativeFunction0_TESLevCharacter_void_HasStub

// @f4 0x1413f2a00
namespace ns_BSScript_NativeFunction2_HasStub_BGSTESLevCharacterBindings {
class TESFile {
public:
    bool BSScript_NativeFunction2_HasStub_BGSTESLevCharacterBindings();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::BSScript_NativeFunction2_HasStub_BGSTESLevCharacterBindings()
{
    return handle != 0;
}
}   // namespace ns_BSScript_NativeFunction2_HasStub_BGSTESLevCharacterBindings

// @f4 0x1413f2a10
namespace ns_BSScript_SelfTraits_TESLevCharacter_IsValid {
class NiObject {
public:
    bool BSScript_SelfTraits_TESLevCharacter_IsValid();

    void* vtable;
};

bool NiObject::BSScript_SelfTraits_TESLevCharacter_IsValid()
{
    return vtable != 0;
}
}   // namespace ns_BSScript_SelfTraits_TESLevCharacter_IsValid

// @f4 0x1413f2a20
namespace ns_BSScript_NativeFunction0_TESLevCharacter_void_MarshallAndDispatch {
class TESLevCharacter;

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
bool BSScript_NativeFunction0_StubHandler_CallStub_BGSTESLevCharacterBindings(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESLevCharacter, void>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    return BSScript_NativeFunction0_StubHandler_CallStub_BGSTESLevCharacterBindings(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<TESLevCharacter, void>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_TESLevCharacter_void_MarshallAndDispatch

// @f4 0x1413f2a80
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_BGSTESLevCharacterBindings {
class TESForm;
class TESLevCharacter;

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
TESForm* BSScript_TypeTraits_TESForm_ExtractFromVariable_BGSActorBindings(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction2_StubHandler_CallStub_BGSTESLevCharacterBindings(BSScript::Variable& baseValue, void* callback, TESForm* arg1, unsigned int arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline uint32_t UnpackUInt(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == 3 ? (v->value.i < 0 ? 0 : v->value.i) : 0;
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
bool BSScript::NativeFunction2<TESLevCharacter, void, TESForm*, unsigned int>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    TESForm* arg1 = 0 < frame.size ? BSScript_TypeTraits_TESForm_ExtractFromVariable_BGSActorBindings(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page), vm) : nullptr;
    uint32_t arg2 = 1 < frame.size ? UnpackUInt(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 1, page)) : 0u;
    return BSScript_NativeFunction2_StubHandler_CallStub_BGSTESLevCharacterBindings(baseValue, callback, arg1, arg2, vm, stackID, result);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_BGSTESLevCharacterBindings

// @f4 0x1413f2b70
namespace ns_BSScript_TypeTraits_TESLevCharacter_TypeMatches {
extern "C" {
    int __fastcall BSScript_TypeInfo_GetRawType(void* obj);
    void** __fastcall BSScript_Variable_AsObjectReference(void* obj);
    void* __fastcall BSScript_Object_GetHandle(void* sub);
}

struct _1413f2b70_Mgr {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" _1413f2b70_Mgr* BSScript_Object_pHandlePolicy;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot(void* obj) {
    bool ok = (BSScript_TypeInfo_GetRawType(obj) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *BSScript_Variable_AsObjectReference(obj);
        if (sub && BSScript_Object_pHandlePolicy->Check(0x2e, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSScript_TypeTraits_TESLevCharacter_TypeMatches

// @f4 0x142adade0
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESLevCharacterBindings {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BGSTESLevCharacterBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESLevCharacterBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSTESLevCharacterBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSTESLevCharacterBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSTESLevCharacterBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESLevCharacterBindings

// @f4 0x142adae10
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSTESLevCharacterBindings {
extern unsigned char string_2[];
extern unsigned char sEmptyStateNameC_BGSTESLevCharacterBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESLevCharacterBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSTESLevCharacterBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSTESLevCharacterBindings, string_2);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSTESLevCharacterBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSTESLevCharacterBindings

// @f4 0x142adae40
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSTESLevCharacterBindings {
extern const char string_39[];       // "self"
extern unsigned char sSelfVarNameC_BGSTESLevCharacterBindings[];    // sSelfVarNameC

void BSFixedString_ctor_char(unsigned char* self, const char* text);   // BSFixedString::BSFixedString
__int64 atexit_atonexit(void (*func)());                        // atexit
void atexit_BSScript_Constants_sSelfVarNameC_BGSTESLevCharacterBindings();                                         // dynamic atexit destructor for sSelfVarNameC

void init_BSScript_Constants_sSelfVarNameC_BGSTESLevCharacterBindings()   // src: PDB 1.10.155 - BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''
{
    BSFixedString_ctor_char(sSelfVarNameC_BGSTESLevCharacterBindings, string_39);
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSTESLevCharacterBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSTESLevCharacterBindings

// @f4 0x142adae70
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSTESLevCharacterBindings {
class BSFixedString;

extern BSFixedString sStateVarNameC_BGSTESLevCharacterBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BGSTESLevCharacterBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSTESLevCharacterBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSTESLevCharacterBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSTESLevCharacterBindings);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSTESLevCharacterBindings

// @f4 0x142adaea0
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESLevCharacterBindings {
extern unsigned char string_2[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSTESLevCharacterBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESLevCharacterBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESLevCharacterBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSTESLevCharacterBindings, string_2);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESLevCharacterBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESLevCharacterBindings

// @f4 0x142adaed0
namespace ns_init_ScriptShared_sUserFlagConditional_BGSTESLevCharacterBindings {
class BSFixedString;

extern BSFixedString sUserFlagConditional_BGSTESLevCharacterBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_ScriptShared_sUserFlagConditional_BGSTESLevCharacterBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_ScriptShared_sUserFlagConditional_BGSTESLevCharacterBindings()
{
    BSFixedString_ctor_char(&sUserFlagConditional_BGSTESLevCharacterBindings, "conditional");
    atexit_atonexit(atexit_ScriptShared_sUserFlagConditional_BGSTESLevCharacterBindings);
}
}   // namespace ns_init_ScriptShared_sUserFlagConditional_BGSTESLevCharacterBindings

// @f4 0x142bfa220
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSTESLevCharacterBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSTESLevCharacterBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESLevCharacterBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSTESLevCharacterBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSTESLevCharacterBindings

// @f4 0x142bfa230
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSTESLevCharacterBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSTESLevCharacterBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESLevCharacterBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSTESLevCharacterBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSTESLevCharacterBindings

// @f4 0x142bfa240
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSTESLevCharacterBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSTESLevCharacterBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSTESLevCharacterBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSTESLevCharacterBindings); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSTESLevCharacterBindings

// @f4 0x142bfa250
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESLevCharacterBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSTESLevCharacterBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSTESLevCharacterBindings() { BSFixedString_dtor(&sStateVarNameC_BGSTESLevCharacterBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESLevCharacterBindings

// @f4 0x142bfa260
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESLevCharacterBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSTESLevCharacterBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESLevCharacterBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSTESLevCharacterBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESLevCharacterBindings

// @f4 0x142bfa270
namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSTESLevCharacterBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUserFlagConditional_BGSTESLevCharacterBindings;
void BSFixedString_dtor(void *object);

void atexit_ScriptShared_sUserFlagConditional_BGSTESLevCharacterBindings() { BSFixedString_dtor(&sUserFlagConditional_BGSTESLevCharacterBindings); }
}   // namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSTESLevCharacterBindings
