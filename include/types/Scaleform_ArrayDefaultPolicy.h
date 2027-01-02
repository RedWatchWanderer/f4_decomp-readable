// Scaleform::ArrayDefaultPolicy: class
// src: PDB 1.10.155 type record (bases, members, virtual functions, member functions). Declarations only.
#pragma once
#include "f4_common.h"



namespace Scaleform {
struct ArrayDefaultPolicy
{
public:
    ArrayDefaultPolicy(const Scaleform::ArrayDefaultPolicy &);
    ArrayDefaultPolicy();
    unsigned __int64 GetMinCapacity() const;
    unsigned __int64 GetGranularity() const;
    bool NeverShrinking() const;
    unsigned __int64 GetCapacity() const;
    void SetCapacity(unsigned __int64);
    unsigned __int64 Capacity;   // 0x0
};   // size 0x8
}

static_assert(sizeof(Scaleform::ArrayDefaultPolicy) == 0x8, "sizeof(Scaleform::ArrayDefaultPolicy)");
static_assert(offsetof(Scaleform::ArrayDefaultPolicy, Capacity) == 0x0, "offsetof(Scaleform::ArrayDefaultPolicy, Capacity)");
