// Functions of game/ai/BGSProcedureCompanionUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <stdint.h>

// @f4 0x140837480
namespace ns_lambda_3917b636_operator_call_BGSProcedureCompanionUtils {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_4;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_3917b636_operator_call_BGSProcedureCompanionUtils(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_lambda_3917b636_operator_call_BGSProcedureCompanionUtils

// @f4 0x1408374d0
namespace ns_lambda_4b841932_operator_call_BGSProcedureCompanionUtils {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_4;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_operator_call_BGSProcedureCompanionUtils(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_4;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_BGSProcedureCompanionUtils

// @f4 0x140837520
namespace ns_CompanionWarpUtil_ctor {
// src: reasoned name. A best-so-far record: the smallest distance seen (starts at the largest float), a second float
// and a count.
struct NearestRecord {
    float distance;  // 00
    float second;    // 04
    uint32_t count;  // 08
};

// src: reasoned name (a constructor, written out). Starts the record empty; returns it.
NearestRecord* CompanionWarpUtil_ctor(NearestRecord* record)
{
    record->distance = 3.402823466e+38f;
    record->second = 0.0f;
    record->count = 0;
    return record;
}
}   // namespace ns_CompanionWarpUtil_ctor

// @f4 0x140837540
namespace ns_CompanionWarpUtil_Initialize {
// src: reasoned name. A float and four 16-bit fields.
struct FloatAndWords {
    float value;     // 00
    uint16_t w4;     // 04
    uint16_t w6;     // 06
    uint16_t w8;     // 08
    uint16_t wA;     // 0A
};

// src: reasoned name. Sets the value and two words; with the flag also copies the last word into +8 and clears +4.
void CompanionWarpUtil_Initialize(FloatAndWords* fields, uint16_t w6, float value, uint16_t w, bool both)
{
    fields->value = value;
    fields->w6 = w6;
    fields->wA = w;
    if (both) {
        fields->w8 = w;
        fields->w4 = 0;
    }
}
}   // namespace ns_CompanionWarpUtil_Initialize

// @f4 0x140837570
namespace ns_CompanionWarpUtil_ClearFailCount {
// src: reasoned name. The fields this function touches.
struct Record {
    char unk0[0x4];
    uint16_t used;  // 4
    char unk6[0x2];
    uint16_t current;  // 8
    uint16_t initial;  // a
};

// src: reasoned name. Clears the used count and resets the current value to the initial one.
void CompanionWarpUtil_ClearFailCount(Record* record)
{
    record->used = 0;
    record->current = record->initial;
}
}   // namespace ns_CompanionWarpUtil_ClearFailCount

// @f4 0x140837590
namespace ns_CompanionWarpUtil_UpdateTrackerAndCheckIfReadyToRun {
// src: reasoned name. A 16-bit use count at +8.
struct HalfWordCounter {
    char unk00[8];
    uint16_t count;  // 08
};

// src: reasoned name. Whether the count was already zero; otherwise takes one off it.
bool CompanionWarpUtil_UpdateTrackerAndCheckIfReadyToRun(HalfWordCounter* counter)
{
    uint16_t count = counter->count;
    bool empty = count == 0;
    if (count) {
        counter->count = count - 1;
    }
    return empty;
}
}   // namespace ns_CompanionWarpUtil_UpdateTrackerAndCheckIfReadyToRun

// @f4 0x1408375b0
namespace ns_CompanionWarpUtil_ProcessPathFailureWarpRequest {
struct Actor;
struct MovementContext;

struct MovementProbe
{
    uint32_t flags;
    uint16_t elapsedSamples;
    uint16_t sampleInterval;

    bool CompanionWarpUtil_ProcessPathFailureWarpRequest(MovementContext* context, Actor* actor, float timeStep, bool allowUpdate);
};

extern bool bUseCompanionWarping_uValue_str;
extern float fDistanceModForInteriorCompanionWarping_uValue_str;
bool TESObjectREFR_GetInterior(Actor* actor);
void MakeRearOffsetVector_Actor_float(__m128* direction, Actor* actor, float timeStep);
bool CompanionWarpUtil_ProcessWarpRequestInternal(MovementProbe* probe, MovementContext* context, Actor* actor,
                   const __m128* direction, bool allowUpdate);

bool MovementProbe::CompanionWarpUtil_ProcessPathFailureWarpRequest(MovementContext* context, Actor* actor, float timeStep, bool allowUpdate)
{
    ++elapsedSamples;
    if (elapsedSamples >= sampleInterval && bUseCompanionWarping_uValue_str)
    {
        const float adjustedTime = TESObjectREFR_GetInterior(actor) ? fDistanceModForInteriorCompanionWarping_uValue_str * timeStep : timeStep;
        __m128 direction;
        MakeRearOffsetVector_Actor_float(&direction, actor, adjustedTime);
        return CompanionWarpUtil_ProcessWarpRequestInternal(this, context, actor, &direction, allowUpdate);
    }
    return false;
}
}   // namespace ns_CompanionWarpUtil_ProcessPathFailureWarpRequest

// @f4 0x140837a00
namespace ns_CompanionWarpUtil_GetDistanceToCurrentGoal {
extern "C" void* Actor_QMovementControllerNPC(void* self);
extern "C" void* IMovementQueryPathFollowing_TypeString;

extern "C" float CompanionWarpUtil_GetDistanceToCurrentGoal(void* self, void* obj)
{
    float result = 0.0f;
    void* p = Actor_QMovementControllerNPC(obj);
    if (*reinterpret_cast<void**>(p) != nullptr) {
        void* q = Actor_QMovementControllerNPC(obj);
        void* v = *reinterpret_cast<void**>(q);
        void** vtbl = *reinterpret_cast<void***>(v);
        typedef void* (__fastcall *Fn18)(void*, void*);
        void* r = reinterpret_cast<Fn18>(vtbl[3])(v, &IMovementQueryPathFollowing_TypeString);
        if (r != nullptr) {
            void** vtbl2 = *reinterpret_cast<void***>(r);
            typedef void (__fastcall *Fn48)(void*, float*);
            reinterpret_cast<Fn48>(vtbl2[9])(r, &result);
        }
    }
    return result;
}
}   // namespace ns_CompanionWarpUtil_GetDistanceToCurrentGoal

// @f4 0x140837a60
namespace ns_CompanionWarpUtil_CalculatePathToStraightLineRatio {
extern const __m128 DirectX_g_XMInfinity;
extern const float real_41200000;
extern BSFixedString IMovementQueryPathFollowing_TypeString;
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    NiPoint3A(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; }
    float Distance(const NiPoint3A& other) const {
        __m128 v = _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&other.x));
        __m128 squared = _mm_mul_ps(v, v);
        __m128 part = _mm_shuffle_ps(squared, squared, 0x66);
        squared = _mm_add_ss(squared, part);
        part = _mm_shuffle_ps(part, part, 0x55);
        squared = _mm_add_ss(squared, part);
        __m128 length = _mm_sqrt_ps(_mm_shuffle_ps(squared, squared, 0));
        return _mm_cvtss_f32(_mm_and_ps(_mm_cmpneq_ps(DirectX_g_XMInfinity, length), length));
    }
};
class IMovementQueryPathFollowing {
public:
    struct Interface {
        void* slot0; void* slot1; void* slot2; void* slot3; void* slot4;
        void* slot5; void* slot6; void* slot7; void* slot8;
        bool (*GetDistanceToCurrentGoal)(const IMovementQueryPathFollowing*, float&);
    };
    Interface* table;
    bool GetDistanceToCurrentGoal(float& value) const { return table->GetDistanceToCurrentGoal(this, value); }
};
class MovementControllerNPC {
public:
    struct Interface {
        void* slot0; void* slot1; void* slot2;
        const IMovementQueryPathFollowing* (*GetInterface)(const MovementControllerNPC*, const BSFixedString&);
    };
    Interface* table;
    const IMovementQueryPathFollowing* GetInterface(const BSFixedString& name) const { return table->GetInterface(this, name); }
};
struct BSTSmartPointerIntrusiveRefCount {};
template<class T, class Ref> class BSTSmartPointer { public: T* pObject; };
class Actor {
public:
    const BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount>& QMovementControllerNPC() const;
    const NiPoint3& GetLocationOnActor() const;
};
class CompanionWarpUtil {
public:
    float CalculatePathToStraightLineRatio(const Actor&, const NiPoint3A&, float*, float*);
};
float CompanionWarpUtil::CalculatePathToStraightLineRatio(const Actor& aActor, const NiPoint3A& aGoalPoint, float* apDistanceToGoal, float* apDirectDistanceToGoal) // src: PC_PDB_2019 0x140837a60
{
    float pathDistance = 0.0f;
    if (aActor.QMovementControllerNPC().pObject) {
        const IMovementQueryPathFollowing* follower = aActor.QMovementControllerNPC().pObject->GetInterface(IMovementQueryPathFollowing_TypeString);
        if (follower)
            follower->GetDistanceToCurrentGoal(pathDistance);
    }
    const float distance = pathDistance;
    if (apDistanceToGoal) *apDistanceToGoal = distance;
    NiPoint3A subjectLocation(aActor.GetLocationOnActor());
    float directDistance = subjectLocation.Distance(aGoalPoint);
    if (!(directDistance > real_41200000)) directDistance = real_41200000;
    if (apDirectDistanceToGoal) *apDirectDistanceToGoal = directDistance;
    return distance > 0.0f ? distance / directDistance : 0.0f;
}
}   // namespace ns_CompanionWarpUtil_CalculatePathToStraightLineRatio

// @f4 0x140837b90
namespace ns_CompanionWarpUtil_IsInAirCheck {
uint64_t Actor_IsInAir(uint64_t);

uint8_t CompanionWarpUtil_IsInAirCheck(uint64_t argument1,int64_t argument2,int64_t argument3)

{
  char value1;
  uint32_t value2;

  value1 = (char)(Actor_IsInAir((uint64_t)(argument3)));
  if (value1 == '\0') {
    value2 = *(uint32_t *)(argument3 + 0x130) >> 0xe & 7;
    if ((value2 == 0) || (value2 == 5)) {
      value1 = (char)(Actor_IsInAir((uint64_t)(argument2)));
      if (value1 == '\0') {
        value2 = *(uint32_t *)(argument2 + 0x130) >> 0xe & 7;
        if ((value2 == 0) || (value2 == 5)) {
          return static_cast<uint8_t>(0);
        }
      }
    }
  }
  return static_cast<uint8_t>(1);
}
}   // namespace ns_CompanionWarpUtil_IsInAirCheck

// @f4 0x140837c00
namespace ns_CompanionWarpUtil_CheckTargetCellForFollowerWarping {
extern "C" bool Actor_IsInPlayerFollowerWarpRestrictedArea(void* self);
extern "C" void* TESObjectREFR_GetWorldSpace(void* self);
extern "C" bool TESWorldSpace_PlayerFollowersCantWarpHere(void* self);
extern "C" bool TESObjectCELL_PlayerFollowersCantWarpHere(void* self);
extern "C" void* TESObjectREFR_pPlayerRefr;

struct Cls {
    uint8_t unk00[4];
    uint16_t unk04;
    uint8_t unk06[2];
    uint16_t unk08;
    uint16_t unk0a;
};

extern "C" bool CompanionWarpUtil_CheckTargetCellForFollowerWarping(Cls* self, void* a2, void* a3)
{
    if (a3 == TESObjectREFR_pPlayerRefr) {
        if (!Actor_IsInPlayerFollowerWarpRestrictedArea(a2)) {
            void* rax = TESObjectREFR_GetWorldSpace(a3);
            void* rdi = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(a3) + 0xb8);
            bool ok = false;
            if (rax != nullptr) {
                if (TESWorldSpace_PlayerFollowersCantWarpHere(rax)) {
                    ok = true;
                }
            }
            if (!ok) {
                if (rdi == nullptr) {
                    return true;
                }
                if (!TESObjectCELL_PlayerFollowersCantWarpHere(rdi)) {
                    return true;
                }
            }
            self->unk04 = 0;
            self->unk08 = self->unk0a;
            return false;
        }
    }
    return true;
}
}   // namespace ns_CompanionWarpUtil_CheckTargetCellForFollowerWarping
