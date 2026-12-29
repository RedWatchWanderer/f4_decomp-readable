// Functions of Havok/physics/physics/classes/reflections/hknpMotionPropertiesReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141a5e700
void hknpMotionProperties_ctor_hkFinishLoadedObjectFlag(void* object);

void finishLoadedObjecthknpMotionProperties(void* object)
{
    if (object != 0)
        hknpMotionProperties_ctor_hkFinishLoadedObjectFlag(object);
}

// @f4 0x141a5e720
void cleanupLoadedObjecthknpMotionProperties()
{
}

// @f4 0x141a5e730
// src: PC_PDB_2019 0x141a5e730  static void* hknpMotionProperties::operator new(unsigned __int64, void* p)
void* hknpMotionProperties_operator_new(unsigned __int64 size, void* p)
{
    return p;
}

// @f4 0x142ae75f0
extern unsigned char hknpMotionPropertiesEnums[];
extern unsigned char hknpMotionProperties_Default[];
extern unsigned char hknpMotionPropertiesClass_Members[];
extern unsigned char hknpMotionPropertiesClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hknpMotionPropertiesClass()
{
    hkClass_ctor(hknpMotionPropertiesClass, "hknpMotionProperties", 0, 64, 0, 0, hknpMotionPropertiesEnums, 3, hknpMotionPropertiesClass_Members, 20, hknpMotionProperties_Default, 0, 0, 3);
}

// @f4 0x142ae7670
extern uint64_t hknpMotionPropertiesFlagsEnumEnum;
extern uint64_t hknpMotionPropertiesClass_Members_1_m_enum;

void init_hknpMotionPropertiesClass_Members()
{
    hknpMotionPropertiesClass_Members_1_m_enum = hknpMotionPropertiesFlagsEnumEnum;
}
