// Functions of Havok/physics/physics/dynamics/world/cachemanager/hknpCollisionCacheManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x14176e450
namespace ns_hknpCollisionCacheManager_appendBodyPairsToStream {
struct Object {
    int32_t x;
    int32_t y;
};

struct PointArray {
    Object* items;
    int32_t count;
};

struct Object2 {
    uint64_t unk00;
    uint8_t* data;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
};

void hkBlockStreamBase_Writer_setToEndOfStream(Object2* buffer, void* source);
uint8_t* hkBlockStreamBase_Writer_allocateAndAccessNewBlock(Object2* buffer);
void hkBlockStreamBase_Writer_finalize(Object2* buffer);

void hknpCollisionCacheManager_appendBodyPairsToStream(void* source, PointArray* points)
{
    Object2 buffer;
    buffer.unk00 = 0;
    hkBlockStreamBase_Writer_setToEndOfStream(&buffer, source);

    for (int32_t i = 0; i < points->count; ++i)
    {
        uint8_t* dest;
        uint32_t offset = buffer.unk10;
        if ((int32_t)(offset + 8) <= 0xfe0)
        {
            uint8_t* base = buffer.data + 0x20;
            dest = base + (int32_t)offset;
        }
        else
        {
            dest = hkBlockStreamBase_Writer_allocateAndAccessNewBlock(&buffer);
        }

        Object* src = &points->items[i];
        *(int32_t*)dest = src->x;
        *(int32_t*)(dest + 4) = src->y;

        ++buffer.unk14;
        buffer.unk10 += 8;
    }

    hkBlockStreamBase_Writer_finalize(&buffer);
}
}   // namespace ns_hknpCollisionCacheManager_appendBodyPairsToStream

// @f4 0x14176e4f0
namespace ns_hknpCollisionCacheManager_ctor {
// src: PC_PDB_2019 0x14176e4f0
// hknpCollisionCacheManager: twelve collision cache block streams, the forced new body pairs and three link-cell
// grids of stream ranges (Havok/Physics/Physics/Dynamics/World/CacheManager/hknpCollisionCacheManager.cpp).

class hkMemoryAllocator;
class hkThreadLocalBlockStreamAllocator;

struct hkResult
{
    int m_enum;
    hkResult() {}
};

struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc

// default-constructs n elements in place
template <typename T>
__forceinline void hkArrayUtil_construct(T* t, int n)
{
    for (int i = 0; i < n; ++i)
    {
        ::new (static_cast<void*>(t + i)) T;
    }
}

template <typename T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
    hkArray(T* buffer, int size, int capacity) : m_data(buffer), m_size(size), m_capacityAndFlags(capacity | 0x80000000) {}

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    T& operator[](int i) { return m_data[i]; }

    __forceinline void reserve(int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, newSize, sizeof(T));
        }
    }

    __forceinline void setSize(int n)
    {
        reserve(n);
        hkArrayUtil_construct(m_data + m_size, n - m_size);
        m_size = n;
    }
};

// an array whose first N elements live in the object; storage starts 0x20 bytes after the array header
template <typename T, int N>
struct hkInplaceArray : public hkArray<T>
{
    hkInplaceArray() : hkArray<T>(m_storage, 0, N) {}

    char m_storagePad[0x10];
    T m_storage[N];
};

namespace hkBlockStreamBase
{
    struct Block;

    struct Range
    {
        Block* m_startBlock;
        int m_startByteLocation;
        int m_numElements;

        Range() : m_numElements(0) {}
        void setEmpty() { m_startBlock = 0; m_numElements = 0; }
    };

    class Stream
    {
    public:
        void initBlockStream(hkThreadLocalBlockStreamAllocator* tlAllocator, bool zeroNewBlocks = false);

        char m_header[0x20];
        hkInplaceArray<Block*, 24> m_blocks;
    };
}

struct hknpBodyIdPair
{
    unsigned int m_bodyA;
    unsigned int m_bodyB;
};

class hknpCollisionCacheStream : public hkBlockStreamBase::Stream
{
};

template <typename T>
struct hknpGrid
{
    hkArray<T> m_entries;

    __forceinline void setSize(int size)
    {
        m_entries.setSize(size);
        for (int i = 0; i < m_entries.getSize(); i++)
        {
            m_entries[i].setEmpty();
        }
    }
};

class hknpCollisionCacheManager
{
public:
    hknpCollisionCacheManager(hkThreadLocalBlockStreamAllocator* tlAllocator, int numLinkCells);

    hknpCollisionCacheStream m_cacheStream;
    hknpCollisionCacheStream m_childCacheStream;
    hknpCollisionCacheStream m_mergeCacheStream;
    hknpCollisionCacheStream m_mergeChildCacheStream;
    hknpCollisionCacheStream m_newCacheStream;
    hknpCollisionCacheStream m_newChildCacheStream;
    hknpCollisionCacheStream m_inactiveCacheStream;
    hknpCollisionCacheStream m_inactiveChildCacheStream;
    hknpCollisionCacheStream m_newUserCacheStream;
    hknpCollisionCacheStream m_newUserChildCacheStream;
    hknpCollisionCacheStream m_crossGridCacheStream;
    hknpCollisionCacheStream m_crossGridChildCacheStream;
    hkArray<hknpBodyIdPair> m_forcedNewBodyPairs;
    hknpGrid<hkBlockStreamBase::Range> m_cacheGrid;
    hknpGrid<hkBlockStreamBase::Range> m_mergeCacheGrid;
    hknpGrid<hkBlockStreamBase::Range> m_inactiveCacheGrid;
};

hknpCollisionCacheManager::hknpCollisionCacheManager(hkThreadLocalBlockStreamAllocator* tlAllocator, int numLinkCells)
{
    m_cacheStream.initBlockStream(tlAllocator);
    m_newCacheStream.initBlockStream(tlAllocator);
    m_mergeCacheStream.initBlockStream(tlAllocator);
    m_newUserCacheStream.initBlockStream(tlAllocator);
    m_inactiveCacheStream.initBlockStream(tlAllocator);
    m_crossGridCacheStream.initBlockStream(tlAllocator);

    m_cacheGrid.setSize(numLinkCells);
    m_mergeCacheGrid.setSize(numLinkCells);

    m_childCacheStream.initBlockStream(tlAllocator);
    m_newChildCacheStream.initBlockStream(tlAllocator);
    m_mergeChildCacheStream.initBlockStream(tlAllocator);
    m_newUserChildCacheStream.initBlockStream(tlAllocator);
    m_inactiveChildCacheStream.initBlockStream(tlAllocator);
    m_crossGridChildCacheStream.initBlockStream(tlAllocator);
}
}   // namespace ns_hknpCollisionCacheManager_ctor

// @f4 0x14176ed70
namespace ns_hknpCollisionCacheManager_clear {
struct Object;

struct Object
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
    uint8_t pad101[0xff];
    unsigned char m200; // +0x200
    uint8_t pad201[0xff];
    unsigned char m300; // +0x300
    uint8_t pad301[0xff];
    unsigned char m400; // +0x400
    uint8_t pad401[0xff];
    unsigned char m500; // +0x500
    uint8_t pad501[0xff];
    unsigned char m600; // +0x600
    uint8_t pad601[0xff];
    unsigned char m700; // +0x700
    uint8_t pad701[0xff];
    unsigned char m800; // +0x800
    uint8_t pad801[0xff];
    unsigned char m900; // +0x900
    uint8_t pad901[0xff];
    unsigned char ma00; // +0xa00
    uint8_t pada01[0xff];
    unsigned char mb00; // +0xb00
};

void hkBlockStreamBase_Stream_clear(void*, void*);

void hknpCollisionCacheManager_clear(Object* apArg1, void* apArg2)
{
    hkBlockStreamBase_Stream_clear(apArg1, apArg2);
    hkBlockStreamBase_Stream_clear(&apArg1->m400, apArg2);
    hkBlockStreamBase_Stream_clear(&apArg1->m200, apArg2);
    hkBlockStreamBase_Stream_clear(&apArg1->m800, apArg2);
    hkBlockStreamBase_Stream_clear(&apArg1->m600, apArg2);
    hkBlockStreamBase_Stream_clear(&apArg1->ma00, apArg2);
    hkBlockStreamBase_Stream_clear(&apArg1->m100, apArg2);
    hkBlockStreamBase_Stream_clear(&apArg1->m500, apArg2);
    hkBlockStreamBase_Stream_clear(&apArg1->m300, apArg2);
    hkBlockStreamBase_Stream_clear(&apArg1->m900, apArg2);
    hkBlockStreamBase_Stream_clear(&apArg1->m700, apArg2);
    hkBlockStreamBase_Stream_clear(&apArg1->mb00, apArg2);
}
}   // namespace ns_hknpCollisionCacheManager_clear

// @f4 0x14176ee40
namespace ns_hknpCollisionCacheManager_dispatchBodyPairs {
extern void hkBlockStreamBase_Writer_setToEndOfStream(uint64_t, uint64_t, uint64_t);
extern void hkBlockStreamBase_Writer_finalize(uint64_t);
extern void hknpCollisionDispatcher_dispatchBodyPairs(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void hknpCollisionCacheManager_dispatchBodyPairs(int64_t argument1,int64_t argument2,uint64_t argument3,uint64_t argument4, uint64_t argument5)
{
  uint64_t buffer38 [6];

  buffer38[0] = 0;
  hkBlockStreamBase_Writer_setToEndOfStream((uint64_t)(buffer38), (uint64_t)(argument3), (uint64_t)(argument1 + 0x400));
  hknpCollisionDispatcher_dispatchBodyPairs((uint64_t)(*(uint64_t *)(argument2 + 0x1f8)), (uint64_t)(argument2), (uint64_t)(argument4), (uint64_t)(buffer38), (uint64_t)(argument5));
  hkBlockStreamBase_Writer_finalize((uint64_t)(buffer38));
  return;
}
}   // namespace ns_hknpCollisionCacheManager_dispatchBodyPairs

// @f4 0x14176eeb0
namespace ns_hknpCollisionCacheManager_sortNewCaches {
class hkThreadLocalBlockStreamAllocator;

namespace hkBlockStreamBase {
class Range { public:
    void* m_blocks;
    int m_a;
    int m_numBlocks;
};
class Stream { public:
    void* m_allocator;
    int m_numTotalElements;
    int m_pad;
    char m_rest[0xf0];
    void reset(hkThreadLocalBlockStreamAllocator* __restrict a);
    void append(hkThreadLocalBlockStreamAllocator* __restrict a, Stream* s);
};
}

class hknpCollisionCacheStream : public hkBlockStreamBase::Stream {};

template <class T> class hknpGrid { public:
    T* m_data;
    int m_size;
    int m_cap;
    int m_pad;
};

class hknpSimulationThreadContext { public:
    char pad[0x278];
    hkThreadLocalBlockStreamAllocator* m_tempAllocator;
};

class hknpCollisionCacheSorter { public:
    static void sortCaches(const hknpSimulationThreadContext& ctx, hknpCollisionCacheStream* a,
                           hknpCollisionCacheStream* b, hknpGrid<hkBlockStreamBase::Range>* g,
                           hknpGrid<hkBlockStreamBase::Range>* g2);
};

class hknpCollisionCacheManager { public:
    hknpCollisionCacheStream m_cacheStream;
    hknpCollisionCacheStream m_childCacheStream;
    hknpCollisionCacheStream m_mergeCacheStream;
    hknpCollisionCacheStream m_mergeChildCacheStream;
    hknpCollisionCacheStream m_newCacheStream;
    hknpCollisionCacheStream m_newChildCacheStream;
    char m_pad[0xc20 - 0x600];
    hknpGrid<hkBlockStreamBase::Range> m_mergeCacheGrid;
    void sortNewCaches(const hknpSimulationThreadContext& threadContext);
};

// src: PC_PDB_2019 0x14176eeb0
void hknpCollisionCacheManager::sortNewCaches(const hknpSimulationThreadContext& threadContext)
{
    if (m_newCacheStream.m_numTotalElements) {
        hknpGrid<hkBlockStreamBase::Range>& grid = m_mergeCacheGrid;
        for (int i = 0; i < grid.m_size; ++i) {
            hkBlockStreamBase::Range& r = grid.m_data[i];
            r.m_blocks = 0;
            r.m_numBlocks = 0;
        }
        hknpCollisionCacheSorter::sortCaches(threadContext, &m_newCacheStream, &m_newChildCacheStream, &grid, 0);
        m_mergeCacheStream.append(threadContext.m_tempAllocator, &m_newCacheStream);
        m_mergeChildCacheStream.append(threadContext.m_tempAllocator, &m_newChildCacheStream);
        m_newCacheStream.reset(threadContext.m_tempAllocator);
        m_newChildCacheStream.reset(threadContext.m_tempAllocator);
    }
}
}   // namespace ns_hknpCollisionCacheManager_sortNewCaches
