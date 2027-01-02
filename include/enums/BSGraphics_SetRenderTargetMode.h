// BSGraphics::SetRenderTargetMode
// src: PDB
#pragma once

namespace BSGraphics {
enum SetRenderTargetMode
{
    SRTM_CLEAR = 0,
    SRTM_CLEAR_DEPTH = 1,
    SRTM_CLEAR_STENCIL = 2,
    SRTM_NO_CLEAR = 3,
    SRTM_RESTORE = 3,
    SRTM_FORCE_COPY_RESTORE = 4,
    SRTM_INIT = 5,
};
}
