#include <new>
// src: PC_PDB_2019 0x140533770
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <string.h>
#include "types/ScrapHeap.h"

inline const BSFixedString& BSShaderDataEmptyPath()
{
    static BSFixedString empty("");
    return empty;
}

struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr)
            const_cast<BSIntrusiveRefCounted*>(apPtr)->IncRef();
        return apPtr;
    }
};

template <class T, template <class> class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(0)
    {
        if (arspOther.pPtr) {
            T* p = arspOther.pPtr;
            const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(p))->IncRef();
            pPtr = p;
        }
    }
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p && const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(p))->DecRef() == 0)
            p->DeleteThis(1);
    }

    BSTSmartPointer& operator=(T* apOther)
    {
        T* pold = pPtr;
        if (pold != apOther) {
            if (apOther)
                const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apOther))->IncRef();
            pPtr = apOther;
            if (pold && const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(pold))->DecRef() == 0)
                pold->DeleteThis(1);
        }
        return *this;
    }

    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }
    T* GetPtr() const { return pPtr; }

    T* pPtr;
};


namespace BSContainer {
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
    SkipChildren = 2
};
}

class FuncBase
{
public:
    virtual void _Copy();
    virtual void _Move();
    virtual void _Do_call();
    virtual void _Target_type();
    virtual void DeleteThis(bool abDealloc);
};

extern const void* const std_Func_impl_vftable_lambda_de5fa4cf[];

namespace BSScript {
// the first virtual function is the destructor, called with the flag that frees the object
class IFunction : public BSIntrusiveRefCounted
{
public:
    virtual void DeleteThis(unsigned int auiFlags) = 0;
};
class Object;
class ObjectTypeInfo;
}

struct ForEachBoundLambda
{
    BSFixedString* pFunctionName;
    BSTSmartPointer<BSScript::IFunction, BSTSmartPointerIntrusiveRefCount>* pspFunction;
    bool* pbFoundMultiple;
    BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>* pspObject;

    __forceinline ForEachBoundLambda(BSFixedString& aFunctionName,
                                     BSTSmartPointer<BSScript::IFunction, BSTSmartPointerIntrusiveRefCount>& aspFunction,
                                     bool& abMultiple,
                                     BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& aspObject)
        : pFunctionName(&aFunctionName), pspFunction(&aspFunction), pbFoundMultiple(&abMultiple), pspObject(&aspObject)
    {
    }
};

struct __declspec(novtable) ForEachBoundLambdaHead
{
    __forceinline ForEachBoundLambdaHead(const void* const* apVtable) : pVtable(apVtable) {}
    const void* const* pVtable;
};

struct __declspec(novtable) ForEachBoundLambdaImpl : public ForEachBoundLambdaHead
{
    __forceinline ForEachBoundLambdaImpl(const void* const* apVtable, const ForEachBoundLambda& aLambda)
        : ForEachBoundLambdaHead(apVtable), kLambda(aLambda) {}
    ForEachBoundLambda kLambda;
};

class BSTThreadScrapFunctionStub
{
public:
    __forceinline BSTThreadScrapFunctionStub(const ForEachBoundLambda& aLambda)
    {
        void* pMem = MemoryManager::Instance().GetThreadScrapHeap()->Allocate(0x30, 8);
        ForEachBoundLambdaImpl* pObj;
        if (pMem) {
            pObj = static_cast<ForEachBoundLambdaImpl*>(pMem); const void* const** apVt[1] = { &pObj->pVtable }; *apVt[0] = std_Func_impl_vftable_lambda_de5fa4cf; pObj->kLambda = aLambda;
        } else {
            pObj = 0;
        }
        pImpl = reinterpret_cast<FuncBase*>(pObj);
    }

    __forceinline ~BSTThreadScrapFunctionStub()
    {
        if (pImpl)
            pImpl->DeleteThis(pImpl != reinterpret_cast<FuncBase*>(storage));
    }

    unsigned char storage[0x18];
    FuncBase* pImpl;
};

namespace BSScript {

struct IObjectHandlePolicy
{
    virtual ~IObjectHandlePolicy();
    virtual bool HandleIsType(unsigned int auiTypeID, unsigned __int64 ahHandle) const = 0;
    virtual bool GetHandleType(unsigned __int64 ahHandle, unsigned int& aruiTypeID) const = 0;
    virtual bool IsHandleLoaded(unsigned __int64 ahHandle) const = 0;
    virtual bool IsHandleObjectAvailable(unsigned __int64 ahHandle) const = 0;
    virtual bool ShouldAttemptToCleanHandle(unsigned __int64 ahHandle) const = 0;
    virtual unsigned __int64 EmptyHandle() const = 0;
};

class IComplexType : public BSIntrusiveRefCounted
{
public:
    virtual void DeleteThis(unsigned int auiFlags);
    enum RawType { RT_NONE = 0 };
    virtual RawType GetRawType() const = 0;
};

class ObjectTypeInfo : public IComplexType
{
public:
    bool GetStaticFunction(const BSFixedString& asName, BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount>& apFunc, bool abCheckValid) const;
    bool GetStateFunction(const BSFixedString& asState, const BSFixedString& asName, BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount>& apFunc, bool abCheckValid) const;

    BSFixedString sName;                                                            // 0x10
    BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pParentTypeInfo;   // 0x18
    uint8_t unk20[0x38];
};

class Object
{
public:
    unsigned int bConstructed : 1;
    unsigned int bInitialized : 1;
    unsigned int bValid : 1;
    unsigned int uiRemainingPropsToInit : 29;
    BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pType;
    BSFixedString sCurrentState;
    void* pLockStructure;
    unsigned __int64 hHandle;
    unsigned int uiRefCountAndHandleLock;
    uint8_t unknown02C[0x4];
};

class IVirtualMachine : public BSIntrusiveRefCounted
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
    virtual bool GetScriptObjectType(unsigned int auiTypeID, BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& arspObjectTypeInfo) = 0;
    virtual bool GetScriptObjectType(const BSFixedString& arScriptName, BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& arspObjectTypeInfo) = 0;
    virtual void unknown050();
    virtual void unknown058();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void CreateStruct();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void BindNativeMethod();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void ForEachBoundObject(unsigned __int64 ahHandle, const BSTThreadScrapFunctionStub& arFunctor) = 0;
    virtual bool FindBoundObject(unsigned __int64 ahHandle, const char* apScriptName, bool abToLoad, BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& arspObject, bool abFailOnMissing) const = 0;
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void unknown128();
    virtual void unknown130();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void unknown168();
    virtual void unknown170();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual const IObjectHandlePolicy& GetObjectHandlePolicy() const = 0;
    virtual IObjectHandlePolicy& GetObjectHandlePolicy() = 0;
};

} // namespace BSScript

class ConsoleLog
{
public:
    void PrintLine(const char* apFormat, ...);
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

extern const BSFixedString sEmptyStateNameC_TESScriptFunctions_Console;   // the name of the empty state: no text

bool GetFunctionFromPapyrusObject(const BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& apObjType,
                   const BSFixedString& asFunction,
                   BSTSmartPointer<BSScript::IFunction, BSTSmartPointerIntrusiveRefCount>& arpFunction)
{
    // the function of the empty state, in the type of the object or the first of its parents that has it
    arpFunction = 0;
    BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> ptype(apObjType);
    while (ptype.GetPtr() != 0 && arpFunction.GetPtr() == 0) {
        ptype->GetStateFunction(sEmptyStateNameC_TESScriptFunctions_Console, asFunction, arpFunction, true);
        ptype = ptype->pParentTypeInfo.GetPtr();
    }
    return arpFunction.GetPtr() != 0;
}

struct Z0 { ~Z0() {} };

// src: PC_PDB_2019 0x140533770
bool PapyrusStringToFunction(const unsigned __int64 aTargetCObj, const char* const apScriptAndFunctionName, BSScript::IVirtualMachine& arVM,
                   BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& arspObject,
                   BSTSmartPointer<BSScript::IFunction, BSTSmartPointerIntrusiveRefCount>& arspFunction)
{
    bool bResult = false;
    BSFixedString scriptName;
    BSFixedString functionName;

    scriptName = BSShaderDataEmptyPath();
    functionName << apScriptAndFunctionName;

    const char* separator = strchr(apScriptAndFunctionName, '.');
    if (separator) {
        unsigned int length = static_cast<unsigned int>(strlen(apScriptAndFunctionName)) + 1;
        MemoryManager::AutoScrapBuffer buffer(length, 8);
        char* copy = static_cast<char*>(buffer.pPtr);
        strcpy_s(copy, length, apScriptAndFunctionName);
        copy[separator - apScriptAndFunctionName] = '\0';
        scriptName << copy;
        functionName << separator + 1;
    }

    if (aTargetCObj == arVM.GetObjectHandlePolicy().EmptyHandle()) {
        if (scriptName.QLength() == 0) {
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Global function call must have a script name in front of it using \"script.function\" syntax");
        } else {
            BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> sptype;
            if (arVM.GetScriptObjectType(scriptName, sptype) && sptype.GetPtr() != 0) {
                if (sptype->GetStaticFunction(functionName, arspFunction, true) && arspFunction.GetPtr() != 0) {
                    bResult = true;
                } else {
                    bResult = false;
                    BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Script %s does not contain a global function %s ", scriptName.QString(), functionName.QString());
                }
            } else {
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Unknown script %s", scriptName.QString());
            }
        }
    } else if (scriptName.QLength() == 0 && (Z0(), true)) {
        bool foundMultiple = false;
        arVM.ForEachBoundObject(aTargetCObj, BSTThreadScrapFunctionStub(ForEachBoundLambda(functionName, arspFunction, foundMultiple, arspObject)));
        if (foundMultiple) {
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Found multiple scripts containing function %s, please disambiguate using \"script.function\" syntax", functionName.QString());
        } else if (arspObject.GetPtr() == 0) {
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("No script attached to object contains a function %s", functionName.QString());
        } else {
            bResult = true;
        }
    } else {
        const char* pScript = scriptName.QString();
        if (arVM.FindBoundObject(aTargetCObj, pScript, true, arspObject, false) && arspObject.GetPtr() != 0) {
            BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> ptype(arspObject->pType);
            if (GetFunctionFromPapyrusObject(ptype, functionName, arspFunction) && arspFunction.GetPtr() != 0) {
                bResult = true;
            } else {
                bResult = false;
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Function %s not found on script %s attached to object", functionName.QString(), scriptName.QString());
            }
        } else {
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("No script named %s is attached to the object", scriptName.QString());
        }
    }
    return bResult;
}
