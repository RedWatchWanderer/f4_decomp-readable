// Scaleform::Render::RenderQueueProcessor: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct Render_HAL;

struct Render_RenderQueueProcessor
{
    Render_HAL* pHAL;   // 0x00
    char pad08[0x28];
    int QueueEmitFilter;   // 0x30
    char pad34[0x114];
};   // 0x148
}
