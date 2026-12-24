// Functions of Havok/physics/physics/dynamics/body/hknpBodyQuality in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <cstdint>

// @f4 0x1418eed00
namespace ns_hknpBodyQuality_ctor {
// src: PC_PDB_2019 0x1418eed00  hknpBodyQuality::hknpBodyQuality()
struct hknpBodyQuality_ctor
{
    hknpBodyQuality_ctor();
};

hknpBodyQuality_ctor::hknpBodyQuality_ctor()
{
}
}   // namespace ns_hknpBodyQuality_ctor

// @f4 0x1418eed10
namespace ns_hknpBodyQuality_initialize {
extern "C" void hkString_memSet(void* self, int flags, int size);

// src: PC_PDB_2019 0x1418eed10
class hknpBodyQuality {
public:
    void initialize(float unitScale);

private:
    int m_priority;
    uint32_t m_supportedFlags;
    uint32_t m_requestedFlags;
    float m_contactCachingRelativeMovementThreshold;
};

void hknpBodyQuality::initialize(float unitScale)
{
    hkString_memSet(this, 0, 0x10);
    m_supportedFlags = 0xffffffff;
    m_contactCachingRelativeMovementThreshold = 0.1f;
}
}   // namespace ns_hknpBodyQuality_initialize
