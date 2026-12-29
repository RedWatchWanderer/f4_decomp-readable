// NiBoolKey: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/NiAnimationKey.h"

class NiAnimationKey;
class NiStream;

class NiBoolKey : public NiAnimationKey
{
public:
    void LoadBinary(NiStream &);
    static bool Insert(float, NiAnimationKey *&, unsigned int &);
    void SetBool(const bool);
    const bool GetBool() const;
    static bool GenInterp(float, NiBoolKey *, int, unsigned int, unsigned int &, unsigned char);
    NiBoolKey *GetKeyAt(unsigned int, unsigned char);
    static bool GenInterpDefault(float, NiBoolKey *, int, unsigned int, unsigned char);

    bool m_bBool;   // 0x4
};   // 0x8
