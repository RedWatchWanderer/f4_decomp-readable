// Functions of game/script/eventhandlers/BGSGameScriptCombatEventHandler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <new>

// @f4 0x141303580
namespace ns_BSTHashMapBase_QSize_BGSGameScriptCombatEventHandler_5 {
struct BSTHashMapBase_QSize_BGSGameScriptCombatEventHandler_5_Range {
    uint8_t base[0xc];
    int32_t end;
    int32_t start;
};

// Returns the length of the range (end minus start).
int32_t BSTHashMapBase_QSize_BGSGameScriptCombatEventHandler_5(BSTHashMapBase_QSize_BGSGameScriptCombatEventHandler_5_Range* range)
{
    return range->end - range->start;
}
}   // namespace ns_BSTHashMapBase_QSize_BGSGameScriptCombatEventHandler_5

// @f4 0x141303590
namespace ns_BSTSetBase_QSize_BGSGameScriptCombatEventHandler {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int BSTSetBase_QSize_BGSGameScriptCombatEventHandler(Obj* self) { return self->m_a - self->m_b; }
}   // namespace ns_BSTSetBase_QSize_BGSGameScriptCombatEventHandler

// @f4 0x1413035a0
namespace ns_BSTScatterTableBase_QSizeImpl_BGSGameScriptCombatEventHandler {
struct Record
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl_BGSGameScriptCombatEventHandler(const Record* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_BGSGameScriptCombatEventHandler

// @f4 0x1413035b0
namespace ns_BSTScatterTableBase_QSizeImpl_BGSGameScriptCombatEventHandler_2 {
struct Record
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl_BGSGameScriptCombatEventHandler_2(const Record* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_BGSGameScriptCombatEventHandler_2

// @f4 0x1413035c0
namespace ns_BSTScatterTableBase_QSizeImpl_BGSGameScriptCombatEventHandler_3 {
struct Record
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl_BGSGameScriptCombatEventHandler_3(const Record* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_BGSGameScriptCombatEventHandler_3

// @f4 0x1413035d0
namespace ns_BSTScatterTableBase_QSizeImpl_BGSGameScriptCombatEventHandler_4 {
struct Record
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl_BGSGameScriptCombatEventHandler_4(const Record* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_BGSGameScriptCombatEventHandler_4

// @f4 0x1413035e0
namespace ns_BSTScatterTableBase_QSizeImpl_BGSGameScriptCombatEventHandler_5 {
struct Record
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl_BGSGameScriptCombatEventHandler_5(const Record* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_BGSGameScriptCombatEventHandler_5

// @f4 0x1413035f0
namespace ns_BSTScatterTableBase_QSizeImpl_BGSGameScriptCombatEventHandler_6 {
struct Record
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl_BGSGameScriptCombatEventHandler_6(const Record* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_BGSGameScriptCombatEventHandler_6

// @f4 0x141303600
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSGameScriptCombatEventHandler {
extern char BSTScatterTableKernel_deadbeef_279;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_BGSGameScriptCombatEventHandler() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_BGSGameScriptCombatEventHandler() const
{
    return &BSTScatterTableKernel_deadbeef_279;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSGameScriptCombatEventHandler

// @f4 0x141303610
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSGameScriptCombatEventHandler_2 {
extern char BSTScatterTableKernel_deadbeef_283;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_BGSGameScriptCombatEventHandler_2() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_BGSGameScriptCombatEventHandler_2() const
{
    return &BSTScatterTableKernel_deadbeef_283;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSGameScriptCombatEventHandler_2

// @f4 0x141303620
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSGameScriptCombatEventHandler_3 {
extern char BSTScatterTableKernel_deadbeef_284;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_BGSGameScriptCombatEventHandler_3() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_BGSGameScriptCombatEventHandler_3() const
{
    return &BSTScatterTableKernel_deadbeef_284;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSGameScriptCombatEventHandler_3

// @f4 0x141303630
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSGameScriptCombatEventHandler_4 {
extern char BSTScatterTableKernel_deadbeef_280;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_BGSGameScriptCombatEventHandler_4() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_BGSGameScriptCombatEventHandler_4() const
{
    return &BSTScatterTableKernel_deadbeef_280;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSGameScriptCombatEventHandler_4

// @f4 0x141303640
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSGameScriptCombatEventHandler_5 {
extern char BSTScatterTableKernel_deadbeef_281;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_BGSGameScriptCombatEventHandler_5() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_BGSGameScriptCombatEventHandler_5() const
{
    return &BSTScatterTableKernel_deadbeef_281;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSGameScriptCombatEventHandler_5

// @f4 0x141303650
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSGameScriptCombatEventHandler_6 {
extern char BSTScatterTableKernel_deadbeef_282;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_BGSGameScriptCombatEventHandler_6() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_BGSGameScriptCombatEventHandler_6() const
{
    return &BSTScatterTableKernel_deadbeef_282;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSGameScriptCombatEventHandler_6

// @f4 0x141303660
namespace ns_BSScript_TypeTraits_BGSProjectile_QTypeInfo {
extern "C" uint64_t* BSScript_TypeInfo_ctor_BSScriptTypeInfo(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* BSScript_TypeTraits_BGSProjectile_QTypeInfo(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 51, &p)) {
        src = BSScript_TypeInfo_ctor_BSScriptTypeInfo(&tmp1, &p, 0);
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
extern "C" uint64_t* BSScript_TypeInfo_ctor_BSScriptTypeInfo(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* BSScript_TypeTraits_EffectSetting_QTypeInfo(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 21, &p)) {
        src = BSScript_TypeInfo_ctor_BSScriptTypeInfo(&tmp1, &p, 0);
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
namespace ns_BSTScatterTableBase_Rehash_BGSGameScriptCombatEventHandler {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned int* hash, unsigned __int64 key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_BGSGameScriptCombatEventHandler
{
    unsigned __int64 key;
    Entry_BSTScatterTableBase_Rehash_BGSGameScriptCombatEventHandler* next;
};

struct Table_BSTScatterTableBase_Rehash_BGSGameScriptCombatEventHandler
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_BGSGameScriptCombatEventHandler* entries;
};

void BSTScatterTableKernel_SetAt_BGSGameScriptCombatEventHandler_7(Table_BSTScatterTableBase_Rehash_BGSGameScriptCombatEventHandler* table, Entry_BSTScatterTableBase_Rehash_BGSGameScriptCombatEventHandler* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_BGSGameScriptCombatEventHandler* source);

void BSTScatterTableBase_Rehash_BGSGameScriptCombatEventHandler(Table_BSTScatterTableBase_Rehash_BGSGameScriptCombatEventHandler* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_BGSGameScriptCombatEventHandler* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_BGSGameScriptCombatEventHandler* entries = (Entry_BSTScatterTableBase_Rehash_BGSGameScriptCombatEventHandler*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_BGSGameScriptCombatEventHandler), 0, false);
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
        Entry_BSTScatterTableBase_Rehash_BGSGameScriptCombatEventHandler* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_BGSGameScriptCombatEventHandler_7(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSGameScriptCombatEventHandler

// @f4 0x141303930
namespace ns_BSTScatterTableBase_Rehash_BGSGameScriptCombatEventHandler_2 {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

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
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_BGSGameScriptCombatEventHandler_8(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_BGSGameScriptCombatEventHandler_2(ScatterTable* table)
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
			BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_BGSGameScriptCombatEventHandler_8(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSGameScriptCombatEventHandler_2

// @f4 0x141303a40
namespace ns_BSTScatterTableBase_Rehash_BGSGameScriptCombatEventHandler_3 {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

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
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_BGSGameScriptCombatEventHandler_9(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_BGSGameScriptCombatEventHandler_3(ScatterTable* table)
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
			BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_BGSGameScriptCombatEventHandler_9(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSGameScriptCombatEventHandler_3

// @f4 0x141303b50
namespace ns_BSTScatterTableBase_Rehash_BGSGameScriptCombatEventHandler_4 {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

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
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_BGSGameScriptCombatEventHandler_10(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_BGSGameScriptCombatEventHandler_4(ScatterTable* table)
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
			BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_BGSGameScriptCombatEventHandler_10(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSGameScriptCombatEventHandler_4

// @f4 0x141303c60
namespace ns_BSTScatterTableBase_Rehash_BGSGameScriptCombatEventHandler_5 {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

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
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_BGSGameScriptCombatEventHandler_11(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_BGSGameScriptCombatEventHandler_5(ScatterTable* table)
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
			BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_BGSGameScriptCombatEventHandler_11(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSGameScriptCombatEventHandler_5

// @f4 0x141303d70
namespace ns_BSTScatterTableBase_Rehash_BGSGameScriptCombatEventHandler_6 {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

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
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_BGSGameScriptCombatEventHandler_12(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_BGSGameScriptCombatEventHandler_6(ScatterTable* table)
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
			BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_BGSGameScriptCombatEventHandler_12(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSGameScriptCombatEventHandler_6

// @f4 0x141303ea0
namespace ns_BSTSmartPointerIntrusiveRefCount_Release_GameScript_Internal_HitRegistrationList {
// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Clear the contents, calling `destroy` for each item.
void BSTScatterTableBase_KillTable_BGSGameScriptCombatEventHandler_2(void* contents, void (*destroy)(void* item), bool release);
// The per-item destroy callback.
void BSTScatterTableKernel_NoOpFunctor_BGSGameScriptCombatEventHandler_2_address(void* item);

// A BSIntrusiveRefCounted container.
struct Shared {
    long refCount;      // 00
    char pad04[0xc];
    char contents[8];   // 10
};

// Drop a reference to `shared`; the last one clears and frees it.
void BSTSmartPointerIntrusiveRefCount_Release_GameScript_Internal_HitRegistrationList(Shared* shared)
{
    if (shared != NULL && _InterlockedDecrement(&shared->refCount) == 0)
    {
        BSTScatterTableBase_KillTable_BGSGameScriptCombatEventHandler_2(shared->contents, BSTScatterTableKernel_NoOpFunctor_BGSGameScriptCombatEventHandler_2_address, true);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, shared, false);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_Release_GameScript_Internal_HitRegistrationList

// @f4 0x141303f20
namespace ns_BSTSmartPointerIntrusiveRefCount_Release_GameScript_Internal_MagicEffectApplyRegistrationList {
// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Clear the contents, calling `destroy` for each item.
void BSTScatterTableBase_KillTable_BGSGameScriptCombatEventHandler_3(void* contents, void (*destroy)(void* item), bool release);
// The per-item destroy callback.
void BSTScatterTableKernel_NoOpFunctor_BGSGameScriptCombatEventHandler_3_address(void* item);

// A BSIntrusiveRefCounted container.
struct Shared {
    long refCount;      // 00
    char pad04[0xc];
    char contents[8];   // 10
};

// Drop a reference to `shared`; the last one clears and frees it.
void BSTSmartPointerIntrusiveRefCount_Release_GameScript_Internal_MagicEffectApplyRegistrationList(Shared* shared)
{
    if (shared != NULL && _InterlockedDecrement(&shared->refCount) == 0)
    {
        BSTScatterTableBase_KillTable_BGSGameScriptCombatEventHandler_3(shared->contents, BSTScatterTableKernel_NoOpFunctor_BGSGameScriptCombatEventHandler_3_address, true);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, shared, false);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_Release_GameScript_Internal_MagicEffectApplyRegistrationList

// @f4 0x141303f80
namespace ns_BSTSmartPointerIntrusiveRefCount_Release_GameScript_Internal_RadiationDamageRegistrationList {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);
void BSTScatterTableKernel_NoOpFunctor_BGSGameScriptCombatEventHandler(void* entry);
void BSTScatterTableBase_KillTable_BGSGameScriptCombatEventHandler(void* table, void (*visit)(void* entry), bool clear);

struct Shared
{
    volatile long refCount;     // 0x00
    char pad04[0xc];
    char table[0x8];            // 0x10
};

// Drops a reference; the last one clears the table with BSTScatterTableKernel_NoOpFunctor_BGSGameScriptCombatEventHandler and frees the object.
void BSTSmartPointerIntrusiveRefCount_Release_GameScript_Internal_RadiationDamageRegistrationList(Shared* shared)
{
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
    {
        BSTScatterTableBase_KillTable_BGSGameScriptCombatEventHandler(shared->table, BSTScatterTableKernel_NoOpFunctor_BGSGameScriptCombatEventHandler, true);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, shared, false);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_Release_GameScript_Internal_RadiationDamageRegistrationList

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
namespace ns_BSTHashMapBase_Remove_BGSGameScriptCombatEventHandler {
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

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptCombatEventHandler_2(ScatterTable* table, HashEntry* entries, uint32_t hash,
                   const uint64_t& key, bool* removedValue);

inline bool ScatterTable::Remove(const uint64_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, key, 0);

    bool removedValue;
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptCombatEventHandler_2(this, entries, hash, key, &removedValue);
}

bool BSTHashMapBase_Remove_BGSGameScriptCombatEventHandler(Registry* registry, const uint64_t& key)
{
    return registry->table.Remove(key);
}
}   // namespace ns_BSTHashMapBase_Remove_BGSGameScriptCombatEventHandler

// @f4 0x1413040f0
namespace ns_BSTHashMapBase_Remove_BGSGameScriptCombatEventHandler_2 {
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

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptCombatEventHandler_3(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_BGSGameScriptCombatEventHandler_2(UnkOwner* owner, uint64_t* key)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptCombatEventHandler_3(table, table->unk20, hash, key, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_BGSGameScriptCombatEventHandler_2

// @f4 0x141304140
namespace ns_BSTHashMapBase_Remove_BGSGameScriptCombatEventHandler_3 {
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

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptCombatEventHandler_4(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_BGSGameScriptCombatEventHandler_3(UnkOwner* owner, uint64_t* key)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptCombatEventHandler_4(table, table->unk20, hash, key, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_BGSGameScriptCombatEventHandler_3

// @f4 0x141304190
namespace ns_BSTHashMapBase_Remove_BGSGameScriptCombatEventHandler_4 {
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

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptCombatEventHandler_5(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_BGSGameScriptCombatEventHandler_4(UnkOwner* owner, uint64_t* key)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptCombatEventHandler_5(table, table->unk20, hash, key, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_BGSGameScriptCombatEventHandler_4

// @f4 0x1413041e0
namespace ns_BSTHashMapBase_Remove_BGSGameScriptCombatEventHandler_5 {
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

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptCombatEventHandler_6(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_BGSGameScriptCombatEventHandler_5(UnkOwner* owner, uint64_t* key)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptCombatEventHandler_6(table, table->unk20, hash, key, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_BGSGameScriptCombatEventHandler_5

// @f4 0x141304230
namespace ns_BSTScatterTableKernel_Remove_BGSGameScriptCombatEventHandler {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptCombatEventHandler(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_BGSGameScriptCombatEventHandler(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptCombatEventHandler(self, a, b, c, scratch);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BGSGameScriptCombatEventHandler

// @f4 0x141304250
namespace ns_BSTScatterTableKernel_Remove_BGSGameScriptCombatEventHandler_2 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptCombatEventHandler_2(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_BGSGameScriptCombatEventHandler_2(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptCombatEventHandler_2(self, a, b, c, scratch);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BGSGameScriptCombatEventHandler_2

// @f4 0x141304270
namespace ns_BSTScatterTableKernel_Remove_BGSGameScriptCombatEventHandler_3 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptCombatEventHandler_3(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_BGSGameScriptCombatEventHandler_3(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptCombatEventHandler_3(self, a, b, c, scratch);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BGSGameScriptCombatEventHandler_3

// @f4 0x141304290
namespace ns_BSTScatterTableKernel_Remove_BGSGameScriptCombatEventHandler_4 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptCombatEventHandler_4(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_BGSGameScriptCombatEventHandler_4(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptCombatEventHandler_4(self, a, b, c, scratch);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BGSGameScriptCombatEventHandler_4

// @f4 0x1413042b0
namespace ns_BSTScatterTableKernel_Remove_BGSGameScriptCombatEventHandler_5 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptCombatEventHandler_5(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_BGSGameScriptCombatEventHandler_5(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptCombatEventHandler_5(self, a, b, c, scratch);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BGSGameScriptCombatEventHandler_5

// @f4 0x1413042d0
namespace ns_BSTScatterTableKernel_Remove_BGSGameScriptCombatEventHandler_6 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptCombatEventHandler_6(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_BGSGameScriptCombatEventHandler_6(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptCombatEventHandler_6(self, a, b, c, scratch);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BGSGameScriptCombatEventHandler_6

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
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);
// Removes the entry for key; removed receives a one-byte result.
bool BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptCombatEventHandler_2(Table* table, TableEntry* entries, uint32_t hash, const uint64_t* key,
                   uint8_t* removed);

// Removes key from the owner's table.
bool GameScript_Internal_HitRegistrationList_RemoveAllRegistrations(TableOwner* owner, const uint64_t* key)
{
    Table* table = &owner->table;
    uint8_t removed;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptCombatEventHandler_2(table, table->entries, hash, key, &removed);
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
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);
// Removes the entry for key; removed receives a one-byte result.
bool BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptCombatEventHandler_3(Table* table, TableEntry* entries, uint32_t hash, const uint64_t* key,
                   uint8_t* removed);

// Removes key from the owner's table.
bool GameScript_Internal_MagicEffectApplyRegistrationList_RemoveAllRegistrations(TableOwner* owner, const uint64_t* key)
{
    Table* table = &owner->table;
    uint8_t removed;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptCombatEventHandler_3(table, table->entries, hash, key, &removed);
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
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);
// Removes the entry for key; removed receives a one-byte result.
bool BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptCombatEventHandler(Table* table, TableEntry* entries, uint32_t hash, const uint64_t* key,
                   uint8_t* removed);

// Removes key from the owner's table.
bool GameScript_Internal_RadiationDamageRegistrationList_RemoveAllRegistrations(TableOwner* owner, const uint64_t* key)
{
    Table* table = &owner->table;
    uint8_t removed;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptCombatEventHandler(table, table->entries, hash, key, &removed);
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
namespace ns_BSTArray_RemoveAt_BSTArrayIterator_GameScript_MagicEffectApplyFilter {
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
}   // namespace ns_BSTArray_RemoveAt_BSTArrayIterator_GameScript_MagicEffectApplyFilter

// @f4 0x141304540
namespace ns_BSTScatterTableBase_RemoveAtImpl_BGSGameScriptCombatEventHandler {
extern "C" {
    void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, int seed);
    void BSTScatterTableEntry_operator_assign_BGSGameScriptCombatEventHandler(void* dst, const void* src);
    void BSTScatterTableDefaultKVStorage_dtor_BGSGameScriptCombatEventHandler(void* slot);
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
                BSCRC32_GenerateCRC_u_int_u_int64_u_int(&h, cur->key, 0);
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
                BSTScatterTableEntry_operator_assign_BGSGameScriptCombatEventHandler(cur, next);
                if (next < cur) {
                    ++cur;
                }
                toFree = next;
            }
            toFree->next = 0;
            BSTScatterTableDefaultKVStorage_dtor_BGSGameScriptCombatEventHandler(toFree);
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
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_BGSGameScriptCombatEventHandler

// @f4 0x141304630
namespace ns_BSTScatterTableBase_RemoveAtImpl_BGSGameScriptCombatEventHandler_2 {
extern "C" {
    void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, int seed);
    void BSTScatterTableEntry_operator_assign_BGSGameScriptCombatEventHandler_2(void* dst, const void* src);
    void BSTScatterTableDefaultKVStorage_dtor_BGSGameScriptCombatEventHandler_2(void* slot);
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
                BSCRC32_GenerateCRC_u_int_u_int64_u_int(&h, cur->key, 0);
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
                BSTScatterTableEntry_operator_assign_BGSGameScriptCombatEventHandler_2(cur, next);
                if (next < cur) {
                    ++cur;
                }
                toFree = next;
            }
            toFree->next = 0;
            BSTScatterTableDefaultKVStorage_dtor_BGSGameScriptCombatEventHandler_2(toFree);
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
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_BGSGameScriptCombatEventHandler_2

// @f4 0x141304720
namespace ns_BSTScatterTableBase_RemoveAtImpl_BGSGameScriptCombatEventHandler_3 {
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

extern void BSTScatterTableEntry_dtor_BGSGameScriptCombatEventHandler_2(HashEntry* entry);
extern void BSTSmartPointer_operator_assign_BGSGameScriptCombatEventHandler_2(Value* destination, Value* source);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

static inline bool IsEmpty(const HashEntry* current, const HashEntry* end)
{
    return current < end && current->next == 0;
}

// Removes the entry an iterator refers to and returns an iterator at the next occupied entry.
HashIterator* BSTScatterTableBase_RemoveAtImpl_BGSGameScriptCombatEventHandler(HashTable* table, HashIterator* result, HashIterator* position)
{
    HashEntry* entry = position->current;
    if (entry) {
        HashEntry* next = entry->next;
        if (next) {
            HashEntry* removed;
            if (next == table->chainEnd) {
                uint32_t hash;
                BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, entry->key, 0);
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
                BSTSmartPointer_operator_assign_BGSGameScriptCombatEventHandler_2(&entry->value, &next->value);
                entry->next = next->next;
                if (next < entry)
                    ++entry;
                removed = next;
            }
            BSTScatterTableEntry_dtor_BGSGameScriptCombatEventHandler_2(removed);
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
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_BGSGameScriptCombatEventHandler_3

// @f4 0x141304820
namespace ns_BSTScatterTableBase_RemoveAtImpl_BGSGameScriptCombatEventHandler_4 {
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

extern void BSTScatterTableEntry_dtor_BGSGameScriptCombatEventHandler_3(HashEntry* entry);
extern void BSTSmartPointer_operator_assign_BGSGameScriptCombatEventHandler_4(Value* destination, Value* source);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

static inline bool IsEmpty(const HashEntry* current, const HashEntry* end)
{
    return current < end && current->next == 0;
}

// Removes the entry an iterator refers to and returns an iterator at the next occupied entry.
HashIterator* BSTScatterTableBase_RemoveAtImpl_BGSGameScriptCombatEventHandler_2(HashTable* table, HashIterator* result, HashIterator* position)
{
    HashEntry* entry = position->current;
    if (entry) {
        HashEntry* next = entry->next;
        if (next) {
            HashEntry* removed;
            if (next == table->chainEnd) {
                uint32_t hash;
                BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, entry->key, 0);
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
                BSTSmartPointer_operator_assign_BGSGameScriptCombatEventHandler_4(&entry->value, &next->value);
                entry->next = next->next;
                if (next < entry)
                    ++entry;
                removed = next;
            }
            BSTScatterTableEntry_dtor_BGSGameScriptCombatEventHandler_3(removed);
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
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_BGSGameScriptCombatEventHandler_4

// @f4 0x141304920
namespace ns_BSTScatterTableBase_RemoveAtImpl_BGSGameScriptCombatEventHandler_5 {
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

extern void BSTScatterTableEntry_dtor_BGSGameScriptCombatEventHandler_4(HashEntry* entry);
extern void BSTSmartPointer_operator_assign_BGSGameScriptCombatEventHandler_5(Value* destination, Value* source);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

static inline bool IsEmpty(const HashEntry* current, const HashEntry* end)
{
    return current < end && current->next == 0;
}

// Removes the entry an iterator refers to and returns an iterator at the next occupied entry.
HashIterator* BSTScatterTableBase_RemoveAtImpl_BGSGameScriptCombatEventHandler_3(HashTable* table, HashIterator* result, HashIterator* position)
{
    HashEntry* entry = position->current;
    if (entry) {
        HashEntry* next = entry->next;
        if (next) {
            HashEntry* removed;
            if (next == table->chainEnd) {
                uint32_t hash;
                BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, entry->key, 0);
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
            BSTScatterTableEntry_dtor_BGSGameScriptCombatEventHandler_4(removed);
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
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_BGSGameScriptCombatEventHandler_5

// @f4 0x141304a20
namespace ns_BSTSetBase_RemoveElement_BGSGameScriptCombatEventHandler {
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

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptCombatEventHandler(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTSetBase_RemoveElement_BGSGameScriptCombatEventHandler(UnkOwner* owner, uint64_t* key)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptCombatEventHandler(table, table->unk20, hash, key, &result);
}
}   // namespace ns_BSTSetBase_RemoveElement_BGSGameScriptCombatEventHandler

// @f4 0x141304a70
namespace ns_BSTArray_GameScript_HitFilter_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator_GameScript_HitFilter {
// BSTArray_GameScript_HitFilter_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator_GameScript_HitFilter: removes the 0x28-byte record an iterator points at from an array without keeping the order: the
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
    RecordIterator BSTArray_GameScript_HitFilter_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator_GameScript_HitFilter(RecordIterator position);

    Record* data() { return static_cast<Record*>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

RecordIterator RecordArray::BSTArray_GameScript_HitFilter_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator_GameScript_HitFilter(RecordIterator position)
{
    uint32_t index = static_cast<uint32_t>(position.record - data());
    uint32_t tail = base.size - index - 1;
    uint32_t moveCount = tail < 1 ? tail : 1;
    base.MoveItems(allocator.data, index, base.size - moveCount, moveCount, sizeof(Record));
    if (--base.size == 0)
        return RecordIterator(0);
    return RecordIterator(data() + index);
}
}   // namespace ns_BSTArray_GameScript_HitFilter_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator_GameScript_HitFilter

// @f4 0x141304b20
namespace ns_BSTArray_GameScript_HitFilter_BSTArrayHeapAllocator_RemoveFast_u_int_u_int {
void BSTArray_GameScript_HitFilter_BSTArrayHeapAllocator_RemoveFast_u_int_u_int(void* storage, uint32_t first, uint32_t count)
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
}   // namespace ns_BSTArray_GameScript_HitFilter_BSTArrayHeapAllocator_RemoveFast_u_int_u_int

// @f4 0x141304b80
namespace ns_BSTArray_RemoveFast_BSTArrayIterator_GameScript_MagicEffectApplyFilter {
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
}   // namespace ns_BSTArray_RemoveFast_BSTArrayIterator_GameScript_MagicEffectApplyFilter

// @f4 0x141304c10
namespace ns_BSTArray_RemoveFast_BGSGameScriptCombatEventHandler {
void BSTArray_RemoveFast_BGSGameScriptCombatEventHandler(void* storage, uint32_t first, uint32_t count)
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
}   // namespace ns_BSTArray_RemoveFast_BGSGameScriptCombatEventHandler

// @f4 0x141304c70
namespace ns_BSTScatterTableBase_RemoveImpl_BGSGameScriptCombatEventHandler {
struct HashMap
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptCombatEventHandler(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_BGSGameScriptCombatEventHandler(HashMap* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptCombatEventHandler(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BGSGameScriptCombatEventHandler

// @f4 0x141304cc0
namespace ns_BSTScatterTableBase_RemoveImpl_BGSGameScriptCombatEventHandler_2 {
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

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptCombatEventHandler_2(ScatterTable* table, HashEntry* entries, uint32_t hash,
                   const uint64_t& key, bool* removedValue);

bool BSTScatterTableBase_RemoveImpl_BGSGameScriptCombatEventHandler_2(ScatterTable* table, const uint64_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, key, 0);

    bool removedValue;
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptCombatEventHandler_2(table, table->entries, hash, key, &removedValue);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BGSGameScriptCombatEventHandler_2

// @f4 0x141304d10
namespace ns_BSTScatterTableBase_RemoveImpl_BGSGameScriptCombatEventHandler_3 {
struct HashMap
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptCombatEventHandler_3(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_BGSGameScriptCombatEventHandler_3(HashMap* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptCombatEventHandler_3(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BGSGameScriptCombatEventHandler_3

// @f4 0x141304d60
namespace ns_BSTScatterTableBase_RemoveImpl_BGSGameScriptCombatEventHandler_4 {
struct HashMap
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptCombatEventHandler_4(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_BGSGameScriptCombatEventHandler_4(HashMap* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptCombatEventHandler_4(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BGSGameScriptCombatEventHandler_4

// @f4 0x141304db0
namespace ns_BSTScatterTableBase_RemoveImpl_BGSGameScriptCombatEventHandler_5 {
struct HashMap
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptCombatEventHandler_5(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_BGSGameScriptCombatEventHandler_5(HashMap* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptCombatEventHandler_5(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BGSGameScriptCombatEventHandler_5

// @f4 0x141304e00
namespace ns_BSTScatterTableBase_RemoveImpl_BGSGameScriptCombatEventHandler_6 {
struct HashMap
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptCombatEventHandler_6(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_BGSGameScriptCombatEventHandler_6(HashMap* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptCombatEventHandler_6(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BGSGameScriptCombatEventHandler_6

// @f4 0x141304ea0
namespace ns_BSTScatterTableBase_ReserveImpl_BGSGameScriptCombatEventHandler {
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
void BSTScatterTableBase_ReserveImpl_BGSGameScriptCombatEventHandler(SlotTable* table, uint32_t count)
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
}   // namespace ns_BSTScatterTableBase_ReserveImpl_BGSGameScriptCombatEventHandler

// @f4 0x141304f60
namespace ns_BSTScatterTableBase_ReserveImpl_BGSGameScriptCombatEventHandler_2 {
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
void BSTScatterTableBase_ReserveImpl_BGSGameScriptCombatEventHandler_2(SlotTable* table, uint32_t count)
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
}   // namespace ns_BSTScatterTableBase_ReserveImpl_BGSGameScriptCombatEventHandler_2

// @f4 0x141305020
namespace ns_BSTScatterTableBase_ReserveImpl_BGSGameScriptCombatEventHandler_3 {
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
void BSTScatterTableBase_ReserveImpl_BGSGameScriptCombatEventHandler_3(SlotTable* table, uint32_t count)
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
}   // namespace ns_BSTScatterTableBase_ReserveImpl_BGSGameScriptCombatEventHandler_3

// @f4 0x1413050e0
namespace ns_BSTScatterTableBase_ReserveImpl_BGSGameScriptCombatEventHandler_4 {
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
void BSTScatterTableBase_ReserveImpl_BGSGameScriptCombatEventHandler_4(SlotTable* table, uint32_t count)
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
}   // namespace ns_BSTScatterTableBase_ReserveImpl_BGSGameScriptCombatEventHandler_4

// @f4 0x1413051a0
namespace ns_BSTScatterTableBase_ReserveImpl_BGSGameScriptCombatEventHandler_5 {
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
void BSTScatterTableBase_ReserveImpl_BGSGameScriptCombatEventHandler_5(SlotTable* table, uint32_t count)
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
}   // namespace ns_BSTScatterTableBase_ReserveImpl_BGSGameScriptCombatEventHandler_5

// @f4 0x141305350
namespace ns_BSTScatterTableDefaultKVStorage_Set_BGSGameScriptCombatEventHandler {
extern "C" void BSTSmartPointer_operator_assign_BGSGameScriptAnimCallbackMgr_4(void* self);
extern "C" void GameScript_HitFilterSet_scalar_deleting_dtor(void* self, int flags);

struct BSTScatterTableDefaultKVStorage_Set_BGSGameScriptAnimCallbackMgr_Struct
{
    uint64_t unk00;
    long* refCount;
};

extern "C" void BSTScatterTableDefaultKVStorage_Set_BGSGameScriptCombatEventHandler(BSTScatterTableDefaultKVStorage_Set_BGSGameScriptAnimCallbackMgr_Struct* self, BSTScatterTableDefaultKVStorage_Set_BGSGameScriptAnimCallbackMgr_Struct* other)
{
    BSTSmartPointer_operator_assign_BGSGameScriptAnimCallbackMgr_4(self);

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
}   // namespace ns_BSTScatterTableDefaultKVStorage_Set_BGSGameScriptCombatEventHandler

// @f4 0x1413053a0
namespace ns_BSTScatterTableDefaultKVStorage_Set_BGSGameScriptCombatEventHandler_2 {
// A reference-counted object: the count lives at offset 0.
struct RefCountedObject {
    volatile long refCount;
};

// A holder whose tracked pointer lives at offset 8.
struct RefCountHolder {
    void* unk00;
    RefCountedObject* tracked;
};

extern "C" void BSTSmartPointer_operator_assign_BGSGameScriptAnimCallbackMgr_4(void* a, void* b, void* c, void* d);
extern "C" void GameScript_HitFilterSet_scalar_deleting_dtor(void* object, int reason);

void BSTScatterTableDefaultKVStorage_Set_BGSGameScriptCombatEventHandler_2(RefCountHolder* holder, void* arg2, RefCountedObject** newSlot, void* arg4)
{
    BSTSmartPointer_operator_assign_BGSGameScriptAnimCallbackMgr_4(holder, arg2, newSlot, arg4);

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
}   // namespace ns_BSTScatterTableDefaultKVStorage_Set_BGSGameScriptCombatEventHandler_2

// @f4 0x1413053f0
namespace ns_BSTScatterTableDefaultKVStorage_Set_BGSGameScriptCombatEventHandler_3 {
extern "C" void BSTSmartPointer_operator_assign_BGSGameScriptAnimCallbackMgr_4(void* self);
extern "C" void GameScript_MagicEffectApplyFilterSet_scalar_deleting_dtor(void* self, int flags);

struct BSTScatterTableDefaultKVStorage_Set_BGSGameScriptAnimCallbackMgr_Struct
{
    uint64_t unk00;
    long* refCount;
};

extern "C" void BSTScatterTableDefaultKVStorage_Set_BGSGameScriptCombatEventHandler_3(BSTScatterTableDefaultKVStorage_Set_BGSGameScriptAnimCallbackMgr_Struct* self, BSTScatterTableDefaultKVStorage_Set_BGSGameScriptAnimCallbackMgr_Struct* other)
{
    BSTSmartPointer_operator_assign_BGSGameScriptAnimCallbackMgr_4(self);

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
}   // namespace ns_BSTScatterTableDefaultKVStorage_Set_BGSGameScriptCombatEventHandler_3

// @f4 0x141305440
namespace ns_BSTScatterTableDefaultKVStorage_Set_BGSGameScriptCombatEventHandler_4 {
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

extern "C" void BSTSmartPointer_operator_assign_BGSGameScriptAnimCallbackMgr_4(RefHolder* holder, RefPtr* source);
extern "C" void GameScript_MagicEffectApplyFilterSet_scalar_deleting_dtor(RefObject* object, int flags);

// Copies both referenced pointers, keeping the reference counts balanced.  src: reasoned name
void RefHolder_Copy(RefHolder* self, RefPtr* first, RefPtr* second)
{
    BSTSmartPointer_operator_assign_BGSGameScriptAnimCallbackMgr_4(self, first);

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
}   // namespace ns_BSTScatterTableDefaultKVStorage_Set_BGSGameScriptCombatEventHandler_4

// @f4 0x1413055a0
namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptCombatEventHandler_7 {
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

extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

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
bool BSTScatterTableKernel_SetAt_BGSGameScriptCombatEventHandler_7(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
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
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&residentHash, bucket->key, 0);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptCombatEventHandler_7

// @f4 0x141305740
namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptCombatEventHandler_8 {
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

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BGSGameScriptCombatEventHandler_2(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BGSGameScriptCombatEventHandler_8(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSGameScriptCombatEventHandler_2(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&residentHash, bucket->key, 0);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptCombatEventHandler_8

// @f4 0x141305890
namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptCombatEventHandler_9 {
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

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BGSGameScriptCombatEventHandler_3(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BGSGameScriptCombatEventHandler_9(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSGameScriptCombatEventHandler_3(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&residentHash, bucket->key, 0);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptCombatEventHandler_9

// @f4 0x1413059e0
namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptCombatEventHandler_10 {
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

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BGSGameScriptCombatEventHandler_4(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BGSGameScriptCombatEventHandler_10(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSGameScriptCombatEventHandler_4(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&residentHash, bucket->key, 0);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptCombatEventHandler_10

// @f4 0x141305b30
namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptCombatEventHandler_11 {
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

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BGSGameScriptCombatEventHandler_5(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BGSGameScriptCombatEventHandler_11(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSGameScriptCombatEventHandler_5(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&residentHash, bucket->key, 0);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptCombatEventHandler_11

// @f4 0x141305c80
namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptCombatEventHandler_12 {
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

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BGSGameScriptCombatEventHandler_6(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BGSGameScriptCombatEventHandler_12(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSGameScriptCombatEventHandler_6(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&residentHash, bucket->key, 0);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptCombatEventHandler_12

// @f4 0x141305dd0
namespace ns_BSTScatterTableBase_SetAtImpl_BGSGameScriptCombatEventHandler_7 {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSGameScriptCombatEventHandler(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BGSGameScriptCombatEventHandler(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BGSGameScriptCombatEventHandler_7(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSGameScriptCombatEventHandler(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_BGSGameScriptCombatEventHandler(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSGameScriptCombatEventHandler_7

// @f4 0x141305e60
namespace ns_BSTScatterTableBase_SetAtImpl_BGSGameScriptCombatEventHandler_8 {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSGameScriptCombatEventHandler_2(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BGSGameScriptCombatEventHandler_2(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BGSGameScriptCombatEventHandler_8(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSGameScriptCombatEventHandler_2(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_BGSGameScriptCombatEventHandler_2(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSGameScriptCombatEventHandler_8

// @f4 0x141305ef0
namespace ns_BSTScatterTableBase_SetAtImpl_BGSGameScriptCombatEventHandler_9 {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSGameScriptCombatEventHandler_3(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BGSGameScriptCombatEventHandler_3(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BGSGameScriptCombatEventHandler_9(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSGameScriptCombatEventHandler_3(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_BGSGameScriptCombatEventHandler_3(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSGameScriptCombatEventHandler_9

// @f4 0x141305f80
namespace ns_BSTScatterTableBase_SetAtImpl_BGSGameScriptCombatEventHandler_10 {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSGameScriptCombatEventHandler_4(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BGSGameScriptCombatEventHandler_4(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BGSGameScriptCombatEventHandler_10(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSGameScriptCombatEventHandler_4(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_BGSGameScriptCombatEventHandler_4(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSGameScriptCombatEventHandler_10

// @f4 0x141306010
namespace ns_BSTScatterTableBase_SetAtImpl_BGSGameScriptCombatEventHandler_11 {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSGameScriptCombatEventHandler_5(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BGSGameScriptCombatEventHandler_5(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BGSGameScriptCombatEventHandler_11(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSGameScriptCombatEventHandler_5(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_BGSGameScriptCombatEventHandler_5(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSGameScriptCombatEventHandler_11

// @f4 0x1413060a0
namespace ns_BSTScatterTableBase_SetAtImpl_BGSGameScriptCombatEventHandler_12 {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSGameScriptCombatEventHandler_6(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BGSGameScriptCombatEventHandler_6(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BGSGameScriptCombatEventHandler_12(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSGameScriptCombatEventHandler_6(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_BGSGameScriptCombatEventHandler_6(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSGameScriptCombatEventHandler_12

// @f4 0x141306310
namespace ns_std_Func_impl_Copy_BGSGameScriptCombatEventHandler {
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
extern "C" char std_Func_impl_vftable_62;

extern "C" void MemoryManager_UpdateInitState(void* memory, uint32_t* state);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* memory);
extern "C" void* ScrapHeap_Allocate_u_int64_u_int64(void* memory, uint64_t size, uint64_t align);

// The stored callable of a std::function<bool(BSScrapArray<BSScript::Variable>&)>:
// a vptr, three captured words and the (empty) scrap allocator.  src: RTTI
struct FuncImpl {
    FuncImpl(const FuncImpl& other,
                       const BSTThreadScrapSTLAllocator<FuncImpl>& allocator)
        : vtable(&std_Func_impl_vftable_62),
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
void* std_Func_impl_Copy_BGSGameScriptCombatEventHandler(FuncImpl* self, void* where)
{
    void* result = where;
    if (!result) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
        result = ScrapHeap_Allocate_u_int64_u_int64(memory, sizeof(FuncImpl), __alignof(FuncImpl));
    }
    if (result)
        ::new (result) FuncImpl(*self, BSTThreadScrapSTLAllocator<FuncImpl>());
    return result;
}
}   // namespace ns_std_Func_impl_Copy_BGSGameScriptCombatEventHandler

// @f4 0x1413063a0
namespace ns_std_Func_impl_Copy_BGSGameScriptCombatEventHandler_2 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_64;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate_u_int64_u_int64(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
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
        copy->vtable = &std_Func_impl_vftable_64;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_BGSGameScriptCombatEventHandler_2

// @f4 0x141306430
namespace ns_std_Func_impl_Copy_BGSGameScriptCombatEventHandler_3 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* std_Func_impl_vftable_63[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate_u_int64_u_int64(apHeap, static_cast<unsigned int>(auiSize), 8); }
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
	FuncImpl(const Lambda& a, const Allocator&) : vptr(std_Func_impl_vftable_63), kCallable(a) {}
};

void* std_Func_impl_Copy_BGSGameScriptCombatEventHandler_2(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = ScrapHeap_Allocate_u_int64_u_int64(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace ns_std_Func_impl_Copy_BGSGameScriptCombatEventHandler_3

// @f4 0x1413064f0
namespace ns_std_Func_impl_Copy_BGSGameScriptCombatEventHandler_4 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_65;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate_u_int64_u_int64(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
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
        copy->vtable = &std_Func_impl_vftable_65;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_BGSGameScriptCombatEventHandler_4

// @f4 0x141306580
namespace ns_std_Func_impl_Copy_BGSGameScriptCombatEventHandler_5 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_61;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate_u_int64_u_int64(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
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
        copy->vtable = &std_Func_impl_vftable_61;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_BGSGameScriptCombatEventHandler_5

// @f4 0x141306610
namespace ns_std_Func_impl_Copy_BGSGameScriptCombatEventHandler_6 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* std_Func_impl_vftable_60[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate_u_int64_u_int64(apHeap, static_cast<unsigned int>(auiSize), 8); }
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
	FuncImpl(const Lambda& a, const Allocator&) : vptr(std_Func_impl_vftable_60), kCallable(a) {}
};

void* std_Func_impl_Copy_BGSGameScriptCombatEventHandler_3(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = ScrapHeap_Allocate_u_int64_u_int64(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace ns_std_Func_impl_Copy_BGSGameScriptCombatEventHandler_6

// @f4 0x1413066d0
namespace ns_std_Func_impl_Delete_this_BGSGameScriptCombatEventHandler {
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
}   // namespace ns_std_Func_impl_Delete_this_BGSGameScriptCombatEventHandler

// @f4 0x141306730
namespace ns_std_Func_impl_Delete_this_BGSGameScriptCombatEventHandler_2 {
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
}   // namespace ns_std_Func_impl_Delete_this_BGSGameScriptCombatEventHandler_2

// @f4 0x141306790
namespace ns_std_Func_impl_Delete_this_BGSGameScriptCombatEventHandler_3 {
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
}   // namespace ns_std_Func_impl_Delete_this_BGSGameScriptCombatEventHandler_3

// @f4 0x1413067f0
namespace ns_std_Func_impl_Delete_this_BGSGameScriptCombatEventHandler_4 {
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
}   // namespace ns_std_Func_impl_Delete_this_BGSGameScriptCombatEventHandler_4

// @f4 0x141306850
namespace ns_std_Func_impl_Delete_this_BGSGameScriptCombatEventHandler_5 {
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
}   // namespace ns_std_Func_impl_Delete_this_BGSGameScriptCombatEventHandler_5

// @f4 0x1413068b0
namespace ns_std_Func_impl_Delete_this_BGSGameScriptCombatEventHandler_6 {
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
}   // namespace ns_std_Func_impl_Delete_this_BGSGameScriptCombatEventHandler_6

// @f4 0x141306910
namespace ns_std_Func_impl_Do_call_BGSGameScriptCombatEventHandler {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_39ffcfa6_operator_call(void*);

void std_Func_impl_Do_call_BGSGameScriptCombatEventHandler(Object* apArg1)
{
    lambda_39ffcfa6_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_BGSGameScriptCombatEventHandler

// @f4 0x141306920
namespace ns_std_Func_impl_Do_call_BGSGameScriptCombatEventHandler_2 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_6ceeec5b_operator_call(void*);

void std_Func_impl_Do_call_BGSGameScriptCombatEventHandler_2(Object* apArg1)
{
    lambda_6ceeec5b_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_BGSGameScriptCombatEventHandler_2

// @f4 0x141306930
namespace ns_std_Func_impl_Do_call_BGSGameScriptCombatEventHandler_3 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_7afa60fa_operator_call(void*);

void std_Func_impl_Do_call_BGSGameScriptCombatEventHandler_3(Object* apArg1)
{
    lambda_7afa60fa_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_BGSGameScriptCombatEventHandler_3

// @f4 0x141306940
namespace ns_std_Func_impl_Do_call_BGSGameScriptCombatEventHandler_4 {
void GameScript_Internal_RadiationDamageRegistrationList_HandleEvent(void*, void*, void*, uint32_t);

// src: reasoned name (a forwarding stub: it rearranges its arguments and tail-calls GameScript_Internal_RadiationDamageRegistrationList_HandleEvent).
void std_Func_impl_Do_call_BGSGameScriptCombatEventHandler_4(void* p0, void* p1)
{
    GameScript_Internal_RadiationDamageRegistrationList_HandleEvent(*static_cast<void**>(p1), *reinterpret_cast<void**>(static_cast<char*>(*reinterpret_cast<void**>(static_cast<char*>(p0) + 0x8)) + 0x20), *reinterpret_cast<void**>(static_cast<char*>(p0) + 0x10), *reinterpret_cast<uint8_t*>(static_cast<char*>(*reinterpret_cast<void**>(static_cast<char*>(p0) + 0x18)) + 0x8));
}
}   // namespace ns_std_Func_impl_Do_call_BGSGameScriptCombatEventHandler_4

// @f4 0x141306960
namespace ns_std_Func_impl_Do_call_BGSGameScriptCombatEventHandler_5 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_b3fc61b5_operator_call(void*);

void std_Func_impl_Do_call_BGSGameScriptCombatEventHandler_5(Object* apArg1)
{
    lambda_b3fc61b5_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_BGSGameScriptCombatEventHandler_5

// @f4 0x141306970
namespace ns_std_Func_impl_Do_call_BGSGameScriptCombatEventHandler_6 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_c09462a9_operator_call(void*);

void std_Func_impl_Do_call_BGSGameScriptCombatEventHandler_6(Object* apArg1)
{
    lambda_c09462a9_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_BGSGameScriptCombatEventHandler_6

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
namespace ns_std_Func_impl_Get_BGSGameScriptCombatEventHandler {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BGSGameScriptCombatEventHandler(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BGSGameScriptCombatEventHandler

// @f4 0x141306a50
namespace ns_std_Func_impl_Get_BGSGameScriptCombatEventHandler_2 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BGSGameScriptCombatEventHandler_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BGSGameScriptCombatEventHandler_2

// @f4 0x141306a60
namespace ns_std_Func_impl_Get_BGSGameScriptCombatEventHandler_3 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BGSGameScriptCombatEventHandler_3(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BGSGameScriptCombatEventHandler_3

// @f4 0x141306a70
namespace ns_std_Func_impl_Get_BGSGameScriptCombatEventHandler_4 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BGSGameScriptCombatEventHandler_4(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BGSGameScriptCombatEventHandler_4

// @f4 0x141306a80
namespace ns_std_Func_impl_Get_BGSGameScriptCombatEventHandler_5 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BGSGameScriptCombatEventHandler_5(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BGSGameScriptCombatEventHandler_5

// @f4 0x141306a90
namespace ns_std_Func_impl_Get_BGSGameScriptCombatEventHandler_6 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BGSGameScriptCombatEventHandler_6(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BGSGameScriptCombatEventHandler_6

// @f4 0x141306aa0
namespace ns_std_Func_class_Local_BGSGameScriptCombatEventHandler {
class NiPointer {
public:
    bool std_Func_class_Local_BGSGameScriptCombatEventHandler();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::std_Func_class_Local_BGSGameScriptCombatEventHandler()
{
    return pointer == this;
}
}   // namespace ns_std_Func_class_Local_BGSGameScriptCombatEventHandler

// @f4 0x141306ab0
namespace ns_std_Func_class_Local_BGSGameScriptCombatEventHandler_2 {
class NiPointer {
public:
    bool std_Func_class_Local_BGSGameScriptCombatEventHandler_2();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::std_Func_class_Local_BGSGameScriptCombatEventHandler_2()
{
    return pointer == this;
}
}   // namespace ns_std_Func_class_Local_BGSGameScriptCombatEventHandler_2

// @f4 0x141306ac0
namespace ns_std_Func_class_Local_BGSGameScriptCombatEventHandler_3 {
class NiPointer {
public:
    bool std_Func_class_Local_BGSGameScriptCombatEventHandler_3();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::std_Func_class_Local_BGSGameScriptCombatEventHandler_3()
{
    return pointer == this;
}
}   // namespace ns_std_Func_class_Local_BGSGameScriptCombatEventHandler_3

// @f4 0x141306ad0
namespace ns_std_Func_impl_Move_BGSGameScriptCombatEventHandler {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_62;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate_u_int64_u_int64(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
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
        copy->vtable = &std_Func_impl_vftable_62;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_BGSGameScriptCombatEventHandler

// @f4 0x141306b60
namespace ns_std_Func_impl_Move_BGSGameScriptCombatEventHandler_2 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_64;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate_u_int64_u_int64(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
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
        copy->vtable = &std_Func_impl_vftable_64;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_BGSGameScriptCombatEventHandler_2

// @f4 0x141306bf0
namespace ns_std_Func_impl_Move_BGSGameScriptCombatEventHandler_3 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* std_Func_impl_vftable_63[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate_u_int64_u_int64(apHeap, static_cast<unsigned int>(auiSize), 8); }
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
	FuncImpl(const Lambda& a, const Allocator&) : vptr(std_Func_impl_vftable_63), kCallable(a) {}
};

void* std_Func_impl_Move_BGSGameScriptCombatEventHandler(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = ScrapHeap_Allocate_u_int64_u_int64(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace ns_std_Func_impl_Move_BGSGameScriptCombatEventHandler_3

// @f4 0x141306cb0
namespace ns_std_Func_impl_Move_BGSGameScriptCombatEventHandler_4 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_65;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate_u_int64_u_int64(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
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
        copy->vtable = &std_Func_impl_vftable_65;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_BGSGameScriptCombatEventHandler_4

// @f4 0x141306d40
namespace ns_std_Func_impl_Move_BGSGameScriptCombatEventHandler_5 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_61;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate_u_int64_u_int64(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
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
        copy->vtable = &std_Func_impl_vftable_61;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_BGSGameScriptCombatEventHandler_5

// @f4 0x141306dd0
namespace ns_std_Func_impl_Move_BGSGameScriptCombatEventHandler_6 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* std_Func_impl_vftable_60[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate_u_int64_u_int64(apHeap, static_cast<unsigned int>(auiSize), 8); }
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
	FuncImpl(const Lambda& a, const Allocator&) : vptr(std_Func_impl_vftable_60), kCallable(a) {}
};

void* std_Func_impl_Move_BGSGameScriptCombatEventHandler_2(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = ScrapHeap_Allocate_u_int64_u_int64(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace ns_std_Func_impl_Move_BGSGameScriptCombatEventHandler_6

// @f4 0x141306ec0
namespace ns_std_Func_impl_Target_type_BGSGameScriptCombatEventHandler {
// src: reasoned name

extern unsigned char lambda_39ffcfa6_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_BGSGameScriptCombatEventHandler()
{
    return lambda_39ffcfa6_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_BGSGameScriptCombatEventHandler

// @f4 0x141306ed0
namespace ns_std_Func_impl_Target_type_BGSGameScriptCombatEventHandler_2 {
// src: reasoned name

extern unsigned char lambda_6ceeec5b_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_BGSGameScriptCombatEventHandler_2()
{
    return lambda_6ceeec5b_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_BGSGameScriptCombatEventHandler_2

// @f4 0x141306ee0
namespace ns_std_Func_impl_Target_type_BGSGameScriptCombatEventHandler_3 {
// src: reasoned name

extern unsigned char lambda_7afa60fa_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_BGSGameScriptCombatEventHandler_3()
{
    return lambda_7afa60fa_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_BGSGameScriptCombatEventHandler_3

// @f4 0x141306ef0
namespace ns_std_Func_impl_Target_type_BGSGameScriptCombatEventHandler_4 {
// src: reasoned name

extern unsigned char lambda_898abd29_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_BGSGameScriptCombatEventHandler_4()
{
    return lambda_898abd29_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_BGSGameScriptCombatEventHandler_4

// @f4 0x141306f00
namespace ns_std_Func_impl_Target_type_BGSGameScriptCombatEventHandler_5 {
// src: reasoned name

extern unsigned char lambda_b3fc61b5_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_BGSGameScriptCombatEventHandler_5()
{
    return lambda_b3fc61b5_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_BGSGameScriptCombatEventHandler_5

// @f4 0x141306f10
namespace ns_std_Func_impl_Target_type_BGSGameScriptCombatEventHandler_6 {
// src: reasoned name

extern unsigned char lambda_c09462a9_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_BGSGameScriptCombatEventHandler_6()
{
    return lambda_c09462a9_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_BGSGameScriptCombatEventHandler_6

// @f4 0x141306f20
namespace ns_std_Func_class_Tidy_BGSGameScriptCombatEventHandler {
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
void std_Func_class_Tidy_BGSGameScriptCombatEventHandler(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_BGSGameScriptCombatEventHandler

// @f4 0x141306f50
namespace ns_std_Func_class_Tidy_BGSGameScriptCombatEventHandler_2 {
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
void std_Func_class_Tidy_BGSGameScriptCombatEventHandler_2(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_BGSGameScriptCombatEventHandler_2

// @f4 0x141306f80
namespace ns_std_Func_class_Tidy_BGSGameScriptCombatEventHandler_3 {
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
void std_Func_class_Tidy_BGSGameScriptCombatEventHandler_3(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_BGSGameScriptCombatEventHandler_3

// @f4 0x141306fb0
namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptCombatEventHandler {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_BGSGameScriptCombatEventHandler(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 40;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptCombatEventHandler

// @f4 0x141307000
namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptCombatEventHandler_2 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_BGSGameScriptCombatEventHandler_2(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 48;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptCombatEventHandler_2

// @f4 0x141307050
namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptCombatEventHandler_3 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_BGSGameScriptCombatEventHandler_3(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 96;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptCombatEventHandler_3

// @f4 0x1413070a0
namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptCombatEventHandler_4 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_BGSGameScriptCombatEventHandler_4(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 40;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptCombatEventHandler_4

// @f4 0x1413070f0
namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptCombatEventHandler_5 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_BGSGameScriptCombatEventHandler_5(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 48;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptCombatEventHandler_5

// @f4 0x141307140
namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptCombatEventHandler_6 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_BGSGameScriptCombatEventHandler_6(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 96;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptCombatEventHandler_6

// @f4 0x141307210
namespace ns_BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptCombatEventHandler {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptCombatEventHandler(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptCombatEventHandler

// @f4 0x141307260
namespace ns_BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptCombatEventHandler_2 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptCombatEventHandler_2(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptCombatEventHandler_2

// @f4 0x1413072b0
namespace ns_BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptCombatEventHandler_3 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptCombatEventHandler_3(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptCombatEventHandler_3

// @f4 0x141307300
namespace ns_BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptCombatEventHandler_4 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptCombatEventHandler_4(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptCombatEventHandler_4

// @f4 0x141307350
namespace ns_BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptCombatEventHandler_5 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptCombatEventHandler_5(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptCombatEventHandler_5

// @f4 0x1413073a0
namespace ns_BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptCombatEventHandler_6 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptCombatEventHandler_6(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptCombatEventHandler_6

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
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSGameScriptCombatEventHandler()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_BGSGameScriptCombatEventHandler, 0);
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
extern unsigned char string_2[];
extern unsigned char sEmptyStateNameC_BGSGameScriptCombatEventHandler[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptCombatEventHandler();

void init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptCombatEventHandler()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSGameScriptCombatEventHandler, string_2);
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
extern unsigned char string_2[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSGameScriptCombatEventHandler[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptCombatEventHandler();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptCombatEventHandler()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSGameScriptCombatEventHandler, string_2);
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

extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_3[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_3;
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
