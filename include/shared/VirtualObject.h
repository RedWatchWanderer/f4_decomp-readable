#pragma once
#include "f4_common.h"

struct VirtualObject
{
    virtual void unknown000();
    virtual void AddRef();
    virtual void Release();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual uint64_t DoWrite(void* context, int count);
    uint64_t total;
};
