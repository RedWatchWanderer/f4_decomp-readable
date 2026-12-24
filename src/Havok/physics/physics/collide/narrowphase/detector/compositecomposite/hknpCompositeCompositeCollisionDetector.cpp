// Functions of Havok/physics/physics/collide/narrowphase/detector/compositecomposite/hknpCompositeCompositeCollisionDetector in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <windows.h>
#include <cstdint>
#include <new>

// @f4 0x14176c2b0
namespace ns_hknpSetShapeKeyACdDetector_destructCollisionCache {
// Base implementation: the detector keeps no collision cache of its own.
// src: PC_PDB_2019 0x14176c2b0
extern "C" void hknpSetShapeKeyACdDetector_destructCollisionCache()
{
}
}   // namespace ns_hknpSetShapeKeyACdDetector_destructCollisionCache

// @f4 0x14176dbc0
namespace ns_hkAllocateStack_hknpManifold {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)


struct hknpManifold;

struct hkLifoAllocator
{
    uint8_t unknown000[0x10];
    int32_t unknown010;
    uint8_t unknown014[4];
    uint64_t unknown018;
    uint64_t unknown020;

protected:
    void* allocateFromNewSlab(int size);

    friend hknpManifold* hkAllocateStack_hknpManifold(int count, char const* name);
};

extern uint32_t hkMemoryRouter_s_memoryRouter;

hknpManifold* hkAllocateStack_hknpManifold(int count, char const* name)
{
    hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int size = count * 0x100;
    size = (size + 0x7f) & 0xffffff80;
    uint64_t oldPointer = allocator->unknown018;
    uint64_t newPointer = oldPointer + size;
    if ((size > allocator->unknown010) || (newPointer > allocator->unknown020))
        return (hknpManifold*)allocator->allocateFromNewSlab(size);
    allocator->unknown018 = newPointer;
    return (hknpManifold*)oldPointer;
}
}   // namespace ns_hkAllocateStack_hknpManifold

// @f4 0x14176dc10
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

struct Element {
    char bytes[0x100];
};

// src: PC_PDB_2019 0x14176dc10 (hkDeallocateStack<hknpManifold>)
// Frees a stack (LIFO) allocation of n elements: pops it when it is the top block, otherwise the slow path.
void hkDeallocateStack_hknpManifold(Element* ptr, int n)
{
    int numBytes = (n * (int)sizeof(Element) + 127) & ~127;
    ((hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter))->fastBlockFree(ptr, numBytes);
}
}   // namespace ns_hkDeallocateStack_hknpManifold

// @f4 0x14176dd80
namespace ns_hkInplaceArray_unsigned_int_1024_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x14176dd80)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkInplaceArray_unsigned_int_1024_hkContainerHeapAllocator_dtor

// @f4 0x14176dec0
namespace ns_hknpGskCollisionCache_destructCollisionCacheImpl {
struct hknpSimulationThreadContext;
struct hknpModifierSharedData;
struct hknpCdBodyBase;

namespace hknpCollisionCacheDestructReason {
enum Enum { A, B, C };
}

struct hknpJacobianConsumer
{
    uint8_t pad00[8];
    uint32_t m08;
    uint8_t pad0C[0xC];
    uint64_t m18;
    uint32_t m20;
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
            uint64_t current = jacConsumer->m18;
            if (val == current)
            {
                jacConsumer->m20++;
                jacConsumer->m08 = key;
            }
            else
            {
                if (current != 0)
                {
                    hkBlockStreamBase_RandomAccessConsumer_consumeCurrentBlock(jacConsumer);
                }
                jacConsumer->m18 = val;
                jacConsumer->m20 = 1;
                jacConsumer->m08 = key;
            }
        }
    }
}
}   // namespace ns_hknpGskCollisionCache_destructCollisionCacheImpl

// @f4 0x14176df70
namespace ns_hkBlockStreamBase_RandomAccessConsumer_consume {
extern void hkBlockStreamBase_RandomAccessConsumer_consumeCurrentBlock(void);

void hkBlockStreamBase_RandomAccessConsumer_consume(int64_t argument1,int64_t argument2,uint32_t argument3)
{
  if (argument2 == *(int64_t *)(argument1 + 0x18)) {
    *(int *)(argument1 + 0x20) = *(int *)(argument1 + 0x20) + 1;
    *(uint32_t *)(argument1 + 8) = argument3;
    return;
  }
  if (*(int64_t *)(argument1 + 0x18) != 0) {
    hkBlockStreamBase_RandomAccessConsumer_consumeCurrentBlock();
  }
  *(int64_t *)(argument1 + 0x18) = argument2;
  *(uint32_t *)(argument1 + 0x20) = 1;
  *(uint32_t *)(argument1 + 8) = argument3;
  return;
}
}   // namespace ns_hkBlockStreamBase_RandomAccessConsumer_consume

// @f4 0x14176dfd0
namespace ns_hknpShapeTagCodec_decode {
class hknpBody;
class hknpShape;
struct hknpQueryFilterData;
struct hknpShapeTagPathEntry {
    uint16_t m_shapeTag;
    const hknpShape* m_parentShape;
    uint32_t m_shapeKey;
    const hknpShape* m_shape;
};

// src: reasoned (vtable slots 0..4 are unknown stand-ins)
class hkReferencedObject {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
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

// @f4 0x14176e0e0
namespace ns_hknpShapeTagCodec_decodeImpl {
class hknpBody;
class hknpShape;
struct hknpQueryFilterData;
struct hknpShapeTagPathEntry {
    uint16_t m_shapeTag;
    const hknpShape* m_parentShape;
    uint32_t m_shapeKey;
    const hknpShape* m_shape;
};

// src: reasoned (vtable slots 0..4 are unknown stand-ins)
class hkReferencedObject {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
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

// @f4 0x14176e1f0
namespace ns_hknpModifierManager_getCombinedBodyRootFlags_hknpCompositeCompositeCollisionDetector {
uint32_t * hknpModifierManager_getCombinedBodyRootFlags_hknpCompositeCompositeCollisionDetector(int64_t argument1,uint32_t *argument2,int64_t argument3,int64_t *argument4, int64_t *argument5)
{
  *argument2 = *(uint32_t *)(argument3 + 0xc + (uint64_t)*(uint16_t *)(*argument5 + 0x70) * 0x50) |
             *(uint32_t *)(argument3 + 0xc + (uint64_t)*(uint16_t *)(*argument4 + 0x70) * 0x50) |
             *(uint32_t *)(*argument5 + 0x40) | *(uint32_t *)(*argument4 + 0x40) | *(uint32_t *)(argument1 + 0x5f0);
  return argument2;
}
}   // namespace ns_hknpModifierManager_getCombinedBodyRootFlags_hknpCompositeCompositeCollisionDetector
