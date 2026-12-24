// Functions of bspathfinding/BSPathfind in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <math.h>
#include "NiPoint3.h"

// @f4 0x14248f460
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSPathing_CheckCastSphere {

#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

extern const NiPoint3 NiPoint3_UNIT_Z, NiPoint3_ZERO_2;
extern __declspec(thread) unsigned etMemContextS_2;
class MemoryContext {
  unsigned previous;

public:
  MemoryContext() : previous(etMemContextS_2) { etMemContextS_2 = 0x47; }
  ~MemoryContext() { etMemContextS_2 = previous; }
};
class BSPathingLocation {
public:
  NiPoint3 Location;
  void *pNavmesh, *pNavmeshes, *pCell;
  unsigned short usTriangle;
  unsigned char flags, clientData;
  BSPathingLocation() throw();
  BSPathingLocation(const BSPathingLocation &) throw();
  BSPathingLocation(const NiPoint3 &, const BSPathingLocation &) throw();
  ~BSPathingLocation() throw();
};
class BSPathing {
public:
  struct CheckLineOfSightFilter;
  bool CheckLineOfSight(BSPathingLocation &, const NiPoint3 &,
                        BSPathingLocation *, CheckLineOfSightFilter *) throw();
  bool Check(BSPathingLocation &start, BSPathingLocation &goal,
             BSPathingLocation *out, CheckLineOfSightFilter *filter) {
    MemoryContext scope;
    return CheckLineOfSight(start, goal.Location, out, filter);
  }
  bool CheckCastSphere(BSPathingLocation &, float, unsigned char, const NiPoint3 &);
};
extern const char CheckSphereVisitor_vftable[];
extern bool GatherOpenEdges_BSNavmesh_u_short_int_BSNavmeshTriangle_u_char(void *, unsigned short, int, const void *, unsigned char);
struct CheckSphereVisitor {
  const void *vtable;
  NiPoint3 center;
  float radius;
  bool clear;
  CheckSphereVisitor(const NiPoint3 &p, float r) : vtable(CheckSphereVisitor_vftable), center(p), radius(r), clear(true) {}
};
extern void ForEachEdgeWithinRadius_BSPathfind(decltype(GatherOpenEdges_BSNavmesh_u_short_int_BSNavmeshTriangle_u_char) &, BSPathingLocation &, float, unsigned char, CheckSphereVisitor &) throw();
static inline bool CheckSphere(BSPathingLocation &location, float radius, unsigned char flags) {
  CheckSphereVisitor visitor(location.Location, radius);
  ForEachEdgeWithinRadius_BSPathfind(GatherOpenEdges_BSNavmesh_u_short_int_BSNavmeshTriangle_u_char, location, radius, flags, visitor);
  return visitor.clear;
}
// src: PC_PDB_2019 0x14248f460
bool BSPathing::CheckCastSphere(BSPathingLocation &aSphereCenter, float afRadius, unsigned char aucActorTraversalFlags, const NiPoint3 &aCastVector) {
  MemoryContext scope;
  BSPathingLocation goalLocation(aSphereCenter.Location + aCastVector, aSphereCenter);
  if (!CheckSphere(aSphereCenter, afRadius, aucActorTraversalFlags) || !Check(aSphereCenter, goalLocation, 0, 0))
    return false;
  NiPoint3 offset = (goalLocation.Location - aSphereCenter.Location).UnitCross(NiPoint3_UNIT_Z) * afRadius;
  BSPathingLocation startLeft(aSphereCenter.Location - offset, aSphereCenter);
  BSPathingLocation goalLeft(goalLocation.Location - offset, goalLocation);
  if (!Check(startLeft, goalLeft, 0, 0))
    return false;
  BSPathingLocation startRight(offset + aSphereCenter.Location, aSphereCenter);
  BSPathingLocation goalRight(NiPoint3(offset.x + goalLocation.Location.x, offset.y + goalLocation.Location.y, offset.z + goalLocation.Location.z), goalLocation);
  return Check(startRight, goalRight, 0, 0) && CheckSphere(goalLocation, afRadius, aucActorTraversalFlags);
}
}   // namespace ns_BSPathing_CheckCastSphere
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
