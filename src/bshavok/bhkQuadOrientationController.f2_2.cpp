// Functions of bshavok/bhkQuadOrientationController in the original source (src: PDB 1.10.155).
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_bhkQuadOrientationController
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/bhkICharOrientationController.h"
extern "C"
{
    extern const __declspec(align(16)) int hkVector4fComparison_maskToComparison_bhkQuadOrientationController[16 * 4];   // comparison masks
}

// @f4 0x141e169a0  bshavok/bhkQuadOrientationController.cpp:205
#pragma push_macro("HK_MASKTOCMP_F")
// Mask table of this unit's Havok build: 16 entries of four lanes, indexed by
// the comparison mask in hkVector4fComparison::set().

#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_bhkQuadOrientationController


// src: PDB 1.10.155
class bhkCharacterController;


// src: PDB 1.10.155
class bhkQuadOrientationController : public bhkICharOrientationController
{
public:
    hkVector4f SupportQueryPosA_WS[4];      // 0x10
    hkVector4f SupportQueryPosA_BS[4];      // 0x50
    hkVector4f SupportHeight[4];            // 0x90
    unsigned int SupportHeightCount[4];     // 0xd0

    // src: PC_PDB_2019 0x141e169a0
    virtual void AddToClosestSupportImpl(const hkVector4f& arPosC);
};

// Adds the world position to the support height of the closest of the four
// support query positions, in the horizontal plane.
void bhkQuadOrientationController::AddToClosestSupportImpl(const hkVector4f& arPosC)
{
    hkSimdFloat32 closestLenSqr;
    hkUint32 closestSupportIdx = 0;

    for (hkUint32 ui = 0; ui < 4; ++ui)
    {
        hkVector4f delta;
        delta.setSub(arPosC, SupportQueryPosA_WS[ui]);

        const hkSimdFloat32 diffLenSqr = delta.dot<2>(delta);
        if ( ui == 0 )
        {
            closestLenSqr = diffLenSqr;
        }
        else if ( closestLenSqr.isGreater(diffLenSqr) )
        {
            closestSupportIdx = ui;
            closestLenSqr = diffLenSqr;
        }
    }

    // A support height that still holds the reset value has not been
    // accumulated yet.
    if ( SupportHeight[closestSupportIdx].getComponent(2).getReal() == 1.17549435e-38f )
        SupportHeight[closestSupportIdx] = arPosC;
    else
        SupportHeight[closestSupportIdx].add(arPosC);

    ++SupportHeightCount[closestSupportIdx];
}
#pragma pop_macro("HK_MASKTOCMP_F")
