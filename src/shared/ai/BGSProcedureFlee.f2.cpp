// Functions of shared/ai/BGSProcedureFlee in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <math.h>

// @f4 0x1406d5930
namespace ns_BGSProcedureFleeExecState_CalculateFleePointExterior {
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3(const NiPoint3 &v) : x(v.x), y(v.y), z(v.z) {}
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3 operator+(NiPoint3 v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator*(float s) const { return NiPoint3(x * s, y * s, z * s); }
  bool operator==(const NiPoint3 &v) const {
    return x == v.x && y == v.y && z == v.z;
  }
  float unitize() {
    float length = sqrtf(x * x + y * y + z * z);
    if (length > 1.0e-6f) {
      float inv = 1.0f / length;
      x *= inv;
      y *= inv;
      z *= inv;
    } else {
      x = 0;
      y = 0;
      z = 0;
    }
    return length;
  }
};

struct RefObject {
  struct Methods {
    void *destroy;
    void (*deleteThis)(RefObject *);
  } *methods;
  long references;
  void release() {
    if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
      methods->deleteThis(this);
  }
};
struct Reference {
  char form[0x20];
  RefObject handle;
  char referenceData[0xb8 - 0x30];
  void *cell;
  char transform[0x10];
  NiPoint3 position;
  bool TESObjectREFR_GetRefPersists();
  const NiPoint3 &TESObjectREFR_GetLinkedDoorTeleportPosition();
  void *TESObjectREFR_GetWorldSpace();
};
extern void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(unsigned *, Reference *);
extern unsigned BSUntypedPointerHandle_21_5_hNull;
extern Reference *pcombatActor_BGSProcedureFlee, *spstaticTeleportDoor_BGSProcedureFlee;
extern void *BSTSingletonSDMBase_pinstanceS_17, *BSTSingletonSDMBase_pinstanceS_3;
extern float fFleeDistanceExterior_uValue_str;
extern void BGSProcedureFleeExecState_EvaluateReferenceforTeleportDoor();
extern void TESDataHandler_EnumReferencesCloseToPoint_TESDataHandler(void *, void *, const NiPoint3 &, float,
                          const NiPoint3 &, float, void (*)(), Reference *);
extern void Pathing_FindPointOnNavMesh(void *, void *, void *, const NiPoint3 &, float,
                          NiPoint3 &);
struct PositionSource {
  struct Methods {
    void *other[7];
    const NiPoint3 &(*getPosition)(PositionSource *);
  } *methods;
};
struct PositionQuery {
  void *methods;
  PositionSource *source;
  char queryState[0x10];
  NiPoint3 lastPosition;
  char handleState[0x58 - 0x2c];
  unsigned handle;
  char options[5];
  bool dynamic;
  NiPoint3 &BGSProcedureFleeExecState_CalculateFleePointExterior(NiPoint3 &, Reference *, Reference *, bool);
};
NiPoint3 &PositionQuery::BGSProcedureFleeExecState_CalculateFleePointExterior(NiPoint3 &result, Reference *origin,
                                       Reference *other, bool search) {
  if (dynamic) {
    pcombatActor_BGSProcedureFlee = other;
    if (search && origin->TESObjectREFR_GetRefPersists())
      TESDataHandler_EnumReferencesCloseToPoint_TESDataHandler(BSTSingletonSDMBase_pinstanceS_17, origin->cell, origin->position, 4000.0f,
                    origin->position, 4000.0f, BGSProcedureFleeExecState_EvaluateReferenceforTeleportDoor, origin);
    pcombatActor_BGSProcedureFlee = 0;
    if (spstaticTeleportDoor_BGSProcedureFlee) {
      unsigned id;
      if (!(spstaticTeleportDoor_BGSProcedureFlee->handle.references & 0x3ff))
        id = BSUntypedPointerHandle_21_5_hNull;
      else
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&id, spstaticTeleportDoor_BGSProcedureFlee);
      handle = id;
      result = spstaticTeleportDoor_BGSProcedureFlee->TESObjectREFR_GetLinkedDoorTeleportPosition();
      Reference *ref = spstaticTeleportDoor_BGSProcedureFlee;
      if (ref) {
        spstaticTeleportDoor_BGSProcedureFlee = 0;
        ref->handle.release();
      }
    } else if (other) {
      float weight = fFleeDistanceExterior_uValue_str;
      NiPoint3 direction = origin->position - other->position;
      direction.unitize();
      result = direction * weight + origin->position;
      NiPoint3 probe = result;
      void *cell = origin->cell;
      void *manager = BSTSingletonSDMBase_pinstanceS_3;
      void *world = origin->TESObjectREFR_GetWorldSpace();
      Pathing_FindPointOnNavMesh(manager, world, cell, probe, 200.0f, result);
      if (probe == result) {
        float weight = fFleeDistanceExterior_uValue_str;
        NiPoint3 reverse = other->position - origin->position;
        reverse.unitize();
        void *cell = origin->cell;
        result = reverse * weight + origin->position;
        void *manager = BSTSingletonSDMBase_pinstanceS_3;
        probe = result;
        void *world = origin->TESObjectREFR_GetWorldSpace();
        Pathing_FindPointOnNavMesh(manager, world, cell, probe, 200.0f, result);
      }
    }
  } else {
    result = source->methods->getPosition(source);
  }
  lastPosition = result;
  return result;
}
}   // namespace ns_BGSProcedureFleeExecState_CalculateFleePointExterior
