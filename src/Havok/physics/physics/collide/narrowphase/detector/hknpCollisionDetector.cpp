// Functions of Havok/physics/physics/collide/narrowphase/detector/hknpCollisionDetector in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x14176c000
namespace ns_hknpShapeKeyArrayCacheCdDetector_destructCollisionCache {
// Minimal declarations needed for the target's signature. Only the target is defined.
class hknpSimulationThreadContext;
class hknpModifierSharedData;
struct hknpCollisionCache;
class hknpCollisionCacheStream;
struct hknpCdBodyBase;
struct hknpCollisionCacheDestructReason {
	enum Enum {
		INVALID = -1,
		REMOVED,
		DESTROYED,
		SHAPE_CHANGED,
		NUM_TYPES
	};
};

class hknpShapeKeyArrayCacheCdDetector {
public:
	virtual void destructCollisionCache(hknpSimulationThreadContext const& tl,
		hknpModifierSharedData const& sharedData,
		hknpCollisionCache* cacheToDestruct,
		hknpCollisionCacheStream* childCdCacheStream,
		hknpCollisionCacheStream* childCdCacheStreamPpu,
		hknpCdBodyBase* __restrict cdBodyA,
		hknpCdBodyBase* __restrict cdBodyB,
		hknpCollisionCacheDestructReason::Enum reason);
};

// src: PC_PDB_2019 0x14176c000
void hknpShapeKeyArrayCacheCdDetector::destructCollisionCache(
	hknpSimulationThreadContext const& tl,
	hknpModifierSharedData const& sharedData,
	hknpCollisionCache* cacheToDestruct,
	hknpCollisionCacheStream* childCdCacheStream,
	hknpCollisionCacheStream* childCdCacheStreamPpu,
	hknpCdBodyBase* __restrict cdBodyA,
	hknpCdBodyBase* __restrict cdBodyB,
	hknpCollisionCacheDestructReason::Enum reason)
{
}
}   // namespace ns_hknpShapeKeyArrayCacheCdDetector_destructCollisionCache

// @f4 0x14176c010
namespace ns_hknpCollisionCacheUtils_getLeafShapeKeys {
void hknpCollisionCacheUtils_getLeafShapeKeys(uint32_t *argument1,uint32_t *argument2,uint32_t *argument3)
{
  if (*(char *)(argument1 + 2) == '\x01') {
    *argument3 = *argument1;
    return;
  }
  if (*(char *)(argument1 + 2) == '\x02') {
    *argument2 = *argument1;
  }
  return;
}
}   // namespace ns_hknpCollisionCacheUtils_getLeafShapeKeys

// @f4 0x14176c030
namespace ns_hkBlockStream_Consumer_ctor {
// src: PC_PDB_2019 0x14176c030  hknpCollisionCacheConsumer::hknpCollisionCacheConsumer()
struct hkBlockStream_Consumer_ctor
{
    hkBlockStream_Consumer_ctor();
};

hkBlockStream_Consumer_ctor::hkBlockStream_Consumer_ctor()
{
}
}   // namespace ns_hkBlockStream_Consumer_ctor

// @f4 0x14176c040
namespace ns_hkBlockStreamBase_Consumer_ctor {
// src: PC_PDB_2019 0x14176c040  hkBlockStreamBase::Consumer::Consumer()
struct hkBlockStreamBase_Consumer_ctor
{
    hkBlockStreamBase_Consumer_ctor();
};

hkBlockStreamBase_Consumer_ctor::hkBlockStreamBase_Consumer_ctor()
{
}
}   // namespace ns_hkBlockStreamBase_Consumer_ctor

// @f4 0x14176c050
namespace ns_hknpCollisionCacheConsumer_ctor {
// src: PC_PDB_2019 0x14176c050  hknpCollisionCacheConsumer::hknpCollisionCacheConsumer()
struct hknpCollisionCacheConsumer_ctor
{
    hknpCollisionCacheConsumer_ctor();
};

hknpCollisionCacheConsumer_ctor::hknpCollisionCacheConsumer_ctor()
{
}
}   // namespace ns_hknpCollisionCacheConsumer_ctor

// @f4 0x14176c060
namespace ns_hkBlockStream_Consumer_dtor {
// src: PC_PDB_2019 0x14176c060
// Trivial destructor of the 48-byte collision cache consumer; the class name
// is bound to a different address, so this keeps the address name.
void hkBlockStream_Consumer_dtor()
{
}
}   // namespace ns_hkBlockStream_Consumer_dtor

// @f4 0x14176c070
namespace ns_hkBlockStreamBase_Consumer_dtor {
// src: PC_PDB_2019 (hkBlockStreamBase::Consumer), 48 bytes
class hkBlockStreamBase {
public:
    class Consumer {
    public:
        ~Consumer();
    };
};

// Nothing owned by the base consumer.
// src: PC_PDB_2019 0x14176c070
hkBlockStreamBase::Consumer::~Consumer()
{
}
}   // namespace ns_hkBlockStreamBase_Consumer_dtor

// @f4 0x14176c080
namespace ns_hknpCollisionCacheConsumer_dtor {
// src: PC_PDB_2019 (hknpCollisionCacheConsumer), 48 bytes
class hknpCollisionCacheConsumer {
public:
    ~hknpCollisionCacheConsumer();
};

// Nothing owned by the base consumer.
// src: PC_PDB_2019 0x14176c080
hknpCollisionCacheConsumer::~hknpCollisionCacheConsumer()
{
}
}   // namespace ns_hknpCollisionCacheConsumer_dtor

// @f4 0x14176c090
namespace ns_hkBlockStream_Consumer_access {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *hkBlockStream_Consumer_access();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::hkBlockStream_Consumer_access()
{
    return form;
}
}   // namespace ns_hkBlockStream_Consumer_access

// @f4 0x14176c0a0
namespace ns_hkBlockStream_Reader_advanceAndAccessNext_hknpCollisionCache {
class Reader
{
public:
    uint8_t     m_pad000[0x08];  // 0x00
    const char* m_current;       // 0x08
    uint8_t     m_pad010[0x04];  // 0x10
    int         m_counter;       // 0x14
};

const void* hkBlockStreamBase_Reader_advanceToNewBlock(void* pThis);

const void* hkBlockStream_Reader_advanceAndAccessNext(Reader* pThis, const unsigned char* pData)
{
    if (--pThis->m_counter > 0)
    {
        const char* pNew = pThis->m_current + (pData[9] << 4);
        pThis->m_current = pNew;
        return pNew;
    }
    return hkBlockStreamBase_Reader_advanceToNewBlock(pThis);
}
}   // namespace ns_hkBlockStream_Reader_advanceAndAccessNext_hknpCollisionCache

// @f4 0x14176c0c0
namespace ns_hkBlockStream_Consumer_consumeAndAccessNext_int {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkBlockStreamBase { class Consumer; }

void const* hkBlockStream_Consumer_consumeAndAccessNext_int(hkBlockStreamBase::Consumer* consumer, uint32_t index);

namespace hkBlockStreamBase
{
class Consumer
{
public:
    uint8_t unknown000[8];
    void const* block;
    uint8_t unknown010[4];
    int32_t count;

protected:
    void const* freeAndAdvanceToNewBlock();
    friend void const* ns_hkBlockStream_Consumer_consumeAndAccessNext_int::hkBlockStream_Consumer_consumeAndAccessNext_int(Consumer*, uint32_t);
};
}

void const* hkBlockStream_Consumer_consumeAndAccessNext_int(hkBlockStreamBase::Consumer* consumer, uint32_t index)
{
    int32_t remaining = consumer->count - 1;
    void const* next = (void const*)((uintptr_t)consumer->block + (uint64_t)(int64_t)(int32_t)index);
    consumer->count = remaining;
    if (remaining > 0)
    {
        consumer->block = next;
        return next;
    }
    return consumer->freeAndAdvanceToNewBlock();
}
}   // namespace ns_hkBlockStream_Consumer_consumeAndAccessNext_int

// @f4 0x14176c0f0
namespace ns_hkBlockStream_Consumer_consumeAndAccessNext_hknpCollisionCache {
// hknpCollisionCache: layout from the build's debug information.
struct hknpCollisionCache
{
    int m_bodyA;                              // 0x00
    int m_bodyB;                              // 0x04
    unsigned char m_type;                     // 0x08
    unsigned char m_sizeDiv16;                // 0x09
    unsigned short m_scratch;                 // 0x0A
    unsigned short m_linearTim;               // 0x0C
    unsigned short m_qualityFlagsOrTriggerFlags; // 0x0E
};

class hkBlockStreamBase
{
public:
    class Consumer
    {
    public:
        // src: PC_PDB_2019 0x14176c0f0
        hknpCollisionCache const* consumeAndAccessNext(hknpCollisionCache const* data);

    protected:
        void const* freeAndAdvanceToNewBlock();

    private:
        int unk00;                                    // 0x00
        int unk04;                                    // 0x04
        hknpCollisionCache const* m_current;          // 0x08
        int unk10;                                    // 0x10
        int m_count;                                  // 0x14
    };
};

hknpCollisionCache const* hkBlockStreamBase::Consumer::consumeAndAccessNext(hknpCollisionCache const* data)
{
    int remaining = m_count - 1;
    int size = data->m_sizeDiv16 << 4;
    hknpCollisionCache const* next = reinterpret_cast<hknpCollisionCache const*>(reinterpret_cast<char const*>(m_current) + size);
    m_count = remaining;
    if (remaining > 0)
    {
        m_current = next;
        return next;
    }
    return static_cast<hknpCollisionCache const*>(freeAndAdvanceToNewBlock());
}
}   // namespace ns_hkBlockStream_Consumer_consumeAndAccessNext_hknpCollisionCache

// @f4 0x14176c120
namespace ns_hkBlockStreamBase_Consumer_consumeAndAccessNext {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkBlockStreamBase { class Consumer; }

void const* hkBlockStreamBase_Consumer_consumeAndAccessNext(hkBlockStreamBase::Consumer* consumer, uint32_t index);

namespace hkBlockStreamBase
{
class Consumer
{
public:
    uint8_t unknown000[8];
    void const* block;
    uint8_t unknown010[4];
    int32_t count;

protected:
    void const* freeAndAdvanceToNewBlock();
    friend void const* ns_hkBlockStreamBase_Consumer_consumeAndAccessNext::hkBlockStreamBase_Consumer_consumeAndAccessNext(Consumer*, uint32_t);
};
}

void const* hkBlockStreamBase_Consumer_consumeAndAccessNext(hkBlockStreamBase::Consumer* consumer, uint32_t index)
{
    int32_t remaining = consumer->count - 1;
    void const* next = (void const*)((uintptr_t)consumer->block + (uint64_t)(int64_t)(int32_t)index);
    consumer->count = remaining;
    if (remaining > 0)
    {
        consumer->block = next;
        return next;
    }
    return consumer->freeAndAdvanceToNewBlock();
}
}   // namespace ns_hkBlockStreamBase_Consumer_consumeAndAccessNext

// @f4 0x14176c150
namespace ns_hkBlockStream_Consumer_setToRange {
void hkBlockStreamBase_Consumer_setToRange();

void hkBlockStream_Consumer_setToRange(void)
{
    hkBlockStreamBase_Consumer_setToRange();
    return;
}
}   // namespace ns_hkBlockStream_Consumer_setToRange

// @f4 0x14176c160
namespace ns_hkBlockStream_Writer_write16_hknpCollisionCache {
struct hknpCollisionCache
{
    unsigned int m_bodyA;
    unsigned int m_bodyB;
    unsigned char m_type;
    unsigned char m_sizeDiv16;
    unsigned short m_scratch;
    unsigned short m_linearTim;
    unsigned short m_qualityFlagsOrTriggerFlags;
};

struct hkBlockStreamBase
{
    struct Block
    {
        char header[0x20];
        char data[1];
    };

    class Writer
    {
    protected:
        void* allocateAndAccessNewBlock();

    public:
        void* vtbl_unused;
        Block* m_currentBlock;      // 0x08
        int m_currentByteLocation;  // 0x10
        int m_numElementsWritten;   // 0x14
    };
};

template <typename T>
struct hkBlockStream
{
    class Writer : public hkBlockStreamBase::Writer
    {
    public:
        T* write16(const T* data);
    };
};

// src: PC_PDB_2019 0x14176c160
template <>
hknpCollisionCache* hkBlockStream<hknpCollisionCache>::Writer::write16(const hknpCollisionCache* data)
{
    const int numBytes = data->m_sizeDiv16 << 4;
    char* dest;
    if (m_currentByteLocation + numBytes <= 0xfe0)
        dest = m_currentBlock->data + m_currentByteLocation;
    else
        dest = (char*)allocateAndAccessNewBlock();

    {
        const __m128* s = (const __m128*)data;
        __m128* d = (__m128*)dest;
        int numQuads = numBytes >> 4;
        do
        {
            *d++ = *s++;
        } while (--numQuads > 0);
    }

    m_currentByteLocation += numBytes;
    m_numElementsWritten++;
    return (hknpCollisionCache*)dest;
}
}   // namespace ns_hkBlockStream_Writer_write16_hknpCollisionCache

// @f4 0x14176c1e0
namespace ns_hkBlockStream_Writer_write16_hknpCollisionCache_int {
struct hknpCollisionCache
{
    char m_data[0x10];
};

class Writer
{
public:
    hknpCollisionCache* write16(const hknpCollisionCache* src, int size);

    char m_pad8[8];
    char* m_buffer;
    int m_offset;
    int m_blocks;
};

extern "C" void* hkBlockStreamBase_Writer_allocateAndAccessNewBlock(Writer* writer);

// src: PC_PDB_2019 0x14176c1e0
hknpCollisionCache* Writer::write16(const hknpCollisionCache* src, int size)
{
    int offset = m_offset;
    char* dest;
    if (offset + size <= 0xfe0)
        dest = m_buffer + 0x20 + offset;
    else
        dest = (char*)hkBlockStreamBase_Writer_allocateAndAccessNewBlock(this);

    int count = size >> 4;
    const __m128* s = (const __m128*)src;
    __m128* d = (__m128*)dest;
    int i = count;
    do
    {
        *d++ = *s++;
    } while (--i > 0);

    m_offset += size;
    ++m_blocks;
    return (hknpCollisionCache*)dest;
}
}   // namespace ns_hkBlockStream_Writer_write16_hknpCollisionCache_int
