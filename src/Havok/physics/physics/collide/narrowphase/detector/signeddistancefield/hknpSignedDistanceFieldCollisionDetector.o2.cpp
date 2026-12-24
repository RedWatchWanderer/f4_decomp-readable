// Functions of Havok/physics/physics/collide/narrowphase/detector/signeddistancefield/hknpSignedDistanceFieldCollisionDetector in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkAabb16.h"
#include "hkPlanarPrelude.h"
#include <type_traits>

// @f4 0x141788830
namespace ns_hknpCachedVertexReader_consumeRemaining {
// src: PC_PDB_2019 (class name)
class hkBlockStreamBase {
public:
    // src: PC_PDB_2019 (class name)
    class Consumer {
    public:
        const void* consume(int size)  // src: reasoned name
        {
            int numElementsLeft = m_numElementsToReadInThisBlock - 1;
            const void* next = static_cast<const char*>(m_currentByteLocation) + size;
            m_numElementsToReadInThisBlock = numElementsLeft;
            if (numElementsLeft > 0) {
                m_currentByteLocation = next;
                return next;
            }
            return freeAndAdvanceToNewBlock();
        }

    protected:
        // src: PC_PDB_2019 0x14175e8e0
        const void* freeAndAdvanceToNewBlock();

    public:
        uint64_t unk00;
        const void* m_currentByteLocation;     // src: reasoned name
        uint32_t unk10;
        int32_t m_numElementsToReadInThisBlock;  // src: reasoned name
    };
};

// src: PC_PDB_2019 (class name)
class hkBool {
public:
    hkBool& operator=(bool value)
    {
        m_bool = static_cast<char>(value);
        return *this;
    }
    operator bool() const { return m_bool != 0; }

private:
    char m_bool;
};

// src: PC_PDB_2019 (class name)
struct hknpBody {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t unk40;
    uint32_t m_collisionFilterInfo;  // src: reasoned name
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint16_t m_materialId;  // src: reasoned name
    uint16_t unk72;
    uint32_t unk74;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t m_userData;  // src: reasoned name
};

// src: PC_PDB_2019 (class name)
struct hknpMaterial {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
};

// src: PC_PDB_2019 (class name)
class hknpShape;

// src: PC_PDB_2019 (class name)
struct hknpCdBodyBase {
    const hknpBody* m_body;  // src: reasoned name
    uint64_t unk08;
    uint64_t unk10;
    const hknpShape* m_leafShape;     // src: reasoned name
    const hknpMaterial* m_material;  // src: reasoned name
    uint32_t m_shapeKey;             // src: reasoned name
};

// src: PC_PDB_2019 (class name)
struct hknpCdBody : public hknpCdBodyBase {
};

// The body properties a shape tag is decoded against.  src: reasoned name
struct ShapeTagContext {
    uint16_t materialId;
    uint32_t collisionFilterInfo;
    uint64_t userData;
};

// The shape tag codec of the world.  src: reasoned name
class ShapeTagCodec {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04(int type, const hknpBody* body, const hknpShape* shape, ShapeTagContext* context);
    virtual void Unk05(uint16_t shapeTag, int type, const hknpBody* body, const hknpShape* shape, const hknpShape* leafShape, uint32_t shapeKey, void* unused, ShapeTagContext* context);
};

// src: PC_PDB_2019 (class name)
class hknpSimulationThreadContext {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    const hknpMaterial* m_materials;  // src: reasoned name
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    ShapeTagCodec* m_shapeTagCodec;  // src: reasoned name
};

// src: PC_PDB_2019 (class name)
class hknpModifierSharedData;

// src: PC_PDB_2019 (class name)
struct hknpCollisionCacheDestructReason {
    enum Enum {
        REASON_CONSUMED = 3  // src: reasoned name
    };
};

// src: PC_PDB_2019 (class name)
class hknpManifoldCollisionCache {
public:
    // src: PC_PDB_2019 0x1418eb550
    void fireManifoldDestroyed(const hknpSimulationThreadContext& tl, const hknpModifierSharedData& sharedData, const hknpCdBodyBase& cdBodyA, const hknpCdBodyBase& cdBodyB, hknpCollisionCacheDestructReason::Enum reason);

    uint64_t unk00;
    uint8_t unk08;
    uint8_t m_sizeInQuads;  // src: reasoned name
};

// src: PC_PDB_2019 (class name)
class hknpCachedVertexReader {
public:
    void consumeRemaining(const hknpSimulationThreadContext& tl, const hknpModifierSharedData& sharedData, hknpCdBody* __restrict cdBodyA, hknpCdBody* __restrict cdBodyB, uint16_t shapeTag);

    hknpManifoldCollisionCache* m_cache;  // src: reasoned name
    hkBool m_consumed;                   // src: reasoned name
    hkBlockStreamBase::Consumer* m_consumer;  // src: reasoned name
};

// src: PC_PDB_2019 0x141788830
void hknpCachedVertexReader::consumeRemaining(const hknpSimulationThreadContext& tl, const hknpModifierSharedData& sharedData, hknpCdBody* __restrict cdBodyA, hknpCdBody* __restrict cdBodyB, uint16_t shapeTag)
{
    while (m_cache) {
        if (!m_consumed) {
            const hknpBody* body = cdBodyB->m_body;
            const hknpShape* leafShape = cdBodyB->m_leafShape;
            ShapeTagContext context;
            context.materialId = body->m_materialId;
            context.collisionFilterInfo = body->m_collisionFilterInfo;
            context.userData = body->m_userData;
            tl.m_shapeTagCodec->Unk04(5, body, leafShape, &context);
            tl.m_shapeTagCodec->Unk05(shapeTag, 5, cdBodyB->m_body, cdBodyB->m_leafShape, leafShape, cdBodyB->m_shapeKey, 0, &context);
            cdBodyB->m_material = &tl.m_materials[context.materialId];
            m_cache->fireManifoldDestroyed(tl, sharedData, *cdBodyA, *cdBodyB, hknpCollisionCacheDestructReason::REASON_CONSUMED);
        }
        m_consumed = false;
        m_cache = static_cast<hknpManifoldCollisionCache*>(const_cast<void*>(m_consumer->consume(m_cache->m_sizeInQuads << 4)));
    }
}
}   // namespace ns_hknpCachedVertexReader_consumeRemaining
