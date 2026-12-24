// Functions of Havok/animation/animation/rig/hkaPose in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1418bca10
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkaPose_syncLocalSpace {
#define HK_DISABLE_MATH_CONSTRUCTORS


extern const hkQuadFloat32 hkMath_hkSse_floatTwo; // 2.0f in each lane
extern const hkQuadFloat32 g_vectorfConstants_18_m128_f32_0; // 0.5f in each lane

static __forceinline hkQuadFloat32 reciprocal(const hkQuadFloat32& scale)
{
    const hkQuadFloat32 estimate = _mm_rcp_ps(scale);
    const hkQuadFloat32 scaledEstimate = _mm_mul_ps(scale, estimate);
    const hkQuadFloat32 correction = _mm_sub_ps(hkMath_hkSse_floatTwo, scaledEstimate);
    return _mm_mul_ps(estimate, correction);
}

static __forceinline void invertTransform(hkQsTransformf& inverse, const hkQsTransformf& transform)
{
    inverse.m_translation.setRotatedInverseDir(transform.m_rotation, transform.m_translation);
    inverse.m_translation.setNeg<4>(inverse.m_translation);
    inverse.m_rotation.setInverse(transform.m_rotation);
    inverse.m_scale.m_quad = reciprocal(transform.m_scale.m_quad);
    inverse.m_scale.zeroComponent<3>();
}

static __forceinline void rotateDirection(hkVector4f& result, const hkQuaternionf& rotation, const hkVector4f& direction)
{
    const hkSimdFloat32 real = rotation.m_vec.getComponent<3>();
    const hkSimdFloat32 realTerm = real * real - hkSimdFloat32::convert(g_vectorfConstants_18_m128_f32_0);
    hkVector4f rotated;
    rotated.setMul(direction, realTerm);
    const hkSimdFloat32 imaginaryDot = rotation.getImag().dot<3>(direction);
    rotated.addMul(rotation.getImag(), imaginaryDot);
    hkVector4f cross;
    cross.setCross(rotation.getImag(), direction);
    rotated.addMul(cross, real);
    result.setAdd(rotated, rotated);
}

static __forceinline void multiplyTransforms(hkQsTransformf& result, const hkQsTransformf& a, const hkQsTransformf& b)
{
    hkVector4f extraTranslation;
    rotateDirection(extraTranslation, a.m_rotation, b.m_translation);
    result.m_translation.setAdd(a.m_translation, extraTranslation);
    result.m_rotation.setMul(a.m_rotation, b.m_rotation);
    result.m_scale.setMul(a.m_scale, b.m_scale);
}

static __forceinline void setRelativeTransform(hkQsTransformf& result, const hkQsTransformf& parent, const hkQsTransformf& child)
{
    hkQsTransformf inverse;
    invertTransform(inverse, parent);
    multiplyTransforms(result, inverse, child);
}


class hkaBone;

class hkaSkeleton : public hkReferencedObject
{
public:
    hkStringPtr m_name;
    hkArray<hkInt16> m_parentIndices;
    hkArray<hkaBone> m_bones;
};

class hkaPose
{
public:
    void syncLocalSpace() const;

private:
    enum BoneFlag { LOCAL_DIRTY = 1, MODEL_DIRTY = 2 };

    const hkaSkeleton* m_skeleton;
    mutable hkArray<hkQsTransformf> m_localPose;
    mutable hkArray<hkQsTransformf> m_modelPose;
    mutable hkArray<hkUint32> m_boneFlags;
    mutable hkBool m_modelInSync;
    mutable hkBool m_localInSync;
    mutable hkArray<hkFloat32> m_floatSlotValues;

    const hkQsTransformf& calculateBoneModelSpace(int bone) const;
    const hkQsTransformf& getBoneModelSpace(int bone) const
    {
        return !(m_boneFlags[bone] & MODEL_DIRTY) ? m_modelPose[bone] : calculateBoneModelSpace(bone);
    }
};

// src: PC_PDB_2019 0x1418bca10
void hkaPose::syncLocalSpace() const
{
    if (m_localInSync) {
        return;
    }

    const int numBones = m_skeleton->m_bones.getSize();
    for (int bone = 0; bone < numBones; ++bone) {
        if (m_boneFlags[bone] & LOCAL_DIRTY) {
            const hkQsTransformf& model = m_modelPose[bone];
            const hkInt16 parent = m_skeleton->m_parentIndices[bone];
            if (parent != -1) {
                const hkQsTransformf& parentModel = getBoneModelSpace(parent);
                setRelativeTransform(m_localPose[bone], parentModel, model);
            } else {
                m_localPose[bone] = model;
            }
            m_boneFlags[bone] &= ~LOCAL_DIRTY;
        }
    }

    m_localInSync = true;
}
}   // namespace ns_hkaPose_syncLocalSpace
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1418bccc0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkaPose_syncModelSpace {
#define HK_DISABLE_MATH_CONSTRUCTORS


extern const hkQuadFloat32 hkMath_hkSse_floatTwo; // 2.0f in each lane
extern const hkQuadFloat32 g_vectorfConstants_18_m128_f32_0; // 0.5f in each lane

static __forceinline hkQuadFloat32 reciprocal(const hkQuadFloat32& scale)
{
    const hkQuadFloat32 estimate = _mm_rcp_ps(scale);
    const hkQuadFloat32 scaledEstimate = _mm_mul_ps(scale, estimate);
    const hkQuadFloat32 correction = _mm_sub_ps(hkMath_hkSse_floatTwo, scaledEstimate);
    return _mm_mul_ps(estimate, correction);
}

static __forceinline void invertTransform(hkQsTransformf& inverse, const hkQsTransformf& transform)
{
    inverse.m_translation.setRotatedInverseDir(transform.m_rotation, transform.m_translation);
    inverse.m_translation.setNeg<4>(inverse.m_translation);
    inverse.m_rotation.setInverse(transform.m_rotation);
    inverse.m_scale.m_quad = reciprocal(transform.m_scale.m_quad);
    inverse.m_scale.zeroComponent<3>();
}

static __forceinline void rotateDirection(hkVector4f& result, const hkQuaternionf& rotation, const hkVector4f& direction)
{
    const hkSimdFloat32 real = rotation.m_vec.getComponent<3>();
    const hkSimdFloat32 realTerm = real * real - hkSimdFloat32::convert(g_vectorfConstants_18_m128_f32_0);
    hkVector4f rotated;
    rotated.setMul(direction, realTerm);
    const hkSimdFloat32 imaginaryDot = rotation.getImag().dot<3>(direction);
    rotated.addMul(rotation.getImag(), imaginaryDot);
    hkVector4f cross;
    cross.setCross(rotation.getImag(), direction);
    rotated.addMul(cross, real);
    result.setAdd(rotated, rotated);
}

static __forceinline void multiplyTransforms(hkQsTransformf& result, const hkQsTransformf& a, const hkQsTransformf& b)
{
    hkVector4f extraTranslation;
    rotateDirection(extraTranslation, a.m_rotation, b.m_translation);
    result.m_translation.setAdd(a.m_translation, extraTranslation);
    result.m_rotation.setMul(a.m_rotation, b.m_rotation);
    result.m_scale.setMul(a.m_scale, b.m_scale);
}

static __forceinline void setRelativeTransform(hkQsTransformf& result, const hkQsTransformf& parent, const hkQsTransformf& child)
{
    hkQsTransformf inverse;
    invertTransform(inverse, parent);
    multiplyTransforms(result, inverse, child);
}


class hkaBone;

class hkaSkeleton : public hkReferencedObject
{
public:
    hkStringPtr m_name;
    hkArray<hkInt16> m_parentIndices;
    hkArray<hkaBone> m_bones;
};

class hkaPose
{
public:
    void syncLocalSpace() const;
    void syncModelSpace() const;

private:
    enum BoneFlag { LOCAL_DIRTY = 1, MODEL_DIRTY = 2, INTERNAL_FLAG1 = 8 };

    const hkaSkeleton* m_skeleton;
    mutable hkArray<hkQsTransformf> m_localPose;
    mutable hkArray<hkQsTransformf> m_modelPose;
    mutable hkArray<hkUint32> m_boneFlags;
    mutable hkBool m_modelInSync;
    mutable hkBool m_localInSync;
    mutable hkArray<hkFloat32> m_floatSlotValues;

    const hkQsTransformf& calculateBoneModelSpace(int bone) const;
    const hkQsTransformf& getBoneModelSpace(int bone) const
    {
        return !(m_boneFlags[bone] & MODEL_DIRTY) ? m_modelPose[bone] : calculateBoneModelSpace(bone);
    }
};

// src: PC_PDB_2019 0x1418bccc0
void hkaPose::syncModelSpace() const
{
    if (m_modelInSync) {
        return;
    }
    const int numBones = m_skeleton->m_bones.getSize();
    for (int bone = 0; bone < numBones; ++bone) {
        if (m_boneFlags[bone] & MODEL_DIRTY) {
            const hkQsTransformf& local = m_localPose[bone];
            const hkInt16 parent = m_skeleton->m_parentIndices[bone];
            if (parent != -1) {
                m_modelPose[bone].setMul(m_modelPose[parent], local);
            } else {
                m_modelPose[bone] = local;
            }
            m_boneFlags[bone] &= ~MODEL_DIRTY;
        }
    }
    m_modelInSync = true;
}
}   // namespace ns_hkaPose_syncModelSpace
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1418bce80
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkaPose_accessBoneLocalSpace {
#define HK_DISABLE_MATH_CONSTRUCTORS
class hkaBone;
class hkaSkeleton : public hkReferencedObject {
public:
  hkStringPtr m_name;
  hkArray<short> m_parentIndices;
  hkArray<hkaBone> m_bones;
};
// src: Havok 2014.1 hkaPose.h:30 (layout PC_PDB_2019); helpers hkaPose.inl:29-175, HK_FORCE_INLINE = __forceinline (hkaPose.h:97,101,230-240)
class hkaPose {
public:
  hkQsTransformf &accessBoneLocalSpace(int boneIdx);
  __forceinline const hkQsTransformf &getBoneModelSpace(int boneIdx) const;
  __forceinline const hkQsTransformf &getBoneLocalSpace(int boneIdx) const;
private:
  typedef hkUint32 hkaPoseFlag;
  const hkaSkeleton *m_skeleton;
  mutable hkArray<hkQsTransformf> m_localPose;
  mutable hkArray<hkQsTransformf> m_modelPose;
  mutable hkArray<hkaPoseFlag> m_boneFlags;
  mutable hkBool m_modelInSync;
  mutable hkBool m_localInSync;
  hkArray<float> m_floatSlotValues;
  enum {
    F_BONE_LOCAL_DIRTY = 0x1,
    F_BONE_MODEL_DIRTY = 0x2,
    F_BONE_INTERNAL_FLAG1 = 0x4
  };
  __forceinline int isFlagOn(int boneIdx, hkaPoseFlag enumToCheck) const;
  __forceinline void setFlag(int boneIdx, hkaPoseFlag enumToCheck) const;
  __forceinline void clearFlag(int boneIdx, hkaPoseFlag enumToCheck) const;
  __forceinline int isFlagOnExplicit(hkaPoseFlag flag, hkaPoseFlag enumToCheck) const;
  __forceinline void setFlagExplicit(hkaPoseFlag &flag, hkaPoseFlag enumToCheck) const;
  __forceinline void clearFlagExplicit(hkaPoseFlag &flag, hkaPoseFlag enumToCheck) const;
  __forceinline void makeAllChildrenLocalSpace(int boneIdx) const;
  const hkQsTransformf &calculateBoneModelSpace(int boneIdx) const;
};

int hkaPose::isFlagOn(int boneIdx, hkaPoseFlag enumToCheck) const {
  return m_boneFlags[boneIdx] & enumToCheck;
}
void hkaPose::setFlag(int boneIdx, hkaPoseFlag enumToCheck) const {
  m_boneFlags[boneIdx] |= enumToCheck;
}
void hkaPose::clearFlag(int boneIdx, hkaPoseFlag enumToCheck) const {
  m_boneFlags[boneIdx] &= static_cast<hkaPoseFlag>(~enumToCheck);
}
int hkaPose::isFlagOnExplicit(hkaPoseFlag flag, hkaPoseFlag enumToCheck) const {
  return flag & enumToCheck;
}
void hkaPose::setFlagExplicit(hkaPoseFlag &flag, hkaPoseFlag enumToCheck) const {
  flag |= enumToCheck;
}
void hkaPose::clearFlagExplicit(hkaPoseFlag &flag, hkaPoseFlag enumToCheck) const {
  flag &= static_cast<hkaPoseFlag>(~enumToCheck);
}

const hkQsTransformf &hkaPose::getBoneModelSpace(int boneIdx) const {
  if (!isFlagOn(boneIdx, F_BONE_MODEL_DIRTY)) {
    return m_modelPose[boneIdx];
  } else {
    return calculateBoneModelSpace(boneIdx);
  }
}

const hkQsTransformf &hkaPose::getBoneLocalSpace(int boneIdx) const {
  if (!isFlagOn(boneIdx, F_BONE_LOCAL_DIRTY)) {
    return m_localPose[boneIdx];
  } else {
    const hkQsTransformf &modelFromBone = m_modelPose[boneIdx];
    const hkInt16 parentIdx = m_skeleton->m_parentIndices[boneIdx];
    if (parentIdx != -1) {
      const hkQsTransformf &modelFromParent = getBoneModelSpace(parentIdx);
      m_localPose[boneIdx].setMulInverseMul(modelFromParent, modelFromBone);
    } else {
      m_localPose[boneIdx] = modelFromBone;
    }
    clearFlag(boneIdx, F_BONE_LOCAL_DIRTY);
    return m_localPose[boneIdx];
  }
}

void hkaPose::makeAllChildrenLocalSpace(int boneIdx) const {
  const int numBones = m_skeleton->m_bones.getSize();
  setFlag(boneIdx, F_BONE_INTERNAL_FLAG1);
  {
    for (int i = boneIdx + 1; i < numBones; ++i) {
      const hkInt16 parentId = m_skeleton->m_parentIndices[i];
      if (parentId != -1 && isFlagOn(parentId, F_BONE_INTERNAL_FLAG1)) {
        getBoneLocalSpace(i);
        setFlag(i, F_BONE_INTERNAL_FLAG1);
        m_modelInSync = false;
      }
    }
  }
  {
    for (int i = boneIdx + 1; i < numBones; ++i) {
      hkaPoseFlag f = m_boneFlags[i];
      if (isFlagOnExplicit(f, F_BONE_INTERNAL_FLAG1)) {
        setFlagExplicit(f, F_BONE_MODEL_DIRTY);
        clearFlagExplicit(f, F_BONE_INTERNAL_FLAG1);
        m_boneFlags[i] = f;
      }
    }
  }
}

// src: PC_PDB_2019 0x1418bce80 (hkaPose.cpp); body per the Havok 2014 prebuilt hkaAnimation release object
hkQsTransformf &hkaPose::accessBoneLocalSpace(int boneIdx) {
  makeAllChildrenLocalSpace(boneIdx);
  getBoneLocalSpace(boneIdx);
  m_boneFlags[boneIdx] = F_BONE_MODEL_DIRTY;
  m_modelInSync = false;
  return m_localPose[boneIdx];
}
}   // namespace ns_hkaPose_accessBoneLocalSpace
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1418bd380
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkaPose_accessBoneModelSpace {
#define HK_DISABLE_MATH_CONSTRUCTORS
class hkaBone;
// src: RTTI class name and sibling pose layout.
class hkaSkeleton : public hkReferencedObject {
public:
  hkStringPtr m_name;
  hkArray<short> m_parentIndices;
  hkArray<hkaBone> m_bones;
};
// src: PC_PDB_2019 0x1418bd380
class hkaPose {
  enum BoneFlag { LocalDirty = 1, ModelDirty = 2, Descendant = 4 };
  const hkaSkeleton *m_skeleton;
  mutable hkArray<hkQsTransformf> m_localPose, m_modelPose;
  mutable hkArray<unsigned> m_boneFlags;
  mutable hkBool m_modelInSync, m_localInSync;
  hkArray<float> m_floatSlotValues;
  // src: PC_PDB_2019 0x1418bdd50
  const hkQsTransformf &calculateBoneModelSpace(int boneIdx) const;
  // src: Havok 2014.1 hkaPose.inl:86
  __forceinline const hkQsTransformf &getBoneModelSpace(int boneIdx) const {
    if (!(m_boneFlags[boneIdx] & ModelDirty))
      return m_modelPose[boneIdx];
    return calculateBoneModelSpace(boneIdx);
  }
  // src: Havok 2014.1 hkaPose.inl:99
  __forceinline const hkQsTransformf &getBoneLocalSpace(int boneIdx) const {
    if (!(m_boneFlags[boneIdx] & LocalDirty))
      return m_localPose[boneIdx];
    const hkQsTransformf &modelFromBone = m_modelPose[boneIdx];
    const short parentIdx = m_skeleton->m_parentIndices[boneIdx];
    if (parentIdx != -1) {
      const hkQsTransformf &modelFromParent = getBoneModelSpace(parentIdx);
      m_localPose[boneIdx].setMulInverseMul(modelFromParent, modelFromBone);
    } else {
      m_localPose[boneIdx] = modelFromBone;
    }
    m_boneFlags[boneIdx] &= ~unsigned(LocalDirty);
    return m_localPose[boneIdx];
  }
  // src: Havok 2014.1 hkaPose.inl:134
  __forceinline void makeAllChildrenLocalSpace(int boneIdx) const {
    const int numBones = m_skeleton->m_bones.getSize();
    m_boneFlags[boneIdx] |= Descendant;
    for (int i = boneIdx + 1; i < numBones; ++i) {
      const short parentId = m_skeleton->m_parentIndices[i];
      if (parentId != -1 && (m_boneFlags[parentId] & Descendant)) {
        getBoneLocalSpace(i);
        m_boneFlags[i] |= Descendant;
        m_modelInSync = false;
      }
    }
    for (int i = boneIdx + 1; i < numBones; ++i) {
      unsigned f = m_boneFlags[i];
      if (f & Descendant) {
        f |= ModelDirty;
        f &= ~unsigned(Descendant);
        m_boneFlags[i] = f;
      }
    }
  }
  // src: Havok 2014.1 hkaPose.inl:172
  __forceinline void makeFirstChildrenModelSpace(int boneIdx) const {
    const int numBones = m_skeleton->m_bones.getSize();
    for (int i = boneIdx + 1; i < numBones; ++i) {
      const short parentId = m_skeleton->m_parentIndices[i];
      if (parentId == boneIdx) {
        getBoneModelSpace(i);
        m_boneFlags[i] = LocalDirty;
        m_localInSync = false;
      }
    }
  }

public:
  enum PropagateOrNot { DONT_PROPAGATE, PROPAGATE };
  hkQsTransformf &accessBoneModelSpace(int boneIdx, PropagateOrNot propagateOrNot);
};
// src: PC_PDB_2019 0x1418bd380
hkQsTransformf &hkaPose::accessBoneModelSpace(int boneIdx, PropagateOrNot propagateOrNot) {
  if (!propagateOrNot)
    makeFirstChildrenModelSpace(boneIdx);
  else
    makeAllChildrenLocalSpace(boneIdx);
  getBoneModelSpace(boneIdx);
  m_boneFlags[boneIdx] = LocalDirty;
  m_localInSync = false;
  return m_modelPose[boneIdx];
}
}   // namespace ns_hkaPose_accessBoneModelSpace
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1418bdd50
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkaPose_calculateBoneModelSpace {
#define HK_DISABLE_MATH_CONSTRUCTORS


extern const hkQuadFloat32 hkMath_hkSse_floatTwo; // 2.0f in each lane
extern const hkQuadFloat32 g_vectorfConstants_18_m128_f32_0; // 0.5f in each lane

static __forceinline hkQuadFloat32 reciprocal(const hkQuadFloat32& scale)
{
    const hkQuadFloat32 estimate = _mm_rcp_ps(scale);
    const hkQuadFloat32 scaledEstimate = _mm_mul_ps(scale, estimate);
    const hkQuadFloat32 correction = _mm_sub_ps(hkMath_hkSse_floatTwo, scaledEstimate);
    return _mm_mul_ps(estimate, correction);
}

static __forceinline void invertTransform(hkQsTransformf& inverse, const hkQsTransformf& transform)
{
    inverse.m_translation.setRotatedInverseDir(transform.m_rotation, transform.m_translation);
    inverse.m_translation.setNeg<4>(inverse.m_translation);
    inverse.m_rotation.setInverse(transform.m_rotation);
    inverse.m_scale.m_quad = reciprocal(transform.m_scale.m_quad);
    inverse.m_scale.zeroComponent<3>();
}

static __forceinline void rotateDirection(hkVector4f& result, const hkQuaternionf& rotation, const hkVector4f& direction)
{
    const hkSimdFloat32 real = rotation.m_vec.getComponent<3>();
    const hkSimdFloat32 realTerm = real * real - hkSimdFloat32::convert(g_vectorfConstants_18_m128_f32_0);
    hkVector4f rotated;
    rotated.setMul(direction, realTerm);
    const hkSimdFloat32 imaginaryDot = rotation.getImag().dot<3>(direction);
    rotated.addMul(rotation.getImag(), imaginaryDot);
    hkVector4f cross;
    cross.setCross(rotation.getImag(), direction);
    rotated.addMul(cross, real);
    result.setAdd(rotated, rotated);
}

static __forceinline void multiplyTransforms(hkQsTransformf& result, const hkQsTransformf& a, const hkQsTransformf& b)
{
    hkVector4f extraTranslation;
    rotateDirection(extraTranslation, a.m_rotation, b.m_translation);
    result.m_translation.setAdd(a.m_translation, extraTranslation);
    result.m_rotation.setMul(a.m_rotation, b.m_rotation);
    result.m_scale.setMul(a.m_scale, b.m_scale);
}

static __forceinline void setRelativeTransform(hkQsTransformf& result, const hkQsTransformf& parent, const hkQsTransformf& child)
{
    hkQsTransformf inverse;
    invertTransform(inverse, parent);
    multiplyTransforms(result, inverse, child);
}


class hkaBone;

class hkaSkeleton : public hkReferencedObject
{
public:
    hkStringPtr m_name;
    hkArray<hkInt16> m_parentIndices;
    hkArray<hkaBone> m_bones;
};

class hkaPose
{
public:
    void syncLocalSpace() const;
    void syncModelSpace() const;

private:
    enum BoneFlag { LOCAL_DIRTY = 1, MODEL_DIRTY = 2, INTERNAL_FLAG1 = 8 };

    const hkaSkeleton* m_skeleton;
    mutable hkArray<hkQsTransformf> m_localPose;
    mutable hkArray<hkQsTransformf> m_modelPose;
    mutable hkArray<hkUint32> m_boneFlags;
    mutable hkBool m_modelInSync;
    mutable hkBool m_localInSync;
    mutable hkArray<hkFloat32> m_floatSlotValues;

    const hkQsTransformf& calculateBoneModelSpace(int bone) const;
    const hkQsTransformf& getBoneModelSpace(int bone) const
    {
        return !(m_boneFlags[bone] & MODEL_DIRTY) ? m_modelPose[bone] : calculateBoneModelSpace(bone);
    }
};

// src: PC_PDB_2019 0x1418bdd50
const hkQsTransformf& hkaPose::calculateBoneModelSpace(int theBoneIdx) const
{
    int rootIdx = theBoneIdx;
    while (m_boneFlags[rootIdx] & MODEL_DIRTY) {
        const hkInt16 parentIdx = m_skeleton->m_parentIndices[rootIdx];
        if (parentIdx == -1) {
            m_modelPose[rootIdx] = m_localPose[rootIdx];
            m_boneFlags[rootIdx] &= ~MODEL_DIRTY;
            break;
        }
        m_boneFlags[rootIdx] |= INTERNAL_FLAG1;
        rootIdx = parentIdx;
    }
    for (int bone = rootIdx + 1; bone <= theBoneIdx; ++bone) {
        if (m_boneFlags[bone] & INTERNAL_FLAG1) {
            const hkInt16 parentIdx = m_skeleton->m_parentIndices[bone];
            m_modelPose[bone].setMul(m_modelPose[parentIdx], m_localPose[bone]);
            m_boneFlags[bone] &= ~(MODEL_DIRTY | INTERNAL_FLAG1);
        }
    }
    return m_modelPose[theBoneIdx];
}
}   // namespace ns_hkaPose_calculateBoneModelSpace
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
