// Functions of Havok/physics/physics/dynamics/modifier/restitution/hknpRestitutionModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <type_traits>

// @f4 0x14177f3b0
namespace ns_hkShuffleById_unsigned_int_float {
// Reorders values keyed by id: each output slot takes the value whose old id
// matches the new id at that slot, or the default when the id is not found.
// src: PC_PDB_2019 0x14177f3b0
void hkShuffleById_unsigned_int_float(int numIds, const unsigned int* oldIds, const float* oldValues,
                   const unsigned int* newIds, const float& defaultValue, float* newValuesOut)
{
    for (int i = 0; i < numIds; i++)
    {
        unsigned int id = newIds[i];
        if (oldIds[i] == id)
        {
            newValuesOut[i] = oldValues[i];
            continue;
        }
        newValuesOut[i] = defaultValue;
        for (int j = 0; j < numIds; j++)
        {
            if (oldIds[j] == id)
            {
                newValuesOut[i] = oldValues[j];
                break;
            }
        }
    }
}
}   // namespace ns_hkShuffleById_unsigned_int_float
