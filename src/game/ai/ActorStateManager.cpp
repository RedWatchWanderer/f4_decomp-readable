// Functions of game/ai/ActorStateManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "NiPoint3.h"

// @f4 0x140e23970
namespace ns_lambda_3917b636_operator_call_ActorStateManager {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_operator_call_ActorStateManager(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_3917b636_operator_call_ActorStateManager

// @f4 0x140e239c0
namespace ns_lambda_4b841932_operator_call_ActorStateManager {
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
bool lambda_4b841932_operator_call_ActorStateManager(void* context, Entry** item)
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
}   // namespace ns_lambda_4b841932_operator_call_ActorStateManager

// @f4 0x140e23a10
namespace ns_ActorStateManger_SetSitSleepState {
struct Object;

class Member128_Object
{
public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35(unsigned int);
	char data[0x1d0];
};

struct Object
{
	char pad00[0x128];
	Member128_Object k128;
	unsigned __int64 u300;
};

unsigned int Actor_GetProcessLevel();
void AIProcess_SetSitSleepState(unsigned __int64, Object*, unsigned int);

void ActorStateManger_SetSitSleepState(Object* apThis, unsigned int auiArg1)
{
	if (apThis)
	{
	unsigned __int64 v0 = apThis->u300;
	if (v0)
	{
	unsigned int r0 = Actor_GetProcessLevel();
	if ((int)((unsigned int)r0) <= 1)
	{
	AIProcess_SetSitSleepState(v0, apThis, (unsigned int)auiArg1);
	return;
	}
	}
	apThis->k128.V35((unsigned int)auiArg1);
	}
}
}   // namespace ns_ActorStateManger_SetSitSleepState

// @f4 0x140e23a90
namespace ns_ActorStateManager_TestAction {
struct BGSEquipIndex { unsigned int index; };

struct TESAmmo {
    char ammoData[0x16c];
    unsigned char flags;
};

struct TESObjectWEAP {
    char weapHeader[0x200];
    TESAmmo* defaultAmmo;
    char weapData[0x2cf - 0x208];
    unsigned char animType;
};

struct TBO_InstanceData {
    virtual void Destroy(unsigned flags);
    volatile long refCount;
    char instanceData[0x68 - 12];
    TESAmmo* ammo;
};

struct BGSObjectInstanceWeap {
    TESObjectWEAP* weapon;
    TBO_InstanceData* instanceData;

    void Release() {
        TBO_InstanceData* held = instanceData;
        if (held && !_InterlockedDecrement(&held->refCount)) {
            held->Destroy(1);
        }
    }

    TESAmmo* GetAmmo() const {
        return instanceData ? instanceData->ammo : weapon->defaultAmmo;
    }
};

struct Actor {
    char formHeader[0x1a];
    unsigned char formType;
    char refData[0x48 - 0x1b];
    void** graphMethods;
    void* graphState;
    void** valueMethods;
    char actorData[0x128 - 0x60];
    void** stateMethods;
    unsigned flags1;
    unsigned flags2;
    char processData[0x300 - 0x138];
    void* process;

    int WeaponState() const {
        return static_cast<int>((flags2 >> 1) & 7);
    }

    float GetActorValue(void* apAVInfo) {
        typedef float (*GetFn)(void*, void*);
        return reinterpret_cast<GetFn>(valueMethods[1])(&valueMethods, apAVInfo);
    }
};

struct PipboyManager {
    char stateData[0x1a8];
    unsigned pipboyMode;
    char flagsData[0x1c6 - 0x1ac];
    bool isOpen;
    bool isOpening;
};

extern PipboyManager* BSTSingletonSDMBase_pinstanceS_76;
extern Actor* TESObjectREFR_pPlayerRefr;
extern void* BSTSingletonSDMBase_pinstanceS_20;
extern void* sNoAmmo_uValue_str;

extern void** BSTSingletonImplicit_ActorValue_QInstance();
extern void** BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
extern void* AnimationSystemUtils_GetDefaultObjectForActionInitializeToBaseState();
extern void* AnimationSystemUtils_GetDefaultObjectForActionInstantInitializeToBaseState();
extern bool Actor_ShouldBeRagdolled(Actor*);
extern bool Actor_CanDrawWeapon(Actor*);
extern bool Actor_IsOnMount(Actor*);
extern bool Actor_IsInAir(Actor*);
extern bool Actor_FightsInWater(Actor*);
extern bool ActorState_DoGetMoveModeBits(void*, unsigned);
extern void* Actor_GetActionCostActorValue(Actor*);
extern bool BSInputEnableManager_OtherEventEnabled_u_int(void*, unsigned);
extern bool BSInputEnableManager_UserEventEnabled_u_int(void*, unsigned);
extern BGSObjectInstanceWeap* Actor_GetCurrentWeapon(Actor*, BGSObjectInstanceWeap*, BGSEquipIndex);
extern unsigned Actor_GetAttackState(Actor*, BGSEquipIndex);
extern TESAmmo* Actor_GetCurrentAmmo(Actor*, BGSEquipIndex);
extern unsigned Actor_GetCurrentAmmoCount(Actor*, BGSEquipIndex);
extern void SendHUDMessage_ShowHUDMessage(void*, unsigned, bool, bool);

struct ReloadEquipVisitor {
    bool* pbCanReload;
    Actor** ppActor;
};

extern void AIProcess_ForEachEquippedItem_lambda_febc7d42(void*, unsigned char, ReloadEquipVisitor**);

class BGSActionData {
public:
    void* vftable;
    Actor* source;
    void* target;
    void* action;
    unsigned actionFlags;
    BGSEquipIndex equipIndex;
    char outputData[0x38 - 0x28];
    int result;
    char tailData[96 - 0x3c];

    bool IsDefaultAction(unsigned auiIndex) const {
        void* pAction = action;
        return pAction == BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()[auiIndex];
    }

    bool IsSpecialAction(void* (*apLookup)()) const {
        void* pAction = action;
        return pAction == apLookup();
    }
};

extern void ActorStateManager_SetStatesBeforeAction(BGSActionData&);
extern void ActorStateManager_SetStatesAfterAction(BGSActionData&, bool);

namespace ActorStateManager {
    // src: PC_PDB_2019 0x140e23a90
    bool TestAction(BGSActionData& arData);
}

bool ActorStateManager::TestAction(BGSActionData& arData) {
    bool bAllowed = true;
    if (arData.source) {
        Actor* pactor = arData.source->formType == 0x41 ? arData.source : 0;
        bool bSpecial = false;
        if (pactor && (Actor_ShouldBeRagdolled(pactor) || ((pactor->flags1 >> 21 & 15) - 5 <= 1))) {
            bSpecial = arData.IsDefaultAction(107) || arData.IsDefaultAction(110);
            if (!arData.IsDefaultAction(108) && !arData.IsDefaultAction(95) && !arData.IsDefaultAction(96) &&
                !arData.IsSpecialAction(AnimationSystemUtils_GetDefaultObjectForActionInitializeToBaseState) && !arData.IsSpecialAction(AnimationSystemUtils_GetDefaultObjectForActionInstantInitializeToBaseState) && !bSpecial) {
                ActorStateManager_SetStatesBeforeAction(arData);
                ActorStateManager_SetStatesAfterAction(arData, false);
                bAllowed = false;
            }
        }
        bool bisGraphAnimated = false;
        if (pactor && (!Actor_ShouldBeRagdolled(pactor) || (bAllowed && !bSpecial)) &&
            !arData.IsSpecialAction(AnimationSystemUtils_GetDefaultObjectForActionInitializeToBaseState) && !arData.IsSpecialAction(AnimationSystemUtils_GetDefaultObjectForActionInstantInitializeToBaseState)) {
            typedef bool (*GetGraphVarBoolFn)(void*, unsigned, bool*);
            if (reinterpret_cast<GetGraphVarBoolFn>(arData.source->graphMethods[17])(&arData.source->graphMethods, 7, &bisGraphAnimated) &&
                bisGraphAnimated && static_cast<bool>((pactor->flags2 >> 21) & 1)) {
                ActorStateManager_SetStatesBeforeAction(arData);
                ActorStateManager_SetStatesAfterAction(arData, false);
                bAllowed = false;
            }
        }
        if (pactor && pactor == TESObjectREFR_pPlayerRefr && (BSTSingletonSDMBase_pinstanceS_76->isOpen || BSTSingletonSDMBase_pinstanceS_76->isOpening || BSTSingletonSDMBase_pinstanceS_76->pipboyMode) &&
            !arData.IsDefaultAction(127) && !arData.IsDefaultAction(128) && !arData.IsDefaultAction(129) && !arData.IsDefaultAction(130) &&
            !arData.IsDefaultAction(131) && !arData.IsDefaultAction(132) && !arData.IsDefaultAction(133) && !arData.IsDefaultAction(134) &&
            !arData.IsDefaultAction(135) && !arData.IsDefaultAction(136) && !arData.IsDefaultAction(137) && !arData.IsDefaultAction(138) &&
            !arData.IsDefaultAction(139) && !arData.IsDefaultAction(140) &&
            !arData.IsSpecialAction(AnimationSystemUtils_GetDefaultObjectForActionInitializeToBaseState) && !arData.IsSpecialAction(AnimationSystemUtils_GetDefaultObjectForActionInstantInitializeToBaseState)) {
            ActorStateManager_SetStatesBeforeAction(arData);
            ActorStateManager_SetStatesAfterAction(arData, false);
            bAllowed = false;
        }
        if (pactor && bAllowed) {
            if (arData.IsDefaultAction(58)) {
                if (!(pactor->GetActorValue(Actor_GetActionCostActorValue(pactor)) > 0.0f) ||
                    (pactor && pactor == TESObjectREFR_pPlayerRefr && (!BSInputEnableManager_OtherEventEnabled_u_int(BSTSingletonSDMBase_pinstanceS_20, 0x400) || !BSInputEnableManager_UserEventEnabled_u_int(BSTSingletonSDMBase_pinstanceS_20, 1)))) {
                    arData.result = -1;
                    bAllowed = false;
                }
            } else if (arData.IsDefaultAction(60)) {
                if (!Actor_CanDrawWeapon(pactor) && pactor->WeaponState() < 3) {
                    arData.result = -1;
                    bAllowed = false;
                }
            } else if (arData.IsDefaultAction(37)) {
                BGSEquipIndex slot = arData.equipIndex;
                BGSObjectInstanceWeap selection;
                TESObjectWEAP* weapon = Actor_GetCurrentWeapon(pactor, &selection, slot)->weapon;
                selection.Release();
                unsigned attackState = Actor_GetAttackState(pactor, slot);
                float value = pactor->GetActorValue(BSTSingletonImplicit_ActorValue_QInstance()[1]);
                if (pactor == TESObjectREFR_pPlayerRefr && weapon && weapon->animType == 7 && attackState && !(value > 0.0f)) {
                    arData.result = -1;
                    bAllowed = false;
                }
            } else if (arData.IsDefaultAction(41)) {
                BGSEquipIndex slot = arData.equipIndex;
                BGSObjectInstanceWeap selection;
                TESObjectWEAP* weapon = Actor_GetCurrentWeapon(pactor, &selection, slot)->weapon;
                selection.Release();
                if (weapon && weapon->animType == 7 && pactor->WeaponState() >= 3 && !Actor_GetCurrentAmmo(pactor, slot) && !static_cast<bool>((pactor->flags2 >> 4) & 1)) {
                    arData.result = -1;
                    bAllowed = false;
                    if (pactor == TESObjectREFR_pPlayerRefr) {
                        SendHUDMessage_ShowHUDMessage(sNoAmmo_uValue_str, 0, true, true);
                    }
                }
            } else if (arData.IsDefaultAction(117) || arData.IsDefaultAction(120) || arData.IsDefaultAction(118) || arData.IsDefaultAction(119)) {
                BGSEquipIndex slot = arData.equipIndex;
                BGSObjectInstanceWeap selection;
                Actor_GetCurrentWeapon(pactor, &selection, slot);
                TESAmmo* equipped = Actor_GetCurrentAmmo(pactor, slot);
                bool bCorrectType = selection.weapon && selection.weapon->animType == 9;
                bool bHasAmmo = selection.weapon && selection.GetAmmo();
                bool bSameAmmo = selection.weapon && equipped && selection.GetAmmo() == equipped;
                bool bHasCount = Actor_GetCurrentAmmoCount(pactor, slot) != 0;
                if (!bCorrectType || (bHasAmmo && (!bSameAmmo || !bHasCount))) {
                    arData.result = -1;
                    bAllowed = false;
                }
                if (pactor == TESObjectREFR_pPlayerRefr && bCorrectType && bHasAmmo && !bSameAmmo &&
                    (static_cast<unsigned char>(~static_cast<unsigned char>(selection.GetAmmo()->flags >> 1)) & 1)) {
                    SendHUDMessage_ShowHUDMessage(sNoAmmo_uValue_str, 0, true, true);
                }
                selection.Release();
            } else if (arData.IsDefaultAction(112) && pactor->process) {
                bool bcanReload = false;
                ReloadEquipVisitor visitor = { &bcanReload, &pactor };
                ReloadEquipVisitor* callback = &visitor;
                AIProcess_ForEachEquippedItem_lambda_febc7d42(pactor->process, 43, &callback);
                if (!bcanReload) {
                    arData.result = -1;
                    bAllowed = false;
                }
            } else if (arData.IsDefaultAction(52) && (pactor->flags2 & 0x3800) != 0x800 && (Actor_IsOnMount(pactor) || Actor_IsInAir(pactor))) {
                arData.result = -1;
                bAllowed = false;
            } else if (arData.IsDefaultAction(122) && ActorState_DoGetMoveModeBits(&pactor->stateMethods, 0x400) && !Actor_FightsInWater(pactor)) {
                arData.result = -1;
                bAllowed = false;
            }
        }
    } else {
        bAllowed = false;
    }
    return bAllowed;
}
}   // namespace ns_ActorStateManager_TestAction

// @f4 0x140e24460
namespace ns_ActorStateManager_SetStatesBeforeAction {
// src: RTTI and form header layout.
struct TESForm
{
    enum FormType
    {
        kAction = 6
    };

    const void* vtable;
    const void* sourceFiles;
    uint32_t flags;
    uint32_t formID;
    uint16_t runtimeFlags;
    uint8_t formType;
};

// src: RTTI and the reference's animation graph interface.
struct IAnimationGraphManagerHolder
{
    const void* vtable;
};

// src: RTTI and the reference event sink interfaces.
struct TESObjectREFR : TESForm
{
    const void* handleObjectVtable;
    uint32_t handleRefCount;
    const void* activeGraphEventSinkVtable;
    const void* animationGraphEventSinkVtable;
    const void* inventoryEventSinkVtable;
    IAnimationGraphManagerHolder animationGraphHolder;
};

// src: RTTI and the positions of the default forms in the manager.
struct BGSDefaultObjectManager : TESForm
{
    enum ObjectIndex
    {
        kActionIndex45 = 45,
        kActionIndex46 = 46,
        kActionIndex94 = 94,
        kActionIndex95 = 95,
        kActionIndex96 = 96,
        kActionIndex97 = 97,
        kActionIndex98 = 98,
        kActionIndex99 = 99,
        kActionIndex100 = 100,
        kActionIndex101 = 101,
        kActionIndex102 = 102
    };

    TESForm* objects[kActionIndex102 + 1];
};

// src: RTTI and the source, target and action carried by an action input.
struct TESActionData
{
    const void* vtable;
    TESObjectREFR* source;
    TESObjectREFR* target;
    TESForm* action;

    void ActorStateManager_SetStatesBeforeAction();
};

struct BSFixedString;
struct PlayerCharacter;

extern const BSFixedString FixedStrings_strSyncLocomotionState;
extern const BSFixedString FixedStrings_strSyncTurnState;
extern const BSFixedString FixedStrings_strSyncForwardState;
extern const BSFixedString FixedStrings_strSyncStrafeState;
extern const BSFixedString FixedStrings_strSyncJumpState;
extern const BSFixedString FixedStrings_strSyncSwimState;
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;
extern PlayerCharacter* pPlayer_2;
extern TESForm* ActionSwimStop_pForm;
extern TESForm* ActionSwimStart_pForm;
extern __declspec(thread) uint32_t etMemContextS_2;

BGSDefaultObjectManager* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance() throw();
void IAnimationGraphManagerHolder_SetGraphVariable_BSFixedString_int(IAnimationGraphManagerHolder* holder, const BSFixedString& variable, int value) throw();
bool Actor_IsOverEncumbered(PlayerCharacter* player) throw();
void Actor_ForceUpdateCachedMovementType(PlayerCharacter* player) throw();

// src: Reasoned from the comparison of an action input with a default form.
inline bool MatchesDefaultAction(TESForm* action, BGSDefaultObjectManager::ObjectIndex index) throw()
{
    return action == BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->objects[index];
}

// src: Reasoned from the saved per-thread memory context.
struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) : previousContext(etMemContextS_2)
    {
        etMemContextS_2 = context;
    }

    ~ScopedMemoryContext()
    {
        etMemContextS_2 = previousContext;
    }

    uint32_t previousContext;
};

// src: Reasoned from the action comparisons and animation graph variable updates.
void TESActionData::ActorStateManager_SetStatesBeforeAction()
{
    const uint32_t actionGraphMemoryContext = 101;
    const ScopedMemoryContext memoryContext(actionGraphMemoryContext);

    if (source)
    {
        if (MatchesDefaultAction(action, BGSDefaultObjectManager::kActionIndex94))
        {
            IAnimationGraphManagerHolder_SetGraphVariable_BSFixedString_int(&source->animationGraphHolder, FixedStrings_strSyncLocomotionState, 1);
            if (source == TESObjectREFR_pPlayerRefr && Actor_IsOverEncumbered(pPlayer_2))
            {
                Actor_ForceUpdateCachedMovementType(pPlayer_2);
            }
        }
        else
        {
            if (MatchesDefaultAction(action, BGSDefaultObjectManager::kActionIndex95))
            {
                IAnimationGraphManagerHolder_SetGraphVariable_BSFixedString_int(&source->animationGraphHolder, FixedStrings_strSyncLocomotionState, 0);
            }
            else if (MatchesDefaultAction(action, BGSDefaultObjectManager::kActionIndex96))
            {
                IAnimationGraphManagerHolder_SetGraphVariable_BSFixedString_int(&source->animationGraphHolder, FixedStrings_strSyncTurnState, 0);
            }
            else if (MatchesDefaultAction(action, BGSDefaultObjectManager::kActionIndex98))
            {
                IAnimationGraphManagerHolder_SetGraphVariable_BSFixedString_int(&source->animationGraphHolder, FixedStrings_strSyncTurnState, 1);
            }
            else if (MatchesDefaultAction(action, BGSDefaultObjectManager::kActionIndex97))
            {
                IAnimationGraphManagerHolder_SetGraphVariable_BSFixedString_int(&source->animationGraphHolder, FixedStrings_strSyncTurnState, 2);
            }
            else if (MatchesDefaultAction(action, BGSDefaultObjectManager::kActionIndex99))
            {
                IAnimationGraphManagerHolder_SetGraphVariable_BSFixedString_int(&source->animationGraphHolder, FixedStrings_strSyncForwardState, 0);
            }
            else if (MatchesDefaultAction(action, BGSDefaultObjectManager::kActionIndex100))
            {
                IAnimationGraphManagerHolder_SetGraphVariable_BSFixedString_int(&source->animationGraphHolder, FixedStrings_strSyncForwardState, 1);
            }
            else if (MatchesDefaultAction(action, BGSDefaultObjectManager::kActionIndex102))
            {
                IAnimationGraphManagerHolder_SetGraphVariable_BSFixedString_int(&source->animationGraphHolder, FixedStrings_strSyncStrafeState, 0);
            }
            else if (MatchesDefaultAction(action, BGSDefaultObjectManager::kActionIndex101))
            {
                IAnimationGraphManagerHolder_SetGraphVariable_BSFixedString_int(&source->animationGraphHolder, FixedStrings_strSyncStrafeState, 1);
            }
            else if (MatchesDefaultAction(action, BGSDefaultObjectManager::kActionIndex45))
            {
                IAnimationGraphManagerHolder_SetGraphVariable_BSFixedString_int(&source->animationGraphHolder, FixedStrings_strSyncJumpState, 2);
            }
            else if (MatchesDefaultAction(action, BGSDefaultObjectManager::kActionIndex46))
            {
                IAnimationGraphManagerHolder_SetGraphVariable_BSFixedString_int(&source->animationGraphHolder, FixedStrings_strSyncJumpState, 0);
            }
            else
            {
                TESForm* specialAction = ActionSwimStop_pForm;
                TESForm* currentAction = action;
                if (currentAction == (specialAction && specialAction->formType == TESForm::kAction ? specialAction : nullptr))
                {
                    IAnimationGraphManagerHolder_SetGraphVariable_BSFixedString_int(&source->animationGraphHolder, FixedStrings_strSyncSwimState, 0);
                }
                else
                {
                    specialAction = ActionSwimStart_pForm;
                    if (currentAction == (specialAction && specialAction->formType == TESForm::kAction ? specialAction : nullptr))
                    {
                        IAnimationGraphManagerHolder_SetGraphVariable_BSFixedString_int(&source->animationGraphHolder, FixedStrings_strSyncJumpState, 0);
                        IAnimationGraphManagerHolder_SetGraphVariable_BSFixedString_int(&source->animationGraphHolder, FixedStrings_strSyncSwimState, 1);
                    }
                }
            }
        }
    }
}
}   // namespace ns_ActorStateManager_SetStatesBeforeAction

// @f4 0x140e24b10
namespace ns_lambda_10cda97c_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_10cda97c_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_lambda_10cda97c_operator_call

// @f4 0x140e24b40
namespace ns_lambda_376a0408_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_376a0408_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_lambda_376a0408_operator_call

// @f4 0x140e24b80
namespace ns_lambda_90ece5ea_operator_call {
// lambda_90ece5ea_operator_call: callback that decides whether a target's count goes over the
// allowed amount (scaled by two looked-up multipliers, capped by the item's limit),
// writes the answer to the caller's flag and returns 1 (keep going) while the flag is clear.

class RefCountedObject
{
public:
    virtual void DeleteThis(uint32_t flags);  // 00

    long refCount;                       // 08
};

struct CountTarget
{
    uint8_t pad000[0x168];
    uint32_t count;              // 168
};

struct TargetExtra
{
    uint8_t pad00[0x68];
    CountTarget* target;         // 68
    uint8_t pad70[0x130 - 0x70];
    uint16_t limit;              // 130
};

struct TargetOwner
{
    uint8_t pad000[0x200];
    CountTarget* target;         // 200
    uint8_t pad208[0x2c8 - 0x208];
    uint16_t limit;              // 2C8
};

struct CountLimit
{
    uint8_t pad00[0x18];
    uint32_t amount;             // 18
};

struct CountArgs
{
    TargetOwner* owner;          // 00
    TargetExtra* extra;          // 08
    uint8_t pad10[0x10];
    CountLimit* limit;           // 20
};

struct CountCallback
{
    bool* result;                // 00
    void** actor;                // 08
};

struct FloatSink
{
    float* value;                // 00
};

struct ModifierSource
{
    void* unk00;                 // 00
    RefCountedObject* object;    // 08
};

extern void* TESObjectREFR_pPlayerRefr;
extern float real_3f800000;
bool TESAmmo_GetReloadsWithAmmoRef(CountTarget* target);
void* TESObjectREFR_GetInventoryItem(void* actor, CountTarget* target);
void BGSInventoryItem_ForEachStack_lambda_81e8e7cb(void* entry, FloatSink* sink);
void BGSObjectInstance_ctor_TESForm_TBO_InstanceData(ModifierSource* source, CountTarget* target, void* extra);
void BGSEntryPoint_HandleEntryPoint(uint32_t id, void* actor, ModifierSource* source, float* value);
uint32_t TESObjectREFR_GetInventoryObjectCount(void* actor, CountTarget* target);
void SendHUDMessage_OnPlayerReloaded(void* player);

inline uint16_t ItemLimit(CountArgs* args)
{
    return args->extra ? args->extra->limit : args->owner->limit;
}

uint32_t lambda_90ece5ea_operator_call(CountCallback* self, CountArgs* args)
{
    CountTarget* target;
    if (args->owner)
        target = args->extra ? args->extra->target : args->owner->target;
    else
        target = 0;
    if (TESAmmo_GetReloadsWithAmmoRef(target))
    {
        *self->result = true;
    }
    else if (target && target->count > 0)
    {
        void* entry = TESObjectREFR_GetInventoryItem(*self->actor, target);
        if (entry)
        {
            float scale = 0.0f;
            FloatSink sink;
            sink.value = &scale;
            BGSInventoryItem_ForEachStack_lambda_81e8e7cb(entry, &sink);
            float multiplier = real_3f800000;
            ModifierSource source;
            BGSObjectInstance_ctor_TESForm_TBO_InstanceData(&source, target, 0);
            BGSEntryPoint_HandleEntryPoint(0x7d, *self->actor, &source, &multiplier);
            uint32_t allowed = (uint32_t)(multiplier * scale * (float)target->count);
            if (args->owner)
            {
                uint32_t cap = ItemLimit(args);
                if (cap < allowed)
                    allowed = cap;
            }
            *self->result = allowed > args->limit->amount;
            RefCountedObject* object = source.object;
            if (object && _InterlockedDecrement(&object->refCount) == 0)
                object->DeleteThis(1);
        }
    }
    else
    {
        uint32_t amount = args->limit->amount;
        uint32_t current = TESObjectREFR_GetInventoryObjectCount(*self->actor, target);
        uint32_t cap;
        if (args->owner && ItemLimit(args) != 0)
            cap = ItemLimit(args);
        else
            cap = target ? 0xffffffff : 0;
        if (amount < cap)
            *self->result = current > amount;
    }
    if (*self->actor == TESObjectREFR_pPlayerRefr)
        SendHUDMessage_OnPlayerReloaded(TESObjectREFR_pPlayerRefr);
    return *self->result == false;
}
}   // namespace ns_lambda_90ece5ea_operator_call

// @f4 0x140e24da0
namespace ns_lambda_81e8e7cb_operator_call {
// A list of extra data.  src: reasoned
class ExtraDataList {
public:
    float GetHealthPerc() const;
};

// A stack entry that holds an extra data list.  src: reasoned
struct StackEntry {
    uint8_t unknown00[0x18];
    ExtraDataList* extra;
};

extern const float real_3f800000;

// Raises the tracked maximum health percentage.  src: PC_PDB_2019 0x140e24da0
struct HealthMaxFunctor {
    float* maxHealth;

    int operator()(StackEntry* entry) const
    {
        float health = entry->extra->GetHealthPerc();
        if (!(health >= 0.0f)) {
            health = real_3f800000;
        }
        float current = *maxHealth;
        *maxHealth = (health > current) ? health : current;
        return 1;
    }
};

int lambda_81e8e7cb_operator_call(HealthMaxFunctor* self, StackEntry* entry)
{
    return (*self)(entry);
}
}   // namespace ns_lambda_81e8e7cb_operator_call

// @f4 0x140e24e10
namespace ns_lambda_0021e69d_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_0021e69d_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_0021e69d_operator_call

// @f4 0x140e24e90
namespace ns_lambda_1c49c661_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_23;
void BSResource_Streamer_RescheduleEntry_TES_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_1c49c661_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_TES_2(BSTSingletonSDMBase_pinstanceS_23 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_1c49c661_operator_call

// @f4 0x140e24f10
namespace ns_lambda_5c083000_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_16;
void BSResource_Streamer_RescheduleEntry_TES(void* apList, void* apObject, unsigned int auiValue);

bool lambda_5c083000_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_TES(BSTSingletonSDMBase_pinstanceS_16 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_5c083000_operator_call

// @f4 0x140e24f90
namespace ns_lambda_191be328_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_191be328_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(BSTSingletonSDMBase_pinstanceS + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_191be328_operator_call

// @f4 0x142aa7900
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorStateManager {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorStateManager();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorStateManager() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorStateManager);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorStateManager

// @f4 0x142aa7930
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ActorStateManager {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ActorStateManager()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ActorStateManager

// @f4 0x142aa7940
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_ActorStateManager {
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_ActorStateManager

// @f4 0x142aa7990
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_ActorStateManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_ActorStateManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_ActorStateManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_ActorStateManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_ActorStateManager

// @f4 0x142aa79a0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_ActorStateManager_2 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_ActorStateManager_2();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_ActorStateManager_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_ActorStateManager_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_ActorStateManager_2

// @f4 0x142aa79b0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_ActorStateManager_3 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_ActorStateManager_3();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_ActorStateManager_3()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_ActorStateManager_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_ActorStateManager_3

// @f4 0x142aa79c0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_ActorStateManager_4 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_ActorStateManager_4();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_ActorStateManager_4()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_ActorStateManager_4);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_ActorStateManager_4

// @f4 0x142aa79d0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_ActorStateManager_5 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_ActorStateManager_5();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_ActorStateManager_5()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_ActorStateManager_5);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_ActorStateManager_5

// @f4 0x142aa79e0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_ActorStateManager_6 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_ActorStateManager_6();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_ActorStateManager_6()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_ActorStateManager_6);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_ActorStateManager_6

// @f4 0x142aa79f0
namespace ns_init_DEG_15_ActorStateManager {
extern float DEG_1_ActorStateManager;
extern float real_41700000;
extern float DEG_15_ActorStateManager;

void init_DEG_15_ActorStateManager()
{
	DEG_15_ActorStateManager = real_41700000 * DEG_1_ActorStateManager;
}
}   // namespace ns_init_DEG_15_ActorStateManager

// @f4 0x142aa7a10
namespace ns_init_DEG_1_ActorStateManager {
extern float DEG_TO_RAD_ActorStateManager;
extern float DEG_1_ActorStateManager;

void init_DEG_1_ActorStateManager()
{
    DEG_1_ActorStateManager = DEG_TO_RAD_ActorStateManager;
}
}   // namespace ns_init_DEG_1_ActorStateManager

// @f4 0x142aa7a30
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_ActorStateManager {
extern unsigned char EmptyIdentifierSC_ActorStateManager[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_ActorStateManager()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_ActorStateManager, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_ActorStateManager

// @f4 0x142aa7a40
namespace ns_init_bhkConvert_fBS2HkScaleSC_ActorStateManager {
extern float fHk2BSScaleSC_ActorStateManager;
extern float fBS2HkScaleSC_ActorStateManager;

float init_bhkConvert_fBS2HkScaleSC_ActorStateManager()
{
    fBS2HkScaleSC_ActorStateManager = 1.0f / fHk2BSScaleSC_ActorStateManager;
    return 1.0f / fHk2BSScaleSC_ActorStateManager;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_ActorStateManager

// @f4 0x142aa7a60
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ActorStateManager {
extern float DEG_15_ActorStateManager;
extern float fMaxAngleToConsiderForwardC_ActorStateManager;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_ActorStateManager()
{
    fMaxAngleToConsiderForwardC_ActorStateManager = DEG_15_ActorStateManager;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ActorStateManager

// @f4 0x142aa7a80
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_ActorStateManager {
extern float DEG_15_ActorStateManager;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_ActorStateManager;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_ActorStateManager()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_ActorStateManager = DEG_15_ActorStateManager;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_ActorStateManager

// @f4 0x142aa7aa0
namespace ns_init_Movement_Constants_fSmallAngleS_ActorStateManager {
extern float DEG_1_ActorStateManager;
extern float fSmallAngleS_ActorStateManager;

void init_Movement_Constants_fSmallAngleS_ActorStateManager()
{
    fSmallAngleS_ActorStateManager = DEG_1_ActorStateManager;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_ActorStateManager

// @f4 0x142aa7ac0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ActorStateManager {
extern float DEG_1_ActorStateManager;
extern float fSmallAngleSpeedS_ActorStateManager;

void init_Movement_Constants_fSmallAngleSpeedS_ActorStateManager()
{
    fSmallAngleSpeedS_ActorStateManager = DEG_1_ActorStateManager;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ActorStateManager

// @f4 0x142aa7ae0
namespace ns_init_fsAttackRelease {
class BSFixedString;

extern BSFixedString fsAttackRelease_ActorStateManager;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_fsAttackRelease();

// src: The initializer's string literal supplies the name.
void InitializeAttackReleaseFixedString()
{
    BSFixedString_ctor_char(&fsAttackRelease_ActorStateManager, "attackRelease");
    atexit_atonexit(atexit_fsAttackRelease);
}
}   // namespace ns_init_fsAttackRelease

// @f4 0x142aa7b10
namespace ns_init_fsAttackStartAuto {
class BSFixedString;

extern BSFixedString fsAttackStartAuto;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_fsAttackStartAuto();

// src: The initializer's string literal supplies the name.
void InitializeAttackStartAutoFixedString()
{
    BSFixedString_ctor_char(&fsAttackStartAuto, "attackStartAuto");
    atexit_atonexit(atexit_fsAttackStartAuto);
}
}   // namespace ns_init_fsAttackStartAuto

// @f4 0x142aa7b40
namespace ns_init_fsAttackStartAutoOver {
class BSFixedString;

extern BSFixedString fsAttackStartAutoOver;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_fsAttackStartAutoOver();

// src: The initializer's string literal supplies the name.
void InitializeAttackStartAutoOverFixedString()
{
    BSFixedString_ctor_char(&fsAttackStartAutoOver, "attackStartAutoOver");
    atexit_atonexit(atexit_fsAttackStartAutoOver);
}
}   // namespace ns_init_fsAttackStartAutoOver

// @f4 0x142aa7b70
namespace ns_init_fsBowAttackStart {
class BSFixedString;

extern BSFixedString fsBowAttackStart_ActorStateManager;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_fsBowAttackStart();

// src: The initializer's string literal supplies the name.
void InitializeBowAttackStartFixedString()
{
    BSFixedString_ctor_char(&fsBowAttackStart_ActorStateManager, "bowAttackStart");
    atexit_atonexit(atexit_fsBowAttackStart);
}
}   // namespace ns_init_fsBowAttackStart

// @f4 0x142aa7ba0
namespace ns_init_fsReloadStart {
class BSFixedString;

extern BSFixedString fsReloadStart;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_fsReloadStart();

// src: The initializer's string literal supplies the name.
void InitializeReloadStartFixedString()
{
    BSFixedString_ctor_char(&fsReloadStart, "reloadStart");
    atexit_atonexit(atexit_fsReloadStart);
}
}   // namespace ns_init_fsReloadStart

// @f4 0x142aa7bd0
namespace ns_init_fsblockStart {
class BSFixedString;

extern BSFixedString fsblockStart_ActorStateManager;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_fsblockStart();

// src: The initializer's string literal supplies the name.
void InitializeBlockStartFixedString()
{
    BSFixedString_ctor_char(&fsblockStart_ActorStateManager, "blockStart");
    atexit_atonexit(atexit_fsblockStart);
}
}   // namespace ns_init_fsblockStart

// @f4 0x142aa7c00
namespace ns_init_fsblockStop {
class BSFixedString;

extern BSFixedString fsblockStop_ActorStateManager;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_fsblockStop();

// src: The initializer's string literal supplies the name.
void InitializeBlockStopFixedString()
{
    BSFixedString_ctor_char(&fsblockStop_ActorStateManager, "blockStop");
    atexit_atonexit(atexit_fsblockStop);
}
}   // namespace ns_init_fsblockStop

// @f4 0x142aa7c30
namespace ns_init_fspa_KillingBlow {
class BSFixedString;

extern BSFixedString fspa_KillingBlow_ActorStateManager;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_fspa_KillingBlow();

// src: The initializer's string literal supplies the name.
void InitializePaKillingBlowFixedString()
{
    BSFixedString_ctor_char(&fspa_KillingBlow_ActorStateManager, "pa_KillingBlow");
    atexit_atonexit(atexit_fspa_KillingBlow);
}
}   // namespace ns_init_fspa_KillingBlow

// @f4 0x142aa7c60
namespace ns_init_bhkConvert_vBS2HkScaleSC_ActorStateManager {
extern float fBS2HkScaleSC_ActorStateManager;
extern float vBS2HkScaleSC_ActorStateManager;
extern float vBS2HkScaleSC_m128_f32_1_ActorStateManager;
extern float vBS2HkScaleSC_m128_f32_2_ActorStateManager;

void init_bhkConvert_vBS2HkScaleSC_ActorStateManager()
{
	vBS2HkScaleSC_ActorStateManager = fBS2HkScaleSC_ActorStateManager;
	vBS2HkScaleSC_m128_f32_1_ActorStateManager = fBS2HkScaleSC_ActorStateManager;
	vBS2HkScaleSC_m128_f32_2_ActorStateManager = fBS2HkScaleSC_ActorStateManager;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_ActorStateManager

// @f4 0x142aa7c90
namespace ns_init_bhkConvert_vHk2BSScaleSC_ActorStateManager {
extern float fHk2BSScaleSC_ActorStateManager;
extern float vHk2BSScaleSC_ActorStateManager;
extern float vHk2BSScaleSC_m128_f32_1_ActorStateManager;
extern float vHk2BSScaleSC_m128_f32_2_ActorStateManager;

void init_bhkConvert_vHk2BSScaleSC_ActorStateManager()
{
	vHk2BSScaleSC_ActorStateManager = fHk2BSScaleSC_ActorStateManager;
	vHk2BSScaleSC_m128_f32_1_ActorStateManager = fHk2BSScaleSC_ActorStateManager;
	vHk2BSScaleSC_m128_f32_2_ActorStateManager = fHk2BSScaleSC_ActorStateManager;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_ActorStateManager

// @f4 0x142bdf260
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorStateManager {
// Object whose low 10 bits of the count at 0x08 are its references (BSHandleRefObject).
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    long refCountAndFlags;  // 0x08

    void DecRef()
    {
        if ((_InterlockedDecrement(&refCountAndFlags) & 0x3ff) == 0)
            DeleteThis();
    }
};

// One slot of the handle table: the object and its handle bits.
struct HandleEntry
{
    BSHandleRefObject* object;
    uint64_t handleBits;  // 0x08

    ~HandleEntry()
    {
        if (object)
            object->DecRef();
    }
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At-exit destructor of the handle table: releases every slot, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorStateManager()
{
    int i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        entry->~HandleEntry();
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorStateManager

// @f4 0x142bdf2c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_ActorStateManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_ActorStateManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_ActorStateManager

// @f4 0x142bdf2d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_ActorStateManager_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_ActorStateManager_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_ActorStateManager_2

// @f4 0x142bdf2e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_ActorStateManager_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_ActorStateManager_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_ActorStateManager_3

// @f4 0x142bdf2f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_ActorStateManager_4 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_ActorStateManager_4()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_ActorStateManager_4

// @f4 0x142bdf300
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_ActorStateManager_5 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_ActorStateManager_5()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_ActorStateManager_5

// @f4 0x142bdf310
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_ActorStateManager_6 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_ActorStateManager_6()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_ActorStateManager_6

// @f4 0x142bdf320
namespace ns_atexit_fsAttackRelease {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char fsAttackRelease_ActorStateManager;
void BSFixedString_dtor(void *object);

void atexit_fsAttackRelease() { BSFixedString_dtor(&fsAttackRelease_ActorStateManager); }
}   // namespace ns_atexit_fsAttackRelease

// @f4 0x142bdf330
namespace ns_atexit_fsAttackStartAuto {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char fsAttackStartAuto;
void BSFixedString_dtor(void *object);

void atexit_fsAttackStartAuto() { BSFixedString_dtor(&fsAttackStartAuto); }
}   // namespace ns_atexit_fsAttackStartAuto

// @f4 0x142bdf340
namespace ns_atexit_fsAttackStartAutoOver {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char fsAttackStartAutoOver;
void BSFixedString_dtor(void *object);

void atexit_fsAttackStartAutoOver() { BSFixedString_dtor(&fsAttackStartAutoOver); }
}   // namespace ns_atexit_fsAttackStartAutoOver

// @f4 0x142bdf350
namespace ns_atexit_fsBowAttackStart {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char fsBowAttackStart_ActorStateManager;
void BSFixedString_dtor(void *object);

void atexit_fsBowAttackStart() { BSFixedString_dtor(&fsBowAttackStart_ActorStateManager); }
}   // namespace ns_atexit_fsBowAttackStart

// @f4 0x142bdf360
namespace ns_atexit_fsReloadStart {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char fsReloadStart;
void BSFixedString_dtor(void *object);

void atexit_fsReloadStart() { BSFixedString_dtor(&fsReloadStart); }
}   // namespace ns_atexit_fsReloadStart

// @f4 0x142bdf370
namespace ns_atexit_fsblockStart {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char fsblockStart_ActorStateManager;
void BSFixedString_dtor(void *object);

void atexit_fsblockStart() { BSFixedString_dtor(&fsblockStart_ActorStateManager); }
}   // namespace ns_atexit_fsblockStart

// @f4 0x142bdf380
namespace ns_atexit_fsblockStop {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char fsblockStop_ActorStateManager;
void BSFixedString_dtor(void *object);

void atexit_fsblockStop() { BSFixedString_dtor(&fsblockStop_ActorStateManager); }
}   // namespace ns_atexit_fsblockStop

// @f4 0x142bdf390
namespace ns_atexit_fspa_KillingBlow {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char fspa_KillingBlow_ActorStateManager;
void BSFixedString_dtor(void *object);

void atexit_fspa_KillingBlow() { BSFixedString_dtor(&fspa_KillingBlow_ActorStateManager); }
}   // namespace ns_atexit_fspa_KillingBlow
