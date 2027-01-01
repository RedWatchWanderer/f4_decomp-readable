// OBJ_BOOK: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct OBJ_BOOK
{
public:
    // src: PC_PDB_2019
    enum Flag
    {
        BOOKFLAG_ADVANCES_ACTOR_VALUE,
        BOOKFLAG_CANTTAKE,
        BOOKFLAG_TEACHES_SPELL,
        BOOKFLAG_HASBEENREAD,
        BOOKFLAG_ADDS_PERK,
        BOOKFLAG_COUNT,
    };

    unsigned char cFlags;   // 0x0
    __declspec(align(8)) uint8_t uTeaches[0x8];   // OBJ_BOOK::Teaches, 0x8
    unsigned int uiTextOffsetX;   // 0x10
    unsigned int uiTextOffsetY;   // 0x14

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool IsFlagSet(int) const;
    void SetFlag(int, bool);
    void TurnOffTeachingFlagsExcept(int);
};   // 0x18
