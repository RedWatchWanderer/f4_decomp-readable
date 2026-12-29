#include "f4_common.h"
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "BSReadWriteLock.h"
#include "Actor.h"

void BSTArrayBase_ctor(BSTArrayBase* apArray);
void BSTArrayBase_dtor(BSTArrayBase* apArray);

class TESObjectARMO;
class TESBoundObject;

namespace BSContainer
{
enum ForEachResult
{
    FER_STOP = 0,
    FER_CONTINUE = 1
};
}

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes)
class BGSInventoryItem
{
public:
    TESBoundObject* pObject;
    void* pStackData;
};

bool HasIndexedStackActivity(const void* apItem, unsigned int auiStackIndex);

// src: PC_PDB_2019 (BSScrapArray)
template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray(uint32_t auiReserve)
    {
        BSTArrayBase_ctor(this);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kFunctor(this);
        this->InitialReserve(kFunctor, auiReserve, sizeof(T));
    }
    ~BSScrapArray()
    {
        if (this->data)
        {
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

// Range-for support of BSTArray.  src: PC_PDB_2019 (BSTArray iterator)
template <class T> class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apItem) : pItem(apItem) {}
    T& operator*() const { return *pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pItem != arOther.pItem; }

    T* pItem;
};

template <class T, class A> inline BSTArrayIterator<T> begin(BSTArray<T, A>& arArray)
{
    return BSTArrayIterator<T>(arArray.size == 0 ? 0 : static_cast<T*>(arArray.data));
}
template <class T, class A> inline BSTArrayIterator<T> end(BSTArray<T, A>& arArray)
{
    return BSTArrayIterator<T>(arArray.size == 0 ? 0 : static_cast<T*>(arArray.data) + arArray.size);
}

// src: PC_PDB_2019 (BGSInventoryList)
class BGSInventoryList
{
public:
    void* unk00;
    void* pSinksA_pBuffer;
    void* unk10;
    void* unk18;
    void* pPendingRegistersA_pBuffer;
    void* unk28;
    void* unk30;
    void* pPendingUnregistersA_pBuffer;
    void* unk40;
    void* unk48;
    void* unk50;
    BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> data;
    void* unk70;
    BSReadWriteLock kRWLock;
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* apLock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* apLock);

// src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { BSReadWriteLock_LockForRead(pLock); }
    ~BSAutoReadLock()
    {
        if (pLock)
            BSReadWriteLock_UnlockRead(pLock);
    }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (PlayerCharacter::ScopedInventoryChangeMessageContext)
class PlayerCharacter
{
public:
    class ScopedInventoryChangeMessageContext
    {
    public:
        ScopedInventoryChangeMessageContext(bool abSendMessages, bool abForce);
        ~ScopedInventoryChangeMessageContext();

        bool bOldSendMessages;
    };
};

// The two lambdas of the function (their bodies are separate functions).
struct CollectWornArmorFunctor
{
    TESObjectARMO& rPowerArmorObject;
    BSScrapArray<BGSInventoryItem>& rWornItems;
};

struct MoveArmorToFurnitureFunctor
{
    Actor& rWearer;
    TESObjectREFR*& rpArmorFurniture;
};

BSContainer::ForEachResult PowerArmor_lambda_24d552ec_operator_call(const CollectWornArmorFunctor* apThis, BGSInventoryItem* apItem);
BSContainer::ForEachResult PowerArmor_lambda_6da538b7_operator_call(const MoveArmorToFurnitureFunctor* apThis, BGSInventoryItem* apItem);

// src: PC_PDB_2019 0x1409d0f70
void TransferWornArmorToFurniture(TESObjectREFR* apArmorFurniture, Actor& arWearer, TESObjectARMO& arPowerArmorObject)
{
    PlayerCharacter::ScopedInventoryChangeMessageContext kContext(true, false);
    BSScrapArray<BGSInventoryItem> kWornItems(6);
    {
        CollectWornArmorFunctor kCollect = { arPowerArmorObject, kWornItems };
        BGSInventoryList* pList = arWearer.pInventoryList;
        if (pList)
        {
            BSAutoReadLock kLock(&pList->kRWLock);
            for (BGSInventoryItem& rItem : pList->data)
            {
                if (HasIndexedStackActivity(&rItem, 0) && PowerArmor_lambda_24d552ec_operator_call(&kCollect, &rItem) != BSContainer::FER_CONTINUE)
                    break;
            }
        }
    }
    {
        MoveArmorToFurnitureFunctor kMove = { arWearer, apArmorFurniture };
        for (BGSInventoryItem& rItem : kWornItems)
        {
            if (PowerArmor_lambda_6da538b7_operator_call(&kMove, &rItem) != BSContainer::FER_CONTINUE)
                break;
        }
    }
}
