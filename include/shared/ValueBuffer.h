#pragma once
#include "f4_common.h"

struct ValueBuffer {
    void* m_data;
    uint32_t m_size;
    int32_t m_capacityAndFlags;
};
