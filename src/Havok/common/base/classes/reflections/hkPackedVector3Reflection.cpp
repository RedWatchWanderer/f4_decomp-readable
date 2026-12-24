// Functions of Havok/common/base/classes/reflections/hkPackedVector3Reflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>

// @f4 0x141de8b50
namespace ns_hkPackedVector3_staticClass {
extern unsigned char hkPackedVector3Class[];

void* hkPackedVector3_staticClass()
{
    return hkPackedVector3Class;
}
}   // namespace ns_hkPackedVector3_staticClass

// @f4 0x141de8b60
namespace ns_hkPackedVector8_3_staticClass {
extern unsigned char hkPackedVector8_3Class[];

void* hkPackedVector8_3_staticClass()
{
    return hkPackedVector8_3Class;
}
}   // namespace ns_hkPackedVector8_3_staticClass

// @f4 0x141de8b70
namespace ns_cleanupLoadedObjecthkPackedVector3 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkPackedVector3() {
}
}   // namespace ns_cleanupLoadedObjecthkPackedVector3

// @f4 0x141de8b80
namespace ns_cleanupLoadedObjecthkPackedVector8_3 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkPackedVector8_3() {
}
}   // namespace ns_cleanupLoadedObjecthkPackedVector8_3

// @f4 0x142b008b0
namespace ns_init_hkPackedVector3Class {
extern unsigned char hkPackedVector3Class_Members[];
extern unsigned char hkPackedVector3Class[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkPackedVector3Class()
{
    hkClass_ctor(hkPackedVector3Class, "hkPackedVector3", 0, 8, 0, 0, 0, 0, hkPackedVector3Class_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkPackedVector3Class

// @f4 0x142b00910
namespace ns_init_hkPackedVector8_3Class {
// Type descriptions filled in by the registration helper below.
extern uint8_t hkPackedVector8_3Class[];
extern uint8_t hkPackedVector8_3Class_Members[];

void hkClass_ctor(void* dst, const char* name, void* p2, uint32_t size,
                   uint64_t a5, uint32_t a6, uint64_t a7, uint32_t a8,
                   const void* info, uint32_t flags, uint64_t a11, uint64_t a12,
                   uint32_t a13, uint32_t a14);

// src: "hkPackedVector8_3" string in the executable
void RegisterHavokPackedVector8_3()
{
    hkClass_ctor(&hkPackedVector8_3Class, "hkPackedVector8_3", 0, 4,
                  0, 0, 0, 0, &hkPackedVector8_3Class_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkPackedVector8_3Class
