// Scaleform::GFx::MovieHeaderData: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/ExporterInfoImpl.h"
#include "layout/Render_Rect_float.h"

namespace layout {
struct MovieHeaderData
{
    unsigned long FileLength;   // 0x00
    int Version;   // 0x04
    char pad08[0x8];
    Render_Rect_float FrameRect;   // 0x10
    float FPS;   // 0x20
    unsigned int FrameCount;   // 0x24
    unsigned int SWFFlags;   // 0x28
    char pad2c[0x4];
    ExporterInfoImpl mExporterInfo;   // 0x30
    char pad78[0x8];
};   // 0x80
}
