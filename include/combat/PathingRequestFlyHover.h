// PathingRequestFlyHover: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "combat/PathingRequestFly.h"
#include "NiPoint3.h"
#include "types/BSPathingGoal.h"

class BSPathingRequest;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class NiPoint3;

class PathingRequestFlyHover : public PathingRequestFly
{
public:
    PathingRequestFlyHover(const PathingRequestFlyHover &);
    PathingRequestFlyHover();
    PathingRequestFlyHover &operator=(const PathingRequestFlyHover &);
    virtual void CopyTo(BSPathingRequest *) const;
    virtual unsigned int GetType() const;
    static unsigned int GetClassType();
    virtual void Write(BSPathingStreamWrite &) const;
    virtual void Read(BSPathingStreamRead &);
    void SetHoverLocation(const NiPoint3 &);
    const NiPoint3 &QHoverLocation() const;
    void AddProspectiveGoal(const BSPathingGoal &);
    unsigned int QProspectiveGoalCount() const;
    const BSPathingGoal &QProspectiveGoal(unsigned int) const;

    NiPoint3 HoverLocation;   // 0x160
    BSTArray<BSPathingGoal, BSTArrayHeapAllocator> ProspectiveGoalsA;   // 0x170
};   // 0x188
