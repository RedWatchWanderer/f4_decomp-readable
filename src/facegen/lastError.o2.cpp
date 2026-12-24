// Functions of facegen/lastError in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <new>

// @f4 0x142b50ae0
namespace ns_init_std_Error_objects_int_Generic_object_lastError {
void atexit_atonexit(void (*)());
void atexit_std_Error_objects_int_Generic_object_lastError();

void init_std_Error_objects_int_Generic_object_lastError()
{
    atexit_atonexit(atexit_std_Error_objects_int_Generic_object_lastError);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_lastError

// @f4 0x142b50af0
namespace ns_init_std_Error_objects_int_Iostream_object_lastError {
void atexit_std_Error_objects_int_Iostream_object_lastError();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_std_Error_objects_int_Iostream_object_lastError()
{
    atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_lastError);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_lastError

// @f4 0x142b50b00
namespace ns_init_std_Error_objects_int_System_object_lastError {
void atexit_std_Error_objects_int_System_object_lastError();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_std_Error_objects_int_System_object_lastError()
{
    atexit_atonexit(atexit_std_Error_objects_int_System_object_lastError);
}
}   // namespace ns_init_std_Error_objects_int_System_object_lastError

// @f4 0x142b50b10
namespace ns_init_std_num_put_id_lastError {
extern void* std_num_put_id;

void init_std_num_put_id_lastError()
{
    std_num_put_id = 0;
}
}   // namespace ns_init_std_num_put_id_lastError

// @f4 0x142b50b20
namespace ns_init_std_num_put_id_lastError_2 {
extern void* std_num_put_id_2;

void init_std_num_put_id_lastError_2()
{
    std_num_put_id_2 = 0;
}
}   // namespace ns_init_std_num_put_id_lastError_2
