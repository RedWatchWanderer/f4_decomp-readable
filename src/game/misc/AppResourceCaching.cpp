// Functions of game/misc/AppResourceCaching in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <new>
#include "BSTArray.h"
#include <cstdint>
#include "BSTEventSink.h"
#include "BSSpinLock.h"

// @f4 0x140d0cbb0
namespace ns_AppResourceCaching_CacheESMOp_NotifyCached {
// Does nothing (an empty override or callback).
void AppResourceCaching_CacheESMOp_NotifyCached()
{
}
}   // namespace ns_AppResourceCaching_CacheESMOp_NotifyCached

// @f4 0x140d0cbc0
namespace ns_AppResourceCaching_InitSDM {
extern unsigned char BSTSingletonSDMOpStaticBuffer_AppResourceCaching_Manager_QBuffer_cBuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_271;
void* AppResourceCaching_Manager_ctor(void*);
void BSResource_Update();

void AppResourceCaching_InitSDM()
{
    BSResource_Update();
    if (BSTSingletonSDMBase_pinstanceS_271 == 0)
    {
        BSTSingletonSDMBase_pinstanceS_271 = AppResourceCaching_Manager_ctor(BSTSingletonSDMOpStaticBuffer_AppResourceCaching_Manager_QBuffer_cBuffer);
    }
}
}   // namespace ns_AppResourceCaching_InitSDM

// @f4 0x140d0cc00
namespace ns_AppResourceCaching_Enable {
struct Type;

struct Member8_Type
{
	char data[0x8];
};

struct Member10_Type
{
	char data[0x11d];
};

struct Type
{
	char pad00[0x8];
	Member8_Type k8;
	Member10_Type k10;
	unsigned char u12d;
};

extern Type* BSTSingletonSDMBase_pinstanceS_271;
extern unsigned __int64 BSTSingletonExplicit_pInstanceS_2;
void BSResource_RegisterNameFoundEventSink(Type*);
void BSResource_RegisterArchiveRegisteredEventSink(void*);
void BSTEventSource_TESDataHandlerPostBuildFileListEvent_RegisterSink(unsigned __int64, void*);
void BSResource_UnregisterNameFoundEventSink(Type*);
void BSResource_UnregisterArchiveRegisteredEventSink(void*);
void BSTEventSource_TESDataHandlerPostBuildFileListEvent_UnregisterSink(unsigned __int64, void*);

void AppResourceCaching_Enable(unsigned char auiArg0)
{
	Type* v0 = BSTSingletonSDMBase_pinstanceS_271;
	if ((unsigned char)auiArg0 != v0->u12d)
	{
	v0->u12d = (unsigned char)auiArg0;
	if ((unsigned char)auiArg0)
	{
	BSResource_RegisterNameFoundEventSink(v0);
	BSResource_RegisterArchiveRegisteredEventSink(&v0->k8);
	BSTEventSource_TESDataHandlerPostBuildFileListEvent_RegisterSink(BSTSingletonExplicit_pInstanceS_2, &v0->k10);
	return;
	}
	BSResource_UnregisterNameFoundEventSink(v0);
	BSResource_UnregisterArchiveRegisteredEventSink(&v0->k8);
	BSTEventSource_TESDataHandlerPostBuildFileListEvent_UnregisterSink(BSTSingletonExplicit_pInstanceS_2, &v0->k10);
	return;
	}
}
}   // namespace ns_AppResourceCaching_Enable

// @f4 0x140d0cc80
namespace ns_AppResourceCaching_RegisterFileList {
// src: reasoned name - comma-separated token splitter feeding a registry callback
extern void* BSTSingletonSDMBase_pinstanceS_271;
extern "C" void AppResourceCaching_Manager_RegisterName(void* registry, const char* token);

void AppResourceCaching_RegisterFileList(const char* input)
{
    char token[272];
    char* out = nullptr;
    int c = 0;
    const char* p = input;
    int state = 0;

    for (;;)
    {
        switch (state)
        {
        case 0:
            c = *p++;
            if (c == 0) return;
            if (c == '\t' || c == ' ') break;
            state = 1;
            out = token;
            break;
        case 1:
            if (c == 0) { *out = 0; AppResourceCaching_Manager_RegisterName(BSTSingletonSDMBase_pinstanceS_271, token); return; }
            if (c != ',')
            {
                *out++ = c;
                c = *p++;
                break;
            }
            *out = 0;
            AppResourceCaching_Manager_RegisterName(BSTSingletonSDMBase_pinstanceS_271, token);
            state = 0;
            break;
        }
        if (state == 2) return;
    }
}
}   // namespace ns_AppResourceCaching_RegisterFileList

// @f4 0x140d0cdc0
namespace ns_AppResourceCaching_Pause {
struct Handle;
void BSResource_GetCacheDrive(Handle** out);
void BSResource_CacheDrive_Pause(Handle* handle, uint32_t value);

// Fetches the current handle and resets it.
void AppResourceCaching_Pause()
{
    Handle* handle;
    BSResource_GetCacheDrive(&handle);
    BSResource_CacheDrive_Pause(handle, 0);
}
}   // namespace ns_AppResourceCaching_Pause

// @f4 0x140d0cdf0
namespace ns_AppResourceCaching_Resume {
void BSResource_GetCacheDrive(uint64_t*);
void BSResource_CacheDrive_Resume(uint64_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void AppResourceCaching_Resume()
{
    uint64_t out1;
    BSResource_GetCacheDrive(&out1);
    uint64_t value2 = out1;
    BSResource_CacheDrive_Resume(value2);
}
}   // namespace ns_AppResourceCaching_Resume

// @f4 0x140d0ce20
namespace ns_AppResourceCaching_Exit {
void BSResource_GetCacheDrive(uint64_t*);
void BSResource_CacheDrive_Exit(uint64_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void AppResourceCaching_Exit()
{
    uint64_t out1;
    BSResource_GetCacheDrive(&out1);
    uint64_t value2 = out1;
    BSResource_CacheDrive_Exit(value2);
}
}   // namespace ns_AppResourceCaching_Exit

// @f4 0x140d0ce50
namespace ns_AppResourceCaching_KillSDM {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* BSTSingletonSDMBase_pinstanceS_271;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void AppResourceCaching_KillSDM() {
    if (BSTSingletonSDMBase_pinstanceS_271) {
        BSTSingletonSDMBase_pinstanceS_271->Destroy(false);
        BSTSingletonSDMBase_pinstanceS_271 = nullptr;
    }
}
}   // namespace ns_AppResourceCaching_KillSDM

// @f4 0x140d0ce90
namespace ns_lambda_489a3598_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* apList, void* apObject, unsigned int auiValue);

bool lambda_489a3598_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(BSTSingletonSDMBase_pinstanceS_2 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_489a3598_operator_call

// @f4 0x140d0cf20
namespace ns_lambda_73578b3f_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_73578b3f_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_73578b3f_operator_call

// @f4 0x140d0cf40
namespace ns_lambda_73578b3f_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool lambda_73578b3f_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, apArg);
	return true;
}
}   // namespace ns_lambda_73578b3f_helper_func_cdecl

// @f4 0x140d0cf90
namespace ns_BSCRC32_CRC_BSResource_ID {
// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

struct Object;
void BSCRC32_GenerateCRC_u_int_void_u_int_u_int(Handle* handle, Object* object, int kind, uint32_t value);

// The kind-12 handle for the object and value.
uint32_t BSCRC32_CRC_BSResource_ID(Object* object, uint32_t value)
{
    Handle handle;
    BSCRC32_GenerateCRC_u_int_void_u_int_u_int(&handle, object, 12, value);
    return handle.value;
}
}   // namespace ns_BSCRC32_CRC_BSResource_ID

// @f4 0x140d0cfc0
namespace ns_BSCRC32_CRC_BSResource_ID_BSIntToType_12 {
// src: modding community (Buffout 4 PDB)
template <uint32_t N>
struct BSIntToType {
};

namespace BSResource {
// class key unknown (no RTTI)
class ID;
}

// CRC-32 checksums of objects.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, void*, uint, uint)  // src: modding community (Buffout 4 PDB)
    static void BSCRC32_GenerateCRC_u_int_void_u_int_u_int(uint32_t& result, void* data, uint32_t size, uint32_t seed);

    template <class T, uint32_t N>
    static uint32_t CRC(T& data, uint32_t seed, BSIntToType<N>);
};

// The checksum of the 12 bytes of data, continuing from seed.  src: modding community (Buffout 4 PDB)
template <>
uint32_t BSCRC32::CRC<BSResource::ID, 12>(BSResource::ID& data, uint32_t seed, BSIntToType<12>)
{
    uint32_t result;
    BSCRC32_GenerateCRC_u_int_void_u_int_u_int(result, &data, 12, seed);
    return result;
}
}   // namespace ns_BSCRC32_CRC_BSResource_ID_BSIntToType_12

// @f4 0x140d0d050
namespace ns_BSTScatterTableKernel_GetAt_AppResourceCaching {
struct BSTScatterTableKernel_GetAt_AppResourceCaching_Data
{
    uint8_t  unk00[0xc];
    uint32_t value; // 0x0c
};

BSTScatterTableKernel_GetAt_AppResourceCaching_Data* BSTScatterTableKernel_GetAt_AppResourceCaching_2(void* a, void* b, void* c, void* d);

// Reasoned: looks the data up; writes its value and returns whether it was found.
bool BSTScatterTableKernel_GetAt_AppResourceCaching(void* a, void* b, void* c, void* d, uint32_t* value)
{
    BSTScatterTableKernel_GetAt_AppResourceCaching_Data* data = BSTScatterTableKernel_GetAt_AppResourceCaching_2(a, b, c, d);
    bool found = data != NULL;
    if (found)
        *value = data->value;
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_AppResourceCaching

// @f4 0x140d0d080
namespace ns_BSTScatterTableKernel_GetAt_AppResourceCaching_2 {
namespace BSResource {
struct ID {
    unsigned file;
    unsigned extension;
    unsigned directory;
};
}

struct BSTSetKeyValuePolicy;
template <class Key> struct BSTScatterTableDefaultHashPolicy;
template <class Key, class Value, class Policy> struct BSTScatterTableEntry;
template <class Entry> struct BSTScatterTableHeapAllocator;

template <class Key, class Value, class Policy, class Hash, class Allocator, int BucketSize>
struct BSTScatterTableTraits;

template <class Traits>
class BSTScatterTableKernel;

template <class Key, class Value, class Policy, class Hash, class Allocator, int BucketSize>
class BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, Policy, Hash, Allocator, BucketSize> > {
    typedef BSTScatterTableEntry<Key, Value, Policy> Entry;

public:
    const Entry* GetAt(const Entry* entries, unsigned capacity, const Key& key) const;

    template <class Out>
    bool GetAt(const Entry* entries, unsigned capacity, const Key& key, Out& value) const;
};

template <>
struct BSTScatterTableEntry<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy> {
    BSResource::ID value;
};

typedef BSTScatterTableEntry<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy> ResourceEntry;
typedef BSTScatterTableTraits<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy,
    BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<ResourceEntry>, 8> ResourceTraits;

// src: PC_PDB_2019 0x140d0d080
template <>
template <>
bool BSTScatterTableKernel<ResourceTraits>::GetAt<BSResource::ID>(
    const ResourceEntry* entries, unsigned capacity, const BSResource::ID& key, BSResource::ID& value) const
{
    const ResourceEntry* entry = GetAt(entries, capacity, key);
    const bool found = entry != nullptr;
    if (found) {
        value.directory = entry->value.directory;
        const uint64_t file = (static_cast<uint64_t>(entry->value.extension) << 32) | entry->value.file;
        value.file = static_cast<unsigned>(file);
        value.extension = static_cast<unsigned>(file >> 32);
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_AppResourceCaching_2

// @f4 0x140d0d0d0
namespace ns_BSTScatterTableBase_KillTable_AppResourceCaching {
extern "C" void MemoryManager_UpdateInitState(void *pool, int *state);
extern "C" void MemoryManager_Deallocate(void *pool, void *block, unsigned int mode);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" unsigned char MemoryManager_Instance_cbuffer[8];

struct NodeStub
{
    unsigned int unk00;
    unsigned int field4;
    void *field8;
};

struct OwnerStub
{
    unsigned int unk00;
    unsigned int count;
    unsigned int field8;
    unsigned int fieldC;
    void *unk10;
    void *unk18;
    NodeStub *list;

    void BSTScatterTableBase_KillTable_AppResourceCaching(void (*callback)(NodeStub *, unsigned int *), unsigned char freeFlag);
};

// src: reasoned name - runs a callback over each list node, optionally frees the block, and resets the counts.
void OwnerStub::BSTScatterTableBase_KillTable_AppResourceCaching(void (*callback)(NodeStub *, unsigned int *), unsigned char freeFlag)
{
    NodeStub *node = this->list;

    if (node != 0) {
        unsigned int count = this->count;
        while (count != 0) {
            --count;
            if (node->field8 != 0) {
                callback(node, &node->field4);
                node->field8 = 0;
            }
            ++node;
        }

        if (freeFlag) {
            void *block = this->list;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            this->count = 0;
            this->list = 0;
        }
    } else {
        this->count = 0;
    }

    unsigned int c = this->count;
    this->field8 = c;
    this->fieldC = c;
}
}   // namespace ns_BSTScatterTableBase_KillTable_AppResourceCaching

// @f4 0x140d0d190
namespace ns_BSTScatterTableBase_KillTable_void_BSResource_ID_BSResource_ID_bool {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

// A 0x18-byte entry holding a pointer cleared during reset.  src: reasoned name
struct Entry {
    uint64_t unk00;  // +0x00
    uint64_t unk08;  // +0x08
    void* ptr10;     // +0x10
};

// A container of Entry items with a heap-backed buffer.  src: reasoned name
struct EntryContainer {
    uint32_t unk00;   // +0x00
    uint32_t count;   // +0x04
    uint32_t unk08;   // +0x08
    uint32_t unk0c;   // +0x0c
    uint64_t unk10;   // +0x10
    uint64_t unk18;   // +0x18
    Entry* entries;   // +0x20
};

// Clears entries, optionally freeing the backing buffer.  src: reasoned name
void BSTScatterTableBase_KillTable_void_BSResource_ID_BSResource_ID_bool(EntryContainer* container, void (*callback)(Entry*, Entry*), bool deallocate)
{
    Entry* entry = container->entries;
    if (entry != 0) {
        uint32_t count = container->count;
        if (count != 0) {
            do {
                --count;
                if (entry->ptr10 != 0) {
                    callback(entry, entry);
                    entry->ptr10 = 0;
                }
                ++entry;
            } while (count != 0);
        }

        if (deallocate) {
            Entry* buffer = container->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(buffer, false);
            container->count = 0;
            container->entries = 0;
        }
    } else {
        container->count = 0;
    }

    uint32_t count = container->count;
    container->unk08 = count;
    container->unk0c = count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_void_BSResource_ID_BSResource_ID_bool

// @f4 0x140d0d250
namespace ns_BSTScatterTableBase_KillTable_void_BSResource_ID_u_int_bool {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void BSTScatterTableBase_KillTable_void_BSResource_ID_u_int_bool(uint8_t* self, void (*fn)(void*, void*), bool freeTable) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 16) != nullptr) {
                fn(table, table + 12);
                *reinterpret_cast<void**>(table + 16) = nullptr;
            }
            table += 24;
        }
        if (freeTable) {
            HeapFree(*reinterpret_cast<void**>(self + 0x20));
            *reinterpret_cast<uint32_t*>(self + 4) = 0;
            *reinterpret_cast<void**>(self + 0x20) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(self + 4) = 0;
    }
    uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
    *reinterpret_cast<uint32_t*>(self + 8) = cap;
    *reinterpret_cast<uint32_t*>(self + 0xc) = cap;
}
}   // namespace ns_BSTScatterTableBase_KillTable_void_BSResource_ID_u_int_bool

// @f4 0x140d0d630
namespace ns_BSTScatterTableKernel_SetAt_AppResourceCaching_3 {
struct ScatterKey {
    uint32_t file;
    uint32_t ext;
    uint32_t dir;
    __forceinline ScatterKey(const ScatterKey& o) : file(o.file), ext(o.ext), dir(o.dir) {}
};
typedef ScatterKey ScatterVal;
struct ScatterEntry {
    ScatterKey key;
    uint32_t pad0c;
    ScatterEntry* next;
    __forceinline ScatterEntry(const ScatterKey& k, ScatterEntry* n) : key(k), next(n) {}
};

extern "C" {
ScatterEntry* __fastcall BSTScatterTableKernel_GetNewEntry_AppResourceCaching_3(void* table, ScatterEntry* entries);
void __fastcall BSCRC32_GenerateCRC_u_int_void_u_int_u_int(uint32_t* outHash, const void* buf, uint32_t len, uint32_t seed);
}

struct ScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    ScatterEntry* sentinel;

    // src: PC_PDB_2019 0x140d0d630
    bool SetAt(ScatterEntry* entries, uint32_t hash, const ScatterKey& key, const ScatterVal& val, void* functor);
};

bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, const ScatterKey& key, const ScatterVal& val, void* functor) {
    (void)functor;
    (void)val;
    bool result = false;
    if (entries) {
        ScatterEntry* slot = &entries[(capacity - 1) & hash];
        if (!slot->next) {
            new (slot) ScatterEntry(key, sentinel);
            --freeCount;
            result = true;
        } else {
            uint64_t k01 = (static_cast<uint64_t>(key.ext) << 32) | key.file;
            uint32_t k2 = key.dir;
            ScatterEntry* cur = slot;
            bool found = false;
            do {
                if ((static_cast<uint8_t>(((static_cast<uint64_t>(cur->key.ext) << 32) | cur->key.file) == k01) & static_cast<uint8_t>(cur->key.dir == k2))) {
                    found = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (found) {
                result = true;
            } else {
                ScatterEntry* spare = BSTScatterTableKernel_GetNewEntry_AppResourceCaching_3(this, entries);
                if (spare) {
                    uint32_t homeHash;
                    BSCRC32_GenerateCRC_u_int_void_u_int_u_int(&homeHash, &slot->key, 12, 0);
                    ScatterEntry* home = &entries[(capacity - 1) & homeHash];
                    if (slot == home) {
                        new (spare) ScatterEntry(key, slot->next);
                        slot->next = spare;
                    } else {
                        ScatterEntry* prev = home;
                        while (prev->next != slot) {
                            prev = prev->next;
                        }
                        memcpy_s(spare, sizeof(ScatterEntry), slot, sizeof(ScatterEntry));
                        prev->next = spare;
                        new (slot) ScatterEntry(key, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_AppResourceCaching_3

// @f4 0x140d0d7b0
namespace ns_BSTScatterTableBase_SetAtImpl_AppResourceCaching {
struct Object
{
    char pad[0x20];
    void* table;    // 0x20
};

bool BSTScatterTableKernel_SetAt_AppResourceCaching(Object* self, void* table, uint32_t key, const uint32_t* keyPtr, void* a, void* b) throw();
void BSTScatterTableBase_Rehash_AppResourceCaching(Object* self) throw();

void BSTScatterTableBase_SetAtImpl_AppResourceCaching(Object* self, const uint32_t* keyPtr, void* a, void* b)
{
    uint32_t key = *keyPtr;
    while (!BSTScatterTableKernel_SetAt_AppResourceCaching(self, self->table, key, keyPtr, a, b)) {
        BSTScatterTableBase_Rehash_AppResourceCaching(self);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_AppResourceCaching

// @f4 0x140d0d840
namespace ns_BSTScatterTableBase_SetAtImpl_AppResourceCaching_2 {
struct Table
{
    uint8_t pad[0x20];
    void* data;
};

bool BSTScatterTableKernel_SetAt_AppResourceCaching_2(Table* table, void* data, uint32_t hash, uint32_t* key, void* a, void* b);
void BSTScatterTableBase_Rehash_AppResourceCaching_2(Table* table);

bool BSTScatterTableBase_SetAtImpl_AppResourceCaching_2(Table* table, uint32_t* key, void* a, void* b)
{
    uint32_t hash = *key;
    bool inserted = BSTScatterTableKernel_SetAt_AppResourceCaching_2(table, table->data, hash, key, a, b);
    while (!inserted)
    {
        BSTScatterTableBase_Rehash_AppResourceCaching_2(table);
        inserted = BSTScatterTableKernel_SetAt_AppResourceCaching_2(table, table->data, hash, key, a, b);
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_AppResourceCaching_2

// @f4 0x140d0d8d0
namespace ns_BSTScatterTableBase_SetAtImpl_AppResourceCaching_3 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

unsigned char BSTScatterTableKernel_SetAt_AppResourceCaching_3(void*, void*, int, void*, void*, void*);
void BSTScatterTableBase_Rehash_AppResourceCaching_3(void*);
void BSCRC32_GenerateCRC_u_int_void_u_int_u_int(void*, void*, int, int);

void BSTScatterTableBase_SetAtImpl_AppResourceCaching_3(Object* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    int tmp;
    BSCRC32_GenerateCRC_u_int_void_u_int_u_int(&tmp, apArg2, 0 + 0xc, 0);
    int value = tmp;
    if ((BSTScatterTableKernel_SetAt_AppResourceCaching_3(apArg1, apArg1->m20, tmp, apArg2, apArg3, apArg4)) == 0)
    {
        do
        {
            BSTScatterTableBase_Rehash_AppResourceCaching_3(apArg1);
        } while ((BSTScatterTableKernel_SetAt_AppResourceCaching_3(apArg1, apArg1->m20, value, apArg2, apArg3, apArg4)) == 0);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_AppResourceCaching_3

// @f4 0x140d0d960
namespace ns_BSResource_TraverseNameTextList_lambda_37352df0 {
// The function's original name is not established, so the placeholder is retained.
// Splits a comma-delimited string into tokens: spaces and tabs before a token are
// skipped, and each completed token is handed to the token consumer.

extern void* BSTSingletonSDMBase_pinstanceS_271;
void AppResourceCaching_Manager_RegisterName(void* context, const char* token);

void BSResource_TraverseNameTextList_lambda_37352df0(const char* text)
{
    char token[0x110];
    char* out = 0;
    const char* in = text;
    int ch = 0;
    int state = 0;

    for (;;) {
        switch (state) {
        case 0:
            ch = *in++;
            if (ch == 0)
                return;
            if (ch == '\t' || ch == ' ')
                continue;
            state = 1;
            out = token;
            break;
        case 1:
            if (ch == 0) {
                *out = 0;
                AppResourceCaching_Manager_RegisterName(BSTSingletonSDMBase_pinstanceS_271, token);
                return;
            }
            if (ch != ',') {
                *out++ = ch;
                ch = *in++;
                break;
            }
            *out = 0;
            AppResourceCaching_Manager_RegisterName(BSTSingletonSDMBase_pinstanceS_271, token);
            state = 0;
            continue;
        case 2:
            break;
        }
        if (state == 2)
            return;
    }
}
}   // namespace ns_BSResource_TraverseNameTextList_lambda_37352df0

// @f4 0x140d0da10
namespace ns_BSTArray_ctor_AppResourceCaching {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor_AppResourceCaching(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x48);
    return apArg1;
}
}   // namespace ns_BSTArray_ctor_AppResourceCaching

// @f4 0x140d0dd70
namespace ns_BSTSmallArray_BSTTuple_BSFixedString_BSResource_LooseFileLocation_4_ctor {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_BSTTuple_BSFixedString_BSResource_LooseFileLocation_4_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x48);
    return apArg1;
}
}   // namespace ns_BSTSmallArray_BSTTuple_BSFixedString_BSResource_LooseFileLocation_4_ctor

// @f4 0x140d0de40
namespace ns_AppResourceCaching_CacheESMOp_ctor {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void BSResource_CacheDrive_Op_ctor(ConstructedObject* object);

extern const char AppResourceCaching_CacheESMOp_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* AppResourceCaching_CacheESMOp_ctor(ConstructedObject* object)
{
    BSResource_CacheDrive_Op_ctor(object);
    object->vtable = &AppResourceCaching_CacheESMOp_vftable;
    return object;
}
}   // namespace ns_AppResourceCaching_CacheESMOp_ctor

// @f4 0x140d0de70
namespace ns_AppResourceCaching_Manager_ctor {
extern const void *BSTEventSink_BSResource_NameFoundEvent_vftable[], *BSTEventSink_BSResource_ArchiveRegisteredEvent_vftable[], *BSTEventSink_TESDataHandlerPostBuildFileListEvent_vftable[];
extern const void *AppResourceCaching_Manager_vftable[], *AppResourceCaching_Manager_vftable_2[], *AppResourceCaching_Manager_vftable_3[];
extern const unsigned BSTScatterTableKernel_deadbeef_230, BSTScatterTableKernel_deadbeef_231, BSTScatterTableKernel_deadbeef_232;
extern void *BSTSingletonSDMBase_pinstanceS_271;
extern void BSTArrayBase_ctor(BSTArrayBase *self);
namespace BSResource {
    class CacheDrive { public: class Task; };
    struct FileID {
        unsigned uiFile, uiExt;
        void Clear() { uiFile = 0; uiExt = 0; }
    };
    struct ID : FileID {
        unsigned uiDir;
        void Clear() { FileID::Clear(); uiDir = 0; }
    };
    struct NameFoundEvent;
    struct ArchiveRegisteredEvent;
}
struct TESDataHandlerPostBuildFileListEvent;

template<class Event> struct BSTEventSink {
    const void **vtable;
    explicit BSTEventSink(const void **table) : vtable(table) {}
};
template<class T> class BSTSingletonSDM {
protected:
    BSTSingletonSDM() { BSTSingletonSDMBase_pinstanceS_271 = static_cast<T *>(this); }
};
template<class T> struct BSTSmartPointer {
    T *pPtr;
    void Initialize() { pPtr = 0; }
};
struct CacheScatterTable {
    unsigned char policies[12];
    unsigned uiSize, uiFree, uiLastFree;
    const unsigned *pTerminator;
    void *allocatorState;
    void *pEntries;
    void Initialize(const unsigned &terminator) {
        uiSize = 0;
        uiFree = 0;
        uiLastFree = 0;
        pEntries = 0;
        pTerminator = &terminator;
    }
};

namespace AppResourceCaching {
namespace {
class Manager : public BSTEventSink<BSResource::NameFoundEvent>,
                public BSTEventSink<BSResource::ArchiveRegisteredEvent>,
                public BSTEventSink<TESDataHandlerPostBuildFileListEvent>,
                public BSTSingletonSDM<Manager> {
    char cacheState[7];
    CacheScatterTable names, operations, archives;
    unsigned smallArrayCapacity;
    char inlineStorage[68];
    BSTArrayBase count;
    char arrayAlignment[4];
    BSResource::ID resourceID;
    BSTSmartPointer<BSResource::CacheDrive::Task> activeTask;
    BSResource::FileID lastFile;
    unsigned priority;
    unsigned queued, completed;
    bool hasName, enabled, flushing;
public:
    Manager();
};

// src: PC_PDB_2019 0x140d0de70
Manager::Manager()
    : BSTEventSink<BSResource::NameFoundEvent>(BSTEventSink_BSResource_NameFoundEvent_vftable),
      BSTEventSink<BSResource::ArchiveRegisteredEvent>(BSTEventSink_BSResource_ArchiveRegisteredEvent_vftable),
      BSTEventSink<TESDataHandlerPostBuildFileListEvent>(BSTEventSink_TESDataHandlerPostBuildFileListEvent_vftable) {
    BSTEventSink<BSResource::NameFoundEvent>::vtable = AppResourceCaching_Manager_vftable;
    BSTEventSink<BSResource::ArchiveRegisteredEvent>::vtable = AppResourceCaching_Manager_vftable_2;
    BSTEventSink<TESDataHandlerPostBuildFileListEvent>::vtable = AppResourceCaching_Manager_vftable_3;
    names.Initialize(BSTScatterTableKernel_deadbeef_230);
    operations.Initialize(BSTScatterTableKernel_deadbeef_231);
    archives.Initialize(BSTScatterTableKernel_deadbeef_232);
    smallArrayCapacity = 0x80000000;
    BSTArrayBase_ctor(&count);
    resourceID.Clear();
    activeTask.Initialize();
    lastFile.Clear();
    priority = ~0u;
    queued = 0;
    completed = 0;
    hasName = false;
    enabled = false;
    flushing = false;
}
}
}
}   // namespace ns_AppResourceCaching_Manager_ctor

// @f4 0x140d0dfa0
namespace ns_BSTArray_dtor_AppResourceCaching {
struct FixedString
{
    const char* entry;
};

struct NamedRecord
{
    FixedString name;
    uint64_t state;
};

struct NamedRecordArray;
void BSFixedString_dtor(FixedString* name);
void BSTSmallArrayHeapAllocatorCore_Deallocate(NamedRecordArray* storage);
void BSTArrayBase_dtor(uint32_t* count);

struct NamedRecordArray
{
    uint32_t capacityAndFlags;
    union
    {
        NamedRecord entries[4];
        NamedRecord* allocation;
    };
    uint32_t count;

    NamedRecord* Data()
    {
        return (capacityAndFlags >> 31) ? entries : allocation;
    }

    void BSTArray_dtor_AppResourceCaching();
};

void NamedRecordArray::BSTArray_dtor_AppResourceCaching()
{
    if (Data())
    {
        uint32_t size = count;
        NamedRecord* record = Data();
        if (size)
        {
            size_t remaining = size;
            do
            {
                BSFixedString_dtor(&record->name);
                ++record;
            } while (--remaining);
        }
        BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        count = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_dtor_AppResourceCaching

// @f4 0x140d0e0b0
namespace ns_BSTScatterTableBase_dtor_AppResourceCaching {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void BSTScatterTableKernel_NoOpFunctor_AppResourceCaching(void* key, void* val);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void BSTScatterTableBase_dtor_AppResourceCaching(uint8_t* self) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 8) != nullptr) {
                BSTScatterTableKernel_NoOpFunctor_AppResourceCaching(table, table + 4);
                *reinterpret_cast<void**>(table + 8) = nullptr;
            }
            table += 0x10;
        }
        HeapFree(*reinterpret_cast<void**>(self + 0x20));
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
        return;
    }
    *reinterpret_cast<uint64_t*>(self + 4) = 0;
    *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_AppResourceCaching

// @f4 0x140d0e170
namespace ns_BSTScatterTableBase_dtor_AppResourceCaching_2 {
extern "C" {
void BSTScatterTableKernel_NoOpFunctor_BSResource_ID_u_int(void* entry, void* val);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void BSTScatterTableBase_dtor_AppResourceCaching_2(uint8_t* self)
{
    uint8_t* entries = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (entries) {
        uint32_t count = *reinterpret_cast<uint32_t*>(self + 4);
        while (count) {
            --count;
            if (*reinterpret_cast<void**>(entries + 16)) {
                BSTScatterTableKernel_NoOpFunctor_BSResource_ID_u_int(entries, entries + 12);
                *reinterpret_cast<void**>(entries + 16) = nullptr;
            }
            entries += 24;
        }
        void* buf = *reinterpret_cast<void**>(self + 0x20);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, buf, 0);
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    } else {
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_AppResourceCaching_2

// @f4 0x140d0e230
namespace ns_BSTScatterTableBase_dtor_AppResourceCaching_3 {
// One chained hash-table slot.
struct HashEntry
{
    void* key;        // 00
    uint64_t unk08;   // 08
    HashEntry* next;  // 10
};

// The table: bucket array at 0x20.
struct HashTable
{
    int unk00;
    uint32_t count;    // 04
    uint32_t limit;    // 08
    uint32_t unk0C;    // 0C
    void* end;         // 10
    int unk18;
    int unk1C;
    HashEntry* buckets;  // 20
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSTScatterTableKernel_NoOpFunctor_BSResource_ID_BSResource_ID(HashEntry* entry, HashEntry* value);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Releases every node of the table and frees its bucket array.
void BSTScatterTableBase_dtor_AppResourceCaching_3(HashTable* table)
{
    HashEntry* entry = table->buckets;
    if (entry != 0)
    {
        uint32_t remaining = table->count;
        while (remaining != 0)
        {
            --remaining;
            if (entry->next != 0)
            {
                BSTScatterTableKernel_NoOpFunctor_BSResource_ID_BSResource_ID(entry, entry);
                entry->next = 0;
            }
            ++entry;
        }
        void* block = table->buckets;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
        table->count = 0;
        table->limit = 0;
        table->buckets = 0;
        table->unk0C = 0;
    }
    else
    {
        table->count = 0;
        table->limit = 0;
        table->unk0C = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_AppResourceCaching_3

// @f4 0x140d0e4e0
namespace ns_AppResourceCaching_Manager_dtor {
extern "C" void BSResource_UnregisterNameFoundEventSink(void* self);
extern "C" void BSResource_UnregisterArchiveRegisteredEventSink(void* self);
extern "C" void BSTEventSource_TESDataHandlerPostBuildFileListEvent_UnregisterSink(void* a, void* b);
extern "C" void BSTArray_dtor_AppResourceCaching(void* self);
extern "C" void BSTScatterTableBase_dtor_AppResourceCaching_3(void* self);
extern "C" void BSTScatterTableBase_dtor_AppResourceCaching_2(void* self);
extern "C" void BSTScatterTableBase_dtor_AppResourceCaching(void* self);
extern "C" void* BSTSingletonExplicit_pInstanceS_2;
extern "C" void* BSTSingletonSDMBase_pinstanceS_271;
extern "C" uint8_t AppResourceCaching_Manager_vftable[];
extern "C" uint8_t AppResourceCaching_Manager_vftable_2[];
extern "C" uint8_t AppResourceCaching_Manager_vftable_3[];
extern "C" uint8_t BSTEventSink_TESDataHandlerPostBuildFileListEvent_vftable[];
extern "C" uint8_t BSTEventSink_BSResource_ArchiveRegisteredEvent_vftable[];
extern "C" uint8_t BSTEventSink_BSResource_NameFoundEvent_vftable[];

struct Cls {
    void* vtbl00;
    void* vtbl08;
    void* vtbl10;
    uint8_t unk18[0x10];
    uint8_t unk28[0x30];
    uint8_t unk58[0x30];
    uint8_t unk88[0x28];
    uint8_t unk_b0[0x60];
    void* unk_110;
    uint8_t unk_118[0x15];
    uint8_t unk_12d;
};

struct RefCounted {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void AppResourceCaching_Manager_dtor(Cls* self)
{
    self->vtbl00 = AppResourceCaching_Manager_vftable;
    self->vtbl08 = AppResourceCaching_Manager_vftable_2;
    self->vtbl10 = AppResourceCaching_Manager_vftable_3;
    if (self->unk_12d != 0) {
        BSResource_UnregisterNameFoundEventSink(self);
        BSResource_UnregisterArchiveRegisteredEventSink(&self->vtbl08);
        BSTEventSource_TESDataHandlerPostBuildFileListEvent_UnregisterSink(BSTSingletonExplicit_pInstanceS_2, &self->vtbl10);
    }
    void* rc = self->unk_110;
    if (rc != nullptr) {
        RefCounted* r = reinterpret_cast<RefCounted*>(rc);
        if (_InterlockedDecrement(&r->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rc, 1);
        }
    }
    BSTArray_dtor_AppResourceCaching(&self->unk_b0);
    BSTScatterTableBase_dtor_AppResourceCaching_3(&self->unk88);
    BSTScatterTableBase_dtor_AppResourceCaching_2(&self->unk58);
    BSTScatterTableBase_dtor_AppResourceCaching(&self->unk28);
    BSTSingletonSDMBase_pinstanceS_271 = nullptr;
    self->vtbl10 = BSTEventSink_TESDataHandlerPostBuildFileListEvent_vftable;
    self->vtbl08 = BSTEventSink_BSResource_ArchiveRegisteredEvent_vftable;
    self->vtbl00 = BSTEventSink_BSResource_NameFoundEvent_vftable;
}
}   // namespace ns_AppResourceCaching_Manager_dtor

// @f4 0x140d0e5c0
namespace ns_BSResource_CacheDrive_Op_dtor {
class BSFixedString
{
public:
    ~BSFixedString() throw();
    const char* data;
};

struct RefObject
{
    virtual void Destroy(uint32_t flags) throw();
    char pad08[4];
    volatile long refs;     // 0x0c
};

struct SmartPtr
{
    ~SmartPtr() throw()
    {
        RefObject* s = ptr;
        if (s)
        {
            long old = s->refs;
            long expected, desired;
            do
            {
                expected = old;
                desired = expected - 0x1000;
                old = _InterlockedCompareExchange(&s->refs, desired, expected);
            } while (old != expected);
            if ((desired & 0xfffff000) == 0)
                s->Destroy(1);
        }
    }
    RefObject* ptr;
};

namespace BSResource
{

class ICacheDriveOp
{
public:
    virtual ~ICacheDriveOp() throw();
    uint64_t pad08;
};

namespace CacheDrive
{

class Op : public ICacheDriveOp
{
public:
    virtual ~Op() throw();

    uint64_t uiFileSize;                // 0x10
    BSFixedString Path;                 // 0x18
    SmartPtr spAsyncSource;   // 0x20
    SmartPtr spSource;        // 0x28
    void* pSourceLocation;              // 0x30
    void* pDestLocation;                // 0x38
    uint32_t uiPriority;                // 0x40
};

// src: PC_PDB_2019 0x140d0e5c0
Op::~Op() throw()
{
}

}
}
}   // namespace ns_BSResource_CacheDrive_Op_dtor

// @f4 0x140d0e660
namespace ns_BSTSmartPointer_operator_assign_BSResource_CacheDrive_Task {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* BSTSmartPointer_operator_assign_BSResource_CacheDrive_Task(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_operator_assign_BSResource_CacheDrive_Task(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSResource_CacheDrive_Task

// @f4 0x140d0e704
namespace ns_AppResourceCaching_Manager_vector_deleting_dtor {
namespace BSResource {
    struct NameFoundEvent;
    struct ArchiveRegisteredEvent;
}

namespace AppResourceCaching {
namespace {
    // src: PC_PDB_2019 0x140d0e704
    // src: RTTI, Manager's first two event sinks
    class Manager : public BSTEventSink<BSResource::NameFoundEvent>,
                    public BSTEventSink<BSResource::ArchiveRegisteredEvent>
    {
    public:
        virtual ~Manager();
    };

    // src: reasoned name for the resource caching singleton
    Manager manager;
}
}
}   // namespace ns_AppResourceCaching_Manager_vector_deleting_dtor

// @f4 0x140d0e710
namespace ns_AppResourceCaching_Manager_vector_deleting_dtor_2 {
struct PrimaryBase {
    virtual ~PrimaryBase();
    char pad[0x8];
};

struct SecondaryBase {
    virtual ~SecondaryBase();
};

namespace AppResourceCaching {
namespace {
class Manager : public PrimaryBase, public SecondaryBase {
public:
    // src: RTTI 0x140d0e710
    virtual ~Manager();
};
}
}

template <int>
void InstantiateVtable() {
    AppResourceCaching::Manager obj;
    (void)&obj;
}

template void InstantiateVtable<0>();
}   // namespace ns_AppResourceCaching_Manager_vector_deleting_dtor_2

// @f4 0x140d0e720
namespace ns_BSTEventSink_BSResource_ArchiveRegisteredEvent_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace BSResource {
    struct ArchiveRegisteredEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UArchiveRegisteredEvent@BSResource@@@@)
template <>
class BSTEventSink<BSResource::ArchiveRegisteredEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BSResource::ArchiveRegisteredEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BSResource::ArchiveRegisteredEvent>* object, unsigned int flags)
{
    object->BSTEventSink<BSResource::ArchiveRegisteredEvent>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_BSResource_ArchiveRegisteredEvent_scalar_deleting_dtor

// @f4 0x140d0e770
namespace ns_BSTEventSink_TESDataHandlerPostBuildFileListEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESDataHandlerPostBuildFileListEvent;

// src: RTTI (BSTEventSink<TESDataHandlerPostBuildFileListEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_TESDataHandlerPostBuildFileListEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<TESDataHandlerPostBuildFileListEvent>::BSTEventSink_TESDataHandlerPostBuildFileListEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_TESDataHandlerPostBuildFileListEvent_scalar_deleting_dtor

// @f4 0x140d0e7c0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_AppResourceCaching {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_AppResourceCaching(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_AppResourceCaching

// @f4 0x140d0e810
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_AppResourceCaching_2 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_AppResourceCaching_2(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_AppResourceCaching_2

// @f4 0x140d0e860
namespace ns_BSTTuple_BSFixedString_BSResource_LooseFileLocation_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTTuple_BSFixedString_BSResource_LooseFileLocation_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSFixedString_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTTuple_BSFixedString_BSResource_LooseFileLocation_scalar_deleting_dtor

// @f4 0x140d0e8c0
namespace ns_AppResourceCaching_CacheESMOp_scalar_deleting_dtor {
extern const void* const AppResourceCaching_CacheESMOp_vftable[];
void BSResource_CacheDrive_Op_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI AppResourceCachingCacheESMOp; REASONED destroys the object and conditionally releases its storage.
void* DeleteAppResourceCachingCacheESMOp(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = AppResourceCaching_CacheESMOp_vftable;
    BSResource_CacheDrive_Op_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_AppResourceCaching_CacheESMOp_scalar_deleting_dtor

// @f4 0x140d0e920
namespace ns_AppResourceCaching_Manager_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void AppResourceCaching_Manager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* AppResourceCaching_Manager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    AppResourceCaching_Manager_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_AppResourceCaching_Manager_scalar_deleting_dtor

// @f4 0x140d0e980
namespace ns_BSResource_CacheDrive_Op_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSResource_CacheDrive_Op_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSResource_CacheDrive_Op_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSResource_CacheDrive_Op_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSResource_CacheDrive_Op_scalar_deleting_dtor

// @f4 0x140d0ee80
namespace ns_BSTScatterTableHeapAllocator_Allocate_AppResourceCaching {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_AppResourceCaching(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_AppResourceCaching

// @f4 0x140d0eed0
namespace ns_BSTScatterTableHeapAllocator_Allocate_AppResourceCaching_2 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_AppResourceCaching_2(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_AppResourceCaching_2

// @f4 0x140d0ef20
namespace ns_BSTArray_Clear_AppResourceCaching {
extern "C" {
void BSFixedString_dtor(void* elem);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* arr);
}

struct _Elem_140d0ef20 {
    uint8_t raw[0x10];
    ~_Elem_140d0ef20() { BSFixedString_dtor(this); }
};

struct _SmallArr_140d0ef20 {
    uint32_t cap : 31;
    uint32_t local : 1;
    uint32_t pad04;
    union {
        void* heapPtr;
        uint8_t inlineBuf[0x40];
    };
    uint32_t size;

    _Elem_140d0ef20* Data() {
        return local ? (_Elem_140d0ef20*)inlineBuf : (_Elem_140d0ef20*)heapPtr;
    }

    static __forceinline void DestroyItems(_Elem_140d0ef20* p, uint32_t count) {
        for (size_t i = count; i > 0; --i) {
            p->~_Elem_140d0ef20();
            ++p;
        }
    }

    void ClearElements(bool freeMem);
};

// Destroys elements in inline-or-heap small array storage and optionally frees buffer.
// src: reasoned name
void _SmallArr_140d0ef20::ClearElements(bool freeMem) {
    if (Data()) {
        uint32_t n = size;
        _Elem_140d0ef20* p = Data();
        if (n) {
            DestroyItems(p, n);
        }
        if (freeMem) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_AppResourceCaching

// @f4 0x140d10000
namespace ns_BSTScatterTableDefaultKVStorage_BSResource_ID_unsigned_int_QKey {
struct UnkObject;

// Returns the object it was given (identity accessor).
UnkObject* BSTScatterTableDefaultKVStorage_BSResource_ID_unsigned_int_QKey(UnkObject* self)
{
    return self;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BSResource_ID_unsigned_int_QKey

// @f4 0x140d10010
namespace ns_BSTScatterTableEntry_QKey_AppResourceCaching {
struct UnkObject;

// Returns the object it was given (identity accessor).
UnkObject* BSTScatterTableEntry_QKey_AppResourceCaching(UnkObject* self)
{
    return self;
}
}   // namespace ns_BSTScatterTableEntry_QKey_AppResourceCaching

// @f4 0x140d10020
namespace ns_BSTScatterTableEntry_QKey_AppResourceCaching_2 {
struct UnkObject;

// Returns the object it was given (identity accessor).
UnkObject* BSTScatterTableEntry_QKey_AppResourceCaching_2(UnkObject* self)
{
    return self;
}
}   // namespace ns_BSTScatterTableEntry_QKey_AppResourceCaching_2

// @f4 0x140d10030
namespace ns_BSTSetKeyValuePolicy_BSResource_ID_BSResource_ID_QKey {
struct UnkObject;

// Returns the object it was given (identity accessor).
UnkObject* BSTSetKeyValuePolicy_BSResource_ID_BSResource_ID_QKey(UnkObject* self)
{
    return self;
}
}   // namespace ns_BSTSetKeyValuePolicy_BSResource_ID_BSResource_ID_QKey

// @f4 0x140d10040
namespace ns_BSTScatterTableKernel_QTerminatorAddr_AppResourceCaching {
extern char BSTScatterTableKernel_deadbeef_230;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_AppResourceCaching() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_AppResourceCaching() const
{
    return &BSTScatterTableKernel_deadbeef_230;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_AppResourceCaching

// @f4 0x140d10050
namespace ns_BSTScatterTableKernel_QTerminatorAddr_AppResourceCaching_2 {
extern char BSTScatterTableKernel_deadbeef_231;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_AppResourceCaching_2() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_AppResourceCaching_2() const
{
    return &BSTScatterTableKernel_deadbeef_231;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_AppResourceCaching_2

// @f4 0x140d10060
namespace ns_BSTScatterTableKernel_QTerminatorAddr_AppResourceCaching_3 {
extern char BSTScatterTableKernel_deadbeef_232;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_AppResourceCaching_3() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_AppResourceCaching_3() const
{
    return &BSTScatterTableKernel_deadbeef_232;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_AppResourceCaching_3

// @f4 0x140d10070
namespace ns_BSTScatterTableDefaultKVStorage_BSResource_ID_unsigned_int_QValue {
struct UnkObject {
    uint64_t unk00;
    uint32_t unk08;
    uint8_t unk0C;
};

void* BSTScatterTableDefaultKVStorage_BSResource_ID_unsigned_int_QValue(UnkObject* self) {
    return &self->unk0C;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BSResource_ID_unsigned_int_QValue

// @f4 0x140d10080
namespace ns_BSTScatterTableEntry_QValue_AppResourceCaching {
struct UnkObject {
    uint64_t unk00;
    uint32_t unk08;
    uint8_t unk0C;
};

void* BSTScatterTableEntry_QValue_AppResourceCaching(UnkObject* self) {
    return &self->unk0C;
}
}   // namespace ns_BSTScatterTableEntry_QValue_AppResourceCaching

// @f4 0x140d10090
namespace ns_BSTScatterTableEntry_QValue_AppResourceCaching_2 {
struct UnkObject;

// Returns the object it was given (identity accessor).
UnkObject* BSTScatterTableEntry_QValue_AppResourceCaching_2(UnkObject* self)
{
    return self;
}
}   // namespace ns_BSTScatterTableEntry_QValue_AppResourceCaching_2

// @f4 0x140d100a0
namespace ns_BSTSetKeyValuePolicy_BSResource_ID_BSResource_ID_QValue {
struct UnkObject;

// Returns the object it was given (identity accessor).
UnkObject* BSTSetKeyValuePolicy_BSResource_ID_BSResource_ID_QValue(UnkObject* self)
{
    return self;
}
}   // namespace ns_BSTSetKeyValuePolicy_BSResource_ID_BSResource_ID_QValue

// @f4 0x140d100b0
namespace ns_AppResourceCaching_Manager_RegisterForEvents {
extern "C" void BSResource_RegisterNameFoundEventSink(void* self);
extern "C" void BSResource_RegisterArchiveRegisteredEventSink(void* self);
extern "C" void BSTEventSource_TESDataHandlerPostBuildFileListEvent_RegisterSink(void* self, void* arg);
extern "C" void* BSTSingletonExplicit_pInstanceS_2;

extern "C" void AppResourceCaching_Manager_RegisterForEvents(void* self)
{
    void* obj = self;
    BSResource_RegisterNameFoundEventSink(obj);
    void* arg = nullptr;
    void* p = (obj != nullptr) ? reinterpret_cast<void*>(reinterpret_cast<uint8_t*>(obj) + 8) : nullptr;
    BSResource_RegisterArchiveRegisteredEventSink(p);
    if (obj != nullptr) {
        arg = reinterpret_cast<uint8_t*>(obj) + 0x10;
    }
    BSTEventSource_TESDataHandlerPostBuildFileListEvent_RegisterSink(BSTSingletonExplicit_pInstanceS_2, arg);
}
}   // namespace ns_AppResourceCaching_Manager_RegisterForEvents

// @f4 0x140d10100
namespace ns_AppResourceCaching_Manager_RegisterName {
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
        ID(const char* apPath);
        bool operator==(const ID& aOther) const
        {
            return uiFile == aOther.uiFile && uiExt == aOther.uiExt && uiDir == aOther.uiDir;
        }

        unsigned int uiDir;
    };

    class Location;
    struct NameFoundEvent;
    struct ArchiveRegisteredEvent;

    const char* SkipPrefix(const char* apPath, const char* apPrefix);
    void GetLocationRoot(Location*& arpLocation, bool abCreate);
}

struct TESDataHandlerPostBuildFileListEvent;

// Empty singleton base (static-buffer policy), declared only for the layout.
template <class T>
struct BSTSingletonSDM
{
};

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key   key;
    Value value;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : public Storage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator,
          unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key                                       key_type;
    typedef Value                                     value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy                                hash_policy_type;
    typedef Allocator                                 allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    typedef typename Traits::key_type   key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
        void operator()(const value_type&) {}
    };

    static void ConstructEntry(entry_type* apEntry, entry_type* apNext, const key_type& aKey,
                               const value_type& aValue)
    {
        apEntry->key = aKey;
        apEntry->value = aValue;
        apEntry->pNext = apNext;
    }

    entry_type* GetNewEntry(entry_type* apTable)
    {
        entry_type* pNewEntry = 0;
        if (uiFree)
        {
            do
            {
                uiLastFree = (uiLastFree - 1) & (uiSize - 1);
                entry_type* pEntry = &apTable[uiLastFree];
                if (!pEntry->pNext)
                    pNewEntry = pEntry;
            } while (!pNewEntry);
            --uiFree;
        }
        return pNewEntry;
    }

    template <class PreviousValueFunctor>
    bool SetAt(entry_type* apTable, unsigned int auiHashValue, const key_type& aKey, const value_type& aValue,
               PreviousValueFunctor& arPreviousValueHandler)
    {
        if (apTable)
        {
            entry_type* pEntry = &apTable[auiHashValue & (uiSize - 1)];
            if (!pEntry->pNext)
            {
                ConstructEntry(pEntry, pTerminator, aKey, aValue);
                --uiFree;
                return true;
            }

            entry_type* pIter = pEntry;
            do
            {
                if (pIter->key == aKey)
                {
                    arPreviousValueHandler(pIter->value);
                    pIter->value = aValue;
                    return true;
                }
                pIter = pIter->pNext;
            } while (pIter != pTerminator);

            entry_type* pNewEntry = GetNewEntry(apTable);
            if (pNewEntry)
            {
                entry_type* pHome = &apTable[(*this)(pEntry->key) & (uiSize - 1)];
                if (pEntry == pHome)
                {
                    ConstructEntry(pNewEntry, pEntry->pNext, aKey, aValue);
                    pEntry->pNext = pNewEntry;
                }
                else
                {
                    entry_type* pPrev = pHome;
                    while (pPrev->pNext != pEntry)
                        pPrev = pPrev->pNext;
                    memcpy_s(pNewEntry, sizeof(entry_type), pEntry, sizeof(entry_type));
                    pPrev->pNext = pNewEntry;
                    ConstructEntry(pEntry, pTerminator, aKey, aValue);
                }
                return true;
            }
        }
        return false;
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type*  pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
protected:
    __forceinline bool SetAtImpl(const typename Traits::key_type& aKey, const typename Traits::value_type& aValue)
    {
        const unsigned int uiHash = (*this)(aKey);
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor kPrevious;
        while (!this->SetAt(pTable, uiHash, aKey, aValue, kPrevious))
            Rehash();
        return true;
    }

    typename Traits::entry_type* pTable;

private:
    void Rehash();
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
    typedef Key   key_type;
    typedef Value value_type;
    typedef Table table_type;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type
{
public:
    __forceinline bool SetAt(const typename Traits::key_type& aKey, const typename Traits::value_type& aValue)
    {
        return this->SetAtImpl(aKey, aValue);
    }
};

namespace AppResourceCaching
{
    namespace Internal
    {
        template <class Key>
        struct HPol
        {
            unsigned int operator()(const Key& aKey) const { return aKey; }
        };

        template <>
        struct HPol<BSResource::ID>
        {
            unsigned int operator()(const BSResource::ID& aKey) const { return aKey.uiFile; }
        };
    }

    // Scatter table of a key type with the AppResourceCaching hash policy (type name is a guess).
    template <class Key, class Value>
    struct ScatterTable
        : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
              Internal::HPol<Key>,
              BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
    {
    };

    template <class Key, class Value>
    class HashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, ScatterTable<Key, Value> > >
    {
    };

    namespace
    {
        // Bases from the Manager vtable symbols (one vtable per event sink) and its RTTI.
        class Manager : public BSTSingletonSDM<Manager>,
                        public BSTEventSink<BSResource::NameFoundEvent>,
                        public BSTEventSink<BSResource::ArchiveRegisteredEvent>,
                        public BSTEventSink<TESDataHandlerPostBuildFileListEvent>
        {
        public:
            void RegisterName(const char* apNameText);

        private:
            void AddESMOp(const char* apName, BSResource::Location& arLocation, unsigned int auiIndex);
            void AddOp(const char* apName, BSResource::Location& arLocation, unsigned int auiIndex);

        public:
            uint64_t uiUnknown18;   // meaning unknown
            HashMap<unsigned int, unsigned int> kDirMap;      // name is a guess
            HashMap<BSResource::ID, unsigned int> kFileMap;   // name is a guess
            HashMap<BSResource::ID, BSResource::ID> kFileSet; // name is a guess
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
            uint64_t uiUnknown100;  // meaning unknown
            uint64_t uiUnknown108;  // meaning unknown
            void* pTask;            // BSTSmartPointer<BSResource::CacheDrive::Task>
            unsigned int uiUnknown118;  // meaning unknown
            unsigned int uiLastDir;     // name is a guess
            unsigned int uiLastValue;   // name is a guess
            unsigned int uiNextIndex;   // name is a guess
            unsigned int uiUnknown128;  // meaning unknown
            bool bLastDirFound;         // name is a guess
            bool bEnabled;              // name is a guess
        };
    }
}

extern BSResource::ID FullDir_AppResourceCaching;   // FullDir
extern BSResource::ID ArchiveExt;
extern BSResource::ID ESMExt;

namespace AppResourceCaching
{
    namespace
    {
        // src: PC_PDB_2019 0x140d10100
        void Manager::RegisterName(const char* apNameText)
        {
            if (bEnabled && apNameText && *apNameText)
            {
                BSResource::ID id(BSResource::SkipPrefix(apNameText, "data\\"));
                if (id.uiFile == FullDir_AppResourceCaching.uiFile)
                {
                    // the key goes in as a value copy of the directory hash
                    kDirMap.SetAt(+id.uiDir, uiNextIndex);
                }
                else if (id.uiExt == ArchiveExt.uiExt)
                {
                    kFileMap.SetAt(id, uiNextIndex);
                }
                else
                {
                    BSResource::Location* ploc = 0;
                    BSResource::GetLocationRoot(ploc, false);
                    if (id.uiExt == ESMExt.uiExt)
                        AddESMOp(apNameText, *ploc, uiNextIndex);
                    else
                        AddOp(apNameText, *ploc, uiNextIndex);
                }
                ++uiNextIndex;
            }
        }
    }
}
}   // namespace ns_AppResourceCaching_Manager_RegisterName

// @f4 0x140d10390
namespace ns_BSTEventSource_TESDataHandlerPostBuildFileListEvent_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_TESDataHandlerPostBuildFileListEvent_RegisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_TESDataHandlerPostBuildFileListEvent_RegisterSink

// @f4 0x140d10540
namespace ns_BSTScatterTableBase_Rehash_AppResourceCaching {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);

struct Entry_BSTScatterTableBase_Rehash_AppResourceCaching
{
    unsigned int key;
    unsigned int pad04;
    Entry_BSTScatterTableBase_Rehash_AppResourceCaching* next;
};

struct Table_BSTScatterTableBase_Rehash_AppResourceCaching
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_AppResourceCaching* entries;
};

void BSTScatterTableKernel_SetAt_AppResourceCaching_4(Table_BSTScatterTableBase_Rehash_AppResourceCaching* table, Entry_BSTScatterTableBase_Rehash_AppResourceCaching* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_AppResourceCaching* source);

void BSTScatterTableBase_Rehash_AppResourceCaching(Table_BSTScatterTableBase_Rehash_AppResourceCaching* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_AppResourceCaching* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_AppResourceCaching* entries = (Entry_BSTScatterTableBase_Rehash_AppResourceCaching*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_AppResourceCaching), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_BSTScatterTableBase_Rehash_AppResourceCaching* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                BSTScatterTableKernel_SetAt_AppResourceCaching_4(table, table->entries, e->key, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_AppResourceCaching

// @f4 0x140d10640
namespace ns_BSTScatterTableBase_Rehash_AppResourceCaching_2 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);

struct Entry_BSTScatterTableBase_Rehash_AppResourceCaching_2
{
    unsigned int key;
    unsigned int pad04;
    void* value[1];
    Entry_BSTScatterTableBase_Rehash_AppResourceCaching_2* next;
};

struct Table_BSTScatterTableBase_Rehash_AppResourceCaching_2
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_AppResourceCaching_2* entries;
};

void BSTScatterTableKernel_SetAt_AppResourceCaching_5(Table_BSTScatterTableBase_Rehash_AppResourceCaching_2* table, Entry_BSTScatterTableBase_Rehash_AppResourceCaching_2* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_AppResourceCaching_2* source);

void BSTScatterTableBase_Rehash_AppResourceCaching_2(Table_BSTScatterTableBase_Rehash_AppResourceCaching_2* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_AppResourceCaching_2* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_AppResourceCaching_2* entries = (Entry_BSTScatterTableBase_Rehash_AppResourceCaching_2*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_AppResourceCaching_2), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_BSTScatterTableBase_Rehash_AppResourceCaching_2* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                BSTScatterTableKernel_SetAt_AppResourceCaching_5(table, table->entries, e->key, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_AppResourceCaching_2

// @f4 0x140d10740
namespace ns_BSTScatterTableBase_Rehash_AppResourceCaching_3 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_u_int_void_u_int_u_int(unsigned int* hash, const void* data, unsigned int size, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_AppResourceCaching_3
{
    unsigned int key[3];
    unsigned int padkey[1];
    Entry_BSTScatterTableBase_Rehash_AppResourceCaching_3* next;
};

struct Table_BSTScatterTableBase_Rehash_AppResourceCaching_3
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_AppResourceCaching_3* entries;
};

void BSTScatterTableKernel_SetAt_AppResourceCaching_6(Table_BSTScatterTableBase_Rehash_AppResourceCaching_3* table, Entry_BSTScatterTableBase_Rehash_AppResourceCaching_3* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_AppResourceCaching_3* source);

void BSTScatterTableBase_Rehash_AppResourceCaching_3(Table_BSTScatterTableBase_Rehash_AppResourceCaching_3* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_AppResourceCaching_3* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_AppResourceCaching_3* entries = (Entry_BSTScatterTableBase_Rehash_AppResourceCaching_3*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_AppResourceCaching_3), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_BSTScatterTableBase_Rehash_AppResourceCaching_3* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_u_int_void_u_int_u_int(&hash, e->key, sizeof(e->key), 0);
                BSTScatterTableKernel_SetAt_AppResourceCaching_6(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_AppResourceCaching_3

// @f4 0x140d10920
namespace ns_BSTScatterTableKernel_SetAt_AppResourceCaching_4 {
struct ScatterEntry {
    uint32_t key;
    uint8_t val[4];
    ScatterEntry* next;
};

struct ScatterTable;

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

// src: PC_PDB_2019 0x140d10920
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
            uint32_t existingHash = entry->key;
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
}   // namespace ns_BSTScatterTableKernel_SetAt_AppResourceCaching_4

// @f4 0x140d10aa0
namespace ns_BSTScatterTableKernel_SetAt_AppResourceCaching_5 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_AppResourceCaching_2(HashTable* table);

// Inserts an entry into a chained scatter table using the supplied hash.
bool BSTScatterTableKernel_SetAt_AppResourceCaching_5(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_AppResourceCaching_2(table);
            HashEntry* home = &entries[size_t(bucket->key) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_AppResourceCaching_5

// @f4 0x140d10bf0
namespace ns_BSTScatterTableKernel_SetAt_AppResourceCaching_6 {
struct ScatterEntry {
    uint8_t payload[0x10];
    ScatterEntry* next;
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_AppResourceCaching_3(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_void_u_int_u_int(uint32_t* outHash, const void* key, uint32_t keySize, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    // src: reasoned name (insert pre-packed scatter table entry without growing)
    bool InsertEntry(ScatterEntry* entries, uint32_t hash, const ScatterEntry* entry);
};

bool ScatterTable::InsertEntry(ScatterEntry* entries, uint32_t hash, const ScatterEntry* entry) {
    bool result = false;
    if (entries) {
        ScatterEntry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            ScatterEntry* freeSlot = BSTScatterTableKernel_GetNewEntry_AppResourceCaching_3(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC_u_int_void_u_int_u_int(&existingHash, bucket, 0xc, 0);
            ScatterEntry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(ScatterEntry), bucket, sizeof(ScatterEntry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_AppResourceCaching_6

// @f4 0x140d10d50
namespace ns_BSTScatterTableBase_SetAtImpl_u_int_u_int_AppResourceCaching {
uint64_t BSTScatterTableKernel_SetAt_AppResourceCaching(uint64_t, uint64_t, uint32_t, uint64_t, uint64_t, uint64_t);
void BSTScatterTableBase_Rehash_AppResourceCaching(uint64_t);

void BSTScatterTableBase_SetAtImpl_u_int_u_int_AppResourceCaching(int64_t argument1,uint32_t *argument2,uint64_t argument3)

{
  uint32_t value1;
  char value2;
  uint8_t auStackX_8 [8];

  value1 = *argument2;
  value2 = (char)(BSTScatterTableKernel_SetAt_AppResourceCaching((uint64_t)(argument1),(uint64_t)(*(uint64_t *)(argument1 + 0x20)),(uint32_t)(value1),(uint64_t)(argument2),(uint64_t)(argument3),(uint64_t)(auStackX_8)));
  while (value2 == '\0') {
    BSTScatterTableBase_Rehash_AppResourceCaching((uint64_t)(argument1));
    value2 = (char)(BSTScatterTableKernel_SetAt_AppResourceCaching((uint64_t)(argument1),(uint64_t)(*(uint64_t *)(argument1 + 0x20)),(uint32_t)(value1),(uint64_t)(argument2),(uint64_t)(argument3),(uint64_t)(auStackX_8)));
  }
  return;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_u_int_u_int_AppResourceCaching

// @f4 0x140d10de0
namespace ns_BSTScatterTableBase_SetAtImpl_BSResource_ID_u_int {
uint64_t BSTScatterTableKernel_SetAt_AppResourceCaching_2(uint64_t, uint64_t, uint32_t, uint64_t, uint64_t, uint64_t);
void BSTScatterTableBase_Rehash_AppResourceCaching_2(uint64_t);

void BSTScatterTableBase_SetAtImpl_BSResource_ID_u_int(int64_t argument1,uint32_t *argument2,uint64_t argument3)

{
  uint32_t value1;
  char value2;
  uint8_t auStackX_8 [8];

  value1 = *argument2;
  value2 = (char)(BSTScatterTableKernel_SetAt_AppResourceCaching_2((uint64_t)(argument1),(uint64_t)(*(uint64_t *)(argument1 + 0x20)),(uint32_t)(value1),(uint64_t)(argument2),(uint64_t)(argument3),(uint64_t)(auStackX_8)));
  while (value2 == '\0') {
    BSTScatterTableBase_Rehash_AppResourceCaching_2((uint64_t)(argument1));
    value2 = (char)(BSTScatterTableKernel_SetAt_AppResourceCaching_2((uint64_t)(argument1),(uint64_t)(*(uint64_t *)(argument1 + 0x20)),(uint32_t)(value1),(uint64_t)(argument2),(uint64_t)(argument3),(uint64_t)(auStackX_8)));
  }
  return;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSResource_ID_u_int

// @f4 0x140d10e70
namespace ns_BSTScatterTableBase_SetAtImpl_BSResource_ID_BSResource_ID {
// Object layout as used here: a pointer at +0x20 is passed on to the helper.
struct Owner {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    void* field_20;
};

extern void BSCRC32_GenerateCRC_u_int_void_u_int_u_int(uint32_t* result, void* key, uint32_t size, void* extra);
extern void BSTScatterTableBase_Rehash_AppResourceCaching_3(Owner* owner);
extern bool BSTScatterTableKernel_SetAt_AppResourceCaching_3(Owner* owner, void* link, uint32_t checksum, void* key, void* buffer, void* out);

// Retries the keyed lookup until it succeeds, resetting the owner between attempts.
bool BSTScatterTableBase_SetAtImpl_BSResource_ID_BSResource_ID(Owner* owner, void* key, void* buffer) {
    uint32_t checksum;
    BSCRC32_GenerateCRC_u_int_void_u_int_u_int(&checksum, key, 12, 0);
    uint32_t value = checksum;
    uint8_t result;
    bool done = BSTScatterTableKernel_SetAt_AppResourceCaching_3(owner, owner->field_20, value, key, buffer, &result);
    while (!done) {
        BSTScatterTableBase_Rehash_AppResourceCaching_3(owner);
        done = BSTScatterTableKernel_SetAt_AppResourceCaching_3(owner, owner->field_20, value, key, buffer, &result);
    }
    return done;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSResource_ID_BSResource_ID

// @f4 0x140d10f70
namespace ns_AppResourceCaching_Manager_UnregisterForEvents {
extern "C" void BSResource_UnregisterNameFoundEventSink(void* self);
extern "C" void BSResource_UnregisterArchiveRegisteredEventSink(void* self);
extern "C" void BSTEventSource_TESDataHandlerPostBuildFileListEvent_UnregisterSink(void* self, void* arg);
extern "C" void* BSTSingletonExplicit_pInstanceS_2;

extern "C" void AppResourceCaching_Manager_UnregisterForEvents(void* self)
{
    void* obj = self;
    BSResource_UnregisterNameFoundEventSink(obj);
    void* arg = nullptr;
    void* p = (obj != nullptr) ? reinterpret_cast<void*>(reinterpret_cast<uint8_t*>(obj) + 8) : nullptr;
    BSResource_UnregisterArchiveRegisteredEventSink(p);
    if (obj != nullptr) {
        arg = reinterpret_cast<uint8_t*>(obj) + 0x10;
    }
    BSTEventSource_TESDataHandlerPostBuildFileListEvent_UnregisterSink(BSTSingletonExplicit_pInstanceS_2, arg);
}
}   // namespace ns_AppResourceCaching_Manager_UnregisterForEvents

// @f4 0x140d10fc0
namespace ns_BSTEventSource_TESDataHandlerPostBuildFileListEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_TESDataHandler_2(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void BSTEventSource_TESDataHandlerPostBuildFileListEvent_UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_TESDataHandlerPostBuildFileListEvent_UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_TESDataHandler_2(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_TESDataHandlerPostBuildFileListEvent_UnregisterSink

// @f4 0x140d11160
namespace ns_AppResourceCaching_Manager_UpcasePath {
extern unsigned char imp_toupper[];
unsigned char BSResource_QPathSeparator(int);

inline void Help_1(__int64 v1007, unsigned int v1009)
{
    ;
    *(unsigned char*)((char*)(v1007)) = (unsigned char)((unsigned char)(v1009));
}

static inline void Help_2(unsigned char& v1015, unsigned int v1009)
{
    v1015 = (unsigned char)((unsigned char (*)(int))((__int64)((*(__int64*)imp_toupper))))((int)((int)(v1009)));
}

static __forceinline void Help_3(unsigned int& v1009, __int64& v1005)
{
    v1009 = (unsigned int)(*(signed char*)((char*)(v1005)));
}

__int64 AppResourceCaching_Manager_UpcasePath(__int64 a0, __int64 a1, __int64 a2)
{
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    unsigned char v1008;


    unsigned char v1015;
    unsigned char v1028;
    __int64 v1039;
    unsigned int v1010;
    v1006 = (__int64)((__int64)(a1));
    v1005 = (__int64)((__int64)(a2));
    v1007 = (__int64)((__int64)(a1));

    v1008 = (unsigned char)((unsigned char)1);
    unsigned int v1009;
    do {
        {
            unsigned int& v1009_in1 = v1009;
            __int64& v1005_in1 = v1005;
            v1009_in1 = (unsigned int)(*(signed char*)((char*)(v1005_in1)));
        }
        v1005 = (__int64)(v1005 + (__int64)1);
        if (v1009 != (unsigned int)0) {
            if (v1009 != (unsigned int)47) {
                if (v1009 != (unsigned int)92) {
                    v1010 = (unsigned int)(v1009 + (int)(-97));
                    if (v1010 > (unsigned int)25) goto L140d111b3;
                    Help_2(v1015, v1009);
                    *(unsigned char*)((char*)(v1007)) = (unsigned char)(v1015);
                    goto L140d111b5;
                }
            }
            v1028 = (unsigned char)BSResource_QPathSeparator((int)((int)(v1009)));
            *(unsigned char*)((char*)(v1007)) = (unsigned char)(v1028);
            goto L140d111b5;
        }
        v1008 = (unsigned char)((unsigned char)0);
        L140d111b3:Help_1(v1007, v1009);
        L140d111b5:;
        v1007 = (__int64)(v1007 + (__int64)1);
    } while (v1008 != (unsigned char)0);
    v1039 = (__int64)(v1006);
    return (__int64)(v1039);
}
}   // namespace ns_AppResourceCaching_Manager_UpcasePath

// @f4 0x142a9e0b0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AppResourceCaching {
void atexit_BSResource_StreamerTraits_MaxKeyValue_AppResourceCaching();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_AppResourceCaching()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_AppResourceCaching);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AppResourceCaching

// @f4 0x142a9e0c0
namespace ns_init_AppResourceCaching_ArchiveExt {
extern unsigned char ArchiveExt[];
void BSResource_ID_ctor_char(void*, const char*);

void init_AppResourceCaching_ArchiveExt()
{
    BSResource_ID_ctor_char(ArchiveExt, ".bsa");
}
}   // namespace ns_init_AppResourceCaching_ArchiveExt

// @f4 0x142a9e0e0
namespace ns_init_AppResourceCaching_ESMExt {
extern unsigned char ESMExt[];
void BSResource_ID_ctor_char(void*, const char*);

void init_AppResourceCaching_ESMExt()
{
    BSResource_ID_ctor_char(ESMExt, ".esm");
}
}   // namespace ns_init_AppResourceCaching_ESMExt

// @f4 0x142a9e100
namespace ns_init_AppResourceCaching_FullDir {
extern unsigned char FullDir_AppResourceCaching[];
void BSResource_ID_ctor_char(void*, const char*);

void init_AppResourceCaching_FullDir()
{
    BSResource_ID_ctor_char(FullDir_AppResourceCaching, "*");
}
}   // namespace ns_init_AppResourceCaching_FullDir

// @f4 0x142bd8c40
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AppResourceCaching {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_AppResourceCaching()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AppResourceCaching
