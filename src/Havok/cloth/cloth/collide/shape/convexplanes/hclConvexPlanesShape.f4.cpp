// Functions of Havok/cloth/cloth/collide/shape/convexplanes/hclConvexPlanesShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141f849c0
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hclConvexPlanesShape_ctor_hclConvexPlanesShape {
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define g_vectorfConstants g_vectorfConstants_2

class hclShape : public hkReferencedObject {
public:
  hclShape(int type) : m_type(type) {}
  int m_type;
};

class hclConvexPlanesShape : public hclShape {
public:
  hclConvexPlanesShape(const hkArray<hkVector4f> &planeEquations, hkArray<hkVector4f> &vertices);

  hkArray<hkVector4f> m_planeEquations;
  hkTransformf m_localFromWorld;
  hkTransformf m_worldFromLocal;
  hkAabb m_objAabb;
  hkVector4f m_geomCentroid;
};

// src: PC_PDB_2019 0x141f849c0
hclConvexPlanesShape::hclConvexPlanesShape(const hkArray<hkVector4f> &planeEquations, hkArray<hkVector4f> &vertices)
    : hclShape(11) {
  m_planeEquations = planeEquations;
  m_objAabb.setEmpty();
  m_geomCentroid.setZero();
  for (int i = 0; i < vertices.getSize(); i++) {
    const hkVector4f &v = vertices[i];
    m_geomCentroid.add(v);
    m_objAabb.includePoint(v);
  }
  m_geomCentroid.mul(hkSimdFloat32(1.0f / hkFloat32(vertices.getSize())));
}
}   // namespace ns_hclConvexPlanesShape_ctor_hclConvexPlanesShape
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")
