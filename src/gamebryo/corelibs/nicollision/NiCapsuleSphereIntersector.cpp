// Functions of gamebryo/corelibs/nicollision/NiCapsuleSphereIntersector in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x141bfe8e0  gamebryo/corelibs/nicollision/NiCapsuleSphereIntersector.cpp:29
namespace ns_NiCapsuleSphereIntersector_ctor {
// Stand-in for the intersector base; its constructor is NiIntersector_ctor.
class NiIntersector_ctor_
{
public:
    NiIntersector_ctor_(float time0, float time1, float time2, uint32_t flags);
    virtual ~NiIntersector_ctor_();

    char pad08[0x40 - 0x8];
};

struct NiCapsuleBV
{
    char pad00[0x3c];
    float m_kCapsule_m_fRadius;               // 0x3C
};

struct NiSphereBV
{
    char pad00[0x14];
    float m_kSphere_m_fRadius;               // 0x14
};

// src: RTTI (vtable ??_7NiCapsuleSphereIntersector@@6B@)
class NiCapsuleSphereIntersector : public NiIntersector_ctor_
{
public:
    NiCapsuleSphereIntersector(NiCapsuleBV* capsuleShape, NiSphereBV* sphereShape, float time0, float time1, float time2, uint32_t flags);
    virtual ~NiCapsuleSphereIntersector();

    NiCapsuleBV* m_kCapsule;   // 0x40
    NiSphereBV* sphere;     // 0x48
    float m_fInvRadiusSumSqr;   // 0x50
    float m_fParameter;            // 0x54
};

NiCapsuleSphereIntersector::NiCapsuleSphereIntersector(NiCapsuleBV* kCapsule, NiSphereBV* kSphere, float fMaxTime, float fDerivativeTimeStep, float fPseudodistanceThreshold, uint32_t iMaxIterations)
    : NiIntersector_ctor_(fMaxTime, fDerivativeTimeStep, fPseudodistanceThreshold, iMaxIterations), m_kCapsule(kCapsule), sphere(kSphere)
{
    float fRadiusSum = m_kCapsule->m_kCapsule_m_fRadius + sphere->m_kSphere_m_fRadius;
    m_fInvRadiusSumSqr = 1.0f / (fRadiusSum * fRadiusSum);
    m_fParameter = 3.402823466e+38F;
}
}   // namespace ns_NiCapsuleSphereIntersector_ctor

// @f4 0x141bfe970  gamebryo/corelibs/nicollision/NiCapsuleSphereIntersector.cpp:38
// Source: FNV nicapsulesphereintersector.cpp, x64 layouts verified.
struct NiPoint3
{
    float x, y, z;

    NiPoint3(const NiPoint3& a):x(a.x),y(a.y),z(a.z){}
    NiPoint3()
    {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ)
    {}
    NiPoint3 operator+(const NiPoint3& kPt) const
    {
        return NiPoint3(x + kPt.x, y + kPt.y, z + kPt.z);
    }
    NiPoint3 operator*(float fScalar) const
    {
        return NiPoint3(x * fScalar, y * fScalar, z * fScalar);
    }
    NiPoint3& operator+=(const NiPoint3& kPt)
    {
        x += kPt.x;
        y += kPt.y;
        z += kPt.z;
        return *this;
    }
};

struct OriginDirectionPair
{
    NiPoint3 m_kOrigin;
    NiPoint3 m_kDirection;
};

struct S_00eaea50_Capsule
{
    int unk00;
    int unk04;
    float m_kCenter_x;
    float m_kCenter_y;
    float m_kCenter_z;
    float m_kAxis_x;
    float m_kAxis_y;
    float m_kAxis_z;
    float m_fExtent;
    OriginDirectionPair m_kCapsule_m_kSegment;
};

struct S_00eaea50_Sphere
{
    void* unk00;
    NiPoint3 m_kCenter;
};

float __cdecl NiSqrDistance_Compute_NiPoint3_NiSegment(const NiPoint3& kPt, const OriginDirectionPair& kSeg, float& fParam);

struct S_00eaea50
{
    int unk00;
    int unk04;
    float m_fMaxTime;
    float m_fDerivativeTimeStep;
    float m_fInvDerivativeTimeStep;
    float m_fPseudodistanceThreshold;
    int m_iMaxIterations;
    int m_eIntersectionType;
    float m_fContactTime;
    float m_kContactPoint_x;
    float m_kContactPoint_y;
    float m_kContactPoint_z;
    float m_kContactNormal_x;
    float m_kContactNormal_y;
    void* field38;
    S_00eaea50_Capsule* m_kCapsule;
    S_00eaea50_Sphere* m_kSphere;
    float m_fInvRadiusSumSqr;
    float m_fParameter;

    float NiCapsuleSphereIntersector_Pseudodistance(const NiPoint3& kV0, const NiPoint3& kV1, float fTime);
};

// @fnv 0x00eaea50
float S_00eaea50::NiCapsuleSphereIntersector_Pseudodistance(const NiPoint3& kV0, const NiPoint3& kV1, float fTime)
{
    OriginDirectionPair kMSegment = m_kCapsule->m_kCapsule_m_kSegment;
    kMSegment.m_kOrigin += kV0 * fTime;
    NiPoint3 kMCenter(kV1);
    kMCenter.x*=fTime;kMCenter.y*=fTime;kMCenter.z*=fTime;
    kMCenter += m_kSphere->m_kCenter;
    float fPseudodistance = NiSqrDistance_Compute_NiPoint3_NiSegment(kMCenter, kMSegment, m_fParameter) * m_fInvRadiusSumSqr - 1.0f;
    return fPseudodistance;
}

// @f4 0x141bfeca0
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class NiCapsuleSphereIntersector;

void NiIntersector_dtor(NiCapsuleSphereIntersector* object);  // NiCapsuleSphereIntersector's destructor

// src: RTTI (slot 0 of NiCapsuleSphereIntersector's vtable, .?AVNiCapsuleSphereIntersector@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiCapsuleSphereIntersector* object, unsigned int flags)
{
    NiIntersector_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
