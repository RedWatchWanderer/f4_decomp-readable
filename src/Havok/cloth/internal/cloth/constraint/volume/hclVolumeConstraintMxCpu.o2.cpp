// Functions of Havok/cloth/internal/cloth/constraint/volume/hclVolumeConstraintMxCpu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141f91670
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hclVolumeConstraintMx_extractFrameRotation {
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#undef g_vectorfConstants
#undef hkSse_floatThree
#undef hkSse_floatHalf

extern const hkFloat32 real_34000000;

class hclVolumeConstraintMx
{
protected:
    void _extractFrameRotation(hkTransformf& frame, hkMatrix3f& deformation, hkMatrix3f& eigenvectors) const;
};

// src: PC_PDB_2019 0x141f91670
void hclVolumeConstraintMx::_extractFrameRotation(hkTransformf& frame, hkMatrix3f& deformation,
                                                 hkMatrix3f& eigenvectors) const
{
    const hkVector4f regularization = hkVector4f::getConstant<HK_QUADREAL_EPS>();
    hkMatrix3f deformationTranspose = deformation;
    deformationTranspose.transpose();

    hkMatrix3f gram;
    gram.setMul(deformationTranspose, deformation);

    hkVector4f eigenvalues;
    gram.diagonalizeSymmetricWarmStart(eigenvectors, eigenvalues, 20, real_34000000);
    eigenvalues.setAbs(eigenvalues);

    hkVector4f singularValues;
    singularValues.setSqrt(eigenvalues);
    singularValues.add(regularization);

    hkVector4f diagonalX = singularValues;
    hkVector4f diagonalY = singularValues;
    hkVector4f diagonalZ = singularValues;
    diagonalX.mul(hkVector4f::getConstant<HK_QUADREAL_1000>());
    diagonalY.mul(hkVector4f::getConstant<HK_QUADREAL_0100>());
    diagonalZ.mul(hkVector4f::getConstant<HK_QUADREAL_0010>());

    hkMatrix3f diagonal;
    diagonal.setCols(diagonalX, diagonalY, diagonalZ);

    hkMatrix3f eigenvectorsTranspose = eigenvectors;
    eigenvectorsTranspose.transpose();

    hkMatrix3f stretch;
    stretch.setMul(diagonal, eigenvectorsTranspose);
    stretch.setMul(eigenvectors, stretch);
    stretch.invertSymmetric();

    hkRotationf rotation;
    rotation.setMul(deformation, stretch);
    frame.setRotation(rotation);
}
}   // namespace ns_hclVolumeConstraintMx_extractFrameRotation
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
