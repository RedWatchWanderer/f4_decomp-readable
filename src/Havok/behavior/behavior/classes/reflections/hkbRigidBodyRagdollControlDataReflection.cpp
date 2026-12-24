// Functions of Havok/behavior/behavior/classes/reflections/hkbRigidBodyRagdollControlDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <new>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <cstdint>

// @f4 0x141de9680
namespace ns_hkbKeyFrameControlData_staticClass {
extern unsigned char hkbKeyFrameControlDataClass[];

void* hkbKeyFrameControlData_staticClass()
{
    return hkbKeyFrameControlDataClass;
}
}   // namespace ns_hkbKeyFrameControlData_staticClass

// @f4 0x141de9690
namespace ns_hkbRigidBodyRagdollControlData_staticClass {
extern unsigned char hkbRigidBodyRagdollControlDataClass[];

void* hkbRigidBodyRagdollControlData_staticClass()
{
    return hkbRigidBodyRagdollControlDataClass;
}
}   // namespace ns_hkbRigidBodyRagdollControlData_staticClass

// @f4 0x141de96a0
namespace ns_finishLoadedObjecthkbKeyFrameControlData {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkbKeyFrameControlData() {
}
}   // namespace ns_finishLoadedObjecthkbKeyFrameControlData

// @f4 0x141de96b0
namespace ns_cleanupLoadedObjecthkbKeyFrameControlData {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkbKeyFrameControlData() {
}
}   // namespace ns_cleanupLoadedObjecthkbKeyFrameControlData

// @f4 0x141de96c0
namespace ns_finishLoadedObjecthkbRigidBodyRagdollControlData {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkbRigidBodyRagdollControlData() {
}
}   // namespace ns_finishLoadedObjecthkbRigidBodyRagdollControlData

// @f4 0x141de96d0
namespace ns_cleanupLoadedObjecthkbRigidBodyRagdollControlData {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkbRigidBodyRagdollControlData() {
}
}   // namespace ns_cleanupLoadedObjecthkbRigidBodyRagdollControlData

// @f4 0x141de96e0
namespace ns_hkbKeyFrameControlData_ctor {
struct Obj
{
    void* hkbKeyFrameControlData_ctor();
};

void* Obj::hkbKeyFrameControlData_ctor()
{
    return this;
}
}   // namespace ns_hkbKeyFrameControlData_ctor

// @f4 0x141de96f0
namespace ns_hkbRigidBodyRagdollControlData_ctor {
// src: PC_PDB_2019 0x141de96f0
class hkFinishLoadedObjectFlag { public: int m_finishing; };
class hkbRigidBodyRagdollControlData {
public:
    hkbRigidBodyRagdollControlData(class hkFinishLoadedObjectFlag);
};

hkbRigidBodyRagdollControlData::hkbRigidBodyRagdollControlData(class hkFinishLoadedObjectFlag)
{
}
}   // namespace ns_hkbRigidBodyRagdollControlData_ctor

// @f4 0x141de9700
namespace ns_hkbKeyFrameControlData_operator_new {
// src: PC_PDB_2019 0x141de9700
class hkbRigidBodyRagdollControlData {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbRigidBodyRagdollControlData::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace ns_hkbKeyFrameControlData_operator_new

// @f4 0x141de9710
namespace ns_hkbRigidBodyRagdollControlData_operator_new {
void* hkbRigidBodyRagdollControlData_operator_new(__int64, void* p)
{
    return p;
}
}   // namespace ns_hkbRigidBodyRagdollControlData_operator_new

// @f4 0x142b015b0
namespace ns_init_hkbKeyFrameControlDataClass {
extern unsigned char hkbKeyFrameControlDataClass_Members[];
extern const char hkbKeyFrameControlData_Default[];
extern unsigned char hkbKeyFrameControlDataClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, const char*, int64_t, int, int);

void init_hkbKeyFrameControlDataClass()
{
    hkClass_ctor(hkbKeyFrameControlDataClass, "hkbKeyFrameControlData", 0, 48, 0, 0, 0, 0, hkbKeyFrameControlDataClass_Members, 12, hkbKeyFrameControlData_Default, 0, 0, 0);
}
}   // namespace ns_init_hkbKeyFrameControlDataClass

// @f4 0x142b01620
namespace ns_init_hkbRigidBodyRagdollControlDataClass {
extern unsigned char hkbRigidBodyRagdollControlData_Default[];
extern unsigned char hkbRigidBodyRagdollControlDataClass_Members[];
extern unsigned char hkbRigidBodyRagdollControlDataClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbRigidBodyRagdollControlDataClass()
{
    hkClass_ctor(hkbRigidBodyRagdollControlDataClass, "hkbRigidBodyRagdollControlData", 0, 64, 0, 0, 0, 0, hkbRigidBodyRagdollControlDataClass_Members, 2, hkbRigidBodyRagdollControlData_Default, 0, 0, 2);
}
}   // namespace ns_init_hkbRigidBodyRagdollControlDataClass
