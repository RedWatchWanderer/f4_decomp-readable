#pragma once
#include "f4_common.h"

struct hknpDeactivationState
{
    unsigned int m_referencePosition;
    unsigned int m_referenceOrientation;
    short m_accumVelocityDiff;
    unsigned char m_frameCounter;
    unsigned char m_numDeactivationChecks;
    unsigned char m_velocityScaleSquared[2];
};
