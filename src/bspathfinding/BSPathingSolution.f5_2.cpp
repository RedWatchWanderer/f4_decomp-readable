// Functions of bspathfinding/BSPathingSolution in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <float.h>

// @f4 0x1424a0550
namespace ns_BSPathingSolution_TrimPath_float {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 operator*(float s) const { return NiPoint3(x * s, y * s, z * s); }
  NiPoint3 operator+(const NiPoint3 &o) const { return NiPoint3(x + o.x, y + o.y, z + o.z); }
};
extern const NiPoint3 NiPoint3_ZERO_2;

class BSPathingLocation {
public:
  NiPoint3 Location;
  void *pNavMesh;
  void *pNavMeshes;
  void *spCell;
  unsigned short usTriangle;
  unsigned char uiFlags, uiClientData;

  BSPathingLocation() {}
  BSPathingLocation(const BSPathingLocation &);
  ~BSPathingLocation();
};

extern BSPathingLocation *BSPathingLocation_ctor_NiPoint3_BSPathingLocation(BSPathingLocation *, const NiPoint3 &,
                                        const BSPathingLocation &);

class BSPathingNode {
public:
  BSPathingLocation Location;
  void *spActionAtNode;
  NiPoint3 Tangent;
  float pad;
};

class BSPathingSpline {
public:
  NiPoint3 cubic, quadratic, linear, origin, displacement;
  float inversePlanarLengthSquared;
  BSPathingSpline()
      : cubic(NiPoint3_ZERO_2), quadratic(NiPoint3_ZERO_2), linear(NiPoint3_ZERO_2),
        origin(NiPoint3_ZERO_2), displacement(NiPoint3_ZERO_2),
        inversePlanarLengthSquared(FLT_MAX) {}
  void SetKeys(const NiPoint3 &, const NiPoint3 &, const NiPoint3 &,
               const NiPoint3 &, bool);
  void FindTangentOnSpline(float, NiPoint3 &) const;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  void Remove(unsigned aiIndex, unsigned aiHowMany);
  template <class P0, class P1> unsigned Add(P0, P1);
};

class BSPathingSolution {
public:
  char header[8];
  char VirtualPathingNodes[0x88];
  BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;
  void TrimPath(float afParameter);
};

// src: PC_PDB_2019 0x1424a0550
void BSPathingSolution::TrimPath(float afParameter) {
  float whole = static_cast<float>(static_cast<int>(afParameter));
  float lower = whole - 1.0f;
  unsigned index = static_cast<int>(afParameter - whole < 0.0f ? lower : whole);
  if (index + 1 >= CurrentPathingNodes.size)
    return;
  BSPathingNode *nodes = static_cast<BSPathingNode *>(CurrentPathingNodes.data);
  BSPathingNode &a = nodes[index];
  BSPathingNode &b = nodes[index + 1];
  BSPathingSpline spline;
  spline.SetKeys(a.Location.Location, a.Tangent, b.Location.Location, b.Tangent, false);
  float t = afParameter - static_cast<float>(index);
  NiPoint3 p = ((spline.cubic * t + spline.quadratic) * t + spline.linear) * t;
  if (spline.inversePlanarLengthSquared != FLT_MAX)
    p.z = (p.x * spline.displacement.x + p.y * spline.displacement.y) * spline.displacement.z * spline.inversePlanarLengthSquared;
  p.x += spline.origin.x;
  p.y += spline.origin.y;
  p.z += spline.origin.z;
  NiPoint3 location = p;
  NiPoint3 tangent;
  spline.FindTangentOnSpline(t, tangent);
  CurrentPathingNodes.Remove(index + 1, CurrentPathingNodes.size - index - 1);
  BSPathingNode *after = static_cast<BSPathingNode *>(CurrentPathingNodes.data);
  BSPathingLocation node;
  BSPathingLocation *made = BSPathingLocation_ctor_NiPoint3_BSPathingLocation(&node, location, after[index].Location);
  CurrentPathingNodes.Add(*made, tangent);
}
}   // namespace ns_BSPathingSolution_TrimPath_float
