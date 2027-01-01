// hknpBSWorld: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/hknpBodyManager.h"
#include "layout/hknpThreadSafetyCheck.h"

namespace layout {
struct hknpBSWorld
{
    char pad00[0x10];
    hknpBodyManager m_bodyManager;   // 0x10
    char padd8[0x5b8];
    hknpThreadSafetyCheck m_threadSafetyCheck;   // 0x690
    char pad6c8[0x8];
    void* m_userData;   // 0x6d0
    char pad6d8[0x58];
};   // 0x730
}
