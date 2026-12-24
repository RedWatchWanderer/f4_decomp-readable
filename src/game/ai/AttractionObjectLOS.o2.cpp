// Functions of game/ai/AttractionObjectLOS in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <stdint.h>

// @f4 0x140837030
namespace ns_BSTHashMapBase_Remove_AttractionObjectLOS {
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
void BSTScatterTableKernel_ConditionalRemoveAt_AttractionObjectLOS(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_AttractionObjectLOS(UnkOwner* owner, uint64_t* key)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_AttractionObjectLOS(table, table->unk20, hash, key, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_AttractionObjectLOS

// @f4 0x140837080
namespace ns_BSTScatterTableKernel_Remove_AttractionObjectLOS {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool BSTScatterTableKernel_ConditionalRemoveAt_AttractionObjectLOS(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove_AttractionObjectLOS(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return BSTScatterTableKernel_ConditionalRemoveAt_AttractionObjectLOS(table, entries, count, key, &removed);
}
}   // namespace ns_BSTScatterTableKernel_Remove_AttractionObjectLOS

// @f4 0x1408370a0
namespace ns_BSTScatterTableBase_RemoveImpl_AttractionObjectLOS {
struct HashMap
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_AttractionObjectLOS(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_AttractionObjectLOS(HashMap* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_AttractionObjectLOS(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_AttractionObjectLOS

// @f4 0x1408370f0
namespace ns_BSTArray_RemoveLast_AttractionObjectLOS {
class Ref {
public:
    virtual void Unk00();
    virtual void DeleteThis();  // slot 1
    volatile long refCount;     // 08
};
struct Stack {
    Ref** items;  // 00
    char pad08[8];
    uint32_t count;         // 10
};

// Pops the top reference, releasing it.
void BSTArray_RemoveLast_AttractionObjectLOS(Stack* stack)
{
    Ref* top = stack->items[stack->count - 1];
    if (top && _InterlockedDecrement(&top->refCount) == 0) {
        top->DeleteThis();
    }
    --stack->count;
}
}   // namespace ns_BSTArray_RemoveLast_AttractionObjectLOS

// @f4 0x140837130
namespace ns_BSTScatterTableKernel_SetAt_AttractionObjectLOS_2 {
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
    bool BSTScatterTableKernel_SetAt_AttractionObjectLOS_2(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry_AttractionObjectLOS(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_AttractionObjectLOS_2(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = BSTScatterTableKernel_GetNewEntry_AttractionObjectLOS(this, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_AttractionObjectLOS_2

// @f4 0x140837280
namespace ns_BSTScatterTableBase_SetAtImpl_u_int64_NiPointer_AttractionObjectLOSUtils_CacheEntry {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_AttractionObjectLOS(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_AttractionObjectLOS(HashMap* map);

void BSTScatterTableBase_SetAtImpl_u_int64_NiPointer_AttractionObjectLOSUtils_CacheEntry(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_AttractionObjectLOS(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_AttractionObjectLOS(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_u_int64_NiPointer_AttractionObjectLOSUtils_CacheEntry

// @f4 0x140837310
#pragma push_macro("hkSse_floatTwo")
namespace ns_bhkPickData_SetStartEnd_hkVector4f_hkVector4f {
// hkMath::hkSse_floatTwo is the game's (2, 2, 2, 2) reciprocal constant; here it
// is bound under its address in the executable.
#define hkSse_floatTwo hkMath_hkSse_floatTwo

class hknpCollisionFilter;

struct hkcdRay
{
	hkVector4f m_origin;
	hkVector4f m_direction;
	hkVector4f m_invDirection;
}; // src: PDB 1.10.155

class hknpRayCastQuery
{
public:
	hknpCollisionFilter* m_filter;
	unsigned int m_materialId;
	unsigned int m_collisionFilterInfo;
	unsigned __int64 m_userData;
	unsigned char m_levelOfDetail;
	unsigned char m_headerPad[7];
	hkcdRay m_ray;
}; // src: PDB 1.10.155

class bhkPickData
{
public:
	hknpRayCastQuery npCastQuery;

	void SetStartEnd(const hkVector4f& arStart, const hkVector4f& arEnd);
}; // src: PDB 1.10.155

// Sets the pick ray's origin and direction and the per-component reciprocal of
// the direction; the low 24 bits of the reciprocal's w lane carry the sign mask
// of the direction's components.
// src: PC_PDB_2019 0x140837310
void bhkPickData::SetStartEnd(const hkVector4f& arStart, const hkVector4f& arEnd)
{
	hkVector4f dir;
	dir.setSub(arEnd, arStart);
	dir.setComponent<3>(hkSimdFloat32::getConstant<HK_QUADREAL_1>()); // the (1, 1, 1, 1) constant
	dir.zeroIfTrue(dir.equalZero());

	hkVector4f invDir;
	invDir.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(dir);

	const int signBits = dir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>();
	invDir.setInt24W(signBits);

	npCastQuery.m_ray.m_direction = dir;
	npCastQuery.m_ray.m_invDirection = invDir;
	npCastQuery.m_ray.m_origin = arStart;
}
}   // namespace ns_bhkPickData_SetStartEnd_hkVector4f_hkVector4f
#pragma pop_macro("hkSse_floatTwo")
