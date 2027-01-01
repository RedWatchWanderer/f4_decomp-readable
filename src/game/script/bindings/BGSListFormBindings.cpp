// Functions of game/script/bindings/BGSListFormBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <stddef.h>
#include <intrin.h>
#include <utility>
#include "shared/PapyrusVariable.h"
#include "TESForm.h"
#include "types/BGSListForm.h"
#include "BSScript_IVirtualMachine.h"
#include "enums/BSScript_TypeInfo_RawType.h"

// @f4 0x1413d35c0  game/script/bindings/BGSListFormBindings.cpp:22
// src: STRING "FormList" (the script object type name it passes); reasoned name. It forwards the type id 0x5E and
// that name to virtual slot 7 of the object held at offset 0 (a script type registration shape).
void GameScript_BindListFormTypeToScript(void** owner)
{
    void* vm = *owner;
    reinterpret_cast<BSScript::IVirtualMachine*>(vm)->RegisterObjectType(0x5E, "FormList");
}

// @f4 0x1413d35e0  game/script/bindings/BGSListFormBindings.cpp:34
namespace ns_GameScript_mem_FormList_Find {
uint32_t GameScript_LogFormError_TESForm(char*, const char*, char*, uint32_t, uint32_t);
uint32_t BGSListForm_GetItemIndex(char*, char*);

// src: PDB 1.10.155 (name); a short helper written out from its behaviour.
uint32_t GameScript_mem_FormList_Find(char* apVM, uint32_t auiStackID, char* apSelf, char* arg1)
{
    if (arg1 != 0) {
        return BGSListForm_GetItemIndex(apSelf, arg1);
    }
    uint32_t result1 = GameScript_LogFormError_TESForm(apSelf, "Cannot find a None form", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    uint32_t value2 = result1 | 0xffffffff;
    return value2;
}
}   // namespace ns_GameScript_mem_FormList_Find

// @f4 0x1413d3630  game/script/bindings/BGSListFormBindings.cpp:47
namespace ns_GameScript_mem_FormList_GetSize {
int BGSListForm_QSizeOfArray(void* node);

struct BSTArray_unsigned_int {
    uint64_t pBuffer;
    uint64_t unk08;
    int iSize;
};

struct Node {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t ArrayOfForms_pBuffer;
    uint64_t unk28;
    uint64_t unk30;
    BSTArray_unsigned_int* pScriptAddedTempFormA;
};

int GameScript_mem_FormList_GetSize(Node* apVM, Node* auiStackID, Node* apSelf)
{
    int extra;
    if (apSelf->pScriptAddedTempFormA != 0)
        extra = apSelf->pScriptAddedTempFormA->iSize;
    else
        extra = 0;
    return BGSListForm_QSizeOfArray(apSelf) + extra;
}
}   // namespace ns_GameScript_mem_FormList_GetSize

// @f4 0x1413d3670  game/script/bindings/BGSListFormBindings.cpp:58
namespace ns_GameScript_BindListFormToScript {
class BGSListForm;
struct NativeFunctionBase;
struct NativeDispatch;
extern const NativeDispatch BSScript_NativeFunction0_BGSListForm_unsigned_int_vftable, BSScript_NativeFunction0_BGSListForm_void_vftable;
extern void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(NativeFunctionBase*, const char*, const char*, bool, unsigned) throw();
struct PapyrusVM;
struct VMDispatch {
    void (*precedingMethods[27])();
    void (*BindNativeMethod)(PapyrusVM*, NativeFunctionBase*);
};
struct PapyrusVM {
    const VMDispatch* methods;
};

struct ParameterType {
    union TypeData {
        uintptr_t value;
        unsigned rawType;
    } data;

    ParameterType& operator=(const ParameterType& other) {
        data = other.data;
        return *this;
    }
    ParameterType() {}
    ParameterType(unsigned type) {
        data.value = 0;
        data.rawType = type;
    }
};
struct NativeParameter {
    const char* name;
    ParameterType type;
};

struct ParameterList {
    NativeParameter* entries;
    unsigned short parameterCount;
    unsigned short totalCount;
};

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern __declspec(thread) int etMemContextS;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*) throw();
extern void* MemoryManager_Allocate(MemoryManager*, size_t, size_t, bool) throw();

template <class T> struct ScriptType;
template <> struct ScriptType<void> { enum { id = 0 }; };
template <> struct ScriptType<unsigned> { enum { id = 3 }; };
template <> struct ScriptType<bool> { enum { id = 5 }; };

enum MemoryCategory { ScriptTypes = 18, NativeRegistration = 23 };

class MemoryContext {
    int previous;
public:
    MemoryContext(int category) : previous(etMemContextS) {
        etMemContextS = category;
    }
    void restore() const { etMemContextS = previous; }
};

struct NativeFunctionBase {
    const NativeDispatch* dispatch;
    unsigned uiRefCount;
    const char* sName;
    const char* sObjName;
    const char* sStateName;
    ParameterType kRetType;
    ParameterList kDescTable;
    bool bStatic;
    unsigned char executionFlags[2];
    unsigned uiUserFlags;
    const char* sDocString;
    static void* operator new(size_t size) throw() {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void*);
    NativeFunctionBase(const char* name, const char* object, bool isStatic, unsigned arity) throw() {
        BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(this, name, object, isStatic, arity);
    }
};
namespace BSScript {
template <class Base, class Result>
class NativeFunction0 : public NativeFunctionBase {
    typedef Result (*Callback)(PapyrusVM*, unsigned, Base*);
    Callback callback;
public:
    NativeFunction0(const char* name, const char* object, Callback cb, const NativeDispatch& table) throw()
        : NativeFunctionBase(name, object, false, 0) {
        dispatch = &table;
        callback = cb;
        MemoryContext context(ScriptTypes);
        kRetType = ParameterType(ScriptType<Result>::id);
        context.restore();
    }
};
}

class TESForm;
extern void GameScript_BindListFormToScript_mem_FormList_AddForm_FormList_AddForm(PapyrusVM*, unsigned, BGSListForm*, TESForm*);
extern NativeFunctionBase* BSScript_NativeFunction1_BGSListForm_void_TESForm_ctor(void*, const char*, const char*, void (*)(PapyrusVM*, unsigned, BGSListForm*, TESForm*), PapyrusVM**) throw();
extern int GameScript_mem_FormList_Find(PapyrusVM*, unsigned, BGSListForm*, TESForm*);
extern NativeFunctionBase* BSScript_NativeFunction1_BGSListForm_int_TESForm_ctor(void*, const char*, const char*, int (*)(PapyrusVM*, unsigned, BGSListForm*, TESForm*), PapyrusVM**) throw();
extern TESForm* GameScript_BindListFormToScript_mem_FormList_GetAt_FormList_GetAt(PapyrusVM*, unsigned, BGSListForm*, unsigned);
extern NativeFunctionBase* BSScript_NativeFunction1_BGSListForm_TESForm_unsigned_int_ctor(void*, const char*, const char*, TESForm* (*)(PapyrusVM*, unsigned, BGSListForm*, unsigned), PapyrusVM**) throw();
extern unsigned GameScript_mem_FormList_GetSize(PapyrusVM*, unsigned, BGSListForm*);
extern bool GameScript_BindListFormToScript_mem_FormList_HasForm_FormList_HasForm(PapyrusVM*, unsigned, BGSListForm*, TESForm*);
extern NativeFunctionBase* BSScript_NativeFunction1_BGSListForm_bool_TESForm_ctor(void*, const char*, const char*, bool (*)(PapyrusVM*, unsigned, BGSListForm*, TESForm*), PapyrusVM**) throw();
extern void GameScript_BindListFormToScript_mem_FormList_RemoveAddedForm_FormList_RemoveAddedForm(PapyrusVM*, unsigned, BGSListForm*, TESForm*);
extern void GameScript_BindListFormToScript_mem_FormList_Revert_FormList_Revert(PapyrusVM*, unsigned, BGSListForm*);

void GameScript_BindListFormToScript(PapyrusVM** apVM) {
    typedef BSScript::NativeFunction0<BGSListForm, void> Command;
    typedef BSScript::NativeFunction0<BGSListForm, unsigned> SizeGetter;
    const char* object = "FormList";
    MemoryContext registration(NativeRegistration);
    {
        void* storage = NativeFunctionBase::operator new(sizeof(Command));
        NativeFunctionBase* method = storage ? BSScript_NativeFunction1_BGSListForm_void_TESForm_ctor(storage, "AddForm", object, GameScript_BindListFormToScript_mem_FormList_AddForm_FormList_AddForm, apVM) : 0;
        (*apVM)->methods->BindNativeMethod(*apVM, method);
    }
    {
        void* storage = NativeFunctionBase::operator new(sizeof(Command));
        NativeFunctionBase* method = storage ? BSScript_NativeFunction1_BGSListForm_int_TESForm_ctor(storage, "Find", object, GameScript_mem_FormList_Find, apVM) : 0;
        (*apVM)->methods->BindNativeMethod(*apVM, method);
    }
    {
        void* storage = NativeFunctionBase::operator new(sizeof(Command));
        NativeFunctionBase* method = storage ? BSScript_NativeFunction1_BGSListForm_TESForm_unsigned_int_ctor(storage, "GetAt", object, GameScript_BindListFormToScript_mem_FormList_GetAt_FormList_GetAt, apVM) : 0;
        (*apVM)->methods->BindNativeMethod(*apVM, method);
    }
    (*apVM)->methods->BindNativeMethod(*apVM, new SizeGetter("GetSize", object, GameScript_mem_FormList_GetSize, BSScript_NativeFunction0_BGSListForm_unsigned_int_vftable));
    {
        void* storage = NativeFunctionBase::operator new(sizeof(Command));
        NativeFunctionBase* method = storage ? BSScript_NativeFunction1_BGSListForm_bool_TESForm_ctor(storage, "HasForm", object, GameScript_BindListFormToScript_mem_FormList_HasForm_FormList_HasForm, apVM) : 0;
        (*apVM)->methods->BindNativeMethod(*apVM, method);
    }
    {
        void* storage = NativeFunctionBase::operator new(sizeof(Command));
        NativeFunctionBase* method = storage ? BSScript_NativeFunction1_BGSListForm_void_TESForm_ctor(storage, "RemoveAddedForm", object, GameScript_BindListFormToScript_mem_FormList_RemoveAddedForm_FormList_RemoveAddedForm, apVM) : 0;
        (*apVM)->methods->BindNativeMethod(*apVM, method);
    }
    (*apVM)->methods->BindNativeMethod(*apVM, new Command("Revert", object, GameScript_BindListFormToScript_mem_FormList_Revert_FormList_Revert, BSScript_NativeFunction0_BGSListForm_void_vftable));
    registration.restore();
}
}   // namespace ns_GameScript_BindListFormToScript

// @f4 0x1413d3a20  game/script/bindings/BGSListFormBindings.cpp:60
#pragma push_macro("F4_BGS_LIST_FORM_DECL")
namespace ns_GameScript_BindListFormToScript_mem_FormList_AddForm_FormList_AddForm {
#ifndef F4_BGS_LIST_FORM_DECL
#define F4_BGS_LIST_FORM_DECL
#endif

void GameScript_BindListFormToScript_mem_FormList_AddForm_FormList_AddForm(void*, void*, BGSListForm* apSelf, TESForm* arg1)
{
    apSelf->AddScriptAddedForm(arg1);
}
}   // namespace ns_GameScript_BindListFormToScript_mem_FormList_AddForm_FormList_AddForm
#pragma pop_macro("F4_BGS_LIST_FORM_DECL")

// @f4 0x1413d3a40  game/script/bindings/BGSListFormBindings.cpp:62
#pragma push_macro("F4_BGS_LIST_FORM_DECL")
namespace ns_GameScript_BindListFormToScript_mem_FormList_GetAt_FormList_GetAt {
#ifndef F4_BGS_LIST_FORM_DECL
#define F4_BGS_LIST_FORM_DECL
#endif

TESForm* GameScript_BindListFormToScript_mem_FormList_GetAt_FormList_GetAt(void*, void*, BGSListForm* apSelf, unsigned arg1)
{
    return apSelf->GetItemAtIndex(arg1);
}
}   // namespace ns_GameScript_BindListFormToScript_mem_FormList_GetAt_FormList_GetAt
#pragma pop_macro("F4_BGS_LIST_FORM_DECL")

// @f4 0x1413d3a60  game/script/bindings/BGSListFormBindings.cpp:64
namespace ns_GameScript_BindListFormToScript_mem_FormList_HasForm_FormList_HasForm {
class BGSListForm;
class TESForm;
int BGSListForm_GetItemIndex(void* c, void* d);

bool GameScript_BindListFormToScript_mem_FormList_HasForm_FormList_HasForm(void* a, void* b, BGSListForm* apSelf, TESForm* arg1)
{
    return BGSListForm_GetItemIndex(apSelf, arg1) >= 0;
}
}   // namespace ns_GameScript_BindListFormToScript_mem_FormList_HasForm_FormList_HasForm

// @f4 0x1413d3a80  game/script/bindings/BGSListFormBindings.cpp:65
#pragma push_macro("F4_BGS_LIST_FORM_DECL")
namespace ns_GameScript_BindListFormToScript_mem_FormList_RemoveAddedForm_FormList_RemoveAddedForm {
#ifndef F4_BGS_LIST_FORM_DECL
#define F4_BGS_LIST_FORM_DECL
#endif

void GameScript_BindListFormToScript_mem_FormList_RemoveAddedForm_FormList_RemoveAddedForm(void*, void*, BGSListForm* apSelf, TESForm* arg1)
{
    apSelf->RemoveScriptAddedForm(arg1);
}
}   // namespace ns_GameScript_BindListFormToScript_mem_FormList_RemoveAddedForm_FormList_RemoveAddedForm
#pragma pop_macro("F4_BGS_LIST_FORM_DECL")

// @f4 0x1413d3aa0  game/script/bindings/BGSListFormBindings.cpp:66
namespace ns_GameScript_BindListFormToScript_mem_FormList_Revert_FormList_Revert {
class BGSListForm;
// Same code as 0x14088d7f0 (matched). Original: GameScript::BindListFormToScript::mem_FormList_Revert::FormList_Revert

void BGSListForm_RemoveAllScriptAddedForms(void*, void*, void*);

void GameScript_BindListFormToScript_mem_FormList_Revert_FormList_Revert(void* apArg1, void* apArg2, BGSListForm* apSelf)
{
    BGSListForm_RemoveAllScriptAddedForms(apSelf, apArg2, apSelf);
}
}   // namespace ns_GameScript_BindListFormToScript_mem_FormList_Revert_FormList_Revert

// @f4 0x1413d3ce0  bsscript/bsscripttypetraitsobject.inl:21
namespace ns_BSScript_Internal_BindCObject_TESForm_BGSListFormBindings {
class ObjectTypeInfo
{
public:
    virtual ~ObjectTypeInfo();

    long uiRefCount;
    const char* sName;
};

class Object
{
public:
    uint64_t unk00;
    ObjectTypeInfo* pType;
};

struct BSTSmartPointer_BSScript_Object
{
    Object* pPtr;
};

class IObjectHandlePolicy
{
public:
    virtual ~IObjectHandlePolicy();
    virtual bool HandleIsType(uint32_t typeID, uint64_t handle);
    virtual void GetHandleType();
    virtual void IsHandleLoaded();
    virtual void IsHandleObjectAvailable();
    virtual void ShouldAttemptToCleanHandle();
    virtual uint64_t EmptyHandle();
    virtual uint64_t GetHandleForObject(uint32_t typeID, const void* object);
};

class BindPolicy
{
public:
    void BSScript_ObjectBindPolicy_BindObject(BSTSmartPointer_BSScript_Object& object, uint64_t handle);
};

class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual bool GetTypeIDForScriptObject(const char* const& name, uint32_t& typeID);
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void Unk16();
    virtual void Unk17();
    virtual void CreateStruct();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void BindNativeMethod();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void Unk25();
    virtual void Unk26();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual void Unk33();
    virtual void Unk34();
    virtual BindPolicy* GetObjectBindPolicy();
};

struct TypeInfoPtr
{
    ObjectTypeInfo* object;

    void Release()
    {
        ObjectTypeInfo* current = object;
        if (current && _InterlockedDecrement(&current->uiRefCount) == 0)
            delete current;
    }
};

// Binds the script object to the handle of the given game object when the handle has the script's type.
void BSScript_Internal_BindCObject_TESForm_BGSListFormBindings(BSTSmartPointer_BSScript_Object& object, const void* akCObj, IObjectHandlePolicy* akHandlePolicy, IVirtualMachine* arVM)
{
    uint32_t typeID = 0;
    TypeInfoPtr type;
    type.object = 0;
    if (object.pPtr->pType) {
        type.object = object.pPtr->pType;
        _InterlockedIncrement(&type.object->uiRefCount);
    }
    if (arVM->GetTypeIDForScriptObject(type.object->sName, typeID)) {
        uint64_t handle = akHandlePolicy->GetHandleForObject(0, akCObj);
        if (akHandlePolicy->HandleIsType(typeID, handle) || handle == akHandlePolicy->EmptyHandle())
            arVM->GetObjectBindPolicy()->BSScript_ObjectBindPolicy_BindObject(object, handle);
    }
    type.Release();
}
}   // namespace ns_BSScript_Internal_BindCObject_TESForm_BGSListFormBindings

// @f4 0x1413d3db0  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction0_BGSListForm_unsigned_int_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction0_BGSListForm_unsigned_int_vftable[];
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

NativeFunction* BSScript_NativeFunction0_BGSListForm_unsigned_int_ctor(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub,
    const BSTSmartPointer<BSScript::IVirtualMachine,BSTSmartPointerIntrusiveRefCount>& apVM)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, false, 0);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction0_BGSListForm_unsigned_int_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kRetType = TypeInfo(3);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction0_BGSListForm_unsigned_int_ctor

// @f4 0x1413d3e30  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction0_BGSListForm_void_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction0_BGSListForm_void_vftable[];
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

NativeFunction* BSScript_NativeFunction0_BGSListForm_void_ctor(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub,
    const BSTSmartPointer<BSScript::IVirtualMachine,BSTSmartPointerIntrusiveRefCount>& apVM)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, false, 0);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction0_BGSListForm_void_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kRetType = TypeInfo(0);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction0_BGSListForm_void_ctor

// @f4 0x1413d4320
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_BGSListForm_unsigned_int_scalar_deleting_dtor(void* apArg1, int apArg2)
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

// @f4 0x1413d4380
namespace ns_BSScript_NativeFunction0_BGSListForm_void_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_BGSListForm_void_scalar_deleting_dtor(void* apArg1, int apArg2)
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
}   // namespace ns_BSScript_NativeFunction0_BGSListForm_void_scalar_deleting_dtor

// @f4 0x1413d43e0
namespace ns_BSScript_NativeFunction1_BGSListForm_int_TESForm_scalar_deleting_dtor {
struct MemoryManager;
struct ScriptObject;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSScript_NF_util_NativeFunctionBase_dtor(ScriptObject* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline void FreeScriptObject(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

ScriptObject* BSScript_NativeFunction1_BGSListForm_int_TESForm_scalar_deleting_dtor(ScriptObject* object, uint32_t flags)
{
    BSScript_NF_util_NativeFunctionBase_dtor(object);
    if (flags & 1)
        FreeScriptObject(object);
    return object;
}
}   // namespace ns_BSScript_NativeFunction1_BGSListForm_int_TESForm_scalar_deleting_dtor

// @f4 0x1413d4440
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_BGSListForm_TESForm {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_dtor_BGSListForm_TESForm(void* apArg1, int apArg2)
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
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_BGSListForm_TESForm

// @f4 0x1413d44a0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_BGSListForm_void_TESForm_scalar_deleting_dtor(void* apArg1, int apArg2)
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

// @f4 0x1413d4500
namespace ns_BSScript_NativeFunction1_BGSListForm_bool_TESForm_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_BGSListForm_bool_TESForm_scalar_deleting_dtor(void* apArg1, int apArg2)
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
}   // namespace ns_BSScript_NativeFunction1_BGSListForm_bool_TESForm_scalar_deleting_dtor

// @f4 0x1413d4780  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_BGSListForm_0_BGSListFormBindings_2 {
extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern PapyrusVariable BSScript_Variable_QNoneValue_noneVar;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();
extern "C" int atexit_atonexit(void (*func)());
extern "C" void* BSScript_TypeTraits_BGSListForm_ExtractFromVariable(void* stack, void* vm);
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction)(void* vm, uint32_t stackID, void* argument);

// src: reasoned name (unpacks one argument, calls the static native function pointer, then resets the result to none)
bool CallNativeFunction(void* arSelf, NativeFunction apStub, void* apVM, uint32_t auiStackID, PapyrusVariable* arRetValue)
{
    bool succeeded = true;
    void* self = BSScript_TypeTraits_BGSListForm_ExtractFromVariable(arSelf, apVM);
    if (self)
        apStub(apVM, auiStackID, self);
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
}   // namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_BGSListForm_0_BGSListFormBindings_2

// @f4 0x1413d4860  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_BGSListForm_TESForm_0_BGSListFormBindings_2 {
extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern PapyrusVariable BSScript_Variable_QNoneValue_noneVar;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();
extern "C" int atexit_atonexit(void (*func)());
extern "C" void* BSScript_TypeTraits_BGSListForm_ExtractFromVariable(void* stack, void* vm);
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction)(void* vm, uint32_t stackID, void* argument, void* object);

// src: reasoned name (unpacks one argument, calls the native function pointer, then resets the result to none)
bool CallNativeFunction(void* arSelf, NativeFunction apStub, void* p1, void* apVM, uint32_t auiStackID, PapyrusVariable* arRetValue)
{
    bool succeeded = true;
    void* self = BSScript_TypeTraits_BGSListForm_ExtractFromVariable(arSelf, apVM);
    if (self)
        apStub(apVM, auiStackID, self, p1);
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
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_BGSListForm_TESForm_0_BGSListFormBindings_2

// @f4 0x1413d4940  bsscript/bsscriptnativefunctionimpl.inl:83
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_BGSListForm_bool_TESForm {
// The object the native function is bound to.
struct Self;
// The native function's one argument; only passed on by reference here.
struct Param;
// The virtual machine as the native stubs see it; only passed on here.
struct IVirtualMachine;
struct VirtualMachine;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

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

	TypeInfo VarType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
void* BSScript_TypeTraits_BGSListForm_ExtractFromVariable(const void* apVariable, void* apVM);

// Resolves the bound object, calls the native stub on it with the one argument and stores the boolean
// result in arRetValue. Returns false when the object cannot be resolved.
bool BSScript_NativeFunction1_StubHandler_CallStub_BGSListForm_bool_TESForm(BSScript_Variable& arSelf,
	bool (*apStub)(IVirtualMachine*, unsigned int, Self*, const Param&), const Param& p1,
	VirtualMachine* apVM, unsigned int auiStackID, BSScript_Variable& arRetValue)
{
	Self* self = static_cast<Self*>(BSScript_TypeTraits_BGSListForm_ExtractFromVariable(&arSelf, apVM));
	bool bSuccess = false;
	if (self) {
		bSuccess = true;
		BSScript_Variable kResult(apStub(reinterpret_cast<IVirtualMachine*>(apVM), auiStackID, self, p1));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_BGSListForm_bool_TESForm

// @f4 0x1413d4a10  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_BGSListForm_unsigned_int_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction0_BGSListForm_unsigned_int {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_BGSListForm_unsigned_int_HasStub(BSScript_NativeFunction0_BGSListForm_unsigned_int* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction0_BGSListForm_unsigned_int_HasStub

// @f4 0x1413d4a20  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_BGSListForm_void_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction0_BGSListForm {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_BGSListForm_void_HasStub(BSScript_NativeFunction0_BGSListForm* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction0_BGSListForm_void_HasStub

// @f4 0x1413d4a30  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_BGSListForm_int_TESForm_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction1_BGSListForm_int_TESForm_ptr {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_BGSListForm_int_TESForm_HasStub(BSScript_NativeFunction1_BGSListForm_int_TESForm_ptr* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_BGSListForm_int_TESForm_HasStub

// @f4 0x1413d4a40  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_BGSListForm_TESForm_unsigned_int_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction1_BGSListForm_TESForm_ptr_unsigned_int {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_BGSListForm_TESForm_unsigned_int_HasStub(BSScript_NativeFunction1_BGSListForm_TESForm_ptr_unsigned_int* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_BGSListForm_TESForm_unsigned_int_HasStub

// @f4 0x1413d4a50  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_BGSListForm_void_TESForm_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction1_BGSListForm_void_TESForm_ptr {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_BGSListForm_void_TESForm_HasStub(BSScript_NativeFunction1_BGSListForm_void_TESForm_ptr* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_BGSListForm_void_TESForm_HasStub

// @f4 0x1413d4a60  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_BGSListForm_bool_TESForm_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction1_BGSListForm_bool_TESForm_ptr {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_BGSListForm_bool_TESForm_HasStub(BSScript_NativeFunction1_BGSListForm_bool_TESForm_ptr* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_BGSListForm_bool_TESForm_HasStub

// @f4 0x1413d4a70  bsscript/bsscripttypetraits.h:94
class NiObject {
public:
    bool BSScript_SelfTraits_BGSListForm_IsValid();

    void* vtable;
};

bool NiObject::BSScript_SelfTraits_BGSListForm_IsValid()
{
    return vtable != 0;
}

// @f4 0x1413d4a80  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_BGSListForm_unsigned_int_MarshallAndDispatch {
class BGSListForm;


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

// A native Papyrus function without arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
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
bool BSScript_NativeFunction0_StubHandler_CallStub_BGSListForm_0_BGSListFormBindings(BSScript::Variable& baseValue, BSScript::NativeFunction0<BGSListForm, uint32_t>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_BGSListForm_0_BGSListFormBindings(arSelf, pStub, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<BGSListForm, uint32_t>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_BGSListForm_unsigned_int_MarshallAndDispatch

// @f4 0x1413d4ae0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_BGSListForm_void_MarshallAndDispatch {
class BGSListForm;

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
bool BSScript_NativeFunction0_StubHandler_CallStub_BGSListForm_0_BGSListFormBindings_2(BSScript::Variable& baseValue, BSScript::NativeFunction0<BGSListForm, void>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_BGSListForm_0_BGSListFormBindings_2(arSelf, pStub, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<BGSListForm, void>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_BGSListForm_void_MarshallAndDispatch

// @f4 0x1413d4b40  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_BGSListForm_int_TESForm_MarshallAndDispatch {
class BGSListForm;
class TESForm;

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
TESForm* BSScript_TypeTraits_TESForm_ExtractFromVariable_BGSActorBindings(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction1_StubHandler_CallStub_BGSListForm_int(BSScript::Variable& baseValue, BSScript::NativeFunction1<BGSListForm, int, TESForm*>::Callback callback, TESForm* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t uipageHint = BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    A1 p1 = 0 < arStackFrame.uiSize ? BSScript_TypeTraits_TESForm_ExtractFromVariable_BGSActorBindings(&arStackFrame.GetVariable(0, uipageHint), arVM) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_BGSListForm_int(arSelf, pStub, p1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<BGSListForm, int, TESForm*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_BGSListForm_int_TESForm_MarshallAndDispatch

// @f4 0x1413d4be0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_BGSListForm_TESForm {
// BSScript::Variable: the raw type word comes first, the integer payload at 0x8.
struct Variable
{
    uint32_t VarType;  // 0x00
    uint32_t uiFlags;  // 0x04
    int uiValue;       // 0x08
};

// BSScript::StackFrame: the owning stack comes first, the argument count at 0x38.
struct StackFrame
{
    __int64 rkParent;       // 0x00
    uint8_t ucUnk08[0x30];  // 0x08
    uint32_t uiSize;        // 0x38
};

// BSScript::NativeFunction1<...>: the stub callable sits at offset 0x50.
struct BSScript_NativeFunction1_BGSListForm_TESForm_ptr_unsigned_int
{
    uint8_t ucUnk00[0x50];  // 0x00
    const void* pStub;      // 0x50
};

int BSScript_TypeInfo_GetRawType(const void* apVarType);                              // BSScript::TypeInfo::GetRawType
unsigned int BSScript_Stack_GetPageForFrame(__int64 aParent, const void* arStackFrame);  // BSScript::Stack::GetPageForFrame
Variable* BSScript_Stack_GetStackFrameVariable(__int64 aParent, const void* arStackFrame, unsigned int auiIndex, unsigned int auiPageHint);  // BSScript::Stack::GetStackFrameVariable
bool BSScript_NativeFunction1_StubHandler_CallStub_BGSListForm_TESForm_0_BGSListFormBindings(Variable* arSelf, const void* apStub, int aiValue, __int64 arVM, unsigned int auiStackID, Variable* arRetVal);  // StubHandler::CallStub

// BSScript::NativeFunction1<BGSListForm,TESForm *,unsigned int>::MarshallAndDispatch  // src: PDB 1.10.155
bool BSScript_NativeFunction1_MarshallAndDispatch_BGSListForm(BSScript_NativeFunction1_BGSListForm_TESForm_ptr_unsigned_int* pThis, Variable* arSelf, __int64 arVM, unsigned int auiStackID, Variable* arRetVal, const StackFrame* arStackFrame)
{
    unsigned int uipageHint = BSScript_Stack_GetPageForFrame(arStackFrame->rkParent, arStackFrame);
    Variable* pArg;
    int p1;
    if (arStackFrame->uiSize > 0
        && (pArg = BSScript_Stack_GetStackFrameVariable(arStackFrame->rkParent, arStackFrame, 0, uipageHint),
            BSScript_TypeInfo_GetRawType(&pArg->VarType) == BSScript::TypeInfo_RawType::INT))
    {
        p1 = pArg->uiValue;
        p1 = p1 < 0 ? 0 : p1;
    }
    else
        p1 = 0;
    return BSScript_NativeFunction1_StubHandler_CallStub_BGSListForm_TESForm_0_BGSListFormBindings(arSelf, pThis->pStub, p1, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_BGSListForm_TESForm

// @f4 0x1413d4c90  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_BGSListForm_void_TESForm_MarshallAndDispatch {
class BGSListForm;
class TESForm;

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
TESForm* BSScript_TypeTraits_TESForm_ExtractFromVariable_BGSActorBindings(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction1_StubHandler_CallStub_BGSListForm_TESForm_0_BGSListFormBindings_2(BSScript::Variable& baseValue, BSScript::NativeFunction1<BGSListForm, void, TESForm*>::Callback callback, TESForm* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t uipageHint = BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    A1 p1 = 0 < arStackFrame.uiSize ? BSScript_TypeTraits_TESForm_ExtractFromVariable_BGSActorBindings(&arStackFrame.GetVariable(0, uipageHint), arVM) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_BGSListForm_TESForm_0_BGSListFormBindings_2(arSelf, pStub, p1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<BGSListForm, void, TESForm*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_BGSListForm_void_TESForm_MarshallAndDispatch

// @f4 0x1413d4d30  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_BGSListForm_bool_TESForm_MarshallAndDispatch {
class BGSListForm;
class TESForm;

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
TESForm* BSScript_TypeTraits_TESForm_ExtractFromVariable_BGSActorBindings(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction1_StubHandler_CallStub_BGSListForm_bool_TESForm(BSScript::Variable& baseValue, BSScript::NativeFunction1<BGSListForm, bool, TESForm*>::Callback callback, TESForm* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t uipageHint = BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    A1 p1 = 0 < arStackFrame.uiSize ? BSScript_TypeTraits_TESForm_ExtractFromVariable_BGSActorBindings(&arStackFrame.GetVariable(0, uipageHint), arVM) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_BGSListForm_bool_TESForm(arSelf, pStub, p1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<BGSListForm, bool, TESForm*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_BGSListForm_bool_TESForm_MarshallAndDispatch

// @f4 0x142ad9400  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSListFormBindings {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSListFormBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSListFormBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSListFormBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSListFormBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSListFormBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSListFormBindings

// @f4 0x142ad9430  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSListFormBindings {
extern unsigned char sEmptyStateNameC_BGSListFormBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSListFormBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSListFormBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSListFormBindings, "");
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSListFormBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSListFormBindings

// @f4 0x142ad9460  bsscript/bsscriptconstants.h:45
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSListFormBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sSelfVarNameC_BGSListFormBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSListFormBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSListFormBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSListFormBindings);
}

// @f4 0x142ad9490  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSListFormBindings {
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSListFormBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sStateVarNameC_BGSListFormBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSListFormBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSListFormBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSListFormBindings);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSListFormBindings

// @f4 0x142ad94c0  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSListFormBindings {
extern unsigned char sUngroupedPropertyGroupNameC_BGSListFormBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSListFormBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSListFormBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSListFormBindings, "");
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSListFormBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSListFormBindings

// @f4 0x142ad94f0  game/script/BGSGameScriptUtils.h:49
namespace ns_init_ScriptShared_sUserFlagConditional_BGSListFormBindings {
class BSFixedString;
extern BSFixedString sUserFlagConditional_BGSListFormBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_ScriptShared_sUserFlagConditional_BGSListFormBindings();
int atexit_atonexit(void (*cleanup)());

void init_ScriptShared_sUserFlagConditional_BGSListFormBindings()
{
    BSFixedString_ctor_char(&sUserFlagConditional_BGSListFormBindings, "conditional");
    atexit_atonexit(atexit_ScriptShared_sUserFlagConditional_BGSListFormBindings);
}
}   // namespace ns_init_ScriptShared_sUserFlagConditional_BGSListFormBindings

// @f4 0x142bf98a0
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSScript::Constants::sBaseObjectNameC'

extern char sBaseObjectNameC_BGSListFormBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSListFormBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSListFormBindings); }

// @f4 0x142bf98b0
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSListFormBindings {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSScript::Constants::sEmptyStateNameC'

extern char sEmptyStateNameC_BGSListFormBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSListFormBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSListFormBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSListFormBindings

// @f4 0x142bf98c0
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSListFormBindings {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSScript::Constants::sSelfVarNameC'

extern char sSelfVarNameC_BGSListFormBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSListFormBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSListFormBindings); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSListFormBindings

// @f4 0x142bf98d0
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSListFormBindings {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSScript::Constants::sStateVarNameC'

extern char sStateVarNameC_BGSListFormBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSListFormBindings() { BSFixedString_dtor(&sStateVarNameC_BGSListFormBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSListFormBindings

// @f4 0x142bf98e0
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSScript::Constants::sUngroupedPropertyGroupNameC'

extern char sUngroupedPropertyGroupNameC_BGSListFormBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSListFormBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSListFormBindings); }

// @f4 0x142bf98f0
namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSListFormBindings {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'ScriptShared::sUserFlagConditional'

extern char sUserFlagConditional_BGSListFormBindings;
void BSFixedString_dtor(void *object);

void atexit_ScriptShared_sUserFlagConditional_BGSListFormBindings() { BSFixedString_dtor(&sUserFlagConditional_BGSListFormBindings); }
}   // namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSListFormBindings
