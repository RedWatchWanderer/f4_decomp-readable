// Scaleform::Mutex_AreadyLockedAcquireInterface: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct Mutex;

struct Mutex_AreadyLockedAcquireInterface
{
    char pad00[0x8];
    Mutex* pMutex;   // 0x08
};   // 0x10
}
