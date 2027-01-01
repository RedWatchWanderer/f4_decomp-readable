// BSTSmartPointer<BSFile::PageCache,BSTSmartPointerIntrusiveRefCount>: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct BSFile_PageCache;

struct BSTSmartPointer_PageCache
{
    BSFile_PageCache* pPtr;   // 0x00
};   // 0x8
}
