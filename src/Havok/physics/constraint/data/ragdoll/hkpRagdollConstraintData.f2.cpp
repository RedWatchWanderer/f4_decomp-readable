// Functions of Havok/physics/constraint/data/ragdoll/hkpRagdollConstraintData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1419303e0  Havok/physics/constraint/data/ragdoll/hkpRagdollConstraintData.cpp:201

struct hkpRagdollConstraintData
{
    char pad00[0x30];
    hkRotationf m_atoms_m_transforms_m_transformA_m_rotation;
    char pad60[0x10];
    hkRotationf m_atoms_m_transforms_m_transformB_m_rotation;
    char padA0[0x12];
    unsigned char m_atoms_m_setupStabilization_m_enabled;
    char padB3[0x85];
    float m_atoms_m_twistLimit_m_minAngle;
    float m_atoms_m_twistLimit_m_maxAngle;
    char pad140[0x18];
    float m_atoms_m_coneLimit_m_minAngle;
    float m_atoms_m_coneLimit_m_maxAngle;
    char pad160[0x18];
    float m_atoms_m_planesLimit_m_minAngle;
    float m_atoms_m_planesLimit_m_maxAngle;
    char pad180[0x12];
    unsigned char m_atoms_m_ballSocket_m_solvingMethod;
    char pad193[0x0d];

    hkBool isValid() const;
};

// src: PC_PDB_2019 0x1419303e0
hkBool hkpRagdollConstraintData::isValid() const
{
    if (m_atoms_m_ballSocket_m_solvingMethod == 0 && m_atoms_m_setupStabilization_m_enabled == 0)
        return false;

    bool valid = m_atoms_m_transforms_m_transformA_m_rotation.isOrthonormal(0.00001f) &&
                 m_atoms_m_transforms_m_transformB_m_rotation.isOrthonormal(0.00001f) &&
                 m_atoms_m_coneLimit_m_minAngle == -100.0f &&
                 m_atoms_m_coneLimit_m_maxAngle >= 0.0f &&
                 m_atoms_m_coneLimit_m_maxAngle <= 3.1415927f &&
                 m_atoms_m_planesLimit_m_minAngle <= m_atoms_m_planesLimit_m_maxAngle &&
                 m_atoms_m_twistLimit_m_minAngle <= m_atoms_m_twistLimit_m_maxAngle;
    return hkBool(valid);
}
