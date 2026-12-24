#pragma once
#include "f4_common.h"

// stand-in: ProcessLists (only the AI processing switches are used here)
struct ProcessLists {
    uint8_t pad00[0x34];
    bool m_runMiddleHighProcess;        // 34
    bool m_runMiddleLowProcess;         // 35
    bool m_runSchedules;                // 36
};
