// Functions of game/ai/combat/CombatThreatMap in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiMatrix3.h"
#include "AITimeStamp.h"
#include "AITimer.h"
#include "BSPointerHandle.h"

// @f4 0x1410a6a90
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatThreat_CreateCollisionShape {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

extern const unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;
extern const unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
extern const unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Cone_uiShapeType;
extern const unsigned char CombatMathUtilities_ShapeT_uiShapeType_2;
extern const unsigned char CombatMathUtilities_ShapeT_uiShapeType_5;

namespace CombatMathUtilities {
class Shape {
public:
  unsigned short usID;
  unsigned char ucType;
  unsigned char Flags;
  Shape() {}
  Shape(const Shape &arShape) { memcpy(this, &arShape, sizeof(Shape)); }
  Shape(unsigned char aucType) : usID(0), ucType(aucType) {}
  Shape(unsigned char aucType, unsigned char aucFlags) : usID(0), ucType(aucType), Flags(aucFlags) {}
};

class Sphere : public Shape {
public:
  NiPoint3 Center;
  float fRadius;
  Sphere(const NiPoint3 &arCenter, float afRadius) : Shape(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType, 0), Center(arCenter), fRadius(afRadius) {}
};

class Capsule : public Shape {
public:
  NiPoint3 Origin;
  NiPoint3 Axis;
  float fLengthSquared;
  float fRadius;
  Capsule(const NiPoint3 &arStart, const NiPoint3 &arEnd, float afRadius)
      : Shape(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType, 0), Origin(arStart), Axis(arEnd - arStart), fLengthSquared(Axis.Dot(Axis)), fRadius(afRadius) {}
};

class Cone : public Shape {
public:
  NiPoint3 Origin;
  NiPoint3 Axis;
  float fLengthSquared;
  float fStartRadius;
  float fEndRadius;
  Cone(const NiPoint3 &arStart, const NiPoint3 &arEnd, float afStartRadius)
      : Shape(CombatMathUtilities_ShapeT_CombatMathUtilities_Cone_uiShapeType, 0), Origin(arStart), Axis(arEnd - arStart), fLengthSquared(Axis.Dot(Axis)), fStartRadius(afStartRadius) {}
  Cone &SetEndRadius(float afEndRadius) {
    fEndRadius = afEndRadius;
    return *this;
  }
};

template <class T> class SweptShape : public Shape {
public:
  T mShape;
  NiPoint3 Translation;
  SweptShape(unsigned char aucType, const T &arShape, const NiPoint3 &arTranslation)
      : Shape(aucType), mShape(arShape),
        Translation(arTranslation) {
    Flags = 0;
  }
};

class GenericShape {
public:
  Shape Header;
  char cShapeData[156];
  template <class T> GenericShape(const T &arShape) {
    memcpy_s(this, sizeof(*this), &arShape, sizeof(arShape));
  }
};

template <class T>
GenericShape CreateGenericMovingShape(const T &arShape, const NiPoint3 &arTranslation);
} // namespace CombatMathUtilities

extern float AITimer_fTimer;
extern float fCombatThreatCollisionMaximumMoveTime_uValue_str;
extern float DEG_1_CombatThreatMap;
extern const NiPoint3 NiPoint3_UNIT_Y;

class TESObjectREFR;
class CombatThreat {
  typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;
public:
  char combatObject[0x10];
  unsigned int iThreatID;
  RefHandle hThreatRef;
  NiPoint3 ThreatLocation;
  NiPoint3 ThreatAngle;
  float fRadius;
  float fDamage;
  float fLength;
  float fHeight;
  float fAngle;
  float fGravity;
  AITimeStamp fStartTimeStamp;
  AITimeStamp fEndTimeStamp;
  int Flags;
  RefHandle hOwner;
  RefHandle hTarget;
  NiPoint3 CachedLinearVelocity;
  AITimer CachedLinearVelocityTimer;

protected:
  bool CreateCollisionShape(float afStartTime, float afEndTime, CombatMathUtilities::GenericShape &arShape) const;
};

// src: PC_PDB_2019 0x1410a6a90
bool CombatThreat::CreateCollisionShape(float afStartTime, float afEndTime,
                                        CombatMathUtilities::GenericShape &arShape) const {
  using namespace CombatMathUtilities;

  float fThreatStart = fStartTimeStamp.fTimeStamp - AITimer_fTimer;
  float fThreatEnd = fEndTimeStamp.fTimeStamp - AITimer_fTimer;
  afStartTime = afStartTime > fThreatStart ? afStartTime : fThreatStart;
  afStartTime = afStartTime < fThreatEnd ? afStartTime : fThreatEnd;
  float fDuration = afEndTime - afStartTime;
  fDuration = fDuration < fThreatEnd ? fDuration : fThreatEnd;

  float fLeadTime;
  float fSpeed = CachedLinearVelocity.Dot(CachedLinearVelocity) > 0.0001f ? CachedLinearVelocity.Length() : 0.0f;
  if (fSpeed > 0.0f) {
    fLeadTime = fRadius / fSpeed;
    fLeadTime = fLeadTime < fDuration ? fLeadTime : fDuration;
    fLeadTime = fLeadTime < fCombatThreatCollisionMaximumMoveTime_uValue_str ? fLeadTime : fCombatThreatCollisionMaximumMoveTime_uValue_str;
  } else {
    fLeadTime = 0.0f;
  }
  float fOffset = fLeadTime + afStartTime;
  fDuration -= fLeadTime;
  NiPoint3 start = CachedLinearVelocity * fOffset + ThreatLocation;
  NiPoint3 threatVector = CachedLinearVelocity * fDuration;

  if (fLength > 0.0f || fHeight > 0.0f) {
    NiMatrix3 rotation;
    rotation.FromEulerAnglesZYX(ThreatAngle.z, ThreatAngle.y, ThreatAngle.x);
    NiPoint3 end = rotation * (NiPoint3_UNIT_Y * fLength) + ThreatLocation;
    if (fHeight > 0.0f) {
      arShape = fAngle > DEG_1_CombatThreatMap * 10.0f
                    ? CreateGenericMovingShape(
                          SweptShape<Cone>(CombatMathUtilities_ShapeT_uiShapeType_2,
                                           Cone(start, end, fRadius).SetEndRadius(sinf(fAngle) * fLength + fRadius),
                                           NiPoint3(0.0f, 0.0f, fHeight)),
                          threatVector)
                    : CreateGenericMovingShape(
                          SweptShape<Capsule>(CombatMathUtilities_ShapeT_uiShapeType_5, Capsule(start, end, fRadius),
                                              NiPoint3(0.0f, 0.0f, fHeight)),
                          threatVector);
    } else {
      arShape = fAngle > DEG_1_CombatThreatMap * 10.0f
                    ? CreateGenericMovingShape(Cone(start, end, fRadius).SetEndRadius(sinf(fAngle) * fLength + fRadius), threatVector)
                    : CreateGenericMovingShape(Capsule(start, end, fRadius), threatVector);
    }
  } else if (threatVector.Dot(threatVector) > 0.0001f && fAngle > 0.0f) {
    NiPoint3 end = start + threatVector;
    arShape = fAngle > DEG_1_CombatThreatMap * 10.0f
                  ? GenericShape(Cone(start, end, fRadius).SetEndRadius(sinf(fAngle) * sqrtf(threatVector.Dot(threatVector)) + fRadius))
                  : GenericShape(Capsule(start, end, fRadius));
  } else {
    arShape = CreateGenericMovingShape(Sphere(start, fRadius), threatVector);
  }
  return true;
}
}   // namespace ns_CombatThreat_CreateCollisionShape
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
