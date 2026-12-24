// Functions of Havok/common/base/container/blockstream/hkBlockStreamBaseStream in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include <atomic>

// @f4 0x14175dab0
namespace ns_hkBlockStreamBase_Stream_initBlockStream {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    void* m8;
};

struct Object2
{
    void* m0;
    int m8;
    uint8_t padc[0xc];
    unsigned char m18;
    unsigned char m19;
};

void hkBlockStreamBase_Stream_blockAlloc(Object2*, Object*, unsigned char);

void hkBlockStreamBase_Stream_initBlockStream(Object2* apArg1, Object* apArg2, unsigned char apArg3)
{
    void* value = apArg2->m8;
    apArg1->m8 = 0;
    apArg1->m0 = value;
    (&apArg1->m18)[0] = 0;
    apArg1->m19 = apArg3;
    hkBlockStreamBase_Stream_blockAlloc(apArg1, apArg2, apArg3);
}
}   // namespace ns_hkBlockStreamBase_Stream_initBlockStream

// @f4 0x14175dae0
namespace ns_hkBlockStreamBase_Stream_reset {
extern void hkBlockStreamBase_Stream_clear(void);
extern void hkBlockStreamBase_Stream_blockAlloc(uint64_t, uint64_t);

void hkBlockStreamBase_Stream_reset(int64_t argument1,uint64_t argument2)
{
  if (*(int *)(argument1 + 0x28) != 0) {
    if (((*(int *)(argument1 + 8) == 0) && (*(int *)(argument1 + 0x28) == 1)) &&
       (*(char *)(argument1 + 0x18) == '\0')) {
      return;
    }
    hkBlockStreamBase_Stream_clear();
  }
  hkBlockStreamBase_Stream_blockAlloc((uint64_t)(argument1), (uint64_t)(argument2));
  return;
}
}   // namespace ns_hkBlockStreamBase_Stream_reset

// @f4 0x14175db30
namespace ns_hkBlockStreamBase_Stream_clear {
struct hkBlockStreamBase
{
    struct Block;
    class Stream;
};

class hkThreadLocalBlockStreamAllocator
{
public:
    void blockFreeBatch(hkBlockStreamBase::Block** blocks, int numBlocks);
};

class hkBlockStreamBase::Stream
{
public:
    void clear(hkThreadLocalBlockStreamAllocator* tlAllocator);

    char pad00[8];
    int m_numTotalElements;             // 0x08
    char pad0c[0x18 - 0x0c];
    bool m_partiallyFreed;              // 0x18
    char pad19[0x20 - 0x19];
    Block** m_blocksData;               // 0x20
    int m_blocksSize;                   // 0x28
};

// src: PC_PDB_2019 0x14175db30
void hkBlockStreamBase::Stream::clear(hkThreadLocalBlockStreamAllocator* tlAllocator)
{
    int numBlocks = m_blocksSize;
    if (m_partiallyFreed)
    {
        Block** src = m_blocksData;
        Block** dst = m_blocksData;
        for (int i = 0; i < numBlocks; i++, src++)
        {
            if (*src)
                *dst++ = *src;
        }
        m_partiallyFreed = false;
        numBlocks = (int)(dst - m_blocksData);
    }
    if (numBlocks != 0)
        tlAllocator->blockFreeBatch(m_blocksData, numBlocks);
    m_blocksSize = 0;
    m_numTotalElements = 0;
}
}   // namespace ns_hkBlockStreamBase_Stream_clear

// @f4 0x14175dba0
namespace ns_hkBlockStreamBase_Stream_append {
extern "C" {
    extern unsigned char hkContainerHeapAllocator_s_alloc[];
    void hkBlockStreamBase_Stream_clear(void*, void*);
    void hkBlockStreamBase_Stream_blockAlloc(void*, void*);
    void hkArrayBase_hkBlockStreamBase_Block_insertAt(void*, void*, int, void*, int);
    void hkThreadLocalBlockStreamAllocator_blockFree(void*, void*, void*);
}

struct StreamBlock
{
    uint8_t pad0[0x4];
    int m_index;
    void* m_next;
};

struct Stream
{
    uint8_t pad0[0x8];
    int m_numTotalElements;
    uint8_t padc[0x14];
    void** m_blocks;
    int m_blocksSize;

    void append(void* __restrict tlAllocator, Stream* inStream);
};

void Stream::append(void* __restrict tlAllocator, Stream* inStream)
{
    if (inStream->m_numTotalElements == 0)
    {
        if (m_blocksSize == 0)
            hkBlockStreamBase_Stream_blockAlloc(this, tlAllocator);

        hkBlockStreamBase_Stream_clear(inStream, tlAllocator);
        return;
    }

    int blockIndex = m_blocksSize;
    if (blockIndex != 0)
    {
        if (m_numTotalElements == 0)
        {
            hkThreadLocalBlockStreamAllocator_blockFree(tlAllocator, m_blocks[0], inStream);
            m_blocksSize = 0;
        }
        else
        {
            ((StreamBlock*)m_blocks[blockIndex - 1])->m_next = inStream->m_blocks[0];
        }
    }

    int oldSize = m_blocksSize;
    hkArrayBase_hkBlockStreamBase_Block_insertAt(&m_blocks, hkContainerHeapAllocator_s_alloc, oldSize, inStream->m_blocks, inStream->m_blocksSize);
    inStream->m_blocksSize = 0;

    for (int i = oldSize; i < m_blocksSize; ++i)
        ((StreamBlock*)m_blocks[i])->m_index = i;

    int numElements = inStream->m_numTotalElements;
    m_numTotalElements += numElements;
    inStream->m_numTotalElements = 0;
}
}   // namespace ns_hkBlockStreamBase_Stream_append

// @f4 0x14175dca0
namespace ns_hkBlockStreamBase_Stream_fixupConsumedBlocks {
__declspec(noalias) void hkBlockStreamBase_Stream_blockAlloc(__int64, __int64, __int64, __int64);

void hkBlockStreamBase_Stream_fixupConsumedBlocks(__int64 a0, __int64 a1)
{
    __int64 v1004;
    __int64 v1005;
    unsigned int v1006;
    __int64 v1007;
    int v1008;
    unsigned int v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v1012;
    __int64 v1013;
    unsigned int v1014;
    __int64 v1015;
    __int64 v1017;
    __int64 v1018;
    __int64 v1019;
    v1004 = (__int64)((__int64)(a1));
    v1005 = (__int64)((__int64)(a0));
    if ((unsigned char)*(unsigned char*)((char*)((__int64)(a0)) + 24) != (unsigned char)0) {
        v1006 = (unsigned int)(*(int*)((char*)((__int64)(a0)) + 40));
        v1007 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 32));
        std::atomic_signal_fence(std::memory_order_seq_cst); v1008 = (unsigned int)((unsigned int)0);
        v1009 = (unsigned int)((unsigned int)0);
        v1010 = (unsigned int)((unsigned int)0);
        v1011 = (__int64)(v1007);
        if ((int)(v1006) > (int)0) {
            v1012 = (unsigned int)(v1006);
            do {
                v1013 = (__int64)(*(__int64*)((char*)(v1007)));
                if (v1013 != (__int64)0) {
                    if (v1010 != (__int64)0) {
                        *(__int64*)((char*)(v1010) + 8) = (__int64)(v1013);
                    }
                    *(__int64*)((char*)(v1011)) = (__int64)(v1013);
                    v1014 = (unsigned int)(*(unsigned short*)((char*)(v1013)));
                    v1011 = (__int64)(v1011 + (__int64)8);
                    ((int*)((char*)(v1013) + 4))[0] = (int)(v1008);
                    v1010 = (__int64)(v1013);
                    v1009 = (unsigned int)(v1009 + v1014);
                    v1008 = (unsigned int)(v1008 + (unsigned int)1);
                }
                v1007 = (__int64)(v1007 + (__int64)8);
                v1012 = (__int64)(v1012 - (__int64)1);
            } while (v1012 != (__int64)0);
            if (v1010 != (__int64)0) {
                *(__int64*)((char*)(v1010) + 8) = (__int64)(v1012);
            }
        }
        v1015 = (__int64)(v1011 - (__int64)*(__int64*)((char*)(v1005) + 32));
        *(int*)((char*)(v1005) + 8) = (int)(v1009);
        v1017 = (__int64)(v1015 >> (unsigned char)3);
        *(int*)((char*)(v1005) + 40) = (int)((unsigned int)(v1017));
        if ((unsigned int)(v1017) == (unsigned int)0) {
            v1018 = (__int64)(v1004);
            v1019 = (__int64)(v1005);
            hkBlockStreamBase_Stream_blockAlloc((__int64)(v1019), (__int64)(v1018), (__int64)(v1017), (__int64)(v1007));
        }
        *(unsigned char*)((char*)(v1005) + 24) = (unsigned char)((unsigned char)0);
    }
    return;
}
}   // namespace ns_hkBlockStreamBase_Stream_fixupConsumedBlocks

// @f4 0x14175dd50
namespace ns_hkBlockStreamBase_Stream_freeAllBlocksBeforeRange {
class hkThreadLocalBlockStreamAllocator;

struct hkBlockStreamBase
{
    struct Block
    {
        int m_unused;
        int m_numElements;      // 0x04
    };

    class Range
    {
    public:
        Block* m_startBlock;                // 0x00
    };

    class Stream
    {
    public:
        void freeAllBlocksBeforeRange(hkThreadLocalBlockStreamAllocator* __restrict tlAllocator, const Range* range);
        void fixupConsumedBlocks(hkThreadLocalBlockStreamAllocator* __restrict tlAllocator);

    protected:
        void freeBlockWithIndex(hkThreadLocalBlockStreamAllocator* __restrict tlAllocator, Block* __restrict block, int blockIndex);

    public:
        char pad00[0x20];
        Block** m_blocks;                   // 0x20
    };
};

// src: PC_PDB_2019 0x14175dd50
void hkBlockStreamBase::Stream::freeAllBlocksBeforeRange(hkThreadLocalBlockStreamAllocator* __restrict tlAllocator, const Range* range)
{
    for (int i = 0; i < range->m_startBlock->m_numElements; ++i)
        freeBlockWithIndex(tlAllocator, m_blocks[i], i);
    fixupConsumedBlocks(tlAllocator);
}
}   // namespace ns_hkBlockStreamBase_Stream_freeAllBlocksBeforeRange

// @f4 0x14175dfb0
namespace ns_hkBlockStreamBase_Stream_blockAlloc {
extern const __m128 g_vectorfConstants_2_m128_f32_0;

class hkBlockStreamAllocator;
class hkThreadLocalBlockStreamAllocator;

namespace hkBlockStreamBase
{
    struct Block
    {
        unsigned int m_numElementsAndBytesUsed;
        int m_blockIndexInStream;
        Block* m_next;
        hkBlockStreamAllocator* m_allocator;
        class Stream* m_blockStream;
        unsigned char m_data[4064];
    };

    class Stream
    {
    public:
        Block* blockAlloc(hkThreadLocalBlockStreamAllocator* tlAllocator);

        hkBlockStreamAllocator* m_allocator;
        int m_numTotalElements;
        Stream* m_blockStreamPpu;
        hkBool m_partiallyFreed;
        hkBool m_zeroNewBlocks;
        hkBool m_isLocked;
        hkBool m_spuWronglySentConsumedBlockStreamBack;
        hkInplaceArrayAligned16<Block*, 24, hkContainerHeapAllocator> m_blocks;
    };
}

class hkThreadLocalBlockStreamAllocator
{
public:
    hkBlockStreamBase::Block* blockAlloc();
};

// src: PC_PDB_2019 0x14175dfb0
hkBlockStreamBase::Block* hkBlockStreamBase::Stream::blockAlloc(hkThreadLocalBlockStreamAllocator* tlAllocator)
{
    Block* block = tlAllocator->blockAlloc();
    if (m_zeroNewBlocks)
    {
        hkString::memClear128(block, sizeof(Block));
    }
    else
    {
        __m128 zero = g_vectorfConstants_2_m128_f32_0;
        reinterpret_cast<__m128*>(block)[0] = zero;
        reinterpret_cast<__m128*>(block)[1] = zero;
    }
    hkBlockStreamAllocator* alloc = m_allocator;
    int idx = m_blocks.getSize();
    block->m_allocator = alloc;
    block->m_blockIndexInStream = idx;
    m_blocks.pushBack(block);
    return block;
}
}   // namespace ns_hkBlockStreamBase_Stream_blockAlloc
