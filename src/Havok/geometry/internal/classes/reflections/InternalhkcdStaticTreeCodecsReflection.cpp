// Functions of Havok/geometry/internal/classes/reflections/InternalhkcdStaticTreeCodecsReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include <stdint.h>
#include <cstdint>

// @f4 0x141a976a0
extern unsigned char hkcdStaticTreeCodec3AxisClass[];

void* hkcdStaticTree_Codec3Axis_staticClass()
{
    return hkcdStaticTreeCodec3AxisClass;
}

// @f4 0x141a976b0
extern unsigned char hkcdStaticTreeCodec3Axis4Class[];

void* hkcdStaticTree_Codec3Axis4_staticClass()
{
    return hkcdStaticTreeCodec3Axis4Class;
}

// @f4 0x141a976c0
extern unsigned char hkcdStaticTreeCodec3Axis5Class[];

void* hkcdStaticTree_Codec3Axis5_staticClass()
{
    return hkcdStaticTreeCodec3Axis5Class;
}

// @f4 0x141a976d0
extern unsigned char hkcdStaticTreeCodec3Axis6Class[];

void* hkcdStaticTree_Codec3Axis6_staticClass()
{
    return hkcdStaticTreeCodec3Axis6Class;
}

// @f4 0x141a976e0
extern unsigned char hkcdStaticTreeCodecRawClass[];

void* hkcdStaticTree_CodecRaw_staticClass()
{
    return hkcdStaticTreeCodecRawClass;
}

// @f4 0x141a976f0
namespace ns_cleanupLoadedObjecthkcdStaticTreeCodec3Axis {
class hkBaseObject {
public:
    virtual void cleanupLoadedObjecthkcdStaticTreeCodec3Axis5();
};

// src: PC_PDB_2019 0x141a976f0
void hkBaseObject::cleanupLoadedObjecthkcdStaticTreeCodec3Axis5() {}
}   // namespace ns_cleanupLoadedObjecthkcdStaticTreeCodec3Axis

// @f4 0x141a97700
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkcdStaticTreeCodec3Axis4() {
}

// @f4 0x141a97710
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkcdStaticTreeCodec3Axis5_InternalhkcdStaticTreeCodecsReflection() {
}

// @f4 0x141a97720
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkcdStaticTreeCodec3Axis6() {
}

// @f4 0x141a97730
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkcdStaticTreeCodecRaw() {
}

// @f4 0x142ae98f0
extern unsigned char hkcdStaticTree_Codec3Axis4Class_Members[];
extern unsigned char hkcdStaticTreeCodec3AxisClass[];
extern unsigned char hkcdStaticTreeCodec3Axis4Class[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdStaticTreeCodec3Axis4Class()
{
    hkClass_ctor(hkcdStaticTreeCodec3Axis4Class, "hkcdStaticTreeCodec3Axis4", hkcdStaticTreeCodec3AxisClass, 4, 0, 0, 0, 0, hkcdStaticTree_Codec3Axis4Class_Members, 1, 0, 0, 0, 0);
}

// @f4 0x142ae9960
extern unsigned char hkcdStaticTree_Codec3Axis5Class_Members[];
extern unsigned char hkcdStaticTreeCodec3AxisClass[];
extern unsigned char hkcdStaticTreeCodec3Axis5Class[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdStaticTreeCodec3Axis5Class()
{
    hkClass_ctor(hkcdStaticTreeCodec3Axis5Class, "hkcdStaticTreeCodec3Axis5", hkcdStaticTreeCodec3AxisClass, 5, 0, 0, 0, 0, hkcdStaticTree_Codec3Axis5Class_Members, 2, 0, 0, 0, 0);
}

// @f4 0x142ae99d0
extern unsigned char hkcdStaticTree_Codec3Axis6Class_Members[];
extern unsigned char hkcdStaticTreeCodec3AxisClass[];
extern unsigned char hkcdStaticTreeCodec3Axis6Class[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdStaticTreeCodec3Axis6Class()
{
    hkClass_ctor(hkcdStaticTreeCodec3Axis6Class, "hkcdStaticTreeCodec3Axis6", hkcdStaticTreeCodec3AxisClass, 6, 0, 0, 0, 0, hkcdStaticTree_Codec3Axis6Class_Members, 2, 0, 0, 0, 0);
}

// @f4 0x142ae9a40
extern unsigned char hkcdStaticTree_Codec3AxisClass_Members[];
extern unsigned char hkcdStaticTreeCodec3AxisClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdStaticTreeCodec3AxisClass()
{
    hkClass_ctor(hkcdStaticTreeCodec3AxisClass, "hkcdStaticTreeCodec3Axis", 0, 3, 0, 0, 0, 0, hkcdStaticTree_Codec3AxisClass_Members, 1, 0, 0, 0, 0);
}

// @f4 0x142ae9aa0
extern unsigned char hkcdStaticTree_CodecRawClass_Members[];
extern unsigned char hkcdStaticTreeCodecRawClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdStaticTreeCodecRawClass()
{
    hkClass_ctor(hkcdStaticTreeCodecRawClass, "hkcdStaticTreeCodecRaw", 0, 32, 0, 0, 0, 0, hkcdStaticTree_CodecRawClass_Members, 1, 0, 0, 0, 0);
}
