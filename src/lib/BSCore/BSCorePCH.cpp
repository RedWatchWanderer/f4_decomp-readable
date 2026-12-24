// Functions of lib/BSCore/BSCorePCH in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <string.h>
#include <windows.h>

// @f4 0x142aece30
namespace ns_init_std_Error_objects_int_Generic_object_BSCorePCH {
void atexit_std_Error_objects_int_Generic_object_BSCorePCH();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_BSCorePCH);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_BSCorePCH

// @f4 0x142aece40
namespace ns_init_std_Error_objects_int_Iostream_object_BSCorePCH {
void atexit_std_Error_objects_int_Iostream_object_BSCorePCH();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_BSCorePCH);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_BSCorePCH

// @f4 0x142aece50
namespace ns_init_std_Error_objects_int_System_object_BSCorePCH {
void atexit_std_Error_objects_int_System_object_BSCorePCH();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_BSCorePCH);
}
}   // namespace ns_init_std_Error_objects_int_System_object_BSCorePCH

// @f4 0x142aece80
namespace ns_init_DEG_10_BSCorePCH {
extern float DEG_1_BSCorePCH;
extern float DEG_10_BSCorePCH;

// Derives one global setting from another at startup.
void init_DEG_10_BSCorePCH()
{
    DEG_10_BSCorePCH = DEG_1_BSCorePCH * 10.0f;
}
}   // namespace ns_init_DEG_10_BSCorePCH

// @f4 0x142aecea0
namespace ns_init_DEG_120_BSCorePCH {
extern float DEG_1_BSCorePCH;
extern float DEG_120_BSCorePCH;

// Derives one global setting from another at startup.
void init_DEG_120_BSCorePCH()
{
    DEG_120_BSCorePCH = DEG_1_BSCorePCH * 120.0f;
}
}   // namespace ns_init_DEG_120_BSCorePCH

// @f4 0x142aecec0
namespace ns_init_DEG_135_BSCorePCH {
extern float DEG_1_BSCorePCH;
extern float DEG_135_BSCorePCH;

// Derives one global setting from another at startup.
void init_DEG_135_BSCorePCH()
{
    DEG_135_BSCorePCH = DEG_1_BSCorePCH * 135.0f;
}
}   // namespace ns_init_DEG_135_BSCorePCH

// @f4 0x142aecee0
namespace ns_init_DEG_150_BSCorePCH {
extern float DEG_1_BSCorePCH;
extern float DEG_150_BSCorePCH;

// Derives one global setting from another at startup.
void init_DEG_150_BSCorePCH()
{
    DEG_150_BSCorePCH = DEG_1_BSCorePCH * 150.0f;
}
}   // namespace ns_init_DEG_150_BSCorePCH

// @f4 0x142aecf00
namespace ns_init_DEG_15_BSCorePCH {
extern float DEG_1_BSCorePCH;
extern float DEG_15_BSCorePCH;

// Derives one global setting from another at startup.
void init_DEG_15_BSCorePCH()
{
    DEG_15_BSCorePCH = DEG_1_BSCorePCH * 15.0f;
}
}   // namespace ns_init_DEG_15_BSCorePCH

// @f4 0x142aecf20
namespace ns_init_DEG_180_BSCorePCH {
extern float DEG_1_BSCorePCH;
extern float DEG_180_BSCorePCH;

// Derives one global setting from another at startup.
void init_DEG_180_BSCorePCH()
{
    DEG_180_BSCorePCH = DEG_1_BSCorePCH * 180.0f;
}
}   // namespace ns_init_DEG_180_BSCorePCH

// @f4 0x142aecf40
namespace ns_init_DEG_1_BSCorePCH {
extern float DEG_TO_RAD_BSCorePCH;
extern float DEG_1_BSCorePCH;

void init_DEG_1_BSCorePCH()
{
    DEG_1_BSCorePCH = DEG_TO_RAD_BSCorePCH;
}
}   // namespace ns_init_DEG_1_BSCorePCH

// @f4 0x142aecf60
namespace ns_init_DEG_270_BSCorePCH {
extern float DEG_1_BSCorePCH;
extern float DEG_270_BSCorePCH;

// Derives one global setting from another at startup.
void init_DEG_270_BSCorePCH()
{
    DEG_270_BSCorePCH = DEG_1_BSCorePCH * 270.0f;
}
}   // namespace ns_init_DEG_270_BSCorePCH

// @f4 0x142aecf80
namespace ns_init_DEG_30_BSCorePCH {
extern float DEG_1_BSCorePCH;
extern float DEG_30_BSCorePCH;

// Derives one global setting from another at startup.
void init_DEG_30_BSCorePCH()
{
    DEG_30_BSCorePCH = DEG_1_BSCorePCH * 30.0f;
}
}   // namespace ns_init_DEG_30_BSCorePCH

// @f4 0x142aecfa0
namespace ns_init_DEG_360_BSCorePCH {
extern float DEG_1_BSCorePCH;
extern float DEG_360_BSCorePCH;

// Derives one global setting from another at startup.
void init_DEG_360_BSCorePCH()
{
    DEG_360_BSCorePCH = DEG_1_BSCorePCH * 360.0f;
}
}   // namespace ns_init_DEG_360_BSCorePCH

// @f4 0x142aecfc0
namespace ns_init_DEG_45_BSCorePCH {
extern float DEG_1_BSCorePCH;
extern float DEG_45_BSCorePCH;

// Derives one global setting from another at startup.
void init_DEG_45_BSCorePCH()
{
    DEG_45_BSCorePCH = DEG_1_BSCorePCH * 45.0f;
}
}   // namespace ns_init_DEG_45_BSCorePCH

// @f4 0x142aecfe0
namespace ns_init_DEG_5_BSCorePCH {
extern float DEG_1_BSCorePCH;
extern float DEG_5_BSCorePCH;

// Derives one global setting from another at startup.
void init_DEG_5_BSCorePCH()
{
    DEG_5_BSCorePCH = DEG_1_BSCorePCH * 5.0f;
}
}   // namespace ns_init_DEG_5_BSCorePCH
