// Functions of gamebryo/corelibs/nicollision/NiCapsuleBV in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x141bed720
namespace ns_NiCapsuleBV_CapsuleCapsuleFindIntersect {
class NiBoundingVolume
{
public:
    char pad[8];
};

class NiCapsuleBV
{
public:
    // src: PC_PDB_2019 0x141bed720
    static bool CapsuleCapsuleFindIntersect(float fTime,
                                           const NiBoundingVolume& kABV0, const NiPoint3& kV0,
                                           const NiBoundingVolume& kABV1, const NiPoint3& kV1,
                                           float& fIntrTime, NiPoint3& kIntrPt, bool bCalcNormals,
                                           NiPoint3& kNormal0, NiPoint3& kNormal1);
};

class NiIntersectorStorage
{
public:
    char data[0x60];
};

extern "C" {
void NiCapsuleCapsuleIntersector_ctor(void* pThis, const NiBoundingVolume& cap0, const NiBoundingVolume& cap1,
                   float fTime, float tolerance0, float tolerance1, int maxIterations);
void NiIntersector_Find(void* pThis, const NiPoint3& v0, const NiPoint3& v1);
float NiIntersector_GetContactTime(void* pThis);
int NiIntersector_GetIntersectionType(void* pThis);
const NiPoint3* NiIntersector_GetContactPoint(void* pThis);
const NiPoint3* NiIntersector_GetContactNormal(void* pThis);
void NiIntersector_dtor(void* pThis);
}

// src: PC_PDB_2019 0x141bed720
bool NiCapsuleBV::CapsuleCapsuleFindIntersect(float fTime,
                                             const NiBoundingVolume& kABV0, const NiPoint3& kV0,
                                             const NiBoundingVolume& kABV1, const NiPoint3& kV1,
                                             float& fIntrTime, NiPoint3& kIntrPt, bool bCalcNormals,
                                             NiPoint3& kNormal0, NiPoint3& kNormal1)
{
    NiIntersectorStorage intersector;
    NiCapsuleCapsuleIntersector_ctor(&intersector, kABV0, kABV1, fTime, 0.001f, 0.0001f, 32);
    NiIntersector_Find(&intersector, kV0, kV1);
    fIntrTime = NiIntersector_GetContactTime(&intersector);
    bool found;
    if (NiIntersector_GetIntersectionType(&intersector) == 3 || NiIntersector_GetIntersectionType(&intersector) == 2)
    {
        const NiPoint3* contactPoint = NiIntersector_GetContactPoint(&intersector);
        kIntrPt = *contactPoint;
        if (bCalcNormals)
        {
            const NiPoint3& normal = *NiIntersector_GetContactNormal(&intersector);
            kNormal0.x = normal.x;
            const float x = kNormal0.x;
            kNormal0.y = normal.y;
            const float z = normal.z;
            const float y = kNormal0.y;
            kNormal0.z = z;
            NiPoint3 negated = { -x, -y, -z };
            kNormal1 = negated;
        }
        found = true;
    }
    else
        found = false;
    NiIntersector_dtor(&intersector);
    return found;
}
}   // namespace ns_NiCapsuleBV_CapsuleCapsuleFindIntersect
