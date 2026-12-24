// Functions of Havok/animation/animation/mapper/hkaSkeletonMapperUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <new>

// @f4 0x1419a47e0
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hkaSkeletonMapperUtils_ExtractedMotionParams_computeExtractedMotionTransforms {
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

struct hkaSkeletonMapperData { enum MappingType { HK_RAGDOLL_MAPPING, HK_RETARGETING_MAPPING }; };
struct hkaSkeletonMapperUtils {
    struct ExtractedMotionParams {
        enum ExtractedMotionMode { SKELETON_BOUNDS, MOTION_BONE, MANUAL };
        hkEnum<ExtractedMotionMode,int> m_mode;
        int m_extractedMotionBoneA, m_extractedMotionBoneB;
        float m_extractedMotionFactorA, m_extractedMotionFactorB;
        static void getPoseMinMax(const hkQsTransformf*, int, hkVector4f&, hkVector4f&);
        void computeExtractedMotionTransforms(hkaSkeletonMapperData::MappingType, const hkQsTransformf*, int,
            const hkQsTransformf*, int, hkQsTransformf&, hkQsTransformf&);
    };
};

// src: PC_PDB_2019 0x1419a47e0
void hkaSkeletonMapperUtils::ExtractedMotionParams::computeExtractedMotionTransforms(hkaSkeletonMapperData::MappingType type,
    const hkQsTransformf* poseAMS, int numBonesA, const hkQsTransformf* poseBMS, int numBonesB,
    hkQsTransformf& aMotionOut, hkQsTransformf& bMotionOut) {
    aMotionOut.setIdentity();
    bMotionOut.setIdentity();
    hkSimdFloat32 scaleAB = hkSimdFloat32::fromFloat(m_extractedMotionFactorB / m_extractedMotionFactorA);
    hkSimdFloat32 scaleBA = hkSimdFloat32::fromFloat(m_extractedMotionFactorA / m_extractedMotionFactorB);
    if (m_mode == SKELETON_BOUNDS) {
        hkVector4f aMin, aMax, bMin, bMax;
        getPoseMinMax(poseAMS, numBonesA, aMin, aMax);
        getPoseMinMax(poseBMS, numBonesB, bMin, bMax);
        aMax.sub(aMin);
        bMax.sub(bMin);
        hkSimdFloat32 lengthA = aMax.length<3>();
        hkSimdFloat32 lengthB = bMax.length<3>();
        hkVector4f av, bv, ab;
        hkSimdFloat32 ratioBA;
        av.setAll(lengthA);
        bv.setAll(lengthB);
        ab.setDiv(bv, av);
        ab.mul(scaleAB);
        ratioBA.setDiv(lengthA, lengthB);
        aMotionOut.m_scale = ab;
        ratioBA.mul(scaleBA);
        bMotionOut.m_scale.setAll(ratioBA);
    } else if (m_mode == MOTION_BONE) {
        hkSimdFloat32 lengthA = poseAMS[m_extractedMotionBoneA].m_translation.length<3>();
        hkSimdFloat32 lengthB = poseBMS[m_extractedMotionBoneB].m_translation.length<3>();
        hkVector4f av, bv, ab;
        hkSimdFloat32 ratioBA;
        av.setAll(lengthA);
        bv.setAll(lengthB);
        ab.setDiv(bv, av);
        ab.mul(scaleAB);
        ratioBA.setDiv(lengthA, lengthB);
        aMotionOut.m_scale = ab;
        ratioBA.mul(scaleBA);
        bMotionOut.m_scale.setAll(ratioBA);
    } else {
        aMotionOut.m_scale.setAll(scaleAB);
        bMotionOut.m_scale.setAll(scaleBA);
    }
}
}   // namespace ns_hkaSkeletonMapperUtils_ExtractedMotionParams_computeExtractedMotionTransforms
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x1419a4ad0
namespace ns_hkaSkeletonMapperUtils_ExtractedMotionParams_getPoseMinMax {
// static void hkaSkeletonMapperUtils::ExtractedMotionParams::getPoseMinMax(hkQsTransformf const* poseModelSpace, int numBones, hkVector4f& minOut, hkVector4f& maxOut)
// src: PC_PDB_2019 0x1419a4ad0
extern const __m128 g_vectorfConstants_33_m128_f32_0; // hkVector4f constant: HK_QUADREAL_MAX
extern const __m128 g_vectorfConstants_38_m128_f32_0; // hkVector4f constant: HK_QUADREAL_MINUS_MAX

struct hkQsTransformf_1419a4ad0
{
    __m128 m_translation;
    __m128 m_rotation;
    __m128 m_scale;
};

void hkaSkeletonMapperUtils_ExtractedMotionParams_getPoseMinMax(const hkQsTransformf_1419a4ad0* poseModelSpace, int numBones, __m128& minOut, __m128& maxOut)
{
    minOut = g_vectorfConstants_33_m128_f32_0;
    maxOut = g_vectorfConstants_38_m128_f32_0;
    for (int i = 0; i < numBones; i++)
    {
        minOut = _mm_min_ps(minOut, poseModelSpace[i].m_translation);
        maxOut = _mm_max_ps(maxOut, poseModelSpace[i].m_translation);
    }
}
}   // namespace ns_hkaSkeletonMapperUtils_ExtractedMotionParams_getPoseMinMax

// @f4 0x1419a9280
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkaSkeletonMapperUtils_computeChainLengthAndPosition {
// Bind the stock Havok math constants used in this unit.
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#undef hkSse_floatHalf
#undef hkSse_floatThree
#undef g_vectorfConstants

class hkaBone;

class hkaSkeleton : public hkReferencedObject
{
public:
    struct LocalFrameOnBone;
    struct Partition;

    hkStringPtr m_name;
    hkArray<short> m_parentIndices;
    hkArray<hkaBone> m_bones;
    hkArray<hkQsTransformf> m_referencePose;
    hkArray<float> m_referenceFloats;
    hkArray<hkStringPtr> m_floatSlots;
    hkArray<LocalFrameOnBone> m_localFrames;
    hkArray<Partition> m_partitions;
};

class hkaSkeletonMapperUtils
{
    static void computeChainLengthAndPosition(const hkaSkeleton* skeleton, const hkQsTransformf* localPose,
                                              short startBone, short endBone, float& chainLength,
                                              hkVector4f& chainPosition);
};

// src: PC_PDB_2019 0x1419a9280
void hkaSkeletonMapperUtils::computeChainLengthAndPosition(const hkaSkeleton* skeleton,
                                                          const hkQsTransformf* localPose, short startBone,
                                                          short endBone, float& chainLength,
                                                          hkVector4f& chainPosition)
{
    hkSimdFloat32 length;
    length.setZero();
    chainPosition.setZero();
    for (short bone = endBone; bone > startBone; bone = skeleton->m_parentIndices[bone]) {
        const hkQsTransformf& local = localPose[bone];
        const hkVector4f& imaginary = local.getRotation().getImag();
        const hkVector4f position = chainPosition;
        const hkSimdFloat32 real = imaginary.getComponent<3>();
        const hkSimdFloat32 dot = imaginary.dot<3>(position);
        hkVector4f cross;
        cross.setCross(imaginary, position);
        hkVector4f rotated;
        hkVector4f parallel;
        parallel.setMul(position, real * real - hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
        rotated.setMul(imaginary, dot);
        rotated.add(parallel);
        rotated.addMul(cross, real);
        chainPosition.setAdd(rotated, rotated);
        chainPosition.add(local.getTranslation());
        length.add(local.getTranslation().length<3>());
    }
    chainLength = length.getReal();
}
}   // namespace ns_hkaSkeletonMapperUtils_computeChainLengthAndPosition
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1419a93d0
namespace ns_hkaSkeletonMapperUtils_checkRotation {
class hkaSkeleton;

class hkaSkeletonMapperUtils
{
public:
	struct Params
	{
		const hkaSkeleton* m_skeletonA;
		const hkaSkeleton* m_skeletonB;
		void* m_compareNames;
		hkReal m_positionMatchTolerance;
		hkReal m_rotationMatchTolerance;
		hkUint8 m_pad20[0x44];
		int m_mappingType;
		hkUint8 m_pad68[0x18];
	};

	static bool checkRotation(const Params& params, const hkaSkeleton* skeletonA, const hkaSkeleton* skeletonB, hkInt16 boneA, hkInt16 boneB, const hkQsTransformf& aToBTransform, const hkQsTransformf& bToATransform);
};

// src: PC_PDB_2019 0x1419a93d0
bool hkaSkeletonMapperUtils::checkRotation(const Params& params, const hkaSkeleton* skeletonA, const hkaSkeleton* skeletonB, hkInt16 boneA, hkInt16 boneB, const hkQsTransformf& aToBTransform, const hkQsTransformf& bToATransform)
{
	if (params.m_mappingType != 1)
	{
		return true;
	}
	const hkReal angleA = hkMath::fabs(aToBTransform.getRotation().getAngle());
	const hkReal angleB = hkMath::fabs(bToATransform.getRotation().getAngle());
	const hkReal maxAngle = hkMath::max2(angleA, angleB);
	if (maxAngle > params.m_rotationMatchTolerance)
	{
		return false;
	}
	return true;
}
}   // namespace ns_hkaSkeletonMapperUtils_checkRotation

// @f4 0x1419a9480
namespace ns_hkaSkeletonMapperUtils_addUserMappings {
// src: PC_PDB_2019 (hkaSkeleton, 136 bytes); only the type is needed here.
class hkaSkeleton;

// src: PC_PDB_2019 (hkaSkeletonUtils)
class hkaSkeletonUtils {
public:
    typedef int (*StringCompareFunc)(const char*, const char*);
    static hkInt16 findBoneWithName(const hkaSkeleton& skeleton, const char* name, StringCompareFunc compare);
};

// src: PC_PDB_2019 (hkaSkeletonMapperData, 176 bytes)
class hkaSkeletonMapperData {
public:
    enum MappingType { HK_RAGDOLL_MAPPING, HK_RETARGETING_MAPPING };

    struct SimpleMapping {
        hkInt16 m_boneA;
        hkInt16 m_boneB;
        hkQsTransformf m_aFromBTransform;
    };

    struct PartitionMappingRange {
        int m_startMappingIndex;
        int m_numMappings;
    };

    const hkaSkeleton* m_skeletonA;
    const hkaSkeleton* m_skeletonB;
    hkArray<hkInt16> m_partitionMap;
    hkArray<PartitionMappingRange> m_simpleMappingPartitionRanges;
    hkArray<PartitionMappingRange> m_chainMappingPartitionRanges;
    hkArray<SimpleMapping> m_simpleMappings;
};

// src: PC_PDB_2019 (hkaSkeletonMapperUtils)
class hkaSkeletonMapperUtils {
public:
    struct UserMapping {
        const char* m_boneIn;
        const char* m_boneOut;
    };

    struct UserChain;

    struct Params {
        const hkaSkeleton* m_skeletonA;
        const hkaSkeleton* m_skeletonB;
        hkaSkeletonUtils::StringCompareFunc m_compareNames;
        float m_positionMatchTolerance;
        float m_rotationMatchTolerance;
        hkArray<UserMapping> m_userPartitionMappingsAtoB;
        hkArray<UserChain> m_userChains;
        hkArray<UserMapping> m_userMappingsAtoB;
        hkArray<UserMapping> m_userMappingsBtoA;
        hkBool m_autodetectPartitionMap;
        hkBool m_autodetectSimple;
        hkBool m_autodetectChains;
        hkaSkeletonMapperData::MappingType m_mappingType;
    };

private:
    static void computeMappingTransform(hkaSkeletonMapperData::MappingType type, const hkQsTransformf* poseA, hkInt16 boneA, const hkQsTransformf* poseB, hkInt16 boneB, hkQsTransformf& aFromBOut, float positionTolerance, float rotationTolerance);
    static bool checkRotation(const Params& params, const hkaSkeleton* skeletonA, const hkaSkeleton* skeletonB, hkInt16 boneA, hkInt16 boneB, const hkQsTransformf& aFromB, const hkQsTransformf& bFromA);
    static void addUserMappings(const Params& params, const hkaSkeleton* skeletonA, const hkaSkeleton* skeletonB, const hkQsTransformf* poseA, const hkQsTransformf* poseB, const hkArray<UserMapping>& userMappingsAtoB, hkaSkeletonMapperData& aToB, hkArray<hkInt16>& map_BtoA);
};

// hkArrayBase<hkaSkeletonMapperData::SimpleMapping>::_insertAt (PDB name; not bound in the symbol map).
void hkArrayBase_hkaSkeletonMapperData_SimpleMapping_insertAt(hkArrayBase<hkaSkeletonMapperData::SimpleMapping>* array, hkMemoryAllocator& alloc, int i, const hkaSkeletonMapperData::SimpleMapping& t);

// g_vectorfConstants[HK_QUADREAL_0001] and [HK_QUADREAL_1]
extern const __m128 g_vectorfConstants_32_m128_f32_0;
extern const __m128 g_vectorfConstants_3_m128_f32_0;

// File-static helpers of hkaSkeletonMapperUtils.cpp (PDB: _isBoneMapValid, _invalidBoneMapWarning,
// _updatePartitionMappingRangesAndGetIndex).
int isBoneMapValid(hkInt16 boneA, hkInt16 boneB, const hkaSkeleton* skeletonA, const hkaSkeleton* skeletonB, const hkArray<hkInt16>& partitionMap, const hkaSkeletonMapperUtils::Params& params);
void invalidBoneMapWarning(int result, const hkaSkeletonMapperUtils::UserMapping& mapping);
int updatePartitionMappingRangesAndGetIndex(hkInt16 bone, hkArray<hkaSkeletonMapperData::PartitionMappingRange>& ranges, const hkaSkeletonMapperData& data, int numMappings);

// src: PC_PDB_2019 0x1419a9480
void hkaSkeletonMapperUtils::addUserMappings(const Params& params, const hkaSkeleton* skeletonA, const hkaSkeleton* skeletonB, const hkQsTransformf* poseA, const hkQsTransformf* poseB, const hkArray<UserMapping>& userMappingsAtoB, hkaSkeletonMapperData& aToB, hkArray<hkInt16>& map_BtoA)
{
    const int numMappings = userMappingsAtoB.getSize();
    for (int i = 0; i < numMappings; i++)
    {
        const UserMapping& userMapping = userMappingsAtoB[i];
        const hkInt16 boneA = hkaSkeletonUtils::findBoneWithName(*skeletonA, userMapping.m_boneIn, params.m_compareNames);
        const hkInt16 boneB = hkaSkeletonUtils::findBoneWithName(*skeletonB, userMapping.m_boneOut, params.m_compareNames);

        int result = isBoneMapValid(boneA, boneB, skeletonA, skeletonB, aToB.m_partitionMap, params);
        if (result == 0)
        {
            hkaSkeletonMapperData::SimpleMapping simpleMapping;
            simpleMapping.m_boneA = boneA;
            simpleMapping.m_boneB = boneB;
            // hkQsTransformf::setIdentity, with the g_vectorfConstants entries the symbol map does not bind
            simpleMapping.m_aFromBTransform.m_translation.setZero();
            simpleMapping.m_aFromBTransform.m_rotation.m_vec.m_quad = g_vectorfConstants_32_m128_f32_0;
            simpleMapping.m_aFromBTransform.m_scale.m_quad = g_vectorfConstants_3_m128_f32_0;
            computeMappingTransform(params.m_mappingType, poseA, boneA, poseB, boneB, simpleMapping.m_aFromBTransform, params.m_positionMatchTolerance, 1.0f);

            int index = updatePartitionMappingRangesAndGetIndex(boneA, aToB.m_simpleMappingPartitionRanges, aToB, aToB.m_simpleMappings.getSize());
            hkArrayBase_hkaSkeletonMapperData_SimpleMapping_insertAt(&aToB.m_simpleMappings, hkContainerHeapAllocator::s_alloc, index, simpleMapping);
            map_BtoA[boneB] = boneA;

            checkRotation(params, skeletonA, skeletonB, boneA, boneB, simpleMapping.m_aFromBTransform, simpleMapping.m_aFromBTransform);
        }
        else
        {
            invalidBoneMapWarning(result, userMapping);
        }
    }
}
}   // namespace ns_hkaSkeletonMapperUtils_addUserMappings

// @f4 0x1419a9690
namespace ns_isBoneMapValid {
class hkaSkeleton : public hkReferencedObject
{
public:
    struct Partition
    {
        uint64_t uiUnknown00;      // meaning unknown
        hkInt16 startBoneIndex;    // guessed name: first bone of the partition
        hkInt16 boneCount;         // guessed name: bones in the partition

        // guessed name
        hkBool32 containsBone(hkInt16 boneIndex) const
        {
            const int boneIndexInt = boneIndex;   // widen once for both tests
            return (startBoneIndex <= boneIndexInt) & (boneIndexInt < startBoneIndex + boneCount);
        }
    };

    hkInt16 getPartitionIndexForBone(hkInt16 boneIndex) const
    {
        for (hkInt16 i = 0; i < m_partitions.getSize(); ++i)
        {
            if (m_partitions[i].containsBone(boneIndex))
            {
                return i;
            }
        }
        return -1;
    }

    hkStringPtr m_name;
    hkArray<short> m_parentIndices;
    uint64_t uiUnknown28;   // m_bones (hkArray), not used here
    uint64_t uiUnknown30;
    uint64_t uiUnknown38;   // m_referencePose (hkArray), not used here
    uint64_t uiUnknown40;
    uint64_t uiUnknown48;   // m_referenceFloats (hkArray), not used here
    uint64_t uiUnknown50;
    uint64_t uiUnknown58;   // m_floatSlots (hkArray), not used here
    uint64_t uiUnknown60;
    uint64_t uiUnknown68;   // m_localFrames (hkArray), not used here
    uint64_t uiUnknown70;
    hkArray<Partition> m_partitions;
};

class hkaSkeletonMapperUtils
{
public:
    struct Params   // guessed name
    {
        uint64_t uiUnknown00;   // meaning unknown
        uint64_t uiUnknown08;   // meaning unknown
        uint64_t uiUnknown10;   // meaning unknown
        uint64_t uiUnknown18;   // meaning unknown
        uint64_t uiUnknown20;   // meaning unknown
        uint64_t uiUnknown28;   // meaning unknown
        uint64_t uiUnknown30;   // meaning unknown
        uint64_t uiUnknown38;   // meaning unknown
        uint64_t uiUnknown40;   // meaning unknown
        uint64_t uiUnknown48;   // meaning unknown
        uint64_t uiUnknown50;   // meaning unknown
        uint64_t uiUnknown58;   // meaning unknown
        uint32_t uiUnknown60;   // meaning unknown
        int iCheckPartitions;   // guessed name: 0 skips the partition test
    };
};

// src: PC_PDB_2019 0x1419a9690
int _isBoneMapValid(hkInt16 boneA, hkInt16 boneB, const hkaSkeleton& skeletonA, const hkaSkeleton& skeletonB,
    const hkArray<hkInt16>& aToBPartitionMap, const hkaSkeletonMapperUtils::Params& params)
{
    if (boneA == -1 || boneB == -1)
    {
        return 1;
    }
    if (params.iCheckPartitions == 0 || skeletonA.m_partitions.getSize() == 0)
    {
        return 0;
    }
    int partitionA = skeletonA.getPartitionIndexForBone(boneA);
    int partitionB = skeletonB.getPartitionIndexForBone(boneB);
    if (partitionA == -1 || partitionB == -1)
    {
        return 2;
    }
    if (aToBPartitionMap[partitionA] != partitionB)
    {
        return 3;
    }
    return 0;
}
}   // namespace ns_isBoneMapValid

// @f4 0x1419a97f0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_updatePartitionMappingRangesAndGetIndexInternal {
// updatePartitionMappingRangesAndGetIndexInternal: _updatePartitionMappingRangesAndGetIndexInternal  // src: Havok 2014.1.0 SDK, hkaAnimation.lib
// (hkaSkeletonMapperUtils.obj; its symbol and variable records). File-static in the original unit; the shared map does
// not name it, so it goes under its placeholder with external linkage.
// Written after the Havok 2014.1.0 SDK (Animation/Animation/Mapper/hkaSkeletonMapperData.h).
// Makes room for one more mapping in a partition: returns the mapping index it gets and shifts the start of every
// later partition that holds mappings.
#define HK_DISABLE_MATH_CONSTRUCTORS   // this unit's own setting; the shared header asks such a unit to define it first

// src: Havok 2014.1.0 SDK, Animation/Animation/Mapper/hkaSkeletonMapperData.h (the members this file uses); a private
// stand-in until include/ has the class
class hkaSkeletonMapperData
{
	public:
		struct PartitionMappingRange
		{
			int m_startMappingIndex;
			int m_numMappings;
		};

		hkUint8 unknown000[0x10];
		hkArray<hkInt16> m_partitionMap;
};

// src: Havok 2014.1.0 SDK, hkaAnimation.lib (hkaSkeletonMapperUtils.obj): hkaSkeletonMapperUtils.cpp is not shipped;
// the body follows its debug build (statement order, blocks, calls and variable names)
int updatePartitionMappingRangesAndGetIndexInternal( int partitionIndexA, hkArray<hkaSkeletonMapperData::PartitionMappingRange>& partitionMappingRanges, hkaSkeletonMapperData& aToB, const int numMappings )
{
	const int numPartitions = aToB.m_partitionMap.getSize();

	hkaSkeletonMapperData::PartitionMappingRange& partitionMappingRange = partitionMappingRanges[partitionIndexA];
	int mappingIndex = -1;

	if ( partitionMappingRange.m_startMappingIndex != -1 )
	{
		mappingIndex = partitionMappingRange.m_startMappingIndex + partitionMappingRange.m_numMappings;

		for ( int i = partitionIndexA + 1; i < numPartitions; i++ )
		{
			if ( partitionMappingRanges[i].m_startMappingIndex != -1 )
			{
				partitionMappingRanges[i].m_startMappingIndex++;
			}
		}
	}
	else
	{
		for ( int i = partitionIndexA + 1; i < numPartitions; i++ )
		{
			if ( partitionMappingRanges[i].m_startMappingIndex != -1 )
			{
				if ( mappingIndex == -1 )
				{
					mappingIndex = partitionMappingRanges[i].m_startMappingIndex;
				}

				partitionMappingRanges[i].m_startMappingIndex++;
			}
		}

		if ( mappingIndex == -1 )
		{
			mappingIndex = numMappings;
		}

		partitionMappingRange.m_startMappingIndex = mappingIndex;
	}

	partitionMappingRange.m_numMappings++;

	return mappingIndex;
}
}   // namespace ns_updatePartitionMappingRangesAndGetIndexInternal
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1419a98c0
namespace ns_updatePartitionMappingRangesAndGetIndex {
struct hkaSkeletonPartition {
    void* m_name;
    int16_t m_startBoneIndex;
    int16_t m_numBones;
    int32_t m_pad0c;
};

struct hkaSkeleton {
    unsigned char pad00[0x78];
    hkaSkeletonPartition* m_partitions;
    int32_t m_numPartitions;
};

struct hkaSkeletonMapperData {
    hkaSkeleton* m_skeletonA;
    unsigned char pad08[0x9c];
    int32_t m_mappingType;
};

int updatePartitionMappingRangesAndGetIndexInternal(int partitionIndex, void* partitionMappingRanges, hkaSkeletonMapperData* aToB, int numMappings);

// src: PC_PDB_2019 0x1419a98c0
int _updatePartitionMappingRangesAndGetIndex(int16_t boneA, void* partitionMappingRanges, hkaSkeletonMapperData* aToB, int numMappings)
{
    hkaSkeleton* skeletonA = aToB->m_skeletonA;
    int32_t count = skeletonA->m_numPartitions;
    int16_t index = 0;

    if (count > 0) {
        hkaSkeletonPartition* partitions = skeletonA->m_partitions;
        int32_t bone = boneA;
        do {
            hkaSkeletonPartition& partition = partitions[index];
            int32_t start = partition.m_startBoneIndex;
            int32_t end = start + partition.m_numBones;
            if ((bone < end) & (start <= bone))
                goto found;
            ++index;
        } while (index < count);
    }
    index = -1;
found:
    int partitionIndex = index;
    if (aToB->m_mappingType != 0 && partitionIndex != -1)
        return updatePartitionMappingRangesAndGetIndexInternal(partitionIndex, partitionMappingRanges, aToB, numMappings);
    return numMappings;
}
}   // namespace ns_updatePartitionMappingRangesAndGetIndex

// @f4 0x1419a9980
namespace ns_invalidBoneMapWarning {
extern uint8_t string_12[];
extern uint8_t string_1622[];
extern void hkError_messageWarning(uint64_t, uint64_t, uint64_t, uint64_t);
extern void hkErrStream_ctor(uint64_t, uint64_t, uint64_t);
extern void hkErrStream_dtor(uint64_t);
extern uint64_t hkOstream_operator_shl_hkOStream_2(uint64_t, uint64_t);

void invalidBoneMapWarning(int argument1,uint64_t *argument2)
{
  uint64_t value1;
  uint8_t buffer228 [32];
  uint8_t buffer208 [512];

  if (argument1 == 1) {
    hkErrStream_ctor((uint64_t)(buffer228), (uint64_t)(buffer208), (uint64_t)(0x200));
    value1 = hkOstream_operator_shl_hkOStream_2((uint64_t)(buffer228), (uint64_t)("Couldn\'t find bones for mapping ("));
    value1 = hkOstream_operator_shl_hkOStream_2((uint64_t)(value1), (uint64_t)(*argument2));
    value1 = hkOstream_operator_shl_hkOStream_2((uint64_t)(value1), (uint64_t)(string_1622));
    value1 = hkOstream_operator_shl_hkOStream_2((uint64_t)(value1), (uint64_t)(argument2[1]));
    hkOstream_operator_shl_hkOStream_2((uint64_t)(value1), (uint64_t)(string_12));
    value1 = 0x8f;
  }
  else if (argument1 == 2) {
    hkErrStream_ctor((uint64_t)(buffer228), (uint64_t)(buffer208), (uint64_t)(0x200));
    value1 = hkOstream_operator_shl_hkOStream_2((uint64_t)(buffer228), (uint64_t)("Couldn\'t find partitions corresponding to the bones for mapping ("));
    value1 = hkOstream_operator_shl_hkOStream_2((uint64_t)(value1), (uint64_t)(*argument2));
    value1 = hkOstream_operator_shl_hkOStream_2((uint64_t)(value1), (uint64_t)(string_1622));
    value1 = hkOstream_operator_shl_hkOStream_2((uint64_t)(value1), (uint64_t)(argument2[1]));
    hkOstream_operator_shl_hkOStream_2((uint64_t)(value1), (uint64_t)(string_12));
    value1 = 0x93;
  }
  else {
    hkErrStream_ctor((uint64_t)(buffer228), (uint64_t)(buffer208), (uint64_t)(0x200));
    value1 = hkOstream_operator_shl_hkOStream_2((uint64_t)(buffer228), (uint64_t)("The bone mapping ("));
    value1 = hkOstream_operator_shl_hkOStream_2((uint64_t)(value1), (uint64_t)(*argument2));
    value1 = hkOstream_operator_shl_hkOStream_2((uint64_t)(value1), (uint64_t)(string_1622));
    value1 = hkOstream_operator_shl_hkOStream_2((uint64_t)(value1), (uint64_t)(argument2[1]));
    hkOstream_operator_shl_hkOStream_2((uint64_t)(value1), (uint64_t)(") is incorrect as the partitions to which they belong conflicts with the partition map"));
    value1 = 0x97;
  }
  hkError_messageWarning((uint64_t)(0xabba1c64), (uint64_t)(buffer208), (uint64_t)("Mapper\\hkaSkeletonMapperUtils.cpp"), (uint64_t)(value1));
  hkErrStream_dtor((uint64_t)(buffer228));
  return;
}
}   // namespace ns_invalidBoneMapWarning

// @f4 0x1419a9ae0
namespace ns_getBoneRange {
void getBoneRange(int argument1,int64_t argument2,int argument3,int *argument4,int *argument5)
{
  int value1;

  if ((argument3 == 0) || (*(int *)(argument2 + 0x80) == 0)) {
    *argument4 = 0;
    *argument5 = *(int *)(argument2 + 0x30);
    return;
  }
  value1 = (int)*(short *)(*(int64_t *)(argument2 + 0x78) + 8 + (int64_t)argument1 * 0x10);
  *argument4 = value1;
  *argument5 = *(short *)(*(int64_t *)(argument2 + 0x78) + 10 + (int64_t)argument1 * 0x10) + value1;
  return;
}
}   // namespace ns_getBoneRange

// @f4 0x1419a9b30
namespace ns_isBoneWithinRange {
template <class T>
struct SkeletonArray {
    T* data;
    int size;
    int capacityAndFlags;
};

class hkaBone;
class hkQsTransform;

class hkaSkeleton : public hkReferencedObject {
public:
    struct Partition {
        const char* name;
        short startBoneIndex;
        short numBones;
    };

    struct LocalFrameOnBone;
    const char* name;
    SkeletonArray<short> parentIndices;
    SkeletonArray<hkaBone> bones;
    SkeletonArray<hkQsTransform> referencePose;
    SkeletonArray<float> referenceFloats;
    SkeletonArray<const char*> floatSlots;
    SkeletonArray<LocalFrameOnBone> localFrames;
    SkeletonArray<Partition> partitions;
};

// src: PC_PDB_2019 0x1419a9b30
bool _isBoneWithinRange(int partitionIndex, const hkaSkeleton* skeleton, int mappingType, short boneIndex) {
    if (!mappingType || !skeleton->partitions.size)
        return true;

    const int bone = boneIndex;
    const hkaSkeleton::Partition& partition = skeleton->partitions.data[partitionIndex];
    const int first = partition.startBoneIndex;
    const int end = first + partition.numBones;
    const int beforeEnd = bone < end ? 1 : 0;
    const int atOrAfterStart = first <= bone ? 1 : 0;
    return (beforeEnd & atOrAfterStart) ? true : false;
}
}   // namespace ns_isBoneWithinRange

// @f4 0x1419a9b80
namespace ns_hkArrayUtil_construct_Match {
// src: PC_PDB_2019 (Match), 8 bytes
struct Match {
    uint8_t m_data[8];
};

namespace hkTrait {
// src: PC_PDB_2019 (hkTrait::TraitBool<b>)
template <bool b>
struct TraitBool {
};
}

template <class T>
struct TraitValue {
    enum { value = 0 };
};

// src: PC_PDB_2019 (hkArrayUtil), static members
struct hkArrayUtil {
    template <class T>
    static void construct(T* t, int n, hkTrait::TraitBool<TraitValue<T>::value>);
};

template <class T>
void hkArrayUtil::construct(T* t, int n, hkTrait::TraitBool<TraitValue<T>::value>)
{
}

// src: PC_PDB_2019 0x1419a9b80
template void hkArrayUtil::construct<Match>(Match* t, int n, hkTrait::TraitBool<false>);
}   // namespace ns_hkArrayUtil_construct_Match

// @f4 0x1419a9b90
namespace ns_hkArrayUtil_constructWithArray_hkaSkeletonMapperData_ChainMapping {
class hkVector4f
{
public:
    hkVector4f() {}
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

class hkQuaternionf
{
public:
    hkVector4f m_vec;
};

class hkQsTransformf
{
public:
    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;
};

struct hkaSkeletonMapperData
{
    struct ChainMapping
    {
        short m_startBoneA;
        short m_endBoneA;
        short m_startBoneB;
        short m_endBoneB;
        hkQsTransformf m_startAFromBTransform;
        hkQsTransformf m_endAFromBTransform;
    };
};

namespace hkTrait
{
template <bool B>
struct TraitBool
{
};
}

class hkArrayUtil
{
public:
    template <typename T>
    static void constructWithArray(T* t, int n, const T* tcopy, hkTrait::TraitBool<true>);
};

// src: PC_PDB_2019 0x1419a9b90
// The plain-data overload: copies n elements by assignment.
template <typename T>
void hkArrayUtil::constructWithArray(T* t, int n, const T* tcopy, hkTrait::TraitBool<true>)
{
    for (int i = 0; i < n; ++i)
    {
        t[i] = tcopy[i];
    }
}

template void hkArrayUtil::constructWithArray<hkaSkeletonMapperData::ChainMapping>(
    hkaSkeletonMapperData::ChainMapping* t, int n, const hkaSkeletonMapperData::ChainMapping* tcopy, hkTrait::TraitBool<true>);
}   // namespace ns_hkArrayUtil_constructWithArray_hkaSkeletonMapperData_ChainMapping

// @f4 0x1419a9c30
namespace ns_hkArrayUtil_constructWithArray_hkaSkeletonMapperData_SimpleMapping {
struct hkQsTransform {
    __m128 m_translation;  // 00
    __m128 m_rotation;     // 10
    __m128 m_scale;        // 20

    hkQsTransform& operator=(const hkQsTransform& other)
    {
        m_translation = other.m_translation;
        m_rotation = other.m_rotation;
        m_scale = other.m_scale;
        return *this;
    }
};

struct SimpleMapping_1419a9c30 {
    short m_boneA;                               // 00
    short m_boneB;                               // 02
    hkQsTransform m_aFromBTransform;   // 10

    SimpleMapping_1419a9c30& operator=(const SimpleMapping_1419a9c30& other)
    {
        m_boneA = other.m_boneA;
        m_boneB = other.m_boneB;
        m_aFromBTransform = other.m_aFromBTransform;
        return *this;
    }
};

// src: PC_PDB_2019 0x1419a9c30 (hkArrayUtil::constructWithArray<hkaSkeletonMapperData::SimpleMapping>)
// Copy-constructs n mappings at t from tcopy.
void hkArrayUtil_constructWithArray_hkaSkeletonMapperData_SimpleMapping(SimpleMapping_1419a9c30* t, int n, const SimpleMapping_1419a9c30* tcopy)
{
    for (int i = 0; i < n; i++) {
        t[i] = tcopy[i];
    }
}
}   // namespace ns_hkArrayUtil_constructWithArray_hkaSkeletonMapperData_SimpleMapping

// @f4 0x1419a9c80
namespace ns_hkArrayUtil_constructWithArray_hkaSkeletonMapperUtils_UserChain {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and hkArrayUtil.inl,
// Common/Base/Types/Traits/hkTraitIsPod.h
// src: PC_PDB_2019 0x1419a9c80 (hkArrayUtil::constructWithArray<hkaSkeletonMapperUtils::UserChain>)
// src: PDB 1.10.155 (the size of hkaSkeletonMapperUtils::UserChain)
class hkaSkeletonMapperUtils
{
public:
    struct UserChain
    {
        uint8_t unknown000[0x10];
    };
};

namespace hkTrait
{
    template <bool B>
    struct TraitBool
    {
    };

    typedef TraitBool<false> TypeIsClass;
}

struct hkArrayUtil
{
    template <typename T>
    static void constructWithArray(T* t, int n, const T* tcopy, hkTrait::TypeIsClass)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T(tcopy[i]);
        }
    }
};

template void hkArrayUtil::constructWithArray<hkaSkeletonMapperUtils::UserChain>(
    hkaSkeletonMapperUtils::UserChain* t, int n, const hkaSkeletonMapperUtils::UserChain* tcopy, hkTrait::TypeIsClass);
}   // namespace ns_hkArrayUtil_constructWithArray_hkaSkeletonMapperUtils_UserChain

// @f4 0x1419a9cb0
namespace ns_hkArrayUtil_constructWithArray_hkaSkeletonMapperUtils_UserMapping {
struct Elem
{
    Elem() {}
    Elem(const Elem& o) : a(o.a), b(o.b) {}
    uint64_t a;
    uint64_t b;
};

void hkArrayUtil_constructWithArray_hkaSkeletonMapperUtils_UserMapping(Elem* dst, int n, const Elem* src)
{
    for (int i = 0; i < n; i++)
        ::new (dst + i) Elem(src[i]);
}
}   // namespace ns_hkArrayUtil_constructWithArray_hkaSkeletonMapperUtils_UserMapping

// @f4 0x1419a9ce0
namespace ns_hkArrayUtil_constructWithCopy_hkaSkeletonMapperData_ChainMapping {
struct hkaSkeletonMapperData
{
    struct ChainMapping
    {
        hkInt16 m_startBoneA;
        hkInt16 m_endBoneA;
        hkInt16 m_startBoneB;
        hkInt16 m_endBoneB;
        hkQsTransformf m_startAFromBTransform;
        hkQsTransformf m_endAFromBTransform;
    };
};

void hkArrayUtil_constructWithCopy_hkaSkeletonMapperData_ChainMapping(hkaSkeletonMapperData::ChainMapping* t, int n, const hkaSkeletonMapperData::ChainMapping& tcopy)
{
    for (int i = 0; i < n; ++i)
        t[i] = tcopy;
}
}   // namespace ns_hkArrayUtil_constructWithCopy_hkaSkeletonMapperData_ChainMapping

// @f4 0x1419a9d70
namespace ns_hkArrayUtil_constructWithCopy_hkaSkeletonMapperUtils {
// src: PC_PDB_2019 0x1419a9d70
// hkArrayUtil::constructWithCopy<hkaSkeletonMapperData::PartitionMappingRange>
// Copies one element value into each of the n slots.

namespace hkTrait
{

template <int N>
struct TraitBool
{
};

}   // namespace hkTrait

class hkaSkeletonMapperData
{
public:
	struct PartitionMappingRange
	{
		int m_startMappingIndex;   // 0x0
		int m_numMappings;        // 0x4
	};
};

struct hkArrayUtil
{
	template <class T>
	static void constructWithCopy(T* t, int n, T const& tcopy, hkTrait::TraitBool<1>);
};

template <class T>
void hkArrayUtil::constructWithCopy(T* t, int n, T const& tcopy, hkTrait::TraitBool<1>)
{
	for (int i = 0; i < n; ++i)
	{
		t[i] = tcopy;
	}
}

template void hkArrayUtil::constructWithCopy<hkaSkeletonMapperData::PartitionMappingRange>(hkaSkeletonMapperData::PartitionMappingRange* t, int n, hkaSkeletonMapperData::PartitionMappingRange const& tcopy, hkTrait::TraitBool<1>);
}   // namespace ns_hkArrayUtil_constructWithCopy_hkaSkeletonMapperUtils

// @f4 0x1419a9da0
namespace ns_hkArrayUtil_destruct_Match {
namespace hkaSkeletonMapperUtils {
// src: PC_PDB_2019 (hkaSkeletonMapperUtils::UserMapping), 16 bytes
struct UserMapping {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkaSkeletonMapperUtils::UserChain), 16 bytes
struct UserChain {
    uint8_t m_data[16];
};
}

namespace hkTrait {
// src: PC_PDB_2019 (hkTrait::TraitBool<b>)
template <bool b>
struct TraitBool {
};
}

template <class T>
struct TraitValue {
    enum { value = 0 };
};

// src: PC_PDB_2019 (hkArrayUtil), static members
struct hkArrayUtil {
    template <class T>
    static void destruct(T* t, int n, hkTrait::TraitBool<TraitValue<T>::value>);
};

template <class T>
void hkArrayUtil::destruct(T* t, int n, hkTrait::TraitBool<TraitValue<T>::value>)
{
}

// src: PC_PDB_2019 0x1419a9da0
template void hkArrayUtil::destruct<hkaSkeletonMapperUtils::UserMapping>(hkaSkeletonMapperUtils::UserMapping* t, int n, hkTrait::TraitBool<false>);
}   // namespace ns_hkArrayUtil_destruct_Match

// @f4 0x1419a9db0
namespace ns_hkArrayUtil_destruct_hkaSkeletonMapperUtils_UserChain {
namespace hkaSkeletonMapperUtils {
// src: PC_PDB_2019 (hkaSkeletonMapperUtils::UserChain), 16 bytes
struct UserChain {
    uint8_t m_data[16];
};
}

namespace hkTrait {
// src: PC_PDB_2019 (hkTrait::TraitBool<b>)
template <bool b>
struct TraitBool {
};
}

template <class T>
struct TraitValue {
    enum { value = 0 };
};

// src: PC_PDB_2019 (hkArrayUtil), static members
struct hkArrayUtil {
    template <class T>
    static void destruct(T* t, int n, hkTrait::TraitBool<TraitValue<T>::value>);
};

template <class T>
void hkArrayUtil::destruct(T* t, int n, hkTrait::TraitBool<TraitValue<T>::value>)
{
}

// src: PC_PDB_2019 0x1419a9db0
template void hkArrayUtil::destruct<hkaSkeletonMapperUtils::UserChain>(hkaSkeletonMapperUtils::UserChain* t, int n, hkTrait::TraitBool<false>);
}   // namespace ns_hkArrayUtil_destruct_hkaSkeletonMapperUtils_UserChain

// @f4 0x1419a9dc0
namespace ns_hkArrayUtil_destruct_hkaSkeletonMapperUtils_UserMapping {
// The duplicate entry of hkArrayUtil::destruct<hkaSkeletonMapperUtils::UserMapping>:
// the real decorated name belongs to 0x1419a9da0, so this copy keeps its own name.
// src: PC_PDB_2019 0x1419a9dc0
extern "C" void hkArrayUtil_destruct_hkaSkeletonMapperUtils_UserMapping()
{
}
}   // namespace ns_hkArrayUtil_destruct_hkaSkeletonMapperUtils_UserMapping
