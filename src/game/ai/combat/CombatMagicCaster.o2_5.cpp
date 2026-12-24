// Functions of game/ai/combat/CombatMagicCaster in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141083500
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_56 {
void CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_56();

void CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_54(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_56();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_56

// @f4 0x141083510
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_57 {
void CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_57();

void CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_55(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_57();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_57

// @f4 0x141083520
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_58 {
void CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_58();

void CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_56(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_58();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_58

// @f4 0x141083530
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_59 {
void CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_59();

void CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_57(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_59();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_59

// @f4 0x141083540
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_60 {
void CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_60();

void CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_58(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_60();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_60

// @f4 0x141083550
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_61 {
void CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_61();

void CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_59(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_61();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_61

// @f4 0x141083560
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_62 {
void CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_62();

void CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_60(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_62();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_62

// @f4 0x141083570
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_63 {
void CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_63();

void CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_61(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_63();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_63

// @f4 0x141083580
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_64 {
void CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_64();

void CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_62(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_64();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_64

// @f4 0x141083590
namespace ns_BSTScatterTableKernel_HashToEntry_CombatMagicCaster {
struct Entry18
{
	void* pA;
	void* pB;
	void* pC;
};

Entry18* BSTScatterTableKernel_HashToEntry_CombatMagicCaster(char* apThis, Entry18* apBase, unsigned int auiIndex)
{
	return &apBase[auiIndex & (*reinterpret_cast<unsigned int*>(apThis + 4) - 1)];
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_CombatMagicCaster

// @f4 0x1410835b0
namespace ns_BSTScatterTableKernel_HashToEntry_CombatMagicCaster_2 {
struct Entry18
{
	void* pA;
	void* pB;
	void* pC;
};

Entry18* BSTScatterTableKernel_HashToEntry_CombatMagicCaster_2(char* apThis, Entry18* apBase, unsigned int auiIndex)
{
	return &apBase[auiIndex & (*reinterpret_cast<unsigned int*>(apThis + 4) - 1)];
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_CombatMagicCaster_2

// @f4 0x1410835d0
namespace ns_BSTScatterTableKernel_HashToIndex_CombatMagicCaster {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_CombatMagicCaster(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace ns_BSTScatterTableKernel_HashToIndex_CombatMagicCaster

// @f4 0x1410835e0
namespace ns_BSTScatterTableKernel_InitializeTable_CombatMagicCaster {
struct ArrayObject
{
    int32_t unk0;
    int32_t count;
};

void BSTScatterTableKernel_InitializeTable_CombatMagicCaster(ArrayObject* obj, void** data)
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
}   // namespace ns_BSTScatterTableKernel_InitializeTable_CombatMagicCaster

// @f4 0x141083600
namespace ns_BSTScatterTableKernel_NoOpFunctor_u_int64_CombatMagicEffectData {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_u_int64_CombatMagicEffectData()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_u_int64_CombatMagicEffectData

// @f4 0x141083610
namespace ns_CombatState_QAnticipatedThreatArray {
// CombatState_QAnticipatedThreatArray: returns address of the sub-object at offset 0x80.
// src: reasoned â€” field-address return via a named trailing member.
struct Self {
    void* f00; void* f08; void* f10; void* f18; void* f20; void* f28; void* f30; void* f38;
    void* f40; void* f48; void* f50; void* f58; void* f60; void* f68; void* f70; void* f78;
    char value80;
};
void* CombatState_QAnticipatedThreatArray(Self* self) { return &self->value80; }
}   // namespace ns_CombatState_QAnticipatedThreatArray

// @f4 0x141083620
namespace ns_CombatAimController_QCombatController {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* CombatAimController_QCombatController(UnkObject* self) {
    return self->unk10;
}
}   // namespace ns_CombatAimController_QCombatController

// @f4 0x141083630
namespace ns_CombatInventoryItemMagic_QCost {
struct Self {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040;
    float value;
};

// src: reasoned - float accessor at offset 0x48
float CombatInventoryItemMagic_QCost(Self* self)
{
    return self->value;
}
}   // namespace ns_CombatInventoryItemMagic_QCost

// @f4 0x141083640
namespace ns_CombatInventoryItemMagic_QDuration {
struct Obj {
    char m_pad[0x40];
    float m_value;
};

float CombatInventoryItemMagic_QDuration(Obj* self) { return self->m_value; }
}   // namespace ns_CombatInventoryItemMagic_QDuration

// @f4 0x141083650
namespace ns_CombatInventoryItemMagic_QEffect {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    void* unk38;
};

void* CombatInventoryItemMagic_QEffect(UnkObject* self) {
    return self->unk38;
}
}   // namespace ns_CombatInventoryItemMagic_QEffect

// @f4 0x141083660
namespace ns_CheckForHostileCasterFunctor_QHostileCaster {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
    uint8_t unk05;
};

unsigned int CheckForHostileCasterFunctor_QHostileCaster(UnkObject* self) {
    return self->unk05;
}
}   // namespace ns_CheckForHostileCasterFunctor_QHostileCaster

// @f4 0x141083670
namespace ns_BSTSingletonSDM_QInstance_CombatMagicCaster {
extern void* BSTSingletonSDMBase_pinstanceS_302;

void* BSTSingletonSDM_QInstance_CombatMagicCaster()
{
    return BSTSingletonSDMBase_pinstanceS_302;
}
}   // namespace ns_BSTSingletonSDM_QInstance_CombatMagicCaster

// @f4 0x141083680
namespace ns_BSTSingletonSDMBase_QInstance_CombatMagicCaster {
extern void* BSTSingletonSDMBase_pinstanceS_302;

void* BSTSingletonSDMBase_QInstance_CombatMagicCaster()
{
    return BSTSingletonSDMBase_pinstanceS_302;
}
}   // namespace ns_BSTSingletonSDMBase_QInstance_CombatMagicCaster

// @f4 0x141083690
namespace ns_BSTSingletonSDMBase_QInstancePtr_CombatMagicCaster {
extern char BSTSingletonSDMBase_pinstanceS_302;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMBase_QInstancePtr_CombatMagicCaster() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMBase_QInstancePtr_CombatMagicCaster() const
{
    return &BSTSingletonSDMBase_pinstanceS_302;
}
}   // namespace ns_BSTSingletonSDMBase_QInstancePtr_CombatMagicCaster

// @f4 0x1410836a0
namespace ns_BSTScatterTableDefaultKVStorage_QKey_CombatMagicCaster {
void* BSTScatterTableDefaultKVStorage_QKey_CombatMagicCaster(void* value)
{
    return value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QKey_CombatMagicCaster

// @f4 0x1410836b0
namespace ns_BSTScatterTableEntry_QKey_CombatMagicCaster {
void* BSTScatterTableEntry_QKey_CombatMagicCaster(void* value)
{
    return value;
}
}   // namespace ns_BSTScatterTableEntry_QKey_CombatMagicCaster

// @f4 0x1410836c0
namespace ns_CombatMagicItemData_QMagic {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* CombatMagicItemData_QMagic(UnkObject* self) {
    return self->unk10;
}
}   // namespace ns_CombatMagicItemData_QMagic

// @f4 0x1410836d0
namespace ns_CombatInventoryItemMagic_QMagnitude {
struct Obj {
    char m_pad[0x44];
    float m_value;
};

float CombatInventoryItemMagic_QMagnitude(Obj* self) { return self->m_value; }
}   // namespace ns_CombatInventoryItemMagic_QMagnitude

// @f4 0x1410836e0
namespace ns_CombatMagicItemData_QTarget {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint8_t unk28;
};

void* CombatMagicItemData_QTarget(UnkObject* self) {
    return &self->unk28;
}
}   // namespace ns_CombatMagicItemData_QTarget

// @f4 0x1410836f0
namespace ns_CombatState_QTargetDetected {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

unsigned int CombatState_QTargetDetected(UnkObject* self) {
    return self->unk20;
}
}   // namespace ns_CombatState_QTargetDetected

// @f4 0x141083700
namespace ns_BSTScatterTableKernel_QTerminatorAddr_CombatMagicCaster {
extern char BSTScatterTableKernel_deadbeef_260;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_CombatMagicCaster() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_CombatMagicCaster() const
{
    return &BSTScatterTableKernel_deadbeef_260;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_CombatMagicCaster

// @f4 0x141083710
namespace ns_CombatThreat_QThreatRef {
struct Self {
    void* f00;
    void* f08;
    int f10;
    int value;
};

// src: reasoned - copies the field at 0x14 through an out pointer
int* CombatThreat_QThreatRef(Self* self, int* out)
{
    *out = self->value;
    return out;
}
}   // namespace ns_CombatThreat_QThreatRef

// @f4 0x141083720
namespace ns_BSTScatterTableDefaultKVStorage_QValue_CombatMagicCaster {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_CombatMagicCaster(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_CombatMagicCaster

// @f4 0x141083730
namespace ns_BSTScatterTableEntry_QValue_CombatMagicCaster {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_CombatMagicCaster(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_CombatMagicCaster

// @f4 0x141083740
namespace ns_BSTScatterTableBase_Rehash_CombatMagicCaster {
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
void BSTScatterTableKernel_SetAt_CombatMagicCaster_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_CombatMagicCaster(ScatterTable* table)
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
			BSTScatterTableKernel_SetAt_CombatMagicCaster_2(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_CombatMagicCaster

// @f4 0x141083880
namespace ns_BSTScatterTableKernel_SetAt_CombatMagicCaster_2 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry_CombatMagicCaster(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_CombatMagicCaster_2(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_CombatMagicCaster(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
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
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_CombatMagicCaster_2

// @f4 0x1410839d0
namespace ns_BSTScatterTableBase_SetAtImpl_u_int64_CombatMagicEffectData {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_CombatMagicCaster(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_CombatMagicCaster(HashMap* map);

void BSTScatterTableBase_SetAtImpl_u_int64_CombatMagicEffectData(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_CombatMagicCaster(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_CombatMagicCaster(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_u_int64_CombatMagicEffectData

// @f4 0x141083ac0
namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster {
class CombatInventoryItemMagic;

class CombatMagicCasterArmor;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterArmor>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatMagicCaster(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterArmor>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster

// @f4 0x141083ad0
namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_2 {
class CombatInventoryItemMagic;

class CombatMagicCasterBoundItem;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterBoundItem>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatMagicCaster_2(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterBoundItem>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_2

// @f4 0x141083ae0
namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_3 {
class CombatInventoryItemMagic;

class CombatMagicCasterChameleon;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterChameleon>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatMagicCaster_3(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterChameleon>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_3

// @f4 0x141083af0
namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_4 {
class CombatInventoryItemMagic;

class CombatMagicCasterCloak;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterCloak>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatMagicCaster_4(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterCloak>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_4

// @f4 0x141083b00
namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_5 {
class CombatInventoryItemMagic;

class CombatMagicCasterDisarm;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterDisarm>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatMagicCaster_5(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterDisarm>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_5

// @f4 0x141083b10
namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_6 {
class CombatInventoryItemMagic;

class CombatMagicCasterInvisibility;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterInvisibility>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatMagicCaster_6(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterInvisibility>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_6

// @f4 0x141083b20
namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_7 {
class CombatInventoryItemMagic;

class CombatMagicCasterLight;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatMagicCaster_7(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_7

// @f4 0x141083b30
namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_8 {
class CombatInventoryItemMagic;

class CombatMagicCasterOffensive;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatMagicCaster_8(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_8

// @f4 0x141083b40
namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_9 {
class CombatInventoryItemMagic;

class CombatMagicCasterParalyze;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterParalyze>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatMagicCaster_9(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterParalyze>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_9

// @f4 0x141083b50
namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_10 {
class CombatInventoryItemMagic;

class CombatMagicCasterReanimate;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatMagicCaster_10(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_10

// @f4 0x141083b60
namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_11 {
// src: reasoned layout from this function: the pair passed on (the fixed first value, then the computed one)
struct ComputedFloatPair {
    float first;    // 00
    float second;   // 04
};

// src: reasoned layout from this function: the inner object (the value source at +0xD8)
struct ComputedFloatInner {
    uint8_t unk00[0xd8];
    void* source;   // D8
};

// src: reasoned layout from this function: the middle object (the inner one at +0x10)
struct ComputedFloatMiddle {
    uint8_t unk00[0x10];
    ComputedFloatInner* inner;   // 10
};

// src: reasoned layout from this function: the owner (the middle object at +0x38)
struct ComputedFloatOwner {
    uint8_t unk00[0x38];
    ComputedFloatMiddle* middle;   // 38
};

// src: reasoned layout from this function: the second argument (the target at +0x58)
struct ComputedFloatEvent {
    uint8_t unk00[0x58];
    void* target;   // 58
};

float CombatAIFormulas_CalcRestoreRestrictTime(void* source);                                                // the computed value
void CombatBlackboard_Set_AITimer(void* target, const void* key, ComputedFloatPair* pair);       // takes the keyed pair
extern float AITimer_fTimer;   // the fixed first value
extern uint8_t MagicRestoreRestrictionTimerKey;   // the key

// src: the function's name is not known. Passes {AITimer_fTimer, CombatAIFormulas_CalcRestoreRestrictTime(the owner's source)} under the key MagicRestoreRestrictionTimerKey to
// the event's target.
void CombatInventoryItemMagicT_Unequip_CombatMagicCaster_11(ComputedFloatOwner* owner, ComputedFloatEvent* event)
{
    float value = CombatAIFormulas_CalcRestoreRestrictTime(owner->middle->inner->source);
    ComputedFloatPair pair = { AITimer_fTimer, value };
    CombatBlackboard_Set_AITimer(event->target, &MagicRestoreRestrictionTimerKey, &pair);
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_11

// @f4 0x141083bb0
namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_12 {
class CombatInventoryItemMagic;

class CombatMagicCasterScript;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterScript>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatMagicCaster_12(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterScript>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_12

// @f4 0x141083bc0
namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_13 {
class CombatInventoryItemMagic;

class CombatMagicCasterStagger;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterStagger>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatMagicCaster_13(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterStagger>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_13

// @f4 0x141083bd0
namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_14 {
class CombatInventoryItemMagic;

class CombatMagicCasterSummon;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterSummon>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatMagicCaster_14(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterSummon>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_14

// @f4 0x141083be0
namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_15 {
class CombatInventoryItemMagic;

class CombatMagicCasterTargetEffect;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatMagicCaster_15(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_15

// @f4 0x141083bf0
namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_16 {
class CombatInventoryItemMagic;

class CombatMagicCasterWard;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterWard>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatMagicCaster_16(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterWard>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_16

// @f4 0x141083c00
namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_17 {
class CombatInventoryItemPotion;

class CombatMagicCasterArmor;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterArmor>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatMagicCaster_17(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterArmor>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_17

// @f4 0x141083c10
namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_18 {
class CombatInventoryItemPotion;

class CombatMagicCasterBoundItem;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterBoundItem>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatMagicCaster_18(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterBoundItem>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_18

// @f4 0x141083c20
namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_19 {
class CombatInventoryItemPotion;

class CombatMagicCasterChameleon;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterChameleon>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatMagicCaster_19(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterChameleon>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_19

// @f4 0x141083c30
namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_20 {
class CombatInventoryItemPotion;

class CombatMagicCasterCloak;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterCloak>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatMagicCaster_20(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterCloak>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_20

// @f4 0x141083c40
namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_21 {
class CombatInventoryItemPotion;

class CombatMagicCasterDisarm;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterDisarm>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatMagicCaster_21(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterDisarm>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_21

// @f4 0x141083c50
namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_22 {
class CombatInventoryItemPotion;

class CombatMagicCasterInvisibility;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterInvisibility>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatMagicCaster_22(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterInvisibility>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_22

// @f4 0x141083c60
namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_23 {
class CombatInventoryItemPotion;

class CombatMagicCasterLight;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterLight>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatMagicCaster_23(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterLight>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_23

// @f4 0x141083c70
namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_24 {
class CombatInventoryItemPotion;

class CombatMagicCasterOffensive;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterOffensive>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatMagicCaster_24(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterOffensive>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_24

// @f4 0x141083c80
namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_25 {
class CombatInventoryItemPotion;

class CombatMagicCasterParalyze;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterParalyze>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatMagicCaster_25(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterParalyze>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_25

// @f4 0x141083c90
namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_26 {
class CombatInventoryItemPotion;

class CombatMagicCasterReanimate;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterReanimate>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatMagicCaster_26(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterReanimate>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_26

// @f4 0x141083ca0
namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_27 {
// src: reasoned layout from this function: the pair passed on (the fixed first value, then the computed one)
struct ComputedFloatPair {
    float first;    // 00
    float second;   // 04
};

// src: reasoned layout from this function: the inner object (the value source at +0xD8)
struct ComputedFloatInner {
    uint8_t unk00[0xd8];
    void* source;   // D8
};

// src: reasoned layout from this function: the middle object (the inner one at +0x10)
struct ComputedFloatMiddle {
    uint8_t unk00[0x10];
    ComputedFloatInner* inner;   // 10
};

// src: reasoned layout from this function: the owner (the middle object at +0x38)
struct ComputedFloatOwner {
    uint8_t unk00[0x38];
    ComputedFloatMiddle* middle;   // 38
};

// src: reasoned layout from this function: the second argument (the target at +0x58)
struct ComputedFloatEvent {
    uint8_t unk00[0x58];
    void* target;   // 58
};

float CombatAIFormulas_CalcRestoreRestrictTime(void* source);                                                // the computed value
void CombatBlackboard_Set_AITimer(void* target, const void* key, ComputedFloatPair* pair);       // takes the keyed pair
extern float AITimer_fTimer;   // the fixed first value
extern uint8_t MagicRestoreRestrictionTimerKey;   // the key

// src: the function's name is not known. Passes {AITimer_fTimer, CombatAIFormulas_CalcRestoreRestrictTime(the owner's source)} under the key MagicRestoreRestrictionTimerKey to
// the event's target.
void CombatInventoryItemMagicT_Unequip_CombatMagicCaster_27(ComputedFloatOwner* owner, ComputedFloatEvent* event)
{
    float value = CombatAIFormulas_CalcRestoreRestrictTime(owner->middle->inner->source);
    ComputedFloatPair pair = { AITimer_fTimer, value };
    CombatBlackboard_Set_AITimer(event->target, &MagicRestoreRestrictionTimerKey, &pair);
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_27

// @f4 0x141083cf0
namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_28 {
class CombatInventoryItemPotion;

class CombatMagicCasterScript;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterScript>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatMagicCaster_28(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterScript>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_28

// @f4 0x141083d00
namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_29 {
class CombatInventoryItemPotion;

class CombatMagicCasterStagger;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterStagger>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatMagicCaster_29(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterStagger>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_29

// @f4 0x141083d10
namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_30 {
class CombatInventoryItemPotion;

class CombatMagicCasterSummon;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterSummon>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatMagicCaster_30(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterSummon>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_30

// @f4 0x141083d20
namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_31 {
class CombatInventoryItemPotion;

class CombatMagicCasterTargetEffect;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterTargetEffect>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatMagicCaster_31(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterTargetEffect>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_31

// @f4 0x141083d30
namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_32 {
class CombatInventoryItemPotion;

class CombatMagicCasterWard;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterWard>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatMagicCaster_32(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterWard>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_32

// @f4 0x141083d40
namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_33 {
class CombatInventoryItemScroll;

class CombatMagicCasterArmor;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterArmor>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatMagicCaster_33(CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterArmor>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_33

// @f4 0x141083d50
namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_34 {
class CombatInventoryItemScroll;

class CombatMagicCasterBoundItem;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterBoundItem>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatMagicCaster_34(CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterBoundItem>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_34

// @f4 0x141083d60
namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_35 {
class CombatInventoryItemScroll;

class CombatMagicCasterChameleon;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterChameleon>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatMagicCaster_35(CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterChameleon>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_35

// @f4 0x141083d70
namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_36 {
class CombatInventoryItemScroll;

class CombatMagicCasterCloak;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterCloak>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatMagicCaster_36(CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterCloak>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_36

// @f4 0x141083d80
namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_37 {
class CombatInventoryItemScroll;

class CombatMagicCasterDisarm;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterDisarm>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatMagicCaster_37(CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterDisarm>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_37

// @f4 0x141083d90
namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_38 {
class CombatInventoryItemScroll;

class CombatMagicCasterInvisibility;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterInvisibility>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatMagicCaster_38(CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterInvisibility>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_38

// @f4 0x141083da0
namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_39 {
class CombatInventoryItemScroll;

class CombatMagicCasterLight;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterLight>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatMagicCaster_39(CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterLight>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_39

// @f4 0x141083db0
namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_40 {
class CombatInventoryItemScroll;

class CombatMagicCasterOffensive;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterOffensive>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatMagicCaster_40(CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterOffensive>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_40

// @f4 0x141083dc0
namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_41 {
class CombatInventoryItemScroll;

class CombatMagicCasterParalyze;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatMagicCaster_41(CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_41

// @f4 0x141083dd0
namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_42 {
class CombatInventoryItemScroll;

class CombatMagicCasterReanimate;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterReanimate>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatMagicCaster_42(CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterReanimate>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_42

// @f4 0x141083de0
namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_43 {
// src: reasoned layout from this function: the pair passed on (the fixed first value, then the computed one)
struct ComputedFloatPair {
    float first;    // 00
    float second;   // 04
};

// src: reasoned layout from this function: the inner object (the value source at +0xD8)
struct ComputedFloatInner {
    uint8_t unk00[0xd8];
    void* source;   // D8
};

// src: reasoned layout from this function: the middle object (the inner one at +0x10)
struct ComputedFloatMiddle {
    uint8_t unk00[0x10];
    ComputedFloatInner* inner;   // 10
};

// src: reasoned layout from this function: the owner (the middle object at +0x38)
struct ComputedFloatOwner {
    uint8_t unk00[0x38];
    ComputedFloatMiddle* middle;   // 38
};

// src: reasoned layout from this function: the second argument (the target at +0x58)
struct ComputedFloatEvent {
    uint8_t unk00[0x58];
    void* target;   // 58
};

float CombatAIFormulas_CalcRestoreRestrictTime(void* source);                                                // the computed value
void CombatBlackboard_Set_AITimer(void* target, const void* key, ComputedFloatPair* pair);       // takes the keyed pair
extern float AITimer_fTimer;   // the fixed first value
extern uint8_t MagicRestoreRestrictionTimerKey;   // the key

// src: the function's name is not known. Passes {AITimer_fTimer, CombatAIFormulas_CalcRestoreRestrictTime(the owner's source)} under the key MagicRestoreRestrictionTimerKey to
// the event's target.
void CombatInventoryItemMagicT_Unequip_CombatMagicCaster_43(ComputedFloatOwner* owner, ComputedFloatEvent* event)
{
    float value = CombatAIFormulas_CalcRestoreRestrictTime(owner->middle->inner->source);
    ComputedFloatPair pair = { AITimer_fTimer, value };
    CombatBlackboard_Set_AITimer(event->target, &MagicRestoreRestrictionTimerKey, &pair);
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_43

// @f4 0x141083e30
namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_44 {
class CombatInventoryItemScroll;

class CombatMagicCasterScript;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterScript>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatMagicCaster_44(CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterScript>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_44

// @f4 0x141083e40
namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_45 {
class CombatInventoryItemScroll;

class CombatMagicCasterStagger;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterStagger>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatMagicCaster_45(CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterStagger>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_45

// @f4 0x141083e50
namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_46 {
class CombatInventoryItemScroll;

class CombatMagicCasterSummon;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterSummon>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatMagicCaster_46(CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterSummon>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_46

// @f4 0x141083e60
namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_47 {
class CombatInventoryItemScroll;

class CombatMagicCasterTargetEffect;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterTargetEffect>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatMagicCaster_47(CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterTargetEffect>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_47

// @f4 0x141083e70
namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_48 {
class CombatInventoryItemScroll;

class CombatMagicCasterWard;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterWard>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatMagicCaster_48(CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterWard>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_48

// @f4 0x141083e80
namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_49 {
class CombatInventoryItemStaff;

class CombatMagicCasterArmor;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterArmor>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatMagicCaster_49(CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterArmor>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_49

// @f4 0x141083e90
namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_50 {
class CombatInventoryItemStaff;

class CombatMagicCasterBoundItem;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterBoundItem>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatMagicCaster_50(CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterBoundItem>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_50

// @f4 0x141083ea0
namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_51 {
class CombatInventoryItemStaff;

class CombatMagicCasterChameleon;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterChameleon>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatMagicCaster_51(CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterChameleon>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_51

// @f4 0x141083eb0
namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_52 {
class CombatInventoryItemStaff;

class CombatMagicCasterCloak;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterCloak>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatMagicCaster_52(CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterCloak>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_52

// @f4 0x141083ec0
namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_53 {
class CombatInventoryItemStaff;

class CombatMagicCasterDisarm;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterDisarm>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatMagicCaster_53(CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterDisarm>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_53

// @f4 0x141083ed0
namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_54 {
class CombatInventoryItemStaff;

class CombatMagicCasterInvisibility;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterInvisibility>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatMagicCaster_54(CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterInvisibility>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_54

// @f4 0x141083ee0
namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_55 {
class CombatInventoryItemStaff;

class CombatMagicCasterLight;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterLight>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatMagicCaster_55(CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterLight>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_55

// @f4 0x141083ef0
namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_56 {
class CombatInventoryItemStaff;

class CombatMagicCasterOffensive;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterOffensive>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatMagicCaster_56(CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterOffensive>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_56

// @f4 0x141083f00
namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_57 {
class CombatInventoryItemStaff;

class CombatMagicCasterParalyze;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterParalyze>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatMagicCaster_57(CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterParalyze>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_57

// @f4 0x141083f10
namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_58 {
class CombatInventoryItemStaff;

class CombatMagicCasterReanimate;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterReanimate>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatMagicCaster_58(CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterReanimate>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_58

// @f4 0x141083f20
namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_59 {
// src: reasoned layout from this function: the pair passed on (the fixed first value, then the computed one)
struct ComputedFloatPair {
    float first;    // 00
    float second;   // 04
};

// src: reasoned layout from this function: the inner object (the value source at +0xD8)
struct ComputedFloatInner {
    uint8_t unk00[0xd8];
    void* source;   // D8
};

// src: reasoned layout from this function: the middle object (the inner one at +0x10)
struct ComputedFloatMiddle {
    uint8_t unk00[0x10];
    ComputedFloatInner* inner;   // 10
};

// src: reasoned layout from this function: the owner (the middle object at +0x38)
struct ComputedFloatOwner {
    uint8_t unk00[0x38];
    ComputedFloatMiddle* middle;   // 38
};

// src: reasoned layout from this function: the second argument (the target at +0x58)
struct ComputedFloatEvent {
    uint8_t unk00[0x58];
    void* target;   // 58
};

float CombatAIFormulas_CalcRestoreRestrictTime(void* source);                                                // the computed value
void CombatBlackboard_Set_AITimer(void* target, const void* key, ComputedFloatPair* pair);       // takes the keyed pair
extern float AITimer_fTimer;   // the fixed first value
extern uint8_t MagicRestoreRestrictionTimerKey;   // the key

// src: the function's name is not known. Passes {AITimer_fTimer, CombatAIFormulas_CalcRestoreRestrictTime(the owner's source)} under the key MagicRestoreRestrictionTimerKey to
// the event's target.
void CombatInventoryItemMagicT_Unequip_CombatMagicCaster_59(ComputedFloatOwner* owner, ComputedFloatEvent* event)
{
    float value = CombatAIFormulas_CalcRestoreRestrictTime(owner->middle->inner->source);
    ComputedFloatPair pair = { AITimer_fTimer, value };
    CombatBlackboard_Set_AITimer(event->target, &MagicRestoreRestrictionTimerKey, &pair);
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_59

// @f4 0x141083f70
namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_60 {
// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterScript>,
// virtual function slot 15. Default no-op behavior.
void CombatInventoryItemMagicT_Unequip_CombatMagicCaster_60()
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_60

// @f4 0x141083f80
namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_61 {
// Does nothing (an empty override or callback).
void CombatInventoryItemMagicT_Unequip_CombatMagicCaster_61()
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_61

// @f4 0x141083f90
namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_62 {
// Does nothing (an empty override or callback).
void CombatInventoryItemMagicT_Unequip_CombatMagicCaster_62()
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_62

// @f4 0x141083fa0
namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_63 {
// Does nothing (an empty override or callback).
void CombatInventoryItemMagicT_Unequip_CombatMagicCaster_63()
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_63

// @f4 0x141083fb0
namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_64 {
// Does nothing (an empty override or callback).
void CombatInventoryItemMagicT_Unequip_CombatMagicCaster_64()
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatMagicCaster_64

// @f4 0x141083fc0
namespace ns_CombatMagicCaster_Unequip {
// Does nothing (an empty override or callback).
void CombatMagicCaster_Unequip()
{
}
}   // namespace ns_CombatMagicCaster_Unequip

// @f4 0x142ab94a0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatMagicCaster {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatMagicCaster();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatMagicCaster() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatMagicCaster);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatMagicCaster

// @f4 0x142ab94d0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatMagicCaster {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatMagicCaster()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatMagicCaster

// @f4 0x142ab94e0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatMagicCaster {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatMagicCaster();

void init_BSResource_StreamerTraits_MaxKeyValue_CombatMagicCaster()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_CombatMagicCaster);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatMagicCaster

// @f4 0x142ab94f0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatMagicCaster_2 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatMagicCaster_2();

void init_BSResource_StreamerTraits_MaxKeyValue_CombatMagicCaster_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_CombatMagicCaster_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatMagicCaster_2

// @f4 0x142ab9500
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatMagicCaster_3 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatMagicCaster_3();

void init_BSResource_StreamerTraits_MaxKeyValue_CombatMagicCaster_3()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_CombatMagicCaster_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatMagicCaster_3

// @f4 0x142ab9510
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatMagicCaster_4 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatMagicCaster_4();

void init_BSResource_StreamerTraits_MaxKeyValue_CombatMagicCaster_4()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_CombatMagicCaster_4);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatMagicCaster_4

// @f4 0x142ab9520
namespace ns_init_BSAttachTechniques_AttachTechniqueM_CombatMagicCaster {
void atexit_atonexit(void (*)());
void atexit_BSAttachTechniques_AttachTechniqueM_CombatMagicCaster();

void init_BSAttachTechniques_AttachTechniqueM_CombatMagicCaster()
{
    atexit_atonexit(atexit_BSAttachTechniques_AttachTechniqueM_CombatMagicCaster);
}
}   // namespace ns_init_BSAttachTechniques_AttachTechniqueM_CombatMagicCaster

// @f4 0x142ab9530
namespace ns_init_CombatMagicEffectDataArray {
struct Setting;
struct ActorValueInfo {
    void* dispatch;
    void* sourceFiles;
    unsigned flags;
    unsigned formId;
};
extern ActorValueInfo** BSTSingletonImplicit_ActorValue_QInstance();

struct CombatMagicRule {
    unsigned kind;
    unsigned formId;
    bool inverted;
    bool enabled;
    float scale;
    Setting* minimumCastTime;
    void (*evaluate)();
    void (*begin)();
    void (*end)();
};
extern CombatMagicRule CombatMagicEffectDataArray_CombatMagicCaster[];
extern Setting fCombatMagicOffensiveMinCastTime_2;  // fCombatMagicOffensiveMinCastTime
extern void GetEffectMagnitudeStandard();
extern void GetEffectScoreStandard();
extern void CreateMagicItem_CombatMagicCasterOffensive();
extern void GetEffectScoreDamageStaminaMagicka();
extern Setting fCombatMagicDefaultMinCastTime_2;  // fCombatMagicDefaultMinCastTime
extern void CreateMagicItem_CombatMagicCasterStagger();
extern Setting fCombatMagicTargetEffectMinCastTime_2;  // fCombatMagicTargetEffectMinCastTime
extern void CreateMagicItem_CombatMagicCasterDisarm();
extern void CreateMagicItem_CombatMagicCasterTargetEffect();
extern void GetEffectMagnitudeCost();
extern void CreateMagicItem_CombatMagicCasterScript();
extern void GetEffectScoreScript();
extern Setting fCombatMagicParalyzeMinCastTime_2;  // fCombatMagicParalyzeMinCastTime
extern void CreateMagicItem_CombatMagicCasterParalyze();
extern void CreateMagicItem_CombatMagicCasterRestore();
extern Setting fCombatMagicWardMinCastTime_2;  // fCombatMagicWardMinCastTime
extern void CreateMagicItem_CombatMagicCasterWard();
extern Setting fCombatMagicSummonMinCastTime_2;  // fCombatMagicSummonMinCastTime
extern void CreateMagicItem_CombatMagicCasterSummon();
extern Setting fCombatMagicCloakMinCastTime_2;  // fCombatMagicCloakMinCastTime
extern void CreateMagicItem_CombatMagicCasterCloak();
extern Setting fCombatMagicLightMinCastTime_2;  // fCombatMagicLightMinCastTime
extern void CreateMagicItem_CombatMagicCasterLight();
extern Setting fCombatMagicInvisibilityMinCastTime_2;  // fCombatMagicInvisibilityMinCastTime
extern void CreateMagicItem_CombatMagicCasterInvisibility();
extern Setting fCombatMagicChameleonMinCastTime_2;  // fCombatMagicChameleonMinCastTime
extern void CreateMagicItem_CombatMagicCasterChameleon();
extern void CreateMagicItem_CombatMagicCasterBoundItem();
extern Setting fCombatMagicReanimateMinCastTime_2;  // fCombatMagicReanimateMinCastTime
extern Setting fCombatMagicArmorMinCastTime_2;  // fCombatMagicArmorMinCastTime
extern void CreateMagicItem_CombatMagicCasterArmor();
extern void CreateMagicItem_CombatMagicCasterReanimate();

void init_CombatMagicEffectDataArray() {
    CombatMagicEffectDataArray_CombatMagicCaster[0].formId = BSTSingletonImplicit_ActorValue_QInstance()[27]->formId;
    CombatMagicEffectDataArray_CombatMagicCaster[0].inverted = false;
    CombatMagicEffectDataArray_CombatMagicCaster[0].enabled = true;
    CombatMagicEffectDataArray_CombatMagicCaster[0].scale = 1.0f;
    CombatMagicEffectDataArray_CombatMagicCaster[0].minimumCastTime = &fCombatMagicOffensiveMinCastTime_2;
    CombatMagicEffectDataArray_CombatMagicCaster[0].evaluate = CreateMagicItem_CombatMagicCasterOffensive;
    CombatMagicEffectDataArray_CombatMagicCaster[0].begin = GetEffectMagnitudeStandard;
    CombatMagicEffectDataArray_CombatMagicCaster[0].end = GetEffectScoreStandard;

    CombatMagicEffectDataArray_CombatMagicCaster[1].kind = 0;
    CombatMagicEffectDataArray_CombatMagicCaster[1].formId = BSTSingletonImplicit_ActorValue_QInstance()[1]->formId;
    CombatMagicEffectDataArray_CombatMagicCaster[1].inverted = false;
    CombatMagicEffectDataArray_CombatMagicCaster[1].enabled = true;
    CombatMagicEffectDataArray_CombatMagicCaster[1].scale = 0.5f;
    CombatMagicEffectDataArray_CombatMagicCaster[1].minimumCastTime = &fCombatMagicOffensiveMinCastTime_2;
    CombatMagicEffectDataArray_CombatMagicCaster[1].evaluate = 0;
    CombatMagicEffectDataArray_CombatMagicCaster[1].begin = GetEffectMagnitudeStandard;
    CombatMagicEffectDataArray_CombatMagicCaster[1].end = GetEffectScoreDamageStaminaMagicka;

    CombatMagicEffectDataArray_CombatMagicCaster[2].kind = 0;
    CombatMagicEffectDataArray_CombatMagicCaster[2].formId = BSTSingletonImplicit_ActorValue_QInstance()[72]->formId;
    CombatMagicEffectDataArray_CombatMagicCaster[2].inverted = false;
    CombatMagicEffectDataArray_CombatMagicCaster[2].enabled = true;
    CombatMagicEffectDataArray_CombatMagicCaster[2].scale = 0.33f;
    CombatMagicEffectDataArray_CombatMagicCaster[2].minimumCastTime = &fCombatMagicOffensiveMinCastTime_2;
    CombatMagicEffectDataArray_CombatMagicCaster[2].evaluate = 0;
    CombatMagicEffectDataArray_CombatMagicCaster[2].begin = GetEffectMagnitudeStandard;
    CombatMagicEffectDataArray_CombatMagicCaster[2].end = GetEffectScoreDamageStaminaMagicka;

    CombatMagicEffectDataArray_CombatMagicCaster[3].kind = 0x21;
    CombatMagicEffectDataArray_CombatMagicCaster[3].formId = 0;
    CombatMagicEffectDataArray_CombatMagicCaster[3].inverted = false;
    CombatMagicEffectDataArray_CombatMagicCaster[3].enabled = true;
    CombatMagicEffectDataArray_CombatMagicCaster[3].scale = 1e+01f;
    CombatMagicEffectDataArray_CombatMagicCaster[3].minimumCastTime = &fCombatMagicDefaultMinCastTime_2;
    CombatMagicEffectDataArray_CombatMagicCaster[3].evaluate = CreateMagicItem_CombatMagicCasterStagger;
    CombatMagicEffectDataArray_CombatMagicCaster[3].begin = GetEffectMagnitudeStandard;
    CombatMagicEffectDataArray_CombatMagicCaster[3].end = GetEffectScoreStandard;

    CombatMagicEffectDataArray_CombatMagicCaster[4].kind = 0x21;
    CombatMagicEffectDataArray_CombatMagicCaster[4].formId = 0;
    CombatMagicEffectDataArray_CombatMagicCaster[4].inverted = true;
    CombatMagicEffectDataArray_CombatMagicCaster[4].enabled = true;
    CombatMagicEffectDataArray_CombatMagicCaster[4].scale = 1e+01f;
    CombatMagicEffectDataArray_CombatMagicCaster[4].minimumCastTime = &fCombatMagicDefaultMinCastTime_2;
    CombatMagicEffectDataArray_CombatMagicCaster[4].evaluate = CreateMagicItem_CombatMagicCasterStagger;
    CombatMagicEffectDataArray_CombatMagicCaster[4].begin = GetEffectMagnitudeStandard;
    CombatMagicEffectDataArray_CombatMagicCaster[4].end = GetEffectScoreStandard;

    CombatMagicEffectDataArray_CombatMagicCaster[5].kind = 9;
    CombatMagicEffectDataArray_CombatMagicCaster[5].formId = 0;
    CombatMagicEffectDataArray_CombatMagicCaster[5].inverted = false;
    CombatMagicEffectDataArray_CombatMagicCaster[5].enabled = true;
    CombatMagicEffectDataArray_CombatMagicCaster[5].scale = 1e+01f;
    CombatMagicEffectDataArray_CombatMagicCaster[5].minimumCastTime = &fCombatMagicDefaultMinCastTime_2;
    CombatMagicEffectDataArray_CombatMagicCaster[5].evaluate = CreateMagicItem_CombatMagicCasterDisarm;
    CombatMagicEffectDataArray_CombatMagicCaster[5].begin = GetEffectMagnitudeStandard;
    CombatMagicEffectDataArray_CombatMagicCaster[5].end = GetEffectScoreStandard;

    CombatMagicEffectDataArray_CombatMagicCaster[6].kind = 0xa;
    CombatMagicEffectDataArray_CombatMagicCaster[6].formId = 0;
    CombatMagicEffectDataArray_CombatMagicCaster[6].inverted = false;
    CombatMagicEffectDataArray_CombatMagicCaster[6].enabled = true;
    CombatMagicEffectDataArray_CombatMagicCaster[6].scale = 1e+01f;
    CombatMagicEffectDataArray_CombatMagicCaster[6].minimumCastTime = &fCombatMagicTargetEffectMinCastTime_2;
    CombatMagicEffectDataArray_CombatMagicCaster[6].evaluate = CreateMagicItem_CombatMagicCasterTargetEffect;
    CombatMagicEffectDataArray_CombatMagicCaster[6].begin = GetEffectMagnitudeStandard;
    CombatMagicEffectDataArray_CombatMagicCaster[6].end = GetEffectScoreStandard;

    CombatMagicEffectDataArray_CombatMagicCaster[7].kind = 0x2a;
    CombatMagicEffectDataArray_CombatMagicCaster[7].formId = BSTSingletonImplicit_ActorValue_QInstance()[19]->formId;
    CombatMagicEffectDataArray_CombatMagicCaster[7].inverted = false;
    CombatMagicEffectDataArray_CombatMagicCaster[7].enabled = true;
    CombatMagicEffectDataArray_CombatMagicCaster[7].scale = 5.0f;
    CombatMagicEffectDataArray_CombatMagicCaster[7].minimumCastTime = &fCombatMagicTargetEffectMinCastTime_2;
    CombatMagicEffectDataArray_CombatMagicCaster[7].evaluate = CreateMagicItem_CombatMagicCasterTargetEffect;
    CombatMagicEffectDataArray_CombatMagicCaster[7].begin = GetEffectMagnitudeStandard;
    CombatMagicEffectDataArray_CombatMagicCaster[7].end = GetEffectScoreStandard;

    CombatMagicEffectDataArray_CombatMagicCaster[8].kind = 0x18;
    CombatMagicEffectDataArray_CombatMagicCaster[8].formId = BSTSingletonImplicit_ActorValue_QInstance()[19]->formId;
    CombatMagicEffectDataArray_CombatMagicCaster[8].inverted = false;
    CombatMagicEffectDataArray_CombatMagicCaster[8].enabled = true;
    CombatMagicEffectDataArray_CombatMagicCaster[8].scale = 3.0f;
    CombatMagicEffectDataArray_CombatMagicCaster[8].minimumCastTime = &fCombatMagicTargetEffectMinCastTime_2;
    CombatMagicEffectDataArray_CombatMagicCaster[8].evaluate = CreateMagicItem_CombatMagicCasterTargetEffect;
    CombatMagicEffectDataArray_CombatMagicCaster[8].begin = GetEffectMagnitudeStandard;
    CombatMagicEffectDataArray_CombatMagicCaster[8].end = GetEffectScoreStandard;

    CombatMagicEffectDataArray_CombatMagicCaster[9].kind = 0x15;
    CombatMagicEffectDataArray_CombatMagicCaster[9].formId = BSTSingletonImplicit_ActorValue_QInstance()[100]->formId;
    CombatMagicEffectDataArray_CombatMagicCaster[9].inverted = false;
    CombatMagicEffectDataArray_CombatMagicCaster[9].enabled = true;
    CombatMagicEffectDataArray_CombatMagicCaster[9].scale = 2e+01f;
    CombatMagicEffectDataArray_CombatMagicCaster[9].minimumCastTime = &fCombatMagicParalyzeMinCastTime_2;
    CombatMagicEffectDataArray_CombatMagicCaster[9].evaluate = CreateMagicItem_CombatMagicCasterParalyze;
    CombatMagicEffectDataArray_CombatMagicCaster[9].begin = GetEffectMagnitudeCost;
    CombatMagicEffectDataArray_CombatMagicCaster[9].end = GetEffectScoreStandard;

    CombatMagicEffectDataArray_CombatMagicCaster[10].kind = 1;
    CombatMagicEffectDataArray_CombatMagicCaster[10].formId = 0;
    CombatMagicEffectDataArray_CombatMagicCaster[10].inverted = false;
    CombatMagicEffectDataArray_CombatMagicCaster[10].enabled = true;
    CombatMagicEffectDataArray_CombatMagicCaster[10].scale = 1.0f;
    CombatMagicEffectDataArray_CombatMagicCaster[10].minimumCastTime = &fCombatMagicDefaultMinCastTime_2;
    CombatMagicEffectDataArray_CombatMagicCaster[10].evaluate = CreateMagicItem_CombatMagicCasterScript;
    CombatMagicEffectDataArray_CombatMagicCaster[10].begin = GetEffectMagnitudeCost;
    CombatMagicEffectDataArray_CombatMagicCaster[10].end = GetEffectScoreScript;

    CombatMagicEffectDataArray_CombatMagicCaster[11].kind = 0;
    CombatMagicEffectDataArray_CombatMagicCaster[11].formId = BSTSingletonImplicit_ActorValue_QInstance()[27]->formId;
    CombatMagicEffectDataArray_CombatMagicCaster[11].inverted = true;
    CombatMagicEffectDataArray_CombatMagicCaster[11].enabled = false;
    CombatMagicEffectDataArray_CombatMagicCaster[11].scale = 1.0f;
    CombatMagicEffectDataArray_CombatMagicCaster[11].minimumCastTime = &fCombatMagicDefaultMinCastTime_2;
    CombatMagicEffectDataArray_CombatMagicCaster[11].evaluate = CreateMagicItem_CombatMagicCasterRestore;
    CombatMagicEffectDataArray_CombatMagicCaster[11].begin = GetEffectMagnitudeStandard;
    CombatMagicEffectDataArray_CombatMagicCaster[11].end = GetEffectScoreStandard;

    CombatMagicEffectDataArray_CombatMagicCaster[12].kind = 0;
    CombatMagicEffectDataArray_CombatMagicCaster[12].formId = BSTSingletonImplicit_ActorValue_QInstance()[1]->formId;
    CombatMagicEffectDataArray_CombatMagicCaster[12].inverted = true;
    CombatMagicEffectDataArray_CombatMagicCaster[12].enabled = false;
    CombatMagicEffectDataArray_CombatMagicCaster[12].scale = 0.33f;
    CombatMagicEffectDataArray_CombatMagicCaster[12].minimumCastTime = &fCombatMagicDefaultMinCastTime_2;
    CombatMagicEffectDataArray_CombatMagicCaster[12].evaluate = CreateMagicItem_CombatMagicCasterRestore;
    CombatMagicEffectDataArray_CombatMagicCaster[12].begin = GetEffectMagnitudeStandard;
    CombatMagicEffectDataArray_CombatMagicCaster[12].end = GetEffectScoreStandard;

    CombatMagicEffectDataArray_CombatMagicCaster[13].kind = 0;
    CombatMagicEffectDataArray_CombatMagicCaster[13].formId = BSTSingletonImplicit_ActorValue_QInstance()[72]->formId;
    CombatMagicEffectDataArray_CombatMagicCaster[13].inverted = true;
    CombatMagicEffectDataArray_CombatMagicCaster[13].enabled = false;
    CombatMagicEffectDataArray_CombatMagicCaster[13].scale = 0.1f;
    CombatMagicEffectDataArray_CombatMagicCaster[13].minimumCastTime = &fCombatMagicDefaultMinCastTime_2;
    CombatMagicEffectDataArray_CombatMagicCaster[13].evaluate = 0;
    CombatMagicEffectDataArray_CombatMagicCaster[13].begin = GetEffectMagnitudeStandard;
    CombatMagicEffectDataArray_CombatMagicCaster[13].end = GetEffectScoreStandard;

    CombatMagicEffectDataArray_CombatMagicCaster[14].kind = 0;
    CombatMagicEffectDataArray_CombatMagicCaster[14].formId = BSTSingletonImplicit_ActorValue_QInstance()[78]->formId;
    CombatMagicEffectDataArray_CombatMagicCaster[14].inverted = true;
    CombatMagicEffectDataArray_CombatMagicCaster[14].enabled = false;
    CombatMagicEffectDataArray_CombatMagicCaster[14].scale = 1.0f;
    CombatMagicEffectDataArray_CombatMagicCaster[14].minimumCastTime = &fCombatMagicWardMinCastTime_2;
    CombatMagicEffectDataArray_CombatMagicCaster[14].evaluate = CreateMagicItem_CombatMagicCasterWard;
    CombatMagicEffectDataArray_CombatMagicCaster[14].begin = GetEffectMagnitudeStandard;
    CombatMagicEffectDataArray_CombatMagicCaster[14].end = GetEffectScoreStandard;

    CombatMagicEffectDataArray_CombatMagicCaster[15].kind = 0x1f;
    CombatMagicEffectDataArray_CombatMagicCaster[15].formId = BSTSingletonImplicit_ActorValue_QInstance()[27]->formId;
    CombatMagicEffectDataArray_CombatMagicCaster[15].inverted = true;
    CombatMagicEffectDataArray_CombatMagicCaster[15].enabled = false;
    CombatMagicEffectDataArray_CombatMagicCaster[15].scale = 1.0f;
    CombatMagicEffectDataArray_CombatMagicCaster[15].minimumCastTime = &fCombatMagicDefaultMinCastTime_2;
    CombatMagicEffectDataArray_CombatMagicCaster[15].evaluate = CreateMagicItem_CombatMagicCasterRestore;
    CombatMagicEffectDataArray_CombatMagicCaster[15].begin = GetEffectMagnitudeStandard;
    CombatMagicEffectDataArray_CombatMagicCaster[15].end = GetEffectScoreStandard;

    CombatMagicEffectDataArray_CombatMagicCaster[16].kind = 0x12;
    CombatMagicEffectDataArray_CombatMagicCaster[16].formId = 0;
    CombatMagicEffectDataArray_CombatMagicCaster[16].inverted = true;
    CombatMagicEffectDataArray_CombatMagicCaster[16].enabled = false;
    CombatMagicEffectDataArray_CombatMagicCaster[16].scale = 1.0f;
    CombatMagicEffectDataArray_CombatMagicCaster[16].minimumCastTime = &fCombatMagicSummonMinCastTime_2;
    CombatMagicEffectDataArray_CombatMagicCaster[16].evaluate = CreateMagicItem_CombatMagicCasterSummon;
    CombatMagicEffectDataArray_CombatMagicCaster[16].begin = GetEffectMagnitudeCost;
    CombatMagicEffectDataArray_CombatMagicCaster[16].end = GetEffectScoreStandard;

    CombatMagicEffectDataArray_CombatMagicCaster[17].kind = 0x12;
    CombatMagicEffectDataArray_CombatMagicCaster[17].formId = 0;
    CombatMagicEffectDataArray_CombatMagicCaster[17].inverted = false;
    CombatMagicEffectDataArray_CombatMagicCaster[17].enabled = false;
    CombatMagicEffectDataArray_CombatMagicCaster[17].scale = 1.0f;
    CombatMagicEffectDataArray_CombatMagicCaster[17].minimumCastTime = &fCombatMagicSummonMinCastTime_2;
    CombatMagicEffectDataArray_CombatMagicCaster[17].evaluate = CreateMagicItem_CombatMagicCasterSummon;
    CombatMagicEffectDataArray_CombatMagicCaster[17].begin = GetEffectMagnitudeCost;
    CombatMagicEffectDataArray_CombatMagicCaster[17].end = GetEffectScoreStandard;

    CombatMagicEffectDataArray_CombatMagicCaster[18].kind = 0x23;
    CombatMagicEffectDataArray_CombatMagicCaster[18].formId = 0;
    CombatMagicEffectDataArray_CombatMagicCaster[18].inverted = true;
    CombatMagicEffectDataArray_CombatMagicCaster[18].enabled = false;
    CombatMagicEffectDataArray_CombatMagicCaster[18].scale = 1.0f;
    CombatMagicEffectDataArray_CombatMagicCaster[18].minimumCastTime = &fCombatMagicCloakMinCastTime_2;
    CombatMagicEffectDataArray_CombatMagicCaster[18].evaluate = CreateMagicItem_CombatMagicCasterCloak;
    CombatMagicEffectDataArray_CombatMagicCaster[18].begin = GetEffectMagnitudeStandard;
    CombatMagicEffectDataArray_CombatMagicCaster[18].end = GetEffectScoreStandard;

    CombatMagicEffectDataArray_CombatMagicCaster[19].kind = 0xc;
    CombatMagicEffectDataArray_CombatMagicCaster[19].formId = 0;
    CombatMagicEffectDataArray_CombatMagicCaster[19].inverted = true;
    CombatMagicEffectDataArray_CombatMagicCaster[19].enabled = false;
    CombatMagicEffectDataArray_CombatMagicCaster[19].scale = 1.0f;
    CombatMagicEffectDataArray_CombatMagicCaster[19].minimumCastTime = &fCombatMagicLightMinCastTime_2;
    CombatMagicEffectDataArray_CombatMagicCaster[19].evaluate = CreateMagicItem_CombatMagicCasterLight;
    CombatMagicEffectDataArray_CombatMagicCaster[19].begin = GetEffectMagnitudeStandard;
    CombatMagicEffectDataArray_CombatMagicCaster[19].end = GetEffectScoreStandard;

    CombatMagicEffectDataArray_CombatMagicCaster[20].kind = 0xb;
    CombatMagicEffectDataArray_CombatMagicCaster[20].formId = BSTSingletonImplicit_ActorValue_QInstance()[33]->formId;
    CombatMagicEffectDataArray_CombatMagicCaster[20].inverted = true;
    CombatMagicEffectDataArray_CombatMagicCaster[20].enabled = false;
    CombatMagicEffectDataArray_CombatMagicCaster[20].scale = 1.0f;
    CombatMagicEffectDataArray_CombatMagicCaster[20].minimumCastTime = &fCombatMagicInvisibilityMinCastTime_2;
    CombatMagicEffectDataArray_CombatMagicCaster[20].evaluate = CreateMagicItem_CombatMagicCasterInvisibility;
    CombatMagicEffectDataArray_CombatMagicCaster[20].begin = GetEffectMagnitudeCost;
    CombatMagicEffectDataArray_CombatMagicCaster[20].end = GetEffectScoreStandard;

    CombatMagicEffectDataArray_CombatMagicCaster[21].kind = 0x31;
    CombatMagicEffectDataArray_CombatMagicCaster[21].formId = BSTSingletonImplicit_ActorValue_QInstance()[33]->formId;
    CombatMagicEffectDataArray_CombatMagicCaster[21].inverted = true;
    CombatMagicEffectDataArray_CombatMagicCaster[21].enabled = false;
    CombatMagicEffectDataArray_CombatMagicCaster[21].scale = 1.0f;
    CombatMagicEffectDataArray_CombatMagicCaster[21].minimumCastTime = &fCombatMagicChameleonMinCastTime_2;
    CombatMagicEffectDataArray_CombatMagicCaster[21].evaluate = CreateMagicItem_CombatMagicCasterChameleon;
    CombatMagicEffectDataArray_CombatMagicCaster[21].begin = GetEffectMagnitudeStandard;
    CombatMagicEffectDataArray_CombatMagicCaster[21].end = GetEffectScoreStandard;

    CombatMagicEffectDataArray_CombatMagicCaster[22].kind = 0x11;
    CombatMagicEffectDataArray_CombatMagicCaster[22].formId = 0;
    CombatMagicEffectDataArray_CombatMagicCaster[22].inverted = true;
    CombatMagicEffectDataArray_CombatMagicCaster[22].enabled = false;
    CombatMagicEffectDataArray_CombatMagicCaster[22].scale = 1.0f;
    CombatMagicEffectDataArray_CombatMagicCaster[22].minimumCastTime = &fCombatMagicDefaultMinCastTime_2;
    CombatMagicEffectDataArray_CombatMagicCaster[22].evaluate = CreateMagicItem_CombatMagicCasterBoundItem;
    CombatMagicEffectDataArray_CombatMagicCaster[22].begin = GetEffectMagnitudeCost;
    CombatMagicEffectDataArray_CombatMagicCaster[22].end = GetEffectScoreStandard;

    CombatMagicEffectDataArray_CombatMagicCaster[23].kind = 0;
    CombatMagicEffectDataArray_CombatMagicCaster[23].formId = BSTSingletonImplicit_ActorValue_QInstance()[21]->formId;
    CombatMagicEffectDataArray_CombatMagicCaster[23].inverted = true;
    CombatMagicEffectDataArray_CombatMagicCaster[23].enabled = false;
    CombatMagicEffectDataArray_CombatMagicCaster[23].scale = 1.0f;
    CombatMagicEffectDataArray_CombatMagicCaster[23].minimumCastTime = &fCombatMagicArmorMinCastTime_2;
    CombatMagicEffectDataArray_CombatMagicCaster[23].evaluate = CreateMagicItem_CombatMagicCasterArmor;
    CombatMagicEffectDataArray_CombatMagicCaster[23].begin = GetEffectMagnitudeStandard;
    CombatMagicEffectDataArray_CombatMagicCaster[23].end = GetEffectScoreStandard;

    CombatMagicEffectDataArray_CombatMagicCaster[24].kind = 0x16;
    CombatMagicEffectDataArray_CombatMagicCaster[24].formId = 0;
    CombatMagicEffectDataArray_CombatMagicCaster[24].inverted = false;
    CombatMagicEffectDataArray_CombatMagicCaster[24].enabled = false;
    CombatMagicEffectDataArray_CombatMagicCaster[24].scale = 1e+01f;
    CombatMagicEffectDataArray_CombatMagicCaster[24].minimumCastTime = &fCombatMagicReanimateMinCastTime_2;
    CombatMagicEffectDataArray_CombatMagicCaster[24].evaluate = CreateMagicItem_CombatMagicCasterReanimate;
    CombatMagicEffectDataArray_CombatMagicCaster[24].begin = GetEffectMagnitudeStandard;
    CombatMagicEffectDataArray_CombatMagicCaster[24].end = GetEffectScoreStandard;

    CombatMagicEffectDataArray_CombatMagicCaster[25].kind = 0x2f;
    CombatMagicEffectDataArray_CombatMagicCaster[25].formId = 0;
    CombatMagicEffectDataArray_CombatMagicCaster[25].inverted = true;
    CombatMagicEffectDataArray_CombatMagicCaster[25].enabled = false;
    CombatMagicEffectDataArray_CombatMagicCaster[25].scale = 1e+01f;
    CombatMagicEffectDataArray_CombatMagicCaster[25].minimumCastTime = &fCombatMagicReanimateMinCastTime_2;
    CombatMagicEffectDataArray_CombatMagicCaster[25].evaluate = CreateMagicItem_CombatMagicCasterReanimate;
    CombatMagicEffectDataArray_CombatMagicCaster[25].begin = GetEffectMagnitudeStandard;
    CombatMagicEffectDataArray_CombatMagicCaster[25].end = GetEffectScoreStandard;

    CombatMagicEffectDataArray_CombatMagicCaster[26].kind = 1;
    CombatMagicEffectDataArray_CombatMagicCaster[26].formId = 0;
    CombatMagicEffectDataArray_CombatMagicCaster[26].inverted = true;
    CombatMagicEffectDataArray_CombatMagicCaster[26].enabled = false;
    CombatMagicEffectDataArray_CombatMagicCaster[26].scale = 1.0f;
    CombatMagicEffectDataArray_CombatMagicCaster[26].minimumCastTime = &fCombatMagicDefaultMinCastTime_2;
    CombatMagicEffectDataArray_CombatMagicCaster[26].evaluate = CreateMagicItem_CombatMagicCasterScript;
    CombatMagicEffectDataArray_CombatMagicCaster[26].begin = GetEffectMagnitudeCost;
    CombatMagicEffectDataArray_CombatMagicCaster[26].end = GetEffectScoreScript;

}
}   // namespace ns_init_CombatMagicEffectDataArray

// @f4 0x142ab9d80
namespace ns_init_DEG_120_CombatMagicCaster {
extern float DEG_1_CombatMagicCaster;
extern float DEG_120_CombatMagicCaster;

// Derives one global setting from another at startup.
void init_DEG_120_CombatMagicCaster()
{
    DEG_120_CombatMagicCaster = DEG_1_CombatMagicCaster * 120.0f;
}
}   // namespace ns_init_DEG_120_CombatMagicCaster

// @f4 0x142ab9da0
namespace ns_init_DEG_15_CombatMagicCaster {
extern float DEG_1_CombatMagicCaster;
extern float DEG_15_CombatMagicCaster;

// Derives one global setting from another at startup.
void init_DEG_15_CombatMagicCaster()
{
    DEG_15_CombatMagicCaster = DEG_1_CombatMagicCaster * 15.0f;
}
}   // namespace ns_init_DEG_15_CombatMagicCaster

// @f4 0x142ab9dc0
namespace ns_init_DEG_1_CombatMagicCaster {
extern float DEG_TO_RAD_CombatMagicCaster;
extern float DEG_1_CombatMagicCaster;

void init_DEG_1_CombatMagicCaster()
{
    DEG_1_CombatMagicCaster = DEG_TO_RAD_CombatMagicCaster;
}
}   // namespace ns_init_DEG_1_CombatMagicCaster

// @f4 0x142ab9de0
namespace ns_init_DEG_90_CombatMagicCaster {
extern float DEG_1_CombatMagicCaster;
extern float DEG_90_CombatMagicCaster;

// Derives one global setting from another at startup.
void init_DEG_90_CombatMagicCaster()
{
    DEG_90_CombatMagicCaster = DEG_1_CombatMagicCaster * 90.0f;
}
}   // namespace ns_init_DEG_90_CombatMagicCaster

// @f4 0x142ab9e00
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatMagicCaster {
extern unsigned char EmptyIdentifierSC_CombatMagicCaster[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatMagicCaster()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_CombatMagicCaster, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatMagicCaster

// @f4 0x142ab9e10
namespace ns_init_MagicDisarmRestrictionTimerKey {

extern char string_931;

struct KeyObject {
    void* vtable;
};

extern KeyObject MagicDisarmRestrictionTimerKey;
extern char CombatBlackboardKey_AITimer_vftable;
extern __declspec(thread) int etMemContextS_2;

void CombatBlackboardMemberBase_ctor(KeyObject* object, const char* name);
void* BSTSingletonImplicit_CombatBlackboardManager_QInstance();
void CombatBlackboardManager_AddMember(void* manager, KeyObject* key);
void atexit_MagicDisarmRestrictionTimerKey();
int atexit_atonexit(void (*callback)());

// Registers one static key object and returns the registrar's result.
int init_MagicDisarmRestrictionTimerKey() {
    CombatBlackboardMemberBase_ctor(&MagicDisarmRestrictionTimerKey, &string_931);
    MagicDisarmRestrictionTimerKey.vtable = &CombatBlackboardKey_AITimer_vftable;
    int saved = etMemContextS_2;
    etMemContextS_2 = 0x71;
    void* manager = BSTSingletonImplicit_CombatBlackboardManager_QInstance();
    CombatBlackboardManager_AddMember(manager, &MagicDisarmRestrictionTimerKey);
    etMemContextS_2 = saved;
    return atexit_atonexit(atexit_MagicDisarmRestrictionTimerKey);
}

}   // namespace ns_init_MagicDisarmRestrictionTimerKey

// @f4 0x142ab9e90
namespace ns_init_MagicParalyzeRestrictionTimerKey {

extern char string_933;

struct KeyObject {
    void* vtable;
};

extern KeyObject MagicParalyzeRestrictionTimerKey;
extern char CombatBlackboardKey_AITimer_vftable;
extern __declspec(thread) int etMemContextS_2;

void CombatBlackboardMemberBase_ctor(KeyObject* object, const char* name);
void* BSTSingletonImplicit_CombatBlackboardManager_QInstance();
void CombatBlackboardManager_AddMember(void* manager, KeyObject* key);
void atexit_MagicParalyzeRestrictionTimerKey();
int atexit_atonexit(void (*callback)());

// Registers one static key object and returns the registrar's result.
int init_MagicParalyzeRestrictionTimerKey() {
    CombatBlackboardMemberBase_ctor(&MagicParalyzeRestrictionTimerKey, &string_933);
    MagicParalyzeRestrictionTimerKey.vtable = &CombatBlackboardKey_AITimer_vftable;
    int saved = etMemContextS_2;
    etMemContextS_2 = 0x71;
    void* manager = BSTSingletonImplicit_CombatBlackboardManager_QInstance();
    CombatBlackboardManager_AddMember(manager, &MagicParalyzeRestrictionTimerKey);
    etMemContextS_2 = saved;
    return atexit_atonexit(atexit_MagicParalyzeRestrictionTimerKey);
}

}   // namespace ns_init_MagicParalyzeRestrictionTimerKey

// @f4 0x142ab9f10
namespace ns_init_MagicReanimateRestrictionTimerKey {

extern char string_932;

struct KeyObject {
    void* vtable;
};

extern KeyObject MagicReanimateRestrictionTimerKey;
extern char CombatBlackboardKey_AITimer_vftable;
extern __declspec(thread) int etMemContextS_2;

void CombatBlackboardMemberBase_ctor(KeyObject* object, const char* name);
void* BSTSingletonImplicit_CombatBlackboardManager_QInstance();
void CombatBlackboardManager_AddMember(void* manager, KeyObject* key);
void atexit_MagicReanimateRestrictionTimerKey();
int atexit_atonexit(void (*callback)());

// Registers one static key object and returns the registrar's result.
int init_MagicReanimateRestrictionTimerKey() {
    CombatBlackboardMemberBase_ctor(&MagicReanimateRestrictionTimerKey, &string_932);
    MagicReanimateRestrictionTimerKey.vtable = &CombatBlackboardKey_AITimer_vftable;
    int saved = etMemContextS_2;
    etMemContextS_2 = 0x71;
    void* manager = BSTSingletonImplicit_CombatBlackboardManager_QInstance();
    CombatBlackboardManager_AddMember(manager, &MagicReanimateRestrictionTimerKey);
    etMemContextS_2 = saved;
    return atexit_atonexit(atexit_MagicReanimateRestrictionTimerKey);
}

}   // namespace ns_init_MagicReanimateRestrictionTimerKey

// @f4 0x142ab9f90
namespace ns_init_MagicRestoreRestrictionTimerKey {

extern char string_928;

struct KeyObject {
    void* vtable;
};

extern KeyObject MagicRestoreRestrictionTimerKey;
extern char CombatBlackboardKey_AITimer_vftable;
extern __declspec(thread) int etMemContextS_2;

void CombatBlackboardMemberBase_ctor(KeyObject* object, const char* name);
void* BSTSingletonImplicit_CombatBlackboardManager_QInstance();
void CombatBlackboardManager_AddMember(void* manager, KeyObject* key);
void atexit_MagicRestoreRestrictionTimerKey();
int atexit_atonexit(void (*callback)());

// Registers one static key object and returns the registrar's result.
int init_MagicRestoreRestrictionTimerKey() {
    CombatBlackboardMemberBase_ctor(&MagicRestoreRestrictionTimerKey, &string_928);
    MagicRestoreRestrictionTimerKey.vtable = &CombatBlackboardKey_AITimer_vftable;
    int saved = etMemContextS_2;
    etMemContextS_2 = 0x71;
    void* manager = BSTSingletonImplicit_CombatBlackboardManager_QInstance();
    CombatBlackboardManager_AddMember(manager, &MagicRestoreRestrictionTimerKey);
    etMemContextS_2 = saved;
    return atexit_atonexit(atexit_MagicRestoreRestrictionTimerKey);
}

}   // namespace ns_init_MagicRestoreRestrictionTimerKey

// @f4 0x142aba010
namespace ns_init_MagicScriptRestrictionTimerKey {
extern char string_934;

struct KeyObject {
    void* vtable;
};

extern KeyObject MagicScriptRestrictionTimerKey;
extern char CombatBlackboardKey_AITimer_vftable;
extern __declspec(thread) int etMemContextS_2;

void CombatBlackboardMemberBase_ctor(KeyObject* object, const char* name);
void* BSTSingletonImplicit_CombatBlackboardManager_QInstance();
void CombatBlackboardManager_AddMember(void* manager, KeyObject* key);
void atexit_MagicScriptRestrictionTimerKey();
int atexit_atonexit(void (*callback)());

// Registers one static key object and returns the registrar's result.
int init_MagicScriptRestrictionTimerKey() {
    CombatBlackboardMemberBase_ctor(&MagicScriptRestrictionTimerKey, &string_934);
    MagicScriptRestrictionTimerKey.vtable = &CombatBlackboardKey_AITimer_vftable;
    int saved = etMemContextS_2;
    etMemContextS_2 = 0x71;
    void* manager = BSTSingletonImplicit_CombatBlackboardManager_QInstance();
    CombatBlackboardManager_AddMember(manager, &MagicScriptRestrictionTimerKey);
    etMemContextS_2 = saved;
    return atexit_atonexit(atexit_MagicScriptRestrictionTimerKey);
}
}   // namespace ns_init_MagicScriptRestrictionTimerKey

// @f4 0x142aba090
namespace ns_init_MagicStaggerRestrictionTimerKey {
extern char string_930;

struct KeyObject {
    void* vtable;
};

extern KeyObject MagicStaggerRestrictionTimerKey_2;
extern char CombatBlackboardKey_AITimer_vftable;
extern __declspec(thread) int etMemContextS_2;

void CombatBlackboardMemberBase_ctor(KeyObject* object, const char* name);
void* BSTSingletonImplicit_CombatBlackboardManager_QInstance();
void CombatBlackboardManager_AddMember(void* manager, KeyObject* key);
void atexit_MagicStaggerRestrictionTimerKey();
int atexit_atonexit(void (*callback)());

// Registers one static key object and returns the registrar's result.
int init_MagicStaggerRestrictionTimerKey() {
    CombatBlackboardMemberBase_ctor(&MagicStaggerRestrictionTimerKey_2, &string_930);
    MagicStaggerRestrictionTimerKey_2.vtable = &CombatBlackboardKey_AITimer_vftable;
    int saved = etMemContextS_2;
    etMemContextS_2 = 0x71;
    void* manager = BSTSingletonImplicit_CombatBlackboardManager_QInstance();
    CombatBlackboardManager_AddMember(manager, &MagicStaggerRestrictionTimerKey_2);
    etMemContextS_2 = saved;
    return atexit_atonexit(atexit_MagicStaggerRestrictionTimerKey);
}
}   // namespace ns_init_MagicStaggerRestrictionTimerKey

// @f4 0x142aba110
namespace ns_init_MagicSummonRestrictionTimerKey {
extern char string_929;

struct KeyObject {
    void* vtable;
};

extern KeyObject MagicSummonRestrictionTimerKey;
extern char CombatBlackboardKey_AITimer_vftable;
extern __declspec(thread) int etMemContextS_2;

void CombatBlackboardMemberBase_ctor(KeyObject* object, const char* name);
void* BSTSingletonImplicit_CombatBlackboardManager_QInstance();
void CombatBlackboardManager_AddMember(void* manager, KeyObject* key);
void atexit_MagicSummonRestrictionTimerKey();
int atexit_atonexit(void (*callback)());

// Registers one static key object and returns the registrar's result.
int init_MagicSummonRestrictionTimerKey() {
    CombatBlackboardMemberBase_ctor(&MagicSummonRestrictionTimerKey, &string_929);
    MagicSummonRestrictionTimerKey.vtable = &CombatBlackboardKey_AITimer_vftable;
    int saved = etMemContextS_2;
    etMemContextS_2 = 0x71;
    void* manager = BSTSingletonImplicit_CombatBlackboardManager_QInstance();
    CombatBlackboardManager_AddMember(manager, &MagicSummonRestrictionTimerKey);
    etMemContextS_2 = saved;
    return atexit_atonexit(atexit_MagicSummonRestrictionTimerKey);
}
}   // namespace ns_init_MagicSummonRestrictionTimerKey

// @f4 0x142aba190
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatMagicCaster {
extern float fHk2BSScaleSC_CombatMagicCaster;
extern float fBS2HkScaleSC_CombatMagicCaster;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_CombatMagicCaster()
{
    fBS2HkScaleSC_CombatMagicCaster = 1.0f / fHk2BSScaleSC_CombatMagicCaster;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatMagicCaster

// @f4 0x142aba1b0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatMagicCaster {
extern float DEG_15_CombatMagicCaster;
extern float fMaxAngleToConsiderForwardC_CombatMagicCaster;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatMagicCaster()
{
    fMaxAngleToConsiderForwardC_CombatMagicCaster = DEG_15_CombatMagicCaster;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatMagicCaster

// @f4 0x142aba1d0
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatMagicCaster {
extern float DEG_15_CombatMagicCaster;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatMagicCaster;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatMagicCaster()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatMagicCaster = DEG_15_CombatMagicCaster;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatMagicCaster

// @f4 0x142aba1f0
namespace ns_init_Movement_Constants_fSmallAngleS_CombatMagicCaster {
extern float DEG_1_CombatMagicCaster;
extern float fSmallAngleS_CombatMagicCaster;

void init_Movement_Constants_fSmallAngleS_CombatMagicCaster()
{
    fSmallAngleS_CombatMagicCaster = DEG_1_CombatMagicCaster;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatMagicCaster

// @f4 0x142aba210
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatMagicCaster {
extern float DEG_1_CombatMagicCaster;
extern float fSmallAngleSpeedS_CombatMagicCaster;

void init_Movement_Constants_fSmallAngleSpeedS_CombatMagicCaster()
{
    fSmallAngleSpeedS_CombatMagicCaster = DEG_1_CombatMagicCaster;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatMagicCaster

// @f4 0x142aba230
namespace ns_init_registerCombatMagicCasterArmor {
struct GlobalObject;
extern GlobalObject registerCombatMagicCasterArmor;
void AutoRegisterCombatMagicCaster_CombatMagicCasterArmor_ctor(GlobalObject* object);
void atexit_registerCombatMagicCasterArmor();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatMagicCasterArmor()
{
    AutoRegisterCombatMagicCaster_CombatMagicCasterArmor_ctor(&registerCombatMagicCasterArmor);
    return atexit_atonexit(atexit_registerCombatMagicCasterArmor);
}
}   // namespace ns_init_registerCombatMagicCasterArmor

// @f4 0x142aba250
namespace ns_init_registerCombatMagicCasterBoundItem {
struct GlobalObject;
extern GlobalObject registerCombatMagicCasterBoundItem;
void AutoRegisterCombatMagicCaster_CombatMagicCasterBoundItem_ctor(GlobalObject* object);
void atexit_registerCombatMagicCasterBoundItem();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatMagicCasterBoundItem()
{
    AutoRegisterCombatMagicCaster_CombatMagicCasterBoundItem_ctor(&registerCombatMagicCasterBoundItem);
    return atexit_atonexit(atexit_registerCombatMagicCasterBoundItem);
}
}   // namespace ns_init_registerCombatMagicCasterBoundItem

// @f4 0x142aba270
namespace ns_init_registerCombatMagicCasterChameleon {
struct GlobalObject;
extern GlobalObject registerCombatMagicCasterChameleon;
void AutoRegisterCombatMagicCaster_CombatMagicCasterChameleon_ctor(GlobalObject* object);
void atexit_registerCombatMagicCasterChameleon();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatMagicCasterChameleon()
{
    AutoRegisterCombatMagicCaster_CombatMagicCasterChameleon_ctor(&registerCombatMagicCasterChameleon);
    return atexit_atonexit(atexit_registerCombatMagicCasterChameleon);
}
}   // namespace ns_init_registerCombatMagicCasterChameleon

// @f4 0x142aba290
namespace ns_init_registerCombatMagicCasterCloak {
struct GlobalObject;
extern GlobalObject registerCombatMagicCasterCloak;
void AutoRegisterCombatMagicCaster_CombatMagicCasterCloak_ctor(GlobalObject* object);
void atexit_registerCombatMagicCasterCloak();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatMagicCasterCloak()
{
    AutoRegisterCombatMagicCaster_CombatMagicCasterCloak_ctor(&registerCombatMagicCasterCloak);
    return atexit_atonexit(atexit_registerCombatMagicCasterCloak);
}
}   // namespace ns_init_registerCombatMagicCasterCloak

// @f4 0x142aba2b0
namespace ns_init_registerCombatMagicCasterDisarm {
struct GlobalObject;
extern GlobalObject registerCombatMagicCasterDisarm;
void AutoRegisterCombatMagicCaster_CombatMagicCasterDisarm_ctor(GlobalObject* object);
void atexit_registerCombatMagicCasterDisarm();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatMagicCasterDisarm()
{
    AutoRegisterCombatMagicCaster_CombatMagicCasterDisarm_ctor(&registerCombatMagicCasterDisarm);
    return atexit_atonexit(atexit_registerCombatMagicCasterDisarm);
}
}   // namespace ns_init_registerCombatMagicCasterDisarm

// @f4 0x142aba2d0
namespace ns_init_registerCombatMagicCasterInvisibility {
struct GlobalObject;
extern GlobalObject registerCombatMagicCasterInvisibility;
void AutoRegisterCombatMagicCaster_CombatMagicCasterInvisibility_ctor(GlobalObject* object);
void atexit_registerCombatMagicCasterInvisibility();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatMagicCasterInvisibility()
{
    AutoRegisterCombatMagicCaster_CombatMagicCasterInvisibility_ctor(&registerCombatMagicCasterInvisibility);
    return atexit_atonexit(atexit_registerCombatMagicCasterInvisibility);
}
}   // namespace ns_init_registerCombatMagicCasterInvisibility

// @f4 0x142aba2f0
namespace ns_init_registerCombatMagicCasterLight {
struct GlobalObject;
extern GlobalObject registerCombatMagicCasterLight;
void AutoRegisterCombatMagicCaster_CombatMagicCasterLight_ctor(GlobalObject* object);
void atexit_registerCombatMagicCasterLight();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatMagicCasterLight()
{
    AutoRegisterCombatMagicCaster_CombatMagicCasterLight_ctor(&registerCombatMagicCasterLight);
    return atexit_atonexit(atexit_registerCombatMagicCasterLight);
}
}   // namespace ns_init_registerCombatMagicCasterLight

// @f4 0x142aba310
namespace ns_init_registerCombatMagicCasterOffensive {
struct GlobalObject;
extern GlobalObject registerCombatMagicCasterOffensive;
void AutoRegisterCombatMagicCaster_CombatMagicCasterOffensive_ctor(GlobalObject* object);
void atexit_registerCombatMagicCasterOffensive();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatMagicCasterOffensive()
{
    AutoRegisterCombatMagicCaster_CombatMagicCasterOffensive_ctor(&registerCombatMagicCasterOffensive);
    return atexit_atonexit(atexit_registerCombatMagicCasterOffensive);
}
}   // namespace ns_init_registerCombatMagicCasterOffensive

// @f4 0x142aba330
namespace ns_init_registerCombatMagicCasterParalyze {
struct GlobalObject;
extern GlobalObject registerCombatMagicCasterParalyze;
void AutoRegisterCombatMagicCaster_CombatMagicCasterParalyze_ctor(GlobalObject* object);
void atexit_registerCombatMagicCasterParalyze();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatMagicCasterParalyze()
{
    AutoRegisterCombatMagicCaster_CombatMagicCasterParalyze_ctor(&registerCombatMagicCasterParalyze);
    return atexit_atonexit(atexit_registerCombatMagicCasterParalyze);
}
}   // namespace ns_init_registerCombatMagicCasterParalyze

// @f4 0x142aba350
namespace ns_init_registerCombatMagicCasterReanimate {
struct GlobalObject;
extern GlobalObject registerCombatMagicCasterReanimate;
void AutoRegisterCombatMagicCaster_CombatMagicCasterReanimate_ctor(GlobalObject* object);
void atexit_registerCombatMagicCasterReanimate();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatMagicCasterReanimate()
{
    AutoRegisterCombatMagicCaster_CombatMagicCasterReanimate_ctor(&registerCombatMagicCasterReanimate);
    return atexit_atonexit(atexit_registerCombatMagicCasterReanimate);
}
}   // namespace ns_init_registerCombatMagicCasterReanimate

// @f4 0x142aba370
namespace ns_init_registerCombatMagicCasterRestore {
struct GlobalObject;
extern GlobalObject registerCombatMagicCasterRestore;
void AutoRegisterCombatMagicCaster_CombatMagicCasterRestore_ctor(GlobalObject* object);
void atexit_registerCombatMagicCasterRestore();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatMagicCasterRestore()
{
    AutoRegisterCombatMagicCaster_CombatMagicCasterRestore_ctor(&registerCombatMagicCasterRestore);
    return atexit_atonexit(atexit_registerCombatMagicCasterRestore);
}
}   // namespace ns_init_registerCombatMagicCasterRestore

// @f4 0x142aba390
namespace ns_init_registerCombatMagicCasterScript {
struct GlobalObject;
extern GlobalObject registerCombatMagicCasterScript;
void AutoRegisterCombatMagicCaster_CombatMagicCasterScript_ctor(GlobalObject* object);
void atexit_registerCombatMagicCasterScript();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatMagicCasterScript()
{
    AutoRegisterCombatMagicCaster_CombatMagicCasterScript_ctor(&registerCombatMagicCasterScript);
    return atexit_atonexit(atexit_registerCombatMagicCasterScript);
}
}   // namespace ns_init_registerCombatMagicCasterScript

// @f4 0x142aba3b0
namespace ns_init_registerCombatMagicCasterStagger {
struct GlobalObject;
extern GlobalObject registerCombatMagicCasterStagger;
void AutoRegisterCombatMagicCaster_CombatMagicCasterStagger_ctor(GlobalObject* object);
void atexit_registerCombatMagicCasterStagger();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatMagicCasterStagger()
{
    AutoRegisterCombatMagicCaster_CombatMagicCasterStagger_ctor(&registerCombatMagicCasterStagger);
    return atexit_atonexit(atexit_registerCombatMagicCasterStagger);
}
}   // namespace ns_init_registerCombatMagicCasterStagger

// @f4 0x142aba3d0
namespace ns_init_registerCombatMagicCasterSummon {
struct GlobalObject;
extern GlobalObject registerCombatMagicCasterSummon;
void AutoRegisterCombatMagicCaster_CombatMagicCasterSummon_ctor(GlobalObject* object);
void atexit_registerCombatMagicCasterSummon();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatMagicCasterSummon()
{
    AutoRegisterCombatMagicCaster_CombatMagicCasterSummon_ctor(&registerCombatMagicCasterSummon);
    return atexit_atonexit(atexit_registerCombatMagicCasterSummon);
}
}   // namespace ns_init_registerCombatMagicCasterSummon

// @f4 0x142aba3f0
namespace ns_init_registerCombatMagicCasterTargetEffect {
struct GlobalObject;
extern GlobalObject registerCombatMagicCasterTargetEffect;
void AutoRegisterCombatMagicCaster_CombatMagicCasterTargetEffect_ctor(GlobalObject* object);
void atexit_registerCombatMagicCasterTargetEffect();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatMagicCasterTargetEffect()
{
    AutoRegisterCombatMagicCaster_CombatMagicCasterTargetEffect_ctor(&registerCombatMagicCasterTargetEffect);
    return atexit_atonexit(atexit_registerCombatMagicCasterTargetEffect);
}
}   // namespace ns_init_registerCombatMagicCasterTargetEffect

// @f4 0x142aba410
namespace ns_init_registerCombatMagicCasterWard {
struct GlobalObject;
extern GlobalObject registerCombatMagicCasterWard;
void AutoRegisterCombatMagicCaster_CombatMagicCasterWard_ctor(GlobalObject* object);
void atexit_registerCombatMagicCasterWard();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatMagicCasterWard()
{
    AutoRegisterCombatMagicCaster_CombatMagicCasterWard_ctor(&registerCombatMagicCasterWard);
    return atexit_atonexit(atexit_registerCombatMagicCasterWard);
}
}   // namespace ns_init_registerCombatMagicCasterWard

// @f4 0x142aba430
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatMagicCaster {
extern float fBS2HkScaleSC_CombatMagicCaster;
extern float vBS2HkScaleSC_CombatMagicCaster;
extern float vBS2HkScaleSC_m128_f32_1_CombatMagicCaster;
extern float vBS2HkScaleSC_m128_f32_2_CombatMagicCaster;

void init_bhkConvert_vBS2HkScaleSC_CombatMagicCaster()
{
	vBS2HkScaleSC_CombatMagicCaster = fBS2HkScaleSC_CombatMagicCaster;
	vBS2HkScaleSC_m128_f32_1_CombatMagicCaster = fBS2HkScaleSC_CombatMagicCaster;
	vBS2HkScaleSC_m128_f32_2_CombatMagicCaster = fBS2HkScaleSC_CombatMagicCaster;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatMagicCaster

// @f4 0x142aba460
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatMagicCaster {
extern float fHk2BSScaleSC_CombatMagicCaster;
extern float vHk2BSScaleSC_CombatMagicCaster;
extern float vHk2BSScaleSC_m128_f32_1_CombatMagicCaster;
extern float vHk2BSScaleSC_m128_f32_2_CombatMagicCaster;

void init_bhkConvert_vHk2BSScaleSC_CombatMagicCaster()
{
	vHk2BSScaleSC_CombatMagicCaster = fHk2BSScaleSC_CombatMagicCaster;
	vHk2BSScaleSC_m128_f32_1_CombatMagicCaster = fHk2BSScaleSC_CombatMagicCaster;
	vHk2BSScaleSC_m128_f32_2_CombatMagicCaster = fHk2BSScaleSC_CombatMagicCaster;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatMagicCaster

// @f4 0x142bea6d0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatMagicCaster {
// A reference-counted object whose low 10 count bits hold the references.
struct HandleRefObject142be {
    virtual void Unused0();
    virtual void DeleteThis();
    long refCount;
};

struct HandleEntry142be {
    HandleRefObject142be* object;
    uint64_t handleBits;
};

extern HandleEntry142be BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// src: reasoned name (exit-time destructor releasing every object of a 0x200000-entry handle array)
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatMagicCaster()
{
    int i = 0x1fffff;
    HandleEntry142be* entry = &BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];
    for (; i >= 0; --i) {
        --entry;
        HandleRefObject142be* object = entry->object;
        if (object && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
            object->DeleteThis();
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatMagicCaster

// @f4 0x142bea730
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatMagicCaster {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatMagicCaster()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatMagicCaster

// @f4 0x142bea740
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatMagicCaster_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatMagicCaster_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatMagicCaster_2

// @f4 0x142bea750
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatMagicCaster_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatMagicCaster_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatMagicCaster_3

// @f4 0x142bea760
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatMagicCaster_4 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatMagicCaster_4()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatMagicCaster_4

// @f4 0x142bea770
namespace ns_atexit_BSAttachTechniques_AttachTechniqueM_CombatMagicCaster {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AttachTechniqueM_at_8_CombatMagicCaster;
void BSTScatterTableBase_dtor_BGSAttachTechniques_2(void *object);

void atexit_BSAttachTechniques_AttachTechniqueM_CombatMagicCaster() { BSTScatterTableBase_dtor_BGSAttachTechniques_2(&AttachTechniqueM_at_8_CombatMagicCaster); }
}   // namespace ns_atexit_BSAttachTechniques_AttachTechniqueM_CombatMagicCaster

// @f4 0x142bea780
namespace ns_atexit_MagicDisarmRestrictionTimerKey {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MagicDisarmRestrictionTimerKey;
void CombatBlackboardMemberBase_dtor(void *object);

void atexit_MagicDisarmRestrictionTimerKey() { CombatBlackboardMemberBase_dtor(&MagicDisarmRestrictionTimerKey); }
}   // namespace ns_atexit_MagicDisarmRestrictionTimerKey

// @f4 0x142bea790
namespace ns_atexit_MagicParalyzeRestrictionTimerKey {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MagicParalyzeRestrictionTimerKey;
void CombatBlackboardMemberBase_dtor(void *object);

void atexit_MagicParalyzeRestrictionTimerKey() { CombatBlackboardMemberBase_dtor(&MagicParalyzeRestrictionTimerKey); }
}   // namespace ns_atexit_MagicParalyzeRestrictionTimerKey

// @f4 0x142bea7a0
namespace ns_atexit_MagicReanimateRestrictionTimerKey {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MagicReanimateRestrictionTimerKey;
void CombatBlackboardMemberBase_dtor(void *object);

void atexit_MagicReanimateRestrictionTimerKey() { CombatBlackboardMemberBase_dtor(&MagicReanimateRestrictionTimerKey); }
}   // namespace ns_atexit_MagicReanimateRestrictionTimerKey

// @f4 0x142bea7b0
namespace ns_atexit_MagicRestoreRestrictionTimerKey {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MagicRestoreRestrictionTimerKey;
void CombatBlackboardMemberBase_dtor(void *object);

void atexit_MagicRestoreRestrictionTimerKey() { CombatBlackboardMemberBase_dtor(&MagicRestoreRestrictionTimerKey); }
}   // namespace ns_atexit_MagicRestoreRestrictionTimerKey

// @f4 0x142bea7c0
namespace ns_atexit_MagicScriptRestrictionTimerKey {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MagicScriptRestrictionTimerKey;
void CombatBlackboardMemberBase_dtor(void *object);

void atexit_MagicScriptRestrictionTimerKey() { CombatBlackboardMemberBase_dtor(&MagicScriptRestrictionTimerKey); }
}   // namespace ns_atexit_MagicScriptRestrictionTimerKey

// @f4 0x142bea7d0
namespace ns_atexit_MagicStaggerRestrictionTimerKey {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MagicStaggerRestrictionTimerKey_2;
void CombatBlackboardMemberBase_dtor(void *object);

void atexit_MagicStaggerRestrictionTimerKey() { CombatBlackboardMemberBase_dtor(&MagicStaggerRestrictionTimerKey_2); }
}   // namespace ns_atexit_MagicStaggerRestrictionTimerKey

// @f4 0x142bea7e0
namespace ns_atexit_MagicSummonRestrictionTimerKey {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MagicSummonRestrictionTimerKey;
void CombatBlackboardMemberBase_dtor(void *object);

void atexit_MagicSummonRestrictionTimerKey() { CombatBlackboardMemberBase_dtor(&MagicSummonRestrictionTimerKey); }
}   // namespace ns_atexit_MagicSummonRestrictionTimerKey

// @f4 0x142bea7f0
namespace ns_atexit_registerCombatMagicCasterArmor {
class CombatObjectBase;

// Creates objects of one kind for a factory.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// Objects that register combat path and creator types while the program starts.
struct CreatorRegistrations
{
    IBSTCreator<CombatObjectBase> creator0;
    IBSTCreator<CombatObjectBase> creator1;
    IBSTCreator<CombatObjectBase> creator2;
    IBSTCreator<CombatObjectBase> creator3;
    IBSTCreator<CombatObjectBase> creator4;
};
extern CreatorRegistrations registerCombatMagicCasterArmor;

// Exit-time destructor of the registrations: the last one is destroyed first.
void atexit_registerCombatMagicCasterArmor()
{
    registerCombatMagicCasterArmor.~CreatorRegistrations();
}
}   // namespace ns_atexit_registerCombatMagicCasterArmor

// @f4 0x142bea820
namespace ns_atexit_registerCombatMagicCasterBoundItem {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char IBSTCreator_CombatObjectBase_vftable[];
extern void* registerCombatMagicCasterBoundItem;
extern void* registerCombatMagicCasterBoundItem_at_8;
extern void* registerCombatMagicCasterBoundItem_at_10;
extern void* registerCombatMagicCasterBoundItem_at_18;
extern void* registerCombatMagicCasterBoundItem_at_20;

void* atexit_registerCombatMagicCasterBoundItem()
{
    registerCombatMagicCasterBoundItem_at_20 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterBoundItem_at_18 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterBoundItem_at_10 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterBoundItem_at_8 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterBoundItem = IBSTCreator_CombatObjectBase_vftable;
    return IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatMagicCasterBoundItem

// @f4 0x142bea850
namespace ns_atexit_registerCombatMagicCasterChameleon {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char IBSTCreator_CombatObjectBase_vftable[];
extern void* registerCombatMagicCasterChameleon;
extern void* registerCombatMagicCasterChameleon_at_8;
extern void* registerCombatMagicCasterChameleon_at_10;
extern void* registerCombatMagicCasterChameleon_at_18;
extern void* registerCombatMagicCasterChameleon_at_20;

void* atexit_registerCombatMagicCasterChameleon()
{
    registerCombatMagicCasterChameleon_at_20 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterChameleon_at_18 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterChameleon_at_10 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterChameleon_at_8 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterChameleon = IBSTCreator_CombatObjectBase_vftable;
    return IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatMagicCasterChameleon

// @f4 0x142bea880
namespace ns_atexit_registerCombatMagicCasterCloak {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char IBSTCreator_CombatObjectBase_vftable[];
extern void* registerCombatMagicCasterCloak;
extern void* registerCombatMagicCasterCloak_at_8;
extern void* registerCombatMagicCasterCloak_at_10;
extern void* registerCombatMagicCasterCloak_at_18;
extern void* registerCombatMagicCasterCloak_at_20;

void* atexit_registerCombatMagicCasterCloak()
{
    registerCombatMagicCasterCloak_at_20 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterCloak_at_18 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterCloak_at_10 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterCloak_at_8 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterCloak = IBSTCreator_CombatObjectBase_vftable;
    return IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatMagicCasterCloak

// @f4 0x142bea8b0
namespace ns_atexit_registerCombatMagicCasterDisarm {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char IBSTCreator_CombatObjectBase_vftable[];
extern void* registerCombatMagicCasterDisarm;
extern void* registerCombatMagicCasterDisarm_at_8;
extern void* registerCombatMagicCasterDisarm_at_10;
extern void* registerCombatMagicCasterDisarm_at_18;
extern void* registerCombatMagicCasterDisarm_at_20;

void* atexit_registerCombatMagicCasterDisarm()
{
    registerCombatMagicCasterDisarm_at_20 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterDisarm_at_18 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterDisarm_at_10 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterDisarm_at_8 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterDisarm = IBSTCreator_CombatObjectBase_vftable;
    return IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatMagicCasterDisarm

// @f4 0x142bea8e0
namespace ns_atexit_registerCombatMagicCasterInvisibility {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char IBSTCreator_CombatObjectBase_vftable[];
extern void* registerCombatMagicCasterInvisibility;
extern void* registerCombatMagicCasterInvisibility_at_8;
extern void* registerCombatMagicCasterInvisibility_at_10;
extern void* registerCombatMagicCasterInvisibility_at_18;
extern void* registerCombatMagicCasterInvisibility_at_20;

void* atexit_registerCombatMagicCasterInvisibility()
{
    registerCombatMagicCasterInvisibility_at_20 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterInvisibility_at_18 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterInvisibility_at_10 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterInvisibility_at_8 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterInvisibility = IBSTCreator_CombatObjectBase_vftable;
    return IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatMagicCasterInvisibility

// @f4 0x142bea910
namespace ns_atexit_registerCombatMagicCasterLight {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char IBSTCreator_CombatObjectBase_vftable[];
extern void* registerCombatMagicCasterLight;
extern void* registerCombatMagicCasterLight_at_8;
extern void* registerCombatMagicCasterLight_at_10;
extern void* registerCombatMagicCasterLight_at_18;
extern void* registerCombatMagicCasterLight_at_20;

void* atexit_registerCombatMagicCasterLight()
{
    registerCombatMagicCasterLight_at_20 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterLight_at_18 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterLight_at_10 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterLight_at_8 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterLight = IBSTCreator_CombatObjectBase_vftable;
    return IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatMagicCasterLight

// @f4 0x142bea940
namespace ns_atexit_registerCombatMagicCasterOffensive {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char IBSTCreator_CombatObjectBase_vftable[];
extern void* registerCombatMagicCasterOffensive;
extern void* registerCombatMagicCasterOffensive_at_8;
extern void* registerCombatMagicCasterOffensive_at_10;
extern void* registerCombatMagicCasterOffensive_at_18;
extern void* registerCombatMagicCasterOffensive_at_20;

void* atexit_registerCombatMagicCasterOffensive()
{
    registerCombatMagicCasterOffensive_at_20 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterOffensive_at_18 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterOffensive_at_10 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterOffensive_at_8 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterOffensive = IBSTCreator_CombatObjectBase_vftable;
    return IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatMagicCasterOffensive

// @f4 0x142bea970
namespace ns_atexit_registerCombatMagicCasterParalyze {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char IBSTCreator_CombatObjectBase_vftable[];
extern void* registerCombatMagicCasterParalyze;
extern void* registerCombatMagicCasterParalyze_at_8;
extern void* registerCombatMagicCasterParalyze_at_10;
extern void* registerCombatMagicCasterParalyze_at_18;
extern void* registerCombatMagicCasterParalyze_at_20;

void* atexit_registerCombatMagicCasterParalyze()
{
    registerCombatMagicCasterParalyze_at_20 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterParalyze_at_18 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterParalyze_at_10 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterParalyze_at_8 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterParalyze = IBSTCreator_CombatObjectBase_vftable;
    return IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatMagicCasterParalyze

// @f4 0x142bea9a0
namespace ns_atexit_registerCombatMagicCasterReanimate {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char IBSTCreator_CombatObjectBase_vftable[];
extern void* registerCombatMagicCasterReanimate;
extern void* registerCombatMagicCasterReanimate_at_8;
extern void* registerCombatMagicCasterReanimate_at_10;
extern void* registerCombatMagicCasterReanimate_at_18;
extern void* registerCombatMagicCasterReanimate_at_20;

void* atexit_registerCombatMagicCasterReanimate()
{
    registerCombatMagicCasterReanimate_at_20 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterReanimate_at_18 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterReanimate_at_10 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterReanimate_at_8 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterReanimate = IBSTCreator_CombatObjectBase_vftable;
    return IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatMagicCasterReanimate

// @f4 0x142bea9d0
namespace ns_atexit_registerCombatMagicCasterRestore {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char IBSTCreator_CombatObjectBase_vftable[];
extern void* registerCombatMagicCasterRestore;
extern void* registerCombatMagicCasterRestore_at_8;
extern void* registerCombatMagicCasterRestore_at_10;
extern void* registerCombatMagicCasterRestore_at_18;
extern void* registerCombatMagicCasterRestore_at_20;

void* atexit_registerCombatMagicCasterRestore()
{
    registerCombatMagicCasterRestore_at_20 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterRestore_at_18 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterRestore_at_10 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterRestore_at_8 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterRestore = IBSTCreator_CombatObjectBase_vftable;
    return IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatMagicCasterRestore

// @f4 0x142beaa00
namespace ns_atexit_registerCombatMagicCasterScript {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char IBSTCreator_CombatObjectBase_vftable[];
extern void* registerCombatMagicCasterScript;
extern void* registerCombatMagicCasterScript_at_8;
extern void* registerCombatMagicCasterScript_at_10;
extern void* registerCombatMagicCasterScript_at_18;
extern void* registerCombatMagicCasterScript_at_20;

void* atexit_registerCombatMagicCasterScript()
{
    registerCombatMagicCasterScript_at_20 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterScript_at_18 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterScript_at_10 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterScript_at_8 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterScript = IBSTCreator_CombatObjectBase_vftable;
    return IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatMagicCasterScript

// @f4 0x142beaa30
namespace ns_atexit_registerCombatMagicCasterStagger {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char IBSTCreator_CombatObjectBase_vftable[];
extern void* registerCombatMagicCasterStagger;
extern void* registerCombatMagicCasterStagger_at_8;
extern void* registerCombatMagicCasterStagger_at_10;
extern void* registerCombatMagicCasterStagger_at_18;
extern void* registerCombatMagicCasterStagger_at_20;

void* atexit_registerCombatMagicCasterStagger()
{
    registerCombatMagicCasterStagger_at_20 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterStagger_at_18 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterStagger_at_10 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterStagger_at_8 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterStagger = IBSTCreator_CombatObjectBase_vftable;
    return IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatMagicCasterStagger

// @f4 0x142beaa60
namespace ns_atexit_registerCombatMagicCasterSummon {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char IBSTCreator_CombatObjectBase_vftable[];
extern void* registerCombatMagicCasterSummon;
extern void* registerCombatMagicCasterSummon_at_8;
extern void* registerCombatMagicCasterSummon_at_10;
extern void* registerCombatMagicCasterSummon_at_18;
extern void* registerCombatMagicCasterSummon_at_20;

void* atexit_registerCombatMagicCasterSummon()
{
    registerCombatMagicCasterSummon_at_20 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterSummon_at_18 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterSummon_at_10 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterSummon_at_8 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterSummon = IBSTCreator_CombatObjectBase_vftable;
    return IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatMagicCasterSummon

// @f4 0x142beaa90
namespace ns_atexit_registerCombatMagicCasterTargetEffect {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char IBSTCreator_CombatObjectBase_vftable[];
extern void* registerCombatMagicCasterTargetEffect;
extern void* registerCombatMagicCasterTargetEffect_at_8;
extern void* registerCombatMagicCasterTargetEffect_at_10;
extern void* registerCombatMagicCasterTargetEffect_at_18;
extern void* registerCombatMagicCasterTargetEffect_at_20;

void* atexit_registerCombatMagicCasterTargetEffect()
{
    registerCombatMagicCasterTargetEffect_at_20 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterTargetEffect_at_18 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterTargetEffect_at_10 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterTargetEffect_at_8 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterTargetEffect = IBSTCreator_CombatObjectBase_vftable;
    return IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatMagicCasterTargetEffect

// @f4 0x142beaac0
namespace ns_atexit_registerCombatMagicCasterWard {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char IBSTCreator_CombatObjectBase_vftable[];
extern void* registerCombatMagicCasterWard;
extern void* registerCombatMagicCasterWard_at_8;
extern void* registerCombatMagicCasterWard_at_10;
extern void* registerCombatMagicCasterWard_at_18;
extern void* registerCombatMagicCasterWard_at_20;

void* atexit_registerCombatMagicCasterWard()
{
    registerCombatMagicCasterWard_at_20 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterWard_at_18 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterWard_at_10 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterWard_at_8 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterWard = IBSTCreator_CombatObjectBase_vftable;
    return IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatMagicCasterWard
