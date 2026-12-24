// Functions of game/script/bindings/BGSBGSInstanceNamingRulesBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <new>
#include "BSFixedString.h"
#include "Setting.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <functional>

// @f4 0x1412c7940
namespace ns_GameScript_BindBGSInstanceNamingRulesToScript {
// src: PC_PDB_2019 0x1412c7940

class BGSInstanceNamingRules;
struct BSTSmartPointerIntrusiveRefCount {};

namespace BSScript {

class IVirtualMachine;

} // namespace BSScript

template <class T, class Policy>
class BSTSmartPointer
{
public:
    T* pPtr;
};

namespace BSScript {

template <class T, class R, class A>
class NativeFunction1
{
public:
    NativeFunction1(char const* name, char const* help,
                    void (*fn)(IVirtualMachine*, unsigned int, T*, A),
                    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> const& vm) throw();
};

} // namespace BSScript

extern "C" {
    extern char MemoryManager_Instance_cbuffer[];
    extern unsigned int MemoryManager_Instance_uiinitFence;
    void MemoryManager_UpdateInitState(char*, unsigned int*);
    void GameScript_mem_InstanceNamingRules_MergeWith(BSScript::IVirtualMachine*, unsigned int,
                       BGSInstanceNamingRules*, BGSInstanceNamingRules const*);
}
extern "C" __declspec(thread) unsigned int etMemContextS_2;

struct TlsGuard
{
    unsigned int saved;
    TlsGuard() { saved = etMemContextS_2; etMemContextS_2 = 0x17; }
    ~TlsGuard() { etMemContextS_2 = saved; }
};

namespace GameScript {

void BindBGSInstanceNamingRulesToScript(
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> const& apVM);

} // namespace GameScript

void GameScript::BindBGSInstanceNamingRulesToScript(
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> const& apVM)
{
    TlsGuard guard;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* p = ((MemoryManager*)MemoryManager_Instance_cbuffer)->Allocate(0x58, 0, false);
    typedef BSScript::NativeFunction1<BGSInstanceNamingRules, void,
                                      BGSInstanceNamingRules const*> NFCtor;
    NFCtor* fn;
    if (p)
        fn = new (p) NFCtor("MergeWith", "InstanceNamingRules", GameScript_mem_InstanceNamingRules_MergeWith, apVM);
    else
        fn = 0;

    typedef void (__cdecl *PFN)(void*, void*);
    PFN* vt = *(PFN**)apVM.pPtr;
    vt[0xd8 / 8](apVM.pPtr, fn);
}
}   // namespace ns_GameScript_BindBGSInstanceNamingRulesToScript

// @f4 0x1412c7ad0
namespace ns_BSScript_NativeFunction1_ctor_BGSBGSInstanceNamingRulesBindings {
// src: PC_PDB_2019 0x1412c7ad0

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

class TESForm { public: enum { kTypeID = 0x00 }; };
class BGSKeyword { public: enum { kTypeID = 0x04 }; };
class BGSLocationRefType { public: enum { kTypeID = 0x05 }; };
class BGSComponent { public: enum { kTypeID = 0x08 }; };
class TESFaction { public: enum { kTypeID = 0x0E }; };
class SpellItem { public: enum { kTypeID = 0x19 }; };
class TESAmmo { public: enum { kTypeID = 0x2C }; };
class TESNPC { public: enum { kTypeID = 0x2D }; };
class TESLevCharacter { public: enum { kTypeID = 0x2E }; };
class TESFurniture { public: enum { kTypeID = 0x2A }; };
class TESObjectWEAP { public: enum { kTypeID = 0x2B }; };
class TESLevItem { public: enum { kTypeID = 0x38 }; };
class TESWeather { public: enum { kTypeID = 0x39 }; };
class TESObjectCELL { public: enum { kTypeID = 0x3F }; };
class TESObjectREFR { public: enum { kTypeID = 0x40 }; };
class Actor { public: enum { kTypeID = 0x41 }; };
class TESQuest { public: enum { kTypeID = 0x4D }; };
class TESTopic { public: enum { kTypeID = 0x4E }; };
class TESEffectShader { public: enum { kTypeID = 0x57 }; };
class TESLevSpell { public: enum { kTypeID = 0x55 }; };
class BGSListForm { public: enum { kTypeID = 0x5E }; };
class ActorValueInfo { public: enum { kTypeID = 0x62 }; };
class BGSCameraShot { public: enum { kTypeID = 0x63 }; };
class BGSImpactDataSet { public: enum { kTypeID = 0x68 }; };
class BGSEncounterZone { public: enum { kTypeID = 0x6A }; };
class BGSLocation { public: enum { kTypeID = 0x6B }; };
class BGSMessage { public: enum { kTypeID = 0x6C }; };
class BGSOutfit { public: enum { kTypeID = 0x80 }; };
class BGSSoundDescriptorForm { public: enum { kTypeID = 0x84 }; };
class BGSInstanceNamingRules { public: enum { kTypeID = 0x93 }; };
class BGSBaseAlias { public: enum { kTypeID = 0xA0 }; };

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
        kDescTable.pEntries[0].second = GetRawType<Arg0>::Get(apVM);
    }

    virtual ~NativeFunction1();

protected:
    StubType pStub;
};

template NativeFunction1<BGSInstanceNamingRules, void, const BGSInstanceNamingRules*>::NativeFunction1(
    const char*,
    const char*,
    void (*)(IVirtualMachine*, uint32_t, BGSInstanceNamingRules*, const BGSInstanceNamingRules*),
    const BSTSmartPointer<IVirtualMachine>&);

} // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_ctor_BGSBGSInstanceNamingRulesBindings

// @f4 0x1412c8170
namespace ns_BSScript_TypeTraits_BGSInstanceNamingRules_QTypeInfo {
struct _1412c8170_TypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _1412c8170_TypePtr {
    _1412c8170_TypeInfo* ptr;
    _1412c8170_TypePtr() : ptr(0) {}
    ~_1412c8170_TypePtr() {
        _1412c8170_TypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct _1412c8170_VM {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, _1412c8170_TypeInfo** out);
};

struct _1412c8170_VarType {
    uint32_t raw;
    uint32_t pad;
};

extern "C" _1412c8170_VarType* BSScript_TypeInfo_ctor_BSScriptTypeInfo(_1412c8170_VarType* out, _1412c8170_TypePtr* ptr, bool arr);

// Resolves script object type 0x93 with fallback to raw type 1.
// src: reasoned name
_1412c8170_VarType* ResolveScriptVarType(_1412c8170_VarType* out, _1412c8170_VM* vm) {
    _1412c8170_TypePtr tp;
    _1412c8170_VarType tmp;
    _1412c8170_VarType def;
    _1412c8170_VarType* p;
    if (vm->ResolveType(0x93, &tp.ptr)) {
        p = BSScript_TypeInfo_ctor_BSScriptTypeInfo(&tmp, &tp, false);
    } else {
        *(uint64_t*)&def = 0;
        def.raw = 1;
        p = &def;
    }
    *out = *p;
    return out;
}
}   // namespace ns_BSScript_TypeTraits_BGSInstanceNamingRules_QTypeInfo
