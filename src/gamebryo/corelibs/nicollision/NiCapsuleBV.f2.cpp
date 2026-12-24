// Functions of gamebryo/corelibs/nicollision/NiCapsuleBV in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x141becf90
namespace ns_NiCapsuleBV_CapsuleSphereTestIntersect {
struct Point
{
    float x;
    float y;
    float z;

    Point operator-(const Point& other) const
    {
        Point difference = {x - other.x, y - other.y, z - other.z};
        return difference;
    }

    Point operator*(float scale) const
    {
        Point scaled = {x * scale, y * scale, z * scale};
        return scaled;
    }

    bool operator==(const Point& other) const
    {
        return x == other.x && y == other.y && z == other.z;
    }
};

struct Segment
{
    Point start;
    Point direction;
};

struct CapsuleGeometry
{
    Segment axis;
    float radius;
};

struct CollisionCapsule
{
    const CapsuleGeometry& Geometry() const
    {
        const size_t geometryOffset = 0x24;
        return *reinterpret_cast<const CapsuleGeometry*>(reinterpret_cast<const unsigned char*>(this) + geometryOffset);
    }
};

struct CollisionSphere
{
    const void* dispatch;
    Point center;
    float radius;
};

extern Point NiPoint3_ZERO;

float NiSqrDistance_Compute_NiPoint3_NiSegment(const Point& point, const Segment& segment, float& segmentTime);
float NiSqrDistance_Compute_NiSegment(const Segment& moving, const Segment& target, float& movingTime, float& targetTime);

bool NiCapsuleBV_CapsuleSphereTestIntersect(float fraction, const CollisionCapsule* capsule, const Point* start,
                   const CollisionSphere* sphere, const Point* end)
{
    const Point delta = *end - *start;
    float movingTime;
    float targetTime;
    float distanceSquared;
    if (delta == NiPoint3_ZERO)
    {
        distanceSquared = NiSqrDistance_Compute_NiPoint3_NiSegment(sphere->center, capsule->Geometry().axis, movingTime);
    }
    else
    {
        const Segment path = {sphere->center, delta * fraction};
        distanceSquared = NiSqrDistance_Compute_NiSegment(path, capsule->Geometry().axis, movingTime, targetTime);
    }

    const float radius = capsule->Geometry().radius + sphere->radius;
    return radius * radius >= distanceSquared;
}
}   // namespace ns_NiCapsuleBV_CapsuleSphereTestIntersect

// @f4 0x141bed080
namespace ns_NiCapsuleBV_CapsuleCapsuleTestIntersect {
class NiPoint3 {
public:
    float x,y,z;
    NiPoint3() {}
    NiPoint3(float a,float b,float c):x(a),y(b),z(c){}
    NiPoint3(const NiPoint3& v):x(v.x),y(v.y),z(v.z){}
    NiPoint3& operator=(const NiPoint3& v){x=v.x;y=v.y;z=v.z;return *this;}
    NiPoint3 operator-(const NiPoint3& v)const{return NiPoint3(x-v.x,y-v.y,z-v.z);}
    NiPoint3 operator*(float s)const{return NiPoint3(x*s,y*s,z*s);}
    bool operator==(const NiPoint3& v)const{return x==v.x && y==v.y && z==v.z;}
};
extern "C" const NiPoint3 NiPoint3_ZERO;
class NiSegment {public:NiPoint3 m_kOrigin,m_kDirection;};
class NiParallelogram {public:NiPoint3 m_kOrigin,m_kEdge0,m_kEdge1;};
class NiCapsule {public:NiSegment m_kSegment;float m_fRadius;};
class NiBoundingVolume {public:virtual ~NiBoundingVolume();};
class NiCapsuleBV:public NiBoundingVolume {
public:
 NiPoint3 m_kCenter,m_kAxis;float m_fExtent;NiCapsule m_kCapsule;
 static bool CapsuleCapsuleTestIntersect(float,const NiBoundingVolume&,const NiPoint3&,const NiBoundingVolume&,const NiPoint3&);
};
class NiSqrDistance {public:
 static float Compute(const NiSegment&,const NiSegment&,float&,float&);
 static float Compute(const NiSegment&,const NiParallelogram&,float&,float&,float&);
};
// src: PC_PDB_2019 0x141bed080
bool NiCapsuleBV::CapsuleCapsuleTestIntersect(float fTime,const NiBoundingVolume& kABV0,const NiPoint3& kV0,const NiBoundingVolume& kABV1,const NiPoint3& kV1) {
 const NiCapsuleBV& a=static_cast<const NiCapsuleBV&>(kABV0);
 const NiCapsuleBV& b=static_cast<const NiCapsuleBV&>(kABV1);
 NiPoint3 velocity=kV1-kV0;
 float distance,fS0;
 if(velocity==NiPoint3_ZERO) {
  float fS1;
  distance=NiSqrDistance::Compute(a.m_kCapsule.m_kSegment,b.m_kCapsule.m_kSegment,fS0,fS1);
 }else{
  float fP0,fP1;
  NiParallelogram kPgm;
  kPgm.m_kOrigin=b.m_kCapsule.m_kSegment.m_kOrigin;
  kPgm.m_kEdge0=b.m_kCapsule.m_kSegment.m_kDirection;
  kPgm.m_kEdge1=velocity*fTime;
  distance=NiSqrDistance::Compute(a.m_kCapsule.m_kSegment,kPgm,fS0,fP0,fP1);
 }
 float radius=a.m_kCapsule.m_fRadius+b.m_kCapsule.m_fRadius;
 return distance<=radius*radius;
}


}   // namespace ns_NiCapsuleBV_CapsuleCapsuleTestIntersect

// @f4 0x141bed1b0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_NiCapsuleBV_CapsuleTriTestIntersect {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

// src: Gamebryo 2.6 source (CoreLibs/NiCollision/NiBoundingVolume.h)
// src: PC_PDB_2019 (NiBoundingVolume)
class NiBoundingVolume
{
public:
    virtual ~NiBoundingVolume();
};

// src: Gamebryo 2.6 source (CoreLibs/NiCollision/NiSegment.h)
// src: PC_PDB_2019 (NiSegment)
class NiSegment
{
public:
    NiPoint3 m_kOrigin;
    NiPoint3 m_kDirection;
};

// src: Gamebryo 2.6 source (CoreLibs/NiCollision/NiCapsule.h)
// src: PC_PDB_2019 (NiCapsule)
class NiCapsule
{
public:
    NiSegment m_kSegment;
    float m_fRadius;
};

// src: Gamebryo 2.6 source (CoreLibs/NiCollision/NiTrigon.h)
// src: PC_PDB_2019 (NiTrigon)
class NiTrigon
{
public:
    NiPoint3 m_kOrigin;
    NiPoint3 m_kEdge0;
    NiPoint3 m_kEdge1;
};

// src: Gamebryo 2.6 source (CoreLibs/NiCollision/NiParallelogram.h)
// src: PC_PDB_2019 (NiParallelogram)
class NiParallelogram
{
public:
    NiPoint3 m_kOrigin;
    NiPoint3 m_kEdge0;
    NiPoint3 m_kEdge1;
};

// src: Gamebryo 2.6 source (CoreLibs/NiCollision/NiSqrDistance.h)
// src: PC_PDB_2019 (NiSqrDistance)
class NiSqrDistance
{
public:
    static float Compute(const NiSegment& kSeg, const NiTrigon& kTri,
        float& fSegParam, float& fTriParam0, float& fTriParam1);
    static float Compute(const NiTrigon& kTri,
        const NiParallelogram& kPgm, float& fTriParam0, float& fTriParam1,
        float& fPgmParam0, float& fPgmParam1);
};

// src: Gamebryo 2.6 source (CoreLibs/NiCollision/NiCapsuleBV.h)
// src: Gamebryo 2.6 source (CoreLibs/NiCollision/NiCapsuleBV.inl)
// src: PC_PDB_2019 (NiCapsuleBV)
class NiCapsuleBV : public NiBoundingVolume
{
public:
    inline const NiPoint3& GetCenter() const
    {
        return m_kCenter;
    }
    inline float GetExtent() const
    {
        return m_fExtent;
    }
    inline float GetRadius() const
    {
        return m_kCapsule.m_fRadius;
    }
    inline const NiSegment& GetSegment() const
    {
        return m_kCapsule.m_kSegment;
    }
    inline const NiPoint3& GetOrigin() const
    {
        return m_kCapsule.m_kSegment.m_kOrigin;
    }
    inline const NiPoint3& GetDirection() const
    {
        return m_kCapsule.m_kSegment.m_kDirection;
    }

    static bool CapsuleTriTestIntersect(float fTime,
        const NiBoundingVolume& kABV0, const NiPoint3& kV0,
        const NiPoint3& kVert0, const NiPoint3& kVert1,
        const NiPoint3& kVert2, const NiPoint3& kV1);

protected:
    NiPoint3 m_kCenter;
    NiPoint3 m_kAxis;
    float m_fExtent;

    NiCapsule m_kCapsule;
};

// src: Gamebryo 2.6 source (NiPoint3.inl, NiPoint3::Dot)
inline float DotAccum(const NiPoint3& kPt0, const NiPoint3& kPt1)
{
    float fResult = kPt0.x * kPt1.x;
    fResult += kPt0.y * kPt1.y;
    fResult += kPt0.z * kPt1.z;
    return fResult;
}

// src: PC_PDB_2019 0x141bed1b0
// src: Gamebryo 2.6 source (CoreLibs/NiCollision/NiCapsuleBV.cpp:181)
bool NiCapsuleBV::CapsuleTriTestIntersect(float fTime,
    const NiBoundingVolume& kABV0, const NiPoint3& kV0,
    const NiPoint3& kVert0, const NiPoint3& kVert1,
    const NiPoint3& kVert2, const NiPoint3& kV1)
{
    const NiCapsuleBV& kCapABV = (const NiCapsuleBV&) kABV0;

    NiTrigon kTri;
    kTri.m_kOrigin = kVert0;
    kTri.m_kEdge0 = kVert1;
    kTri.m_kEdge0 -= kVert0;
    kTri.m_kEdge1 = kVert2;
    kTri.m_kEdge1 -= kVert0;

    NiPoint3 kDeltaV = kV0 - kV1;

    NiPoint3 kTriNormal = kTri.m_kEdge0.Cross(kTri.m_kEdge1) * -1.0f;

    const NiPoint3& kCenter = kCapABV.GetCenter();
    float fNdotC = DotAccum(kTriNormal, kCenter);

    float PseudoRadius = ((kCapABV.GetExtent() > kCapABV.GetRadius()) ?
        (kCapABV.GetExtent()) : (kCapABV.GetRadius()));
    float fNormRadiusSqr = kTriNormal.Dot(kTriNormal) * PseudoRadius
        * PseudoRadius;
    float fNdotT = kTriNormal.Dot(kTri.m_kOrigin);

    float fDistCapTri = fNdotC - fNdotT;
    if (fDistCapTri * fDistCapTri > fNormRadiusSqr)
    {
        NiPoint3 kSurfacePt;
        kTriNormal.Unitize();
        if (fNdotC > fNdotT)
        {
            if (kDeltaV.x * kTriNormal.x + kDeltaV.y * kTriNormal.y + kDeltaV.z * kTriNormal.z >= 0.0f)
                return false;
            NiPoint3 kScaledNormal = -PseudoRadius * kTriNormal;
            kSurfacePt.x = kCapABV.GetCenter().x + kScaledNormal.x;
            kSurfacePt.y = kCapABV.GetCenter().y + kScaledNormal.y;
            kSurfacePt.z = kCapABV.GetCenter().z + kScaledNormal.z;
        }
        else
        {
            if (kDeltaV.x * kTriNormal.x + kDeltaV.y * kTriNormal.y + kDeltaV.z * kTriNormal.z <= 0.0f)
                return false;
            NiPoint3 kScaledNormal = -PseudoRadius * kTriNormal;
            kSurfacePt.x = kCapABV.GetCenter().x + kScaledNormal.x;
            kSurfacePt.y = kCapABV.GetCenter().y + kScaledNormal.y;
            kSurfacePt.z = kCapABV.GetCenter().z + kScaledNormal.z;
        }

        fNdotT = kTriNormal.Dot(kTri.m_kOrigin);
        if (kTriNormal.Dot(kSurfacePt) > fNdotT + 1e-03f)
        {
            if (kTriNormal.Dot(kSurfacePt + fTime * kDeltaV)
                > fNdotT + 1e-03f)
            {
                return false;
            }
        }
    }

    float fSqrDist, fT0, fT1;

    if (kDeltaV != NiPoint3::ZERO)
    {
        NiParallelogram kPgm;
        kPgm.m_kOrigin = kCapABV.GetOrigin();
        kPgm.m_kEdge0 = kCapABV.GetDirection();
        kPgm.m_kEdge1 = fTime * kDeltaV;

        float fP0, fP1;
        fSqrDist = NiSqrDistance::Compute(kTri, kPgm, fT0, fT1, fP0, fP1);
    }
    else
    {
        float fS0;
        fSqrDist = NiSqrDistance::Compute(kCapABV.GetSegment(), kTri, fS0,
            fT0, fT1);
    }

    return fSqrDist <= kCapABV.GetRadius() * kCapABV.GetRadius();
}
}   // namespace ns_NiCapsuleBV_CapsuleTriTestIntersect
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
