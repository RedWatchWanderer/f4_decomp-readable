// Functions of bsanimation/AnimationClipDataSingleton in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSTEventSource.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <type_traits>

// @f4 0x14161b080
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_BSFixedString_AnimationClipDataSingleton {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_AnimationClipDataSingleton_6(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_AnimationClipDataSingleton_6(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSFixedString_BSFixedString_AnimationClipDataSingleton(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_AnimationClipDataSingleton_6(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_AnimationClipDataSingleton_6(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_BSFixedString_AnimationClipDataSingleton

// @f4 0x14161b3b0
namespace ns_BSTArray_BSTTuple_float_BSFixedString_BSScrapArrayAllocator_Swap {
// BSTArray_BSTTuple_float_BSFixedString_BSScrapArrayAllocator_Swap: swaps two 16-byte entries of the array through a temporary buffer.

struct Entry16
{
    unsigned char data[0x10];
};

void BSTArrayInternal_SwapElements(void* a_first, void* a_second, void* a_scratch, unsigned int a_size);

struct Entry16List
{
    void BSTArray_BSTTuple_float_BSFixedString_BSScrapArrayAllocator_Swap(unsigned int a_first, unsigned int a_second);

    void* unk00;
    Entry16* entries;
};

void Entry16List::BSTArray_BSTTuple_float_BSFixedString_BSScrapArrayAllocator_Swap(unsigned int a_first, unsigned int a_second)
{
    Entry16 scratch;
    BSTArrayInternal_SwapElements(&entries[a_first], &entries[a_second], &scratch, sizeof(Entry16));
}
}   // namespace ns_BSTArray_BSTTuple_float_BSFixedString_BSScrapArrayAllocator_Swap

// @f4 0x14161b4c0
namespace ns_BSTArrayInternal_SwapItems_BSTTuple_float_BSFixedString_16_Swap {
void BSTArrayInternal_SwapElements(void* apA, void* apB, void* apBuffer, unsigned int auiSize);

void BSTArrayInternal_SwapItems_BSTTuple_float_BSFixedString_16_Swap(void* apA, void* apB)
{
	char acBuffer[16];
	BSTArrayInternal_SwapElements(apA, apB, acBuffer, 16);
}
}   // namespace ns_BSTArrayInternal_SwapItems_BSTTuple_float_BSFixedString_16_Swap
