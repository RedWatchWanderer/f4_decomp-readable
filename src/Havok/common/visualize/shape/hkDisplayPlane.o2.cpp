// Functions of Havok/common/visualize/shape/hkDisplayPlane in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141aaa700
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkDisplayPlane_ctor {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkGeometry;
class hkDisplayGeometry : public hkReferencedObject {
public:
    hkDisplayGeometry(int type) : m_geometry(0), m_type(type) { m_transform.setIdentity(); }
    virtual void buildGeometry() = 0;
    hkGeometry* m_geometry;
    hkTransformf m_transform;
    int m_type;
};

class hkDisplayPlane : public hkDisplayGeometry {
public:
    hkDisplayPlane(const hkVector4f& normal, const hkVector4f& perpToNormal,
        const hkVector4f& center, const hkVector4f& extent);
    virtual void buildGeometry();
    hkVector4f m_normal;
    hkVector4f m_center;
    hkVector4f m_perpToNormal;
    hkVector4f m_extent;
};

// src: PC_PDB_2019 0x141aaa700
hkDisplayPlane::hkDisplayPlane(const hkVector4f& normal, const hkVector4f& perpToNormal,
    const hkVector4f& center, const hkVector4f& extent)
    : hkDisplayGeometry(7), m_normal(normal), m_center(center), m_perpToNormal(perpToNormal), m_extent(extent) {}

}   // namespace ns_hkDisplayPlane_ctor
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
