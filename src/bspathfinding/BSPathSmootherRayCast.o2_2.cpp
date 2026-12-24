// Functions of bspathfinding/BSPathSmootherRayCast in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x14252e0a0
namespace ns_BSTScatterTableBase_SetAtImpl_BSNavmeshTriangle_u_int {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSPathSmootherRayCast(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BSPathSmootherRayCast(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSNavmeshTriangle_u_int(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSPathSmootherRayCast(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_BSPathSmootherRayCast(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSNavmeshTriangle_u_int
