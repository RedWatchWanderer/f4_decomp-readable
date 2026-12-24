// Functions of Havok/geometry/internal/datastructures/simdtree/hkcdSimdTreeOutOfLine in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x14184be40
namespace ns_hkcdSimdTree_aabbOverlaps_OutOfLine {
struct CallbackTarget
{
    virtual void unk00() = 0;
    virtual void unk08(void* buffer, int32_t count) = 0;
};

struct WorkBuffer
{
    uint8_t data[0x100];
    int32_t count;
    CallbackTarget* target;
};

void hkcdSimdTree_aabbOverlaps_hkcdSimdTreeUtils_LeafCollectorQuery_hkAabb_hkcdSimdTreeUtils_LeafCollectorQuery_u_int(void* arg0, void* arg1, WorkBuffer* buffer);

void hkcdSimdTree_aabbOverlaps_OutOfLine(void* arg0, void* arg1, CallbackTarget* target)
{
    WorkBuffer buffer;
    buffer.target = target;
    buffer.count = 0;
    hkcdSimdTree_aabbOverlaps_hkcdSimdTreeUtils_LeafCollectorQuery_hkAabb_hkcdSimdTreeUtils_LeafCollectorQuery_u_int(arg0, arg1, &buffer);
    int32_t count = buffer.count;
    if (count > 0)
        buffer.target->unk08(&buffer, count);
}
}   // namespace ns_hkcdSimdTree_aabbOverlaps_OutOfLine

// @f4 0x14184be90
namespace ns_hkcdSimdTree_aabbOverlapsNearMiss_OutOfLine {
struct Handler {
    virtual void unk00() = 0;
    virtual void unk08(void* data, int32_t count) = 0;
};

struct Context {
    uint8_t buffer[0x100];
    int32_t count;
    Handler* handler;
};

extern "C" void hkcdSimdTree_aabbOverlapsNearMiss_hkcdSimdTreeUtils_LeafCollectorQuery(void* first, void* second, void* buffer, void* fourth, uint32_t value);

void hkcdSimdTree_aabbOverlapsNearMiss_OutOfLine(void* first, void* second, Handler* handler, void* fourth, uint32_t value)
{
    Context context;
    context.handler = handler;
    context.count = 0;
    hkcdSimdTree_aabbOverlapsNearMiss_hkcdSimdTreeUtils_LeafCollectorQuery(first, second, context.buffer, fourth, value);
    int32_t count = context.count;
    if (count > 0)
        context.handler->unk08(context.buffer, count);
}
}   // namespace ns_hkcdSimdTree_aabbOverlapsNearMiss_OutOfLine

// @f4 0x14184bef0
namespace ns_hkcdSimdTree_treeOverlaps {
struct Object;

struct Object
{
    uint8_t pad0[0x14];
    int m14; // +0x14
};

extern Object* hkSingleton_hkHardwareInfo_s_instance;
void hkcdSimdTreeUtils_treeOverlaps(void*, void*, void*, void*, int);
void hkcdSimdTreeUtils_treeOverlaps_hkcdSimdTreeUtils_CompactAndCount_SSE42(void*, void*, void*, void*, int);

void hkcdSimdTree_treeOverlaps(void* apArg1, void* apArg2, void* apArg3, void* apArg4, int apArg5)
{
    if ((hkSingleton_hkHardwareInfo_s_instance->m14 & 0x820040) == 0x820040)
    {
        hkcdSimdTreeUtils_treeOverlaps_hkcdSimdTreeUtils_CompactAndCount_SSE42(apArg1, apArg2, apArg3, apArg4, apArg5);
        return;
    }
    hkcdSimdTreeUtils_treeOverlaps(apArg1, apArg2, apArg3, apArg4, apArg5);
}
}   // namespace ns_hkcdSimdTree_treeOverlaps

// @f4 0x14184bf30
namespace ns_hkcdSimdTree_aabbOverlaps_hkcdSimdTreeUtils_LeafCollectorQuery_hkcdSimdTreeOutOfLine {
void hkcdSimdTreeUtils_aabbOverlaps_Trampoline_hkcdSimdTreeOutOfLine();

void hkcdSimdTree_aabbOverlaps_hkcdSimdTreeUtils_LeafCollectorQuery_hkcdSimdTreeOutOfLine(void)
{
    hkcdSimdTreeUtils_aabbOverlaps_Trampoline_hkcdSimdTreeOutOfLine();
    return;
}
}   // namespace ns_hkcdSimdTree_aabbOverlaps_hkcdSimdTreeUtils_LeafCollectorQuery_hkcdSimdTreeOutOfLine

// @f4 0x14184bf40
namespace ns_hkcdSimdTree_aabbOverlaps_hkcdSimdTreeUtils_LeafCollectorQuery_hkAabb_hkcdSimdTreeUtils_LeafCollectorQuery_u_int {
struct hkVector4f
{
    __m128 v;
};

struct hkAabb
{
    hkVector4f m_min;
    hkVector4f m_max;
};

namespace hkcdSimdTreeUtils
{
struct LeafCollectorQuery
{
    unsigned int m_leaves[256];
    int m_numLeaves;
    unsigned int pad108;
    void* m_collector;
};
}

struct hkcdSimdTree
{
    unsigned char pad00[8];
    unsigned char m_nodes[16];

    struct TransposedAabb
    {
        __m128 m_x0;
        __m128 m_x1;
        __m128 m_y0;
        __m128 m_y1;
        __m128 m_z0;
        __m128 m_z1;
    };

    void aabbOverlaps(const hkAabb& aabb, hkcdSimdTreeUtils::LeafCollectorQuery& query, unsigned int root) const;
};

void hkcdSimdTree_aabbOverlaps_hkcdSimdTreeUtils_LeafCollectorQuery_hkcdSimdTreeOutOfLine(const hkcdSimdTree* tree, const hkcdSimdTree::TransposedAabb& aabbT, hkcdSimdTreeUtils::LeafCollectorQuery& query, unsigned int root);

// src: PC_PDB_2019 0x14184bf40
void hkcdSimdTree::aabbOverlaps(const hkAabb& aabb, hkcdSimdTreeUtils::LeafCollectorQuery& query, unsigned int root) const
{
    TransposedAabb aabbT;
    __m128 min = aabb.m_min.v;
    __m128 max = aabb.m_max.v;

    aabbT.m_x0 = _mm_shuffle_ps(min, min, 0x00);
    aabbT.m_y0 = _mm_shuffle_ps(min, min, 0x55);
    aabbT.m_z0 = _mm_shuffle_ps(min, min, 0xaa);

    aabbT.m_x1 = _mm_shuffle_ps(max, max, 0x00);
    aabbT.m_y1 = _mm_shuffle_ps(max, max, 0x55);
    aabbT.m_z1 = _mm_shuffle_ps(max, max, 0xaa);

    hkcdSimdTree_aabbOverlaps_hkcdSimdTreeUtils_LeafCollectorQuery_hkcdSimdTreeOutOfLine(this, aabbT, query, root);
}
}   // namespace ns_hkcdSimdTree_aabbOverlaps_hkcdSimdTreeUtils_LeafCollectorQuery_hkAabb_hkcdSimdTreeUtils_LeafCollectorQuery_u_int
