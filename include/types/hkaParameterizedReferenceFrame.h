// hkaParameterizedReferenceFrame: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkaDefaultAnimatedReferenceFrame.h"

class hkVector4f;

class hkaParameterizedReferenceFrame : public hkaDefaultAnimatedReferenceFrame
{
public:
    virtual ~hkaParameterizedReferenceFrame();
    virtual void getParameters(hkVector4f &) const;
    virtual float getDistanceCovered() const;
};   // 0x60
