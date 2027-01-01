// hkpConstraintAtom: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct hkpConstraintAtom
{
public:
    // src: PC_PDB_2019
    enum AtomType
    {
        TYPE_INVALID,
        TYPE_BRIDGE,
        TYPE_SET_LOCAL_TRANSFORMS,
        TYPE_SET_LOCAL_TRANSLATIONS,
        TYPE_SET_LOCAL_ROTATIONS,
        TYPE_BALL_SOCKET,
        TYPE_STIFF_SPRING,
        TYPE_LIN,
        TYPE_LIN_SOFT,
        TYPE_LIN_LIMIT,
        TYPE_LIN_FRICTION,
        TYPE_LIN_MOTOR,
        TYPE_2D_ANG,
        TYPE_ANG,
        TYPE_ANG_LIMIT,
        TYPE_TWIST_LIMIT,
        TYPE_CONE_LIMIT,
        TYPE_ANG_FRICTION,
        TYPE_ANG_MOTOR,
        TYPE_RAGDOLL_MOTOR,
        TYPE_PULLEY,
        TYPE_RACK_AND_PINION,
        TYPE_COG_WHEEL,
        TYPE_SETUP_STABILIZATION,
        TYPE_3D_ANG,
        TYPE_DEFORMABLE_3D_LIN,
        TYPE_DEFORMABLE_3D_ANG,
        TYPE_OVERWRITE_PIVOT,
        TYPE_WHEEL_FRICTION,
        TYPE_CONTACT,
        FIRST_MODIFIER_TYPE,
        TYPE_MODIFIER_SOFT_CONTACT = 30,
        TYPE_MODIFIER_MASS_CHANGER,
        TYPE_MODIFIER_VISCOUS_SURFACE,
        TYPE_MODIFIER_MOVING_SURFACE,
        TYPE_MODIFIER_IGNORE_CONSTRAINT,
        TYPE_MODIFIER_CENTER_OF_MASS_CHANGER,
        LAST_MODIFIER_TYPE = 35,
        TYPE_MAX,
    };

    uint8_t m_type[0x2];   // hkEnum<enum hkpConstraintAtom::AtomType,unsigned short>, 0x0
};   // 0x2
