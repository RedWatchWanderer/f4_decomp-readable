// Functions of gamebryo/corelibs/nicollision/NiOBBLeaf in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x141c07050
namespace ns_NiOBBLeaf_FindIntersection_NiPoint3_NiPoint3_NiPoint3_float_float_NiPoint3 {
// src: PC_PDB_2019 0x141c07050 (function name)
// src: PDB 1.10.155 (class, method, parameter and local names, layouts)

// src: PDB 1.10.155 (members, constructors, assignment, the difference, operator-=, the dot product, Cross)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    NiPoint3 operator-(const NiPoint3& pt) const
    {
        NiPoint3 difference(*this);
        difference -= pt;
        return difference;
    }

    NiPoint3& operator-=(const NiPoint3& pt)
    {
        x -= pt.x;
        y -= pt.y;
        z -= pt.z;
        return *this;
    }
    float operator*(const NiPoint3& pt) const { return x * pt.x + y * pt.y + z * pt.z; }
    NiPoint3 Cross(const NiPoint3& pt) const { return NiPoint3(y * pt.z - z * pt.y, z * pt.x - x * pt.z, x * pt.y - y * pt.x); }

    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (FindIntersection, TestEdgeTri and their parameters)
class NiOBBLeaf
{
protected:
    static int FindIntersection(const NiPoint3* pVer0[3], const NiPoint3* pVer1[3], const NiPoint3& V, float fDT,
                                float& fTMin, NiPoint3& pmin);
    static int TestEdgeTri(const NiPoint3& edge0, const NiPoint3& edge1, const NiPoint3* pVer[3], const NiPoint3& N,
                           float fC, const NiPoint3& V, float fDT, float& fTMin, NiPoint3& pmin);
};

// Whether an edge of the triangle pVer0, moving at V over fDT, meets the triangle pVer1: each of its three edges is
// tested against pVer1's plane (normal N, constant fC), keeping the earliest contact in fTMin and pmin.
int NiOBBLeaf::FindIntersection(const NiPoint3* pVer0[3], const NiPoint3* pVer1[3], const NiPoint3& V, float fDT,
                                float& fTMin, NiPoint3& pmin)
{
    NiPoint3 firstSide = *pVer1[1] - *pVer1[0];
    NiPoint3 secondSide = *pVer1[2] - *pVer1[0];
    NiPoint3 N = firstSide.Cross(secondSide);
    float constant = N * *pVer1[0];

    int result = 0;
    result |= TestEdgeTri(*pVer0[0], *pVer0[1], pVer1, N, constant, V, fDT, fTMin, pmin);
    result |= TestEdgeTri(*pVer0[0], *pVer0[2], pVer1, N, constant, V, fDT, fTMin, pmin);
    result |= TestEdgeTri(*pVer0[1], *pVer0[2], pVer1, N, constant, V, fDT, fTMin, pmin);

    return result;
}
}   // namespace ns_NiOBBLeaf_FindIntersection_NiPoint3_NiPoint3_NiPoint3_float_float_NiPoint3

// @f4 0x141c07460
namespace ns_NiOBBLeaf_FaceFaceCollision {
extern float NiPoint3_ZERO_2;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

class NiPoint3 {
public:
    NiPoint3() : x(NiPoint3_ZERO_2), y(NiPoint3_ZERO_y), z(NiPoint3_ZERO_z) {}
    float x, y, z;
};

class NiAVObject;

class NiCollisionGroup {
public:
    class Intersect {
    public:
        Intersect() : fTime(0.0f), appkTri1(nullptr), appkTri2(nullptr) {}

        NiAVObject* pkRoot0;
        NiAVObject* pkRoot1;
        NiAVObject* pkObj0;
        NiAVObject* pkObj1;
        float fTime;
        NiPoint3 kPoint;
        NiPoint3 kNormal0;
        NiPoint3 kNormal1;
        const NiPoint3** appkTri1;
        const NiPoint3** appkTri2;
    };
};

class NiOBBox {
public:
    void ComputeNormal(const NiPoint3& kPoint, NiPoint3& kNormal) const;
    uint8_t pad00[160 - 8];
};

class NiOBBNode {
protected:
    int CollisionCallback(NiCollisionGroup::Intersect& kIntersect);

public:
    uint8_t pad00[8];
    NiOBBox m_kBox;
};

class NiOBBLeaf : public NiOBBNode {
protected:
    static int FindIntersection(NiOBBLeaf* pTestLeaf0, NiOBBLeaf* pTestLeaf1, float& fTime, NiPoint3& kPoint);

    // src: PC_PDB_2019 0x141c07460
    int FaceFaceCollision(NiOBBLeaf* pTestLeaf, NiAVObject* pkRoot0, NiAVObject* pkRoot1, NiAVObject* pkObj0, NiAVObject* pkObj1, bool& bCollision);

public:
    const NiPoint3* m_pWorldVertex[3];
};

int NiOBBLeaf::FaceFaceCollision(NiOBBLeaf* pTestLeaf, NiAVObject* pkRoot0, NiAVObject* pkRoot1, NiAVObject* pkObj0, NiAVObject* pkObj1, bool& bCollision) {
    NiCollisionGroup::Intersect intr;
    intr.pkObj0 = pkObj0;
    intr.pkObj1 = pkObj1;
    intr.pkRoot0 = pkRoot0;
    intr.pkRoot1 = pkRoot1;

    if (FindIntersection(this, pTestLeaf, intr.fTime, intr.kPoint)) {
        bCollision = true;
        intr.appkTri1 = m_pWorldVertex;
        intr.appkTri2 = pTestLeaf->m_pWorldVertex;
        m_kBox.ComputeNormal(intr.kPoint, intr.kNormal0);
        pTestLeaf->m_kBox.ComputeNormal(intr.kPoint, intr.kNormal1);
        return CollisionCallback(intr);
    }
    return 0;
}
}   // namespace ns_NiOBBLeaf_FaceFaceCollision

// @f4 0x141c07570
namespace ns_NiOBBLeaf_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiOBBNode_dtor(void*, int);

void* NiOBBLeaf_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NiOBBNode_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_NiOBBLeaf_scalar_deleting_dtor

// @f4 0x141c07630
namespace ns_NiOBBLeaf_IsLeaf {
class NiOBBLeaf;

bool NiOBBLeaf_IsLeaf(const NiOBBLeaf*)
{
    return true;
}
}   // namespace ns_NiOBBLeaf_IsLeaf

// @f4 0x141c07640
namespace ns_NiPick_Record_SetNormal {
struct Components
{
    float first;
    float second;
    float third;
};

struct ParameterBlock
{
    unsigned char header[0x14];
    Components components;
};

void NiPick_Record_SetNormal(ParameterBlock* block, const Components& components)
{
    block->components = components;
}
}   // namespace ns_NiPick_Record_SetNormal
