#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"

// The game's operator new, which the standard allocator uses here.
inline void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }

#include <functional>

// BSPlatform/BSCreationClubManager.cpp
// src: PC_PDB_2019

template <class T> class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}
    ~BSTArrayConstIterator() {}
    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    BSTArrayConstIterator& operator++() { ++pCurrent; return *this; }
    const T& operator*() const { return *pCurrent; }
    const T* operator->() const { return pCurrent; }

private:
    const T* pCurrent;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() { Clear(); }

    bool QEmpty() const { return size == 0; }
    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(QEmpty() ? nullptr : QItems()); }
    BSTArrayConstIterator<T> end() const { return BSTArrayConstIterator<T>(QEmpty() ? nullptr : QItems() + size); }
    unsigned int Add(const T& arItem)
    {
        unsigned int iindex = AddUninitialized();
        if (iindex != 0xffffffff)
            ConstructItems(iindex, 1, arItem);
        return iindex;
    }

private:
    T* QItems() { return static_cast<T*>(this->QBuffer()); }
    const T* QItems() const { return static_cast<const T*>(this->QBuffer()); }
    unsigned int AddUninitialized() { return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->QAllocSize(), sizeof(T)); }
    void ConstructItems(unsigned int auiIndex, unsigned int auiCount, const T& arSource);
    void DestructItems(unsigned int auiIndex, unsigned int auiCount)
    {
        T* pitem = QItems() + auiIndex;
        for (unsigned int i = 0; i < auiCount; i++, pitem++)
            pitem->~T();
    }
    void Clear()
    {
        if (this->QBuffer())
        {
            DestructItems(0, size);
            this->Deallocate();
            size = 0;
        }
    }
};

namespace BSPlatform
{
    enum BNetResult
    {
        BNET_SUCCESS = 0
    };

    class BSCreation
    {
    public:
        ~BSCreation();

        bool bIsBrief;
        bool bIsOwned;
        bool bIsBundle;
        unsigned char unk03[0x105];
    };

    typedef BSTArray<unsigned int, BSTArrayHeapAllocator> EntitlementIdList;
    typedef BSTArray<BSCreation, BSTArrayHeapAllocator> CreationList;
    typedef std::function<void(BNetResult, unsigned __int64, const EntitlementIdList&)> EntitlementListCallback;
    typedef std::function<void(BNetResult, unsigned __int64, const CreationList&)> CreationListCallback;

    class BSCreationClubManager
    {
    public:
        unsigned __int64 GetBundleChildCreationsAsync(const char* apCatalogItemId, CreationListCallback aCallback);

    private:
        unsigned __int64 GetVccsCatalogItemEntitlementListAsync(const char* apCatalogItemId, EntitlementListCallback aCallback);
        unsigned __int64 GetCreationsListFromVccsEntitlementsAsync(const EntitlementIdList& arEntitlementIdList, CreationListCallback aCallback);
    };
}

// src: PC_PDB_2019 0x1425c7470
// Asks for the entitlements of a bundle, and with their ids for the creations that belong to them. The caller gets those that are not
// bundles themselves.
unsigned __int64 BSPlatform::BSCreationClubManager::GetBundleChildCreationsAsync(const char* apCatalogItemId, CreationListCallback aCallback)
{
    unsigned __int64 uirequestId = GetVccsCatalogItemEntitlementListAsync(apCatalogItemId,
        [this, aCallback](BNetResult aeResult, unsigned __int64 auiOriginalRequestId, const EntitlementIdList& arEntitlementIdList)
        {
            if (aeResult == BNET_SUCCESS && !arEntitlementIdList.QEmpty())
            {
                GetCreationsListFromVccsEntitlementsAsync(arEntitlementIdList,
                    [aCallback, auiOriginalRequestId](BNetResult aeResult, unsigned __int64, const CreationList& arCreations)
                    {
                        CreationList creations;
                        if (aeResult == BNET_SUCCESS)
                        {
                            for (BSTArrayConstIterator<BSCreation> it = arCreations.begin(); it != arCreations.end(); ++it)
                            {
                                if (!it->bIsBundle)
                                    creations.Add(*it);
                            }
                        }
                        if (aCallback)
                            aCallback(aeResult, auiOriginalRequestId, creations);
                    });
            }
            else if (aCallback)
                aCallback(aeResult, auiOriginalRequestId, CreationList());
        });
    return uirequestId;
}
