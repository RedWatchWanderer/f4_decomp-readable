// Functions of Havok/physics/constraint/data/pulley/hkpPulleyConstraintData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141930e20  Havok/physics/constraint/data/pulley/hkpPulleyConstraintData.cpp:43
struct hkpPulleyConstraintData
{
    char pad0[0x80];
    float m_atoms_m_pulley_m_ropeLength; // +0x80
    float m_atoms_m_pulley_m_leverageOnBodyB; // +0x84
};

uint8_t * hkpPulleyConstraintData_isValid(int64_t argument1,uint8_t *argument2)
{
  if ((0.0 < reinterpret_cast<hkpPulleyConstraintData*>(argument1)->m_atoms_m_pulley_m_ropeLength) && (0.0 < reinterpret_cast<hkpPulleyConstraintData*>(argument1)->m_atoms_m_pulley_m_leverageOnBodyB)) {
    *argument2 = 1;
    return argument2;
  }
  *argument2 = 0;
  return argument2;
}
