// Functions of Havok/behavior/script/hkbScriptInternal in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>
#include <intrin.h>
#include <emmintrin.h>
#include <math.h>

// @f4 0x141a55450
namespace ns_hkbInternal_hks_Visitor_Node_insert {
struct TreeNode
{
    uint64_t key;
    TreeNode* left;
    TreeNode* right;
};

struct TreeRoot
{
    uint64_t key;
    TreeNode* left;
    TreeNode* right;
};

void hkbInternal_hks_Visitor_Node_insert(TreeRoot* root, TreeNode* node)
{
    uint64_t nodeKey = node->key;
    TreeNode* current = (TreeNode*)root;

    for (;;)
    {
        uint64_t currentKey = current->key;
        if (nodeKey < currentKey)
        {
            TreeNode* left = current->left;
            if (left == 0)
            {
                current->left = node;
                return;
            }
            current = left;
        }
        else if (nodeKey > currentKey)
        {
            TreeNode* right = current->right;
            if (right == 0)
            {
                current->right = node;
                return;
            }
            current = right;
        }
        else
        {
            return;
        }
    }
}
}   // namespace ns_hkbInternal_hks_Visitor_Node_insert

// @f4 0x141a55490
namespace ns_hkbInternal_hks_StringTable_insert {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct InternString;

struct StringTable
{
    InternString** data;
    uint8_t unknown008[4];
    uint32_t mask;
    uint8_t unknown010[8];
};

void hkbInternal_hks_StringTable_insert(StringTable* object, InternString* datum, const uint32_t hash)
{
    uint32_t index = hash;
    while (object->data[index & object->mask] != 0)
        ++index;
    object->data[index & object->mask] = datum;
}
}   // namespace ns_hkbInternal_hks_StringTable_insert

// @f4 0x141a554d0
namespace ns_hkbInternal_hks_StructInst_insert {
namespace hkbInternal {

struct lua_State;
namespace hks { class InternString; class HashTable; class GenericChunkHeader; class StructSlot; }

union HksValue { hks::InternString* str; void* ptr; unsigned long long raw; };
struct HksObject { unsigned int t; HksValue v; };

namespace hks {

class StructSlot {
public:
    InternString* m_name;
    unsigned short m_protoIndex;
    unsigned char m_type;
    unsigned char pad0b[6];
    unsigned char m_slotIndex;
    unsigned char pad12[6];
};

class StructProto {
public:
    unsigned long long m_numSlots;
    unsigned char pad[0x18];
    StructSlot m_slots[1];
};

class ChunkHeader { public: unsigned char pad[0x10]; };

class StructInst : public ChunkHeader {
public:
    void insert(lua_State* s, const HksObject* key, const HksObject* value);

    unsigned char pad10[8];
    StructProto* m_proto;
    unsigned char m_slotStorage[0x100];
};

class HashTable {
public:
    void insertString(lua_State* s, InternString* key, const HksObject* value);
    void tableInsert(lua_State* s, const HksObject* key, const HksObject* value);
};

class GarbageCollector {
public:
    unsigned char pad[0x60];
    int m_state;
    void writeBarrier(const GenericChunkHeader* header, const HksObject* value);
};

namespace StructUtil {
void throwTypeError(lua_State* s, const StructSlot* slot, const HksObject* value, const char* fmt, ...);
}

}

struct lua_State {
    unsigned char pad[0x10];
    hks::GarbageCollector* m_global;
};

namespace hks {

extern const char string_1744[];
extern "C" HashTable* hkbInternal_hks_StructInst_ensureBackTableForStringInsert(StructInst* self, lua_State* s, unsigned a, unsigned b, InternString* key);
extern "C" HashTable* hkbInternal_hks_StructInst_ensureBackTableForInsert(StructInst* self, lua_State* s, unsigned a, unsigned b, const HksObject* key);
extern "C" void hkbInternal_hks_HashTable_insertString(HashTable* table, lua_State* s, InternString* key, const HksObject* value);
extern "C" void hkbInternal_hks_HashTable_tableInsert(HashTable* table, lua_State* s, const HksObject* key, const HksObject* value);
extern "C" void hkbInternal_hks_StructUtil_throwTypeError_hkbScriptInternal_2(lua_State* s, const StructSlot* slot, const HksObject* value, const char* fmt, ...);
extern "C" void hkbInternal_hks_GarbageCollector_writeBarrier(GarbageCollector* gc, const GenericChunkHeader* header, const HksObject* value);

class ObjHeader { public: unsigned char pad[0x14]; unsigned short m_protoIndex; };
class ObjRef { public: unsigned char pad[0x18]; ObjHeader* m_header; };

// src: PC_PDB_2019 0x141a554d0
void StructInst::insert(lua_State* s, const HksObject* key, const HksObject* value)
{
    if ((key->t & 0xf) == 4) {
        StructProto* proto = m_proto;
        InternString* str = key->v.str;
        const StructSlot* slot = 0;
        for (unsigned long long i = 0; i < proto->m_numSlots; ++i) {
            if (proto->m_slots[i].m_name == str) {
                slot = &proto->m_slots[i];
                break;
            }
        }
        if (!slot) {
            HashTable* table = hkbInternal_hks_StructInst_ensureBackTableForStringInsert(this, s, 0, 1, str);
            hkbInternal_hks_HashTable_insertString(table, s, str, value);
            return;
        }
        unsigned int valueType = value->t & 0xf;
        if (valueType != 0 && slot->m_type != 0) {
            if (valueType != slot->m_type
                || (slot->m_type == 12 && ((ObjRef*)value->v.ptr)->m_header->m_protoIndex != slot->m_protoIndex))
                hkbInternal_hks_StructUtil_throwTypeError_hkbScriptInternal_2(s, slot, value, string_1744);
        }
        unsigned int idx = slot->m_slotIndex;
        unsigned char* typeBase = (unsigned char*)this + (idx & 7);
        typeBase[(idx & ~7ull) * 8 + 0x10] = (unsigned char)(value->t & 0xf);
        *(void**)((unsigned char*)this + 0x10 + (unsigned long long)slot->m_slotIndex * 8) = value->v.ptr;
        GarbageCollector* gc = (GarbageCollector*)((unsigned char*)s->m_global + 0x58);
        if (gc->m_state == 1)
            hkbInternal_hks_GarbageCollector_writeBarrier(gc, (const GenericChunkHeader*)this, value);
    } else {
        HashTable* table = hkbInternal_hks_StructInst_ensureBackTableForInsert(this, s, 0, 1, key);
        hkbInternal_hks_HashTable_tableInsert(table, s, key, value);
    }
}

}
}
}   // namespace ns_hkbInternal_hks_StructInst_insert

// @f4 0x141a55640
namespace ns_hkbInternal_hks_StructInst_insertNumber {
void* hkbInternal_hks_StructInst_ensureBackTableForNumberInsert(void* self, void* a, uint32_t b, uint32_t c, float d);
void hkbInternal_hks_HashTable_insertNumber(void* result, void* a, float b, void* c);

void hkbInternal_hks_StructInst_insertNumber(void* self, void* a, float b, void* c)
{
    void* result = hkbInternal_hks_StructInst_ensureBackTableForNumberInsert(self, a, 0, 0, b);
    hkbInternal_hks_HashTable_insertNumber(result, a, b, c);
}
}   // namespace ns_hkbInternal_hks_StructInst_insertNumber

// @f4 0x141a55690
namespace ns_hkbInternal_hks_StructInst_insertString {
namespace hkbInternal
{
struct lua_State;
struct HksObject;
namespace hks
{
class GenericChunkHeader;
class InternString;
class StructSlot;
struct HashTable;
class GarbageCollector;
namespace StructUtil {}
class StructInst;
}
}

namespace hkbInternal
{
namespace hks
{
struct HksGlobal;
}
struct HksObject
{
    uint32_t t;
    uint8_t pad04[4];
    uint64_t v;
};
struct lua_State
{
    uint8_t pad[0x10];
    hks::HksGlobal* m_global;
};
}

namespace hkbInternal
{
namespace hks
{
struct HashTable
{
    uint64_t count;
    uint8_t pad08[0x18];
    struct Entry
    {
        InternString* key;
        uint8_t pad[0x10];
    } entries[1];

    void insertString(lua_State* s, InternString* key, HksObject const* value);
};

class StructSlot
{
public:
    void* key;
    uint16_t typeCode;
    uint8_t type;
    uint8_t pad0b[6];
    uint8_t slotIndex;
};

struct TypeInfo
{
    uint8_t pad[0x14];
    uint16_t code;
};

class GarbageCollector
{
public:
    uint8_t pad[0x60];
    uint32_t flag;

    void writeBarrier(GenericChunkHeader const* source, HksObject const* value);
};

struct HksGlobal
{
    uint8_t pad[0x58];
    GarbageCollector collector;
};

namespace StructUtil
{
void throwTypeError(lua_State* s, StructSlot const* slot, HksObject const* value, char const* message, ...);
}

class StructInst
{
public:
    uint8_t pad[0x10];
    uint64_t slots[1];

    HashTable* ensureBackTableForStringInsert(lua_State* s, uint32_t a, uint32_t b, InternString* key);
    void insertString(lua_State* s, InternString* key, HksObject const* value);
};
}
}

// src: PC_PDB_2019 0x141a55690
void hkbInternal::hks::StructInst::insertString(hkbInternal::lua_State* s, hkbInternal::hks::InternString* key, hkbInternal::HksObject const* value)
{
    HashTable* table = *(HashTable**)((uint8_t*)this + 0x18);
    uint64_t count = table->count;
    uint64_t index = 0;

    if (count)
    {
        do
        {
            if (table->entries[index].key == key)
                goto found;
            ++index;
        } while (index < count);
    }

notfound:
    {
        HashTable* back = ensureBackTableForStringInsert(s, 0, 1, key);
        back->insertString(s, key, value);
        return;
    }

found:
    StructSlot* slot = (StructSlot*)&table->entries[index];
    if (!slot)
        goto notfound;

    uint32_t valueType = *(uint32_t*)value & 0xf;
    if (valueType)
    {
        uint8_t slotType = slot->type;
        if (slotType)
        {
            if (valueType != slotType)
            {
                err:
                StructUtil::throwTypeError(s, slot, value, "Type check failed:");
                goto after;
            }
            if (slotType == 0xc)
            {
                uint64_t data = *(uint64_t*)((uint8_t*)value + 8);
                TypeInfo* info = *(TypeInfo**)((uint8_t*)data + 0x18);
                if (info->code != slot->typeCode)
                    goto err;
            }
        }
    }
after:

    uint32_t slotIndex = slot->slotIndex;
    uint64_t low = slotIndex & 7;
    uint64_t high = slotIndex & 0xfffffffffffffff8ULL;
    *(uint8_t*)((uint8_t*)this + 0x10 + high * 8 + low) = (uint8_t)(value->t & 0xf);
    *(uint64_t*)((uint8_t*)this + 0x10 + (uint64_t)slot->slotIndex * 8) = value->v;

    GarbageCollector* collector = (GarbageCollector*)((uint8_t*)s->m_global + 0x58);
    if (collector->flag == 1)
        collector->writeBarrier((GenericChunkHeader const*)this, value);
}
}   // namespace ns_hkbInternal_hks_StructInst_insertString

// @f4 0x141a557c0
namespace ns_hkbInternal_hks_StringTable_intern {
namespace hks {

struct lua_State;

extern "C" {
void* __fastcall hkbInternal_hks_StringTable_internHashed(void* st, lua_State* s, const char* str, size_t len, uint32_t hash);
}

static __forceinline uint32_t rot32(uint32_t x, uint32_t k) {
    return (x << k) | (x >> (32 - k));
}

static __forceinline uint32_t stringHash_inline(const char* str, size_t len) {
    uint32_t a, b, c;
    a = b = c = 0x6b6f7265u + static_cast<uint32_t>(len);
    size_t n = (len < 31) ? len : 31;

    if (n > 12) {
        a += reinterpret_cast<const uint32_t*>(str)[0];
        b += reinterpret_cast<const uint32_t*>(str)[1];
        c += reinterpret_cast<const uint32_t*>(str)[2];
        a -= c; a ^= rot32(c, 4);  c += b;
        b -= a; b ^= rot32(a, 6);  a += c;
        c -= b; c ^= rot32(b, 8);  b += a;
        a -= c; a ^= rot32(c, 16); c += b;
        b -= a; b ^= rot32(a, 19); a += c;
        c -= b; c ^= rot32(b, 4);  b += a;
        n -= 12;
        str += 12;
    }
    if (n > 12) {
        a += reinterpret_cast<const uint32_t*>(str)[0];
        b += reinterpret_cast<const uint32_t*>(str)[1];
        c += reinterpret_cast<const uint32_t*>(str)[2];
        a -= c; a ^= rot32(c, 4);  c += b;
        b -= a; b ^= rot32(a, 6);  a += c;
        c -= b; c ^= rot32(b, 8);  b += a;
        a -= c; a ^= rot32(c, 16); c += b;
        b -= a; b ^= rot32(a, 19); a += c;
        c -= b; c ^= rot32(b, 4);  b += a;
        n -= 12;
        str += 12;
    }

    const uint8_t* k8 = reinterpret_cast<const uint8_t*>(str);
    const uint32_t* k = reinterpret_cast<const uint32_t*>(str);
    switch (n) {
        case 12: c += k[2]; b += k[1]; a += k[0]; break;
        case 11: c += static_cast<uint32_t>(k8[10]) << 8;
        case 10: c += static_cast<uint32_t>(k8[9]) << 16;
        case 9:  c += static_cast<uint32_t>(k8[8]) << 24;
        case 8:  b += k[1]; a += k[0]; break;
        case 7:  b += static_cast<uint32_t>(k8[6]) << 8;
        case 6:  b += static_cast<uint32_t>(k8[5]) << 16;
        case 5:  b += static_cast<uint32_t>(k8[4]) << 24;
        case 4:  a += k[0]; break;
        case 3:  a += static_cast<uint32_t>(k8[2]) << 8;
        case 2:  a += static_cast<uint32_t>(k8[1]) << 16;
        case 1:  a += static_cast<uint32_t>(k8[0]) << 24; break;
        case 0:  return c;
    }

    c ^= b; c -= rot32(b, 14);
    a ^= c; a -= rot32(c, 11);
    b ^= a; b -= rot32(a, 25);
    c ^= b; c -= rot32(b, 16);
    a ^= c; a -= rot32(c, 4);
    b ^= a; b -= rot32(a, 14);
    c ^= b; c -= rot32(b, 24);
    return c;
}

struct StringTable {
    void* intern(lua_State* s, const char* str, size_t len);
};

// Hashes a string and interns it in this string table.
// src: PC_PDB_2019 0x141a557c0
void* StringTable::intern(lua_State* s, const char* str, size_t len) {
    return hkbInternal_hks_StringTable_internHashed(this, s, str, len, stringHash_inline(str, len));
}

} // namespace hks
}   // namespace ns_hkbInternal_hks_StringTable_intern

// @f4 0x141a55a10
namespace ns_hkbInternal_hks_intern_string {
namespace hkbInternal {
namespace hks {
class InternString;
struct lua_State;
class StringTable {};
struct GlobalState {
  char sharedState[0x1a8];
  StringTable strings;
};
extern InternString *hkbInternal_hks_StringTable_internHashed(StringTable *, lua_State *, const char *,
                                   size_t, unsigned);
struct lua_State {
  char threadState[16];
  GlobalState *global;
};
inline void mix(unsigned &a, unsigned &b, unsigned &c, const unsigned char *p) {
  const unsigned *w = reinterpret_cast<const unsigned *>(p);
  a += w[0];
  b += w[1];
  c += w[2];
  a -= c;
  a ^= _rotl(c, 4);
  c += b;
  b -= a;
  b ^= _rotl(a, 6);
  a += c;
  c -= b;
  c ^= _rotl(b, 8);
  b += a;
  a -= c;
  a ^= _rotl(c, 16);
  c += b;
  b -= a;
  b ^= _rotr(a, 13);
  a += c;
  c -= b;
  c ^= _rotl(b, 4);
  b += a;
}
__forceinline unsigned hashString(const char *s, size_t length) {
  const unsigned char *p = reinterpret_cast<const unsigned char *>(s);
  unsigned a, b, c;
  a = b = c = 0x6b6f7265U + static_cast<unsigned>(length);
  size_t remaining = length < 31 ? length : 31;
  if (remaining > 12) {
    mix(a, b, c, p);
    remaining -= 12;
    p += 12;
  }
  if (remaining > 12) {
    mix(a, b, c, p);
    remaining -= 12;
    p += 12;
  }
  const unsigned *w = reinterpret_cast<const unsigned *>(p);
  switch (remaining) {
  case 12:
    c += w[2];
    b += w[1];
    a += w[0];
    break;
  case 11:
    c += unsigned(p[10]) << 8;
  case 10:
    c += unsigned(p[9]) << 16;
  case 9:
    c += unsigned(p[8]) << 24;
  case 8:
    b += w[1];
    a += w[0];
    break;
  case 7:
    b += unsigned(p[6]) << 8;
  case 6:
    b += unsigned(p[5]) << 16;
  case 5:
    b += unsigned(p[4]) << 24;
  case 4:
    a += w[0];
    break;
  case 3:
    a += unsigned(p[2]) << 8;
  case 2:
    a += unsigned(p[1]) << 16;
  case 1:
    a += unsigned(p[0]) << 24;
    break;
  case 0:
    return c;
  }
  c ^= b;
  c -= _rotl(b, 14);
  a ^= c;
  a -= _rotl(c, 11);
  b ^= a;
  b -= _rotr(a, 7);
  c ^= b;
  c -= _rotl(b, 16);
  a ^= c;
  a -= _rotl(c, 4);
  b ^= a;
  b -= _rotl(a, 14);
  c ^= b;
  c -= _rotr(b, 8);
  return c;
}
// src: PC_PDB_2019 0x141a55a10
InternString *intern_string(lua_State *s, const char *ss, size_t len) {
  StringTable *table = &s->global->strings;
  return hkbInternal_hks_StringTable_internHashed(table, s, ss, len, hashString(ss, len));
}
} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_intern_string

// @f4 0x141a55df0
namespace ns_ldexp {
// src: PC_PDB_2019 0x141a55df0

// The runtime's ldexp, imported.
extern "C" __declspec(dllimport) double __cdecl ldexp(double m, int e);

float ldexp(float m, int e)
{
    return (float)ldexp((double)m, e);
}
}   // namespace ns_ldexp

// @f4 0x141a55f20
namespace ns_hkbInternal_lua_checkstack {
// A Lua state: the call stack at +0x18, the API stack bounds at +0x48 and +0x58.
struct LuaState {
    void* unk00;
    void* unk08;
    void* unk10;
    void* m_callStack;  // 18
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    char* m_apistack;  // 48
    void* unk50;
    char* m_apistack_end;  // 58
};

extern "C" void hkbInternal_hks_CallStack_growApiStack(void* stack, LuaState* s, int extra);

// Reserves slots on the Lua API stack when the requested top is past its end.
int hkbInternal_lua_checkstack(LuaState* s, int extra)
{
    if (extra <= 0) return 1;
    long long count = extra;
    if (s->m_apistack + (count << 4) > s->m_apistack_end)
        hkbInternal_hks_CallStack_growApiStack(&s->m_callStack, s, extra);
    return 1;
}
}   // namespace ns_hkbInternal_lua_checkstack

// @f4 0x141a55f80
namespace ns_hkbInternal_lua_getfield {
void hkbInternal_hksi_lua_getfield();

void hkbInternal_lua_getfield(void)
{
    hkbInternal_hksi_lua_getfield();
    return;
}
}   // namespace ns_hkbInternal_lua_getfield

// @f4 0x141a55f90
namespace ns_hkbInternal_lua_getglobal {
void hkbInternal_hksi_lua_getglobal();

void hkbInternal_lua_getglobal(void)
{
    hkbInternal_hksi_lua_getglobal();
    return;
}
}   // namespace ns_hkbInternal_lua_getglobal

// @f4 0x141a55fa0
namespace ns_hkbInternal_lua_getmetatable {
void hkbInternal_hksi_lua_getmetatable();

void hkbInternal_lua_getmetatable(void)
{
    hkbInternal_hksi_lua_getmetatable();
    return;
}
}   // namespace ns_hkbInternal_lua_getmetatable

// @f4 0x141a55fb0
namespace ns_hkbInternal_lua_gettable {
void hkbInternal_hksi_lua_gettable();

void hkbInternal_lua_gettable(void)
{
    hkbInternal_hksi_lua_gettable();
    return;
}
}   // namespace ns_hkbInternal_lua_gettable

// @f4 0x141a55fc0
namespace ns_hkbInternal_lua_gettop {
struct UnkObject {
    uint8_t unk00[0x48];
    int64_t unk48;
    int64_t unk50;
};

int64_t hkbInternal_lua_gettop(UnkObject* obj)
{
    return (obj->unk48 - obj->unk50) >> 4;
}
}   // namespace ns_hkbInternal_lua_gettop

// @f4 0x141a55fd0
namespace ns_hkbInternal_lua_insert {
void hkbInternal_hksi_lua_insert();

void hkbInternal_lua_insert(void)
{
    hkbInternal_hksi_lua_insert();
    return;
}
}   // namespace ns_hkbInternal_lua_insert

// @f4 0x141a55fe0
namespace ns_hkbInternal_lua_isboolean {
void hkbInternal_hksi_lua_isboolean();

void hkbInternal_lua_isboolean(void)
{
    hkbInternal_hksi_lua_isboolean();
    return;
}
}   // namespace ns_hkbInternal_lua_isboolean

// @f4 0x141a55ff0
namespace ns_hkbInternal_lua_iscfunction {
void hkbInternal_hksi_lua_iscfunction();

void hkbInternal_lua_iscfunction(void)
{
    hkbInternal_hksi_lua_iscfunction();
    return;
}
}   // namespace ns_hkbInternal_lua_iscfunction

// @f4 0x141a56000
namespace ns_hkbInternal_lua_isfunction {
void hkbInternal_hksi_lua_isfunction();

void hkbInternal_lua_isfunction(void)
{
    hkbInternal_hksi_lua_isfunction();
    return;
}
}   // namespace ns_hkbInternal_lua_isfunction

// @f4 0x141a56010
namespace ns_hkbInternal_lua_isifunction {
void hkbInternal_hksi_lua_isifunction();

void hkbInternal_lua_isifunction(void)
{
    hkbInternal_hksi_lua_isifunction();
    return;
}
}   // namespace ns_hkbInternal_lua_isifunction

// @f4 0x141a56020
namespace ns_hkbInternal_lua_isnil {
void hkbInternal_hksi_lua_isnil();

void hkbInternal_lua_isnil(void)
{
    hkbInternal_hksi_lua_isnil();
    return;
}
}   // namespace ns_hkbInternal_lua_isnil

// @f4 0x141a56030
namespace ns_hkbInternal_lua_isnone {
void hkbInternal_hksi_lua_isnone();

void hkbInternal_lua_isnone(void)
{
    hkbInternal_hksi_lua_isnone();
    return;
}
}   // namespace ns_hkbInternal_lua_isnone

// @f4 0x141a56040
namespace ns_hkbInternal_lua_isnumber {
void hkbInternal_hksi_lua_isnumber();

void hkbInternal_lua_isnumber(void)
{
    hkbInternal_hksi_lua_isnumber();
    return;
}
}   // namespace ns_hkbInternal_lua_isnumber

// @f4 0x141a56050
namespace ns_hkbInternal_lua_isstring {
void hkbInternal_hksi_lua_isstring();

void hkbInternal_lua_isstring(void)
{
    hkbInternal_hksi_lua_isstring();
    return;
}
}   // namespace ns_hkbInternal_lua_isstring

// @f4 0x141a56060
namespace ns_hkbInternal_lua_istable {
void hkbInternal_hksi_lua_istable();

void hkbInternal_lua_istable(void)
{
    hkbInternal_hksi_lua_istable();
    return;
}
}   // namespace ns_hkbInternal_lua_istable

// @f4 0x141a56070
namespace ns_hkbInternal_lua_isthread {
void hkbInternal_hksi_lua_isthread();

void hkbInternal_lua_isthread(void)
{
    hkbInternal_hksi_lua_isthread();
    return;
}
}   // namespace ns_hkbInternal_lua_isthread

// @f4 0x141a56080
namespace ns_hkbInternal_lua_isuserdata {
void hkbInternal_hksi_lua_isuserdata();

void hkbInternal_lua_isuserdata(void)
{
    hkbInternal_hksi_lua_isuserdata();
    return;
}
}   // namespace ns_hkbInternal_lua_isuserdata

// @f4 0x141a56090
namespace ns_hkbInternal_lua_lessthan {
void hkbInternal_hksi_lua_lessthan();

void hkbInternal_lua_lessthan(void)
{
    hkbInternal_hksi_lua_lessthan();
    return;
}
}   // namespace ns_hkbInternal_lua_lessthan

// @f4 0x141a560a0
namespace ns_hkbInternal_lua_next {
void hkbInternal_hksi_lua_next();

void hkbInternal_lua_next(void)
{
    hkbInternal_hksi_lua_next();
    return;
}
}   // namespace ns_hkbInternal_lua_next

// @f4 0x141a560b0
namespace ns_hkbInternal_lua_objlen {
void hkbInternal_hksi_lua_objlen();

void hkbInternal_lua_objlen(void)
{
    hkbInternal_hksi_lua_objlen();
    return;
}
}   // namespace ns_hkbInternal_lua_objlen

// @f4 0x141a560c0
namespace ns_hkbInternal_lua_pop {
namespace hkbInternal {
namespace hks { struct HksObject { uint32_t t; uint32_t pad; void* v; }; }
struct lua_State {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    hks::HksObject* m_top;   // 48
};
void lua_pop(lua_State* s, int n);
}

// src: PC_PDB_2019 0x141a560c0
void hkbInternal::lua_pop(lua_State* s, int n) {
    s->m_top -= n;
}
}   // namespace ns_hkbInternal_lua_pop

// @f4 0x141a560d0
namespace ns_hkbInternal_lua_pushboolean {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x48];
    Object2* m48; // +0x48
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};


void* hkbInternal_lua_pushboolean(Object* apArg1, int apArg2)
{
    Object2* value = apArg1->m48;
    apArg1->m48->m0 = 1;
    value->m8 = (apArg2 != 0);
    apArg1->m48 = (Object2*)&value->m10;
    return &value->m10;
}
}   // namespace ns_hkbInternal_lua_pushboolean

// @f4 0x141a560f0
namespace ns_hkbInternal_lua_pushinteger {
// Havok Script interpreter types. The shared headers do not declare them.
// src: PC_PDB_2019 0x141a560f0

namespace hkbInternal
{
union HksValue
{
    float m_number; // 0x00
    void* m_pointer;
    unsigned long long m_raw;
};

struct HksObject
{
    unsigned int t; // 0x00
    HksValue v;     // 0x08
};

namespace hks
{
struct ChunkHeader
{
    unsigned int m_type;  // 0x00
    unsigned int m_flags; // 0x04
    void* m_chunk;        // 0x08
};

class HksGlobal;

struct CallStack
{
    char m_data[48]; // 0x00
};

struct ApiStack
{
    HksObject* m_top; // 0x00
};
}

struct lua_State
{
    hks::ChunkHeader m_header;  // 0x00
    hks::HksGlobal* m_global;   // 0x10
    hks::CallStack m_callStack; // 0x18
    hks::ApiStack m_apistack;   // 0x48
};

enum HksObjectType
{
    HKS_OBJECT_TYPE_NUMBER = 3
};

void lua_pushinteger(lua_State* s, int n)
{
    HksObject* top = s->m_apistack.m_top;
    top->t = HKS_OBJECT_TYPE_NUMBER;
    top->v.m_number = (float)n;
    s->m_apistack.m_top = top + 1;
}
}
}   // namespace ns_hkbInternal_lua_pushinteger

// @f4 0x141a56110
namespace ns_hkbInternal_lua_pushlightuserdata {
void hkbInternal_lua_pushlightuserdata(int64_t argument1,uint64_t argument2)
{
  uint32_t *value1;

  value1 = *(uint32_t **)(argument1 + 0x48);
  *(uint64_t *)(value1 + 2) = argument2;
  *value1 = 2;
  *(uint32_t **)(argument1 + 0x48) = value1 + 4;
  return;
}
}   // namespace ns_hkbInternal_lua_pushlightuserdata

// @f4 0x141a56130
namespace ns_hkbInternal_lua_pushlstring {
void hkbInternal_hksi_lua_pushlstring();

void hkbInternal_lua_pushlstring(void)
{
    hkbInternal_hksi_lua_pushlstring();
    return;
}
}   // namespace ns_hkbInternal_lua_pushlstring

// @f4 0x141a56140
namespace ns_hkbInternal_lua_pushlstring_forceinlined {
namespace hkbInternal {

struct HksObj {
    uint32_t t;
    void* v;
};

struct lua_State {
    uint8_t pad00[0x48];
    HksObj* top;
};

extern "C" {
HksObj __fastcall hkbInternal_hks_obj_newlstringhashed(lua_State* s, const char* str, size_t len, uint32_t hash);
}

static __forceinline uint32_t rot32(uint32_t x, uint32_t k) {
    return (x << k) | (x >> (32 - k));
}

static __forceinline uint32_t stringHash_inline(const char* str, size_t len) {
    uint32_t a, b, c;
    a = b = c = 0x6b6f7265u + static_cast<uint32_t>(len);
    size_t n = (len < 31) ? len : 31;

    if (n > 12) {
        a += reinterpret_cast<const uint32_t*>(str)[0];
        b += reinterpret_cast<const uint32_t*>(str)[1];
        c += reinterpret_cast<const uint32_t*>(str)[2];
        a -= c; a ^= rot32(c, 4);  c += b;
        b -= a; b ^= rot32(a, 6);  a += c;
        c -= b; c ^= rot32(b, 8);  b += a;
        a -= c; a ^= rot32(c, 16); c += b;
        b -= a; b ^= rot32(a, 19); a += c;
        c -= b; c ^= rot32(b, 4);  b += a;
        n -= 12;
        str += 12;
    }
    if (n > 12) {
        a += reinterpret_cast<const uint32_t*>(str)[0];
        b += reinterpret_cast<const uint32_t*>(str)[1];
        c += reinterpret_cast<const uint32_t*>(str)[2];
        a -= c; a ^= rot32(c, 4);  c += b;
        b -= a; b ^= rot32(a, 6);  a += c;
        c -= b; c ^= rot32(b, 8);  b += a;
        a -= c; a ^= rot32(c, 16); c += b;
        b -= a; b ^= rot32(a, 19); a += c;
        c -= b; c ^= rot32(b, 4);  b += a;
        n -= 12;
        str += 12;
    }

    const uint8_t* k8 = reinterpret_cast<const uint8_t*>(str);
    const uint32_t* k = reinterpret_cast<const uint32_t*>(str);
    switch (n) {
        case 12: c += k[2]; b += k[1]; a += k[0]; break;
        case 11: c += static_cast<uint32_t>(k8[10]) << 8;
        case 10: c += static_cast<uint32_t>(k8[9]) << 16;
        case 9:  c += static_cast<uint32_t>(k8[8]) << 24;
        case 8:  b += k[1]; a += k[0]; break;
        case 7:  b += static_cast<uint32_t>(k8[6]) << 8;
        case 6:  b += static_cast<uint32_t>(k8[5]) << 16;
        case 5:  b += static_cast<uint32_t>(k8[4]) << 24;
        case 4:  a += k[0]; break;
        case 3:  a += static_cast<uint32_t>(k8[2]) << 8;
        case 2:  a += static_cast<uint32_t>(k8[1]) << 16;
        case 1:  a += static_cast<uint32_t>(k8[0]) << 24; break;
        case 0:  return c;
    }

    c ^= b; c -= rot32(b, 14);
    a ^= c; a -= rot32(c, 11);
    b ^= a; b -= rot32(a, 25);
    c ^= b; c -= rot32(b, 16);
    a ^= c; a -= rot32(c, 4);
    b ^= a; b -= rot32(a, 14);
    c ^= b; c -= rot32(b, 24);
    return c;
}

// Hashes and interns a length-delimited string and pushes it onto the Lua stack.
// src: PC_PDB_2019 0x141a56140
void lua_pushlstring_forceinlined(lua_State* s, const char* str, size_t len) {
    HksObj obj = hkbInternal_hks_obj_newlstringhashed(s, str, len, stringHash_inline(str, len));
    HksObj* top = s->top;
    *top = obj;
    s->top = top + 1;
}

} // namespace hkbInternal
}   // namespace ns_hkbInternal_lua_pushlstring_forceinlined

// @f4 0x141a563e0
namespace ns_hkbInternal_lua_pushnumber {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal
{
    struct StackValue
    {
        uint32_t type;
        uint8_t unknown004[4];
        float value;
        uint8_t unknown00c[4];
    };

    struct lua_State
    {
        uint8_t unknown000[0x48];
        StackValue* current;
    };
}

void hkbInternal_lua_pushnumber(hkbInternal::lua_State* state, float value)
{
    hkbInternal::StackValue* slot = state->current;
    slot->type = 3;
    slot->value = value;
    state->current = slot + 1;
}
}   // namespace ns_hkbInternal_lua_pushnumber

// @f4 0x141a56400
namespace ns_hkbInternal_lua_pushstring {
namespace hkbInternal
{
    // Value slot of the Havok Script VM: type tag + payload.
    struct HksObject
    {
        unsigned int t;
        union
        {
            void* ptr;
            float number;
            int boolean;
        } v;
    };

    namespace hks
    {
        enum
        {
            TNIL = 0
        };

        class CallStack
        {
        public:
            void* m_records;
            void* m_lastrecord;
            void* m_current;
            const void* m_current_lua_pc;
            const void* m_hook_return_addr;
            int m_hook_level;
        };

        struct ApiStack
        {
            HksObject* top;
            HksObject* base;
            HksObject* alloc_top;
            HksObject* bottom;
        };
    }

    struct lua_State
    {
        void* m_next;
        void* m_flags;
        void* m_global;
        hks::CallStack m_callStack;
        hks::ApiStack m_apistack;
    };

    void hksi_lua_pushlstring(lua_State* s, const char* str, size_t l);

    inline void hks_pushnil(lua_State* L)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TNIL;
        L->m_apistack.top = top + 1;
    }

    // Pushes the string (nil for a null pointer).
    // src: PC_PDB_2019 0x141a56400
    void lua_pushstring(lua_State* L, const char* s)
    {
        if (!s)
        {
            hks_pushnil(L);
        }
        else
        {
            hksi_lua_pushlstring(L, s, strlen(s));
        }
    }
}
}   // namespace ns_hkbInternal_lua_pushstring

// @f4 0x141a56430
namespace ns_hkbInternal_lua_pushthread {
namespace hkbInternal
{
    struct lua_State;

    enum HksObjectType
    {
        TTHREAD = 8
    };

    struct HksObject
    {
        uint32_t t;
        union
        {
            void*      ptr;
            lua_State* thread;
        } v;
    };

    namespace hks
    {
        struct ChunkHeader
        {
            uint64_t m_next;
            uint64_t m_flags;
        };

        struct CallStack
        {
            uint64_t m_records;
            uint64_t m_lastrecord;
            uint64_t m_current;
            uint64_t m_current_lua_pc;
            uint64_t m_hook_return_addr;
            uint64_t m_hook_level;
        };

        struct ApiStack
        {
            HksObject* top;
            HksObject* base;
            HksObject* alloc_top;
            HksObject* bottom;
        };

        struct HksGlobal
        {
            uint64_t unk000;
            uint64_t unk008;
            uint64_t unk010;
            uint64_t unk018;
            uint64_t unk020;
            uint64_t unk028;
            uint64_t unk030;
            uint64_t unk038;
            uint64_t unk040;
            uint64_t unk048;
            uint64_t unk050;
            uint64_t unk058;
            uint64_t unk060;
            uint64_t unk068;
            uint64_t unk070;
            uint64_t unk078;
            uint64_t unk080;
            uint64_t unk088;
            uint64_t unk090;
            uint64_t unk098;
            uint64_t unk0A0;
            uint64_t unk0A8;
            uint64_t unk0B0;
            uint64_t unk0B8;
            uint64_t unk0C0;
            uint64_t unk0C8;
            uint64_t unk0D0;
            uint64_t unk0D8;
            uint64_t unk0E0;
            uint64_t unk0E8;
            uint64_t unk0F0;
            uint64_t unk0F8;
            uint64_t unk100;
            uint64_t unk108;
            uint64_t unk110;
            uint64_t unk118;
            uint64_t unk120;
            uint64_t unk128;
            uint64_t unk130;
            uint64_t unk138;
            uint64_t unk140;
            uint64_t unk148;
            uint64_t unk150;
            uint64_t unk158;
            uint64_t unk160;
            uint64_t unk168;
            uint64_t unk170;
            uint64_t unk178;
            uint64_t unk180;
            uint64_t unk188;
            uint64_t unk190;
            uint64_t unk198;
            uint64_t unk1A0;
            uint64_t unk1A8;
            uint64_t unk1B0;
            uint64_t unk1B8;
            uint64_t unk1C0;
            uint64_t unk1C8;
            uint64_t unk1D0;
            uint64_t unk1D8;
            uint64_t unk1E0;
            uint64_t unk1E8;
            uint64_t unk1F0;
            uint64_t unk1F8;
            lua_State* m_root;
        };
    }

    struct lua_State : public hks::ChunkHeader
    {
        hks::HksGlobal* m_global;
        hks::CallStack  m_callStack;
        hks::ApiStack   m_apistack;
    };

    // Pushes the state itself as a thread value; returns whether it is the main thread.
    // src: PC_PDB_2019 0x141a56430
    int lua_pushthread(lua_State* s)
    {
        HksObject* top = s->m_apistack.top;
        top->v.thread = s;
        top->t = TTHREAD;
        int isMainThread = s->m_global->m_root == s;
        s->m_apistack.top = top + 1;
        return isMainThread;
    }
}
}   // namespace ns_hkbInternal_lua_pushthread

// @f4 0x141a56460
namespace ns_hkbInternal_lua_pushvalue {
void hkbInternal_hksi_lua_pushvalue();

void hkbInternal_lua_pushvalue(void)
{
    hkbInternal_hksi_lua_pushvalue();
    return;
}
}   // namespace ns_hkbInternal_lua_pushvalue

// @f4 0x141a56470
namespace ns_hkbInternal_lua_rawequal {
void hkbInternal_hksi_lua_rawequal();

void hkbInternal_lua_rawequal(void)
{
    hkbInternal_hksi_lua_rawequal();
    return;
}
}   // namespace ns_hkbInternal_lua_rawequal

// @f4 0x141a56480
namespace ns_hkbInternal_lua_rawget {
void hkbInternal_hksi_lua_rawget();

void hkbInternal_lua_rawget(void)
{
    hkbInternal_hksi_lua_rawget();
    return;
}
}   // namespace ns_hkbInternal_lua_rawget

// @f4 0x141a56490
namespace ns_hkbInternal_lua_rawgeti {
void hkbInternal_hksi_lua_rawgeti();

void hkbInternal_lua_rawgeti(void)
{
    hkbInternal_hksi_lua_rawgeti();
    return;
}
}   // namespace ns_hkbInternal_lua_rawgeti

// @f4 0x141a564a0
namespace ns_hkbInternal_lua_rawset {
void hkbInternal_hksi_lua_rawset();

void hkbInternal_lua_rawset(void)
{
    hkbInternal_hksi_lua_rawset();
    return;
}
}   // namespace ns_hkbInternal_lua_rawset

// @f4 0x141a564b0
namespace ns_hkbInternal_lua_rawseti {
void hkbInternal_hksi_lua_rawseti();

void hkbInternal_lua_rawseti(void)
{
    hkbInternal_hksi_lua_rawseti();
    return;
}
}   // namespace ns_hkbInternal_lua_rawseti

// @f4 0x141a564c0
namespace ns_hkbInternal_lua_remove {
namespace hkbInternal
{
struct hksInstruction;

union HksValue
{
    void* ptr;
};

struct HksObject
{
    unsigned t;
    HksValue v;
};

namespace hks
{
struct GenericChunkHeader
{
    uintptr_t flags;
};

struct ChunkHeader : GenericChunkHeader
{
    ChunkHeader* next;
};

struct HksGlobal;

class CallStack
{
public:
    struct ActivationRecord;
    ActivationRecord* m_records;
    ActivationRecord* m_lastrecord;
    ActivationRecord* m_current;
    const hksInstruction* m_current_lua_pc;
    const hksInstruction* m_hook_return_addr;
    int m_hook_level;
};

struct ApiStack
{
    HksObject* top;
    HksObject* base;
};
}

struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
};

// Inferred helper name. A depth of one denotes the topmost value.
static inline int stackDepthAtIndex(lua_State* s, int index)
{
    if (index > 0)
        index = index - static_cast<int>(s->m_apistack.top - s->m_apistack.base) - 1;
    return -index;
}

// src: PC_PDB_2019 0x141a564c0
void lua_remove(lua_State* s, int index)
{
    HksObject* top = s->m_apistack.top;
    const int depth = stackDepthAtIndex(s, index);
    for (ptrdiff_t i = -depth; i < 0; ++i)
        top[i] = top[i + 1];
    s->m_apistack.top = top - 1;
}
}
}   // namespace ns_hkbInternal_lua_remove

// @f4 0x141a56530
namespace ns_hkbInternal_lua_replace {
void hkbInternal_hksi_lua_replace();

void hkbInternal_lua_replace(void)
{
    hkbInternal_hksi_lua_replace();
    return;
}
}   // namespace ns_hkbInternal_lua_replace

// @f4 0x141a56540
namespace ns_hkbInternal_lua_setfenv {
void hkbInternal_hksi_lua_setfenv();

void hkbInternal_lua_setfenv(void)
{
    hkbInternal_hksi_lua_setfenv();
    return;
}
}   // namespace ns_hkbInternal_lua_setfenv

// @f4 0x141a56550
namespace ns_hkbInternal_lua_setfield {
void hkbInternal_hksi_lua_setfield();

void hkbInternal_lua_setfield(void)
{
    hkbInternal_hksi_lua_setfield();
    return;
}
}   // namespace ns_hkbInternal_lua_setfield

// @f4 0x141a56560
namespace ns_hkbInternal_lua_setmetatable {
void hkbInternal_hksi_lua_setmetatable();

void hkbInternal_lua_setmetatable(void)
{
    hkbInternal_hksi_lua_setmetatable();
    return;
}
}   // namespace ns_hkbInternal_lua_setmetatable

// @f4 0x141a56570
namespace ns_hkbInternal_lua_settable {
void hkbInternal_hksi_lua_settable();

void hkbInternal_lua_settable(void)
{
    hkbInternal_hksi_lua_settable();
    return;
}
}   // namespace ns_hkbInternal_lua_settable

// @f4 0x141a56580
namespace ns_hkbInternal_lua_settop {
struct Container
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
    uint8_t* cursor;
    uint8_t* end;
};

void hkbInternal_lua_settop(Container* container, int32_t count)
{
    if (count >= 0)
    {
        uint8_t* cursor = container->cursor;
        uint8_t* target = container->end + ((int64_t)count << 4);

        if (cursor < target)
        {
            do
            {
                *(uint32_t*)cursor = 0;
                cursor += 0x10;
            } while (cursor < target);
        }

        container->cursor = target;
    }
    else
    {
        container->cursor += (int64_t)(count + 1) << 4;
    }
}
}   // namespace ns_hkbInternal_lua_settop

// @f4 0x141a565c0
namespace ns_hkbInternal_lua_toboolean {
void hkbInternal_hksi_lua_toboolean();

void hkbInternal_lua_toboolean(void)
{
    hkbInternal_hksi_lua_toboolean();
    return;
}
}   // namespace ns_hkbInternal_lua_toboolean

// @f4 0x141a565d0
namespace ns_hkbInternal_lua_tointeger {
void hkbInternal_hksi_lua_tointeger();

void hkbInternal_lua_tointeger(void)
{
    hkbInternal_hksi_lua_tointeger();
    return;
}
}   // namespace ns_hkbInternal_lua_tointeger

// @f4 0x141a565e0
namespace ns_hkbInternal_lua_tolstring {
void hkbInternal_hksi_lua_tolstring();

void hkbInternal_lua_tolstring(void)
{
    hkbInternal_hksi_lua_tolstring();
    return;
}
}   // namespace ns_hkbInternal_lua_tolstring

// @f4 0x141a565f0
namespace ns_hkbInternal_lua_tonumber {
void hkbInternal_hksi_lua_tonumber();

void hkbInternal_lua_tonumber(void)
{
    hkbInternal_hksi_lua_tonumber();
    return;
}
}   // namespace ns_hkbInternal_lua_tonumber

// @f4 0x141a56600
namespace ns_hkbInternal_lua_topointer {
void hkbInternal_hksi_lua_topointer();

void hkbInternal_lua_topointer(void)
{
    hkbInternal_hksi_lua_topointer();
    return;
}
}   // namespace ns_hkbInternal_lua_topointer

// @f4 0x141a56610
namespace ns_hkbInternal_lua_tostring {
void hkbInternal_hksi_lua_tostring();

void hkbInternal_lua_tostring(void)
{
    hkbInternal_hksi_lua_tostring();
    return;
}
}   // namespace ns_hkbInternal_lua_tostring

// @f4 0x141a56620
namespace ns_hkbInternal_lua_tothread {
void hkbInternal_hksi_lua_tothread();

void hkbInternal_lua_tothread(void)
{
    hkbInternal_hksi_lua_tothread();
    return;
}
}   // namespace ns_hkbInternal_lua_tothread

// @f4 0x141a56630
namespace ns_hkbInternal_lua_touserdata {
void hkbInternal_hksi_lua_touserdata();

void hkbInternal_lua_touserdata(void)
{
    hkbInternal_hksi_lua_touserdata();
    return;
}
}   // namespace ns_hkbInternal_lua_touserdata

// @f4 0x141a56640
namespace ns_hkbInternal_lua_type {
void hkbInternal_hksi_lua_type();

void hkbInternal_lua_type(void)
{
    hkbInternal_hksi_lua_type();
    return;
}
}   // namespace ns_hkbInternal_lua_type

// @f4 0x141a56650
namespace ns_hkbInternal_lua_xmove {
struct Container
{
    uint8_t unk00[0x48];
    uint8_t* end;
};

void hkbInternal_lua_xmove(Container* dest, Container* src, int count)
{
    if (dest == src)
        return;

    uint8_t* destEnd = dest->end;
    uint8_t* srcEnd = src->end;
    int64_t n = count;
    uint64_t bytes = (uint64_t)n << 4;

    uint8_t* source = destEnd - bytes;
    uint8_t* target = srcEnd;

    for (int64_t i = n; i != 0; --i)
    {
        *(uint64_t*)target = *(uint64_t*)source;
        *(uint64_t*)(target + 8) = *(uint64_t*)(source + 8);
        source += 0x10;
        target += 0x10;
    }

    src->end += bytes;
    dest->end -= bytes;
}
}   // namespace ns_hkbInternal_lua_xmove

// @f4 0x141a566b0
namespace ns_hkbInternal_hks_Metatable_make {
struct TaggedValue {
    uint32_t tag;
    uint32_t unk04;
    uint64_t value;
};

uint64_t hkbInternal_hks_Metatable_make(const TaggedValue* tagged)
{
    uint32_t kind = tagged->tag & 0xf;
    if (kind == 0)
        return 0;
    if (kind == 0xc)
        return tagged->value | 1;
    return tagged->value;
}
}   // namespace ns_hkbInternal_hks_Metatable_make

// @f4 0x141a566d0
namespace ns_hkbInternal_hks_GarbageCollector_markCClosure_resume {
namespace hkbInternal {

struct cclosure;

namespace hks {

struct ResumeData_CClosure {
    uint64_t pad;           // src: reasoned
    cclosure* closure;
    void* extra;
};

struct VisitData {
    uint64_t zero;          // src: reasoned
    ResumeData_CClosure entry;
};

union ResumeData_Entry {
    ResumeData_CClosure CClosure;
    char size[32];
};

class GarbageCollector {
public:
    void markClosure_resume(ResumeData_Entry* resumeState, uint64_t depthCount);

private:
    void markCClosure_common(cclosure* closure, VisitData* visitData, uint64_t depthCount);   // src: PDB
};

// src: PC_PDB_2019 0x141a566d0
void GarbageCollector::markClosure_resume(ResumeData_Entry* resumeState, uint64_t depthCount)
{
    VisitData visitData;
    visitData.zero = 0;
    visitData.entry = resumeState->CClosure;
    markCClosure_common(resumeState->CClosure.closure, &visitData, depthCount);
}

}
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_markCClosure_resume

// @f4 0x141a56710
namespace ns_hkbInternal_hks_GarbageCollector_markClosure_resume {
namespace hkbInternal {

struct HksClosure;

namespace hks {

struct ResumeData_Closure {
    uint64_t pad;           // src: reasoned
    HksClosure* closure;
    void* extra;
};

struct VisitData {
    uint64_t zero;          // src: reasoned
    ResumeData_Closure entry;
};

union ResumeData_Entry {
    ResumeData_Closure Closure;
    char size[32];
};

class GarbageCollector {
public:
    void markClosure_resume(ResumeData_Entry* resumeState, uint64_t depthCount);

private:
    void markClosure_common(HksClosure* closure, VisitData* visitData, uint64_t depthCount);   // src: PDB
};

// src: PC_PDB_2019 0x141a566d0
void GarbageCollector::markClosure_resume(ResumeData_Entry* resumeState, uint64_t depthCount)
{
    VisitData visitData;
    visitData.zero = 0;
    visitData.entry = resumeState->Closure;
    markClosure_common(resumeState->Closure.closure, &visitData, depthCount);
}

}
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_markClosure_resume

// @f4 0x141a56750
namespace ns_hkbInternal_hks_GarbageCollector_markState_resume {
namespace hkbInternal
{
struct lua_State;

namespace hks
{
struct VisitData_Header;
struct UpValue;

struct StateResumeData
{
    int type;
    lua_State* state;
    int phase;
    UpValue* nextUpvalue;
};

union ResumeData_Entry
{
    StateResumeData state;
};

struct VisitData_State
{
    VisitData_Header* parent;
    StateResumeData resume;
};

class GarbageCollector
{
    void markState_resume(ResumeData_Entry* entry, size_t depth);
    void markState_common(lua_State* state, VisitData_State* visit, size_t depth);
};

void GarbageCollector::markState_resume(ResumeData_Entry* entry, size_t depth)
{
    VisitData_State visit = {nullptr, entry->state};
    markState_common(entry->state.state, &visit, depth);
}
}
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_markState_resume

// @f4 0x141a567a0
namespace ns_hkbInternal_hks_GarbageCollector_markStruct_resume {
namespace hkbInternal
{
    union HksValue
    {
        void* ptr;
        float number;
        int boolean;
    };

    // Value slot of the Havok Script VM: type tag (low 4 bits) + payload.
    struct HksObject
    {
        unsigned int t;
        HksValue v;
    };

    struct lua_State;

    namespace hks
    {
        class StructInst;

        struct ResumeData_StructInst
        {
            size_t m_slot;
            StructInst* m_inst;
            size_t m_depth;
        };

        union ResumeData_Entry
        {
            ResumeData_StructInst StructInst;
            void* m_raw[4];
        };

        struct VisitData_StructInst
        {
            void* m_parent;
            ResumeData_StructInst m_resume;
        };

        class GarbageCollector
        {
        public:
            void markStruct_resume(ResumeData_Entry* resumeState, size_t depthCount);

        private:
            void markStruct_common(StructInst* inst, VisitData_StructInst* visitData, size_t depthCount);
        };

        // Resumes marking a struct instance from its saved traversal state.
        // src: PC_PDB_2019 0x141a567a0
        void GarbageCollector::markStruct_resume(ResumeData_Entry* resumeState, size_t depthCount)
        {
            VisitData_StructInst visit;
            visit.m_parent = 0;
            visit.m_resume = resumeState->StructInst;
            markStruct_common(resumeState->StructInst.m_inst, &visit, depthCount);
        }
    }
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_markStruct_resume

// @f4 0x141a567e0
namespace ns_hkbInternal_hks_GarbageCollector_markTable_resume {
namespace hkbInternal
{
namespace hks
{
    struct HashTable;
    struct ResumeData_Table
    {
        void* continuation;
        HashTable* table;
        unsigned __int64 arrayCursor;
        int weak;
        unsigned int hashCursor;
    };
    union ResumeData_Entry
    {
        ResumeData_Table HashTable;
    };
    struct VisitData_Table
    {
        VisitData_Table* previous;
        ResumeData_Entry resume;
    };
    class GarbageCollector
    {
        void markTable_resume(ResumeData_Entry* resumeState, unsigned __int64 depthCount);
        void markTable_common(HashTable* table, VisitData_Table* visitData, unsigned __int64 depthCount);
        void markWeakTable(HashTable* table, VisitData_Table* visitData, unsigned __int64 depthCount);
    };

    // src: PC_PDB_2019 0x141a567e0
    void GarbageCollector::markTable_resume(ResumeData_Entry* resumeState, unsigned __int64 depthCount)
    {
        VisitData_Table visitData;
        visitData.previous = 0;
        visitData.resume = *resumeState;
        HashTable* table = resumeState->HashTable.table;
        if (resumeState->HashTable.weak)
            markWeakTable(table, &visitData, depthCount - 1);
        else
            markTable_common(table, &visitData, depthCount);
    }
}
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_markTable_resume

// @f4 0x141a56870
namespace ns_hkbInternal_hks_GarbageCollector_markUserdata_resume {
extern void hkbInternal_hks_GarbageCollector_markUserdata_common(uint64_t, uint64_t, uint64_t, uint64_t);

void hkbInternal_hks_GarbageCollector_markUserdata_resume(uint64_t argument1,uint64_t *argument2,uint64_t argument3)
{
  uint64_t frame28[3];

  frame28[1] = *argument2;
  frame28[2] = argument2[1];
  frame28[0] = 0;
  hkbInternal_hks_GarbageCollector_markUserdata_common((uint64_t)(argument1), (uint64_t)(frame28[2]), (uint64_t)(frame28), (uint64_t)(argument3));
  return;
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_markUserdata_resume

// @f4 0x141a57000
namespace ns_hkbInternal_hks_Preprocessor_onAssignmentBodyEnd {
namespace hkbInternal { namespace hks {
class CompilerStateInterface;
class CompilerParseAcceptor
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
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
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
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
    virtual void v2a();
    virtual void v2b();
    virtual void v2c();
    virtual void v2d();
    virtual void v2e();
    virtual void v2f();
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
    virtual void v3a();
    virtual void v3b();
    virtual void v3c();
    virtual void v3d();
    virtual void v3e();
    virtual void v3f();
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
    virtual void v4a();
    virtual void v4b();
    virtual void v4c();
    virtual void v4d();
    virtual void v4e();
    virtual void v4f();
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
    virtual void v5a();
    virtual void v5b();
    virtual void v5c();
    virtual void v5d();
    virtual void v5e();
    virtual void v5f();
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
    virtual void v6a();
    virtual void v6b();
    virtual void v6c();
    virtual void v6d();
    virtual void v6e();
    virtual void v6f();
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
    virtual void v7a();
    virtual void v7b();
    virtual void v7c();
    virtual void v7d();
    virtual void v7e();
    virtual void onAssignmentBodyEnd(unsigned int arg1);
};
class Preprocessor : public CompilerParseAcceptor
{
public:
    enum ActionType { ACTION_TYPE_ASSIGNMENT_BODY_END = 0x7e };
    struct Action
    {
        Action() { unk10 = 0x400024; }
        void initUint(ActionType aeType, CompilerStateInterface* apState, unsigned int auiValue) throw();
        unsigned long long unk00;
        unsigned long long unk08;
        unsigned int unk10;
        unsigned int unk14;
        unsigned long long unk18;
        unsigned long long unk20;
        unsigned long long unk28;
    };
    void* m_state;
    CompilerStateInterface* m_stateInterface;
    CompilerParseAcceptor* m_nextAcceptor;
    virtual void onAssignmentBodyEnd(unsigned int arg1);
protected:
    int onIncomingAction(Action aAction) throw();
};
// src: PC_PDB_2019 0x141a57000
void Preprocessor::onAssignmentBodyEnd(unsigned int arg1)
{
    Action t;
    t.initUint(ACTION_TYPE_ASSIGNMENT_BODY_END, m_stateInterface, arg1);
    if (onIncomingAction(t))
        m_nextAcceptor->onAssignmentBodyEnd(arg1);
}
}}
}   // namespace ns_hkbInternal_hks_Preprocessor_onAssignmentBodyEnd

// @f4 0x141a57080
#pragma push_macro("VPAD1")
#pragma push_macro("VPAD25")
#pragma push_macro("VPAD5")
namespace ns_hkbInternal_hks_Preprocessor_onAssignmentBodyStart {
struct Token30 {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

#define VPAD1(n) virtual void v_pad_##n() {}
#define VPAD5(n) VPAD1(n##0); VPAD1(n##1); VPAD1(n##2); VPAD1(n##3); VPAD1(n##4)
#define VPAD25(n) VPAD5(n##0); VPAD5(n##1); VPAD5(n##2); VPAD5(n##3); VPAD5(n##4)

struct Obj {
    VPAD25(0);
    VPAD25(1);
    VPAD25(2);
    VPAD25(3);
    VPAD25(4);
    VPAD1(125);
    virtual void OnCallback(); // 0x3f0 = 126 * 8
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    Obj* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Token30* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Token30 tok);

// src: PC_PDB_2019 0x141a57080
void target(Prep* self) {
    Token30 tok;
    tok.val10 = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x7d, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onAssignmentBodyStart
#pragma pop_macro("VPAD1")
#pragma pop_macro("VPAD25")
#pragma pop_macro("VPAD5")

// @f4 0x141a570f0
namespace ns_hkbInternal_hks_Preprocessor_onAssignmentEnd {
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
        virtual void Slot084();
        virtual void Slot085();
        virtual void Slot086();
        virtual void Slot087();
        virtual void Slot088();
        virtual void Slot089();
        virtual void Slot090();
        virtual void Slot091();
        virtual void Slot092();
        virtual void Slot093();
        virtual void Slot094();
        virtual void Slot095();
        virtual void Slot096();
        virtual void Slot097();
        virtual void Slot098();
        virtual void Slot099();
        virtual void Slot100();
        virtual void Slot101();
        virtual void Slot102();
        virtual void Slot103();
        virtual void Slot104();
        virtual void Slot105();
        virtual void Slot106();
        virtual void Slot107();
        virtual void Slot108();
        virtual void Slot109();
        virtual void Slot110();
        virtual void Slot111();
        virtual void Slot112();
        virtual void Slot113();
        virtual void Slot114();
        virtual void Slot115();
        virtual void Slot116();
        virtual void Slot117();
        virtual void Slot118();
        virtual void Slot119();
        virtual void Slot120();
        virtual void Slot121();
        virtual void Slot122();
            virtual void onAssignmentEnd(unsigned int arg1);
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONASSIGNMENTEND = 0x7a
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

            virtual void onAssignmentEnd(unsigned int arg1);

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a570f0
        void Preprocessor::onAssignmentEnd(unsigned int arg1)
        {
            Action t;
            t.initUint(ACTION_ONASSIGNMENTEND, m_stateInterface, arg1);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onAssignmentEnd(arg1);
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onAssignmentEnd

// @f4 0x141a57170
namespace ns_hkbInternal_hks_Preprocessor_onAssignmentNextEnd {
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
    virtual void v_pad_105() {}
    virtual void v_pad_106() {}
    virtual void v_pad_107() {}
    virtual void v_pad_108() {}
    virtual void v_pad_109() {}
    virtual void v_pad_110() {}
    virtual void v_pad_111() {}
    virtual void v_pad_112() {}
    virtual void v_pad_113() {}
    virtual void v_pad_114() {}
    virtual void v_pad_115() {}
    virtual void v_pad_116() {}
    virtual void v_pad_117() {}
    virtual void v_pad_118() {}
    virtual void v_pad_119() {}
    virtual void v_pad_120() {}
    virtual void v_pad_121() {}
    virtual void v_pad_122() {}
    virtual void v_pad_123() {}
    virtual void v_pad_124() {}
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
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x7c, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onAssignmentNextEnd

// @f4 0x141a571e0
namespace ns_hkbInternal_hks_Preprocessor_onAssignmentNextStart {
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
    virtual void v_pad_105() {}
    virtual void v_pad_106() {}
    virtual void v_pad_107() {}
    virtual void v_pad_108() {}
    virtual void v_pad_109() {}
    virtual void v_pad_110() {}
    virtual void v_pad_111() {}
    virtual void v_pad_112() {}
    virtual void v_pad_113() {}
    virtual void v_pad_114() {}
    virtual void v_pad_115() {}
    virtual void v_pad_116() {}
    virtual void v_pad_117() {}
    virtual void v_pad_118() {}
    virtual void v_pad_119() {}
    virtual void v_pad_120() {}
    virtual void v_pad_121() {}
    virtual void v_pad_122() {}
    virtual void v_pad_123() {}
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
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x7b, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onAssignmentNextStart

// @f4 0x141a57250
namespace ns_hkbInternal_hks_Preprocessor_onAssignmentStart {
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
        virtual void Slot084();
        virtual void Slot085();
        virtual void Slot086();
        virtual void Slot087();
        virtual void Slot088();
        virtual void Slot089();
        virtual void Slot090();
        virtual void Slot091();
        virtual void Slot092();
        virtual void Slot093();
        virtual void Slot094();
        virtual void Slot095();
        virtual void Slot096();
        virtual void Slot097();
        virtual void Slot098();
        virtual void Slot099();
        virtual void Slot100();
        virtual void Slot101();
        virtual void Slot102();
        virtual void Slot103();
        virtual void Slot104();
        virtual void Slot105();
        virtual void Slot106();
        virtual void Slot107();
        virtual void Slot108();
        virtual void Slot109();
        virtual void Slot110();
        virtual void Slot111();
        virtual void Slot112();
        virtual void Slot113();
        virtual void Slot114();
        virtual void Slot115();
        virtual void Slot116();
        virtual void Slot117();
        virtual void Slot118();
        virtual void Slot119();
        virtual void Slot120();
        virtual void Slot121();
            virtual void onAssignmentStart(unsigned int arg1);
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONASSIGNMENTSTART = 0x79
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

            virtual void onAssignmentStart(unsigned int arg1);

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a57250
        void Preprocessor::onAssignmentStart(unsigned int arg1)
        {
            Action t;
            t.initUint(ACTION_ONASSIGNMENTSTART, m_stateInterface, arg1);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onAssignmentStart(arg1);
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onAssignmentStart

// @f4 0x141a572d0
namespace ns_hkbInternal_hks_Preprocessor_onBreak {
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
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x47, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onBreak

// @f4 0x141a57340
namespace ns_hkbInternal_hks_Preprocessor_onConditionalEnd {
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
    virtual void v_pad_105() {}
    virtual void v_pad_106() {}
    virtual void v_pad_107() {}
    virtual void v_pad_108() {}
    virtual void v_pad_109() {}
    virtual void v_pad_110() {}
    virtual void v_pad_111() {}
    virtual void v_pad_112() {}
    virtual void v_pad_113() {}
    virtual void v_pad_114() {}
    virtual void v_pad_115() {}
    virtual void v_pad_116() {}
    virtual void v_pad_117() {}
    virtual void v_pad_118() {}
    virtual void v_pad_119() {}
    virtual void v_pad_120() {}
    virtual void v_pad_121() {}
    virtual void v_pad_122() {}
    virtual void v_pad_123() {}
    virtual void v_pad_124() {}
    virtual void v_pad_125() {}
    virtual void v_pad_126() {}
    virtual void v_pad_127() {}
    virtual void v_pad_128() {}
    virtual void v_pad_129() {}
    virtual void v_pad_130() {}
    virtual void v_pad_131() {}
    virtual void v_pad_132() {}
    virtual void v_pad_133() {}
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
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x85, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onConditionalEnd

// @f4 0x141a573b0
namespace ns_hkbInternal_hks_Preprocessor_onConditionalStart {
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
    virtual void v_pad_105() {}
    virtual void v_pad_106() {}
    virtual void v_pad_107() {}
    virtual void v_pad_108() {}
    virtual void v_pad_109() {}
    virtual void v_pad_110() {}
    virtual void v_pad_111() {}
    virtual void v_pad_112() {}
    virtual void v_pad_113() {}
    virtual void v_pad_114() {}
    virtual void v_pad_115() {}
    virtual void v_pad_116() {}
    virtual void v_pad_117() {}
    virtual void v_pad_118() {}
    virtual void v_pad_119() {}
    virtual void v_pad_120() {}
    virtual void v_pad_121() {}
    virtual void v_pad_122() {}
    virtual void v_pad_123() {}
    virtual void v_pad_124() {}
    virtual void v_pad_125() {}
    virtual void v_pad_126() {}
    virtual void v_pad_127() {}
    virtual void v_pad_128() {}
    virtual void v_pad_129() {}
    virtual void v_pad_130() {}
    virtual void v_pad_131() {}
    virtual void v_pad_132() {}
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
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x84, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onConditionalStart

// @f4 0x141a57420
namespace ns_hkbInternal_hks_Preprocessor_onConstructorEnd {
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
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x5a, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onConstructorEnd

// @f4 0x141a57490
namespace ns_hkbInternal_hks_Preprocessor_onConstructorListFieldEnd {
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
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x5d, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onConstructorListFieldEnd

// @f4 0x141a57500
namespace ns_hkbInternal_hks_Preprocessor_onConstructorListFieldStart {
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
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x5c, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onConstructorListFieldStart

// @f4 0x141a57570
namespace ns_hkbInternal_hks_Preprocessor_onConstructorNextField {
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
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x5b, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onConstructorNextField

// @f4 0x141a575e0
namespace ns_hkbInternal_hks_Preprocessor_onConstructorStart {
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
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x59, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onConstructorStart

// @f4 0x141a57650
namespace ns_hkbInternal_hks_Preprocessor_onDefstruct {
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
        virtual void Slot084();
        virtual void Slot085();
        virtual void Slot086();
        virtual void Slot087();
        virtual void Slot088();
        virtual void Slot089();
        virtual void Slot090();
        virtual void Slot091();
        virtual void Slot092();
        virtual void Slot093();
        virtual void Slot094();
        virtual void Slot095();
        virtual void Slot096();
        virtual void Slot097();
        virtual void Slot098();
        virtual void Slot099();
        virtual void Slot100();
        virtual void Slot101();
        virtual void Slot102();
        virtual void Slot103();
        virtual void Slot104();
        virtual void Slot105();
        virtual void Slot106();
        virtual void Slot107();
        virtual void Slot108();
        virtual void Slot109();
        virtual void Slot110();
        virtual void Slot111();
        virtual void Slot112();
        virtual void Slot113();
        virtual void Slot114();
        virtual void Slot115();
        virtual void Slot116();
        virtual void Slot117();
        virtual void Slot118();
        virtual void Slot119();
        virtual void Slot120();
        virtual void Slot121();
        virtual void Slot122();
        virtual void Slot123();
        virtual void Slot124();
        virtual void Slot125();
        virtual void Slot126();
        virtual void Slot127();
        virtual void Slot128();
        virtual void Slot129();
        virtual void Slot130();
        virtual void Slot131();
        virtual void Slot132();
        virtual void Slot133();
        virtual void Slot134();
        virtual void Slot135();
        virtual void Slot136();
        virtual void Slot137();
        virtual void Slot138();
            virtual void onDefstruct(InternString* arg1);
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONDEFSTRUCT = 0x86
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

            virtual void onDefstruct(InternString* arg1);

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a57650
        void Preprocessor::onDefstruct(InternString* arg1)
        {
            Action t;
            t.initString(ACTION_ONDEFSTRUCT, m_stateInterface, arg1);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onDefstruct(arg1);
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onDefstruct

// @f4 0x141a576e0
namespace ns_hkbInternal_hks_Preprocessor_onDefstructBacktable {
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
    virtual void v_pad_105() {}
    virtual void v_pad_106() {}
    virtual void v_pad_107() {}
    virtual void v_pad_108() {}
    virtual void v_pad_109() {}
    virtual void v_pad_110() {}
    virtual void v_pad_111() {}
    virtual void v_pad_112() {}
    virtual void v_pad_113() {}
    virtual void v_pad_114() {}
    virtual void v_pad_115() {}
    virtual void v_pad_116() {}
    virtual void v_pad_117() {}
    virtual void v_pad_118() {}
    virtual void v_pad_119() {}
    virtual void v_pad_120() {}
    virtual void v_pad_121() {}
    virtual void v_pad_122() {}
    virtual void v_pad_123() {}
    virtual void v_pad_124() {}
    virtual void v_pad_125() {}
    virtual void v_pad_126() {}
    virtual void v_pad_127() {}
    virtual void v_pad_128() {}
    virtual void v_pad_129() {}
    virtual void v_pad_130() {}
    virtual void v_pad_131() {}
    virtual void v_pad_132() {}
    virtual void v_pad_133() {}
    virtual void v_pad_134() {}
    virtual void v_pad_135() {}
    virtual void v_pad_136() {}
    virtual void v_pad_137() {}
    virtual void v_pad_138() {}
    virtual void v_pad_139() {}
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
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x87, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onDefstructBacktable

// @f4 0x141a57750
namespace ns_hkbInternal_hks_Preprocessor_onDefstructDefSlot {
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
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual void v140();
    virtual void v141();
    virtual void onDefstructDefSlot(InternString* arg1, InternString* arg2);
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
    virtual void onDefstructDefSlot(InternString* arg1, InternString* arg2);

    void* m_state;
    CompilerStateInterface* m_stateInterface;
    CompilerParseAcceptor* m_nextAcceptor;
};

} }

// src: PC_PDB_2019 0x141a57750
void hkbInternal::hks::Preprocessor::onDefstructDefSlot(InternString* arg1, InternString* arg2)
{
    Action t;
    t.initStringString((ActionType)0x89, m_stateInterface, arg1, arg2);
    if (onIncomingAction(t))
        m_nextAcceptor->onDefstructDefSlot(arg1, arg2);
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onDefstructDefSlot

// @f4 0x141a577f0
namespace ns_hkbInternal_hks_Preprocessor_onDefstructEnd {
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
    virtual void v_pad_105() {}
    virtual void v_pad_106() {}
    virtual void v_pad_107() {}
    virtual void v_pad_108() {}
    virtual void v_pad_109() {}
    virtual void v_pad_110() {}
    virtual void v_pad_111() {}
    virtual void v_pad_112() {}
    virtual void v_pad_113() {}
    virtual void v_pad_114() {}
    virtual void v_pad_115() {}
    virtual void v_pad_116() {}
    virtual void v_pad_117() {}
    virtual void v_pad_118() {}
    virtual void v_pad_119() {}
    virtual void v_pad_120() {}
    virtual void v_pad_121() {}
    virtual void v_pad_122() {}
    virtual void v_pad_123() {}
    virtual void v_pad_124() {}
    virtual void v_pad_125() {}
    virtual void v_pad_126() {}
    virtual void v_pad_127() {}
    virtual void v_pad_128() {}
    virtual void v_pad_129() {}
    virtual void v_pad_130() {}
    virtual void v_pad_131() {}
    virtual void v_pad_132() {}
    virtual void v_pad_133() {}
    virtual void v_pad_134() {}
    virtual void v_pad_135() {}
    virtual void v_pad_136() {}
    virtual void v_pad_137() {}
    virtual void v_pad_138() {}
    virtual void v_pad_139() {}
    virtual void v_pad_140() {}
    virtual void v_pad_141() {}
    virtual void v_pad_142() {}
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
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x8a, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onDefstructEnd

// @f4 0x141a57860
namespace ns_hkbInternal_hks_Preprocessor_onDefstructMetaslot {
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
        virtual void Slot084();
        virtual void Slot085();
        virtual void Slot086();
        virtual void Slot087();
        virtual void Slot088();
        virtual void Slot089();
        virtual void Slot090();
        virtual void Slot091();
        virtual void Slot092();
        virtual void Slot093();
        virtual void Slot094();
        virtual void Slot095();
        virtual void Slot096();
        virtual void Slot097();
        virtual void Slot098();
        virtual void Slot099();
        virtual void Slot100();
        virtual void Slot101();
        virtual void Slot102();
        virtual void Slot103();
        virtual void Slot104();
        virtual void Slot105();
        virtual void Slot106();
        virtual void Slot107();
        virtual void Slot108();
        virtual void Slot109();
        virtual void Slot110();
        virtual void Slot111();
        virtual void Slot112();
        virtual void Slot113();
        virtual void Slot114();
        virtual void Slot115();
        virtual void Slot116();
        virtual void Slot117();
        virtual void Slot118();
        virtual void Slot119();
        virtual void Slot120();
        virtual void Slot121();
        virtual void Slot122();
        virtual void Slot123();
        virtual void Slot124();
        virtual void Slot125();
        virtual void Slot126();
        virtual void Slot127();
        virtual void Slot128();
        virtual void Slot129();
        virtual void Slot130();
        virtual void Slot131();
        virtual void Slot132();
        virtual void Slot133();
        virtual void Slot134();
        virtual void Slot135();
        virtual void Slot136();
        virtual void Slot137();
        virtual void Slot138();
        virtual void Slot139();
        virtual void Slot140();
            virtual void onDefstructMetaslot(InternString* arg1);
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONDEFSTRUCTMETASLOT = 0x88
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

            virtual void onDefstructMetaslot(InternString* arg1);

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a57860
        void Preprocessor::onDefstructMetaslot(InternString* arg1)
        {
            Action t;
            t.initString(ACTION_ONDEFSTRUCTMETASLOT, m_stateInterface, arg1);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onDefstructMetaslot(arg1);
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onDefstructMetaslot

// @f4 0x141a578f0
namespace ns_hkbInternal_hks_Preprocessor_onElseEnd {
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
            virtual void onElseEnd();
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONELSEEND = 0xa
            };

            struct Action
            {
                Action() : m_flags(0x400024) {}

                void init(ActionType type, CompilerStateInterface* stateInterface);

                uint64_t m_type;
                uint64_t m_data;
                uint32_t m_flags;
                uint32_t unk14;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
            };

            virtual void onElseEnd();

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a578f0
        void Preprocessor::onElseEnd()
        {
            Action t;
            t.init(ACTION_ONELSEEND, m_stateInterface);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onElseEnd();
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onElseEnd

// @f4 0x141a57960
namespace ns_hkbInternal_hks_Preprocessor_onElseStart {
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
            virtual void onElseStart();
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONELSESTART = 0x9
            };

            struct Action
            {
                Action() : m_flags(0x400024) {}

                void init(ActionType type, CompilerStateInterface* stateInterface);

                uint64_t m_type;
                uint64_t m_data;
                uint32_t m_flags;
                uint32_t unk14;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
            };

            virtual void onElseStart();

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a57960
        void Preprocessor::onElseStart()
        {
            Action t;
            t.init(ACTION_ONELSESTART, m_stateInterface);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onElseStart();
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onElseStart

// @f4 0x141a579d0
namespace ns_hkbInternal_hks_Preprocessor_onElseifStart {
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
            virtual void onElseifStart();
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONELSEIFSTART = 0x8
            };

            struct Action
            {
                Action() : m_flags(0x400024) {}

                void init(ActionType type, CompilerStateInterface* stateInterface);

                uint64_t m_type;
                uint64_t m_data;
                uint32_t m_flags;
                uint32_t unk14;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
            };

            virtual void onElseifStart();

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a579d0
        void Preprocessor::onElseifStart()
        {
            Action t;
            t.init(ACTION_ONELSEIFSTART, m_stateInterface);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onElseifStart();
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onElseifStart

// @f4 0x141a57a40
namespace ns_hkbInternal_hks_Preprocessor_onEnterBlock {
namespace hkbInternal {
namespace hks {

class lua_State;
class CompilerStateInterface;
class InternString;

class CompilerParseAcceptor
{
public:
    virtual ~CompilerParseAcceptor();
    virtual void onParseStart();
    virtual void onParseEnd();
    virtual void onEnterBlock(int arg1);
};

class Preprocessor : public CompilerParseAcceptor
{
public:
    enum ActionType
    {
        E_onParseStart = 0,
        E_onParseEnd = 1,
        E_onEnterBlock = 2,
    };

    struct Action
    {
        void initBool(ActionType type, CompilerStateInterface* state, int value);

        ActionType m_type;
        unsigned int m_currentLine;
        unsigned int m_lastLine;
        int m_arg1;
        int m_tokenId;
        unsigned __int64 m_tokenValue;
        unsigned int m_arg2;
        unsigned int m_pad;
        unsigned int m_arg3;
        unsigned int m_pad2;
    };

    virtual void onEnterBlock(int arg1);

protected:
    int onIncomingAction(Action action);

private:
    lua_State* m_state;
    CompilerStateInterface* m_stateInterface;
    CompilerParseAcceptor* m_nextAcceptor;
};

}
}

int hkbInternal_hks_Preprocessor_onIncomingAction(hkbInternal::hks::Preprocessor* obj, hkbInternal::hks::Preprocessor::Action action);

// src: PC_PDB_2019 0x141a57a40
void hkbInternal::hks::Preprocessor::onEnterBlock(int arg1)
{
    Action t;
    t.m_tokenId = 0x400024;
    t.initBool(E_onEnterBlock, m_stateInterface, arg1);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(this, t))
        m_nextAcceptor->onEnterBlock(arg1);
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onEnterBlock

// @f4 0x141a57ac0
namespace ns_hkbInternal_hks_Preprocessor_onExpressionDots {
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
    virtual void v_pad_105() {}
    virtual void v_pad_106() {}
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
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x6a, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onExpressionDots

// @f4 0x141a57b30
namespace ns_hkbInternal_hks_Preprocessor_onExpressionEnd {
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
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x63, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onExpressionEnd

// @f4 0x141a57ba0
namespace ns_hkbInternal_hks_Preprocessor_onExpressionFalse {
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
    virtual void v_pad_105() {}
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
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x69, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onExpressionFalse

// @f4 0x141a57c10
namespace ns_hkbInternal_hks_Preprocessor_onExpressionIndexEnd {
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
    virtual void v_pad_105() {}
    virtual void v_pad_106() {}
    virtual void v_pad_107() {}
    virtual void v_pad_108() {}
    virtual void v_pad_109() {}
    virtual void v_pad_110() {}
    virtual void v_pad_111() {}
    virtual void v_pad_112() {}
    virtual void v_pad_113() {}
    virtual void v_pad_114() {}
    virtual void v_pad_115() {}
    virtual void v_pad_116() {}
    virtual void v_pad_117() {}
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
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x75, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onExpressionIndexEnd

// @f4 0x141a57c80
namespace ns_hkbInternal_hks_Preprocessor_onExpressionIndexStart {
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
    virtual void v_pad_105() {}
    virtual void v_pad_106() {}
    virtual void v_pad_107() {}
    virtual void v_pad_108() {}
    virtual void v_pad_109() {}
    virtual void v_pad_110() {}
    virtual void v_pad_111() {}
    virtual void v_pad_112() {}
    virtual void v_pad_113() {}
    virtual void v_pad_114() {}
    virtual void v_pad_115() {}
    virtual void v_pad_116() {}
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
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x74, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onExpressionIndexStart

// @f4 0x141a57cf0
namespace ns_hkbInternal_hks_Preprocessor_onExpressionIntLiteral {
// src: PC_PDB_2019 0x141a57cf0 (symbol map: hkbInternal::hks::Preprocessor::onExpressionIntLiteral(unsigned __int64, int);
//      Action::initUint64Tid, Preprocessor::onIncomingAction(Action) taking the action by value)

namespace hkbInternal {
namespace hks {

class CompilerStateInterface;

class CompilerParseAcceptor
{
public:
    virtual void Slot000() = 0;
    virtual void Slot001() = 0;
    virtual void Slot002() = 0;
    virtual void Slot003() = 0;
    virtual void Slot004() = 0;
    virtual void Slot005() = 0;
    virtual void Slot006() = 0;
    virtual void Slot007() = 0;
    virtual void Slot008() = 0;
    virtual void Slot009() = 0;
    virtual void Slot010() = 0;
    virtual void Slot011() = 0;
    virtual void Slot012() = 0;
    virtual void Slot013() = 0;
    virtual void Slot014() = 0;
    virtual void Slot015() = 0;
    virtual void Slot016() = 0;
    virtual void Slot017() = 0;
    virtual void Slot018() = 0;
    virtual void Slot019() = 0;
    virtual void Slot020() = 0;
    virtual void Slot021() = 0;
    virtual void Slot022() = 0;
    virtual void Slot023() = 0;
    virtual void Slot024() = 0;
    virtual void Slot025() = 0;
    virtual void Slot026() = 0;
    virtual void Slot027() = 0;
    virtual void Slot028() = 0;
    virtual void Slot029() = 0;
    virtual void Slot030() = 0;
    virtual void Slot031() = 0;
    virtual void Slot032() = 0;
    virtual void Slot033() = 0;
    virtual void Slot034() = 0;
    virtual void Slot035() = 0;
    virtual void Slot036() = 0;
    virtual void Slot037() = 0;
    virtual void Slot038() = 0;
    virtual void Slot039() = 0;
    virtual void Slot040() = 0;
    virtual void Slot041() = 0;
    virtual void Slot042() = 0;
    virtual void Slot043() = 0;
    virtual void Slot044() = 0;
    virtual void Slot045() = 0;
    virtual void Slot046() = 0;
    virtual void Slot047() = 0;
    virtual void Slot048() = 0;
    virtual void Slot049() = 0;
    virtual void Slot050() = 0;
    virtual void Slot051() = 0;
    virtual void Slot052() = 0;
    virtual void Slot053() = 0;
    virtual void Slot054() = 0;
    virtual void Slot055() = 0;
    virtual void Slot056() = 0;
    virtual void Slot057() = 0;
    virtual void Slot058() = 0;
    virtual void Slot059() = 0;
    virtual void Slot060() = 0;
    virtual void Slot061() = 0;
    virtual void Slot062() = 0;
    virtual void Slot063() = 0;
    virtual void Slot064() = 0;
    virtual void Slot065() = 0;
    virtual void Slot066() = 0;
    virtual void Slot067() = 0;
    virtual void Slot068() = 0;
    virtual void Slot069() = 0;
    virtual void Slot070() = 0;
    virtual void Slot071() = 0;
    virtual void Slot072() = 0;
    virtual void Slot073() = 0;
    virtual void Slot074() = 0;
    virtual void Slot075() = 0;
    virtual void Slot076() = 0;
    virtual void Slot077() = 0;
    virtual void Slot078() = 0;
    virtual void Slot079() = 0;
    virtual void Slot080() = 0;
    virtual void Slot081() = 0;
    virtual void Slot082() = 0;
    virtual void Slot083() = 0;
    virtual void Slot084() = 0;
    virtual void Slot085() = 0;
    virtual void Slot086() = 0;
    virtual void Slot087() = 0;
    virtual void Slot088() = 0;
    virtual void Slot089() = 0;
    virtual void Slot090() = 0;
    virtual void Slot091() = 0;
    virtual void Slot092() = 0;
    virtual void Slot093() = 0;
    virtual void Slot094() = 0;
    virtual void Slot095() = 0;
    virtual void Slot096() = 0;
    virtual void Slot097() = 0;
    virtual void Slot098() = 0;
    virtual void Slot099() = 0;
    virtual void Slot100() = 0;
    virtual void Slot101() = 0;
    virtual void Slot102() = 0;
    virtual void onExpressionIntLiteral(uint64_t value, int tid) = 0;
};

// src: PC_PDB_2019 0x141a57cf0
class Preprocessor : public CompilerParseAcceptor
{
public:
    enum ActionType
    {
        ACTION_EXPRESSION_INT_LITERAL = 0x66
    };

    struct Location
    {
        Location() : m_packed(0x400024) {}

        uint32_t m_packed;
        uint32_t unk04;
        uint64_t unk08;
    };

    struct Action
    {
        void initUint64Tid(ActionType type, CompilerStateInterface* state, uint64_t value, int tid);

        ActionType m_type;          // 00
        int m_line;                 // 04
        int m_column;               // 08
        Location m_where;  // 10
        uint64_t m_uint64;          // 20
        int m_tid;                  // 28
    };

    virtual void onExpressionIntLiteral(uint64_t value, int tid);

protected:
    int onIncomingAction(Action action);

    void* unk08;
    CompilerStateInterface* m_state;   // 10
    CompilerParseAcceptor* m_acceptor; // 18
};

void Preprocessor::onExpressionIntLiteral(uint64_t value, int tid)
{
    Action action;
    action.initUint64Tid(ACTION_EXPRESSION_INT_LITERAL, m_state, value, tid);
    if (onIncomingAction(action)) {
        m_acceptor->onExpressionIntLiteral(value, tid);
    }
}

}  // namespace hks
}  // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_Preprocessor_onExpressionIntLiteral

// @f4 0x141a57d90
namespace ns_hkbInternal_hks_Preprocessor_onExpressionListNext {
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
    virtual void v_pad_105() {}
    virtual void v_pad_106() {}
    virtual void v_pad_107() {}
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
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x6b, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onExpressionListNext

// @f4 0x141a57e00
namespace ns_hkbInternal_hks_Preprocessor_onExpressionNil {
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
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x67, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onExpressionNil

// @f4 0x141a57e70
namespace ns_hkbInternal_hks_Preprocessor_onExpressionNumber {
struct CompilerStateInterface;

struct CompilerParseAcceptor {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90() = 0;
    virtual void unk98() = 0;
    virtual void unka0() = 0;
    virtual void unka8() = 0;
    virtual void unkb0() = 0;
    virtual void unkb8() = 0;
    virtual void unkc0() = 0;
    virtual void unkc8() = 0;
    virtual void unkd0() = 0;
    virtual void unkd8() = 0;
    virtual void unke0() = 0;
    virtual void unke8() = 0;
    virtual void unkf0() = 0;
    virtual void unkf8() = 0;
    virtual void unk100() = 0;
    virtual void unk108() = 0;
    virtual void unk110() = 0;
    virtual void unk118() = 0;
    virtual void unk120() = 0;
    virtual void unk128() = 0;
    virtual void unk130() = 0;
    virtual void unk138() = 0;
    virtual void unk140() = 0;
    virtual void unk148() = 0;
    virtual void unk150() = 0;
    virtual void unk158() = 0;
    virtual void unk160() = 0;
    virtual void unk168() = 0;
    virtual void unk170() = 0;
    virtual void unk178() = 0;
    virtual void unk180() = 0;
    virtual void unk188() = 0;
    virtual void unk190() = 0;
    virtual void unk198() = 0;
    virtual void unk1a0() = 0;
    virtual void unk1a8() = 0;
    virtual void unk1b0() = 0;
    virtual void unk1b8() = 0;
    virtual void unk1c0() = 0;
    virtual void unk1c8() = 0;
    virtual void unk1d0() = 0;
    virtual void unk1d8() = 0;
    virtual void unk1e0() = 0;
    virtual void unk1e8() = 0;
    virtual void unk1f0() = 0;
    virtual void unk1f8() = 0;
    virtual void unk200() = 0;
    virtual void unk208() = 0;
    virtual void unk210() = 0;
    virtual void unk218() = 0;
    virtual void unk220() = 0;
    virtual void unk228() = 0;
    virtual void unk230() = 0;
    virtual void unk238() = 0;
    virtual void unk240() = 0;
    virtual void unk248() = 0;
    virtual void unk250() = 0;
    virtual void unk258() = 0;
    virtual void unk260() = 0;
    virtual void unk268() = 0;
    virtual void unk270() = 0;
    virtual void unk278() = 0;
    virtual void unk280() = 0;
    virtual void unk288() = 0;
    virtual void unk290() = 0;
    virtual void unk298() = 0;
    virtual void unk2a0() = 0;
    virtual void unk2a8() = 0;
    virtual void unk2b0() = 0;
    virtual void unk2b8() = 0;
    virtual void unk2c0() = 0;
    virtual void unk2c8() = 0;
    virtual void unk2d0() = 0;
    virtual void unk2d8() = 0;
    virtual void unk2e0() = 0;
    virtual void unk2e8() = 0;
    virtual void unk2f0() = 0;
    virtual void unk2f8() = 0;
    virtual void unk300() = 0;
    virtual void unk308() = 0;
    virtual void unk310() = 0;
    virtual void unk318() = 0;
    virtual void unk320() = 0;
    virtual void unk328(float value) = 0;
};

struct Action {
    uint8_t unk00[0x10];
    uint32_t unk10;
    uint8_t unk14[0x0c];
    uint8_t unk20[0x10];
};

struct Preprocessor {
    uint8_t unk00[0x10];
    CompilerStateInterface* stateInterface;
    CompilerParseAcceptor* nextAcceptor;
};

void hkbInternal_hks_Preprocessor_Action_initNumber(Action* action, int actionType, CompilerStateInterface* stateInterface, float value);
int hkbInternal_hks_Preprocessor_onIncomingAction(Preprocessor* self, Action action);

void hkbInternal_hks_Preprocessor_onExpressionNumber(Preprocessor* self, float value)
{
    Action action;
    action.unk10 = 0x400024;
    hkbInternal_hks_Preprocessor_Action_initNumber(&action, 100, self->stateInterface, value);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, action))
        self->nextAcceptor->unk328(value);
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onExpressionNumber

// @f4 0x141a57f00
namespace ns_hkbInternal_hks_Preprocessor_onExpressionStart {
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
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x62, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onExpressionStart

// @f4 0x141a57f70
namespace ns_hkbInternal_hks_Preprocessor_onExpressionString {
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
        virtual void Slot084();
        virtual void Slot085();
        virtual void Slot086();
        virtual void Slot087();
        virtual void Slot088();
        virtual void Slot089();
        virtual void Slot090();
        virtual void Slot091();
        virtual void Slot092();
        virtual void Slot093();
        virtual void Slot094();
        virtual void Slot095();
        virtual void Slot096();
        virtual void Slot097();
        virtual void Slot098();
        virtual void Slot099();
        virtual void Slot100();
        virtual void Slot101();
            virtual void onExpressionString(InternString* arg1);
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONEXPRESSIONSTRING = 0x65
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

            virtual void onExpressionString(InternString* arg1);

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a57f70
        void Preprocessor::onExpressionString(InternString* arg1)
        {
            Action t;
            t.initString(ACTION_ONEXPRESSIONSTRING, m_stateInterface, arg1);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onExpressionString(arg1);
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onExpressionString

// @f4 0x141a59060
namespace ns_hkbInternal_hks_Preprocessor_onFunctionArgumentsStart {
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
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x4f, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onFunctionArgumentsStart

// @f4 0x141a590d0
namespace ns_hkbInternal_hks_Preprocessor_onFunctionArgumentsTable {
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
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x52, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onFunctionArgumentsTable

// @f4 0x141a59140
namespace ns_hkbInternal_hks_Preprocessor_onFunctionBodyEnd {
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
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x39, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onFunctionBodyEnd

// @f4 0x141a591b0
namespace ns_hkbInternal_hks_Preprocessor_onFunctionBodyStart {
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
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x38, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onFunctionBodyStart

// @f4 0x141a59220
namespace ns_hkbInternal_hks_Preprocessor_onFunctionBodystatEnd {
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
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x57, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onFunctionBodystatEnd

// @f4 0x141a59290
namespace ns_hkbInternal_hks_Preprocessor_onFunctionBodystatStart {
struct Message
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct Object
{
    virtual void unk000() = 0;
    virtual void unk008() = 0;
    virtual void unk010() = 0;
    virtual void unk018() = 0;
    virtual void unk020() = 0;
    virtual void unk028() = 0;
    virtual void unk030() = 0;
    virtual void unk038() = 0;
    virtual void unk040() = 0;
    virtual void unk048() = 0;
    virtual void unk050() = 0;
    virtual void unk058() = 0;
    virtual void unk060() = 0;
    virtual void unk068() = 0;
    virtual void unk070() = 0;
    virtual void unk078() = 0;
    virtual void unk080() = 0;
    virtual void unk088() = 0;
    virtual void unk090() = 0;
    virtual void unk098() = 0;
    virtual void unk0a0() = 0;
    virtual void unk0a8() = 0;
    virtual void unk0b0() = 0;
    virtual void unk0b8() = 0;
    virtual void unk0c0() = 0;
    virtual void unk0c8() = 0;
    virtual void unk0d0() = 0;
    virtual void unk0d8() = 0;
    virtual void unk0e0() = 0;
    virtual void unk0e8() = 0;
    virtual void unk0f0() = 0;
    virtual void unk0f8() = 0;
    virtual void unk100() = 0;
    virtual void unk108() = 0;
    virtual void unk110() = 0;
    virtual void unk118() = 0;
    virtual void unk120() = 0;
    virtual void unk128() = 0;
    virtual void unk130() = 0;
    virtual void unk138() = 0;
    virtual void unk140() = 0;
    virtual void unk148() = 0;
    virtual void unk150() = 0;
    virtual void unk158() = 0;
    virtual void unk160() = 0;
    virtual void unk168() = 0;
    virtual void unk170() = 0;
    virtual void unk178() = 0;
    virtual void unk180() = 0;
    virtual void unk188() = 0;
    virtual void unk190() = 0;
    virtual void unk198() = 0;
    virtual void unk1a0() = 0;
    virtual void unk1a8() = 0;
    virtual void unk1b0() = 0;
    virtual void unk1b8() = 0;
    virtual void unk1c0() = 0;
    virtual void unk1c8() = 0;
    virtual void unk1d0() = 0;
    virtual void unk1d8() = 0;
    virtual void unk1e0() = 0;
    virtual void unk1e8() = 0;
    virtual void unk1f0() = 0;
    virtual void unk1f8() = 0;
    virtual void unk200() = 0;
    virtual void unk208() = 0;
    virtual void unk210() = 0;
    virtual void unk218() = 0;
    virtual void unk220() = 0;
    virtual void unk228() = 0;
    virtual void unk230() = 0;
    virtual void unk238() = 0;
    virtual void unk240() = 0;
    virtual void unk248() = 0;
    virtual void unk250() = 0;
    virtual void unk258() = 0;
    virtual void unk260() = 0;
    virtual void unk268() = 0;
    virtual void unk270() = 0;
    virtual void unk278() = 0;
    virtual void unk280() = 0;
    virtual void unk288() = 0;
    virtual void unk290() = 0;
    virtual void unk298() = 0;
    virtual void unk2a0() = 0;
    virtual void unk2a8() = 0;
    virtual void unk2b0() = 0;
    virtual void unk2b8(uint32_t arg2, uint32_t arg3) = 0;
};

struct Owner
{
    uint64_t unk00;
    uint64_t unk08;
    void* context;
    Object* callback;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_initBoolUint(Message* message, uint32_t kind, void* context, uint32_t arg2, uint32_t arg3);
extern "C" int hkbInternal_hks_Preprocessor_onIncomingAction(Owner* owner, Message message);

void hkbInternal_hks_Preprocessor_onFunctionBodystatStart(Owner* owner, uint32_t arg2, uint32_t arg3)
{
    Message message;
    message.unk10 = 0x400024;
    hkbInternal_hks_Preprocessor_Action_initBoolUint(&message, 0x56, owner->context, arg2, arg3);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(owner, message))
        owner->callback->unk2b8(arg2, arg3);
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onFunctionBodystatStart

// @f4 0x141a59330
namespace ns_hkbInternal_hks_Preprocessor_onFunctionCall {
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
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x3a, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onFunctionCall

// @f4 0x141a593a0
namespace ns_hkbInternal_hks_Preprocessor_onFunctionEnd {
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
            virtual void onFunctionEnd(unsigned int arg1);
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONFUNCTIONEND = 0x2f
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

            virtual void onFunctionEnd(unsigned int arg1);

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a593a0
        void Preprocessor::onFunctionEnd(unsigned int arg1)
        {
            Action t;
            t.initUint(ACTION_ONFUNCTIONEND, m_stateInterface, arg1);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onFunctionEnd(arg1);
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onFunctionEnd

// @f4 0x141a59420
namespace ns_hkbInternal_hks_Preprocessor_onFunctionFirstName {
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
            virtual void onFunctionFirstName(InternString* arg1);
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONFUNCTIONFIRSTNAME = 0x30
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

            virtual void onFunctionFirstName(InternString* arg1);

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a59420
        void Preprocessor::onFunctionFirstName(InternString* arg1)
        {
            Action t;
            t.initString(ACTION_ONFUNCTIONFIRSTNAME, m_stateInterface, arg1);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onFunctionFirstName(arg1);
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onFunctionFirstName

// @f4 0x141a594b0
namespace ns_hkbInternal_hks_Preprocessor_onFunctionNameField {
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
            virtual void onFunctionNameField(InternString* arg1);
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONFUNCTIONNAMEFIELD = 0x31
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

            virtual void onFunctionNameField(InternString* arg1);

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a594b0
        void Preprocessor::onFunctionNameField(InternString* arg1)
        {
            Action t;
            t.initString(ACTION_ONFUNCTIONNAMEFIELD, m_stateInterface, arg1);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onFunctionNameField(arg1);
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onFunctionNameField

// @f4 0x141a59540
namespace ns_hkbInternal_hks_Preprocessor_onFunctionNameParsed {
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
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x58, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onFunctionNameParsed

// @f4 0x141a595b0
namespace ns_hkbInternal_hks_Preprocessor_onFunctionNeedsSelf {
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
            virtual void onFunctionNeedsSelf(InternString* arg1);
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONFUNCTIONNEEDSSELF = 0x32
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

            virtual void onFunctionNeedsSelf(InternString* arg1);

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a595b0
        void Preprocessor::onFunctionNeedsSelf(InternString* arg1)
        {
            Action t;
            t.initString(ACTION_ONFUNCTIONNEEDSSELF, m_stateInterface, arg1);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onFunctionNeedsSelf(arg1);
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onFunctionNeedsSelf

// @f4 0x141a59640
namespace ns_hkbInternal_hks_Preprocessor_onFunctionParam {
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
            virtual void onFunctionParam(InternString* arg1);
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONFUNCTIONPARAM = 0x35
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

            virtual void onFunctionParam(InternString* arg1);

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a59640
        void Preprocessor::onFunctionParam(InternString* arg1)
        {
            Action t;
            t.initString(ACTION_ONFUNCTIONPARAM, m_stateInterface, arg1);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onFunctionParam(arg1);
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onFunctionParam

// @f4 0x141a596d0
namespace ns_hkbInternal_hks_Preprocessor_onFunctionParamTyped {
// src: PC_PDB_2019 0x141a596d0
namespace hkbInternal { namespace hks {

class InternString;
class CompilerStateInterface;

class CompilerParseAcceptor
{
public:
    virtual ~CompilerParseAcceptor();
};

struct AcceptorSlots
{
    struct VTable
    {
        void* slots[137];
        void (*Callback)(AcceptorSlots* self, InternString* arg1, InternString* arg2); // +0x448
    };
    VTable* vtbl;
};

class Preprocessor : public CompilerParseAcceptor
{
public:
    enum ActionType { ACTION_onFunctionParamTyped = 0x8f };
    struct Action
    {
        void* m_data0;
        void* m_data8;
        int m_token;
        int m_pad14;
        void* m_data18;
        void* m_data20;
        void* m_data28;
        void initStringString(ActionType type, CompilerStateInterface* state, InternString* s1, InternString* s2);
    };

    virtual void onFunctionParamTyped(InternString* arg1, InternString* arg2);

    void* m_pad08;
    CompilerStateInterface* m_state;        // +0x10
    AcceptorSlots* m_acceptor;        // +0x18
protected:
    int onIncomingAction(Action a);
};

void Preprocessor::onFunctionParamTyped(InternString* arg1, InternString* arg2)
{
    Action t;
    t.m_token = 0x400024;
    t.initStringString(ACTION_onFunctionParamTyped, m_state, arg1, arg2);
    if (onIncomingAction(t))
        m_acceptor->vtbl->Callback(m_acceptor, arg1, arg2);
}

} }
}   // namespace ns_hkbInternal_hks_Preprocessor_onFunctionParamTyped

// @f4 0x141a59770
namespace ns_hkbInternal_hks_Preprocessor_onFunctionParamVararg {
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
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x36, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onFunctionParamVararg

// @f4 0x141a597e0
namespace ns_hkbInternal_hks_Preprocessor_onFunctionStart {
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
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x2e, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onFunctionStart

// @f4 0x141a59850
namespace ns_hkbInternal_hks_Preprocessor_onIfBranch {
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
            virtual void onIfBranch();
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONIFBRANCH = 0x4
            };

            struct Action
            {
                Action() : m_flags(0x400024) {}

                void init(ActionType type, CompilerStateInterface* stateInterface);

                uint64_t m_type;
                uint64_t m_data;
                uint32_t m_flags;
                uint32_t unk14;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
            };

            virtual void onIfBranch();

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a59850
        void Preprocessor::onIfBranch()
        {
            Action t;
            t.init(ACTION_ONIFBRANCH, m_stateInterface);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onIfBranch();
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onIfBranch

// @f4 0x141a598c0
namespace ns_hkbInternal_hks_Preprocessor_onIfEnd {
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
            virtual void onIfEnd();
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONIFEND = 0xb
            };

            struct Action
            {
                Action() : m_flags(0x400024) {}

                void init(ActionType type, CompilerStateInterface* stateInterface);

                uint64_t m_type;
                uint64_t m_data;
                uint32_t m_flags;
                uint32_t unk14;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
            };

            virtual void onIfEnd();

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a598c0
        void Preprocessor::onIfEnd()
        {
            Action t;
            t.init(ACTION_ONIFEND, m_stateInterface);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onIfEnd();
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onIfEnd

// @f4 0x141a59930
namespace ns_hkbInternal_hks_Preprocessor_onIfStart {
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
            virtual void onIfStart();
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONIFSTART = 0x7
            };

            struct Action
            {
                Action() : m_flags(0x400024) {}

                void init(ActionType type, CompilerStateInterface* stateInterface);

                uint64_t m_type;
                uint64_t m_data;
                uint32_t m_flags;
                uint32_t unk14;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
            };

            virtual void onIfStart();

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a59930
        void Preprocessor::onIfStart()
        {
            Action t;
            t.init(ACTION_ONIFSTART, m_stateInterface);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onIfStart();
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onIfStart

// @f4 0x141a599a0
namespace ns_hkbInternal_hks_Preprocessor_onIfThenEnd {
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
            virtual void onIfThenEnd();
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONIFTHENEND = 0x6
            };

            struct Action
            {
                Action() : m_flags(0x400024) {}

                void init(ActionType type, CompilerStateInterface* stateInterface);

                uint64_t m_type;
                uint64_t m_data;
                uint32_t m_flags;
                uint32_t unk14;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
            };

            virtual void onIfThenEnd();

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a599a0
        void Preprocessor::onIfThenEnd()
        {
            Action t;
            t.init(ACTION_ONIFTHENEND, m_stateInterface);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onIfThenEnd();
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onIfThenEnd

// @f4 0x141a59a10
namespace ns_hkbInternal_hks_Preprocessor_onIfThenStart {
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
            virtual void onIfThenStart();
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONIFTHENSTART = 0x5
            };

            struct Action
            {
                Action() : m_flags(0x400024) {}

                void init(ActionType type, CompilerStateInterface* stateInterface);

                uint64_t m_type;
                uint64_t m_data;
                uint32_t m_flags;
                uint32_t unk14;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
            };

            virtual void onIfThenStart();

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a59a10
        void Preprocessor::onIfThenStart()
        {
            Action t;
            t.init(ACTION_ONIFTHENSTART, m_stateInterface);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onIfThenStart();
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onIfThenStart

// @f4 0x141a59a80
namespace ns_hkbInternal_hks_Preprocessor_onIndexEnd {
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
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x4e, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onIndexEnd

// @f4 0x141a59af0
namespace ns_hkbInternal_hks_Preprocessor_onIndexStart {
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
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x4d, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onIndexStart

// @f4 0x141a59b60
namespace ns_hkbInternal_hks_Preprocessor_onInfixOperatorEnd {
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
        virtual void Slot084();
        virtual void Slot085();
        virtual void Slot086();
        virtual void Slot087();
        virtual void Slot088();
        virtual void Slot089();
        virtual void Slot090();
        virtual void Slot091();
        virtual void Slot092();
        virtual void Slot093();
        virtual void Slot094();
        virtual void Slot095();
        virtual void Slot096();
        virtual void Slot097();
        virtual void Slot098();
        virtual void Slot099();
        virtual void Slot100();
        virtual void Slot101();
        virtual void Slot102();
        virtual void Slot103();
        virtual void Slot104();
        virtual void Slot105();
        virtual void Slot106();
        virtual void Slot107();
        virtual void Slot108();
        virtual void Slot109();
        virtual void Slot110();
        virtual void Slot111();
        virtual void Slot112();
        virtual void Slot113();
        virtual void Slot114();
            virtual void onInfixOperatorEnd(unsigned int arg1);
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONINFIXOPERATOREND = 0x72
            };

            struct Action
            {
                Action() : m_flags(0x400024) {}

                void initBinOpr(ActionType type, CompilerStateInterface* stateInterface, unsigned int value);

                uint64_t m_type;
                uint64_t m_data;
                uint32_t m_flags;
                uint32_t unk14;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
            };

            virtual void onInfixOperatorEnd(unsigned int arg1);

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a59b60
        void Preprocessor::onInfixOperatorEnd(unsigned int arg1)
        {
            Action t;
            t.initBinOpr(ACTION_ONINFIXOPERATOREND, m_stateInterface, arg1);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onInfixOperatorEnd(arg1);
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onInfixOperatorEnd

// @f4 0x141a59be0
namespace ns_hkbInternal_hks_Preprocessor_onInfixOperatorStart {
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
        virtual void Slot084();
        virtual void Slot085();
        virtual void Slot086();
        virtual void Slot087();
        virtual void Slot088();
        virtual void Slot089();
        virtual void Slot090();
        virtual void Slot091();
        virtual void Slot092();
        virtual void Slot093();
        virtual void Slot094();
        virtual void Slot095();
        virtual void Slot096();
        virtual void Slot097();
        virtual void Slot098();
        virtual void Slot099();
        virtual void Slot100();
        virtual void Slot101();
        virtual void Slot102();
        virtual void Slot103();
        virtual void Slot104();
        virtual void Slot105();
        virtual void Slot106();
        virtual void Slot107();
        virtual void Slot108();
        virtual void Slot109();
        virtual void Slot110();
        virtual void Slot111();
        virtual void Slot112();
        virtual void Slot113();
            virtual void onInfixOperatorStart(unsigned int arg1);
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONINFIXOPERATORSTART = 0x71
            };

            struct Action
            {
                Action() : m_flags(0x400024) {}

                void initBinOpr(ActionType type, CompilerStateInterface* stateInterface, unsigned int value);

                uint64_t m_type;
                uint64_t m_data;
                uint32_t m_flags;
                uint32_t unk14;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
            };

            virtual void onInfixOperatorStart(unsigned int arg1);

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a59be0
        void Preprocessor::onInfixOperatorStart(unsigned int arg1)
        {
            Action t;
            t.initBinOpr(ACTION_ONINFIXOPERATORSTART, m_stateInterface, arg1);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onInfixOperatorStart(arg1);
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onInfixOperatorStart

// @f4 0x141a59c60
namespace ns_hkbInternal_hks_Preprocessor_onLeaveBlock {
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
            virtual void onLeaveBlock();
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONLEAVEBLOCK = 0x3
            };

            struct Action
            {
                Action() : m_flags(0x400024) {}

                void init(ActionType type, CompilerStateInterface* stateInterface);

                uint64_t m_type;
                uint64_t m_data;
                uint32_t m_flags;
                uint32_t unk14;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
            };

            virtual void onLeaveBlock();

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a59c60
        void Preprocessor::onLeaveBlock()
        {
            Action t;
            t.init(ACTION_ONLEAVEBLOCK, m_stateInterface);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onLeaveBlock();
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onLeaveBlock

// @f4 0x141a59cd0
namespace ns_hkbInternal_hks_Preprocessor_onLocalDefAssignmentEnd {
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
            virtual void onLocalDefAssignmentEnd(unsigned int arg1);
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONLOCALDEFASSIGNMENTEND = 0x42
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

            virtual void onLocalDefAssignmentEnd(unsigned int arg1);

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a59cd0
        void Preprocessor::onLocalDefAssignmentEnd(unsigned int arg1)
        {
            Action t;
            t.initUint(ACTION_ONLOCALDEFASSIGNMENTEND, m_stateInterface, arg1);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onLocalDefAssignmentEnd(arg1);
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onLocalDefAssignmentEnd

// @f4 0x141a59d50
namespace ns_hkbInternal_hks_Preprocessor_onLocalDefAssignmentStart {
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
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x41, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onLocalDefAssignmentStart

// @f4 0x141a59dc0
namespace ns_hkbInternal_hks_Preprocessor_onLocalDefEnd {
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
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x3f, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onLocalDefEnd

// @f4 0x141a59e30
namespace ns_hkbInternal_hks_Preprocessor_onLocalDefNoAssignment {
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
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x43, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onLocalDefNoAssignment

// @f4 0x141a59ea0
namespace ns_hkbInternal_hks_Preprocessor_onLocalDefStart {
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
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x3e, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onLocalDefStart

// @f4 0x141a59f10
namespace ns_hkbInternal_hks_Preprocessor_onLocalDefined {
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
            virtual void onLocalDefined(InternString* arg1);
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONLOCALDEFINED = 0x40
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

            virtual void onLocalDefined(InternString* arg1);

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a59f10
        void Preprocessor::onLocalDefined(InternString* arg1)
        {
            Action t;
            t.initString(ACTION_ONLOCALDEFINED, m_stateInterface, arg1);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onLocalDefined(arg1);
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onLocalDefined

// @f4 0x141a59fa0
namespace ns_hkbInternal_hks_Preprocessor_onLocalDefinedTyped {
// src: PC_PDB_2019 0x141a59fa0
namespace hkbInternal { namespace hks {

class InternString;
class CompilerStateInterface;

class CompilerParseAcceptor
{
public:
    virtual ~CompilerParseAcceptor();
};

struct AcceptorSlots
{
    struct VTable
    {
        void* slots[138];
        void (*Callback)(AcceptorSlots* self, InternString* arg1, InternString* arg2); // +0x450
    };
    VTable* vtbl;
};

class Preprocessor : public CompilerParseAcceptor
{
public:
    enum ActionType { ACTION_onLocalDefinedTyped = 0x90 };
    struct Action
    {
        void* m_data0;
        void* m_data8;
        int m_token;
        int m_pad14;
        void* m_data18;
        void* m_data20;
        void* m_data28;
        void initStringString(ActionType type, CompilerStateInterface* state, InternString* s1, InternString* s2);
    };

    virtual void onLocalDefinedTyped(InternString* arg1, InternString* arg2);

    void* m_pad08;
    CompilerStateInterface* m_state;        // +0x10
    AcceptorSlots* m_acceptor;        // +0x18
protected:
    int onIncomingAction(Action a);
};

void Preprocessor::onLocalDefinedTyped(InternString* arg1, InternString* arg2)
{
    Action t;
    t.m_token = 0x400024;
    t.initStringString(ACTION_onLocalDefinedTyped, m_state, arg1, arg2);
    if (onIncomingAction(t))
        m_acceptor->vtbl->Callback(m_acceptor, arg1, arg2);
}

} }
}   // namespace ns_hkbInternal_hks_Preprocessor_onLocalDefinedTyped

// @f4 0x141a5a040
namespace ns_hkbInternal_hks_Preprocessor_onLocalFunctionEnd {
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
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x3d, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onLocalFunctionEnd

// @f4 0x141a5a0b0
namespace ns_hkbInternal_hks_Preprocessor_onLocalFunctionName {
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
            virtual void onLocalFunctionName(InternString* arg1);
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONLOCALFUNCTIONNAME = 0x3c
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

            virtual void onLocalFunctionName(InternString* arg1);

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a5a0b0
        void Preprocessor::onLocalFunctionName(InternString* arg1)
        {
            Action t;
            t.initString(ACTION_ONLOCALFUNCTIONNAME, m_stateInterface, arg1);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onLocalFunctionName(arg1);
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onLocalFunctionName

// @f4 0x141a5a140
namespace ns_hkbInternal_hks_Preprocessor_onLocalFunctionStart {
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
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x3b, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onLocalFunctionStart

// @f4 0x141a5a1b0
namespace ns_hkbInternal_hks_Preprocessor_onMkStructEnd {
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
    virtual void v_pad_105() {}
    virtual void v_pad_106() {}
    virtual void v_pad_107() {}
    virtual void v_pad_108() {}
    virtual void v_pad_109() {}
    virtual void v_pad_110() {}
    virtual void v_pad_111() {}
    virtual void v_pad_112() {}
    virtual void v_pad_113() {}
    virtual void v_pad_114() {}
    virtual void v_pad_115() {}
    virtual void v_pad_116() {}
    virtual void v_pad_117() {}
    virtual void v_pad_118() {}
    virtual void v_pad_119() {}
    virtual void v_pad_120() {}
    virtual void v_pad_121() {}
    virtual void v_pad_122() {}
    virtual void v_pad_123() {}
    virtual void v_pad_124() {}
    virtual void v_pad_125() {}
    virtual void v_pad_126() {}
    virtual void v_pad_127() {}
    virtual void v_pad_128() {}
    virtual void v_pad_129() {}
    virtual void v_pad_130() {}
    virtual void v_pad_131() {}
    virtual void v_pad_132() {}
    virtual void v_pad_133() {}
    virtual void v_pad_134() {}
    virtual void v_pad_135() {}
    virtual void v_pad_136() {}
    virtual void v_pad_137() {}
    virtual void v_pad_138() {}
    virtual void v_pad_139() {}
    virtual void v_pad_140() {}
    virtual void v_pad_141() {}
    virtual void v_pad_142() {}
    virtual void v_pad_143() {}
    virtual void v_pad_144() {}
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
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x8c, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onMkStructEnd

// @f4 0x141a5a220
namespace ns_hkbInternal_hks_Preprocessor_onMkStructStart {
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
        virtual void Slot084();
        virtual void Slot085();
        virtual void Slot086();
        virtual void Slot087();
        virtual void Slot088();
        virtual void Slot089();
        virtual void Slot090();
        virtual void Slot091();
        virtual void Slot092();
        virtual void Slot093();
        virtual void Slot094();
        virtual void Slot095();
        virtual void Slot096();
        virtual void Slot097();
        virtual void Slot098();
        virtual void Slot099();
        virtual void Slot100();
        virtual void Slot101();
        virtual void Slot102();
        virtual void Slot103();
        virtual void Slot104();
        virtual void Slot105();
        virtual void Slot106();
        virtual void Slot107();
        virtual void Slot108();
        virtual void Slot109();
        virtual void Slot110();
        virtual void Slot111();
        virtual void Slot112();
        virtual void Slot113();
        virtual void Slot114();
        virtual void Slot115();
        virtual void Slot116();
        virtual void Slot117();
        virtual void Slot118();
        virtual void Slot119();
        virtual void Slot120();
        virtual void Slot121();
        virtual void Slot122();
        virtual void Slot123();
        virtual void Slot124();
        virtual void Slot125();
        virtual void Slot126();
        virtual void Slot127();
        virtual void Slot128();
        virtual void Slot129();
        virtual void Slot130();
        virtual void Slot131();
        virtual void Slot132();
        virtual void Slot133();
        virtual void Slot134();
        virtual void Slot135();
        virtual void Slot136();
        virtual void Slot137();
        virtual void Slot138();
        virtual void Slot139();
        virtual void Slot140();
        virtual void Slot141();
        virtual void Slot142();
        virtual void Slot143();
            virtual void onMkStructStart(InternString* arg1);
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONMKSTRUCTSTART = 0x8b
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

            virtual void onMkStructStart(InternString* arg1);

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a5a220
        void Preprocessor::onMkStructStart(InternString* arg1)
        {
            Action t;
            t.initString(ACTION_ONMKSTRUCTSTART, m_stateInterface, arg1);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onMkStructStart(arg1);
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onMkStructStart

// @f4 0x141a5a2b0
namespace ns_hkbInternal_hks_Preprocessor_onParseEnd {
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
            virtual void onParseEnd();
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONPARSEEND = 0x1
            };

            struct Action
            {
                Action() : m_flags(0x400024) {}

                void init(ActionType type, CompilerStateInterface* stateInterface);

                uint64_t m_type;
                uint64_t m_data;
                uint32_t m_flags;
                uint32_t unk14;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
            };

            virtual void onParseEnd();

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a5a2b0
        void Preprocessor::onParseEnd()
        {
            Action t;
            t.init(ACTION_ONPARSEEND, m_stateInterface);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onParseEnd();
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onParseEnd

// @f4 0x141a5a320
namespace ns_hkbInternal_hks_Preprocessor_onParseStart {
namespace hkbInternal { namespace hks {
class CompilerStateInterface;
class CompilerParseAcceptor {
public:
    virtual ~CompilerParseAcceptor();
    virtual void onParseStart();
};
class Preprocessor : public CompilerParseAcceptor {
public:
    enum ActionType { ACTION_PARSE_START = 0 };
    struct Action {
        Action() : m_flags(0x400024) {}
        void init(ActionType type, CompilerStateInterface* state);
        uint64_t m_a, m_b;
        uint32_t m_flags;   // 10
        uint32_t m_pad14;
        uint64_t m_c, m_d, m_e;
    };
    virtual void onParseStart();
protected:
    int onIncomingAction(Action action);
public:
    uint64_t m_unk08;
    CompilerStateInterface* m_compilerState;   // 10
    CompilerParseAcceptor* m_next;             // 18
};
}}

// src: PC_PDB_2019 0x141a5a320
void hkbInternal::hks::Preprocessor::onParseStart() {
    Action action;
    action.init(ACTION_PARSE_START, m_compilerState);
    if (onIncomingAction(action))
        m_next->onParseStart();
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onParseStart

// @f4 0x141a5a390
namespace ns_hkbInternal_hks_Preprocessor_onPrefixIdent {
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
            virtual void onPrefixIdent(InternString* arg1);
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONPREFIXIDENT = 0x4a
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

            virtual void onPrefixIdent(InternString* arg1);

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a5a390
        void Preprocessor::onPrefixIdent(InternString* arg1)
        {
            Action t;
            t.initString(ACTION_ONPREFIXIDENT, m_stateInterface, arg1);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onPrefixIdent(arg1);
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onPrefixIdent

// @f4 0x141a5a420
namespace ns_hkbInternal_hks_Preprocessor_onPrefixSubExpressionEnd {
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
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x49, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onPrefixSubExpressionEnd

// @f4 0x141a5a490
namespace ns_hkbInternal_hks_Preprocessor_onPrefixSubExpressionStart {
namespace hkbInternal {

struct lua_State;

namespace hks {

class CompilerStateInterface;

class CompilerParseAcceptor {
public:
    virtual ~CompilerParseAcceptor();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void onPrefixSubExpressionStart();
};

class Preprocessor : public CompilerParseAcceptor {
public:
    enum ActionType {
    };

    struct Action {
        Action() : m_flags(0x400024) {}
        void init(ActionType type, CompilerStateInterface* stateInterface);

        void* unk00;      // +0x00
        void* unk08;      // +0x08
        uint32_t m_flags; // +0x10
        uint32_t unk14;   // +0x14
        void* unk18;      // +0x18
        void* unk20;      // +0x20
        void* unk28;      // +0x28
    };

    virtual void onPrefixSubExpressionStart();

protected:
    int onIncomingAction(Action action);

public:
    lua_State* m_state;                        // +0x08
    CompilerStateInterface* m_stateInterface;  // +0x10
    CompilerParseAcceptor* m_nextAcceptor;     // +0x18
};

// Queues a prefix sub-expression start action and forwards the event when it is accepted.
void Preprocessor::onPrefixSubExpressionStart() // src: PC_PDB_2019 0x141a5a490
{
    Action t;
    t.init(static_cast<ActionType>(0x48), m_stateInterface);
    if (onIncomingAction(t)) {
        m_nextAcceptor->onPrefixSubExpressionStart();
    }
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_Preprocessor_onPrefixSubExpressionStart

// @f4 0x141a5a500
namespace ns_hkbInternal_hks_Preprocessor_onPrimaryExpressionEnd {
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
    virtual void v_pad_105() {}
    virtual void v_pad_106() {}
    virtual void v_pad_107() {}
    virtual void v_pad_108() {}
    virtual void v_pad_109() {}
    virtual void v_pad_110() {}
    virtual void v_pad_111() {}
    virtual void v_pad_112() {}
    virtual void v_pad_113() {}
    virtual void v_pad_114() {}
    virtual void v_pad_115() {}
    virtual void v_pad_116() {}
    virtual void v_pad_117() {}
    virtual void v_pad_118() {}
    virtual void v_pad_119() {}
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
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x77, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onPrimaryExpressionEnd

// @f4 0x141a5a570
namespace ns_hkbInternal_hks_Preprocessor_onPrimaryExpressionStart {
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
    virtual void v_pad_105() {}
    virtual void v_pad_106() {}
    virtual void v_pad_107() {}
    virtual void v_pad_108() {}
    virtual void v_pad_109() {}
    virtual void v_pad_110() {}
    virtual void v_pad_111() {}
    virtual void v_pad_112() {}
    virtual void v_pad_113() {}
    virtual void v_pad_114() {}
    virtual void v_pad_115() {}
    virtual void v_pad_116() {}
    virtual void v_pad_117() {}
    virtual void v_pad_118() {}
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
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x76, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onPrimaryExpressionStart

// @f4 0x141a5a5e0
namespace ns_hkbInternal_hks_Preprocessor_onRecordFieldAssignment {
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
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x61, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onRecordFieldAssignment

// @f4 0x141a5a650
namespace ns_hkbInternal_hks_Preprocessor_onRecordFieldEnd {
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
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x5f, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onRecordFieldEnd

// @f4 0x141a5a6c0
namespace ns_hkbInternal_hks_Preprocessor_onRecordFieldIdent {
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
        virtual void Slot084();
        virtual void Slot085();
        virtual void Slot086();
        virtual void Slot087();
        virtual void Slot088();
        virtual void Slot089();
        virtual void Slot090();
        virtual void Slot091();
        virtual void Slot092();
        virtual void Slot093();
        virtual void Slot094();
        virtual void Slot095();
        virtual void Slot096();
            virtual void onRecordFieldIdent(InternString* arg1);
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONRECORDFIELDIDENT = 0x60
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

            virtual void onRecordFieldIdent(InternString* arg1);

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a5a6c0
        void Preprocessor::onRecordFieldIdent(InternString* arg1)
        {
            Action t;
            t.initString(ACTION_ONRECORDFIELDIDENT, m_stateInterface, arg1);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onRecordFieldIdent(arg1);
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onRecordFieldIdent

// @f4 0x141a5a750
namespace ns_hkbInternal_hks_Preprocessor_onRecordFieldStart {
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
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x5e, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onRecordFieldStart

// @f4 0x141a5a7c0
namespace ns_hkbInternal_hks_Preprocessor_onRepeatBodyEnd {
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
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x2b, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onRepeatBodyEnd

// @f4 0x141a5a830
namespace ns_hkbInternal_hks_Preprocessor_onRepeatBodyStart {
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
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x2a, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onRepeatBodyStart

// @f4 0x141a5a8a0
namespace ns_hkbInternal_hks_Preprocessor_onRepeatConditionalEnd {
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
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x2d, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onRepeatConditionalEnd

// @f4 0x141a5a910
namespace ns_hkbInternal_hks_Preprocessor_onRepeatConditionalStart {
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
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x2c, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onRepeatConditionalStart

// @f4 0x141a5a980
namespace ns_hkbInternal_hks_Preprocessor_onRepeatEnd {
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
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x29, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onRepeatEnd

// @f4 0x141a5a9f0
namespace ns_hkbInternal_hks_Preprocessor_onRepeatStart {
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
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x28, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onRepeatStart

// @f4 0x141a5aa60
namespace ns_hkbInternal_hks_Preprocessor_onReturnEmpty {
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
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x44, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onReturnEmpty

// @f4 0x141a5aad0
namespace ns_hkbInternal_hks_Preprocessor_onReturnListEnd {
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
            virtual void onReturnListEnd(unsigned int arg1);
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONRETURNLISTEND = 0x46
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

            virtual void onReturnListEnd(unsigned int arg1);

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a5aad0
        void Preprocessor::onReturnListEnd(unsigned int arg1)
        {
            Action t;
            t.initUint(ACTION_ONRETURNLISTEND, m_stateInterface, arg1);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onReturnListEnd(arg1);
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onReturnListEnd

// @f4 0x141a5ab50
namespace ns_hkbInternal_hks_Preprocessor_onReturnListStart {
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
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x45, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onReturnListStart

// @f4 0x141a5abc0
namespace ns_hkbInternal_hks_Preprocessor_onSelfCall {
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
        virtual void Slot084();
        virtual void Slot085();
        virtual void Slot086();
        virtual void Slot087();
        virtual void Slot088();
        virtual void Slot089();
        virtual void Slot090();
        virtual void Slot091();
        virtual void Slot092();
        virtual void Slot093();
        virtual void Slot094();
        virtual void Slot095();
        virtual void Slot096();
        virtual void Slot097();
        virtual void Slot098();
        virtual void Slot099();
        virtual void Slot100();
        virtual void Slot101();
        virtual void Slot102();
        virtual void Slot103();
        virtual void Slot104();
        virtual void Slot105();
        virtual void Slot106();
        virtual void Slot107();
        virtual void Slot108();
        virtual void Slot109();
        virtual void Slot110();
        virtual void Slot111();
        virtual void Slot112();
        virtual void Slot113();
        virtual void Slot114();
        virtual void Slot115();
        virtual void Slot116();
        virtual void Slot117();
        virtual void Slot118();
        virtual void Slot119();
        virtual void Slot120();
            virtual void onSelfCall(InternString* arg1);
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONSELFCALL = 0x78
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

            virtual void onSelfCall(InternString* arg1);

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a5abc0
        void Preprocessor::onSelfCall(InternString* arg1)
        {
            Action t;
            t.initString(ACTION_ONSELFCALL, m_stateInterface, arg1);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onSelfCall(arg1);
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onSelfCall

// @f4 0x141a5ac50
namespace ns_hkbInternal_hks_Preprocessor_onSimpleStatementEnd {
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
    virtual void v_pad_105() {}
    virtual void v_pad_106() {}
    virtual void v_pad_107() {}
    virtual void v_pad_108() {}
    virtual void v_pad_109() {}
    virtual void v_pad_110() {}
    virtual void v_pad_111() {}
    virtual void v_pad_112() {}
    virtual void v_pad_113() {}
    virtual void v_pad_114() {}
    virtual void v_pad_115() {}
    virtual void v_pad_116() {}
    virtual void v_pad_117() {}
    virtual void v_pad_118() {}
    virtual void v_pad_119() {}
    virtual void v_pad_120() {}
    virtual void v_pad_121() {}
    virtual void v_pad_122() {}
    virtual void v_pad_123() {}
    virtual void v_pad_124() {}
    virtual void v_pad_125() {}
    virtual void v_pad_126() {}
    virtual void v_pad_127() {}
    virtual void v_pad_128() {}
    virtual void v_pad_129() {}
    virtual void v_pad_130() {}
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
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x82, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onSimpleStatementEnd

// @f4 0x141a5acc0
namespace ns_hkbInternal_hks_Preprocessor_onSimpleStatementFuncall {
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
    virtual void v_pad_105() {}
    virtual void v_pad_106() {}
    virtual void v_pad_107() {}
    virtual void v_pad_108() {}
    virtual void v_pad_109() {}
    virtual void v_pad_110() {}
    virtual void v_pad_111() {}
    virtual void v_pad_112() {}
    virtual void v_pad_113() {}
    virtual void v_pad_114() {}
    virtual void v_pad_115() {}
    virtual void v_pad_116() {}
    virtual void v_pad_117() {}
    virtual void v_pad_118() {}
    virtual void v_pad_119() {}
    virtual void v_pad_120() {}
    virtual void v_pad_121() {}
    virtual void v_pad_122() {}
    virtual void v_pad_123() {}
    virtual void v_pad_124() {}
    virtual void v_pad_125() {}
    virtual void v_pad_126() {}
    virtual void v_pad_127() {}
    virtual void v_pad_128() {}
    virtual void v_pad_129() {}
    virtual void v_pad_130() {}
    virtual void v_pad_131() {}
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
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x83, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onSimpleStatementFuncall

// @f4 0x141a5ad30
namespace ns_hkbInternal_hks_Preprocessor_onSimpleStatementStart {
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
    virtual void v_pad_105() {}
    virtual void v_pad_106() {}
    virtual void v_pad_107() {}
    virtual void v_pad_108() {}
    virtual void v_pad_109() {}
    virtual void v_pad_110() {}
    virtual void v_pad_111() {}
    virtual void v_pad_112() {}
    virtual void v_pad_113() {}
    virtual void v_pad_114() {}
    virtual void v_pad_115() {}
    virtual void v_pad_116() {}
    virtual void v_pad_117() {}
    virtual void v_pad_118() {}
    virtual void v_pad_119() {}
    virtual void v_pad_120() {}
    virtual void v_pad_121() {}
    virtual void v_pad_122() {}
    virtual void v_pad_123() {}
    virtual void v_pad_124() {}
    virtual void v_pad_125() {}
    virtual void v_pad_126() {}
    virtual void v_pad_127() {}
    virtual void v_pad_128() {}
    virtual void v_pad_129() {}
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
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x81, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onSimpleStatementStart

// @f4 0x141a5ada0
namespace ns_hkbInternal_hks_Preprocessor_onSingleExpressionEnd {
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
    virtual void v_pad_105() {}
    virtual void v_pad_106() {}
    virtual void v_pad_107() {}
    virtual void v_pad_108() {}
    virtual void v_pad_109() {}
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
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x6d, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onSingleExpressionEnd

// @f4 0x141a5ae10
namespace ns_hkbInternal_hks_Preprocessor_onSingleExpressionStart {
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
    virtual void v_pad_105() {}
    virtual void v_pad_106() {}
    virtual void v_pad_107() {}
    virtual void v_pad_108() {}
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
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x6c, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onSingleExpressionStart

// @f4 0x141a5ae80
namespace ns_hkbInternal_hks_Preprocessor_onStatementEnd {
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
    virtual void v_pad_105() {}
    virtual void v_pad_106() {}
    virtual void v_pad_107() {}
    virtual void v_pad_108() {}
    virtual void v_pad_109() {}
    virtual void v_pad_110() {}
    virtual void v_pad_111() {}
    virtual void v_pad_112() {}
    virtual void v_pad_113() {}
    virtual void v_pad_114() {}
    virtual void v_pad_115() {}
    virtual void v_pad_116() {}
    virtual void v_pad_117() {}
    virtual void v_pad_118() {}
    virtual void v_pad_119() {}
    virtual void v_pad_120() {}
    virtual void v_pad_121() {}
    virtual void v_pad_122() {}
    virtual void v_pad_123() {}
    virtual void v_pad_124() {}
    virtual void v_pad_125() {}
    virtual void v_pad_126() {}
    virtual void v_pad_127() {}
    virtual void v_pad_128() {}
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
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x80, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onStatementEnd

// @f4 0x141a5aef0
namespace ns_hkbInternal_hks_Preprocessor_onStatementStart {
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
    virtual void v_pad_105() {}
    virtual void v_pad_106() {}
    virtual void v_pad_107() {}
    virtual void v_pad_108() {}
    virtual void v_pad_109() {}
    virtual void v_pad_110() {}
    virtual void v_pad_111() {}
    virtual void v_pad_112() {}
    virtual void v_pad_113() {}
    virtual void v_pad_114() {}
    virtual void v_pad_115() {}
    virtual void v_pad_116() {}
    virtual void v_pad_117() {}
    virtual void v_pad_118() {}
    virtual void v_pad_119() {}
    virtual void v_pad_120() {}
    virtual void v_pad_121() {}
    virtual void v_pad_122() {}
    virtual void v_pad_123() {}
    virtual void v_pad_124() {}
    virtual void v_pad_125() {}
    virtual void v_pad_126() {}
    virtual void v_pad_127() {}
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
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x7f, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onStatementStart

// @f4 0x141a5af60
namespace ns_hkbInternal_hks_Preprocessor_onSubexpressionEnd {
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
    virtual void v_pad_105() {}
    virtual void v_pad_106() {}
    virtual void v_pad_107() {}
    virtual void v_pad_108() {}
    virtual void v_pad_109() {}
    virtual void v_pad_110() {}
    virtual void v_pad_111() {}
    virtual void v_pad_112() {}
    virtual void v_pad_113() {}
    virtual void v_pad_114() {}
    virtual void v_pad_115() {}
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
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x73, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onSubexpressionEnd

// @f4 0x141a5afd0
namespace ns_hkbInternal_hks_Preprocessor_onSubexpressionStart {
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
    virtual void v_pad_105() {}
    virtual void v_pad_106() {}
    virtual void v_pad_107() {}
    virtual void v_pad_108() {}
    virtual void v_pad_109() {}
    virtual void v_pad_110() {}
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
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x6e, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onSubexpressionStart

// @f4 0x141a5b040
namespace ns_hkbInternal_hks_Preprocessor_onUnaryOperatorEnd {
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
        virtual void Slot084();
        virtual void Slot085();
        virtual void Slot086();
        virtual void Slot087();
        virtual void Slot088();
        virtual void Slot089();
        virtual void Slot090();
        virtual void Slot091();
        virtual void Slot092();
        virtual void Slot093();
        virtual void Slot094();
        virtual void Slot095();
        virtual void Slot096();
        virtual void Slot097();
        virtual void Slot098();
        virtual void Slot099();
        virtual void Slot100();
        virtual void Slot101();
        virtual void Slot102();
        virtual void Slot103();
        virtual void Slot104();
        virtual void Slot105();
        virtual void Slot106();
        virtual void Slot107();
        virtual void Slot108();
        virtual void Slot109();
        virtual void Slot110();
        virtual void Slot111();
        virtual void Slot112();
            virtual void onUnaryOperatorEnd(unsigned int arg1);
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONUNARYOPERATOREND = 0x70
            };

            struct Action
            {
                Action() : m_flags(0x400024) {}

                void initUnOpr(ActionType type, CompilerStateInterface* stateInterface, unsigned int value);

                uint64_t m_type;
                uint64_t m_data;
                uint32_t m_flags;
                uint32_t unk14;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
            };

            virtual void onUnaryOperatorEnd(unsigned int arg1);

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a5b040
        void Preprocessor::onUnaryOperatorEnd(unsigned int arg1)
        {
            Action t;
            t.initUnOpr(ACTION_ONUNARYOPERATOREND, m_stateInterface, arg1);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onUnaryOperatorEnd(arg1);
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onUnaryOperatorEnd

// @f4 0x141a5b0c0
namespace ns_hkbInternal_hks_Preprocessor_onUnaryOperatorStart {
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
        virtual void Slot084();
        virtual void Slot085();
        virtual void Slot086();
        virtual void Slot087();
        virtual void Slot088();
        virtual void Slot089();
        virtual void Slot090();
        virtual void Slot091();
        virtual void Slot092();
        virtual void Slot093();
        virtual void Slot094();
        virtual void Slot095();
        virtual void Slot096();
        virtual void Slot097();
        virtual void Slot098();
        virtual void Slot099();
        virtual void Slot100();
        virtual void Slot101();
        virtual void Slot102();
        virtual void Slot103();
        virtual void Slot104();
        virtual void Slot105();
        virtual void Slot106();
        virtual void Slot107();
        virtual void Slot108();
        virtual void Slot109();
        virtual void Slot110();
        virtual void Slot111();
            virtual void onUnaryOperatorStart(unsigned int arg1);
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONUNARYOPERATORSTART = 0x6f
            };

            struct Action
            {
                Action() : m_flags(0x400024) {}

                void initUnOpr(ActionType type, CompilerStateInterface* stateInterface, unsigned int value);

                uint64_t m_type;
                uint64_t m_data;
                uint32_t m_flags;
                uint32_t unk14;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
            };

            virtual void onUnaryOperatorStart(unsigned int arg1);

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a5b0c0
        void Preprocessor::onUnaryOperatorStart(unsigned int arg1)
        {
            Action t;
            t.initUnOpr(ACTION_ONUNARYOPERATORSTART, m_stateInterface, arg1);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onUnaryOperatorStart(arg1);
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onUnaryOperatorStart

// @f4 0x141a5b180
namespace ns_hkbInternal_hks_Preprocessor_onWhileBodyEnd {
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
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x11, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onWhileBodyEnd

// @f4 0x141a5b1f0
namespace ns_hkbInternal_hks_Preprocessor_onWhileBodyStart {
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
    hkbInternal_hks_Preprocessor_Action_init(&tok, 0x10, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onWhileBodyStart

// @f4 0x141a5b260
namespace ns_hkbInternal_hks_Preprocessor_onWhileConditionEnd {
namespace hkbInternal
{
	namespace hks
	{
		class CompilerStateInterface;

		class CodeGenerator
		{
		public:
			virtual void Unk00();
			virtual void Unk01();
			virtual void Unk02();
			virtual void Unk03();
			virtual void Unk04();
			virtual void Unk05();
			virtual void Unk06();
			virtual void Unk07();
			virtual void Unk08();
			virtual void Unk09();
			virtual void Unk0A();
			virtual void Unk0B();
			virtual void Unk0C();
			virtual void Unk0D();
			virtual void Unk0E();
			virtual void Unk0F();
			virtual void onWhileConditionEnd();  // 80
		};

		class Preprocessor
		{
		public:
			enum ActionType { ACTION_WHILE_CONDITION_END = 15 };

			struct Action
			{
				Action() : m_location(0x400024) {}
				void init(ActionType type, CompilerStateInterface* state);

				uint64_t m_type;      // 00
				uint64_t m_state;     // 08
				uint32_t m_location;  // 10
				uint32_t unk14;       // 14
				uint64_t unk18;       // 18
				uint64_t unk20;       // 20
				uint64_t unk28;       // 28
			};

			virtual void onWhileConditionEnd();

		protected:
			int onIncomingAction(Action t);

		public:
			uint64_t unk08;                   // 08
			CompilerStateInterface* m_state;  // 10
			CodeGenerator* m_next;            // 18
		};
	}
}

using namespace hkbInternal::hks;

// src: PC_PDB_2019 0x141a5b260
void Preprocessor::onWhileConditionEnd()
{
	Action t;
	t.init(ACTION_WHILE_CONDITION_END, m_state);
	if (onIncomingAction(t))
		m_next->onWhileConditionEnd();
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onWhileConditionEnd

// @f4 0x141a5b2d0
namespace ns_hkbInternal_hks_Preprocessor_onWhileConditionStart {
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
            virtual void onWhileConditionStart();
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONWHILECONDITIONSTART = 0xe
            };

            struct Action
            {
                Action() : m_flags(0x400024) {}

                void init(ActionType type, CompilerStateInterface* stateInterface);

                uint64_t m_type;
                uint64_t m_data;
                uint32_t m_flags;
                uint32_t unk14;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
            };

            virtual void onWhileConditionStart();

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a5b2d0
        void Preprocessor::onWhileConditionStart()
        {
            Action t;
            t.init(ACTION_ONWHILECONDITIONSTART, m_stateInterface);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onWhileConditionStart();
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onWhileConditionStart

// @f4 0x141a5b340
namespace ns_hkbInternal_hks_Preprocessor_onWhileEnd {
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
            virtual void onWhileEnd();
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONWHILEEND = 0xd
            };

            struct Action
            {
                Action() : m_flags(0x400024) {}

                void init(ActionType type, CompilerStateInterface* stateInterface);

                uint64_t m_type;
                uint64_t m_data;
                uint32_t m_flags;
                uint32_t unk14;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
            };

            virtual void onWhileEnd();

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a5b340
        void Preprocessor::onWhileEnd()
        {
            Action t;
            t.init(ACTION_ONWHILEEND, m_stateInterface);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onWhileEnd();
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onWhileEnd

// @f4 0x141a5b3b0
namespace ns_hkbInternal_hks_Preprocessor_onWhileStart {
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
            virtual void onWhileStart();
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONWHILESTART = 0xc
            };

            struct Action
            {
                Action() : m_flags(0x400024) {}

                void init(ActionType type, CompilerStateInterface* stateInterface);

                uint64_t m_type;
                uint64_t m_data;
                uint32_t m_flags;
                uint32_t unk14;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
            };

            virtual void onWhileStart();

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a5b3b0
        void Preprocessor::onWhileStart()
        {
            Action t;
            t.init(ACTION_ONWHILESTART, m_stateInterface);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onWhileStart();
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onWhileStart

// @f4 0x141a5b430
namespace ns_hkbInternal_hks_FrequencyProfiler_opcodeFrequency {
// hkbInternal_hks_FrequencyProfiler_opcodeFrequency: returns the 64-bit value stored at offset 0x10 of its object.
struct Scaleform_ArrayDataBase_GetCapacity_GFx_ButtonDef_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t hkbInternal_hks_FrequencyProfiler_opcodeFrequency(Scaleform_ArrayDataBase_GetCapacity_GFx_ButtonDef_Object *object)
{
    return object->unk10;
}
}   // namespace ns_hkbInternal_hks_FrequencyProfiler_opcodeFrequency

// @f4 0x141a5b440
namespace ns_hkbInternal_hks_GettableProfiler_opcodeFrequency {
namespace hkbInternal
{
	namespace hks
	{
		class GettableProfiler
		{
		public:
			virtual ~GettableProfiler();
			virtual unsigned __int64 opcodeFrequency() const;

			unsigned char pad08[0x10 - 8];
			unsigned __int64* m_opcodeCounts[14];
		};
	}
}

// src: PC_PDB_2019 0x141a5b440
static inline unsigned __int64 SumCounts(const unsigned __int64* apCounts)
{
	unsigned __int64 sum = 0;
	for (int i = 0; i < 14; ++i)
	{
		sum += apCounts[i];
	}
	return sum;
}

unsigned __int64 hkbInternal::hks::GettableProfiler::opcodeFrequency() const
{
	unsigned __int64 total = 0;
	for (int i = 0; i < 14; ++i)
	{
		if (m_opcodeCounts[i])
		{
			total += SumCounts(m_opcodeCounts[i]);
		}
	}
	return total;
}
}   // namespace ns_hkbInternal_hks_GettableProfiler_opcodeFrequency

// @f4 0x141a5b4a0
namespace ns_hkbInternal_hks_StringPinner_pin {
namespace hkbInternal {
struct lua_State;
namespace hks {
enum AllocTypes { AllocTypes_Dummy = 0 };
void* getMemoryNoHeader(lua_State* L, size_t size, AllocTypes type);

// src: reasoned
class InternString {
public:
    uint64_t pad0;
    unsigned __int64 m_lengthbits;
};

// src: PC_PDB_2019 0x141a5b4a0
class StringPinner {
public:
    struct Node {
        InternString* m_strings[32];
        Node* m_prev;
    };
    lua_State* m_state;
    StringPinner* m_prev;
    InternString** m_nextStringsPlace;
    Node m_firstNode;
    Node* m_currentNode;
    void pin(InternString* str);
};

void StringPinner::pin(InternString* str) {
    unsigned char pinned = (unsigned char)(str->m_lengthbits >> 62) & 1;
    if (!pinned) {
        *m_nextStringsPlace = str;
        str->m_lengthbits |= 0x4000000000000000ULL;
        if (m_nextStringsPlace == &m_currentNode->m_strings[31]) {
            Node* n = (Node*)getMemoryNoHeader(m_state, 0x108, (AllocTypes)0x1f);
            n->m_prev = m_currentNode;
            m_currentNode = n;
            m_nextStringsPlace = n->m_strings;
        } else {
            m_nextStringsPlace = m_nextStringsPlace + 1;
        }
    }
}
} }
}   // namespace ns_hkbInternal_hks_StringPinner_pin

// @f4 0x141a5b520
namespace ns_hkbInternal_hks_HksDynamicVector_pop_hkbScriptInternal {
struct Object;

struct Object
{
    uint8_t pad0[0x130];
    void* m130; // +0x130
};

void hkbInternal_hks_HksDynamicVector_decrement_hkbScriptInternal_2(Object*);

void* hkbInternal_hks_HksDynamicVector_pop_hkbScriptInternal(Object* apArg1)
{
    void* value = apArg1->m130;
    hkbInternal_hks_HksDynamicVector_decrement_hkbScriptInternal_2(apArg1);
    return value;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_pop_hkbScriptInternal

// @f4 0x141a5b540
namespace ns_hkbInternal_hks_HksDynamicVector_pop_hkbScriptInternal_2 {
struct Object;

struct Object
{
    uint8_t pad0[0x470];
    void* m470; // +0x470
};

void hkbInternal_hks_HksDynamicVector_decrement_hkbScriptInternal_3(Object*);

void* hkbInternal_hks_HksDynamicVector_pop_hkbScriptInternal_2(Object* apArg1)
{
    void* value = apArg1->m470;
    hkbInternal_hks_HksDynamicVector_decrement_hkbScriptInternal_3(apArg1);
    return value;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_pop_hkbScriptInternal_2

// @f4 0x141a5b560
namespace ns_hkbInternal_hks_HksDynamicVector_pop_hkbScriptInternal_3 {
extern void hkbInternal_hks_HksDynamicVector_decrement_hkbScriptInternal_4(void);

uint64_t hkbInternal_hks_HksDynamicVector_pop_hkbScriptInternal_3(int64_t argument1)
{
  uint64_t value1;

  value1 = *(uint64_t *)(argument1 + 0x3b0);
  hkbInternal_hks_HksDynamicVector_decrement_hkbScriptInternal_4();
  return value1;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_pop_hkbScriptInternal_3

// @f4 0x141a5b580
namespace ns_hkbInternal_hks_HksDynamicVector_pop_hkbScriptInternal_4 {
struct Object;

struct Object
{
    uint8_t pad0[0x590];
    void* m590; // +0x590
};

void hkbInternal_hks_HksDynamicVector_decrement_hkbScriptInternal_5(Object*);

void* hkbInternal_hks_HksDynamicVector_pop_hkbScriptInternal_4(Object* apArg1)
{
    void* value = apArg1->m590;
    hkbInternal_hks_HksDynamicVector_decrement_hkbScriptInternal_5(apArg1);
    return value;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_pop_hkbScriptInternal_4

// @f4 0x141a5b5a0
namespace ns_hkbInternal_hks_HksDynamicVector_pop_hkbScriptInternal_5 {
struct Object;

struct Object
{
    uint8_t pad0[0x7870];
    void* m7870; // +0x7870
};

void hkbInternal_hks_HksDynamicVector_decrement_hkbScriptInternal_6(Object*);

void* hkbInternal_hks_HksDynamicVector_pop_hkbScriptInternal_5(Object* apArg1)
{
    void* value = apArg1->m7870;
    hkbInternal_hks_HksDynamicVector_decrement_hkbScriptInternal_6(apArg1);
    return value;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_pop_hkbScriptInternal_5

// @f4 0x141a5b5c0
namespace ns_hkbInternal_hks_HksDynamicVector_pop_hkbScriptInternal_6 {
struct Object;

struct Object
{
    uint8_t pad0[0x90];
    void* m90; // +0x90
};

void hkbInternal_hks_HksDynamicVector_decrement_hkbScriptInternal_7(Object*);

void* hkbInternal_hks_HksDynamicVector_pop_hkbScriptInternal_6(Object* apArg1)
{
    void* value = apArg1->m90;
    hkbInternal_hks_HksDynamicVector_decrement_hkbScriptInternal_7(apArg1);
    return value;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_pop_hkbScriptInternal_6

// @f4 0x141a5b5e0
namespace ns_hkbInternal_hks_HksDynamicVector_pop_hkbScriptInternal_7 {
struct Object;

struct Object
{
    uint8_t pad0[0x90];
    void* m90; // +0x90
};

void hkbInternal_hks_HksDynamicVector_decrement_hkbScriptInternal_8(Object*);

void* hkbInternal_hks_HksDynamicVector_pop_hkbScriptInternal_7(Object* apArg1)
{
    void* value = apArg1->m90;
    hkbInternal_hks_HksDynamicVector_decrement_hkbScriptInternal_8(apArg1);
    return value;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_pop_hkbScriptInternal_7

// @f4 0x141a5b670
namespace ns_hkbInternal_hks_Visitor_post_hkbInternal_hks_StructProto {
namespace hkbInternal {

// src: PC_PDB_2019 (hkbInternal::hksInstruction)
struct hksInstruction {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::HksObject), 16 bytes
struct HksObject {
    uint8_t m_data[16];
};

namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::Method)
class Method {
public:
    // src: PC_PDB_2019 (hkbInternal::hks::Method::Array<T>), 16 bytes
    template <class T>
    class Array {
    public:
        uint8_t m_data[16];
    };
};

// src: PC_PDB_2019 (hkbInternal::hks::InternString), 56 bytes
class InternString {
public:
    uint8_t m_data[56];
};

// src: PC_PDB_2019 (hkbInternal::hks::ResumeData_Entry), 32 bytes
union ResumeData_Entry {
    uint8_t m_data[32];
};

}
}

namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void post(Method::Array<const hksInstruction>& obj);
};

}
}

// The base visitor ignores this node kind.
// src: PC_PDB_2019 0x141a5b670
void hkbInternal::hks::Visitor::post(Method::Array<const hksInstruction>& obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_post_hkbInternal_hks_StructProto

// @f4 0x141a5b680
namespace ns_hkbInternal_hks_Visitor_post_hkbInternal_hks_ResumeData_Entry {
namespace hkbInternal {

// src: PC_PDB_2019 (hkbInternal::hksInstruction)
struct hksInstruction {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::HksObject), 16 bytes
struct HksObject {
    uint8_t m_data[16];
};

namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::Method)
class Method {
public:
    // src: PC_PDB_2019 (hkbInternal::hks::Method::Array<T>), 16 bytes
    template <class T>
    class Array {
    public:
        uint8_t m_data[16];
    };
};

// src: PC_PDB_2019 (hkbInternal::hks::InternString), 56 bytes
class InternString {
public:
    uint8_t m_data[56];
};

// src: PC_PDB_2019 (hkbInternal::hks::ResumeData_Entry), 32 bytes
union ResumeData_Entry {
    uint8_t m_data[32];
};

}
}

namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void post(ResumeData_Entry& obj);
};

}
}

// The base visitor ignores this node kind.
// src: PC_PDB_2019 0x141a5b680
void hkbInternal::hks::Visitor::post(ResumeData_Entry& obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_post_hkbInternal_hks_ResumeData_Entry

// @f4 0x141a5b690
namespace ns_hkbInternal_hks_Visitor_post_hkbInternal_hks_Method_Array_hkbInternal_hksInstruction {
namespace hkbInternal {

// src: PC_PDB_2019 (hkbInternal::hksInstruction)
struct hksInstruction {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::HksObject), 16 bytes
struct HksObject {
    uint8_t m_data[16];
};

namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::Method)
class Method {
public:
    // src: PC_PDB_2019 (hkbInternal::hks::Method::Array<T>), 16 bytes
    template <class T>
    class Array {
    public:
        uint8_t m_data[16];
    };
};

// src: PC_PDB_2019 (hkbInternal::hks::InternString), 56 bytes
class InternString {
public:
    uint8_t m_data[56];
};

// src: PC_PDB_2019 (hkbInternal::hks::ResumeData_Entry), 32 bytes
union ResumeData_Entry {
    uint8_t m_data[32];
};

}
}

namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void post(Method::Array<Method*>& obj);
};

}
}

// The base visitor ignores this node kind.
// src: PC_PDB_2019 0x141a5b690
void hkbInternal::hks::Visitor::post(Method::Array<Method*>& obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_post_hkbInternal_hks_Method_Array_hkbInternal_hksInstruction

// @f4 0x141a5b6a0
namespace ns_hkbInternal_hks_Visitor_post_hkbInternal_hks_Method_Array_u_int {
namespace hkbInternal {

// src: PC_PDB_2019 (hkbInternal::hksInstruction)
struct hksInstruction {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::HksObject), 16 bytes
struct HksObject {
    uint8_t m_data[16];
};

namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::Method)
class Method {
public:
    // src: PC_PDB_2019 (hkbInternal::hks::Method::Array<T>), 16 bytes
    template <class T>
    class Array {
    public:
        uint8_t m_data[16];
    };
};

// src: PC_PDB_2019 (hkbInternal::hks::InternString), 56 bytes
class InternString {
public:
    uint8_t m_data[56];
};

// src: PC_PDB_2019 (hkbInternal::hks::ResumeData_Entry), 32 bytes
union ResumeData_Entry {
    uint8_t m_data[32];
};

}
}

namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void post(Method::Array<unsigned int>& obj);
};

}
}

// The base visitor ignores this node kind.
// src: PC_PDB_2019 0x141a5b6a0
void hkbInternal::hks::Visitor::post(Method::Array<unsigned int>& obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_post_hkbInternal_hks_Method_Array_u_int

// @f4 0x141a5b6b0
namespace ns_hkbInternal_hks_Visitor_post_hkbInternal_hks_Method_Array_hkbInternal_hks_Method {
namespace hkbInternal {

// src: PC_PDB_2019 (hkbInternal::hksInstruction)
struct hksInstruction {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::HksObject), 16 bytes
struct HksObject {
    uint8_t m_data[16];
};

namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::Method)
class Method {
public:
    // src: PC_PDB_2019 (hkbInternal::hks::Method::Array<T>), 16 bytes
    template <class T>
    class Array {
    public:
        uint8_t m_data[16];
    };
};

// src: PC_PDB_2019 (hkbInternal::hks::InternString), 56 bytes
class InternString {
public:
    uint8_t m_data[56];
};

// src: PC_PDB_2019 (hkbInternal::hks::ResumeData_Entry), 32 bytes
union ResumeData_Entry {
    uint8_t m_data[32];
};

}
}

namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void post(Method::Array<HksObject>& obj);
};

}
}

// The base visitor ignores this node kind.
// src: PC_PDB_2019 0x141a5b6b0
void hkbInternal::hks::Visitor::post(Method::Array<HksObject>& obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_post_hkbInternal_hks_Method_Array_hkbInternal_hks_Method

// @f4 0x141a5b6c0
namespace ns_hkbInternal_hks_Visitor_post_hkbInternal_hks_Method_Array_hkbInternal_hks_InternString {
namespace hkbInternal {

// src: PC_PDB_2019 (hkbInternal::hksInstruction)
struct hksInstruction {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::HksObject), 16 bytes
struct HksObject {
    uint8_t m_data[16];
};

namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::Method)
class Method {
public:
    // src: PC_PDB_2019 (hkbInternal::hks::Method::Array<T>), 16 bytes
    template <class T>
    class Array {
    public:
        uint8_t m_data[16];
    };
};

// src: PC_PDB_2019 (hkbInternal::hks::InternString), 56 bytes
class InternString {
public:
    uint8_t m_data[56];
};

// src: PC_PDB_2019 (hkbInternal::hks::ResumeData_Entry), 32 bytes
union ResumeData_Entry {
    uint8_t m_data[32];
};

}
}

namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void post(Method::Array<InternString*>& obj);
};

}
}

// The base visitor ignores this node kind.
// src: PC_PDB_2019 0x141a5b6c0
void hkbInternal::hks::Visitor::post(Method::Array<InternString*>& obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_post_hkbInternal_hks_Method_Array_hkbInternal_hks_InternString

// @f4 0x141a5b6d0
namespace ns_hkbInternal_hks_Visitor_post_hkbInternal_hks_Method_Array_hkbInternal_HksObject {
struct Obj
{
    void hkbInternal_hks_Visitor_post_hkbInternal_hks_Method_Array_hkbInternal_HksObject();
};

void Obj::hkbInternal_hks_Visitor_post_hkbInternal_hks_Method_Array_hkbInternal_HksObject()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_post_hkbInternal_hks_Method_Array_hkbInternal_HksObject

// @f4 0x141a5b6e0
namespace ns_hkbInternal_hks_Visitor_post_hkbScriptInternal {
struct Obj
{
    void hkbInternal_hks_Visitor_post_hkbScriptInternal();
};

void Obj::hkbInternal_hks_Visitor_post_hkbScriptInternal()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_post_hkbScriptInternal

// @f4 0x141a5b6f0
namespace ns_hkbInternal_hks_Visitor_post_hkbInternal_hks_CallStack_ActivationRecord {
struct Obj
{
    void hkbInternal_hks_Visitor_post_hkbInternal_hks_CallStack_ActivationRecord();
};

void Obj::hkbInternal_hks_Visitor_post_hkbInternal_hks_CallStack_ActivationRecord()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_post_hkbInternal_hks_CallStack_ActivationRecord

// @f4 0x141a5b700
namespace ns_hkbInternal_hks_Visitor_post_hkbInternal_hks_ApiStack {
// Base visitor for the script stack machine; post() is the callback invoked
// after a stack frame is visited. It has no work to do in this implementation.
// src: PC_PDB_2019 0x141a5b700
namespace hkbInternal {
namespace hks {

struct ApiStack;

class Visitor {
public:
    virtual void post(ApiStack& stack);
};

void Visitor::post(ApiStack& stack) {}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_Visitor_post_hkbInternal_hks_ApiStack

// @f4 0x141a5b710
namespace ns_hkbInternal_hks_Visitor_post_hkbInternal_hks_GarbageCollector_GreyStack {
struct Obj
{
    void hkbInternal_hks_Visitor_post_hkbInternal_hks_GarbageCollector_GreyStack();
};

void Obj::hkbInternal_hks_Visitor_post_hkbInternal_hks_GarbageCollector_GreyStack()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_post_hkbInternal_hks_GarbageCollector_GreyStack

// @f4 0x141a5b720
namespace ns_hkbInternal_hks_Visitor_post_hkbInternal_HksObject {
struct Obj
{
    void hkbInternal_hks_Visitor_post_hkbInternal_HksObject();
};

void Obj::hkbInternal_hks_Visitor_post_hkbInternal_HksObject()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_post_hkbInternal_HksObject

// @f4 0x141a5b730
namespace ns_hkbInternal_hks_Visitor_post_hkbInternal_hks_Method_LocalInfo {
namespace hkbInternal {
namespace hks {

struct StructProto;
struct ProtoList {
    StructProto** m_protoList;
    unsigned short m_protoSize;
    unsigned short m_protoAllocSize;
};

class Visitor {
protected:
    struct Node;
    virtual void post(ProtoList& a_protoList);
};

} // namespace hks
} // namespace hkbInternal

// src: PC_PDB_2019 0x141a5b730
void hkbInternal::hks::Visitor::post(hkbInternal::hks::ProtoList& a_protoList) {
}
}   // namespace ns_hkbInternal_hks_Visitor_post_hkbInternal_hks_Method_LocalInfo

// @f4 0x141a5b740
namespace ns_hkbInternal_hks_Visitor_post_hkbInternal_hks_HksClosure_MethodCache {
struct Obj
{
    void hkbInternal_hks_Visitor_post_hkbInternal_hks_HksClosure_MethodCache();
};

void Obj::hkbInternal_hks_Visitor_post_hkbInternal_hks_HksClosure_MethodCache()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_post_hkbInternal_hks_HksClosure_MethodCache

// @f4 0x141a5b750
namespace ns_hkbInternal_hks_Visitor_post_hkbInternal_hks_ProtoList {
struct Obj
{
    void hkbInternal_hks_Visitor_post_hkbInternal_hks_ProtoList();
};

void Obj::hkbInternal_hks_Visitor_post_hkbInternal_hks_ProtoList()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_post_hkbInternal_hks_ProtoList

// @f4 0x141a5b760
namespace ns_hkbInternal_hks_Visitor_post_hkbInternal_hks_ResumeData_CClosure {
struct Obj
{
    void hkbInternal_hks_Visitor_post_hkbInternal_hks_ResumeData_CClosure();
};

void Obj::hkbInternal_hks_Visitor_post_hkbInternal_hks_ResumeData_CClosure()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_post_hkbInternal_hks_ResumeData_CClosure

// @f4 0x141a5b770
namespace ns_hkbInternal_hks_Visitor_post_hkbInternal_hks_ResumeData_Closure {
struct Obj
{
    void hkbInternal_hks_Visitor_post_hkbInternal_hks_ResumeData_Closure();
};

void Obj::hkbInternal_hks_Visitor_post_hkbInternal_hks_ResumeData_Closure()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_post_hkbInternal_hks_ResumeData_Closure

// @f4 0x141a5b780
namespace ns_hkbInternal_hks_Visitor_post_hkbInternal_hks_ResumeData_State {
struct Obj
{
    void hkbInternal_hks_Visitor_post_hkbInternal_hks_ResumeData_State();
};

void Obj::hkbInternal_hks_Visitor_post_hkbInternal_hks_ResumeData_State()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_post_hkbInternal_hks_ResumeData_State

// @f4 0x141a5b790
namespace ns_hkbInternal_hks_Visitor_post_hkbInternal_hks_ResumeData_Table {
struct Obj
{
    void hkbInternal_hks_Visitor_post_hkbInternal_hks_ResumeData_Table();
};

void Obj::hkbInternal_hks_Visitor_post_hkbInternal_hks_ResumeData_Table()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_post_hkbInternal_hks_ResumeData_Table

// @f4 0x141a5b7a0
namespace ns_hkbInternal_hks_Visitor_post_hkbInternal_hks_ResumeData_Userdata {
struct Obj
{
    void hkbInternal_hks_Visitor_post_hkbInternal_hks_ResumeData_Userdata();
};

void Obj::hkbInternal_hks_Visitor_post_hkbInternal_hks_ResumeData_Userdata()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_post_hkbInternal_hks_ResumeData_Userdata

// @f4 0x141a5b7b0
namespace ns_hkbInternal_hks_Visitor_post_hkbInternal_hks_GarbageCollector_ResumeStack {
struct Obj
{
    void hkbInternal_hks_Visitor_post_hkbInternal_hks_GarbageCollector_ResumeStack();
};

void Obj::hkbInternal_hks_Visitor_post_hkbInternal_hks_GarbageCollector_ResumeStack()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_post_hkbInternal_hks_GarbageCollector_ResumeStack

// @f4 0x141a5b7c0
namespace ns_hkbInternal_hks_Visitor_post_hkbInternal_hks_GarbageCollector_WeakStack {
struct Obj
{
    void hkbInternal_hks_Visitor_post_hkbInternal_hks_GarbageCollector_WeakStack();
};

void Obj::hkbInternal_hks_Visitor_post_hkbInternal_hks_GarbageCollector_WeakStack()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_post_hkbInternal_hks_GarbageCollector_WeakStack

// @f4 0x141a5b7d0
namespace ns_hkbInternal_hks_Visitor_post_hkbInternal_hks_CallStack {
struct Obj
{
    void hkbInternal_hks_Visitor_post_hkbInternal_hks_CallStack();
};

void Obj::hkbInternal_hks_Visitor_post_hkbInternal_hks_CallStack()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_post_hkbInternal_hks_CallStack

// @f4 0x141a5b7e0
namespace ns_hkbInternal_hks_Visitor_post_hkbInternal_hks_GarbageCollector {
struct Obj
{
    void hkbInternal_hks_Visitor_post_hkbInternal_hks_GarbageCollector();
};

void Obj::hkbInternal_hks_Visitor_post_hkbInternal_hks_GarbageCollector()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_post_hkbInternal_hks_GarbageCollector

// @f4 0x141a5b7f0
namespace ns_hkbInternal_hks_Visitor_post_hkbInternal_hks_MemoryManager {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::Method), a struct
struct Method {
    // src: PC_PDB_2019 (hkbInternal::hks::Method::DebugInfo)
    struct DebugInfo {
        uint8_t m_data[16];
    };
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void post(Method::DebugInfo* obj);
};

}
}

// The base visitor ignores debug info nodes.
// src: PC_PDB_2019 0x141a5b7f0
void hkbInternal::hks::Visitor::post(Method::DebugInfo* obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_post_hkbInternal_hks_MemoryManager

// @f4 0x141a5b800
namespace ns_hkbInternal_hks_Visitor_post_hkbInternal_hks_StringTable {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::StringTable), a class
class StringTable {
public:
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void post(StringTable& obj);
};

}
}

// The base visitor ignores string tables.
// src: PC_PDB_2019 0x141a5b800
void hkbInternal::hks::Visitor::post(StringTable& obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_post_hkbInternal_hks_StringTable

// @f4 0x141a5b810
namespace ns_hkbInternal_hks_Visitor_post_hkbInternal_hks_Method_DebugInfo {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::HksClosure), a struct
struct HksClosure {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void post(HksClosure* obj);
};

}
}

// The base visitor ignores closures.
// src: PC_PDB_2019 0x141a5b810
void hkbInternal::hks::Visitor::post(HksClosure* obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_post_hkbInternal_hks_Method_DebugInfo

// @f4 0x141a5b820
namespace ns_hkbInternal_hks_Visitor_post_hkbInternal_hks_HashTable {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::HashTable), a struct
struct HashTable {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void post(HashTable* obj);
};

}
}

// The base visitor ignores hash tables.
// src: PC_PDB_2019 0x141a5b820
void hkbInternal::hks::Visitor::post(HashTable* obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_post_hkbInternal_hks_HashTable

// @f4 0x141a5b830
namespace ns_hkbInternal_hks_Visitor_post_hkbInternal_hks_HksClosure {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::Method), a struct
struct Method {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void post(Method* obj);
};

}
}

// The base visitor ignores methods.
// src: PC_PDB_2019 0x141a5b830
void hkbInternal::hks::Visitor::post(Method* obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_post_hkbInternal_hks_HksClosure

// @f4 0x141a5b840
namespace ns_hkbInternal_hks_Visitor_post_hkbInternal_hks_HksGlobal {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::HksGlobal), a struct
struct HksGlobal {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void post(HksGlobal* obj);
};

}
}

// The base visitor ignores global objects.
// src: PC_PDB_2019 0x141a5b840
void hkbInternal::hks::Visitor::post(HksGlobal* obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_post_hkbInternal_hks_HksGlobal

// @f4 0x141a5b850
namespace ns_hkbInternal_hks_Visitor_post_hkbInternal_hks_Method {
struct Obj
{
    void hkbInternal_hks_Visitor_post_hkbInternal_hks_Method();
};

void Obj::hkbInternal_hks_Visitor_post_hkbInternal_hks_Method()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_post_hkbInternal_hks_Method

// @f4 0x141a5b860
namespace ns_hkbInternal_hks_Visitor_post_hkbInternal_hks_UserData {
namespace hkbInternal
{
namespace hks
{
struct UserData;

class Visitor
{
protected:
    virtual void post(UserData*);
};
}
}

// src: PC_PDB_2019 0x141a5b860
void hkbInternal::hks::Visitor::post(hkbInternal::hks::UserData*)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_post_hkbInternal_hks_UserData

// @f4 0x141a5b870
namespace ns_hkbInternal_hks_Visitor_post_hkbInternal_hks_WeakStack_Entry {
struct Obj
{
    void hkbInternal_hks_Visitor_post_hkbInternal_hks_WeakStack_Entry();
};

void Obj::hkbInternal_hks_Visitor_post_hkbInternal_hks_WeakStack_Entry()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_post_hkbInternal_hks_WeakStack_Entry

// @f4 0x141a5b880
namespace ns_hkbInternal_hks_Visitor_post_hkbInternal_hks_cclosure {
struct Obj
{
    void hkbInternal_hks_Visitor_post_hkbInternal_hks_cclosure();
};

void Obj::hkbInternal_hks_Visitor_post_hkbInternal_hks_cclosure()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_post_hkbInternal_hks_cclosure

// @f4 0x141a5b890
namespace ns_hkbInternal_hks_Visitor_post_hkbInternal_lua_State {
struct Obj
{
    void hkbInternal_hks_Visitor_post_hkbInternal_lua_State();
};

void Obj::hkbInternal_hks_Visitor_post_hkbInternal_lua_State()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_post_hkbInternal_lua_State

// @f4 0x141a5b8a0
namespace ns_hkbInternal_hks_Visitor_post_hkbInternal_hks_InternString {
namespace hkbInternal {
namespace hks {

class InternString;

class Visitor {
protected:
    virtual void post(InternString* string);
};

} // namespace hks
} // namespace hkbInternal

// src: PC_PDB_2019 0x141a5b8a0
void hkbInternal::hks::Visitor::post(hkbInternal::hks::InternString*) {}
}   // namespace ns_hkbInternal_hks_Visitor_post_hkbInternal_hks_InternString

// @f4 0x141a5b8b0
namespace ns_hkbInternal_hks_Visitor_post_hkbInternal_LuaPlus_LuaObject {
struct Obj
{
    void hkbInternal_hks_Visitor_post_hkbInternal_LuaPlus_LuaObject();
};

void Obj::hkbInternal_hks_Visitor_post_hkbInternal_LuaPlus_LuaObject()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_post_hkbInternal_LuaPlus_LuaObject

// @f4 0x141a5b8c0
namespace ns_hkbInternal_hks_Visitor_post_hkbInternal_hks_StructInst {
struct Obj
{
    void hkbInternal_hks_Visitor_post_hkbInternal_hks_StructInst();
};

void Obj::hkbInternal_hks_Visitor_post_hkbInternal_hks_StructInst()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_post_hkbInternal_hks_StructInst

// @f4 0x141a5b8d0
namespace ns_hkbInternal_hks_Visitor_post_hkbInternal_hks_UpValue {
struct Obj
{
    void hkbInternal_hks_Visitor_post_hkbInternal_hks_UpValue();
};

void Obj::hkbInternal_hks_Visitor_post_hkbInternal_hks_UpValue()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_post_hkbInternal_hks_UpValue

// @f4 0x141a5b8e0
namespace ns_hkbInternal_hks_ChunkVisitor_pre_hkbInternal_hks_HashTable {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf151();
    virtual void vf152();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void vf158();
};


void hkbInternal_hks_ChunkVisitor_pre_hkbInternal_hks_HashTable(Object* apArg1)
{
    apArg1->vf158();
}
}   // namespace ns_hkbInternal_hks_ChunkVisitor_pre_hkbInternal_hks_HashTable

// @f4 0x141a5b8f0
namespace ns_hkbInternal_hks_ChunkVisitor_pre_hkbInternal_hks_HksClosure {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf151();
    virtual void vf152();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void vf158();
};


void hkbInternal_hks_ChunkVisitor_pre_hkbInternal_hks_HksClosure(Object* apArg1)
{
    apArg1->vf158();
}
}   // namespace ns_hkbInternal_hks_ChunkVisitor_pre_hkbInternal_hks_HksClosure

// @f4 0x141a5b900
namespace ns_hkbInternal_hks_ChunkVisitor_pre_hkbInternal_hks_HksGlobal {
class hkBaseObject { public: virtual void zz_vfun(); };

// src: PC_PDB_2019 0x141a5b900
void hkBaseObject::zz_vfun() {}
}   // namespace ns_hkbInternal_hks_ChunkVisitor_pre_hkbInternal_hks_HksGlobal

// @f4 0x141a5b910
namespace ns_hkbInternal_hks_ChunkVisitor_pre_hkbInternal_hks_Method {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf151();
    virtual void vf152();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void vf158();
};


void hkbInternal_hks_ChunkVisitor_pre_hkbInternal_hks_Method(Object* apArg1)
{
    apArg1->vf158();
}
}   // namespace ns_hkbInternal_hks_ChunkVisitor_pre_hkbInternal_hks_Method

// @f4 0x141a5b920
namespace ns_hkbInternal_hks_ChunkVisitor_pre_hkbInternal_hks_UserData {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf151();
    virtual void vf152();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void vf158();
};


void hkbInternal_hks_ChunkVisitor_pre_hkbInternal_hks_UserData(Object* apArg1)
{
    apArg1->vf158();
}
}   // namespace ns_hkbInternal_hks_ChunkVisitor_pre_hkbInternal_hks_UserData

// @f4 0x141a5b930
namespace ns_hkbInternal_hks_ChunkVisitor_pre_hkbInternal_hks_cclosure {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf151();
    virtual void vf152();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void vf158();
};


void hkbInternal_hks_ChunkVisitor_pre_hkbInternal_hks_cclosure(Object* apArg1)
{
    apArg1->vf158();
}
}   // namespace ns_hkbInternal_hks_ChunkVisitor_pre_hkbInternal_hks_cclosure

// @f4 0x141a5b940
namespace ns_hkbInternal_hks_ChunkVisitor_pre_hkbInternal_lua_State {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf151();
    virtual void vf152();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void vf158();
};


void hkbInternal_hks_ChunkVisitor_pre_hkbInternal_lua_State(Object* apArg1)
{
    apArg1->vf158();
}
}   // namespace ns_hkbInternal_hks_ChunkVisitor_pre_hkbInternal_lua_State

// @f4 0x141a5b950
namespace ns_hkbInternal_hks_ChunkVisitor_pre_hkbInternal_hks_InternString {
typedef void (*Callback0V)(void);

void hkbInternal_hks_ChunkVisitor_pre_hkbInternal_hks_InternString(int64_t *argument1,int64_t argument2)
{
  if ((argument2 == 0) || ((*(uint64_t *)(argument2 + 8) & 0x8000000000000000) != 0)) {
    return;
  }
                     ((Callback0V)(*(uint64_t *)(*argument1 + 0x4f0)))();
  return;
}
}   // namespace ns_hkbInternal_hks_ChunkVisitor_pre_hkbInternal_hks_InternString

// @f4 0x141a5b980
namespace ns_hkbInternal_hks_ChunkVisitor_pre_hkbInternal_LuaPlus_LuaObject {
// src: PC_PDB_2019 0x141a5b980
namespace hkbInternal {
namespace LuaPlus {
class LuaObject;
}
namespace hks {
class ChunkVisitor {
public:
    virtual void pre(LuaPlus::LuaObject* p);
};
}
}

void hkbInternal::hks::ChunkVisitor::pre(hkbInternal::LuaPlus::LuaObject* p)
{
    (void)p;
}
}   // namespace ns_hkbInternal_hks_ChunkVisitor_pre_hkbInternal_LuaPlus_LuaObject

// @f4 0x141a5b990
namespace ns_hkbInternal_hks_ChunkVisitor_pre_hkbInternal_hks_UpValue {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf151();
    virtual void vf152();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void vf158();
};


void hkbInternal_hks_ChunkVisitor_pre_hkbInternal_hks_UpValue(Object* apArg1)
{
    apArg1->vf158();
}
}   // namespace ns_hkbInternal_hks_ChunkVisitor_pre_hkbInternal_hks_UpValue

// @f4 0x141a5b9a0
namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_hkbInternal_hks_Method_Array_hkbInternal_hksInstruction {
struct Counter
{
    uint8_t unknown000[0xb8];
    uint64_t unknown0b8;
    uint8_t unknown0c0[0xb0];
    uint64_t unknown170;
};

void hkbInternal_hks_MemoryAllocationsByType_pre_hkbInternal_hks_Method_Array_hkbInternal_hksInstruction(Counter* counter, const uint32_t& value)
{
    uint64_t amount = (uint64_t)value << 2;
    if (amount != 0)
    {
        counter->unknown0b8 += amount;
        counter->unknown170++;
    }
}
}   // namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_hkbInternal_hks_Method_Array_hkbInternal_hksInstruction

// @f4 0x141a5b9c0
namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_hkbInternal_hks_Method_Array_u_int {
struct Counter
{
    uint8_t unknown000[0xa0];
    uint64_t unknown0a0;
    uint8_t unknown0a8[0xb0];
    uint64_t unknown158;
};

void hkbInternal_hks_MemoryAllocationsByType_pre_hkbInternal_hks_Method_Array_u_int(Counter* object, const uint32_t& count)
{
    uint64_t amount = (uint64_t)count << 2;
    if (amount != 0)
    {
        object->unknown0a0 += amount;
        ++object->unknown158;
    }
}
}   // namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_hkbInternal_hks_Method_Array_u_int

// @f4 0x141a5b9e0
namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_hkbInternal_hks_Method_Array_hkbInternal_hks_Method {
struct Container
{
    uint8_t unknown000[0xc8];
    uint64_t unknown0c8;
    uint8_t unknown0d0[0xb0];
    uint64_t unknown180;
};

void hkbInternal_hks_MemoryAllocationsByType_pre_hkbInternal_hks_Method_Array_hkbInternal_hks_Method(Container* container, const uint32_t& count)
{
    uint64_t bytes = uint64_t(count) << 3;
    if (bytes != 0)
    {
        container->unknown0c8 += bytes;
        ++container->unknown180;
    }
}
}   // namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_hkbInternal_hks_Method_Array_hkbInternal_hks_Method

// @f4 0x141a5ba00
namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_hkbInternal_hks_Method_Array_hkbInternal_hks_InternString {
struct Unknown
{
    uint8_t unknown000[0xa8];
    uint64_t unknown0a8;
    uint8_t unknown0b0[0xb0];
    uint64_t unknown160;
};

void hkbInternal_hks_MemoryAllocationsByType_pre_hkbInternal_hks_Method_Array_hkbInternal_hks_InternString(Unknown* object, const uint32_t& count)
{
    uint64_t bytes = (uint64_t)count << 3;
    if (bytes != 0)
    {
        object->unknown0a8 += bytes;
        object->unknown160++;
    }
}
}   // namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_hkbInternal_hks_Method_Array_hkbInternal_hks_InternString

// @f4 0x141a5ba20
namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_hkbInternal_hks_Method_Array_hkbInternal_HksObject {
struct Counter
{
    uint8_t unknown000[0xc0];
    uint64_t unknown0c0;
    uint8_t unknown0c8[0xb0];
    uint64_t unknown178;
};

void hkbInternal_hks_MemoryAllocationsByType_pre_hkbInternal_hks_Method_Array_hkbInternal_HksObject(Counter* object, const uint32_t& count)
{
    uint64_t amount = (uint64_t)count << 4;
    if (amount != 0)
    {
        object->unknown0c0 += amount;
        ++object->unknown178;
    }
}
}   // namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_hkbInternal_hks_Method_Array_hkbInternal_HksObject

// @f4 0x141a5ba40
namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_hkbScriptInternal {
struct Object
{
    uint8_t unknown000[0xb0];
    uint64_t unknown0b0;
    uint8_t unknown0b8[0xb0];
    uint64_t unknown168;
};

void hkbInternal_hks_MemoryAllocationsByType_pre_hkbScriptInternal(Object* object, const uint32_t& count)
{
    uint64_t bytes = (uint64_t)count << 4;
    if (bytes != 0)
    {
        object->unknown0b0 += bytes;
        ++object->unknown168;
    }
}
}   // namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_hkbScriptInternal

// @f4 0x141a5ba60
namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_hkbInternal_hks_ApiStack {
namespace hkbInternal {

struct HksObject { char data[16]; };

namespace hks {

struct ApiStack
{
    HksObject* top;         // 0x00
    HksObject* base;        // 0x08
    HksObject* alloc_top;   // 0x10
    HksObject* bottom;      // 0x18
};

class Visitor
{
public:
    virtual ~Visitor();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void Slot68();
    virtual void Slot69();
    virtual void Slot70();
    virtual void Slot71();
    virtual void Slot72();
    virtual void Slot73();
    virtual void Slot74();
    virtual void Slot75();
    virtual void Slot76();
    virtual void Slot77();
    virtual void Slot78();
    virtual void Slot79();
    virtual void Slot80();
    virtual void Slot81();
    virtual void Slot82();
    virtual void Slot83();
    virtual void Slot84();
    virtual void Slot85();
    virtual void Slot86();
    virtual void Slot87();
    virtual void Slot88();
    virtual void Slot89();
    virtual void Slot90();
    virtual void Slot91();
    virtual void Slot92();
    virtual void Slot93();
    virtual void Slot94();
    virtual void Slot95();
    virtual void Slot96();
    virtual void Slot97();
    virtual void Slot98();
    virtual void Slot99();
    virtual void Slot100();
    virtual void Slot101();
    virtual void pre(ApiStack& obj);
    char pad08[0x10];
};

class MemoryAllocationsByType : public Visitor
{
public:
    virtual void pre(ApiStack& obj);
    unsigned long long m_bytes[23];     // 0x18
    unsigned long long m_count[23];     // 0xd0
};
// src: PC_PDB_2019 0x141a5ba60
void MemoryAllocationsByType::pre(ApiStack& obj)
{
    unsigned int size = !obj.bottom ? 0 : (unsigned int)((obj.alloc_top - obj.bottom) + 5) * (unsigned int)sizeof(HksObject);
    size_t bytes = size;
    if (bytes)
    {
        m_bytes[2] += bytes;
        m_count[2]++;
    }
}
}}
}   // namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_hkbInternal_hks_ApiStack

// @f4 0x141a5baa0
namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_hkbInternal_hks_GarbageCollector_GreyStack {
namespace hkbInternal { namespace hks { namespace GarbageCollector {

struct GreyStack
{
    int m_first;
    int m_field4;
    int m_field8;
    int m_fieldC;
    unsigned __int64 m_field10;
};

struct MemoryAllocationsByType
{
    void pre(GreyStack& stack);
};

void MemoryAllocationsByType::pre(GreyStack& stack)
{
    unsigned __int64 delta = stack.m_field10 << 4;
    if (delta == 0)
        return;
    *(__int64*)((char*)this + 0x40) += delta;
    ++*(unsigned __int64*)((char*)this + 0xf8);
}

} } }
}   // namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_hkbInternal_hks_GarbageCollector_GreyStack

// @f4 0x141a5bac0
namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_hkbInternal_hks_GarbageCollector_ResumeStack {
// src: PC_PDB_2019 0x141a5bac0
void hkbInternal_hks_MemoryAllocationsByType_pre_hkbInternal_hks_GarbageCollector_ResumeStack(void* self, void* other) {
    unsigned long long count = (unsigned long long)*(unsigned int*)((char*)other + 0xc) << 5;
    if (count) {
        *(long long*)((char*)self + 0x48) += count;
        ++*(long long*)((char*)self + 0x100);
    }
}
}   // namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_hkbInternal_hks_GarbageCollector_ResumeStack

// @f4 0x141a5bae0
namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_hkbInternal_hks_GarbageCollector_WeakStack {
// src: PC_PDB_2019 0x141a5bae0
void hkbInternal_hks_MemoryAllocationsByType_pre_hkbInternal_hks_GarbageCollector_WeakStack(void* self, void* other) {
    unsigned long long count = (unsigned long long)(unsigned int)*(int*)((char*)other + 0xc) << 4;
    if (count) {
        *(long long*)((char*)self + 0x50) += count;
        ++*(long long*)((char*)self + 0x108);
    }
}
}   // namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_hkbInternal_hks_GarbageCollector_WeakStack

// @f4 0x141a5bb00
namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_hkbInternal_hks_CallStack {
void hkbInternal_hks_MemoryAllocationsByType_pre_hkbInternal_hks_CallStack(int64_t argument1,int64_t *argument2)
{
  int64_t value1;

  if (*argument2 != 0) {
    value1 = ((argument2[1] - *argument2) / 0x18) * 0x18;
    if (value1 != 0) {
      *(int64_t *)(argument1 + 0x20) = *(int64_t *)(argument1 + 0x20) + value1;
      *(int64_t *)(argument1 + 0xd8) = *(int64_t *)(argument1 + 0xd8) + 1;
    }
  }
  return;
}
}   // namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_hkbInternal_hks_CallStack

// @f4 0x141a5bb50
namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_hkbInternal_hks_GarbageCollector {
void hkbInternal_hks_MemoryAllocationsByType_pre_hkbInternal_hks_GarbageCollector(int64_t argument1,int64_t argument2)
{
  int64_t value1;

  value1 = *(int64_t *)(argument2 + 0x98) * 8;
  if (value1 != 0) {
    *(int64_t *)(argument1 + 0x40) = *(int64_t *)(argument1 + 0x40) + value1;
    *(int64_t *)(argument1 + 0xf8) = *(int64_t *)(argument1 + 0xf8) + 1;
  }
  return;
}
}   // namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_hkbInternal_hks_GarbageCollector

// @f4 0x141a5bb70
namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_hkbInternal_hks_StringTable {
struct Counter
{
    uint8_t pad00[0x30];
    uint64_t total;
    uint8_t pad38[0xe8 - 0x38];
    uint64_t count;
};

struct Source
{
    uint8_t pad00[0xc];
    uint32_t value;
};

void hkbInternal_hks_MemoryAllocationsByType_pre_hkbInternal_hks_StringTable(Counter* counter, Source* source)
{
    uint64_t amount = (uint64_t)(source->value + 1) << 3;
    if (amount != 0)
    {
        counter->total += amount;
        ++counter->count;
    }
}
}   // namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_hkbInternal_hks_StringTable

// @f4 0x141a5bb90
namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_hkbInternal_hks_HashTable {
unsigned __int64 hkbInternal_hks_HashTable_getHashPartBytes(unsigned int part);

struct HashTable
{
    unsigned __int64 m_allocated;
    int m_f8;
    int m_fc;
    int m_f10;
    int m_f14;
    int m_f18;
    unsigned int m_part;
    int m_f20;
    int m_f24;
    int m_f28;
    int m_f2c;
    unsigned int m_buckets;
};

namespace hkbInternal {
namespace hks {

struct MemoryAllocationsByType
{
    virtual void pre(HashTable* table);
};

}

}

// src: PC_PDB_2019 0x141a5bb90
void hkbInternal::hks::MemoryAllocationsByType::pre(HashTable* table)
{
    if (table)
    {
        unsigned __int64 bytes = table->m_allocated >> 10;
        if (bytes)
        {
            *(unsigned __int64*)((char*)this + 0x60) += bytes;
            ++*(unsigned __int64*)((char*)this + 0x118);
        }
    }
    unsigned __int64 tableBytes = (unsigned __int64)table->m_buckets << 4;
    if (tableBytes)
    {
        *(unsigned __int64*)((char*)this + 0x70) += tableBytes;
        ++*(unsigned __int64*)((char*)this + 0x128);
    }
    unsigned int part = table->m_part + 1;
    unsigned __int64 partBytes = hkbInternal_hks_HashTable_getHashPartBytes(part);
    if (partBytes)
    {
        *(unsigned __int64*)((char*)this + 0x68) += partBytes;
        ++*(unsigned __int64*)((char*)this + 0x120);
    }
}
}   // namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_hkbInternal_hks_HashTable

// @f4 0x141a5bbf0
namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_hkbInternal_hks_HksClosure {
void hkbInternal_hks_MemoryAllocationsByType_pre_hkbInternal_hks_HksClosure(int64_t argument1,uint64_t *argument2)
{
  if ((argument2 != (uint64_t *)0x0) && ((*argument2 >> 10) != 0)){
    *(int64_t *)(argument1 + 0x88) = *(int64_t *)(argument1 + 0x88) + (*argument2 >> 10);
    *(int64_t *)(argument1 + 0x140) = *(int64_t *)(argument1 + 0x140) + 1;
  }
  return;
}
}   // namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_hkbInternal_hks_HksClosure

// @f4 0x141a5bc20
namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_hkbInternal_hks_HksGlobal {
struct Obj
{
    void hkbInternal_hks_MemoryAllocationsByType_pre_hkbInternal_hks_HksGlobal();
};

void Obj::hkbInternal_hks_MemoryAllocationsByType_pre_hkbInternal_hks_HksGlobal()
{
}
}   // namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_hkbInternal_hks_HksGlobal

// @f4 0x141a5bc30
namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_hkbInternal_hks_Method {
void hkbInternal_hks_MemoryAllocationsByType_pre_hkbInternal_hks_Method(int64_t argument1,uint64_t *argument2)
{
  if ((argument2 != (uint64_t *)0x0) && ((*argument2 >> 10) != 0)){
    *(int64_t *)(argument1 + 0x98) = *(int64_t *)(argument1 + 0x98) + (*argument2 >> 10);
    *(int64_t *)(argument1 + 0x150) = *(int64_t *)(argument1 + 0x150) + 1;
  }
  return;
}
}   // namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_hkbInternal_hks_Method

// @f4 0x141a5bc60
namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_hkbInternal_hks_UserData {
// src: PC_PDB_2019 0x141a5bc60
void hkbInternal_hks_MemoryAllocationsByType_pre_hkbInternal_hks_UserData(void* self, void* other) {
    unsigned long long count = *(unsigned long long*)other >> 0xa;
    if (count) {
        *(long long*)((char*)self + 0x58) += count;
        ++*(long long*)((char*)self + 0x110);
    }
}
}   // namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_hkbInternal_hks_UserData

// @f4 0x141a5bc80
namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_hkbInternal_hks_cclosure {
void hkbInternal_hks_MemoryAllocationsByType_pre_hkbInternal_hks_cclosure(int64_t argument1,uint64_t *argument2)
{
  if ((argument2 != (uint64_t *)0x0) && ((*argument2 >> 10) != 0)){
    *(int64_t *)(argument1 + 0x80) = *(int64_t *)(argument1 + 0x80) + (*argument2 >> 10);
    *(int64_t *)(argument1 + 0x138) = *(int64_t *)(argument1 + 0x138) + 1;
  }
  return;
}
}   // namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_hkbInternal_hks_cclosure

// @f4 0x141a5bcb0
namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_hkbInternal_lua_State {
void hkbInternal_hks_MemoryAllocationsByType_pre_hkbInternal_lua_State(int64_t argument1,uint64_t *argument2)
{
  if ((argument2 != (uint64_t *)0x0) && ((*argument2 >> 10) != 0)){
    *(int64_t *)(argument1 + 0x18) = *(int64_t *)(argument1 + 0x18) + (*argument2 >> 10);
    *(int64_t *)(argument1 + 0xd0) = *(int64_t *)(argument1 + 0xd0) + 1;
  }
  return;
}
}   // namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_hkbInternal_lua_State

// @f4 0x141a5bcd0
namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_hkbInternal_hks_InternString {
struct Counter
{
    char pad00[0x38];
    uint64_t total;
    char pad40[0xf0 - 0x40];
    uint64_t count;
};

struct Object
{
    uint64_t unk00;
    uint64_t value;
};

void hkbInternal_hks_MemoryAllocationsByType_pre_hkbInternal_hks_InternString(Counter* counter, Object* entry)
{
    uint64_t value = entry->value;
    if (value & 0x8000000000000000ULL)
        return;

    value &= 0x3FFFFFFFFFFFFFFFULL;
    value += 0x1b;
    if (value == 0)
        return;

    counter->total += value;
    ++counter->count;
}
}   // namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_hkbInternal_hks_InternString

// @f4 0x141a5bd10
namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_hkbInternal_LuaPlus_LuaObject {
struct Obj
{
    void hkbInternal_hks_MemoryAllocationsByType_pre_hkbInternal_LuaPlus_LuaObject();
};

void Obj::hkbInternal_hks_MemoryAllocationsByType_pre_hkbInternal_LuaPlus_LuaObject()
{
}
}   // namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_hkbInternal_LuaPlus_LuaObject

// @f4 0x141a5bd20
namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_hkbInternal_hks_StructInst {
void hkbInternal_hks_MemoryAllocationsByType_pre_hkbInternal_hks_StructInst(int64_t argument1,uint64_t *argument2)
{
  int64_t value1;

  if ((argument2 != (uint64_t *)0x0) && ((*argument2 >> 10) != 0)){
    *(int64_t *)(argument1 + 0x78) = *(int64_t *)(argument1 + 0x78) + (*argument2 >> 10);
    *(int64_t *)(argument1 + 0x130) = *(int64_t *)(argument1 + 0x130) + 1;
  }
  value1 = (uint64_t)*(uint8_t *)((int64_t)argument2[3] + *(int64_t *)argument2[3] * 0x18 + 0x19) * 8 +
          0x18;
  if (value1 != 0) {
    *(int64_t *)(argument1 + 0x78) = *(int64_t *)(argument1 + 0x78) + value1;
    *(int64_t *)(argument1 + 0x130) = *(int64_t *)(argument1 + 0x130) + 1;
  }
  return;
}
}   // namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_hkbInternal_hks_StructInst

// @f4 0x141a5bd70
namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_hkbInternal_hks_UpValue {
void hkbInternal_hks_MemoryAllocationsByType_pre_hkbInternal_hks_UpValue(int64_t argument1,uint64_t *argument2)
{
  if ((argument2 != (uint64_t *)0x0) && ((*argument2 >> 10) != 0)){
    *(int64_t *)(argument1 + 0x90) = *(int64_t *)(argument1 + 0x90) + (*argument2 >> 10);
    *(int64_t *)(argument1 + 0x148) = *(int64_t *)(argument1 + 0x148) + 1;
  }
  return;
}
}   // namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_hkbInternal_hks_UpValue

// @f4 0x141a5bda0
namespace ns_hkbInternal_hks_Visitor_pre_hkbInternal_hks_StructProto {
struct Obj
{
    void hkbInternal_hks_Visitor_pre_hkbInternal_hks_StructProto();
};

void Obj::hkbInternal_hks_Visitor_pre_hkbInternal_hks_StructProto()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_pre_hkbInternal_hks_StructProto

// @f4 0x141a5bdb0
namespace ns_hkbInternal_hks_Visitor_pre_hkbInternal_hks_ResumeData_Entry {
struct Obj
{
    void hkbInternal_hks_Visitor_pre_hkbInternal_hks_ResumeData_Entry();
};

void Obj::hkbInternal_hks_Visitor_pre_hkbInternal_hks_ResumeData_Entry()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_pre_hkbInternal_hks_ResumeData_Entry

// @f4 0x141a5bdc0
namespace ns_hkbInternal_hks_Visitor_pre_hkbInternal_hks_Method_Array_hkbInternal_hksInstruction {
struct Obj
{
    void hkbInternal_hks_Visitor_pre_hkbInternal_hks_Method_Array_hkbInternal_hksInstruction();
};

void Obj::hkbInternal_hks_Visitor_pre_hkbInternal_hks_Method_Array_hkbInternal_hksInstruction()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_pre_hkbInternal_hks_Method_Array_hkbInternal_hksInstruction

// @f4 0x141a5bdd0
namespace ns_hkbInternal_hks_Visitor_pre_hkbInternal_hks_Method_Array_u_int {
class hkVisitorTag
{
public:
    virtual void hkbInternal_hks_Visitor_pre_hkbInternal_hks_Method_Array_u_int();
};

// src: PC_PDB_2019 0x141a5bdd0
void hkVisitorTag::hkbInternal_hks_Visitor_pre_hkbInternal_hks_Method_Array_u_int()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_pre_hkbInternal_hks_Method_Array_u_int

// @f4 0x141a5bde0
namespace ns_hkbInternal_hks_Visitor_pre_hkbInternal_hks_Method_Array_hkbInternal_hks_Method {
struct Obj
{
    void hkbInternal_hks_Visitor_pre_hkbInternal_hks_Method_Array_hkbInternal_hks_Method();
};

void Obj::hkbInternal_hks_Visitor_pre_hkbInternal_hks_Method_Array_hkbInternal_hks_Method()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_pre_hkbInternal_hks_Method_Array_hkbInternal_hks_Method

// @f4 0x141a5bdf0
namespace ns_hkbInternal_hks_Visitor_pre_hkbInternal_hks_Method_Array_hkbInternal_hks_InternString {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::InternString), 56 bytes
class InternString {
public:
    uint8_t m_data[56];
};

// src: PC_PDB_2019 (hkbInternal::hks::Method), a struct
struct Method {
    template <class T>
    class Array {
    public:
        uint8_t m_data[16];
    };
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void pre(Method::Array<InternString*>& obj);
};

}
}

// The base visitor ignores this node kind.
// src: PC_PDB_2019 0x141a5bdf0
void hkbInternal::hks::Visitor::pre(Method::Array<InternString*>& obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_pre_hkbInternal_hks_Method_Array_hkbInternal_hks_InternString

// @f4 0x141a5be00
namespace ns_hkbInternal_hks_Visitor_pre_hkbInternal_hks_Method_Array_hkbInternal_HksObject {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::CallStack)
class CallStack {
public:
    // src: PC_PDB_2019 (hkbInternal::hks::CallStack::ActivationRecord)
    struct ActivationRecord {
        uint8_t m_data[16];
    };
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void pre(CallStack::ActivationRecord& obj);
};

}
}

// The base visitor ignores activation records.
// src: PC_PDB_2019 0x141a5be00
void hkbInternal::hks::Visitor::pre(CallStack::ActivationRecord& obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_pre_hkbInternal_hks_Method_Array_hkbInternal_HksObject

// @f4 0x141a5be10
namespace ns_hkbInternal_hks_Visitor_pre_hkbScriptInternal {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::Method), a struct
struct Method {
    struct LocalInfo {
        uint8_t m_data[16];
    };

    template <class T>
    class Array {
    public:
        uint8_t m_data[16];
    };
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void pre(Method::Array<Method::LocalInfo>& obj);
};

}
}

// The base visitor ignores local-info arrays.
// src: PC_PDB_2019 0x141a5be10
void hkbInternal::hks::Visitor::pre(Method::Array<Method::LocalInfo>& obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_pre_hkbScriptInternal

// @f4 0x141a5be20
namespace ns_hkbInternal_hks_Visitor_pre_hkbInternal_hks_CallStack_ActivationRecord {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::GarbageCollector), 336 bytes
class GarbageCollector {
public:
    // src: PC_PDB_2019 (hkbInternal::hks::GarbageCollector::GreyStack)
    struct GreyStack {
        uint8_t m_data[16];
    };
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void pre(GarbageCollector::GreyStack& obj);
};

}
}

// The base visitor ignores grey stacks.
// src: PC_PDB_2019 0x141a5be20
void hkbInternal::hks::Visitor::pre(GarbageCollector::GreyStack& obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_pre_hkbInternal_hks_CallStack_ActivationRecord

// @f4 0x141a5be30
namespace ns_hkbInternal_hks_Visitor_pre_hkbInternal_hks_ApiStack {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::ApiStack)
struct ApiStack {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void pre(ApiStack& obj);
};

}
}

// The base visitor ignores the API stack.
// src: PC_PDB_2019 0x141a5be30
void hkbInternal::hks::Visitor::pre(ApiStack& obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_pre_hkbInternal_hks_ApiStack

// @f4 0x141a5be40
namespace ns_hkbInternal_hks_Visitor_pre_hkbInternal_hks_GarbageCollector_GreyStack {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::Method), a struct
struct Method {
    struct LocalInfo {
        uint8_t m_data[16];
    };
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void pre(Method::LocalInfo& obj);
};

}
}

// The base visitor ignores local info.
// src: PC_PDB_2019 0x141a5be40
void hkbInternal::hks::Visitor::pre(Method::LocalInfo& obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_pre_hkbInternal_hks_GarbageCollector_GreyStack

// @f4 0x141a5be50
namespace ns_hkbInternal_hks_Visitor_pre_hkbInternal_HksObject {
// src: PC_PDB_2019 0x141a5be50
namespace hkbInternal {

struct HksObject {
    unsigned int t;
    unsigned char v[8];
};

namespace hks {

class Visitor {
protected:
    virtual void pre(HksObject& obj);
};

void Visitor::pre(HksObject&) {
}

}  // namespace hks
}  // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_Visitor_pre_hkbInternal_HksObject

// @f4 0x141a5be60
namespace ns_hkbInternal_hks_Visitor_pre_hkbInternal_hks_Method_LocalInfo {
namespace hkbInternal {
namespace hks {

struct ProtoList;

class Visitor {
protected:
    virtual void pre(ProtoList&);
};

// src: PC_PDB_2019 0x141a5be60
void Visitor::pre(ProtoList&) {
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_Visitor_pre_hkbInternal_hks_Method_LocalInfo

// @f4 0x141a5be70
namespace ns_hkbInternal_hks_Visitor_pre_hkbInternal_hks_HksClosure_MethodCache {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::HksClosure), a struct
struct HksClosure {
    // src: PC_PDB_2019 (hkbInternal::hks::HksClosure::MethodCache)
    struct MethodCache {
        uint8_t m_data[16];
    };
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void pre(HksClosure::MethodCache& obj);
};

}
}

// The base visitor ignores closure method caches.
// src: PC_PDB_2019 0x141a5be70
void hkbInternal::hks::Visitor::pre(HksClosure::MethodCache& obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_pre_hkbInternal_hks_HksClosure_MethodCache

// @f4 0x141a5be80
namespace ns_hkbInternal_hks_Visitor_pre_hkbInternal_hks_ProtoList {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::ResumeData_Closure), a struct
struct ResumeData_Closure {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void pre(ResumeData_Closure& obj);
};

}
}

// The base visitor ignores this resume-data node.
// src: PC_PDB_2019 0x141a5be80
void hkbInternal::hks::Visitor::pre(ResumeData_Closure& obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_pre_hkbInternal_hks_ProtoList

// @f4 0x141a5be90
namespace ns_hkbInternal_hks_Visitor_pre_hkbInternal_hks_ResumeData_CClosure {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::ResumeData_CClosure), a struct
struct ResumeData_CClosure {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void pre(ResumeData_CClosure& obj);
};

}
}

// The base visitor ignores this resume-data node.
// src: PC_PDB_2019 0x141a5be90
void hkbInternal::hks::Visitor::pre(ResumeData_CClosure& obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_pre_hkbInternal_hks_ResumeData_CClosure

// @f4 0x141a5bea0
namespace ns_hkbInternal_hks_Visitor_pre_hkbInternal_hks_ResumeData_Closure {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::ResumeData_Table), a struct
struct ResumeData_Table {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void pre(ResumeData_Table& obj);
};

}
}

// The base visitor ignores this resume-data node.
// src: PC_PDB_2019 0x141a5bea0
void hkbInternal::hks::Visitor::pre(ResumeData_Table& obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_pre_hkbInternal_hks_ResumeData_Closure

// @f4 0x141a5beb0
namespace ns_hkbInternal_hks_Visitor_pre_hkbInternal_hks_ResumeData_State {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::ResumeData_State), a struct
struct ResumeData_State {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void pre(ResumeData_State& obj);
};

}
}

// The base visitor ignores this resume-data node.
// src: PC_PDB_2019 0x141a5beb0
void hkbInternal::hks::Visitor::pre(ResumeData_State& obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_pre_hkbInternal_hks_ResumeData_State

// @f4 0x141a5bec0
namespace ns_hkbInternal_hks_Visitor_pre_hkbInternal_hks_ResumeData_Table {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::GarbageCollector), 336 bytes
class GarbageCollector {
public:
    // src: PC_PDB_2019 (hkbInternal::hks::GarbageCollector::ResumeStack)
    struct ResumeStack {
        uint8_t m_data[16];
    };
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void pre(GarbageCollector::ResumeStack& obj);
};

}
}

// The base visitor ignores resume stacks.
// src: PC_PDB_2019 0x141a5bec0
void hkbInternal::hks::Visitor::pre(GarbageCollector::ResumeStack& obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_pre_hkbInternal_hks_ResumeData_Table

// @f4 0x141a5bed0
namespace ns_hkbInternal_hks_Visitor_pre_hkbInternal_hks_ResumeData_Userdata {
namespace hkbInternal {
namespace hks {

struct ResumeData_Header { uint64_t reserved; };
struct UserData;

struct ResumeData_Userdata {
    ResumeData_Header h;
    UserData* m_data;
};

struct Node;

class Visitor {
protected:
    virtual void pre(ResumeData_Userdata& data);
};

} // namespace hks
} // namespace hkbInternal

// src: PC_PDB_2019 0x141a5bed0
void hkbInternal::hks::Visitor::pre(hkbInternal::hks::ResumeData_Userdata& data)
{
    (void)data;
}
}   // namespace ns_hkbInternal_hks_Visitor_pre_hkbInternal_hks_ResumeData_Userdata

// @f4 0x141a5bee0
namespace ns_hkbInternal_hks_Visitor_pre_hkbInternal_hks_GarbageCollector_ResumeStack {
// src: PC_PDB_2019 0x141a5bee0
// hkbInternal::hks::Visitor::pre(hkbInternal::hks::CallStack&) — slot 93; no work to do.
namespace hkbInternal {
namespace hks {

class CallStack;

class Visitor {
public:
    virtual void pre(CallStack&);
};

void Visitor::pre(CallStack&) {}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_Visitor_pre_hkbInternal_hks_GarbageCollector_ResumeStack

// @f4 0x141a5bef0
namespace ns_hkbInternal_hks_Visitor_pre_hkbInternal_hks_GarbageCollector_WeakStack {
// A visitor base whose pre hook has nothing to do: it just returns.
class hkBaseObject {
public:
    virtual void hkbInternal_hks_Visitor_pre_hkbInternal_hks_GarbageCollector_WeakStack();
};

// src: PC_PDB_2019 0x141a5bef0
void hkBaseObject::hkbInternal_hks_Visitor_pre_hkbInternal_hks_GarbageCollector_WeakStack() {}
}   // namespace ns_hkbInternal_hks_Visitor_pre_hkbInternal_hks_GarbageCollector_WeakStack

// @f4 0x141a5bf00
namespace ns_hkbInternal_hks_Visitor_pre_hkbInternal_hks_CallStack {
namespace hkbInternal { namespace hks {

class MemoryManager;

class Visitor {
protected:
    virtual void pre(MemoryManager&);
};

} }

// src: PC_PDB_2019 0x141a5bf00
void hkbInternal::hks::Visitor::pre(hkbInternal::hks::MemoryManager&) {}
}   // namespace ns_hkbInternal_hks_Visitor_pre_hkbInternal_hks_CallStack

// @f4 0x141a5bf10
namespace ns_hkbInternal_hks_Visitor_pre_hkbInternal_hks_GarbageCollector {
// src: PC_PDB_2019 0x141a5bf10
class hkBaseObject {
public:
    virtual void hkbInternal_hks_Visitor_pre_hkbInternal_hks_GarbageCollector();
};

void hkBaseObject::hkbInternal_hks_Visitor_pre_hkbInternal_hks_GarbageCollector() {}
}   // namespace ns_hkbInternal_hks_Visitor_pre_hkbInternal_hks_GarbageCollector

// @f4 0x141a5bf20
namespace ns_hkbInternal_hks_Visitor_pre_hkbInternal_hks_MemoryManager {
struct Obj
{
    void hkbInternal_hks_Visitor_pre_hkbInternal_hks_MemoryManager();
};

void Obj::hkbInternal_hks_Visitor_pre_hkbInternal_hks_MemoryManager()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_pre_hkbInternal_hks_MemoryManager

// @f4 0x141a5bf30
namespace ns_hkbInternal_hks_Visitor_pre_hkbInternal_hks_StringTable {
struct Obj
{
    void hkbInternal_hks_Visitor_pre_hkbInternal_hks_StringTable();
};

void Obj::hkbInternal_hks_Visitor_pre_hkbInternal_hks_StringTable()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_pre_hkbInternal_hks_StringTable

// @f4 0x141a5bf40
namespace ns_hkbInternal_hks_Visitor_pre_hkbInternal_hks_Method_DebugInfo {
struct Obj
{
    void hkbInternal_hks_Visitor_pre_hkbInternal_hks_Method_DebugInfo();
};

void Obj::hkbInternal_hks_Visitor_pre_hkbInternal_hks_Method_DebugInfo()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_pre_hkbInternal_hks_Method_DebugInfo

// @f4 0x141a5bf50
namespace ns_hkbInternal_hks_Visitor_pre_hkbInternal_hks_HashTable {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::HashTable), a struct
struct HashTable {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void pre(HashTable* obj);
};

}
}

// The base visitor ignores this node kind.
// src: PC_PDB_2019 0x141a5bf50
void hkbInternal::hks::Visitor::pre(HashTable* obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_pre_hkbInternal_hks_HashTable

// @f4 0x141a5bf60
namespace ns_hkbInternal_hks_Visitor_pre_hkbInternal_hks_HksClosure {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::Method), a struct
struct Method {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void pre(Method* obj);
};

}
}

// The base visitor ignores this node kind.
// src: PC_PDB_2019 0x141a5bf60
void hkbInternal::hks::Visitor::pre(Method* obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_pre_hkbInternal_hks_HksClosure

// @f4 0x141a5bf70
namespace ns_hkbInternal_hks_Visitor_pre_hkbInternal_hks_HksGlobal {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::HksGlobal), a struct
struct HksGlobal {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void pre(HksGlobal* obj);
};

}
}

// The base visitor ignores this node kind.
// src: PC_PDB_2019 0x141a5bf70
void hkbInternal::hks::Visitor::pre(HksGlobal* obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_pre_hkbInternal_hks_HksGlobal

// @f4 0x141a5bf80
namespace ns_hkbInternal_hks_Visitor_pre_hkbInternal_hks_Method {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::WeakStack_Entry), a struct
struct WeakStack_Entry {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void pre(WeakStack_Entry* obj);
};

}
}

// The base visitor ignores this node kind.
// src: PC_PDB_2019 0x141a5bf80
void hkbInternal::hks::Visitor::pre(WeakStack_Entry* obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_pre_hkbInternal_hks_Method

// @f4 0x141a5bf90
namespace ns_hkbInternal_hks_Visitor_pre_hkbInternal_hks_UserData {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::UserData), a struct
struct UserData {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void pre(UserData* obj);
};

}
}

// The base visitor ignores this node kind.
// src: PC_PDB_2019 0x141a5bf90
void hkbInternal::hks::Visitor::pre(UserData* obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_pre_hkbInternal_hks_UserData

// @f4 0x141a5bfa0
namespace ns_hkbInternal_hks_Visitor_pre_hkbInternal_hks_WeakStack_Entry {
namespace hkbInternal {

// src: PC_PDB_2019 (hkbInternal::lua_State), 232 bytes
struct lua_State {
    uint8_t m_data[232];
};

namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void pre(lua_State* obj);
};

}
}

// The base visitor ignores the Lua state.
// src: PC_PDB_2019 0x141a5bfa0
void hkbInternal::hks::Visitor::pre(hkbInternal::lua_State* obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_pre_hkbInternal_hks_WeakStack_Entry

// @f4 0x141a5bfb0
namespace ns_hkbInternal_hks_Visitor_pre_hkbInternal_hks_cclosure {
namespace hkbInternal {
namespace hks {

struct cclosure;

class Visitor {
protected:
    // src: PC_PDB_2019 0x141a5bfb0
    virtual void pre(cclosure* closure);
};

void Visitor::pre(cclosure* closure) {}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_Visitor_pre_hkbInternal_hks_cclosure

// @f4 0x141a5bfc0
namespace ns_hkbInternal_hks_Visitor_pre_hkbInternal_lua_State {
struct Obj
{
    void hkbInternal_hks_Visitor_pre_hkbInternal_lua_State();
};

void Obj::hkbInternal_hks_Visitor_pre_hkbInternal_lua_State()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_pre_hkbInternal_lua_State

// @f4 0x141a5bfd0
namespace ns_hkbInternal_hks_Visitor_pre_hkbInternal_hks_InternString {
struct Obj
{
    void hkbInternal_hks_Visitor_pre_hkbInternal_hks_InternString();
};

void Obj::hkbInternal_hks_Visitor_pre_hkbInternal_hks_InternString()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_pre_hkbInternal_hks_InternString

// @f4 0x141a5bfe0
namespace ns_hkbInternal_hks_Visitor_pre_hkbInternal_LuaPlus_LuaObject {
struct Obj
{
    void hkbInternal_hks_Visitor_pre_hkbInternal_LuaPlus_LuaObject();
};

void Obj::hkbInternal_hks_Visitor_pre_hkbInternal_LuaPlus_LuaObject()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_pre_hkbInternal_LuaPlus_LuaObject

// @f4 0x141a5bff0
namespace ns_hkbInternal_hks_Visitor_pre_hkbInternal_hks_StructInst {
struct Obj
{
    void hkbInternal_hks_Visitor_pre_hkbInternal_hks_StructInst();
};

void Obj::hkbInternal_hks_Visitor_pre_hkbInternal_hks_StructInst()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_pre_hkbInternal_hks_StructInst

// @f4 0x141a5d000
namespace ns_hkbInternal_stateGetStackPosition {
struct Container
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
    uint64_t end;
    uint64_t begin;
};

int hkbInternal_stateGetStackPosition(Container* container, int index)
{
    if ((uint32_t)(index + 0x270f) <= 0x270f)
    {
        int64_t count = (int64_t)(container->end - container->begin) >> 4;
        return (int)count + 1 + index;
    }
    return index;
}
}   // namespace ns_hkbInternal_stateGetStackPosition

// @f4 0x141a5d030
namespace ns_hkbInternal_hks_stateIsMain {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x200];
    void* m200; // +0x200
};


bool hkbInternal_hks_stateIsMain(Object* apArg1)
{
    return ((void*)apArg1->m10->m200 == (void*)apArg1);
}
}   // namespace ns_hkbInternal_hks_stateIsMain

// @f4 0x141a5d040
namespace ns_hkbInternal_hks_statePopCallsite {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x90];
    Object2* m90; // +0x90
};

struct Object2
{
    uint8_t pad0[0x100];
    void* m100; // +0x100
};


void* hkbInternal_hks_statePopCallsite(Object* apArg1)
{
    void* value = apArg1->m90;
    apArg1->m90 = (Object2*)apArg1->m90->m100;
    return value;
}
}   // namespace ns_hkbInternal_hks_statePopCallsite

// @f4 0x141a5d060
namespace ns_hkbInternal_hks_statePushCallsite {
void hkbInternal_hks_statePushCallsite(int64_t argument1,int64_t argument2)
{
  *(uint64_t *)(argument2 + 0x100) = *(uint64_t *)(argument1 + 0x90);
  *(int64_t *)(argument1 + 0x90) = argument2;
  return;
}
}   // namespace ns_hkbInternal_hks_statePushCallsite

// @f4 0x141a5d080
namespace ns_hkbInternal_hks_GarbageCollector_stop {
struct Object;

struct Object
{
    uint8_t pad0[0x118];
    unsigned char m118; // +0x118
};


void hkbInternal_hks_GarbageCollector_stop(Object* apArg1)
{
    apArg1->m118 = 1;
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_stop

// @f4 0x141a5d090
namespace ns_hkbInternal_hks_stringHash {
namespace hkbInternal {
namespace hks {

static __forceinline uint32_t rot32(uint32_t x, uint32_t k) {
    return (x << k) | (x >> (32 - k));
}

// Computes the Havok Script lookup3-based string hash over up to 31 bytes.
// src: PC_PDB_2019 0x141a5d090
uint32_t stringHash(const char* str, size_t len) {
    uint32_t a, b, c;
    a = b = c = 0x6b6f7265u + static_cast<uint32_t>(len);
    size_t n = (len < 31) ? len : 31;

    if (n > 12) {
        a += reinterpret_cast<const uint32_t*>(str)[0];
        b += reinterpret_cast<const uint32_t*>(str)[1];
        c += reinterpret_cast<const uint32_t*>(str)[2];
        a -= c; a ^= rot32(c, 4);  c += b;
        b -= a; b ^= rot32(a, 6);  a += c;
        c -= b; c ^= rot32(b, 8);  b += a;
        a -= c; a ^= rot32(c, 16); c += b;
        b -= a; b ^= rot32(a, 19); a += c;
        c -= b; c ^= rot32(b, 4);  b += a;
        n -= 12;
        str += 12;
    }
    if (n > 12) {
        a += reinterpret_cast<const uint32_t*>(str)[0];
        b += reinterpret_cast<const uint32_t*>(str)[1];
        c += reinterpret_cast<const uint32_t*>(str)[2];
        a -= c; a ^= rot32(c, 4);  c += b;
        b -= a; b ^= rot32(a, 6);  a += c;
        c -= b; c ^= rot32(b, 8);  b += a;
        a -= c; a ^= rot32(c, 16); c += b;
        b -= a; b ^= rot32(a, 19); a += c;
        c -= b; c ^= rot32(b, 4);  b += a;
        n -= 12;
        str += 12;
    }

    const uint8_t* k8 = reinterpret_cast<const uint8_t*>(str);
    const uint32_t* k = reinterpret_cast<const uint32_t*>(str);
    switch (n) {
        case 12: c += k[2]; b += k[1]; a += k[0]; break;
        case 11: c += static_cast<uint32_t>(k8[10]) << 8;
        case 10: c += static_cast<uint32_t>(k8[9]) << 16;
        case 9:  c += static_cast<uint32_t>(k8[8]) << 24;
        case 8:  b += k[1]; a += k[0]; break;
        case 7:  b += static_cast<uint32_t>(k8[6]) << 8;
        case 6:  b += static_cast<uint32_t>(k8[5]) << 16;
        case 5:  b += static_cast<uint32_t>(k8[4]) << 24;
        case 4:  a += k[0]; break;
        case 3:  a += static_cast<uint32_t>(k8[2]) << 8;
        case 2:  a += static_cast<uint32_t>(k8[1]) << 16;
        case 1:  a += static_cast<uint32_t>(k8[0]) << 24; break;
        case 0:  return c;
    }

    c ^= b; c -= rot32(b, 14);
    a ^= c; a -= rot32(c, 11);
    b ^= a; b -= rot32(a, 25);
    c ^= b; c -= rot32(b, 16);
    a ^= c; a -= rot32(c, 4);
    b ^= a; b -= rot32(a, 14);
    c ^= b; c -= rot32(b, 24);
    return c;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_stringHash

// @f4 0x141a5d300
namespace ns_hkbInternal_hks_Visitor_target_hkbInternal_hks_StructProto {
struct Obj
{
    void hkbInternal_hks_Visitor_target_hkbInternal_hks_StructProto();
};

void Obj::hkbInternal_hks_Visitor_target_hkbInternal_hks_StructProto()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_target_hkbInternal_hks_StructProto

// @f4 0x141a5d310
namespace ns_hkbInternal_hks_Visitor_target_hkbInternal_hks_ResumeData_Entry {
struct Obj
{
    void hkbInternal_hks_Visitor_target_hkbInternal_hks_ResumeData_Entry();
};

void Obj::hkbInternal_hks_Visitor_target_hkbInternal_hks_ResumeData_Entry()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_target_hkbInternal_hks_ResumeData_Entry

// @f4 0x141a5d320
namespace ns_hkbInternal_hks_Visitor_target_hkbInternal_hks_Method_Array_hkbInternal_hksInstruction {
// src: PC_PDB_2019 0x141a5d320
// hkbInternal::hks::Visitor::target(Method::Array<Method*>&)
// Virtual slot 59: the default visitor callback does nothing.

namespace hkbInternal {
namespace hks {

struct Method
{
    template <class T>
    struct Array;
};

class Visitor
{
protected:
    virtual void target(Method::Array<Method*>&);
};

void Visitor::target(Method::Array<Method*>&)
{
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_Visitor_target_hkbInternal_hks_Method_Array_hkbInternal_hksInstruction

// @f4 0x141a5d330
namespace ns_hkbInternal_hks_Visitor_target_hkbInternal_hks_Method_Array_u_int {
struct Obj
{
    void hkbInternal_hks_Visitor_target_hkbInternal_hks_Method_Array_u_int();
};

void Obj::hkbInternal_hks_Visitor_target_hkbInternal_hks_Method_Array_u_int()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_target_hkbInternal_hks_Method_Array_u_int

// @f4 0x141a5d340
namespace ns_hkbInternal_hks_Visitor_target_hkbInternal_hks_Method_Array_hkbInternal_hks_Method {
struct Obj
{
    void hkbInternal_hks_Visitor_target_hkbInternal_hks_Method_Array_hkbInternal_hks_Method();
};

void Obj::hkbInternal_hks_Visitor_target_hkbInternal_hks_Method_Array_hkbInternal_hks_Method()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_target_hkbInternal_hks_Method_Array_hkbInternal_hks_Method

// @f4 0x141a5d350
namespace ns_hkbInternal_hks_Visitor_target_hkbInternal_hks_Method_Array_hkbInternal_hks_InternString {
struct Obj
{
    void hkbInternal_hks_Visitor_target_hkbInternal_hks_Method_Array_hkbInternal_hks_InternString();
};

void Obj::hkbInternal_hks_Visitor_target_hkbInternal_hks_Method_Array_hkbInternal_hks_InternString()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_target_hkbInternal_hks_Method_Array_hkbInternal_hks_InternString

// @f4 0x141a5d360
namespace ns_hkbInternal_hks_Visitor_target_hkbInternal_hks_Method_Array_hkbInternal_HksObject {
struct Obj
{
    void hkbInternal_hks_Visitor_target_hkbInternal_hks_Method_Array_hkbInternal_HksObject();
};

void Obj::hkbInternal_hks_Visitor_target_hkbInternal_hks_Method_Array_hkbInternal_HksObject()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_target_hkbInternal_hks_Method_Array_hkbInternal_HksObject

// @f4 0x141a5d370
namespace ns_hkbInternal_hks_Visitor_target_hkbScriptInternal {
class VisitorStub { public: virtual void hkbInternal_hks_Visitor_target_hkbScriptInternal(); };

// src: PC_PDB_2019 0x141a5d370
void VisitorStub::hkbInternal_hks_Visitor_target_hkbScriptInternal() {}
}   // namespace ns_hkbInternal_hks_Visitor_target_hkbScriptInternal

// @f4 0x141a5d380
namespace ns_hkbInternal_hks_Visitor_target_hkbInternal_hks_CallStack_ActivationRecord {
struct Obj
{
    void hkbInternal_hks_Visitor_target_hkbInternal_hks_CallStack_ActivationRecord();
};

void Obj::hkbInternal_hks_Visitor_target_hkbInternal_hks_CallStack_ActivationRecord()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_target_hkbInternal_hks_CallStack_ActivationRecord

// @f4 0x141a5d390
namespace ns_hkbInternal_hks_Visitor_target_hkbInternal_hks_ApiStack {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::ApiStack), a struct
struct ApiStack {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void target(ApiStack& obj);
};

}
}

// The base visitor ignores this node kind.
// src: PC_PDB_2019 0x141a5d390
void hkbInternal::hks::Visitor::target(ApiStack& obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_target_hkbInternal_hks_ApiStack

// @f4 0x141a5d3a0
namespace ns_hkbInternal_hks_Visitor_target_hkbInternal_hks_GarbageCollector_GreyStack {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::Method), a struct
struct Method {
    struct LocalInfo {
        uint8_t m_data[16];
    };
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void target(Method::LocalInfo& obj);
};

}
}

// The base visitor ignores local info.
// src: PC_PDB_2019 0x141a5d3a0
void hkbInternal::hks::Visitor::target(Method::LocalInfo& obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_target_hkbInternal_hks_GarbageCollector_GreyStack

// @f4 0x141a5d3b0
namespace ns_hkbInternal_hks_Visitor_target_hkbInternal_HksObject {
namespace hkbInternal {

// src: PC_PDB_2019 (hkbInternal::HksObject), 16 bytes
struct HksObject {
    uint8_t m_data[16];
};

namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void target(HksObject& obj);
};

}
}

// The base visitor ignores objects.
// src: PC_PDB_2019 0x141a5d3b0
void hkbInternal::hks::Visitor::target(hkbInternal::HksObject& obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_target_hkbInternal_HksObject

// @f4 0x141a5d3c0
namespace ns_hkbInternal_hks_Visitor_target_hkbInternal_hks_Method_LocalInfo {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::ProtoList), a struct
struct ProtoList {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void target(ProtoList& obj);
};

}
}

// The base visitor ignores prototype lists.
// src: PC_PDB_2019 0x141a5d3c0
void hkbInternal::hks::Visitor::target(ProtoList& obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_target_hkbInternal_hks_Method_LocalInfo

// @f4 0x141a5d3d0
namespace ns_hkbInternal_hks_Visitor_target_hkbInternal_hks_HksClosure_MethodCache {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::HksClosure), a struct
struct HksClosure {
    struct MethodCache {
        uint8_t m_data[16];
    };
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void target(HksClosure::MethodCache& obj);
};

}
}

// The base visitor ignores closure method caches.
// src: PC_PDB_2019 0x141a5d3d0
void hkbInternal::hks::Visitor::target(HksClosure::MethodCache& obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_target_hkbInternal_hks_HksClosure_MethodCache

// @f4 0x141a5d3e0
namespace ns_hkbInternal_hks_Visitor_target_hkbInternal_hks_ProtoList {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::ResumeData_Closure), a struct
struct ResumeData_Closure {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void target(ResumeData_Closure& obj);
};

}
}

// The base visitor ignores resume-data closures.
// src: PC_PDB_2019 0x141a5d3e0
void hkbInternal::hks::Visitor::target(ResumeData_Closure& obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_target_hkbInternal_hks_ProtoList

// @f4 0x141a5d3f0
namespace ns_hkbInternal_hks_Visitor_target_hkbInternal_hks_ResumeData_CClosure {
struct Obj
{
    void hkbInternal_hks_Visitor_target_hkbInternal_hks_ResumeData_CClosure();
};

void Obj::hkbInternal_hks_Visitor_target_hkbInternal_hks_ResumeData_CClosure()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_target_hkbInternal_hks_ResumeData_CClosure

// @f4 0x141a5d400
namespace ns_hkbInternal_hks_Visitor_target_hkbInternal_hks_ResumeData_Closure {
// src: PC_PDB_2019 0x141a5d400
// hkbInternal::hks::Visitor, virtual function slot 50.

namespace hkbInternal {

struct lua_State;

namespace hks {

struct ResumeData_Header {
    uint64_t data;
};
struct HashTable;

struct ResumeData_Table {
    ResumeData_Header h;       // +0
    HashTable* m_table;        // +8
    unsigned int m_arrayIndex; // +16
    unsigned int m_hashIndex;  // +20
    int m_weakness;            // +24
};

class Visitor {
public:
    struct Node;
    virtual ~Visitor() {}
protected:
    virtual void target(ResumeData_Table&);
    Node* visited;    // +8
    lua_State* m_state; // +16
};

void Visitor::target(ResumeData_Table&) {
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_Visitor_target_hkbInternal_hks_ResumeData_Closure

// @f4 0x141a5d410
namespace ns_hkbInternal_hks_Visitor_target_hkbInternal_hks_ResumeData_State {
struct Obj
{
    void hkbInternal_hks_Visitor_target_hkbInternal_hks_ResumeData_State();
};

void Obj::hkbInternal_hks_Visitor_target_hkbInternal_hks_ResumeData_State()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_target_hkbInternal_hks_ResumeData_State

// @f4 0x141a5d420
namespace ns_hkbInternal_hks_Visitor_target_hkbInternal_hks_ResumeData_Table {
namespace hkbInternal {
namespace hks {

struct GarbageCollector {
    struct ResumeStack;
};

class Visitor {
public:
    virtual void target(GarbageCollector::ResumeStack&);
};

} // namespace hks
} // namespace hkbInternal

// src: PC_PDB_2019 0x141a5d420
void hkbInternal::hks::Visitor::target(GarbageCollector::ResumeStack&) {}
}   // namespace ns_hkbInternal_hks_Visitor_target_hkbInternal_hks_ResumeData_Table

// @f4 0x141a5d430
namespace ns_hkbInternal_hks_Visitor_target_hkbInternal_hks_ResumeData_Userdata {
struct Obj
{
    void hkbInternal_hks_Visitor_target_hkbInternal_hks_ResumeData_Userdata();
};

void Obj::hkbInternal_hks_Visitor_target_hkbInternal_hks_ResumeData_Userdata()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_target_hkbInternal_hks_ResumeData_Userdata

// @f4 0x141a5d440
namespace ns_hkbInternal_hks_Visitor_target_hkbInternal_hks_GarbageCollector_ResumeStack {
struct Obj
{
    void hkbInternal_hks_Visitor_target_hkbInternal_hks_GarbageCollector_ResumeStack();
};

void Obj::hkbInternal_hks_Visitor_target_hkbInternal_hks_GarbageCollector_ResumeStack()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_target_hkbInternal_hks_GarbageCollector_ResumeStack

// @f4 0x141a5d450
namespace ns_hkbInternal_hks_Visitor_target_hkbInternal_hks_GarbageCollector_WeakStack {
namespace hkbInternal {
namespace hks {

namespace GarbageCollector {
struct WeakStack;
}

class Visitor {
protected:
    virtual void target(GarbageCollector::WeakStack&);
};

} // namespace hks
} // namespace hkbInternal

// src: PC_PDB_2019 0x141a5d450
void hkbInternal::hks::Visitor::target(hkbInternal::hks::GarbageCollector::WeakStack&) {}
}   // namespace ns_hkbInternal_hks_Visitor_target_hkbInternal_hks_GarbageCollector_WeakStack

// @f4 0x141a5d460
namespace ns_hkbInternal_hks_Visitor_target_hkbInternal_hks_CallStack {
struct Obj
{
    void hkbInternal_hks_Visitor_target_hkbInternal_hks_CallStack();
};

void Obj::hkbInternal_hks_Visitor_target_hkbInternal_hks_CallStack()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_target_hkbInternal_hks_CallStack

// @f4 0x141a5d470
namespace ns_hkbInternal_hks_Visitor_target_hkbInternal_hks_GarbageCollector {
struct Obj
{
    void hkbInternal_hks_Visitor_target_hkbInternal_hks_GarbageCollector();
};

void Obj::hkbInternal_hks_Visitor_target_hkbInternal_hks_GarbageCollector()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_target_hkbInternal_hks_GarbageCollector

// @f4 0x141a5d480
namespace ns_hkbInternal_hks_Visitor_target_hkbInternal_hks_MemoryManager {
namespace hkbInternal {
namespace hks {
namespace Method {
struct DebugInfo;
}
class Visitor {
protected:
    virtual void target(Method::DebugInfo* p);
};
}
}

// src: PC_PDB_2019 0x141a5d480
void hkbInternal::hks::Visitor::target(Method::DebugInfo*) {}
}   // namespace ns_hkbInternal_hks_Visitor_target_hkbInternal_hks_MemoryManager

// @f4 0x141a5d490
namespace ns_hkbInternal_hks_Visitor_target_hkbInternal_hks_StringTable {
struct Obj
{
    void hkbInternal_hks_Visitor_target_hkbInternal_hks_StringTable();
};

void Obj::hkbInternal_hks_Visitor_target_hkbInternal_hks_StringTable()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_target_hkbInternal_hks_StringTable

// @f4 0x141a5d4a0
namespace ns_hkbInternal_hks_Visitor_target_hkbInternal_hks_Method_DebugInfo {
struct Obj
{
    void hkbInternal_hks_Visitor_target_hkbInternal_hks_Method_DebugInfo();
};

void Obj::hkbInternal_hks_Visitor_target_hkbInternal_hks_Method_DebugInfo()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_target_hkbInternal_hks_Method_DebugInfo

// @f4 0x141a5d4b0
namespace ns_hkbInternal_hks_Visitor_target_hkbInternal_hks_HashTable {
struct Obj
{
    void hkbInternal_hks_Visitor_target_hkbInternal_hks_HashTable();
};

void Obj::hkbInternal_hks_Visitor_target_hkbInternal_hks_HashTable()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_target_hkbInternal_hks_HashTable

// @f4 0x141a5d4c0
namespace ns_hkbInternal_hks_Visitor_target_hkbInternal_hks_HksClosure {
// src: PC_PDB_2019 0x141a5d4c0
namespace hkbInternal {
namespace hks {

struct Method;

class Visitor {
protected:
    virtual void target(Method*);
};

void Visitor::target(Method*)
{
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_Visitor_target_hkbInternal_hks_HksClosure

// @f4 0x141a5d4d0
namespace ns_hkbInternal_hks_Visitor_target_hkbInternal_hks_HksGlobal {
struct Obj
{
    void hkbInternal_hks_Visitor_target_hkbInternal_hks_HksGlobal();
};

void Obj::hkbInternal_hks_Visitor_target_hkbInternal_hks_HksGlobal()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_target_hkbInternal_hks_HksGlobal

// @f4 0x141a5d4e0
namespace ns_hkbInternal_hks_Visitor_target_hkbInternal_hks_Method {
struct Obj
{
    void hkbInternal_hks_Visitor_target_hkbInternal_hks_Method();
};

void Obj::hkbInternal_hks_Visitor_target_hkbInternal_hks_Method()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_target_hkbInternal_hks_Method

// @f4 0x141a5d4f0
namespace ns_hkbInternal_hks_Visitor_target_hkbInternal_hks_UserData {
struct Obj
{
    void hkbInternal_hks_Visitor_target_hkbInternal_hks_UserData();
};

void Obj::hkbInternal_hks_Visitor_target_hkbInternal_hks_UserData()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_target_hkbInternal_hks_UserData

// @f4 0x141a5d500
namespace ns_hkbInternal_hks_Visitor_target_hkbInternal_hks_WeakStack_Entry {
namespace hkbInternal {

// src: PC_PDB_2019 (hkbInternal::lua_State), 232 bytes
struct lua_State {
    uint8_t m_data[232];
};

namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void target(lua_State* obj);
};

}
}

// The base visitor ignores the Lua state.
// src: PC_PDB_2019 0x141a5d500
void hkbInternal::hks::Visitor::target(hkbInternal::lua_State* obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_target_hkbInternal_hks_WeakStack_Entry

// @f4 0x141a5d510
namespace ns_hkbInternal_hks_Visitor_target_hkbInternal_hks_cclosure {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::cclosure), a struct
struct cclosure {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void target(cclosure* obj);
};

}
}

// The base visitor ignores C closures.
// src: PC_PDB_2019 0x141a5d510
void hkbInternal::hks::Visitor::target(cclosure* obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_target_hkbInternal_hks_cclosure

// @f4 0x141a5d520
namespace ns_hkbInternal_hks_Visitor_target_hkbInternal_lua_State {
namespace hkbInternal {
namespace LuaPlus {

// src: PC_PDB_2019 (hkbInternal::LuaPlus::LuaObject), a class
class LuaObject;

}

namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void target(LuaPlus::LuaObject* obj);
};

}
}

// The base visitor ignores Lua objects.
// src: PC_PDB_2019 0x141a5d520
void hkbInternal::hks::Visitor::target(hkbInternal::LuaPlus::LuaObject* obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_target_hkbInternal_lua_State

// @f4 0x141a5d530
namespace ns_hkbInternal_hks_Visitor_target_hkbInternal_hks_InternString {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::InternString), 56 bytes
class InternString {
public:
    uint8_t m_data[56];
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void target(InternString* obj);
};

}
}

// The base visitor ignores interned strings.
// src: PC_PDB_2019 0x141a5d530
void hkbInternal::hks::Visitor::target(InternString* obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_target_hkbInternal_hks_InternString

// @f4 0x141a5d540
namespace ns_hkbInternal_hks_Visitor_target_hkbInternal_LuaPlus_LuaObject {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::UpValue), a class
class UpValue {
public:
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void target(UpValue* obj);
};

}
}

// The base visitor ignores up values.
// src: PC_PDB_2019 0x141a5d540
void hkbInternal::hks::Visitor::target(UpValue* obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_target_hkbInternal_LuaPlus_LuaObject

// @f4 0x141a5d550
namespace ns_hkbInternal_hks_Visitor_target_hkbInternal_hks_StructInst {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::StructInst), a class
class StructInst {
public:
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void target(StructInst* obj);
};

}
}

// The base visitor ignores struct instances.
// src: PC_PDB_2019 0x141a5d550
void hkbInternal::hks::Visitor::target(StructInst* obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_target_hkbInternal_hks_StructInst

// @f4 0x141a5d560
namespace ns_hkbInternal_hks_Visitor_target_hkbInternal_hks_UpValue {
namespace hkbInternal {
namespace hks {

class UpValue;

class Visitor {
protected:
    virtual void target(UpValue* value);
};

} // namespace hks
} // namespace hkbInternal

// src: PC_PDB_2019 0x141a5d560
void hkbInternal::hks::Visitor::target(hkbInternal::hks::UpValue* value)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_target_hkbInternal_hks_UpValue

// @f4 0x141a5d570
namespace ns_hkbInternal_hks_Metatable_toStruct {
namespace hkbInternal
{
    namespace hks
    {
        struct StructInst;

        class Metatable
        {
        public:
            StructInst* toStruct() const;
        };

        // A metatable pointer with its low tag bit set refers to a struct instance:
        // clearing the bit gives the instance.
        // src: PC_PDB_2019 0x141a5d570
        StructInst* Metatable::toStruct() const
        {
            return reinterpret_cast<StructInst*>(reinterpret_cast<size_t>(this) & ~static_cast<size_t>(1));
        }
    }
}
}   // namespace ns_hkbInternal_hks_Metatable_toStruct

// @f4 0x141a5d580
namespace ns_hkbInternal_hks_Metatable_toTable {
// src: PC_PDB_2019 0x141a5d580  hkbInternal::hks::HashTable* hkbInternal::hks::Metatable::toTable() const
struct hkbInternal_hks_Metatable_toTable
{
    hkbInternal_hks_Metatable_toTable();
};

hkbInternal_hks_Metatable_toTable::hkbInternal_hks_Metatable_toTable()
{
}
}   // namespace ns_hkbInternal_hks_Metatable_toTable

// @f4 0x141a5d590
namespace ns_hkbInternal_hks_toboolean_reg {
namespace hkbInternal {
union HksValue {
    int boolean;
    double number;
    void* ptr;
};
struct HksObject {
    unsigned int t;
    HksValue v;
};
namespace hks {
// src: PC_PDB_2019 0x141a5d590
int toboolean_reg(HksObject o) {
    const __m128i value = _mm_castps_si128(_mm_loadu_ps(reinterpret_cast<const float*>(&o)));
    if ((value.m128i_u8[0] & 0xf) != 0) {
        if ((static_cast<unsigned char>(_mm_cvtsi128_si32(value)) & 0xf) != 1 ||
            _mm_cvtsi128_si32(_mm_srli_si128(value, 8)) != 0)
            return 1;
    }
    return 0;
}
}
}
}   // namespace ns_hkbInternal_hks_toboolean_reg

// @f4 0x141a5d5c0
namespace ns_hkbInternal_hks_tonumber {
struct ValueNode {
    uint32_t flags;
    uint32_t unk04;
    union {
        uint32_t intValue;
        void* ptr;
    } data;
};

struct RefCounted {
    uint32_t unk00;
    uint32_t unk04;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
};

int hkbInternal_hks_stringToNumber(void* data, uint64_t count, float* out);

int hkbInternal_hks_tonumber(ValueNode* node, float* out)
{
    uint32_t kind = node->flags & 0xf;
    if (kind == 3) {
        *(uint32_t*)out = node->data.intValue;
        return 0;
    }
    if (kind == 4) {
        RefCounted* ref = (RefCounted*)node->data.ptr;
        uint64_t count = ref->unk08 & 0x3fffffffffffffffULL;
        float result;
        if (hkbInternal_hks_stringToNumber((char*)ref + 0x14, count, &result) != 0) {
            *out = result;
            return 0;
        }
    }
    return 1;
}
}   // namespace ns_hkbInternal_hks_tonumber

// @f4 0x141a5d950
namespace ns_hkbInternal_hks_ChunkVisitor_visit_chunk {
namespace hkbInternal { namespace hks {
class GenericChunkHeader {
public:
    unsigned __int64 m_flags;
};
class ChunkVisitor {
public:
    virtual ~ChunkVisitor() {}
    virtual void visit_chunk(GenericChunkHeader* obj);
};
class ReachableChunksAreValid : public ChunkVisitor {
public:
    virtual void visit_chunk(GenericChunkHeader* obj);
};
} }

// src: PC_PDB_2019 0x141a5d950
void hkbInternal::hks::ReachableChunksAreValid::visit_chunk(GenericChunkHeader* obj) {}
}   // namespace ns_hkbInternal_hks_ChunkVisitor_visit_chunk

// @f4 0x141a5d960
namespace ns_hkbInternal_hks_ReachableChunksAreValid_visit_chunk_hkbInternal_hks_ChunkHeader {
namespace hkbInternal {
namespace hks {

class ChunkHeader;
class ChunkVisitor;

class ReachableChunksAreValid {
public:
    virtual void visit_chunk(ChunkHeader* obj);
};

// src: PC_PDB_2019 0x141a5d960
void ReachableChunksAreValid::visit_chunk(ChunkHeader*) {}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_ReachableChunksAreValid_visit_chunk_hkbInternal_hks_ChunkHeader

// @f4 0x141a5d970
namespace ns_hkbInternal_hks_ReachableChunksAreValid_visit_chunk_hkbInternal_hks_GenericChunkHeader {
struct Obj
{
    void hkbInternal_hks_ReachableChunksAreValid_visit_chunk();
};

void Obj::hkbInternal_hks_ReachableChunksAreValid_visit_chunk()
{
}
}   // namespace ns_hkbInternal_hks_ReachableChunksAreValid_visit_chunk_hkbInternal_hks_GenericChunkHeader

// @f4 0x141a5d980
namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_Metatable {
extern "C" void hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_StructInst(void* self, void* item);
extern "C" void hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_HashTable(void* self, void* item);

void hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_Metatable(void* self, void* item)
{
    if (item == 0)
        return;
    if (((unsigned __int64)item & 1) != 0)
        hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_StructInst(self, (void*)((unsigned __int64)item & ~1ull));
    else
        hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_HashTable(self, item);
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_Metatable

// @f4 0x141a5d9a0
namespace ns_hkbInternal_hks_vm_call {
namespace hkbInternal
{
    struct lua_State;
    struct hksInstruction;
}

// The interpreter's call routine; it takes the argument count widened to 64 bits.
void hkbInternal_hks_vm_call_internal(hkbInternal::lua_State* s, __int64 nargs, int nresults, hkbInternal::hksInstruction const* pc);

namespace hkbInternal
{
    namespace hks
    {
        // Calls the function below the nargs arguments on the stack of s.
        // src: PC_PDB_2019 0x141a5d9a0
        void vm_call(lua_State* s, int nargs, int nresults, hksInstruction const* pc)
        {
            hkbInternal_hks_vm_call_internal(s, nargs, nresults, pc);
        }
    }
}
}   // namespace ns_hkbInternal_hks_vm_call

// @f4 0x141a5d9b0
namespace ns_hkbInternal_hks_MemoryBuffer_write_hkbInternal_lua_State_void_u_int64 {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        class MemoryBuffer
        {
        public:
            char* m_data;
            uint64_t m_size;
            uint64_t m_curr;
            lua_State* m_state;

            void grow();
            int write(lua_State* s, void const* data, uint64_t numBytes);
        };
    }
}

// src: PC_PDB_2019 0x141a5d9b0
int hkbInternal::hks::MemoryBuffer::write(hkbInternal::lua_State* s, void const* data, uint64_t numBytes)
{
    uint64_t remaining = numBytes;
    uint8_t const* source = (uint8_t const*)data;
    if (remaining != 0)
    {
        do
        {
            if (m_curr == m_size)
                grow();
            uint8_t value = *source;
            uint64_t offset = m_curr;
            char* buffer = m_data;
            buffer[offset] = (char)value;
            ++m_curr;
            ++source;
            --remaining;
        } while (remaining != 0);
    }
    return 0;
}
}   // namespace ns_hkbInternal_hks_MemoryBuffer_write_hkbInternal_lua_State_void_u_int64

// @f4 0x141a5da70
namespace ns_frexpf {
// src: PC_PDB_2019 0x141a5da70

float frexpf(float x, int* e)
{
    return (float)frexp((double)x, e);
}
}   // namespace ns_frexpf

// @f4 0x141a5da90
namespace ns_ldexpf {
// src: PC_PDB_2019 0x141a5da90

float ldexpf(float x, int e)
{
    return (float)ldexp((double)x, e);
}
}   // namespace ns_ldexpf

// @f4 0x142ae6cc0
namespace ns_init_hkbInternal_hks_StaticStringCache_s_strings {
struct LuaShortString {
    uint64_t header;
    uint64_t lengthAndFlags;
    uint32_t hash;
    char text[30];
};

extern LuaShortString hkbInternal_hks_StaticStringCache_s_strings[];
extern void hkbInternal_hkss_stringCopy(char* buffer, size_t capacity, const char* text);

template<size_t N>
static void InitString(LuaShortString& entry, const char (&name)[N], uint32_t hash) {
    entry.lengthAndFlags = (uint64_t(1) << 63) | (N - 1);
    entry.hash = hash;
    hkbInternal_hkss_stringCopy(entry.text, sizeof(entry.text), name);
}

void init_hkbInternal_hks_StaticStringCache_s_strings() {
    hkbInternal_hkss_stringCopy(hkbInternal_hks_StaticStringCache_s_strings[0].text, sizeof(hkbInternal_hks_StaticStringCache_s_strings[0].text), "__mode");
    InitString(hkbInternal_hks_StaticStringCache_s_strings[1], "__index", 0xf6fa1f49u);
    InitString(hkbInternal_hks_StaticStringCache_s_strings[2], "__newindex", 0xb62369cu);
    InitString(hkbInternal_hks_StaticStringCache_s_strings[3], "__add", 0x9d679cbfu);
    InitString(hkbInternal_hks_StaticStringCache_s_strings[4], "__sub", 0x33cd504bu);
    InitString(hkbInternal_hks_StaticStringCache_s_strings[5], "__mul", 0x146aac39u);
    InitString(hkbInternal_hks_StaticStringCache_s_strings[6], "__div", 0x65b334cu);
    InitString(hkbInternal_hks_StaticStringCache_s_strings[7], "__mod", 0x83fefdb8u);
    InitString(hkbInternal_hks_StaticStringCache_s_strings[8], "__pow", 0x613c2ca1u);
    InitString(hkbInternal_hks_StaticStringCache_s_strings[9], "__concat", 0x80a05bf3u);
    InitString(hkbInternal_hks_StaticStringCache_s_strings[10], "__len", 0xf20d5abdu);
    InitString(hkbInternal_hks_StaticStringCache_s_strings[11], "__unm", 0xfa71ddb8u);
    InitString(hkbInternal_hks_StaticStringCache_s_strings[12], "__le", 0xe0ca2e36u);
    InitString(hkbInternal_hks_StaticStringCache_s_strings[13], "__eq", 0xb3f92b90u);
    InitString(hkbInternal_hks_StaticStringCache_s_strings[14], "__lt", 0x9cbc9a2bu);
    InitString(hkbInternal_hks_StaticStringCache_s_strings[15], "__gc", 0xa9c1d5bcu);
    InitString(hkbInternal_hks_StaticStringCache_s_strings[16], "__call", 0xee42e51fu);
    InitString(hkbInternal_hks_StaticStringCache_s_strings[17], "__viz", 0x487a8256u);
    InitString(hkbInternal_hks_StaticStringCache_s_strings[18], "__self", 0x5ab21669u);
    InitString(hkbInternal_hks_StaticStringCache_s_strings[19], "arg", 0xa549bb93u);
    InitString(hkbInternal_hks_StaticStringCache_s_strings[20], "n", 0xd7939498u);
    InitString(hkbInternal_hks_StaticStringCache_s_strings[21], "Error: Out of memory.", 0xc8adcef2u);
    InitString(hkbInternal_hks_StaticStringCache_s_strings[22], "KoreInternal_GCFinalizerState", 0xb91a1df1u);
    InitString(hkbInternal_hks_StaticStringCache_s_strings[23], "__structmeta", 0xd22fc9c8u);
    InitString(hkbInternal_hks_StaticStringCache_s_strings[24], "__structbacking", 0xb1c83739u);
    InitString(hkbInternal_hks_StaticStringCache_s_strings[25], "__testdummy", 0xecd42f88u);
    InitString(hkbInternal_hks_StaticStringCache_s_strings[26], "no value", 0x55e3312du);
    InitString(hkbInternal_hks_StaticStringCache_s_strings[27], "nil", 0x6b8ba168u);
    InitString(hkbInternal_hks_StaticStringCache_s_strings[28], "boolean", 0x2c3ac6u);
    InitString(hkbInternal_hks_StaticStringCache_s_strings[29], "userdata", 0xcbd10a3fu);
    InitString(hkbInternal_hks_StaticStringCache_s_strings[30], "number", 0xcf453f2u);
    InitString(hkbInternal_hks_StaticStringCache_s_strings[31], "string", 0xc536ee64u);
    InitString(hkbInternal_hks_StaticStringCache_s_strings[32], "table", 0x419d59b7u);
    InitString(hkbInternal_hks_StaticStringCache_s_strings[33], "function", 0x1accfe46u);
    InitString(hkbInternal_hks_StaticStringCache_s_strings[34], "userdata", 0xcbd10a3fu);
    InitString(hkbInternal_hks_StaticStringCache_s_strings[35], "thread", 0xa15d5cdau);
    InitString(hkbInternal_hks_StaticStringCache_s_strings[36], "function", 0x1accfe46u);
    InitString(hkbInternal_hks_StaticStringCache_s_strings[37], "function", 0x1accfe46u);
    InitString(hkbInternal_hks_StaticStringCache_s_strings[38], "ui64", 0x39022129u);
    InitString(hkbInternal_hks_StaticStringCache_s_strings[39], "struct", 0xde375174u);
    InitString(hkbInternal_hks_StaticStringCache_s_strings[40], "__isUsedForReffing", 0xc5a886b4u);
}
}   // namespace ns_init_hkbInternal_hks_StaticStringCache_s_strings

// @f4 0x142ae7400
namespace ns_init_hkbInternal_s_defaultCompilerSettings {
extern unsigned char s_defaultCompilerSettings[];
void hkbInternal_HksCompilerSettings_ctor(void*);

void init_hkbInternal_s_defaultCompilerSettings()
{
    hkbInternal_HksCompilerSettings_ctor(s_defaultCompilerSettings);
}
}   // namespace ns_init_hkbInternal_s_defaultCompilerSettings
