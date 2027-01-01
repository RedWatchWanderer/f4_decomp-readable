// hkbRoleAttribute: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct hkbRoleAttribute
{
public:
    // src: PC_PDB_2019
    enum Role
    {
        ROLE_DEFAULT,
        ROLE_FILE_NAME,
        ROLE_BONE_INDEX,
        ROLE_EVENT_ID,
        ROLE_VARIABLE_INDEX,
        ROLE_ATTRIBUTE_INDEX,
        ROLE_TIME,
        ROLE_SCRIPT,
        ROLE_LOCAL_FRAME,
        ROLE_BONE_ATTACHMENT,
    };

    uint8_t m_role[0x2];   // hkEnum<enum hkbRoleAttribute::Role,short>, 0x0
    uint8_t m_flags[0x2];   // hkFlags<enum hkbRoleAttribute::RoleFlags,short>, 0x2
};   // 0x4
