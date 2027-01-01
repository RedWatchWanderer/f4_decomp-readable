// Functions of bspathfinding/BSPathingSearchRayCast in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <float.h>

// @f4 0x142556ae0  bspathfinding/BSPathingSearchRayCast.cpp:363
// src: PC_PDB_2019 0x142556ae0
struct NiPoint3 { float x,y,z;
    NiPoint3(float a,float b,float c):x(a),y(b),z(c) {}
    NiPoint3& operator=(const NiPoint3& p) { x=p.x; y=p.y; z=p.z; return *this; }
};
struct BSPathingLocation { NiPoint3 Location; unsigned char locationData[36]; };
struct BSNavmeshEdgeLocation { void* mesh; unsigned triangle, edge; void* context; NiPoint3 point; unsigned flags; };
template<class T,class Alloc> class BSTArray : public Alloc,public BSTArrayBase {
public: const T& operator[](unsigned i) const { return static_cast<const T*>(data)[i]; }
};
class BSPathingRequest;
class BSPathingSearchRayCast {
public:
    void* vtable;
    BSPathingLocation StartLocation,GoalLocation;
    BSPathingRequest* spRequest;
    int eType;
    NiPoint3 BoundsMin,BoundsMax;
    void ComputeBounds(const BSTArray<BSNavmeshEdgeLocation,BSTArrayHeapAllocator>&);
};
template<class T> inline T smaller(T a,T b) { return a < b ? a : b; }
template<class T> inline T larger(T a,T b) { return a > b ? a : b; }
void BSPathingSearchRayCast::ComputeBounds(const BSTArray<BSNavmeshEdgeLocation,BSTArrayHeapAllocator>& aEdges) {
    BoundsMin = NiPoint3(FLT_MAX,FLT_MAX,FLT_MAX);
    BoundsMax = NiPoint3(-FLT_MAX,-FLT_MAX,-FLT_MAX);
    for (unsigned i = 0; i < aEdges.size; ++i) {
        BoundsMin.x = smaller(aEdges[i].point.x,BoundsMin.x);
        BoundsMin.y = smaller(aEdges[i].point.y,BoundsMin.y);
        BoundsMin.z = smaller(aEdges[i].point.z,BoundsMin.z);
        BoundsMax.x = larger(aEdges[i].point.x,BoundsMax.x);
        BoundsMax.y = larger(aEdges[i].point.y,BoundsMax.y);
        BoundsMax.z = larger(aEdges[i].point.z,BoundsMax.z);
    }
    BoundsMin.x = smaller(GoalLocation.Location.x,BoundsMin.x);
    BoundsMin.y = smaller(GoalLocation.Location.y,BoundsMin.y);
    BoundsMin.z = smaller(GoalLocation.Location.z,BoundsMin.z);
    BoundsMax.x = larger(GoalLocation.Location.x,BoundsMax.x);
    BoundsMax.y = larger(GoalLocation.Location.y,BoundsMax.y);
    BoundsMax.z = larger(GoalLocation.Location.z,BoundsMax.z);
}
