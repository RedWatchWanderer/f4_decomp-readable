// Functions of game/interface/PipboyWorkshopData in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRINGCS_COMPARE_SPECIAL_MEMBERS
#define BSFIXEDSTRINGCS_SPECIAL_MEMBERS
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
#include "types/BSFixedStringCS.h"
#include "TESObjectREFR.h"
#include "BSTScatterTable.h"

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
template bool BSTDefaultScatterTable<BSFixedStringCS, int (__cdecl*)(TESObjectREFR const&)>::TableKernel::GetAt(const BSTDefaultScatterTable<BSFixedStringCS, int (__cdecl*)(TESObjectREFR const&)>::TableEntry*, unsigned int, const BSFixedStringCS&, int (*&)(const TESObjectREFR&)) const;

// @f4 0x140c49ac0  bscore/BSTScatterTable.h:342
template bool BSTDefaultScatterTable<BSFixedStringCS, unsigned int (__cdecl*)(TESObjectREFR const&)>::TableKernel::GetAt(const BSTDefaultScatterTable<BSFixedStringCS, unsigned int (__cdecl*)(TESObjectREFR const&)>::TableEntry*, unsigned int, const BSFixedStringCS&, unsigned int (*&)(const TESObjectREFR&)) const;

// @f4 0x140c49b30  bscore/BSTScatterTable.h:342
class PipboyObject;
template bool BSTDefaultScatterTable<unsigned int, PipboyObject*>::TableKernel::GetAt(const BSTDefaultScatterTable<unsigned int, PipboyObject*>::TableEntry*, unsigned int, const unsigned int&, PipboyObject*&) const;

// @f4 0x140c49ba0  bscore/BSTScatterTable.h:438
class PipboyObject;
template bool BSTDefaultScatterTable<unsigned int, PipboyObject*>::TableKernel::SetAt(BSTDefaultScatterTable<unsigned int, PipboyObject*>::TableEntry*, unsigned int, const unsigned int&, PipboyObject* const&, BSTDefaultScatterTable<unsigned int, PipboyObject*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x140c49d10  bscore/BSTScatterTable.h:438
template bool BSTDefaultScatterTable<BSFixedStringCS, int (__cdecl*)(TESObjectREFR const&)>::TableKernel::SetAt(BSTDefaultScatterTable<BSFixedStringCS, int (__cdecl*)(TESObjectREFR const&)>::TableEntry*, unsigned int, const BSFixedStringCS&, int (* const&)(const TESObjectREFR&), BSTDefaultScatterTable<BSFixedStringCS, int (__cdecl*)(TESObjectREFR const&)>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x140c49e80  bscore/BSTScatterTable.h:438
template bool BSTDefaultScatterTable<BSFixedStringCS, unsigned int (__cdecl*)(TESObjectREFR const&)>::TableKernel::SetAt(BSTDefaultScatterTable<BSFixedStringCS, unsigned int (__cdecl*)(TESObjectREFR const&)>::TableEntry*, unsigned int, const BSFixedStringCS&, unsigned int (* const&)(const TESObjectREFR&), BSTDefaultScatterTable<BSFixedStringCS, unsigned int (__cdecl*)(TESObjectREFR const&)>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x140c49ff0  bscore/BSTScatterTable.h:1058
class PipboyObject;
template bool BSTDefaultScatterTable<unsigned int, PipboyObject*>::TableBase::SetAtImpl(const unsigned int&, PipboyObject* const&, BSTDefaultScatterTable<unsigned int, PipboyObject*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x140c4a080  bscore/BSTScatterTable.h:1058
template bool BSTDefaultScatterTable<BSFixedStringCS, int (__cdecl*)(TESObjectREFR const&)>::TableBase::SetAtImpl(const BSFixedStringCS&, int (* const&)(const TESObjectREFR&), BSTDefaultScatterTable<BSFixedStringCS, int (__cdecl*)(TESObjectREFR const&)>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x140c4a110  bscore/BSTScatterTable.h:1058
template bool BSTDefaultScatterTable<BSFixedStringCS, unsigned int (__cdecl*)(TESObjectREFR const&)>::TableBase::SetAtImpl(const BSFixedStringCS&, unsigned int (* const&)(const TESObjectREFR&), BSTDefaultScatterTable<BSFixedStringCS, unsigned int (__cdecl*)(TESObjectREFR const&)>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x140c4a3b0  bscore/BSTScatterTable.h:1611
template BSTScatterTableDefaultKVStorage<BSFixedStringCS, int (__cdecl*)(TESObjectREFR const&)>::BSTScatterTableDefaultKVStorage(const BSFixedStringCS&, int (* const&)(const TESObjectREFR&));

// @f4 0x140c4a3e0  bscore/BSTScatterTable.h:1611
template BSTScatterTableDefaultKVStorage<BSFixedStringCS, unsigned int (__cdecl*)(TESObjectREFR const&)>::BSTScatterTableDefaultKVStorage(const BSFixedStringCS&, unsigned int (* const&)(const TESObjectREFR&));

// @f4 0x140c4a430  bscore/BSTScatterTable.h:70
template BSTScatterTableEntry<BSFixedStringCS, int (__cdecl*)(TESObjectREFR const&), BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry*, const BSFixedStringCS&, int (* const&)(const TESObjectREFR&));

// @f4 0x140c4a470  bscore/BSTScatterTable.h:70
template BSTScatterTableEntry<BSFixedStringCS, unsigned int (__cdecl*)(TESObjectREFR const&), BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry*, const BSFixedStringCS&, unsigned int (* const&)(const TESObjectREFR&));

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
class PipboyObject;
template BSTScatterTableEntry<unsigned int, PipboyObject*, BSTScatterTableDefaultKVStorage>* BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, PipboyObject*, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;

// @f4 0x140c4a630  bscore/BSTScatterTable.h:1665
class BSFixedStringCS;
class TESObjectREFR;
template BSTScatterTableEntry<BSFixedStringCS, int (__cdecl*)(TESObjectREFR const&), BSTScatterTableDefaultKVStorage>* BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, int (__cdecl*)(TESObjectREFR const&), BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;

// @f4 0x140c4a680  bscore/BSTScatterTable.h:1665
class BSFixedStringCS;
class TESObjectREFR;
template BSTScatterTableEntry<BSFixedStringCS, unsigned int (__cdecl*)(TESObjectREFR const&), BSTScatterTableDefaultKVStorage>* BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, unsigned int (__cdecl*)(TESObjectREFR const&), BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;

// @f4 0x140c4a780  bscore/BSTScatterTable.h:209
template void BSTDefaultScatterTable<BSFixedStringCS, int (__cdecl*)(TESObjectREFR const&)>::TableKernel::ConstructEntry(BSTDefaultScatterTable<BSFixedStringCS, int (__cdecl*)(TESObjectREFR const&)>::TableEntry*, BSTDefaultScatterTable<BSFixedStringCS, int (__cdecl*)(TESObjectREFR const&)>::TableEntry*, const BSFixedStringCS&, int (* const&)(const TESObjectREFR&));

// @f4 0x140c4a7d0  bscore/BSTScatterTable.h:209
template void BSTDefaultScatterTable<BSFixedStringCS, unsigned int (__cdecl*)(TESObjectREFR const&)>::TableKernel::ConstructEntry(BSTDefaultScatterTable<BSFixedStringCS, unsigned int (__cdecl*)(TESObjectREFR const&)>::TableEntry*, BSTDefaultScatterTable<BSFixedStringCS, unsigned int (__cdecl*)(TESObjectREFR const&)>::TableEntry*, const BSFixedStringCS&, unsigned int (* const&)(const TESObjectREFR&));

// @f4 0x140c4a850  bscore/BSTScatterTable.h:301
class PipboyObject;
template const BSTDefaultScatterTable<unsigned int, PipboyObject*>::TableEntry* BSTDefaultScatterTable<unsigned int, PipboyObject*>::TableKernel::GetAt(const BSTDefaultScatterTable<unsigned int, PipboyObject*>::TableEntry*, unsigned int, const unsigned int&) const;

// @f4 0x140c4a8b0  bscore/BSTScatterTable.h:301
template const BSTDefaultScatterTable<BSFixedStringCS, int (__cdecl*)(TESObjectREFR const&)>::TableEntry* BSTDefaultScatterTable<BSFixedStringCS, int (__cdecl*)(TESObjectREFR const&)>::TableKernel::GetAt(const BSTDefaultScatterTable<BSFixedStringCS, int (__cdecl*)(TESObjectREFR const&)>::TableEntry*, unsigned int, const BSFixedStringCS&) const;

// @f4 0x140c4a910  bscore/BSTScatterTable.h:301
template const BSTDefaultScatterTable<BSFixedStringCS, unsigned int (__cdecl*)(TESObjectREFR const&)>::TableEntry* BSTDefaultScatterTable<BSFixedStringCS, unsigned int (__cdecl*)(TESObjectREFR const&)>::TableKernel::GetAt(const BSTDefaultScatterTable<BSFixedStringCS, unsigned int (__cdecl*)(TESObjectREFR const&)>::TableEntry*, unsigned int, const BSFixedStringCS&) const;

// @f4 0x140c4a970  bscore/BSTScatterTable.h:1133
class PipboyObject;
template bool BSTDefaultScatterTable<unsigned int, PipboyObject*>::TableBase::GetAtImpl(const unsigned int&, PipboyObject*&) const;

// @f4 0x140c4aa00  bscore/BSTScatterTable.h:1133
template bool BSTDefaultScatterTable<BSFixedStringCS, int (__cdecl*)(TESObjectREFR const&)>::TableBase::GetAtImpl(const BSFixedStringCS&, int (*&)(const TESObjectREFR&)) const;

// @f4 0x140c4aaa0  bscore/BSTScatterTable.h:1133
template bool BSTDefaultScatterTable<BSFixedStringCS, unsigned int (__cdecl*)(TESObjectREFR const&)>::TableBase::GetAtImpl(const BSFixedStringCS&, unsigned int (*&)(const TESObjectREFR&)) const;

// @f4 0x140c4ab40  bscore/BSTScatterTable.h:236
class PipboyObject;
template BSTDefaultScatterTable<unsigned int, PipboyObject*>::TableEntry* BSTDefaultScatterTable<unsigned int, PipboyObject*>::TableKernel::GetNewEntry(BSTDefaultScatterTable<unsigned int, PipboyObject*>::TableEntry*);

// @f4 0x140c4aba0  bscore/BSTScatterTable.h:236
template BSTDefaultScatterTable<BSFixedStringCS, int (__cdecl*)(TESObjectREFR const&)>::TableEntry* BSTDefaultScatterTable<BSFixedStringCS, int (__cdecl*)(TESObjectREFR const&)>::TableKernel::GetNewEntry(BSTDefaultScatterTable<BSFixedStringCS, int (__cdecl*)(TESObjectREFR const&)>::TableEntry*);

// @f4 0x140c4ac00  bscore/BSTScatterTable.h:236
template BSTDefaultScatterTable<BSFixedStringCS, unsigned int (__cdecl*)(TESObjectREFR const&)>::TableEntry* BSTDefaultScatterTable<BSFixedStringCS, unsigned int (__cdecl*)(TESObjectREFR const&)>::TableKernel::GetNewEntry(BSTDefaultScatterTable<BSFixedStringCS, unsigned int (__cdecl*)(TESObjectREFR const&)>::TableEntry*);

// @f4 0x140c4ac60  bscore/BSTScatterTable.h:1634
template unsigned int BSTScatterTableDefaultHashPolicy<BSFixedStringCS>::Hash(const BSFixedStringCS&) const;

// @f4 0x140c4ae00  bscore/BSTScatterTable.h:916
class PipboyObject;
template void BSTDefaultScatterTable<unsigned int, PipboyObject*>::TableBase::Rehash();

// @f4 0x140c4af10  bscore/BSTScatterTable.h:916
template void BSTDefaultScatterTable<BSFixedStringCS, int (__cdecl*)(TESObjectREFR const&)>::TableBase::Rehash();

// @f4 0x140c4b020  bscore/BSTScatterTable.h:916
template void BSTDefaultScatterTable<BSFixedStringCS, unsigned int (__cdecl*)(TESObjectREFR const&)>::TableBase::Rehash();

// @f4 0x140c4b160  bscore/BSTScatterTable.h:370
class PipboyObject;
template bool BSTDefaultScatterTable<unsigned int, PipboyObject*>::TableKernel::SetAt(BSTDefaultScatterTable<unsigned int, PipboyObject*>::TableEntry*, unsigned int, BSTDefaultScatterTable<unsigned int, PipboyObject*>::TableEntry*);

// @f4 0x140c4b2b0  bscore/BSTScatterTable.h:370
template bool BSTDefaultScatterTable<BSFixedStringCS, int (__cdecl*)(TESObjectREFR const&)>::TableKernel::SetAt(BSTDefaultScatterTable<BSFixedStringCS, int (__cdecl*)(TESObjectREFR const&)>::TableEntry*, unsigned int, BSTDefaultScatterTable<BSFixedStringCS, int (__cdecl*)(TESObjectREFR const&)>::TableEntry*);

// @f4 0x140c4b400  bscore/BSTScatterTable.h:370
template bool BSTDefaultScatterTable<BSFixedStringCS, unsigned int (__cdecl*)(TESObjectREFR const&)>::TableKernel::SetAt(BSTDefaultScatterTable<BSFixedStringCS, unsigned int (__cdecl*)(TESObjectREFR const&)>::TableEntry*, unsigned int, BSTDefaultScatterTable<BSFixedStringCS, unsigned int (__cdecl*)(TESObjectREFR const&)>::TableEntry*);

// @f4 0x140c4b550  bscore/BSTScatterTable.h:1077
class PipboyObject;
template bool BSTDefaultScatterTable<unsigned int, PipboyObject*>::TableBase::SetAtImpl(const unsigned int&, PipboyObject* const&);

// @f4 0x140c4b5e0  bscore/BSTScatterTable.h:1077
template bool BSTDefaultScatterTable<BSFixedStringCS, int (__cdecl*)(TESObjectREFR const&)>::TableBase::SetAtImpl(const BSFixedStringCS&, int (* const&)(const TESObjectREFR&));

// @f4 0x140c4b670  bscore/BSTScatterTable.h:1077
template bool BSTDefaultScatterTable<BSFixedStringCS, unsigned int (__cdecl*)(TESObjectREFR const&)>::TableBase::SetAtImpl(const BSFixedStringCS&, unsigned int (* const&)(const TESObjectREFR&));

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
