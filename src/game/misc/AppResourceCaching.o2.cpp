// Functions of game/misc/AppResourceCaching in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <ctype.h>
#include <windows.h>

// @f4 0x140d0f090
namespace ns_BSTScatterTableHeapAllocator_Deallocate_AppResourceCaching {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_AppResourceCaching(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_AppResourceCaching

// @f4 0x140d0f0d0
namespace ns_BSTScatterTableHeapAllocator_Deallocate_AppResourceCaching_2 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_AppResourceCaching_2(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_AppResourceCaching_2

// @f4 0x140d0f150
namespace ns_BSTArray_DestructItems_AppResourceCaching {
struct BSFixedString
{
    ~BSFixedString();
    uint8_t unknown000[0x10];
};

struct StringArray
{
    uint32_t flags;
    uint8_t unknown004[4];
    BSFixedString* strings;
};

void BSTArray_DestructItems_AppResourceCaching(StringArray* object, uint32_t index, uint32_t count)
{
    BSFixedString* base;
    if (object->flags & 0x80000000)
        base = (BSFixedString*)&object->strings;
    else
        base = object->strings;
    BSFixedString* current = base + index;
    if (count != 0)
    {
        uint64_t remaining = count;
        do
        {
            current->BSFixedString::~BSFixedString();
            ++current;
            --remaining;
        } while (remaining != 0);
    }
}
}   // namespace ns_BSTArray_DestructItems_AppResourceCaching

// @f4 0x140d0f1a0
namespace ns_AppResourceCaching_Manager_Enable {
struct Object;

struct Member8_Object
{
	char data[0x8];
};

struct Member10_Object
{
	char data[0x11d];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
	Member10_Object k10;
	unsigned char u12d;
};

extern unsigned __int64 BSTSingletonExplicit_pInstanceS_2;
void BSResource_RegisterNameFoundEventSink();
void BSResource_RegisterArchiveRegisteredEventSink(void*);
void BSTEventSource_TESDataHandlerPostBuildFileListEvent_RegisterSink(unsigned __int64, void*);
void BSResource_UnregisterNameFoundEventSink();
unsigned __int64 BSResource_UnregisterArchiveRegisteredEventSink(void*);
void BSTEventSource_TESDataHandlerPostBuildFileListEvent_UnregisterSink(unsigned __int64, void*);

void AppResourceCaching_Manager_Enable(Object* apThis, unsigned char auiArg1)
{
	if ((unsigned char)auiArg1 != apThis->u12d)
	{
	apThis->u12d = (unsigned char)auiArg1;
	if ((unsigned char)auiArg1)
	{
	BSResource_RegisterNameFoundEventSink();
	BSResource_RegisterArchiveRegisteredEventSink(&apThis->k8);
	unsigned __int64 v0 = BSTSingletonExplicit_pInstanceS_2;
	BSTEventSource_TESDataHandlerPostBuildFileListEvent_RegisterSink(v0, &apThis->k10);
	return;
	}
	BSResource_UnregisterNameFoundEventSink();
	unsigned __int64 r4 = BSResource_UnregisterArchiveRegisteredEventSink(&apThis->k8);
	unsigned __int64 v1 = r4;
	BSTEventSource_TESDataHandlerPostBuildFileListEvent_UnregisterSink(BSTSingletonExplicit_pInstanceS_2, &apThis->k10);
	return;
	}
}
}   // namespace ns_AppResourceCaching_Manager_Enable

// @f4 0x140d0f210
namespace ns_AppResourceCaching_Manager_FlushTask {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* manager, void* state);

struct SmallEntry {
    uint32_t key;
    uint32_t value;
    SmallEntry* next;

    void Destroy();
};

struct LargeEntry {
    uint8_t key[0xc];
    uint32_t value;
    LargeEntry* next;

    void Destroy();
};

void BSTScatterTableKernel_NoOpFunctor_AppResourceCaching(SmallEntry* entry, uint32_t* value);
void BSTScatterTableKernel_NoOpFunctor_BSResource_ID_u_int(LargeEntry* entry, uint32_t* value);

inline void SmallEntry::Destroy()
{
    BSTScatterTableKernel_NoOpFunctor_AppResourceCaching(this, &value);
}

inline void LargeEntry::Destroy()
{
    BSTScatterTableKernel_NoOpFunctor_BSResource_ID_u_int(this, &value);
}

template <class Entry> struct HashTable {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint64_t freeCount;
    Entry* sentinel;
    uint64_t unk20;
    Entry* entries;

    __forceinline void Clear()
    {
        Entry* entry = entries;
        if (entry) {
            for (uint32_t count = capacity; count != 0;) {
                --count;
                if (entry->next) {
                    entry->Destroy();
                    entry->next = 0;
                }
                ++entry;
            }
            void* memory = entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(memory, false);
            entries = 0;
        }
        capacity = 0;
        freeCount = 0;
    }
};

class RefCountedObject {
public:
    virtual ~RefCountedObject();

    long refCount;
};

class Manager {
public:
    void BSResource_CacheDrive_RegisterTask(RefCountedObject** object, uint32_t reason);
};

void BSResource_GetCacheDrive(Manager** manager);

struct Owner {
    uint8_t unk00[0x20];
    HashTable<SmallEntry> smallTable;
    HashTable<LargeEntry> largeTable;
    uint8_t unk80[0x110 - 0x80];
    RefCountedObject* object;
    uint8_t unk118[0x12d - 0x118];
    bool registered;
};

void AppResourceCaching_Manager_FlushTask(Owner* owner, uint32_t reason)
{
    if (owner->registered && owner->object) {
        Manager* manager = 0;
        BSResource_GetCacheDrive(&manager);
        manager->BSResource_CacheDrive_RegisterTask(&owner->object, reason);

        RefCountedObject* object = owner->object;
        if (object) {
            owner->object = 0;
            if (_InterlockedDecrement(&object->refCount) == 0) {
                delete object;
            }
        }

        owner->smallTable.Clear();
        owner->largeTable.Clear();
    }
}
}   // namespace ns_AppResourceCaching_Manager_FlushTask

// @f4 0x140d0f3e0
namespace ns_BSTHashMapBase_GetAt_BSResource_ID_u_int {
// BSTHashMapBase_GetAt_BSResource_ID_u_int: scatter table lookup, copies the found value out.
struct Entry {
    char pad[0xc];
    uint32_t value;
};

struct Table {
    char pad[0x20];
    void* entries;
};

struct Owner {
    char pad[8];
    Table table;
};

Entry* BSTScatterTableKernel_GetAt_AppResourceCaching_2(Table* table, void* entries, uint32_t hash, const uint32_t* key);

static inline bool Contains(Entry* e)
{
    return e ? true : false;
}

bool BSTHashMapBase_GetAt_BSResource_ID_u_int(Owner* self, const uint32_t* key, uint32_t* out)
{
    Table* table = &self->table;
    Entry* e = BSTScatterTableKernel_GetAt_AppResourceCaching_2(table, table->entries, *key, key);
    bool found = Contains(e);
    if (found) {
        *out = e->value;
    }
    return found;
}
}   // namespace ns_BSTHashMapBase_GetAt_BSResource_ID_u_int

// @f4 0x140d0f470
namespace ns_BSTScatterTableKernel_GetAt_AppResourceCaching_3 {
struct Key {
    uint32_t a;
    uint32_t b;
    uint32_t c;
};

struct Entry {
    Key key;
    uint32_t pad;
    Entry* next;
};

class Table {
public:
    Entry* Find(Entry* entries, uint32_t hash, const Key* key);

    uint32_t unused;
    uint32_t mask;
    uint64_t unused2;
    Entry* sentinel;
};

Entry* Table::Find(Entry* entries, uint32_t hash, const Key* key)
{
    Entry* result = 0;
    if (entries) {
        Entry* e = entries + (uint64_t)((mask - 1) & hash);
        if (e && e->next) {
            uint64_t rhs = ((uint64_t)key->b << 32) | key->a;
            uint32_t rc = key->c;
            do {
                uint64_t lhs = ((uint64_t)e->key.b << 32) | e->key.a;
                bool x = lhs == rhs;
                bool y = e->key.c == rc;
                if (x & y) {
                    result = e;
                    break;
                }
                e = e->next;
            } while (e && e != sentinel);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_AppResourceCaching_3

// @f4 0x140d0f510
namespace ns_BSTScatterTableKernel_GetAt_AppResourceCaching_4 {
struct Key {
    uint32_t a;
    uint32_t b;
    uint32_t c;
};

struct Node {
    Key key;
    Node* next;
};

static inline bool KeyEq(const Key& x, const Key& y)
{
    uint64_t xl = ((uint64_t)x.b << 32) | x.a;
    uint64_t yl = ((uint64_t)y.b << 32) | y.a;
    bool lo = xl == yl;
    bool hi = x.c == y.c;
    return (lo & hi) != 0;
}

class NodeTable {
public:
    Node* Find(Node* table, uint32_t hash, const Key* key);

    uint32_t pad0;
    uint32_t mask;
    uint8_t pad8[0x8];
    Node* sentinel;
};

Node* NodeTable::Find(Node* table, uint32_t hash, const Key* key)
{
    Node* result = 0;
    if (table) {
        Node* n = table + (uint64_t)((mask - 1) & hash);
        if (n && n->next != result) {
            do {
                if (KeyEq(n->key, *key)) {
                    result = n;
                    break;
                }
                n = n->next;
            } while (n && n != sentinel);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_AppResourceCaching_4

// @f4 0x140d0f600
namespace ns_BSTScatterTableBase_GetAtImpl_BSResource_ID_u_int {
char* BSTScatterTableKernel_GetAt_AppResourceCaching_2(char*, char*, uint32_t, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool BSTScatterTableBase_GetAtImpl_BSResource_ID_u_int(char* arg0, char* arg1, char* arg2)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>(arg1);
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x20));
    char* result3 = BSTScatterTableKernel_GetAt_AppResourceCaching_2(arg0, value2, value1, arg1);
    bool value4 = result3 != 0;
    if (value4 != 0) {
        uint32_t value5 = *reinterpret_cast<uint32_t*>((result3 + 0xC));
        *reinterpret_cast<uint32_t*>(arg2) = value5;
    }
    return value4;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSResource_ID_u_int

// @f4 0x140d0f630
namespace ns_BSTScatterTableBase_GetAtImpl_BSResource_ID_BSResource_ID {
struct Vec3
{
    float x, y, z;
    Vec3& operator=(const Vec3& o) { z = o.z; uint64_t xy = ((uint64_t)*(const uint32_t*)&o.y << 32) | *(const uint32_t*)&o.x; *(uint32_t*)&x = (uint32_t)xy; *(uint32_t*)&y = (uint32_t)(xy >> 32); return *this; }
};

struct Table
{
    char pad[0x20];
    void* entries;          // 0x20
};

void BSCRC32_GenerateCRC_u_int_void_u_int_u_int(uint32_t* outHash, const void* key, uint32_t seed, uint32_t size);
Vec3* BSTScatterTableKernel_GetAt_AppResourceCaching_3(Table* self, void* entries, uint32_t hash, const void* key);

bool BSTScatterTableBase_GetAtImpl_BSResource_ID_BSResource_ID(Table* self, const void* key, Vec3* out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_void_u_int_u_int(&hash, key, 12, 0);
    Vec3* found = BSTScatterTableKernel_GetAt_AppResourceCaching_3(self, self->entries, hash, key);
    bool ok = found != 0;
    if (ok)
        *out = *found;
    return ok;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSResource_ID_BSResource_ID

// @f4 0x140d0f6b0
namespace ns_BSTSetBase_GetIsElement_BSResource_ID {
// The hash function.  src: traced callee
extern "C" void BSCRC32_GenerateCRC_u_int_void_u_int_u_int(void* dst, void* src, uint32_t a3, uint32_t a4);

// The table lookup.  src: traced callee
extern "C" void* BSTScatterTableKernel_GetAt_AppResourceCaching_3(void* table, void* p, uint32_t hash, void* key);

// The hash table.  src: reasoned name
struct HashTable {
    uint32_t m_uField0;      // +0x00
    uint32_t m_uField4;      // +0x04
    uint8_t m_pad008[0x18];
    void* m_pField20;        // +0x20
};

// The owner.  src: reasoned name
struct Owner {
    uint8_t m_pad000[8];
    HashTable m_table;       // +0x08
};

// Looks the key up in the owner's table.  src: reasoned name
bool BSTSetBase_GetIsElement_BSResource_ID(Owner* self, void* a2)
{
    HashTable* table = (HashTable*)((char*)self + 8);

    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_void_u_int_u_int(&hash, a2, 0xc, 0);

    void* r = BSTScatterTableKernel_GetAt_AppResourceCaching_3(table, table->m_pField20, hash, a2);
    return r != 0;
}
}   // namespace ns_BSTSetBase_GetIsElement_BSResource_ID

// @f4 0x140d0f700
namespace ns_BSTScatterTableKernel_GetNewEntry_AppResourceCaching {
struct HashEntry
{
    uint64_t value;     // 00
    HashEntry* next;    // 08
};

struct HashTable
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry* BSTScatterTableKernel_GetNewEntry_AppResourceCaching(HashTable* table, HashEntry* entries)
{
    HashEntry* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_AppResourceCaching

// @f4 0x140d0f750
namespace ns_BSTScatterTableKernel_GetNewEntry_AppResourceCaching_2 {
// The same machine code as BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure>*,256,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>>,256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>*) (0x140011ca0); the declarations below are named after that copy's types.

// BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure>*>: one slot of the hash table.
struct BSFixedStringIBSTCreatorIProcedureEntry {
    void* key;
    void* value;
    BSFixedStringIBSTCreatorIProcedureEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIProcedureEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* BSTScatterTableKernel_GetNewEntry_AppResourceCaching_2(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::BSTScatterTableKernel_GetNewEntry_AppResourceCaching_2(BSFixedStringIBSTCreatorIProcedureEntry* entries)
{
    BSFixedStringIBSTCreatorIProcedureEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_AppResourceCaching_2

// @f4 0x140d0f7b0
namespace ns_BSTScatterTableKernel_GetNewEntry_AppResourceCaching_3 {
// The same machine code as BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure>*,256,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>>,256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>*) (0x140011ca0); the declarations below are named after that copy's types.

// BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure>*>: one slot of the hash table.
struct BSFixedStringIBSTCreatorIProcedureEntry {
    void* key;
    void* value;
    BSFixedStringIBSTCreatorIProcedureEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIProcedureEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* BSTScatterTableKernel_GetNewEntry_AppResourceCaching_3(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::BSTScatterTableKernel_GetNewEntry_AppResourceCaching_3(BSFixedStringIBSTCreatorIProcedureEntry* entries)
{
    BSFixedStringIBSTCreatorIProcedureEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_AppResourceCaching_3

// @f4 0x140d0f820
namespace ns_BSTScatterTableDefaultHashPolicy_BSResource_ID_Hash {
void BSCRC32_GenerateCRC_u_int_void_u_int_u_int(void* buffer, void* context, uint32_t count, uint32_t flags);

uint32_t BSTScatterTableDefaultHashPolicy_BSResource_ID_Hash(void* object, void* context)
{
    uint32_t result;
    BSCRC32_GenerateCRC_u_int_void_u_int_u_int(&result, context, 12, 0);
    return result;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_BSResource_ID_Hash

// @f4 0x140d0f950
namespace ns_BSTSingletonSDM_InitSDM_AppResourceCaching {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_271;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_AppResourceCaching_Manager_QBuffer_cBuffer;
Singleton* AppResourceCaching_Manager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_AppResourceCaching()
{
    if (!BSTSingletonSDMBase_pinstanceS_271)
        BSTSingletonSDMBase_pinstanceS_271 = AppResourceCaching_Manager_ctor(&BSTSingletonSDMOpStaticBuffer_AppResourceCaching_Manager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_AppResourceCaching

// @f4 0x140d0f980
namespace ns_BSTSingletonSDMBase_InitSDM_AppResourceCaching {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_271;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_AppResourceCaching_Manager_QBuffer_cBuffer;
Singleton* AppResourceCaching_Manager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_AppResourceCaching()
{
    if (!BSTSingletonSDMBase_pinstanceS_271)
        BSTSingletonSDMBase_pinstanceS_271 = AppResourceCaching_Manager_ctor(&BSTSingletonSDMOpStaticBuffer_AppResourceCaching_Manager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_AppResourceCaching

// @f4 0x140d0fa10
namespace ns_BSTSingletonSDM_KillSDM_AppResourceCaching {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* BSTSingletonSDMBase_pinstanceS_271;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void BSTSingletonSDM_KillSDM_AppResourceCaching() {
    if (BSTSingletonSDMBase_pinstanceS_271) {
        BSTSingletonSDMBase_pinstanceS_271->Destroy(false);
        BSTSingletonSDMBase_pinstanceS_271 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_AppResourceCaching

// @f4 0x140d0fa40
namespace ns_BSTSingletonSDMBase_KillSDM_AppResourceCaching {
// AppResourceCaching::`anonymous_namespace'::Manager: the singleton object (destroyed through its virtual destructor).
class AppResourceCaching_Anonymous_namespace_Manager {
public:
    virtual ~AppResourceCaching_Anonymous_namespace_Manager();
};

extern AppResourceCaching_Anonymous_namespace_Manager* BSTSingletonSDMBase_pinstanceS_271_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<AppResourceCaching::`anonymous_namespace'::Manager,BSTSingletonSDMOpStaticBuffer<AppResourceCaching::`anonymous_namespace'::Manager>>>
struct AppResourceCaching_Anonymous_namespace_ManagerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void AppResourceCaching_Anonymous_namespace_ManagerSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_271_global) {
        BSTSingletonSDMBase_pinstanceS_271_global->~AppResourceCaching_Anonymous_namespace_Manager();
        BSTSingletonSDMBase_pinstanceS_271_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_AppResourceCaching

// @f4 0x140d0fa70
namespace ns_BSTScatterTableKernel_NoOpFunctor_AppResourceCaching {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_AppResourceCaching()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_AppResourceCaching

// @f4 0x140d0fa80
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSResource_ID_u_int {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSResource_ID_u_int()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSResource_ID_u_int

// @f4 0x140d0fa90
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSResource_ID_BSResource_ID {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSResource_ID_BSResource_ID()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSResource_ID_BSResource_ID

// @f4 0x140d0faa0
namespace ns_AppResourceCaching_CacheESMOp_OnComplete {
// Does nothing (an empty override or callback).
void AppResourceCaching_CacheESMOp_OnComplete()
{
}
}   // namespace ns_AppResourceCaching_CacheESMOp_OnComplete

// @f4 0x140d0fab0
namespace ns_BSResource_CacheDrive_Op_OnComplete {
// Does nothing (an empty override or callback).
void BSResource_CacheDrive_Op_OnComplete()
{
}
}   // namespace ns_BSResource_CacheDrive_Op_OnComplete

// @f4 0x140d0fac0
namespace ns_BSResource_CacheDrive_Op_OnError {
// Does nothing (an empty override or callback).
void BSResource_CacheDrive_Op_OnError()
{
}
}   // namespace ns_BSResource_CacheDrive_Op_OnError

// @f4 0x140d0fad0
namespace ns_BSResource_CacheDrive_Op_OnInit {
// Does nothing (an empty override or callback).
void BSResource_CacheDrive_Op_OnInit()
{
}
}   // namespace ns_BSResource_CacheDrive_Op_OnInit

// @f4 0x140d0fae0
namespace ns_BSResource_CacheDrive_Op_OnPacketWrite {
// Does nothing (an empty override or callback).
void BSResource_CacheDrive_Op_OnPacketWrite()
{
}
}   // namespace ns_BSResource_CacheDrive_Op_OnPacketWrite

// @f4 0x140d0faf0
namespace ns_AppResourceCaching_CacheESMOp_OnValid {
// Does nothing (an empty override or callback).
void AppResourceCaching_CacheESMOp_OnValid()
{
}
}   // namespace ns_AppResourceCaching_CacheESMOp_OnValid

// @f4 0x140d0fb00
namespace ns_BSResource_CacheDrive_Op_OnValid {
// Does nothing (an empty override or callback).
void BSResource_CacheDrive_Op_OnValid()
{
}
}   // namespace ns_BSResource_CacheDrive_Op_OnValid

// @f4 0x140d0fe70
namespace ns_AppResourceCaching_Manager_ProcessEvent_AppResourceCaching_2 {
enum BSEventNotifyControl
{
    BSEVENT_CONTINUE = 0,
    BSEVENT_STOP = 1
};

template <class T> class BSTEventSource;

template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* apSource) = 0;
};

namespace BSResource
{
    struct FileID
    {
        unsigned int uiFile;
        unsigned int uiExt;
    };

    struct ID : FileID
    {
        unsigned int uiDir;
    };

    class Location;

    struct NameFoundEvent
    {
        const char* pNameText;
        const ID& rID;
        Location& rLocation;
    };

    struct ArchiveRegisteredEvent;

    unsigned int QPathSeparator();
}

struct TESDataHandlerPostBuildFileListEvent;

// Empty singleton base (static-buffer policy), declared only for the layout.
template <class T>
struct BSTSingletonSDM
{
};

// Scatter table entry and table field names are guesses; offsets are the real ones.
template <class Key, class Value>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<Key, Value> Entry;

    const Entry* Find(const Key& arKey) const
    {
        const Entry* pFound = 0;
        if (pTable)
        {
            const Entry* pEntry = &pTable[arKey & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key == arKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool GetAt(const Key& arKey, Value& arValue) const
    {
        const Entry* pEntry = Find(arKey);
        bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->value;
        return bFound;
    }

    uint64_t uiUnknown00;   // meaning unknown
    unsigned int uiUnknown08; // meaning unknown
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pSentinel;
    uint64_t uiAllocator;   // meaning unknown (allocator state)
    Entry* pTable;
};

namespace AppResourceCaching
{
    namespace
    {
        class Manager;
    }
}

// Manager::AddOp (not bound in the symbol map).
void AppResourceCaching_Manager_AddOp(AppResourceCaching::Manager* apManager, const char* apPath,
                   BSResource::Location& arLocation, unsigned int auiValue);

namespace AppResourceCaching
{
    namespace
    {
        // Bases from the Manager vtable symbols (one vtable per event sink) and its RTTI.
        class Manager : public BSTSingletonSDM<Manager>,
                        public BSTEventSink<BSResource::NameFoundEvent>,
                        public BSTEventSink<BSResource::ArchiveRegisteredEvent>,
                        public BSTEventSink<TESDataHandlerPostBuildFileListEvent>
        {
        public:
            virtual BSEventNotifyControl ProcessEvent(const BSResource::NameFoundEvent& arEvent,
                                                      BSTEventSource<BSResource::NameFoundEvent>*);

            uint64_t uiUnknown18;   // meaning unknown (the constructor treats this+0x18 as the singleton base)
            BSTHashMap<unsigned int, unsigned int> kDirMap;   // name is a guess
            BSTHashMap<BSResource::ID, unsigned int> kFileMap;   // name is a guess; type from the SetAt symbols
            BSTHashMap<BSResource::ID, BSResource::ID> kFileSet;  // a BSTSet<ID> in the destructor; name is a guess
            uint64_t uiUnknownB0;   // meaning unknown
            uint64_t uiUnknownB8;   // meaning unknown
            uint64_t uiUnknownC0;   // meaning unknown
            uint64_t uiUnknownC8;   // meaning unknown
            uint64_t uiUnknownD0;   // meaning unknown
            uint64_t uiUnknownD8;   // meaning unknown
            uint64_t uiUnknownE0;   // meaning unknown
            uint64_t uiUnknownE8;   // meaning unknown
            uint64_t uiUnknownF0;   // meaning unknown
            uint64_t uiUnknownF8;   // meaning unknown
            uint64_t uiUnknown100;   // meaning unknown
            uint64_t uiUnknown108;   // meaning unknown
            void* pTask;            // BSTSmartPointer<BSResource::CacheDrive::Task> in AddOp
            unsigned int uiUnknown118;     // meaning unknown
            unsigned int uiLastDir;        // name is a guess
            unsigned int uiLastValue;      // name is a guess
            unsigned int uiUnknown124;     // meaning unknown
            unsigned int uiUnknown128;     // meaning unknown
            bool bLastDirFound;            // name is a guess
        };

        // src: PC_PDB_2019 0x140d0fe70
        BSEventNotifyControl Manager::ProcessEvent(const BSResource::NameFoundEvent& arEvent,
                                                   BSTEventSource<BSResource::NameFoundEvent>*)
        {
            unsigned int uiDir = arEvent.rID.uiDir;
            if (uiDir != uiLastDir)
            {
                uiLastDir = uiDir;
                bLastDirFound = kDirMap.GetAt(uiDir, uiLastValue);
            }
            if (bLastDirFound)
            {
                char path[MAX_PATH];
                const char* pSrc = arEvent.pNameText;
                char* pDst = path;
                bool bMore = true;
                do
                {
                    int c = *pSrc++;
                    if (c != 0 && (c == '/' || c == '\\'))
                        *pDst = (char)BSResource::QPathSeparator();
                    else if (c != 0 && c >= 'a' && c <= 'z')
                        *pDst = (char)toupper(c);
                    else
                    {
                        if (c == 0)
                            bMore = false;
                        *pDst = (char)c;
                    }
                    ++pDst;
                } while (bMore);
                AppResourceCaching_Manager_AddOp(this, path, arEvent.rLocation, uiLastValue);
            }
            return BSEVENT_CONTINUE;
        }
    }
}
}   // namespace ns_AppResourceCaching_Manager_ProcessEvent_AppResourceCaching_2

// @f4 0x140d0ffb0
namespace ns_AppResourceCaching_Manager_ProcessEvent_AppResourceCaching_3 {
namespace AppResourceCaching {
namespace {
class Manager {
public:
    virtual int ProcessEvent() const;
};

int Manager::ProcessEvent() const
{
    return 0;
}
}
}
}   // namespace ns_AppResourceCaching_Manager_ProcessEvent_AppResourceCaching_3

// @f4 0x140d0ffc0
namespace ns_BSTSingletonSDMOpStaticBuffer_AppResourceCaching_Manager_QBuffer {
extern char BSTSingletonSDMOpStaticBuffer_AppResourceCaching_Manager_QBuffer_cBuffer;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMOpStaticBuffer_AppResourceCaching_Manager_QBuffer() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMOpStaticBuffer_AppResourceCaching_Manager_QBuffer() const
{
    return &BSTSingletonSDMOpStaticBuffer_AppResourceCaching_Manager_QBuffer_cBuffer;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_AppResourceCaching_Manager_QBuffer

// @f4 0x140d0ffd0
namespace ns_BSTSingletonSDM_QInstance_AppResourceCaching {
extern void* BSTSingletonSDMBase_pinstanceS_271;

void* BSTSingletonSDM_QInstance_AppResourceCaching()
{
    return BSTSingletonSDMBase_pinstanceS_271;
}
}   // namespace ns_BSTSingletonSDM_QInstance_AppResourceCaching

// @f4 0x140d0ffe0
namespace ns_BSTSingletonSDMBase_QInstance_AppResourceCaching {
extern void* BSTSingletonSDMBase_pinstanceS_271;

void* BSTSingletonSDMBase_QInstance_AppResourceCaching()
{
    return BSTSingletonSDMBase_pinstanceS_271;
}
}   // namespace ns_BSTSingletonSDMBase_QInstance_AppResourceCaching

// @f4 0x140d0fff0
namespace ns_BSTSingletonSDMBase_QInstancePtr_AppResourceCaching {
extern char BSTSingletonSDMBase_pinstanceS_271;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMBase_QInstancePtr_AppResourceCaching() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMBase_QInstancePtr_AppResourceCaching() const
{
    return &BSTSingletonSDMBase_pinstanceS_271;
}
}   // namespace ns_BSTSingletonSDMBase_QInstancePtr_AppResourceCaching
