#pragma once
#include "f4_common.h"

class IOTask {
public:
    virtual ~IOTask();

    uint32_t uiState;
    uint8_t pad0C[3];
    uint8_t ePriority;
    uint8_t pad10[0x20];
    volatile long iRefCount;
    uint8_t pad34[0xc];
};
