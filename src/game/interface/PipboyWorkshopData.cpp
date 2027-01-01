// Functions of game/interface/PipboyWorkshopData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include <string.h>
#include <intrin.h>
#include "shared/BucketNode.h"
#include "shared/ChainTarget.h"
#include "shared/EntryManager.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/HashMapCtl.h"
#include "shared/HashMapEntry.h"
#include "shared/ManagedObject.h"
#include "shared/ScatterEntry.h"
#include "shared/ScatterTable.h"
#include "shared/TableEntry.h"
#include "shared/PipboyValue.h"
#include "layout/BSFixedStringCS.h"
#include "layout/BSResource_RHandleType_Entry_BSAnimationDBData.h"
#include "layout/BSResource_RHandleType_Entry_CpuBuffer.h"
#include "layout/BSResource_RHandleType_Entry_NiNode.h"

// @f4 0x140c47cf0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboyWorkshopData_lambda_3917b636_operator_call {
struct lambda_3917b636 { int aeNewPriority; };   // the members used here

extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool PipboyWorkshopData_lambda_3917b636_operator_call(lambda_3917b636* apValue, layout::BSResource_RHandleType_Entry_NiNode* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, aHandle->pEntry, apValue->aeNewPriority);
	return false;
}
}   // namespace ns_PipboyWorkshopData_lambda_3917b636_operator_call

// @f4 0x140c47d40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyWorkshopData_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboyWorkshopData_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_PipboyWorkshopData_lambda_4b841932_operator_call

// @f4 0x140c47d90  game/interface/PipboyWorkshopData.cpp:41
namespace ns_PipboyWorkshopData_ctor {
// addr: 0x140c47d90
// src: RTTI, PC_PDB_2019 0x140c47d90 (PipboyWorkshopData constructor; member names from the class layout
// of the same build, the three tables are named by address)

class PipboyThrottleManager;

extern void* PipboyWorkshopData_vftable_PipboyDataGroup[];   // table for the PipboyDataGroup part
extern void* PipboyWorkshopData_vftable_ActorValueEvents[];   // table for the actor value event sink part
extern void* PipboyWorkshopData_vftable_Workshop[];   // table for the workshop mode event sink part
extern char BSTScatterTableKernel_deadbeef_uint_PipboyObject[];
extern char BSTScatterTableKernel_deadbeef_BSFixedStringCS_int[];
extern char BSTScatterTableKernel_deadbeef_BSFixedStringCS_TESObjectREFR[];

struct HashMap
{
    uint8_t pad00[0xc];
    uint32_t uiSize;        // 0C
    uint32_t uiFree;        // 10
    uint32_t uiLastFree;        // 14
    void* pTerminator;   // 18
    uint8_t pad20[0x8];
    void* pTable;         // 28

    void SetEmpty(void* apSentinel) throw()
    {
        uiSize = 0;
        uiFree = 0;
        uiLastFree = 0;
        pTerminator = apSentinel;
        pTable = 0;
    }
};

struct PipboyWorkshopData;

void PipboyDataGroup_ctor(PipboyWorkshopData* apThis, PipboyThrottleManager& arThrottleManager, PipboyValue& arValue);

struct PipboyWorkshopData
{
    void** vtblDataGroup;                      // 00
    uint8_t pad08[0x90];
    void** vtblActorValueSink;                 // 98
    void** vtblWorkshopModeSink;               // A0
    PipboyValue* rWorkshopArray;               // A8
    HashMap WorkshopMap;             // B0
    HashMap RatingUpdateFunctions;   // E0
    HashMap GetValueFunctions;       // 110

    PipboyWorkshopData* PipboyWorkshopData_ctor(PipboyThrottleManager& arThrottleManager, PipboyValue& arWorkshopArray);
};

PipboyWorkshopData* PipboyWorkshopData::PipboyWorkshopData_ctor(PipboyThrottleManager& arThrottleManager, PipboyValue& arWorkshopArray)
{
    PipboyDataGroup_ctor(this, arThrottleManager, arWorkshopArray);
    rWorkshopArray = &arWorkshopArray;
    vtblDataGroup = PipboyWorkshopData_vftable_PipboyDataGroup;
    vtblActorValueSink = PipboyWorkshopData_vftable_ActorValueEvents;
    vtblWorkshopModeSink = PipboyWorkshopData_vftable_Workshop;
    WorkshopMap.SetEmpty(BSTScatterTableKernel_deadbeef_uint_PipboyObject);
    RatingUpdateFunctions.SetEmpty(BSTScatterTableKernel_deadbeef_BSFixedStringCS_int);
    GetValueFunctions.SetEmpty(BSTScatterTableKernel_deadbeef_BSFixedStringCS_TESObjectREFR);
    return this;
}
}   // namespace ns_PipboyWorkshopData_ctor

// @f4 0x140c48730  game/interface/PipboyWorkshopData.cpp:47
namespace ns_PipboyWorkshopData_DoClearData {
struct Entry
{
    void* key;                  // 0x00
    void* value;                // 0x08
    Entry* next;      // 0x10
};

void PipboyArray_Clear(void* object);
void BSTScatterTableKernel_NoOpFunctor_uint_PipboyObject(Entry* entry, void** value);
void BSTScatterTableKernel_NoOpFunctor_BSFixedStringCS_TESObjectREFR(Entry* entry, void** value);
void BSTScatterTableKernel_NoOpFunctor_BSFixedStringCS_int(Entry* entry, void** value);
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
            for (uint32_t remaining = capacity; remaining; --remaining)
            {
                if (entry->next)
                {
                    BSTScatterTableKernel_NoOpFunctor_uint_PipboyObject(entry, &entry->value);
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
            for (; remaining; --remaining)
            {
                if (entry->next)
                {
                    BSTScatterTableKernel_NoOpFunctor_BSFixedStringCS_TESObjectREFR(entry, &entry->value);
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
            for (; remaining; --remaining)
            {
                if (entry->next)
                {
                    BSTScatterTableKernel_NoOpFunctor_BSFixedStringCS_int(entry, &entry->value);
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
    virtual void Populate();
    void DoClearData();

    uint8_t pad008[0xa0];
    void* rWorkshopArray;         // 0xA8
    TableA tableA;    // 0xB0
    TableC tableC;    // 0xE0
    TableB tableB;    // 0x110
};

void PipboyWorkshopData::DoClearData()
{
    PipboyArray_Clear(rWorkshopArray);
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
                    BSTScatterTableKernel_NoOpFunctor_uint_PipboyObject(entry, &entry->value);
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
                    BSTScatterTableKernel_NoOpFunctor_BSFixedStringCS_TESObjectREFR(entry, &entry->value);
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
                    BSTScatterTableKernel_NoOpFunctor_BSFixedStringCS_int(entry, &entry->value);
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

// @f4 0x140c48ed0  game/interface/PipboyWorkshopData.cpp:152
namespace ns_PipboyWorkshopData_UpdateWorkshopRatings {
struct BSFixedString {
    const char* text;
};

extern void BSCRC32_GenerateCRC_uint64(unsigned* result, const char* key, unsigned seed);
extern void BSFixedStringCS_ctor_2(BSFixedString* owned, const BSFixedString* source);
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
        BSCRC32_GenerateCRC_uint64(&hash, key.text, 0);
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
struct PipboyArray : PipboyValue { PipboyObject** Elements_pBuffer; };
struct RecordTest {
    virtual void slot0();
    virtual bool HasKeyword(void* keyword, unsigned flags);
};
struct TESObjectREFR { unsigned char header[0x50]; RecordTest keywords; };
typedef int (*Evaluation)(TESObjectREFR*);
struct PipboyWorkshopData {
    unsigned char header[0xe0];
    PropertyIndex<Evaluation> RatingUpdateFunctions;
    void UpdateWorkshopRatings(PipboyObject& root, TESObjectREFR& record);
};
extern unsigned PipboyArray_GetSize(PipboyArray* array);
extern BSFixedString PipboyWorkshopData_WorkshopDataListKeySC, PipboyWorkshopData_TextKeySC, PipboyWorkshopData_RatingKeySC, PipboyWorkshopData_RaiderKeySC;
extern void* MapMarkerRaider_DO_pForm;

void PipboyWorkshopData::UpdateWorkshopRatings(PipboyObject& arWorkshopEntry, TESObjectREFR& record) {
    PipboyArray* list = arWorkshopEntry.get<PipboyArray>(PipboyWorkshopData_WorkshopDataListKeySC);
    unsigned count = PipboyArray_GetSize(list);
    int overallWorkshopRating = 0;
    for (unsigned i = 0; i < count; ++i) {
        PipboyObject* item = list->Elements_pBuffer[i];
        PipboyScalar<BSFixedString>* label = item->get<PipboyScalar<BSFixedString> >(PipboyWorkshopData_TextKeySC);
        BSFixedString key;
        BSFixedStringCS_ctor_2(&key, &label->value);
        Evaluation evaluate;
        bool found = RatingUpdateFunctions.find(key, evaluate);
        BSFixedStringCS_dtor(&key);
        if (found) {
            int rateValue = evaluate(&record);
            item->get<PipboyScalar<int> >(PipboyWorkshopData_RatingKeySC)->set(rateValue);
            if (rateValue < 0)
                overallWorkshopRating = -1;
        }
    }
    void* keyword = MapMarkerRaider_DO_pForm;
    PipboyScalar<bool>* flag = arWorkshopEntry.get<PipboyScalar<bool> >(PipboyWorkshopData_RaiderKeySC);
    flag->set(record.keywords.HasKeyword(keyword, 0) != 0);
    arWorkshopEntry.get<PipboyScalar<int> >(PipboyWorkshopData_RatingKeySC)->set(overallWorkshopRating);
}
}   // namespace ns_PipboyWorkshopData_UpdateWorkshopRatings

// @f4 0x140c496b0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboyWorkshopData_lambda_78f199e7_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool PipboyWorkshopData_lambda_78f199e7_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_CpuBuffer* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_PipboyWorkshopData_lambda_78f199e7_operator_call

// @f4 0x140c49730  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboyWorkshopData_lambda_9bfbe82f_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool PipboyWorkshopData_lambda_9bfbe82f_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_BSAnimationDBData* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_PipboyWorkshopData_lambda_9bfbe82f_operator_call

// @f4 0x140c497b0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboyWorkshopData_lambda_c4c56977_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool PipboyWorkshopData_lambda_c4c56977_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_NiNode* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_PipboyWorkshopData_lambda_c4c56977_operator_call

// @f4 0x140c49840  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyWorkshopData_lambda_191ec8a0_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool PipboyWorkshopData_lambda_191ec8a0_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PipboyWorkshopData_lambda_191ec8a0_operator_call

// @f4 0x140c49860  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyWorkshopData_lambda_191ec8a0_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool PipboyWorkshopData_lambda_191ec8a0_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PipboyWorkshopData_lambda_191ec8a0_helper_func_cdecl

// @f4 0x140c498b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyWorkshopData_lambda_b5fd417a_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t Ctrl;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool PipboyWorkshopData_lambda_b5fd417a_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->Ctrl & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->Ctrl;
    }
    return true;
}
}   // namespace ns_PipboyWorkshopData_lambda_b5fd417a_operator_call

// @f4 0x140c49900  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyWorkshopData_lambda_b5fd417a_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboyWorkshopData_lambda_b5fd417a_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_PipboyWorkshopData_lambda_b5fd417a_helper_func_cdecl

// @f4 0x140c49960  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyWorkshopData_lambda_14c2fbea_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboyWorkshopData_lambda_14c2fbea_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_PipboyWorkshopData_lambda_14c2fbea_operator_call

// @f4 0x140c499b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyWorkshopData_lambda_14c2fbea_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboyWorkshopData_lambda_14c2fbea_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_PipboyWorkshopData_lambda_14c2fbea_helper_func_cdecl

// @f4 0x140c49a10  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_BSFixedStringCS_PipboyWorkshopData: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_BSFixedStringCS_PipboyWorkshopData(uint64_t* aData, uint32_t aInitialValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aData, aInitialValue);
    return hash;
}

// @f4 0x140c49a30  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_BSFixedStringCS_BSIntToType {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSCRC32_CRC_BSFixedStringCS_BSIntToType(Key** aData, int aInitialValue, Context* context)
{
    Handle uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC.value;
}
}   // namespace ns_BSCRC32_CRC_BSFixedStringCS_BSIntToType

// @f4 0x140c49a50  bscore/BSTScatterTable.h:342
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedStringCS_int_PipboyWorkshopData(HashMapCtl* map, BucketNode** table, unsigned int want,
                   const layout::BSFixedStringCS* keyp, unsigned long long* outValue)
{
    BucketNode* hit = NULL;
    if (table != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & want);
        BucketNode* nd = (BucketNode*)((unsigned char*)table + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            layout::BSStringPool_Entry* key = keyp->pData;
            do {
                if (nd->key == reinterpret_cast<unsigned long long>(key)) {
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

// @f4 0x140c49ac0  bscore/BSTScatterTable.h:342
struct Node {
    uint64_t Key;
    uint64_t Value;
    Node* pNext;
};

struct Map {
    uint32_t unk00;
    uint32_t uiSize;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt_PipboyWorkshopData(Node* buckets, uint32_t hash, const layout::BSFixedStringCS* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt_PipboyWorkshopData(Node* buckets, uint32_t hash, const layout::BSFixedStringCS* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(uiSize - 1) & hash];
        if (nd && nd->pNext) {
            do {
                if (nd->Key == reinterpret_cast<uint64_t>(key->pData)) {
                    found = nd;
                    break;
                }
                nd = nd->pNext;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->Value;
    }
    return ok;
}

// @f4 0x140c49b30  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_PipboyWorkshopData_2 {
struct BSTScatterTableEntry_unsigned_int_PipboyObject_ptr
{
	uint32_t Key;
	void* Value;
	BSTScatterTableEntry_unsigned_int_PipboyObject_ptr* pNext;
};

struct BSTScatterTableKernel
{
	uint32_t unk00;
	uint32_t uiSize;
	uint64_t unk08;
	BSTScatterTableEntry_unsigned_int_PipboyObject_ptr* pTerminator;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_PipboyWorkshopData_2(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned_int_PipboyObject_ptr* apTable, uint32_t auiHashValue, const uint32_t* aKey, void** aValue)
{
	BSTScatterTableEntry_unsigned_int_PipboyObject_ptr* found = NULL;
	if (apTable)
	{
		BSTScatterTableEntry_unsigned_int_PipboyObject_ptr* entry = &apTable[auiHashValue & (table->uiSize - 1)];
		if (entry && entry->pNext)
		{
			do
			{
				if (entry->Key == *aKey)
				{
					found = entry;
					break;
				}
				entry = entry->pNext;
			} while (entry && entry != table->pTerminator);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*aValue = found->Value;
	return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_PipboyWorkshopData_2

// @f4 0x140c49ba0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_PipboyObject_NoOpPreviousValueFunctor {
struct BSTScatterTableEntry_unsigned_int_PipboyObject_ptr
{
    uint32_t Key;
    uintptr_t Value;
    BSTScatterTableEntry_unsigned_int_PipboyObject_ptr* pNext;
};

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry_unsigned_int_PipboyObject_ptr* pTerminator;
};

extern BSTScatterTableEntry_unsigned_int_PipboyObject_ptr* BSTScatterTableKernel_GetNewEntry_uint_PipboyObject(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned_int_PipboyObject_ptr* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(BSTScatterTableEntry_unsigned_int_PipboyObject_ptr* entry, BSTScatterTableEntry_unsigned_int_PipboyObject_ptr* next, const uint32_t* key, const uintptr_t* value)
{
    entry->Key = *key;
    entry->Value = *value;
    entry->pNext = next;
}

inline BSTScatterTableEntry_unsigned_int_PipboyObject_ptr* Find(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned_int_PipboyObject_ptr* start, const uint32_t* key)
{
    BSTScatterTableEntry_unsigned_int_PipboyObject_ptr* entry = start;
    do {
        if (entry->Key == *key) {
            return entry;
        }
        entry = entry->pNext;
    } while (entry != table->pTerminator);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_PipboyObject_NoOpPreviousValueFunctor(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned_int_PipboyObject_ptr* entries, uint32_t auiHashValue, const uint32_t* aKey, const uintptr_t* aValue)
{
    bool inserted = false;
    if (entries) {
        BSTScatterTableEntry_unsigned_int_PipboyObject_ptr* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->pNext) {
            Fill(phead, table->pTerminator, aKey, aValue);
            --table->uiFree;
            inserted = true;
        } else {
            BSTScatterTableEntry_unsigned_int_PipboyObject_ptr* found = Find(table, phead, aKey);
            if (found) {
                found->Value = *aValue;
                inserted = true;
            } else {
                BSTScatterTableEntry_unsigned_int_PipboyObject_ptr* pentry = BSTScatterTableKernel_GetNewEntry_uint_PipboyObject(table, entries);
                if (pentry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, phead->Key, 0);
                    BSTScatterTableEntry_unsigned_int_PipboyObject_ptr* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
                    if (phead == pcoll) {
                        Fill(pentry, phead->pNext, aKey, aValue);
                        phead->pNext = pentry;
                    } else {
                        while (pcoll->pNext != phead) {
                            pcoll = pcoll->pNext;
                        }
                        memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                        pcoll->pNext = pentry;
                        Fill(phead, table->pTerminator, aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_PipboyObject_NoOpPreviousValueFunctor

// @f4 0x140c49d10  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSFixedStringCS_int_TESObjectREFR_NoOpPreviousValueFunctor {
// A pooled engine string of a second kind, one pointer wide; its copy routine (takes a reference on the pool entry)
// is not named in the symbol map, so it is bound by address.
struct BSFixedStringCS;
BSFixedStringCS* BSFixedStringCS_ctor_2(BSFixedStringCS* a_this, const BSFixedStringCS& a_other) throw();

struct BSFixedStringCS
{
	BSFixedStringCS(const BSFixedStringCS& a_other) { BSFixedStringCS_ctor_2(this, a_other); }

	const char* pData;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct BSTScatterTableEntry_BSFixedStringCS_int_TESObjectREFR
{
	BSFixedStringCS Key;           // 00
	void* Value;                 // 08
	BSTScatterTableEntry_BSFixedStringCS_int_TESObjectREFR* pNext;     // 10

	BSTScatterTableEntry_BSFixedStringCS_int_TESObjectREFR(const BSFixedStringCS& a_key, void* const& a_value, BSTScatterTableEntry_BSFixedStringCS_int_TESObjectREFR* a_next) :
		Key(a_key), Value(a_value), pNext(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC_uint64(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry_BSFixedStringCS_int(BSTScatterTableEntry_BSFixedStringCS_int_TESObjectREFR* a_entry, BSTScatterTableEntry_BSFixedStringCS_int_TESObjectREFR* a_next, const BSFixedStringCS& a_key, void* const& a_value);

struct ScatterTable
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	BSTScatterTableEntry_BSFixedStringCS_int_TESObjectREFR* m_eolPtr;   // 10

	BSTScatterTableEntry_BSFixedStringCS_int_TESObjectREFR* BSTScatterTableKernel_GetNewEntry_BSFixedStringCS_int(BSTScatterTableEntry_BSFixedStringCS_int_TESObjectREFR* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	BSTScatterTableEntry_BSFixedStringCS_int_TESObjectREFR* Find(BSTScatterTableEntry_BSFixedStringCS_int_TESObjectREFR* a_start, const BSFixedStringCS& a_key) const
	{
		BSTScatterTableEntry_BSFixedStringCS_int_TESObjectREFR* iter = a_start;
		do {
			if (iter->Key.pData == a_key.pData) {
				return iter;
			}
			iter = iter->pNext;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt_BSFixedStringCS_int_TESObjectREFR_NoOpPreviousValueFunctor(BSTScatterTableEntry_BSFixedStringCS_int_TESObjectREFR* a_entries, unsigned int a_hash, const BSFixedStringCS& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable::BSTScatterTableKernel_SetAt_BSFixedStringCS_int_TESObjectREFR_NoOpPreviousValueFunctor(BSTScatterTableEntry_BSFixedStringCS_int_TESObjectREFR* a_entries, unsigned int auiHashValue, const BSFixedStringCS& aKey, void* const& aValue)
{
	bool inserted = false;
	if (a_entries) {
		BSTScatterTableEntry_BSFixedStringCS_int_TESObjectREFR* entry = &a_entries[auiHashValue & (m_size - 1)];
		if (!entry->pNext) {
			new (entry) BSTScatterTableEntry_BSFixedStringCS_int_TESObjectREFR(aKey, aValue, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			BSTScatterTableEntry_BSFixedStringCS_int_TESObjectREFR* found = Find(entry, aKey);
			if (found) {
				found->Value = aValue;
				inserted = true;
			} else {
				BSTScatterTableEntry_BSFixedStringCS_int_TESObjectREFR* freeEntry = BSTScatterTableKernel_GetNewEntry_BSFixedStringCS_int(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC_uint64(&hash, (unsigned long long)entry->Key.pData, 0);
					BSTScatterTableEntry_BSFixedStringCS_int_TESObjectREFR* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry_BSFixedStringCS_int(freeEntry, entry->pNext, aKey, aValue);
						entry->pNext = freeEntry;
					} else {
						BSTScatterTableEntry_BSFixedStringCS_int_TESObjectREFR* prev = home;
						while (prev->pNext != entry) {
							prev = prev->pNext;
						}
						memcpy_s(freeEntry, sizeof(BSTScatterTableEntry_BSFixedStringCS_int_TESObjectREFR), entry, sizeof(BSTScatterTableEntry_BSFixedStringCS_int_TESObjectREFR));
						prev->pNext = freeEntry;
						BSTScatterTableKernel_ConstructEntry_BSFixedStringCS_int(entry, m_eolPtr, aKey, aValue);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSFixedStringCS_int_TESObjectREFR_NoOpPreviousValueFunctor

// @f4 0x140c49e80  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSFixedStringCS_TESObjectREFR_NoOpPreviousValueFunctor {
// A pooled engine string of a second kind, one pointer wide; its copy routine (takes a reference on the pool entry)
// is not named in the symbol map, so it is bound by address.
struct BSFixedStringCS;
BSFixedStringCS* BSFixedStringCS_ctor_2(BSFixedStringCS* a_this, const BSFixedStringCS& a_other) throw();

struct BSFixedStringCS
{
	BSFixedStringCS(const BSFixedStringCS& a_other) { BSFixedStringCS_ctor_2(this, a_other); }

	const char* pData;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct BSTScatterTableEntry_BSFixedStringCS_unsigned_int_TESObjectREFR
{
	BSFixedStringCS Key;           // 00
	void* Value;                 // 08
	BSTScatterTableEntry_BSFixedStringCS_unsigned_int_TESObjectREFR* pNext;     // 10

	BSTScatterTableEntry_BSFixedStringCS_unsigned_int_TESObjectREFR(const BSFixedStringCS& a_key, void* const& a_value, BSTScatterTableEntry_BSFixedStringCS_unsigned_int_TESObjectREFR* a_next) :
		Key(a_key), Value(a_value), pNext(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC_uint64(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry_BSFixedStringCS_TESObjectREFR(BSTScatterTableEntry_BSFixedStringCS_unsigned_int_TESObjectREFR* a_entry, BSTScatterTableEntry_BSFixedStringCS_unsigned_int_TESObjectREFR* a_next, const BSFixedStringCS& a_key, void* const& a_value);

struct ScatterTable
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	BSTScatterTableEntry_BSFixedStringCS_unsigned_int_TESObjectREFR* m_eolPtr;   // 10

	BSTScatterTableEntry_BSFixedStringCS_unsigned_int_TESObjectREFR* BSTScatterTableKernel_GetNewEntry_BSFixedStringCS_TESObjectREFR(BSTScatterTableEntry_BSFixedStringCS_unsigned_int_TESObjectREFR* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	BSTScatterTableEntry_BSFixedStringCS_unsigned_int_TESObjectREFR* Find(BSTScatterTableEntry_BSFixedStringCS_unsigned_int_TESObjectREFR* a_start, const BSFixedStringCS& a_key) const
	{
		BSTScatterTableEntry_BSFixedStringCS_unsigned_int_TESObjectREFR* iter = a_start;
		do {
			if (iter->Key.pData == a_key.pData) {
				return iter;
			}
			iter = iter->pNext;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt_BSFixedStringCS_TESObjectREFR_NoOpPreviousValueFunctor(BSTScatterTableEntry_BSFixedStringCS_unsigned_int_TESObjectREFR* a_entries, unsigned int a_hash, const BSFixedStringCS& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable::BSTScatterTableKernel_SetAt_BSFixedStringCS_TESObjectREFR_NoOpPreviousValueFunctor(BSTScatterTableEntry_BSFixedStringCS_unsigned_int_TESObjectREFR* a_entries, unsigned int auiHashValue, const BSFixedStringCS& aKey, void* const& aValue)
{
	bool inserted = false;
	if (a_entries) {
		BSTScatterTableEntry_BSFixedStringCS_unsigned_int_TESObjectREFR* entry = &a_entries[auiHashValue & (m_size - 1)];
		if (!entry->pNext) {
			new (entry) BSTScatterTableEntry_BSFixedStringCS_unsigned_int_TESObjectREFR(aKey, aValue, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			BSTScatterTableEntry_BSFixedStringCS_unsigned_int_TESObjectREFR* found = Find(entry, aKey);
			if (found) {
				found->Value = aValue;
				inserted = true;
			} else {
				BSTScatterTableEntry_BSFixedStringCS_unsigned_int_TESObjectREFR* freeEntry = BSTScatterTableKernel_GetNewEntry_BSFixedStringCS_TESObjectREFR(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC_uint64(&hash, (unsigned long long)entry->Key.pData, 0);
					BSTScatterTableEntry_BSFixedStringCS_unsigned_int_TESObjectREFR* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry_BSFixedStringCS_TESObjectREFR(freeEntry, entry->pNext, aKey, aValue);
						entry->pNext = freeEntry;
					} else {
						BSTScatterTableEntry_BSFixedStringCS_unsigned_int_TESObjectREFR* prev = home;
						while (prev->pNext != entry) {
							prev = prev->pNext;
						}
						memcpy_s(freeEntry, sizeof(BSTScatterTableEntry_BSFixedStringCS_unsigned_int_TESObjectREFR), entry, sizeof(BSTScatterTableEntry_BSFixedStringCS_unsigned_int_TESObjectREFR));
						prev->pNext = freeEntry;
						BSTScatterTableKernel_ConstructEntry_BSFixedStringCS_TESObjectREFR(entry, m_eolPtr, aKey, aValue);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSFixedStringCS_TESObjectREFR_NoOpPreviousValueFunctor

// @f4 0x140c49ff0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_uint_PipboyObject_BSTScatterTableKernel {
struct Key {
    uint32_t value;
};

struct BSTScatterTableBase {
    char field_00[0x20];
    void* pTable;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_PipboyObject_NoOpPreviousValueFunctor(BSTScatterTableBase* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_uint_PipboyObject(BSTScatterTableBase* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_uint_PipboyObject_BSTScatterTableKernel(BSTScatterTableBase* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_PipboyObject_NoOpPreviousValueFunctor(object, object->pTable, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_uint_PipboyObject(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_PipboyObject_BSTScatterTableKernel

// @f4 0x140c4a080  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedStringCS_int_TESObjectREFR_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_BSFixedStringCS_int(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSFixedStringCS_int_TESObjectREFR_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSFixedStringCS_int_TESObjectREFR_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSFixedStringCS_int_TESObjectREFR_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BSFixedStringCS_int(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedStringCS_int_TESObjectREFR_BSTScatterTableKernel

// @f4 0x140c4a110  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedStringCS_uint_TESObjectREFR_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_BSFixedStringCS_TESObjectREFR(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSFixedStringCS_TESObjectREFR_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSFixedStringCS_uint_TESObjectREFR_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSFixedStringCS_TESObjectREFR_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BSFixedStringCS_TESObjectREFR(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedStringCS_uint_TESObjectREFR_BSTScatterTableKernel

// @f4 0x140c4a3b0  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_ctor_int {
void BSFixedStringCS_ctor_2(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor_int(void* apArg1, void* aKey, void* aValue)
{
    BSFixedStringCS_ctor_2(apArg1, aKey, aValue);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(aValue);
    return apArg1;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_int

// @f4 0x140c4a3e0  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSFixedStringCS_uint {
void BSFixedStringCS_ctor_2(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor_BSFixedStringCS_uint(void* apArg1, void* aKey, void* aValue)
{
    BSFixedStringCS_ctor_2(apArg1, aKey, aValue);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(aValue);
    return apArg1;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSFixedStringCS_uint

// @f4 0x140c4a430  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_int_TESObjectREFR {
void BSFixedStringCS_ctor_2(char*, void*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* BSTScatterTableEntry_ctor_int(char* self, char* apNext, void* aKey, char* aValue)
{
    BSFixedStringCS_ctor_2(self, aKey);
    char* value2 = *reinterpret_cast<char**>(aValue);
    *reinterpret_cast<char**>((self + 0x8)) = value2;
    *reinterpret_cast<char**>((self + 0x10)) = apNext;
    return self;
}
}   // namespace ns_BSTScatterTableEntry_ctor_int_TESObjectREFR

// @f4 0x140c4a470  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_BSFixedStringCS_TESObjectREFR {
void BSFixedStringCS_ctor_2(char*, void*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* BSTScatterTableEntry_ctor_BSFixedStringCS_TESObjectREFR(char* self, char* apNext, void* aKey, char* aValue)
{
    BSFixedStringCS_ctor_2(self, aKey);
    char* value2 = *reinterpret_cast<char**>(aValue);
    *reinterpret_cast<char**>((self + 0x8)) = value2;
    *reinterpret_cast<char**>((self + 0x10)) = apNext;
    return self;
}
}   // namespace ns_BSTScatterTableEntry_ctor_BSFixedStringCS_TESObjectREFR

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

// @f4 0x140c4a5e0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_PipboyObject_BSTScatterTableDefaultKVStorage {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_PipboyObject_BSTScatterTableDefaultKVStorage(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_PipboyObject_BSTScatterTableDefaultKVStorage

// @f4 0x140c4a630  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSFixedStringCS_int {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSFixedStringCS_int(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSFixedStringCS_int

// @f4 0x140c4a680  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSFixedStringCS_TESObjectREFR {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSFixedStringCS_TESObjectREFR(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSFixedStringCS_TESObjectREFR

// @f4 0x140c4a780  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_BSFixedStringCS_int {
struct Base
{
    uint64_t unk00;
};

void BSFixedStringCS_ctor_2(Base* base, void* source); // constructor

struct BSTScatterTableEntry_BSFixedStringCS_int_TESObjectREFR : Base
{
    void* Value; // 0x08
    void* pNext;  // 0x10
};

// Constructs an object in the given storage, when there is any.
void BSTScatterTableKernel_ConstructEntry_BSFixedStringCS_int(BSTScatterTableEntry_BSFixedStringCS_int_TESObjectREFR* apEntry, void* apNext, void* aKey, void* const& aValue)
{
    if (apEntry)
    {
        BSFixedStringCS_ctor_2(apEntry, aKey);
        apEntry->Value = aValue;
        apEntry->pNext = apNext;
    }
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BSFixedStringCS_int

// @f4 0x140c4a7d0  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_BSFixedStringCS_TESObjectREFR {
void BSFixedStringCS_ctor_2(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void BSTScatterTableKernel_ConstructEntry_BSFixedStringCS_TESObjectREFR(ChainTarget* apEntry, void* apNext, void* aKey, void** aValue)
{
    if (apEntry == 0)
        return;
    BSFixedStringCS_ctor_2(apEntry, aKey);
    apEntry->unk08 = *aValue;
    apEntry->pNext = apNext;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BSFixedStringCS_TESObjectREFR

// @f4 0x140c4a850  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_PipboyWorkshopData_3 {
struct BSTScatterTableEntry_unsigned_int_PipboyObject_ptr {
    uint32_t Key;
    uint32_t pad04;
    uint64_t Value;
    BSTScatterTableEntry_unsigned_int_PipboyObject_ptr* pNext;
};

struct BSTScatterTableKernel {
    uint32_t unk00;
    uint32_t uiSize;
    uint64_t m_next;
    BSTScatterTableEntry_unsigned_int_PipboyObject_ptr* pTerminator;

    BSTScatterTableEntry_unsigned_int_PipboyObject_ptr* BSTScatterTableKernel_GetAt_PipboyWorkshopData_3(BSTScatterTableEntry_unsigned_int_PipboyObject_ptr* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

BSTScatterTableEntry_unsigned_int_PipboyObject_ptr* BSTScatterTableKernel::BSTScatterTableKernel_GetAt_PipboyWorkshopData_3(BSTScatterTableEntry_unsigned_int_PipboyObject_ptr* apTable, uint32_t aHashValue, const uint32_t& aKey) const {
    BSTScatterTableEntry_unsigned_int_PipboyObject_ptr* presult = 0;
    if (apTable) {
        BSTScatterTableEntry_unsigned_int_PipboyObject_ptr* pentry = &apTable[aHashValue & (uiSize - 1)];
        if (pentry && pentry->pNext) {
            uint32_t k = aKey;
            do {
                if (pentry->Key == k) {
                    presult = pentry;
                    break;
                }
                pentry = pentry->pNext;
            } while (pentry && pentry != pTerminator);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_PipboyWorkshopData_3

// @f4 0x140c4a8b0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedStringCS_int_PipboyWorkshopData_2 {
struct BSTScatterTableKernel {
    uint32_t unk00;
    uint32_t uiSize;
    uint64_t m_next;
    TableEntry* pTerminator;

    TableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedStringCS_int_PipboyWorkshopData_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* BSTScatterTableKernel::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedStringCS_int_PipboyWorkshopData_2(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
    TableEntry* presult = 0;
    if (apTable) {
        TableEntry* pentry = &apTable[aHashValue & (uiSize - 1)];
        if (pentry && pentry->next) {
            uint64_t k = aKey;
            do {
                if (pentry->key == k) {
                    presult = pentry;
                    break;
                }
                pentry = pentry->next;
            } while (pentry && pentry != pTerminator);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedStringCS_int_PipboyWorkshopData_2

// @f4 0x140c4a910  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_PipboyWorkshopData_4 {
struct BSTScatterTableKernel {
    uint32_t unk00;
    uint32_t uiSize;
    uint64_t m_next;
    TableEntry* pTerminator;

    TableEntry* BSTScatterTableKernel_GetAt_PipboyWorkshopData_4(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* BSTScatterTableKernel::BSTScatterTableKernel_GetAt_PipboyWorkshopData_4(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
    TableEntry* presult = 0;
    if (apTable) {
        TableEntry* pentry = &apTable[aHashValue & (uiSize - 1)];
        if (pentry && pentry->next) {
            uint64_t k = aKey;
            do {
                if (pentry->key == k) {
                    presult = pentry;
                    break;
                }
                pentry = pentry->next;
            } while (pentry && pentry != pTerminator);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_PipboyWorkshopData_4

// @f4 0x140c4a970  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_uint_PipboyObject {
void BSCRC32_GenerateCRC_2(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct BSTScatterTableBase
{
    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    HashMapEntry* pTerminator;
    uint64_t unk18;
    HashMapEntry* pTable;
};

bool BSTScatterTableBase_GetAtImpl_uint_PipboyObject(const BSTScatterTableBase* a_map, const uint32_t& aKey, void*& aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, aKey, 0);

    const HashMapEntry* found = 0;
    if (a_map->pTable) {
        const HashMapEntry* entry = &a_map->pTable[hash & (a_map->uiSize - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->pTerminator);
        }
    }

    bool result = found != 0;
    if (result) {
        aValue = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_uint_PipboyObject

// @f4 0x140c4aa00  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedStringCS_int {
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

struct BSTScatterTableBase
{
    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    HashEntry* pTerminator;
    uint64_t unk18;
    HashEntry* pTable;
};

bool BSTScatterTableBase_GetAtImpl_BSFixedStringCS_int(BSTScatterTableBase* map, const layout::BSFixedStringCS* aKey, uint64_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, reinterpret_cast<uint64_t>(aKey->pData), 0);
    HashEntry* found = nullptr;
    if (map->pTable) {
        HashEntry* entry = &map->pTable[hash & (map->uiSize - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == reinterpret_cast<uint64_t>(aKey->pData)) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->pTerminator);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *aValue = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedStringCS_int

// @f4 0x140c4aaa0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedStringCS_TESObjectREFR {
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

struct BSTScatterTableBase
{
    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    HashEntry* pTerminator;
    uint64_t unk18;
    HashEntry* pTable;
};

bool BSTScatterTableBase_GetAtImpl_BSFixedStringCS_TESObjectREFR(BSTScatterTableBase* map, const layout::BSFixedStringCS* aKey, uint64_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, reinterpret_cast<uint64_t>(aKey->pData), 0);
    HashEntry* found = nullptr;
    if (map->pTable) {
        HashEntry* entry = &map->pTable[hash & (map->uiSize - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == reinterpret_cast<uint64_t>(aKey->pData)) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->pTerminator);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *aValue = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedStringCS_TESObjectREFR

// @f4 0x140c4ab40  bscore/BSTScatterTable.h:236
// BSTScatterTableEntry<uint, PipboyObject*>: one slot of the hash table.
struct UintPipboyObjectEntry {
    uint32_t Key;
    void* Value;
    UintPipboyObjectEntry* pNext;
};

// BSTScatterTableKernel for keys uint and values PipboyObject*: the counts of a hash table.
struct UintPipboyObjectEntryKernel {
    uint32_t pad00;
    uint32_t uiSize;   // a power of two
    uint32_t uiFree;
    uint32_t uiLastFree;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintPipboyObjectEntry* GetNewEntry(UintPipboyObjectEntry* apTable);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintPipboyObjectEntry* UintPipboyObjectEntryKernel::GetNewEntry(UintPipboyObjectEntry* apTable)
{
    UintPipboyObjectEntry* presult = nullptr;
    if (uiFree) {
        uint32_t mask = uiSize - 1;
        do {
            uiLastFree = (uiLastFree - 1) & mask;
            if (!apTable[uiLastFree].pNext) {
                presult = &apTable[uiLastFree];
            }
        } while (!presult);
        --uiFree;
    }
    return presult;
}

// @f4 0x140c4aba0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSFixedStringCS_int {
// BSTScatterTableEntry<BSFixedStringCS, int_(*)(TESObjectREFR&)>: one slot of the hash table.
struct BSTScatterTableEntry_BSFixedStringCS_int_TESObjectREFR {
    void* Key;
    void* Value;
    BSTScatterTableEntry_BSFixedStringCS_int_TESObjectREFR* pNext;
};

// BSTScatterTableKernel for keys BSFixedStringCS and values int_(*)(TESObjectREFR&): the counts of a hash table.
struct BSFixedStringCSInt_TESObjectREFREntryKernel {
    uint32_t pad00;
    uint32_t uiSize;   // a power of two
    uint32_t uiFree;
    uint32_t uiLastFree;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSTScatterTableEntry_BSFixedStringCS_int_TESObjectREFR* BSTScatterTableKernel(BSTScatterTableEntry_BSFixedStringCS_int_TESObjectREFR* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSTScatterTableEntry_BSFixedStringCS_int_TESObjectREFR* BSFixedStringCSInt_TESObjectREFREntryKernel::BSTScatterTableKernel(BSTScatterTableEntry_BSFixedStringCS_int_TESObjectREFR* apTable)
{
    BSTScatterTableEntry_BSFixedStringCS_int_TESObjectREFR* presult = nullptr;
    if (uiFree) {
        uint32_t mask = uiSize - 1;
        do {
            uiLastFree = (uiLastFree - 1) & mask;
            if (!apTable[uiLastFree].pNext) {
                presult = &apTable[uiLastFree];
            }
        } while (!presult);
        --uiFree;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSFixedStringCS_int

// @f4 0x140c4ac00  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSFixedStringCS_TESObjectREFR {
// BSTScatterTableEntry<BSFixedStringCS, uint_(*)(TESObjectREFR&)>: one slot of the hash table.
struct BSTScatterTableEntry_BSFixedStringCS_unsigned_int_TESObjectREFR {
    void* Key;
    void* Value;
    BSTScatterTableEntry_BSFixedStringCS_unsigned_int_TESObjectREFR* pNext;
};

// BSTScatterTableKernel for keys BSFixedStringCS and values uint_(*)(TESObjectREFR&): the counts of a hash table.
struct BSFixedStringCSUint_TESObjectREFREntryKernel {
    uint32_t pad00;
    uint32_t uiSize;   // a power of two
    uint32_t uiFree;
    uint32_t uiLastFree;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSTScatterTableEntry_BSFixedStringCS_unsigned_int_TESObjectREFR* BSTScatterTableKernel(BSTScatterTableEntry_BSFixedStringCS_unsigned_int_TESObjectREFR* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSTScatterTableEntry_BSFixedStringCS_unsigned_int_TESObjectREFR* BSFixedStringCSUint_TESObjectREFREntryKernel::BSTScatterTableKernel(BSTScatterTableEntry_BSFixedStringCS_unsigned_int_TESObjectREFR* apTable)
{
    BSTScatterTableEntry_BSFixedStringCS_unsigned_int_TESObjectREFR* presult = nullptr;
    if (uiFree) {
        uint32_t mask = uiSize - 1;
        do {
            uiLastFree = (uiLastFree - 1) & mask;
            if (!apTable[uiLastFree].pNext) {
                presult = &apTable[uiLastFree];
            }
        } while (!presult);
        --uiFree;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSFixedStringCS_TESObjectREFR

// @f4 0x140c4ac60  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_BSFixedStringCS_Hash {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_BSFixedStringCS_Hash(Context* context, Key** aKey)
{
    Handle handle;
    BSCRC32_GenerateCRC_uint64(&handle, *aKey, 0);
    return handle.value;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_BSFixedStringCS_Hash

// @f4 0x140c4ae00  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_uint_PipboyObject {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);

struct BSTScatterTableEntry_unsigned_int_PipboyObject_ptr
{
    unsigned int Key;
    unsigned int pad04;
    void* Value;
    BSTScatterTableEntry_unsigned_int_PipboyObject_ptr* pNext;
};

struct Table_BSTScatterTableBase_Rehash_uint_PipboyObject
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    BSTScatterTableEntry_unsigned_int_PipboyObject_ptr* entries;
};

void BSTScatterTableKernel_SetAt_PipboyObject_BSTScatterTableHeapAllocator(Table_BSTScatterTableBase_Rehash_uint_PipboyObject* table, BSTScatterTableEntry_unsigned_int_PipboyObject_ptr* entries, unsigned int hash, BSTScatterTableEntry_unsigned_int_PipboyObject_ptr* source);

void BSTScatterTableBase_Rehash_uint_PipboyObject(Table_BSTScatterTableBase_Rehash_uint_PipboyObject* table)
{
    unsigned int uioldsize = table->capacity;
    BSTScatterTableEntry_unsigned_int_PipboyObject_ptr* poldTable = table->entries;
    unsigned int uinewsize = uioldsize ? uioldsize * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    BSTScatterTableEntry_unsigned_int_PipboyObject_ptr* entries = (BSTScatterTableEntry_unsigned_int_PipboyObject_ptr*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)uinewsize * sizeof(BSTScatterTableEntry_unsigned_int_PipboyObject_ptr), 0, false);
    table->capacity = uinewsize;
    table->freeCount = uinewsize;
    table->entries = entries;
    table->freeIndex = uinewsize;

    if (entries)
    {
        for (unsigned int n = uinewsize; n; --n)
        {
            entries->pNext = 0;
            ++entries;
        }
    }

    if (poldTable)
    {
        BSTScatterTableEntry_unsigned_int_PipboyObject_ptr* pentry = poldTable;
        while (uioldsize)
        {
            --uioldsize;
            if (pentry->pNext)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_2(&hash, pentry->Key, 0);
                BSTScatterTableKernel_SetAt_PipboyObject_BSTScatterTableHeapAllocator(table, table->entries, hash, pentry);
            }
            ++pentry;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_uint_PipboyObject

// @f4 0x140c4af10  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSFixedStringCS_int {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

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

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_BSFixedStringCS_int_TESObjectREFR_BSTScatterTableHeapAllocator(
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
    void BSTScatterTableBase_Rehash_BSFixedStringCS_int();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_BSFixedStringCS_int() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* poldTable = entries;
    uint32_t uinewsize = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(uinewsize) * sizeof(ScatterEntry),
            0,
            false));
    capacity = uinewsize;
    freeCount = uinewsize;
    entries = newEntries;
    lastFree = uinewsize;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = uinewsize; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (poldTable) {
        ScatterEntry* pentry = poldTable;
        uint32_t uioldsize = oldCapacity;
        while (uioldsize != 0) {
            --uioldsize;
            if (pentry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, pentry->key, 0);
                BSTScatterTableKernel_SetAt_BSFixedStringCS_int_TESObjectREFR_BSTScatterTableHeapAllocator(this, entries, hash, pentry);
            }
            ++pentry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSFixedStringCS_int

// @f4 0x140c4b020  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSFixedStringCS_TESObjectREFR {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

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

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_BSFixedStringCS_TESObjectREFR_BSTScatterTableHeapAllocator(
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
    void BSTScatterTableBase_Rehash_BSFixedStringCS_TESObjectREFR();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_BSFixedStringCS_TESObjectREFR() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* poldTable = entries;
    uint32_t uinewsize = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(uinewsize) * sizeof(ScatterEntry),
            0,
            false));
    capacity = uinewsize;
    freeCount = uinewsize;
    entries = newEntries;
    lastFree = uinewsize;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = uinewsize; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (poldTable) {
        ScatterEntry* pentry = poldTable;
        uint32_t uioldsize = oldCapacity;
        while (uioldsize != 0) {
            --uioldsize;
            if (pentry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, pentry->key, 0);
                BSTScatterTableKernel_SetAt_BSFixedStringCS_TESObjectREFR_BSTScatterTableHeapAllocator(this, entries, hash, pentry);
            }
            ++pentry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSFixedStringCS_TESObjectREFR

// @f4 0x140c4b160  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_PipboyObject_BSTScatterTableHeapAllocator {

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_uint_PipboyObject(BSTScatterTableKernel* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_PipboyObject_BSTScatterTableHeapAllocator(BSTScatterTableKernel* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->next) {
            memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
            phead->next = table->pTerminator;
            --table->uiFree;
            inserted = true;
        } else {
            ScatterEntry* pentry = BSTScatterTableKernel_GetNewEntry_uint_PipboyObject(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, phead->key, 0);
            ScatterEntry* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
            if (phead == pcoll) {
                memcpy_s(pentry, sizeof(*pentry), apEntry, sizeof(*apEntry));
                pentry->next = phead->next;
                phead->next = pentry;
            } else {
                while (pcoll->next != phead) {
                    pcoll = pcoll->next;
                }
                memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                pcoll->next = pentry;
                memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
                phead->next = table->pTerminator;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_PipboyObject_BSTScatterTableHeapAllocator

// @f4 0x140c4b2b0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSFixedStringCS_int_TESObjectREFR_BSTScatterTableHeapAllocator {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t Key;
        uint64_t Value;
        Entry* pNext;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_BSFixedStringCS_int_TESObjectREFR_BSTScatterTableHeapAllocator(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry_BSFixedStringCS_int(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_BSFixedStringCS_int_TESObjectREFR_BSTScatterTableHeapAllocator(Entry* entries, uint32_t auiHashValue, const Entry* apEntry) {
    bool result = false;
    if (entries) {
        Entry* phead = &entries[auiHashValue & (capacity - 1)];
        if (!phead->pNext) {
            memcpy_s(phead, sizeof(Entry), apEntry, sizeof(Entry));
            phead->pNext = sentinel;
            --freeCount;
        } else {
            Entry* pentry = BSTScatterTableKernel_GetNewEntry_BSFixedStringCS_int(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC_uint64(&existingHash, phead->Key, 0);
            Entry* pcoll = &entries[existingHash & (capacity - 1)];
            if (phead == pcoll) {
                memcpy_s(pentry, sizeof(Entry), apEntry, sizeof(Entry));
                pentry->pNext = phead->pNext;
                phead->pNext = pentry;
            } else {
                while (pcoll->pNext != phead) {
                    pcoll = pcoll->pNext;
                }
                memcpy_s(pentry, sizeof(Entry), phead, sizeof(Entry));
                pcoll->pNext = pentry;
                memcpy_s(phead, sizeof(Entry), apEntry, sizeof(Entry));
                phead->pNext = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSFixedStringCS_int_TESObjectREFR_BSTScatterTableHeapAllocator

// @f4 0x140c4b400  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSFixedStringCS_TESObjectREFR_BSTScatterTableHeapAllocator {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t Key;
        uint64_t Value;
        Entry* pNext;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_BSFixedStringCS_TESObjectREFR_BSTScatterTableHeapAllocator(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry_BSFixedStringCS_TESObjectREFR(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_BSFixedStringCS_TESObjectREFR_BSTScatterTableHeapAllocator(Entry* entries, uint32_t auiHashValue, const Entry* apEntry) {
    bool result = false;
    if (entries) {
        Entry* phead = &entries[auiHashValue & (capacity - 1)];
        if (!phead->pNext) {
            memcpy_s(phead, sizeof(Entry), apEntry, sizeof(Entry));
            phead->pNext = sentinel;
            --freeCount;
        } else {
            Entry* pentry = BSTScatterTableKernel_GetNewEntry_BSFixedStringCS_TESObjectREFR(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC_uint64(&existingHash, phead->Key, 0);
            Entry* pcoll = &entries[existingHash & (capacity - 1)];
            if (phead == pcoll) {
                memcpy_s(pentry, sizeof(Entry), apEntry, sizeof(Entry));
                pentry->pNext = phead->pNext;
                phead->pNext = pentry;
            } else {
                while (pcoll->pNext != phead) {
                    pcoll = pcoll->pNext;
                }
                memcpy_s(pentry, sizeof(Entry), phead, sizeof(Entry));
                pcoll->pNext = pentry;
                memcpy_s(phead, sizeof(Entry), apEntry, sizeof(Entry));
                phead->pNext = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSFixedStringCS_TESObjectREFR_BSTScatterTableHeapAllocator

// @f4 0x140c4b550  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_uint_PipboyObject_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_PipboyObject_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_uint_PipboyObject(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_uint_PipboyObject_BSTScatterTableHeapAllocator(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_PipboyObject_NoOpPreviousValueFunctor(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_uint_PipboyObject(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_PipboyObject_BSTScatterTableHeapAllocator

// @f4 0x140c4b5e0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedStringCS_int_TESObjectREFR_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSFixedStringCS_int_TESObjectREFR_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BSFixedStringCS_int(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSFixedStringCS_int_TESObjectREFR_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSFixedStringCS_int_TESObjectREFR_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BSFixedStringCS_int(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedStringCS_int_TESObjectREFR_BSTScatterTableHeapAllocator

// @f4 0x140c4b670  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedStringCS_uint_TESObjectREFR_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSFixedStringCS_TESObjectREFR_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BSFixedStringCS_TESObjectREFR(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSFixedStringCS_uint_TESObjectREFR_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSFixedStringCS_TESObjectREFR_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BSFixedStringCS_TESObjectREFR(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedStringCS_uint_TESObjectREFR_BSTScatterTableHeapAllocator

// @f4 0x142a93b40  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyWorkshopData {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyWorkshopData();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyWorkshopData() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyWorkshopData);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyWorkshopData

// @f4 0x142a93b70  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_PipboyWorkshopData()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a93b80  game/interface/PipboyWorkshopData.cpp:19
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

// @f4 0x142a93be0  game/interface/PipboyWorkshopData.cpp:21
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

// @f4 0x142a93c10  game/interface/PipboyWorkshopData.cpp:18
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

// @f4 0x142a93c40  game/interface/PipboyWorkshopData.cpp:17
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

// @f4 0x142a93c70  game/interface/PipboyWorkshopData.cpp:15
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

// @f4 0x142a93ca0  game/interface/PipboyWorkshopData.cpp:16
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

// @f4 0x142a93cd0  game/interface/PipboyWorkshopData.cpp:20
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

// @f4 0x142a93d00  bscore/bscoremath.h:47
namespace ns_init_DEG_15_PipboyWorkshopData {
extern float DEG_1_PipboyWorkshopData;
extern float DEG_15_PipboyWorkshopData;

void init_DEG_15_PipboyWorkshopData()
{
	DEG_15_PipboyWorkshopData = 15.0f * DEG_1_PipboyWorkshopData;
}
}   // namespace ns_init_DEG_15_PipboyWorkshopData

// @f4 0x142a93d20  bscore/bscoremath.h:44
namespace ns_init_DEG_1_PipboyWorkshopData {
extern float DEG_TO_RAD_PipboyWorkshopData;
extern float DEG_1_PipboyWorkshopData;

void init_DEG_1_PipboyWorkshopData()
{
    DEG_1_PipboyWorkshopData = DEG_TO_RAD_PipboyWorkshopData;
}
}   // namespace ns_init_DEG_1_PipboyWorkshopData

// @f4 0x142a93d40  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_PipboyWorkshopData[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_PipboyWorkshopData()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_PipboyWorkshopData, 0);
}

// @f4 0x142a93d50  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_PipboyWorkshopData {
extern float fHk2BSScaleSC_PipboyWorkshopData;
extern float fBS2HkScaleSC_PipboyWorkshopData;

void init_bhkConvert_fBS2HkScaleSC_PipboyWorkshopData()
{
    fBS2HkScaleSC_PipboyWorkshopData = 1.0f / fHk2BSScaleSC_PipboyWorkshopData;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_PipboyWorkshopData

// @f4 0x142a93d70  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyWorkshopData {
extern float DEG_15_PipboyWorkshopData;
extern float fMaxAngleToConsiderForwardC_PipboyWorkshopData;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyWorkshopData()
{
    fMaxAngleToConsiderForwardC_PipboyWorkshopData = DEG_15_PipboyWorkshopData;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyWorkshopData

// @f4 0x142a93d90  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_PipboyWorkshopData {
extern float DEG_1_PipboyWorkshopData;
extern float fSmallAngleS_PipboyWorkshopData;

void init_Movement_Constants_fSmallAngleS_PipboyWorkshopData()
{
    fSmallAngleS_PipboyWorkshopData = DEG_1_PipboyWorkshopData;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_PipboyWorkshopData

// @f4 0x142a93db0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PipboyWorkshopData {
extern float DEG_1_PipboyWorkshopData;
extern float fSmallAngleSpeedS_PipboyWorkshopData;

void init_Movement_Constants_fSmallAngleSpeedS_PipboyWorkshopData()
{
    fSmallAngleSpeedS_PipboyWorkshopData = DEG_1_PipboyWorkshopData;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PipboyWorkshopData

// @f4 0x142a93dd0  bshavok/bhkconvert.h:61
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

// @f4 0x142a93e00  bshavok/bhkconvert.h:55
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
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long references;
};

struct ReferenceEntry
{
    NiRefObject* object;
    uint64_t entryState;
};

extern ReferenceEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyWorkshopData()
{
    int32_t index = 0x1fffff;
    ReferenceEntry* cursor = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    do
    {
        NiRefObject* object = (--cursor)->object;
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
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'PipboyWorkshopData::MapMarkerIDKeySC'

extern char PipboyWorkshopData_MapMarkerIDKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyWorkshopData_MapMarkerIDKeySC() { BSFixedString_dtor(&PipboyWorkshopData_MapMarkerIDKeySC); }
}   // namespace ns_atexit_PipboyWorkshopData_MapMarkerIDKeySC

// @f4 0x142bd45c0
namespace ns_atexit_PipboyWorkshopData_OwnedKeySC {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'PipboyWorkshopData::OwnedKeySC'

extern char PipboyWorkshopData_OwnedKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyWorkshopData_OwnedKeySC() { BSFixedString_dtor(&PipboyWorkshopData_OwnedKeySC); }
}   // namespace ns_atexit_PipboyWorkshopData_OwnedKeySC

// @f4 0x142bd45d0
namespace ns_atexit_PipboyWorkshopData_RaiderKeySC {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'PipboyWorkshopData::RaiderKeySC'

extern char PipboyWorkshopData_RaiderKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyWorkshopData_RaiderKeySC() { BSFixedString_dtor(&PipboyWorkshopData_RaiderKeySC); }
}   // namespace ns_atexit_PipboyWorkshopData_RaiderKeySC

// @f4 0x142bd45e0
namespace ns_atexit_PipboyWorkshopData_RatingKeySC {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'PipboyWorkshopData::RatingKeySC'

extern char PipboyWorkshopData_RatingKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyWorkshopData_RatingKeySC() { BSFixedString_dtor(&PipboyWorkshopData_RatingKeySC); }
}   // namespace ns_atexit_PipboyWorkshopData_RatingKeySC

// @f4 0x142bd45f0
namespace ns_atexit_PipboyWorkshopData_TextKeySC {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'PipboyWorkshopData::TextKeySC'

extern char PipboyWorkshopData_TextKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyWorkshopData_TextKeySC() { BSFixedString_dtor(&PipboyWorkshopData_TextKeySC); }
}   // namespace ns_atexit_PipboyWorkshopData_TextKeySC

// @f4 0x142bd4600
namespace ns_atexit_PipboyWorkshopData_ValueKeySC {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'PipboyWorkshopData::ValueKeySC'

extern char PipboyWorkshopData_ValueKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyWorkshopData_ValueKeySC() { BSFixedString_dtor(&PipboyWorkshopData_ValueKeySC); }
}   // namespace ns_atexit_PipboyWorkshopData_ValueKeySC

// @f4 0x142bd4610
namespace ns_atexit_PipboyWorkshopData_WorkshopDataListKeySC {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'PipboyWorkshopData::WorkshopDataListKeySC'

extern char PipboyWorkshopData_WorkshopDataListKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyWorkshopData_WorkshopDataListKeySC() { BSFixedString_dtor(&PipboyWorkshopData_WorkshopDataListKeySC); }
}   // namespace ns_atexit_PipboyWorkshopData_WorkshopDataListKeySC
