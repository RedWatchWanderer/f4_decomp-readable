// Functions of bsanimation/BShkbUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "havok_base.h"
#include <new>

// @f4 0x14170c100
namespace ns_BSTScatterTableBase_dtor_BShkbUtils {
// Destroys a scatter table of BSFixedString pairs that lives in a scrap heap: releases every used entry,
// returns the entry block to the scrap heap and empties the table.

// src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // src: PC_PDB_2019 (symbol name)
    ~BSFixedString();

    void* data;
};

// src: PC_PDB_2019 (class name)
class ScrapHeap {
public:
    // src: PC_PDB_2019 (symbol name)
    void Deallocate(void* block);
};

// src: PC_PDB_2019 (class name)
struct BSTScatterTableDefaultKVStorage {
};

// src: PC_PDB_2019 (class name)
template <class Key>
struct BSTScatterTableDefaultHashPolicy {
};

// src: PC_PDB_2019 (class name)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

// src: PC_PDB_2019 (class name)
template <class Entry>
class BSTScatterTableScrapAllocator {
public:
    void Deallocate(Entry* entries) { heap->Deallocate(entries); }

    ScrapHeap* heap;  // src: reasoned name
};

// src: PC_PDB_2019 (class name)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int Unknown>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef Allocator AllocatorType;
};

// src: PC_PDB_2019 (class name)
template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::KeyType KeyType;
    typedef typename Traits::ValueType ValueType;
    typedef typename Traits::EntryType EntryType;

    // src: PC_PDB_2019 (symbol name)
    static void NoOpFunctor(const KeyType& key, const ValueType& value);

    uint32_t unk00;
    uint32_t capacity;  // src: reasoned name
    uint32_t free;      // src: reasoned name
    uint32_t lastFree;  // src: reasoned name
    const EntryType* sentinel;  // src: reasoned name
};

// src: PC_PDB_2019 (class name)
template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    typedef typename Traits::EntryType EntryType;

protected:
    BSTScatterTableBase(unsigned int initialCapacity);
    ~BSTScatterTableBase();

public:
    typename Traits::AllocatorType allocator;  // src: reasoned name
    EntryType* entries;                         // src: reasoned name
};

typedef BSTScatterTableTraits<BSFixedString, BSFixedString, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<BSFixedString>,
                              BSTScatterTableScrapAllocator<BSTScatterTableEntry<
                                  BSFixedString, BSFixedString, BSTScatterTableDefaultKVStorage> >,
                              8>
    BSFixedStringScrapTableTraits;

// src: PC_PDB_2019 0x14170c100
template <>
BSTScatterTableBase<BSFixedStringScrapTableTraits>::~BSTScatterTableBase()
{
    if (entries) {
        EntryType* entry = entries;
        uint32_t count = this->capacity;
        while (count) {
            --count;
            if (entry->next) {
                NoOpFunctor(entry->key, entry->value);
                entry->next = 0;
                entry->~EntryType();
            }
            ++entry;
        }
        allocator.Deallocate(entries);
        this->capacity = 0;
        entries = 0;
    } else {
        this->capacity = 0;
    }
    this->free = this->capacity;
    this->lastFree = this->capacity;
}
}   // namespace ns_BSTScatterTableBase_dtor_BShkbUtils

// @f4 0x14170c270
namespace ns_hkLocalArray_hkbStateMachine_ProspectiveTransitionInfo_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void slowBlockFree(void* block, int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

inline hkLifoAllocator& hkStackAllocator()
{
    return *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
T* hkAllocateStack(int numElements, const char* what);

template <class T>
inline T* hkAllocateStackInline(int numElements)
{
    hkLifoAllocator& allocator = hkStackAllocator();
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// Frees numElements Ts taken from the thread's Havok stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
inline void hkDeallocateStackInline(T* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    hkStackAllocator().blockFree(elements, numBytes);
}

// src: RTTI (class key)
class hkbStateMachine {
public:
    // class key unknown (no RTTI)
    struct ProspectiveTransitionInfo {
        uint8_t data[0x10];  // src: reasoned (the size the code uses)
    };
};

// Havok's heap allocator for containers.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (bufFree is slot 4)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* buffer, int numBytes);
};

// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator ~hkArray frees through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    ~hkArray()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    ~hkLocalArray();

    T* m_localMemory;
    int m_initialCapacity;
};

// Frees the stack block (and the heap block, if the array grew past it).  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<hkbStateMachine::ProspectiveTransitionInfo>::~hkLocalArray()
{
    if (m_localMemory == m_data) {
        m_size = 0;
    }
    hkDeallocateStackInline(m_localMemory, m_initialCapacity);
}
}   // namespace ns_hkLocalArray_hkbStateMachine_ProspectiveTransitionInfo_dtor

// @f4 0x14170cdb0
namespace ns_BShkbUtils_CreateStateArrayFunctor_operator_call {
class BSFixedString {
public:
    BSFixedString();
    explicit BSFixedString(const char* value);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(BSFixedString&& other);
    uint32_t QLength() const;
    const char* QString() const;

private:
    const char* entry;
};

extern BSFixedString StateNamePrefixSC;
extern "C" int (__cdecl* const __imp__strnicmp)(const char*, const char*, size_t);

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};

struct BSTObjectArenaScrapAlloc;

template <class T, class Alloc, unsigned int BlockSize>
class BSTObjectArena {
public:
    void Add(const T& value) { new (Reserve()) T(value); }

private:
    void* Reserve();
    unsigned char arenaState[0x40];
};

class hkbVariableValueSet : public hkReferencedObject {
public:
    const int* m_wordVariableValues;
};

namespace BShkbUtils {
class CreateStateArrayFunctor : public BSTObjectArena<BSTTuple<BSFixedString, int>, BSTObjectArenaScrapAlloc, 32> {
public:
    BSContainer::ForEachResult operator()(const BSFixedString& variableName, int variableIndex);

private:
    const hkbVariableValueSet* variableValues;
    int maxStateIndex;
};
}

// src: PC_PDB_2019 0x14170cdb0
BSContainer::ForEachResult BShkbUtils::CreateStateArrayFunctor::operator()(const BSFixedString& variableName,
                                                                          int variableIndex) {
    if (variableName.QLength() > StateNamePrefixSC.QLength()) {
        const char* prefix = StateNamePrefixSC.QString();
        const char* name = variableName.QString();
        if (__imp__strnicmp(name, prefix, StateNamePrefixSC.QLength()) == 0) {
            BSTTuple<BSFixedString, int> state;
            const char* fullName = variableName.QString();
            state.first = BSFixedString(fullName + StateNamePrefixSC.QLength());
            const int value = variableValues->m_wordVariableValues[variableIndex];
            state.second = value < 0 ? 0 : value;
            if (state.second > maxStateIndex)
                maxStateIndex = state.second;
            Add(state);
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BShkbUtils_CreateStateArrayFunctor_operator_call
