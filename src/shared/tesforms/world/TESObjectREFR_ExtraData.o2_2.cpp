// Functions of shared/tesforms/world/TESObjectREFR_ExtraData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "hkPlanarPrelude.h"
#include <new>

// @f4 0x1404870c0
namespace ns_BSTScatterTableBase_SetAtImpl_u_int_bool_TESObjectREFR_ExtraData {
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
bool BSTScatterTableKernel_SetAt_TESObjectREFR_ExtraData(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_TESObjectREFR_ExtraData(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_u_int_bool_TESObjectREFR_ExtraData(HashMap* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_TESObjectREFR_ExtraData(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_TESObjectREFR_ExtraData(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_u_int_bool_TESObjectREFR_ExtraData

// @f4 0x140487150
namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectREFR_bool_TESObjectREFR_ExtraData {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESObjectREFR_ExtraData_2(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_TESObjectREFR_ExtraData_2(HashMap* map);

void BSTScatterTableBase_SetAtImpl_TESObjectREFR_bool_TESObjectREFR_ExtraData(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESObjectREFR_ExtraData_2(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_TESObjectREFR_ExtraData_2(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectREFR_bool_TESObjectREFR_ExtraData
