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

struct Sphere
{
    char pad00[0x14];
    float radius;               // 0x14
};

// src: RTTI (vtable ??_7NiCapsuleSphereIntersector@@6B@)
class NiCapsuleSphereIntersector : public NiIntersector_ctor_
{
public:
    NiCapsuleSphereIntersector(NiCapsuleBV* capsuleShape, Sphere* sphereShape, float time0, float time1, float time2, uint32_t flags);
    virtual ~NiCapsuleSphereIntersector();

    NiCapsuleBV* capsule;   // 0x40
    Sphere* sphere;     // 0x48
    float inverseRadiusSquared;   // 0x50
    float contactTime;            // 0x54
};

NiCapsuleSphereIntersector::NiCapsuleSphereIntersector(NiCapsuleBV* kCapsule, Sphere* kSphere, float fMaxTime, float fDerivativeTimeStep, float fPseudodistanceThreshold, uint32_t iMaxIterations)
    : NiIntersector_ctor_(fMaxTime, fDerivativeTimeStep, fPseudodistanceThreshold, iMaxIterations), capsule(kCapsule), sphere(kSphere)
{
    float fRadiusSum = capsule->m_kCapsule_m_fRadius + sphere->radius;
    inverseRadiusSquared = 1.0f / (fRadiusSum * fRadiusSum);
    contactTime = 3.402823466e+38F;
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
    NiPoint3 m_kStartPoint;
    NiPoint3 m_kLightVector;
};

struct S_00eaea50_Capsule
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int field20;
    OriginDirectionPair m_kOriginDirectionPair;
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
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int unk20;
    int unk24;
    int unk28;
    int unk2C;
    int unk30;
    int unk34;
    void* field38;
    S_00eaea50_Capsule* m_pkCapsule;
    S_00eaea50_Sphere* m_pkSphere;
    float m_fValue;
    float m_fParam;

    float NiCapsuleSphereIntersector_Pseudodistance(const NiPoint3& kV0, const NiPoint3& kV1, float fTime);
};

// @fnv 0x00eaea50
float S_00eaea50::NiCapsuleSphereIntersector_Pseudodistance(const NiPoint3& kV0, const NiPoint3& kV1, float fTime)
{
    OriginDirectionPair kMSegment = m_pkCapsule->m_kOriginDirectionPair;
    kMSegment.m_kStartPoint += kV0 * fTime;
    NiPoint3 kMCenter(kV1);
    kMCenter.x*=fTime;kMCenter.y*=fTime;kMCenter.z*=fTime;
    kMCenter += m_pkSphere->m_kCenter;
    float fPseudodistance = NiSqrDistance_Compute_NiPoint3_NiSegment(kMCenter, kMSegment, m_fParam) * m_fValue - 1.0f;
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
