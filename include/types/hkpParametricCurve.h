// hkpParametricCurve: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkBool;
class hkTransformf;
class hkVector4f;

class hkpParametricCurve : public hkReferencedObject
{
public:
    virtual ~hkpParametricCurve();
    virtual void getPoint(float, hkVector4f &) const;
    virtual float getNearestPoint(float, const hkVector4f &, hkVector4f &) const;
    virtual void getTangent(float, hkVector4f &) const;
    virtual float getStart() const;
    virtual float getEnd() const;
    virtual float getLengthFromStart(float) const;
    virtual void getBinormal(float, hkVector4f &) const;
    virtual hkBool isClosedLoop() const;
    virtual void getPointsToDraw();
    virtual void transformPoints(const hkTransformf &);
    virtual hkpParametricCurve *clone();
};   // 0x10
