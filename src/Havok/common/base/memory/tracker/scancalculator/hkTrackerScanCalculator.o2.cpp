// Functions of Havok/common/base/memory/tracker/scancalculator/hkTrackerScanCalculator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <stdint.h>

// @f4 0x141ac0e80
namespace ns_hkTrackerScanCalculator_createSnapshot_hkTrackerScanCalculator {
struct Manager
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
};

extern void* hkMemoryTracker_s_singleton;

void hkTrackerTypeInit_registerTypes(Manager* manager);
uint64_t hkTrackerScanCalculator_createSnapshot_hkTrackerScanCalculator_2(uint64_t arg1, uint64_t arg2, uint64_t arg3);

uint64_t hkTrackerScanCalculator_createSnapshot_hkTrackerScanCalculator(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    hkTrackerTypeInit_registerTypes((*reinterpret_cast<Manager**>(&hkMemoryTracker_s_singleton)));
    uint64_t result = hkTrackerScanCalculator_createSnapshot_hkTrackerScanCalculator_2(arg1, arg2, arg3);
    if ((*reinterpret_cast<Manager**>(&hkMemoryTracker_s_singleton)) != 0)
        (*reinterpret_cast<Manager**>(&hkMemoryTracker_s_singleton))->unk38();
    return result;
}
}   // namespace ns_hkTrackerScanCalculator_createSnapshot_hkTrackerScanCalculator
