// Functions of Havok/physics/physics/collide/narrowphase/detector/compositecomposite/hknpCompositeCompositeCollisionDetector in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <windows.h>
#include <cstdint>
#include <new>
#include "hknpCollisionTypes.h"
#include "hkPlanarPrelude.h"
#include "shared/hknpQueryFilterData.h"
#include "havok_base.h"
#include "types/hknpShapeTagPathEntry.h"
#include "layout/hknpBody.h"
#include "layout/hknpCollisionFlags.h"
#include "layout/hknpMaterialId.h"
#include "layout/hknpModifierManager.h"

// @f4 0x14176c2b0  Havok/physics/physics/collide/narrowphase/detector/compositecomposite/hknpCompositeCompositeCollisionDetector.cpp:554
// Base implementation: the detector keeps no collision cache of its own.
// src: PC_PDB_2019 0x14176c2b0
extern "C" void hknpSetShapeKeyACdDetector_destructCollisionCache()
{
}

// @f4 0x14176dbc0  Havok/common/base/memory/router/hkMemoryRouter.h:372
namespace ns_hkAllocateStack_hknpManifold {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)



struct hkLifoAllocator
{
    uint8_t unknown000[0x10];
    int32_t m_slabSize;
    uint8_t unknown014[4];
    uint64_t m_cur;
    uint64_t m_end;

protected:
    void* allocateFromNewSlab(int size);

    friend hknpManifold* hkAllocateStack_hknpManifold(int count, char const* name);
};

extern uint32_t hkMemoryRouter_s_memoryRouter;

hknpManifold* hkAllocateStack_hknpManifold(int n, char const* what)
{
    hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int size = n * 0x100;
    size = (size + 0x7f) & 0xffffff80;
    uint64_t oldPointer = allocator->m_cur;
    uint64_t newPointer = oldPointer + size;
    if ((size > allocator->m_slabSize) || (newPointer > allocator->m_end))
        return (hknpManifold*)allocator->allocateFromNewSlab(size);
    allocator->m_cur = newPointer;
    return (hknpManifold*)oldPointer;
}
}   // namespace ns_hkAllocateStack_hknpManifold

// @f4 0x14176dc10  Havok/common/base/memory/router/hkMemoryRouter.h:385
namespace ns_hkDeallocateStack_hknpManifold {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;  // hkMemoryRouter::s_memoryRouter (the TLS slot)

void hkLifoAllocator_slowBlockFree(void* allocator, void* p, int numBytes);  // hkLifoAllocator::slowBlockFree

struct hkLifoAllocator {
    void* vtable;              // 00
    void* m_impl;              // 08
    int m_slabSize;            // 10
    char unk14[4];
    void* m_cur;               // 18
    void* m_end;               // 20
    void* m_firstNonLifoEnd;   // 28

    void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (char*)p + numBytes == m_cur && m_firstNonLifoEnd != p) {
            m_cur = p;
        } else {
            hkLifoAllocator_slowBlockFree(this, p, numBytes);
        }
    }
};


// src: PC_PDB_2019 0x14176dc10 (hkDeallocateStack<hknpManifold>)
// Frees a stack (LIFO) allocation of n elements: pops it when it is the top block, otherwise the slow path.
void hkDeallocateStack_hknpManifold(hknpManifold* ptr, int n)
{
    int numBytes = (n * (int)sizeof(hknpManifold) + 127) & ~127;
    ((hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter))->fastBlockFree(ptr, numBytes);
}
}   // namespace ns_hkDeallocateStack_hknpManifold

// @f4 0x14176dd80  Havok/common/base/container/array/hkarray.h:389
// src: PC_PDB_2019 0x140060630 (twin 0x14176dd80)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f;
};


template struct hkArray<Elem>;

// @f4 0x14176dec0  Havok/physics/physics/collide/narrowphase/detector/convexconvex/hknpConvexConvexCollisionCache.inl:101
namespace ns_hknpGskCollisionCache_destructCollisionCacheImpl {

namespace hknpCollisionCacheDestructReason {
enum Enum { A, B, C };
}

struct hknpJacobianConsumer
{
    uint8_t pad00[8];
    uint32_t m_debugOffset;
    uint8_t pad0C[0xC];
    uint64_t m_currentBlock;
    uint32_t m_numElementsToFreeInCurrentBlock;
};

struct hknpGskCollisionCache
{
    uint8_t pad00[9];
    uint8_t m_numContacts;
    uint8_t pad0A[0x1E];
    uint64_t m28;
    uint16_t m30;

    void _destructCollisionCacheImpl(const hknpSimulationThreadContext& tl, const hknpModifierSharedData& sharedData, hknpJacobianConsumer* jacConsumer, const hknpCdBodyBase& cdBodyA, const hknpCdBodyBase& cdBodyB, hknpCollisionCacheDestructReason::Enum reason) const;
};

void hknpManifoldCollisionCache_fireManifoldDestroyed(hknpGskCollisionCache* cache, const hknpSimulationThreadContext& tl, const hknpModifierSharedData& sharedData, const hknpCdBodyBase& cdBodyA, const hknpCdBodyBase& cdBodyB, hknpCollisionCacheDestructReason::Enum reason);
void hkBlockStreamBase_RandomAccessConsumer_consumeCurrentBlock(hknpJacobianConsumer* consumer);

// src: PC_PDB_2019 0x14176dec0
void hknpGskCollisionCache::_destructCollisionCacheImpl(const hknpSimulationThreadContext& tl, const hknpModifierSharedData& sharedData, hknpJacobianConsumer* jacConsumer, const hknpCdBodyBase& cdBodyA, const hknpCdBodyBase& cdBodyB, hknpCollisionCacheDestructReason::Enum reason) const
{
    if (m_numContacts > 2)
    {
        hknpManifoldCollisionCache_fireManifoldDestroyed((hknpGskCollisionCache*)this, tl, sharedData, cdBodyA, cdBodyB, reason);
        uint64_t val = m28;
        if (val != 0)
        {
            uint32_t key = m30;
            uint64_t current = jacConsumer->m_currentBlock;
            if (val == current)
            {
                jacConsumer->m_numElementsToFreeInCurrentBlock++;
                jacConsumer->m_debugOffset = key;
            }
            else
            {
                if (current != 0)
                {
                    hkBlockStreamBase_RandomAccessConsumer_consumeCurrentBlock(jacConsumer);
                }
                jacConsumer->m_currentBlock = val;
                jacConsumer->m_numElementsToFreeInCurrentBlock = 1;
                jacConsumer->m_debugOffset = key;
            }
        }
    }
}
}   // namespace ns_hknpGskCollisionCache_destructCollisionCacheImpl

// @f4 0x14176df70  Havok/common/base/container/blockstream/hkBlockStreamBaseIterators.inl:285
namespace hkBlockStreamBase
{
struct RandomAccessConsumer
{
    char pad0[0x8];
    int m_debugOffset; // +0x8
    char padC[0xC];
    int64_t m_currentBlock; // +0x18
    int m_numElementsToFreeInCurrentBlock; // +0x20
};
}

extern void hkBlockStreamBase_RandomAccessConsumer_consumeCurrentBlock(void);

void hkBlockStreamBase_RandomAccessConsumer_consume(int64_t self,int64_t block,uint32_t offset)
{
  hkBlockStreamBase::RandomAccessConsumer* pThis = reinterpret_cast<hkBlockStreamBase::RandomAccessConsumer*>(self);
  if (block == pThis->m_currentBlock) {
    ++pThis->m_numElementsToFreeInCurrentBlock;
    pThis->m_debugOffset = offset;
    return;
  }
  if (pThis->m_currentBlock != 0) {
    hkBlockStreamBase_RandomAccessConsumer_consumeCurrentBlock();
  }
  pThis->m_currentBlock = block;
  pThis->m_numElementsToFreeInCurrentBlock = 1;
  pThis->m_debugOffset = offset;
}

// @f4 0x14176dfd0  Havok/physics/physics/collide/shape/tagcodec/hknpShapeTagCodec.h:83
namespace ns_hknpShapeTagCodec_decode {

// src: reasoned (vtable slots 0..4 are unknown stand-ins)
class hkReferencedObject {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void Slot4();
};

// src: PC_PDB_2019 0x14176dfd0
class hknpShapeTagCodec : public hkReferencedObject {
public:
    uint8_t m_type;
    virtual void decodeSingle(uint16_t tag, int queryType, const hknpBody* body, const hknpShape* rootShape, const hknpShape* parentShape, uint32_t shapeKey, const hknpShape* shape, hknpQueryFilterData* out) const;
    void decode(const hknpShapeTagPathEntry* shapeTagPath, int numShapeTagPathEntries, uint16_t finalTag, int queryType, const hknpBody* body, const hknpShape* rootShape, const hknpShape* parentShape, uint32_t shapeKey, const hknpShape* shape, hknpQueryFilterData* decodedDataOut) const;
};

void hknpShapeTagCodec::decode(const hknpShapeTagPathEntry* shapeTagPath, int numShapeTagPathEntries, uint16_t finalTag, int queryType, const hknpBody* body, const hknpShape* rootShape, const hknpShape* parentShape, uint32_t shapeKey, const hknpShape* shape, hknpQueryFilterData* decodedDataOut) const {
    for (int i = 0; i < numShapeTagPathEntries; i++) {
        decodeSingle(shapeTagPath[i].m_shapeTag, queryType, body, rootShape, shapeTagPath[i].m_parentShape, shapeTagPath[i].m_shapeKey, shapeTagPath[i].m_shape, decodedDataOut);
    }
    decodeSingle(finalTag, queryType, body, rootShape, parentShape, shapeKey, shape, decodedDataOut);
}
}   // namespace ns_hknpShapeTagCodec_decode

// @f4 0x14176e0e0  Havok/physics/physics/collide/shape/tagcodec/hknpShapeTagCodec.inl:15
namespace ns_hknpShapeTagCodec_decodeImpl {

// src: reasoned (vtable slots 0..4 are unknown stand-ins)
class hkReferencedObject {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void Slot4();
};

// src: PC_PDB_2019 0x14176e0e0
class hknpShapeTagCodec : public hkReferencedObject {
public:
    uint8_t m_type;
    virtual void decodeSingle(uint16_t tag, int queryType, const hknpBody* body, const hknpShape* rootShape, const hknpShape* parentShape, uint32_t shapeKey, const hknpShape* shape, hknpQueryFilterData* out) const;
    void decodeImpl(const hknpShapeTagPathEntry* shapeTagPath, int numShapeTagPathEntries, uint16_t finalTag, int queryType, const hknpBody* body, const hknpShape* rootShape, const hknpShape* parentShape, uint32_t shapeKey, const hknpShape* shape, hknpQueryFilterData* decodedDataOut) const;
};

void hknpShapeTagCodec::decodeImpl(const hknpShapeTagPathEntry* shapeTagPath, int numShapeTagPathEntries, uint16_t finalTag, int queryType, const hknpBody* body, const hknpShape* rootShape, const hknpShape* parentShape, uint32_t shapeKey, const hknpShape* shape, hknpQueryFilterData* decodedDataOut) const {
    for (int i = 0; i < numShapeTagPathEntries; i++) {
        decodeSingle(shapeTagPath[i].m_shapeTag, queryType, body, rootShape, shapeTagPath[i].m_parentShape, shapeTagPath[i].m_shapeKey, shapeTagPath[i].m_shape, decodedDataOut);
    }
    decodeSingle(finalTag, queryType, body, rootShape, parentShape, shapeKey, shape, decodedDataOut);
}
}   // namespace ns_hknpShapeTagCodec_decodeImpl

// @f4 0x14176e1f0  Havok/physics/physics/dynamics/world/modifiermanager/hknpModifierManager.inl:56
uint32_t * hknpModifierManager_getCombinedBodyRootFlags_hknpCompositeCompositeCollisionDetector(layout::hknpModifierManager* argument1,uint32_t *argument2,int64_t argument3,hknpCdBodyBase* argument4, hknpCdBodyBase* argument5)
{
  *argument2 = *(uint32_t *)(argument3 + 0xc + (uint64_t)(reinterpret_cast<const layout::hknpBody*>(argument5->m_body))->m_materialId.m_value * 0x50) |
             *(uint32_t *)(argument3 + 0xc + (uint64_t)(reinterpret_cast<const layout::hknpBody*>(argument4->m_body))->m_materialId.m_value * 0x50) |
             reinterpret_cast<const layout::hknpBody*>(argument5->m_body)->m_flags.m_storage | reinterpret_cast<const layout::hknpBody*>(argument4->m_body)->m_flags.m_storage | argument1->m_globalBodyFlags.m_storage;
  return argument2;
}
