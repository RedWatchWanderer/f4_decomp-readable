// Functions of bsscript/BSScriptUtilities in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include <intrin.h>
#include <stdlib.h>
#include <new>
#include "BSTArray.h"

// @f4 0x14270f8b0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSScript_Internal_ReadableTypeTable_BuildTypeIndexArrayRecursive {
// src: PC_PDB_2019 0x14270f8b0
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    BSFixedString(const char* apString);
    ~BSFixedString();
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }
    bool operator!=(const BSFixedString& arOther) const { return pData != arOther.pData; }

    void* pData;
};

// src: PC_PDB_2019 (class name)
class ScrapHeap {
public:
    void Deallocate(void* apMemory);
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

extern BSFixedString BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern const char string_2[];
void atexit_BSFixedString_QEmptyString_empty();

struct BSTObjectArenaScrapAlloc {};

template <class T, class Alloc, unsigned int N>
class BSTObjectArena {
public:
    void* unk00;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray() {
        if (this->QBuffer()) {
            Allocator::Deallocate();
            size = 0;
        }
    }
    template <class U, class A, unsigned int N>
    bool AppendTo(BSTObjectArena<U, A, N>& arArena) const;
};

struct BSTSmartPointerIntrusiveRefCount {};

class BSIntrusiveRefCounted {
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}
    void IncRef() { _InterlockedIncrement((long*)&uiRefCount); }
    uint32_t DecRef() { return _InterlockedDecrement((long*)&uiRefCount); }
    uint32_t uiRefCount;
};

template <class T, class RefMgr>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer() {
        T* p = pObject;
        if (p && p->DecRef() == 0) delete p;
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& o) {
        T* pOld = pObject;
        if (pOld != o.pObject) {
            pObject = o.pObject;
            if (pObject) pObject->IncRef();
            if (pOld && pOld->DecRef() == 0) delete pOld;
        }
        return *this;
    }
    T* operator->() const { return pObject; }
    operator bool() const { return pObject != 0; }
    T* pObject;
};

template <class K, class V>
class BSTScrapHashMap {
public:
    struct Entry {
        K key;
        V value;
        Entry* pNext;
    };
    bool GetAt(const K& akKey, V& arValue) const {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, (unsigned __int64)akKey.pData, 0);
        Entry* pFound = 0;
        if (pEntries) {
            Entry* pEntry = &pEntries[uiCRC & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->key == akKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        bool bFound = pFound != 0;
        if (bFound) arValue = pFound->value;
        return bFound;
    }

    uint64_t unk00;
    uint32_t unk08;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiGood;
    Entry* pSentinel;
    ScrapHeap* pHeap;
    Entry* pEntries;
};

namespace BSScript {
namespace Internal {
class ReadableTypeTable {
public:
    class SaveTypeInfo : public BSIntrusiveRefCounted {
    public:
        static void operator delete(void* p) {
            void** pBlock = (void**)p - 1;
            ((ScrapHeap*)*pBlock)->Deallocate(pBlock);
        }
        BSFixedString sParentType;
        BSTArray<unsigned int, BSScrapArrayAllocator> kIndices;
    };

private:
    bool BuildTypeIndexArrayRecursive(const BSFixedString& asType, BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>& arIndexArray) const;

    BSTScrapHashMap<BSFixedString, BSTSmartPointer<SaveTypeInfo, BSTSmartPointerIntrusiveRefCount> >* pSaveTypeInfo;
};

// src: PC_PDB_2019 0x14270f8b0
bool ReadableTypeTable::BuildTypeIndexArrayRecursive(const BSFixedString& asType, BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>& arIndexArray) const
{
    BSTSmartPointer<SaveTypeInfo, BSTSmartPointerIntrusiveRefCount> spInfo;
    if (!pSaveTypeInfo || !pSaveTypeInfo->GetAt(asType, spInfo) || !spInfo)
        return false;
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        new (&BSFixedString_QEmptyString_empty) BSFixedString(string_2);
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    const BSFixedString& sParent = spInfo->sParentType;
    if (sParent != BSFixedString_QEmptyString_empty && !BuildTypeIndexArrayRecursive(sParent, arIndexArray))
        return false;
    if (!spInfo->kIndices.AppendTo(arIndexArray))
        return false;
    return true;
}
}
}
}   // namespace ns_BSScript_Internal_ReadableTypeTable_BuildTypeIndexArrayRecursive
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x142712a80
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTScatterTableBase_KillTable_BSScriptUtilities_2 {
#define BSTARRAY_SPECIAL_MEMBERS

class BSFixedString
{
public:
    ~BSFixedString();
    const char* text;
};

struct ScrapHeap
{
    void Deallocate(void* block);
};

struct BSScrapArrayAllocator
{
    void Deallocate();
    void* heap;
    void* data;
    uint32_t capacity;
};

struct ScrapArray : BSScrapArrayAllocator, BSTArrayBase
{
    ~ScrapArray()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

struct SaveTypeInfo
{
    volatile long refCount;
    uint32_t pad04;
    BSFixedString name;
    ScrapArray entries;
};

struct SaveTypeInfoBlock
{
    ScrapHeap* heap;
    SaveTypeInfo info;
};

struct ScatterEntry
{
    BSFixedString key;
    SaveTypeInfo* value;
    ScatterEntry* next;
};

typedef void (*KillFunctor)(const BSFixedString&, SaveTypeInfo* const&);

struct ScatterTable
{
    uint32_t pad00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    uint64_t pad10;
    ScrapHeap* heap;
    ScatterEntry* table;

    void BSTScatterTableBase_KillTable_BSScriptUtilities_2(KillFunctor functor, bool freeMemory);
};

void ScatterTable::BSTScatterTableBase_KillTable_BSScriptUtilities_2(KillFunctor functor, bool freeMemory)
{
    ScatterEntry* entry = table;
    if (entry)
    {
        uint32_t remaining = size;
        if (remaining)
        {
            do
            {
                --remaining;
                if (entry->next)
                {
                    functor(entry->key, entry->value);
                    SaveTypeInfo* value = entry->value;
                    entry->next = 0;
                    if (value && _InterlockedDecrement(&value->refCount) == 0)
                    {
                        value->~SaveTypeInfo();
                        SaveTypeInfoBlock* block = (SaveTypeInfoBlock*)((char*)value - 8);
                        block->heap->Deallocate(block);
                    }
                    entry->key.~BSFixedString();
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeMemory)
        {
            heap->Deallocate(table);
            size = 0;
            table = 0;
        }
    }
    else
    {
        size = 0;
    }
    freeCount = size;
    lastFree = size;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSScriptUtilities_2
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
