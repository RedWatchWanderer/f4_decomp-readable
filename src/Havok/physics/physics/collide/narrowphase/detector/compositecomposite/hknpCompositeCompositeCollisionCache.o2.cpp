// Functions of Havok/physics/physics/collide/narrowphase/detector/compositecomposite/hknpCompositeCompositeCollisionCache in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkAabb16.h"
#include "hknpSolverInfo.h"
#include "havok_base.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <type_traits>

// @f4 0x1418eb0a0
namespace ns_hknpCompositeCompositeCollisionCache_init {
// src: PC_PDB_2019 0x1418eb0a0

class hkAabb
{
public:
    float m_min[4];
    float m_max[4];
};

class hknpQueryAabbNmpUtil
{
protected:
    static void clearNmp(hkAabb* nmp);
    friend struct hknpCompositeCompositeCollisionCache;
};

struct hknpCompositeCollisionCache
{
    uint64_t m_vtableOrHeader;      // +0x00
    uint32_t m_typeAndSize;         // +0x08
    uint32_t m_flags;               // +0x0c
    uint32_t m_childCount;          // +0x10
    uint8_t m_isActive;             // +0x14
    uint8_t m_unused15;             // +0x15
    uint16_t m_unused16;            // +0x16
    uint8_t m_isDirty;              // +0x18
    uint8_t m_unused19;             // +0x19
    uint16_t m_unused1a;            // +0x1a
    uint32_t m_unused1c;            // +0x1c
    uint64_t m_childCaches;         // +0x20
    uint32_t m_capacity;            // +0x28
    uint32_t m_numHits;             // +0x2c
    hkAabb m_nmp;                   // +0x30
};

struct hknpCompositeCompositeCollisionCache : public hknpCompositeCollisionCache
{
    void init();
};

void hknpCompositeCompositeCollisionCache::init()
{    const uint32_t zero = 0;
    m_typeAndSize = 0x504;
    m_flags = zero;
    hknpQueryAabbNmpUtil::clearNmp(&m_nmp);
    m_isActive = zero;
    m_childCount = zero;
    m_childCaches = zero;
    m_numHits = zero;
    m_isDirty = zero;
}
}   // namespace ns_hknpCompositeCompositeCollisionCache_init

// @f4 0x1418eb0e0
namespace ns_hknpCompositeCompositeCollisionCache_resetCollisionCacheImpl {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    int m10; // +0x10
    unsigned char m14; // +0x14
    uint8_t pad15[0x3];
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    void* m20; // +0x20
    uint8_t pad28[0x4];
    int m2c; // +0x2c
    unsigned char m30; // +0x30
};

void hknpQueryAabbNmpUtil_clearNmp(void*);

int hknpCompositeCompositeCollisionCache_resetCollisionCacheImpl(Object* apArg1)
{
    hknpQueryAabbNmpUtil_clearNmp(&apArg1->m30);
    apArg1->m14 = 0;
    apArg1->m10 = 0;
    apArg1->m20 = 0;
    apArg1->m2c = 0;
    apArg1->m18 = 0;
    return 0;
}
}   // namespace ns_hknpCompositeCompositeCollisionCache_resetCollisionCacheImpl
