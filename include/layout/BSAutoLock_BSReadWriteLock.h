// BSAutoLock<BSReadWriteLock,BSAutoLockReadLockPolicy>: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

class BSReadWriteLock;

namespace layout {
struct BSAutoLock_BSReadWriteLock
{
    ::BSReadWriteLock* pLock;   // 0x00
};   // 0x8
}
