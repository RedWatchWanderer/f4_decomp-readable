// BSFile: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BSSystemFile.h"
#include "layout/BSTSmartPointer_PageCache.h"

namespace layout {
struct BSFile
{
    char pad00[0x8];
    unsigned __int64 m_uiAbsoluteCurrentPos;   // 0x08
    char pad10[0x28];
    BSSystemFile m_kSystemFile;   // 0x38
    char pad48[0x24];
    char pFileName[260];   // 0x6c
    unsigned __int64 uiResult;   // 0x170
    char pad178[0x8];
    unsigned __int64 uiTrueFilePos;   // 0x180
    char pad188[0x10];
    BSTSmartPointer_PageCache spPageCache;   // 0x198
    char pad1a0[0x9];
    bool bReadThroughStreamer;   // 0x1a9
    char pad1aa[0x6];
};   // 0x1b0
}
