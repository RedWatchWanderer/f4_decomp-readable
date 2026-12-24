// Functions of gamebryo/corelibs/nicollision/NiCapsuleCapsuleIntersector in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x141bfe440
namespace ns_NiCapsuleCapsuleIntersector_ctor {
struct Arg2;
struct Arg1;
struct Object;

struct Arg2
{
	char pad00[0x3c];
	float f3c;
};

struct Arg1
{
	char pad00[0x3c];
	float f3c;
};

struct Object
{
	void** pVtable;
	char pad08[0x38];
	Arg1* p40;
	Arg2* p48;
	float f50;
	unsigned int u54;
	unsigned int u58;
};

extern void* NiCapsuleCapsuleIntersector_vftable[];
void NiIntersector_ctor(Object*, float, float, float, unsigned int);

Object* NiCapsuleCapsuleIntersector_ctor(Object* apThis, Arg1* apArg1, Arg2* apArg2, float afArg3, float afArg4, float afArg5, unsigned int auiArg6)
{
	NiIntersector_ctor(apThis, afArg3, afArg4, afArg5, (unsigned int)auiArg6);
	apThis->p40 = apArg1;
	apThis->p48 = apArg2;
	apThis->pVtable = NiCapsuleCapsuleIntersector_vftable;
	float v0 = apArg1->f3c + apArg2->f3c;
	apThis->u54 = 0x7f7fffff;
	apThis->u58 = 0x7f7fffff;
	apThis->f50 = 1.0f / (v0 * v0);
	return apThis;
}
}   // namespace ns_NiCapsuleCapsuleIntersector_ctor

// @f4 0x141bfe4d0
namespace ns_NiCapsuleCapsuleIntersector_Pseudodistance {
struct S_00eaee50_Point3
{
    float x, y, z;
    S_00eaee50_Point3(const S_00eaee50_Point3& p):x(p.x),y(p.y),z(p.z){}
    S_00eaee50_Point3()
    {}
    S_00eaee50_Point3(float fx, float fy, float afDepth) : x(fx), y(fy), z(afDepth)
    {}
    S_00eaee50_Point3 operator*(float s) const
    {
        return S_00eaee50_Point3(x * s, y * s, z * s);
    }
    S_00eaee50_Point3& operator+=(const S_00eaee50_Point3& p)
    {
        x += p.x;
        y += p.y;
        z += p.z;
        return *this;
    }
};

struct S_00eaee50_Line
{
    S_00eaee50_Point3 m_kStartPoint;
    S_00eaee50_Point3 m_kLightVector;
};

struct S_00eaee50_Shape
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
    S_00eaee50_Line m_kLine;
};

float NiSqrDistance_Compute_NiSegment_NiSegment_float_float(const S_00eaee50_Line& a, const S_00eaee50_Line& b, float* pS, float* pT);

struct S_00eaee50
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
    S_00eaee50_Shape* m_pkShapeA;
    S_00eaee50_Shape* m_pkShapeB;
    float m_fScale;
    float m_fParamA;
    float m_fParamB;

    float NiCapsuleCapsuleIntersector_Pseudodistance(const S_00eaee50_Point3& kOffsetA, const S_00eaee50_Point3& kOffsetB, float fTime);
};

float S_00eaee50::NiCapsuleCapsuleIntersector_Pseudodistance(const S_00eaee50_Point3& kOffsetA, const S_00eaee50_Point3& kOffsetB, float fTime)

{

    S_00eaee50_Line kA = m_pkShapeA->m_kLine;

    S_00eaee50_Line kB = m_pkShapeB->m_kLine;

    kA.m_kStartPoint += kOffsetA * fTime;

    kB.m_kStartPoint += kOffsetB * fTime;

    return NiSqrDistance_Compute_NiSegment_NiSegment_float_float(kA, kB, &m_fParamA, &m_fParamB) * m_fScale - 1.0f;

}
}   // namespace ns_NiCapsuleCapsuleIntersector_Pseudodistance

// @f4 0x141bfe880
namespace ns_NiCapsuleCapsuleIntersector_scalar_deleting_dtor {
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
}   // namespace ns_NiCapsuleCapsuleIntersector_scalar_deleting_dtor
