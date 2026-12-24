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
namespace ns_BGSProcedureCompanionUtils_lambda_3917b636_operator_call {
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

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BSModelDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool BGSProcedureCompanionUtils_lambda_3917b636_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_BGSProcedureCompanionUtils_lambda_3917b636_operator_call

// @f4 0x1408374d0
namespace ns_BGSProcedureCompanionUtils_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool BGSProcedureCompanionUtils_lambda_4b841932_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_BGSProcedureCompanionUtils_lambda_4b841932_operator_call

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
void MakeRearOffsetVector(__m128* direction, Actor* actor, float timeStep);
bool CompanionWarpUtil_ProcessWarpRequestInternal(MovementProbe* probe, MovementContext* context, Actor* actor,
                   const __m128* direction, bool allowUpdate);

bool MovementProbe::CompanionWarpUtil_ProcessPathFailureWarpRequest(MovementContext* context, Actor* actor, float timeStep, bool allowUpdate)
{
    ++elapsedSamples;
    if (elapsedSamples >= sampleInterval && bUseCompanionWarping_uValue_str)
    {
        const float adjustedTime = TESObjectREFR_GetInterior(actor) ? fDistanceModForInteriorCompanionWarping_uValue_str * timeStep : timeStep;
        __m128 direction;
        MakeRearOffsetVector(&direction, actor, adjustedTime);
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

// @f4 0x140838980
namespace ns_CompanionWarpUtil_CheckIsOutOfLos {
// src: reasoned name. The object measured, with its part at +0xd0.
struct MeasuredWithPart {
    char unk00[0xd0];
    char part[1];  // D0
};

float Actor_GetRadius(MeasuredWithPart* object);  // the measured value
void CompanionWarpUtil_CheckSphereOutOfLos(void* owner, void* part, float value);  // the call

// src: reasoned name (one instance of a template). Measures the object and passes its part and the value on.
void CompanionWarpUtil_CheckIsOutOfLos(void* owner, MeasuredWithPart* object)
{
    float value = Actor_GetRadius(object);
    CompanionWarpUtil_CheckSphereOutOfLos(owner, object->part, value);
}
}   // namespace ns_CompanionWarpUtil_CheckIsOutOfLos

// @f4 0x1408389c0
namespace ns_CompanionWarpUtil_CheckSphereOutOfLos {
extern const float real_3f800000;
extern const float real_bf800000;
extern const float real_3727c5ac;
extern const float NiPoint3_ZERO;
extern const float NiPoint3_ZERO_y;
extern const float NiPoint3_ZERO_z;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() : x(NiPoint3_ZERO), y(NiPoint3_ZERO_y), z(NiPoint3_ZERO_z) {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

class __declspec(align(16)) NiPoint3A {
public:
    float x;
    float y;
    float z;
    float w;

    NiPoint3A() {}
    NiPoint3A(const NiPoint3A& other) {
        _mm_store_ps(&x, _mm_load_ps(&other.x));
    }
};

class NiBound {
public:
    NiPoint3 m_kCenter;
    float m_fRadius;

    NiBound() {}
};

class NiCamera {
public:
    void ScreenSpaceBoundBoundNoClip(const NiBound& bound, NiPoint3& outMin, NiPoint3& outMax, float epsilon) const;
};

NiCamera* Main_WorldRootCamera();

class CompanionWarpUtil {
private:
    bool CheckSphereOutOfLos(const NiPoint3A& arPoint, float aRadius);
};

// src: PC_PDB_2019 0x1408389c0
bool CompanionWarpUtil::CheckSphereOutOfLos(const NiPoint3A& arPoint, float aRadius)
{
    NiBound warpToBound;
    warpToBound.m_fRadius = aRadius;
    NiPoint3A warpToBoundCenter = arPoint;
    warpToBoundCenter.z += aRadius;
    warpToBound.m_kCenter.x = warpToBoundCenter.x;
    warpToBound.m_kCenter.y = warpToBoundCenter.y;
    warpToBound.m_kCenter.z = warpToBoundCenter.z;

    NiPoint3 screenSpaceBoundMin;
    NiPoint3 screenSpaceBoundMax;

    NiCamera* camera = Main_WorldRootCamera();
    camera->ScreenSpaceBoundBoundNoClip(warpToBound, screenSpaceBoundMin, screenSpaceBoundMax, real_3727c5ac);

    if (screenSpaceBoundMin.x >= real_3f800000 ||
        screenSpaceBoundMin.y >= real_3f800000 ||
        screenSpaceBoundMin.z >= real_3f800000 ||
        !(screenSpaceBoundMax.x > real_bf800000) ||
        !(screenSpaceBoundMax.y > real_bf800000) ||
        !(screenSpaceBoundMax.y > 0.0f)) {
        return true;
    }
    return false;
}
}   // namespace ns_CompanionWarpUtil_CheckSphereOutOfLos

// @f4 0x140838ac0
namespace ns_MakeRearOffsetVector {
struct Object
{
    float m0;
    float m4;
    float m8;
};

struct StackObj20
{
    float m0;
    float m4;
    float m8;
};

extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern float WorldForwardS_BGSProcedureCompanionUtils;
extern float WorldForwardS_y;
extern float WorldForwardS_z;
extern __m128 DirectX_g_XMInfinity;

void ActorUtils_ApplyActorRotation(const StackObj20*, Object*);
void* Actor_GetActorRotation(void*, StackObj20*);

void* MakeRearOffsetVector(Object* ret, void* aWarpToTarget, float aDistanceBehind)
{
    StackObj20 actorRot;
    actorRot.m0 = NiPoint3_ZERO;
    (&actorRot.m4)[0] = NiPoint3_ZERO_y;
    (&actorRot.m8)[0] = NiPoint3_ZERO_z;
    Actor_GetActorRotation(aWarpToTarget, &actorRot);
    ret->m0 = WorldForwardS_BGSProcedureCompanionUtils;
    (&ret->m4)[0] = WorldForwardS_y;
    ret->m8 = WorldForwardS_z;
    ActorUtils_ApplyActorRotation(&actorRot, ret);
    (*(uint32_t*)&ret->m8) = 0;
    __m128 v = _mm_load_ps(&ret->m0);
    __m128 sq = _mm_mul_ps(v, v);
    __m128 sh = _mm_shuffle_ps(sq, sq, 0x99);
    sq = _mm_add_ss(sq, sh);
    sh = _mm_shuffle_ps(sh, sh, 0x55);
    sq = _mm_add_ss(sq, sh);
    __m128 zero = _mm_setzero_ps();
    sq = _mm_shuffle_ps(sq, sq, 0);
    __m128 len = _mm_sqrt_ps(sq);
    __m128 inv = _mm_div_ps(v, len);
    __m128 nz1 = _mm_cmpneq_ps(len, zero);
    __m128 nz2 = _mm_cmpneq_ps(DirectX_g_XMInfinity, len);
    __m128 result = _mm_and_ps(_mm_and_ps(inv, nz1), nz2);
    _mm_store_ps(&ret->m0, result);
    float dist = aDistanceBehind > 4e+02f ? aDistanceBehind : 4e+02f;
    dist = -dist;
    __m128 cur = _mm_load_ps(&ret->m0);
    __m128 factor = _mm_set1_ps(dist);
    _mm_store_ps(&ret->m0, _mm_mul_ps(cur, factor));
    return ret;
}
}   // namespace ns_MakeRearOffsetVector

// @f4 0x140838be0
namespace ns_BGSProcedureCompanionUtils_lambda_e325187f_operator_call {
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

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool BGSProcedureCompanionUtils_lambda_e325187f_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_BGSProcedureCompanionUtils_lambda_e325187f_operator_call

// @f4 0x140838c60
namespace ns_BGSProcedureCompanionUtils_lambda_cec8cd2a_operator_call {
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

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool BGSProcedureCompanionUtils_lambda_cec8cd2a_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_BGSProcedureCompanionUtils_lambda_cec8cd2a_operator_call

// @f4 0x140838cf0
namespace ns_BGSProcedureCompanionUtils_lambda_fdd74dab_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSProcedureCompanionUtils_lambda_fdd74dab_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_BGSProcedureCompanionUtils_lambda_fdd74dab_operator_call

// @f4 0x140838d10
namespace ns_BGSProcedureCompanionUtils_lambda_fdd74dab_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSProcedureCompanionUtils_lambda_fdd74dab_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}
}   // namespace ns_BGSProcedureCompanionUtils_lambda_fdd74dab_helper_func_cdecl

// @f4 0x140838d60
namespace ns_BGSProcedureCompanionUtils_lambda_7c8174b0_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool BGSProcedureCompanionUtils_lambda_7c8174b0_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_BGSProcedureCompanionUtils_lambda_7c8174b0_operator_call

// @f4 0x140838db0
namespace ns_BGSProcedureCompanionUtils_lambda_7c8174b0_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProcedureCompanionUtils_lambda_7c8174b0_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSProcedureCompanionUtils_lambda_7c8174b0_helper_func_cdecl

// @f4 0x140838e50
namespace ns_ProcessLists_ForHighProcessArray_Pathing_AddAvoidNodesForActorFunctor {
extern "C" bool Pathing_AddAvoidNodesForActorFunctor_operator_call(void* self, uint32_t* value);

struct Cls {
    uint8_t unk00[0x40];
    uint32_t* data;
    uint8_t unk48[0x8];
    uint32_t count;
};

extern "C" void ProcessLists_ForHighProcessArray_Pathing_AddAvoidNodesForActorFunctor(Cls* self, void* arg)
{
    uint32_t i = 0;
    bool ok = true;
    if (self->count > 0) {
        do {
            if (!ok) {
                break;
            }
            uint32_t value = self->data[i];
            ok = Pathing_AddAvoidNodesForActorFunctor_operator_call(arg, &value);
            ++i;
        } while (i < self->count);
    }
}
}   // namespace ns_ProcessLists_ForHighProcessArray_Pathing_AddAvoidNodesForActorFunctor

// @f4 0x142a6e690
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureCompanionUtils {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureCompanionUtils();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureCompanionUtils() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureCompanionUtils);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureCompanionUtils

// @f4 0x142a6e6c0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSProcedureCompanionUtils {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSProcedureCompanionUtils()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSProcedureCompanionUtils

// @f4 0x142a6e6d0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureCompanionUtils {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureCompanionUtils();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureCompanionUtils()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureCompanionUtils);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureCompanionUtils

// @f4 0x142a6e6e0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureCompanionUtils {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureCompanionUtils();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureCompanionUtils()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureCompanionUtils);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureCompanionUtils

// @f4 0x142a6e6f0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureCompanionUtils {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureCompanionUtils();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureCompanionUtils()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureCompanionUtils);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureCompanionUtils

// @f4 0x142a6e700
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureCompanionUtils {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureCompanionUtils();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureCompanionUtils()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureCompanionUtils);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureCompanionUtils

// @f4 0x142a6e710
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureCompanionUtils {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureCompanionUtils();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureCompanionUtils()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureCompanionUtils);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureCompanionUtils

// @f4 0x142a6e720
namespace ns_init_DEG_15_BGSProcedureCompanionUtils {
extern float DEG_1_BGSProcedureCompanionUtils;
extern float DEG_15_BGSProcedureCompanionUtils;

// Derives one global setting from another at startup.
void init_DEG_15_BGSProcedureCompanionUtils()
{
    DEG_15_BGSProcedureCompanionUtils = DEG_1_BGSProcedureCompanionUtils * 15.0f;
}
}   // namespace ns_init_DEG_15_BGSProcedureCompanionUtils

// @f4 0x142a6e740
namespace ns_init_DEG_1_BGSProcedureCompanionUtils {
extern float DEG_TO_RAD_BGSProcedureCompanionUtils;
extern float DEG_1_BGSProcedureCompanionUtils;

void init_DEG_1_BGSProcedureCompanionUtils()
{
    DEG_1_BGSProcedureCompanionUtils = DEG_TO_RAD_BGSProcedureCompanionUtils;
}
}   // namespace ns_init_DEG_1_BGSProcedureCompanionUtils

// @f4 0x142a6e760
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSProcedureCompanionUtils {
extern unsigned char EmptyIdentifierSC_BGSProcedureCompanionUtils[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSProcedureCompanionUtils()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSProcedureCompanionUtils, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSProcedureCompanionUtils

// @f4 0x142a6e830
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedureCompanionUtils {
extern float fHk2BSScaleSC_BGSProcedureCompanionUtils;
extern float fBS2HkScaleSC_BGSProcedureCompanionUtils;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSProcedureCompanionUtils()
{
    fBS2HkScaleSC_BGSProcedureCompanionUtils = 1.0f / fHk2BSScaleSC_BGSProcedureCompanionUtils;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedureCompanionUtils

// @f4 0x142a6e930
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureCompanionUtils {
extern float DEG_15_BGSProcedureCompanionUtils;
extern float fMaxAngleToConsiderForwardC_BGSProcedureCompanionUtils;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureCompanionUtils()
{
    fMaxAngleToConsiderForwardC_BGSProcedureCompanionUtils = DEG_15_BGSProcedureCompanionUtils;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureCompanionUtils

// @f4 0x142a6eaa0
namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedureCompanionUtils {
extern float DEG_1_BGSProcedureCompanionUtils;
extern float fSmallAngleS_BGSProcedureCompanionUtils;

void init_Movement_Constants_fSmallAngleS_BGSProcedureCompanionUtils()
{
    fSmallAngleS_BGSProcedureCompanionUtils = DEG_1_BGSProcedureCompanionUtils;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedureCompanionUtils

// @f4 0x142a6eac0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureCompanionUtils {
extern float DEG_1_BGSProcedureCompanionUtils;
extern float fSmallAngleSpeedS_BGSProcedureCompanionUtils;

void init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureCompanionUtils()
{
    fSmallAngleSpeedS_BGSProcedureCompanionUtils = DEG_1_BGSProcedureCompanionUtils;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureCompanionUtils

// @f4 0x142a6eae0
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcedureCompanionUtils {
extern float fBS2HkScaleSC_BGSProcedureCompanionUtils;
extern float vBS2HkScaleSC_BGSProcedureCompanionUtils;
extern float vBS2HkScaleSC_m128_f32_1_BGSProcedureCompanionUtils;
extern float vBS2HkScaleSC_m128_f32_2_BGSProcedureCompanionUtils;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_BGSProcedureCompanionUtils()
{
    vBS2HkScaleSC_BGSProcedureCompanionUtils = fBS2HkScaleSC_BGSProcedureCompanionUtils;
    vBS2HkScaleSC_m128_f32_1_BGSProcedureCompanionUtils = fBS2HkScaleSC_BGSProcedureCompanionUtils;
    vBS2HkScaleSC_m128_f32_2_BGSProcedureCompanionUtils = fBS2HkScaleSC_BGSProcedureCompanionUtils;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcedureCompanionUtils

// @f4 0x142a6eb10
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSProcedureCompanionUtils {
extern float fHk2BSScaleSC_BGSProcedureCompanionUtils;
extern float vHk2BSScaleSC_BGSProcedureCompanionUtils;
extern float vHk2BSScaleSC_m128_f32_1_BGSProcedureCompanionUtils;
extern float vHk2BSScaleSC_m128_f32_2_BGSProcedureCompanionUtils;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_BGSProcedureCompanionUtils()
{
    vHk2BSScaleSC_BGSProcedureCompanionUtils = fHk2BSScaleSC_BGSProcedureCompanionUtils;
    vHk2BSScaleSC_m128_f32_1_BGSProcedureCompanionUtils = fHk2BSScaleSC_BGSProcedureCompanionUtils;
    vHk2BSScaleSC_m128_f32_2_BGSProcedureCompanionUtils = fHk2BSScaleSC_BGSProcedureCompanionUtils;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSProcedureCompanionUtils

// @f4 0x142bc3750
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureCompanionUtils {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureCompanionUtils()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureCompanionUtils

// @f4 0x142bc37b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureCompanionUtils {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureCompanionUtils()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureCompanionUtils

// @f4 0x142bc37c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureCompanionUtils {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureCompanionUtils()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureCompanionUtils

// @f4 0x142bc37d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureCompanionUtils {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureCompanionUtils()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureCompanionUtils

// @f4 0x142bc37e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureCompanionUtils {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureCompanionUtils()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureCompanionUtils

// @f4 0x142bc37f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureCompanionUtils {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureCompanionUtils()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureCompanionUtils
