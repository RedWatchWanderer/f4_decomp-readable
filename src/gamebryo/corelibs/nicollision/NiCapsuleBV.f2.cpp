// Functions of gamebryo/corelibs/nicollision/NiCapsuleBV in the original source (src: PDB 1.10.155).
#include "f4_common.h"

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

extern Point NiPoint3_ZERO_2;

float NiSqrDistance_Compute_NiPoint3_NiSegment_float(const Point& point, const Segment& segment, float& segmentTime);
float NiSqrDistance_Compute_NiSegment_NiSegment_float_float(const Segment& moving, const Segment& target, float& movingTime, float& targetTime);

bool NiCapsuleBV_CapsuleSphereTestIntersect(float fraction, const CollisionCapsule* capsule, const Point* start,
                   const CollisionSphere* sphere, const Point* end)
{
    const Point delta = *end - *start;
    float movingTime;
    float targetTime;
    float distanceSquared;
    if (delta == NiPoint3_ZERO_2)
    {
        distanceSquared = NiSqrDistance_Compute_NiPoint3_NiSegment_float(sphere->center, capsule->Geometry().axis, movingTime);
    }
    else
    {
        const Segment path = {sphere->center, delta * fraction};
        distanceSquared = NiSqrDistance_Compute_NiSegment_NiSegment_float_float(path, capsule->Geometry().axis, movingTime, targetTime);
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
extern "C" const NiPoint3 NiPoint3_ZERO_2;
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
 if(velocity==NiPoint3_ZERO_2) {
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
