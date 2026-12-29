// NiTCBPosKey: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "types/NiPosKey.h"

class NiAnimationKey;
class NiStream;

class NiTCBPosKey : public NiPosKey
{
public:
    static NiAnimationKey *CreateFromStream(NiStream &, unsigned int);
    void LoadBinary(NiStream &);
    static bool Insert(float, NiAnimationKey *&, unsigned int &);
    static void Interpolate(float, const NiAnimationKey *, const NiAnimationKey *, void *);
    static void InterpolateD1(float, const NiAnimationKey *, const NiAnimationKey *, void *);
    static void InterpolateD2(float, const NiAnimationKey *, const NiAnimationKey *, void *);
    static void FillDerivedVals(NiAnimationKey *, unsigned int, unsigned char);

    float m_fTension;   // 0x10
    float m_fContinuity;   // 0x14
    float m_fBias;   // 0x18
    NiPoint3 m_DS;   // 0x1c
    NiPoint3 m_DD;   // 0x28
    NiPoint3 m_A;   // 0x34
    NiPoint3 m_B;   // 0x40
};   // 0x4c
