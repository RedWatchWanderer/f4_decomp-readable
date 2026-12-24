// Functions of Umbra/QueryState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <cmath>
#include <cstdint>
#include "NiPoint3.h"
#include <new>
#include <stdint.h>

// @f4 0x1428b8610
namespace ns_Umbra_QueryState_setGateStates {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void Umbra_QueryState_setGateStates(UnkObject* self, void* value) {
    self->unk18 = value;
}
}   // namespace ns_Umbra_QueryState_setGateStates

// @f4 0x142902a40
namespace ns_Umbra_QueryState_ctor {
struct Buffer
{
    uint8_t* unk00;
    uint8_t* unk08;
    uint8_t* unk10;
    uint8_t* unk18;
    uint64_t unk20;
};

struct Object
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t unk38;
    uint64_t unk40;
    Buffer unk48;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    Buffer* unk98;
    uint32_t unkA0;
    uint32_t unkA4;
    uint32_t unkA8;
    uint32_t unkAC;
    uint32_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
};

Object* Umbra_QueryState_ctor(Object* object, uint8_t* buffer, uint64_t size)
{
    uint64_t zero = 0;
    Buffer* nested = &object->unk48;
    uint8_t* aligned = reinterpret_cast<uint8_t*>((uintptr_t)(buffer + 15) & ~(uintptr_t)15);
    object->unk00 = zero;
    uint8_t* end = buffer + size;
    object->unk08 = zero;
    object->unk10 = zero;
    object->unk18 = zero;
    object->unk20 = zero;
    object->unk30 = zero;
    object->unk38 = (uint32_t)zero;
    object->unk40 = zero;

    nested->unk10 = end;
    nested->unk00 = reinterpret_cast<uint8_t*>(zero);

    nested->unk08 = aligned;
    nested->unk18 = aligned;
    nested->unk20 = static_cast<uint64_t>(end - aligned);

    object->unk78 = zero;
    object->unk80 = zero;
    object->unk70 = zero;
    object->unk88 = zero;
    object->unk90 = zero;

    object->unk98 = nested;
    object->unkA0 = 1;
    object->unkA4 = 1;
    object->unkA8 = 1;

    Object* result = object;
    (&object->unkB0)[0] = 0xffffffff;
    (&object->unkB8)[0] = zero;
    (&object->unkC0)[0] = zero;
    (&object->unkC8)[0] = zero;

    return result;
}
}   // namespace ns_Umbra_QueryState_ctor

// @f4 0x1429042f0
namespace ns_Umbra_QueryState_findTomeByCluster {
// A self-relative offset to data stored after the table (0 = none).
struct RelOffset
{
    uint32_t value;
};

// Table header: entry count at +0x7c, offset of the sorted start table at +0xb4.
struct RangeTable
{
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70;
    uint32_t unk78;
    int count;              // +0x7c
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8;
    uint32_t unkB0;
    RelOffset startsOffset; // +0xb4
};

struct RangeList
{
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    int count;              // +0x50
};

struct UseCounter
{
    int unk00;
    int depth;
};

// Bumps the depth for the length of a scope.
struct DepthGuard
{
    UseCounter* counter;
    int saved;
    DepthGuard(UseCounter* c) : counter(c)
    {
        saved = c->depth;
        c->depth = saved + 1;
    }
    ~DepthGuard()
    {
        if (counter)
            counter->depth = saved;
    }
};

struct RangeLookup
{
    RangeTable* table;      // +0
    RangeList* list;        // +8
    uint64_t unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    UseCounter counter;     // +0xa0
    uint64_t unkA8;
    int extraResult;        // +0xb0
    uint32_t unkB4;
    uint64_t unkB8;
    RangeTable* extraTable; // +0xc0
    uint64_t unkC8;
    int extraBase;          // +0xd0
};

// Returns the index of the range that holds the given position, -1 when out of bounds.
int Umbra_QueryState_findTomeByCluster(RangeLookup* self, int pos)
{
    RangeTable* table;
    if (pos < 0 || pos >= (table = self->table)->count)
        return -1;
    if (!self->list || self->list->count == 0)
        return 0;
    if (pos >= self->extraBase && pos - self->extraBase < self->extraTable->count)
        return self->extraResult;

    RelOffset off = table->startsOffset;
    DepthGuard guard(&self->counter);
    int lo = 0;
    const int* starts = 0;
    if (off.value)
        starts = (const int*)((const char*)table + off.value);
    int hi = (self->list ? self->list->count : 0) - 1;
    while (hi - lo > 0)
    {
        int mid = (lo + 1 + hi) / 2;
        if (pos >= starts[mid])
            lo = mid;
        else
            hi = mid - 1;
    }
    return lo;
}
}   // namespace ns_Umbra_QueryState_findTomeByCluster

// @f4 0x1429043f0
namespace ns_Umbra_QueryState_findTomeByClusterPortal {
class Block {
public:
    unsigned int GetEnd() const;

    uint64_t m_b00, m_b08, m_b10, m_b18, m_b20, m_b28, m_b30, m_b38;
    uint64_t m_b40, m_b48, m_b50, m_b58, m_b60, m_b68, m_b70, m_b78;
    uint64_t m_b80, m_b88, m_b90, m_b98, m_ba0, m_ba8, m_bb0;
    uint32_t m_keyOffset;
};

struct ClusterTome {
    uint64_t m_t00, m_t08, m_t10, m_t18, m_t20, m_t28, m_t30, m_t38;
    uint64_t m_t40, m_t48;
    int m_portalCount;
};

struct QueryCounters {
    int m_queries;
    int m_active;
};

struct ActiveGuard {
    QueryCounters* m_p;
    int m_old;

    ActiveGuard(QueryCounters* p) : m_p(p), m_old(p->m_active) { p->m_active = m_old + 1; }
    ~ActiveGuard() { if (m_p) m_p->m_active = m_old; }
};

struct KeyOff {
    uint32_t v;
};

static inline KeyOff loadKey(const Block* b) {
    KeyOff k;
    k.v = b->m_keyOffset;
    return k;
}

namespace Umbra {

class QueryState {
public:
    int findTomeByClusterPortal(int a1);

private:
    Block* m_block;
    ClusterTome* m_tome;
    uint64_t m_s10, m_s18, m_s20, m_s28, m_s30, m_s38, m_s40, m_s48;
    uint64_t m_s50, m_s58, m_s60, m_s68, m_s70, m_s78, m_s80, m_s88;
    uint64_t m_s90, m_s98;
    QueryCounters m_counters;
    uint64_t m_sa8;
    int m_cachedTome;
    uint32_t m_sb4, m_sb8, m_sbc, m_sc0, m_sc4, m_sc8, m_scc, m_sd0;
    int m_cacheFirst;
    int m_cacheCount;
};

// src: PDB 1.10.155
int QueryState::findTomeByClusterPortal(int a1) {
    KeyOff key;
    if (a1 < 0)
        goto invalid;

    Block* block = m_block;
    if (a1 >= (int)block->GetEnd())
        goto invalid;

    if (!m_tome || !m_tome->m_portalCount)
        return 0;

    if (a1 >= m_cacheFirst && a1 - m_cacheFirst < m_cacheCount)
        return m_cachedTome;

    key = loadKey(block);
    int result;
    {
        int low = 0;
        ActiveGuard guard(&m_counters);
        const int* keys = 0;
        if (key.v)
            keys = (const int*)((const char*)block + key.v);
        int high = (m_tome ? m_tome->m_portalCount : 0) - 1;
        while (high - low > 0) {
            int mid = (low + 1 + high) / 2;
            if (a1 >= keys[mid])
                low = mid;
            else
                high = mid - 1;
        }
        result = low;
    }
    return result;

invalid:
    return -1;
}

} // namespace Umbra
}   // namespace ns_Umbra_QueryState_findTomeByClusterPortal

// @f4 0x1429049c0
namespace ns_Umbra_QueryState_getTagManager {
namespace Umbra {

// TagManager: hands out tags for one query; returned by value.
class TagManager {
public:
    explicit TagManager(uint32_t tag) : current(tag), first(tag) {}

private:
    uint32_t current;
    uint32_t first;
};

// QueryState: the working state of a visibility query (only the field this function reads).
class QueryState {
public:
    TagManager getTagManager() const;  // src: modding community (Buffout 4 PDB)

private:
    uint8_t state[0xA4];
    uint32_t tag;  // 0xA4
};

// A tag manager that starts at this query's tag.
TagManager QueryState::getTagManager() const
{
    return TagManager(tag);
}

}  // namespace Umbra
}   // namespace ns_Umbra_QueryState_getTagManager

// @f4 0x1429049e0
namespace ns_Umbra_QueryState_getTileArray {
// The object this accessor reads from; it hands back the pointer kept at 0x10.
struct Rec {
    uint64_t unk00;   // 0x00
    uint64_t unk08;   // 0x08
    void* unk10;      // 0x10
};

void* Umbra_QueryState_getTileArray(Rec* self)
{
    return self->unk10;
}
}   // namespace ns_Umbra_QueryState_getTileArray

// @f4 0x142904af0
namespace ns_Umbra_QueryState_importRemoteObj {
struct Object;

Object* Umbra_QueryState_importRemoteObj(Object* self, Object* other)
{
    return other;
}
}   // namespace ns_Umbra_QueryState_importRemoteObj
