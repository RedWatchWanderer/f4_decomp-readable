// Functions of lib/NiMain/NiMainPCH in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <intrin.h>
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x142aef6f0
namespace ns_init_std_Error_objects_int_Generic_object_NiMainPCH {
void atexit_std_Error_objects_int_Generic_object_NiMainPCH();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_NiMainPCH);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_NiMainPCH

// @f4 0x142aef700
namespace ns_init_std_Error_objects_int_Iostream_object_NiMainPCH {
void atexit_std_Error_objects_int_Iostream_object_NiMainPCH();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_NiMainPCH);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_NiMainPCH

// @f4 0x142aef710
namespace ns_init_std_Error_objects_int_System_object_NiMainPCH {
void atexit_std_Error_objects_int_System_object_NiMainPCH();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_NiMainPCH);
}
}   // namespace ns_init_std_Error_objects_int_System_object_NiMainPCH

// @f4 0x142aef740
namespace ns_init_DEG_10_NiMainPCH {
extern float DEG_1_NiMainPCH;
extern float DEG_10_NiMainPCH;

// Derives one global setting from another at startup.
void init_DEG_10_NiMainPCH()
{
    DEG_10_NiMainPCH = DEG_1_NiMainPCH * 10.0f;
}
}   // namespace ns_init_DEG_10_NiMainPCH

// @f4 0x142aef760
namespace ns_init_DEG_120_NiMainPCH {
extern float DEG_1_NiMainPCH;
extern float DEG_120_NiMainPCH;

// Derives one global setting from another at startup.
void init_DEG_120_NiMainPCH()
{
    DEG_120_NiMainPCH = DEG_1_NiMainPCH * 120.0f;
}
}   // namespace ns_init_DEG_120_NiMainPCH

// @f4 0x142aef780
namespace ns_init_DEG_135_NiMainPCH {
extern float DEG_1_NiMainPCH;
extern float DEG_135_NiMainPCH;

// Derives one global setting from another at startup.
void init_DEG_135_NiMainPCH()
{
    DEG_135_NiMainPCH = DEG_1_NiMainPCH * 135.0f;
}
}   // namespace ns_init_DEG_135_NiMainPCH

// @f4 0x142aef7a0
namespace ns_init_DEG_150_NiMainPCH {
extern float DEG_1_NiMainPCH;
extern float DEG_150_NiMainPCH;

// Derives one global setting from another at startup.
void init_DEG_150_NiMainPCH()
{
    DEG_150_NiMainPCH = DEG_1_NiMainPCH * 150.0f;
}
}   // namespace ns_init_DEG_150_NiMainPCH

// @f4 0x142aef7c0
namespace ns_init_DEG_15_NiMainPCH {
extern float DEG_1_NiMainPCH;
extern float DEG_15_NiMainPCH;

// Derives one global setting from another at startup.
void init_DEG_15_NiMainPCH()
{
    DEG_15_NiMainPCH = DEG_1_NiMainPCH * 15.0f;
}
}   // namespace ns_init_DEG_15_NiMainPCH

// @f4 0x142aef7e0
namespace ns_init_DEG_180_NiMainPCH {
extern float DEG_1_NiMainPCH;
extern float DEG_180_NiMainPCH;

// Derives one global setting from another at startup.
void init_DEG_180_NiMainPCH()
{
    DEG_180_NiMainPCH = DEG_1_NiMainPCH * 180.0f;
}
}   // namespace ns_init_DEG_180_NiMainPCH

// @f4 0x142aef800
namespace ns_init_DEG_1_NiMainPCH {
extern float DEG_TO_RAD_NiMainPCH;
extern float DEG_1_NiMainPCH;

void init_DEG_1_NiMainPCH()
{
    DEG_1_NiMainPCH = DEG_TO_RAD_NiMainPCH;
}
}   // namespace ns_init_DEG_1_NiMainPCH

// @f4 0x142aef820
namespace ns_init_DEG_270_NiMainPCH {
extern float DEG_1_NiMainPCH;
extern float DEG_270_NiMainPCH;

// Derives one global setting from another at startup.
void init_DEG_270_NiMainPCH()
{
    DEG_270_NiMainPCH = DEG_1_NiMainPCH * 270.0f;
}
}   // namespace ns_init_DEG_270_NiMainPCH

// @f4 0x142aef840
namespace ns_init_DEG_30_NiMainPCH {
extern float DEG_1_NiMainPCH;
extern float DEG_30_NiMainPCH;

// Derives one global setting from another at startup.
void init_DEG_30_NiMainPCH()
{
    DEG_30_NiMainPCH = DEG_1_NiMainPCH * 30.0f;
}
}   // namespace ns_init_DEG_30_NiMainPCH

// @f4 0x142aef860
namespace ns_init_DEG_360_NiMainPCH {
extern float DEG_1_NiMainPCH;
extern float DEG_360_NiMainPCH;

// Derives one global setting from another at startup.
void init_DEG_360_NiMainPCH()
{
    DEG_360_NiMainPCH = DEG_1_NiMainPCH * 360.0f;
}
}   // namespace ns_init_DEG_360_NiMainPCH

// @f4 0x142aef880
namespace ns_init_DEG_45_NiMainPCH {
extern float DEG_1_NiMainPCH;
extern float DEG_45_NiMainPCH;

// Derives one global setting from another at startup.
void init_DEG_45_NiMainPCH()
{
    DEG_45_NiMainPCH = DEG_1_NiMainPCH * 45.0f;
}
}   // namespace ns_init_DEG_45_NiMainPCH

// @f4 0x142aef8a0
namespace ns_init_DEG_5_NiMainPCH {
extern float DEG_1_NiMainPCH;
extern float DEG_5_NiMainPCH;

// Derives one global setting from another at startup.
void init_DEG_5_NiMainPCH()
{
    DEG_5_NiMainPCH = DEG_1_NiMainPCH * 5.0f;
}
}   // namespace ns_init_DEG_5_NiMainPCH

// @f4 0x142aef8c0
namespace ns_init_DEG_60_NiMainPCH {
extern float DEG_1_NiMainPCH;
extern float DEG_60_NiMainPCH;

// Derives one global setting from another at startup.
void init_DEG_60_NiMainPCH()
{
    DEG_60_NiMainPCH = DEG_1_NiMainPCH * 60.0f;
}
}   // namespace ns_init_DEG_60_NiMainPCH

// @f4 0x142aef8e0
namespace ns_init_DEG_75_NiMainPCH {
extern float DEG_1_NiMainPCH;
extern float DEG_75_NiMainPCH;

// Derives one global setting from another at startup.
void init_DEG_75_NiMainPCH()
{
    DEG_75_NiMainPCH = DEG_1_NiMainPCH * 75.0f;
}
}   // namespace ns_init_DEG_75_NiMainPCH

// @f4 0x142aef900
namespace ns_init_DEG_90_NiMainPCH {
extern float DEG_1_NiMainPCH;
extern float DEG_90_NiMainPCH;

// Derives one global setting from another at startup.
void init_DEG_90_NiMainPCH()
{
    DEG_90_NiMainPCH = DEG_1_NiMainPCH * 90.0f;
}
}   // namespace ns_init_DEG_90_NiMainPCH

// @f4 0x142bfe0a0
namespace ns_atexit_std_Error_objects_int_Generic_object_NiMainPCH {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_NiMainPCH()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_NiMainPCH

// @f4 0x142bfe0b0
namespace ns_atexit_std_Error_objects_int_Iostream_object_NiMainPCH {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_NiMainPCH()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_NiMainPCH

// @f4 0x142bfe0c0
namespace ns_atexit_std_Error_objects_int_System_object_NiMainPCH {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_NiMainPCH()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_NiMainPCH
