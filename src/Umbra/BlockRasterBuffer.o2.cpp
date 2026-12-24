// Functions of Umbra/BlockRasterBuffer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <algorithm>
#include <string.h>

// @f4 0x142924f50
namespace ns_Umbra_BlockRasterBuffer_testPixel {
namespace Umbra
{
class BlockRasterBuffer
{
 public:
    int getWidth() const
    {
        return m_x1 - m_x0;
    }

    bool testPixel(int x, int y) const;

    unsigned int* getBlockPtr(int bx, int by) const
    {
        return &m_data[getWidth() * (by - m_y0) - m_x0 + bx];
    }

    unsigned char m_x0;
    unsigned char m_y0;
    unsigned char m_x1;
    unsigned char m_y1;
    unsigned int* m_data;
};

// src: PDB 1.10.155 0x142924f50 (Umbra::BlockRasterBuffer::testPixel)
bool BlockRasterBuffer::testPixel(int x, int y) const
{
    int bit = (x & 3) + ((y & 3) << 2);
    const unsigned short* block = (const unsigned short*)getBlockPtr(0, y >> 2);
    return (block[x >> 2] & (1 << bit)) != 0;
}
}
}   // namespace ns_Umbra_BlockRasterBuffer_testPixel
