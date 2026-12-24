// Functions of lib/BSCore/BSCorePCH in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x142aed000
namespace ns_init_DEG_60_BSCorePCH {
extern float DEG_1_BSCorePCH;
extern float DEG_60_BSCorePCH;

// Derives one global setting from another at startup.
void init_DEG_60_BSCorePCH()
{
    DEG_60_BSCorePCH = DEG_1_BSCorePCH * 60.0f;
}
}   // namespace ns_init_DEG_60_BSCorePCH

// @f4 0x142aed020
namespace ns_init_DEG_75_BSCorePCH {
extern float DEG_1_BSCorePCH;
extern float DEG_75_BSCorePCH;

// Derives one global setting from another at startup.
void init_DEG_75_BSCorePCH()
{
    DEG_75_BSCorePCH = DEG_1_BSCorePCH * 75.0f;
}
}   // namespace ns_init_DEG_75_BSCorePCH

// @f4 0x142aed040
namespace ns_init_DEG_90_BSCorePCH {
extern float DEG_1_BSCorePCH;
extern float DEG_90_BSCorePCH;

// Derives one global setting from another at startup.
void init_DEG_90_BSCorePCH()
{
    DEG_90_BSCorePCH = DEG_1_BSCorePCH * 90.0f;
}
}   // namespace ns_init_DEG_90_BSCorePCH

// @f4 0x142bfd3e0
namespace ns_atexit_std_Error_objects_int_Generic_object_BSCorePCH {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_BSCorePCH()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_BSCorePCH

// @f4 0x142bfd3f0
namespace ns_atexit_std_Error_objects_int_Iostream_object_BSCorePCH {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_BSCorePCH()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_BSCorePCH

// @f4 0x142bfd400
namespace ns_atexit_std_Error_objects_int_System_object_BSCorePCH {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_BSCorePCH()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_BSCorePCH
