// Scaleform::GFx::ExporterInfoImpl: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/ExporterInfo.h"

namespace layout {
struct ExporterInfoImpl
{
    ExporterInfo SI;   // 0x00
    char pad20[0x28];
};   // 0x48
}
