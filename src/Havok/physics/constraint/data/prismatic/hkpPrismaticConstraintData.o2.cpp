// Functions of Havok/physics/constraint/data/prismatic/hkpPrismaticConstraintData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x14192eff0
namespace ns_hkpPrismaticConstraintData_Atoms_ctor_hkFinishLoadedObjectFlag {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class hkFinishLoadedObjectFlag
{
public:
    uint32_t value;
};

class hkpPrismaticConstraintData
{
public:
    class Atoms
    {
    public:
        uint8_t unknown000[0x94];
        int16_t unknown094;
        int16_t unknown096;
    };
};

hkpPrismaticConstraintData::Atoms* hkpPrismaticConstraintData_Atoms_ctor_hkFinishLoadedObjectFlag(hkpPrismaticConstraintData::Atoms* object, hkFinishLoadedObjectFlag f)
{
    object->unknown094 = -1;
    object->unknown096 = -1;
    if (f.value != 0)
    {
        object->unknown094 = 0x50;
        object->unknown096 = 0x54;
    }
    return object;
}
}   // namespace ns_hkpPrismaticConstraintData_Atoms_ctor_hkFinishLoadedObjectFlag
