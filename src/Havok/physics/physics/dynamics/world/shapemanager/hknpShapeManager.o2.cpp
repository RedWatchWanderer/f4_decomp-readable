// Functions of Havok/physics/physics/dynamics/world/shapemanager/hknpShapeManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x14174fb10
namespace ns_hknpShapeManager_ctor {
template <class T>
class hkArray {
public:
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
class hknpShapeManager {
public:
    struct MutableShapeInfo;
    struct ShapeInfo;
    hknpShapeManager();
    hkArray<MutableShapeInfo*> m_mutableShapeInfos;   // 00
    hkArray<ShapeInfo*> m_freeShapeInfos;             // 10
    bool m_isAnyShapeMutated;                         // 20
};

// src: PC_PDB_2019 0x14174fb10
hknpShapeManager::hknpShapeManager() : m_isAnyShapeMutated(false) {
}
}   // namespace ns_hknpShapeManager_ctor

// @f4 0x14174fe10
namespace ns_hknpShapeManager_deregisterBodyWithMutableShape {
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant> {};

class hknpShape;
class hknpBody
{
public:
    const hknpShape* getShape() const { return m_shape; }
    const hknpBodyId& getId() const { return m_id; }

private:
    hkTransformf m_transform;
    hkUint32 m_flags;
    hkUint32 m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkUint8 m_shapeState[0x10];
    hknpBodyId m_id;
};

extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

class hknpShapeManager
{
public:
    void deregisterBodyWithMutableShape(hknpBody& body);

private:
    struct MutableShapeInfo {
        int findBody(const hknpBody& body) const
        {
            int bodyIndex = -1;
            for (int index = 0; index < m_bodyIds.getSize(); ++index) {
                if (m_bodyIds[index] == body.getId()) {
                    bodyIndex = index;
                    break;
                }
            }
            return bodyIndex;
        }
        void deinit();

        hknpShapeManager* m_manager;
        const hknpShape* m_shape;
        hkArray<hknpBodyId> m_bodyIds;
    };

    int findMutableShape(const hknpBody& body) const
    {
        int shapeIndex = -1;
        for (int index = 0; index < m_mutableShapes.getSize(); ++index) {
            if (m_mutableShapes[index]->m_shape == body.getShape()) {
                shapeIndex = index;
                break;
            }
        }
        return shapeIndex;
    }

    hkArray<MutableShapeInfo*> m_mutableShapes;
    hkArray<MutableShapeInfo*> m_freeMutableShapes;
};

// src: PC_PDB_2019 0x14174fe10
void hknpShapeManager::deregisterBodyWithMutableShape(hknpBody& body)
{
    const int shapeIndex = findMutableShape(body);
    MutableShapeInfo* shapeInfo = m_mutableShapes[shapeIndex];
    const int bodyIndex = shapeInfo->findBody(body);
    shapeInfo->m_bodyIds.removeAt(bodyIndex);
    if (shapeInfo->m_bodyIds.isEmpty()) {
        shapeInfo->deinit();
        m_mutableShapes.removeAt(shapeIndex);
        m_freeMutableShapes._pushBack(hkContainerHeapAllocator_s_alloc, shapeInfo);
    }
}
}   // namespace ns_hknpShapeManager_deregisterBodyWithMutableShape
