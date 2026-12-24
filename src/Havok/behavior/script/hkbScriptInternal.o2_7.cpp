// Functions of Havok/behavior/script/hkbScriptInternal in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <string.h>

// @f4 0x141a1d050
namespace ns_hkbInternal_hks_HashTable_growArray {
extern void hkbInternal_hks_MemoryManager_release(uint64_t, uint64_t, uint64_t, uint64_t);
extern uint64_t hkbInternal_hks_getMemoryNoHeader(uint64_t, uint64_t, uint64_t);

void hkbInternal_hks_HashTable_growArray(int64_t argument1,int64_t argument2,uint32_t argument3)
{
  uint32_t value1;
  uint64_t value2;
  uint64_t value3;
  int64_t value4;

  value1 = *(uint32_t *)(argument1 + 0x30);
  value2 = *(uint64_t *)(argument1 + 0x28);
  value3 = hkbInternal_hks_getMemoryNoHeader((uint64_t)(argument2), (uint64_t)((uint64_t)argument3 << 4), (uint64_t)(2));
  *(uint64_t *)(argument1 + 0x28) = value3;
  *(uint32_t *)(argument1 + 0x30) = argument3;
  memset((void *)(value3), (int)(0), (size_t)((uint64_t)argument3 << 4));
  value4 = (uint64_t)value1 << 4;
  memcpy((void *)(*(uint64_t *)(argument1 + 0x28)), (const void *)(value2), (size_t)(value4));
  if (value1 != 0) {
    hkbInternal_hks_MemoryManager_release((uint64_t)(*(uint64_t *)(argument2 + 0x10)), (uint64_t)(value2), (uint64_t)(value4), (uint64_t)(2));
  }
  return;
}
}   // namespace ns_hkbInternal_hks_HashTable_growArray

// @f4 0x141a1d100
namespace ns_hkbInternal_hks_HashTable_getNextArray {
namespace hkbInternal {

union HksValue {
    void* ptr;
    float number;
    uint64_t raw;
};

struct HksObject {
    unsigned int t;
    HksValue v;
};

namespace hks {

struct Metatable;
struct Node;

struct HashTable {
    uint8_t pad00[16];
    Metatable* m_meta;
    unsigned int m_version;
    unsigned int m_mask;
    Node* m_hashPart;
    HksObject* m_arrayPart;
    unsigned int m_arraySize;
    uint8_t pad34[4];
    Node* m_freeNode;
    Node* m_lastNode;

    HksObject hkbInternal_hks_HashTable_searchTableForNext(Node* node, HksObject* key) const;
    HksObject hkbInternal_hks_HashTable_getNextArray(HksObject* key) const;
};

}
}

// src: PC_PDB_2019 0x141a1d100
hkbInternal::HksObject hkbInternal::hks::HashTable::hkbInternal_hks_HashTable_getNextArray(hkbInternal::HksObject* key) const
{
    unsigned int index;
    if ((key->t & 0xF) == 0)
        index = 0;
    else
        index = (unsigned int)(int)key->v.number;

    unsigned int size = m_arraySize;
    unsigned __int64 wideIndex = index;
    if (wideIndex == index && index < size)
    {
        const HksObject* p = m_arrayPart + wideIndex;
        do
        {
            __m128 entry = _mm_loadu_ps((const float*)p);
            if ((_mm_cvtsi128_si32(_mm_castps_si128(entry)) & 0xf) != 0)
                break;
            ++index;
            ++p;
        } while (index < size);
    }

    if (index == size)
        return hkbInternal_hks_HashTable_searchTableForNext(m_lastNode, key);

    key->t = 3;
    key->v.number = (float)(int64_t)(index + 1);
    return m_arrayPart[index];
}
}   // namespace ns_hkbInternal_hks_HashTable_getNextArray

// @f4 0x141a1d1b0
namespace ns_hkbInternal_hks_HashTable_getNextHash {
extern uint64_t hkbInternal_hks_NilValue;
extern uint64_t hkbInternal_hks_NilValue_v_cClosure;

struct Node {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Container {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t count;
    Node* nodes;
};

struct Result {
    uint64_t value0;
    uint64_t value1;
};

Node* hkbInternal_hks_HashTable_findKeyPosition(Container* container, void* key);
void hkbInternal_hks_HashTable_searchTableForNext(Container* container, Result* result, void* item, void* key);

Result* hkbInternal_hks_HashTable_getNextHash(Container* container, Result* result, void* key)
{
    Node* found = hkbInternal_hks_HashTable_findKeyPosition(container, key);
    if (found)
    {
        uint32_t count = container->count;
        Node* nodes = container->nodes;
        int64_t index = found - nodes;
        uint32_t nextCount = count + 1;
        int64_t total = index + nextCount;
        void** slot = (void**)((char*)nodes - total * 8);
        void* item = slot[-1];
        hkbInternal_hks_HashTable_searchTableForNext(container, result, item, key);
    }
    else
    {
        result->value0 = hkbInternal_hks_NilValue;
        result->value1 = hkbInternal_hks_NilValue_v_cClosure;
    }
    return result;
}
}   // namespace ns_hkbInternal_hks_HashTable_getNextHash

// @f4 0x141a1d250
namespace ns_hkbInternal_hks_HashTable_searchTableForNext {
// src: PC_PDB_2019 0x141a1d250
// Real name: hkbInternal::hks::HashTable::searchTableForNext

namespace hkbInternal {
    struct HksObject {
        union {
            struct {
                int m_type;
                int m_subtype;
                float m_number;
            };
            uint64_t m_raw[2];
        };
    };

    namespace hks {
        struct ChunkHeader { char pad0[16]; };
        class Metatable;

        class HashTable : public ChunkHeader {
        public:
            Metatable* m_meta;
            unsigned int m_version;
            unsigned int m_mask;
            class Node;
            Node* m_hashPart;
            HksObject* m_arrayPart;
            unsigned int m_arraySize;
            Node* m_freeNode;
            Node* m_lastNode;

            class Node {
            public:
                HksObject m_key;
                HksObject m_value;
            };

        protected:
            HksObject searchTableForNext(Node* startNode, HksObject* key) const;
        };
    }
}

extern "C" hkbInternal::HksObject hkbInternal_hks_NilValue;

namespace hkbInternal {
    namespace hks {

        HksObject HashTable::searchTableForNext(Node* startNode, HksObject* key) const
        {
            Node* hashPart = m_hashPart;
            if (!hashPart || !startNode) goto nil;
            Node* node = startNode;
            while (node) {
                __m128i vx; memcpy(&vx, &node->m_value, 16);
                unsigned int ty = (unsigned int)_mm_cvtsi128_si32(vx);
                if ((ty & 0xf) != 0) {
                    _mm_storeu_ps((float*)key, _mm_loadu_ps((float const*)&node->m_key));
                    return node->m_value;
                }
                ptrdiff_t index = node - hashPart;
                unsigned int maskPlusOne = m_mask + 1;
                node = *(Node**)((char*)hashPart - (index + maskPlusOne) * sizeof(Node*) - sizeof(Node*));
            }
        nil:
            return hkbInternal_hks_NilValue;
        }
    }
}
}   // namespace ns_hkbInternal_hks_HashTable_searchTableForNext

// @f4 0x141a1d2d0
namespace ns_hkbInternal_hks_HashTable_hashPartAllocationToNodes {
struct Header {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t count;
};

void* hkbInternal_hks_HashTable_hashPartAllocationToNodes(const Header* header, char* base)
{
    uint32_t index = header->count + 1;
    return base + (uint64_t)(index * 3) * 8;
}
}   // namespace ns_hkbInternal_hks_HashTable_hashPartAllocationToNodes

// @f4 0x141a1d2f0
namespace ns_hkbInternal_hks_HashTable_hashNodesToAllocation {
// src: PC_PDB_2019 0x141a1d2f0

namespace hkbInternal
{
namespace hks
{

// One entry of the hash part: 24 bytes of key and value that the count steps
// over when the table is converted to its allocation block.
class Node
{
public:
    unsigned char m_keyValue[24];
};

class HashTable
{
public:
    static void* hashNodesToAllocation(Node* nodes, unsigned int nodesSize);
};

void* HashTable::hashNodesToAllocation(Node* nodes, unsigned int nodesSize)
{
    return (uintptr_t*)nodes - nodesSize * 3;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_HashTable_hashNodesToAllocation

// @f4 0x141a1d3c0
namespace ns_hkbInternal_hks_HashTable_insertValueIntoArrayPart {
// src: PC_PDB_2019 0x141a1d3c0
namespace hkbInternal {
struct lua_State;
struct HksObject { unsigned int t; unsigned long long v; };
namespace hks {
class ChunkHeader { public: char pad[0x10]; };
class GenericChunkHeader { public: char pad[0x10]; };
struct GarbageCollector {
  char pad[0x60]; int m_state;
  void writeBarrier(const GenericChunkHeader* h, const HksObject* v);
};
struct HksGlobal { char pad[0x58]; GarbageCollector m_gc; };
}
struct lua_State : public hks::ChunkHeader { hks::HksGlobal* m_global; };
namespace hks {
class HashTable : public ChunkHeader { public:
  char pad2[0x18]; HksObject* m_arrayPart;
  void setArraySize(lua_State* s, unsigned int n);
  void insertValueIntoArrayPart(lua_State* s, int luaArrayIndex, const HksObject* value);
};
void HashTable::insertValueIntoArrayPart(lua_State* s, int luaArrayIndex, const HksObject* value)
{
  unsigned int n = luaArrayIndex;
  setArraySize(s, n);
  HksObject* slot = &m_arrayPart[n - 1];
  *slot = *value;
  GarbageCollector* gc = &s->m_global->m_gc;
  if (gc->m_state == 1)
    gc->writeBarrier((const GenericChunkHeader*)this, value);
}
}
}
}   // namespace ns_hkbInternal_hks_HashTable_insertValueIntoArrayPart

// @f4 0x141a1d440
namespace ns_hkbInternal_hks_HashTable_getValueFromArrayPart {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal {
namespace hks {

struct HksObject
{
    uint32_t unknown000;
    uint8_t unknown004[4];
    uint64_t unknown008;
};

struct HashTable
{
    uint8_t unknown000[0x28];
    HksObject* array;
    uint32_t count;
    HksObject getValueFromArrayPart(int index);
};

}
}

hkbInternal::hks::HksObject hkbInternal::hks::HashTable::getValueFromArrayPart(int index)
{
    uint32_t slot = (uint32_t)--index;
    if (slot < count)
    {
        return array[slot];
    }
    else
    {
        HksObject empty;
        empty.unknown000 = 0;
        return empty;
    }
}
}   // namespace ns_hkbInternal_hks_HashTable_getValueFromArrayPart

// @f4 0x141a1d4a0
namespace ns_hkbInternal_hks_BytecodeWriter_ctor {
namespace hkbInternal
{
namespace hks
{
struct lua_State;
struct HashTable;
struct HksGlobal_a1d4a0
{
    char pad[0x5a0];
    int swapMode;
};
struct LuaStateData
{
    char pad[0x10];
    HksGlobal_a1d4a0* m_global;
};
}

enum HksBytecodeStrippingLevel
{
    HKS_BYTECODE_STRIPPING_NONE = 0
};

namespace hks
{
extern "C" HashTable* hkbInternal_hks_HashTable_Create(lua_State* state, unsigned int a, unsigned int b);

class BytecodeWriter
{
 public:
    BytecodeWriter(lua_State* state, int (*writer)(lua_State*, void const*, unsigned __int64, void*), void* writerData, HksBytecodeStrippingLevel strippingLevel, BytecodeWriter* gcPrevious);

 private:
    lua_State* m_state;
    int (*m_writer)(lua_State*, void const*, unsigned __int64, void*);
    void* m_writerData;
    int m_stripLevel;
    int m_swapEndian;
    int m_status;
    char pad28[4];
    HashTable* m_prototypesTable;
    int m_seenPrototypes;
    char pad34[4];
    BytecodeWriter* m_gcPrev;
    unsigned __int64 m_offset;
};

// src: PC_PDB_2019 0x141a1d4a0
BytecodeWriter::BytecodeWriter(lua_State* state, int (*writer)(lua_State*, void const*, unsigned __int64, void*), void* writerData, HksBytecodeStrippingLevel strippingLevel, BytecodeWriter* gcPrevious)
{
    m_state = state;
    m_writer = writer;
    m_stripLevel = strippingLevel;
    m_writerData = writerData;
    m_swapEndian = 0;
    m_status = 0;
    m_seenPrototypes = 0;
    m_gcPrev = gcPrevious;
    m_offset = 0;
    m_prototypesTable = hkbInternal_hks_HashTable_Create(state, 0, 0);
    if (reinterpret_cast<LuaStateData*>(m_state)->m_global->swapMode == 1)
        m_swapEndian = 1;
}
}
}
}   // namespace ns_hkbInternal_hks_BytecodeWriter_ctor

// @f4 0x141a1d510
namespace ns_hkbInternal_hks_BytecodeWriter_dumpFunction {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    int m20; // +0x20
    uint8_t pad24[0x4];
    void* m28; // +0x28
    int m30; // +0x30
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned short m10; // +0x10
};

void hkbInternal_hks_StructProto_dumpPrototypes(void*, void*, void*, int);
void hkbInternal_hksi_luaL_error(void*, const char*);
void hkbInternal_hks_BytecodeWriter_dumpHeader(void*, void*);
void hkbInternal_hks_BytecodeWriter_dumpMethod(void*, void*, int);

int hkbInternal_hks_BytecodeWriter_dumpFunction(Object* apArg1, Object2* apArg2)
{
    hkbInternal_hks_BytecodeWriter_dumpHeader(apArg1, apArg2);
    hkbInternal_hks_BytecodeWriter_dumpMethod(apArg1, apArg2, 0);
    if (apArg1->m30 != 0)
    {
        if (apArg2->m10 > 0)
        {
            hkbInternal_hksi_luaL_error(apArg1->m0, "Attempt to dump a function that uses structures, and references upvalues outside its scope is not supported.");
        }
    }
    hkbInternal_hks_StructProto_dumpPrototypes(apArg1->m0, apArg1->m28, apArg1, apArg1->m30);
    return apArg1->m20;
}
}   // namespace ns_hkbInternal_hks_BytecodeWriter_dumpFunction

// @f4 0x141a1d580
namespace ns_hkbInternal_hks_BytecodeWriter_getGcTable {
// An object whose 8-byte field at offset 0x28 is read and returned.
struct Word28Holder
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
    uint64_t unk10; // 010
    uint64_t unk18; // 018
    uint64_t unk20; // 020
    uint64_t unk28; // 028
};

uint64_t hkbInternal_hks_BytecodeWriter_getGcTable(Word28Holder* object)
{
    return object->unk28;
}
}   // namespace ns_hkbInternal_hks_BytecodeWriter_getGcTable

// @f4 0x141a1d590
namespace ns_hkbInternal_hks_BytecodeWriter_getGcPrev {
struct Obj
{
    char pad[56];
    void* f;
    void* hkbInternal_hks_BytecodeWriter_getGcPrev();
};

void* Obj::hkbInternal_hks_BytecodeWriter_getGcPrev()
{
    return f;
}
}   // namespace ns_hkbInternal_hks_BytecodeWriter_getGcPrev

// @f4 0x141a1d5a0
namespace ns_hkbInternal_hks_BytecodeWriter_dumpChar {
extern void hkbInternal_hks_BytecodeWriter_dumpBlock(uint64_t, uint64_t, uint64_t);

void hkbInternal_hks_BytecodeWriter_dumpChar(uint64_t argument1,uint8_t argument2)
{

  hkbInternal_hks_BytecodeWriter_dumpBlock((uint64_t)(argument1), (uint64_t)(&argument2), (uint64_t)(1));
  return;
}
}   // namespace ns_hkbInternal_hks_BytecodeWriter_dumpChar

// @f4 0x141a1d5d0
namespace ns_hkbInternal_hks_BytecodeWriter_dumpInt {
struct Object;
namespace hkbInternal { namespace hks {

static void endianSwap(Object* o, void* p)
{
    unsigned char* b = (unsigned char*)o;
    unsigned __int64 n = (unsigned __int64)p;
    if (n <= 1) {
        return;
    }
    unsigned char* lo = b;
    unsigned char* hi = b + n - 1;
    if (b[0] == 1) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 2) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 3) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 4) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 5) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 6) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 7) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 8) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    }
}

template <typename T>
inline T swapEndian(T v)
{
    endianSwap((Object*)&v, (void*)sizeof(T));
    return v;
}

class BytecodeWriter {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    int m_swapEndian;
protected:
    void dumpInt(int x);
    void dumpBlock(const void* data, unsigned __int64 size);
    template <typename T>
    inline void dumpValue(T val)
    {
        dumpBlock(&val, sizeof(T));
    }
};

// src: PC_PDB_2019 0x141a1d5d0
void BytecodeWriter::dumpInt(int x)
{
    dumpValue(m_swapEndian ? swapEndian(x) : x);
}
}}
}   // namespace ns_hkbInternal_hks_BytecodeWriter_dumpInt

// @f4 0x141a1d620
namespace ns_hkbInternal_hks_BytecodeWriter_dumpUint64 {
struct Object;
namespace hkbInternal { namespace hks {

static void endianSwap(Object* o, void* p)
{
    unsigned char* b = (unsigned char*)o;
    unsigned __int64 n = (unsigned __int64)p;
    if (n <= 1) {
        return;
    }
    unsigned char* lo = b;
    unsigned char* hi = b + n - 1;
    if (b[0] == 1) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 2) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 3) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 4) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 5) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 6) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 7) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 8) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    }
}

template <typename T>
inline T swapEndian(T v)
{
    endianSwap((Object*)&v, (void*)sizeof(T));
    return v;
}

class BytecodeWriter {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    int m_swapEndian;
protected:
    void dumpUint64(unsigned __int64 x);
    void dumpBlock(const void* data, unsigned __int64 size);
    template <typename T>
    inline void dumpValue(T val)
    {
        dumpBlock(&val, sizeof(T));
    }
};

// src: PC_PDB_2019 0x141a1d620
void BytecodeWriter::dumpUint64(unsigned __int64 x)
{
    dumpValue(m_swapEndian ? swapEndian(x) : x);
}
}}
}   // namespace ns_hkbInternal_hks_BytecodeWriter_dumpUint64

// @f4 0x141a1d670
namespace ns_hkbInternal_hks_BytecodeWriter_dumpNumber {
struct Object;
namespace hkbInternal { namespace hks {

static void endianSwap(Object* o, void* p)
{
    unsigned char* b = (unsigned char*)o;
    unsigned __int64 n = (unsigned __int64)p;
    if (n <= 1) {
        return;
    }
    unsigned char* lo = b;
    unsigned char* hi = b + n - 1;
    if (b[0] == 1) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 2) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 3) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 4) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 5) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 6) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 7) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 8) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    }
}

template <typename T>
inline T swapEndian(T v)
{
    endianSwap((Object*)&v, (void*)sizeof(T));
    return v;
}

class BytecodeWriter {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    int m_swapEndian;
protected:
    void dumpNumber(float x);
    void dumpBlock(const void* data, unsigned __int64 size);
    template <typename T>
    inline void dumpValue(T val)
    {
        dumpBlock(&val, sizeof(T));
    }
};

// src: PC_PDB_2019 0x141a1d670
void BytecodeWriter::dumpNumber(float x)
{
    dumpValue(m_swapEndian ? swapEndian(x) : x);
}
}}
}   // namespace ns_hkbInternal_hks_BytecodeWriter_dumpNumber

// @f4 0x141a1d6c0
namespace ns_hkbInternal_hks_BytecodeWriter_dumpSize {
struct Object;
namespace hkbInternal { namespace hks {

static void endianSwap(Object* o, void* p)
{
    unsigned char* b = (unsigned char*)o;
    unsigned __int64 n = (unsigned __int64)p;
    if (n <= 1) {
        return;
    }
    unsigned char* lo = b;
    unsigned char* hi = b + n - 1;
    if (b[0] == 1) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 2) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 3) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 4) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 5) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 6) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 7) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 8) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    }
}

template <typename T>
inline T swapEndian(T v)
{
    endianSwap((Object*)&v, (void*)sizeof(T));
    return v;
}

class BytecodeWriter {
public:
    char m_pad[0x1c];
    int m_swapEndian;
    void hkbInternal_hks_BytecodeWriter_dumpSize(unsigned __int64 x);
protected:
    void dumpBlock(const void* data, unsigned __int64 size);
    template <typename T>
    inline void dumpValue(T val)
    {
        dumpBlock(&val, sizeof(T));
    }
};

void BytecodeWriter::hkbInternal_hks_BytecodeWriter_dumpSize(unsigned __int64 x)
{
    dumpValue(m_swapEndian ? swapEndian(x) : x);
}
}}
}   // namespace ns_hkbInternal_hks_BytecodeWriter_dumpSize

// @f4 0x141a1d710
namespace ns_hkbInternal_hks_BytecodeWriter_dumpString {
// src: PC_PDB_2019 0x141a1d710
struct InternString { char hdr[8]; unsigned long long m_lengthbits; unsigned int m_hash; char m_data[30];
  unsigned long long GetLength() const { return m_lengthbits & 0x3fffffffffffffffULL; } };
struct BytecodeWriter { char pad[72]; };
void hkbInternal_hks_BytecodeWriter_dumpSize(BytecodeWriter* w, unsigned long long size);
void hkbInternal_hks_BytecodeWriter_dumpBlock(BytecodeWriter* w, const void* data, unsigned long long size);
void hkbInternal_hks_BytecodeWriter_dumpString(BytecodeWriter* self, InternString* s)
{
  const char* data = s ? s->m_data : 0;
  if (!data) {
    hkbInternal_hks_BytecodeWriter_dumpSize(self, 0);
    return;
  }
  unsigned long long size = s->GetLength() + 1;
  hkbInternal_hks_BytecodeWriter_dumpSize(self, size);
  hkbInternal_hks_BytecodeWriter_dumpBlock(self, data, size);
}
}   // namespace ns_hkbInternal_hks_BytecodeWriter_dumpString

// @f4 0x141a1d780
namespace ns_hkbInternal_hks_BytecodeWriter_dumpInstructions {
extern void hkbInternal_hks_BytecodeWriter_dumpSize(uint64_t, uint64_t);
extern void hkbInternal_hks_BytecodeWriter_dumpVector_hkbInternal_hksInstruction(uint64_t, uint64_t, uint64_t, uint64_t);

void hkbInternal_hks_BytecodeWriter_dumpInstructions(int64_t *argument1,int64_t argument2)
{
  if (*(int *)(*(int64_t *)(*argument1 + 0x10) + 0x1c0) == 0) {
    hkbInternal_hks_BytecodeWriter_dumpVector_hkbInternal_hksInstruction((uint64_t)(argument1), (uint64_t)(*(uint64_t *)(argument2 + 0x20)), (uint64_t)(*(uint32_t *)(argument2 + 0x18)), (uint64_t)(1));
    return;
  }
  hkbInternal_hks_BytecodeWriter_dumpSize((uint64_t)(argument1), (uint64_t)(*(uint32_t *)(argument2 + 0x18)));
  hkbInternal_hks_BytecodeWriter_dumpSize((uint64_t)(argument1), (uint64_t)(*(uint64_t *)(argument2 + 0x20)));
  return;
}
}   // namespace ns_hkbInternal_hks_BytecodeWriter_dumpInstructions

// @f4 0x141a1d7f0
namespace ns_hkbInternal_hks_BytecodeWriter_dumpConstants {
namespace hkbInternal
{
namespace hks
{

class InternString;
class lua_State;
class Method;

// One constant of a script method: a four-byte type tag followed by the value.
struct HksConstant
{
    uint32_t m_type;
    uint32_t m_pad04;
    union
    {
        unsigned __int64 m_size;
        double m_double;
        InternString* m_pString;
        unsigned char uchByte;
        float flNumber;
        int iNumber;
    } m_value;
};

class Method
{
public:
    struct ConstantArray
    {
        uint32_t uiSize;
        uint32_t uiCapacity;
        HksConstant* pData;
    };

    unsigned char m_header[16];
    unsigned short num_upvals;
    unsigned short m_numRegisters;
    unsigned char num_params;
    unsigned char m_flags;
    unsigned char m_pad1[2];
    unsigned char m_instructions[16];
    ConstantArray constants;

    uint32_t GetNumConstants() const { return constants.uiSize; }
};

class BytecodeWriter
{
protected:
    void dumpChar(char c);
    void dumpInt(int i);
    void dumpNumber(float f);
    void dumpSize(unsigned __int64 n);
    void dumpString(InternString* pString);

public:
    void dumpConstants(Method const* fun);

    hkbInternal::hks::lua_State* m_state;
    void* m_writer;
    void* m_writerData;
    const int m_stripLevel;
    int m_swapEndian;
    int m_status;
    void* m_reserved;
    void* m_prototypesTable;
    int m_seenPrototypes;
    BytecodeWriter* m_gcPrev;
    unsigned __int64 m_offset;
};

// src: PC_PDB_2019 0x141a1d7f0
void BytecodeWriter::dumpConstants(Method const* fun)
{
    uint32_t size = fun->constants.uiSize;
    HksConstant const* constant = fun->constants.pData;
    dumpInt((int)size);
    for (uint32_t i = 0; i < size; ++i, ++constant) {
        int type = constant->m_type & 0xf;
        switch (type) {
        case 0:
            dumpChar(0);
            break;
        case 1:
            dumpChar(1);
            dumpChar(constant->m_value.uchByte);
            break;
        case 2:
            dumpChar(2);
            dumpSize(constant->m_value.m_size);
            break;
        case 3:
            dumpChar(3);
            dumpNumber(constant->m_value.flNumber);
            break;
        case 4:
            dumpChar(4);
            dumpString(constant->m_value.m_pString);
            break;
        default:
            dumpChar(0);
            break;
        }
    }
}

}
}
}   // namespace ns_hkbInternal_hks_BytecodeWriter_dumpConstants

// @f4 0x141a1d8c0
namespace ns_hkbInternal_hks_BytecodeWriter_dumpChildren {
struct Object {
    uint8_t unk00[0x38];
    uint32_t count;
    uint32_t unk3c;
    void** items;
};

void hkbInternal_hks_BytecodeWriter_dumpInt(void* self, uint32_t count);
void hkbInternal_hks_BytecodeWriter_dumpMethod(void* self, void* item, void* arg);

void hkbInternal_hks_BytecodeWriter_dumpChildren(void* self, Object* entry, void* arg)
{
    hkbInternal_hks_BytecodeWriter_dumpInt(self, entry->count);
    for (uint32_t i = 0; i < entry->count; ++i)
        hkbInternal_hks_BytecodeWriter_dumpMethod(self, entry->items[i], arg);
}
}   // namespace ns_hkbInternal_hks_BytecodeWriter_dumpChildren

// @f4 0x141a1d930
namespace ns_hkbInternal_hks_BytecodeWriter_dumpDebug {
// src: PC_PDB_2019 0x141a1d930 hkbInternal::hks::BytecodeWriter::dumpDebug (Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp)
struct InternString { char hdr[8]; unsigned long long m_lengthbits; unsigned int m_hash; char m_data[30]; };
struct BytecodeWriter {
  void* m_state;
  void* m_writer;
  void* m_writerData;
  const int m_stripLevel;
  int m_swapEndian;
  int m_status;
  void* m_prototypesTable;
  int m_seenPrototypes;
  BytecodeWriter* m_gcPrev;
  unsigned long long m_offset;
};
struct LocVar {  // src: reasoned
  InternString* name;
  int startpc;
  int endpc;
};
struct DebugInfo {  // src: reasoned
  int lineDefined;
  int lastLineDefined;
  unsigned int sizeLineInfo;
  int* lineInfo;
  unsigned int sizeUpvals;
  InternString** upvals;
  InternString* source;
  InternString* name;
  unsigned int sizeLocVars;
  LocVar* locVars;
};
struct Method {
  char hdr[16];
  unsigned short num_upvals;
  unsigned short m_numRegisters;
  unsigned char num_params;
  unsigned char m_flags;
  char instructions[16];
  char constants[16];
  char children[16];
  DebugInfo* m_debug;
};
void hkbInternal_hks_BytecodeWriter_dumpInt(BytecodeWriter* self, int v);
void hkbInternal_hks_BytecodeWriter_dumpString(BytecodeWriter* self, InternString* s);

void hkbInternal_hks_BytecodeWriter_dumpDebug(BytecodeWriter* self, const Method* fun, const InternString* sourceName)
{
  if (!fun->m_debug || self->m_stripLevel == 2) {
    hkbInternal_hks_BytecodeWriter_dumpInt(self, 0);
    return;
  }
  if (self->m_stripLevel == 1) {
    hkbInternal_hks_BytecodeWriter_dumpInt(self, 1);
    hkbInternal_hks_BytecodeWriter_dumpInt(self, 0);
    hkbInternal_hks_BytecodeWriter_dumpInt(self, 0);
    hkbInternal_hks_BytecodeWriter_dumpInt(self, 0);
    hkbInternal_hks_BytecodeWriter_dumpInt(self, fun->m_debug->lineDefined);
    hkbInternal_hks_BytecodeWriter_dumpInt(self, fun->m_debug->lastLineDefined);
    hkbInternal_hks_BytecodeWriter_dumpString(self, sourceName ? 0 : fun->m_debug->source);
    hkbInternal_hks_BytecodeWriter_dumpString(self, fun->m_debug->name);
  } else {
    hkbInternal_hks_BytecodeWriter_dumpInt(self, 1);
    unsigned int sizeLineInfo = fun->m_debug->sizeLineInfo;
    hkbInternal_hks_BytecodeWriter_dumpInt(self, sizeLineInfo);
    unsigned int sizeLocVars = fun->m_debug->sizeLocVars;
    hkbInternal_hks_BytecodeWriter_dumpInt(self, sizeLocVars);
    unsigned int sizeUpvals = fun->m_debug->sizeUpvals;
    hkbInternal_hks_BytecodeWriter_dumpInt(self, sizeUpvals);
    hkbInternal_hks_BytecodeWriter_dumpInt(self, fun->m_debug->lineDefined);
    hkbInternal_hks_BytecodeWriter_dumpInt(self, fun->m_debug->lastLineDefined);
    hkbInternal_hks_BytecodeWriter_dumpString(self, sourceName ? 0 : fun->m_debug->source);
    hkbInternal_hks_BytecodeWriter_dumpString(self, fun->m_debug->name);
    for (unsigned int i = 0; i < sizeLineInfo; i++)
      hkbInternal_hks_BytecodeWriter_dumpInt(self, fun->m_debug->lineInfo[i]);
    for (unsigned int i = 0; i < sizeLocVars; i++) {
      hkbInternal_hks_BytecodeWriter_dumpString(self, fun->m_debug->locVars[i].name);
      hkbInternal_hks_BytecodeWriter_dumpInt(self, fun->m_debug->locVars[i].startpc);
      hkbInternal_hks_BytecodeWriter_dumpInt(self, fun->m_debug->locVars[i].endpc);
    }
    for (unsigned int i = 0; i < sizeUpvals; i++)
      hkbInternal_hks_BytecodeWriter_dumpString(self, fun->m_debug->upvals[i]);
  }
}
}   // namespace ns_hkbInternal_hks_BytecodeWriter_dumpDebug

// @f4 0x141a1db60
namespace ns_hkbInternal_hks_BytecodeWriter_dumpBlock {
// addr: 0x141a1db60
// src: reasoned layout

struct State {
    void* unk00;
    void* callback;
    void* unk10;
    uint8_t pad18[0x08];
    uint32_t status;
    uint8_t pad24[0x1C];
    uint64_t total;
};

void hkbInternal_hks_BytecodeWriter_dumpBlock(State* state, void* a2, int64_t a3)
{
    if (state->status == 0)
    {
        int64_t result = ((int64_t (*)(void*, void*, int64_t, void*))state->callback)(state->unk00, a2, a3, state->unk10);
        state->total += a3;
        state->status = (uint32_t)result;
    }
}
}   // namespace ns_hkbInternal_hks_BytecodeWriter_dumpBlock

// @f4 0x141a1de80
namespace ns_hkbInternal_hks_BytecodeWriter_dumpMethod {
namespace hkbInternal
{
namespace hks
{
struct Method;
struct InternString;
struct DebugInfo;

class BytecodeWriter
{
public:
    void dumpMethod(Method const* fun, InternString const* sourceName);
};
}
}

namespace hkbInternal
{
namespace hks
{
struct Method
{
    uint8_t pad0[0x10];
    uint16_t num_upvals;
    uint16_t m_numRegisters;
    uint8_t num_params;
    uint8_t m_flags;
    uint8_t pad16[6];
    uint8_t pad24[0x28];
    DebugInfo* m_debug;
};

struct InternString;
}
}

void hkbInternal_hks_BytecodeWriter_updateReferencedPrototypes(hkbInternal::hks::BytecodeWriter* writer, hkbInternal::hks::Method const* fun);
void hkbInternal_hks_BytecodeWriter_dumpInt(hkbInternal::hks::BytecodeWriter* writer, uint16_t value);
void hkbInternal_hks_BytecodeWriter_dumpChar(hkbInternal::hks::BytecodeWriter* writer, unsigned char value);
void hkbInternal_hks_BytecodeWriter_dumpInstructions(hkbInternal::hks::BytecodeWriter* writer, hkbInternal::hks::Method const* fun);
void hkbInternal_hks_BytecodeWriter_dumpConstants(hkbInternal::hks::BytecodeWriter* writer, hkbInternal::hks::Method const* fun);
void hkbInternal_hks_BytecodeWriter_dumpDebug(hkbInternal::hks::BytecodeWriter* writer, hkbInternal::hks::Method const* fun, hkbInternal::hks::InternString const* sourceName);
void hkbInternal_hks_BytecodeWriter_dumpChildren(hkbInternal::hks::BytecodeWriter* writer, hkbInternal::hks::Method const* fun, hkbInternal::hks::InternString const* sourceName);

// src: PC_PDB_2019 0x141a1de80
void hkbInternal::hks::BytecodeWriter::dumpMethod(hkbInternal::hks::Method const* fun, hkbInternal::hks::InternString const* sourceName)
{
    hkbInternal_hks_BytecodeWriter_updateReferencedPrototypes(this, fun);
    hkbInternal_hks_BytecodeWriter_dumpInt(this, fun->num_upvals);
    hkbInternal_hks_BytecodeWriter_dumpInt(this, fun->num_params);
    hkbInternal_hks_BytecodeWriter_dumpChar(this, (unsigned char)(fun->m_flags & 0xe7));
    hkbInternal_hks_BytecodeWriter_dumpInt(this, fun->m_numRegisters);
    hkbInternal_hks_BytecodeWriter_dumpInstructions(this, fun);
    hkbInternal_hks_BytecodeWriter_dumpConstants(this, fun);
    hkbInternal_hks_BytecodeWriter_dumpDebug(this, fun, sourceName);
    InternString const* childName = (InternString const*)fun->m_debug;
    if (childName != 0)
        childName = *(InternString const**)((uint8_t*)childName + 0x28);
    hkbInternal_hks_BytecodeWriter_dumpChildren(this, fun, childName);
}
}   // namespace ns_hkbInternal_hks_BytecodeWriter_dumpMethod

// @f4 0x141a1df30
namespace ns_hkbInternal_hks_BytecodeWriter_writeAlignmentBytes {
extern void hkbInternal_hks_BytecodeWriter_dumpBlock(uint64_t, uint64_t, uint64_t);

void hkbInternal_hks_BytecodeWriter_writeAlignmentBytes(int64_t argument1)
{
  hkbInternal_hks_BytecodeWriter_dumpBlock((uint64_t)(argument1), (uint64_t)("_______"), (uint64_t)((*(int64_t *)(argument1 + 0x40) + 3U & 0xfffffffffffffffc) -
                *(int64_t *)(argument1 + 0x40)));
  return;
}
}   // namespace ns_hkbInternal_hks_BytecodeWriter_writeAlignmentBytes

// @f4 0x141a1df60
namespace ns_hkbInternal_hks_BytecodeWriter_updateReferencedPrototypes {
namespace hkbInternal
{
	struct lua_State;

	struct HksObject
	{
		unsigned int t;
		union
		{
			void* ptr;
			int boolean;
			__int64 i64;
		} v;
	};

	struct hksInstruction
	{
		union
		{
			unsigned int code;
			struct
			{
				unsigned int args : 25;
				unsigned int op : 7;
			};
		};
	};

	namespace hks
	{
		struct HashTable
		{
			void tableInsert(lua_State* s, const HksObject* key, const HksObject* value);
		};

		template <class T>
		struct Array
		{
			unsigned int size;
			T* data;
		};

		struct Method
		{
			char header[0x18];
			Array<hksInstruction> code;
		};

		class BytecodeWriter
		{
		public:
			void updateReferencedPrototypes(const Method* fun);

			lua_State* m_state;
			void* m_writer;
			void* m_writerData;
			int m_stripLevel;
			int m_swapEndian;
			int m_status;
			HashTable* m_prototypesTable;
			int m_seenPrototypes;
		};

		inline int getReferencedPrototype(const hksInstruction* pc)
		{
			unsigned int i = pc->code;
			size_t op = static_cast<unsigned char>(pc->code >> 25) & 0x7f;
			if (op == 0x4b)
				i = pc[1].code;
			else if (op == 0x50)
				i = pc[1].code;
			else if (op == 0x51)
			{
				if ((i & 0x1e00000) != 0x1800000)
					return -1;
				i = pc[1].code;
			}
			else if (op != 0x53 && op != 0x59)
				return -1;
			return (i >> 8) & 0x1ffff;
		}

		// src: PC_PDB_2019 0x141a1df60
		void BytecodeWriter::updateReferencedPrototypes(const Method* fun)
		{
			for (const hksInstruction* pc = fun->code.data; pc < fun->code.data + fun->code.size; ++pc)
			{
				int iProto = getReferencedPrototype(pc);
				if (iProto != -1)
				{
					HksObject key;
					key.t = 2;
					key.v.i64 = iProto;
					HksObject value;
					value.v.boolean = 1;
					value.t = 1;
					m_prototypesTable->tableInsert(m_state, &key, &value);
					m_seenPrototypes = 1;
				}
			}
		}
	}
}
}   // namespace ns_hkbInternal_hks_BytecodeWriter_updateReferencedPrototypes

// @f4 0x141a30090
namespace ns_hkbInternal_hks_gettable_event_outofline_table {
namespace hkbInternal {

struct lua_State;
struct hksInstruction;
struct HksObject;

namespace hks {
struct HashTable;
struct Metatable;
struct ChunkHeader;
}

union HksValue
{
    hks::HashTable* table;
    void* ptr;
};

struct HksObject
{
    unsigned int t;
    HksValue v;
};

namespace hks {

enum Metamethod
{
    M_MODE = 0x0,
    M_INDEX = 0x1,
};

struct ChunkHeader
{
    unsigned __int64 m_flags;
    ChunkHeader* m_next;
};

// src: PDB 1.10.155
struct HashTable : ChunkHeader
{
    Metatable* m_meta;
    unsigned int m_version;
    unsigned int m_mask;
    void* m_hashPart;
    HksObject* m_arrayPart;
    unsigned int m_arraySize;
    void* m_freeNode;
    void* m_lastNode;
};

inline HashTable* GetHashTable(HksObject object)
{
    return object.v.table;
}

inline unsigned int TypeOf(HksObject object)
{
    return object.t & 0xF;
}

HksObject HKS_METATABLE_GET(const lua_State* s, Metatable* meta, Metamethod m);
HksObject gettable_event_outofline_tail(lua_State* s, HksObject table, const HksObject* key,
                                        const hksInstruction* PC, HksObject metamethod,
                                        unsigned int counter);

extern HksObject hkbInternal_hks_NilValue;

// src: PC_PDB_2019 0x141a30090
HksObject gettable_event_outofline_table(lua_State* s, HksObject table, const HksObject* key,
                                         const hksInstruction* PC, unsigned int counter)
{
    Metatable* meta = GetHashTable(table)->m_meta;
    if (meta == nullptr)
        return hkbInternal_hks_NilValue;

    HksObject metamethod = HKS_METATABLE_GET(s, meta, M_INDEX);
    if (TypeOf(metamethod) == 0)
        return hkbInternal_hks_NilValue;

    return gettable_event_outofline_tail(s, table, key, PC, metamethod, counter);
}

}  // namespace hks
}  // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_gettable_event_outofline_table

// @f4 0x141a30190
namespace ns_hkbInternal_hks_gettable_event_outofline_struct {
struct lua_State;
struct hksInstruction;

struct StructObj
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* metatable;
};

struct HksObject
{
    uint32_t t;
    uint32_t pad;
    StructObj* v;
};

extern HksObject hkbInternal_hks_NilValue;

HksObject hkbInternal_hks_HKS_METATABLE_GET_hkbScriptInternal(const lua_State* s, void* mt, int mm);
HksObject hkbInternal_hks_gettable_event_outofline_tail(lua_State* s, HksObject table, const HksObject* key, const hksInstruction* PC, HksObject tm, unsigned int counter);

static inline StructObj* as_struct(HksObject obj)
{
    return obj.v;
}

static inline bool is_nil(HksObject obj)
{
    return (obj.t & 0xf) == 0;
}

HksObject hkbInternal_hks_gettable_event_outofline_struct(lua_State* s, HksObject table, const HksObject* key, const hksInstruction* PC, unsigned int counter)
{
    void* mt = as_struct(table)->metatable;
    if (!mt)
    {
        return hkbInternal_hks_NilValue;
    }

    HksObject tm = hkbInternal_hks_HKS_METATABLE_GET_hkbScriptInternal(s, mt, 1);
    if (is_nil(tm))
    {
        return hkbInternal_hks_NilValue;
    }

    return hkbInternal_hks_gettable_event_outofline_tail(s, table, key, PC, tm, counter);
}
}   // namespace ns_hkbInternal_hks_gettable_event_outofline_struct

// @f4 0x141a30290
namespace ns_hkbInternal_hks_gettable_event_outofline_other {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        struct Metatable;
        struct InternString;

        enum ObjectType
        {
            TNIL = 0,
            TTABLE = 5,
            TUSERDATA = 7,
            TSTRUCT = 12
        };

        enum BuiltinString
        {
            FIRST_TYPE_NAME = 27
        };

        enum Metamethod
        {
            HKS_METAMETHOD_INDEX = 1
        };
    }

    union HksValue
    {
        float number;
        bool boolean;
        void* ptr;
        hks::InternString* str;
        struct HksTable* table;
        struct HksUserData* userdata;
        struct HksStructInst* structInst;
    };

    struct HksObject
    {
        unsigned int t;
        HksValue v;
    };

    struct hksInstruction
    {
        unsigned int code;
    };

    namespace hks
    {
        struct ChunkHeader
        {
            uint64_t m_header;
            uint64_t m_next;
        };

        class HashTable
        {
        public:
            HksObject getByString(HksObject key) const;
        };

        struct HksGlobal
        {
            uint8_t m_memoryAndGcState[0x1d0];
            HashTable* m_registry;
            uint8_t m_callbacks[0x30];
            HksObject m_builtinStrings[40];
        };

        HksObject HKS_METATABLE_GET(const lua_State* s, Metatable* mt, Metamethod method);
        HksObject gettable_event_outofline_tail(lua_State* s, HksObject table, const HksObject* key,
                                                const hksInstruction* PC, HksObject handler, unsigned int counter);
    }

    struct HksTable : public hks::ChunkHeader
    {
        hks::Metatable* m_meta;
    };

    struct HksUserData : public hks::ChunkHeader
    {
        uint64_t m_size;
        hks::Metatable* m_meta;
    };

    struct HksStructInst : public hks::ChunkHeader
    {
        uint64_t m_proto;
        uint64_t m_size;
        hks::Metatable* m_meta;
    };

    struct lua_State : public hks::ChunkHeader
    {
        hks::HksGlobal* m_global;
    };

    namespace hks
    {
        inline int hks_obj_type(HksObject obj) { return obj.t & 0xf; }
        inline HksTable* hks_obj_table(HksObject obj) { return obj.v.table; }
        inline HksUserData* hks_obj_userdata(HksObject obj) { return obj.v.userdata; }
        inline HksStructInst* hks_obj_struct(HksObject obj) { return obj.v.structInst; }
        inline bool hks_obj_isnil(HksObject obj) { return (obj.t & 0xf) == TNIL; }

        HksObject gettable_event_outofline_other(lua_State* s, HksObject table, const HksObject* key,
                                                 const hksInstruction* PC, unsigned int counter);
    }
}

// hks::metamethodIndexError: raises the 'attempt to index' error for a value of the given type.
void hkbInternal_hks_metamethodIndexError(hkbInternal::lua_State* s, int type);

namespace hkbInternal
{
namespace hks
{
inline Metatable* registryMetatable(const HksObject& entry)
{
    unsigned int entryType = entry.t & 0xf;
    Metatable* mt = (Metatable*)entry.v.ptr;
    if (entryType == TNIL)
        mt = 0;
    else if (entryType == TSTRUCT)
        mt = (Metatable*)((uintptr_t)mt | 1);
    return mt;
}

// src: PC_PDB_2019 0x141a30290
HksObject gettable_event_outofline_other(lua_State* s, HksObject table, const HksObject* key,
                                         const hksInstruction* PC, unsigned int counter)
{
    Metatable* mt;
    int type = hks_obj_type(table);
    switch (type)
    {
    case TTABLE:
        mt = hks_obj_table(table)->m_meta;
        break;
    case TUSERDATA:
        mt = hks_obj_userdata(table)->m_meta;
        break;
    case TSTRUCT:
        mt = hks_obj_struct(table)->m_meta;
        break;
    default:
        {
            HksGlobal* global = s->m_global;
            HksObject* builtinStrings = global->m_builtinStrings;
            HksObject entry;
            entry = global->m_registry->getByString(builtinStrings[FIRST_TYPE_NAME + type]);
            mt = registryMetatable(entry);
        }
        break;
    }
    if (!mt)
        hkbInternal_hks_metamethodIndexError(s, hks_obj_type(table));

    HksObject handler = HKS_METATABLE_GET(s, mt, HKS_METAMETHOD_INDEX);
    if (hks_obj_isnil(handler))
        hkbInternal_hks_metamethodIndexError(s, hks_obj_type(table));

    return gettable_event_outofline_tail(s, table, key, PC, handler, counter);
}
}
}
}   // namespace ns_hkbInternal_hks_gettable_event_outofline_other

// @f4 0x141a30430
namespace ns_hkbInternal_hks_gettable_event_outofline_tail {

namespace hkbInternal {
struct lua_State;
struct hksInstruction { unsigned int code; };
int hksi_luaL_error(lua_State* state, const char* message, ...);

namespace hks {
class HashTable;
class StructInst;
}

enum HksObjectType {
    TNIL = 0,
    TTABLE = 5,
    TIFUNCTION = 9,
    TCFUNCTION = 10,
    TSTRUCT = 12
};

struct HksObject {
    unsigned int t;
    union {
        hks::HashTable* table;
        hks::StructInst* instance;
    } v;
};

static inline HksObjectType getType(HksObject value) { return static_cast<HksObjectType>(value.t & 15); }
static inline hks::HashTable* getTable(HksObject value) { return value.v.table; }
static inline hks::StructInst* getStruct(HksObject value) { return value.v.instance; }

namespace hks {
class HashTable {
public:
    HksObject getValue(const HksObject* key) const;
};

class StructInst {
public:
    HksObject getValue(const HksObject* key) const;
};

class CallStack {
public:
    struct ActivationRecord;
    ActivationRecord* records;
    ActivationRecord* end;
    ActivationRecord* current;
    const hksInstruction* savedPC;
    const hksInstruction* returnPC;
    int callLevel;

    void growApiStack(lua_State* state, int count);
};

struct ApiStack {
    HksObject* top;
    HksObject* base;
    HksObject* allocTop;
    HksObject* stack;
};

struct HksGlobal;
struct ChunkHeader {
    ChunkHeader* next;
    unsigned int flags;
};
}

struct lua_State : hks::ChunkHeader {
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
};

static_assert(sizeof(HksObject) == 16, "HksObject layout");
static_assert(offsetof(lua_State, m_apistack) == 72, "API stack offset");

namespace hks {
void vm_call_internal(lua_State* state, void* nargs, int nresults, const hksInstruction* pc);
HksObject gettable_event_outofline_table(lua_State*, HksObject, const HksObject*, const hksInstruction*, unsigned int);
HksObject gettable_event_outofline_struct(lua_State*, HksObject, const HksObject*, const hksInstruction*, unsigned int);
HksObject gettable_event_outofline_other(lua_State*, HksObject, const HksObject*, const hksInstruction*, unsigned int);

static inline bool readTable(HksObject& out, const HksObject& object, const HksObject* key)
{
    HksObject result = getTable(object)->getValue(key);
    if (getType(result) == TNIL) {
        return false;
    }
    out = result;
    return true;
}

static inline bool readStruct(HksObject& out, const HksObject& object, const HksObject* key)
{
    HksObject result = getStruct(object)->getValue(key);
    if (getType(result) == TNIL) {
        return false;
    }
    out = result;
    return true;
}

// Q14: Keep the three fallback calls in separate arms of one expression.
static inline void resolveIndex(HksObject& out, lua_State* state, HksObject object, const HksObject* key,
                                const hksInstruction* pc, unsigned int depth)
{
    getType(object) == TTABLE
        ? (readTable(out, object, key)
            ? (void)0
            : (void)(out = gettable_event_outofline_table(state, object, key, pc, depth)))
        : getType(object) == TSTRUCT
            ? (readStruct(out, object, key)
                ? (void)0
                : (void)(out = gettable_event_outofline_struct(state, object, key, pc, depth)))
            : (void)(out = gettable_event_outofline_other(state, object, key, pc, depth));
}

// src: PC_PDB_2019 0x141a30430
HksObject gettable_event_outofline_tail(lua_State* s, HksObject table, const HksObject* key,
                                        const hksInstruction* PC, HksObject h, unsigned int counter)
{
    if (getType(h) != TCFUNCTION && getType(h) != TIFUNCTION) {
        if (counter == 0)
            hksi_luaL_error(s, "loop in gettable");
        HksObject value;
        resolveIndex(value, s, h, key, PC, counter - 1);
        return value;
    }

    // Growing the API stack may invalidate the key pointer.
    const HksObject keyCopy = *key;
    if (s->m_apistack.top + 3 > s->m_apistack.allocTop)
        s->m_callStack.growApiStack(s, 3);
    HksObject* top = s->m_apistack.top;
    const HksObject methodCopy = h;

    // Q14: Copy the unaligned receiver as a whole before storing the function and key.
    __m128 receiver;
    memcpy(&receiver, &table, sizeof(receiver));
    memcpy(&top[1], &receiver, sizeof(receiver));
    top[0] = methodCopy;
    top[2] = keyCopy;
    s->m_apistack.top = top + 3;

    // The call takes two arguments, the receiver and the key, and produces one value.
    vm_call_internal(s, reinterpret_cast<void*>(2), 1, PC);
    HksObject result = s->m_apistack.top[-1];
    --s->m_apistack.top;
    return result;
}
} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_gettable_event_outofline_tail

// @f4 0x141a30680
namespace ns_hkbInternal_hks_gettable_event_string_outofline_table {
struct lua_State;
struct hksInstruction;

struct Table
{
    uint64_t unk00;
    uint64_t unk08;
    void* metatable;
};

struct HksObject
{
    uint32_t t;
    uint32_t pad;
    Table* v;
};

extern HksObject hkbInternal_hks_NilValue;

HksObject hkbInternal_hks_HKS_METATABLE_GET_hkbScriptInternal(const lua_State* s, void* mt, int mm);
HksObject hkbInternal_hks_gettable_event_string_outofline_tail(lua_State* s, HksObject table, HksObject key, const hksInstruction* PC, HksObject tm, unsigned int counter);

static inline Table* as_table(HksObject obj)
{
    return obj.v;
}

static inline bool is_nil(HksObject obj)
{
    return (obj.t & 0xf) == 0;
}

HksObject hkbInternal_hks_gettable_event_string_outofline_table(lua_State* s, HksObject table, HksObject key, const hksInstruction* PC, unsigned int counter)
{
    void* mt = as_table(table)->metatable;
    if (!mt)
    {
        return hkbInternal_hks_NilValue;
    }

    HksObject tm = hkbInternal_hks_HKS_METATABLE_GET_hkbScriptInternal(s, mt, 1);
    if (is_nil(tm))
    {
        return hkbInternal_hks_NilValue;
    }

    return hkbInternal_hks_gettable_event_string_outofline_tail(s, table, key, PC, tm, counter);
}
}   // namespace ns_hkbInternal_hks_gettable_event_string_outofline_table

// @f4 0x141a30790
namespace ns_hkbInternal_hks_gettable_event_string_outofline_struct {
// src: PC_PDB_2019 0x141a30790
// hkbInternal::hks::gettable_event_string_outofline_struct (Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp): a
// field read on a struct instance that missed; looks up the struct's __index metamethod and hands over to the
// out-of-line tail, or yields nil when there is none.

namespace hkbInternal {

struct lua_State;
struct hksInstruction;

namespace hks {
    struct Metatable;

    // src: PC_PDB_2019 (hks::StructInst, reduced: its metatable)
    struct StructInst
    {
        char unk00[0x20];
        Metatable* m_meta;   // 20
    };

    // src: reasoned (Lua's metamethod order: index first after the none entry)
    enum Metamethod
    {
        HKS_METAMETHOD_INDEX = 1
    };
}

// src: PC_PDB_2019 (HksValue, reduced)
union HksValue
{
    void* ptr;
    hks::StructInst* str;
};

// src: PC_PDB_2019 (HksObject: type tag and value)
struct HksObject
{
    unsigned int t;   // 00
    HksValue v;       // 08
};

namespace hks {
    HksObject HKS_METATABLE_GET(const lua_State* s, Metatable* mt, Metamethod mm);
    HksObject gettable_event_string_outofline_tail(lua_State* s, HksObject table, HksObject key, const hksInstruction* PC, HksObject tm, unsigned int counter);
    HksObject gettable_event_string_outofline_struct(lua_State* s, HksObject table, HksObject key, const hksInstruction* PC, unsigned int counter);
}

extern HksObject hkbInternal_hks_NilValue;   // the nil object

// The base type of an object (the low four bits of its tag).
inline unsigned int hksobj_type(HksObject o) { return o.t & 0xf; }
inline hks::StructInst* hksobj_struct(HksObject o) { return o.v.str; }

HksObject hks::gettable_event_string_outofline_struct(lua_State* s, HksObject table, HksObject key, const hksInstruction* PC, unsigned int counter)
{
    Metatable* mt = hksobj_struct(table)->m_meta;
    if (!mt)
        return hkbInternal_hks_NilValue;
    HksObject tm = HKS_METATABLE_GET(s, mt, HKS_METAMETHOD_INDEX);
    if (hksobj_type(tm) == 0)
        return hkbInternal_hks_NilValue;
    return gettable_event_string_outofline_tail(s, table, key, PC, tm, counter);
}

}  // hkbInternal
}   // namespace ns_hkbInternal_hks_gettable_event_string_outofline_struct

// @f4 0x141a308a0
namespace ns_hkbInternal_hks_gettable_event_string_outofline_other {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        struct Metatable;
        struct InternString;

        enum ObjectType
        {
            TNIL = 0,
            TTABLE = 5,
            TUSERDATA = 7,
            TSTRUCT = 12
        };

        enum BuiltinString
        {
            FIRST_TYPE_NAME = 27
        };

        enum Metamethod
        {
            HKS_METAMETHOD_INDEX = 1
        };
    }

    union HksValue
    {
        float number;
        bool boolean;
        void* ptr;
        hks::InternString* str;
        struct HksTable* table;
        struct HksUserData* userdata;
        struct HksStructInst* structInst;
    };

    struct HksObject
    {
        unsigned int t;
        HksValue v;
    };

    struct hksInstruction
    {
        unsigned int code;
    };

    namespace hks
    {
        struct ChunkHeader
        {
            uint64_t m_header;
            uint64_t m_next;
        };

        class HashTable
        {
        public:
            HksObject getByString(HksObject key) const;
        };

        struct HksGlobal
        {
            uint8_t m_memoryAndGcState[0x1d0];
            HashTable* m_registry;
            uint8_t m_callbacks[0x30];
            HksObject m_builtinStrings[40];
        };

        HksObject HKS_METATABLE_GET(const lua_State* s, Metatable* mt, Metamethod method);
        HksObject gettable_event_string_outofline_tail(lua_State* s, HksObject table, HksObject key,
                                                       const hksInstruction* PC, HksObject handler, unsigned int counter);
    }

    struct HksTable : public hks::ChunkHeader
    {
        hks::Metatable* m_meta;
    };

    struct HksUserData : public hks::ChunkHeader
    {
        uint64_t m_size;
        hks::Metatable* m_meta;
    };

    struct HksStructInst : public hks::ChunkHeader
    {
        uint64_t m_proto;
        uint64_t m_size;
        hks::Metatable* m_meta;
    };

    struct lua_State : public hks::ChunkHeader
    {
        hks::HksGlobal* m_global;
    };

    namespace hks
    {
        inline int hks_obj_type(HksObject obj) { return obj.t & 0xf; }
        inline HksTable* hks_obj_table(HksObject obj) { return obj.v.table; }
        inline HksUserData* hks_obj_userdata(HksObject obj) { return obj.v.userdata; }
        inline HksStructInst* hks_obj_struct(HksObject obj) { return obj.v.structInst; }
        inline bool hks_obj_isnil(HksObject obj) { return (obj.t & 0xf) == TNIL; }

        HksObject gettable_event_string_outofline_other(lua_State* s, HksObject table, HksObject key,
                                                        const hksInstruction* PC, unsigned int counter);
    }
}

// hks::metamethodIndexError: raises the 'attempt to index' error for a value of the given type.
void hkbInternal_hks_metamethodIndexError(hkbInternal::lua_State* s, int type);

namespace hkbInternal
{
namespace hks
{
inline Metatable* registryMetatable(const HksObject& entry)
{
    unsigned int entryType = entry.t & 0xf;
    Metatable* mt = (Metatable*)entry.v.ptr;
    if (entryType == TNIL)
        mt = 0;
    else if (entryType == TSTRUCT)
        mt = (Metatable*)((uintptr_t)mt | 1);
    return mt;
}

// src: PC_PDB_2019 0x141a308a0 (the string-key form of gettable_event_outofline_other 0x141a30290)
HksObject gettable_event_string_outofline_other(lua_State* s, HksObject table, HksObject key,
                                                const hksInstruction* PC, unsigned int counter)
{
    Metatable* mt;
    int type = hks_obj_type(table);
    switch (type)
    {
    case TTABLE:
        mt = hks_obj_table(table)->m_meta;
        break;
    case TUSERDATA:
        mt = hks_obj_userdata(table)->m_meta;
        break;
    case TSTRUCT:
        mt = hks_obj_struct(table)->m_meta;
        break;
    default:
        {
            HksGlobal* global = s->m_global;
            HksObject* builtinStrings = global->m_builtinStrings;
            HksObject entry;
            entry = global->m_registry->getByString(builtinStrings[FIRST_TYPE_NAME + type]);
            mt = registryMetatable(entry);
        }
        break;
    }
    if (!mt)
        hkbInternal_hks_metamethodIndexError(s, hks_obj_type(table));

    HksObject handler = HKS_METATABLE_GET(s, mt, HKS_METAMETHOD_INDEX);
    if (hks_obj_isnil(handler))
        hkbInternal_hks_metamethodIndexError(s, hks_obj_type(table));

    return gettable_event_string_outofline_tail(s, table, key, PC, handler, counter);
}
}
}
}   // namespace ns_hkbInternal_hks_gettable_event_string_outofline_other

// @f4 0x141a30a50
namespace ns_hkbInternal_hks_gettable_event_string_outofline_tail {
namespace hkbInternal {
struct lua_State;
struct hksInstruction;
namespace hks {
class HashTable;
class StructInst;
} // namespace hks
union HksValue {
  hks::HashTable *table;
  hks::StructInst *tstruct;
};
struct HksObject {
  unsigned t;
  HksValue v;
};
namespace hks {
class HashTable {
public:
  HksObject getByString(HksObject) const;
};
class StructInst {
public:
  HksObject getByString(HksObject) const;
};
struct CallStack {
  void *m_records, *m_lastrecord, *m_current;
  const hksInstruction *m_current_lua_pc, *m_hook_return_addr;
  int m_hook_level;
  void growApiStack(lua_State *, int);
};
struct ApiStack {
  HksObject *top, *base, *alloc_top, *bottom;
};
void vm_call_internal(lua_State *, void *, int, const hksInstruction *);
HksObject gettable_event_string_outofline_table(lua_State *, HksObject, HksObject,
                                                const hksInstruction *, unsigned);
HksObject gettable_event_string_outofline_struct(lua_State *, HksObject, HksObject,
                                                 const hksInstruction *, unsigned);
HksObject gettable_event_string_outofline_other(lua_State *, HksObject, HksObject,
                                                const hksInstruction *, unsigned);
} // namespace hks
struct lua_State {
  char objectAndGlobal[24];
  hks::CallStack m_callStack;
  hks::ApiStack m_apistack;
};
int hksi_luaL_error(lua_State *, const char *, ...);
namespace hks {
enum ObjectType { Table = 5, LuaFunction = 9, CFunction = 10, Structure = 12 };

inline HashTable *asTable(HksObject o) { return o.v.table; }
inline StructInst *asStruct(HksObject o) { return o.v.tstruct; }
inline unsigned typeOf(HksObject o) { return o.t & 15; }
__forceinline HksObject gettable_event_string(lua_State *s, HksObject table, HksObject key,
                                              const hksInstruction *PC, unsigned counter) {
  if (typeOf(table) == Table) {
    HksObject result = asTable(table)->getByString(key);
    if (result.t & 15)
      return result;
    return gettable_event_string_outofline_table(s, table, key, PC, counter);
  }
  if (typeOf(table) == Structure) {
    HksObject result = asStruct(table)->getByString(key);
    if (result.t & 15)
      return result;
    return gettable_event_string_outofline_struct(s, table, key, PC, counter);
  }
  return gettable_event_string_outofline_other(s, table, key, PC, counter);
}

static __forceinline void pushArgs(lua_State *s, const HksObject &h, HksObject table, HksObject key) {
  HksObject *top = s->m_apistack.top;
  HksObject method = h;
  top[0] = method;
  top[1] = table;
  top[2] = key;
  s->m_apistack.top = top + 3;
}

// src: PC_PDB_2019 0x141a30a50
HksObject gettable_event_string_outofline_tail(lua_State *s, HksObject table, HksObject key,
                                               const hksInstruction *PC, HksObject h, unsigned counter) {
  if (typeOf(h) == CFunction || typeOf(h) == LuaFunction) {
    if (s->m_apistack.top + 3 > s->m_apistack.alloc_top)
      s->m_callStack.growApiStack(s, 3);
    pushArgs(s, h, table, key);
    vm_call_internal(s, reinterpret_cast<void *>(2), 1, PC);
    HksObject result = s->m_apistack.top[-1];
    --s->m_apistack.top;
    return result;
  }
  if (!counter)
    hksi_luaL_error(s, "loop in gettable");
  return gettable_event_string(s, h, key, PC, counter - 1);
}
} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_gettable_event_string_outofline_tail

// @f4 0x141a30cc0
namespace ns_hkbInternal_hks_gettable_event_number_outofline_table {
struct lua_State;
struct hksInstruction;

struct Table
{
    uint64_t unk00;
    uint64_t unk08;
    void* metatable;
};

struct HksObject
{
    uint32_t t;
    uint32_t pad;
    Table* v;
};

extern HksObject hkbInternal_hks_NilValue;

HksObject hkbInternal_hks_HKS_METATABLE_GET_hkbScriptInternal(const lua_State* s, void* mt, int mm);
HksObject hkbInternal_hks_gettable_event_number_outofline_tail(lua_State* s, HksObject table, float key, const hksInstruction* PC, HksObject tm, unsigned int counter);

static inline Table* as_table(HksObject obj)
{
    return obj.v;
}

static inline bool is_nil(HksObject obj)
{
    return (obj.t & 0xf) == 0;
}

HksObject hkbInternal_hks_gettable_event_number_outofline_table(lua_State* s, HksObject table, float key, const hksInstruction* PC, unsigned int counter)
{
    void* mt = as_table(table)->metatable;
    if (!mt)
    {
        return hkbInternal_hks_NilValue;
    }

    HksObject tm = hkbInternal_hks_HKS_METATABLE_GET_hkbScriptInternal(s, mt, 1);
    if (is_nil(tm))
    {
        return hkbInternal_hks_NilValue;
    }

    return hkbInternal_hks_gettable_event_number_outofline_tail(s, table, key, PC, tm, counter);
}
}   // namespace ns_hkbInternal_hks_gettable_event_number_outofline_table

// @f4 0x141a30dc0
namespace ns_hkbInternal_hks_gettable_event_number_outofline_struct {
namespace hkbInternal {

union HksValue
{
    void* p;
    float n;
    uint64_t raw;
};

struct HksObject
{
    uint32_t t;
    HksValue v;                 // 0x08
};

extern HksObject hkbInternal_hks_NilValue;   // the nil object

struct lua_State;
struct hksInstruction
{
    unsigned int code;
};

namespace hks {

struct Metatable;
enum Metamethod { MM_INDEX = 1 };

struct ChunkHeader
{
    char header[0x10];
};

struct StructObject : ChunkHeader
{
    char pad10[0x10];
    Metatable* m_meta;          // 0x20
};

inline bool isNil(HksObject o) { return (o.t & 0xf) == 0; }

inline Metatable* getMeta(HksObject o) { return ((StructObject*)o.v.p)->m_meta; }

HksObject HKS_METATABLE_GET(const lua_State* s, Metatable* mt, Metamethod mm);
HksObject gettable_event_number_outofline_tail(lua_State* s, HksObject table, float key,
                                               const hksInstruction* PC, HksObject mm, unsigned int counter);

// src: PC_PDB_2019 0x141a30dc0
HksObject gettable_event_number_outofline_struct(lua_State* s, HksObject table, float key,
                                                 const hksInstruction* PC, unsigned int counter)
{
    Metatable* mt = getMeta(table);
    if (!mt)
        return hkbInternal_hks_NilValue;
    HksObject mm = HKS_METATABLE_GET(s, mt, MM_INDEX);
    if (isNil(mm))
        return hkbInternal_hks_NilValue;
    return gettable_event_number_outofline_tail(s, table, key, PC, mm, counter);
}

}}
}   // namespace ns_hkbInternal_hks_gettable_event_number_outofline_struct

// @f4 0x141a30ec0
namespace ns_hkbInternal_hks_gettable_event_number_outofline_other {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        struct Metatable;
        struct InternString;

        enum ObjectType
        {
            TNIL = 0,
            TTABLE = 5,
            TUSERDATA = 7,
            TSTRUCT = 12
        };

        enum BuiltinString
        {
            FIRST_TYPE_NAME = 27
        };

        enum Metamethod
        {
            HKS_METAMETHOD_INDEX = 1
        };
    }

    union HksValue
    {
        float number;
        bool boolean;
        void* ptr;
        hks::InternString* str;
        struct HksTable* table;
        struct HksUserData* userdata;
        struct HksStructInst* structInst;
    };

    struct HksObject
    {
        unsigned int t;
        HksValue v;
    };

    struct hksInstruction
    {
        unsigned int code;
    };

    namespace hks
    {
        struct ChunkHeader
        {
            uint64_t m_header;
            uint64_t m_next;
        };

        class HashTable
        {
        public:
            HksObject getByString(HksObject key) const;
        };

        struct HksGlobal
        {
            uint8_t m_memoryAndGcState[0x1d0];
            HashTable* m_registry;
            uint8_t m_callbacks[0x30];
            HksObject m_builtinStrings[40];
        };

        HksObject HKS_METATABLE_GET(const lua_State* s, Metatable* mt, Metamethod method);
        HksObject gettable_event_number_outofline_tail(lua_State* s, HksObject table, float key,
                                                       const hksInstruction* PC, HksObject handler, unsigned int counter);
    }

    struct HksTable : public hks::ChunkHeader
    {
        hks::Metatable* m_meta;
    };

    struct HksUserData : public hks::ChunkHeader
    {
        uint64_t m_size;
        hks::Metatable* m_meta;
    };

    struct HksStructInst : public hks::ChunkHeader
    {
        uint64_t m_proto;
        uint64_t m_size;
        hks::Metatable* m_meta;
    };

    struct lua_State : public hks::ChunkHeader
    {
        hks::HksGlobal* m_global;
    };

    namespace hks
    {
        inline int hks_obj_type(HksObject obj) { return obj.t & 0xf; }
        inline HksTable* hks_obj_table(HksObject obj) { return obj.v.table; }
        inline HksUserData* hks_obj_userdata(HksObject obj) { return obj.v.userdata; }
        inline HksStructInst* hks_obj_struct(HksObject obj) { return obj.v.structInst; }
        inline bool hks_obj_isnil(HksObject obj) { return (obj.t & 0xf) == TNIL; }

        HksObject gettable_event_number_outofline_other(lua_State* s, HksObject table, float key,
                                                        const hksInstruction* PC, unsigned int counter);
    }
}

// hks::metamethodIndexError: raises the 'attempt to index' error for a value of the given type.
void hkbInternal_hks_metamethodIndexError(hkbInternal::lua_State* s, int type);

namespace hkbInternal
{
namespace hks
{
inline Metatable* registryMetatable(const HksObject& entry)
{
    unsigned int entryType = entry.t & 0xf;
    Metatable* mt = (Metatable*)entry.v.ptr;
    if (entryType == TNIL)
        mt = 0;
    else if (entryType == TSTRUCT)
        mt = (Metatable*)((uintptr_t)mt | 1);
    return mt;
}

// src: PC_PDB_2019 0x141a30ec0 (the number-key form of gettable_event_outofline_other 0x141a30290)
HksObject gettable_event_number_outofline_other(lua_State* s, HksObject table, float key,
                                                const hksInstruction* PC, unsigned int counter)
{
    Metatable* mt;
    int type = hks_obj_type(table);
    switch (type)
    {
    case TTABLE:
        mt = hks_obj_table(table)->m_meta;
        break;
    case TUSERDATA:
        mt = hks_obj_userdata(table)->m_meta;
        break;
    case TSTRUCT:
        mt = hks_obj_struct(table)->m_meta;
        break;
    default:
        {
            HksGlobal* global = s->m_global;
            HksObject* builtinStrings = global->m_builtinStrings;
            HksObject entry;
            entry = global->m_registry->getByString(builtinStrings[FIRST_TYPE_NAME + type]);
            mt = registryMetatable(entry);
        }
        break;
    }
    if (!mt)
        hkbInternal_hks_metamethodIndexError(s, hks_obj_type(table));

    HksObject handler = HKS_METATABLE_GET(s, mt, HKS_METAMETHOD_INDEX);
    if (hks_obj_isnil(handler))
        hkbInternal_hks_metamethodIndexError(s, hks_obj_type(table));

    return gettable_event_number_outofline_tail(s, table, key, PC, handler, counter);
}
}
}
}   // namespace ns_hkbInternal_hks_gettable_event_number_outofline_other

// @f4 0x141a58000
namespace ns_hkbInternal_hks_Preprocessor_onExpressionTrue {
struct Token30 {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct Obj {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void v_pad_47() {}
    virtual void v_pad_48() {}
    virtual void v_pad_49() {}
    virtual void v_pad_50() {}
    virtual void v_pad_51() {}
    virtual void v_pad_52() {}
    virtual void v_pad_53() {}
    virtual void v_pad_54() {}
    virtual void v_pad_55() {}
    virtual void v_pad_56() {}
    virtual void v_pad_57() {}
    virtual void v_pad_58() {}
    virtual void v_pad_59() {}
    virtual void v_pad_60() {}
    virtual void v_pad_61() {}
    virtual void v_pad_62() {}
    virtual void v_pad_63() {}
    virtual void v_pad_64() {}
    virtual void v_pad_65() {}
    virtual void v_pad_66() {}
    virtual void v_pad_67() {}
    virtual void v_pad_68() {}
    virtual void v_pad_69() {}
    virtual void v_pad_70() {}
    virtual void v_pad_71() {}
    virtual void v_pad_72() {}
    virtual void v_pad_73() {}
    virtual void v_pad_74() {}
    virtual void v_pad_75() {}
    virtual void v_pad_76() {}
    virtual void v_pad_77() {}
    virtual void v_pad_78() {}
    virtual void v_pad_79() {}
    virtual void v_pad_80() {}
    virtual void v_pad_81() {}
    virtual void v_pad_82() {}
    virtual void v_pad_83() {}
    virtual void v_pad_84() {}
    virtual void v_pad_85() {}
    virtual void v_pad_86() {}
    virtual void v_pad_87() {}
    virtual void v_pad_88() {}
    virtual void v_pad_89() {}
    virtual void v_pad_90() {}
    virtual void v_pad_91() {}
    virtual void v_pad_92() {}
    virtual void v_pad_93() {}
    virtual void v_pad_94() {}
    virtual void v_pad_95() {}
    virtual void v_pad_96() {}
    virtual void v_pad_97() {}
    virtual void v_pad_98() {}
    virtual void v_pad_99() {}
    virtual void v_pad_100() {}
    virtual void v_pad_101() {}
    virtual void v_pad_102() {}
    virtual void v_pad_103() {}
    virtual void v_pad_104() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    Obj* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Token30* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Token30 tok);

void target(Prep* self) {
    Token30 tok;
    tok.val10 = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x68, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onExpressionTrue

// @f4 0x141a58070
namespace ns_hkbInternal_hks_Preprocessor_onField {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        class InternString;
        class CompilerStateInterface;

        class CompilerParseAcceptor
        {
        public:
            virtual ~CompilerParseAcceptor();
        virtual void Slot001();
        virtual void Slot002();
        virtual void Slot003();
        virtual void Slot004();
        virtual void Slot005();
        virtual void Slot006();
        virtual void Slot007();
        virtual void Slot008();
        virtual void Slot009();
        virtual void Slot010();
        virtual void Slot011();
        virtual void Slot012();
        virtual void Slot013();
        virtual void Slot014();
        virtual void Slot015();
        virtual void Slot016();
        virtual void Slot017();
        virtual void Slot018();
        virtual void Slot019();
        virtual void Slot020();
        virtual void Slot021();
        virtual void Slot022();
        virtual void Slot023();
        virtual void Slot024();
        virtual void Slot025();
        virtual void Slot026();
        virtual void Slot027();
        virtual void Slot028();
        virtual void Slot029();
        virtual void Slot030();
        virtual void Slot031();
        virtual void Slot032();
        virtual void Slot033();
        virtual void Slot034();
        virtual void Slot035();
        virtual void Slot036();
        virtual void Slot037();
        virtual void Slot038();
        virtual void Slot039();
        virtual void Slot040();
        virtual void Slot041();
        virtual void Slot042();
        virtual void Slot043();
        virtual void Slot044();
        virtual void Slot045();
        virtual void Slot046();
        virtual void Slot047();
        virtual void Slot048();
        virtual void Slot049();
        virtual void Slot050();
        virtual void Slot051();
        virtual void Slot052();
        virtual void Slot053();
        virtual void Slot054();
        virtual void Slot055();
        virtual void Slot056();
        virtual void Slot057();
        virtual void Slot058();
        virtual void Slot059();
        virtual void Slot060();
        virtual void Slot061();
        virtual void Slot062();
        virtual void Slot063();
        virtual void Slot064();
        virtual void Slot065();
        virtual void Slot066();
        virtual void Slot067();
        virtual void Slot068();
        virtual void Slot069();
        virtual void Slot070();
        virtual void Slot071();
        virtual void Slot072();
        virtual void Slot073();
        virtual void Slot074();
        virtual void Slot075();
        virtual void Slot076();
            virtual void onField(InternString* arg1);
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONFIELD = 0x4c
            };

            struct Action
            {
                Action() : m_flags(0x400024) {}

                void initString(ActionType type, CompilerStateInterface* stateInterface, InternString* str);

                uint64_t m_type;
                uint64_t m_data;
                uint32_t m_flags;
                uint32_t unk14;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
            };

            virtual void onField(InternString* arg1);

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a58070
        void Preprocessor::onField(InternString* arg1)
        {
            Action t;
            t.initString(ACTION_ONFIELD, m_stateInterface, arg1);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onField(arg1);
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onField

// @f4 0x141a58100
namespace ns_hkbInternal_hks_Preprocessor_onFieldSeparator {
struct Token30 {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct Obj {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void v_pad_47() {}
    virtual void v_pad_48() {}
    virtual void v_pad_49() {}
    virtual void v_pad_50() {}
    virtual void v_pad_51() {}
    virtual void v_pad_52() {}
    virtual void v_pad_53() {}
    virtual void v_pad_54() {}
    virtual void v_pad_55() {}
    virtual void v_pad_56() {}
    virtual void v_pad_57() {}
    virtual void v_pad_58() {}
    virtual void v_pad_59() {}
    virtual void v_pad_60() {}
    virtual void v_pad_61() {}
    virtual void v_pad_62() {}
    virtual void v_pad_63() {}
    virtual void v_pad_64() {}
    virtual void v_pad_65() {}
    virtual void v_pad_66() {}
    virtual void v_pad_67() {}
    virtual void v_pad_68() {}
    virtual void v_pad_69() {}
    virtual void v_pad_70() {}
    virtual void v_pad_71() {}
    virtual void v_pad_72() {}
    virtual void v_pad_73() {}
    virtual void v_pad_74() {}
    virtual void v_pad_75() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    Obj* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Token30* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Token30 tok);

void target(Prep* self) {
    Token30 tok;
    tok.val10 = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x4b, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onFieldSeparator

// @f4 0x141a58170
namespace ns_hkbInternal_hks_Preprocessor_onForBody {
struct Token30 {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct Obj {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    Obj* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Token30* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Token30 tok);

void target(Prep* self) {
    Token30 tok;
    tok.val10 = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x14, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onForBody

// @f4 0x141a581e0
namespace ns_hkbInternal_hks_Preprocessor_onForBodyEnd {
struct Token30 {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct Obj {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    Obj* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Token30* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Token30 tok);

void target(Prep* self) {
    Token30 tok;
    tok.val10 = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x16, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onForBodyEnd

// @f4 0x141a58250
namespace ns_hkbInternal_hks_Preprocessor_onForBodyStart {
struct Token30 {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct Obj {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    Obj* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Token30* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Token30 tok);

void target(Prep* self) {
    Token30 tok;
    tok.val10 = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x15, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onForBodyStart

// @f4 0x141a582c0
namespace ns_hkbInternal_hks_Preprocessor_onForEnd {
struct Token30 {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct Obj {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    Obj* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Token30* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Token30 tok);

void target(Prep* self) {
    Token30 tok;
    tok.val10 = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x13, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onForEnd

// @f4 0x141a58330
namespace ns_hkbInternal_hks_Preprocessor_onForListEnd {
struct Token30 {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct Obj {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    Obj* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Token30* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Token30 tok);

void target(Prep* self) {
    Token30 tok;
    tok.val10 = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x22, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onForListEnd

// @f4 0x141a583a0
namespace ns_hkbInternal_hks_Preprocessor_onForListIterSourceEnd {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        class InternString;
        class CompilerStateInterface;

        class CompilerParseAcceptor
        {
        public:
            virtual ~CompilerParseAcceptor();
        virtual void Slot001();
        virtual void Slot002();
        virtual void Slot003();
        virtual void Slot004();
        virtual void Slot005();
        virtual void Slot006();
        virtual void Slot007();
        virtual void Slot008();
        virtual void Slot009();
        virtual void Slot010();
        virtual void Slot011();
        virtual void Slot012();
        virtual void Slot013();
        virtual void Slot014();
        virtual void Slot015();
        virtual void Slot016();
        virtual void Slot017();
        virtual void Slot018();
        virtual void Slot019();
        virtual void Slot020();
        virtual void Slot021();
        virtual void Slot022();
        virtual void Slot023();
        virtual void Slot024();
        virtual void Slot025();
        virtual void Slot026();
        virtual void Slot027();
        virtual void Slot028();
        virtual void Slot029();
        virtual void Slot030();
        virtual void Slot031();
        virtual void Slot032();
        virtual void Slot033();
        virtual void Slot034();
        virtual void Slot035();
        virtual void Slot036();
        virtual void Slot037();
        virtual void Slot038();
        virtual void Slot039();
            virtual void onForListIterSourceEnd(unsigned int arg1);
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONFORLISTITERSOURCEEND = 0x27
            };

            struct Action
            {
                Action() : m_flags(0x400024) {}

                void initUint(ActionType type, CompilerStateInterface* stateInterface, unsigned int value);

                uint64_t m_type;
                uint64_t m_data;
                uint32_t m_flags;
                uint32_t unk14;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
            };

            virtual void onForListIterSourceEnd(unsigned int arg1);

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a583a0
        void Preprocessor::onForListIterSourceEnd(unsigned int arg1)
        {
            Action t;
            t.initUint(ACTION_ONFORLISTITERSOURCEEND, m_stateInterface, arg1);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onForListIterSourceEnd(arg1);
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onForListIterSourceEnd

// @f4 0x141a58420
namespace ns_hkbInternal_hks_Preprocessor_onForListIterSourceStart {
struct Token30 {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct Obj {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    Obj* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Token30* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Token30 tok);

void target(Prep* self) {
    Token30 tok;
    tok.val10 = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x26, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onForListIterSourceStart

// @f4 0x141a58490
namespace ns_hkbInternal_hks_Preprocessor_onForListIterator {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        class InternString;
        class CompilerStateInterface;

        class CompilerParseAcceptor
        {
        public:
            virtual ~CompilerParseAcceptor();
        virtual void Slot001();
        virtual void Slot002();
        virtual void Slot003();
        virtual void Slot004();
        virtual void Slot005();
        virtual void Slot006();
        virtual void Slot007();
        virtual void Slot008();
        virtual void Slot009();
        virtual void Slot010();
        virtual void Slot011();
        virtual void Slot012();
        virtual void Slot013();
        virtual void Slot014();
        virtual void Slot015();
        virtual void Slot016();
        virtual void Slot017();
        virtual void Slot018();
        virtual void Slot019();
        virtual void Slot020();
        virtual void Slot021();
        virtual void Slot022();
        virtual void Slot023();
        virtual void Slot024();
        virtual void Slot025();
        virtual void Slot026();
        virtual void Slot027();
        virtual void Slot028();
        virtual void Slot029();
        virtual void Slot030();
        virtual void Slot031();
        virtual void Slot032();
        virtual void Slot033();
        virtual void Slot034();
        virtual void Slot035();
        virtual void Slot036();
        virtual void Slot037();
            virtual void onForListIterator(InternString* arg1);
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONFORLISTITERATOR = 0x25
            };

            struct Action
            {
                Action() : m_flags(0x400024) {}

                void initString(ActionType type, CompilerStateInterface* stateInterface, InternString* str);

                uint64_t m_type;
                uint64_t m_data;
                uint32_t m_flags;
                uint32_t unk14;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
            };

            virtual void onForListIterator(InternString* arg1);

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a58490
        void Preprocessor::onForListIterator(InternString* arg1)
        {
            Action t;
            t.initString(ACTION_ONFORLISTITERATOR, m_stateInterface, arg1);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onForListIterator(arg1);
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onForListIterator

// @f4 0x141a58520
namespace ns_hkbInternal_hks_Preprocessor_onForListIteratorTyped {
namespace hkbInternal { namespace hks {

class InternString;
struct CompilerToken
{
    uint32_t a;
    uint32_t a2;
    uint64_t b;
    CompilerToken() : a(0x400024) {}
};

class CompilerStateInterface
{
public:
    virtual void v0();
};

class CompilerParseAcceptor
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void onForListIteratorTyped(InternString* arg1, InternString* arg2);
};

class Preprocessor : public CompilerParseAcceptor
{
public:
    enum ActionType { ACTION_NONE };

    struct Action
    {
        void initStringString(ActionType type, CompilerStateInterface* stateInterface, InternString* arg1, InternString* arg2);

        ActionType m_type;
        uint32_t m_currentLine;
        uint32_t m_lastLine;
        CompilerToken m_token;
        char m_pad[0x30 - 0x20];
    };

protected:
    int onIncomingAction(Action action);
public:
    virtual void onForListIteratorTyped(InternString* arg1, InternString* arg2);

    void* m_state;
    CompilerStateInterface* m_stateInterface;
    CompilerParseAcceptor* m_nextAcceptor;
};

} }

// src: PC_PDB_2019 0x141a58520
void hkbInternal::hks::Preprocessor::onForListIteratorTyped(InternString* arg1, InternString* arg2)
{
    Action t;
    t.initStringString((ActionType)0x8e, m_stateInterface, arg1, arg2);
    if (onIncomingAction(t))
        m_nextAcceptor->onForListIteratorTyped(arg1, arg2);
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onForListIteratorTyped

// @f4 0x141a585c0
namespace ns_hkbInternal_hks_Preprocessor_onForListIteratorsEnd {
struct Token30 {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct Obj {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    Obj* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Token30* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Token30 tok);

void target(Prep* self) {
    Token30 tok;
    tok.val10 = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x24, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onForListIteratorsEnd

// @f4 0x141a58630
namespace ns_hkbInternal_hks_Preprocessor_onForListIteratorsStart {
struct Token30 {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct Obj {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    Obj* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Token30* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Token30 tok);

void target(Prep* self) {
    Token30 tok;
    tok.val10 = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x23, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onForListIteratorsStart

// @f4 0x141a586a0
namespace ns_hkbInternal_hks_Preprocessor_onForListStart {
struct Token30 {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct Obj {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    Obj* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Token30* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Token30 tok);

void target(Prep* self) {
    Token30 tok;
    tok.val10 = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x21, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onForListStart

// @f4 0x141a58710
namespace ns_hkbInternal_hks_Preprocessor_onForNumericDefaultStep {
struct Token30 {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct Obj {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    Obj* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Token30* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Token30 tok);

void target(Prep* self) {
    Token30 tok;
    tok.val10 = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x20, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onForNumericDefaultStep

// @f4 0x141a58780
namespace ns_hkbInternal_hks_Preprocessor_onForNumericEnd {
struct Token30 {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct Obj {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    Obj* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Token30* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Token30 tok);

void target(Prep* self) {
    Token30 tok;
    tok.val10 = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x18, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onForNumericEnd

// @f4 0x141a587f0
namespace ns_hkbInternal_hks_Preprocessor_onForNumericInitValueEnd {
struct Token30 {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct Obj {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    Obj* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Token30* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Token30 tok);

void target(Prep* self) {
    Token30 tok;
    tok.val10 = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x1b, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onForNumericInitValueEnd

// @f4 0x141a58860
namespace ns_hkbInternal_hks_Preprocessor_onForNumericInitValueStart {
struct Token30 {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct Obj {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    Obj* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Token30* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Token30 tok);

void target(Prep* self) {
    Token30 tok;
    tok.val10 = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x1a, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onForNumericInitValueStart

// @f4 0x141a588d0
namespace ns_hkbInternal_hks_Preprocessor_onForNumericIterator {
namespace hkbInternal {
namespace hks {

class InternString;

class CompilerParseAcceptor {
public:
    virtual void pre00() = 0;
    virtual void pre01() = 0;
    virtual void pre02() = 0;
    virtual void pre03() = 0;
    virtual void pre04() = 0;
    virtual void pre05() = 0;
    virtual void pre06() = 0;
    virtual void pre07() = 0;
    virtual void pre08() = 0;
    virtual void pre09() = 0;
    virtual void pre10() = 0;
    virtual void pre11() = 0;
    virtual void pre12() = 0;
    virtual void pre13() = 0;
    virtual void pre14() = 0;
    virtual void pre15() = 0;
    virtual void pre16() = 0;
    virtual void pre17() = 0;
    virtual void pre18() = 0;
    virtual void pre19() = 0;
    virtual void pre20() = 0;
    virtual void pre21() = 0;
    virtual void pre22() = 0;
    virtual void pre23() = 0;
    virtual void pre24() = 0;
    virtual void pre25() = 0;
    virtual void onForNumericIterator(InternString* arg1) = 0;
};

class Preprocessor : public CompilerParseAcceptor {
public:
    struct CompilerToken {
        int m_id;
        union {
            float m_number;
            void* m_string;
            unsigned __int64 m_literalInt;
        } u;
    };

    struct ActionArgs {
        union {
            struct { int arg1; } ArgBool;
            struct { unsigned int arg1; } ArgUint;
            struct { void* arg1; } ArgString;
            struct { void* arg1; void* arg2; } ArgStringString;
            struct { unsigned __int64 arg1; int arg2; } ArgUint64Tid;
        };
    };

    struct Action {
        int m_type;
        unsigned int m_currentLine;
        unsigned int m_lastLine;
        CompilerToken m_token;
        ActionArgs m_args;
    };
    struct __declspec(align(16)) AlignedAction {
        __m128 m_vec[3];
    };

    void* m_state;
    void* m_stateInterface;
    CompilerParseAcceptor* m_nextAcceptor;

    virtual void onForNumericIterator(InternString* arg1);
};

extern "C" {
void hkbInternal_hks_Preprocessor_Action_initString(void* action, int kind, void* state, void* name);
int hkbInternal_hks_Preprocessor_onIncomingAction(void* self, void* action);
}

void Preprocessor::onForNumericIterator(InternString* arg1) // src: PC_PDB_2019 0x141a588d0
{
    Action t;
    AlignedAction e;
    t.m_token.m_id = 0x400024;
    hkbInternal_hks_Preprocessor_Action_initString(&t, 0x19, m_stateInterface, arg1);
    // Copy the dispatch action into the callback's action object.
    const __m128 __unaligned* src = (const __m128 __unaligned*)&t;
    e.m_vec[0] = src[0];
    e.m_vec[1] = src[1];
    e.m_vec[2] = src[2];
    if (hkbInternal_hks_Preprocessor_onIncomingAction(this, &e) != 0)
        m_nextAcceptor->onForNumericIterator(arg1);
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_Preprocessor_onForNumericIterator

// @f4 0x141a58960
namespace ns_hkbInternal_hks_Preprocessor_onForNumericIteratorTyped {
struct LocalData
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t flags;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct TargetObject;

struct TargetVTable
{
    void* unk000[0x87];
    uint32_t (*unk438)(TargetObject* self, void* arg2, void* arg3);
};

struct TargetObject
{
    TargetVTable* vtable;
};

struct Context
{
    uint64_t unk00;
    uint64_t unk08;
    void* source;
    TargetObject* target;
};

void hkbInternal_hks_Preprocessor_Action_initStringString(LocalData* data, uint32_t code, void* source, void* arg2, void* arg3);
uint32_t hkbInternal_hks_Preprocessor_onIncomingAction(Context* context, LocalData data);

uint32_t hkbInternal_hks_Preprocessor_onForNumericIteratorTyped(Context* context, void* arg2, void* arg3)
{
    LocalData data;
    data.flags = 0x400024;
    hkbInternal_hks_Preprocessor_Action_initStringString(&data, 0x8d, context->source, arg2, arg3);

    uint32_t status = hkbInternal_hks_Preprocessor_onIncomingAction(context, data);
    if (status != 0)
    {
        TargetObject* target = context->target;
        status = target->vtable->unk438(target, arg2, arg3);
    }
    return status;
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onForNumericIteratorTyped

// @f4 0x141a58a00
namespace ns_hkbInternal_hks_Preprocessor_onForNumericLimitValueEnd {
struct Token30 {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct Obj {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    Obj* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Token30* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Token30 tok);

void target(Prep* self) {
    Token30 tok;
    tok.val10 = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x1d, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onForNumericLimitValueEnd

// @f4 0x141a58a70
namespace ns_hkbInternal_hks_Preprocessor_onForNumericLimitValueStart {
struct Token30 {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct Obj {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    Obj* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Token30* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Token30 tok);

void target(Prep* self) {
    Token30 tok;
    tok.val10 = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x1c, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onForNumericLimitValueStart

// @f4 0x141a58ae0
namespace ns_hkbInternal_hks_Preprocessor_onForNumericStart {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        class InternString;
        class CompilerStateInterface;

        class CompilerParseAcceptor
        {
        public:
            virtual ~CompilerParseAcceptor();
        virtual void Slot001();
        virtual void Slot002();
        virtual void Slot003();
        virtual void Slot004();
        virtual void Slot005();
        virtual void Slot006();
        virtual void Slot007();
        virtual void Slot008();
        virtual void Slot009();
        virtual void Slot010();
        virtual void Slot011();
        virtual void Slot012();
        virtual void Slot013();
        virtual void Slot014();
        virtual void Slot015();
        virtual void Slot016();
        virtual void Slot017();
        virtual void Slot018();
        virtual void Slot019();
        virtual void Slot020();
        virtual void Slot021();
        virtual void Slot022();
        virtual void Slot023();
            virtual void onForNumericStart(unsigned int arg1);
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONFORNUMERICSTART = 0x17
            };

            struct Action
            {
                Action() : m_flags(0x400024) {}

                void initUint(ActionType type, CompilerStateInterface* stateInterface, unsigned int value);

                uint64_t m_type;
                uint64_t m_data;
                uint32_t m_flags;
                uint32_t unk14;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
            };

            virtual void onForNumericStart(unsigned int arg1);

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a58ae0
        void Preprocessor::onForNumericStart(unsigned int arg1)
        {
            Action t;
            t.initUint(ACTION_ONFORNUMERICSTART, m_stateInterface, arg1);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onForNumericStart(arg1);
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onForNumericStart

// @f4 0x141a58b60
namespace ns_hkbInternal_hks_Preprocessor_onForNumericStepValueEnd {
struct Token30 {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct Obj {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    Obj* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Token30* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Token30 tok);

void target(Prep* self) {
    Token30 tok;
    tok.val10 = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x1f, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onForNumericStepValueEnd

// @f4 0x141a58bd0
namespace ns_hkbInternal_hks_Preprocessor_onForNumericStepValueStart {
struct Token30 {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct Obj {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    Obj* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Token30* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Token30 tok);

void target(Prep* self) {
    Token30 tok;
    tok.val10 = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x1e, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onForNumericStepValueStart

// @f4 0x141a58c40
namespace ns_hkbInternal_hks_Preprocessor_onForStart {
struct Token30 {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct Obj {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    Obj* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Token30* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Token30 tok);

void target(Prep* self) {
    Token30 tok;
    tok.val10 = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x12, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onForStart

// @f4 0x141a58cb0
namespace ns_hkbInternal_hks_Preprocessor_onFunctionArglistEmpty {
struct Token30 {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct Obj {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void v_pad_47() {}
    virtual void v_pad_48() {}
    virtual void v_pad_49() {}
    virtual void v_pad_50() {}
    virtual void v_pad_51() {}
    virtual void v_pad_52() {}
    virtual void v_pad_53() {}
    virtual void v_pad_54() {}
    virtual void v_pad_55() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    Obj* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Token30* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Token30 tok);

void target(Prep* self) {
    Token30 tok;
    tok.val10 = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x37, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onFunctionArglistEmpty

// @f4 0x141a58d20
namespace ns_hkbInternal_hks_Preprocessor_onFunctionArglistEnd {
struct Token30 {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct Obj {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void v_pad_47() {}
    virtual void v_pad_48() {}
    virtual void v_pad_49() {}
    virtual void v_pad_50() {}
    virtual void v_pad_51() {}
    virtual void v_pad_52() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    Obj* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Token30* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Token30 tok);

void target(Prep* self) {
    Token30 tok;
    tok.val10 = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x34, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onFunctionArglistEnd

// @f4 0x141a58d90
namespace ns_hkbInternal_hks_Preprocessor_onFunctionArglistStart {
struct Token30 {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct Obj {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void v_pad_47() {}
    virtual void v_pad_48() {}
    virtual void v_pad_49() {}
    virtual void v_pad_50() {}
    virtual void v_pad_51() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    Obj* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Token30* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Token30 tok);

void target(Prep* self) {
    Token30 tok;
    tok.val10 = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x33, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onFunctionArglistStart

// @f4 0x141a58e00
namespace ns_hkbInternal_hks_Preprocessor_onFunctionArgumentsEmpty {
struct Token30 {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct Obj {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void v_pad_47() {}
    virtual void v_pad_48() {}
    virtual void v_pad_49() {}
    virtual void v_pad_50() {}
    virtual void v_pad_51() {}
    virtual void v_pad_52() {}
    virtual void v_pad_53() {}
    virtual void v_pad_54() {}
    virtual void v_pad_55() {}
    virtual void v_pad_56() {}
    virtual void v_pad_57() {}
    virtual void v_pad_58() {}
    virtual void v_pad_59() {}
    virtual void v_pad_60() {}
    virtual void v_pad_61() {}
    virtual void v_pad_62() {}
    virtual void v_pad_63() {}
    virtual void v_pad_64() {}
    virtual void v_pad_65() {}
    virtual void v_pad_66() {}
    virtual void v_pad_67() {}
    virtual void v_pad_68() {}
    virtual void v_pad_69() {}
    virtual void v_pad_70() {}
    virtual void v_pad_71() {}
    virtual void v_pad_72() {}
    virtual void v_pad_73() {}
    virtual void v_pad_74() {}
    virtual void v_pad_75() {}
    virtual void v_pad_76() {}
    virtual void v_pad_77() {}
    virtual void v_pad_78() {}
    virtual void v_pad_79() {}
    virtual void v_pad_80() {}
    virtual void v_pad_81() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    Obj* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Token30* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Token30 tok);

void target(Prep* self) {
    Token30 tok;
    tok.val10 = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x51, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onFunctionArgumentsEmpty

// @f4 0x141a58e70
namespace ns_hkbInternal_hks_Preprocessor_onFunctionArgumentsEnd {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        class InternString;
        class CompilerStateInterface;

        class CompilerParseAcceptor
        {
        public:
            virtual ~CompilerParseAcceptor();
        virtual void Slot001();
        virtual void Slot002();
        virtual void Slot003();
        virtual void Slot004();
        virtual void Slot005();
        virtual void Slot006();
        virtual void Slot007();
        virtual void Slot008();
        virtual void Slot009();
        virtual void Slot010();
        virtual void Slot011();
        virtual void Slot012();
        virtual void Slot013();
        virtual void Slot014();
        virtual void Slot015();
        virtual void Slot016();
        virtual void Slot017();
        virtual void Slot018();
        virtual void Slot019();
        virtual void Slot020();
        virtual void Slot021();
        virtual void Slot022();
        virtual void Slot023();
        virtual void Slot024();
        virtual void Slot025();
        virtual void Slot026();
        virtual void Slot027();
        virtual void Slot028();
        virtual void Slot029();
        virtual void Slot030();
        virtual void Slot031();
        virtual void Slot032();
        virtual void Slot033();
        virtual void Slot034();
        virtual void Slot035();
        virtual void Slot036();
        virtual void Slot037();
        virtual void Slot038();
        virtual void Slot039();
        virtual void Slot040();
        virtual void Slot041();
        virtual void Slot042();
        virtual void Slot043();
        virtual void Slot044();
        virtual void Slot045();
        virtual void Slot046();
        virtual void Slot047();
        virtual void Slot048();
        virtual void Slot049();
        virtual void Slot050();
        virtual void Slot051();
        virtual void Slot052();
        virtual void Slot053();
        virtual void Slot054();
        virtual void Slot055();
        virtual void Slot056();
        virtual void Slot057();
        virtual void Slot058();
        virtual void Slot059();
        virtual void Slot060();
        virtual void Slot061();
        virtual void Slot062();
        virtual void Slot063();
        virtual void Slot064();
        virtual void Slot065();
        virtual void Slot066();
        virtual void Slot067();
        virtual void Slot068();
        virtual void Slot069();
        virtual void Slot070();
        virtual void Slot071();
        virtual void Slot072();
        virtual void Slot073();
        virtual void Slot074();
        virtual void Slot075();
        virtual void Slot076();
        virtual void Slot077();
        virtual void Slot078();
        virtual void Slot079();
        virtual void Slot080();
            virtual void onFunctionArgumentsEnd(unsigned int arg1);
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONFUNCTIONARGUMENTSEND = 0x50
            };

            struct Action
            {
                Action() : m_flags(0x400024) {}

                void initUint(ActionType type, CompilerStateInterface* stateInterface, unsigned int value);

                uint64_t m_type;
                uint64_t m_data;
                uint32_t m_flags;
                uint32_t unk14;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
            };

            virtual void onFunctionArgumentsEnd(unsigned int arg1);

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a58e70
        void Preprocessor::onFunctionArgumentsEnd(unsigned int arg1)
        {
            Action t;
            t.initUint(ACTION_ONFUNCTIONARGUMENTSEND, m_stateInterface, arg1);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onFunctionArgumentsEnd(arg1);
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onFunctionArgumentsEnd

// @f4 0x141a58ef0
namespace ns_hkbInternal_hks_Preprocessor_onFunctionArgumentsListEnd {
struct Token30 {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct Obj {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void v_pad_47() {}
    virtual void v_pad_48() {}
    virtual void v_pad_49() {}
    virtual void v_pad_50() {}
    virtual void v_pad_51() {}
    virtual void v_pad_52() {}
    virtual void v_pad_53() {}
    virtual void v_pad_54() {}
    virtual void v_pad_55() {}
    virtual void v_pad_56() {}
    virtual void v_pad_57() {}
    virtual void v_pad_58() {}
    virtual void v_pad_59() {}
    virtual void v_pad_60() {}
    virtual void v_pad_61() {}
    virtual void v_pad_62() {}
    virtual void v_pad_63() {}
    virtual void v_pad_64() {}
    virtual void v_pad_65() {}
    virtual void v_pad_66() {}
    virtual void v_pad_67() {}
    virtual void v_pad_68() {}
    virtual void v_pad_69() {}
    virtual void v_pad_70() {}
    virtual void v_pad_71() {}
    virtual void v_pad_72() {}
    virtual void v_pad_73() {}
    virtual void v_pad_74() {}
    virtual void v_pad_75() {}
    virtual void v_pad_76() {}
    virtual void v_pad_77() {}
    virtual void v_pad_78() {}
    virtual void v_pad_79() {}
    virtual void v_pad_80() {}
    virtual void v_pad_81() {}
    virtual void v_pad_82() {}
    virtual void v_pad_83() {}
    virtual void v_pad_84() {}
    virtual void v_pad_85() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    Obj* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Token30* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Token30 tok);

void target(Prep* self) {
    Token30 tok;
    tok.val10 = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x55, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onFunctionArgumentsListEnd

// @f4 0x141a58f60
namespace ns_hkbInternal_hks_Preprocessor_onFunctionArgumentsListStart {
struct Token30 {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct Obj {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void v_pad_47() {}
    virtual void v_pad_48() {}
    virtual void v_pad_49() {}
    virtual void v_pad_50() {}
    virtual void v_pad_51() {}
    virtual void v_pad_52() {}
    virtual void v_pad_53() {}
    virtual void v_pad_54() {}
    virtual void v_pad_55() {}
    virtual void v_pad_56() {}
    virtual void v_pad_57() {}
    virtual void v_pad_58() {}
    virtual void v_pad_59() {}
    virtual void v_pad_60() {}
    virtual void v_pad_61() {}
    virtual void v_pad_62() {}
    virtual void v_pad_63() {}
    virtual void v_pad_64() {}
    virtual void v_pad_65() {}
    virtual void v_pad_66() {}
    virtual void v_pad_67() {}
    virtual void v_pad_68() {}
    virtual void v_pad_69() {}
    virtual void v_pad_70() {}
    virtual void v_pad_71() {}
    virtual void v_pad_72() {}
    virtual void v_pad_73() {}
    virtual void v_pad_74() {}
    virtual void v_pad_75() {}
    virtual void v_pad_76() {}
    virtual void v_pad_77() {}
    virtual void v_pad_78() {}
    virtual void v_pad_79() {}
    virtual void v_pad_80() {}
    virtual void v_pad_81() {}
    virtual void v_pad_82() {}
    virtual void v_pad_83() {}
    virtual void v_pad_84() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    Obj* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Token30* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Token30 tok);

void target(Prep* self) {
    Token30 tok;
    tok.val10 = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x54, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onFunctionArgumentsListStart

// @f4 0x141a58fd0
namespace ns_hkbInternal_hks_Preprocessor_onFunctionArgumentsLiteral {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        class InternString;
        class CompilerStateInterface;

        class CompilerParseAcceptor
        {
        public:
            virtual ~CompilerParseAcceptor();
        virtual void Slot001();
        virtual void Slot002();
        virtual void Slot003();
        virtual void Slot004();
        virtual void Slot005();
        virtual void Slot006();
        virtual void Slot007();
        virtual void Slot008();
        virtual void Slot009();
        virtual void Slot010();
        virtual void Slot011();
        virtual void Slot012();
        virtual void Slot013();
        virtual void Slot014();
        virtual void Slot015();
        virtual void Slot016();
        virtual void Slot017();
        virtual void Slot018();
        virtual void Slot019();
        virtual void Slot020();
        virtual void Slot021();
        virtual void Slot022();
        virtual void Slot023();
        virtual void Slot024();
        virtual void Slot025();
        virtual void Slot026();
        virtual void Slot027();
        virtual void Slot028();
        virtual void Slot029();
        virtual void Slot030();
        virtual void Slot031();
        virtual void Slot032();
        virtual void Slot033();
        virtual void Slot034();
        virtual void Slot035();
        virtual void Slot036();
        virtual void Slot037();
        virtual void Slot038();
        virtual void Slot039();
        virtual void Slot040();
        virtual void Slot041();
        virtual void Slot042();
        virtual void Slot043();
        virtual void Slot044();
        virtual void Slot045();
        virtual void Slot046();
        virtual void Slot047();
        virtual void Slot048();
        virtual void Slot049();
        virtual void Slot050();
        virtual void Slot051();
        virtual void Slot052();
        virtual void Slot053();
        virtual void Slot054();
        virtual void Slot055();
        virtual void Slot056();
        virtual void Slot057();
        virtual void Slot058();
        virtual void Slot059();
        virtual void Slot060();
        virtual void Slot061();
        virtual void Slot062();
        virtual void Slot063();
        virtual void Slot064();
        virtual void Slot065();
        virtual void Slot066();
        virtual void Slot067();
        virtual void Slot068();
        virtual void Slot069();
        virtual void Slot070();
        virtual void Slot071();
        virtual void Slot072();
        virtual void Slot073();
        virtual void Slot074();
        virtual void Slot075();
        virtual void Slot076();
        virtual void Slot077();
        virtual void Slot078();
        virtual void Slot079();
        virtual void Slot080();
        virtual void Slot081();
        virtual void Slot082();
        virtual void Slot083();
            virtual void onFunctionArgumentsLiteral(InternString* arg1);
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONFUNCTIONARGUMENTSLITERAL = 0x53
            };

            struct Action
            {
                Action() : m_flags(0x400024) {}

                void initString(ActionType type, CompilerStateInterface* stateInterface, InternString* str);

                uint64_t m_type;
                uint64_t m_data;
                uint32_t m_flags;
                uint32_t unk14;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
            };

            virtual void onFunctionArgumentsLiteral(InternString* arg1);

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a58fd0
        void Preprocessor::onFunctionArgumentsLiteral(InternString* arg1)
        {
            Action t;
            t.initString(ACTION_ONFUNCTIONARGUMENTSLITERAL, m_stateInterface, arg1);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onFunctionArgumentsLiteral(arg1);
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onFunctionArgumentsLiteral
