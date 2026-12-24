// Functions of Havok/animation/animation/mapper/hkaSkeletonMapper in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141874120
namespace ns_hkaSkeletonMapper_mapPoseLocalSpace_hkQsTransformf_hkQsTransformf_hkaAnimationBinding_BlendHint {
namespace hkaAnimationBinding
{
    enum BlendHint
    {
        BLEND_HINT_NONE = 0
    };
}

class hkQsTransformf
{
public:
    long long m_translation;
    long long m_rotation;
    long long m_scale;
};

class hkaSkeletonMapper
{
public:
    void mapPoseLocalSpace(const hkQsTransformf* poseALocalSpace,
                           hkQsTransformf* poseBLocalSpaceInOut,
                           hkaAnimationBinding::BlendHint blendHint) const;
    void mapPoseLocalSpace(const hkQsTransformf* poseALocalSpace,
                           hkQsTransformf* poseBLocalSpaceInOut,
                           const short* a, const short* b,
                           hkaAnimationBinding::BlendHint blendHint,
                           const float* c, float* d) const;
};

// src: PC_PDB_2019 0x141874120
void hkaSkeletonMapper::mapPoseLocalSpace(const hkQsTransformf* poseALocalSpace,
                                          hkQsTransformf* poseBLocalSpaceInOut,
                                          hkaAnimationBinding::BlendHint blendHint) const
{
    mapPoseLocalSpace(poseALocalSpace, poseBLocalSpaceInOut,
                      (const short*)0, (const short*)0, blendHint,
                      (const float*)0, (float*)0);
}
}   // namespace ns_hkaSkeletonMapper_mapPoseLocalSpace_hkQsTransformf_hkQsTransformf_hkaAnimationBinding_BlendHint

// @f4 0x141874270
namespace ns_hkaSkeletonMapper_mapPoseLocalSpace_hkaSkeletonMapper_2 {
class hkQsTransformf {
public:
    uint8_t pad[48];
};

struct hkContainerHeapAllocator {};

template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T> {
};

class hkaAnimationBinding {
public:
    enum BlendHint {
        NORMAL = 0,
        ADDITIVE_DEPRECATED = 1,
        ADDITIVE = 2
    };
};

class hkReferencedObject {
public:
    uint8_t pad[16];
};

class hkaSkeletonMapperData {
public:
    uint8_t pad[176];
};

class hkaSkeletonMapper : public hkReferencedObject {
public:
    void mapPoseLocalSpace(
        const hkQsTransformf* poseALocalSpaceOriginal,
        hkQsTransformf* poseBLocalSpaceInOut,
        const hkArray<short, hkContainerHeapAllocator>& partitionIndicesA,
        hkaAnimationBinding::BlendHint blendHint,
        bool mapToFullPose,
        const float* weightsA,
        float* weightsBOut) const;

    hkaSkeletonMapperData m_mapping;

private:
    static void mapPoseLocalSpaceInternal(
        const hkaSkeletonMapperData& mapping,
        const hkQsTransformf* poseALocalSpaceOriginal,
        hkQsTransformf* poseBLocalSpaceInOut,
        const short* partitionIndicesA,
        const short* partitionIndicesB,
        const hkArray<short, hkContainerHeapAllocator>& partitionIndices,
        hkaAnimationBinding::BlendHint blendHint,
        bool mapToFullPose,
        const float* weightsA,
        float* weightsBOut);
};

// src: PC_PDB_2019 0x141874270
void hkaSkeletonMapper::mapPoseLocalSpace(
    const hkQsTransformf* poseALocalSpaceOriginal,
    hkQsTransformf* poseBLocalSpaceInOut,
    const hkArray<short, hkContainerHeapAllocator>& partitionIndicesA,
    hkaAnimationBinding::BlendHint blendHint,
    bool mapToFullPose,
    const float* weightsA,
    float* weightsBOut) const {
    mapPoseLocalSpaceInternal(
        m_mapping,
        poseALocalSpaceOriginal,
        poseBLocalSpaceInOut,
        nullptr,
        nullptr,
        partitionIndicesA,
        blendHint,
        mapToFullPose,
        weightsA,
        weightsBOut);
}
}   // namespace ns_hkaSkeletonMapper_mapPoseLocalSpace_hkaSkeletonMapper_2

// @f4 0x1418742f0
namespace ns_hkaSkeletonMapper_mapPose_hkaPose_hkaPose_hkaSkeletonMapper_ConstraintSource {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0xb4];
    int mb4; // +0xb4
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    void* m0; // +0x0
};

struct Object4
{
    void* m0; // +0x0
};

struct Object5
{
    void* m0; // +0x0
};

void hkaSkeletonMapper_mapPose_hkaSkeletonMapper(Object*, void*, void*, void*, int);
void hkaSkeletonMapper_mapPoseLocalSpace(Object*, void*, void*, int);
Object3* hkaPose_getSyncedPoseLocalSpace(void*);
Object2* hkaPose_getSyncedPoseModelSpace(void*, void*, void*, int);
Object5* hkaPose_accessSyncedPoseLocalSpace(void*);
Object4* hkaPose_accessSyncedPoseModelSpace(void*);

void hkaSkeletonMapper_mapPose_hkaPose_hkaPose_hkaSkeletonMapper_ConstraintSource(Object* apArg1, void* apArg2, void* apArg3, int apArg4)
{
    if (apArg1->mb4 == 0)
    {
        Object2* result = (Object2*)(hkaPose_getSyncedPoseModelSpace(apArg2, apArg2, apArg3, apArg4));
        void* value2 = result->m0;
        Object3* result2 = (Object3*)hkaPose_getSyncedPoseLocalSpace(apArg3);
        void* value4 = result2->m0;
        Object4* result3 = (Object4*)hkaPose_accessSyncedPoseModelSpace(apArg3);
        hkaSkeletonMapper_mapPose_hkaSkeletonMapper(apArg1, value2, value4, result3->m0, apArg4);
    }
    else
    {
        if (apArg1->mb4 == 1)
        {
            Object3* result5 = (Object3*)hkaPose_getSyncedPoseLocalSpace(apArg2);
            void* value8 = result5->m0;
            Object5* result6 = (Object5*)hkaPose_accessSyncedPoseLocalSpace(apArg3);
            hkaSkeletonMapper_mapPoseLocalSpace(apArg1, value8, result6->m0, 0);
        }
    }
}
}   // namespace ns_hkaSkeletonMapper_mapPose_hkaPose_hkaPose_hkaSkeletonMapper_ConstraintSource

// @f4 0x1418743a0
namespace ns_hkaSkeletonMapper_mapExtractedMotion {
struct Object;

struct Object
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
    uint8_t pad81[0x33];
    int mb4; // +0xb4
};

void hkaSkeletonMapper_setMulWithScaling(int, void*, void*, void*);

void hkaSkeletonMapper_mapExtractedMotion(Object* apArg1, void* apArg2, void* apArg3)
{
    hkaSkeletonMapper_setMulWithScaling(apArg1->mb4, apArg3, &apArg1->m80, apArg2);
}
}   // namespace ns_hkaSkeletonMapper_mapExtractedMotion

// @f4 0x1418747c0
namespace ns_hkaSkeletonMapper_combinedPoseFromAdditivePoseAndReferencePose {
void hkaSkeletonMapper_combineSparsePoseWithFullPose();

void hkaSkeletonMapper_combinedPoseFromAdditivePoseAndReferencePose(void)
{
    hkaSkeletonMapper_combineSparsePoseWithFullPose();
    return;
}
}   // namespace ns_hkaSkeletonMapper_combinedPoseFromAdditivePoseAndReferencePose

// @f4 0x1418747d0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkaSkeletonMapper_additivePoseFromCombinedPoseAndReferencePose {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2

class hkaAnimationBinding {
public:
    enum BlendHint { NORMAL = 0, ADDITIVE_DEPRECATED = 1, ADDITIVE = 2 };
};

class hkaSkeletonMapper {
public:
    static void combineSparsePoseWithFullPose(const hkQsTransformf* combinedPose, const hkQsTransformf* referencePose,
                                              const hkInt16* boneToTrackIndices, int startBoneIndex, int numBones,
                                              hkaAnimationBinding::BlendHint additiveHint, hkQsTransformf* poseOut);
    static void additivePoseFromCombinedPoseAndReferencePose(const hkQsTransformf* combinedPose,
                                                             const hkQsTransformf* referencePose,
                                                             const hkInt16* boneToTrackIndices, int startBoneIndex,
                                                             int numBones, hkaAnimationBinding::BlendHint additiveHint,
                                                             hkQsTransformf* additivePoseOut);
};

// src: PC_PDB_2019 0x1418747d0
void hkaSkeletonMapper::additivePoseFromCombinedPoseAndReferencePose(const hkQsTransformf* combinedPose,
                                                                     const hkQsTransformf* referencePose,
                                                                     const hkInt16* boneToTrackIndices,
                                                                     int startBoneIndex, int numBones,
                                                                     hkaAnimationBinding::BlendHint additiveHint,
                                                                     hkQsTransformf* additivePoseOut) {
    hkQsTransformf* inverseReference = hkAllocateStack<hkQsTransformf>(numBones);
    for (int i = 0; i < numBones; i++) {
        const hkQsTransformf& reference = referencePose[startBoneIndex + i];
        hkQsTransformf& inverse = inverseReference[i];
        hkVector4f& translation = inverse.m_translation;
        translation.setRotatedInverseDir(reference.m_rotation, reference.m_translation);
        translation.setNeg<4>(translation);
        inverse.m_rotation.setInverse(reference.m_rotation);
        inverse.m_scale.setReciprocal(reference.m_scale);
        inverse.m_scale.zeroComponent<3>();
    }
    combineSparsePoseWithFullPose(combinedPose, inverseReference, boneToTrackIndices, 0, numBones, additiveHint,
                                  additivePoseOut);
    hkDeallocateStack(inverseReference, numBones);
}
}   // namespace ns_hkaSkeletonMapper_additivePoseFromCombinedPoseAndReferencePose
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1418749d0
namespace ns_hkaSkeletonMapper_combineSparsePoseWithFullPose {
// src: PC_PDB_2019 0x1418749d0
// The animation classes below are minimal stand-ins for the types this unit
// needs; only the members and signatures used here are declared.

namespace hkaAnimationBinding
{
    enum BlendHint
    {
        BLEND_HINT_NONE = 0,
        BLEND_HINT_ADDITIVE = 1,
        BLEND_HINT_ADDITIVE_SEQUENTIAL = 2
    };
}

class hkaAdditiveAnimationUtility
{
public:
    static void applyAdditiveTransform(hkQsTransformf const& reference,
                                       hkQsTransformf const& delta,
                                       hkaAnimationBinding::BlendHint hint,
                                       hkQsTransformf& result);
};

class hkaSkeletonMapper
{
public:
    static void combineSparsePoseWithFullPose(
        hkQsTransformf const* sparsePose,
        hkQsTransformf const* fullPose,
        short const* sparsePoseBoneToTrackIndices,
        int startBoneIndex,
        int numBones,
        hkaAnimationBinding::BlendHint additiveHint,
        hkQsTransformf* sparseMulFull_sparseOut);
};

void hkaSkeletonMapper::combineSparsePoseWithFullPose(
    hkQsTransformf const* sparsePose,
    hkQsTransformf const* fullPose,
    short const* sparsePoseBoneToTrackIndices,
    int startBoneIndex,
    int numBones,
    hkaAnimationBinding::BlendHint additiveHint,
    hkQsTransformf* sparseMulFull_sparseOut)
{
    if (!sparsePoseBoneToTrackIndices)
    {
        for (int i = 0; i < numBones; ++i)
        {
            hkaAdditiveAnimationUtility::applyAdditiveTransform(
                fullPose[startBoneIndex + i], sparsePose[i], additiveHint,
                sparseMulFull_sparseOut[i]);
        }
    }
    else
    {
        hkQsTransformf trackTransform;
        for (int i = 0; i < numBones; ++i)
        {
            const short index = sparsePoseBoneToTrackIndices[i];
            if (index >= 0)
            {
                trackTransform = sparsePose[index];
                hkaAdditiveAnimationUtility::applyAdditiveTransform(
                    fullPose[i], trackTransform, additiveHint,
                    sparseMulFull_sparseOut[index]);
            }
        }
    }
}
}   // namespace ns_hkaSkeletonMapper_combineSparsePoseWithFullPose

// @f4 0x1418753e0
namespace ns_hkaSkeletonMapper_checkTransform {
// src: PC_PDB_2019 0x1418753e0
class hkaSkeletonMapperData
{
public:
    enum MappingType : int;
};

// src: PC_PDB_2019 0x1418753e0
class hkaSkeletonMapper
{
public:
    static bool checkTransform(hkaSkeletonMapperData::MappingType type, const hkQsTransformf& q);
};

extern "C" const float real_3a83126f;

// src: PC_PDB_2019 0x1418753e0
bool hkaSkeletonMapper::checkTransform(hkaSkeletonMapperData::MappingType, const hkQsTransformf& q)
{
    if (!q.getRotation().isOk(real_3a83126f))
        return false;

    if (!q.getTranslation().isOk<3>())
        return false;

    const hkQuadFloat32& scale = q.getScale().getQuad();
    const hkUint8 xyzMask = hkVector4ComparisonMask::MASK_XYZ;
    const hkUint8 ordered =
        static_cast<hkUint8>(_mm_movemask_ps(_mm_cmpord_ps(scale, scale)) & xyzMask);
    const hkBool32 scaleIsOk = ordered == xyzMask;
    return scaleIsOk;
}
}   // namespace ns_hkaSkeletonMapper_checkTransform

// @f4 0x141876ef0
namespace ns_normalize3TwoAtOnce {
// src: PC_PDB_2019 0x141876ef0
// Normalizes two vectors (xyz) with one inverse square root.
void normalize3TwoAtOnce(hkVector4f& a, hkVector4f& b)
{
	hkVector4f lenSq;
	lenSq.setAll(a.lengthSquared<3>());
	lenSq.setXYZ_W(lenSq, b.lengthSquared<3>());
	hkVector4f invLen;
	invLen.setSqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>(lenSq);
	a.mul(invLen.getComponent<0>());
	b.mul(invLen.getComponent<3>());
}
}   // namespace ns_normalize3TwoAtOnce

// @f4 0x141876f90
namespace ns_getBoneIndexFromPartition {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

int getBoneIndexFromPartition(bool mapToFullPose, int boneIndex, int partitionStartIndex, int offset)
{
    if (mapToFullPose)
        return boneIndex;
    return offset + boneIndex - partitionStartIndex;
}
}   // namespace ns_getBoneIndexFromPartition

// @f4 0x141876fb0
namespace ns_hkMath_max2_short_short {
namespace hkMath {

// Returns the larger of the two values, converted to the first argument's type.
template <typename T1, typename T2> T1 max2(T1 x, T2 y) // src: PC_PDB_2019 0x141876fb0
{
    return x > y ? x : static_cast<T1>(y);
}

template short max2<short, short>(short x, short y);

} // namespace hkMath
}   // namespace ns_hkMath_max2_short_short

// @f4 0x141876fc0
namespace ns_hkMemoryAllocator_bufAlloc_hkaSkeletonMapperData_ChainMapping {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct ChainMapping
{
    uint8_t unknown000[0x70];
};

struct hkMemoryAllocator
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void* unknown018(int& size);
};

ChainMapping* hkMemoryAllocator_bufAlloc_hkaSkeletonMapperData_ChainMapping(hkMemoryAllocator* object, int& size)
{
    int bytes = size * 0x70;
    void* memory = object->unknown018(bytes);
    size = bytes / 0x70;
    return static_cast<ChainMapping*>(memory);
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_hkaSkeletonMapperData_ChainMapping
