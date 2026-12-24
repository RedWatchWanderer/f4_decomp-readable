// Functions of bspathfinding/BSDynamicNavmesh in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray_inst.h"
#include <math.h>
#include <float.h>

// @f4 0x1424e08e0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_AreEdgesConnectable {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

struct BSNavmeshVertex { NiPoint3 location; };

struct BSNavmeshTriangle {
    unsigned short vertices[3];
    unsigned short triangles[3];
    float height;
    unsigned triangleFlags;
    signed char traversalFlags;
};

class BSNavmesh {
public:
    char meshHeader[0x10];
    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> vertices;
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> triangles;
};

struct BSFastNavmeshTriHandle {
    BSNavmesh* navmesh;
    unsigned short triangle;
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int edge;
    void GetVertices(const BSNavmesh* mesh, NiPoint3& first, NiPoint3& second) const {
        const BSNavmeshTriangle& tri =
            static_cast<const BSNavmeshTriangle*>(mesh->triangles.QBuffer())[triangle];
        unsigned i = static_cast<unsigned>(edge), j = (edge + 1) % 3;
        unsigned a = tri.vertices[i], b = tri.vertices[j];
        const BSNavmeshVertex* verts =
            static_cast<const BSNavmeshVertex*>(mesh->vertices.QBuffer());
        first = verts[a].location;
        second = verts[b].location;
    }
};

class bhkWorld;
class TESObjectCELL { public: bhkWorld* GetbhkWorld() const; };

class TES { public: TESObjectCELL* GetCurrentCell(); };
extern TES* tes_2;
class BSNavmeshMath {
public:
    static void ClosestPointBetweenSegments(
        const NiPoint3&, const NiPoint3&, const NiPoint3&, const NiPoint3&,
        float&, NiPoint3&, float&, NiPoint3&);
};
extern bool DoPhysicsTrace_bhkWorld_NiPoint3_NiPoint3_NiPoint3_NiPoint3(bhkWorld*, const NiPoint3&, const NiPoint3&, const NiPoint3&, const NiPoint3&);

extern const float real_42800000;
static inline float Length(const NiPoint3& delta) { return sqrtf(delta.Dot(delta)); }
static inline float MinHeight(float a, float b) { return a < b ? a : b; }
static inline float MaxHeight(float a, float b) { return a > b ? a : b; }

// src: PC_PDB_2019 0x1424e08e0
bool AreEdgesConnectable(const BSFastNavmeshEdgeHandle& arEdgeA, const BSFastNavmeshEdgeHandle& arEdgeB) {
    bool result = false;
    const BSNavmesh* meshA = arEdgeA.navmesh;
    if (meshA) {
        const BSNavmesh* meshB = arEdgeB.navmesh;
        if (meshB && meshA != meshB) {
            NiPoint3 vertPosA0, vertPosA1, vertPosB0, vertPosB1;
            arEdgeA.GetVertices(meshA, vertPosA0, vertPosA1);
            arEdgeB.GetVertices(meshB, vertPosB0, vertPosB1);

            float minA = MinHeight(vertPosA0.z, vertPosA1.z);
            float maxA = MaxHeight(vertPosA0.z, vertPosA1.z);
            float minB = MinHeight(vertPosB0.z, vertPosB1.z);
            float maxB = MaxHeight(vertPosB0.z, vertPosB1.z);
            float zGap = MaxHeight(fabsf(maxA - minB), fabsf(maxB - minA));

            if (zGap <= real_42800000 &&
                fabsf(Length(vertPosB1 - vertPosB0) - Length(vertPosA1 - vertPosA0)) <= 256.0f) {
                float e0t = FLT_MAX, e1t = FLT_MAX;
                NiPoint3 point0(FLT_MAX, FLT_MAX, FLT_MAX), point1(FLT_MAX, FLT_MAX, FLT_MAX);
                BSNavmeshMath::ClosestPointBetweenSegments(
                    vertPosA0, vertPosA1, vertPosB0, vertPosB1, e0t, point0, e1t, point1);
                NiPoint3 delta = point0 - point1;
                if (sqrtf(delta.SqrXYLength()) <= real_42800000) {
                    NiPoint3 dirB;
                    dirB = vertPosB1 - vertPosB0;
                    dirB.Unitize();
                    NiPoint3 dirA;
                    dirA = vertPosA1 - vertPosA0;
                    dirA.Unitize();
                    if ((-dirA).Dot(dirB) >= 0.70710677f && tes_2) {
                        TESObjectCELL* cell = tes_2->GetCurrentCell();
                        if (cell) {
                            bhkWorld* world = cell->GetbhkWorld();
                            if (DoPhysicsTrace_bhkWorld_NiPoint3_NiPoint3_NiPoint3_NiPoint3(world, vertPosA0, vertPosA1, vertPosB0, vertPosB1))
                                result = true;
                        }
                    }
                }
            }
        }
    }
    return result;
}
}   // namespace ns_AreEdgesConnectable
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
