// Functions of game/interface/PipboyWorkshopData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include <string.h>
#include <intrin.h>

// @f4 0x140c47cf0
namespace ns_lambda_3917b636_operator_call_PipboyWorkshopData {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_operator_call_PipboyWorkshopData(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_3917b636_operator_call_PipboyWorkshopData

// @f4 0x140c47d40
namespace ns_lambda_4b841932_operator_call_PipboyWorkshopData {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_PipboyWorkshopData(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_PipboyWorkshopData

// @f4 0x140c47d90
namespace ns_PipboyWorkshopData_ctor {
// addr: 0x140c47d90
// src: RTTI, PC_PDB_2019 0x140c47d90 (PipboyWorkshopData constructor; member names from the class layout
// of the same build, the three tables are named by address)

class PipboyThrottleManager;
class PipboyValue;

extern void* PipboyWorkshopData_vftable[];   // table for the PipboyDataGroup part
extern void* PipboyWorkshopData_vftable_2[];   // table for the actor value event sink part
extern void* PipboyWorkshopData_vftable_3[];   // table for the workshop mode event sink part
extern char BSTScatterTableKernel_deadbeef_202[];
extern char BSTScatterTableKernel_deadbeef_203[];
extern char BSTScatterTableKernel_deadbeef_204[];

struct HashMap
{
    uint8_t pad00[0xc];
    uint32_t uiSize;        // 0C
    uint32_t uiFree;        // 10
    uint32_t uiGood;        // 14
    void* pEntrySentinel;   // 18
    uint8_t pad20[0x8];
    void* pEntries;         // 28

    void SetEmpty(void* apSentinel) throw()
    {
        uiSize = 0;
        uiFree = 0;
        uiGood = 0;
        pEntrySentinel = apSentinel;
        pEntries = 0;
    }
};

struct PipboyWorkshopData_140c47d90;

void PipboyDataGroup_ctor(PipboyWorkshopData_140c47d90* apThis, PipboyThrottleManager& arThrottleManager, PipboyValue& arValue);

struct PipboyWorkshopData_140c47d90
{
    void** vtblDataGroup;                      // 00
    uint8_t pad08[0x90];
    void** vtblActorValueSink;                 // 98
    void** vtblWorkshopModeSink;               // A0
    PipboyValue* rWorkshopArray;               // A8
    HashMap WorkshopMap;             // B0
    HashMap RatingUpdateFunctions;   // E0
    HashMap GetValueFunctions;       // 110

    PipboyWorkshopData_140c47d90* PipboyWorkshopData_ctor(PipboyThrottleManager& arThrottleManager, PipboyValue& arWorkshopArray);
};

PipboyWorkshopData_140c47d90* PipboyWorkshopData_140c47d90::PipboyWorkshopData_ctor(PipboyThrottleManager& arThrottleManager, PipboyValue& arWorkshopArray)
{
    PipboyDataGroup_ctor(this, arThrottleManager, arWorkshopArray);
    rWorkshopArray = &arWorkshopArray;
    vtblDataGroup = PipboyWorkshopData_vftable;
    vtblActorValueSink = PipboyWorkshopData_vftable_2;
    vtblWorkshopModeSink = PipboyWorkshopData_vftable_3;
    WorkshopMap.SetEmpty(BSTScatterTableKernel_deadbeef_202);
    RatingUpdateFunctions.SetEmpty(BSTScatterTableKernel_deadbeef_203);
    GetValueFunctions.SetEmpty(BSTScatterTableKernel_deadbeef_204);
    return this;
}
}   // namespace ns_PipboyWorkshopData_ctor

// @f4 0x140c48730
namespace ns_PipboyWorkshopData_DoClearData {
struct Entry
{
    void* key;                  // 0x00
    void* value;                // 0x08
    Entry* next;      // 0x10
};

void PipboyArray_Clear(void* object);
void BSTScatterTableKernel_NoOpFunctor_u_int_PipboyObject(Entry* entry, void** value);
void BSTScatterTableKernel_NoOpFunctor_BSFixedStringCS_u_int_TESObjectREFR(Entry* entry, void** value);
void BSTScatterTableKernel_NoOpFunctor_BSFixedStringCS_int_TESObjectREFR(Entry* entry, void** value);
void BSFixedStringCS_dtor(Entry* entry);     // key (BSFixedString) release

// BSTScatterTable layout: capacity 0x0C, free 0x10, good 0x14, sentinel 0x18, entries 0x28.
struct ScatterTable
{
    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;          // 0x0C
    uint32_t free;              // 0x10
    uint32_t good;              // 0x14
    void* sentinel;             // 0x18
    uint64_t pad20;
    Entry* entries;   // 0x28

    void ResetFree() { free = capacity; good = capacity; }
};

struct TableA : ScatterTable
{
    void Clear()
    {
        Entry* entry = entries;
        if (entry)
        {
            uint32_t remaining = capacity;
            while (remaining)
            {
                --remaining;
                if (entry->next)
                {
                    BSTScatterTableKernel_NoOpFunctor_u_int_PipboyObject(entry, &entry->value);
                    entry->next = 0;
                }
                ++entry;
            }
        }
        else
            capacity = 0;
        free = capacity;
        good = capacity;
    }
};

struct TableB : ScatterTable
{
    void Clear()
    {
        Entry* entry = entries;
        if (entry)
        {
            uint32_t remaining = capacity;
            while (remaining)
            {
                --remaining;
                if (entry->next)
                {
                    BSTScatterTableKernel_NoOpFunctor_BSFixedStringCS_u_int_TESObjectREFR(entry, &entry->value);
                    entry->next = 0;
                    BSFixedStringCS_dtor(entry);
                }
                ++entry;
            }
        }
        else
            capacity = 0;
        free = capacity;
        good = capacity;
    }
};

struct TableC : ScatterTable
{
    void Clear()
    {
        Entry* entry = entries;
        if (entry)
        {
            uint32_t remaining = capacity;
            while (remaining)
            {
                --remaining;
                if (entry->next)
                {
                    BSTScatterTableKernel_NoOpFunctor_BSFixedStringCS_int_TESObjectREFR(entry, &entry->value);
                    entry->next = 0;
                    BSFixedStringCS_dtor(entry);
                }
                ++entry;
            }
        }
        else
            capacity = 0;
        free = capacity;
        good = capacity;
    }
};

// src: packet owner (PipboyWorkshopData, virtual function slot 2)
class PipboyWorkshopData
{
public:
    virtual void Unk00();
    virtual void Unk08();
    void DoClearData();

    uint8_t pad008[0xa0];
    void* pipboyObject;         // 0xA8
    TableA tableA;    // 0xB0
    TableC tableC;    // 0xE0
    TableB tableB;    // 0x110
};

void PipboyWorkshopData::DoClearData()
{
    PipboyArray_Clear(pipboyObject);
    {
        ScatterTable* table = &tableA;
        Entry* entry = table->entries;
        if (entry)
        {
            uint32_t remaining = table->capacity;
            while (remaining)
            {
                --remaining;
                if (entry->next)
                {
                    BSTScatterTableKernel_NoOpFunctor_u_int_PipboyObject(entry, &entry->value);
                    entry->next = 0;
                }
                ++entry;
            }
        }
        else
            table->capacity = 0;
        table->free = table->capacity;
        table->good = table->capacity;
    }
    {
        ScatterTable* table = &tableB;
        Entry* entry = table->entries;
        if (entry)
        {
            uint32_t remaining = table->capacity;
            while (remaining)
            {
                --remaining;
                if (entry->next)
                {
                    BSTScatterTableKernel_NoOpFunctor_BSFixedStringCS_u_int_TESObjectREFR(entry, &entry->value);
                    entry->next = 0;
                BSFixedStringCS_dtor(entry);
                }
                ++entry;
            }
        }
        else
            table->capacity = 0;
        table->free = table->capacity;
        table->good = table->capacity;
    }
    {
        ScatterTable* table = &tableC;
        Entry* entry = table->entries;
        if (entry)
        {
            uint32_t remaining = table->capacity;
            while (remaining)
            {
                --remaining;
                if (entry->next)
                {
                    BSTScatterTableKernel_NoOpFunctor_BSFixedStringCS_int_TESObjectREFR(entry, &entry->value);
                    entry->next = 0;
                BSFixedStringCS_dtor(entry);
                }
                ++entry;
            }
        }
        else
            table->capacity = 0;
        table->free = table->capacity;
        table->good = table->capacity;
    }
}
}   // namespace ns_PipboyWorkshopData_DoClearData

// @f4 0x140c48ed0
namespace ns_PipboyWorkshopData_UpdateWorkshopRatings {
struct BSFixedString {
    const char* text;
};

extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned* result, const char* key, unsigned seed);
extern void BSFixedStringCS_ctor_BSFixedString(BSFixedString* owned, const BSFixedString* source);
extern void BSFixedStringCS_dtor(BSFixedString* owned);

template <class Value>
struct PropertyIndex {
    struct Entry {
        BSFixedString key;
        Value value;
        Entry* next;
    };
    unsigned long long tableStorage;
    unsigned allocation;
    unsigned capacity;
    unsigned freeCount;
    unsigned freePosition;
    Entry* sentinel;
    void* allocator;
    Entry* entries;

    Entry* locate(const BSFixedString& key) const {
        unsigned hash;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, key.text, 0);
        Entry* found = 0;
        if (entries) {
            Entry* entry = entries + (hash & (capacity - 1));
            if (entry && entry->next) {
                do {
                    if (entry->key.text == key.text) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }
    bool find(const BSFixedString& key, Value& result) const {
        Entry* found = locate(key);
        bool present = found != 0;
        if (present)
            result = found->value;
        return present;
    }
};

struct JsonValue;
struct BinarySerializer;
struct PipboyValue {
    virtual ~PipboyValue();
    virtual void CleanDirtyToGame() = 0;
    virtual void Serialize(JsonValue*) = 0;
    virtual void SerializeChanges(BinarySerializer*, bool) = 0;
    virtual unsigned char GetType() = 0;
    virtual void changed() = 0;
    unsigned id;
    bool dirtyGame, dirtyCompanion;
    PipboyValue* parent;
};

template<class T>
struct PipboyScalar : PipboyValue {
    T value;
    void set(T replacement) {
        if (value != replacement) {
            value = replacement;
            changed();
        }
    }
};

struct PipboyObject : PipboyValue {
    PropertyIndex<PipboyValue*> fields;
    template<class T> T* get(const BSFixedString& name) const {
        PipboyValue* property = 0;
        fields.find(name, property);
        return static_cast<T*>(property);
    }
};
struct PipboyArray : PipboyValue { PipboyObject** items; };
struct RecordTest {
    virtual void slot0();
    virtual unsigned char test(void* keyword, unsigned flags);
};
struct PropertyRecord { unsigned char header[0x50]; RecordTest keywords; };
typedef int (*Evaluation)(PropertyRecord*);
struct PropertyUpdater {
    unsigned char header[0xe0];
    PropertyIndex<Evaluation> evaluators;
};
extern unsigned PipboyArray_GetSize(PipboyArray* array);
extern BSFixedString PipboyWorkshopData_WorkshopDataListKeySC, PipboyWorkshopData_TextKeySC, PipboyWorkshopData_RatingKeySC, PipboyWorkshopData_RaiderKeySC;
extern void* MapMarkerRaider_DO_pForm;

void PipboyWorkshopData_UpdateWorkshopRatings(PropertyUpdater* updater, PipboyObject* root, PropertyRecord* record) {
    PipboyArray* list = root->get<PipboyArray>(PipboyWorkshopData_WorkshopDataListKeySC);
    unsigned count = PipboyArray_GetSize(list);
    int status = 0;
    for (unsigned i = 0; i < count; ++i) {
        PipboyObject* item = list->items[i];
        PipboyScalar<BSFixedString>* label = item->get<PipboyScalar<BSFixedString> >(PipboyWorkshopData_TextKeySC);
        BSFixedString key;
        BSFixedStringCS_ctor_BSFixedString(&key, &label->value);
        Evaluation evaluate;
        bool found = updater->evaluators.find(key, evaluate);
        BSFixedStringCS_dtor(&key);
        if (found) {
            int result = evaluate(record);
            item->get<PipboyScalar<int> >(PipboyWorkshopData_RatingKeySC)->set(result);
            if (result < 0)
                status = -1;
        }
    }
    void* keyword = MapMarkerRaider_DO_pForm;
    PipboyScalar<bool>* flag = root->get<PipboyScalar<bool> >(PipboyWorkshopData_RaiderKeySC);
    flag->set(record->keywords.test(keyword, 0) != 0);
    root->get<PipboyScalar<int> >(PipboyWorkshopData_RatingKeySC)->set(status);
}
}   // namespace ns_PipboyWorkshopData_UpdateWorkshopRatings

// @f4 0x140c496b0
namespace ns_lambda_78f199e7_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* apList, void* apObject, unsigned int auiValue);

bool lambda_78f199e7_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(BSTSingletonSDMBase_pinstanceS_2 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_78f199e7_operator_call

// @f4 0x140c49730
namespace ns_lambda_9bfbe82f_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_9bfbe82f_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(BSTSingletonSDMBase_pinstanceS + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_9bfbe82f_operator_call

// @f4 0x140c497b0
namespace ns_lambda_c4c56977_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_c4c56977_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_c4c56977_operator_call

// @f4 0x140c49840
namespace ns_lambda_191ec8a0_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_191ec8a0_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_191ec8a0_operator_call

// @f4 0x140c49860
namespace ns_lambda_191ec8a0_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_191ec8a0_helper_func_cdecl(EventSink* sink)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, sink);
    return true;
}
}   // namespace ns_lambda_191ec8a0_helper_func_cdecl

// @f4 0x140c498b0
namespace ns_lambda_b5fd417a_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_b5fd417a_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_lambda_b5fd417a_operator_call

// @f4 0x140c49900
namespace ns_lambda_b5fd417a_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_b5fd417a_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_b5fd417a_helper_func_cdecl

// @f4 0x140c49960
namespace ns_lambda_14c2fbea_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_14c2fbea_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_14c2fbea_operator_call

// @f4 0x140c499b0
namespace ns_lambda_14c2fbea_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_14c2fbea_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_14c2fbea_helper_func_cdecl

// @f4 0x140c49a10
namespace ns_BSCRC32_CRC_BSFixedStringCS_BSFixedStringCS_u_int {
extern "C" {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_BSFixedStringCS_BSFixedStringCS_u_int: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_BSFixedStringCS_BSFixedStringCS_u_int(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *value, seed);
    return hash;
}
}   // namespace ns_BSCRC32_CRC_BSFixedStringCS_BSFixedStringCS_u_int

// @f4 0x140c49a30
namespace ns_BSCRC32_CRC_BSFixedStringCS_BSFixedStringCS_u_int_BSIntToType_8 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSCRC32_CRC_BSFixedStringCS_BSFixedStringCS_u_int_BSIntToType_8(Key** key, int flags, Context* context)
{
    Handle handle;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&handle, *key, flags);
    return handle.value;
}
}   // namespace ns_BSCRC32_CRC_BSFixedStringCS_BSFixedStringCS_u_int_BSIntToType_8

// @f4 0x140c49a50
namespace ns_BSTScatterTableKernel_GetAt_PipboyWorkshopData {
struct BucketNode {
    unsigned long long key;                   // +0x00
    unsigned long long value;                 // +0x08
    BucketNode* next;                         // +0x10
};

struct HashMapCtl {
    unsigned int f0;                          // +0x00
    unsigned int bucketCount;                 // +0x04
    unsigned int pad0;                        // +0x08
    unsigned int pad1;                        // +0x0c
    BucketNode* end;                          // +0x10
};

bool BSTScatterTableKernel_GetAt_PipboyWorkshopData(HashMapCtl* map, BucketNode** table, unsigned int want,
                   const unsigned long long* keyp, unsigned long long* outValue)
{
    BucketNode* hit = NULL;
    if (table != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & want);
        BucketNode* nd = (BucketNode*)((unsigned char*)table + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *keyp;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *outValue = hit->value;
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_PipboyWorkshopData

// @f4 0x140c49ac0
namespace ns_BSTScatterTableKernel_GetAt_PipboyWorkshopData_2 {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt_PipboyWorkshopData_2(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt_PipboyWorkshopData_2(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_PipboyWorkshopData_2

// @f4 0x140c49b30
namespace ns_BSTScatterTableKernel_GetAt_PipboyWorkshopData_3 {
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
bool BSTScatterTableKernel_GetAt_PipboyWorkshopData_3(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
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
}   // namespace ns_BSTScatterTableKernel_GetAt_PipboyWorkshopData_3

// @f4 0x140c49ba0
namespace ns_BSTScatterTableKernel_SetAt_PipboyWorkshopData {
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry_PipboyWorkshopData(HashTable* table, HashEntry* entries);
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
bool BSTScatterTableKernel_SetAt_PipboyWorkshopData(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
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
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_PipboyWorkshopData(table, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_PipboyWorkshopData

// @f4 0x140c49d10
namespace ns_BSTScatterTableKernel_SetAt_PipboyWorkshopData_2 {
// A pooled engine string of a second kind, one pointer wide; its copy routine (takes a reference on the pool entry)
// is not named in the symbol map, so it is bound by address.
struct PoolString;
PoolString* BSFixedStringCS_ctor_BSFixedString(PoolString* a_this, const PoolString& a_other) throw();

struct PoolString
{
	PoolString(const PoolString& a_other) { BSFixedStringCS_ctor_BSFixedString(this, a_other); }

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry
{
	PoolString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry* m_next;     // 10

	ScatterEntry(const PoolString& a_key, void* const& a_value, ScatterEntry* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry_PipboyWorkshopData(ScatterEntry* a_entry, ScatterEntry* a_next, const PoolString& a_key, void* const& a_value);

struct ScatterTable
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry* m_eolPtr;   // 10

	ScatterEntry* BSTScatterTableKernel_GetNewEntry_PipboyWorkshopData_2(ScatterEntry* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry* Find(ScatterEntry* a_start, const PoolString& a_key) const
	{
		ScatterEntry* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt_PipboyWorkshopData_2(ScatterEntry* a_entries, unsigned int a_hash, const PoolString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable::BSTScatterTableKernel_SetAt_PipboyWorkshopData_2(ScatterEntry* a_entries, unsigned int a_hash, const PoolString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_PipboyWorkshopData_2(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry_PipboyWorkshopData(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry_PipboyWorkshopData(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_PipboyWorkshopData_2

// @f4 0x140c49e80
namespace ns_BSTScatterTableKernel_SetAt_PipboyWorkshopData_3 {
// A pooled engine string of a second kind, one pointer wide; its copy routine (takes a reference on the pool entry)
// is not named in the symbol map, so it is bound by address.
struct PoolString;
PoolString* BSFixedStringCS_ctor_BSFixedString(PoolString* a_this, const PoolString& a_other) throw();

struct PoolString
{
	PoolString(const PoolString& a_other) { BSFixedStringCS_ctor_BSFixedString(this, a_other); }

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry
{
	PoolString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry* m_next;     // 10

	ScatterEntry(const PoolString& a_key, void* const& a_value, ScatterEntry* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry_PipboyWorkshopData_2(ScatterEntry* a_entry, ScatterEntry* a_next, const PoolString& a_key, void* const& a_value);

struct ScatterTable
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry* m_eolPtr;   // 10

	ScatterEntry* BSTScatterTableKernel_GetNewEntry_PipboyWorkshopData_3(ScatterEntry* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry* Find(ScatterEntry* a_start, const PoolString& a_key) const
	{
		ScatterEntry* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt_PipboyWorkshopData_3(ScatterEntry* a_entries, unsigned int a_hash, const PoolString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable::BSTScatterTableKernel_SetAt_PipboyWorkshopData_3(ScatterEntry* a_entries, unsigned int a_hash, const PoolString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_PipboyWorkshopData_3(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry_PipboyWorkshopData_2(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry_PipboyWorkshopData_2(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_PipboyWorkshopData_3

// @f4 0x140c49ff0
namespace ns_BSTScatterTableBase_SetAtImpl_PipboyWorkshopData {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_PipboyWorkshopData(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_PipboyWorkshopData(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_PipboyWorkshopData(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_PipboyWorkshopData(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_PipboyWorkshopData(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_PipboyWorkshopData

// @f4 0x140c4a080
namespace ns_BSTScatterTableBase_SetAtImpl_PipboyWorkshopData_2 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_PipboyWorkshopData_2(ScatterTable* table);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_PipboyWorkshopData_2(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_PipboyWorkshopData_2(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_PipboyWorkshopData_2(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_PipboyWorkshopData_2(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_PipboyWorkshopData_2

// @f4 0x140c4a110
namespace ns_BSTScatterTableBase_SetAtImpl_PipboyWorkshopData_3 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_PipboyWorkshopData_3(ScatterTable* table);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_PipboyWorkshopData_3(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_PipboyWorkshopData_3(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_PipboyWorkshopData_3(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_PipboyWorkshopData_3(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_PipboyWorkshopData_3

// @f4 0x140c4a3b0
namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSFixedStringCS_int_TESObjectREFR {
void BSFixedStringCS_ctor_BSFixedString(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor_BSFixedStringCS_int_TESObjectREFR(void* apArg1, void* apArg2, void* apArg3)
{
    BSFixedStringCS_ctor_BSFixedString(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSFixedStringCS_int_TESObjectREFR

// @f4 0x140c4a3e0
namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSFixedStringCS_u_int_TESObjectREFR {
void BSFixedStringCS_ctor_BSFixedString(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor_BSFixedStringCS_u_int_TESObjectREFR(void* apArg1, void* apArg2, void* apArg3)
{
    BSFixedStringCS_ctor_BSFixedString(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSFixedStringCS_u_int_TESObjectREFR

// @f4 0x140c4a430
namespace ns_BSTScatterTableEntry_ctor_PipboyWorkshopData {
void BSFixedStringCS_ctor_BSFixedString(char*, void*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* BSTScatterTableEntry_ctor_PipboyWorkshopData(char* arg0, char* arg1, void* arg2, char* arg3)
{
    BSFixedStringCS_ctor_BSFixedString(arg0, arg2);
    char* value2 = *reinterpret_cast<char**>(arg3);
    *reinterpret_cast<char**>((arg0 + 0x8)) = value2;
    *reinterpret_cast<char**>((arg0 + 0x10)) = arg1;
    return arg0;
}
}   // namespace ns_BSTScatterTableEntry_ctor_PipboyWorkshopData

// @f4 0x140c4a470
namespace ns_BSTScatterTableEntry_ctor_PipboyWorkshopData_2 {
void BSFixedStringCS_ctor_BSFixedString(char*, void*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* BSTScatterTableEntry_ctor_PipboyWorkshopData_2(char* arg0, char* arg1, void* arg2, char* arg3)
{
    BSFixedStringCS_ctor_BSFixedString(arg0, arg2);
    char* value2 = *reinterpret_cast<char**>(arg3);
    *reinterpret_cast<char**>((arg0 + 0x8)) = value2;
    *reinterpret_cast<char**>((arg0 + 0x10)) = arg1;
    return arg0;
}
}   // namespace ns_BSTScatterTableEntry_ctor_PipboyWorkshopData_2

// @f4 0x140c4a580
namespace ns_PipboyWorkshopData_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class PipboyWorkshopData;

void PipboyWorkshopData_dtor(PipboyWorkshopData* object);  // PipboyWorkshopData's destructor

// src: RTTI (slot 0 of PipboyWorkshopData's vtable, .?AVPipboyWorkshopData@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PipboyWorkshopData* object, unsigned int flags)
{
    PipboyWorkshopData_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_PipboyWorkshopData_scalar_deleting_dtor

// @f4 0x140c4a5e0
namespace ns_BSTScatterTableHeapAllocator_Allocate_PipboyWorkshopData {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_PipboyWorkshopData(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_PipboyWorkshopData

// @f4 0x140c4a630
namespace ns_BSTScatterTableHeapAllocator_Allocate_PipboyWorkshopData_2 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_PipboyWorkshopData_2(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_PipboyWorkshopData_2

// @f4 0x140c4a680
namespace ns_BSTScatterTableHeapAllocator_Allocate_PipboyWorkshopData_3 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_PipboyWorkshopData_3(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_PipboyWorkshopData_3

// @f4 0x140c4a780
namespace ns_BSTScatterTableKernel_ConstructEntry_PipboyWorkshopData {
struct Base
{
    uint64_t unk00;
};

void BSFixedStringCS_ctor_BSFixedString(Base* base, void* source); // constructor

struct Object : Base
{
    void* second; // 0x08
    void* first;  // 0x10
};

// Constructs an object in the given storage, when there is any.
void BSTScatterTableKernel_ConstructEntry_PipboyWorkshopData(Object* storage, void* first, void* source, void* const& second)
{
    if (storage)
    {
        BSFixedStringCS_ctor_BSFixedString(storage, source);
        storage->second = second;
        storage->first = first;
    }
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_PipboyWorkshopData

// @f4 0x140c4a7d0
namespace ns_BSTScatterTableKernel_ConstructEntry_PipboyWorkshopData_2 {
// Stand-in for the object being set up: a link and a payload pointer after the two leading
// dwords.
struct ChainTarget
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    void* unk10;
};

void BSFixedStringCS_ctor_BSFixedString(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void BSTScatterTableKernel_ConstructEntry_PipboyWorkshopData_2(ChainTarget* target, void* payload, void* key, void** link)
{
    if (target == 0)
        return;
    BSFixedStringCS_ctor_BSFixedString(target, key);
    target->unk08 = *link;
    target->unk10 = payload;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_PipboyWorkshopData_2

// @f4 0x140c4a850
namespace ns_BSTScatterTableKernel_GetAt_PipboyWorkshopData_4 {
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

    TableEntry* BSTScatterTableKernel_GetAt_PipboyWorkshopData_4(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_PipboyWorkshopData_4(TableEntry* table, uint32_t hash, const uint32_t& key) const {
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
}   // namespace ns_BSTScatterTableKernel_GetAt_PipboyWorkshopData_4

// @f4 0x140c4a8b0
namespace ns_BSTScatterTableKernel_GetAt_PipboyWorkshopData_5 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_PipboyWorkshopData_5(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_PipboyWorkshopData_5(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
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
}   // namespace ns_BSTScatterTableKernel_GetAt_PipboyWorkshopData_5

// @f4 0x140c4a910
namespace ns_BSTScatterTableKernel_GetAt_PipboyWorkshopData_6 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_PipboyWorkshopData_6(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_PipboyWorkshopData_6(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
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
}   // namespace ns_BSTScatterTableKernel_GetAt_PipboyWorkshopData_6

// @f4 0x140c4a970
namespace ns_BSTScatterTableBase_GetAtImpl_u_int_PipboyObject {
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry* next;
};

struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry* sentinel;
    uint64_t unk18;
    HashMapEntry* entries;
};

bool BSTScatterTableBase_GetAtImpl_u_int_PipboyObject(const HashMap* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, a_key, 0);

    const HashMapEntry* found = 0;
    if (a_map->entries) {
        const HashMapEntry* entry = &a_map->entries[hash & (a_map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == a_key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->sentinel);
        }
    }

    bool result = found != 0;
    if (result) {
        a_value = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_u_int_PipboyObject

// @f4 0x140c4aa00
namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedStringCS_int_TESObjectREFR {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry* sentinel;
    uint64_t unk18;
    HashEntry* entries;
};

bool BSTScatterTableBase_GetAtImpl_BSFixedStringCS_int_TESObjectREFR(HashMap* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    HashEntry* found = nullptr;
    if (map->entries) {
        HashEntry* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *value = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedStringCS_int_TESObjectREFR

// @f4 0x140c4aaa0
namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedStringCS_u_int_TESObjectREFR {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry* sentinel;
    uint64_t unk18;
    HashEntry* entries;
};

bool BSTScatterTableBase_GetAtImpl_BSFixedStringCS_u_int_TESObjectREFR(HashMap* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    HashEntry* found = nullptr;
    if (map->entries) {
        HashEntry* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *value = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedStringCS_u_int_TESObjectREFR

// @f4 0x140c4ab40
namespace ns_BSTScatterTableKernel_GetNewEntry_PipboyWorkshopData {
// BSTScatterTableEntry<uint, PipboyObject*>: one slot of the hash table.
struct UintPipboyObjectEntry {
    uint32_t key;
    void* value;
    UintPipboyObjectEntry* next;
};

// BSTScatterTableKernel for keys uint and values PipboyObject*: the counts of a hash table.
struct UintPipboyObjectEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintPipboyObjectEntry* GetNewEntry(UintPipboyObjectEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintPipboyObjectEntry* UintPipboyObjectEntryKernel::GetNewEntry(UintPipboyObjectEntry* entries)
{
    UintPipboyObjectEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_PipboyWorkshopData

// @f4 0x140c4aba0
namespace ns_BSTScatterTableKernel_GetNewEntry_PipboyWorkshopData_2 {
// BSTScatterTableEntry<BSFixedStringCS, int_(*)(TESObjectREFR&)>: one slot of the hash table.
struct BSFixedStringCSInt_TESObjectREFREntry {
    void* key;
    void* value;
    BSFixedStringCSInt_TESObjectREFREntry* next;
};

// BSTScatterTableKernel for keys BSFixedStringCS and values int_(*)(TESObjectREFR&): the counts of a hash table.
struct BSFixedStringCSInt_TESObjectREFREntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringCSInt_TESObjectREFREntry* BSTScatterTableKernel(BSFixedStringCSInt_TESObjectREFREntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringCSInt_TESObjectREFREntry* BSFixedStringCSInt_TESObjectREFREntryKernel::BSTScatterTableKernel(BSFixedStringCSInt_TESObjectREFREntry* entries)
{
    BSFixedStringCSInt_TESObjectREFREntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_PipboyWorkshopData_2

// @f4 0x140c4ac00
namespace ns_BSTScatterTableKernel_GetNewEntry_PipboyWorkshopData_3 {
// BSTScatterTableEntry<BSFixedStringCS, uint_(*)(TESObjectREFR&)>: one slot of the hash table.
struct BSFixedStringCSUint_TESObjectREFREntry {
    void* key;
    void* value;
    BSFixedStringCSUint_TESObjectREFREntry* next;
};

// BSTScatterTableKernel for keys BSFixedStringCS and values uint_(*)(TESObjectREFR&): the counts of a hash table.
struct BSFixedStringCSUint_TESObjectREFREntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringCSUint_TESObjectREFREntry* BSTScatterTableKernel(BSFixedStringCSUint_TESObjectREFREntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringCSUint_TESObjectREFREntry* BSFixedStringCSUint_TESObjectREFREntryKernel::BSTScatterTableKernel(BSFixedStringCSUint_TESObjectREFREntry* entries)
{
    BSFixedStringCSUint_TESObjectREFREntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_PipboyWorkshopData_3

// @f4 0x140c4ac60
namespace ns_BSTScatterTableDefaultHashPolicy_BSFixedStringCS_Hash {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_BSFixedStringCS_Hash(Context* context, Key** key)
{
    Handle handle;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&handle, *key, 0);
    return handle.value;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_BSFixedStringCS_Hash

// @f4 0x140c4ae00
namespace ns_BSTScatterTableBase_Rehash_PipboyWorkshopData {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_PipboyWorkshopData
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    Entry_BSTScatterTableBase_Rehash_PipboyWorkshopData* next;
};

struct Table_BSTScatterTableBase_Rehash_PipboyWorkshopData
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_PipboyWorkshopData* entries;
};

void BSTScatterTableKernel_SetAt_PipboyWorkshopData_4(Table_BSTScatterTableBase_Rehash_PipboyWorkshopData* table, Entry_BSTScatterTableBase_Rehash_PipboyWorkshopData* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_PipboyWorkshopData* source);

void BSTScatterTableBase_Rehash_PipboyWorkshopData(Table_BSTScatterTableBase_Rehash_PipboyWorkshopData* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_PipboyWorkshopData* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_PipboyWorkshopData* entries = (Entry_BSTScatterTableBase_Rehash_PipboyWorkshopData*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_PipboyWorkshopData), 0, false);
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
        Entry_BSTScatterTableBase_Rehash_PipboyWorkshopData* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_PipboyWorkshopData_4(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_PipboyWorkshopData

// @f4 0x140c4af10
namespace ns_BSTScatterTableBase_Rehash_PipboyWorkshopData_2 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_PipboyWorkshopData_5(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_PipboyWorkshopData_2();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_PipboyWorkshopData_2() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_PipboyWorkshopData_5(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_PipboyWorkshopData_2

// @f4 0x140c4b020
namespace ns_BSTScatterTableBase_Rehash_PipboyWorkshopData_3 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_PipboyWorkshopData_6(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_PipboyWorkshopData_3();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_PipboyWorkshopData_3() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_PipboyWorkshopData_6(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_PipboyWorkshopData_3

// @f4 0x140c4b160
namespace ns_BSTScatterTableKernel_SetAt_PipboyWorkshopData_4 {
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

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_PipboyWorkshopData(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_PipboyWorkshopData_4(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_PipboyWorkshopData(table, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_PipboyWorkshopData_4

// @f4 0x140c4b2b0
namespace ns_BSTScatterTableKernel_SetAt_PipboyWorkshopData_5 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_PipboyWorkshopData_5(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry_PipboyWorkshopData_2(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_PipboyWorkshopData_5(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = BSTScatterTableKernel_GetNewEntry_PipboyWorkshopData_2(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), entry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_PipboyWorkshopData_5

// @f4 0x140c4b400
namespace ns_BSTScatterTableKernel_SetAt_PipboyWorkshopData_6 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_PipboyWorkshopData_6(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry_PipboyWorkshopData_3(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_PipboyWorkshopData_6(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = BSTScatterTableKernel_GetNewEntry_PipboyWorkshopData_3(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), entry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_PipboyWorkshopData_6

// @f4 0x140c4b550
namespace ns_BSTScatterTableBase_SetAtImpl_u_int_PipboyObject {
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
bool BSTScatterTableKernel_SetAt_PipboyWorkshopData(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_PipboyWorkshopData(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_u_int_PipboyObject(HashMap* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_PipboyWorkshopData(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_PipboyWorkshopData(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_u_int_PipboyObject

// @f4 0x140c4b5e0
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedStringCS_int_TESObjectREFR {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_PipboyWorkshopData_2(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_PipboyWorkshopData_2(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSFixedStringCS_int_TESObjectREFR(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_PipboyWorkshopData_2(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_PipboyWorkshopData_2(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedStringCS_int_TESObjectREFR

// @f4 0x140c4b670
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedStringCS_u_int_TESObjectREFR {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_PipboyWorkshopData_3(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_PipboyWorkshopData_3(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSFixedStringCS_u_int_TESObjectREFR(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_PipboyWorkshopData_3(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_PipboyWorkshopData_3(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedStringCS_u_int_TESObjectREFR

// @f4 0x142a93b40
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyWorkshopData {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyWorkshopData();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyWorkshopData() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyWorkshopData);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyWorkshopData

// @f4 0x142a93b70
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_PipboyWorkshopData {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_PipboyWorkshopData()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_PipboyWorkshopData

// @f4 0x142a93b80
namespace ns_init_PipboyWorkshopData_MapMarkerIDKeySC {
class BSFixedString;

extern BSFixedString PipboyWorkshopData_MapMarkerIDKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyWorkshopData_MapMarkerIDKeySC();

// src: The initializer's string literal supplies the name.
void InitializeMapMarkerIDFixedString()
{
    BSFixedString_ctor_char(&PipboyWorkshopData_MapMarkerIDKeySC, "mapMarkerID");
    atexit_atonexit(atexit_PipboyWorkshopData_MapMarkerIDKeySC);
}
}   // namespace ns_init_PipboyWorkshopData_MapMarkerIDKeySC

// @f4 0x142a93be0
namespace ns_init_PipboyWorkshopData_OwnedKeySC {
class BSFixedString;

extern BSFixedString PipboyWorkshopData_OwnedKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyWorkshopData_OwnedKeySC();

// src: The initializer's string literal supplies the name.
void InitializeOwnedFixedString()
{
    BSFixedString_ctor_char(&PipboyWorkshopData_OwnedKeySC, "owned");
    atexit_atonexit(atexit_PipboyWorkshopData_OwnedKeySC);
}
}   // namespace ns_init_PipboyWorkshopData_OwnedKeySC

// @f4 0x142a93c10
namespace ns_init_PipboyWorkshopData_RaiderKeySC {
class BSFixedString;

extern BSFixedString PipboyWorkshopData_RaiderKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyWorkshopData_RaiderKeySC();

// src: The initializer's string literal supplies the name.
void InitializeRaiderFixedString()
{
    BSFixedString_ctor_char(&PipboyWorkshopData_RaiderKeySC, "raider");
    atexit_atonexit(atexit_PipboyWorkshopData_RaiderKeySC);
}
}   // namespace ns_init_PipboyWorkshopData_RaiderKeySC

// @f4 0x142a93c40
namespace ns_init_PipboyWorkshopData_RatingKeySC {
class BSFixedString;

extern BSFixedString PipboyWorkshopData_RatingKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyWorkshopData_RatingKeySC();

// src: The initializer's string literal supplies the name.
void InitializeRatingFixedString()
{
    BSFixedString_ctor_char(&PipboyWorkshopData_RatingKeySC, "rating");
    atexit_atonexit(atexit_PipboyWorkshopData_RatingKeySC);
}
}   // namespace ns_init_PipboyWorkshopData_RatingKeySC

// @f4 0x142a93c70
namespace ns_init_PipboyWorkshopData_TextKeySC {
class BSFixedString;

extern BSFixedString PipboyWorkshopData_TextKeySC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_PipboyWorkshopData_TextKeySC();
extern int atexit_atonexit(void (*cleanup)());

void init_PipboyWorkshopData_TextKeySC()
{
    BSFixedString_ctor_char(&PipboyWorkshopData_TextKeySC, "text");
    atexit_atonexit(atexit_PipboyWorkshopData_TextKeySC);
}
}   // namespace ns_init_PipboyWorkshopData_TextKeySC

// @f4 0x142a93ca0
namespace ns_init_PipboyWorkshopData_ValueKeySC {
class BSFixedString;

extern BSFixedString PipboyWorkshopData_ValueKeySC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_PipboyWorkshopData_ValueKeySC();
extern int atexit_atonexit(void (*cleanup)());

void init_PipboyWorkshopData_ValueKeySC()
{
    BSFixedString_ctor_char(&PipboyWorkshopData_ValueKeySC, "value");
    atexit_atonexit(atexit_PipboyWorkshopData_ValueKeySC);
}
}   // namespace ns_init_PipboyWorkshopData_ValueKeySC

// @f4 0x142a93cd0
namespace ns_init_PipboyWorkshopData_WorkshopDataListKeySC {
class BSFixedString;

extern BSFixedString PipboyWorkshopData_WorkshopDataListKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyWorkshopData_WorkshopDataListKeySC();

// src: The initializer's string literal supplies the name.
void InitializeWorkshopDataFixedString()
{
    BSFixedString_ctor_char(&PipboyWorkshopData_WorkshopDataListKeySC, "workshopData");
    atexit_atonexit(atexit_PipboyWorkshopData_WorkshopDataListKeySC);
}
}   // namespace ns_init_PipboyWorkshopData_WorkshopDataListKeySC

// @f4 0x142a93d00
namespace ns_init_DEG_15_PipboyWorkshopData {
extern float DEG_1_PipboyWorkshopData;
extern float real_41700000;
extern float DEG_15_PipboyWorkshopData;

void init_DEG_15_PipboyWorkshopData()
{
	DEG_15_PipboyWorkshopData = real_41700000 * DEG_1_PipboyWorkshopData;
}
}   // namespace ns_init_DEG_15_PipboyWorkshopData

// @f4 0x142a93d20
namespace ns_init_DEG_1_PipboyWorkshopData {
extern float DEG_TO_RAD_PipboyWorkshopData;
extern float DEG_1_PipboyWorkshopData;

void init_DEG_1_PipboyWorkshopData()
{
    DEG_1_PipboyWorkshopData = DEG_TO_RAD_PipboyWorkshopData;
}
}   // namespace ns_init_DEG_1_PipboyWorkshopData

// @f4 0x142a93d40
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_PipboyWorkshopData {
extern unsigned char EmptyIdentifierSC_PipboyWorkshopData[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_PipboyWorkshopData()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_PipboyWorkshopData, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_PipboyWorkshopData

// @f4 0x142a93d50
namespace ns_init_bhkConvert_fBS2HkScaleSC_PipboyWorkshopData {
extern float fHk2BSScaleSC_PipboyWorkshopData;
extern float fBS2HkScaleSC_PipboyWorkshopData;

float init_bhkConvert_fBS2HkScaleSC_PipboyWorkshopData()
{
    fBS2HkScaleSC_PipboyWorkshopData = 1.0f / fHk2BSScaleSC_PipboyWorkshopData;
    return 1.0f / fHk2BSScaleSC_PipboyWorkshopData;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_PipboyWorkshopData

// @f4 0x142a93d70
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyWorkshopData {
extern float DEG_15_PipboyWorkshopData;
extern float fMaxAngleToConsiderForwardC_PipboyWorkshopData;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyWorkshopData()
{
    fMaxAngleToConsiderForwardC_PipboyWorkshopData = DEG_15_PipboyWorkshopData;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyWorkshopData

// @f4 0x142a93d90
namespace ns_init_Movement_Constants_fSmallAngleS_PipboyWorkshopData {
extern float DEG_1_PipboyWorkshopData;
extern float fSmallAngleS_PipboyWorkshopData;

void init_Movement_Constants_fSmallAngleS_PipboyWorkshopData()
{
    fSmallAngleS_PipboyWorkshopData = DEG_1_PipboyWorkshopData;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_PipboyWorkshopData

// @f4 0x142a93db0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PipboyWorkshopData {
extern float DEG_1_PipboyWorkshopData;
extern float fSmallAngleSpeedS_PipboyWorkshopData;

void init_Movement_Constants_fSmallAngleSpeedS_PipboyWorkshopData()
{
    fSmallAngleSpeedS_PipboyWorkshopData = DEG_1_PipboyWorkshopData;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PipboyWorkshopData

// @f4 0x142a93dd0
namespace ns_init_bhkConvert_vBS2HkScaleSC_PipboyWorkshopData {
extern float fBS2HkScaleSC_PipboyWorkshopData;
extern float vBS2HkScaleSC_PipboyWorkshopData;
extern float vBS2HkScaleSC_m128_f32_1_PipboyWorkshopData;
extern float vBS2HkScaleSC_m128_f32_2_PipboyWorkshopData;

void init_bhkConvert_vBS2HkScaleSC_PipboyWorkshopData()
{
	vBS2HkScaleSC_PipboyWorkshopData = fBS2HkScaleSC_PipboyWorkshopData;
	vBS2HkScaleSC_m128_f32_1_PipboyWorkshopData = fBS2HkScaleSC_PipboyWorkshopData;
	vBS2HkScaleSC_m128_f32_2_PipboyWorkshopData = fBS2HkScaleSC_PipboyWorkshopData;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_PipboyWorkshopData

// @f4 0x142a93e00
namespace ns_init_bhkConvert_vHk2BSScaleSC_PipboyWorkshopData {
extern float fHk2BSScaleSC_PipboyWorkshopData;
extern float vHk2BSScaleSC_PipboyWorkshopData;
extern float vHk2BSScaleSC_m128_f32_1_PipboyWorkshopData;
extern float vHk2BSScaleSC_m128_f32_2_PipboyWorkshopData;

void init_bhkConvert_vHk2BSScaleSC_PipboyWorkshopData()
{
	vHk2BSScaleSC_PipboyWorkshopData = fHk2BSScaleSC_PipboyWorkshopData;
	vHk2BSScaleSC_m128_f32_1_PipboyWorkshopData = fHk2BSScaleSC_PipboyWorkshopData;
	vHk2BSScaleSC_m128_f32_2_PipboyWorkshopData = fHk2BSScaleSC_PipboyWorkshopData;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_PipboyWorkshopData

// @f4 0x142bd4520
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyWorkshopData {
struct ReferenceObject
{
    virtual ~ReferenceObject();
    virtual void DeleteThis();
    volatile long references;
};

struct ReferenceEntry
{
    ReferenceObject* object;
    uint64_t entryState;
};

extern ReferenceEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyWorkshopData()
{
    int32_t index = 0x1fffff;
    ReferenceEntry* cursor = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    do
    {
        ReferenceObject* object = (--cursor)->object;
        if (object && (_InterlockedDecrement(&object->references) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
    while (--index >= 0);
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyWorkshopData

// @f4 0x142bd4580
namespace ns_atexit_PipboyWorkshopData_MapMarkerIDKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyWorkshopData_MapMarkerIDKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyWorkshopData_MapMarkerIDKeySC() { BSFixedString_dtor(&PipboyWorkshopData_MapMarkerIDKeySC); }
}   // namespace ns_atexit_PipboyWorkshopData_MapMarkerIDKeySC

// @f4 0x142bd45c0
namespace ns_atexit_PipboyWorkshopData_OwnedKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyWorkshopData_OwnedKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyWorkshopData_OwnedKeySC() { BSFixedString_dtor(&PipboyWorkshopData_OwnedKeySC); }
}   // namespace ns_atexit_PipboyWorkshopData_OwnedKeySC

// @f4 0x142bd45d0
namespace ns_atexit_PipboyWorkshopData_RaiderKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyWorkshopData_RaiderKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyWorkshopData_RaiderKeySC() { BSFixedString_dtor(&PipboyWorkshopData_RaiderKeySC); }
}   // namespace ns_atexit_PipboyWorkshopData_RaiderKeySC

// @f4 0x142bd45e0
namespace ns_atexit_PipboyWorkshopData_RatingKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyWorkshopData_RatingKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyWorkshopData_RatingKeySC() { BSFixedString_dtor(&PipboyWorkshopData_RatingKeySC); }
}   // namespace ns_atexit_PipboyWorkshopData_RatingKeySC

// @f4 0x142bd45f0
namespace ns_atexit_PipboyWorkshopData_TextKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyWorkshopData_TextKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyWorkshopData_TextKeySC() { BSFixedString_dtor(&PipboyWorkshopData_TextKeySC); }
}   // namespace ns_atexit_PipboyWorkshopData_TextKeySC

// @f4 0x142bd4600
namespace ns_atexit_PipboyWorkshopData_ValueKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyWorkshopData_ValueKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyWorkshopData_ValueKeySC() { BSFixedString_dtor(&PipboyWorkshopData_ValueKeySC); }
}   // namespace ns_atexit_PipboyWorkshopData_ValueKeySC

// @f4 0x142bd4610
namespace ns_atexit_PipboyWorkshopData_WorkshopDataListKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyWorkshopData_WorkshopDataListKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyWorkshopData_WorkshopDataListKeySC() { BSFixedString_dtor(&PipboyWorkshopData_WorkshopDataListKeySC); }
}   // namespace ns_atexit_PipboyWorkshopData_WorkshopDataListKeySC
