// Functions of Havok/geometry/internal/classes/reflections/InternalhkcdDynamicTreeCodecsReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142ae94d0
namespace ns_init_hkcdDynamicTreeCodec18Class {
extern unsigned char hkcdDynamicTree_Codec18_Members[];
extern unsigned char hkcdDynamicTreeCodec18Class[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdDynamicTreeCodec18Class()
{
    hkClass_ctor(hkcdDynamicTreeCodec18Class, "hkcdDynamicTreeCodec18", 0, 18, 0, 0, 0, 0, hkcdDynamicTree_Codec18_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdDynamicTreeCodec18Class

// @f4 0x142ae9530
namespace ns_init_hkcdDynamicTreeCodec32Class {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;
struct hkClassInterface;

extern hkClass hkcdDynamicTreeCodec32Class;
extern const hkClassMember hkcdDynamicTree_Codec32_Members;

hkClass* hkClass_ctor(hkClass* type, const char* name, const hkClass* parent,
    int objectSize, const hkClassInterface* interfaces, int interfaceCount,
    const hkClassEnum* enums, int enumCount, const hkClassMember* members,
    int memberCount, const void* defaults, const hkCustomAttributes* attributes,
    uint32_t flags, int version);

void init_hkcdDynamicTreeCodec32Class()
{
    hkClass_ctor(&hkcdDynamicTreeCodec32Class, "hkcdDynamicTreeCodec32", 0, 32,
        0, 0, 0, 0, &hkcdDynamicTree_Codec32_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdDynamicTreeCodec32Class

// @f4 0x142ae9590
namespace ns_init_hkcdDynamicTreeCodecInt16Class {
extern unsigned char hkcdDynamicTree_CodecInt16_Members[];
extern unsigned char hkcdDynamicTreeCodecInt16Class[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdDynamicTreeCodecInt16Class()
{
    hkClass_ctor(hkcdDynamicTreeCodecInt16Class, "hkcdDynamicTreeCodecInt16", 0, 32, 0, 0, 0, 0, hkcdDynamicTree_CodecInt16_Members, 4, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdDynamicTreeCodecInt16Class

// @f4 0x142ae95f0
namespace ns_init_hkcdDynamicTreeCodecInt16IntAabbClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkcdDynamicTreeCodecInt16IntAabbClass;
extern const hkClass hkAabb16Class;

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkcdDynamicTreeCodecInt16IntAabb"); named like the bound hkClassInit_ siblings
void hkClassInit_hkcdDynamicTreeCodecInt16IntAabb()
{
    hkClass_ctor(&hkcdDynamicTreeCodecInt16IntAabbClass, "hkcdDynamicTreeCodecInt16IntAabb", &hkAabb16Class, 0x10, 0, 0,
                  0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdDynamicTreeCodecInt16IntAabbClass

// @f4 0x142ae9650
namespace ns_init_hkcdDynamicTreeCodecRawUintClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkcdDynamicTreeCodecRawUintClass;
extern const hkClass hkcdDynamicTreeCodecRawunsignedintClass;

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkcdDynamicTreeCodecRawUint"); named like the bound hkClassInit_ siblings
void hkClassInit_hkcdDynamicTreeCodecRawUint()
{
    hkClass_ctor(&hkcdDynamicTreeCodecRawUintClass, "hkcdDynamicTreeCodecRawUint", &hkcdDynamicTreeCodecRawunsignedintClass, 0x30, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdDynamicTreeCodecRawUintClass

// @f4 0x142ae96b0
namespace ns_init_hkcdDynamicTreeCodecRawUlongClass {
extern unsigned char hkcdDynamicTreeCodecRawUlongClass[];
extern unsigned char hkcdDynamicTreeCodecRawunsignedlongClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hkcdDynamicTreeCodecRawUlongClass()
{
    hkClass_ctor(hkcdDynamicTreeCodecRawUlongClass, "hkcdDynamicTreeCodecRawUlong", hkcdDynamicTreeCodecRawunsignedlongClass, 64, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdDynamicTreeCodecRawUlongClass

// @f4 0x142ae9710
namespace ns_init_hkcdDynamicTreeCodecRawunsignedintClass {
extern unsigned char hkcdDynamicTree_CodecRaw_unsigned_int_Members[];
extern unsigned char hkcdDynamicTreeCodecRawunsignedintClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdDynamicTreeCodecRawunsignedintClass()
{
    hkClass_ctor(hkcdDynamicTreeCodecRawunsignedintClass, "hkcdDynamicTreeCodecRawunsignedint", 0, 48, 0, 0, 0, 0, hkcdDynamicTree_CodecRaw_unsigned_int_Members, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdDynamicTreeCodecRawunsignedintClass

// @f4 0x142ae9770
namespace ns_init_hkcdDynamicTreeCodecRawunsignedlongClass {
extern unsigned char hkcdDynamicTree_CodecRaw_unsigned_int64_Members[];
extern unsigned char hkcdDynamicTreeCodecRawunsignedlongClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdDynamicTreeCodecRawunsignedlongClass()
{
    hkClass_ctor(hkcdDynamicTreeCodecRawunsignedlongClass, "hkcdDynamicTreeCodecRawunsignedlong", 0, 64, 0, 0, 0, 0, hkcdDynamicTree_CodecRaw_unsigned_int64_Members, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdDynamicTreeCodecRawunsignedlongClass
