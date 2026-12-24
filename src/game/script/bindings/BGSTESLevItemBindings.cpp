// Functions of game/script/bindings/BGSTESLevItemBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSFixedString.h"
#include <new>

// @f4 0x1413f2d10
namespace ns_GameScript_BindTESLevItemTypeToScript {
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

// Reports entry 56 as "LeveledItem".  src: STRING "LeveledItem"
void GameScript_BindTESLevItemTypeToScript(Holder* holder)
{
    holder->sink->Report(56, "LeveledItem");
}
}   // namespace ns_GameScript_BindTESLevItemTypeToScript

// @f4 0x1413f2ea0
#pragma push_macro("F4_LEVELED_LIST_DECL")
namespace ns_GameScript_BindTESLevItemToScript_mem_LeveledItem_Revert_LeveledItem_Revert {
#ifndef F4_LEVELED_LIST_DECL
#define F4_LEVELED_LIST_DECL
class TESLeveledList { public: void RemoveAllScriptAddedLeveledObjects(); };
#endif
struct ListOwner { unsigned char unknown[0x68]; TESLeveledList list; };

void GameScript_BindTESLevItemToScript_mem_LeveledItem_Revert_LeveledItem_Revert(void*, void*, ListOwner* owner)
{
    owner->list.RemoveAllScriptAddedLeveledObjects();
}
}   // namespace ns_GameScript_BindTESLevItemToScript_mem_LeveledItem_Revert_LeveledItem_Revert
#pragma pop_macro("F4_LEVELED_LIST_DECL")

// @f4 0x1413f2eb0
namespace ns_BSScript_NativeFunction0_TESLevItem_void_ctor {
extern __declspec(thread) unsigned int etMemContextS_2;
void BSScript_NF_util_NativeFunctionBase_ctor_char_char_bool_u_int(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction0_TESLevItem_void_vftable[];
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

NativeFunction* BSScript_NativeFunction0_TESLevItem_void_ctor(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	BSScript_NF_util_NativeFunctionBase_ctor_char_char_bool_u_int(apThis, apName, apObject, false, 0);
	apThis->pCallback = apCallback;
	apThis->vptr = BSScript_NativeFunction0_TESLevItem_void_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction0_TESLevItem_void_ctor

// @f4 0x1413f3090
namespace ns_BSScript_NativeFunction0_TESLevItem_void_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_TESLevItem_void_scalar_deleting_dtor(void* apArg1, int apArg2)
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
}   // namespace ns_BSScript_NativeFunction0_TESLevItem_void_scalar_deleting_dtor

// @f4 0x1413f30f0
namespace ns_BSScript_NativeFunction3_scalar_deleting_dtor_BGSTESLevItemBindings {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction3_scalar_deleting_dtor_BGSTESLevItemBindings(void* apArg1, int apArg2)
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
}   // namespace ns_BSScript_NativeFunction3_scalar_deleting_dtor_BGSTESLevItemBindings

// @f4 0x1413f3150
namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_BGSTESLevItemBindings {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction0_StubHandler_CallStub_BGSTESLevItemBindings: looks up the item for a context and hands it to a callback; then the script result is reset to a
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

Item* BSScript_TypeTraits_TESLevItem_ExtractFromVariable(ItemSource* source, void* context);

bool BSScript_NativeFunction0_StubHandler_CallStub_BGSTESLevItemBindings(ItemSource* source, ItemCallback callback, void* context, uint32_t argument, Variable* result)
{
    bool found = true;
    Item* item = BSScript_TypeTraits_TESLevItem_ExtractFromVariable(source, context);
    if (item)
        callback(context, argument, item);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*result);
    return found;
}
}   // namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_BGSTESLevItemBindings

// @f4 0x1413f3230
namespace ns_BSScript_NativeFunction3_StubHandler_CallStub_BGSTESLevItemBindings {
// BSScript_NativeFunction3_StubHandler_CallStub_BGSTESLevItemBindings: looks an entry up, hands it to a callback, then resets the caller's result value to an empty one
// (a lazily built shared empty value). Returns whether the lookup found anything.

struct ScriptValue {
    union {
        uint64_t raw;
        uint32_t kind;
    } type;
    void* data;
};

typedef void (*FoundCallback)(void* key, uint32_t keyArg, void* found, void* context, uint32_t arg0, uint32_t arg1);

void* BSScript_TypeTraits_TESLevItem_ExtractFromVariable(void* owner, void* key);
void BSScript_Variable_Assign(ScriptValue* dst, const ScriptValue* src);
void BSScript_Variable_Cleanup(ScriptValue* value);
int atexit_atonexit(void (*func)());
void atexit_BSScript_Variable_QNoneValue_noneVar();

// The shared empty value and its one-time construction guard (bit 0).
extern ScriptValue BSScript_Variable_QNoneValue_noneVar;
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;

static inline void InitValue(ScriptValue* value)
{
    value->type.raw = 0;
    value->type.kind = 0;
    value->data = 0;
}

bool BSScript_NativeFunction3_StubHandler_CallStub_BGSTESLevItemBindings(void* owner, FoundCallback callback, void* context, uint32_t arg0, uint32_t arg1, void* key,
                   uint32_t keyArg, ScriptValue* result)
{
    bool found = true;
    void* entry = BSScript_TypeTraits_TESLevItem_ExtractFromVariable(owner, key);
    if (entry) {
        callback(key, keyArg, entry, context, arg0, arg1);
    } else {
        found = false;
    }

    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        InitValue(&BSScript_Variable_QNoneValue_noneVar);
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    ScriptValue empty;
    InitValue(&empty);
    BSScript_Variable_Assign(&empty, &BSScript_Variable_QNoneValue_noneVar);
    // swap the empty copy into the result; the old contents are released with the temporary
    uint64_t oldType = result->type.raw;
    result->type.raw = empty.type.raw;
    empty.type.raw = oldType;
    void* newData = empty.data;
    empty.data = result->data;
    result->data = newData;
    BSScript_Variable_Cleanup(&empty);
    return found;
}
}   // namespace ns_BSScript_NativeFunction3_StubHandler_CallStub_BGSTESLevItemBindings

// @f4 0x1413f3330
namespace ns_BSScript_TypeTraits_TESLevItem_ExtractFromVariable {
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

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x38)
void* UnpackScriptForm(const void* var) {
    void* result = 0;
    bool valid = IsObjectType(var);
    if (valid) {
        void* obj = BSScript_Variable_AsObjectReference(var)->obj;
        if (obj) {
            valid = BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(0x38u, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(var)->obj;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->HandleIsType(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0x38u, handle);
            }
        }
    }
    return result;
}
}   // namespace ns_BSScript_TypeTraits_TESLevItem_ExtractFromVariable

// @f4 0x1413f33f0
namespace ns_BSScript_NativeFunction0_TESLevItem_void_HasStub {
class TESFile {
public:
    bool BSScript_NativeFunction0_TESLevItem_void_HasStub();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::BSScript_NativeFunction0_TESLevItem_void_HasStub()
{
    return handle != 0;
}
}   // namespace ns_BSScript_NativeFunction0_TESLevItem_void_HasStub

// @f4 0x1413f3400
namespace ns_BSScript_NativeFunction3_HasStub_BGSTESLevItemBindings {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction3_HasStub_BGSTESLevItemBindings(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction3_HasStub_BGSTESLevItemBindings

// @f4 0x1413f3410
namespace ns_BSScript_SelfTraits_TESLevItem_IsValid {
class NiObject {
public:
    bool BSScript_SelfTraits_TESLevItem_IsValid();

    void* vtable;
};

bool NiObject::BSScript_SelfTraits_TESLevItem_IsValid()
{
    return vtable != 0;
}
}   // namespace ns_BSScript_SelfTraits_TESLevItem_IsValid

// @f4 0x1413f3420
namespace ns_BSScript_NativeFunction0_TESLevItem_void_MarshallAndDispatch {
class TESLevItem;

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
bool BSScript_NativeFunction0_StubHandler_CallStub_BGSTESLevItemBindings(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESLevItem, void>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    return BSScript_NativeFunction0_StubHandler_CallStub_BGSTESLevItemBindings(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<TESLevItem, void>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_TESLevItem_void_MarshallAndDispatch

// @f4 0x1413f3480
namespace ns_BSScript_NativeFunction3_MarshallAndDispatch_BGSTESLevItemBindings {
class TESForm;
class TESLevItem;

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
bool BSScript_NativeFunction3_StubHandler_CallStub_BGSTESLevItemBindings(BSScript::Variable& baseValue, void* callback, TESForm* arg1, unsigned int arg2, unsigned int arg3, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline uint32_t UnpackUInt(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == 3 ? (v->value.i < 0 ? 0 : v->value.i) : 0;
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
bool BSScript::NativeFunction3<TESLevItem, void, TESForm*, unsigned int, unsigned int>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    TESForm* arg1 = 0 < frame.size ? BSScript_TypeTraits_TESForm_ExtractFromVariable_BGSActorBindings(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page), vm) : nullptr;
    uint32_t arg2 = 1 < frame.size ? UnpackUInt(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 1, page)) : 0u;
    uint32_t arg3 = 2 < frame.size ? UnpackUInt(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 2, page)) : 0u;
    return BSScript_NativeFunction3_StubHandler_CallStub_BGSTESLevItemBindings(baseValue, callback, arg1, arg2, arg3, vm, stackID, result);
}
}   // namespace ns_BSScript_NativeFunction3_MarshallAndDispatch_BGSTESLevItemBindings

// @f4 0x1413f35c0
namespace ns_BSScript_TypeTraits_TESLevItem_TypeMatches {
extern "C" {
    int __fastcall BSScript_TypeInfo_GetRawType(void* obj);
    void** __fastcall BSScript_Variable_AsObjectReference(void* obj);
    void* __fastcall BSScript_Object_GetHandle(void* sub);
}

struct _1413f35c0_Mgr {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" _1413f35c0_Mgr* BSScript_Object_pHandlePolicy;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot(void* obj) {
    bool ok = (BSScript_TypeInfo_GetRawType(obj) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *BSScript_Variable_AsObjectReference(obj);
        if (sub && BSScript_Object_pHandlePolicy->Check(0x38, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSScript_TypeTraits_TESLevItem_TypeMatches

// @f4 0x142adaf00
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESLevItemBindings {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BGSTESLevItemBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESLevItemBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSTESLevItemBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSTESLevItemBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSTESLevItemBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESLevItemBindings

// @f4 0x142adaf30
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSTESLevItemBindings {
extern unsigned char string_2[];
extern unsigned char sEmptyStateNameC_BGSTESLevItemBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESLevItemBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSTESLevItemBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSTESLevItemBindings, string_2);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSTESLevItemBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSTESLevItemBindings

// @f4 0x142adaf60
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSTESLevItemBindings {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BGSTESLevItemBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BGSTESLevItemBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSTESLevItemBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSTESLevItemBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSTESLevItemBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSTESLevItemBindings

// @f4 0x142adaf90
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSTESLevItemBindings {
class BSFixedString;

extern BSFixedString sStateVarNameC_BGSTESLevItemBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BGSTESLevItemBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSTESLevItemBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSTESLevItemBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSTESLevItemBindings);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSTESLevItemBindings

// @f4 0x142adafc0
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESLevItemBindings {
extern unsigned char string_2[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSTESLevItemBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESLevItemBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESLevItemBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSTESLevItemBindings, string_2);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESLevItemBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESLevItemBindings

// @f4 0x142adaff0
namespace ns_init_ScriptShared_sUserFlagConditional_BGSTESLevItemBindings {
class BSFixedString;

extern BSFixedString sUserFlagConditional_BGSTESLevItemBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_ScriptShared_sUserFlagConditional_BGSTESLevItemBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_ScriptShared_sUserFlagConditional_BGSTESLevItemBindings()
{
    BSFixedString_ctor_char(&sUserFlagConditional_BGSTESLevItemBindings, "conditional");
    atexit_atonexit(atexit_ScriptShared_sUserFlagConditional_BGSTESLevItemBindings);
}
}   // namespace ns_init_ScriptShared_sUserFlagConditional_BGSTESLevItemBindings

// @f4 0x142bfa280
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSTESLevItemBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSTESLevItemBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESLevItemBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSTESLevItemBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSTESLevItemBindings

// @f4 0x142bfa290
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSTESLevItemBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSTESLevItemBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESLevItemBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSTESLevItemBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSTESLevItemBindings

// @f4 0x142bfa2a0
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSTESLevItemBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSTESLevItemBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSTESLevItemBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSTESLevItemBindings); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSTESLevItemBindings

// @f4 0x142bfa2b0
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESLevItemBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSTESLevItemBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSTESLevItemBindings() { BSFixedString_dtor(&sStateVarNameC_BGSTESLevItemBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESLevItemBindings

// @f4 0x142bfa2c0
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESLevItemBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSTESLevItemBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESLevItemBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSTESLevItemBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESLevItemBindings

// @f4 0x142bfa2d0
namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSTESLevItemBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUserFlagConditional_BGSTESLevItemBindings;
void BSFixedString_dtor(void *object);

void atexit_ScriptShared_sUserFlagConditional_BGSTESLevItemBindings() { BSFixedString_dtor(&sUserFlagConditional_BGSTESLevItemBindings); }
}   // namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSTESLevItemBindings
