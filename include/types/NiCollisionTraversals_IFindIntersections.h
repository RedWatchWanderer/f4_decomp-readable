// NiCollisionTraversals::IFindIntersections: class
// src: PC_PDB_2019 (the virtual functions in the order of the table; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"

class NiNode;
class NiPick;
class NiPoint3;

namespace NiCollisionTraversals {
class IFindIntersections
{
public:
    virtual ~IFindIntersections();
    virtual bool TestApplies(NiNode *) const;
    virtual bool FindIntersections(const NiPoint3 &, const NiPoint3 &, NiPick &, NiNode *);
};
}   // namespace NiCollisionTraversals
