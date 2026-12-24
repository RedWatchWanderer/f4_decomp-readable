// Functions of Havok/common/serialize/tagfile/xml/hkXmlTagfileReader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1417ecdb0
namespace ns_hkXmlTagfileReader_load {
void Reader_ctor_hkXmlTagfileReader(__int64, __int64, __int64);
void Reader_dtor_hkXmlTagfileReader(__int64);
void Reader_parseRoot(__int64, __int64, __int64);

struct RefObject {
    virtual void s0(int);
    uint16_t sizeAndFlags;
    uint16_t other;
    volatile int32_t refs;
};

__int64 hkXmlTagfileReader_load(__int64 a0, __int64 a1, __int64 a2, __int64 a3)
{
    struct { __int64 q[2]; } lframe;
    __int64 v1002;
    __int64 v1003;
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1020;
    __int64 v1021;
    __int64 v1022;
    __int64 v1036;
    unsigned int v1037;
    __int64 v1039;
    unsigned int v1040;
    __int64 v1054;
    __int64 v1068;
    __int64 v_l328[39];

    v1002 = a2;
    v1003 = a1;
    v1004 = (__int64)v_l328;
    v1005 = v1002;
    v1006 = a3;
    Reader_ctor_hkXmlTagfileReader(v1004, v1005, v1006);
    v1020 = (__int64)(&lframe);
    v1021 = (__int64)((char*)&lframe + 8);
    v1022 = (__int64)v_l328;
    *(__int64*)((char*)&lframe) = 0;
    Reader_parseRoot(v1022, v1021, v1020);
    v1036 = *(__int64*)((char*)&lframe);
    if (*(int*)((char*)&lframe + 8) != 0) {
        *(__int64*)(v1003) = 0;
        if (v1036 == 0) goto L;
        v1037 = 65535;
        *(unsigned short*)(v1036 + 8) += (unsigned short)v1037;
        if (--(*(int*)(v1036 + 12)) != 0) goto L;
    } else {
        *(__int64*)(v1003) = v1036;
        if (v1036 == 0) goto L;
        int c = ((RefObject*)v1036)->refs;
        ((RefObject*)v1036)->refs = c;
        if (c != 0) goto L;
    }
    v1039 = *(__int64*)(v1036);
    v1040 = 1;
    ((RefObject*)(v1036))->s0((int)v1040);
L:
    v1054 = (__int64)v_l328;
    Reader_dtor_hkXmlTagfileReader(v1054);
    v1068 = v1003;
    return v1068;
}
}   // namespace ns_hkXmlTagfileReader_load

// @f4 0x1417ece50
namespace ns_hkXmlTagfileReader_readHeader {
extern void Reader_ctor_hkXmlTagfileReader(uint64_t, uint64_t, uint64_t);
extern void Reader_dtor_hkXmlTagfileReader(uint64_t);
extern void Reader_readHeader_hkXmlTagfile_Header(uint64_t, uint64_t, uint64_t);

uint64_t hkXmlTagfileReader_readHeader(uint64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4)
{
  uint8_t buffer148 [320];

  Reader_ctor_hkXmlTagfileReader((uint64_t)(buffer148), (uint64_t)(argument3), (uint64_t)(0));
  Reader_readHeader_hkXmlTagfile_Header((uint64_t)(buffer148), (uint64_t)(argument2), (uint64_t)(argument4));
  Reader_dtor_hkXmlTagfileReader((uint64_t)(buffer148));
  return argument2;
}
}   // namespace ns_hkXmlTagfileReader_readHeader

// @f4 0x1417eceb0
namespace ns_Reader_ctor_hkXmlTagfileReader {
class hkStreamReader;
class hkDataWorld;

extern const unsigned char string_2[];
extern const char string_1497[];
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* allocator, void* array, int elementSize);
int hkString_strLen(const char* text);
struct hkStringMapOperations
{
};
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(void* map, hkStringMapOperations operations);

struct hkSubString
{
    const char* m_start;
    const char* m_end;
};
const char* Reader_getString(void* reader, const hkSubString* text);
void hkXmlStreamParser_ctor(void* parser, hkStreamReader* reader);

class hkXmlStreamParser
{
public:
    explicit hkXmlStreamParser(hkStreamReader* reader)
    {
        hkXmlStreamParser_ctor(this, reader);
    }

private:
    char m_parserStorage[0xb8];
};

struct ReaderArray
{
    const void** m_data;
    int m_size;
    int m_capacityAndFlags;

    ReaderArray() : m_data(nullptr), m_size(0), m_capacityAndFlags(0x80000000) {}

    void pushBack(const void* value)
    {
        if (m_size == (m_capacityAndFlags & 0x3fffffff)) {
            hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, this, 8);
        }
        m_data[m_size++] = value;
    }
};

struct ReaderStringMap
{
    void* m_elem;
    int m_numElems;
    int m_hashMod;
    hkStringMapOperations m_ops;

    ReaderStringMap()
    {
        hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(this, hkStringMapOperations());
    }
};

namespace
{
    class Reader
    {
    public:
        Reader(hkStreamReader* sr, hkDataWorld* cont);

    private:
        hkXmlStreamParser m_parser;
        hkDataWorld* m_dataWorld;
        ReaderArray m_scopeStack;
        ReaderArray m_parseStack;
        int m_depth;
        ReaderStringMap m_nameMap;
        ReaderArray m_values;
        ReaderStringMap m_dataMap;
        ReaderArray m_stringStack;
        const char* m_currentString;
    };

    // src: PC_PDB_2019 0x1417eceb0
    Reader::Reader(hkStreamReader* sr, hkDataWorld* cont)
        : m_parser(sr),
          m_dataWorld(cont),
          m_scopeStack(),
          m_parseStack(),
          m_depth(0),
          m_nameMap(),
          m_values(),
          m_dataMap(),
          m_stringStack()
    {
        m_scopeStack.pushBack(nullptr);
        m_parseStack.pushBack(string_2);
        m_parseStack.pushBack(nullptr);
        m_depth = 2;

        hkSubString text;
        const char* start = string_1497;
        text.m_start = start;
        text.m_end = start + hkString_strLen(start);
        m_currentString = Reader_getString(this, &text);
    }
}
}   // namespace ns_Reader_ctor_hkXmlTagfileReader
