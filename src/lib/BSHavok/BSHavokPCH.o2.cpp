// Functions of lib/BSHavok/BSHavokPCH in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <xmmintrin.h>

// @f4 0x142af8f70
namespace ns_init_std_Error_objects_int_Generic_object_BSHavokPCH {
void atexit_std_Error_objects_int_Generic_object_BSHavokPCH();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_BSHavokPCH);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_BSHavokPCH

// @f4 0x142af8f80
namespace ns_init_std_Error_objects_int_Iostream_object_BSHavokPCH {
void atexit_std_Error_objects_int_Iostream_object_BSHavokPCH();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_BSHavokPCH);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_BSHavokPCH

// @f4 0x142af8f90
namespace ns_init_std_Error_objects_int_System_object_BSHavokPCH {
void atexit_std_Error_objects_int_System_object_BSHavokPCH();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_BSHavokPCH);
}
}   // namespace ns_init_std_Error_objects_int_System_object_BSHavokPCH

// @f4 0x142af8fc0
namespace ns_init_DEG_10_BSHavokPCH {
extern float DEG_1_BSHavokPCH;
extern float DEG_10_BSHavokPCH;

// Derives one global setting from another at startup.
void init_DEG_10_BSHavokPCH()
{
    DEG_10_BSHavokPCH = DEG_1_BSHavokPCH * 10.0f;
}
}   // namespace ns_init_DEG_10_BSHavokPCH

// @f4 0x142af8fe0
namespace ns_init_DEG_120_BSHavokPCH {
extern float DEG_1_BSHavokPCH;
extern float DEG_120_BSHavokPCH;

// Derives one global setting from another at startup.
void init_DEG_120_BSHavokPCH()
{
    DEG_120_BSHavokPCH = DEG_1_BSHavokPCH * 120.0f;
}
}   // namespace ns_init_DEG_120_BSHavokPCH
