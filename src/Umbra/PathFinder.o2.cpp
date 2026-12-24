// Functions of Umbra/PathFinder in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <math.h>
#include <float.h>

// @f4 0x14290e060
namespace ns_Umbra_PathFinder_getMemoryRequirement {
struct AllocBuffer {
    uint64_t limit;
    void* data;
};

extern "C" uint32_t Umbra_ImpTome_getNumClusterPortals();
extern "C" void Umbra_StatsAlloc_allocate(AllocBuffer* buffer, size_t size, bool flag);

// src: PC_PDB_2019 0x14290e060
void* Umbra_PathFinder_getMemoryRequirement()
{
    AllocBuffer buffer;
    int count = (int)Umbra_ImpTome_getNumClusterPortals() + 2;
    buffer.limit = 0x7fffffff;
    buffer.data = nullptr;
    Umbra_StatsAlloc_allocate(&buffer, 0x44, false);
    Umbra_StatsAlloc_allocate(&buffer, 0x5ed8, false);
    Umbra_StatsAlloc_allocate(&buffer, (size_t)(((count + 0x1f) >> 5) * 2) * 4 + 0x10, false);
    Umbra_StatsAlloc_allocate(&buffer, 0x690, false);
    Umbra_StatsAlloc_allocate(&buffer, (size_t)count * 2 + 0x10, false);
    return buffer.data;
}
}   // namespace ns_Umbra_PathFinder_getMemoryRequirement

// @f4 0x14290ec20
namespace ns_Umbra_PathFinder_outputPath {
namespace Umbra {
struct Vector3 {
  float x, y, z;
  float lengthSquared() const { return x * x + y * y + z * z; }
  float distance(const Vector3 &p) const {
    Vector3 delta = {x - p.x, y - p.y, z - p.z};
    return sqrtf(delta.lengthSquared());
  }
};
struct Portal {
  unsigned flags, depth, horizontal, vertical;
  Portal() : flags(0), depth(0), horizontal(0), vertical(0) {}
  static inline unsigned gateBit(unsigned flags) {
    return (static_cast<unsigned char>(flags >> 27) & 1);
  }
};
struct PortalRange {
  uint64_t packed;
  int first() const { return static_cast<int>(packed); }
  int count() const { return static_cast<int>(packed >> 32); }
};
struct Cluster {
  unsigned words[5];
  PortalRange portals() const {
    PortalRange range;
    memcpy(&range, words, sizeof(range));
    return range;
  }
};

struct ImpTome {
  unsigned version, checksum, byteSize, metadata[2];
  Vector3 minimum, maximum;
  unsigned spatialIndex[17];
  unsigned gateVertices, gateVertexCount, gateIndices;
  int numClusters;
  unsigned clusterOffset, portalOffset;
  unsigned objectTables[10];
  int numTomes, hasPortalStarts;
  unsigned portalStartsOffset;
  template <class T> const T *at(unsigned offset) const {
    return reinterpret_cast<const T *>(reinterpret_cast<const char *>(this) + offset);
  }
  int portalCount() const;
  Vector3 getClusterPortalCenter(const Portal &) const;
};
__forceinline int ImpTome::portalCount() const {
  if (hasPortalStarts)
    return at<int>(portalStartsOffset)[numTomes];
  const Cluster *array = at<Cluster>(clusterOffset);
  ptrdiff_t index = numClusters;
  Cluster last = *(array + index - 1);
  return last.portals().first() + last.portals().count();
}

struct TomeContext {
  unsigned indices[4], gateMap, externalClusters, externalPortals;
};
struct DataArray {
  const char *base;
  struct Layout {
    unsigned offset;
    int stride, count;
  } layout;
  DataArray() : base(0) {
    layout.offset = 0;
    layout.stride = sizeof(Portal);
    layout.count = 0;
  }
  const char *pointer() const {
    if (!layout.offset)
      return 0;
    return base + layout.offset;
  }
  DataArray(const DataArray &source) { *this = source; }
};
struct MappedTome {
  struct IndexPair {
    int index, slot;
    IndexPair() : index(-1) {}
  } location;
  const TomeContext *context;
  const ImpTome *tome;
  const char *externalBase;
  struct StartIndices {
    int cluster, portal;
  } start;
  struct Counts {
    int portal, tile;
  } count;
  DataArray portals() const {
    int count = tome->portalCount();
    DataArray array;
    array.base = reinterpret_cast<const char *>(tome);
    array.layout.offset = tome->portalOffset;
    array.layout.stride = sizeof(Portal);
    array.layout.count = count;
    return array;
  }
  DataArray external() const {
    if (!context)
      return DataArray();
    DataArray array;
    array.base = externalBase;
    array.layout.offset = context->externalPortals;
    array.layout.stride = sizeof(Portal);
    array.layout.count = count.portal - tome->portalCount();
    return array;
  }
  unsigned localPortal(unsigned id) const {
    if (context)
      id -= start.portal;
    return id;
  }
};
class QueryState {
public:
  char resources[32];
  float *gateCosts;
  bool useGateCosts;
  char runtime[0xb0 - 0x29];
  MappedTome defaultTome;
  int findTomeByClusterPortal(int);
};
struct QueryContext {
  QueryState *state;
};
struct PortalReader {
  const char *data;
  char cache[24];
  int stride;
  int cacheRange[2];
  int count;
  char mapping[8];
  void setArray(const DataArray &array) {
    const char *p = array.pointer();
    count = array.layout.count;
    data = p;
  }
  const Portal &get(ptrdiff_t index) const {
    return *reinterpret_cast<const Portal *>(data + index * stride);
  }
};
struct PathSearch {
  QueryContext *context;
  QueryState &queryState() const { return *context->state; }
  char state[0x78];
  PortalReader portals, external;
  char searchNodes[0x5ec8 - 0xf0];
  unsigned short *previous;
  unsigned short endNode, startNode;
};
struct PathNode {
  Vector3 pos;
  int portal;
  float distance;
  unsigned reserved[3];
};
struct Path {
  PathNode *nodes;
  int capacity, size;
  __forceinline void append(const Vector3 &p, int portal, float distance) {
    union AlignedRecord {
      PathNode node;
      __m128 lanes[2];
    };
    AlignedRecord temp = {{p, portal, distance, {0, 0, 0}}};
    if (size < capacity) {
      PathNode &dst = nodes[size];
      dst = temp.node;
    }
    ++size;
  }
};
extern void Umbra_QueryState_mapTome(QueryState *, MappedTome &, int);
extern float Umbra_QueryContext_getGateCost(QueryContext *, const Portal &);
}
using namespace Umbra;

void Umbra_PathFinder_outputPath(PathSearch *search, Path &path, float scale, const Vector3 &start,
                   const Vector3 &end) {
  float distance = 0;
  Vector3 position = start;
  int node = search->endNode;
  path.append(start, -1, 0);
  MappedTome mapped = search->queryState().defaultTome;
  for (node = search->previous[node]; node != search->startNode; node = search->previous[node]) {
    int tome = search->queryState().findTomeByClusterPortal(node);
    if (tome != mapped.location.index) {
      Umbra_QueryState_mapTome(&search->queryState(), mapped, tome);
      search->portals.setArray(mapped.portals());
      search->external.setArray(mapped.external());
    }
    int local = mapped.localPortal(node);
    int internalCount = mapped.tome->portalCount();
    Portal portal;
    if (local >= internalCount)
      portal = search->external.get(ptrdiff_t(local) - mapped.tome->portalCount());
    else
      portal = search->portals.get(local);
    unsigned gateFlags = portal.flags;
    Vector3 center = mapped.tome->getClusterPortalCenter(portal);
    distance += center.distance(position) * scale;
    if (Portal::gateBit(gateFlags) && search->queryState().gateCosts &&
        search->queryState().useGateCosts)
      distance += Umbra_QueryContext_getGateCost(search->context, portal);
    const Vector3 pathPosition = center;
    path.append(pathPosition, node, distance);
    position = pathPosition;
  }
  path.append(end, -1, distance + end.distance(position) * scale);
}
}   // namespace ns_Umbra_PathFinder_outputPath

// @f4 0x14290f4e0
namespace ns_Umbra_PathFinder_reversePath {
struct FreeListOwner {
    uint8_t unk0000[0x5EC8];
    uint16_t* links;
    uint8_t unk5ED0[2];
    uint16_t head;
};

void Umbra_PathFinder_reversePath(FreeListOwner* owner)
{
    uint16_t current = owner->head;
    uint16_t next = owner->links[current];

    if (next != 0xFFFF) {
        do {
            uint16_t link = owner->links[next];
            owner->links[next] = current;
            current = next;
            next = link;
        } while (next != 0xFFFF);
    }

    owner->links[owner->head] = 0xFFFF;
}
}   // namespace ns_Umbra_PathFinder_reversePath
