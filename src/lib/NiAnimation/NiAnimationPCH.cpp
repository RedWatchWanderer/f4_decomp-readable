// Functions of lib/NiAnimation/NiAnimationPCH in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x142af0d30
namespace ns_init_std_Error_objects_int_Generic_object_NiAnimationPCH {
void atexit_std_Error_objects_int_Generic_object_NiAnimationPCH();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_NiAnimationPCH);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_NiAnimationPCH

// @f4 0x142af0d40
namespace ns_init_std_Error_objects_int_Iostream_object_NiAnimationPCH {
void atexit_std_Error_objects_int_Iostream_object_NiAnimationPCH();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_NiAnimationPCH);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_NiAnimationPCH

// @f4 0x142af0d50
namespace ns_init_std_Error_objects_int_System_object_NiAnimationPCH {
void atexit_std_Error_objects_int_System_object_NiAnimationPCH();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_NiAnimationPCH);
}
}   // namespace ns_init_std_Error_objects_int_System_object_NiAnimationPCH

// @f4 0x142af0d80
namespace ns_init_DEG_10_NiAnimationPCH {
extern float DEG_1_NiAnimationPCH;
extern float DEG_10_NiAnimationPCH;

// Derives one global setting from another at startup.
void init_DEG_10_NiAnimationPCH()
{
    DEG_10_NiAnimationPCH = DEG_1_NiAnimationPCH * 10.0f;
}
}   // namespace ns_init_DEG_10_NiAnimationPCH

// @f4 0x142af0da0
namespace ns_init_DEG_120_NiAnimationPCH {
extern float DEG_1_NiAnimationPCH;
extern float DEG_120_NiAnimationPCH;

// Derives one global setting from another at startup.
void init_DEG_120_NiAnimationPCH()
{
    DEG_120_NiAnimationPCH = DEG_1_NiAnimationPCH * 120.0f;
}
}   // namespace ns_init_DEG_120_NiAnimationPCH

// @f4 0x142af0dc0
namespace ns_init_DEG_135_NiAnimationPCH {
extern float DEG_1_NiAnimationPCH;
extern float DEG_135_NiAnimationPCH;

// Derives one global setting from another at startup.
void init_DEG_135_NiAnimationPCH()
{
    DEG_135_NiAnimationPCH = DEG_1_NiAnimationPCH * 135.0f;
}
}   // namespace ns_init_DEG_135_NiAnimationPCH

// @f4 0x142af0de0
namespace ns_init_DEG_150_NiAnimationPCH {
extern float DEG_1_NiAnimationPCH;
extern float DEG_150_NiAnimationPCH;

// Derives one global setting from another at startup.
void init_DEG_150_NiAnimationPCH()
{
    DEG_150_NiAnimationPCH = DEG_1_NiAnimationPCH * 150.0f;
}
}   // namespace ns_init_DEG_150_NiAnimationPCH

// @f4 0x142af0e00
namespace ns_init_DEG_15_NiAnimationPCH {
extern float DEG_1_NiAnimationPCH;
extern float DEG_15_NiAnimationPCH;

// Derives one global setting from another at startup.
void init_DEG_15_NiAnimationPCH()
{
    DEG_15_NiAnimationPCH = DEG_1_NiAnimationPCH * 15.0f;
}
}   // namespace ns_init_DEG_15_NiAnimationPCH

// @f4 0x142af0e20
namespace ns_init_DEG_180_NiAnimationPCH {
extern float DEG_1_NiAnimationPCH;
extern float real_43340000;
extern float DEG_180_NiAnimationPCH;
// Scales the global value by the factor and stores the result.
void init_DEG_180_NiAnimationPCH()
{
    DEG_180_NiAnimationPCH = real_43340000 * DEG_1_NiAnimationPCH;
}
}   // namespace ns_init_DEG_180_NiAnimationPCH

// @f4 0x142af0e40
namespace ns_init_DEG_1_NiAnimationPCH {
extern float DEG_TO_RAD_NiAnimationPCH;
extern float DEG_1_NiAnimationPCH;

void init_DEG_1_NiAnimationPCH()
{
    DEG_1_NiAnimationPCH = DEG_TO_RAD_NiAnimationPCH;
}
}   // namespace ns_init_DEG_1_NiAnimationPCH

// @f4 0x142af0e60
namespace ns_init_DEG_270_NiAnimationPCH {
extern float DEG_1_NiAnimationPCH;
extern float DEG_270_NiAnimationPCH;

// Derives one global setting from another at startup.
void init_DEG_270_NiAnimationPCH()
{
    DEG_270_NiAnimationPCH = DEG_1_NiAnimationPCH * 270.0f;
}
}   // namespace ns_init_DEG_270_NiAnimationPCH

// @f4 0x142af0e80
namespace ns_init_DEG_30_NiAnimationPCH {
extern float DEG_1_NiAnimationPCH;
extern float DEG_30_NiAnimationPCH;

// Derives one global setting from another at startup.
void init_DEG_30_NiAnimationPCH()
{
    DEG_30_NiAnimationPCH = DEG_1_NiAnimationPCH * 30.0f;
}
}   // namespace ns_init_DEG_30_NiAnimationPCH

// @f4 0x142af0ea0
namespace ns_init_DEG_360_NiAnimationPCH {
extern float DEG_1_NiAnimationPCH;
extern float DEG_360_NiAnimationPCH;

// Derives one global setting from another at startup.
void init_DEG_360_NiAnimationPCH()
{
    DEG_360_NiAnimationPCH = DEG_1_NiAnimationPCH * 360.0f;
}
}   // namespace ns_init_DEG_360_NiAnimationPCH

// @f4 0x142af0ec0
namespace ns_init_DEG_45_NiAnimationPCH {
extern float DEG_1_NiAnimationPCH;
extern float DEG_45_NiAnimationPCH;

// Derives one global setting from another at startup.
void init_DEG_45_NiAnimationPCH()
{
    DEG_45_NiAnimationPCH = DEG_1_NiAnimationPCH * 45.0f;
}
}   // namespace ns_init_DEG_45_NiAnimationPCH

// @f4 0x142af0ee0
namespace ns_init_DEG_5_NiAnimationPCH {
extern float DEG_1_NiAnimationPCH;
extern float DEG_5_NiAnimationPCH;

// Derives one global setting from another at startup.
void init_DEG_5_NiAnimationPCH()
{
    DEG_5_NiAnimationPCH = DEG_1_NiAnimationPCH * 5.0f;
}
}   // namespace ns_init_DEG_5_NiAnimationPCH

// @f4 0x142af0f00
namespace ns_init_DEG_60_NiAnimationPCH {
extern float DEG_1_NiAnimationPCH;
extern float DEG_60_NiAnimationPCH;

// Derives one global setting from another at startup.
void init_DEG_60_NiAnimationPCH()
{
    DEG_60_NiAnimationPCH = DEG_1_NiAnimationPCH * 60.0f;
}
}   // namespace ns_init_DEG_60_NiAnimationPCH

// @f4 0x142af0f20
namespace ns_init_DEG_75_NiAnimationPCH {
extern float DEG_1_NiAnimationPCH;
extern float DEG_75_NiAnimationPCH;

// Derives one global setting from another at startup.
void init_DEG_75_NiAnimationPCH()
{
    DEG_75_NiAnimationPCH = DEG_1_NiAnimationPCH * 75.0f;
}
}   // namespace ns_init_DEG_75_NiAnimationPCH

// @f4 0x142af0f40
namespace ns_init_DEG_90_NiAnimationPCH {
extern float DEG_1_NiAnimationPCH;
extern float DEG_90_NiAnimationPCH;

// Derives one global setting from another at startup.
void init_DEG_90_NiAnimationPCH()
{
    DEG_90_NiAnimationPCH = DEG_1_NiAnimationPCH * 90.0f;
}
}   // namespace ns_init_DEG_90_NiAnimationPCH

// @f4 0x142bfe1f0
namespace ns_atexit_std_Error_objects_int_Generic_object_NiAnimationPCH {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_NiAnimationPCH()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_NiAnimationPCH

// @f4 0x142bfe200
namespace ns_atexit_std_Error_objects_int_Iostream_object_NiAnimationPCH {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_NiAnimationPCH()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_NiAnimationPCH

// @f4 0x142bfe210
namespace ns_atexit_std_Error_objects_int_System_object_NiAnimationPCH {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_NiAnimationPCH()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_NiAnimationPCH
