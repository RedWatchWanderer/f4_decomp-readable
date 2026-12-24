// Functions of bshavok/DecalCaster in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141da5810
namespace ns_DecalCaster_QLargeDecalWidth {
extern float real_43800000;

float DecalCaster_QLargeDecalWidth()
{
    return real_43800000;
}
}   // namespace ns_DecalCaster_QLargeDecalWidth

// @f4 0x141da5820
namespace ns_DecalCaster_QSmallDecalWidth {
extern float real_42000000;

float DecalCaster_QSmallDecalWidth()
{
    return real_42000000;
}
}   // namespace ns_DecalCaster_QSmallDecalWidth

// @f4 0x141da5830
namespace ns_DecalCaster_GenerateDecalLayerCollisions {
// DecalCaster_GenerateDecalLayerCollisions: choose a bit mask for the given variant and, when requested,
// clear the reserved bit groups from it.
uint64_t DecalCaster_GenerateDecalLayerCollisions(int index, bool filter)
{
    uint64_t mask = 0;
    switch (index)
    {
    case 0:
        mask = 0x20026636ULL;
        break;
    case 1:
        mask = 0x340000100ULL;
        break;
    }

    if (filter)
        return mask & 0xfffffffcfffffeffULL;
    return mask;
}
}   // namespace ns_DecalCaster_GenerateDecalLayerCollisions
