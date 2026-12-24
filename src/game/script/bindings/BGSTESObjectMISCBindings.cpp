// Functions of game/script/bindings/BGSTESObjectMISCBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <utility>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <cstdint>
#include <intrin.h>
#include "NiRefObject.h"
#include "TESForm.h"
#include <type_traits>

// @f4 0x1413face0
namespace ns_GameScript_BindTESObjectMISCTypeToScript {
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

// Reports entry 35 as "MiscObject".  src: STRING "MiscObject"
void GameScript_BindTESObjectMISCTypeToScript(Holder* holder)
{
    holder->sink->Report(35, "MiscObject");
}
}   // namespace ns_GameScript_BindTESObjectMISCTypeToScript

// @f4 0x1413fb050
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_BGSTESObjectMISCBindings {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_dtor_BGSTESObjectMISCBindings(void* apArg1, int apArg2)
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
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_BGSTESObjectMISCBindings

// @f4 0x1413fb170
namespace ns_BSScript_TypeTraits_BGSComponent_ExtractFromVariable {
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

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x8)
void* UnpackScriptForm(const void* var) {
    void* result = 0;
    bool valid = IsObjectType(var);
    if (valid) {
        void* obj = BSScript_Variable_AsObjectReference(var)->obj;
        if (obj) {
            valid = BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(0x8u, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(var)->obj;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->HandleIsType(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0x8u, handle);
            }
        }
    }
    return result;
}
}   // namespace ns_BSScript_TypeTraits_BGSComponent_ExtractFromVariable

// @f4 0x1413fb230
namespace ns_BSScript_TypeTraits_TESObjectMISC_ExtractFromVariable {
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

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x23)
void* UnpackScriptForm(const void* var) {
    void* result = 0;
    bool valid = IsObjectType(var);
    if (valid) {
        void* obj = BSScript_Variable_AsObjectReference(var)->obj;
        if (obj) {
            valid = BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(0x23u, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(var)->obj;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->HandleIsType(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0x23u, handle);
            }
        }
    }
    return result;
}
}   // namespace ns_BSScript_TypeTraits_TESObjectMISC_ExtractFromVariable

// @f4 0x1413fb2f0
namespace ns_BSScript_TypeTraits_BGSComponent_GetFromStackFrame {
// Papyrus (BSScript) stack frame of a native call: owning stack first, argument count at +0x38.  src: reasoned name
struct BSScriptStackFrame {
    void* parent;
    uint8_t unk08[0x30];
    uint32_t size;
};

// BSScript::Stack::GetStackFrameVariable(frame, index, pageHint): the argument's variable slot
void* BSScript_Stack_GetStackFrameVariable(void* stack, BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint);
// unpacks one script variable into the native argument; returns the unpacked value
void* BSScript_TypeTraits_BGSComponent_ExtractFromVariable(void* variable, void* out);

// src: reasoned name: fetch native-call argument <index> from the papyrus stack frame and unpack it (null past the end)
void* UnpackStackFrameArgument(BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint, void* out)
{
    if (index < frame->size) {
        return BSScript_TypeTraits_BGSComponent_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(frame->parent, frame, index, pageHint), out);
    }
    return nullptr;
}
}   // namespace ns_BSScript_TypeTraits_BGSComponent_GetFromStackFrame

// @f4 0x1413fb330
namespace ns_BSScript_NativeFunction1_TESObjectMISC_unsigned_int_BGSComponent_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_TESObjectMISC_unsigned_int_BGSComponent_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_TESObjectMISC_unsigned_int_BGSComponent_HasStub

// @f4 0x1413fb340
namespace ns_BSScript_SelfTraits_TESObjectMISC_IsValid {
class NiObject {
public:
    bool BSScript_SelfTraits_TESObjectMISC_IsValid();

    void* vtable;
};

bool NiObject::BSScript_SelfTraits_TESObjectMISC_IsValid()
{
    return vtable != 0;
}
}   // namespace ns_BSScript_SelfTraits_TESObjectMISC_IsValid

// @f4 0x1413fb350
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_BGSTESObjectMISCBindings {
class BGSComponent;
class TESObjectMISC;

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
BGSComponent* BSScript_TypeTraits_BGSComponent_ExtractFromVariable(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction1_StubHandler_CallStub_BGSTESObjectMISCBindings(BSScript::Variable& baseValue, BSScript::NativeFunction1<TESObjectMISC, unsigned int, BGSComponent*>::Callback callback, BGSComponent* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? BSScript_TypeTraits_BGSComponent_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page), vm) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_BGSTESObjectMISCBindings(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<TESObjectMISC, unsigned int, BGSComponent*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_BGSTESObjectMISCBindings

// @f4 0x1413fb3f0
namespace ns_BSScript_TypeTraits_BGSComponent_QTypeInfo {
extern "C" uint64_t* BSScript_TypeInfo_ctor_BSScriptTypeInfo(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* BSScript_TypeTraits_BGSComponent_QTypeInfo(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 8, &p)) {
        src = BSScript_TypeInfo_ctor_BSScriptTypeInfo(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace ns_BSScript_TypeTraits_BGSComponent_QTypeInfo

// @f4 0x1413fb470
namespace ns_BSScript_TypeTraits_BGSComponent_TypeMatches {
struct ScriptValue;
struct ScriptObject;
struct ScriptObjectType;
struct ScriptRegistry;

struct ScriptRegistryDispatch
{
    void (*destroy)(ScriptRegistry*);
    bool (*hasType)(ScriptRegistry*, uint32_t type, ScriptObjectType* objectType);
};

struct ScriptRegistry
{
    const ScriptRegistryDispatch* dispatch;
};

extern ScriptRegistry* BSScript_Object_pHandlePolicy;
uint32_t BSScript_TypeInfo_GetRawType(const ScriptValue* value);
ScriptObject* const* BSScript_Variable_AsObjectReference(const ScriptValue* value);
ScriptObjectType* BSScript_Object_GetHandle(ScriptObject* object);

inline bool IsObject(const ScriptValue* value)
{
    return BSScript_TypeInfo_GetRawType(value) == 1 ? true : false;
}

bool BSScript_TypeTraits_BGSComponent_TypeMatches(const ScriptValue* value)
{
    const bool isObject = IsObject(value);
    if (!isObject)
        return isObject;

    ScriptObject* object = *BSScript_Variable_AsObjectReference(value);
    if (object)
    {
        const ScriptRegistryDispatch* dispatch = BSScript_Object_pHandlePolicy->dispatch;
        ScriptObjectType* type = BSScript_Object_GetHandle(object);
        if (dispatch->hasType(BSScript_Object_pHandlePolicy, 8, type))
            return true;
    }
    return false;
}
}   // namespace ns_BSScript_TypeTraits_BGSComponent_TypeMatches

// @f4 0x1413fb4d0
namespace ns_BSScript_TypeTraits_TESObjectMISC_TypeMatches {
extern "C" {
    int __fastcall BSScript_TypeInfo_GetRawType(void* obj);
    void** __fastcall BSScript_Variable_AsObjectReference(void* obj);
    void* __fastcall BSScript_Object_GetHandle(void* sub);
}

struct _1413fb4d0_Mgr {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" _1413fb4d0_Mgr* BSScript_Object_pHandlePolicy;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot(void* obj) {
    bool ok = (BSScript_TypeInfo_GetRawType(obj) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *BSScript_Variable_AsObjectReference(obj);
        if (sub && BSScript_Object_pHandlePolicy->Check(0x23, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSScript_TypeTraits_TESObjectMISC_TypeMatches

// @f4 0x142adbaf0
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESObjectMISCBindings {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BGSTESObjectMISCBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESObjectMISCBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSTESObjectMISCBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSTESObjectMISCBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSTESObjectMISCBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESObjectMISCBindings

// @f4 0x142adbb20
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSTESObjectMISCBindings {
extern unsigned char string_2[];
extern unsigned char sEmptyStateNameC_BGSTESObjectMISCBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESObjectMISCBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSTESObjectMISCBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSTESObjectMISCBindings, string_2);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSTESObjectMISCBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSTESObjectMISCBindings

// @f4 0x142adbb50
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSTESObjectMISCBindings {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BGSTESObjectMISCBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BGSTESObjectMISCBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSTESObjectMISCBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSTESObjectMISCBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSTESObjectMISCBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSTESObjectMISCBindings

// @f4 0x142adbb80
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSTESObjectMISCBindings {
class BSFixedString;

extern BSFixedString sStateVarNameC_BGSTESObjectMISCBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BGSTESObjectMISCBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSTESObjectMISCBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSTESObjectMISCBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSTESObjectMISCBindings);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSTESObjectMISCBindings

// @f4 0x142adbbb0
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectMISCBindings {
extern unsigned char string_2[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSTESObjectMISCBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectMISCBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectMISCBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSTESObjectMISCBindings, string_2);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectMISCBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectMISCBindings

// @f4 0x142bfa6a0
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSTESObjectMISCBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSTESObjectMISCBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESObjectMISCBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSTESObjectMISCBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSTESObjectMISCBindings

// @f4 0x142bfa6b0
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSTESObjectMISCBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSTESObjectMISCBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESObjectMISCBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSTESObjectMISCBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSTESObjectMISCBindings

// @f4 0x142bfa6c0
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSTESObjectMISCBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSTESObjectMISCBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSTESObjectMISCBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSTESObjectMISCBindings); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSTESObjectMISCBindings

// @f4 0x142bfa6d0
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESObjectMISCBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSTESObjectMISCBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSTESObjectMISCBindings() { BSFixedString_dtor(&sStateVarNameC_BGSTESObjectMISCBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESObjectMISCBindings

// @f4 0x142bfa6e0
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectMISCBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSTESObjectMISCBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectMISCBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSTESObjectMISCBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectMISCBindings
