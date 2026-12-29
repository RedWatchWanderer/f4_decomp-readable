// Functions of Havok/common/base/container/blockstream/hkBlockStreamBaseIterators in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <intrin.h>
#include <atomic>
#include "hkPlanarPrelude.h"

// @f4 0x14175e520
namespace ns_hkBlockStreamBase_Reader_setToStartOfStream {
struct StringSource
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void** unk20;
};

struct StringResult
{
    void* data;
    void* chars;
    uint32_t unk10;
    uint32_t length;
};

void hkBlockStreamBase_Reader_setToStartOfStream(StringResult* result, StringSource* source)
{
    void* block = *source->unk20;
    result->data = block;

    void* chars = (uint8_t*)block + 0x20;
    result->chars = chars;

    uint32_t length = *(uint16_t*)block;
    result->length = length;
    result->unk10 = 0x7fffffff;
    if (length == 0)
        chars = 0;
    result->chars = chars;
}
}   // namespace ns_hkBlockStreamBase_Reader_setToStartOfStream

// @f4 0x14175e560
namespace ns_hkBlockStreamBase_Reader_setToRange {
struct Source {
    char* data;
    uint16_t unk08;
    uint16_t prefix;
    uint32_t count;
};

struct Dest {
    char* base;
    char* region;
    uint32_t remaining;
    uint32_t prefix;
};

void hkBlockStreamBase_Reader_setToRange(Dest* dest, const Source* source)
{
    uint32_t count = source->count;
    if (count == 0) {
        dest->region = 0;
        return;
    }
    char* data = source->data;
    uint16_t skip = source->unk08;
    char* region = data + 0x20 + skip;
    dest->base = data;
    char* empty = 0;
    uint32_t prefix = source->prefix;
    uint32_t remaining = count - prefix;
    dest->prefix = prefix;
    if (prefix == 0)
        region = empty;
    dest->remaining = remaining;
    dest->region = region;
}
}   // namespace ns_hkBlockStreamBase_Reader_setToRange

// @f4 0x14175e5b0
namespace ns_hkBlockStreamBase_Reader_advanceToNewBlock {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct Block
{
    uint16_t unknown000;
    uint8_t unknown002[0x06];
    Block* unknown008;
    uint8_t unknown010[0x10];
    uint8_t unknown020;
    uint8_t unknown021[0x5f];
    uint8_t unknown080;
};

struct Reader
{
    Block* unknown000;
    void const* unknown008;
    int32_t unknown010;
    int32_t unknown014;
};

void const* hkBlockStreamBase_Reader_advanceToNewBlock(Reader* reader)
{
    int32_t remaining = reader->unknown010;
    if (remaining == 0)
    {
        reader->unknown000 = NULL;
        reader->unknown008 = NULL;
        return NULL;
    }
    Block* block = reader->unknown000;
    Block* next = block->unknown008;
    reader->unknown000 = next;
    if (next == NULL)
    {
        reader->unknown008 = NULL;
        return NULL;
    }
    int32_t count = next->unknown000;
    int32_t chunk = remaining;
    if (count < remaining)
        chunk = count;
    if (chunk <= 0)
    {
        reader->unknown008 = NULL;
        return NULL;
    }
    void const* advanced = &next->unknown020;
    int32_t newRemaining = remaining - chunk;
    reader->unknown014 = chunk;
    reader->unknown008 = advanced;
    reader->unknown010 = newRemaining;
    _mm_prefetch((char const*)next->unknown008, _MM_HINT_NTA);
    _mm_prefetch((char const*)&next->unknown080, _MM_HINT_NTA);
    return advanced;
}
}   // namespace ns_hkBlockStreamBase_Reader_advanceToNewBlock

// @f4 0x14175e620
namespace ns_hkBlockStreamBase_Writer_setToStartOfStream {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkThreadLocalBlockStreamAllocator;

class hkBlockStreamBase
{
public:
    class Stream
    {
    public:
        uint8_t unknown000[0x20];
        void** unknown020;
    };

    class Writer
    {
    public:
        Stream* stream;
        void* unknown008;
        uint32_t unknown010;
        uint32_t unknown014;
        hkThreadLocalBlockStreamAllocator* allocator;
    };
};

void hkBlockStreamBase_Writer_setToStartOfStream(hkBlockStreamBase::Writer* writer, hkThreadLocalBlockStreamAllocator* allocator, hkBlockStreamBase::Stream* stream)
{
    void** blocks = stream->unknown020;
    void* first = *blocks;
    writer->unknown010 = 0;
    writer->unknown014 = 0;
    writer->allocator = allocator;
    writer->stream = stream;
    _mm_prefetch((const char*)first, _MM_HINT_NTA);
    writer->unknown008 = first;
}
}   // namespace ns_hkBlockStreamBase_Writer_setToStartOfStream

// @f4 0x14175e650
namespace ns_hkBlockStreamBase_Writer_setToEndOfStream {
void hkBlockStreamBase_Writer_setToEndOfStream(int64_t *self,int64_t allocator,int64_t blockStream)
{
  uint16_t value1;
  uint16_t *value2;

  value2 = *(uint16_t **)(*(int64_t *)(blockStream + 0x20) + -8 + (int64_t)*(int *)(blockStream + 0x28) * 8)
  ;
  self[3] = allocator;
  *self = blockStream;
  *(uint32_t *)(self + 2) = (uint32_t)value2[1];
  value1 = *value2;
  *(uint32_t *)((int64_t)self + 0x14) = (uint32_t)value1;
  *(int *)(blockStream + 8) = *(int *)(blockStream + 8) - (uint32_t)value1;
  self[1] = (int64_t)value2;
  return;
}
}   // namespace ns_hkBlockStreamBase_Writer_setToEndOfStream

// @f4 0x14175e690
namespace ns_hkBlockStreamBase_Writer_batchReserveAndAdvance {
class hkBlockStreamBase
{
public:
	class Writer
	{
	public:
		void batchReserveAndAdvance(int numElements, int elementSize);

	protected:
		void* allocateAndAccessNewBlock();

	public:
		uint8_t unk00[0x10];
		int m_currentByteLocation;     // 10
		int m_numElementsInCurrentBlock;  // 14
	};
};

static inline int Min2(int a, int b) { return a < b ? a : b; }

// src: PC_PDB_2019 0x14175e690
void hkBlockStreamBase::Writer::batchReserveAndAdvance(int numElements, int elementSize)
{
	const int byteLocation = m_currentByteLocation;
	const int numInBlock = Min2(numElements, (0xFE0 - byteLocation) / elementSize);
	if (numInBlock > 0) {
		m_currentByteLocation = numInBlock * elementSize + byteLocation;
		m_numElementsInCurrentBlock += numInBlock;
		numElements -= numInBlock;
	}
	const int perBlock = 0xFE0 / elementSize;
	while (numElements > 0) {
		const int num = Min2(numElements, perBlock);
		allocateAndAccessNewBlock();
		m_numElementsInCurrentBlock += num;
		m_currentByteLocation += num * elementSize;
		numElements -= num;
	}
}
}   // namespace ns_hkBlockStreamBase_Writer_batchReserveAndAdvance

// @f4 0x14175e740
namespace ns_hkBlockStreamBase_Writer_finalize {
struct Object
{
    uint8_t unk00[8];
    uint32_t written;
    uint8_t unk0c[0x1c];
    int unk28;
};

struct Object2
{
    uint32_t value;
    uint64_t unk08;
};

struct Stream
{
    Object* buffer;
    Object2* current;
    uint32_t unk10;
    uint32_t length;
    void* source;
};

void hkBlockStreamBase_Stream_popBack(Object* buffer, void* source);

void hkBlockStreamBase_Writer_finalize(Stream* stream)
{
    uint32_t length = stream->length;

    if (length == 0 && stream->buffer->unk28 > 1)
    {
        hkBlockStreamBase_Stream_popBack(stream->buffer, stream->source);
        stream->current = 0;
        return;
    }

    uint32_t high = stream->unk10;
    Object2* current = stream->current;
    current->unk08 = 0;
    current->value = ((uint16_t)high << 16) | (uint16_t)length;
    stream->buffer->written += length;
    stream->current = 0;
}
}   // namespace ns_hkBlockStreamBase_Writer_finalize

// @f4 0x14175e7b0
namespace ns_hkBlockStreamBase_Writer_allocateAndAccessNewBlock {
struct Node {
    uint32_t packedValue;
    uint32_t unk04;
    Node* next;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t payload;
};

struct Owner {
    uint64_t unk00;
    uint32_t count;
    uint32_t unk0c;
};

struct Cursor {
    Owner* owner;
    Node* node;
    uint32_t key;
    uint32_t count;
    void* context;
};

Node* hkBlockStreamBase_Stream_blockAlloc(Owner* owner, void* context);

uint64_t* hkBlockStreamBase_Writer_allocateAndAccessNewBlock(Cursor* cursor)
{
    Node* result = hkBlockStreamBase_Stream_blockAlloc(cursor->owner, cursor->context);

    uint32_t key = cursor->key;
    uint32_t count = cursor->count;
    Node* oldNode = cursor->node;

    oldNode->next = result;
    oldNode->packedValue = ((uint16_t)key << 16) | (uint16_t)count;
    cursor->owner->count += count;
    cursor->node = result;
    cursor->key = 0;
    cursor->count = 0;

    return &result->payload;
}
}   // namespace ns_hkBlockStreamBase_Writer_allocateAndAccessNewBlock

// @f4 0x14175e810
namespace ns_hkBlockStreamBase_Consumer_setToStartOfStream {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    uint8_t m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x14];
    int m14; // +0x14
    void* __restrict m18; // +0x18
    unsigned int m20; // +0x20
    uint8_t pad24[0x4];
    void* m28; // +0x28
};

void hkBlockStreamBase_Reader_setToStartOfStream(void*, void*, Object*);

int hkBlockStreamBase_Consumer_setToStartOfStream(Object2* apArg1, void* apArg2, Object* apArg3)
{
    apArg3->m18 = 1;
    hkBlockStreamBase_Reader_setToStartOfStream(apArg1, apArg3, apArg3);
    (&apArg1->m18)[0] = apArg3;
    uint32_t value = (&apArg1->m14)[0];
    apArg1->m28 = apArg2;
    (&apArg1->m20)[0] = value;
    return value;
}
}   // namespace ns_hkBlockStreamBase_Consumer_setToStartOfStream

// @f4 0x14175e860
namespace ns_hkBlockStreamBase_Consumer_setToRange {
struct Result
{
    uint64_t unk00;
    void* object08;
    uint32_t unk10;
    uint32_t value14;
    void* target18;
    uint32_t value20;
    uint32_t unk24;
    void* arg28;
};

struct Source
{
    void* first00;
    uint32_t unk08;
    uint32_t count0c;
};

struct Target
{
    uint8_t unk00[0x18];
    uint8_t flag18;
};

void hkBlockStreamBase_Reader_setToRange(Result* result, Source* source, Target* target, void* arg4);

void hkBlockStreamBase_Consumer_setToRange(Result* result, void* allocator, Target* target, void* streamPpu, Source* __restrict source)
{
    if (source->count0c == 0)
    {
        result->object08 = 0;
        return;
    }

    target->flag18 = 1;
    hkBlockStreamBase_Reader_setToRange(result, source, target, streamPpu);

    uint32_t value = result->value14;
    result->value20 = value;
    result->target18 = target;
    result->arg28 = allocator;

    if (source->first00 == 0 || source->count0c == 0)
        result->value20 = 0;
}
}   // namespace ns_hkBlockStreamBase_Consumer_setToRange

// @f4 0x14175e8e0
namespace ns_hkBlockStreamBase_Consumer_freeAndAdvanceToNewBlock {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
    uint8_t pad8[0xc];
    int m14; // +0x14
    void* m18; // +0x18
    int m20; // +0x20
    uint8_t pad24[0x4];
    void* m28; // +0x28
};

struct Object2
{
    unsigned short m0; // +0x0
    uint8_t pad2[0x2];
    int m4; // +0x4
};


void hkBlockStreamBase_Stream_freeBlockWithIndex(void*, void*, void*, int);
void* hkBlockStreamBase_Reader_advanceToNewBlock(Object*);

void* hkBlockStreamBase_Consumer_freeAndAdvanceToNewBlock(Object* apArg1)
{
    Object2* value = apArg1->m0;
    int value2 = apArg1->m20;
    void* result = hkBlockStreamBase_Reader_advanceToNewBlock(apArg1);
    apArg1->m20 = apArg1->m14;
    if (value->m0 == value2)
    {
        hkBlockStreamBase_Stream_freeBlockWithIndex(apArg1->m18, apArg1->m28, value, value->m4);
    }
    else
    {
        _InterlockedExchangeAdd((long*)&(*(int*)&value->m0), -value2);
    }
    return result;
}
}   // namespace ns_hkBlockStreamBase_Consumer_freeAndAdvanceToNewBlock

// @f4 0x14175e950
namespace ns_hkBlockStreamBase_RandomAccessConsumer_consumeCurrentBlock {
// src: PC_PDB_2019 0x14175e950  hkBlockStreamBase::RandomAccessConsumer::consumeCurrentBlock

class hkThreadLocalBlockStreamAllocator;

namespace hkBlockStreamBase
{

// A block of stream elements: the first word counts the elements still in use, the second its
// capacity; readers release elements with an atomic 32-bit read-modify-write on the count.
struct Block
{
    unsigned short m_numElements;   // 0x00
    unsigned short m_capacity;      // 0x02
    int m_blockIndex;               // 0x04
};

class Stream
{
protected:
    void freeBlockWithIndex(hkThreadLocalBlockStreamAllocator* __restrict allocator,
                            Block* __restrict block, int index);

    friend class RandomAccessConsumer;
};

class RandomAccessConsumer
{
public:
    Stream* m_blockStream;                           // 0x00
    int m_debugOffset;                               // 0x08
    hkThreadLocalBlockStreamAllocator* m_allocator;  // 0x10
    Block* m_currentBlock;                           // 0x18
    int m_numElementsToFreeInCurrentBlock;           // 0x20

protected:
    void consumeCurrentBlock();
};

void RandomAccessConsumer::consumeCurrentBlock()
{
    if (m_blockStream)
    {
        Block* block = m_currentBlock;
        if (block->m_numElements == m_numElementsToFreeInCurrentBlock)
        {
            m_blockStream->freeBlockWithIndex(m_allocator, block, block->m_blockIndex);
        }
        else
        {
            // Give the elements back while other threads may still be reading the block.
            reinterpret_cast<std::atomic<int>*>(&block->m_numElements)
                ->fetch_sub(m_numElementsToFreeInCurrentBlock);
        }
    }
}

}
}   // namespace ns_hkBlockStreamBase_RandomAccessConsumer_consumeCurrentBlock

// @f4 0x14175e990
namespace ns_hkBlockStreamBase_Modifier_advanceToNewBlock {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class hkThreadLocalBlockStreamAllocator;

namespace hkBlockStreamBase
{
    struct BlockHeader
    {
        uint16_t elementCount;
        uint8_t unknown002[0x6];
        BlockHeader* nextBlock;
        uint8_t unknown010[0x10];
    };

    class Reader
    {
    public:
        BlockHeader* currentBlock;
        void* currentData;
        int blocksLeft;
        int blockElementsLeft;
    };

    class Modifier : public Reader
    {
    public:
        hkThreadLocalBlockStreamAllocator* m_allocator;
    };
}

void* hkBlockStreamBase_Modifier_advanceToNewBlock(hkBlockStreamBase::Modifier* const object)
{
    if (object->blocksLeft == 0)
    {
        object->currentBlock = nullptr;
        object->currentData = nullptr;
        return nullptr;
    }
    object->currentBlock = object->currentBlock->nextBlock;
    if (object->currentBlock == nullptr)
    {
        object->currentData = nullptr;
        return nullptr;
    }
    int numElements = object->currentBlock->elementCount;
    int elementsToUse = object->blocksLeft;
    if (numElements < object->blocksLeft)
        elementsToUse = numElements;
    if (elementsToUse <= 0)
    {
        object->currentData = nullptr;
        return nullptr;
    }
    object->blockElementsLeft = elementsToUse;
    object->blocksLeft -= elementsToUse;
    object->currentData = object->currentBlock + 1;
    return object->currentBlock + 1;
}
}   // namespace ns_hkBlockStreamBase_Modifier_advanceToNewBlock

// @f4 0x14175e9f0
namespace ns_hkMath_min2_int_int_hkBlockStreamBaseIterators {
int hkMath_min2_int_int_hkBlockStreamBaseIterators(int apArg1, int apArg2)
{
    return (apArg1 < apArg2 ? apArg1 : apArg2);
}
}   // namespace ns_hkMath_min2_int_int_hkBlockStreamBaseIterators

// @f4 0x14175ea00
namespace ns_hkAddByteOffsetConst_hkBlockStreamBase_Block {
// hkAddByteOffsetConst_hkBlockStreamBase_Block: adds a byte offset to a buffer pointer.
char* hkAddByteOffsetConst_hkBlockStreamBase_Block(char* a, size_t b) {
    return a + b;
}
}   // namespace ns_hkAddByteOffsetConst_hkBlockStreamBase_Block

// @f4 0x14175ea10
namespace ns_hkBlockStreamBase_Block_atomicDecreaseElementCount {
class hkBlockStreamBase { public: class Block { public: volatile long elementCount; void atomicDecreaseElementCount(int numElementsToFree); }; };
// src: PC_PDB_2019 0x14175ea10
void hkBlockStreamBase::Block::atomicDecreaseElementCount(int numElementsToFree) { _InterlockedExchangeAdd(&elementCount, -numElementsToFree); }
}   // namespace ns_hkBlockStreamBase_Block_atomicDecreaseElementCount

// @f4 0x14175ea20
namespace ns_hkCriticalSection_atomicExchangeAdd {
class hkCriticalSection { public: static unsigned int atomicExchangeAdd(unsigned int* var, int increment); };
// src: PC_PDB_2019 0x14175ea20
unsigned int hkCriticalSection::atomicExchangeAdd(unsigned int* var, int increment) { return _InterlockedExchangeAdd(reinterpret_cast<long*>(var), increment); }
}   // namespace ns_hkCriticalSection_atomicExchangeAdd

// @f4 0x14175ea30
namespace ns_hkBlockStreamBase_Block_begin {
struct Obj
{
    char pad[32];
    char f;
};

void* hkBlockStreamBase_Block_begin(Obj* p)
{
    return &p->f;
}
}   // namespace ns_hkBlockStreamBase_Block_begin

// @f4 0x14175ea40
namespace ns_hkBlockStreamBase_Writer_finalizeLastBlock {
// src: Havok 2014.1.0 SDK, Common/Base/Container/BlockStream/hkBlockStreamBaseBlock.h and
// hkBlockStreamBaseBlock.inl, Common/Base/Container/BlockStream/hkBlockStreamBaseStream.h,
// Common/Base/Container/BlockStream/hkBlockStreamBaseIterators.h and hkBlockStreamBaseIterators.inl,
// Common/Base/Types/hkBaseTypes.h

typedef unsigned short hkUint16;
typedef unsigned int hkUint32;

class hkBlockStreamAllocator;

namespace hkBlockStreamBase
{
    class Stream;

    struct Block
    {
    public:
        typedef hkUint16 CountType;

        void setNumElements(CountType numElements);
        void setBytesUsed(CountType numBytes);

    protected:
        hkUint32 m_numElementsAndBytesUsed;

    public:
        int m_blockIndexInStream;
        Block* m_next;
    };

    inline void Block::setNumElements(CountType numElements)
    {
        m_numElementsAndBytesUsed = ((m_numElementsAndBytesUsed & 0xffff0000) | (static_cast<hkUint32>(numElements)));
    }

    inline void Block::setBytesUsed(CountType numBytes)
    {
        m_numElementsAndBytesUsed = ((static_cast<hkUint32>(numBytes) << 16) | (m_numElementsAndBytesUsed & 0x0000ffff));
    }

    class Stream
    {
    public:
        friend class Writer;

    protected:
        hkBlockStreamAllocator* m_allocator;
        int m_numTotalElements;
    };

    class Writer
    {
    protected:
        // src: PDB 1.10.155
        void finalizeLastBlock(Block* __restrict thisBlock, Block* __restrict nextBlockPpu, int thisBlockNumElements,
                               int bytesUsed);

    public:
        Stream* m_blockStream;
    };

    // src: PDB 1.10.155 (function name, parameter names)
    void Writer::finalizeLastBlock(Block* __restrict thisBlock, Block* __restrict nextBlockPpu,
                                   int thisBlockNumElements, int bytesUsed)
    {
        thisBlock->m_next = nextBlockPpu;
        thisBlock->setNumElements(Block::CountType(thisBlockNumElements));
        thisBlock->setBytesUsed(Block::CountType(bytesUsed));
        m_blockStream->m_numTotalElements += thisBlockNumElements;
    }
}
}   // namespace ns_hkBlockStreamBase_Writer_finalizeLastBlock

// @f4 0x14175ea60
namespace ns_hkBlockStreamBase_Block_getBytesUsed {
struct Obj
{
    char pad[2];
    unsigned short f;
};

unsigned short hkBlockStreamBase_Block_getBytesUsed(Obj* p)
{
    return p->f;
}
}   // namespace ns_hkBlockStreamBase_Block_getBytesUsed

// @f4 0x14175ea70
namespace ns_hkBlockStreamBase_Consumer_getCurrentBlock {
// src: PC_PDB_2019 0x14175ea70  hkBlockStreamBase::Consumer::getCurrentBlock
struct Consumer
{
    void* currentBlock;       // 0x00
    void* getCurrentBlock();
};

void* Consumer::getCurrentBlock()
{
    return currentBlock;
}
}   // namespace ns_hkBlockStreamBase_Consumer_getCurrentBlock

// @f4 0x14175ea80
namespace ns_hkBlockStreamBase_Block_setBytesUsed {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkBlockStreamBase
{
public:
    class Block
    {
    public:
        void setBytesUsed(unsigned short bytesUsed);

        uint32_t bytesUsedAndFlags;
    };
};

void hkBlockStreamBase::Block::setBytesUsed(unsigned short bytesUsed)
{
    bytesUsedAndFlags = (bytesUsedAndFlags & 0xffff) | (static_cast<uint32_t>(bytesUsed) << 16);
}
}   // namespace ns_hkBlockStreamBase_Block_setBytesUsed

// @f4 0x14175ea90
namespace ns_hkBlockStreamBase_Reader_setEmpty {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};


void hkBlockStreamBase_Reader_setEmpty(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace ns_hkBlockStreamBase_Reader_setEmpty

// @f4 0x14175eaa0
namespace ns_hkBlockStreamBase_Block_setNumElements {
class hkBlockStreamAllocator;
class hkBlockStreamBase {
public:
    class Stream;
    struct Block {
        void setNumElements(uint16_t numElements);
        uint32_t m_numElementsAndBytesUsed;   // 00
        int m_blockIndexInStream;             // 04
        Block* m_next;                        // 08
        hkBlockStreamAllocator* m_allocator;  // 10
        Stream* m_blockStream;                // 18
        uint8_t m_data[4064];                 // 20
    };
};

// src: PC_PDB_2019 0x14175eaa0
void hkBlockStreamBase::Block::setNumElements(uint16_t numElements) {
    m_numElementsAndBytesUsed = (m_numElementsAndBytesUsed & 0xffff0000) | numElements;
}
}   // namespace ns_hkBlockStreamBase_Block_setNumElements
