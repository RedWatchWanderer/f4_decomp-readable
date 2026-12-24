// Functions of bshavok/BSClothExtraData in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "NiExtraData.h"
#include "Setting.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include <new>

// @f4 0x141da5d80
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSClothExtraData_LoadBinary {
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x141da5d80

struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }
    uint32_t uiPrevious;
};

class hkClass {
public:
    const char* getName() const;
};

class hkRootLevelContainer {
public:
    ~hkRootLevelContainer();
    void* findObjectByType(const char* apTypeName, const void* apPrevObject = 0) const;
};
// hkRootLevelContainer's scalar deleting destructor (non-virtual), which the game calls for `delete`
void* hkRootLevelContainer_scalar_deleting_dtor(hkRootLevelContainer* apThis, unsigned int auiFlags);

class hclClothData : public hkReferencedObject {};
class hkaSkeleton : public hkReferencedObject {};
class hclClothInstance : public hkReferencedObject {};
class hclBSWorld : public hkReferencedObject {};

const hkClass& hclClothData_staticClass();   // hclClothData::staticClass
const hkClass& hkaSkeleton_staticClass();   // hkaSkeleton::staticClass

class NiStream;
namespace bhkStream {
    unsigned int LoadBinary(NiStream& arStream, hkRootLevelContainer*& arpRoot);
}

namespace BSCRC32 {
    void GenerateCRC(uint32_t& aruiCRC, uint64_t auiValue, uint32_t auiSeed);
}

// BSTArray<T, BSTArrayHeapAllocator>
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    template <class P>
    void Add(P* apItem) {
        uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this), capacity, sizeof(T));
        if (uiIndex != uint32_t(-1)) {
            T* pSlot = static_cast<T*>(data) + uiIndex;
            new (pSlot) T(apItem);
        }
    }
};

struct NoOpPreviousValueFunctor {};

// BSTSet<hkRefPtr<hkaSkeleton>, BSTScatterTableDefaultHashPolicy>
struct SkeletonSetType {
    uint64_t uiPad;
    struct Kernel {
        uint32_t uiPad00;
        uint32_t uiSize;
        uint32_t uiFree;
        uint32_t uiLastFree;
        uint64_t uiSentinel;
        uint64_t uiPad18;
        void* pEntries;
    } kKernel;

    void Insert(const hkRefPtr<hkaSkeleton>& arKey);
};

bool BSTScatterTableKernel_SetAt_BSClothExtraData(SkeletonSetType::Kernel* apKernel, void* apEntries, uint32_t auiHash, const hkRefPtr<hkaSkeleton>& arKey,
                   const hkRefPtr<hkaSkeleton>& arValue, NoOpPreviousValueFunctor& arFunctor);   // SetAt<NoOpPreviousValueFunctor>
void BSTScatterTableBase_Rehash_BSClothExtraData(SkeletonSetType::Kernel* apKernel);   // Rehash

inline uint32_t HashKey(const hkRefPtr<hkaSkeleton>& arKey) {
    uint32_t uiHash;
    BSCRC32::GenerateCRC(uiHash, reinterpret_cast<uint64_t>(arKey.val()), 0);
    return uiHash;
}

inline void SkeletonSetType::Insert(const hkRefPtr<hkaSkeleton>& arKey) {
    const uint32_t uiHash = HashKey(arKey);
    NoOpPreviousValueFunctor kFunctor;
    while (!BSTScatterTableKernel_SetAt_BSClothExtraData(&kKernel, kKernel.pEntries, uiHash, arKey, arKey, kFunctor))
        BSTScatterTableBase_Rehash_BSClothExtraData(&kKernel);
}

class BSClothExtraData : public NiExtraData {
public:
    virtual void LoadBinary(NiStream& arStream);

    BSTArray<hkRefPtr<hclClothData> > ClothDataA;
    SkeletonSetType SkeletonSet;
    BSTArray<hkRefPtr<hclClothInstance> > ClothInstanceA;
    hkRefPtr<hclBSWorld> spClothWorld;
};

void BSClothExtraData::LoadBinary(NiStream& arStream) {
    MemoryContextScope kScope(0x32);
    hkRootLevelContainer* prootContainer = 0;
    bhkStream::LoadBinary(arStream, prootContainer);
    if (prootContainer) {
        for (hclClothData* pClothData = static_cast<hclClothData*>(prootContainer->findObjectByType(hclClothData_staticClass().getName()));
             pClothData;
             pClothData = static_cast<hclClothData*>(prootContainer->findObjectByType(hclClothData_staticClass().getName(), pClothData)))
            ClothDataA.Add(pClothData);
        for (hkaSkeleton* pSkeleton = static_cast<hkaSkeleton*>(prootContainer->findObjectByType(hkaSkeleton_staticClass().getName()));
             pSkeleton;
             pSkeleton = static_cast<hkaSkeleton*>(prootContainer->findObjectByType(hkaSkeleton_staticClass().getName(), pSkeleton)))
        {
            hkRefPtr<hkaSkeleton> spSkeleton(pSkeleton);
            // the key handed to the set is a plain copy of the pointer; the reference is held by spSkeleton
            hkaSkeleton* pKey = spSkeleton;
            SkeletonSet.Insert(reinterpret_cast<const hkRefPtr<hkaSkeleton>&>(pKey));
        }
        if (prootContainer)
            hkRootLevelContainer_scalar_deleting_dtor(prootContainer, 1);
    }
}
}   // namespace ns_BSClothExtraData_LoadBinary
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x141da64a0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSClothExtraData_ctor_BSClothExtraData {
#define BSTARRAY_SPECIAL_MEMBERS

// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

extern __declspec(thread) int etMemContextS_2;

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS_2))
    {
        etMemContextS_2 = eContext;
    }
    ~AutoMemContext() { etMemContextS_2 = eOldContext; }

    MEM_CONTEXT eOldContext;
};

class hclClothData : public hkReferencedObject
{
};
class hclClothInstance : public hkReferencedObject
{
};
class hclBSWorld : public hkReferencedObject
{
};
class hkaSkeleton : public hkReferencedObject
{
};

namespace BSContainer
{
    // src: reasoned (the callees return 1 to go on)
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// The name of the extra data block (a BSFixedString global).
extern BSFixedString BSClothExtraData_ExtraDataStr;
// The scatter table's empty-chain sentinel (0xDEADBEEF).
extern uint32_t BSTScatterTableKernel_deadbeef_378;

class NiExtraData
{
public:
    NiExtraData(const BSFixedString& arName);
    virtual ~NiExtraData();

    uint32_t uiRefCount; // 0x08
    BSFixedString kName; // 0x10
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray();

    // the game's map has template copies taking the element's raw pointer (Add<hkbBehaviorGraph*>)
    template <class Arg>
    uint32_t Add(Arg aArg)
    {
        uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
        if (uiIndex != (uint32_t)-1)
            new (static_cast<T*>(this->data) + uiIndex) T(aArg);
        return uiIndex;
    }
};

struct BSTScatterTableDefaultHashPolicy
{
};

// Field names are guesses.
template <class Key, class HashPolicy>
class BSTSet
{
public:
    BSTSet() : uiSize(0), uiFree(0), uiLastFree(0), pSentinel(&BSTScatterTableKernel_deadbeef_378), pEntries(0) {}
    ~BSTSet();

    uint64_t uiHashPad;   // 0x00
    uint32_t uiPad;       // 0x08
    uint32_t uiSize;      // 0x0c
    uint32_t uiFree;      // 0x10
    uint32_t uiLastFree;  // 0x14
    void* pSentinel;      // 0x18
    uint64_t uiAllocPad;  // 0x20
    void* pEntries;       // 0x28
};

struct BSTObjectArenaScrapAlloc
{
    void* pScrapHeap; // name is a guess
};

template <class T, class Allocator, unsigned int N>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        T Items[N];
        Page* pNext;
    };

    // src: reasoned
    class const_iterator
    {
    public:
        const_iterator(const T* apPos, const Page* apPage) : pPos(apPos), pPage(apPage) {}
        const T& operator*() const { return *pPos; }
        bool operator!=(const const_iterator& arOther) const { return pPos != arOther.pPos; }
        const_iterator& operator++()
        {
            ++pPos;
            if (pPos >= pPage->Items + N) {
                pPage = pPage->pNext;
                if (pPage)
                    pPos = pPage->Items;
            }
            return *this;
        }

        const T* pPos;
        const Page* pPage;
    };

    const_iterator end() const
    {
        const T* pPos = reinterpret_cast<const T*>(pCurrAddPos);
        if (pCurr && pPos >= pCurr->Items + N && pCurr->pNext)
            pPos = pCurr->pNext->Items;
        return const_iterator(pPos, 0);
    }
    const_iterator begin() const
    {
        return pCurrHeadPos == pCurrAddPos ? end()
                                           : const_iterator(pHead ? reinterpret_cast<const T*>(pCurrHeadPos) : 0, pHead);
    }

    Page* pHead;        // 0x08
    Page** ppTail;      // 0x10
    Page* pCurr;        // 0x18
    Page* pAvail;       // 0x20
    char* pCurrAddPos;  // 0x28
    char* pCurrHeadPos; // 0x30
    unsigned int Size;  // 0x38
};

template <class Key, class Value, class Entry, class Allocator, unsigned int N, unsigned int Mode>
class BSTBTreePolicy
{
public:
    struct Node
    {
        Entry* pEntries[6];   // 0x00
        Node* pChildren[7];   // 0x30
        unsigned int uiCount; // 0x68
    };

    template <class Functor>
    static BSContainer::ForEachResult IterateNode(const Node* apNode, const Functor& arFunctor)
    {
        unsigned int uiCount = apNode->uiCount;
        if (uiCount) {
            Entry* const* ppEntry = apNode->pEntries;
            Node* const* ppChild = apNode->pChildren;
            for (; uiCount; --uiCount, ++ppEntry, ++ppChild) {
                if (*ppChild && BSTBTreePolicy_IterateNode_BSClothExtraData(*ppChild, arFunctor) != BSContainer::kContinue)
                    return BSContainer::kStop;
                if (arFunctor(**ppEntry) != BSContainer::kContinue)
                    return BSContainer::kStop;
            }
            if (*ppChild)
                return BSTBTreePolicy_IterateNode_BSClothExtraData(*ppChild, arFunctor);
        }
        return BSContainer::kContinue;
    }
};

template <class Key, class Value, class Entry, class Allocator, unsigned int N, unsigned int Mode>
class BSTBTree : public Allocator, public BSTBTreePolicy<Key, Value, Entry, Allocator, N, Mode>
{
public:
    typedef BSTBTreePolicy<Key, Value, Entry, Allocator, N, Mode> Policy;

    template <class Functor>
    void ForEach(const Functor& arFunctor) const
    {
        if (pRoot)
            Policy::IterateNode(pRoot, arFunctor);
    }

    unsigned int uiActiveEntry;
    unsigned int uiAllocatedSize;
    typename Policy::Node* pRoot;
    typename Policy::Node* pAvailNodes;
};

template <class Key>
class BSTScrapSet
{
public:
    struct Entry
    {
        Key kKey;
    };

    template <class Functor>
    struct SetForEachConstShimFunctor
    {
        SetForEachConstShimFunctor(Functor& arFunctor) : rFunctor(arFunctor) {}
        BSContainer::ForEachResult operator()(const Entry& arEntry) const { return lambda_85e82267_operator_call(&rFunctor, arEntry.kKey); }

        Functor& rFunctor;
    };

    template <class Functor>
    void ForEach(Functor& arFunctor) const
    {
        SetForEachConstShimFunctor<Functor> kShim(arFunctor);
        Map.ForEach(kShim);
    }

    BSTBTree<Key, Key, Entry, BSTObjectArenaScrapAlloc, 128, 0> Map;
};

class BSClothExtraData : public NiExtraData
{
public:
    BSClothExtraData(BSTObjectArena<hkRefPtr<hclClothData>, BSTObjectArenaScrapAlloc, 32> const& arClothDataA,
                     BSTScrapSet<hkRefPtr<hkaSkeleton> > const& arSkeletonSet);

    BSTArray<hkRefPtr<hclClothData>, BSTArrayHeapAllocator> ClothDataA;              // 0x18
    BSTSet<hkRefPtr<hkaSkeleton>, BSTScatterTableDefaultHashPolicy> SkeletonSet;     // 0x30
    BSTArray<hkRefPtr<hclClothInstance>, BSTArrayHeapAllocator> ClothInstanceA;      // 0x60
    hkRefPtr<hclBSWorld> spClothWorld;                                               // 0x78
};

// The constructor's lambda: adds one skeleton to SkeletonSet.
struct lambda_85e82267b551e5ecce0eceadf7e0b186
{
    BSContainer::ForEachResult operator()(const hkRefPtr<hkaSkeleton>& arspSkeleton) const;

    BSClothExtraData* pThis;
};

typedef BSTScrapSet<hkRefPtr<hkaSkeleton> >::SetForEachConstShimFunctor<lambda_85e82267b551e5ecce0eceadf7e0b186> SkeletonShim;
typedef BSTBTree<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, BSTScrapSet<hkRefPtr<hkaSkeleton> >::Entry,
                 BSTObjectArenaScrapAlloc, 128, 0> SkeletonTree;

// The game's own copies for this lambda: the lambda body, and BSTBTreePolicy::IterateNode for deeper nodes (found by ADL).
BSContainer::ForEachResult lambda_85e82267_operator_call(const lambda_85e82267b551e5ecce0eceadf7e0b186* apClosure,
                                         const hkRefPtr<hkaSkeleton>& arspSkeleton);
BSContainer::ForEachResult BSTBTreePolicy_IterateNode_BSClothExtraData(const SkeletonTree::Node* apNode, const SkeletonShim& arFunctor);

// src: PC_PDB_2019 0x141da64a0
BSClothExtraData::BSClothExtraData(BSTObjectArena<hkRefPtr<hclClothData>, BSTObjectArenaScrapAlloc, 32> const& arClothDataA,
                                   BSTScrapSet<hkRefPtr<hkaSkeleton> > const& arSkeletonSet)
    : NiExtraData(BSClothExtraData_ExtraDataStr)
{
    AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(50), false, 0, 0);
    for (const hkRefPtr<hclClothData>& spClothData : arClothDataA)
        ClothDataA.Add(spClothData.val());

    lambda_85e82267b551e5ecce0eceadf7e0b186 kAddSkeleton = { this };
    arSkeletonSet.ForEach(kAddSkeleton);
}
}   // namespace ns_BSClothExtraData_ctor_BSClothExtraData
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
