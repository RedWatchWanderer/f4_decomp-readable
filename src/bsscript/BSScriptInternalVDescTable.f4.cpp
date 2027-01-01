// Functions of bsscript/BSScriptInternalVDescTable in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x142793fb0  bsscript/BSScriptInternalVDescTable.cpp:46
// Sets up a table: remembers two counts and allocates the combined number of entries,
// each entry starting with an empty cached string.

static inline void* HeapAllocate(size_t size)
{
    return MemoryManager::Instance().Allocate(size, 0, false);
}

struct CachedString {
    void* pData;
};
void BSFixedString_ctor(CachedString* s);

struct Entry {
    CachedString First;
    union {
        uint64_t value;
        uint32_t low;
    };
    Entry()
    {
        BSFixedString_ctor(&First);
        value = 0;
        low = 0;
    }
    ~Entry() {}
    static void* operator new[](size_t size) { return HeapAllocate(size); }
};

struct EntryTable {
    Entry* pEntries;
    uint16_t usParamCount;
    uint16_t usTotalEntries;
    EntryTable(uint16_t a, uint16_t b);
};

// src: reasoned name (sizes and call pattern)
EntryTable::EntryTable(uint16_t auiParamCount, uint16_t auiLocalsCount)
{
    pEntries = 0;
    auiLocalsCount += auiParamCount;
    usTotalEntries = auiLocalsCount;
    usParamCount = auiParamCount;
    if (auiLocalsCount)
        pEntries = new Entry[auiLocalsCount];
}
