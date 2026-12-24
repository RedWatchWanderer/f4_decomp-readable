// Functions of lib/BSSystem/BSSystemPCH in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x142aee380
namespace ns_init_std_Error_objects_int_Generic_object_BSSystemPCH {
void atexit_std_Error_objects_int_Generic_object_BSSystemPCH();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_BSSystemPCH);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_BSSystemPCH

// @f4 0x142aee390
namespace ns_init_std_Error_objects_int_Iostream_object_BSSystemPCH {
void atexit_std_Error_objects_int_Iostream_object_BSSystemPCH();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_BSSystemPCH);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_BSSystemPCH

// @f4 0x142aee3a0
namespace ns_init_std_Error_objects_int_System_object_BSSystemPCH {
void atexit_std_Error_objects_int_System_object_BSSystemPCH();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_BSSystemPCH);
}
}   // namespace ns_init_std_Error_objects_int_System_object_BSSystemPCH

// @f4 0x142aee3d0
namespace ns_init_DEG_10_BSSystemPCH {
extern float DEG_1_BSSystemPCH;
extern float DEG_10_BSSystemPCH;

// Derives one global setting from another at startup.
void init_DEG_10_BSSystemPCH()
{
    DEG_10_BSSystemPCH = DEG_1_BSSystemPCH * 10.0f;
}
}   // namespace ns_init_DEG_10_BSSystemPCH

// @f4 0x142aee3f0
namespace ns_init_DEG_120_BSSystemPCH {
extern float DEG_1_BSSystemPCH;
extern float DEG_120_BSSystemPCH;

// Derives one global setting from another at startup.
void init_DEG_120_BSSystemPCH()
{
    DEG_120_BSSystemPCH = DEG_1_BSSystemPCH * 120.0f;
}
}   // namespace ns_init_DEG_120_BSSystemPCH

// @f4 0x142aee410
namespace ns_init_DEG_135_BSSystemPCH {
extern float DEG_1_BSSystemPCH;
extern float DEG_135_BSSystemPCH;

// Derives one global setting from another at startup.
void init_DEG_135_BSSystemPCH()
{
    DEG_135_BSSystemPCH = DEG_1_BSSystemPCH * 135.0f;
}
}   // namespace ns_init_DEG_135_BSSystemPCH

// @f4 0x142aee430
namespace ns_init_DEG_150_BSSystemPCH {
extern float DEG_1_BSSystemPCH;
extern float DEG_150_BSSystemPCH;

// Derives one global setting from another at startup.
void init_DEG_150_BSSystemPCH()
{
    DEG_150_BSSystemPCH = DEG_1_BSSystemPCH * 150.0f;
}
}   // namespace ns_init_DEG_150_BSSystemPCH

// @f4 0x142aee450
namespace ns_init_DEG_15_BSSystemPCH {
extern float DEG_1_BSSystemPCH;
extern float DEG_15_BSSystemPCH;

// Derives one global setting from another at startup.
void init_DEG_15_BSSystemPCH()
{
    DEG_15_BSSystemPCH = DEG_1_BSSystemPCH * 15.0f;
}
}   // namespace ns_init_DEG_15_BSSystemPCH

// @f4 0x142aee470
namespace ns_init_DEG_180_BSSystemPCH {
extern float DEG_1_BSSystemPCH;
extern float DEG_180_BSSystemPCH;

// Derives one global setting from another at startup.
void init_DEG_180_BSSystemPCH()
{
    DEG_180_BSSystemPCH = DEG_1_BSSystemPCH * 180.0f;
}
}   // namespace ns_init_DEG_180_BSSystemPCH

// @f4 0x142aee490
namespace ns_init_DEG_1_BSSystemPCH {
extern float DEG_TO_RAD_BSSystemPCH;
extern float DEG_1_BSSystemPCH;

void init_DEG_1_BSSystemPCH()
{
    DEG_1_BSSystemPCH = DEG_TO_RAD_BSSystemPCH;
}
}   // namespace ns_init_DEG_1_BSSystemPCH

// @f4 0x142aee4b0
namespace ns_init_DEG_270_BSSystemPCH {
extern float DEG_1_BSSystemPCH;
extern float DEG_270_BSSystemPCH;

// Derives one global setting from another at startup.
void init_DEG_270_BSSystemPCH()
{
    DEG_270_BSSystemPCH = DEG_1_BSSystemPCH * 270.0f;
}
}   // namespace ns_init_DEG_270_BSSystemPCH

// @f4 0x142aee4d0
namespace ns_init_DEG_30_BSSystemPCH {
extern float DEG_1_BSSystemPCH;
extern float DEG_30_BSSystemPCH;

// Derives one global setting from another at startup.
void init_DEG_30_BSSystemPCH()
{
    DEG_30_BSSystemPCH = DEG_1_BSSystemPCH * 30.0f;
}
}   // namespace ns_init_DEG_30_BSSystemPCH

// @f4 0x142aee4f0
namespace ns_init_DEG_360_BSSystemPCH {
extern float DEG_1_BSSystemPCH;
extern float DEG_360_BSSystemPCH;

// Derives one global setting from another at startup.
void init_DEG_360_BSSystemPCH()
{
    DEG_360_BSSystemPCH = DEG_1_BSSystemPCH * 360.0f;
}
}   // namespace ns_init_DEG_360_BSSystemPCH

// @f4 0x142aee510
namespace ns_init_DEG_45_BSSystemPCH {
extern float DEG_1_BSSystemPCH;
extern float DEG_45_BSSystemPCH;

// Derives one global setting from another at startup.
void init_DEG_45_BSSystemPCH()
{
    DEG_45_BSSystemPCH = DEG_1_BSSystemPCH * 45.0f;
}
}   // namespace ns_init_DEG_45_BSSystemPCH

// @f4 0x142aee530
namespace ns_init_DEG_5_BSSystemPCH {
extern float DEG_1_BSSystemPCH;
extern float DEG_5_BSSystemPCH;

// Derives one global setting from another at startup.
void init_DEG_5_BSSystemPCH()
{
    DEG_5_BSSystemPCH = DEG_1_BSSystemPCH * 5.0f;
}
}   // namespace ns_init_DEG_5_BSSystemPCH

// @f4 0x142aee550
namespace ns_init_DEG_60_BSSystemPCH {
extern float DEG_1_BSSystemPCH;
extern float DEG_60_BSSystemPCH;

// Derives one global setting from another at startup.
void init_DEG_60_BSSystemPCH()
{
    DEG_60_BSSystemPCH = DEG_1_BSSystemPCH * 60.0f;
}
}   // namespace ns_init_DEG_60_BSSystemPCH

// @f4 0x142aee570
namespace ns_init_DEG_75_BSSystemPCH {
extern float DEG_1_BSSystemPCH;
extern float DEG_75_BSSystemPCH;

// Derives one global setting from another at startup.
void init_DEG_75_BSSystemPCH()
{
    DEG_75_BSSystemPCH = DEG_1_BSSystemPCH * 75.0f;
}
}   // namespace ns_init_DEG_75_BSSystemPCH

// @f4 0x142aee590
namespace ns_init_DEG_90_BSSystemPCH {
extern float DEG_1_BSSystemPCH;
extern float DEG_90_BSSystemPCH;

// Derives one global setting from another at startup.
void init_DEG_90_BSSystemPCH()
{
    DEG_90_BSSystemPCH = DEG_1_BSSystemPCH * 90.0f;
}
}   // namespace ns_init_DEG_90_BSSystemPCH

// @f4 0x142bfdf00
namespace ns_atexit_std_Error_objects_int_Generic_object_BSSystemPCH {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_BSSystemPCH()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_BSSystemPCH

// @f4 0x142bfdf10
namespace ns_atexit_std_Error_objects_int_Iostream_object_BSSystemPCH {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_BSSystemPCH()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_BSSystemPCH

// @f4 0x142bfdf20
namespace ns_atexit_std_Error_objects_int_System_object_BSSystemPCH {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_BSSystemPCH()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_BSSystemPCH
