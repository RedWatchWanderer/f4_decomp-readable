// Functions of game/script/eventhandlers/BGSGameScriptCombatEventHandler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>
#include <new>

// @f4 0x141303580
namespace ns_BSTHashMapBase_QSize_RadiationDamageRegistrationList {
struct BSTHashMapBase_QSize_RadiationDamageRegistrationList_Range {
    uint8_t base[0xc];
    int32_t end;
    int32_t start;
};

// Returns the length of the range (end minus start).
int32_t BSTHashMapBase_QSize_RadiationDamageRegistrationList(BSTHashMapBase_QSize_RadiationDamageRegistrationList_Range* range)
{
    return range->end - range->start;
}
}   // namespace ns_BSTHashMapBase_QSize_RadiationDamageRegistrationList

// @f4 0x141303590
namespace ns_BSTSetBase_QSize_BSTSmartPointer {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int BSTSetBase_QSize_BSTSmartPointer(Obj* self) { return self->m_a - self->m_b; }
}   // namespace ns_BSTSetBase_QSize_BSTSmartPointer

// @f4 0x1413035a0
namespace ns_BSTScatterTableBase_QSizeImpl_Object_BSTSetKeyValuePolicy {
struct Record
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl_Object_BSTSetKeyValuePolicy(const Record* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_Object_BSTSetKeyValuePolicy

// @f4 0x1413035b0
namespace ns_BSTScatterTableBase_QSizeImpl_HitFilterSet {
struct Record
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl_HitFilterSet(const Record* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_HitFilterSet

// @f4 0x1413035c0
namespace ns_BSTScatterTableBase_QSizeImpl_MagicEffectApplyFilterSet {
struct Record
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl_MagicEffectApplyFilterSet(const Record* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_MagicEffectApplyFilterSet

// @f4 0x1413035d0
namespace ns_BSTScatterTableBase_QSizeImpl_HitRegistrationList {
struct Record
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl_HitRegistrationList(const Record* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_HitRegistrationList

// @f4 0x1413035e0
namespace ns_BSTScatterTableBase_QSizeImpl_MagicEffectApplyRegistrationList {
struct Record
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl_MagicEffectApplyRegistrationList(const Record* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_MagicEffectApplyRegistrationList

// @f4 0x1413035f0
namespace ns_BSTScatterTableBase_QSizeImpl_RadiationDamageRegistrationList {
struct Record
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl_RadiationDamageRegistrationList(const Record* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_RadiationDamageRegistrationList

// @f4 0x141303600
namespace ns_BSTScatterTableKernel_QTerminatorAddr_Object_BSTSetKeyValuePolicy {
extern char BSTScatterTableKernel_deadbeef_Object_BSTSetKeyValuePolicy;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_Object_BSTSetKeyValuePolicy() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_Object_BSTSetKeyValuePolicy() const
{
    return &BSTScatterTableKernel_deadbeef_Object_BSTSetKeyValuePolicy;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_Object_BSTSetKeyValuePolicy

// @f4 0x141303610
namespace ns_BSTScatterTableKernel_QTerminatorAddr_HitFilterSet {
extern char BSTScatterTableKernel_deadbeef_HitFilterSet;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_HitFilterSet() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_HitFilterSet() const
{
    return &BSTScatterTableKernel_deadbeef_HitFilterSet;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_HitFilterSet

// @f4 0x141303620
namespace ns_BSTScatterTableKernel_QTerminatorAddr_MagicEffectApplyFilterSet {
extern char BSTScatterTableKernel_deadbeef_MagicEffectApplyFilterSet;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_MagicEffectApplyFilterSet() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_MagicEffectApplyFilterSet() const
{
    return &BSTScatterTableKernel_deadbeef_MagicEffectApplyFilterSet;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_MagicEffectApplyFilterSet

// @f4 0x141303630
namespace ns_BSTScatterTableKernel_QTerminatorAddr_HitRegistrationList {
extern char BSTScatterTableKernel_deadbeef_HitRegistrationList;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_HitRegistrationList() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_HitRegistrationList() const
{
    return &BSTScatterTableKernel_deadbeef_HitRegistrationList;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_HitRegistrationList

// @f4 0x141303640
namespace ns_BSTScatterTableKernel_QTerminatorAddr_MagicEffectApplyRegistrationList {
extern char BSTScatterTableKernel_deadbeef_MagicEffectApplyRegistrationList;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_MagicEffectApplyRegistrationList() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_MagicEffectApplyRegistrationList() const
{
    return &BSTScatterTableKernel_deadbeef_MagicEffectApplyRegistrationList;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_MagicEffectApplyRegistrationList

// @f4 0x141303650
namespace ns_BSTScatterTableKernel_QTerminatorAddr_RadiationDamageRegistrationList {
extern char BSTScatterTableKernel_deadbeef_RadiationDamageRegistrationList;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_RadiationDamageRegistrationList() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_RadiationDamageRegistrationList() const
{
    return &BSTScatterTableKernel_deadbeef_RadiationDamageRegistrationList;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_RadiationDamageRegistrationList

// @f4 0x141303660
namespace ns_BSScript_TypeTraits_BGSProjectile_QTypeInfo {
extern "C" uint64_t* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* BSScript_TypeTraits_BGSProjectile_QTypeInfo(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 51, &p)) {
        src = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace ns_BSScript_TypeTraits_BGSProjectile_QTypeInfo

// @f4 0x1413036e0
namespace ns_BSScript_TypeTraits_EffectSetting_QTypeInfo_BGSGameScriptCombatEventHandler {
extern "C" uint64_t* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* BSScript_TypeTraits_EffectSetting_QTypeInfo(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 21, &p)) {
        src = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace ns_BSScript_TypeTraits_EffectSetting_QTypeInfo_BGSGameScriptCombatEventHandler

// @f4 0x141303820
namespace ns_BSTScatterTableBase_Rehash_Object_BSTSetKeyValuePolicy {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(unsigned int* hash, unsigned __int64 key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_Object_BSTSetKeyValuePolicy
{
    unsigned __int64 key;
    Entry_BSTScatterTableBase_Rehash_Object_BSTSetKeyValuePolicy* next;
};

struct Table_BSTScatterTableBase_Rehash_Object_BSTSetKeyValuePolicy
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_Object_BSTSetKeyValuePolicy* entries;
};

void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler_4(Table_BSTScatterTableBase_Rehash_Object_BSTSetKeyValuePolicy* table, Entry_BSTScatterTableBase_Rehash_Object_BSTSetKeyValuePolicy* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_Object_BSTSetKeyValuePolicy* source);

void BSTScatterTableBase_Rehash_Object_BSTSetKeyValuePolicy(Table_BSTScatterTableBase_Rehash_Object_BSTSetKeyValuePolicy* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_Object_BSTSetKeyValuePolicy* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_Object_BSTSetKeyValuePolicy* entries = (Entry_BSTScatterTableBase_Rehash_Object_BSTSetKeyValuePolicy*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_Object_BSTSetKeyValuePolicy), 0, false);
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
        Entry_BSTScatterTableBase_Rehash_Object_BSTSetKeyValuePolicy* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_uint64(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler_4(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_Object_BSTSetKeyValuePolicy

// @f4 0x141303930
namespace ns_BSTScatterTableBase_Rehash_HitFilterSet {
struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler_5(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_HitFilterSet(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler_5(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_HitFilterSet

// @f4 0x141303a40
namespace ns_BSTScatterTableBase_Rehash_MagicEffectApplyFilterSet {
struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler_6(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_MagicEffectApplyFilterSet(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler_6(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_MagicEffectApplyFilterSet

// @f4 0x141303b50
namespace ns_BSTScatterTableBase_Rehash_HitRegistrationList {
struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BGSGameScriptCombatEventHandler_4(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_HitRegistrationList(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BGSGameScriptCombatEventHandler_4(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_HitRegistrationList

// @f4 0x141303c60
namespace ns_BSTScatterTableBase_Rehash_MagicEffectApplyRegistrationList {
struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BGSGameScriptCombatEventHandler_5(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_MagicEffectApplyRegistrationList(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BGSGameScriptCombatEventHandler_5(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_MagicEffectApplyRegistrationList

// @f4 0x141303d70
namespace ns_BSTScatterTableBase_Rehash_RadiationDamageRegistrationList {
struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BGSGameScriptCombatEventHandler_6(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_RadiationDamageRegistrationList(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BGSGameScriptCombatEventHandler_6(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_RadiationDamageRegistrationList

// @f4 0x141303ea0
namespace ns_BSTSmartPointerIntrusiveRefCount_Release_HitRegistrationList {
// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Clear the contents, calling `destroy` for each item.
void BSTScatterTableBase_KillTable_HitFilterSet(void* contents, void (*destroy)(void* item), bool release);
// The per-item destroy callback.
void BSTScatterTableKernel_NoOpFunctor_HitFilterSet_address(void* item);

// A BSIntrusiveRefCounted container.
struct Shared {
    long refCount;      // 00
    char pad04[0xc];
    char contents[8];   // 10
};

// Drop a reference to `shared`; the last one clears and frees it.
void BSTSmartPointerIntrusiveRefCount_Release_HitRegistrationList(Shared* shared)
{
    if (shared != NULL && _InterlockedDecrement(&shared->refCount) == 0)
    {
        BSTScatterTableBase_KillTable_HitFilterSet(shared->contents, BSTScatterTableKernel_NoOpFunctor_HitFilterSet_address, true);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, shared, false);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_Release_HitRegistrationList

// @f4 0x141303f20
namespace ns_BSTSmartPointerIntrusiveRefCount_Release_MagicEffectApplyRegistrationList {
// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Clear the contents, calling `destroy` for each item.
void BSTScatterTableBase_KillTable_MagicEffectApplyFilterSet(void* contents, void (*destroy)(void* item), bool release);
// The per-item destroy callback.
void BSTScatterTableKernel_NoOpFunctor_MagicEffectApplyFilterSet_address(void* item);

// A BSIntrusiveRefCounted container.
struct Shared {
    long refCount;      // 00
    char pad04[0xc];
    char contents[8];   // 10
};

// Drop a reference to `shared`; the last one clears and frees it.
void BSTSmartPointerIntrusiveRefCount_Release_MagicEffectApplyRegistrationList(Shared* shared)
{
    if (shared != NULL && _InterlockedDecrement(&shared->refCount) == 0)
    {
        BSTScatterTableBase_KillTable_MagicEffectApplyFilterSet(shared->contents, BSTScatterTableKernel_NoOpFunctor_MagicEffectApplyFilterSet_address, true);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, shared, false);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_Release_MagicEffectApplyRegistrationList

// @f4 0x141303f80
namespace ns_BSTSmartPointerIntrusiveRefCount_Release_RadiationDamageRegistrationList {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);
void BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy(void* entry);
void BSTScatterTableBase_KillTable_Object_BSTSetKeyValuePolicy(void* table, void (*visit)(void* entry), bool clear);

struct Shared
{
    volatile long refCount;     // 0x00
    char pad04[0xc];
    char table[0x8];            // 0x10
};

// Drops a reference; the last one clears the table with BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy and frees the object.
void BSTSmartPointerIntrusiveRefCount_Release_RadiationDamageRegistrationList(Shared* shared)
{
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
    {
        BSTScatterTableBase_KillTable_Object_BSTSetKeyValuePolicy(shared->table, BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy, true);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, shared, false);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_Release_RadiationDamageRegistrationList

// @f4 0x141303fe0
namespace ns_BSTArray_GameScript_HitFilter_BSTArrayHeapAllocator_Remove {
void BSTArray_GameScript_HitFilter_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 40);
        array->elements.size -= count;
    }
}
}   // namespace ns_BSTArray_GameScript_HitFilter_BSTArrayHeapAllocator_Remove

// @f4 0x141304040
namespace ns_BSTArray_GameScript_MagicEffectApplyFilter_BSTArrayHeapAllocator_Remove {
// An array of 16-byte items.
struct Array : BSTArrayHeapAllocator, BSTArrayBase
{
    void BSTArray_GameScript_MagicEffectApplyFilter_BSTArrayHeapAllocator_Remove(uint32_t index, uint32_t count);
};

// Removes count items starting at index.
void Array::BSTArray_GameScript_MagicEffectApplyFilter_BSTArrayHeapAllocator_Remove(uint32_t index, uint32_t count)
{
    if (count == size)
    {
        if (data)
        {
            size = 0;
        }
    }
    else
    {
        MoveItems(data, index, index + count, size - index - count, 0x10);
        size -= count;
    }
}
}   // namespace ns_BSTArray_GameScript_MagicEffectApplyFilter_BSTArrayHeapAllocator_Remove

// @f4 0x1413040a0
namespace ns_BSTHashMapBase_Remove_HitFilterSet {
struct HashEntry;

struct ScatterTable
{
    uint32_t capacity;
    uint32_t bucketCount;
    uint32_t freeCount;
    uint32_t nextFree;
    HashEntry* chainEnd;
    void* allocator;
    HashEntry* entries;

    bool Remove(const uint64_t& key);
};

struct Registry
{
    void* dispatch;
    ScatterTable table;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_HitFilterSet(ScatterTable* table, HashEntry* entries, uint32_t hash,
                   const uint64_t& key, bool* removedValue);

inline bool ScatterTable::Remove(const uint64_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);

    bool removedValue;
    return BSTScatterTableKernel_ConditionalRemoveAt_HitFilterSet(this, entries, hash, key, &removedValue);
}

bool BSTHashMapBase_Remove_HitFilterSet(Registry* registry, const uint64_t& key)
{
    return registry->table.Remove(key);
}
}   // namespace ns_BSTHashMapBase_Remove_HitFilterSet

// @f4 0x1413040f0
namespace ns_BSTHashMapBase_Remove_MagicEffectApplyFilterSet {
struct UnkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner
{
    uint64_t unk00;
    UnkTable table;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_MagicEffectApplyFilterSet(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_MagicEffectApplyFilterSet(UnkOwner* owner, uint64_t* key)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_MagicEffectApplyFilterSet(table, table->unk20, hash, key, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_MagicEffectApplyFilterSet

// @f4 0x141304140
namespace ns_BSTHashMapBase_Remove_HitRegistrationList {
struct UnkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner
{
    uint64_t unk00;
    UnkTable table;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_HitRegistrationList(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_HitRegistrationList(UnkOwner* owner, uint64_t* key)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_HitRegistrationList(table, table->unk20, hash, key, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_HitRegistrationList

// @f4 0x141304190
namespace ns_BSTHashMapBase_Remove_MagicEffectApplyRegistrationList {
struct UnkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner
{
    uint64_t unk00;
    UnkTable table;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_MagicEffectApplyRegistrationList(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_MagicEffectApplyRegistrationList(UnkOwner* owner, uint64_t* key)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_MagicEffectApplyRegistrationList(table, table->unk20, hash, key, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_MagicEffectApplyRegistrationList

// @f4 0x1413041e0
namespace ns_BSTHashMapBase_Remove_RadiationDamageRegistrationList {
struct UnkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner
{
    uint64_t unk00;
    UnkTable table;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_RadiationDamageRegistrationList(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_RadiationDamageRegistrationList(UnkOwner* owner, uint64_t* key)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_RadiationDamageRegistrationList(table, table->unk20, hash, key, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_RadiationDamageRegistrationList

// @f4 0x141304230
namespace ns_BSTScatterTableKernel_Remove_BSScript_Object {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_Object_BSTSetKeyValuePolicy(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_BSScript_Object(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_Object_BSTSetKeyValuePolicy(self, a, b, c, scratch);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BSScript_Object

// @f4 0x141304250
namespace ns_BSTScatterTableKernel_Remove_HitFilterSet {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_HitFilterSet(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_HitFilterSet(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_HitFilterSet(self, a, b, c, scratch);
}
}   // namespace ns_BSTScatterTableKernel_Remove_HitFilterSet

// @f4 0x141304270
namespace ns_BSTScatterTableKernel_Remove_MagicEffectApplyFilterSet {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_MagicEffectApplyFilterSet(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_MagicEffectApplyFilterSet(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_MagicEffectApplyFilterSet(self, a, b, c, scratch);
}
}   // namespace ns_BSTScatterTableKernel_Remove_MagicEffectApplyFilterSet

// @f4 0x141304290
namespace ns_BSTScatterTableKernel_Remove_HitRegistrationList {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_HitRegistrationList(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_HitRegistrationList(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_HitRegistrationList(self, a, b, c, scratch);
}
}   // namespace ns_BSTScatterTableKernel_Remove_HitRegistrationList

// @f4 0x1413042b0
namespace ns_BSTScatterTableKernel_Remove_MagicEffectApplyRegistrationList {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_MagicEffectApplyRegistrationList(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_MagicEffectApplyRegistrationList(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_MagicEffectApplyRegistrationList(self, a, b, c, scratch);
}
}   // namespace ns_BSTScatterTableKernel_Remove_MagicEffectApplyRegistrationList

// @f4 0x1413042d0
namespace ns_BSTScatterTableKernel_Remove_RadiationDamageRegistrationList {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_RadiationDamageRegistrationList(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_RadiationDamageRegistrationList(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_RadiationDamageRegistrationList(self, a, b, c, scratch);
}
}   // namespace ns_BSTScatterTableKernel_Remove_RadiationDamageRegistrationList

// @f4 0x1413042f0
namespace ns_GameScript_Internal_HitRegistrationList_RemoveAllRegistrations {
struct TableEntry;

// A hash table keyed by 64-bit values.
struct Table
{
    uint64_t unk00;                  // 0x00
    uint64_t unk08;                  // 0x08
    uint64_t unk10;                  // 0x10
    uint64_t unk18;                  // 0x18
    TableEntry* entries;   // 0x20
};

// Owns the table at 0x10.
struct TableOwner
{
    uint64_t unk00;                  // 0x00
    uint64_t unk08;                  // 0x08
    Table table;           // 0x10
};

// Hashes a 64-bit key.
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
// Removes the entry for key; removed receives a one-byte result.
bool BSTScatterTableKernel_ConditionalRemoveAt_HitFilterSet(Table* table, TableEntry* entries, uint32_t hash, const uint64_t* key,
                   uint8_t* removed);

// Removes key from the owner's table.
bool GameScript_Internal_HitRegistrationList_RemoveAllRegistrations(TableOwner* owner, const uint64_t* key)
{
    Table* table = &owner->table;
    uint8_t removed;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_HitFilterSet(table, table->entries, hash, key, &removed);
}
}   // namespace ns_GameScript_Internal_HitRegistrationList_RemoveAllRegistrations

// @f4 0x141304340
namespace ns_GameScript_Internal_MagicEffectApplyRegistrationList_RemoveAllRegistrations {
struct TableEntry;

// A hash table keyed by 64-bit values.
struct Table
{
    uint64_t unk00;                  // 0x00
    uint64_t unk08;                  // 0x08
    uint64_t unk10;                  // 0x10
    uint64_t unk18;                  // 0x18
    TableEntry* entries;   // 0x20
};

// Owns the table at 0x10.
struct TableOwner
{
    uint64_t unk00;                  // 0x00
    uint64_t unk08;                  // 0x08
    Table table;           // 0x10
};

// Hashes a 64-bit key.
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
// Removes the entry for key; removed receives a one-byte result.
bool BSTScatterTableKernel_ConditionalRemoveAt_MagicEffectApplyFilterSet(Table* table, TableEntry* entries, uint32_t hash, const uint64_t* key,
                   uint8_t* removed);

// Removes key from the owner's table.
bool GameScript_Internal_MagicEffectApplyRegistrationList_RemoveAllRegistrations(TableOwner* owner, const uint64_t* key)
{
    Table* table = &owner->table;
    uint8_t removed;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_MagicEffectApplyFilterSet(table, table->entries, hash, key, &removed);
}
}   // namespace ns_GameScript_Internal_MagicEffectApplyRegistrationList_RemoveAllRegistrations

// @f4 0x141304390
namespace ns_GameScript_Internal_RadiationDamageRegistrationList_RemoveAllRegistrations {
struct TableEntry;

// A hash table keyed by 64-bit values.
struct Table
{
    uint64_t unk00;                  // 0x00
    uint64_t unk08;                  // 0x08
    uint64_t unk10;                  // 0x10
    uint64_t unk18;                  // 0x18
    TableEntry* entries;   // 0x20
};

// Owns the table at 0x10.
struct TableOwner
{
    uint64_t unk00;                  // 0x00
    uint64_t unk08;                  // 0x08
    Table table;           // 0x10
};

// Hashes a 64-bit key.
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
// Removes the entry for key; removed receives a one-byte result.
bool BSTScatterTableKernel_ConditionalRemoveAt_Object_BSTSetKeyValuePolicy(Table* table, TableEntry* entries, uint32_t hash, const uint64_t* key,
                   uint8_t* removed);

// Removes key from the owner's table.
bool GameScript_Internal_RadiationDamageRegistrationList_RemoveAllRegistrations(TableOwner* owner, const uint64_t* key)
{
    Table* table = &owner->table;
    uint8_t removed;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_Object_BSTSetKeyValuePolicy(table, table->entries, hash, key, &removed);
}
}   // namespace ns_GameScript_Internal_RadiationDamageRegistrationList_RemoveAllRegistrations

// @f4 0x1413043e0
namespace ns_BSTArray_GameScript_HitFilter_BSTArrayHeapAllocator_RemoveAt {
struct BSMagicShaderParticles;

// BreakableFXManager::ActiveFX.  src: PDB 1.10.155
struct __declspec(align(8)) ActiveFX
{
    BSMagicShaderParticles* pBreakableParticles;  // 0x00
    const void* pMaterialType;                    // 0x08
    unsigned __int64 ullExpireTime;               // 0x10
    unsigned __int64 ullStopTime;                 // 0x18
    bool bStopped;                                // 0x20
};

// BSTArray<BreakableFXManager::ActiveFX, BSTArrayHeapAllocator>.  src: PDB 1.10.155
struct FXArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// BSTArrayIterator<BreakableFXManager::ActiveFX>.  src: PDB 1.10.155
struct FXIterator
{
    const ActiveFX* pCurrent;
};

// BSTArray<BreakableFXManager::ActiveFX,BSTArrayHeapAllocator>::RemoveAt.  src: PDB 1.10.155
// Removes the element at the iterator and returns an iterator to the element that took its place.
FXIterator* BSTArray_GameScript_HitFilter_BSTArrayHeapAllocator_RemoveAt(FXArray* array, FXIterator* result, volatile ActiveFX* where)
{
    __int64 index = ((const char*)where->pBreakableParticles - (const char*)array->data) / 40;
    uint32_t iSize = array->size;
    if (iSize == 1)
    {
        if (array->data)
            array->size = 0;
    }
    else
    {
        array->MoveItems(array->data, (uint32_t)index, (uint32_t)index + 1u, iSize - (uint32_t)index - 1u, 40u);
        --array->size;
    }
    if (array->size == 0)
        result->pCurrent = nullptr;
    else
        result->pCurrent = (const ActiveFX*)((const char*)array->data + 40 * (uint64_t)(uint32_t)index);
    return result;
}
}   // namespace ns_BSTArray_GameScript_HitFilter_BSTArrayHeapAllocator_RemoveAt

// @f4 0x1413044a0
namespace ns_BSTArray_RemoveAt_MagicEffectApplyFilter {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// An element of the array; its fields are not identified yet.  src: PC_PDB_2019 (class name)
struct FACTION_RANK
{
    uint64_t unk00;
    uint64_t unk08;
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // Destroys count elements from index and closes the gap.
    void Remove(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data);
        if (count == size) {
            if (items) {
                for (uint32_t i = 0; i < size; ++i) {
                    items[i].~T();
                }
                size = 0;
            }
        } else {
            for (uint32_t i = 0; i < count; ++i) {
                items[index + i].~T();
            }
            MoveItems(items, index, index + count, size - index - count, sizeof(T));
            size -= count;
        }
    }

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x1413044a0
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<FACTION_RANK> BSTArray<FACTION_RANK, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<FACTION_RANK>);
}   // namespace ns_BSTArray_RemoveAt_MagicEffectApplyFilter

// @f4 0x141304540
namespace ns_BSTScatterTableBase_RemoveAtImpl_HitFilterSet {
extern "C" {
    void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, int seed);
    void BSTScatterTableEntry_operator_assign_HitFilterSet(void* dst, const void* src);
    void BSTScatterTableDefaultKVStorage_dtor_HitFilterSet(void* slot);
}

struct Entry {
    uint64_t key;
    uint64_t val;
    Entry* next;
};

struct Iter {
    Entry* cur;
    Entry* end;
};

struct Table {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    Entry* sentinel;
    uint64_t pad18;
    Entry* entries;

    Iter RemoveAtImpl(Iter pos);
};

// Erases an occupied entry from the scatter table and returns the next valid iterator.
// src: PC_PDB_2019 0x141304540
Iter Table::RemoveAtImpl(Iter pos)
{
    Entry* cur = pos.cur;
    if (cur) {
        Entry* next = cur->next;
        if (next) {
            Entry* toFree;
            if (next == sentinel) {
                uint32_t h;
                BSCRC32_GenerateCRC_uint64(&h, cur->key, 0);
                Entry* bucket = &entries[h & (capacity - 1)];
                if (bucket != cur) {
                    if (bucket->next != cur) {
                        do {
                            bucket = bucket->next;
                        } while (bucket->next != cur);
                    }
                    bucket->next = sentinel;
                }
                toFree = cur;
                ++cur;
            } else {
                BSTScatterTableEntry_operator_assign_HitFilterSet(cur, next);
                if (next < cur) {
                    ++cur;
                }
                toFree = next;
            }
            toFree->next = 0;
            BSTScatterTableDefaultKVStorage_dtor_HitFilterSet(toFree);
            ++freeCount;
        }
        bool go = true;
        Entry* end = pos.end;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    Iter ret;
    ret.cur = cur;
    ret.end = pos.end;
    return ret;
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_HitFilterSet

// @f4 0x141304630
namespace ns_BSTScatterTableBase_RemoveAtImpl_MagicEffectApplyFilterSet {
extern "C" {
    void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, int seed);
    void BSTScatterTableEntry_operator_assign_MagicEffectApplyFilterSet(void* dst, const void* src);
    void BSTScatterTableDefaultKVStorage_dtor_MagicEffectApplyFilterSet(void* slot);
}

struct Entry {
    uint64_t key;
    uint64_t val;
    Entry* next;
};

struct Iter {
    Entry* cur;
    Entry* end;
};

struct Table {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    Entry* sentinel;
    uint64_t pad18;
    Entry* entries;

    Iter RemoveAtImpl(Iter pos);
};

// Erases an occupied entry from the scatter table and returns the next valid iterator.
// src: PC_PDB_2019 0x141304630
Iter Table::RemoveAtImpl(Iter pos)
{
    Entry* cur = pos.cur;
    if (cur) {
        Entry* next = cur->next;
        if (next) {
            Entry* toFree;
            if (next == sentinel) {
                uint32_t h;
                BSCRC32_GenerateCRC_uint64(&h, cur->key, 0);
                Entry* bucket = &entries[h & (capacity - 1)];
                if (bucket != cur) {
                    if (bucket->next != cur) {
                        do {
                            bucket = bucket->next;
                        } while (bucket->next != cur);
                    }
                    bucket->next = sentinel;
                }
                toFree = cur;
                ++cur;
            } else {
                BSTScatterTableEntry_operator_assign_MagicEffectApplyFilterSet(cur, next);
                if (next < cur) {
                    ++cur;
                }
                toFree = next;
            }
            toFree->next = 0;
            BSTScatterTableDefaultKVStorage_dtor_MagicEffectApplyFilterSet(toFree);
            ++freeCount;
        }
        bool go = true;
        Entry* end = pos.end;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    Iter ret;
    ret.cur = cur;
    ret.end = pos.end;
    return ret;
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_MagicEffectApplyFilterSet

// @f4 0x141304720
namespace ns_BSTScatterTableBase_RemoveAtImpl_HitRegistrationList {
struct Value
{
    uint64_t data;
};

struct HashEntry
{
    uint64_t key;
    Value value;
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

struct HashIterator
{
    HashEntry* current;
    HashEntry* end;
};

extern void BSTScatterTableEntry_dtor_HitRegistrationList(HashEntry* entry);
extern void BSTSmartPointer_operator_assign_GameScript_Internal_HitRegistrationList_BGSGameScriptCombatEventHandler(Value* destination, Value* source);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

static inline bool IsEmpty(const HashEntry* current, const HashEntry* end)
{
    return current < end && current->next == 0;
}

// Removes the entry an iterator refers to and returns an iterator at the next occupied entry.
HashIterator* BSTScatterTableBase_RemoveAtImpl_HitRegistrationList(HashTable* table, HashIterator* result, HashIterator* position)
{
    HashEntry* entry = position->current;
    if (entry) {
        HashEntry* next = entry->next;
        if (next) {
            HashEntry* removed;
            if (next == table->chainEnd) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                HashEntry* bucket = &table->entries[size_t(hash) & (table->capacity - 1)];
                if (bucket != entry) {
                    HashEntry* previous = bucket;
                    while (previous->next != entry)
                        previous = previous->next;
                    previous->next = table->chainEnd;
                }
                removed = entry;
                ++entry;
            } else {
                entry->key = next->key;
                BSTSmartPointer_operator_assign_GameScript_Internal_HitRegistrationList_BGSGameScriptCombatEventHandler(&entry->value, &next->value);
                entry->next = next->next;
                if (next < entry)
                    ++entry;
                removed = next;
            }
            BSTScatterTableEntry_dtor_HitRegistrationList(removed);
            ++table->freeCount;
        }
        while (IsEmpty(entry, position->end))
            ++entry;
    }
    HashEntry* last = position->end;
    result->current = entry;
    result->end = last;
    return result;
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_HitRegistrationList

// @f4 0x141304820
namespace ns_BSTScatterTableBase_RemoveAtImpl_MagicEffectApplyRegistrationList {
struct Value
{
    uint64_t data;
};

struct HashEntry
{
    uint64_t key;
    Value value;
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

struct HashIterator
{
    HashEntry* current;
    HashEntry* end;
};

extern void BSTScatterTableEntry_dtor_MagicEffectApplyRegistrationList(HashEntry* entry);
extern void BSTSmartPointer_operator_assign_BGSGameScriptCombatEventHandler_5(Value* destination, Value* source);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

static inline bool IsEmpty(const HashEntry* current, const HashEntry* end)
{
    return current < end && current->next == 0;
}

// Removes the entry an iterator refers to and returns an iterator at the next occupied entry.
HashIterator* BSTScatterTableBase_RemoveAtImpl_MagicEffectApplyRegistrationList(HashTable* table, HashIterator* result, HashIterator* position)
{
    HashEntry* entry = position->current;
    if (entry) {
        HashEntry* next = entry->next;
        if (next) {
            HashEntry* removed;
            if (next == table->chainEnd) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                HashEntry* bucket = &table->entries[size_t(hash) & (table->capacity - 1)];
                if (bucket != entry) {
                    HashEntry* previous = bucket;
                    while (previous->next != entry)
                        previous = previous->next;
                    previous->next = table->chainEnd;
                }
                removed = entry;
                ++entry;
            } else {
                entry->key = next->key;
                BSTSmartPointer_operator_assign_BGSGameScriptCombatEventHandler_5(&entry->value, &next->value);
                entry->next = next->next;
                if (next < entry)
                    ++entry;
                removed = next;
            }
            BSTScatterTableEntry_dtor_MagicEffectApplyRegistrationList(removed);
            ++table->freeCount;
        }
        while (IsEmpty(entry, position->end))
            ++entry;
    }
    HashEntry* last = position->end;
    result->current = entry;
    result->end = last;
    return result;
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_MagicEffectApplyRegistrationList

// @f4 0x141304920
namespace ns_BSTScatterTableBase_RemoveAtImpl_RadiationDamageRegistrationList {
struct Value
{
    uint64_t data;
};

struct HashEntry
{
    uint64_t key;
    Value value;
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

struct HashIterator
{
    HashEntry* current;
    HashEntry* end;
};

extern void BSTScatterTableEntry_dtor_RadiationDamageRegistrationList(HashEntry* entry);
extern void BSTSmartPointer_operator_assign_BGSGameScriptCombatEventHandler_7(Value* destination, Value* source);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

static inline bool IsEmpty(const HashEntry* current, const HashEntry* end)
{
    return current < end && current->next == 0;
}

// Removes the entry an iterator refers to and returns an iterator at the next occupied entry.
HashIterator* BSTScatterTableBase_RemoveAtImpl_RadiationDamageRegistrationList(HashTable* table, HashIterator* result, HashIterator* position)
{
    HashEntry* entry = position->current;
    if (entry) {
        HashEntry* next = entry->next;
        if (next) {
            HashEntry* removed;
            if (next == table->chainEnd) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                HashEntry* bucket = &table->entries[size_t(hash) & (table->capacity - 1)];
                if (bucket != entry) {
                    HashEntry* previous = bucket;
                    while (previous->next != entry)
                        previous = previous->next;
                    previous->next = table->chainEnd;
                }
                removed = entry;
                ++entry;
            } else {
                entry->key = next->key;
                BSTSmartPointer_operator_assign_BGSGameScriptCombatEventHandler_7(&entry->value, &next->value);
                entry->next = next->next;
                if (next < entry)
                    ++entry;
                removed = next;
            }
            BSTScatterTableEntry_dtor_RadiationDamageRegistrationList(removed);
            ++table->freeCount;
        }
        while (IsEmpty(entry, position->end))
            ++entry;
    }
    HashEntry* last = position->end;
    result->current = entry;
    result->end = last;
    return result;
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_RadiationDamageRegistrationList

// @f4 0x141304a20
namespace ns_BSTSetBase_RemoveElement_BSScript {
struct UnkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner
{
    uint64_t unk00;
    UnkTable table;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_Object_BSTSetKeyValuePolicy(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTSetBase_RemoveElement_BSScript(UnkOwner* owner, uint64_t* key)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_Object_BSTSetKeyValuePolicy(table, table->unk20, hash, key, &result);
}
}   // namespace ns_BSTSetBase_RemoveElement_BSScript

// @f4 0x141304a70
namespace ns_BSTArray_GameScript_HitFilter_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator {
// BSTArray_GameScript_HitFilter_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator: removes the 0x28-byte record an iterator points at from an array without keeping the order: the
// last record (if any follows) moves into its place, the size drops by one, and the iterator to the same place is
// returned (an empty iterator when the array became empty). The array uses include/BSTArray.h; the record and the
// iterator are private stand-ins in own words.

struct Record
{
    uint8_t unknown000[0x28];
};

// A position in an array of records.
class RecordIterator
{
public:
    RecordIterator(Record* record) : record(record) {}
    RecordIterator(const RecordIterator& other) : record(other.record) {}

    Record* record;
};

struct RecordArray
{
    RecordIterator BSTArray_GameScript_HitFilter_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator(RecordIterator position);

    Record* data() { return static_cast<Record*>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

RecordIterator RecordArray::BSTArray_GameScript_HitFilter_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator(RecordIterator position)
{
    uint32_t index = static_cast<uint32_t>(position.record - data());
    uint32_t tail = base.size - index - 1;
    uint32_t moveCount = tail < 1 ? tail : 1;
    base.MoveItems(allocator.data, index, base.size - moveCount, moveCount, sizeof(Record));
    if (--base.size == 0)
        return RecordIterator(0);
    return RecordIterator(data() + index);
}
}   // namespace ns_BSTArray_GameScript_HitFilter_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator

// @f4 0x141304b20
namespace ns_BSTArray_GameScript_HitFilter_BSTArrayHeapAllocator_RemoveFast_uint {
void BSTArray_GameScript_HitFilter_BSTArrayHeapAllocator_RemoveFast_uint(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 40);
    array->elements.size -= count;
}
}   // namespace ns_BSTArray_GameScript_HitFilter_BSTArrayHeapAllocator_RemoveFast_uint

// @f4 0x141304b80
namespace ns_BSTArray_RemoveFast_GameScript_MagicEffectApplyFilter_BSTArrayIterator {
namespace GameScript {
namespace {
class MagicEffectApplyFilter {
    unsigned char storage[16];
};
}
}
typedef GameScript::MagicEffectApplyFilter Filter;

template<class T> class BSTArrayIterator {
public:
    T* current;
    template<class A> BSTArrayIterator(A& a, unsigned i) {
        if (a.size == 0)
            current = 0;
        else
            current = a.GetData() + i;
    }
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(this->data); }
    unsigned IndexOf(BSTArrayIterator<T> it) {
        return static_cast<unsigned>(it.current - GetData());
    }
    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aWhere);
};
typedef BSTArray<Filter, BSTArrayHeapAllocator> FilterArray;
typedef BSTArrayIterator<Filter> FilterIterator;

template<>
// src: PC_PDB_2019 0x141304b80
FilterIterator FilterArray::RemoveFast(FilterIterator aWhere)
{
    unsigned index = IndexOf(aWhere);
    unsigned remaining = size - index - 1;
    unsigned moved = remaining < 1 ? remaining : 1;
    MoveItems(GetData(), index, size - moved, moved, sizeof(Filter));
    --size;
    return FilterIterator(*this, index);
}
}   // namespace ns_BSTArray_RemoveFast_GameScript_MagicEffectApplyFilter_BSTArrayIterator

// @f4 0x141304c10
namespace ns_BSTArray_RemoveFast_GameScript_MagicEffectApplyFilter_uint {
void BSTArray_RemoveFast_MagicEffectApplyFilter(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 16);
    array->elements.size -= count;
}
}   // namespace ns_BSTArray_RemoveFast_GameScript_MagicEffectApplyFilter_uint

// @f4 0x141304c70
namespace ns_BSTScatterTableBase_RemoveImpl_BSScript_Object {
struct HashMap
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_Object_BSTSetKeyValuePolicy(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_BSScript_Object(HashMap* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_uint64(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_Object_BSTSetKeyValuePolicy(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BSScript_Object

// @f4 0x141304cc0
namespace ns_BSTScatterTableBase_RemoveImpl_HitFilterSet {
struct HashEntry;

struct ScatterTable
{
    uint32_t capacity;
    uint32_t bucketCount;
    uint32_t freeCount;
    uint32_t nextFree;
    HashEntry* chainEnd;
    void* allocator;
    HashEntry* entries;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_HitFilterSet(ScatterTable* table, HashEntry* entries, uint32_t hash,
                   const uint64_t& key, bool* removedValue);

bool BSTScatterTableBase_RemoveImpl_HitFilterSet(ScatterTable* table, const uint64_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);

    bool removedValue;
    return BSTScatterTableKernel_ConditionalRemoveAt_HitFilterSet(table, table->entries, hash, key, &removedValue);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_HitFilterSet

// @f4 0x141304d10
namespace ns_BSTScatterTableBase_RemoveImpl_MagicEffectApplyFilterSet {
struct HashMap
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_MagicEffectApplyFilterSet(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_MagicEffectApplyFilterSet(HashMap* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_uint64(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_MagicEffectApplyFilterSet(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_MagicEffectApplyFilterSet

// @f4 0x141304d60
namespace ns_BSTScatterTableBase_RemoveImpl_HitRegistrationList {
struct HashMap
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_HitRegistrationList(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_HitRegistrationList(HashMap* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_uint64(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_HitRegistrationList(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_HitRegistrationList

// @f4 0x141304db0
namespace ns_BSTScatterTableBase_RemoveImpl_MagicEffectApplyRegistrationList {
struct HashMap
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_MagicEffectApplyRegistrationList(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_MagicEffectApplyRegistrationList(HashMap* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_uint64(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_MagicEffectApplyRegistrationList(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_MagicEffectApplyRegistrationList

// @f4 0x141304e00
namespace ns_BSTScatterTableBase_RemoveImpl_RadiationDamageRegistrationList {
struct HashMap
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_RadiationDamageRegistrationList(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_RadiationDamageRegistrationList(HashMap* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_uint64(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_RadiationDamageRegistrationList(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_RadiationDamageRegistrationList

// @f4 0x141304ea0
namespace ns_BSTScatterTableBase_ReserveImpl_HitFilterSet {
struct Slot {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t link;
};

struct SlotTable {
    uint32_t field_00;
    uint32_t capacity;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Slot* slots;
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Allocates the slot array of an empty table, sized to a power of two of at least the requested count.
void BSTScatterTableBase_ReserveImpl_HitFilterSet(SlotTable* table, uint32_t count)
{
    if (count == 0)
        return;
    if (table->slots != 0 || table->capacity != 0)
        return;
    uint32_t size = 1;
    uint32_t steps = 31;
    while (size < count) {
        if (steps-- == 0)
            break;
        size += size;
    }
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Slot* slots = static_cast<Slot*>(MemoryManager_Instance_cbuffer.Allocate(size * sizeof(Slot), 0, false));
    table->slots = slots;
    if (!slots)
        return;
    table->capacity = size;
    table->field_08 = size;
    table->field_0c = size;
    for (; size != 0; --size) {
        slots->link = 0;
        ++slots;
    }
}
}   // namespace ns_BSTScatterTableBase_ReserveImpl_HitFilterSet

// @f4 0x141304f60
namespace ns_BSTScatterTableBase_ReserveImpl_MagicEffectApplyFilterSet {
struct Slot {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t link;
};

struct SlotTable {
    uint32_t field_00;
    uint32_t capacity;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Slot* slots;
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Allocates the slot array of an empty table, sized to a power of two of at least the requested count.
void BSTScatterTableBase_ReserveImpl_MagicEffectApplyFilterSet(SlotTable* table, uint32_t count)
{
    if (count == 0)
        return;
    if (table->slots != 0 || table->capacity != 0)
        return;
    uint32_t size = 1;
    uint32_t steps = 31;
    while (size < count) {
        if (steps-- == 0)
            break;
        size += size;
    }
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Slot* slots = static_cast<Slot*>(MemoryManager_Instance_cbuffer.Allocate(size * sizeof(Slot), 0, false));
    table->slots = slots;
    if (!slots)
        return;
    table->capacity = size;
    table->field_08 = size;
    table->field_0c = size;
    for (; size != 0; --size) {
        slots->link = 0;
        ++slots;
    }
}
}   // namespace ns_BSTScatterTableBase_ReserveImpl_MagicEffectApplyFilterSet

// @f4 0x141305020
namespace ns_BSTScatterTableBase_ReserveImpl_HitRegistrationList {
struct Slot {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t link;
};

struct SlotTable {
    uint32_t field_00;
    uint32_t capacity;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Slot* slots;
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Allocates the slot array of an empty table, sized to a power of two of at least the requested count.
void BSTScatterTableBase_ReserveImpl_HitRegistrationList(SlotTable* table, uint32_t count)
{
    if (count == 0)
        return;
    if (table->slots != 0 || table->capacity != 0)
        return;
    uint32_t size = 1;
    uint32_t steps = 31;
    while (size < count) {
        if (steps-- == 0)
            break;
        size += size;
    }
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Slot* slots = static_cast<Slot*>(MemoryManager_Instance_cbuffer.Allocate(size * sizeof(Slot), 0, false));
    table->slots = slots;
    if (!slots)
        return;
    table->capacity = size;
    table->field_08 = size;
    table->field_0c = size;
    for (; size != 0; --size) {
        slots->link = 0;
        ++slots;
    }
}
}   // namespace ns_BSTScatterTableBase_ReserveImpl_HitRegistrationList

// @f4 0x1413050e0
namespace ns_BSTScatterTableBase_ReserveImpl_MagicEffectApplyRegistrationList {
struct Slot {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t link;
};

struct SlotTable {
    uint32_t field_00;
    uint32_t capacity;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Slot* slots;
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Allocates the slot array of an empty table, sized to a power of two of at least the requested count.
void BSTScatterTableBase_ReserveImpl_MagicEffectApplyRegistrationList(SlotTable* table, uint32_t count)
{
    if (count == 0)
        return;
    if (table->slots != 0 || table->capacity != 0)
        return;
    uint32_t size = 1;
    uint32_t steps = 31;
    while (size < count) {
        if (steps-- == 0)
            break;
        size += size;
    }
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Slot* slots = static_cast<Slot*>(MemoryManager_Instance_cbuffer.Allocate(size * sizeof(Slot), 0, false));
    table->slots = slots;
    if (!slots)
        return;
    table->capacity = size;
    table->field_08 = size;
    table->field_0c = size;
    for (; size != 0; --size) {
        slots->link = 0;
        ++slots;
    }
}
}   // namespace ns_BSTScatterTableBase_ReserveImpl_MagicEffectApplyRegistrationList

// @f4 0x1413051a0
namespace ns_BSTScatterTableBase_ReserveImpl_RadiationDamageRegistrationList {
struct Slot {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t link;
};

struct SlotTable {
    uint32_t field_00;
    uint32_t capacity;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Slot* slots;
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Allocates the slot array of an empty table, sized to a power of two of at least the requested count.
void BSTScatterTableBase_ReserveImpl_RadiationDamageRegistrationList(SlotTable* table, uint32_t count)
{
    if (count == 0)
        return;
    if (table->slots != 0 || table->capacity != 0)
        return;
    uint32_t size = 1;
    uint32_t steps = 31;
    while (size < count) {
        if (steps-- == 0)
            break;
        size += size;
    }
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Slot* slots = static_cast<Slot*>(MemoryManager_Instance_cbuffer.Allocate(size * sizeof(Slot), 0, false));
    table->slots = slots;
    if (!slots)
        return;
    table->capacity = size;
    table->field_08 = size;
    table->field_0c = size;
    for (; size != 0; --size) {
        slots->link = 0;
        ++slots;
    }
}
}   // namespace ns_BSTScatterTableBase_ReserveImpl_RadiationDamageRegistrationList

// @f4 0x141305350
namespace ns_BSTScatterTableDefaultKVStorage_Set_BSTSmartPointer_BSScript_Object_BGSGameScriptCombatEventHandler {
extern "C" void BSTSmartPointer_operator_assign_BSScript_BGSGameScriptAnimCallbackMgr(void* self);
extern "C" void GameScript_HitFilterSet_scalar_deleting_dtor(void* self, int flags);

struct BSTScatterTableDefaultKVStorage_Set_BSFixedString_BSTSmartPointer_GameScript_BGSGameScriptAnimCallbackMgr_Struct
{
    uint64_t unk00;
    long* refCount;
};

extern "C" void BSTScatterTableDefaultKVStorage_Set_BSTSmartPointer_BSScript_Object_BGSGameScriptCombatEventHandler(BSTScatterTableDefaultKVStorage_Set_BSFixedString_BSTSmartPointer_GameScript_BGSGameScriptAnimCallbackMgr_Struct* self, BSTScatterTableDefaultKVStorage_Set_BSFixedString_BSTSmartPointer_GameScript_BGSGameScriptAnimCallbackMgr_Struct* other)
{
    BSTSmartPointer_operator_assign_BSScript_BGSGameScriptAnimCallbackMgr(self);

    long* newRef = other->refCount;
    long* oldRef = self->refCount;

    if (newRef != oldRef)
    {
        if (newRef != nullptr)
        {
            _InterlockedIncrement(newRef);
        }
        self->refCount = newRef;
        if (oldRef != nullptr)
        {
            if (_InterlockedDecrement(oldRef) == 0)
            {
                GameScript_HitFilterSet_scalar_deleting_dtor(oldRef, 1);
            }
        }
    }
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_Set_BSTSmartPointer_BSScript_Object_BGSGameScriptCombatEventHandler

// @f4 0x1413053a0
namespace ns_BSTScatterTableDefaultKVStorage_Set_BSTSmartPointer_BSScript_Object_BGSGameScriptCombatEventHandler_2 {
// A reference-counted object: the count lives at offset 0.
struct RefCountedObject {
    volatile long refCount;
};

// A holder whose tracked pointer lives at offset 8.
struct RefCountHolder {
    void* unk00;
    RefCountedObject* tracked;
};

extern "C" void BSTSmartPointer_operator_assign_BSScript_BGSGameScriptAnimCallbackMgr(void* a, void* b, void* c, void* d);
extern "C" void GameScript_HitFilterSet_scalar_deleting_dtor(void* object, int reason);

void BSTScatterTableDefaultKVStorage_Set_BSTSmartPointer_BSScript_Object_BGSGameScriptCombatEventHandler_2(RefCountHolder* holder, void* arg2, RefCountedObject** newSlot, void* arg4)
{
    BSTSmartPointer_operator_assign_BSScript_BGSGameScriptAnimCallbackMgr(holder, arg2, newSlot, arg4);

    RefCountedObject* newObject = *newSlot;
    RefCountedObject* oldObject = holder->tracked;
    if (newObject != oldObject) {
        if (newObject)
            _InterlockedIncrement(&newObject->refCount);
        holder->tracked = newObject;
        if (oldObject) {
            if (_InterlockedDecrement(&oldObject->refCount) == 0)
                GameScript_HitFilterSet_scalar_deleting_dtor(oldObject, 1);
        }
    }
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_Set_BSTSmartPointer_BSScript_Object_BGSGameScriptCombatEventHandler_2

// @f4 0x1413053f0
namespace ns_BSTScatterTableDefaultKVStorage_Set_BSTSmartPointer_BSScript_Object_BGSGameScriptCombatEventHandler_3 {
extern "C" void BSTSmartPointer_operator_assign_BSScript_BGSGameScriptAnimCallbackMgr(void* self);
extern "C" void GameScript_MagicEffectApplyFilterSet_scalar_deleting_dtor(void* self, int flags);

struct BSTScatterTableDefaultKVStorage_Set_BSFixedString_BSTSmartPointer_GameScript_BGSGameScriptAnimCallbackMgr_Struct
{
    uint64_t unk00;
    long* refCount;
};

extern "C" void BSTScatterTableDefaultKVStorage_Set_MagicEffectApplyFilterSet(BSTScatterTableDefaultKVStorage_Set_BSFixedString_BSTSmartPointer_GameScript_BGSGameScriptAnimCallbackMgr_Struct* self, BSTScatterTableDefaultKVStorage_Set_BSFixedString_BSTSmartPointer_GameScript_BGSGameScriptAnimCallbackMgr_Struct* other)
{
    BSTSmartPointer_operator_assign_BSScript_BGSGameScriptAnimCallbackMgr(self);

    long* newRef = other->refCount;
    long* oldRef = self->refCount;

    if (newRef != oldRef)
    {
        if (newRef != nullptr)
        {
            _InterlockedIncrement(newRef);
        }
        self->refCount = newRef;
        if (oldRef != nullptr)
        {
            if (_InterlockedDecrement(oldRef) == 0)
            {
                GameScript_MagicEffectApplyFilterSet_scalar_deleting_dtor(oldRef, 1);
            }
        }
    }
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_Set_BSTSmartPointer_BSScript_Object_BGSGameScriptCombatEventHandler_3

// @f4 0x141305440
namespace ns_BSTScatterTableDefaultKVStorage_Set_BSTSmartPointer_BSScript_Object_BGSGameScriptCombatEventHandler_4 {
// A reference-counted object; the count sits in the first dword.  src: reasoned name
struct RefObject {
    volatile long refCount;  // 0x00
};

// An intrusive pointer to a RefObject.  src: reasoned name
struct RefPtr {
    RefObject* object;  // 0x00
};

// A holder of two such pointers.  src: reasoned name
struct RefHolder {
    RefPtr first;   // 0x00
    RefPtr second;  // 0x08
};

extern "C" void BSTSmartPointer_operator_assign_BSScript_BGSGameScriptAnimCallbackMgr(RefHolder* holder, RefPtr* source);
extern "C" void GameScript_MagicEffectApplyFilterSet_scalar_deleting_dtor(RefObject* object, int flags);

// Copies both referenced pointers, keeping the reference counts balanced.  src: reasoned name
void RefHolder_Copy(RefHolder* self, RefPtr* first, RefPtr* second)
{
    BSTSmartPointer_operator_assign_BSScript_BGSGameScriptAnimCallbackMgr(self, first);

    RefObject* object = second->object;
    RefObject* old = self->second.object;
    if (object != old) {
        if (object != NULL)
            _InterlockedIncrement(&object->refCount);
        self->second.object = object;
        if (old != NULL && _InterlockedDecrement(&old->refCount) == 0)
            GameScript_MagicEffectApplyFilterSet_scalar_deleting_dtor(old, 1);
    }
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_Set_BSTSmartPointer_BSScript_Object_BGSGameScriptCombatEventHandler_4

// @f4 0x1413055a0
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler_4 {
struct SetEntry
{
    uint64_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler_4(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler_4

// @f4 0x141305740
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler_5 {
struct ScatterEntry
{
    uint64_t key;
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

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_HitFilterSet(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler_5(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_HitFilterSet(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler_5

// @f4 0x141305890
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler_6 {
struct ScatterEntry
{
    uint64_t key;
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

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_MagicEffectApplyFilterSet(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler_6(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_MagicEffectApplyFilterSet(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler_6

// @f4 0x1413059e0
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BGSGameScriptCombatEventHandler_4 {
struct ScatterEntry
{
    uint64_t key;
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

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_HitRegistrationList(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BGSGameScriptCombatEventHandler_4(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_HitRegistrationList(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BGSGameScriptCombatEventHandler_4

// @f4 0x141305b30
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BGSGameScriptCombatEventHandler_5 {
struct ScatterEntry
{
    uint64_t key;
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

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_MagicEffectApplyRegistrationList(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BGSGameScriptCombatEventHandler_5(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_MagicEffectApplyRegistrationList(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BGSGameScriptCombatEventHandler_5

// @f4 0x141305c80
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BGSGameScriptCombatEventHandler_6 {
struct ScatterEntry
{
    uint64_t key;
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

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_RadiationDamageRegistrationList(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BGSGameScriptCombatEventHandler_6(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_RadiationDamageRegistrationList(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BGSGameScriptCombatEventHandler_6

// @f4 0x141305dd0
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler_4 {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_Object_BSTSetKeyValuePolicy(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler_4(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_Object_BSTSetKeyValuePolicy(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler_4

// @f4 0x141305e60
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler_5 {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler_2(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_HitFilterSet(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler_5(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler_2(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_HitFilterSet(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler_5

// @f4 0x141305ef0
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler_6 {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler_3(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_MagicEffectApplyFilterSet(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler_6(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler_3(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_MagicEffectApplyFilterSet(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler_6

// @f4 0x141305f80
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint64_BSTSmartPointer_BGSGameScriptCombatEventHandler_4 {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BGSGameScriptCombatEventHandler(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_HitRegistrationList(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint64_BSTSmartPointer_BGSGameScriptCombatEventHandler_4(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BGSGameScriptCombatEventHandler(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_HitRegistrationList(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint64_BSTSmartPointer_BGSGameScriptCombatEventHandler_4

// @f4 0x141306010
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint64_BSTSmartPointer_BGSGameScriptCombatEventHandler_5 {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BGSGameScriptCombatEventHandler_2(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_MagicEffectApplyRegistrationList(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint64_BSTSmartPointer_BGSGameScriptCombatEventHandler_5(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BGSGameScriptCombatEventHandler_2(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_MagicEffectApplyRegistrationList(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint64_BSTSmartPointer_BGSGameScriptCombatEventHandler_5

// @f4 0x1413060a0
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint64_BSTSmartPointer_BGSGameScriptCombatEventHandler_6 {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BGSGameScriptCombatEventHandler_3(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_RadiationDamageRegistrationList(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint64_BSTSmartPointer_BGSGameScriptCombatEventHandler_6(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BGSGameScriptCombatEventHandler_3(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_RadiationDamageRegistrationList(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint64_BSTSmartPointer_BGSGameScriptCombatEventHandler_6

// @f4 0x141306310
namespace ns_std_Func_impl_Copy_lambda_39ffcfa6 {
// The scrap allocator std::function uses for its stored callable.  src: RTTI
// (BSTThreadScrapSTLAllocator<void> is in the target's _Func_impl type).
template <class T>
class BSTThreadScrapSTLAllocator {
public:
    BSTThreadScrapSTLAllocator() {}
    ~BSTThreadScrapSTLAllocator() {}
};

// The shared scrap heap and its one-time initialisation state.  src: reasoned name
// (the lazy singleton and heap helpers used across this family).
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;
// The std::_Func_impl vtable this callable is stamped with.  src: RTTI
extern "C" char std_Func_impl_vftable_lambda_39ffcfa6;

extern "C" void MemoryManager_UpdateInitState(void* memory, uint32_t* state);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* memory);
extern "C" void* ScrapHeap_Allocate(void* memory, uint64_t size, uint64_t align);

// The stored callable of a std::function<bool(BSScrapArray<BSScript::Variable>&)>:
// a vptr, three captured words and the (empty) scrap allocator.  src: RTTI
struct FuncImpl {
    FuncImpl(const FuncImpl& other,
                       const BSTThreadScrapSTLAllocator<FuncImpl>& allocator)
        : vtable(&std_Func_impl_vftable_lambda_39ffcfa6),
          capture08(other.capture08),
          capture10(other.capture10),
          capture18(other.capture18)
    {
    }
    void* vtable;
    uint64_t capture08;
    uint64_t capture10;
    uint64_t capture18;
    BSTThreadScrapSTLAllocator<FuncImpl> allocator;
};

// Virtual slot 0: clone this callable into _Where, or into a fresh block taken
// from this thread's scrap heap when _Where is null.  src: RTTI (slot 0).
void* std_Func_impl_Copy_lambda_39ffcfa6(FuncImpl* self, void* where)
{
    void* result = where;
    if (!result) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
        result = ScrapHeap_Allocate(memory, sizeof(FuncImpl), __alignof(FuncImpl));
    }
    if (result)
        ::new (result) FuncImpl(*self, BSTThreadScrapSTLAllocator<FuncImpl>());
    return result;
}
}   // namespace ns_std_Func_impl_Copy_lambda_39ffcfa6

// @f4 0x1413063a0
namespace ns_std_Func_impl_Copy_MagicEffectApplyRegistrationList {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_MagicEffectApplyRegistrationList;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's four captures.
struct ScriptArrayCallbackImpl4 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_6ceeec5bb504410218d413efc75d68ec>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl4* ThreadScrapFunction_6ceeec5b_Copy(const ScriptArrayCallbackImpl4* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl4* copy = static_cast<ScriptArrayCallbackImpl4*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl4*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl4)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_MagicEffectApplyRegistrationList;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_MagicEffectApplyRegistrationList

// @f4 0x141306430
namespace ns_std_Func_impl_Copy_HitRegistrationList {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* std_Func_impl_vftable_HitRegistrationList[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Lambda
{
	void* f0;
	void* f8;
	void* f10;
	void* f18;
	void* f20;
	void* f28;
	void* f30;
	void* f38;
	void* f40;
	void* f48;
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(std_Func_impl_vftable_HitRegistrationList), kCallable(a) {}
};

void* std_Func_impl_Copy_BSTSmartPointer(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = ScrapHeap_Allocate(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace ns_std_Func_impl_Copy_HitRegistrationList

// @f4 0x1413064f0
namespace ns_std_Func_impl_Copy_RadiationDamageRegistrationList {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_RadiationDamageRegistrationList;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's three captures.
struct ScriptArrayCallbackImpl3 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_898abd2961a84fe7b4220d0b27c32717>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl3* ThreadScrapFunction_898abd29_Copy(const ScriptArrayCallbackImpl3* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl3* copy = static_cast<ScriptArrayCallbackImpl3*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl3*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl3)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_RadiationDamageRegistrationList;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_RadiationDamageRegistrationList

// @f4 0x141306580
namespace ns_std_Func_impl_Copy_lambda_b3fc61b5 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_b3fc61b5;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's four captures.
struct ScriptArrayCallbackImpl4 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_b3fc61b57caa2aa63196986f3e8b20fc>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl4* ThreadScrapFunction_b3fc61b5_Copy(const ScriptArrayCallbackImpl4* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl4* copy = static_cast<ScriptArrayCallbackImpl4*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl4*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl4)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_b3fc61b5;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_lambda_b3fc61b5

// @f4 0x141306610
namespace ns_std_Func_impl_Copy_lambda_c09462a9 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* std_Func_impl_vftable_lambda_c09462a9[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Lambda
{
	void* f0;
	void* f8;
	void* f10;
	void* f18;
	void* f20;
	void* f28;
	void* f30;
	void* f38;
	void* f40;
	void* f48;
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(std_Func_impl_vftable_lambda_c09462a9), kCallable(a) {}
};

void* std_Func_impl_Copy_lambda_c09462a9(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = ScrapHeap_Allocate(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace ns_std_Func_impl_Copy_lambda_c09462a9

// @f4 0x1413066d0
namespace ns_std_Func_impl_Delete_this_lambda_39ffcfa6 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_39ffcfa6...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda39ffcfa6FuncImpl
{
    virtual Lambda39ffcfa6FuncImpl* _Copy(void* where) = 0;
    virtual Lambda39ffcfa6FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda39ffcfa6FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda39ffcfa6FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_39ffcfa6

// @f4 0x141306730
namespace ns_std_Func_impl_Delete_this_MagicEffectApplyRegistrationList {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_6ceeec5b...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda6ceeec5bFuncImpl
{
    virtual Lambda6ceeec5bFuncImpl* _Copy(void* where) = 0;
    virtual Lambda6ceeec5bFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda6ceeec5bFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda6ceeec5bFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_MagicEffectApplyRegistrationList

// @f4 0x141306790
namespace ns_std_Func_impl_Delete_this_HitRegistrationList {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_7afa60fa...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda7afa60faFuncImpl
{
    virtual Lambda7afa60faFuncImpl* _Copy(void* where) = 0;
    virtual Lambda7afa60faFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda7afa60faFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda7afa60faFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_HitRegistrationList

// @f4 0x1413067f0
namespace ns_std_Func_impl_Delete_this_RadiationDamageRegistrationList {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_898abd29...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda898abd29FuncImpl
{
    virtual Lambda898abd29FuncImpl* _Copy(void* where) = 0;
    virtual Lambda898abd29FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda898abd29FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda898abd29FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_RadiationDamageRegistrationList

// @f4 0x141306850
namespace ns_std_Func_impl_Delete_this_lambda_b3fc61b5 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_b3fc61b5...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdab3fc61b5FuncImpl
{
    virtual Lambdab3fc61b5FuncImpl* _Copy(void* where) = 0;
    virtual Lambdab3fc61b5FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdab3fc61b5FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdab3fc61b5FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_b3fc61b5

// @f4 0x1413068b0
namespace ns_std_Func_impl_Delete_this_lambda_c09462a9 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_c09462a9...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdac09462a9FuncImpl
{
    virtual Lambdac09462a9FuncImpl* _Copy(void* where) = 0;
    virtual Lambdac09462a9FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdac09462a9FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdac09462a9FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_c09462a9

// @f4 0x141306910
namespace ns_std_Func_impl_Do_call_lambda_39ffcfa6 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BGSGameScriptCombatEventHandler_lambda_39ffcfa6_operator_call(void*);

void std_Func_impl_Do_call_lambda_39ffcfa6(Object* apArg1)
{
    BGSGameScriptCombatEventHandler_lambda_39ffcfa6_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_39ffcfa6

// @f4 0x141306920
namespace ns_std_Func_impl_Do_call_MagicEffectApplyRegistrationList {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BGSGameScriptCombatEventHandler_lambda_6ceeec5b_operator_call(void*);

void std_Func_impl_Do_call_MagicEffectApplyRegistrationList(Object* apArg1)
{
    BGSGameScriptCombatEventHandler_lambda_6ceeec5b_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_MagicEffectApplyRegistrationList

// @f4 0x141306930
namespace ns_std_Func_impl_Do_call_HitRegistrationList {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BGSGameScriptCombatEventHandler_lambda_7afa60fa_operator_call(void*);

void std_Func_impl_Do_call_HitRegistrationList(Object* apArg1)
{
    BGSGameScriptCombatEventHandler_lambda_7afa60fa_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_HitRegistrationList

// @f4 0x141306940
namespace ns_std_Func_impl_Do_call_RadiationDamageRegistrationList {
void GameScript_Internal_RadiationDamageRegistrationList_HandleEvent(void*, void*, void*, uint32_t);

// src: reasoned name (a forwarding stub: it rearranges its arguments and tail-calls GameScript_Internal_RadiationDamageRegistrationList_HandleEvent).
void std_Func_impl_Do_call_RadiationDamageRegistrationList(void* p0, void* p1)
{
    GameScript_Internal_RadiationDamageRegistrationList_HandleEvent(*static_cast<void**>(p1), *reinterpret_cast<void**>(static_cast<char*>(*reinterpret_cast<void**>(static_cast<char*>(p0) + 0x8)) + 0x20), *reinterpret_cast<void**>(static_cast<char*>(p0) + 0x10), *reinterpret_cast<uint8_t*>(static_cast<char*>(*reinterpret_cast<void**>(static_cast<char*>(p0) + 0x18)) + 0x8));
}
}   // namespace ns_std_Func_impl_Do_call_RadiationDamageRegistrationList

// @f4 0x141306960
namespace ns_std_Func_impl_Do_call_lambda_b3fc61b5 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BGSGameScriptCombatEventHandler_lambda_b3fc61b5_operator_call(void*);

void std_Func_impl_Do_call_lambda_b3fc61b5(Object* apArg1)
{
    BGSGameScriptCombatEventHandler_lambda_b3fc61b5_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_b3fc61b5

// @f4 0x141306970
namespace ns_std_Func_impl_Do_call_lambda_c09462a9 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BGSGameScriptCombatEventHandler_lambda_c09462a9_operator_call(void*);

void std_Func_impl_Do_call_lambda_c09462a9(Object* apArg1)
{
    BGSGameScriptCombatEventHandler_lambda_c09462a9_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_c09462a9

// @f4 0x141306980
namespace ns_std_Callable_base_lambda_39ffcfa6_0_Get_BGSGameScriptCombatEventHandler {
// Returns the object it was given (src: reasoned name).
void* std_Callable_base_lambda_39ffcfa6_0_Get_BGSGameScriptCombatEventHandler(void* object)
{
    return object;
}
}   // namespace ns_std_Callable_base_lambda_39ffcfa6_0_Get_BGSGameScriptCombatEventHandler

// @f4 0x141306990
namespace ns_std_Callable_base_lambda_39ffcfa6_0_Get_BGSGameScriptCombatEventHandler_2 {
void* std_Callable_base_lambda_39ffcfa6_0_Get_BGSGameScriptCombatEventHandler_2(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_39ffcfa6_0_Get_BGSGameScriptCombatEventHandler_2

// @f4 0x1413069a0
namespace ns_std_Callable_base_lambda_c09462a9_0_Get_BGSGameScriptCombatEventHandler {
void* std_Callable_base_lambda_c09462a9_0_Get_BGSGameScriptCombatEventHandler(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_c09462a9_0_Get_BGSGameScriptCombatEventHandler

// @f4 0x1413069b0
namespace ns_std_Callable_base_lambda_c09462a9_0_Get_BGSGameScriptCombatEventHandler_2 {
void* std_Callable_base_lambda_c09462a9_0_Get_BGSGameScriptCombatEventHandler_2(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_c09462a9_0_Get_BGSGameScriptCombatEventHandler_2

// @f4 0x1413069c0
namespace ns_std_Callable_base_lambda_b3fc61b5_0_Get_BGSGameScriptCombatEventHandler {
void* std_Callable_base_lambda_b3fc61b5_0_Get_BGSGameScriptCombatEventHandler(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_b3fc61b5_0_Get_BGSGameScriptCombatEventHandler

// @f4 0x1413069d0
namespace ns_std_Callable_base_lambda_b3fc61b5_0_Get_BGSGameScriptCombatEventHandler_2 {
void* std_Callable_base_lambda_b3fc61b5_0_Get_BGSGameScriptCombatEventHandler_2(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_b3fc61b5_0_Get_BGSGameScriptCombatEventHandler_2

// @f4 0x1413069e0
namespace ns_std_Callable_base_lambda_6ceeec5b_0_Get_BGSGameScriptCombatEventHandler {
void* std_Callable_base_lambda_6ceeec5b_0_Get_BGSGameScriptCombatEventHandler(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_6ceeec5b_0_Get_BGSGameScriptCombatEventHandler

// @f4 0x1413069f0
namespace ns_std_Callable_base_lambda_6ceeec5b_0_Get_BGSGameScriptCombatEventHandler_2 {
void* std_Callable_base_lambda_6ceeec5b_0_Get_BGSGameScriptCombatEventHandler_2(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_6ceeec5b_0_Get_BGSGameScriptCombatEventHandler_2

// @f4 0x141306a00
namespace ns_std_Callable_base_lambda_7afa60fa_0_Get_BGSGameScriptCombatEventHandler {
void* std_Callable_base_lambda_7afa60fa_0_Get_BGSGameScriptCombatEventHandler(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_7afa60fa_0_Get_BGSGameScriptCombatEventHandler

// @f4 0x141306a10
namespace ns_std_Callable_base_lambda_7afa60fa_0_Get_BGSGameScriptCombatEventHandler_2 {
void* std_Callable_base_lambda_7afa60fa_0_Get_BGSGameScriptCombatEventHandler_2(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_7afa60fa_0_Get_BGSGameScriptCombatEventHandler_2

// @f4 0x141306a20
namespace ns_std_Callable_base_lambda_898abd29_0_Get_BGSGameScriptCombatEventHandler {
void* std_Callable_base_lambda_898abd29_0_Get_BGSGameScriptCombatEventHandler(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_898abd29_0_Get_BGSGameScriptCombatEventHandler

// @f4 0x141306a30
namespace ns_std_Callable_base_lambda_898abd29_0_Get_BGSGameScriptCombatEventHandler_2 {
void* std_Callable_base_lambda_898abd29_0_Get_BGSGameScriptCombatEventHandler_2(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_898abd29_0_Get_BGSGameScriptCombatEventHandler_2

// @f4 0x141306a40
namespace ns_std_Func_impl_Get_lambda_39ffcfa6 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_39ffcfa6(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_39ffcfa6

// @f4 0x141306a50
namespace ns_std_Func_impl_Get_MagicEffectApplyRegistrationList {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_MagicEffectApplyRegistrationList(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_MagicEffectApplyRegistrationList

// @f4 0x141306a60
namespace ns_std_Func_impl_Get_HitRegistrationList {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_HitRegistrationList(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_HitRegistrationList

// @f4 0x141306a70
namespace ns_std_Func_impl_Get_RadiationDamageRegistrationList {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_RadiationDamageRegistrationList(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_RadiationDamageRegistrationList

// @f4 0x141306a80
namespace ns_std_Func_impl_Get_lambda_b3fc61b5 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_b3fc61b5(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_b3fc61b5

// @f4 0x141306a90
namespace ns_std_Func_impl_Get_lambda_c09462a9 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_c09462a9(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_c09462a9

// @f4 0x141306aa0
namespace ns_std_Func_class_Local_HitRegistrationList {
class NiPointer {
public:
    bool std_Func_class_Local_HitRegistrationList();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::std_Func_class_Local_HitRegistrationList()
{
    return pointer == this;
}
}   // namespace ns_std_Func_class_Local_HitRegistrationList

// @f4 0x141306ab0
namespace ns_std_Func_class_Local_MagicEffectApplyRegistrationList {
class NiPointer {
public:
    bool std_Func_class_Local_MagicEffectApplyRegistrationList();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::std_Func_class_Local_MagicEffectApplyRegistrationList()
{
    return pointer == this;
}
}   // namespace ns_std_Func_class_Local_MagicEffectApplyRegistrationList

// @f4 0x141306ac0
namespace ns_std_Func_class_Local_RadiationDamageRegistrationList {
class NiPointer {
public:
    bool std_Func_class_Local_RadiationDamageRegistrationList();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::std_Func_class_Local_RadiationDamageRegistrationList()
{
    return pointer == this;
}
}   // namespace ns_std_Func_class_Local_RadiationDamageRegistrationList

// @f4 0x141306ad0
namespace ns_std_Func_impl_Move_lambda_39ffcfa6 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_39ffcfa6;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's three captures.
struct ScriptArrayCallbackImpl3 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_39ffcfa6da85b565c1035d777af94bf4>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl3* ThreadScrapFunction_39ffcfa6_Move(const ScriptArrayCallbackImpl3* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl3* copy = static_cast<ScriptArrayCallbackImpl3*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl3*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl3)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_39ffcfa6;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_39ffcfa6

// @f4 0x141306b60
namespace ns_std_Func_impl_Move_MagicEffectApplyRegistrationList {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_MagicEffectApplyRegistrationList;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's four captures.
struct ScriptArrayCallbackImpl4 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_6ceeec5bb504410218d413efc75d68ec>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl4* ThreadScrapFunction_6ceeec5b_Move(const ScriptArrayCallbackImpl4* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl4* copy = static_cast<ScriptArrayCallbackImpl4*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl4*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl4)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_MagicEffectApplyRegistrationList;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_MagicEffectApplyRegistrationList

// @f4 0x141306bf0
namespace ns_std_Func_impl_Move_HitRegistrationList {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* std_Func_impl_vftable_HitRegistrationList[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Lambda
{
	void* f0;
	void* f8;
	void* f10;
	void* f18;
	void* f20;
	void* f28;
	void* f30;
	void* f38;
	void* f40;
	void* f48;
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(std_Func_impl_vftable_HitRegistrationList), kCallable(a) {}
};

void* std_Func_impl_Move_BSTSmartPointer(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = ScrapHeap_Allocate(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace ns_std_Func_impl_Move_HitRegistrationList

// @f4 0x141306cb0
namespace ns_std_Func_impl_Move_RadiationDamageRegistrationList {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_RadiationDamageRegistrationList;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's three captures.
struct ScriptArrayCallbackImpl3 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_898abd2961a84fe7b4220d0b27c32717>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl3* ThreadScrapFunction_898abd29_Move(const ScriptArrayCallbackImpl3* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl3* copy = static_cast<ScriptArrayCallbackImpl3*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl3*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl3)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_RadiationDamageRegistrationList;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_RadiationDamageRegistrationList

// @f4 0x141306d40
namespace ns_std_Func_impl_Move_lambda_b3fc61b5 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_b3fc61b5;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's four captures.
struct ScriptArrayCallbackImpl4 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_b3fc61b57caa2aa63196986f3e8b20fc>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl4* ThreadScrapFunction_b3fc61b5_Move(const ScriptArrayCallbackImpl4* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl4* copy = static_cast<ScriptArrayCallbackImpl4*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl4*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl4)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_b3fc61b5;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_b3fc61b5

// @f4 0x141306dd0
namespace ns_std_Func_impl_Move_lambda_c09462a9 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* std_Func_impl_vftable_lambda_c09462a9[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Lambda
{
	void* f0;
	void* f8;
	void* f10;
	void* f18;
	void* f20;
	void* f28;
	void* f30;
	void* f38;
	void* f40;
	void* f48;
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(std_Func_impl_vftable_lambda_c09462a9), kCallable(a) {}
};

void* std_Func_impl_Move_lambda_c09462a9(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = ScrapHeap_Allocate(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace ns_std_Func_impl_Move_lambda_c09462a9

// @f4 0x141306ec0
namespace ns_std_Func_impl_Target_type_lambda_39ffcfa6 {
// src: reasoned name

extern unsigned char lambda_39ffcfa6_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_39ffcfa6()
{
    return lambda_39ffcfa6_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_lambda_39ffcfa6

// @f4 0x141306ed0
namespace ns_std_Func_impl_Target_type_MagicEffectApplyRegistrationList {
// src: reasoned name

extern unsigned char lambda_6ceeec5b_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_MagicEffectApplyRegistrationList()
{
    return lambda_6ceeec5b_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_MagicEffectApplyRegistrationList

// @f4 0x141306ee0
namespace ns_std_Func_impl_Target_type_HitRegistrationList {
// src: reasoned name

extern unsigned char lambda_7afa60fa_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_HitRegistrationList()
{
    return lambda_7afa60fa_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_HitRegistrationList

// @f4 0x141306ef0
namespace ns_std_Func_impl_Target_type_RadiationDamageRegistrationList {
// src: reasoned name

extern unsigned char lambda_898abd29_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_RadiationDamageRegistrationList()
{
    return lambda_898abd29_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_RadiationDamageRegistrationList

// @f4 0x141306f00
namespace ns_std_Func_impl_Target_type_lambda_b3fc61b5 {
// src: reasoned name

extern unsigned char lambda_b3fc61b5_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_b3fc61b5()
{
    return lambda_b3fc61b5_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_lambda_b3fc61b5

// @f4 0x141306f10
namespace ns_std_Func_impl_Target_type_lambda_c09462a9 {
// src: reasoned name

extern unsigned char lambda_c09462a9_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_c09462a9()
{
    return lambda_c09462a9_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_lambda_c09462a9

// @f4 0x141306f20
namespace ns_std_Func_class_Tidy_HitRegistrationList {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_HitRegistrationList(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_HitRegistrationList

// @f4 0x141306f50
namespace ns_std_Func_class_Tidy_MagicEffectApplyRegistrationList {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_MagicEffectApplyRegistrationList(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_MagicEffectApplyRegistrationList

// @f4 0x141306f80
namespace ns_std_Func_class_Tidy_RadiationDamageRegistrationList {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_RadiationDamageRegistrationList(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_RadiationDamageRegistrationList

// @f4 0x141306fb0
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_39ffcfa6 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_39ffcfa6(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 40;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_39ffcfa6

// @f4 0x141307000
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_b3fc61b5 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_b3fc61b5(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 48;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_b3fc61b5

// @f4 0x141307050
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_c09462a9 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_c09462a9(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 96;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_c09462a9

// @f4 0x1413070a0
namespace ns_BSTThreadScrapSTLAllocator_allocate_RadiationDamageRegistrationList {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_RadiationDamageRegistrationList(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 40;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_RadiationDamageRegistrationList

// @f4 0x1413070f0
namespace ns_BSTThreadScrapSTLAllocator_allocate_MagicEffectApplyRegistrationList {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_MagicEffectApplyRegistrationList(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 48;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_MagicEffectApplyRegistrationList

// @f4 0x141307140
namespace ns_BSTThreadScrapSTLAllocator_allocate_HitRegistrationList {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_HitRegistrationList(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 96;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_HitRegistrationList

// @f4 0x141307210
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_39ffcfa6 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_39ffcfa6(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_39ffcfa6

// @f4 0x141307260
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_c09462a9 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_c09462a9(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_c09462a9

// @f4 0x1413072b0
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_b3fc61b5 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_b3fc61b5(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_b3fc61b5

// @f4 0x141307300
namespace ns_BSTThreadScrapSTLAllocator_deallocate_MagicEffectApplyRegistrationList {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_MagicEffectApplyRegistrationList(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_MagicEffectApplyRegistrationList

// @f4 0x141307350
namespace ns_BSTThreadScrapSTLAllocator_deallocate_HitRegistrationList {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_HitRegistrationList(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_HitRegistrationList

// @f4 0x1413073a0
namespace ns_BSTThreadScrapSTLAllocator_deallocate_RadiationDamageRegistrationList {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_RadiationDamageRegistrationList(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_RadiationDamageRegistrationList

// @f4 0x142ad2b10
namespace ns_init_DEG_15_BGSGameScriptCombatEventHandler {
extern float DEG_1_BGSGameScriptCombatEventHandler;
extern float DEG_15_BGSGameScriptCombatEventHandler;

// Derives one global setting from another at startup.
void init_DEG_15_BGSGameScriptCombatEventHandler()
{
    DEG_15_BGSGameScriptCombatEventHandler = DEG_1_BGSGameScriptCombatEventHandler * 15.0f;
}
}   // namespace ns_init_DEG_15_BGSGameScriptCombatEventHandler

// @f4 0x142ad2b30
namespace ns_init_DEG_1_BGSGameScriptCombatEventHandler {
extern float DEG_TO_RAD_BGSGameScriptCombatEventHandler;
extern float DEG_1_BGSGameScriptCombatEventHandler;

void init_DEG_1_BGSGameScriptCombatEventHandler()
{
    DEG_1_BGSGameScriptCombatEventHandler = DEG_TO_RAD_BGSGameScriptCombatEventHandler;
}
}   // namespace ns_init_DEG_1_BGSGameScriptCombatEventHandler

// @f4 0x142ad2b50
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSGameScriptCombatEventHandler {
extern unsigned char EmptyIdentifierSC_BGSGameScriptCombatEventHandler[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSGameScriptCombatEventHandler()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSGameScriptCombatEventHandler, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSGameScriptCombatEventHandler

// @f4 0x142ad2b60
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSGameScriptCombatEventHandler {
extern float fHk2BSScaleSC_BGSGameScriptCombatEventHandler;
extern float fBS2HkScaleSC_BGSGameScriptCombatEventHandler;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSGameScriptCombatEventHandler()
{
    fBS2HkScaleSC_BGSGameScriptCombatEventHandler = 1.0f / fHk2BSScaleSC_BGSGameScriptCombatEventHandler;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSGameScriptCombatEventHandler

// @f4 0x142ad2b80
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSGameScriptCombatEventHandler {
extern float DEG_15_BGSGameScriptCombatEventHandler;
extern float fMaxAngleToConsiderForwardC_BGSGameScriptCombatEventHandler;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSGameScriptCombatEventHandler()
{
    fMaxAngleToConsiderForwardC_BGSGameScriptCombatEventHandler = DEG_15_BGSGameScriptCombatEventHandler;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSGameScriptCombatEventHandler

// @f4 0x142ad2ba0
namespace ns_init_Movement_Constants_fSmallAngleS_BGSGameScriptCombatEventHandler {
extern float DEG_1_BGSGameScriptCombatEventHandler;
extern float fSmallAngleS_BGSGameScriptCombatEventHandler;

void init_Movement_Constants_fSmallAngleS_BGSGameScriptCombatEventHandler()
{
    fSmallAngleS_BGSGameScriptCombatEventHandler = DEG_1_BGSGameScriptCombatEventHandler;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSGameScriptCombatEventHandler

// @f4 0x142ad2bc0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSGameScriptCombatEventHandler {
extern float DEG_1_BGSGameScriptCombatEventHandler;
extern float fSmallAngleSpeedS_BGSGameScriptCombatEventHandler;

void init_Movement_Constants_fSmallAngleSpeedS_BGSGameScriptCombatEventHandler()
{
    fSmallAngleSpeedS_BGSGameScriptCombatEventHandler = DEG_1_BGSGameScriptCombatEventHandler;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSGameScriptCombatEventHandler

// @f4 0x142ad2be0
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptCombatEventHandler {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BGSGameScriptCombatEventHandler;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptCombatEventHandler();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptCombatEventHandler()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSGameScriptCombatEventHandler, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptCombatEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptCombatEventHandler

// @f4 0x142ad2c10
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptCombatEventHandler {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSGameScriptCombatEventHandler[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptCombatEventHandler();

void init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptCombatEventHandler()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSGameScriptCombatEventHandler, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptCombatEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptCombatEventHandler

// @f4 0x142ad2c40
namespace ns_init_GameScript_sOnHitEventC {
class BSFixedString;

extern BSFixedString sOnHitEventC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_GameScript_sOnHitEventC();
extern int atexit_atonexit(void (*cleanup)());

void init_GameScript_sOnHitEventC()
{
    BSFixedString_ctor_char(&sOnHitEventC, "OnHit");
    atexit_atonexit(atexit_GameScript_sOnHitEventC);
}
}   // namespace ns_init_GameScript_sOnHitEventC

// @f4 0x142ad2c70
namespace ns_init_GameScript_sOnMagicEffectApplyEventC {
class BSFixedString;

extern BSFixedString sOnMagicEffectApplyEventC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_GameScript_sOnMagicEffectApplyEventC();
extern int atexit_atonexit(void (*cleanup)());

void init_GameScript_sOnMagicEffectApplyEventC()
{
    BSFixedString_ctor_char(&sOnMagicEffectApplyEventC, "OnMagicEffectApply");
    atexit_atonexit(atexit_GameScript_sOnMagicEffectApplyEventC);
}
}   // namespace ns_init_GameScript_sOnMagicEffectApplyEventC

// @f4 0x142ad2ca0
namespace ns_init_GameScript_sOnRadiationDamageEventC {
class BSFixedString;

extern BSFixedString sOnRadiationDamageEventC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_GameScript_sOnRadiationDamageEventC();
extern int atexit_atonexit(void (*cleanup)());

void init_GameScript_sOnRadiationDamageEventC()
{
    BSFixedString_ctor_char(&sOnRadiationDamageEventC, "OnRadiationDamage");
    atexit_atonexit(atexit_GameScript_sOnRadiationDamageEventC);
}
}   // namespace ns_init_GameScript_sOnRadiationDamageEventC

// @f4 0x142ad2cd0
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameScriptCombatEventHandler {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BGSGameScriptCombatEventHandler;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptCombatEventHandler();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSGameScriptCombatEventHandler()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSGameScriptCombatEventHandler, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptCombatEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameScriptCombatEventHandler

// @f4 0x142ad2d00
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameScriptCombatEventHandler {
class BSFixedString;

extern BSFixedString sStateVarNameC_BGSGameScriptCombatEventHandler;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptCombatEventHandler();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSGameScriptCombatEventHandler()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSGameScriptCombatEventHandler, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptCombatEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameScriptCombatEventHandler

// @f4 0x142ad2d30
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptCombatEventHandler {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSGameScriptCombatEventHandler[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptCombatEventHandler();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptCombatEventHandler()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSGameScriptCombatEventHandler, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptCombatEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptCombatEventHandler

// @f4 0x142ad2d60
namespace ns_init_ScriptShared_sUserFlagConditional_BGSGameScriptCombatEventHandler {
class BSFixedString;

extern BSFixedString sUserFlagConditional_BGSGameScriptCombatEventHandler;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_ScriptShared_sUserFlagConditional_BGSGameScriptCombatEventHandler();
extern int atexit_atonexit(void (*cleanup)());

void init_ScriptShared_sUserFlagConditional_BGSGameScriptCombatEventHandler()
{
    BSFixedString_ctor_char(&sUserFlagConditional_BGSGameScriptCombatEventHandler, "conditional");
    atexit_atonexit(atexit_ScriptShared_sUserFlagConditional_BGSGameScriptCombatEventHandler);
}
}   // namespace ns_init_ScriptShared_sUserFlagConditional_BGSGameScriptCombatEventHandler

// @f4 0x142ad2d90
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSGameScriptCombatEventHandler {
extern float fBS2HkScaleSC_BGSGameScriptCombatEventHandler;
extern float vBS2HkScaleSC_BGSGameScriptCombatEventHandler;
extern float vBS2HkScaleSC_m128_f32_1_BGSGameScriptCombatEventHandler;
extern float vBS2HkScaleSC_m128_f32_2_BGSGameScriptCombatEventHandler;

void init_bhkConvert_vBS2HkScaleSC_BGSGameScriptCombatEventHandler()
{
	vBS2HkScaleSC_BGSGameScriptCombatEventHandler = fBS2HkScaleSC_BGSGameScriptCombatEventHandler;
	vBS2HkScaleSC_m128_f32_1_BGSGameScriptCombatEventHandler = fBS2HkScaleSC_BGSGameScriptCombatEventHandler;
	vBS2HkScaleSC_m128_f32_2_BGSGameScriptCombatEventHandler = fBS2HkScaleSC_BGSGameScriptCombatEventHandler;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSGameScriptCombatEventHandler

// @f4 0x142ad2dc0
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSGameScriptCombatEventHandler {
extern float fHk2BSScaleSC_BGSGameScriptCombatEventHandler;
extern float vHk2BSScaleSC_BGSGameScriptCombatEventHandler;
extern float vHk2BSScaleSC_m128_f32_1_BGSGameScriptCombatEventHandler;
extern float vHk2BSScaleSC_m128_f32_2_BGSGameScriptCombatEventHandler;

void init_bhkConvert_vHk2BSScaleSC_BGSGameScriptCombatEventHandler()
{
	vHk2BSScaleSC_BGSGameScriptCombatEventHandler = fHk2BSScaleSC_BGSGameScriptCombatEventHandler;
	vHk2BSScaleSC_m128_f32_1_BGSGameScriptCombatEventHandler = fHk2BSScaleSC_BGSGameScriptCombatEventHandler;
	vHk2BSScaleSC_m128_f32_2_BGSGameScriptCombatEventHandler = fHk2BSScaleSC_BGSGameScriptCombatEventHandler;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSGameScriptCombatEventHandler

// @f4 0x142bf7130
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSGameScriptCombatEventHandler {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSGameScriptCombatEventHandler

// @f4 0x142bf71c0
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptCombatEventHandler {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSGameScriptCombatEventHandler;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptCombatEventHandler() { BSFixedString_dtor(&sBaseObjectNameC_BGSGameScriptCombatEventHandler); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptCombatEventHandler

// @f4 0x142bf71d0
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptCombatEventHandler {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSGameScriptCombatEventHandler;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptCombatEventHandler() { BSFixedString_dtor(&sEmptyStateNameC_BGSGameScriptCombatEventHandler); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptCombatEventHandler

// @f4 0x142bf71e0
namespace ns_atexit_GameScript_sOnHitEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnHitEventC;
void BSFixedString_dtor(void *object);

void atexit_GameScript_sOnHitEventC() { BSFixedString_dtor(&sOnHitEventC); }
}   // namespace ns_atexit_GameScript_sOnHitEventC

// @f4 0x142bf71f0
namespace ns_atexit_GameScript_sOnMagicEffectApplyEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnMagicEffectApplyEventC;
void BSFixedString_dtor(void *object);

void atexit_GameScript_sOnMagicEffectApplyEventC() { BSFixedString_dtor(&sOnMagicEffectApplyEventC); }
}   // namespace ns_atexit_GameScript_sOnMagicEffectApplyEventC

// @f4 0x142bf7200
namespace ns_atexit_GameScript_sOnRadiationDamageEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnRadiationDamageEventC;
void BSFixedString_dtor(void *object);

void atexit_GameScript_sOnRadiationDamageEventC() { BSFixedString_dtor(&sOnRadiationDamageEventC); }
}   // namespace ns_atexit_GameScript_sOnRadiationDamageEventC

// @f4 0x142bf7210
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptCombatEventHandler {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSGameScriptCombatEventHandler;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptCombatEventHandler() { BSFixedString_dtor(&sSelfVarNameC_BGSGameScriptCombatEventHandler); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptCombatEventHandler

// @f4 0x142bf7220
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptCombatEventHandler {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSGameScriptCombatEventHandler;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptCombatEventHandler() { BSFixedString_dtor(&sStateVarNameC_BGSGameScriptCombatEventHandler); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptCombatEventHandler

// @f4 0x142bf7230
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptCombatEventHandler {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSGameScriptCombatEventHandler;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptCombatEventHandler() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSGameScriptCombatEventHandler); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptCombatEventHandler

// @f4 0x142bf7240
namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSGameScriptCombatEventHandler {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUserFlagConditional_BGSGameScriptCombatEventHandler;
void BSFixedString_dtor(void *object);

void atexit_ScriptShared_sUserFlagConditional_BGSGameScriptCombatEventHandler() { BSFixedString_dtor(&sUserFlagConditional_BGSGameScriptCombatEventHandler); }
}   // namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSGameScriptCombatEventHandler
