// Functions of game/script/bindings/BGSTESObjectCELLBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "Setting.h"
#include <utility>
#include "shared/VarType.h"
#include "shared/TESObjectWEAP.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include "types/BGSKeyword.h"
#include "types/BGSLocationRefType.h"
#include "types/BGSListForm.h"
#include "types/BGSCameraShot.h"
#include "types/BGSImpactDataSet.h"
#include "types/BGSEncounterZone.h"
#include "types/BGSLocation.h"
#include "types/BGSMessage.h"
#include "types/BGSOutfit.h"
#include "types/BGSInstanceNamingRules.h"
#include "types/BGSBaseAlias.h"
#include "types/BGSSoundDescriptorForm.h"

// @f4 0x1413f8740  bsscript/bsscripttypetraitsobject.inl:44
namespace ns_BSScript_Internal_CreateVarFromValue_TESNPC_BGSTESObjectCELLBindings {
struct ObjectTypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long uiRefCount;
};

struct BSTSmartPointer_BSScript_ObjectTypeInfo {
    ObjectTypeInfo* pPtr;
    BSTSmartPointer_BSScript_ObjectTypeInfo() : pPtr(0) {}
    ~BSTSmartPointer_BSScript_ObjectTypeInfo() {
        ObjectTypeInfo* p = pPtr;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct Variable {
    VarType type;
    uint64_t uiValue;
};

struct IObjectHandlePolicy {
    virtual void v0(); virtual void HandleIsType(); virtual void GetHandleType(); virtual void IsHandleLoaded();
    virtual void IsHandleObjectAvailable(); virtual void ShouldAttemptToCleanHandle(); virtual void EmptyHandle();
    virtual void* GetHandleForObject(uint32_t kind, void* obj);
};

struct IVirtualMachine {
    virtual void v0(); virtual void SetLoader(); virtual void SetLinkedCallback(); virtual void Update();
    virtual void UpdateTasklets(); virtual void SetOverstressed(); virtual void IsCompletelyFrozen(); virtual void RegisterObjectType();
    virtual void v8();
    virtual bool GetScriptObjectType(uint32_t kind, ObjectTypeInfo** out);
    virtual void v10(); virtual void v11(); virtual void GetTypeIDForScriptObject(); virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType(); virtual void TypeIsValid(); virtual void ReloadType(); virtual void TasksToJobs();
    virtual void CalculateFullReloadList(); virtual void GetScriptStructType(); virtual void GetScriptStructTypeNoLoad(); virtual void GetChildStructTypes();
    virtual void v22();
    virtual bool CreateObject(void* namePtr, void** outObj);
    virtual void CreateStruct(); virtual void v25(); virtual void v26(); virtual void BindNativeMethod();
    virtual void v28(); virtual void v29(); virtual void ForEachBoundObject();
    virtual bool FindBoundObject(void* handle, const char* name, uint32_t a, void** outObj, bool b);
    virtual void MoveBoundObjects(); virtual void ResetAllBoundObjects(); virtual void CastObject(); virtual void SetPropertyValue();
    virtual void GetPropertyValue(); virtual void v37(); virtual void v38(); virtual void HandleImplementsEvent();
    virtual void AddEventRelay(); virtual void RemoveEventRelay(); virtual void RemoveAllEventRelays(); virtual void SendEvent();
    virtual void DispatchStaticCall(); virtual void v45(); virtual void v46(); virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent(); virtual void ReturnFromLatent(); virtual void GetErrorLogger();
    virtual IObjectHandlePolicy* GetObjectHandlePolicy();
};

extern "C" {
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
VarType* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(VarType* out, BSTSmartPointer_BSScript_ObjectTypeInfo* ptr, bool arr);
uint8_t* BSScript_TypeInfo_GetObjectTypeInfo(VarType* vt);
const char* BSFixedString_QString(void* p);
void BSScript_Internal_BindCObject_TESNPC_BGSTESObjectCELLBindings(void** objPtr, void* obj, IObjectHandlePolicy* pol, IVirtualMachine* vm);
VarType* BSScript_TypeInfo_ctor_ObjectTypeInfo(VarType* out, uint8_t* info, bool arr);
void BSScript_Variable_Cleanup(Variable* v);
void BSScript_Variable_FromObject_BSScriptVariable(Variable* dst, void** objPtr);
int BSScript_Object_DecRef(void* p);
void BSScript_Object_dtor(void* p);
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
}

static inline void* GetMemMgr() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct ObjPtr {
    void* ptr;
    ObjPtr() : ptr(0) {}
    ~ObjPtr() {
        void* p = ptr;
        if (p && BSScript_Object_DecRef(p) == 0) {
            BSScript_Object_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

static inline void InitType(VarType* t) {
    t->raw64 = 0;
    t->raw = 0;
}

static inline void ResetVar(Variable* v, const VarType& t) {
    Variable old;
    old.type = v->type;
    v->type = t;
    old.uiValue = v->uiValue;
    v->uiValue = 0;
    BSScript_Variable_Cleanup(&old);
}

// Binds a script object of VM type 0x2d and stores it in the output variable.
// src: reasoned name
Variable* BindScriptObject(Variable* out, void* obj, IVirtualMachine* arVM) {
    InitType(&out->type);
    out->uiValue = 0;
    if (obj) {
        VarType vt;
        {
            BSTSmartPointer_BSScript_ObjectTypeInfo tp;
            VarType tmp;
            VarType def;
            VarType* p;
            if (arVM->GetScriptObjectType(0x2d, &tp.pPtr)) {
                p = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&tmp, &tp, false);
            } else {
                def.raw64 = 0;
                def.raw = 1;
                p = &def;
            }
            vt = *p;
        }
        uint8_t* info = BSScript_TypeInfo_GetObjectTypeInfo(&vt);
        ObjPtr objPtr;
        void* handle = arVM->GetObjectHandlePolicy()->GetHandleForObject(0x2d, obj);
        const char* clsName = BSFixedString_QString(info + 0x10);
        if (!arVM->FindBoundObject(handle, clsName, 0, &objPtr.ptr, false)) {
            if (arVM->CreateObject(info + 0x10, &objPtr.ptr) && objPtr.ptr) {
                BSScript_Internal_BindCObject_TESNPC_BGSTESObjectCELLBindings(&objPtr.ptr, obj, arVM->GetObjectHandlePolicy(), arVM);
            }
        }
        if (objPtr.ptr) {
            VarType tmp2;
            ResetVar(out, *BSScript_TypeInfo_ctor_ObjectTypeInfo(&tmp2, info, false));
            BSScript_Variable_FromObject_BSScriptVariable(out, &objPtr.ptr);
        }
    }
    return out;
}
}   // namespace ns_BSScript_Internal_CreateVarFromValue_TESNPC_BGSTESObjectCELLBindings

// @f4 0x1413f8970  bsscript/bsscripttypetraitsobject.inl:44
namespace ns_BSScript_Internal_CreateVarFromValue_TESFaction_BGSTESObjectCELLBindings {
struct ObjectTypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long uiRefCount;
};

struct BSTSmartPointer_BSScript_ObjectTypeInfo {
    ObjectTypeInfo* pPtr;
    BSTSmartPointer_BSScript_ObjectTypeInfo() : pPtr(0) {}
    ~BSTSmartPointer_BSScript_ObjectTypeInfo() {
        ObjectTypeInfo* p = pPtr;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct Variable {
    VarType type;
    uint64_t uiValue;
};

struct IObjectHandlePolicy {
    virtual void v0(); virtual void HandleIsType(); virtual void GetHandleType(); virtual void IsHandleLoaded();
    virtual void IsHandleObjectAvailable(); virtual void ShouldAttemptToCleanHandle(); virtual void EmptyHandle();
    virtual void* GetHandleForObject(uint32_t kind, void* obj);
};

struct IVirtualMachine {
    virtual void v0(); virtual void SetLoader(); virtual void SetLinkedCallback(); virtual void Update();
    virtual void UpdateTasklets(); virtual void SetOverstressed(); virtual void IsCompletelyFrozen(); virtual void RegisterObjectType();
    virtual void v8();
    virtual bool GetScriptObjectType(uint32_t kind, ObjectTypeInfo** out);
    virtual void v10(); virtual void v11(); virtual void GetTypeIDForScriptObject(); virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType(); virtual void TypeIsValid(); virtual void ReloadType(); virtual void TasksToJobs();
    virtual void CalculateFullReloadList(); virtual void GetScriptStructType(); virtual void GetScriptStructTypeNoLoad(); virtual void GetChildStructTypes();
    virtual void v22();
    virtual bool CreateObject(void* namePtr, void** outObj);
    virtual void CreateStruct(); virtual void v25(); virtual void v26(); virtual void BindNativeMethod();
    virtual void v28(); virtual void v29(); virtual void ForEachBoundObject();
    virtual bool FindBoundObject(void* handle, const char* name, uint32_t a, void** outObj, bool b);
    virtual void MoveBoundObjects(); virtual void ResetAllBoundObjects(); virtual void CastObject(); virtual void SetPropertyValue();
    virtual void GetPropertyValue(); virtual void v37(); virtual void v38(); virtual void HandleImplementsEvent();
    virtual void AddEventRelay(); virtual void RemoveEventRelay(); virtual void RemoveAllEventRelays(); virtual void SendEvent();
    virtual void DispatchStaticCall(); virtual void v45(); virtual void v46(); virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent(); virtual void ReturnFromLatent(); virtual void GetErrorLogger();
    virtual IObjectHandlePolicy* GetObjectHandlePolicy();
};

extern "C" {
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
VarType* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(VarType* out, BSTSmartPointer_BSScript_ObjectTypeInfo* ptr, bool arr);
uint8_t* BSScript_TypeInfo_GetObjectTypeInfo(VarType* vt);
const char* BSFixedString_QString(void* p);
void BSScript_Internal_BindCObject_TESFaction_BGSTESObjectCELLBindings(void** objPtr, void* obj, IObjectHandlePolicy* pol, IVirtualMachine* vm);
VarType* BSScript_TypeInfo_ctor_ObjectTypeInfo(VarType* out, uint8_t* info, bool arr);
void BSScript_Variable_Cleanup(Variable* v);
void BSScript_Variable_FromObject_BSScriptVariable(Variable* dst, void** objPtr);
int BSScript_Object_DecRef(void* p);
void BSScript_Object_dtor(void* p);
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
}

static inline void* GetMemMgr() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct ObjPtr {
    void* ptr;
    ObjPtr() : ptr(0) {}
    ~ObjPtr() {
        void* p = ptr;
        if (p && BSScript_Object_DecRef(p) == 0) {
            BSScript_Object_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

static inline void InitType(VarType* t) {
    t->raw64 = 0;
    t->raw = 0;
}

static inline void ResetVar(Variable* v, const VarType& t) {
    Variable old;
    old.type = v->type;
    v->type = t;
    old.uiValue = v->uiValue;
    v->uiValue = 0;
    BSScript_Variable_Cleanup(&old);
}

// Binds a script object of VM type 0xe and stores it in the output variable.
// src: reasoned name
Variable* BindScriptObject(Variable* out, void* obj, IVirtualMachine* arVM) {
    InitType(&out->type);
    out->uiValue = 0;
    if (obj) {
        VarType vt;
        {
            BSTSmartPointer_BSScript_ObjectTypeInfo tp;
            VarType tmp;
            VarType def;
            VarType* p;
            if (arVM->GetScriptObjectType(0xe, &tp.pPtr)) {
                p = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&tmp, &tp, false);
            } else {
                def.raw64 = 0;
                def.raw = 1;
                p = &def;
            }
            vt = *p;
        }
        uint8_t* info = BSScript_TypeInfo_GetObjectTypeInfo(&vt);
        ObjPtr objPtr;
        void* handle = arVM->GetObjectHandlePolicy()->GetHandleForObject(0xe, obj);
        const char* clsName = BSFixedString_QString(info + 0x10);
        if (!arVM->FindBoundObject(handle, clsName, 0, &objPtr.ptr, false)) {
            if (arVM->CreateObject(info + 0x10, &objPtr.ptr) && objPtr.ptr) {
                BSScript_Internal_BindCObject_TESFaction_BGSTESObjectCELLBindings(&objPtr.ptr, obj, arVM->GetObjectHandlePolicy(), arVM);
            }
        }
        if (objPtr.ptr) {
            VarType tmp2;
            ResetVar(out, *BSScript_TypeInfo_ctor_ObjectTypeInfo(&tmp2, info, false));
            BSScript_Variable_FromObject_BSScriptVariable(out, &objPtr.ptr);
        }
    }
    return out;
}
}   // namespace ns_BSScript_Internal_CreateVarFromValue_TESFaction_BGSTESObjectCELLBindings

// @f4 0x1413f90a0  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction1_TESObjectCELL_void_TESFaction_ctor {
// src: PC_PDB_2019 0x1413f90a0

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* p)
    {
        if (p) {
            _InterlockedIncrement(&p->uiRefCount);
        }
    }
    static void Release(T* p)
    {
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            delete p;
        }
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : p(0) {}
    ~BSTSmartPointer() { RefManager<T>::Release(p); }

    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

template <class T1, class T2>
struct BSTTuple {
    T1 First;
    T2 Second;
};

struct BSAutoMemContext {
    uint32_t prev;
    explicit BSAutoMemContext(uint32_t ctx)
    {
        prev = etMemContextS;
        etMemContextS = ctx;
    }
    ~BSAutoMemContext()
    {
        etMemContextS = prev;
    }
};

class TESForm { public: enum { kTypeID = 0x00 }; };
class BGSComponent { public: enum { kTypeID = 0x08 }; };
class TESFaction { public: enum { kTypeID = 0x0E }; };
class SpellItem { public: enum { kTypeID = 0x19 }; };
class TESAmmo { public: enum { kTypeID = 0x2C }; };
class TESNPC { public: enum { kTypeID = 0x2D }; };
class TESLevCharacter { public: enum { kTypeID = 0x2E }; };
class TESFurniture { public: enum { kTypeID = 0x2A }; };
class TESLevItem { public: enum { kTypeID = 0x38 }; };
class TESWeather { public: enum { kTypeID = 0x39 }; };
class TESObjectCELL { public: enum { kTypeID = 0x3F }; };
class TESQuest { public: enum { kTypeID = 0x4D }; };
class TESTopic { public: enum { kTypeID = 0x4E }; };
class TESEffectShader { public: enum { kTypeID = 0x57 }; };
class TESLevSpell { public: enum { kTypeID = 0x55 }; };
class ActorValueInfo { public: enum { kTypeID = 0x62 }; };

namespace BGSMod {
namespace Attachment {
class Mod { public: enum { kTypeID = 0x90 }; };
}
}

namespace GameScript {
class RefrOrInventoryObj {};
class FormOrInventoryObj {
public:
    const TESForm* form;
    uint64_t pad;
};
}

namespace BSScript {

class Object;

class ObjectTypeInfo : public BSIntrusiveRefCounted {
public:
    virtual ~ObjectTypeInfo();
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType t)
    {
        uData.pComplexType = 0;
        uData.eRawType = t;
    }
    TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& spType, bool bIsArray);
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void VSlot08();
    virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo>& outType) = 0;
};

template <class T>
class ArrayWrapper {
public:
    uint64_t data[2];
    static TypeInfo QTypeInfo(IVirtualMachine& arVM);
};

namespace Internal {
struct VDescTable {
    BSTTuple<BSFixedString, TypeInfo>* pEntries;
    uint16_t usParamCount;
    uint16_t usTotalEntries;
};
}

class IFunction : public BSIntrusiveRefCounted {
public:
    virtual ~IFunction();
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
protected:
    NativeFunctionBase(const char* asName, const char* asObjName, bool abIsStatic, uint32_t auiNumParams);
public:
    virtual ~NativeFunctionBase();

    BSFixedString sName;
    BSFixedString sObjName;
    BSFixedString sStateName;
    TypeInfo kRetType;
    Internal::VDescTable kDescTable;
    bool bStatic;
    bool bCallableFromTasklet;
    bool bLatent;
    uint32_t uiUserFlags;
    BSFixedString sDocString;
};
}

inline TypeInfo GetTypeIDFromFormTypeID(uint32_t auiFormType, IVirtualMachine* pVM)
{
    BSTSmartPointer<ObjectTypeInfo> spTypeInfo;
    return pVM->GetScriptObjectType(auiFormType, spTypeInfo) ? TypeInfo(spTypeInfo, false) : TypeInfo(TypeInfo::kObject);
}

template <class T>
struct GetRawType;

template <> struct GetRawType<void> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kNone); } };
template <> struct GetRawType<BSFixedString> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };
template <> struct GetRawType<const BSFixedString&> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };
template <> struct GetRawType<int> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kInt); } };
template <> struct GetRawType<unsigned int> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kInt); } };
template <> struct GetRawType<float> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kFloat); } };
template <> struct GetRawType<bool> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kBool); } };
template <> struct GetRawType<GameScript::FormOrInventoryObj> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(TESForm::kTypeID, apVM.get());
    }
};

template <class ElemT>
struct GetRawType<ArrayWrapper<ElemT> > {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return ArrayWrapper<ElemT>::QTypeInfo(*apVM.get());
    }
};

template <class FormT>
struct GetRawType<FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

template <class FormT>
struct GetRawType<const FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = false };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = true };
    typedef void* PtrType;
};

template <class BaseT, class RetT, class Arg0>
class NativeFunction1 : public NF_util::NativeFunctionBase {
public:
    typedef RetT (*StubType)(IVirtualMachine*, uint32_t, typename StubBaseTrait<BaseT>::PtrType, Arg0);

    NativeFunction1(
        const char* asName,
        const char* asObjName,
        StubType apStub,
        const BSTSmartPointer<IVirtualMachine>& apVM)
        : NF_util::NativeFunctionBase(asName, asObjName, StubBaseTrait<BaseT>::isStatic, 1)
        , pStub(apStub)
    {
        BSAutoMemContext kMemCtx(0x12);
        kRetType = GetRawType<RetT>::Get(apVM);
        kDescTable.pEntries[0].Second = GetRawType<Arg0>::Get(apVM);
    }

    virtual ~NativeFunction1();

protected:
    StubType pStub;
};

template NativeFunction1<TESObjectCELL, void, TESFaction*>::NativeFunction1(
    const char*,
    const char*,
    void (*)(IVirtualMachine*, uint32_t, TESObjectCELL*, TESFaction*),
    const BSTSmartPointer<IVirtualMachine>&);

} // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_TESObjectCELL_void_TESFaction_ctor

// @f4 0x1413f91a0  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction1_TESObjectCELL_void_TESNPC_ctor {
// Thread-local state word saved, set to 0x12 while the parameter types are filled in, and restored.
extern __declspec(thread) int etMemContextS;

struct ScriptStateScope_1413f91a0
{
	int m_savedState;

	ScriptStateScope_1413f91a0()
	{
		m_savedState = etMemContextS;
		etMemContextS = 0x12;
	}
	void Restore() { etMemContextS = m_savedState; }
};

// A script value type: the raw type code in the low dword of one pointer-sized word.
struct ScriptTypeInfo_1413f91a0
{
	union
	{
		int m_rawType;
		unsigned long long m_data;
	};

	ScriptTypeInfo_1413f91a0() {}
	explicit ScriptTypeInfo_1413f91a0(int a_rawType)
	{
		m_data = 0;
		m_rawType = a_rawType;
	}


};

ScriptTypeInfo_1413f91a0 BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(void* a_objectType, bool a_isArray);

// Reference-counted script object type information.
struct ObjectTypeInfo
{
	virtual ~ObjectTypeInfo();
	volatile long m_refCount;
};

// Smart pointer to an object type, released by hand.
struct ScriptObjectTypePtr_1413f91a0
{
	ObjectTypeInfo* m_object;

	ScriptObjectTypePtr_1413f91a0() : m_object(0) {}
	~ScriptObjectTypePtr_1413f91a0()
	{
		ObjectTypeInfo* object = m_object;
		if (object && _InterlockedDecrement(&object->m_refCount) == 0) {
			delete object;
		}
	}
};

// The script virtual machine: looks up the object type bound to a form type.
struct IVirtualMachine
{
	virtual void FUN_Unknown00();
	virtual void SetLoader();
	virtual void SetLinkedCallback();
	virtual void Update();
	virtual void UpdateTasklets();
	virtual void SetOverstressed();
	virtual void IsCompletelyFrozen();
	virtual void RegisterObjectType();
	virtual void FUN_Unknown40();
	virtual bool GetScriptObjectType(unsigned int a_formType, ScriptObjectTypePtr_1413f91a0& a_type);
};

// One parameter of a native function: its name and its type.
struct BSTTuple_BSFixedString_BSScript_TypeInfo
{
	void* First;
	ScriptTypeInfo_1413f91a0 Second;
};

// The common part of a native script function.
struct ScriptNativeFunctionBase_1413f91a0
{
	void* m_vtable;
	int m_refCount;
	void* m_name;
	void* m_objectName;
	void* m_stateName;
	ScriptTypeInfo_1413f91a0 m_returnType;
	BSTTuple_BSFixedString_BSScript_TypeInfo* m_parameters;
	void* m_parameterCount;
	bool m_isStatic;
	void* m_docString;

	ScriptNativeFunctionBase_1413f91a0* BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(const char* a_name, const char* a_objectName, bool a_isStatic, unsigned int a_parameterCount);
};

extern const void* BSScript_NativeFunction1_TESObjectCELL_void_TESNPC_vftable;

static ScriptTypeInfo_1413f91a0 RawParameterType(int a_rawType, bool a_isArray)
{
	return a_isArray ? ScriptTypeInfo_1413f91a0(a_rawType + 10) : ScriptTypeInfo_1413f91a0(a_rawType);
}

static ScriptTypeInfo_1413f91a0 ObjectParameterType(IVirtualMachine* a_vm, unsigned int a_formType)
{
	ScriptObjectTypePtr_1413f91a0 objectType;
	return a_vm->GetScriptObjectType(a_formType, objectType) ? BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&objectType, false) : ScriptTypeInfo_1413f91a0(1);
}

// A native function of one parameter of TESObjectCELL returning nothing (TESNPC*).
struct BSScript_NativeFunction1_TESObjectCELL_void_TESNPC_ptr : ScriptNativeFunctionBase_1413f91a0
{
	void* pStub;

	BSScript_NativeFunction1_TESObjectCELL_void_TESNPC_ptr* BSScript_NativeFunction1_TESObjectCELL_void_TESNPC_ctor(const char* a_name, const char* a_objectName, void* a_callback, IVirtualMachine** a_vm);
};

BSScript_NativeFunction1_TESObjectCELL_void_TESNPC_ptr* BSScript_NativeFunction1_TESObjectCELL_void_TESNPC_ptr::BSScript_NativeFunction1_TESObjectCELL_void_TESNPC_ctor(const char* asName, const char* asObjName, void* apStub, IVirtualMachine** apVM)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(asName, asObjName, false, 1);
	pStub = apStub;
	m_vtable = &BSScript_NativeFunction1_TESObjectCELL_void_TESNPC_vftable;
	ScriptStateScope_1413f91a0 stateScope;
	m_returnType = RawParameterType(0, false);
	m_parameters[0].Second = ObjectParameterType(*apVM, 0x2d);
	stateScope.Restore();
	return this;
}
}   // namespace ns_BSScript_NativeFunction1_TESObjectCELL_void_TESNPC_ctor

// @f4 0x1413f9970  bsscript/bsscriptnativefunctionimpl.inl:83
namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_TESObjectCELL_TESFaction {
// The object the native function is bound to.
struct Self_1413f9970;
// The object the native function returns.
struct Return_1413f9970;
// The virtual machine as the native stubs see it; only passed on here.
struct IVirtualMachine_1413f9970;
namespace BSScript {
namespace Internal {
struct VirtualMachine;
}
}

// src: RTTI
class Actor;
struct Variable_14139e0e0;
struct IVirtualMachine_14139e0e0;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// A script variable's type word.
struct TypeInfo_1413f9970
{
	uint64_t uData;  // 00
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct BSScript_Variable
{
	~BSScript_Variable() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Takes over the other variable's contents by exchanging them with its own.
	BSScript_Variable& operator=(BSScript_Variable&& arOther)
	{
		std::swap(arOther.VarType, VarType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_1413f9970 VarType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* BSScript_TypeTraits_TESObjectCELL_ExtractFromVariable(const Variable_14139e0e0& apVariable, IVirtualMachine_14139e0e0& apVM);

// Wraps a native object pointer in a script variable bound through the virtual machine.
void* BSScript_Internal_CreateVarFromValue_TESFaction_BGSTESObjectCELLBindings(void* apResult, void* apValue, void* apVM);

// Resolves the bound object, calls the native stub on it and stores the result in arRetValue.
// Returns false when the object cannot be resolved.
bool BSScript_NativeFunction0_StubHandler_CallStub_TESObjectCELL_TESFaction(BSScript_Variable& arSelf,
	Return_1413f9970* (*apStub)(IVirtualMachine_1413f9970*, unsigned int, Self_1413f9970*), BSScript::Internal::VirtualMachine* apVM,
	unsigned int auiStackID, BSScript_Variable& arRetValue)
{
	Self_1413f9970* self = reinterpret_cast<Self_1413f9970*>(BSScript_TypeTraits_TESObjectCELL_ExtractFromVariable(*reinterpret_cast<const Variable_14139e0e0*>(&arSelf), *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM)));
	bool bSuccess = false;
	if (self) {
		bSuccess = true;
		BSScript_Variable kResult;
		BSScript_Internal_CreateVarFromValue_TESFaction_BGSTESObjectCELLBindings(&kResult, apStub(reinterpret_cast<IVirtualMachine_1413f9970*>(apVM), auiStackID, self), apVM);
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_TESObjectCELL_TESFaction

// @f4 0x1413f9a10  bsscript/bsscriptnativefunctionimpl.inl:83
namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_TESObjectCELL_TESNPC {
// The object the native function is bound to.
struct Self_1413f9a10;
// The object the native function returns.
struct Return_1413f9a10;
// The virtual machine as the native stubs see it; only passed on here.
struct IVirtualMachine_1413f9a10;
namespace BSScript {
namespace Internal {
struct VirtualMachine;
}
}

// src: RTTI
class Actor;
struct Variable_14139e0e0;
struct IVirtualMachine_14139e0e0;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// A script variable's type word.
struct TypeInfo_1413f9a10
{
	uint64_t uData;  // 00
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct BSScript_Variable
{
	~BSScript_Variable() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Takes over the other variable's contents by exchanging them with its own.
	BSScript_Variable& operator=(BSScript_Variable&& arOther)
	{
		std::swap(arOther.VarType, VarType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_1413f9a10 VarType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* BSScript_TypeTraits_TESObjectCELL_ExtractFromVariable(const Variable_14139e0e0& apVariable, IVirtualMachine_14139e0e0& apVM);

// Wraps a native object pointer in a script variable bound through the virtual machine.
void* BSScript_Internal_CreateVarFromValue_TESNPC_BGSTESObjectCELLBindings(void* apResult, void* apValue, void* apVM);

// Resolves the bound object, calls the native stub on it and stores the result in arRetValue.
// Returns false when the object cannot be resolved.
bool BSScript_NativeFunction0_StubHandler_CallStub_TESObjectCELL_TESNPC(BSScript_Variable& arSelf,
	Return_1413f9a10* (*apStub)(IVirtualMachine_1413f9a10*, unsigned int, Self_1413f9a10*), BSScript::Internal::VirtualMachine* apVM,
	unsigned int auiStackID, BSScript_Variable& arRetValue)
{
	Self_1413f9a10* self = reinterpret_cast<Self_1413f9a10*>(BSScript_TypeTraits_TESObjectCELL_ExtractFromVariable(*reinterpret_cast<const Variable_14139e0e0*>(&arSelf), *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM)));
	bool bSuccess = false;
	if (self) {
		bSuccess = true;
		BSScript_Variable kResult;
		BSScript_Internal_CreateVarFromValue_TESNPC_BGSTESObjectCELLBindings(&kResult, apStub(reinterpret_cast<IVirtualMachine_1413f9a10*>(apVM), auiStackID, self), apVM);
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_TESObjectCELL_TESNPC
