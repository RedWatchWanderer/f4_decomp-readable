// Functions of bsscript/BSScriptLinkerProcessor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include "BSFixedString.h"

// @f4 0x14279b1b0
namespace ns_BSScript_LinkerProcessor_ConvertPropertyGroupData {
class BSFixedString {
public:
    BSFixedString(const BSFixedString& rhs);
    ~BSFixedString();
    static const BSFixedString& QEmptyString();
    const char* pString;
};
void* AllocateDefaultAlignedBytes(size_t auiBytes);
// Placeholders: the shared header does not declare these members yet.
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apAllocator);
extern void BSTArrayBase_ctor(BSTArrayBase* apBase);
extern bool BSTArrayBase_SetAllocSize(BSTArrayBase* apBase, const BSTArrayBase::IAllocatorFunctor& arFunctor, uint32_t auiOldCapacity, uint32_t auiNewCapacity, uint32_t auiItemSize);
extern const BSFixedString sUngroupedPropertyGroupNameC_BSScriptLinkerProcessor;
template <class T>
struct BSScrapArray {
    const T* begin() const
    {
        const T* first = 0;
        if (base.size)
            first = static_cast<const T*>(alloc.data);
        return first;
    }
    const T* end() const { return base.size ? static_cast<const T*>(alloc.data) + base.size : 0; }
    BSScrapArrayAllocator alloc;
    BSTArrayBase base;
};
struct BSTObjectArenaScrapAllocBase {
    BSTObjectArenaScrapAllocBase();
    void* pScrapHeap;
};
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
    void* Allocate(unsigned int auiSize) const;
};
template <class Key, class Value, class Entry, class Alloc, int NodeBytes, int Flags>
class BSTBTreePolicy {
public:
    struct Node {
        Key keys[6];
        Node* children[7];
        uint32_t uiCount;
    };
    BSTBTreePolicy() : uiSize(0), uiMaxKeys(6), pRoot(0), pFree(0)
    {
        Node* node = static_cast<Node*>(alloc.Allocate(NodeBytes));
        node->uiCount = 0;
        node->children[0] = 0;
        pRoot = node;
    }
    ~BSTBTreePolicy();
    Alloc alloc;
    uint32_t uiSize;
    uint32_t uiMaxKeys;
    Node* pRoot;
    void* pFree;
};
template <class T>
struct BSTScrapSet {
    struct Entry {
        T key;
    };
    typedef BSTBTreePolicy<T, T, Entry, BSTObjectArenaScrapAlloc, 128, 0> Policy;
};
namespace BSScript {
    class ObjectTypeInfo;
    class IObjectProcessor {
    public:
        virtual ~IObjectProcessor();
    };
    class PropertyGroupInfo {
    public:
        PropertyGroupInfo(const BSFixedString& arName, const BSFixedString& arDocString) :
            iRefCount(0), sGroupName(arName), sDocString(arDocString), uiUserFlags(0)
        {
            BSTArrayHeapAllocator_ctor(&PropertyNamesAlloc);
            BSTArrayBase_ctor(&PropertyNamesBase);
        }
        ~PropertyGroupInfo();
        void* operator new(size_t auiBytes) { return AllocateDefaultAlignedBytes(auiBytes); }
        void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
        volatile long iRefCount;
        BSFixedString sGroupName;
        BSFixedString sDocString;
        uint32_t uiUserFlags;
        BSTArrayHeapAllocator PropertyNamesAlloc;
        BSTArrayBase PropertyNamesBase;
    };
    template <class T>
    class BSTSmartPointer {
    public:
        BSTSmartPointer() : pObject(0) {}
        BSTSmartPointer(const BSTSmartPointer& arOther) : pObject(arOther.pObject)
        {
            if (pObject)
                _InterlockedIncrement(&pObject->iRefCount);
        }
        ~BSTSmartPointer() { Release(pObject); }
        BSTSmartPointer& operator=(T* apObject)
        {
            T* old = pObject;
            if (apObject != old) {
                if (apObject)
                    _InterlockedIncrement(&apObject->iRefCount);
                pObject = apObject;
                Release(old);
            }
            return *this;
        }
        static void Release(T* apObject)
        {
            if (apObject && _InterlockedDecrement(&apObject->iRefCount) == 0)
                delete apObject;
        }
        T* pObject;
    };
    struct BSTScatterTableBaseStub {
        uint32_t unk00;
        uint32_t uiCapacity;
        uint32_t uiFree;
        uint32_t uiLastFree;
        void* pSentinel;
        void* pAllocator;
        void* pEntries;
    };
    struct BSTScrapHashMapStub {
        uint64_t unk00;
        BSTScatterTableBaseStub table;
    };
    enum ForEachResult { Stop = 0, Continue = 1 };
    namespace UnlinkedTypes {
        struct PropertyGroup;
        struct DebugInfo {
            int64_t ModificationTime;
            BSScrapArray<void*> unk08;
            BSScrapArray<PropertyGroup*> PropertyGroups;
            BSScrapArray<void*> unk48;
        };
        struct Object {
            BSFixedString sSourceFilename;
            int64_t CompilationTime;
            BSFixedString sUsername;
            BSFixedString sComputerName;
            bool bHasDebugInfo;
            DebugInfo ObjDebugInfo;
        };
    }
    namespace Internal {
        struct LinkedType {
            BSFixedString sName;
            void* pParentTypeInfo;
            BSTScrapHashMapStub UserFlagCrossRef;
            BSFixedString sDocString;
            BSTScrapHashMapStub VariablesTypes;
            BSTScrapHashMapStub VariablesFlags;
            BSTScrapHashMapStub VariableConst;
            BSTScrapHashMapStub VariableOrder;
            BSTScrapHashMapStub Properties;
            BSTScrapHashMapStub StaticFunctions;
            BSTScrapHashMapStub EmptyState;
            BSTScrapHashMapStub States;
            BSScrapArray<BSTSmartPointer<PropertyGroupInfo> > PropertyGroupsA;
        };
    }
    class LinkerProcessor : public IObjectProcessor {
    public:
        void ConvertPropertyGroupData(const UnlinkedTypes::Object& aUnlinkedClass, Internal::LinkedType& arObjectTypeInfo);
    };
}
typedef BSTScrapSet<BSFixedString>::Policy ScrapSetPolicy;
// Captures of the three lambdas of this function, called through their placeholders.
struct CollectPropertiesClosure {
    ScrapSetPolicy* pUngroupedProperties;
};
struct ConvertGroupClosure {
    BSScript::BSTSmartPointer<BSScript::PropertyGroupInfo>* pUngroupedGroup;
    BSScript::Internal::LinkedType* pObjectTypeInfo;
    ScrapSetPolicy* pUngroupedProperties;
    BSScript::LinkerProcessor* pProcessor;
    const BSScript::UnlinkedTypes::Object* pUnlinkedClass;
};
struct AddUngroupedClosure {
    BSScript::BSTSmartPointer<BSScript::PropertyGroupInfo>* pUngroupedGroup;
    BSScript::LinkerProcessor* pProcessor;
    const BSScript::UnlinkedTypes::Object* pUnlinkedClass;
};
struct AddUngroupedShim {
    AddUngroupedClosure* pFunctor;
};
extern void BSTScatterTableBase_ForEachImpl_lambda_3b524572(BSScript::BSTScatterTableBaseStub* apTable, CollectPropertiesClosure* apFunctor);
extern BSScript::ForEachResult lambda_d986a7f5_operator_call(ConvertGroupClosure* apClosure, BSScript::UnlinkedTypes::PropertyGroup* apCurInfo);
extern BSScript::ForEachResult lambda_3798780a_operator_call(AddUngroupedClosure* apClosure, const BSFixedString& arName);
extern BSScript::ForEachResult BSTBTreePolicy_IterateNode_BSScriptLinkerProcessor(ScrapSetPolicy::Node* apNode, AddUngroupedShim& arShim);
// src: PC_PDB_2019 0x14279b1b0
void BSScript::LinkerProcessor::ConvertPropertyGroupData(const UnlinkedTypes::Object& aUnlinkedClass, Internal::LinkedType& arObjectTypeInfo)
{
    if (aUnlinkedClass.bHasDebugInfo && aUnlinkedClass.ObjDebugInfo.PropertyGroups.base.size > 0) {
        ScrapSetPolicy ungroupedProperties;
        CollectPropertiesClosure collect = { &ungroupedProperties };
        BSTScatterTableBase_ForEachImpl_lambda_3b524572(&arObjectTypeInfo.Properties.table, &collect);
        BSScrapArray<BSTSmartPointer<PropertyGroupInfo> >& groups = arObjectTypeInfo.PropertyGroupsA;
        {
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&groups.alloc);
            BSTArrayBase_SetAllocSize(&groups.base, functor, groups.alloc.capacity, aUnlinkedClass.ObjDebugInfo.PropertyGroups.base.size, 8);
        }
        BSTSmartPointer<PropertyGroupInfo> ungroupedGroup;
        ConvertGroupClosure convert = { &ungroupedGroup, &arObjectTypeInfo, &ungroupedProperties, this, &aUnlinkedClass };
        const UnlinkedTypes::PropertyGroup* const* it = aUnlinkedClass.ObjDebugInfo.PropertyGroups.begin();
        const UnlinkedTypes::PropertyGroup* const* end = aUnlinkedClass.ObjDebugInfo.PropertyGroups.end();
        for (; it != end; ++it) {
            if (lambda_d986a7f5_operator_call(&convert, const_cast<UnlinkedTypes::PropertyGroup*>(*it)) != Continue)
                break;
        }
        if (ungroupedProperties.uiSize > 0) {
            if (!ungroupedGroup.pObject) {
                ungroupedGroup = new PropertyGroupInfo(sUngroupedPropertyGroupNameC_BSScriptLinkerProcessor, BSFixedString::QEmptyString());
                BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&groups.alloc);
                uint32_t index = groups.base.AddUninitialized(functor, groups.alloc.capacity, 8);
                if (index != 0xFFFFFFFF) {
                    BSTSmartPointer<PropertyGroupInfo>* slot = static_cast<BSTSmartPointer<PropertyGroupInfo>*>(groups.alloc.data) + index;
                    if (slot)
                        new (slot) BSTSmartPointer<PropertyGroupInfo>(ungroupedGroup);
                }
            }
            AddUngroupedClosure add = { &ungroupedGroup, this, &aUnlinkedClass };
            AddUngroupedShim shim = { &add };
            ScrapSetPolicy::Node* node = ungroupedProperties.pRoot;
            if (node) {
                uint32_t count = node->uiCount;
                if (count) {
                    ScrapSetPolicy::Node** child = node->children;
                    BSFixedString* key = node->keys;
                    for (;;) {
                        if (*child && BSTBTreePolicy_IterateNode_BSScriptLinkerProcessor(*child, shim) != Continue)
                            break;
                        if (lambda_3798780a_operator_call(shim.pFunctor, *key) != Continue)
                            break;
                        ++key;
                        ++child;
                        if (--count == 0) {
                            if (*child)
                                BSTBTreePolicy_IterateNode_BSScriptLinkerProcessor(*child, shim);
                            break;
                        }
                    }
                }
            }
        }
    }
}
}   // namespace ns_BSScript_LinkerProcessor_ConvertPropertyGroupData

// @f4 0x14279bcd0
namespace ns_BSScript_LinkerProcessor_TypeCheckParents {
extern const BSFixedString sEmptyStateNameC_BSScriptLinkerProcessor; // sEmptyStateNameC

namespace BSScript {
class ObjectTypeInfo;
class LinkerProcessor;
struct ParentFunctionCheck;

class ParentTypeRef {
public:
    ParentTypeRef(const ParentTypeRef& other);
    ~ParentTypeRef();
    ObjectTypeInfo* get() const { return ptr; }

private:
    ObjectTypeInfo* ptr;
};

class ObjectTypeInfo {
public:
    enum ParentTraversalOrder { ThisTypeOnly = 2 };
    virtual ~ObjectTypeInfo();
    // ForEachStateFunction specialized for the parent-check visitor.
    int ForEachStateFunction(const BSFixedString&, ParentFunctionCheck&, ParentTraversalOrder) const;

    long refCount;
    BSFixedString sName;
    ParentTypeRef pParentTypeInfo;
};

inline ParentTypeRef::ParentTypeRef(const ParentTypeRef& other) : ptr(0)
{
    if (ObjectTypeInfo* parent = other.get()) {
        _InterlockedIncrement(&parent->refCount);
        ptr = parent;
    }
}

inline ParentTypeRef::~ParentTypeRef()
{
    ObjectTypeInfo* parent = ptr;
    if (parent && !_InterlockedDecrement(&parent->refCount))
        delete parent;
}

class LinkerProcessor {
protected:
    bool TypeCheckParents(const ObjectTypeInfo& aObjectType);
};

struct ParentFunctionCheck {
    LinkerProcessor* processor;
    ParentTypeRef& parent;
    const ObjectTypeInfo& child;
    bool& success;
};
}

// src: PC_PDB_2019 0x14279bcd0
bool BSScript::LinkerProcessor::TypeCheckParents(const ObjectTypeInfo& aObjectType)
{
    bool bsuccess = true;
    ParentTypeRef pparent(aObjectType.pParentTypeInfo);
    if (pparent.get()) {
        ParentFunctionCheck check = { this, pparent, aObjectType, bsuccess };
        aObjectType.ForEachStateFunction(sEmptyStateNameC_BSScriptLinkerProcessor, check, ObjectTypeInfo::ThisTypeOnly);
    }
    return bsuccess;
}
}   // namespace ns_BSScript_LinkerProcessor_TypeCheckParents

// @f4 0x14279bdb0
namespace ns_BSScript_LinkerProcessor_InheritedFunctionMatch {
class BSFixedString
{
public:
    const char* m_pData;
};

extern "C" const BSFixedString sEmptyStateNameC_BSScriptLinkerProcessor;

struct BSIntrusiveRefCounted
{
    volatile long m_uiRefCount;

    void IncRef()
    {
        _InterlockedIncrement(&m_uiRefCount);
    }

    long DecRef()
    {
        return _InterlockedDecrement(&m_uiRefCount);
    }
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <typename T>
    static void Acquire(T* apObject)
    {
        if (apObject)
        {
            apObject->IncRef();
        }
    }

    template <typename T>
    static void Release(T* apObject)
    {
        if (apObject && apObject->DecRef() == 0)
        {
            delete apObject;
        }
    }
};

template <typename T, typename RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* m_pObject;

    BSTSmartPointer() : m_pObject(0) {}
    BSTSmartPointer(T* apObject) : m_pObject(apObject)
    {
        RefCount::Acquire(m_pObject);
    }
    BSTSmartPointer(const BSTSmartPointer& arOther) : m_pObject(arOther.m_pObject)
    {
        RefCount::Acquire(m_pObject);
    }
    ~BSTSmartPointer()
    {
        RefCount::Release(m_pObject);
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        if (m_pObject != arOther.m_pObject)
        {
            T* pOld = m_pObject;
            m_pObject = arOther.m_pObject;
            RefCount::Acquire(m_pObject);
            RefCount::Release(pOld);
        }
        return *this;
    }

    T& operator*() const { return *m_pObject; }
    operator bool() const { return m_pObject != 0; }
};

namespace BSScript
{
    class IFunction : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IFunction();
        virtual const BSFixedString& GetName() const = 0;
    };

    class IComplexType : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IComplexType();
    };

    class ObjectTypeInfo : public IComplexType
    {
    public:
        bool GetStateFunction(
            const BSFixedString& arStateName,
            const BSFixedString& arFuncName,
            BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount>& arOutFunc,
            bool abCheckEmptyState) const;

        BSFixedString sName;
        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pParentTypeInfo;
    };

    class IObjectProcessor
    {
    public:
        virtual ~IObjectProcessor();
    };

    class LinkerProcessor : public IObjectProcessor
    {
    protected:
        bool InheritedFunctionMatch(
            const IFunction& aFunc,
            const ObjectTypeInfo& aObjectTypeInfo,
            bool abMustExist);

        bool FunctionSignaturesMatch(
            const IFunction& aFunc1,
            const IFunction& aFunc2);
    };
}

// src: PC_PDB_2019 0x14279bdb0
bool BSScript::LinkerProcessor::InheritedFunctionMatch(
    const IFunction& aFunc,
    const ObjectTypeInfo& aObjectTypeInfo,
    bool abMustExist)
{
    bool bFound = false;
    bool bMatch = false;

    BSTSmartPointer<IFunction> potherFunc;
    BSTSmartPointer<ObjectTypeInfo> pParent;
    if (aObjectTypeInfo.GetStateFunction(sEmptyStateNameC_BSScriptLinkerProcessor, aFunc.GetName(), potherFunc, true))
    {
        bFound = true;
        bMatch = potherFunc && FunctionSignaturesMatch(aFunc, *potherFunc);
    }

    pParent = aObjectTypeInfo.pParentTypeInfo;
    if (!bFound && pParent)
    {
        bFound = bMatch = InheritedFunctionMatch(aFunc, *pParent, abMustExist);
    }

    if (abMustExist)
    {
        return bFound && bMatch;
    }

    return bFound ? bMatch : true;
}
}   // namespace ns_BSScript_LinkerProcessor_InheritedFunctionMatch

// @f4 0x14279bee0
namespace ns_BSScript_LinkerProcessor_FunctionSignaturesMatch {
struct String;

class BSFixedString
{
public:
    ~BSFixedString();
    void* data;
};

struct Ident
{
    uint64_t value;
};

union Slot
{
    uint64_t all;
    uint32_t low;
};

struct Comparable
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual Ident* unk20(void* out) = 0;
    virtual uint32_t unk28() = 0;
    virtual void unk30(uint32_t index, BSFixedString* key, uint32_t* out) = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual bool unk48() = 0;
};

extern "C" void BSFixedString_ctor_void(String*);

bool BSScript_LinkerProcessor_FunctionSignaturesMatch(void* unused, Comparable* first, Comparable* second)
{
    Slot slotFirst;
    Slot slotSecond;
    Ident* identSecond = second->unk20(&slotFirst);
    Ident* identFirst = first->unk20(&slotSecond);

    bool same = (identSecond->value == identFirst->value)
             && (first->unk48() == second->unk48())
             && (first->unk28() == second->unk28());

    for (uint32_t index = 0; same && index < first->unk28(); ++index)
    {
        BSFixedString key;
        BSFixedString_ctor_void(reinterpret_cast<String*>(&key));

        slotFirst.all = 0;
        slotSecond.all = 0;
        slotFirst.low = 0;
        slotSecond.low = 0;

        first->unk30(index, &key, &slotFirst.low);
        second->unk30(index, &key, &slotSecond.low);

        same = (slotSecond.all == slotFirst.all);
    }

    return same;
}
}   // namespace ns_BSScript_LinkerProcessor_FunctionSignaturesMatch

// @f4 0x14279d610
namespace ns_lambda_61338f74_operator_call {
// <lambda_61338f74f586bda617c214665a009445>::operator() in BSScript::LinkerProcessor (BSScriptLinkerProcessor.cpp):
// the per-function callback while linking an object's functions. Converts the unlinked function (empty state); on
// failure posts an error naming the function and object (kError) and clears the shared result flag; when the
// result is still good and a function was built, inserts it into the type's function map (hash, SetAt, rehash and
// retry until it fits). Always continues the walk.
// No exception frame in the game: builds without /EHsc.
// Q14: CachedErrorMessageImpl<lambda_1b434c7e9dc9658fa97fc97f1aa10ffe>'s vtable cannot bind by name (VC2012 lambda
// hashes depend on the source path), so a novtable stand-in installs extern BSScript_Internal_CachedErrorMessageImpl_lambda_1b434c7e_vftable as the vptr (user OK 2026-12-03).
// The lambda itself is written as a closure struct with a FUN_ placeholder member for the same reason.

namespace BSStringPool {
class Entry;
}

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer() {
        T* p = ptr;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0)
            delete p;
    }
    operator bool() const { return ptr != 0; }
private:
    T* ptr;
};

template <class Key, class T>
class BSTScrapHashMap;

namespace BSScript {
class ErrorLogger {
public:
    enum Severity { kInfo = 0, kWarning, kError, kFatal };

    template <class T>
    void PostError(const T& arFunctor, Severity aeSeverity);

private:
    void PostCachedError(const class ICachedErrorMessage& arError, Severity aeSeverity);
};

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMessage(BSFixedString& arMessage) const = 0;
};

namespace Internal {
template <class T>
class __declspec(novtable) CachedErrorMessageVtable : public ICachedErrorMessage {
protected:
    // Q14: stand-in vptr store for the lambda-named vtable (see file header)
    CachedErrorMessageVtable() { *reinterpret_cast<const void* const**>(this) = T::Vtable(); }
};

template <class T>
class __declspec(novtable) CachedErrorMessageImpl : public CachedErrorMessageVtable<T> {
public:
    CachedErrorMessageImpl(const T& arFunctor) : rFunctor(arFunctor) {}
    virtual void GetErrorMessage(BSFixedString& arMessage) const;

    const T& rFunctor;                     // 08
    mutable BSFixedString sCachedMessage;  // 10
};
}

template <class T>
inline void ErrorLogger::PostError(const T& arFunctor, Severity aeSeverity) {
    PostCachedError(Internal::CachedErrorMessageImpl<T>(arFunctor), aeSeverity);
}

class IFunction {
public:
    virtual ~IFunction();
    volatile long uiRefCount;   // 08
};

namespace UnlinkedTypes {
struct Object;
class Function;
}

class IObjectProcessor {
public:
    virtual ~IObjectProcessor();
};

class LinkerProcessor : public IObjectProcessor {
    friend struct ConvertFunctionClosure;
protected:
    bool ConvertFunction(const UnlinkedTypes::Object& arObject, UnlinkedTypes::Function& arFunction, const BSFixedString& arFunctionName,
                         const BSFixedString& arStateName, const BSTScrapHashMap<BSFixedString, unsigned int>* apPropertyMap,
                         BSTSmartPointer<IFunction>& arConvertedFunction);

    void* pVM;                     // 08
    ErrorLogger& rErrorHandler;    // 10
};

// BSTScatterTableKernel<...BSFixedString -> BSTSmartPointer<IFunction>...> stand-in: the SetAt/Rehash instantiations
// bind as placeholders.
struct FunctionMapEntry;
struct NoOpPreviousValueFunctor {};
class FunctionMap_14279d610 {
public:
    bool BSTScatterTableKernel_SetAt_BSScriptLinkerProcessor_2(FunctionMapEntry* apEntries, unsigned int auiHash, const BSFixedString& arKey,
                       const BSTSmartPointer<IFunction>& arValue, NoOpPreviousValueFunctor& arFunctor);   // SetAt
    void BSTScatterTableBase_Rehash_BSScriptLinkerProcessor_2();   // Rehash

    static unsigned int CalculateHash(const BSFixedString& arKey) {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, reinterpret_cast<unsigned __int64>(arKey.pData), 0);
        return uiCRC;
    }

    void Insert(const BSFixedString& arKey, const BSTSmartPointer<IFunction>& arValue) {
        const unsigned int uiHash = CalculateHash(arKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!BSTScatterTableKernel_SetAt_BSScriptLinkerProcessor_2(pEntries, uiHash, arKey, arValue, kFunctor))
            BSTScatterTableBase_Rehash_BSScriptLinkerProcessor_2();
    }

    char pad00[0x20];
    FunctionMapEntry* pEntries;   // 20
};

class ObjectTypeInfo {
public:
    char pad00[0x140];
    FunctionMap_14279d610 FunctionMap;   // 140
};
}

extern BSFixedString sEmptyStateNameC_BSScriptLinkerProcessor;   // sEmptyStateNameC
extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_1b434c7e_vftable[];   // vtable of CachedErrorMessageImpl<lambda_1b434c7e9dc9658fa97fc97f1aa10ffe>

namespace BSScript {
// the error lambda's closure: [&arFunctionName, &arObject]
struct ConvertFunctionErrorClosure {
    ConvertFunctionErrorClosure(const BSFixedString& arName, const UnlinkedTypes::Object& arObj) : arFunctionName(arName), arObject(arObj) {}
    static const void* const* Vtable() { return BSScript_Internal_CachedErrorMessageImpl_lambda_1b434c7e_vftable; }

    const BSFixedString& arFunctionName;
    const UnlinkedTypes::Object& arObject;
};

enum ForEachResult { kStop = 0, kContinue = 1 };

// the per-function lambda's closure: [this, &arObject, &bResult, &arTypeInfo]
struct ConvertFunctionClosure {
    LinkerProcessor* pThis;
    const UnlinkedTypes::Object& arObject;
    bool& bResult;
    ObjectTypeInfo& arTypeInfo;

    ForEachResult lambda_61338f74_operator_call(const BSFixedString& arFunctionName, UnlinkedTypes::Function& arFunction) const;
};
}

// src: PC_PDB_2019 0x14279d610
BSScript::ForEachResult BSScript::ConvertFunctionClosure::lambda_61338f74_operator_call(const BSFixedString& arFunctionName, UnlinkedTypes::Function& arFunction) const {
    BSTSmartPointer<IFunction> spFunction;
    if (!pThis->ConvertFunction(arObject, arFunction, arFunctionName, sEmptyStateNameC_BSScriptLinkerProcessor, 0, spFunction)) {
        pThis->rErrorHandler.PostError(ConvertFunctionErrorClosure(arFunctionName, arObject), ErrorLogger::kError);
        bResult = false;
    }
    if (bResult && spFunction)
        arTypeInfo.FunctionMap.Insert(arFunctionName, spFunction);
    return kContinue;
}
}   // namespace ns_lambda_61338f74_operator_call

// @f4 0x14279dc20
namespace ns_lambda_d986a7f5_operator_call {
// src: PC_PDB_2019
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

    const char* data;
};

// src: PC_PDB_2019
class MemoryManager {
protected:
    static void UpdateInitState(char* buffer, unsigned int* fence);

public:
    static MemoryManager& Get();
    void* Allocate(size_t size, unsigned int alignment, bool aligned);
    void Deallocate(void* allocation, bool aligned);
};

extern char MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::Get() // src: reasoned from lazy initialization
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return reinterpret_cast<MemoryManager&>(MemoryManager_Instance_cbuffer);
}

bool BSTArrayBase_SetAllocSize(BSTArrayBase*, const BSTArrayBase::IAllocatorFunctor&, uint32_t, uint32_t, uint32_t);

namespace BSScript {

// src: reasoned from allocation and insertion
template <class T, class Allocator>
struct PropertyArray {
    Allocator allocator;
    BSTArrayBase header;

    const T* end() const
    {
        return header.size ? static_cast<const T*>(allocator.data) + header.size : nullptr;
    }

    template <class Function>
    void ForEach(Function& function) const
    {
        const T* current = nullptr;
        if (header.size)
            current = static_cast<const T*>(allocator.data);
        const T* end = this->end();

        for (; current != end; ++current) {
            if (function.lambda_ce12eb3e_operator_call(*current) != 1)
                break;
        }
    }

    void Reserve(uint32_t count)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(&allocator);
        BSTArrayBase_SetAllocSize(&header, functor, allocator.capacity, count, sizeof(T));
    }

    void Add(const T& value)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(&allocator);
        const uint32_t index = header.AddUninitialized(functor, allocator.capacity, sizeof(T));
        if (index != UINT32_MAX) {
            T* entry = static_cast<T*>(allocator.data) + index;
            if (entry)
                new (entry) T(value);
        }
    }
};

// src: PC_PDB_2019
class PropertyGroupInfo {
    friend struct ConvertPropertyGroup;
    PropertyGroupInfo(const BSFixedString& name, const BSFixedString& documentation, unsigned int flags);

public:
    ~PropertyGroupInfo();

    static void* operator new(size_t size)
    {
        return MemoryManager::Get().Allocate(size, 0, false);
    }

    static void operator delete(void* allocation)
    {
        MemoryManager::Get().Deallocate(allocation, false);
    }

    void AddRef() { _InterlockedIncrement(&refCount); }

    void Release()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            this->~PropertyGroupInfo();
            operator delete(this);
        }
    }

    long refCount;
    BSFixedString name;
    BSFixedString documentation;
    unsigned int flags;
    PropertyArray<void*, BSTArrayHeapAllocator> properties;
};

// src: reasoned from intrusive ownership of property groups
struct PropertyGroupPtr {
    PropertyGroupInfo* info;

    explicit PropertyGroupPtr(PropertyGroupInfo* value) : info(value)
    {
        if (info)
            info->AddRef();
    }

    PropertyGroupPtr(const PropertyGroupPtr& other) : info(other.info)
    {
        if (other.info)
            other.info->AddRef();
    }

    ~PropertyGroupPtr()
    {
        PropertyGroupInfo* retained = info;
        if (retained)
            retained->Release();
    }

    PropertyGroupPtr& operator=(const PropertyGroupPtr& other)
    {
        PropertyGroupInfo* incoming = other.info;
        PropertyGroupInfo* previous = info;
        if (incoming != previous) {
            if (incoming)
                incoming->AddRef();
            info = incoming;
            if (previous)
                previous->Release();
        }
        return *this;
    }
};

namespace UnlinkedTypes {

// src: PC_PDB_2019
struct PropertyGroupInfo {
    uint64_t unknown00;
    BSFixedString name;
    BSFixedString documentation;
    unsigned int flags;
    PropertyArray<void*, BSScrapArrayAllocator> properties;
};

} // namespace UnlinkedTypes

namespace Internal {

// src: PC_PDB_2019
struct LinkedType {
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
    uint64_t unknown020;
    uint64_t unknown028;
    uint64_t unknown030;
    uint64_t unknown038;
    uint64_t unknown040;
    uint64_t unknown048;
    uint64_t unknown050;
    uint64_t unknown058;
    uint64_t unknown060;
    uint64_t unknown068;
    uint64_t unknown070;
    uint64_t unknown078;
    uint64_t unknown080;
    uint64_t unknown088;
    uint64_t unknown090;
    uint64_t unknown098;
    uint64_t unknown0a0;
    uint64_t unknown0a8;
    uint64_t unknown0b0;
    uint64_t unknown0b8;
    uint64_t unknown0c0;
    uint64_t unknown0c8;
    uint64_t unknown0d0;
    uint64_t unknown0d8;
    uint64_t unknown0e0;
    uint64_t unknown0e8;
    uint64_t unknown0f0;
    uint64_t unknown0f8;
    uint64_t unknown100;
    uint64_t unknown108;
    uint64_t unknown110;
    uint64_t unknown118;
    uint64_t unknown120;
    uint64_t unknown128;
    uint64_t unknown130;
    uint64_t unknown138;
    uint64_t unknown140;
    uint64_t unknown148;
    uint64_t unknown150;
    uint64_t unknown158;
    uint64_t unknown160;
    uint64_t unknown168;
    uint64_t unknown170;
    uint64_t unknown178;
    uint64_t unknown180;
    uint64_t unknown188;
    uint64_t unknown190;
    uint64_t unknown198;
    uint64_t unknown1a0;
    uint64_t unknown1a8;
    uint64_t unknown1b0;
    uint64_t unknown1b8;
    uint64_t unknown1c0;
    PropertyArray<PropertyGroupPtr, BSScrapArrayAllocator> propertyGroups;
};

} // namespace Internal

// src: PC_PDB_2019
class ICachedErrorMessage;
void BSScript_ICachedErrorMessage_dtor(ICachedErrorMessage*);

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    ~ICachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    const void* dispatchTable;
};

// src: PC_PDB_2019
class ErrorLogger {
    enum class Severity : int { Warning = 1 };

    void PostCachedError(const ICachedErrorMessage& message, Severity severity);

public:
    void PostWarning(const ICachedErrorMessage& message)
    {
        PostCachedError(message, Severity::Warning);
    }
};

// src: PC_PDB_2019
class LinkerProcessor {
public:
    uint64_t unknown00;
    uint64_t unknown08;
    ErrorLogger* errorLogger;
};

// src: reasoned from property group error captures
struct EmptyPropertyGroupMessage {
    UnlinkedTypes::PropertyGroupInfo*& group;
    const BSFixedString& objectName;
};

extern const void* BSScript_Internal_CachedErrorMessageImpl_lambda_4d412be8_vftable;

// src: reasoned from cached error dispatch and string storage
struct CachedPropertyGroupMessage {
    ICachedErrorMessage base;
    const EmptyPropertyGroupMessage* formatter;
    BSFixedString text;

    CachedPropertyGroupMessage(const EmptyPropertyGroupMessage& message)
        : formatter(SetFormatter(message))
    {
    }

    const EmptyPropertyGroupMessage* SetFormatter(const EmptyPropertyGroupMessage& message)
    {
        base.dispatchTable = &BSScript_Internal_CachedErrorMessageImpl_lambda_4d412be8_vftable;
        return &message;
    }
};

// src: reasoned from property conversion captures
struct ConvertProperty {
    Internal::LinkedType& linkedType;
    PropertyGroupPtr& newGroupInfo;
    const void* properties;
    LinkerProcessor* const& processor;
    UnlinkedTypes::PropertyGroupInfo*& group;
    const BSFixedString& objectName;

    int lambda_ce12eb3e_operator_call(void* const& entry) const;
};

// src: reasoned from property group conversion captures
struct ConvertPropertyGroup {
    PropertyGroupPtr& ungrouped;
    Internal::LinkedType& linkedType;
    const void* properties;
    LinkerProcessor* processor;
    const BSFixedString& objectName;

    int lambda_d986a7f5_operator_call(UnlinkedTypes::PropertyGroupInfo* apCurInfo) const;
};

} // namespace BSScript

extern const BSFixedString sUngroupedPropertyGroupNameC_BSScriptLinkerProcessor;

// src: PC_PDB_2019 0x14279dc20
int BSScript::ConvertPropertyGroup::lambda_d986a7f5_operator_call(UnlinkedTypes::PropertyGroupInfo* apCurInfo) const
{
    if (apCurInfo) {
        if (apCurInfo->properties.header.size > 0) {
            PropertyGroupPtr pnewGroupInfo(new PropertyGroupInfo(apCurInfo->name, apCurInfo->documentation,
                                                                   apCurInfo->flags));
            pnewGroupInfo.info->properties.Reserve(apCurInfo->properties.header.size);
            if (apCurInfo->name.data == sUngroupedPropertyGroupNameC_BSScriptLinkerProcessor.data)
                ungrouped = pnewGroupInfo;

            ConvertProperty convert = {linkedType, pnewGroupInfo, properties, processor,
                                       apCurInfo, objectName};
            apCurInfo->properties.ForEach(convert);
            linkedType.propertyGroups.Add(pnewGroupInfo);
        } else {
            EmptyPropertyGroupMessage format = {apCurInfo, objectName};
            ErrorLogger* logger = processor->errorLogger;
            CachedPropertyGroupMessage message(format);
            logger->PostWarning(message.base);
        }
    }
    return 1;
}
}   // namespace ns_lambda_d986a7f5_operator_call

// @f4 0x1427a2120
namespace ns_BSTScatterTableBase_KillTable_lambda_0ab67797_bool {
// BSTScatterTableBase<BSFixedString -> UnlinkedTypes::Function*, scrap allocator>::KillTable<lambda> as used by
// BSScript::LinkerProcessor while linking a state's functions: for every used entry the lambda converts the unlinked
// function (posting an error naming function, state and object and clearing the shared result on failure), adds the
// converted function to the linked type while the result is still good, and frees the unlinked function; then the
// entry is emptied. With abFreeMemory the entry block goes back to the scrap heap. The free counts are reset.
// No exception frame in the game: builds without /EHsc.
// Q14: KillTable's own name and CachedErrorMessageImpl<lambda_86f5c4639a23a24428b5166ae9993007>'s vtable carry VC2012
// lambda hashes (they depend on the source path), so the table is a stand-in with a FUN_ placeholder member and a
// novtable stand-in installs extern BSScript_Internal_CachedErrorMessageImpl_lambda_86f5c463_vftable as the vptr (user OK 2026-12-03). The lambda body is __forceinline
// (the game inlines it into KillTable).

namespace BSStringPool {
class Entry;
}

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

class ScrapHeap {
public:
    void Deallocate(void* apMemory);
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer() {
        T* p = ptr;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0)
            delete p;
    }
private:
    T* ptr;
};

template <class Key, class T>
class BSTScrapHashMap;

// objects built with the thread scrap heap keep the heap pointer in the 8 bytes before them
template <class T>
inline void ScrapHeapDelete(T* apObject) {
    apObject->~T();
    ScrapHeap** ppBlock = reinterpret_cast<ScrapHeap**>(apObject) - 1;
    (*ppBlock)->Deallocate(ppBlock);
}

namespace BSScript {
class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMessage(BSFixedString& arMessage) const = 0;
};

namespace Internal {
template <class T>
class __declspec(novtable) CachedErrorMessageVtable : public ICachedErrorMessage {
protected:
    // Q14: stand-in vptr store for the lambda-named vtable (see file header)
    CachedErrorMessageVtable() { *reinterpret_cast<const void* const**>(this) = T::Vtable(); }
};

template <class T>
class __declspec(novtable) CachedErrorMessageImpl : public CachedErrorMessageVtable<T> {
public:
    CachedErrorMessageImpl(const T& arFunctor) : rFunctor(arFunctor) {}
    virtual void GetErrorMessage(BSFixedString& arMessage) const;

    const T& rFunctor;                     // 08
    mutable BSFixedString sCachedMessage;  // 10
};

struct LinkedType {
    char pad00[0xd8];
    char kPropertyMap[0x30];   // d8: BSTScrapHashMap<BSFixedString, unsigned int>
    const BSTScrapHashMap<BSFixedString, unsigned int>* GetPropertyMap() const {
        return reinterpret_cast<const BSTScrapHashMap<BSFixedString, unsigned int>*>(kPropertyMap);
    }
};
}

class ErrorLogger {
public:
    enum Severity { kInfo = 0, kWarning, kError, kFatal };

    template <class T>
    void PostError(const T& arFunctor, Severity aeSeverity) {
        PostCachedError(Internal::CachedErrorMessageImpl<T>(arFunctor), aeSeverity);
    }

private:
    void PostCachedError(const ICachedErrorMessage& arError, Severity aeSeverity);
};

class IFunction {
public:
    virtual ~IFunction();
    volatile long uiRefCount;   // 08
};

namespace UnlinkedTypes {
struct Object;
class Function {
public:
    ~Function();
};
}

class IObjectProcessor {
public:
    virtual ~IObjectProcessor();
};

class LinkerProcessor : public IObjectProcessor {
    friend struct LinkStateFunctionsClosure;
protected:
    bool ConvertFunction(const UnlinkedTypes::Object& arObject, UnlinkedTypes::Function& arFunction, const BSFixedString& arFunctionName,
                         const BSFixedString& arStateName, const BSTScrapHashMap<BSFixedString, unsigned int>* apPropertyMap,
                         BSTSmartPointer<IFunction>& arConvertedFunction);
    bool AddFunction(const BSTSmartPointer<IFunction>& aspFunction, Internal::LinkedType& arType);

    void* pVM;                     // 08
    ErrorLogger& rErrorHandler;    // 10
};
}

extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_86f5c463_vftable[];   // vtable of CachedErrorMessageImpl<lambda_86f5c4639a23a24428b5166ae9993007>

namespace BSScript {
// the conversion-error lambda's closure: [&arFunctionName, &arStateName, &arObject]
struct ConvertStateFunctionErrorClosure {
    ConvertStateFunctionErrorClosure(const BSFixedString& arName, const BSFixedString& arState, const UnlinkedTypes::Object& arObj)
        : arFunctionName(arName), arStateName(arState), arObject(arObj) {}
    static const void* const* Vtable() { return BSScript_Internal_CachedErrorMessageImpl_lambda_86f5c463_vftable; }

    const BSFixedString& arFunctionName;
    const BSFixedString& arStateName;
    const UnlinkedTypes::Object& arObject;
};

// the per-function lambda's closure: [this, &arObject, &arStateName, &arLinkedType, &bResult]
struct LinkStateFunctionsClosure {
    LinkerProcessor* pThis;
    const UnlinkedTypes::Object& arObject;
    const BSFixedString& arStateName;
    Internal::LinkedType& arLinkedType;
    bool& bResult;

    __forceinline void operator()(const BSFixedString& arFunctionName, UnlinkedTypes::Function* apFunction) const {
        if (apFunction) {
            BSTSmartPointer<IFunction> spFunction;
            if (!pThis->ConvertFunction(arObject, *apFunction, arFunctionName, arStateName, arLinkedType.GetPropertyMap(), spFunction)) {
                pThis->rErrorHandler.PostError(ConvertStateFunctionErrorClosure(arFunctionName, arStateName, arObject), ErrorLogger::kError);
                bResult = false;
            }
            if (bResult)
                pThis->AddFunction(spFunction, arLinkedType);
            ScrapHeapDelete(apFunction);
        }
    }
};
}

// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, UnlinkedTypes::Function*, ..., BSTScatterTableScrapAllocator<...>, 8>>
struct FunctionTableEntry {
    BSFixedString kKey;                          // 00
    BSScript::UnlinkedTypes::Function* pValue;   // 08
    FunctionTableEntry* pNext;         // 10
};

class FunctionTable {
public:
    template <class F>
    void BSTScatterTableBase_KillTable_lambda_0ab67797_bool(F& aFunctor, bool abFreeMemory);

    unsigned int uiPad00;                     // 00
    unsigned int uiCapacity;                  // 04
    unsigned int uiFree;                      // 08
    unsigned int uiLastFree;                  // 0c
    FunctionTableEntry* pSentinel;  // 10
    ScrapHeap* pHeap;                         // 18
    FunctionTableEntry* pEntries;   // 20
};

// src: PC_PDB_2019 0x1427a2120 (KillTable<lambda>)
template <>
void FunctionTable::BSTScatterTableBase_KillTable_lambda_0ab67797_bool<BSScript::LinkStateFunctionsClosure>(BSScript::LinkStateFunctionsClosure& aFunctor, bool abFreeMemory) {
    if (pEntries) {
        FunctionTableEntry* pEntry = pEntries;
        for (unsigned int uiCount = uiCapacity; uiCount != 0; ++pEntry) {
            --uiCount;
            if (pEntry->pNext) {
                aFunctor(pEntry->kKey, pEntry->pValue);
                pEntry->pNext = 0;
                pEntry->kKey.~BSFixedString();
            }
        }
        if (abFreeMemory) {
            pHeap->Deallocate(pEntries);
            uiCapacity = 0;
            pEntries = 0;
        }
    } else {
        uiCapacity = 0;
    }
    uiFree = uiCapacity;
    uiLastFree = uiCapacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_lambda_0ab67797_bool

// @f4 0x1427a6a00
namespace ns_BSTScatterTableDefaultKVStorage_dtor_BSScriptLinkerProcessor_2 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

class BSFixedString {
public:
    ~BSFixedString();
    const char* data;
};

namespace BSScript {

class IFunction {
public:
    virtual ~IFunction();
    volatile long refCount;
};

template <class T>
class BSTSmartPointer {
public:
    ~BSTSmartPointer() {
        T* ptr = pPtr;
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            delete ptr;
        }
    }

    T* pPtr;
};

struct PropertyTypeInfo {
    BSFixedString parentObjName;
    BSFixedString propertyName;
    uint64_t type;
    uint64_t pad18;
    BSTSmartPointer<IFunction> getFunction;
    BSTSmartPointer<IFunction> setFunction;
    uint64_t autoVarIndex;
    BSFixedString docString;
};

class ObjectTypeInfo {
public:
    struct PropertyInfo {
        ~PropertyInfo();

        BSFixedString name;
        PropertyTypeInfo info;
    };
};

// src: PC_PDB_2019 0x1427a6a00
ObjectTypeInfo::PropertyInfo::~PropertyInfo() {
}

} // namespace BSScript
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_BSScriptLinkerProcessor_2
