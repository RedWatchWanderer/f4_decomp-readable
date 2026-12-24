// Functions of Umbra/RasterOps in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include <new>

// @f4 0x1429265c0
namespace ns_Umbra_RasterOps_updateDepthBufferReference {
namespace Umbra {

inline const float &greaterDepth(const float &a, const float &b) { return a >= b ? a : b; }

struct BlockRasterBuffer {
    unsigned char firstX, firstY, endX, endY;
    const unsigned short *masks;
};

struct PixelRectangle {
    int left, top, right, bottom;
};

struct DepthTileCursor;

struct DepthBuffer {
    const void *owner;
    unsigned char *samples;
    float maximum;
    void raiseMaximum(float value);
    DepthTileCursor begin(const PixelRectangle &tiles) const;
};

struct DepthTileCursor {
    unsigned char *row;
    unsigned char *end;
    unsigned char *block;
    int xOffset;
    int last;
    int blocksLeft;
    void advance() {
        if (!blocksLeft) {
            if ((row += 1024) < end) {
                block = row + xOffset;
                blocksLeft = last;
            }
            return;
        }
        block += 64;
        --blocksLeft;
    }
};

inline DepthTileCursor DepthBuffer::begin(const PixelRectangle &tiles) const {
    DepthTileCursor cursor;
    unsigned char *firstRow = samples + tiles.top * 1024;
    cursor.row = firstRow;
    cursor.end = firstRow + (tiles.bottom - tiles.top) * 1024;
    cursor.xOffset = tiles.left * 64;
    cursor.block = firstRow + cursor.xOffset;
    cursor.last = (tiles.right - tiles.left) - 1;
    cursor.blocksLeft = cursor.last;
    return cursor;
}

inline void DepthBuffer::raiseMaximum(float value) { maximum = greaterDepth(maximum, value); }

namespace RasterOps {
    // src: PDB 1.10.155
    void updateDepthBufferReference(const BlockRasterBuffer &coverage, DepthBuffer &depth, float value) {
        const BlockRasterBuffer &buf = coverage;
        if ((buf.endX - buf.firstX) * (buf.endY - buf.firstY) == 0)
            return;
        PixelRectangle tiles = {buf.firstX * 2, buf.firstY, buf.endX * 2, buf.endY};
        depth.raiseMaximum(value);
        DepthTileCursor cursor = depth.begin(tiles);
        const int top = tiles.top, bottom = tiles.bottom, left = tiles.left, right = tiles.right;
        for (int y = top; y < bottom; ++y) {
            for (int x = left; x < right; ++x) {
                const unsigned mask = buf.masks[x + 2 * ((y - buf.firstY) * (buf.endX - buf.firstX) - buf.firstX)];
                float *pixels = reinterpret_cast<float *>(cursor.block);
                for (int bit = 0; bit < 16; ++bit) {
                    if (mask & (1u << bit))
                        pixels[bit] = greaterDepth(pixels[bit], value);
                }
                cursor.advance();
            }
        }
    }
}

}
}   // namespace ns_Umbra_RasterOps_updateDepthBufferReference
