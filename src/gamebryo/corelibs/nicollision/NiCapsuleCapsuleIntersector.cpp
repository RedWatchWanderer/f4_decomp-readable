// Functions of gamebryo/corelibs/nicollision/NiCapsuleCapsuleIntersector in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x141bfe440  gamebryo/corelibs/nicollision/NiCapsuleCapsuleIntersector.cpp:29
struct Arg2;
struct NiCapsuleBV;
struct NiCapsuleCapsuleIntersector;

struct Arg2
{
	char pad00[0x3c];
	float m_kCapsule_m_fRadius;
};

struct NiCapsuleBV
{
	char pad00[0x3c];
	float m_kCapsule_m_fRadius;
};

struct NiCapsuleCapsuleIntersector
{
	void** pVtable;
	char pad08[0x38];
	NiCapsuleBV* m_kCapsule0;
	Arg2* m_kCapsule1;
	float m_fInvRadiusSumSqr;
	unsigned int m_fParameter0;
	unsigned int m_fParameter1;
};

extern void* NiCapsuleCapsuleIntersector_vftable[];
void NiIntersector_ctor(NiCapsuleCapsuleIntersector*, float, float, float, unsigned int);

NiCapsuleCapsuleIntersector* NiCapsuleCapsuleIntersector_ctor(NiCapsuleCapsuleIntersector* apThis, NiCapsuleBV* kCapsule0, Arg2* kCapsule1, float fMaxTime, float fDerivativeTimeStep, float fPseudodistanceThreshold, int iMaxIterations)
{
	NiIntersector_ctor(apThis, fMaxTime, fDerivativeTimeStep, fPseudodistanceThreshold, (unsigned int)iMaxIterations);
	apThis->m_kCapsule0 = kCapsule0;
	apThis->m_kCapsule1 = kCapsule1;
	apThis->pVtable = NiCapsuleCapsuleIntersector_vftable;
	float fRadiusSum = kCapsule0->m_kCapsule_m_fRadius + kCapsule1->m_kCapsule_m_fRadius;
	apThis->m_fParameter0 = 0x7f7fffff;
	apThis->m_fParameter1 = 0x7f7fffff;
	apThis->m_fInvRadiusSumSqr = 1.0f / (fRadiusSum * fRadiusSum);
	return apThis;
}

// @f4 0x141bfe4d0  gamebryo/corelibs/nicollision/NiCapsuleCapsuleIntersector.cpp:39
struct NiPoint3
{
    float x, y, z;
    NiPoint3(const NiPoint3& p):x(p.x),y(p.y),z(p.z){}
    NiPoint3()
    {}
    NiPoint3(float fx, float fy, float afDepth) : x(fx), y(fy), z(afDepth)
    {}
    NiPoint3 operator*(float s) const
    {
        return NiPoint3(x * s, y * s, z * s);
    }
    NiPoint3& operator+=(const NiPoint3& p)
    {
        x += p.x;
        y += p.y;
        z += p.z;
        return *this;
    }
};

struct NiCapsule
{
    NiPoint3 m_kSegment;
    NiPoint3 m_kSegment_m_kDirection;
};

struct S_00eaee50_Shape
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
    NiCapsule m_kLine;
};

float NiSqrDistance_Compute_NiSegment(const NiCapsule& a, const NiCapsule& b, float* pS, float* pT);

struct S_00eaee50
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
    S_00eaee50_Shape* m_kCapsule0;
    S_00eaee50_Shape* m_kCapsule1;
    float m_fInvRadiusSumSqr;
    float m_fParameter0;
    float m_fParameter1;

    float NiCapsuleCapsuleIntersector_Pseudodistance(const NiPoint3& kOffsetA, const NiPoint3& kOffsetB, float fTime);
};

float S_00eaee50::NiCapsuleCapsuleIntersector_Pseudodistance(const NiPoint3& kV0, const NiPoint3& kV1, float fTime)

{

    NiCapsule kSegment0 = m_kCapsule0->m_kLine;

    NiCapsule kSegment1 = m_kCapsule1->m_kLine;

    kSegment0.m_kSegment += kV0 * fTime;

    kSegment1.m_kSegment += kV1 * fTime;

    return NiSqrDistance_Compute_NiSegment(kSegment0, kSegment1, &m_fParameter0, &m_fParameter1) * m_fInvRadiusSumSqr - 1.0f;

}

// @f4 0x141bfe880
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class NiCapsuleCapsuleIntersector;

void NiIntersector_dtor(NiCapsuleCapsuleIntersector* object);  // NiCapsuleCapsuleIntersector's destructor

// src: RTTI (slot 0 of NiCapsuleCapsuleIntersector's vtable, .?AVNiCapsuleCapsuleIntersector@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiCapsuleCapsuleIntersector* object, unsigned int flags)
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
