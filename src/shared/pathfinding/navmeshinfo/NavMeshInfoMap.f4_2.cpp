// Functions of shared/pathfinding/navmeshinfo/NavMeshInfoMap in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "TESForm.h"

// @f4 0x14074fa90
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_NavMeshInfoMap_Clear {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

extern __declspec(thread) unsigned etMemContextS_2;

struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned current) : previous(etMemContextS_2) { etMemContextS_2 = current; }
    ~MemoryContext() { etMemContextS_2 = previous; }
};

class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();
    unsigned writer, state;
};
template<class T> struct BSWriteLockPolicy {
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

class BSNavmeshInfo;
class NavMeshInfo {
public:
    ~NavMeshInfo();
    void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }
};
template<class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
    ~BSTArray() {
        if (this->QBuffer()) {
            this->Deallocate();
            size = 0;
        }
    }
    void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }
};
typedef BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator> InfoArray;
extern void ClearArray_BSNavmeshInfo_BSTArrayHeapAllocator(InfoArray&, bool);
extern void BSTScatterTableKernel_NoOpFunctor_u_int_NavMeshInfo(unsigned const&, NavMeshInfo* const&);
extern void BSTScatterTableKernel_NoOpFunctor_u_int64_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator(uint64_t const&, InfoArray* const&);

template<class K, class V, template<class, class> class Table> class BSTHashMap {
public:
    struct Entry { K key; V value; Entry* next; };
    uint64_t allocatorState;
    unsigned reserved, capacity, freeCount, freeOffset;
    const Entry* sentinel;
    uint64_t allocator;
    Entry* entries;

    Entry* End() const { return entries ? entries + capacity : 0; }

    struct Iterator {
        Entry* current;
        Entry* end;
        explicit Iterator(const BSTHashMap& table) : current(0), end(0) {
            if (table.entries) {
                current = table.entries;
                end = table.End();
                SkipEmpty();
            }
        }
        bool AtEmpty() const { return current < end && !current->next; }
        void SkipEmpty() { while (AtEmpty()) ++current; }
        void Next(V& value) {
            if (current) value = current->value;
            do {
                ++current;
            } while (AtEmpty());
        }
    };
    void Clear(void (*visit)(const K&, const V&)) {
        Entry* entry = entries;
        if (entry) {
            for (unsigned remaining = capacity; remaining; ++entry) {
                --remaining;
                if (entry->next) {
                    visit(entry->key, entry->value);
                    entry->next = 0;
                }
            }
        } else {
            capacity = 0;
        }
        freeCount = capacity;
        freeOffset = capacity;
    }
};

class NavMeshInfoMap : public TESForm {
public:
    char navmeshMapBases[88];
    bool bUpdateAll;
    InfoArray StaleNavmeshInfos;
    typedef BSTHashMap<unsigned, NavMeshInfo*, BSTDefaultScatterTable> InfoTable;
    InfoTable InfoMap;
    typedef BSTHashMap<uint64_t, InfoArray*, BSTDefaultScatterTable> ArrayTable;
    ArrayTable CKNavMeshInfoMap;
    BSReadWriteLock MapLock;
    bool bInit;
    void Clear();
};

// src: PC_PDB_2019 0x14074fa90
void NavMeshInfoMap::Clear() {
    MemoryContext context(0x49);
    {
        BSAutoLock<BSReadWriteLock, BSWriteLockPolicy> lock(MapLock);
        ClearArray_BSNavmeshInfo_BSTArrayHeapAllocator(StaleNavmeshInfos, true);
        NavMeshInfo* pinfo;
        for (InfoTable::Iterator it(InfoMap); it.current != InfoMap.End();) {
            it.Next(pinfo);
            delete pinfo;
        }
        InfoMap.Clear(BSTScatterTableKernel_NoOpFunctor_u_int_NavMeshInfo);
        InfoArray* parray;
        for (ArrayTable::Iterator it(CKNavMeshInfoMap); it.current != CKNavMeshInfoMap.End();) {
            it.Next(parray);
            delete parray;
        }
        CKNavMeshInfoMap.Clear(BSTScatterTableKernel_NoOpFunctor_u_int64_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator);
        SetAltered(true);
    }
}
}   // namespace ns_NavMeshInfoMap_Clear
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
