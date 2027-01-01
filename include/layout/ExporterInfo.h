// Scaleform::GFx::ExporterInfo: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct ExporterInfo
{
    int Format;   // 0x00
    char pad04[0x4];
    const char* pPrefix;   // 0x08
    const char* pSWFName;   // 0x10
    unsigned short Version;   // 0x18
    char pad1a[0x2];
    unsigned int ExportFlags;   // 0x1c
};   // 0x20
}
