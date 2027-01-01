#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "shared/BSStorage.h"

template<unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int iHandle;
};

template<class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : protected Handle
{
public:
    BSPointerHandle(const BSPointerHandle& arRHS) : Handle(arRHS) {}
};

#include <intrin.h>
#include <new>
#include <stdlib.h>

// src: PC_PDB_2019 0x1400030d0: the engine's global allocation over its memory manager.
inline void* operator new(size_t aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x141405020 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, member, method, parameter, enumeration and layout names of the stand-in
// types; untouched ranges are gaps named by their offset)

class BSFixedString;
class ExtraDataList;

namespace BSStringPool
{
    class Entry;
}

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    BSStringPool::Entry* pData;
};
class BGSInventoryList;
class TESObjectCELL;
struct LOADED_REF_DATA;

struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

namespace BSScript
{
    class ErrorLogger
    {
    public:
        enum Severity
        {
            ERR_INFO = 0,
            ERR_WARNING = 1,
            ERR_ERROR = 2,
            ERR_FATAL = 3,
            ERR_COUNT = 4
        };

        uint8_t unknown000[0xa0];
    };

    class TypeInfo
    {
    public:
        enum RawType
        {
            NONE = 0
        };

        TypeInfo(RawType aeRawType)
        {
            uData.pComplexTypeInfo = 0;
            uData.eRawType = aeRawType;
        }

        union
        {
            RawType eRawType;
            class IComplexType* pComplexTypeInfo;
        } uData;
    };

    class Variable
    {
    public:
        Variable() : VarType(TypeInfo::NONE), uiValue(0) {}
        ~Variable();

        TypeInfo VarType;
        unsigned __int64 uiValue;
    };

    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage();
        virtual ~ICachedErrorMessage();
        virtual void GetErrorMsg(BSFixedString&) const = 0;
    };

    namespace Internal
    {
        template <class T>
        class CachedErrorMessageImpl : public ICachedErrorMessage
        {
        public:
            CachedErrorMessageImpl(const T& aFunctor) : Message(aFunctor) {}
            virtual void GetErrorMsg(BSFixedString&) const;

            T Message;
            mutable BSFixedString sCachedValue;
        };
    }
}

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->DecRef() == 0)
            delete apPtr;
    }
};

template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (pPtr) RefCountPolicy<T>::Acquire(pPtr);
    }
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { RefCountPolicy<T>::Acquire(arspOther.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    T* pPtr;
};

class TESObjectREFR;

// src: PDB 1.10.155 (class, virtual slots in descending order for the IsReference overload pair, members; the size, 0x20;
// a private stand-in because the shared header declares the IsReference pair in ascending slot order)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();

    uint8_t unknown030[0x88];
    TESObjectCELL* pParentCell;
    uint8_t unknown0C0[0x30];
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
    unsigned short usRefScale;
    unsigned char eModelState;
    bool bPredestroyed;
    uint8_t unknown10C[4];
};

namespace BSScript
{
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
        virtual void unknown040();
        virtual void unknown048();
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
        virtual void unknown0B0();
        virtual void unknown0B8();
        virtual void CreateStruct();
        virtual void unknown0C8();
        virtual void unknown0D0();
        virtual void BindNativeMethod();
        virtual void unknown0E0();
        virtual void unknown0E8();
        virtual void ForEachBoundObject();
        virtual void FindBoundObject();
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
        virtual void ReturnFromLatent(unsigned int auiStackID, const Variable& arRetValue) = 0;
        virtual void GetErrorLogger();
        virtual void unknown198();
        virtual void unknown1A0();
        virtual void unknown1A8();
        virtual void unknown1B0();
        virtual void GetSavePatcherInterface();
        virtual void RegisterForLogEvent();
        virtual void UnregisterForLogEvent();
        virtual void RegisterForStatsEvent();
        virtual void UnregisterForStatsEvent();
        virtual void PostCachedErrorToLogger(const ICachedErrorMessage& aErrorFunctor, unsigned int aStackID, ErrorLogger::Severity aSeverity) const = 0;

        template <class T>
        void PostErrorToLogger(const T& aFunctorOrString, unsigned int aStackID, ErrorLogger::Severity aSeverity) const
        {
            PostCachedErrorToLogger(Internal::CachedErrorMessageImpl<const char*>(aFunctorOrString), aStackID, aSeverity);
        }
    };
}

namespace GameScript
{
    class DelayFunctor : public BSIntrusiveRefCounted
    {
    public:
        enum FunctorType;

        DelayFunctor(unsigned int auiStackID) : uiStackID(auiStackID) {}
        virtual ~DelayFunctor();
        virtual BSScript::Variable operator()() = 0;
        virtual bool IsLatent() const = 0;
        virtual bool WantsRequeue() const;
        virtual FunctorType GetType() const = 0;
        virtual bool SaveImpl(BSStorage& arStorage) const = 0;
        virtual bool LoadImpl(const BSStorage& aStorage, const unsigned int aScriptSaveVersion, bool& arDataValid) = 0;

        unsigned int uiStackID;
    };

    class FormOrInventoryObj
    {
    public:
        FormOrInventoryObj(unsigned __int64 ahObj);
        FormOrInventoryObj();

        TESForm* GetForm() const;
        TESObjectREFR* GetContainer() const;
        unsigned short GetUniqueID() const;

        TESForm* pFormOrContainer;
        unsigned short usUniqueID;
        uint8_t unknown00A[6];
    };

    void LogFormError(const TESForm* apObj, const char* apError, BSScript::IVirtualMachine* apVM, const unsigned int aStackID,
                      BSScript::ErrorLogger::Severity aSeverity);
}

class GameVM
{
public:
    bool QueuePostRenderCall(const BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>& apFunctor);
};

extern GameVM* BSTSingletonSDMBase_pinstanceS_GameVM;

// The function-local static noneVar of BSScript::Variable::QNoneValue (src: PDB 1.10.155), its guard and its
// atexit destructor stub, read and written through their addresses: the shared map names none of the three.
extern BSScript::Variable BSScript_Variable_QNoneValue_noneVar;
extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();

namespace GameScript
{
    namespace
    {
        class DropObjectFunctor : public DelayFunctor
        {
        public:
            DropObjectFunctor(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahkDropper,
                              unsigned int auiItemToDropFormID, unsigned int auiCountToDrop, bool abInitiallyDisabled,
                              BSScript::IVirtualMachine* apVM, unsigned int auiStackID)
                : DelayFunctor(auiStackID), hkDropper(ahkDropper), uiItemToDropFormID(auiItemToDropFormID),
                  uiCountToDrop(auiCountToDrop), bIninitiallyDisabled(abInitiallyDisabled), pVM(apVM)
            {
            }

            virtual BSScript::Variable operator()();
            virtual bool IsLatent() const;
            virtual FunctorType GetType() const;
            virtual bool SaveImpl(BSStorage& arStorage) const;
            virtual bool LoadImpl(const BSStorage& aStorage, const unsigned int aScriptSaveVersion, bool& arDataValid);

            static const FunctorType eFunctorTypeC;

            BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hkDropper;
            unsigned int uiItemToDropFormID;
            unsigned int uiCountToDrop;
            bool bIninitiallyDisabled;
            BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;
        };

        // src: PC_PDB_2019 0x141405020
        bool DropObjectHelper(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESObjectREFR* apSelf, TESForm* apItemForm,
                              unsigned int auiQty, bool abInitiallyDisabled)
        {
            bool bResult = true;
            bool bReturnNone = true;
            if (apItemForm)
            {
                if (apItemForm->IsBoundObject())
                {
                    BSTSmartPointer<DelayFunctor, BSTSmartPointerIntrusiveRefCount> spFunctor(
                        new DropObjectFunctor(apSelf->GetHandle(), apItemForm->iFormID, auiQty, abInitiallyDisabled, apVM, auiStackID));
                    bResult = BSTSingletonSDMBase_pinstanceS_GameVM->QueuePostRenderCall(spFunctor);
                    bReturnNone = false;
                }
                else if (apItemForm->IsReference())
                {
                    LogFormError(apItemForm, "cannot be dropped from a specific container, use Drop() or MoveTo() instead", apVM, auiStackID,
                                 BSScript::ErrorLogger::ERR_ERROR);
                }
                else
                {
                    LogFormError(apItemForm, "cannot be dropped, it has no 3d", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
                }
            }
            else
            {
                apVM->PostErrorToLogger("Cannot drop a None item", auiStackID, BSScript::ErrorLogger::ERR_ERROR);
            }
            if (bReturnNone)
            {
                if (!(BSScript_Variable_QNoneValue_local_static_guard & 1))
                {
                    BSScript_Variable_QNoneValue_local_static_guard |= 1;
                    ::new (&BSScript_Variable_QNoneValue_noneVar) BSScript::Variable;
                    atexit(atexit_BSScript_Variable_QNoneValue_noneVar);
                }
                apVM->ReturnFromLatent(auiStackID, BSScript_Variable_QNoneValue_noneVar);
            }
            return bResult;
        }
    }
}
