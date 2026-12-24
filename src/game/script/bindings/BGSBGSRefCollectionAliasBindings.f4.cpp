// Functions of game/script/bindings/BGSBGSRefCollectionAliasBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "Setting.h"
#include <utility>

// @f4 0x1413b37e0
namespace ns_BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSBGSRefCollectionAliasBindings {
struct _1413b37e0_TypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _1413b37e0_TypePtr {
    _1413b37e0_TypeInfo* ptr;
    _1413b37e0_TypePtr() : ptr(0) {}
    ~_1413b37e0_TypePtr() {
        _1413b37e0_TypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct _1413b37e0_VarType {
    union {
        uint64_t raw64;
        uint32_t raw;
    };
};

struct _1413b37e0_Variable {
    _1413b37e0_VarType type;
    uint64_t value;
};

struct _1413b37e0_Policy {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void* GetHandle(uint32_t kind, void* obj);
};

struct _1413b37e0_VM {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, _1413b37e0_TypeInfo** out);
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual void v22();
    virtual bool CreateObject(void* namePtr, void** outObj);
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30();
    virtual bool FindBoundObject(void* handle, const char* name, uint32_t a, void** outObj, bool b);
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50();
    virtual _1413b37e0_Policy* GetPolicy();
};

extern "C" {
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
_1413b37e0_VarType* BSScript_TypeInfo_ctor_BSScriptTypeInfo(_1413b37e0_VarType* out, _1413b37e0_TypePtr* ptr, bool arr);
uint8_t* BSScript_TypeInfo_GetObjectTypeInfo(_1413b37e0_VarType* vt);
const char* BSFixedString_QString(void* p);
void BSScript_Internal_BindCObject_TESObjectREFR_BGSBGSRefCollectionAliasBindings(void** objPtr, void* obj, _1413b37e0_Policy* pol, _1413b37e0_VM* vm);
_1413b37e0_VarType* BSScript_TypeInfo_ctor_BSScript_ObjectTypeInfo_bool(_1413b37e0_VarType* out, uint8_t* info, bool arr);
void BSScript_Variable_Cleanup(_1413b37e0_Variable* v);
void BSScript_Variable_FromObject_BSScriptVariable(_1413b37e0_Variable* dst, void** objPtr);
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

struct _1413b37e0_ObjPtr {
    void* ptr;
    _1413b37e0_ObjPtr() : ptr(0) {}
    ~_1413b37e0_ObjPtr() {
        void* p = ptr;
        if (p && BSScript_Object_DecRef(p) == 0) {
            BSScript_Object_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

static inline void InitType(_1413b37e0_VarType* t) {
    t->raw64 = 0;
    t->raw = 0;
}

static inline void ResetVar(_1413b37e0_Variable* v, const _1413b37e0_VarType& t) {
    _1413b37e0_Variable old;
    old.type = v->type;
    v->type = t;
    old.value = v->value;
    v->value = 0;
    BSScript_Variable_Cleanup(&old);
}

// Binds a script object of VM type 0x40 and stores it in the output variable.
// src: reasoned name
_1413b37e0_Variable* BindScriptObject(_1413b37e0_Variable* out, void* obj, _1413b37e0_VM* vm) {
    InitType(&out->type);
    out->value = 0;
    if (obj) {
        _1413b37e0_VarType vt;
        {
            _1413b37e0_TypePtr tp;
            _1413b37e0_VarType tmp;
            _1413b37e0_VarType def;
            _1413b37e0_VarType* p;
            if (vm->ResolveType(0x40, &tp.ptr)) {
                p = BSScript_TypeInfo_ctor_BSScriptTypeInfo(&tmp, &tp, false);
            } else {
                def.raw64 = 0;
                def.raw = 1;
                p = &def;
            }
            vt = *p;
        }
        uint8_t* info = BSScript_TypeInfo_GetObjectTypeInfo(&vt);
        _1413b37e0_ObjPtr objPtr;
        void* handle = vm->GetPolicy()->GetHandle(0x40, obj);
        const char* clsName = BSFixedString_QString(info + 0x10);
        if (!vm->FindBoundObject(handle, clsName, 0, &objPtr.ptr, false)) {
            if (vm->CreateObject(info + 0x10, &objPtr.ptr) && objPtr.ptr) {
                BSScript_Internal_BindCObject_TESObjectREFR_BGSBGSRefCollectionAliasBindings(&objPtr.ptr, obj, vm->GetPolicy(), vm);
            }
        }
        if (objPtr.ptr) {
            _1413b37e0_VarType tmp2;
            ResetVar(out, *BSScript_TypeInfo_ctor_BSScript_ObjectTypeInfo_bool(&tmp2, info, false));
            BSScript_Variable_FromObject_BSScriptVariable(out, &objPtr.ptr);
        }
    }
    return out;
}
}   // namespace ns_BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSBGSRefCollectionAliasBindings

// @f4 0x1413b3be0
namespace ns_BSScript_NativeFunction1_BGSRefCollectionAlias_int_TESObjectREFR_ctor {
extern "C" long _InterlockedDecrement(volatile long* a_value);

// Thread-local state word saved, set to 0x12 while the parameter types are filled in, and restored.
struct ThreadState
{
	int m_scriptState;
};

// The thread-local script state word; a named member of the thread's state block.
extern __declspec(thread) ThreadState etMemContextS_2;

struct ScriptStateScope
{
	int m_savedState;

	ScriptStateScope()
	{
		m_savedState = etMemContextS_2.m_scriptState;
		etMemContextS_2.m_scriptState = 0x12;
	}
	void Restore() { etMemContextS_2.m_scriptState = m_savedState; }
};

// A script value type: the raw type code in the low dword of one pointer-sized word.
struct ScriptTypeInfo
{
	union
	{
		int m_rawType;
		unsigned long long m_data;
	};

	ScriptTypeInfo() {}
	explicit ScriptTypeInfo(int a_rawType)
	{
		m_data = 0;
		m_rawType = a_rawType;
	}
};

ScriptTypeInfo BSScript_TypeInfo_ctor_BSScriptTypeInfo(void* a_objectType, bool a_isArray);

// Reference-counted script object type information.
struct ScriptObjectTypeInfo
{
	virtual ~ScriptObjectTypeInfo();
	volatile long m_refCount;
};

// Smart pointer to an object type, released by hand.
struct ScriptObjectTypePtr
{
	ScriptObjectTypeInfo* m_object;

	ScriptObjectTypePtr() : m_object(0) {}
	~ScriptObjectTypePtr()
	{
		ScriptObjectTypeInfo* object = m_object;
		if (object && _InterlockedDecrement(&object->m_refCount) == 0) {
			delete object;
		}
	}
};

// The script virtual machine: looks up the object type bound to a form type.
struct ScriptVirtualMachine
{
	virtual void FUN_Unknown00();
	virtual void FUN_Unknown08();
	virtual void FUN_Unknown10();
	virtual void FUN_Unknown18();
	virtual void FUN_Unknown20();
	virtual void FUN_Unknown28();
	virtual void FUN_Unknown30();
	virtual void FUN_Unknown38();
	virtual void FUN_Unknown40();
	virtual bool GetScriptObjectType(unsigned int a_formType, ScriptObjectTypePtr& a_type);
};

// One parameter of a native function: its name and its type.
struct ScriptParameter
{
	void* m_name;
	ScriptTypeInfo m_type;
};

// The common part of a native script function.
struct ScriptNativeFunctionBase
{
	void* m_vtable;
	int m_refCount;
	void* m_name;
	void* m_objectName;
	void* m_stateName;
	ScriptTypeInfo m_returnType;
	ScriptParameter* m_parameters;
	void* m_parameterCount;
	bool m_isStatic;
	void* m_docString;

	ScriptNativeFunctionBase* BSScript_NF_util_NativeFunctionBase_ctor_char_char_bool_u_int(const char* a_name, const char* a_objectName, bool a_isStatic, unsigned int a_parameterCount);
};

extern const void* BSScript_NativeFunction1_BGSRefCollectionAlias_int_TESObjectREFR_vftable;

static ScriptTypeInfo RawParameterType(int a_rawType, bool a_isArray)
{
	return a_isArray ? ScriptTypeInfo(a_rawType + 10) : ScriptTypeInfo(a_rawType);
}

static ScriptTypeInfo ObjectParameterType(ScriptVirtualMachine* a_vm, unsigned int a_formType)
{
	ScriptObjectTypePtr objectType;
	return a_vm->GetScriptObjectType(a_formType, objectType) ? BSScript_TypeInfo_ctor_BSScriptTypeInfo(&objectType, false) : ScriptTypeInfo(1);
}

// A native function of one object parameter (BSScript::NativeFunction1, template arguments VActor@@IPEAVTESObjectREFR@@);
// returns raw type 3 (Int), the parameter is an object of form type 0x40.
struct ScriptNativeFunction1 : ScriptNativeFunctionBase
{
	void* m_callback;

	ScriptNativeFunction1* BSScript_NativeFunction1_BGSRefCollectionAlias_int_TESObjectREFR_ctor(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine** a_vm);
};

ScriptNativeFunction1* ScriptNativeFunction1::BSScript_NativeFunction1_BGSRefCollectionAlias_int_TESObjectREFR_ctor(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine** a_vm)
{
	BSScript_NF_util_NativeFunctionBase_ctor_char_char_bool_u_int(a_name, a_objectName, false, 1);
	m_callback = a_callback;
	m_vtable = &BSScript_NativeFunction1_BGSRefCollectionAlias_int_TESObjectREFR_vftable;
	ScriptStateScope stateScope;
	m_returnType = RawParameterType(3, false);
	m_parameters[0].m_type = ObjectParameterType(*a_vm, 0x40);
	stateScope.Restore();
	return this;
}
}   // namespace ns_BSScript_NativeFunction1_BGSRefCollectionAlias_int_TESObjectREFR_ctor

// @f4 0x1413b3ce0
namespace ns_BSScript_NativeFunction1_ctor_BGSBGSRefCollectionAliasBindings {
// src: PC_PDB_2019 0x1413b3ce0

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
    T1 first;
    T2 second;
};

struct BSAutoMemContext {
    uint32_t prev;
    explicit BSAutoMemContext(uint32_t ctx)
    {
        prev = etMemContextS_2;
        etMemContextS_2 = ctx;
    }
    ~BSAutoMemContext()
    {
        etMemContextS_2 = prev;
    }
};

class TESObjectREFR { public: enum { kTypeID = 0x40 }; };
class BGSRefCollectionAlias;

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
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo>& outType) = 0;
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

template <> struct GetRawType<unsigned int> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kInt); } };
template <class FormT>
struct GetRawType<FormT*> {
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
        Internal::VDescTable* pTable = &kDescTable;
        kRetType = GetRawType<RetT>::Get(apVM);
        pTable->pEntries[0].second = GetRawType<Arg0>::Get(apVM);
    }

    virtual ~NativeFunction1();

protected:
    StubType pStub;
};

template NativeFunction1<BGSRefCollectionAlias, TESObjectREFR*, unsigned int>::NativeFunction1(
    const char*,
    const char*,
    TESObjectREFR* (*)(IVirtualMachine*, uint32_t, BGSRefCollectionAlias*, unsigned int),
    const BSTSmartPointer<IVirtualMachine>&);

} // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_ctor_BGSBGSRefCollectionAliasBindings

// @f4 0x1413b3df0
namespace ns_BSScript_NativeFunction1_BGSRefCollectionAlias_void_TESObjectREFR_ctor {
// src: PC_PDB_2019 0x1413b3df0
// A native script function constructor, ported from the byte-matched 0x1413965b0.
// It builds the base NativeFunctionBase, records the callback and vtable, then
// fills the return type and the single parameter type under a thread-local
// state word, restoring that word afterwards.
//
// The __declspec(thread) global is the game's real thread-local state word and
// the refcount field is genuinely volatile, as in the matched family source
// 0x1413965b0. The two helpers are the real functions used by the source: the
// thread-local scope and the object-type lookup, not codegen steering.
// This matches under /O2 /GS- /MD /GR (the gate's accepted alternative flag
// set). With the listed /EHsc added, the inlined helper is emitted as a real
// call and the function is 162 bytes instead of 247.


// Thread-local state word saved, set to 0x12 while the parameter types are filled in, and restored.
extern __declspec(thread) int etMemContextS_2;

struct ScriptStateScope
{
	int m_savedState;

	ScriptStateScope()
	{
		m_savedState = etMemContextS_2;
		etMemContextS_2 = 0x12;
	}
	void Restore() { etMemContextS_2 = m_savedState; }
};

// A script value type: the raw type code in the low dword of one pointer-sized word.
struct ScriptTypeInfo
{
	union
	{
		int m_rawType;
		unsigned long long m_data;
	};

	ScriptTypeInfo() {}
	explicit ScriptTypeInfo(int a_rawType)
	{
		m_data = 0;
		m_rawType = a_rawType;
	}
};

ScriptTypeInfo BSScript_TypeInfo_ctor_BSScriptTypeInfo(void* a_objectType, bool a_isArray);

// Reference-counted script object type information.
struct ScriptObjectTypeInfo
{
	virtual ~ScriptObjectTypeInfo();
	volatile long m_refCount;
};

// Smart pointer to an object type, released by hand: decrement the count and
// delete the object when it reaches zero.
struct ScriptObjectTypePtr
{
	ScriptObjectTypeInfo* m_object;

	ScriptObjectTypePtr() : m_object(0) {}
	~ScriptObjectTypePtr()
	{
		ScriptObjectTypeInfo* object = m_object;
		if (object && _InterlockedDecrement(&object->m_refCount) == 0) {
			delete object;
		}
	}
};

// The script virtual machine: looks up the object type bound to a form type.
struct ScriptVirtualMachine
{
	virtual void FUN_Unknown00();
	virtual void FUN_Unknown08();
	virtual void FUN_Unknown10();
	virtual void FUN_Unknown18();
	virtual void FUN_Unknown20();
	virtual void FUN_Unknown28();
	virtual void FUN_Unknown30();
	virtual void FUN_Unknown38();
	virtual void FUN_Unknown40();
	virtual bool GetScriptObjectType(unsigned int a_formType, ScriptObjectTypePtr& a_type);
};

// One parameter of a native function: its name and its type.
struct ScriptParameter
{
	void* m_name;
	ScriptTypeInfo m_type;
};

// The common part of a native script function.
struct ScriptNativeFunctionBase
{
	void* m_vtable;
	int m_refCount;
	void* m_name;
	void* m_objectName;
	void* m_stateName;
	ScriptTypeInfo m_returnType;
	ScriptParameter* m_parameters;
	void* m_parameterCount;
	bool m_isStatic;
	void* m_docString;

	ScriptNativeFunctionBase* BSScript_NF_util_NativeFunctionBase_ctor_char_char_bool_u_int(const char* a_name, const char* a_objectName, bool a_isStatic, unsigned int a_parameterCount);
};

extern const void* BSScript_NativeFunction1_vftable_3;

static ScriptTypeInfo RawParameterType(int a_rawType, bool a_isArray)
{
	return a_isArray ? ScriptTypeInfo(a_rawType + 10) : ScriptTypeInfo(a_rawType);
}

static ScriptTypeInfo ObjectParameterType(ScriptVirtualMachine* a_vm, unsigned int a_formType)
{
	ScriptObjectTypePtr objectType;
	return a_vm->GetScriptObjectType(a_formType, objectType) ? BSScript_TypeInfo_ctor_BSScriptTypeInfo(&objectType, false) : ScriptTypeInfo(1);
}

// Native function of one object parameter of form type 0x40, returning no value.
struct ScriptNativeFunction1 : ScriptNativeFunctionBase
{
	void* m_callback;

	ScriptNativeFunction1* BSScript_NativeFunction1_BGSRefCollectionAlias_void_TESObjectREFR_ctor(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine** a_vm);
};

ScriptNativeFunction1* ScriptNativeFunction1::BSScript_NativeFunction1_BGSRefCollectionAlias_void_TESObjectREFR_ctor(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine** a_vm)
{
	BSScript_NF_util_NativeFunctionBase_ctor_char_char_bool_u_int(a_name, a_objectName, false, 1);
	m_callback = a_callback;
	m_vtable = &BSScript_NativeFunction1_vftable_3;
	ScriptStateScope stateScope;
	m_returnType = RawParameterType(0, false);
	m_parameters[0].m_type = ObjectParameterType(*a_vm, 0x40);
	stateScope.Restore();
	return this;
}
}   // namespace ns_BSScript_NativeFunction1_BGSRefCollectionAlias_void_TESObjectREFR_ctor

// @f4 0x1413b4120
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_BGSBGSRefCollectionAliasBindings {
// src: PC_PDB_2019 0x1413b4120

class BGSRefCollectionAlias;
class TESObjectREFR;

namespace BSScript {

class ObjectTypeInfo;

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
    explicit TypeInfo(RawType aType)
    {
        uData.pComplexType = 0;
        uData.eRawType = aType;
    }

    RawType GetRawType() const;
};

class Variable {
public:
    TypeInfo varType;
    union ValueUnion {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        uint64_t raw;
        void* p;
    } value;

    Variable()
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
    }

    explicit Variable(TypeInfo aType) : varType(aType)
    {
        value.raw = 0;
    }

    ~Variable()
    {
        Cleanup();
    }

    Variable& operator=(Variable&& arRhs)
    {
        TypeInfo rhsType = arRhs.varType;
        arRhs.varType = varType;
        varType = rhsType;
        uint64_t oldVal = value.raw;
        uint64_t rhsVal = arRhs.value.raw;
        arRhs.value.raw = oldVal;
        value.raw = rhsVal;
        return *this;
    }

    void SetSInt(int32_t aiVal)
    {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.raw = static_cast<uint32_t>(aiVal);
        }
    }

private:
    void Cleanup();
};

class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
};

template <class T>
struct TypeTraits;

template <>
struct TypeTraits<int> {
    static __forceinline Variable PackToVariable(int aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kInt);
        Variable v(ti);
        v.SetSInt(aVal);
        return v;
    }
};

template <>
struct TypeTraits<BGSRefCollectionAlias*> {
    static BGSRefCollectionAlias* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = 0 };
    typedef BaseT* PtrType;
};

template <class BaseT>
struct SelfUnpacker {
    typedef BaseT* StorageType;
    static __forceinline bool Unpack(const Variable& arSelf, IVirtualMachine& arVM, StorageType& arOut)
    {
        arOut = TypeTraits<BaseT*>::ExtractFromVariable(arSelf, arVM);
        return arOut != 0;
    }
    static __forceinline BaseT* Ptr(StorageType& arVal) { return arVal; }
};

namespace Internal {
class VirtualMachine : public IVirtualMachine {
public:
    virtual ~VirtualMachine();
};
}

template <class BaseT, class RetT, class P1>
class NativeFunction1 {
public:
    struct DummyStruct {};
    typedef RetT (*StubType)(IVirtualMachine*, unsigned int, typename StubBaseTrait<BaseT>::PtrType, P1);

    template <class R, class A1, bool IsStatic, class D>
    struct StubHandler;

    template <class R, class A1, class D>
    struct StubHandler<R, A1, false, D> {
        static bool CallStub(Variable& arSelf, StubType apStub, A1 p1, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            bool bResult = true;
            typename SelfUnpacker<BaseT>::StorageType self;
            if (SelfUnpacker<BaseT>::Unpack(arSelf, *apVM, self)) {
                arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, SelfUnpacker<BaseT>::Ptr(self), p1), *apVM);
            } else {
                bResult = false;
            }
            return bResult;
        }
    };
};

template bool NativeFunction1<BGSRefCollectionAlias, int, TESObjectREFR*>::StubHandler<int, TESObjectREFR*, false, NativeFunction1<BGSRefCollectionAlias, int, TESObjectREFR*>::DummyStruct>::CallStub(Variable&, int (*)(IVirtualMachine*, unsigned int, BGSRefCollectionAlias*, TESObjectREFR*), TESObjectREFR*, Internal::VirtualMachine*, unsigned int, Variable&);

} // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_BGSBGSRefCollectionAliasBindings

// @f4 0x1413b41e0
namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_BGSBGSRefCollectionAliasBindings {
// src: PC_PDB_2019 0x1413b41e0

class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* p);
    static void Release(T* p);
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

class Actor;
class ActorValueInfo;
class BGSComponent;
class BGSEncounterZone;
class BGSImpactDataSet;
class BGSKeyword;
class BGSListForm;
class BGSLocation;
class BGSLocationRefType;
class BGSMessage;
class BGSSoundDescriptorForm;
class BGSRefCollectionAlias;
class SpellItem;
class TESFaction;
class TESForm;
class TESGlobal;
class TESNPC;
class TESObjectMISC;
class TESObjectREFR;
class TESQuest;
class TESWeather;

namespace BGSMod {
namespace Attachment {
class Mod;
}
}

struct VMRefHandle {
    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    uint16_t usUniqueID;
};

VMRefHandle* GetRefFromHandle(VMRefHandle* apOut, uint64_t auiHandle);

namespace BSScript {

class ObjectTypeInfo;

class Object : public BSIntrusiveRefCounted {
public:
    uint64_t GetHandle() const;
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
    explicit TypeInfo(RawType aType)
    {
        uData.pComplexType = 0;
        uData.eRawType = aType;
    }

    RawType GetRawType() const;
};

class Variable {
public:
    TypeInfo varType;
    union ValueUnion {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        uint64_t raw;
        void* p;
    } value;

    Variable()
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
    }

    explicit Variable(TypeInfo aType) : varType(aType)
    {
        value.raw = 0;
    }

    Variable(const Variable& arRhs)
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
        Assign(arRhs);
    }

    ~Variable()
    {
        Cleanup();
    }

    Variable& operator=(Variable&& arRhs)
    {
        TypeInfo rhsType = arRhs.varType;
        arRhs.varType = varType;
        varType = rhsType;
        uint64_t oldVal = value.raw;
        uint64_t rhsVal = arRhs.value.raw;
        arRhs.value.raw = oldVal;
        value.raw = rhsVal;
        return *this;
    }

    void SetSInt(int32_t aiVal)
    {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.raw = static_cast<uint32_t>(aiVal);
        }
    }

    void SetUInt(uint32_t auiVal)
    {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.raw = auiVal;
        }
    }

    void SetFloat(float afVal)
    {
        union { float f; uint32_t u; } conv;
        conv.f = afVal;
        if (varType.GetRawType() == TypeInfo::kFloat) {
            value.raw = conv.u;
        }
    }

    void SetBool(bool abVal)
    {
        if (varType.GetRawType() == TypeInfo::kBool) {
            value.raw = abVal ? 1ULL : 0ULL;
        }
    }

    void FromString(const BSFixedString& arStr);
    const BSTSmartPointer<Object>& AsObjectReference() const;

private:
    void Assign(const Variable& arRhs);
    void Cleanup();
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
};

} // namespace BSScript

extern "C" {
void* BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_SpellItem_ExtractFromVariable_BGSActorBindings_2(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_TESFaction_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_BGSEncounterZone_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_BGSLocation_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_BGSSoundDescriptorForm_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_BGSRefCollectionAlias_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_TESGlobal_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_TESNPC_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_TESObjectMISC_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_TESWeather_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);

}

BSScript::Variable BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSTESObjectREFRBindings(TESObjectREFR*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_Actor_BGSTESObjectREFRBindings(Actor*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_TESForm_BGSTESObjectREFRBindings(TESForm*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_TESNPC_BGSTESObjectREFRBindings(TESNPC*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_TESFaction_BGSTESObjectREFRBindings(TESFaction*, BSScript::IVirtualMachine&);

namespace GameScript {

struct IHandleReader {
    virtual ~IHandleReader();
    virtual bool IsType(uint32_t auiTypeID, uint64_t auiHandle) = 0;
};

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

bool IsInContainer(const RefrOrInventoryObj& arObj);

} // namespace GameScript

extern "C" GameScript::IHandleReader* BSScript_Object_pHandlePolicy;

namespace BSScript {

namespace Internal {
class VirtualMachine : public IVirtualMachine {
public:
    virtual ~VirtualMachine();
};
}

template <class T>
class ArrayWrapper {
public:
    Variable kArrayVar;

    Variable GetVariable() const
    {
        return kArrayVar;
    }
};

template <class T>
struct TypeTraits;

template <>
struct TypeTraits<int> {
    static __forceinline Variable PackToVariable(int aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kInt);
        Variable v(ti);
        v.SetSInt(aVal);
        return v;
    }
};

template <>
struct TypeTraits<unsigned int> {
    static __forceinline Variable PackToVariable(unsigned int aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kInt);
        Variable v(ti);
        v.SetUInt(aVal);
        return v;
    }
};

template <>
struct TypeTraits<float> {
    static __forceinline Variable PackToVariable(float aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kFloat);
        Variable v(ti);
        v.SetFloat(aVal);
        return v;
    }
};

template <>
struct TypeTraits<bool> {
    static __forceinline Variable PackToVariable(bool aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kBool);
        Variable v(ti);
        v.SetBool(aVal);
        return v;
    }
};

template <>
struct TypeTraits<BSFixedString> {
    static __forceinline Variable PackToVariable(const BSFixedString& aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kString);
        Variable v(ti);
        v.FromString(aVal);
        return v;
    }
};

template <class ElemT>
struct TypeTraits<ArrayWrapper<ElemT> > {
    static __forceinline Variable PackToVariable(ArrayWrapper<ElemT> aVal, IVirtualMachine&)
    {
        return aVal.GetVariable();
    }
};

template <>
struct TypeTraits<Object*> {
    static __forceinline Object* ExtractFromVariable(const Variable& arVar, IVirtualMachine&)
    {
        return arVar.AsObjectReference().get();
    }
};

template <>
struct TypeTraits<TESForm*> {
    static TESForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(TESForm* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_TESForm_BGSTESObjectREFRBindings(apVal, arVM); }
};

template <>
struct TypeTraits<TESObjectREFR*> {
    static TESObjectREFR* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(TESObjectREFR* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSTESObjectREFRBindings(apVal, arVM); }
};

template <>
struct TypeTraits<TESQuest*> {
    static TESQuest* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
};

template <>
struct TypeTraits<Actor*> {
    static __forceinline Variable PackToVariable(Actor* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_Actor_BGSTESObjectREFRBindings(apVal, arVM); }
};

template <>
struct TypeTraits<TESNPC*> {
    static __forceinline TESNPC* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESNPC*>(BSScript_TypeTraits_TESNPC_ExtractFromVariable(arVar, arVM)); }
    static __forceinline Variable PackToVariable(TESNPC* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_TESNPC_BGSTESObjectREFRBindings(apVal, arVM); }
};

template <>
struct TypeTraits<TESFaction*> {
    static __forceinline TESFaction* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESFaction*>(BSScript_TypeTraits_TESFaction_ExtractFromVariable(arVar, arVM)); }
    static __forceinline Variable PackToVariable(TESFaction* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_TESFaction_BGSTESObjectREFRBindings(apVal, arVM); }
};

template <> struct TypeTraits<BGSKeyword*> { static __forceinline BGSKeyword* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSKeyword*>(BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(arVar, arVM)); } };
template <> struct TypeTraits<SpellItem*> { static __forceinline SpellItem* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<SpellItem*>(BSScript_TypeTraits_SpellItem_ExtractFromVariable_BGSActorBindings_2(arVar, arVM)); } };
template <> struct TypeTraits<BGSEncounterZone*> { static __forceinline BGSEncounterZone* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSEncounterZone*>(BSScript_TypeTraits_BGSEncounterZone_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<BGSLocation*> { static __forceinline BGSLocation* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSLocation*>(BSScript_TypeTraits_BGSLocation_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<BGSSoundDescriptorForm*> { static __forceinline BGSSoundDescriptorForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSSoundDescriptorForm*>(BSScript_TypeTraits_BGSSoundDescriptorForm_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<BGSRefCollectionAlias*> { static __forceinline BGSRefCollectionAlias* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSRefCollectionAlias*>(BSScript_TypeTraits_BGSRefCollectionAlias_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<TESGlobal*> { static __forceinline TESGlobal* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESGlobal*>(BSScript_TypeTraits_TESGlobal_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<TESObjectMISC*> { static __forceinline TESObjectMISC* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESObjectMISC*>(BSScript_TypeTraits_TESObjectMISC_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<TESWeather*> { static __forceinline TESWeather* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESWeather*>(BSScript_TypeTraits_TESWeather_ExtractFromVariable(arVar, arVM)); } };

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = 0 };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = 1 };
    typedef void* PtrType;
};

template <class BaseT>
struct SelfUnpacker {
    typedef BaseT* StorageType;
    static __forceinline bool Unpack(const Variable& arSelf, IVirtualMachine& arVM, StorageType& arOut)
    {
        arOut = TypeTraits<BaseT*>::ExtractFromVariable(arSelf, arVM);
        return arOut != 0;
    }
    static __forceinline BaseT* Ptr(StorageType& arVal) { return arVal; }
};

template <>
struct SelfUnpacker<GameScript::RefrOrInventoryObj> {
    typedef GameScript::RefrOrInventoryObj StorageType;
    static __forceinline bool Unpack(const Variable& arSelf, IVirtualMachine&, StorageType& arOut)
    {
        if (arSelf.varType.GetRawType() == TypeInfo::kObject) {
            Object* pObj = arSelf.AsObjectReference().get();
            if (pObj && BSScript_Object_pHandlePolicy->IsType(0x40, pObj->GetHandle())) {
                Object* pObj2 = arSelf.AsObjectReference().get();
                if (pObj2) {
                    VMRefHandle h;
                    VMRefHandle* p = GetRefFromHandle(&h, pObj2->GetHandle());
                    arOut = *reinterpret_cast<const GameScript::RefrOrInventoryObj*>(p);
                }
            }
        }
        return arOut.pRef != 0 || GameScript::IsInContainer(arOut);
    }
    static __forceinline GameScript::RefrOrInventoryObj* Ptr(StorageType& arVal) { return &arVal; }
};


template <class BaseT, class RetT>
class NativeFunction0 {
public:
    struct DummyStruct {};
    typedef RetT (*StubType)(IVirtualMachine*, unsigned int, typename StubBaseTrait<BaseT>::PtrType);

    template <class R, bool IsStatic, class D>
    struct StubHandler;

    template <class R, class D>
    struct StubHandler<R, false, D> {
        static bool CallStub(Variable& arSelf, StubType apStub, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            bool bResult = true;
            typename SelfUnpacker<BaseT>::StorageType self;
            if (SelfUnpacker<BaseT>::Unpack(arSelf, *apVM, self)) {
                arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, SelfUnpacker<BaseT>::Ptr(self)), *apVM);
            } else {
                bResult = false;
            }
            return bResult;
        }
    };

    template <class R, class D>
    struct StubHandler<R, true, D> {
        static bool CallStub(Variable&, StubType apStub, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, 0), *apVM);
            return true;
        }
    };
};

template bool NativeFunction0<BGSRefCollectionAlias, unsigned int>::StubHandler<unsigned int, false, NativeFunction0<BGSRefCollectionAlias, unsigned int>::DummyStruct>::CallStub(Variable&, unsigned int (*)(IVirtualMachine*, unsigned int, BGSRefCollectionAlias*), Internal::VirtualMachine*, unsigned int, Variable&);


} // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_BGSBGSRefCollectionAliasBindings

// @f4 0x1413b42a0
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_BGSBGSRefCollectionAliasBindings_2 {
// The object the native function is bound to.
struct Self_1413b42a0;
// The object the native function returns.
struct Return_1413b42a0;
// The virtual machine as the native stubs see it; only passed on here.
struct IVirtualMachine_1413b42a0;
struct VirtualMachine_1413b42a0;

// src: RTTI
class Actor;
struct Variable_14139e0e0;
struct IVirtualMachine_14139e0e0;

// The unit's script variable and virtual machine interface types; only named here.
struct Variable;
struct IVirtualMachine;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// A script variable's type word.
struct TypeInfo_1413b42a0
{
	uint64_t uData;  // 00
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_1413b42a0
{
	~Variable_1413b42a0() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_1413b42a0& operator=(Variable_1413b42a0&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_1413b42a0 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* BSScript_TypeTraits_BGSRefCollectionAlias_ExtractFromVariable(const Variable_14139e0e0& apVariable, IVirtualMachine_14139e0e0& apVM);

// Builds the script variable for a native object, bound through the virtual machine.
Variable BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSBGSRefCollectionAliasBindings(const void* form, IVirtualMachine* vm);

// The same builder as this function sees it: the script variable is written to apResult.
typedef void* (*CreateVariable_1413b42a0)(void* apResult, void* apValue, void* apVM);

// Resolves the bound object, calls the native stub on it with the one argument and stores the
// result in arRetValue. Returns false when the object cannot be resolved.
bool BSScript_NativeFunction1_StubHandler_CallStub_BGSBGSRefCollectionAliasBindings_2(Variable_1413b42a0& arSelf,
	Return_1413b42a0* (*apStub)(IVirtualMachine_1413b42a0*, unsigned int, Self_1413b42a0*, unsigned int), unsigned int p1,
	VirtualMachine_1413b42a0* apVM, unsigned int auiStackID, Variable_1413b42a0& arRetValue)
{
	Self_1413b42a0* pSelf = reinterpret_cast<Self_1413b42a0*>(BSScript_TypeTraits_BGSRefCollectionAlias_ExtractFromVariable(*reinterpret_cast<const Variable_14139e0e0*>(&arSelf), *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM)));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_1413b42a0 kResult;
		reinterpret_cast<CreateVariable_1413b42a0>(&BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSBGSRefCollectionAliasBindings)(&kResult, apStub(reinterpret_cast<IVirtualMachine_1413b42a0*>(apVM), auiStackID, pSelf, p1), apVM);
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_BGSBGSRefCollectionAliasBindings_2
