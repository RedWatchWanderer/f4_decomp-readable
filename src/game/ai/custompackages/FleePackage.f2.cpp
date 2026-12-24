// Functions of game/ai/custompackages/FleePackage in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <math.h>

// @f4 0x140f541f0
namespace ns_FleePackage_CalculateFleePointExterior {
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
extern Reference *pcombatActor_FleePackage, *spstaticTeleportDoor_FleePackage;
extern void *BSTSingletonSDMBase_pinstanceS_17, *BSTSingletonSDMBase_pinstanceS_3;
extern float fFleeDistanceExterior_uValue_str;
extern void FleePackage_EvaluateReferenceforTeleportDoor();
extern void TESDataHandler_EnumReferencesCloseToPoint_TESDataHandler(void *, void *, const NiPoint3 &, float,
                          const NiPoint3 &, float, void (*)(), Reference *);
extern void Pathing_FindPointOnNavMesh(void *, void *, void *, const NiPoint3 &, float,
                          NiPoint3 &);
struct PositionQuery {
  char packageState[0xe0];
  NiPoint3 lastPosition;
  unsigned context;
  unsigned handle;
  unsigned state;
  unsigned char mode;
  NiPoint3 TESPackage_GetLocationCoord();
  NiPoint3 FleePackage_CalculateFleePointExterior(Reference *, Reference *, bool);
};
NiPoint3 PositionQuery::FleePackage_CalculateFleePointExterior(Reference *origin, Reference *other,
                                      bool search) {
  NiPoint3 result;
  if (mode == 1) {
    pcombatActor_FleePackage = other;
    if (search && origin->TESObjectREFR_GetRefPersists())
      TESDataHandler_EnumReferencesCloseToPoint_TESDataHandler(BSTSingletonSDMBase_pinstanceS_17, origin->cell, origin->position, 4000.0f,
                    origin->position, 4000.0f, FleePackage_EvaluateReferenceforTeleportDoor, origin);
    pcombatActor_FleePackage = 0;
    if (spstaticTeleportDoor_FleePackage) {
      unsigned id;
      if (!(spstaticTeleportDoor_FleePackage->handle.references & 0x3ff))
        id = BSUntypedPointerHandle_21_5_hNull;
      else
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&id, spstaticTeleportDoor_FleePackage);
      handle = id;
      result = spstaticTeleportDoor_FleePackage->TESObjectREFR_GetLinkedDoorTeleportPosition();
      Reference *ref = spstaticTeleportDoor_FleePackage;
      if (ref) {
        spstaticTeleportDoor_FleePackage = 0;
        ref->handle.release();
      }
    } else if (other) {
      NiPoint3 originPosition = origin->position;
      NiPoint3 otherPosition = other->position;
      float weight = fFleeDistanceExterior_uValue_str;
      NiPoint3 direction = originPosition - otherPosition;
      direction.unitize();
      result = direction * weight + originPosition;
      NiPoint3 probe = result;
      void *cell = origin->cell;
      void *manager = BSTSingletonSDMBase_pinstanceS_3;
      void *world = origin->TESObjectREFR_GetWorldSpace();
      Pathing_FindPointOnNavMesh(manager, world, cell, probe, 200.0f, result);
      if (probe == result) {
        float weight = fFleeDistanceExterior_uValue_str;
        NiPoint3 reverse = otherPosition - originPosition;
        reverse.unitize();
        result = reverse * weight + originPosition;
        void *manager = BSTSingletonSDMBase_pinstanceS_3;
        probe = result;
        void *world = origin->TESObjectREFR_GetWorldSpace();
        Pathing_FindPointOnNavMesh(manager, world, cell, probe, 200.0f, result);
      }
    }
  } else {
    result = TESPackage_GetLocationCoord();
  }
  lastPosition = result;
  return result;
}
}   // namespace ns_FleePackage_CalculateFleePointExterior

// @f4 0x140f55a00
namespace ns_lambda_41e3272f_operator_call {
// The remove-reference callback used by FleePackage's target pruning.
// src: PDB 1.10.155 - <lambda_41e3272f1f56f0340fab86ef8250fa28>::operator()

struct BSPointerHandleY {
    unsigned int iBits;
};

struct BSHandleRefObjectY {
    void** vtable;
    volatile long refCount;
};

struct TESObjectREFRY {
    void** vtable;
    char pad08[8];
    unsigned int iFormFlags;
    char pad14[12];
    BSHandleRefObjectY handleRef;
};

struct PackageTargetY {
    unsigned int iBits;
};

struct FleeTargetHolderY {
    char pad00[0x40];
    PackageTargetY* target;
    char pad48[0xf4 - 0x48];
    unsigned int removedHandle;
};

struct FleeContextY {
    TESObjectREFRY** targetRef;
    float* bestDistance;
    unsigned int* bestHandle;
    FleeTargetHolderY* holder;
    unsigned char* wasRemoved;
    unsigned int* targetHandle;
};

struct SmartPointerY {
    TESObjectREFRY* m_pObject;
};

extern "C" {
void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const BSPointerHandleY* handle, SmartPointerY* out);
float TESObjectREFR_GetDistanceSqFromReference(TESObjectREFRY* source, TESObjectREFRY* target, bool a3, bool a4, bool a5);
BSPointerHandleY* PackageTarget_GetTargReference(PackageTargetY* target, BSPointerHandleY* out);
}

typedef bool (__fastcall* IsDeadFn)(TESObjectREFRY*, bool);
typedef void (__fastcall* DeleteThisFn)(BSHandleRefObjectY*);

extern "C" __int64 lambda_41e3272f_operator_call(FleeContextY* ctx, const BSPointerHandleY* abRemove, unsigned char* outFlag)
{
    SmartPointerY spref;
    spref.m_pObject = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(abRemove, &spref);
    TESObjectREFRY* object = spref.m_pObject;
    unsigned int flags = object ? object->iFormFlags : 0;

    if (object != nullptr
        && (((unsigned char)(flags >> 0xb) & 1) == 0)
        && !((IsDeadFn)object->vtable[0x600 / 8])(object, false))
    {
        TESObjectREFRY* refTarget = *ctx->targetRef;
        float distance = TESObjectREFR_GetDistanceSqFromReference(object, refTarget, false, false, true);
        if (*ctx->bestDistance > distance)
        {
            *ctx->bestDistance = distance;
            *ctx->bestHandle = abRemove->iBits;
        }
    }
    else
    {
        PackageTargetY* target = ctx->holder->target;
        BSPointerHandleY targHandle;
        int matched = (target != nullptr
            && PackageTarget_GetTargReference(target, &targHandle)->iBits == abRemove->iBits) ? 1 : 0;
        *ctx->wasRemoved |= (unsigned char)matched;
        FleeTargetHolderY* holder = ctx->holder;
        unsigned int* targetHandle = ctx->targetHandle;
        if (*targetHandle == holder->removedHandle)
            holder->removedHandle = 0;
        *outFlag = 1;
    }

    if (object != nullptr)
    {
        BSHandleRefObjectY* ref = &object->handleRef;
        if ((_InterlockedDecrement(&ref->refCount) & 0x3ff) == 0)
            ((DeleteThisFn)ref->vtable[1])(ref);
    }
    return 1;
}
}   // namespace ns_lambda_41e3272f_operator_call
