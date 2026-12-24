// Functions of Havok/common/base/types/geometry/localframe/hkLocalFrame in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14198b910
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkSimpleLocalFrame_getNearbyFrames {
// src: rebuilt from the listing and PDB layouts; virtual names and order follow SDK Common/Base/Types/Geometry/LocalFrame/hkLocalFrame.h:46-57 and :145-154 (declarations only)
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif
class hkLocalFrame;
class hkLocalFrameCollector;
class hkLocalFrameGroup;
class hkSimpleLocalFrame;
class hkLocalFrame : public hkReferencedObject
{
public:
    virtual void getLocalTransform(hkTransformf& transform) const = 0;
    virtual void setLocalTransform(const hkTransformf& transform) = 0;
    virtual void getLocalPosition(hkVector4f& position) const;
    virtual void getNearbyFrames(hkVector4f const & target, float maxDistance, hkLocalFrameCollector & collector) const = 0;
};
class hkSimpleLocalFrame : public hkLocalFrame
{
public:
    virtual void getLocalTransform(hkTransformf& transform) const;
    virtual void setLocalTransform(const hkTransformf& transform);
    virtual void getLocalPosition(hkVector4f& position) const;
    virtual void getNearbyFrames(hkVector4f const & target, float maxDistance, hkLocalFrameCollector & collector) const;
    hkTransformf m_transform;   // 0x10
    hkArray<hkLocalFrame *,hkContainerHeapAllocator> m_children;   // 0x50
    const hkLocalFrame* m_parentFrame;   // 0x60
    const hkLocalFrameGroup* m_group;   // 0x68
    hkStringPtr m_name;   // 0x70
};
class hkLocalFrameCollector : public hkReferencedObject
{
public:
    virtual void addFrame(const hkLocalFrame* frame, float distance) = 0;
};

void hkSimpleLocalFrame::getNearbyFrames(hkVector4f const & target, float maxDistance, hkLocalFrameCollector & collector) const
{
    hkVector4f diff;
    diff.setSub(target, m_transform.getTranslation());
    float dist = diff.lengthSquared<3>().sqrt<HK_ACC_23_BIT,HK_SQRT_SET_ZERO>().getReal();
    if (!(dist > maxDistance))
        collector.addFrame(this, dist);
    if (m_children.getSize() > 0) {
        hkVector4f localTarget;
        localTarget.setTransformedInversePos(m_transform, target);
        for (int i = 0; i < m_children.getSize(); i++)
            m_children[i]->getNearbyFrames(localTarget, maxDistance, collector);
    }
}
}   // namespace ns_hkSimpleLocalFrame_getNearbyFrames
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
