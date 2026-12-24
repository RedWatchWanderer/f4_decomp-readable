// Functions of shared/tesforms/objects/TESObjectMISC in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "TESForm.h"
#include "BSFixedString.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140345020
namespace ns_lambda_baf34b6d_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_baf34b6d_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_lambda_baf34b6d_ctor

// @f4 0x140345030
namespace ns_lambda_baf34b6d_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_baf34b6d_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(static_cast<char*>(BSTSingletonSDMBase_pinstanceS) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_baf34b6d_operator_call

// @f4 0x1403450b0
namespace ns_lambda_ad4efa00_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_ad4efa00_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_2) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_ad4efa00_operator_call

// @f4 0x140345140
namespace ns_lambda_7d4c0776_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(DispatchSink* sink, Record* record);

bool lambda_7d4c0776_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_lambda_7d4c0776_operator_call

// @f4 0x140345190
namespace ns_lambda_7d4c0776_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_7d4c0776_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_7d4c0776_helper_func_cdecl

// @f4 0x140345210
namespace ns_lambda_d29d5df3_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool lambda_d29d5df3_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_d29d5df3_operator_call

// @f4 0x140345230
namespace ns_lambda_d29d5df3_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_d29d5df3_helper_func_cdecl(void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_d29d5df3_helper_func_cdecl

// @f4 0x1403452c0
namespace ns_BSTScatterTableKernel_GetAt_TESObjectMISC {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_TESObjectMISC(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TESObjectMISC

// @f4 0x140345330
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_KillTable_void_u_int_BGSMod_Attachment_Mod_bool {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void BSTScatterTableBase_KillTable_void_u_int_BGSMod_Attachment_Mod_bool(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                destroy(entry, entry + 8);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_void_u_int_BGSMod_Attachment_Mod_bool
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1403453f0
namespace ns_BSTScatterTableKernel_SetAt_TESObjectMISC {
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry_TESObjectMISC(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_TESObjectMISC(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESObjectMISC(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_u_int_u_int_u_int(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESObjectMISC

// @f4 0x140345560
namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectMISC {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_TESObjectMISC(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_TESObjectMISC(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_TESObjectMISC(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_TESObjectMISC(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_TESObjectMISC(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectMISC

// @f4 0x1403456f0
namespace ns_ConcreteFormFactory_TESObjectMISC_35_ctor {
class TESForm;
class TESObjectMISC;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESObjectMISC, 35>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(35, this);
}
}   // namespace ns_ConcreteFormFactory_TESObjectMISC_35_ctor

// @f4 0x1403457a0
namespace ns_BSTScatterTableBase_dtor_TESObjectMISC {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_u_int_BGSMod_Attachment_Mod(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_TESObjectMISC(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_u_int_BGSMod_Attachment_Mod(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_TESObjectMISC

// @f4 0x140345890
namespace ns_ConcreteFormFactory_TESObjectMISC_35_dtor {
class TESForm;
class TESObjectMISC;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESObjectMISC, 35>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(35);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_TESObjectMISC_35_dtor

// @f4 0x140345924
namespace ns_TESObjectMISC_vector_deleting_dtor {
struct TESObjectMISCPrimaryBase {
    virtual ~TESObjectMISCPrimaryBase();
    char pad[0x60];
};

struct TESObjectMISCSecondaryBase {
    virtual ~TESObjectMISCSecondaryBase();
};

class TESObjectMISC : public TESObjectMISCPrimaryBase, public TESObjectMISCSecondaryBase {
public:
    // src: RTTI 0x140345924
    virtual ~TESObjectMISC();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<TESObjectMISC>();
}   // namespace ns_TESObjectMISC_vector_deleting_dtor

// @f4 0x140345930
namespace ns_TESObjectMISC_vector_deleting_dtor_2 {
// src: modding community, bound object components and their layout
namespace BGSMod {
namespace Template {
    class Item;
    class Items : public BaseFormComponent
    {
    public:
        Item* items;
        unsigned int size;
        unsigned int defaultIndex;
    };
}
}

class BGSPreviewTransform : public BaseFormComponent
{
public:
    TESForm* transform;
};

class BGSSoundTagSet;
class BGSSoundTagComponent : public BaseFormComponent
{
public:
    BGSSoundTagSet* tagSet;
};

class TESBoundObject : public TESForm
{
public:
    struct Bound
    {
        int16_t x, y, z;
    };

    Bound minimum;
    Bound maximum;
    BGSMod::Template::Items objectTemplate;
    BGSPreviewTransform previewTransform;
    BGSSoundTagComponent soundTag;
};

// src: RTTI, base classes preceding and including the model component
class TESFullName : public BaseFormComponent
{
public:
    BSFixedString fullName;
};

class BGSModelMaterialSwap : public BaseFormComponent
{};

// src: reasoned layout of the portion preceding the model base.
// Only the model component needs a secondary vtable here.
struct MiscObjectPrefix : TESBoundObject
{
    TESFullName name;
};

// src: RTTI TESObjectMISC
class TESObjectMISC : public MiscObjectPrefix, public BGSModelMaterialSwap
{
public:
    virtual ~TESObjectMISC();
};

// src: PC_PDB_2019 0x1403444d0
// The virtual destructor provides the model base's deleting destructor thunk.
TESObjectMISC::~TESObjectMISC()
{}
}   // namespace ns_TESObjectMISC_vector_deleting_dtor_2

// @f4 0x140345980
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESObjectMISC {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<uint, BGSMod::Attachment::Mod*>: one slot of the hash table.
struct UintBGSMod_Attachment_ModEntry {
    uint32_t key;
    void* value;
    UintBGSMod_Attachment_ModEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintBGSMod_Attachment_ModEntry* BSTScatterTableEntry_scalar_deleting_dtor_TESObjectMISC(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintBGSMod_Attachment_ModEntry* UintBGSMod_Attachment_ModEntry::BSTScatterTableEntry_scalar_deleting_dtor_TESObjectMISC(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESObjectMISC

// @f4 0x1403459d0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_TESObjectMISC_35_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESObjectMISC;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<TESObjectMISC, 35>* ConcreteFormFactory_TESObjectMISC_35_scalar_deleting_dtor(ConcreteFormFactory<TESObjectMISC, 35>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESObjectMISC, 35>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_TESObjectMISC_35_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140345a40
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_TESObjectMISC_35_7_1_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESObjectMISC;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<TESObjectMISC, 35>* ConcreteObjectFormFactory_TESObjectMISC_35_7_1_scalar_deleting_dtor(ConcreteFormFactory<TESObjectMISC, 35>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESObjectMISC, 35>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_TESObjectMISC_35_7_1_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140345ab0
namespace ns_TESObjectMISC_scalar_deleting_dtor {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void TESObjectMISC_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* TESObjectMISC_scalar_deleting_dtor(Obj* self, int flag)
{
    TESObjectMISC_dtor(self);
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_TESObjectMISC_scalar_deleting_dtor

// @f4 0x140345b10
namespace ns_BSTScatterTableHeapAllocator_Allocate_TESObjectMISC {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<uint, BGSMod::Attachment::Mod*>: one slot of the hash table.
struct UintBGSMod_Attachment_ModEntry {
    uint32_t key;
    void* value;
    UintBGSMod_Attachment_ModEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint, BGSMod::Attachment::Mod*>>
struct UintBGSMod_Attachment_ModEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_TESObjectMISC(uint32_t count);
};

// Allocates the entry block for count entries.
void* UintBGSMod_Attachment_ModEntryAllocator::BSTScatterTableHeapAllocator_Allocate_TESObjectMISC(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(UintBGSMod_Attachment_ModEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_TESObjectMISC

// @f4 0x140345b80
namespace ns_ConcreteFormFactory_TESObjectMISC_35_Create {
class MemoryManager;
class TESObjectMISC;
enum class ENUM_FORM_ID : int;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESObjectMISC* TESObjectMISC_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESObjectMISC, static_cast<ENUM_FORM_ID>(35)> {
public:
    virtual ~ConcreteFormFactory();
    virtual TESObjectMISC* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
TESObjectMISC* ConcreteFormFactory<TESObjectMISC, static_cast<ENUM_FORM_ID>(35)>::DoCreate()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t formSize = 0x168;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, formSize, 0, false);
    if (storage) {
        return TESObjectMISC_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_ConcreteFormFactory_TESObjectMISC_35_Create

// @f4 0x140345bd0
namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESObjectMISC {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_TESObjectMISC(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESObjectMISC

// @f4 0x140345c30
namespace ns_BSTScatterTableKernel_GetAt_TESObjectMISC_2 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_TESObjectMISC_2(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_TESObjectMISC_2(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TESObjectMISC_2

// @f4 0x140345c90
namespace ns_BSTScatterTableBase_GetAtImpl_u_int_BGSMod_Attachment_Mod {
// One 24-byte slot of the table's bucket array, also used as the node of a
// collision chain.
struct TableBucket
{
    uint32_t key;       // 0x00
    uint32_t unk04;     // 0x04
    uint64_t value;     // 0x08
    TableBucket* next;  // 0x10
};

struct HashTable
{
    uint32_t unk00;        // 0x00
    uint32_t mask;         // 0x04
    uint64_t unk08;        // 0x08
    TableBucket* end;      // 0x10
    uint64_t unk18;        // 0x18
    TableBucket* buckets;  // 0x20
};

// Hashes a key into the table's bucket index space.
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);

// Looks a key up in the hash table and reports its stored value.
bool BSTScatterTableBase_GetAtImpl_u_int_BGSMod_Attachment_Mod(HashTable* table, const uint32_t* key, uint64_t* out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *key, 0);

    TableBucket* found = nullptr;
    if (table->buckets != nullptr)
    {
        TableBucket* bucket = &table->buckets[hash & (table->mask - 1)];
        if (bucket != nullptr && bucket->next != nullptr)
        {
            do
            {
                if (bucket->key == *key)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
            } while (bucket != nullptr && bucket != table->end);
        }
    }

    bool any = found != nullptr;
    if (any)
        *out = found->value;
    return any;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_u_int_BGSMod_Attachment_Mod

// @f4 0x140345d20
namespace ns_ConcreteFormFactory_TESObjectMISC_35_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESObjectMISC factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESObjectMISCFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x23);
}
}   // namespace ns_ConcreteFormFactory_TESObjectMISC_35_GetFormID

// @f4 0x140345d30
namespace ns_ConcreteFormFactory_TESObjectMISC_35_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_TESObjectMISC_35_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_TESObjectMISC_35_GetFormName

// @f4 0x140345d40
namespace ns_BSTScatterTableKernel_GetNewEntry_TESObjectMISC {
// BSTScatterTableEntry<uint, BGSMod::Attachment::Mod*>: one slot of the hash table.
struct UintBGSMod_Attachment_ModEntry {
    uint32_t key;
    void* value;
    UintBGSMod_Attachment_ModEntry* next;
};

// BSTScatterTableKernel for keys uint and values BGSMod::Attachment::Mod*: the counts of a hash table.
struct UintBGSMod_Attachment_ModEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBGSMod_Attachment_ModEntry* BSTScatterTableKernel_GetNewEntry_TESObjectMISC(UintBGSMod_Attachment_ModEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBGSMod_Attachment_ModEntry* UintBGSMod_Attachment_ModEntryKernel::BSTScatterTableKernel_GetNewEntry_TESObjectMISC(UintBGSMod_Attachment_ModEntry* entries)
{
    UintBGSMod_Attachment_ModEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_TESObjectMISC

// @f4 0x140345da0
namespace ns_ConcreteObjectFormFactory_TESObjectMISC_35_7_1_GetObjectCategory {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESObjectMISC factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESObjectMISCFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x1);
}
}   // namespace ns_ConcreteObjectFormFactory_TESObjectMISC_35_7_1_GetObjectCategory

// @f4 0x140345db0
namespace ns_ConcreteObjectFormFactory_TESObjectMISC_35_7_1_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_TESObjectMISC_35_7_1_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_TESObjectMISC_35_7_1_GetObjectName

// @f4 0x140345dc0
namespace ns_ConcreteObjectFormFactory_TESObjectMISC_35_7_1_GetObjectType {
class TESObjectMISC;

template <class Form, unsigned FormType, unsigned ObjectType, unsigned ObjectCategory>
class ConcreteObjectFormFactory;

template <>
class ConcreteObjectFormFactory<TESObjectMISC, 35, 7, 1> {
public:
    virtual unsigned GetObjectType() const;
};

unsigned ConcreteObjectFormFactory<TESObjectMISC, 35, 7, 1>::GetObjectType() const
{
    return 7;
}
}   // namespace ns_ConcreteObjectFormFactory_TESObjectMISC_35_7_1_GetObjectType

// @f4 0x140345dd0
namespace ns_BSTScatterTableKernel_HashToEntry_TESObjectMISC {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_TESObjectMISC(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_TESObjectMISC

// @f4 0x140345df0
namespace ns_BSTScatterTableKernel_HashToEntry_TESObjectMISC_2 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_TESObjectMISC_2(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_TESObjectMISC_2

// @f4 0x140345e10
namespace ns_BSTScatterTableKernel_HashToIndex_TESObjectMISC {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_TESObjectMISC(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace ns_BSTScatterTableKernel_HashToIndex_TESObjectMISC

// @f4 0x140345e20
namespace ns_BSTScatterTableKernel_InitializeTable_TESObjectMISC {
struct ArrayObject
{
    int32_t unk0;
    int32_t count;
};

void BSTScatterTableKernel_InitializeTable_TESObjectMISC(ArrayObject* obj, void** data)
{
    if (!data)
        return;
    if (obj->count == 0)
        return;

    void** p = (void**)((uint8_t*)data + 0x10);
    int count = obj->count;
    while (count--)
    {
        *p = nullptr;
        p = (void**)((uint8_t*)p + 0x18);
    }
}
}   // namespace ns_BSTScatterTableKernel_InitializeTable_TESObjectMISC

// @f4 0x140345e40
namespace ns_BSTScatterTableKernel_NoOpFunctor_u_int_BGSMod_Attachment_Mod {
void BSTScatterTableKernel_NoOpFunctor_u_int_BGSMod_Attachment_Mod()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_u_int_BGSMod_Attachment_Mod

// @f4 0x140345e50
namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_BGSMod_Attachment_Mod_QKey {
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_unsigned_int_BGSMod_Attachment_Mod_QKey(void* self) { return self; }
}   // namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_BGSMod_Attachment_Mod_QKey

// @f4 0x140345e60
namespace ns_BSTScatterTableEntry_QKey_TESObjectMISC {
// Returns the object itself.
void* BSTScatterTableEntry_QKey_TESObjectMISC(void* self) { return self; }
}   // namespace ns_BSTScatterTableEntry_QKey_TESObjectMISC

// @f4 0x140345e70
namespace ns_BSTScatterTableKernel_QTerminatorAddr_TESObjectMISC {
// src: reasoned name

extern unsigned char BSTScatterTableKernel_deadbeef_80[];

void* BSTScatterTableKernel_QTerminatorAddr_TESObjectMISC()
{
    return BSTScatterTableKernel_deadbeef_80;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_TESObjectMISC

// @f4 0x140345e80
namespace ns_BSTScatterTableDefaultKVStorage_QValue_TESObjectMISC {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_TESObjectMISC(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_TESObjectMISC

// @f4 0x140345e90
namespace ns_BSTScatterTableEntry_QValue_TESObjectMISC {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_TESObjectMISC(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_TESObjectMISC

// @f4 0x140345ea0
namespace ns_BSTScatterTableBase_Rehash_TESObjectMISC {
struct MemoryManager;
extern "C" void  MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
extern "C" void  MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
extern "C" void  BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* outHash, uint32_t key, uint32_t seed);

extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" uint32_t      MemoryManager_Instance_uiinitFence;

struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// BSTScatterTable<uint32_t, 8-byte value> (24-byte entry)  // src: modding community
struct ScatterTableEntry {
    uint32_t           key;
    uint64_t           value;
    ScatterTableEntry* next;
};

struct BSTScatterTable;
extern "C" void BSTScatterTableKernel_SetAt_TESObjectMISC_2(
    BSTScatterTable*   table,
    ScatterTableEntry* entries,
    uint32_t           hash,
    ScatterTableEntry* sourceEntry);

struct BSTScatterTable {
    uint32_t                 tableFlags;
    uint32_t                 capacity;
    uint32_t                 freeCount;
    uint32_t                 lastFree;
    const ScatterTableEntry* sentinel;
    uint64_t                 allocatorTag;
    ScatterTableEntry*       entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_TESObjectMISC();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_TESObjectMISC() {
    uint32_t           oldCapacity = capacity;
    ScatterTableEntry* oldEntries  = entries;
    uint32_t           newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterTableEntry* newEntries = static_cast<ScatterTableEntry*>(MemoryManager_Allocate(
        MemoryManager::GetSingleton(),
        static_cast<size_t>(newCapacity) * sizeof(ScatterTableEntry),
        0,
        false));
    capacity  = newCapacity;
    freeCount = newCapacity;
    entries   = newEntries;
    lastFree  = newCapacity;

    if (newEntries) {
        ScatterTableEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterTableEntry* entry     = oldEntries;
        uint32_t           remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_TESObjectMISC_2(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_TESObjectMISC

// @f4 0x140345fc0
namespace ns_BSTScatterTableKernel_SetAt_TESObjectMISC_2 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_TESObjectMISC(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_TESObjectMISC_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESObjectMISC(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int_u_int(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESObjectMISC_2

// @f4 0x140346110
namespace ns_BSTScatterTableBase_SetAtImpl_u_int_BGSMod_Attachment_Mod {
// A hash map whose entry table sits at +0x20.
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESObjectMISC(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_TESObjectMISC(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_u_int_BGSMod_Attachment_Mod(HashMap* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_TESObjectMISC(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_TESObjectMISC(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_u_int_BGSMod_Attachment_Mod

// @f4 0x1429c63f0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESObjectMISC {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectMISC();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TESObjectMISC()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectMISC);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESObjectMISC

// @f4 0x1429c6400
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESObjectMISC_2 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectMISC_2();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TESObjectMISC_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectMISC_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESObjectMISC_2

// @f4 0x1429c6410
namespace ns_init_DefaultModMap {
void atexit_DefaultModMap();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_DefaultModMap()
{
    atexit_atonexit(atexit_DefaultModMap);
}
}   // namespace ns_init_DefaultModMap

// @f4 0x1429c6420
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TESObjectMISC {
extern unsigned char EmptyIdentifierSC_TESObjectMISC[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESObjectMISC()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_TESObjectMISC, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TESObjectMISC

// @f4 0x1429c6430
namespace ns_init_MISCregister {
extern unsigned char MISCregister[];
void RegisterComponentAccessFunction_ctor(void*, unsigned char, void (*)());
void GetComponentsMISC();

void init_MISCregister()
{
    RegisterComponentAccessFunction_ctor(MISCregister, 0x23, GetComponentsMISC);
}
}   // namespace ns_init_MISCregister

// @f4 0x1429c6450
namespace ns_init_sMiscItemFactory {
extern void* sMiscItemFactory;
extern void* ConcreteObjectFormFactory_TESObjectMISC_35_7_1_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sMiscItemFactory();
int atexit_atonexit(void (*apFunc)());

void init_sMiscItemFactory()
{
	IFormFactory_RegisterFormFactory(0x23, &sMiscItemFactory);
	sMiscItemFactory = ConcreteObjectFormFactory_TESObjectMISC_35_7_1_vftable;
	atexit_atonexit(atexit_sMiscItemFactory);
}
}   // namespace ns_init_sMiscItemFactory

// @f4 0x142b65550
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectMISC {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectMISC()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectMISC

// @f4 0x142b65560
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectMISC_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectMISC_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectMISC_2

// @f4 0x142b65570
namespace ns_atexit_DefaultModMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DefaultModMap_at_8;
void BSTScatterTableBase_dtor_TESObjectMISC(void *object);

void atexit_DefaultModMap() { BSTScatterTableBase_dtor_TESObjectMISC(&DefaultModMap_at_8); }
}   // namespace ns_atexit_DefaultModMap
