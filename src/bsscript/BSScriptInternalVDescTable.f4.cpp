// Functions of bsscript/BSScriptInternalVDescTable in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142793fb0
namespace ns_BSScript_Internal_VDescTable_ctor_u_int_u_int {
// Sets up a table: remembers two counts and allocates the combined number of entries,
// each entry starting with an empty cached string.

extern uint32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, uint32_t* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

static inline void* HeapAllocate(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

struct CachedString {
    void* text;
};
void BSFixedString_ctor_void(CachedString* s);

struct Entry {
    CachedString name;
    union {
        uint64_t value;
        uint32_t low;
    };
    Entry()
    {
        BSFixedString_ctor_void(&name);
        value = 0;
        low = 0;
    }
    ~Entry() {}
    static void* operator new[](size_t size) { return HeapAllocate(size); }
};

struct EntryTable {
    Entry* entries;
    uint16_t head;
    uint16_t total;
    EntryTable(uint16_t a, uint16_t b);
};

// src: reasoned name (sizes and call pattern)
EntryTable::EntryTable(uint16_t a, uint16_t b)
{
    entries = 0;
    b += a;
    total = b;
    head = a;
    if (b)
        entries = new Entry[b];
}
}   // namespace ns_BSScript_Internal_VDescTable_ctor_u_int_u_int
