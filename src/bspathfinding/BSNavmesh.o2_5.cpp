// Functions of bspathfinding/BSNavmesh in the original source (src: PDB 1.10.155).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray_inst.h"

// @f4 0x1424b8bc0
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_BSNavmesh_Validate {
#define NIPOINT3OPS_SPECIAL_MEMBERS

struct BSNavmeshVertex { NiPoint3 location; };
struct BSNavmeshTriangle {
    unsigned short vertex[3], edge[3];
    float height;
    unsigned int flags;
    signed char traversal;
    bool deleted() const { return ((flags >> 5) & 1) != 0; }
};

template <class T>
static inline T& element(const BSTArray<T, BSTArrayHeapAllocator>& array, unsigned int index)
{
    return static_cast<T*>(array.data)[index];
}

class BSNavmesh;
struct ValidatePortalSwap {
    BSNavmesh* mesh;
    bool* valid;
    ValidatePortalSwap(BSNavmesh* m, bool& v) : mesh(m), valid(&v) {}
};
struct PortalSwapTable { void* allocator; char entries[40]; };
extern void BSTScatterTableBase_ForEachImpl_lambda_9da6fb2e(void* entries, const ValidatePortalSwap& visitor);
extern const unsigned int NAVMESH_COVER_EDGE_HAS_COVER_MASK_BSNavmesh[3];

class BSNavmesh {
public:
    char refCounted[16];
    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
    char navigationData[344];
    PortalSwapTable PortalSwapsA;
    unsigned short GetCoverIndexForEdge(unsigned short, int) const;
    bool Validate();
};

// src: PC_PDB_2019 0x1424b8bc0
bool BSNavmesh::Validate()
{
    bool bnavmeshIsValid = true;
    unsigned short i = 0;
    const int count = static_cast<unsigned short>(Triangles.size);
    for (; i < count; ++i) {
        const BSNavmeshTriangle* tri = &element(Triangles, i);
        if (!tri || tri->deleted())
            continue;
        const unsigned short a = tri->vertex[0], b = tri->vertex[1], c = tri->vertex[2];
        if (a == b || a == c || b == c)
            bnavmeshIsValid = false;
        const NiPoint3 ab = element(Vertices, b).location - element(Vertices, a).location;
        const NiPoint3 ca = element(Vertices, a).location - element(Vertices, c).location;
        float area = ab.Cross(-ca).z;
        if (!(area > 0.001f))
            bnavmeshIsValid = false;

        for (unsigned short j = i + 1; j < count; ++j) {
            const BSNavmeshTriangle* other = &element(Triangles, j);
            if (!other || other->deleted())
                continue;
            const unsigned short x = other->vertex[0], y = other->vertex[1], z = other->vertex[2];
            if ((x == a && ((y == b && z == c) || (y == c && z == b))) ||
                (x == b && ((y == c && z == a) || (y == a && z == c))) ||
                (x == c && ((y == a && z == b) || (y == b && z == a))))
                bnavmeshIsValid = false;
        }

        for (int edge = 0; edge < 3; ++edge) {
            if ((tri->flags & NAVMESH_COVER_EDGE_HAS_COVER_MASK_BSNavmesh[edge]) > 0 && GetCoverIndexForEdge(i, edge) == 0xffff)
                bnavmeshIsValid = false;
            if (tri->flags & (1 << edge))
                continue;
            if (tri->edge[edge] != 0xffff && tri->edge[edge] >= Triangles.size)
                bnavmeshIsValid = false;
            unsigned short first = tri->vertex[edge], last = tri->vertex[static_cast<unsigned>((edge + 1) % 3)];
            unsigned short neighbor = tri->edge[edge];
            for (unsigned short j = i + 1; j < count; ++j) {
                const BSNavmeshTriangle* other = &element(Triangles, j);
                if (!other || other->deleted())
                    continue;
                for (int k = 0; k < 3; ++k) {
                    unsigned short x = other->vertex[k], y = other->vertex[static_cast<unsigned>((k + 1) % 3)];
                    if (((x == first && y == last) || (y == first && x == last)) && j != neighbor)
                        bnavmeshIsValid = false;
                }
            }

            neighbor = tri->edge[edge];
            if (neighbor == 0xffff)
                continue;
            if (neighbor >= Triangles.size || neighbor == i) {
                bnavmeshIsValid = false;
                break;
            }
            const BSNavmeshTriangle& other = element(Triangles, neighbor);
            if (other.deleted()) {
                bnavmeshIsValid = false;
                break;
            }
            bool reciprocal = false;
            for (int k = 0; k < 3; ++k)
                if (!(other.flags & (1 << k)) && i == other.edge[k])
                    reciprocal = true;
            if (!reciprocal) {
                bnavmeshIsValid = false;
                break;
            }
        }
    }
    BSTScatterTableBase_ForEachImpl_lambda_9da6fb2e(PortalSwapsA.entries, ValidatePortalSwap(this, bnavmeshIsValid));
    return bnavmeshIsValid;
}
}   // namespace ns_BSNavmesh_Validate
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
