// Functions of bsanimation/BSRagdollUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include <string.h>
#include <stddef.h>

// @f4 0x141735080
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_8ecb477d {
extern "C" uint32_t lambda_8ecb477d_operator_call(void* visitor, uint16_t k0, uint16_t k1);
struct _141735080_Entry {
    uint16_t k0;
    uint16_t k1;
    uint32_t pad04;
    _141735080_Entry* next;
};

struct _141735080_Iter {
    _141735080_Entry* cur;
    _141735080_Entry* end;

    _141735080_Iter(_141735080_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _141735080_Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    _141735080_Entry* entries;

    _141735080_Iter Begin() const {
        return _141735080_Iter(entries, cap);
    }

    _141735080_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry callback.
// src: PC_PDB_2019 0x141735080
void _141735080_TraverseEntries(_141735080_Table* table, void* visitor) {
    _141735080_Iter it = table->Begin();
    _141735080_Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = lambda_8ecb477d_operator_call(visitor, it.cur->k0, it.cur->k1);
        it.Advance();
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_8ecb477d

// @f4 0x141735120
namespace ns_BSTScatterTableBase_KillTable_BSRagdollUtils {
// src: PC_PDB_2019 0x141735120
// BSTScatterTableBase<...>::KillTable<void __cdecl(short const&, short const&)>

extern "C" {
    void MemoryManager_Deallocate(void* manager, void* block, bool release);
    void MemoryManager_UpdateInitState(char* cbuffer, unsigned int* fence);
    extern unsigned int MemoryManager_Instance_uiinitFence;
    extern char MemoryManager_Instance_cbuffer[];
}

typedef struct
{
    short key;             // +0
    short value;           // +2
    unsigned char pad[4];  // +4 .. +7
    void* next;            // +8
} Entry;

typedef struct
{
    unsigned char pad0[4];    // +0
    unsigned int count;       // +4
    unsigned int field8;      // +8
    unsigned int fieldC;      // +c
    unsigned char pad1[0x10]; // +0x10 .. +0x1f
    Entry* pTable;            // +0x20
    unsigned char pad2[8];    // +0x28 .. +0x2f
} Table;

typedef void (__cdecl *Functor)(short const&, short const&);

void BSTScatterTableBase_KillTable_BSRagdollUtils(Table* self, Functor aFunctor, bool abFreeMemory)
{
    Entry* entries = self->pTable;
    unsigned int z = 0;
    Functor f = aFunctor;
    Table* s = self;
    if (entries)
    {
        unsigned int remaining = s->count;
        if (remaining)
        {
            do
            {
                --remaining;
                if (entries->next != (void*)z)
                {
                    f(entries->key, entries->value);
                    entries->next = (void*)z;
                }
                ++entries;
            } while (remaining);
        }
        if (abFreeMemory)
        {
            Entry* tbl = s->pTable;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, tbl, false);
            s->count = z;
            s->pTable = (Entry*)z;
        }
    }
    else
    {
        s->count = z;
    }
    unsigned int c = s->count;
    s->field8 = c;
    s->fieldC = c;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSRagdollUtils

// @f4 0x141735370
namespace ns_BSTScatterTableBase_SetAtImpl_BSRagdollUtils {
struct Object
{
    uint8_t unk00[0x20];
    void* unk20;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint16_t key, int flags);
bool BSTScatterTableKernel_SetAt_BSRagdollUtils(Object* object, void* field, uint32_t value, uint16_t* key, void* third, void* fourth);
void BSTScatterTableBase_Rehash_BSRagdollUtils(Object* object);

void BSTScatterTableBase_SetAtImpl_BSRagdollUtils(Object* object, uint16_t* key, void* third, void* fourth)
{
    uint32_t computed;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&computed, *key, 0);
    uint32_t value = computed;
    while (!BSTScatterTableKernel_SetAt_BSRagdollUtils(object, object->unk20, value, key, third, fourth))
        BSTScatterTableBase_Rehash_BSRagdollUtils(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSRagdollUtils

// @f4 0x141735400
namespace ns_BSTDefaultScatterTable_short_short_ctor {
void BSTScatterTableBase_ctor_BSRagdollUtils(void*);

void* BSTDefaultScatterTable_short_short_ctor(void* apArg1)
{
    BSTScatterTableBase_ctor_BSRagdollUtils(apArg1);
    return apArg1;
}
}   // namespace ns_BSTDefaultScatterTable_short_short_ctor

// @f4 0x141735420
namespace ns_BSTHashMap_short_short_BSTDefaultScatterTable_ctor {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_ctor_BSRagdollUtils(void*);

void* BSTHashMap_short_short_BSTDefaultScatterTable_ctor(Object* apArg1)
{
    BSTScatterTableBase_ctor_BSRagdollUtils(&apArg1->m8);
    return apArg1;
}
}   // namespace ns_BSTHashMap_short_short_BSTDefaultScatterTable_ctor

// @f4 0x141735440
namespace ns_BSTHashMapBase_ctor_BSRagdollUtils {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_ctor_BSRagdollUtils(void*);

void* BSTHashMapBase_ctor_BSRagdollUtils(Object* apArg1)
{
    BSTScatterTableBase_ctor_BSRagdollUtils(&apArg1->m8);
    return apArg1;
}
}   // namespace ns_BSTHashMapBase_ctor_BSRagdollUtils

// @f4 0x141735460
namespace ns_BSTScatterTable_ctor_BSRagdollUtils {
void BSTScatterTableBase_ctor_BSRagdollUtils(void*);

void* BSTScatterTable_ctor_BSRagdollUtils(void* apArg1)
{
    BSTScatterTableBase_ctor_BSRagdollUtils(apArg1);
    return apArg1;
}
}   // namespace ns_BSTScatterTable_ctor_BSRagdollUtils

// @f4 0x141735480
namespace ns_BSTScatterTableBase_ctor_BSRagdollUtils {
struct HashEntry
{
    uint64_t key;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    uint64_t field_18;
    HashEntry* entries;
};

extern char BSTScatterTableKernel_deadbeef_347;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* heap, int* state);
extern void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

// Initializes an empty scatter table with its capacity rounded up to a power of two and every entry marked free.
HashTable* BSTScatterTableBase_ctor_BSRagdollUtils(HashTable* table, uint32_t count)
{
    uint32_t capacity;
    if (count != 0) {
        capacity = 1;
        int bits = 31;
        while (capacity < count) {
            if (bits-- == 0)
                break;
            capacity += capacity;
        }
    } else {
        capacity = 0;
    }
    table->capacity = capacity;
    table->freeCount = capacity;
    table->freeCursor = capacity;
    table->chainEnd = reinterpret_cast<HashEntry*>(&BSTScatterTableKernel_deadbeef_347);
    HashEntry* entries;
    if (count != 0) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        entries = static_cast<HashEntry*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size_t(capacity) << 4, 0, false));
    } else {
        entries = 0;
    }
    table->entries = entries;
    if (count != 0 && entries && table->capacity) {
        uint32_t remaining = table->capacity;
        for (HashEntry* entry = entries; remaining; --remaining, ++entry)
            entry->next = 0;
    }
    return table;
}

}   // namespace ns_BSTScatterTableBase_ctor_BSRagdollUtils

// @f4 0x141735630
namespace ns_BSTScatterTableBase_dtor_BSRagdollUtils {
extern "C" {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTScatterTableKernel_NoOpFunctor_BSRagdollUtils(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
}

struct Object
{
    uint8_t pad0[0x4];
    uint32_t m4;
    uint8_t pad8[0x4];
    uint32_t mc;
    uint8_t pad10[0x10];
    void* m20;
};

struct Object2
{
    uint8_t pad0[0x8];
    void* m8;
};

void BSTScatterTableBase_dtor_BSRagdollUtils(Object* apArg1)
{
    if (apArg1->m20 != 0)
    {
        void* value = apArg1->m20;
        uint32_t count = apArg1->m4;
        Object2* cur = (Object2*)value;

        while (count--)
        {
            if (cur->m8 != 0)
            {
                BSTScatterTableKernel_NoOpFunctor_BSRagdollUtils(cur, (uint8_t*)cur + 2);
                cur->m8 = 0;
            }
            cur = (Object2*)((uint8_t*)cur + 0x10);
        }

        void* value6 = apArg1->m20;
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            void* value5 = apArg1->m20;
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            value6 = value5;
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value6, 0);

        *(void**)((uint8_t*)apArg1 + 4) = 0;
        apArg1->m20 = 0;
        apArg1->mc = 0;
        return;
    }

    *(void**)((uint8_t*)apArg1 + 4) = 0;
    apArg1->mc = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_BSRagdollUtils

// @f4 0x141735740
namespace ns_hkbnpRagdollSkeletonRemapData_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
};

extern unsigned char hkBaseObject_vftable[];
void BSTScatterTableBase_dtor_BSRagdollUtils(void*);

void* hkbnpRagdollSkeletonRemapData_dtor(Object* apArg1)
{
    BSTScatterTableBase_dtor_BSRagdollUtils(&apArg1->m18);
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkbnpRagdollSkeletonRemapData_dtor

// @f4 0x141735780
namespace ns_hkbRagdollInterface_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkbRagdollInterface_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbRagdollInterface_operator_delete

// @f4 0x141735810
namespace ns_hkbRagdollInterface_scalar_deleting_dtor {
// src: PC_PDB_2019 0x141735810
// Deleting destructor of a Havok referenced object: the destructor only walks the base
// classes (writing the base-most vtable), and the delete flag returns the block to the
// heap allocator of the thread's memory router.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter's thread-local slot index

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(unsigned int numBytes);                // +0x08
    virtual void blockFree(void* memory, unsigned int numBytes);     // +0x10
};

struct hkMemoryRouter
{
    static hkMemoryRouter& getInstance()
    {
        return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    }

    hkMemoryAllocator& heap() { return *m_heap; }

    char m_stack[0x58];
    hkMemoryAllocator* m_heap;   // +0x58
};

// The Havok object root; its destructor is the last one to run and so the vtable the
// object is left with.
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

// The size the object was allocated with rides in the header word right under the
// reference count; 0xFFFF means "not recorded".
class hkReferencedObject : public hkBaseObject
{
public:
    virtual ~hkReferencedObject() {}

    unsigned short m_pad08;      // +0x08
    unsigned short m_memSize;    // +0x0a
};

class hkbRagdollInterface : public hkReferencedObject
{
};

void* hkbRagdollInterface_scalar_deleting_dtor(hkbRagdollInterface* self, unsigned int flags)
{
    self->hkReferencedObject::~hkReferencedObject();
    if (flags & 1)
    {
        unsigned int numBytes = sizeof(hkbRagdollInterface);
        unsigned short recorded = self->m_memSize;
        if (recorded != 0xFFFF)
            numBytes = recorded;
        hkMemoryRouter::getInstance().heap().blockFree(self, numBytes);
    }
    return self;
}
}   // namespace ns_hkbRagdollInterface_scalar_deleting_dtor

// @f4 0x141735870
namespace ns_hkbnpRagdollScaledSkeleton_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbnpRagdollScaledSkeleton_scalar_deleting_dtor

// @f4 0x1417358d0
namespace ns_hkbnpRagdollSkeletonRemapData_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x2];
    unsigned short ma; // +0xa
    uint8_t padc[0xc];
    unsigned char m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x58];
    Object3* m58; // +0x58
};

struct Object3
{
    virtual void unk0();
    virtual void unk8();
    virtual void* unk10(void*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkBaseObject_vftable[];
void* BSTScatterTableBase_dtor_BSRagdollUtils(void*, int);

void* hkbnpRagdollSkeletonRemapData_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    BSTScatterTableBase_dtor_BSRagdollUtils(&apArg1->m18, apArg2);
    apArg1->m0 = hkBaseObject_vftable;
    int value5 = apArg2;
    if ((apArg2 & 1) != 0)
    {
        int value2 = 0x40;
        if (apArg1->ma != 0xffff)
        {
            value2 = apArg1->ma;
        }
        Object2* result2 = (Object2*)((Object2*)TlsGetValue(hkMemoryRouter_s_memoryRouter));
        result2->m58->unk10(apArg1, value2);
        value5 = value2;
    }
    return apArg1;
}
}   // namespace ns_hkbnpRagdollSkeletonRemapData_scalar_deleting_dtor

// @f4 0x141735940
namespace ns_hkbnpSerializedRagdollInterface_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbnpSerializedRagdollInterface_scalar_deleting_dtor

// @f4 0x1417359a0
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSRagdollUtils {
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_Allocate(uint64_t, uint64_t, uint64_t, uint64_t);
extern void MemoryManager_UpdateInitState(uint64_t, uint64_t);

void BSTScatterTableHeapAllocator_Allocate_BSRagdollUtils(uint64_t argument1,uint32_t argument2)
{
  if (MemoryManager_Instance_uiinitFence != 2) {
    MemoryManager_UpdateInitState((uint64_t)(MemoryManager_Instance_cbuffer), (uint64_t)(&MemoryManager_Instance_uiinitFence));
  }
  MemoryManager_Allocate((uint64_t)(MemoryManager_Instance_cbuffer), (uint64_t)((uint64_t)argument2 << 4), (uint64_t)(0), (uint64_t)(0));
  return;
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSRagdollUtils

// @f4 0x141735a50
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSRagdollUtils {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSTScatterTableHeapAllocator_Deallocate_BSRagdollUtils(void* apArg1, void* apArg2)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg2, 0);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSRagdollUtils

// @f4 0x141735ad0
namespace ns_BSTScatterTableKernel_GetNewEntry_BSRagdollUtils {
// Takes a free entry from a scatter table: walks the free index down through the entry array until it reaches
// an entry with no chain link, and counts it as used. Returns null when no entry is free.

typedef unsigned int uint32_t;

// BSTScatterTable's bookkeeping (field names after CommonLibF4); a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        unsigned char unknown000[8];
        Entry* next;
    };

    Entry* BSTScatterTableKernel_GetNewEntry_BSRagdollUtils(Entry* entries);

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
};

ScatterTable::Entry* ScatterTable::BSTScatterTableKernel_GetNewEntry_BSRagdollUtils(Entry* entries)
{
    Entry* entry = 0;
    if (freeCount != 0)
    {
        uint32_t mask = capacity - 1;
        do
        {
            freeIndex = (freeIndex - 1) & mask;
            Entry* candidate = &entries[freeIndex];
            if (candidate->next == 0)
                entry = candidate;
        } while (entry == 0);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSRagdollUtils

// @f4 0x141735b20
namespace ns_BSTScatterTableKernel_GetOccupied_BSRagdollUtils {
// addr: 0x141735b20
// src: reasoned first-occupied-slot scan over a slot range

struct Slot
{
    const void* pKey;
    const void* pValue;
};

struct SlotIter
{
    const Slot* p;
    const Slot* e;
};

const Slot* BSTScatterTableKernel_GetOccupied_BSRagdollUtils(const Slot* a, const Slot* e)
{
    SlotIter i = { a, e };
    while (true) { bool c = i.p < i.e && i.p->pValue == 0; if (!c) break; i.p++; }
    return i.p;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_BSRagdollUtils

// @f4 0x141735b40
namespace ns_BSTScatterTableKernel_HashToEntry_BSRagdollUtils {
int64_t BSTScatterTableKernel_HashToEntry_BSRagdollUtils(int64_t argument1,int64_t argument2,uint32_t argument3)
{
  return (uint64_t)(*(int *)(argument1 + 4) - 1U & argument3) * 0x10 + argument2;
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BSRagdollUtils

// @f4 0x141735b60
namespace ns_BSTScatterTableKernel_InitializeTable_BSRagdollUtils {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x4];
    int m4; // +0x4
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object3
{
    void* m0; // +0x0
};


void BSTScatterTableKernel_InitializeTable_BSRagdollUtils(Object* apArg1, Object2* apArg2)
{
    if (apArg2 != 0 && apArg1->m4 != 0)
    {
        int value = apArg1->m4;
        int cur = value;
        Object3* cur2 = (Object3*)&apArg2->m8;
        do
        {
            cur2->m0 = 0;
            cur = cur - 1;
            cur2 = (Object3*)((uint8_t*)cur2 + 0x10);
        } while ((cur) != 0);
    }
}
}   // namespace ns_BSTScatterTableKernel_InitializeTable_BSRagdollUtils

// @f4 0x141735b80
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSRagdollUtils {
// src: PC_PDB_2019 (BSTScatterTableDefaultKVStorage)
struct BSTScatterTableDefaultKVStorage {
};

// src: PC_PDB_2019 (BSTScatterTableDefaultHashPolicy<T>)
template <class T>
struct BSTScatterTableDefaultHashPolicy {
};

// src: PC_PDB_2019 (BSTScatterTableEntry<K,V,Storage>)
template <class K, class V, class Storage>
struct BSTScatterTableEntry {
};

// src: PC_PDB_2019 (BSTScatterTableHeapAllocator<Entry>)
template <class Entry>
struct BSTScatterTableHeapAllocator {
};

// src: PC_PDB_2019 (BSTScatterTableTraits<Key,Value,Storage,HashPolicy,Allocator,MaxLoad>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int MaxLoad>
struct BSTScatterTableTraits {
};

// src: PC_PDB_2019 (BSTScatterTableKernel<Traits>)
template <class Traits>
struct BSTScatterTableKernel {
    // src: PC_PDB_2019 0x141735b80
    static void NoOpFunctor(const short&, const short&) {}
};

// The scatter table the functor belongs to.  src: PC_PDB_2019
typedef BSTScatterTableTraits<short, short, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<short>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<short, short, BSTScatterTableDefaultKVStorage> >,
                              8> ScatterTraits;

typedef BSTScatterTableKernel<ScatterTraits> ScatterKernel;

// Taking the address emits the functor out of line.
void (*g_pfnNoOpFunctor)(const short&, const short&) = &ScatterKernel::NoOpFunctor;
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSRagdollUtils

// @f4 0x141735b90
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BSRagdollUtils {
extern unsigned char BSTScatterTableKernel_deadbeef_347[];

void* BSTScatterTableKernel_QTerminatorAddr_BSRagdollUtils()
{
    return BSTScatterTableKernel_deadbeef_347;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BSRagdollUtils

// @f4 0x141735ba0
namespace ns_BSTScatterTableBase_Rehash_BSRagdollUtils {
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
    // src: PC_PDB_2019 0x141b107a0
    void GenerateCRC(uint32_t& crc, uint32_t value, uint32_t seed);
}

// src: PC_PDB_2019
struct BSTScatterTableDefaultKVStorage {
};

// src: PC_PDB_2019
template <class Key>
struct BSTScatterTableDefaultHashPolicy {
    uint32_t operator()(Key key) const
    {
        uint32_t crc;
        BSCRC32::GenerateCRC(crc, static_cast<uint16_t>(key), 0);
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

typedef BSTScatterTableEntry<short, short, BSTScatterTableDefaultKVStorage> TableEntry;
typedef BSTScatterTableTraits<short, short, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<short>, BSTScatterTableHeapAllocator<TableEntry>, 8> TableTraits;

// src: PC_PDB_2019 0x141735ba0
template void BSTScatterTableBase<TableTraits>::Rehash();
}   // namespace ns_BSTScatterTableBase_Rehash_BSRagdollUtils

// @f4 0x141735cf0
namespace ns_BSTScatterTableKernel_SetAt_BSRagdollUtils_2 {
struct ScatterEntry {
    uint16_t key;
    uint8_t val[6];
    ScatterEntry* next;
};

struct ScatterTable;

extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* outHash, uint32_t key, uint32_t seed);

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

// src: PC_PDB_2019 0x141735cf0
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
                    BSCRC32_GenerateCRC_u_int_u_int_u_int(&existingHash, (uint16_t)entry->key, 0);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BSRagdollUtils_2

// @f4 0x141735e90
namespace ns_BSTScatterTableBase_SetAtImpl_short_short_BSRagdollUtils {
extern "C" {
void __fastcall BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* outHash, uint32_t val, uint32_t seed);
bool __fastcall BSTScatterTableKernel_SetAt_BSRagdollUtils(void* self, void* entries, uint32_t hash, const void* key, const void* val, void* functor);
void __fastcall BSTScatterTableBase_Rehash_BSRagdollUtils(void* self);
}

struct ScatterBaseNode {
    uint8_t pad00[0x20];
    void* entries;

    // src: PC_PDB_2019 0x141735e90
    bool SetAtImpl(const uint16_t* key, const void* val);
};

bool ScatterBaseNode::SetAtImpl(const uint16_t* key, const void* val) {
    uint8_t functor;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *key, 0);
    uint32_t h = hash;
    bool ok = BSTScatterTableKernel_SetAt_BSRagdollUtils(this, entries, h, key, val, &functor);
    while (!ok) {
        BSTScatterTableBase_Rehash_BSRagdollUtils(this);
        ok = BSTScatterTableKernel_SetAt_BSRagdollUtils(this, entries, h, key, val, &functor);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_short_short_BSRagdollUtils
