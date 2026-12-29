#pragma once
#include "f4_common.h"

class NiPoint3;
class NiStream;
class NiBoundingVolume {
public:
    virtual ~NiBoundingVolume();

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static NiBoundingVolume *CreateFromStream(NiStream &);
    static bool TestIntersect(float, const NiBoundingVolume &, const NiPoint3 &, const NiBoundingVolume &, const NiPoint3 &);
    static bool FindIntersect(float, const NiBoundingVolume &, const NiPoint3 &, const NiBoundingVolume &, const NiPoint3 &, float &, NiPoint3 &, bool, NiPoint3 &, NiPoint3 &);
    static bool TestTriIntersect(float, const NiBoundingVolume &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &);
    static bool FindTriIntersect(float, const NiBoundingVolume &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, float &, NiPoint3 &, bool, NiPoint3 &, NiPoint3 &);
};
