// BSLeafAnimNode: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSFadeNode.h"

class NiRTTI;
class NiStream;

class BSLeafAnimNode : public BSFadeNode
{
public:
    virtual ~BSLeafAnimNode();
    virtual const NiRTTI *GetRTTI() const;
    virtual void LoadBinary(NiStream &);
    virtual bool RegisterStreamables(NiStream &);
    virtual void SaveBinary(NiStream &);
    float GetAdjustedAmplitude() const;

    float fSqrDistanceToCamera;   // 0x1c0
    float fLeafAmplitudeRefr;   // 0x1c4
    float fLeafFrequency;   // 0x1c8
    float fRunningTime;   // 0x1cc
    float fPreviousTimer;   // 0x1d0
};   // 0x1e0
