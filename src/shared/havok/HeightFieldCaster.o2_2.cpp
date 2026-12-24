// Functions of shared/havok/HeightFieldCaster in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include <cstdint>

// @f4 0x1400670b0
namespace ns_BSTScatterTableBase_Rehash_HeightFieldCaster_2 {
// Grows a heap-allocated scatter table to twice its size and moves every used entry into the new block.

// The engine heap.  src: PC_PDB_2019
class MemoryManager {
public:
    // src: PC_PDB_2019 0x1400048a0
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::Instance()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// src: PC_PDB_2019
namespace BSCRC32 {
    // src: PC_PDB_2019 0x141b10830
    void GenerateCRC(uint32_t& crc, uint64_t value, uint32_t seed);
}

// src: PC_PDB_2019
class TESObjectCELL;

// Stores only the key; a set entry has no separate value.  src: PC_PDB_2019
struct BSTSetKeyValuePolicy {
};

// src: PC_PDB_2019
template <class Key>
struct BSTScatterTableDefaultHashPolicy {
    uint32_t operator()(Key key) const
    {
        uint32_t crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(key), 0);
        return crc;
    }
};

// One slot of a scatter table; `next` is null while the slot is free.  src: PC_PDB_2019
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

// A set entry keeps the key only.  src: PC_PDB_2019
template <class Key, class Value>
struct BSTScatterTableEntry<Key, Value, BSTSetKeyValuePolicy> {
    Key key;
    BSTScatterTableEntry* next;
};

// Keeps the entry block on the engine heap.  src: PC_PDB_2019
template <class Entry>
struct BSTScatterTableHeapAllocator {
    Entry* Allocate(uint32_t count)
    {
        return static_cast<Entry*>(MemoryManager::Instance().Allocate(count * sizeof(Entry), 0, false));
    }
    void Deallocate(Entry* block) { MemoryManager::Instance().Deallocate(block, false); }

    uint64_t unk00;
    Entry* entries;
};

// src: PC_PDB_2019
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, uint32_t MinSize>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
    typedef Allocator AllocatorType;
    enum { MinimumSize = MinSize };
};

// The table bookkeeping and the algorithms on a block of entries.  src: PC_PDB_2019
template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::EntryType Entry;

    // src: PC_PDB_2019
    bool SetAt(Entry* entries, uint32_t hash, Entry* source);

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    Entry* sentinel;
};

// A scatter table with its entry block.  src: PC_PDB_2019
template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::HashPolicyType HashPolicy;

    typename Traits::AllocatorType allocator;

private:
    // src: PC_PDB_2019
    void Rehash();
};

template <class Traits>
void BSTScatterTableBase<Traits>::Rehash()
{
    uint32_t oldCapacity = this->capacity;
    Entry* oldEntries = allocator.entries;
    uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : Traits::MinimumSize;
    Entry* newEntries = allocator.Allocate(newCapacity);
    this->capacity = newCapacity;
    this->free = newCapacity;
    allocator.entries = newEntries;
    this->lastFree = newCapacity;
    if (newEntries) {
        for (uint32_t i = newCapacity; i; --i) {
            newEntries->next = 0;
            ++newEntries;
        }
    }
    if (oldEntries) {
        Entry* entry = oldEntries;
        uint32_t count = oldCapacity;
        while (count) {
            --count;
            if (entry->next) {
                this->SetAt(allocator.entries, HashPolicy()(entry->key), entry);
            }
            ++entry;
        }
        allocator.Deallocate(oldEntries);
    }
}

typedef BSTScatterTableEntry<const TESObjectCELL*, const TESObjectCELL*, BSTSetKeyValuePolicy> TableEntry;
typedef BSTScatterTableTraits<const TESObjectCELL*, const TESObjectCELL*, BSTSetKeyValuePolicy,
    BSTScatterTableDefaultHashPolicy<const TESObjectCELL*>, BSTScatterTableHeapAllocator<TableEntry>, 8> TableTraits;

// src: PC_PDB_2019 0x1400670b0
template void BSTScatterTableBase<TableTraits>::Rehash();
}   // namespace ns_BSTScatterTableBase_Rehash_HeightFieldCaster_2

// @f4 0x1400671f0
namespace ns_BSTScatterTableKernel_SetAt_HeightFieldCaster_3 {
struct ScatterEntry {
    uint64_t key;
    uint8_t val[8];
    ScatterEntry* next;
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_HeightFieldCaster(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, ScatterEntry* srcEntry);
};

// src: PC_PDB_2019 0x1400671f0
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, ScatterEntry* srcEntry) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            memcpy_s(entry, sizeof(ScatterEntry), srcEntry, sizeof(ScatterEntry));
            entry->next = sentinel;
            --freeCount;
            result = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_HeightFieldCaster(this, entries);
            uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&existingHash, entry->key, 0);
            ScatterEntry* home = &entries[existingHash & (capacity - 1)];
            if (entry == home) {
                memcpy_s(freeEntry, sizeof(ScatterEntry), srcEntry, sizeof(ScatterEntry));
                freeEntry->next = entry->next;
                entry->next = freeEntry;
            } else {
                while (home->next != entry) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                home->next = freeEntry;
                memcpy_s(entry, sizeof(ScatterEntry), srcEntry, sizeof(ScatterEntry));
                entry->next = sentinel;
            }
            result = true;
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_HeightFieldCaster_3

// @f4 0x140067340
namespace ns_BSTScatterTableKernel_SetAt_HeightFieldCaster_4 {
struct ScatterEntry {
    uint64_t key;
    ScatterEntry* next;
};

struct ScatterTable;

extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    __forceinline ScatterEntry* GetNewEntry(ScatterEntry* entries) {
        ScatterEntry* freeEntry = 0;
        if (freeCount) {
            uint32_t mask = capacity - 1;
            do {
                lastFreeIndex = (lastFreeIndex - 1) & mask;
                ScatterEntry* cand = &entries[lastFreeIndex];
                if (!cand->next) {
                    freeEntry = cand;
                }
            } while (!freeEntry);
            --freeCount;
        }
        return freeEntry;
    }
    bool SetAt(ScatterEntry* entries, uint32_t hash, ScatterEntry* srcEntry);
};

// src: PC_PDB_2019 0x140067340
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, ScatterEntry* srcEntry) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            memcpy_s(entry, sizeof(ScatterEntry), srcEntry, sizeof(ScatterEntry));
            entry->next = sentinel;
            --freeCount;
            result = true;
        } else {
            ScatterEntry* freeEntry = GetNewEntry(entries);
            uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&existingHash, entry->key, 0);
            ScatterEntry* home = &entries[existingHash & (capacity - 1)];
            if (entry == home) {
                memcpy_s(freeEntry, sizeof(ScatterEntry), srcEntry, sizeof(ScatterEntry));
                freeEntry->next = entry->next;
                entry->next = freeEntry;
            } else {
                while (home->next != entry) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                home->next = freeEntry;
                memcpy_s(entry, sizeof(ScatterEntry), srcEntry, sizeof(ScatterEntry));
                entry->next = sentinel;
            }
            result = true;
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_HeightFieldCaster_4

// @f4 0x1400674e0
namespace ns_BSTBTreePolicy_SetAtImpl_TESObjectREFR_TESObjectREFR {
struct TESObjectREFR;

// B-tree node: entry elements at 0x00, child links at 0x30, used count at 0x68.
struct Node {
    TESObjectREFR* Entries[6];
    Node* pNodes[7];
    unsigned int uiUsedEntries;
};

// Batched set of entries accumulated during insertion.
struct EntryAccum {
    TESObjectREFR* EntryElem;
    Node* pNode;
};

struct NoOpFunctor {};

// Tracks whether the previous-value functor was actually invoked.
struct PreviousValueInvokedDetect {
    NoOpFunctor* rHandler;
    unsigned int uiUniqueKey;
};

struct BSTBTreePolicy {
    char pad0[8];
    unsigned int uiActiveEntry;
    unsigned int uiAllocatedSize;
    Node* pRoot;
    Node* pAvailNodes;
};

extern "C" bool BSTBTreePolicy_InsertEntry_HeightFieldCaster(BSTBTreePolicy*, Node*, unsigned int*, EntryAccum*,
                              TESObjectREFR* const&, TESObjectREFR* const&,
                              PreviousValueInvokedDetect*, bool);
extern "C" Node* BSTObjectArenaScrapAlloc_Allocate(BSTBTreePolicy*, unsigned int);

// src: PC_PDB_2019 0x1400674e0
bool BSTBTreePolicy_SetAtImpl_TESObjectREFR_TESObjectREFR(BSTBTreePolicy* thisPtr, TESObjectREFR* const& arKey,
                   TESObjectREFR* const& arValue)
{
    Node* pAvailNodes;
    if (thisPtr->pRoot == nullptr)
    {
        pAvailNodes = thisPtr->pAvailNodes;
        if (pAvailNodes != nullptr)
        {
            thisPtr->pAvailNodes = pAvailNodes->pNodes[0];
        }
        else
        {
            pAvailNodes = BSTObjectArenaScrapAlloc_Allocate(thisPtr, 0x80);
            thisPtr->uiAllocatedSize += 6;
        }
        pAvailNodes->uiUsedEntries = 0;
        thisPtr->pRoot = pAvailNodes;
        pAvailNodes->pNodes[0] = nullptr;
    }
    Node* pRoot = thisPtr->pRoot;

    EntryAccum arAccum;
    PreviousValueInvokedDetect arPreviousValue;
    NoOpFunctor functor;
    unsigned int aruiHeightModified;

    arPreviousValue.rHandler = &functor;
    arAccum.pNode = nullptr;
    aruiHeightModified = 0;
    arPreviousValue.uiUniqueKey = 1;

    bool inserted = BSTBTreePolicy_InsertEntry_HeightFieldCaster(thisPtr, pRoot, &aruiHeightModified, &arAccum,
                                  arKey, arValue, &arPreviousValue, false);
    if (aruiHeightModified != 0)
    {
        Node* v10 = thisPtr->pAvailNodes;
        if (v10 != nullptr)
        {
            thisPtr->pAvailNodes = v10->pNodes[0];
        }
        else
        {
            v10 = BSTObjectArenaScrapAlloc_Allocate(thisPtr, 0x80);
            thisPtr->uiAllocatedSize += 6;
        }
        v10->uiUsedEntries = 1;
        v10->pNodes[0] = pRoot;
        v10->Entries[0] = arAccum.EntryElem;
        v10->pNodes[1] = arAccum.pNode;
        thisPtr->pRoot = v10;
    }
    thisPtr->uiActiveEntry += arPreviousValue.uiUniqueKey;
    return inserted;
}
}   // namespace ns_BSTBTreePolicy_SetAtImpl_TESObjectREFR_TESObjectREFR

// @f4 0x140067600
namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectREFR_NiPointer_TESObjectREFR {
// Inserts a key and its value into a scatter table keyed by 64-bit values, growing the table until the
// insertion succeeds.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, key, 0);
    return hash;
}

// BSTScatterTable<uint64_t, uint64_t, ...> (src: the symbol map's name of the grow function); a private stand-in
// until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    // Inserts into a table with room; false when it has none. The last argument is a one-byte out flag that
    // this callee leaves unset.
    bool BSTScatterTableKernel_SetAt_HeightFieldCaster(Entry* table, uint32_t hash, const uint64_t& key, const uint64_t& value, bool& flag);
    void BSTScatterTableBase_Rehash_HeightFieldCaster();  // grows the table
    void BSTScatterTableBase_SetAtImpl_TESObjectREFR_NiPointer_TESObjectREFR(const uint64_t& key, const uint64_t& value);

    unsigned char unknown000[0x20];
    Entry* entries;
};

void ScatterTable::BSTScatterTableBase_SetAtImpl_TESObjectREFR_NiPointer_TESObjectREFR(const uint64_t& key, const uint64_t& value)
{
    uint32_t hash = HashKey(key);
    bool flag;
    while (!BSTScatterTableKernel_SetAt_HeightFieldCaster(entries, hash, key, value, flag))
        BSTScatterTableBase_Rehash_HeightFieldCaster();
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectREFR_NiPointer_TESObjectREFR

// @f4 0x140067690
namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectCELL_TESObjectCELL {
class TESObjectCELL;
struct BSTSetKeyValuePolicy;

namespace BSCRC32 { void GenerateCRC(unsigned int& aResult, unsigned __int64 aData, unsigned int aSeed); }

template <class T> struct BSTScatterTableDefaultHashPolicy {
	unsigned int operator()(const T& aKey) const {
		unsigned int hash;
		BSCRC32::GenerateCRC(hash, (unsigned __int64)aKey, 0);
		return hash;
	}
};
template <class K, class V, class P> struct BSTScatterTableEntry { V value; BSTScatterTableEntry* next; };
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, class P, class H, class A, unsigned int N> struct BSTScatterTableTraits {};

template <class Traits> class BSTScatterTableKernel;
template <class K, class V, class P, class H, class A, unsigned int N>
class BSTScatterTableKernel<BSTScatterTableTraits<K, V, P, H, A, N> > {
public:
	typedef BSTScatterTableEntry<K, V, P> Entry;
	struct NoOpPreviousValueFunctor {};
	template <class F> bool SetAt(Entry* apEntries, unsigned int aHash, const K& aKey, const V& aValue, F& aFunctor);
	uint64_t unk00;
	uint32_t unk08;
	uint32_t uiCapacity;
	uint32_t uiFree;
	uint32_t uiLastFree;
	Entry* pSentinel;
	Entry* pEntries;
};

template <class Traits> class BSTScatterTableBase;
template <class K, class V, class P, class H, class A, unsigned int N>
class BSTScatterTableBase<BSTScatterTableTraits<K, V, P, H, A, N> > : public BSTScatterTableKernel<BSTScatterTableTraits<K, V, P, H, A, N> > {
	typedef BSTScatterTableKernel<BSTScatterTableTraits<K, V, P, H, A, N> > Kernel;
	void Rehash();
protected:
	bool SetAtImpl(const K& aKey, const V& aValue);
};

typedef BSTScatterTableTraits<const TESObjectCELL*, const TESObjectCELL*, BSTSetKeyValuePolicy,
	BSTScatterTableDefaultHashPolicy<const TESObjectCELL*>,
	BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESObjectCELL*, const TESObjectCELL*, BSTSetKeyValuePolicy> >, 8> CellTraits;

// src: PC_PDB_2019 0x140067690
template <>
bool BSTScatterTableBase<CellTraits>::SetAtImpl(const TESObjectCELL* const& aKey, const TESObjectCELL* const& aValue)
{
	Kernel::NoOpPreviousValueFunctor functor;
	unsigned int hash = BSTScatterTableDefaultHashPolicy<const TESObjectCELL*>()(aKey);
	bool result;
	while (!(result = this->SetAt(this->pEntries, hash, aKey, aValue, functor))) {
		Rehash();
	}
	return result;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectCELL_TESObjectCELL

// @f4 0x140067850
namespace ns_BSTBTreePolicy_ShiftRight_HeightFieldCaster {
// src: PC_PDB_2019 0x140067850

class TESObjectREFR;

template <class T>
class BSTScrapSet
{
public:
    struct Entry
    {
        T m_key;
    };
};

struct BSTObjectArenaScrapAlloc
{
};

template <class Key, class Value, class Entry, class Allocator, int MaxEntries, int Flags>
class BSTBTreePolicy
{
public:
    struct Node
    {
        Entry m_entries[7];
        Node* m_children[8];
    };

private:
    static void ShiftRight(Node* apNode, unsigned int auiStart, unsigned int auiEnd);
};

template <class Key, class Value, class Entry, class Allocator, int MaxEntries, int Flags>
void BSTBTreePolicy<Key, Value, Entry, Allocator, MaxEntries, Flags>::ShiftRight(Node* apNode, unsigned int auiStart, unsigned int auiEnd)
{
    unsigned int count = auiEnd - auiStart;
    if (count == 0)
        return;

    memmove_s(apNode->m_entries + auiStart + 1, count * sizeof(Entry),
              apNode->m_entries + auiStart, count * sizeof(Entry));
    memmove_s(apNode->m_children + auiStart + 1, count * sizeof(Node*),
              apNode->m_children + auiStart, count * sizeof(Node*));
}

template class BSTBTreePolicy<TESObjectREFR*, TESObjectREFR*, BSTScrapSet<TESObjectREFR*>::Entry, BSTObjectArenaScrapAlloc, 128, 0>;
}   // namespace ns_BSTBTreePolicy_ShiftRight_HeightFieldCaster

// @f4 0x1400678f0
namespace ns_hkArrayBase_hknpCollisionResult_clearAndDeallocate {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Memory/Allocator/hkMemoryAllocator.h
// src: PC_PDB_2019 0x1400678f0 (void hkArrayBase<struct hknpCollisionResult>::_clearAndDeallocate(class hkMemoryAllocator &))

struct hknpCollisionResult
{
    uint8_t unknown000[0x60];
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
    virtual void* bufAlloc(int& reqNumBytesInOut);
    // src: PC_PDB_2019 0x14174c9b0 (hkMemoryAllocator::bufFree)
    virtual void bufFree(void* p, int numBytes);
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF), DONT_DEALLOCATE_FLAG = int(0x80000000) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    void clear() { m_size = 0; }
    void _clearAndDeallocate(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
    {
        const int SIZE_ELEM = sizeof(T);
        int numBytes = getCapacity() * SIZE_ELEM;
        void* dataPtr = m_data;
        alloc.bufFree(dataPtr, numBytes);
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template void hkArrayBase<hknpCollisionResult>::_clearAndDeallocate(hkMemoryAllocator& alloc);
}   // namespace ns_hkArrayBase_hknpCollisionResult_clearAndDeallocate

// @f4 0x140067af0
namespace ns_hknpFlippedGetClosestPointsQueryCollector_addHit {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?addHit@hknpFlippedGetClosestPointsQueryCollector@@UEAAXAEBUhknpCollisionResult@@@Z
// unit:   -Zi -Wall -WX -O2 -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -YuAppPCH.h -Gd -TP
// source: Shared/Havok/HeightFieldCaster.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
struct hknpBodyId;
struct hknpBodyIdBaseDiscriminant;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryType;
struct hknpCollisionResult;
class hknpFlippedGetClosestPointsQueryCollector;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
	virtual void reset() = 0;   // slot 2: real name, read from hknpClosestHitCollector's vtable in the exe (PDB names the overrides)
	virtual void addHit(hknpCollisionResult const & hit) = 0;
	int m_hints;
	hkSimdFloat32 m_earlyOutThreshold;
};
class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
	virtual void addHit(hknpCollisionResult const & flippedHit);
	hknpCollisionQueryCollector* m_childCollector;
};
struct hknpBodyId : public hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>
{
	hknpBodyId() {}
	explicit hknpBodyId(int value) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(value) {}
	hknpBodyId(const hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(handle) {}
};
struct hknpCollisionQueryType
{
	enum Enum {};
};
struct hknpMaterialId : public hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>
{
	hknpMaterialId() {}
	explicit hknpMaterialId(int value) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(value) {}
	hknpMaterialId(const hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>& handle) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(handle) {}
};
struct hknpCollisionResult
{
	struct BodyInfo;
	struct BodyInfo
	{
		hknpBodyId m_bodyId;
		hknpMaterialId m_shapeMaterialId;
		hkPadSpu<unsigned int> m_shapeKey;
		hkPadSpu<unsigned int> m_shapeCollisionFilterInfo;
		hkPadSpu<unsigned __int64> m_shapeUserData;
	};
	hkVector4f m_position;
	hkVector4f m_normal;
	hkPadSpu<float> m_fraction;
	hknpCollisionResult::BodyInfo m_queryBodyInfo;
	hknpCollisionResult::BodyInfo m_hitBodyInfo;
	hknpCollisionQueryType::Enum m_queryType;
	hkPadSpu<unsigned int> m_hitResult;
};
struct hknpBodyIdBaseDiscriminant
{
};
struct hknpMaterialIdBaseDiscriminant
{
};
void hknpFlippedGetClosestPointsQueryCollector::addHit(hknpCollisionResult const & flippedHit)
{
	hkSimdFloat32 f = hkSimdFloat32::fromFloat(flippedHit.m_fraction);
	hknpCollisionResult hit = flippedHit;
	hit.m_position.setAddMul(flippedHit.m_position, flippedHit.m_normal, f);
	hit.m_normal.setNeg<3>(flippedHit.m_normal);
	hit.m_queryBodyInfo = flippedHit.m_hitBodyInfo;
	hit.m_hitBodyInfo = flippedHit.m_queryBodyInfo;
	m_childCollector->addHit(hit);
	m_earlyOutThreshold = m_childCollector->m_earlyOutThreshold;
}
}   // namespace ns_hknpFlippedGetClosestPointsQueryCollector_addHit

// @f4 0x140067da0
namespace ns_hkArray_hknpCollisionResult_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x1400653a0 (twin 0x140067da0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[12];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hknpCollisionResult_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x140067ee0
namespace ns_hknpWorld_getBody {
// addr: 0x14005b500
// src: PC_PDB_2019 0x14005b500
// src: public symbol name, PC_PDB_2019 0x14005b500
// hknpWorld::getBodyUnchecked(bodyId): read-locked body lookup by body id

struct hknpBody {
    char pad[0x90];
};

struct hknpBodyId {
    int32_t value;
};

struct hknpThreadSafetyCheck {
    char pad[1];
};

extern "C" {
// acquireReadAccess
void hknpThreadSafetyCheck_acquireReadAccess(hknpThreadSafetyCheck* check) throw();
// releaseReadAccess
void hknpThreadSafetyCheck_releaseReadAccess(hknpThreadSafetyCheck* check) throw();
}

struct ReadAccessGuard {
    hknpThreadSafetyCheck& check;

    ReadAccessGuard(hknpThreadSafetyCheck& c) : check(c)
    {
        hknpThreadSafetyCheck_acquireReadAccess(&check);
    }

    ~ReadAccessGuard()
    {
        hknpThreadSafetyCheck_releaseReadAccess(&check);
    }

private:
    ReadAccessGuard& operator=(const ReadAccessGuard&);
};

struct hknpWorld_14005b500 {
    char pad000[0x20];
    hknpBody* bodies;
    char pad028[0x690 - 0x28];
    mutable hknpThreadSafetyCheck safetyCheck;

    const hknpBody& hknpWorld_getBody(hknpBodyId bodyId) const;
};

const hknpBody& hknpWorld_14005b500::hknpWorld_getBody(hknpBodyId bodyId) const
{
    ReadAccessGuard guard(safetyCheck);
    return bodies[bodyId.value];
}
}   // namespace ns_hknpWorld_getBody

// @f4 0x140068530
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hknpConvexShapeUtil_getClosestPointsWithScale {
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

class hkcdVertex : public hkVector4f {};
class hknpShape;
class hknpShapeKeyMask;

struct hknpBodyIdBaseDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffffu, hknpBodyIdBaseDiscriminant> hknpBodyId;
struct hknpMaterialIdBaseDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant> hknpMaterialId;
typedef hkUint32 hknpShapeKey;

class hknpBody
{
public:
    const hknpBodyId& getId() const { return m_id; }

private:
    hkTransformf m_transform;
    hkUint32 m_flags;
    hkUint32 m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkUint8 m_shapeState[0x10];
    hknpBodyId m_id;
};

struct hknpShapeKeyPath
{
    hknpShapeKey getKey() const { return m_key; }

    hknpShapeKey m_key;
    int m_numBits;
};

struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<hkUint32> m_collisionFilterInfo;
    hkPadSpu<hkUlong> m_userData;
};

struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<hkReal> m_shapeConvexRadius;
    hkPadSpu<hkBool32> m_shapeIsScaled;
    hkPadSpu<hkUint32> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

namespace hknpCollisionQueryType
{
enum Enum { UNDEFINED = 0, CLOSEST_POINTS = 4 };
}

struct hknpCollisionResult
{
    struct BodyInfo
    {
        __forceinline void reset()
        {
            m_bodyId = hknpBodyId::invalid();
            m_shapeKey = ~hknpShapeKey(0);
            m_collisionFilterInfo = 0;
            m_userData = 0;
            m_materialId = hknpMaterialId::invalid();
        }

        __forceinline void set(const hknpShapeQueryInfo& shapeInfo, const hknpQueryFilterData& filterData)
        {
            const hknpBody* body = shapeInfo.m_body;
            const hknpBodyId& bodyId = body ? body->getId() : hknpBodyId::invalid();
            m_bodyId = bodyId;
            m_shapeKey = shapeInfo.m_shapeKeyPath.getKey();
            m_materialId = filterData.m_materialId;
            m_collisionFilterInfo = filterData.m_collisionFilterInfo;
            m_userData = filterData.m_userData;
        }

        hknpBodyId m_bodyId;
        hknpMaterialId m_materialId;
        hknpShapeKey m_shapeKey;
        hkPadSpu<hkUint32> m_collisionFilterInfo;
        hkPadSpu<hkUlong> m_userData;
    };

    __forceinline hknpCollisionResult()
    {
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e38f;
        m_queryBodyInfo.reset();
        m_hitBodyInfo.reset();
        m_queryType = hknpCollisionQueryType::UNDEFINED;
        m_hitResult = 0;
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<hkReal> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hknpCollisionQueryType::Enum m_queryType;
    hkPadSpu<hkUint32> m_hitResult;
};

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;

    hkUint32 m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

namespace hkcdGsk
{
enum GetClosestPointStatus { LAST_HIT_STATUS = 4 };

struct GetClosestPointInput
{
    hkTransformf m_bToA;
    hkBool32 m_computePenetration;
    hkSimdFloat32 m_maxDistance;
    hkReal m_toleranceScale;
};

struct Cache
{
    hkUint8 m_vertexIds[4];
    hkUint8 m_dimAndStatus;
};

struct GetClosestPointOutput
{
    hkSimdFloat32 m_distance;
    hkVector4f m_normalInA;
    hkVector4f m_pointInA;
};

GetClosestPointStatus getClosestPoint(const hkcdVertex* verticesA, int numVerticesA, const hkcdVertex* verticesB,
                                     int numVerticesB, const GetClosestPointInput& input, Cache* __restrict cache,
                                     GetClosestPointOutput& output);
}

struct hknpConvexShapeUtil
{
    static bool getClosestPointsWithScale(const hkcdVertex* queryVertices, int numQueryVertices,
                                          const hknpQueryFilterData& queryFilterData,
                                          const hknpShapeQueryInfo& queryShapeInfo,
                                          const hkcdVertex* targetVertices, int numTargetVertices,
                                          const hknpQueryFilterData& targetFilterData,
                                          const hknpShapeQueryInfo& targetShapeInfo,
                                          const hkTransformf& queryToTarget,
                                          hknpCollisionQueryCollector* __restrict collector);
};

extern const hkReal real_3fb33333;

namespace
{
template <class Index>
__forceinline void scaleVertices(hkcdVertex* scaledVertices, const hkcdVertex* vertices,
                                 int numVertices, const hknpShapeQueryInfo& shapeInfo)
{
    for (Index i = 0; i < numVertices; ++i) {
        hkcdVertex& output = scaledVertices[i];
        const hkcdVertex& vertex = vertices[i];
        hkVector4f scaled;
        scaled.setAddMul(shapeInfo.m_shapeScaleOffset, shapeInfo.m_shapeScale, vertex);
        // The fourth component encodes the vertex ID, not a position component.
        output.setXYZ_W(scaled, vertex);
    }
}

__forceinline void closestPointOnTriangle(const hkVector4f& point, const hkcdVertex* triangle,
                                          hkVector4f& closestPoint)
{
    hkVector4f minFraction, maxFraction;
    minFraction.setXYZ_W(hkVector4f::getConstant<HK_QUADREAL_0>(), hkVector4f::getConstant<HK_QUADREAL_MINUS_MAX>());
    maxFraction.setXYZ_W(hkVector4f::getConstant<HK_QUADREAL_1>(), hkVector4f::getConstant<HK_QUADREAL_MAX>());
    hkVector4f edge0, edge1, edge2;
    edge0.setSub(triangle[1], triangle[0]);
    edge1.setSub(triangle[2], triangle[1]);
    edge2.setSub(triangle[0], triangle[2]);
    hkVector4f offset0, offset1, offset2;
    offset0.setSub(point, triangle[0]);
    offset1.setSub(point, triangle[1]);
    offset2.setSub(point, triangle[2]);

    hkVector4f normal, cross0, cross1, cross2;
    normal.setCross(edge0, edge1);
    cross0.setCross(edge0, offset0);
    cross1.setCross(edge1, offset1);
    cross2.setCross(edge2, offset2);

    hkVector4f side;
    hkVector4fUtil::dot3_3vs3(cross0, normal, cross1, normal, cross2, normal, side);
    if (side.greater(minFraction).allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
        hkSimdFloat32 fraction;
        fraction.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(normal.dot<3>(offset0), normal.lengthSquared<3>());
        closestPoint.setSubMul(point, normal, fraction);
    } else {
        // Project onto each segment, then choose the closest of the three edge points.
        hkVector4f lengthSquared, offsetDot, fractions;
        hkVector4fUtil::dot3_3vs3(edge0, edge0, edge1, edge1, edge2, edge2, lengthSquared);
        hkVector4fUtil::dot3_3vs3(offset0, edge0, offset1, edge1, offset2, edge2, offsetDot);
        fractions.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(offsetDot, lengthSquared);
        fractions.setClamped(fractions, minFraction, maxFraction);
        offset1.subMul(edge1, fractions.getComponent<1>());
        offset2.subMul(edge2, fractions.getComponent<2>());
        offset0.subMul(edge0, fractions.getComponent<0>());
        hkVector4f closest;
        closest = offset0;
        closest.setSelect(closest.lengthSquared<3>().less(offset1.lengthSquared<3>()), closest, offset1);
        closest.setSelect(closest.lengthSquared<3>().less(offset2.lengthSquared<3>()), closest, offset2);
        closestPoint.setSub(point, closest);
    }
}
}

// src: PC_PDB_2019 0x140068530
bool hknpConvexShapeUtil::getClosestPointsWithScale(const hkcdVertex* queryVertices, int numQueryVertices,
                                                   const hknpQueryFilterData& queryFilterData,
                                                   const hknpShapeQueryInfo& queryShapeInfo,
                                                   const hkcdVertex* targetVertices, int numTargetVertices,
                                                   const hknpQueryFilterData& targetFilterData,
                                                   const hknpShapeQueryInfo& targetShapeInfo,
                                                   const hkTransformf& queryToTarget,
                                                   hknpCollisionQueryCollector* __restrict collector)
{
    if (queryShapeInfo.m_shapeIsScaled) {
        hkcdVertex* scaledVertices = hkAllocateStack<hkcdVertex>(numQueryVertices);
        scaleVertices<hkLong>(scaledVertices, queryVertices, numQueryVertices, queryShapeInfo);
        queryVertices = scaledVertices;
    }
    if (targetShapeInfo.m_shapeIsScaled) {
        hkcdVertex* scaledVertices = hkAllocateStack<hkcdVertex>(numTargetVertices);
        scaleVertices<int>(scaledVertices, targetVertices, numTargetVertices, targetShapeInfo);
        targetVertices = scaledVertices;
    }

    hkReal queryRadiusValue, targetRadiusValue;
    targetRadiusValue = targetShapeInfo.m_shapeConvexRadius;
    queryRadiusValue = queryShapeInfo.m_shapeConvexRadius;
    hkSimdFloat32 distance = collector->m_earlyOutThreshold;
    hkVector4f position, normal;
    normal.setZero();
    position.setZero();
    const hkSimdFloat32 targetRadius = hkSimdFloat32::fromFloat(targetRadiusValue);
    const hkSimdFloat32 radiusSum = hkSimdFloat32::fromFloat(queryRadiusValue) + targetRadius;
    bool hasHit;

    if (numQueryVertices == 1 && numTargetVertices == 3) {
        hkVector4f point, pointOnTriangle, direction;
        point._setTransformedPos(queryToTarget, queryVertices[0]);
        closestPointOnTriangle(point, targetVertices, pointOnTriangle);
        direction.setSub(point, pointOnTriangle);
        const hkSimdFloat32 separation = direction.normalizeWithLength<3>() - radiusSum;
        if (separation.isLess(distance)) {
            normal = direction;
            distance = separation;
            hasHit = true;
            position.setAddMul(pointOnTriangle, direction, targetRadius);
        } else {
            hasHit = false;
        }
    } else {
        hkcdGsk::GetClosestPointInput input;
        input.m_toleranceScale = real_3fb33333;
        input.m_maxDistance = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
        input.m_computePenetration = 1;
        hkcdGsk::Cache cache = {{0, 0, 0, 0}, 0x41};
        input.m_bToA = queryToTarget;
        hkcdGsk::GetClosestPointOutput output;
        const hkcdGsk::GetClosestPointStatus status = hkcdGsk::getClosestPoint(
            targetVertices, numTargetVertices, queryVertices, numQueryVertices, input, &cache, output);
        hkSimdFloat32 separation;
        separation.setSub(output.m_distance, radiusSum);
        if (status <= hkcdGsk::LAST_HIT_STATUS && separation.isLess(distance)) {
            const hkVector4f& normalInA = output.m_normalInA;
            position = output.m_pointInA;
            hasHit = true;
            position.subMul(normalInA, targetRadius);
            distance = separation;
            normal.setNeg<4>(normalInA);
        } else {
            hasHit = false;
        }
    }

    if (targetShapeInfo.m_shapeIsScaled) {
        hkDeallocateStack(const_cast<hkcdVertex*>(targetVertices), numTargetVertices);
    }
    if (queryShapeInfo.m_shapeIsScaled) {
        hkDeallocateStack(const_cast<hkcdVertex*>(queryVertices), numQueryVertices);
    }

    if (hasHit) {
        hknpCollisionResult hit;
        hit.m_fraction = distance.getReal();
        hit.m_queryType = hknpCollisionQueryType::CLOSEST_POINTS;
        hit.m_position._setTransformedPos(*targetShapeInfo.m_shapeToWorld, position);
        hit.m_normal._setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), normal);
        hit.m_queryBodyInfo.set(queryShapeInfo, queryFilterData);
        hit.m_hitBodyInfo.set(targetShapeInfo, targetFilterData);
        collector->addHit(hit);
        return true;
    }
    return false;
}
}   // namespace ns_hknpConvexShapeUtil_getClosestPointsWithScale
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x140068f20
namespace ns_hknpAllHitsCollector_getHits {
// Stand-in for the object whose layout is not yet in the shared headers:
// the only known member is a pointer at offset 0x20.
class Object20
{
public:
    char unk00;
    char unk01;
    char unk02;
    char unk03;
    char unk04;
    char unk05;
    char unk06;
    char unk07;
    char unk08;
    char unk09;
    char unk0A;
    char unk0B;
    char unk0C;
    char unk0D;
    char unk0E;
    char unk0F;
    char unk10;
    char unk11;
    char unk12;
    char unk13;
    char unk14;
    char unk15;
    char unk16;
    char unk17;
    char unk18;
    char unk19;
    char unk1A;
    char unk1B;
    char unk1C;
    char unk1D;
    char unk1E;
    char unk1F;
    void * unk20;

    void * hknpAllHitsCollector_getHits();
};

// hknpAllHitsCollector_getHits: returns the pointer stored at offset 0x20 of the object.
void * Object20::hknpAllHitsCollector_getHits()
{
    return this->unk20;
}
}   // namespace ns_hknpAllHitsCollector_getHits

// @f4 0x140068f30
namespace ns_hknpFlippedGetClosestPointsQueryCollector_getHits {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
};


void hknpFlippedGetClosestPointsQueryCollector_getHits(Object* apArg1)
{
    apArg1->m20->vf6();
}
}   // namespace ns_hknpFlippedGetClosestPointsQueryCollector_getHits

// @f4 0x140068f40
namespace ns_hkRotationf_getIdentity {
extern unsigned char g_vectorfConstants_29_m128_f32_0[];

void* hkRotationf_getIdentity()
{
    return g_vectorfConstants_29_m128_f32_0;
}
}   // namespace ns_hkRotationf_getIdentity

// @f4 0x140068f50
namespace ns_hkFreeListArray_Iterator_getIndex {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    unsigned short m8; // +0x8
};

struct Object2
{
    unsigned short m0; // +0x0
};


Object2* hkFreeListArray_Iterator_getIndex(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->m8;
    return apArg2;
}
}   // namespace ns_hkFreeListArray_Iterator_getIndex

// @f4 0x140068f60
namespace ns_hkVector4f_getInt24W {
struct Object;

struct Object
{
    uint8_t pad0[0xc];
    int mc; // +0xc
};


int hkVector4f_getInt24W(Object* apArg1)
{
    return apArg1->mc & 0xc0ffffff;
}
}   // namespace ns_hkVector4f_getInt24W

// @f4 0x140068f70
namespace ns_hknpShapeKeyPath_getKey {
struct hknpShapeKeyPath
{
    unsigned int getKey() const;

    unsigned int m_key;
    int m_size;
};

// src: PC_PDB_2019 0x140068f70
unsigned int hknpShapeKeyPath::getKey() const
{
    return m_key;
}
}   // namespace ns_hknpShapeKeyPath_getKey

// @f4 0x140068f80
namespace ns_hknpAllHitsCollector_getNumHits {
// src: PC_PDB_2019 0x140068f80  hknpAllHitsCollector::getNumHits
struct hknpAllHitsCollector
{
    void** vtbl;              // 0x00
    uint8_t pad0[0x18];      // 0x08
    int numHits;              // 0x20
    virtual int getNumHits() const;
};

int hknpAllHitsCollector::getNumHits() const
{
    return numHits;
}
}   // namespace ns_hknpAllHitsCollector_getNumHits

// @f4 0x140068f90
namespace ns_hknpFlippedGetClosestPointsQueryCollector_getNumHits {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
};


void hknpFlippedGetClosestPointsQueryCollector_getNumHits(Object* apArg1)
{
    apArg1->m20->vf5();
}
}   // namespace ns_hknpFlippedGetClosestPointsQueryCollector_getNumHits

// @f4 0x140068fa0
namespace ns_hknpShape_getNumShapeKeyBits {
// src: PC_PDB_2019 0x140068fa0
class hknpShape {
public:
    unsigned char getNumShapeKeyBits() const;
};

unsigned char hknpShape::getNumShapeKeyBits() const
{
    return *reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 0x12);
}
}   // namespace ns_hknpShape_getNumShapeKeyBits

// @f4 0x140068fb0
namespace ns_hkTransformf_getRotation_HeightFieldCaster {
// src: PC_PDB_2019 0x140068fb0  hkTransformf::getRotation
struct hkRotationf;

struct hkTransformf
{
    void** vtbl;              // 0x00
    virtual hkRotationf& getRotation();
};

hkRotationf& hkTransformf::getRotation()
{
    return *(hkRotationf*)this;
}
}   // namespace ns_hkTransformf_getRotation_HeightFieldCaster

// @f4 0x140068fc0
namespace ns_hkTransformf_getRotation_HeightFieldCaster_2 {
// src: PC_PDB_2019 0x140068fc0  hkTransformf::getRotation const
struct hkRotationf;

struct hkTransformf
{
    void** vtbl;              // 0x00
    virtual const hkRotationf& getRotation() const;
};

const hkRotationf& hkTransformf::getRotation() const
{
    return *(const hkRotationf*)this;
}
}   // namespace ns_hkTransformf_getRotation_HeightFieldCaster_2

// @f4 0x140068fd0
namespace ns_hknpShapeInstance_getScale {
// src: PC_PDB_2019 0x140068fd0
class hkVector4f;
class hknpShapeInstance {
public:
    class hkVector4f const & getScale() const;
};

class hkVector4f const & hknpShapeInstance::getScale() const
{
    return *reinterpret_cast<class hkVector4f const*>(reinterpret_cast<const char*>(this) + 0x40);
}
}   // namespace ns_hknpShapeInstance_getScale

// @f4 0x140068fe0
namespace ns_hknpShapeInstance_getScaleMode {
// src: PC_PDB_2019 0x140068fe0
//
// hknpShapeInstance::getScaleMode: one bit of the instance's flag word chooses
// the scale mode, and the mode is the inverse of that bit.

class hknpShape
{
public:
	enum ScaleMode
	{
		kScaleMode_Uniform = 0
	};
};

struct hknpShapeInstance
{
	hknpShape::ScaleMode getScaleMode() const;
};

hknpShape::ScaleMode hknpShapeInstance::getScaleMode() const
{
	unsigned int uiFlags = *(unsigned int*)((char*)this + 0xc);
	return (hknpShape::ScaleMode)((~(uiFlags >> 5)) & 1);
}
}   // namespace ns_hknpShapeInstance_getScaleMode

// @f4 0x140068ff0
namespace ns_hknpShapeInstance_getShape {
struct Obj
{
    char pad[80];
    void* f;
    void* hknpShapeInstance_getShape();
};

void* Obj::hknpShapeInstance_getShape()
{
    return f;
}
}   // namespace ns_hknpShapeInstance_getShape
