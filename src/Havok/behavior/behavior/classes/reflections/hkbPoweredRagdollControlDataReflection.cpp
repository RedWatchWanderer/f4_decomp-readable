// Functions of Havok/behavior/behavior/classes/reflections/hkbPoweredRagdollControlDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <new>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <cstdint>

// @f4 0x141de9ab0
namespace ns_finishLoadedObjecthkbPoweredRagdollControlData {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkbPoweredRagdollControlData() {
}
}   // namespace ns_finishLoadedObjecthkbPoweredRagdollControlData

// @f4 0x141de9ac0
namespace ns_cleanupLoadedObjecthkbPoweredRagdollControlData {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkbPoweredRagdollControlData() {
}
}   // namespace ns_cleanupLoadedObjecthkbPoweredRagdollControlData

// @f4 0x141de9ad0
namespace ns_hkbPoweredRagdollControlData_ctor {
struct Obj
{
    void* hkbPoweredRagdollControlData_ctor();
};

void* Obj::hkbPoweredRagdollControlData_ctor()
{
    return this;
}
}   // namespace ns_hkbPoweredRagdollControlData_ctor

// @f4 0x141de9ae0
namespace ns_hkbPoweredRagdollControlData_operator_new {
// src: PC_PDB_2019 0x141de9ae0
class hkbPoweredRagdollControlData {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbPoweredRagdollControlData::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace ns_hkbPoweredRagdollControlData_operator_new

// @f4 0x142b01a20
namespace ns_init_hkbPoweredRagdollControlDataClass {
extern unsigned char hkbPoweredRagdollControlData_Default[];
extern unsigned char hkbPoweredRagdollControlDataClass_Members[];
extern unsigned char hkbPoweredRagdollControlDataClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbPoweredRagdollControlDataClass()
{
    hkClass_ctor(hkbPoweredRagdollControlDataClass, "hkbPoweredRagdollControlData", 0, 32, 0, 0, 0, 0, hkbPoweredRagdollControlDataClass_Members, 5, hkbPoweredRagdollControlData_Default, 0, 0, 3);
}
}   // namespace ns_init_hkbPoweredRagdollControlDataClass
