// Functions of Havok/behavior/behavior/classes/reflections/hkbFootIkControlDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>

// @f4 0x141de8d80
namespace ns_hkbFootIkControlData_staticClass {
extern unsigned char hkbFootIkControlDataClass[];

void* hkbFootIkControlData_staticClass()
{
    return hkbFootIkControlDataClass;
}
}   // namespace ns_hkbFootIkControlData_staticClass

// @f4 0x141de8d90
namespace ns_finishLoadedObjecthkbFootIkControlData {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkbFootIkControlData() {
}
}   // namespace ns_finishLoadedObjecthkbFootIkControlData

// @f4 0x141de8da0
namespace ns_cleanupLoadedObjecthkbFootIkControlData {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkbFootIkControlData() {
}
}   // namespace ns_cleanupLoadedObjecthkbFootIkControlData

// @f4 0x141de8db0
namespace ns_hkbFootIkControlData_ctor {
struct Obj
{
    void* hkbFootIkControlData_ctor();
};

void* Obj::hkbFootIkControlData_ctor()
{
    return this;
}
}   // namespace ns_hkbFootIkControlData_ctor

// @f4 0x141de8dc0
namespace ns_hkbFootIkGains_ctor {
// src: PC_PDB_2019 0x141de8dc0
class hkFinishLoadedObjectFlag { public: int m_finishing; };
class hkbFootIkGains {
public:
    hkbFootIkGains(class hkFinishLoadedObjectFlag);
};

hkbFootIkGains::hkbFootIkGains(class hkFinishLoadedObjectFlag)
{
}
}   // namespace ns_hkbFootIkGains_ctor

// @f4 0x141de8dd0
namespace ns_hkbFootIkControlData_operator_new {
// src: PC_PDB_2019 0x141de8dd0
class hkbFootIkControlData {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbFootIkControlData::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace ns_hkbFootIkControlData_operator_new

// @f4 0x142b00d10
namespace ns_init_hkbFootIkControlDataClass {
extern unsigned char hkbFootIkControlData_Members[];
extern unsigned char hkbFootIkControlDataClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbFootIkControlDataClass()
{
    hkClass_ctor(hkbFootIkControlDataClass, "hkbFootIkControlData", 0, 80, 0, 0, 0, 0, hkbFootIkControlData_Members, 2, 0, 0, 0, 1);
}
}   // namespace ns_init_hkbFootIkControlDataClass
