// Functions of Havok/common/visualize/hkVersionReporter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <stdint.h>
#include <new>
#include "hkPlanarPrelude.h"

// @f4 0x141a78640
namespace ns_hkVersionReporter_receiveVersionInformation_hkStreamReader_int_int_hkStringPtr_hkStringPtr {
extern void hkIArchive_dtor(uint64_t);
extern void hkVersionReporter_receiveVersionInformation_hkDisplaySerializeIStream_int_int_hkStringPtr_hkStringPtr(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
extern void hkDisplaySerializeIStream_ctor(uint64_t);

uint64_t hkVersionReporter_receiveVersionInformation_hkStreamReader_int_int_hkStringPtr_hkStringPtr(uint64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4, uint64_t argument5,uint64_t argument6)
{
  uint8_t buffer28 [32];

  hkDisplaySerializeIStream_ctor((uint64_t)(buffer28));
  hkVersionReporter_receiveVersionInformation_hkDisplaySerializeIStream_int_int_hkStringPtr_hkStringPtr((uint64_t)(argument1), (uint64_t)(buffer28), (uint64_t)(argument3), (uint64_t)(argument4), (uint64_t)(argument5), (uint64_t)(argument6));
  hkIArchive_dtor((uint64_t)(buffer28));
  return argument1;
}
}   // namespace ns_hkVersionReporter_receiveVersionInformation_hkStreamReader_int_int_hkStringPtr_hkStringPtr

// @f4 0x141a786c0
namespace ns_hkVersionReporter_receiveVersionInformation_hkDisplaySerializeIStream_int_int_hkStringPtr_hkStringPtr {
// src: PC_PDB_2019 0x141a786c0
// hkVersionReporter::receiveVersionInformation

struct hkResult {
    int m_enum;
    int m_pad;
};

class hkStringPtr {
public:
    const char* m_stringAndFlag;
    hkStringPtr& operator=(const char* s);
};

// Stand-in for the global allocator: the fifth virtual slot releases a block.
class hkMemoryAllocator {
public:
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void deallocate(void* block, int capacity) = 0;
};

extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];

extern "C" void hkArrayUtil_reserve(void* result, hkMemoryAllocator& alloc, void* array, int numElements, int elementSize);

class hkIArchive {
public:
    void readArrayGeneric(void* buffer, int elementSize, int count);
    int readRaw(void* buffer, int length);
};

struct hkDisplaySerializeIStream : hkIArchive {};

// Character array with an inline buffer; the high bit of m_capacity marks it.
struct HkCharArray {
    char* m_data;
    int m_size;
    int m_capacity;
    char m_inline[0x1000];
};

inline void initArray(HkCharArray& array) {
    array.m_data = array.m_inline;
    array.m_size = 0;
    array.m_capacity = 0x80001000;
}

inline void releaseArray(HkCharArray& array) {
    array.m_size = 0;
    if (array.m_capacity >= 0) {
        reinterpret_cast<hkMemoryAllocator&>(hkContainerHeapAllocator_s_alloc).deallocate(array.m_data, array.m_capacity & 0x3fffffff);
    }
}

extern "C" intptr_t hkVersionReporter_receiveVersionInformation_hkDisplaySerializeIStream_int_int_hkStringPtr_hkStringPtr(
    void* result,
    hkDisplaySerializeIStream& chunkStream,
    int& protocolVersion,
    int& protocolMinimumCompatible,
    hkStringPtr& platformString,
    hkStringPtr& compilerString)
{
    char pad[16] = {};
    HkCharArray buffer;
    int scratch;

    chunkStream.readArrayGeneric(&scratch, 4, 1);
    protocolVersion = scratch;

    chunkStream.readArrayGeneric(&scratch, 4, 1);
    protocolMinimumCompatible = scratch;

    chunkStream.readArrayGeneric(&scratch, 2, 1);
    const int length = static_cast<unsigned short>(scratch);
    const int used = length + 1;

    initArray(buffer);
    if (used > 0x1000) {
        const int reserveCount = used < 0x2000 ? 0x2000 : used;
        hkArrayUtil_reserve(&scratch, reinterpret_cast<hkMemoryAllocator&>(hkContainerHeapAllocator_s_alloc), &buffer, reserveCount, 1);
    }

    buffer.m_size = used;
    chunkStream.readRaw(buffer.m_data, length);
    buffer.m_data[length] = '\0';
    platformString = buffer.m_data;

    if (protocolVersion >= 0x1b59) {
        chunkStream.readArrayGeneric(&scratch, 2, 1);
        const int compilerLength = static_cast<unsigned short>(scratch);
        const int compilerUsed = compilerLength + 1;
        const int capacity = buffer.m_capacity & 0x3fffffff;
        if (capacity < compilerUsed) {
            const int doubled = capacity + capacity;
            const int reserveCount = compilerUsed < doubled ? doubled : compilerUsed;
            hkArrayUtil_reserve(&scratch, reinterpret_cast<hkMemoryAllocator&>(hkContainerHeapAllocator_s_alloc), &buffer, reserveCount, 1);
        }
        buffer.m_size = compilerUsed;
        chunkStream.readRaw(buffer.m_data, compilerLength);
        buffer.m_data[compilerLength] = '\0';
        compilerString = buffer.m_data;
    } else {
        compilerString = "UNAVAILABLE";
    }

    *reinterpret_cast<int*>(result) = 0;
    releaseArray(buffer);
    return reinterpret_cast<intptr_t>(result);
}
}   // namespace ns_hkVersionReporter_receiveVersionInformation_hkDisplaySerializeIStream_int_int_hkStringPtr_hkStringPtr

// @f4 0x141a788f0
namespace ns_hkInplaceArray_char_4096_hkContainerHeapAllocator_dtor {
// addr: 0x1416dd8e0
// src: reasoned from disassembly

class Allocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

struct ByteBuffer {
    void* data;
    uint32_t field08;
    int32_t count;
};

void hkInplaceArray_char_4096_hkContainerHeapAllocator_dtor(ByteBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkInplaceArray_char_4096_hkContainerHeapAllocator_dtor
