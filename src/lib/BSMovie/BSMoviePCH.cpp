// Functions of lib/BSMovie/BSMoviePCH in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xlocale>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x142b382e0
namespace ns_init_std_Error_objects_int_Generic_object_BSMoviePCH {
void atexit_std_Error_objects_int_Generic_object_BSMoviePCH();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_BSMoviePCH);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_BSMoviePCH

// @f4 0x142b382f0
namespace ns_init_std_Error_objects_int_Iostream_object_BSMoviePCH {
void atexit_std_Error_objects_int_Iostream_object_BSMoviePCH();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_BSMoviePCH);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_BSMoviePCH

// @f4 0x142b38300
namespace ns_init_std_Error_objects_int_System_object_BSMoviePCH {
void atexit_std_Error_objects_int_System_object_BSMoviePCH();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_BSMoviePCH);
}
}   // namespace ns_init_std_Error_objects_int_System_object_BSMoviePCH

// @f4 0x142b38310
namespace ns_init_std_num_put_id_char_BSMoviePCH {
extern std::locale::id std_num_put_id_char;
extern std::locale::id std_num_put_id_wchar_t;

// src: Imported std::locale::id constructor.
extern std::locale::id* (*const PTR)(std::locale::id* facetId, size_t value);

void init_std_num_put_id_char_BSMoviePCH()
{
    PTR(&std_num_put_id_char, 0);
}

void init_std_num_put_id_wchar_t_BSMoviePCH()
{
    PTR(&std_num_put_id_wchar_t, 0);
}
}   // namespace ns_init_std_num_put_id_char_BSMoviePCH

// @f4 0x142b38330
namespace ns_init_DEG_10_BSMoviePCH {
extern float DEG_1_BSMoviePCH;
extern float real_41200000;
extern float DEG_10_BSMoviePCH;

void init_DEG_10_BSMoviePCH()
{
	DEG_10_BSMoviePCH = real_41200000 * DEG_1_BSMoviePCH;
}
}   // namespace ns_init_DEG_10_BSMoviePCH

// @f4 0x142b38350
namespace ns_init_DEG_120_BSMoviePCH {
extern float DEG_1_BSMoviePCH;
extern float real_42f00000;
extern float DEG_120_BSMoviePCH;

void init_DEG_120_BSMoviePCH()
{
	DEG_120_BSMoviePCH = real_42f00000 * DEG_1_BSMoviePCH;
}
}   // namespace ns_init_DEG_120_BSMoviePCH

// @f4 0x142b38370
namespace ns_init_DEG_135_BSMoviePCH {
extern float DEG_1_BSMoviePCH;
extern float real_43070000;
extern float DEG_135_BSMoviePCH;

void init_DEG_135_BSMoviePCH()
{
	DEG_135_BSMoviePCH = real_43070000 * DEG_1_BSMoviePCH;
}
}   // namespace ns_init_DEG_135_BSMoviePCH

// @f4 0x142b38390
namespace ns_init_DEG_150_BSMoviePCH {
extern float DEG_1_BSMoviePCH;
extern float real_43160000;
extern float DEG_150_BSMoviePCH;

void init_DEG_150_BSMoviePCH()
{
	DEG_150_BSMoviePCH = real_43160000 * DEG_1_BSMoviePCH;
}
}   // namespace ns_init_DEG_150_BSMoviePCH

// @f4 0x142b383b0
namespace ns_init_DEG_15_BSMoviePCH {
extern float DEG_1_BSMoviePCH;
extern float real_41700000;
extern float DEG_15_BSMoviePCH;

void init_DEG_15_BSMoviePCH()
{
	DEG_15_BSMoviePCH = real_41700000 * DEG_1_BSMoviePCH;
}
}   // namespace ns_init_DEG_15_BSMoviePCH

// @f4 0x142b383d0
namespace ns_init_DEG_180_BSMoviePCH {
extern float DEG_1_BSMoviePCH;
extern float real_43340000;
extern float DEG_180_BSMoviePCH;

void init_DEG_180_BSMoviePCH()
{
	DEG_180_BSMoviePCH = real_43340000 * DEG_1_BSMoviePCH;
}
}   // namespace ns_init_DEG_180_BSMoviePCH

// @f4 0x142b383f0
namespace ns_init_DEG_1_BSMoviePCH {
extern float DEG_TO_RAD_BSMoviePCH;
extern float DEG_1_BSMoviePCH;

void init_DEG_1_BSMoviePCH()
{
    DEG_1_BSMoviePCH = DEG_TO_RAD_BSMoviePCH;
}
}   // namespace ns_init_DEG_1_BSMoviePCH

// @f4 0x142b38410
namespace ns_init_DEG_270_BSMoviePCH {
extern float DEG_1_BSMoviePCH;
extern float real_43870000;
extern float DEG_270_BSMoviePCH;

void init_DEG_270_BSMoviePCH()
{
	DEG_270_BSMoviePCH = real_43870000 * DEG_1_BSMoviePCH;
}
}   // namespace ns_init_DEG_270_BSMoviePCH

// @f4 0x142b38430
namespace ns_init_DEG_30_BSMoviePCH {
extern float DEG_1_BSMoviePCH;
extern float real_41f00000;
extern float DEG_30_BSMoviePCH;

void init_DEG_30_BSMoviePCH()
{
	DEG_30_BSMoviePCH = real_41f00000 * DEG_1_BSMoviePCH;
}
}   // namespace ns_init_DEG_30_BSMoviePCH

// @f4 0x142b38450
namespace ns_init_DEG_360_BSMoviePCH {
extern float DEG_1_BSMoviePCH;
extern float real_43b40000;
extern float DEG_360_BSMoviePCH;

void init_DEG_360_BSMoviePCH()
{
	DEG_360_BSMoviePCH = real_43b40000 * DEG_1_BSMoviePCH;
}
}   // namespace ns_init_DEG_360_BSMoviePCH

// @f4 0x142b38470
namespace ns_init_DEG_45_BSMoviePCH {
extern float DEG_1_BSMoviePCH;
extern float real_42340000;
extern float DEG_45_BSMoviePCH;

void init_DEG_45_BSMoviePCH()
{
	DEG_45_BSMoviePCH = real_42340000 * DEG_1_BSMoviePCH;
}
}   // namespace ns_init_DEG_45_BSMoviePCH

// @f4 0x142b38490
namespace ns_init_DEG_5_BSMoviePCH {
extern float DEG_1_BSMoviePCH;
extern float real_40a00000;
extern float DEG_5_BSMoviePCH;

void init_DEG_5_BSMoviePCH()
{
	DEG_5_BSMoviePCH = real_40a00000 * DEG_1_BSMoviePCH;
}
}   // namespace ns_init_DEG_5_BSMoviePCH

// @f4 0x142b384b0
namespace ns_init_DEG_60_BSMoviePCH {
extern float DEG_1_BSMoviePCH;
extern float real_42700000;
extern float DEG_60_BSMoviePCH;

void init_DEG_60_BSMoviePCH()
{
	DEG_60_BSMoviePCH = real_42700000 * DEG_1_BSMoviePCH;
}
}   // namespace ns_init_DEG_60_BSMoviePCH

// @f4 0x142b384d0
namespace ns_init_DEG_75_BSMoviePCH {
extern float DEG_1_BSMoviePCH;
extern float real_42960000;
extern float DEG_75_BSMoviePCH;

void init_DEG_75_BSMoviePCH()
{
	DEG_75_BSMoviePCH = real_42960000 * DEG_1_BSMoviePCH;
}
}   // namespace ns_init_DEG_75_BSMoviePCH

// @f4 0x142b384f0
namespace ns_init_DEG_90_BSMoviePCH {
extern float DEG_1_BSMoviePCH;
extern float real_42b40000;
extern float DEG_90_BSMoviePCH;

void init_DEG_90_BSMoviePCH()
{
	DEG_90_BSMoviePCH = real_42b40000 * DEG_1_BSMoviePCH;
}
}   // namespace ns_init_DEG_90_BSMoviePCH

// @f4 0x142c01d40
namespace ns_atexit_std_Error_objects_int_Generic_object_BSMoviePCH {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_BSMoviePCH()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_BSMoviePCH

// @f4 0x142c01d50
namespace ns_atexit_std_Error_objects_int_Iostream_object_BSMoviePCH {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_BSMoviePCH()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_BSMoviePCH

// @f4 0x142c01d60
namespace ns_atexit_std_Error_objects_int_System_object_BSMoviePCH {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_BSMoviePCH()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_BSMoviePCH
