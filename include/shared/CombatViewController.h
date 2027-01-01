#pragma once
#include "f4_common.h"

struct CombatViewController {
    // src: PC_PDB_2019
    enum PRIORITY
    {
        NONE,
        LOW,
        MEDIUM,
        HIGH,
        VERY_HIGH,
        CRITICAL,
        PRIORITY_COUNT,
    };

    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};
