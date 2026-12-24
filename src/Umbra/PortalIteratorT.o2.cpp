// Functions of Umbra/PortalIteratorT in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <stdint.h>
#include <string.h>
#include <intrin.h>

// @f4 0x142907e00
namespace ns_Umbra_PortalIteratorT_1_init_Umbra_MappedTile_Umbra_CellNode_Umbra_ExtCellNode {
namespace Umbra
{
// Type and member names are guesses, inferred from tile mapping and the portal ranges.
struct Vector3
{
    float x, y, z;
};

struct ImpTile
{
    Vector3 boundsMin, boundsMax;
    uint32_t treeNodeInfo;
    uint32_t treeDataOffset;
    uint32_t cellMapOffset;
    uint32_t uiUnknown24; // meaning unknown
    uint32_t uiUnknown28; // meaning unknown
    uint32_t uiUnknown2C; // meaning unknown
    uint32_t uiUnknown30; // meaning unknown
    uint16_t cellCount;
    uint32_t cellOffset;
    uint32_t portalOffset;
};

struct ExternalTile
{
    int tomeIndex;
    uint32_t uiUnknown04; // meaning unknown
    uint32_t cellOffset;
    uint32_t portalOffset;
};

struct MappedTile
{
    int tomeIndex;
    const void* mapping;
    const void* tome;
    const void* collection;
    uint32_t uiUnknown20; // meaning unknown
    uint32_t uiUnknown24; // meaning unknown
    uint32_t uiUnknown28; // meaning unknown
    const ImpTile* tile;
    const ExternalTile* external;
};

struct PortalRange
{
    uint32_t first, count;
};

struct DataArray
{
    const void* base;
    uint32_t offset, elementSize, count;

    DataArray(const void* base, uint32_t offset, uint32_t elementSize, uint32_t count)
        : base(base), offset(offset), elementSize(elementSize), count(count) {}
};

struct PortalIterator
{
    uint64_t uiUnknown00; // meaning unknown
    const char* portals;
    uint32_t count;
    DataArray external;
    bool bUnknown30; // meaning unknown
};

uint32_t Umbra_PortalIteratorT_1_init_Umbra_MappedTile_Umbra_CellNode_Umbra_ExtCellNode(PortalIterator& it, const MappedTile& mapped,
                       const PortalRange& local, const PortalRange* outside)
{
    it.external.count = 0;
    it.bUnknown30 = false;
    if (outside && mapped.external && mapped.external->cellOffset) {
        it.external = DataArray(mapped.collection, mapped.external->portalOffset + outside->first * 16,
                                16, outside->count);
    }

    const ImpTile* tile = mapped.tile;
    uint32_t offset = tile->portalOffset + local.first * 16;
    uint32_t count = local.count;
    it.portals = offset == 0 ? 0 : reinterpret_cast<const char*>(tile) + offset;
    it.count = it.portals ? count : 0;
    _mm_prefetch(it.portals, _MM_HINT_T0);
    return it.count + it.external.count;
}
}
}   // namespace ns_Umbra_PortalIteratorT_1_init_Umbra_MappedTile_Umbra_CellNode_Umbra_ExtCellNode
