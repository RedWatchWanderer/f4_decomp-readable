// Functions of game/ai/Actor in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "NiMatrix3.h"
#include "BSExtraData.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <emmintrin.h>
#include "NiRefObject.h"
#include <xmmintrin.h>
#include "Actor.h"
#include "NiPoint3.h"
#include "hkPlanarPrelude.h"
#include <type_traits>
#include <atomic>
#include <float.h>
#include "Setting.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "BSPathingLocation.h"
#include "NiPoint3A.h"
#include <new>
#include "BSTArray.h"
#include <DirectXMath.h>
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <math.h>
#include "IMovementState.h"
#include "WEAPON_STATE.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "IPostAnimationChannelUpdateFunctor.h"
#include "MagicTarget.h"
#include "AIProcess.h"
#include "NiObject.h"
#include "shared/ArrayCount.h"
#include "shared/BGSDefaultObjectManager.h"
#include "shared/BGSEquipIndex.h"
#include "shared/EventSourceSpinLock.h"
#include "shared/Point3.h"
#include "NiPointer.h"
#include "ActorState.h"
#include "shared/BSPathingRequest.h"
#include "IMovementInterface.h"
#include "BSHandleRefObject.h"
#include "IAnimationGraphManagerHolder.h"
#include "BSTArray_inst.h"
#include "OBJ_REFR.h"
#include "ActorPackage.h"
#include "shared/TESObjectWEAP.h"
#include "shared/BGSAimModel.h"
#include "shared/HandleManager.h"
#include "shared/Form.h"
#include "BSTSingletonImplicit.h"
#include "NiAVObject.h"
#include "BSPointerHandle.h"
#include "BaseFormComponent.h"
#include "NiTransform.h"
#include "shared/TargetStruct.h"
#include "shared/TESLeveledList.h"
#include "shared/ActorHandle.h"
#include "shared/Interface.h"
#include "BSScrapArray.h"
#include "shared/NiRefObj.h"
#include "fields/Actor.h"
#include "types/BGSEquipSlot.h"
#include "types/CombatController.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/ActorMover.h"
#include "types/BGSAnimationSequencer.h"
#include "types/MovementCorrection.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/TESPackage.h"
#include "types/Calendar.h"
#include "types/TESObjectCELL.h"
#include "shared/BGSPackageDataList.h"
#include "types/BGSLocation.h"
#include "types/BSMovementDataChangedEvent.h"
#include "types/BSSubGraphActivationUpdate.h"
#include "types/MovementMessageUpdateRequestImmediate.h"
#include "types/bhkCharacterMoveFinishEvent.h"
#include "types/bhkCharacterStateChangeEvent.h"
#include "types/TESWaterForm.h"
#include "types/PACK_SCHED_DATA.h"
#include "types/PackageSchedule.h"
#include "shared/TESPackageData.h"
#include "types/PackageLocation.h"
#include "types/PackageTarget.h"
#include "types/BGSIdleCollection.h"

// @f4 0x140da6680
namespace ns_Actor_HasPerkEntries {
extern "C" {
    bool AIProcess_HasPerkEntries(void* param_rcx);
}

bool Actor_HasPerkEntries(void* self)
{

    void* ptr = *(void* *)&((fields::Actor *)self)->pCurrentProcess;

    if (ptr != nullptr)
    {
        if (AIProcess_HasPerkEntries(ptr))
        {
            return true;
        }
    }

    return false;
}
}   // namespace ns_Actor_HasPerkEntries

// @f4 0x140da66b0
void AIProcess_ForEachPerkEntry(void *nested);

void Actor_ForEachPerkEntry(void *object) {
  const char *bytes = static_cast<const char *>(object);
  void *nested = *reinterpret_cast<void *const *>(bytes + 0x300);
  if (nested) {
    AIProcess_ForEachPerkEntry(nested);
  }
}

// @f4 0x140da66d0
namespace ns_Actor_ResetCachedValuesForPerk {
// A counted object: the counter at +0x18 is raised while it is in use.
struct Guard {
    char pad00[0x18];
    uint8_t useCount;

    void BSTArray_ForEach_lambda_1f3cc53e(uint32_t* result);
};

// A member at +0x110 that hands out the guarded object.
struct Holder {
    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003(); virtual void v004(); virtual void v005();
    virtual void v006();
    virtual struct Guard* Get();
};

struct Source {
    char pad00[0xa8];
    void* value;
};

struct Settings {
    char pad00[0x360];
    uint32_t flags;

    bool IsFlag1Set() const { return (flags >> 1) & 1; }
};

struct Queue {
    char pad00[0x1e0];
    uint32_t count;

    bool UI_GetMenuOpen_BSFixedString(void* key);
};

void ActorValueStorage_RemoveBaseActorValue(void* target, void* value);
void BGSInventoryList_SetCachedWeightDirty(void* object);
void* InterfaceStrings_QConsole();

// The object being reset: two timers at +0x47c/+0x480.
class BGSInventoryList;
struct Actor {
    Source* BSTSingletonImplicit_ActorValue_QInstance();
    void ActorUtils_CalculateDamageTypeResistances();
    void Actor_ForceUpdateCachedMovementType();
    void Actor_UpdateMagic(float value);
    void Actor_ResetCachedValuesForPerk();

    char pad00[0xf8];
    BGSInventoryList* pInventoryList;
    char pad100[0x110 - 0x100];
    Holder holder;
    char pad118[0x338 - 0x118];
    char unk338[0x47c - 0x338];
    float fArmorRating;
    float fArmorBaseFactorSum;
};

extern Actor* TESObjectREFR_pPlayerRefr;
extern Settings* pSaveLoadGame;
extern Queue* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;

// Resets the timers and dependent state; for the player it also re-applies the guarded object.
void Actor::Actor_ResetCachedValuesForPerk()
{
    fArmorRating = -1.0f;
    fArmorBaseFactorSum = -1.0f;
    ActorValueStorage_RemoveBaseActorValue(unk338, BSTSingletonImplicit_ActorValue_QInstance()->value);
    ActorUtils_CalculateDamageTypeResistances();
    if (pInventoryList)
        BGSInventoryList_SetCachedWeightDirty(pInventoryList);
    Actor_ForceUpdateCachedMovementType();
    if (this == TESObjectREFR_pPlayerRefr && !pSaveLoadGame->IsFlag1Set()) {
        Queue* queue = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
        if (queue->count > 0 && !queue->UI_GetMenuOpen_BSFixedString(InterfaceStrings_QConsole())) {
            Guard* guard = holder.Get();
            if (guard && !(guard->useCount > 0)) {
                Actor_UpdateMagic(0.0f);
                Guard* used = holder.Get();
                if (used) {
                    uint32_t result;
                    ++used->useCount;
                    used->BSTArray_ForEach_lambda_1f3cc53e(&result);
                    --used->useCount;
                }
            }
        }
    }
}
}   // namespace ns_Actor_ResetCachedValuesForPerk

// @f4 0x140da67e0
namespace ns_Actor_ApplyPerksFromBase {
void AIProcess_ApplyPerksFromBase(char*, char*);
void Perks_ApplyPerksFromBase(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void Actor_ApplyPerksFromBase(char* self)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x300));
    if (value1 != 0) {
        AIProcess_ApplyPerksFromBase(value1, self);
    }
    char* value3 = *reinterpret_cast<char**>((self + 0x420));
    if (value3 != 0) {
        Perks_ApplyPerksFromBase(value3, self);
    }
}
}   // namespace ns_Actor_ApplyPerksFromBase

// @f4 0x140da6850
namespace ns_Actor_DoRemovePerk {
class BGSPerk;
struct Actor;

extern uint32_t BSUntypedPointerHandle_21_5_hNull;
void Perks_DoRemovePerk(void* manager, Actor* object, void* arg, uint8_t flag);
void BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(uint32_t* handle, Actor* object);
void BSTEventSource_PerkValueEvents_PerkValueChangedEvent_Notify(void* queue, void* item);

class Perks;
struct Actor
{
    uint8_t unk00[0x28];
    uint32_t m_uiRefCount;
    uint8_t unk2c[0x1c8 - 0x2c];
    uint8_t queue;
    uint8_t unk1c9[0x420 - 0x1c9];
    Perks* pPerks;
    void DoRemovePerk(BGSPerk* arg, bool flag);
};

struct QueueItem
{
    uint16_t kind;
    uint16_t unk02;
    uint32_t handle;
    void* arg;
    uint8_t flag;
};

void Actor::DoRemovePerk(BGSPerk* arg, bool flag)
{
    void* manager = pPerks;
    if (!manager)
        return;

    Perks_DoRemovePerk(manager, this, arg, flag);

    uint32_t handle;
    if ((m_uiRefCount & 0x3ff) == 0)
        handle = BSUntypedPointerHandle_21_5_hNull;
    else
    {
        uint32_t resolved;
        BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(&resolved, this);
        handle = resolved;
    }

    QueueItem item;
    item.kind = 1;
    item.handle = handle;
    item.arg = arg;
    item.flag = 0;
    BSTEventSource_PerkValueEvents_PerkValueChangedEvent_Notify(&queue, &item);
}
}   // namespace ns_Actor_DoRemovePerk

// @f4 0x140da68e0
namespace ns_Actor_BlockHit {
class Actor;
// Registers a transient action-data record with the process-wide action table.
// src: RTTI (TESActionData / BGSActionData vtables)
extern "C" {
void* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance(void* self);
void ActionInput_ctor(void* self, int a, void* b, void* c, uint64_t d, int e);
void BSFixedString_ctor(void* self);
void ActorMediator_DoAction(void* table, void* data);
void BSFixedString_dtor(void* self);
void ActionInput_dtor(void* self);
extern void* BSTSingletonSDMBase_pinstanceS_ActorMediator;
}

class TESActionData {
public:
    virtual void vf() {}
};

class BGSActionData {
public:
    virtual void vf() {}
};

struct ActionMember {
    void* data;
};

struct ActionData {
    void* vtable;
    char baseData[0x20];
    ActionMember unk28;
    ActionMember unk30;
    int unk38;
    __m128i unk40;
    int unk50;
    int reserved54;
    int unk58;
};

void Actor_BlockHit(Actor* self)
{
    void* p = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance(self);
    float fz = 0.0f;
    ActionData data;
    int zero = 0;
    ActionInput_ctor(&data, zero + 2, self, *(void**)((char*)p + 0x220), zero, *(int*)&fz);
    BSFixedString_ctor(&data.unk28);
    BSFixedString_ctor(&data.unk30);
    TESActionData tes;
    void* tesVt = *(void**)&tes;
    data.unk40 = _mm_setzero_si128();
    data.vtable = tesVt;
    data.unk38 = zero;
    data.unk50 = zero;
    data.unk58 = zero;
    ActorMediator_DoAction(BSTSingletonSDMBase_pinstanceS_ActorMediator, &data);
    BGSActionData bgs;
    data.vtable = *(void**)&bgs;
    BSFixedString_dtor(&data.unk30);
    BSFixedString_dtor(&data.unk28);
    ActionInput_dtor(&data);
}
}   // namespace ns_Actor_BlockHit

// @f4 0x140da69c0
namespace ns_Actor_Recoil {

class Actor
{
public:
    bool PerformAction(uint32_t auiAction, TESObjectREFR* apTarget);
    void Recoil(bool abLargeRecoil);

    char pad0[0x134];
    uint32_t uiFlags;
};

// src: PC_PDB_2019 0x140da69c0
void Actor::Recoil(bool abLargeRecoil)
{
    if (PerformAction(abLargeRecoil ? 0x43 : 0x42, 0))
    {
        uiFlags &= ~0xC0;
        uiFlags |= ((abLargeRecoil ? 2 : 1) & 3) << 6;
    }
}
}   // namespace ns_Actor_Recoil

// @f4 0x140da6c90
namespace ns_Actor_SetBodyPartHitGraphVariable {
namespace BGSBodyPartDefs {
enum LIMB_ENUM { kNone = -1 };
}

class NiNode;
class NiAVObject {
public:
    NiNode* AsNode() { return Methods().asNode(this); }

private:
    struct VTable {
        void* earlierMethods[4];
        NiNode* (*asNode)(NiAVObject*);
    };
    const VTable& Methods() const { return **reinterpret_cast<const VTable* const*>(this); }
};

class BGSBodyPart {
public:
    char precedingHitGraphIndex[0x115];
    uint8_t hitGraphIndex;
};

class BGSBodyPartData {
public:
    BGSBodyPart* GetBodyPart(BGSBodyPartDefs::LIMB_ENUM limb) const;
};

class TESRace {
public:
    BGSBodyPartData* GetBodyPartData() const;
};

class HitData {
public:
    __m128 hitPosition;
    char precedingHitLimb[0xd0 - 0x10];
    BGSBodyPartDefs::LIMB_ENUM hitLimb;
};

class hkSphere {
public:
    hkSphere(__m128 xyz, float radius)
    {
        positionAndRadius = xyz;
        positionAndRadius.m128_f32[3] = radius;
    }

private:
    __m128 positionAndRadius;
};

namespace TESHavokUtilities {
NiAVObject* GetClosestBipedAVObject(NiAVObject*, const hkSphere&, bool);
}

extern "C" bool IAnimationGraphManagerHolder_SetGraphVariable_int(IAnimationGraphManagerHolder*, const BSFixedString&, int);
extern const BSFixedString FixedStrings_strHitReactionBodyPart;

struct LOADED_REF_DATA {
    char precedingHavokState[0x20];
    bool havokInitialized : 1;
};

class Actor;
extern Actor* TESObjectREFR_pPlayerRefr;
extern BGSBodyPartData* BGSBodyPartData_pPlayerBodyPartData; // Player body part data override.
extern BGSBodyPartData* BGSBodyPartData_pDefaultBodyPartData; // Default body part data.
extern bool bUseHitLocationAnim_uValue_str; // Enables body-part hit graph updates.
extern const __m128 vBS2HkScaleSC_Actor; // World-to-Havok scale.
extern const __m128 DirectX_g_XMMask3; // XYZ lane mask.
extern const float fBS2HkScaleSC_Actor; // Scalar world-to-Havok scale.
extern const float real_41a00000; // Search radius in world units.


struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent {
struct Event;
}


class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder {
protected:
    NiAVObject* Get3D(bool firstPerson) const { return Methods().get3D(this, firstPerson); }
    TESRace* GetRace() const { return Methods().getRace(this); }
    bool IsHavokInitialized() const { return pLoadedData ? pLoadedData->havokInitialized : false; }

    struct VTable {
        void* earlierMethods[0x458 / sizeof(void*)];
        NiAVObject* (*get3D)(const TESObjectREFR*, bool);
        void* beforeGetRace[5];
        TESRace* (*getRace)(const TESObjectREFR*);
    };
    const VTable& Methods() const { return **reinterpret_cast<const VTable* const*>(this); }

    char precedingLoadedData[0xf0 - 0x50];
    LOADED_REF_DATA* pLoadedData;
};

class Actor : public TESObjectREFR {
public:
    void SetBodyPartHitGraphVariable(const HitData* hitData);
    BGSBodyPartDefs::LIMB_ENUM GetDamageLocation(NiNode* node);

private:
    BGSBodyPartData* GetBodyPartData() const;
};

inline BGSBodyPartData* Actor::GetBodyPartData() const
{
    BGSBodyPartData* data = nullptr;
    if (BGSBodyPartData_pPlayerBodyPartData && this == TESObjectREFR_pPlayerRefr)
        data = BGSBodyPartData_pPlayerBodyPartData;
    const TESRace* race = GetRace();
    if (!data) {
        if (race)
            data = race->GetBodyPartData();
        if (!data)
            data = BGSBodyPartData_pDefaultBodyPartData;
    }
    return data;
}

// src: PC_PDB_2019 0x140da6c90
void Actor::SetBodyPartHitGraphVariable(const HitData* hitData)
{
    NiAVObject* root = Get3D(false);
    const BGSBodyPartData* bodyPartData = GetBodyPartData();
    if (root && bodyPartData && hitData && bUseHitLocationAnim_uValue_str && IsHavokInitialized()) {
        BGSBodyPart* part = bodyPartData->GetBodyPart(hitData->hitLimb);
        if (!part) {
            const __m128 center = _mm_and_ps(_mm_mul_ps(hitData->hitPosition, vBS2HkScaleSC_Actor), DirectX_g_XMMask3);
            hkSphere sphere(center, real_41a00000 * fBS2HkScaleSC_Actor);
            NiAVObject* object = TESHavokUtilities::GetClosestBipedAVObject(root, sphere, false);
            if (object)
                part = bodyPartData->GetBodyPart(GetDamageLocation(object->AsNode()));
        }
        if (part)
            IAnimationGraphManagerHolder_SetGraphVariable_int(this, FixedStrings_strHitReactionBodyPart, part->hitGraphIndex);
    }
}
}   // namespace ns_Actor_SetBodyPartHitGraphVariable

// @f4 0x140da6df0
extern float fActorAlertSoundTimer_uValue_str;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void Actor_SetActionSoundValue(char* self, uint32_t aiValue)
{
    *reinterpret_cast<uint32_t*>((self + 0x39C)) = aiValue;
    float value1 = fActorAlertSoundTimer_uValue_str;
    *reinterpret_cast<float*>((self + 0x3A0)) = value1;
}

// @f4 0x140da6e10
namespace ns_Actor_SetRunOnceExtraPackage {
extern "C" {
    void ExtraDataList_SetRunOnceExtraPackage(void* param1);
}

class ExtraDataList;
struct Actor {
    void* vtable;
    uint64_t SourceFiles;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t mLock;
    uint64_t pSinksA_pBuffer;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t pParentCell;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t data_pObjectReference;
    uint64_t unk_field_29;
    uint64_t pLoadedData;
    uint16_t unk_field_31;
    ExtraDataList* spExtraList;
    void SetRunOnceExtraPackage();
};

void Actor::SetRunOnceExtraPackage() {
    void* arg_rcx = spExtraList;
    ExtraDataList_SetRunOnceExtraPackage(arg_rcx);

    void* vtable = this->vtable;
    int32_t arg_edx = 0x80000000;

    typedef void (*VirtualFuncPtr)(Actor*, int32_t);
    const void** vtable_ptr = static_cast<const void**>(vtable);
    VirtualFuncPtr func = reinterpret_cast<VirtualFuncPtr>(vtable_ptr[0x68 / sizeof(void*)]);
    func(this, arg_edx);
}
}   // namespace ns_Actor_SetRunOnceExtraPackage

// @f4 0x140da6e40
namespace ns_Actor_AddFollower {
uint64_t BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(uint64_t);
uint64_t ExtraDataList_AddFollower(uint64_t, uint64_t, float);
class DispatchInterface_53 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;

void Actor_AddFollower(uint64_t self, uint64_t apFollower, float afIntendedDistance)
{
    uint32_t outputValue1;
    if (!(apFollower == 0)) {
        const uint32_t value101 = *reinterpret_cast<const uint32_t*>(apFollower + 0x28);
        if (!((value101 & 0x3ff) != 0)) {
            const uint32_t value301 = BSUntypedPointerHandle_21_5_hNull;
            outputValue1 = value301;
        } else {
            BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(reinterpret_cast<uintptr_t>(&outputValue1));
        }
        const uint64_t value521 = *reinterpret_cast<const uint64_t*>(self + 0x100);
        ExtraDataList_AddFollower(value521, reinterpret_cast<uintptr_t>(&outputValue1), afIntendedDistance);
        const uint64_t value721 = *reinterpret_cast<const uint64_t*>(self);
        reinterpret_cast<DispatchInterface_53*>(self)->Invoke(0x800);
    }
}
}   // namespace ns_Actor_AddFollower

// @f4 0x140da6eb0
namespace ns_Actor_HasFollower {
struct Actor
{
    char pad00[0x28];
    uint32_t m_uiRefCount;              // 0x28
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;

void BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(uint32_t* out, Actor* object);
bool ExtraDataList_HasFollower(void* target, uint32_t* id);

struct Owner
{
    char pad00[0x100];
    void* target;               // 0x100

    bool Actor_HasFollower(Actor* object);
};

bool Owner::Actor_HasFollower(Actor* object)
{
    if (object)
    {
        uint32_t id;
        if ((object->m_uiRefCount & 0x3ff) == 0)
            id = BSUntypedPointerHandle_21_5_hNull;
        else
            BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(&id, object);
        return ExtraDataList_HasFollower(target, &id);
    }
    return false;
}
}   // namespace ns_Actor_HasFollower

// @f4 0x140da7170
namespace ns_Actor_SetPlayerTeammate {
// src: PC_PDB_2019 0x140da7170

class Actor;
class ActorValueInfo;
class bhkCharacterController;

enum COMMAND_TYPE {
    COMMAND_NONE = 0
};

template <class T, class Owner>
class NiTFlags {
public:
    void SetBit(bool bVal, T uMask) {
        if (bVal) {
            m_uFlags |= uMask;
        } else {
            m_uFlags &= ~uMask;
        }
    }
    bool GetBit(T uMask) const { return (m_uFlags & uMask) != 0; }

    T m_uFlags;
};

class ActorValue {
public:
    uint8_t pad00[0x278];
    ActorValueInfo* pWaitingForPlayer; // 0x278
};


class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& aInfo); // +0x08
    virtual void GetPermanentActorValue();
    virtual void GetBaseActorValue();
    virtual void SetBaseActorValue();
    virtual void ModBaseActorValue();
    virtual void ModActorValue();
    virtual void GetModifier();
    virtual void RestoreActorValue();
    virtual void SetActorValue(const ActorValueInfo& aInfo, float afValue); // +0x48
};

class bhkCharacterController {
public:
    uint8_t pad00[0x384];
    int iGroup; // 0x384
};

class AIProcess {
public:
    bhkCharacterController* GetCharController();
    void SetCommandPackage(TESPackage* apPackage);
    void SetCommandType(COMMAND_TYPE aeType);
    bool QBlockPackageEvalForCompanionCommand(Actor& aActor);
    void SetLastTimeProcessed(float afTime, bool abForce);
};

class TESRace {
public:
    bool IsChild() const { return ((uiFlags >> 21) & 1) != 0; }
    uint8_t pad00[0x1d8];
    unsigned int uiFlags; // 0x1d8
};


class PlayerCharacter {
public:
    bool GetUnderAIControl();

    uint8_t pad00[0xcb0];
    int iTeammateCount; // 0xcb0
};

class Actor {
public:
    virtual ~Actor();
    virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent();
    virtual void vf005(); virtual void vf006(); virtual void InitializeData(); virtual void ClearData();
    virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit(); virtual void CreateDuplicateForm();
    virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast(); virtual void CheckSaveGame();
    virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame(); virtual void FinishLoadGame();
    virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile(); virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown(); virtual void GetRandomAnim();
    virtual void GetPlayable(); virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker(); virtual void GetDangerous();
    virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject(); virtual void GetOnLocalMap();
    virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox(); virtual void SetDelete();
    virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound(); virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject(); virtual void IsMagicItem();
    virtual void IsWater(); virtual void vf050(); virtual void vf051(); virtual void GetRefCount();
    virtual void GetTextForParsedSubTag(); virtual void Copy(); virtual void BelongsInGroup(); virtual void CreateGroupData();
    virtual void GetFormEditorIDLength(); virtual void GetFormEditorID(); virtual void SetFormEditorID(); virtual void IsParentForm();
    virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate(); virtual void Activate();
    virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame(); virtual void GetObjectTemplate();
    virtual void GetPreviewTransform(); virtual void GetSoundTagComponent(); virtual void GetFilledSlots(); virtual void GetFilledSlotsImpl();
    virtual void GetDesirability(); virtual void Predestroy(); virtual void PreModelLoaderQueueing(); virtual void vf076();
    virtual void vf077(); virtual void IsTalking(); virtual void ForceEditorLocation(); virtual void Update3DPosition();
    virtual void UpdateSoundCallBack(); virtual void SetDialoguewithPlayer(); virtual void AddDynamicIdleCRC(); virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef(); virtual void SetFullLODRef(); virtual void GetSequencer(); virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent(); virtual void DoesFloat(); virtual void CheckForCurrentAliasPackage(); virtual void GetCurrentScene();
    virtual void SetCurrentScene(); virtual void UpdateInDialogue(); virtual void GetExclusiveBranch(); virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue(); virtual void FadeCurrentDialogue(); virtual void PauseCurrentDialogue(); virtual void ResumeCurrentDialogue();
    virtual void SetActorCause(); virtual void GetActorCause(); virtual void GetActorWidthOrRefDiameter(); virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle(); virtual void GetStartingLocation(); virtual void SetStartingPosition(); virtual void UpdateRefLight();
    virtual void RemoveItem(); virtual void AddWornOutfitImpl(); virtual void AddWornItem(); virtual void vf112();
    virtual void vf113(); virtual void SetEquipStateLocked(); virtual void SendContainerChangedEvent(); virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn(); virtual void PostRemoveWornObject(); virtual void Set3DUpdateFlag(); virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight(); virtual void AddObjecttoContainer(); virtual void GetLookingAtLocation(); virtual void GetMagicCaster();
    virtual void GetMagicTarget(); virtual void IsChild(); virtual void GetTemplateActorBase(); virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned(); virtual void GetFaceNode(); virtual void ClampToGround(); virtual void DetachHavok();
    virtual void InitHavok(); virtual void Load3D(); virtual void Release3DRelatedData(); virtual void Set3D();
    virtual void ShouldBackgroundClone(); virtual void IsReadyForAttach(); virtual void vf139(); virtual void vf140();
    virtual void GetFullyLoaded3D(); virtual void Is3rdPersonVisible(); virtual void PopulateGraphProjectsToLoad(); virtual void GetTESModel();
    virtual void GetVisualsRace(); virtual void GetPhysicsTransform(); virtual void GetBoundMin(); virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides(); virtual void GetBehaviorRootNameReplacement(); virtual void GetBehaviorRootData(); virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation(); virtual void CheckAndFixSkinAndBoneOrder(); virtual void ModifyAnimationUpdateData(); virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving(); virtual void ShouldPerformRevert(); virtual void UpdateAnimation(); virtual void CollectPickNodes();
    virtual void vf161(); virtual void vf162(); virtual void GetCurrentBiped(); virtual void SetBiped();
    virtual void AttachWeapon(); virtual void RemoveWeapon(); virtual void CreateInventoryList(); virtual void DestroyInventoryList();
    virtual void SetRunsInLow(); virtual void SetObjectReference(); virtual void MoveHavok(); virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta(); virtual void SetActionComplete(); virtual void SetMovementComplete(); virtual void Disable();
    virtual void ResetInventory(); virtual void GetCurrent3D(); virtual void vf179(); virtual void vf180();
    virtual void vf181(); virtual void vf182(); virtual void OnAddCellPerformQueueReference(); virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow(); virtual void TryChangeSkyCellActorsProcessLevel(); virtual void SetDisplayGeometry(); virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest(); virtual void GetSaveParentCell(); virtual void SetParentCell();
    virtual bool IsDead(bool abNotEssential); // +0x600 (slot 192)

    void SetPlayerTeammate(bool abValue, bool abCanDoFavor, bool abGivePlayerXP);

    bool IsPlayerTeammate() const { return ((m_uFlags.m_uFlags >> 26) & 1) != 0; }
    bhkCharacterController* GetCharController() const {
        return pCurrentProcess ? pCurrentProcess->GetCharController() : nullptr;
    }

    uint8_t pad08[0x50];
    ActorValueOwner avOwner;          // 0x58
    uint8_t pad60[0x270];
    NiTFlags<unsigned int, Actor> m_uFlags; // 0x2d0
    uint8_t pad2d4[0x2c];
    AIProcess* pCurrentProcess;       // 0x300
    uint8_t pad308[0x110];
    TESRace* pRace;                   // 0x418
    uint8_t pad420[0x1c];
    unsigned int uiFlags;             // 0x43c
};

template <class T> class NiPointer { public: T* m_pObject; };
extern NiPointer<PlayerCharacter> pPlayer_2;
extern Actor* TESObjectREFR_pPlayerRefr;
extern uint32_t BSUntypedPointerHandle_21_5_hNull;
extern Calendar* BSTSingletonSDMBase_pinstanceS_Calendar;
extern "C" float Calendar_GetHour(Calendar* apCalendar);
unsigned int* AIProcess_GetCurrentFurnitureHandle(void* apProcess, unsigned int* apOutHandle);

void Actor::SetPlayerTeammate(bool abValue, bool abCanDoFavor, bool abGivePlayerXP) {
    if ((void*)this == (void*)pPlayer_2.m_pObject) {
        return;
    }

    if (abValue != IsPlayerTeammate()) {
        if (GetCharController()) {
            TESRace* pActorRace = pRace;
            int iGroup;
            if (abValue) {
                iGroup = 1;
            } else if (pActorRace && pActorRace->IsChild()) {
                iGroup = 0;
            } else {
                iGroup = 3;
            }
            GetCharController()->iGroup = iGroup;
        }
    }

    if (abValue && !IsPlayerTeammate()) {
        pPlayer_2.m_pObject->iTeammateCount++;
    } else if (!abValue && IsPlayerTeammate()) {
        pPlayer_2.m_pObject->iTeammateCount--;
    }

    m_uFlags.SetBit(abValue, 0x4000000u);

    if (abValue && abCanDoFavor) {
        uiFlags |= 0x80u;
    } else {
        uiFlags &= ~0x80u;
    }

    m_uFlags.SetBit(abValue && abGivePlayerXP, 0x8000000u);

    ActorValueInfo* pWaitAV = BSTSingletonImplicit<ActorValue>::QInstance().pWaitingForPlayer;
    avOwner.SetActorValue(*pWaitAV, 0.0f);

    if (!pCurrentProcess) {
        return;
    }
    pCurrentProcess->SetCommandPackage(nullptr);
    pCurrentProcess->SetCommandType(COMMAND_NONE);

    if (IsDead(true)) {
        return;
    }
    ActorValueInfo* pWaitAV2 = BSTSingletonImplicit<ActorValue>::QInstance().pWaitingForPlayer;
    if (avOwner.GetActorValue(*pWaitAV2) > 0.0f) {
        return;
    }
    if (pCurrentProcess && pCurrentProcess->QBlockPackageEvalForCompanionCommand(*this)) {
        return;
    }
    if (this == TESObjectREFR_pPlayerRefr) {
        if (!pPlayer_2.m_pObject->GetUnderAIControl()) {
            return;
        }
        if (pCurrentProcess) {
            unsigned int uiHandle;
            if (*AIProcess_GetCurrentFurnitureHandle(pCurrentProcess, &uiHandle) != BSUntypedPointerHandle_21_5_hNull) {
                return;
            }
        }
    }

    unsigned int* puFlags = &m_uFlags.m_uFlags;
    unsigned int uFlags = *puFlags;
    uFlags &= ~0x20000u;
    *puFlags = uFlags;
    uFlags |= 0x10000u;
    *puFlags = uFlags;
    if (pCurrentProcess) {
        float fHour = Calendar_GetHour(BSTSingletonSDMBase_pinstanceS_Calendar);
        pCurrentProcess->SetLastTimeProcessed(fHour - 1.0f, false);
    }
}
}   // namespace ns_Actor_SetPlayerTeammate

// @f4 0x140da73d0
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt43CMask8000(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[271] |= 0x8000;
    } else {
        fields[271] &= ~0x8000;
    }
}

// @f4 0x140da73f0
namespace ns_Actor_SetEssential {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt43CMask40000(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[271] |= 0x40000;
    } else {
        fields[271] &= ~0x40000;
    }
}
}   // namespace ns_Actor_SetEssential

// @f4 0x140da7410
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt43CMask80000(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[271] |= 0x80000;
    } else {
        fields[271] &= ~0x80000;
    }
}

// @f4 0x140da7430
namespace ns_Actor_SetSceneRotationHeadTrack {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt43CMask400000(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[271] |= 0x400000;
    } else {
        fields[271] &= ~0x400000;
    }
}
}   // namespace ns_Actor_SetSceneRotationHeadTrack

// @f4 0x140da7450
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt43CMask1000000(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[271] |= 0x1000000;
    } else {
        fields[271] &= ~0x1000000;
    }
}

// @f4 0x140da7470
namespace ns_Actor_SetMovingIntoLoadedArea {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt43CMask2000000(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[271] |= 0x2000000;
    } else {
        fields[271] &= ~0x2000000;
    }
}
}   // namespace ns_Actor_SetMovingIntoLoadedArea

// @f4 0x140da7490
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt43CMask4000000(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[271] |= 0x4000000;
    } else {
        fields[271] &= ~0x4000000;
    }
}

// @f4 0x140da74b0
namespace ns_Actor_GetCanDoFavor {
struct Actor;

struct Actor
{
	char pad00[0x130];
	unsigned int u130;
	char pad134[0x308];
	unsigned int uiFlags;
	unsigned int uiMoreFlags;
    unsigned char GetCanDoFavor(bool auiArg1);
};

extern unsigned __int64 pPlayer_2;
unsigned char Actor_IsInCombatWithActor(Actor*, unsigned __int64);

unsigned char Actor::GetCanDoFavor(bool auiArg1)
{
	if (((unsigned char)(uiFlags >> 7) & 1))
	{
	unsigned char inCombatWithActor = Actor_IsInCombatWithActor(this, pPlayer_2);
	if (!(unsigned char)inCombatWithActor)
	{
	if (!((unsigned char)(uiMoreFlags >> 0xd) & 1))
	{
	unsigned int v0 = u130 & 0x1e0000;
	if ((unsigned char)((unsigned char)auiArg1) || (v0) != 0xe0000)
	{
	return 1;
	}
	}
	}
	}
	return 0;
}
}   // namespace ns_Actor_GetCanDoFavor

// @f4 0x140da7530
namespace ns_Actor_SetCanDoFavor {
char* PlayerCharacter_GetActorDoingPlayerCommand(char*);
void Actor_SetCommandState(char*, uint32_t, uint32_t);
void PlayerCharacter_SetActorDoingPlayerCommand(char*, uint32_t);
extern char* pPlayer_2;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void Actor_SetCanDoFavor(char* self, bool abCanDoFavor)
{
    if (abCanDoFavor != 0) {
        *reinterpret_cast<uint32_t*>((self + 0x43C)) |= 0x80;
        return;
    }
    *reinterpret_cast<uint32_t*>((self + 0x43C)) &= 0xFFFFFF7F;
    char* value1 = pPlayer_2;
    char* result2 = PlayerCharacter_GetActorDoingPlayerCommand(value1);
    if (result2 == self) {
        Actor_SetCommandState(self, 0, 0);
        char* value4 = pPlayer_2;
        PlayerCharacter_SetActorDoingPlayerCommand(value4, 0);
    }
}
}   // namespace ns_Actor_SetCanDoFavor

// @f4 0x140da75a0
namespace ns_Actor_IsImmobile {
class TESRace;
struct Actor {
    uint8_t unk00[0x418];
    TESRace* pRace;
};

struct Actor_IsImmobile_Data {
    uint8_t unk00[0x1a0];
    uint32_t unk1a0;
};

extern "C" uint32_t Actor_IsImmobile(const Actor* self)
{
    void* data_ptr = self->pRace;

    if (data_ptr != nullptr)
    {
        Actor_IsImmobile_Data* data = (Actor_IsImmobile_Data*)data_ptr;
        return (data->unk1a0 >> 9) & 1;
    }

    return 0;
}
}   // namespace ns_Actor_IsImmobile

// @f4 0x140da75d0
namespace ns_Actor_IsOnCeiling {
extern const float DEG_180_Actor;
extern const float DEG_5_Actor;
static inline float absf(float v) { return v < 0.0f ? -v : v; }


class TESRace {
public:
    char raceDataPrefix[0x1a0];
    unsigned int raceFlags;

    bool CanUseCeiling() const { return (raceFlags >> 9) & 1; }
};

class Actor {
public:
    bool IsOnCeiling() const;

private:
    char referencePrefix[0xc0];
    NiPoint3 Angle;
    char actorPrefix[0x34c];
    TESRace* pRace;
};

// addr: 0x140da75d0
// src: public symbol PC_PDB_2019 0x140da75d0
bool Actor::IsOnCeiling() const {
    bool f = pRace ? pRace->CanUseCeiling() : false;
    if (f) {
        const float pitch = absf(Angle.x);
        if ((!(absf(pitch - DEG_180_Actor) > DEG_5_Actor) && !(absf(Angle.y) > DEG_5_Actor)) ||
            (!(absf(absf(Angle.y) - DEG_180_Actor) > DEG_5_Actor) && !(pitch > DEG_5_Actor))) { return true; }
    }
    return false;
}
}   // namespace ns_Actor_IsOnCeiling

// @f4 0x140da7660
struct Actor_IsChild_Data
{
    uint8_t  unk000[0x1a0];
    uint32_t bit0 : 1; // 0x1a0
    uint32_t bit1 : 1;
    uint32_t bit2 : 1;
    uint32_t unkHigh : 29;
    bool IsBit2() const { return bit2 ? true : false; }
};

// Reasoned: bit 2 of the data at 0x418 (false without data).
struct Actor_IsChild_Owner
{
    bool Actor_IsChild() const;

    uint8_t             unk000[0x418];
    Actor_IsChild_Data* data; // 0x418
};

bool Actor_IsChild_Owner::Actor_IsChild() const
{
    if (data)
        return data->IsBit2();
    return false;
}

// @f4 0x140da7680
namespace ns_Actor_CanChildUseObject {
struct TESBoundObject
{
    char pad00[0x10];
    uint32_t iFormFlags;             // 0x10
    char pad14[6];
    uint8_t cFormType;               // 0x1a

    uint8_t IsFlagged() const
    {
        uint32_t t = iFormFlags;
        t >>= 29;
        t &= 1;
        return (uint8_t)t;
    }
};

struct TESObjectREFR
{
    char pad00[0xe0];
    TESBoundObject* data_pObjectReference;       // 0xe0
};

class Actor
{
public:
    uint8_t Actor_CanChildUseObject(TESObjectREFR* object);
};

uint8_t Actor::Actor_CanChildUseObject(TESObjectREFR* object)
{
    TESBoundObject* form = object->data_pObjectReference;
    uint32_t type = form->cFormType;
    if (type == 27 || type == 42 || type == 49 || type == 55)
        return form->IsFlagged();
    return true;
}
}   // namespace ns_Actor_CanChildUseObject

// @f4 0x140da76c0
namespace ns_Actor_IsInvulnerable {
// src: PDB 1.10.155 (Actor::IsInvulnerable), src: RTTI (Actor, vtable slot 4)
extern "C" char Actor_GetGhost(void* actor);

extern "C" char Actor_IsInvulnerable(char* thisptr)
{
	typedef char (*VFunc48)(void*);
	typedef char (*VFunc3F0)(void*);
	char* actor;
	char* subObj;
	void** vtbl;

	subObj = *(char**)(thisptr - 0x30);
	vtbl = *(void***)(subObj + 0x68);
	if (((VFunc48)vtbl[9])(subObj + 0x68) != 0) {
		goto ret1;
	}

	actor = thisptr - 0x110;
	if (Actor_GetGhost(actor) != 0) {
		goto ret1;
	}

	vtbl = *(void***)actor;
	if (((VFunc3F0)vtbl[0x3F0 / 8])(actor) != 0) {
		goto ret1;
	}

	return 0;
ret1:
	return 1;
}
}   // namespace ns_Actor_IsInvulnerable

// @f4 0x140da87d0
namespace ns_Actor_SetLastSeenTime {
struct GameClock;

struct BGSEncounterZone
{
    void* vtable;
    uint8_t locationState[0x2a];
    uint8_t Data_cFlags;
};

extern GameClock* BSTSingletonSDMBase_pinstanceS_Calendar;

int32_t Calendar_GetHoursPassed(GameClock* clock);
bool TESObjectREFR_HasLocationRefType(Actor* actor, void* location);
BGSEncounterZone* TESObjectREFR_GetEncounterZone(Actor* actor);
bool TESObjectREFR_GetRefRespawns(Actor* actor);
void BGSLocation_SetRefMetaDataSeenTime(uint32_t formId, int32_t updateTime);

void Actor_SetLastSeenTime(Actor* actor, unsigned int updateTime)
{
    if (updateTime == -1)
    {
        actor->iLastSeenTime = Calendar_GetHoursPassed(BSTSingletonSDMBase_pinstanceS_Calendar);
    }
    else
    {
        actor->iLastSeenTime = updateTime;
    }

    if (TESObjectREFR_HasLocationRefType(actor, 0))
    {
        int32_t recordedTime = actor->iLastSeenTime;
        BGSEncounterZone* location = TESObjectREFR_GetEncounterZone(actor);
        if ((location && (location->Data_cFlags & 1)) || !TESObjectREFR_GetRefRespawns(actor))
        {
            recordedTime = -1;
        }
        BGSLocation_SetRefMetaDataSeenTime(actor->iFormID, recordedTime);
    }
}
}   // namespace ns_Actor_SetLastSeenTime

// @f4 0x140da8850
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool Actor_IsTryingToEnterFurniture(char* self)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((self + 0x134));
    uint32_t value2 = value1 >> 0x12;
    uint32_t value3 = value2 & 3;
    uint32_t value4 = value3 - 1;
    bool value5 = (value4 & 0xFFFFFFFD) == 0;
    return value5;
}

// @f4 0x140da8ad0
namespace ns_Actor_IsInAir {
extern "C" void* AIProcess_GetCharController(void* self);
extern "C" int hknpCharacterContext_getState(void* self);
extern "C" void* hknpCharacterStateManager_getState(void* self, uint32_t id);

class AIProcess;
struct Actor {
    uint8_t unk00[0x300];
    AIProcess* pCurrentProcess;
};

struct Cls_inner {
    uint8_t unk00[0x2a0];
    uint8_t unk2a0[0x18];
    void* unk2b8;
};

extern "C" bool Actor_IsInAir(const Actor* self)
{
    void* p = self->pCurrentProcess;
    bool result = false;
    if (p != nullptr) {
        Cls_inner* obj = static_cast<Cls_inner*>(AIProcess_GetCharController(p));
        if (obj != nullptr) {
            void* a = obj->unk2b8;
            int id1 = hknpCharacterContext_getState(obj->unk2a0);
            void* r = hknpCharacterStateManager_getState(a, static_cast<uint32_t>(id1));
            if (r != nullptr) {
                void* b = obj->unk2b8;
                int id2 = hknpCharacterContext_getState(obj->unk2a0);
                void* state = hknpCharacterStateManager_getState(b, static_cast<uint32_t>(id2));
                void** vtbl = *reinterpret_cast<void***>(state);
                int v = reinterpret_cast<int(*)(void*)>(vtbl[4])(state);
                if (v == 2) {
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_Actor_IsInAir

// @f4 0x140da8e60
namespace ns_Actor_GetCurrentPackage {
struct Part;
#ifdef __clang__
void* AIProcess_GetPackageThatIsRunning_2(Part* part)
    __asm__("?AIProcess_GetPackageThatIsRunning_2@ns_Actor_GetCurrentPackage@@YAHPEAUPart@1@@Z");
#else
int AIProcess_GetPackageThatIsRunning_2(Part* part);
#endif

// An object with an optional part at +0x300.  src: reasoned name
struct Actor {
    char unknown000[0x300];
    Part* pCurrentProcess;

#ifdef __clang__
    void* Actor_GetCurrentPackage()
        __asm__("?Actor_GetCurrentPackage@Owner@ns_Actor_GetCurrentPackage@@QEAAHXZ");
#else
    int Actor_GetCurrentPackage();
#endif
};

// Hands the part on when there is one.
#ifdef __clang__
void* Actor::Actor_GetCurrentPackage()
{
    return part ? AIProcess_GetPackageThatIsRunning_2(part) : nullptr;
}
#else
int Actor::Actor_GetCurrentPackage()
{
    if (pCurrentProcess)
        return AIProcess_GetPackageThatIsRunning_2(pCurrentProcess);
    return 0;
}
#endif
}   // namespace ns_Actor_GetCurrentPackage

// @f4 0x140da8e80
namespace ns_Actor_IsinDialogue {
struct Actor;
struct Result0;

struct Actor
{
	char pad00[0x300];
	unsigned __int64 pCurrentProcess;
    unsigned char IsinDialogue();
};

struct Result0
{
	char pad00[0x24];
	unsigned char u24;
};

Result0* AIProcess_GetPackageThatIsRunning_2(unsigned __int64);

unsigned char Actor::IsinDialogue()
{
	unsigned __int64 u3002 = pCurrentProcess;
	if (u3002)
	{
	Result0* packageThatIsRunning = AIProcess_GetPackageThatIsRunning_2(u3002);
	Result0* v1 = packageThatIsRunning;
	if (v1)
	{
	if (v1->u24 == 0x1c)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace ns_Actor_IsinDialogue

// @f4 0x140da9580
namespace ns_Actor_PauseCurrentDialogue {
extern "C" void* AIProcess_GetSoundHandle(void* self, uint32_t index);
extern "C" bool BSSoundHandle_IsValid(void* self);
extern "C" void BSSoundHandle_Pause(void* self);

class AIProcess;
struct Actor {
    uint8_t unk00[0x300];
    AIProcess* pCurrentProcess;
    uint8_t unk308[0x84];
    float fVoiceTimer;
};

extern "C" void Actor_PauseCurrentDialogue(Actor* self)
{
    void* p = self->pCurrentProcess;
    if (p == nullptr) {
        return;
    }
    void* q = AIProcess_GetSoundHandle(p, 0);
    uint64_t v = *reinterpret_cast<uint64_t*>(q);
    uint64_t local = v;
    if (!BSSoundHandle_IsValid(&local)) {
        if (0.0f >= self->fVoiceTimer) {
            return;
        }
    }
    BSSoundHandle_Pause(&local);
}
}   // namespace ns_Actor_PauseCurrentDialogue

// @f4 0x140da95e0
namespace ns_Actor_ResumeCurrentDialogue {
extern "C" void* AIProcess_GetSoundHandle(void* self, uint32_t index);
extern "C" bool BSSoundHandle_IsValid(void* self);
extern "C" void BSSoundHandle_Play(void* self);

class AIProcess;
struct Actor {
    uint8_t unk00[0x300];
    AIProcess* pCurrentProcess;
    uint8_t unk308[0x84];
    float fVoiceTimer;
};

extern "C" void Actor_ResumeCurrentDialogue(Actor* self)
{
    void* p = self->pCurrentProcess;
    if (p == nullptr) {
        return;
    }
    void* q = AIProcess_GetSoundHandle(p, 0);
    uint64_t v = *reinterpret_cast<uint64_t*>(q);
    uint64_t local = v;
    if (!BSSoundHandle_IsValid(&local)) {
        if (0.0f >= self->fVoiceTimer) {
            return;
        }
    }
    BSSoundHandle_Play(&local);
}
}   // namespace ns_Actor_ResumeCurrentDialogue

// @f4 0x140da9640
namespace ns_Actor_AddChangeFlagsForPackage {
// Does nothing (an empty override or callback).
void Actor_AddChangeFlagsForPackage()
{
}
}   // namespace ns_Actor_AddChangeFlagsForPackage

// @f4 0x140da9650
namespace ns_Actor_PlayASound {
class ActorCause;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BGSScene;
class BSFaceGenNiNode;
class DialogueResponse;
class MagicCaster;
class TargetEntry;
class TESFile;
class TESTopicInfo;
class TrapEntry;
struct FORM;

namespace MagicSystem
{
	enum CastingSource : int;
}


class TESObjectREFR : public TESForm
{
public:
	virtual void Predestroy();
	virtual void PreModelLoaderQueueing();
	virtual void Unk4C();
	virtual bool GetEditorLocation(NiPoint3& location, NiPoint3& rotation, TESForm*& cell, TESForm* reference);
	virtual void IsTalking();
	virtual void ForceEditorLocation();
	virtual void Update3DPosition(bool updateHavok);
	virtual void UpdateSoundCallBack(bool reset);
	virtual bool SetDialoguewithPlayer(bool inDialogue, bool force, TESTopicInfo* topic);
	virtual void AddDynamicIdleCRC();
	virtual void GetPreviousDynamicIdleCRCS();
	virtual void GetFullLODRef();
	virtual void SetFullLODRef();
	virtual void GetSequencer();
	virtual void QCanUpdateSync();
	virtual void GetAllowPromoteToPersistent();
	virtual void DoesFloat();
	virtual void CheckForCurrentAliasPackage();
	virtual void GetCurrentScene();
	virtual void SetCurrentScene(BGSScene* scene);
	virtual bool UpdateInDialogue(DialogueResponse* response, bool interrupted);
	virtual void GetExclusiveBranch();
	virtual void SetExclusiveBranch();
	virtual void StopCurrentDialogue(bool force);
	virtual void FadeCurrentDialogue();
	virtual void PauseCurrentDialogue();
	virtual void ResumeCurrentDialogue();
	virtual void SetActorCause(ActorCause* cause);
	virtual void GetActorCause();
	virtual void GetActorWidthOrRefDiameter();
	virtual float GetActorHeightOrRefBound() const;
	virtual void GetStartingAngle();
	virtual void GetStartingLocation();
	virtual void SetStartingPosition(const NiPoint3& position);
	virtual void UpdateRefLight(float delta);
	virtual void RemoveItem();
	virtual void AddWornOutfitImpl();
	virtual void AddWornItem();
	virtual void Unk70();
	virtual void DoTrap(TrapEntry* trap, TargetEntry* target);
	virtual void SetEquipStateLocked();
	virtual void SendContainerChangedEvent();
	virtual void UnequipArmorFromSlot();
	virtual void RemoveAllObjectsWorn();
	virtual void PostRemoveWornObject();
	virtual void Set3DUpdateFlag();
	virtual void ClearAll3DUpdateFlags();
	virtual void AdjustItemWeight();
	virtual void AddObjecttoContainer();
	virtual NiPoint3 GetLookingAtLocation() const;
	virtual MagicCaster* GetMagicCaster(MagicSystem::CastingSource source);
	virtual void GetMagicTarget();
	virtual void IsChild();
	virtual void GetTemplateActorBase();
	virtual void SetTemplateActorBase();
	virtual BSFaceGenNiNode* GetFaceNodeSkinned();
	virtual void GetFaceNode();
	virtual void ClampToGround();
	virtual bool DetachHavok(NiAVObject* object);
	virtual void InitHavok();
	virtual NiAVObject* Load3D(bool background);
	virtual void Release3DRelatedData();
	virtual void Set3D(NiAVObject* object, bool queue);
	virtual bool ShouldBackgroundClone() const;
	virtual void IsReadyForAttach();
	virtual NiAVObject* Get3D() const;
	virtual NiAVObject* Get3D(bool firstPerson) const;

protected:
	unsigned char referenceData[0xb0];
	NiPoint3 position;

private:
	unsigned char referenceTail[0x34];
};

class BSISoundDescriptor
{
public:
	struct ExtraResolutionData;
	virtual ~BSISoundDescriptor();
};

class BGSSoundDescriptorForm : public TESForm, public BSISoundDescriptor
{};

class BSSoundHandle
{
public:
	BSSoundHandle() : soundID(0xffffffff), assumeSuccess(false), started(false) {}

	bool Play();
	unsigned long long GetDuration() const;
	bool SetPosition(const NiPoint3& position);
	void SetObjectToFollow(NiAVObject* object);

private:
	unsigned int soundID;
	bool assumeSuccess;
	bool started;
};

class BSAudioManager
{
public:
	float GetListenerDistance(const NiPoint3& position) const;
	bool GetSoundHandle(BSSoundHandle& handle, const BSISoundDescriptor& descriptor, float distance, unsigned int flags,
		BSISoundDescriptor::ExtraResolutionData* extraData);
};

BSAudioManager* BSAudioManager_QInstance();

namespace TESAudio
{
	bool SoundDistanceTest(const BGSSoundDescriptorForm& descriptor, const TESObjectREFR& reference, const NiPoint3* position);
}

class Actor : public TESObjectREFR
{
public:
	BSSoundHandle PlayASound(const BGSSoundDescriptorForm& descriptor, bool useVoiceFlag);

private:
	unsigned char actorData[0x27c];
	float voiceTimer;
};

// src: shared symbol map
BSSoundHandle Actor::PlayASound(const BGSSoundDescriptorForm& descriptor, bool useVoiceFlag)
{
	BSSoundHandle sound;
	if (TESAudio::SoundDistanceTest(descriptor, *this, nullptr)) {
		const float distance = BSAudioManager_QInstance()->GetListenerDistance(position);
		const BSISoundDescriptor* soundDescriptor = &descriptor;
		const unsigned int flags = useVoiceFlag ? 0x10 : 0;
		BSAudioManager_QInstance()->GetSoundHandle(sound, *soundDescriptor, distance, flags, nullptr);
		NiAVObject* object = Get3D();
		if (object) {
			sound.SetObjectToFollow(object);
		} else {
			sound.SetPosition(position);
		}
		sound.Play();
	}
	voiceTimer = static_cast<float>(sound.GetDuration()) * 0.001f;
	return sound;
}
}   // namespace ns_Actor_PlayASound

// @f4 0x140da9880
namespace ns_Actor_SayToCallBack {
class TESForm
{
public:
    static TESForm* GetFormByNumericID(unsigned int id);

    char pad00[0x1a];
    uint8_t formType;                   // 0x1a
};

class Actor : public TESForm
{
public:
    bool Flag10() const { return (m_uFlags >> 10) & 1; }
    static void SayToCallBack(void* apContext, bool abSucceeded);

    char pad1b[0x2d0 - 0x1b];
    uint32_t m_uFlags;                  // 0x2d0
    char pad2d4[0x489 - 0x2d4];
    char cSoundCallBackSet;             // 0x489
};

// src: PC_PDB_2019 0x140da9880
void Actor::SayToCallBack(void* apContext, bool abSucceeded)
{
    TESForm* form = TESForm::GetFormByNumericID((unsigned int)(uintptr_t)apContext);
    Actor* actor = form ? (form->formType == 0x41 ? (Actor*)form : 0) : 0;
    if (actor)
    {
        if (!actor->Flag10())
        {
            actor->cSoundCallBackSet = 0;
            if (abSucceeded)
                actor->m_uFlags |= 0x10000000u;
            else
                actor->m_uFlags &= ~0x10000000u;
        }
        else
        {
            actor->m_uFlags &= ~0x400u;
        }
    }
}
}   // namespace ns_Actor_SayToCallBack

// @f4 0x140da9900
// Resolves a form by ID and updates the matching actor's state.  src: the callee
// TESForm_GetFormByNumericID is the engine's form-ID lookup; the type byte and field offsets
// follow the actor layout (RTTI and modding community).

extern "C" {
void* TESForm_GetFormByNumericID(unsigned int aFormId);
extern float fSubtitleSpeechDelay_uValue_str;
}

// Minimal stand-in for the resolved object, with fields at their real offsets.
struct ActorForm {
    char     fill00[0x1a];
    uint8_t  formType;              // 0x1a
    char     fill1b[0x2d0 - 0x1b];
    uint32_t flags;                 // 0x2d0
    char     fill2d4[0x38c - 0x2d4];
    float    latency;               // 0x38c
    char     fill390[0x489 - 0x390];
    uint8_t  mode;                  // 0x489
};

void Actor_ChangeDialogueAnimation(unsigned int aFormId, bool aEnable)
{
    void* form = TESForm_GetFormByNumericID(aFormId);
    if (form == nullptr)
        return;

    ActorForm* actor = (reinterpret_cast<ActorForm*>(form)->formType == 0x41)
                           ? reinterpret_cast<ActorForm*>(form) : nullptr;
    if (actor == nullptr)
        return;

    // A disabled actor gets the default latency; an enabled one switches mode.
    if (aEnable <= false)
        actor->latency = fSubtitleSpeechDelay_uValue_str;
    else
        actor->mode = 2;

    // Publish the flag separately from the payload update.
    if (aEnable)
        actor->flags |= 0x10000000u;
    else
        actor->flags &= 0xefffffffu;
}

// @f4 0x140da99e0
namespace ns_Actor_SoundFileCallBack {
struct Owner_140da99e0 {
    uint64_t unk00;
};

struct Object_140da99e0 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90() = 0;
    virtual void unk98() = 0;
    virtual void unka0() = 0;
    virtual void unka8() = 0;
    virtual void unkb0() = 0;
    virtual void unkb8() = 0;
    virtual void unkc0() = 0;
    virtual void unkc8() = 0;
    virtual void unkd0() = 0;
    virtual void unkd8() = 0;
    virtual void unke0() = 0;
    virtual void unke8() = 0;
    virtual void unkf0() = 0;
    virtual void unkf8() = 0;
    virtual void unk100() = 0;
    virtual void unk108() = 0;
    virtual void unk110() = 0;
    virtual void unk118() = 0;
    virtual void unk120() = 0;
    virtual void unk128() = 0;
    virtual void unk130() = 0;
    virtual void unk138() = 0;
    virtual void unk140() = 0;
    virtual void unk148() = 0;
    virtual void unk150() = 0;
    virtual void unk158() = 0;
    virtual void unk160() = 0;
    virtual void unk168() = 0;
    virtual void unk170() = 0;
    virtual void unk178() = 0;
    virtual void unk180() = 0;
    virtual void unk188() = 0;
    virtual void unk190() = 0;
    virtual void unk198() = 0;
    virtual void unk1a0() = 0;
    virtual void unk1a8() = 0;
    virtual void unk1b0() = 0;
    virtual void unk1b8() = 0;
    virtual void unk1c0() = 0;
    virtual void unk1c8() = 0;
    virtual void unk1d0() = 0;
    virtual void unk1d8() = 0;
    virtual void unk1e0() = 0;
    virtual void unk1e8() = 0;
    virtual void unk1f0() = 0;
    virtual void unk1f8() = 0;
    virtual void unk200() = 0;
    virtual void unk208() = 0;
    virtual void unk210() = 0;
    virtual void unk218() = 0;
    virtual void unk220() = 0;
    virtual void unk228() = 0;
    virtual void unk230() = 0;
    virtual void unk238() = 0;
    virtual void unk240() = 0;
    virtual void unk248() = 0;
    virtual void unk250() = 0;
    virtual void unk258() = 0;
    virtual void unk260() = 0;
    virtual void unk268() = 0;
    virtual void unk270() = 0;
    virtual void unk278() = 0;
    virtual void unk280() = 0;
    virtual void unk288() = 0;
    virtual void unk290() = 0;
    virtual void unk298() = 0;
    virtual void unk2a0() = 0;
    virtual void unk2a8() = 0;
    virtual void unk2b0() = 0;
    virtual void unk2b8() = 0;
    virtual void unk2c0() = 0;
    virtual void unk2c8() = 0;
    virtual void unk2d0() = 0;
    virtual void unk2d8() = 0;
    virtual void unk2e0() = 0;
    virtual void unk2e8() = 0;
    virtual void unk2f0() = 0;
    virtual void unk2f8() = 0;
    virtual void unk300() = 0;
    virtual void unk308() = 0;
    virtual void unk310() = 0;
    virtual void unk318() = 0;
    virtual void unk320() = 0;
    virtual void unk328() = 0;
    virtual void unk330() = 0;
    virtual void unk338() = 0;
    virtual void unk340() = 0;
    virtual void unk348() = 0;
    virtual void unk350() = 0;
    virtual void unk358() = 0;
    virtual void unk360() = 0;
    virtual void unk368() = 0;
    virtual void unk370() = 0;
    virtual void unk378() = 0;
    virtual void unk380() = 0;
    virtual void unk388() = 0;
    virtual void unk390() = 0;
    virtual void unk398() = 0;
    virtual void unk3a0() = 0;
    virtual void unk3a8() = 0;
    virtual void unk3b0() = 0;
    virtual void unk3b8() = 0;
    virtual void unk3c0() = 0;
    virtual void unk3c8() = 0;
    virtual void unk3d0() = 0;
    virtual void unk3d8() = 0;
    virtual void unk3e0() = 0;
    virtual void unk3e8() = 0;
    virtual void unk3f0() = 0;
    virtual void unk3f8() = 0;
    virtual void unk400() = 0;
    virtual void unk408() = 0;
    virtual void unk410() = 0;
    virtual void unk418() = 0;
    virtual void unk420() = 0;
    virtual void unk428() = 0;
    virtual void unk430() = 0;
    virtual void unk438() = 0;
    virtual void unk440() = 0;
    virtual void unk448() = 0;
    virtual void unk450() = 0;
    virtual void unk458() = 0;
    virtual void unk460() = 0;
    virtual void unk468() = 0;
    virtual void unk470() = 0;
    virtual void unk478() = 0;
    virtual void unk480() = 0;
    virtual void unk488() = 0;
    virtual void unk490() = 0;
    virtual void unk498() = 0;
    virtual void unk4a0() = 0;
    virtual void unk4a8() = 0;
    virtual void unk4b0() = 0;
    virtual void unk4b8() = 0;
    virtual void unk4c0() = 0;
    virtual void unk4c8() = 0;
    virtual void unk4d0() = 0;
    virtual void unk4d8() = 0;
    virtual void unk4e0() = 0;
    virtual void unk4e8() = 0;
    virtual void unk4f0() = 0;
    virtual void unk4f8() = 0;
    virtual void unk500() = 0;
    virtual void unk508() = 0;
    virtual void unk510() = 0;
    virtual void unk518() = 0;
    virtual void unk520() = 0;
    virtual void unk528() = 0;
    virtual void unk530() = 0;
    virtual void unk538() = 0;
    virtual void unk540() = 0;
    virtual void unk548() = 0;
    virtual void unk550() = 0;
    virtual void unk558() = 0;
    virtual void unk560() = 0;
    virtual void unk568() = 0;
    virtual void unk570() = 0;
    virtual void unk578() = 0;
    virtual void unk580() = 0;
    virtual void unk588() = 0;
    virtual void unk590() = 0;
    virtual void unk598() = 0;
    virtual void unk5a0() = 0;
    virtual void unk5a8() = 0;
    virtual void unk5b0() = 0;
    virtual void unk5b8() = 0;
    virtual void unk5c0() = 0;
    virtual void unk5c8() = 0;
    virtual void unk5d0() = 0;
    virtual void unk5d8() = 0;
    virtual void unk5e0() = 0;
    virtual void unk5e8() = 0;
    virtual void unk5f0() = 0;
    virtual void unk5f8() = 0;
    virtual void unk600() = 0;
    virtual void unk608() = 0;
    virtual void unk610() = 0;
    virtual void unk618() = 0;
    virtual void unk620() = 0;
    virtual void unk628() = 0;
    virtual void unk630() = 0;
    virtual void unk638() = 0;
    virtual void unk640() = 0;
    virtual void unk648() = 0;
    virtual void unk650() = 0;
    virtual void unk658() = 0;
    virtual void unk660() = 0;
    virtual void unk668() = 0;
    virtual void unk670() = 0;
    virtual void unk678() = 0;
    virtual void unk680() = 0;
    virtual void unk688() = 0;
    virtual void unk690() = 0;
    virtual void unk698() = 0;
    virtual void unk6a0() = 0;
    virtual void unk6a8() = 0;
    virtual void unk6b0() = 0;
    virtual void unk6b8() = 0;
    virtual void unk6c0() = 0;
    virtual void unk6c8() = 0;
    virtual void unk6d0() = 0;
    virtual void unk6d8() = 0;
    virtual void unk6e0() = 0;
    virtual void unk6e8() = 0;
    virtual void unk6f0() = 0;
    virtual void unk6f8() = 0;
    virtual void unk700() = 0;
    virtual void unk708() = 0;
    virtual void unk710() = 0;
    virtual void unk718() = 0;
    virtual void unk720() = 0;
    virtual void unk728() = 0;
    virtual void unk730() = 0;
    virtual void unk738() = 0;
    virtual void unk740() = 0;
    virtual void unk748() = 0;
    virtual void unk750() = 0;
    virtual void unk758() = 0;
    virtual void unk760() = 0;
    virtual void unk768() = 0;
    virtual void unk770() = 0;
    virtual void unk778() = 0;
    virtual void unk780() = 0;
    virtual void unk788() = 0;
    virtual void unk790() = 0;
    virtual void unk798() = 0;
    virtual void unk7a0() = 0;
    virtual void unk7a8() = 0;
    virtual void unk7b0() = 0;
    virtual void unk7b8() = 0;
    virtual void unk7c0() = 0;
    virtual void unk7c8() = 0;
    virtual void unk7d0() = 0;
    virtual void unk7d8() = 0;
    virtual void unk7e0() = 0;
    virtual void unk7e8() = 0;
    virtual void unk7f0() = 0;
    virtual void unk7f8() = 0;
    virtual void unk800() = 0;
    virtual void unk808() = 0;
    virtual void unk810() = 0;
    virtual void unk818() = 0;
    virtual void unk820() = 0;
    virtual void unk828() = 0;
    virtual void unk830() = 0;
    virtual void unk838() = 0;
    virtual void unk840() = 0;
    virtual void unk848() = 0;
    virtual void unk850() = 0;
    virtual void unk858() = 0;
    virtual void unk860() = 0;
    virtual void unk868() = 0;
    virtual void unk870() = 0;
    virtual void unk878() = 0;
    virtual void unk880() = 0;
    virtual void unk888() = 0;
    virtual void unk890(bool enable) = 0;

    uint8_t fill08[0x12];
    uint8_t tag;
    uint8_t unk1b[0x115];
    uint32_t flags;
    uint8_t unk134[0x19c];
    uint32_t flags2;
    uint8_t unk2d4[0x2c];
    void* linked;
    uint8_t fill308[0x181];
    uint8_t flag489;
};

struct Target_140da99e0 {
    uint8_t unk00[0x24];
    uint8_t type;
    uint8_t unk25[0xbb];
    float value;
};

Object_140da99e0* TESForm_GetFormByNumericID(Owner_140da99e0* owner);
Target_140da99e0* AIProcess_GetPackageThatIsRunning_2(void* linked);

void Actor_SoundFileCallBack(Owner_140da99e0* owner, bool enable)
{
    Object_140da99e0* object = TESForm_GetFormByNumericID(owner);
    if (object == 0)
        return;
    Object_140da99e0* form = object->tag == 0x41 ? object : 0;
    if (form == 0)
        return;
    uint8_t flagBit = (uint8_t)(form->flags >> 28);
    if (flagBit & 1)
        form->unk890(true);
    void* linked = form->linked;
    if (linked != 0) {
        Target_140da99e0* target = AIProcess_GetPackageThatIsRunning_2(linked);
        if (target != 0 && target->type == 0x1c) {
            uint8_t valueBit = (uint8_t)(form->flags2 >> 7);
            if (valueBit & 1)
                target->value = 0.3f;
            else
                target->value = 20.0f;
        }
    }
    if (enable) {
        (&form->flag489)[0] = 1;
        form->flags2 |= 0x10000000;
    } else {
        form->flags2 &= 0xefffffff;
    }
}
}   // namespace ns_Actor_SoundFileCallBack

// @f4 0x140da9ab0
namespace ns_Actor_DisplaySubTitleCallback {
char* TESForm_GetFormByNumericID();

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void Actor_DisplaySubTitleCallback()
{
    char* result1 = TESForm_GetFormByNumericID();
    if (result1 != 0) {
        uint8_t value2 = *reinterpret_cast<uint8_t*>((result1 + 0x1A));
        char* value3 = value2 == 0x41 ? result1 : 0;
        if (value3 != 0) {
            *reinterpret_cast<uint8_t*>((value3 + 0x489)) = 3;
        }
    }
}
}   // namespace ns_Actor_DisplaySubTitleCallback

// @f4 0x140daa180
namespace ns_Actor_RememberPackageStartLocation {
class TESWorldSpace;


class TESCustomPackageData
{
public:
    char pad00[8];
    BGSPackageDataList dataList;        // 0x08
};

enum PACK_LOC_TYPE { PACK_LOC_TYPE_DUMMY = 0 };

class PackageLocation
{
public:
    PACK_LOC_TYPE GetLocType() const;
};

struct TESPackage
{
    TESCustomPackageData* GetCustomPackageData() const;

    char pad00[0x24];
    uint8_t cType;                      // 0x24
    char pad25[0x38 - 0x25];
    PackageLocation* pLocation;         // 0x38
};

TESPackage* AIProcess_GetPackageThatIsRunning_2(AIProcess* process) throw();   // AIProcess::GetPackageThatIsRunning

class TESObjectREFR
{
public:
    TESWorldSpace* GetWorldspace();
    void SetPackageStartLocation(TESWorldSpace* apWorldSpace, TESObjectCELL* apCell, const NiPoint3& arPos, float afRot);

    char pad00[0xb8];
    TESObjectCELL* pParentCell;         // 0xb8
    char padc0[0xc8 - 0xc0];
    float fRotZ;                        // 0xc8
    char padcc[4];
    NiPoint3 kPosition;                 // 0xd0
};

class Actor : public TESObjectREFR
{
public:
    void RememberPackageStartLocation();

    char pad_e0[0x300 - 0xe0];
    AIProcess* pCurrentProcess;         // 0x300
};

// src: PC_PDB_2019 0x140daa180
void Actor::RememberPackageStartLocation()
{
    if (pCurrentProcess)
    {
        TESPackage* package = AIProcess_GetPackageThatIsRunning_2(pCurrentProcess);
        if (package)
        {
            if (package->cType == 0x12)
            {
                TESCustomPackageData* data = package->GetCustomPackageData();
                if (!data || !data->dataList.QUsesCurrLoc())
                    return;
            }
            else
            {
                if (!package->pLocation || package->pLocation->GetLocType() != 2)
                    return;
            }
            TESObjectCELL* cell = pParentCell;
            SetPackageStartLocation(GetWorldspace(), cell, kPosition, fRotZ);
        }
    }
}
}   // namespace ns_Actor_RememberPackageStartLocation

// @f4 0x140daa230
namespace ns_Actor_UpdatePackageStartLocation {
struct Actor;

class TESObjectCELL;
class ExtraDataList;
class AIProcess;
struct Actor
{
    uint8_t pad0[0xb8];
    TESObjectCELL* pParentCell; // +0xb8
    uint8_t padc0[0x8];
    float data_Angle_z; // +0xc8
    uint8_t padcc[0x4];
    unsigned char md0; // +0xd0
    uint8_t padd1[0x2f];
    ExtraDataList* spExtraList; // +0x100
    uint8_t pad108[0x1f8];
    AIProcess* pCurrentProcess; // +0x300
    void UpdatePackageStartLocation();
};

void* ExtraDataList_GetPackageStartLocation(void*);
void* TESObjectREFR_GetWorldSpace(void*);
void* TESObjectREFR_SetPackageStartLocation(void*, void*, void*, void*, float);
void* AIProcess_GetPackageThatIsRunning_2(void*);

void Actor::UpdatePackageStartLocation()
{
    void* result = ExtraDataList_GetPackageStartLocation(spExtraList);
    if (result != 0 && pCurrentProcess != 0)
    {
        void* result2 = AIProcess_GetPackageThatIsRunning_2(pCurrentProcess);
        if (0 != result2)
        {
            void* value3 = pParentCell;
            TESObjectREFR_SetPackageStartLocation(this, (TESObjectREFR_GetWorldSpace(this)), value3, &md0, data_Angle_z);
        }
    }
}
}   // namespace ns_Actor_UpdatePackageStartLocation

// @f4 0x140daa2c0
namespace ns_Actor_GetActorKnowledge {
struct Part;
#ifdef __clang__
void* AIProcess_GetActorKnowledge(Part* part, void* target)
    __asm__("?AIProcess_GetActorKnowledge@ns_Actor_GetActorKnowledge@@YAHPEAUPart@1@@Z");
#else
int AIProcess_GetActorKnowledge(Part* part);
#endif

// An object with an optional part at +0x300.  src: reasoned name
struct Actor {
    char unknown000[0x300];
    Part* pCurrentProcess;

#ifdef __clang__
    void* Actor_GetActorKnowledge(void* target)
        __asm__("?Actor_GetActorKnowledge@Owner@ns_Actor_GetActorKnowledge@@QEAAHXZ");
#else
    int Actor_GetActorKnowledge();
#endif
};

// Hands the part on when there is one.
#ifdef __clang__
void* Actor::Actor_GetActorKnowledge(void* target)
{
    return part ? AIProcess_GetActorKnowledge(part, target) : nullptr;
}
#else
int Actor::Actor_GetActorKnowledge()
{
    if (pCurrentProcess)
        return AIProcess_GetActorKnowledge(pCurrentProcess);
    return 0;
}
#endif
}   // namespace ns_Actor_GetActorKnowledge

// @f4 0x140daa2e0
namespace ns_Actor_CreateActorKnowledge {
class AIProcess;
struct Actor
{
    uint64_t unk_field_1;
    uint64_t SourceFiles;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t pParentCell;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t data_pObjectReference;
    uint64_t unk_field_30;
    uint64_t pLoadedData;
    uint64_t pInventoryList;
    uint64_t spExtraList;
    uint64_t unk_field_34;
    uint64_t unk_field_35;
    uint64_t pPostUpdateDispelList;
    uint64_t unk_field_37;
    uint64_t unk_field_38;
    uint64_t unk_field_39;
    uint64_t unk_field_40;
    uint64_t unk_field_41;
    uint64_t unk_field_42;
    uint64_t unk_field_43;
    uint64_t unk_field_44;
    uint64_t unk_field_45;
    uint64_t unk_field_46;
    uint64_t unk_field_47;
    uint64_t unk_field_48;
    uint64_t unk_field_49;
    uint64_t unk_field_50;
    uint64_t unk_field_51;
    uint64_t unk_field_52;
    uint64_t unk_field_53;
    uint64_t unk_field_54;
    uint64_t unk_field_55;
    uint64_t unk_field_56;
    uint64_t unk_field_57;
    uint64_t unk_field_58;
    uint64_t unk_field_59;
    uint64_t unk_field_60;
    uint64_t unk_field_61;
    uint64_t unk_field_62;
    uint64_t unk_field_63;
    uint64_t unk_field_64;
    uint64_t unk_field_65;
    uint64_t unk_field_66;
    uint64_t unk_field_67;
    uint64_t unk_field_68;
    uint64_t unk_field_69;
    uint64_t unk_field_70;
    uint64_t unk_field_71;
    uint64_t unk_field_72;
    uint64_t unk_field_73;
    uint64_t unk_field_74;
    uint64_t unk_field_75;
    uint64_t unk_field_76;
    uint64_t unk_field_77;
    uint64_t unk_field_78;
    uint64_t unk_field_79;
    uint64_t mLock;
    uint64_t pSinksA_pBuffer;
    uint64_t unk_field_82;
    uint64_t unk_field_83;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk_field_85;
    uint64_t unk_field_86;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk_field_88;
    uint64_t unk_field_89;
    uint64_t unk_field_90;
    uint64_t unk_field_91;
    uint64_t unk_field_92;
    uint64_t unk_field_93;
    uint64_t unk_field_94;
    uint64_t pEditorLocForm;
    uint64_t pEditorLocation;
    AIProcess* pCurrentProcess;
};

extern "C" void AIProcess_CreateActorKnowledge(void* rcx, Actor* rdx, void* r8);

extern "C" void Actor_CreateActorKnowledge(Actor* rcx, Actor* rdx)
{
    void* target = rcx->pCurrentProcess;

    if (target != nullptr)
    {
        AIProcess_CreateActorKnowledge(target, rcx, rdx);
    }
}
}   // namespace ns_Actor_CreateActorKnowledge

// @f4 0x140daa310
namespace ns_Actor_GetDetectionState {
char* AIProcess_GetActorKnowledge(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* Actor_GetDetectionState(char* self)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x300));
    if (value1 != 0) {
        char* result2 = AIProcess_GetActorKnowledge(value1);
        if (result2 != 0) {
            char* value3 = *reinterpret_cast<char**>((result2 + 0x28));
            return value3;
        }
        return 0;
    }
    return 0;
}
}   // namespace ns_Actor_GetDetectionState

// @f4 0x140daa340
namespace ns_Actor_RequestDetectionState {
class Actor;
class DetectionState;
enum DETECTION_PRIORITY : int;
enum PROCESS_TYPE { kInvalidProcess = -1, kHighProcess, kMiddleHighProcess, kMiddleLowProcess, kLowProcess };

class ActorKnowledge
{
public:
    DetectionState* RequestDetectionState(DETECTION_PRIORITY priority);
};

class AIProcess
{
public:
    PROCESS_TYPE ProcessType() const
    {
        return static_cast<PROCESS_TYPE>(reinterpret_cast<const uint8_t*>(this)[0xdf]);
    }

    ActorKnowledge* CreateActorKnowledge(Actor* observer, Actor* target);
};

class Actor
{
public:
    DetectionState* RequestDetectionState(Actor* target, DETECTION_PRIORITY priority);

private:
    AIProcess* GetCurrentProcess() const
    {
        return *reinterpret_cast<AIProcess* const*>(reinterpret_cast<const char*>(this) + 0x300);
    }

    PROCESS_TYPE GetCurrentProcessType() const
    {
        const AIProcess* process = GetCurrentProcess();
        return process ? process->ProcessType() : kInvalidProcess;
    }
};

// src: PC_PDB_2019 0x140daa340
DetectionState* Actor::RequestDetectionState(Actor* target, DETECTION_PRIORITY priority)
{
    if (target && GetCurrentProcessType() == kHighProcess) {
        ActorKnowledge* knowledge = GetCurrentProcess()->CreateActorKnowledge(this, target);
        if (knowledge)
            return knowledge->RequestDetectionState(priority);
    }
    return nullptr;
}
}   // namespace ns_Actor_RequestDetectionState

// @f4 0x140daa3a0
namespace ns_Actor_AddDetectionListener {
class DetectionListener;
extern "C" void* AIProcess_CreateActorKnowledge(void* self, void* a, void* b);
extern "C" void ActorKnowledge_AddDetectionListener(void* self, void* a, uint32_t b);

class AIProcess;
struct Actor {
    uint8_t unk00[0x300];
    AIProcess* pCurrentProcess;
};

extern "C" bool Actor_AddDetectionListener(Actor* self, Actor* a, DetectionListener* b, uint32_t c)
{
    void* rax = self->pCurrentProcess;
    void* rbx;
    if (rax != nullptr) {
        rbx = AIProcess_CreateActorKnowledge(rax, self, a);
        if (rbx != nullptr) {
            ActorKnowledge_AddDetectionListener(rbx, b, c);
        }
    } else {
        rbx = nullptr;
    }
    return rbx != nullptr;
}
}   // namespace ns_Actor_AddDetectionListener

// @f4 0x140daa420
namespace ns_Actor_RemoveDetectionListener {
char* AIProcess_GetActorKnowledge(char*);
void ActorKnowledge_RemoveDetectionListener(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void Actor_RemoveDetectionListener(char* self, char* apTarget, char* apListener)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x300));
    if (value1 != 0) {
        char* result2 = AIProcess_GetActorKnowledge(value1);
        if (result2 != 0) {
            ActorKnowledge_RemoveDetectionListener(result2, apListener);
        }
        return;
    }
}
}   // namespace ns_Actor_RemoveDetectionListener

// @f4 0x140daa460
namespace ns_Actor_RequestLOS {
// Owner of the data looked up here; the flag at +0xdf marks a disallowed mode.
// src: reasoned name
struct AIProcess {
    uint8_t pad000[0xdf];
    uint8_t ucProcessLevel;      // 0x0df
};

struct Actor {
    uint8_t pad000[0x300];
    AIProcess* pCurrentProcess;     // 0x300
    bool RequestLOS(Actor* source, uint32_t index);
};

// The record selected by index; bit 2 of its flags is the answer.
// src: reasoned name
struct LookupRecord {
    uint8_t pad000[0x50];
    uint32_t m_flags;       // 0x050
};

extern "C" void* AIProcess_CreateActorKnowledge(AIProcess* owner, Actor* context, void* source);
extern "C" LookupRecord* ActorKnowledge_RequestDetectionState(void* table, uint32_t index);

// Reports whether the record selected for the given source has bit 2 set.
// src: reasoned name
bool Actor::RequestLOS(Actor* source, uint32_t index)
{
    AIProcess* owner;
    LookupRecord* record;
    if (!(source != 0
          && (owner = pCurrentProcess) != 0
          && owner->ucProcessLevel == 0
          && (record = (LookupRecord*)AIProcess_CreateActorKnowledge(owner, this, source)) != 0
          && (record = ActorKnowledge_RequestDetectionState(record, index)) != 0))
        return false;

    uint32_t flags = record->m_flags >> 2;
    return (flags & 1) ? true : false;
}
}   // namespace ns_Actor_RequestLOS

// @f4 0x140daa4c0
namespace ns_Actor_Request360LOS {
// The object that owns the actor's AI state.  src: reasoned name
struct AIState
{
    char pad0[0xDF];
    unsigned char m_bFlagDF;  // +0xDF
};

// The owner of the AI state, reached through the actor.  src: reasoned name
struct Actor
{
    char pad0[0x300];
    AIState* pCurrentProcess;  // +0x300
    bool Request360LOS(Actor* aTarget, int aMode);
};

// The record a state resolves to.  src: reasoned name
struct AIProcess
{
    char pad0[0x50];
    unsigned int m_uiFlags;  // +0x50
};

void* AIProcess_CreateActorKnowledge(AIState* aState, void* aOwner, void* aTarget);
void* ActorKnowledge_RequestDetectionState(void* aProcess, int aMode);

// True when the actor has a live AI process whose flag is set.  src: reasoned name
bool Actor::Request360LOS(Actor* aTarget, int aMode)
{
    if (aTarget)
    {
        AIState* state = pCurrentProcess;
        if (state && !state->m_bFlagDF)
        {
            void* process = AIProcess_CreateActorKnowledge(state, this, aTarget);
            if (process)
            {
                AIProcess* resolved = (AIProcess*)ActorKnowledge_RequestDetectionState(process, aMode);
                if (resolved)
                    return (resolved->m_uiFlags >> 3) & 1 ? true : false;
            }
        }
    }
    return false;
}
}   // namespace ns_Actor_Request360LOS

// @f4 0x140daa520
namespace ns_Actor_RequestLOSLocation {
char* AIProcess_CreateActorKnowledge(char*, char*, char*);
char* ActorKnowledge_RequestDetectionState(char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t Actor_RequestLOSLocation(char* self, char* apTarget, uint32_t aePriority)
{
    if (apTarget != 0) {
        char* value1 = *reinterpret_cast<char**>((self + 0x300));
        if (value1 != 0) {
            uint8_t value2 = *reinterpret_cast<uint8_t*>((value1 + 0xDF));
            if (value2 == 0) {
                char* result3 = AIProcess_CreateActorKnowledge(value1, self, apTarget);
                if (result3 != 0) {
                    char* result4 = ActorKnowledge_RequestDetectionState(result3, aePriority);
                    if (result4 != 0) {
                        uint32_t value5 = *reinterpret_cast<uint32_t*>((result4 + 0x50));
                        uint32_t value6 = value5 >> 4;
                        uint32_t value7 = value6 & 7;
                        return value7;
                    }
                    return 0;
                }
            }
        }
    }
    return 0;
}
}   // namespace ns_Actor_RequestLOSLocation

// @f4 0x140daa580
namespace ns_Actor_RequestDetectionLevel {
enum DETECTION_PRIORITY {
    DETECTION_PRIORITY_NONE = 0
};

class Actor;

class DetectionState {
public:
    char pad00[0x4c];
    int16_t levelA;
    int16_t levelB;
};

class ActorKnowledge {
public:
    DetectionState* RequestDetectionState(DETECTION_PRIORITY aePriority);
};

class AIProcess {
public:
    char pad00[0xdf];
    uint8_t ucProcessLevel;
    ActorKnowledge* CreateActorKnowledge(Actor* a1, Actor* a2);
};

class Actor {
public:
    char pad00[0x300];
    AIProcess* pCurrentProcess;

    // src: PC_PDB_2019 0x140daa580
    int RequestDetectionLevel(Actor* apTarget, DETECTION_PRIORITY aePriority);
};

int Actor::RequestDetectionLevel(Actor* apTarget, DETECTION_PRIORITY aePriority)
{
    if (apTarget && pCurrentProcess && !pCurrentProcess->ucProcessLevel) {
        ActorKnowledge* knowledge = pCurrentProcess->CreateActorKnowledge(this, apTarget);
        if (knowledge) {
            DetectionState* state = knowledge->RequestDetectionState(aePriority);
            if (state) {
                int16_t res = state->levelB;
                if (state->levelA > res)
                    res = state->levelA;
                return res;
            }
        }
    }
    return -1000;
}
}   // namespace ns_Actor_RequestDetectionLevel

// @f4 0x140daa5f0
namespace ns_Actor_RequestVisualDetectionLevel {
char* AIProcess_CreateActorKnowledge(char*, char*, char*);
char* ActorKnowledge_RequestDetectionState(char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t Actor_RequestVisualDetectionLevel(char* self, char* apTarget, uint32_t aePriority)
{
    if (apTarget != 0) {
        char* value1 = *reinterpret_cast<char**>((self + 0x300));
        if (value1 != 0) {
            uint8_t value2 = *reinterpret_cast<uint8_t*>((value1 + 0xDF));
            if (value2 == 0) {
                char* result3 = AIProcess_CreateActorKnowledge(value1, self, apTarget);
                if (result3 != 0) {
                    char* result4 = ActorKnowledge_RequestDetectionState(result3, aePriority);
                    if (result4 != 0) {
                        int16_t value5 = *reinterpret_cast<int16_t*>((result4 + 0x4C));
                        return value5;
                    }
                    return 0xFFFFFC18;
                }
            }
        }
    }
    return 0xFFFFFC18;
}
}   // namespace ns_Actor_RequestVisualDetectionLevel

// @f4 0x140daa650
namespace ns_Actor_RequestSoundDetectionLevel {
char* AIProcess_CreateActorKnowledge(char*, char*, char*);
char* ActorKnowledge_RequestDetectionState(char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t Actor_RequestSoundDetectionLevel(char* self, char* apTarget, uint32_t aePriority)
{
    if (apTarget != 0) {
        char* value1 = *reinterpret_cast<char**>((self + 0x300));
        if (value1 != 0) {
            uint8_t value2 = *reinterpret_cast<uint8_t*>((value1 + 0xDF));
            if (value2 == 0) {
                char* result3 = AIProcess_CreateActorKnowledge(value1, self, apTarget);
                if (result3 != 0) {
                    char* result4 = ActorKnowledge_RequestDetectionState(result3, aePriority);
                    if (result4 != 0) {
                        int16_t value5 = *reinterpret_cast<int16_t*>((result4 + 0x4E));
                        return value5;
                    }
                    return 0xFFFFFC18;
                }
            }
        }
    }
    return 0xFFFFFC18;
}
}   // namespace ns_Actor_RequestSoundDetectionLevel

// @f4 0x140daa6b0
namespace ns_Actor_RequestDetectionLevels {
struct Pair16 {
    Pair16() {}
    Pair16(int16_t a, int16_t b) : first(a), second(b) {}
    int16_t first;
    int16_t second;
};

struct Result {
    uint8_t pad00[0x4c];
    Pair16 val;
};

struct Request {
    Result* GetResult(int index);
};

class ActorKnowledge {};
class Actor;

class AIProcess {
public:
    ActorKnowledge* CreateActorKnowledge(Actor* self, Actor* target);
    uint8_t pad00[0xdf];
    uint8_t flagDF;
};

class Actor {
public:
    Pair16 GetKnowledgeResult(Actor* target, int index);
    uint8_t pad00[0x300];
    AIProcess* process;
};

Pair16 Actor::GetKnowledgeResult(Actor* target, int index) {
    Result* r = 0;
    if (target && process && !process->flagDF) {
        ActorKnowledge* k = process->CreateActorKnowledge(this, target);
        if (k) {
            r = reinterpret_cast<Request*>(k)->GetResult(index);
        }
    }
    Pair16 res = r ? r->val : Pair16(-1000, -1000);
    return res;
}
}   // namespace ns_Actor_RequestDetectionLevels

// @f4 0x140daa730
namespace ns_Actor_ForceDetect {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence);
extern void *MemoryManager_Allocate(MemoryManager *self, unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired) throw();

class DetectionLevels {
public:
  short sLevel;
  short sMaxLevel;
  DetectionLevels(short asLevel, short asMaxLevel)
      : sLevel(asLevel), sMaxLevel(asMaxLevel) {}
};
enum DETECTION_TYPE { DETECTION_TYPE_0 = 0 };
enum ACTOR_LOS_LOCATION { NoLOS, Eyes, Torso, Head, Feet };

struct AITimeStamp {
  float fTime;
  AITimeStamp() {}
  AITimeStamp(float af) : fTime(af) {}
  operator float() const { return fTime; }
};

class DetectionState {
public:
  static void *operator new(size_t aSize) throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer), aSize, 0, false);
  }
  DetectionState() throw();
  void SetDetectionData(DetectionLevels aDetectionLevel,
                        DETECTION_TYPE aeDetectionType, bool abLOS,
                        bool ab360LOS, ACTOR_LOS_LOCATION aeLOSLocation,
                        const NiPoint3 &arTargetLocation,
                        const NiPoint3 &arDetectedLocation,
                        const NiPoint3 &arVisibleLocation) throw();
  char pad00[0x48];
  AITimeStamp fDetectionTime;
  char pad4c[4];
  unsigned int uiFlags;
  char pad54[4];
  bool GetLOS() const { return (uiFlags >> 2) & 1; }
  bool Get360LOS() const { return (uiFlags >> 3) & 1; }
};

class ActorKnowledge {
public:
  char pad00[0x28];
  DetectionState *pDetectionState;
  void SetDetectionState(DetectionState *apState) throw();
};

class Actor;
class AIProcess {
public:
  ActorKnowledge *CreateActorKnowledge(Actor *apOwner, Actor *apTarget) throw();
};

extern float fDetectionForceDetectTime_uValue_str;
extern float AITimer_fTimer;

class Actor {
public:
  virtual void Slot0();
  virtual void GetFormComponentType();
  virtual void InitializeDataComponent();
  virtual void ClearDataComponent();
  virtual void InitComponent();
  virtual void Slot5();
  virtual void Slot6();
  virtual void InitializeData();
  virtual void ClearData();
  virtual void Load();
  virtual void LoadPartial();
  virtual void LoadEdit();
  virtual void CreateDuplicateForm();
  virtual void AddChange();
  virtual void RemoveChange();
  virtual void FindInFileFast();
  virtual void CheckSaveGame();
  virtual void SaveGame();
  virtual void LoadGame();
  virtual void InitLoadGame();
  virtual void FinishLoadGame();
  virtual void Revert();
  virtual void InitItemImpl();
  virtual void GetRevertFile();
  virtual void GetDescriptionOwnerFile();
  virtual void GetSavedFormType();
  virtual void GetFormDetailedString();
  virtual void GetKnown();
  virtual void GetRandomAnim();
  virtual void GetPlayable();
  virtual void IsHeadingMarker();
  virtual void IsHeadtrackMarker();
  virtual void GetDangerous();
  virtual void QHasCurrents();
  virtual void GetObstacle();
  virtual void QIsLODLandObject();
  virtual void GetOnLocalMap();
  virtual void GetMustUpdate();
  virtual void SetOnLocalMap();
  virtual void GetIgnoredBySandbox();
  virtual void SetDelete();
  virtual void SetAltered();
  virtual void SaveObjectBound();
  virtual void LoadObjectBound();
  virtual void SavePreviewTransform();
  virtual void LoadPreviewTransform();
  virtual void IsBoundObject();
  virtual void IsObject();
  virtual void IsMagicItem();
  virtual void IsWater();
  virtual void Slot50();
  virtual void Slot51();
  virtual void GetRefCount();
  virtual void GetTextForParsedSubTag();
  virtual void Copy();
  virtual void BelongsInGroup();
  virtual void CreateGroupData();
  virtual void GetFormEditorIDLength();
  virtual void GetFormEditorID();
  virtual void SetFormEditorID();
  virtual void IsParentForm();
  virtual void IsParentFormTree();
  virtual void IsFormTypeChild();
  virtual void LoopingActivate();
  virtual void Activate();
  virtual void SetFormID();
  virtual void GetObjectTypeName();
  virtual void QAvailableInGame();
  virtual void GetObjectTemplate();
  virtual void GetPreviewTransform();
  virtual void GetSoundTagComponent();
  virtual void GetFilledSlots();
  virtual void GetFilledSlotsImpl();
  virtual void GetDesirability();
  virtual void Predestroy();
  virtual void PreModelLoaderQueueing();
  virtual void Slot76();
  virtual void Slot77();
  virtual void IsTalking();
  virtual void ForceEditorLocation();
  virtual void Update3DPosition();
  virtual void UpdateSoundCallBack();
  virtual void SetDialoguewithPlayer();
  virtual void AddDynamicIdleCRC();
  virtual void GetPreviousDynamicIdleCRCS();
  virtual void GetFullLODRef();
  virtual void SetFullLODRef();
  virtual void GetSequencer();
  virtual void QCanUpdateSync();
  virtual void GetAllowPromoteToPersistent();
  virtual void DoesFloat();
  virtual void CheckForCurrentAliasPackage();
  virtual void GetCurrentScene();
  virtual void SetCurrentScene();
  virtual void UpdateInDialogue();
  virtual void GetExclusiveBranch();
  virtual void SetExclusiveBranch();
  virtual void StopCurrentDialogue();
  virtual void FadeCurrentDialogue();
  virtual void PauseCurrentDialogue();
  virtual void ResumeCurrentDialogue();
  virtual void SetActorCause();
  virtual void GetActorCause();
  virtual void GetActorWidthOrRefDiameter();
  virtual void GetActorHeightOrRefBound();
  virtual void GetStartingAngle();
  virtual void GetStartingLocation();
  virtual void SetStartingPosition();
  virtual void UpdateRefLight();
  virtual void RemoveItem();
  virtual void AddWornOutfitImpl();
  virtual void AddWornItem();
  virtual void Slot112();
  virtual void Slot113();
  virtual void SetEquipStateLocked();
  virtual void SendContainerChangedEvent();
  virtual void UnequipArmorFromSlot();
  virtual void RemoveAllObjectsWorn();
  virtual void PostRemoveWornObject();
  virtual void Set3DUpdateFlag();
  virtual void ClearAll3DUpdateFlags();
  virtual void AdjustItemWeight();
  virtual void AddObjecttoContainer();
  virtual void GetLookingAtLocation();
  virtual void GetMagicCaster();
  virtual void GetMagicTarget();
  virtual void IsChild();
  virtual void GetTemplateActorBase();
  virtual void SetTemplateActorBase();
  virtual void GetFaceNodeSkinned();
  virtual void GetFaceNode();
  virtual void ClampToGround();
  virtual void DetachHavok();
  virtual void InitHavok();
  virtual void Load3D();
  virtual void Release3DRelatedData();
  virtual void Set3D();
  virtual void ShouldBackgroundClone();
  virtual void IsReadyForAttach();
  virtual void Slot139();
  virtual void Slot140();
  virtual void GetFullyLoaded3D();
  virtual void Is3rdPersonVisible();
  virtual void PopulateGraphProjectsToLoad();
  virtual void GetTESModel();
  virtual void GetVisualsRace();
  virtual void GetPhysicsTransform();
  virtual void GetBoundMin();
  virtual void GetBoundMax();
  virtual void GetBehaviorRootNameOverrides();
  virtual void GetBehaviorRootNameReplacement();
  virtual void GetBehaviorRootData();
  virtual void OnHeadInitialized();
  virtual void InitNonNPCAnimation();
  virtual void CheckAndFixSkinAndBoneOrder();
  virtual void ModifyAnimationUpdateData();
  virtual void ShouldSaveAnimationOnUnloading();
  virtual void ShouldSaveAnimationOnSaving();
  virtual void ShouldPerformRevert();
  virtual void UpdateAnimation();
  virtual void CollectPickNodes();
  virtual void Slot161();
  virtual void Slot162();
  virtual void GetCurrentBiped();
  virtual void SetBiped();
  virtual void AttachWeapon();
  virtual void RemoveWeapon();
  virtual void CreateInventoryList();
  virtual void DestroyInventoryList();
  virtual void SetRunsInLow();
  virtual void SetObjectReference();
  virtual void MoveHavok();
  virtual void GetLinearVelocity();
  virtual void ApplyMovementDelta();
  virtual void SetActionComplete();
  virtual void SetMovementComplete();
  virtual void Disable();
  virtual void ResetInventory();
  virtual void GetCurrent3D();
  virtual void Slot179();
  virtual void Slot180();
  virtual void Slot181();
  virtual void Slot182();
  virtual void OnAddCellPerformQueueReference();
  virtual void DoMoveToHigh();
  virtual void TryMoveToMiddleLow();
  virtual void TryChangeSkyCellActorsProcessLevel();
  virtual void SetDisplayGeometry();
  virtual void TryUpdateActorLastSeenTime();
  virtual void SaveGameTest();
  virtual void GetSaveParentCell();
  virtual void SetParentCell();
  virtual void IsDead();
  virtual void ProcessInWater();
  virtual void ApplyCurrent();
  virtual void GetDecalGroup();
  virtual void InitDefaultWornImpl();
  virtual void HasKeywordHelper();
  virtual void PlayPickUpSound();
  virtual void GetHeading();
  virtual void SetAvoidanceDisabled();
  virtual void DrawWeaponMagicHands();
  virtual void SetPosition();
  virtual void KillDying();
  virtual void Resurrect();
  virtual void PutActorInChairBedQuick();
  virtual void PutActorOnMountQuick();
  virtual void Update();
  virtual void UpdateNoAI();
  virtual void UpdateMotionDrivenState();
  virtual void UpdateCharacterControllerSimulationSettings();
  virtual void PotentiallyFixRagdollState();
  virtual void UpdateNonRenderSafe();
  virtual void ShouldHandleEquipNow();
  virtual void SetCrimeGoldValue();
  virtual void ModCrimeGoldValue();
  virtual void RemoveCrimeGoldValue();
  virtual void GetCrimeGoldValue();
  virtual void GoToPrison();
  virtual void ServePrisonTime();
  virtual void PayFine();
  virtual void GetCurrentEyeLevel();
  virtual void SetInDialoguewithPlayer();
  virtual void GetCannibal();
  virtual void SetCannibal();
  virtual void GetVampireFeed();
  virtual void SetVampireFeed();
  virtual void InitiateVampireFeedPackage();
  virtual void InitiateCannibalPackage();
  virtual void GetEyeHeading();
  virtual void GetEyeAngles();
  virtual void GetEyeVector();
  virtual void SetRefraction();
  virtual void GetAcrobatics();
  virtual void Get3DUpdateFlag();
  virtual void DropObject();
  virtual void PickUpObject();
  virtual void AttachArrow();
  virtual void DetachArrow();
  virtual void ReloadWeapon();
  virtual void UseAmmo();
  virtual void CalculateCachedOwnerIsInCombatantFaction();
  virtual void GetCombatGroup();
  virtual void SetCombatGroup();
  virtual void CheckValidTarget();
  virtual void InitiateDialogue();
  virtual void EndDialogue();
  virtual void SetUpTalkingActivatorActor();
  virtual void InitiateFlee();
  virtual void InitiateGetUpPackage();
  virtual void PutCreatedPackage();
  virtual void UpdateAlpha();
  virtual void SetAlpha();
  virtual void GetAlpha();
  virtual void IsInCombat();
  virtual void UpdateCombat();
  virtual void StopCombat();
  virtual void GetUsesAttackPercents();
  virtual void GetPowerAttackPercent();
  virtual void WeaponSwingCallBack();
  virtual void SetActorStartingPosition();
  virtual void SetLifeState();
  virtual void HasBeenAttacked();
  virtual void SetBeenAttacked();
  virtual void UseSkill();
  virtual void IsAtPoint();
  virtual void IsInFaction();
  virtual void HasPerkEntries();
  virtual void ForEachPerkEntry();
  virtual void ApplyPerksFromBase();
  virtual void StartPowerAttackCoolDown();
  virtual void IsPowerAttackCoolingDown();
  virtual void HandleHealthDamage();
  virtual void QSpeakingDone();
  virtual void SetSpeakingDone();
  virtual const NiPoint3 &CalculateLOSLocation(NiPoint3 &aResult, ACTOR_LOS_LOCATION aeLocation) const throw();
  char pad08[0xd0 - 8];
  NiPoint3 data_location;
  char padDC[0x300 - 0xdc];
  AIProcess *currentProcess;
  void ForceDetect(Actor *apTarget, bool abForceLOS, float afTime);
};

// src: PC_PDB_2019 0x140daa730
void Actor::ForceDetect(Actor *apTarget, bool abForceLOS, float afTime) {
  if (currentProcess) {
    ActorKnowledge *pknowledge = currentProcess->CreateActorKnowledge(this, apTarget);
    if (pknowledge) {
      DetectionState *pstate = pknowledge->pDetectionState;
      if (!pstate)
        pstate = new DetectionState;
      NiPoint3 visible;
      pstate->SetDetectionData(DetectionLevels(100, 100), DETECTION_TYPE_0,
                               pstate->GetLOS() || abForceLOS,
                               pstate->Get360LOS() || abForceLOS, Torso,
                               apTarget->data_location, apTarget->data_location,
                               apTarget->CalculateLOSLocation(visible, Torso));
      pstate->fDetectionTime = (afTime >= 0 ? afTime : fDetectionForceDetectTime_uValue_str) + AITimer_fTimer;
      pknowledge->SetDetectionState(pstate);
    }
  }
}
}   // namespace ns_Actor_ForceDetect

// @f4 0x140daaa10
namespace ns_Actor_CanDetectActor {
typedef uint64_t vfunc_t(...);

class AIProcess;
class Actor;
class ActorKnowledge;
class CombatGroup;
enum DETECTION_PRIORITY {};
class DetectionState;
class AIProcess {
public:
    ActorKnowledge * CreateActorKnowledge(Actor *, Actor *);
};
class Actor {
public:
    bool CanDetectActor(Actor * apTarget);
};
class ActorKnowledge {
public:
    DetectionState * RequestDetectionState(DETECTION_PRIORITY);
};
class CombatGroup {
public:
    bool IsTarget(Actor *) const;
    int GetTargetDetectionLevel(Actor *) const;
};

// src: PC_PDB_2019 0x140daaa10
bool Actor::CanDetectActor(Actor * apTarget)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apTarget;
    uint8_t *this_00;
    bool v1;
    int v2;
    uint8_t *this_01;
    uint8_t *this_02;
    uint8_t *v3;
    short v4;

    this_01 = (uint8_t *)(*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)self + 0x790)))(self);
    if (this_01 != (uint8_t *)0x0) {
        v1 = ((CombatGroup *)(this_01))->IsTarget((Actor *)(a1));
        if (v1) {
            v2 = ((CombatGroup *)(this_01))->GetTargetDetectionLevel((Actor *)(a1));
            goto LAB;
        }
    }
    if (((a1 != (uint8_t *)0x0) && (this_00 = *(uint8_t **)(self + 0x300), this_00 != (uint8_t *)0x0)) && (this_00[0xdf] == (uint8_t)0x0)) {
        this_02 = ((uint8_t *)(((AIProcess *)(this_00))->CreateActorKnowledge((Actor *)(self), (Actor *)(a1))));
        if (this_02 != (uint8_t *)0x0) {
            v3 = ((uint8_t *)(((ActorKnowledge *)((uint8_t *)this_02))->RequestDetectionState((DETECTION_PRIORITY)(2))));
            if (v3 != (uint8_t *)0x0) {
                v4 = *(short *)(v3 + 0x4e);
                if (*(short *)(v3 + 0x4c) > *(short *)(v3 + 0x4e)) {
                    v4 = *(short *)(v3 + 0x4c);
                }
                v2 = (int)v4;
                goto LAB;
            }
        }
    }
    v2 = -1000;
LAB:
    return (bool)(0 < v2);
}
}   // namespace ns_Actor_CanDetectActor

// @f4 0x140daaad0
namespace ns_Actor_CalculateLOS_TESObjectREFR {
class Actor;

enum ACTOR_LOS_LOCATION
{
    ACTOR_LOS_NONE = 0
};

class TESForm
{
public:
    char pad00[0x1a];
    unsigned char formType;

    Actor* IsActor() { return formType == 0x41 ? (Actor*)this : 0; }
};

class TESObjectREFR : public TESForm
{
public:
    NiPoint3& GetObjectCenter(NiPoint3& arCenter) const;
    static TESObjectREFR* FindReferenceFor3D(NiAVObject* apObject);
};

class Actor : public TESObjectREFR
{
public:
    bool CalculateLOS(TESObjectREFR* apTarget, float afFOV);
    ACTOR_LOS_LOCATION CalculateLOS(Actor* apTarget, float afFOV);
    NiAVObject* CalculateLOS(const NiPoint3& arTarget, NiPoint3& arHit, float afFOV);
};

// src: PC_PDB_2019 0x140daaad0
bool Actor::CalculateLOS(TESObjectREFR* apTarget, float afFOV)
{
    if (apTarget)
    {
        Actor* pActor = apTarget->IsActor();
        if (pActor)
            return CalculateLOS(pActor, afFOV) ? true : false;

        NiPoint3 center;
        NiPoint3 hit;
        const NiPoint3& rCenter = apTarget->GetObjectCenter(center);
        bool bResult = false;
        NiAVObject* pObject = CalculateLOS(rCenter, hit, afFOV);
        if (!pObject || TESObjectREFR::FindReferenceFor3D(pObject) == apTarget)
            bResult = true;
        return bResult;
    }
    return false;
}
}   // namespace ns_Actor_CalculateLOS_TESObjectREFR

// @f4 0x140daab90
namespace ns_Actor_CalculateLOS_TESObjectREFR_NiPoint3 {
class TESObjectREFR
{
public:
    static TESObjectREFR* FindReferenceFor3D(NiAVObject* object);
};

class Actor : public TESObjectREFR
{
public:
    NiAVObject* CalculateLOS(const NiPoint3& targetPosition, NiPoint3& hitPosition, float range);
    bool CalculateLOS(TESObjectREFR* target, const NiPoint3& targetPosition, float range);
};

// src: PC_PDB_2019 0x140daab90
bool Actor::CalculateLOS(TESObjectREFR* target, const NiPoint3& targetPosition, float range)
{
    bool visible = false;
    if (target) {
        NiPoint3 hitPosition;
        NiAVObject* hit = CalculateLOS(targetPosition, hitPosition, range);
        if (!hit || TESObjectREFR::FindReferenceFor3D(hit) == target) visible = true;
    }
    return visible;
}
}   // namespace ns_Actor_CalculateLOS_TESObjectREFR_NiPoint3

// @f4 0x140dab110
namespace ns_Actor_CalculateLOS_NiPoint3 {
struct NiPoint3
{
    float x;
    float y;
    float z;
};

extern const float real_41c80000;

class Actor
{
public:
    bool Actor_CalculateLOS_NiPoint3(const NiPoint3& point, float radius);
    void* Actor_CalculateLOS_NiPoint3_2(const NiPoint3* point, NiPoint3* found, float radius);
};

bool Actor::Actor_CalculateLOS_NiPoint3(const NiPoint3& point, float radius)
{
    NiPoint3 found;
    bool result = true;
    if (Actor_CalculateLOS_NiPoint3_2(&point, &found, radius))
    {
        float dx = found.x - point.x;
        float dy = found.y - point.y;
        float dz = found.z - point.z;
        result = !(dx * dx + dy * dy + dz * dz >= real_41c80000);
    }
    return result;
}
}   // namespace ns_Actor_CalculateLOS_NiPoint3

// @f4 0x140dab180
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_Actor_CalculateLOS_NiPoint3_2 {
#define HK_DISABLE_MATH_CONSTRUCTORS


class Actor;

// src: PC_PDB_2019 0x140e72d50
class bhkCharacterController;

// src: PC_PDB_2019 0x140e72d50
class AIProcess
{
public:
    bhkCharacterController* GetCharController();
};

// src: reasoned name for the collision filter's layer and system group.
class CFilter
{
public:
    enum Layer { kLineOfSight = 41 };

    CFilter() : bits(0) {}
    CFilter(Layer layer, uint16_t group) : bits((uint32_t(group) << 16) | layer) {}

    union
    {
        uint32_t bits;
        struct
        {
            uint16_t layerAndFlags;
            uint16_t systemGroup;
        };
    };
};

// src: PC_PDB_2019 0x141d80640
class bhkNPCollisionObject
{
public:
    CFilter GetCollisionFilterInfo() const throw(); // Q14: Preserve the conditional filter temporary.
};

class bhkCharacterController : public bhkNPCollisionObject {};

// src: reasoned names for the cell attachment state read by the LOS query.
class TESObjectCELL
{
public:
    enum State : uint8_t { kAttached = 8 };

    std::aligned_storage<0x44, 4>::type cellFormData;
    State cellState;
};

// src: PC_PDB_2019 0x140dab330
enum ACTOR_LOS_LOCATION { kLOSEye = 1 };

// src: reasoned name for the dispatch table containing CalculateLOSLocation.
struct ActorVirtualFunctions
{
    typedef void (*VirtualFunction)();

    VirtualFunction inheritedAndEarlierMethods[275];
    // The returned point is constructed in caller-provided storage.
    NiPoint3* (*CalculateLOSLocation)(const Actor*, NiPoint3*, ACTOR_LOS_LOCATION);
};

// src: reasoned names for the reference data and the cell it belongs to.
class TESObjectREFR
{
protected:
    const ActorVirtualFunctions* virtualFunctions;
    std::aligned_storage<0xB0, 8>::type referenceData;
    TESObjectCELL* parentCell;
    std::aligned_storage<0x50, 8>::type referenceRuntimeData;
};

// src: PC_PDB_2019 0x140dab180
class Actor : public TESObjectREFR
{
public:
    NiAVObject* CalculateLOS(const NiPoint3& arTargetLocation, NiPoint3& arHitLocation, float afFOV);
    float CalculateViewDelta(const NiPoint3& arTargetLocation) const;

private:
    // The secondary base subobjects precede the Actor fields.
    std::aligned_storage<0x1C0, 8>::type secondaryBases;
    uint32_t m_uFlags;
    float fUpdateTargetTimer;
    NiPoint3 EditorLocCoord;
    NiPoint3 EditorLocRot;
    TESForm* pEditorLocForm;
    BGSLocation* pEditorLocation;
    AIProcess* pCurrentProcess;
};

// src: reasoned names for the query data and the returned hit.
struct hknpRayCastQueryResult
{
    hkVector4f hitPosition;
    hkVector4f hitNormal;
    std::aligned_storage<0x40, 8>::type hitBodyData;
};

class SpecificItemCollector;

// src: PC_PDB_2019 0x140105f20
class bhkPickData
{
public:
    bhkPickData(CFilter filter, const NiPoint3& start, const NiPoint3& end);

    hkVector4f rayStart;
    hkVector4f rayEnd;
    std::aligned_storage<0x40, 16>::type rayQuery;
    hknpRayCastQueryResult rayResult;
    hkRefPtr<hkReferencedObject> collisionObject;
    void* world;
    SpecificItemCollector* hitCollector;
    unsigned int collectorMode;
};

// src: PC_PDB_2019 0x14063b2c0
class __declspec(align(16)) SpecificItemCollector : public hkBaseObject
{
public:
    SpecificItemCollector(Actor* actor) throw(); // Q14: The query has no unwind cleanup.
    ~SpecificItemCollector() {}

private:
    float earlyOutThreshold;
    unsigned int hints;
    hknpRayCastQueryResult closestHit;
    Actor* ignoredActor;
    std::aligned_storage<0x20, 16>::type filterData;
};

// src: PC_PDB_2019 0x1400fbe70
class TES
{
public:
    NiAVObject* Pick(bhkPickData& pickData) throw(); // Q14: The query has no unwind cleanup.
};

extern TES* tes_2;
extern float fDetectionViewCone_uValue_str;
extern const float DEG_1_Actor;
extern const float DEG_360_Actor;
void HK2NI_NiPoint3(NiPoint3& hitLocation, const hkVector4f& position) throw(); // Q14: The query has no unwind cleanup.

// src: PC_PDB_2019 0x140dab180
NiAVObject* Actor::CalculateLOS(const NiPoint3& arTargetLocation, NiPoint3& arHitLocation, float afFOV)
{
    if (!(afFOV >= 0.0f))
        afFOV = DEG_1_Actor * fDetectionViewCone_uValue_str; // Q14: Preserve the operand order.

    if (!parentCell || parentCell->cellState != TESObjectCELL::kAttached)
        return 0;

    if (!(afFOV >= DEG_360_Actor))
    {
        float viewDelta = CalculateViewDelta(arTargetLocation);
        afFOV *= 0.5f;
        if (viewDelta >= afFOV)
            return 0;
    }

    NiPoint3 origin;
    virtualFunctions->CalculateLOSLocation(this, &origin, kLOSEye);

    bhkCharacterController* controller = pCurrentProcess ? pCurrentProcess->GetCharController() : 0;
    // Q14: Bind directly to the selected filter temporary.
    const CFilter& filter = controller ? static_cast<const CFilter&>(controller->GetCollisionFilterInfo())
                                       : static_cast<const CFilter&>(CFilter());
    bhkPickData pickRes(CFilter(CFilter::kLineOfSight, filter.systemGroup), origin, arTargetLocation);
    SpecificItemCollector collector(this);
    TES* tes = tes_2; // Q14: Read the singleton before setting the collector.
    pickRes.hitCollector = &collector;
    pickRes.collectorMode = 1;

    NiAVObject* hit = tes->Pick(pickRes);
    if (hit)
        HK2NI_NiPoint3(arHitLocation, pickRes.rayResult.hitPosition);

    return hit;
}
}   // namespace ns_Actor_CalculateLOS_NiPoint3_2
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x140dab330
namespace ns_Actor_CalculateLOSLocation {
struct NiAVObject {
    char precedingWorldTranslation[0xa0];
    NiPoint3 worldTranslation;

    void GetWorldTranslation(NiPoint3& result) const
    {
        result.x = worldTranslation.x;
        const float y = worldTranslation.y;
        const float z = worldTranslation.z;
        result.y = y;
        result.z = z;
    }
};

class Actor;
class AIProcess {
public:
    bool GetActorEyeLocation(const Actor*, NiPoint3&) const;
};

extern "C" const NiAVObject* AIProcess_GetHeadNode(const AIProcess*);
extern "C" const NiAVObject* AIProcess_GetTorsoNode(const AIProcess*);
extern "C" const float real_3e19999a, real_3f000000, real_3f59999a;

enum ACTOR_LOS_LOCATION { kOrigin, kEyes, kHead, kTorso, kLowerBody };

class Actor {
public:
    virtual NiPoint3 CalculateLOSLocation(ACTOR_LOS_LOCATION) const;
    float GetCurrentHeight() const;

private:
    float GetCurrentEyeLevel() const
    {
        typedef float (*EyeHeightMethod)(const Actor*);
        const EyeHeightMethod* methods = *reinterpret_cast<const EyeHeightMethod* const*>(this);
        return methods[0x6e8 / sizeof(void*)](this);
    }

    char precedingLocation[0xd0 - sizeof(void*)];
    NiPoint3 location;
    char precedingCurrentProcess[0x300 - 0xdc];
    AIProcess* currentProcess;
};

// src: PC_PDB_2019 0x140dab330
NiPoint3 Actor::CalculateLOSLocation(ACTOR_LOS_LOCATION locationType) const
{
    NiPoint3 result = location;
    const NiAVObject* node;
    switch (locationType) {
    case kEyes: {
        NiPoint3 eyeLocation;
        if (currentProcess && currentProcess->GetActorEyeLocation(this, eyeLocation)) {
            const float x = eyeLocation.x, y = eyeLocation.y;
            result.x = x;
            const float z = eyeLocation.z;
            result.y = y;
            result.z = z;
        } else if ((node = currentProcess ? AIProcess_GetHeadNode(currentProcess) : nullptr) != nullptr) {
            node->GetWorldTranslation(result);
        } else {
            result.z += GetCurrentEyeLevel();
        }
        break;
    }
    case kHead:
        if ((node = currentProcess ? AIProcess_GetHeadNode(currentProcess) : nullptr) != nullptr)
            node->GetWorldTranslation(result);
        else
            result.z += GetCurrentHeight() * real_3f59999a;
        break;
    case kTorso:
        if ((node = currentProcess ? AIProcess_GetTorsoNode(currentProcess) : nullptr) != nullptr)
            node->GetWorldTranslation(result);
        else
            result.z += GetCurrentHeight() * real_3f000000;
        break;
    case kLowerBody:
        result.z += GetCurrentHeight() * real_3e19999a;
        break;
    default:
        break;
    }
    return result;
}
}   // namespace ns_Actor_CalculateLOSLocation

// @f4 0x140dab4a0
namespace ns_Actor_IsPointInViewCone {
extern "C" float Actor_CalculateViewDelta(float a, float b);
extern "C" float real_3f000000;

extern "C" bool Actor_IsPointInViewCone(float a, float b, float c)
{
    float r = Actor_CalculateViewDelta(a, b);
    c *= real_3f000000;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    return c > r;
}
}   // namespace ns_Actor_IsPointInViewCone

// @f4 0x140dab700
namespace ns_Actor_IsPointInAimCone {
extern "C" float Actor_CalculateAimDelta(float a, float b);
extern "C" float real_3f000000;

extern "C" bool Actor_IsPointInAimCone(float a, float b, float c)
{
    float r = Actor_CalculateAimDelta(a, b);
    c *= real_3f000000;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    return c > r;
}
}   // namespace ns_Actor_IsPointInAimCone

// @f4 0x140dab9c0
namespace ns_Actor_IsPointInHeadingCone {
class Actor;
// Computes the distance of the point from the object.  src: traced callee
extern "C" float Actor_CalculateHeadingDelta(void* pObject, void* pPoint);

// The comparison scale.  src: data in the executable
extern "C" float real_3f000000;

// Tells whether the point is farther than the scaled limit.
// src: reasoned name
bool Actor_IsPointInHeadingCone(void* pObject, void* pPoint, float fLimit)
{
    float fDistance = Actor_CalculateHeadingDelta(pObject, pPoint);

    float& fScaled = fLimit;
    fScaled *= real_3f000000;
    return fScaled > fDistance;
}
}   // namespace ns_Actor_IsPointInHeadingCone

// @f4 0x140dac090
namespace ns_Actor_CalculateDetectionRange {
// src: PC_PDB_2019 0x140dac090
class Actor;

struct DetectionFormulaData
{
    DetectionFormulaData();
    int eType;          // +0x00
    char pad04[0x60];
    bool bFlag64;       // +0x64
    bool bFlag65;       // +0x65
    char pad66[0x1a];
};

bool GatherDetectionFormulaData(Actor& arActor, Actor& arTarget, DetectionFormulaData& arData, int aiFlag); // GatherDetectionFormulaData

class AiFormulas
{
public:
    static void CalculateDetectionFormula(Actor& arActor, Actor& arTarget, DetectionFormulaData& arData);
    static float CalculateDetectionRange(const DetectionFormulaData& arData, float afDetectionLevel);
};

class AIProcess;
class Actor
{
public:
    char pad[0x300];
    AIProcess* pCurrentProcess; // +0x300
    float CalculateDetectionRange(Actor& arTarget, float afDetectionLevel);
};

float Actor::CalculateDetectionRange(Actor& arTarget, float afDetectionLevel)
{
    float fRange = -3.402823466e+38f;
    DetectionFormulaData detectionData;
    detectionData.bFlag64 = true;
    detectionData.bFlag65 = true;
    detectionData.eType = 2;
    if (pCurrentProcess && arTarget.pCurrentProcess && GatherDetectionFormulaData(*this, arTarget, detectionData, true))
    {
        AiFormulas::CalculateDetectionFormula(*this, arTarget, detectionData);
        fRange = AiFormulas::CalculateDetectionRange(detectionData, afDetectionLevel);
    }
    return fRange;
}
}   // namespace ns_Actor_CalculateDetectionRange

// @f4 0x140dac140
namespace ns_Actor_CalculateVisualDetectionRange {

struct DetectionFormulaData
{
    int eType;                  // 0x00
    char pad04[0x34];
    float fTargetAngle;         // 0x38
    float fTargetVerticalAngle; // 0x3c
    char pad40[0x24];
    bool bFlagA;                // 0x64
    bool bFlagB;                // 0x65
    char pad66[0x1a];
    DetectionFormulaData();
};

class Actor
{
public:
    char pad[0x300];
    AIProcess* currentProcess;     // 0x300

    AIProcess* GetCurrentProcess() const { return currentProcess; }
    float CalculateVisualDetectionRange(Actor& arTarget, float afTargetAngle, float afTargetVerticalAngle, float afDetectionLevel);
};

class AiFormulas
{
public:
    static void CalculateDetectionFormula(Actor& arActor, Actor& arTarget, DetectionFormulaData& arData);
    static float CalculateDetectionRange(const DetectionFormulaData& arData, float afDetectionLevel);
};

bool GatherDetectionFormulaData(Actor* apActor, Actor* apTarget, DetectionFormulaData& arData, int aiType);

extern const float fDetectionViewCone_uValue_str;
extern const float DEG_1_Actor;
extern const float real_3f000000;
extern const float real_ff7fffff;

// src: PC_PDB_2019 0x140dac140
float Actor::CalculateVisualDetectionRange(Actor& arTarget, float afTargetAngle, float afTargetVerticalAngle, float afDetectionLevel)
{
    DetectionFormulaData detectionData;
    detectionData.bFlagB = true;
    detectionData.eType = 2;
    detectionData.fTargetAngle = afTargetAngle;
    detectionData.bFlagA = DEG_1_Actor * fDetectionViewCone_uValue_str * real_3f000000 > afTargetAngle;
    detectionData.fTargetVerticalAngle = afTargetVerticalAngle;
    if (GetCurrentProcess() && arTarget.GetCurrentProcess() && GatherDetectionFormulaData(this, &arTarget, detectionData, 2))
    {
        AiFormulas::CalculateDetectionFormula(*this, arTarget, detectionData);
        return AiFormulas::CalculateDetectionRange(detectionData, afDetectionLevel);
    }
    return real_ff7fffff;
}
}   // namespace ns_Actor_CalculateVisualDetectionRange

// @f4 0x140dac230
namespace ns_Actor_CalculateSoundDetectionRange {
// src: PC_PDB_2019 0x140dac230 (Actor::CalculateSoundDetectionRange(Actor&, bool, float) in f4decomp_symbols.json)


struct DetectionFormulaData
{
    DetectionFormulaData();

    uint8_t pad00[0x65];
    bool soundOnly;  // 65
    uint8_t pad66[0x80 - 0x66];
};

struct Actor
{
    float Actor_CalculateSoundDetectionRange(Actor& target, bool soundOnly, float distance);
    bool GatherDetectionFormulaData(Actor& target, DetectionFormulaData& data, uint32_t type);

    uint8_t pad000[0x300];
    AIProcess* pCurrentProcess;  // 300
};

void AiFormulas_CalculateDetectionFormula(Actor& actor, Actor& target, DetectionFormulaData& data);
float AiFormulas_CalculateSoundDetectionRange(const DetectionFormulaData& data, float distance);

float Actor::Actor_CalculateSoundDetectionRange(Actor& target, bool soundOnly, float distance)
{
    float range = -FLT_MAX;
    DetectionFormulaData data;
    data.soundOnly = soundOnly;
    if (pCurrentProcess && target.pCurrentProcess && GatherDetectionFormulaData(target, data, 3)) {
        AiFormulas_CalculateDetectionFormula(*this, target, data);
        range = AiFormulas_CalculateSoundDetectionRange(data, distance);
    }
    return range;
}
}   // namespace ns_Actor_CalculateSoundDetectionRange

// @f4 0x140dac2e0
namespace ns_Actor_CalculateNormalizedLightLevel {
class TESObjectCELL
{
public:
    std::aligned_storage<0x40, 8>::type formComponents;
    uint8_t cellFlags;  // src: reasoned name for the cell type flags

    enum { kInterior = 1 };
};

class TESWorldSpace
{
public:
    std::aligned_storage<0x190, 8>::type worldspaceData;
    TESWorldSpace* parentWorld;  // src: reasoned name from the parent world test
};

class TESObjectREFR
{
public:
    TESWorldSpace* GetWorldSpace() const;  // src: PC_PDB_2019 0x14040f290

    std::aligned_storage<0xb8, 8>::type referenceData;
    TESObjectCELL* parentCell;  // src: reasoned name from the interior cell test
    std::aligned_storage<0x50, 8>::type referenceState;
};


class Actor : public TESObjectREFR
{
public:
    float CalculateNormalizedLightLevel() const;

    std::aligned_storage<0x1f0, 8>::type actorBaseAndEditorData;
    AIProcess* pCurrentProcess;  // src: PC_PDB_2019 0x140dac2e0
};

// src: PC_PDB_2019
extern SettingT<GameSettingCollection> iLightLevelMax;
extern SettingT<GameSettingCollection> fSneakLightExteriorMult;
extern SettingT<GameSettingCollection> fSneakLightMult;

// src: PC_PDB_2019 0x140dac2e0
float Actor::CalculateNormalizedLightLevel() const
{
    float lightLevel = 0.0f;
    if (pCurrentProcess)
    {
        lightLevel = pCurrentProcess->GetActorLightLevel();
        pCurrentProcess->SetShouldCalculateLight();

        bool exterior;
        if (parentCell && (parentCell->cellFlags & TESObjectCELL::kInterior))
        {
            exterior = false;
        }
        else
        {
            exterior = true;
            TESWorldSpace* world = GetWorldSpace();
            if (world && world->parentWorld)
                exterior = false;
        }

        const float maxLightLevel = static_cast<float>(iLightLevelMax.uValue.i);
        if (lightLevel >= maxLightLevel)
            lightLevel = maxLightLevel;

        const float lightMultiplier = exterior ? fSneakLightExteriorMult.uValue.f : fSneakLightMult.uValue.f;
        lightLevel *= lightMultiplier;
    }
    return lightLevel;
}
}   // namespace ns_Actor_CalculateNormalizedLightLevel

// @f4 0x140dac3b0
namespace ns_Actor_GetHeadTrackConeAngle {
extern uint8_t FixedStrings_strMaxHeadTrackAngle;
extern const float real_40000000;
inline bool HasNumericQueryFlag(uint32_t flags) { return (flags >> 15) & 1; }
// src: reasoned — evaluates a flagged numeric property and applies its unit
// conversion.
float GetConvertedNumericProperty(void *object) {
  uint8_t *data = static_cast<uint8_t *>(object);
  const void *state = *reinterpret_cast<void **>(data + 0x418);
  float value = 0.0f;
  if (HasNumericQueryFlag(*reinterpret_cast<const uint32_t *>(
          static_cast<const uint8_t *>(state) + 0x1A0))) {
    void *component = data + 0x48;
    typedef void (*ReadProperty)(void *, const void *, float *);
    (*static_cast<ReadProperty **>(component))[19](component, &FixedStrings_strMaxHeadTrackAngle,
                                                   &value);
  }
  value *= real_40000000;
  return value;
}
}   // namespace ns_Actor_GetHeadTrackConeAngle

// @f4 0x140dac410
namespace ns_Actor_IsTargetInAggroRadius {
class TESPackage;
class TESAIForm {
public:
    bool HasAnAggroRadius() const;
    unsigned int GetAggroRadius(unsigned int radius) const;
};

class TESNPC {
    unsigned char beforeAIData[0xf8];
public:
    TESAIForm aiData;
};

class ActorPackage {
    BSSpinLock packageLock;
public:
    TESPackage* package;
private:
    unsigned char unmodeledPackageState[0x18];
    unsigned short modifiedInterruptFlag;
public:
    bool UsesAggroRadius() const { return (modifiedInterruptFlag >> 6) & 1; }
};

bool HasOptionalByteAt10Offset575(const unsigned char* const* processState);

class AIProcess {
    const unsigned char* processState[3];
    ActorPackage package;
public:
    ActorPackage* GetActorPackageThatIsRunning();
    ActorPackage* GetCurrentActorPackage() { return package.package ? &package : nullptr; }
    bool HasAggroRadiusOverride() const { return HasOptionalByteAt10Offset575(processState); }
};

class NiPoint3A {
public:
    NiPoint3A operator-(const NiPoint3A& other) const {
        NiPoint3A result;
        result.value = _mm_sub_ps(value, other.value);
        return result;
    }

    float DistanceSquared(const NiPoint3A& other) const {
        const NiPoint3A offset = *this - other;
        const float y = offset.value.m128_f32[1];
        const float x = offset.value.m128_f32[0];
        const float z = offset.value.m128_f32[2];
        return x * x + y * y + z * z;
    }

private:
    __m128 value;
};

enum ACTOR_AGGRO_RADIUS { kFirstRadius = 0, kAllRadii = 3 };

class Actor {
public:
    bool IsTargetInAggroRadius(Actor* target, ACTOR_AGGRO_RADIUS radius);

private:
    enum Flag : unsigned char { kCommanded = 1 };

    ActorPackage* GetCurrentActorPackage() {
        if (!currentProcess)
            return nullptr;
        ActorPackage* package = currentProcess->GetCurrentActorPackage();
        if (actorFlags & kCommanded)
            package = currentProcess->GetActorPackageThatIsRunning();
        return package;
    }

    unsigned char beforePosition[0xd0];
    NiPoint3A position;
    TESNPC* baseObject;
    unsigned char beforeProcess[0x300 - 0xe8];
    AIProcess* currentProcess;
    unsigned char beforeActorFlags[0x43e - 0x308];
    unsigned char actorFlags;
};

// src: PC_PDB_2019 0x140dac410
bool Actor::IsTargetInAggroRadius(Actor* target, ACTOR_AGGRO_RADIUS radius) {
    if (baseObject->aiData.HasAnAggroRadius() && !(currentProcess && currentProcess->HasAggroRadiusOverride())) {
        ActorPackage* package = GetCurrentActorPackage();
        if (!package || package->UsesAggroRadius()) {
            unsigned int maxRadius = 0;
            if (radius == kAllRadii) {
                for (unsigned int index = kFirstRadius; index < kAllRadii; ++index) {
                    const unsigned int limit = baseObject->aiData.GetAggroRadius(index);
                    maxRadius = maxRadius > limit ? maxRadius : limit;
                }
            } else {
                maxRadius = baseObject->aiData.GetAggroRadius(radius);
            }
            if (maxRadius != 0 &&
                !(position.DistanceSquared(target->position) >= static_cast<float>(maxRadius * maxRadius)))
                return true;
        }
    }
    return false;
}
}   // namespace ns_Actor_IsTargetInAggroRadius

// @f4 0x140dacb70
namespace ns_Actor_StartFlightAction {

struct TESObjectREFR {
    char pad0[0x20];
    BSHandleRefObject refs;
};

struct RefPtr {
    TESObjectREFR* p;
    __forceinline RefPtr() throw() : p(0) {}
    __forceinline ~RefPtr() throw() { if (p) p->refs.DecRefCount(); }
};

struct NamedThing {
    char pad0[0x50];
    BSFixedString name;
};

struct BSPathingRequest {
    virtual void DeleteThis(int) throw();
    virtual int GetId() throw();
    volatile long m_refCount;
    char pad0c[0x134];
    uint32_t hRef;
    char pad144[0x1c];
    int iAction;
    uint32_t hTarget;
    char pad168[0x18];
    NamedThing* p180;
    NamedThing* p188;
};

struct ReqPtr {
    BSPathingRequest* p;
    __forceinline ReqPtr() throw() : p(0) {}
    __forceinline ~ReqPtr() throw() {
        BSPathingRequest* q = p;
        if (q && _InterlockedDecrement(&q->m_refCount) == 0) q->DeleteThis(1);
    }
};

struct ActionList {
    char pad0[0x20];
    void* actions[1];
};

struct ActionData;
struct Actor;
struct FW { float f; __forceinline FW(float v) throw() : f(v) {} };
void ActionInput_ctor(ActionData*, int, Actor*, void*, TESObjectREFR*, FW) throw();
void BSFixedString_ctor(BSFixedString*) throw();
void BSFixedString_dtor(BSFixedString*) throw();
void ActionInput_dtor(ActionData*) throw();
extern char TESActionData_vftable[];
extern char BGSActionData_vftable[];
struct ActionData {
    void* vtable;
    char pad8[0x20];
    BSFixedString str1;
    BSFixedString str2;
    uint32_t f38;
    char pad3c[4];
    __m128i xmm;
    uint32_t f50;
    char pad54[4];
    uint32_t f58;
    char pad5c[4];
    __forceinline ActionData(int prio, Actor* src, void* action, TESObjectREFR* target, FW data) throw() {
        ActionInput_ctor(this, prio, src, action, target, data);
        BSFixedString_ctor(&str1);
        BSFixedString_ctor(&str2);
        f38 = 0;
        xmm = _mm_setzero_si128();
        f50 = 0;
        f58 = 0;
        vtable = TESActionData_vftable;
    }
    __forceinline ~ActionData() throw() {
        vtable = BGSActionData_vftable;
        BSFixedString_dtor(&str2);
        BSFixedString_dtor(&str1);
        ActionInput_dtor(this);
    }
};

struct Actor;

extern void* BSTSingletonSDMBase_pinstanceS_ActorMediator;

void* Actor_GetCurrentActorMover(Actor*) throw();
void ActorMover_GetCurrentRequest(void*, ReqPtr*) throw();
int PathingRequestFlyAction_GetClassType() throw();
__declspec(noalias) void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(uint32_t*, RefPtr*) throw();
ActionList* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance() throw();
void BSFixedString_operator_assign(BSFixedString*, BSFixedString*) throw();
bool TESCondition_IsTrue_TESObjectREFR(void*, TESObjectREFR*, TESObjectREFR*) throw();
void ActorMediator_DoAction(void*, ActionData*) throw();

struct Actor {
    void StartFlightAction() throw();
};

void Actor::StartFlightAction() throw()
{
    ReqPtr sprequest;
    ActorMover_GetCurrentRequest(Actor_GetCurrentActorMover(this), &sprequest);
    if (sprequest.p && sprequest.p->GetId() == PathingRequestFlyAction_GetClassType()) {
        BSPathingRequest* req = sprequest.p;
        RefPtr spref;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&req->hRef, &spref);
        RefPtr sptarget;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&req->hTarget, &sptarget);
        int idx = req->iAction;
        ActionList* list = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
        ActionData actionData(0, this, list->actions[idx], sptarget.p, FW(0.0f));
        if (TESCondition_IsTrue_TESObjectREFR((char*)req->p180 + 0x20, spref.p, sptarget.p))
            BSFixedString_operator_assign(&actionData.str1, &req->p180->name);
        else
            BSFixedString_operator_assign(&actionData.str1, &req->p188->name);
        ActorMediator_DoAction(BSTSingletonSDMBase_pinstanceS_ActorMediator, &actionData);
    }
}
}   // namespace ns_Actor_StartFlightAction

// @f4 0x140dad120
namespace ns_Actor_RequestStopHover {
void Actor_RequestFlight();

void Actor_RequestStopHover(void)
{
    Actor_RequestFlight();
    return;
}
}   // namespace ns_Actor_RequestStopHover

// @f4 0x140dad130
void Actor_HasRequestedFlight();

void Actor_HasRequestedStopHover(void)
{
    Actor_HasRequestedFlight();
    return;
}

// @f4 0x140dad2a0
namespace ns_Actor_SetFlying {
class hknpCharacterState {
public:
    enum hknpCharacterStateType { HK_CHARACTER_ON_GROUND = 0, HK_CHARACTER_FLYING = 4 };
};

class hknpCharacterContext {
public:
    hknpCharacterState::hknpCharacterStateType getState() const;

private:
    __declspec(align(16)) char characterStateData[0x60];
};

class bhkCharacterController {
public:
    typedef hknpCharacterState::hknpCharacterStateType StateType;
    StateType GetState() const { return characterContext.getState(); }
    void SetTrueState(StateType state);

    void SetFlying(bool flying)
    {
        const StateType state = flying ? hknpCharacterState::HK_CHARACTER_FLYING : hknpCharacterState::HK_CHARACTER_ON_GROUND;
        pendingState = state;
        SetTrueState(state);
    }

private:
    char beforeCharacterContext[0x2a0];
    hknpCharacterContext characterContext;
    uint32_t collisionFilterInfo;
    StateType pendingState;
};

class AIProcess {
public:
    bhkCharacterController* GetCharController();
};

class MovementControllerNPC {
public:
    void SetFlying(bool flying);
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

class Actor;
namespace ActorUtils {
    bool FixupCollisionForLandedFlyingActor(Actor& actor);
}

class Actor {
public:
    void SetFlying(bool flying);

private:
    char beforeCurrentProcess[0x300];
    AIProcess* pCurrentProcess;
    char beforeMovementController[0x318 - 0x308];
    BSTSmartPointer<MovementControllerNPC> spMovementController;
};

// src: PC_PDB_2019 0x140dad2a0
void Actor::SetFlying(bool flying)
{
    if (pCurrentProcess) {
        if (bhkCharacterController* controller = pCurrentProcess->GetCharController()) {
            const bool wasFlying = controller->GetState() == hknpCharacterState::HK_CHARACTER_FLYING;
            controller->SetFlying(flying);
            if (wasFlying && !flying)
                ActorUtils::FixupCollisionForLandedFlyingActor(*this);
        }
    }
    spMovementController->SetFlying(flying);
}
}   // namespace ns_Actor_SetFlying

// @f4 0x140dad340
namespace ns_Actor_GetFlightLandingRequestType {
class Actor;
// The pathing request object: vtable slot 0 deletes it, slot 1 returns the
// request kind, the refcount sits at +0x08 and the payload id at +0x170.
// src: reasoned name
class PathObject
{
public:
    virtual void Delete(uint32_t uiFree);   // +0x00
    virtual uint32_t GetKind();             // +0x08

    long m_iRefCount;                       // +0x08
    char pad0C[0x164];                      // +0x0c
    int32_t m_iField170;                    // +0x170
};

// Produces the lookup result for the context.  src: reasoned name
extern "C" void* Actor_GetCurrentActorMover(void* pContext);

// Resolves the request object from the lookup result.  src: reasoned name
extern "C" void ActorMover_GetCurrentRequest(void* pSource, PathObject** ppObject);

// Returns the interned "PathingRequestFlyLand" kind id.  src: reasoned name
extern "C" uint32_t PathingRequestFlyLand_GetClassType(void);

// Releases the object, deleting it when the count reaches zero.  src: reasoned name
inline void ReleasePathObject(PathObject* pObject)
{
    if (pObject != NULL && _InterlockedDecrement(&pObject->m_iRefCount) == 0)
        pObject->Delete(1);
}

// Returns the fly-land request id when the context resolves to one, else 0.
// src: reasoned name
int32_t Actor_GetFlightLandingRequestType(Actor* pContext)
{
    PathObject* pObject = NULL;
    ActorMover_GetCurrentRequest(Actor_GetCurrentActorMover(pContext), &pObject);

    int32_t iResult = 0;
    if (pObject != NULL)
    {
        if (pObject->GetKind() == PathingRequestFlyLand_GetClassType())
        {
            if (pObject != NULL)
                iResult = pObject->m_iField170;
        }
    }

    ReleasePathObject(pObject);

    return iResult;
}
}   // namespace ns_Actor_GetFlightLandingRequestType

// @f4 0x140dadae0
namespace ns_Actor_InitItemImpl {
// Vtable slots used by Actor::InitItemImpl.
struct ActorVTable {
    void* unused[0x114];
    void (*CreateMovementController)(void* actor);
};

// Partial Actor layout.  src: PDB 1.10.155
class TESRace;
struct Actor {
    void* vtable;                       // 0x000
    char pad008[0x8];                   // 0x008
    unsigned int iFormFlags;            // 0x010
    char pad014[0x14];                  // 0x014
    unsigned int m_uiRefCount;          // 0x028
    char pad02c[0xb4];                  // 0x02c
    struct ActorData* pData;            // 0x0e0
    char pad0e8[0x330];                 // 0x0e8
    void* pRace;                        // 0x418
    char pad420[0x1c];                  // 0x420
    unsigned int uiFlags;               // 0x43c
};

struct ActorData {
    char pad000[0x70];
    unsigned int dataFlags;             // 0x070
    char pad074[0x144];                 // 0x074
    void* raceField;                    // 0x1b8
};

struct SaveLoadGame {
    char pad000[0x360];
    unsigned int iGlobalFlags;          // 0x360
};

extern "C" SaveLoadGame* pSaveLoadGame;
extern "C" void* TESObjectREFR_pPlayerRefr;
extern "C" void* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern "C" unsigned BSUntypedPointerHandle_21_5_hNull;

void TESObjectREFR_InitItemImpl(void* actor);
void BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(unsigned int* handle, void* actor);
void ProcessLists_AddActorToInitPackageLocationsQueue(void* processLists, unsigned int* handle);
void TESNPC_StoreUniqueActor(void* actor);
void ProcessLists_AddActorToTempChangeList(void* processLists, void* actor);
bool TESObjectREFR_GetEditorUnconscious(void* actor);
void Actor_SetUnconscious(void* actor, bool enable);
bool Actor_ShouldCutNavmesh(void* actor);
void TESForm_SetObstacle(void* actor, bool enable);

// Actor::InitItemImpl  // src: PDB 1.10.155
void Actor_InitItemImpl(Actor* self)
{
    self->pRace = self->pData->raceField;
    TESObjectREFR_InitItemImpl(self);
    ((ActorVTable*)self->vtable)->CreateMovementController(self);

    if (((unsigned char)((unsigned int)pSaveLoadGame->iGlobalFlags >> 1) & 1) == 0 && self != TESObjectREFR_pPlayerRefr)
    {
        unsigned int handle;
        if ((self->m_uiRefCount & 0x3ff) == 0)
            handle = BSUntypedPointerHandle_21_5_hNull;
        else
            BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(&handle, self);
        ProcessLists_AddActorToInitPackageLocationsQueue(BSTSingletonSDMBase_pinstanceS_ProcessLists, &handle);
    }

    if (((unsigned char)((unsigned int)self->pData->dataFlags >> 5) & 1) != 0)
        TESNPC_StoreUniqueActor(self);

    if (((unsigned char)((unsigned int)self->iFormFlags >> 0xb) & 1) != 0)
        ProcessLists_AddActorToTempChangeList(BSTSingletonSDMBase_pinstanceS_ProcessLists, self);

    if (((unsigned char)((unsigned int)self->pData->dataFlags >> 6) & 1) != 0)
        self->uiFlags |= 0x4000000;

    if (TESObjectREFR_GetEditorUnconscious(self))
        Actor_SetUnconscious(self, true);

    if (Actor_ShouldCutNavmesh(self))
        TESForm_SetObstacle(self, true);
}
}   // namespace ns_Actor_InitItemImpl

// @f4 0x140dadbf0
namespace ns_Actor_QMovementControllerNPC {
    struct Actor { char m_pad[1];
    Actor* QMovementControllerNPC();
};
Actor* Actor::QMovementControllerNPC() { return (Actor*)((char*)this + 0x318); }
}   // namespace ns_Actor_QMovementControllerNPC

// @f4 0x140dadd30
namespace ns_Actor_DestroyMovementController {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void Actor_DestroyMovementController(char* self)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x318));
    if (value1 != 0) {
        *reinterpret_cast<char**>((self + 0x318)) = 0;
        long interlockedDecrement = _InterlockedDecrement(reinterpret_cast<long*>((value1 + 0x8)));
        if (interlockedDecrement == 0) {
            char* value3 = *reinterpret_cast<char**>(value1);
            (*reinterpret_cast<void (***)(char*, uint32_t)>(value1))[0](value1, 1);
        }
        return;
    }
}
}   // namespace ns_Actor_DestroyMovementController

// @f4 0x140dadd70
namespace ns_Actor_ForceMovementControllerToHigh {
class Actor;
extern void Actor_ForceMovementControllerActive(void* context, bool flag);
void Actor_ForceMovementControllerToHigh(Actor* context)
{
    Actor_ForceMovementControllerActive(context, true);
}
}   // namespace ns_Actor_ForceMovementControllerToHigh

// @f4 0x140dadd80
namespace ns_Actor_ForceMovementControllerToNotHigh {
class Actor;
extern void Actor_ForceMovementControllerActive(void* context, unsigned int value);
void Actor_ForceMovementControllerToNotHigh(Actor* context)
{
    Actor_ForceMovementControllerActive(context, 0);
}
}   // namespace ns_Actor_ForceMovementControllerToNotHigh

// @f4 0x140dadf50
namespace ns_Actor_TurnOffHeadtracking {
struct Actor;
struct ActorManager;
void AIProcess_ClearDefaultHeadTrackTarget(ActorManager* manager, Actor* update);
void AIProcess_DisableLookAt(ActorManager* manager, Actor* update);

struct ActorState
{
    uint8_t state[0x1a0];
    uint32_t flags;

    bool NeedsRefresh() const { return (flags >> 15) & 1; }
};

struct Actor
{
    uint8_t updateState[0x130];
    uint32_t flags;
    uint8_t managerState[0x1cc];
    ActorManager* pCurrentProcess;
    uint8_t actorState[0x110];
    ActorState* actor;

    void Actor_TurnOffHeadtracking();
};

void Actor::Actor_TurnOffHeadtracking()
{
    flags &= 0x7fffffffu;
    if (pCurrentProcess)
    {
        AIProcess_ClearDefaultHeadTrackTarget(pCurrentProcess, this);
        if (actor->NeedsRefresh())
            AIProcess_DisableLookAt(pCurrentProcess, this);
    }
}
}   // namespace ns_Actor_TurnOffHeadtracking

// @f4 0x140dae3f0
namespace ns_Actor_SetPathfindingGoal_NiPoint3 {
class Actor;
class TESObjectCELL;
class TESWorldSpace;
extern "C" void* Actor_GetCurrentActorMover(void* a1, void* a2, void* a3, void* a4);
extern "C" void ActorMover_SetGoal_NiPoint3(void* handle, void* a2, void* a3, void* a4, float a5, uint64_t a6);

// The per-thread flag at TLS offset 0x9c0.  src: reasoned name
extern "C" __declspec(thread) int32_t etMemContextS;

// src: reasoned name — runs the operation with the thread flag set.
void Actor_SetPathfindingGoal_NiPoint3(Actor* self, void* aGoalLocation, TESObjectCELL* apCell, TESWorldSpace* apWorldSpace, float afTargetRadius, uint64_t apAvoidNodes)
{
    int32_t saved = etMemContextS;
    etMemContextS = 0x4a;

    ActorMover_SetGoal_NiPoint3(Actor_GetCurrentActorMover(self, aGoalLocation, apCell, apWorldSpace), aGoalLocation, apCell, apWorldSpace, afTargetRadius, apAvoidNodes);

    etMemContextS = saved;
}
}   // namespace ns_Actor_SetPathfindingGoal_NiPoint3

// @f4 0x140dae490
namespace ns_Actor_SetPathfindingGoal_TESObjectREFR {
class Actor;
class BSPathingAvoidNodeArray;
class TESObjectREFR;
extern __declspec(thread) int etMemContextS;
void* Actor_GetCurrentActorMover(void*, void*, float, void*);
void* ActorMover_SetGoal_TESObjectREFR(void*, void*, float, void*);

void Actor_SetPathfindingGoal_TESObjectREFR(Actor* apArg1, TESObjectREFR* apArg2, float apArg3, BSPathingAvoidNodeArray* apArg4)
{
    int value = etMemContextS;
    etMemContextS = 0x4a;
    void* result = Actor_GetCurrentActorMover(apArg1, apArg2, apArg3, apArg4);
    ActorMover_SetGoal_TESObjectREFR(result, apArg2, apArg3, apArg4);
    etMemContextS = value;
}
}   // namespace ns_Actor_SetPathfindingGoal_TESObjectREFR

// @f4 0x140dae520
namespace ns_Actor_SetPathfindingGoalAndAngle_NiPoint3 {
class Actor;
class BSPathingAvoidNodeArray;
class TESObjectCELL;
class TESWorldSpace;
extern __declspec(thread) int etMemContextS;
void* Actor_GetCurrentActorMover(void*, void*, void*, void*);
void* ActorMover_SetGoalAndAngle_NiPoint3(void*, void*, void*, void*, float, float, float, void*);

void Actor_SetPathfindingGoalAndAngle_NiPoint3(Actor* apArg1, void* apArg2, TESObjectCELL* apArg3, TESWorldSpace* apArg4, float apArg5, float apArg6, float apArg7, BSPathingAvoidNodeArray* apArg8)
{
    int value = etMemContextS;
    etMemContextS = 0x4a;
    ActorMover_SetGoalAndAngle_NiPoint3((Actor_GetCurrentActorMover(apArg1, apArg2, apArg3, apArg4)), apArg2, apArg3, apArg4, apArg5, apArg6, apArg7, apArg8);
    etMemContextS = value;
}
}   // namespace ns_Actor_SetPathfindingGoalAndAngle_NiPoint3

// @f4 0x140dae5e0
namespace ns_Actor_SetPathfindingGoalAndAngle_TESObjectREFR {
class Actor;
class BSPathingAvoidNodeArray;
class TESObjectREFR;
extern __declspec(thread) int etMemContextS;
void* Actor_GetCurrentActorMover(void*, void*);
void* ActorMover_SetGoalAndAngle_TESObjectREFR(void*, void*, float, float, void*);

void Actor_SetPathfindingGoalAndAngle_TESObjectREFR(Actor* apArg1, TESObjectREFR* apArg2, float apArg3, float apArg4, BSPathingAvoidNodeArray* apArg5)
{
    int value = etMemContextS;
    etMemContextS = 0x4a;
    ActorMover_SetGoalAndAngle_TESObjectREFR((Actor_GetCurrentActorMover(apArg1, apArg2)), apArg2, apArg3, apArg4, apArg5);
    etMemContextS = value;
}
}   // namespace ns_Actor_SetPathfindingGoalAndAngle_TESObjectREFR

// @f4 0x140dae680
namespace ns_Actor_SetPathfindingFlee {
class Actor;
void ActorMover_SetFlee(void*, void*);
void* Actor_GetCurrentActorMover(void*, void*);

void Actor_SetPathfindingFlee(Actor* apArg1, void* apArg2)
{
    void* result = Actor_GetCurrentActorMover(apArg1, apArg2);
    ActorMover_SetFlee(result, apArg2);
}
}   // namespace ns_Actor_SetPathfindingFlee

// @f4 0x140dae6b0
namespace ns_Actor_SetPathfindingLOSGoal {
class Actor;
void ActorMover_SetGoalFromLOSRequest(void*, void*);
void* Actor_GetCurrentActorMover(void*, void*);

void Actor_SetPathfindingLOSGoal(Actor* apArg1, void* apArg2)
{
    void* result = Actor_GetCurrentActorMover(apArg1, apArg2);
    ActorMover_SetGoalFromLOSRequest(result, apArg2);
}
}   // namespace ns_Actor_SetPathfindingLOSGoal

// @f4 0x140dae6e0
namespace ns_Actor_SetPathfindingHide {
class Actor;
void ActorMover_SetHide(void*, void*);
void* Actor_GetCurrentActorMover(void*, void*);

void Actor_SetPathfindingHide(Actor* apArg1, void* apArg2)
{
    void* result = Actor_GetCurrentActorMover(apArg1, apArg2);
    ActorMover_SetHide(result, apArg2);
}
}   // namespace ns_Actor_SetPathfindingHide

// @f4 0x140dae710
namespace ns_Actor_SetPathfindingSafeStraightLine {
class Actor;
void ActorMover_SetSafeStraightLine(void*, void*);
void* Actor_GetCurrentActorMover(void*, void*);

void Actor_SetPathfindingSafeStraightLine(Actor* apArg1, void* apArg2)
{
    void* result = Actor_GetCurrentActorMover(apArg1, apArg2);
    ActorMover_SetSafeStraightLine(result, apArg2);
}
}   // namespace ns_Actor_SetPathfindingSafeStraightLine

// @f4 0x140dae8e0
namespace ns_Actor_GetCurrentPathingRequest {
class Actor;
void ActorMover_GetCurrentRequest(void*, void*);
void* Actor_GetCurrentActorMover(void*, void*);

void Actor_GetCurrentPathingRequest(void* apArg1, void* apArg2)
{
    void* result = Actor_GetCurrentActorMover(apArg1, apArg2);
    ActorMover_GetCurrentRequest(result, apArg2);
}
}   // namespace ns_Actor_GetCurrentPathingRequest

// @f4 0x140dae910
namespace ns_Actor_GetCurrentPathingSolution {
class Actor;
void ActorMover_GetCurrentSolution(void*, void*);
void* Actor_GetCurrentActorMover(void*, void*);

void Actor_GetCurrentPathingSolution(void* apArg1, void* apArg2)
{
    void* result = Actor_GetCurrentActorMover(apArg1, apArg2);
    ActorMover_GetCurrentSolution(result, apArg2);
}
}   // namespace ns_Actor_GetCurrentPathingSolution

// @f4 0x140dae940
namespace ns_Actor_RequestRotate_NiPoint3 {
// addr: 0x140dae940


template <int A, int B>
class BSUntypedPointerHandle
{
public:
    unsigned int iBits;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
};


enum PROCESS_TYPE { PROCESS_HIGH = 0 };
class AIProcess
{
public:
    BSPointerHandle<TESObjectREFR> AIProcess_GetPathLookAtTarget() const;

    char pad00[0xdf];
    unsigned char cProcessLevel;
    PROCESS_TYPE GetProcessLevel() const { return static_cast<PROCESS_TYPE>(cProcessLevel); }
};

class ActorMover
{
public:
    bool ActorMover_RequestRotateActor_NiPoint3(NiPoint3 aTargetPoint, float afAngleTolerance);
};

class Actor
{
public:
    bool Actor_IsMobile() const;
    ActorMover* Actor_GetCurrentActorMover() const;
    bool Actor_RequestRotate_NiPoint3(NiPoint3 aTargetPoint, float afAngleTolerance);

    char pad00[0x130];
    unsigned int pad130 : 14;
    unsigned int moveMode : 3;
    unsigned int pad131 : 15;
    char pad134[0x300 - 0x134];
    AIProcess* pCurrentProcess;         // 0x300

    unsigned int GetMoveState() const { return moveMode; }
};

// src: reasoned from PC_PDB_2019 0x140dae940 names
bool Actor::Actor_RequestRotate_NiPoint3(NiPoint3 aTargetPoint, float afAngleTolerance)
{
    bool bResult = true;
    if (Actor_IsMobile())
    {
        unsigned int state = GetMoveState();
        if (state == 0 || state == 3)
        {
            AIProcess* process = pCurrentProcess;
            PROCESS_TYPE level = process ? process->GetProcessLevel() : PROCESS_HIGH;
            if (!process || level != PROCESS_HIGH || !process->AIProcess_GetPathLookAtTarget().iBits)
                bResult = Actor_GetCurrentActorMover()->ActorMover_RequestRotateActor_NiPoint3(aTargetPoint, afAngleTolerance);
        }
    }
    return bResult;
}
}   // namespace ns_Actor_RequestRotate_NiPoint3

// @f4 0x140daea10
namespace ns_Actor_RequestRotate {
// src: PC_PDB_2019 0x140daea10
// Actor::RequestRotate(float afTargetAngle, float afAngleTolerance)


template <uint32_t Size, uint64_t Index>
class BSUntypedPointerHandle
{
public:
	BSUntypedPointerHandle() : m_handle(0) {}

	uint32_t m_handle;
};

template <class T, class HandleType>
class BSPointerHandle
{
public:
	BSPointerHandle() : m_handle() {}

	operator bool() const { return 0 != m_handle.m_handle; }

	HandleType m_handle;
};

class AIProcess
{
public:
	uint8_t unk000[0xDF];
	uint8_t processLevel;

	BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> GetPathLookAtTarget() const;
};


class Actor
{
public:
	bool IsMobile() const;
	bool RequestRotate(float afTargetAngle, float afAngleTolerance);
	ActorMover* GetCurrentActorMover() const;
	int32_t GetProcessLevel() const { return process ? process->processLevel : -1; }
	uint8_t unk000[0x130];
	uint32_t actorState;
	uint8_t unk134[0x300 - 0x134];
	AIProcess* process;
};

bool Actor::RequestRotate(float afTargetAngle, float afAngleTolerance)
{
	bool result = true;
	if (IsMobile())
	{
		uint32_t sitSleepState = (actorState >> 14) & 7;
		if (sitSleepState == 0 || sitSleepState == 3)
		{
			if (GetProcessLevel() != 0 || !process->GetPathLookAtTarget())
			{
				result = GetCurrentActorMover()->RequestRotateActor(afTargetAngle, afAngleTolerance);
			}
		}
	}

	return result;
}
}   // namespace ns_Actor_RequestRotate

// @f4 0x140daeab0
namespace ns_Actor_RequestRotate_NiPoint3_BSTSmartPointer {

struct ObjectRefHandle
{
    uint32_t handle;
    ObjectRefHandle() : handle(0) {}
};

struct AIProcess
{
    ObjectRefHandle AIProcess_GetPathLookAtTarget();

    uint8_t unk000[0xdf];
    uint8_t processLevel;
};

struct MovementController
{
    bool ActorMover_RequestRotateActor_BSTSmartPointer(NiPoint3 position, void* target, float speed);
};

struct ActorState
{
    const void* const* vtable;
    uint32_t moveMode : 14;
    uint32_t flyState : 3;
    uint32_t lifeState : 4;
    uint32_t knockState : 4;
    uint32_t unk08 : 7;
    uint32_t flags0C;
};

struct Actor
{
    bool Actor_IsMobile();
    MovementController* Actor_GetCurrentActorMover();
    bool RequestRotate(const NiPoint3& position, void* target, float speed);

    // Without a process the actor counts as low process (3).
    uint32_t GetProcessLevel() const { return currentProcess ? currentProcess->processLevel : 3; }

    uint8_t unk000[0x128];
    ActorState actorState;
    uint8_t unk138[0x300 - 0x138];
    AIProcess* currentProcess;
};

bool Actor::RequestRotate(const NiPoint3& position, void* target, float speed)
{
    bool result = true;
    if (Actor_IsMobile()) {
        // Only when not flying or hovering.
        uint32_t state = actorState.flyState;
        if (state == 0 || state == 3) {
            if (GetProcessLevel() != 0 || currentProcess->AIProcess_GetPathLookAtTarget().handle == 0)
                result = Actor_GetCurrentActorMover()->ActorMover_RequestRotateActor_BSTSmartPointer(position, target, speed);
        }
    }
    return result;
}
}   // namespace ns_Actor_RequestRotate_NiPoint3_BSTSmartPointer

// @f4 0x140daeb70
namespace ns_Actor_RequestRotate_BSTSmartPointer_BSPathingRequest {
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    uint32_t value;
};


typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

enum PROCESS_TYPE { kInvalidProcess = -1, kHighProcess = 0 };

class AIProcess {
public:
    ObjectRefHandle GetPathLookAtTarget() const;
    PROCESS_TYPE GetProcessType() const { return static_cast<PROCESS_TYPE>(processType); }

private:
    char beforeProcessType[0xdf];
    uint8_t processType;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer;

class ActorMover {
public:
    bool RequestRotateActor(float angle, BSTSmartPointer<BSPathingRequest>& request, float speed);
};

class Actor {
public:
    bool RequestRotate(float angle, BSTSmartPointer<BSPathingRequest>& request, float speed);
    bool IsMobile() const;
    ActorMover* GetCurrentActorMover() const;
    PROCESS_TYPE GetCurrentProcessType() const
    {
        return pCurrentProcess ? pCurrentProcess->GetProcessType() : kInvalidProcess;
    }

    bool CanRotate()
    {
        if (IsMobile()) {
            const unsigned flyState = (stateFlags >> 14) & 7;
            if (flyState == kNotFlying || flyState == kHovering) {
                const AIProcess* process = pCurrentProcess;
                if (GetCurrentProcessType() != kHighProcess || !process->GetPathLookAtTarget().value)
                    return true;
            }
        }
        return false;
    }

private:
    enum { kNotFlying = 0, kHovering = 3 };

    char beforeStateFlags[0x130];
    uint32_t stateFlags;
    char beforeCurrentProcess[0x300 - 0x134];
    AIProcess* pCurrentProcess;
};

// src: PC_PDB_2019 0x140daeb70
bool Actor::RequestRotate(float angle, BSTSmartPointer<BSPathingRequest>& request, float speed)
{
    bool rotated = true;
    if (CanRotate())
        rotated = GetCurrentActorMover()->RequestRotateActor(angle, request, speed);
    return rotated;
}
}   // namespace ns_Actor_RequestRotate_BSTSmartPointer_BSPathingRequest

// @f4 0x140daec10
namespace ns_Actor_RotateActor {
extern __declspec(thread) int etMemContextS;

extern "C" void* TESObjectREFR_pPlayerRefr;
extern "C" bool Actor_IsMobile(void* self);
extern "C" bool Actor_IsOnMovingObject(void* self, bool flag);
extern "C" void* Actor_GetCurrentActorMover(void* self);
extern "C" bool ActorMover_RequestRotateActor(void* mover, float angle, float tolerance);

struct StateGuard
{
    int saved;
    StateGuard() : saved(etMemContextS) { etMemContextS = 0x4a; }
    ~StateGuard() { etMemContextS = saved; }
};

struct Actor
{
    char gap[0x130];
    unsigned int flags;
    bool RotateActor(float afTargetAngle, float afAngleTolerance);
};

// src: PC_PDB_2019 0x140daec10
bool Actor::RotateActor(float afTargetAngle, float afAngleTolerance)
{
    StateGuard guard;
    if (!Actor_IsMobile(this))
        return true;
    if (this != TESObjectREFR_pPlayerRefr && Actor_IsOnMovingObject(this, true))
        return true;
    unsigned int mode = (flags >> 0xe) & 7;
    if (mode != 0 && mode != 3)
        return true;
    void* mover = Actor_GetCurrentActorMover(this);
    return ActorMover_RequestRotateActor(mover, afTargetAngle, afAngleTolerance);
}
}   // namespace ns_Actor_RotateActor

// @f4 0x140daecd0
namespace ns_Actor_CalcRestrictions {
extern float fHitEffectThresholdMod_uValue_str;
extern float fHitEffectThresholdSevere_uValue_str;
extern float CELL_WIDTH_FLOAT;
extern float real_3ea8f5c3;

class bhkCharacterController
{
public:
    char pad00[0x37c];
    float fValue;           // 0x37c
};

class AIProcess
{
public:
    bhkCharacterController* GetCharController();

    char pad00[0xdf];
    unsigned char bFlag;    // 0xdf
    unsigned int GetFlag() const { return bFlag; }
};

class Actor
{
public:
    virtual void v0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v5();
    virtual void v6();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void v50();
    virtual void v51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void v76();
    virtual void v77();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void v112();
    virtual void v113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void v139();
    virtual void v140();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void v161();
    virtual void v162();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void v179();
    virtual void v180();
    virtual void v181();
    virtual void v182();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual bool IsDead(bool flag);

    unsigned int CalcRestrictions(float afTime);

    char pad08[0x300 - 8];
    AIProcess* pCurrentProcess;     // 0x300
};

// src: PC_PDB_2019 0x140daecd0
unsigned int Actor::CalcRestrictions(float afTime)
{
    unsigned int result = 0;
    AIProcess* process = pCurrentProcess;
    unsigned int f = process ? process->GetFlag() : 0;
    if (process && !f && afTime >= fHitEffectThresholdMod_uValue_str)
    {
        bhkCharacterController* cc = process->GetCharController();
        unsigned int flag;
        if (cc && !(real_3ea8f5c3 * CELL_WIDTH_FLOAT >= cc->fValue))
            flag = 1;
        else
            flag = 0;
        if (afTime >= fHitEffectThresholdSevere_uValue_str)
            result = 8;
        if (IsDead(false) && flag)
            result |= 4;
        if (result && flag)
            result |= 3;
    }
    return result;
}
}   // namespace ns_Actor_CalcRestrictions

// @f4 0x140daeda0
namespace ns_Actor_StopMoving {
extern "C" unsigned long _tls_index;
extern "C" __declspec(thread) long etMemContextS_global;

extern char FixedStrings_strWantSprint;

class Actor;
class ActorMover;

class RefCountedBase
{
public:
    void** vtable;
    volatile long refCount;
};

template <class T>
class NiPointer
{
public:
    T* ptr;
};

class ActorMover
{
public:
    void StopMoving(float aDeceleration);
    void ClearPath();
};

class TESObjectCELL;
class Actor
{
public:
    char pad00[0xb8];
    TESObjectCELL* pParentCell;
    char padC0[0x130 - 0xc0];
    unsigned int uiFlags;

    void StopMoving(float afDecelerationMult);
    bool GetMount(NiPointer<Actor>& aMount) const;
    ActorMover* GetCurrentActorMover() const;
};

extern "C" void IAnimationGraphManagerHolder_SetGraphVariable_bool(void* aHolder, const void* aName, bool aValue);

// src: PC_PDB_2019 0x140daeda0
void Actor::StopMoving(float afDecelerationMult)
{
    struct { long old; } tlsState;
    tlsState.old = etMemContextS_global;
    etMemContextS_global = 0x4a;

    if (pParentCell)
    {
        if ((uiFlags >> 14 & 7) == 0 || (uiFlags >> 14 & 7) == 5)
        {
            NiPointer<Actor> spMount;
            spMount.ptr = 0;
            bool bMounted = GetMount(spMount);
            Actor* pMount = spMount.ptr;

            bool bSkip;
            if (bMounted)
            {
                unsigned int mountFlags = pMount->uiFlags;
                if ((mountFlags >> 14 & 7) != 0 && (mountFlags >> 14 & 7) != 5)
                    bSkip = true;
                else
                    bSkip = false;
            }
            else
                bSkip = false;

            if (pMount)
            {
                RefCountedBase* base = reinterpret_cast<RefCountedBase*>(reinterpret_cast<char*>(pMount) + 0x20);
                long remaining = _InterlockedExchangeAdd(&base->refCount, -1) - 1;
                if ((remaining & 0x3ff) == 0)
                {
                    void** vt = base->vtable;
                    reinterpret_cast<void (__fastcall *)(RefCountedBase*)>(vt[1])(base);
                }
            }
            if (!bSkip)
                GetCurrentActorMover()->StopMoving(afDecelerationMult);
        }
    }
    else
    {
        GetCurrentActorMover()->ClearPath();
    }

    IAnimationGraphManagerHolder_SetGraphVariable_bool(reinterpret_cast<char*>(this) + 0x48, &FixedStrings_strWantSprint, false);
    etMemContextS_global = tlsState.old;
}
}   // namespace ns_Actor_StopMoving

// @f4 0x140daeec0
namespace ns_Actor_ClearPath {
class Actor;
// The thread-local state (TLS offset 0x9c0).  src: reasoned name
extern "C" __declspec(thread) int32_t etMemContextS;

// Runs the guarded operation.  src: reasoned name
extern "C" void* Actor_GetCurrentActorMover(void* a1);

// Consumes the result.  src: reasoned name
extern "C" void ActorMover_ClearPath(void* a1);

// Runs the operation with the thread-local state set to 0x4a.
// src: reasoned name
void Actor_ClearPath(Actor* self)
{
    int32_t old = etMemContextS;
    etMemContextS = 0x4a;
    ActorMover_ClearPath(Actor_GetCurrentActorMover(self));
    etMemContextS = old;
}
}   // namespace ns_Actor_ClearPath

// @f4 0x140daef10
namespace ns_Actor_ForceRepath {
extern char IMovementSetGoal_TypeString;

struct Result
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void Notify();     // slot 5 (0x28)
};

struct MovementControllerNPC
{
    virtual void v0(); virtual void RegisterInterface(); virtual void v2();
    virtual Result* Find(void* key);    // slot 3 (0x18)
};

struct Target
{
    bool ActorMover_IsPathValid() throw();
    bool ActorMover_IsStopping() throw();
};

class Actor
{
public:
    void Actor_ForceRepath();
    Target* Actor_GetCurrentActorMover() throw();

    char pad[0x318];
    MovementControllerNPC* provider;   // 0x318
};

void Actor::Actor_ForceRepath()
{
    Target* t = Actor_GetCurrentActorMover();
    if (t->ActorMover_IsPathValid() && !t->ActorMover_IsStopping())
    {
        Result* r = provider->Find(&IMovementSetGoal_TypeString);
        if (r)
            r->Notify();
    }
}
}   // namespace ns_Actor_ForceRepath

// @f4 0x140daef70
namespace ns_Actor_BuildRequest_BSPathingLocation {
extern "C" unsigned int tls_index; // _tls_index
// Thread-local marker at .tls + 0x9c0
extern "C" __declspec(thread) int etMemContextS;

struct Actor; // src: PDB 1.10.155
struct BSPathingRequest; // src: PDB 1.10.155
struct BSPathingLocation; // src: PDB 1.10.155
struct BSPathingAvoidNodeArray; // src: PDB 1.10.155

struct BSTSmartPointerReq // src: PDB 1.10.155
{
  void *m_ptr;
};

struct NiRefObjectBase // src: PDB 1.10.155
{
  void *__vftable;
  volatile long m_uiRefCount;
};

struct BSHandleRefObjectBase : NiRefObjectBase // src: PDB 1.10.155
{
};

struct Actor // src: PDB 1.10.155
{
  void *__vftable;
  volatile long m_uiRefCount;
  char pad[0x10];
  BSHandleRefObjectBase BSHandleRefObject; // offset 0x18
    void BuildRequest(BSTSmartPointerReq *aspRequest, BSPathingLocation& aGoalLocation, float afTargetRadius, BSPathingAvoidNodeArray *apAvoidNodes, bool abWalkingExitsOnly);
};

struct NiPointerActorType // src: PDB 1.10.155
{
  Actor *m_pObject;
};

extern "C" void Actor_GetControllingActor_NiPointer(Actor *thisActor, NiPointerActorType *spActor); // Actor::GetControllingActor
extern "C" void ActorMover_BuildRequest_BSPathingLocation(Actor *pActor, void *aspRequest, void *aGoalLocation, float afTargetRadius, void *apAvoidNodes, bool abWalkingExitsOnly); // ActorMover::BuildRequest

// Saves the thread-local marker on construction.
struct TlsMarker
{
  int saved;
  TlsMarker() : saved(etMemContextS) { etMemContextS = 0x4a; }
};

// Actor::BuildRequest  // src: PDB 1.10.155
void Actor::BuildRequest(

BSTSmartPointerReq *aspRequest,
    BSPathingLocation& aGoalLocation,
    float afTargetRadius,
    BSPathingAvoidNodeArray *apAvoidNodes,
    bool abWalkingExitsOnly)
{
  TlsMarker marker;
  NiPointerActorType spActor;
  spActor.m_pObject = nullptr;
  Actor_GetControllingActor_NiPointer(this, &spActor);

  ActorMover_BuildRequest_BSPathingLocation(
      spActor.m_pObject,
      aspRequest,
      &aGoalLocation,
      afTargetRadius,
      apAvoidNodes,
      abWalkingExitsOnly);

  Actor *pControllingActor = spActor.m_pObject;
  if (pControllingActor != nullptr)
  {
    BSHandleRefObjectBase *pHandleRef = &pControllingActor->BSHandleRefObject;
    long newRefCount = _InterlockedDecrement(&pHandleRef->m_uiRefCount);
    if ((newRefCount & 0x3FF) == 0)
    {
      ((void (__fastcall *)(BSHandleRefObjectBase *))((void **)pHandleRef->__vftable)[1])(pHandleRef);
    }
  }
  etMemContextS = marker.saved;
}
}   // namespace ns_Actor_BuildRequest_BSPathingLocation

// @f4 0x140daf050
namespace ns_Actor_BuildRequest_TESObjectCELL {
extern __declspec(thread) int etMemContextS;

struct MemContextScope
{
    int saved;
    MemContextScope(int ctx) throw() : saved(etMemContextS) { etMemContextS = ctx; }
    ~MemContextScope() throw() { etMemContextS = saved; }
};

struct LocalNiPoint3;
struct TESObjectCELL;
struct TESWorldSpace;
struct BSPathingAvoidNodeArray;

// ~BSPathingLocation
void BSPathingLocation_dtor(void* apThis) throw();

struct LocalBSPathingLocation
{
    char data[0x38];
    ~LocalBSPathingLocation() throw() { BSPathingLocation_dtor(this); }
};

struct Pathing
{
    // MakePathingLocation
    LocalBSPathingLocation Pathing_MakePathingLocation_TESWorldSpace(const LocalNiPoint3& aLocation, TESObjectCELL* apCell, TESWorldSpace* apWorldSpace) throw();
};

extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;

struct BSHandleRefObject
{
    virtual void V00() throw();
    virtual void DeleteThis() throw();
    long m_uiRefCount;
};

struct BSTSmartPointer
{
    BSPathingRequest* pPtr;
};

struct Actor;

struct NiPointer
{
    Actor* m_pObject;
    NiPointer() throw() : m_pObject(0) {}
    ~NiPointer() throw();
    Actor* operator->() const throw() { return m_pObject; }
};

struct Actor
{
    char pad00[0x20];
    BSHandleRefObject handleRefObject;

    // GetControllingActor
    bool Actor_GetControllingActor_NiPointer(NiPointer& aspActor) throw();
    // BuildRequest
    void Actor_BuildRequest_BSPathingLocation(const BSTSmartPointer& aspRequest, LocalBSPathingLocation& aGoalLocation, float afTargetRadius, BSPathingAvoidNodeArray* apAvoidNodes, bool bWalkingExitsOnly) throw();
    void Actor_BuildRequest_TESObjectCELL(const BSTSmartPointer& aspRequest, const LocalNiPoint3& aGoalLocation, TESObjectCELL* apCell, TESWorldSpace* apWorldSpace, float afTargetRadius, BSPathingAvoidNodeArray* apAvoidNodes, bool bWalkingExitsOnly);
};

inline NiPointer::~NiPointer() throw()
{
    if (m_pObject) {
        BSHandleRefObject* o = &m_pObject->handleRefObject;
        if ((_InterlockedDecrement(&o->m_uiRefCount) & 0x3ff) == 0)
            o->DeleteThis();
    }
}

// addr: 0x140daf050
// src: public symbol PC_PDB_2019 0x140daf050
// Actor::BuildRequest
void Actor::Actor_BuildRequest_TESObjectCELL(const BSTSmartPointer& aspRequest, const LocalNiPoint3& aGoalLocation, TESObjectCELL* apCell, TESWorldSpace* apWorldSpace, float afTargetRadius, BSPathingAvoidNodeArray* apAvoidNodes, bool bWalkingExitsOnly)
{
    MemContextScope scope(0x4a);
    LocalBSPathingLocation goalLocation = BSTSingletonSDMBase_pinstanceS_Pathing->Pathing_MakePathingLocation_TESWorldSpace(aGoalLocation, apCell, apWorldSpace);
    NiPointer spactor;
    Actor_GetControllingActor_NiPointer(spactor);
    spactor->Actor_BuildRequest_BSPathingLocation(aspRequest, goalLocation, afTargetRadius, apAvoidNodes, bWalkingExitsOnly);
}
}   // namespace ns_Actor_BuildRequest_TESObjectCELL

// @f4 0x140daf290
namespace ns_Actor_CalculatePredictedPathLocation {
// rewrite: frame (insights hand-0x142105bb0)

// src: PC_PDB_2019 0x140daf290 (declaration types; members are read and written at byte offsets)

extern uint8_t IMovementQueryPathFollowing_TypeString[];
bool ActorMover_IsPathing(uint8_t*);
bool BSPathingLocation_IsValidLocation(uint8_t*, float);
float Actor_GetRadius(uint8_t*);
uint8_t* Actor_GetCurrentActorMover(uint8_t*);
uint8_t* BSPathingLocation_ctor_NiPoint3(uint8_t*, uint8_t*, uint8_t*);
uint8_t* BSPathingLocation_operator_assign(uint8_t*, uint8_t*);
void BSPathingLocation_dtor(uint8_t*);

bool Actor_CalculatePredictedPathLocation(uint8_t* self, float afLookAheadTime, uint8_t* arOutPredictedLocation)
{
    uint64_t l58[2];
    uint64_t l48[6];
    uint8_t* currentActorMover;
    bool pathing;
    uint64_t t2;
    uint64_t t3;
    uint64_t r4;
    uint8_t* t5;
    uint64_t t6;
    uint64_t r7;
    uint64_t t8;
    uint64_t r9;
    uint8_t* t10;
    uint8_t* niPoint;
    float radius;
    bool validLocation;
    currentActorMover = Actor_GetCurrentActorMover(self);
    pathing = ActorMover_IsPathing(currentActorMover);
    if (((uint8_t)pathing != (uint8_t)0x0)) {
        t2 = *(uint64_t *)&((fields::Actor *)self)->spMovementController_pPtr;
        if ((t2 != (uint64_t)0)) {
            t3 = *(uint64_t*)((uint8_t*)(uint8_t*)t2);
            r4 = ((uint64_t (*)(uint64_t, uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t3 + 0x18))(t2, IMovementQueryPathFollowing_TypeString);
            t5 = *(uint8_t**)((uint8_t*)(uint8_t*)t3 + 0x18);
            if ((r4 != (uint64_t)0)) {
                t6 = *(uint64_t*)((uint8_t*)(uint8_t*)r4);
                r7 = ((uint64_t (*)(uint64_t, float, uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t6 + 0x58))(r4, afLookAheadTime, ((uint8_t*)l58));
                if (((uint8_t)r7 != (uint8_t)0x0)) {
                    t8 = *(uint64_t*)((uint8_t*)(uint8_t*)r4);
                    r9 = ((uint64_t (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)t8 + 0xb8))(r4);
                    t10 = *(uint8_t**)((uint8_t*)(uint8_t*)t8 + 0xb8);
                    if ((r9 != (uint64_t)0)) {
                        niPoint = BSPathingLocation_ctor_NiPoint3(((uint8_t*)l48), ((uint8_t*)l58), (uint8_t*)r9);
                        BSPathingLocation_operator_assign(arOutPredictedLocation, niPoint);
                        BSPathingLocation_dtor(((uint8_t*)l48));
                        radius = Actor_GetRadius(self);
                        validLocation = BSPathingLocation_IsValidLocation(arOutPredictedLocation, radius);
                        return validLocation;
                    } else {
                        return false;
                    }
                } else {
                    return false;
                }
            } else {
                return false;
            }
        } else {
            return false;
        }
    } else {
        return false;
    }
}
}   // namespace ns_Actor_CalculatePredictedPathLocation

// @f4 0x140daf470
namespace ns_Actor_MakeMovementParametersWalk {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
extern __declspec(thread) unsigned int etMemContextS;
extern const float real_3f800000;
extern float DefaultRotationSpeedMultS_Actor;
extern float DefaultRotationSpeedMultS_y_Actor;
extern float DefaultRotationSpeedMultS_z_Actor;

class MemoryManager {
protected:
    static void UpdateInitState(char* storage, unsigned int* state) throw();

public:
    static MemoryManager& GetSingleton() throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }

    void* Allocate(size_t size, unsigned int alignment, bool aligned) throw();
};

class AutoMemContext {
public:
    explicit AutoMemContext(unsigned int context) throw() : previous(etMemContextS)
    {
        etMemContextS = context;
    }

    ~AutoMemContext() throw() { etMemContextS = previous; }

private:
    unsigned int previous;
};

class IMovementParameters {
public:
    IMovementParameters() throw() : refCount(0) {}
    virtual ~IMovementParameters() throw();

    void AddRef() throw() { _InterlockedIncrement(&refCount); }
    void Release() throw()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }

private:
    long refCount;
};

class MovementParameters : public IMovementParameters {
public:
    MovementParameters(float forward, float strafe, float turn) throw()
    {
        walkSpeed = DefaultRotationSpeedMultS_Actor;
        runSpeed = DefaultRotationSpeedMultS_y_Actor;
        _mm_store_ss(&turnSpeed, _mm_load_ss(&DefaultRotationSpeedMultS_z_Actor));
        forwardScale = forward;
        strafeScale = strafe;
        verticalScale = 1.0f;
        turnScale = turn;
    }
    virtual ~MovementParameters() throw();

private:
    float walkSpeed;
    float runSpeed;
    float turnSpeed;
    float verticalScale;
    float forwardScale;
    float strafeScale;
    float turnScale;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCountPolicy>
class BSTSmartPointer {
public:
    void reset(T* value) throw()
    {
        T* old = pointer;
        if (value != old) {
            if (value) {
                value->AddRef();
            }
            pointer = value;
            if (old) {
                old->Release();
            }
        }
    }

private:
    T* pointer;
};

class TESRace {
    char prefix[0x1a4];

public:
    float forwardSpeed;
    float strafeSpeed;

private:
    char movementData[0x24];

public:
    float turnSpeed;
};

class Actor {
    char prefix[0x418];
    TESRace* race;

public:
    void MakeMovementParametersWalk(
        BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount>& parameters);
};

// src: PC_PDB_2019 0x140daf470
void Actor::MakeMovementParametersWalk(
    BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount>& parameters)
{
    AutoMemContext context(0x4a);
    MovementParameters* movement = static_cast<MovementParameters*>(
        MemoryManager::GetSingleton().Allocate(sizeof(MovementParameters), 0, false));
    if (movement) {
        const TESRace* actorRace = race;
        const float normalScale = real_3f800000;
        const __m128 zero = _mm_setzero_ps();
        float turn = normalScale;
        if (actorRace) {
            const __m128 speed = _mm_load_ss(&actorRace->turnSpeed);
            if (_mm_ucomineq_ss(speed, zero)) {
                turn /= _mm_cvtss_f32(speed);
            }
        }
        float strafe = normalScale;
        if (actorRace) {
            const __m128 speed = _mm_load_ss(&actorRace->strafeSpeed);
            if (_mm_ucomineq_ss(speed, zero)) {
                strafe /= _mm_cvtss_f32(speed);
            }
        }
        float forward = normalScale;
        if (actorRace) {
            const __m128 speed = _mm_load_ss(&actorRace->forwardSpeed);
            if (_mm_ucomineq_ss(speed, zero)) {
                forward /= _mm_cvtss_f32(speed);
            }
        }
        new (movement) MovementParameters(forward, strafe, turn);
    }
    parameters.reset(movement);
}
}   // namespace ns_Actor_MakeMovementParametersWalk

// @f4 0x140daf5f0
namespace ns_Actor_MakeMovementParametersRun {
extern unsigned int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern const float real_3f800000;

class MemoryManager {
public:
    void* Allocate(size_t size, unsigned int alignment, bool aligned) throw();

    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

protected:
    static void UpdateInitState(char* storage, unsigned int* state) throw();
};

class MemoryContext {
public:
    explicit MemoryContext(unsigned int context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    void Restore() const
    {
        etMemContextS = previousContext;
    }

private:
    unsigned int previousContext;
};

class IMovementParameters {
public:
    IMovementParameters() throw() : refCount(0) {}
    virtual ~IMovementParameters() throw();

    long refCount;
};

struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(IMovementParameters* pointer)
    {
        if (pointer)
            _InterlockedIncrement(&pointer->refCount);
    }

    static void Release(IMovementParameters* pointer)
    {
        if (pointer && _InterlockedDecrement(&pointer->refCount) == 0)
            delete pointer;
    }
};

template <class T, class RefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer& operator=(T* pointer)
    {
        T* previous = value;
        if (pointer != previous) {
            RefCount::Acquire(pointer);
            value = pointer;
            RefCount::Release(previous);
        }
        return *this;
    }

private:
    T* value;
};


extern const NiPoint3 DefaultRotationSpeedMultS_Actor;

class MovementParameters : public IMovementParameters {
public:
    MovementParameters(float forwardScale, float lateralScale, float turnScale) throw()
        : baseParameters(DefaultRotationSpeedMultS_Actor)
    {
        rateScale.x = forwardScale;
        rateScale.y = lateralScale;
        gain = 2.0f;
        rateScale.z = turnScale;
    }

    virtual ~MovementParameters() throw();

private:
    NiPoint3 baseParameters;
    float gain;
    NiPoint3 rateScale;
};

class TESRace {
public:
    char raceData[0x1a4];
    float runForwardRate;
    float runLateralRate;
    char movementData[0x24];
    float runTurnRate;
};

class Actor {
public:
    void MakeMovementParametersRun(BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount>& parameters);

private:
    char actorData[0x418];
    TESRace* race;
};

// src: PC_PDB_2019 0x140daf5f0
void Actor::MakeMovementParametersRun(BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount>& parameters)
{
    const MemoryContext memoryContext(74);
    MovementParameters* movement = static_cast<MovementParameters*>(
        MemoryManager::GetSingleton().Allocate(sizeof(MovementParameters), 0, false));
    if (movement) {
        const TESRace* movementRace = race;
        const __m128 one = _mm_load_ss(&real_3f800000);
        const __m128 zero = _mm_setzero_ps();
        __m128 turnScale = one;
        if (movementRace) {
            const __m128 rate = _mm_load_ss(&movementRace->runTurnRate);
            if (_mm_ucomineq_ss(rate, zero))
                turnScale = _mm_div_ss(turnScale, rate);
        }
        __m128 lateralScale = one;
        if (movementRace) {
            const __m128 rate = _mm_load_ss(&movementRace->runLateralRate);
            if (_mm_ucomineq_ss(rate, zero))
                lateralScale = _mm_div_ss(lateralScale, rate);
        }
        __m128 forwardScale = one;
        if (movementRace) {
            const __m128 rate = _mm_load_ss(&movementRace->runForwardRate);
            if (_mm_ucomineq_ss(rate, zero))
                forwardScale = _mm_div_ss(forwardScale, rate);
        }
        new (movement) MovementParameters(_mm_cvtss_f32(forwardScale), _mm_cvtss_f32(lateralScale),
                                         _mm_cvtss_f32(turnScale));
    }
    parameters = movement;
    memoryContext.Restore();
}
}   // namespace ns_Actor_MakeMovementParametersRun

// @f4 0x140daf770
namespace ns_Actor_GetCachedPathingLocation {
class AIProcess;
struct Actor
{
    uint64_t unk_field_1;
    uint64_t SourceFiles;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t pParentCell;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t data_pObjectReference;
    uint64_t unk_field_30;
    uint64_t pLoadedData;
    uint64_t pInventoryList;
    uint64_t spExtraList;
    uint64_t unk_field_34;
    uint64_t unk_field_35;
    uint64_t pPostUpdateDispelList;
    uint64_t unk_field_37;
    uint64_t unk_field_38;
    uint64_t unk_field_39;
    uint64_t unk_field_40;
    uint64_t unk_field_41;
    uint64_t unk_field_42;
    uint64_t unk_field_43;
    uint64_t unk_field_44;
    uint64_t unk_field_45;
    uint64_t unk_field_46;
    uint64_t unk_field_47;
    uint64_t unk_field_48;
    uint64_t unk_field_49;
    uint64_t unk_field_50;
    uint64_t unk_field_51;
    uint64_t unk_field_52;
    uint64_t unk_field_53;
    uint64_t unk_field_54;
    uint64_t unk_field_55;
    uint64_t unk_field_56;
    uint64_t unk_field_57;
    uint64_t unk_field_58;
    uint64_t unk_field_59;
    uint64_t unk_field_60;
    uint64_t unk_field_61;
    uint64_t unk_field_62;
    uint64_t unk_field_63;
    uint64_t unk_field_64;
    uint64_t unk_field_65;
    uint64_t unk_field_66;
    uint64_t unk_field_67;
    uint64_t unk_field_68;
    uint64_t unk_field_69;
    uint64_t unk_field_70;
    uint64_t unk_field_71;
    uint64_t unk_field_72;
    uint64_t unk_field_73;
    uint64_t unk_field_74;
    uint64_t unk_field_75;
    uint64_t unk_field_76;
    uint64_t unk_field_77;
    uint64_t unk_field_78;
    uint64_t unk_field_79;
    uint64_t mLock;
    uint64_t pSinksA_pBuffer;
    uint64_t unk_field_82;
    uint64_t unk_field_83;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk_field_85;
    uint64_t unk_field_86;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk_field_88;
    uint64_t unk_field_89;
    uint64_t unk_field_90;
    uint64_t unk_field_91;
    uint64_t unk_field_92;
    uint64_t unk_field_93;
    uint64_t unk_field_94;
    uint64_t pEditorLocForm;
    uint64_t pEditorLocation;
    AIProcess* pCurrentProcess;
};

extern "C" void AIProcess_GetCachedPathingLocation(void* rcx, Actor* rdx, void* r8);

extern "C" void Actor_GetCachedPathingLocation(Actor* rcx, void* rdx)
{
    void* target = rcx->pCurrentProcess;

    if (target != nullptr)
    {
        AIProcess_GetCachedPathingLocation(target, rcx, rdx);
    }
}
}   // namespace ns_Actor_GetCachedPathingLocation

// @f4 0x140daf7a0
namespace ns_Actor_IsPathValid {
struct Arg;
struct Result;
Result* Actor_GetCurrentActorMover(Arg* arg);
void ActorMover_IsPathValid(Result* result);

// Passes what the first helper finds for the argument to the second.
void Actor_IsPathValid(Arg* arg)
{
    ActorMover_IsPathValid(Actor_GetCurrentActorMover(arg));
}
}   // namespace ns_Actor_IsPathValid

// @f4 0x140daf7c0
namespace ns_Actor_IsPathingComplete {
struct Arg;
struct Result;
Result* Actor_GetCurrentActorMover(Arg* arg);
void ActorMover_IsPathingComplete(Result* result);

// Passes what the first helper finds for the argument to the second.
void Actor_IsPathingComplete(Arg* arg)
{
    ActorMover_IsPathingComplete(Actor_GetCurrentActorMover(arg));
}
}   // namespace ns_Actor_IsPathingComplete

// @f4 0x140daf7e0
namespace ns_Actor_IsWaitingOnPath {
struct Arg;
struct Result;
Result* Actor_GetCurrentActorMover(Arg* arg);
void ActorMover_IsWaitingOnPath(Result* result);

// Passes what the first helper finds for the argument to the second.
void Actor_IsWaitingOnPath(Arg* arg)
{
    ActorMover_IsWaitingOnPath(Actor_GetCurrentActorMover(arg));
}
}   // namespace ns_Actor_IsWaitingOnPath

// @f4 0x140daf800
namespace ns_Actor_IsPathing {
struct Arg;
struct Result;
Result* Actor_GetCurrentActorMover(Arg* arg);
void ActorMover_IsPathing(Result* result);

// Passes what the first helper finds for the argument to the second.
void Actor_IsPathing(Arg* arg)
{
    ActorMover_IsPathing(Actor_GetCurrentActorMover(arg));
}
}   // namespace ns_Actor_IsPathing

// @f4 0x140daf820
namespace ns_Actor_IsStopping {
struct Arg;
struct Result;
Result* Actor_GetCurrentActorMover(Arg* arg);
void ActorMover_IsStopping(Result* result);

// Passes what the first helper finds for the argument to the second.
void Actor_IsStopping(Arg* arg)
{
    ActorMover_IsStopping(Actor_GetCurrentActorMover(arg));
}
}   // namespace ns_Actor_IsStopping

// @f4 0x140daf840
namespace ns_Actor_IsWaitingForAvoidance {
// src: reasoned name

void Actor_GetCurrentActorMover();

bool Actor_IsWaitingForAvoidance()
{
    Actor_GetCurrentActorMover();
    return 0;
}
}   // namespace ns_Actor_IsWaitingForAvoidance

// @f4 0x140daf860
namespace ns_Actor_DidPathingFail {
struct Arg;
struct Result;
Result* Actor_GetCurrentActorMover(Arg* arg);
void ActorMover_DidPathingFail(Result* result);

// Passes what the first helper finds for the argument to the second.
void Actor_DidPathingFail(Arg* arg)
{
    ActorMover_DidPathingFail(Actor_GetCurrentActorMover(arg));
}
}   // namespace ns_Actor_DidPathingFail

// @f4 0x140daf880
namespace ns_Actor_HasActivePath {
void* Actor_GetCurrentActorMover();
uint8_t ActorMover_IsStopping(void*);
uint8_t ActorMover_IsPathValid(void*);

bool Actor_HasActivePath()
{
    void* result = Actor_GetCurrentActorMover();
    if (ActorMover_IsPathValid(result) != 0) {
        if (ActorMover_IsStopping(result) == 0) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_Actor_HasActivePath

// @f4 0x140dafad0
namespace ns_Actor_SetLookAtTarget_NiPoint3 {
class Actor;
// Builds a description of the supplied values and forwards it to the writer.  src: reasoned name
void* Actor_GetCurrentActorMover(void* owner, void* arg, float a, float b);

// Writes the prepared description for the given owner.  src: reasoned name
void* ActorMover_SetLookAtTarget_NiPoint3(void* owner, void* arg, float a, float b, float c);

// Prepares and then writes a description of the owner, threading the third value through unchanged.
void* Actor_SetLookAtTarget_NiPoint3(Actor* owner, void* arg, float a, float b, float c)
{
    return ActorMover_SetLookAtTarget_NiPoint3(Actor_GetCurrentActorMover(owner, arg, a, b), arg, a, b, c);
}
}   // namespace ns_Actor_SetLookAtTarget_NiPoint3

// @f4 0x140dafb20
namespace ns_Actor_SetLookAtTarget_NiPoint3_2 {
class Actor;
struct Target;
Target* Actor_GetCurrentActorMover(void* self);
void ActorMover_SetLookAtTarget_NiPoint3_2(Target* target, void* data, float a, float b, float e, float f);
void Actor_SetLookAtTarget_NiPoint3_2(Actor* self, float a, float b, void* data, float e, float f)
{
    ActorMover_SetLookAtTarget_NiPoint3_2(Actor_GetCurrentActorMover(self), data, a, b, e, f);
}
}   // namespace ns_Actor_SetLookAtTarget_NiPoint3_2

// @f4 0x140dafb70
namespace ns_Actor_SetLookAtTarget {
class Actor;
void* Actor_GetCurrentActorMover(void*);  // Actor::GetCurrentActorMover (src: PDB 1.10.155)
void ActorMover_SetLookAtTarget(void*, float, float, float, float);  // ActorMover::SetLookAtTarget (src: PDB 1.10.155)

void Actor_SetLookAtTarget(Actor* object, float amount, float scale, float factor, float weight)
{
    void* entry;

    entry = Actor_GetCurrentActorMover(object);
    ActorMover_SetLookAtTarget(entry, amount, scale, factor, weight);
}
}   // namespace ns_Actor_SetLookAtTarget

// @f4 0x140dafbc0
namespace ns_Actor_HasLookAtTarget {
struct Arg;
struct Result;
Result* Actor_GetCurrentActorMover(Arg* arg);
void ActorMover_HasLookAtTarget(Result* result);

// Passes what the first helper finds for the argument to the second.
void Actor_HasLookAtTarget(Arg* arg)
{
    ActorMover_HasLookAtTarget(Actor_GetCurrentActorMover(arg));
}
}   // namespace ns_Actor_HasLookAtTarget

// @f4 0x140dafbe0
namespace ns_Actor_CanLookAtTarget {
struct Actor;
extern Actor* TESObjectREFR_pPlayerRefr;

bool Actor_IsMobile(Actor* self);
bool Actor_IsOnMovingObject(Actor* self, bool flag);
void* Actor_GetCurrentActorMover(Actor* self);
bool ActorMover_IsPathing(void* p);
bool IMovementState_CanStrafe(void* p);

struct Actor
{
    char pad[0x128];
    char sub[0x1a8];
    uint32_t m_uFlags;
    bool IsBit4() const { return (m_uFlags >> 4) & 1; }
    bool CanLookAtTarget();
};

bool Actor::CanLookAtTarget()
{
    if (Actor_IsMobile(this))
    {
        if (this == TESObjectREFR_pPlayerRefr || !Actor_IsOnMovingObject(this, true))
        {
            if (!IsBit4())
            {
                if (!ActorMover_IsPathing(Actor_GetCurrentActorMover(this)) || IMovementState_CanStrafe(sub))
                    return true;
            }
        }
    }
    return false;
}
}   // namespace ns_Actor_CanLookAtTarget

// @f4 0x140dafc50
namespace ns_Actor_GetLookAtTarget {
extern uint8_t IMovementQueryState_TypeString;

struct Result
{
    uint32_t type;
    uint32_t field04;
    uint32_t field08;
    uint32_t field0c;
};

struct InterfaceB
{
    virtual void unk00();
    virtual Result* resolve();
};

struct MovementControllerNPC
{
    virtual void unk00();
    virtual void RegisterInterface();
    virtual void unk10();
    virtual InterfaceB* find(uint8_t* key);
};

struct Actor
{
    uint8_t pad00[0x318];
    MovementControllerNPC* spMovementController;
};

struct NiPoint3
{
    uint32_t x;
    uint32_t y;
    uint32_t z;
};

bool Actor_GetLookAtTarget(const Actor* self, NiPoint3& out)
{
    MovementControllerNPC* component = self->spMovementController;
    bool result = false;
    if (component != 0)
    {
        InterfaceB* source = component->find(&IMovementQueryState_TypeString);
        if (source != 0)
        {
            Result* value = source->resolve();
            uint32_t type = value->type;
            if ((uint32_t)(type - 2) <= 1)
            {
                out.x = value->field04;
                out.y = value->field08;
                out.z = value->field0c;
                result = true;
            }
        }
    }
    return result;
}
}   // namespace ns_Actor_GetLookAtTarget

// @f4 0x140dafcc0
namespace ns_Actor_GetLookAtVector {
extern uint8_t IMovementQueryState_TypeString[];

struct FaceTargetInfo {
    int32_t type;
    float x;
    float y;
    float z;
    float heading;
};

struct FaceTargetProvider {
    virtual void unk00();
    virtual FaceTargetInfo* GetFaceTargetInfo() const;
};

struct CombatController {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual FaceTargetProvider* GetFaceTargetProvider(void* arg) const;
};

struct PositionSource {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void GetFaceTargetInfo(NiPoint3& source, NiPoint3& orientation) const;
};

class Actor {
public:
    bool GetLookAtVector(NiPoint3& arVector) const;

    char pad00[0x128];
    PositionSource positionSource;
    char pad148[0x1f0];
    char pad318[8];
    CombatController* faceTargetLink;
};

extern NiPoint3& CombatUtilities_CalculateHeadingVector(float heading, NiPoint3& result);

// src: PC_PDB_2019 0x140dafcc0
bool Actor::GetLookAtVector(NiPoint3& arVector) const
{
    CombatController* link = *(CombatController**)((uint8_t*)this + 0x318);
    bool result = false;
    if (link) {
        FaceTargetProvider* provider = link->GetFaceTargetProvider(IMovementQueryState_TypeString);
        if (provider) {
            FaceTargetInfo* info = provider->GetFaceTargetInfo();
            int32_t type = info->type;
            if (type == 1) {
                CombatUtilities_CalculateHeadingVector(info->heading, arVector);
                result = true;
            } else {
                uint32_t index = (uint32_t)(type - 2);
                if (index <= 1) {
                    NiPoint3 faceTargetSource;
                    NiPoint3 faceTargetOrientation;
                    positionSource.GetFaceTargetInfo(faceTargetSource, faceTargetOrientation);

                    float dx = info->x - faceTargetSource.x;
                    float dy = info->y - faceTargetSource.y;
                    float dz = info->z - faceTargetSource.z;
                    arVector.z = dz;
                    arVector.x = dx;
                    arVector.y = dy;
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_Actor_GetLookAtVector

// @f4 0x140dafed0
namespace ns_Actor_ClearLookAtTarget {
struct Arg;
struct Result;
Result* Actor_GetCurrentActorMover(Arg* arg);
void ActorMover_ClearLookAtTarget(Result* result);

// Passes what the first helper finds for the argument to the second.
void Actor_ClearLookAtTarget(Arg* arg)
{
    ActorMover_ClearLookAtTarget(Actor_GetCurrentActorMover(arg));
}
}   // namespace ns_Actor_ClearLookAtTarget

// @f4 0x140dafef0
namespace ns_Actor_GetAnimationMovementState {
struct Inventory
{
    virtual void Destroy(uint32_t deleteFlags);
    long references;
};
struct InventorySource
{
    virtual void Destroy();
    virtual void Load();
    virtual void Save();
    virtual void Reset();
    virtual bool GetInventory(Inventory** inventory);
};
struct Actor
{
    uint8_t objectState[0x48];
    InventorySource inventorySource;
    bool GetAnimationMovementState(const void* item);
};
struct ItemQuery
{
    const void* item;
    bool found;
};

void BSAnimationGraphManager_VisitActiveGraph_GetMotionStateFunctor(Inventory* inventory, ItemQuery* query);

bool Actor::GetAnimationMovementState(const void* item)
{
    bool found = false;
    Inventory* inventory = 0;
    InventorySource* source = &inventorySource;
    if (source->GetInventory(&inventory))
    {
        ItemQuery query = { item, false };
        BSAnimationGraphManager_VisitActiveGraph_GetMotionStateFunctor(inventory, &query);
        found = query.found;
    }
    Inventory* shared = inventory;
    if (shared && !_InterlockedDecrement(&shared->references))
        shared->Destroy(1);
    return found;
}
}   // namespace ns_Actor_GetAnimationMovementState

// @f4 0x140db01c0
namespace ns_Actor_GetCurrentMovementType {
// Actor state block (vtable then two packed flag words).
class ActorState
{
public:
    bool ActorState_DoGetMoveModeBits(uint32_t flag);

    uint32_t GetLifeState() const { return (flags1 >> 14) & 7; }
    uint32_t GetSitSleepState() const { return (flags2 >> 11) & 7; }

    void* vtable;           // 0x00
    uint32_t flags1;        // 0x08
    uint32_t flags2;        // 0x0C
};

class Actor
{
public:
    uint32_t Actor_GetCurrentMovementType();

    char pad000[0x128];
    ActorState state;     // 0x128
};

// 2 when not alive (life state other than 0 or 5), 1 when state flag 0x400 is set, 3 when sit/sleep state is 1, else 0.
uint32_t Actor::Actor_GetCurrentMovementType()
{
    uint32_t result = 0;
    ActorState& actorState = state;
    uint32_t lifeState = actorState.GetLifeState();
    if (lifeState != 0 && lifeState != 5)
        return 2;
    if (actorState.ActorState_DoGetMoveModeBits(0x400))
        return 1;
    if (state.GetSitSleepState() == 1)
        result = 3;
    return result;
}
}   // namespace ns_Actor_GetCurrentMovementType

// @f4 0x140db0240
namespace ns_Actor_UseScreenSpaceMovement {
extern void* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern bool bUseScreenSpaceControlsSC_uValue_str;

bool PlayerCamera_IsInFurnitureMode(void* camera);

class ActorState {
public:
    void* vtable;
    unsigned int flags1;
    unsigned int bWantBlocking : 1;
    unsigned int eWeaponState : 3;

    bool IsNotDrawn() const { return eWeaponState < 2 || eWeaponState > 5; }
};

class Actor {
public:
    char base[0x128];
    ActorState state;
    char pad[0x43c - 0x138];
    unsigned int uiFlags;

    bool UseScreenSpaceMovement() const;
};

// src: PC_PDB_2019 0x140db0240
bool Actor::UseScreenSpaceMovement() const {
    if (PlayerCamera_IsInFurnitureMode(BSTSingletonSDMBase_pinstanceS_PlayerCamera)) {
        return false;
    }
    bool notDrawn = state.IsNotDrawn();
    bool bit = ((uiFlags >> 1) & 1) != 0;
    if (bit || notDrawn) {
        if (bUseScreenSpaceControlsSC_uValue_str) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_Actor_UseScreenSpaceMovement

// @f4 0x140db02a0
namespace ns_Actor_ShouldPivotToFaceCamera {
class Actor;

bool Actor_ShouldPivotToFaceCamera(const Actor*)
{
    return false;
}
}   // namespace ns_Actor_ShouldPivotToFaceCamera

// @f4 0x140db02b0
namespace ns_Actor_ComputeDistanceFromPathAndGoal_BSPathingLocation {
class Actor;
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void* Actor_GetCurrentActorMover(void* owner) throw();
void ActorMover_ComputeDistanceFromPathAndGoal(void* self, void* a, void* b) throw();

void Actor_ComputeDistanceFromPathAndGoal_BSPathingLocation(void* owner, void* a, void* b)
{
    ScopedMemoryContext scope(0x4a);
    ActorMover_ComputeDistanceFromPathAndGoal(Actor_GetCurrentActorMover(owner), a, b);
}
}   // namespace ns_Actor_ComputeDistanceFromPathAndGoal_BSPathingLocation

// @f4 0x140db0320
namespace ns_Actor_ComputeDistanceFromPathAndGoal_NiPoint3 {
class TESObjectCELL;
class TESWorldSpace;
// Actor::ComputeDistanceFromPathAndGoal  // src: PDB 1.10.155

extern unsigned int tls_index;            // _tls_index  // src: PDB 1.10.155
extern __declspec(thread) int etMemContextS;  // dynamic-initialization guard  // src: PDB 1.10.155
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_Pathing;

void Pathing_MakePathingLocation_TESWorldSpace(unsigned __int64 pathing, void* loc, const void* locCoord, void* cell, void* worldSpace) throw();
void* Actor_GetCurrentActorMover(void* actor) throw();
bool ActorMover_ComputeDistanceFromPathAndGoal(void* mover, void* loc, void* retInfo) throw();
void BSPathingLocation_dtor(void* loc) throw();

struct AllocationTagScope
{
    int saved;
    AllocationTagScope(int tag) throw() : saved(etMemContextS) { etMemContextS = tag; }
    ~AllocationTagScope() throw() { etMemContextS = saved; }
};

struct BSPathingLocation
{
    char pad[0x30];
    ~BSPathingLocation() throw()
    {
        BSPathingLocation_dtor(this);
    }
};

struct DistanceFromPointToPathInfo;

struct Actor
{
    bool ComputeDistanceFromPathAndGoal(
        const void* arLocation,
        TESObjectCELL* apCell,
        TESWorldSpace* apWorldSpace,
        DistanceFromPointToPathInfo& arRetDistanceInfo);
};

bool Actor::ComputeDistanceFromPathAndGoal(
    const void* arLocation,
    TESObjectCELL* apCell,
    TESWorldSpace* apWorldSpace,
    DistanceFromPointToPathInfo& arRetDistanceInfo)
{
    AllocationTagScope scopeOuter(74);

    BSPathingLocation loc;
    Pathing_MakePathingLocation_TESWorldSpace(BSTSingletonSDMBase_pinstanceS_Pathing, &loc, arLocation, apCell, apWorldSpace);

    bool result;
    {
        AllocationTagScope scopeInner(74);
        void* mover = Actor_GetCurrentActorMover(this);
        result = ActorMover_ComputeDistanceFromPathAndGoal(mover, &loc, &arRetDistanceInfo);
    }

    return result;
}
}   // namespace ns_Actor_ComputeDistanceFromPathAndGoal_NiPoint3

// @f4 0x140db03e0
namespace ns_Actor_GetCurrentPathfindingGoal_NiPoint3 {
class Actor;
void ActorMover_GetCurrentGoal_NiPoint3(void*, void*);
void* Actor_GetCurrentActorMover(void*, void*);

void Actor_GetCurrentPathfindingGoal_NiPoint3(Actor* apArg1, void* apArg2)
{
    void* result = Actor_GetCurrentActorMover(apArg1, apArg2);
    ActorMover_GetCurrentGoal_NiPoint3(result, apArg2);
}
}   // namespace ns_Actor_GetCurrentPathfindingGoal_NiPoint3

// @f4 0x140db0410
namespace ns_Actor_GetCurrentPathfindingGoal_BSPathingLocation {
class Actor;
void ActorMover_GetCurrentGoal_BSPathingLocation(void*, void*);
void* Actor_GetCurrentActorMover(void*, void*);

void Actor_GetCurrentPathfindingGoal_BSPathingLocation(Actor* apArg1, void* apArg2)
{
    void* result = Actor_GetCurrentActorMover(apArg1, apArg2);
    ActorMover_GetCurrentGoal_BSPathingLocation(result, apArg2);
}
}   // namespace ns_Actor_GetCurrentPathfindingGoal_BSPathingLocation

// @f4 0x140db0440
namespace ns_Actor_GetNextNodeLocation {
// src: PC_PDB_2019 0x140db0440

extern float NiPoint3_INFINITY_POINT3;
extern float NiPoint3_INFINITY_POINT3_y;
extern float NiPoint3_INFINITY_POINT3_z;

void* Actor_GetCurrentActorMover(void* self);

class Actor
{
public:
    NiPoint3 GetNextNodeLocation();
};

NiPoint3 Actor::GetNextNodeLocation()
{
    Actor_GetCurrentActorMover(this);
    NiPoint3 p;
    p.x = NiPoint3_INFINITY_POINT3;
    p.y = NiPoint3_INFINITY_POINT3_y;
    p.z = NiPoint3_INFINITY_POINT3_z;
    return p;
}
}   // namespace ns_Actor_GetNextNodeLocation

// @f4 0x140db0490
namespace ns_Actor_GetCurrentNodeIndex {
void Actor_GetCurrentActorMover();

int Actor_GetCurrentNodeIndex()
{
    Actor_GetCurrentActorMover();
    return 0;
}
}   // namespace ns_Actor_GetCurrentNodeIndex

// @f4 0x140db04b0
namespace ns_Actor_GetNodeLocation {
void Actor_GetCurrentActorMover();

uint8_t Actor_GetNodeLocation()
{
    Actor_GetCurrentActorMover();
    return 0;
}
}   // namespace ns_Actor_GetNodeLocation

// @f4 0x140db04d0
namespace ns_Actor_GetFailedPathDestination {
void Actor_GetCurrentActorMover();

int Actor_GetFailedPathDestination()
{
    Actor_GetCurrentActorMover();
    return 0;
}
}   // namespace ns_Actor_GetFailedPathDestination

// @f4 0x140db05a0
namespace ns_Actor_ComputePathLookAtPoint {
extern "C" const BSFixedString IMovementQueryPathFollowing_TypeString;
extern "C" float fLookAtPointZOffsetS_uValue_str;

enum ACTOR_LOS_LOCATION { kEyes = 1 };


class IMovementQueryPathFollowing : public IMovementInterface {
public:
    virtual bool IsFinished() const = 0;
    virtual void QLastPathInterrupted() const = 0;
    virtual void QCurrentPathParameter() const = 0;
    virtual void IsPathing() const = 0;
    virtual bool IsMoving() const = 0;
    virtual void GetCurrentRequest() const = 0;
    virtual void GetCurrentPath() const = 0;
    virtual bool GetCurrentGoalAndRadius(NiPoint3&, float&) const = 0;
    virtual bool GetDistanceToCurrentGoal(float&) const = 0;
    virtual void HasCurrentGoalAngle() const = 0;
    virtual void CalculateAnticipatedLocation() const = 0;
    virtual void CalculateAnticipatedLocationAndDirection() const = 0;
    virtual void CalculateMaximumSpeedToFollowPath() const = 0;
    virtual void Slot14() const = 0;
    virtual bool GetPointAtPathDistance(float, NiPoint3A&) const = 0;
};

class IMovementControllerRegisterInterface {
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual void RegisterInterface(const BSFixedString&, IMovementInterface*);
    virtual IMovementInterface* GetMutableInterface(const BSFixedString&);
    virtual const IMovementInterface* GetInterface(const BSFixedString&) const;
};

class ActorState {
public:
    virtual ~ActorState();
    virtual void DoGetNumericID() const;
    virtual void DoGetPathingLocation() const;
    virtual void DoGetLocation() const;
    virtual void DoGetEulerAngles() const;
    virtual float GetMovementSpeed() const;
};

class Actor {
public:
    const NiPoint3& GetLocationOnActor() const;
    bool ComputePathLookAtPoint(float, float, float, NiPoint3A&) const;

private:
    typedef NiPoint3* (*LOSMethod)(const Actor*, NiPoint3*, ACTOR_LOS_LOCATION);
    struct VTable {
        void* precedingLOS[0x898 / sizeof(void*)];
        LOSMethod calculateLOSLocation;
    };
    const VTable* vtable;
    char precedingActorState[0x128 - sizeof(void*)];
    ActorState actorState;
    char precedingMovementController[0x318 - 0x128 - sizeof(ActorState)];
    const IMovementControllerRegisterInterface* movementController;
};

// src: PC_PDB_2019 0x140db05a0
bool Actor::ComputePathLookAtPoint(float minDistance, float maxDistance, float lookAheadTime, NiPoint3A& point) const
{
    const IMovementQueryPathFollowing* path = movementController ?
        static_cast<const IMovementQueryPathFollowing*>(movementController->GetInterface(IMovementQueryPathFollowing_TypeString)) : nullptr;
    bool found = path != nullptr;
    if (found) {
        float distance = actorState.GetMovementSpeed() * lookAheadTime;
        if (distance > maxDistance)
            distance = maxDistance;
        else if (!(distance >= minDistance))
            distance = minDistance;

        struct {
            float goalRadius;
            NiPoint3 eyeLocation;
        } lookAt;

        found = path->GetPointAtPathDistance(distance, point);
        if (!found) {
            float goalDistance = 0.0f;
            if (path->GetDistanceToCurrentGoal(goalDistance) && goalDistance >= minDistance) {
                lookAt.goalRadius = 0.0f;
                found = path->GetCurrentGoalAndRadius(point, lookAt.goalRadius);
            }
        }
        if (found) {
            const float heightOffset = fLookAtPointZOffsetS_uValue_str;
            const NiPoint3* eyeLocation = vtable->calculateLOSLocation(this, &lookAt.eyeLocation, kEyes);
            point.z += eyeLocation->z - GetLocationOnActor().z - heightOffset;
        }
    }
    return found;
}
}   // namespace ns_Actor_ComputePathLookAtPoint

// @f4 0x140db0710
namespace ns_Actor_GetWantKnockedDownMovementDelta {
// The state word whose bit 8 selects the extra sub-object step.  src: reasoned name
struct Flags43c {
    uint32_t low : 8;       // bits 0..7
    uint32_t blocked : 1;   // bit 8
    uint32_t high : 23;     // bits 9..31
};

// The object's vtable, addressed by the slot the game calls.  src: reasoned name
struct ObjectVtable {
    void* pad2d0[0x2d0 / sizeof(void*)];
    bool (*check)(void* self);
};

// The sub-object's vtable.  src: reasoned name
struct SubVtable {
    void* pad88[0x88 / sizeof(void*)];
    bool (*apply)(void* self, uint32_t id, uint8_t* result);
};

// The sub-object at +0x48.  src: reasoned name
struct SubObject {
    void* vtable;   // +0x00
};

// The object whose state is tested.  src: reasoned name
class AIProcess;
struct Actor {
    void* vtable;            // +0x00
    char pad08[0x40];        // +0x08
    SubObject sub;           // +0x48
    char pad50[0x130 - 0x50];
    uint32_t flags130;       // +0x130
    uint8_t byte134;         // +0x134
    char pad135[0x300 - 0x135];
    AIProcess* pCurrentProcess;          // +0x300
    char pad308[0x43c - 0x308];
    Flags43c flags43c;       // +0x43c
    bool GetWantKnockedDownMovementDelta();
};

extern "C" bool Actor_ShouldBeRagdolled(Actor* self);

// Reads the extra-step flag.  src: reasoned name
static inline bool IsBlocked(const Flags43c& flags)
{
    return flags.blocked != 0;
}

// Tells whether the object may still change state.
bool Actor::GetWantKnockedDownMovementDelta()
{
    uint8_t result = 0;

    return (pCurrentProcess != NULL
            && (Actor_ShouldBeRagdolled(this)
                || (byte134 & 1) != 0
                || (!((ObjectVtable*)vtable)->check(this)
                    && (flags130 & 0x1e00000) == 0xc00000)))
        && (!IsBlocked(flags43c)
            || !((SubVtable*)sub.vtable)->apply(&sub, 0x21, &result)
            || result == 0);
}
}   // namespace ns_Actor_GetWantKnockedDownMovementDelta

// @f4 0x140db07b0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_Actor_GetKnockedDownMovementDelta {
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern const __m128 DirectX_g_XMIdentityR2; // Unit Z (0, 0, 1, 0)
extern const __m128 DirectX_g_XMNegateX; // Negate X (-1, 1, 1, 1)

struct NiPoint4
{
    DirectX::XMVECTOR value;
};

class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];

    void MakeZRotation(float fAngle)
    {
        float sine, cosine;
        DirectX::XMScalarSinCos(&sine, &cosine, -fAngle);
        const __m128 x = _mm_unpacklo_ps(_mm_set_ss(cosine), _mm_set_ss(sine));
        const __m128 y = _mm_mul_ps(_mm_shuffle_ps(x, x, _MM_SHUFFLE(3, 2, 0, 1)), DirectX_g_XMNegateX);
        const NiMatrix3 result = { x, y, DirectX_g_XMIdentityR2 };
        *this = result;
    }

    NiPoint3 operator*(const NiPoint3& arPt) const
    {
        NiPoint3 r;
        r.y = arPt.x * m_pEntry[1].value.m128_f32[0] + arPt.y * m_pEntry[1].value.m128_f32[1] + arPt.z * m_pEntry[1].value.m128_f32[2];
        r.z = arPt.x * m_pEntry[2].value.m128_f32[0] + arPt.y * m_pEntry[2].value.m128_f32[1] + arPt.z * m_pEntry[2].value.m128_f32[2];
        r.x = arPt.x * m_pEntry[0].value.m128_f32[0] + arPt.y * m_pEntry[0].value.m128_f32[1] + arPt.z * m_pEntry[0].value.m128_f32[2];
        return r;
    }
};

class bhkCharacterController
{
public:
    unsigned char pad00[0x300];
    unsigned int uiFlags; // +0x300
};

class AIProcess
{
public:
    bhkCharacterController* GetCharController();
};

class Actor
{
public:
    bool GetWantKnockedDownMovementDelta();
    bool GetKnockedDownMovementDelta(NiPoint3& arDelta);

    unsigned char pad00[0xc8];
    float fAngleZ;                // +0xc8
    unsigned char padCC[0x234];
    AIProcess* pCurrentProcess;   // +0x300
};

// src: PC_PDB_2019 0x140db07b0
bool Actor::GetKnockedDownMovementDelta(NiPoint3& arDelta)
{
    if (GetWantKnockedDownMovementDelta())
    {
        if (pCurrentProcess)
        {
            bhkCharacterController* pCtrl = pCurrentProcess->GetCharController();
            if (pCtrl)
            {
                pCtrl->uiFlags |= 0x1000;
            }
        }

        NiMatrix3 kRot;
        kRot.MakeZRotation(fAngleZ);
        arDelta = kRot * arDelta;
        return true;
    }
    return false;
}
}   // namespace ns_Actor_GetKnockedDownMovementDelta
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x140db0910
namespace ns_Actor_SetSpeakingAnimArchType {
// Minimal stand-in for the owning object; the field of interest is at offset 0x310.
class BGSKeyword;
struct Actor {
    char pad[0x310];
    void* pSpeakingAnimArchType;
    void SetSpeakingAnimArchType(BGSKeyword* value);
};

// Releases the contents held by the object when the held pointer is cleared.
void Actor_SetFaceToArchetypeExpression(Actor* obj);

void Actor::SetSpeakingAnimArchType(BGSKeyword* value) {
    if (pSpeakingAnimArchType != value) {
        if (!value)
            Actor_SetFaceToArchetypeExpression(this);
        pSpeakingAnimArchType = value;
    }
}
}   // namespace ns_Actor_SetSpeakingAnimArchType

// @f4 0x140db0a90
namespace ns_Actor_CalculateCachedRadius {
class BGSKeyword;
class TBO_InstanceData;
class TESBoundObject;
class ExtraDataList {
public:
    TBO_InstanceData* GetInstanceData() const;
};
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }
namespace ActorValueEvents { struct ActorValueChangedEvent; }
class TESObjectCELL;
class BGSInventoryList;
class LOADED_REF_DATA;
class TESObjectREFR : public TESForm, public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder, public IKeywordFormBase,
    public ActorValueOwner,
    public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    float GetScale() const;
    ExtraDataList* spExtraList;
    unsigned __int64 unk108;
};

class AIProcess;

struct BSMovementDataChangedEvent;
struct BSTransformDeltaEvent;
struct BSSubGraphActivationUpdate;
struct bhkCharacterMoveFinishEvent;
struct bhkNonSupportContactEvent;
struct bhkCharacterStateChangeEvent;
struct MovementMessageUpdateRequestImmediate;
namespace PerkValueEvents { struct PerkValueChangedEvent; struct PerkEntryUpdatedEvent; }
struct ActorCPMEvent;
class BGSLocation;
class Actor : public TESObjectREFR, public MagicTarget, public ActorState,
    public BSTEventSink<BSMovementDataChangedEvent>,
    public BSTEventSink<BSTransformDeltaEvent>,
    public BSTEventSink<BSSubGraphActivationUpdate>,
    public BSTEventSink<bhkCharacterMoveFinishEvent>,
    public BSTEventSink<bhkNonSupportContactEvent>,
    public BSTEventSink<bhkCharacterStateChangeEvent>,
    public IPostAnimationChannelUpdateFunctor,
    public BSTEventSource<MovementMessageUpdateRequestImmediate>,
    public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>,
    public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>,
    public BSTEventSource<ActorCPMEvent> {
public:
    unsigned int m_uFlags;
    float fUpdateTargetTimer;
    NiPoint3 EditorLocCoord, EditorLocRot;
    TESForm* pEditorLocForm;
    BGSLocation* pEditorLocation;
    AIProcess* pCurrentProcess;
    float CalculateCachedRadius() const;
};
class TESPackage;
class ActorPackageData;
class CachedValues {
public:
    float fCachedRadius, fCachedWidth, fCachedLength, fCachedForwardLength;
    float fCachedDPS, fCachedEyeLevel, fCachedWalkSpeed, fCachedRunSpeed;
    float fCachedJogSpeed, fCachedFastWalkSpeed;
    unsigned int uiBooleanValues, iFlags;
};
class MiddleLowProcessData;
class MiddleHighProcessData;
class HighProcessData;
class AIProcess {
public:
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
    ActorPackage CurrentPackage;
    float fHourLastProcessed, fTimeAdjustmentsMade;
    unsigned int iDateLastProcessed;
    CachedValues* pCachedValues;
    CachedValues* QCachedValues() const { return pCachedValues; }
};

// src: PC_PDB_2019 0x140db0a90
float Actor::CalculateCachedRadius() const {
    NiPoint3 boundMax, boundMin;
    typedef void (*GetBound)(const Actor*, NiPoint3*);
    const void* const* vtable = *reinterpret_cast<const void* const* const*>(this);
    reinterpret_cast<GetBound>(const_cast<void*>(vtable[0x94]))(this, &boundMax);
    vtable = *reinterpret_cast<const void* const* const*>(this);
    reinterpret_cast<GetBound>(const_cast<void*>(vtable[0x93]))(this, &boundMin);
    float width = (boundMax.x > -boundMin.x ? boundMax.x : -boundMin.x) * 2.0f;
    float length = (boundMax.y > -boundMin.y ? boundMax.y : -boundMin.y) * 2.0f;
    float radius = width > length ? width : length;
    if (radius > 0.0f) {
        radius = GetScale() * radius * 0.5f;
        radius = radius > 16.0f ? radius : 16.0f;
        CachedValues* cache = pCurrentProcess ? pCurrentProcess->QCachedValues() : 0;
        if (cache) {
            cache->fCachedRadius = radius;
            cache->iFlags |= 1;
        }
        return radius;
    }
    return 16.0f;
}
}   // namespace ns_Actor_CalculateCachedRadius

// @f4 0x140db0b80
namespace ns_Actor_CalculateCachedWidth {
template<class T> inline T f4b_ld(const void* p, __int64 off) { return *(const T*)((const char*)p + off); }

struct Vec3 {
    float x;
    float y;
    float z;
};

struct Actor {
    void** vtable;
    float CalculateCachedWidth();
};

float TESObjectREFR_GetScale(Actor* self);

float Actor::CalculateCachedWidth()
{
    Vec3 v1;
    Vec3 v2;
    ((void (*)(Actor*, Vec3*))vtable[148])(this, &v1);
    ((void (*)(Actor*, Vec3*))vtable[147])(this, &v2);

    float negX = -v2.x;
    float w = (v1.x > negX) ? v1.x : negX;
    w = w * 2.0f;
    float r = 32.0f;
    if (w > 0.0f) {
        r = TESObjectREFR_GetScale(this) * w;
        if (r > 32.0f) {
        } else {
            r = 32.0f;
        }
        void* mid = *(void* *)&((fields::Actor *)this)->pCurrentProcess;
        void* inner = mid ? f4b_ld<void*>((const void*)(mid), 0x58) : nullptr;
        if (inner) {
            *(float*)((uint8_t*)inner + 4) = r;
            *(uint32_t*)((uint8_t*)inner + 0x2c) |= 2;
        }
    }
    return r;
}
}   // namespace ns_Actor_CalculateCachedWidth

// @f4 0x140db0c40
namespace ns_Actor_CalculateCachedLength {
template<class T> inline T f4b_ld(const void* p, __int64 off) { return *(const T*)((const char*)p + off); }

struct Vec3 {
    uint8_t gap1[0x4];
    float x;
    float y;
    float z;
};

struct Actor {
    void** vtable;
    float Actor_CalculateCachedLength();
    ~Actor() throw() {}
};

float TESObjectREFR_GetScale(Actor* self);

float Actor::Actor_CalculateCachedLength()
{
    Vec3 v1;
    ((void (*)(Actor*, Vec3*))this->vtable[148])(this, &v1);
    union {
    Vec3 v2;
    uint8_t pad_1[4]; };
    ((void (*)(Actor*, Vec3*))this->vtable[147])(this, &v2);

    float negX = -v2.x;
    float w = (v1.x > negX) ? v1.x : negX;
    w = w * 2.0f;
    float r = 32.0f;
    if (w > 0.0f) {
        r = TESObjectREFR_GetScale(this) * w;
        if (r > 32.0f) {
        } else {
            r = 32.0f;
        }
        void* mid;
        {
          mid = *(void**)(((uint8_t*)this) + 0x300);
        }
        void* inner = mid ? f4b_ld<void*>((const void*)(mid), 0x58) : nullptr;
        if (inner) {
            *(float*)((uint8_t*)inner + 8) = r;
            *(uint32_t*)((uint8_t*)inner + 0x2c) |= 4;
        }
    }
    return r;
}
}   // namespace ns_Actor_CalculateCachedLength

// @f4 0x140db0d00
namespace ns_Actor_CalculateCachedForwardLength {
extern float real_41800000;

struct Object {
    float x;
    float y;
    float z;
};

// src: RTTI
class TESObjectREFR;

struct RefVtbl {
    void* unk000[147];
    void (*unk498)(const TESObjectREFR* self, Object* out);
    void (*unk4a0)(const TESObjectREFR* self, Object* out);
};

// src: PC_PDB_2019 0x1403f8540
class TESObjectREFR {
public:
    RefVtbl* vtbl;

    float GetScale() const;  // src: PC_PDB_2019 0x1403f8540
};

struct CachedValues {
    char unk00[0xc];
    float cachedForwardLength;
    char unk10[0x1c];
    uint32_t flags;
};

struct AIProcess {
    char unk00[0x58];
    CachedValues* pCachedValues;
};

// src: RTTI
class Actor : public TESObjectREFR {
public:
    char unk008[0x2f8];
    AIProcess* pCurrentProcess;

    float CalculateCachedForwardLength() const;
};

// src: PC_PDB_2019 0x140db0d00
float Actor::CalculateCachedForwardLength() const
{
    Object boundMax;
    vtbl->unk4a0(this, &boundMax);
    Object boundMin;
    vtbl->unk498(this, &boundMin);
    float result;
    float length = boundMax.y;
    if (length - boundMin.y > 0.0f) {
        length *= GetScale();
        CachedValues* middleHigh = pCurrentProcess ? pCurrentProcess->pCachedValues : 0;
        result = length;
        if (middleHigh) {
            middleHigh->cachedForwardLength = length;
            middleHigh->flags |= 0x8000;
        }
    } else {
        result = real_41800000;
    }
    return result;
}
}   // namespace ns_Actor_CalculateCachedForwardLength

// @f4 0x140db0e90
namespace ns_Actor_PrecalculateCachedValues {
class Actor;
// Actor_PrecalculateCachedValues: Actor::PrecalculateCachedValues  // src: PDB 1.10.155

void Actor_CalculateCachedRadius(void* actor);
void Actor_CalculateCachedWidth(void* actor);
void Actor_CalculateCachedLength(void* actor);
void Actor_CalculateCachedForwardLength(void* actor);
void Actor_CalculateCachedEyeLevel(void* actor);
void Actor_CalculateCachedDPS(void* actor);

struct CachedValuesVTable
{
    unsigned char pad0[0x788];
    void (*inCombatantFaction)(void* actor);
    unsigned char pad1[0x160];
    void (*ownerIsUndead)(void* actor);
    void (*ownerIsNPC)(void* actor);
};

void Actor_PrecalculateCachedValues(Actor* actor)
{
    Actor_CalculateCachedRadius(actor);
    Actor_CalculateCachedWidth(actor);
    Actor_CalculateCachedLength(actor);
    Actor_CalculateCachedForwardLength(actor);
    Actor_CalculateCachedDPS(actor);
    Actor_CalculateCachedEyeLevel(actor);

    CachedValuesVTable* vtable = *(CachedValuesVTable**)actor;
    vtable->ownerIsNPC(actor);
    vtable = *(CachedValuesVTable**)actor;
    vtable->ownerIsUndead(actor);
    vtable = *(CachedValuesVTable**)actor;
    vtable->inCombatantFaction(actor);
}
}   // namespace ns_Actor_PrecalculateCachedValues

// @f4 0x140db0f00
namespace ns_Actor_SetAllowWarpOnFailureInDialogue {
class Actor;
extern "C" void* IMovementSetWarp_TypeString;

extern "C" void Actor_SetAllowWarpOnFailureInDialogue(Actor* self, bool flag)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void* inner = *reinterpret_cast<void**>(p + 0x318);
    void** vt = *reinterpret_cast<void***>(inner);
    void* result = reinterpret_cast<void* (*)(void*, void*)>(vt[3])(inner, &IMovementSetWarp_TypeString);
    if (result != nullptr) {
        void** rvt = *reinterpret_cast<void***>(result);
        reinterpret_cast<void (*)(void*, uint8_t)>(rvt[5])(result, flag);
    }
}
}   // namespace ns_Actor_SetAllowWarpOnFailureInDialogue

// @f4 0x140db0f40
namespace ns_Actor_MessageMapInitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_DefaultMessageMap;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_DefaultMessageMap_QBuffer_cBuffer;
Singleton* DefaultMessageMap_ctor(SingletonSource* source);

// Creates the global object on first use.
void Actor_MessageMapInitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_DefaultMessageMap)
        BSTSingletonSDMBase_pinstanceS_DefaultMessageMap = DefaultMessageMap_ctor(&BSTSingletonSDMOpStaticBuffer_DefaultMessageMap_QBuffer_cBuffer);
}
}   // namespace ns_Actor_MessageMapInitSDM

// @f4 0x140db0f70
namespace ns_Actor_MessageMapKillSDM {
struct MessageHandlerNodePool;
struct MovementMessageHandlerList
{
    const void* dispatch;
    std::aligned_storage<0x218, 8>::type listState;
    std::aligned_storage<8, 8>::type nodePool;
};

extern MovementMessageHandlerList* BSTSingletonSDMBase_pinstanceS_DefaultMessageMap;
extern const char BSTFreeList_vftable_ActorMovementMessageMap;
void BSTScatterTableBase_dtor_BSTFreeListElem(MessageHandlerNodePool* pool);

void Actor_MessageMapKillSDM()
{
    MovementMessageHandlerList* list = BSTSingletonSDMBase_pinstanceS_DefaultMessageMap;
    if (list)
    {
        MessageHandlerNodePool* pool = reinterpret_cast<MessageHandlerNodePool*>(&list->nodePool);
        BSTSingletonSDMBase_pinstanceS_DefaultMessageMap = 0;
        BSTScatterTableBase_dtor_BSTFreeListElem(pool);
        list->dispatch = &BSTFreeList_vftable_ActorMovementMessageMap;
        BSTSingletonSDMBase_pinstanceS_DefaultMessageMap = 0;
    }
}
}   // namespace ns_Actor_MessageMapKillSDM

// @f4 0x140db14b0
namespace ns_Actor_OnMovementBlocked {
// src: PC_PDB_2019 0x140db14b0
struct AIProcess {
    uint8_t unknown_00[0xdf];
    uint8_t ucProcessLevel;
};
struct Actor {
    uint8_t unknown_00[0x300];
    AIProcess* state;
    int OnMovementBlocked();
};
extern void Actor_InitiateMovementBlockedPackage(Actor* self);

int Actor::OnMovementBlocked()
{
    AIProcess* state = this->state;
    if (state != 0) {
        int f = state->ucProcessLevel;
        if (f == 0) Actor_InitiateMovementBlockedPackage(this);
        return (f == 0) ? (f | 1) : 1;
    }
    return 1;
}
}   // namespace ns_Actor_OnMovementBlocked

// @f4 0x140db14e0
namespace ns_Actor_OnPlayIdle {
namespace BSStringPool { class Entry; }
class BSFixedString {
public:
  BSStringPool::Entry* pData;
  BSFixedString& operator=(const BSFixedString&);
  BSFixedString() throw();
  ~BSFixedString() throw();
};
class TESIdleForm;

class ActorState;
struct ActionQueue;
class ActionInput {
public:
  enum ACTIONPRIORITY { Normal = 2 };
  struct Data {
    union {
      float f;
      unsigned u;
    };
    Data(float value) : f(value) {}
  };

protected:
  ActionInput(ACTIONPRIORITY, TESObjectREFR *, BGSAction *, TESObjectREFR *,
              Data) throw();

public:
  virtual ~ActionInput() throw();
  virtual ActorState *GetActorState() const;
  virtual ActionQueue *GetActionQueue() const;
  virtual BGSAnimationSequencer *GetAnimationSequencer() const;
  TESObjectREFR *spRef;
  TESObjectREFR *spTargetRef;
  BGSAction *pAction;
  unsigned ePriority;
  Data ActionData;
};
class ActionOutput {
public:
  BSFixedString AnimEvent, TargetAnimEvent;
  unsigned iResult;
  TESIdleForm *pSequence;
  const TESIdleForm *pAnimObjIdle;
  unsigned uiSequenceIndex;
  ActionOutput() throw()
      : iResult(0), pSequence(0), pAnimObjIdle(0), uiSequenceIndex(0) {}
};
class BGSActionData : public ActionInput, public ActionOutput {
public:
  virtual ~BGSActionData() throw() {}
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt() throw();
  unsigned uiFlags;
  BGSActionData(ACTIONPRIORITY priority, TESObjectREFR *source, BGSAction *action,
                TESObjectREFR *target, Data data) throw()
      : ActionInput(priority, source, action, target, data), uiFlags(0) {}
};
class TESActionData : public BGSActionData {
public:
  virtual ActorState *GetActorState() const;
  virtual ActionQueue *GetActionQueue() const;
  virtual BGSAnimationSequencer *GetAnimationSequencer() const;
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt() throw();
  TESActionData(ACTIONPRIORITY priority, TESObjectREFR *source, BGSAction *action,
                TESObjectREFR *target, Data data) throw()
      : BGSActionData(priority, source, action, target, data) {}
};

extern BGSDefaultObjectManager &BSTSingletonImplicit_BGSDefaultObjectManager_QInstance() throw();

class TESIdleForm : public TESForm {
public:
    char idleData[0x30];
    BSFixedString AnimEventName;
};
class IMovementPlayIdleResult {
public:
    virtual ~IMovementPlayIdleResult();
    virtual void OnPlayIdleResult(unsigned idleID, bool played);
};
class MovementMessagePlayIdle {
public:
    char messageHeader[0x10];
    MovementCorrection Correction;
    BSFixedString DynamicAnimationFilename;
    IMovementPlayIdleResult* spRequester;
    unsigned IdleFormID;
};
class IMovementMotionDrivenControl {
public:
    virtual ~IMovementMotionDrivenControl();
    virtual void SetCorrection(const MovementCorrection&);
    virtual void SetMotionDriven();
    virtual void Start();
    virtual bool IsActive() const;
};
class IMovementSelectIdle {
public:
    virtual ~IMovementSelectIdle();
    virtual void SelectIdle(); virtual void RetrieveIdleData(); virtual void PlayIdle(); virtual void StopIdle();
    virtual void IdleFailed();
};
class MovementControllerAI {
public:
    virtual ~MovementControllerAI();
    virtual void RegisterInterface();
    virtual void slot2();
    virtual void* QueryInterface(const BSFixedString&);
    char movementComponents[0x120];
};
class MovementControllerNPC : public MovementControllerAI, public IMovementMotionDrivenControl {};
extern BSFixedString IMovementSetTweener_TypeString, IMovementSelectIdle_TypeString;
class BGSSaveLoadGame {
public:
    char state[0x360];
    unsigned flags;
    bool TestFlag(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
};
extern BGSSaveLoadGame* pSaveLoadGame;
class ActorState {
public:
    virtual void slot0();
    virtual void DoGetNumericID();
    virtual void DoGetPathingLocation();
    virtual void DoGetLocation();
    virtual void DoGetEulerAngles();
    virtual void DoGetMovementSpeed();
    virtual void DoGetAnimationSpeed();
    virtual void DoGetCurrentSpeed();
    virtual void DoGetRotationSpeed();
    virtual void DoGetMovementRotation();
    virtual void DoGetCurrentMaxSpeeds();
    virtual void DoGetMovementRadius();
    virtual void DoGetMovementWidth();
    virtual void DoGetMovementLength();
    virtual void DoGetMovementHeight();
    virtual void DoGetMovementPitch();
    virtual void DoGetLookingHeight();
    virtual void DoGetPathingRadius();
    virtual void DoMakeDefaultMovementParameters();
    virtual void DoGetDefaultMovementParameters();
    virtual void DoGetFlightAngleGain();
    virtual void DoGetCharacterState();
    virtual void DoGetUseVelocityObstacles();
    virtual void DoGetCollisionFilter();
    virtual void DoCanRotate();
    virtual void DoUpdatePathingRequest();
    virtual void DoGetFaceTargetSource();
    virtual void DoGetFaceTargetAllowRoll();
    virtual void DoShouldDecelerateToStop();
    virtual void DoGetMaxAngles();
    virtual void DoGetLookingLocation();
    virtual void DoGetSprinting();
    virtual void DoIsHovering();
    virtual void SetWeaponMagicDrawn();
    virtual void SetWeaponState();
    virtual void DoSetSitSleepState();
    virtual unsigned DoGetSitSleepState() const;
    unsigned movementFlags;
    unsigned int lowerState : 18;
    unsigned int nInteractingState : 2;
};
class Actor;
extern void AIProcess_SetSitSleepState(AIProcess*, Actor*, int);
extern TESForm* TESForm_GetFormByNumericID(unsigned);
extern bool BGSAnimationSystemUtils_RunActionOnActor_BSFixedString(Actor&, TESActionData&, const BSFixedString&);
namespace BSContainer { enum ForEachResult { Stop, Continue }; }
class Actor : public TESObjectREFR, public MagicTarget, public ActorState {
public:
    char actorData[0x300-0x138];
    AIProcess* pCurrentProcess;
    char actorMovement[0x10];
    MovementControllerNPC* spMovementController;
    BSContainer::ForEachResult OnPlayIdle(const MovementMessagePlayIdle& arPlayIdleMessage) throw();
};

// src: PC_PDB_2019 0x140db14e0
BSContainer::ForEachResult Actor::OnPlayIdle(const MovementMessagePlayIdle& arPlayIdleMessage) throw() {
    BGSDefaultObjectManager& defaults = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
    TESActionData actionData(ActionInput::Normal, this, defaults.objects[53], 0, ActionInput::Data(0.0f));
    TESForm* form = TESForm_GetFormByNumericID(arPlayIdleMessage.IdleFormID);
    if (form && form->cFormType == 0x51) {
        TESIdleForm* idle = static_cast<TESIdleForm*>(form);
        actionData.pAnimObjIdle = idle;
        actionData.AnimEvent = idle->AnimEventName;
    }
    if (pCurrentProcess && nInteractingState == 2 && !pCurrentProcess->ucProcessLevel && !pSaveLoadGame->TestFlag(1)) {
        AIProcess_SetSitSleepState(pCurrentProcess, this, DoGetSitSleepState() == 3 ? 4 : 8);
    }
    bool played = BGSAnimationSystemUtils_RunActionOnActor_BSFixedString(*this, actionData, arPlayIdleMessage.DynamicAnimationFilename);
    IMovementMotionDrivenControl* motion = spMovementController ?
        static_cast<IMovementMotionDrivenControl*>(spMovementController->QueryInterface(IMovementSetTweener_TypeString)) : 0;
    if (played && motion) {
        motion->SetCorrection(arPlayIdleMessage.Correction);
        if (!spMovementController->IsActive()) motion->Start();
    }
    if (arPlayIdleMessage.spRequester)
        arPlayIdleMessage.spRequester->OnPlayIdleResult(arPlayIdleMessage.IdleFormID, played);
    IMovementSelectIdle* select = spMovementController ?
        static_cast<IMovementSelectIdle*>(spMovementController->QueryInterface(IMovementSelectIdle_TypeString)) : 0;
    if (!played && select) select->IdleFailed();
    return BSContainer::Continue;
}
}   // namespace ns_Actor_OnPlayIdle

// @f4 0x140db1d90
void BSTEventSource_MovementMessageUpdateRequestImmediate_Notify(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t Actor_OnUpdateRequestImmediate(char* self)
{
    BSTEventSource_MovementMessageUpdateRequestImmediate_Notify((self + 0x170));
    return 1;
}

// @f4 0x140db1f10
namespace ns_Actor_OnPathFailed {
extern "C" void* IMovementSetWarp_TypeString;
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSPathEventManager;
extern "C" void BSPathEventManager_TriggerEvents(void* a, void* b, void* c);

class MovementControllerNPC;
struct Actor {
    uint8_t unk00[0x318];
    MovementControllerNPC* spMovementController;
};

class BSPathingRequest;
class BSPathingSolution;
struct MovementMessagePathFailed {
    uint8_t unk00[0x10];
    BSPathingRequest* spRequest;
    BSPathingSolution* spPath;
};

extern "C" uint32_t Actor_OnPathFailed(Actor* self, MovementMessagePathFailed* arg)
{
    void* obj = self->spMovementController;
    void** vtbl = *reinterpret_cast<void***>(obj);
    typedef void* (__fastcall *Fn18)(void*, void*);
    void* result = reinterpret_cast<Fn18>(vtbl[3])(obj, &IMovementSetWarp_TypeString);
    if (result != nullptr) {
        void** vtbl2 = *reinterpret_cast<void***>(result);
        typedef void (__fastcall *Fn8)(void*, void*, void*);
        reinterpret_cast<Fn8>(vtbl2[1])(result, &arg->spRequest, &arg->spPath);
    }
    BSPathEventManager_TriggerEvents(BSTSingletonSDMBase_pinstanceS_BSPathEventManager, arg->spRequest, nullptr);
    return 1;
}
}   // namespace ns_Actor_OnPathFailed

// @f4 0x140db2280
namespace ns_Actor_OnSetStaticPath {
void MovementControllerNPC_SetStaticPathingState(char*, uint8_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t Actor_OnSetStaticPath(char* self, char* arSetStaticPathMessage)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x318));
    if (value1 != 0) {
        uint8_t value2 = *reinterpret_cast<uint8_t*>((arSetStaticPathMessage + 0x10));
        MovementControllerNPC_SetStaticPathingState(value1, value2);
    }
    return 1;
}
}   // namespace ns_Actor_OnSetStaticPath

// @f4 0x140db22b0
void Actor_Jump(void*, float, void*, void*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t Actor_OnJump(void* self, char* arJumpMessage, void* arg2, void* arg3)
{
    float value1 = *reinterpret_cast<float*>((arJumpMessage + 0x18));
    Actor_Jump(self, value1, arg2, arg3);
    return 1;
}

// @f4 0x140db22d0
namespace ns_Actor_OnApproachDoor {
struct MovementMessageApproachingDoor;
struct BSPathingDoor;
struct Actor;

struct MovementMessageApproachingDoor
{
    uint8_t pad0[0x10];
    BSPathingDoor* spDoor; // +0x10
};

struct BSPathingDoor
{
    virtual void vf0(int);
    virtual void GetType();
    virtual void GetNumericID();
    virtual void Write();
    virtual void Read();
    virtual void FixupNumericID();
    virtual void IsOpen();
    virtual void IsClosed();
    virtual void IsOpening();
    virtual void IsClosing();
    virtual void GetThisSideDoorLoc();
    virtual void GetOtherSideDoorLoc();
    virtual void GetThisSideHeading();
    virtual void GetOtherSideHeading();
    virtual float GetApproachDistance(MovementMessageApproachingDoor*);
    int uiRefCount; // +0x8
};

class AIProcess;
struct Actor
{
    uint8_t pad0[0x300];
    AIProcess* pCurrentProcess; // +0x300
    int OnApproachDoor(MovementMessageApproachingDoor* apArg2);
};


int AIProcess_GetFadeState(void*, float);
void AIProcess_FadeOut(void*, void*, int, int);
void AIProcess_SetApproachingAutoTeleportDoor(void*, unsigned char);

int Actor::OnApproachDoor(MovementMessageApproachingDoor* apArg2)
{
    void* value2 = apArg2->spDoor;
    if (apArg2->spDoor != 0)
    {
        BSPathingDoor* value = apArg2->spDoor;
        _InterlockedIncrement((long*)&apArg2->spDoor->uiRefCount);
        if (value != 0)
        {
            if (pCurrentProcess != 0)
            {
                if (value->GetApproachDistance(apArg2) > 0.0f && (AIProcess_GetFadeState(pCurrentProcess, 0.0f)) == 0)
                {
                    AIProcess_FadeOut(pCurrentProcess, this, 0, 0);
                    AIProcess_SetApproachingAutoTeleportDoor(pCurrentProcess, 1);
                }
            }
            if (_InterlockedDecrement((long*)&value->uiRefCount) == 0)
            {
                value->vf0(1);
            }
        }
        value2 = value;
    }
    return 1;
}
}   // namespace ns_Actor_OnApproachDoor

// @f4 0x140db2370
// Processes one element and returns 1 to continue.  src: reasoned name
extern "C" int Actor_OnWarpActor(void* aSelf, void* aElement);

// One element of the container.  src: reasoned name
struct Element
{
    char m_auData[0x50];
};

// The element container.  src: reasoned name
struct ElementContainer
{
    char pad000[0x10];
    Element* m_pElements;    // 0x10
    char pad018[0x08];
    unsigned int m_uCount;   // 0x20
};

// Processes the container's elements until one reports it is done.
// src: reasoned name
void Actor_OnWarpActorMultiple(void* self, ElementContainer* container)
{
    int result = 1;
    for (unsigned int i = 0; i < container->m_uCount; ++i)
    {
        if (result != 1)
            break;
        result = Actor_OnWarpActor(self, &container->m_pElements[i]);
    }
}

// @f4 0x140db23d0
namespace ns_Actor_OnPathCleared {
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class MovementMessagePathCleared;
class Actor;

bool HasOptionalByteAt10Offset57F(const unsigned char* const* process);

class AIProcess {
public:
    enum FADE_STATE { kFadedOut = 2 };
    enum PROCESS_TYPE { kInvalidProcess = -1, kHighProcess = 0 };

    PROCESS_TYPE GetProcessType() const { return static_cast<PROCESS_TYPE>(processType); }
    FADE_STATE GetFadeState() const;
    bool ShouldRestoreFadeOnPathCleared() const
    {
        return HasOptionalByteAt10Offset57F(reinterpret_cast<const unsigned char* const*>(this));
    }
    void ForceFadeToNormal(Actor* actor);

private:
    char beforeProcessType[0xdf];
    uint8_t processType;
};

class Actor {
public:
    BSContainer::ForEachResult OnPathCleared(const MovementMessagePathCleared& message);

private:
    AIProcess::PROCESS_TYPE GetCurrentProcessType() const
    {
        return pCurrentProcess ? pCurrentProcess->GetProcessType() : AIProcess::kInvalidProcess;
    }

    char beforeCurrentProcess[0x300];
    AIProcess* pCurrentProcess;
};

// src: PC_PDB_2019 0x140db23d0
BSContainer::ForEachResult Actor::OnPathCleared(const MovementMessagePathCleared&)
{
    if (GetCurrentProcessType() == AIProcess::kHighProcess &&
        pCurrentProcess->GetFadeState() == AIProcess::kFadedOut && pCurrentProcess->ShouldRestoreFadeOnPathCleared()) {
        pCurrentProcess->ForceFadeToNormal(this);
    }
    return BSContainer::kContinue;
}
}   // namespace ns_Actor_OnPathCleared

// @f4 0x140db2430
namespace ns_Actor_OnCombatPathMovementMessage {
class Actor;
// Reasoned: hands the object to the visitor (virtual at 0x38) and continues.
class CombatPathMovementMessage
{
public:
    virtual void Unk000();
    virtual void GetMessageType();
    virtual void GetType();
    virtual void Write();
    virtual void Read();
    virtual void FixupNumericID();
    virtual void GetPathFollowerActionInterface();    virtual void Visit(void* object); // 0x38
};

int32_t Actor_OnCombatPathMovementMessage(Actor* object, CombatPathMovementMessage* visitor)
{
    visitor->Visit(object);
    return 1;
}
}   // namespace ns_Actor_OnCombatPathMovementMessage

// @f4 0x140db2460
namespace ns_Actor_ProcessMessage {
class Actor;
extern void* BSTSingletonSDMBase_pinstanceS_DefaultMessageMap;
void ActorMovementMessageMap_16_ProcessMessage(void*, void*, void*);

void Actor_ProcessMessage(Actor* apArg1, void* apArg2)
{
    ActorMovementMessageMap_16_ProcessMessage(BSTSingletonSDMBase_pinstanceS_DefaultMessageMap, apArg1, apArg2);
}
}   // namespace ns_Actor_ProcessMessage

// @f4 0x140db2770
namespace ns_Actor_IsReadyForAttach {
struct Actor;
struct Arg1;

struct Actor
{
	char pad00[0x300];
	unsigned __int64 pCurrentProcess;
};

struct Arg1
{
	unsigned int u0;
};

unsigned char AIProcess_AreInitialSubGraphsLoaded(unsigned __int64, Actor*, unsigned int);

unsigned char Actor_IsReadyForAttach(Actor* apThis, Arg1* apArg1)
{
	unsigned __int64 u3002 = apThis->pCurrentProcess;
	if (u3002)
	{
	unsigned char r0 = AIProcess_AreInitialSubGraphsLoaded(u3002, apThis, apArg1->u0);
	if (!(unsigned char)r0)
	{
	return (unsigned char)r0;
	}
	}
	return 1;
}
}   // namespace ns_Actor_IsReadyForAttach

// @f4 0x140db47e0
namespace ns_Actor_DoReparentWeapon {
class BipedAnim;          // src: reasoned
struct BSTSmartPointerIntrusiveRefCount;  // src: reasoned

// src: reasoned
template <class T, class R>
class BSTSmartPointer {
public:
    T* pObject;
};


// src: PC_PDB_2019 0x140db47e0
class Actor {
public:
    virtual void VSlot00();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual void VSlot09();
    virtual void VSlot10();
    virtual void VSlot11();
    virtual void VSlot12();
    virtual void VSlot13();
    virtual void VSlot14();
    virtual void VSlot15();
    virtual void VSlot16();
    virtual void VSlot17();
    virtual void VSlot18();
    virtual void VSlot19();
    virtual void VSlot20();
    virtual void VSlot21();
    virtual void VSlot22();
    virtual void VSlot23();
    virtual void VSlot24();
    virtual void VSlot25();
    virtual void VSlot26();
    virtual void VSlot27();
    virtual void VSlot28();
    virtual void VSlot29();
    virtual void VSlot30();
    virtual void VSlot31();
    virtual void VSlot32();
    virtual void VSlot33();
    virtual void VSlot34();
    virtual void VSlot35();
    virtual void VSlot36();
    virtual void VSlot37();
    virtual void VSlot38();
    virtual void VSlot39();
    virtual void VSlot40();
    virtual void VSlot41();
    virtual void VSlot42();
    virtual void VSlot43();
    virtual void VSlot44();
    virtual void VSlot45();
    virtual void VSlot46();
    virtual void VSlot47();
    virtual void VSlot48();
    virtual void VSlot49();
    virtual void VSlot50();
    virtual void VSlot51();
    virtual void VSlot52();
    virtual void VSlot53();
    virtual void VSlot54();
    virtual void VSlot55();
    virtual void VSlot56();
    virtual void VSlot57();
    virtual void VSlot58();
    virtual void VSlot59();
    virtual void VSlot60();
    virtual void VSlot61();
    virtual void VSlot62();
    virtual void VSlot63();
    virtual void VSlot64();
    virtual void VSlot65();
    virtual void VSlot66();
    virtual void VSlot67();
    virtual void VSlot68();
    virtual void VSlot69();
    virtual void VSlot70();
    virtual void VSlot71();
    virtual void VSlot72();
    virtual void VSlot73();
    virtual void VSlot74();
    virtual void VSlot75();
    virtual void VSlot76();
    virtual void VSlot77();
    virtual void VSlot78();
    virtual void VSlot79();
    virtual void VSlot80();
    virtual void VSlot81();
    virtual void VSlot82();
    virtual void VSlot83();
    virtual void VSlot84();
    virtual void VSlot85();
    virtual void VSlot86();
    virtual void VSlot87();
    virtual void VSlot88();
    virtual void VSlot89();
    virtual void VSlot90();
    virtual void VSlot91();
    virtual void VSlot92();
    virtual void VSlot93();
    virtual void VSlot94();
    virtual void VSlot95();
    virtual void VSlot96();
    virtual void VSlot97();
    virtual void VSlot98();
    virtual void VSlot99();
    virtual void VSlot100();
    virtual void VSlot101();
    virtual void VSlot102();
    virtual void VSlot103();
    virtual void VSlot104();
    virtual void VSlot105();
    virtual void VSlot106();
    virtual void VSlot107();
    virtual void VSlot108();
    virtual void VSlot109();
    virtual void VSlot110();
    virtual void VSlot111();
    virtual void VSlot112();
    virtual void VSlot113();
    virtual void VSlot114();
    virtual void VSlot115();
    virtual void VSlot116();
    virtual void VSlot117();
    virtual void VSlot118();
    virtual void VSlot119();
    virtual void VSlot120();
    virtual void VSlot121();
    virtual void VSlot122();
    virtual void VSlot123();
    virtual void VSlot124();
    virtual void VSlot125();
    virtual void VSlot126();
    virtual void VSlot127();
    virtual void VSlot128();
    virtual void VSlot129();
    virtual void VSlot130();
    virtual void VSlot131();
    virtual void VSlot132();
    virtual void VSlot133();
    virtual void VSlot134();
    virtual void VSlot135();
    virtual void VSlot136();
    virtual void VSlot137();
    virtual void VSlot138();
    virtual void VSlot139();
    virtual void VSlot140();
    virtual void VSlot141();
    virtual void VSlot142();
    virtual void VSlot143();
    virtual void VSlot144();
    virtual void VSlot145();
    virtual void VSlot146();
    virtual void VSlot147();
    virtual void VSlot148();
    virtual void VSlot149();
    virtual void VSlot150();
    virtual void VSlot151();
    virtual void VSlot152();
    virtual void VSlot153();
    virtual void VSlot154();
    virtual void VSlot155();
    virtual void VSlot156();
    virtual void VSlot157();
    virtual void VSlot158();
    virtual void VSlot159();
    virtual void VSlot160();
    virtual BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& VSlot161(int32_t aIndex);
protected:
    virtual void DoReparentWeapon(const TESObjectWEAP* apWeapon, BGSEquipIndex aEquipIndex, bool abWeaponDrawn);
    void ReparentWeaponHelper(const TESObjectWEAP* apWeapon, BGSEquipIndex aEquipIndex, bool abWeaponDrawn,
                              const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& aspBiped);
};

// src: PC_PDB_2019 0x140db47e0
void Actor::DoReparentWeapon(const TESObjectWEAP* apWeapon, BGSEquipIndex aEquipIndex, bool abWeaponDrawn) {
    ReparentWeaponHelper(apWeapon, aEquipIndex, abWeaponDrawn, VSlot161(0));
}
}   // namespace ns_Actor_DoReparentWeapon

// @f4 0x140db4840
namespace ns_Actor_DoReset3D {
struct Actor;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct AIProcess;

struct Actor
{
    virtual void vf0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf5();
    virtual void vf6();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void vf50();
    virtual void vf51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void vf76();
    virtual void vf77();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void vf112();
    virtual void vf113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void vf139();
    virtual void vf140();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void vf161();
    virtual Object6* vf162();
    uint8_t pad8[0x2f8];
    AIProcess* pCurrentProcess;
    void DoReset3D(bool apArg2, unsigned int apArg3, unsigned int apArg4);
};

struct Object2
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
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf151();
    virtual void vf152();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void vf158();
    virtual void vf159();
    virtual void vf160();
    virtual Object3* vf161(unsigned char);
};

struct Object3
{
    Object4* m0;
};

struct Object4
{
    int m0;
};

struct Object5
{
    int m0;
};

struct Object6
{
    Object7* m0;
};

struct Object7
{
    int m0;
};

struct AIProcess
{
    uint8_t pad0[0xdf];
    unsigned char ucProcessLevel;
};

extern Object2* pPlayer_2;
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* TESObjectREFR_pPlayerRefr;
void BSTSmartPointer_operator_assign_BipedAnim_ExtraDataList(void*, void*);
void BipedAnim_dtor(void*);
void BipedAnim_RemoveAllParts(void*);
void* TESObjectREFR_Get3D(Actor*, unsigned char, int, int);
void AIProcess_Update3dModel(void*, Actor*, int);
void AIProcess_SetActorHeight(void*, float);
void AIProcess_Set3DUpdateFlag(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void Actor::DoReset3D(bool apArg2, unsigned int apArg3, unsigned int apArg4)
{
    Object3* result2;
    Object3* result4;
    Object6* result7;
    Object5* value7;
    Object7* value10;
    void* value13;
    if (pCurrentProcess != 0)
    {
        if (TESObjectREFR_Get3D(this, apArg2, apArg3, apArg4) != 0)
        {
            if (apArg2 != 0)
            {
                if ((void*)this == TESObjectREFR_pPlayerRefr)
                {
                    result2 = pPlayer_2->vf161(0);
                    Object4* tmp = result2->m0;
                    if (tmp != 0)
                    {
                        _InterlockedIncrement((long*)&tmp->m0);
                        if (tmp != 0)
                        {
                            BipedAnim_RemoveAllParts(tmp);
                        }
                    }
                    result4 = pPlayer_2->vf161(1);
                    BSTSmartPointer_operator_assign_BipedAnim_ExtraDataList(&tmp, result4);
                    if (tmp == 0)
                    {
                        goto L_11a;
                    }
                    value7 = (Object5*)tmp;
                    BipedAnim_RemoveAllParts(tmp);
                    if (_InterlockedDecrement((long*)&value7->m0) != 0)
                    {
                        goto L_11a;
                    }
                    value13 = tmp;
                }
                else
                {
                    result7 = vf162();
                    if (result7->m0 == 0)
                    {
                        goto L_11a;
                    }
                    value10 = result7->m0;
                    _InterlockedIncrement((long*)&value10->m0);
                    if (value10 == 0)
                    {
                        goto L_11a;
                    }
                    BipedAnim_RemoveAllParts(value10);
                    if (_InterlockedDecrement((long*)&value10->m0) != 0)
                    {
                        goto L_11a;
                    }
                    value13 = value10;
                }
                BipedAnim_dtor(value13);
                if (MemoryManager_Instance_uiinitFence != 2)
                {
                    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value13, 0);
            }
            L_11a: ;
            AIProcess_Set3DUpdateFlag(pCurrentProcess, (apArg3 | 0x17) & ~apArg4);
            AIProcess_Update3dModel(pCurrentProcess, this, 0);
            if (pCurrentProcess->ucProcessLevel == 0)
            {
                AIProcess_SetActorHeight(pCurrentProcess, 0.0f);
            }
        }
    }
}
}   // namespace ns_Actor_DoReset3D

// @f4 0x140db4e50
namespace ns_Actor_IsInvisible {
extern const float real_42c80000;

struct Data
{
    uint8_t unk000[0x108];
    void*   key; // 0x108
};

// An embedded evaluator: slot 1 returns a value for a key.
struct Evaluator
{
    virtual void  unk00();
    virtual float Evaluate(void* key); // slot 1
};

struct Actor;
Data* BSTSingletonImplicit_ActorValue_QInstance(Actor* object);

struct Actor
{
    bool Actor_IsInvisible();

    uint8_t             unk000[0x58];
    Evaluator evaluator; // 0x58
    uint8_t             unk060[0xc0];
    uint8_t             ucFlags;     // 0x120
};

bool Actor::Actor_IsInvisible()
{
    if (ucFlags & 2)
    {
        Data* data = BSTSingletonImplicit_ActorValue_QInstance(this);
        if (evaluator.Evaluate(data->key) >= real_42c80000)
        {
            return true;
        }
    }
    return false;
}
}   // namespace ns_Actor_IsInvisible

// @f4 0x140db4ea0
namespace ns_Actor_GetCurrentAmmo {

class TESAmmo;

// An actor's AI state.  src: modding community (Buffout 4 PDB)
class AIProcess {
public:
    // AIProcess::SetCurrentAmmoCount  // src: modding community (Buffout 4 PDB)
    void AIProcess_SetCurrentAmmoCount(BGSEquipIndex equipIndex, uint32_t count);
    // AIProcess::GetCurrentAmmoCount  // src: modding community (Buffout 4 PDB)
    uint32_t AIProcess_GetCurrentAmmoCount(BGSEquipIndex equipIndex);
    // AIProcess::GetAimModel  // src: modding community (Buffout 4 PDB)
    BGSAimModel* AIProcess_GetAimModel(BGSEquipIndex equipIndex);
    // AIProcess::GetCurrentAmmo  // src: modding community (Buffout 4 PDB)
    TESAmmo* GetCurrentAmmo(BGSEquipIndex equipIndex);
};

// src: modding community (Buffout 4 PDB)
class Actor {
public:
    TESAmmo* GetCurrentAmmo(BGSEquipIndex equipIndex);

    uint8_t pad000[0x300];
    AIProcess* currentProcess;  // src: modding community
};

// The ammo for one equip slot (none without AI).  src: modding community (Buffout 4 PDB)
TESAmmo* Actor::GetCurrentAmmo(BGSEquipIndex equipIndex)
{
    if (currentProcess) {
        return currentProcess->GetCurrentAmmo(equipIndex);
    }
    return 0;
}
}   // namespace ns_Actor_GetCurrentAmmo

// @f4 0x140db4ed0
namespace ns_Actor_IsHorse {
// The sub-object's vtable: slot 1 takes the payload and a flag.  src: reasoned name
struct SubVtbl {
    void* m_pad00;                                        // +0x00
    void (*slot1)(void* self, void* pPayload, uint32_t uFlags);  // +0x08
};

// The sub-object at +0x50.  src: reasoned name
struct SubObject {
    SubVtbl* m_pVtable;   // +0x00
};

// The object that owns the sub-object.  src: reasoned name
struct Actor {
    uint8_t m_pad00[0x50];
    SubObject m_kSub50;   // +0x50
    void IsHorse();
};

// The world object returned by the lookup.  src: reasoned name
struct Target {
    uint8_t m_pad000[0x660];
    void* m_pField660;    // +0x660
};

// Looks the world object up.  src: traced callee
extern "C" Target* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance(void* self);

// Forwards the payload to the sub-object's slot.  src: reasoned name
void Actor::IsHorse()
{
    Target* pTarget = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance(this);

    SubObject* pSub = &m_kSub50;
    pSub->m_pVtable->slot1(pSub, pTarget->m_pField660, 0);
}
}   // namespace ns_Actor_IsHorse

// @f4 0x140db4f00
struct FlagData {
    char pad[0x1d8];
    uint32_t flags;
};

struct FlagOwner {
    char pad[0x418];
    FlagData* data;
};

// src: reasoned name (tests flag bit 3 of the owner's data)
bool Actor_QSupportsMountDirectControl(FlagOwner* owner)
{
    bool result = false;
    FlagData* data = owner->data;
    if (data) {
        result = ((data->flags >> 3) & 1) != 0;
    }
    return result;
}

// @f4 0x140db4f20
namespace ns_Actor_QMountCanEnterCombat {
// src: PDB 1.10.155
struct BGSKeyword;

// src: PDB 1.10.155
struct TESRace {
    uint8_t pad[0x1D8];
    uint32_t uiFlags2; // src: PDB 1.10.155
};

// src: PDB 1.10.155
struct IKeywordFormBase {
    virtual void Unk00();
    virtual bool HasKeyword(BGSKeyword* keyword, void* unk); // vfunc at +8
};

// src: PDB 1.10.155
struct Actor {
    uint8_t pad0[0x50];
    IKeywordFormBase keywordFormBase; // 0x50
    uint8_t pad58[0x418 - 0x58];
    TESRace* pRace; // 0x418
    bool QMountCanEnterCombat();
};

// src: PDB 1.10.155
extern "C" BGSKeyword* InteractionUtils_GetPassengerMountKeyword();

// Actor::QMountCanEnterCombat  // src: PDB 1.10.155
bool Actor::QMountCanEnterCombat() {
    BGSKeyword* passengerMountKeyword = InteractionUtils_GetPassengerMountKeyword();
    if (keywordFormBase.HasKeyword(passengerMountKeyword, 0)) {
        return true;
    }

    TESRace* race = pRace;
    if (race != 0) {
        uint8_t flag = (uint8_t)((race->uiFlags2 >> 4) & 1);
        return flag ? true : false;
    }

    return false;
}
}   // namespace ns_Actor_QMountCanEnterCombat

// @f4 0x140db4f80
namespace ns_Actor_IsOnFlyingMount {
class Actor;
struct RefCountSub {
    virtual void Slot0();
    virtual void Destroy();
    volatile long refCount;
};

bool Actor_GetMount(void* object, void** out);

bool Actor_IsOnFlyingMount(void* object)
{
    void* found = 0;
    bool ok = Actor_GetMount(object, &found);

    bool result;
    if (ok) {
        uint32_t value = (*(uint32_t*)((char*)found + 0x130) >> 14) & 7;
        if (value == 0 || value == 5) {
            result = false;
        } else {
            result = true;
        }
    } else {
        result = false;
    }

    if (found) {
        RefCountSub* rc = (RefCountSub*)((char*)found + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1) - 1;
        if ((old & 0x3FF) == 0) {
            rc->Destroy();
        }
    }

    return result;
}
}   // namespace ns_Actor_IsOnFlyingMount

// @f4 0x140db4ff0
namespace ns_Actor_IsBeingRiddenBy {
class Actor;
class ExtraInteraction;

template <class T, class Handle>
class BSPointerHandle;

template <int A, int B>
class BSUntypedPointerHandle
{
public:
	uint32_t iHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
	BSPointerHandle() {}

	Handle handle;
};


extern BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
	static BSPointerHandle<T> CreateHandle(T* apObject);
};

struct IsRiddenByFunctor
{
	BSPointerHandle<Actor>* phactor;
	bool* pbreturn;
};

struct InteractionArray
{
	void* data;
	uint32_t capacity;
	uint32_t size;
};

void BSTArray_ForEach_lambda_8fcb0e5b(InteractionArray* apArray, IsRiddenByFunctor& aFunctor);

class ExtraInteraction
{
public:
	const void* const* vtable;
	BSExtraData* pNext;
	uint64_t unk10;
	InteractionArray Interactions;
};

extern BSSpinLock ExtraInteraction_Lock;

class TESFileArray;
class TESObjectREFR
{
public:
	ExtraInteraction* GetInteractionExtra() const;

	template <class F>
	void ForEachInteraction(F aFunctor) const
	{
		ExtraInteraction* pextra = GetInteractionExtra();
		if (pextra)
		{
			ExtraInteraction_Lock.Lock();
			BSTArray_ForEach_lambda_8fcb0e5b(&pextra->Interactions, aFunctor);
			ExtraInteraction_Lock.Unlock();
		}
	}

	const void* const* vtable;
	TESFileArray* pSourceFiles;
	uint32_t iFormFlags;
	uint32_t iFormID;
	uint16_t sInGameFormFlags;
	uint8_t cFormType;
	uint8_t pad1B;
	uint32_t pad1C;
	const void* const* handleVtable;
	uint32_t uiRefCount;
};

class Actor : public TESObjectREFR
{
public:
	bool IsBeingRidden() const;
	bool IsBeingRiddenBy(Actor* apActor) const;

	uint32_t GetActorStateFlags() const { return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const char*>(this) + 0x134); }
	BSPointerHandle<Actor> GetHandle()
	{
		if ((uiRefCount & 0x3FF) == 0)
			return BSUntypedPointerHandle_21_5_hNull;
		return BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(this);
	}

	bool IsMounted() const { return (GetActorStateFlags() & 0xC0000) == 0x80000; }
};

// src: PC_PDB_2019 0x140db4ff0
bool Actor::IsBeingRiddenBy(Actor* apActor) const
{
	bool breturn = false;
	if (IsBeingRidden() && apActor && apActor->IsMounted())
	{
		BSPointerHandle<Actor> hactor = apActor->GetHandle();
		IsRiddenByFunctor functor = { &hactor, &breturn };
		ForEachInteraction(functor);
	}
	return breturn;
}
}   // namespace ns_Actor_IsBeingRiddenBy

// @f4 0x140db5e40
namespace ns_Actor_MoveMountToMarker {
struct TESObjectREFR;

struct NiPoint3A
{
	char data[0x8];
};

struct TESObjectREFR
{
	char pad00[0xb8];
	unsigned __int64 pParentCell;
	char padc0[0x8];
	float data_Angle_z;
	char padcc[0x4];
	NiPoint3A data_Location;
};

unsigned __int64 TESObjectREFR_GetWorldSpace(TESObjectREFR*);
void Actor_WarpTo(unsigned __int64, void*, float, float, unsigned __int64, unsigned __int64, unsigned char, unsigned char, unsigned char);
void Actor_InitiateDoNothingPackage(unsigned __int64);

void Actor_MoveMountToMarker(unsigned __int64 auiArg0, TESObjectREFR& apArg1)
{
	unsigned __int64 ub82 = apArg1.pParentCell;
	unsigned __int64 worldSpace = TESObjectREFR_GetWorldSpace(&apArg1);
	Actor_WarpTo(auiArg0, &apArg1.data_Location, apArg1.data_Angle_z, 0.0f, ub82, worldSpace, 1, 0, 0);
	Actor_InitiateDoNothingPackage(auiArg0);
}
}   // namespace ns_Actor_MoveMountToMarker

// @f4 0x140db5ec0
namespace ns_Actor_PlaceMountAtClosestMountMarker {
// addr: 0x140db5ec0
// src: reasoned; PC_PDB_2019 0x140db5ec0 (Actor::PlaceMountAtClosestMountMarker, local plocmarker)

struct BSHandleRefObject {
    virtual void V00() throw();
    virtual void DeleteThis() throw();
    volatile long m_uiRefCount;
};

struct TESObjectREFR {
    char pad00[0x20];
    BSHandleRefObject handleRefObject;
    void ReleaseRef() throw() {
        BSHandleRefObject* o = &handleRefObject;
        if ((_InterlockedDecrement(&o->m_uiRefCount) & 0x3ff) == 0)
            o->DeleteThis();
    }
};

struct BSLocation {
    char pad00[0x7c];
    uint32_t hRef;
};

struct NiPointer {
    TESObjectREFR* m_pObject;
    NiPointer() throw() : m_pObject(0) {}
    ~NiPointer() throw() { if (m_pObject) m_pObject->ReleaseRef(); }
};

struct Actor {
    bool Actor_PlaceMountAtClosestMountMarker(Actor* apMount);
};

BSLocation* TESObjectREFR_GetCurrentLocation(void* self) throw();
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const uint32_t* h, TESObjectREFR** out) throw();
void Actor_MoveMountToMarker(void* mount, TESObjectREFR* marker) throw();

bool Actor::Actor_PlaceMountAtClosestMountMarker(Actor* apMount) {
    bool result = false;
    if (apMount) {
        BSLocation* loc = TESObjectREFR_GetCurrentLocation(this);
        if (loc) {
            uint32_t h = loc->hRef;
            TESObjectREFR* plocmarker = 0;
            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&h, &plocmarker);
            NiPointer ref;
            ref.m_pObject = plocmarker;
            if (ref.m_pObject) {
                Actor_MoveMountToMarker(apMount, ref.m_pObject);
                result = true;
            }
        }
    }
    return result;
}
}   // namespace ns_Actor_PlaceMountAtClosestMountMarker

// @f4 0x140db5f60
namespace ns_Actor_UpdateExtraArrows3D {
// Finds the reference's extra data of type 0x98 (ExtraDataList at +0x100, looked up under its lock by
// BaseExtraList_GetExtraData) and, when present, passes the flag on to it (ExtraAttachedArrows3D_Update). Real names unknown.

// src: modding community (BSReadWriteLock)
struct BSReadWriteLock
{
    uint32_t uiWriterThread;   // 00
    uint32_t uiLock;      // 04
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock) throw();   // BSReadWriteLock::LockForWrite
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock) throw();   // BSReadWriteLock::UnlockWrite

// src: modding community (BSAutoWriteLock)
struct LocalBSAutoWriteLock
{
    LocalBSAutoWriteLock(BSReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~LocalBSAutoWriteLock()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }

    BSReadWriteLock* lock;
};

struct BSExtraData
{
    void ExtraAttachedArrows3D_Update(bool flag);
};

// src: modding community (BaseExtraList: the extra data chain)
struct BaseExtraList
{
    BSExtraData* BaseExtraList_GetExtraData(uint8_t type) const throw();   // GetByType

    BSExtraData* pHead;   // 00
};

// src: modding community (ExtraDataList)
struct ExtraDataList
{
    BSExtraData* GetByType(uint8_t type)
    {
        LocalBSAutoWriteLock locker(&ExtraRWLock);
        return list.BaseExtraList_GetExtraData(type);
    }

    void* vtable;                        // 00
    BaseExtraList list;         // 08
    char unk10[0x20 - 0x10];
    BSReadWriteLock ExtraRWLock;       // 20
};

struct Actor
{
    void Actor_UpdateExtraArrows3D(bool flag);

    char unk000[0x100];
    ExtraDataList* extraList;   // 100
};

void Actor::Actor_UpdateExtraArrows3D(bool flag)
{
    BSExtraData* extra = extraList->GetByType(0x98);
    if (extra)
        extra->ExtraAttachedArrows3D_Update(flag);
}
}   // namespace ns_Actor_UpdateExtraArrows3D

// @f4 0x140db6020
namespace ns_Actor_IsUndead {
template <class T>
inline const T& FieldAt(const void* object, size_t offset)
{
    return *reinterpret_cast<const T*>(static_cast<const char*>(object) + offset);
}

class CachedValues
{
public:
    bool Value(unsigned bit) const { return ((FieldAt<uint32_t>(this, 0x28) >> bit) & 1) != 0; }
    bool IsDirty(unsigned bit) const { return ((FieldAt<uint32_t>(this, 0x2c) >> bit) & 1) == 0; }
};

class AIProcess
{
public:
    const CachedValues* Cache() const { return FieldAt<CachedValues*>(this, 0x58); }
};

class Actor
{
public:
    bool IsUndead();
};

// src: PC_PDB_2019 0x140db6020
bool Actor::IsUndead()
{
    const AIProcess* process = FieldAt<AIProcess*>(this, 0x300);
    const CachedValues* cache = process ? process->Cache() : 0;
    bool result = false;
    if (!cache || cache->IsDirty(26)) {
        typedef bool (*ConditionQuery)(const Actor*);
        const ConditionQuery* vtable = FieldAt<const ConditionQuery*>(this, 0);
        const unsigned calculateCachedOwnerIsUndead = 0x8f0 / sizeof(ConditionQuery);
        result = vtable[calculateCachedOwnerIsUndead](this);
    } else {
        result = cache->Value(2);
    }
    return result;
}
}   // namespace ns_Actor_IsUndead

// @f4 0x140db6060
namespace ns_Actor_IsNPC {
template <class T>
inline const T& FieldAt(const void* object, size_t offset)
{
    return *reinterpret_cast<const T*>(static_cast<const char*>(object) + offset);
}

class CachedValues
{
public:
    bool Value(unsigned bit) const { return ((FieldAt<uint32_t>(this, 0x28) >> bit) & 1) != 0; }
    bool IsDirty(unsigned bit) const { return ((FieldAt<uint32_t>(this, 0x2c) >> bit) & 1) == 0; }
};

class AIProcess
{
public:
    const CachedValues* Cache() const { return FieldAt<CachedValues*>(this, 0x58); }
};

class Actor
{
public:
    bool IsNPC();
};

// src: PC_PDB_2019 0x140db6060
bool Actor::IsNPC()
{
    const AIProcess* process = FieldAt<AIProcess*>(this, 0x300);
    const CachedValues* cache = process ? process->Cache() : 0;
    bool result = false;
    if (!cache || cache->IsDirty(25)) {
        typedef bool (*ConditionQuery)(const Actor*);
        const ConditionQuery* vtable = FieldAt<const ConditionQuery*>(this, 0);
        const unsigned calculateOwnerIsNPC = 0x8f8 / sizeof(ConditionQuery);
        result = vtable[calculateOwnerIsNPC](this);
    } else {
        result = cache->Value(1);
    }
    return result;
}
}   // namespace ns_Actor_IsNPC

// @f4 0x140db60a0
namespace ns_Actor_CalculateCachedOwnerIsUndead {
// src: PC_PDB_2019 0x140db60a0

struct TESForm {
    char pad[0x1a];
    uint8_t formType;
};

struct BGSDefaultObjectManager {
    char pad[0x668];
    TESForm* undeadKeyword;
};

struct KeywordHolder {
    virtual void Slot0();
    virtual bool HasKeyword(TESForm* keyword, void* context);
};

struct CachedValues {
    uint32_t pad[10];
    uint32_t uiBooleanValues;
    uint32_t flags2c;
};

struct AIProcess {
    char pad[0x58];
    CachedValues* flags;
    CachedValues* GetFlags() { return flags; }
};

extern "C" BGSDefaultObjectManager& BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();

struct Actor {
    virtual void Slot0();
    char pad08[0x48];
    KeywordHolder keywords;
    char pad58[0x300 - 0x58];
    AIProcess* pCurrentProcess;

    virtual bool CalculateCachedOwnerIsUndead() const;
};

bool Actor::CalculateCachedOwnerIsUndead() const
{
    TESForm* kw = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance().undeadKeyword;
    bool undead = kw && kw->formType == 4 && const_cast<KeywordHolder&>(keywords).HasKeyword(kw, 0);
    CachedValues* flags = pCurrentProcess ? pCurrentProcess->GetFlags() : 0;
    if (flags) {
        if (undead) flags->uiBooleanValues |= 4; else flags->uiBooleanValues &= ~4u;
        flags->flags2c |= 0x4000000;
    }
    return undead;
}
}   // namespace ns_Actor_CalculateCachedOwnerIsUndead

// @f4 0x140db6120
namespace ns_Actor_CalculateCachedOwnerIsNPC {

// The interface a reference carries at +0x50.
struct KeywordHolder
{
	virtual ~KeywordHolder();
	virtual bool HasKeyword(Form* a_keyword, unsigned int a_data);
};

// The scene node whose flag words are changed.
struct CachedValues
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	uint32_t flags28;
	uint32_t flags2C;
};

// What a reference holds once its 3D is loaded.
class MiddleLowProcessData;
class MiddleHighProcessData;
class HighProcessData;
class TESPackage;
class ActorPackageData;
struct AIProcess
{
	MiddleLowProcessData* pMiddleLow;
	MiddleHighProcessData* pMiddleHigh;
	HighProcessData* pHigh;
	void* CurrentPackage_PackageLock;
	TESPackage* CurrentPackage_pPackage;
	ActorPackageData* CurrentPackage_pData;
	void* unk30;
	void* unk38;
	void* unk40;
	void* unk48;
	void* unk50;
	CachedValues* node;

	CachedValues* Get3D() const
	{
		return node;
	}
};

// The settings object whose keyword at +0x670 is tested.
struct Settings
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	void* unk48;
	void* unk50;
	void* unk58;
	void* unk60;
	void* unk68;
	void* unk70;
	void* unk78;
	void* unk80;
	void* unk88;
	void* unk90;
	void* unk98;
	void* unkA0;
	void* unkA8;
	void* unkB0;
	void* unkB8;
	void* unkC0;
	void* unkC8;
	void* unkD0;
	void* unkD8;
	void* unkE0;
	void* unkE8;
	void* unkF0;
	void* unkF8;
	void* unk100;
	void* unk108;
	void* unk110;
	void* unk118;
	void* unk120;
	void* unk128;
	void* unk130;
	void* unk138;
	void* unk140;
	void* unk148;
	void* unk150;
	void* unk158;
	void* unk160;
	void* unk168;
	void* unk170;
	void* unk178;
	void* unk180;
	void* unk188;
	void* unk190;
	void* unk198;
	void* unk1A0;
	void* unk1A8;
	void* unk1B0;
	void* unk1B8;
	void* unk1C0;
	void* unk1C8;
	void* unk1D0;
	void* unk1D8;
	void* unk1E0;
	void* unk1E8;
	void* unk1F0;
	void* unk1F8;
	void* unk200;
	void* unk208;
	void* unk210;
	void* unk218;
	void* unk220;
	void* unk228;
	void* unk230;
	void* unk238;
	void* unk240;
	void* unk248;
	void* unk250;
	void* unk258;
	void* unk260;
	void* unk268;
	void* unk270;
	void* unk278;
	void* unk280;
	void* unk288;
	void* unk290;
	void* unk298;
	void* unk2A0;
	void* unk2A8;
	void* unk2B0;
	void* unk2B8;
	void* unk2C0;
	void* unk2C8;
	void* unk2D0;
	void* unk2D8;
	void* unk2E0;
	void* unk2E8;
	void* unk2F0;
	void* unk2F8;
	void* unk300;
	void* unk308;
	void* unk310;
	void* unk318;
	void* unk320;
	void* unk328;
	void* unk330;
	void* unk338;
	void* unk340;
	void* unk348;
	void* unk350;
	void* unk358;
	void* unk360;
	void* unk368;
	void* unk370;
	void* unk378;
	void* unk380;
	void* unk388;
	void* unk390;
	void* unk398;
	void* unk3A0;
	void* unk3A8;
	void* unk3B0;
	void* unk3B8;
	void* unk3C0;
	void* unk3C8;
	void* unk3D0;
	void* unk3D8;
	void* unk3E0;
	void* unk3E8;
	void* unk3F0;
	void* unk3F8;
	void* unk400;
	void* unk408;
	void* unk410;
	void* unk418;
	void* unk420;
	void* unk428;
	void* unk430;
	void* unk438;
	void* unk440;
	void* unk448;
	void* unk450;
	void* unk458;
	void* unk460;
	void* unk468;
	void* unk470;
	void* unk478;
	void* unk480;
	void* unk488;
	void* unk490;
	void* unk498;
	void* unk4A0;
	void* unk4A8;
	void* unk4B0;
	void* unk4B8;
	void* unk4C0;
	void* unk4C8;
	void* unk4D0;
	void* unk4D8;
	void* unk4E0;
	void* unk4E8;
	void* unk4F0;
	void* unk4F8;
	void* unk500;
	void* unk508;
	void* unk510;
	void* unk518;
	void* unk520;
	void* unk528;
	void* unk530;
	void* unk538;
	void* unk540;
	void* unk548;
	void* unk550;
	void* unk558;
	void* unk560;
	void* unk568;
	void* unk570;
	void* unk578;
	void* unk580;
	void* unk588;
	void* unk590;
	void* unk598;
	void* unk5A0;
	void* unk5A8;
	void* unk5B0;
	void* unk5B8;
	void* unk5C0;
	void* unk5C8;
	void* unk5D0;
	void* unk5D8;
	void* unk5E0;
	void* unk5E8;
	void* unk5F0;
	void* unk5F8;
	void* unk600;
	void* unk608;
	void* unk610;
	void* unk618;
	void* unk620;
	void* unk628;
	void* unk630;
	void* unk638;
	void* unk640;
	void* unk648;
	void* unk650;
	void* unk658;
	void* unk660;
	void* unk668;
	Form* keyword;
};

Settings* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();

class TESFileArray;
class TESObjectCELL;
class TESBoundObject;
class LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;
class TESForm;
class BGSLocation;
struct Actor
{
	void* unk00;
	TESFileArray* SourceFiles;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	void* unk48;
	KeywordHolder keywords;
	void* unk58;
	void* unk60;
	void* unk68;
	void* unk70;
	void* unk78;
	void* unk80;
	void* unk88;
	void* unk90;
	void* unk98;
	void* unkA0;
	void* unkA8;
	void* unkB0;
	TESObjectCELL* pParentCell;
	void* unkC0;
	void* unkC8;
	void* unkD0;
	void* unkD8;
	TESBoundObject* data_pObjectReference;
	void* unkE8;
	LOADED_REF_DATA* pLoadedData;
	BGSInventoryList* pInventoryList;
	ExtraDataList* spExtraList;
	void* unk108;
	void* unk110;
	void* pPostUpdateDispelList;
	void* unk120;
	void* unk128;
	void* unk130;
	void* unk138;
	void* unk140;
	void* unk148;
	void* unk150;
	void* unk158;
	void* unk160;
	void* unk168;
	void* unk170;
	void* unk178;
	void* unk180;
	void* unk188;
	void* unk190;
	void* unk198;
	void* unk1A0;
	void* unk1A8;
	void* unk1B0;
	void* unk1B8;
	void* unk1C0;
	void* unk1C8;
	void* unk1D0;
	void* unk1D8;
	void* unk1E0;
	void* unk1E8;
	void* unk1F0;
	void* unk1F8;
	void* unk200;
	void* unk208;
	void* unk210;
	void* unk218;
	void* unk220;
	void* unk228;
	void* unk230;
	void* unk238;
	void* unk240;
	void* unk248;
	void* unk250;
	void* unk258;
	void* unk260;
	void* unk268;
	void* unk270;
	void* mLock;
	void* pSinksA_pBuffer;
	void* unk288;
	void* unk290;
	void* pPendingRegistersA_pBuffer;
	void* unk2A0;
	void* unk2A8;
	void* pPendingUnregistersA_pBuffer;
	void* unk2B8;
	void* unk2C0;
	void* unk2C8;
	void* unk2D0;
	void* unk2D8;
	void* unk2E0;
	void* unk2E8;
	TESForm* pEditorLocForm;
	BGSLocation* pEditorLocation;
	AIProcess* loadedData;

	bool Actor_CalculateCachedOwnerIsNPC();
};

// Shows or hides the reference's node (bit 1 of its first flag word) according to whether the reference carries the
// keyword the settings name, marks the node's second flag word, and returns whether it carries it.
bool Actor::Actor_CalculateCachedOwnerIsNPC()
{
	Form* keyword = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->keyword;
	bool hasKeyword = keyword && keyword->formType == 4 && keywords.HasKeyword(keyword, 0);
	CachedValues* node = loadedData ? loadedData->Get3D() : 0;
	if (node)
	{
		if (hasKeyword)
			node->flags28 |= 2;
		else
			node->flags28 &= ~2;
		node->flags2C |= 0x2000000;
	}
	return hasKeyword;
}
}   // namespace ns_Actor_CalculateCachedOwnerIsNPC

// @f4 0x140db61a0
namespace ns_Actor_CanUseMount {
struct BSReadWriteLock
{
    void BSReadWriteLock_LockForRead() throw();     // LockForWrite
    void BSReadWriteLock_UnlockRead() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock
{
    explicit BSAutoWriteLock(BSReadWriteLock* lock) throw() : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoWriteLock() throw()
    {
        if (lock)
            lock->BSReadWriteLock_UnlockRead();
    }

    BSReadWriteLock* lock;
};

struct Inner
{
    bool BaseExtraList_HasExtra(uint8_t id) throw();
};

struct ExtraDataList
{
    char pad00[8];
    Inner ExtraData;            // 0x08
    char pad09[0x20 - 0x9];
    BSReadWriteLock ExtraRWLock;   // 0x20
};

class Actor
{
public:
    bool Actor_CanUseMount();

    bool IsFlagged() const { return (uiFlags >> 1) & 1; }

    char pad00[0x100];
    ExtraDataList* spExtraList;             // 0x100
    char pad108[0x43C - 0x108];
    uint32_t uiFlags;                   // 0x43C
};

bool Actor::Actor_CanUseMount()
{
    if (!IsFlagged())
    {
        ExtraDataList* d = spExtraList;
        bool found;
        {
            BSAutoWriteLock guard(&d->ExtraRWLock);
            found = d->ExtraData.BaseExtraList_HasExtra(0xA9);
        }
        if (!found)
            return true;
    }
    return false;
}
}   // namespace ns_Actor_CanUseMount

// @f4 0x140db6210
namespace ns_Actor_CalculateGuard {
class TESFaction;
class BGSDefaultObjectManager { public: char pad[0x58]; void* pGuardObject; };

class Actor {
public:
    virtual void VSlot00();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual void VSlot09();
    virtual void VSlot0a();
    virtual void VSlot0b();
    virtual void VSlot0c();
    virtual void VSlot0d();
    virtual void VSlot0e();
    virtual void VSlot0f();
    virtual void VSlot10();
    virtual void VSlot11();
    virtual void VSlot12();
    virtual void VSlot13();
    virtual void VSlot14();
    virtual void VSlot15();
    virtual void VSlot16();
    virtual void VSlot17();
    virtual void VSlot18();
    virtual void VSlot19();
    virtual void VSlot1a();
    virtual void VSlot1b();
    virtual void VSlot1c();
    virtual void VSlot1d();
    virtual void VSlot1e();
    virtual void VSlot1f();
    virtual void VSlot20();
    virtual void VSlot21();
    virtual void VSlot22();
    virtual void VSlot23();
    virtual void VSlot24();
    virtual void VSlot25();
    virtual void VSlot26();
    virtual void VSlot27();
    virtual void VSlot28();
    virtual void VSlot29();
    virtual void VSlot2a();
    virtual void VSlot2b();
    virtual void VSlot2c();
    virtual void VSlot2d();
    virtual void VSlot2e();
    virtual void VSlot2f();
    virtual void VSlot30();
    virtual void VSlot31();
    virtual void VSlot32();
    virtual void VSlot33();
    virtual void VSlot34();
    virtual void VSlot35();
    virtual void VSlot36();
    virtual void VSlot37();
    virtual void VSlot38();
    virtual void VSlot39();
    virtual void VSlot3a();
    virtual void VSlot3b();
    virtual void VSlot3c();
    virtual void VSlot3d();
    virtual void VSlot3e();
    virtual void VSlot3f();
    virtual void VSlot40();
    virtual void VSlot41();
    virtual void VSlot42();
    virtual void VSlot43();
    virtual void VSlot44();
    virtual void VSlot45();
    virtual void VSlot46();
    virtual void VSlot47();
    virtual void VSlot48();
    virtual void VSlot49();
    virtual void VSlot4a();
    virtual void VSlot4b();
    virtual void VSlot4c();
    virtual void VSlot4d();
    virtual void VSlot4e();
    virtual void VSlot4f();
    virtual void VSlot50();
    virtual void VSlot51();
    virtual void VSlot52();
    virtual void VSlot53();
    virtual void VSlot54();
    virtual void VSlot55();
    virtual void VSlot56();
    virtual void VSlot57();
    virtual void VSlot58();
    virtual void VSlot59();
    virtual void VSlot5a();
    virtual void VSlot5b();
    virtual void VSlot5c();
    virtual void VSlot5d();
    virtual void VSlot5e();
    virtual void VSlot5f();
    virtual void VSlot60();
    virtual void VSlot61();
    virtual void VSlot62();
    virtual void VSlot63();
    virtual void VSlot64();
    virtual void VSlot65();
    virtual void VSlot66();
    virtual void VSlot67();
    virtual void VSlot68();
    virtual void VSlot69();
    virtual void VSlot6a();
    virtual void VSlot6b();
    virtual void VSlot6c();
    virtual void VSlot6d();
    virtual void VSlot6e();
    virtual void VSlot6f();
    virtual void VSlot70();
    virtual void VSlot71();
    virtual void VSlot72();
    virtual void VSlot73();
    virtual void VSlot74();
    virtual void VSlot75();
    virtual void VSlot76();
    virtual void VSlot77();
    virtual void VSlot78();
    virtual void VSlot79();
    virtual void VSlot7a();
    virtual void VSlot7b();
    virtual void VSlot7c();
    virtual void VSlot7d();
    virtual void VSlot7e();
    virtual void VSlot7f();
    virtual void VSlot80();
    virtual void VSlot81();
    virtual void VSlot82();
    virtual void VSlot83();
    virtual void VSlot84();
    virtual void VSlot85();
    virtual void VSlot86();
    virtual void VSlot87();
    virtual void VSlot88();
    virtual void VSlot89();
    virtual void VSlot8a();
    virtual void VSlot8b();
    virtual void VSlot8c();
    virtual void VSlot8d();
    virtual void VSlot8e();
    virtual void VSlot8f();
    virtual void VSlot90();
    virtual void VSlot91();
    virtual void VSlot92();
    virtual void VSlot93();
    virtual void VSlot94();
    virtual void VSlot95();
    virtual void VSlot96();
    virtual void VSlot97();
    virtual void VSlot98();
    virtual void VSlot99();
    virtual void VSlot9a();
    virtual void VSlot9b();
    virtual void VSlot9c();
    virtual void VSlot9d();
    virtual void VSlot9e();
    virtual void VSlot9f();
    virtual void VSlota0();
    virtual void VSlota1();
    virtual void VSlota2();
    virtual void VSlota3();
    virtual void VSlota4();
    virtual void VSlota5();
    virtual void VSlota6();
    virtual void VSlota7();
    virtual void VSlota8();
    virtual void VSlota9();
    virtual void VSlotaa();
    virtual void VSlotab();
    virtual void VSlotac();
    virtual void VSlotad();
    virtual void VSlotae();
    virtual void VSlotaf();
    virtual void VSlotb0();
    virtual void VSlotb1();
    virtual void VSlotb2();
    virtual void VSlotb3();
    virtual void VSlotb4();
    virtual void VSlotb5();
    virtual void VSlotb6();
    virtual void VSlotb7();
    virtual void VSlotb8();
    virtual void VSlotb9();
    virtual void VSlotba();
    virtual void VSlotbb();
    virtual void VSlotbc();
    virtual void VSlotbd();
    virtual void VSlotbe();
    virtual void VSlotbf();
    virtual void VSlotc0();
    virtual void VSlotc1();
    virtual void VSlotc2();
    virtual void VSlotc3();
    virtual void VSlotc4();
    virtual void VSlotc5();
    virtual void VSlotc6();
    virtual void VSlotc7();
    virtual void VSlotc8();
    virtual void VSlotc9();
    virtual void VSlotca();
    virtual void VSlotcb();
    virtual void VSlotcc();
    virtual void VSlotcd();
    virtual void VSlotce();
    virtual void VSlotcf();
    virtual void VSlotd0();
    virtual void VSlotd1();
    virtual void VSlotd2();
    virtual void VSlotd3();
    virtual void VSlotd4();
    virtual void VSlotd5();
    virtual void VSlotd6();
    virtual void VSlotd7();
    virtual void VSlotd8();
    virtual void VSlotd9();
    virtual void VSlotda();
    virtual void VSlotdb();
    virtual void VSlotdc();
    virtual void VSlotdd();
    virtual void VSlotde();
    virtual void VSlotdf();
    virtual void VSlote0();
    virtual void VSlote1();
    virtual void VSlote2();
    virtual void VSlote3();
    virtual void VSlote4();
    virtual void VSlote5();
    virtual void VSlote6();
    virtual void VSlote7();
    virtual void VSlote8();
    virtual void VSlote9();
    virtual void VSlotea();
    virtual void VSloteb();
    virtual void VSlotec();
    virtual void VSloted();
    virtual void VSlotee();
    virtual void VSlotef();
    virtual void VSlotf0();
    virtual void VSlotf1();
    virtual void VSlotf2();
    virtual void VSlotf3();
    virtual void VSlotf4();
    virtual void VSlotf5();
    virtual void VSlotf6();
    virtual void VSlotf7();
    virtual void VSlotf8();
    virtual void VSlotf9();
    virtual void VSlotfa();
    virtual void VSlotfb();
    virtual void VSlotfc();
    virtual void VSlotfd();
    virtual void VSlotfe();
    virtual void VSlotff();
    virtual void VSlot100();
    virtual void VSlot101();
    virtual void VSlot102();
    virtual void VSlot103();
    virtual void VSlot104();
    virtual void VSlot105();
    virtual void VSlot106();
    virtual void VSlot107();
    virtual void VSlot108();
    virtual void VSlot109();
    virtual bool VSlotGuard(void* apObject);   // vtable +0x850
    char pad[0x2d0 - 8];
    uint32_t m_uFlags;
    TESFaction* GetCrimeTrackingFaction() const;
    void CalculateGuard();
};

// src: PC_PDB_2019 0x140db6210
void Actor::CalculateGuard() {
    TESFaction* faction = GetCrimeTrackingFaction();
    BGSDefaultObjectManager& mgr = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance();
    if (mgr.pGuardObject && VSlotGuard(mgr.pGuardObject) && faction) {
        m_uFlags |= 0x40000000;
    }
}
}   // namespace ns_Actor_CalculateGuard

// @f4 0x140db6270
namespace ns_Actor_CalculateMount {
// The checked interface's vtable; the check is the second slot.
// src: reasoned name
struct CheckVtable {
    void* pad00;                                            // +0x00
    bool (*check)(void* self, void* value, uint32_t flags);  // +0x08
};

// The checker subobject embedded at +0x50.  src: reasoned name
struct Checker {
    CheckVtable* vtable;  // +0x00 (object-relative)
};

// The object that provides the value.  src: reasoned name
struct ValueSource {
    char pad00[0xb88];  // +0x000
    void* value;        // +0xb88
};

// The object being checked.  src: reasoned name
struct CheckedObject {
    char pad00[0x50];   // +0x000
    Checker checker;    // +0x050
    char pad58[0x3e4];  // +0x058
    uint32_t flags43c;  // +0x43c
};

// Returns the process-wide value source.  src: reasoned name
extern "C" void* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();

// Returns the process-wide fallback value.  src: reasoned name
extern "C" void* InteractionUtils_GetPassengerMountKeyword();

// Updates the "checking" flag from the two checks.  src: reasoned name
void RefreshCheckedState(CheckedObject* self)
{
    ValueSource* source = (ValueSource*)BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
    Checker* checker = &self->checker;

    bool checked = checker->vtable->check(checker, source->value, 0);
    if (!checked) {
        void* fallback = InteractionUtils_GetPassengerMountKeyword();
        checked = checker->vtable->check(checker, fallback, 0);
    }

    if (checked) {
        self->flags43c |= 2;
        return;
    }

    self->flags43c &= ~2U;
}
}   // namespace ns_Actor_CalculateMount

// @f4 0x140db6790
namespace ns_Actor_NotifyActorLoaded {
class Actor;
struct Type;

class Actor
{

public:
	virtual void V0();
	virtual void GetFormComponentType();
	virtual void InitializeDataComponent();
	virtual void ClearDataComponent();
	virtual void InitComponent();
	virtual void V5();
	virtual void V6();
	virtual void InitializeData();
	virtual void ClearData();
	virtual void Load();
	virtual void LoadPartial();
	virtual void LoadEdit();
	virtual void CreateDuplicateForm();
	virtual void AddChange();
	virtual void RemoveChange();
	virtual void FindInFileFast();
	virtual void CheckSaveGame();
	virtual void SaveGame();
	virtual void LoadGame();
	virtual void InitLoadGame();
	virtual void FinishLoadGame();
	virtual void Revert();
	virtual void InitItemImpl();
	virtual void GetRevertFile();
	virtual void GetDescriptionOwnerFile();
	virtual void GetSavedFormType();
	virtual void GetFormDetailedString();
	virtual void GetKnown();
	virtual void GetRandomAnim();
	virtual void GetPlayable();
	virtual void IsHeadingMarker();
	virtual void IsHeadtrackMarker();
	virtual void GetDangerous();
	virtual void QHasCurrents();
	virtual void GetObstacle();
	virtual void QIsLODLandObject();
	virtual void GetOnLocalMap();
	virtual void GetMustUpdate();
	virtual void SetOnLocalMap();
	virtual void GetIgnoredBySandbox();
	virtual void SetDelete();
	virtual void SetAltered();
	virtual void SaveObjectBound();
	virtual void LoadObjectBound();
	virtual void SavePreviewTransform();
	virtual void LoadPreviewTransform();
	virtual void IsBoundObject();
	virtual void IsObject();
	virtual void IsMagicItem();
	virtual void IsWater();
	virtual void V50();
	virtual void V51();
	virtual void GetRefCount();
	virtual void GetTextForParsedSubTag();
	virtual void Copy();
	virtual void BelongsInGroup();
	virtual void CreateGroupData();
	virtual void GetFormEditorIDLength();
	virtual void GetFormEditorID();
	virtual void SetFormEditorID();
	virtual void IsParentForm();
	virtual void IsParentFormTree();
	virtual void IsFormTypeChild();
	virtual void LoopingActivate();
	virtual void Activate();
	virtual void SetFormID();
	virtual void GetObjectTypeName();
	virtual void QAvailableInGame();
	virtual void GetObjectTemplate();
	virtual void GetPreviewTransform();
	virtual void GetSoundTagComponent();
	virtual void GetFilledSlots();
	virtual void GetFilledSlotsImpl();
	virtual void GetDesirability();
	virtual void Predestroy();
	virtual void PreModelLoaderQueueing();
	virtual void V76();
	virtual void V77();
	virtual void IsTalking();
	virtual void ForceEditorLocation();
	virtual void Update3DPosition();
	virtual void UpdateSoundCallBack();
	virtual void SetDialoguewithPlayer();
	virtual void AddDynamicIdleCRC();
	virtual void GetPreviousDynamicIdleCRCS();
	virtual void GetFullLODRef();
	virtual void SetFullLODRef();
	virtual void GetSequencer();
	virtual void QCanUpdateSync();
	virtual void GetAllowPromoteToPersistent();
	virtual void DoesFloat();
	virtual void CheckForCurrentAliasPackage();
	virtual void GetCurrentScene();
	virtual void SetCurrentScene();
	virtual void UpdateInDialogue();
	virtual void GetExclusiveBranch();
	virtual void SetExclusiveBranch();
	virtual void StopCurrentDialogue();
	virtual void FadeCurrentDialogue();
	virtual void PauseCurrentDialogue();
	virtual void ResumeCurrentDialogue();
	virtual void SetActorCause();
	virtual void GetActorCause();
	virtual void GetActorWidthOrRefDiameter();
	virtual void GetActorHeightOrRefBound();
	virtual void GetStartingAngle();
	virtual void GetStartingLocation();
	virtual void SetStartingPosition();
	virtual void UpdateRefLight();
	virtual void RemoveItem();
	virtual void AddWornOutfitImpl();
	virtual void AddWornItem();
	virtual void V112();
	virtual void V113();
	virtual void SetEquipStateLocked();
	virtual void SendContainerChangedEvent();
	virtual void UnequipArmorFromSlot();
	virtual void RemoveAllObjectsWorn();
	virtual void PostRemoveWornObject();
	virtual void Set3DUpdateFlag();
	virtual void ClearAll3DUpdateFlags();
	virtual void AdjustItemWeight();
	virtual void AddObjecttoContainer();
	virtual void GetLookingAtLocation();
	virtual void GetMagicCaster();
	virtual void GetMagicTarget();
	virtual void IsChild();
	virtual void GetTemplateActorBase();
	virtual void SetTemplateActorBase();
	virtual void GetFaceNodeSkinned();
	virtual void GetFaceNode();
	virtual void ClampToGround();
	virtual void DetachHavok();
	virtual void InitHavok();
	virtual void Load3D();
	virtual void Release3DRelatedData();
	virtual void Set3D();
	virtual void ShouldBackgroundClone();
	virtual void IsReadyForAttach();
	virtual void V139();
	virtual unsigned __int64 V140();
	char pad08[0x2f8];
	unsigned __int64 pCurrentProcess;
public:
    void NotifyActorLoaded(unsigned __int64 auiArg1);
};

struct Type
{
	char pad00[0x360];
	unsigned int u360;
};

extern Type* pSaveLoadGame;
void AIProcess_UpdateDetection_AIProcess_High_2(unsigned __int64, Actor*, unsigned __int64);

void Actor::NotifyActorLoaded(unsigned __int64 auiArg1)
{
	if (pCurrentProcess)
	{
	unsigned __int64 r0 = V140();
	if (r0)
	{
	if (!((unsigned char)(pSaveLoadGame->u360 >> 1) & 1))
	{
	AIProcess_UpdateDetection_AIProcess_High_2(pCurrentProcess, this, auiArg1);
	}
	}
	}
}
}   // namespace ns_Actor_NotifyActorLoaded

// @f4 0x140db67f0
namespace ns_Actor_InitValues {
void TESNPC_InitValues(char*, uint32_t);
void Actor_ClearCachedActorValues(char*, uint32_t);
void Actor_ClearBaseSkillsAndAttributes(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void Actor_InitValues(char* self)
{
    char* value1 = *reinterpret_cast<char**>((self + 0xE0));
    TESNPC_InitValues(value1, 0);
    Actor_ClearCachedActorValues(self, 0);
    Actor_ClearBaseSkillsAndAttributes(self);
}
}   // namespace ns_Actor_InitValues

// @f4 0x140db6ba0
namespace ns_Actor_SwitchRace {
struct Actor;
struct Object2;
struct TESRace;
struct Object4;
struct AIProcess;
struct Object6;

struct TESRace
{
    void* m0;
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
    virtual unsigned char vf7(TESRace*);
};

struct Object6
{
    uint8_t pad0[0xd10];
    TESRace* md10;
};

struct Actor
{
    virtual void vf0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf5();
    virtual void vf6();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void vf50();
    virtual void vf51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void vf76();
    virtual void vf77();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void vf112();
    virtual void vf113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void vf139();
    virtual void vf140();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void vf161();
    virtual void vf162();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void vf179();
    virtual void vf180();
    virtual void vf181();
    virtual void vf182();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual unsigned char IsDead(int);
    virtual void ProcessInWater();
    virtual void ApplyCurrent();
    virtual void GetDecalGroup();
    virtual void InitDefaultWornImpl();
    virtual void HasKeywordHelper();
    virtual void PlayPickUpSound();
    virtual void GetHeading();
    virtual void SetAvoidanceDisabled();
    virtual void DrawWeaponMagicHands();
    virtual void SetPosition();
    virtual void KillDying();
    virtual void Resurrect();
    virtual void PutActorInChairBedQuick();
    virtual void PutActorOnMountQuick();
    virtual void Update();
    virtual void UpdateNoAI();
    virtual void UpdateMotionDrivenState();
    virtual void UpdateCharacterControllerSimulationSettings();
    virtual void PotentiallyFixRagdollState();
    virtual void UpdateNonRenderSafe();
    virtual void ShouldHandleEquipNow();
    virtual void SetCrimeGoldValue();
    virtual void ModCrimeGoldValue();
    virtual void RemoveCrimeGoldValue();
    virtual void GetCrimeGoldValue();
    virtual void GoToPrison();
    virtual void ServePrisonTime();
    virtual void PayFine();
    virtual void GetCurrentEyeLevel();
    virtual void SetInDialoguewithPlayer();
    virtual void GetCannibal();
    virtual void SetCannibal();
    virtual void GetVampireFeed();
    virtual void SetVampireFeed();
    virtual void InitiateVampireFeedPackage();
    virtual void InitiateCannibalPackage();
    virtual void GetEyeHeading();
    virtual void GetEyeAngles();
    virtual void GetEyeVector();
    virtual void SetRefraction();
    virtual void GetAcrobatics();
    virtual void Get3DUpdateFlag();
    virtual void DropObject();
    virtual void PickUpObject();
    virtual void AttachArrow();
    virtual void DetachArrow();
    virtual void ReloadWeapon();
    virtual void UseAmmo();
    virtual void CalculateCachedOwnerIsInCombatantFaction();
    virtual void GetCombatGroup();
    virtual void SetCombatGroup();
    virtual void CheckValidTarget();
    virtual void InitiateDialogue();
    virtual void EndDialogue();
    virtual void SetUpTalkingActivatorActor();
    virtual void InitiateFlee();
    virtual void InitiateGetUpPackage();
    virtual void PutCreatedPackage();
    virtual void UpdateAlpha();
    virtual void SetAlpha();
    virtual void GetAlpha();
    virtual void IsInCombat();
    virtual void UpdateCombat();
    virtual void StopCombat();
    uint8_t pad8[0xd8];
    Object2* data_pObjectReference;
    uint8_t pade8[0x218];
    AIProcess* pCurrentProcess;
    uint8_t pad308[0x110];
    TESRace* pRace;
    uint8_t pad420[0x68];
    unsigned char m488;
    void SwitchRace(TESRace* apRace, bool abTemporary, bool abCastPermanentMagic);
};

struct Object2
{
    uint8_t pad0[0x1b0];
    Object4 m1b0;
    TESRace* m1b8;
    uint8_t pad1c0[0xa8];
    TESRace* m268;
};

class MiddleLowProcessData;
struct AIProcess
{
    MiddleLowProcessData* pMiddleLow;
};

extern "C"
{
    extern void* pPlayer_2;
    extern void* TESObjectREFR_pPlayerRefr;
    void Actor_UnloadRaceData(Actor*);
    void Actor_CastPermanentMagic(Actor*, bool, bool);
    void Actor_UpdateMagic(Actor*, float);
    void Actor_DispelPermanentMagic(Actor*, bool, bool, bool, bool, bool);
    void ActorState_Revert(void*, void*);
    void AIProcess_Set3DUpdateFlag(AIProcess*, int);
    void Actor_ResetDerivedActorValues(Actor*);
    void Actor_InitValues(Actor*);
    void Actor_StopInteractingQuick(Actor*, bool, bool, bool);
    unsigned char AIProcess_GetKillQueued(void*);
}

void Actor::SwitchRace(TESRace* apRace, bool abTemporary, bool abCastPermanentMagic)
{
    if (apRace != pRace)
    {
        if (IsDead(0) == 0)
        {
            if (!(pCurrentProcess != 0 && AIProcess_GetKillQueued(pCurrentProcess) != 0))
            {
                if (pRace != 0)
                {
                    Actor_DispelPermanentMagic(this, 0, 1, 0, 0, 0);
                }
                Object2* pRaceData = data_pObjectReference;
                m488 |= 1;
                if (pRaceData->m1b0.vf7(apRace) != 0)
                {
                    AIProcess_Set3DUpdateFlag(pCurrentProcess, 0x24);
                    ActorState_Revert((uint8_t*)this + 0x128, 0);
                    if (this == (Actor*)TESObjectREFR_pPlayerRefr)
                    {
                        if (apRace == ((Object6*)pPlayer_2)->md10)
                        {
                            Actor_UnloadRaceData(this);
                        }
                    }
                    else if (apRace == pRaceData->m268)
                    {
                        Actor_UnloadRaceData(this);
                    }
                    Actor_StopInteractingQuick(this, 1, 1, 1);
                    StopCombat();
                }
                pRace = pRaceData->m1b8;
                if (pRace != 0)
                {
                    Actor_ResetDerivedActorValues(this);
                }
                if (abTemporary == 0)
                {
                    Actor_InitValues(this);
                }
                if (pRace != 0 && abCastPermanentMagic != 0)
                {
                    Actor_CastPermanentMagic(this, 0, 0);
                }
                Actor_UpdateMagic(this, 0.0f);
            }
        }
    }
}
}   // namespace ns_Actor_SwitchRace

// @f4 0x140db6d20
namespace ns_Actor_SetHasChargenSkeleton {
class Actor;
extern "C" void AIProcess_Set3DUpdateFlag(void* self, int32_t id);

extern "C" void Actor_SetHasChargenSkeleton(Actor* self, bool enable, bool notify)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self);
    uint32_t flags = *reinterpret_cast<uint32_t*>(base + 0x440);
    uint8_t current = static_cast<uint8_t>((flags >> 5) & 1);
    if (enable == current) {
        return;
    }
    if (enable != 0) {
        flags |= 0x20U;
    } else {
        flags &= 0xFFFFFFDFU;
    }
    *reinterpret_cast<uint32_t*>(base + 0x440) = flags;
    if (notify == 0) {
        return;
    }
    void* target = *reinterpret_cast<void**>(base + 0x300);
    if (target == nullptr) {
        return;
    }
    AIProcess_Set3DUpdateFlag(target, 0x37);
}
}   // namespace ns_Actor_SetHasChargenSkeleton

// @f4 0x140db6d70
namespace ns_Actor_IsAimModifierActive {
// The animation graph interface.  src: modding community (IAnimationGraphManagerHolder)
class IAnimationGraphManagerHolder {
public:
    virtual void Unk00();
    virtual void NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl();
    virtual void GetAnimationGraphManagerImpl();
    virtual void SetAnimationGraphManagerImpl();
    virtual void PopulateGraphNodesToTarget();
    virtual void ConstructAnimationGraph();
    virtual void InitializeAnimationGraphVariables();
    virtual void SetupAnimEventSinks();
    virtual void DoFailedToLoadGraph();
    virtual void CreateAnimationChannels();
    virtual void PostCreateAnimationGraphManager();
    virtual void PostChangeAnimationManager();
    virtual void ShouldUpdateAnimation();
    virtual void GetGraphVariableCacheSize();
    virtual void Unk10();
    virtual bool GetGraphVariableBool(uint32_t variable, bool& value);
};

class Actor {
public:
    bool Actor_IsAimModifierActive();

    uint8_t unk00[0x48];
    IAnimationGraphManagerHolder graph;
};

// Whether both graph variables 0x1f and 0x20 are set.
bool Actor::Actor_IsAimModifierActive() {
    bool first = false;
    bool second = true;
    graph.GetGraphVariableBool(0x1f, first);
    graph.GetGraphVariableBool(0x20, second);
    return first && second;
}
}   // namespace ns_Actor_IsAimModifierActive

// @f4 0x140db71e0
namespace ns_Actor_GetAimVector {
// src: PC_PDB_2019 0x140db71e0
// Actor::GetAimVector: the direction the actor aims in, from the player's look angles, the animation graph's aim
// angles (turned into world space by the actor's orientation), or the actor's own pitch and heading.


class NiMatrix3
{
public:
    float entry[3][4];
};

// Row vector times matrix.
inline NiPoint3 operator*(const NiPoint3& pt, const NiMatrix3& mat)
{
    NiPoint3 result;
    result.x = pt.x * mat.entry[0][0] + pt.y * mat.entry[1][0] + pt.z * mat.entry[2][0];
    result.y = pt.x * mat.entry[0][1] + pt.y * mat.entry[1][1] + pt.z * mat.entry[2][1];
    result.z = pt.x * mat.entry[0][2] + pt.y * mat.entry[1][2] + pt.z * mat.entry[2][2];
    return result;
}

class CombatUtilities
{
public:
    static NiPoint3& CalculateHeadingVector(float afPitch, float afHeading, NiPoint3& arVector);
};

class IAnimationGraphManagerHolder
{
public:
    virtual void Slot0();
    virtual void NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl();
    virtual void GetAnimationGraphManagerImpl();
    virtual void SetAnimationGraphManagerImpl();
    virtual void PopulateGraphNodesToTarget();
    virtual void ConstructAnimationGraph();
    virtual void InitializeAnimationGraphVariables();
    virtual void SetupAnimEventSinks();
    virtual void DoFailedToLoadGraph();
    virtual void CreateAnimationChannels();
    virtual void PostCreateAnimationGraphManager();
    virtual void PostChangeAnimationManager();
    virtual void ShouldUpdateAnimation();
    virtual void GetGraphVariableCacheSize();
    virtual bool GetGraphVariableImplFloat(unsigned int auiVariable, float& arValue) const;
};

enum
{
    AnimationGraphVariable_AimPitch = 0x16,
    AnimationGraphVariable_AimHeading = 0x17
};

class TESObjectREFR
{
public:
    virtual void Slot0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Slot5();
    virtual void Slot6();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Slot50();
    virtual void Slot51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void Slot76();
    virtual void Slot77();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void Slot112();
    virtual void Slot113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void Slot139();
    virtual void Slot140();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void Slot161();
    virtual void Slot162();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void Slot179();
    virtual void Slot180();
    virtual void Slot181();
    virtual void Slot182();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual void IsDead();
    virtual void ProcessInWater();
    virtual void ApplyCurrent();
    virtual void GetDecalGroup();
    virtual void InitDefaultWornImpl();
    virtual void HasKeywordHelper();
    virtual void Slot198();
    virtual float GetAimPitch() const;

    NiMatrix3& GetOrientation(NiMatrix3& arOrientation) const;

    void* formFields[8];                                  // +0x08
    IAnimationGraphManagerHolder animationGraphHolder;    // +0x48
};

class Actor : public TESObjectREFR
{
public:
    float GetLooking() const;
    void GetAimVector(NiPoint3& arAimVector) const;
};

class PlayerControls
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void Slot68();
    virtual void Slot69();
    virtual void Slot70();
    virtual void Slot71();
    virtual void Slot72();
    virtual void Slot73();
    virtual void Slot74();
    virtual void Slot75();
    virtual void Slot76();
    virtual void Slot77();
    virtual void Slot78();
    virtual void Slot79();
    virtual void Slot80();
    virtual void Slot81();
    virtual void Slot82();
    virtual void Slot83();
    virtual void Slot84();
    virtual void Slot85();
    virtual void Slot86();
    virtual void Slot87();
    virtual void Slot88();
    virtual void Slot89();
    virtual void Slot90();
    virtual void Slot91();
    virtual void Slot92();
    virtual void Slot93();
    virtual void Slot94();
    virtual void Slot95();
    virtual void Slot96();
    virtual void Slot97();
    virtual void Slot98();
    virtual void Slot99();
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
    virtual void Slot104();
    virtual void Slot105();
    virtual void Slot106();
    virtual void Slot107();
    virtual void Slot108();
    virtual void Slot109();
    virtual void Slot110();
    virtual void Slot111();
    virtual void Slot112();
    virtual void Slot113();
    virtual void Slot114();
    virtual void Slot115();
    virtual void Slot116();
    virtual void Slot117();
    virtual void Slot118();
    virtual void Slot119();
    virtual void Slot120();
    virtual void Slot121();
    virtual void Slot122();
    virtual void Slot123();
    virtual void Slot124();
    virtual void Slot125();
    virtual void Slot126();
    virtual void Slot127();
    virtual void Slot128();
    virtual void Slot129();
    virtual void Slot130();
    virtual void Slot131();
    virtual void Slot132();
    virtual void Slot133();
    virtual void Slot134();
    virtual void Slot135();
    virtual void Slot136();
    virtual void Slot137();
    virtual void Slot138();
    virtual void Slot139();
    virtual void Slot140();
    virtual void Slot141();
    virtual bool IsFreeLooking();
};

// The player character, and the object that knows whether the player's view is detached from the aim.
extern Actor* TESObjectREFR_pPlayerRefr;
extern PlayerControls* pPlayer_2;

void Actor::GetAimVector(NiPoint3& arAimVector) const
{
    float faimLooking = 0.0f;
    float faimHeading = 0.0f;
    if (this == TESObjectREFR_pPlayerRefr && !pPlayer_2->IsFreeLooking())
    {
        faimLooking = 0.0f;
        faimHeading = GetLooking();
    }
    else if (animationGraphHolder.GetGraphVariableImplFloat(AnimationGraphVariable_AimPitch, faimLooking) &&
             animationGraphHolder.GetGraphVariableImplFloat(AnimationGraphVariable_AimHeading, faimHeading))
    {
        faimLooking = -faimLooking;
        faimHeading = -faimHeading;
    }
    else
    {
        CombatUtilities::CalculateHeadingVector(GetAimPitch(), GetLooking(), arAimVector);
        return;
    }

    CombatUtilities::CalculateHeadingVector(faimLooking, faimHeading, arAimVector);
    NiMatrix3 actorOrientation;
    arAimVector = arAimVector * GetOrientation(actorOrientation);
}
}   // namespace ns_Actor_GetAimVector

// @f4 0x140db7530
namespace ns_Actor_GetActualAimHeading {
struct SubObject_140db7530;

struct ResultObject_140db7530
{
    uint8_t unk00[0x70];
    uint8_t unk70[8];
};

struct Actor
{
    virtual void unk000(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent();
    virtual void InitComponent(); virtual void unk028(); virtual void unk030(); virtual void InitializeData();
    virtual void ClearData(); virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit();
    virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast();
    virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
    virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile(); virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown();
    virtual void GetRandomAnim(); virtual void GetPlayable(); virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker();
    virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject();
    virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound();
    virtual void SavePreviewTransform(); virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject();
    virtual void IsMagicItem(); virtual void IsWater(); virtual void unk190(); virtual void unk198();
    virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy(); virtual void BelongsInGroup();
    virtual void CreateGroupData(); virtual void GetFormEditorIDLength(); virtual void GetFormEditorID(); virtual void SetFormEditorID();
    virtual void IsParentForm(); virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate();
    virtual void Activate(); virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame();
    virtual void GetObjectTemplate(); virtual void GetPreviewTransform(); virtual void GetSoundTagComponent(); virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl(); virtual void GetDesirability(); virtual void Predestroy(); virtual void PreModelLoaderQueueing();
    virtual void unk260(); virtual void unk268(); virtual void IsTalking(); virtual void ForceEditorLocation();
    virtual void Update3DPosition(); virtual void UpdateSoundCallBack(); virtual void SetDialoguewithPlayer(); virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS(); virtual void GetFullLODRef(); virtual void SetFullLODRef(); virtual void GetSequencer();
    virtual void QCanUpdateSync(); virtual void GetAllowPromoteToPersistent(); virtual void DoesFloat(); virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene(); virtual void SetCurrentScene(); virtual void UpdateInDialogue(); virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch(); virtual void StopCurrentDialogue(); virtual void FadeCurrentDialogue(); virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue(); virtual void SetActorCause(); virtual void GetActorCause(); virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound(); virtual void GetStartingAngle(); virtual void GetStartingLocation(); virtual void SetStartingPosition();
    virtual void UpdateRefLight(); virtual void RemoveItem(); virtual void AddWornOutfitImpl(); virtual void AddWornItem();
    virtual void unk380(); virtual void unk388(); virtual void SetEquipStateLocked(); virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot(); virtual void RemoveAllObjectsWorn(); virtual void PostRemoveWornObject(); virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags(); virtual void AdjustItemWeight(); virtual void AddObjecttoContainer(); virtual void GetLookingAtLocation();
    virtual void GetMagicCaster(); virtual void GetMagicTarget(); virtual void IsChild(); virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase(); virtual void GetFaceNodeSkinned(); virtual void GetFaceNode(); virtual void ClampToGround();
    virtual void DetachHavok(); virtual void InitHavok(); virtual void Load3D(); virtual void Release3DRelatedData();
    virtual void Set3D(); virtual void ShouldBackgroundClone(); virtual void IsReadyForAttach(); virtual void unk458();
    virtual void unk460(); virtual void GetFullyLoaded3D(); virtual void Is3rdPersonVisible(); virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel(); virtual void GetVisualsRace(); virtual void GetPhysicsTransform(); virtual void GetBoundMin();
    virtual void GetBoundMax(); virtual void GetBehaviorRootNameOverrides(); virtual void GetBehaviorRootNameReplacement(); virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized(); virtual void InitNonNPCAnimation(); virtual void CheckAndFixSkinAndBoneOrder(); virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading(); virtual void ShouldSaveAnimationOnSaving(); virtual void ShouldPerformRevert(); virtual void UpdateAnimation();
    virtual void CollectPickNodes(); virtual void unk508();
    virtual void* unk510();

    uint8_t unk08[0x2f8];
    SubObject_140db7530* pCurrentProcess;
    float GetActualAimHeading();
};

void Actor_GetRangedWeaponEquipIndex(Actor* object, uint32_t* index);
ResultObject_140db7530* AIProcess_GetWeaponBone(SubObject_140db7530* sub, Actor* object, void* context, uint32_t index);
void NiMatrix3_ToEulerAnglesZXY(void* target, float* out, float* inOutA, float* inOutB);
float Actor_GetAimHeading(Actor* object);

float Actor::GetActualAimHeading()
{
    float out48 = 0.0f;
    float out40 = 0.0f;
    uint32_t index;

    Actor_GetRangedWeaponEquipIndex(this, &index);
    if (index == UINT32_MAX)
        goto fail;

    SubObject_140db7530* sub = pCurrentProcess;
    void* context = unk510();
    ResultObject_140db7530* result = AIProcess_GetWeaponBone(sub, this, context, index);
    if (!result)
        goto fail;

    NiMatrix3_ToEulerAnglesZXY(&result->unk70, &out48, &out40, &out40);
    return out48;

fail:
    return Actor_GetAimHeading(this);
}
}   // namespace ns_Actor_GetActualAimHeading

// @f4 0x140db75d0
namespace ns_Actor_GetActualAimLooking {
// src: PDB 1.10.155
class BipedAnim;
struct BSTSmartPointerIntrusiveRefCount {};
class Actor;
struct AIProcess;
class BGSEquipIndex;
class NiNode;

template <class T, class U>
class BSTSmartPointer
{
};


class NiNode
{
public:
    char pad[0x70];
    NiMatrix3 rotation;
};

class BGSEquipIndex
{
public:
    int m_index;
    BGSEquipIndex() : m_index(0) {}
};

class Actor
{
public:
    virtual void v000(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent();
    virtual void InitComponent(); virtual void v005(); virtual void v006(); virtual void InitializeData();
    virtual void ClearData(); virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit();
    virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast();
    virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
    virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile(); virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown();
    virtual void GetRandomAnim(); virtual void GetPlayable(); virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker();
    virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject();
    virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound();
    virtual void SavePreviewTransform(); virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject();
    virtual void IsMagicItem(); virtual void IsWater(); virtual void v050(); virtual void v051();
    virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy(); virtual void BelongsInGroup();
    virtual void CreateGroupData(); virtual void GetFormEditorIDLength(); virtual void GetFormEditorID(); virtual void SetFormEditorID();
    virtual void IsParentForm(); virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate();
    virtual void Activate(); virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame();
    virtual void GetObjectTemplate(); virtual void GetPreviewTransform(); virtual void GetSoundTagComponent(); virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl(); virtual void GetDesirability(); virtual void Predestroy(); virtual void PreModelLoaderQueueing();
    virtual void v076(); virtual void v077(); virtual void IsTalking(); virtual void ForceEditorLocation();
    virtual void Update3DPosition(); virtual void UpdateSoundCallBack(); virtual void SetDialoguewithPlayer(); virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS(); virtual void GetFullLODRef(); virtual void SetFullLODRef(); virtual void GetSequencer();
    virtual void QCanUpdateSync(); virtual void GetAllowPromoteToPersistent(); virtual void DoesFloat(); virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene(); virtual void SetCurrentScene(); virtual void UpdateInDialogue(); virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch(); virtual void StopCurrentDialogue(); virtual void FadeCurrentDialogue(); virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue(); virtual void SetActorCause(); virtual void GetActorCause(); virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound(); virtual void GetStartingAngle(); virtual void GetStartingLocation(); virtual void SetStartingPosition();
    virtual void UpdateRefLight(); virtual void RemoveItem(); virtual void AddWornOutfitImpl(); virtual void AddWornItem();
    virtual void v112(); virtual void v113(); virtual void SetEquipStateLocked(); virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot(); virtual void RemoveAllObjectsWorn(); virtual void PostRemoveWornObject(); virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags(); virtual void AdjustItemWeight(); virtual void AddObjecttoContainer(); virtual void GetLookingAtLocation();
    virtual void GetMagicCaster(); virtual void GetMagicTarget(); virtual void IsChild(); virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase(); virtual void GetFaceNodeSkinned(); virtual void GetFaceNode(); virtual void ClampToGround();
    virtual void DetachHavok(); virtual void InitHavok(); virtual void Load3D(); virtual void Release3DRelatedData();
    virtual void Set3D(); virtual void ShouldBackgroundClone(); virtual void IsReadyForAttach(); virtual void v139();
    virtual void v140(); virtual void GetFullyLoaded3D(); virtual void Is3rdPersonVisible(); virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel(); virtual void GetVisualsRace(); virtual void GetPhysicsTransform(); virtual void GetBoundMin();
    virtual void GetBoundMax(); virtual void GetBehaviorRootNameOverrides(); virtual void GetBehaviorRootNameReplacement(); virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized(); virtual void InitNonNPCAnimation(); virtual void CheckAndFixSkinAndBoneOrder(); virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading(); virtual void ShouldSaveAnimationOnSaving(); virtual void ShouldPerformRevert(); virtual void UpdateAnimation();
    virtual void CollectPickNodes(); virtual void v161();
    virtual BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>* GetBiped() const;

    char pad[0x300 - 8];
    AIProcess* m_aiProcess;

    BGSEquipIndex GetRangedWeaponEquipIndex() const;
    float GetAimLooking() const;
    float GetActualAimLooking() const;
};

struct AIProcess
{
public:
    NiNode* GetWeaponBone(const Actor&, const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>&, BGSEquipIndex);
};

float Actor::GetActualAimLooking() const
{
    float angle1 = 0.0f;
    float angle0 = 0.0f;
    BGSEquipIndex equipIndex = GetRangedWeaponEquipIndex();
    if (equipIndex.m_index != -1)
    {
        AIProcess* aiProcess = m_aiProcess;
        BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>* biped = GetBiped();
        NiNode* bone = aiProcess->GetWeaponBone(*this, *biped, equipIndex);
        if (bone)
        {
            bone->rotation.ToEulerAnglesZXY(angle0, angle1, angle0);
            return angle1;
        }
    }
    return GetAimLooking();
}
}   // namespace ns_Actor_GetActualAimLooking

// @f4 0x140db7670
namespace ns_Actor_SetMaximumAimHeadingAngles {
struct Actor;

struct Member48_Object
{
	char data[0x8];
};

struct Actor
{
	char pad00[0x48];
	Member48_Object k48;
    void SetMaximumAimHeadingAngles(float afArg1, float afArg2);
};

extern char FixedStrings_strAimHeadingMaxLeft[];
extern char FixedStrings_strAimHeadingMaxRight[];
void IAnimationGraphManagerHolder_SetGraphVariable_float(void*, void*, float);

void Actor::SetMaximumAimHeadingAngles(float afArg1, float afArg2)
{
	IAnimationGraphManagerHolder_SetGraphVariable_float(&k48, FixedStrings_strAimHeadingMaxLeft, afArg1);
	IAnimationGraphManagerHolder_SetGraphVariable_float(&k48, FixedStrings_strAimHeadingMaxRight, afArg2);
}
}   // namespace ns_Actor_SetMaximumAimHeadingAngles

// @f4 0x140db76c0
namespace ns_Actor_GetMaximumAimHeadingAngles {
// Degrees to radians.
extern const float DEG_TO_RAD_Actor;

// Graph variable indices the head tracking code reads.
enum
{
	GRAPH_VAR_HEADING_MAX_LEFT = 0x1D,
	GRAPH_VAR_HEADING_MAX_RIGHT = 0x1E,
	GRAPH_VAR_IS_WANTING_LEFT = 0x1F,
	GRAPH_VAR_IS_WANTING_RIGHT = 0x20
};

// The animation graph holder an object reference embeds: only the graph
// variable accessors this function can reach are declared, in the order the
// interface declares them.
class IAnimationGraphManagerHolder
{
public:
	virtual ~IAnimationGraphManagerHolder();
	virtual bool NotifyAnimationGraphImpl(const void* apEventName);
	virtual void EventSuccessfullyProcessed();
	virtual void ModifyInitialAnimationStateImpl(const bool abState);
	virtual bool GetAnimationGraphManagerImpl(void* apAnimGraphManager) const;
	virtual bool SetAnimationGraphManagerImpl(const void* apAnimGraphManager);
	virtual bool PopulateGraphNodesToTarget(void* apNodesToAnimate) const;
	virtual bool ConstructAnimationGraph(void* apAnimGraph);
	virtual bool InitializeAnimationGraphVariables(const void* apAnimGraph) const;
	virtual bool SetupAnimEventSinks(const void* apAnimGraph);
	virtual void DoFailedToLoadGraph() const;
	virtual bool CreateAnimationChannels(void* apChannels);
	virtual void PostCreateAnimationGraphManager(void* apAnimGraphManager);
	virtual void PostChangeAnimationManager(const void* apNewAnimGraphManager, const void* apOldAnimGraphManager);
	virtual bool ShouldUpdateAnimation();
	virtual unsigned int GetGraphVariableCacheSize() const;
	virtual bool GetGraphVariableImpl(unsigned int auiGraphVariableID, int& aiValue) const;
	virtual bool GetGraphVariableImpl(unsigned int auiGraphVariableID, bool& abValue) const;
	virtual bool GetGraphVariableImpl(unsigned int auiGraphVariableID, float& arfValue) const;
};

class TESObjectREFR
{
private:
	char m_pad008[0x48 - 0x08];

public:
	virtual ~TESObjectREFR();

	IAnimationGraphManagerHolder unk048;
};

class Actor : public TESObjectREFR
{
public:
	// Reads the largest left and right aim heading angles the animation graph
	// allows, converted from degrees to radians.
	// src: PC_PDB_2019 0x140db76c0
	bool GetMaximumAimHeadingAngles(float& arfHeadingMaxLeft, float& arfHeadingMaxRight) const;
};

bool Actor::GetMaximumAimHeadingAngles(float& arfHeadingMaxLeft, float& arfHeadingMaxRight) const
{
	bool bWantsLeft = false;
	bool bWantsRight = true;

	unk048.GetGraphVariableImpl(GRAPH_VAR_IS_WANTING_LEFT, bWantsLeft);
	unk048.GetGraphVariableImpl(GRAPH_VAR_IS_WANTING_RIGHT, bWantsRight);

	bool bResult = false;
	if (bWantsLeft && bWantsRight
		&& unk048.GetGraphVariableImpl(GRAPH_VAR_HEADING_MAX_LEFT, arfHeadingMaxLeft)
		&& unk048.GetGraphVariableImpl(GRAPH_VAR_HEADING_MAX_RIGHT, arfHeadingMaxRight))
	{
		const float fDegreesToRadians = DEG_TO_RAD_Actor;
		arfHeadingMaxLeft *= fDegreesToRadians;
		arfHeadingMaxRight *= fDegreesToRadians;
		bResult = true;
	}
	else
	{
		arfHeadingMaxRight = 0.0f;
		arfHeadingMaxLeft = 0.0f;
	}

	return bResult;
}
}   // namespace ns_Actor_GetMaximumAimHeadingAngles

// @f4 0x140db77a0
namespace ns_Actor_GetMaximumAimLookingAngles {
// src: PC_PDB_2019 0x140db77a0 (Game/AI/Actor.cpp)
// Actor::GetMaximumAimLookingAngles: when the animation graph allows aim looking, reads the maximum down/up looking
// angles (degrees) from the graph and converts them to radians; otherwise zeroes both and returns false.

extern const float DEG_1_Actor;          // DEG_1 (one degree in radians)
extern BSFixedString FixedStrings_strAimLookingMaxDown;        // graph variable: maximum looking angle down
extern BSFixedString FixedStrings_strAimLookingMaxUp;        // graph variable: maximum looking angle up


struct BSActiveGraphIfInactiveEvent;
struct BGSInventoryListEvent;

// src: PC_PDB_2019 (IAnimationGraphManagerHolder; slots 17 and 19 read cached bool / named float graph variables)
class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual void NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl();
    virtual void GetAnimationGraphManagerImpl();
    virtual void SetAnimationGraphManagerImpl();
    virtual void PopulateGraphNodesToTarget();
    virtual void ConstructAnimationGraph();
    virtual void InitializeAnimationGraphVariables();
    virtual void SetupAnimEventSinks();
    virtual void DoFailedToLoadGraph();
    virtual void CreateAnimationChannels();
    virtual void PostCreateAnimationGraphManager();
    virtual void PostChangeAnimationManager();
    virtual void ShouldUpdateAnimation();
    virtual void GetGraphVariableCacheSize();
    virtual void Unk16();
    virtual bool GetGraphVariableCacheBool(uint32_t auiIndex, bool& arbValue) const;          // 17
    virtual void Unk18();
    virtual bool GetGraphVariableFloat(const BSFixedString& arName, float& arfValue) const;   // 19
};

// src: PC_PDB_2019 (TESObjectREFR, the bases up to the animation graph holder at +0x48)
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent>,
                      public IAnimationGraphManagerHolder
{
};

// src: PC_PDB_2019 (Actor)
class Actor : public TESObjectREFR
{
public:
    bool GetMaximumAimLookingAngles(float& arfLookingMaxDown, float& arfLookingMaxUp) const;
};

// src: PC_PDB_2019 0x140db77a0
bool Actor::GetMaximumAimLookingAngles(float& arfLookingMaxDown, float& arfLookingMaxUp) const
{
    bool bAimLookingAllowed = false;
    bool bAimLookingActive = true;
    GetGraphVariableCacheBool(31, bAimLookingAllowed);
    GetGraphVariableCacheBool(32, bAimLookingActive);
    bool bResult = false;
    if (bAimLookingAllowed && bAimLookingActive
        && GetGraphVariableFloat(FixedStrings_strAimLookingMaxDown, arfLookingMaxDown)
        && GetGraphVariableFloat(FixedStrings_strAimLookingMaxUp, arfLookingMaxUp))
    {
        const float fDegToRad = DEG_1_Actor;
        arfLookingMaxDown *= fDegToRad;
        arfLookingMaxUp *= fDegToRad;
        bResult = true;
    }
    else
    {
        arfLookingMaxDown = arfLookingMaxUp = 0.0f;
    }
    return bResult;
}
}   // namespace ns_Actor_GetMaximumAimLookingAngles

// @f4 0x140db7880
namespace ns_Actor_GetMaximumAimAngles {
extern const BSFixedString FixedStrings_strAimLookingMaxDown;  // AimPitchMaxDown
extern const BSFixedString FixedStrings_strAimLookingMaxUp;  // AimPitchMaxUp
extern const float DEG_TO_RAD_Actor;  // Degrees to radians

class IAnimationGraphManagerHolder {
public:
    enum CachedVariable : unsigned {
        kAimYawMaxLeft = 0x1D,
        kAimYawMaxRight,
        kAimActive,
        kAimLimitsEnabled
    };

    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(const BSFixedString& event);
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl();
    virtual void GetAnimationGraphManagerImpl();
    virtual void SetAnimationGraphManagerImpl();
    virtual void PopulateGraphNodesToTarget();
    virtual void ConstructAnimationGraph();
    virtual void InitializeAnimationGraphVariables();
    virtual void SetupAnimEventSinks();
    virtual void DoFailedToLoadGraph();
    virtual void CreateAnimationChannels();
    virtual void PostCreateAnimationGraphManager();
    virtual void PostChangeAnimationManager();
    virtual void ShouldUpdateAnimation();
    virtual void GetGraphVariableCacheSize();
    virtual bool GetGraphVariable(CachedVariable variable, int& value) const;
    virtual bool GetGraphVariable(CachedVariable variable, bool& value) const;
    virtual bool GetGraphVariable(CachedVariable variable, float& value) const;
    virtual bool GetGraphVariableImpl(const BSFixedString& variable, float& value) const;
};

class TESObjectREFRPrimaryBases {
protected:
    uint8_t layout[0x40];
public:
    virtual ~TESObjectREFRPrimaryBases();
};

class TESObjectREFR : public TESObjectREFRPrimaryBases, public IAnimationGraphManagerHolder {};

class Actor : public TESObjectREFR {
public:
    bool GetMaximumAimAngles(float& yawLeft, float& yawRight, float& pitchDown, float& pitchUp) const;
};

// src: PC_PDB_2019 0x140db7880
bool Actor::GetMaximumAimAngles(float& yawLeft, float& yawRight, float& pitchDown, float& pitchUp) const {
    bool aimActive = false;
    bool limitsEnabled = true;
    GetGraphVariable(kAimActive, aimActive);
    GetGraphVariable(kAimLimitsEnabled, limitsEnabled);
    bool valid = false;
    if (aimActive && limitsEnabled && GetGraphVariable(kAimYawMaxLeft, yawLeft) &&
        GetGraphVariable(kAimYawMaxRight, yawRight) && GetGraphVariableImpl(FixedStrings_strAimLookingMaxDown, pitchDown) &&
        GetGraphVariableImpl(FixedStrings_strAimLookingMaxUp, pitchUp)) {
        const float degreesToRadians = DEG_TO_RAD_Actor;
        yawLeft = degreesToRadians * yawLeft;
        yawRight = degreesToRadians * yawRight;
        pitchDown = degreesToRadians * pitchDown;
        pitchUp = degreesToRadians * pitchUp;
        valid = true;
    } else {
        yawLeft = yawRight = pitchDown = pitchUp = 0.0f;
    }
    return valid;
}
}   // namespace ns_Actor_GetMaximumAimAngles

// @f4 0x140db79c0
extern "C" {
    bool AIProcess_GetFreezeGraphLocomotionChannel(void* param_rcx);
}

bool Actor_GetFreezeGraphLocomotionChannel(void* self)
{

    void* ptr = *(void* *)&((fields::Actor *)self)->pCurrentProcess;

    if (ptr != nullptr)
    {
        if (AIProcess_GetFreezeGraphLocomotionChannel(ptr))
        {
            return true;
        }
    }

    return false;
}

// @f4 0x140db79f0
namespace ns_Actor_FreezeGraphLocomotionChannel {
struct Part;

// An object holding an optional part at +0x300.  src: reasoned name
struct Actor {
    char unknown000[0x300];
    Part* pCurrentProcess;
    void FreezeGraphLocomotionChannel();
};

void AIProcess_FreezeGraphLocomotionChannel(Part* part);

// Passes the part on when there is one.
void Actor::FreezeGraphLocomotionChannel()
{
    if (pCurrentProcess)
        AIProcess_FreezeGraphLocomotionChannel(pCurrentProcess);
}
}   // namespace ns_Actor_FreezeGraphLocomotionChannel

// @f4 0x140db7a10
namespace ns_Actor_GetFreezeGraphLocomotionEvents {
class Actor;
extern "C" {
    bool AIProcess_GetFreezeGraphLocomotionEvents(void* param_rcx);
}

bool Actor_GetFreezeGraphLocomotionEvents(const Actor* self)
{

    void* ptr = *(void* *)&((fields::Actor *)self)->pCurrentProcess;

    if (ptr != nullptr)
    {
        if (AIProcess_GetFreezeGraphLocomotionEvents(ptr))
        {
            return true;
        }
    }

    return false;
}
}   // namespace ns_Actor_GetFreezeGraphLocomotionEvents

// @f4 0x140db7a60
namespace ns_Actor_ResetTweenerReferenceFrame {
class Actor;
extern "C" void* IMovementSetTweener_TypeString;

struct VTable_140db7a60 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

extern "C" void Actor_ResetTweenerReferenceFrame(Actor* self)
{
    void* obj = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x318);
    if (obj == nullptr) {
        return;
    }
    VTable_140db7a60* vt = *reinterpret_cast<VTable_140db7a60**>(obj);
    typedef void* (*GetFunc)(void*, void*);
    void* result = reinterpret_cast<GetFunc>(vt->unk18)(obj, &IMovementSetTweener_TypeString);
    if (result == nullptr) {
        return;
    }
    VTable_140db7a60* rvt = *reinterpret_cast<VTable_140db7a60**>(result);
    reinterpret_cast<void (*)(void*)>(rvt->unk10)(result);
}
}   // namespace ns_Actor_ResetTweenerReferenceFrame

// @f4 0x140db7aa0
namespace ns_Actor_InitTweeningCorrection {
// src: PC_PDB_2019 0x140db7aa0

struct RefObj {
    virtual ~RefObj() {}
    virtual void Slot1() {}
    virtual void Slot2() {}
    virtual void Release() {}
};

struct MovementControllerNPC {
    virtual ~MovementControllerNPC() {}
    virtual void RegisterInterface() {}
    virtual void Slot2() {}
    virtual RefObj* QueryTarget(const void* typeId);
    long refCount;
};

extern char IMovementSetTweener_TypeString;

template <class T>
struct SmartPtr {
    T* ptr;
    SmartPtr(const SmartPtr& rhs) : ptr(rhs.ptr) {
        if (rhs.ptr) _InterlockedIncrement(&rhs.ptr->refCount);
    }
};

class Actor {
public:
    char pad_0000[0x318];
    SmartPtr<MovementControllerNPC> spMovementController;
    void InitTweeningCorrection();
};

void Actor::InitTweeningCorrection() {
    SmartPtr<MovementControllerNPC> controller(spMovementController);
    if (controller.ptr) {
        RefObj* r = controller.ptr->QueryTarget(&IMovementSetTweener_TypeString);
        if (r) r->Release();
        if (_InterlockedDecrement(&controller.ptr->refCount) == 0) delete controller.ptr;
    }
}
}   // namespace ns_Actor_InitTweeningCorrection

// @f4 0x140db7b00
namespace ns_Actor_IsTweenerActive {
struct Actor;
struct MovementControllerNPC;
struct Object3;

struct Actor
{
    uint8_t pad0[0x318];
    MovementControllerNPC* spMovementController;
    uint8_t IsTweenerActive();
};

struct MovementControllerNPC
{
    virtual void vf0(int);
    virtual void RegisterInterface();
    virtual void vf2();
    virtual Object3* vf3(void*);
    int uiRefCount;
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual uint8_t vf5();
};

extern unsigned char IMovementQueryTweener_TypeString[];

uint8_t Actor::IsTweenerActive()
{
    uint8_t value8 = 0;
    if (spMovementController != 0)
    {
        MovementControllerNPC* value = spMovementController;
        _InterlockedIncrement((long*)&value->uiRefCount);
        if (value != 0)
        {
            Object3* result = value->vf3(IMovementQueryTweener_TypeString);
            if (result != 0)
            {
                value8 = result->vf5();
            }
            if (_InterlockedDecrement((long*)&value->uiRefCount) == 0)
            {
                value->vf0(1);
            }
        }
    }
    return value8;
}
}   // namespace ns_Actor_IsTweenerActive

// @f4 0x140db7b70
namespace ns_Actor_GetTweenerTimeRemaining {
struct MovementControllerNPC;
struct Object3;

struct Actor
{
    uint8_t pad318[0x318];
    MovementControllerNPC* spMovementController; // +0x318
    float GetTweenerTimeRemaining();
};

struct MovementControllerNPC
{
    virtual void vf0(int);
    virtual void RegisterInterface();
    virtual void vf2();
    virtual Object3* vf3(void*);
    int uiRefCount; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual float vf6();
};

extern unsigned char IMovementQueryTweener_TypeString[];

float Actor::GetTweenerTimeRemaining()
{
    float result = 0.0f;
    if (spMovementController != 0)
    {
        MovementControllerNPC* value = spMovementController;
        _InterlockedIncrement((long*)&value->uiRefCount);
        if (value != 0)
        {
            Object3* obj3 = value->vf3(IMovementQueryTweener_TypeString);
            if (obj3 != 0)
            {
                result = obj3->vf6();
            }
            if (_InterlockedDecrement((long*)&value->uiRefCount) == 0)
            {
                value->vf0(1);
            }
        }
    }
    return result;
}
}   // namespace ns_Actor_GetTweenerTimeRemaining

// @f4 0x140db7d90
namespace ns_Actor_ReDressIfNeeded {
extern "C" void AIProcess_Set3DUpdateFlag(void* object, uint32_t mode);

// The settings object hung off +0x300.
// src: reasoned name
struct DoorSettings {
    char pad0[0xdf];
    uint8_t level;  // +0xdf
};

// The owner of the settings object.
// src: reasoned name
struct DoorOwner {
    char pad0[0x300];
    DoorSettings* settings;  // +0x300
};

// Chooses the door mode when the settings allow it.
// src: reasoned name
void SetDoorMode(DoorOwner* self, bool open)
{
    DoorSettings* settings = self->settings;
    if (settings != NULL && settings->level <= 1) {
        uint32_t mode = open ? 0x241 : 0x41;
        AIProcess_Set3DUpdateFlag(settings, mode);
    }
}
}   // namespace ns_Actor_ReDressIfNeeded

// @f4 0x140db7fa0
namespace ns_Actor_ComputeCurrentMovementType {
char* Actor_GetMovementType();
uint8_t TESRace_GetMovementTypeDataForMovementType(char*, char*, char*);
void Actor_ModifyMovementTypeBasedOnCurrentState(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool Actor_ComputeCurrentMovementType(char* self, char* arRetMovementTypeData)
{
    char* result1 = Actor_GetMovementType();
    if (result1 != 0) {
        char* value2 = *reinterpret_cast<char**>((self + 0x418));
        if (value2 != 0) {
            uint8_t result3 = TESRace_GetMovementTypeDataForMovementType(value2, result1, arRetMovementTypeData);
            if (result3 != 0) {
                Actor_ModifyMovementTypeBasedOnCurrentState(self, arRetMovementTypeData);
                return true;
            }
            return false;
        }
    }
    return false;
}
}   // namespace ns_Actor_ComputeCurrentMovementType

// @f4 0x140db8000
namespace ns_Actor_ComputeCurrentMaxSpeeds {
extern float real_3dcccccd;


struct Params {
    BSFixedString text;
    uint8_t data[0x70];
    float minValue;
    float maxValue;
};

class TESRace;
struct Actor {
    uint8_t unk000[0x418];
    TESRace* pRace;
    bool ComputeCurrentMaxSpeeds(void* out);
};

void BSFixedString_ctor(BSFixedString* text);
void* Actor_GetMovementType(Actor* self);
bool TESRace_GetMovementTypeDataForMovementType(void* source, void* ptr, Params* params);
void Actor_ModifyMovementTypeBasedOnCurrentState(Actor* self, Params* params);
void BSFixedString_dtor(BSFixedString* text);
void memcpy_2(void* dst, const void* src, unsigned long long n);

// src: PC_PDB_2019 0x140db8000
bool Actor::ComputeCurrentMaxSpeeds(void* out)
{
    Params params;
    BSFixedString_ctor(&params.text);
    uint32_t* words = (uint32_t*)params.data;
    for (int i = 0; i < 0x1c; ++i)
        words[i] = 0;
    params.minValue = 0.0f;
    params.maxValue = real_3dcccccd;

    bool result;
    void* ptr = Actor_GetMovementType(this);
    if (ptr != 0 && pRace != 0 && TESRace_GetMovementTypeDataForMovementType(pRace, ptr, &params)) {
        Actor_ModifyMovementTypeBasedOnCurrentState(this, &params);
        result = true;
        memcpy_2(out, params.data, 0x70);
    } else {
        result = false;
    }
    BSFixedString_dtor(&params.text);
    return result;
}
}   // namespace ns_Actor_ComputeCurrentMaxSpeeds

// @f4 0x140db8230
namespace ns_Actor_SetFlyState {
// Sets the 3-bit state kept in bits 14-16 of the flags at +0x130 and runs the
// enter/leave side effects for the change.

struct StateNode
{
    uint32_t unk00;
    uint32_t unk04;
    uint64_t unk08;
    uint32_t flags;              // +0x10
};

struct TESRace
{
    uint64_t unk00[59];
    uint32_t flags;              // +0x1d8
};

struct NiPoint3
{
    float x;
    float y;
    float z;
};

struct StateSource
{
    virtual void Unk00();
    virtual bool Contains(void* key, uint32_t mode);
};

struct StateTarget
{
    uint64_t unk00[102];
    uint32_t unk330;
    float    value;              // +0x334
};

struct StateBase
{
    virtual void Unk00();
    uint32_t lowFlags : 14;      // +0x08
    uint32_t state : 3;
    uint32_t highFlags : 15;
    uint32_t unk0c;

    uint32_t GetState() const { return state; }
    void SetState(uint32_t value) { state = value; }
    bool IsActive() const
    {
        uint32_t s = GetState();
        return s != 0 && s != 5;
    }
};

class StateFront
{
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31();
    virtual void V32(); virtual void V33();
    virtual bool CanRevive();    // +0x110

    uint64_t    unk08[9];
    StateSource source;          // +0x50
    uint64_t    unk58[12];
    StateNode*  node;            // +0xb8
    uint64_t    unkc0;
    float       height;          // +0xc8
    uint32_t    unkcc;
    uint64_t    unkd0[11];
};

class AIProcess;
class Actor : public StateFront, public StateBase
{
public:
    bool Actor_SetFlyState(uint32_t state);

    uint64_t    unk138[57];
    AIProcess*       pCurrentProcess;         // +0x300
    uint64_t    unk308[34];
    TESRace*  race;            // +0x418
};

void  Actor_SetFlying(Actor* actor, bool active);
void* TESObjectREFR_GetWorldSpace(Actor* actor);
void  TESWorldSpace_RemoveFromSky(void* owner, Actor* actor);
void  TESWorldSpace_AddToSky(void* owner, Actor* actor);
void  TESObjectREFR_ForEachInteraction_lambda_b23d0e6b(Actor* actor, void** owner);
void  TESObjectREFR_ForEachInteraction_lambda_f2f103e8(Actor* actor, void** owner);
StateTarget* AIProcess_GetCharController(void* process);
void  TESObjectREFR_SetAngleOnReference(Actor* actor, NiPoint3* point);
void  Actor_StartDeferredKill(Actor* actor, bool flag);
void  Actor_EndDeferredKill(Actor* actor, bool flag);
void* InteractionUtils_GetCutNavmeshWhenLandedKeyword();
void  NavMeshObstacleManager_AddObstacleForReference(void* manager, Actor* actor);
void  NavMeshObstacleManager_RemoveObstacleForReference(void* manager, Actor* actor);
void  TESForm_SetObstacle(Actor* actor, bool flag);
extern void* BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager;

bool Actor::Actor_SetFlyState(uint32_t newState)
{
    uint32_t old = GetState();
    if (newState != old) {
        SetState(newState);
        Actor_SetFlying(this, IsActive());

        void* owner = TESObjectREFR_GetWorldSpace(this);
        if (owner) {
            StateNode* n = node;
            bool marked = n ? (bool)((n->flags >> 13) & 1) : false;
            if (state == 0) {
                if (marked) {
                    TESWorldSpace_RemoveFromSky(owner, this);
                    TESObjectREFR_ForEachInteraction_lambda_b23d0e6b(this, &owner);
                }
            } else if (!marked) {
                TESWorldSpace_AddToSky(owner, this);
                TESObjectREFR_ForEachInteraction_lambda_f2f103e8(this, &owner);
            }
        }

        if (state == 1 && pCurrentProcess) {
            StateTarget* target = AIProcess_GetCharController(pCurrentProcess);
            if (target) {
                NiPoint3 point;
                point.x = target->value;
                point.y = 0.0f;
                point.z = height;
                TESObjectREFR_SetAngleOnReference(this, &point);
            }
        }

        if (race && (bool)((race->flags >> 13) & 1)) {
            bool wasSet = old != 0;
            bool isSet = newState != 0;
            if (isSet && !wasSet)
                Actor_StartDeferredKill(this, false);
            else if (!isSet && wasSet && old != 4)
                Actor_EndDeferredKill(this, false);
        }

        if (newState == 0 && source.Contains(InteractionUtils_GetCutNavmeshWhenLandedKeyword(), 0)) {
            NavMeshObstacleManager_AddObstacleForReference(BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager, this);
            TESForm_SetObstacle(this, true);
        } else if (old == 0 && source.Contains(InteractionUtils_GetCutNavmeshWhenLandedKeyword(), 0) && CanRevive()) {
            NavMeshObstacleManager_RemoveObstacleForReference(BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager, this);
            TESForm_SetObstacle(this, false);
        }
    }
    return true;
}
}   // namespace ns_Actor_SetFlyState

// @f4 0x140db8440
extern "C" {
    extern uint8_t FixedStrings_strWantSprint;
    extern void IAnimationGraphManagerHolder_SetGraphVariable_bool(void* rcx, void* rdx, uint32_t r8, uint64_t r9);
}

extern "C" void Actor_SetWantSprinting(void* rcx, uint8_t rdx_in, uint32_t r8_in, uint64_t r9_in) {
    uint32_t r8_val = static_cast<uint32_t>(rdx_in);
    void* rdx_target = (void*)&FixedStrings_strWantSprint;
    void* rcx_target = (void*)((uint8_t*)rcx + 0x48);

    IAnimationGraphManagerHolder_SetGraphVariable_bool(rcx_target, rdx_target, r8_val, r9_in);
}

// @f4 0x140db8460
namespace ns_Actor_GetWantSprinting {
class SubObject
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090(int count, int* result);
};

struct Actor
{
    uint8_t unknown000[0x48];
    SubObject unknown048;
    bool GetWantSprinting();
};

bool Actor::GetWantSprinting()
{
    int result = 0;
    unknown048.unknown090(14, &result);
    return result > 0;
}
}   // namespace ns_Actor_GetWantSprinting

// @f4 0x140db84a0
namespace ns_Actor_SetWantCasting {
class BSFixedString
{
public:
    BSFixedString(const char* text) throw();
    uint64_t data;
};

extern BSFixedString strbWantCastLeft;
extern BSFixedString strbWantCastRight;
extern BSFixedString strbWantCastVoice;
extern uint32_t S37_Actor;
extern "C" void atexit_Actor_SetWantCasting_strbWantCastLeft();
extern "C" void atexit_Actor_SetWantCasting_strbWantCastRight();
extern "C" void atexit_Actor_SetWantCasting_strbWantCastVoice();
extern "C" int atexit(void (*func)()) throw();
extern void IAnimationGraphManagerHolder_SetGraphVariable_bool(void* target, BSFixedString* name, unsigned int value) throw();

class Actor
{
public:
    bool SetWantCasting(unsigned int aeHand, bool abTF) throw();
    uint8_t state[0x48];
};

// src: PC_PDB_2019 0x140db84a0
bool Actor::SetWantCasting(unsigned int aeHand, bool abTF) throw()
{
    unsigned int hand = 1u << aeHand;
    hand &= 7u;
    if (hand <= 0)
        return true;

    uint32_t flags = S37_Actor;
    if ((flags & 1u) == 0)
    {
        S37_Actor = flags | 1u;
        new (&strbWantCastLeft) BSFixedString("bWantCastLeft");
        atexit(atexit_Actor_SetWantCasting_strbWantCastLeft);
        flags = S37_Actor;
    }
    if ((flags & 2u) == 0)
    {
        S37_Actor = flags | 2u;
        new (&strbWantCastRight) BSFixedString("bWantCastRight");
        atexit(atexit_Actor_SetWantCasting_strbWantCastRight);
        flags = S37_Actor;
    }
    if ((flags & 4u) == 0)
    {
        S37_Actor = flags | 4u;
        new (&strbWantCastVoice) BSFixedString("bWantCastVoice");
        atexit(atexit_Actor_SetWantCasting_strbWantCastVoice);
    }

    void* base = (uint8_t*)this + 0x48;
    unsigned int value = (unsigned int)abTF;
    if (hand == 1)
        IAnimationGraphManagerHolder_SetGraphVariable_bool(base, &strbWantCastLeft, value);
    else if (hand == 2)
        IAnimationGraphManagerHolder_SetGraphVariable_bool(base, &strbWantCastRight, value);
    else
        IAnimationGraphManagerHolder_SetGraphVariable_bool(base, &strbWantCastVoice, value);
    return true;
}
}   // namespace ns_Actor_SetWantCasting

// @f4 0x140db86a0
namespace ns_Actor_GetBlocking {
// src: reasoned name (asks the object embedded at offset 0x48, through its virtual slot 17, for item 0xC and
// returns the bool it writes back, false if it writes nothing).
bool Actor_GetBlocking(void* object)
{
    void* member = static_cast<char*>(object) + 0x48;
    bool result = 0;
    typedef void (*Fn)(void*, uint32_t, bool*);
    (*reinterpret_cast<Fn**>(member))[17](member, 0xC, &result);
    return result;
}
}   // namespace ns_Actor_GetBlocking

// @f4 0x140db86e0
namespace ns_Actor_GetMoving {
template <class T>
inline const T& FieldAt(const void* object, size_t offset)
{
    return *reinterpret_cast<const T*>(static_cast<const char*>(object) + offset);
}


class IMovementControllerRegisterInterface
{
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual bool RegisterInterface(const BSFixedString&, IMovementInterface*) = 0;
    virtual IMovementInterface* GetInterface(const BSFixedString&) = 0;
    virtual const IMovementInterface* GetInterface(const BSFixedString&) const = 0;
    virtual void UnregisterInterface(const BSFixedString&) = 0;
};

class MovementControllerAI : public IMovementControllerRegisterInterface {};
class MovementControllerNPC : public MovementControllerAI {};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> class BSTSmartPointer
{
public:
    T* get() const { return pointer; }
private:
    T* pointer;
};

class IMovementQueryDeltas : public IMovementInterface
{
public:
    virtual float GetTranslationSpeed() const = 0;
};

// The static initializer constructs this key from "IMovementQueryDeltas".
extern "C" BSFixedString IMovementQueryDeltas_TypeString;

class Actor
{
public:
    bool GetMoving() const;
private:
    const IMovementQueryDeltas* MovementDeltas() const
    {
        typedef BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount> ControllerPtr;
        MovementControllerNPC* controller = FieldAt<ControllerPtr>(this, 0x318).get();
        return controller ? static_cast<IMovementQueryDeltas*>(controller->GetInterface(IMovementQueryDeltas_TypeString)) : 0;
    }
};

// src: PC_PDB_2019 0x140db86e0
bool Actor::GetMoving() const
{
    bool moving = false;
    const IMovementQueryDeltas* deltas = MovementDeltas();
    if (deltas)
        moving = deltas->GetTranslationSpeed() >= 5.0f;
    return moving;
}
}   // namespace ns_Actor_GetMoving

// @f4 0x140db8730
namespace ns_Actor_GetTurning {
struct StandInAnimDriver {
    virtual void V0(); virtual void V1(); virtual void V2();
    virtual void* GetDriver(const void* key);   // vtable +0x18
};
struct StandInMovement {
    virtual void V0(); virtual void V1(); virtual void V2();
    virtual struct StandInTurnState* GetState();   // vtable +0x18
};
struct StandInTurnState { char pad[8]; float turn; };
struct StandInActorHolder {
    virtual void V0(); virtual void V1(); virtual void V2();
    virtual StandInMovement* GetMovement(const void* key);   // vtable +0x18
};
    struct Actor { char pad[0x318]; StandInActorHolder* pHolder;
    bool GetTurning() const;
};

extern char IMovementQueryDeltas_TypeString;
extern float fSmallAngleSpeedS_Actor;

// src: PC_PDB_2019 0x140db8730
bool Actor::GetTurning() const {
    bool result = false;
    StandInActorHolder* holder = pHolder;
    if (holder) {
        StandInMovement* m = holder->GetMovement(&IMovementQueryDeltas_TypeString);
        if (m) {
            float t = m->GetState()->turn;
            float a = (t < 0.0f) ? -t : t;
            result = a >= fSmallAngleSpeedS_Actor;
        }
    }
    return result;
}
}   // namespace ns_Actor_GetTurning

// @f4 0x140db8790
namespace ns_Actor_GetHadTimeToFindPathErrors {
extern "C" void* IMovementQueryStaticAvoider_TypeString;

class MovementControllerNPC;
struct Actor {
    uint8_t unk00[0x318];
    MovementControllerNPC* spMovementController;
};

extern "C" bool Actor_GetHadTimeToFindPathErrors(const Actor* self)
{
    void* p = self->spMovementController;
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(p);
        typedef void* (__fastcall *Fn0)(void*, void*);
        void* r = reinterpret_cast<Fn0>(vt[3])(p, &IMovementQueryStaticAvoider_TypeString);
        if (r != nullptr) {
            void** vt2 = *reinterpret_cast<void***>(r);
            typedef bool (__fastcall *Fn1)(void*);
            if (reinterpret_cast<Fn1>(vt2[3])(r)) {
                return true;
            }
        }
    }
    return false;
}
}   // namespace ns_Actor_GetHadTimeToFindPathErrors

// @f4 0x140db87e0
// src: reasoned name (asks the object embedded at offset 0x48, through its virtual slot 17, for item 0xB and
// returns the bool it writes back, false if it writes nothing).
bool Actor_GetGraphSprinting(void* object)
{
    void* member = static_cast<char*>(object) + 0x48;
    bool result = 0;
    typedef void (*Fn)(void*, uint32_t, bool*);
    (*reinterpret_cast<Fn**>(member))[17](member, 0xB, &result);
    return result;
}

// @f4 0x140db8820
namespace ns_Actor_GetDesiredSpeed {
uint8_t Actor_IsOnMount();
float AIProcess_GetDesiredSpeed(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
float Actor_GetDesiredSpeed(char* self)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x300));
    if (value1 != 0) {
        uint8_t result2 = Actor_IsOnMount();
        if (result2 == 0) {
            char* value3 = *reinterpret_cast<char**>((self + 0x300));
            return AIProcess_GetDesiredSpeed(value3);
        }
        return 0.0f;
    }
    return 0.0f;
}
}   // namespace ns_Actor_GetDesiredSpeed

// @f4 0x140db8860
namespace ns_Actor_GetDirection {

// src: RTTI
class Actor {
public:
    float GetDirection();

    uint8_t pad000[0x300];
    AIProcess* aIProcess;
};

// Forwards to the aIProcess when there is one.  src: modding community (Buffout 4 PDB)
float Actor::GetDirection()
{
    if (aIProcess) {
        return aIProcess->GetDirection();
    }
    return 0.0f;
}
}   // namespace ns_Actor_GetDirection

// @f4 0x140db8880
namespace ns_Actor_GetPitch {
// class key unknown (no RTTI)
class AIProcess {
public:
    // AIProcess::GetPitch (reasoned: same member as its siblings)  // src: modding community (Buffout 4 PDB)
    float GetPitch();
};

// src: RTTI
class Actor {
public:
    float GetPitch();

    uint8_t pad000[0x300];
    AIProcess* aIProcess;
};

// Forwards to the aIProcess when there is one.  src: modding community (Buffout 4 PDB)
float Actor::GetPitch()
{
    if (aIProcess) {
        return aIProcess->GetPitch();
    }
    return 0.0f;
}
}   // namespace ns_Actor_GetPitch

// @f4 0x140db88a0
namespace ns_Actor_GetRoll {

// src: RTTI
class Actor {
public:
    float GetRoll();

    uint8_t pad000[0x300];
    AIProcess* aIProcess;
};

// Forwards to the aIProcess when there is one.  src: modding community (Buffout 4 PDB)
float Actor::GetRoll()
{
    if (aIProcess) {
        return aIProcess->GetRoll();
    }
    return 0.0f;
}
}   // namespace ns_Actor_GetRoll

// @f4 0x140db88c0
namespace ns_Actor_GetPitchSpeed {
// class key unknown (no RTTI)
class AIProcess {
public:
    // AIProcess::GetPitchRotationSpeed(void)  // src: modding community (Buffout 4 PDB)
    float GetPitchRotationSpeed();
};

// src: RTTI
class Actor {
public:
    float GetPitchSpeed();

    uint8_t pad000[0x300];
    AIProcess* aIProcess;
};

// Forwards to the aIProcess when there is one.  src: modding community (Buffout 4 PDB)
float Actor::GetPitchSpeed()
{
    if (aIProcess) {
        return aIProcess->GetPitchRotationSpeed();
    }
    return 0.0f;
}
}   // namespace ns_Actor_GetPitchSpeed

// @f4 0x140db88e0
namespace ns_Actor_GetLookAt {
struct Part;
bool AIProcess_GetLookAt(Part* part);

// An object with an optional part at +0x300.  src: reasoned name
struct Actor {
    char unknown000[0x300];
    Part* pCurrentProcess;

    bool Actor_GetLookAt();
};

// Hands the part on when there is one.
bool Actor::Actor_GetLookAt()
{
    if (pCurrentProcess)
        return AIProcess_GetLookAt(pCurrentProcess);
    return false;
}
}   // namespace ns_Actor_GetLookAt

// @f4 0x140db8900
namespace ns_Actor_GetLookAtLocation {
struct Actor_GetLookAtLocation_Process;
void* AIProcess_GetLookAtLocation(Actor_GetLookAtLocation_Process* process);

extern uint8_t NiPoint3_ZERO[]; // the default

// Reasoned: AIProcess_GetLookAtLocation of the actor's process (0x300), or the default without one.
struct Actor
{
    void* Actor_GetLookAtLocation() const;

    uint8_t           unk000[0x300];
    Actor_GetLookAtLocation_Process* pCurrentProcess; // 0x300
};

void* Actor::Actor_GetLookAtLocation() const
{
    if (pCurrentProcess)
        return AIProcess_GetLookAtLocation(pCurrentProcess);
    return NiPoint3_ZERO;
}
}   // namespace ns_Actor_GetLookAtLocation

// @f4 0x140db8920
namespace ns_Actor_GetProcessLevel {
class Actor;
extern "C" uint32_t Actor_GetProcessLevel(const Actor* rcx)
{
    uint64_t* ptr_ptr = (uint64_t*)((uint8_t*)rcx + 0x300);
    uint64_t rax = *ptr_ptr;

    if (rax != 0)
    {
        uint8_t* target = (uint8_t*)rax + 0xdf;
        return (uint32_t)*target;
    }
    else
    {
        return 0xffffffff;
    }
}
}   // namespace ns_Actor_GetProcessLevel

// @f4 0x140db8da0
namespace ns_Actor_ClearTweenerData {
class Actor;
extern "C" void* IMovementSetTweener_TypeString;

struct VTable {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

extern "C" void Actor_ClearTweenerData(Actor* self)
{
    void* obj = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x318);
    if (obj == nullptr) {
        return;
    }
    VTable* vt = *reinterpret_cast<VTable**>(obj);
    typedef void* (*GetFunc)(void*, void*);
    void* result = reinterpret_cast<GetFunc>(vt->unk18)(obj, &IMovementSetTweener_TypeString);
    if (result == nullptr) {
        return;
    }
    VTable* rvt = *reinterpret_cast<VTable**>(result);
    reinterpret_cast<void (*)(void*)>(rvt->unk10)(result);
}
}   // namespace ns_Actor_ClearTweenerData

// @f4 0x140db8de0
// src: reasoned name (asks the object embedded at offset 0x48, through its virtual slot 17, for item 0x22 and
// returns the bool it writes back, false if it writes nothing).
bool Actor_IsMirrored(void* object)
{
    void* member = static_cast<char*>(object) + 0x48;
    bool result = 0;
    typedef void (*Fn)(void*, uint32_t, bool*);
    (*reinterpret_cast<Fn**>(member))[17](member, 0x22, &result);
    return result;
}

// @f4 0x140db8e20
namespace ns_Actor_SetStance {
struct Actor;

struct Actor
{
	char pad00[0x134];
	unsigned int u134;
    void SetStance(unsigned int auiArg1);
};

void Actor::SetStance(unsigned int auiArg1)
{
	u134 = u134 & 0xffffc7ff;
	u134 = u134 | (((unsigned int)auiArg1 & 7) << 0xb);
}
}   // namespace ns_Actor_SetStance

// @f4 0x140db8e40
namespace ns_Actor_GetFullStance {
// Actor::GetFullStance: the actor's stance with its modifier (sighted or not) and, while the actor is in cover, whether
// the stance is mirrored, which the animation graph's boolean variable 0x22 answers.
// src: PC_PDB_2019 0x140db8e40

// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (enumerators)
enum ACTOR_STANCE
{
    STANCE_NORMAL = 0,
    STANCE_SNEAKING = 1,
    STANCE_COVER_VERY_LOW = 2,
    STANCE_COVER_LOW = 3,
    STANCE_COVER_MID = 4,
    STANCE_COVER_HIGH = 5,
    STANCE_COUNT = 6
};

// src: PDB 1.10.155 (enumerators)
enum ACTOR_STANCE_MODIFIER
{
    STANCE_MODIFIER_NONE = 0,
    STANCE_MODIFIER_SIGHTED = 1,
    STANCE_MODIFIER_COUNT = 2
};

// src: PDB 1.10.155 (enumerators)
enum GUN_STATE
{
    GUN_STATE_NONE = 0,
    GUN_STATE_RELAXED = 1,
    GUN_STATE_DOWN = 2,
    GUN_STATE_ALERT = 3,
    GUN_STATE_RELOADING = 4,
    GUN_STATE_READY = 5,
    GUN_STATE_SIGHTED = 6,
    GUN_STATE_FIRING = 7,
    GUN_STATE_FIRING_SIGHTED = 8,
    GUN_STATE_COUNT = 9
};

// src: PDB 1.10.155 (members, the constructor and its parameters)
class ActorStance
{
public:
    ActorStance(ACTOR_STANCE aeStance, ACTOR_STANCE_MODIFIER aeModifier, bool abMirrored)
        : ucStance(static_cast<unsigned char>(aeStance)),
          ucStanceModifier(static_cast<unsigned char>(aeModifier)),
          bMirrored(abMirrored)
    {
    }

    unsigned char ucStance;
    unsigned char ucStanceModifier;
    bool bMirrored;
};

// src: PDB 1.10.155 (the virtual slots up to GetGraphVariableImpl for a boolean, and GetGraphVariable); the slots the
// function does not use are named by their offsets
class IAnimationGraphManagerHolder
{
public:
    virtual void unknown000();
    virtual void NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl();
    virtual void GetAnimationGraphManagerImpl();
    virtual void SetAnimationGraphManagerImpl();
    virtual void PopulateGraphNodesToTarget();
    virtual void ConstructAnimationGraph();
    virtual void InitializeAnimationGraphVariables();
    virtual void SetupAnimEventSinks();
    virtual void DoFailedToLoadGraph();
    virtual void CreateAnimationChannels();
    virtual void PostCreateAnimationGraphManager();
    virtual void PostChangeAnimationManager();
    virtual void ShouldUpdateAnimation();
    virtual void GetGraphVariableCacheSize();
    virtual void unknown080();
    virtual bool GetGraphVariableImpl(unsigned int aiVariableID, bool& abValue) const;

    bool GetGraphVariable(unsigned int aiVariableID, bool& abValue) const
    {
        return GetGraphVariableImpl(aiVariableID, abValue);
    }
};

// The bases of TESObjectREFR in front of its animation graph holder (the PDB lists TESForm, BSHandleRefObject and
// three event sinks there, 0x48 bytes in all) as one gap; the name is ours.
class TESObjectREFRLeadingBases
{
public:
    virtual void unknown000();
    unsigned char unknown008[0x40];
};

// src: PDB 1.10.155 (the base order and the offsets); the bases after the holder are a gap
class TESObjectREFR : public TESObjectREFRLeadingBases, public IAnimationGraphManagerHolder
{
public:
    unsigned char DoFailedToLoadGraph[0xC0];
};


// src: PDB 1.10.155 (the bit fields of the second word, GetStance, GetStanceModifier and QGunSighted); the bodies are
// ours, written from the game's code
class ActorState : public IMovementState
{
public:
    unsigned int unknown008;
    unsigned int bReanimating : 1;
    unsigned int nWeaponState : 3;
    unsigned int bWantBlocking : 1;
    unsigned int bFlightBlocked : 1;
    unsigned int nRecoil : 2;
    unsigned int bAllowFlying : 1;
    unsigned int bStaggered : 1;
    unsigned int bInWrongProcessLevel : 1;
    unsigned int nStance : 3;
    unsigned int nGunState : 4;
    unsigned int nInteractingState : 2;
    unsigned int bHeadTrackRotation : 1;
    unsigned int bInSyncAnim : 1;

    ACTOR_STANCE GetStance() const { return static_cast<ACTOR_STANCE>(nStance); }
    bool QGunSighted() const { return nGunState == GUN_STATE_SIGHTED || nGunState == GUN_STATE_FIRING_SIGHTED; }
    ACTOR_STANCE_MODIFIER GetStanceModifier() const { return static_cast<ACTOR_STANCE_MODIFIER>(QGunSighted()); }
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    ActorStance GetFullStance() const;
};

ActorStance Actor::GetFullStance() const
{
    ACTOR_STANCE eStance = GetStance();
    ACTOR_STANCE_MODIFIER eModifier = GetStanceModifier();
    bool bMirrored;
    if (eStance >= STANCE_COVER_VERY_LOW && eStance <= STANCE_COVER_HIGH)
    {
        // 0x22 is the animation graph variable's number as the game passes it
        bool bValue = false;
        GetGraphVariable(0x22, bValue);
        bMirrored = bValue;
    }
    else
    {
        bMirrored = false;
    }
    return ActorStance(eStance, eModifier, bMirrored);
}
}   // namespace ns_Actor_GetFullStance

// @f4 0x140db9040
namespace ns_Actor_GetPlayerActivated {
struct Part;
bool AIProcess_GetPlayerActivated(Part* part);

// An object with an optional part at +0x300.  src: reasoned name
struct Actor {
    char unknown000[0x300];
    Part* pCurrentProcess;

    bool Actor_GetPlayerActivated();
};

// Hands the part on when there is one.
bool Actor::Actor_GetPlayerActivated()
{
    if (pCurrentProcess)
        return AIProcess_GetPlayerActivated(pCurrentProcess);
    return false;
}
}   // namespace ns_Actor_GetPlayerActivated

// @f4 0x140db9060
namespace ns_Actor_GetAllowPickpocket {
extern "C" const void* const EnsureAliasCanBePickpocketedFunc_vftable[];

namespace TESObjectREFRDef
{
class IAliasFunctor;
}

struct EnsureAliasCanBePickpocketedFunc
{
    EnsureAliasCanBePickpocketedFunc() : vftable(EnsureAliasCanBePickpocketedFunc_vftable), canPickpocket(true) {}

    const void* vftable;
    bool canPickpocket;
};

class ExtraDataList;
class ExtraAliasInstanceArray : public BSExtraData
{
public:
    void ForEachAlias(TESObjectREFRDef::IAliasFunctor& functor);
};
BSExtraData* GetAliasInstanceArrayExtraData(const ExtraDataList* list);

class TESRace
{
public:
    bool CanBePickpocketed() const { return (flags >> 23 & 1) != 0; }

private:
    char precedingRaceData[0x1a0];
    uint32_t flags;
};

class Actor
{
public:
    bool GetAllowPickpocket() const;

private:
    bool IsInDeadState() const { return (stateFlags & 0x1e0000) == 0x40000; }

    char beforeExtraList[0x100];
    ExtraDataList* spExtraList;
    char beforeStateFlags[0x130 - 0x108];
    uint32_t stateFlags;
    char beforeRace[0x418 - 0x134];
    TESRace* pRace;
};

// src: PC_PDB_2019 0x140db9060
bool Actor::GetAllowPickpocket() const
{
    bool canPickpocket = !IsInDeadState();
    if (canPickpocket) {
        if (pRace && pRace->CanBePickpocketed()) {
            if (ExtraAliasInstanceArray* aliases = static_cast<ExtraAliasInstanceArray*>(GetAliasInstanceArrayExtraData(spExtraList))) {
                EnsureAliasCanBePickpocketedFunc functor;
                aliases->ForEachAlias(*reinterpret_cast<TESObjectREFRDef::IAliasFunctor*>(&functor));
                return functor.canPickpocket;
            }
            return true;
        } else {
            canPickpocket = false;
        }
    }
    return canPickpocket;
}
}   // namespace ns_Actor_GetAllowPickpocket

// @f4 0x140db91f0
namespace ns_Actor_GetVisualsRace {
char* ExtraDataList_GetPowerArmorRace(char*);
void TESObjectREFR_GetVisualsRace(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void Actor_GetVisualsRace(char* self)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x100));
    char* result2 = ExtraDataList_GetPowerArmorRace(value1);
    if (result2 == 0) {
        TESObjectREFR_GetVisualsRace(self);
    }
}
}   // namespace ns_Actor_GetVisualsRace

// @f4 0x140db9230
namespace ns_Actor_ShouldApplyHelmetAudioEffect {
uint8_t PowerArmor_QActorInPowerArmor();
bool PowerArmor_IsLimbCoveredByPowerArmor(char*, uint32_t*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool Actor_ShouldApplyHelmetAudioEffect(char* self)
{
    uint32_t out1;
    uint8_t result1 = PowerArmor_QActorInPowerArmor();
    if (result1 != 0) {
        out1 = 0x1;
        bool result2 = PowerArmor_IsLimbCoveredByPowerArmor(self, &out1);
        return result2;
    }
    return false;
}
}   // namespace ns_Actor_ShouldApplyHelmetAudioEffect

// @f4 0x140db9270
namespace ns_Actor_ShouldBeAvoided {
// Stand-in for the callback table reached through the owner at +0x50.
struct CallbackTable {
    void* reserved;
    bool (*invoke)(void* target, void* value, uint32_t unused);
};

// Stand-in for the object reached through the owner at +0x418.
struct TESRace {
    uint8_t pad0[0x1a0];
    uint32_t Data_iFlags;
};

// Stand-in for the owner object passed in rcx.
struct Actor {
    uint8_t pad0[0x50];
    CallbackTable* callbacks;
    uint8_t pad1[0x130 - 0x58];
    uint32_t state;
    uint8_t pad2[0x418 - 0x134];
    TESRace* pRace;
    bool ShouldBeAvoided();
};

void* InteractionUtils_GetCutNavmeshWhenLandedKeyword(Actor* owner);

bool Actor::ShouldBeAvoided() {
    TESRace* sub = pRace;
    uint8_t shifted = static_cast<uint8_t>(sub->Data_iFlags >> 7);
    if ((shifted & 1u) == 0) {
        goto allow;
    }

    {
        CallbackTable* callbacks = this->callbacks;
        void* value = InteractionUtils_GetCutNavmeshWhenLandedKeyword(this);
        if (!callbacks->invoke(&this->callbacks, value, 0)) {
            goto allow;
        }
    }

    uint32_t mode = (state >> 14) & 7u;
    if (mode == 0 || mode == 5) {
        return false;
    }

allow:
    return true;
}
}   // namespace ns_Actor_ShouldBeAvoided

// @f4 0x140db92f0
namespace ns_Actor_ShouldCutNavmesh {
__forceinline bool TestBit(uint32_t value, uint32_t bit) {
    return ((value >> bit) & 1) != 0;
}

struct TESRace {
    uint8_t unk00[0x1a0];
    uint32_t flags;
};

class PackageCheck {
public:
    virtual void v00();
    virtual bool Check(void* package, uint32_t mode);
};

struct Actor;
void* InteractionUtils_GetCutNavmeshWhenLandedKeyword(Actor* owner);

struct Actor {
    bool Actor_ShouldCutNavmesh();

    uint8_t unk00[0x50];
    PackageCheck check;
    uint8_t unk58[0xd8];
    uint32_t stateFlags;
    uint8_t unk134[0x2e4];
    TESRace* pRace;
};

// True when the package applies and the actor is in a neutral state.
bool Actor::Actor_ShouldCutNavmesh() {
    if (TestBit(pRace->flags, 7) && check.Check(InteractionUtils_GetCutNavmeshWhenLandedKeyword(this), 0) && !(stateFlags & 0x1c000)) {
        return true;
    }
    return false;
}
}   // namespace ns_Actor_ShouldCutNavmesh

// @f4 0x140db9360
namespace ns_Actor_OnHeadInitialized {
void Actor_SetFaceToArchetypeExpression();
void AIProcess_CloseEyesInstantly(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void Actor_OnHeadInitialized(char* self)
{
    Actor_SetFaceToArchetypeExpression();
    char* value2 = *reinterpret_cast<char**>(self);
    uint8_t result3 = (*reinterpret_cast<uint8_t (***)(char*, uint32_t)>(self))[192](self, 0);
    if (result3 != 0) {
        char* value4 = *reinterpret_cast<char**>((self + 0x300));
        if (value4 != 0) {
            AIProcess_CloseEyesInstantly(value4, self);
        }
        return;
    }
}
}   // namespace ns_Actor_OnHeadInitialized

// @f4 0x140db9840
namespace ns_Actor_ResetHavokPhysics {
class Actor;
class ModelHandleList;

struct LOADED_REF_DATA {
    ModelHandleList* handleList;
    NiAVObject* data3D;
    TESWaterForm* currentWaterType;
    float relevantWaterHeight;
    float cachedRadius;
    bool havokInitialized : 1;
};

class bhkCharacterController {
    char beforeFallStartHeight[0x328];

public:
    float fFallStartHeight;
    float fFallTime;
    float fGravity;
    float fPitchAngle;
    float fRollAngle;
};

class AIProcess {
public:
    bhkCharacterController* GetCharController();
};

class TESObjectREFR;
class ExtraDataList {
public:
    bool RestoreSavedHavokData(TESObjectREFR*);
};

class TESObjectREFR {
protected:
    struct VTable {
        void* earlierMethods[0x420 / sizeof(void*)];
        bool (*detachHavok)(TESObjectREFR*, NiAVObject*);
        void (*initHavok)(TESObjectREFR*);
    };

    const VTable& GetVTable() const { return **reinterpret_cast<const VTable* const*>(this); }

    virtual ~TESObjectREFR();

    char beforeLoadedData[0xf0 - sizeof(void*)];
    LOADED_REF_DATA* pLoadedData;
    class BGSInventoryList* pInventoryList;
    ExtraDataList* spExtraList;
};

class Actor : public TESObjectREFR {
public:
    virtual void ResetHavokPhysics();
    bool RemoveCharController();

private:
    bhkCharacterController* GetCurrentCharController() const
    {
        return pCurrentProcess ? pCurrentProcess->GetCharController() : 0;
    }

    char beforeCurrentProcess[0x300 - sizeof(TESObjectREFR)];
    AIProcess* pCurrentProcess;
};

// src: PC_PDB_2019 0x140db9840
void Actor::ResetHavokPhysics()
{
    bhkCharacterController* controller = GetCurrentCharController();
    float pitchAngle = 0.0f;
    float rollAngle = 0.0f;
    float fallStartHeight = 0.0f;
    if (controller) {
        fallStartHeight = controller->fFallStartHeight;
        pitchAngle = controller->fPitchAngle;
        rollAngle = controller->fRollAngle;
    }

    GetVTable().detachHavok(this, 0);
    RemoveCharController();
    GetVTable().initHavok(this);
    const bool havokInitialized = pLoadedData ? pLoadedData->havokInitialized : false;
    if (havokInitialized)
        spExtraList->RestoreSavedHavokData(this);

    controller = GetCurrentCharController();
    if (controller) {
        controller->fFallStartHeight = fallStartHeight;
        controller->fPitchAngle = pitchAngle;
        controller->fRollAngle = rollAngle;
    }
}
}   // namespace ns_Actor_ResetHavokPhysics

// @f4 0x140db9ce0
namespace ns_Actor_OnCrippleLimb {
class BGSMaterialType;
class BGSBodyPart;
class BGSExplosion;
class TESObjectCELL;
class TESObjectREFR;
class MagicItem;
class EffectItem;
class MagicCaster;
class Actor;
class TESRace;

class BGSArtObject;
class BGSBodyPart {
public:
  BSFixedString NodeName, TargetName;
  char reactionData[0x38];
  BSFixedString GoreObjectName;
  char explosionSpecialDebris[0x30];
  struct PART_DATA {
    char debrisAndImpactData[0x88];
    BGSArtObject *pArtObject;
    float fExplosionSpecialDebrisScale;
    unsigned char cFlags, cType;
    unsigned char healthAndDebrisCounts[10];
    unsigned char cGeometrySegmentIndex;
  } Data;
};
class BGSDebris {
public:
  void SpawnDebris(TESObjectCELL *, const NiPoint3 &, unsigned, float,
                   TESObjectREFR *) const;
};
class TESRace {
public:
  unsigned char GetOnCrippleDecalCount(BGSBodyPart *);
  class BGSImpactDataSet *GetOnCrippleImpactDataSet(BGSBodyPart *);
  BGSExplosion *GetOnCrippleExplosion(BGSBodyPart *);
  BGSDebris *GetOnCrippleGenericDebris(BGSBodyPart *);
  unsigned char GetOnCrippleGenericDebrisCount(BGSBodyPart *);
  float GetOnCrippleGenericDebrisScale(BGSBodyPart *) const;
};

struct __declspec(align(16)) NiPoint4 {
  float x, y, z, w;
};
class NiMatrix3 {
public:
  NiPoint4 rows[3];
  NiMatrix3 &operator=(const NiMatrix3 &other) {
    for (int i = 0; i < 3; ++i) {
      NiPoint4 &x = rows[i];
      const NiPoint4 &y = other.rows[i];
      x.x = y.x;
      x.y = y.y;
      x.z = y.z;
      x.w = y.w;
    }
    return *this;
  }
};
class NiTransform;
extern const NiTransform NiTransform_IDENTITY;
class NiTransform {
public:
  NiMatrix3 m_Rotate;
  NiPoint3 m_Translate;
  float m_fScale;
  NiTransform(const NiTransform &other)
      : m_Rotate(other.m_Rotate), m_fScale(1.f) {
    _mm_store_ps(&m_Translate.x, _mm_load_ps(&other.m_Translate.x));
  }
};
class NiAVObject {
public:
  char objectData[0x70];
  NiTransform m_kWorld;
};
struct SpawnExplosionData {
  BGSExplosion *pExplosionBase;
  TESObjectCELL *pCell;
  TESObjectREFR *pOwnerRef;
  TESObjectREFR *pExplodedRef;
  TESObjectREFR *pSpawnRef;
  MagicItem *pSpell;
  EffectItem *pEffect;
  MagicCaster *pCaster;
  NiPoint3 Origin;
  NiMatrix3 Rotation;
  float fScale;
  SpawnExplosionData()
      : pExplosionBase(0), pCell(0), pOwnerRef(0), pExplodedRef(0),
        pSpawnRef(0), pSpell(0), pEffect(0), pCaster(0), fScale(1.0f) {}
};
class Explosion {
public:
  static Explosion *SpawnExplosion(SpawnExplosionData &);
};
struct ReferenceMethods {
  void *formAndReferenceMethods[145];
  TESRace *(*GetRace)(Actor *);
};
class TESObjectREFR {
public:
  ReferenceMethods *methods;
  char referenceData[0xb8 - 8];
  TESObjectCELL *parentCell;
  float GetScale() const;
};
class Actor : public TESObjectREFR {
public:
  void OnCrippleLimb(BGSBodyPart *apBodyPart);
};
class TESModel {
  struct Methods {
    void *componentMethods[7];
    const char *(*GetModel)(TESModel *);
  };

public:
  Methods *methods;
  BSFixedString Model;
};
class BGSTextureSet;
class BGSImpactData {
public:
  char formData[0x20];
  TESModel model;
  char impactProperties[0x38];
  BGSTextureSet *pDecalTextureSet;
};
class BGSDecalEmitter;
class BSTempEffectParticle {
public:
  char particleState[0xe8];
  BGSDecalEmitter *pDecalEmitter;
};
class BGSDecalEmitter {
  char emitterData[0x18];

public:
  BGSDecalEmitter(BSTempEffectParticle *, BGSImpactData *, int) throw();
};
extern class NiAVObject *TESObjectREFR_Get3D(TESObjectREFR const *self);
extern void BGSBodyPart_HideShowMeatcap(class NiAVObject *apObj, unsigned int aiShowIndex,
                          unsigned int aiShowSubindex, bool abDisableOthers,
                          bool abRecurse);
extern class ModelReferenceEffect *
ReferenceEffect_InstantiateBipedAnimHitEffect(class TESObjectREFR *apRefObject, class BGSArtObject *apArt);
extern class NiAVObject *BSUtilities_GetObjectByName(class NiAVObject *apScene,
                                       class BSFixedString const &aName,
                                       bool bTestScenegraph, bool abDefer);
extern void Actor_SetupDismembermentGoreTransform(Actor *self, class BGSBodyPart const &arBodyPart,
                          class NiAVObject const &arGoreObject,
                          float afCutXOffset, class NiTransform &arTransform);
extern class BGSMaterialType *Actor_GetBloodImpactMaterial(Actor *self, int aeDamagedLimb);
extern class BGSImpactData *BGSImpactDataSet_GetImpactData_BGSMaterialType(BGSImpactDataSet *self,
                                          class BGSMaterialType const *apType);
extern unsigned int BSFixedString_QLength(BSFixedString const *self);
extern class BSTempEffectParticle *
BSTempEffectParticle_Spawn_NiMatrix3(class TESObjectCELL *apCell, float afLifetime,
              char const *apParticleFilename, class NiMatrix3 const &aRotation,
              class NiPoint3 const &aPosition, float afScale,
              unsigned int auiFlags, class NiAVObject *apFollowObject);
extern void BSTempEffectParticle_SetDecalImpactData(BSTempEffectParticle *self,
                          class BGSImpactData *apObject);

// src: PC_PDB_2019 0x140db9ce0
void Actor::OnCrippleLimb(BGSBodyPart *apBodyPart) {
  NiAVObject *root = TESObjectREFR_Get3D(this);
  if (apBodyPart->Data.cFlags & 0x80)
    BGSBodyPart_HideShowMeatcap(root, apBodyPart->Data.cGeometrySegmentIndex, 102, false,
                  true);
  if (apBodyPart->Data.pArtObject)
    ReferenceEffect_InstantiateBipedAnimHitEffect(this, apBodyPart->Data.pArtObject);
  NiAVObject *gore =
      BSUtilities_GetObjectByName(root, apBodyPart->GoreObjectName, true, true);
  if (!gore)
    gore = BSUtilities_GetObjectByName(root, apBodyPart->TargetName, true, true);
  NiTransform goreTransform(NiTransform_IDENTITY);
  if (gore)
    Actor_SetupDismembermentGoreTransform(this, *apBodyPart, *gore, 0.f, goreTransform);
  TESRace *race = methods->GetRace(this);
  BGSExplosion *explosion = race->GetOnCrippleExplosion(apBodyPart);
  BGSDebris *debris = race->GetOnCrippleGenericDebris(apBodyPart);
  unsigned char count = race->GetOnCrippleGenericDebrisCount(apBodyPart);
  float debrisScale = race->GetOnCrippleGenericDebrisScale(apBodyPart);
  unsigned char decalCount = race->GetOnCrippleDecalCount(apBodyPart);
  BGSImpactDataSet *set = race->GetOnCrippleImpactDataSet(apBodyPart);
  if (explosion) {
    SpawnExplosionData data;
    data.pExplosionBase = explosion;
    data.pCell = parentCell;
    data.Origin.x = goreTransform.m_Translate.x;
    data.Origin.y = goreTransform.m_Translate.y;
    data.Origin.z = goreTransform.m_Translate.z;
    data.Rotation = goreTransform.m_Rotate;
    Explosion::SpawnExplosion(data);
  }
  if (debris && count > 0) {
    TESObjectCELL *cell = parentCell;
    debris->SpawnDebris(cell, goreTransform.m_Translate, count,
                        GetScale() * debrisScale, 0);
  }
  BGSMaterialType *material = Actor_GetBloodImpactMaterial(this, apBodyPart->Data.cType);
  if (set) {
    BGSImpactData *impact = BGSImpactDataSet_GetImpactData_BGSMaterialType(set, material);
    if (impact) {
      TESModel *model = &impact->model;
      if (model && BSFixedString_QLength(&model->Model) && gore) {
        TESObjectCELL *cell = parentCell;
        float scale = GetScale();

        BSTempEffectParticle *particle = BSTempEffectParticle_Spawn_NiMatrix3(
            cell, 1.f, model->methods->GetModel(model), gore->m_kWorld.m_Rotate,
            goreTransform.m_Translate, scale, 7, gore);
        if (impact->pDecalTextureSet) {
          BSTempEffectParticle_SetDecalImpactData(particle, impact);
          particle->pDecalEmitter =
              new BGSDecalEmitter(particle, impact, decalCount);
        }
      }
    }
  }
}
}   // namespace ns_Actor_OnCrippleLimb

// @f4 0x140dba000
void TESNPC_GetWeight(void*, void*, void*);

// src: reasoned name (a forwarding stub: it rearranges its arguments and tail-calls TESNPC_GetWeight).
void Actor_GetWeight(void* self, void* arkWeight)
{
    TESNPC_GetWeight(*reinterpret_cast<void**>(static_cast<char*>(self) + 0xE0), self, arkWeight);
}

// @f4 0x140dba020
namespace ns_Actor_ProcessScriptedEquip {
// Adds an item to an actor's inventory unless it is already there; an item
// that is already present and equipped is unequipped instead. The add is
// announced, and for the player without silent mode a notification with the
// item name is shown.

class BSString
{
public:
    char*    data;
    uint16_t size;
    uint16_t capacity;
};

int FormatBSString(BSString* out, const char* fmt, ...);

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct TESForm
{
    void*    vtable;
    uint8_t  pad08[0x12];
    uint8_t  formType;
};

struct ScopedInventoryChangeMessageContext
{
    bool SuppressMessages;
    bool SuppressAudio;
};

struct ReadLock;
struct InventoryEntries;
struct FindItemFunctor;

struct BGSInventoryList
{
    uint8_t          pad00[0x58];
    uint8_t          entries[0x20];
    uint8_t          lock[0x08];

    void ForEachItem(FindItemFunctor* functor);
};


struct FindItemFunctor
{
    TESForm** item;
    bool*     found;
    bool*     equipped;
    uint16_t* count;
};

struct RefCounted
{
    virtual void Destroy(uint32_t flags);
    long refCount;
};

struct ItemHandle
{
    void*       owner;
    RefCounted* extra;
};

class Actor
{
public:
    virtual void Slot000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Slot005();
    virtual void Slot006();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Slot050();
    virtual void Slot051();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void Slot076();
    virtual void Slot077();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void Slot112();
    virtual void Slot113();
    virtual void UnequipItem(TESForm* item, bool silent);

    uint8_t    pad08[0xf0];
    BGSInventoryList* inventory;
public:
    void ProcessScriptedEquip(TESForm* item, bool silent, bool quiet);
};

struct ItemNotifier;

extern Actor*        TESObjectREFR_pPlayerRefr;
extern ItemNotifier* BSTSingletonSDMBase_pinstanceS_ActorEquipManager;
extern Interface*    pPlayer_2;
extern const char*   sEquipItemOnPlayer_uValue_str;
extern char          str_empty[];

void PlayerCharacter_ScopedInventoryChangeMessageContext_ctor(ScopedInventoryChangeMessageContext* scope, bool permitLoading, bool permitMutation);
void PlayerCharacter_ScopedInventoryChangeMessageContext_dtor(ScopedInventoryChangeMessageContext* scope);
void BSReadWriteLock_LockForRead(ReadLock* lock);
void BSReadWriteLock_UnlockRead(ReadLock* lock);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_2a1e788c(void* entries, FindItemFunctor* functor);
void TESObjectREFR_AddInventoryItem(Actor* actor, TESForm* item, void** extraList, uint32_t count,
                   void* owner, void* reserved, void* extra);
void BGSObjectInstance_ctor_TESForm(ItemHandle* handle, TESForm* item, void* extraList);
void ActorEquipManager_EquipObject(ItemNotifier* notifier, Actor* actor, ItemHandle* handle, void* container,
                   uint32_t count, void* extraList, bool announce, bool silent, bool showMessage,
                   bool fromContainer, bool silent2);
const char* TESFullName_GetFullName_TESForm(TESForm* item);
void SendHUDMessage_ShowHUDMessage(const char* text, const char* sound, bool showAlways, bool queue);
void PlayerCharacter_UpdatePlayer3d(Interface* ui);

struct ReadGuard
{
    ReadLock* lock;
    void Enter(ReadLock* readLock) { lock = readLock; BSReadWriteLock_LockForRead(lock); }
    void Leave() { if (lock) BSReadWriteLock_UnlockRead(lock); }
};

inline void BGSInventoryList::ForEachItem(FindItemFunctor* functor)
{
    ReadGuard guard;
    guard.Enter(reinterpret_cast<ReadLock*>(lock));
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_2a1e788c(entries, functor);
    guard.Leave();
}

void Actor::ProcessScriptedEquip(TESForm* item, bool silent, bool quiet)
{
    ScopedInventoryChangeMessageContext scope;
    PlayerCharacter_ScopedInventoryChangeMessageContext_ctor(&scope, this == TESObjectREFR_pPlayerRefr && quiet, false);

    bool add = true;
    uint32_t count = 1;
    if (inventory)
    {
        bool found = false;
        bool equipped = false;
        uint16_t heldCount = 0;
        FindItemFunctor functor = { &item, &found, &equipped, &heldCount };
        inventory->ForEachItem(&functor);
        if (found)
        {
            if (equipped)
            {
                UnequipItem(item, silent);
                add = false;
            }
            if (item->formType == 0x2c)
                count = heldCount;
        }
        else
        {
            void* extraList = 0;
            TESObjectREFR_AddInventoryItem(this, item, &extraList, count, 0, 0, 0);
        }
    }

    if (add)
    {
        ItemHandle handle;
        BGSObjectInstance_ctor_TESForm(&handle, item, 0);
        ActorEquipManager_EquipObject(BSTSingletonSDMBase_pinstanceS_ActorEquipManager, this, &handle, 0, count, 0, true, silent, !quiet, false, silent);
        RefCounted* extra = handle.extra;
        if (extra && _InterlockedDecrement(&extra->refCount) == 0)
            extra->Destroy(1);

        if (this == TESObjectREFR_pPlayerRefr && !quiet)
        {
            BSString text;
            text.data = 0;
            text.size = 0;
            text.capacity = 0;
            FormatBSString(&text, "%s %s", TESFullName_GetFullName_TESForm(item), sEquipItemOnPlayer_uValue_str);
            char* data = text.data;
            SendHUDMessage_ShowHUDMessage(data ? data : str_empty, 0, true, true);
            PlayerCharacter_UpdatePlayer3d(pPlayer_2);
            if (data)
            {
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, data, false);
            }
        }
    }

    PlayerCharacter_ScopedInventoryChangeMessageContext_dtor(&scope);
}
}   // namespace ns_Actor_ProcessScriptedEquip

// @f4 0x140dba630
namespace ns_Actor_FindMissedPackages {
extern const void *BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];

struct ScrapArrayFunctor {
  const void *const *vtable;
  void *allocator;
};


template <class T> struct BSTArrayIterator {
  BSTArrayIterator(T *p) : m_ptr(p) {}
  BSTArrayIterator &operator++() {
    ++m_ptr;
    return *this;
  }
  bool operator!=(const BSTArrayIterator &other) const {
    return m_ptr != other.m_ptr;
  }
  T &operator*() const { return *m_ptr; }

  T *m_ptr;
};

template <class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
  __forceinline T *Data() const { return static_cast<T *>(this->data); }
  __forceinline BSTArrayIterator<T> begin() {
    return this->size == 0 ? 0 : Data();
  }
  __forceinline BSTArrayIterator<T> end() {
    return this->size == 0 ? 0 : Data() + this->size;
  }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

enum DAYS_OF_THE_WEEK {
  Sunday,
  Monday,
  Tuesday,
  Wednesday,
  Thursday,
  Friday,
  Saturday
};
struct PackageDating {
  int iHour, iDay, iMonth, iYear;
};
class TESPackage {
public:
  char formData[32];
  struct PackageData {
    unsigned iPackFlags;
    char settings[12];
  } PackData;
  TESPackageData* pPackData;
  PackageLocation* pPackLoc;
  PackageTarget* pPackTarg;
  BGSIdleCollection* pIdleCollection;
  PackageSchedule packSched;
  bool hasFlag(unsigned bit) const {
    return ((PackData.iPackFlags >> bit) & 1) != 0;
  }
  void RebuildProcedureTypeIfNecessary(TESObjectREFR *);
};
extern unsigned short Date_GetDaysInMonth(int);
class Actor {
protected:
  void FindMissedPackages(BSScrapArray<TESPackage *> &,
                          BSScrapArray<TESPackage *> &, PackageDating,
                          const PackageDating &, DAYS_OF_THE_WEEK,
                          TESObjectREFR *) const;
};

// src: PC_PDB_2019 0x140dba630
void Actor::FindMissedPackages(BSScrapArray<TESPackage *> &arInput,
                               BSScrapArray<TESPackage *> &arReturn,
                               PackageDating aStartDate,
                               const PackageDating &arEndDate,
                               DAYS_OF_THE_WEEK aeDay,
                               TESObjectREFR *apLinkedRef) const {
  bool counted = false;
  unsigned count = 0;
  bool complete = false;
  while (!complete) {
    if (aStartDate.iDay == arEndDate.iDay &&
        aStartDate.iMonth == arEndDate.iMonth &&
        aStartDate.iYear == arEndDate.iYear)
      aStartDate.iHour = arEndDate.iHour;
    else
      aStartDate.iHour = 24;
    for (auto it = arInput.begin(), end = arInput.end(); it != end; ++it) {
      TESPackage *package = *it;
      if (!package->hasFlag(2))
        continue;
      if (!counted)
        ++count;
      PackageSchedule *schedule = &package->packSched;
      if (!schedule ||
          (schedule->PSData.eMonth &&
           schedule->PSData.eMonth > aStartDate.iMonth) ||
          (schedule->PSData.cDate &&
           schedule->PSData.cDate > aStartDate.iDay) ||
          (schedule->PSData.eDayOfWeek != -1 &&
           schedule->PSData.eDayOfWeek > aeDay) ||
          (schedule->PSData.cHour != -1 &&
           schedule->GetPackageStartTime() > aStartDate.iHour))
        continue;
      unsigned found = ~0u;
      for (unsigned i = 0; i < arReturn.size && found == ~0u; ++i) {
        if (arReturn.Data()[i] == package)
          found = i;
      }
      if (found != ~0u)
        continue;
      package->RebuildProcedureTypeIfNecessary(apLinkedRef);
      unsigned capacity = arReturn.capacity;
      ScrapArrayFunctor functor;
      functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
      functor.allocator = &arReturn;
      unsigned index = arReturn.AddUninitialized(
          reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
          capacity, sizeof(TESPackage *));
      functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
      if (index != ~0u)
        new (&arReturn.Data()[index]) TESPackage *(package);
    }
    counted = true;
    complete = arReturn.size == count;
    ++aStartDate.iDay;
    if (aStartDate.iDay > Date_GetDaysInMonth(aStartDate.iMonth)) {
      ++aStartDate.iMonth;
      aStartDate.iDay = 0;
      if (aStartDate.iMonth >= 13) {
        ++aStartDate.iYear;
        aStartDate.iMonth = 1;
      }
    }
    aStartDate.iHour = 0;
    if (complete || !(aStartDate.iDay < arEndDate.iDay ||
                      aStartDate.iMonth < arEndDate.iMonth ||
                      aStartDate.iYear < arEndDate.iYear ||
                      (aStartDate.iDay <= arEndDate.iDay &&
                       aStartDate.iMonth <= arEndDate.iMonth &&
                       aStartDate.iYear <= arEndDate.iYear &&
                       aStartDate.iHour != arEndDate.iHour)))
      break;
  }
}
}   // namespace ns_Actor_FindMissedPackages

// @f4 0x140dba8b0
namespace ns_Actor_HasKeywordHelper {
class BGSKeyword;
class TBO_InstanceData;
extern "C" void* ExtraDataList_GetInstanceData(void* self);
extern "C" bool TESObjectREFR_HasKeywordHelper(void* self, void* a, void* b);

class ExtraDataList;
class TESRace;
struct Actor {
    uint8_t unk00[0x100];
    ExtraDataList* spExtraList;
    uint8_t unk108[0x310];
    TESRace* pRace;
};

extern "C" bool Actor_HasKeywordHelper(Actor* self, void* a, void* b)
{
    void* rdi = b;
    if (b == nullptr) {
        rdi = ExtraDataList_GetInstanceData(self->spExtraList);
    }
    bool result = TESObjectREFR_HasKeywordHelper(self, a, rdi);
    if (a != nullptr && !result) {
        void* p = self->pRace;
        if (p != nullptr) {
            void* obj = reinterpret_cast<uint8_t*>(p) + 0x80;
            void** vtbl = *reinterpret_cast<void***>(obj);
            bool r = reinterpret_cast<bool(*)(void*, void*, void*)>(vtbl[1])(obj, a, rdi);
            if (r) {
                result = true;
            }
        }
    }
    return result;
}
}   // namespace ns_Actor_HasKeywordHelper

// @f4 0x140dba950
namespace ns_Actor_DeletePerks {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void Perks_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void Actor_DeletePerks(void** self) {
    uint8_t* ptr = static_cast<uint8_t*>(self[132]);
    if (ptr != nullptr) {
        Perks_dtor(ptr);
        HeapFree(ptr);
        self[132] = nullptr;
        return;
    }
    self[132] = nullptr;
}
}   // namespace ns_Actor_DeletePerks

// @f4 0x140dbb370
struct Cls_140dbb370 {
    uint8_t unk00[0x130];
    uint32_t unk130;
    uint8_t unk134[0x2d0 - 0x134];
    uint32_t unk2d0;
    uint8_t unk2d4[0x43c - 0x2d4];
    uint32_t unk43c;
};

extern "C" void Actor_CanSpeak(Cls_140dbb370* self)
{
    uint32_t eax = self->unk2d0;
    uint8_t dil = 1;
    if ((dil & static_cast<uint8_t>(eax >> 0x1f)) != 0) {
        goto skip;
    }
    {
        void** vtbl = *reinterpret_cast<void***>(self);
        bool r = reinterpret_cast<bool(*)(void*, uint32_t)>(vtbl[0xc0])(self, 0);
        if (!r) {
            goto cont;
        }
    }
skip:
    dil = 0;
cont:
    {
        uint32_t eax2 = self->unk130;
        uint32_t ecx = (eax2 >> 0x15) & 0xf;
        if (ecx != 0) {
            uint32_t edi = dil;
            if (ecx != 7) {
                edi = 0;
            }
            dil = static_cast<uint8_t>(edi);
        }
        if ((eax2 & 0x1e0000U) != 0x60000U && dil != 0) {
            self->unk43c |= 0x2000U;
            return;
        }
        self->unk43c &= 0xffffdfffU;
    }
}

// @f4 0x140dbb4e0
namespace ns_Actor_PostCreateAnimationGraphManager {
// src: modding community (BSIntrusiveRefCounted: the reference count at +8; the last release deletes it)
class ActorPackageRefCounted {
public:
    virtual void DeletingDestructor(uint32_t flags);  // slot 0: the scalar deleting destructor (1 frees the memory)

    volatile long refCount;  // 08
};

// src: modding community (BSTSmartPointer, released by hand)
struct ActorPackagePointer {
    ActorPackageRefCounted* object;
};

// src: RTTI (.?AVActor@@); slot 292 gives the value the lookup uses
class ActorPackageActorView {
public:
    virtual void v000();
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035();
    virtual void v036();
    virtual void v037();
    virtual void v038();
    virtual void v039();
    virtual void v040();
    virtual void v041();
    virtual void v042();
    virtual void v043();
    virtual void v044();
    virtual void v045();
    virtual void v046();
    virtual void v047();
    virtual void v048();
    virtual void v049();
    virtual void v050();
    virtual void v051();
    virtual void v052();
    virtual void v053();
    virtual void v054();
    virtual void v055();
    virtual void v056();
    virtual void v057();
    virtual void v058();
    virtual void v059();
    virtual void v060();
    virtual void v061();
    virtual void v062();
    virtual void v063();
    virtual void v064();
    virtual void v065();
    virtual void v066();
    virtual void v067();
    virtual void v068();
    virtual void v069();
    virtual void v070();
    virtual void v071();
    virtual void v072();
    virtual void v073();
    virtual void v074();
    virtual void v075();
    virtual void v076();
    virtual void v077();
    virtual void v078();
    virtual void v079();
    virtual void v080();
    virtual void v081();
    virtual void v082();
    virtual void v083();
    virtual void v084();
    virtual void v085();
    virtual void v086();
    virtual void v087();
    virtual void v088();
    virtual void v089();
    virtual void v090();
    virtual void v091();
    virtual void v092();
    virtual void v093();
    virtual void v094();
    virtual void v095();
    virtual void v096();
    virtual void v097();
    virtual void v098();
    virtual void v099();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual void v140();
    virtual void v141();
    virtual void v142();
    virtual void v143();
    virtual void v144();
    virtual void v145();
    virtual void v146();
    virtual void v147();
    virtual void v148();
    virtual void v149();
    virtual void v150();
    virtual void v151();
    virtual void v152();
    virtual void v153();
    virtual void v154();
    virtual void v155();
    virtual void v156();
    virtual void v157();
    virtual void v158();
    virtual void v159();
    virtual void v160();
    virtual void v161();
    virtual void v162();
    virtual void v163();
    virtual void v164();
    virtual void v165();
    virtual void v166();
    virtual void v167();
    virtual void v168();
    virtual void v169();
    virtual void v170();
    virtual void v171();
    virtual void v172();
    virtual void v173();
    virtual void v174();
    virtual void v175();
    virtual void v176();
    virtual void v177();
    virtual void v178();
    virtual void v179();
    virtual void v180();
    virtual void v181();
    virtual void v182();
    virtual void v183();
    virtual void v184();
    virtual void v185();
    virtual void v186();
    virtual void v187();
    virtual void v188();
    virtual void v189();
    virtual void v190();
    virtual void v191();
    virtual void v192();
    virtual void v193();
    virtual void v194();
    virtual void v195();
    virtual void v196();
    virtual void v197();
    virtual void v198();
    virtual void v199();
    virtual void v200();
    virtual void v201();
    virtual void v202();
    virtual void v203();
    virtual void v204();
    virtual void v205();
    virtual void v206();
    virtual void v207();
    virtual void v208();
    virtual void v209();
    virtual void v210();
    virtual void v211();
    virtual void v212();
    virtual void v213();
    virtual void v214();
    virtual void v215();
    virtual void v216();
    virtual void v217();
    virtual void v218();
    virtual void v219();
    virtual void v220();
    virtual void v221();
    virtual void v222();
    virtual void v223();
    virtual void v224();
    virtual void v225();
    virtual void v226();
    virtual void v227();
    virtual void v228();
    virtual void v229();
    virtual void v230();
    virtual void v231();
    virtual void v232();
    virtual void v233();
    virtual void v234();
    virtual void v235();
    virtual void v236();
    virtual void v237();
    virtual void v238();
    virtual void v239();
    virtual void v240();
    virtual void v241();
    virtual void v242();
    virtual void v243();
    virtual void v244();
    virtual void v245();
    virtual void v246();
    virtual void v247();
    virtual void v248();
    virtual void v249();
    virtual void v250();
    virtual void v251();
    virtual void v252();
    virtual void v253();
    virtual void v254();
    virtual void v255();
    virtual void v256();
    virtual void v257();
    virtual void v258();
    virtual void v259();
    virtual void v260();
    virtual void v261();
    virtual void v262();
    virtual void v263();
    virtual void v264();
    virtual void v265();
    virtual void v266();
    virtual void v267();
    virtual void v268();
    virtual void v269();
    virtual void v270();
    virtual void v271();
    virtual void v272();
    virtual void v273();
    virtual void v274();
    virtual void v275();
    virtual void v276();
    virtual void v277();
    virtual void v278();
    virtual void v279();
    virtual void v280();
    virtual void v281();
    virtual void v282();
    virtual void v283();
    virtual void v284();
    virtual void v285();
    virtual void v286();
    virtual void v287();
    virtual void v288();
    virtual void v289();
    virtual void v290();
    virtual void v291();
    virtual void* v292();
};

// src: RTTI (Actor's base at +0x48); fields from this function
struct Actor {
    uint8_t unk000[0x2b8];
    void* unk2B8;   // 2B8
};

class ActorPackageManager;
extern ActorPackageManager* BSTSingletonSDMBase_pinstanceS_BSResponse;                                                         // the manager asked
bool BSTObjectDictionary_getObjectDefinition_BSResponse(ActorPackageManager* manager, void* value, ActorPackagePointer* result) throw();  // the lookup
void AIProcess_SetAnimationEventResponse(void* target, ActorPackagePointer* result) throw();                             // hands the result on

// src: RTTI (slot 12 of Actor's vtable for its base at +0x48); the function's name is not known. When the argument is
// set and +0x2B8 exists, looks up the actor's slot-292 value with BSTSingletonSDMBase_pinstanceS_BSResponse and hands the result to +0x2B8.
void Actor_PostCreateAnimationGraphManager(Actor* sink, void** argument)
{
    if (*argument && sink->unk2B8) {
        ActorPackageActorView* actor = reinterpret_cast<ActorPackageActorView*>(reinterpret_cast<char*>(sink) - 0x48);
        ActorPackageManager* manager = BSTSingletonSDMBase_pinstanceS_BSResponse;
        ActorPackagePointer result;
        result.object = 0;
        if (BSTObjectDictionary_getObjectDefinition_BSResponse(manager, actor->v292(), &result)) {
            AIProcess_SetAnimationEventResponse(sink->unk2B8, &result);
        }
        ActorPackageRefCounted* released = result.object;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            released->DeletingDestructor(1);
        }
    }
}
}   // namespace ns_Actor_PostCreateAnimationGraphManager

// @f4 0x140dbb910
namespace ns_Actor_SetupAnimEventSinks {
// Actor::SetupAnimEventSinks: registers the actor's event sinks with a newly attached animation graph.

// src: PC_PDB_2019 (class name)
struct BSAnimationGraphEvent;
// src: PC_PDB_2019 (class name)
struct BSActiveGraphIfInactiveEvent;
// src: PC_PDB_2019 (class name)
struct BSMovementDataChangedEvent;
// src: PC_PDB_2019 (class name)
struct BSSubGraphActivationUpdate;
// src: PC_PDB_2019 (class name)
class BSTransformDeltaEvent;
// src: PC_PDB_2019 (class name)
struct BGSInventoryListEvent {
    struct Event;
};

// src: PC_PDB_2019 (class name)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue,  // src: reasoned name
    BSEventNotifyControl_Stop       // src: reasoned name
};


// src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSource {
public:
    void RegisterSink(BSTEventSink<Event>* sink);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t pSinksA_pBuffer;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk50;
};


// src: PC_PDB_2019 (class name)
class BShkbAnimationGraph {
public:
    virtual ~BShkbAnimationGraph();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t pSinksA_pBuffer;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    BSTEventSource<BSAnimationGraphEvent> animationGraphEventSource;            // src: reasoned name
    BSTEventSource<BSMovementDataChangedEvent> movementDataChangedEventSource;  // src: reasoned name
    BSTEventSource<BSSubGraphActivationUpdate> subGraphActivationUpdateSource;  // src: reasoned name
    BSTEventSource<BSTransformDeltaEvent> transformDeltaEventSource;            // src: reasoned name
};

// src: PC_PDB_2019 (class name)
template <class T>
class BSTSmartPointer {
public:
    T* ptr;  // src: reasoned name
};


// src: PC_PDB_2019 (class name)
class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool SetupAnimEventSinks(const BSTSmartPointer<BShkbAnimationGraph>& animGraph) = 0;
};


// src: PC_PDB_2019 (class name)
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner {
public:
    uint64_t unk60;
    uint64_t pSinksA_pBuffer;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t pParentCell;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t data_pObjectReference;
    uint64_t unkE8;
    uint64_t pLoadedData;
    uint64_t pInventoryList;
    uint64_t spExtraList_pPtr;
    uint64_t unk108;
};


// The sink that receives animation graph events for all actors.  src: reasoned name
extern BSTEventSink<BSAnimationGraphEvent>* BSTSingletonSDMBase_pinstanceS_ActorMediator;

// src: PC_PDB_2019 (class name)
class Actor : public TESObjectREFR,
              public MagicTarget,
              public ActorState,
              public BSTEventSink<BSMovementDataChangedEvent>,
              public BSTEventSink<BSTransformDeltaEvent>,
              public BSTEventSink<BSSubGraphActivationUpdate> {
protected:
    virtual bool SetupAnimEventSinks(const BSTSmartPointer<BShkbAnimationGraph>& animGraph);
};

// src: PC_PDB_2019 0x140dbb910
bool Actor::SetupAnimEventSinks(const BSTSmartPointer<BShkbAnimationGraph>& animGraph)
{
    if (animGraph.ptr) {
        animGraph.ptr->animationGraphEventSource.RegisterSink(BSTSingletonSDMBase_pinstanceS_ActorMediator);
        animGraph.ptr->movementDataChangedEventSource.RegisterSink(this);
        animGraph.ptr->subGraphActivationUpdateSource.RegisterSink(this);
        animGraph.ptr->transformDeltaEventSource.RegisterSink(this);
        return true;
    }
    return false;
}
}   // namespace ns_Actor_SetupAnimEventSinks

// @f4 0x140dbc770
namespace ns_Actor_ShouldUpdateAnimation {
class Actor;
// src: reasoned name (a flag test: bit 8 of the uint32_t at offset 0x3F4; its real name is not known yet).
uint8_t Actor_ShouldUpdateAnimation(const void* object)
{
    return (*reinterpret_cast<const uint32_t*>(static_cast<const char*>(object) + 0x3F4) & 0x100) != 0;
}
}   // namespace ns_Actor_ShouldUpdateAnimation

// @f4 0x140dbc790
namespace ns_Actor_ModifyInitialAnimationStateImpl {
class Actor;

class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void Virtual0A();
    virtual void Virtual0B();
    virtual void Virtual0C();
    virtual void Virtual0D();
    virtual void Virtual0E();
    virtual void Virtual0F();
    virtual void Virtual10();
    virtual void Virtual11();
    virtual void Virtual12();
    virtual void Virtual13();
    virtual void Virtual14();
    virtual void Virtual15();
    virtual void Virtual16();
    virtual void Virtual17();
    virtual void Virtual18();
    virtual void Virtual19();
    virtual void Virtual1A();
    virtual void Virtual1B();
    virtual void Virtual1C();
    virtual void Virtual1D();
    virtual void Virtual1E();
    virtual void Virtual1F();
    virtual void Virtual20();
    virtual void Virtual21();
    virtual void Virtual22();
    virtual void Virtual23();
    virtual void Virtual24();
    virtual void Virtual25();
    virtual void Virtual26();
    virtual void Virtual27();
    virtual void Virtual28();
    virtual void Virtual29();
    virtual void Virtual2A();
    virtual void Virtual2B();
    virtual void Virtual2C();
    virtual void Virtual2D();
    virtual void Virtual2E();
    virtual void Virtual2F();
    virtual void Virtual30();
    virtual void Virtual31();
    virtual void Virtual32();
    virtual void Virtual33();
    virtual void Virtual34();
    virtual void Virtual35();
    virtual void Virtual36();
    virtual void Virtual37();
    virtual void Virtual38();
    virtual void Virtual39();
    virtual void Virtual3A();
    virtual void Virtual3B();
    virtual void Virtual3C();
    virtual void Virtual3D();
    virtual void Virtual3E();
    virtual void Virtual3F();
    virtual void Virtual40();
    virtual void Virtual41();
    virtual void Virtual42();
    virtual void Virtual43();
    virtual void Virtual44();
    virtual void Virtual45();
    virtual void Virtual46();
    virtual void Virtual47();
    virtual void Virtual48();
    virtual void Virtual49();
    virtual void Virtual4A();
    virtual void Virtual4B();
    virtual void Virtual4C();
    virtual void Virtual4D();
    virtual void Virtual4E();
    virtual void Virtual4F();
    virtual void Virtual50();
    virtual void Virtual51();
    virtual void Virtual52();
    virtual void Virtual53();
    virtual void Virtual54();
    virtual void Virtual55();
    virtual void Virtual56();
    virtual void Virtual57();
    virtual void Virtual58();
    virtual void Virtual59();
    virtual void Virtual5A();
    virtual void Virtual5B();
    virtual void Virtual5C();
    virtual void Virtual5D();
    virtual void Virtual5E();
    virtual void Virtual5F();
    virtual void Virtual60();
    virtual void Virtual61();
    virtual void Virtual62();
    virtual void Virtual63();
    virtual void Virtual64();
    virtual void Virtual65();
    virtual void Virtual66();
    virtual void Virtual67();
    virtual void Virtual68();
    virtual void Virtual69();
    virtual void Virtual6A();
    virtual void Virtual6B();
    virtual void Virtual6C();
    virtual void Virtual6D();
    virtual void Virtual6E();
    virtual void Virtual6F();
    virtual void Virtual70();
    virtual void Virtual71();
    virtual void Virtual72();
    virtual void Virtual73();
    virtual void Virtual74();
    virtual void Virtual75();
    virtual void Virtual76();
    virtual void Virtual77();
    virtual void Virtual78();
    virtual void Virtual79();
    virtual void Virtual7A();
    virtual void Virtual7B();
    virtual void Virtual7C();
    virtual void Virtual7D();
    virtual void Virtual7E();
    virtual void Virtual7F();
    virtual void Virtual80();
    virtual void Virtual81();
    virtual void Virtual82();
    virtual void Virtual83();
    virtual void Virtual84();
    virtual void Virtual85();
    virtual void Virtual86();
    virtual void Virtual87();
    virtual void Virtual88();
    virtual void Virtual89();
    virtual void Virtual8A();
    virtual void Virtual8B();
    virtual void Virtual8C();
    virtual void Virtual8D();
    virtual void Virtual8E();
    virtual void Virtual8F();
    virtual void Virtual90();
    virtual void Virtual91();
    virtual void Virtual92();
    virtual void Virtual93();
    virtual void Virtual94();
    virtual void Virtual95();
    virtual void Virtual96();
    virtual void Virtual97();
    virtual void Virtual98();
    virtual void Virtual99();
    virtual void Virtual9A();
    virtual void Virtual9B();
    virtual void Virtual9C();
    virtual void Virtual9D();
    virtual void Virtual9E();
    virtual void Virtual9F();
    virtual void VirtualA0();
    virtual void VirtualA1();
    virtual void VirtualA2();
    virtual void VirtualA3();
    virtual void VirtualA4();
    virtual void VirtualA5();
    virtual void VirtualA6();
    virtual void VirtualA7();
    virtual void VirtualA8();
    virtual void VirtualA9();
    virtual void VirtualAA();
    virtual void VirtualAB();
    virtual void VirtualAC();
    virtual void VirtualAD();
    virtual void VirtualAE();
    virtual void VirtualAF();
    virtual void VirtualB0();
    virtual void VirtualB1();
    virtual void VirtualB2();
    virtual void VirtualB3();
    virtual void VirtualB4();
    virtual void VirtualB5();
    virtual void VirtualB6();
    virtual void VirtualB7();
    virtual void VirtualB8();
    virtual void VirtualB9();
    virtual void VirtualBA();
    virtual void VirtualBB();
    virtual void VirtualBC();
    virtual void VirtualBD();
    virtual void VirtualBE();
    virtual void VirtualBF();
    virtual bool VirtualC0(bool abArg);   // vtable +0x600

    TESFileArray*    pSourceFiles;      // 08
    uint32_t iFormFlags;        // 10
    uint32_t iFormID;           // 14
    uint16_t sInGameFormFlags;  // 18
    uint8_t  cFormType;         // 1a
};


class BSActiveGraphIfInactiveEventSink
{
public:
    virtual ~BSActiveGraphIfInactiveEventSink();
};

class BSAnimationGraphEventSink
{
public:
    virtual ~BSAnimationGraphEventSink();
};

class BGSInventoryListEventSink
{
public:
    virtual ~BGSInventoryListEventSink();
};


// Stand-in for BSTEventSource<ActorValueEvents::ActorValueChangedEvent> (0x58 bytes).
struct ActorValueChangedEventSource
{
    void*    pSinks;               // 00
    uint64_t uiSinksCap;           // 08
    uint64_t uiSinksSize;          // 10
    void*    pPendingRegisters;    // 18
    uint64_t uiPendingRegCap;      // 20
    uint64_t uiPendingRegSize;     // 28
    void*    pPendingUnregisters;  // 30
    uint64_t uiPendingUnregCap;    // 38
    uint64_t uiPendingUnregSize;   // 40
    uint64_t uiLock;               // 48
    bool     bNotifying;           // 50
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSActiveGraphIfInactiveEventSink,
                      public BSAnimationGraphEventSink,
                      public BGSInventoryListEventSink,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner
{
public:
    bool GetEditorDead() const;

    ActorValueChangedEventSource avChangedSource;  // 60
    TESObjectCELL* parentCell;                     // b8
};

class AIProcess
{
public:
    bool GetQueuedModifyInitialAnimationPose() const;  // PDB: AIProcess::GetAvoidPlayer (body shared by folded functions)
    void InitActorAnimPose(Actor* apActor);
    void ClearQueuedModifyInitialAnimationPose() const;
};

class BGSSaveLoadGame
{
public:
    bool HasLoadFormBuffer(uint32_t aiFormID) const;
    bool IsLoading() const { return (uiGlobalFlags >> 1) & 1; }

    uint8_t  unk000[0x360];
    uint32_t uiGlobalFlags;  // 360
};

class ProcessLists
{
public:
    uint8_t unk000[0x217];
    bool    bAIDisabled;  // 217
};

class Actor : public TESObjectREFR
{
public:
    struct RagdollInstantData
    {
        void* pHitData;       // 00
        bool  bForceRagdoll;  // 08
        bool  bNoImpulse;     // 09
        bool  bHasGraph;      // 0a
    };

    bool ShouldBeRagdolled() const;
    bool GetQueuedModifyInitialAnimationReset() const { return (uiFlags >> 28) & 1; }
    bool GetQueuedModifyInitialAnimationPose() const { return (uiFlags >> 25) & 1; }
    void SetQueuedModifyInitialAnimationPose(bool abSet)
    {
        if (abSet)
            uiFlags |= 0x2000000u;
        else
            uiFlags &= ~0x2000000u;
    }
    void RagdollInstant(const RagdollInstantData& arData);

protected:
    virtual void ModifyInitialAnimationStateImpl(bool abAllowWhileLoadingC);

public:
    uint8_t    unkC0[0x240];
    AIProcess* pCurrentProcess;  // 300
    uint8_t    unk308[0x134];
    uint32_t   uiFlags;          // 43c
};

namespace BGSAnimationSystemUtils
{
    bool InitializeActorInstant(Actor& arActor, bool abForce);
}

extern BGSSaveLoadGame* pSaveLoadGame;  // save/load manager singleton
extern Actor* pPlayer_2;            // player singleton
extern bool TES_bLoadingMenuOpen;
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;     // ProcessLists::pinstanceS

// src: PC_PDB_2019 0x140dbc790
void Actor::ModifyInitialAnimationStateImpl(bool abAllowWhileLoadingC)
{
    if (abAllowWhileLoadingC || !pSaveLoadGame || !pSaveLoadGame->IsLoading() ||
        !pSaveLoadGame->HasLoadFormBuffer(iFormID) ||
        (pCurrentProcess && pCurrentProcess->GetQueuedModifyInitialAnimationPose()))
    {
        if (!ShouldBeRagdolled())
            BGSAnimationSystemUtils::InitializeActorInstant(*this, true);
    }

    if (pCurrentProcess && !(pSaveLoadGame && pSaveLoadGame->IsLoading()))
    {
        if (GetQueuedModifyInitialAnimationReset() ||
            ((!GetQueuedModifyInitialAnimationPose() || TES_bLoadingMenuOpen) && !VirtualC0(false) &&
             (!parentCell || parentCell != pPlayer_2->parentCell || TES_bLoadingMenuOpen) &&
             !BSTSingletonSDMBase_pinstanceS_ProcessLists->bAIDisabled))
        {
            pCurrentProcess->InitActorAnimPose(this);
        }
    }

    if (GetEditorDead() && ShouldBeRagdolled())
    {
        RagdollInstantData data;
        data.pHitData = 0;
        data.bForceRagdoll = true;
        data.bNoImpulse = false;
        data.bHasGraph = HasAnimationGraphManager();
        RagdollInstant(data);
    }

    SetQueuedModifyInitialAnimationPose(false);
    if (pCurrentProcess)
        pCurrentProcess->ClearQueuedModifyInitialAnimationPose();
}
}   // namespace ns_Actor_ModifyInitialAnimationStateImpl

// @f4 0x140dbc900
namespace ns_Actor_PostChangeAnimationManager {
typedef __int64 (*Callback)(__int64, int);
extern __int64 BSTSingletonSDMBase_pinstanceS_AnimationFileManagerSingleton;
void TESObjectREFR_PostChangeAnimationManager();
void BSAnimationGraphManager_VisitActiveGraph_RemoveSinksVisitor(__int64, __int64);
void AIProcess_ClearActiveButUnusedSubGraphIdleManagerRoot(__int64);
void BSRagdollContactListenerModifierInterface_ReleaseRagdoll(__int64);
void AnimationFileManagerSingleton_CancelAllLoadingIdlesForGraphManager(__int64, __int64);

void Actor_PostChangeAnimationManager(__int64 obj, __int64 obj2, __int64 obj3)
{
    __int64 ptr;
    __int64 value;
    __int64 ptr2;
    __int64 value2;
    __int64 value3;
    __int64 value4;
    ptr = obj;
    TESObjectREFR_PostChangeAnimationManager();
    if (*(__int64*)obj2 == 0) {
        value = *(__int64*)obj3;
        if (value == 0) return;
        ptr2 = ptr + -72;
        value2 = (__int64)&value3;
        value3 = ptr2;
        BSAnimationGraphManager_VisitActiveGraph_RemoveSinksVisitor(value, value2);
        value4 = *(__int64*)((char*)ptr + 0x2b8);
        if (value4 != 0) {
            AIProcess_ClearActiveButUnusedSubGraphIdleManagerRoot(value4);
        }
        BSRagdollContactListenerModifierInterface_ReleaseRagdoll(((Callback)*(__int64*)((char*)*(__int64*)ptr2 + 0x458))(ptr2, 0));
    }
    if (*(__int64*)obj3 != 0) {
        AnimationFileManagerSingleton_CancelAllLoadingIdlesForGraphManager(BSTSingletonSDMBase_pinstanceS_AnimationFileManagerSingleton, obj3);
    }
    return;
}
}   // namespace ns_Actor_PostChangeAnimationManager

// @f4 0x140dbc990
namespace ns_Actor_EventSuccessfullyProcessed {
class Actor;

// src: RTTI (slot 2 of Actor's vtable, shared with 1 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void Actor_EventSuccessfullyProcessed(Actor* object)
{
}
}   // namespace ns_Actor_EventSuccessfullyProcessed

// @f4 0x140dbc9a0
namespace ns_Actor_GetAnimationCanBeInterpolated {
class TESObjectCELL {
public:
  unsigned char pad_0000[0x44];
  unsigned char cCellState;
};

class BGSSaveLoadGame {
public:
  unsigned char pad_0000[0x360];
  unsigned int uiFlags;
  bool HasFlag(unsigned int auiBit) const { return ((uiFlags >> auiBit) & 1) != 0; }
};

class NiCamera {
public:
  unsigned char pad_0000[0xa0];
  NiPoint3 kWorldTranslate;
};


class IAnimationGraphManagerHolder {
public:
  virtual ~IAnimationGraphManagerHolder();
  virtual bool NotifyAnimationGraphImpl(const void *arEventName);
  virtual void ModifyInitialAnimationStateImpl(bool abFlag);
  virtual void unresolved_vfunc_3();
  virtual void unresolved_vfunc_4();
  virtual void unresolved_vfunc_5();
  virtual bool SetupAnimEventSinks(const void *aspGraph);
  virtual void unresolved_vfunc_7();
  virtual bool InitializeAnimationGraphVariables(const void *aspGraph) const;
  virtual bool CreateAnimationChannels(void *arChannels);
  virtual void DoFailedToLoadGraph() const;
  virtual void PostCreateAnimationGraphManager(void *aspManager);
  virtual bool ShouldUpdateAnimation() const;
  virtual void PostChangeAnimationManager(const void *aspOld, const void *aspNew);
  virtual unsigned int GetGraphVariableCacheSize() const;
  virtual void unresolved_vfunc_15();
  virtual void PostUpdateAnimationGraphManager(const void *aspManager) const;
  virtual bool GetGraphVariableImpl(unsigned int aGraphVarId, bool &arOut) const;
};


class ActorState {
public:
  virtual ~ActorState();
  virtual void unresolved_vfunc_1();
  virtual void unresolved_vfunc_2();
  virtual void unresolved_vfunc_3();
  virtual void unresolved_vfunc_4();
  virtual void unresolved_vfunc_5();
  virtual void unresolved_vfunc_6();
  virtual void unresolved_vfunc_7();
  virtual void unresolved_vfunc_8();
  virtual void unresolved_vfunc_9();
  virtual void unresolved_vfunc_10();
  virtual void unresolved_vfunc_11();
  virtual void unresolved_vfunc_12();
  virtual void unresolved_vfunc_13();
  virtual void unresolved_vfunc_14();
  virtual void unresolved_vfunc_15();
  virtual void unresolved_vfunc_16();
  virtual void unresolved_vfunc_17();
  virtual void unresolved_vfunc_18();
  virtual void unresolved_vfunc_19();
  virtual void unresolved_vfunc_20();
  virtual void unresolved_vfunc_21();
  virtual void unresolved_vfunc_22();
  virtual void unresolved_vfunc_23();
  virtual void unresolved_vfunc_24();
  virtual void unresolved_vfunc_25();
  virtual void unresolved_vfunc_26();
  virtual void unresolved_vfunc_27();
  virtual void unresolved_vfunc_28();
  virtual void unresolved_vfunc_29();
  virtual void unresolved_vfunc_30();
  virtual void unresolved_vfunc_31();
  virtual void unresolved_vfunc_32();
  virtual void unresolved_vfunc_33();
  virtual void unresolved_vfunc_34();
  virtual void unresolved_vfunc_35();
  virtual int unresolved_vfunc_36() const;
  unsigned int uiState[2];
};


class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<int>,
                      public BSTEventSink<char>,
                      public BSTEventSink<short>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner {
public:
  unsigned char pad_0060[0x58];
  TESObjectCELL *pParentCell;
  OBJ_REFR data;
  unsigned char pad_00f0[0x20];
};

class PlayerCharacterRef : public TESObjectREFR {};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState {
public:
  bool GetAnimationCanBeInterpolated() const;
};

extern bool bAnimInterpEnableS_uValue_str;
extern BGSSaveLoadGame *pSaveLoadGame;
extern TESObjectREFR *pPlayer_2;
extern NiCamera *Main_WorldRootCamera();
namespace BShkbAnimationGraphHelpers {
float GetMinimumInterpolationDistance();
}

// src: PC_PDB_2019 0x140dbc9a0
bool Actor::GetAnimationCanBeInterpolated() const {
  if (!bAnimInterpEnableS_uValue_str)
    return false;
  if (unresolved_vfunc_36() != 0)
    return false;
  if (pSaveLoadGame && pSaveLoadGame->HasFlag(1))
    return false;
  if (!Main_WorldRootCamera())
    return false;
  TESObjectCELL *pCell = pPlayer_2->pParentCell;
  if (!pCell || pCell->cCellState != 8)
    return false;
  NiCamera *pCamera = Main_WorldRootCamera();
  float fDX = pCamera->kWorldTranslate.x - data.Location.x;
  float fDY = pCamera->kWorldTranslate.y - data.Location.y;
  float fDZ = pCamera->kWorldTranslate.z - data.Location.z;
  float fMinDist = BShkbAnimationGraphHelpers::GetMinimumInterpolationDistance();
  bool bResult = fDX * fDX + fDY * fDY + fDZ * fDZ > fMinDist * fMinDist;
  if (bResult) {
    bool bcanNotBeInterpolated = false;
    GetGraphVariableImpl(7, bcanNotBeInterpolated);
    if (!bcanNotBeInterpolated) {
      GetGraphVariableImpl(9, bcanNotBeInterpolated);
      if (!bcanNotBeInterpolated)
        GetGraphVariableImpl(0x23, bcanNotBeInterpolated);
    }
    bResult = !bcanNotBeInterpolated;
  }
  return bResult;
}
}   // namespace ns_Actor_GetAnimationCanBeInterpolated

// @f4 0x140dbcb20
namespace ns_Actor_GetResponseString {
extern char FixedStrings_strActorResponse;

class BGSProcedureRangeExecState
{
public:
    const void* Actor_GetResponseString() const;
};

const void* BGSProcedureRangeExecState::Actor_GetResponseString() const
{
    return &FixedStrings_strActorResponse;
}
}   // namespace ns_Actor_GetResponseString

// @f4 0x140dbcb30
namespace ns_Actor_ApplyMovementDelta {
struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float pointX, float pointY, float pointZ) : x(pointX), y(pointY), z(pointZ) {}
    NiPoint3(const __m128& value)
        : x(_mm_cvtss_f32(value)),
          y(_mm_cvtss_f32(_mm_shuffle_ps(value, value, _MM_SHUFFLE(1, 1, 1, 1)))),
          z(_mm_cvtss_f32(_mm_shuffle_ps(value, value, _MM_SHUFFLE(2, 2, 2, 2))))
    {
    }
};

__declspec(align(16)) struct Point3A
{
    union {
        __m128 q;
        struct { float x, y, z, w; };
    };

    Point3A() {}
    Point3A(const __m128& value) : q(value) {}
};

inline Point3A operator+(const Point3A& left, const Point3A& right)
{
    return Point3A(_mm_add_ps(_mm_load_ps(&left.x), _mm_load_ps(&right.x)));
}

struct NiMatrix3
{
    __m128 rows[3];
};

inline Point3A operator*(const NiMatrix3& matrix, Point3A vector)
{
    const __m128 value = _mm_load_ps(&vector.x);
    const __m128 x = _mm_shuffle_ps(value, value, _MM_SHUFFLE(0, 0, 0, 0));
    const __m128 y = _mm_shuffle_ps(value, value, _MM_SHUFFLE(1, 1, 1, 1));
    const __m128 z = _mm_shuffle_ps(value, value, _MM_SHUFFLE(2, 2, 2, 2));
    return Point3A(_mm_add_ps(_mm_add_ps(_mm_mul_ps(y, matrix.rows[1]), _mm_mul_ps(x, matrix.rows[0])),
                              _mm_mul_ps(z, matrix.rows[2])));
}

inline void StorePoint(NiPoint3& destination, const Point3A& source)
{
    const __m128 value = _mm_load_ps(&source.x);
    _mm_store_ss(&destination.x, value);
    _mm_store_ss(&destination.y, _mm_shuffle_ps(value, value, _MM_SHUFFLE(1, 1, 1, 1)));
    _mm_store_ss(&destination.z, _mm_shuffle_ps(value, value, _MM_SHUFFLE(2, 2, 2, 2)));
}

inline NiPoint3 operator-(const NiPoint3& left, const NiPoint3& right)
{
    NiPoint3 difference(left);
    difference.x -= right.x;
    difference.y -= right.y;
    difference.z -= right.z;
    return difference;
}

struct MotionRecord;
inline void FillRecord(MotionRecord& record, const NiMatrix3& orientation, const Point3A& translation, float speed, float turnSpeed);

struct MovementListener
{
    const void* methods;

    void OnMove(const Point3A& translation)
    {
        typedef void (*Method)(MovementListener*, const Point3A&);
        static_cast<const Method*>(methods)[1](this, translation);
    }
};

struct InterfaceOwner
{
    const void* methods;

    MovementListener* QueryInterface(const void* identifier)
    {
        typedef MovementListener* (*Method)(InterfaceOwner*, const void*);
        return static_cast<const Method*>(methods)[3](this, identifier);
    }
};

struct ParentCell
{
    const void* methods;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint32_t unknown40;
    uint8_t cellState;
};

struct StateFlags
{
    uint32_t lowFlags : 6;
    uint32_t acceptsRotation : 1;
};

struct CharacterState
{
    StateFlags& Flags()
    {
        const size_t flagsOffset = 0x300;
        return *reinterpret_cast<StateFlags*>(reinterpret_cast<uint8_t*>(this) + flagsOffset);
    }

    bool AcceptsRotation()
    {
        return Flags().acceptsRotation;
    }

    float& PendingPitch()
    {
        const size_t pitchOffset = 0x334;
        return *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(this) + pitchOffset);
    }

    float& PendingRoll()
    {
        const size_t rollOffset = 0x338;
        return *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(this) + rollOffset);
    }
};

struct ActorProcess;
struct GameState;

struct MotionRecord
{
    NiPoint3 rotatedTranslation;
    NiPoint3 positionChange;
    float speed;
    float turnSpeed;
    float heading;
};

inline void FillRecord(MotionRecord& record, const NiMatrix3& orientation, const Point3A& translation, float speed, float turnSpeed)
{
    StorePoint(record.rotatedTranslation, orientation * translation);
    record.speed = speed;
    record.turnSpeed = turnSpeed;
}
struct Actor;

extern const uint8_t IMovementDeltaStore_TypeString;
extern GameState* pPlayer_2;
extern Actor* TESObjectREFR_pPlayerRefr;
extern bool TES_bCollisionDisable;
extern bool bhkCharacterController_bUseCharacterRBS_uValue_str;
extern const __m128 DirectX_g_XMNegateX;
extern const __m128 DirectX_g_XMIdentityR2;

bool PlayerCharacter_IsSleepingorResting(GameState* state);
bool PlayerCharacter_GetUnderAIControl(GameState* state);
void Actor_SetHeading_float(Actor* actor, float heading);
CharacterState* AIProcess_GetCharController(ActorProcess* process);
void Actor_SetLooking(Actor* actor, float pitch);
void Actor_ModBanking(Actor* actor, float roll);
bool TESObjectREFR_GetNoCollision(Actor* actor);
void Actor_Move(Actor* actor, float deltaTime, const Point3A& translation, bool notify);
float Actor_GetLooking(Actor* actor);
void NiMatrix3_FromEulerAnglesZXY(NiMatrix3* matrix, float heading, float pitch, float roll);
void Actor_SetRotation(Actor* actor, const NiPoint3& angles);
float AIProcess_GetDirection(ActorProcess* process);
float AIProcess_GetDesiredSpeed(ActorProcess* process);
void DirectX_XMScalarSinCos(float* sine, float* cosine, float angle);
void TESObjectREFR_SetLocationOnReference(Actor* actor, const Point3A& position);

struct Actor
{
    const void* methods;

    float GetHeading()
    {
        typedef float (*Method)(Actor*);
        return static_cast<const Method*>(methods)[0x638 / sizeof(Method)](this);
    }

    void SetPosition(const Point3A& position, bool notify)
    {
        typedef void (*Method)(Actor*, const Point3A&, bool);
        static_cast<const Method*>(methods)[0x650 / sizeof(Method)](this, position, notify);
    }

    bool UsesAngleUpdate()
    {
        typedef bool (*Method)(Actor*);
        return static_cast<const Method*>(methods)[0x2d0 / sizeof(Method)](this);
    }

    bool BuildMotionResult(const MotionRecord* record, float deltaTime, uint64_t* result)
    {
        typedef bool (*Method)(Actor*, const MotionRecord*, float, uint64_t*);
        return static_cast<const Method*>(methods)[0x940 / sizeof(Method)](this, record, deltaTime, result);
    }

    void ApplyMotionResult(uint64_t* result)
    {
        typedef void (*Method)(Actor*, uint64_t*);
        static_cast<const Method*>(methods)[0x948 / sizeof(Method)](this, result);
    }

    ParentCell* GetParentCell()
    {
        const size_t parentCellOffset = 0xb8;
        return *reinterpret_cast<ParentCell**>(reinterpret_cast<uint8_t*>(this) + parentCellOffset);
    }

    float GetPitch()
    {
        const size_t pitchOffset = 0xc0;
        return *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(this) + pitchOffset);
    }

    const Point3A& GetPosition()
    {
        const size_t positionOffset = 0xd0;
        return *reinterpret_cast<const Point3A*>(reinterpret_cast<uint8_t*>(this) + positionOffset);
    }

    const NiPoint3& GetPositionPoint()
    {
        const size_t positionOffset = 0xd0;
        return *reinterpret_cast<const NiPoint3*>(reinterpret_cast<uint8_t*>(this) + positionOffset);
    }

    uint32_t GetLifeState()
    {
        const size_t stateOffset = 0x130;
        return (*reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(this) + stateOffset) >> 14) & 7;
    }

    ActorProcess* GetProcess()
    {
        const size_t processOffset = 0x300;
        return *reinterpret_cast<ActorProcess**>(reinterpret_cast<uint8_t*>(this) + processOffset);
    }

    InterfaceOwner* GetInterfaceOwner()
    {
        const size_t ownerOffset = 0x318;
        return *reinterpret_cast<InterfaceOwner**>(reinterpret_cast<uint8_t*>(this) + ownerOffset);
    }

    NiMatrix3 TESObjectREFR_GetOrientation();
    void ApplyMovementDelta(float deltaTime, const Point3A& translation, const NiPoint3& rotation);
};

// Applies one step of animation-driven translation and rotation to the actor.
void Actor::ApplyMovementDelta(float deltaTime, const Point3A& translation, const NiPoint3& rotation)
{
    InterfaceOwner* owner = GetInterfaceOwner();
    if (owner)
    {
        MovementListener* listener = owner->QueryInterface(&IMovementDeltaStore_TypeString);
        if (listener)
            listener->OnMove(translation);
    }

    ParentCell* cell = GetParentCell();
    if (cell && cell->cellState == 8 && !PlayerCharacter_IsSleepingorResting(pPlayer_2))
    {
        const float headingChange = rotation.z;
        Actor_SetHeading_float(this, GetHeading() + headingChange);

        CharacterState* state;
        if (GetProcess() && (state = AIProcess_GetCharController(GetProcess())) != 0 && state->AcceptsRotation())
        {
            state->PendingPitch() = rotation.x + state->PendingPitch();
            state->PendingRoll() = rotation.y + state->PendingRoll();
            state->Flags().acceptsRotation = false;
        }
        else
        {
            const uint32_t lifeState = GetLifeState();
            if (lifeState != 0 && lifeState != 5)
            {
                Actor_SetLooking(this, GetPitch() + rotation.x);
                Actor_ModBanking(this, rotation.y);
            }
            else if (this == TESObjectREFR_pPlayerRefr)
            {
                const float reversedPitch = -rotation.x;
                Actor_SetLooking(this, reversedPitch + GetPitch());
            }
        }

        const NiPoint3 previousPosition = GetPositionPoint();
        if (!TESObjectREFR_GetNoCollision(this) && (this != TESObjectREFR_pPlayerRefr || !TES_bCollisionDisable))
        {
            Actor_Move(this, deltaTime, translation, true);
        }
        else
        {
            const float heading = GetHeading();
            float pitch = Actor_GetLooking(this);
            if (this == TESObjectREFR_pPlayerRefr && PlayerCharacter_GetUnderAIControl(pPlayer_2))
                pitch = 0.0f;
            NiMatrix3 orientation;
            NiMatrix3_FromEulerAnglesZXY(&orientation, heading, pitch, 0.0f);
            SetPosition(GetPosition() + orientation * translation, true);
            if (UsesAngleUpdate())
            {
                Actor_SetRotation(this, NiPoint3(pitch, 0.0f, heading));
            }
        }

        const uint32_t lifeState = GetLifeState();
        if ((lifeState == 0 || lifeState == 5) && !bhkCharacterController_bUseCharacterRBS_uValue_str && GetProcess())
        {
            const float turnSpeed = AIProcess_GetDirection(GetProcess());
            const float speed = AIProcess_GetDesiredSpeed(GetProcess());
            MotionRecord record;
            FillRecord(record, TESObjectREFR_GetOrientation(), translation, speed, turnSpeed);
            record.positionChange = GetPositionPoint() - previousPosition;
            record.heading = GetHeading();
            uint64_t result = 0;
            if (BuildMotionResult(&record, deltaTime, &result))
                ApplyMotionResult(&result);
        }
    }
    else
    {
        float sine;
        float cosine;
        DirectX_XMScalarSinCos(&sine, &cosine, -GetHeading());
        NiMatrix3 orientation;
        const __m128 cosineLane = _mm_set_ss(cosine);
        const __m128 sineLane = _mm_set_ss(sine);
        orientation.rows[0] = _mm_unpacklo_ps(cosineLane, sineLane);
        orientation.rows[1] = _mm_mul_ps(_mm_shuffle_ps(orientation.rows[0], orientation.rows[0], 0xe1), DirectX_g_XMNegateX);
        orientation.rows[2] = DirectX_g_XMIdentityR2;
        TESObjectREFR_SetLocationOnReference(this, GetPosition() + orientation * translation);
    }
}
}   // namespace ns_Actor_ApplyMovementDelta

// @f4 0x140dbd0e0
void Actor_CheckInCombat(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void Actor_UpdateCombatControllerSettings(char* self)
{
    char* value1 = *reinterpret_cast<char**>(self);
    uint8_t result2 = (*reinterpret_cast<uint8_t (***)(char*)>(self))[254](self);
    if (result2 != 0) {
        Actor_CheckInCombat(self);
    }
}

// @f4 0x140dbd110
namespace ns_Actor_UpdateFadeSettings {
// src: RTTI (Actor). Virtual slot 295: marks the given target (flag 0x40000 at +0x300) unless the data from
// virtual slot 140 exists and has its bit 39 (+0x108) clear, in which case the mark is removed. Real names unknown.

struct SlotData
{
    bool IsBit39Set() const { return (bits >> 39) & 1; }

    char unk000[0x108];
    uint64_t bits;   // 108
};

struct Target
{
    void SetMarked(bool marked)
    {
        if (marked)
            flags |= 0x40000;
        else
            flags &= ~0x40000u;
    }

    char unk000[0x300];
    uint32_t flags;   // 300
};

// src: RTTI (Actor)
class Actor
{
public:
    virtual void Unk000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk005();
    virtual void Unk006();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Unk050();
    virtual void Unk051();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void Unk076();
    virtual void Unk077();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void Unk112();
    virtual void Unk113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void Unk139();
    virtual SlotData* GetSlotData();   // slot 140
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void Unk161();
    virtual void Unk162();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void Unk179();
    virtual void Unk180();
    virtual void Unk181();
    virtual void Unk182();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual void IsDead();
    virtual void ProcessInWater();
    virtual void ApplyCurrent();
    virtual void GetDecalGroup();
    virtual void InitDefaultWornImpl();
    virtual void HasKeywordHelper();
    virtual void PlayPickUpSound();
    virtual void GetHeading();
    virtual void SetAvoidanceDisabled();
    virtual void DrawWeaponMagicHands();
    virtual void SetPosition();
    virtual void KillDying();
    virtual void Resurrect();
    virtual void PutActorInChairBedQuick();
    virtual void PutActorOnMountQuick();
    virtual void Update();
    virtual void UpdateNoAI();
    virtual void UpdateMotionDrivenState();
    virtual void UpdateCharacterControllerSimulationSettings();
    virtual void PotentiallyFixRagdollState();
    virtual void UpdateNonRenderSafe();
    virtual void ShouldHandleEquipNow();
    virtual void SetCrimeGoldValue();
    virtual void ModCrimeGoldValue();
    virtual void RemoveCrimeGoldValue();
    virtual void GetCrimeGoldValue();
    virtual void GoToPrison();
    virtual void ServePrisonTime();
    virtual void PayFine();
    virtual void GetCurrentEyeLevel();
    virtual void SetInDialoguewithPlayer();
    virtual void GetCannibal();
    virtual void SetCannibal();
    virtual void GetVampireFeed();
    virtual void SetVampireFeed();
    virtual void InitiateVampireFeedPackage();
    virtual void InitiateCannibalPackage();
    virtual void GetEyeHeading();
    virtual void GetEyeAngles();
    virtual void GetEyeVector();
    virtual void SetRefraction();
    virtual void GetAcrobatics();
    virtual void Get3DUpdateFlag();
    virtual void DropObject();
    virtual void PickUpObject();
    virtual void AttachArrow();
    virtual void DetachArrow();
    virtual void ReloadWeapon();
    virtual void UseAmmo();
    virtual void CalculateCachedOwnerIsInCombatantFaction();
    virtual void GetCombatGroup();
    virtual void SetCombatGroup();
    virtual void CheckValidTarget();
    virtual void InitiateDialogue();
    virtual void EndDialogue();
    virtual void SetUpTalkingActivatorActor();
    virtual void InitiateFlee();
    virtual void InitiateGetUpPackage();
    virtual void PutCreatedPackage();
    virtual void UpdateAlpha();
    virtual void SetAlpha();
    virtual void GetAlpha();
    virtual void IsInCombat();
    virtual void UpdateCombat();
    virtual void StopCombat();
    virtual void GetUsesAttackPercents();
    virtual void GetPowerAttackPercent();
    virtual void WeaponSwingCallBack();
    virtual void SetActorStartingPosition();
    virtual void SetLifeState();
    virtual void HasBeenAttacked();
    virtual void SetBeenAttacked();
    virtual void UseSkill();
    virtual void IsAtPoint();
    virtual void IsInFaction();
    virtual void HasPerkEntries();
    virtual void ForEachPerkEntry();
    virtual void ApplyPerksFromBase();
    virtual void StartPowerAttackCoolDown();
    virtual void IsPowerAttackCoolingDown();
    virtual void HandleHealthDamage();
    virtual void QSpeakingDone();
    virtual void SetSpeakingDone();
    virtual void CalculateLOSLocation();
    virtual void CreateMovementController();
    virtual void ShouldPivotToFaceCamera();
    virtual void GetSpeakingAnimArchType();
    virtual void KillImpl();
    virtual void DoReparentWeapon();
    virtual void DrinkPotion();
    virtual void CheckCast();
    virtual void CheckTempModifiers();
    virtual void SetLastRiddenMount();
    virtual void QLastRiddenMount();
    virtual void CalculateCachedOwnerIsUndead();
    virtual void CalculateCachedOwnerIsNPC();
    virtual void SetSneaking();
    virtual void ResetHavokPhysics();
    virtual void ShouldDoCharacterUpdate();
    virtual void GetAnimationCanBeInterpolated();
    virtual void GetResponseString();
    virtual void ModifyMovementData();
    virtual void UpdateCombatControllerSettings();
    virtual void UpdateTargetMark(Target* target);   // slot 295
};

void Actor::UpdateTargetMark(Target* target)
{
    if (target) {
        SlotData* data = GetSlotData();
        bool marked = true;
        if (data)
            marked = data->IsBit39Set();
        target->SetMarked(marked);
    }
}
}   // namespace ns_Actor_UpdateFadeSettings

// @f4 0x140dbd1f0
namespace ns_Actor_ComputeMovementType {
class BGSMovementType;

namespace Movement {
struct TypeData;
}

class TESRace {
public:
    bool GetMovementTypeDataForMovementType(const BGSMovementType* apMovementType, Movement::TypeData& arMovementTypeData) const;
};

class Actor {
protected:
    bool ComputeMovementType(const BGSMovementType* apBaseType, Movement::TypeData& arRetMovementTypeData) const;
    void ModifyMovementTypeBasedOnCurrentState(Movement::TypeData& arMovementTypeData) const;

public:
    uint8_t pad000[0x418];
    TESRace* pRace;   // +0x418
};

// Fills the movement type data the race gives for the base type, adjusted for the actor's current state.
// src: PC_PDB_2019 0x140dbd1f0
bool Actor::ComputeMovementType(const BGSMovementType* apBaseType, Movement::TypeData& arRetMovementTypeData) const {
    bool bResult = false;
    if (pRace && apBaseType) {
        bResult = pRace->GetMovementTypeDataForMovementType(apBaseType, arRetMovementTypeData);
        if (bResult) {
            ModifyMovementTypeBasedOnCurrentState(arRetMovementTypeData);
        }
    }
    return bResult;
}
}   // namespace ns_Actor_ComputeMovementType

// @f4 0x140dbd260
namespace ns_Actor_ComputeMotionFeedbackSpeedAndDirection {
extern bool bFeedbackToGraphFromCharacterControllerS_uValue_str;

extern bool AIProcess_ComputeMotionFeedbackSpeedAndDirection(void* object);

class AIProcess;
struct Actor
{
    uint8_t unknown000[0x300];
    AIProcess* pCurrentProcess;
};

bool Actor_ComputeMotionFeedbackSpeedAndDirection(Actor* object)
{
    void* field = object->pCurrentProcess;
    if (field == nullptr)
        return false;
    if (bFeedbackToGraphFromCharacterControllerS_uValue_str)
        return AIProcess_ComputeMotionFeedbackSpeedAndDirection(field);
    return false;
}
}   // namespace ns_Actor_ComputeMotionFeedbackSpeedAndDirection

// @f4 0x140dbd290
namespace ns_Actor_UpdateFeedbackGraphSpeedAndDirection {
void AIProcess_SetDesiredSpeed(char*, float);
void AIProcess_SetDirection(char*, float);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t Actor_UpdateFeedbackGraphSpeedAndDirection(char* self, char* arData)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x300));
    bool value2 = value1 != 0;
    if (value2 != 0) {
        float value3 = *reinterpret_cast<float*>(arData);
        AIProcess_SetDesiredSpeed(value1, value3);
        char* value5 = *reinterpret_cast<char**>((self + 0x300));
        float value6 = *reinterpret_cast<float*>((arData + 0x4));
        AIProcess_SetDirection(value5, value6);
    }
    return value2;
}
}   // namespace ns_Actor_UpdateFeedbackGraphSpeedAndDirection

// @f4 0x140dbd490
namespace ns_Actor_ProcessEvent_BSActiveGraphIfInactiveEvent {
class Actor;

int Actor_ProcessEvent_BSActiveGraphIfInactiveEvent(const Actor*)
{
    return 0;
}
}   // namespace ns_Actor_ProcessEvent_BSActiveGraphIfInactiveEvent

// @f4 0x140dbd6c0
uint64_t AIProcess_QueueUpdateMovmentTypeCache(uint64_t, uint8_t);

uint32_t Actor_ProcessEvent_BSMovementDataChangedEvent(uint64_t self)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x1c8);
    if (value1 == 0) {
        return 0;
    }
    AIProcess_QueueUpdateMovmentTypeCache(value1, 1);
    return 0;
}

// @f4 0x140dbd6f0
namespace ns_Actor_ProcessEvent_BGSInventoryListEvent {
void TESObjectREFR_ProcessEvent_BGSInventoryListEvent();

void Actor_ProcessEvent_BGSInventoryListEvent(void)
{
    TESObjectREFR_ProcessEvent_BGSInventoryListEvent();
    return;
}
}   // namespace ns_Actor_ProcessEvent_BGSInventoryListEvent

// @f4 0x140dbd700
void AIProcess_DeactivateSubGraphIdleManagerRoot(char*, char*, char*);
void AIProcess_ActivateSubGraphIdleManagerRoot(char*, char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t Actor_ProcessEvent_BSSubGraphActivationUpdate(char* self, char* arEventC)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x1B8));
    if (value1 != 0) {
        uint8_t value2 = *reinterpret_cast<uint8_t*>((arEventC + 0x8));
        if (value2 != 0) {
            AIProcess_ActivateSubGraphIdleManagerRoot(value1, (self - 0x148), arEventC);
            return 0;
        }
        AIProcess_DeactivateSubGraphIdleManagerRoot(value1, (self - 0x148), arEventC);
        return 0;
    }
    return 0;
}

// @f4 0x140dbe7b0
namespace ns_Actor_ProcessEvent_bhkCharacterStateChangeEvent {
class BSFixedString {
public:
  const char *data;
  BSFixedString() throw();
  ~BSFixedString() throw();
};
class TESIdleForm;
class TESObjectREFR;

class ActionInput {
public:
  enum ACTIONPRIORITY { Normal = 2 };
  struct Data {
    union {
      float f;
      unsigned u;
    };
    Data(float value) : f(value) {}
  };

protected:
  ActionInput(ACTIONPRIORITY, TESObjectREFR *, BGSAction *, TESObjectREFR *,
              Data) throw();

public:
  virtual ~ActionInput() throw();
  virtual void *GetSourceContext() const;
  virtual void *GetTargetContext() const;
  virtual void *GetSourceObject() const;
  TESObjectREFR *spRef;
  TESObjectREFR *spTargetRef;
  BGSAction *pAction;
  unsigned ePriority;
  Data ActionData;
};
class ActionOutput {
public:
  BSFixedString AnimEvent, TargetAnimEvent;
  unsigned iResult;
  TESIdleForm *pSequence;
  const TESIdleForm *pAnimObjIdle;
  unsigned uiSequenceIndex;
  ActionOutput() throw()
      : iResult(0), pSequence(0), pAnimObjIdle(0), uiSequenceIndex(0) {}
};
class BGSActionData : public ActionInput, public ActionOutput {
public:
  virtual ~BGSActionData() throw() {}
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt() throw();
  unsigned uiFlags;
  BGSActionData(ACTIONPRIORITY priority, TESObjectREFR *source, BGSAction *action,
                TESObjectREFR *target, Data data) throw()
      : ActionInput(priority, source, action, target, data), uiFlags(0) {}
};
class TESActionData : public BGSActionData {
public:
  virtual void *GetSourceContext() const;
  virtual void *GetTargetContext() const;
  virtual void *GetSourceObject() const;
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt() throw();
  TESActionData(ACTIONPRIORITY priority, TESObjectREFR *source, BGSAction *action,
                TESObjectREFR *target, Data data) throw()
      : BGSActionData(priority, source, action, target, data) {}
};

extern BGSDefaultObjectManager &BSTSingletonImplicit_BGSDefaultObjectManager_QInstance() throw();

class bhkCharacterController {
public:
  char state[0x178];
  float fVelocityTime;
};
class AIProcess {
public:
  bhkCharacterController *GetCharController() throw();
};
class IAnimationGraphManagerHolder {
public:
  void *vtable;
  bool SetGraphVariable(const BSFixedString &arVariable, float afValue) throw();
};

enum BSEventNotifyControl { BSEventNotifyControl_Continue = 0 };
template <class T> class BSTEventSink {
public:
  virtual ~BSTEventSink() {}
  virtual BSEventNotifyControl ProcessEvent(const T &, BSTEventSource<T> *) = 0;
};
class bhkCharacterStateChangeEvent {
public:
  unsigned eFrom;
  unsigned eTo;
};
class TESObjectREFR {
public:
  virtual ~TESObjectREFR();
  char formData[0x48 - 8];
  IAnimationGraphManagerHolder animGraphHolder;
  char refData[0x160 - 0x50];
};
extern BSFixedString FixedStrings_strVelocityZ;
extern float fHk2BSScaleSC_Actor;

class Actor : public TESObjectREFR,
              public BSTEventSink<bhkCharacterStateChangeEvent> {
public:
  char actorData[0x300 - 0x168];
  AIProcess *pCurrentProcess;
  bhkCharacterController *GetCharController() const {
    return pCurrentProcess ? pCurrentProcess->GetCharController() : 0;
  }

protected:
  virtual BSEventNotifyControl
  ProcessEvent(const bhkCharacterStateChangeEvent &arEventC,
               BSTEventSource<bhkCharacterStateChangeEvent> *);
};

// src: PC_PDB_2019 0x140dbe7b0
BSEventNotifyControl
Actor::ProcessEvent(const bhkCharacterStateChangeEvent &arEventC,
                    BSTEventSource<bhkCharacterStateChangeEvent> *) {
  if (arEventC.eTo == 0 &&
      (arEventC.eFrom == 1 || arEventC.eFrom == 2 || arEventC.eFrom == 6)) {
    bhkCharacterController *controller = GetCharController();
    if (controller)
      animGraphHolder.SetGraphVariable(
          FixedStrings_strVelocityZ, fHk2BSScaleSC_Actor * controller->fVelocityTime);
    BGSDefaultObjectManager &defaults = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
    TESActionData actionData(ActionInput::Normal, this, defaults.objects[46], 0,
                             ActionInput::Data(0));
    actionData.DoIt();
  } else if ((arEventC.eFrom == 0 || arEventC.eFrom == 6) && arEventC.eTo == 2) {
    BGSDefaultObjectManager &defaults = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
    TESActionData actionData(ActionInput::Normal, this, defaults.objects[45], 0,
                             ActionInput::Data(0));
    actionData.DoIt();
  }
  return BSEventNotifyControl_Continue;
}
}   // namespace ns_Actor_ProcessEvent_bhkCharacterStateChangeEvent

// @f4 0x140dbe9a0
namespace ns_Actor_ReparentWeaponHelper {
class NiAVObject_x {
public:
    virtual void v0();
    virtual void DeleteThis();
    volatile long refCount_pad;
};


inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

template <class T> struct NiPtr {
    T* p;
    NiPtr(T* o) : p(o) { if (p) _InterlockedIncrement(&p->refCount); }
    ~NiPtr() { T* o = p; if (o && AtomicDecrement(&o->refCount) == 0) o->DeleteThis(); }
};

class NiNode : public NiRefObj {
public:
    virtual void s2();  virtual void s3();  virtual void s4();  virtual void s5();
    virtual void s6();  virtual void s7();  virtual void s8();  virtual void s9();
    virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13();
    virtual void s14(); virtual void s15(); virtual void s16(); virtual void s17();
    virtual void s18(); virtual void s19(); virtual void s20(); virtual void s21();
    virtual void s22(); virtual void s23(); virtual void s24(); virtual void s25();
    virtual void s26(); virtual void s27(); virtual void s28(); virtual void s29();
    virtual void s30(); virtual void s31(); virtual void s32(); virtual void s33();
    virtual void s34(); virtual void s35(); virtual void s36(); virtual void s37();
    virtual void s38(); virtual void s39(); virtual void s40(); virtual void s41();
    virtual void s42(); virtual void s43(); virtual void s44(); virtual void s45();
    virtual void s46(); virtual void s47(); virtual void s48(); virtual void s49();
    virtual void s50(); virtual void s51(); virtual void s52(); virtual void s53();
    virtual void s54(); virtual void s55(); virtual void s56(); virtual void s57();
    virtual void s58(); virtual void s59(); virtual void s60(); virtual void s61();
    virtual void s62();
    virtual void DetachChildAt(unsigned int i);
    char pad[0x128 - 0x10];
    NiRefObj** children;
    char pad2[0x132 - 0x130];
    unsigned short childCount;
};

class BipedAnim;
template <class T, class P> class BSTSmartPointer;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class P> class BSTSmartPointer { public: T* pPtr; };

class TESObjectWEAP { public: char pad[0x2cf]; unsigned char weaponType; };
class Actor;
class AIProcess {
public:
    NiNode* GetWeaponBone(const Actor& a, const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& b, BGSEquipIndex i);
};

extern "C" void DeferredDeleter_Add_NiAVObject(NiPtr<NiRefObj>* p);

class Actor {
public:
    char pad[0x300];
    AIProcess* pCurrentProcess;
    void ReparentWeaponHelper(const TESObjectWEAP* apWeapon, BGSEquipIndex aEquipIndex, bool abWeaponDrawn, const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& arspBiped);
};

// src: PC_PDB_2019 0x140dbe9a0
void Actor::ReparentWeaponHelper(const TESObjectWEAP* apWeapon, BGSEquipIndex aEquipIndex, bool abWeaponDrawn, const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& arspBiped)
{
    if (apWeapon && arspBiped.pPtr && pCurrentProcess && apWeapon->weaponType == 7 && !abWeaponDrawn) {
        NiNode* node = pCurrentProcess->GetWeaponBone(*this, arspBiped, aEquipIndex);
        if (node) {
            for (unsigned int i = 0; i < node->childCount; ++i) {
                NiRefObj* child = node->children[i];
                if (child) {
                    { NiPtr<NiRefObj> hold(child);
                    DeferredDeleter_Add_NiAVObject(&hold); }
                    node->DetachChildAt(i);
                }
            }
        }
    }
}
}   // namespace ns_Actor_ReparentWeaponHelper

// @f4 0x140dc1280
namespace ns_Actor_WornArmorChanged {
extern "C" void TESNPC_InitWornObject(void* self, void* a, void* b);

struct Actor {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t mLock;
    uint64_t pSinksA_pBuffer;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t pParentCell;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t data_pObjectReference;
};

extern "C" void Actor_WornArmorChanged(Actor* self, void** param)
{
    if (*param != nullptr) {
        void* vtable = *reinterpret_cast<void**>(self);
        typedef void* (*VFunc)(void*);
        void* result = reinterpret_cast<VFunc>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtable) + 0x510))(self);
        if (*reinterpret_cast<void**>(result) != nullptr) {
            TESNPC_InitWornObject(reinterpret_cast<void*>(self->data_pObjectReference), result, param);
        }
    }
}
}   // namespace ns_Actor_WornArmorChanged

// @f4 0x140dc12d0
uint64_t TESObjectREFR_SendContainerChangedEvent_uint(uint64_t, uint64_t, uint64_t, uint64_t, uint32_t, uint32_t, uint16_t);
uint64_t CombatController_SetInventoryDirty(uint64_t, uint8_t);

uint64_t Actor_SendContainerChangedEvent(uint64_t self, uint64_t apOldContainer, uint64_t apNewContainer, uint64_t apBaseObject, uint64_t aiCount, uint64_t auiReferenceFormID, uint64_t ausUniqueID)
{
    const uint64_t callResult1 = TESObjectREFR_SendContainerChangedEvent_uint(self, apOldContainer, apNewContainer, apBaseObject, static_cast<uint32_t>(aiCount), static_cast<uint32_t>(auiReferenceFormID), static_cast<uint16_t>(static_cast<uint32_t>(static_cast<uint16_t>(ausUniqueID))));
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x328);
    if (value2 == 0) {
        return callResult1;
    }
    return CombatController_SetInventoryDirty(value2, 1);
}

// @f4 0x140dc1320
namespace ns_Actor_GetUpdateTimeSinceLastUpdate {
enum CALENDAR_MONTH {};

class Calendar {
public:
    CALENDAR_MONTH GetMonth() const;
    unsigned int GetYear() const;
    float GetTimeScale() const;
};

// Calendar singleton and the calendar/process accessors without a bound name yet
extern Calendar* BSTSingletonSDMBase_pinstanceS_Calendar;
float Calendar_GetHour(const Calendar* calendar);   // hour of day
char Calendar_GetDay(const Calendar* calendar);    // day of month


int AIProcess_GetProcessedYear(const AIProcess* process);  // processed year

class Actor {
public:
    float GetUpdateTimeSinceLastUpdate();

    uint64_t unk0;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t pSinksA_pBuffer;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t pParentCell;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t data_pObjectReference;
    uint64_t unke8;
    uint64_t pLoadedData;
    uint64_t pInventoryList;
    uint64_t spExtraList_pPtr;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t pPostUpdateDispelList;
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
    uint64_t unk180;
    uint64_t unk188;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t pEditorLocForm;
    uint64_t pEditorLocation;
    AIProcess* pCurrentProcess;  // +0x300
};

// src: PC_PDB_2019 0x140dc1320
float Actor::GetUpdateTimeSinceLastUpdate()
{
    float lastHour = pCurrentProcess ? pCurrentProcess->fHourLastProcessed : -1.0f;
    float hour = Calendar_GetHour(BSTSingletonSDMBase_pinstanceS_Calendar);
    int processedDay = pCurrentProcess ? pCurrentProcess->GetProcessedDay() : -1;
    int processedMonth = pCurrentProcess ? pCurrentProcess->GetProcessedMonth() : -1;
    int processedYear = pCurrentProcess ? AIProcess_GetProcessedYear(pCurrentProcess) : -1;
    int day = Calendar_GetDay(BSTSingletonSDMBase_pinstanceS_Calendar);
    int month = BSTSingletonSDMBase_pinstanceS_Calendar->GetMonth();
    float elapsed = 0.0f;
    if (BSTSingletonSDMBase_pinstanceS_Calendar->GetYear() == (unsigned int)processedYear && month == processedMonth) {
        elapsed = hour;
        if (processedDay != day)
            elapsed += 24.0f;
        elapsed -= lastHour;
    }
    return elapsed * 100.0f * 60.0f / BSTSingletonSDMBase_pinstanceS_Calendar->GetTimeScale();
}
}   // namespace ns_Actor_GetUpdateTimeSinceLastUpdate

// @f4 0x140dc2180
namespace ns_Actor_GetBestDefaultHeadTrackTarget {
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void deleteThis();
  long refs;
  void releaseHandle() {
    long remaining = _InterlockedDecrement(&refs);
    if (!(remaining & 1023))
      deleteThis();
  }
};
struct Actor {
  char form[0x20];
  BSHandleRefObject handle;
  void retain() { _InterlockedIncrement(&handle.refs); }
  void release() { handle.releaseHandle(); }
};
struct ActorPtr {
  Actor *ptr;
  void assign(Actor *const &other) {
    Actor *old = ptr;
    if (old != other) {
      if (other)
        other->retain();
      ptr = other;
      if (old)
        old->release();
    }
  }
};
struct ActorHandle {
  unsigned id;
  void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(ActorPtr *);
};
struct ProcessLists {
  char processState[0x40];
  ActorHandle *handles;
  size_t capacity;
  unsigned count;
};
struct TargetQuery;
struct TargetVisitor {
  TargetQuery *query;
  float *score;
  ActorPtr *best;
  unsigned Actor_lambda_f5c7c855_operator_call(unsigned, unsigned *);
};
struct TargetEntry {
  unsigned key, value;
  TargetEntry *next;
};
struct TargetIterator {
  static bool empty(TargetEntry *it, TargetEntry *end) {
    return it < end && !it->next;
  }
};
struct ReadLock {
  unsigned owner, count;
};
void BSReadWriteLock_LockForRead(ReadLock *);
void BSReadWriteLock_UnlockRead(ReadLock *);
struct ReadGuard {
  ReadLock *held;
  ReadGuard(ReadLock &l) : held(&l) { BSReadWriteLock_LockForRead(held); }
  void release() {
    if (held) {
      BSReadWriteLock_UnlockRead(held);
      held = 0;
    }
  }
};
struct EntryMap {
  char flags[12];
  unsigned capacity;
  char allocator[0x18];
  TargetEntry *entries;
};
struct TargetTable {
  ReadLock lock;
  EntryMap map;
};
struct TargetManager {
  char state[0x230];
  TargetTable table;
};
extern Actor *pPlayer_2;
extern ProcessLists *BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern TargetManager *pLoadedReferenceCollection;
struct TargetQuery {
  bool Actor_CanHeadTrack(Actor *, bool);
  float Actor_ComputeTargetDesirability(Actor *);
  void Actor_GetBestDefaultHeadTrackTarget(ActorPtr &result);
};
void TargetQuery::Actor_GetBestDefaultHeadTrackTarget(ActorPtr &result) {
  float score = -1.0f;
  ActorPtr best = {0};
  if (pPlayer_2 && Actor_CanHeadTrack(pPlayer_2, true)) {
    float weight = Actor_ComputeTargetDesirability(pPlayer_2);
    if (weight > score) {
      score = weight;
      Actor *player = pPlayer_2;
      best.assign(player);
    }
  }
  for (unsigned i = 0; i < BSTSingletonSDMBase_pinstanceS_ProcessLists->count; ++i) {
    ActorHandle &id = BSTSingletonSDMBase_pinstanceS_ProcessLists->handles[i];
    ActorPtr actor = {0};
    id.BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(&actor);
    Actor *resolved = actor.ptr;
    if (resolved) {
      if (Actor_CanHeadTrack(resolved, true)) {
        float weight = Actor_ComputeTargetDesirability(resolved);
        if (weight > score) {
          score = weight;
          Actor *old = best.ptr;
          if (old != resolved) {
            resolved->retain();
            resolved = actor.ptr;
            best.ptr = resolved;
            if (old) {
              old->release();
              resolved = actor.ptr;
            }
          }
        }
      }
      resolved->release();
    }
  }
  TargetVisitor visit = {this, &score, &best};
  TargetTable *table = &pLoadedReferenceCollection->table;
  ReadGuard guard(table->lock);
  EntryMap &map = table->map;
  TargetEntry *it = 0, *limit = 0;
  if (map.entries) {
    it = map.entries;
    limit = it + map.capacity;
    while (TargetIterator::empty(it, limit))
      ++it;
  }
  TargetEntry *end = map.entries ? map.entries + map.capacity : 0;
  unsigned action = 1;
  while (it != end && action == 1) {
    unsigned key = it->key;
    unsigned value = it->value;
    action = visit.Actor_lambda_f5c7c855_operator_call(key, &value);
    do {
      ++it;
    } while (it < limit && !it->next);
  }
  guard.release();
  if (best.ptr) {
    Actor *selected = best.ptr;
    result.assign(selected);
  }
  if (best.ptr)
    best.ptr->release();
}
}   // namespace ns_Actor_GetBestDefaultHeadTrackTarget

// @f4 0x140dc2420
namespace ns_Actor_GetMaxHeadTrackDistance {
// src: PC_PDB_2019 0x140dc2420
// Actor::GetMaxHeadTrackDistance() const

extern "C" {
    extern void* const KeywordActorTypeDogDO_SC_pForm;
    extern float fAIMaxHeadTrackDistanceFar_uValue_str;
    extern float fAIMaxLargeCreatureHeadTrackDistance_uValue_str;
    extern float fAIMaxHeadTrackDistance_uValue_str;
}

class TBO_InstanceData;

struct ExtraDataList
{
    TBO_InstanceData* GetInstanceData() const;
};

struct HeadTrackerVtbl
{
    char pad[8];
    bool (*Check)(const void* obj, void* data, TBO_InstanceData* instance);
};

struct HeadTracker
{
    HeadTrackerVtbl* vtbl;
};

struct TESRace
{
    char pad[0x1ac];
    int Data_eRaceSize;
};

struct Actor
{
    char pad0[0x50];
    HeadTracker headTracker;          // 0x50
    char pad1[0xa8];
    ExtraDataList* extraDataList;     // 0x100
    char pad2[0x310];
    TESRace* actorData;             // 0x418

protected:
    float GetMaxHeadTrackDistance() const;
};

float Actor::GetMaxHeadTrackDistance() const
{
    void* data = KeywordActorTypeDogDO_SC_pForm;
    if (data)
    {
        TBO_InstanceData* instance = extraDataList->GetInstanceData();
        const HeadTracker* tracker = &headTracker;
        if (tracker->vtbl->Check(tracker, data, instance))
            return fAIMaxHeadTrackDistanceFar_uValue_str;
    }
    if (actorData->Data_eRaceSize == 3)
        return fAIMaxLargeCreatureHeadTrackDistance_uValue_str;
    return fAIMaxHeadTrackDistance_uValue_str;
}
}   // namespace ns_Actor_GetMaxHeadTrackDistance

// @f4 0x140dc24e0
namespace ns_Actor_CreateActorMover {
struct Actor;
class ActorMover;

struct Actor
{
	char pad00[0x308];
	ActorMover* pActorMover;
};

class ActorMover
{

public:
	virtual void V0(unsigned int);
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void*, void*);
unsigned __int64 ActorMover_ctor(unsigned __int64, Actor*);

void Actor_CreateActorMover(Actor* apThis)
{
	ActorMover* p3082 = apThis->pActorMover;
	if (p3082)
	{
	p3082->V0(1);
	}
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	unsigned __int64 r2 = (unsigned __int64)MemoryManager_Instance_cbuffer.Allocate(0x10, 0, false);
	if (r2)
	{
	unsigned __int64 r3 = ActorMover_ctor(r2, apThis);
	apThis->pActorMover = (ActorMover*)r3;
	return;
	}
	apThis->pActorMover = 0;
}
}   // namespace ns_Actor_CreateActorMover

// @f4 0x140dc2570
namespace ns_Actor_DestroyActorMover {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void Actor_DestroyActorMover(char* self)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x308));
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(value1);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value1))[0](value1, 1);
        *reinterpret_cast<char**>((self + 0x308)) = 0;
    }
}
}   // namespace ns_Actor_DestroyActorMover

// @f4 0x140dc2850
namespace ns_Actor_ShouldRespondToActorCollision {
class MovementMessageActorCollision;
class Actor;
class TESRace;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    bool operator==(const BSUntypedPointerHandle& arOther) const { return uiHandle == arOther.uiHandle; }
    unsigned int uiHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    typedef T ObjectType;
};

template <class Manager>
class BSPointerHandleSmartPointer : public NiPointer<typename Manager::ObjectType> {};

class AIProcess
{
public:
    BSPointerHandle<TESObjectREFR> GetFollowTarget();
    unsigned char GetProcessLevel() const { return ucProcessLevel; }
    char cPad000[0xdf];
    unsigned char ucProcessLevel;   // 0xdf
};

class TESRace
{
public:
    char cPad000[0x1ac];
    int iUnknown1AC;                // 0x1ac
};

namespace PowerArmor
{
    TESRace* GetPowerArmorRace();
}

class Actor
{
public:
    virtual bool ShouldRespondToActorCollision(const MovementMessageActorCollision&,
        const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> >&) const;
    bool IsRunning() const;
    bool GetGhost() const;
    bool GetMoving() const;
    char cPad008[0x2f8];
    AIProcess* pCurrentProcess;     // 0x300
    char cPad308[0x110];
    TESRace* pRace;                 // 0x418
};

extern const BSPointerHandle<TESObjectREFR> hPlayer_2;
extern "C" void AIProcess_EndBumpTimer(AIProcess*);

typedef void* (__fastcall* PFN_VirtPtr)(const void*);
typedef bool  (__fastcall* PFN_VirtBool)(const void*);

// src: PC_PDB_2019 0x140dc2850
bool Actor::ShouldRespondToActorCollision(const MovementMessageActorCollision&,
    const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> >& aspOtherActor) const
{
    if (!pCurrentProcess)
        goto fail;
    {
        unsigned int uiLevel = pCurrentProcess->ucProcessLevel;
        if (uiLevel == 0 && uiLevel < 1u)
            ;
        else
            goto fail;
    }
    if (((PFN_VirtPtr)(*(void***)this)[0x2e0 / 8])(this))
        goto fail;
    if (IsRunning())
        goto fail;
    if (GetGhost())
        goto fail;
    if (((PFN_VirtBool)(*(void***)this)[0x7f0 / 8])(this))
        goto fail;
    if (!aspOtherActor.m_pObject)
        goto fail;
    if (!(pCurrentProcess->GetFollowTarget() == hPlayer_2
        || !pRace || pRace->iUnknown1AC < 2
        || ((PFN_VirtPtr)(*(void***)this)[0x488 / 8])(this) == PowerArmor::GetPowerArmorRace()))
        goto fail;
    {
        const char* pState = (const char*)aspOtherActor.m_pObject + 0x128;
        if (((PFN_VirtBool)(*(void***)pState)[0xf8 / 8])(pState))
            return true;
        if (!GetMoving())
            return true;
        goto retfalse;
    }
fail:
    AIProcess_EndBumpTimer(pCurrentProcess);
retfalse:
    return false;
}
}   // namespace ns_Actor_ShouldRespondToActorCollision

// @f4 0x140dc2980
namespace ns_Actor_DoSetSitSleepState {
// src: PC_PDB_2019 0x140dc2980
// Actor::DoSetSitSleepState(SIT_SLEEP_STATE aeState)

enum SIT_SLEEP_STATE {
    SIT_SLEEP_STATE_0 = 0,
    SIT_SLEEP_STATE_1 = 1,
    SIT_SLEEP_STATE_2 = 2,
    SIT_SLEEP_STATE_3 = 3,
    SIT_SLEEP_STATE_4 = 4,
    SIT_SLEEP_STATE_5 = 5,
    SIT_SLEEP_STATE_6 = 6,
    SIT_SLEEP_STATE_7 = 7,
    SIT_SLEEP_STATE_8 = 8,
};

class Actor;

class AIProcess {
public:
    void SetStartedFurnitureAnimation() const;
    void SetEyeTrackingState(bool abState, Actor* apActor);
};

// The vtable of the complete object at this - 0x128. The predicate lives at a
// fixed byte offset in that table, not at a low virtual slot.
typedef bool (*IsEyeFn)(void* apObject, int aiArg);
struct RefrVTable {
    char pad[0x600];
    IsEyeFn isEyeTarget;
};
struct RefrBase {
    RefrVTable* vtbl;
};

class Actor {
protected:
    virtual bool DoSetSitSleepState(SIT_SLEEP_STATE aeState);

public:
    unsigned int m_formState;     // +0x08
    unsigned int m_sitSleepFlags; // +0x0c

private:
    char m_pad10[0x1a8 - 0x10];

public:
    unsigned int m_aiFlags;       // +0x1a8

private:
    char m_pad1ac[0x1d8 - 0x1ac];

public:
    AIProcess* m_pAIProcess;      // +0x1d8

private:
    char m_pad1e0[0x314 - 0x1e0];

public:
    unsigned int m_extraFlags;    // +0x314
};

extern "C" {
    extern char lambda_1472f570_operator_call_helper[];
    extern void* const pSaveLoadGame;
}

bool Actor::DoSetSitSleepState(SIT_SLEEP_STATE aeState)
{
    bool result = true;
    switch (aeState) {
    case SIT_SLEEP_STATE_0:
        m_extraFlags |= 0x400000;
        m_sitSleepFlags &= ~0xc0000u;
        break;
    case SIT_SLEEP_STATE_1:
    case SIT_SLEEP_STATE_2:
        {
            AIProcess* pProcess = m_pAIProcess;
            if (pProcess && aeState == SIT_SLEEP_STATE_2)
                pProcess->SetStartedFurnitureAnimation();
        }
        m_sitSleepFlags &= ~0x80000u;
        m_sitSleepFlags |= 0x40000u;
        break;
    case SIT_SLEEP_STATE_3:
    case SIT_SLEEP_STATE_7:
        m_sitSleepFlags &= ~0x40000u;
        m_sitSleepFlags |= 0x80000u;
        break;
    case SIT_SLEEP_STATE_4:
    case SIT_SLEEP_STATE_8:
        m_sitSleepFlags |= 0xc0000u;
        break;
    case SIT_SLEEP_STATE_5:
    case SIT_SLEEP_STATE_6:
        m_sitSleepFlags &= ~0x80000u;
        m_sitSleepFlags |= 0x40000u;
        break;
    default:
        result = false;
        break;
    }

    if ((m_formState & 0x1e0000) != 0x60000) {
        bool bTracks = ((m_aiFlags >> 1) & 1) != 0;
        if (bTracks) {
            RefrBase* pBase = (RefrBase*)((char*)this - 0x128);
            if (!pBase->vtbl->isEyeTarget(pBase, 0)) {
                AIProcess* pProcess = m_pAIProcess;
                if (pProcess) {
                    unsigned int uiState = *(unsigned int*)((char*)pSaveLoadGame + 0x360);
                    pProcess->SetEyeTrackingState(((uiState >> 1) & 1) == 0, (Actor*)pBase);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_Actor_DoSetSitSleepState

// @f4 0x140dc2ac0
namespace ns_Actor_DoGetSitSleepState {
// DoGetSitSleepState: Actor's sit/sleep state from the interaction state bits and the current process furniture.

struct ActorCPMEvent;
class BSTransformDeltaEvent;
class bhkNonSupportContactEvent;
namespace PerkValueEvents {
    struct PerkEntryUpdatedEvent;
    struct PerkValueChangedEvent;
}

enum SIT_SLEEP_STATE
{
    SIT_SLEEP_STATE_NORMAL = 0,
    SIT_SLEEP_STATE_WANT_TO_SIT = 1,
    SIT_SLEEP_STATE_WAITING_FOR_SIT_ANIM = 2,
    SIT_SLEEP_STATE_IS_SITTING = 3,
    SIT_SLEEP_STATE_WANT_TO_STAND = 4,
    SIT_SLEEP_STATE_WANT_TO_SLEEP = 5,
    SIT_SLEEP_STATE_WAITING_FOR_SLEEP_ANIM = 6,
    SIT_SLEEP_STATE_IS_SLEEPING = 7,
    SIT_SLEEP_STATE_WANT_TO_WAKE = 8
};


unsigned int* AIProcess_GetOccupiedFurniture(const AIProcess* apProcess, unsigned int* apHandle);
bool HasOptionalByteAt8Offset4B7(const unsigned char* const* apData);

// ActorState.h layout, with the protected sit/sleep virtual this override needs
class ActorState : public IMovementState
{
public:
    virtual ~ActorState();
protected:
    virtual bool DoGetSprinting() const;
    virtual SIT_SLEEP_STATE DoGetSitSleepState() const;
public:
    virtual bool SetWeaponMagicDrawn(bool abTF);
    virtual bool SetWeaponState(WEAPON_STATE aeState);
protected:
    virtual void SetReloadingImpl(bool abReloading);
public:
    unsigned int nMoveMode : 14;
    unsigned int nFlyState : 3;
    unsigned int nLifeState : 4;
    unsigned int nKnockState : 4;
    unsigned int nMeleeAttackState : 3;
    unsigned int bTalkingToPlayer : 1;
    unsigned int bForceRun : 1;
    unsigned int bForceSneak : 1;
    unsigned int bHeadTracking : 1;
    unsigned int bReanimating : 1;
    unsigned int nWeaponState : 3;
    unsigned int bWantBlocking : 1;
    unsigned int bFlightBlocked : 1;
    unsigned int nRecoil : 2;
    unsigned int bAllowFlying : 1;
    unsigned int bStaggered : 1;
    unsigned int bInWrongProcessLevel : 1;
    unsigned int nStance : 3;
    unsigned int nGunState : 4;
    unsigned int nInteractingState : 2;
    unsigned int bHeadTrackRotation : 1;
    unsigned int bInSyncAnim : 1;
};

// Actor.h layout up to the current process
class Actor : public TESObjectREFR, public MagicTarget, public ActorState, public BSTEventSink<BSMovementDataChangedEvent>, public BSTEventSink<BSTransformDeltaEvent>, public BSTEventSink<BSSubGraphActivationUpdate>, public BSTEventSink<bhkCharacterMoveFinishEvent>, public BSTEventSink<bhkNonSupportContactEvent>, public BSTEventSink<bhkCharacterStateChangeEvent>, public IPostAnimationChannelUpdateFunctor, public BSTEventSource<MovementMessageUpdateRequestImmediate>, public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>, public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>, public BSTEventSource<ActorCPMEvent>
{
protected:
    virtual SIT_SLEEP_STATE DoGetSitSleepState() const;
public:
    __declspec(align(4)) unsigned char m_uFlags[0x4];
    float fUpdateTargetTimer;
    NiPoint3 EditorLocCoord;
    NiPoint3 EditorLocRot;
    TESForm* pEditorLocForm;
    BGSLocation* pEditorLocation;
    AIProcess* pCurrentProcess;
};

// src: PC_PDB_2019 0x140dc2ac0
SIT_SLEEP_STATE Actor::DoGetSitSleepState() const
{
    SIT_SLEEP_STATE eState = SIT_SLEEP_STATE_NORMAL;
    bool bSleep = false;
    bool bWaiting = false;
    if (nInteractingState != 0 && pCurrentProcess) {
        unsigned int hFurniture;
        bSleep = pCurrentProcess->GetIsFurnitureForSleeping(*AIProcess_GetOccupiedFurniture(pCurrentProcess, &hFurniture) != 0);
        // Q14: cast only to pass the parameter type the shared map gives this helper.
        bWaiting = HasOptionalByteAt8Offset4B7(reinterpret_cast<const unsigned char* const*>(pCurrentProcess));
    }
    // Q14: outer zero test kept on purpose (game tests 0 before the case ladder); same logic, shapes code only.
    if (nInteractingState != 0) {
    switch (static_cast<int>(nInteractingState)) {
    case 1:
        if (bSleep)
            eState = bWaiting ? SIT_SLEEP_STATE_WAITING_FOR_SLEEP_ANIM : SIT_SLEEP_STATE_WANT_TO_SLEEP;
        else
            eState = bWaiting ? SIT_SLEEP_STATE_WAITING_FOR_SIT_ANIM : SIT_SLEEP_STATE_WANT_TO_SIT;
        break;
    case 2:
        eState = bSleep ? SIT_SLEEP_STATE_IS_SLEEPING : SIT_SLEEP_STATE_IS_SITTING;
        break;
    case 3:
        eState = bSleep ? SIT_SLEEP_STATE_WANT_TO_WAKE : SIT_SLEEP_STATE_WANT_TO_STAND;
        break;
    }
    }
    return eState;
}
}   // namespace ns_Actor_DoGetSitSleepState

// @f4 0x140dc2bc0
namespace ns_Actor_DoGetRotationSpeed {
// Actor_DoGetRotationSpeed: Actor, virtual function slot 8: fills a_angles with the default angles, then,
// when the actor has a movement controller, with its current x, y and z angles.

struct NiPoint3
{
    float x;
    float y;
    float z;
};

extern NiPoint3 NiPoint3_ZERO;

struct ActorMovement
{
    float AIProcess_GetPitchRotationSpeed();
    float AIProcess_GetRollRotationSpeed();
    float AIProcess_GetHeadingRotationSpeed();
};

class Actor
{
public:
    void Actor_DoGetRotationSpeed(NiPoint3& a_angles);

    unsigned char pad000[0x1d8];
    ActorMovement* movement;
};

void Actor::Actor_DoGetRotationSpeed(NiPoint3& a_angles)
{
    a_angles.x = NiPoint3_ZERO.x;
    a_angles.y = NiPoint3_ZERO.y;
    a_angles.z = NiPoint3_ZERO.z;
    if (movement) {
        a_angles.x = movement->AIProcess_GetPitchRotationSpeed();
        a_angles.y = movement->AIProcess_GetRollRotationSpeed();
        a_angles.z = movement->AIProcess_GetHeadingRotationSpeed();
    }
}
}   // namespace ns_Actor_DoGetRotationSpeed

// @f4 0x140dc3010
namespace ns_Actor_SetInIronSightsImpl {
struct Event { char pad[8]; };
extern Event FixedStrings_strSyncSightedState;
struct ActorMain { void IAnimationGraphManagerHolder_SetGraphVariable_int(Event*, unsigned int); };
struct Actor {
    void ActorState_SetGunState(unsigned int, unsigned char);
    bool Actor_SetInIronSightsImpl(bool value);
};
bool Actor::Actor_SetInIronSightsImpl(bool value) {
    ActorState_SetGunState(6, value);
    ((ActorMain*)((char*)this - 0xe0))->IAnimationGraphManagerHolder_SetGraphVariable_int(&FixedStrings_strSyncSightedState, value != 0);
    return true;
}
}   // namespace ns_Actor_SetInIronSightsImpl

// @f4 0x140dc3060
// Actor, virtual function slot 1 of the base subobject at Actor + 0x114.
// The incoming pointer sits 0x114 bytes inside the Actor; the value read is
// the first dword of the Actor itself.
int32_t Actor_DoGetNumericID(void* subobject)
{
    return *reinterpret_cast<int32_t*>(static_cast<char*>(subobject) - 0x114);
}

// @f4 0x140dc3070
namespace ns_Actor_DoGetPathingLocation {
extern uint64_t BSTSingletonSDMBase_pinstanceS_Pathing;
uint64_t Pathing_MakePathingLocation_Actor(uint64_t, uint64_t, uint64_t);
void BSPathingLocation_operator_assign(uint64_t, uint64_t);
void BSPathingLocation_dtor(uint64_t);

void Actor_DoGetPathingLocation(int64_t self,uint64_t arRetLocation)

{
  uint64_t actor;
  uint8_t value2 [48];

  actor = Pathing_MakePathingLocation_Actor((uint64_t)(BSTSingletonSDMBase_pinstanceS_Pathing),(uint64_t)(value2),(uint64_t)(self + -0x128));
  BSPathingLocation_operator_assign((uint64_t)(arRetLocation),(uint64_t)(actor));
  BSPathingLocation_dtor((uint64_t)(value2));
  return;
}
}   // namespace ns_Actor_DoGetPathingLocation

// @f4 0x140dc30c0
namespace ns_Actor_DoGetLocation {
// src: REASONED copies the observed fields in order.
void CopyDwordMinus58To0AndMinus54To4AndMinus50To8(const uint32_t* src, uint32_t* dest) {
    dest[0] = src[-22];
    dest[1] = src[-21];
    dest[2] = src[-20];
}
}   // namespace ns_Actor_DoGetLocation

// @f4 0x140dc3110
namespace ns_Actor_DoGetMovementRotation {
struct ActorProcess;

struct Actor
{
    uint8_t referenceState[0x1d8];
    ActorProcess* process;
};

extern const Point3 NiPoint3_ZERO;
const Point3* AIProcess_GetMovementRotation(ActorProcess*);

void Actor_DoGetMovementRotation(const Actor* actor, Point3& position)
{
    ActorProcess* process = actor->process;
    position = process ? *AIProcess_GetMovementRotation(process) : NiPoint3_ZERO;
}
}   // namespace ns_Actor_DoGetMovementRotation

// @f4 0x140dc3160
namespace ns_Actor_DoGetMovementSpeed {
bool Actor_IsOnMount(void* self);
float AIProcess_GetDesiredSpeed(void* object);

struct Actor {
    char unk000[0x1d8];
    void* extra;
};

struct ComponentView {
    char unk000[0x300];
    void* object;
};

float Actor_DoGetMovementSpeed(const Actor* host)
{
    ComponentView* view = (ComponentView*)((char*)host - 0x128);
    if (host->extra != 0 && !Actor_IsOnMount(view)) {
        return AIProcess_GetDesiredSpeed(view->object);
    }
    return 0.0f;
}
}   // namespace ns_Actor_DoGetMovementSpeed

// @f4 0x140dc31b0
extern "C" __m128 AIProcess_GetAnimationSpeed(void* self);

extern "C" __m128 Actor_DoGetAnimationSpeed(void* self)
{
    void* ptr = *(void**)((uint8_t*)self + 0x1d8);

    if (ptr != nullptr)
    {
        return AIProcess_GetAnimationSpeed(ptr);
    }

    return _mm_setzero_ps();
}

// @f4 0x140dc32c0
namespace ns_Actor_DoGetCurrentMaxSpeeds {
namespace Movement
{
    // src: PC_PDB_2019
    struct MaxSpeeds
    {
        void ModifyTranslationSpeeds(float multiplier);

        // src: reasoned from the translation and rotation speed modifiers
        void ModifySpeeds(float multiplier)
        {
            for (size_t row = 0; row < 7; ++row) {
                for (size_t direction = 0; direction < 4; ++direction) {
                    Speeds[row][direction] *= multiplier;
                }
            }
        }

        float Speeds[7][4];
    };
}

// src: PC_PDB_2019
class AIProcess
{
public:
    bool GetCachedMovementSpeeds(Movement::MaxSpeeds& maxSpeeds) const;
};


// src: PC_PDB_2019
class ActorState
{
protected:
    virtual bool DoGetCurrentMaxSpeeds(Movement::MaxSpeeds& maxSpeeds) const = 0;

private:
    uint64_t : 64;
};


// src: PC_PDB_2019
struct BSMovementDataChangedEvent;
struct BSTransformDeltaEvent;
struct BSSubGraphActivationUpdate;
struct bhkCharacterMoveFinishEvent;
struct bhkNonSupportContactEvent;
struct bhkCharacterStateChangeEvent;
class MovementMessageUpdateRequestImmediate;
struct ActorCPMEvent;
namespace PerkValueEvents
{
    struct PerkValueChangedEvent;
    struct PerkEntryUpdatedEvent;
}

class BGSLocation;

// src: PC_PDB_2019
class Actor :
    public TESObjectREFR,
    public MagicTarget,
    public ActorState,
    public BSTEventSink<BSMovementDataChangedEvent>,
    public BSTEventSink<BSTransformDeltaEvent>,
    public BSTEventSink<BSSubGraphActivationUpdate>,
    public BSTEventSink<bhkCharacterMoveFinishEvent>,
    public BSTEventSink<bhkNonSupportContactEvent>,
    public BSTEventSink<bhkCharacterStateChangeEvent>,
    public IPostAnimationChannelUpdateFunctor,
    public BSTEventSource<MovementMessageUpdateRequestImmediate>,
    public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>,
    public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>,
    public BSTEventSource<ActorCPMEvent>
{
public:
    bool IsMobile() const;
    bool CanMove() const;
    bool ComputeCurrentMaxSpeeds(Movement::MaxSpeeds& maxSpeeds) const;

protected:
    virtual bool DoGetCurrentMaxSpeeds(Movement::MaxSpeeds& arRetMaxSpeeds) const;

private:
    unsigned int m_uFlags;
    float fUpdateTargetTimer;
    NiPoint3 EditorLocCoord;
    NiPoint3 EditorLocRot;
    TESForm* pEditorLocForm;
    BGSLocation* pEditorLocation;
    AIProcess* pCurrentProcess;
};

// src: PC_PDB_2019 0x140dc32c0
bool Actor::DoGetCurrentMaxSpeeds(Movement::MaxSpeeds& arRetMaxSpeeds) const
{
    bool haveSpeeds = false;
    const AIProcess* process = pCurrentProcess;
    if (process && process->GetCachedMovementSpeeds(arRetMaxSpeeds)) {
        haveSpeeds = true;
    } else {
        haveSpeeds = ComputeCurrentMaxSpeeds(arRetMaxSpeeds);
    }

    if (!IsMobile()) {
        arRetMaxSpeeds.ModifySpeeds(0.0f);
    } else if (!CanMove()) {
        arRetMaxSpeeds.ModifyTranslationSpeeds(0.0f);
    }
    return haveSpeeds;
}
}   // namespace ns_Actor_DoGetCurrentMaxSpeeds

// @f4 0x140dc33b0
namespace ns_Actor_DoGetMovementHeight {
class ActorPrimaryBase {
public:
    virtual ~ActorPrimaryBase();
    char pad[0x120];
};

class ActorMovementStateBase {
public:
    virtual ~ActorMovementStateBase();
protected:
    virtual float DoGetMovementHeight() const;
};

class Actor : public ActorPrimaryBase, public ActorMovementStateBase {
public:
    float GetHeight() const;
protected:
    virtual float DoGetMovementHeight() const;
};

// src: PC_PDB_2019 0x140dc33b0
float Actor::DoGetMovementHeight() const {
    return GetHeight();
}
}   // namespace ns_Actor_DoGetMovementHeight

// @f4 0x140dc33d0
namespace ns_Actor_DoGetMovementPitch {
char* AIProcess_GetCharController(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
float Actor_DoGetMovementPitch(char* self)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x1D8));
    if (value1 != 0) {
        char* result2 = AIProcess_GetCharController(value1);
        if (result2 != 0) {
            float value3 = *reinterpret_cast<float*>((result2 + 0x334));
            return value3;
        }
        return 0.0f;
    }
    return 0.0f;
}
}   // namespace ns_Actor_DoGetMovementPitch

// @f4 0x140dc3410
namespace ns_Actor_DoGetLookingLocation {
extern "C" void Actor_DoGetLookingLocation(void* self, void* out)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    uint8_t* o = reinterpret_cast<uint8_t*>(out);
    *reinterpret_cast<uint32_t*>(o) = *reinterpret_cast<uint32_t*>(p - 0x58);
    *reinterpret_cast<uint32_t*>(o + 4) = *reinterpret_cast<uint32_t*>(p - 0x54);
    *reinterpret_cast<uint32_t*>(o + 8) = *reinterpret_cast<uint32_t*>(p - 0x50);
    void** vtable = *reinterpret_cast<void***>(p);
    typedef float (*FUN_VTABLE_FUNC)(void*);
    float result = reinterpret_cast<FUN_VTABLE_FUNC>(vtable[0x80 / 8])(p);
    *reinterpret_cast<float*>(o + 8) = result + *reinterpret_cast<float*>(o + 8);
}
}   // namespace ns_Actor_DoGetLookingLocation

// @f4 0x140dc3530
namespace ns_Actor_DoGetPathingRadius {
struct Actor;
struct ActorData;
struct ActorComponent;

struct ActorData {
    uint8_t pad0[0x4];
    float radius; // +0x4
    uint8_t pad8[0x24];
    uint32_t flags; // +0x2c
};

struct ActorComponent {
    void* vtbl; // +0x0
    uint8_t pad8[0x50];
    ActorData* owner; // +0x58

    ActorData* QOwner() const;
};

inline ActorData* ActorComponent::QOwner() const
{
    return owner;
}

struct Actor {
    uint8_t pad0[0x1d8];
    ActorComponent* component; // +0x1d8
};

const float real_3f000000 = 0.5f;
const float real_40a00000 = 5.0f;

float Actor_CalculateCachedWidth(const Actor* apActor);

float Actor_DoGetPathingRadius(const Actor* self)
{
    const Actor* actor = (const Actor*)((const uint8_t*)self - 0x128);
    ActorData* data = self->component ? self->component->QOwner() : NULL;
    float radius;
    if (data != nullptr && ((uint8_t)~(data->flags >> 1) & 1) == 0)
        radius = data->radius;
    else
        radius = Actor_CalculateCachedWidth(actor);
    return radius * real_3f000000 + real_40a00000;
}
}   // namespace ns_Actor_DoGetPathingRadius

// @f4 0x140dc3590
namespace ns_Actor_DoMakeDefaultMovementParameters {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char MovementParameters_vftable[];
extern float DefaultMovementParametersS_MaxRotationSpeedMult_x;
extern float DefaultMovementParametersS_MaxRotationSpeedMult_y;
extern float DefaultMovementParametersS_MaxRotationSpeedMult_z;
extern float DefaultMovementParametersS_fMaxSpeed;
extern float DefaultMovementParametersS_fAcceleration;
extern float DefaultMovementParametersS_fDeceleration;
extern float DefaultMovementParametersS_fAngleAcceleration;

extern "C" void MemoryManager_UpdateInitState(void*, void*);
extern "C" void* MemoryManager_Allocate(void*, int, int, int);

struct SmartPtrBase
{
    virtual void Release(int);
    long refCount;
};

struct MovementParameters
{
    void* vtable;
    long refCount;
    uint8_t padc[0x4];
    float MaxRotationSpeedMult_x;
    float MaxRotationSpeedMult_y;
    float MaxRotationSpeedMult_z;
    float fMaxSpeed;
    float fAcceleration;
    float fDeceleration;
    float fAngleAcceleration;
};

struct SmartPtr
{
    MovementParameters* ptr;
};

class Actor
{
public:
    bool DoMakeDefaultMovementParameters(SmartPtr& a);
};

bool Actor::DoMakeDefaultMovementParameters(SmartPtr& a)
{
    float f6 = DefaultMovementParametersS_MaxRotationSpeedMult_x;
    float f7 = DefaultMovementParametersS_MaxRotationSpeedMult_y;
    float f8 = DefaultMovementParametersS_MaxRotationSpeedMult_z;
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x30, 0, 0);
    MovementParameters* p = (MovementParameters*)mem;
    if (p != 0)
    {
        float f3 = DefaultMovementParametersS_fAngleAcceleration;
        float f2 = DefaultMovementParametersS_fDeceleration;
        float f1 = DefaultMovementParametersS_fAcceleration;
        void* vt = MovementParameters_vftable;
        float f0 = DefaultMovementParametersS_fMaxSpeed;
        p->refCount = 0;
        (&p->vtable)[0] = vt;
        p->MaxRotationSpeedMult_x = f6;
        p->MaxRotationSpeedMult_y = f7;
        p->MaxRotationSpeedMult_z = f8;
        (&p->fMaxSpeed)[0] = f0;
        (&p->fAcceleration)[0] = f1;
        (&p->fDeceleration)[0] = f2;
        (&p->fAngleAcceleration)[0] = f3;
    }
    MovementParameters* old = a.ptr;
    if (p != old)
    {
        if (p != 0)
        {
            _InterlockedIncrement(&p->refCount);
        }
        a.ptr = p;
        if (old != 0)
        {
            if (_InterlockedExchangeAdd(&old->refCount, -1) - 1 == 0)
            {
                ((SmartPtrBase*)old)->Release(1);
            }
        }
    }
    return true;
}
}   // namespace ns_Actor_DoMakeDefaultMovementParameters

// @f4 0x140dc36a0
namespace ns_Actor_DoGetDefaultMovementParameters {
extern char DefaultMovementParametersS;

class BGSProcedureRangeExecState
{
public:
    const void* Actor_DoGetDefaultMovementParameters() const;
};

const void* BGSProcedureRangeExecState::Actor_DoGetDefaultMovementParameters() const
{
    return &DefaultMovementParametersS;
}
}   // namespace ns_Actor_DoGetDefaultMovementParameters

// @f4 0x140dc36b0
namespace ns_Actor_DoGetMovementRadius {
class MagicTarget;
class Object;


class MagicTarget {
public:
    uint8_t pad0[0x58];
    Object* obj; // +0x58

    Object* QObject() const;
};

inline Object* MagicTarget::QObject() const
{
    return obj;
}

class Object {
public:
    float value; // +0x0
    uint8_t pad4[0x28];
    uint8_t flags; // +0x2c
};

class Actor {
public:
    uint8_t pad0[0x1d8];
    MagicTarget* target; // +0x1d8
};

extern "C" float Actor_CalculateCachedRadius(ActorState* state);

float Actor_DoGetMovementRadius(const Actor* actor)
{
    ActorState* state = (ActorState*)((uint8_t*)actor - 0x128);
    MagicTarget* target = actor->target;
    Object* obj = target ? target->QObject() : NULL;
    if (obj) {
        uint8_t flag = (uint8_t)~obj->flags;
        if ((flag & 1) == 0) {
            return obj->value;
        }
    }
    return Actor_CalculateCachedRadius(state);
}
}   // namespace ns_Actor_DoGetMovementRadius

// @f4 0x140dc36f0
namespace ns_Actor_DoGetMovementWidth {
class Object;

class MagicTarget {
public:
    uint8_t pad0[0x58];
    Object* obj; // +0x58

    Object* QObject() const;
};

inline Object* MagicTarget::QObject() const
{
    return obj;
}

class Object {
public:
    uint8_t pad0[0x4];
    float value; // +0x4
    uint8_t padc[0x24];
    uint32_t flags; // +0x2c
};

class Actor {
public:
    uint8_t pad0[0x1d8];
    MagicTarget* target; // +0x1d8
};

float Actor_CalculateCachedWidth(ActorState* state);

float Actor_DoGetMovementWidth(const Actor* actor)
{
    ActorState* state = (ActorState*)((uint8_t*)actor - 0x128);
    MagicTarget* target = actor->target;
    Object* obj = target ? target->QObject() : NULL;
    if (obj != 0 && (static_cast<uint8_t>(~(obj->flags >> 1)) & 1) == 0) {
        return obj->value;
    }
    return Actor_CalculateCachedWidth(state);
}
}   // namespace ns_Actor_DoGetMovementWidth

// @f4 0x140dc3730
namespace ns_Actor_DoGetMovementLength {
class Object;

class MagicTarget {
public:
    uint8_t pad0[0x58];
    Object* obj; // +0x58

    Object* QObject() const;
};

inline Object* MagicTarget::QObject() const
{
    return obj;
}

class Object {
public:
    uint8_t pad0[0x8];
    float value; // +0x8
    uint8_t padc[0x20];
    uint32_t flags; // +0x2c
};

class Actor {
public:
    uint8_t pad0[0x1d8];
    MagicTarget* target; // +0x1d8
};

float Actor_CalculateCachedLength(ActorState* state);

float Actor_DoGetMovementLength(const Actor* actor)
{
    ActorState* state = (ActorState*)((uint8_t*)actor - 0x128);
    MagicTarget* target = actor->target;
    Object* obj = target ? target->QObject() : NULL;
    if (obj != 0 && (static_cast<uint8_t>(~(obj->flags >> 2)) & 1) == 0) {
        return obj->value;
    }
    return Actor_CalculateCachedLength(state);
}
}   // namespace ns_Actor_DoGetMovementLength

// @f4 0x140dc3770
namespace ns_Actor_DoGetFlightAngleGain {
// src: PC_PDB_2019 0x140dc3770
// Actor::DoGetFlightAngleGain (virtual slot 20 of the ActorState base at +0x128)

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    void* pData;
};

namespace Movement
{
    // named namespace-scope const (not a bare literal): the ctor store goes through a register copy
    static const float DEFAULT_FLIGHT_ANGLE_GAIN = 0.1f;
    struct MaxSpeeds
    {
        MaxSpeeds()
        {
            for (int i = 0; i < 7; ++i)
                for (int j = 0; j < 4; ++j)
                    Speeds[i][j] = 0.0f;
        }
        float Speeds[7][4];
    };

    struct TypeData
    {
        TypeData() : floatHeight(0.0f), flightAngleGain(DEFAULT_FLIGHT_ANGLE_GAIN) {}
        BSFixedString typeName;   // 0x00
        MaxSpeeds defaultData;    // 0x08
        float floatHeight;        // 0x78
        float flightAngleGain;    // 0x7c
    };
}

class BGSMovementType;
class TESRace;

extern "C" bool AIProcess_GetCachedMovementType(const AIProcess* apProcess, Movement::TypeData& arData);
extern "C" const BGSMovementType* Actor_GetMovementType(const Actor* apActor);
extern "C" bool TESRace_GetMovementTypeDataForMovementType(const TESRace* apRace, const BGSMovementType* apType, Movement::TypeData& arData);
extern "C" void Actor_ModifyMovementTypeBasedOnCurrentState(const Actor* apActor, Movement::TypeData& arData);

class ActorState
{
public:
    char pad0[0x1d8];
    AIProcess* pCurrentProcess;   // Actor+0x300
    char pad1[0x2f0 - 0x1e0];
    TESRace* pRace;               // Actor+0x418
};

float Actor_DoGetFlightAngleGain(const ActorState* apThis)
{
    float fGain = Movement::DEFAULT_FLIGHT_ANGLE_GAIN;
    Movement::TypeData movementType;
    const Actor* pActor = (const Actor*)((const char*)apThis - 0x128);
    if (apThis->pCurrentProcess && AIProcess_GetCachedMovementType(apThis->pCurrentProcess, movementType))
    {
        fGain = movementType.flightAngleGain;
    }
    else
    {
        const BGSMovementType* pType = Actor_GetMovementType(pActor);
        if (pType && apThis->pRace && TESRace_GetMovementTypeDataForMovementType(apThis->pRace, pType, movementType))
        {
            Actor_ModifyMovementTypeBasedOnCurrentState(pActor, movementType);
            fGain = movementType.flightAngleGain;
        }
    }
    return fGain;
}
}   // namespace ns_Actor_DoGetFlightAngleGain

// @f4 0x140dc3850
namespace ns_Actor_DoGetCharacterState {
char* AIProcess_GetCharController(char*);
uint32_t hknpCharacterContext_getState(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t Actor_DoGetCharacterState(char* self)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x1D8));
    if (value1 != 0) {
        char* result2 = AIProcess_GetCharController(value1);
        if (result2 != 0) {
            return hknpCharacterContext_getState((result2 + 0x2A0));
        }
        return 0;
    }
    return 0;
}
}   // namespace ns_Actor_DoGetCharacterState

// @f4 0x140dc3890
namespace ns_Actor_DoGetUseVelocityObstacles {
extern bool bUseVelocityObstaclesSC_uValue_str;

struct TESForm
{
    uint8_t unk00[0x1d8];
    uint8_t flag : 1; // 0x1d8
    uint8_t unkHigh : 7;
};

// Reasoned: when enabled, whether the data (0x2f0) has flag bit 0 (0x1d8) set.
struct Actor
{
    bool Actor_DoGetUseVelocityObstacles() const;

    uint8_t             unk00[0x2f0];
    TESForm* data; // 0x2f0
};

bool Actor::Actor_DoGetUseVelocityObstacles() const
{
    bool result = bUseVelocityObstaclesSC_uValue_str;
    if (result && data)
        result = data->flag;
    return result;
}
}   // namespace ns_Actor_DoGetUseVelocityObstacles

// @f4 0x140dc38c0
namespace ns_Actor_DoGetCollisionFilter {
struct ProcessData;

struct HighProcess {
    uint32_t* bhkNPCollisionObject_GetCollisionFilterInfo(uint32_t* handle);
};

HighProcess* AIProcess_GetCharController(ProcessData* data);

struct Actor {
    uint32_t Actor_DoGetCollisionFilter();

    uint8_t unk00[0x1d8];
    ProcessData* data;
};

// Handle of the process target, or 0.
uint32_t Actor::Actor_DoGetCollisionFilter() {
    uint32_t handle;
    const uint32_t* result;
    HighProcess* process;
    if (data && (process = AIProcess_GetCharController(data)) != 0) {
        result = process->bhkNPCollisionObject_GetCollisionFilterInfo(&handle);
    } else {
        result = &handle;
        handle = 0;
    }
    return *result;
}
}   // namespace ns_Actor_DoGetCollisionFilter

// @f4 0x140dc3910
namespace ns_Actor_DoCanRotate {
struct IMovementQueryInterface {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual bool IsRotationBlocked() const;
};

struct MovementControllerNPC {
    virtual void Unk00();
    virtual void RegisterInterface();
    virtual void Unk10();
    virtual IMovementQueryInterface* QueryInterface(const void* pID) const;
};

extern const char IMovementMotionDrivenControl_TypeString;

class Actor {
protected:
    virtual bool DoCanRotate() const;

public:
    unsigned int uiFlags1;
    char pad1[0x1a8 - 0x0c];
    unsigned int m_uFlags;
    char pad2[0x1f0 - 0x1a8 - 4];
    MovementControllerNPC* spMovementController;

    bool IsFlag4Set() const { return ((m_uFlags >> 4) & 1) != 0; }
};

// src: PC_PDB_2019 0x140dc3910
bool Actor::DoCanRotate() const
{
    IMovementQueryInterface* pIface;
    unsigned int blocked =
        (IsFlag4Set() || (((uiFlags1 >> 21) & 0xf) != 0 && ((uiFlags1 >> 21) & 0xf) != 7)) &&
        (!spMovementController ||
         !(pIface = spMovementController->QueryInterface(&IMovementMotionDrivenControl_TypeString)) ||
         pIface->IsRotationBlocked());

    return (blocked & 0xff) == 0;
}
}   // namespace ns_Actor_DoCanRotate

// @f4 0x140dc3990
namespace ns_Actor_DoUpdatePathingRequest {
struct PathingLocation {
    float position[3];
    void* cell;
    void* world;
    void* navmesh;
    uint16_t triangle;
    uint8_t flags, status;
};

struct Request {
    char pad0[8];
    PathingLocation location;           // 0x10
    float value;                        // 0x40
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual bool v7();
};

void BSPathingLocation_ctor(PathingLocation*);
void BSPathingLocation_dtor(PathingLocation*);
void BSPathingLocation_operator_assign(PathingLocation*, const PathingLocation&);

class Actor {
public:
    virtual void v0();
    virtual void GetFormComponentType();
    virtual void GetLocation(PathingLocation* out);
    bool Actor_DoUpdatePathingRequest(Request** request);
};

float IMovementState_GetMovementHeading(Actor* actor);

bool Actor::Actor_DoUpdatePathingRequest(Request** request)
{
    PathingLocation loc;
    BSPathingLocation_ctor(&loc);
    GetLocation(&loc);
    Request* r = *request;
    uint8_t status = r->location.status;
    BSPathingLocation_operator_assign(&r->location, loc);
    r->location.status = status;
    r = *request;
    PathingLocation* l = &r->location;
    r->value = IMovementState_GetMovementHeading(this);
    l->status &= 0xfd;
    l->status |= 1;
    bool result = (*request)->v7();
    BSPathingLocation_dtor(&loc);
    return result;
}
}   // namespace ns_Actor_DoUpdatePathingRequest

// @f4 0x140dc3a30
namespace ns_Actor_DoGetFaceTargetSource {


// src: PC_PDB_2019 (ActorState, reduced): the movement-state interface of an actor
class ActorState
{
public:
    virtual ~ActorState();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual void VSlot09();
    virtual void VSlot10();
    virtual void VSlot11();
    virtual void VSlot12();
    virtual void VSlot13();
    virtual void VSlot14();
    virtual void VSlot15();
    virtual void VSlot16();
    virtual void VSlot17();
    virtual void VSlot18();
    virtual void VSlot19();
    virtual void VSlot20();
    virtual void VSlot21();
    virtual void VSlot22();
    virtual void VSlot23();
    virtual void VSlot24();
    virtual void VSlot25();
    virtual void DoGetFaceTargetSource(NiPoint3& arLocation, NiPoint3& arOrientation) const = 0;   // 26
    virtual void VSlot27();
    virtual void VSlot28();
    virtual void VSlot29();
    virtual void Actor_DoGetLookingLocation(NiPoint3& arLocation) const throw();                               // 30

    unsigned int moveMode : 14;   // 08
    unsigned int flyState : 3;
    unsigned int lifeState : 4;
    unsigned int pad08 : 11;
    unsigned int flags0C;         // 0c
};

// src: PC_PDB_2019 (Actor, reduced)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
protected:
    virtual void DoGetFaceTargetSource(NiPoint3& arLocation, NiPoint3& arOrientation) const;

public:
    char pad138[0x300 - 0x138];
    AIProcess* pCurrentProcess;   // 300
};

// src: PC_PDB_2019 0x140dc3a30
void Actor::DoGetFaceTargetSource(NiPoint3& arLocation, NiPoint3& arOrientation) const
{
    NiAVObject* pNode = 0;
    if (pCurrentProcess)
        pNode = pCurrentProcess->GetFaceTargetSourceNode();
    if (pNode)
    {
        arLocation = pNode->m_kWorld.m_Translate;
        if (flyState == 0 || flyState == 5)
            arOrientation = data.Angle;
        else
            pNode->m_kWorld.m_Rotate.ToEulerAnglesZXY(arOrientation.z, arOrientation.x, arOrientation.y);
    }
    else
    {
        Actor_DoGetLookingLocation(arLocation);
        arOrientation = data.Angle;
    }
}
}   // namespace ns_Actor_DoGetFaceTargetSource

// @f4 0x140dc3af0

extern "C" bool Actor_DoGetFaceTargetAllowRoll(TargetStruct* self)
{
    uint32_t val = self->unk08;
    uint32_t extracted = (val >> 14) & 7;

    if (extracted != 0 && extracted != 5)
    {
        return true;
    }

    return false;
}

// @f4 0x140dc3bf0
namespace ns_Actor_DoGetMaxAngles {
extern float DEG_90_Actor;
extern float DEG_360_Actor;
extern float DEG_TO_RAD_Actor;
extern float fPlayerFlyingMountMaxPitch_uValue_str;
extern float fPlayerFlyingMountMaxRoll_uValue_str;

struct Actor;

extern Actor* pPlayer_2;

uint8_t Actor_IsBeingRiddenBy(Actor*, Actor*);

void Actor_DoGetMaxAngles(const Actor* a, float* out)
{
    float* __restrict rbx = out;
    float xmm0 = DEG_90_Actor;
    void* rax = *(void* *)&((fields::Actor *)a)->pEditorLocForm;
    out[0] = xmm0;
    out[1] = xmm0;
    xmm0 = DEG_360_Actor;
    out[2] = xmm0;
    if (rax) {
        float xmm1 = DEG_TO_RAD_Actor;
        xmm0 = xmm1;
        xmm0 *= *(float*)((uint8_t*)rax + 0x270);
        out[0] = xmm0;
        xmm1 *= *(float*)((uint8_t*)rax + 0x274);
        out[1] = xmm1;
    }
    uint32_t eax = *(uint32_t*)((uint8_t*)a + 8);
    eax = (eax >> 14) & 7;
    if (eax != 0 && 5 != eax) {
        Actor* rcx = (Actor*)((uint8_t*)a - 0x128);
        if (Actor_IsBeingRiddenBy(rcx, pPlayer_2)) {
            xmm0 = fPlayerFlyingMountMaxPitch_uValue_str;
            xmm0 *= DEG_TO_RAD_Actor;
            rbx[0] = xmm0;
            xmm0 = fPlayerFlyingMountMaxRoll_uValue_str;
            xmm0 *= DEG_TO_RAD_Actor;
            rbx[1] = xmm0;
        }
    }
}
}   // namespace ns_Actor_DoGetMaxAngles

// @f4 0x140dc3cb0
namespace ns_Actor_DoIsHovering {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool Actor_DoIsHovering(char* self)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((self + 0x8));
    uint32_t value2 = value1 & 0x1c000;
    bool value3 = value2 == 0xC000;
    return value3;
}
}   // namespace ns_Actor_DoIsHovering

// @f4 0x140dc3e90
namespace ns_Actor_IntegrateFactionArrays {
class BSExtraData;
class ExtraDataList;

BSExtraData* GetFactionChangesExtraData(const ExtraDataList* list);
void FactionUtil_IntegrateFactionArrays(void* dest, void* source, void* extra) throw();
void FactionUtil_CopyFactionArray(void* dest, void* source) throw();

class FactionHolder
{
public:
    char pad00[0xb8];
    char block[0x28];                 // 0xb8
};

class Actor
{
public:
    // src: reasoned name
    void Actor_IntegrateFactionArrays(void* dest);

    char pad00[0xe0];
    FactionHolder* holder;            // 0xe0
    char pade8[0x18];
    ExtraDataList* spExtraList;         // 0x100
};

void Actor::Actor_IntegrateFactionArrays(void* dest)
{
    char* block = holder->block;
    ExtraDataList* list = spExtraList;
    char* extra = (char*)GetFactionChangesExtraData(list);
    if (extra)
        FactionUtil_IntegrateFactionArrays(dest, block, extra + 0x20);
    else
        FactionUtil_CopyFactionArray(dest, block);
}
}   // namespace ns_Actor_IntegrateFactionArrays

// @f4 0x140dc3ef0
// The sub-object the value is applied to.  src: reasoned name
struct ValueTarget {
    char pad00[0x128];
};

// The object that owns the sub-object.  src: reasoned name
struct ValueOwner {
    char pad00[0x128];
    ValueTarget target;  // +0x128
};

// Produces the current value.  src: reasoned name
extern "C" float Actor_GetNormalizedSpeedFromMoveMode(ValueOwner* self);

// Applies the value to the sub-object.  src: reasoned name
extern "C" void IMovementState_DenormalizeSpeed(ValueTarget* target, float value);

// Recomputes the owner's value and applies it.  src: reasoned name
void Actor_GetSpeedBaseFromMoveMode(ValueOwner* self)
{
    float value = Actor_GetNormalizedSpeedFromMoveMode(self);

    IMovementState_DenormalizeSpeed(&self->target, value);
}

// @f4 0x140dc4040
namespace ns_Actor_FindHorsetoRide {
void ProcessLists_ForHighProcessArray_FindHorsetoRideFunctor(char*, void*);
extern char* BSTSingletonSDMBase_pinstanceS_ProcessLists;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* Actor_FindHorsetoRide(char* self, bool abSteal)
{
    struct Local20 {
        char* f0;
        char* f8;
        uint8_t f10;
    };
    Local20 out1;
    out1.f0 = self;
    char* value1 = BSTSingletonSDMBase_pinstanceS_ProcessLists;
    out1.f10 = abSteal;
    out1.f8 = 0x0;
    ProcessLists_ForHighProcessArray_FindHorsetoRideFunctor(value1, &out1);
    char* value3 = out1.f8;
    return value3;
}
}   // namespace ns_Actor_FindHorsetoRide

// @f4 0x140dc4080
namespace ns_Actor_GetAnimationGraphManagerImpl {
struct Part;
bool AIProcess_GetAnimationGraphManager(Part* part);

// An object with an optional part at +0x2b8.  src: reasoned name
struct Actor {
    char unknown000[0x2b8];
    Part* part;

    bool Actor_GetAnimationGraphManagerImpl();
};

// Hands the part on when there is one.
bool Actor::Actor_GetAnimationGraphManagerImpl()
{
    if (part)
        return AIProcess_GetAnimationGraphManager(part);
    return false;
}
}   // namespace ns_Actor_GetAnimationGraphManagerImpl

// @f4 0x140dc4200
namespace ns_Actor_NotifyAnimationGraphImpl {
void IAnimationGraphManagerHolder_NotifyAnimationGraphImpl();

void Actor_NotifyAnimationGraphImpl(void)
{
    IAnimationGraphManagerHolder_NotifyAnimationGraphImpl();
    return;
}
}   // namespace ns_Actor_NotifyAnimationGraphImpl

// @f4 0x140dc4210
// mov eax, dword ptr [rip -> uiAnimationVariableCacheSizeS_uValue_str]. // src: reasoned name

extern "C" { extern int uiAnimationVariableCacheSizeS_uValue_str; }

int Actor_GetGraphVariableCacheSize(void)
{
    return uiAnimationVariableCacheSizeS_uValue_str;
}

// @f4 0x140dc4220
namespace ns_Actor_GetGraphVariableImpl_BSFixedString_bool {
struct ActorProcess;
struct ProcessData;

ProcessData* AIProcess_GetVariableCache(ActorProcess* process);
bool BSAnimationGraphVariableCache_GetGraphVariable_BSFixedString_bool(ProcessData* data, void* first, void* second);

// The parts of Actor this function needs.
struct Actor
{
    uint8_t pad000[0x2b8];
    ActorProcess* currentProcess;  // 0x2b8

    bool GetGraphVariableImpl(void* first, void* second);
};

// Forwards the query to the actor's process data, failing when there is none.
bool Actor::GetGraphVariableImpl(void* first, void* second)
{
    if (currentProcess)
    {
        ProcessData* data = AIProcess_GetVariableCache(currentProcess);
        if (data && BSAnimationGraphVariableCache_GetGraphVariable_BSFixedString_bool(data, first, second))
            return true;
    }
    return false;
}
}   // namespace ns_Actor_GetGraphVariableImpl_BSFixedString_bool

// @f4 0x140dc4280
namespace ns_Actor_GetGraphVariableImpl_BSFixedString_int {
struct ProcessState;
struct ProcessData;
struct QueryInput;
struct QueryResult;

struct Actor
{
    char actorState[0x2b8];
    ProcessState* process;

    bool GetGraphVariableImpl(const QueryInput* input, QueryResult* result);
};

ProcessData* AIProcess_GetVariableCache(ProcessState* process);
bool BSAnimationGraphVariableCache_GetGraphVariable_BSFixedString_int(ProcessData* data, const QueryInput* input, QueryResult* result);

bool Actor::GetGraphVariableImpl(const QueryInput* input, QueryResult* result)
{
    if (process)
    {
        ProcessData* data = AIProcess_GetVariableCache(process);
        if (data && BSAnimationGraphVariableCache_GetGraphVariable_BSFixedString_int(data, input, result))
            return true;
    }
    return false;
}
}   // namespace ns_Actor_GetGraphVariableImpl_BSFixedString_int

// @f4 0x140dc42e0
namespace ns_Actor_GetGraphVariableImpl_BSFixedString_float {
class BSFixedString;
// src: PDB 1.10.155

class BSAnimationGraphVariableCache;

extern BSAnimationGraphVariableCache* AIProcess_GetVariableCache(AIProcess* process);
extern bool BSAnimationGraphVariableCache_GetGraphVariable_BSFixedString_float(BSAnimationGraphVariableCache* cache, const BSFixedString* variable, float* outValue);

class Actor
{
public:
	char pad[0x2B8];
	AIProcess* pCurrentProcess; // 0x2B8

	// src: PDB 1.10.155
	bool GetGraphVariableImpl(const BSFixedString& arVariable, float& arfOut);
};

bool Actor::GetGraphVariableImpl(const BSFixedString& arVariable, float& arfOut)
{
	AIProcess* process = pCurrentProcess;
	if (process != nullptr)
	{
		BSAnimationGraphVariableCache* variableCache = AIProcess_GetVariableCache(process);
		if (variableCache != nullptr && BSAnimationGraphVariableCache_GetGraphVariable_BSFixedString_float(variableCache, &arVariable, &arfOut))
		{
			return true;
		}
	}
	return false;
}
}   // namespace ns_Actor_GetGraphVariableImpl_BSFixedString_float

// @f4 0x140dc4340
namespace ns_Actor_GetGraphVariableImpl_uint_float {
// The actor's manager object and the target the call is forwarded to.
struct Object;

// The part of the actor this function reads.  src: RTTI (Actor, virtual slot 16)
struct Actor
{
    unsigned char pad00[0x2b8];
    Object* manager;   // 0x2b8
};

extern "C" Object* AIProcess_GetVariableCache(Object* manager);
extern "C" bool BSAnimationGraphVariableCache_GetGraphVariable_uint_float(Object* target, uint32_t value, void* argument);

// Forwards the call through the actor's manager.
extern "C" bool Actor_GetGraphVariableImpl_float(const Actor* self, uint32_t value, void* argument)
{
    Object* manager = self->manager;
    Object* target = manager != 0 ? AIProcess_GetVariableCache(manager) : 0;
    return manager != 0 && target != 0 && BSAnimationGraphVariableCache_GetGraphVariable_uint_float(target, value, argument);
}
}   // namespace ns_Actor_GetGraphVariableImpl_uint_float

// @f4 0x140dc43a0
namespace ns_Actor_GetGraphVariableImpl_uint_bool {
extern "C" void* AIProcess_GetVariableCache(void* self);
extern "C" bool BSAnimationGraphVariableCache_GetGraphVariable_uint_bool(void* self, uint32_t a, void* b);

struct Actor {
    uint8_t unk00[0x2b8];
    void* ptr2b8;
};

extern "C" bool Actor_GetGraphVariableImpl_uint_bool(const Actor* self, uint32_t a, void* b)
{
    void* p = self->ptr2b8;
    if (p != nullptr) {
        void* q = AIProcess_GetVariableCache(p);
        if (q != nullptr) {
            if (BSAnimationGraphVariableCache_GetGraphVariable_uint_bool(q, a, b)) {
                return true;
            }
        }
    }
    return false;
}
}   // namespace ns_Actor_GetGraphVariableImpl_uint_bool

// @f4 0x140dc4400
namespace ns_Actor_GetGraphVariableImpl_uint_int {
void* AIProcess_GetVariableCache(void* process);

// src: reasoned
struct Data
{
    bool BSAnimationGraphVariableCache_GetGraphVariable_uint_int(uint32_t id, void* argument);
};

// src: RTTI
class Actor
{
public:
    virtual void Unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk05();
    virtual void Unk06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual bool GetGraphVariableImpl(uint32_t id, void* argument); // slot 18

    uint8_t unk008[0x2B0];
    void*   process; // 0x2B8
};

// Virtual slot 18: forwards the query to the actor's process data, if any.
bool Actor::GetGraphVariableImpl(uint32_t id, void* argument)
{
    if (process)
    {
        Data* data = static_cast<Data*>(AIProcess_GetVariableCache(process));
        if (data && data->BSAnimationGraphVariableCache_GetGraphVariable_uint_int(id, argument))
            return true;
    }
    return false;
}
}   // namespace ns_Actor_GetGraphVariableImpl_uint_int

// @f4 0x140dc4460
namespace ns_Actor_PreUpdateAnimationGraphManager {
void AnimationFileManagerSingleton_UpdateForManager(char*);
void BSBehaviorGraphSwapSingleton_UpdateForManager(char*, char*);
extern char* BSTSingletonSDMBase_pinstanceS_AnimationFileManagerSingleton;
extern char* BSTSingletonSDMBase_pinstanceS_BSBehaviorGraphSwapSingleton;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void Actor_PreUpdateAnimationGraphManager(char* self, char* aspAnimGraphMgrC)
{
    char* value1 = *reinterpret_cast<char**>(aspAnimGraphMgrC);
    if (value1 != 0) {
        char* value2 = BSTSingletonSDMBase_pinstanceS_AnimationFileManagerSingleton;
        if (value2 != 0) {
            AnimationFileManagerSingleton_UpdateForManager(value2);
        }
        char* value4 = BSTSingletonSDMBase_pinstanceS_BSBehaviorGraphSwapSingleton;
        if (value4 != 0) {
            char* value5 = *reinterpret_cast<char**>(aspAnimGraphMgrC);
            BSBehaviorGraphSwapSingleton_UpdateForManager(value4, value5);
        }
        return;
    }
}
}   // namespace ns_Actor_PreUpdateAnimationGraphManager

// @f4 0x140dc44b0
namespace ns_Actor_PreLoadAnimationGraphManager {
class Actor;
struct Task;
struct TaskDispatcher;

extern TaskDispatcher* BSTSingletonSDMBase_pinstanceS_BSBehaviorGraphSwapSingleton;

void BSBehaviorGraphSwapSingleton_UpdateForManager(TaskDispatcher* dispatcher, Task* task);

void Actor_PreLoadAnimationGraphManager(Actor* context, Task* const& task)
{
    if (!task)
        return;
    TaskDispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSBehaviorGraphSwapSingleton;
    if (dispatcher)
        BSBehaviorGraphSwapSingleton_UpdateForManager(dispatcher, task);
}
}   // namespace ns_Actor_PreLoadAnimationGraphManager

// @f4 0x140dc44d0
namespace ns_Actor_PostLoadAnimationGraphManager {
struct EventManager;
struct EventObject;

extern EventManager* BSTSingletonSDMBase_pinstanceS_AnimationFileManagerSingleton;

void AnimationFileManagerSingleton_ClearAllUnclaimedLoadedIdlesForGraphManager(EventManager* manager, EventObject* object);

struct Actor
{
    void Actor_PostLoadAnimationGraphManager(EventObject** object);
};

// Forwards the object to the event manager when both exist.
void Actor::Actor_PostLoadAnimationGraphManager(EventObject** object)
{
    EventObject* current = *object;
    if (current && BSTSingletonSDMBase_pinstanceS_AnimationFileManagerSingleton)
        AnimationFileManagerSingleton_ClearAllUnclaimedLoadedIdlesForGraphManager(BSTSingletonSDMBase_pinstanceS_AnimationFileManagerSingleton, current);
}
}   // namespace ns_Actor_PostLoadAnimationGraphManager

// @f4 0x140dc44f0
namespace ns_Actor_DoPostAnimationChannelUpdate {
void AIProcess_RunQueuedAnimationActionAndAdjustments(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void Actor_DoPostAnimationChannelUpdate(char* self)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x198));
    if (value1 != 0) {
        AIProcess_RunQueuedAnimationActionAndAdjustments(value1, (self - 0x168));
    }
}
}   // namespace ns_Actor_DoPostAnimationChannelUpdate

// @f4 0x140dc47e0
namespace ns_Actor_ShouldSaveAnimationOnUnloading {
class Actor;

bool Actor_ShouldSaveAnimationOnUnloading(const Actor*)
{
    return false;
}
}   // namespace ns_Actor_ShouldSaveAnimationOnUnloading

// @f4 0x140dc47f0
namespace ns_Actor_ShouldSaveAnimationOnSaving {
class AIProcess
{
public:
    char pad[0xdf];
    uint8_t flag;
};

class Actor
{
public:
    virtual void v0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v5();
    virtual void v6();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void v50();
    virtual void v51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void v76();
    virtual void v77();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void v112();
    virtual void v113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void v139();
    virtual void v140();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual bool ShouldSaveAnimationOnSaving() const;

    char pad[0x10a - 8];
    uint8_t eModelState;
    char pad2[0x300 - 0x10b];
    AIProcess* pCurrentProcess;
    uint32_t Value() const { return pCurrentProcess ? pCurrentProcess->flag : 1; }
};

// src: PC_PDB_2019 0x140dc47f0
//@@BODY
bool Actor::ShouldSaveAnimationOnSaving() const
{
    return eModelState == 2 && Value() == 0;
}
}   // namespace ns_Actor_ShouldSaveAnimationOnSaving

// @f4 0x140dc4820
namespace ns_Actor_ShouldPerformRevert {
struct Local10;

struct Local10
{
	char pad00[0x8];
};

extern unsigned __int64 tes_2;
unsigned __int64 TESObjectREFR_GetHandle(unsigned __int64, void*);
unsigned char TES_IsHandleInQueuedRefArray(unsigned __int64, unsigned __int64);
unsigned char Actor_ShouldBeRagdolled(unsigned __int64);

unsigned char Actor_ShouldPerformRevert(unsigned __int64 auiArg0)
{
	Local10 kLocal10;
	unsigned __int64 handle = TESObjectREFR_GetHandle(auiArg0, &kLocal10);
	unsigned char handleInQueuedRefArray = TES_IsHandleInQueuedRefArray(tes_2, handle);
	if (!(unsigned char)handleInQueuedRefArray)
	{
	unsigned char shouldBeRagdolled = Actor_ShouldBeRagdolled(auiArg0);
	if (!(unsigned char)shouldBeRagdolled)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_Actor_ShouldPerformRevert

// @f4 0x140dc4870
namespace ns_Actor_GetBehaviorRootNameOverrides {
struct Actor;

struct Actor
{
	char pad00[0x300];
	unsigned __int64 pCurrentProcess;
};

unsigned char AIProcess_GetSubGraphIdleManagerRoots(unsigned __int64, unsigned int, unsigned __int64);

unsigned char Actor_GetBehaviorRootNameOverrides(const Actor* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 u3002 = apThis->pCurrentProcess;
	if (u3002)
	{
	unsigned char subGraphIdleManagerRoots = AIProcess_GetSubGraphIdleManagerRoots(u3002, 0, auiArg1);
	unsigned __int64 v1 = subGraphIdleManagerRoots;
	if ((unsigned char)v1)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_Actor_GetBehaviorRootNameOverrides

// @f4 0x140dc48b0
namespace ns_Actor_GetBehaviorRootNameReplacement {
void BSReadWriteLock_LockForRead(void* lock) throw();   // BSSpinLock::Lock (the lock's out-of-line acquire)
void BSReadWriteLock_UnlockRead(void* lock) throw();   // BSSpinLock::Unlock (the lock's out-of-line release)

// src: modding community (BSAutoLock: holds the lock for its scope)
struct ActorExtraAutoLock {
    void* lock;

    explicit ActorExtraAutoLock(void* l) throw() : lock(l) { BSReadWriteLock_LockForRead(lock); }
    ~ActorExtraAutoLock() throw()
    {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

// src: modding community (ExtraDataList: its data at +8, its lock at +0x20)
struct ExtraDataList {
    uint8_t unk00[8];
    uint8_t data[0x18];   // 08
    uint8_t lock[8];      // 20
};

// src: reasoned layout from this function: the extra data of type 0xBB (its target at +0x20)
struct ActorExtraEntry {
    uint8_t unk00[0x20];
    void* target;   // 20
};

// src: RTTI (.?AVActor@@); fields from this function
struct Actor {
    uint8_t unk000[0x100];
    ExtraDataList* spExtraList;   // 100
};

ActorExtraEntry* BaseExtraList_GetExtraData(void* data, uint8_t type) throw();                     // finds the extra data of that type
uint32_t Actor_GetAnimationSex(Actor* actor) throw();                                // a value for the actor
void TESNPC_GetRootBehaviorGraphName_TESRace(void* target, uint32_t value, void* argument, void* extra) throw(); // hands it to the target

// src: RTTI (slot 150 of Actor's vtable); the function's name is not known. Finds the actor's extra data of type
// 0xBB under its lock and, when it has a target, hands the actor's value and the argument to it.
bool Actor_GetBehaviorRootNameReplacement(Actor* actor, void* argument)
{
    ActorExtraEntry* entry;
    {
        ExtraDataList* extra = actor->spExtraList;
        ActorExtraAutoLock locker(extra->lock);
        entry = BaseExtraList_GetExtraData(extra->data, 0xbb);
    }
    if (entry && entry->target) {
        TESNPC_GetRootBehaviorGraphName_TESRace(entry->target, Actor_GetAnimationSex(actor), argument, 0);
        return true;
    }
    return false;
}
}   // namespace ns_Actor_GetBehaviorRootNameReplacement

// @f4 0x140dc4940
namespace ns_Actor_GetBehaviorRootData {
struct Actor;
bool TESObjectREFR_GetBehaviorRootData(Actor *actor);
bool AIProcess_GetSubGraphRootData(void *process, unsigned char action, void *result, bool flag);

bool Actor_GetBehaviorRootData(Actor *actor, bool action, void *result)
{
    if (TESObjectREFR_GetBehaviorRootData(actor)) {
        void *process = *reinterpret_cast<void **>(reinterpret_cast<char *>(actor) + 0x300);
        if (process && AIProcess_GetSubGraphRootData(process, action, result, false))
            return true;
    }
    return false;
}
}   // namespace ns_Actor_GetBehaviorRootData

// @f4 0x140dc49b0
// Does nothing (an empty override or callback).
void Actor_ValidateNewPath()
{
}

// @f4 0x140dc55c0
namespace ns_Actor_CancelTeleportPathFadeOut {
class Actor;

class AIProcess
{
public:
    enum FADE_STATE
    {
        FADE_STATE_NORMAL = 2
    };

    FADE_STATE GetFadeState() const;
    void ForceFadeToNormal(Actor* apActor);

    uint8_t unk000[0xDF];
    uint8_t cProcessLevel;
};

extern bool HasOptionalByteAt10Offset57F(const uint8_t* const* apValue);

class Actor
{
protected:
    void CancelTeleportPathFadeOut();

public:
    int GetProcessLevel() const
    {
        return pCurrentProcess ? pCurrentProcess->cProcessLevel : -1;
    }

    uint64_t unk000[0x60];
    AIProcess* pCurrentProcess;
};

// src: PC_PDB_2019 0x140dc55c0
void Actor::CancelTeleportPathFadeOut()
{
    if (GetProcessLevel() == 0 &&
        pCurrentProcess->GetFadeState() == AIProcess::FADE_STATE_NORMAL &&
        HasOptionalByteAt10Offset57F((const uint8_t* const*)pCurrentProcess))
    {
        pCurrentProcess->ForceFadeToNormal(this);
    }
}
}   // namespace ns_Actor_CancelTeleportPathFadeOut

// @f4 0x140dc5780
namespace ns_Actor_GetPhysicsTransform {
// src: PDB 1.10.155
class NiPoint4
{
public:
    void SetXMVector(DirectX::FXMVECTOR vector) { _mm_store_ps(m_pt, vector); }

    float m_pt[4];
};

// src: PC_PDB_2019 layout and PDB 1.10.155 matrix entries
class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};

// src: PC_PDB_2019 layout and PDB 1.10.155 translation accessors
class NiTransform
{
public:
    __m128 QTranslateScale() const { return _mm_load_ps(&m_Translate.x); }
    void SetTranslateScale(DirectX::FXMVECTOR vector) { _mm_store_ps(&m_Translate.x, vector); }

    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

// src: PDB 1.10.155 position and transform accessors
class bhkCharacterController
{
public:
    virtual ~bhkCharacterController();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Slot03();
    virtual void Slot04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void SetSceneGraphObject();
    virtual void UpdateWorldData();
    virtual void Initialize();
    virtual void Convert();
    virtual void LockMotionImpl();
    virtual void CreateInstance();
    virtual void AddToWorld();
    virtual void RemoveFromWorld();
    virtual void SetCollisionFilterInfo();
    virtual void GetKeepDistanceImpl();
    virtual void InitPhysicsSystemImpl();
    virtual void GetPositionImpl(hkVector4f& arPos, bool abApplyCenterOffset) const;
    virtual void SetPositionImpl();
    virtual void GetPredictedPositionImpl();
    virtual void ClearPreviousStepCachedDataImpl();
    virtual void GetTransformImpl(hkTransformf& arTransform) const;
};

bhkCharacterController* AIProcess_GetCharController(AIProcess* process);
float TESObjectREFR_GetScale(const TESObjectREFR* reference);
void TESObjectREFR_GetPhysicsTransform(const TESObjectREFR* reference, NiTransform& arOutTransform);

// src: PC_PDB_2019 g_XMMask3 and PDB 1.10.155 vHk2BSScaleSC
extern const __m128 DirectX_g_XMMask3;
extern __m128 vHk2BSScaleSC_Actor;

// src: PC_PDB_2019 0x140dc5780
void Actor_GetPhysicsTransform(const Actor* actor, NiTransform& arOutTransform)
{
    AIProcess* process = actor->pCurrentProcess;
    bhkCharacterController* controller;
    if (process && (controller = AIProcess_GetCharController(process)))
    {
        hkTransformf hkworldFromModel;
        controller->GetTransformImpl(hkworldFromModel);
        hkVector4f pos;
        controller->GetPositionImpl(pos, true);
        hkworldFromModel.setTranslation(pos);

        using namespace DirectX;
        const hkRotationf& rotation = hkworldFromModel.getRotation();
        // Q14: The first column uses the mask as the first operand.
        arOutTransform.m_Rotate.m_pEntry[0].SetXMVector(_mm_and_ps(DirectX_g_XMMask3, rotation.getColumn<0>().getQuad()));
        arOutTransform.m_Rotate.m_pEntry[1].SetXMVector(XMVectorAndInt(rotation.getColumn<1>().getQuad(), g_XMMask3));
        arOutTransform.m_Rotate.m_pEntry[2].SetXMVector(XMVectorAndInt(rotation.getColumn<2>().getQuad(), g_XMMask3));
        arOutTransform.SetTranslateScale(XMVectorOrInt(
            XMVectorAndInt(arOutTransform.QTranslateScale(), g_XMMaskW),
            XMVectorMultiply(vHk2BSScaleSC_Actor, hkworldFromModel.getTranslation().getQuad())));
        arOutTransform.m_fScale = TESObjectREFR_GetScale(actor);
        return;
    }

    TESObjectREFR_GetPhysicsTransform(actor, arOutTransform);
}
}   // namespace ns_Actor_GetPhysicsTransform

// @f4 0x140dc58c0
namespace ns_Actor_lambda_7c3109c8_operator_call {
struct Node
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node* a_node, Node* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef
{
    Node* node;
};

uint32_t Actor_lambda_7c3109c8_operator_call(NodeRef* a_this, Node* a_node)
{
    if ((a_node->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace ns_Actor_lambda_7c3109c8_operator_call

// @f4 0x140dc5930
namespace ns_Actor_lambda_0e04ea83_operator_call {
struct Node
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node* a_node, Node* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef
{
    Node* node;
};

uint32_t Actor_lambda_0e04ea83_operator_call(NodeRef* a_this, Node* a_node)
{
    if ((a_node->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace ns_Actor_lambda_0e04ea83_operator_call

// @f4 0x140dc59a0
namespace ns_Actor_lambda_20f57132_operator_call {
struct FilterValue
{
    uint16_t id;
    uint8_t type;
    uint8_t flags;
};
struct FilterContext
{
    const FilterValue* value;
};
typedef uint8_t (*FilterPredicate)(const FilterValue* rule, const FilterValue* value);
extern FilterPredicate** CombatMathUtilities_pCheckIntersectionFunctionArray;

uint32_t Actor_lambda_20f57132_operator_call(const FilterContext* context, const FilterValue* rule)
{
    if (rule->flags & 0x80)
    {
        const FilterValue* value = context->value;
        uint8_t matches = CombatMathUtilities_pCheckIntersectionFunctionArray[rule->type][value->type](rule, value);
        uint8_t expected = rule->flags & 1;
        if (matches != expected)
            return 0;
    }
    return 1;
}
}   // namespace ns_Actor_lambda_20f57132_operator_call

// @f4 0x140dc5a10
namespace ns_Actor_lambda_5a7c05b1_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int Actor_lambda_5a7c05b1_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_Actor_lambda_5a7c05b1_operator_call

// @f4 0x140dc5a40
namespace ns_Actor_lambda_41e2e89f_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int Actor_lambda_41e2e89f_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_Actor_lambda_41e2e89f_operator_call

// @f4 0x140dc5a90
namespace ns_Actor_lambda_0e9ff3fb_operator_call {
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// Actor_lambda_0e9ff3fb_operator_call: notify the optional object, then report success.
int Actor_lambda_0e9ff3fb_operator_call(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}
}   // namespace ns_Actor_lambda_0e9ff3fb_operator_call

// @f4 0x140dc5ac0
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int Actor_lambda_0e9ff3fb_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}

// @f4 0x140dc5c10
namespace ns_CachedUtils_GetCachedDPS {
// src: PC_PDB_2019 0x140dc5c10 (declaration types; members are read and written at byte offsets)

float Actor_CalculateCachedDPS(uint8_t*);

struct Acc58_uint64_t {
    uint8_t pad[0x58];
    uint64_t f;
    uint64_t Get() const { return f; }
};

float CachedUtils_GetCachedDPS(uint8_t* arOwner)
{
    uint64_t v0;
        v0 = (*(uint64_t*)(arOwner + 0x300) != (uint64_t)0) ? ((const Acc58_uint64_t*)(*(uint64_t*)(arOwner + 0x300)))->Get() : (uint64_t)0;
    if ((v0 != (uint64_t)0)) {
        if (((uint8_t)((uint8_t)(~(uint8_t)(*(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0x2c) >> (uint8_t)0x3)) & (uint8_t)0x1) == (uint8_t)0x0)) {
            return *(float*)((uint8_t*)(uint8_t*)v0 + 0x10);
        } else {
            return Actor_CalculateCachedDPS(arOwner);
        }
    } else {
        return Actor_CalculateCachedDPS(arOwner);
    }
}
}   // namespace ns_CachedUtils_GetCachedDPS

// @f4 0x140dc5c50
namespace ns_CachedUtils_GetCachedEyeLevel {
// src: PC_PDB_2019 0x140dc5c50 (declaration types; members are read and written at byte offsets)

float Actor_CalculateCachedEyeLevel(uint8_t*);

struct Acc58_uint64_t {
    uint8_t pad[0x58];
    uint64_t f;
    uint64_t Get() const { return f; }
};

float CachedUtils_GetCachedEyeLevel(uint8_t* arOwner)
{
    uint64_t v0;
        v0 = (*(uint64_t*)(arOwner + 0x300) != (uint64_t)0) ? ((const Acc58_uint64_t*)(*(uint64_t*)(arOwner + 0x300)))->Get() : (uint64_t)0;
    if ((v0 != (uint64_t)0)) {
        if (((uint8_t)((uint8_t)(~(uint8_t)(*(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0x2c) >> (uint8_t)0x9)) & (uint8_t)0x1) == (uint8_t)0x0)) {
            return *(float*)((uint8_t*)(uint8_t*)v0 + 0x14);
        } else {
            return Actor_CalculateCachedEyeLevel(arOwner);
        }
    } else {
        return Actor_CalculateCachedEyeLevel(arOwner);
    }
}
}   // namespace ns_CachedUtils_GetCachedEyeLevel

// @f4 0x140dc5c90
namespace ns_CachedUtils_GetCachedOwnerIsNPC {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

template <class T>
inline const T& FieldAt(const void* object, size_t offset)
{
    return *reinterpret_cast<const T*>(static_cast<const char*>(object) + offset);
}

class CachedValues
{
public:
    bool Value(unsigned bit) const { return ((FieldAt<uint32_t>(this, 0x28) >> bit) & 1) != 0; }
    bool IsDirty(unsigned bit) const { return ((FieldAt<uint32_t>(this, 0x2c) >> bit) & 1) == 0; }
};

class AIProcess
{
public:
    const CachedValues* Cache() const { return FieldAt<CachedValues*>(this, 0x58); }
};

class Actor
{
public:
    bool IsNPC();
};

// src: PC_PDB_2019 0x140dc5c90
bool Actor::IsNPC()
{
    const AIProcess* process = FieldAt<AIProcess*>(this, 0x300);
    const CachedValues* cache = process ? process->Cache() : 0;
    bool result = false;
    if (!cache || cache->IsDirty(25)) {
        typedef bool (*ConditionQuery)(const Actor*);
        const ConditionQuery* vtable = FieldAt<const ConditionQuery*>(this, 0);
        const unsigned calculateOwnerIsNPC = 0x8f8 / sizeof(ConditionQuery);
        result = vtable[calculateOwnerIsNPC](this);
    } else {
        result = cache->Value(1);
    }
    return result;
}
}   // namespace ns_CachedUtils_GetCachedOwnerIsNPC

// @f4 0x140dc5cd0
namespace ns_CachedUtils_GetCachedOwnerIsUndead {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

template <class T>
inline const T& FieldAt(const void* object, size_t offset)
{
    return *reinterpret_cast<const T*>(static_cast<const char*>(object) + offset);
}

class CachedValues
{
public:
    bool Value(unsigned bit) const { return ((FieldAt<uint32_t>(this, 0x28) >> bit) & 1) != 0; }
    bool IsDirty(unsigned bit) const { return ((FieldAt<uint32_t>(this, 0x2c) >> bit) & 1) == 0; }
};

class AIProcess
{
public:
    const CachedValues* Cache() const { return FieldAt<CachedValues*>(this, 0x58); }
};

class Actor
{
public:
    bool IsUndead();
};

// src: PC_PDB_2019 0x140dc5cd0
bool Actor::IsUndead()
{
    const AIProcess* process = FieldAt<AIProcess*>(this, 0x300);
    const CachedValues* cache = process ? process->Cache() : 0;
    bool result = false;
    if (!cache || cache->IsDirty(26)) {
        typedef bool (*ConditionQuery)(const Actor*);
        const ConditionQuery* vtable = FieldAt<const ConditionQuery*>(this, 0);
        const unsigned calculateCachedOwnerIsUndead = 0x8f0 / sizeof(ConditionQuery);
        result = vtable[calculateCachedOwnerIsUndead](this);
    } else {
        result = cache->Value(2);
    }
    return result;
}
}   // namespace ns_CachedUtils_GetCachedOwnerIsUndead

// @f4 0x140dc5d10
namespace ns_CachedUtils_SetCachedRadius {

struct Actor;
struct AIProcess;
struct Type2_58;

struct Actor
{
	char pad00[0x300];
	AIProcess* pCurrentProcess;
};

struct AIProcess
{
	char pad00[0x58];
	NiPointer<Type2_58> p58;
};

struct Type2_58
{
	float f0;
	char pad04[0x28];
	unsigned int u2c;
};

void CachedUtils_SetCachedRadius(const Actor& apThis, float afArg1)
{
	AIProcess* p3002 = (AIProcess*)apThis.pCurrentProcess;
	Type2_58* v1 = p3002 ? (Type2_58*)p3002->p58 : 0;
	if (v1)
	{
	v1->u2c = v1->u2c | 1;
	v1->f0 = afArg1;
	}
}
}   // namespace ns_CachedUtils_SetCachedRadius

// @f4 0x140dc5d40
namespace ns_CachedUtils_SetCachedWidth {

struct Actor;
struct AIProcess;
struct Type2_58;

struct Actor
{
	char pad00[0x300];
	AIProcess* pCurrentProcess;
};

struct AIProcess
{
	char pad00[0x58];
	NiPointer<Type2_58> p58;
};

struct Type2_58
{
	char pad00[0x4];
	float f4;
	char pad08[0x24];
	unsigned int u2c;
};

void CachedUtils_SetCachedWidth(const Actor& apThis, float afArg1)
{
	AIProcess* p3002 = (AIProcess*)apThis.pCurrentProcess;
	Type2_58* v1 = p3002 ? (Type2_58*)p3002->p58 : 0;
	if (v1)
	{
	v1->u2c = v1->u2c | 2;
	v1->f4 = afArg1;
	}
}
}   // namespace ns_CachedUtils_SetCachedWidth

// @f4 0x140dc5d70
namespace ns_CachedUtils_SetCachedLength {

struct Actor;
struct AIProcess;
struct Type2_58;

struct Actor
{
	char pad00[0x300];
	AIProcess* pCurrentProcess;
};

struct AIProcess
{
	char pad00[0x58];
	NiPointer<Type2_58> p58;
};

struct Type2_58
{
	char pad00[0x8];
	float f8;
	char pad0c[0x20];
	unsigned int u2c;
};

void CachedUtils_SetCachedLength(const Actor& apThis, float afArg1)
{
	AIProcess* p3002 = (AIProcess*)apThis.pCurrentProcess;
	Type2_58* v1 = p3002 ? (Type2_58*)p3002->p58 : 0;
	if (v1)
	{
	v1->u2c = v1->u2c | 4;
	v1->f8 = afArg1;
	}
}
}   // namespace ns_CachedUtils_SetCachedLength

// @f4 0x140dc5da0
namespace ns_CachedUtils_SetCachedForwardLength {

struct Actor;
struct AIProcess;
struct Type2_58;

struct Actor
{
	char pad00[0x300];
	AIProcess* pCurrentProcess;
};

struct AIProcess
{
	char pad00[0x58];
	NiPointer<Type2_58> p58;
};

struct Type2_58
{
	char pad00[0xc];
	float fc;
	char pad10[0x1c];
	unsigned int u2c;
};

void CachedUtils_SetCachedForwardLength(const Actor& apThis, float afArg1)
{
	AIProcess* p3002 = (AIProcess*)apThis.pCurrentProcess;
	Type2_58* v1 = p3002 ? (Type2_58*)p3002->p58 : 0;
	if (v1)
	{
	v1->u2c = v1->u2c | 0x8000;
	v1->fc = afArg1;
	}
}
}   // namespace ns_CachedUtils_SetCachedForwardLength

// @f4 0x140dc5dd0
namespace ns_CachedUtils_SetCachedEyeLevel {

struct Actor;
struct AIProcess;
struct Type2_58;

struct Actor
{
	char pad00[0x300];
	AIProcess* pCurrentProcess;
};

struct AIProcess
{
	char pad00[0x58];
	NiPointer<Type2_58> p58;
};

struct Type2_58
{
	char pad00[0x14];
	float f14;
	char pad18[0x14];
	unsigned int u2c;
};

void CachedUtils_SetCachedEyeLevel(const Actor& apThis, float afArg1)
{
	AIProcess* p3002 = (AIProcess*)apThis.pCurrentProcess;
	Type2_58* v1 = p3002 ? (Type2_58*)p3002->p58 : 0;
	if (v1)
	{
	v1->u2c = v1->u2c | 0x200;
	v1->f14 = afArg1;
	}
}
}   // namespace ns_CachedUtils_SetCachedEyeLevel

// @f4 0x140dc5e00
struct CachedValues
{
    uint8_t pad0[0x28];
    uint32_t flags1; // +0x28
    uint32_t flags2; // +0x2c
};


inline CachedValues* AIProcess::QCachedValues() const
{
    return pCachedValues;
}


void CachedUtils_SetCachedOwnerIsNPC(const Actor* apThis, bool abVal)
{
    CachedValues* values = apThis->pCurrentProcess ? apThis->pCurrentProcess->QCachedValues() : NULL;
    if (values != 0)
    {
        if (abVal)
        {
            values->flags1 |= 2;
            values->flags2 |= 0x2000000;
        }
        else
        {
            values->flags1 &= 0xfffffffd;
            values->flags2 |= 0x2000000;
        }
    }
}

// @f4 0x140dc5e40
namespace ns_CachedUtils_SetCachedOwnerIsUndead {
// src: PC_PDB_2019 0x140dc5e40 (declaration types; members are read and written at byte offsets)

struct Acc58_uint64_t {
    uint8_t pad[0x58];
    uint64_t f;
    uint64_t Get() const { return f; }
};

void CachedUtils_SetCachedOwnerIsUndead(uint8_t* arOwner, bool abVal)
{
    uint64_t v0;
        v0 = (*(uint64_t*)(arOwner + 0x300) != (uint64_t)0) ? ((const Acc58_uint64_t*)(*(uint64_t*)(arOwner + 0x300)))->Get() : (uint64_t)0;
    if ((v0 != (uint64_t)0)) {
        if ((abVal != (uint8_t)0x0)) {
            *(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0x28) = (*(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0x28) | 4);
            *(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0x2c) = (*(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0x2c) | 0x4000000);
            return;
        } else {
            *(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0x28) = (*(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0x28) & 0xfffffffbu);
            *(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0x2c) = (*(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0x2c) | 0x4000000);
            return;
        }
    } else {
        return;
    }
}
}   // namespace ns_CachedUtils_SetCachedOwnerIsUndead

// @f4 0x140dc5e80
namespace ns_GetCCWantState {
namespace hknpCharacterState
{
enum hknpCharacterStateType : __int32
{
    HK_CHARACTER_ON_GROUND = 0x0,
    HK_CHARACTER_JUMPING = 0x1,
    HK_CHARACTER_IN_AIR = 0x2,
    HK_CHARACTER_CLIMBING = 0x3,
    HK_CHARACTER_FLYING = 0x4,
    HK_CHARACTER_USER_STATE_0 = 0x5,
    HK_CHARACTER_USER_STATE_1 = 0x6
};
}


// src: PDB 1.10.155
struct RACE_DATA
{
    unsigned char pad000[0x1D8];
    unsigned int uiFlags2; // 0x1D8
};

struct TESRace
{
    RACE_DATA Data;
};

// src: PDB 1.10.155
struct Actor
{
    unsigned char pad000[0x128]; // TESObjectREFR, MagicTarget
    ActorState ActorState;       // 0x128
    unsigned char pad138[0x418 - 0x138];
    TESRace* pRace; // 0x418
};

bool ActorState_DoGetMoveModeBits(const ActorState* pState, unsigned short usMoveModeMask);
bool PowerArmor_QActorInPowerArmor(const Actor& arActorC);

namespace
{
// src: PC_PDB_2019 0x140dc5e80
hknpCharacterState::hknpCharacterStateType GetCCWantState(const Actor& arActorC)
{
    const ActorState* pState = &arActorC.ActorState;
    unsigned int uiWantState = 0;

    if (ActorState_DoGetMoveModeBits(pState, 0x400) && !PowerArmor_QActorInPowerArmor(arActorC))
        return hknpCharacterState::HK_CHARACTER_USER_STATE_0;

    TESRace* pRace = arActorC.pRace;
    if (pRace != nullptr && ((unsigned char)(pRace->Data.uiFlags2 >> 2) & 1) != 0)
        return hknpCharacterState::HK_CHARACTER_USER_STATE_1;

    if (pState->nFlyState != 0 && pState->nFlyState != 5)
        uiWantState = hknpCharacterState::HK_CHARACTER_FLYING;

    return static_cast<hknpCharacterState::hknpCharacterStateType>(uiWantState);
}
}
}   // namespace ns_GetCCWantState

// @f4 0x140dc5f30
namespace ns_ActorItemEquipped_QEventSource {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" int atexit_atonexit(void (*function)());

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class LocalBSTEventSource {
public:
    LocalBSTEventSource() : notifying(false) {}
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

extern uint32_t S26_Actor;
extern LocalBSTEventSource evtSource_Actor;
void atexit_ActorItemEquipped_anonymous_namespace_QEventSource_evtSource();

// src: reasoned name (function-local static BSTEventSource<Event> singleton: guarded construction, atexit destructor)
LocalBSTEventSource* GetEventSource()
{
    if (!(S26_Actor & 1)) {
        S26_Actor |= 1;
        evtSource_Actor.LocalBSTEventSource::LocalBSTEventSource();
        atexit_atonexit(atexit_ActorItemEquipped_anonymous_namespace_QEventSource_evtSource);
    }
    return &evtSource_Actor;
}
}   // namespace ns_ActorItemEquipped_QEventSource

// @f4 0x140dc5fd0
namespace ns_ActorItemEquipped_NotifyOfEquip {
char* ActorItemEquipped_QEventSource();
void BSTEventSource_ActorItemEquipped_Event_Notify(char*, void*);
extern char* TESObjectREFR_pPlayerRefr;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void ActorItemEquipped_NotifyOfEquip(char* apItem, char* apBy)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    if (apBy != 0) {
        char* value1 = TESObjectREFR_pPlayerRefr;
        if (apBy == value1) {
            out1.f0 = apItem;
            out1.f8 = apBy;
            char* result2 = ActorItemEquipped_QEventSource();
            BSTEventSource_ActorItemEquipped_Event_Notify(result2, &out1);
        }
    }
}
}   // namespace ns_ActorItemEquipped_NotifyOfEquip

// @f4 0x140dc6010
namespace ns_ActorKill_QEventSource {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" int atexit_atonexit(void (*function)());

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class LocalBSTEventSource {
public:
    LocalBSTEventSource() : notifying(false) {}
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

extern uint32_t S27_Actor;
extern LocalBSTEventSource evtSource_Actor_2;
void atexit_ActorKill_anonymous_namespace_QEventSource_evtSource();

// src: reasoned name (function-local static BSTEventSource<Event> singleton: guarded construction, atexit destructor)
LocalBSTEventSource* GetEventSource()
{
    if (!(S27_Actor & 1)) {
        S27_Actor |= 1;
        evtSource_Actor_2.LocalBSTEventSource::LocalBSTEventSource();
        atexit_atonexit(atexit_ActorKill_anonymous_namespace_QEventSource_evtSource);
    }
    return &evtSource_Actor_2;
}
}   // namespace ns_ActorKill_QEventSource

// @f4 0x140dc60b0
namespace ns_ActorKill_NotifyOfKill {
char* ActorKill_QEventSource();
void BSTEventSource_ActorKill_Event_Notify(char*, void*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void ActorKill_NotifyOfKill(char* apKiller, char* apVictim)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    out1.f0 = apKiller;
    out1.f8 = apVictim;
    char* result1 = ActorKill_QEventSource();
    BSTEventSource_ActorKill_Event_Notify(result1, &out1);
}
}   // namespace ns_ActorKill_NotifyOfKill

// @f4 0x140dc60e0
namespace ns_DisarmedEvent_QEventSource {
// One sink list of an event source: the heap block of the array plus its element count.
// BSTArray<BSTEventSink<DisarmedEvent::Event>*, BSTArrayHeapAllocator>.  src: PDB 1.10.155
struct DisarmedSinkArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// The event source that every DisarmedEvent register/notify path shares.
// BSTEventSource<DisarmedEvent::Event>.  src: PDB 1.10.155
// The lock fields are aliased so the count can be touched as the volatile word the real
// BSSpinLock has (src: PDB 1.10.155: volatile uiLockCount) and the pair read back whole.
struct DisarmedEventSource {
    union {
        BSSpinLock mLock;                    // 0x00
        struct {
            unsigned mOwningThread;
            volatile unsigned mLockCount;
        };
        volatile unsigned __int64 mLockPair;
    };
    DisarmedSinkArray pSinksA;               // 0x08
    DisarmedSinkArray pPendingRegistersA;    // 0x20
    DisarmedSinkArray pPendingUnregistersA;  // 0x38
    unsigned __int8 cNotifying;              // 0x50
};

// BSTArrayBase::BSTArrayBase and BSTArrayHeapAllocator::BSTArrayHeapAllocator are not declared in
// BSTArray.h yet; call them by placeholder as free functions taking the object pointer.
BSTArrayBase* BSTArrayBase_ctor(BSTArrayBase* a);
BSTArrayHeapAllocator* BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a);

// The runtime's atexit and the dynamic atexit destructor of the event source below.
int atexit_atonexit(void (*fn)(void));
void atexit_DisarmedEvent_anonymous_namespace_QEventSource_evtSource(void);

extern DisarmedEventSource evtSource_Actor_3;   // the shared event source
extern unsigned S28_Actor;              // one-shot init guard for it

// DisarmedEvent::`anonymous namespace'::QEventSource: hands out the shared DisarmedEvent event source,
// constructing it on first use.  src: PDB 1.10.155
DisarmedEventSource* DisarmedEvent_QEventSource()
{
    if (S28_Actor & 1)
        return &evtSource_Actor_3;
    S28_Actor |= 1;
    evtSource_Actor_3.mLock.owningThread = 0;
    evtSource_Actor_3.mLockCount = 0;
    (void)evtSource_Actor_3.mLockPair;
    BSTArrayHeapAllocator_ctor(&evtSource_Actor_3.pSinksA);
    BSTArrayBase_ctor(&evtSource_Actor_3.pSinksA);
    BSTArrayHeapAllocator_ctor(&evtSource_Actor_3.pPendingRegistersA);
    BSTArrayBase_ctor(&evtSource_Actor_3.pPendingRegistersA);
    BSTArrayHeapAllocator_ctor(&evtSource_Actor_3.pPendingUnregistersA);
    BSTArrayBase_ctor(&evtSource_Actor_3.pPendingUnregistersA);
    evtSource_Actor_3.cNotifying = 0;
    atexit_atonexit(&atexit_DisarmedEvent_anonymous_namespace_QEventSource_evtSource);
    return &evtSource_Actor_3;
}
}   // namespace ns_DisarmedEvent_QEventSource

// @f4 0x140dc6180
namespace ns_DisarmedEvent_NotifyOfDisarmedEvent {
char* DisarmedEvent_QEventSource();
void BSTEventSource_DisarmedEvent_Event_Notify(char*, void*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void DisarmedEvent_NotifyOfDisarmedEvent(char* apAttacker, char* apVictim)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    if (apAttacker != 0) {
        if (apVictim != 0) {
            out1.f0 = apAttacker;
            out1.f8 = apVictim;
            char* result1 = DisarmedEvent_QEventSource();
            BSTEventSource_DisarmedEvent_Event_Notify(result1, &out1);
        }
    }
}
}   // namespace ns_DisarmedEvent_NotifyOfDisarmedEvent

// @f4 0x140dc61c0
namespace ns_FactionRankChange_QEventSource {
struct ArrayStorage
{
    void* entries;
    uint32_t capacity;
};

struct WorkArray
{
    ArrayStorage storage;
    ArrayCount count;
};

struct WorkLock
{
    struct OwnerState
    {
        uint32_t owner;
        uint32_t depth;
    };

    union
    {
        volatile OwnerState state;
        volatile uint64_t status;
    };

    void Reset()
    {
        state.owner = 0;
        state.depth = 0;
        (void)status;
    }
};

struct WorkQueues
{
    WorkLock lock;
    WorkArray pending;
    WorkArray active;
    WorkArray completed;
    bool processing;
};

extern WorkQueues evtSource_Actor_4;
extern uint32_t S29_Actor;

ArrayStorage* BSTArrayHeapAllocator_ctor(ArrayStorage* storage);
ArrayCount* BSTArrayBase_ctor(ArrayCount* count);
void atexit_FactionRankChange_anonymous_namespace_QEventSource_evtSource();
int atexit_atonexit(void (*cleanup)());

inline void InitializeArray(WorkArray& array)
{
    BSTArrayHeapAllocator_ctor(&array.storage);
    BSTArrayBase_ctor(&array.count);
}

WorkQueues* FactionRankChange_QEventSource()
{
    if (!(S29_Actor & 1))
    {
        S29_Actor |= 1;
        evtSource_Actor_4.lock.Reset();
        InitializeArray(evtSource_Actor_4.pending);
        InitializeArray(evtSource_Actor_4.active);
        InitializeArray(evtSource_Actor_4.completed);
        evtSource_Actor_4.processing = false;
        atexit_atonexit(atexit_FactionRankChange_anonymous_namespace_QEventSource_evtSource);
    }
    return &evtSource_Actor_4;
}
}   // namespace ns_FactionRankChange_QEventSource

// @f4 0x140dc6260
namespace ns_FactionRankChange_NotifyOfFactionRankChange {
char* FactionRankChange_QEventSource();
void BSTEventSource_FactionRankChange_Event_Notify(char*, void*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FactionRankChange_NotifyOfFactionRankChange(char* apActor, char* apFaction, char acNewRank)
{
    struct Local20 {
        char* f0;
        char* f8;
        uint8_t f10;
    };
    Local20 out1;
    out1.f0 = apActor;
    out1.f8 = apFaction;
    out1.f10 = acNewRank;
    char* result1 = FactionRankChange_QEventSource();
    BSTEventSource_FactionRankChange_Event_Notify(result1, &out1);
}
}   // namespace ns_FactionRankChange_NotifyOfFactionRankChange

// @f4 0x140dc6290
namespace ns_AssaultCrime_QEventSource {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" int atexit_atonexit(void (*function)());

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class LocalBSTEventSource {
public:
    LocalBSTEventSource() : notifying(false) {}
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

extern uint32_t S30_Actor;
extern LocalBSTEventSource evtSource_Actor_5;
void atexit_AssaultCrime_anonymous_namespace_QEventSource_evtSource();

// src: reasoned name (function-local static BSTEventSource<Event> singleton: guarded construction, atexit destructor)
LocalBSTEventSource* GetEventSource()
{
    if (!(S30_Actor & 1)) {
        S30_Actor |= 1;
        evtSource_Actor_5.LocalBSTEventSource::LocalBSTEventSource();
        atexit_atonexit(atexit_AssaultCrime_anonymous_namespace_QEventSource_evtSource);
    }
    return &evtSource_Actor_5;
}
}   // namespace ns_AssaultCrime_QEventSource

// @f4 0x140dc6330
namespace ns_AssaultCrime_NotifyOfAssaultCrime {
// An empty tag object.
struct Event {
};
// Get the target.
void* AssaultCrime_QEventSource();
void BSTEventSource_AssaultCrime_Event_Notify(void* target, const Event& tag);

void AssaultCrime_NotifyOfAssaultCrime()
{
    BSTEventSource_AssaultCrime_Event_Notify(AssaultCrime_QEventSource(), Event());
}
}   // namespace ns_AssaultCrime_NotifyOfAssaultCrime

// @f4 0x140dc6360
namespace ns_MurderCrime_QEventSource {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" int atexit_atonexit(void (*function)());

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class LocalBSTEventSource {
public:
    LocalBSTEventSource() : notifying(false) {}
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

extern uint32_t S31_Actor;
extern LocalBSTEventSource evtSource_Actor_6;
void atexit_MurderCrime_anonymous_namespace_QEventSource_evtSource();

// src: reasoned name (function-local static BSTEventSource<Event> singleton: guarded construction, atexit destructor)
LocalBSTEventSource* GetEventSource()
{
    if (!(S31_Actor & 1)) {
        S31_Actor |= 1;
        evtSource_Actor_6.LocalBSTEventSource::LocalBSTEventSource();
        atexit_atonexit(atexit_MurderCrime_anonymous_namespace_QEventSource_evtSource);
    }
    return &evtSource_Actor_6;
}
}   // namespace ns_MurderCrime_QEventSource

// @f4 0x140dc6400
namespace ns_MurderCrime_NotifyOfMurderCrime {
// An empty tag object.
struct Event {
};
// Get the target.
void* MurderCrime_QEventSource();
void BSTEventSource_MurderCrime_Event_Notify(void* target, const Event& tag);

void MurderCrime_NotifyOfMurderCrime()
{
    BSTEventSource_MurderCrime_Event_Notify(MurderCrime_QEventSource(), Event());
}
}   // namespace ns_MurderCrime_NotifyOfMurderCrime

// @f4 0x140dc6430
namespace ns_GrandTheftHorse_QEventSource {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" int atexit_atonexit(void (*function)());

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class LocalBSTEventSource {
public:
    LocalBSTEventSource() : notifying(false) {}
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

extern uint32_t S32_Actor;
extern LocalBSTEventSource evtSource_Actor_7;
void atexit_GrandTheftHorse_anonymous_namespace_QEventSource_evtSource();

// src: reasoned name (function-local static BSTEventSource<Event> singleton: guarded construction, atexit destructor)
LocalBSTEventSource* GetEventSource()
{
    if (!(S32_Actor & 1)) {
        S32_Actor |= 1;
        evtSource_Actor_7.LocalBSTEventSource::LocalBSTEventSource();
        atexit_atonexit(atexit_GrandTheftHorse_anonymous_namespace_QEventSource_evtSource);
    }
    return &evtSource_Actor_7;
}
}   // namespace ns_GrandTheftHorse_QEventSource

// @f4 0x140dc64d0
namespace ns_GrandTheftHorse_NotifyOfHorseTheft {
// An empty tag object.
struct Event {
};
// Get the target.
void* GrandTheftHorse_QEventSource();
void BSTEventSource_GrandTheftHorse_Event_Notify(void* target, const Event& tag);

void GrandTheftHorse_NotifyOfHorseTheft()
{
    BSTEventSource_GrandTheftHorse_Event_Notify(GrandTheftHorse_QEventSource(), Event());
}
}   // namespace ns_GrandTheftHorse_NotifyOfHorseTheft

// @f4 0x140dc6520
namespace ns_Actor_lambda_8f1e6343_operator_call {
extern void* TaskQueueInterface_pInstance;

struct Source {
    uint8_t pad[0x1c8];
    void* special;
};

struct Alt {
    uint8_t pad[0x30];
    void* value;
};

struct Event {
    Source* source;
    Alt* alt;
    uint8_t pad[8];
    uint32_t id;
};

struct Pair {
    uint32_t kind;
    uint32_t id;
};

struct Handler {
    void* owner;
    void** list;
};

void TaskQueueInterface_QueueReparentWeapon(void* table, void* owner, void* src, uint32_t id, bool flag);
void AIProcess_NotifyInventoryEvent(void* list, Pair* p);
void ActorSounds_PlayWeaponIdleSound(void* owner, uint32_t id, void* value);

int Actor_lambda_8f1e6343_operator_call(Handler* self, Event* ev)
{
    if (ev->source)
        TaskQueueInterface_QueueReparentWeapon(TaskQueueInterface_pInstance, self->owner, ev->source, ev->id, true);
    Pair p;
    p.kind = 1;
    p.id = ev->id;
    AIProcess_NotifyInventoryEvent(*self->list, &p);
    void* v;
    if (ev->alt)
        v = ev->alt->value;
    else
        v = ev->source->special;
    if (v)
        ActorSounds_PlayWeaponIdleSound(self->owner, ev->id, v);
    return 1;
}
}   // namespace ns_Actor_lambda_8f1e6343_operator_call

// @f4 0x140dc65d0
namespace ns_Actor_lambda_5f10216f_operator_call {
struct Manager;
struct Target;
struct Queue;

extern Manager* TaskQueueInterface_pInstance;

struct Handler {
    void* owner;
    Queue** queue;
};

struct Event {
    void* source;
    uint8_t unk08[0x10];
    uint32_t id;
    uint8_t unk1C[0x4];
    Target* target;
};

struct Message {
    uint32_t type;
    uint32_t id;
};

void TaskQueueInterface_QueueReparentWeapon(Manager* manager, void* owner, void* source, uint32_t id, bool flag);
void AIProcess_NotifyInventoryEvent(Queue* queue, Message* message);
void EquippedWeaponData_ReleaseSounds(Target* target, uint32_t flags);

// Forwards the event to the manager when it has a source, queues a type-2 message and updates the target.
uint32_t Actor_lambda_5f10216f_operator_call(Handler* handler, Event* event)
{
    if (event->source)
        TaskQueueInterface_QueueReparentWeapon(TaskQueueInterface_pInstance, handler->owner, event->source, event->id, false);
    Message message;
    message.type = 2;
    message.id = event->id;
    AIProcess_NotifyInventoryEvent(*handler->queue, &message);
    EquippedWeaponData_ReleaseSounds(event->target, 0);
    return 1;
}
}   // namespace ns_Actor_lambda_5f10216f_operator_call

// @f4 0x140dc6660
namespace ns_Actor_lambda_2bf67c7c_operator_call {
struct Actor_lambda_2bf67c7c_operator_call_Inner;
struct Actor_lambda_2bf67c7c_operator_call_Target
{
    uint8_t unk00[0x20];
    Actor_lambda_2bf67c7c_operator_call_Inner* inner; // 0x20
};
void EquippedWeaponData_ReleaseSounds(Actor_lambda_2bf67c7c_operator_call_Inner* target, uint8_t value);

// Reasoned: applies the referenced byte value to the target; continues.
struct Actor_lambda_2bf67c7c_operator_call_Functor
{
    int32_t Actor_lambda_2bf67c7c_operator_call(Actor_lambda_2bf67c7c_operator_call_Target* target);

    const uint8_t* value; // 0x00
};

int32_t Actor_lambda_2bf67c7c_operator_call_Functor::Actor_lambda_2bf67c7c_operator_call(Actor_lambda_2bf67c7c_operator_call_Target* target)
{
    EquippedWeaponData_ReleaseSounds(target->inner, *value);
    return 1;
}
}   // namespace ns_Actor_lambda_2bf67c7c_operator_call

// @f4 0x140dc6690
namespace ns_Actor_lambda_27e767d5_operator_call {
void EquippedWeaponData_StopLoopingFireSounds(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t Actor_lambda_27e767d5_operator_call(void* self, char* arEquippedWeapon)
{
    char* value1 = *reinterpret_cast<char**>((arEquippedWeapon + 0x20));
    EquippedWeaponData_StopLoopingFireSounds(value1);
    return 1;
}
}   // namespace ns_Actor_lambda_27e767d5_operator_call

// @f4 0x140dc66b0
namespace ns_Actor_lambda_27e767d5_helper_func_cdecl {
void EquippedWeaponData_StopLoopingFireSounds(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t Actor_lambda_27e767d5_helper_func_cdecl(char* arEquippedWeapon)
{
    char* value1 = *reinterpret_cast<char**>((arEquippedWeapon + 0x20));
    EquippedWeaponData_StopLoopingFireSounds(value1);
    return 1;
}
}   // namespace ns_Actor_lambda_27e767d5_helper_func_cdecl

// @f4 0x140dc66e0
float AiFormulas_GetWaterKnockdownMult(uint32_t);

extern float fWaterKnockdownVelocity_uValue_str;

float CalcVelocityMult(uint64_t apRace)
{
    if (!(apRace == 0)) {
        const uint32_t value91 = *reinterpret_cast<const uint32_t*>(apRace + 0x1ac);
        const float callResult221 = AiFormulas_GetWaterKnockdownMult(value91);
        const float value271 = fWaterKnockdownVelocity_uValue_str;
        return (value271 * callResult221);
    } else {
        const float callResult221 = AiFormulas_GetWaterKnockdownMult(1);
        const float value271 = fWaterKnockdownVelocity_uValue_str;
        return (value271 * callResult221);
    }
}

// @f4 0x140dc6720
namespace ns_Actor_lambda_777d0212_operator_call {
struct ActionReceiver;
struct CommandDescriptor;

struct ActionArguments {
    unsigned char argumentState[0x20];
    ActionReceiver* receiver;
};

void EquippedWeaponData_ReleaseSounds(ActionReceiver* receiver, bool immediate);

int Actor_lambda_777d0212_operator_call(const CommandDescriptor*, const ActionArguments& arguments)
{
    EquippedWeaponData_ReleaseSounds(arguments.receiver, true);
    return 1;
}
}   // namespace ns_Actor_lambda_777d0212_operator_call

// @f4 0x140dc6740
namespace ns_Actor_lambda_777d0212_helper_func_cdecl {
extern "C" {
    void EquippedWeaponData_ReleaseSounds(void* param_rcx, uint8_t param_rdx);
}

int32_t Actor_lambda_777d0212_helper_func_cdecl(void* arEquippedWeapon)
{
    struct ParamRCX {
        uint8_t unk00[0x20];
        void* field_0x20;
    };

    ParamRCX* self = (ParamRCX*)arEquippedWeapon;
    void* param_rcx_deref = self->field_0x20;

    EquippedWeaponData_ReleaseSounds(param_rcx_deref, 1);

    return 1;
}
}   // namespace ns_Actor_lambda_777d0212_helper_func_cdecl

// @f4 0x140dc6770
namespace ns_AddLevItemToActor {
// src: PC_PDB_2019 0x140dc6770
// bool `anonymous namespace'::AddLevItemToActor(TESLevItem* apItem, Actor& arActor): rolls the leveled item list at
// the actor's level and adds every resulting bound object to the actor's inventory, with its extra data.

extern int32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* manager, int32_t* state);                                    // MemoryManager::UpdateInitState
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);    // MemoryManager::Allocate
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);                        // MemoryManager::Deallocate

inline void* MemoryManagerAllocate(size_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

inline void MemoryManagerFree(void* memory) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

class ExtraDataList {
public:
    long refCount;  // 00
    uint8_t unknown04[0x24];
};

ExtraDataList* ExtraDataList_ctor(ExtraDataList* list);  // ExtraDataList::ExtraDataList
void ExtraDataList_dtor(ExtraDataList* list);            // ExtraDataList::~ExtraDataList

class ExtraListPointer {
public:
    ExtraListPointer() : list(0) {}

    ExtraListPointer(const ExtraListPointer& other) : list(other.list) {
        if (list) {
            _InterlockedIncrement(&list->refCount);
        }
    }

    void Release() {
        if (list && _InterlockedExchangeAdd(&list->refCount, -1) - 1 == 0) {
            ExtraDataList_dtor(list);
            MemoryManagerFree(list);
        }
    }

    ExtraDataList* list;
};

class TESBoundObject;

struct TESFormVtbl {
    void* unknownSlots[46];
    bool (*IsBoundObject)(TESBoundObject* form);  // 170
};

class TESBoundObject {
public:
    TESFormVtbl* vtable;  // 00
};

class ContainerItemExtra {
public:
    uint8_t data[0x20];
};

bool ContainerItemExtra_IsDefault(const ContainerItemExtra* extra);                                                 // ContainerItemExtra::IsDefault
void ContainerItemExtra_AddToExtraDataList(const ContainerItemExtra* extra, ExtraListPointer list, TESBoundObject* object);  // ContainerItemExtra::AddToExtraDataList
void ContainerItemExtra_dtor(ContainerItemExtra* extra);                                                       // ContainerItemExtra::~ContainerItemExtra

class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* scrapHeap;    // 00
    void* data;         // 08
    uint32_t capacity;  // 10
};

void BSTArrayBase_ctor(BSTArrayBase* base);                                                                  // BSTArrayBase::BSTArrayBase
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);  // InitialReserve
void BSTArrayBase_dtor(BSTArrayBase* base);                                                                  // BSTArrayBase::~BSTArrayBase
void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* allocator);                                                    // BSScrapArrayAllocator::Deallocate

struct INSTANCE_FILTER;

struct ExtraScrapArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    void Destroy() {
        if (allocator.data) {
            BSScrapArrayAllocator_Deallocate(&allocator);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }
};

struct CALCED_OBJECT {
    TESBoundObject* pForm;             // 00
    uint8_t unknown08[0x8];
    uint32_t iCount;                   // 10
    uint32_t unknown14;
    ContainerItemExtra itemExtra;      // 18
    ExtraScrapArray extraArray;        // 38
};

struct CalcedObjectArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    CalcedObjectArray() {
        allocator.scrapHeap = 0;
        allocator.data = 0;
        allocator.capacity = 0;
        BSTArrayBase_ctor(&base);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
        BSTArrayBase_InitialReserve(&base, functor, 16, sizeof(CALCED_OBJECT));
    }

    void Destroy() {
        CALCED_OBJECT* items = static_cast<CALCED_OBJECT*>(allocator.data);
        if (items) {
            uint32_t size = base.size;
            for (uint32_t index = 0; index < size; ++index) {
                items->extraArray.Destroy();
                ContainerItemExtra_dtor(&items->itemExtra);
                ++items;
            }
            BSScrapArrayAllocator_Deallocate(&allocator);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    CALCED_OBJECT& operator[](uint32_t index) { CALCED_OBJECT* items = static_cast<CALCED_OBJECT*>(allocator.data); return items[index]; }
};

class TESActorBaseData {
};

uint16_t TESActorBaseData_GetLevel(const TESActorBaseData* data);  // TESActorBaseData::GetLevel

class TESNPC {
public:
    uint8_t unknown00[0x68];
    TESActorBaseData actorData;  // 68
};


void TESLeveledList_CalculateCurrentFormList(TESLeveledList* list, uint16_t level, uint16_t count, CalcedObjectArray& results, int allBelowForce,
    bool useChanceNone, INSTANCE_FILTER* filter, void* instanceData);  // TESLeveledList::CalculateCurrentFormList

class TESLevItem {
public:
    uint8_t unknown00[0x68];
    TESLeveledList leveledList;  // 68
};

class Actor;

struct ActorVtbl {
    void* unknownSlots[122];
    void (*AddObjectToContainer)(Actor* actor, TESBoundObject* object, ExtraListPointer extraList, int count, void* fromRef, int reason);  // 3d0
};

class Actor {
public:
    ActorVtbl* vtable;            // 000
    uint8_t unknown008[0xd8];
    TESNPC* baseForm;             // 0e0
};

bool AddLevItemToActor(TESLevItem* apItem, Actor& arActor) {
    bool added = false;
    if (apItem) {
        CalcedObjectArray calcobjA;
        TESLeveledList_CalculateCurrentFormList(&apItem->leveledList, TESActorBaseData_GetLevel(&arActor.baseForm->actorData), 1, calcobjA, 0, true, 0, 0);
        for (uint32_t index = 0; index < calcobjA.base.size; ++index) {
            TESBoundObject* form = calcobjA[index].pForm;
            if (form && form->vtable->IsBoundObject(form)) {
                TESBoundObject* object = calcobjA[index].pForm;
                if (object) {
                    added = true;
                    ExtraListPointer extraList;
                    if (!ContainerItemExtra_IsDefault(&calcobjA[index].itemExtra)) {
                        void* memory = MemoryManagerAllocate(sizeof(ExtraDataList));
                        if (memory) {
                            ExtraDataList* list = ExtraDataList_ctor(static_cast<ExtraDataList*>(memory));
                            if (list) {
                                _InterlockedIncrement(&list->refCount);
                                extraList.list = list;
                            }
                        }
                        ContainerItemExtra_AddToExtraDataList(&calcobjA[index].itemExtra, extraList, calcobjA[index].pForm);
                        arActor.vtable->AddObjectToContainer(&arActor, object, extraList, calcobjA[index].iCount, 0, 0);
                        extraList.Release();
                    } else {
                        arActor.vtable->AddObjectToContainer(&arActor, object, ExtraListPointer(), calcobjA[index].iCount, 0, 0);
                    }
                }
            }
        }
        calcobjA.Destroy();
    }
    return added;
}
}   // namespace ns_AddLevItemToActor

// @f4 0x140dc6a50
namespace ns_Actor_lambda_45bbf941_operator_call {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class BSFixedString
{
public:
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }

    const void* pData;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        const_iterator(const T* apEntry) : pEntry(apEntry) {}
        const T& operator*() const { return *pEntry; }
        const_iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const const_iterator& arOther) const { return pEntry != arOther.pEntry; }

    private:
        const T* pEntry;
    };

    const_iterator begin() const
    {
        return const_iterator(!size ? 0 : static_cast<const T*>(data));
    }

    const_iterator end() const
    {
        return const_iterator(!size ? 0 : static_cast<const T*>(data) + size);
    }
};

template <class T>
class BSTSmartPointer
{
public:
    operator bool() const { return pPtr != 0; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

namespace Movement
{
    // Walk and run speeds for each direction; only passed on by reference here.
    struct MaxSpeeds
    {
        float fSpeeds[7][2];
    };
}

namespace MovementUtils
{
    bool CanStrafe(const Movement::MaxSpeeds& arSpeeds);
}


class BGSMovementType : public TESForm
{
public:
    static BGSMovementType* GetMovementTypeFromID(const BSFixedString& arID);

    BSFixedString MovementTypeID;
    Movement::MaxSpeeds MaxSpeeds;
};

// The per-project data an animation graph shares with others built from the same project.
struct ProjectDBData
{
    uint64_t qwProjectState[30]; // not read here
    BSTArray<BSFixedString> MovementTypeIDs;
};

class BShkbAnimationGraph
{
public:
    const BSFixedString& GetGraphTypeImpl() const;

    const BSTArray<BSFixedString>* QMovementTypeIDs() const
    {
        return pProjectData ? &pProjectData->MovementTypeIDs : 0;
    }

    uint64_t qwGraphState[110]; // not read here
    ProjectDBData* pProjectData;
};

// The project name of the graph that drives movement.
extern BSFixedString BShkbAnimationGraph_GraphTypeName;

// Stops at the first movement type that allows strafing.
struct MovementTypeCanStrafeFunctor
{
    MovementTypeCanStrafeFunctor(bool& arbCanStrafe) : rbCanStrafe(arbCanStrafe) {}

    BSContainer::ForEachResult operator()(const BSFixedString& arID) const
    {
        const BGSMovementType* pMovementType = BGSMovementType::GetMovementTypeFromID(arID);
        rbCanStrafe = pMovementType && MovementUtils::CanStrafe(pMovementType->MaxSpeeds);
        return rbCanStrafe ? BSContainer::kStop : BSContainer::kContinue;
    }

    bool& rbCanStrafe;
};

// Visits an actor's animation graphs until one of the main graph's movement types allows strafing.
struct CanStrafeGraphVisitor
{
    bool& bCanStrafe;

    BSContainer::ForEachResult Actor_lambda_45bbf941_operator_call(const BSTSmartPointer<BShkbAnimationGraph>& arspGraph) const;
};

// src: PC_PDB_2019 0x140dc6a50
BSContainer::ForEachResult CanStrafeGraphVisitor::Actor_lambda_45bbf941_operator_call(const BSTSmartPointer<BShkbAnimationGraph>& arspGraph) const
{
    if (arspGraph && arspGraph->GetGraphTypeImpl() == BShkbAnimationGraph_GraphTypeName)
    {
        const BSTArray<BSFixedString>* pMovementTypeIDs = arspGraph->QMovementTypeIDs();
        if (pMovementTypeIDs)
        {
            MovementTypeCanStrafeFunctor kFunctor(bCanStrafe);
            for (const BSFixedString& rID : *pMovementTypeIDs)
            {
                if (kFunctor(rID) != BSContainer::kContinue)
                {
                    break;
                }
            }
        }
    }
    return bCanStrafe ? BSContainer::kStop : BSContainer::kContinue;
}
}   // namespace ns_Actor_lambda_45bbf941_operator_call

// @f4 0x140dc6b40
// Actor_lambda_83310ab6_operator_call: records whether the current movement type allows strafing.

extern void* BGSMovementType_GetMovementTypeFromID(const void* id);
extern bool MovementUtils_CanStrafe(const void* speeds);

int Actor_lambda_83310ab6_operator_call(uint8_t** flagOut, const void* id)
{
    void* movement = BGSMovementType_GetMovementTypeFromID(id);
    int result = 0;
    **flagOut = (uint8_t)((movement != nullptr && MovementUtils_CanStrafe((const char*)movement + 0x28)) ? 1 : 0);
    result = (**flagOut == 0);
    return result;
}

// @f4 0x140dc6bb0
namespace ns_Actor_lambda_8fcb0e5b_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    Object4* m0;
};

struct Object2
{
    Object3* m0;
    Object5* m8;
};

struct Object3
{
    int m0;
};

struct Object4
{
    virtual void* unk0(int, int, void*);
    int m8;
    uint8_t padc[0x4];
    int m10;
};

struct Object5
{
    unsigned char m0;
};

int Actor_lambda_8fcb0e5b_operator_call(Object2* apArg1, Object* apArg2)
{
    if (apArg2->m0->m10 == apArg1->m0->m0)
    {
        int value3 = apArg1->m0->m0;
        apArg1->m8->m0 = 1;
        Object4* value = apArg2->m0;
        if (value != 0)
        {
            if (_InterlockedDecrement((long*)&value->m8) == 0)
            {
                value->unk0(1, value3, apArg1);
            }
        }
        return 0;
    }
    if (apArg2->m0 != 0)
    {
        Object4* value5 = apArg2->m0;
        int value7 = apArg1->m0->m0;
        if (_InterlockedDecrement((long*)&apArg2->m0->m8) == 0)
        {
            value5->unk0(1, value7, apArg1);
        }
    }
    return 1;
}
}   // namespace ns_Actor_lambda_8fcb0e5b_operator_call

// @f4 0x140dc6f60
namespace ns_Actor_lambda_5ce2c1dc_operator_call {
extern "C" {
    void Actor_RemoveTorch(void* param_rcx, uint32_t param_edx);
}

struct TargetStruct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
};

int32_t Actor_lambda_5ce2c1dc_operator_call(TargetStruct* self, TargetStruct* arEquippedItem)
{
    uint32_t val = arEquippedItem->unk18;
    void* target = *(void**)((uint8_t*)self);
    Actor_RemoveTorch(target, val);
    return 1;
}
}   // namespace ns_Actor_lambda_5ce2c1dc_operator_call

// @f4 0x140dc6f90
namespace ns_Actor_lambda_67fe10fa_operator_call {
void TaskQueueInterface_QueueAttachTorch(char*, char*, char*, uint32_t);
extern char* TaskQueueInterface_pInstance;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t Actor_lambda_67fe10fa_operator_call(char* self, char* arEquippedItem)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arEquippedItem + 0x18));
    char* value2 = *reinterpret_cast<char**>(arEquippedItem);
    char* value3 = *reinterpret_cast<char**>(self);
    char* value4 = TaskQueueInterface_pInstance;
    TaskQueueInterface_QueueAttachTorch(value4, value3, value2, value1);
    return 1;
}
}   // namespace ns_Actor_lambda_67fe10fa_operator_call

// @f4 0x140dc6fc0
namespace ns_Actor_lambda_9f862c18_operator_call {
extern float appTimer_fDelta;
void AimModel_Update(void*, float);

int Actor_lambda_9f862c18_operator_call(void* apArg1, void* apArg2)
{
    AimModel_Update(apArg2, appTimer_fDelta);
    return 1;
}
}   // namespace ns_Actor_lambda_9f862c18_operator_call

// @f4 0x140dc6ff0
namespace ns_Actor_lambda_9f862c18_helper_func_cdecl {
extern float appTimer_fDelta;
void AimModel_Update(void*, float);

int Actor_lambda_9f862c18_helper_func_cdecl(void* apArg1)
{
    AimModel_Update(apArg1, appTimer_fDelta);
    return 1;
}
}   // namespace ns_Actor_lambda_9f862c18_helper_func_cdecl

// @f4 0x140dc7050
namespace ns_Actor_lambda_c0ccfbcf_operator_call {
char* ExtraDataList_GetInstanceData(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t Actor_lambda_c0ccfbcf_operator_call(char* self, char* arStack)
{
    char* value1 = *reinterpret_cast<char**>(self);
    char* value2 = *reinterpret_cast<char**>((arStack + 0x18));
    char* value3 = *reinterpret_cast<char**>((value1 + 0x8));
    char* result4 = ExtraDataList_GetInstanceData(value2);
    if (value3 == result4) {
        char* value6 = *reinterpret_cast<char**>((self + 0x8));
        *reinterpret_cast<char**>(value6) = arStack;
        return 0;
    }
    char* value5 = *reinterpret_cast<char**>((self + 0x10));
    *reinterpret_cast<uint32_t*>(value5) += 1;
    return 1;
}
}   // namespace ns_Actor_lambda_c0ccfbcf_operator_call

// @f4 0x140dc70f0
namespace ns_Actor_lambda_7ec0060f_operator_call {
void MagicItem_Preload(void*, void*);

int Actor_lambda_7ec0060f_operator_call(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        MagicItem_Preload(apArg2, apArg2);
    }
    return 1;
}
}   // namespace ns_Actor_lambda_7ec0060f_operator_call

// @f4 0x140dc7120
namespace ns_Actor_lambda_7ec0060f_helper_func_cdecl {
void MagicItem_Preload(void*);

int Actor_lambda_7ec0060f_helper_func_cdecl(void* apArg1)
{
    if (apArg1 != 0)
    {
        MagicItem_Preload(apArg1);
    }
    return 1;
}
}   // namespace ns_Actor_lambda_7ec0060f_helper_func_cdecl

// @f4 0x140dc7150
namespace ns_Actor_lambda_56ca07aa_operator_call {
void MagicItem_Preload(void*, void*);

int Actor_lambda_56ca07aa_operator_call(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        MagicItem_Preload(apArg2, apArg2);
    }
    return 1;
}
}   // namespace ns_Actor_lambda_56ca07aa_operator_call

// @f4 0x140dc7180
namespace ns_Actor_lambda_56ca07aa_helper_func_cdecl {
void MagicItem_Preload(void*);

int Actor_lambda_56ca07aa_helper_func_cdecl(void* apArg1)
{
    if (apArg1 != 0)
    {
        MagicItem_Preload(apArg1);
    }
    return 1;
}
}   // namespace ns_Actor_lambda_56ca07aa_helper_func_cdecl

// @f4 0x140dc71b0
namespace ns_Actor_lambda_971a580d_operator_call {
void MagicItem_Unload(void*, unsigned char);

int Actor_lambda_971a580d_operator_call(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        MagicItem_Unload(apArg2, 1);
    }
    return 1;
}
}   // namespace ns_Actor_lambda_971a580d_operator_call

// @f4 0x140dc71e0
namespace ns_Actor_lambda_971a580d_helper_func_cdecl {
void MagicItem_Unload(void*, unsigned char);

int Actor_lambda_971a580d_helper_func_cdecl(void* apArg1)
{
    if (apArg1 != 0)
    {
        MagicItem_Unload(apArg1, 1);
    }
    return 1;
}
}   // namespace ns_Actor_lambda_971a580d_helper_func_cdecl

// @f4 0x140dc7230
namespace ns_Actor_lambda_3c1d99f4_operator_call {
extern "C" void Actor_AdjustArrowsInQuiver(void* self, void* a, uint32_t b, uint32_t c);

struct Cls {
    void* vtable;
    void* unk08;
};

struct Cls_arg {
    uint8_t unk00[0x18];
    uint32_t unk18;
    uint8_t unk1c[0x4];
    void* unk20;
};

extern "C" uint32_t Actor_lambda_3c1d99f4_operator_call(Cls* self, Cls_arg* arg)
{
    void* vtable = *reinterpret_cast<void**>(self->vtable);
    void* target = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtable) + 0xe0);
    void* other = arg->unk20;
    if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(other) + 0x10) == target) {
        void* obj = self->unk08;
        uint32_t count = arg->unk18;
        void* vf = *reinterpret_cast<void**>(obj);
        typedef void* (*Fn)(void*);
        void* result = reinterpret_cast<Fn>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vf) + 0x510))(obj);
        Actor_AdjustArrowsInQuiver(self->unk08, result, count, 0);
    }
    return 1;
}
}   // namespace ns_Actor_lambda_3c1d99f4_operator_call

// @f4 0x140dc72b0
namespace ns_Actor_lambda_a33f43eb_operator_call {
struct SharedObject
{
    virtual void DeleteThis(int32_t flags);
    volatile long references;
};

struct ObjectHandle
{
    void* object;
    SharedObject* shared;
};

struct TargetData
{
    uint8_t unk00[0x68];
    void* anchor;
};

struct TargetSource
{
    uint8_t unk00[0x200];
    void* anchor;
};

struct TargetContext
{
    TargetSource* source;
    TargetData* data;
    uint64_t extra;
};

struct Handler
{
    void** owner;
    void* unk08;

    int32_t Actor_lambda_a33f43eb_operator_call(TargetContext* context);
};

extern void* BSTSingletonSDMBase_pinstanceS_ActorEquipManager;

void BGSObjectInstance_ctor_TESForm(ObjectHandle* handle, void* object, void* unused);
void ActorEquipManager_EquipObject(void* manager, void* target, ObjectHandle* handle, void* unused, int32_t mode, uint64_t extra,
    bool flagA, bool flagB, bool flagC, bool flagD, bool flagE);

int32_t Handler::Actor_lambda_a33f43eb_operator_call(TargetContext* context)
{
    void* anchor = context->data ? context->data->anchor : context->source->anchor;
    void* expected = *owner;
    if (anchor == expected)
    {
        ObjectHandle handle;
        BGSObjectInstance_ctor_TESForm(&handle, expected, 0);
        ActorEquipManager_EquipObject(BSTSingletonSDMBase_pinstanceS_ActorEquipManager, unk08, &handle, 0, 1, context->extra, false, false, true, false, false);
        SharedObject* shared = handle.shared;
        if (shared && !_InterlockedDecrement(&shared->references))
            shared->DeleteThis(1);
    }
    return 1;
}
}   // namespace ns_Actor_lambda_a33f43eb_operator_call

// @f4 0x140dc76e0
namespace ns_Actor_lambda_aaae007d_operator_call {
struct Arg1;
struct Type1_0;
struct Localm18;
struct Object;
class Type4_8;

struct Arg1
{
	Type1_0* p0;
	char pad08[0x8];
	unsigned __int64 u10;
};

struct Type1_0
{
	char pad00[0x1a];
	unsigned char u1a;
};

struct Localm18
{
	char pad00[0x8];
	Type4_8* p8;
};

struct Object
{
	unsigned __int64 u0;
};

class Type4_8
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_ActorEquipManager;
void BGSObjectInstance_ctor_TESForm(void*, Type1_0*, unsigned int);
void ActorEquipManager_UnequipObject(unsigned __int64, unsigned __int64, void*, unsigned int, unsigned __int64, unsigned int, unsigned char, unsigned char, unsigned char, unsigned char, unsigned __int64);

unsigned int Actor_lambda_aaae007d_operator_call(Object* apThis, Arg1* apArg1)
{
	Localm18 kLocalm18;
	Type1_0* v0 = apArg1->p0;
	unsigned char u1a2 = apArg1->p0->u1a;
	if ((unsigned char)u1a2 == 0x22 || (unsigned char)u1a2 == 0x1d)
	{
	BGSObjectInstance_ctor_TESForm(&kLocalm18, v0, 0);
	ActorEquipManager_UnequipObject(BSTSingletonSDMBase_pinstanceS_ActorEquipManager, apThis->u0, &kLocalm18, 1, apArg1->u10, 0xffffffff, 0, 0, 1, 0, 0);
	Type4_8* v2 = kLocalm18.p8;
	if (v2)
	{
	if (!_InterlockedDecrement(&v2->u8))
	{
	v2->V0(1);
	}
	}
	}
	return 1;
}
}   // namespace ns_Actor_lambda_aaae007d_operator_call

// @f4 0x140dc77b0
namespace ns_Actor_lambda_765c7404_operator_call {
struct Object;
struct Arg1;
struct Type2_20;
struct Type3_0;
struct Type4_8;
class Type5_10;

struct Object
{
	Type3_0* p0;
	Type4_8* p8;
	Type5_10* p10;
};

struct Arg1
{
	char pad00[0x18];
	unsigned int u18;
	char pad1c[0x4];
	Type2_20* p20;
};

struct Type2_20
{
	char pad00[0x10];
	unsigned __int64 u10;
	unsigned int u18;
};

struct Type3_0
{
	unsigned __int64 u0;
};

struct Type4_8
{
	unsigned int u0;
};

class Type5_10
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
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual void V74();
	virtual void V75();
	virtual void V76();
	virtual void V77();
	virtual void V78();
	virtual void V79();
	virtual void V80();
	virtual void V81();
	virtual void V82();
	virtual void V83();
	virtual void V84();
	virtual void V85();
	virtual void V86();
	virtual void V87();
	virtual void V88();
	virtual void V89();
	virtual void V90();
	virtual void V91();
	virtual void V92();
	virtual void V93();
	virtual void V94();
	virtual void V95();
	virtual void V96();
	virtual void V97();
	virtual void V98();
	virtual void V99();
	virtual void V100();
	virtual void V101();
	virtual void V102();
	virtual void V103();
	virtual void V104();
	virtual void V105();
	virtual void V106();
	virtual void V107();
	virtual void V108();
	virtual void V109();
	virtual void V110();
	virtual void V111();
	virtual void V112();
	virtual void V113();
	virtual void V114();
	virtual void V115();
	virtual void V116();
	virtual void V117();
	virtual void V118();
	virtual void V119();
	virtual void V120();
	virtual void V121();
	virtual void V122();
	virtual void V123();
	virtual void V124();
	virtual void V125();
	virtual void V126();
	virtual void V127();
	virtual void V128();
	virtual void V129();
	virtual void V130();
	virtual void V131();
	virtual void V132();
	virtual void V133();
	virtual void V134();
	virtual void V135();
	virtual void V136();
	virtual void V137();
	virtual void V138();
	virtual void V139();
	virtual void V140();
	virtual void V141();
	virtual void V142();
	virtual void V143();
	virtual void V144();
	virtual void V145();
	virtual void V146();
	virtual void V147();
	virtual void V148();
	virtual void V149();
	virtual void V150();
	virtual void V151();
	virtual void V152();
	virtual void V153();
	virtual void V154();
	virtual void V155();
	virtual void V156();
	virtual void V157();
	virtual void V158();
	virtual void V159();
	virtual void V160();
	virtual void V161();
	virtual unsigned __int64 V162(Arg1*, unsigned __int64, unsigned int);
};

void Actor_AdjustArrowsInQuiver(Type5_10*, unsigned __int64, unsigned int, unsigned int);

unsigned int Actor_lambda_765c7404_operator_call(Object* apThis, Arg1* apArg1)
{
	Type2_20* p202 = apArg1->p20;
	unsigned __int64 v1 = apThis->p0->u0;
	if (p202->u10 == v1)
	{
	unsigned int v2 = p202->u18 < apThis->p8->u0 ? p202->u18 : apThis->p8->u0;
	p202->u18 = v2;
	apThis->p8->u0 = apThis->p8->u0 - v2;
	unsigned int u182 = apArg1->u18;
	unsigned __int64 r0 = apThis->p10->V162(apArg1, v1, v2);
	Actor_AdjustArrowsInQuiver(apThis->p10, r0, u182, 0);
	}
	return 1;
}
}   // namespace ns_Actor_lambda_765c7404_operator_call

// @f4 0x140dc7830
extern "C" {
    void EquippedWeaponData_ReleaseSounds(void* param_rcx, uint32_t param_edx);
}

int32_t Actor_lambda_74ec4ce6_operator_call(void* self, void* arEquippedWeapon)
{
    void* param_rcx_ptr = *(void**)((uint8_t*)arEquippedWeapon + 0x20);
    EquippedWeaponData_ReleaseSounds(param_rcx_ptr, 0);
    return 1;
}

// @f4 0x140dc7850
namespace ns_Actor_lambda_74ec4ce6_helper_func_cdecl {
void EquippedWeaponData_ReleaseSounds(char*, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t Actor_lambda_74ec4ce6_helper_func_cdecl(char* arEquippedWeapon)
{
    char* value1 = *reinterpret_cast<char**>((arEquippedWeapon + 0x20));
    EquippedWeaponData_ReleaseSounds(value1, 0);
    return 1;
}
}   // namespace ns_Actor_lambda_74ec4ce6_helper_func_cdecl

// @f4 0x140dc7890
namespace ns_Actor_lambda_c1df2447_operator_call {

struct ReferencedActor
{
    unsigned char formState[0x28];
    uint32_t handleAndReferenceCount;
};

struct ActorReference
{
    ReferencedActor* actor;
};

struct ActorTracker;

struct TrackedActor
{
    unsigned char actorState[0x300];
    ActorTracker* tracker;
};

extern TrackedActor* TESObjectREFR_pPlayerRefr;
extern ActorHandle BSUntypedPointerHandle_21_5_hNull;

ActorHandle* BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(ActorHandle* destination, ReferencedActor* actor);
void AIProcess_AddActorToDeadBodyArray(ActorTracker* tracker, const ActorHandle* actor);

uint32_t Actor_lambda_c1df2447_operator_call(const ActorReference* reference, TrackedActor* target)
{
    if (target != TESObjectREFR_pPlayerRefr && target->tracker)
    {
        ReferencedActor* actor = reference->actor;
        ActorHandle handle;
        if (actor && !(actor->handleAndReferenceCount & 0x3ff))
            handle = BSUntypedPointerHandle_21_5_hNull;
        else
            BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(&handle, actor);

        AIProcess_AddActorToDeadBodyArray(target->tracker, &handle);
    }
    return 1;
}
}   // namespace ns_Actor_lambda_c1df2447_operator_call

// @f4 0x140dc7900
namespace ns_Actor_lambda_4e2f16ef_operator_call {
// The object the first lookup resolves.  src: reasoned name
struct LookupSource;

// The node the second lookup resolves; the kind byte is at +0x44.
// src: reasoned name
struct LookupNode {
    char pad00[0x44];
    uint8_t m_ucType;   // +0x44
};

// The object whose position is looked up: the float pair at +0xd0.
// src: reasoned name
struct PositionOwner {
    char pad00[0xd0];
    float m_fX;   // +0xd0
    float m_fY;   // +0xd4
};

// Resolves the lookup source for the object.  src: reasoned name
extern "C" LookupSource* TESObjectREFR_GetWorldSpace(void* pObject);

// Looks the position up in the source's grid.  src: reasoned name
extern "C" LookupNode* TESWorldSpace_GetCellFromWorldCoord(LookupSource* pSource, float* pPosition);

// Reports whether the object's grid node is of kind 8.  src: reasoned name
bool Actor_lambda_4e2f16ef_operator_call(void* unused, PositionOwner* pObject)
{
    if (pObject == NULL)
        goto fail;

    LookupSource* pSource = TESObjectREFR_GetWorldSpace(pObject);
    if (pSource == NULL)
        goto fail;

    LookupNode* pNode = TESWorldSpace_GetCellFromWorldCoord(pSource, &pObject->m_fX);
    if (pNode == NULL)
        goto fail;

    if (pNode->m_ucType != 8)
        goto fail;
    return true;
fail:
    return false;
}
}   // namespace ns_Actor_lambda_4e2f16ef_operator_call

// @f4 0x140dc7950
namespace ns_Actor_lambda_4e2f16ef_helper_func_cdecl {
// Record returned by the spatial lookup; only the byte at +0x44 is inspected.
// src: reasoned (staging file, no RTTI available)
struct GridRecord {
    uint8_t unknown_00[0x44];
    uint8_t kind;      // +0x44, compared against 8
};

// Lookup source returned by TESObjectREFR_GetWorldSpace.
struct LookupSource;

// Owner of the position tested by the lookup; the position sits at +0xD0.
// src: reasoned (staging file, no RTTI available)
struct Actor {
    uint8_t unknown_00[0xD0];
    float   data_Location_x;   // +0xD0
    float   data_Location_y;   // +0xD4
};

LookupSource* TESObjectREFR_GetWorldSpace(Actor* owner);
GridRecord* TESWorldSpace_GetCellFromWorldCoord(LookupSource* source, float* position);

bool Actor_lambda_4e2f16ef_helper_func_cdecl(Actor* self)
{
    if (self != 0) {
        LookupSource* source = TESObjectREFR_GetWorldSpace(self);
        if (source != 0) {
            GridRecord* record = TESWorldSpace_GetCellFromWorldCoord(source, &self->data_Location_x);
            if (record != 0 && record->kind == 8)
                return true;
        }
    }
    return false;
}
}   // namespace ns_Actor_lambda_4e2f16ef_helper_func_cdecl

// @f4 0x140dc79c0
namespace ns_Actor_lambda_0b4ea719_operator_call {
// Reference-counted base: deleted through the virtual destructor when the count drops to zero.
class NiRefObject {
public:
    virtual ~NiRefObject() throw();
    virtual void DeleteThis() throw();
    long refCount;
};

// Reference-counted base whose low 10 count bits are the reference count, the rest handle bits.
class BSHandleRefObject : public NiRefObject {
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

// Owning pointer to a reference.
class ObjectRefPtr {
public:
    ObjectRefPtr() : ref(0) {}
    ObjectRefPtr(const ObjectRefPtr& other) : ref(other.ref) { Acquire(other.ref); }
    ~ObjectRefPtr()
    {
        if (ref) {
            BSHandleRefObject* handle = ref;
            if ((_InterlockedDecrement(&handle->refCount) & 0x3ff) == 0) {
                handle->DeleteThis();
            }
        }
    }

    void Acquire(TESObjectREFR* acquired)
    {
        if (acquired) {
            _InterlockedIncrement(&acquired->refCount);
        }
        ref = acquired;
    }

    TESObjectREFR* ref;
};

// Owning pointer to a reference-counted object.
class NiRefObjectPtr {
public:
    NiRefObjectPtr(const NiRefObjectPtr& other);
    ~NiRefObjectPtr()
    {
        NiRefObject* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            delete released;
        }
    }

    NiRefObject* object;
};

// Owner of the slot the looked-up reference is stored into.
struct RefSlotOwner {
    void* source;
};

bool RefrInteraction_GetActor(NiRefObject* object, ObjectRefPtr* ref) throw();
void* BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_32_Reserve(void* source) throw();

// src: reasoned name; looks up the reference for the object and stores it into the owner's slot.
int RefSlotOwner_StoreReference(RefSlotOwner* owner, NiRefObjectPtr object) throw()
{
    ObjectRefPtr ref;
    if (object.object) {
        if (RefrInteraction_GetActor(object.object, &ref)) {
            new (BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_32_Reserve(owner->source)) ObjectRefPtr(ref);
        }
    }
    return 1;
}
}   // namespace ns_Actor_lambda_0b4ea719_operator_call

// @f4 0x140dc7a90
namespace ns_Actor_lambda_32101041_operator_call {
struct ActorProcess;
struct LookupSource;
struct LocationData;

// Result of the lookup; its kind byte selects the follow-up.
struct LookupResult
{
    uint8_t headerData[0x44];
    uint8_t kind;  // 0x44
};

// Actor fields used here.
struct Actor
{
    uint8_t headerData[0xd0];
    LocationData* location;  // 0xd0
    uint8_t actorData[0x228];
    ActorProcess* pCurrentProcess;  // 0x300
};

LookupSource* TESObjectREFR_GetWorldSpace(Actor* actor);
LookupResult* TESWorldSpace_GetCellFromWorldCoord(LookupSource* source, LocationData** location);
void AIProcess_KnockExplosion(ActorProcess* process, Actor* actor, LocationData** location, float delay);
void Actor_StopInteractingQuick(Actor* actor, bool first, bool second, bool third);
void Actor_Kill(Actor* actor, bool first, float delay, bool second, bool third);

// Moves the actor on when its lookup yields a kind-8 result, otherwise resets it; always reports handled.
int Actor_lambda_32101041_operator_call(void* context, Actor** actorRef)
{
    if (!(*actorRef)->pCurrentProcess)
        return 1;

    Actor* actor = *actorRef;
    if (actor)
    {
        LookupSource* source = TESObjectREFR_GetWorldSpace(actor);
        if (source)
        {
            LookupResult* result = TESWorldSpace_GetCellFromWorldCoord(source, &actor->location);
            if (result && result->kind == 8)
            {
                Actor* current = *actorRef;
                AIProcess_KnockExplosion(current->pCurrentProcess, current, &current->location, 0.0f);
                return 1;
            }
        }
    }

    Actor_StopInteractingQuick(*actorRef, true, true, true);
    Actor_Kill(*actorRef, false, 0.0f, true, false);
    return 1;
}
}   // namespace ns_Actor_lambda_32101041_operator_call

// @f4 0x140dc7b50
namespace ns_Actor_lambda_71c87d0d_operator_call {
extern unsigned char g_vectorfConstants_2_m128_f32_0[];

void bhkNPCollisionObject_SetVelocity(void*, void*, void*);

int Actor_lambda_71c87d0d_operator_call(void*, void* object)
{
    bhkNPCollisionObject_SetVelocity(object, g_vectorfConstants_2_m128_f32_0, g_vectorfConstants_2_m128_f32_0);
    return 0;
}
}   // namespace ns_Actor_lambda_71c87d0d_operator_call

// @f4 0x140dc7b80
namespace ns_Actor_lambda_71c87d0d_helper_func_cdecl {
extern unsigned char g_vectorfConstants_2_m128_f32_0[];
void bhkNPCollisionObject_SetVelocity(void*, void*, void*);

int Actor_lambda_71c87d0d_helper_func_cdecl(void* apArg1)
{
    bhkNPCollisionObject_SetVelocity(apArg1, g_vectorfConstants_2_m128_f32_0, g_vectorfConstants_2_m128_f32_0);
    return 0;
}
}   // namespace ns_Actor_lambda_71c87d0d_helper_func_cdecl

// @f4 0x140dc7bd0
namespace ns_Actor_lambda_af75cfe1_operator_call {
void BGSBodyPart_RemoveOnCrippleArtObject(void* target, void* value);

bool Actor_lambda_af75cfe1_operator_call(void** source, void* target)
{
    BGSBodyPart_RemoveOnCrippleArtObject(target, *source);
    return true;
}
}   // namespace ns_Actor_lambda_af75cfe1_operator_call

// @f4 0x140dc7e70
namespace ns_Actor_lambda_419dc0a2_operator_call {
class Actor;
class BipedAnim;
class TESObjectCELL;
struct ActorVTable;

class BipedAnim
{
public:
    ~BipedAnim() throw();
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    long refCount;   // 0x0
};

struct BipedAnimSmartPtr
{
    BipedAnim* pPtr;
};


struct NiTransform
{
    NiMatrix3 rotation;
    NiPoint3 translation;
    float translationPad;
    float scale;
    char alignmentEnd[12];
};

class NiAVObject : public NiRefObject
{
public:
    virtual void* GetRTTI() const;
    virtual void* AsNiNode();
    virtual void* AsSwitchNode();
    virtual void* AsGeometry();
    virtual void* AsBSFadeNode();

    char sceneData[0x60];
    NiTransform world;
    char boundsData[0x48];
    uint64_t flags;
};

template <class T>
struct NiPointer
{
    T* object;
};

class NiNode : public NiAVObject
{
public:
    char nodeData[0x18];
    struct
    {
        NiPointer<NiAVObject>* data;
        unsigned short growBy;
        unsigned short size;
    } children;
};

class IntrusiveSharedObject
{
};

class IntrusiveObjectPtr
{
public:
    IntrusiveObjectPtr& operator=(IntrusiveSharedObject* object) throw();

    IntrusiveSharedObject* pObject;
};


class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();
    unsigned int refCount;
    unsigned int pad;
    char instanceData[0x100];
    unsigned int uiFlags;   // 0x110
};

struct InstanceDataPtr
{
    TBO_InstanceData* object;
};

class BGSObjectInstance
{
public:
    TESForm* object;
    InstanceDataPtr instanceData;
};

struct EquippedItem
{
    BGSObjectInstance item;
    const BGSEquipSlot* equipSlot;
    unsigned int equipIndex;
    char pad[0xC];
};

struct EquippedWeapon : EquippedItem
{
};

class TESObjectWEAP
{
public:
    char weaponBase[0x2A8];
    unsigned int uiFlags;
    char weaponData[0x23];
    unsigned char weaponType;   // 0x2cf
};

struct BSPointerHandle
{
    unsigned int index;
};

class TESObjectREFR
{
public:
    ActorVTable* vtable;
    char formData[0x18];
    BSHandleRefObject handleRefObject;
    char referenceData[0x90];
    NiPoint3 angle;
    float anglePad;
    NiPoint3 location;
    float locationPad;
    TESForm* baseObject;
};

struct ActorVTable
{
    char formVirtuals[0x460];
    NiAVObject* (*Get3D)(Actor*);
    char referenceVirtuals[0xA0];
    BipedAnimSmartPtr* (*GetBiped)(Actor*, bool);
    char actorVirtuals[0xF0];
    bool (*IsDead)(Actor*, bool);
    char inventoryVirtuals[0x150];
    const BSPointerHandle* (*DropObject)(Actor*, BSPointerHandle*, const BGSObjectInstance*,
        TESObjectCELL*, int, const NiPoint3*, const NiPoint3*);
};

class Actor : public TESObjectREFR
{
public:
    char stateBase[0x48];
    unsigned moveMode : 14;
    unsigned flyState : 3;
    unsigned lifeState : 4;
    unsigned stateFlags : 11;
    unsigned reanimating : 1;
    unsigned weaponState : 3;
    unsigned restState : 28;
    char actorData[0x1C8];
    AIProcess* currentProcess;
    char processData[0x20];
    CombatController* combatController;
};

struct lambda_419dc0a2f9a4f59d321a950f7c517a09
{
    Actor* actor;
    IntrusiveObjectPtr* model;
    bool* dying;

    int operator()(const EquippedWeapon& equipped) const;
};

extern "C" {
extern TESObjectREFR* pPlayer_2;

TESObjectWEAP* AIProcess_GetLastBoundWeapon(AIProcess*);
bool TESObjectREFR_CanUnequipObject(Actor*, const BGSObjectInstance*, const BGSEquipSlot*);
bool Actor_IsStartingAttack(Actor*, unsigned int);
NiNode* AIProcess_GetWeaponBone(AIProcess*, Actor*, const BipedAnimSmartPtr&, unsigned int);
void NiMatrix3_ToEulerAnglesXYZ(const NiMatrix3*, float*, float*, float*);
void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const BSPointerHandle*, TESObjectREFR**);
void TESObjectREFR_SetOwner(TESObjectREFR*, TESForm*);
void TESObjectREFR_SetDroppedItemData(Actor*, TESObjectREFR*);
void TESObjectREFR_DropAddOn3DReplacement(TESObjectREFR*, NiAVObject*);
void AIProcess_ClearEquippedItem(AIProcess*, Actor*, TESForm*, const BGSEquipSlot*);
void CombatController_Disarmed(CombatController*, Actor*);
}

// src: PC_PDB_2019 0x140dc7e70
int lambda_419dc0a2f9a4f59d321a950f7c517a09::operator()(const EquippedWeapon& equipped) const
{
    const lambda_419dc0a2f9a4f59d321a950f7c517a09* self = this;
    const EquippedWeapon& equippedWeapon = equipped;

    Actor* owner = self->actor;
    AIProcess* process = owner->currentProcess;
    TESObjectWEAP* lastBoundWeapon = AIProcess_GetLastBoundWeapon(process);
    unsigned char boundFlag;
    if (equippedWeapon.item.instanceData.object)
        boundFlag = (unsigned char)((equippedWeapon.item.instanceData.object->uiFlags >> 17) & 1);
    else
        boundFlag = (unsigned char)((reinterpret_cast<TESObjectWEAP*>(equippedWeapon.item.object)->uiFlags >> 17) & 1);
    if (boundFlag)
        return 1;

    unsigned char weaponFlag = (unsigned char)(reinterpret_cast<TESObjectWEAP*>(equippedWeapon.item.object)->uiFlags >> 19);
    if ((weaponFlag & 1) != 0)
        return 1;

    if ((int)self->actor->weaponState < 3)
        return 1;

    if (!TESObjectREFR_CanUnequipObject(self->actor, &equippedWeapon.item, equippedWeapon.equipSlot))
        return 1;

    if (lastBoundWeapon == reinterpret_cast<TESObjectWEAP*>(equippedWeapon.item.object))
        return 1;

    if ((unsigned char)(reinterpret_cast<TESObjectWEAP*>(equippedWeapon.item.object)->weaponType - 10) <= 1
        && !Actor_IsStartingAttack(self->actor, equippedWeapon.equipIndex))
        return 1;

    {
        BipedAnimSmartPtr spBipedAnim;
        BipedAnimSmartPtr* bipedAnimRef = self->actor->vtable->GetBiped(self->actor, false);
        spBipedAnim.pPtr = bipedAnimRef->pPtr;
        if (bipedAnimRef->pPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&bipedAnimRef->pPtr->refCount));

        struct WeaponBone { NiNode* bone; };
        WeaponBone weaponBone = { AIProcess_GetWeaponBone(self->actor->currentProcess, self->actor, spBipedAnim, equippedWeapon.equipIndex) };
        if (weaponBone.bone)
        {
            NiPoint3 point;
            point.x = weaponBone.bone->world.translation.x;
            point.y = weaponBone.bone->world.translation.y;
            point.z = weaponBone.bone->world.translation.z;

            NiAVObject* weaponChild = weaponBone.bone->children.size <= 0 ? nullptr : weaponBone.bone->children.data[0].object;
            *self->model = reinterpret_cast<IntrusiveSharedObject*>(weaponChild);

            NiPoint3 rotate;
            NiMatrix3_ToEulerAnglesXYZ(&weaponBone.bone->world.rotation, &rotate.x, &rotate.y, &rotate.z);

            BSPointerHandle droppedHandle;
            const BSPointerHandle* handle = self->actor->vtable->DropObject(
                self->actor, &droppedHandle, &equippedWeapon.item, nullptr, 1, &point, &rotate);

            TESObjectREFR* droppedRef = nullptr;
            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(handle, &droppedRef);
            TESObjectREFR* droppedObject = droppedRef;
            if (droppedObject)
            {
                if (*self->dying)
                    TESObjectREFR_SetOwner(droppedObject, pPlayer_2->baseObject);

                TESObjectREFR_SetDroppedItemData(self->actor, droppedObject);
                TESObjectREFR_DropAddOn3DReplacement(droppedObject, reinterpret_cast<NiAVObject*>(self->model->pObject));
                AIProcess_ClearEquippedItem(self->actor->currentProcess, self->actor, equippedWeapon.item.object, equippedWeapon.equipSlot);
                droppedObject->handleRefObject.DecRefCount();
            }
        }

        if (self->actor->combatController)
            CombatController_Disarmed(self->actor->combatController, nullptr);

        BipedAnim* bipedAnim = spBipedAnim.pPtr;
        if (bipedAnim && _InterlockedDecrement(reinterpret_cast<long*>(&bipedAnim->refCount)) == 0)
            delete bipedAnim;
    }

    return 1;
}
}   // namespace ns_Actor_lambda_419dc0a2_operator_call

// @f4 0x140dc81e0
namespace ns_Actor_lambda_f5c7c855_operator_call {
struct BSHandleRefObject {
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    volatile long uiRefCount;
    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    void DecRef() {
        if (((_InterlockedExchangeAdd(&uiRefCount, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};
struct TESForm {
    void* vtable;
    uint64_t formData;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t changeFlags;
    uint8_t formType;
    uint8_t loadOrder;
    uint32_t formState;
};
class TESObjectREFR : public TESForm {
public:
    BSHandleRefObject handleRef;
};
template<class T> struct NiPointer {
    T* object;
    NiPointer() : object(0) {}
};
struct Actor : TESObjectREFR {
    bool CanHeadTrack(const TESObjectREFR&, bool);
    float ComputeTargetDesirability(TESObjectREFR*);
};
struct TargetSelection {
    Actor* actor;
    float* bestDesirability;
    NiPointer<TESObjectREFR>* bestTarget;
};
extern float real_40000000;
extern "C" bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void*, NiPointer<TESObjectREFR>&);

// src: PC_PDB_2019 0x140dc81e0
uint32_t Actor_lambda_f5c7c855_operator_call(TargetSelection* selection, void*, void* handle) {
    NiPointer<TESObjectREFR> reference;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(handle, reference);
    TESObjectREFR* target = reference.object;
    if (target) {
        if (selection->actor->CanHeadTrack(*target, false)) {
            float desirability = selection->actor->ComputeTargetDesirability(target);
            Actor* targetActor = target->formType == 0x41 ? static_cast<Actor*>(target) : 0;
            if (!targetActor) desirability *= real_40000000;
            if (desirability > *selection->bestDesirability) {
                *selection->bestDesirability = desirability;
                NiPointer<TESObjectREFR>* destination = selection->bestTarget;
                TESObjectREFR* previous = destination->object;
                if (previous != target) {
                    target->handleRef.IncRef();
                    target = reference.object;
                    destination->object = target;
                    if (previous) {
                        previous->handleRef.DecRef();
                        target = reference.object;
                    }
                }
            }
        }
        target->handleRef.DecRef();
    }
    return 1;
}
}   // namespace ns_Actor_lambda_f5c7c855_operator_call

// @f4 0x140dc8410
namespace ns_SubscribeControllerToWorld {
typedef unsigned char (*Callback)(void);
typedef void (*Callback2)(__int64);
extern unsigned char g_vectorfConstants_2_m128_f32_0[];
extern __declspec(thread) unsigned char bhkAutoWorldMark_UseEmptyMarks;
void hknpBSWorld_markForWrite(__int64);
void hknpBSWorld_unmarkForWrite(__int64);
void hknpBSWorld_unmarkForRead(__int64);
__int64 bhkNPCollisionObject_GetWorld(__int64);
void bhkNPCollisionObject_SetLinearVelocity(__int64, __int64);
void bhkNPCollisionObject_SetAngularVelocity(__int64, __int64);
unsigned char bhkCharacterController_IsRBController(__int64);

void SubscribeControllerToWorld(__int64 obj)
{
    __int64 value;
    unsigned int value2;
    __int64 value3;
    if (((Callback)*(__int64*)((char*)*(__int64*)obj + 0x230))() == 0) {
        value = bhkNPCollisionObject_GetWorld(obj);
        value2 = 1;
        if (bhkAutoWorldMark_UseEmptyMarks == 0) {
            if (value == 0) goto done;
            hknpBSWorld_markForWrite(value);
            goto done;
        }
        value = 0;
        value2 = (unsigned int)value + 2;
        done:
        ((Callback2)*(__int64*)((char*)*(__int64*)obj + 0x238))(obj);
        if (bhkCharacterController_IsRBController(obj) != 0) {
            bhkNPCollisionObject_SetLinearVelocity(obj, (__int64)g_vectorfConstants_2_m128_f32_0);
            bhkNPCollisionObject_SetAngularVelocity(obj, (__int64)g_vectorfConstants_2_m128_f32_0);
        }
        if (value != 0) {
            value3 = value;
            if (value2 == 0) {
                hknpBSWorld_unmarkForRead(value3);
                return;
            }
            hknpBSWorld_unmarkForWrite(value3);
        }
    }
}
}   // namespace ns_SubscribeControllerToWorld

// @f4 0x140dc84f0
namespace ns_UnsubscribeControllerFromWorld {
extern unsigned tls_index;                        // _tls_index
extern "C" __declspec(thread) unsigned char bhkAutoWorldMark_UseEmptyMarks;  // per-thread physics lock state

extern "C" void* bhkNPCollisionObject_GetWorld(void* apController);    // bhkNPCollisionObject::GetWorld
extern "C" void hknpBSWorld_markForWrite(void* apWorld);          // hknpBSWorld::markForWrite
extern "C" void hknpBSWorld_unmarkForWrite(void* apWorld);          // hknpBSWorld::unmarkForWrite
extern "C" void hknpBSWorld_unmarkForRead(void* apWorld);          // hknpBSWorld::unmarkForRead

// The character-controller vtable up to the physics-step subscription hooks.  // src: PDB 1.10.155
struct bhkCharacterController
{
    virtual void dtrNiRefObject() = 0;                 // 00
    virtual void deleteThis() = 0;                     // 01
    virtual void getRTTI() = 0;                        // 02
    virtual void isNode() = 0;                         // 03
    virtual void isNode2() = 0;                        // 04
    virtual void isSwitchNode() = 0;                   // 05
    virtual void isFadeNode() = 0;                     // 06
    virtual void isMultiBoundNode() = 0;               // 07
    virtual void isGeometry() = 0;                     // 08
    virtual void isTriStrips() = 0;                    // 09
    virtual void isTriShape() = 0;                     // 0a
    virtual void isDynamicTriShape() = 0;              // 0b
    virtual void isSegmentedTriShape() = 0;            // 0c
    virtual void isSubIndexTriShape() = 0;             // 0d
    virtual void isNiGeometry() = 0;                   // 0e
    virtual void isNiTriBasedGeom() = 0;               // 0f
    virtual void isNiTriShape() = 0;                   // 10
    virtual void isParticlesGeom() = 0;                // 11
    virtual void isParticleSystem() = 0;               // 12
    virtual void isLinesGeom() = 0;                    // 13
    virtual void isLight() = 0;                        // 14
    virtual void isBhkNiCollisionObject() = 0;         // 15
    virtual void isBhkBlendCollisionObject() = 0;      // 16
    virtual void isBhkRigidBody() = 0;                 // 17
    virtual void isBhkLimitedHingeConstraint() = 0;    // 18
    virtual void isbhkNPCollisionObject() = 0;         // 19
    virtual void createClone() = 0;                    // 1a
    virtual void loadBinary() = 0;                     // 1b
    virtual void linkObject() = 0;                     // 1c
    virtual void registerStreamables() = 0;            // 1d
    virtual void saveBinary() = 0;                     // 1e
    virtual void isEqual() = 0;                        // 1f
    virtual void processClone() = 0;                   // 20
    virtual void postLinkObject() = 0;                 // 21
    virtual void streamCanSkip() = 0;                  // 22
    virtual void getStreamableRTTI() = 0;              // 23
    virtual void getBlockAllocationSize() = 0;         // 24
    virtual void getGroup() = 0;                       // 25
    virtual void setGroup() = 0;                       // 26
    virtual void isNiControllerManager() = 0;          // 27
    virtual void setSceneGraphObject() = 0;            // 28
    virtual void updateWorldData() = 0;                // 29
    virtual void initialize() = 0;                     // 2a
    virtual void convert() = 0;                        // 2b
    virtual void lockMotionImpl() = 0;                 // 2c
    virtual void createInstance() = 0;                 // 2d
    virtual void addToWorld() = 0;                     // 2e
    virtual void removeFromWorld() = 0;                // 2f
    virtual void setCollisionFilterInfo() = 0;         // 30
    virtual void getKeepDistanceImpl() = 0;            // 31
    virtual void initPhysicsSystemImpl() = 0;          // 32
    virtual void getPositionImpl() = 0;                // 33
    virtual void setPositionImpl() = 0;                // 34
    virtual void getPredictedPositionImpl() = 0;       // 35
    virtual void clearPreviousStepCachedDataImpl() = 0;// 36
    virtual void getTransformImpl() = 0;               // 37
    virtual void setTransformImpl() = 0;               // 38
    virtual void getLinearVelocityImpl() = 0;          // 39
    virtual void setLinearVelocityImpl() = 0;          // 3a
    virtual void checkPenetrationImpl() = 0;           // 3b
    virtual void integrateStepImpl() = 0;              // 3c
    virtual void finishMoveImpl() = 0;                 // 3d
    virtual void checkSupportImpl() = 0;               // 3e
    virtual void setWorldImpl() = 0;                   // 3f
    virtual void getWorldImpl() = 0;                   // 40
    virtual void getBodyIdImpl() = 0;                  // 41
    virtual void getBodyImpl() = 0;                    // 42
    virtual void setShapeImpl() = 0;                   // 43
    virtual void getVDBAlpha() = 0;                    // 44
    virtual void getCurrentCollisionsImpl() = 0;       // 45
    virtual bool hasPhysicsStepSubscriptionsImpl() = 0;// 46 (0x230)
    virtual void addPhysicsStepSubscriptionsImpl() = 0;// 47
    virtual void removePhysicsStepSubscriptionsImpl()= 0;// 48 (0x240)
};

// `anonymous namespace'::UnsubscribeControllerFromWorld: unsubscribes a character controller from the
// physics world's step subscriptions.  // src: PDB 1.10.155
void UnsubscribeControllerFromWorld(bhkCharacterController* apController)
{
    if (!apController->hasPhysicsStepSubscriptionsImpl())
        return;

    void* world = bhkNPCollisionObject_GetWorld(apController);
    int unlockMode = 1;
    if (bhkAutoWorldMark_UseEmptyMarks == 0)
    {
        if (world != nullptr)
            hknpBSWorld_markForWrite(world);
    }
    else
    {
        world = nullptr;
        unlockMode = 2;
    }

    apController->removePhysicsStepSubscriptionsImpl();

    if (world != nullptr)
    {
        if (unlockMode == 0)
        {
            hknpBSWorld_unmarkForRead(world);
            return;
        }
        hknpBSWorld_unmarkForWrite(world);
    }
}
}   // namespace ns_UnsubscribeControllerFromWorld

// @f4 0x140dc8e80
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t Actor_lambda_f6b56162_operator_call(char* self, char* aspGraph)
{
    char* value1 = *reinterpret_cast<char**>(aspGraph);
    char* value2 = *reinterpret_cast<char**>(value1);
    uint8_t result3 = (*reinterpret_cast<uint8_t (***)(char*)>(value1))[19](value1);
    char* value4 = *reinterpret_cast<char**>(self);
    *reinterpret_cast<uint8_t*>(value4) = result3;
    char* value5 = *reinterpret_cast<char**>(self);
    uint8_t value6 = *reinterpret_cast<uint8_t*>(value5);
    bool value7 = value6 == 0;
    return value7;
}

// @f4 0x140dc8fe0
namespace ns_Actor_lambda_f19ded63_operator_call {
class TaskQueueInterface
{
public:
  void QueueReparentWeapon(Actor *,const TESObjectWEAP *,BGSEquipIndex,bool);
};

extern TaskQueueInterface *TaskQueueInterface_pInstance;

uint64_t Actor_lambda_f19ded63_operator_call(uint64_t *self,int64_t *arEquippedWeapon)
{
  if (*arEquippedWeapon != 0) {
    BGSEquipIndex index = { (uint32_t)((int)arEquippedWeapon[3]) };
    TaskQueueInterface_pInstance->QueueReparentWeapon((Actor *)*self,(const TESObjectWEAP *)*arEquippedWeapon,index,*(bool *)self[1]);
  }
  return 1;
}
}   // namespace ns_Actor_lambda_f19ded63_operator_call

// @f4 0x140dc9040
namespace ns_Actor_lambda_8c509d59_operator_call {


class TESObjectWEAP {
public:
    uint8_t pad00[0x1C8];
    BGSSoundDescriptorForm* idleSound;
};

struct InstanceData {
    uint8_t pad00[0x30];
    BGSSoundDescriptorForm* idleSound;
};

template <class T>
class BGSObjectInstanceT {
public:
    T* form;
    InstanceData* instanceData;
};

class EquippedWeaponData {
public:
    void PreloadWeapon(Actor* actor, const BGSObjectInstanceT<TESObjectWEAP>& inst);
    void SetupFireSounds(const Actor& actor, const BGSObjectInstanceT<TESObjectWEAP>& inst);
};

namespace ActorSounds {
void PlayWeaponIdleSound(const Actor& actor, BGSEquipIndex idx, const BGSSoundDescriptorForm& sound);
}

struct EquippedItem {
    BGSObjectInstanceT<TESObjectWEAP> instance;
    uint64_t pad10;
    BGSEquipIndex equipIndex;
    uint32_t pad1C;
    EquippedWeaponData* data;
};

struct Visitor {
    Actor* actor;
    const bool* playIdle;
};

uint32_t Actor_lambda_8c509d59_operator_call(Visitor* self, const EquippedItem* item) {
    BGSEquipIndex idx = item->equipIndex;
    item->data->PreloadWeapon(self->actor, item->instance);
    item->data->SetupFireSounds(*self->actor, item->instance);
    if (*self->playIdle) {
        BGSSoundDescriptorForm* snd = item->instance.instanceData
                                          ? item->instance.instanceData->idleSound
                                          : item->instance.form->idleSound;
        if (snd) {
            ActorSounds::PlayWeaponIdleSound(*self->actor, idx, *snd);
        }
    }
    return 1;
}
}   // namespace ns_Actor_lambda_8c509d59_operator_call

// @f4 0x140dc90e0
namespace ns_Actor_lambda_86b9eb0a_operator_call {

struct Functor {
    Actor* actor;
};

struct Tag4 {
    uint32_t v;
};

extern "C" uint32_t Actor_lambda_86b9eb0a_operator_call(const Functor* self, uint32_t kind, uint32_t unused, Tag4 aEquipIndex) {
    (void)unused;
    if (kind >= 9 && kind <= 11) {
        typedef void* (*Fn510)(Actor*);
        typedef void (*Fn768)(Actor*, void*, Tag4);
        void** vt = *reinterpret_cast<void***>(self->actor);
        void* p = reinterpret_cast<Fn510>(vt[0x510 / 8])(self->actor);
        reinterpret_cast<Fn768>(vt[0x768 / 8])(self->actor, p, aEquipIndex);
    }
    return 1;
}
}   // namespace ns_Actor_lambda_86b9eb0a_operator_call

// @f4 0x140dc9140
// Reasoned: passes the owner's value to the target (virtual at 0x168).
class Actor_lambda_9f4591ff_operator_call_Target
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();    virtual void Receive(void* value); // 0x168
};

struct Actor_lambda_9f4591ff_operator_call_Owner
{
    void* value;
};

int32_t Actor_lambda_9f4591ff_operator_call(Actor_lambda_9f4591ff_operator_call_Owner* owner, Actor_lambda_9f4591ff_operator_call_Target* target)
{
    target->Receive(owner->value);
    return 0;
}

// @f4 0x140dc9170
namespace ns_Actor_lambda_9e0ce77e_operator_call {
struct Object
{
    char pad00[0x18];
    uint16_t low : 3;       // 0x18
    uint16_t busy : 1;
    uint16_t rest : 12;
};

void bhkNPCollisionObject_hktoNiTransform(Object* object);

int Actor_lambda_9e0ce77e_operator_call(void* unused, Object* object)
{
    bool wasBusy = object->busy;
    object->busy = 1;
    bhkNPCollisionObject_hktoNiTransform(object);
    if (wasBusy)
        object->busy = 1;
    else
        object->busy = 0;
    return 0;
}
}   // namespace ns_Actor_lambda_9e0ce77e_operator_call

// @f4 0x140dc91d0
namespace ns_Actor_lambda_9e0ce77e_helper_func_cdecl {
extern "C" void bhkNPCollisionObject_hktoNiTransform();

struct bhkNPCollisionObject
{
    uint8_t unknown000[0x18];
    uint16_t unknown018 : 3;
    uint16_t flag018 : 1;
    uint16_t unknown019 : 12;
};

int Actor_lambda_9e0ce77e_helper_func_cdecl(bhkNPCollisionObject* object)
{
    uint8_t wasSet = object->flag018;
    object->flag018 = 1;
    bhkNPCollisionObject_hktoNiTransform();
    if (wasSet)
    {
        object->flag018 = 1;
        return 0;
    }
    object->flag018 = 0;
    return 0;
}
}   // namespace ns_Actor_lambda_9e0ce77e_helper_func_cdecl
