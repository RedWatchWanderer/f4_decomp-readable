// Functions of game/script/bindings/BGSTESObjectREFRBindings in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <stdlib.h>
#include <new>
#include <intrin.h>
#include "NiPoint3.h"
#include <utility>
#include <float.h>

// @f4 0x1413fd9f0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("VSLOT")
namespace ns_GameScript_RemoveComponentFunctor_operator_call {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

#define VSLOT(n) virtual void VirtualSlot##n();

class NiAVObject : public NiRefObject
{
};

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

namespace BSScript
{
    class ErrorLogger
    {
    public:
        enum Severity
        {
            kInfo = 0,
            kWarning,
            kError,
            kFatal
        };
    };

    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage();
        virtual ~ICachedErrorMessage();
        virtual void GetErrorMessage(BSFixedString& arMessage) const = 0;
    };

    namespace Internal
    {
        template <class T>
        class CachedErrorMessageImpl : public ICachedErrorMessage
        {
        public:
            CachedErrorMessageImpl(T aMessage) : kMessage(aMessage) {}
            virtual void GetErrorMessage(BSFixedString& arMessage) const;

            T kMessage;                            // 08
            mutable BSFixedString sCachedMessage;  // 10
        };
    }

    class TypeInfo
    {
    public:
        TypeInfo() : uiData(0) { eType = 0; }

        union
        {
            unsigned int eType;
            unsigned __int64 uiData;
        };
    };

    class Variable
    {
    public:
        Variable() { kValue.p = 0; }
        Variable(const Variable& arOther)
        {
            kValue.p = 0;
            Assign(arOther);
        }
        ~Variable();

    private:
        void Assign(const Variable& arOther);

        TypeInfo kType;   // 00
        union
        {
            int i;
            unsigned int u;
            float f;
            bool b;
            void* p;
        } kValue;         // 08
    };

    class IVirtualMachine
    {
    public:
        VSLOT(0) VSLOT(1) VSLOT(2) VSLOT(3) VSLOT(4) VSLOT(5) VSLOT(6) VSLOT(7) VSLOT(8) VSLOT(9)
        VSLOT(10) VSLOT(11) VSLOT(12) VSLOT(13) VSLOT(14) VSLOT(15) VSLOT(16) VSLOT(17) VSLOT(18) VSLOT(19)
        VSLOT(20) VSLOT(21) VSLOT(22) VSLOT(23) VSLOT(24) VSLOT(25) VSLOT(26) VSLOT(27) VSLOT(28) VSLOT(29)
        VSLOT(30) VSLOT(31) VSLOT(32) VSLOT(33) VSLOT(34) VSLOT(35) VSLOT(36) VSLOT(37) VSLOT(38) VSLOT(39)
        VSLOT(40) VSLOT(41) VSLOT(42) VSLOT(43) VSLOT(44) VSLOT(45) VSLOT(46) VSLOT(47) VSLOT(48) VSLOT(49)
        VSLOT(50) VSLOT(51) VSLOT(52) VSLOT(53) VSLOT(54) VSLOT(55) VSLOT(56) VSLOT(57) VSLOT(58) VSLOT(59)
        virtual void TraceStack(const ICachedErrorMessage& arMessage, unsigned int auiStackID, ErrorLogger::Severity aeSeverity);   // +0x1e0

        template <class T>
        void PostErrorToLogger(T& arMessage, unsigned int auiStackID, ErrorLogger::Severity aeSeverity) const;

        void TraceStack(const char* apMessage, unsigned int auiStackID, ErrorLogger::Severity aeSeverity)
        {
            TraceStack(Internal::CachedErrorMessageImpl<const char*>(apMessage), auiStackID, aeSeverity);
        }
    };
}

class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if (((_InterlockedExchangeAdd(reinterpret_cast<long*>(&m_uiRefCount), -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (apObject)
            apObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int iHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : kHandle(arOther.kHandle) {}

    Handle kHandle;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};

class TESBoundObject : public TESForm
{
};

// TESForm::GetFormByNumericID (static; the shared TESForm.h does not declare it)
TESForm* TESForm_GetFormByNumericID(unsigned int auiFormID);

namespace SendUIMessage
{
    void SendInventoryUpdateMessage(const BSPointerHandle<TESObjectREFR>& arRefHandle, const TESBoundObject* apObject);
}

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointerOut);
};

template <class T1, class T2>
struct BSTTuple
{
    BSTTuple(const T1& arFirst, const T2& arSecond) : first(arFirst), second(arSecond) {}
    BSTTuple(const BSTTuple& arOther) : first(arOther.first), second(arOther.second) {}

    T1 first;    // 00
    T2 second;   // 08
};

class BGSTypedFormValuePair
{
public:
    union SharedVal
    {
        SharedVal(unsigned int auiValue) : i(auiValue) {}

        unsigned int i;
        float f;
    };
};

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apItem) : pItem(apItem) {}
    BSTArrayIterator(const BSTArrayIterator& arOther) : pItem(arOther.pItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arOther) const { return pItem != arOther.pItem; }
    T& operator*() const { return *pItem; }
    T* operator->() const { return pItem; }
    BSTArrayIterator& operator++() { ++pItem; return *this; }
    T* pItem;    // 00
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    ~BSTArray()
    {
        if (this->data)
        {
            Allocator::Deallocate();
            size = 0;
        }
    }

    T* QData() { return static_cast<T*>(this->data); }
    iterator begin() { return iterator(!size ? 0 : QData()); }
    iterator end() { return iterator(!size ? 0 : QData() + size); }

    unsigned int AddUninitializedItem()
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        return AddUninitialized(functor, this->capacity, sizeof(T));
    }
    unsigned int Add(const T& arItem)
    {
        unsigned int uiIndex = AddUninitializedItem();
        if (uiIndex != (unsigned int)-1)
            new (QData() + uiIndex) T(arItem);
        return uiIndex;
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

class BGSConstructibleObject
{
public:
    static bool RefHasRequiredItems(BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* apRequiredItems, TESObjectREFR& arRef, BSScrapArray<BSTTuple<TESBoundObject*, unsigned int> >* apItemsToUse, bool abCheckWorkshop);
};

namespace nsWorkbenchUtils
{
    void GiveSpareChangeToPlayer(BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* apRequiredItems, BSScrapArray<BSTTuple<TESBoundObject*, unsigned int> >& arItemsToUse, TESObjectREFR& arRef, bool abSilent);
}

class PlayerCharacter
{
public:
    class ScopedInventoryChangeMessageContext
    {
    public:
        ScopedInventoryChangeMessageContext(bool abSuppressMessages, bool abSuppressSound);
        ~ScopedInventoryChangeMessageContext();

        bool bOldValue;   // 00
    };
};

namespace GameScript
{
    void LogFormError(const TESForm* apForm, const char* apMessage, BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BSScript::ErrorLogger::Severity aeSeverity);

    class DelayFunctor
    {
    public:
        virtual ~DelayFunctor();
        virtual BSScript::Variable operator()() = 0;

        volatile unsigned int uiRefCount;   // 08
        unsigned int uiStackID;             // 0C
    };

    namespace
    {
        class RemoveComponentFunctor : public DelayFunctor
        {
        public:
            virtual BSScript::Variable operator()();

            BSScript::IVirtualMachine* pVM;                    // 10
            BSPointerHandle<TESObjectREFR> hContainer;         // 18
            unsigned int uiComponentFormID;                    // 1C
            unsigned int uiCount;                              // 20
            bool bSilent;                                      // 24
        };
    }
}

// GameScript::`anonymous namespace'::RemoveNonRefItem (no decorated name in the shared symbol map)
void GameScript_RemoveNonRefItem(TESObjectREFR* apContainer, TESBoundObject* apItem, int aiCount, bool abSilent, TESObjectREFR* apOtherContainer, bool abFlag, unsigned int auiStackID, BSScript::IVirtualMachine* apVM);

// Stand-ins for the function-local `static BSScript::Variable noneVar;` (BSScript_Variable_QNoneValue_noneVar), its init guard (0x145a69260)
// and its atexit destructor stub (0x142bd23c0): the guard and stub have no names in the shared symbol map.
extern BSScript::Variable BSScript_Variable_QNoneValue_noneVar;
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();

// src: PC_PDB_2019 0x1413fd9f0
BSScript::Variable GameScript::RemoveComponentFunctor::operator()()
{
    NiPointer<TESObjectREFR> pcontainer;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hContainer, pcontainer);
    if (pcontainer)
    {
        TESForm* pcomponent = TESForm_GetFormByNumericID(uiComponentFormID);
        if (pcomponent)
        {
            if (pcomponent->cFormType == 8)
            {
                PlayerCharacter::ScopedInventoryChangeMessageContext scopedMessageContext(bSilent, false);
                BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> components;
                components.Add(BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>(pcomponent, uiCount));
                BSScrapArray<BSTTuple<TESBoundObject*, unsigned int> > itemsToUse;
                BGSConstructibleObject::RefHasRequiredItems(&components, *pcontainer, &itemsToUse, false);
                nsWorkbenchUtils::GiveSpareChangeToPlayer(&components, itemsToUse, *pcontainer, false);
                for (BSScrapArray<BSTTuple<TESBoundObject*, unsigned int> >::iterator&& it = itemsToUse.begin(), && itEnd = itemsToUse.end(); it != itEnd; ++it)
                    GameScript_RemoveNonRefItem(pcontainer, (*it).first, (*it).second, bSilent, 0, false, uiStackID, pVM);
                SendUIMessage::SendInventoryUpdateMessage(pcontainer->GetHandle(), 0);
            }
            else
            {
                LogFormError(pcomponent, "is not a component", pVM, uiStackID, BSScript::ErrorLogger::kError);
            }
        }
        else
        {
            pVM->PostErrorToLogger("Cannot remove a None component from a container", uiStackID, BSScript::ErrorLogger::kError);
        }
    }
    else
    {
        pVM->TraceStack("Cannot remove components from a None container", uiStackID, BSScript::ErrorLogger::kError);
    }

    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1))
    {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        ::new (static_cast<void*>(&BSScript_Variable_QNoneValue_noneVar)) BSScript::Variable;
        atexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    return BSScript_Variable_QNoneValue_noneVar;
}
}   // namespace ns_GameScript_RemoveComponentFunctor_operator_call
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("VSLOT")

// @f4 0x1414075f0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_GameScript_mem_ObjectReference_GetSafePosition {
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 (BSTArray)
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->data)
        {
            Allocator::Deallocate();
            size = 0;
        }
    }

    void push_back(const T& arItem)
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        uint32_t uiIndex = AddUninitialized(kFunctor, this->capacity, sizeof(T));
        if (uiIndex != 0xffffffff)
        {
            T* pItem = static_cast<T*>(this->data) + uiIndex;
            if (pItem)
                *pItem = arItem;
        }
    }
};

class TESObjectREFR;
class BSPathingAvoidNodeArray;

// src: PC_PDB_2019 (BSPathingLocation)
class BSPathingLocation
{
public:
    BSPathingLocation(const BSPathingLocation& arLocation);
    ~BSPathingLocation();

    NiPoint3 Location;
    const void* pNavMesh;
    const void* pNavMeshes;
    void* spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

// src: PC_PDB_2019 (NavMeshSearchFitSphere)
class NavMeshSearchFitSphere
{
public:
    NavMeshSearchFitSphere();
    virtual ~NavMeshSearchFitSphere();

    bool FindClosestLocationForSphere(BSPathingLocation& arStart, float afSearchRadius, float afSphereRadius, BSPathingLocation& arResult,
                                      BSPathingAvoidNodeArray* apAvoidNodeArray, unsigned char aucActorTraversalFlags, bool abAllowWaterTriangles);

    void* pData[52];
};

// src: PC_PDB_2019 (Pathing)
class Pathing
{
public:
    BSPathingLocation MakePathingLocation(const TESObjectREFR* apRef);
};

// Pathing::pinstanceS.  src: PC_PDB_2019 (static member)
extern Pathing* BSTSingletonSDMBase_pinstanceS_3;

// Default sphere radius (550.0 in the image; writable data).  src: reasoned
extern float fFlightLandingSearchRadiusBaseDefault_uValue_str;

namespace BSScript
{
class IVirtualMachine;

// src: PC_PDB_2019 (BSScript::TypeInfo)
class TypeInfo
{
public:
    enum RawType
    {
        kNoType = 0,
        kFloat = 4,
        kArrayOffset = 10
    };

    TypeInfo() : uiData(0) {}
    TypeInfo(RawType aeType) : uiData(0) { eRawType = aeType; }
    TypeInfo(const TypeInfo& arType) : uiData(arType.uiData) {}

    void SetArray() { eRawType += kArrayOffset; }

    union
    {
        uint32_t eRawType;
        uintptr_t uiData;
    };
};

// src: PC_PDB_2019 (BSScript::Variable)
class Variable
{
public:
    Variable() : varType()
    {
        varType.eRawType = 0;
        value.p = 0;
    }

    void ChangeType(const TypeInfo& arType)
    {
        Variable kOld;
        kOld.varType = varType;
        varType = arType;
        std::swap(kOld.value, value);
        kOld.Cleanup();
    }

    TypeInfo varType;
    union
    {
        int i;
        void* p;
    } value;

private:
    void Cleanup();
};

// src: PC_PDB_2019 (BSScript::ArrayWrapper)
template <class T> class ArrayWrapper
{
public:
    ArrayWrapper(IVirtualMachine& arVM) { kWrappedVar.ChangeType(QTypeInfo(arVM)); }

    static TypeInfo QTypeInfo(IVirtualMachine& arVM)
    {
        TypeInfo kType(TypeInfo::kFloat);
        TypeInfo kArrayType(kType);
        kArrayType.SetArray();
        return kArrayType;
    }
    template <class Allocator> void ReplaceArray(const BSTArray<T, Allocator>& arArray, IVirtualMachine& arVM);

    Variable kWrappedVar;
};
} // namespace BSScript

namespace GameScript
{
namespace
{
// src: PC_PDB_2019 0x1414075f0
BSScript::ArrayWrapper<float> mem_ObjectReference_GetSafePosition(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESObjectREFR* apSelf, float arg1, float arg2)
{
    BSScript::ArrayWrapper<float> kResult(*apVM);
    float fSearchRadius = arg1 > 0.0f ? arg1 : FLT_MAX;
    float fSphereRadius = arg2 > 0.0f ? arg2 : fFlightLandingSearchRadiusBaseDefault_uValue_str;
    NavMeshSearchFitSphere searchFitSphere;
    BSPathingLocation searchStart = BSTSingletonSDMBase_pinstanceS_3->MakePathingLocation(apSelf);
    BSPathingLocation resultLocation(searchStart);
    if (searchFitSphere.FindClosestLocationForSphere(searchStart, fSearchRadius, fSphereRadius, resultLocation, 0, 1, false))
    {
        BSTArray<float, BSScrapArrayAllocator> positionComponentsA;
        positionComponentsA.push_back(resultLocation.Location.x);
        positionComponentsA.push_back(resultLocation.Location.y);
        positionComponentsA.push_back(resultLocation.Location.z);
        kResult.ReplaceArray(positionComponentsA, *apVM);
    }
    return kResult;
}
} // namespace
} // namespace GameScript
}   // namespace ns_GameScript_mem_ObjectReference_GetSafePosition
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
