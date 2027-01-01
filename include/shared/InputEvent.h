#pragma once
#include "f4_common.h"

struct InputEvent {
    // src: PC_PDB_2019
    enum HANDLED_RESULT
    {
        HR_UNHANDLED,
        HR_HANDLED_CONTINUE,
        HR_HANDLED_STOP,
    };

    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};
