// src: PC_PDB_2019 0x141ff4720
extern "C" {
    extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_hkcdPlanarGeometryPredicates[16 * 4];
    extern __declspec(align(16)) const long long hkVector4dComparison_maskToComparison_hkcdPlanarGeometryPredicates[4 * 2];
}
#define hkVector4dComparison_maskToComparison_hkcdPlanarGeometry hkVector4dComparison_maskToComparison_hkcdPlanarGeometryPredicates
#define g_vectorfConstants g_vectorfConstants_2
#define g_vectordConstants g_vectordConstants_2
#include "hkPlanarPrelude.h"

// src: PC_PDB_2019 0x141ff4720
void __cdecl hkcdPlanarGeometryPredicates::computeIntersectionDeterminants(
    const Plane (&planes)[3],
    hkSimdInt<256>* detX,
    hkSimdInt<256>* detY,
    hkSimdInt<256>* detZ,
    hkSimdInt<256>* detW)
{
    hkInt64Vector4 iNrmA, iNrmB, iNrmC;
    planes[0].getExactNormal(iNrmA);
    planes[1].getExactNormal(iNrmB);
    planes[2].getExactNormal(iNrmC);

    hkInt128Vector4 nAB; nAB.setCross(iNrmA, iNrmB);
    hkInt128Vector4 nBC; nBC.setCross(iNrmB, iNrmC);
    hkInt128Vector4 nCA; nCA.setCross(iNrmC, iNrmA);

    hkSimdInt<128> iOffA, iOffB, iOffC;
    planes[0].getExactOffset(iOffA);
    planes[1].getExactOffset(iOffB);
    planes[2].getExactOffset(iOffC);

    if ( detX )
    {
        hkSimdInt<256> d;
        d.setMul(iOffA, nBC.m_x);
        d.addMul(iOffB, nCA.m_x);
        d.addMul(iOffC, nAB.m_x);
        detX->setNeg(d);
    }
    if ( detY )
    {
        hkSimdInt<256> d;
        d.setMul(iOffA, nBC.m_y);
        d.addMul(iOffB, nCA.m_y);
        d.addMul(iOffC, nAB.m_y);
        detY->setNeg(d);
    }
    if ( detZ )
    {
        hkSimdInt<256> d;
        d.setMul(iOffA, nBC.m_z);
        d.addMul(iOffB, nCA.m_z);
        d.addMul(iOffC, nAB.m_z);
        detZ->setNeg(d);
    }
    if ( detW )
    {
        *detW = nBC.dot<3>(iNrmA);
    }
}
