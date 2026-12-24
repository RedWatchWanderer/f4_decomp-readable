// Functions of game/ai/PowerArmor in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include "BSTSmallArrayHeapAllocator_16.h"
#include "TESForm.h"
#include "BSSpinLock.h"

// @f4 0x1409cb8b0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_PowerArmor_ReEquipArmor {
#define BSTARRAY_SPECIAL_MEMBERS

class Actor;
class BGSEquipSlot;
class BGSInventoryList;
class BSExtraData;
class TBO_InstanceData;
class TESBoundObject;
class TESContainer;
class TESForm;
class TESObjectARMO;
class TESObjectREFR;
struct INSTANCE_FILTER;

// src: PC_PDB_2019 (PACKAGE_OBJECT_TYPE)
enum PACKAGE_OBJECT_TYPE
{
    POTYPE_NONE = 0
};

namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    STOP = 0,
    CONTINUE = 1
};
}

class BSReadWriteLock
{
public:
    void LockForRead();
    void LockForWrite();
    void UnlockRead();
    void UnlockWrite();

    unsigned int uiWriterThread;   // 0x0
    volatile unsigned int uiLock;  // 0x4
};

// Holds a lock for reading for its scope.
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// Holds a lock for writing for its scope.
class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (pPtr)
            pPtr->IncRef();
    }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && pObject->DecRef() == 0)
            delete pObject;
    }
    BSTSmartPointer& operator=(T* apObject)
    {
        T* pOld = pPtr;
        if (pOld != apObject)
        {
            if (apObject)
                apObject->IncRef();
            pPtr = apObject;
            if (pOld && pOld->DecRef() == 0)
                delete pOld;
        }
        return *this;
    }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

class BaseExtraList
{
public:
    bool RemoveExtra(unsigned char aeType);

    BSExtraData* pHead;      // 0x00
    BSExtraData** ppTail;    // 0x08
    unsigned char* pFlags;   // 0x10
};

class ExtraDataList
{
public:
    ~ExtraDataList();
    void SetUniqueID(unsigned short ausID, unsigned int auiOwner);

    // src: reasoned name (removes one kind of extra data under the list's write lock)
    void RemoveExtra(unsigned char aeType)
    {
        BSAutoWriteLock lock(&extraRWLock);
        extraData.RemoveExtra(aeType);
    }

    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    long DecRef() { return _InterlockedDecrement(&uiRefCount); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    volatile long uiRefCount;      // 0x00
    BaseExtraList extraData;       // 0x08
    BSReadWriteLock extraRWLock;   // 0x20
};

// src: PC_PDB_2019 (TBO_InstanceData: virtual destructor, then the intrusive count)
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    long DecRef() { return _InterlockedDecrement(&uiRefCount); }

    volatile long uiRefCount;   // 0x08
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* pObject;                                   // 0x00
    BSTSmartPointer<TBO_InstanceData> spInstanceData;   // 0x08
};

// The inline part of a small array's allocator: capacity, a flag for the local buffer, and the buffer or heap pointer.
class BSTSmallArrayHeapAllocatorCore
{
public:
    BSTSmallArrayHeapAllocatorCore() : uiCapacity(0), bLocal(1) {}
    void Deallocate();

    unsigned int uiCapacity : 31;   // 0x00
    unsigned int bLocal : 1;        // 0x00, top bit
    union
    {
        void* pHeap;                // 0x08
        unsigned int uiLocal[4];
    };
};

template <int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* QBuffer() { return bLocal ? static_cast<void*>(uiLocal) : pHeap; }
    bool HasBuffer() const { return bLocal || pHeap; }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayAllocatorFunctor<Allocator> Functor;

    ~BSTArray()
    {
        if (this->HasBuffer())
        {
            this->Deallocate();
            size = 0;
        }
    }

    uint32_t Add(const T& arItem)
    {
        Functor functor(this);
        uint32_t uiIndex = AddUninitialized(functor, this->uiCapacity, sizeof(T));
        if (uiIndex != 0xffffffff)
            ::new (&static_cast<T*>(this->QBuffer())[uiIndex]) T(arItem);
        return uiIndex;
    }
};

// A reference handle: returned through memory, so it has its own copy.
class ObjectRefHandle
{
public:
    ObjectRefHandle() : uiHandle(0) {}
    ObjectRefHandle(const ObjectRefHandle& arOther) : uiHandle(arOther.uiHandle) {}

    unsigned int uiHandle;
};

class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        enum Flag
        {
            INV_SHOULD_EQUIP = 0x4
        };
    };

    class StackDataCompareFunctor
    {
    public:
        virtual bool CompareData(const Stack& arStack) = 0;
    };

    class FindEquippedStackFunctor : public StackDataCompareFunctor
    {
    public:
        virtual bool CompareData(const Stack& arStack);
    };

    class StackDataWriteFunctor
    {
    public:
        StackDataWriteFunctor() : bShouldSplitStacks(true), bTransferEquippedToSplitStack(false) {}
        virtual void WriteDataImpl(TESBoundObject& arObject, Stack& arStack) = 0;

        bool bShouldSplitStacks;              // 0x08
        bool bTransferEquippedToSplitStack;   // 0x09
    };

    class SetFlagFunctor : public StackDataWriteFunctor
    {
    public:
        SetFlagFunctor(Stack::Flag aeFlag, bool abSetting) : eFlag(aeFlag), bSetting(abSetting) {}
        virtual void WriteDataImpl(TESBoundObject& arObject, Stack& arStack);

        Stack::Flag eFlag;   // 0x10
        bool bSetting;       // 0x14
    };

    static BGSInventoryItem& GetScratchItem();

    TESBoundObject* pObject;   // 0x00
    Stack* spStackData;        // 0x08
};

class BGSInventoryList
{
public:
    unsigned char unk00[0x58];
    BGSInventoryItem* pData;     // 0x58, the item array's buffer
    unsigned int uiCapacity;     // 0x60
    unsigned int uiPad64;        // 0x64
    unsigned int uiSize;         // 0x68
    unsigned int uiPad6c;        // 0x6c
    float fCachedWeight;         // 0x70
    unsigned int hOwner;         // 0x74
    BSReadWriteLock RWLock;      // 0x78
};

// src: PC_PDB_2019 (BSTArray iterator)
struct InventoryItemIterator
{
    InventoryItemIterator(BGSInventoryItem* apItem) : pItem(apItem) {}
    InventoryItemIterator(const InventoryItemIterator& arOther) : pItem(arOther.pItem) {}
    BGSInventoryItem& operator*() const { return *pItem; }
    InventoryItemIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    bool operator!=(const InventoryItemIterator& arOther) const { return pItem != arOther.pItem; }

    BGSInventoryItem* pItem;
};

class TESObjectREFR
{
public:
    // src: PC_PDB_2019 (TESObjectREFR::RemoveItemData, 0x48 bytes)
    struct RemoveItemData
    {
        RemoveItemData(TESBoundObject* apObject, int aiNumber) :
            pObject(apObject), iNumber(aiNumber), eReason(0), pOtherContainer(0), pDropLoc(0), pRotate(0)
        {
        }

        BSTArray<unsigned int, BSTSmallArrayHeapAllocator<16> > StackIDsA;   // 0x00
        TESBoundObject* pObject;                                            // 0x20
        int iNumber;                                                        // 0x28
        int eReason;                                                        // 0x2c
        TESObjectREFR* pOtherContainer;                                     // 0x30
        const void* pDropLoc;                                               // 0x38
        const void* pRotate;                                                // 0x40
    };

    // The list walk's adapter for a plain container: the scratch item and the caller's functor.
    template <class F>
    struct ContainerItemFunctor
    {
        ContainerItemFunctor(BGSInventoryItem& aItem, F& aFunctor) : arItem(aItem), arFunctor(aFunctor) {}

        BGSInventoryItem& arItem;
        F& arFunctor;
    };

    virtual ~TESObjectREFR();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual void unresolved_vfunc_10();
    virtual void unresolved_vfunc_11();
    virtual void unresolved_vfunc_12();
    virtual void unresolved_vfunc_13();
    virtual void unresolved_vfunc_14();
    virtual void unresolved_vfunc_15();
    virtual void unresolved_vfunc_16();
    virtual void unresolved_vfunc_17();
    virtual void unresolved_vfunc_18();
    virtual void unresolved_vfunc_19();
    virtual void unresolved_vfunc_20();
    virtual void unresolved_vfunc_21();
    virtual void unresolved_vfunc_22();
    virtual void unresolved_vfunc_23();
    virtual void unresolved_vfunc_24();
    virtual void unresolved_vfunc_25();
    virtual void unresolved_vfunc_26();
    virtual void unresolved_vfunc_27();
    virtual void unresolved_vfunc_28();
    virtual void unresolved_vfunc_29();
    virtual void unresolved_vfunc_30();
    virtual void unresolved_vfunc_31();
    virtual void unresolved_vfunc_32();
    virtual void unresolved_vfunc_33();
    virtual void unresolved_vfunc_34();
    virtual void unresolved_vfunc_35();
    virtual void unresolved_vfunc_36();
    virtual void unresolved_vfunc_37();
    virtual void unresolved_vfunc_38();
    virtual void unresolved_vfunc_39();
    virtual void unresolved_vfunc_40();
    virtual void unresolved_vfunc_41();
    virtual void unresolved_vfunc_42();
    virtual void unresolved_vfunc_43();
    virtual void unresolved_vfunc_44();
    virtual void unresolved_vfunc_45();
    virtual void unresolved_vfunc_46();
    virtual void unresolved_vfunc_47();
    virtual void unresolved_vfunc_48();
    virtual void unresolved_vfunc_49();
    virtual void unresolved_vfunc_50();
    virtual void unresolved_vfunc_51();
    virtual void unresolved_vfunc_52();
    virtual void unresolved_vfunc_53();
    virtual void unresolved_vfunc_54();
    virtual void unresolved_vfunc_55();
    virtual void unresolved_vfunc_56();
    virtual void unresolved_vfunc_57();
    virtual void unresolved_vfunc_58();
    virtual void unresolved_vfunc_59();
    virtual void unresolved_vfunc_60();
    virtual void unresolved_vfunc_61();
    virtual void unresolved_vfunc_62();
    virtual void unresolved_vfunc_63();
    virtual void unresolved_vfunc_64();
    virtual void unresolved_vfunc_65();
    virtual void unresolved_vfunc_66();
    virtual void unresolved_vfunc_67();
    virtual void unresolved_vfunc_68();
    virtual void unresolved_vfunc_69();
    virtual void unresolved_vfunc_70();
    virtual void unresolved_vfunc_71();
    virtual void unresolved_vfunc_72();
    virtual void unresolved_vfunc_73();
    virtual void unresolved_vfunc_74();
    virtual void unresolved_vfunc_75();
    virtual void unresolved_vfunc_76();
    virtual void unresolved_vfunc_77();
    virtual void unresolved_vfunc_78();
    virtual void unresolved_vfunc_79();
    virtual void unresolved_vfunc_80();
    virtual void unresolved_vfunc_81();
    virtual void unresolved_vfunc_82();
    virtual void unresolved_vfunc_83();
    virtual void unresolved_vfunc_84();
    virtual void unresolved_vfunc_85();
    virtual void unresolved_vfunc_86();
    virtual void unresolved_vfunc_87();
    virtual void unresolved_vfunc_88();
    virtual void unresolved_vfunc_89();
    virtual void unresolved_vfunc_90();
    virtual void unresolved_vfunc_91();
    virtual void unresolved_vfunc_92();
    virtual void unresolved_vfunc_93();
    virtual void unresolved_vfunc_94();
    virtual void unresolved_vfunc_95();
    virtual void unresolved_vfunc_96();
    virtual void unresolved_vfunc_97();
    virtual void unresolved_vfunc_98();
    virtual void unresolved_vfunc_99();
    virtual void unresolved_vfunc_100();
    virtual void unresolved_vfunc_101();
    virtual void unresolved_vfunc_102();
    virtual void unresolved_vfunc_103();
    virtual void unresolved_vfunc_104();
    virtual void unresolved_vfunc_105();
    virtual void unresolved_vfunc_106();
    virtual void unresolved_vfunc_107();
    virtual void unresolved_vfunc_108();
    virtual ObjectRefHandle RemoveItem(RemoveItemData& arData);   // slot 109 (+0x368)
    virtual void unresolved_vfunc_110();
    virtual void unresolved_vfunc_111();
    virtual void unresolved_vfunc_112();
    virtual void unresolved_vfunc_113();
    virtual void SetEquipStateLocked(TESBoundObject* apObject, bool abLocked);   // slot 114 (+0x390)

    void AddInventoryItem(TESBoundObject* apObject, BSTSmartPointer<ExtraDataList> aspExtra, unsigned int auiCount,
                          TESObjectREFR* apOldContainer, const INSTANCE_FILTER* apFilter, const TESObjectREFR* apOther);
    void FindAndWriteStackDataForInventoryItem(TESBoundObject* apObject, BGSInventoryItem::StackDataCompareFunctor& arCompare,
                                               BGSInventoryItem::StackDataWriteFunctor& arWrite,
                                               bool (*apObjCompFn)(TESBoundObject*, TESBoundObject*), bool abAlwaysContinue);
    TESContainer* HasContainer();   // the base object's container, if it has one

    // Calls the functor on each inventory item: the list under its read lock, or else the base container's objects.
    template <class F>
    __forceinline void ForEachInventoryItem(F& arFunctor)
    {
        BGSInventoryList* pList = pInventoryList;
        if (pList)
        {
            BSAutoReadLock lock(&pList->RWLock);
            InventoryItemIterator kIter(pList->uiSize == 0 ? 0 : pList->pData);
            InventoryItemIterator kEnd(pList->uiSize == 0 ? 0 : pList->pData + pList->uiSize);
            for (; kIter != kEnd; ++kIter)
            {
                if (arFunctor(*kIter) != BSContainer::CONTINUE)
                    break;
            }
        }
        else
        {
            TESContainer* pContainer = HasContainer();
            if (pContainer)
            {
                TESContainer_ForEachContainerObject_lambda_50683bdc(pContainer, ContainerItemFunctor<F>(BGSInventoryItem::GetScratchItem(), arFunctor));
            }
        }
    }

    unsigned char unk008[0xf0];
    BGSInventoryList* pInventoryList;             // 0xf8
    BSTSmartPointer<ExtraDataList> spExtraList;   // 0x100
};

class Actor : public TESObjectREFR
{
public:
    bool HasObjects(TESBoundObject* apObject, PACKAGE_OBJECT_TYPE aeType, int aiCount, unsigned int auiFlags,
                    PACKAGE_OBJECT_TYPE& aeOut) const;
};

class ActorEquipManager
{
public:
    bool EquipObject(Actor* apActor, const BGSObjectInstance& arObject, unsigned int auiStackID, unsigned int auiNumber,
                     const BGSEquipSlot* apSlot, bool abQueue, bool abForce, bool abPlaySounds, bool abApplyNow,
                     bool abLocked);
};

extern ActorEquipManager* BSTSingletonSDMBase_pinstanceS_71;   // the equip manager singleton

// The inventory walk's closure: the wearer.
struct ReEquipArmorItemFunctor
{
    ReEquipArmorItemFunctor(Actor& aWearer) : arWearer(aWearer) {}
    BSContainer::ForEachResult lambda_6471e187_operator_call(const BGSInventoryItem& arItem) const;   // the original lambda's body
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const { return lambda_6471e187_operator_call(arItem); }

    Actor& arWearer;
};

void TESContainer_ForEachContainerObject_lambda_50683bdc(TESContainer* apContainer, const TESObjectREFR::ContainerItemFunctor<ReEquipArmorItemFunctor>& arFunctor);
bool CompareObjectFormTypes(TESBoundObject* apObject, TESBoundObject* apOther);   // compares two objects' form types

namespace PowerArmor
{
TESObjectARMO* GetPowerArmorArmorObject(Actor& arWearer, bool abSecond);
const ExtraDataList* GetInventoryObjectFirstStackExtra(TESObjectREFR& arRefr, TESBoundObject& arObject);
void ReEquipArmor(Actor& arWearer);
}

class TESBoundObject
{
};

class TESObjectARMO : public TESBoundObject
{
};

// src: PC_PDB_2019 0x1409cb8b0
void PowerArmor::ReEquipArmor(Actor& arWearer)
{
    TESObjectARMO* pArmor = GetPowerArmorArmorObject(arWearer, false);
    PACKAGE_OBJECT_TYPE eout;
    if (arWearer.HasObjects(pArmor, POTYPE_NONE, 1, 0, eout))
    {
        BSTSmartPointer<ExtraDataList> spExtra;
        spExtra = const_cast<ExtraDataList*>(GetInventoryObjectFirstStackExtra(arWearer, *pArmor));
        TESObjectREFR::RemoveItemData data(pArmor, 1);
        data.StackIDsA.Add(0);
        arWearer.RemoveItem(data);
        pArmor = GetPowerArmorArmorObject(arWearer, true);
        spExtra->SetUniqueID(0, 0);
        arWearer.AddInventoryItem(pArmor, spExtra, 1, 0, 0, 0);
        BGSInventoryItem::FindEquippedStackFunctor findEquippedStack;
        BGSInventoryItem::SetFlagFunctor setShouldEquip(BGSInventoryItem::Stack::INV_SHOULD_EQUIP, true);
        arWearer.FindAndWriteStackDataForInventoryItem(pArmor, findEquippedStack, setShouldEquip, CompareObjectFormTypes, true);
        {
            BGSObjectInstance instance(reinterpret_cast<TESForm*>(pArmor), 0);
            BSTSingletonSDMBase_pinstanceS_71->EquipObject(&arWearer, instance, 0, 1, 0, false, false, true, false, false);
        }
        arWearer.SetEquipStateLocked(pArmor, true);
        arWearer.ForEachInventoryItem(ReEquipArmorItemFunctor(arWearer));
    }
    else
    {
        arWearer.spExtraList->RemoveExtra(0xbb);
    }
}
}   // namespace ns_PowerArmor_ReEquipArmor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1409d1200
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_lambda_6da538b7_operator_call {
#define BSTARRAY_SPECIAL_MEMBERS

// <lambda_6da538b705a8d3c27e2963d7bcbb7bc2>::operator() (Game/AI/PowerArmor.cpp):
// unequips one worn armor piece and moves it into the power armor furniture.

class TESBoundObject : public TESForm {};      // first base of TESObjectARMO
class TESObjectARMO : public TESBoundObject {};
class BGSEquipSlot;
class NiPoint3;
class TESObjectREFR;
class Actor;

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    volatile long iRefCount;   // 0x08
};

class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);   // 0x1402f7b50

    TESForm* pObject;                    // 0x00
    TBO_InstanceData* spInstanceData;    // 0x08
};

class ActorEquipManager {
public:
    bool UnequipObject(Actor* apActor, const BGSObjectInstance& arObject, unsigned int auiNumber,
        const BGSEquipSlot* apSlot, unsigned int auiStackID, bool abQueueEquip, bool abForceEquip,
        bool abPlaySounds, bool abApplyNow, const BGSEquipSlot* apSlotBeingReplaced);
};

extern ActorEquipManager* BSTSingletonSDMBase_pinstanceS_71;   // ActorEquipManager::pinstanceS

class BSTSmallArrayHeapAllocatorCore {
public:
    BSTSmallArrayHeapAllocatorCore() { uiAllocSize = 0; uiUsingInternalBuffer = 1; }
    void Deallocate();   // 0x141b11be0

    unsigned int uiAllocSize : 31;            // 0x00
    unsigned int uiUsingInternalBuffer : 1;
    union {
        unsigned char InternalBuffer[8];
        void* pExternalBuffer;
    } Buffer;                                 // 0x08
    unsigned char Extra[8];                   // 0x10
};

// BSTSmallArray<unsigned int, 1>: the allocator at 0x00, the element count at 0x18
struct StackIDArray : public BSTSmallArrayHeapAllocatorCore, public BSTArrayBase {
    ~StackIDArray()
    {
        if (uiUsingInternalBuffer || Buffer.pExternalBuffer) {
            Deallocate();
            size = 0;
        }
    }
};

enum ITEM_REMOVE_REASON {
    IRR_NONE = 0,
    IRR_STORE_IN_CONTAINER = 4
};

struct RemoveItemData {
    StackIDArray StackDataA;            // 0x00
    TESBoundObject* pObject;            // 0x20
    int iNumber;                        // 0x28
    ITEM_REMOVE_REASON eReason;         // 0x2C
    TESObjectREFR* pOtherContainer;     // 0x30
    const NiPoint3* pDropLoc;           // 0x38
    const NiPoint3* pRotate;            // 0x40
};

struct ObjectRefHandle {
    unsigned int iBits;
};

class Actor {
public:
    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003(); virtual void v004();
    virtual void v005(); virtual void v006(); virtual void v007(); virtual void v008(); virtual void v009();
    virtual void v010(); virtual void v011(); virtual void v012(); virtual void v013(); virtual void v014();
    virtual void v015(); virtual void v016(); virtual void v017(); virtual void v018(); virtual void v019();
    virtual void v020(); virtual void v021(); virtual void v022(); virtual void v023(); virtual void v024();
    virtual void v025(); virtual void v026(); virtual void v027(); virtual void v028(); virtual void v029();
    virtual void v030(); virtual void v031(); virtual void v032(); virtual void v033(); virtual void v034();
    virtual void v035(); virtual void v036(); virtual void v037(); virtual void v038(); virtual void v039();
    virtual void v040(); virtual void v041(); virtual void v042(); virtual void v043(); virtual void v044();
    virtual void v045(); virtual void v046(); virtual void v047(); virtual void v048(); virtual void v049();
    virtual void v050(); virtual void v051(); virtual void v052(); virtual void v053(); virtual void v054();
    virtual void v055(); virtual void v056(); virtual void v057(); virtual void v058(); virtual void v059();
    virtual void v060(); virtual void v061(); virtual void v062(); virtual void v063(); virtual void v064();
    virtual void v065(); virtual void v066(); virtual void v067(); virtual void v068(); virtual void v069();
    virtual void v070(); virtual void v071(); virtual void v072(); virtual void v073(); virtual void v074();
    virtual void v075(); virtual void v076(); virtual void v077(); virtual void v078(); virtual void v079();
    virtual void v080(); virtual void v081(); virtual void v082(); virtual void v083(); virtual void v084();
    virtual void v085(); virtual void v086(); virtual void v087(); virtual void v088(); virtual void v089();
    virtual void v090(); virtual void v091(); virtual void v092(); virtual void v093(); virtual void v094();
    virtual void v095(); virtual void v096(); virtual void v097(); virtual void v098(); virtual void v099();
    virtual void v100(); virtual void v101(); virtual void v102(); virtual void v103(); virtual void v104();
    virtual void v105(); virtual void v106(); virtual void v107(); virtual void v108();
    virtual ObjectRefHandle RemoveItem(RemoveItemData& arData);   // vtable +0x368
};

namespace BSContainer {
enum ForEachResult {
    FER_STOP = 0,
    FER_CONTINUE = 1
};
}

struct ArmorStackPair {
    TESObjectARMO* pArmor;        // 0x00
    unsigned int uiStackID;       // 0x08
};

struct PowerArmorUnequipLambda {
    Actor* pActor;                    // 0x00 (captured Actor)
    TESObjectREFR** ppFurniture;      // 0x08 (captured by reference)

    BSContainer::ForEachResult lambda_6da538b7_operator_call(const ArmorStackPair& arArmorStackPair) const;
};

// src: PC_PDB_2019 0x1409d1200
BSContainer::ForEachResult PowerArmorUnequipLambda::lambda_6da538b7_operator_call(const ArmorStackPair& arArmorStackPair) const
{
    BGSObjectInstance object(arArmorStackPair.pArmor, 0);

    BSTSingletonSDMBase_pinstanceS_71->UnequipObject(pActor, object, 1, 0, 0xFFFFFFFF, false, true, false, false, 0);

    TBO_InstanceData* pInstanceData = object.spInstanceData;
    if (pInstanceData && _InterlockedDecrement(&pInstanceData->iRefCount) == 0) {
        delete pInstanceData;
    }

    ITEM_REMOVE_REASON eReason = *ppFurniture ? IRR_STORE_IN_CONTAINER : IRR_NONE;
    unsigned int uiStackID = arArmorStackPair.uiStackID;
    TESBoundObject* pArmor = arArmorStackPair.pArmor;

    RemoveItemData data;
    data.pObject = pArmor;
    data.pOtherContainer = 0;
    data.pDropLoc = 0;
    data.iNumber = 1;
    data.eReason = eReason;
    data.pRotate = 0;

    if (uiStackID != 0xFFFFFFFF) {
        const BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> > allocator(reinterpret_cast<BSTSmallArrayHeapAllocator<16>*>(static_cast<BSTSmallArrayHeapAllocatorCore*>(&data.StackDataA)));
        unsigned int uiIndex = data.StackDataA.AddUninitialized(allocator, data.StackDataA.uiAllocSize, 4);
        if (uiIndex != 0xFFFFFFFF) {
            void* pBuffer = data.StackDataA.uiUsingInternalBuffer ? (void*)&data.StackDataA.Buffer
                                                                             : data.StackDataA.Buffer.pExternalBuffer;
            unsigned int* pSlot = (unsigned int*)pBuffer + uiIndex;
            if (pSlot) {
                *pSlot = uiStackID;
            }
        }
    }

    data.pOtherContainer = *ppFurniture;
    pActor->RemoveItem(data);

    return BSContainer::FER_CONTINUE;
}
}   // namespace ns_lambda_6da538b7_operator_call
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1409d1bc0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_PowerArmor_DoActorToFurnitureSwap {
#define BSTARRAY_SPECIAL_MEMBERS
class TESBoundObject : public TESForm {};
class TESObjectARMO : public TESBoundObject {};
class TESObjectREFR;
class Actor;
class TESContainer;
class AIProcess;
class PlayerCharacter {
public:
  struct ScopedInventoryChangeMessageContext {
    bool state[2];
    ScopedInventoryChangeMessageContext(bool, bool);
    ~ScopedInventoryChangeMessageContext();
  };
};
class BSReadWriteLock {
public:
  unsigned state[2];
  void LockForWrite();
  void UnlockWrite();
  void LockForRead();
  void UnlockRead();
};
template <class L> struct WritePolicy {
  static void Lock(L &lock) { lock.LockForWrite(); }
  static void Unlock(L &lock) { lock.UnlockWrite(); }
};
template <class L> struct ReadPolicy {
  static void Lock(L &lock) { lock.LockForRead(); }
  static void Unlock(L &lock) { lock.UnlockRead(); }
};
class BaseExtraList {
public:
  void *entries[3];
  bool RemoveExtra(unsigned char);
};
class ExtraDataList {
public:
  void *references;
  BaseExtraList ExtraData;
  BSReadWriteLock ExtraRWLock;
  void Remove(unsigned char type) {
    BSAutoLock<BSReadWriteLock, WritePolicy> guard(ExtraRWLock);
    ExtraData.RemoveExtra(type);
  }
};
class BGSInventoryItem {
public:
  TESBoundObject *pObject;
  void *spStackData;
  static BGSInventoryItem &GetScratchItem();
  ~BGSInventoryItem();
};
class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned capacity : 31;
  unsigned local : 1;
  union {
    unsigned *heap;
    unsigned buffer[4];
  };
  BSTSmallArrayHeapAllocatorCore() {
    capacity = 0;
    local = 1;
  }
  void Deallocate();
};
struct StackIndices : BSTSmallArrayHeapAllocatorCore, BSTArrayBase {
  ~StackIndices() {
    if (local || heap) {
      Deallocate();
      size = 0;
    }
  }
};
struct RemoveItemData {
  StackIndices stacks;
  TESBoundObject *object;
  int count, reason;
  TESObjectREFR *otherContainer;
  void *dropLocation, *rotation;
  RemoveItemData(TESBoundObject *obj)
      : object(obj), count(1), reason(0), otherContainer(0), dropLocation(0),
        rotation(0) {}
};
struct InventoryList {
  char eventSource[0x58];
  char data[0x20];
  BSReadWriteLock lock;
};
class TESObjectREFR : public TESForm {
public:
  struct Methods {
    void *prior[109];
    void (*RemoveItem)(TESObjectREFR *, unsigned *, RemoveItemData *);
    void *inventory[4];
    void (*SetEquipStateLocked)(TESObjectREFR *, TESBoundObject *, bool);
  };
  Methods *methods() { return *reinterpret_cast<Methods **>(this); }
  char referenceComponents[0xf8 - 0x20];
  InventoryList *inventoryList;
  ExtraDataList *extraList;
};
class Actor : public TESObjectREFR {
public:
  char actorState[0x300 - 0x108];
  AIProcess *pCurrentProcess;
};
enum PROCESS_TYPE { PROCESS_NONE = 4 };
struct Items : BSTArrayHeapAllocator, BSTArrayBase {
  Items() {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    InitialReserve(functor, 6, sizeof(BGSInventoryItem));
  }
  ~Items() {
    if (BGSInventoryItem *entry = static_cast<BGSInventoryItem *>(data)) {
      if (size) {
        size_t count = size;
        do {
          entry->~BGSInventoryItem();
          ++entry;
        } while (--count);
      }
      Deallocate();
      size = 0;
    }
  }
  struct IteratorBase {
    ~IteratorBase() {}
  };
  struct Iterator : IteratorBase {
    BGSInventoryItem *current;
    explicit Iterator(BGSInventoryItem *p) : current(p) {}
    Iterator &operator++() {
      ++current;
      return *this;
    }
    BGSInventoryItem &operator*() const { return *current; }
    bool operator!=(const Iterator &rhs) const {
      return current != rhs.current;
    }
  };
  Iterator begin() const {
    BGSInventoryItem *first = static_cast<BGSInventoryItem *>(data);
    if (!size)
      first = 0;
    return Iterator(first);
  }
  Iterator end() const {
    BGSInventoryItem *last;
    if (!size)
      last = 0;
    else
      last = static_cast<BGSInventoryItem *>(data) + size;
    return Iterator(last);
  }
};
struct CollectItems {
  Items &items;
};
struct CollectContainer {
  BGSInventoryItem &scratch;
  CollectItems &collect;
};
extern void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_eaddc55d(void *, CollectItems &);
extern void TESContainer_ForEachContainerObject_lambda_4115239c(TESContainer *, CollectContainer &);
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refCount;
};
class BGSObjectInstance {
public:
  TESForm *object;
  TBO_InstanceData *instance;
  BGSObjectInstance(TESForm *, TBO_InstanceData *);
  ~BGSObjectInstance() {
    TBO_InstanceData *p = instance;
    if (p && !_InterlockedDecrement(&p->refCount))
      delete p;
  }
};
class ActorEquipManager;
class BGSEquipSlot;
class TESRace;
class TaskQueueInterface;
extern int Actor_GetProcessLevel(Actor const *self);
extern class TESContainer *TESObjectREFR_HasContainer(TESObjectREFR const *self);
extern class TESObjectARMO *PowerArmor_GetPowerArmorArmorObject(class Actor &arForActor,
                                          bool abIgnoreInArmor);
extern void TransferWornArmorToFurniture_TESObjectREFR_Actor_TESObjectARMO(class TESObjectREFR *apArmorFurniture,
                          class Actor &arWearer,
                          class TESObjectARMO &arPowerArmorObject);
extern void TaskQueueInterface_QueueSyncPowerArmorFurnitureVisuals(TaskQueueInterface *self,
                          class TESObjectREFR *apFurniture,
                          bool abForceFurnitureUpdate,
                          class BGSInventoryItem *apTempItemToAdd,
                          bool abHideCore, bool abRevealFurniture);
extern bool ActorEquipManager_UnequipObject(ActorEquipManager *self, class Actor *apActor,
                          class BGSObjectInstance const &arObject,
                          unsigned int auiNumber,
                          class BGSEquipSlot const *apSlot,
                          unsigned int auiStackID, bool abQueueEquip,
                          bool abForceEquip, bool abPlaySounds, bool abApplyNow,
                          class BGSEquipSlot const *apSlotBeingReplaced);
extern void ExtraDataList_SetPowerArmorRace(ExtraDataList *self, class TESRace *pRace);
extern void Actor_ReEquipAll(Actor *self);
extern void AIProcess_Set3DUpdateFlag(AIProcess *self, int aeFlag);
extern void PowerArmor_RepositionFurnitureOnExit(class Actor &arWearer,
                          class TESObjectREFR &arFurniture);
extern void ExtraDataList_SetPowerArmorState(ExtraDataList *self, char acNewState);
extern TaskQueueInterface *TaskQueueInterface_pInstance;
extern ActorEquipManager *BSTSingletonSDMBase_pinstanceS_71;
namespace PowerArmor {
// src: PC_PDB_2019 0x1409d1bc0
void DoActorToFurnitureSwap(Actor &arWearer, TESObjectREFR &arFurniture,
                            PROCESS_TYPE aProcessTypeOverride) {
  PlayerCharacter::ScopedInventoryChangeMessageContext scopedMessageContext(
      true, false);
  int process = aProcessTypeOverride == PROCESS_NONE ? Actor_GetProcessLevel(&arWearer)
                                                     : aProcessTypeOverride;
  arFurniture.extraList->Remove(0x35);
  arWearer.extraList->Remove(0xd4);
  Items aItemsToRemove;
  CollectItems collect = {aItemsToRemove};
  if (InventoryList *list = arFurniture.inventoryList) {
    BSAutoLock<BSReadWriteLock, ReadPolicy> guard(list->lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_eaddc55d(list->data, collect);

  } else if (TESContainer *container = TESObjectREFR_HasContainer(&arFurniture)) {
    CollectContainer fromContainer = {BGSInventoryItem::GetScratchItem(),
                                      collect};
    TESContainer_ForEachContainerObject_lambda_4115239c(container, fromContainer);
  }
  for (auto &item : aItemsToRemove) {
    RemoveItemData data(item.pObject);
    unsigned handle;
    arFurniture.methods()->RemoveItem(&arFurniture, &handle, &data);
  }
  if (TESObjectARMO *armor = PowerArmor_GetPowerArmorArmorObject(arWearer, false)) {
    TransferWornArmorToFurniture_TESObjectREFR_Actor_TESObjectARMO(&arFurniture, arWearer, *armor);
    if (process < 2)
      TaskQueueInterface_QueueSyncPowerArmorFurnitureVisuals(TaskQueueInterface_pInstance, &arFurniture, false, 0, false, true);
    arWearer.methods()->SetEquipStateLocked(&arWearer, armor, false);
    {
      BGSObjectInstance instance(armor, 0);
      ActorEquipManager_UnequipObject(BSTSingletonSDMBase_pinstanceS_71, &arWearer, instance, 1, 0, ~0u, false, true,
                    false, false, 0);
    }
    RemoveItemData data(armor);
    unsigned handle;
    arWearer.methods()->RemoveItem(&arWearer, &handle, &data);
  }
  ExtraDataList_SetPowerArmorRace(arWearer.extraList, 0);
  Actor_ReEquipAll(&arWearer);
  if (process < 2) {
    AIProcess_Set3DUpdateFlag(arWearer.pCurrentProcess, 0x520);
  }
  PowerArmor_RepositionFurnitureOnExit(arWearer, arFurniture);
  ExtraDataList_SetPowerArmorState(arWearer.extraList, 5);
}
} // namespace PowerArmor
}   // namespace ns_PowerArmor_DoActorToFurnitureSwap
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
