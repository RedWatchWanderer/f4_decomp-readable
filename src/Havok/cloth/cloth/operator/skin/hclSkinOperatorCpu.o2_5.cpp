// Functions of Havok/cloth/cloth/operator/skin/hclSkinOperatorCpu in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141e37f70
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_convertTransformToDualQuaternion {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern const hkVector4f g_vectorfConstants_18_m128_f32_0;

struct hclDualQuaternion {
  hkQuaternionf m_nondualQuaternion;
  hkQuaternionf m_dualQuaternion;
};

// The three input columns form the rotation and the fourth holds the
// translation. src: PC_PDB_2019 0x141e37f70
void _convertTransformToDualQuaternion(
    const hkMatrix4f &boneTransform, hclDualQuaternion &dualQuaternion,
    const hkQuaternionf &firstBoneOrientation) {
  hkRotationf R;
  boneTransform.getCols(R.getColumn<0>(), R.getColumn<1>(), R.getColumn<2>(),
                        dualQuaternion.m_dualQuaternion.m_vec);
  dualQuaternion.m_nondualQuaternion.set(R);
  hkVector4f referenceOrientation;
  referenceOrientation.m_quad = _mm_load_ps(&firstBoneOrientation.m_vec(0));
  hkVector4f alignment;
  alignment.setDot<4>(referenceOrientation,
                      dualQuaternion.m_nondualQuaternion.m_vec);
  hkVector4f opposite;
  opposite.setNeg<4>(dualQuaternion.m_nondualQuaternion.m_vec);
  dualQuaternion.m_nondualQuaternion.m_vec.setSelect(
      alignment.lessZero(), opposite, dualQuaternion.m_nondualQuaternion.m_vec);
  dualQuaternion.m_dualQuaternion.m_vec.mul(g_vectorfConstants_18_m128_f32_0);
  dualQuaternion.m_dualQuaternion.m_vec.zeroComponent<3>();
  dualQuaternion.m_dualQuaternion.mul(dualQuaternion.m_nondualQuaternion);
}
}   // namespace ns_convertTransformToDualQuaternion
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e5f790
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclSkinOperator_buildDualQuaternions {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS

extern unsigned long hkMonitorStream_m_instance;   // hkMonitorStream TLS slot

class hkMonitorStream
{
public:
    struct TimerCommand
    {
        const char* uiUnknown00; // meaning unknown
        hkUint32 uiUnknown08; // meaning unknown
    };

    char* uiUnknown00; // meaning unknown
    char* uiUnknown08; // meaning unknown
    char* uiUnknown10; // meaning unknown
    char* uiUnknown18; // meaning unknown
};

struct hclDualQuaternion
{
    hkQuaternionf uiUnknown00; // meaning unknown
    hkQuaternionf uiUnknown10; // meaning unknown
};

enum hclOperatorType : int;

class hclOperator : public hkReferencedObject
{
public:
    hkStringPtr uiUnknown10; // meaning unknown
    hclOperatorType uiUnknown18; // meaning unknown
};

class hclTransformSet : public hkReferencedObject
{
public:
    hkArray<hkMatrix4f, hkContainerHeapAllocator> m_transforms;
};

class hclSkinOperator : public hclOperator
{
public:
    struct BoneInfluence;

    void buildDualQuaternions(hkArray<hclDualQuaternion, hkContainerHeapAllocator>& dualQuaternions,
                              hkArray<hkMatrix4f, hkContainerHeapAllocator> const& compositeMatrices,
                              hclTransformSet const& transformSetIn) const;

    hkArray<BoneInfluence, hkContainerHeapAllocator> m_boneInfluences;
    hkArray<unsigned short, hkContainerHeapAllocator> m_boneInfluenceStartPerVertex;
    hkArray<hkMatrix4f, hkContainerHeapAllocator> m_boneFromSkinMeshTransforms;
    hkArray<unsigned short, hkContainerHeapAllocator> m_usedBoneGroupIds;
    hkBool m_skinPositions;
    hkBool m_skinNormals;
    hkBool m_skinTangents;
    hkBool m_skinBiTangents;
    unsigned int m_inputBufferIndex;
    unsigned int m_outputBufferIndex;
    unsigned int m_transformSetIndex;
    unsigned short m_startVertex;
    unsigned short m_endVertex;
    hkBool m_partialSkinning;
    hkBool m_dualQuaternionSkinning;
    unsigned char m_boneGroupSize;
};

// src: PC_PDB_2019 0x141e5f790
void hclSkinOperator::buildDualQuaternions(hkArray<hclDualQuaternion, hkContainerHeapAllocator>& dualQuaternions,
                                           hkArray<hkMatrix4f, hkContainerHeapAllocator> const& compositeMatrices,
                                           hclTransformSet const& transformSetIn) const
{
    {
        hkMonitorStream& stream = *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
        if (stream.uiUnknown08 < stream.uiUnknown18)
        {
            hkMonitorStream::TimerCommand* command = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream.uiUnknown08);
            command->uiUnknown00 = "TtBuild dual quaternions";
            command->uiUnknown08 = hkUint32(__rdtsc());
            stream.uiUnknown08 = reinterpret_cast<char*>(command + 1);
        }
    }

    hkUint32 numTransforms;
    if (m_usedBoneGroupIds.getSize() > 0)
    {
        numTransforms = m_boneGroupSize * m_usedBoneGroupIds.getSize();
    }
    else
    {
        numTransforms = transformSetIn.m_transforms.getSize();
    }

    dualQuaternions.setSizeUnchecked(numTransforms);

    hclDualQuaternion* dualQuaternion = dualQuaternions.begin();
    const hkMatrix4f* matrix = compositeMatrices.begin();

    hkVector4f alignment = hkVector4f::getConstant<HK_QUADREAL_1>();
    const hkMatrix4f* nextMatrix = matrix + 1;
    hkMath::prefetch128(nextMatrix);
    hclDualQuaternion* nextDualQuaternion = dualQuaternion + 1;
    hkMath::prefetch128(nextDualQuaternion);

    {
        hkRotationf rotation;
        rotation.getColumn<0>() = matrix->getColumn<0>();
        rotation.getColumn<1>() = matrix->getColumn<1>();
        rotation.getColumn<2>() = matrix->getColumn<2>();
        dualQuaternion->uiUnknown10.m_vec = matrix->getColumn<3>();
        dualQuaternion->uiUnknown00.set(rotation);

        alignment.mul(dualQuaternion->uiUnknown00.m_vec);
        const hkSimdFloat32 dot = alignment.horizontalAdd<4>();
        hkVector4f negated;
        negated.setNeg<4>(dualQuaternion->uiUnknown00.m_vec);
        dualQuaternion->uiUnknown00.m_vec.setSelect(dot.lessZero(), negated, dualQuaternion->uiUnknown00.m_vec);

        dualQuaternion->uiUnknown10.m_vec.mul(hkVector4f::getConstant<HK_QUADREAL_INV_2>());
        dualQuaternion->uiUnknown10.m_vec.zeroComponent<3>();
        dualQuaternion->uiUnknown10.setMul(dualQuaternion->uiUnknown10, dualQuaternion->uiUnknown00);
    }

    const hkVector4f referenceOrientation = dualQuaternion->uiUnknown00.m_vec;

    for (hkUint32 i = 1; i < numTransforms; ++i)
    {
        hkMath::prefetch128(nextMatrix + 1);
        hkMath::prefetch128(nextDualQuaternion + 1);

        hkRotationf rotation;
        rotation.getColumn<0>() = nextMatrix->getColumn<0>();
        rotation.getColumn<1>() = nextMatrix->getColumn<1>();
        rotation.getColumn<2>() = nextMatrix->getColumn<2>();
        nextDualQuaternion->uiUnknown10.m_vec = nextMatrix->getColumn<3>();
        nextDualQuaternion->uiUnknown00.set(rotation);

        const hkVector4f orientation = nextDualQuaternion->uiUnknown00.m_vec;
        hkVector4f aligned;
        aligned.setMul(orientation, referenceOrientation);
        const hkSimdFloat32 dot = aligned.horizontalAdd<4>();
        hkVector4f negated;
        negated.setNeg<4>(orientation);
        nextDualQuaternion->uiUnknown00.m_vec.setSelect(dot.lessZero(), negated, orientation);

        nextDualQuaternion->uiUnknown10.m_vec.mul(hkVector4f::getConstant<HK_QUADREAL_INV_2>());
        nextDualQuaternion->uiUnknown10.m_vec.zeroComponent<3>();
        nextDualQuaternion->uiUnknown10.setMul(nextDualQuaternion->uiUnknown10, nextDualQuaternion->uiUnknown00);
        ++nextMatrix;
        ++nextDualQuaternion;
    }

    {
        hkMonitorStream& stream = *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
        if (stream.uiUnknown08 < stream.uiUnknown18)
        {
            hkMonitorStream::TimerCommand* command = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream.uiUnknown08);
            command->uiUnknown00 = "Et";
            command->uiUnknown08 = hkUint32(__rdtsc());
            stream.uiUnknown08 = reinterpret_cast<char*>(command + 1);
        }
    }
}
}   // namespace ns_hclSkinOperator_buildDualQuaternions
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
