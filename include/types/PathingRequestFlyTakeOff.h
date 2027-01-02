// PathingRequestFlyTakeOff: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "types/PathingRequestFly.h"

class BSPathingRequest;
class BSPathingStreamRead;
class BSPathingStreamWrite;

class PathingRequestFlyTakeOff : public PathingRequestFly
{
public:
    PathingRequestFlyTakeOff(const PathingRequestFlyTakeOff &);
    PathingRequestFlyTakeOff();
    PathingRequestFlyTakeOff &operator=(const PathingRequestFlyTakeOff &);
    virtual void CopyTo(BSPathingRequest *) const;
    virtual unsigned int GetType() const;
    static unsigned int GetClassType();
    virtual void Write(BSPathingStreamWrite &) const;
    virtual void Read(BSPathingStreamRead &);
};   // 0x160
