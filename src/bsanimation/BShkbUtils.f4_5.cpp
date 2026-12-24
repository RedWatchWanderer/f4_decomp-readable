// Functions of bsanimation/BShkbUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x141709d20
namespace ns_LinkBehavior_BSTSmallArray_LoadedBehavior_1 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void virtual01();
    virtual void virtual02();
    virtual void deleteThisReferencedObject() const;

    void addReference() const
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = (oldValue & 0xffff0000) | ((oldValue + 1) & 0xffff);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference() const
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = (oldValue & 0xffff0000) | ((oldValue - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if (static_cast<uint16_t>(newValue) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        mutable long m_memSizeAndRefCount;
        struct {
            uint16_t m_refCount;
            uint16_t m_memSize;
        };
    };
};

class hkbSymbolLinker;
class hkbBehaviorGraphStringData;

class hkbBehaviorGraphData {
public:
    char pad000[0x68];
    hkbBehaviorGraphStringData* m_stringData;  // 68
};

class hkBool {
public:
    hkBool& operator=(bool b)
    {
        m_bool = static_cast<char>(b);
        return *this;
    }
    char m_bool;
};

class hkbBehaviorGraph : public hkReferencedObject {
public:
    char pad010[0xb8];
    hkbBehaviorGraphData* m_data;  // c8
    char pad0d0[0xdb];
    hkBool m_isLinked;  // 1ab
};

template <class TYPE>
class hkRefPtr {
public:
    hkRefPtr(TYPE* e)
    {
        m_pntr = e;
        if (e) {
            e->addReference();
        }
    }
    hkRefPtr(const hkRefPtr& rp)
    {
        m_pntr = rp.m_pntr;
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
    }
    ~hkRefPtr()
    {
        TYPE* p = m_pntr;
        if (p) {
            p->removeReference();
        }
    }
    operator TYPE*() const { return m_pntr; }
    TYPE* operator->() const { return m_pntr; }
    TYPE* val() const { return m_pntr; }

    TYPE* m_pntr;
};

// One behavior graph loaded for a character.
struct LoadedBehavior {
    LoadedBehavior(const LoadedBehavior& rhs);

    hkRefPtr<hkbBehaviorGraph> spBehavior;
};

// The small-buffer block of a BSTSmallArray; bit 31 of the capacity marks the local buffer.
template <uint32_t BUFFER_SIZE>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() const { return (capacity & 0x80000000) ? (void*)local : heap; }

    uint32_t capacity;  // 00
    union {
        void* heap;
        char local[BUFFER_SIZE];
    };  // 08
};

template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator() : item(0) {}
    BSTArrayIterator(T* item) : item(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : item(other.item) {}
    ~BSTArrayIterator() {}
    BSTArrayIterator& operator=(const BSTArrayIterator& other)
    {
        if (this != &other) {
            item = other.item;
        }
        return *this;
    }
    T& operator*() const { return *item; }
    T* operator->() const { return item; }
    BSTArrayIterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

template <class T, uint32_t N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<N * sizeof(T)>, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetItems() const { return static_cast<T*>(this->GetData()); }
    T& operator[](uint32_t index) { return GetItems()[index]; }
    bool empty() const { return size == 0; }
    iterator begin() { return iterator(!size ? nullptr : GetItems()); }
    iterator end() { return iterator(!size ? nullptr : GetItems() + size); }
};

void LinkBehavior_BSTSmallArray_LoadedBehavior_1(BSTSmallArray<LoadedBehavior, 1>& behaviors, hkbSymbolLinker* attributeLinker, hkbSymbolLinker* variableLinker,
                   hkbSymbolLinker* eventLinker, hkbSymbolLinker* characterPropertyLinker);

class hkbBehaviorLinkingUtils {
public:
    static void linkBehaviorAttributes(hkbBehaviorGraph& behavior, hkbSymbolLinker& linker);
    static void linkBehaviorVariables(hkbBehaviorGraph& behavior, hkbSymbolLinker& linker);
    static void linkBehaviorEvents(hkbBehaviorGraph& behavior, hkbSymbolLinker& linker);
    static void linkBehaviorCharacterProperties(hkbBehaviorGraph& behavior, hkbSymbolLinker& linker);

private:
    static void linkSubBehavior(hkbBehaviorGraph& rootBehavior, hkbBehaviorGraph& subBehavior, hkbSymbolLinker* attributeLinker,
                                hkbSymbolLinker* variableLinker, hkbSymbolLinker* eventLinker,
                                hkbSymbolLinker* characterPropertyLinker);
    friend void LinkBehavior_BSTSmallArray_LoadedBehavior_1(BSTSmallArray<LoadedBehavior, 1>& behaviors, hkbSymbolLinker* attributeLinker,
                              hkbSymbolLinker* variableLinker, hkbSymbolLinker* eventLinker,
                              hkbSymbolLinker* characterPropertyLinker);
};

// Links the root behavior's symbols, then each sub-behavior into the root.
void LinkBehavior_BSTSmallArray_LoadedBehavior_1(BSTSmallArray<LoadedBehavior, 1>& behaviors, hkbSymbolLinker* attributeLinker, hkbSymbolLinker* variableLinker,
                   hkbSymbolLinker* eventLinker, hkbSymbolLinker* characterPropertyLinker)
{
    if (!behaviors.empty()) {
        hkRefPtr<hkbBehaviorGraph> spRootBehavior = behaviors[0].spBehavior;
        if (spRootBehavior) {
            spRootBehavior->m_isLinked = true;
            if (spRootBehavior->m_data && spRootBehavior->m_data->m_stringData) {
                hkbBehaviorLinkingUtils::linkBehaviorAttributes(*spRootBehavior, *attributeLinker);
                hkbBehaviorLinkingUtils::linkBehaviorVariables(*spRootBehavior, *variableLinker);
                hkbBehaviorLinkingUtils::linkBehaviorEvents(*spRootBehavior, *eventLinker);
                hkbBehaviorLinkingUtils::linkBehaviorCharacterProperties(*spRootBehavior, *characterPropertyLinker);
            }
            BSTSmallArray<LoadedBehavior, 1>::iterator it;
            it = behaviors.begin();
            BSTSmallArray<LoadedBehavior, 1>::iterator itEnd = behaviors.end();
            for (; it != itEnd; ++it) {
                LoadedBehavior behavior(*it);
                if (behavior.spBehavior) {
                    hkbBehaviorLinkingUtils::linkSubBehavior(*spRootBehavior, *behavior.spBehavior, attributeLinker, variableLinker,
                                                             eventLinker, characterPropertyLinker);
                }
            }
        }
    }
}
}   // namespace ns_LinkBehavior_BSTSmallArray_LoadedBehavior_1

// @f4 0x14170a550
namespace ns_BSResource_Replicate_BShkbUtils {
class BSAnimationDBData;

namespace BShkbHkxDB
{
    struct DBTraits;
}

namespace BSResource
{
    struct EntryBase
    {
        void* pVTable;
        uint32_t uiCtrl;
        volatile long iRefCount;
    };

    // src: RTTI (a base of EntryDBBase)
    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T_DBTraits, class T_EntryDB>
    struct EntryDBTraits
    {
        struct CArgs
        {
        };
    };

    template <class T, class T_CArgs>
    class Entry : public EntryBase
    {
    };

    template <class T_Entry>
    class EntryQueue
    {
    public:
        void Push(T_Entry* apEntry);

        T_Entry* pHead;
        T_Entry* pTail;
        uint64_t uiCount;
    };

    // N rotating queues; an entry pushed with offset k lands k buckets after the current one.
    template <class T_Entry, uint32_t N>
    class EntryBucketQueue
    {
    public:
        void Push(T_Entry* apEntry, uint32_t auiOffset)
        {
            // Q14: the offset is copied, then the current bucket added, as the game's out-of-line Push does.
            uint32_t uiBucket = auiOffset;
            uiBucket += uiCurrentBucket;
            Buckets[uiBucket % N].Push(apEntry);
        }

        EntryQueue<T_Entry> Buckets[N];
        volatile uint32_t uiCurrentBucket;
    };

    template <class T_DBTraits>
    class EntryDB;

    typedef Entry<BSAnimationDBData*, EntryDBTraits<BShkbHkxDB::DBTraits, EntryDB<BShkbHkxDB::DBTraits> >::CArgs> HkxEntry;

    template <class T_Traits>
    struct EntryDBBase : public EntryDBBaseUtil
    {
        // Entries whose last handle went away wait one full turn of the release queue.
        void Release(HkxEntry* apEntry)
        {
            if (ReleaseEntryAction(apEntry))
            {
                ReleaseQueue.Push(apEntry, 31);
            }
        }

        uint8_t pad0[0x22600];
        EntryBucketQueue<HkxEntry, 32> ReleaseQueue;
    };

    // src: RTTI (the first base of EntryDB)
    class IEntryDB
    {
    public:
        uint8_t pad0[0x100];
    };

    template <class T_DBTraits>
    class EntryDB : public IEntryDB, public EntryDBBase<EntryDBTraits<T_DBTraits, EntryDB<T_DBTraits> > >
    {
    public:
        static EntryDB* QInstance();
    };
}

extern BSResource::EntryDB<BShkbHkxDB::DBTraits>* BSTSingletonSDMBase_pinstanceS;

namespace BSResource
{
    template <class T_DBTraits>
    EntryDB<T_DBTraits>* EntryDB<T_DBTraits>::QInstance()
    {
        return BSTSingletonSDMBase_pinstanceS;
    }

    template <class T_Entry, class T_EntryDB>
    class RHandleType
    {
    public:
        RHandleType() : pEntry(0) {}

        explicit RHandleType(T_Entry* apEntry)
        {
            if (apEntry)
            {
                _InterlockedIncrement(&apEntry->iRefCount);
            }
            pEntry = apEntry;
        }

        ~RHandleType()
        {
            Release(pEntry);
        }

        void Swap(RHandleType& arOther)
        {
            if (arOther.pEntry != pEntry)
            {
                T_Entry* pPrevious = pEntry;
                pEntry = arOther.pEntry;
                arOther.pEntry = pPrevious;
            }
        }

        T_Entry* pEntry;

    private:
        static void Release(T_Entry* apEntry)
        {
            if (apEntry)
            {
                T_EntryDB::QInstance()->Release(apEntry);
            }
        }
    };

    template <class T_Entry, class T_EntryDB>
    void Replicate(RHandleType<T_Entry, T_EntryDB>& arDest, const RHandleType<T_Entry, T_EntryDB>& arSource);

    typedef RHandleType<HkxEntry, EntryDB<BShkbHkxDB::DBTraits> > HkxHandle;

    // Gives arDest its own reference to arSource's entry; the handle it held before is released.
    // src: PC_PDB_2019 0x14170a550
    template <>
    void Replicate<HkxEntry, EntryDB<BShkbHkxDB::DBTraits> >(HkxHandle& arDest, const HkxHandle& arSource)
    {
        arDest.Swap(arSource.pEntry ? HkxHandle(arSource.pEntry) : HkxHandle());
    }
}
}   // namespace ns_BSResource_Replicate_BShkbUtils
