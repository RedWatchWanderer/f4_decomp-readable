// NiBSplineCompTransformInterpolator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiBSplineTransformInterpolator.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;

class NiBSplineCompTransformInterpolator : public NiBSplineTransformInterpolator
{
public:
    virtual ~NiBSplineCompTransformInterpolator();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    virtual bool RegisterStreamables(NiStream &);
    virtual void SaveBinary(NiStream &);
    static NiObject *CreateObject();

    float m_afCompScalars[6];   // 0x60
};   // 0x78
