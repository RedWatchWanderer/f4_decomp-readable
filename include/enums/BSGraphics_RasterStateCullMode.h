// BSGraphics::RasterStateCullMode
// src: PDB
#pragma once

namespace BSGraphics {
enum RasterStateCullMode
{
    RASTER_STATE_CULL_MODE_NONE = 0,
    RASTER_STATE_CULL_MODE_BACK = 1,
    RASTER_STATE_CULL_MODE_FRONT = 2,
    RASTER_STATE_CULL_MODE_COUNT = 3,
    RASTER_STATE_CULL_MODE_DEFAULT = 1,
};
}
