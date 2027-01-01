// BSSimpleList<ObjectstoAcquire *>: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

struct ObjectstoAcquire;

namespace layout {
struct BSSimpleList_ObjectstoAcquire
{
    ::ObjectstoAcquire* m_item;   // 0x00
    BSSimpleList_ObjectstoAcquire* m_pkNext;   // 0x08
};   // 0x10
}
