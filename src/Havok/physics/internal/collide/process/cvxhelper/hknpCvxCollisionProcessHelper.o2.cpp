// Functions of Havok/physics/internal/collide/process/cvxhelper/hknpCvxCollisionProcessHelper in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>

// @f4 0x141901b30
namespace ns_hknpConvexConvexShapeBaseInterface_unpackCacheImpl {
// src: PDB 1.10.155
// Unpack a packed collision cache for two shape interfaces.

struct hknpCacheHeader
{
    unsigned int  unk00;
    unsigned char flags;
};

struct hknpShape
{
    virtual void v00() = 0;
    virtual void v01() = 0;
    virtual void v02() = 0;
    virtual void v03() = 0;
    virtual void v04() = 0;
    virtual void v05() = 0;
    virtual void v06() = 0;
    virtual void v07() = 0;
    virtual void v08() = 0;
    virtual void v09() = 0;
    virtual void v10() = 0;
    virtual void unpack(const void* cache, int flags, void* extra) = 0;
};

void hknpConvexConvexShapeBaseInterface_unpackCacheImpl(void*,
                   const hknpCacheHeader* cache,
                   hknpShape* shapeA,
                   hknpShape* shapeB,
                   int* flagsA,
                   void* extraA,
                   int* flagsB,
                   void* extraB)
{
    *flagsA = cache->flags >> 6;
    *flagsB = cache->flags & 3;
    shapeA->unpack(cache, *flagsA, extraA);
    shapeB->unpack((const unsigned char*)cache + (cache->flags >> 6), *flagsB, extraB);
}
}   // namespace ns_hknpConvexConvexShapeBaseInterface_unpackCacheImpl
