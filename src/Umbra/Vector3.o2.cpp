// Functions of Umbra/Vector3 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdlib.h>
#include <stdint.h>

// @f4 0x1428a3260
namespace ns_Umbra_Vector3_operator_index {
struct Object
{
    uint32_t* Umbra_Vector3_operator_index(int32_t index);

    uint32_t values[1]; // 0x00
};

// The address of the value at the index.
uint32_t* Object::Umbra_Vector3_operator_index(int32_t index)
{
    return &values[index];
}
}   // namespace ns_Umbra_Vector3_operator_index

// @f4 0x1428a3270
namespace ns_Umbra_Vector3_operator_index_2 {
struct Object
{
    uint32_t* Umbra_Vector3_operator_index_2(int32_t index);

    uint32_t values[1]; // 0x00
};

// The address of the value at the index.
uint32_t* Object::Umbra_Vector3_operator_index_2(int32_t index)
{
    return &values[index];
}
}   // namespace ns_Umbra_Vector3_operator_index_2
