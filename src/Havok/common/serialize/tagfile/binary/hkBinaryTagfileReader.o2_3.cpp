// Functions of Havok/common/serialize/tagfile/binary/hkBinaryTagfileReader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <stdint.h>
#include <new>
#include <windows.h>

// @f4 0x1417e2b20
namespace ns_hkBinaryTagfileReader_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

extern unsigned char hkBinaryTagfileReader_vftable[];

Object* hkBinaryTagfileReader_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = hkBinaryTagfileReader_vftable;
    return apArg1;
}
}   // namespace ns_hkBinaryTagfileReader_ctor

// @f4 0x1417e2b40
namespace ns_hkBinaryTagfileReader_load {
struct WorkItem
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
};

void Reader_ctor_hkBinaryTagfileReader(WorkItem* item, void* a, void* b);
void Reader_readObjectTree(WorkItem* item, void* value);
void Reader_dtor_hkBinaryTagfileReader(WorkItem* item);

void* hkBinaryTagfileReader_load(void* unused, void* value, void* a, void* b)
{
    WorkItem item;
    Reader_ctor_hkBinaryTagfileReader(&item, a, b);
    Reader_readObjectTree(&item, value);
    Reader_dtor_hkBinaryTagfileReader(&item);
    return value;
}
}   // namespace ns_hkBinaryTagfileReader_load

// @f4 0x1417e2b90
namespace ns_hkBinaryTagfileReader_readHeader {
extern void Reader_ctor_hkBinaryTagfileReader(uint64_t, uint64_t, uint64_t);
extern void Reader_dtor_hkBinaryTagfileReader(uint64_t);
extern void Reader_readHeader_hkBinaryTagfile_Header(uint64_t, uint64_t, uint64_t);

uint64_t hkBinaryTagfileReader_readHeader(uint64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4)
{
  uint8_t buffer88 [128];

  Reader_ctor_hkBinaryTagfileReader((uint64_t)(buffer88), (uint64_t)(argument3), (uint64_t)(0));
  Reader_readHeader_hkBinaryTagfile_Header((uint64_t)(buffer88), (uint64_t)(argument2), (uint64_t)(argument4));
  Reader_dtor_hkBinaryTagfileReader((uint64_t)(buffer88));
  return argument2;
}
}   // namespace ns_hkBinaryTagfileReader_readHeader

// @f4 0x1417e2d20
namespace ns_hkAllocateStack_hkDataObject_MemberHandle {
// src: PC_PDB_2019 0x14159bb20 (twin 0x1417e2d20)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct StackAlloc {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
};

extern "C" void* hkLifoAllocator_allocateFromNewSlab(StackAlloc* self, int size);

void* hkAllocateStack_hkDataObject_MemberHandle(int n, const char*) {
    StackAlloc* s = reinterpret_cast<StackAlloc*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int sz = (n * 8 + 0x7f) & ~0x7f;
    char* p = s->cur;
    char* next = p + sz;
    if (sz <= s->maxSize && next <= s->end) {
        s->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(s, sz);
}
}   // namespace ns_hkAllocateStack_hkDataObject_MemberHandle

// @f4 0x1417e2d70
namespace ns_hkAllocateStack_hkDataClass_MemberInfo {
// Havok's per-thread LIFO (stack) allocator, the first member of the memory router.  src: reasoned
struct hkLifoAllocator {
    void* vtable;      // src: reasoned
    void* m_impl;      // src: reasoned
    int m_slabSize;    // src: reasoned
    char* m_cur;       // src: reasoned
    char* m_end;       // src: reasoned

    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);  // slowBlockAlloc  src: reasoned

    void* fastBlockAlloc(int numBytesIn) {
        int numBytes = (numBytesIn + 127) & ~127;
        void* result = m_cur;
        char* nextPtr = m_cur + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }
};

extern DWORD hkMemoryRouter_s_memoryRouter;  // TLS slot of the memory router  src: reasoned

void* hkAllocateStack_hkDataClass_MemberInfo(int count)
{
    hkLifoAllocator* stack = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    return stack->fastBlockAlloc(count * 32);
}
}   // namespace ns_hkAllocateStack_hkDataClass_MemberInfo

// @f4 0x1417e2dc0
namespace ns_hkDeallocateStack_hkDataObject_MemberHandle {
// src: PC_PDB_2019 0x14159bc10 (twin 0x1417e2dc0)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct StackAlloc {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
    void* base;
};

extern "C" void hkLifoAllocator_slowBlockFree(StackAlloc* self, void* ptr, int size);

void hkDeallocateStack_hkDataObject_MemberHandle(void* ptr, int n) {
    int sz = (n * 8 + 0x7f) & ~0x7f;
    StackAlloc* s = reinterpret_cast<StackAlloc*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->maxSize && (static_cast<char*>(ptr) + aligned) == s->cur && s->base != ptr) {
        s->cur = static_cast<char*>(ptr);
        return;
    }
    hkLifoAllocator_slowBlockFree(s, ptr, aligned);
}
}   // namespace ns_hkDeallocateStack_hkDataObject_MemberHandle

// @f4 0x1417e2e30
namespace ns_hkDeallocateStack_hkDataClass_MemberInfo {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;  // hkMemoryRouter::s_memoryRouter (the TLS slot)

void hkLifoAllocator_slowBlockFree(void* allocator, void* p, int numBytes);  // hkLifoAllocator::slowBlockFree

struct hkLifoAllocator {
    void* vtable;              // 00
    void* m_impl;              // 08
    int m_slabSize;            // 10
    char unk14[4];
    void* m_cur;               // 18
    void* m_end;               // 20
    void* m_firstNonLifoEnd;   // 28

    void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (char*)p + numBytes == m_cur && m_firstNonLifoEnd != p) {
            m_cur = p;
        } else {
            hkLifoAllocator_slowBlockFree(this, p, numBytes);
        }
    }
};

struct Element {
    char bytes[0x20];
};

// src: PC_PDB_2019 0x1417e2e30 (hkDeallocateStack<hkDataClass_MemberInfo>)
// Frees a stack (LIFO) allocation of n elements: pops it when it is the top block, otherwise the slow path.
void hkDeallocateStack_hkDataClass_MemberInfo(Element* ptr, int n)
{
    int numBytes = (n * (int)sizeof(Element) + 127) & ~127;
    ((hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter))->fastBlockFree(ptr, numBytes);
}
}   // namespace ns_hkDeallocateStack_hkDataClass_MemberInfo

// @f4 0x1417e2ea0
namespace ns_Reader_readInt_int {
class hkStreamReader;

class hkIArchive
{
public:
    virtual ~hkIArchive();

    // src: PC_PDB_2019 0x1419413e0
    void readArrayGeneric(void* buf, int elemSize, int numElems);

    unsigned char read8u()
    {
        unsigned char value;
        readArrayGeneric(&value, 1, 1);
        return value;
    }

    uint32_t memSizeAndFlags;
    hkStreamReader* streamReader;
    bool byteSwap;
};

// src: reasoned name
class BinaryTagfileReader
{
public:
    int Reader_readInt_int();

    void* unk00;
    hkIArchive stream;
};

// Reads a variable-length signed integer: bit 0 of the first byte is the sign,
// the top bit of each byte says another byte follows.
int BinaryTagfileReader::Reader_readInt_int()
{
    unsigned char b = stream.read8u();
    int negative = b & 1;
    int value = (unsigned int)(b & ~0x80) >> 1;
    int shift = 6;
    while (b & 0x80)
    {
        b = stream.read8u();
        value |= (b & ~0x80) << shift;
        shift += 7;
    }
    if (negative)
    {
        value = -value;
    }
    return value;
}
}   // namespace ns_Reader_readInt_int

// @f4 0x1417e2f40
namespace ns_Reader_readInt_hkBinaryTagfile_TagType {
// src: PC_PDB_2019 0x1419413e0
class hkIArchive
{
public:
    void readArrayGeneric(void* buf, int elemSize, int numElems);

    uint64_t unk00;  // src: reasoned name
};

// Reader that owns an archive and decodes zig-zag style variable-length integers.
// src: reasoned name
struct UnkVarIntReader
{
    uint64_t   unk00;    // src: reasoned name
    hkIArchive archive;  // src: reasoned name

    int ReadVarInt();
};

// Reads a signed variable-length integer: bit 0 of the first byte is the sign, bit 7 of each
// byte says another byte follows, and the remaining bits hold the magnitude (6 bits, then 7 per byte).
// src: reasoned name
int UnkVarIntReader::ReadVarInt()
{
    uint8_t byte;
    archive.readArrayGeneric(&byte, 1, 1);
    uint32_t value = (byte & ~0x80u) >> 1;
    int negative = byte & 1;
    int shift = 6;
    while (byte & 0x80)
    {
        archive.readArrayGeneric(&byte, 1, 1);
        value |= (byte & ~0x80u) << shift;
        shift += 7;
    }
    return negative ? -(int)value : (int)value;
}
}   // namespace ns_Reader_readInt_hkBinaryTagfile_TagType

// @f4 0x1417e2fe0
namespace ns_Reader_readInt_hkLegacyType_Type {
// `anonymous namespace'::Reader::readInt<hkLegacyType::Type>
// src: PC_PDB_2019 0x1417e2fe0
namespace hkLegacyType { enum Type { TYPE_VOID = 0 }; }

class hkIArchive
{
public:
    void readArrayGeneric(void* buf, int elemSize, int arraySize);
};

struct Reader_1417e2fe0
{
    void* m_pad;
    hkIArchive m_archive; // +0x08

    template <class T> T Reader_readInt_hkLegacyType_Type();
};

template <class T> T Reader_1417e2fe0::Reader_readInt_hkLegacyType_Type()
{
    unsigned char b;
    m_archive.readArrayGeneric(&b, 1, 1);
    int neg = b & 1;
    unsigned int value = (b >> 1) & ~0x40u;
    int shift = 6;
    while (b & 0x80)
    {
        m_archive.readArrayGeneric(&b, 1, 1);
        value |= (b & ~0x80) << shift;
        shift += 7;
    }
    return (T)(neg ? 0 - value : value);
}

template hkLegacyType::Type Reader_1417e2fe0::Reader_readInt_hkLegacyType_Type<hkLegacyType::Type>();
}   // namespace ns_Reader_readInt_hkLegacyType_Type
