#pragma once
#include "f4_common.h"

class BSFixedString;
class NiPoint3A;
class IMovementQueryPathFollowing { public: virtual ~IMovementQueryPathFollowing();

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const BSFixedString &QClassType();
    bool FindPointOnPath(float, NiPoint3A &, NiPoint3A &) const;
    bool FindClosestPointOnPath(const NiPoint3A &, NiPoint3A &, NiPoint3A &) const;
};
