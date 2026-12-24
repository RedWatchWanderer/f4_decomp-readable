// Functions of game/script/bindings/BGSBGSSoundCategoryBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include <utility>
#include <intrin.h>

// @f4 0x1413b78d0
namespace ns_GameScript_mem_SoundCategory_Pause {
struct EventSource;
struct SourceScope {
    uint64_t unk00;
};
void BSSoundCategoryHandle_ctor(SourceScope* scope, EventSource* source);
void BSSoundCategoryHandle_Pause(SourceScope* scope, void* a, void* b);

struct SourceOwnerBase {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct EventSource {
    uint64_t unk00;
};

struct SourceOwner : SourceOwnerBase, EventSource {
};

// Opens a scope on owner's event source and fires it with no arguments.
void GameScript_mem_SoundCategory_Pause(void* unused1, void* unused2, SourceOwner* owner) {
    SourceScope scope;
    BSSoundCategoryHandle_ctor(&scope, owner);
    BSSoundCategoryHandle_Pause(&scope, 0, 0);
}
}   // namespace ns_GameScript_mem_SoundCategory_Pause

// @f4 0x1413b7910
namespace ns_GameScript_mem_SoundCategory_UnPause {
// Stores the pointer into the wrapper.  src: traced callee
extern "C" void* BSSoundCategoryHandle_ctor(void* pWrapper, void* pValue);

// Finishes the wrapper operation.  src: traced callee
extern "C" void BSSoundCategoryHandle_Unpause(void* pWrapper, void* pUnused, void* pFlags);

// The single-pointer wrapper built on the stack.  src: reasoned name
struct Wrapper {
    void* m_pValue;   // +0x00
};

// Builds the wrapper from the third argument and finishes it.
// src: reasoned name
//
// The unused first two parameters are what put the live argument in r8; the
// 8-byte local is then allocated in r8's home slot (`lea rcx,[rsp+0x40]`).
void GameScript_mem_SoundCategory_UnPause(void* pUnused1, void* pUnused2, void* pArgument)
{
    Wrapper kWrapper;

    BSSoundCategoryHandle_ctor(&kWrapper, pArgument ? (void*)((char*)pArgument + 0x30) : NULL);
    BSSoundCategoryHandle_Unpause(&kWrapper, NULL, NULL);
}
}   // namespace ns_GameScript_mem_SoundCategory_UnPause

// @f4 0x1413b7950
namespace ns_GameScript_mem_SoundCategory_Mute {
// Stores the pointer into the wrapper.  src: traced callee
extern "C" void* BSSoundCategoryHandle_ctor(void* pWrapper, void* pValue);

// Finishes the wrapper operation.  src: traced callee (sibling of
// BSSoundCategoryHandle_Unpause)
extern "C" void BSSoundCategoryHandle_Mute(void* pWrapper, void* pUnused, void* pFlags);

// The single-pointer wrapper built on the stack.  src: reasoned name
struct Wrapper {
    void* m_pValue;   // +0x00
};

// Builds the wrapper from the third argument and finishes it.
// src: reasoned name (sibling of 0x1413b7910; differs only in the finisher)
void GameScript_mem_SoundCategory_Mute(void* pUnused1, void* pUnused2, void* pArgument)
{
    Wrapper kWrapper;

    BSSoundCategoryHandle_ctor(&kWrapper, pArgument ? (void*)((char*)pArgument + 0x30) : NULL);
    BSSoundCategoryHandle_Mute(&kWrapper, NULL, NULL);
}
}   // namespace ns_GameScript_mem_SoundCategory_Mute

// @f4 0x1413b7990
namespace ns_GameScript_mem_SoundCategory_UnMute {
// Stores the object pointer in the holder.  src: reasoned name
extern "C" void* BSSoundCategoryHandle_ctor(void* aHolder, void* aObject);

// Applies the holder's state to its object.  src: reasoned name
extern "C" void BSSoundCategoryHandle_Unmute(void* aHolder, unsigned char aFlag, unsigned short aMode);

// The temporary holder.  src: reasoned name
struct Holder
{
    void* m_pObject;  // 0x00
};

// Builds a temporary reference to the owner's sub-object.
// src: reasoned name
void GameScript_mem_SoundCategory_UnMute(void* a1, void* a2, void* a3)
{
    Holder holder;
    BSSoundCategoryHandle_ctor(&holder, a3 != NULL ? (char*)a3 + 0x30 : NULL);
    BSSoundCategoryHandle_Unmute(&holder, 0, 0);
}
}   // namespace ns_GameScript_mem_SoundCategory_UnMute

// @f4 0x1413b79d0
namespace ns_GameScript_mem_SoundCategory_SetVolume {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void BSSoundCategoryHandle_ctor(void*, void*, Object*);
void BSSoundCategoryHandle_SetVolume(void*, float);

void GameScript_mem_SoundCategory_SetVolume(void* apArg1, void* apArg2, Object* apArg3, float apArg4)
{
    __int64 tmp;
    void* value;
    if (apArg3 != 0)
    {
        value = &apArg3->m30;
    }
    else
    {
        value = 0;
    }
    BSSoundCategoryHandle_ctor(&tmp, value, apArg3);
    BSSoundCategoryHandle_SetVolume(&tmp, apArg4);
}
}   // namespace ns_GameScript_mem_SoundCategory_SetVolume

// @f4 0x1413b7a10
namespace ns_GameScript_mem_SoundCategory_SetFrequency {
// Interface part of the holder, at offset 0x30.
struct Target {
    void* vtbl;
};

struct Holder {
    char pad00[0x30];
    Target target;
};

// Small handle built on the stack around a target.
struct TargetHandle {
    void* ref;

    void BSSoundCategoryHandle_ctor(Target* target);
    void BSSoundCategoryHandle_SetFrequency(float value);
};

// Wraps the holder's target in a handle (none for a null holder) and passes the value to it.
// src: reasoned (FUN_ placeholder until the owning class is known)
void GameScript_mem_SoundCategory_SetFrequency(void* unused0, void* unused1, Holder* holder, float value)
{
    TargetHandle handle;
    handle.BSSoundCategoryHandle_ctor(holder ? &holder->target : 0);
    handle.BSSoundCategoryHandle_SetFrequency(value);
}
}   // namespace ns_GameScript_mem_SoundCategory_SetFrequency

// @f4 0x1413b7a50
namespace ns_GameScript_BindBGSSoundCategoryTypeToScript {
// src: STRING "SoundCategory" (the script object type name it passes); reasoned name. It forwards the type id 0x86 and
// that name to virtual slot 7 of the object held at offset 0 (a script type registration shape).
void GameScript_BindBGSSoundCategoryTypeToScript(void** owner)
{
    void* vm = *owner;
    typedef void (*Fn)(void*, uint32_t, const char*);
    (*reinterpret_cast<Fn**>(vm))[7](vm, 0x86, "SoundCategory");
}
}   // namespace ns_GameScript_BindBGSSoundCategoryTypeToScript

// @f4 0x1413b7e70
namespace ns_BSScript_NativeFunction0_BGSSoundCategory_void_ctor {
extern __declspec(thread) unsigned int etMemContextS_2;
void BSScript_NF_util_NativeFunctionBase_ctor_char_char_bool_u_int(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction0_BGSSoundCategory_void_vftable[];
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

NativeFunction* BSScript_NativeFunction0_BGSSoundCategory_void_ctor(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	BSScript_NF_util_NativeFunctionBase_ctor_char_char_bool_u_int(apThis, apName, apObject, false, 0);
	apThis->pCallback = apCallback;
	apThis->vptr = BSScript_NativeFunction0_BGSSoundCategory_void_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction0_BGSSoundCategory_void_ctor

// @f4 0x1413b7ef0
namespace ns_BSScript_NativeFunction1_BGSSoundCategory_void_float_ctor {
extern __declspec(thread) unsigned int etMemContextS_2;
void BSScript_NF_util_NativeFunctionBase_ctor_char_char_bool_u_int(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction1_BGSSoundCategory_void_float_vftable[];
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

NativeFunction* BSScript_NativeFunction1_BGSSoundCategory_void_float_ctor(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	BSScript_NF_util_NativeFunctionBase_ctor_char_char_bool_u_int(apThis, apName, apObject, false, 1);
	apThis->pCallback = apCallback;
	apThis->vptr = BSScript_NativeFunction1_BGSSoundCategory_void_float_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(4);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction1_BGSSoundCategory_void_float_ctor

// @f4 0x1413b7fb0
namespace ns_BSScript_NativeFunction0_BGSSoundCategory_void_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_BGSSoundCategory_void_scalar_deleting_dtor(void* apArg1, int apArg2)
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
}   // namespace ns_BSScript_NativeFunction0_BGSSoundCategory_void_scalar_deleting_dtor

// @f4 0x1413b8010
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_BGSBGSSoundCategoryBindings {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_dtor_BGSBGSSoundCategoryBindings(void* apArg1, int apArg2)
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
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_BGSBGSSoundCategoryBindings

// @f4 0x1413b8070
namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_BGSBGSSoundCategoryBindings {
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
extern "C" void* BSScript_TypeTraits_BGSSoundCategory_ExtractFromVariable(void* stack, void* vm);
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction)(void* vm, uint32_t stackID, void* argument);

// src: reasoned name (unpacks one argument, calls the static native function pointer, then resets the result to none)
bool CallNativeFunction(void* stack, NativeFunction function, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    bool succeeded = true;
    void* argument = BSScript_TypeTraits_BGSSoundCategory_ExtractFromVariable(stack, vm);
    if (argument)
        function(vm, stackID, argument);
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
}   // namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_BGSBGSSoundCategoryBindings

// @f4 0x1413b8150
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_BGSBGSSoundCategoryBindings {
struct BSScriptValue;

extern "C" void BSScript_Variable_Assign(BSScriptValue* self, const BSScriptValue* other);
extern "C" void BSScript_Variable_Cleanup(BSScriptValue* self);

// A 16-byte script value: the first word is the tagged representation (a small
// immediate value or a tagged pointer) and the second the payload that the tag
// describes.  The destructor and the assignment are the engine's own routines.
// src: reasoned name (tagged script value, tagged-immediate shape in the code)
struct BSScriptValue {
    union {
        uint64_t representation;
        uint32_t type;
    };
    void* payload;

    BSScriptValue() {
        representation = 0;
        type = 0;
        payload = 0;
    }

    BSScriptValue& operator=(const BSScriptValue& other) {
        BSScript_Variable_Assign(this, &other);
        return *this;
    }

    void swap(BSScriptValue& other) {
        uint64_t tag = representation;
        uint64_t otherTag = other.representation;
        other.representation = tag;
        void* otherData = other.payload;
        representation = otherTag;
        void* data = payload;
        payload = otherData;
        other.payload = data;
    }

    ~BSScriptValue() { BSScript_Variable_Cleanup(this); }
};

extern "C" void* BSScript_TypeTraits_BGSSoundCategory_ExtractFromVariable(void* a1, void* a4, float value);
extern "C" void atexit_atonexit(void* registration);

extern "C" BSScriptValue BSScript_Variable_QNoneValue_noneVar;
extern "C" uint32_t BSScript_Variable_QNoneValue_local_static_guard;
extern "C" uint8_t atexit_BSScript_Variable_QNoneValue_noneVar_address;

typedef void (*VisitFunc)(void* context, int mode, void* hit, float value);

// Looks the hit up, reports it through the visitor and hands the caller a copy
// of the cached script value.
extern "C" bool BSScript_NativeFunction1_StubHandler_CallStub_BGSBGSSoundCategoryBindings(void* a1, VisitFunc visit, float value, void* a4, int mode,
                              BSScriptValue* out) {
    bool ok = true;
    void* hit = BSScript_TypeTraits_BGSSoundCategory_ExtractFromVariable(a1, a4, value);
    if (hit)
        visit(a4, mode, hit, value);
    else
        ok = false;

    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        new (static_cast<void*>(&BSScript_Variable_QNoneValue_noneVar)) BSScriptValue();
        atexit_atonexit(&atexit_BSScript_Variable_QNoneValue_noneVar_address);
    }

    BSScriptValue temp;
    temp = BSScript_Variable_QNoneValue_noneVar;
    temp.swap(*out);
    return ok;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_BGSBGSSoundCategoryBindings

// @f4 0x1413b8230
namespace ns_BSScript_TypeTraits_BGSSoundCategory_ExtractFromVariable {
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
void* BSScript_TypeTraits_BGSSoundCategory_ExtractFromVariable(const void* var) {
    void* result = 0;
    bool valid = IsObjectType(var);
    if (valid) {
        void* obj = BSScript_Variable_AsObjectReference(var)->obj;
        if (obj) {
            valid = BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(0x86u, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(var)->obj;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->HandleIsType(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0x86u, handle);
            }
        }
    }
    return result;
}
}   // namespace ns_BSScript_TypeTraits_BGSSoundCategory_ExtractFromVariable

// @f4 0x1413b82f0
namespace ns_BSScript_NativeFunction0_BGSSoundCategory_void_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_BGSSoundCategory_void_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction0_BGSSoundCategory_void_HasStub

// @f4 0x1413b8300
namespace ns_BSScript_NativeFunction1_BGSSoundCategory_void_float_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_BGSSoundCategory_void_float_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_BGSSoundCategory_void_float_HasStub

// @f4 0x1413b8310
namespace ns_BSScript_SelfTraits_BGSSoundCategory_IsValid {
class NiObject {
public:
    bool BSScript_SelfTraits_BGSSoundCategory_IsValid();

    void* vtable;
};

bool NiObject::BSScript_SelfTraits_BGSSoundCategory_IsValid()
{
    return vtable != 0;
}
}   // namespace ns_BSScript_SelfTraits_BGSSoundCategory_IsValid

// @f4 0x1413b8320
namespace ns_BSScript_NativeFunction0_BGSSoundCategory_void_MarshallAndDispatch {
class BGSSoundCategory;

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
bool BSScript_NativeFunction0_StubHandler_CallStub_BGSBGSSoundCategoryBindings(BSScript::Variable& baseValue, BSScript::NativeFunction0<BGSSoundCategory, void>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    return BSScript_NativeFunction0_StubHandler_CallStub_BGSBGSSoundCategoryBindings(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<BGSSoundCategory, void>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_BGSSoundCategory_void_MarshallAndDispatch

// @f4 0x1413b8380
namespace ns_BSScript_NativeFunction1_BGSSoundCategory_void_float_MarshallAndDispatch {
class BGSSoundCategory;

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

bool BSScript_NativeFunction1_StubHandler_CallStub_BGSBGSSoundCategoryBindings(BSScript::Variable& baseValue, BSScript::NativeFunction1<BGSSoundCategory, void, float>::Callback callback, float arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the arguments from the caller's stack frame and calls the native function with them.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? UnpackFloat(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page)) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_BGSBGSSoundCategoryBindings(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<BGSSoundCategory, void, float>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_BGSSoundCategory_void_float_MarshallAndDispatch

// @f4 0x1413b8420
namespace ns_BSScript_TypeTraits_BGSSoundCategory_TypeMatches {
extern "C" {
    int __fastcall BSScript_TypeInfo_GetRawType(void* obj);
    void** __fastcall BSScript_Variable_AsObjectReference(void* obj);
    void* __fastcall BSScript_Object_GetHandle(void* sub);
}

struct _1413b8420_Mgr {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" _1413b8420_Mgr* BSScript_Object_pHandlePolicy;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot(void* obj) {
    bool ok = (BSScript_TypeInfo_GetRawType(obj) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *BSScript_Variable_AsObjectReference(obj);
        if (sub && BSScript_Object_pHandlePolicy->Check(0x86, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSScript_TypeTraits_BGSSoundCategory_TypeMatches

// @f4 0x142ad8070
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSSoundCategoryBindings {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSBGSSoundCategoryBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSSoundCategoryBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSBGSSoundCategoryBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSBGSSoundCategoryBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSSoundCategoryBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSSoundCategoryBindings

// @f4 0x142ad80a0
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSBGSSoundCategoryBindings {
extern unsigned char string_2[];
extern unsigned char sEmptyStateNameC_BGSBGSSoundCategoryBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSSoundCategoryBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSBGSSoundCategoryBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSBGSSoundCategoryBindings, string_2);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSSoundCategoryBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSBGSSoundCategoryBindings

// @f4 0x142ad80d0
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSBGSSoundCategoryBindings {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSBGSSoundCategoryBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSSoundCategoryBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSBGSSoundCategoryBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSBGSSoundCategoryBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSBGSSoundCategoryBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSBGSSoundCategoryBindings

// @f4 0x142ad8100
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSBGSSoundCategoryBindings {
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSBGSSoundCategoryBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sStateVarNameC_BGSBGSSoundCategoryBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSBGSSoundCategoryBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSBGSSoundCategoryBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSBGSSoundCategoryBindings);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSBGSSoundCategoryBindings

// @f4 0x142ad8130
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSSoundCategoryBindings {
extern unsigned char string_2[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSBGSSoundCategoryBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSSoundCategoryBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSSoundCategoryBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSBGSSoundCategoryBindings, string_2);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSSoundCategoryBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSSoundCategoryBindings

// @f4 0x142bf90e0
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSSoundCategoryBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSBGSSoundCategoryBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSSoundCategoryBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSBGSSoundCategoryBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSSoundCategoryBindings

// @f4 0x142bf90f0
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSSoundCategoryBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSBGSSoundCategoryBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSSoundCategoryBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSBGSSoundCategoryBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSSoundCategoryBindings

// @f4 0x142bf9100
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSBGSSoundCategoryBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSBGSSoundCategoryBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSSoundCategoryBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSBGSSoundCategoryBindings); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSBGSSoundCategoryBindings

// @f4 0x142bf9110
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSSoundCategoryBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSBGSSoundCategoryBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSBGSSoundCategoryBindings() { BSFixedString_dtor(&sStateVarNameC_BGSBGSSoundCategoryBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSSoundCategoryBindings

// @f4 0x142bf9120
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSSoundCategoryBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSBGSSoundCategoryBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSSoundCategoryBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSBGSSoundCategoryBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSSoundCategoryBindings
