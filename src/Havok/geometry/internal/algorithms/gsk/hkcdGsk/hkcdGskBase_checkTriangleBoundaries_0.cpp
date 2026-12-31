#include "f4_common.h"
#include "hkPlanarPrelude.h"

class hkcdGskBase
{
protected:
    template <int Variant>
    int _checkTriangleBoundaries(const hkVector4f& a, hkVector4f* __restrict b, hkVector4f* __restrict supportOut);

private:
    hkVector4f m_checkTriangleDots;
};

// src: PC_PDB_2019 0x14150e980
template <>
int hkcdGskBase::_checkTriangleBoundaries<0>(const hkVector4f& a, hkVector4f* __restrict b, hkVector4f* __restrict)
{
    hkVector4f edge0, edge1, edge2;
    edge0.setSub(b[2], b[1]);
    edge1.setSub(b[0], b[2]);
    edge2.setSub(b[1], b[0]);

    hkVector4f support;
    support.setCross(edge0, edge1);

    hkVector4f pt0, pt1, pt2;
    pt0.setSub(a, b[1]);
    pt1.setSub(a, b[2]);
    pt2.setSub(a, b[0]);

    hkVector4f a0, a1, a2;
    a0.setCross(pt0, edge0);
    a1.setCross(pt1, edge1);
    a2.setCross(pt2, edge2);

    hkVector4f dots;
    hkVector4UtilImpl<hkFloat32>::dot3_3vs3(a0, support, a1, support, a2, support, dots);
    m_checkTriangleDots = dots;
    return dots.lessZero().getMask(hkVector4ComparisonMask::MASK_XYZ);
}
