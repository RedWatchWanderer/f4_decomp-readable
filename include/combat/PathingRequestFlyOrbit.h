// PathingRequestFlyOrbit: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods, enumerations)
#pragma once
#include "f4_common.h"
#include "combat/PathingRequestFly.h"

class BSPathingRequest;
class BSPathingStreamRead;
class BSPathingStreamWrite;

class PathingRequestFlyOrbit : public PathingRequestFly
{
public:
    enum DIRECTION
    {
        DIR_BEST_FIT,
        DIR_CW,
        DIR_CCW,
    };

    PathingRequestFlyOrbit(const PathingRequestFlyOrbit &);
    PathingRequestFlyOrbit(float, DIRECTION);
    PathingRequestFlyOrbit();
    PathingRequestFlyOrbit &operator=(const PathingRequestFlyOrbit &);
    virtual void CopyTo(BSPathingRequest *) const;
    virtual unsigned int GetType() const;
    static unsigned int GetClassType();
    virtual void Write(BSPathingStreamWrite &) const;
    virtual void Read(BSPathingStreamRead &);
    float QRadius() const;
    void SetRadius(float);
    DIRECTION QDirection() const;

    float fRadius;   // 0x160
    DIRECTION eDirection;   // 0x164
};   // 0x168
