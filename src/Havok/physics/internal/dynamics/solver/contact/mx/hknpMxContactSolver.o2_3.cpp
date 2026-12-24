// Functions of Havok/physics/internal/dynamics/solver/contact/mx/hknpMxContactSolver in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1417ab030
namespace ns_hknpMxContactSolver_setMergeFriction {
struct Object;

struct Object
{
    uint8_t pad0[0x8a0];
    int m8a0; // +0x8a0
};


void hknpMxContactSolver_setMergeFriction(void* apArg1, Object* apArg2, int apArg3)
{
    apArg2->m8a0 = apArg3;
}
}   // namespace ns_hknpMxContactSolver_setMergeFriction
