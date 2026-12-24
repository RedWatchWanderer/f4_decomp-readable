#pragma once
#include "f4_common.h"

class hkbEventPayload;

class hkbEventBase
{
public:
    int m_id;
    hkbEventPayload* m_payload;
};
