// Functions of bshavok/bhkQuadOrientationController in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141e16eb0
namespace ns_bhkQuadOrientationController_CalculatePitchAndRollImpl {
// bhkQuadOrientationController::CalculatePitchAndRollImpl  // src: PC_PDB_2019 0x141e16eb0

extern "C" const float real_42200000;
extern "C" const float real_41400000;

class bhkCharacterController
{
public:
    char pad0[0x300];
    unsigned int uiFlags;      // 0x300
    char pad1[0x30];
    float fPitchAngle;         // 0x334
    float fRollAngle;          // 0x338
    float fPitchMult;          // 0x33c
};

class bhkQuadOrientationController
{
    // ComputeTiltUsingSupport  // src: PC_PDB_2019
    float ComputeTiltUsingSupport(bhkCharacterController& arCharCon, int indexA, int indexB,
                                  float angle, float mult, float maxAngle);
    // CalculatePitchAndRollImpl  // src: PC_PDB_2019 0x141e16eb0
    virtual void CalculatePitchAndRollImpl(bhkCharacterController& arCharCon);
};

void bhkQuadOrientationController::CalculatePitchAndRollImpl(bhkCharacterController& arCharCon)
{
    unsigned int flags = arCharCon.uiFlags;
    unsigned char pitchFlag = (unsigned char)(flags >> 25);
    bool bCharConStatic = ((flags >> 17) & 1) != 0;

    if ((pitchFlag & 1) != 0)
    {
        float fMult = arCharCon.fPitchMult;
        float fAngle = arCharCon.fPitchAngle;
        float fMaxAngle = real_42200000;
        arCharCon.fPitchAngle = ComputeTiltUsingSupport(arCharCon, 0, 1, fAngle, fMult, fMaxAngle);
    }
    else if (!bCharConStatic)
    {
        float fPitchAngle = arCharCon.fPitchAngle;
        if (fPitchAngle != 0.0f)
            arCharCon.fPitchAngle = fPitchAngle - fPitchAngle * arCharCon.fPitchMult;
    }

    unsigned char rollFlag = (unsigned char)(arCharCon.uiFlags >> 26);
    if ((rollFlag & 1) != 0)
    {
        float fMult = arCharCon.fPitchMult;
        float fAngle = arCharCon.fRollAngle;
        float fMaxAngle = real_41400000;
        arCharCon.fRollAngle = ComputeTiltUsingSupport(arCharCon, 2, 3, fAngle, fMult, fMaxAngle);
    }
    else if (!bCharConStatic)
    {
        float fRollAngle = arCharCon.fRollAngle;
        if (fRollAngle != 0.0f)
            arCharCon.fRollAngle = fRollAngle - fRollAngle * arCharCon.fPitchMult;
    }
}
}   // namespace ns_bhkQuadOrientationController_CalculatePitchAndRollImpl
