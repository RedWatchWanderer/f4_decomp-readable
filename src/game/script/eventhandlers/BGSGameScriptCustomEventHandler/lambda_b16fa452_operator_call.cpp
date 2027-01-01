// src: PC_PDB_2019 0x141314cf0
// <lambda_b16fa4520795ed57f0ded420c2daaa9d>::operator() of BGSGameScriptCustomEventHandler.cpp: for one target
// object, finds the event's remote handler function in the object's script type chain, casts the sender to the
// handler's first parameter type, then calls the handler on the target.
#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include <intrin.h>
#include <new>
#include <memory>
#include "types/ScrapHeap.h"


// Allocates from the calling thread's scrap heap.
template <class T>
class BSTThreadScrapSTLAllocator : public std::allocator<T> {
public:
    template <class U> struct rebind { typedef BSTThreadScrapSTLAllocator<U> other; };
    BSTThreadScrapSTLAllocator() {}
    template <class U> BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&) {}
    T* allocate(size_t count) { return static_cast<T*>(MemoryManager::Instance().GetThreadScrapHeap()->Allocate(count * sizeof(T), 8)); }
    void deallocate(T* memory, size_t) { MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(memory); }
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* object) { object->IncRef(); }
    static void Release(T* object) { object->Release(); }
};

template <class T, template <class> class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* object) : pPtr(object) { if (object) RefCountPolicy<T>::Acquire(object); }
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(0)
    {
        if (other.pPtr) {
            pPtr = other.pPtr;
            RefCountPolicy<T>::Acquire(pPtr);
        }
    }
    ~BSTSmartPointer()
    {
        T* object = pPtr;
        if (object)
            RefCountPolicy<T>::Release(object);
    }
    BSTSmartPointer& operator=(T* object)
    {
        if (object != pPtr) {
            T* old = pPtr;
            pPtr = object;
            if (object)
                RefCountPolicy<T>::Acquire(object);
            if (old)
                RefCountPolicy<T>::Release(old);
        }
        return *this;
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* object = other.pPtr;
        if (object != pPtr) {
            T* old = pPtr;
            if (object)
                RefCountPolicy<T>::Acquire(object);
            pPtr = object;
            if (old)
                RefCountPolicy<T>::Release(old);
        }
        return *this;
    }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

namespace BSScript {

class ObjectTypeInfo;
class Object;
class IVirtualMachine;

class Variable {
public:
    Variable() : pType(0), pValue(0) {}
    ~Variable() { Cleanup(); }
    Variable& operator=(const Variable& other) { Assign(other); return *this; }
    void FromObject(const BSTSmartPointer<Object>& object, const BSTSmartPointer<ObjectTypeInfo>& type);
    void Assign(const Variable& other);
    void Cleanup();

    void* pType;    // 0x00
    void* pValue;   // 0x08
};

template <class T>
class ArrayWrapper : public Variable {
public:
    template <class Allocator> void ReplaceArray(const BSTArray<T, Allocator>& source, IVirtualMachine& vm);
};

class ObjectTypeInfo {
public:
    virtual ~ObjectTypeInfo();
    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    void Release() { if (_InterlockedDecrement(&uiRefCount) == 0) delete this; }
    bool GetStateFunction(const BSFixedString& stateName, const BSFixedString& functionName,
                          BSTSmartPointer<class IFunction>& function, bool searchParents) const;

    ObjectTypeInfo* GetParent() const { return pParentTypeInfo.pPtr; }

    long uiRefCount;                              // 0x08
    BSFixedString sName;                          // 0x10
    BSTSmartPointer<ObjectTypeInfo> pParentTypeInfo;     // 0x18
};

class TypeInfo {
public:
    TypeInfo() { pComplexType = 0; eRawType = 0; }
    ObjectTypeInfo* GetObjectTypeInfo() const;

    union {
        uint32_t eRawType;
        ObjectTypeInfo* pComplexType;
    };   // 0x00
};

class IFunction {
public:
    virtual ~IFunction();
    virtual const BSFixedString& GetName() const;
    virtual const BSFixedString& GetObjectTypeName() const;
    virtual const BSFixedString& GetStateName() const;
    virtual TypeInfo GetReturnType() const;
    virtual uint32_t GetParamCount() const;
    virtual void GetParam(uint32_t index, BSFixedString& name, TypeInfo& type) const;

    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    void Release() { if (_InterlockedDecrement(&uiRefCount) == 0) delete this; }

    long uiRefCount;   // 0x08
};

class Object {
public:
    ~Object();
    uint32_t DecRef();
    void IncRef();
    void Release() { if (DecRef() == 0) delete this; }
    void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    uint32_t uiFlags;                        // 0x00
    BSTSmartPointer<ObjectTypeInfo> spType;  // 0x08
};

class IStackCallbackFunctor {
public:
    virtual ~IStackCallbackFunctor();
    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    void Release() { if (_InterlockedDecrement(&uiRefCount) == 0) delete this; }

    long uiRefCount;   // 0x08
};

// The callable a std::function<bool(BSScrapArray<Variable>&)> holds (std::_Func_base): its five virtual slots.
class ArgumentCallableBase {
public:
    virtual ArgumentCallableBase* _Copy(void* where) = 0;                 // 0x00
    virtual ArgumentCallableBase* _Move(void* where) = 0;                 // 0x08
    virtual bool _Do_call(BSScrapArray<Variable>& arguments) = 0;         // 0x10
    virtual const void* _Target_type() const = 0;                         // 0x18
    virtual void _Delete_this(bool deallocate) = 0;                       // 0x20
};

// std::function<bool(BSScrapArray<Variable>&)>: three pointers of in-place storage, then the callable.
struct ArgumentFunction {
    explicit ArgumentFunction(ArgumentCallableBase* apImpl) : pImpl(apImpl) {}
    ~ArgumentFunction()
    {
        if (pImpl) {
            pImpl->_Delete_this(pImpl != reinterpret_cast<ArgumentCallableBase*>(this));
            pImpl = 0;
        }
    }

    void* space[3];                 // 0x00
    ArgumentCallableBase* pImpl;    // 0x18
};

class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
    virtual void SetLoader(); virtual void SetLinkedCallback(); virtual void Update(); virtual void UpdateTasklets(); virtual void SetOverstressed();
    virtual void IsCompletelyFrozen(); virtual void RegisterObjectType(); virtual void Unk08(); virtual void Unk09(); virtual void Unk0A();
    virtual void Unk0B(); virtual void GetTypeIDForScriptObject(); virtual void GetScriptObjectsWithATypeID(); virtual void GetParentNativeType(); virtual void TypeIsValid();
    virtual void ReloadType(); virtual void TasksToJobs(); virtual void CalculateFullReloadList(); virtual void GetScriptStructType(); virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes(); virtual void Unk16(); virtual void Unk17(); virtual void CreateStruct(); virtual void Unk19();
    virtual void Unk1A(); virtual void BindNativeMethod(); virtual void Unk1C(); virtual void Unk1D(); virtual void ForEachBoundObject();
    virtual void FindBoundObject(); virtual void MoveBoundObjects(); virtual void ResetAllBoundObjects();
    virtual bool CastObject(const BSTSmartPointer<Object>& object, const BSTSmartPointer<ObjectTypeInfo>& type,
                            BSTSmartPointer<Object>& castedObject);   // 0x110
    virtual void SetPropertyValue(); virtual void GetPropertyValue(); virtual void Unk25(); virtual void Unk26(); virtual void HandleImplementsEvent();
    virtual void AddEventRelay(); virtual void RemoveEventRelay(); virtual void RemoveAllEventRelays(); virtual void SendEvent(); virtual void DispatchStaticCall();
    virtual bool DispatchMethodCall(const BSTSmartPointer<Object>& object, const BSFixedString& functionName,
                                    const ArgumentFunction& arguments,
                                    BSTSmartPointer<IStackCallbackFunctor>& callback);   // 0x168
};

}  // namespace BSScript

using namespace BSScript;

template <class T, uint32_t N> class FixedLengthMemoryManagementPol {
public:
    char cBuffer[N];   // 0x000
};

template <class T, uint32_t N, class Pol>
class BSStringT : public Pol {
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    const T* QString() const { return pString ? pString : ""; }

    T* pString;        // 0x400
    uint16_t sLen;     // 0x408
    uint16_t sMaxLen;  // 0x40A
};

typedef BSStringT<char, 1024, FixedLengthMemoryManagementPol<char, 1024> > BSString1024;
extern "C" int BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(BSString1024* string, const char* format, ...);   // BSStringT<char,1024,...>::SPrintF
extern "C" const char* BSFixedString_QString(const BSFixedString* string);              // BSFixedString::QString
extern "C" void BSFixedString_ctor(BSFixedString* string);                           // BSFixedString::BSFixedString
extern "C" void BSFixedString_dtor(BSFixedString* string);                           // BSFixedString::~BSFixedString
extern "C" BSFixedString* BSFixedString_operator_shl(BSFixedString* string, const char* text);   // BSFixedString::operator=
extern "C" void BSTSmartPointer_operator_assign_BSScript_BGSGameScriptAnimCallbackMgr(BSTSmartPointer<Object>* pointer, const BSTSmartPointer<Object>* other);   // BSTSmartPointer<Object>::operator=
extern "C" bool BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(BSTArray<Variable, BSScrapArrayAllocator>* array, uint32_t size);   // BSTArray<Variable,BSScrapArrayAllocator>::SetSize
extern BSFixedString sEmptyStateNameC_BGSGameScriptCustomEventHandler;   // sEmptyStateNameC

// The enclosing handler's captures, all by reference.
struct lambda_b16fa4520795ed57f0ded420c2daaa9d {
    unsigned int operator()(const BSTSmartPointer<Object>& apTargetObj) const;

    BSTSmartPointer<ObjectTypeInfo>& prootType;      // 0x00
    const BSFixedString& asEventName;                   // 0x08
    BSFixedString& sfullEventName;                      // 0x10
    IVirtualMachine& arVM;                              // 0x18
    const BSTSmartPointer<Object>& apEventSource;           // 0x20
    BSTSmartPointer<Object>& pcastedEventSource;           // 0x28
    BSScrapArray<Variable>& aArgsA;                // 0x30
};

enum { kContinue = 1 };

// Stands in for a check the release build compiles out: the game still zeroes the flag word of a conditional
// temporary on entry, which only a temporary inside such a dead condition leaves behind.
static inline bool TraceEnabled() { return false; }
// The vtable of the function-object callable that fills in the remote event's arguments
// (std::_Func_impl of the argument lambda, allocated from the thread's scrap heap).
extern "C" const void* const std_Func_impl_vftable_lambda_b71d28fc[];

// The vtable of the callable base class (std::_Func_base), which its constructor sets first.
extern "C" const void* const std_Func_base_vftable_BSScrapArray[];

// The argument lambda's captures.
struct SetArgumentsLambda {
    BSTSmartPointer<Object>& spCastedSender;            // 0x00
    BSTSmartPointer<ObjectTypeInfo>& spFoundType;       // 0x08
    BSScrapArray<Variable>& rArguments;                 // 0x10
    IVirtualMachine& rVM;                               // 0x18
};

// std::_Callable_obj: the stored lambda.
struct SetArgumentsCallee {
    SetArgumentsCallee(const SetArgumentsLambda& arLambda) : object(arLambda) {}

    SetArgumentsLambda object;                         // 0x00
};

// std::_Func_base: the callable's vtable pointer.
struct ArgumentCallableHeader {
    ArgumentCallableHeader() : pVftable(std_Func_base_vftable_BSScrapArray) {}

    const void* const* pVftable;                       // 0x00
};

// std::_Func_impl up to its own vtable.
struct SetArgumentsCallableHeader : ArgumentCallableHeader {
    SetArgumentsCallableHeader() { pVftable = std_Func_impl_vftable_lambda_b71d28fc; }
};

// That callable: the lambda and the allocator it came from.
struct SetArgumentsCallable : SetArgumentsCallableHeader {
    typedef BSTThreadScrapSTLAllocator<SetArgumentsCallable> Allocator;

    SetArgumentsCallable(const SetArgumentsLambda& arLambda, const Allocator& arAllocator)
        : callee(arLambda), allocator(arAllocator)
    {
    }

    SetArgumentsCallee callee;                         // 0x08
    Allocator allocator;                               // 0x28
};

// src: PC_PDB_2019 0x141314cf0
unsigned int lambda_b16fa4520795ed57f0ded420c2daaa9d::operator()(const BSTSmartPointer<Object>& apTargetObj) const
{
    if (TraceEnabled() && static_cast<bool>(BSTSmartPointer<Object>(apTargetObj))) {
    }
    if (!this->prootType) {
        BSFixedString& sfunctionName = this->sfullEventName;
        BSString1024 sname;
        BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&sname, "::remote_%s", BSFixedString_QString(&this->asEventName));
        BSFixedString_operator_shl(&sfunctionName, sname.QString());

        BSTSmartPointer<ObjectTypeInfo> ptype(apTargetObj->spType);
        BSTSmartPointer<IFunction> pfunction;
        while (ptype && !this->prootType) {
            if (ptype->GetStateFunction(sEmptyStateNameC_BGSGameScriptCustomEventHandler, this->sfullEventName, pfunction, true) && pfunction
                && pfunction->GetParamCount() >= 1) {
                BSFixedString sparamName;
                BSFixedString_ctor(&sparamName);
                {
                    TypeInfo paramType;
                    pfunction->GetParam(0, sparamName, paramType);
                    BSTSmartPointer<ObjectTypeInfo> ppotentialType(paramType.GetObjectTypeInfo());
                    BSTSmartPointer<Object> pcastedObject;
                    if (ppotentialType && this->arVM.CastObject(this->apEventSource, ppotentialType, pcastedObject)
                        && pcastedObject) {
                        this->prootType = ppotentialType;
                        BSTSmartPointer_operator_assign_BSScript_BGSGameScriptAnimCallbackMgr(&this->pcastedEventSource, &pcastedObject);
                    }
                }
                BSFixedString_dtor(&sparamName);
            }
            ptype = ptype->GetParent();
        }
    }

    if (this->prootType) {
        BSTSmartPointer<Object>& spCastedSender = this->pcastedEventSource;
        BSTSmartPointer<ObjectTypeInfo>& spFoundType = this->prootType;
        BSScrapArray<Variable>& rArguments = this->aArgsA;
        IVirtualMachine& rVM = this->arVM;
        SetArgumentsLambda lambda = { spCastedSender, spFoundType, rArguments, rVM };
        SetArgumentsCallable::Allocator allocator = BSTThreadScrapSTLAllocator<void>();
        void* pmemory = allocator.allocate(1);
        ArgumentFunction setArguments(reinterpret_cast<ArgumentCallableBase*>(
            ::new (pmemory) SetArgumentsCallable(lambda, allocator)));
        BSTSmartPointer<IStackCallbackFunctor> callback;
        this->arVM.DispatchMethodCall(apTargetObj, this->sfullEventName, setArguments, callback);
    }
    return kContinue;
}
