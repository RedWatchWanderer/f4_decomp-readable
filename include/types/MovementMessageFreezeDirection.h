// MovementMessageFreezeDirection: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/MovementMessage.h"

class MovementMessageFreezeDirection : public MovementMessage
{
public:
    MovementMessageFreezeDirection();
    // src: PC_PDB_2019
    enum FreezeMessageType
    {
        MMFD_INVALID = -1,
        MMFD_FREEZE,
        MMFD_BLEND,
        MMFD_MOVESTOP,
        MMFD_DEPRECATED_1,
        MMFD_MOVESTART,
    };

    virtual ~MovementMessageFreezeDirection();

    int eFreeze;   // 0x10
    float fDirection;   // 0x14

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static unsigned int GetClassType();
};   // 0x18
