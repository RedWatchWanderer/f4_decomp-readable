// Functions of shared/water/BGSAutoWater in the original source (src: PDB 1.10.155).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include "NiRefObject.h"

// @f4 0x1407d2b00
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_SubBound_CreateMultiBound {
#define NIPOINT3_SPECIAL_MEMBERS
extern const float real_3f000000;

class BSMultiBoundShape : public NiObject
{
public:
    BSMultiBoundShape();
    enum BSMBCullResult : int;
    BSMBCullResult kCullResult;
};

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A(const NiPoint3& point) { x = point.x; y = point.y; z = point.z; }
};

class BSMultiBoundAABB : public BSMultiBoundShape
{
public:
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 16, true); }
    BSMultiBoundAABB(const NiPoint3& center, const NiPoint3& halfExtents)
        : Center(center), HalfExtents(halfExtents) {}
    NiPoint3A Center;
    NiPoint3A HalfExtents;
};

namespace
{
struct SubBound
{
    float fMinX; // reasoned: center = (min + max) * k, half extent = (max - min) * k
    float fMinY; // reasoned
    float fMaxX; // reasoned
    float fMaxY; // reasoned
    BSMultiBoundAABB* CreateMultiBound(float afWaterHeight) const;
};
}

// src: PC_PDB_2019 0x1407d2b00
BSMultiBoundAABB* SubBound::CreateMultiBound(float afWaterHeight) const
{
    return new BSMultiBoundAABB(
        NiPoint3((fMinX + fMaxX) * real_3f000000, (fMinY + fMaxY) * real_3f000000, afWaterHeight),
        NiPoint3((fMaxX - fMinX) * real_3f000000, (fMaxY - fMinY) * real_3f000000, 0.0f));
}
}   // namespace ns_SubBound_CreateMultiBound
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
