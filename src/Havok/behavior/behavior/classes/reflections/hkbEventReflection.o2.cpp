// Functions of Havok/behavior/behavior/classes/reflections/hkbEventReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142ae6070
namespace ns_init_hkbEventBaseClass {
extern unsigned char hkbEventBase_Default[];
extern unsigned char hkbEventBaseEnums[];
extern unsigned char hkbEventBaseClass_Members[];
extern unsigned char hkbEventBaseClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, int);

void init_hkbEventBaseClass()
{
    hkClass_ctor(hkbEventBaseClass, "hkbEventBase", 0, 16, 0, 0, hkbEventBaseEnums, 1, hkbEventBaseClass_Members, 2, hkbEventBase_Default, 0, 0, 0);
}
}   // namespace ns_init_hkbEventBaseClass

// @f4 0x142ae60e0
namespace ns_init_hkbEventClass {
extern unsigned char hkbEvent_Members[];
extern unsigned char hkbEventClass[];
extern unsigned char hkbEventBaseClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbEventClass()
{
    hkClass_ctor(hkbEventClass, "hkbEvent", hkbEventBaseClass, 24, 0, 0, 0, 0, hkbEvent_Members, 1, 0, 0, 0, 1);
}
}   // namespace ns_init_hkbEventClass

// @f4 0x142ae6150
namespace ns_init_hkbEventPropertyClass {
extern unsigned char hkbEventBaseClass[];
extern unsigned char hkbEventPropertyClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, uint32_t);

void init_hkbEventPropertyClass()
{
    hkClass_ctor(hkbEventPropertyClass, "hkbEventProperty", hkbEventBaseClass, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1);
}
}   // namespace ns_init_hkbEventPropertyClass
