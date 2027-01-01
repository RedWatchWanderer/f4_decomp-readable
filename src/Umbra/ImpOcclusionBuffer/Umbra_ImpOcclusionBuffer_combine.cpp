#include "shared/umbra_tag.h"
#include <xmmintrin.h>

namespace Umbra {
class QueryContext;

template <class T> inline const T& max2(const T& a, const T& b) { return a >= b ? a : b; }
template <class T> inline const T& min2(const T& a, const T& b) { return a <= b ? a : b; }

class Vector4i
{
public:
    Vector4i(const Vector4i& other) : i(other.i), j(other.j), k(other.k), l(other.l) {}

    int i;
    int j;
    int k;
    int l;
};

class Transformer
{
public:
    void setScissor(const Vector4i& scissor);
    const Vector4i& getScissor() const { return m_scissor; }    // name guessed

private:
    unsigned char unk000[0x570];
    Vector4i m_scissor;    // 0x570: left, top, right, bottom
};

// A picture of depths in blocks of 4 x 4 pixels, 16 blocks in a row.
class DepthBuffer
{
public:
    DepthBuffer(QueryContext* context) : m_context(context), m_buffer(nullptr), m_maxZ(1.0f)
    {
        if (supportsRemoteBuffer())
            initRemoteBuffer();
        m_rows[0].m_data = nullptr;
    }
    ~DepthBuffer()
    {
        if (isRemote())
            releaseRemoteBuffer();
    }

    void setBuffer(const void* buffer)
    {
        m_buffer = const_cast<void*>(buffer);
        m_isRemote = false;
    }

    // The depths of four pixels that stand side by side.
    struct Quad
    {
        explicit Quad(__m128 v) : depths(v) {}

        __m128 values() const { return depths; }
        void store(__m128* destination) const { *destination = values(); }
        Quad max(const Quad& other) const { return Quad(_mm_max_ps(values(), other.values())); }

        __m128 depths;
    };

    struct Block
    {
        __m128* row(int y) { return rows + y; }

        __m128 rows[4];
    };

    // Goes through a rectangle of blocks, two at a time, row by row.
    class BlockIterator
    {
    public:
        // The edges are in blocks.
        BlockIterator(void* buffer, int left, int top, int right, int bottom)
        {
            bottom -= top;    // now the number of rows
            char* start = static_cast<char*>(buffer) + top * ROW_SIZE;
            m_endRow = start + bottom * ROW_SIZE;
            m_row = start;
            m_first = left * sizeof(Block);
            m_lastInRow = (right - left) / 2 - 1;
            m_left = m_lastInRow;
            m_blocks = reinterpret_cast<__m128*>(m_row + m_first);
        }

        bool end() const { return m_left == 0 && m_row >= m_endRow; }
        void next()
        {
            if (!m_left)
            {
                m_row += ROW_SIZE;
                if (m_row < m_endRow)
                {
                    m_blocks = reinterpret_cast<__m128*>(m_row + m_first);
                    m_left = m_lastInRow;
                }
            }
            else
            {
                m_blocks += 8;
                --m_left;
            }
        }

        // Keeps the greater depth of each pixel in one of the eight rows of the two blocks.
        template <int ROW> void combineMax(const BlockIterator& other) { store<ROW>(load<ROW>().max(other.load<ROW>())); }

    private:
        static const int ROW_SIZE = 16 * sizeof(Block);

        Block* blocks() const { return reinterpret_cast<Block*>(m_blocks); }
        template <int ROW> Block& block() const { return blocks()[ROW / 4]; }
        template <int ROW> __m128* pixels() const { return block<ROW>().row(ROW % 4); }
        template <int ROW> Quad load() const { return Quad(*pixels<ROW>()); }
        template <int ROW> void store(const Quad& quad) const { quad.store(pixels<ROW>()); }

        char* m_row;
        char* m_endRow;
        __m128* m_blocks;
        int m_first;
        int m_lastInRow;
        int m_left;    // pairs still to come in this row
    };

    void* getBuffer() const { return m_buffer; }

private:
    // A buffer in memory that the processor cannot read directly, as some consoles have it. Not on this platform.
    bool supportsRemoteBuffer() const { return false; }
    bool isRemote() const { return supportsRemoteBuffer() && m_isRemote; }
    // The names of these two and what they do are not known.
    void initRemoteBuffer();
    void releaseRemoteBuffer();

    struct CachedBlockRow
    {
        void* m_data;    // 0x0
        Tag m_tag;       // 0x8
    };

    QueryContext* m_context;      // 0x00
    void* m_buffer;               // 0x08
    float m_maxZ;                 // 0x10
    bool m_isRemote;              // 0x14
    CachedBlockRow m_rows[2];     // 0x18
};

class ImpOcclusionBuffer
{
public:
    void combine(const ImpOcclusionBuffer& other);

private:
    Transformer m_transformer;    // 0x000, the names of the members are guessed
    unsigned char unk580[0x10];
    void* m_depthBuffer;          // 0x590
    int unk598;
    float m_maxValue;             // 0x59c
    __m128 m_depths[16 * 16 * 4]; // 0x5a0
};

// Takes over what the other buffer hides: each pixel gets the greater depth of the two.
// src: PC_PDB_2019 0x1428fee30
void ImpOcclusionBuffer::combine(const ImpOcclusionBuffer& other)
{
    const Vector4i source = other.m_transformer.getScissor();
    if (other.m_maxValue > m_maxValue)
        m_maxValue = other.m_maxValue;

    Vector4i scissor = m_transformer.getScissor();
    scissor.i = min2(scissor.i, source.i);
    scissor.j = min2(scissor.j, source.j);
    scissor.k = max2(scissor.k, source.k);
    scissor.l = max2(scissor.l, source.l);
    m_transformer.setScissor(scissor);

    if (m_depthBuffer && other.m_depthBuffer)
    {
        DepthBuffer destination(nullptr);
        DepthBuffer input(nullptr);
        destination.setBuffer(m_depths);
        input.setBuffer(other.m_depths);

        // From pixels to blocks.
        const int bottom = source.l >> 2;
        const int right = source.k >> 2;
        const int top = source.j >> 2;
        const int left = source.i >> 2;
        DepthBuffer::BlockIterator to(destination.getBuffer(), left, top, right, bottom);
        DepthBuffer::BlockIterator from(input.getBuffer(), left, top, right, bottom);
        while (!to.end())
        {
            to.combineMax<0>(from);
            to.combineMax<1>(from);
            to.combineMax<2>(from);
            to.combineMax<3>(from);
            to.combineMax<4>(from);
            to.combineMax<5>(from);
            to.combineMax<6>(from);
            to.combineMax<7>(from);
            to.next();
            from.next();
        }
    }
}
}
