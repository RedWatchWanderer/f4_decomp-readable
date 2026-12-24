// Functions of game/ai/Actor in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include <xmmintrin.h>

// @f4 0x140d87600
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_Actor_CalculateMountPointClear {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

template <class T> class NiPointer {
public:
  NiPointer() : pObject(0) {}
  ~NiPointer() {
    if (pObject)
      pObject->DecRefCount();
  }
  T *operator->() const { return pObject; }
  operator T *() const { return pObject; }
  T *pObject;
};

class bhkCharacterController {
public:
  struct CheckGoodType {
    bool bNotPlayer;
    bool bFlag1, bFlag2, bFlag3, bFlag4;
  };
};

extern bool Actor_GetRider(Actor const *self, NiPointer<Actor> &arspRider);
extern const NiPoint3 &AIProcess_GetActorMountEntryPosition(AIProcess const *self);
extern bhkCharacterController *AIProcess_GetCharController(AIProcess *self);
extern bool bhkCharacterController_CheckGoodPos(bhkCharacterController *self, const NiPoint3 &arPosition,
                          const bhkCharacterController::CheckGoodType &arCheckType, bool abCastToPoint);
extern Actor *pPlayer_2;

struct ReferenceMethods {
  void *beforeGet3D[140];
  void *(*Get3D)(const Actor *);
};
extern const float real_41c80000;
static __forceinline AIProcess *GetCurrentProcess(const Actor *apActor) { return apActor->pCurrentProcess; }

// src: PC_PDB_2019 0x140d87600
void Actor_CalculateMountPointClear(Actor *self) { // Actor::CalculateMountPointClear
  NiPointer<Actor> sprider;
  if (Actor_GetRider(self, sprider) && (*reinterpret_cast<ReferenceMethods **>(self))->Get3D(self)) {
    NiPoint3 entryPoint = AIProcess_GetActorMountEntryPosition(GetCurrentProcess(sprider));
    bhkCharacterController *controller = AIProcess_GetCharController(GetCurrentProcess(sprider));
    if (controller) {
      bhkCharacterController::CheckGoodType checkGoodType = {sprider != pPlayer_2, false, false, false, false};
      if (bhkCharacterController_CheckGoodPos(controller, entryPoint, checkGoodType, false)) {
        __declspec(align(16)) NiPoint3A entryA;
        entryA.x = entryPoint.x; entryA.y = entryPoint.y; entryA.z = entryPoint.z;
        __m128 diff = _mm_sub_ps(_mm_load_ps(&self->data.Location.x), _mm_load_ps(&entryA.x));
        NiPoint3 dir(diff.m128_f32[0], diff.m128_f32[1], diff.m128_f32[2]);
        dir.Unitize();
        entryPoint = dir * real_41c80000 + entryPoint;
        if (!bhkCharacterController_CheckGoodPos(AIProcess_GetCharController(GetCurrentProcess(sprider)), entryPoint, checkGoodType, false))
          self->uiFlags &= ~4u;
        else
          self->uiFlags |= 4;
        return;
      }
      self->uiFlags &= ~4u;
      return;
    }
  }
  self->uiFlags |= 4;
}
}   // namespace ns_Actor_CalculateMountPointClear
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
