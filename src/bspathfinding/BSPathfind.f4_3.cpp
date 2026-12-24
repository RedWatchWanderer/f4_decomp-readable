// Functions of bspathfinding/BSPathfind in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "Setting.h"
#include <float.h>

// @f4 0x14248cd70
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_BSPathing_FindClosestOpenEdge_BSPathingLocation_float_u_char_BSNavmeshEdgeLocation {
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PC_PDB_2019 (ScopedMemoryContext: sets the thread's memory context for a scope)
class ScopedMemoryContext
{
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPreviousContext(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~ScopedMemoryContext() { etMemContextS_2 = uiPreviousContext; }

    uint32_t uiPreviousContext;
};

class BSNavmesh;
struct BSNavmeshTriangle;

// src: PC_PDB_2019 (BSPathingLocation, 48 bytes: its point first)
class BSPathingLocation
{
public:
    NiPoint3 Location;   // 0x00
};

// src: PC_PDB_2019 (BSFastNavmeshTriHandle, 16 bytes)
struct BSFastNavmeshTriHandle
{
    BSFastNavmeshTriHandle& operator=(const BSFastNavmeshTriHandle& arOther)
    {
        pNavMesh = arOther.pNavMesh;
        usTriangle = arOther.usTriangle;
        return *this;
    }

    BSNavmesh* pNavMesh;         // 0x00
    unsigned short usTriangle;   // 0x08
};

// src: PC_PDB_2019 (BSFastNavmeshEdgeHandle: a triangle and one of its edges)
struct BSFastNavmeshEdgeHandle
{
    BSFastNavmeshTriHandle Triangle;   // 0x00
    unsigned int uiEdge;               // 0x10
};

// src: PC_PDB_2019 (BSNavmeshEdgeLocation, 40 bytes: an edge and the point Location on it)
struct BSNavmeshEdgeLocation
{
    BSFastNavmeshEdgeHandle Edge;   // 0x00
    NiPoint3 Location;              // 0x18
};

class BSPathing
{
public:
    // src: PC_PDB_2019 (BSPathing::EdgeFoundVisitor)
    struct EdgeFoundVisitor
    {
        virtual ~EdgeFoundVisitor() {}
        virtual bool operator()(BSNavmesh* apNavmesh, unsigned short ausTriangle, int aiEdge) = 0;
    };

    bool FindClosestOpenEdge(BSPathingLocation& arLocation, float afMaxRadius, unsigned char aucActorTraversalFlags, BSNavmeshEdgeLocation& arRetEdge);
};

bool GatherOpenEdges_BSNavmesh_u_short_int_BSNavmeshTriangle_u_char(BSNavmesh* apNavmesh, unsigned short ausTriangle, int aiEdge, const BSNavmeshTriangle& arTriangle, unsigned char aucTraversalFlags);   // (anon)::GatherOpenEdges
void ForEachEdgeWithinRadius_BSPathfind(bool (&arFilter)(BSNavmesh*, unsigned short, int, const BSNavmeshTriangle&, unsigned char), BSPathingLocation& arLocation, float afRadius,
    unsigned char aucTraversalFlags, BSPathing::EdgeFoundVisitor& arVisitor);   // (anon)::ForEachEdgeWithinRadius<GatherOpenEdges>

namespace
{
    // Keeps the open edge closest to a point.
    // src: PC_PDB_2019 (FindClosestOpenEdgeFunctor; member names assumed)
    struct FindClosestOpenEdgeFunctor : public BSPathing::EdgeFoundVisitor
    {
        FindClosestOpenEdgeFunctor(const NiPoint3& arPosition, float afRadius) : Position(arPosition), fRadius(afRadius), fBestDistanceSquared(FLT_MAX) {}

        virtual bool operator()(BSNavmesh* apNavmesh, unsigned short ausTriangle, int aiEdge);

        NiPoint3 Position;                  // 0x08
        float fRadius;                    // 0x14
        BSNavmeshEdgeLocation BestEdge;   // 0x18
        float fBestDistanceSquared;       // 0x40
    };
}

// Finds the open navmesh edge closest to the location within the radius.
// src: PC_PDB_2019 0x14248cd70
bool BSPathing::FindClosestOpenEdge(BSPathingLocation& arLocation, float afMaxRadius, unsigned char aucActorTraversalFlags, BSNavmeshEdgeLocation& arRetEdge)
{
    ScopedMemoryContext kContext(0x47);
    FindClosestOpenEdgeFunctor findClosestEdgeFunctor(arLocation.Location, afMaxRadius);
    ForEachEdgeWithinRadius_BSPathfind(GatherOpenEdges_BSNavmesh_u_short_int_BSNavmeshTriangle_u_char, arLocation, afMaxRadius, aucActorTraversalFlags, findClosestEdgeFunctor);
    const bool bFound = findClosestEdgeFunctor.fRadius * findClosestEdgeFunctor.fRadius > findClosestEdgeFunctor.fBestDistanceSquared;
    if (bFound)
    {
        arRetEdge = findClosestEdgeFunctor.BestEdge;
    }
    return bFound;
}
}   // namespace ns_BSPathing_FindClosestOpenEdge_BSPathingLocation_float_u_char_BSNavmeshEdgeLocation
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
