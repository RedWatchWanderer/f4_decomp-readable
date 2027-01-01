// Functions of bshavok/hknpFixedClosestHitCollector in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141e1a9b0  bshavok/hknpFixedClosestHitCollector.cpp:25
struct hknpCollisionResult {
    struct BodyInfo {
        hkUint32 m_bodyId;
        hkUint16 m_shapeMaterialId;
        hkUint32 m_shapeKey;
        hkUint32 m_shapeCollisionFilterInfo;
        void* m_shapeUserData;

        __forceinline BodyInfo& operator=(const BodyInfo& o) {
            m_bodyId = o.m_bodyId;
            m_shapeMaterialId = o.m_shapeMaterialId;
            m_shapeKey = o.m_shapeKey;
            m_shapeCollisionFilterInfo = o.m_shapeCollisionFilterInfo;
            m_shapeUserData = o.m_shapeUserData;
            return *this;
        }
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    float m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hkUint32 m_queryType;
    hkUint32 m_pad;
};

namespace hkAlgorithm {
    template <typename T>
    class less {};

    template <typename T, typename L>
    void quickSortRecursive(T* pArr, int d, int h, L cmpLess);

    template <typename T, typename L>
    __forceinline void quickSort(T* pArr, int iSize, L cmpLess) {
        if (iSize > 1) {
            quickSortRecursive(pArr, 0, iSize - 1, cmpLess);
        }
    }

    template <typename T>
    __forceinline void quickSort(T* pArr, int iSize) {
        quickSort(pArr, iSize, less<T>());
    }
}

struct hknpCollector {
    hkUint8 m_pad0[0x10];
    hkVector4f m_earlyOut;
    hkArray<hknpCollisionResult> Results;
    int iLargestFractionIdx;

    void addHit(const hknpCollisionResult& hit);
};

void hknpCollector::addHit(const hknpCollisionResult& hit) {
    if (Results.getSize() < Results.getCapacity()) {
        Results.pushBack(hit);
        return;
    }
    if (iLargestFractionIdx == 0x7fffffff) {
        iLargestFractionIdx = 0;
        for (int i = 1; i < Results.getSize(); ++i) {
            if (Results[i].m_fraction > Results[iLargestFractionIdx].m_fraction) {
                iLargestFractionIdx = i;
            }
        }
    }
    if (hit.m_fraction < Results[iLargestFractionIdx].m_fraction) {
        Results[iLargestFractionIdx] = hit;
    }
    hkAlgorithm::quickSort(Results.begin(), Results.getSize());
    iLargestFractionIdx = Results.getSize() - 1;
    m_earlyOut.setAll(Results[iLargestFractionIdx].m_fraction);
}
