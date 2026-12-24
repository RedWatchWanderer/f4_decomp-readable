// Functions of Havok/physics/physics/collide/narrowphase/detector/compositecomposite/hknpCompositeCompositeCollisionDetector in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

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
namespace ns_hknpModifierManager_getCombinedBodyRootFlags_hknpMaterial_hknpCdBodyBase_hknpCdBodyBase {
uint32_t * hknpModifierManager_getCombinedBodyRootFlags_hknpMaterial_hknpCdBodyBase_hknpCdBodyBase(int64_t argument1,uint32_t *argument2,int64_t argument3,int64_t *argument4, int64_t *argument5)
{
  *argument2 = *(uint32_t *)(argument3 + 0xc + (uint64_t)*(uint16_t *)(*argument5 + 0x70) * 0x50) |
             *(uint32_t *)(argument3 + 0xc + (uint64_t)*(uint16_t *)(*argument4 + 0x70) * 0x50) |
             *(uint32_t *)(*argument5 + 0x40) | *(uint32_t *)(*argument4 + 0x40) | *(uint32_t *)(argument1 + 0x5f0);
  return argument2;
}
}   // namespace ns_hknpModifierManager_getCombinedBodyRootFlags_hknpMaterial_hknpCdBodyBase_hknpCdBodyBase
