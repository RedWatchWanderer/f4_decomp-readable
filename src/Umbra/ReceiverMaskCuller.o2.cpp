// Functions of Umbra/ReceiverMaskCuller in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <string.h>

// @f4 0x1428aa260
namespace ns_Umbra_ReceiverMaskCuller_addAABB {
namespace Umbra
{
class Vector3
{
 public:
    Vector3() : x(0.0f), y(0.0f), z(0.0f)
    {
    }

    float x;
    float y;
    float z;
};

class ReceiverMask
{
 public:
    void addAABB(const Vector3& mn, const Vector3& mx);
};

class ReceiverMaskCuller
{
 public:
    void addAABB(const Vector3& mn, const Vector3& mx);
    void computeLightSpaceAABB(Vector3& outMin, Vector3& outMax, const Vector3& mn, const Vector3& mx) const;

 private:
    unsigned char m_header[0xc0];
    ReceiverMask m_mask;
};

// src: PDB 1.10.155 0x1428aa260 (Umbra::ReceiverMaskCuller::addAABB)
void ReceiverMaskCuller::addAABB(const Vector3& mn, const Vector3& mx)
{
    Vector3 lsMin;
    Vector3 lsMax;
    computeLightSpaceAABB(lsMin, lsMax, mn, mx);
    m_mask.addAABB(lsMin, lsMax);
}
}
}   // namespace ns_Umbra_ReceiverMaskCuller_addAABB

// @f4 0x1428af060
namespace ns_Umbra_ReceiverMaskCuller_getWorldToLightClip {
void* Umbra_ReceiverMaskCuller_getWorldToLightClip(void* self) {
    return self;
}
}   // namespace ns_Umbra_ReceiverMaskCuller_getWorldToLightClip
