// Functions of Havok/physics/physics/collide/shape/composite/heightfield/hknpMinMaxQuadTree in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x1417c2e10
#pragma push_macro("g_vectorfConstants")
namespace ns_hknpMinMaxQuadTree_init {
#define g_vectorfConstants g_vectorfConstants_2

class hknpMinMaxQuadTree {
public:
  struct MinMaxLevel {
    hkArray<unsigned> m_minMaxData;
    unsigned short m_xRes, m_zRes;
  };
  hkArray<MinMaxLevel> m_coarseTreeData;
  hkVector4f m_offset;
  float m_multiplier, m_invMultiplier;
  void init(int, int, const hkSimdFloat32 &, const hkSimdFloat32 &);
};

// src: PC_PDB_2019 0x1417c2e10
void hknpMinMaxQuadTree::init(int sizeX, int sizeZ,
                              const hkSimdFloat32 &minHeight,
                              const hkSimdFloat32 &maxHeight) {
  m_coarseTreeData.clear();
  sizeX /= 2;
  sizeZ /= 2;
  int levels = 1;
  for (unsigned n = hkMath::max2(sizeX, sizeZ) - 1; n; n >>= 1)
    ++levels;
  m_coarseTreeData.reserveExactly(levels);
  for (int i = 0; i < levels; ++i) {
    MinMaxLevel &level = m_coarseTreeData.expandOne();
    level.m_xRes = (hkUint16)sizeX;
    level.m_zRes = (hkUint16)sizeZ;
    level.m_minMaxData.setSize(sizeX * sizeZ * 4);
    sizeX = (sizeX + 1) / 2;
    sizeZ = (sizeZ + 1) / 2;
  }
  hkSimdFloat32 lo = minHeight - hkSimdFloat32::getConstant<HK_QUADREAL_EPS>();
  hkSimdFloat32 hi = maxHeight + hkSimdFloat32::getConstant<HK_QUADREAL_EPS>();
  m_offset.setAll(lo);
  hkSimdFloat32 unit;
  unit.setFromFloat(1.0f / 65535.0f);
  m_multiplier = (unit * (hi - lo)).getReal();
  m_invMultiplier = 1.0f / m_multiplier;
}
}   // namespace ns_hknpMinMaxQuadTree_init
#pragma pop_macro("g_vectorfConstants")
