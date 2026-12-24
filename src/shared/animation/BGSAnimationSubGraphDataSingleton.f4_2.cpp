// Functions of shared/animation/BGSAnimationSubGraphDataSingleton in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include "BSReadWriteLock.h"
#include "BSTSmallArrayHeapAllocator_8.h"
#include "BSTArray_inst.h"
#include "BSScrapArray.h"

// @f4 0x140030f00
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSAnimationSubGraphDataSingleton_GetOrCreateSubGraphIndex {
#define BSTARRAY_SPECIAL_MEMBERS

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    Entry* GetNewEntry(Entry* table);

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x1400345a0
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry(table);
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    void SetAt(const K& key, const V& value) { table.SetAt(key, value); }
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {}
    T& operator[](uint32_t i) { return static_cast<T*>(this->data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(this->data)[i]; }

    template <class U>
    uint32_t Add(const U& value)
    {
        uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
        if (index != 0xffffffff)
            ConstructItems(index, 1, value);
        return index;
    }

private:
    template <class U>
    void ConstructItems(uint32_t index, uint32_t count, U value);
};

template <class T, int Capacity>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<Capacity * sizeof(T)> > {
public:
    uint32_t QAllocSize() const { return *reinterpret_cast<const uint32_t*>(this->ExtendedBuffer) & 0x7fffffff; }
    T* QBuffer()
    {
        if (*reinterpret_cast<const uint32_t*>(this->ExtendedBuffer) & 0x80000000)
            return reinterpret_cast<T*>(this->ExtendedBuffer + 8);
        return *reinterpret_cast<T**>(this->ExtendedBuffer + 8);
    }
    const T* QBuffer() const
    {
        if (*reinterpret_cast<const uint32_t*>(this->ExtendedBuffer) & 0x80000000)
            return reinterpret_cast<const T*>(this->ExtendedBuffer + 8);
        return *reinterpret_cast<T* const*>(this->ExtendedBuffer + 8);
    }
    T& operator[](uint32_t i) { return QBuffer()[i]; }
    const T& operator[](uint32_t i) const { return QBuffer()[i]; }

    void Add(const T& item)
    {
        uint32_t index = this->AddUninitialized(BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<Capacity * sizeof(T)> >(this), QAllocSize(), sizeof(T));
        if (index != 0xffffffff)
            new (QBuffer() + index) T(item);
    }
};

class RaceSubGraphData {
public:
    uint8_t SubGraphDataArrayA[0x1e0];
    BSTSmallArray<unsigned int, 2> OwnedRaceA;
    uint8_t ucUseCount;
};

template <class T>
struct BSTSingletonSDMOpStaticBuffer;

template <class T, template <class> class Operation>
class BSTSingletonSDM {
    bool initialized;
};

class BGSAnimationSubGraphDataSingleton : public BSTSingletonSDM<BGSAnimationSubGraphDataSingleton, BSTSingletonSDMOpStaticBuffer> {
public:
    unsigned int GetOrCreateSubGraphIndex(unsigned int auiRaceFormID, bool abShouldAddToMap);

    BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> RaceToSubGraphDataIndexMap;
    BSTArray<RaceSubGraphData, BSTArrayHeapAllocator> RaceSubGraphDataA;
    BSReadWriteLock DataLock;
};

// src: PC_PDB_2019 0x140030f00
unsigned int BGSAnimationSubGraphDataSingleton::GetOrCreateSubGraphIndex(unsigned int auiRaceFormID, bool abShouldAddToMap)
{
    unsigned int uiindex = 0xffffffff;
    if (!RaceToSubGraphDataIndexMap.GetAt(auiRaceFormID, uiindex)) {
        uint32_t count = RaceSubGraphDataA.size;
        for (uint32_t i = 0; i < count && uiindex == 0xffffffff; ++i) {
            BSTSmallArray<unsigned int, 2>& owned = RaceSubGraphDataA[i].OwnedRaceA;
            unsigned int owner = owned.size ? owned[0] : 0xffffffff;
            uiindex = (owner == auiRaceFormID) ? i : 0xffffffff;
        }
        for (uint32_t i = 0; i < count && uiindex == 0xffffffff; ++i) {
            uiindex = (RaceSubGraphDataA[i].ucUseCount > 0) ? 0xffffffff : i;
        }
        if (uiindex == 0xffffffff) {
            uiindex = RaceSubGraphDataA.Add(auiRaceFormID);
        } else {
            RaceSubGraphData* data = &RaceSubGraphDataA[uiindex];
            if (data->OwnedRaceA.size == 0)
                data->OwnedRaceA.Add(auiRaceFormID);
        }

        if (abShouldAddToMap) {
            RaceSubGraphData* data = &RaceSubGraphDataA[uiindex];
            ++data->ucUseCount;
            RaceToSubGraphDataIndexMap.SetAt(auiRaceFormID, uiindex);
        }
    }
    return uiindex >= RaceSubGraphDataA.size ? 0xffffffff : uiindex;
}
}   // namespace ns_BGSAnimationSubGraphDataSingleton_GetOrCreateSubGraphIndex
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140031d60
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_RaceSubGraphData_InitializeData {
#define BSTARRAY_SPECIAL_MEMBERS

// src: reasoned - one entry of a race's animation sub-graph list
struct SubGraphNode
{
    char pad_00[0x18];
    unsigned int startIndex;
    char pad_1c[0x54];
};

// src: reasoned - the nodes and their sorted index table
struct SubGraphData
{
    BSTArray<SubGraphNode, BSTArrayHeapAllocator> nodes;
    BSTArray<unsigned int, BSTArrayHeapAllocator> nodeIndices;
};

class RaceSubGraphData
{
public:
    SubGraphData SubGraphDataArrayA[10];
    char pad_1e0[0x20];

    void InitializeData();
};

extern "C"
{
    unsigned int ArrayPartitionRecursive_BGSAnimationSubGraphDataSingleton(BSTArray<SubGraphNode, BSTArrayHeapAllocator>& nodes, bool& descending,
        unsigned int first, unsigned int last);
    void ArrayQuickSortRecursive_BGSAnimationSubGraphDataSingleton(BSTArray<SubGraphNode, BSTArrayHeapAllocator>& nodes, bool& descending,
        unsigned int first, unsigned int last);
}

// src: PC_PDB_2019 0x140031d60
void RaceSubGraphData::InitializeData()
{
    for (SubGraphData* graph = SubGraphDataArrayA; graph != SubGraphDataArrayA + 10; ++graph)
    {
        unsigned int count = graph->nodes.size;
        struct SortOrder { bool descending; } order = {};
        if (count > 1)
        {
            unsigned int last = --count;
            if (last != 0)
            {
                unsigned int pivot = ArrayPartitionRecursive_BGSAnimationSubGraphDataSingleton(graph->nodes, order.descending, 0, last);
                if (pivot != 0)
                    ArrayQuickSortRecursive_BGSAnimationSubGraphDataSingleton(graph->nodes, order.descending, 0, pivot - 1);
                if (pivot < graph->nodes.size - 1)
                    ArrayQuickSortRecursive_BGSAnimationSubGraphDataSingleton(graph->nodes, order.descending, pivot + 1, last);
            }
        }

        if (graph->nodes.size != 0)
        {
            unsigned int startIndex = static_cast<SubGraphNode*>(graph->nodes.data)[0].startIndex;
            if (graph->nodeIndices.data != 0)
            {
                graph->nodeIndices.Deallocate();
                graph->nodeIndices.size = 0;
            }
            unsigned int capacity = graph->nodeIndices.capacity;
            unsigned int indexCount = startIndex + 1;
            unsigned int newCapacity = indexCount + graph->nodeIndices.size;
            if (graph->nodeIndices.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&graph->nodeIndices),
                capacity, newCapacity, sizeof(unsigned int)))
            {
                unsigned int* index = static_cast<unsigned int*>(graph->nodeIndices.data) + graph->nodeIndices.size;
                if (indexCount != 0)
                {
                    for (__int64 i = indexCount; i != 0; --i)
                    {
                        if (index != 0)
                            *index = 0xFFFFFFFF;
                        ++index;
                    }
                }
                graph->nodeIndices.size += indexCount;
            }
            for (unsigned int j = 0; j < graph->nodes.size; ++j)
            {
                if (indexCount == 0)
                    break;
                unsigned int start = static_cast<SubGraphNode*>(graph->nodes.data)[j].startIndex;
                if (start < indexCount)
                {
                    for (unsigned int k = start; k < indexCount; ++k)
                        static_cast<unsigned int*>(graph->nodeIndices.data)[k] = j;
                    indexCount = start;
                }
            }
        }
    }
}
}   // namespace ns_RaceSubGraphData_InitializeData
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140032f90
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTArray_AppendTo_BSTArray_BGSKeyword_BSTSmallArrayHeapAllocator_8 {
// src: PC_PDB_2019 0x140032f90
#define BSTARRAY_SPECIAL_MEMBERS

class BGSKeyword;

template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    __forceinline void* QBuffer() { return (uiCapacity & 0x80000000) ? static_cast<void*>(local) : pHeap; }
    __forceinline const void* QBuffer() const
    {
        if (uiCapacity & 0x80000000)
            return local;
        else
            return pHeap;
    }

    __forceinline unsigned int QAllocSize() const { return uiCapacity & 0x7fffffff; }

    unsigned int uiCapacity;
    union {
        void* pHeap;
        char local[N];
    };
};

template <class T>
class BSTArrayConstIterator {
public:
    __forceinline BSTArrayConstIterator(const T* apElement) : pElement(apElement) {}
    __forceinline bool operator!=(const BSTArrayConstIterator& arOther) const { return pElement != arOther.pElement; }
    __forceinline BSTArrayConstIterator& operator++()
    {
        ++pElement;
        return *this;
    }
    __forceinline const T& operator*() const { return *pElement; }

    const T* pElement;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    __forceinline T* data() { return static_cast<T*>(this->QBuffer()); }
    __forceinline const T* data() const { return static_cast<const T*>(this->QBuffer()); }

    template <class U, class A>
    bool AppendTo(BSTArray<U, A>& arDestArray) const;

    __forceinline bool Reserve(unsigned int auiCount)
    {
        if (this->QAllocSize() < auiCount)
            return SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), this->QAllocSize(), auiCount, sizeof(T));
        return true;
    }

    __forceinline unsigned int Grow()
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        return AddUninitialized(kFunctor, this->QAllocSize(), sizeof(T));
    }

    __forceinline T* QData() const { if (this->Allocator::data) return static_cast<T*>(this->Allocator::data); return 0; }
    __forceinline void Add(const T& arValue)
    {
        unsigned int uiIndex = Grow();
        if (uiIndex != 0xffffffff)
            new (data() + uiIndex) T(arValue);
    }

    __forceinline const T* begin() const
    {
        if (!size)
            return 0;
        return const_cast<BSTArray*>(this)->data();
    }
    __forceinline const T* end() const
    {
        if (!size)
            return 0;
        return data() + size;
    }
};

template <class T, class Allocator>
template <class U, class A>
bool BSTArray<T, Allocator>::AppendTo(BSTArray<U, A>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.Reserve(size + arDestArray.size)) {
        bResult = true;
        for (BSTArrayConstIterator<T> it = begin(), itEnd = end(); it != itEnd; ++it)
            arDestArray.Add(*it);
    }
    return bResult;
}

template bool BSTArray<const BGSKeyword*, BSTSmallArrayHeapAllocator<8> >::AppendTo<const BGSKeyword*, BSTSmallArrayHeapAllocator<8> >(
    BSTArray<const BGSKeyword*, BSTSmallArrayHeapAllocator<8> >&) const;
}   // namespace ns_BSTArray_AppendTo_BSTArray_BGSKeyword_BSTSmallArrayHeapAllocator_8
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1400332a0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTArray_AppendTo_BSTArray_BSFixedString_BSScrapArrayAllocator {
// src: PC_PDB_2019 0x1400332a0
#define BSTARRAY_SPECIAL_MEMBERS

class BSFixedString {
public:
    BSFixedString(const BSFixedString& arSource);

    void* pData;
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    __forceinline void* QBuffer() { return (uiCapacity & 0x80000000) ? static_cast<void*>(local) : pHeap; }
    __forceinline const void* QBuffer() const
    {
        if (uiCapacity & 0x80000000)
            return local;
        else
            return pHeap;
    }

    unsigned int uiCapacity;
    union {
        void* pHeap;
        char local[N];
    };
};

template <class T>
class BSTArrayConstIterator {
public:
    __forceinline BSTArrayConstIterator(const T* apElement) : pElement(apElement) {}
    __forceinline bool operator!=(const BSTArrayConstIterator& arOther) const { return pElement != arOther.pElement; }
    __forceinline BSTArrayConstIterator& operator++()
    {
        ++pElement;
        return *this;
    }
    __forceinline const T& operator*() const { return *pElement; }

    const T* pElement;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    __forceinline T* data() { return static_cast<T*>(this->QBuffer()); }
    __forceinline const T* data() const { return static_cast<const T*>(this->QBuffer()); }

    template <class U, class A>
    bool AppendTo(BSTArray<U, A>& arDestArray) const;

    __forceinline bool Reserve(unsigned int auiCount)
    {
        if (this->capacity < auiCount)
            return SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, auiCount, sizeof(T));
        return true;
    }

    __forceinline unsigned int Grow()
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        return AddUninitialized(kFunctor, this->capacity, sizeof(T));
    }

    __forceinline T* QData() const { if (this->Allocator::data) return static_cast<T*>(this->Allocator::data); return 0; }
    __forceinline void Add(const T& arValue)
    {
        unsigned int uiIndex = Grow();
        if (uiIndex != 0xffffffff)
            new (static_cast<T*>(this->Allocator::data) + uiIndex) T(arValue);
    }

    __forceinline const T* begin() const
    {
        if (!size)
            return 0;
        return const_cast<BSTArray*>(this)->data();
    }
    __forceinline const T* end() const
    {
        if (!size)
            return 0;
        return data() + size;
    }
};

template <class T, class Allocator>
template <class U, class A>
bool BSTArray<T, Allocator>::AppendTo(BSTArray<U, A>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.Reserve(size + arDestArray.size)) {
        bResult = true;
        for (BSTArrayConstIterator<T> it = begin(), itEnd = end(); it != itEnd; ++it)
            arDestArray.Add(*it);
    }
    return bResult;
}

template bool BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8> >::AppendTo<BSFixedString, BSScrapArrayAllocator>(
    BSTArray<BSFixedString, BSScrapArrayAllocator>&) const;
}   // namespace ns_BSTArray_AppendTo_BSTArray_BSFixedString_BSScrapArrayAllocator
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
