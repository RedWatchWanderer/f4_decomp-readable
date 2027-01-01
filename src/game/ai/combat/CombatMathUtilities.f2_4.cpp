// Functions of game/ai/combat/CombatMathUtilities in the original source (src: PDB 1.10.155).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>

// @f4 0x1408c8080  game/ai/combat/CombatMathUtilities.cpp:1141
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatMathUtilities_CalculateIntersection_SweptShape {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

// src: PC_PDB_2019 CombatFlagsT<char>
template <class T> class CombatFlagsT {
public:
    T Flags;
};

namespace CombatMathUtilities {

// src: PC_PDB_2019 CombatMathUtilities::Shape
class Shape {
public:
    unsigned short usID;
    unsigned char ucType;
    CombatFlagsT<char> Flags;
};

// src: PC_PDB_2019 CombatMathUtilities::ShapeT<T>
template <class T> class ShapeT : public Shape {
public:
    static unsigned int uiShapeType;
};

// src: PC_PDB_2019 CombatMathUtilities::Sphere
class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

// src: PC_PDB_2019 CombatMathUtilities::SweptShape<CombatMathUtilities::Sphere>
template <class T> class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T mShape;
    NiPoint3 Translation;
};

// src: PC_PDB_2019 0x1408c8080
bool CalculateIntersection(const SweptShape<Sphere>& arSweptSphere1, const SweptShape<Sphere>& arSweptSphere2, float& arfIntersection)
{
    arfIntersection = -1.0f;

    float fradiusSum = arSweptSphere1.mShape.fRadius + arSweptSphere2.mShape.fRadius;                   // src: reasoned (sum of radii)
    NiPoint3 vec = arSweptSphere2.mShape.Center - arSweptSphere1.mShape.Center;                // src: reasoned (center delta)
    NiPoint3 relativeTranslation = arSweptSphere2.Translation - arSweptSphere1.Translation;                   // src: reasoned (relative sweep)

    float fC = vec.y * vec.y + vec.x * vec.x + vec.z * vec.z - fradiusSum * fradiusSum;  // src: reasoned (quadratic c)
    if (fC < 0.0f) {
        arfIntersection = 0.0f;
    } else {
        float a = relativeTranslation.x * relativeTranslation.x + relativeTranslation.y * relativeTranslation.y + relativeTranslation.z * relativeTranslation.z;    // src: reasoned (quadratic a)
        if (a > 0.0001f) {
            float b = relativeTranslation.x * vec.x + relativeTranslation.y * vec.y + relativeTranslation.z * vec.z;        // src: reasoned (quadratic b/2)
            if (b < 0.0f) {
                float d = b * b - a * fC;                                                         // src: reasoned (discriminant)
                if (d >= 0.0f) {
                    arfIntersection = (-b - sqrtf(d)) / a;
                }
            }
        }
    }
    return arfIntersection >= 0.0f && arfIntersection <= 1.0f;
}

}
}   // namespace ns_CombatMathUtilities_CalculateIntersection_SweptShape
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1408c85f0  game/ai/combat/CombatMathUtilities.cpp:1282
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatMathUtilities_CalculateClosestPoint_Triangle {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

namespace CombatMathUtilities
{
class Triangle
{
public:
    NiPoint3 VertexArray[3];
};

inline float ClampUnit(float value)
{
    if (value > 1.0f)
        return 1.0f;
    if (value < 0.0f)
        return 0.0f;
    return value;
}

// src: PC_PDB_2019 0x1408c85f0
void CalculateClosestPoint(const Triangle& arTriangle, const NiPoint3& arPoint, NiPoint3& arClosestPoint)
{
    const NiPoint3 C = arTriangle.VertexArray[2];
    const NiPoint3 B = arTriangle.VertexArray[1];
    const NiPoint3& A = arTriangle.VertexArray[0];
    // Keep the squared lengths together and bind the first entry before its dot product.
    float lengthSq[2];
    NiPoint3 edge0 = B;
    edge0 -= A;
    float& firstLengthSq = lengthSq[0];
    firstLengthSq = edge0.Dot(edge0);

    NiPoint3 baseVec;
    baseVec.x = A.x - arPoint.x;
    baseVec.y = A.y - arPoint.y;
    baseVec.z = A.z - arPoint.z;

    NiPoint3 edge1 = C;
    edge1 -= A;
    lengthSq[1] = edge1.Dot(edge1);

    float fedgeDot = edge0.Dot(edge1);
    float fedge1VecDot = edge0.Dot(baseVec);
    float fedge2VecDot = edge1.Dot(baseVec);

    // Unnormalized barycentric coordinates along the two edges.
    float fdeterminant = firstLengthSq * lengthSq[1] - fedgeDot * fedgeDot;
    float fparam1 = fedgeDot * fedge2VecDot - lengthSq[1] * fedge1VecDot;
    float fparam2 = fedgeDot * fedge1VecDot - firstLengthSq * fedge2VecDot;

    if (fparam1 + fparam2 < fdeterminant)
    {
        if (fparam1 >= 0.0f && fparam2 >= 0.0f)
        {
            float invDet = 1.0f / fdeterminant;
            fparam1 *= invDet;
            fparam2 *= invDet;
        }
        else
        {
            bool bside = (fparam1 >= 0.0f || fparam2 < 0.0f) && (fedge1VecDot < 0.0f || fparam2 < 0.0f);
            fparam1 = bside ? ClampUnit(-fedge1VecDot / firstLengthSq) : 0.0f;
            fparam2 = bside ? 0.0f : ClampUnit(-fedge2VecDot / lengthSq[1]);
        }
    }
    else if (fparam1 < 0.0f)
    {
        bool opposite = fedgeDot + fedge1VecDot > lengthSq[1] + fedge2VecDot;
        fparam1 = opposite ? ClampUnit((fedgeDot + fedge1VecDot - lengthSq[1] - fedge2VecDot) / (firstLengthSq - 2.0f * fedgeDot + lengthSq[1])) : 0.0f;
        fparam2 = opposite ? 1.0f - fparam1 : ClampUnit(-fedge2VecDot / lengthSq[1]);
    }
    else
    {
        // Preserve the original fallback to the second edge projection.
        bool opposite = fparam2 >= 0.0f || firstLengthSq + fedge1VecDot > fedgeDot + fedge2VecDot;
        fparam1 = ClampUnit(opposite ? (lengthSq[1] + fedge2VecDot - fedgeDot - fedge1VecDot) / (firstLengthSq - 2.0f * fedgeDot + lengthSq[1]) : -fedge2VecDot / lengthSq[1]);
        fparam2 = opposite ? 1.0f - fparam1 : 0.0f;
    }

    NiPoint3 result = A + edge0 * fparam1 + edge1 * fparam2;
    arClosestPoint.x = result.x;
    arClosestPoint.y = result.y;
    arClosestPoint.z = result.z;
}

}
}   // namespace ns_CombatMathUtilities_CalculateClosestPoint_Triangle
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
