// Functions of Havok/animation/animation/rig/hkaPose in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418bc810
namespace ns_hkaPose_ctor_hkaPose_PoseSpace_hkaSkeleton_hkArrayBase_hkQsTransformf {
class hkaSkeleton
{
public:
    unsigned char m_pad_0000[136];
};

class hkQsTransformf
{
public:
    float m_translation[4];                                 // +0x00
    float m_rotation[4];                                    // +0x10
    float m_scale[4];                                       // +0x20
};

template <class T>
class hkArrayBase
{
public:
    T* m_data;                                              // +0x00
    int m_size;                                             // +0x08
    int m_capacityAndFlags;                                 // +0x0C
};

template <class T>
class hkArray : public hkArrayBase<T>
{
public:
    hkArray()
    {
        m_data = 0;
        m_size = 0;
        m_capacityAndFlags = static_cast<int>(0x80000000u);
    }
};

class hkaPose
{
public:
    enum PoseSpace
    {
        POSE_SPACE_LOCAL = 0,
        POSE_SPACE_MODEL = 1
    };

    hkaPose(PoseSpace space, hkaSkeleton const* skeleton, hkArrayBase<hkQsTransformf> const& pose);

private:
    void init(PoseSpace space, hkaSkeleton const* skeleton, hkArrayBase<hkQsTransformf> const& pose);

public:
    hkaSkeleton const* m_skeleton;                          // +0x00
    hkArray<hkQsTransformf> m_localPose;                    // +0x08
    hkArray<hkQsTransformf> m_modelPose;                    // +0x18
    hkArray<unsigned int> m_boneFlags;                      // +0x28
    bool m_modelInSync;                                     // +0x38
    bool m_localInSync;                                     // +0x39
    hkArray<float> m_floatSlotValues;                       // +0x40
};

// src: PC_PDB_2019 0x1418bc810
hkaPose::hkaPose(PoseSpace space, hkaSkeleton const* skeleton, hkArrayBase<hkQsTransformf> const& pose)
    : m_skeleton(skeleton)
    , m_localPose()
    , m_modelPose()
    , m_boneFlags()
    , m_floatSlotValues()
{
    init(space, skeleton, pose);
}
}   // namespace ns_hkaPose_ctor_hkaPose_PoseSpace_hkaSkeleton_hkArrayBase_hkQsTransformf

// @f4 0x1418bc870
namespace ns_hkaPose_ctor_hkaPose_PoseSpace_hkaSkeleton_hkQsTransformf_int {
template <typename T>
class hkArrayBase {
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };
    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    hkArrayBase(T* buffer, int size, int capacity) : m_data(buffer), m_size(size), m_capacityAndFlags(capacity | DONT_DEALLOCATE_FLAG) {}
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T> class hkArray : public hkArrayBase<T> {};
class hkQsTransformf { public: __m128 m_translation, m_rotation, m_scale; };
class hkaSkeleton;
class hkaPose {
public:
    enum PoseSpace { MODEL_SPACE, LOCAL_SPACE };
    hkaPose(PoseSpace space, const hkaSkeleton* skeleton, const hkQsTransformf* pose, int numBones);
private:
    void init(PoseSpace space, const hkaSkeleton* skeleton, const hkArrayBase<hkQsTransformf>& pose);
public:
    const hkaSkeleton* m_skeleton;          // 00
    hkArray<hkQsTransformf> m_localPose;    // 08
    hkArray<hkQsTransformf> m_modelPose;    // 18
    hkArray<unsigned> m_boneFlags;          // 28
    bool m_modelInSync;                     // 38
    bool m_localInSync;                     // 39
    hkArray<float> m_floatSlotValues;       // 40
};

// src: PC_PDB_2019 0x1418bc870
hkaPose::hkaPose(PoseSpace space, const hkaSkeleton* skeleton, const hkQsTransformf* pose, int numBones) : m_skeleton(skeleton) {
    hkArrayBase<hkQsTransformf> poseArray(const_cast<hkQsTransformf*>(pose), numBones, numBones);
    init(space, skeleton, poseArray);
}
}   // namespace ns_hkaPose_ctor_hkaPose_PoseSpace_hkaSkeleton_hkQsTransformf_int

// @f4 0x1418bc8f0
namespace ns_hkaPose_getSyncedPoseLocalSpace {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void hkaPose_syncLocalSpace(void*);

void* hkaPose_getSyncedPoseLocalSpace(Object* apArg1)
{
    hkaPose_syncLocalSpace(apArg1);
    return &apArg1->m8;
}
}   // namespace ns_hkaPose_getSyncedPoseLocalSpace

// @f4 0x1418bc910
namespace ns_hkaPose_getSyncedPoseModelSpace {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void hkaPose_syncModelSpace(void*);

void* hkaPose_getSyncedPoseModelSpace(Object* apArg1)
{
    hkaPose_syncModelSpace(apArg1);
    return &apArg1->m18;
}
}   // namespace ns_hkaPose_getSyncedPoseModelSpace

// @f4 0x1418bc930
namespace ns_hkaPose_setPoseLocalSpace {
class hkaBone
{
public:
    const char* m_name;
    hkBool m_lockTranslation;
};

class hkaSkeleton : public hkReferencedObject
{
public:
    const char* m_name;
    hkArray<hkInt16> m_parentIndices;
    hkArray<hkaBone> m_bones;
};

class hkaPose
{
public:
    enum
    {
        BONE_LOCAL = 2
    };

    void setPoseLocalSpace(hkArrayBase<hkQsTransformf> const& poseLocal);

private:
    const hkaSkeleton* m_skeleton;
    hkArray<hkQsTransformf> m_localPose;
    hkArray<hkQsTransformf> m_modelPose;
    hkArray<unsigned int> m_boneFlags;
    hkBool m_modelInSync;
    hkBool m_localInSync;
    hkArray<float> m_floatSlotValues;
};

// src: PC_PDB_2019 0x1418bc930
void hkaPose::setPoseLocalSpace(hkArrayBase<hkQsTransformf> const& poseLocal)
{
    const int numBones = m_skeleton->m_bones.getSize();
    hkString::memCpy16(m_localPose.begin(), poseLocal.begin(), numBones * (sizeof(hkQsTransformf) / 16));

    for (int i = 0; i < numBones; ++i)
    {
        m_boneFlags[i] = BONE_LOCAL;
    }

    m_modelInSync = false;
    m_localInSync = true;
}
}   // namespace ns_hkaPose_setPoseLocalSpace

// @f4 0x1418bc9a0
namespace ns_hkaPose_setPoseModelSpace {
class hkaBone;

class hkaSkeleton : public hkReferencedObject
{
public:
    hkStringPtr m_name;
    hkArray<short> m_parentIndices;
    hkArray<hkaBone> m_bones;
};

class hkaPose
{
public:
    void setPoseModelSpace(const hkArrayBase<hkQsTransformf>& poseModel);

private:
    enum BoneFlag { LOCAL_DIRTY = 1 };

    const hkaSkeleton* m_skeleton;
    hkArray<hkQsTransformf> m_localPose;
    hkArray<hkQsTransformf> m_modelPose;
    hkArray<unsigned int> m_boneFlags;
    hkBool m_modelInSync;
    hkBool m_localInSync;
    hkArray<float> m_floatSlotValues;
};

// src: PC_PDB_2019 0x1418bc9a0
void hkaPose::setPoseModelSpace(const hkArrayBase<hkQsTransformf>& poseModel)
{
    const hkLong numBones = m_skeleton->m_bones.getSize();
    hkString::memCpy16(m_modelPose.begin(), poseModel.begin(),
                      static_cast<int>(numBones) * (sizeof(hkQsTransformf) / 16));
    for (hkLong bone = 0; bone < numBones; ++bone) {
        m_boneFlags.begin()[bone] = LOCAL_DIRTY;
    }
    m_modelInSync = true;
    m_localInSync = false;
}
}   // namespace ns_hkaPose_setPoseModelSpace
