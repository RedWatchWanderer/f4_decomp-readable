// Functions of Umbra/QueryContext in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <emmintrin.h>
#include <algorithm>
#include <math.h>
#include <stdint.h>
#include <intrin.h>

// @f4 0x1428aa670
namespace ns_Umbra_QueryContext_bitVectorFromIndexList {
// Builds a bit set (with a leading word count) for the given number of bits and sets the bit of every index
// found in the source list.

class BitSetHolder
{
public:
    uint32_t* Umbra_QueryContext_bitVectorFromIndexList(int32_t bitCount, void* indices);

    char     unknown_00[8];
    char     allocator[1];          // 0x08
};

int32_t* Umbra_StackAlloc_allocate(void* allocator, size_t size, uint32_t flags);
int32_t Umbra_IndexList_getSize(void* list);
int32_t* Umbra_IndexList_getPtr(void* list);

uint32_t* BitSetHolder::Umbra_QueryContext_bitVectorFromIndexList(int32_t bitCount, void* indices)
{
    int32_t words = (bitCount + 31) >> 5;
    size_t count = words;
    int32_t* block = Umbra_StackAlloc_allocate(allocator, count * 4 + 16, 0);
    *block = words;
    uint32_t* bits = (uint32_t*)((uint8_t*)block + 16);
    if (!bits)
        return 0;
    memset(bits, 0, count * 4);
    int32_t i = 0;
    if (Umbra_IndexList_getSize(indices) > 0)
    {
        size_t off = 0;
        do
        {
            int64_t index = *(int32_t*)((uint8_t*)Umbra_IndexList_getPtr(indices) + off);
            ++i;
            off += 4;
            bits[index >> 5] |= 1u << ((int32_t)index & 31);
        } while (i < Umbra_IndexList_getSize(indices));
    }
    return bits;
}
}   // namespace ns_Umbra_QueryContext_bitVectorFromIndexList

// @f4 0x1428aed80
namespace ns_Umbra_QueryContext_getState {
struct UnkObject {
    void* unk00;
};

void* Umbra_QueryContext_getState(UnkObject* self) {
    return self->unk00;
}
}   // namespace ns_Umbra_QueryContext_getState

// @f4 0x1428aed90
namespace ns_Umbra_QueryContext_getTagManager {
struct UnkObject {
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
    uint8_t unk50;
};

void* Umbra_QueryContext_getTagManager(UnkObject* self) {
    return &self->unk50;
}
}   // namespace ns_Umbra_QueryContext_getTagManager

// @f4 0x1428aee00
namespace ns_Umbra_QueryContext_getTome {
// Object whose first pointer-sized field is handed back.
struct Unk_Inner {
    void* unk00;
};

// Holder whose first field points at the inner object.
struct Unk_Holder {
    Unk_Inner* unk00;
};

// Returns the first pointer-sized field of the held object.
void* Umbra_QueryContext_getTome(Unk_Holder* holder) {
    return holder->unk00->unk00;
}
}   // namespace ns_Umbra_QueryContext_getTome

// @f4 0x142903100
namespace ns_Umbra_QueryContext_addQueryDebugLine {
struct Umbra_QueryContext_addQueryDebugLine_VirtualTable
{
    void* unk00;
    void* unk08;
};

struct Umbra_QueryContext_addQueryDebugLine_Object
{
    void* unk00;
};


extern "C" void Umbra_QueryContext_addQueryDebugLine(void* rcx)
{
    void* obj = *(void**)rcx;
    void* target = *(void**)((uint8_t*)obj + 0x40);

    if (target != nullptr)
    {
        Umbra_QueryContext_addQueryDebugLine_VirtualTable* vtable = (Umbra_QueryContext_addQueryDebugLine_VirtualTable*)*(void**)target;
        void* method_ptr = vtable->unk08;
        ((void (*)(void*))method_ptr)(target);
    }
}
}   // namespace ns_Umbra_QueryContext_addQueryDebugLine

// @f4 0x142903120
namespace ns_Umbra_QueryContext_addQueryDebugPoint {
class Listener {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Notify();  // slot 2
};
struct Owner {
    char pad00[0x40];
    Listener* listener;  // 40
};

// Calls slot 2 of the owner's listener (+0x40), if any.
void Umbra_QueryContext_addQueryDebugPoint(Owner** holder)
{
    Listener* listener = (*holder)->listener;
    if (listener) {
        listener->Notify();
    }
}
}   // namespace ns_Umbra_QueryContext_addQueryDebugPoint

// @f4 0x142903140
namespace ns_Umbra_QueryContext_addQueryDebugQuad {
class Umbra_QueryContext_addQueryDebugQuad_Target
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();    virtual void Handle(void* a, void* b, void* c, void* d); // 0x20
};

struct Umbra_QueryContext_addQueryDebugQuad_Data
{
    uint8_t                unk00[0x40];
    Umbra_QueryContext_addQueryDebugQuad_Target* target; // 0x40
};

// Reasoned: forwards to the target of the referenced data, if any.
struct Umbra_QueryContext_addQueryDebugQuad_Ref
{
    Umbra_QueryContext_addQueryDebugQuad_Data* data;
    void Umbra_QueryContext_addQueryDebugQuad(void* a, void* b, void* c, void* d);
};

void Umbra_QueryContext_addQueryDebugQuad_Ref::Umbra_QueryContext_addQueryDebugQuad(void* a, void* b, void* c, void* d)
{
    if (Umbra_QueryContext_addQueryDebugQuad_Target* t = data->target)
        t->Handle(a, b, c, d);
}
}   // namespace ns_Umbra_QueryContext_addQueryDebugQuad

// @f4 0x142903160
namespace ns_Umbra_QueryContext_addQueryDebugSphere {
struct SpherePoint {
  float x, y, z;
  SpherePoint(float x, float y, float z) : x(x), y(y), z(z) {}
  SpherePoint operator*(float scale) const {
    return SpherePoint(x * scale, y * scale, z * scale);
  }
  SpherePoint operator+(const SpherePoint &p) const {
    return SpherePoint(x + p.x, y + p.y, z + p.z);
  }
};
struct DebugColor;
struct LineRenderer {
  virtual ~LineRenderer();
  virtual void DrawLine(const SpherePoint &, const SpherePoint &,
                        const DebugColor &) = 0;
};
struct DebugScene {
  void *services[8];
  LineRenderer *renderer;
};
struct SphereDisplay {
  DebugScene *scene;
  void Edge(const SpherePoint &a, const SpherePoint &b,
            const DebugColor &color) {
    if (scene->renderer)
      scene->renderer->DrawLine(a, b, color);
  }
};

// src: sixteen latitude bands and thirty-two longitude segments
void Umbra_QueryContext_addQueryDebugSphere(SphereDisplay *display, const SpherePoint &center,
                   float radius, const DebugColor &color) {
  const float step = 3.14159265358979323846f / 16.0f;
  for (int i = 0; i < 32; ++i) {
    float lon = i * step;
    float nextLon = (i + 1) * step;

    for (int j = 0; j < 16; ++j) {
      float lat = j * step;
      float nextLat = (j + 1) * step;
      SpherePoint a =
          SpherePoint(cosf(lon) * sinf(lat), sinf(lon) * sinf(lat), cosf(lat)) *
              radius +
          center;
      SpherePoint b = SpherePoint(cosf(nextLon) * sinf(lat),
                                  sinf(nextLon) * sinf(lat), cosf(lat)) *
                          radius +
                      center;
      SpherePoint c =
          SpherePoint(cosf(nextLon) * sinf(nextLat),
                      sinf(nextLon) * sinf(nextLat), cosf(nextLat)) *
              radius +
          center;
      SpherePoint d = SpherePoint(cosf(lon) * sinf(nextLat),
                                  sinf(lon) * sinf(nextLat), cosf(nextLat)) *
                          radius +
                      center;
      display->Edge(a, b, color);
      display->Edge(b, c, color);
      display->Edge(c, d, color);
      display->Edge(d, a, color);
    }
  }
}
}   // namespace ns_Umbra_QueryContext_addQueryDebugSphere

// @f4 0x142903470
namespace ns_Umbra_QueryContext_allocWorkMem {
uint64_t memset_2(uint64_t, uint32_t, uint64_t, uint64_t);

uint64_t Umbra_QueryContext_allocWorkMem(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    uint64_t result;
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    const uint64_t value211 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    if (!(((arg2 + 0xf & 0xfffffffffffffff0ULL) + value61) <= value211)) {
        result = static_cast<uint64_t>(0);
    } else {
        *reinterpret_cast<uint64_t*>(arg1 + 0x20) = ((arg2 + 0xf & 0xfffffffffffffff0ULL) + value61);
        if (!(value61 == 0)) {
            if (!(static_cast<uint8_t>(arg3) == 0)) {
                memset_2(value61, 0, arg2, ((arg2 + 0xf & 0xfffffffffffffff0ULL) + value61));
            }
        }
        result = value61;
    }
    return result;
}
}   // namespace ns_Umbra_QueryContext_allocWorkMem

// @f4 0x142903990
namespace ns_Umbra_QueryContext_findCell {
namespace Umbra
{
class QueryContext;
class ImpTome;
class TagManager;
struct Vector3;
struct Cell;

// src: reasoned names for counts in the serialized tile.
struct TileCounts
{
    uint32_t cells : 16;
    uint32_t flags : 16;
};

// src: reasoned names from the tile lookup and the packed cell count.
struct ImpTile
{
    float boundsMinX;
    float boundsMinY;
    float boundsMinZ;
    float boundsMaxX;
    float boundsMaxY;
    float boundsMaxZ;
    uint32_t treeOffset;
    uint32_t treeSize;
    uint32_t splitOffset;
    uint32_t cellMapOffset;
    uint32_t cellOffset;
    uint32_t portalOffset;
    uint32_t clusterOffset;
    TileCounts counts;

    TileCounts getCounts() const { return counts; }
    int getCellIndex(int nodeIndex, const Vector3& position) const;
};

// src: reasoned name for the tile mapping record filled by the query.
struct TileMapping
{
    const ImpTome* tome;
    const void* tree;
    const void* splits;
    const Cell* cells;
    const void* portals;
    const TagManager* tags;
    const ImpTile* tile;
    const void* clusters;
    const void* objects;
    const void* cellMap;
};

// src: reasoned names for the two indices returned by the lookup.
struct CellLocation
{
    CellLocation(int tileIndex = -1, int cellIndex = -1) : tileIndex(tileIndex), cellIndex(cellIndex)
    {
    }

    int tileIndex;
    int cellIndex;
};

// src: QueryContext is named by its tile mapping member.
class QueryContext
{
public:
    CellLocation findCell(const Vector3& position);

private:
    int findSlot(const Vector3& position);
    void Umbra_QueryContext_mapTile_Umbra_MappedTile_int(TileMapping& mapping, int tileIndex);
    int Umbra_QueryContext_findNodeInTile(const ImpTile& tile, const Vector3& position);
};

// src: reasoned as a lookup of the tile and cell containing a position.
CellLocation QueryContext::findCell(const Vector3& position)
{
    int tileIndex = findSlot(position);
    if (tileIndex == -1) {
        return CellLocation();
    }

    TileMapping mapping;
    mapping.tile = nullptr;
    Umbra_QueryContext_mapTile_Umbra_MappedTile_int(mapping, tileIndex);
    if (!mapping.tile) {
        return CellLocation();
    }

    const ImpTile& tile = *mapping.tile;
    int nodeIndex = Umbra_QueryContext_findNodeInTile(tile, position);
    if (nodeIndex == -1) {
        return CellLocation();
    }

    int cellIndex = tile.getCellIndex(nodeIndex, position);
    TileCounts counts = tile.getCounts();
    if (cellIndex >= static_cast<int>(counts.cells)) {
        cellIndex = -1;
    }
    return CellLocation(tileIndex, cellIndex);
}
}
}   // namespace ns_Umbra_QueryContext_findCell

// @f4 0x142903a50
namespace ns_Umbra_QueryContext_findCluster {
struct Object;
struct Cell;
struct SearchResult;

struct Cell
{
    int m0; // +0x0
    int m4; // +0x4
};

struct SearchResult
{
    uint8_t data[0x30]; // +0x0
    void* node; // +0x30
    uint8_t tail[0x18]; // +0x38
};

void __declspec(noalias) Umbra_QueryContext_findCell(void*, Cell*, void*);
void __declspec(noalias) Umbra_QueryContext_mapTile_Umbra_MappedTile_int(void*, SearchResult*, int);
extern "C" int __declspec(noalias) Umbra_ImpTile_getClusterIndex(void*, int);

__declspec(noalias) int Umbra_QueryContext_findCluster(Object* apArg1, void* apArg2)
{
    Cell cell;
    Umbra_QueryContext_findCell(apArg1, &cell, apArg2);
    if (cell.m0 != -1 && cell.m4 != -1)
    {
        SearchResult result;
        result.node = 0;
        Umbra_QueryContext_mapTile_Umbra_MappedTile_int(apArg1, &result, cell.m0);
        if (result.node != 0)
        {
            return Umbra_ImpTile_getClusterIndex(result.node, cell.m4);
        }
    }
    return -1;
}
}   // namespace ns_Umbra_QueryContext_findCluster

// @f4 0x142903fa0
namespace ns_Umbra_QueryContext_findNodeInTile {
// Umbra runtime: finds the kd-tree leaf of one tile that holds a point.
// Class and field names follow the Umbra code around it; the ones nothing names are reasoned guesses.

namespace Umbra
{

class Vector3
{
public:
    Vector3() : x(0.0f), y(0.0f), z(0.0f) {}
    Vector3(const Vector3& v) : x(v.x), y(v.y), z(v.z) {}

    float x;
    float y;
    float z;
};

class AABB
{
public:
    AABB(const Vector3& mn, const Vector3& mx) {
        m_min = mn; m_max = mx;
    }

    Vector3 m_min;
    Vector3 m_max;
};

class StackAlloc
{
public:
    void* allocate(size_t size, const char* info)
    {
        uint8_t* p = m_current;
        uint8_t* next = p + ((size + 15) & ~(size_t)15);
        if (next > m_end)
            return NULL;
        m_current = next;
        return p;
    }
    void deallocate(void* ptr)
    {
        if (ptr)
            m_current = (uint8_t*)ptr;
    }

    StackAlloc* m_parent;
    uint8_t* m_start;
    uint8_t* m_end;
    uint8_t* m_current;
};

class QueryState;

struct QueryContext
{
    QueryState* m_state;
    StackAlloc m_allocator;
};

// An array stored as an offset from a base pointer.
class DataArray
{
public:
    DataArray(const void* base, uint32_t offset, int elemSize, int count)
        : m_base(base), m_offset(offset), m_elemSize(elemSize), m_count(count) {}

    const void* getPtr() const { return m_offset == 0 ? NULL : (const uint8_t*)m_base + m_offset; }

    const void* m_base;
    uint32_t m_offset;
    int m_elemSize;
    int m_count;
};

class KDTree
{
public:
    KDTree(int numNodes, const uint32_t* treeData, const DataArray& splitValues)
        : m_numNodes(numNodes),
          m_nodeTypes(treeData),
          m_lut(m_nodeTypes + (uint32_t)getNodeTypeWords(numNodes)),
          m_splitValues(splitValues)
    {
    }

    static int getNodeTypeWords(int numNodes) { return (numNodes * 2 + 31) >> 5; }
    static int getLUTSize(int numNodes);

    int m_numNodes;
    const uint32_t* m_nodeTypes;   // two bits per node
    const uint32_t* m_lut;
    DataArray m_splitValues;
};

class ImpTile
{
public:
    int getNumTreeNodes() const { return m_treeNodes >> 5; }
    DataArray getTreeData() const
    {
        int numNodes = getNumTreeNodes();
        return DataArray(this, m_treeDataOffset, 4, KDTree::getNodeTypeWords(numNodes) + (KDTree::getLUTSize(numNodes) >> 2));
    }
    DataArray getSplitValues() const { return DataArray(this, m_splitValueOffset, 4, m_numSplitValues); }

    Vector3 m_treeMin;
    Vector3 m_treeMax;
    uint32_t m_treeNodes;          // node count in the high 27 bits
    uint32_t m_treeDataOffset;
    uint32_t uiUnknown20;          // meaning unknown
    int m_numSplitValues;
    uint32_t m_splitValueOffset;
};

// The node the search ends in: its bounds and index.
struct TraverseNode
{
    TraverseNode() : m_nodeIndex(-1) {}

    Vector3 m_mn;
    int m_nodeIndex;
    Vector3 m_mx;
    uint32_t uiUnknown1C;          // meaning unknown
};

class TreeTraversal;

}

using namespace Umbra;

TreeTraversal* Umbra_NodeLocator_ctor(void* memory);
bool Umbra_NodeLocator_findNode(TreeTraversal* traversal, const KDTree& tree, const AABB& bounds, const Vector3& point, TraverseNode& node);
int Umbra_KDTree_rank(const KDTree& tree, int nodeIndex);

// src: reasoned name (looks up the leaf of a tile's kd-tree that contains a point; leaf index = node index minus inner nodes before it)
int Umbra_QueryContext_findNodeInTile(QueryContext& context, const ImpTile* tile, const Vector3& point)
{
    if (!tile->getNumTreeNodes())
        return -1;

    KDTree tree(tile->getNumTreeNodes(), (const uint32_t*)tile->getTreeData().getPtr(), tile->getSplitValues());
    TraverseNode node;
    int leaf = -1;

    void* memory = context.m_allocator.allocate(0x690, NULL);
    TreeTraversal* traversal = memory ? Umbra_NodeLocator_ctor(memory) : NULL;
    if (traversal)
    {
        if (Umbra_NodeLocator_findNode(traversal, tree, AABB(tile->m_treeMin, tile->m_treeMax), point, node))
        {
            int nodeIndex = node.m_nodeIndex;
            leaf = nodeIndex - Umbra_KDTree_rank(tree, nodeIndex);
        }
        context.m_allocator.deallocate(traversal);
    }
    return leaf;
}
}   // namespace ns_Umbra_QueryContext_findNodeInTile

// @f4 0x1429058f0
namespace ns_Umbra_QueryContext_unmapTile_Umbra_ImpTile {
// Does nothing (an empty override or callback).
void Umbra_QueryContext_unmapTile_Umbra_ImpTile()
{
}
}   // namespace ns_Umbra_QueryContext_unmapTile_Umbra_ImpTile

// @f4 0x142905900
namespace ns_Umbra_QueryContext_unmapTile_Umbra_MappedTile {
// Does nothing (an empty override or callback).
void Umbra_QueryContext_unmapTile_Umbra_MappedTile()
{
}
}   // namespace ns_Umbra_QueryContext_unmapTile_Umbra_MappedTile
