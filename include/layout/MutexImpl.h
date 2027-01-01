// Scaleform::MutexImpl: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/Mutex_AreadyLockedAcquireInterface.h"

namespace layout {
struct MutexImpl
{
    void* hMutexOrSemaphore;   // 0x00
    bool Recursive;   // 0x08
    char pad09[0x3];
    unsigned int LockCount;   // 0x0c
    Mutex_AreadyLockedAcquireInterface AreadyLockedAcquire;   // 0x10
};   // 0x20
}
