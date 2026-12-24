// Functions of Havok/physics/physics/collide/narrowphase/detector/trigger/hknpTriggerCollisionCache in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkAabb16.h"
#include "hknpSolverInfo.h"
#include "havok_base.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <type_traits>

// @f4 0x1418eba90
namespace ns_hknpTriggerCollisionCache_construct {
// Append a trigger pair to the collision cache being built for this step. The writer keeps the
// in-progress block and the byte offset within it, so the pair is written straight into the block
// when the block still has room for a full entry, and a fresh block is taken from the stream
// otherwise. The entry records the two body ids together with the flags that mark the pair as a
// trigger contact, and the writer's offset and item count are advanced by one entry.
// src: PC_PDB_2019 0x1418eba90

class hknpWorld;
class hknpShape;

class hkTransformf {
public:
    __m128 m_packed[4];
};

class hknpCollisionFlags {
public:
    unsigned int m_packed;
};

class hkAabb16 {
public:
    __m128 m_packed;
};

class hknpBody {
public:
    hkTransformf m_transform;
    hknpCollisionFlags m_flags;
    unsigned int m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    int m_id;
};

class hkBlockStreamBase {
public:
    class Writer {
    public:
        void* m_pAllocator;
        void* m_pBlock;
        int m_iOffset;
        int m_numItems;
        void* unk18;
        void* unk20;

    protected:
        void* allocateAndAccessNewBlock();

    public:
        friend class hknpTriggerCollisionCache;
    };
};

template<class T>
class hkBlockStream {
public:
    class Writer : public hkBlockStreamBase::Writer {
    };
};

class hknpCollisionCache {
public:
    unsigned int m_bodyIdA;
    unsigned int m_bodyIdB;
    unsigned __int64 m_flags;
};

class hknpCollisionCacheWriter : public hkBlockStream<hknpCollisionCache>::Writer {
};

class hknpTriggerCollisionCache : public hknpCollisionCache {
public:
    static void construct(const hknpWorld& arWorld, const hknpBody& arBodyA, const hknpBody& arBodyB, hknpCollisionCacheWriter* pCacheWriter);
};

void hknpTriggerCollisionCache::construct(const hknpWorld& arWorld, const hknpBody& arBodyA, const hknpBody& arBodyB, hknpCollisionCacheWriter* pCacheWriter) {
    hknpCollisionCache* pItem;

    if (pCacheWriter->m_iOffset + 0x10 <= 0xfe0) {
        pItem = (hknpCollisionCache*)((char*)pCacheWriter->m_pBlock + 0x20 + pCacheWriter->m_iOffset);
    } else {
        pItem = (hknpCollisionCache*)pCacheWriter->allocateAndAccessNewBlock();
    }

    pItem->m_bodyIdA = arBodyA.m_id;
    pItem->m_flags = 0x100;
    const unsigned int iIdB = arBodyB.m_id;

    pCacheWriter->m_iOffset += 0x10;
    pCacheWriter->m_numItems++;
    pItem->m_bodyIdB = iIdB;
}
}   // namespace ns_hknpTriggerCollisionCache_construct
