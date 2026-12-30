// Functions of Havok/physics/physics/collide/narrowphase/detector/convexcomposite/hknpConvexCompositeCollisionCache in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "havok_base.h"

// @f4 0x1418ea9b0
namespace ns_hknpConvexCompositeCollisionCache_construct {
struct hknpBodyQualityLibrary {
    int32_t unk00;
    uint32_t unk04;
    uint32_t m_memSizeAndRefCount;
    uint32_t unk0c;
};

struct EntryFields {
    uint32_t unk00;
    uint32_t unk04;
    uint64_t unk08;
    uint32_t unk10;
    uint8_t unk14;
    uint8_t unk15[0xb];
    uint64_t unk20;
    uint32_t unk28;
    uint32_t unk2c;
    uint8_t unk30[0x20];
};

struct EntryWords {
    uint8_t unk00[0xe];
    uint16_t unk0e;
    uint8_t unk10[0x42];
};

struct EntryBlocks {
    __m128 block0;
    __m128 block1;
    __m128 block2;
    __m128 block3;
    __m128 block4;
};

union Entry {
    EntryBlocks blocks;
    EntryFields fields;
    EntryWords words;
};

struct hknpBody {
    uint8_t unk000[0x60];
    uint32_t m_id;
    uint8_t unk64[0xe];
    uint8_t m_qualityId;
};

struct hknpCollisionCacheWriter {
    uint64_t m_blockStream;
    uint8_t* m_currentBlock;
    int32_t m_currentByteLocation;
    uint32_t m_currentBlockNumElems;
};

struct hknpWorld {
    uint8_t unk000[0x5d8];
    hknpBodyQualityLibrary* m_qualityLibrary;
    uint8_t unk5e0[0xb0];
    uint8_t unk690[1];
};

extern __m128 g_vectorfConstants_2_m128_f32_0;

void* hkBlockStreamBase_Writer_allocateAndAccessNewBlock(hknpCollisionCacheWriter* manager);
void hknpQueryAabbNmpUtil_clearNmp(void* data);
void hknpThreadSafetyCheck_acquireReadAccess(void* subObject);
void hknpThreadSafetyCheck_releaseReadAccess(void* subObject);

void hknpConvexCompositeCollisionCache_construct(hknpWorld* owner, hknpBody* first, hknpBody* second, hknpCollisionCacheWriter* manager)
{
    int32_t offset = manager->m_currentByteLocation;
    Entry* entry;
    if (offset + 0x50 <= 0xfe0)
        entry = (Entry*)(manager->m_currentBlock + 0x20 + offset);
    else
        entry = (Entry*)hkBlockStreamBase_Writer_allocateAndAccessNewBlock(manager);

    __m128 value = g_vectorfConstants_2_m128_f32_0;
    entry->blocks.block0 = value;
    (&entry->blocks.block1)[0] = value;
    entry->blocks.block2 = value;
    (&entry->blocks.block3)[0] = value;
    entry->blocks.block4 = value;

    entry->fields.unk08 = 0x503;
    entry->fields.unk20 = 0;
    entry->fields.unk2c = 0;
    hknpQueryAabbNmpUtil_clearNmp(entry->fields.unk30);

    uint32_t firstValue = first->m_id;
    entry->fields.unk14 = 0;
    entry->fields.unk00 = firstValue;
    uint32_t secondValue = second->m_id;
    entry->fields.unk10 = 0;
    entry->fields.unk04 = secondValue;

    hknpThreadSafetyCheck_acquireReadAccess(owner->unk690);
    hknpBodyQualityLibrary* table = owner->m_qualityLibrary;
    hknpThreadSafetyCheck_releaseReadAccess(owner->unk690);

    uint64_t firstIndex = (uint64_t)first->m_qualityId + 2;
    uint64_t secondIndex = (uint64_t)second->m_qualityId + 2;
    uint32_t combined;
    int32_t* w1 = (int32_t*)&table[firstIndex];
    int32_t* w2 = (int32_t*)&table[secondIndex];
    if (w1[0] >= w2[0])
        combined = (uint32_t)w2[1] & (uint32_t)w1[2];
    else
        combined = (uint32_t)w2[2] & (uint32_t)w1[1];

    manager->m_currentByteLocation += 0x50;
    ++manager->m_currentBlockNumElems;
    entry->words.unk0e = (uint16_t)combined;
}
}   // namespace ns_hknpConvexCompositeCollisionCache_construct

// @f4 0x1418eaac0
namespace ns_hknpConvexCompositeCollisionCache_init {
class hkAabb;
struct hknpConvexCompositeCollisionCache;

class hknpQueryAabbNmpUtil {
    friend void hknpConvexCompositeCollisionCache_init(hknpConvexCompositeCollisionCache* object);
protected:
    static void clearNmp(hkAabb* aabb);
};

struct hknpConvexCompositeCollisionCache {
    uint8_t pad0[0x8];
    uint64_t m08;
    uint32_t m_numHits;
    uint8_t m_nmpTimeToLive;
    uint8_t pad15[0xB];
    uint64_t m_childCacheRange_m_startBlock;
    uint8_t pad28[0x4];
    uint32_t m_childCacheRange_m_numElements;
    uint8_t aabb[0x20];
};

void hknpConvexCompositeCollisionCache_init(hknpConvexCompositeCollisionCache* object) {
    uint64_t* typePtr = &object->m08;
    *typePtr = 0x503;
    uint64_t zero;
    memset(&zero, 0, sizeof(zero));
    object->m_childCacheRange_m_startBlock = zero;
    object->m_childCacheRange_m_numElements = (uint32_t)zero;
    hknpQueryAabbNmpUtil::clearNmp((hkAabb*)object->aabb);
    object->m_nmpTimeToLive = (uint8_t)zero;
    object->m_numHits = (uint32_t)zero;
}
}   // namespace ns_hknpConvexCompositeCollisionCache_init

// @f4 0x1418eab00
namespace ns_hknpCompositeCollisionCache_resetNmpState {
struct hknpCompositeCollisionCache;

struct hknpCompositeCollisionCache
{
    uint8_t pad0[0x10];
    int m_numHits; // +0x10
    unsigned char m_nmpTimeToLive; // +0x14
    uint8_t pad15[0x1b];
    unsigned char m30; // +0x30
};

void hknpQueryAabbNmpUtil_clearNmp(void*);

void hknpCompositeCollisionCache_resetNmpState(hknpCompositeCollisionCache* apArg1)
{
    hknpQueryAabbNmpUtil_clearNmp(&apArg1->m30);
    apArg1->m_nmpTimeToLive = 0;
    apArg1->m_numHits = 0;
}
}   // namespace ns_hknpCompositeCollisionCache_resetNmpState
