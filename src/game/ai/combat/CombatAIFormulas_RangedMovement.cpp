// Functions of game/ai/combat/CombatAIFormulas_RangedMovement in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x1412411d0
namespace ns_CombatAIFormulas_RangedMovement_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool CombatAIFormulas_RangedMovement_lambda_3917b636_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_CombatAIFormulas_RangedMovement_lambda_3917b636_operator_call

// @f4 0x141241220
namespace ns_CombatAIFormulas_RangedMovement_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatAIFormulas_RangedMovement_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_CombatAIFormulas_RangedMovement_lambda_4b841932_operator_call

// @f4 0x141241270
namespace ns_CombatAIFormulas_CalcRangedMovementWaitTime {
extern "C" void* Actor_GetCombatStyle();
extern "C" float CombatAIFormulas_Interpolate(float a, float b, float c);
extern "C" void BSRandom_Float(float a, float b);
extern "C" float fCombatRangedMovementMinWaitTimeMax_uValue_str;
extern "C" float fCombatRangedMovementMinWaitTimeMin_uValue_str;
extern "C" float fCombatRangedMovementMaxWaitTimeMax_uValue_str;
extern "C" float fCombatRangedMovementMaxWaitTimeMin_uValue_str;

struct Cls {
    uint8_t unk00[0xb4];
    float unk_b4;
};

extern "C" void CombatAIFormulas_CalcRangedMovementWaitTime()
{
    Cls* obj = static_cast<Cls*>(Actor_GetCombatStyle());
    float a = CombatAIFormulas_Interpolate(obj->unk_b4, fCombatRangedMovementMinWaitTimeMin_uValue_str, fCombatRangedMovementMinWaitTimeMax_uValue_str);
    float b = CombatAIFormulas_Interpolate(obj->unk_b4, fCombatRangedMovementMaxWaitTimeMin_uValue_str, fCombatRangedMovementMaxWaitTimeMax_uValue_str);
    BSRandom_Float(a, b);
}
}   // namespace ns_CombatAIFormulas_CalcRangedMovementWaitTime

// @f4 0x1412412e0
namespace ns_CombatAIFormulas_CalcStrafeDistance {
extern "C" float fCombatStrafeDistanceMax_uValue_str;
extern "C" float fCombatStrafeDistanceMin_uValue_str;
extern "C" float fCombatStrafeMinDistanceRadiusMult_uValue_str;
extern "C" float BSRandom_Float(float a, float b);
extern "C" float Actor_GetRadius(void* self);

extern "C" float CombatAIFormulas_CalcStrafeDistance(void* self)
{
    float xmm7 = BSRandom_Float(fCombatStrafeDistanceMin_uValue_str, fCombatStrafeDistanceMax_uValue_str);
    float xmm6 = fCombatStrafeMinDistanceRadiusMult_uValue_str;
    float xmm0 = Actor_GetRadius(self);
    xmm0 = xmm0 * xmm6;
    if (xmm7 > xmm0) {
        xmm0 = xmm7;
    }
    return xmm0;
}
}   // namespace ns_CombatAIFormulas_CalcStrafeDistance

// @f4 0x141241340
namespace ns_CombatAIFormulas_CalcStrafeChance {
extern float DEG_90_CombatAIFormulas_RangedMovement;
extern float DEG_1_CombatAIFormulas_RangedMovement;
extern float fCombatStrafeChanceMax_uValue_str;
extern float fCombatStrafeChanceMin_uValue_str;
extern float fCombatStrafeChanceTargetAimCone_uValue_str;
extern float fCombatStrafeChanceTargetAimBonus_uValue_str;

float LerpByFactor(float t, float a, float b);

struct Stats
{
    char pad00[0xa8];
    float value;                // 0xa8
};

struct Target;

struct Subsystem
{
    char pad00[0x128];
    char field128[0x10];        // 0x128
};

struct Owner
{
    char pad00[0xd0];
    char position[0x10];        // 0xd0
    char pad_e0[0x128 - 0xe0];
    char field128[0x10];        // 0x128

    float CombatAIFormulas_CalcStrafeChance(Target* target);
};

bool IMovementState_CanStrafe(void* field) throw();
bool Actor_GetMaximumAimHeadingAngles(Owner* owner, float* a, float* b) throw();
Stats* Actor_GetCombatStyle(Owner* owner) throw();
bool Actor_IsPointInAimCone(Target* target, void* position, float radius) throw();

float Owner::CombatAIFormulas_CalcStrafeChance(Target* target)
{
    float a = 0.0f;
    float b = 0.0f;
    float result = 0.0f;
    if (IMovementState_CanStrafe(&field128) || (Actor_GetMaximumAimHeadingAngles(this, &a, &b) && a >= DEG_90_CombatAIFormulas_RangedMovement && b >= DEG_90_CombatAIFormulas_RangedMovement))
    {
        result = LerpByFactor(Actor_GetCombatStyle(this)->value, fCombatStrafeChanceMin_uValue_str, fCombatStrafeChanceMax_uValue_str);
        if (Actor_IsPointInAimCone(target, position, DEG_1_CombatAIFormulas_RangedMovement * fCombatStrafeChanceTargetAimCone_uValue_str))
            result += fCombatStrafeChanceTargetAimBonus_uValue_str;
    }
    return result;
}
}   // namespace ns_CombatAIFormulas_CalcStrafeChance

// @f4 0x141241430
namespace ns_CombatAIFormulas_CalcStrafeDelayTime {
char* Actor_GetCombatStyle(void* object);
float CombatAIFormulas_Interpolate(float value, float low, float high);
extern float fCombatStrafeDelayTimeMax_uValue_str;
extern float fCombatStrafeDelayTimeMin_uValue_str;

// src: reasoned name (passes the float at offset 0xA8 of the object Actor_GetCombatStyle returns, with the two global limits
// fCombatStrafeDelayTimeMax_uValue_str and fCombatStrafeDelayTimeMin_uValue_str, on to CombatAIFormulas_Interpolate).
float CombatAIFormulas_CalcStrafeDelayTime(void* object)
{
    return CombatAIFormulas_Interpolate(*reinterpret_cast<float*>(Actor_GetCombatStyle(object) + 0xA8), fCombatStrafeDelayTimeMax_uValue_str, fCombatStrafeDelayTimeMin_uValue_str);
}
}   // namespace ns_CombatAIFormulas_CalcStrafeDelayTime

// @f4 0x141241460
namespace ns_CombatAIFormulas_CalcAdjustRangeChance {
char* Actor_GetCombatStyle(void* object);
float CombatAIFormulas_Interpolate(float value, float low, float high);
extern float fCombatAdjustRangeChanceMin_uValue_str;
extern float fCombatAdjustRangeChanceMax_uValue_str;

// src: reasoned name (passes the float at offset 0xAC of the object Actor_GetCombatStyle returns, with the two global limits
// fCombatAdjustRangeChanceMin_uValue_str and fCombatAdjustRangeChanceMax_uValue_str, on to CombatAIFormulas_Interpolate).
float CombatAIFormulas_CalcAdjustRangeChance(void* object)
{
    return CombatAIFormulas_Interpolate(*reinterpret_cast<float*>(Actor_GetCombatStyle(object) + 0xAC), fCombatAdjustRangeChanceMin_uValue_str, fCombatAdjustRangeChanceMax_uValue_str);
}
}   // namespace ns_CombatAIFormulas_CalcAdjustRangeChance

// @f4 0x141241490
namespace ns_CombatAIFormulas_CalcAdjustRangeDelayTime {
char* Actor_GetCombatStyle(void* object);
float CombatAIFormulas_Interpolate(float value, float low, float high);
extern float fCombatAdjustRangeDelayTimeMax_uValue_str;
extern float fCombatAdjustRangeDelayTimeMin_uValue_str;

// src: reasoned name (passes the float at offset 0xAC of the object Actor_GetCombatStyle returns, with the two global limits
// fCombatAdjustRangeDelayTimeMax_uValue_str and fCombatAdjustRangeDelayTimeMin_uValue_str, on to CombatAIFormulas_Interpolate).
float CombatAIFormulas_CalcAdjustRangeDelayTime(void* object)
{
    return CombatAIFormulas_Interpolate(*reinterpret_cast<float*>(Actor_GetCombatStyle(object) + 0xAC), fCombatAdjustRangeDelayTimeMax_uValue_str, fCombatAdjustRangeDelayTimeMin_uValue_str);
}
}   // namespace ns_CombatAIFormulas_CalcAdjustRangeDelayTime

// @f4 0x1412414c0
namespace ns_CombatAIFormulas_CalcCrouchChance {
extern "C" void* Actor_GetCombatStyle(void* self);
extern "C" float fCombatCrouchChanceMax_uValue_str;
extern "C" float fCombatCrouchChanceMin_uValue_str;
extern "C" float fCombatCrouchSneakBonus_uValue_str;
extern "C" float real_3f800000;

extern "C" float CombatAIFormulas_Interpolate(float, float, float);

struct Cls {
    uint8_t unk00[0x134];
    uint32_t flags;
};

extern "C" float CombatAIFormulas_CalcCrouchChance(Cls* self)
{
    void* rax = Actor_GetCombatStyle(self);
    float f = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(rax) + 0xb0);
    float lerped = CombatAIFormulas_Interpolate(f, fCombatCrouchChanceMin_uValue_str, fCombatCrouchChanceMax_uValue_str);
    if ((self->flags & 0x3800U) == 0x800U) {
        return fCombatCrouchSneakBonus_uValue_str * lerped;
    }
    return real_3f800000 * lerped;
}
}   // namespace ns_CombatAIFormulas_CalcCrouchChance

// @f4 0x141241530
namespace ns_CombatAIFormulas_CalcCrouchTime {
extern "C" {
    void* Actor_GetCombatStyle();
    float CombatAIFormulas_Interpolate(float a, float b, float c);
    float BSRandom_Float(float a, float b);
}

extern "C" float fCombatCrouchTimeMax_uValue_str;
extern "C" float fCombatCrouchTimeMin_uValue_str;

struct Actor_GetCombatStyle_Result {
    uint8_t unk00[0xb0];
    float val;
};

float CombatAIFormulas_CalcCrouchTime() {
    Actor_GetCombatStyle_Result* res = static_cast<Actor_GetCombatStyle_Result*>(Actor_GetCombatStyle());
    float lerp_res = CombatAIFormulas_Interpolate(res->val, fCombatCrouchTimeMin_uValue_str, fCombatCrouchTimeMax_uValue_str);
    return BSRandom_Float(fCombatCrouchTimeMin_uValue_str, lerp_res);
}
}   // namespace ns_CombatAIFormulas_CalcCrouchTime

// @f4 0x141241830
namespace ns_CombatAIFormulas_CalcOptimalMaxRange {
struct Pair {
    Pair() : first(0.0f), second(0.0f) {}
    float first;
    float second;
};
void CombatAIFormulas_CalcOptimalRanges(void* a, void* b, Pair* out);

float CombatAIFormulas_CalcOptimalMaxRange(void* a, void* b)
{
    Pair pair;
    CombatAIFormulas_CalcOptimalRanges(a, b, &pair);
    return pair.second;
}
}   // namespace ns_CombatAIFormulas_CalcOptimalMaxRange

// @f4 0x141241860
namespace ns_CombatAIFormulas_CalcFindAttackLocationSearchDistance {
extern "C" float CombatAIFormulas_CalcOffensiveMultOffset();
extern "C" void CombatAIFormulas_Interpolate_3(float, float, float, float);

extern float fCombatFindAttackLocationSearchDistanceMin_uValue_str;
extern float fCombatFindAttackLocationSearchDistanceMid_uValue_str;
extern float fCombatFindAttackLocationSearchDistanceMax_uValue_str;

void CombatAIFormulas_CalcFindAttackLocationSearchDistance()
{
    CombatAIFormulas_Interpolate_3(CombatAIFormulas_CalcOffensiveMultOffset(), fCombatFindAttackLocationSearchDistanceMin_uValue_str, fCombatFindAttackLocationSearchDistanceMid_uValue_str, fCombatFindAttackLocationSearchDistanceMax_uValue_str);
}
}   // namespace ns_CombatAIFormulas_CalcFindAttackLocationSearchDistance

// @f4 0x1412418a0
namespace ns_CombatAIFormulas_RangedMovement_lambda_5395fde5_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool CombatAIFormulas_RangedMovement_lambda_5395fde5_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_CombatAIFormulas_RangedMovement_lambda_5395fde5_operator_call

// @f4 0x141241920
namespace ns_CombatAIFormulas_RangedMovement_lambda_d4dae276_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool CombatAIFormulas_RangedMovement_lambda_d4dae276_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_CombatAIFormulas_RangedMovement_lambda_d4dae276_operator_call

// @f4 0x1412419b0
namespace ns_CombatAIFormulas_RangedMovement_lambda_81ede71d_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool CombatAIFormulas_RangedMovement_lambda_81ede71d_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_CombatAIFormulas_RangedMovement_lambda_81ede71d_operator_call

// @f4 0x1412419d0
namespace ns_CombatAIFormulas_RangedMovement_lambda_81ede71d_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool CombatAIFormulas_RangedMovement_lambda_81ede71d_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_CombatAIFormulas_RangedMovement_lambda_81ede71d_helper_func_cdecl

// @f4 0x141241a20
namespace ns_CombatAIFormulas_RangedMovement_lambda_3de0ea8d_operator_call {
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
bool CombatAIFormulas_RangedMovement_lambda_3de0ea8d_operator_call(void* context, Entry** item)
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
}   // namespace ns_CombatAIFormulas_RangedMovement_lambda_3de0ea8d_operator_call

// @f4 0x141241a70
namespace ns_CombatAIFormulas_RangedMovement_lambda_3de0ea8d_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatAIFormulas_RangedMovement_lambda_3de0ea8d_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_CombatAIFormulas_RangedMovement_lambda_3de0ea8d_helper_func_cdecl

// @f4 0x142ac2490
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAIFormulas_RangedMovement {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAIFormulas_RangedMovement();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAIFormulas_RangedMovement() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAIFormulas_RangedMovement);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAIFormulas_RangedMovement

// @f4 0x142ac24c0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatAIFormulas_RangedMovement {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatAIFormulas_RangedMovement()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatAIFormulas_RangedMovement

// @f4 0x142ac24d0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAIFormulas_RangedMovement {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAIFormulas_RangedMovement();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAIFormulas_RangedMovement()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAIFormulas_RangedMovement);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAIFormulas_RangedMovement

// @f4 0x142ac24e0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatAIFormulas_RangedMovement {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatAIFormulas_RangedMovement();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatAIFormulas_RangedMovement()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatAIFormulas_RangedMovement);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatAIFormulas_RangedMovement

// @f4 0x142ac24f0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAIFormulas_RangedMovement {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAIFormulas_RangedMovement();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAIFormulas_RangedMovement()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAIFormulas_RangedMovement);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAIFormulas_RangedMovement

// @f4 0x142ac2500
namespace ns_init_DEG_15_CombatAIFormulas_RangedMovement {
extern float DEG_1_CombatAIFormulas_RangedMovement;
extern float real_41700000;
extern float DEG_15_CombatAIFormulas_RangedMovement;

void init_DEG_15_CombatAIFormulas_RangedMovement()
{
	DEG_15_CombatAIFormulas_RangedMovement = real_41700000 * DEG_1_CombatAIFormulas_RangedMovement;
}
}   // namespace ns_init_DEG_15_CombatAIFormulas_RangedMovement

// @f4 0x142ac2520
namespace ns_init_DEG_1_CombatAIFormulas_RangedMovement {
extern float DEG_TO_RAD_CombatAIFormulas_RangedMovement;
extern float DEG_1_CombatAIFormulas_RangedMovement;

void init_DEG_1_CombatAIFormulas_RangedMovement()
{
    DEG_1_CombatAIFormulas_RangedMovement = DEG_TO_RAD_CombatAIFormulas_RangedMovement;
}
}   // namespace ns_init_DEG_1_CombatAIFormulas_RangedMovement

// @f4 0x142ac2540
namespace ns_init_DEG_90_CombatAIFormulas_RangedMovement {
extern float DEG_1_CombatAIFormulas_RangedMovement;
extern float real_42b40000;
extern float DEG_90_CombatAIFormulas_RangedMovement;

void init_DEG_90_CombatAIFormulas_RangedMovement()
{
	DEG_90_CombatAIFormulas_RangedMovement = real_42b40000 * DEG_1_CombatAIFormulas_RangedMovement;
}
}   // namespace ns_init_DEG_90_CombatAIFormulas_RangedMovement

// @f4 0x142ac2560
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatAIFormulas_RangedMovement {
extern unsigned char EmptyIdentifierSC_CombatAIFormulas_RangedMovement[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatAIFormulas_RangedMovement()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatAIFormulas_RangedMovement, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatAIFormulas_RangedMovement

// @f4 0x142ac2570
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatAIFormulas_RangedMovement {
extern float fHk2BSScaleSC_CombatAIFormulas_RangedMovement;
extern float fBS2HkScaleSC_CombatAIFormulas_RangedMovement;

float init_bhkConvert_fBS2HkScaleSC_CombatAIFormulas_RangedMovement()
{
    fBS2HkScaleSC_CombatAIFormulas_RangedMovement = 1.0f / fHk2BSScaleSC_CombatAIFormulas_RangedMovement;
    return 1.0f / fHk2BSScaleSC_CombatAIFormulas_RangedMovement;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatAIFormulas_RangedMovement

// @f4 0x142ac2590
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatAIFormulas_RangedMovement {
extern float DEG_15_CombatAIFormulas_RangedMovement;
extern float fMaxAngleToConsiderForwardC_CombatAIFormulas_RangedMovement;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatAIFormulas_RangedMovement()
{
    fMaxAngleToConsiderForwardC_CombatAIFormulas_RangedMovement = DEG_15_CombatAIFormulas_RangedMovement;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatAIFormulas_RangedMovement

// @f4 0x142ac25b0
namespace ns_init_Movement_Constants_fSmallAngleS_CombatAIFormulas_RangedMovement {
extern float DEG_1_CombatAIFormulas_RangedMovement;
extern float fSmallAngleS_CombatAIFormulas_RangedMovement;

void init_Movement_Constants_fSmallAngleS_CombatAIFormulas_RangedMovement()
{
    fSmallAngleS_CombatAIFormulas_RangedMovement = DEG_1_CombatAIFormulas_RangedMovement;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatAIFormulas_RangedMovement

// @f4 0x142ac25d0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatAIFormulas_RangedMovement {
extern float DEG_1_CombatAIFormulas_RangedMovement;
extern float fSmallAngleSpeedS_CombatAIFormulas_RangedMovement;

void init_Movement_Constants_fSmallAngleSpeedS_CombatAIFormulas_RangedMovement()
{
    fSmallAngleSpeedS_CombatAIFormulas_RangedMovement = DEG_1_CombatAIFormulas_RangedMovement;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatAIFormulas_RangedMovement

// @f4 0x142ac25f0
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatAIFormulas_RangedMovement {
extern float fBS2HkScaleSC_CombatAIFormulas_RangedMovement;
extern float vBS2HkScaleSC_CombatAIFormulas_RangedMovement;
extern float vBS2HkScaleSC_m128_f32_1_CombatAIFormulas_RangedMovement;
extern float vBS2HkScaleSC_m128_f32_2_CombatAIFormulas_RangedMovement;

void init_bhkConvert_vBS2HkScaleSC_CombatAIFormulas_RangedMovement()
{
	vBS2HkScaleSC_CombatAIFormulas_RangedMovement = fBS2HkScaleSC_CombatAIFormulas_RangedMovement;
	vBS2HkScaleSC_m128_f32_1_CombatAIFormulas_RangedMovement = fBS2HkScaleSC_CombatAIFormulas_RangedMovement;
	vBS2HkScaleSC_m128_f32_2_CombatAIFormulas_RangedMovement = fBS2HkScaleSC_CombatAIFormulas_RangedMovement;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatAIFormulas_RangedMovement

// @f4 0x142ac2620
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatAIFormulas_RangedMovement {
extern float fHk2BSScaleSC_CombatAIFormulas_RangedMovement;
extern float vHk2BSScaleSC_CombatAIFormulas_RangedMovement;
extern float vHk2BSScaleSC_m128_f32_1_CombatAIFormulas_RangedMovement;
extern float vHk2BSScaleSC_m128_f32_2_CombatAIFormulas_RangedMovement;

void init_bhkConvert_vHk2BSScaleSC_CombatAIFormulas_RangedMovement()
{
	vHk2BSScaleSC_CombatAIFormulas_RangedMovement = fHk2BSScaleSC_CombatAIFormulas_RangedMovement;
	vHk2BSScaleSC_m128_f32_1_CombatAIFormulas_RangedMovement = fHk2BSScaleSC_CombatAIFormulas_RangedMovement;
	vHk2BSScaleSC_m128_f32_2_CombatAIFormulas_RangedMovement = fHk2BSScaleSC_CombatAIFormulas_RangedMovement;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatAIFormulas_RangedMovement

// @f4 0x142bee3c0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAIFormulas_RangedMovement {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAIFormulas_RangedMovement

// @f4 0x142bee420
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAIFormulas_RangedMovement {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAIFormulas_RangedMovement()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAIFormulas_RangedMovement

// @f4 0x142bee430
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatAIFormulas_RangedMovement {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatAIFormulas_RangedMovement()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatAIFormulas_RangedMovement

// @f4 0x142bee440
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAIFormulas_RangedMovement {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAIFormulas_RangedMovement()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAIFormulas_RangedMovement
