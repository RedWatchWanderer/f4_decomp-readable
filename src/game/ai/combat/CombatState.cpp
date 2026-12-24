// Functions of game/ai/combat/CombatState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <float.h>
#include "BSTArray.h"
#include "Setting.h"
#include "NiPoint3.h"
#include <new>
#include "BSScrapArray.h"

// @f4 0x14108c3d0
namespace ns_CombatState_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool CombatState_lambda_3917b636_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_CombatState_lambda_3917b636_operator_call

// @f4 0x14108c420
namespace ns_CombatState_lambda_4b841932_operator_call {
// A resource record held by pointer in the database.
struct ResEntry {
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    volatile unsigned int flags0c;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* database, ResEntry* entry);

// When the record's 3-bit kind (bits 28-30 of flags0c) is 1 or 2, notify the
// database section at offset 0x100. Always reports success.
bool CombatState_lambda_4b841932_operator_call(void* unused, ResEntry** entryPtr)
{
    ResEntry* entry = *entryPtr;
    void* database = BSTSingletonSDMBase_pinstanceS_BSModelDB;

    unsigned int kind = entry->flags0c & 0x70000000u;
    if (kind == 0x10000000u || kind == 0x20000000u) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB((char*)database + 0x100, entry);
        (void)entry->flags0c;
    }
    return true;
}
}   // namespace ns_CombatState_lambda_4b841932_operator_call

// @f4 0x14108c4e0
namespace ns_UnreachableLocation_SaveGame {
void BGSWorldLocation_SaveGame(void*, void*);
void AITimeStamp_SaveGame(void*, void*);

void UnreachableLocation_SaveGame(void* apArg1, void* apArg2)
{
    BGSWorldLocation_SaveGame(apArg1, apArg2);
    AITimeStamp_SaveGame((uint8_t*)apArg1 + 0x18, apArg2);
}
}   // namespace ns_UnreachableLocation_SaveGame

// @f4 0x14108c520
namespace ns_UnreachableLocation_LoadGame {
void BGSWorldLocation_LoadGame(void*, void*);
void AITimeStamp_LoadGame(void*, void*);

void UnreachableLocation_LoadGame(void* apArg1, void* apArg2)
{
    BGSWorldLocation_LoadGame(apArg1, apArg2);
    AITimeStamp_LoadGame((uint8_t*)apArg1 + 0x18, apArg2);
}
}   // namespace ns_UnreachableLocation_LoadGame

// @f4 0x14108c630
namespace ns_CombatUnreachableTarget_LoadGame {
uint64_t BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(uint64_t, uint64_t);
class DispatchInterface_21 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t BGSLoadGameBuffer_LoadDataEndian(uint64_t, uint64_t, uint32_t, uint32_t);
class DispatchInterface_4f {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t AITimeStamp_LoadGame(uint64_t, uint64_t);
uint64_t BGSWorldLocation_LoadGame(uint64_t, uint64_t);

uint64_t CombatUnreachableTarget_LoadGame(uint64_t arg1, uint64_t arg2)
{
    BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(arg2, arg1);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface_21*>(arg2)->Invoke();
    if (static_cast<uint8_t>(callResult2) < 8) {
        const uint64_t callResult3 = BGSLoadGameBuffer_LoadDataEndian(arg2, arg1 + 0x20, 4, 4);
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg2);
        const uint64_t callResult4 = reinterpret_cast<DispatchInterface_4f*>(arg2)->Invoke();
        if (static_cast<uint8_t>(callResult4) < 8) {
            return callResult4;
        }
        const uint64_t callResult5 = AITimeStamp_LoadGame(arg1 + 0x24, arg2);
        return callResult5;
    }
    const uint64_t callResult3 = BGSWorldLocation_LoadGame(arg1 + 0x8, arg2);
    const uint64_t callResult4 = BGSLoadGameBuffer_LoadDataEndian(arg2, arg1 + 0x20, 4, 4);
    const uint64_t callResult5 = reinterpret_cast<DispatchInterface_4f*>(arg2)->Invoke();
    if (static_cast<uint8_t>(callResult5) < 8) {
        return callResult5;
    }
    const uint64_t callResult6 = AITimeStamp_LoadGame(arg1 + 0x24, arg2);
    return callResult6;
}
}   // namespace ns_CombatUnreachableTarget_LoadGame

// @f4 0x14108c6b0
namespace ns_CombatState_ctor {
class CombatController;

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);  // BSTArrayHeapAllocator::BSTArrayHeapAllocator
extern void BSTArrayBase_ctor(BSTArrayBase* self);           // BSTArrayBase::BSTArrayBase

template <class T>
struct HeapArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    HeapArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
};

class NiPoint3 {
public:
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
    float x, y, z;
};
extern NiPoint3 NiPoint3_ZERO;
extern float AITimer_fTimer;

class AITimeStamp {
public:
    AITimeStamp() : fTime(-FLT_MAX) {}
    float fTime;
};

class AITimer {
public:
    AITimer() : fStartTime(-FLT_MAX), fTimer(-FLT_MAX) {}
    void Start(float afTimer)
    {
        fStartTime = AITimer_fTimer;
        fTimer = afTimer;
    }
    float fStartTime, fTimer;
};

namespace BSRandom {
float Float(float aMin, float aMax);
}

class CombatDialogueManager {
public:
    void SetDialogueTimer(CombatController* apCombatController, int aiDialogueType, int aiDialogueTopic, bool abResult, float afTime) const;
};
extern CombatDialogueManager* BSTSingletonSDMBase_pinstanceS_CombatDialogueManager;

extern SettingT<GameSettingCollection> fCombatConfidenceModifierMin;
extern SettingT<GameSettingCollection> fCombatConfidenceModifierMax;

enum ACTOR_LOS_LOCATION { ACTOR_LOS_LOCATION_NONE = 0 };
class CombatUnreachableTarget;
class CombatThreat;
class UnreachableLocation;

class CombatState {
public:
    CombatState(CombatController* apCombatController);

    HeapArray<CombatUnreachableTarget> UnreachableTargetArray;
    CombatController* pCombatController;
    bool bTargetDetected;
    bool bTargetLost;
    bool bTargetKnown;
    bool bTargetSuspected;
    bool bTargetInvestigated;
    bool bTargetConfirmed;
    bool bTargetLOS;
    bool bTarget360LOS;
    bool bTargetObstructed;
    ACTOR_LOS_LOCATION eTargetLOSLocation;
    NiPoint3 TargetLastSeenLocation;
    NiPoint3 TargetLastVisibleLocation;
    AITimeStamp fTargetLastSeenTimeStamp;
    AITimeStamp fTargetLastDetectedTimeStamp;
    AITimeStamp fTargetLastObstructedTimeStamp;
    float fTargetVisibility;
    AITimeStamp fLastAttackTimeStamp;
    AITimeStamp fLastAttackedTimeStamp;
    AITimeStamp fLastDamagedTimeStamp;
    AITimeStamp fLastIncapacitatedTimeStamp;
    AITimeStamp fPathStartedTimeStamp;
    bool bInitializing;
    bool bFleeing;
    unsigned char cStartingConfidence;
    unsigned char cCurrentConfidence;
    float fThreatRatio;
    float fConfidenceModifier;
    float fContinuousDamageTaken;
    float fThreatScore;
    HeapArray<CombatThreat*> AnticipatedThreatArray;
    HeapArray<UnreachableLocation> UnreachableLocations;
    AITimer ThreatRatioUpdateTimer;
    AITimer ThreatUpdateTimer;
};

// src: PC_PDB_2019 0x14108c6b0
CombatState::CombatState(CombatController* apCombatController)
    : pCombatController(apCombatController),
      bTargetDetected(false),
      bTargetLost(true),
      bTargetKnown(false),
      bTargetSuspected(false),
      bTargetInvestigated(false),
      bTargetConfirmed(false),
      bTargetLOS(false),
      bTarget360LOS(false),
      bTargetObstructed(true),
      eTargetLOSLocation(ACTOR_LOS_LOCATION_NONE),
      TargetLastSeenLocation(NiPoint3_ZERO),
      TargetLastVisibleLocation(NiPoint3_ZERO),
      fTargetVisibility(1.0f),
      bInitializing(false),
      bFleeing(false),
      cStartingConfidence(0),
      cCurrentConfidence(0),
      fThreatRatio(100.0f),
      fConfidenceModifier(0.0f),
      fContinuousDamageTaken(0.0f),
      fThreatScore(0.0f)
{
    fConfidenceModifier = BSRandom::Float(fCombatConfidenceModifierMin.uValue.f, fCombatConfidenceModifierMax.uValue.f);
    ThreatUpdateTimer.Start(0.1f);
    BSTSingletonSDMBase_pinstanceS_CombatDialogueManager->SetDialogueTimer(apCombatController, 3, 34, false, -1.0f);
}
}   // namespace ns_CombatState_ctor

// @f4 0x14108c860
namespace ns_CombatState_dtor {
void BSTArray_NiPointer_CombatThreat_BSTArrayHeapAllocator_dtor(uint64_t);
void BSTArrayBase_dtor(uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);
void BSTArrayHeapAllocator_dtor(uint64_t);

void CombatState_dtor(int64_t *arg1)
{
  if (arg1[0x13] != 0) {
    BSTArrayHeapAllocator_Deallocate((uint64_t)(arg1 + 0x13));
    *(uint32_t *)(arg1 + 0x15) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(arg1 + 0x15));
  BSTArrayHeapAllocator_dtor((uint64_t)(arg1 + 0x13));
  BSTArray_NiPointer_CombatThreat_BSTArrayHeapAllocator_dtor((uint64_t)(arg1 + 0x10));
  if (*arg1 != 0) {
    BSTArrayHeapAllocator_Deallocate((uint64_t)(arg1));
    *(uint32_t *)(arg1 + 2) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(arg1 + 2));
  BSTArrayHeapAllocator_dtor((uint64_t)(arg1));
  return;
}
}   // namespace ns_CombatState_dtor

// @f4 0x14108c8f0
namespace ns_CombatState_ChangeProcessLevel {
struct CombatState_ChangeProcessLevel_Array {
    void* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
};

void BSTArrayHeapAllocator_Deallocate(CombatState_ChangeProcessLevel_Array* array);

// Frees the array storage when requested and resets the element count.
void CombatState_ChangeProcessLevel(CombatState_ChangeProcessLevel_Array* array, int unused, int release)
{
    if (release) {
        if (array->data) {
            BSTArrayHeapAllocator_Deallocate(array);
            array->size = 0;
        }
    }
}
}   // namespace ns_CombatState_ChangeProcessLevel

// @f4 0x14108ccd0
namespace ns_CombatState_UpdateLow {
extern float AITimer_fTimer;
extern float fCombatThreatRatioUpdateTime_uValue_str;

struct Timer
{
    void CombatState_UpdateLow();
    void CombatState_UpdateThreatRatio();

    char pad00[0xb0];
    float time;         // 0xb0
    float interval;     // 0xb4
};

void Timer::CombatState_UpdateLow()
{
    if (AITimer_fTimer - time >= interval)
    {
        CombatState_UpdateThreatRatio();
        float nextInterval = fCombatThreatRatioUpdateTime_uValue_str;
        float now = AITimer_fTimer;
        time = now;
        interval = nextInterval;
    }
}
}   // namespace ns_CombatState_UpdateLow

// @f4 0x14108cd30
namespace ns_CombatState_StartedRangedAttack {
extern float AITimer_fTimer;
extern float fCombatDetectionDialogueLostAttackMinElapsedTime_uValue_str;

struct CombatTarget;
bool CombatController_IsSearching(CombatTarget* target);

struct CombatManager;
extern CombatManager* BSTSingletonSDMBase_pinstanceS_CombatDialogueManager;
void CombatDialogueManager_StartDialogue_CombatController(CombatManager* manager, CombatTarget* target, uint32_t type, uint32_t flags, bool force, float delay);

struct CombatAlarm {
    void CombatState_StartedRangedAttack();

    uint8_t unk00[0x18];
    CombatTarget* target;
    uint8_t unk20[0x38];
    uint32_t lastTime;
};

// Records the time and raises the alarm for a valid target.
void CombatAlarm::CombatState_StartedRangedAttack() {
    float now = AITimer_fTimer;
    lastTime = *reinterpret_cast<uint32_t*>(&now);
    if (CombatController_IsSearching(target)) {
        CombatDialogueManager_StartDialogue_CombatController(BSTSingletonSDMBase_pinstanceS_CombatDialogueManager, target, 5, 0x40, false, fCombatDetectionDialogueLostAttackMinElapsedTime_uValue_str);
    }
}
}   // namespace ns_CombatState_StartedRangedAttack

// @f4 0x14108cda0
namespace ns_CombatState_FiredProjectile {
struct FloatHolder {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    float value;
};

extern float AITimer_fTimer;

void CombatState_FiredProjectile(FloatHolder* holder)
{
    float temp = AITimer_fTimer;
    *(int*)&holder->value = (int)*(int*)&temp;
}
}   // namespace ns_CombatState_FiredProjectile

// @f4 0x14108cdc0
namespace ns_CombatState_ReloadingWeapon {
// Does nothing (an empty override or callback).
void CombatState_ReloadingWeapon()
{
}
}   // namespace ns_CombatState_ReloadingWeapon

// @f4 0x14108cdd0
namespace ns_CombatState_PerformedMeleeAttack {
struct FloatHolder {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    float value;
};

extern float AITimer_fTimer;

void CombatState_PerformedMeleeAttack(FloatHolder* holder)
{
    float temp = AITimer_fTimer;
    *(int*)&holder->value = (int)*(int*)&temp;
}
}   // namespace ns_CombatState_PerformedMeleeAttack

// @f4 0x14108cdf0
namespace ns_CombatState_DamagedByAttacker {
extern float AITimer_fTimer;
extern const float fCombatContinousDamageTime_uValue_str;

struct Obj {
    char pad[0x5c];
    float lastTime;
    float other;
    char pad2[0x78 - 0x64];
    float accum;
    void CombatState_DamagedByAttacker(float unused, float delta);
};

union Bits { float f; uint32_t u; };
void Obj::CombatState_DamagedByAttacker(float unused, float delta) {
    float t = AITimer_fTimer - lastTime;
    float base = t >= fCombatContinousDamageTime_uValue_str ? 0.0f : accum;
    accum = base + delta;
    lastTime = AITimer_fTimer;
    Bits b;
    b.f = delta > 0.0f ? AITimer_fTimer : other;
    *(uint32_t*)&other = b.u;
}
}   // namespace ns_CombatState_DamagedByAttacker

// @f4 0x14108ce60
namespace ns_CombatState_PreActivateReference {
// Does nothing (an empty override or callback).
void CombatState_PreActivateReference()
{
}
}   // namespace ns_CombatState_PreActivateReference

// @f4 0x14108ce70
namespace ns_CombatState_ActivatedReference {
extern float AITimer_fTimer;     // current AI time

class AITimeStamp
{
public:
    AITimeStamp() : fStamp(AITimer_fTimer) {}
    float fStamp;
};

class TESObjectREFR;
class DoorTeleportData;

template <class T1, class T2>
struct BSTTuple
{
    BSTTuple(const T1& a, const T2& b) : first(a), second(b) {}
    T1 first;
    T2 second;
};

template <class T>
class CombatBlackboardKey
{
public:
    int id;
};

class CombatBlackboard
{
public:
    template <class T>
    void Set(const CombatBlackboardKey<T>& key, const T& value) throw();
};

class CombatController
{
public:
    bool IsFleeing() const throw();     // IsFleeing
    char pad[0x58];
    CombatBlackboard* pBlackboard;      // 0x58
};

struct TESForm
{
    char pad00[0x1a];
    uint8_t formType;                   // 0x1a
};

class TESBoundObject;

class TESObjectREFR
{
public:
    DoorTeleportData* GetTeleport() const throw();    // GetTeleport
    char pad00[0xe0];
    TESForm* pBaseForm;       // 0xe0
};

typedef BSTTuple<TESObjectREFR*, AITimeStamp> RefStamp;
extern CombatBlackboardKey<RefStamp> LastFleeDoorKey;

class CombatState
{
public:
    void ActivatedReference(TESObjectREFR* apRef, TESBoundObject*, int, bool);

    char pad00[0x18];
    CombatController* pCombatController;    // 0x18
};

// src: PC_PDB_2019 0x14108ce70
void CombatState::ActivatedReference(TESObjectREFR* apRef, TESBoundObject*, int, bool)
{
    if (pCombatController->IsFleeing() && apRef->pBaseForm->formType == 0x20 && apRef->GetTeleport())
    {
        CombatBlackboard* bb = pCombatController->pBlackboard;
        bb->Set<RefStamp>(LastFleeDoorKey, RefStamp(apRef, AITimeStamp()));
    }
}
}   // namespace ns_CombatState_ActivatedReference

// @f4 0x14108cef0
namespace ns_CombatState_Disarmed {
extern float AITimer_fTimer;
extern float fCombatAcquireObjectDisarmedAcquireTime_uValue_str;

// src: symbol map
class AITimeStamp
{
public:
    AITimeStamp() : fTime(AITimer_fTimer) {}

    float fTime;
};

// src: symbol map
class AITimer
{
public:
    AITimer() : fStart(AITimer_fTimer), fDuration(fCombatAcquireObjectDisarmedAcquireTime_uValue_str) {}

    float fStart;
    float fDuration;
};

// src: symbol map
template <class T>
class CombatBlackboardKey;

class CombatBlackboard
{
public:
    template <class T>
    void Set(const CombatBlackboardKey<T>& aKey, const T& aValue);

    template <class T>
    void SetValue(const CombatBlackboardKey<T>& aKey, T aValue)
    {
        Set(aKey, aValue);
    }
};

extern CombatBlackboardKey<AITimeStamp> CombatDisarmedTimeStampKey;
extern CombatBlackboardKey<AITimer> AcquireObjectTimerKey;

class CombatController
{
public:
    CombatBlackboard* GetBlackboard() const { return pBlackboard; }

    char pad00[0x58];
    CombatBlackboard* pBlackboard;
};

// src: PC_PDB_2019 CombatState
class CombatState
{
public:
    void Disarmed();

    char pad00[0x18];
    CombatController* pCombatController;
};

// src: PC_PDB_2019 0x14108cef0
void CombatState::Disarmed()
{
    pCombatController->GetBlackboard()->SetValue(CombatDisarmedTimeStampKey, AITimeStamp());
    pCombatController->GetBlackboard()->Set(AcquireObjectTimerKey, AITimer());
}
}   // namespace ns_CombatState_Disarmed

// @f4 0x14108d250
namespace ns_CombatState_GetTargetLastVisibleLocation {
// src: PC_PDB_2019 0x14108d250
class NiPoint3 {
public:
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}

    float x;
    float y;
    float z;
};

// src: PC_PDB_2019
enum ACTOR_LOS_LOCATION : int;

class Actor;

// src: PC_PDB_2019 0x140023870
template <int IndexBits, int AgeShift>
class BSUntypedPointerHandle {
public:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& rhs) : handle(rhs.handle) {}

    Handle handle;
};

class HandleManager;

// src: modding community
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }

private:
    long refCount;
};

// src: reasoned name for the primary base preceding the handle reference base
class TESForm {
public:
    virtual ~TESForm();

private:
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

// src: modding community
class Actor : public TESForm, public BSHandleRefObject {
public:
    virtual void UnidentifiedSlot001();
    virtual void UnidentifiedSlot002();
    virtual void UnidentifiedSlot003();
    virtual void UnidentifiedSlot004();
    virtual void UnidentifiedSlot005();
    virtual void UnidentifiedSlot006();
    virtual void UnidentifiedSlot007();
    virtual void UnidentifiedSlot008();
    virtual void UnidentifiedSlot009();
    virtual void UnidentifiedSlot00A();
    virtual void UnidentifiedSlot00B();
    virtual void UnidentifiedSlot00C();
    virtual void UnidentifiedSlot00D();
    virtual void UnidentifiedSlot00E();
    virtual void UnidentifiedSlot00F();
    virtual void UnidentifiedSlot010();
    virtual void UnidentifiedSlot011();
    virtual void UnidentifiedSlot012();
    virtual void UnidentifiedSlot013();
    virtual void UnidentifiedSlot014();
    virtual void UnidentifiedSlot015();
    virtual void UnidentifiedSlot016();
    virtual void UnidentifiedSlot017();
    virtual void UnidentifiedSlot018();
    virtual void UnidentifiedSlot019();
    virtual void UnidentifiedSlot01A();
    virtual void UnidentifiedSlot01B();
    virtual void UnidentifiedSlot01C();
    virtual void UnidentifiedSlot01D();
    virtual void UnidentifiedSlot01E();
    virtual void UnidentifiedSlot01F();
    virtual void UnidentifiedSlot020();
    virtual void UnidentifiedSlot021();
    virtual void UnidentifiedSlot022();
    virtual void UnidentifiedSlot023();
    virtual void UnidentifiedSlot024();
    virtual void UnidentifiedSlot025();
    virtual void UnidentifiedSlot026();
    virtual void UnidentifiedSlot027();
    virtual void UnidentifiedSlot028();
    virtual void UnidentifiedSlot029();
    virtual void UnidentifiedSlot02A();
    virtual void UnidentifiedSlot02B();
    virtual void UnidentifiedSlot02C();
    virtual void UnidentifiedSlot02D();
    virtual void UnidentifiedSlot02E();
    virtual void UnidentifiedSlot02F();
    virtual void UnidentifiedSlot030();
    virtual void UnidentifiedSlot031();
    virtual void UnidentifiedSlot032();
    virtual void UnidentifiedSlot033();
    virtual void UnidentifiedSlot034();
    virtual void UnidentifiedSlot035();
    virtual void UnidentifiedSlot036();
    virtual void UnidentifiedSlot037();
    virtual void UnidentifiedSlot038();
    virtual void UnidentifiedSlot039();
    virtual void UnidentifiedSlot03A();
    virtual void UnidentifiedSlot03B();
    virtual void UnidentifiedSlot03C();
    virtual void UnidentifiedSlot03D();
    virtual void UnidentifiedSlot03E();
    virtual void UnidentifiedSlot03F();
    virtual void UnidentifiedSlot040();
    virtual void UnidentifiedSlot041();
    virtual void UnidentifiedSlot042();
    virtual void UnidentifiedSlot043();
    virtual void UnidentifiedSlot044();
    virtual void UnidentifiedSlot045();
    virtual void UnidentifiedSlot046();
    virtual void UnidentifiedSlot047();
    virtual void UnidentifiedSlot048();
    virtual void UnidentifiedSlot049();
    virtual void UnidentifiedSlot04A();
    virtual void UnidentifiedSlot04B();
    virtual void UnidentifiedSlot04C();
    virtual void UnidentifiedSlot04D();
    virtual void UnidentifiedSlot04E();
    virtual void UnidentifiedSlot04F();
    virtual void UnidentifiedSlot050();
    virtual void UnidentifiedSlot051();
    virtual void UnidentifiedSlot052();
    virtual void UnidentifiedSlot053();
    virtual void UnidentifiedSlot054();
    virtual void UnidentifiedSlot055();
    virtual void UnidentifiedSlot056();
    virtual void UnidentifiedSlot057();
    virtual void UnidentifiedSlot058();
    virtual void UnidentifiedSlot059();
    virtual void UnidentifiedSlot05A();
    virtual void UnidentifiedSlot05B();
    virtual void UnidentifiedSlot05C();
    virtual void UnidentifiedSlot05D();
    virtual void UnidentifiedSlot05E();
    virtual void UnidentifiedSlot05F();
    virtual void UnidentifiedSlot060();
    virtual void UnidentifiedSlot061();
    virtual void UnidentifiedSlot062();
    virtual void UnidentifiedSlot063();
    virtual void UnidentifiedSlot064();
    virtual void UnidentifiedSlot065();
    virtual void UnidentifiedSlot066();
    virtual void UnidentifiedSlot067();
    virtual void UnidentifiedSlot068();
    virtual void UnidentifiedSlot069();
    virtual void UnidentifiedSlot06A();
    virtual void UnidentifiedSlot06B();
    virtual void UnidentifiedSlot06C();
    virtual void UnidentifiedSlot06D();
    virtual void UnidentifiedSlot06E();
    virtual void UnidentifiedSlot06F();
    virtual void UnidentifiedSlot070();
    virtual void UnidentifiedSlot071();
    virtual void UnidentifiedSlot072();
    virtual void UnidentifiedSlot073();
    virtual void UnidentifiedSlot074();
    virtual void UnidentifiedSlot075();
    virtual void UnidentifiedSlot076();
    virtual void UnidentifiedSlot077();
    virtual void UnidentifiedSlot078();
    virtual void UnidentifiedSlot079();
    virtual void UnidentifiedSlot07A();
    virtual void UnidentifiedSlot07B();
    virtual void UnidentifiedSlot07C();
    virtual void UnidentifiedSlot07D();
    virtual void UnidentifiedSlot07E();
    virtual void UnidentifiedSlot07F();
    virtual void UnidentifiedSlot080();
    virtual void UnidentifiedSlot081();
    virtual void UnidentifiedSlot082();
    virtual void UnidentifiedSlot083();
    virtual void UnidentifiedSlot084();
    virtual void UnidentifiedSlot085();
    virtual void UnidentifiedSlot086();
    virtual void UnidentifiedSlot087();
    virtual void UnidentifiedSlot088();
    virtual void UnidentifiedSlot089();
    virtual void UnidentifiedSlot08A();
    virtual void UnidentifiedSlot08B();
    virtual void UnidentifiedSlot08C();
    virtual void UnidentifiedSlot08D();
    virtual void UnidentifiedSlot08E();
    virtual void UnidentifiedSlot08F();
    virtual void UnidentifiedSlot090();
    virtual void UnidentifiedSlot091();
    virtual void UnidentifiedSlot092();
    virtual void UnidentifiedSlot093();
    virtual void UnidentifiedSlot094();
    virtual void UnidentifiedSlot095();
    virtual void UnidentifiedSlot096();
    virtual void UnidentifiedSlot097();
    virtual void UnidentifiedSlot098();
    virtual void UnidentifiedSlot099();
    virtual void UnidentifiedSlot09A();
    virtual void UnidentifiedSlot09B();
    virtual void UnidentifiedSlot09C();
    virtual void UnidentifiedSlot09D();
    virtual void UnidentifiedSlot09E();
    virtual void UnidentifiedSlot09F();
    virtual void UnidentifiedSlot0A0();
    virtual void UnidentifiedSlot0A1();
    virtual void UnidentifiedSlot0A2();
    virtual void UnidentifiedSlot0A3();
    virtual void UnidentifiedSlot0A4();
    virtual void UnidentifiedSlot0A5();
    virtual void UnidentifiedSlot0A6();
    virtual void UnidentifiedSlot0A7();
    virtual void UnidentifiedSlot0A8();
    virtual void UnidentifiedSlot0A9();
    virtual void UnidentifiedSlot0AA();
    virtual void UnidentifiedSlot0AB();
    virtual void UnidentifiedSlot0AC();
    virtual void UnidentifiedSlot0AD();
    virtual void UnidentifiedSlot0AE();
    virtual void UnidentifiedSlot0AF();
    virtual void UnidentifiedSlot0B0();
    virtual void UnidentifiedSlot0B1();
    virtual void UnidentifiedSlot0B2();
    virtual void UnidentifiedSlot0B3();
    virtual void UnidentifiedSlot0B4();
    virtual void UnidentifiedSlot0B5();
    virtual void UnidentifiedSlot0B6();
    virtual void UnidentifiedSlot0B7();
    virtual void UnidentifiedSlot0B8();
    virtual void UnidentifiedSlot0B9();
    virtual void UnidentifiedSlot0BA();
    virtual void UnidentifiedSlot0BB();
    virtual void UnidentifiedSlot0BC();
    virtual void UnidentifiedSlot0BD();
    virtual void UnidentifiedSlot0BE();
    virtual void UnidentifiedSlot0BF();
    virtual void UnidentifiedSlot0C0();
    virtual void UnidentifiedSlot0C1();
    virtual void UnidentifiedSlot0C2();
    virtual void UnidentifiedSlot0C3();
    virtual void UnidentifiedSlot0C4();
    virtual void UnidentifiedSlot0C5();
    virtual void UnidentifiedSlot0C6();
    virtual void UnidentifiedSlot0C7();
    virtual void UnidentifiedSlot0C8();
    virtual void UnidentifiedSlot0C9();
    virtual void UnidentifiedSlot0CA();
    virtual void UnidentifiedSlot0CB();
    virtual void UnidentifiedSlot0CC();
    virtual void UnidentifiedSlot0CD();
    virtual void UnidentifiedSlot0CE();
    virtual void UnidentifiedSlot0CF();
    virtual void UnidentifiedSlot0D0();
    virtual void UnidentifiedSlot0D1();
    virtual void UnidentifiedSlot0D2();
    virtual void UnidentifiedSlot0D3();
    virtual void UnidentifiedSlot0D4();
    virtual void UnidentifiedSlot0D5();
    virtual void UnidentifiedSlot0D6();
    virtual void UnidentifiedSlot0D7();
    virtual void UnidentifiedSlot0D8();
    virtual void UnidentifiedSlot0D9();
    virtual void UnidentifiedSlot0DA();
    virtual void UnidentifiedSlot0DB();
    virtual void UnidentifiedSlot0DC();
    virtual void UnidentifiedSlot0DD();
    virtual void UnidentifiedSlot0DE();
    virtual void UnidentifiedSlot0DF();
    virtual void UnidentifiedSlot0E0();
    virtual void UnidentifiedSlot0E1();
    virtual void UnidentifiedSlot0E2();
    virtual void UnidentifiedSlot0E3();
    virtual void UnidentifiedSlot0E4();
    virtual void UnidentifiedSlot0E5();
    virtual void UnidentifiedSlot0E6();
    virtual void UnidentifiedSlot0E7();
    virtual void UnidentifiedSlot0E8();
    virtual void UnidentifiedSlot0E9();
    virtual void UnidentifiedSlot0EA();
    virtual void UnidentifiedSlot0EB();
    virtual void UnidentifiedSlot0EC();
    virtual void UnidentifiedSlot0ED();
    virtual void UnidentifiedSlot0EE();
    virtual void UnidentifiedSlot0EF();
    virtual void UnidentifiedSlot0F0();
    virtual void UnidentifiedSlot0F1();
    virtual void UnidentifiedSlot0F2();
    virtual void UnidentifiedSlot0F3();
    virtual void UnidentifiedSlot0F4();
    virtual void UnidentifiedSlot0F5();
    virtual void UnidentifiedSlot0F6();
    virtual void UnidentifiedSlot0F7();
    virtual void UnidentifiedSlot0F8();
    virtual void UnidentifiedSlot0F9();
    virtual void UnidentifiedSlot0FA();
    virtual void UnidentifiedSlot0FB();
    virtual void UnidentifiedSlot0FC();
    virtual void UnidentifiedSlot0FD();
    virtual void UnidentifiedSlot0FE();
    virtual void UnidentifiedSlot0FF();
    virtual void UnidentifiedSlot100();
    virtual void UnidentifiedSlot101();
    virtual void UnidentifiedSlot102();
    virtual void UnidentifiedSlot103();
    virtual void UnidentifiedSlot104();
    virtual void UnidentifiedSlot105();
    virtual void UnidentifiedSlot106();
    virtual void UnidentifiedSlot107();
    virtual void UnidentifiedSlot108();
    virtual void UnidentifiedSlot109();
    virtual void UnidentifiedSlot10A();
    virtual void UnidentifiedSlot10B();
    virtual void UnidentifiedSlot10C();
    virtual void UnidentifiedSlot10D();
    virtual void UnidentifiedSlot10E();
    virtual void UnidentifiedSlot10F();
    virtual void UnidentifiedSlot110();
    virtual void UnidentifiedSlot111();
    virtual void UnidentifiedSlot112();
    // src: PC_PDB_2019 0x140dab330
    virtual NiPoint3 CalculateLOSLocation(ACTOR_LOS_LOCATION location) const;
};

// src: PC_PDB_2019 0x140023870
template <class T>
class NiPointer {
public:
    NiPointer() : object(nullptr) {}
    void Release()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* get() const { return object; }

private:
    T* object;
};

// src: PC_PDB_2019 0x140023870
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

extern const BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;
extern float AITimer_fTimer;
extern const float fCombatTargetValidLastSeenTime_uValue_str;

// src: reasoned name for a target with either fast cached access or a handle
struct CombatTargetHandle {
    CombatTargetHandle(Actor* cachedTarget, const BSPointerHandle<Actor>& handle)
        : cachedTarget(cachedTarget), handle(cachedTarget ? BSUntypedPointerHandle_21_5_hNull : handle) {}

    Actor* cachedTarget;
    BSPointerHandle<Actor> handle;
};

// src: reasoned name for a scoped target lookup
class CombatTargetPointer {
public:
    CombatTargetPointer(const CombatTargetHandle& target, Actor*& owned)
    {
        owned = nullptr;
        if (target.handle.handle.value) {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(target.handle, ownedActor);
            actor = ownedActor.get();
            owned = actor;
        } else {
            actor = target.cachedTarget;
        }
    }

    Actor* get() const { return actor; }

private:
    NiPointer<Actor> ownedActor;
    Actor* actor;
};

// src: PC_PDB_2019 0x14089c630
class CombatController {
public:
    CombatTargetHandle GetTarget() const
    {
        BSPointerHandle<Actor> handle = targetHandle;
        Actor* cachedTarget = cachedTargetActor;
        return CombatTargetHandle(cachedTarget, handle);
    }

private:
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint32_t unk068;
    BSPointerHandle<Actor> targetHandle;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    Actor* cachedTargetActor;
};

class CombatUnreachableTarget;
class CombatThreat;
class UnreachableLocation;

// src: PC_PDB_2019 0x14108d250
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};

class AITimeStamp {
public:
    float GetElapsedTime() const { return AITimer_fTimer - time; }

private:
    float time;
};

class AITimer {
    AITimeStamp startTime;
    float duration;
};

// src: PC_PDB_2019 0x14108d250
class CombatState {
public:
    bool GetTargetLastVisibleLocation(NiPoint3& arLastVisibleLocation) const;

private:
    BSTArray<CombatUnreachableTarget, BSTArrayHeapAllocator> UnreachableTargetArray;
    CombatController* pCombatController;
    bool bTargetDetected;
    bool bTargetLost;
    bool bTargetKnown;
    bool bTargetSuspected;
    bool bTargetInvestigated;
    bool bTargetConfirmed;
    bool bTargetLOS;
    bool bTarget360LOS;
    bool bTargetObstructed;
    ACTOR_LOS_LOCATION eTargetLOSLocation;
    NiPoint3 TargetLastSeenLocation;
    NiPoint3 TargetLastVisibleLocation;
    AITimeStamp fTargetLastSeenTimeStamp;
    AITimeStamp fTargetLastDetectedTimeStamp;
    AITimeStamp fTargetLastObstructedTimeStamp;
    float fTargetVisibility;
    AITimeStamp fLastAttackTimeStamp;
    AITimeStamp fLastAttackedTimeStamp;
    AITimeStamp fLastDamagedTimeStamp;
    AITimeStamp fLastIncapacitatedTimeStamp;
    AITimeStamp fPathStartedTimeStamp;
    bool bInitializing;
    bool bFleeing;
    unsigned char cStartingConfidence;
    unsigned char cCurrentConfidence;
    float fThreatRatio;
    float fConfidenceModifier;
    float fContinuousDamageTaken;
    float fThreatScore;
    BSTArray<NiPointer<CombatThreat>, BSTArrayHeapAllocator> AnticipatedThreatArray;
    BSTArray<UnreachableLocation, BSTArrayHeapAllocator> UnreachableLocations;
    AITimer ThreatRatioUpdateTimer;
    AITimer ThreatUpdateTimer;
};

// src: PC_PDB_2019 0x14108d250
bool CombatState::GetTargetLastVisibleLocation(NiPoint3& arLastVisibleLocation) const
{
    if (!(fTargetLastSeenTimeStamp.GetElapsedTime() >= fCombatTargetValidLastSeenTime_uValue_str)) {
        Actor* owned;
        CombatTargetPointer sptarget(pCombatController->GetTarget(), owned);
        arLastVisibleLocation = sptarget.get() && bTargetLOS
                                    ? sptarget.get()->CalculateLOSLocation(eTargetLOSLocation)
                                    : TargetLastVisibleLocation;
        if (owned) {
            owned->DecRefCount();
        }
        return true;
    }
    return false;
}
}   // namespace ns_CombatState_GetTargetLastVisibleLocation

// @f4 0x14108d8d0
namespace ns_CombatState_CheckTargetEngaged {
// src: PC_PDB_2019 0x14108d8d0

extern float fCombatTargetEngagedLastSeenTimeMin_uValue_str;
extern float fCombatTargetEngagedLastSeenTimeMax_uValue_str;
extern float fCombatTargetEngagedLastSeenDistance_uValue_str;
extern unsigned char BSUntypedPointerHandle_21_5_hNull[];
extern float AITimer_fTimer;

struct RefObject
{
    virtual void destructorSlot() {}
    virtual void DeleteThis() {}
    unsigned int m_uiRefCount;
};

struct Actor
{
    char pad0[0x20];
    RefObject handleRefObject;
};

struct CombatController
{
    char pad0[0x6c];
    unsigned int targetHandleBits;
    char pad1[4];
    int currentStance;
    char pad2[0x108];
    Actor* cachedTarget;
};

struct CombatState
{
    char pad0[0x18];
    CombatController* pCombatController;
    bool bTargetDetected;
    bool bTargetLost;
    bool bTargetKnown;
    bool bTargetSuspected;
    bool bTargetInvestigated;
    bool bTargetConfirmed;
    bool bTargetLOS;
    bool bTarget360LOS;
    bool bTargetObstructed;
    char pad1[3];
    int eTargetLOSLocation;
    NiPoint3 TargetLastSeenLocation;
    NiPoint3 TargetLastVisibleLocation;
    float fTargetLastSeenTimeStamp;
    bool CheckTargetEngaged() const;
};

struct UntypedHandle
{
    unsigned int iBits;
};

struct TargetHandles
{
    Actor* smartObject;
    Actor* pObject;
    Actor* cachedObject;
    unsigned int targetBits;
};

extern "C" void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(__int64 aHandle, __int64 aOut);
extern "C" float CombatUtilities_CalculateDistanceSquared_NiPoint3(const Actor* aActor, const NiPoint3* aLocation);

bool CombatState::CheckTargetEngaged() const
{
    bool engaged = false;

    unsigned int handleBits = pCombatController->targetHandleBits;
    Actor* cached = pCombatController->cachedTarget;

    TargetHandles targets;
    targets.cachedObject = cached;
    UntypedHandle* source = cached ? (UntypedHandle*)BSUntypedPointerHandle_21_5_hNull : (UntypedHandle*)&handleBits;
    unsigned int bits = source->iBits;
    TargetHandles tmp;
    tmp.smartObject = nullptr;
    tmp.targetBits = bits;
    targets.smartObject = tmp.smartObject;
    targets.targetBits = tmp.targetBits;

    Actor* smartActor = nullptr;
    if (targets.targetBits != 0)
    {
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2((__int64)&targets.targetBits, (__int64)&targets.smartObject);
        smartActor = targets.smartObject;
        targets.pObject = smartActor;
    }
    else
    {
        targets.pObject = cached;
    }

    float elapsed = AITimer_fTimer - fTargetLastSeenTimeStamp;
    if (!(elapsed >= fCombatTargetEngagedLastSeenTimeMin_uValue_str))
    {
        engaged = true;
    }
    else if (bTargetKnown && !bTargetObstructed)
    {
        engaged = true;
    }
    else if (!bTargetLost && pCombatController->currentStance == 3)
    {
        engaged = true;
    }
    else if (bTargetKnown && !(elapsed >= fCombatTargetEngagedLastSeenTimeMax_uValue_str))
    {
        float maxDistance = fCombatTargetEngagedLastSeenDistance_uValue_str;
        float distance = CombatUtilities_CalculateDistanceSquared_NiPoint3(targets.pObject, &TargetLastSeenLocation);
        if (distance < maxDistance * maxDistance)
            engaged = true;
    }

    if (smartActor)
    {
        RefObject* ref = &smartActor->handleRefObject;
        if ((_InterlockedDecrement((long*)&ref->m_uiRefCount) & 0x3ff) == 0)
            ref->DeleteThis();
    }
    return engaged;
}
}   // namespace ns_CombatState_CheckTargetEngaged

// @f4 0x14108d9f0
namespace ns_CombatState_CheckTargetRecentlySeen {
extern float AITimer_fTimer; // a running game time, in seconds

// Reasoned name: true while fewer than 15 seconds have passed since the time stored at +0x48.
struct CombatState_CheckTargetRecentlySeen_Owner
{
    uint8_t unk00[0x48];
    float   startTime; // 0x48
    bool    CombatState_CheckTargetRecentlySeen() const;
};

bool CombatState_CheckTargetRecentlySeen_Owner::CombatState_CheckTargetRecentlySeen() const
{
    return AITimer_fTimer - startTime < 15.0f;
}
}   // namespace ns_CombatState_CheckTargetRecentlySeen

// @f4 0x14108e050
namespace ns_CombatState_CheckMovement {
bool CombatState_IsLocationUnreachable(void* a, void* b, float value);

bool CombatState_CheckMovement(void* a, void* b)
{
    return !CombatState_IsLocationUnreachable(a, b, -1.0f);
}
}   // namespace ns_CombatState_CheckMovement

// @f4 0x14108e080
namespace ns_CombatState_AddUnreachableLocation {
// Global float factor read from the executable's data section.
extern float AITimer_fTimer;

// The temporary block assembled on the stack and handed to the callee.
struct CalcBlock {
    float f0;
    float f4;
    float f8;
    void* ptr;
};

// The caller's input block, laid out identically to CalcBlock.
struct InputBlock {
    float f0;
    float f4;
    float f8;
    void* ptr;
};

// Stand-in for the owning object: the sub-object the callee updates is at +0x98.
struct Owner {
    char beforeSubObject[0x98];
    CalcBlock subObject;
};

extern void BSTArray_Add_UnreachableLocation(void* subObject, CalcBlock* block, float factor);

void CombatState_AddUnreachableLocation(Owner* self, const InputBlock* input) {
    CalcBlock block;
    block.f0 = input->f0;
    block.f4 = input->f4;
    block.f8 = input->f8;
    block.ptr = input->ptr;
    BSTArray_Add_UnreachableLocation(&self->subObject, &block, AITimer_fTimer);
}
}   // namespace ns_CombatState_AddUnreachableLocation

// @f4 0x14108e1f0
namespace ns_CombatState_BoostConfidence {
float TESAIForm_GetConfidenceLevel_uchar(uint8_t);

extern float real_42c80000;

uint8_t CombatState_BoostConfidence(uint64_t arg1)
{
    const uint8_t value91 = *reinterpret_cast<const uint8_t*>(arg1 + 0x6f);
    if (!(static_cast<uint8_t>(static_cast<uint32_t>(value91)) >= 4)) {
        const float callResult181 = TESAIForm_GetConfidenceLevel_uchar(static_cast<uint8_t>(static_cast<uint32_t>(value91)));
        const float value231 = real_42c80000;
        if (!(callResult181 >= value231)) {
            *reinterpret_cast<uint8_t*>(arg1 + 0x6f) = (*reinterpret_cast<const uint8_t*>(arg1 + 0x6f) + 1);
            return 1;
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}
}   // namespace ns_CombatState_BoostConfidence

// @f4 0x14108e370
namespace ns_CombatState_GetContinuousDamageTaken {
struct Object;

struct Object
{
	char pad00[0x5c];
	float f5c;
	char pad60[0x18];
	float f78;
};

extern float AITimer_fTimer;

float CombatState_GetContinuousDamageTaken(Object* apThis)
{
	float v0 = AITimer_fTimer - apThis->f5c;
	if ((v0) >= 1.0f)
	{
	return 0.0f;
	}
	return apThis->f78;
}
}   // namespace ns_CombatState_GetContinuousDamageTaken

// @f4 0x14108e3a0
namespace ns_CombatState_CheckShouldFlee {
struct CombatState;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct CombatState
{
    uint8_t pad0[0x18];
    Object2* pCombatController;
    uint8_t pad20[0x4f];
    unsigned char cCurrentConfidence;
    float fThreatRatio;
    float fConfidenceModifier;
};

struct Object2
{
    uint8_t pad0[0x50];
    void* m50;
    uint8_t pad58[0x10];
    int m68;
    int m6c;
    uint8_t pad70[0x108];
    void* m178;
};

struct Object3
{
    int m0;
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual unsigned char vf126();
    uint8_t pad8[0x128];
    int m130;
};

struct Object5
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct Object6
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct StackObj20
{
    void* m0;
    void* m8;
    void* m10;
};

extern int BSUntypedPointerHandle_21_5_hNull;
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(void*, void*);
float TESAIForm_GetConfidenceLevel_float(float);
float CombatInventory_CalculateMaximumDPS(void*, int);

struct StackPair1
{
    StackObj20 tmp2;
    int tmp3;
};

bool CombatState_CheckShouldFlee(CombatState* apThis)
{
    StackPair1 pair1;
    int32_t tmp;
    void* value;
    Object3* sub;
    int value3;
    Object5* __restrict value5;
    Object4* value6;
    int value7;
    unsigned char result2;
    float result3;
    float value10;
    float result4;
    bool value12;
    Object6* sub2;
    long result5;
    void* result6;
    if (apThis->pCombatController->m6c != 0)
    {
        tmp = apThis->pCombatController->m68;
        value = apThis->pCombatController->m178;
        sub = (value != 0) ? (Object3*)&BSUntypedPointerHandle_21_5_hNull : (Object3*)&tmp;
        value3 = sub->m0;
        pair1.tmp2.m10 = value;
        pair1.tmp2.m0 = 0;
        pair1.tmp3 = value3;
        value5 = 0;
        value6 = (Object4*)value;
        if (value3 != 0)
        {
            BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(&pair1.tmp3, &pair1.tmp2);
            value5 = (Object5*)pair1.tmp2.m0;
            value6 = (Object4*)pair1.tmp2.m0;
        }
        value7 = value6->m130;
        pair1.tmp2.m8 = value6;
        if ((value7 & 0x1e0000) != 0xe0000)
        {
            result2 = value6->vf126();
            if (result2 == 0)
            {
                auto t1 = apThis->pCombatController->m50;
                result3 = CombatInventory_CalculateMaximumDPS(t1, 0);
                if (result3 > 0.0f)
                {
                    value10 = (float)apThis->cCurrentConfidence;
                    if ((apThis->cCurrentConfidence & 0xfb) != 0)
                    {
                        value10 = value10 + apThis->fConfidenceModifier;
                    }
                    result4 = TESAIForm_GetConfidenceLevel_float(value10);
                    value12 = (result4 > apThis->fThreatRatio);
                    goto L_cc;
                }
            }
        }
        value12 = 1;
        L_cc:
        if (value5 != 0)
        {
            sub2 = (Object6*)&value5->m20;
            result5 = _InterlockedExchangeAdd((long*)&sub2->m8, -1);
            if (((result5 - 1) & 0x3ff) == 0)
            {
                result6 = sub2->vf1();
            }
        }
        return value12;
    }
    return 0;
}
}   // namespace ns_CombatState_CheckShouldFlee

// @f4 0x14108e4b0
namespace ns_CombatState_IsHiding {
extern uint32_t HidingBlackboardFlag_uiFlag;

bool CombatState_IsHiding(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x58);
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(value2 + 0x48);
    const uint32_t value4 = HidingBlackboardFlag_uiFlag;
    return (value4 & value3) > 0;
}
}   // namespace ns_CombatState_IsHiding

// @f4 0x14108e730
namespace ns_CombatState_UpdateDetection {
// src: PC_PDB_2019 0x14108e730

extern float AITimer_fTimer; // current AI time

struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

struct AITimeStamp
{
    float fTime;

    static AITimeStamp GetCurrent()
    {
        AITimeStamp stamp;
        stamp.fTime = AITimer_fTimer;
        return stamp;
    }
};

struct ActorHandle
{
    ActorHandle() {}
    ActorHandle(const ActorHandle& other) : uiHandle(other.uiHandle) {}
    uint32_t uiHandle;
};

class Actor
{
public:
    ActorHandle GetActorHandle(); // GetActorHandle
};

struct DetectionState
{
    uint8_t stateData[0x10];
    NiPoint3 LastSeenLocation;    // +0x10
    NiPoint3 LastVisibleLocation; // +0x1c
    uint8_t levelData[0x50 - 0x28];
    uint32_t bFlag0 : 1;
    uint32_t bFlag1 : 1;
    uint32_t bLOS : 1;
    uint32_t b360LOS : 1;
    uint32_t eLOSLocation : 3;
};

class CombatGroup
{
public:
    bool GetTargetDetectionData(Actor* apTarget, int& arDetectionLevel, AITimeStamp& arLastDetected, bool& arKnown, bool& arLost,
                       bool& arSuspected, bool& arInvestigated, bool& arConfirmed) const; // GetTargetDetectionData
};

class CombatController
{
public:
    void SetInactive(bool abInactive); // SetInactive

    uint8_t eventSource[0x40];
    CombatGroup* pCombatGroup;
    uint8_t stateData[0x6c - 0x48];
    uint32_t hTarget;
    uint8_t controllerData[0x18c - 0x70];
    bool bInactive;
};

class CombatState
{
public:
    void UpdateDetection(Actor* apTarget, const DetectionState* apDetectionState);

    uint8_t UnreachableTargetArray[0x18];
    CombatController* pCombatController;
    bool bTargetDetected;
    bool bTargetLost;
    bool bTargetKnown;
    bool bTargetSuspected;
    bool bTargetInvestigated;
    bool bTargetConfirmed;
    bool bTargetLOS;
    bool bTarget360LOS;
    bool bTargetObstructed;
    uint32_t eTargetLOSLocation;
    NiPoint3 TargetLastSeenLocation;
    NiPoint3 TargetLastVisibleLocation;
    AITimeStamp fTargetLastSeenTimeStamp;
    AITimeStamp fTargetLastDetectedTimeStamp;
    AITimeStamp fTargetLastObstructedTimeStamp;
};

void CombatState::UpdateDetection(Actor* apTarget, const DetectionState* apDetectionState)
{
    const uint32_t targetHandle = pCombatController->hTarget;
    if (apTarget->GetActorHandle().uiHandle == targetHandle)
    {
        int detectionLevel = 0;
        pCombatController->pCombatGroup->GetTargetDetectionData(apTarget, detectionLevel, fTargetLastDetectedTimeStamp, bTargetKnown,
                                                       bTargetLost, bTargetSuspected, bTargetInvestigated, bTargetConfirmed);
        bTargetDetected = detectionLevel > 0;
        bTargetObstructed = !apDetectionState->b360LOS;
        bTargetLOS = false;
        bTarget360LOS = false;
        eTargetLOSLocation = 0;
        if (bTargetKnown)
        {
            bTargetLOS = apDetectionState->bLOS;
            bTarget360LOS = apDetectionState->b360LOS;
            eTargetLOSLocation = apDetectionState->eLOSLocation;
            if (bTarget360LOS)
            {
                fTargetLastSeenTimeStamp = AITimeStamp::GetCurrent();
                TargetLastSeenLocation = apDetectionState->LastSeenLocation;
                TargetLastVisibleLocation = apDetectionState->LastVisibleLocation;
            }
            if (pCombatController->bInactive)
                pCombatController->SetInactive(false);
        }
        if (bTargetObstructed)
            fTargetLastObstructedTimeStamp = AITimeStamp::GetCurrent();
    }
}
}   // namespace ns_CombatState_UpdateDetection

// @f4 0x14108e890
namespace ns_CombatState_GetUnreachableTarget {
class Actor;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    bool operator==(const BSPointerHandle& arOther) const { return kHandle.uiHandle == arOther.kHandle.uiHandle; }

    Handle kHandle;
};

// The engine's dynamic array over the shared allocator and base.  src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator>)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
    uint32_t GetSize() const { return size; }
};

// src: PC_PDB_2019 (Actor::GetActorHandle)
class Actor
{
public:
    BSPointerHandle<Actor> GetActorHandle();
};

// src: PC_PDB_2019 (CombatUnreachableTarget, 0x28 bytes; the target handle comes first)
class CombatUnreachableTarget
{
public:
    BSPointerHandle<Actor> hTarget;
    char cUnreachableData[0x24];
};

// src: PC_PDB_2019 (CombatController); the field at 0x6c is the handle of the current target, read from the game code
class CombatController
{
public:
    char cControllerData[0x6c];
    BSPointerHandle<Actor> hCurrentTarget;   // 0x6c
};

// src: PC_PDB_2019 (CombatState layout, first fields)
class CombatState
{
public:
    const CombatUnreachableTarget* GetUnreachableTarget(Actor* apTarget) const;

    BSTArray<CombatUnreachableTarget, BSTArrayHeapAllocator> UnreachableTargetArray;   // 0x00
    CombatController* pCombatController;                                                // 0x18
};

// Finds the unreachable-target entry of an actor (the current combat target when none is given).
// src: PC_PDB_2019 0x14108e890
const CombatUnreachableTarget* CombatState::GetUnreachableTarget(Actor* apTarget) const
{
    const BSPointerHandle<Actor> hTarget = apTarget ? apTarget->GetActorHandle() : pCombatController->hCurrentTarget;
    unsigned int uiIndex = (unsigned int)-1;
    for (unsigned int i = 0; i < UnreachableTargetArray.GetSize() && uiIndex == (unsigned int)-1; ++i)
    {
        if (UnreachableTargetArray[i].hTarget == hTarget)
            uiIndex = i;
    }
    return uiIndex < (unsigned int)-1 ? &UnreachableTargetArray[uiIndex] : 0;
}
}   // namespace ns_CombatState_GetUnreachableTarget

// @f4 0x14108e920
namespace ns_CombatState_GetUnreachableTargetDistance {
// src: reasoned layout from this function: the found object (a float at +0x20)
struct FoundFloatObject {
    uint8_t unk00[0x20];
    float value;   // 20
};

class FoundFloatKey;
FoundFloatObject* CombatState_GetUnreachableTarget(FoundFloatKey* key);   // finds the object

// src: the function's name is not known. Returns the found object's +0x20 float, or 0 when there is none.
float CombatState_GetUnreachableTargetDistance(FoundFloatKey* key)
{
    FoundFloatObject* object = CombatState_GetUnreachableTarget(key);
    return object ? object->value : 0.0f;
}
}   // namespace ns_CombatState_GetUnreachableTargetDistance

// @f4 0x14108e950
namespace ns_CombatState_GetUnreachableTargetLocation {
uint64_t CombatState_GetUnreachableTarget();

extern unsigned char BGSWorldLocation_INVALID[];

uint64_t CombatState_GetUnreachableTargetLocation()
{
    const uint64_t callResult1 = CombatState_GetUnreachableTarget();
    if (!(callResult1 == 0)) {
        return (callResult1 + 8);
    }
    return reinterpret_cast<uintptr_t>(BGSWorldLocation_INVALID);
}
}   // namespace ns_CombatState_GetUnreachableTargetLocation

// @f4 0x14108e980
namespace ns_CombatState_GetUnreachableTargetTime {
// The result holding the value at +0x24.  src: reasoned name
struct Result
{
    uint8_t  pad000[0x24];
    uint32_t field24;   // +0x24
};

// Looks the value up.  src: reasoned name
extern "C" Result* CombatState_GetUnreachableTarget();

// The base value.  src: reasoned name
extern "C" float AITimer_fTimer;
// The value used when the lookup fails.  src: reasoned name
extern "C" float real_ff7fffff;

// Subtracts the looked-up value from the base.  src: reasoned name
float CombatState_GetUnreachableTargetTime(void* unused1, void* unused2)
{
    Result* r = CombatState_GetUnreachableTarget();
    if (r != NULL)
    {
        union { uint32_t u; float f; } v;
        v.u = r->field24;
        return AITimer_fTimer - v.f;
    }
    return real_ff7fffff;
}
}   // namespace ns_CombatState_GetUnreachableTargetTime

// @f4 0x14108ec60
namespace ns_CombatState_SaveGame {
struct Point { float x, y, z; };
struct Position { Point location; unsigned cellId; void* cell; };
struct TimedPosition { Position position; float time; };
struct Observation { void* target; Position position; float priority, time; };
struct Array { BSTArrayHeapAllocator heap; BSTArrayBase base; };
struct State {
    Array observations;
    void* owner;
    unsigned char flags[9];
    unsigned mode;
    Point origin, destination;
    float times[3];
    float distance;
    float timers[5];
    unsigned char enabled, priority, alert, status;
    float radius, duration, angle, confidence;
    Array targets, positions;
    struct Interval { float start, finish; } intervals[2];
};

struct Writer;
void BGSSaveGameBuffer_ExpandBuffer(Writer*, unsigned);
void BGSSaveGameBuffer_SaveDataEndian(Writer*, const void*, unsigned, unsigned, unsigned);
void BGSSaveGameBuffer_SaveFormID(Writer*, unsigned, bool);
void BGSSaveGameBuffer_SaveVariableSizedValue(Writer*, unsigned);
void BGSWorldLocation_SaveGame(Position*, Writer*);
void AITimeStamp_SaveGame(float*, Writer*);
void AITimer_SaveGame(State::Interval*, Writer*);
void CombatUnreachableTarget_SaveGame(Observation*, Writer*);
struct Target { void* vtable; long references; unsigned flags, id; };
struct Writer {
    void* vtable;
    unsigned char* buffer;
    unsigned capacity, cursor;
    template<class T> void Write(T value) {
        unsigned end = cursor + sizeof(T);
        if (end > capacity) BGSSaveGameBuffer_ExpandBuffer(this, end);
        *reinterpret_cast<T*>(buffer + cursor) = value;
        cursor = end;
    }
    void WritePoint(Point value) {
        unsigned end = cursor + sizeof(Point);
        if (end > capacity) BGSSaveGameBuffer_ExpandBuffer(this, end);
        Point* out = reinterpret_cast<Point*>(buffer + cursor);
        out->x = value.x;
        out->y = value.y;
        out->z = value.z;
        cursor = end;
    }
};
void CombatState_SaveGame(State* state, Writer* writer)
{
    writer->Write(state->flags[0]);
    writer->Write(state->flags[1]);
    writer->Write(state->flags[2]);
    writer->Write(state->flags[3]);
    writer->Write(state->flags[4]);
    writer->Write(state->flags[5]);
    writer->Write(state->flags[6]);
    writer->Write(state->flags[7]);
    writer->Write(state->flags[8]);
    BGSSaveGameBuffer_SaveDataEndian(writer, &state->mode, 4, 4, 0);
    writer->WritePoint(state->origin);
    writer->WritePoint(state->destination);
    writer->Write(state->distance);
    writer->Write(state->confidence);
    writer->Write(state->alert);
    writer->Write(state->status);
    writer->Write(state->duration);
    writer->Write(state->radius);
    writer->Write(state->priority);
    writer->Write(state->angle);
    AITimeStamp_SaveGame(&state->times[0], writer);
    AITimeStamp_SaveGame(&state->times[1], writer);
    AITimeStamp_SaveGame(&state->times[2], writer);
    AITimeStamp_SaveGame(&state->timers[0], writer);
    AITimeStamp_SaveGame(&state->timers[1], writer);
    AITimeStamp_SaveGame(&state->timers[2], writer);
    AITimeStamp_SaveGame(&state->timers[3], writer);
    AITimeStamp_SaveGame(&state->timers[4], writer);
    unsigned count = state->observations.base.size;
    BGSSaveGameBuffer_SaveVariableSizedValue(writer, count);
    for (unsigned i = 0; i < count; ++i)
        CombatUnreachableTarget_SaveGame(static_cast<Observation*>(state->observations.heap.data) + i, writer);
    Array* positions = &state->positions;
    count = positions ? state->positions.base.size : 0;
    BGSSaveGameBuffer_SaveVariableSizedValue(writer, count);
    for (unsigned i = 0; i < count; ++i) {
        TimedPosition& item = static_cast<TimedPosition*>(state->positions.heap.data)[i];
        BGSWorldLocation_SaveGame(&item.position, writer);
        AITimeStamp_SaveGame(&item.time, writer);
    }
    Array* targets = &state->targets;
    count = targets ? state->targets.base.size : 0;
    BGSSaveGameBuffer_SaveVariableSizedValue(writer, count);
    for (unsigned i = 0; i < count; ++i)
        BGSSaveGameBuffer_SaveFormID(writer, static_cast<Target**>(state->targets.heap.data)[i]->id, false);
    writer->Write(state->enabled);
    AITimer_SaveGame(&state->intervals[0], writer);
    AITimer_SaveGame(&state->intervals[1], writer);
}
}   // namespace ns_CombatState_SaveGame

// @f4 0x14108f140
namespace ns_CombatState_LoadGame {
class Actor;
template <unsigned Bits, unsigned Age> class BSUntypedPointerHandle;
template <class T, class Handle> class BSPointerHandle {
public:
  unsigned value;
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
class CombatController;
class TESForm;
class BGSLoadGameBuffer {
public:
  virtual ~BGSLoadGameBuffer();
  virtual unsigned char GetVersion() const;
  void LoadDataEndian(void *, unsigned, unsigned);
  unsigned LoadVariableSizedValue();
  bool LoadFormID(unsigned &);
  template <class T> void Read(T &value) {
    LoadDataEndian(&value, sizeof(value), sizeof(value));
  }
  void Read(NiPoint3 &value) {
    LoadDataEndian(&value, sizeof(value), sizeof(float));
  }
};
class BGSLoadFormBuffer : public BGSLoadGameBuffer {};
class BGSWorldLocation {
public:
  NiPoint3 Point;
  TESForm *pSpace;
  void LoadGame(BGSLoadGameBuffer *);
};
class AITimeStamp {
public:
  float time;
  void LoadGame(BGSLoadGameBuffer *);
};
class AITimer {
public:
  float start, interval;
  void LoadGame(BGSLoadGameBuffer *);
};
class CombatUnreachableTarget {
public:
  ActorHandle hTarget;
  BGSWorldLocation TargetLocation;
  float fDistance;
  AITimeStamp fTimeStamp;
};
class UnreachableLocation {
public:
  BGSWorldLocation Location;
  AITimeStamp fTimeStamp;
};
class CombatThreat {
public:
  virtual ~CombatThreat();
  virtual void DeleteThis();
  volatile long refCount;
};
template <class T> class NiPointer {
public:
  T *object;
  ~NiPointer() {
    T *old = object;
    if (old) {
      unsigned count = _InterlockedDecrement(&old->refCount);
      if (!count)
        old->DeleteThis();
    }
  }
  void operator=(T *p) {
    T *old = object;
    if (old != p) {
      if (p)
        _InterlockedIncrement(&p->refCount);
      object = p;
      if (old) {
        unsigned count = _InterlockedDecrement(&old->refCount);
        if (!count)
          old->DeleteThis();
      }
    }
  }
};
template <class T, class A = BSTArrayHeapAllocator>
class BSTArray : public A, public BSTArrayBase {
public:
  T &operator[](unsigned index) { return static_cast<T *>(this->data)[index]; }
  void RemoveAt(unsigned index) {
    unsigned tail = size - index - 1;
    unsigned moved = tail < 1 ? tail : 1;
    (*this)[index].~T();
    MoveItems(this->data, index, size - moved, moved, sizeof(T));
    --size;
  }
};
class CombatThreatMap {
public:
  CombatThreat *GetThreat(unsigned);
};
extern CombatThreatMap *BSTSingletonSDMBase_pinstanceS_CombatThreatMap;
extern bool BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(BGSLoadGameBuffer *, ActorHandle &);
extern bool BSTArray_CombatUnreachableTarget_BSTArrayHeapAllocator_SetSize(void *, unsigned);
extern bool BSTArray_UnreachableLocation_BSTArrayHeapAllocator_SetSize(void *, unsigned);
extern bool BSTArray_NiPointer_CombatThreat_BSTArrayHeapAllocator_SetSize(void *, unsigned);
enum ACTOR_LOS_LOCATION : int;
class CombatState {
public:
  BSTArray<CombatUnreachableTarget, BSTArrayHeapAllocator>
      UnreachableTargetArray;
  CombatController *pCombatController;
  bool bTargetDetected;
  bool bTargetLost;
  bool bTargetKnown;
  bool bTargetSuspected;
  bool bTargetInvestigated;
  bool bTargetConfirmed;
  bool bTargetLOS;
  bool bTarget360LOS;
  bool bTargetObstructed;
  ACTOR_LOS_LOCATION eTargetLOSLocation;
  NiPoint3 TargetLastSeenLocation;
  NiPoint3 TargetLastVisibleLocation;
  AITimeStamp fTargetLastSeenTimeStamp;
  AITimeStamp fTargetLastDetectedTimeStamp;
  AITimeStamp fTargetLastObstructedTimeStamp;
  float fTargetVisibility;
  AITimeStamp fLastAttackTimeStamp;
  AITimeStamp fLastAttackedTimeStamp;
  AITimeStamp fLastDamagedTimeStamp;
  AITimeStamp fLastIncapacitatedTimeStamp;
  AITimeStamp fPathStartedTimeStamp;
  bool bInitializing;
  bool bFleeing;
  unsigned char cStartingConfidence;
  unsigned char cCurrentConfidence;
  float fThreatRatio;
  float fConfidenceModifier;
  float fContinuousDamageTaken;
  float fThreatScore;
  BSTArray<NiPointer<CombatThreat>, BSTArrayHeapAllocator>
      AnticipatedThreatArray;
  BSTArray<UnreachableLocation, BSTArrayHeapAllocator> UnreachableLocations;
  AITimer ThreatRatioUpdateTimer;
  AITimer ThreatUpdateTimer;
  void LoadGame(BGSLoadFormBuffer *);
};
// src: PC_PDB_2019 0x14108f140
void CombatState::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
  apLoadGameBuffer->Read(bTargetDetected);
  apLoadGameBuffer->Read(bTargetLost);
  apLoadGameBuffer->Read(bTargetKnown);
  apLoadGameBuffer->Read(bTargetSuspected);
  if (apLoadGameBuffer->GetVersion() >= 20)
    apLoadGameBuffer->Read(bTargetInvestigated);
  apLoadGameBuffer->Read(bTargetConfirmed);
  apLoadGameBuffer->Read(bTargetLOS);
  apLoadGameBuffer->Read(bTarget360LOS);
  apLoadGameBuffer->Read(bTargetObstructed);
  apLoadGameBuffer->Read(eTargetLOSLocation);
  apLoadGameBuffer->Read(TargetLastSeenLocation);
  apLoadGameBuffer->Read(TargetLastVisibleLocation);
  apLoadGameBuffer->Read(fTargetVisibility);
  apLoadGameBuffer->Read(fThreatScore);
  apLoadGameBuffer->Read(cStartingConfidence);
  apLoadGameBuffer->Read(cCurrentConfidence);
  apLoadGameBuffer->Read(fConfidenceModifier);
  apLoadGameBuffer->Read(fThreatRatio);
  apLoadGameBuffer->Read(bFleeing);
  apLoadGameBuffer->Read(fContinuousDamageTaken);
  fTargetLastSeenTimeStamp.LoadGame(apLoadGameBuffer);
  fTargetLastDetectedTimeStamp.LoadGame(apLoadGameBuffer);
  fTargetLastObstructedTimeStamp.LoadGame(apLoadGameBuffer);
  fLastAttackTimeStamp.LoadGame(apLoadGameBuffer);
  fLastAttackedTimeStamp.LoadGame(apLoadGameBuffer);
  fLastDamagedTimeStamp.LoadGame(apLoadGameBuffer);
  fLastIncapacitatedTimeStamp.LoadGame(apLoadGameBuffer);
  fPathStartedTimeStamp.LoadGame(apLoadGameBuffer);
  unsigned targets = apLoadGameBuffer->LoadVariableSizedValue();
  BSTArray_CombatUnreachableTarget_BSTArrayHeapAllocator_SetSize(&UnreachableTargetArray, targets);
  for (unsigned i = 0; i < targets; ++i) {
    CombatUnreachableTarget &target = UnreachableTargetArray[i];
    BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(apLoadGameBuffer, target.hTarget);
    if (apLoadGameBuffer->GetVersion() >= 8)
      target.TargetLocation.LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->Read(target.fDistance);
    if (apLoadGameBuffer->GetVersion() >= 8)
      target.fTimeStamp.LoadGame(apLoadGameBuffer);
  }
  unsigned locations = apLoadGameBuffer->LoadVariableSizedValue();
  BSTArray_UnreachableLocation_BSTArrayHeapAllocator_SetSize(&UnreachableLocations, locations);
  for (unsigned i = 0; i < locations; ++i) {
    UnreachableLocation &entry = UnreachableLocations[i];
    entry.Location.LoadGame(apLoadGameBuffer);
    entry.fTimeStamp.LoadGame(apLoadGameBuffer);
  }
  unsigned threats = apLoadGameBuffer->LoadVariableSizedValue();
  BSTArray_NiPointer_CombatThreat_BSTArrayHeapAllocator_SetSize(&AnticipatedThreatArray, threats);
  for (unsigned i = 0; i < threats; ++i) {
    NiPointer<CombatThreat> &threat = AnticipatedThreatArray[i];
    unsigned ithreatID = 0;
    apLoadGameBuffer->LoadFormID(ithreatID);
    threat = BSTSingletonSDMBase_pinstanceS_CombatThreatMap->GetThreat(ithreatID);
  }
  for (unsigned i = 0, count = AnticipatedThreatArray.size; i < count; ++i) {
    if (!AnticipatedThreatArray[i].object) {
      AnticipatedThreatArray.RemoveAt(i);
      --i;
      --count;
    }
  }
  apLoadGameBuffer->Read(bInitializing);
  ThreatRatioUpdateTimer.LoadGame(apLoadGameBuffer);
  ThreatUpdateTimer.LoadGame(apLoadGameBuffer);
}
}   // namespace ns_CombatState_LoadGame

// @f4 0x14108f6f0
namespace ns_CombatState_lambda_2306ea0c_operator_call {
struct Interface
{
    virtual void unknown000();
    virtual void unknown008();
    virtual uint32_t unknown010();
};

bool CombatState_lambda_2306ea0c_operator_call(void* context, Interface* object, uint32_t expected)
{
    return object->unknown010() == expected;
}
}   // namespace ns_CombatState_lambda_2306ea0c_operator_call

// @f4 0x14108f720
namespace ns_CombatState_lambda_2306ea0c_helper_func_cdecl {
struct Interface
{
    virtual void unknown000();
    virtual void unknown008();
    virtual uint32_t unknown010();
};

bool CombatState_lambda_2306ea0c_helper_func_cdecl(Interface* object, uint32_t value)
{
    return object->unknown010() == value;
}
}   // namespace ns_CombatState_lambda_2306ea0c_helper_func_cdecl

// @f4 0x14108f760
namespace ns_CombatState_lambda_81bbb64f_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool CombatState_lambda_81bbb64f_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_CombatState_lambda_81bbb64f_operator_call

// @f4 0x14108f7e0
namespace ns_CombatState_lambda_9ff09ac4_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool CombatState_lambda_9ff09ac4_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_CombatState_lambda_9ff09ac4_operator_call

// @f4 0x14108f870
namespace ns_CombatState_lambda_05602a3a_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool CombatState_lambda_05602a3a_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_CombatState_lambda_05602a3a_operator_call

// @f4 0x14108f890
namespace ns_CombatState_lambda_05602a3a_helper_func_cdecl {
// The engine-wide object the registration is sent to.
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool CombatState_lambda_05602a3a_helper_func_cdecl(void* item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}
}   // namespace ns_CombatState_lambda_05602a3a_helper_func_cdecl

// @f4 0x14108f8e0
namespace ns_CombatState_lambda_1f5af60d_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatState_lambda_1f5af60d_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_CombatState_lambda_1f5af60d_operator_call

// @f4 0x14108f930
namespace ns_CombatState_lambda_1f5af60d_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatState_lambda_1f5af60d_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_CombatState_lambda_1f5af60d_helper_func_cdecl

// @f4 0x14108f990
namespace ns_BSTArray_Add_CombatUnreachableTarget {
// src: PC_PDB_2019 0x14108f990
// Game/AI/Combat/CombatState.cpp

class Actor;
class TESForm;

extern const float AITimer_fTimer;

struct NiPoint3
{
    NiPoint3(const NiPoint3& aSrc) : x(aSrc.x), y(aSrc.y), z(aSrc.z) {}

    float x;  // 0x00
    float y;  // 0x04
    float z;  // 0x08
};

class BGSWorldLocation
{
public:
    BGSWorldLocation(const BGSWorldLocation& aSrc) : Point(aSrc.Point), pSpace(aSrc.pSpace) {}

    NiPoint3 Point;     // 0x00
    TESForm* pSpace;    // 0x10
};

template <unsigned int A, unsigned int B>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aSrc) : uiValue(aSrc.uiValue) {}

    unsigned int uiValue;  // 0x00
};

template <class T, class Storage>
class BSPointerHandle : public Storage
{
public:
    BSPointerHandle(const BSPointerHandle& aSrc) : Storage(aSrc) {}
};

class CombatUnreachableTarget
{
public:
    CombatUnreachableTarget(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > aTarget,
                            BGSWorldLocation aLocation,
                            float aTime)
        : hTarget(aTarget), Location(aLocation), fTime(aTime), fTimeout(AITimer_fTimer)
    {
    }

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;  // 0x00
    BGSWorldLocation Location;                                       // 0x08
    float fTime;                                                     // 0x20
    float fTimeout;                                                  // 0x24
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class P0, class P1, class P2>
    void ConstructItem(unsigned int uiIndex, P0 aP0, P1 aP1, P2 aP2)
    {
        T* pEntry = static_cast<T*>(data) + uiIndex;
        if (pEntry)
            new (pEntry) T(aP0, aP1, aP2);
    }

    template <class P0, class P1, class P2>
    unsigned int Add(P0 aP0, P1 aP1, P2 aP2)
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        unsigned int uiIndex = AddUninitialized(kFunctor, capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
            ConstructItem(uiIndex, aP0, aP1, aP2);
        return uiIndex;
    }
};

typedef BSTArray<CombatUnreachableTarget, BSTArrayHeapAllocator> CombatUnreachableTargetArray;

template unsigned int CombatUnreachableTargetArray::Add<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BGSWorldLocation, float>(
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > aP0, BGSWorldLocation aP1, float aP2);
}   // namespace ns_BSTArray_Add_CombatUnreachableTarget

// @f4 0x14108fa50
namespace ns_BSTArray_Add_UnreachableLocation {
// The element appended to the array.  src: reasoned name
struct Element
{
    float m_fX;          // 0x00
    float m_fY;          // 0x04
    float m_fZ;          // 0x08
    uint32_t m_uiUnk0C;  // 0x0c
    void* m_pData;       // 0x10
    float m_fW;          // 0x18
    uint32_t m_uiUnk1C;  // 0x1c
};

// The source data copied into the new element.  src: reasoned name
struct Source
{
    float m_fX;          // 0x00
    float m_fY;          // 0x04
    float m_fZ;          // 0x08
    uint32_t m_uiUnk0C;  // 0x0c
    void* volatile m_pData; // 0x10
};

// The stack functor handed to the array.  src: reasoned name
struct StackFunctor
{
    void* vtable;                     // 0x00
    BSTArrayHeapAllocator* allocator; // 0x08
};

// The heap-backed array of elements.  src: reasoned name
struct ElementArray
{
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

extern "C" char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];

// Appends an element built from the source and the weight.  src: reasoned name
uint32_t BSTArray_Add_UnreachableLocation(ElementArray* self, const Source* pSource, float fW)
{
    uint32_t capacity = self->allocator.capacity;

    StackFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = &self->allocator;

    uint32_t index = self->base.AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor),
        capacity, sizeof(Element));

    if (index != (uint32_t)-1)
    {
        float fX = pSource->m_fX;
        float fY = pSource->m_fY;
        float fZ = pSource->m_fZ;
        Element* pElement = (Element*)((char*)self->allocator.data + (uint64_t)index * sizeof(Element));
        void* pData = pSource->m_pData;
        if (pElement != NULL)
        {
            pElement->m_pData = pData;
            pElement->m_fX = fX;
            pElement->m_fY = fY;
            pElement->m_fZ = fZ;
            pElement->m_fW = fW;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_UnreachableLocation

// @f4 0x14108fb20
namespace ns_BSTArray_ConstructItems_CombatUnreachableTarget {
// src: PC_PDB_2019 0x14108fb20
// BSTArray<CombatUnreachableTarget,BSTArrayHeapAllocator>::ConstructItems<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BGSWorldLocation,float>
// (Game/AI/Combat/CombatState.cpp)

extern float AITimer_fTimer;

struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {}
};

class TESForm;
class Actor;

struct BGSWorldLocation {
    NiPoint3 Point;
    TESForm* pSpace;
    BGSWorldLocation() {}
    BGSWorldLocation(const BGSWorldLocation& o) : Point(o.Point), pSpace(o.pSpace) {}
};

template <unsigned N, unsigned M>
class BSUntypedPointerHandle {
public:
    unsigned int iBits;
};

template <class T, class Base>
class BSPointerHandle : public Base {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& o) : Base(o) {}
};

class AITimeStamp {
public:
    float fTimeStamp;
    AITimeStamp() : fTimeStamp(AITimer_fTimer) {}
};

class CombatUnreachableTarget {
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;
    BGSWorldLocation TargetLocation;
    float fDistance;
    AITimeStamp fTimeStamp;

    CombatUnreachableTarget(const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& h, const BGSWorldLocation& loc, float dist)
        : hTarget(h), TargetLocation(loc), fDistance(dist) {}
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
private:
    template <class A0, class A1, class A2>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0, A1 aP1, A2 aP2);
};

template <class T, class Allocator>
template <class A0, class A1, class A2>
void BSTArray<T, Allocator>::ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0, A1 aP1, A2 aP2)
{
    T* p = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i) {
        ::new (p) T(aP0, aP1, aP2);
        ++p;
    }
}

template void BSTArray<CombatUnreachableTarget, BSTArrayHeapAllocator>::ConstructItems<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BGSWorldLocation, float>(unsigned int, unsigned int, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BGSWorldLocation, float);
}   // namespace ns_BSTArray_ConstructItems_CombatUnreachableTarget

// @f4 0x14108fcd0
namespace ns_BSTArray_ConstructItems_UnreachableLocation {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& pt) : x(pt.x), y(pt.y), z(pt.z) {}
};

class TESForm;
class BGSWorldLocation {
public:
    NiPoint3 Point;
    TESForm* pSpace;
};

class UnreachableLocation {
public:
    UnreachableLocation(const BGSWorldLocation& point, float time)
        : location(point), timestamp(time) {}
    BGSWorldLocation location;
    float timestamp;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P, class Q> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0, Q aP1);
};

template<> template<>
// src: PC_PDB_2019 0x14108fcd0
void BSTArray<UnreachableLocation, BSTArrayHeapAllocator>::ConstructItems<BGSWorldLocation, float>(
    unsigned aiStartIndex, unsigned aiCount, BGSWorldLocation aP0, float aP1)
{
    UnreachableLocation* next = static_cast<UnreachableLocation*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) UnreachableLocation(aP0, aP1);
}
}   // namespace ns_BSTArray_ConstructItems_UnreachableLocation

// @f4 0x14108fe10
namespace ns_BSTArray_CopyTo_CombatThreat {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown_Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A reference-counted object whose count sits at 0x08.
class Unknown_Object {
public:
    virtual ~Unknown_Object();
    virtual void DeleteThis();

    void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&refCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&refCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t refCount;
};

// Holds a reference to an Unknown_Object.
class Unknown_Ptr {
public:
    Unknown_Ptr(const Unknown_Ptr& other) : object(other.object)
    {
        Unknown_Object* held = other.object;
        if (held) {
            held->IncRef();
        }
        object = held;
    }
    Unknown_Ptr& operator=(const Unknown_Ptr& other)
    {
        Unknown_Object* old = object;
        Unknown_Object* newObject = other.object;
        if (old != newObject) {
            if (newObject) {
                newObject->IncRef();
            }
            object = newObject;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    Unknown_Object* object;
};

// A position in the array.
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(Unknown_Ptr* item) : item(item) {}
    Unknown_Ptr& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    Unknown_Ptr* item;
};

class Unknown_Array;

void BSTArray_NiPointer_CombatThreat_BSTArrayHeapAllocator_SetSize(Unknown_Array* array, uint32_t size);

// A BSTArray of references on the heap allocator.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown_Iterator begin()
    {
        Unknown_Ptr* first = nullptr;
        if (size) {
            first = static_cast<Unknown_Ptr*>(data);
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end()
    {
        Unknown_Ptr* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown_Ptr*>(data) + size;
        }
        return Unknown_Iterator(last);
    }

    Unknown_Ptr& operator[](uint32_t index) { return static_cast<Unknown_Ptr*>(data)[index]; }

    void Add(const Unknown_Ptr& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown_Ptr));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<Unknown_Ptr*>(data) + index) Unknown_Ptr(item);
        }
    }

};

// The scrap-heap block of a BSTArray.
class Unknown_ScrapAllocator {
public:
    void* scrapHeap;
    void* data;
    uint32_t capacity;
};

// A BSTArray of references on the scrap allocator.
class Unknown_ScrapArray : public Unknown_ScrapAllocator, public BSTArrayBase {
public:
    Unknown_Iterator begin()
    {
        Unknown_Ptr* first = nullptr;
        if (size) {
            first = static_cast<Unknown_Ptr*>(data);
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end()
    {
        Unknown_Ptr* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown_Ptr*>(data) + size;
        }
        return Unknown_Iterator(last);
    }

    // Copies every reference of this array into other; false when other cannot grow.
    bool BSTArray_CopyTo_CombatThreat(Unknown_Array& other);
};

bool Unknown_ScrapArray::BSTArray_CopyTo_CombatThreat(Unknown_Array& other)
{
    if (other.size >= size) {
        uint32_t index = 0;
        for (auto& item : *this) {
            other[index++] = item;
        }
        BSTArray_NiPointer_CombatThreat_BSTArrayHeapAllocator_SetSize(&other, size);
        return true;
    } else {
        if (other.capacity < size) {
            Unknown_Functor functor;
            functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
            functor.allocator = &other;
            if (!BSTArrayBase_SetAllocSize(&other, functor, other.capacity, size, sizeof(Unknown_Ptr))) {
                return false;
            }
        }
        uint32_t index = 0;
        uint32_t oldSize = other.size;
        for (auto& item : *this) {
            if (index < oldSize) {
                other[index++] = item;
            } else {
                Unknown_Functor functor;
                functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
                functor.allocator = &other;
                uint32_t added = other.AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), other.capacity, sizeof(Unknown_Ptr));
                functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
                if (added != 0xffffffff) {
                    new (&other[added]) Unknown_Ptr(item);
                }
            }
        }
    }
    return true;
}
}   // namespace ns_BSTArray_CopyTo_CombatThreat

// @f4 0x14108fff0
namespace ns_Find_NiPointer_CombatThreat {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_NiPointer_CombatThreat(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_NiPointer_CombatThreat

// @f4 0x141090040
namespace ns_Find_lambda_2306ea0c {
struct VirtualItem
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual uint32_t unk10() = 0;
};

struct KeyTarget
{
    uint32_t key;
};

struct SearchContainer
{
    VirtualItem** items;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t count;
};

int Find_lambda_2306ea0c(SearchContainer* container, const KeyTarget* target, uint32_t startIndex)
{
    uint32_t count = container->count;
    int found = -1;
    uint32_t i = startIndex;

    while (i < count) {
        if (found != -1)
            break;
        uint32_t key = target->key;
        if (container->items[i]->unk10() == key)
            found = (int)i;
        ++i;
    }
    return found;
}
}   // namespace ns_Find_lambda_2306ea0c

// @f4 0x1410900d0
namespace ns_Find_lambda_8579c4c0 {
struct SearchEntry
{
    uint32_t value;
    uint8_t unknown004[0x24];
};

struct SearchArray
{
    SearchEntry* entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

struct SearchValue
{
    uint32_t value;
};

int Find_lambda_8579c4c0(SearchArray* object, SearchValue* target, uint32_t startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    for (; startIndex < count; ++startIndex)
    {
        if (result != -1)
            break;
        if (object->entries[startIndex].value == target->value)
            result = (int)startIndex;
    }
    return result;
}
}   // namespace ns_Find_lambda_8579c4c0

// @f4 0x141090120
namespace ns_Find_lambda_f9c15db3 {
struct SearchEntry
{
    uint32_t value;
    uint8_t unknown004[0x24];
};

struct SearchArray
{
    SearchEntry* entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

struct SearchValue
{
    uint32_t value;
};

int Find_lambda_f9c15db3(SearchArray* object, SearchValue* target, uint32_t startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    for (; startIndex < count; ++startIndex)
    {
        if (result != -1)
            break;
        if (object->entries[startIndex].value == target->value)
            result = (int)startIndex;
    }
    return result;
}
}   // namespace ns_Find_lambda_f9c15db3

// @f4 0x141090170
namespace ns_BSTArray_ForEach_lambda_821059b4 {
struct VisitedItem90170;

// The visitor call for one element; it returns 1 to go on.
int CombatState_lambda_821059b4_operator_call(void* a_visitor, VisitedItem90170** a_item);

// An object holding an array of pointers at +8 (data +8, capacity +0x10, count +0x18).
struct VisitedArray90170
{
	void*               unk00;       // 00
	VisitedItem90170**  m_data;      // 08
	uint32_t            m_capacity;  // 10
	uint32_t            unk14;       // 14
	uint32_t            m_size;      // 18

	bool empty() const { return m_size == 0; }

	// begin() and end() each give null for an empty array.
	VisitedItem90170** begin() { return empty() ? 0 : m_data; }
	VisitedItem90170** end() { return empty() ? 0 : m_data + m_size; }

	int BSTArray_ForEach_lambda_821059b4(void* a_visitor);
};

// Hands every element to the visitor in order; stops and returns the visitor's result as soon as it is not 1.
int VisitedArray90170::BSTArray_ForEach_lambda_821059b4(void* a_visitor)
{
	int result = 1;
	for (VisitedItem90170*& item : *this) {
		result = CombatState_lambda_821059b4_operator_call(a_visitor, &item);
		if (result != 1) {
			break;
		}
	}
	return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_821059b4

// @f4 0x141090250
namespace ns_IsInArray_NiPointer_CombatThreat_ArrayEqualFunctor {
// Private type for IsInArray_NiPointer_CombatThreat_ArrayEqualFunctor (shared headers do not define it yet — Q5 debt).
struct PointerArray {
    void** items;              // 0x000
    char pad0008[8];
    unsigned int count;        // 0x010
};

// True when one of the array's entries equals the referenced candidate;
// reports the first index in found.
bool IsInArray_NiPointer_CombatThreat_ArrayEqualFunctor(PointerArray* self, void* const* candidate)
{
    int found = -1;

    for (unsigned int i = 0; i < self->count; ++i) {
        if (found != -1) {
            break;
        }
        if (self->items[i] == *candidate) {
            found = i;
        }
    }

    return found != -1;
}
}   // namespace ns_IsInArray_NiPointer_CombatThreat_ArrayEqualFunctor

// @f4 0x1410902b0
namespace ns_IsInArray_NiPointer_CombatThreat {
// The same machine code as IsInArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*,ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTEventSink<MovementMessageUpdateRequestImmediate>*>,BSTArrayHeapAllocator,BSTEventSink<MovementMessageUpdateRequestImmediate>*>(BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTArrayHeapAllocator>&,BSTEventSink<MovementMessageUpdateRequestImmediate>*&,ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTEventSink<MovementMessageUpdateRequestImmediate>*>&) (0x14001d910); the declarations below are named after that copy's types.

struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTEventSink<MovementMessageUpdateRequestImmediate>*>: tells whether two items are the same.
struct BSTEventSinkMovementMessageUpdateRequestImmediateEqualFunctor {
    bool operator()(const BSTEventSinkMovementMessageUpdateRequestImmediate* a, const BSTEventSinkMovementMessageUpdateRequestImmediate* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_NiPointer_CombatThreat(BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray& array, BSTEventSinkMovementMessageUpdateRequestImmediate*& key, BSTEventSinkMovementMessageUpdateRequestImmediateEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkMovementMessageUpdateRequestImmediate**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_NiPointer_CombatThreat

// @f4 0x141090ae0
namespace ns_BSScrapArray_NiPointer_CombatThreat_ctor {
void BSTArrayBase_ctor(void* apThis);

void** BSScrapArray_NiPointer_CombatThreat_ctor(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	BSTArrayBase_ctor(apThis + 3);
	return apThis;
}
}   // namespace ns_BSScrapArray_NiPointer_CombatThreat_ctor

// @f4 0x141090b10
namespace ns_BSTArray_NiPointer_CombatThreat_BSScrapArrayAllocator_ctor {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* BSTArrayBase_ctor(BSTArrayBase* base);

PointerListB* BSTArray_NiPointer_CombatThreat_BSScrapArrayAllocator_ctor(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_NiPointer_CombatThreat_BSScrapArrayAllocator_ctor

// @f4 0x141090b40
namespace ns_BSTArray_NiPointer_CombatThreat_BSTArrayHeapAllocator_ctor {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_NiPointer_CombatThreat_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_NiPointer_CombatThreat_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_NiPointer_CombatThreat_BSTArrayHeapAllocator_ctor

// @f4 0x141090b60
namespace ns_BSTArray_CombatUnreachableTarget_BSTArrayHeapAllocator_ctor {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_CombatUnreachableTarget_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_CombatUnreachableTarget_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_CombatUnreachableTarget_BSTArrayHeapAllocator_ctor

// @f4 0x141090b80
namespace ns_BSTArray_UnreachableLocation_BSTArrayHeapAllocator_ctor {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_UnreachableLocation_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_UnreachableLocation_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_UnreachableLocation_BSTArrayHeapAllocator_ctor

// @f4 0x141090c80
namespace ns_BSTArray_NiPointer_CombatThreat_BSScrapArrayAllocator_dtor {
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// src: RTTI (class key)
class CombatThreat : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};


// BSTArray<NiPointer<CombatThreat>, BSScrapArrayAllocator>
struct NiPointerCombatThreatArray : BSScrapArrayAllocator, BSTArrayBase {
    void BSTArray_NiPointer_CombatThreat_BSScrapArrayAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: releases every item, frees the block, then runs the base destructor.
void NiPointerCombatThreatArray::BSTArray_NiPointer_CombatThreat_BSScrapArrayAllocator_dtor()
{
    if (data) {
        NiPointer<CombatThreat>* items = (NiPointer<CombatThreat>*)data;
        uint32_t count = size;
        for (uint32_t i = 0; i < count; i++) {
            items[i].~NiPointer<CombatThreat>();
        }
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSTArray_NiPointer_CombatThreat_BSScrapArrayAllocator_dtor

// @f4 0x141090cf0
namespace ns_BSTArray_NiPointer_CombatThreat_BSTArrayHeapAllocator_dtor {
struct RefBase {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem { RefBase* obj; };

struct ScrapArr {
    Elem* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_NiPointer_CombatThreat_BSTArrayHeapAllocator_dtor();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr::BSTArray_NiPointer_CombatThreat_BSTArrayHeapAllocator_dtor() {
    Elem* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(&size);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace ns_BSTArray_NiPointer_CombatThreat_BSTArrayHeapAllocator_dtor

// @f4 0x141090d60
namespace ns_BSTArray_CombatUnreachableTarget_BSTArrayHeapAllocator_dtor {
struct CombatUnreachableTarget;  // CombatUnreachableTarget
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<CombatUnreachableTarget, BSTArrayHeapAllocator>
struct CombatUnreachableTargetArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_CombatUnreachableTarget_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CombatUnreachableTargetArray::BSTArray_CombatUnreachableTarget_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_CombatUnreachableTarget_BSTArrayHeapAllocator_dtor

// @f4 0x141090da0
namespace ns_BSTArray_UnreachableLocation_BSTArrayHeapAllocator_dtor {
struct UnreachableLocation;  // UnreachableLocation
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<UnreachableLocation, BSTArrayHeapAllocator>
struct UnreachableLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_UnreachableLocation_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void UnreachableLocationArray::BSTArray_UnreachableLocation_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_UnreachableLocation_BSTArrayHeapAllocator_dtor

// @f4 0x141090e40
namespace ns_NiPointer_CombatThreat_operator_assign_CombatState {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_CombatThreat_operator_assign_CombatState(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace ns_NiPointer_CombatThreat_operator_assign_CombatState

// @f4 0x141090e80
namespace ns_NiPointer_CombatThreat_operator_assign_CombatState_2 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_CombatThreat_operator_assign_CombatState_2(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_CombatThreat_operator_assign_CombatState_2

// @f4 0x141090fc0
namespace ns_NiPointer_CombatThreat_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct RefCounted {
    virtual void Destroy();
    virtual void DeleteThis();
    uint32_t refCount;
};

struct Holder {
    RefCounted* object;
};

// Releases the held object, then frees the holder when the low flag bit is set.
Holder* NiPointer_CombatThreat_scalar_deleting_dtor(Holder* holder, uint32_t flags)
{
    RefCounted* object = holder->object;
    if (object) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0)
            object->DeleteThis();
    }

    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, holder, 0);
    }

    return holder;
}
}   // namespace ns_NiPointer_CombatThreat_scalar_deleting_dtor

// @f4 0x141091040
namespace ns_BSTArray_NiPointer_CombatThreat_BSTArrayHeapAllocator_Add {
// The same machine code as BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator>::Add(NiPointer<NiAVObject>&) (0x140174a10); the declarations below are named after that copy's types.

// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }

    long refCount;
};

// src: RTTI (class key)
class NiAVObject : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    NiPointer(const NiPointer& other) : object(other.object)
    {
        T* pointer = other.object;
        if (pointer) {
            pointer->IncRefCount();
        }
        object = pointer;
    }

    T* object;
};

// BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>
struct NiAVObjectNiPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_NiPointer_CombatThreat_BSTArrayHeapAllocator_Add(const NiPointer<NiAVObject>& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t NiAVObjectNiPtrArray::BSTArray_NiPointer_CombatThreat_BSTArrayHeapAllocator_Add(const NiPointer<NiAVObject>& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiPointer<NiAVObject>));
    if (index != (uint32_t)-1) {
        new (&static_cast<NiPointer<NiAVObject>*>(data)[index]) NiPointer<NiAVObject>(item);
    }
    return index;
}
}   // namespace ns_BSTArray_NiPointer_CombatThreat_BSTArrayHeapAllocator_Add

// @f4 0x1410910b0
namespace ns_BSTArray_NiPointer_CombatThreat_BSTArrayHeapAllocator_AddUninitialized {
struct NiPointerCombatThreat;  // NiPointer<CombatThreat>

// BSTArray<NiPointer<CombatThreat>, BSTArrayHeapAllocator>
struct NiPointerCombatThreatArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerCombatThreatArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<CombatThreat>) */);
}
}   // namespace ns_BSTArray_NiPointer_CombatThreat_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1410910f0
namespace ns_BSTArray_CombatUnreachableTarget_BSTArrayHeapAllocator_AddUninitialized {
struct CombatUnreachableTarget;  // CombatUnreachableTarget

// BSTArray<CombatUnreachableTarget, BSTArrayHeapAllocator>
struct CombatUnreachableTargetArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CombatUnreachableTargetArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(CombatUnreachableTarget) */);
}
}   // namespace ns_BSTArray_CombatUnreachableTarget_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x141091130
namespace ns_BSTArray_UnreachableLocation_BSTArrayHeapAllocator_AddUninitialized {
struct UnreachableLocation;  // UnreachableLocation

// BSTArray<UnreachableLocation, BSTArrayHeapAllocator>
struct UnreachableLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t UnreachableLocationArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(UnreachableLocation) */);
}
}   // namespace ns_BSTArray_UnreachableLocation_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1410911c0
namespace ns_BSTArray_NiPointer_CombatThreat_BSScrapArrayAllocator_Clear {
struct RefCountedObject {
    virtual void DeleteThis();
    virtual void DeleteThisWithFlag();
    uint32_t refCount;

    uint32_t DecRefCount()
    {
        uint32_t count = static_cast<uint32_t>(_InterlockedDecrement(reinterpret_cast<long*>(&refCount)));
        if (count == 0) {
            DeleteThisWithFlag();
        }
        return count;
    }
};

struct RefCountedArray {
    uint64_t field_00;
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSScrapArrayAllocator_Deallocate(void*);

void BSTArray_NiPointer_CombatThreat_BSScrapArrayAllocator_Clear(RefCountedArray* array, bool freeMemory)
{
    if (array->allocator.data) {
        uint32_t count = array->base.size;
        if (count != 0) {
            size_t remaining = count;
            RefCountedObject** entry = static_cast<RefCountedObject**>(array->allocator.data);
            do {
                RefCountedObject* object = *entry;
                if (object) {
                    object->DecRefCount();
                }
                ++entry;
            } while (--remaining != 0);
        }
        if (freeMemory) {
            BSScrapArrayAllocator_Deallocate(array);
        }
        array->base.size = 0;
    }
}
}   // namespace ns_BSTArray_NiPointer_CombatThreat_BSScrapArrayAllocator_Clear

// @f4 0x141091240
namespace ns_BSTArray_NiPointer_CombatThreat_BSTArrayHeapAllocator_Clear {
struct RefBase {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem8 {
    RefBase* obj;
};
struct Elem16 {
    RefBase* obj;
    uint64_t unk08;
};

struct ScrapArr {
    Elem8* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_NiPointer_CombatThreat_BSTArrayHeapAllocator_Clear(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr::BSTArray_NiPointer_CombatThreat_BSTArrayHeapAllocator_Clear(bool freeMem) {
    Elem8* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (freeMem) {
            BSTArrayHeapAllocator_Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_NiPointer_CombatThreat_BSTArrayHeapAllocator_Clear

// @f4 0x1410912c0
namespace ns_BSTArray_CombatUnreachableTarget_BSTArrayHeapAllocator_Clear {
struct CombatUnreachableTarget;  // CombatUnreachableTarget

// BSTArray<CombatUnreachableTarget, BSTArrayHeapAllocator>
struct CombatUnreachableTargetArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CombatUnreachableTargetArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_CombatUnreachableTarget_BSTArrayHeapAllocator_Clear

// @f4 0x1410912f0
namespace ns_BSTArray_UnreachableLocation_BSTArrayHeapAllocator_Clear {
struct UnreachableLocation;  // UnreachableLocation

// BSTArray<UnreachableLocation, BSTArrayHeapAllocator>
struct UnreachableLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void UnreachableLocationArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_UnreachableLocation_BSTArrayHeapAllocator_Clear

// @f4 0x141091350
namespace ns_BSTArray_ConstructDefaultItems_CombatUnreachableTarget {
struct Position3 {
    float x, y, z;
    Position3(const Position3 &src) : x(src.x), y(src.y), z(src.z) {}
};

struct EntryHandle {
    unsigned value;
    EntryHandle(const EntryHandle &other) : value(other.value) {}
};
extern EntryHandle BSUntypedPointerHandle_21_5_hNull;
struct PlacementInfo {
    Position3 point;
    void *object;
    PlacementInfo(const PlacementInfo &other) : point(other.point), object(other.object) {}
};
extern PlacementInfo BGSWorldLocation_INVALID;
extern float AITimer_fTimer;

struct PositionEntry {
    EntryHandle handle;
    PlacementInfo placement;
    float initialValue;
    float amount;

    PositionEntry() : handle(BSUntypedPointerHandle_21_5_hNull), placement(BGSWorldLocation_INVALID), initialValue(0.0f), amount(AITimer_fTimer) {}
};

void BSTArray_ConstructDefaultItems_CombatUnreachableTarget(PositionEntry **storage, unsigned first, unsigned count) {
    PositionEntry *next = *storage + first;
    for (unsigned i = 0; i < count; ++i, ++next)
        new (next) PositionEntry;
}
}   // namespace ns_BSTArray_ConstructDefaultItems_CombatUnreachableTarget

// @f4 0x141091560
namespace ns_BSTArray_UnreachableLocation_BSTArrayHeapAllocator_ConstructDefaultItems {
struct NiPoint3 {
    float x, y, z;
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
};

extern const NiPoint3 NiPoint3_ZERO;

struct Location {
    NiPoint3 point;
    void* cell;
    Location() : point(NiPoint3_ZERO), cell(0) {}
};

class UnreachableLocation {
public:
    UnreachableLocation() : location(), value(0) {}
private:
    Location location;
    unsigned value;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x141091560
void BSTArray<UnreachableLocation, BSTArrayHeapAllocator>::ConstructDefaultItems(
    unsigned aiStartIndex, unsigned aiCount)
{
    UnreachableLocation* next = static_cast<UnreachableLocation*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) UnreachableLocation;
}
}   // namespace ns_BSTArray_UnreachableLocation_BSTArrayHeapAllocator_ConstructDefaultItems

// @f4 0x1410915b0
namespace ns_BSTArray_NiPointer_CombatThreat_BSScrapArrayAllocator_DestructItems {
class RefCounted { public: virtual ~RefCounted(); virtual void DeleteThis(); volatile long refCount; };
struct RefPtrArray { void* owner; RefCounted** data; void ReleaseRange(uint32_t index, uint32_t count); };
void RefPtrArray::ReleaseRange(uint32_t index, uint32_t count) { RefCounted** p = data + index; for (uint32_t i = 0; i < count; i++) { RefCounted* o = p[i]; if (o && _InterlockedDecrement(&o->refCount) == 0) o->DeleteThis(); } }
}   // namespace ns_BSTArray_NiPointer_CombatThreat_BSScrapArrayAllocator_DestructItems

// @f4 0x141091600
namespace ns_BSTArray_NiPointer_CombatThreat_BSTArrayHeapAllocator_DestructItems {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void BSTArray_NiPointer_CombatThreat_BSTArrayHeapAllocator_DestructItems(RefCounted*** apThis, unsigned int auiStart, unsigned int auiCount)
{
	RefCounted** ppEntry = *apThis + auiStart;
	for (unsigned int i = 0; i < auiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace ns_BSTArray_NiPointer_CombatThreat_BSTArrayHeapAllocator_DestructItems

// @f4 0x141091680
namespace ns_CombatGroup_GetMemberCombatStrength {
struct Object;

struct Object
{
	char pad00[0x88];
	float f88;
};

void CombatGroup_UpdateCombatStrength();

float CombatGroup_GetMemberCombatStrength(Object* apThis)
{
	CombatGroup_UpdateCombatStrength();
	return apThis->f88;
}
}   // namespace ns_CombatGroup_GetMemberCombatStrength

// @f4 0x1410916a0
namespace ns_CombatGroup_GetTargetCombatStrength {
struct Object;

struct Object
{
	char pad00[0x94];
	float f94;
};

void CombatGroup_UpdateCombatStrength();

float CombatGroup_GetTargetCombatStrength(Object* apThis)
{
	CombatGroup_UpdateCombatStrength();
	return apThis->f94;
}
}   // namespace ns_CombatGroup_GetTargetCombatStrength

// @f4 0x1410916c0
namespace ns_BSTArray_NiPointer_CombatThreat_BSTArrayHeapAllocator_MoveItems {
struct NiPointerCombatThreat;  // NiPointer<CombatThreat>

// BSTArray<NiPointer<CombatThreat>, BSTArrayHeapAllocator>
struct NiPointerCombatThreatArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void NiPointerCombatThreatArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(NiPointer<CombatThreat>) */);
}
}   // namespace ns_BSTArray_NiPointer_CombatThreat_BSTArrayHeapAllocator_MoveItems

// @f4 0x1410916f0
namespace ns_BSTArray_CombatUnreachableTarget_BSTArrayHeapAllocator_MoveItems {
struct CombatUnreachableTarget;  // CombatUnreachableTarget

// BSTArray<CombatUnreachableTarget, BSTArrayHeapAllocator>
struct CombatUnreachableTargetArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void CombatUnreachableTargetArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 40  /* sizeof(CombatUnreachableTarget) */);
}
}   // namespace ns_BSTArray_CombatUnreachableTarget_BSTArrayHeapAllocator_MoveItems

// @f4 0x141091720
namespace ns_BSTArray_UnreachableLocation_BSTArrayHeapAllocator_MoveItems {
struct UnreachableLocation;  // UnreachableLocation

// BSTArray<UnreachableLocation, BSTArrayHeapAllocator>
struct UnreachableLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void UnreachableLocationArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 32  /* sizeof(UnreachableLocation) */);
}
}   // namespace ns_BSTArray_UnreachableLocation_BSTArrayHeapAllocator_MoveItems

// @f4 0x141091890
namespace ns_BSTArray_CombatUnreachableTarget_BSTArrayHeapAllocator_Remove {
void BSTArray_CombatUnreachableTarget_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 40);
        array->elements.size -= count;
    }
}
}   // namespace ns_BSTArray_CombatUnreachableTarget_BSTArrayHeapAllocator_Remove

// @f4 0x1410918f0
namespace ns_BSTArray_NiPointer_CombatThreat_BSTArrayHeapAllocator_RemoveFast {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A BSTArray of counted pointers.
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
	void BSTArray_NiPointer_CombatThreat_BSTArrayHeapAllocator_RemoveFast(uint32_t a_index, uint32_t a_count);
};

// Removes a_count elements from a_index: releases them, then moves the last elements of the array into the gap.
void PointerArray::BSTArray_NiPointer_CombatThreat_BSTArrayHeapAllocator_RemoveFast(uint32_t a_index, uint32_t a_count)
{
	uint32_t tail = size - a_index - a_count;
	uint32_t moveCount = tail < a_count ? tail : a_count;
	NiPointer<NiRefObject>* items = static_cast<NiPointer<NiRefObject>*>(data) + a_index;
	for (uint32_t i = 0; i < a_count; ++i)
		items[i].Release();
	MoveItems(data, a_index, size - moveCount, moveCount, sizeof(NiPointer<NiRefObject>));
	size -= a_count;
}
}   // namespace ns_BSTArray_NiPointer_CombatThreat_BSTArrayHeapAllocator_RemoveFast

// @f4 0x141091990
namespace ns_BSTArray_UnreachableLocation_BSTArrayHeapAllocator_RemoveFast {
void BSTArray_UnreachableLocation_BSTArrayHeapAllocator_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 32);
    array->elements.size -= count;
}
}   // namespace ns_BSTArray_UnreachableLocation_BSTArrayHeapAllocator_RemoveFast

// @f4 0x141091a00
namespace ns_BSTArray_NiPointer_CombatThreat_BSTArrayHeapAllocator_SetAllocSize {
struct NiPointerCombatThreat;  // NiPointer<CombatThreat>
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<NiPointer<CombatThreat>, BSTArrayHeapAllocator>
struct NiPointerCombatThreatArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void NiPointerCombatThreatArray::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, newSize, 8  /* sizeof(NiPointer<CombatThreat>) */);
}
}   // namespace ns_BSTArray_NiPointer_CombatThreat_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x141091a60
namespace ns_BSTArray_NiPointer_CombatThreat_BSTArrayHeapAllocator_SetSize {
// src: PC_PDB_2019 0x141b10ff0 (BSTArrayHeapAllocator::Allocate; the shared header does not declare it yet)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// src: PC_PDB_2019 0x141b11070 (BSTArrayHeapAllocator::Reallocate; the shared header does not declare it yet)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// The base of the engine's reference-counted objects.  src: PC_PDB_2019 (class name)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    NiPointer() : object(0) {}

    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

// src: PC_PDB_2019 (class name)
class CombatThreat : public NiRefObject
{
};

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t newSize);

private:
    // src: PC_PDB_2019
    void ConstructDefaultItems(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data) + index;
        for (uint32_t i = 0; i < count; ++i) {
            new (&items[i]) T();
        }
    }
    // src: PC_PDB_2019
    void DestructItems(uint32_t index, uint32_t count);
};

// Sets the element count, growing the block and building or destroying elements as needed.
// src: PC_PDB_2019 0x141091a60
template <class T, class Allocator>
bool BSTArray<T, Allocator>::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > this->capacity) {
        if (this->capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, newSize, sizeof(T));
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, sizeof(T));
        }
        if (result) {
            ConstructDefaultItems(size, newSize - size);
        }
    } else if (newSize < size) {
        DestructItems(newSize, size - newSize);
    } else {
        ConstructDefaultItems(size, newSize - size);
    }
    if (result) {
        size = newSize;
    }
    return result;
}

template bool BSTArray<NiPointer<CombatThreat> , BSTArrayHeapAllocator>::SetSize(uint32_t);
}   // namespace ns_BSTArray_NiPointer_CombatThreat_BSTArrayHeapAllocator_SetSize

// @f4 0x141091b90
namespace ns_BSTArray_CombatUnreachableTarget_BSTArrayHeapAllocator_SetSize {
struct CombatUnreachableTarget;  // CombatUnreachableTarget
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<CombatUnreachableTarget, BSTArrayHeapAllocator>
struct CombatUnreachableTargetArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
    // BSTArray::ConstructItems  // src: modding community (Buffout 4 PDB)
    void BSTArray_ConstructDefaultItems_CombatUnreachableTarget(uint32_t start, uint32_t count);
};

// Sets the item count, growing the block when needed and constructing the new items (the items need no
// destructor); false when the block could not grow.
bool CombatUnreachableTargetArray::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, newSize, 40  /* sizeof(CombatUnreachableTarget) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, 40  /* sizeof(CombatUnreachableTarget) */);
        }
        if (result) {
            BSTArray_ConstructDefaultItems_CombatUnreachableTarget(size, newSize - size);
        }
    } else if (newSize >= size) {
        BSTArray_ConstructDefaultItems_CombatUnreachableTarget(size, newSize - size);
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace ns_BSTArray_CombatUnreachableTarget_BSTArrayHeapAllocator_SetSize

// @f4 0x141091c30
namespace ns_BSTArray_UnreachableLocation_BSTArrayHeapAllocator_SetSize {
struct UnreachableLocation;  // UnreachableLocation
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<UnreachableLocation, BSTArrayHeapAllocator>
struct UnreachableLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
    // BSTArray::ConstructItems  // src: modding community (Buffout 4 PDB)
    void BSTArray_UnreachableLocation_BSTArrayHeapAllocator_ConstructDefaultItems(uint32_t start, uint32_t count);
};

// Sets the item count, growing the block when needed and constructing the new items (the items need no
// destructor); false when the block could not grow.
bool UnreachableLocationArray::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, newSize, 32  /* sizeof(UnreachableLocation) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, 32  /* sizeof(UnreachableLocation) */);
        }
        if (result) {
            BSTArray_UnreachableLocation_BSTArrayHeapAllocator_ConstructDefaultItems(size, newSize - size);
        }
    } else if (newSize >= size) {
        BSTArray_UnreachableLocation_BSTArrayHeapAllocator_ConstructDefaultItems(size, newSize - size);
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace ns_BSTArray_UnreachableLocation_BSTArrayHeapAllocator_SetSize
