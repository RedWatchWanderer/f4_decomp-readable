// CombatMathUtilities.h: the shapes that the combat's path search tests a place against.
// src: PC_PDB_2019 (the type records: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "enums/BSContainer.h"
#include "BSTArray_inst.h"
#include "BSTSmallArray.h"
#include "shared/CombatFlagsT.h"
#include "NiPoint3.h"

namespace CombatMathUtilities {

class Shape
{
public:
    enum FLAGS
    {
        NEGATIVE = 1,
        MOVING,
    };

    Shape(unsigned int auiType) : usID(0), ucType(static_cast<unsigned char>(auiType)), Flags(0) {}
    bool QFlag(char aFlag) const { return Flags.Check(aFlag); }
    unsigned char QType() const { return ucType; }

    unsigned short usID;   // 0x0
    unsigned char ucType;   // 0x2
    CombatFlagsT<char> Flags;   // 0x3
};   // 0x4

template<class T> class ShapeT : public Shape
{
public:
    ShapeT() : Shape(uiShapeType) {}
    static unsigned int QShapeType() { return uiShapeType; }

protected:
    static unsigned int uiShapeType;
};

class Sphere : public ShapeT<Sphere>
{
public:
    Sphere(const NiPoint3& arCenter, float afRadius) : Center(arCenter), fRadius(afRadius) {}
    const NiPoint3& QCenter() const { return Center; }
    float QRadius() const { return fRadius; }

    NiPoint3 Center;   // 0x4
    float fRadius;   // 0x10
};   // 0x14

class GenericShape
{
public:
    GenericShape();
    const Shape& QShape() const { return *reinterpret_cast<const Shape*>(pBuffer); }
    bool QFlag(CombatFlagsT<char> aFlags) const { return QShape().QFlag(aFlags.Flags); }

    unsigned char pBuffer[160];   // 0x0
};   // 0xa0

// for every pair of shape types the function that tests them
extern bool (***pCheckIntersectionFunctionArray)(const Shape&, const Shape&);

inline bool CheckIntersection(const Shape& arShape1, const Shape& arShape2) { return pCheckIntersectionFunctionArray[arShape1.QType()][arShape2.QType()](arShape1, arShape2); }
inline bool CheckIntersection(const GenericShape& arShape1, const Shape& arShape2) { return CheckIntersection(arShape1.QShape(), arShape2); }

class ShapeCollection
{
public:
    template<class FunctorType> BSContainer::ForEachResult ForEachShape(const FunctorType& arFunctor) const { return ShapeArray.ForEach(arFunctor); }

    BSTSmallArray<GenericShape, 2> ShapeArray;   // 0x0
};   // 0x150

}   // namespace CombatMathUtilities
