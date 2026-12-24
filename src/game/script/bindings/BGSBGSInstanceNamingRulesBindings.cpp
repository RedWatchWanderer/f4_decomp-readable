// Functions of game/script/bindings/BGSBGSInstanceNamingRulesBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x1412c7880
namespace ns_GameScript_mem_InstanceNamingRules_MergeWith {
// The base error-message constructor and destructor.  src: traced callee
extern "C" void BSScript_ICachedErrorMessage_ctor(void* pError);
extern "C" void BSScript_ICachedErrorMessage_dtor(void* pError);
// The name half of the message block, constructed and destroyed in place.
// src: traced callee
extern "C" void* BSFixedString_ctor_void(void* pName);

// The concrete "const char*" error message vtable.  src: RTTI
extern "C" char BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
// "Cannot merge an InstanceNamingRules form with a None object".
// src: string in the executable
extern "C" char string_1045[];

// Ownership-checked string; only its destructor is needed here.  src: reasoned name
class BSFixedString {
public:
    ~BSFixedString();
};

// The script error interface the message is delivered to.  src: reasoned name
struct TargetVtbl {
    void* unused[0x3c];
    void (*send)(void* self, void* pError, int32_t iId, int32_t iFlags);  // +0x1e0
};

// A cached error message: the vtable plus the text it reports.  src: reasoned name
struct ErrorObject {
    void* m_pVtable;       // +0x00
    const char* m_pText;   // +0x08
};

// The message object together with its compressed name.  src: reasoned name
struct ErrorBlock {
    ErrorObject error;     // +0x00
    char name[8];          // +0x10
};

// Merges another rule set into this one.  src: string ("Cannot merge an
// InstanceNamingRules form with a None object")
extern "C" void BGSInstanceNamingRules_MergeWith(void* pTarget, void* pSource);

// Merges the other rule set, or reports the None argument as an error.
// src: string ("Cannot merge an InstanceNamingRules form with a None object")
void GameScript_mem_InstanceNamingRules_MergeWith(void* self, uint32_t uiId, void* pTarget, void* pSource)
{
    if (pSource != NULL)
    {
        BGSInstanceNamingRules_MergeWith(pTarget, pSource);
    }
    else
    {
        ErrorBlock block;
        BSScript_ICachedErrorMessage_ctor(&block.error);
        block.error.m_pVtable = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        block.error.m_pText = string_1045;
        BSFixedString_ctor_void(block.name);

        (*(TargetVtbl**)self)->send(self, &block.error, uiId, 2);
        ((BSFixedString*)block.name)->~BSFixedString();
        BSScript_ICachedErrorMessage_dtor(&block.error);
    }
}
}   // namespace ns_GameScript_mem_InstanceNamingRules_MergeWith

// @f4 0x1412c7920
namespace ns_GameScript_BindBGSInstanceNamingRulesTypeToScript {
// src: STRING "InstanceNamingRules" (the script object type name it passes); reasoned name. It forwards the type id 0x93 and
// that name to virtual slot 7 of the object held at offset 0 (a script type registration shape).
void GameScript_BindBGSInstanceNamingRulesTypeToScript(void** owner)
{
    void* vm = *owner;
    typedef void (*Fn)(void*, uint32_t, const char*);
    (*reinterpret_cast<Fn**>(vm))[7](vm, 0x93, "InstanceNamingRules");
}
}   // namespace ns_GameScript_BindBGSInstanceNamingRulesTypeToScript

// @f4 0x1412c7a00
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_60_char_60_u_int_BSScript_ErrorLogger_Severity {
void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor_void(void* object);
void BSFixedString_dtor(void* object);

namespace BSScript {

// The interface base is novtable: its out-of-line constructor installs the vptr.
struct __declspec(novtable) ICachedErrorMessage {
    virtual void GetMessage() = 0;
    ICachedErrorMessage() { BSScript_ICachedErrorMessage_ctor(this); }
};

namespace Internal {

// The reference-counted message storage subobject.
struct CachedErrorMessageStorage {
    void* holder;
    uint64_t reserved;
    CachedErrorMessageStorage() { BSFixedString_ctor_void(this); }
};

// src: RTTI (??_7?$CachedErrorMessageImpl@PEBD@Internal@BSScript@@6B@)
template <typename T>
struct CachedErrorMessageImpl : ICachedErrorMessage {
    virtual void GetMessage() {}
    CachedErrorMessageImpl(T text) : message(text) {}
    T message;
    CachedErrorMessageStorage storage;
};

} // namespace Internal
} // namespace BSScript

// The reporting interface; reportError is virtual slot 0x1e0 / 8 = 60.
class ScriptErrorReporter {
public:
    virtual void diagnostic00() = 0;
    virtual void diagnostic01() = 0;
    virtual void diagnostic02() = 0;
    virtual void diagnostic03() = 0;
    virtual void diagnostic04() = 0;
    virtual void diagnostic05() = 0;
    virtual void diagnostic06() = 0;
    virtual void diagnostic07() = 0;
    virtual void diagnostic08() = 0;
    virtual void diagnostic09() = 0;
    virtual void diagnostic10() = 0;
    virtual void diagnostic11() = 0;
    virtual void diagnostic12() = 0;
    virtual void diagnostic13() = 0;
    virtual void diagnostic14() = 0;
    virtual void diagnostic15() = 0;
    virtual void diagnostic16() = 0;
    virtual void diagnostic17() = 0;
    virtual void diagnostic18() = 0;
    virtual void diagnostic19() = 0;
    virtual void diagnostic20() = 0;
    virtual void diagnostic21() = 0;
    virtual void diagnostic22() = 0;
    virtual void diagnostic23() = 0;
    virtual void diagnostic24() = 0;
    virtual void diagnostic25() = 0;
    virtual void diagnostic26() = 0;
    virtual void diagnostic27() = 0;
    virtual void diagnostic28() = 0;
    virtual void diagnostic29() = 0;
    virtual void diagnostic30() = 0;
    virtual void diagnostic31() = 0;
    virtual void diagnostic32() = 0;
    virtual void diagnostic33() = 0;
    virtual void diagnostic34() = 0;
    virtual void diagnostic35() = 0;
    virtual void diagnostic36() = 0;
    virtual void diagnostic37() = 0;
    virtual void diagnostic38() = 0;
    virtual void diagnostic39() = 0;
    virtual void diagnostic40() = 0;
    virtual void diagnostic41() = 0;
    virtual void diagnostic42() = 0;
    virtual void diagnostic43() = 0;
    virtual void diagnostic44() = 0;
    virtual void diagnostic45() = 0;
    virtual void diagnostic46() = 0;
    virtual void diagnostic47() = 0;
    virtual void diagnostic48() = 0;
    virtual void diagnostic49() = 0;
    virtual void diagnostic50() = 0;
    virtual void diagnostic51() = 0;
    virtual void diagnostic52() = 0;
    virtual void diagnostic53() = 0;
    virtual void diagnostic54() = 0;
    virtual void diagnostic55() = 0;
    virtual void diagnostic56() = 0;
    virtual void diagnostic57() = 0;
    virtual void diagnostic58() = 0;
    virtual void diagnostic59() = 0;
    virtual void reportError(BSScript::ICachedErrorMessage* error, int code, int subcode) = 0;

    void BSScript_IVirtualMachine_PostErrorToLogger_char_60_char_60_u_int_BSScript_ErrorLogger_Severity(const char* text, int code, int subcode);
};

void ScriptErrorReporter::BSScript_IVirtualMachine_PostErrorToLogger_char_60_char_60_u_int_BSScript_ErrorLogger_Severity(const char* text, int code, int subcode) {
    BSScript::Internal::CachedErrorMessageImpl<const char*> error(text);
    reportError(&error, code, subcode);
    BSFixedString_dtor(&error.storage);
    BSScript_ICachedErrorMessage_dtor(&error);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_60_char_60_u_int_BSScript_ErrorLogger_Severity

// @f4 0x1412c7a90
namespace ns_BSScript_Internal_CachedErrorMessageImpl_char_ctor_BGSBGSInstanceNamingRulesBindings {
extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor_void(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_char_ctor_BGSBGSInstanceNamingRulesBindings(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    BSFixedString_ctor_void(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_char_ctor_BGSBGSInstanceNamingRulesBindings

// @f4 0x1412c7bd0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_char_dtor_BGSBGSInstanceNamingRulesBindings {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_char_dtor_BGSBGSInstanceNamingRulesBindings();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_char_dtor_BGSBGSInstanceNamingRulesBindings()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_char_dtor_BGSBGSInstanceNamingRulesBindings

// @f4 0x1412c7c10
namespace ns_BSScript_Internal_CachedErrorMessageImpl_char_scalar_deleting_dtor_BGSBGSInstanceNamingRulesBindings {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl1412c7c10 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl1412c7c10* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl1412c7c10* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl1412c7c10* CachedErrorMessageImpl1412c7c10::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_char_scalar_deleting_dtor_BGSBGSInstanceNamingRulesBindings

// @f4 0x1412c7c80
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_BGSBGSInstanceNamingRulesBindings {
struct Resource;
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSScript_NF_util_NativeFunctionBase_dtor(Resource* resource);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

Resource* BSScript_NativeFunction1_scalar_deleting_dtor_BGSBGSInstanceNamingRulesBindings(Resource* resource, uint32_t destructionFlags)
{
    BSScript_NF_util_NativeFunctionBase_dtor(resource);
    if (destructionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, false);
    }
    return resource;
}
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_BGSBGSInstanceNamingRulesBindings

// @f4 0x1412c7ce0
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_BGSBGSInstanceNamingRulesBindings {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction1_StubHandler_CallStub_BGSBGSInstanceNamingRulesBindings: looks up the item for a context and hands it to a callback with one extra value; then the script result is reset to a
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

Item* BSScript_TypeTraits_BGSInstanceNamingRules_ExtractFromVariable_BGSBGSInstanceNamingRulesBindings(ItemSource* source, void* context);

bool BSScript_NativeFunction1_StubHandler_CallStub_BGSBGSInstanceNamingRulesBindings(ItemSource* source, ItemCallback callback, void* extra, void* context, uint32_t argument,
                   Variable* result)
{
    bool found = true;
    Item* item = BSScript_TypeTraits_BGSInstanceNamingRules_ExtractFromVariable_BGSBGSInstanceNamingRulesBindings(source, context);
    if (item)
        callback(context, argument, item, extra);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*result);
    return found;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_BGSBGSInstanceNamingRulesBindings

// @f4 0x1412c7dc0
namespace ns_BSScript_TypeTraits_void_CreateVarFromValue {
struct Object
{
    union
    {
        uint64_t unk00;
        uint32_t unk04;
    };
    uint64_t unk08;
    uint32_t unk10;
};

extern Object BSScript_Variable_QNoneValue_noneVar;
extern uint8_t atexit_BSScript_Variable_QNoneValue_noneVar_address;

void atexit_atonexit(void* arg);
void BSScript_Variable_Assign(Object* entry, Object* state);

Object* BSScript_TypeTraits_void_CreateVarFromValue(Object* entry)
{
    uint32_t flags = BSScript_Variable_QNoneValue_noneVar.unk10;
    if (!(flags & 1))
    {
        flags |= 1;
        BSScript_Variable_QNoneValue_noneVar.unk00 = 0;
        BSScript_Variable_QNoneValue_noneVar.unk04 = 0;
        BSScript_Variable_QNoneValue_noneVar.unk08 = 0;
        BSScript_Variable_QNoneValue_noneVar.unk10 = flags;
        atexit_atonexit(&atexit_BSScript_Variable_QNoneValue_noneVar_address);
    }
    entry->unk00 = 0;
    (&entry->unk04)[0] = 0;
    entry->unk08 = 0;
    BSScript_Variable_Assign(entry, &BSScript_Variable_QNoneValue_noneVar);
    return entry;
}
}   // namespace ns_BSScript_TypeTraits_void_CreateVarFromValue

// @f4 0x1412c7e30
namespace ns_BSScript_TypeTraits_BGSInstanceNamingRules_ExtractFromVariable_BGSBGSInstanceNamingRulesBindings {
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
void* UnpackScriptForm(const void* var) {
    void* result = 0;
    bool valid = IsObjectType(var);
    if (valid) {
        void* obj = BSScript_Variable_AsObjectReference(var)->obj;
        if (obj) {
            valid = BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(0x93u, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(var)->obj;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->HandleIsType(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0x93u, handle);
            }
        }
    }
    return result;
}
}   // namespace ns_BSScript_TypeTraits_BGSInstanceNamingRules_ExtractFromVariable_BGSBGSInstanceNamingRulesBindings

// @f4 0x1412c7ef0
namespace ns_BSScript_TypeTraits_BGSInstanceNamingRules_ExtractFromVariable_BGSBGSInstanceNamingRulesBindings_2 {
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
void* UnpackScriptForm(const void* var) {
    void* result = 0;
    bool valid = IsObjectType(var);
    if (valid) {
        void* obj = BSScript_Variable_AsObjectReference(var)->obj;
        if (obj) {
            valid = BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(0x93u, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(var)->obj;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->HandleIsType(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0x93u, handle);
            }
        }
    }
    return result;
}
}   // namespace ns_BSScript_TypeTraits_BGSInstanceNamingRules_ExtractFromVariable_BGSBGSInstanceNamingRulesBindings_2

// @f4 0x1412c7fb0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_char_GetErrorMsg_BGSBGSInstanceNamingRulesBindings {
void BSFixedString_ctor_char(char**, char*);
void atexit_atonexit(char*);
void BSFixedString_operator_shl(char*, char*);
void BSFixedString_operator_assign_BSFixedString(char*, char*);
extern char atexit_BSFixedString_QEmptyString_empty[];
extern char string_2[];
extern char* BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSScript_Internal_CachedErrorMessageImpl_char_GetErrorMsg_BGSBGSInstanceNamingRulesBindings(char* arg0, char* arg1)
{
    uint32_t value1 = BSFixedString_QEmptyString_local_static_guard;
    if ((value1 & 1) == 0) {
        uint32_t value2 = value1 | 1;
        BSFixedString_QEmptyString_local_static_guard = value2;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    char* value6 = BSFixedString_QEmptyString_empty;
    char* value7 = *reinterpret_cast<char**>((arg0 + 0x10));
    if (value7 == value6) {
        char* value8 = *reinterpret_cast<char**>((arg0 + 0x8));
        BSFixedString_operator_shl((arg0 + 0x10), value8);
    }
    BSFixedString_operator_assign_BSFixedString(arg1, (arg0 + 0x10));
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_char_GetErrorMsg_BGSBGSInstanceNamingRulesBindings

// @f4 0x1412c8030
namespace ns_BSScript_TypeTraits_BGSInstanceNamingRules_GetFromStackFrame {
// BSScript_TypeTraits_BGSInstanceNamingRules_GetFromStackFrame: when a_index is within range, looks up the element and hands a_arg to it;
// otherwise returns 0.

struct ElementStore;
struct IndexedElement;

IndexedElement* BSScript_Stack_GetStackFrameVariable(ElementStore* a_store, void* a_owner, uint32_t a_index, uint32_t a_flags);
int BSScript_TypeTraits_BGSInstanceNamingRules_ExtractFromVariable_BGSBGSInstanceNamingRulesBindings_2(IndexedElement* a_element, void* a_arg);

struct IndexedOwner
{
    int BSScript_TypeTraits_BGSInstanceNamingRules_GetFromStackFrame(uint32_t a_index, uint32_t a_flags, void* a_arg);

    ElementStore* store;
    unsigned char pad08[0x30];
    uint32_t count;
};

int IndexedOwner::BSScript_TypeTraits_BGSInstanceNamingRules_GetFromStackFrame(uint32_t a_index, uint32_t a_flags, void* a_arg)
{
    if (a_index < count) {
        return BSScript_TypeTraits_BGSInstanceNamingRules_ExtractFromVariable_BGSBGSInstanceNamingRulesBindings_2(BSScript_Stack_GetStackFrameVariable(store, this, a_index, a_flags), a_arg);
    }
    return 0;
}
}   // namespace ns_BSScript_TypeTraits_BGSInstanceNamingRules_GetFromStackFrame

// @f4 0x1412c8090
namespace ns_BSScript_NativeFunction1_HasStub_BGSBGSInstanceNamingRulesBindings {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_HasStub_BGSBGSInstanceNamingRulesBindings(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_HasStub_BGSBGSInstanceNamingRulesBindings

// @f4 0x1412c80a0
namespace ns_BSScript_SelfTraits_BGSInstanceNamingRules_IsValid {
struct Self {
    void* value;
};

// src: reasoned — true when the pointer field is non-null
bool BSScript_SelfTraits_BGSInstanceNamingRules_IsValid(Self* self)
{
    return self->value != 0;
}
}   // namespace ns_BSScript_SelfTraits_BGSInstanceNamingRules_IsValid

// @f4 0x1412c80b0
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_BGSBGSInstanceNamingRulesBindings {
class BGSInstanceNamingRules;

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
const BGSInstanceNamingRules* BSScript_TypeTraits_BGSInstanceNamingRules_ExtractFromVariable_BGSBGSInstanceNamingRulesBindings_2(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction1_StubHandler_CallStub_BGSBGSInstanceNamingRulesBindings(BSScript::Variable& baseValue, BSScript::NativeFunction1<BGSInstanceNamingRules, void, const BGSInstanceNamingRules*>::Callback callback, const BGSInstanceNamingRules* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? BSScript_TypeTraits_BGSInstanceNamingRules_ExtractFromVariable_BGSBGSInstanceNamingRulesBindings_2(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page), vm) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_BGSBGSInstanceNamingRulesBindings(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<BGSInstanceNamingRules, void, const BGSInstanceNamingRules*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_BGSBGSInstanceNamingRulesBindings

// @f4 0x1412c8200
namespace ns_BSScript_TypeTraits_BGSInstanceNamingRules_TypeMatches_BGSBGSInstanceNamingRulesBindings {
extern "C" {
    int __fastcall BSScript_TypeInfo_GetRawType(void* obj);
    void** __fastcall BSScript_Variable_AsObjectReference(void* obj);
    void* __fastcall BSScript_Object_GetHandle(void* sub);
}

struct _1412c8200_Mgr {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" _1412c8200_Mgr* BSScript_Object_pHandlePolicy;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot(void* obj) {
    bool ok = (BSScript_TypeInfo_GetRawType(obj) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *BSScript_Variable_AsObjectReference(obj);
        if (sub && BSScript_Object_pHandlePolicy->Check(0x93, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSScript_TypeTraits_BGSInstanceNamingRules_TypeMatches_BGSBGSInstanceNamingRulesBindings

// @f4 0x1412c8260
namespace ns_BSScript_TypeTraits_BGSInstanceNamingRules_TypeMatches_BGSBGSInstanceNamingRulesBindings_2 {
extern "C" {
    int __fastcall BSScript_TypeInfo_GetRawType(void* obj);
    void** __fastcall BSScript_Variable_AsObjectReference(void* obj);
    void* __fastcall BSScript_Object_GetHandle(void* sub);
}

struct _1412c8260_Mgr {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" _1412c8260_Mgr* BSScript_Object_pHandlePolicy;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot(void* obj) {
    bool ok = (BSScript_TypeInfo_GetRawType(obj) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *BSScript_Variable_AsObjectReference(obj);
        if (sub && BSScript_Object_pHandlePolicy->Check(0x93, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSScript_TypeTraits_BGSInstanceNamingRules_TypeMatches_BGSBGSInstanceNamingRulesBindings_2

// @f4 0x142ad2150
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSInstanceNamingRulesBindings {
struct BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSBGSInstanceNamingRulesBindings;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSInstanceNamingRulesBindings();
int atexit_atonexit(void (*function)());

// Builds the global "ScriptObject" string and schedules its release.  src: STRING "ScriptObject"
int init_BSScript_Constants_sBaseObjectNameC_BGSBGSInstanceNamingRulesBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSBGSInstanceNamingRulesBindings, "ScriptObject");
    return atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSInstanceNamingRulesBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSInstanceNamingRulesBindings

// @f4 0x142ad2180
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSBGSInstanceNamingRulesBindings {
extern unsigned char string_2[];
extern unsigned char sEmptyStateNameC_BGSBGSInstanceNamingRulesBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSInstanceNamingRulesBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSBGSInstanceNamingRulesBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSBGSInstanceNamingRulesBindings, string_2);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSInstanceNamingRulesBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSBGSInstanceNamingRulesBindings

// @f4 0x142ad21b0
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSBGSInstanceNamingRulesBindings {
struct BSFixedString;
extern BSFixedString sSelfVarNameC_BGSBGSInstanceNamingRulesBindings;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSInstanceNamingRulesBindings();
int atexit_atonexit(void (*function)());

// Builds the global "self" string and schedules its release.  src: STRING "self"
int init_BSScript_Constants_sSelfVarNameC_BGSBGSInstanceNamingRulesBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSBGSInstanceNamingRulesBindings, "self");
    return atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSBGSInstanceNamingRulesBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSBGSInstanceNamingRulesBindings

// @f4 0x142ad21e0
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSBGSInstanceNamingRulesBindings {
struct BSFixedString;
extern BSFixedString sStateVarNameC_BGSBGSInstanceNamingRulesBindings;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_BSScript_Constants_sStateVarNameC_BGSBGSInstanceNamingRulesBindings();
int atexit_atonexit(void (*function)());

// Builds the global "::State" string and schedules its release.  src: STRING "::State"
int init_BSScript_Constants_sStateVarNameC_BGSBGSInstanceNamingRulesBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSBGSInstanceNamingRulesBindings, "::State");
    return atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSBGSInstanceNamingRulesBindings);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSBGSInstanceNamingRulesBindings

// @f4 0x142ad2210
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSInstanceNamingRulesBindings {
extern unsigned char string_2[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSBGSInstanceNamingRulesBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSInstanceNamingRulesBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSInstanceNamingRulesBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSBGSInstanceNamingRulesBindings, string_2);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSInstanceNamingRulesBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSInstanceNamingRulesBindings

// @f4 0x142bf6d50
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSInstanceNamingRulesBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSBGSInstanceNamingRulesBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSInstanceNamingRulesBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSBGSInstanceNamingRulesBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSInstanceNamingRulesBindings

// @f4 0x142bf6d60
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSInstanceNamingRulesBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSBGSInstanceNamingRulesBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSInstanceNamingRulesBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSBGSInstanceNamingRulesBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSInstanceNamingRulesBindings

// @f4 0x142bf6d70
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSBGSInstanceNamingRulesBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSBGSInstanceNamingRulesBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSInstanceNamingRulesBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSBGSInstanceNamingRulesBindings); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSBGSInstanceNamingRulesBindings

// @f4 0x142bf6d80
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSInstanceNamingRulesBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSBGSInstanceNamingRulesBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSBGSInstanceNamingRulesBindings() { BSFixedString_dtor(&sStateVarNameC_BGSBGSInstanceNamingRulesBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSInstanceNamingRulesBindings

// @f4 0x142bf6d90
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSInstanceNamingRulesBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSBGSInstanceNamingRulesBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSInstanceNamingRulesBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSBGSInstanceNamingRulesBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSInstanceNamingRulesBindings
