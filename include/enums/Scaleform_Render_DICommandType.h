// Scaleform::Render::DICommandType
// src: PC_PDB_2019
#pragma once

namespace Scaleform
{
    namespace Render
    {
        enum DICommandType
        {
            DICommandType_Map,
            DICommandType_Unmap,
            DICommandType_CreateTexture,
            DICommandType_Clear,
            DICommandType_ApplyFilter,
            DICommandType_Draw,
            DICommandType_CopyChannel,
            DICommandType_CopyPixels,
            DICommandType_ColorTransform,
            DICommandType_Compare,
            DICommandType_FillRect,
            DICommandType_FloodFill,
            DICommandType_GetColorBoundsRect,
            DICommandType_GetPixel32,
            DICommandType_GetPixels,
            DICommandType_Histogram,
            DICommandType_HitTest,
            DICommandType_Merge,
            DICommandType_Noise,
            DICommandType_PaletteMap,
            DICommandType_PerlinNoise,
            DICommandType_PixelDissolve,
            DICommandType_SetPixel32,
            DICommandType_SetPixels,
            DICommandType_Scroll,
            DICommandType_Threshold,
            DICommandType_Count,
        };
    }
}
