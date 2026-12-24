// Functions of game/ai/Actor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <string.h>
#include "BSSimpleList.h"
#include "Setting.h"
#include <type_traits>
#include <stddef.h>
#include <stdint.h>
#include "NiRefObject.h"
#include <algorithm>
#include "BSScrapArray.h"
#include <emmintrin.h>
#include <atomic>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "Actor.h"

// @f4 0x140d6d930
namespace ns_lambda_3917b636_operator_call_Actor {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_operator_call_Actor(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_3917b636_operator_call_Actor

// @f4 0x140d6d980
namespace ns_lambda_4b841932_operator_call_Actor {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_Actor(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_Actor

// @f4 0x140d6d9d0
namespace ns_ActorItemEquipped_RegisterSink {
struct ReferenceCollection;
struct ObjectReference;

ReferenceCollection* ActorItemEquipped_QEventSource();
void BSTEventSource_ActorItemEquipped_Event_RegisterSink(ReferenceCollection* collection, ObjectReference* reference);

void ActorItemEquipped_RegisterSink(ObjectReference* reference)
{
    BSTEventSource_ActorItemEquipped_Event_RegisterSink(ActorItemEquipped_QEventSource(), reference);
}
}   // namespace ns_ActorItemEquipped_RegisterSink

// @f4 0x140d6da00
namespace ns_ActorItemEquipped_UnregisterSink {
struct Object;
struct Owner;
Owner* ActorItemEquipped_QEventSource(Object* object);
void BSTEventSource_ActorItemEquipped_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void ActorItemEquipped_UnregisterSink(Object* object)
{
    BSTEventSource_ActorItemEquipped_Event_UnregisterSink(ActorItemEquipped_QEventSource(object), object);
}
}   // namespace ns_ActorItemEquipped_UnregisterSink

// @f4 0x140d6da30
namespace ns_ActorKill_RegisterSink {
struct Object;
struct Owner;
Owner* ActorKill_QEventSource(Object* object);
void BSTEventSource_ActorKill_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void ActorKill_RegisterSink(Object* object)
{
    BSTEventSource_ActorKill_Event_RegisterSink(ActorKill_QEventSource(object), object);
}
}   // namespace ns_ActorKill_RegisterSink

// @f4 0x140d6da60
namespace ns_ActorKill_UnregisterSink {
struct Object;
struct Owner;
Owner* ActorKill_QEventSource(Object* object);
void BSTEventSource_ActorKill_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void ActorKill_UnregisterSink(Object* object)
{
    BSTEventSource_ActorKill_Event_UnregisterSink(ActorKill_QEventSource(object), object);
}
}   // namespace ns_ActorKill_UnregisterSink

// @f4 0x140d6da90
namespace ns_AssaultCrime_RegisterSink {
struct Object;
struct Owner;
Owner* AssaultCrime_QEventSource(Object* object);
void BSTEventSource_AssaultCrime_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void AssaultCrime_RegisterSink(Object* object)
{
    BSTEventSource_AssaultCrime_Event_RegisterSink(AssaultCrime_QEventSource(object), object);
}
}   // namespace ns_AssaultCrime_RegisterSink

// @f4 0x140d6dac0
namespace ns_AssaultCrime_UnregisterSink {
struct Object;
struct Owner;
Owner* AssaultCrime_QEventSource(Object* object);
void BSTEventSource_AssaultCrime_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void AssaultCrime_UnregisterSink(Object* object)
{
    BSTEventSource_AssaultCrime_Event_UnregisterSink(AssaultCrime_QEventSource(object), object);
}
}   // namespace ns_AssaultCrime_UnregisterSink

// @f4 0x140d6daf0
namespace ns_MurderCrime_RegisterSink {
struct Object;
struct Owner;
Owner* MurderCrime_QEventSource(Object* object);
void BSTEventSource_MurderCrime_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void MurderCrime_RegisterSink(Object* object)
{
    BSTEventSource_MurderCrime_Event_RegisterSink(MurderCrime_QEventSource(object), object);
}
}   // namespace ns_MurderCrime_RegisterSink

// @f4 0x140d6db20
namespace ns_MurderCrime_UnregisterSink {
struct Object;
struct Owner;
Owner* MurderCrime_QEventSource(Object* object);
void BSTEventSource_MurderCrime_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void MurderCrime_UnregisterSink(Object* object)
{
    BSTEventSource_MurderCrime_Event_UnregisterSink(MurderCrime_QEventSource(object), object);
}
}   // namespace ns_MurderCrime_UnregisterSink

// @f4 0x140d6db50
namespace ns_GrandTheftHorse_RegisterSink {
struct Object;
struct Owner;
Owner* GrandTheftHorse_QEventSource(Object* object);
void BSTEventSource_GrandTheftHorse_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void GrandTheftHorse_RegisterSink(Object* object)
{
    BSTEventSource_GrandTheftHorse_Event_RegisterSink(GrandTheftHorse_QEventSource(object), object);
}
}   // namespace ns_GrandTheftHorse_RegisterSink

// @f4 0x140d6db80
namespace ns_GrandTheftHorse_UnregisterSink {
struct Object;
struct Owner;
Owner* GrandTheftHorse_QEventSource(Object* object);
void BSTEventSource_GrandTheftHorse_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void GrandTheftHorse_UnregisterSink(Object* object)
{
    BSTEventSource_GrandTheftHorse_Event_UnregisterSink(GrandTheftHorse_QEventSource(object), object);
}
}   // namespace ns_GrandTheftHorse_UnregisterSink

// @f4 0x140d6dbb0
namespace ns_DisarmedEvent_RegisterSink {
struct Object;
struct Owner;
Owner* DisarmedEvent_QEventSource(Object* object);
void BSTEventSource_DisarmedEvent_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void DisarmedEvent_RegisterSink(Object* object)
{
    BSTEventSource_DisarmedEvent_Event_RegisterSink(DisarmedEvent_QEventSource(object), object);
}
}   // namespace ns_DisarmedEvent_RegisterSink

// @f4 0x140d6dbe0
namespace ns_DisarmedEvent_UnregisterSink {
struct Object;
struct Owner;
Owner* DisarmedEvent_QEventSource(Object* object);
void BSTEventSource_DisarmedEvent_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void DisarmedEvent_UnregisterSink(Object* object)
{
    BSTEventSource_DisarmedEvent_Event_UnregisterSink(DisarmedEvent_QEventSource(object), object);
}
}   // namespace ns_DisarmedEvent_UnregisterSink

// @f4 0x140d6dc10
namespace ns_FactionRankChange_RegisterSink {
struct Object;
struct Owner;
Owner* FactionRankChange_QEventSource(Object* object);
void BSTEventSource_FactionRankChange_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FactionRankChange_RegisterSink(Object* object)
{
    BSTEventSource_FactionRankChange_Event_RegisterSink(FactionRankChange_QEventSource(object), object);
}
}   // namespace ns_FactionRankChange_RegisterSink

// @f4 0x140d6dc40
namespace ns_FactionRankChange_UnregisterSink {
struct Object;
struct Owner;
Owner* FactionRankChange_QEventSource(Object* object);
void BSTEventSource_FactionRankChange_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FactionRankChange_UnregisterSink(Object* object)
{
    BSTEventSource_FactionRankChange_Event_UnregisterSink(FactionRankChange_QEventSource(object), object);
}
}   // namespace ns_FactionRankChange_UnregisterSink

// @f4 0x140d6dc70
namespace ns_WeaponHandlerHelper_WeaponDrawHandler {
class Actor;
class AIProcess;

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iBits(arOther.iBits) {}
    bool operator==(const BSUntypedPointerHandle& arOther) const { return iBits == arOther.iBits; }

    unsigned int iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
};

class MagicTarget
{
public:
    virtual ~MagicTarget();
    char pad08[0x18 - 0x08];
};

enum WEAPON_STATE
{
    WEAPON_STATE_SHEATHED,
    WEAPON_STATE_WANT_TO_DRAW,
    WEAPON_STATE_DRAWING,
    WEAPON_STATE_DRAWN,
};

class ActorState
{
public:
    virtual ~ActorState();
    virtual void Unk01(); virtual void Unk02(); virtual void Unk03(); virtual void Unk04(); virtual void Unk05();
    virtual void Unk06(); virtual void Unk07(); virtual void Unk08(); virtual void Unk09(); virtual void Unk10();
    virtual void Unk11(); virtual void Unk12(); virtual void Unk13(); virtual void Unk14(); virtual void Unk15();
    virtual void Unk16(); virtual void Unk17(); virtual void Unk18(); virtual void Unk19(); virtual void Unk20();
    virtual void Unk21(); virtual void Unk22(); virtual void Unk23(); virtual void Unk24(); virtual void Unk25();
    virtual void Unk26(); virtual void Unk27(); virtual void Unk28(); virtual void Unk29(); virtual void Unk30();
    virtual void Unk31(); virtual void Unk32();
    virtual void SetWeaponDrawn(bool abDrawn);   // slot 33, name is a guess

    WEAPON_STATE GetWeaponState() const { return static_cast<WEAPON_STATE>(uiWeaponState); }

    unsigned int uiFlags01;                  // +08
    unsigned int uiFlags02Low : 1;           // +0C
    unsigned int uiWeaponState : 3;
};

enum WEAPON_CULL_TYPE { WEAPON_CULL_DRAWN = 1, WEAPON_CULL_SHEATHED = 2 };

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    bool IsOnMount() const;

    char pad138[0x300 - 0x138];
    AIProcess* pCurrentProcess;              // +300
};

typedef BSPointerHandle<Actor> ActorHandle;
extern "C" const ActorHandle BSUntypedPointerHandle_21_5_hNull;   // the null actor handle

class AIProcess
{
public:
    bool SetWeaponBonesCulled(const Actor& arActor, bool abCulled, WEAPON_CULL_TYPE aeType);
    void SetProcessingForceEquip(bool abForce);
};

extern bool HasOptionalByteAt10Offset599(const unsigned char* const* apProcess);   // AIProcess::IsDoingCommand

struct WeaponDrawEquippedFunctor
{
    Actor* pActor;
    AIProcess** ppProcess;
};
struct WeaponDrawEquippedFunctorRef
{
    WeaponDrawEquippedFunctor* pFunctor;
};
void AIProcess_ForEachEquippedItem_lambda_55818fe8(AIProcess* apProcess, unsigned char aeSlot, const WeaponDrawEquippedFunctorRef& arFunctor);   // AIProcess::ForEachEquippedItem<lambda>

class PlayerCharacter
{
public:
    void ShowShield();
    void EnableTorchLight();
};
extern "C" Actor* TESObjectREFR_pPlayerRefr;              // the player as an actor
extern "C" PlayerCharacter* pPlayer_2;    // PlayerCharacter singleton

class PlayerCamera
{
public:
    void ProcessWeaponDrawnChange(bool abDrawn);

    char pad00[0x64];
    ActorHandle hCameraTarget;               // +64
};
extern "C" PlayerCamera* BSTSingletonSDMBase_pinstanceS_6;       // PlayerCamera::pinstanceS

namespace WeaponHandlerHelper
{
    void WeaponDrawHandler(Actor& arActor);
}

// src: PC_PDB_2019 0x140d6dc70
void WeaponHandlerHelper::WeaponDrawHandler(Actor& arActor)
{
    AIProcess* pprocess = arActor.pCurrentProcess;
    if (pprocess)
    {
        pprocess->SetWeaponBonesCulled(arActor, false, WEAPON_CULL_DRAWN);
        const bool bDoingCommand = HasOptionalByteAt10Offset599(reinterpret_cast<const unsigned char* const*>(pprocess));
        if (arActor.GetWeaponState() < WEAPON_STATE_DRAWN || bDoingCommand)
        {
            pprocess->SetWeaponBonesCulled(arActor, false, WEAPON_CULL_SHEATHED);
            if (bDoingCommand)
                pprocess->SetProcessingForceEquip(false);
        }
    }
    arActor.SetWeaponDrawn(true);
    if (pprocess)
    {
        {
            WeaponDrawEquippedFunctor functor = { &arActor, &pprocess };
            WeaponDrawEquippedFunctorRef functorRef = { &functor };
            AIProcess_ForEachEquippedItem_lambda_55818fe8(pprocess, 0x2b, functorRef);
        }
        if (&arActor == TESObjectREFR_pPlayerRefr)
        {
            pPlayer_2->ShowShield();
            pPlayer_2->EnableTorchLight();
        }
        ActorHandle hActor;
        if (!(arActor.m_uiRefCount & 0x3ff))
            hActor = BSUntypedPointerHandle_21_5_hNull;
        else
        {
            const ActorHandle hNew = BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(&arActor);
            hActor = hNew;
        }
        if (hActor == BSTSingletonSDMBase_pinstanceS_6->hCameraTarget || arActor.IsOnMount())
            BSTSingletonSDMBase_pinstanceS_6->ProcessWeaponDrawnChange(true);
    }
}
}   // namespace ns_WeaponHandlerHelper_WeaponDrawHandler

// @f4 0x140d6df10
namespace ns_AttachReference_RegisterSink {
// src: reasoned name

extern unsigned char AttachReference_BGSAttachReferenceEventSource[];
void* BSTEventSource_AttachReference_Event_RegisterSink(void*, void*);

void* AttachReference_RegisterSink(char* rcx)
{
    return BSTEventSource_AttachReference_Event_RegisterSink(AttachReference_BGSAttachReferenceEventSource, rcx);
}
}   // namespace ns_AttachReference_RegisterSink

// @f4 0x140d6df30
namespace ns_AttachReference_UnregisterSink {
extern char AttachReference_BGSAttachReferenceEventSource;
void BSTEventSource_AttachReference_Event_UnregisterSink(void *registry, void *object);

void AttachReference_UnregisterSink(void *object)
{
    BSTEventSource_AttachReference_Event_UnregisterSink(&AttachReference_BGSAttachReferenceEventSource, object);
}
}   // namespace ns_AttachReference_UnregisterSink

// @f4 0x140d6df50
namespace ns_AttachReference_SendEvent {
// src: reasoned name

extern unsigned char AttachReference_BGSAttachReferenceEventSource[];
void* BSTEventSource_AttachReference_Event_Notify(void*, void*);

void* AttachReference_SendEvent(char* rcx)
{
    return BSTEventSource_AttachReference_Event_Notify(AttachReference_BGSAttachReferenceEventSource, rcx);
}
}   // namespace ns_AttachReference_SendEvent

// @f4 0x140d6df70
namespace ns_ActorSounds_PlayWeaponIdleSound {
// src: PC_PDB_2019 0x140d6df70
// ActorSounds::PlayWeaponIdleSound

class NiAVObject
{
public:
    virtual ~NiAVObject();

    uint8_t objectHeader[0x98];
    NiPoint3 worldTranslate;
};

class BGSEquipIndex
{
public:
    unsigned int uiIndex;
};

class BSSoundHandle
{
public:
    BSSoundHandle() : soundID(0xffffffff), assumeSuccess(false), state(0) {}

    bool IsPlaying() const;
    bool Play();
    void SetObjectToFollow(NiAVObject* object);

    unsigned int soundID;
    bool assumeSuccess;
    uint8_t state;
};

bool BSSoundHandle_IsValid(const BSSoundHandle* handle);

class BSISoundDescriptor
{
public:
    struct ExtraResolutionData;

    virtual ~BSISoundDescriptor();
};

class BGSSoundDescriptorForm : public TESForm, public BSISoundDescriptor
{
public:
    void* pImpl;
};

class BSAudioManager
{
public:
    float GetListenerDistance(const NiPoint3& position) const;
    bool GetSoundHandle(BSSoundHandle& handle, const BSISoundDescriptor& descriptor, float distance, unsigned int flags, BSISoundDescriptor::ExtraResolutionData* extraData);
};

BSAudioManager* BSAudioManager_QInstance();

class AIProcess
{
public:
    void GetWeaponIdleSound(BGSEquipIndex equipIndex, BSSoundHandle& handle) const;
    void SetWeaponIdleSound(BGSEquipIndex equipIndex, const BSSoundHandle& handle);
};

class Actor
{
public:
    virtual void vf000(); virtual void vf008(); virtual void vf010(); virtual void vf018();
    virtual void vf020(); virtual void vf028(); virtual void vf030(); virtual void vf038();
    virtual void vf040(); virtual void vf048(); virtual void vf050(); virtual void vf058();
    virtual void vf060(); virtual void vf068(); virtual void vf070(); virtual void vf078();
    virtual void vf080(); virtual void vf088(); virtual void vf090(); virtual void vf098();
    virtual void vf0a0(); virtual void vf0a8(); virtual void vf0b0(); virtual void vf0b8();
    virtual void vf0c0(); virtual void vf0c8(); virtual void vf0d0(); virtual void vf0d8();
    virtual void vf0e0(); virtual void vf0e8(); virtual void vf0f0(); virtual void vf0f8();
    virtual void vf100(); virtual void vf108(); virtual void vf110(); virtual void vf118();
    virtual void vf120(); virtual void vf128(); virtual void vf130(); virtual void vf138();
    virtual void vf140(); virtual void vf148(); virtual void vf150(); virtual void vf158();
    virtual void vf160(); virtual void vf168(); virtual void vf170(); virtual void vf178();
    virtual void vf180(); virtual void vf188(); virtual void vf190(); virtual void vf198();
    virtual void vf1a0(); virtual void vf1a8(); virtual void vf1b0(); virtual void vf1b8();
    virtual void vf1c0(); virtual void vf1c8(); virtual void vf1d0(); virtual void vf1d8();
    virtual void vf1e0(); virtual void vf1e8(); virtual void vf1f0(); virtual void vf1f8();
    virtual void vf200(); virtual void vf208(); virtual void vf210(); virtual void vf218();
    virtual void vf220(); virtual void vf228(); virtual void vf230(); virtual void vf238();
    virtual void vf240(); virtual void vf248(); virtual void vf250(); virtual void vf258();
    virtual void vf260(); virtual void vf268(); virtual void vf270(); virtual void vf278();
    virtual void vf280(); virtual void vf288(); virtual void vf290(); virtual void vf298();
    virtual void vf2a0(); virtual void vf2a8(); virtual void vf2b0(); virtual void vf2b8();
    virtual void vf2c0(); virtual void vf2c8(); virtual void vf2d0(); virtual void vf2d8();
    virtual void vf2e0(); virtual void vf2e8(); virtual void vf2f0(); virtual void vf2f8();
    virtual void vf300(); virtual void vf308(); virtual void vf310(); virtual void vf318();
    virtual void vf320(); virtual void vf328(); virtual void vf330(); virtual void vf338();
    virtual void vf340(); virtual void vf348(); virtual void vf350(); virtual void vf358();
    virtual void vf360(); virtual void vf368(); virtual void vf370(); virtual void vf378();
    virtual void vf380(); virtual void vf388(); virtual void vf390(); virtual void vf398();
    virtual void vf3a0(); virtual void vf3a8(); virtual void vf3b0(); virtual void vf3b8();
    virtual void vf3c0(); virtual void vf3c8(); virtual void vf3d0(); virtual void vf3d8();
    virtual void vf3e0(); virtual void vf3e8(); virtual void vf3f0(); virtual void vf3f8();
    virtual void vf400(); virtual void vf408(); virtual void vf410(); virtual void vf418();
    virtual void vf420(); virtual void vf428(); virtual void vf430(); virtual void vf438();
    virtual void vf440(); virtual void vf448(); virtual void vf450(); virtual void vf458();
    virtual NiAVObject* Get3D() const;

    uint8_t referenceState[0x2f8];
    AIProcess* currentProcess;
};

namespace ActorSounds
{
    void PlayWeaponIdleSound(const Actor& arActor, BGSEquipIndex aEquipIndex, const BGSSoundDescriptorForm& arIdleDesc);
}

class PlayerCamera
{
private:
    bool QCameraEquals(unsigned int cameraState) const;

    friend void ActorSounds::PlayWeaponIdleSound(const Actor& arActor, BGSEquipIndex aEquipIndex, const BGSSoundDescriptorForm& arIdleDesc);
};

extern Actor* TESObjectREFR_pPlayerRefr;
extern Actor* pPlayer_2;
extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_6;

void ActorSounds::PlayWeaponIdleSound(const Actor& arActor, BGSEquipIndex aEquipIndex, const BGSSoundDescriptorForm& arIdleDesc)
{
    BSSoundHandle soundHandle;
    arActor.currentProcess->GetWeaponIdleSound(aEquipIndex, soundHandle);
    if (!BSSoundHandle_IsValid(&soundHandle))
    {
        NiAVObject* root = arActor.Get3D();
        float distance;
        if (root && &arActor != TESObjectREFR_pPlayerRefr)
            distance = BSAudioManager_QInstance()->GetListenerDistance(root->worldTranslate);
        else
            distance = 0.0f;
        const unsigned int flags = (&arActor == pPlayer_2 && BSTSingletonSDMBase_pinstanceS_6->QCameraEquals(0)) ? 0x400 : 0;
        const BSISoundDescriptor* descriptor = &arIdleDesc;
        BSAudioManager_QInstance()->GetSoundHandle(soundHandle, *descriptor, distance, flags, 0);
        soundHandle.assumeSuccess = true;
        soundHandle.SetObjectToFollow(root);
    }
    if (!soundHandle.IsPlaying())
    {
        soundHandle.Play();
        arActor.currentProcess->SetWeaponIdleSound(aEquipIndex, soundHandle);
    }
}
}   // namespace ns_ActorSounds_PlayWeaponIdleSound

// @f4 0x140d6e0c0
namespace ns_ActorSounds_ReleaseWeaponIdleSound {
// addr: 0x140d6e0c0
// src: PC_PDB_2019 0x140d6e0c0
// src: public symbols

class __declspec(novtable) BGSEquipIndex { uint32_t index; };
class __declspec(novtable) BSSoundHandle
{
public:
    uint32_t id;
    uint8_t flag;
    uint8_t flag2;
    bool IsPlaying() const;
    bool FadeOutAndRelease(uint16_t ms);
    bool Release(bool b);
};
class __declspec(novtable) AIProcess
{
public:
    void GetWeaponIdleSound(BGSEquipIndex idx, BSSoundHandle& h) const;
    void SetWeaponIdleSound(BGSEquipIndex idx, const BSSoundHandle& h);
};
extern BSSoundHandle BSSoundHandle_NullHandle;

struct __declspec(novtable) ActorSounds
{
    char pad[0x300];
    AIProcess* process;
};

void ActorSounds_ReleaseWeaponIdleSound(ActorSounds* arActor, BGSEquipIndex aEquipIndex, bool abImmediate)
{
    BSSoundHandle hweapIdle;
    hweapIdle.id = 0xffffffff;
    hweapIdle.flag = 0;
    hweapIdle.flag2 = 0;
    arActor->process->GetWeaponIdleSound(aEquipIndex, hweapIdle);
    if (BSSoundHandle_NullHandle.id != hweapIdle.id) {
        if (hweapIdle.IsPlaying() && !abImmediate) {
            hweapIdle.FadeOutAndRelease(500);
        } else {
            hweapIdle.Release(true);
        }
        arActor->process->SetWeaponIdleSound(aEquipIndex, BSSoundHandle_NullHandle);
    }
}
}   // namespace ns_ActorSounds_ReleaseWeaponIdleSound

// @f4 0x140d6e160
namespace ns_ActorSounds_ReleaseAllWeaponIdleSounds {
struct Object;
struct Local18;
struct Local8;

struct Object
{
	char pad00[0x300];
	unsigned __int64 u300;
};

struct Local18
{
	void* p0;
};

struct Local8
{
	void* p0;
};

void AIProcess_ForEachEquippedItem_lambda_fd48fa0c(unsigned __int64, unsigned char, void*);

void ActorSounds_ReleaseAllWeaponIdleSounds(Object* apThis, unsigned char auiArg1)
{
	Local8 kLocal8;
	Local18 kLocal18;
	unsigned __int64 v0 = apThis->u300;
	if (v0)
	{
	kLocal8.p0 = &auiArg1;
	kLocal18.p0 = &kLocal8;
	AIProcess_ForEachEquippedItem_lambda_fd48fa0c(v0, 0x2b, &kLocal18);
	}
}
}   // namespace ns_ActorSounds_ReleaseAllWeaponIdleSounds

// @f4 0x140d6e1a0
namespace ns_ActorSounds_RefreshWeaponIdleSound {
class BGSSoundDescriptorForm;

class BGSEquipIndex
{
public:
    uint32_t index;
};

class BSSoundHandle
{
public:
    BSSoundHandle() : soundID(0xFFFFFFFF), assumeSuccess(false), state(0) {}

    bool IsPlaying() const;
    bool Release(bool forwardRelease);

    uint32_t soundID;
    bool assumeSuccess;
    uint8_t state;
};

class AIProcess
{
public:
    void GetWeaponIdleSound(BGSEquipIndex equipIndex, BSSoundHandle& handle) const;
    void SetWeaponIdleSound(BGSEquipIndex equipIndex, const BSSoundHandle& handle);
};

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    uint32_t refCount;
};

class TESObjectWEAP
{
public:
    class InstanceData : public TBO_InstanceData
    {
    public:
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        BGSSoundDescriptorForm* idleSound;
    };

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
    uint64_t unk068;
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
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    InstanceData weaponData;
};

template <class T>
class BGSObjectInstanceT
{
public:
    T* object;
    TBO_InstanceData* instanceData;
};

class Actor
{
public:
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
    uint64_t unk068;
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
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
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
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    AIProcess* currentProcess;
};

// Empty sound handle used to clear a stored handle.
extern BSSoundHandle BSSoundHandle_NullHandle;

namespace ActorSounds
{
    void PlayWeaponIdleSound(const Actor& actor, BGSEquipIndex equipIndex, const BGSSoundDescriptorForm& sound);
    void RefreshWeaponIdleSound(const Actor& actor, const BGSObjectInstanceT<TESObjectWEAP>& weapon, BGSEquipIndex equipIndex);
}

// src: PC_PDB_2019 0x140d6e1a0
void ActorSounds::RefreshWeaponIdleSound(const Actor& actor, const BGSObjectInstanceT<TESObjectWEAP>& weapon, BGSEquipIndex equipIndex)
{
    BSSoundHandle handle;
    actor.currentProcess->GetWeaponIdleSound(equipIndex, handle);
    if (BSSoundHandle_NullHandle.soundID != handle.soundID)
    {
        handle.IsPlaying();
        handle.Release(true);
        actor.currentProcess->SetWeaponIdleSound(equipIndex, BSSoundHandle_NullHandle);
    }

    const BGSSoundDescriptorForm* idleSound;
    if (weapon.instanceData)
    {
        idleSound = static_cast<const TESObjectWEAP::InstanceData*>(weapon.instanceData)->idleSound;
    }
    else
    {
        idleSound = weapon.object->weaponData.idleSound;
    }
    if (idleSound)
    {
        PlayWeaponIdleSound(actor, equipIndex, *idleSound);
    }
}
}   // namespace ns_ActorSounds_RefreshWeaponIdleSound

// @f4 0x140d6e250
namespace ns_ActorSounds_StopAllLoopingFireSounds {
// Applies the update to the object.  src: reasoned name
extern "C" void AIProcess_ForEachEquippedItem_lambda_bc7914cb(void* aObject, unsigned char aMode, void** aFlag);

// The object that owns the sub-object.  src: reasoned name
struct Self
{
    char pad000[0x300];
    void* m_p300;  // 0x300
};

// Applies the update to the owned object.
// src: reasoned name
void ActorSounds_StopAllLoopingFireSounds(Self* self)
{
    void* obj = self->m_p300;
    if (obj == NULL)
        return;

    unsigned char flag;
    memset(&flag, 0, sizeof(flag));
    void* p = &flag;
    AIProcess_ForEachEquippedItem_lambda_bc7914cb(obj, 0x2b, &p);
}
}   // namespace ns_ActorSounds_StopAllLoopingFireSounds

// @f4 0x140d6e580
namespace ns_ActorSounds_PauseAwakeSound {
// rewrite: w16 (insights R1880)

// src: PC_PDB_2019 0x140d6e580 (declaration types; members are read and written at byte offsets)

extern float real_3f800000;
bool ExtraDataList_GetCreatureAwakeSound(uint8_t*, uint8_t*);
void ExtraDataList_SetCreatureAwakeSound(uint8_t*, uint8_t*);
void BSSoundHandle_Pause(uint8_t*);

void ActorSounds_PauseAwakeSound(uint8_t* a0)
{
    uint64_t l28[4];
    float t0;
    uint64_t t1;
    bool r2;
    uint64_t t3;
    t0 = real_3f800000;
    t1 = *(uint64_t*)(a0 + 0x100);
    *(uint32_t*)((uint8_t*)l28) = 0xffffffffu;
    *(float*)((uint8_t*)l28 + 0xc) = t0;
    *(uint8_t*)((uint8_t*)l28 + 0x4) = (uint8_t)0x0; *(uint8_t*)(((uint8_t*)l28 + 0x4) + 1) = (uint8_t)0x0;
    *(uint32_t*)((uint8_t*)l28 + 0x8) = 0;
    *(uint32_t*)((uint8_t*)l28 + 0x10) = 0;
    r2 = ExtraDataList_GetCreatureAwakeSound((uint8_t*)t1, ((uint8_t*)l28));
    if (((uint8_t)r2 != (uint8_t)0x0)) {
        if ((*(uint32_t*)((uint8_t*)l28 + 0x10) == 0)) {
            BSSoundHandle_Pause(((uint8_t*)l28));
        }
    }
    t3 = *(uint64_t*)(a0);
    *(uint32_t*)((uint8_t*)l28 + 0x10) = 1;
    ((void (*)(uint8_t*, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)t3 + 0x68))(a0, 0x80000000u);
    ExtraDataList_SetCreatureAwakeSound((uint8_t*)*(uint64_t*)(a0 + 0x100), ((uint8_t*)l28));
}
}   // namespace ns_ActorSounds_PauseAwakeSound

// @f4 0x140d6e610
namespace ns_ActorSounds_StopAwakeSound {
struct SoundHandle {
    uint32_t id;
    bool spatial;
    uint8_t playbackFlags;
    uint32_t routingFlags;
    float volume;
    uint32_t state;

    SoundHandle()
        : id(uint32_t(-1)), spatial(false), playbackFlags(0),
          routingFlags(0), volume(1.0f), state(0) {}
};

struct SoundController;
struct SoundOwner;

struct SoundOwnerDispatch {
    void (*operations[13])();
    void (*SetFlags)(SoundOwner* owner, uint32_t flags);
};

struct SoundOwner {
    const SoundOwnerDispatch* dispatch;
    uint8_t ownerState[0xf8];
    SoundController* controller;

    void ActorSounds_StopAwakeSound();
};

extern bool ExtraDataList_GetCreatureAwakeSound(SoundController* controller, SoundHandle* handle);
extern bool BSSoundHandle_Stop(SoundHandle* handle);
extern void ExtraDataList_SetCreatureAwakeSound(SoundController* controller, SoundHandle* handle);

void SoundOwner::ActorSounds_StopAwakeSound() {
    SoundHandle sound;
    if (ExtraDataList_GetCreatureAwakeSound(controller, &sound) && sound.state == 0)
        BSSoundHandle_Stop(&sound);

    sound.state = 2;
    dispatch->SetFlags(this, 0x80000000u);
    ExtraDataList_SetCreatureAwakeSound(controller, &sound);
}
}   // namespace ns_ActorSounds_StopAwakeSound

// @f4 0x140d6e6a0
namespace ns_ActorSounds_ResumeAwakeSound {
// rewrite: w16 (insights R1880)

// src: PC_PDB_2019 0x140d6e6a0 (declaration types; members are read and written at byte offsets)

extern float real_3f800000;
bool ExtraDataList_GetCreatureAwakeSound(uint8_t*, uint8_t*);
void ExtraDataList_SetCreatureAwakeSound(uint8_t*, uint8_t*);
void ActorSounds_UpdateAwakeSound(uint8_t*);

void ActorSounds_ResumeAwakeSound(uint8_t* a0)
{
    uint64_t l28[4];
    float t0;
    uint64_t t1;
    bool r2;
    uint64_t t3;
    t0 = real_3f800000;
    t1 = *(uint64_t*)(a0 + 0x100);
    *(uint32_t*)((uint8_t*)l28) = 0xffffffffu;
    *(uint8_t*)((uint8_t*)l28 + 0x4) = (uint8_t)0x0; *(uint8_t*)(((uint8_t*)l28 + 0x4) + 1) = (uint8_t)0x0;
    *(float*)((uint8_t*)l28 + 0xc) = t0;
    *(uint32_t*)((uint8_t*)l28 + 0x8) = 0;
    *(uint32_t*)((uint8_t*)l28 + 0x10) = 0;
    r2 = ExtraDataList_GetCreatureAwakeSound((uint8_t*)t1, ((uint8_t*)l28));
    if (((uint8_t)r2 != (uint8_t)0x0)) {
        t3 = *(uint64_t*)(a0 + 0x100);
        *(uint32_t*)((uint8_t*)l28 + 0x10) = 0;
        ExtraDataList_SetCreatureAwakeSound((uint8_t*)t3, ((uint8_t*)l28));
    }
    ActorSounds_UpdateAwakeSound(a0);
}
}   // namespace ns_ActorSounds_ResumeAwakeSound

// @f4 0x140d6e720
namespace ns_ActorSounds_ReleaseLivingSounds {
class ExtraDataList
{
public:
    void EndCreatureAwakeSound();
};

namespace TESObjectACTIDefs {
struct RadioReceiverData
{
    RadioReceiverData() : pFrequency(0), fFrequency(0.0f), fVolume(1.0f), bOn(true), bVisible(false) {}
    void* pFrequency;
    float fFrequency;
    float fVolume;
    bool bOn;
    bool bVisible;
};
}

class TESObjectREFR
{
public:
    bool GetCurrentReceiverData(TESObjectACTIDefs::RadioReceiverData& arData) const;

    char pad0[0x100];
    ExtraDataList* pExtraList;
};

class Actor : public TESObjectREFR
{
};

namespace RadioManager {
void UnregisterRadioReceiver(TESObjectREFR& arRef);
}

namespace ActorSounds {
void ReleaseLivingSounds(Actor& arActor);

// src: PC_PDB_2019 0x140d6e720
void ReleaseLivingSounds(Actor& arActor)
{
    arActor.pExtraList->EndCreatureAwakeSound();
    TESObjectACTIDefs::RadioReceiverData kData;
    if (arActor.GetCurrentReceiverData(kData))
        RadioManager::UnregisterRadioReceiver(arActor);
}
}
}   // namespace ns_ActorSounds_ReleaseLivingSounds

// @f4 0x140d6e790
namespace ns_ActorSounds_ApplyVoiceEffects {
struct PlayerCharacter;
struct SourceB { char unknown[0x20]; char member[1]; };
struct Source { char unknown[0x20]; char member[1]; };

extern PlayerCharacter* pPlayer_2;

bool PowerArmor_QActorInPowerArmor(PlayerCharacter* player);
bool PowerArmor_IsLimbCoveredByPowerArmor(PlayerCharacter* player, uint32_t* mode);
void* BGSAudio_QPlayerVoiceHelmetReverb();
Source* BGSAudio_QPowerArmorHelmetEffectFP();
SourceB* BGSAudio_QPowerArmorHelmetEffect();
void BSSoundHandle_SetReverbIndex(const uint32_t* handle, bool enable);
void BSSoundHandle_SetEffectChain(const uint32_t* handle, void* source);

void ActorSounds_ApplyVoiceEffects(PlayerCharacter* player, const uint32_t* handle, bool firstPerson)
{
    if (!PowerArmor_QActorInPowerArmor(player))
        return;
    uint32_t mode = 1;
    if (!PowerArmor_IsLimbCoveredByPowerArmor(player, &mode))
        return;
    void* source;
    if (player == pPlayer_2 && firstPerson) {
        if (BGSAudio_QPlayerVoiceHelmetReverb())
            BSSoundHandle_SetReverbIndex(handle, true);
        { Source* s = BGSAudio_QPowerArmorHelmetEffectFP(); source = s ? s->member : 0; BSSoundHandle_SetEffectChain(handle, source); }
    } else {
        if (BGSAudio_QPlayerVoiceHelmetReverb())
            BSSoundHandle_SetReverbIndex(handle, false);
        { SourceB* s = BGSAudio_QPowerArmorHelmetEffect(); source = s ? s->member : 0; BSSoundHandle_SetEffectChain(handle, source); }
    }
}
}   // namespace ns_ActorSounds_ApplyVoiceEffects

// @f4 0x140d6e850
namespace ns_Actor_GetPackage {
class Actor;
class BGSListForm;
class CombatController;
class NiAVObject;
class TESPackage;

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class PackageList {
public:
    struct IPackageVisitor {
        struct VTable {
            BSContainer::ForEachResult (*visit)(IPackageVisitor*, TESPackage*);
        };
        const VTable* vtable;
    };

    void VisitPackages(IPackageVisitor& visitor) const;

private:
    BSSimpleList<TESPackage*> listPackages;
};

extern const PackageList::IPackageVisitor::VTable QualifyAsCurrentPackage_vftable; // src: PC_PDB_2019 QualifyAsCurrentPackage vtable

struct QualifyAsCurrentPackage {
    PackageList::IPackageVisitor visitor;
    Actor* actor;
    TESPackage* package;
};

class TESAIForm {
public:
    const PackageList& GetPackageList() const { return packages; }

private:
    unsigned char beforePackages[0x18];
    PackageList packages;
};

class TESActorBaseData {
    unsigned char beforeAIForm[0xf8];
};

class TESActorBase : public TESActorBaseData, public TESAIForm {};

class TESNPC : public TESActorBase {
public:
    BGSListForm* GetDefaultPackList() const;
    TESPackage* ComputePackage(Actor* actor, BGSListForm* packages);
    TESPackage* ComputeEnterCombatOverrideInteruptPackage(Actor* actor);
};

struct PACKAGE_DATA {
    unsigned int flags;
};

class TESPackage {
public:
    bool IgnoresCombat() const { return (PackData.flags >> 20) & 1; }
    void InitializeChosenPackage(Actor* actor);

private:
    unsigned char formData[0x20];
    PACKAGE_DATA PackData;
};

class AIProcess {
public:
    bool IsHighProcess() const { return ucProcessLevel == 0; }

private:
    unsigned char beforeLevel[0xdf];
    unsigned char ucProcessLevel;
};

extern "C" TESPackage* AIProcess_GetPackageThatIsRunning_AIProcess_2(const AIProcess* process); // Effective package.

class Actor {
public:
    TESPackage* GetPackage();

private:
    struct VTable {
        void* beforeAliasPackage[0x2d8 / sizeof(void*)];
        TESPackage* (*getAliasPackage)(Actor*);
        void* beforeGet3D[(0x460 - 0x2e0) / sizeof(void*)];
        NiAVObject* (*get3D)(const Actor*);
    };

    TESPackage* GetAliasPackage() { return vtable->getAliasPackage(this); }
    NiAVObject* Get3D() const { return vtable->get3D(this); }

    const VTable* vtable;
    unsigned char beforeBaseObject[0xe0 - sizeof(VTable*)];
    TESNPC* baseObject;
    unsigned char beforeCurrentProcess[0x300 - 0xe8];
    AIProcess* pCurrentProcess;
    unsigned char beforeCombatController[0x328 - 0x308];
    CombatController* pCombatController;
};

// src: PC_PDB_2019 0x140d6e850
TESPackage* Actor::GetPackage()
{
    if (TESNPC* npc = baseObject) {
        if (const TESAIForm* ai = npc) {
            TESPackage* package = GetAliasPackage();
            if (!package) {
                QualifyAsCurrentPackage visitor = {{&QualifyAsCurrentPackage_vftable}, this, 0};
                ai->GetPackageList().VisitPackages(visitor.visitor);
                package = visitor.package;
                if (!package) {
                    package = npc->ComputePackage(this, npc->GetDefaultPackList());
                    if (!package && pCurrentProcess)
                        package = AIProcess_GetPackageThatIsRunning_AIProcess_2(pCurrentProcess);
                }
            }

            if (pCurrentProcess && pCombatController && (!package || !package->IgnoresCombat()) &&
                (!pCurrentProcess->IsHighProcess() || Get3D())) {
                if (TESPackage* combatPackage = npc->ComputeEnterCombatOverrideInteruptPackage(this))
                    package = combatPackage;
            }
            if (package)
                package->InitializeChosenPackage(this);
            return package;
        }
        return 0;
    }
    return 0;
}
}   // namespace ns_Actor_GetPackage

// @f4 0x140d6f440
namespace ns_Actor_Predestroy {
class Actor;
class ActiveEffect;
class BGSDialogueBranch;
class BGSKeyword;
class BGSLocation;
class CombatController;
class NiAVObject;
class SpellItem;
class TESBoundObject;
class TESFaction;
class TESForm;
class TESPackage;
class TESRace;
class TESObjectREFR;
class MovementControllerNPC;

// src: reasoned name based on the editor ID check.
struct ReferenceBaseData {
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
    uint64_t unknown020;
    uint64_t unknown028;
    uint64_t unknown030;
    uint64_t unknown038;
    uint64_t unknown040;
    uint64_t unknown048;
    uint64_t unknown050;
    uint64_t unknown058;
    uint64_t unknown060;
    uint64_t unknown068;
    unsigned int actorFlags; // src: reasoned name based on the unique actor check.

    bool IsUniqueActor() const
    {
        return static_cast<unsigned char>(actorFlags >> 5) & 1;
    }
};

class TESNPC {
public:
    static void ClearUniqueActor(Actor* actor);
};

class BSSoundHandle {
public:
    BSSoundHandle() : soundID(0xFFFFFFFF), state(0), flags(0) {}
    bool Release(bool stopSound);

    unsigned int soundID; // src: reasoned name, invalidated on construction.
    unsigned char state;
    unsigned char flags;
};

bool BSSoundHandle_IsValid(const BSSoundHandle* handle);

class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t owningThread;
    uint32_t lockCount;
};

template <>
struct BSAutoLockDefaultPolicy<BSReadWriteLock> {
    static void Lock(BSReadWriteLock& lock) { lock.LockForWrite(); }
    static void Unlock(BSReadWriteLock& lock) { lock.UnlockWrite(); }
};

class BaseExtraList {
public:
    bool RemoveExtra(unsigned char type);

    class BSExtraData* head; // src: reasoned name based on the list.
    class BSExtraData** tail;
    unsigned char* presence;
};

class ExtraDataList {
public:
    bool GetSound(BSSoundHandle& handle) const;

private:
    struct WriteLock {
        BSReadWriteLock* pointer;

        explicit WriteLock(BSReadWriteLock& lock) : pointer(&lock) { lock.LockForWrite(); }

        void Release() const
        {
            if (pointer)
                pointer->UnlockWrite();
        }
    };

public:
    void RemoveExtra(unsigned char type)
    {
        const WriteLock guard(lock);
        extraList.RemoveExtra(type);
        guard.Release();
    }

    uint64_t unknown000;
    BaseExtraList extraList;
    BSReadWriteLock lock;
};

// src: PC_PDB_2019 0x140dd6d70
namespace BSContainer {
enum ForEachResult : int;
}

// src: reasoned name based on the equipped-item callback's reference capture.
struct Unknown_Lambda {
    explicit Unknown_Lambda(bool& value) : found(value) {}
    bool& found;
};

class AIProcess {
public:
    ~AIProcess();

    template <class Visitor>
    BSContainer::ForEachResult ForEachEquippedItem(unsigned char slot, const Visitor& visitor) const;

    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
    uint64_t unknown020;
    uint64_t unknown028;
    uint64_t unknown030;
    uint64_t unknown038;
    uint64_t unknown040;
    uint64_t unknown048;
    uint64_t unknown050;
    uint64_t unknown058;
    uint64_t unknown060;
    uint64_t unknown068;
    uint64_t unknown070;
    uint64_t unknown078;
    uint64_t unknown080;
    uint64_t unknown088;
    uint64_t unknown090;
    uint64_t unknown098;
    uint64_t unknown0A0;
    uint64_t unknown0A8;
    uint64_t unknown0B0;
    uint64_t unknown0B8;
    uint64_t unknown0C0;
    uint64_t unknown0C8;
    uint64_t unknown0D0;
    uint8_t unknown0D8;
    uint8_t unknown0D9;
    uint8_t unknown0DA;
    uint8_t unknown0DB;
    uint8_t unknown0DC;
    uint8_t unknown0DD;
    uint8_t unknown0DE;
    enum ProcessLevel { kHigh, kMiddleHigh, kMiddleLow, kLow, kNone };

    uint8_t processLevel; // src: reasoned name based on the process-level checks.
};

// src: PC_PDB_2019 0x140c6b880
class MagicTarget {
public:
    void Dispel(bool immediate);
    virtual void UnknownVirtual000();

    uint64_t unknown008;
    uint64_t unknown010;
};

// src: reasoned name based on the intrusive reference count.
class MovementControllerNPC {
public:
    virtual ~MovementControllerNPC();
    long refCount;
};

class BipedAnim {
public:
    ~BipedAnim();

    long refCount; // src: reasoned name based on the intrusive reference count.
};

class Perks {
public:
    ~Perks();
};

class MagicItem {
public:
    void Unload(bool immediate);
};

class PlayerCharacter {
public:
    void RemoveActorFromPlayercombatList(Actor* actor);
};

class ProcessLists {
public:
    void RemoveReferenceMuzzleFlash(TESObjectREFR* reference);
    void ReferDestructorNullOut(TESObjectREFR* reference);
    void NullOutTargetRef(TESObjectREFR* reference, bool destroying);
    void NullOutActorInCrimeList(TESObjectREFR* reference);
};

class TESDataHandler {
public:
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
    uint64_t unknown020;
    uint64_t unknown028;
    uint64_t unknown030;
    uint64_t unknown038;
    uint64_t unknown040;
    uint64_t unknown048;
    uint64_t unknown050;
    uint64_t unknown058;
    uint64_t unknown060;
    uint64_t unknown068;
    uint64_t unknown070;
    uint64_t unknown078;
    uint64_t unknown080;
    uint64_t unknown088;
    uint64_t unknown090;
    uint64_t unknown098;
    uint64_t unknown0A0;
    uint64_t unknown0A8;
    uint64_t unknown0B0;
    uint64_t unknown0B8;
    uint64_t unknown0C0;
    uint64_t unknown0C8;
    uint64_t unknown0D0;
    uint64_t unknown0D8;
    uint64_t unknown0E0;
    uint64_t unknown0E8;
    uint64_t unknown0F0;
    uint64_t unknown0F8;
    uint64_t unknown100;
    uint64_t unknown108;
    uint64_t unknown110;
    uint64_t unknown118;
    uint64_t unknown120;
    uint64_t unknown128;
    uint64_t unknown130;
    uint64_t unknown138;
    uint64_t unknown140;
    uint64_t unknown148;
    uint64_t unknown150;
    uint64_t unknown158;
    uint64_t unknown160;
    uint64_t unknown168;
    uint64_t unknown170;
    uint64_t unknown178;
    uint64_t unknown180;
    uint64_t unknown188;
    uint64_t unknown190;
    uint64_t unknown198;
    uint64_t unknown1A0;
    uint64_t unknown1A8;
    uint64_t unknown1B0;
    uint64_t unknown1B8;
    uint64_t unknown1C0;
    uint64_t unknown1C8;
    uint64_t unknown1D0;
    uint64_t unknown1D8;
    uint64_t unknown1E0;
    uint64_t unknown1E8;
    uint64_t unknown1F0;
    uint64_t unknown1F8;
    uint64_t unknown200;
    uint64_t unknown208;
    uint64_t unknown210;
    uint64_t unknown218;
    uint64_t unknown220;
    uint64_t unknown228;
    uint64_t unknown230;
    uint64_t unknown238;
    uint64_t unknown240;
    uint64_t unknown248;
    uint64_t unknown250;
    uint64_t unknown258;
    uint64_t unknown260;
    uint64_t unknown268;
    uint64_t unknown270;
    uint64_t unknown278;
    uint64_t unknown280;
    uint64_t unknown288;
    uint64_t unknown290;
    uint64_t unknown298;
    uint64_t unknown2A0;
    uint64_t unknown2A8;
    uint64_t unknown2B0;
    uint64_t unknown2B8;
    uint64_t unknown2C0;
    uint64_t unknown2C8;
    uint64_t unknown2D0;
    uint64_t unknown2D8;
    uint64_t unknown2E0;
    uint64_t unknown2E8;
    uint64_t unknown2F0;
    uint64_t unknown2F8;
    uint64_t unknown300;
    uint64_t unknown308;
    uint64_t unknown310;
    uint64_t unknown318;
    uint64_t unknown320;
    uint64_t unknown328;
    uint64_t unknown330;
    uint64_t unknown338;
    uint64_t unknown340;
    uint64_t unknown348;
    uint64_t unknown350;
    uint64_t unknown358;
    uint64_t unknown360;
    uint64_t unknown368;
    uint64_t unknown370;
    uint64_t unknown378;
    uint64_t unknown380;
    uint64_t unknown388;
    uint64_t unknown390;
    uint64_t unknown398;
    uint64_t unknown3A0;
    uint64_t unknown3A8;
    uint64_t unknown3B0;
    uint64_t unknown3B8;
    uint64_t unknown3C0;
    uint64_t unknown3C8;
    uint64_t unknown3D0;
    uint64_t unknown3D8;
    uint64_t unknown3E0;
    uint64_t unknown3E8;
    uint64_t unknown3F0;
    uint64_t unknown3F8;
    uint64_t unknown400;
    uint64_t unknown408;
    uint64_t unknown410;
    uint64_t unknown418;
    uint64_t unknown420;
    uint64_t unknown428;
    uint64_t unknown430;
    uint64_t unknown438;
    uint64_t unknown440;
    uint64_t unknown448;
    uint64_t unknown450;
    uint64_t unknown458;
    uint64_t unknown460;
    uint64_t unknown468;
    uint64_t unknown470;
    uint64_t unknown478;
    uint64_t unknown480;
    uint64_t unknown488;
    uint64_t unknown490;
    uint64_t unknown498;
    uint64_t unknown4A0;
    uint64_t unknown4A8;
    uint64_t unknown4B0;
    uint64_t unknown4B8;
    uint64_t unknown4C0;
    uint64_t unknown4C8;
    uint64_t unknown4D0;
    uint64_t unknown4D8;
    uint64_t unknown4E0;
    uint64_t unknown4E8;
    uint64_t unknown4F0;
    uint64_t unknown4F8;
    uint64_t unknown500;
    uint64_t unknown508;
    uint64_t unknown510;
    uint64_t unknown518;
    uint64_t unknown520;
    uint64_t unknown528;
    uint64_t unknown530;
    uint64_t unknown538;
    uint64_t unknown540;
    uint64_t unknown548;
    uint64_t unknown550;
    uint64_t unknown558;
    uint64_t unknown560;
    uint64_t unknown568;
    uint64_t unknown570;
    uint64_t unknown578;
    uint64_t unknown580;
    uint64_t unknown588;
    uint64_t unknown590;
    uint64_t unknown598;
    uint64_t unknown5A0;
    uint64_t unknown5A8;
    uint64_t unknown5B0;
    uint64_t unknown5B8;
    uint64_t unknown5C0;
    uint64_t unknown5C8;
    uint64_t unknown5D0;
    uint64_t unknown5D8;
    uint64_t unknown5E0;
    uint64_t unknown5E8;
    uint64_t unknown5F0;
    uint64_t unknown5F8;
    uint64_t unknown600;
    uint64_t unknown608;
    uint64_t unknown610;
    uint64_t unknown618;
    uint64_t unknown620;
    uint64_t unknown628;
    uint64_t unknown630;
    uint64_t unknown638;
    uint64_t unknown640;
    uint64_t unknown648;
    uint64_t unknown650;
    uint64_t unknown658;
    uint64_t unknown660;
    uint64_t unknown668;
    uint64_t unknown670;
    uint64_t unknown678;
    uint64_t unknown680;
    uint64_t unknown688;
    uint64_t unknown690;
    uint64_t unknown698;
    uint64_t unknown6A0;
    uint64_t unknown6A8;
    uint64_t unknown6B0;
    uint64_t unknown6B8;
    uint64_t unknown6C0;
    uint64_t unknown6C8;
    uint64_t unknown6D0;
    uint64_t unknown6D8;
    uint64_t unknown6E0;
    uint64_t unknown6E8;
    uint64_t unknown6F0;
    uint64_t unknown6F8;
    uint64_t unknown700;
    uint64_t unknown708;
    uint64_t unknown710;
    uint64_t unknown718;
    uint64_t unknown720;
    uint64_t unknown728;
    uint64_t unknown730;
    uint64_t unknown738;
    uint64_t unknown740;
    uint64_t unknown748;
    uint64_t unknown750;
    uint64_t unknown758;
    uint64_t unknown760;
    uint64_t unknown768;
    uint64_t unknown770;
    uint64_t unknown778;
    uint64_t unknown780;
    uint64_t unknown788;
    uint64_t unknown790;
    uint64_t unknown798;
    uint64_t unknown7A0;
    uint64_t unknown7A8;
    uint64_t unknown7B0;
    uint64_t unknown7B8;
    uint64_t unknown7C0;
    uint64_t unknown7C8;
    uint64_t unknown7D0;
    uint64_t unknown7D8;
    uint64_t unknown7E0;
    uint64_t unknown7E8;
    uint64_t unknown7F0;
    uint64_t unknown7F8;
    uint64_t unknown800;
    uint64_t unknown808;
    uint64_t unknown810;
    uint64_t unknown818;
    uint64_t unknown820;
    uint64_t unknown828;
    uint64_t unknown830;
    uint64_t unknown838;
    uint64_t unknown840;
    uint64_t unknown848;
    uint64_t unknown850;
    uint64_t unknown858;
    uint64_t unknown860;
    uint64_t unknown868;
    uint64_t unknown870;
    uint64_t unknown878;
    uint64_t unknown880;
    uint64_t unknown888;
    uint64_t unknown890;
    uint64_t unknown898;
    uint64_t unknown8A0;
    uint64_t unknown8A8;
    uint64_t unknown8B0;
    uint64_t unknown8B8;
    uint64_t unknown8C0;
    uint64_t unknown8C8;
    uint64_t unknown8D0;
    uint64_t unknown8D8;
    uint64_t unknown8E0;
    uint64_t unknown8E8;
    uint64_t unknown8F0;
    uint64_t unknown8F8;
    uint64_t unknown900;
    uint64_t unknown908;
    uint64_t unknown910;
    uint64_t unknown918;
    uint64_t unknown920;
    uint64_t unknown928;
    uint64_t unknown930;
    uint64_t unknown938;
    uint64_t unknown940;
    uint64_t unknown948;
    uint64_t unknown950;
    uint64_t unknown958;
    uint64_t unknown960;
    uint64_t unknown968;
    uint64_t unknown970;
    uint64_t unknown978;
    uint64_t unknown980;
    uint64_t unknown988;
    uint64_t unknown990;
    uint64_t unknown998;
    uint64_t unknown9A0;
    uint64_t unknown9A8;
    uint64_t unknown9B0;
    uint64_t unknown9B8;
    uint64_t unknown9C0;
    uint64_t unknown9C8;
    uint64_t unknown9D0;
    uint64_t unknown9D8;
    uint64_t unknown9E0;
    uint64_t unknown9E8;
    uint64_t unknown9F0;
    uint64_t unknown9F8;
    uint64_t unknownA00;
    uint64_t unknownA08;
    uint64_t unknownA10;
    uint64_t unknownA18;
    uint64_t unknownA20;
    uint64_t unknownA28;
    uint64_t unknownA30;
    uint64_t unknownA38;
    uint64_t unknownA40;
    uint64_t unknownA48;
    uint64_t unknownA50;
    uint64_t unknownA58;
    uint64_t unknownA60;
    uint64_t unknownA68;
    uint64_t unknownA70;
    uint64_t unknownA78;
    uint64_t unknownA80;
    uint64_t unknownA88;
    uint64_t unknownA90;
    uint64_t unknownA98;
    uint64_t unknownAA0;
    uint64_t unknownAA8;
    uint64_t unknownAB0;
    uint64_t unknownAB8;
    uint64_t unknownAC0;
    uint64_t unknownAC8;
    uint64_t unknownAD0;
    uint64_t unknownAD8;
    uint64_t unknownAE0;
    uint64_t unknownAE8;
    uint64_t unknownAF0;
    uint64_t unknownAF8;
    uint64_t unknownB00;
    uint64_t unknownB08;
    uint64_t unknownB10;
    uint64_t unknownB18;
    uint64_t unknownB20;
    uint64_t unknownB28;
    uint64_t unknownB30;
    uint64_t unknownB38;
    uint64_t unknownB40;
    uint64_t unknownB48;
    uint64_t unknownB50;
    uint64_t unknownB58;
    uint64_t unknownB60;
    uint64_t unknownB68;
    uint64_t unknownB70;
    uint64_t unknownB78;
    uint64_t unknownB80;
    uint64_t unknownB88;
    uint64_t unknownB90;
    uint64_t unknownB98;
    uint64_t unknownBA0;
    uint64_t unknownBA8;
    uint64_t unknownBB0;
    uint64_t unknownBB8;
    uint64_t unknownBC0;
    uint64_t unknownBC8;
    uint64_t unknownBD0;
    uint64_t unknownBD8;
    uint64_t unknownBE0;
    uint64_t unknownBE8;
    uint64_t unknownBF0;
    uint64_t unknownBF8;
    uint64_t unknownC00;
    uint64_t unknownC08;
    uint64_t unknownC10;
    uint64_t unknownC18;
    uint64_t unknownC20;
    uint64_t unknownC28;
    uint64_t unknownC30;
    uint64_t unknownC38;
    uint64_t unknownC40;
    uint64_t unknownC48;
    uint64_t unknownC50;
    uint64_t unknownC58;
    uint64_t unknownC60;
    uint64_t unknownC68;
    uint64_t unknownC70;
    uint64_t unknownC78;
    uint64_t unknownC80;
    uint64_t unknownC88;
    uint64_t unknownC90;
    uint64_t unknownC98;
    uint64_t unknownCA0;
    uint64_t unknownCA8;
    uint64_t unknownCB0;
    uint64_t unknownCB8;
    uint64_t unknownCC0;
    uint64_t unknownCC8;
    uint64_t unknownCD0;
    uint64_t unknownCD8;
    uint64_t unknownCE0;
    uint64_t unknownCE8;
    uint64_t unknownCF0;
    uint64_t unknownCF8;
    uint64_t unknownD00;
    uint64_t unknownD08;
    uint64_t unknownD10;
    uint64_t unknownD18;
    uint64_t unknownD20;
    uint64_t unknownD28;
    uint64_t unknownD30;
    uint64_t unknownD38;
    uint64_t unknownD40;
    uint64_t unknownD48;
    uint64_t unknownD50;
    uint64_t unknownD58;
    uint64_t unknownD60;
    uint64_t unknownD68;
    uint64_t unknownD70;
    uint64_t unknownD78;
    uint64_t unknownD80;
    uint64_t unknownD88;
    uint64_t unknownD90;
    uint64_t unknownD98;
    uint64_t unknownDA0;
    uint64_t unknownDA8;
    uint64_t unknownDB0;
    uint64_t unknownDB8;
    uint64_t unknownDC0;
    uint64_t unknownDC8;
    uint64_t unknownDD0;
    uint64_t unknownDD8;
    uint64_t unknownDE0;
    uint64_t unknownDE8;
    uint64_t unknownDF0;
    uint64_t unknownDF8;
    uint64_t unknownE00;
    uint64_t unknownE08;
    uint64_t unknownE10;
    uint64_t unknownE18;
    uint64_t unknownE20;
    uint64_t unknownE28;
    uint64_t unknownE30;
    uint64_t unknownE38;
    uint64_t unknownE40;
    uint64_t unknownE48;
    uint64_t unknownE50;
    uint64_t unknownE58;
    uint64_t unknownE60;
    uint64_t unknownE68;
    uint64_t unknownE70;
    uint64_t unknownE78;
    uint64_t unknownE80;
    uint64_t unknownE88;
    uint64_t unknownE90;
    uint64_t unknownE98;
    uint64_t unknownEA0;
    uint64_t unknownEA8;
    uint64_t unknownEB0;
    uint64_t unknownEB8;
    uint64_t unknownEC0;
    uint64_t unknownEC8;
    uint64_t unknownED0;
    uint64_t unknownED8;
    uint64_t unknownEE0;
    uint64_t unknownEE8;
    uint64_t unknownEF0;
    uint64_t unknownEF8;
    uint64_t unknownF00;
    uint64_t unknownF08;
    uint64_t unknownF10;
    uint64_t unknownF18;
    uint64_t unknownF20;
    uint64_t unknownF28;
    uint64_t unknownF30;
    uint64_t unknownF38;
    uint64_t unknownF40;
    uint64_t unknownF48;
    uint64_t unknownF50;
    uint64_t unknownF58;
    uint64_t unknownF60;
    uint64_t unknownF68;
    uint64_t unknownF70;
    uint64_t unknownF78;
    uint64_t unknownF80;
    uint64_t unknownF88;
    uint64_t unknownF90;
    uint64_t unknownF98;
    uint64_t unknownFA0;
    uint64_t unknownFA8;
    uint64_t unknownFB0;
    uint64_t unknownFB8;
    uint64_t unknownFC0;
    uint64_t unknownFC8;
    uint64_t unknownFD0;
    uint64_t unknownFD8;
    uint64_t unknownFE0;
    uint64_t unknownFE8;
    uint64_t unknownFF0;
    uint64_t unknownFF8;
    uint64_t unknown1000;
    uint8_t unknown1008;
    uint8_t unknown1009;
    uint8_t unknown100A;
    uint8_t unknown100B;
    uint8_t unknown100C;
    bool shuttingDown; // src: reasoned name based on suppressed process cleanup.
};

extern PlayerCharacter* pPlayer_2;
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_17;
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_15;

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    static MemoryManager* GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* allocation, bool aligned);

protected:
    static void UpdateInitState(char* buffer, unsigned int* fence);
};

// src: PC_PDB_2019 0x141b11be0
class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

protected:
    uint32_t capacityAndFlags;
};

template <class T, size_t InlineCount>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
protected:
    T* Data()
    {
        return capacityAndFlags & 0x80000000 ? inlineStorage : heapStorage;
    }

    union {
        T* heapStorage;
        T inlineStorage[InlineCount];
    };
};

template <class T, size_t InlineCount>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<T, InlineCount>, public BSTArrayBase {
public:
    void Clear()
    {
        T* items = this->Data();
        if (items) {
            for (uint32_t index = 0; index < size; ++index)
                items[index].~T();
            this->Deallocate();
            size = 0;
        }
    }
};

class TESForm {
public:
    virtual void UnknownVirtual000();
    virtual void UnknownVirtual001();
    virtual void UnknownVirtual002();
    virtual void UnknownVirtual003();
    virtual void UnknownVirtual004();
    virtual void UnknownVirtual005();
    virtual void UnknownVirtual006();
    virtual void UnknownVirtual007();
    virtual void UnknownVirtual008();
    virtual void UnknownVirtual009();
    virtual void UnknownVirtual010();
    virtual void UnknownVirtual011();
    virtual void UnknownVirtual012();
    virtual void UnknownVirtual013();
    virtual void UnknownVirtual014();
    virtual void UnknownVirtual015();
    virtual void UnknownVirtual016();
    virtual void UnknownVirtual017();
    virtual void UnknownVirtual018();
    virtual void UnknownVirtual019();
    virtual void UnknownVirtual020();
    virtual void UnknownVirtual021();
    virtual void UnknownVirtual022();
    virtual void UnknownVirtual023();
    virtual void UnknownVirtual024();
    virtual void UnknownVirtual025();
    virtual void UnknownVirtual026();
    virtual void UnknownVirtual027();
    virtual void UnknownVirtual028();
    virtual void UnknownVirtual029();
    virtual void UnknownVirtual030();
    virtual void UnknownVirtual031();
    virtual void UnknownVirtual032();
    virtual void UnknownVirtual033();
    virtual void UnknownVirtual034();
    virtual void UnknownVirtual035();
    virtual void UnknownVirtual036();
    virtual void UnknownVirtual037();
    virtual void UnknownVirtual038();
    virtual void UnknownVirtual039();
    virtual void UnknownVirtual040();
    virtual void UnknownVirtual041();
    virtual void UnknownVirtual042();
    virtual void UnknownVirtual043();
    virtual void UnknownVirtual044();
    virtual void UnknownVirtual045();
    virtual void UnknownVirtual046();
    virtual void UnknownVirtual047();
    virtual void UnknownVirtual048();
    virtual void UnknownVirtual049();
    virtual void UnknownVirtual050();
    virtual void UnknownVirtual051();
    virtual void UnknownVirtual052();
    virtual void UnknownVirtual053();
    virtual void UnknownVirtual054();
    virtual void UnknownVirtual055();
    virtual void UnknownVirtual056();
    virtual void UnknownVirtual057();
    virtual void UnknownVirtual058();
    virtual void UnknownVirtual059();
    virtual void UnknownVirtual060();
    virtual void UnknownVirtual061();
    virtual void UnknownVirtual062();
    virtual void UnknownVirtual063();
    bool IsDeleted() const
    {
        return static_cast<unsigned char>(formFlags >> 14) & 1;
    }

    uint64_t unknown008;
    unsigned int formFlags; // src: reasoned name based on the form flag check.
    uint32_t unknown014;
    uint64_t unknown018;
};

class TESObjectREFR : public TESForm {
public:
    virtual void UnknownVirtual064();
    virtual void UnknownVirtual065();
    virtual void UnknownVirtual066();
    virtual void UnknownVirtual067();
    virtual void UnknownVirtual068();
    virtual void UnknownVirtual069();
    virtual void UnknownVirtual070();
    virtual void UnknownVirtual071();
    virtual void UnknownVirtual072();
    virtual void UnknownVirtual073();
    virtual void Predestroy();
    virtual void UnknownVirtual075();
    virtual void UnknownVirtual076();
    virtual void UnknownVirtual077();
    virtual void UnknownVirtual078();
    virtual void UnknownVirtual079();
    virtual void UnknownVirtual080();
    virtual void UnknownVirtual081();
    virtual void UnknownVirtual082();
    virtual void UnknownVirtual083();
    virtual void UnknownVirtual084();
    virtual void UnknownVirtual085();
    virtual void UnknownVirtual086();
    virtual void UnknownVirtual087();
    virtual void UnknownVirtual088();
    virtual void UnknownVirtual089();
    virtual void UnknownVirtual090();
    virtual void UnknownVirtual091();
    virtual void UnknownVirtual092();
    virtual void UnknownVirtual093();
    virtual void UnknownVirtual094();
    virtual void UnknownVirtual095();
    virtual void UnknownVirtual096();
    virtual void UnknownVirtual097();
    virtual void UnknownVirtual098();
    virtual void UnknownVirtual099();
    virtual void UnknownVirtual100();
    virtual void UnknownVirtual101();
    virtual void UnknownVirtual102();
    virtual void UnknownVirtual103();
    virtual void UnknownVirtual104();
    virtual void UnknownVirtual105();
    virtual void UnknownVirtual106();
    virtual void UnknownVirtual107();
    virtual void UnknownVirtual108();
    virtual void UnknownVirtual109();
    virtual void UnknownVirtual110();
    virtual void UnknownVirtual111();
    virtual void UnknownVirtual112();
    virtual void UnknownVirtual113();
    virtual void UnknownVirtual114();
    virtual void UnknownVirtual115();
    virtual void UnknownVirtual116();
    virtual void UnknownVirtual117();
    virtual void UnknownVirtual118();
    virtual void UnknownVirtual119();
    virtual void UnknownVirtual120();
    virtual void UnknownVirtual121();
    virtual void UnknownVirtual122();
    virtual void UnknownVirtual123();
    virtual void UnknownVirtual124();
    virtual void UnknownVirtual125();
    virtual void UnknownVirtual126();
    virtual void UnknownVirtual127();
    virtual void UnknownVirtual128();
    virtual void UnknownVirtual129();
    virtual void UnknownVirtual130();
    virtual void UnknownVirtual131();
    virtual void UnknownVirtual132();
    virtual void UnknownVirtual133();
    virtual void UnknownVirtual134();
    virtual void UnknownVirtual135();
    virtual void Set3D(NiAVObject* object, bool update); // src: PC_PDB_2019 0x140404b30
    virtual void UnknownVirtual137();
    virtual void UnknownVirtual138();
    virtual void UnknownVirtual139();
    virtual void UnknownVirtual140();
    virtual void UnknownVirtual141();
    virtual void UnknownVirtual142();
    virtual void UnknownVirtual143();
    virtual void UnknownVirtual144();
    virtual void UnknownVirtual145();
    virtual void UnknownVirtual146();
    virtual void UnknownVirtual147();
    virtual void UnknownVirtual148();
    virtual void UnknownVirtual149();
    virtual void UnknownVirtual150();
    virtual void UnknownVirtual151();
    virtual void UnknownVirtual152();
    virtual void UnknownVirtual153();
    virtual void UnknownVirtual154();
    virtual void UnknownVirtual155();
    virtual void UnknownVirtual156();
    virtual void UnknownVirtual157();
    virtual void UnknownVirtual158();
    virtual void UnknownVirtual159();
    virtual void UnknownVirtual160();
    virtual void UnknownVirtual161();
    virtual void UnknownVirtual162();
    virtual void UnknownVirtual163();
    virtual void UnknownVirtual164();
    virtual void UnknownVirtual165();
    virtual void UnknownVirtual166();
    virtual void UnknownVirtual167();
    virtual void UnknownVirtual168();
    virtual void UnknownVirtual169();
    virtual void UnknownVirtual170();
    virtual void UnknownVirtual171();
    virtual void UnknownVirtual172();
    virtual void UnknownVirtual173();
    virtual void UnknownVirtual174();
    virtual void UnknownVirtual175();
    virtual void UnknownVirtual176();
    virtual void UnknownVirtual177();
    virtual void UnknownVirtual178();
    virtual void UnknownVirtual179();
    virtual void UnknownVirtual180();
    virtual void UnknownVirtual181();
    virtual void UnknownVirtual182();
    virtual void UnknownVirtual183();
    virtual void UnknownVirtual184();
    virtual void UnknownVirtual185();
    virtual void UnknownVirtual186();
    virtual void UnknownVirtual187();
    virtual void UnknownVirtual188();
    virtual void UnknownVirtual189();
    virtual void UnknownVirtual190();
    virtual void UnknownVirtual191();
    virtual void UnknownVirtual192();
    virtual void UnknownVirtual193();
    virtual void UnknownVirtual194();
    virtual void UnknownVirtual195();
    virtual void UnknownVirtual196();
    virtual void UnknownVirtual197();
    virtual void UnknownVirtual198();
    virtual void UnknownVirtual199();
    virtual void UnknownVirtual200();
    virtual void UnknownVirtual201();
    virtual void UnknownVirtual202();
    virtual void UnknownVirtual203();
    virtual void UnknownVirtual204();
    virtual void UnknownVirtual205();
    virtual void UnknownVirtual206();
    virtual void UnknownVirtual207();
    virtual void UnknownVirtual208();
    virtual void UnknownVirtual209();
    virtual void UnknownVirtual210();
    virtual void UnknownVirtual211();
    virtual void UnknownVirtual212();
    virtual void UnknownVirtual213();
    virtual void UnknownVirtual214();
    virtual void UnknownVirtual215();
    virtual void UnknownVirtual216();
    virtual void UnknownVirtual217();
    virtual void UnknownVirtual218();
    virtual void UnknownVirtual219();
    virtual void UnknownVirtual220();
    virtual void UnknownVirtual221();
    virtual void UnknownVirtual222();
    virtual void UnknownVirtual223();
    virtual void UnknownVirtual224();
    virtual void UnknownVirtual225();
    virtual void UnknownVirtual226();
    virtual void UnknownVirtual227();
    virtual void UnknownVirtual228();
    virtual void UnknownVirtual229();
    virtual void UnknownVirtual230();
    virtual void UnknownVirtual231();
    virtual void UnknownVirtual232();
    virtual void UnknownVirtual233();
    virtual void UnknownVirtual234();
    TESBoundObject* GetOriginalObjectReference() const;

    uint64_t unknown020;
    uint64_t unknown028;
    uint64_t unknown030;
    uint64_t unknown038;
    uint64_t unknown040;
    uint64_t unknown048;
    uint64_t unknown050;
    uint64_t unknown058;
    uint64_t unknown060;
    uint64_t unknown068;
    uint64_t unknown070;
    uint64_t unknown078;
    uint64_t unknown080;
    uint64_t unknown088;
    uint64_t unknown090;
    uint64_t unknown098;
    uint64_t unknown0A0;
    uint64_t unknown0A8;
    uint64_t unknown0B0;
    uint64_t unknown0B8;
    uint64_t unknown0C0;
    uint64_t unknown0C8;
    uint64_t unknown0D0;
    uint64_t unknown0D8;
    uint64_t unknown0E0;
    uint64_t unknown0E8;
    void* referenceData; // src: reasoned name based on the reference data guard.
    uint64_t unknown0F8;
    ExtraDataList* extraList; // src: reasoned name based on the sound lookup.
    uint16_t unknown108;
    uint8_t unknown10A;
    bool predestroyed; // src: reasoned name based on the assignment after base cleanup.
    uint32_t unknown10C;
};

class Actor : public TESObjectREFR, public MagicTarget {
public:
    virtual void Predestroy();
    virtual void UnknownVirtual235();
    virtual void UnknownVirtual236();
    virtual void UnknownVirtual237();
    virtual void UnknownVirtual238();
    virtual void UnknownVirtual239();
    virtual void UnknownVirtual240();
    virtual void UnknownVirtual241();
    virtual void UnknownVirtual242();
    virtual void UnknownVirtual243();
    virtual void UnknownVirtual244();
    virtual void UnknownVirtual245();
    virtual void UnknownVirtual246();
    virtual void UnknownVirtual247();
    virtual void UnknownVirtual248();
    virtual void UnknownVirtual249();
    virtual void UnknownVirtual250();
    virtual void UnknownVirtual251();
    virtual void UnknownVirtual252();
    virtual void UnknownVirtual253();
    virtual void UnknownVirtual254();
    virtual void UnknownVirtual255();
    virtual void StopCombat(); // src: PC_PDB_2019 0x140dff4d0
    virtual void UnknownVirtual257();
    virtual void UnknownVirtual258();
    virtual void UnknownVirtual259();
    virtual void UnknownVirtual260();
    virtual void UnknownVirtual261();
    virtual void UnknownVirtual262();
    virtual void UnknownVirtual263();
    virtual void UnknownVirtual264();
    virtual void UnknownVirtual265();
    virtual void UnknownVirtual266();
    virtual void UnknownVirtual267();
    virtual void UnknownVirtual268();
    virtual void UnknownVirtual269();
    virtual void UnknownVirtual270();
    virtual void UnknownVirtual271();
    virtual void UnknownVirtual272();
    virtual void UnknownVirtual273();
    virtual void UnknownVirtual274();
    virtual void UnknownVirtual275();
    virtual void UnknownVirtual276();
    virtual void UnknownVirtual277();
    virtual void UnknownVirtual278();
    virtual void UnknownVirtual279();
    virtual void UnknownVirtual280();
    virtual void UnknownVirtual281();
    virtual void UnknownVirtual282();
    virtual void UnknownVirtual283();
    virtual void UnknownVirtual284();
    virtual void UnknownVirtual285();
    virtual void UnknownVirtual286();
    virtual void UnknownVirtual287();
    virtual void UnknownVirtual288();
    virtual void UnknownVirtual289();
    virtual void UnknownVirtual290();
    virtual void UnknownVirtual291();
    virtual void UnknownVirtual292();
    virtual void UnknownVirtual293();
    virtual void UnknownVirtual294();
    virtual void UnknownVirtual295();
    virtual void UnknownVirtual296();
    virtual void UnknownVirtual297();
    virtual void UnknownVirtual298();
    virtual void UnknownVirtual299();
    virtual void UnknownVirtual300();
    virtual void UnknownVirtual301();
    virtual void UnknownVirtual302();
    virtual void UnknownVirtual303();

    void CleanUpOtherMobileObjects();
    void ClearMagicCasters();
    void UnloadPermanentMagic();
    ActiveEffect* CheckSummonedActor(bool destroying);

    int GetProcessLevel() const
    {
        const AIProcess* process = pCurrentProcess;
        return process ? process->processLevel : -1;
    }

protected:
    void DeleteCastPowers();

private:
    uint64_t unknown128;
    uint64_t unknown130;
    uint64_t unknown138;
    uint64_t unknown140;
    uint64_t unknown148;
    uint64_t unknown150;
    uint64_t unknown158;
    uint64_t unknown160;
    uint64_t unknown168;
    uint64_t unknown170;
    uint64_t unknown178;
    uint64_t unknown180;
    uint64_t unknown188;
    uint64_t unknown190;
    uint64_t unknown198;
    uint64_t unknown1A0;
    uint64_t unknown1A8;
    uint64_t unknown1B0;
    uint64_t unknown1B8;
    uint64_t unknown1C0;
    uint64_t unknown1C8;
    uint64_t unknown1D0;
    uint64_t unknown1D8;
    uint64_t unknown1E0;
    uint64_t unknown1E8;
    uint64_t unknown1F0;
    uint64_t unknown1F8;
    uint64_t unknown200;
    uint64_t unknown208;
    uint64_t unknown210;
    uint64_t unknown218;
    uint64_t unknown220;
    uint64_t unknown228;
    uint64_t unknown230;
    uint64_t unknown238;
    uint64_t unknown240;
    uint64_t unknown248;
    uint64_t unknown250;
    uint64_t unknown258;
    uint64_t unknown260;
    uint64_t unknown268;
    uint64_t unknown270;
    uint64_t unknown278;
    uint64_t unknown280;
    uint64_t unknown288;
    uint64_t unknown290;
    uint64_t unknown298;
    uint64_t unknown2A0;
    uint64_t unknown2A8;
    uint64_t unknown2B0;
    uint64_t unknown2B8;
    uint64_t unknown2C0;
    uint64_t unknown2C8;
    uint32_t m_uFlags;
    float fUpdateTargetTimer;
    float EditorLocCoord[3];
    float EditorLocRot[3];
    TESForm* pEditorLocForm;
    BGSLocation* pEditorLocation;
    AIProcess* pCurrentProcess;
    class ActorMover* pActorMover;
    BGSKeyword* pSpeakingAnimArchType;
    MovementControllerNPC* spMovementController;
    TESPackage* pInitialPackage;
    CombatController* pCombatController;
    TESFaction* pVendorFaction;
    uint64_t unknown338;
    uint64_t unknown340;
    uint64_t unknown348;
    uint64_t unknown350;
    uint64_t unknown358;
    uint64_t unknown360;
    uint64_t unknown368;
    BGSDialogueBranch* pExclusiveBranch;
    uint32_t eCriticalStage;
    uint32_t hDialogueItemTarget;
    uint32_t hCurrentCombatTarget;
    uint32_t hMyKiller;
    float fCheckMyDeadBodyTimer;
    float fVoiceTimer;
    float fVoiceLengthTotal;
    float fUnderWaterTimer;
    int iThiefCrimeStamp;
    int iActionValue;
    float fTimeronAction;
    uint32_t fCalculateVendorFactionTimer;
    unsigned int iIntimidateBribeDayStamp;
    float fEquippedWeight;
    BSTSmallArray<SpellItem*, 1> AddedSpellsA;
    class ActorMagicCaster* pMagicCastersA[4];
    MagicItem* pSelectedSpell[4];
    class CastPowerItem* pCastPowerItems;
    TESForm* pSelectedPower;
    TESRace* pRace;
    Perks* pPerks;
    BipedAnim* spBiped;
};

template <class T>
inline void DestroyActorAllocation(T* allocation)
{
    allocation->~T();
    MemoryManager::GetSingleton()->Deallocate(allocation, false);
}

// src: reasoned name based on the saved thread allocation context.
class ActorMemoryContext {
public:
    explicit ActorMemoryContext(unsigned int context) : savedContext(etMemContextS_2)
    {
        etMemContextS_2 = context;
    }

    unsigned int savedContext;
};

void Actor::Predestroy() // src: PC_PDB_2019 0x140d6f440
{
    const ReferenceBaseData* base =
        reinterpret_cast<const ReferenceBaseData*>(GetOriginalObjectReference());
    if (base && base->IsUniqueActor())
        TESNPC::ClearUniqueActor(this);

    const ActorMemoryContext memoryContext(101);
    {
        BSSoundHandle handle;
        if (extraList->GetSound(handle)) {
            if (BSSoundHandle_IsValid(&handle))
                handle.Release(true);

            extraList->RemoveExtra(0x4E);
        }
    }

    if (pCurrentProcess) {
        struct EquippedWeaponResult {
            bool found;
        } result = {};
        const Unknown_Lambda visitor(result.found);
        pCurrentProcess->ForEachEquippedItem(0x2B, visitor);
    }

    MovementControllerNPC* movementController = spMovementController;
    if (movementController) {
        spMovementController = 0;
        if (_InterlockedDecrement(&movementController->refCount) == 0)
            delete movementController;
    }

    if (!IsDeleted() || referenceData) {
        if (pPlayer_2)
            pPlayer_2->RemoveActorFromPlayercombatList(this);

        if (!BSTSingletonSDMBase_pinstanceS_17->shuttingDown) {
            BSTSingletonSDMBase_pinstanceS_15->RemoveReferenceMuzzleFlash(this);
            Dispel(true);
            CleanUpOtherMobileObjects();
            BSTSingletonSDMBase_pinstanceS_15->ReferDestructorNullOut(this);
            BSTSingletonSDMBase_pinstanceS_15->NullOutTargetRef(this, true);
            BSTSingletonSDMBase_pinstanceS_15->NullOutActorInCrimeList(this);

            if (GetProcessLevel() == AIProcess::kMiddleHigh || GetProcessLevel() == AIProcess::kHigh)
                UnloadPermanentMagic();

            CheckSummonedActor(true);
        }

        if (pCombatController)
            StopCombat();
        DeleteCastPowers();
        Set3D(0, true);
    }

    UnknownVirtual303();

    if (pCurrentProcess)
        DestroyActorAllocation(pCurrentProcess);
    pCurrentProcess = 0;
    ClearMagicCasters();

    AddedSpellsA.Clear();

    TESObjectREFR::Predestroy();
    predestroyed = true;

    MagicItem** spell = pSelectedSpell;
    size_t remaining = sizeof(pSelectedSpell) / sizeof(*spell);
    do {
        if (MagicItem* selected = *spell)
            selected->Unload(true);
        ++spell;
    } while (--remaining);

    BipedAnim* biped = spBiped;
    if (biped) {
        spBiped = 0;
        if (_InterlockedDecrement(&biped->refCount) == 0)
            DestroyActorAllocation(biped);
    }

    if (pPerks)
        DestroyActorAllocation(pPerks);
    pPerks = 0;

    etMemContextS_2 = memoryContext.savedContext;
}
}   // namespace ns_Actor_Predestroy

// @f4 0x140d6f7c0
namespace ns_Actor_Load3D {
struct Object4;
struct Object3;

struct String {
    const char* text;
};

extern String cam_Actor;
extern uint32_t S33_Actor;
extern String cc_Actor;
extern String ctp;
extern String BSBoneMap_TagS;

struct RegistrationTarget {
    uint8_t unk00;
};

extern RegistrationTarget atexit_Actor_Load3D_cam;
extern RegistrationTarget atexit_Actor_Load3D_cc;
extern RegistrationTarget atexit_Actor_Load3D_ctp;

struct BoneMap {
    uint8_t unk00;
};

struct Object3 {
    uint8_t unk00[0x10];
    String name;
};

struct Vtable {
    uint64_t unk00[0x458 / 8];
    void* (*unk458)(Object4* actor, bool arg);
    uint64_t unk460[(0x600 - 0x460) / 8];
    bool (*unk600)(Object4* actor, bool arg);
    uint64_t unk608[(0x868 - 0x608) / 8];
    void (*unk868)(Object4* actor);
};

struct Part {
    uint8_t unk00[0x1b8];
    void* unk1b8;
};

struct AIProcess {
    uint8_t unk00;
};

struct Object2 {
    uint8_t unk00;
};

struct BoneScaleMap {
    uint8_t unk00;
};

struct Object4 {
    Vtable* vtable;
    uint8_t unk08[0xd8];
    Part* part;
    uint8_t unkE8[0x218];
    AIProcess* aiProcess;
    uint8_t unk308[0x110];
    void* unk418;
    uint8_t unk420[0x68];
    uint8_t flags488;
};

extern Object4* TESObjectREFR_pPlayerRefr;

void BSFixedString_ctor_char(String* string, const char* text);
void atexit_atonexit(RegistrationTarget* target);
Object3* TESObjectREFR_Load3D(Object4* actor, bool arg);
Object3* BSUtilities_GetObjectByName(Object3* object, const String& name, bool arg3, bool arg4);
BoneMap* NiObjectNET_GetExtraData(const Object3* object, const String& name);
void BSBoneMap_RemoveBone(BoneMap* boneMap, const String& name);
void BSFlattenedBoneTree_RemoveAVObjectFromScenegraph(Object3* root, Object3* object);
Object2* Actor_GetBodyPartData(Object4* actor);
void AIProcess_StoreNodes(AIProcess* ai, Object3* node, Object2* data);
BoneScaleMap* AIProcess_GetBoneScaleMap(AIProcess* ai, Object4& actor, bool arg, Object3* node);
void Actor_ScaleSkinBones(Object4* actor, Object3* node, const BoneScaleMap* map);
void AIProcess_UpdateWeaponCullState(AIProcess* ai, Object4* actor);
void Actor_CastPermanentMagic(Object4* actor, bool arg2, bool arg3);
void AIProcess_ClearPerks(AIProcess* ai);
bool TESObjectREFR_GetEditorDead(Object4* actor);
void BSShaderProperty_SetFlagRecurse(void* object, uint32_t code, bool flag, uint32_t zero, uint32_t value);

Object3* Actor_Load3D(Object4* actor, bool arg)
{
    Object3* object = TESObjectREFR_Load3D(actor, arg);
    if (object) {
        if (actor != TESObjectREFR_pPlayerRefr) {
            uint32_t flags = S33_Actor;
            if (!(flags & 1)) {
                S33_Actor = flags | 1;
                BSFixedString_ctor_char(&cam_Actor, "Camera");
                atexit_atonexit(&atexit_Actor_Load3D_cam);
            }

            Object3* camera = BSUtilities_GetObjectByName(object, cam_Actor, true, true);
            BoneMap* boneMap = NiObjectNET_GetExtraData(object, BSBoneMap_TagS);
            if (camera) {
                if (boneMap)
                    BSBoneMap_RemoveBone(boneMap, camera->name);
                BSFlattenedBoneTree_RemoveAVObjectFromScenegraph(object, camera);

                flags = S33_Actor;
                if (!(flags & 2)) {
                    S33_Actor = flags | 2;
                    BSFixedString_ctor_char(&cc_Actor, "Camera Control");
                    atexit_atonexit(&atexit_Actor_Load3D_cc);
                }
                Object3* control = BSUtilities_GetObjectByName(object, cc_Actor, true, true);
                if (control) {
                    if (boneMap)
                        BSBoneMap_RemoveBone(boneMap, control->name);
                    BSFlattenedBoneTree_RemoveAVObjectFromScenegraph(object, control);
                }

                flags = S33_Actor;
                if (!(flags & 4)) {
                    S33_Actor = flags | 4;
                    BSFixedString_ctor_char(&ctp, "CamTargetParent");
                    atexit_atonexit(&atexit_Actor_Load3D_ctp);
                }
                Object3* parent = BSUtilities_GetObjectByName(object, ctp, true, true);
                if (parent) {
                    if (boneMap)
                        BSBoneMap_RemoveBone(boneMap, parent->name);
                    BSFlattenedBoneTree_RemoveAVObjectFromScenegraph(object, parent);
                }
            }
        }

        if (actor->aiProcess) {
            Object2* data = Actor_GetBodyPartData(actor);
            AIProcess_StoreNodes(actor->aiProcess, object, data);
            BoneScaleMap* map = AIProcess_GetBoneScaleMap(actor->aiProcess, *actor, true, object);
            if (map)
                Actor_ScaleSkinBones(actor, object, map);
            AIProcess_UpdateWeaponCullState(actor->aiProcess, actor);
        }

        if (!actor->vtable->unk600(actor, false)) {
            actor->unk418 = actor->part->unk1b8;
            if (!(actor->flags488 & 1))
                Actor_CastPermanentMagic(actor, true, true);
            if (actor != TESObjectREFR_pPlayerRefr) {
                if (actor->aiProcess)
                    AIProcess_ClearPerks(actor->aiProcess);
                actor->vtable->unk868(actor);
            }
        }
    }

    if (!TESObjectREFR_GetEditorDead(actor)) {
        void* target = actor->vtable->unk458(actor, false);
        BSShaderProperty_SetFlagRecurse(target, 0x1c, true, 0, 0x36);
    }
    return object;
}
}   // namespace ns_Actor_Load3D

// @f4 0x140d6fd00
namespace ns_Actor_GetRoot3D {
struct ExtraHolder
{
    void* ActorUtils_GetBodyPart3D_Actor_BGSBodyPartDefs_LIMB_ENUM_bool_bool(const uint32_t& type, bool arg3, bool arg4);
    void TESObjectREFR_Get3D_void();
    void Actor_GetRoot3D();
};

void ExtraHolder::Actor_GetRoot3D()
{
    if (!ActorUtils_GetBodyPart3D_Actor_BGSBodyPartDefs_LIMB_ENUM_bool_bool(0x12, false, false))
        TESObjectREFR_Get3D_void();
}
}   // namespace ns_Actor_GetRoot3D

// @f4 0x140d6fd40
namespace ns_Actor_ClearCached3DData {
struct FlagsObject
{
    uint8_t unk00[0x2c];
    uint32_t flags;
};

struct Target
{
    uint8_t unk00[0x58];
    FlagsObject* unk58;
};

struct Self
{
    uint8_t unk00[0x300];
    Target* target;
};

struct FlagHolder
{
    uint8_t value;
};

void AIProcess_SetActorHeight(Target* target, double value);
void AIProcess_ClearMuzzleFlashes(Target* target);
void AIProcess_ForEachEquippedItem_lambda_085c1c85(Target* target, uint8_t code, uint8_t** outFlag);
void AIProcess_RefreshClothExtraDataCache(Target* target, Self* self);

void Actor_ClearCached3DData(Self* self)
{
    Target* target = self->target;
    if (target != 0)
    {
        FlagsObject* flagsObject = target->unk58;
        if (flagsObject != 0)
            flagsObject->flags &= 0xffff7df8u;

        AIProcess_SetActorHeight(target, 0.0);
        AIProcess_ClearMuzzleFlashes(target);

        FlagHolder holder = {};
        uint8_t* flagPtr = &holder.value;
        AIProcess_ForEachEquippedItem_lambda_085c1c85(target, 0x2b, &flagPtr);

        AIProcess_RefreshClothExtraDataCache(target, self);
    }
}
}   // namespace ns_Actor_ClearCached3DData

// @f4 0x140d6fdc0
namespace ns_Actor_GetBodyPartData {
// src: PC_PDB_2019 0x140d6fdc0

class BGSBodyPartData;

class Actor {
public:
    BGSBodyPartData* GetBodyPartData() const;
};

extern void* BGSBodyPartData_pPlayerBodyPartData;
extern void* TESObjectREFR_pPlayerRefr;
extern void* BGSBodyPartData_pDefaultBodyPartData;

void* TESRace_GetBodyPartData(void* p);

BGSBodyPartData* Actor::GetBodyPartData() const
{
    typedef void* (*VirtFn)(const void*);
    void* g = BGSBodyPartData_pPlayerBodyPartData;
    void* sel = nullptr;
    if (g && (const void*)this == TESObjectREFR_pPlayerRefr) sel = g;
    void* rax = ((VirtFn)(*(void***)this)[145])(this);
    if (sel == nullptr) {
        sel = nullptr;
        if (rax != nullptr) sel = TESRace_GetBodyPartData(rax);
        if (sel == nullptr) sel = BGSBodyPartData_pDefaultBodyPartData;
    }
    return (BGSBodyPartData*)sel;
}
}   // namespace ns_Actor_GetBodyPartData

// @f4 0x140d6fef0
namespace ns_Actor_CollectAllKeywords {
class BGSKeyword;
class TBO_InstanceData;
template <class T> class BSScrapArray;

// src: PC_PDB_2019 TESForm (minimal view)
class TESForm
{
public:
    virtual ~TESForm();
};

class TESRace : public TESForm
{
};

// src: PC_PDB_2019 TESActorBaseData flags seen through TESNPC
enum SEX
{
    MALE = 0,
    FEMALE = 1
};

class TESNPC
{
public:
    // src: PC_PDB_2019 0x1405a2560
    SEX GetSex();
    bool IsOppositeGenderAnims() const { return (uiActorBaseFlags >> 19) & 1; }

    uint8_t pad00[0x70];
    uint32_t uiActorBaseFlags;
};

// src: reasoned view of the object returned by the reference's virtual slot 145
class ActorTemplateData
{
public:
    bool IsFlagSet9() const { return (uiFlags >> 9) & 1; }

    uint8_t pad00[0x1d8];
    uint32_t uiFlags;
};

// src: PC_PDB_2019 AddUnique<BGSKeyword const*, BSScrapArrayAllocator>
unsigned int AddUnique_BGSKeyword_BSScrapArrayAllocator_BGSMod_Container(BSScrapArray<const BGSKeyword*>& arArray, const BGSKeyword* const& arItem);

// src: reasoned helper: adds a keyword to the output once, skipping null entries
inline void AddKeyword(BSScrapArray<const BGSKeyword*>& arOutKeywordA, const BGSKeyword* apKeyword)
{
    if (apKeyword)
        AddUnique_BGSKeyword_BSScrapArrayAllocator_BGSMod_Container(arOutKeywordA, apKeyword);
}

// src: PC_PDB_2019 BGSKeywordForm
class BGSKeywordForm
{
public:
    virtual ~BGSKeywordForm();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual BGSKeyword* GetDefaultKeyword() const;

    // src: PC_PDB_2019 0x1401414d0
    static BGSKeywordForm* GetFormAsKeywordForm(TESForm* apForm);

    void* pad08;
    const BGSKeyword** pKeywordsA;
    uint32_t uiNumKeywords;
};


namespace NPCUtils
{
    // src: PC_PDB_2019 0x1405ae620
    const BGSKeyword* GetFemaleKeyword();
}

// src: PC_PDB_2019 IKeywordFormBase
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
    virtual void CollectAllKeywords(BSScrapArray<const BGSKeyword*>& arOutKeywordA, const TBO_InstanceData* apData) const;
};

// src: PC_PDB_2019 TESObjectREFR bases before IKeywordFormBase (TESForm .. IAnimationGraphManagerHolder)
class TESObjectREFRPrimary
{
public:
    virtual ~TESObjectREFRPrimary();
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
    virtual void Unk02C();
    virtual void Unk02D();
    virtual void Unk02E();
    virtual void Unk02F();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk03A();
    virtual void Unk03B();
    virtual void Unk03C();
    virtual void Unk03D();
    virtual void Unk03E();
    virtual void Unk03F();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk04A();
    virtual void Unk04B();
    virtual void Unk04C();
    virtual void Unk04D();
    virtual void Unk04E();
    virtual void Unk04F();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk05A();
    virtual void Unk05B();
    virtual void Unk05C();
    virtual void Unk05D();
    virtual void Unk05E();
    virtual void Unk05F();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk06A();
    virtual void Unk06B();
    virtual void Unk06C();
    virtual void Unk06D();
    virtual void Unk06E();
    virtual void Unk06F();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk07A();
    virtual void Unk07B();
    virtual void Unk07C();
    virtual void Unk07D();
    virtual void Unk07E();
    virtual void Unk07F();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk08A();
    virtual void Unk08B();
    virtual void Unk08C();
    virtual void Unk08D();
    virtual void Unk08E();
    virtual void Unk08F();
    virtual void Unk090();
    virtual ActorTemplateData* Unk091() const;

    uint8_t pad08[0x48];
};

// src: PC_PDB_2019 TESObjectREFR
class TESObjectREFR : public TESObjectREFRPrimary, public IKeywordFormBase
{
public:
    virtual void CollectAllKeywords(BSScrapArray<const BGSKeyword*>& arOutKeywordA, const TBO_InstanceData* apData) const;

    uint8_t pad58[0x88];
    TESNPC* pObjectReference;
};

// src: PC_PDB_2019 Actor
class Actor : public TESObjectREFR
{
public:
    virtual void CollectAllKeywords(BSScrapArray<const BGSKeyword*>& arOutKeywordA, const TBO_InstanceData* apData) const;

    inline SEX GetAnimationSex() const
    {
        SEX sex = pObjectReference->GetSex();
        if (pObjectReference && pObjectReference->IsOppositeGenderAnims())
            sex = (SEX)(sex == MALE);
        return sex;
    }

    uint8_t padE8[0x330];
    TESRace* pRace;
};

static_assert(offsetof(Actor, pRace) == 0x418, "Actor race offset");

// src: PC_PDB_2019 0x140d6fef0
void Actor::CollectAllKeywords(BSScrapArray<const BGSKeyword*>& arOutKeywordA, const TBO_InstanceData* apData) const
{
    BGSKeywordForm* pkeywordForm = BGSKeywordForm::GetFormAsKeywordForm(pRace);
    if (pkeywordForm) {
        for (uint32_t i = 0; i < pkeywordForm->uiNumKeywords; ++i)
            AddKeyword(arOutKeywordA, pkeywordForm->pKeywordsA[i]);
        if (BGSKeyword* pdefault = pkeywordForm->GetDefaultKeyword())
            AddUnique_BGSKeyword_BSScrapArrayAllocator_BGSMod_Container(arOutKeywordA, (const BGSKeyword*)pdefault);
    }

    ActorTemplateData* ptemplate = Unk091();
    if (!ptemplate || !ptemplate->IsFlagSet9()) {
        if (GetAnimationSex() == FEMALE) {
            const BGSKeyword* pfemaleKeyword = NPCUtils::GetFemaleKeyword();
            AddKeyword(arOutKeywordA, pfemaleKeyword);
        }
    }

    TESObjectREFR::CollectAllKeywords(arOutKeywordA, apData);
}
}   // namespace ns_Actor_CollectAllKeywords

// @f4 0x140d701d0
namespace ns_Actor_FadeSkins {
struct Child
{
    virtual void unk00();
};

struct Parent
{
    uint8_t unk00[0x128];
    Child** children;
    uint8_t unk130[2];
    uint16_t childCount;
};

struct Source
{
    virtual void* unk00();
    virtual void* unk08();
    virtual void* unk10();
    virtual void* unk18();
    virtual Parent* unk20();
    virtual void* unk28();
    virtual void* unk30();
    virtual void* unk38();
    virtual void* unk40();
};

struct Node
{
    virtual void* unk00();
    virtual void* unk08();
    virtual void* unk10();
    virtual void* unk18();
    virtual void* unk20();
    virtual void* unk28();
    virtual void* unk30();
    virtual void* unk38();
    virtual void* unk40();
    virtual void* unk48();
    virtual void* unk50();
    virtual void* unk58();
    virtual void* unk60();
    virtual void* unk68();
    virtual void* unk70();
    virtual void* unk78();
    virtual void* unk80();
    virtual void* unk88();
    virtual void* unk90();
    virtual void* unk98();
};

struct Attach
{
    virtual void* unk00();
    virtual void* unk08();
    virtual void* unk10();
    virtual void* unk18();
    virtual void* unk20();
    virtual void* unk28();
    virtual void* unk30();
    virtual void* unk38();
    virtual void* unk40();
    virtual void* unk48();
    virtual void* unk50();
    virtual void* unk58();
    virtual void* unk60();
    virtual void* unk68();
    virtual void* unk70();
    virtual void* unk78();
    virtual void* unk80();
    virtual void* unk88();
    virtual void* unk90();
    virtual void* unk98();
    virtual void* unka0();
    virtual void* unka8();
    virtual void* unkb0();
    virtual void* unkb8();
    virtual void* unkc0();
    virtual void* unkc8();
    virtual void* unkd0();
    virtual void* unkd8();
    virtual void* unke0();
    virtual void* unke8();
    virtual void* unkf0();
    virtual void* unkf8();
    virtual void* unk100();
    virtual void* unk108();
    virtual void* unk110();
    virtual void* unk118();
    virtual void* unk120();
    virtual void* unk128();
    virtual void* unk130();
    virtual void* unk138();
    virtual void* unk140();
    virtual void* unk148();
    virtual void* unk150();
    virtual void* unk158();
    virtual void* unk160();
    virtual void* unk168();
    virtual void* unk170();
    virtual void* unk178();
    virtual void* unk180();
    virtual void* unk188();
    virtual void* unk190(float amount);
};

void Actor_FadeSkins(void* target, Source* source, float amount)
{
    Node* node = (Node*)source->unk40();
    if (node != nullptr)
    {
        if (node->unk98() == nullptr)
        {
            Attach* attach = *(Attach**)((uint8_t*)node + 0x138);
            if (attach != nullptr)
                attach->unk190(amount);
        }
    }

    Parent* parent = source->unk20();
    if (parent != nullptr)
    {
        for (uint32_t i = 0; i < parent->childCount; i++)
        {
            Child* child = parent->children[i];
            if (child != nullptr)
                Actor_FadeSkins(target, (Source*)child, amount);
        }
    }
}
}   // namespace ns_Actor_FadeSkins

// @f4 0x140d702a0
namespace ns_Actor_GetActorBase {
struct Obj {
    char m_pad_0x0[0xe0];
    void* m_value;
};

void* Actor_GetActorBase(Obj* self) { return self->m_value; }
}   // namespace ns_Actor_GetActorBase

// @f4 0x140d702b0
namespace ns_Actor_FindActorOwner {
// addr: 0x140d702b0
// src: PC_PDB_2019 0x140d702b0
// src: public symbol name, PC_PDB_2019 0x140d702b0

class TESFaction;
class Actor;

// A form in the data handler's form tables.  src: PDB 1.10.155
struct TESForm
{
    void* vftable;                   // 0x00
    const void* sourceFiles;         // 0x08
    unsigned int iFormFlags;         // 0x10
    unsigned int iFormID;            // 0x14
    unsigned short sInGameFormFlags; // 0x18
    unsigned char cFormType;         // 0x1a
};

// An actor base's faction list and base flags.  src: PDB 1.10.155
struct TESActorBaseData
{
    void* vftable;       // 0x00
    int iActorBaseFlags; // 0x08
};

// A non-player character form.  src: PDB 1.10.155
struct TESNPC
{
    char pad000[0x68];
    TESActorBaseData actorData; // 0x68
};

// The engine's dynamic form array: an allocator block and the element count.
template <class T>
struct FormArray
{
    T** begin() { return iSize == 0 ? nullptr : static_cast<T**>(allocator.data); }
    T** end() { return iSize == 0 ? nullptr : static_cast<T**>(allocator.data) + iSize; }

    BSTArrayHeapAllocator allocator; // 0x00
    unsigned int iSize;              // 0x10
};

// The form table owner.  src: PDB 1.10.155
struct TESDataHandler
{
    char pad000[0x68];
    FormArray<TESForm> pFormArrayA[159]; // 0x68
};

extern "C" TESDataHandler* BSTSingletonSDMBase_pinstanceS_17;

// src: PDB 1.10.155
extern "C" bool TESActorBaseData_IsInFaction(TESActorBaseData* actorData, TESFaction* faction);
// src: PDB 1.10.155
extern "C" Actor* TESNPC_GetUniqueActor(TESNPC* npc);

class Actor
{
public:
    // FindActorOwner(TESFaction*)
    static Actor* Actor_FindActorOwner(TESFaction* apFaction);
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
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
    virtual bool IsInFaction(TESFaction* apFaction);
};

// Checked downcast of a form to the actor base type.
template <class T>
inline T* FormCast(TESForm* apForm)
{
    return apForm->cFormType == 45 ? reinterpret_cast<T*>(apForm) : nullptr;
}

// A form table iterator compared against a raw end pointer.
struct FormIter
{
    TESForm** p;
    TESForm* operator*() const { return *p; }
    FormIter& operator++() { ++p; return *this; }
    bool operator!=(const FormIter& r) const { return p != r.p; }
    bool operator!=(TESForm** r) const { return p != r; }
};

inline FormIter IterBegin(FormArray<TESForm>& a) { FormIter i = { a.begin() }; return i; }
inline FormIter IterEnd(FormArray<TESForm>& a) { FormIter i = { a.end() }; return i; }

// Finds the unique actor whose own faction list holds the faction.
Actor* Actor::Actor_FindActorOwner(TESFaction* apFaction)
{
    TESNPC* pFallback = nullptr;
    Actor* pActor = nullptr;
    FormArray<TESForm>& kArray = BSTSingletonSDMBase_pinstanceS_17->pFormArrayA[45];
    FormIter kIter = IterBegin(kArray);
    TESForm** pEnd = kArray.end();
    for (; kIter != pEnd; ++kIter)
    {
        TESForm* pForm = *kIter;
        TESNPC* pNPC = pForm ? FormCast<TESNPC>(pForm) : nullptr;
        if (pNPC == nullptr || ((unsigned char)((unsigned int)pNPC->actorData.iActorBaseFlags >> 5) & 1) == 0)
            continue;
        if (pFallback == nullptr && TESActorBaseData_IsInFaction(&pNPC->actorData, apFaction))
            pFallback = pNPC;
        pActor = TESNPC_GetUniqueActor(pNPC);
        if (pActor != nullptr && pActor->IsInFaction(apFaction))
            break;
        pActor = nullptr;
    }
    return pActor;
}
}   // namespace ns_Actor_FindActorOwner

// @f4 0x140d70540
namespace ns_Actor_OffsetLocationByWaterLevel {
// addr: 0x140d70540
// src: reasoned from PC_PDB_2019 0x140d70540

struct NiPoint3_140d70540
{
    float x;
    float y;
    float z;
};

struct TESObjectCELL
{
    char pad00[0x40];
    unsigned short cellFlags;

    bool HasWater() const
    {
        return ((cellFlags >> 1) & 1) != 0;
    }
};

struct Actor_140d70540;

float TESObjectREFR_GetRelevantWaterHeight(const Actor_140d70540* self);
float Actor_GetHeight(const Actor_140d70540* self);

struct Actor_140d70540
{
    char pad00[0xb8];
    TESObjectCELL* parentCell;
    char padC0[0x10];
    NiPoint3_140d70540 data_location;

    void Actor_OffsetLocationByWaterLevel(NiPoint3_140d70540& arLocation) const;
};

// Actor::OffsetLocationByWaterLevel
void Actor_140d70540::Actor_OffsetLocationByWaterLevel(NiPoint3_140d70540& arLocation) const
{
    arLocation = data_location;
    if (parentCell && parentCell->HasWater()) {
        const float fWaterHeight = TESObjectREFR_GetRelevantWaterHeight(this) - 5.0f;
        const float fZ = Actor_GetHeight(this) * 0.75f + arLocation.z;
        if (!(fZ >= fWaterHeight)) {
            arLocation.z = fZ;
        } else {
            arLocation.z = fWaterHeight;
        }
    }
}
}   // namespace ns_Actor_OffsetLocationByWaterLevel

// @f4 0x140d705e0
namespace ns_Actor_GetActorTransform {
void Actor_GetActorRotation(char*, void*);
void NiMatrix3_FromEulerAnglesZXY(char*, float, float, float);
float TESObjectREFR_GetScale(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
float Actor_GetActorTransform(char* arg0, char* arg1)
{
    struct Local20 {
        float f0;
        float f4;
        float f8;
    };
    Local20 out1;
    Actor_GetActorRotation(arg0, &out1);
    float value2 = out1.f4;
    float value3 = out1.f0;
    float value4 = out1.f8;
    NiMatrix3_FromEulerAnglesZXY(arg1, value4, value3, value2);
    uint32_t value6 = *reinterpret_cast<uint32_t*>((arg0 + 0xD0));
    *reinterpret_cast<uint32_t*>((arg1 + 0x30)) = value6;
    uint32_t value7 = *reinterpret_cast<uint32_t*>((arg0 + 0xD4));
    *reinterpret_cast<uint32_t*>((arg1 + 0x34)) = value7;
    uint32_t value8 = *reinterpret_cast<uint32_t*>((arg0 + 0xD8));
    *reinterpret_cast<uint32_t*>((arg1 + 0x38)) = value8;
    float result9 = TESObjectREFR_GetScale(arg0);
    *reinterpret_cast<float*>((arg1 + 0x3C)) = result9;
    return result9;
}
}   // namespace ns_Actor_GetActorTransform

// @f4 0x140d70650
namespace ns_Actor_GetActorRotation {
// src: PC_PDB_2019 (bhkCharacterController: its pitch at 0x334 and roll at 0x338; member names assumed)
class bhkCharacterController
{
public:
    char cData[0x334];
    float fPitchAngle;   // 0x334
    float fRollAngle;    // 0x338
};

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    bhkCharacterController* GetCharController();
};

// src: PC_PDB_2019 (TESRace: the race flags at 0x1a0; bit 9 keeps the reference's own pitch and roll, name assumed)
class TESRace
{
public:
    bool AllowPitchRoll() const { return (uiFlags >> 9) & 1; }

    char cData[0x1a0];
    unsigned int uiFlags;   // 0x1a0
};

// src: PC_PDB_2019 (TESObjectREFR: the heading in vtable slot 199, the rotation at 0xc0)
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual void unresolved_vfunc_1();   // slot 1 (+0x8)
    virtual void unresolved_vfunc_2();   // slot 2 (+0x10)
    virtual void unresolved_vfunc_3();   // slot 3 (+0x18)
    virtual void unresolved_vfunc_4();   // slot 4 (+0x20)
    virtual void unresolved_vfunc_5();   // slot 5 (+0x28)
    virtual void unresolved_vfunc_6();   // slot 6 (+0x30)
    virtual void unresolved_vfunc_7();   // slot 7 (+0x38)
    virtual void unresolved_vfunc_8();   // slot 8 (+0x40)
    virtual void unresolved_vfunc_9();   // slot 9 (+0x48)
    virtual void unresolved_vfunc_10();   // slot 10 (+0x50)
    virtual void unresolved_vfunc_11();   // slot 11 (+0x58)
    virtual void unresolved_vfunc_12();   // slot 12 (+0x60)
    virtual void unresolved_vfunc_13();   // slot 13 (+0x68)
    virtual void unresolved_vfunc_14();   // slot 14 (+0x70)
    virtual void unresolved_vfunc_15();   // slot 15 (+0x78)
    virtual void unresolved_vfunc_16();   // slot 16 (+0x80)
    virtual void unresolved_vfunc_17();   // slot 17 (+0x88)
    virtual void unresolved_vfunc_18();   // slot 18 (+0x90)
    virtual void unresolved_vfunc_19();   // slot 19 (+0x98)
    virtual void unresolved_vfunc_20();   // slot 20 (+0xa0)
    virtual void unresolved_vfunc_21();   // slot 21 (+0xa8)
    virtual void unresolved_vfunc_22();   // slot 22 (+0xb0)
    virtual void unresolved_vfunc_23();   // slot 23 (+0xb8)
    virtual void unresolved_vfunc_24();   // slot 24 (+0xc0)
    virtual void unresolved_vfunc_25();   // slot 25 (+0xc8)
    virtual void unresolved_vfunc_26();   // slot 26 (+0xd0)
    virtual void unresolved_vfunc_27();   // slot 27 (+0xd8)
    virtual void unresolved_vfunc_28();   // slot 28 (+0xe0)
    virtual void unresolved_vfunc_29();   // slot 29 (+0xe8)
    virtual void unresolved_vfunc_30();   // slot 30 (+0xf0)
    virtual void unresolved_vfunc_31();   // slot 31 (+0xf8)
    virtual void unresolved_vfunc_32();   // slot 32 (+0x100)
    virtual void unresolved_vfunc_33();   // slot 33 (+0x108)
    virtual void unresolved_vfunc_34();   // slot 34 (+0x110)
    virtual void unresolved_vfunc_35();   // slot 35 (+0x118)
    virtual void unresolved_vfunc_36();   // slot 36 (+0x120)
    virtual void unresolved_vfunc_37();   // slot 37 (+0x128)
    virtual void unresolved_vfunc_38();   // slot 38 (+0x130)
    virtual void unresolved_vfunc_39();   // slot 39 (+0x138)
    virtual void unresolved_vfunc_40();   // slot 40 (+0x140)
    virtual void unresolved_vfunc_41();   // slot 41 (+0x148)
    virtual void unresolved_vfunc_42();   // slot 42 (+0x150)
    virtual void unresolved_vfunc_43();   // slot 43 (+0x158)
    virtual void unresolved_vfunc_44();   // slot 44 (+0x160)
    virtual void unresolved_vfunc_45();   // slot 45 (+0x168)
    virtual void unresolved_vfunc_46();   // slot 46 (+0x170)
    virtual void unresolved_vfunc_47();   // slot 47 (+0x178)
    virtual void unresolved_vfunc_48();   // slot 48 (+0x180)
    virtual void unresolved_vfunc_49();   // slot 49 (+0x188)
    virtual void unresolved_vfunc_50();   // slot 50 (+0x190)
    virtual void unresolved_vfunc_51();   // slot 51 (+0x198)
    virtual void unresolved_vfunc_52();   // slot 52 (+0x1a0)
    virtual void unresolved_vfunc_53();   // slot 53 (+0x1a8)
    virtual void unresolved_vfunc_54();   // slot 54 (+0x1b0)
    virtual void unresolved_vfunc_55();   // slot 55 (+0x1b8)
    virtual void unresolved_vfunc_56();   // slot 56 (+0x1c0)
    virtual void unresolved_vfunc_57();   // slot 57 (+0x1c8)
    virtual void unresolved_vfunc_58();   // slot 58 (+0x1d0)
    virtual void unresolved_vfunc_59();   // slot 59 (+0x1d8)
    virtual void unresolved_vfunc_60();   // slot 60 (+0x1e0)
    virtual void unresolved_vfunc_61();   // slot 61 (+0x1e8)
    virtual void unresolved_vfunc_62();   // slot 62 (+0x1f0)
    virtual void unresolved_vfunc_63();   // slot 63 (+0x1f8)
    virtual void unresolved_vfunc_64();   // slot 64 (+0x200)
    virtual void unresolved_vfunc_65();   // slot 65 (+0x208)
    virtual void unresolved_vfunc_66();   // slot 66 (+0x210)
    virtual void unresolved_vfunc_67();   // slot 67 (+0x218)
    virtual void unresolved_vfunc_68();   // slot 68 (+0x220)
    virtual void unresolved_vfunc_69();   // slot 69 (+0x228)
    virtual void unresolved_vfunc_70();   // slot 70 (+0x230)
    virtual void unresolved_vfunc_71();   // slot 71 (+0x238)
    virtual void unresolved_vfunc_72();   // slot 72 (+0x240)
    virtual void unresolved_vfunc_73();   // slot 73 (+0x248)
    virtual void unresolved_vfunc_74();   // slot 74 (+0x250)
    virtual void unresolved_vfunc_75();   // slot 75 (+0x258)
    virtual void unresolved_vfunc_76();   // slot 76 (+0x260)
    virtual void unresolved_vfunc_77();   // slot 77 (+0x268)
    virtual void unresolved_vfunc_78();   // slot 78 (+0x270)
    virtual void unresolved_vfunc_79();   // slot 79 (+0x278)
    virtual void unresolved_vfunc_80();   // slot 80 (+0x280)
    virtual void unresolved_vfunc_81();   // slot 81 (+0x288)
    virtual void unresolved_vfunc_82();   // slot 82 (+0x290)
    virtual void unresolved_vfunc_83();   // slot 83 (+0x298)
    virtual void unresolved_vfunc_84();   // slot 84 (+0x2a0)
    virtual void unresolved_vfunc_85();   // slot 85 (+0x2a8)
    virtual void unresolved_vfunc_86();   // slot 86 (+0x2b0)
    virtual void unresolved_vfunc_87();   // slot 87 (+0x2b8)
    virtual void unresolved_vfunc_88();   // slot 88 (+0x2c0)
    virtual void unresolved_vfunc_89();   // slot 89 (+0x2c8)
    virtual void unresolved_vfunc_90();   // slot 90 (+0x2d0)
    virtual void unresolved_vfunc_91();   // slot 91 (+0x2d8)
    virtual void unresolved_vfunc_92();   // slot 92 (+0x2e0)
    virtual void unresolved_vfunc_93();   // slot 93 (+0x2e8)
    virtual void unresolved_vfunc_94();   // slot 94 (+0x2f0)
    virtual void unresolved_vfunc_95();   // slot 95 (+0x2f8)
    virtual void unresolved_vfunc_96();   // slot 96 (+0x300)
    virtual void unresolved_vfunc_97();   // slot 97 (+0x308)
    virtual void unresolved_vfunc_98();   // slot 98 (+0x310)
    virtual void unresolved_vfunc_99();   // slot 99 (+0x318)
    virtual void unresolved_vfunc_100();   // slot 100 (+0x320)
    virtual void unresolved_vfunc_101();   // slot 101 (+0x328)
    virtual void unresolved_vfunc_102();   // slot 102 (+0x330)
    virtual void unresolved_vfunc_103();   // slot 103 (+0x338)
    virtual void unresolved_vfunc_104();   // slot 104 (+0x340)
    virtual void unresolved_vfunc_105();   // slot 105 (+0x348)
    virtual void unresolved_vfunc_106();   // slot 106 (+0x350)
    virtual void unresolved_vfunc_107();   // slot 107 (+0x358)
    virtual void unresolved_vfunc_108();   // slot 108 (+0x360)
    virtual void unresolved_vfunc_109();   // slot 109 (+0x368)
    virtual void unresolved_vfunc_110();   // slot 110 (+0x370)
    virtual void unresolved_vfunc_111();   // slot 111 (+0x378)
    virtual void unresolved_vfunc_112();   // slot 112 (+0x380)
    virtual void unresolved_vfunc_113();   // slot 113 (+0x388)
    virtual void unresolved_vfunc_114();   // slot 114 (+0x390)
    virtual void unresolved_vfunc_115();   // slot 115 (+0x398)
    virtual void unresolved_vfunc_116();   // slot 116 (+0x3a0)
    virtual void unresolved_vfunc_117();   // slot 117 (+0x3a8)
    virtual void unresolved_vfunc_118();   // slot 118 (+0x3b0)
    virtual void unresolved_vfunc_119();   // slot 119 (+0x3b8)
    virtual void unresolved_vfunc_120();   // slot 120 (+0x3c0)
    virtual void unresolved_vfunc_121();   // slot 121 (+0x3c8)
    virtual void unresolved_vfunc_122();   // slot 122 (+0x3d0)
    virtual void unresolved_vfunc_123();   // slot 123 (+0x3d8)
    virtual void unresolved_vfunc_124();   // slot 124 (+0x3e0)
    virtual void unresolved_vfunc_125();   // slot 125 (+0x3e8)
    virtual void unresolved_vfunc_126();   // slot 126 (+0x3f0)
    virtual void unresolved_vfunc_127();   // slot 127 (+0x3f8)
    virtual void unresolved_vfunc_128();   // slot 128 (+0x400)
    virtual void unresolved_vfunc_129();   // slot 129 (+0x408)
    virtual void unresolved_vfunc_130();   // slot 130 (+0x410)
    virtual void unresolved_vfunc_131();   // slot 131 (+0x418)
    virtual void unresolved_vfunc_132();   // slot 132 (+0x420)
    virtual void unresolved_vfunc_133();   // slot 133 (+0x428)
    virtual void unresolved_vfunc_134();   // slot 134 (+0x430)
    virtual void unresolved_vfunc_135();   // slot 135 (+0x438)
    virtual void unresolved_vfunc_136();   // slot 136 (+0x440)
    virtual void unresolved_vfunc_137();   // slot 137 (+0x448)
    virtual void unresolved_vfunc_138();   // slot 138 (+0x450)
    virtual void unresolved_vfunc_139();   // slot 139 (+0x458)
    virtual void unresolved_vfunc_140();   // slot 140 (+0x460)
    virtual void unresolved_vfunc_141();   // slot 141 (+0x468)
    virtual void unresolved_vfunc_142();   // slot 142 (+0x470)
    virtual void unresolved_vfunc_143();   // slot 143 (+0x478)
    virtual void unresolved_vfunc_144();   // slot 144 (+0x480)
    virtual void unresolved_vfunc_145();   // slot 145 (+0x488)
    virtual void unresolved_vfunc_146();   // slot 146 (+0x490)
    virtual void unresolved_vfunc_147();   // slot 147 (+0x498)
    virtual void unresolved_vfunc_148();   // slot 148 (+0x4a0)
    virtual void unresolved_vfunc_149();   // slot 149 (+0x4a8)
    virtual void unresolved_vfunc_150();   // slot 150 (+0x4b0)
    virtual void unresolved_vfunc_151();   // slot 151 (+0x4b8)
    virtual void unresolved_vfunc_152();   // slot 152 (+0x4c0)
    virtual void unresolved_vfunc_153();   // slot 153 (+0x4c8)
    virtual void unresolved_vfunc_154();   // slot 154 (+0x4d0)
    virtual void unresolved_vfunc_155();   // slot 155 (+0x4d8)
    virtual void unresolved_vfunc_156();   // slot 156 (+0x4e0)
    virtual void unresolved_vfunc_157();   // slot 157 (+0x4e8)
    virtual void unresolved_vfunc_158();   // slot 158 (+0x4f0)
    virtual void unresolved_vfunc_159();   // slot 159 (+0x4f8)
    virtual void unresolved_vfunc_160();   // slot 160 (+0x500)
    virtual void unresolved_vfunc_161();   // slot 161 (+0x508)
    virtual void unresolved_vfunc_162();   // slot 162 (+0x510)
    virtual void unresolved_vfunc_163();   // slot 163 (+0x518)
    virtual void unresolved_vfunc_164();   // slot 164 (+0x520)
    virtual void unresolved_vfunc_165();   // slot 165 (+0x528)
    virtual void unresolved_vfunc_166();   // slot 166 (+0x530)
    virtual void unresolved_vfunc_167();   // slot 167 (+0x538)
    virtual void unresolved_vfunc_168();   // slot 168 (+0x540)
    virtual void unresolved_vfunc_169();   // slot 169 (+0x548)
    virtual void unresolved_vfunc_170();   // slot 170 (+0x550)
    virtual void unresolved_vfunc_171();   // slot 171 (+0x558)
    virtual void unresolved_vfunc_172();   // slot 172 (+0x560)
    virtual void unresolved_vfunc_173();   // slot 173 (+0x568)
    virtual void unresolved_vfunc_174();   // slot 174 (+0x570)
    virtual void unresolved_vfunc_175();   // slot 175 (+0x578)
    virtual void unresolved_vfunc_176();   // slot 176 (+0x580)
    virtual void unresolved_vfunc_177();   // slot 177 (+0x588)
    virtual void unresolved_vfunc_178();   // slot 178 (+0x590)
    virtual void unresolved_vfunc_179();   // slot 179 (+0x598)
    virtual void unresolved_vfunc_180();   // slot 180 (+0x5a0)
    virtual void unresolved_vfunc_181();   // slot 181 (+0x5a8)
    virtual void unresolved_vfunc_182();   // slot 182 (+0x5b0)
    virtual void unresolved_vfunc_183();   // slot 183 (+0x5b8)
    virtual void unresolved_vfunc_184();   // slot 184 (+0x5c0)
    virtual void unresolved_vfunc_185();   // slot 185 (+0x5c8)
    virtual void unresolved_vfunc_186();   // slot 186 (+0x5d0)
    virtual void unresolved_vfunc_187();   // slot 187 (+0x5d8)
    virtual void unresolved_vfunc_188();   // slot 188 (+0x5e0)
    virtual void unresolved_vfunc_189();   // slot 189 (+0x5e8)
    virtual void unresolved_vfunc_190();   // slot 190 (+0x5f0)
    virtual void unresolved_vfunc_191();   // slot 191 (+0x5f8)
    virtual void unresolved_vfunc_192();   // slot 192 (+0x600)
    virtual void unresolved_vfunc_193();   // slot 193 (+0x608)
    virtual void unresolved_vfunc_194();   // slot 194 (+0x610)
    virtual void unresolved_vfunc_195();   // slot 195 (+0x618)
    virtual void unresolved_vfunc_196();   // slot 196 (+0x620)
    virtual void unresolved_vfunc_197();   // slot 197 (+0x628)
    virtual void unresolved_vfunc_198();   // slot 198 (+0x630)
    virtual float GetHeadingAngle() const;   // slot 199 (+0x638) (name assumed)

    bool GetEditorDead() const;

    char cData[0xc0 - 8];
    NiPoint3 kAngle;   // 0xc0
};

// src: PC_PDB_2019 (Actor: the actor state's flags at 0x130 (bits 14-16: the life state), the process at 0x300, the
// race at 0x418)
class Actor : public TESObjectREFR
{
public:
    NiPoint3& GetActorRotation(NiPoint3& arRotation) const;
    bool GetRaceAllowsPitchRoll() const { return pRace ? pRace->AllowPitchRoll() : false; }

    char cActorData[0x130 - 0xd0];
    unsigned int uiStateLow : 14;     // 0x130
    unsigned int uiLifeState : 3;     // 0x130 bits 14-16
    unsigned int uiStateHigh : 15;
    char cActorData2[0x300 - 0x134];
    AIProcess* pCurrentProcess;       // 0x300
    char cActorData3[0x418 - 0x308];
    TESRace* pRace;                   // 0x418
};

extern Actor* TESObjectREFR_pPlayerRefr;   // the player

// The actor's rotation: the heading, plus the character controller's pitch and roll where they apply.
// src: PC_PDB_2019 0x140d70650
NiPoint3& Actor::GetActorRotation(NiPoint3& arRotation) const
{
    bhkCharacterController* pController = pCurrentProcess ? pCurrentProcess->GetCharController() : 0;
    if (!GetEditorDead())
    {
        arRotation.z = GetHeadingAngle();
        float fPitch;
        if (pController && this == TESObjectREFR_pPlayerRefr)
            fPitch = pController->fPitchAngle;
        else
        {
            bhkCharacterController* pCurrentController = pCurrentProcess ? pCurrentProcess->GetCharController() : 0;
            fPitch = ((pCurrentController && (uiLifeState == 0 || uiLifeState == 5) && !GetRaceAllowsPitchRoll())
                ? pCurrentController->fPitchAngle : 0.0f) + kAngle.x;
        }
        arRotation.x = fPitch;
        float fRoll = 0.0f;
        if (GetRaceAllowsPitchRoll())
            fRoll = kAngle.y;
        else if (pController)
            fRoll = pController->fRollAngle;
        arRotation.y = fRoll;
    }
    else
        arRotation = kAngle;
    return arRotation;
}
}   // namespace ns_Actor_GetActorRotation

// @f4 0x140d707c0
namespace ns_Actor_GetActorOrientation_NiMatrix3 {
struct Localm18;
struct Result0;

struct Localm18
{
	char pad00[0x10];
};

struct Result0
{
	float f0;
	float f4;
	float f8;
};

Result0* Actor_GetActorRotation(unsigned __int64, void*);
void NiMatrix3_FromEulerAnglesZXY(unsigned __int64, float, float, float);

unsigned __int64 Actor_GetActorOrientation_NiMatrix3(unsigned __int64 auiArg0, unsigned __int64 auiArg1)
{
	Localm18 kLocalm18;
	Result0* r0 = Actor_GetActorRotation(auiArg0, &kLocalm18);
	NiMatrix3_FromEulerAnglesZXY(auiArg1, r0->f8, r0->f0, r0->f4);
	return auiArg1;
}
}   // namespace ns_Actor_GetActorOrientation_NiMatrix3

// @f4 0x140d70800
namespace ns_Actor_GetActorOrientation_NiPoint3_NiMatrix3 {
void NiMatrix3_FromEulerAnglesZXY(char*, float, float, float);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* Actor_GetActorOrientation_NiPoint3_NiMatrix3(char* arg0, char* arg1)
{
    float value1 = *reinterpret_cast<float*>((arg0 + 0x4));
    float value2 = *reinterpret_cast<float*>(arg0);
    float value3 = *reinterpret_cast<float*>((arg0 + 0x8));
    NiMatrix3_FromEulerAnglesZXY(arg1, value3, value2, value1);
    return arg1;
}
}   // namespace ns_Actor_GetActorOrientation_NiPoint3_NiMatrix3

// @f4 0x140d709c0
namespace ns_Actor_PlayPickUpSound {
struct NiAVObject;

struct BSISoundDescriptor
{
    void* vtable;
};

struct BGSSoundDescriptorForm
{
    uint8_t unk00[0x20];
    BSISoundDescriptor descriptor;
};

struct TESForm
{
    void* vtable;
    uint8_t unk08[0x12];
    uint8_t formType;
    uint8_t unk1B[0x1a5];
    BGSSoundDescriptorForm* useSound;
};

BGSSoundDescriptorForm* BGSPickupPutdownSounds_GetPickupSound(TESForm* form, bool fallback);
BGSSoundDescriptorForm* BGSPickupPutdownSounds_GetPutdownSound(TESForm* form, bool fallback);

struct BSSoundHandle
{
    uint32_t soundID;
    bool assumeSuccess;
    uint8_t state;

    BSSoundHandle() : soundID(0xFFFFFFFF), assumeSuccess(false), state(0) {}
    bool SetObjectToFollow(NiAVObject* object);
    bool Play();
};

struct BSAudioManager
{
    float GetListenerDistance(const NiPoint3& position);
    bool GetSoundHandle(BSSoundHandle& handle, BSISoundDescriptor* descriptor, float value, uint32_t flags, void* extra);
};

BSAudioManager* BSAudioManager_QInstance();

class Actor
{
public:
    virtual ~Actor();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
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
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual void Unk104();
    virtual void Unk105();
    virtual void Unk106();
    virtual void Unk107();
    virtual void Unk108();
    virtual void Unk109();
    virtual void Unk110();
    virtual void Unk111();
    virtual void Unk112();
    virtual void Unk113();
    virtual void Unk114();
    virtual void Unk115();
    virtual void Unk116();
    virtual void Unk117();
    virtual void Unk118();
    virtual void Unk119();
    virtual void Unk120();
    virtual void Unk121();
    virtual void Unk122();
    virtual void Unk123();
    virtual void Unk124();
    virtual void Unk125();
    virtual void Unk126();
    virtual void Unk127();
    virtual void Unk128();
    virtual void Unk129();
    virtual void Unk130();
    virtual void Unk131();
    virtual void Unk132();
    virtual void Unk133();
    virtual void Unk134();
    virtual void Unk135();
    virtual void Unk136();
    virtual void Unk137();
    virtual void Unk138();
    virtual void Unk139();
    virtual NiAVObject* Unk140();

    uint8_t unk08[0xc8];
    NiPoint3 position;

    void PlayPickUpSound(TESForm* form, bool pickUp, bool use);
};

void Actor::PlayPickUpSound(TESForm* form, bool pickUp, bool use)
{
    if (!form)
        return;
    BGSSoundDescriptorForm* sound;
    if (use && form->formType == 0x30)
        sound = form->useSound;
    else
        sound = pickUp ? BGSPickupPutdownSounds_GetPickupSound(form, true) : BGSPickupPutdownSounds_GetPutdownSound(form, true);
    if (sound)
    {
        BSSoundHandle handle;
        float value = BSAudioManager_QInstance()->GetListenerDistance(position);
        BSAudioManager_QInstance()->GetSoundHandle(handle, &sound->descriptor, value, 0x10, 0);
        handle.SetObjectToFollow(Unk140());
        handle.Play();
    }
}
}   // namespace ns_Actor_PlayPickUpSound

// @f4 0x140d70ab0
namespace ns_Actor_GetPickUpSound {
struct Actor
{
    uint8_t unk00[0x1a];
    uint8_t unk1a;
    uint8_t unk1b[0x1c0 - 0x1b];
    void* unk1c0;
};

void* BGSPickupPutdownSounds_GetPutdownSound(void* actor, uint8_t flag);
void* BGSPickupPutdownSounds_GetPickupSound(void* actor, uint8_t flag);

void* Actor_GetPickUpSound(void* unused, Actor* actor, uint8_t arg3, uint8_t arg4)
{
    if (actor != 0)
    {
        if (arg4 && actor->unk1a == 0x30)
            return actor->unk1c0;

        if (arg3)
            return BGSPickupPutdownSounds_GetPickupSound(actor, 1);

        return BGSPickupPutdownSounds_GetPutdownSound(actor, 1);
    }

    return 0;
}
}   // namespace ns_Actor_GetPickUpSound

// @f4 0x140d70af0
namespace ns_Actor_AddDeathItems {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// Sets the thread's memory context for as long as it lives.
class ScopedMemoryContext
{
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPreviousContext(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~ScopedMemoryContext() { etMemContextS_2 = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

class BGSRefAlias;
class TESLevItem;
class Actor;

namespace TESObjectREFRDef
{
    // src: PC_PDB_2019 (TESObjectREFRDef::IAliasFunctor)
    class IAliasFunctor
    {
    public:
        virtual BSContainer::ForEachResult operator()(const BGSRefAlias& arAlias) = 0;
    };
}

// src: PC_PDB_2019 (ExtraDataList::ForEachAliasInExtraInstanceArray)
class ExtraDataList
{
public:
    void ForEachAliasInExtraInstanceArray(TESObjectREFRDef::IAliasFunctor& arFunctor) const throw();
};

// src: reasoned (the base object's death item at 0x88)
class TESActorBase
{
public:
    char cData[0x88];
    TESLevItem* pDeathItem;   // 0x88

    TESLevItem* GetDeathItem() const { return pDeathItem; }
};

// src: PC_PDB_2019 (TESObjectREFR: its base object at 0xe0, its extra data at 0x100)
class TESObjectREFR
{
public:
    void InitScripts() throw();

    char cData[0xe0];
    TESActorBase* pObjectReference;   // 0xe0
    char cDataE8[0x100 - 0xe8];
    ExtraDataList* pExtraList;        // 0x100
};

class Actor : public TESObjectREFR
{
public:
    void AddDeathItems();
};

namespace
{
    // src: PC_PDB_2019 ((anonymous)::AddLevItemToActor)
    bool AddLevItemToActor(TESLevItem* apLevItem, Actor& arActor) throw();

    // Adds the death items of each alias the actor is in.
    // src: PC_PDB_2019 ((anonymous)::DeathItemAdder)
    class DeathItemAdder : public TESObjectREFRDef::IAliasFunctor
    {
    public:
        explicit DeathItemAdder(Actor& arActor) : rActor(arActor), bAdded(false) {}
        virtual BSContainer::ForEachResult operator()(const BGSRefAlias& arAlias);

        Actor& rActor;   // 0x08
        bool bAdded;     // 0x10
    };
}

// Adds the actor's death items (its own, then those of its aliases) and starts its scripts when any were added.
// src: PC_PDB_2019 0x140d70af0
void Actor::AddDeathItems()
{
    ScopedMemoryContext kContext(0x65);
    const bool bAdded = AddLevItemToActor(pObjectReference->GetDeathItem(), *this);
    DeathItemAdder kAdder(*this);
    pExtraList->ForEachAliasInExtraInstanceArray(kAdder);
    if (bAdded | kAdder.bAdded)
        InitScripts();
}
}   // namespace ns_Actor_AddDeathItems

// @f4 0x140d71160
namespace ns_Actor_ForceGreetPlayer {
class Object;
struct Arg1;

class Object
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
	virtual void V97(unsigned int);
	char pad08[0x2c8];
	unsigned int u2d0;
	char pad2d4[0x2c];
	unsigned __int64 u300;
};

struct Arg1
{
	char pad00[0x20];
	unsigned __int64 u20;
};

extern unsigned char bBackgroundLoadLipFiles_uValue_str;
void AIProcess_ProcessGreet_Actor_TESTopic_TESTopicInfo_bool_bool_bool_bool(unsigned __int64, Object*, unsigned __int64, Arg1*, unsigned char, unsigned char, unsigned char, unsigned char);
unsigned __int64 AIProcess_SetGreetingTimer(unsigned __int64, float);

void Actor_ForceGreetPlayer(Object* apThis, Arg1* apArg1)
{
	if (apArg1)
	{
	apThis->V97(0);
	unsigned __int64 v0 = apArg1->u20;
	AIProcess_ProcessGreet_Actor_TESTopic_TESTopicInfo_bool_bool_bool_bool(apThis->u300, apThis, v0, apArg1, 0, 0, (unsigned char)bBackgroundLoadLipFiles_uValue_str, 0);
	}
	unsigned __int64 r2 = AIProcess_SetGreetingTimer(apThis->u300, 3.0f);
	unsigned __int64 v1 = r2;
	apThis->u2d0 = apThis->u2d0 | 0x1000;
}
}   // namespace ns_Actor_ForceGreetPlayer

// @f4 0x140d711e0
namespace ns_Actor_GetForceGreetTopic {
typedef uint64_t vfunc_t(...);

class AIProcess;
class Actor;
class ActorPackage;
class ActorPackageData;
class BGSDialogueBranch;
class BGSKeyword;
class BGSStoryTeller;
class BGSTopicSubtypeUnion;
enum DIALOGUE_SUBTYPE {};
enum DIALOGUE_TYPE {};
class ExtraDataList;
class TESObjectREFR;
class TESPackage;
class TESTopic;
class TESTopicInfo;
class AIProcess {
public:
    ActorPackage * GetActorPackageThatIsRunning();
};
class Actor {
public:
    TESTopicInfo * GetForceGreetTopic();
    TESPackage * GetCurrentEditorPackage();
};
class BGSStoryTeller {
public:
    TESTopicInfo * GetRunningQuestTopicInfo(DIALOGUE_TYPE, DIALOGUE_SUBTYPE, TESObjectREFR *, TESObjectREFR *, TESTopic *, BGSDialogueBranch *, BGSKeyword *);
};
class BGSTopicSubtypeUnion {
public:
    TESTopicInfo * GetTopicInfo(TESObjectREFR *, TESObjectREFR *, bool &) const;
};
class ExtraDataList {
public:
    ActorPackageData * GetActorPackageData();
};

extern uint8_t * BSTSingletonSDMBase_pinstanceS_19;
extern uint8_t * pPlayer_2;

uint8_t * TESTopic_GetMatchingInfo_TESTopic(uint8_t *, bool *, uint8_t *, uint8_t *, bool, uint8_t *, uint8_t *, uint8_t *);
int64_t TESPackage_GetDialogueTopic(uint8_t *);

// src: PC_PDB_2019 0x140d711e0
TESTopicInfo * Actor::GetForceGreetTopic()
{
    uint8_t *self = (uint8_t *)this;
    uint8_t *v1;
    uint8_t *v2;
    int64_t *v3;
    uint8_t *this_00;
    uint8_t *v4;
    uint8_t *v5;
    int64_t v6;
    uint8_t *this_01;
    uint8_t *v7;
    bool home_8;

    if (*(uint8_t **)(self + 0x300) != (uint8_t *)0x0) {
        v1 = ((uint8_t *)(((AIProcess *)(*(uint8_t **)(self + 0x300)))->GetActorPackageThatIsRunning()));
        if (v1 != (uint8_t *)0x0) {
            v7 = *(uint8_t **)(v1 + 0x10);
        }
        else {
            v7 = (uint8_t *)0x0;
        }
        v2 = ((uint8_t *)(((ExtraDataList *)(*(uint8_t **)(self + 0x100)))->GetActorPackageData()));
        if (v2 != (uint8_t *)0x0) {
            v7 = v2;
        }
        if (((v7 != (uint8_t *)0x0) && (v3 = (int64_t *)(*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)v7 + 0x10)))(v7), v3 != (int64_t *)0x0)) && (this_00 = (uint8_t *)(*(vfunc_t *)(*(vfunc_t **)(*v3 + 0x18)))(v3), this_00 != (uint8_t *)0x0)) {
            home_8 = false;
            v4 = ((uint8_t *)(((BGSTopicSubtypeUnion *)(this_00))->GetTopicInfo((TESObjectREFR *)((uint8_t *)self), (TESObjectREFR *)(pPlayer_2), *(bool *)(&home_8))));
            if (v4 != (uint8_t *)0x0) {
                return (TESTopicInfo *)(v4);
            }
        }
    }
    v5 = ((uint8_t *)(((Actor *)(self))->GetCurrentEditorPackage()));
    if ((v5 != (uint8_t *)0x0) && (v6 = TESPackage_GetDialogueTopic(v5), v6 != 0)) {
        home_8 = false;
        this_01 = (uint8_t *)TESPackage_GetDialogueTopic(v5);
        v4 = TESTopic_GetMatchingInfo_TESTopic(this_01,&home_8,(uint8_t *)self,pPlayer_2,false, (uint8_t *)0x0,(uint8_t *)0x0, (uint8_t *)0x0);
        return (TESTopicInfo *)(v4);
    }
    v4 = ((uint8_t *)(((BGSStoryTeller *)(BSTSingletonSDMBase_pinstanceS_19))->GetRunningQuestTopicInfo((DIALOGUE_TYPE)(0), (DIALOGUE_SUBTYPE)(1), (TESObjectREFR *)((uint8_t *)self), (TESObjectREFR *)(pPlayer_2), (TESTopic *)((uint8_t *)0x0), (BGSDialogueBranch *)((uint8_t *)0x0), (BGSKeyword *)((uint8_t *)0x0))));
    return (TESTopicInfo *)(v4);
}
}   // namespace ns_Actor_GetForceGreetTopic

// @f4 0x140d714d0
namespace ns_Actor_GetReplayDelayArray {
struct Part;
int AIProcess_GetReplayDelayArray(Part* part);

// An object with an optional part at +0x300.  src: reasoned name
struct Owner {
    char unknown000[0x300];
    Part* part;

    int Actor_GetReplayDelayArray();
};

// Hands the part on when there is one.
int Owner::Actor_GetReplayDelayArray()
{
    if (part)
        return AIProcess_GetReplayDelayArray(part);
    return 0;
}
}   // namespace ns_Actor_GetReplayDelayArray

// @f4 0x140d714f0
namespace ns_Actor_UpdateAnimation_ReplayDelays {
void BSTArray_ConditionalRemove_lambda_3a187f85_bool(__int64, __int64, int);
__int64 AIProcess_GetReplayDelayArray(__int64);

void Actor_UpdateAnimation_ReplayDelays(void* a0)
{
    __int64 process = *(__int64*)((uint8_t*)a0 + 0x300);
    if (process != 0)
    {
        __int64 delays = AIProcess_GetReplayDelayArray(process);
        if (delays != 0)
        {
            if ((unsigned int)*(int*)((uint8_t*)delays + 0x18) > 0)
            {
                __int64 scratchAddr;
                {
                    __int64 scratch;
                    scratchAddr = (__int64)&scratch;
                }
                return BSTArray_ConditionalRemove_lambda_3a187f85_bool(delays, scratchAddr, 0);
            }
        }
    }
}
}   // namespace ns_Actor_UpdateAnimation_ReplayDelays

// @f4 0x140d71530
namespace ns_Actor_GetHeading {
float Actor_GetHeading(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0xc8);
}
}   // namespace ns_Actor_GetHeading

// @f4 0x140d71540
namespace ns_Actor_HasBlood {
struct ActorStateBlock {
    char unk000[0x1a0];
    uint32_t flags;
    bool HasFlag14() const { return ((flags >> 14) & 1) != 0; }
    bool HasFlag13() const { return ((flags >> 13) & 1) != 0; }
};

struct ActorBase {
    char unk00[0x72];
    uint8_t baseFlags;
};

class Actor {
public:
    virtual void Virtual000();
    char unk008[0xd8];
    ActorBase* baseObject;
    char unk0e8[0x290];
    int32_t pendingCount;
    char unk37c[0x9c];
    ActorStateBlock* state;
};

extern bool bDisableAllGore_uValue_str;

struct ActorVtbl {
    void* slots[0x7e];
    bool (*IsBlocked)(Actor* actor);
};

// src: reasoned name (all disabling conditions must be clear)
bool Actor_HasBlood(Actor* actor) {
    if (!bDisableAllGore_uValue_str && !(*reinterpret_cast<ActorVtbl**>(actor))->IsBlocked(actor) && actor->pendingCount == 0) {
        ActorStateBlock* state = actor->state;
        if ((!state->HasFlag14() || !state->HasFlag13()) && !(actor->baseObject->baseFlags & 1))
            return true;
    }
    return false;
}
}   // namespace ns_Actor_HasBlood

// @f4 0x140d715b0
namespace ns_Actor_GetBloodDecalTexture {
extern "C" void* Actor_GetBloodImpactMaterial(void* self, uint32_t a);
extern "C" void* BGSImpactDataSet_GetImpactData_BGSMaterialType(void* self, void* b);

struct Cls {
    void* vtable;
};

struct Cls_140d715b0_ret {
    uint8_t unk00[0x1a0];
    uint32_t flags;
};

struct Cls_1404acde0_ret {
    uint8_t unk00[0x68];
    void* unk68;
};

extern "C" void* Actor_GetBloodDecalTexture(Cls* self, void* a2, uint32_t a3)
{
    if (a2 != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(self);
        Cls_140d715b0_ret* r = static_cast<Cls_140d715b0_ret*>(
            reinterpret_cast<void* (*)(Cls*)>(vtbl[0x488 / 8])(self));
        unsigned int v = r->flags;
        if (((unsigned char)(v >> 0xe) & 1) == 0) {
            void* rax = Actor_GetBloodImpactMaterial(self, a3);
            if (rax != nullptr) {
                Cls_1404acde0_ret* r2 = static_cast<Cls_1404acde0_ret*>(BGSImpactDataSet_GetImpactData_BGSMaterialType(a2, rax));
                if (r2 != nullptr) {
                    return r2->unk68;
                }
            }
        }
    }
    return nullptr;
}
}   // namespace ns_Actor_GetBloodDecalTexture

// @f4 0x140d71640
namespace ns_Actor_GetBloodSprayModel {
// Flags word of the form record reached through the owner's virtual accessor.
struct FormFlags {
    char pad[0x1a0];
    uint32_t flags;
    bool IsDeleted() const { return ((flags >> 13) & 1) != 0; }
};

struct Component {
    virtual void Vfunc0();
    virtual void Vfunc1();
    virtual void Vfunc2();
    virtual void Vfunc3();
    virtual void Vfunc4();
    virtual void Vfunc5();
    virtual void Vfunc6();
    virtual void* Query();
};

struct Target {
    char pad[0x20];
    Component component;
};

struct Owner {
    virtual void Vfunc0();
    virtual void Vfunc1();
    virtual void Vfunc2();
    virtual void Vfunc3();
    virtual void Vfunc4();
    virtual void Vfunc5();
    virtual void Vfunc6();
    virtual void Vfunc7();
    virtual void Vfunc8();
    virtual void Vfunc9();
    virtual void Vfunc10();
    virtual void Vfunc11();
    virtual void Vfunc12();
    virtual void Vfunc13();
    virtual void Vfunc14();
    virtual void Vfunc15();
    virtual void Vfunc16();
    virtual void Vfunc17();
    virtual void Vfunc18();
    virtual void Vfunc19();
    virtual void Vfunc20();
    virtual void Vfunc21();
    virtual void Vfunc22();
    virtual void Vfunc23();
    virtual void Vfunc24();
    virtual void Vfunc25();
    virtual void Vfunc26();
    virtual void Vfunc27();
    virtual void Vfunc28();
    virtual void Vfunc29();
    virtual void Vfunc30();
    virtual void Vfunc31();
    virtual void Vfunc32();
    virtual void Vfunc33();
    virtual void Vfunc34();
    virtual void Vfunc35();
    virtual void Vfunc36();
    virtual void Vfunc37();
    virtual void Vfunc38();
    virtual void Vfunc39();
    virtual void Vfunc40();
    virtual void Vfunc41();
    virtual void Vfunc42();
    virtual void Vfunc43();
    virtual void Vfunc44();
    virtual void Vfunc45();
    virtual void Vfunc46();
    virtual void Vfunc47();
    virtual void Vfunc48();
    virtual void Vfunc49();
    virtual void Vfunc50();
    virtual void Vfunc51();
    virtual void Vfunc52();
    virtual void Vfunc53();
    virtual void Vfunc54();
    virtual void Vfunc55();
    virtual void Vfunc56();
    virtual void Vfunc57();
    virtual void Vfunc58();
    virtual void Vfunc59();
    virtual void Vfunc60();
    virtual void Vfunc61();
    virtual void Vfunc62();
    virtual void Vfunc63();
    virtual void Vfunc64();
    virtual void Vfunc65();
    virtual void Vfunc66();
    virtual void Vfunc67();
    virtual void Vfunc68();
    virtual void Vfunc69();
    virtual void Vfunc70();
    virtual void Vfunc71();
    virtual void Vfunc72();
    virtual void Vfunc73();
    virtual void Vfunc74();
    virtual void Vfunc75();
    virtual void Vfunc76();
    virtual void Vfunc77();
    virtual void Vfunc78();
    virtual void Vfunc79();
    virtual void Vfunc80();
    virtual void Vfunc81();
    virtual void Vfunc82();
    virtual void Vfunc83();
    virtual void Vfunc84();
    virtual void Vfunc85();
    virtual void Vfunc86();
    virtual void Vfunc87();
    virtual void Vfunc88();
    virtual void Vfunc89();
    virtual void Vfunc90();
    virtual void Vfunc91();
    virtual void Vfunc92();
    virtual void Vfunc93();
    virtual void Vfunc94();
    virtual void Vfunc95();
    virtual void Vfunc96();
    virtual void Vfunc97();
    virtual void Vfunc98();
    virtual void Vfunc99();
    virtual void Vfunc100();
    virtual void Vfunc101();
    virtual void Vfunc102();
    virtual void Vfunc103();
    virtual void Vfunc104();
    virtual void Vfunc105();
    virtual void Vfunc106();
    virtual void Vfunc107();
    virtual void Vfunc108();
    virtual void Vfunc109();
    virtual void Vfunc110();
    virtual void Vfunc111();
    virtual void Vfunc112();
    virtual void Vfunc113();
    virtual void Vfunc114();
    virtual void Vfunc115();
    virtual void Vfunc116();
    virtual void Vfunc117();
    virtual void Vfunc118();
    virtual void Vfunc119();
    virtual void Vfunc120();
    virtual void Vfunc121();
    virtual void Vfunc122();
    virtual void Vfunc123();
    virtual void Vfunc124();
    virtual void Vfunc125();
    virtual bool IsDisabled();
    virtual void Vfunc127();
    virtual void Vfunc128();
    virtual void Vfunc129();
    virtual void Vfunc130();
    virtual void Vfunc131();
    virtual void Vfunc132();
    virtual void Vfunc133();
    virtual void Vfunc134();
    virtual void Vfunc135();
    virtual void Vfunc136();
    virtual void Vfunc137();
    virtual void Vfunc138();
    virtual void Vfunc139();
    virtual void Vfunc140();
    virtual void Vfunc141();
    virtual void Vfunc142();
    virtual void Vfunc143();
    virtual void Vfunc144();
    virtual FormFlags* GetForm();
};

Target* BGSImpactDataSet_GetImpactData_BGSMaterialType(void* source, void* key);
void* Actor_GetBloodImpactMaterial(Owner* owner, uint32_t index);

// Resolves the target for the given index through the owner and returns its component query result.
void* Actor_GetBloodSprayModel(Owner* owner, void* source, uint32_t index)
{
    if (owner->IsDisabled()) {
        return 0;
    }
    void* result = 0;
    if (source) {
        if (!owner->GetForm()->IsDeleted()) {
            void* key = Actor_GetBloodImpactMaterial(owner, index);
            if (key) {
                Target* target = BGSImpactDataSet_GetImpactData_BGSMaterialType(source, key);
                if (target) {
                    result = target->component.Query();
                }
            }
        }
    }
    return result;
}
}   // namespace ns_Actor_GetBloodSprayModel

// @f4 0x140d716f0
namespace ns_Actor_GetBloodImpactMaterial {
class Actor;
class ActorValueInfo;
class BGSMaterialType;

namespace BGSBodyPartDefs {
enum LIMB_ENUM { kNone = -1 };
}

class BGSBodyPart {
public:
    enum { kExplodable = 1u << 5 };

    char beforeActorValue[0x100];
    ActorValueInfo* actorValue;
    char beforeFlags[0x114 - 0x108];
    uint8_t flags;
    char beforeDestroyedMaterial[0x138 - 0x115];
    BGSMaterialType* destroyedBloodImpactMaterial;
};

class BGSBodyPartData {
public:
    BGSBodyPart* GetBodyPart(BGSBodyPartDefs::LIMB_ENUM limb) const;
};

class TESRace {
public:
    BGSBodyPartData* GetBodyPartData() const;
    BGSMaterialType* GetBloodImpactMaterial(BGSBodyPartDefs::LIMB_ENUM limb) const;
    bool UsesNonzeroLimbThreshold() const { return (raceFlags >> 12) & 1; }

private:
    char beforeRaceFlags[0x1d8];
    uint32_t raceFlags;
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& value) const;
};

class TESObjectREFRPrimary {
public:
    virtual ~TESObjectREFRPrimary();

protected:
    char beforeActorValueOwner[0x58 - sizeof(void*)];
};

class TESObjectREFR : public TESObjectREFRPrimary, public ActorValueOwner {
protected:
    TESRace* GetRace() const
    {
        return (*reinterpret_cast<const VTable* const*>(this))->getRace(this);
    }

private:
    struct VTable {
        void* beforeGetRace[0x488 / sizeof(void*)];
        TESRace* (*getRace)(const TESObjectREFR*);
    };
};

class Actor : public TESObjectREFR {
public:
    BGSMaterialType* GetBloodImpactMaterial(BGSBodyPartDefs::LIMB_ENUM limb);

private:
    BGSBodyPartData* GetBodyPartData() const;
    char beforeRace[0x418 - sizeof(TESObjectREFR)];
    TESRace* pRace;
};

namespace PowerArmor {
bool IsLimbCoveredByPowerArmor(const Actor&, const BGSBodyPartDefs::LIMB_ENUM&);
}

extern "C" Actor* TESObjectREFR_pPlayerRefr;
extern "C" BGSBodyPartData* BGSBodyPartData_pPlayerBodyPartData; // Player's body part data override.
extern "C" BGSBodyPartData* BGSBodyPartData_pDefaultBodyPartData; // Default body part data.
extern "C" uint32_t iPartialCrippleAV_uValue_str; // Nonzero limb actor value cutoff.

inline BGSBodyPartData* Actor::GetBodyPartData() const
{
    BGSBodyPartData* data = 0;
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

// src: PC_PDB_2019 0x140d716f0
BGSMaterialType* Actor::GetBloodImpactMaterial(BGSBodyPartDefs::LIMB_ENUM limb)
{
    BGSMaterialType* material = 0;
    if (limb != BGSBodyPartDefs::kNone) {
        BGSBodyPartData* data = GetBodyPartData();
        if (data) {
            BGSBodyPart* part = data->GetBodyPart(limb);
            if (part && (part->flags & BGSBodyPart::kExplodable) && part->destroyedBloodImpactMaterial) {
                const TESRace* race = GetRace();
                const float threshold = race && race->UsesNonzeroLimbThreshold() ? static_cast<float>(iPartialCrippleAV_uValue_str) : 0.0f;
                if (!(GetActorValue(*part->actorValue) > threshold))
                    material = part->destroyedBloodImpactMaterial;
            }
        }
    }
    if (!material) {
        TESRace* race = pRace;
        if (PowerArmor::IsLimbCoveredByPowerArmor(*this, limb))
            race = GetRace();
        if (race)
            return race->GetBloodImpactMaterial(limb);
    }
    return material;
}
}   // namespace ns_Actor_GetBloodImpactMaterial

// @f4 0x140d71890
namespace ns_Actor_BreathesAboveWater {
struct Object;
struct Type1_418;

struct Object
{
	char pad00[0x418];
	Type1_418* p418;
};

struct Type1_418
{
	char pad00[0x1a0];
	unsigned int u1a0;
};

unsigned char Actor_BreathesAboveWater(Object* apThis)
{
	unsigned int v0 = apThis->p418->u1a0;
	if (!((unsigned char)(v0 >> 8) & 1))
	{
	if (((unsigned char)(v0 >> 6) & 1))
	{
	if (!((unsigned char)(v0 >> 7) & 1))
	{
	return 0;
	}
	}
	}
	return 1;
}
}   // namespace ns_Actor_BreathesAboveWater

// @f4 0x140d718d0
namespace ns_Actor_CheckBreathTimer {
struct ResourceLimit;

struct ResourceOwner
{
    std::aligned_storage<0x300, 8>::type ownerState;
    ResourceLimit* limit;

    bool Actor_CheckBreathTimer();
};

float GamePlayFormulas_SwimBreathTime(ResourceOwner* owner);
float AIProcess_GetBreathTimer(ResourceLimit* limit);

bool ResourceOwner::Actor_CheckBreathTimer()
{
    bool withinLimit = true;
    const float value = GamePlayFormulas_SwimBreathTime(this);
    if (limit)
    {
        const float maximum = AIProcess_GetBreathTimer(limit);
        if (value > maximum)
            withinLimit = false;
    }
    return withinLimit;
}
}   // namespace ns_Actor_CheckBreathTimer

// @f4 0x140d71940
namespace ns_Actor_ClearWaterEffects {
extern "C" void* TESObjectCELL_GetWaterType(void* self);
extern "C" void Actor_RemoveSpell(void* self, void* arg);

struct Cls {
    uint8_t unk00[0xb8];
    void* ptr0b8;
    uint8_t unk0c0[0x30];
    void* ptr0f0;
};

extern "C" void Actor_ClearWaterEffects(Cls* self)
{
    void* rax = self->ptr0f0;
    if (rax != nullptr) {
        rax = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0x10);
        if (rax != nullptr) {
            goto label34;
        }
    }
    {
        void* rcx = self->ptr0b8;
        if (rcx == nullptr) {
            return;
        }
        rax = TESObjectCELL_GetWaterType(rcx);
        if (rax == nullptr) {
            return;
        }
    }
label34:
    void* rdx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0x1c8);
    if (rdx == nullptr) {
        return;
    }
    Actor_RemoveSpell(self, rdx);
}
}   // namespace ns_Actor_ClearWaterEffects

// @f4 0x140d719a0
namespace ns_Actor_SwimsOnly {
struct Object;
struct Type1_418;

struct Object
{
	char pad00[0x418];
	Type1_418* p418;
};

struct Type1_418
{
	char pad00[0x1a0];
	unsigned int u1a0;
};

unsigned char Actor_SwimsOnly(Object* apThis)
{
	unsigned int v0 = apThis->p418->u1a0;
	if (!((unsigned char)(v0 >> 8) & 1))
	{
	if (((unsigned char)(v0 >> 6) & 1))
	{
	if (!((unsigned char)(v0 >> 7) & 1))
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace ns_Actor_SwimsOnly

// @f4 0x140d719e0
namespace ns_Actor_DoesSwim {
struct Object;
struct Type1_418;

struct Object
{
	char pad00[0x418];
	Type1_418* p418;
};

struct Type1_418
{
	char pad00[0x1a0];
	unsigned int u1a0;
};

unsigned int Actor_DoesSwim(Object* apThis)
{

	return (apThis->p418->u1a0 >> 6) & 1;
}
}   // namespace ns_Actor_DoesSwim

// @f4 0x140d71a00
namespace ns_Actor_DoesWalk {
struct Object;
struct Type1_418;

struct Object
{
	char pad00[0x418];
	Type1_418* p418;
};

struct Type1_418
{
	char pad00[0x1a0];
	unsigned int u1a0;
};

unsigned int Actor_DoesWalk(Object* apThis)
{

	return (apThis->p418->u1a0 >> 8) & 1;
}
}   // namespace ns_Actor_DoesWalk

// @f4 0x140d71a20
namespace ns_Actor_DoesFloat {
// Whether the actor floats: bit 2 of its race's second data flags.
// Written from the game's code with CommonLibF4's names.


// Private stand-ins until include/ has the types.

// src: CommonLibF4 TESRace.h (RACE_DATA)
struct RACE_DATA
{
    unsigned char unknown000[0x58];
    uint32_t flags2;   // 058
};

// src: RTTI (TESRace), data after CommonLibF4 TESRace.h
class TESRace
{
public:
    virtual ~TESRace();

    unsigned char unknown008[0x178];
    RACE_DATA data;   // 180
};

// src: RTTI (Actor), race after CommonLibF4 Actor.h
class Actor
{
public:
    virtual ~Actor();

    bool DoesFloat() const;   // src: CommonLibF4 TESObjectREFRs.h (TESObjectREFR slot 5A; vtable from the f4decomp symbol map)

    unsigned char unknown008[0x410];
    TESRace* race;   // 418
};

bool Actor::DoesFloat() const
{
    return (race->data.flags2 & 0x4) != 0;
}
}   // namespace ns_Actor_DoesFloat

// @f4 0x140d71a40
namespace ns_Actor_DoesFly {
struct Object;
struct Type1_418;

struct Object
{
	char pad00[0x418];
	Type1_418* p418;
};

struct Type1_418
{
	char pad00[0x1a0];
	unsigned int u1a0;
};

unsigned int Actor_DoesFly(Object* apThis)
{

	return (apThis->p418->u1a0 >> 7) & 1;
}
}   // namespace ns_Actor_DoesFly

// @f4 0x140d71ad0
namespace ns_Actor_FightsInWater {
struct Actor_FightsInWater_Data
{
    bool IsA() const { return a ? true : false; }
    bool IsB() const { return b ? true : false; }
    uint8_t  unk00[0x1a0];
    uint32_t unkLow : 6;
    uint32_t a      : 1;
    uint32_t unkMid : 4;
    uint32_t b      : 1;
    uint32_t unkHigh : 20;
};

// Reasoned: whether the data (0x418) has flag 6 and not flag 11 (0x1a0).
struct Actor_FightsInWater_Object
{
    bool Actor_FightsInWater() const;

    uint8_t             unk00[0x418];
    Actor_FightsInWater_Data* data; // 0x418
};

bool Actor_FightsInWater_Object::Actor_FightsInWater() const
{
    if (!data->IsA())
        return false;
    return data->IsB() ? false : true;
}
}   // namespace ns_Actor_FightsInWater

// @f4 0x140d71b00
namespace ns_Actor_GoesOverWater {
struct Object;
struct Type1_418;

struct Object
{
	char pad00[0x418];
	Type1_418* p418;
};

struct Type1_418
{
	char pad00[0x1a0];
	unsigned int u1a0;
	char pad1a4[0x34];
	unsigned int u1d8;
};

unsigned char Actor_GoesOverWater(Object* apThis)
{
	Type1_418* v0 = apThis->p418;
	if (!((unsigned char)(v0->u1a0 >> 7) & 1))
	{
	unsigned int v1 = v0->u1d8 >> 2;
	if (!((unsigned char)(v1) & 1))
	{
	return 0;
	}
	}
	return 1;
}
}   // namespace ns_Actor_GoesOverWater

// @f4 0x140d71b30
namespace ns_Actor_AvoidsRoads {
struct Actor_AvoidsRoads_Data
{
    uint8_t unk000[0x1a0];
    int32_t flags; // 0x1a0
};

// Reasoned: the top flag bit of the data at 0x418.
struct Actor_AvoidsRoads_Owner
{
    bool Actor_AvoidsRoads() const;

    uint8_t             unk000[0x418];
    Actor_AvoidsRoads_Data* data; // 0x418
};

bool Actor_AvoidsRoads_Owner::Actor_AvoidsRoads() const
{
    return (data->flags & (int32_t)0x80000000) != 0;
}
}   // namespace ns_Actor_AvoidsRoads

// @f4 0x140d71b50
namespace ns_Actor_UsesLargeActorPathing {
struct Object;
struct Type1_418;

struct Object
{
	char pad00[0x418];
	Type1_418* p418;
};

struct Type1_418
{
	char pad00[0x1d8];
	unsigned int u1d8;
};

unsigned int Actor_UsesLargeActorPathing(Object* apThis)
{

	return (apThis->p418->u1d8 >> 0xb) & 1;
}
}   // namespace ns_Actor_UsesLargeActorPathing

// @f4 0x140d71b70
namespace ns_Actor_GetTraversalFlags {
class TESRace {
public:
    char pad0[0x1a0];
    uint32_t flags1;
    char pad1[0x1d8 - 0x1a4];
    uint32_t flags2;
};

class Actor {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual bool VFunc90() const;
    bool IsAllowedToSwim() const;
    // src: PC_PDB_2019 0x140d71b70
    unsigned char GetTraversalFlags() const;
    char pad[0x418 - 8];
    TESRace* pRace;
};

unsigned char Actor::GetTraversalFlags() const
{
    unsigned char result = 0;
    bool a = (pRace->flags1 >> 8) & 1;
    bool swim = IsAllowedToSwim();
    bool b = (pRace->flags1 >> 7) & 1;
    bool c = VFunc90();
    bool d = (pRace->flags2 >> 11) & 1;
    if (a)
        result |= 1;
    if (swim)
        result |= 2;
    if (b)
        result |= 4;
    if (c)
        result |= 8;
    if (d)
        result |= 0x10;
    return result;
}
}   // namespace ns_Actor_GetTraversalFlags

// @f4 0x140d71c30
namespace ns_Actor_IsQuadruped {
extern "C" void* AIProcess_GetCharController(void* self);

extern "C" bool Actor_IsQuadruped(void* self)
{
    void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x300);
    if (p != nullptr) {
        void* q = AIProcess_GetCharController(p);
        if (q != nullptr) {
            if ((*reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(q) + 0x300) & 1) != 0) {
                return true;
            }
        }
    }
    return false;
}
}   // namespace ns_Actor_IsQuadruped

// @f4 0x140d71c70
namespace ns_Actor_CanFly {
struct ActorProcess;
inline bool IsProcessFlag7(const ActorProcess* p) {
    return (*reinterpret_cast<const uint32_t*>(reinterpret_cast<const char*>(p) + 0x1A0) >> 7) & 1;
}

struct KeywordForm;
extern KeywordForm FixedStrings_strInjured;

// The keyword lookup interface at +0x48.
class KeywordSource {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual bool HasKeyword(const KeywordForm* keyword, bool* found);
};

class ActorValueInfo;
// The actor value interface at +0x58.  src: modding community (ActorValueOwner)
class ActorValueOwner {
public:
    virtual void Unk00();
    virtual float GetActorValue(const ActorValueInfo* info);
};

struct PlayerCharacter;
PlayerCharacter* BSTSingletonImplicit_ActorValue_QInstance();
inline const ActorValueInfo* WatchedValue(const PlayerCharacter* player) {
    return *reinterpret_cast<const ActorValueInfo* const*>(reinterpret_cast<const char*>(player) + 0xD8);
}

class CheckedActor {
public:
    bool Actor_CanFly();

    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    KeywordSource keywords;
    uint64_t unk50;
    ActorValueOwner values;
};

inline uint32_t Flags134(const CheckedActor* a) {
    return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const char*>(a) + 0x134);
}
inline bool IsFlag8(const CheckedActor* a) { return (Flags134(a) >> 8) & 1; }
inline bool IsFlag5(const CheckedActor* a) { return (Flags134(a) >> 5) & 1; }
inline ActorProcess* Process(const CheckedActor* a) {
    return *reinterpret_cast<ActorProcess* const*>(reinterpret_cast<const char*>(a) + 0x418);
}

// True when the process flag is set, the keyword is absent, flag 8 is set and flag 5 clear, and the watched value is positive.
bool CheckedActor::Actor_CanFly() {
    if (IsProcessFlag7(Process(this))) {
        bool found = false;
        keywords.HasKeyword(&FixedStrings_strInjured, &found);
        if (!found) {
            if (IsFlag8(this) && !IsFlag5(this)) {
                if (values.GetActorValue(WatchedValue(BSTSingletonImplicit_ActorValue_QInstance())) > 0.0f) {
                    return true;
                }
            }
        }
    }
    return false;
}
}   // namespace ns_Actor_CanFly

// @f4 0x140d71d10
namespace ns_Actor_CanFlyHere {
void* TESObjectREFR_GetWorldSpace(void);
void TESWorldSpace_QHasMaxHeightData(void*);

void Actor_CanFlyHere(void)
{
    void* result = TESObjectREFR_GetWorldSpace();
    if (result != 0)
    {
        TESWorldSpace_QHasMaxHeightData(result);
    }
}
}   // namespace ns_Actor_CanFlyHere

// @f4 0x140d71d40
namespace ns_Actor_GetInjured {
// The setting name looked up here.  src: reasoned name
extern "C" char FixedStrings_strInjured[];

// The settings interface reached through the object at +0x48.
// src: reasoned name
struct SettingsInterface
{
    virtual void unused00();
    virtual void unused08();
    virtual void unused10();
    virtual void unused18();
    virtual void unused20();
    virtual void unused28();
    virtual void unused30();
    virtual void unused38();
    virtual void unused40();
    virtual void unused48();
    virtual void unused50();
    virtual void unused58();
    virtual void unused60();
    virtual void unused68();
    virtual void unused70();
    virtual void unused78();
    virtual void unused80();
    virtual void unused88();
    virtual void unused90();
    virtual void unused98();
    virtual void unusedA0();
    virtual void GetBool(const char* name, bool* value);
};

// An object that exposes a settings interface at +0x48.  src: reasoned name
struct SettingOwner
{
    uint8_t unknown000[0x48];        // 0x00
    SettingsInterface settings;      // 0x48
};

// src: reasoned name
bool Actor_GetInjured(SettingOwner* self)
{
    bool value = false;
    self->settings.GetBool(FixedStrings_strInjured, &value);
    return value;
}
}   // namespace ns_Actor_GetInjured

// @f4 0x140d71d80
namespace ns_Actor_SetInjured {
extern "C" {
    extern uint8_t FixedStrings_strInjured;
    extern void IAnimationGraphManagerHolder_SetGraphVariable_BSFixedString_bool(void* rcx, void* rdx, uint32_t r8, uint64_t r9);
}

extern "C" void Actor_SetInjured(void* rcx, uint8_t rdx_in, uint32_t r8_in, uint64_t r9_in) {
    uint32_t r8_val = static_cast<uint32_t>(rdx_in);
    void* rdx_target = (void*)&FixedStrings_strInjured;
    void* rcx_target = (void*)((uint8_t*)rcx + 0x48);

    IAnimationGraphManagerHolder_SetGraphVariable_BSFixedString_bool(rcx_target, rdx_target, r8_val, r9_in);
}
}   // namespace ns_Actor_SetInjured

// @f4 0x140d71da0
namespace ns_Actor_GetRequiresIdleStop {
// src: reasoned name (asks the object embedded at offset 0x48, through its virtual slot 17, for item 0x13 and
// returns the bool it writes back, false if it writes nothing).
bool Actor_GetRequiresIdleStop(void* object)
{
    void* member = static_cast<char*>(object) + 0x48;
    bool result = 0;
    typedef void (*Fn)(void*, uint32_t, bool*);
    (*reinterpret_cast<Fn**>(member))[17](member, 0x13, &result);
    return result;
}
}   // namespace ns_Actor_GetRequiresIdleStop

// @f4 0x140d71de0
namespace ns_Actor_HasNoRumors {
struct LockObject
{
    uint32_t state;
};

struct ExtraRecord
{
    uint8_t header[0x18];
    bool value;
};

struct ExtraContainer
{
    uint8_t reserved[8];
    uint64_t list;
    uint8_t reserved2[0x10];
    LockObject lock;
};

struct BaseForm
{
    uint8_t reserved[0x70];
    uint32_t flags;
};

struct Reference
{
    uint8_t reserved[0xe0];
    BaseForm* form;
    uint8_t reserved2[0x18];
    ExtraContainer* extra;

    bool Actor_HasNoRumors();
};

void BSReadWriteLock_LockForRead(LockObject* lock);
void BSReadWriteLock_UnlockRead(LockObject* lock);
ExtraRecord* BaseExtraList_GetExtraData(uint64_t* list, uint8_t type);

// Holds a lock for the duration of a scope.
struct LockHolder
{
    LockObject* held;

    void Enter(LockObject* target)
    {
        held = target;
        BSReadWriteLock_LockForRead(target);
    }
    void Leave()
    {
        if (held)
        {
            BSReadWriteLock_UnlockRead(held);
        }
    }
};

// Reads the type-0x4d extra-data flag, falling back to bit 13 of the base form's flags.
bool Reference::Actor_HasNoRumors()
{
    ExtraContainer* container = extra;
    LockHolder holder;
    holder.Enter(&container->lock);
    ExtraRecord* record = BaseExtraList_GetExtraData(&container->list, 0x4d);
    holder.Leave();
    if (record)
    {
        return record->value;
    }
    return (form->flags & 0x2000) ? true : false;
}
}   // namespace ns_Actor_HasNoRumors

// @f4 0x140d71e60
namespace ns_Actor_CalculateEssentialProtected {
extern "C" bool ExtraDataList_GetEssentialOverridden(void* self, bool* out);
extern "C" bool ExtraDataList_GetProtectedOverridden(void* self, bool* out);
extern "C" void* ExtraDataList_GetLevCreaOriginalBase(void* self);
extern "C" bool ExtraDataList_IsEssentialFromAlias(const void* self);
extern "C" bool ExtraDataList_IsProtectedFromAlias(const void* self);

struct Cls {
    uint8_t unk00[0xe0];
    void* unk_e0;
    uint8_t unk_e8[0x18];
    void* unk_100;
    uint8_t unk_108[0x28];
    uint32_t unk_130;
    uint8_t unk_134[0x308];
    uint32_t unk_43c;
};

extern "C" void Actor_CalculateEssentialProtected(Cls* self)
{
    bool essential = false;
    bool protectedFlag = false;
    uint32_t v = self->unk_130 & 0x1e0000U;
    if (v != 0x80000U) {
        bool gotEssential = ExtraDataList_GetEssentialOverridden(self->unk_100, &essential);
        bool gotProtected = ExtraDataList_GetProtectedOverridden(self->unk_100, &protectedFlag);
        if (!gotEssential || !gotProtected) {
            void* obj = ExtraDataList_GetLevCreaOriginalBase(self->unk_100);
            if (obj == nullptr) {
                obj = self->unk_e0;
            }
            if (obj != nullptr) {
                if (!gotEssential) {
                    essential = ((*reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 0x70) >> 1) & 1) != 0;
                }
                if (!gotProtected) {
                    protectedFlag = ((*reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 0x70) >> 0xb) & 1) != 0;
                }
            }
            if (!essential && !gotEssential) {
                essential = ExtraDataList_IsEssentialFromAlias(self->unk_100);
            }
            if (!protectedFlag && !gotProtected) {
                protectedFlag = ExtraDataList_IsProtectedFromAlias(self->unk_100);
            }
        }
    }
    if (essential) {
        self->unk_43c |= 0x40000U;
    } else {
        self->unk_43c &= 0xfffbffffU;
    }
    if (protectedFlag) {
        self->unk_43c |= 0x80000U;
    } else {
        self->unk_43c &= 0xfff7ffffU;
    }
}
}   // namespace ns_Actor_CalculateEssentialProtected

// @f4 0x140d71fa0
namespace ns_Actor_GetEssential {
// Reasoned: whether the first flag (bit 18 at 0x43c) is set, or with the option the second flag (bit 19).
struct Actor_GetEssential_Object
{
    bool Actor_GetEssential(bool alsoSecond) const;
    bool IsFirst() const { return first ? true : false; }
    bool IsSecond() const { return second ? true : false; }

    uint8_t  unk00[0x43c];
    uint32_t unkLow : 18;
    uint32_t first  : 1;
    uint32_t second : 1;
    uint32_t unkHigh : 12;
};

bool Actor_GetEssential_Object::Actor_GetEssential(bool alsoSecond) const
{
    bool result = IsFirst();
    if (!result && alsoSecond)
        return IsSecond();
    return result;
}
}   // namespace ns_Actor_GetEssential

// @f4 0x140d71fd0
namespace ns_Actor_CanKillMe {
// src: PC_PDB_2019 0x140d71fd0

extern void* TESObjectREFR_pPlayerRefr;

class Actor;

struct ActorVTable {
    void* padding[126];
    bool (*CheckVital)(const Actor*);
};

class Actor {
public:
    unsigned char pad0[0x130];
    unsigned int statusFlags;
    unsigned char pad1[0x308];
    unsigned int uiFlags;

    bool CanKillMe(Actor* apActor) const;
};

bool Actor::CanKillMe(Actor* apActor) const
{
    if ((statusFlags & 0x1e0000) == 0x80000)
        goto returnTrue;
    bool bCannotKill = ((uiFlags >> 18) & 1) != 0;
    if (bCannotKill)
        goto returnFalse;
    ActorVTable* vtable = *(ActorVTable**)this;
    if (vtable->CheckVital(this))
        goto returnFalse;
    bool bMustCheckTarget = ((uiFlags >> 19) & 1) != 0;
    if (!bMustCheckTarget)
        goto returnTrue;
    if (apActor == nullptr)
        goto returnFalse;
    if (apActor == reinterpret_cast<Actor*>(TESObjectREFR_pPlayerRefr))
        goto returnTrue;
    goto returnFalse;

returnFalse:
    return false;
returnTrue:
    return true;
}
}   // namespace ns_Actor_CanKillMe

// @f4 0x140d72050
namespace ns_Actor_GetHeadingFixed {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x130];
    int m130; // +0x130
    uint8_t pad134[0x19c];
    unsigned int m2d0; // +0x2d0
    uint8_t pad2d4[0x44];
    Object2* m318; // +0x318
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual Object3* vf3(void*);
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual unsigned char vf4();
};

extern unsigned char IMovementMotionDrivenControl_TypeString[];

bool Actor_GetHeadingFixed(Object* apArg1)
{
    Object3* result;
    unsigned char result2;
    if ((((uint8_t)(apArg1->m2d0 >> 4) & 1)) == 0)
    {
        if (!((((unsigned int)apArg1->m130 >> 0x15) & 0xf) != 0 && (((unsigned int)apArg1->m130 >> 0x15) & 0xf) != 7))
        {
            goto L_4f;
        }
    }
    if (apArg1->m318 != 0)
    {
        result = (Object3*)apArg1->m318->vf3(IMovementMotionDrivenControl_TypeString);
        if (result != 0)
        {
            result2 = result->vf4();
            if (result2 == 0)
            {
                L_4f: ;
                return false;
            }
        }
    }
    return true;
}
}   // namespace ns_Actor_GetHeadingFixed

// @f4 0x140d72200
namespace ns_Actor_ModHeading {
extern "C" void Actor_SetHeading_float(void* self, float value);

struct VTable {
    uint64_t unk_field_1[199];
    float (*func638)(void* self);
};

struct Object {
    VTable* vtable;
};

extern "C" void Actor_ModHeading(Object* self, float delta)
{
    float base = self->vtable->func638(self);
    Actor_SetHeading_float(self, base + delta);
}
}   // namespace ns_Actor_ModHeading

// @f4 0x140d72240
namespace ns_Actor_QDoubleGravity {
struct Object
{
    char pad[0x128];
    char sub[0x1d8];
    void* target;               // 0x300
};

uint16_t ActorState_DoGetMoveMode_void(void* sub) throw();

bool Actor_QDoubleGravity(Object* self)
{
    return self->target ? (ActorState_DoGetMoveMode_void(self->sub) & 0x481) == 0x81 : false;
}
}   // namespace ns_Actor_QDoubleGravity

// @f4 0x140d72290
namespace ns_Actor_IsRunning {
extern float fJogInterpolationBetweenWalkAndRun_uValue_str;
extern float real_3f800000;
extern float real_3f000000;
extern char IMovementQueryDeltas_TypeString[];

struct Query {
    float value[0x1c];
};

struct Source {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void* Cast(const void* type);
};

struct Target {
    virtual void Slot0();
    virtual float Value();
};

struct Provider {
    virtual void S0(); virtual void S1(); virtual void S2(); virtual void S3(); virtual void S4();
    virtual void S5(); virtual void S6(); virtual void S7(); virtual void S8(); virtual void S9();
    virtual bool Fill(Query* out);
};

struct Owner {
    char pad000[0x128];
    Provider provider;
    char pad130[0x318 - 0x128 - sizeof(void*)];
    Source* source;

    bool Actor_IsRunning();
};

bool Owner::Actor_IsRunning()
{
    Target* target;
    if (source)
        target = (Target*)source->Cast(IMovementQueryDeltas_TypeString);
    else
        target = 0;
    Query query;
    for (int i = 0; i < 0x1c; i++)
        query.value[i] = 0.0f;
    bool result = false;
    if (target && provider.Fill(&query)) {
        float a = fJogInterpolationBetweenWalkAndRun_uValue_str;
        float one = real_3f800000;
        float blend = (a + one) * real_3f000000;
        float threshold = (one - blend) * query.value[9] + query.value[10] * blend;
        result = target->Value() >= threshold;
    }
    return result;
}
}   // namespace ns_Actor_IsRunning

// @f4 0x140d72510
namespace ns_Actor_StopSneaking {
extern "C" {
    extern void Actor_PerformAction_u_int_TESObjectREFR(void* rcx, uint32_t rdx, uint32_t r8);
}

struct Actor_StopSneaking_Object
{
    uint8_t unk00[0x134];
    uint32_t flags;
};

extern "C" void Actor_StopSneaking(Actor_StopSneaking_Object* self)
{
    if ((self->flags & 0x3800) == 0x800)
    {
        Actor_PerformAction_u_int_TESObjectREFR(self, 0x30, 0);
    }
}
}   // namespace ns_Actor_StopSneaking

// @f4 0x140d72540
namespace ns_Actor_StopSprinting {
// The follow-up action.  src: traced callee
extern "C" void Actor_PerformAction_u_int_TESObjectREFR(void* self, uint32_t a2, uint32_t a3);

// The sub-object's virtual table; slot 18 is the query.  src: reasoned name
struct InnerVTable {
    void* m_pad000[18];
    void (*m_pMethod18)(void* self, uint32_t a2, int* a3);   // +0x90
};

// The sub-object.  src: reasoned name
struct Inner {
    InnerVTable* m_pVTable;   // +0x00
};

// The owner.  src: reasoned name
struct Self {
    uint8_t m_pad000[0x48];
    Inner m_inner;   // +0x48
};

// Queries the sub-object and runs the follow-up when positive.  src: reasoned name
void Actor_StopSprinting(Self* self)
{
    bool positive;

    {
        int local = 0;
        self->m_inner.m_pVTable->m_pMethod18(&self->m_inner, 14, &local);
        positive = local > 0;
    }

    if (positive)
        Actor_PerformAction_u_int_TESObjectREFR(self, 0x37, 0);
}
}   // namespace ns_Actor_StopSprinting

// @f4 0x140d72590
namespace ns_Actor_IsFightingOrAlarmed {
struct CombatStyle {
    uint8_t unk00[0x24];
    uint8_t type;
};

struct CombatController {
    uint8_t unk00[0x20];
    CombatStyle* style;
};

class CombatActor {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk3A();
    virtual void Unk3B();
    virtual void Unk3C();
    virtual void Unk3D();
    virtual void Unk3E();
    virtual void Unk3F();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk4A();
    virtual void Unk4B();
    virtual void Unk4C();
    virtual void Unk4D();
    virtual void Unk4E();
    virtual void Unk4F();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Unk5A();
    virtual void Unk5B();
    virtual void Unk5C();
    virtual void Unk5D();
    virtual void Unk5E();
    virtual void Unk5F();
    virtual void Unk60();
    virtual void Unk61();
    virtual void Unk62();
    virtual void Unk63();
    virtual void Unk64();
    virtual void Unk65();
    virtual void Unk66();
    virtual void Unk67();
    virtual void Unk68();
    virtual void Unk69();
    virtual void Unk6A();
    virtual void Unk6B();
    virtual void Unk6C();
    virtual void Unk6D();
    virtual void Unk6E();
    virtual void Unk6F();
    virtual void Unk70();
    virtual void Unk71();
    virtual void Unk72();
    virtual void Unk73();
    virtual void Unk74();
    virtual void Unk75();
    virtual void Unk76();
    virtual void Unk77();
    virtual void Unk78();
    virtual void Unk79();
    virtual void Unk7A();
    virtual void Unk7B();
    virtual void Unk7C();
    virtual void Unk7D();
    virtual void Unk7E();
    virtual void Unk7F();
    virtual void Unk80();
    virtual void Unk81();
    virtual void Unk82();
    virtual void Unk83();
    virtual void Unk84();
    virtual void Unk85();
    virtual void Unk86();
    virtual void Unk87();
    virtual void Unk88();
    virtual void Unk89();
    virtual void Unk8A();
    virtual void Unk8B();
    virtual void Unk8C();
    virtual void Unk8D();
    virtual void Unk8E();
    virtual void Unk8F();
    virtual void Unk90();
    virtual void Unk91();
    virtual void Unk92();
    virtual void Unk93();
    virtual void Unk94();
    virtual void Unk95();
    virtual void Unk96();
    virtual void Unk97();
    virtual void Unk98();
    virtual void Unk99();
    virtual void Unk9A();
    virtual void Unk9B();
    virtual void Unk9C();
    virtual void Unk9D();
    virtual void Unk9E();
    virtual void Unk9F();
    virtual void UnkA0();
    virtual void UnkA1();
    virtual void UnkA2();
    virtual void UnkA3();
    virtual void UnkA4();
    virtual void UnkA5();
    virtual void UnkA6();
    virtual void UnkA7();
    virtual void UnkA8();
    virtual void UnkA9();
    virtual void UnkAA();
    virtual void UnkAB();
    virtual void UnkAC();
    virtual void UnkAD();
    virtual void UnkAE();
    virtual void UnkAF();
    virtual void UnkB0();
    virtual void UnkB1();
    virtual void UnkB2();
    virtual void UnkB3();
    virtual void UnkB4();
    virtual void UnkB5();
    virtual void UnkB6();
    virtual void UnkB7();
    virtual void UnkB8();
    virtual void UnkB9();
    virtual void UnkBA();
    virtual void UnkBB();
    virtual void UnkBC();
    virtual void UnkBD();
    virtual void UnkBE();
    virtual void UnkBF();
    virtual void UnkC0();
    virtual void UnkC1();
    virtual void UnkC2();
    virtual void UnkC3();
    virtual void UnkC4();
    virtual void UnkC5();
    virtual void UnkC6();
    virtual void UnkC7();
    virtual void UnkC8();
    virtual void UnkC9();
    virtual void UnkCA();
    virtual void UnkCB();
    virtual void UnkCC();
    virtual void UnkCD();
    virtual void UnkCE();
    virtual void UnkCF();
    virtual void UnkD0();
    virtual void UnkD1();
    virtual void UnkD2();
    virtual void UnkD3();
    virtual void UnkD4();
    virtual void UnkD5();
    virtual void UnkD6();
    virtual void UnkD7();
    virtual void UnkD8();
    virtual void UnkD9();
    virtual void UnkDA();
    virtual void UnkDB();
    virtual void UnkDC();
    virtual void UnkDD();
    virtual void UnkDE();
    virtual void UnkDF();
    virtual void UnkE0();
    virtual void UnkE1();
    virtual void UnkE2();
    virtual void UnkE3();
    virtual void UnkE4();
    virtual void UnkE5();
    virtual void UnkE6();
    virtual void UnkE7();
    virtual void UnkE8();
    virtual void UnkE9();
    virtual void UnkEA();
    virtual void UnkEB();
    virtual void UnkEC();
    virtual void UnkED();
    virtual void UnkEE();
    virtual void UnkEF();
    virtual void UnkF0();
    virtual void UnkF1();
    virtual void UnkF2();
    virtual void UnkF3();
    virtual void UnkF4();
    virtual void UnkF5();
    virtual void UnkF6();
    virtual void UnkF7();
    virtual void UnkF8();
    virtual void UnkF9();
    virtual void UnkFA();
    virtual void UnkFB();
    virtual void UnkFC();
    virtual void UnkFD();
    virtual bool IsInCombatOverride();

    uint8_t unk08[0x2f8];
    CombatController* combat;

    bool Actor_IsFightingOrAlarmed();
};

bool CombatActor::Actor_IsFightingOrAlarmed() {
    bool result = false;
    if (IsInCombatOverride()) {
        result = true;
    } else {
        CombatController* controller = combat;
        if (controller && controller->style && controller->style->type == 0x15)
            result = true;
    }
    return result;
}
}   // namespace ns_Actor_IsFightingOrAlarmed

// @f4 0x140d72600
namespace ns_Actor_IsAllowedToSwim {
class BSHandleRefObject : public NiRefObject {};
class TESFile;
template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};
class TESBoundObject;
class ActorMover;
class BGSKeyword;
class MovementControllerNPC;
class TESPackage;
struct __declspec(align(16)) NiPoint3A : public NiPoint3
{
};
template <class T>
class BSTSmartPointer
{
public:
    T* pPtr;  // guess
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource
{
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA;
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;
    bool cNotifying;
};
class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;

struct OBJ_REFR
{
    NiPoint3A Angle;                    // +00 guess
    NiPoint3A Location;                 // +10 guess
    TESBoundObject* pObjectReference;   // +20 guess
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    TESObjectCELL* pParentCell;                  // +B8
    OBJ_REFR data;                               // +C0
    LOADED_REF_DATA* pLoadedData;                // +F0
    BGSInventoryList* pInventoryList;            // +F8
    BSTSmartPointer<ExtraDataList> spExtraList;  // +100
    unsigned short usRefScale;                   // +108
    unsigned char eModelState;                   // +10A
    bool bPredestroyed;                          // +10B
};

class MagicTarget
{
public:
    virtual ~MagicTarget();

    void* pPostUpdateDispelList;  // +08 guess
    unsigned char ucFlags;        // +10 guess
};

class ActorState
{
public:
    virtual ~ActorState();

    unsigned int uiFlags01;  // +08 guess
    unsigned int uiFlags02;  // +0C guess
};

class IPostAnimationChannelUpdateFunctor
{
public:
    virtual ~IPostAnimationChannelUpdateFunctor();
};

class BSMovementDataChangedEvent;
class BSTransformDeltaEvent;
class BSSubGraphActivationUpdate;
class bhkCharacterMoveFinishEvent;
class bhkNonSupportContactEvent;
class bhkCharacterStateChangeEvent;
class MovementMessageUpdateRequestImmediate;
namespace PerkValueEvents { class PerkValueChangedEvent; class PerkEntryUpdatedEvent; }
class ActorCPMEvent;
class BGSLocation;

template <class T, class Owner>
class NiTFlags
{
public:
    T Flags;  // guess

    bool GetBit(T uMask) const { return (Flags & uMask) != 0; }
};

class TESFaction;
class BGSDialogueBranch;
class CastPowerItem;
class Perks;

class TESPackage;
class MiddleLowProcessData;
class MiddleHighProcessData;
class HighProcessData;

class ActorPackage
{
public:
    uint32_t uiUnknown0;            // meaning unknown
    uint32_t uiUnknown4;            // meaning unknown
    TESPackage* pPackage;           // +08 guess
    uint64_t uiUnknown10;           // meaning unknown
    uint32_t uiUnknown18;           // meaning unknown
    uint32_t uiUnknown1C;           // meaning unknown
    float fUnknown20;               // meaning unknown
    uint32_t uiPackageFlags;        // +24, copied from the base package (guess)

    // bit 18: allow swimming (name guessed from the package flag list)
    bool GetAllowSwimming() const { return (uiPackageFlags & 0x40000) != 0; }
};

class AIProcess
{
public:
    MiddleLowProcessData* pMiddleLow;    // +00
    MiddleHighProcessData* pMiddleHigh;  // +08
    HighProcessData* pHigh;              // +10
    ActorPackage CurrentPackage;         // +18
};

class CombatController
{
public:
    bool IsFleeing() const;
};

struct RACE_DATA
{
    uint64_t uiUnknown0;    // meaning unknown
    uint64_t uiUnknown8;    // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint32_t iFlags;        // +20 guess
};

class TESRace
{
public:
    virtual ~TESRace();
    uint64_t uiUnknown8;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    uint64_t uiUnknown58;   // meaning unknown
    uint64_t uiUnknown60;   // meaning unknown
    uint64_t uiUnknown68;   // meaning unknown
    uint64_t uiUnknown70;   // meaning unknown
    uint64_t uiUnknown78;   // meaning unknown
    uint64_t uiUnknown80;   // meaning unknown
    uint64_t uiUnknown88;   // meaning unknown
    uint64_t uiUnknown90;   // meaning unknown
    uint64_t uiUnknown98;   // meaning unknown
    uint64_t uiUnknownA0;   // meaning unknown
    uint64_t uiUnknownA8;   // meaning unknown
    uint64_t uiUnknownB0;   // meaning unknown
    uint64_t uiUnknownB8;   // meaning unknown
    uint64_t uiUnknownC0;   // meaning unknown
    uint64_t uiUnknownC8;   // meaning unknown
    uint64_t uiUnknownD0;   // meaning unknown
    uint64_t uiUnknownD8;   // meaning unknown
    uint64_t uiUnknownE0;   // meaning unknown
    uint64_t uiUnknownE8;   // meaning unknown
    uint64_t uiUnknownF0;   // meaning unknown
    uint64_t uiUnknownF8;   // meaning unknown
    uint64_t uiUnknown100;   // meaning unknown
    uint64_t uiUnknown108;   // meaning unknown
    uint64_t uiUnknown110;   // meaning unknown
    uint64_t uiUnknown118;   // meaning unknown
    uint64_t uiUnknown120;   // meaning unknown
    uint64_t uiUnknown128;   // meaning unknown
    uint64_t uiUnknown130;   // meaning unknown
    uint64_t uiUnknown138;   // meaning unknown
    uint64_t uiUnknown140;   // meaning unknown
    uint64_t uiUnknown148;   // meaning unknown
    uint64_t uiUnknown150;   // meaning unknown
    uint64_t uiUnknown158;   // meaning unknown
    uint64_t uiUnknown160;   // meaning unknown
    uint64_t uiUnknown168;   // meaning unknown
    uint64_t uiUnknown170;   // meaning unknown
    uint64_t uiUnknown178;   // meaning unknown
    RACE_DATA Data;          // +180

    // flag names guessed from the race flag list (bit 6 swims, 7 flies, 8 walks, 11 no combat in water)
    bool GetSwims() const { return (Data.iFlags & 0x40) != 0; }
    bool GetFlies() const { return (Data.iFlags & 0x80) != 0; }
    bool GetWalks() const { return (Data.iFlags & 0x100) != 0; }
    bool GetNoCombatInWater() const { return (Data.iFlags & 0x800) != 0; }
    bool CanCombatInWater() const
    {
        bool bCan = false;
        if (GetSwims())
            bCan = !GetNoCombatInWater();
        return bCan;
    }
};

class Actor : public TESObjectREFR,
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
    NiTFlags<unsigned int, Actor> m_uFlags;  // +2D0
    float fUpdateTargetTimer;                // +2D4
    NiPoint3 EditorLocCoord;                 // +2D8
    NiPoint3 EditorLocRot;                   // +2E4
    TESForm* pEditorLocForm;                 // +2F0
    BGSLocation* pEditorLocation;            // +2F8
    AIProcess* pCurrentProcess;   // +300
    ActorMover* pActorMover;
    BGSKeyword* pSpeakingAnimArchType;
    BSTSmartPointer<MovementControllerNPC> spMovementController;
    TESPackage* pInitialPackage;
    CombatController* pCombatController;  // +328
    TESFaction* pVendorFaction;  // +330
    // +338 AVStorage (56 bytes, ActorValueStorage)
    uint64_t uiUnknown338;  // meaning unknown
    uint64_t uiUnknown340;  // meaning unknown
    uint64_t uiUnknown348;  // meaning unknown
    uint64_t uiUnknown350;  // meaning unknown
    uint64_t uiUnknown358;  // meaning unknown
    uint64_t uiUnknown360;  // meaning unknown
    uint64_t uiUnknown368;  // meaning unknown
    BGSDialogueBranch* pExclusiveBranch;  // +370
    uint32_t eCriticalStage;  // +378 ACTOR_CRITICAL_STAGE, simplified to its 4 bytes
    uint32_t hDialogueItemTarget;  // +37C BSPointerHandle, simplified to its 4 bytes
    uint32_t hCurrentCombatTarget;  // +380 BSPointerHandle, simplified to its 4 bytes
    uint32_t hMyKiller;  // +384 BSPointerHandle, simplified to its 4 bytes
    float fCheckMyDeadBodyTimer;  // +388
    float fVoiceTimer;  // +38C
    float fVoiceLengthTotal;  // +390
    float fUnderWaterTimer;  // +394
    int iThiefCrimeStamp;  // +398
    int iActionValue;  // +39C
    float fTimeronAction;  // +3A0
    uint32_t fCalculateVendorFactionTimer;  // +3A4 AITimeStamp, simplified to its 4 bytes
    unsigned int iIntimidateBribeDayStamp;  // +3A8
    float fEquippedWeight;  // +3AC
    // +3B0 AddedSpellsA (24 bytes, BSTSmallArray)
    uint64_t uiUnknown3B0;  // meaning unknown
    uint64_t uiUnknown3B8;  // meaning unknown
    uint64_t uiUnknown3C0;  // meaning unknown
    // +3C8 pMagicCastersA (32 bytes, ActorMagicCaster*[32B])
    uint64_t uiUnknown3C8;  // meaning unknown
    uint64_t uiUnknown3D0;  // meaning unknown
    uint64_t uiUnknown3D8;  // meaning unknown
    uint64_t uiUnknown3E0;  // meaning unknown
    // +3E8 pSelectedSpell (32 bytes, MagicItem*[32B])
    uint64_t uiUnknown3E8;  // meaning unknown
    uint64_t uiUnknown3F0;  // meaning unknown
    uint64_t uiUnknown3F8;  // meaning unknown
    uint64_t uiUnknown400;  // meaning unknown
    CastPowerItem* pCastPowerItems;  // +408
    TESForm* pSelectedPower;  // +410
    TESRace* pRace;  // +418
    Perks* pPerks;  // +420
    void* spBiped;  // +428 BSTSmartPointer<BipedAnim> simplified
    uint32_t AddingToOrRemovingFromScene;  // +430 BSNonReentrantSpinLock, simplified to its 4 bytes
    // +434 PerkArrayLock (8 bytes, BSReadWriteLock)
    uint32_t uiUnknown434;  // meaning unknown
    uint32_t uiUnknown438;  // meaning unknown
    unsigned int uiFlags;  // +43C
    unsigned int uiMoreFlags;  // +440

    bool IsFightingOrAlarmed() const;
    bool IsAllowedToSwim() const;

    // name guessed: bit test on uiMoreFlags
    bool IsMoreFlagSet(unsigned int uiMask) const { return (uiMoreFlags & uiMask) != 0; }
};

// src: PC_PDB_2019 0x140d72600
bool Actor::IsAllowedToSwim() const
{
    bool bResult = pRace->GetSwims();

    if (m_uFlags.GetBit(0x40000) || IsMoreFlagSet(0x800) ||
        (!pRace->GetWalks() && bResult && !pRace->GetFlies()))
    {
        bResult = true;
    }
    else if (IsFightingOrAlarmed())
    {
        if (pCombatController && !pRace->CanCombatInWater() && !pCombatController->IsFleeing())
            bResult = false;
    }
    else if (bResult)
    {
        if (pCurrentProcess && pCurrentProcess->CurrentPackage.pPackage)
        {
            const ActorPackage* pActorPackage = &pCurrentProcess->CurrentPackage;
            if (pActorPackage)
                bResult = pActorPackage->GetAllowSwimming();
        }
    }
    return bResult;
}
}   // namespace ns_Actor_IsAllowedToSwim

// @f4 0x140d72700
namespace ns_Actor_ShouldSwimAtSurface {
typedef uint64_t (*StoredCallback1)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback2)(uint64_t, uint64_t, uint64_t);
extern uint64_t KeywordActorTypeDogDO_SC_pForm;
uint64_t BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();

uint8_t Actor_ShouldSwimAtSurface(int64_t argument1)

{
  char value1;
  int64_t value2;

  value2 = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
  value1 = (char)((*reinterpret_cast<const StoredCallback1*>((*(int64_t *)(argument1 + 0x50) + 8)))((uint64_t)(argument1 + 0x50), (uint64_t)(*(uint64_t *)(value2 + 0x660)), (uint64_t)(0)));
  if (value1 == '\0') {
    value1 = (char)((*reinterpret_cast<const StoredCallback2*>((*(int64_t *)(argument1 + 0x50) + 8)))((uint64_t)(argument1 + 0x50), (uint64_t)(KeywordActorTypeDogDO_SC_pForm), (uint64_t)(0)));
    if (value1 == '\0') {
      return 0;
    }
  }
  return 1;
}
}   // namespace ns_Actor_ShouldSwimAtSurface

// @f4 0x140d72760
namespace ns_Actor_CanWarpOnPathFailure {
extern char* NoPathFailureWarpingKeyword_SC_pForm;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool Actor_CanWarpOnPathFailure(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x50));
    char* value2 = NoPathFailureWarpingKeyword_SC_pForm;
    uint8_t result3 = (*reinterpret_cast<uint8_t (***)(char*, char*, uint32_t)>((arg0 + 0x50)))[1]((arg0 + 0x50), value2, 0);
    bool value4 = result3 == 0;
    return value4;
}
}   // namespace ns_Actor_CanWarpOnPathFailure

// @f4 0x140d72790
namespace ns_Actor_IsAllowedToFall {
// Resolves the object behind +0x300 (its +0x20 member, or ExtraDataList_GetPackageExtra of +0x100 when that is missing or fails
// TESPackage_IsInterruptPackage) and reports whether its flag bit 19 is set. Real name unknown.

struct FlaggedObject
{
    bool HasFlag19() const { return (flags >> 19) & 1; }

    char unk00[0x20];
    uint32_t flags;   // 20
};

struct Holder300
{
    char unk00[0x20];
    FlaggedObject* object;   // 20
};

bool TESPackage_IsInterruptPackage(FlaggedObject* object);
FlaggedObject* ExtraDataList_GetPackageExtra(void* source);

struct ObjectD72790
{
    bool Actor_IsAllowedToFall();

    char unk000[0x100];
    void* source;          // 100
    char unk108[0x300 - 0x108];
    Holder300* holder;     // 300
};

bool ObjectD72790::Actor_IsAllowedToFall()
{
    bool result = false;
    if (holder) {
        FlaggedObject* object = holder->object;
        if (!object || TESPackage_IsInterruptPackage(object))
            object = ExtraDataList_GetPackageExtra(source);
        if (object && object->HasFlag19())
            result = true;
    }
    return result;
}
}   // namespace ns_Actor_IsAllowedToFall

// @f4 0x140d72820
namespace ns_Actor_IsWaiting {
enum PROCEDURE { kProcedureWait = 12 };

class TESPackage
{
public:
    enum { kNoProcedureType = -1 };
    char formData[0x20];
    uint32_t : 16;
    uint32_t waiting : 1;
    uint32_t : 15;
    char packageData[0x9c];
    int procedureType;
};

class AIProcess
{
public:
    int GetProcedureIndexRunning() const;
};

// The running package can override the process's current package.
extern "C" TESPackage* AIProcess_GetPackageThatIsRunning_AIProcess_2(AIProcess* process);
// Procedure sequences indexed by package procedure type.
extern "C" const PROCEDURE* Procedure_Action[];

class Actor
{
public:
    bool IsWaiting();
private:
    char actorData[0x300];
    AIProcess* pCurrentProcess;
};

// src: PC_PDB_2019 0x140d72820
bool Actor::IsWaiting()
{
    if (pCurrentProcess) {
        const TESPackage* package = AIProcess_GetPackageThatIsRunning_AIProcess_2(pCurrentProcess);
        if (package) {
            const int procedureType = package->procedureType;
            if (procedureType != TESPackage::kNoProcedureType && (package->waiting ||
                Procedure_Action[procedureType][pCurrentProcess->GetProcedureIndexRunning()] == kProcedureWait))
                return true;
        }
    }
    return false;
}
}   // namespace ns_Actor_IsWaiting

// @f4 0x140d728a0
namespace ns_Actor_IsEating {
// The base object: its form type at +0x24 and a table row index at +0xc0.
struct BaseObject
{
    char pad00[0x24];
    uint8_t formType;       // 0x24
    char pad25[0xc0 - 0x25];
    int32_t row;            // 0xc0
};

struct Item
{
    // The base object when it is of form type 3, else null.
    BaseObject* GetTypedBase() const { return base && base->formType == 3 ? base : 0; }

    char pad00[0x20];
    BaseObject* base;     // 0x20
};

bool AIProcess_GetEating(Item* item);
int32_t AIProcess_GetProcedureIndexRunning(Item* item);

extern int32_t* Procedure_Action[];

struct Owner
{
    bool Actor_IsEating();

    char pad000[0x300];
    Item* item;   // 0x300
};

// True when the held item passes AIProcess_GetEating, or when its base is of form type 3 and its table entry is 5.
bool Owner::Actor_IsEating()
{
    if (item)
    {
        bool result = AIProcess_GetEating(item);
        if (!result)
        {
            if (BaseObject* typed = item->GetTypedBase())
            {
                int32_t row = typed->row;
                if (Procedure_Action[row][AIProcess_GetProcedureIndexRunning(item)] == 5)
                    result = true;
                return result;
            }
        }
        return result;
    }
    return false;
}
}   // namespace ns_Actor_IsEating

// @f4 0x140d72930
namespace ns_Actor_IsJumping {
struct Actor;

struct ActorVTable
{
    uint8_t pad0[0x2d0];
    bool (*check)(Actor*);
};

struct ReleaseObject
{
    void** vtable;
    long refCount;
};

struct ControllerContext
{
    uint8_t pad0[0x2a0];
    uint8_t stateContext;
};

struct Actor
{
    uint8_t pad0[0x20];
    void** refVtable;
    long refCount;
    uint8_t pad2c[0x2d4];
    void* aiProcess;

    bool IsJumping();
};

extern "C" bool Actor_GetControllingActor_NiPointer_Actor(Actor*, Actor**);
extern "C" ControllerContext* AIProcess_GetCharController(void*);
extern "C" int hknpCharacterContext_getState(void*);

bool Actor::IsJumping()
{
    bool bJumping = false;
    Actor* controller = 0;
    if (Actor_GetControllingActor_NiPointer_Actor(this, &controller))
    {
        bool bState = false;
        if (controller->aiProcess != 0)
        {
            ControllerContext* context = AIProcess_GetCharController(controller->aiProcess);
            if (context == 0)
                goto L_false;
            void* stateContext = &context->stateContext;
            if (hknpCharacterContext_getState(stateContext) == 2)
                goto L_true;
            if (hknpCharacterContext_getState(stateContext) == 1)
                goto L_true;
            if (hknpCharacterContext_getState(stateContext) != 6)
                goto L_false;
            if (((ActorVTable*)*(void**)this)->check(this))
                goto L_false;
        }
        else
        {
            goto L_false;
        }
    L_true:
        bState = true;
        goto L_after;
    L_false:
        bState = false;
    L_after:
        bJumping = bState;
    }
    if (controller != 0)
    {
        ReleaseObject* ref = (ReleaseObject*)((uint8_t*)controller + 0x20);
        long oldCount = _InterlockedExchangeAdd(&ref->refCount, -1) - 1;
        if ((oldCount & 0x3ff) == 0)
            ((void (**)(ReleaseObject*))ref->vtable)[1](ref);
    }
    return bJumping;
}
}   // namespace ns_Actor_IsJumping

// @f4 0x140d72a90
namespace ns_Actor_IsSurfacing {
struct Owner
{
    char unk000[0x300];
    void* linkedObject;
};

struct LinkedObject
{
    char unk00[0x24];
    uint8_t kind;
};

LinkedObject* AIProcess_GetPackageThatIsRunning_AIProcess_2(void* object);

bool Actor_IsSurfacing(Owner* owner)
{
    bool result = false;
    void* object = owner->linkedObject;
    if (object != 0)
    {
        LinkedObject* linked = AIProcess_GetPackageThatIsRunning_AIProcess_2(object);
        if (linked != 0)
        {
            if (linked->kind == 0x1d)
                result = true;
        }
    }
    return result;
}
}   // namespace ns_Actor_IsSurfacing

// @f4 0x140d72c90
namespace ns_Actor_ShouldSkipFallOutBehavior {
struct PackageFlags {
    void *owner, *active;
    char packageData[0x18];
    unsigned short flags;
    bool blocked(unsigned bit) const { return (flags >> bit) & 1; }
};
struct ActorProcess {
    char processState[0x18];
    PackageFlags package;
};
struct Actor;
struct ActorMethods {
    void *slots[0x2e0 / sizeof(void*)];
    void *(*getTarget)(Actor *);
};
struct Actor {
    const ActorMethods *methods;
    char referenceState[0x2f8];
    ActorProcess *process;
    char actorState[0x43e - 0x308];
    unsigned char flags;
    char playerState[0xe01 - 0x43f];
    unsigned char playerFlags;
};
extern Actor *pPlayer_2;
extern bool AIProcess_GetCommandState(ActorProcess *);
extern PackageFlags *AIProcess_GetActorPackageThatIsRunning(ActorProcess *);
extern bool Actor_IsFollowing_Actor(Actor *, Actor *);

bool Actor_ShouldSkipFallOutBehavior(Actor *actor, int action) {
    bool allowed = false;
    if (actor->process && AIProcess_GetCommandState(actor->process))
        allowed = true;
    else if (actor->process) {
        PackageFlags *package = actor->process->package.active ? &actor->process->package : 0;
        if (actor->flags & 1)
            package = AIProcess_GetActorPackageThatIsRunning(actor->process);
        if (package) {
            switch (action) {
            case 0:
                if (!package->blocked(0))
                    allowed = true;
                break;
            case 1:
                if (!package->blocked(1))
                    allowed = true;
                break;
            case 2:
                if (!package->blocked(2))
                    allowed = true;
                break;
            case 3:
                if (!package->blocked(3))
                    allowed = true;
                break;
            case 4:
                if (!package->blocked(4))
                    allowed = true;
                break;
            case 5:
                if (!package->blocked(5))
                    allowed = true;
                break;
            case 6:
                if (!package->blocked(6))
                    allowed = true;
                break;
            case 7:
                if (!package->blocked(7) || (!package->blocked(10) && pPlayer_2->methods->getTarget(pPlayer_2)) ||
                    (Actor_IsFollowing_Actor(actor, pPlayer_2) && (pPlayer_2->playerFlags & 0x80)))
                    allowed = true;
                break;
            case 8:
                if (!package->blocked(8))
                    allowed = true;
                break;
            case 9:
                if (!package->blocked(9))
                    allowed = true;
                break;
            }
        } else {
            allowed = false;
        }
    }
    return allowed;
}
}   // namespace ns_Actor_ShouldSkipFallOutBehavior

// @f4 0x140d72f00
namespace ns_Actor_GetCurrentScene {
// Reasoned: TESObjectREFR_GetCurrentScene while bit 3 of the flags at 0x2d0 is set, else NULL.
struct Actor_GetCurrentScene_Object
{
    void* TESObjectREFR_GetCurrentScene();
    void* Actor_GetCurrentScene();
    bool IsBit3() const { return ((flags >> 3) & 1) ? true : false; }

    uint8_t  unk000[0x2d0];
    uint32_t flags; // 0x2d0
};

void* Actor_GetCurrentScene_Object::Actor_GetCurrentScene()
{
    if (IsBit3())
        return TESObjectREFR_GetCurrentScene();
    return NULL;
}
}   // namespace ns_Actor_GetCurrentScene

// @f4 0x140d73610
namespace ns_Actor_GetIntimidatedbyPlayer {
uint64_t AIProcess_GetPackedDate();

uint8_t Actor_GetIntimidatedbyPlayer(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x3a8);
    if (!(value1 == 0x7fffffff)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x43c);
        if (!((static_cast<uint8_t>((value2 >> 10)) & 1) != 0)) {
            const uint64_t callResult1 = AIProcess_GetPackedDate();
            const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg1 + 0x3a8);
            if (!(static_cast<uint32_t>(callResult1) > value4)) {
                return 1;
            }
            *reinterpret_cast<uint32_t*>(arg1 + 0x3a8) = 0x7fffffff;
            return 0;
        }
        return 0;
    }
    return 0;
}
}   // namespace ns_Actor_GetIntimidatedbyPlayer

// @f4 0x140d73660
namespace ns_Actor_SetIntimidatedbyPlayer {
extern "C" int32_t AIProcess_iCurrentGameYear;
extern "C" int8_t AIProcess_cCurrentGameDay;
extern "C" int32_t iAINumberDaysToStayIntimidated_uValue_str;
extern "C" int32_t AIProcess_eCurrentGameMonth;

extern "C" void Actor_SetIntimidatedbyPlayer(void* self, uint8_t flag)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<uint32_t*>(p + 0x43C) &= 0xFFFFFBFFU;
    if (flag != 0) {
        int32_t edx = AIProcess_iCurrentGameYear;
        int32_t eax = AIProcess_cCurrentGameDay;
        eax += iAINumberDaysToStayIntimidated_uValue_str;
        edx <<= 4;
        edx |= AIProcess_eCurrentGameMonth;
        edx <<= 9;
        edx |= eax;
        *reinterpret_cast<uint32_t*>(p + 0x3A8) = edx;
    } else {
        *reinterpret_cast<uint32_t*>(p + 0x3A8) = 0x7FFFFFFF;
    }
}
}   // namespace ns_Actor_SetIntimidatedbyPlayer

// @f4 0x140d736b0
namespace ns_Actor_GetBribedbyPlayer {
uint64_t AIProcess_GetPackedDate();

uint8_t Actor_GetBribedbyPlayer(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x3a8);
    if (!(value1 == 0x7fffffff)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x43c);
        if (!((static_cast<uint8_t>((value2 >> 10)) & 1) == 0)) {
            const uint64_t callResult1 = AIProcess_GetPackedDate();
            const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg1 + 0x3a8);
            if (!(static_cast<uint32_t>(callResult1) > value4)) {
                return 1;
            }
            *reinterpret_cast<uint32_t*>(arg1 + 0x43c) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x43c) & 0xfffffbffu);
            *reinterpret_cast<uint32_t*>(arg1 + 0x3a8) = 0x7fffffff;
            return 0;
        }
        return 0;
    }
    return 0;
}
}   // namespace ns_Actor_GetBribedbyPlayer

// @f4 0x140d73710
namespace ns_Actor_SetBribedbyPlayer {
extern "C" int AIProcess_iCurrentGameYear;
extern "C" char AIProcess_cCurrentGameDay;
extern "C" int iAINumberDaysToStayBribed_uValue_str;
extern "C" int AIProcess_eCurrentGameMonth;

struct Cls {
    uint8_t unk00[0x3a8];
    uint32_t f3a8;
    uint8_t unk3ac[0x90];
    uint32_t f43c;
};

extern "C" void Actor_SetBribedbyPlayer(Cls* self, uint8_t flag)
{
    if (flag) {
        self->f43c |= 0x400;
        int edx = AIProcess_iCurrentGameYear;
        int eax = AIProcess_cCurrentGameDay;
        eax += iAINumberDaysToStayBribed_uValue_str;
        edx <<= 4;
        edx |= AIProcess_eCurrentGameMonth;
        edx <<= 9;
        edx |= eax;
        self->f3a8 = static_cast<uint32_t>(edx);
    } else {
        self->f43c &= 0xFFFFFBFF;
        self->f3a8 = 0x7FFFFFFF;
    }
}
}   // namespace ns_Actor_SetBribedbyPlayer

// @f4 0x140d73a00
namespace ns_Actor_GetCharController {
struct Part;
int AIProcess_GetCharController(Part* part);

// An object with an optional part at +0x300.  src: reasoned name
struct Owner {
    char unknown000[0x300];
    Part* part;

    int Actor_GetCharController();
};

// Hands the part on when there is one.
int Owner::Actor_GetCharController()
{
    if (part)
        return AIProcess_GetCharController(part);
    return 0;
}
}   // namespace ns_Actor_GetCharController

// @f4 0x140d73a20
namespace ns_Actor_EnableCollision {
class CFilter
{
public:
	CFilter() {}
	CFilter(const CFilter& arFilter) : uiFilter(arFilter.uiFilter) {}

	unsigned int GetLayer() const { return uiFilter & 0x7f; }

	unsigned int uiFilter;
};

class bhkNPCollisionObject
{
public:
	CFilter GetCollisionFilterInfo() const;
};

class bhkCharacterController
{
public:
	void SetNoSim(bool abNoSim);
};

class AIProcess
{
public:
	bhkCharacterController* GetCharController();
};

class TaskQueueInterface
{
public:
	void QueueHavokCollisionFilterChange(bhkNPCollisionObject* apObject, unsigned int auiFilter);
};

// The task queue singleton (no symbol yet).
extern TaskQueueInterface* TaskQueueInterface_pInstance_global;

class MagicTarget
{
public:
	virtual ~MagicTarget();

	unsigned char pad08[0x18 - 8];
};

class ActorState
{
public:
	virtual void Pad00();
	virtual void Pad01();
	virtual void Pad02();
	virtual void Pad03();
	virtual void Pad04();
	virtual void Pad05();
	virtual void Pad06();
	virtual void Pad07();
	virtual void Pad08();
	virtual void Pad09();
	virtual void Pad0a();
	virtual void Pad0b();
	virtual void Pad0c();
	virtual void Pad0d();
	virtual void Pad0e();
	virtual void Pad0f();
	virtual void Pad10();
	virtual void Pad11();
	virtual void Pad12();
	virtual void Pad13();
	virtual void Pad14();
	virtual void Pad15();
	virtual void Pad16();
	virtual void Pad17();
	virtual void Pad18();
	virtual void Pad19();
	virtual void Pad1a();
	virtual void Pad1b();
	virtual void Pad1c();
	virtual void Pad1d();
	virtual void Pad1e();
	virtual void Pad1f();
	virtual void Pad20();
	virtual void Pad21();
	virtual void Pad22();
	virtual void Pad23();
	// vtable slot 36 (+0x120); returns nonzero while the actor is in a state that keeps collision off. Real name unconfirmed.
	virtual int VFunc24() const;

	unsigned char pad08[0x10 - 8];
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
	void EnableCollision() const;

	unsigned char pad138[0x300 - 0x138];
	AIProcess* currentProcess;
};

enum COL_LAYER
{
	COL_LAYER_CHARCONTROLLER = 30
};

// src: PC_PDB_2019 0x140d73a20
void Actor::EnableCollision() const
{
	if (currentProcess)
	{
		bhkCharacterController* controller = currentProcess->GetCharController();
		if (controller)
		{
			controller->SetNoSim(false);
			if (!VFunc24())
			{
				bhkNPCollisionObject* collisionObject = reinterpret_cast<bhkNPCollisionObject*>(controller);
				CFilter filter = collisionObject->GetCollisionFilterInfo();
				if (filter.GetLayer() == COL_LAYER_CHARCONTROLLER)
				{
					filter.uiFilter &= ~0x8000u;
				}
				TaskQueueInterface_pInstance_global->QueueHavokCollisionFilterChange(collisionObject, filter.uiFilter);
			}
		}
	}
}
}   // namespace ns_Actor_EnableCollision

// @f4 0x140d73ab0
namespace ns_Actor_DisableCollision {
struct Delegate {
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
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual int unk120();
};

struct Owner {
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
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    Delegate delegate;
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
    uint64_t unk190;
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
    uint64_t unk2f0;
    uint64_t unk2f8;
    void* subObject;
};

struct Worker {
    uint64_t unk00;
};

extern void* TaskQueueInterface_pInstance;

Worker* AIProcess_GetCharController(void* subObject);
void bhkCharacterController_SetNoSim(Worker* worker, bool enabled);
void bhkNPCollisionObject_GetCollisionFilterInfo(Worker* worker, uint32_t* outFlags);
void TaskQueueInterface_QueueHavokCollisionFilterChange(void* global, Worker* worker, uint32_t flags);

void Actor_DisableCollision(Owner* object)
{
    void* subObject = object->subObject;
    if (subObject == 0)
        return;

    Worker* worker = AIProcess_GetCharController(subObject);
    if (worker == 0)
        return;

    bhkCharacterController_SetNoSim(worker, true);

    if (object->delegate.unk120() != 0)
        return;

    uint32_t flags;
    bhkNPCollisionObject_GetCollisionFilterInfo(worker, &flags);
    if ((flags & 0x7f) == 0x1e)
        flags |= 0x8000;
    TaskQueueInterface_QueueHavokCollisionFilterChange(TaskQueueInterface_pInstance, worker, flags);
}
}   // namespace ns_Actor_DisableCollision

// @f4 0x140d73b40
namespace ns_Actor_StartFloating {
char* AIProcess_GetCharController(char*);
void bhkCharacterController_SetTrueState(char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void Actor_StartFloating(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x300));
    if (value1 != 0) {
        char* result2 = AIProcess_GetCharController(value1);
        if (result2 != 0) {
            bhkCharacterController_SetTrueState(result2, 6);
        }
        return;
    }
}
}   // namespace ns_Actor_StartFloating

// @f4 0x140d73b80
namespace ns_Actor_StopFloating {
extern "C" void* AIProcess_GetCharController(void* self);
extern "C" uint32_t GetCCWantState_Actor(void* self);
extern "C" void bhkCharacterController_SetTrueState(void* self, uint32_t value);

extern "C" void Actor_StopFloating(void* self)
{
    void* obj = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x300);
    if (obj != nullptr) {
        void* result = AIProcess_GetCharController(obj);
        if (result != nullptr) {
            uint32_t value = GetCCWantState_Actor(self);
            bhkCharacterController_SetTrueState(result, value);
        }
    }
}
}   // namespace ns_Actor_StopFloating

// @f4 0x140d73bd0
namespace ns_Actor_GetRagdollPenetrationUtil {
struct Part;
bool AIProcess_GetRagdollPenetrationUtil(Part* part);

// An object with an optional part at +0x300.  src: reasoned name
struct Owner {
    char unknown000[0x300];
    Part* part;

    bool Actor_GetRagdollPenetrationUtil();
};

// Hands the part on when there is one.
bool Owner::Actor_GetRagdollPenetrationUtil()
{
    if (part)
        return AIProcess_GetRagdollPenetrationUtil(part);
    return false;
}
}   // namespace ns_Actor_GetRagdollPenetrationUtil

// @f4 0x140d73bf0
namespace ns_Actor_SetAvoidanceDisabled {
class Actor;

// src: RTTI (slot 200 of Actor's vtable, shared with 1 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void Actor_SetAvoidanceDisabled(Actor* object)
{
}
}   // namespace ns_Actor_SetAvoidanceDisabled

// @f4 0x140d73c00
namespace ns_Actor_CheckHighDetail {
class TESObjectREFR
{
public:
    float GetDistanceSqFromPoint(const NiPoint3& akPoint) const;

    char pad00[0xd0];
    NiPoint3 data_pos;      // 0xd0
};

class TESRace
{
public:
    char pad00[0x1ac];
    int iSize;              // 0x1ac
};

class Actor : public TESObjectREFR
{
public:
    unsigned int CheckHighDetail();

    char pad0dc[0x418 - 0xdc];
    TESRace* pRace;         // 0x418
};

extern TESObjectREFR* pPlayer_2;        // PlayerCharacter::pSingleton
extern const float fAIMaxLargeCreatureHeadTrackDistance_uValue_str;
extern const float fAIMaxHeadTrackDistanceFromPC_uValue_str;

// src: PC_PDB_2019 0x140d73c00
unsigned int Actor::CheckHighDetail()
{
    float fDist = GetDistanceSqFromPoint(pPlayer_2->data_pos);
    float fRange = pRace->iSize == 3 ? fAIMaxLargeCreatureHeadTrackDistance_uValue_str : fAIMaxHeadTrackDistanceFromPC_uValue_str;
    return fRange * fRange >= fDist;
}
}   // namespace ns_Actor_CheckHighDetail

// @f4 0x140d73d30
namespace ns_Actor_InitLastTimeProcessed {
struct Part;

// An object holding an optional part at +0x300.  src: reasoned name
struct Owner {
    char unknown000[0x300];
    Part* part;
};

void AIProcess_ComputeLastTimeProcessed(Part* part);

// Passes the part on when there is one.
void Actor_InitLastTimeProcessed(Owner* owner)
{
    if (owner->part)
        AIProcess_ComputeLastTimeProcessed(owner->part);
}
}   // namespace ns_Actor_InitLastTimeProcessed

// @f4 0x140d73d50
namespace ns_Actor_IsTalking {
struct Object;

struct Object
{
	char pad00[0x2d0];
	unsigned int u2d0;
	char pad2d4[0xb8];
	float f38c;
};

unsigned char Actor_IsTalking(Object* apThis)
{
	unsigned int v0 = apThis->u2d0;
	unsigned int v1 = v0 >> 8;
	if (((unsigned char)(v1) & 1))
	{
	if (((unsigned char)(v0 >> 7) & 1))
	{
	if (0.0f >= apThis->f38c)
	{
	return 0;
	}
	}
	}
	return 1;
}
}   // namespace ns_Actor_IsTalking

// @f4 0x140d73d80
namespace ns_Actor_Disable {
extern "C" void* TESObjectREFR_pPlayerRefr;
extern "C" void* TaskQueueInterface_pInstance;
extern "C" void TaskQueueInterface_QueueDisableReference(void* self, void* obj);

extern "C" void Actor_Disable(void* self)
{
    if (self == TESObjectREFR_pPlayerRefr) {
        return;
    }
    uint32_t flags = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
    uint8_t bit = static_cast<uint8_t>(flags >> 0xB);
    if (bit & 1) {
        return;
    }
    TaskQueueInterface_QueueDisableReference(TaskQueueInterface_pInstance, self);
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x440) |= 0x400;
}
}   // namespace ns_Actor_Disable

// @f4 0x140d73dd0
namespace ns_Actor_GetCurrentProcessType {
extern "C" uint32_t Actor_GetCurrentProcessType(void* rcx)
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
}   // namespace ns_Actor_GetCurrentProcessType

// @f4 0x140d73df0
namespace ns_Actor_SetAlert {
struct Part;

// An object holding an optional part at +0x300.  src: reasoned name
struct Owner {
    char unknown000[0x300];
    Part* part;
};

void AIProcess_SetAlert(Part* part);

// Passes the part on when there is one.
void Actor_SetAlert(Owner* owner)
{
    if (owner->part)
        AIProcess_SetAlert(owner->part);
}
}   // namespace ns_Actor_SetAlert

// @f4 0x140d73e10
namespace ns_Actor_GetAlert {
struct Part;
bool AIProcess_GetAlert(Part* part);

// An object with an optional part at +0x300.  src: reasoned name
struct Owner {
    char unknown000[0x300];
    Part* part;

    bool Actor_GetAlert();
};

// Hands the part on when there is one.
bool Owner::Actor_GetAlert()
{
    if (part)
        return AIProcess_GetAlert(part);
    return false;
}
}   // namespace ns_Actor_GetAlert

// @f4 0x140d73e30
namespace ns_Actor_GetAlertSearch {
extern int* Procedure_Action[];

struct Actor;
struct TESPackage;
struct AIProcess;
extern int AIProcess_GetProcedureIndexRunning(AIProcess* process);

struct TESPackage
{
    char gap0[0x24];
    unsigned char cPackType;
    char gap25[0x9b];
    int ePROCEDURE_TYPE;
};

struct CurrentPackageType
{
    char gap0[0x20];
    TESPackage* pPackage;
};

struct AIProcess
{
    CurrentPackageType CurrentPackage;
};

struct ActorProc
{
    char gap0[0x300];
    AIProcess* pCurrentProcess;
};

// Actor::GetAlertSearch  // src: PDB 1.10.155
bool Actor_GetAlertSearch(ActorProc* thisActor)
{
    bool found = false;
    AIProcess* process = thisActor->pCurrentProcess;
    if (process != nullptr)
    {
        TESPackage* package = process->CurrentPackage.pPackage;
        if (package != nullptr && package->cPackType == 30)
        {
            int procType = package->ePROCEDURE_TYPE;
            int runIndex = AIProcess_GetProcedureIndexRunning(process);
            if (Procedure_Action[procType][runIndex] == 0x2f)
                found = true;
        }
    }
    return found;
}
}   // namespace ns_Actor_GetAlertSearch

// @f4 0x140d73ea0
namespace ns_Actor_UpdateCombatData {
struct Object;
struct Object2;

struct Object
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
    virtual void vf161();
    virtual void vf162();
    virtual void vf163();
    virtual void vf164();
    virtual void vf165();
    virtual void vf166();
    virtual void vf167();
    virtual void vf168();
    virtual void vf169();
    virtual void vf170();
    virtual void vf171();
    virtual void vf172();
    virtual void vf173();
    virtual void vf174();
    virtual void vf175();
    virtual void vf176();
    virtual void vf177();
    virtual void vf178();
    virtual void vf179();
    virtual void vf180();
    virtual void vf181();
    virtual void vf182();
    virtual void vf183();
    virtual void vf184();
    virtual void vf185();
    virtual void vf186();
    virtual void vf187();
    virtual void vf188();
    virtual void vf189();
    virtual void vf190();
    virtual void vf191();
    virtual void vf192();
    virtual void vf193();
    virtual void vf194();
    virtual void vf195();
    virtual void vf196();
    virtual void vf197();
    virtual void vf198();
    virtual void vf199();
    virtual void vf200();
    virtual void vf201();
    virtual void vf202();
    virtual void vf203();
    virtual void vf204();
    virtual void vf205();
    virtual void vf206();
    virtual void vf207();
    virtual void vf208();
    virtual void vf209();
    virtual void vf210();
    virtual void vf211();
    virtual void vf212();
    virtual void vf213();
    virtual void vf214();
    virtual void vf215();
    virtual void vf216();
    virtual void vf217();
    virtual void vf218();
    virtual void vf219();
    virtual void vf220();
    virtual void vf221();
    virtual void vf222();
    virtual void vf223();
    virtual void vf224();
    virtual void vf225();
    virtual void vf226();
    virtual void vf227();
    virtual void vf228();
    virtual void vf229();
    virtual void vf230();
    virtual void vf231();
    virtual void vf232();
    virtual void vf233();
    virtual void vf234();
    virtual void vf235();
    virtual void vf236();
    virtual void vf237();
    virtual void vf238();
    virtual void vf239();
    virtual void vf240();
    virtual void vf241();
    virtual void vf242();
    virtual void vf243();
    virtual void vf244();
    virtual void vf245();
    virtual void vf246();
    virtual void vf247();
    virtual void vf248();
    virtual void vf249();
    virtual void vf250();
    virtual void vf251();
    virtual void vf252();
    virtual void vf253();
    virtual unsigned char vf254();
    uint8_t pad8[0x2c8];
    int m2d0; // +0x2d0
    uint8_t pad2d4[0x54];
    Object2* m328; // +0x328
    uint8_t pad330[0x50];
    int m380; // +0x380
};

struct Object2
{
    uint8_t pad0[0x6c];
    int m6c; // +0x6c
};

unsigned char CombatController_IsSearching(void*);

void Actor_UpdateCombatData(Object* apArg1)
{
    if (apArg1->vf254() != 0)
    {
        if (apArg1->m328 == 0)
        {
            return;
        }
        void* value = apArg1->m328;
        apArg1->m380 = apArg1->m328->m6c;
        if (CombatController_IsSearching(value) != 0)
        {
            apArg1->m2d0 |= 0x4000;
            return;
        }
        apArg1->m2d0 &= -0x4001;
        return;
    }
    apArg1->m2d0 &= -0x4001;
    (&apArg1->m380)[0] = 0;
}
}   // namespace ns_Actor_UpdateCombatData

// @f4 0x140d73f20
namespace ns_Actor_StopAlarmOnActor {
uint64_t Actor_EndInterruptPackage(uint64_t, uint32_t);
uint64_t AIProcess_ClearActionHeadTrackTarget(uint64_t, uint64_t, uint8_t);

uint64_t Actor_StopAlarmOnActor(uint64_t arg1)
{
    Actor_EndInterruptPackage(arg1, 0);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x300);
    return AIProcess_ClearActionHeadTrackTarget(value2, arg1, 1);
}
}   // namespace ns_Actor_StopAlarmOnActor

// @f4 0x140d73f50
namespace ns_Actor_GetGhost {
// ExtraDataList layout.  // src: PDB 1.10.155
struct BaseExtraList { char pad0[1]; };
struct ExtraRWLock { char pad0[0x20]; };
struct ExtraDataList {
    char pad0[8];
    BaseExtraList extraData;                     // offset 0x08
    char pad1[0x20 - 8 - sizeof(BaseExtraList)];
    ExtraRWLock extraRWLock;                     // offset 0x20
};
extern "C" {
void BSReadWriteLock_LockForRead(BSSpinLock* lock);            // BSReadWriteLock::LockForRead
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);            // BSReadWriteLock::UnlockRead
unsigned char BaseExtraList_HasExtra(BaseExtraList* extraData, unsigned char type); // BaseExtraList::HasExtra
unsigned char ExtraDataList_GetGhost(ExtraDataList* extraList); // ExtraDataList::GetGhost
}
struct MagicTargetCore { void** vtable; };
struct MagicTarget { char pad0[0x68]; MagicTargetCore core; };
struct CachedValues { char pad0[0x2c]; unsigned int flags; };
struct AIProcess { char pad0[0x58]; CachedValues* cachedValues; };
struct Actor {
    char pad0[0xe0];
    MagicTarget* magicTarget;                    // offset 0xe0
    char pad1[0x100 - 0xe0 - sizeof(void*)];
    ExtraDataList* extraList;                    // offset 0x100
    char pad2[0x300 - 0x100 - sizeof(void*)];
    AIProcess* currentProcess;                   // offset 0x300
};

struct ReadGuard {
    BSSpinLock* lock;
    ReadGuard(BSSpinLock* p) : lock(p) { BSReadWriteLock_LockForRead(lock); }
    ~ReadGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
};

unsigned char Actor_GetGhost(Actor* actor)
{
    unsigned char result = 0;
    MagicTarget* magic = actor->magicTarget;
    MagicTargetCore* core = &magic->core;
    result = ((unsigned char (__fastcall *)(MagicTargetCore*))core->vtable[0x40 / sizeof(void*)])(core);

    unsigned char hasGhostExtra;
    {
        ExtraDataList* pPtr = actor->extraList;
        ReadGuard guard((BSSpinLock*)&pPtr->extraRWLock);
        hasGhostExtra = (unsigned char)BaseExtraList_HasExtra(&pPtr->extraData, 0x1f);
    }

    if (hasGhostExtra)
    {
        AIProcess* process = actor->currentProcess;
        if (process)
        {
            CachedValues* cached = process->cachedValues;
            if (cached)
                result = (cached->flags >> 0x14) & 1u;
            else
                result = 0;
        }
        else
            result = ExtraDataList_GetGhost(actor->extraList);
    }
    return result;
}
}   // namespace ns_Actor_GetGhost

// @f4 0x140d75180
namespace ns_Actor_HandleCorpseClear {
// addr: 0x140d75180

template <unsigned A, unsigned B> class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : handle(0) {}
    const uint32_t* Get() const { return &handle; }
    uint32_t handle;
};

class TESObjectREFR;

template <class T, class U> class BSPointerHandle : public U
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& o) { this->handle = o.handle; }
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

class TESForm
{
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
    virtual bool IsDeadSlot(bool abFlag) throw();
    char pad08[8];
    uint32_t formFlags;     // 0x10
    bool TESForm_IsCreated() const throw();
    bool IsDeleted() const { return (formFlags >> 11) & 1; }
};

class ExtraDataList
{
public:
    bool ExtraDataList_HasAlias() const throw();
    RefHandle ExtraDataList_GetAshPileRef() throw();
};

struct HandleRefObject
{
    virtual void v0();
    virtual void DeleteThis() throw();
    volatile long count;
};

class TESObjectREFR : public TESForm
{
public:
    char pad18[0x20 - 0x18];
    HandleRefObject handleRefObject;  // 0x20
    char pad30[0x100 - 0x30];
    ExtraDataList* pExtra;  // 0x100
    bool HasAliasedObject() const throw();
    void MarkAsDeleted() throw();
    char pad108[0x478 - 0x108];
};

struct SmartPtr
{
    TESObjectREFR* ptr;
};

struct RefPtr
{
    TESObjectREFR* m_pObject;
    ~RefPtr() throw()
    {
        if (m_pObject)
        {
            HandleRefObject* o = &m_pObject->handleRefObject;
            if (((_InterlockedExchangeAdd(&o->count, -1) - 1) & 0x3ff) == 0)
                o->DeleteThis();
        }
    }
};

bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const uint32_t* handle, SmartPtr& out) throw();
void SetReferenceWantsDelete(TESObjectREFR* ref, bool value) throw();

class Actor : public TESObjectREFR
{
public:
    uint32_t iLastSeenTime;     // 0x478
    void HideDroppedItems() throw();
    void HandleCorpseClear();
};

// src: public symbol name, PC_PDB_2019 0x140d75180
void Actor::HandleCorpseClear()
{
    if (!IsDeadSlot(false))
        return;
    if (!iLastSeenTime)
        return;
    if (IsDeleted())
        return;
    if (pExtra->ExtraDataList_HasAlias())
        return;
    if (HasAliasedObject())
        return;
    MarkAsDeleted();
    if (TESForm_IsCreated())
        SetReferenceWantsDelete(this, true);
    const uint32_t* h = pExtra->ExtraDataList_GetAshPileRef().Get();
    SmartPtr resolved;
    resolved.ptr = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(h, resolved);
    RefPtr spashpileref;
    spashpileref.m_pObject = resolved.ptr;
    if (spashpileref.m_pObject)
    {
        spashpileref.m_pObject->MarkAsDeleted();
        SetReferenceWantsDelete(spashpileref.m_pObject, true);
    }
    HideDroppedItems();
}
}   // namespace ns_Actor_HandleCorpseClear

// @f4 0x140d753c0
namespace ns_Actor_GetClassFullName {
class DispatchInterface_25 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface_37 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t Actor_GetClassFullName(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0xe0);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x240);
    if (!(value2 == 0)) {
        if (!((value2 + 0x20) == 0)) {
            const uint64_t value3 = *reinterpret_cast<const uint64_t*>((value2 + 0x20));
            const uint64_t callResult1 = reinterpret_cast<DispatchInterface_25*>((value2 + 0x20))->Invoke();
            if (!(static_cast<uint32_t>(callResult1) == 0)) {
                const uint64_t value5 = *reinterpret_cast<const uint64_t*>((value2 + 0x20));
                return reinterpret_cast<DispatchInterface_37*>((value2 + 0x20))->Invoke();
            }
            return static_cast<uint64_t>(0);
        }
        return static_cast<uint64_t>(0);
    }
    return static_cast<uint64_t>(0);
}
}   // namespace ns_Actor_GetClassFullName

// @f4 0x140d75410
namespace ns_Actor_GetRaceFullName {
extern char string_2[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* Actor_GetRaceFullName(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x418));
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>((value1 + 0x20));
        uint32_t result3 = (*reinterpret_cast<uint32_t (***)(char*)>((value1 + 0x20)))[7]((value1 + 0x20));
        if (result3 != 0) {
            char* value4 = *reinterpret_cast<char**>((value1 + 0x20));
            return (*reinterpret_cast<char* (***)(char*)>((value1 + 0x20)))[8]((value1 + 0x20));
        }
        return string_2;
    }
    return string_2;
}
}   // namespace ns_Actor_GetRaceFullName

// @f4 0x140d75460
namespace ns_Actor_ForceEditorLocation {
struct Obj {
    char m_pad_0x0[0x2f8];
    void* m_value;
};

void Actor_ForceEditorLocation(Obj* self, void* v) { self->m_value = v; }
}   // namespace ns_Actor_ForceEditorLocation

// @f4 0x140d75470
namespace ns_Actor_GetEditorLocationWorld {
struct Actor_GetEditorLocationWorld_Context {
    uint8_t unk00[0x2f0];
    void* target_ptr;
};

extern "C" void* Actor_GetEditorLocationWorld(Actor_GetEditorLocationWorld_Context* rcx)
{
    void* rdx = rcx->target_ptr;
    void* rax = nullptr;

    if (rdx != nullptr)
    {
        uint8_t* rdx_ptr = (uint8_t*)rdx;
        if (rdx_ptr[0x1a] == 0x4a)
        {
            rax = rdx;
        }
    }

    return rax;
}
}   // namespace ns_Actor_GetEditorLocationWorld

// @f4 0x140d75490
namespace ns_Actor_GetEditorLocationInteriorCell {
struct Cls {
    uint8_t unk00[0x2f0];
    uint8_t* unk2f0;
};

extern "C" void* Actor_GetEditorLocationInteriorCell(Cls* self)
{
    uint8_t* result = nullptr;
    uint8_t* p = self->unk2f0;
    if (p != nullptr && p[0x1a] == 0x3f) {
        result = p;
        if ((p[0x40] & 1) == 0) {
            result = nullptr;
        }
    }
    return result;
}
}   // namespace ns_Actor_GetEditorLocationInteriorCell

// @f4 0x140d754c0
namespace ns_Actor_SetEditorLocation {
struct Target {
    uint8_t unk00[0x40];
    uint8_t flags;           // 40
};

struct Result;
struct Fallback;

struct Tracker {
    uint8_t unk000[0xb8];
    Target* target;    // b8
    uint32_t unkc0;
    uint32_t unkc4;
    uint32_t unkc8;
    uint8_t unkcc[4];
    uint32_t unkd0;
    uint32_t unkd4;
    uint32_t unkd8;
    uint8_t unkdc[0x1fc];
    uint32_t unk2d8;
    uint32_t unk2dc;
    uint32_t unk2e0;
    uint32_t unk2e4;
    uint32_t unk2e8;
    uint32_t unk2ec;
    Target* active;    // 2f0
    Result* result;    // 2f8
};

Fallback* TESObjectREFR_GetWorldSpace();
Result* TESObjectCELL_GetLocation(Target* target);
Result* TESWorldSpace_GetLocationForWorldCoord(Fallback* fallback, uint32_t* position);

void Actor_SetEditorLocation(Tracker* tracker)
{
    Target* target = tracker->target;
    tracker->unk2d8 = tracker->unkd0;
    tracker->unk2dc = tracker->unkd4;
    tracker->unk2e0 = tracker->unkd8;
    tracker->unk2e4 = tracker->unkc0;
    tracker->unk2e8 = tracker->unkc4;
    tracker->unk2ec = tracker->unkc8;

    Fallback* fallback = 0;
    if (target && (target->flags & 1)) {
        tracker->active = target;
    } else {
        fallback = TESObjectREFR_GetWorldSpace();
        tracker->active = (Target*)fallback;
    }

    if (target)
        tracker->result = TESObjectCELL_GetLocation(target);
    else if (fallback)
        tracker->result = TESWorldSpace_GetLocationForWorldCoord(fallback, &tracker->unk2d8);
}
}   // namespace ns_Actor_SetEditorLocation

// @f4 0x140d75590
namespace ns_Actor_SetEditorLocationForm {
// Callees at 0x1403af4d0 and 0x140496360, declared by their addresses.
void* TESObjectCELL_GetLocation(void* p);
void* TESWorldSpace_GetLocationForWorldCoord(void* p, void* slot);

// Stores the argument, then, when it is non-null, resolves it through one of two
// helpers chosen by the tag byte at offset 0x1a, and keeps the result at offset 0x2f8.
void* Actor_SetEditorLocationForm(void* self, void* p)
{
    uint8_t* obj = (uint8_t*)self;
    *(void**)(obj + 0x2f0) = p;

    void* result = p;
    if (p != NULL) {
        if (*((uint8_t*)p + 0x1a) == 0x3f) {
            result = TESObjectCELL_GetLocation(p);
        } else {
            result = TESWorldSpace_GetLocationForWorldCoord(p, obj + 0x2d8);
        }
        *(void**)(obj + 0x2f8) = result;
    }
    return result;
}
}   // namespace ns_Actor_SetEditorLocationForm

// @f4 0x140d755f0
namespace ns_Actor_HasEditorLocation {
struct Object
{
    bool Actor_HasEditorLocation() const;

    uint8_t unk00[0x2F0];
    void* value; // 0x2F0
};

// Whether the field is set.
bool Object::Actor_HasEditorLocation() const
{
    return value ? true : false;
}
}   // namespace ns_Actor_HasEditorLocation

// @f4 0x140d75610
namespace ns_Actor_GetEditorLocation_NiPoint3_NiPoint3_TESForm_TESForm {
class TESForm;

class NiPoint3
{
public:
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}

    float x, y, z;
};

class TESRace
{
public:
    bool IsImmobile() const { return immobile; }

private:
    char precedingRaceFlags[0x1a0];
    unsigned int : 9;
    unsigned int immobile : 1;
};

class TESObjectREFR
{
public:
    virtual bool GetEditorLocation(NiPoint3& position, NiPoint3& rotation, TESForm*& location, TESForm* relativeTo);
    bool GetEditorDead() const;
};

class Actor : public TESObjectREFR
{
public:
    virtual bool GetEditorLocation(NiPoint3& position, NiPoint3& rotation, TESForm*& location, TESForm* relativeTo);

private:
    char precedingEditorLocation[0x2d8 - sizeof(TESObjectREFR)];
    NiPoint3 EditorLocCoord;
    NiPoint3 EditorLocRot;
    TESForm* pEditorLocForm;
    char precedingRace[0x418 - 0x2f8];
    TESRace* pRace;
};

// src: PC_PDB_2019 0x140d75610
bool Actor::GetEditorLocation(NiPoint3& position, NiPoint3& rotation, TESForm*& location, TESForm*)
{
    if (!pEditorLocForm)
        return false;

    position = EditorLocCoord;
    bool keepFullRotation;
    if (GetEditorDead())
        keepFullRotation = true;
    else if (pRace)
        keepFullRotation = pRace->IsImmobile();
    else
        keepFullRotation = false;
    rotation = keepFullRotation
        ? NiPoint3(EditorLocRot.x, EditorLocRot.y, EditorLocRot.z)
        : NiPoint3(0.0f, 0.0f, EditorLocRot.z);
    location = pEditorLocForm;
    return true;
}
}   // namespace ns_Actor_GetEditorLocation_NiPoint3_NiPoint3_TESForm_TESForm

// @f4 0x140d759b0
namespace ns_Actor_DetachCharController {
char* AIProcess_GetCharController(char*);
void bhkCharacterController_SetWorld(char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool Actor_DetachCharController(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x300));
    if (value1 != 0) {
        char* result2 = AIProcess_GetCharController(value1);
        if (result2 != 0) {
            bhkCharacterController_SetWorld(result2, 0);
            return true;
        }
        return false;
    }
    return false;
}
}   // namespace ns_Actor_DetachCharController

// @f4 0x140d77810
namespace ns_Actor_GetLinearVelocity {
extern "C" void* AIProcess_GetCharController(void* self);
extern "C" void TESObjectREFR_GetLinearVelocity(void* self, void* out);

struct Cls {
    uint8_t unk00[0x300];
    void* unk300;
};

struct Sub {
    uint8_t unk00[0x250];
    uint32_t unk250;
    uint32_t unk254;
    uint32_t unk258;
};

extern "C" void Actor_GetLinearVelocity(Cls* self, void* out)
{
    void* obj = self->unk300;
    if (obj != nullptr) {
        Sub* sub = static_cast<Sub*>(AIProcess_GetCharController(obj));
        if (sub != nullptr) {
            void** vtbl = *reinterpret_cast<void***>(sub);
            void* r = reinterpret_cast<void*(*)(void*)>(vtbl[0x40])(sub);
            if (r != nullptr) {
                void** selfVtbl = *reinterpret_cast<void***>(self);
                bool b = reinterpret_cast<bool(*)(void*, uint8_t)>(selfVtbl[0xc0])(self, 1);
                if (!b) {
                    *reinterpret_cast<uint32_t*>(out) = sub->unk250;
                    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(out) + 4) = sub->unk254;
                    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(out) + 8) = sub->unk258;
                    return;
                }
            }
        }
    }
    TESObjectREFR_GetLinearVelocity(self, out);
}
}   // namespace ns_Actor_GetLinearVelocity

// @f4 0x140d779b0
namespace ns_Actor_RemoveWeapon {
struct Object {};
struct Record {};
struct TaskQueue {};
struct Locker
{
    uint64_t unk00;
};
struct Process {};
struct BipedAnim;

struct EquipIndex
{
    uint32_t value;
};

struct Block
{
    uint8_t unk00[0x2a8];
    uint32_t flags;
};

struct WeaponRef
{
    Block* form;
};

struct Part
{
    const char* data;
};

struct BipedHandle
{
    BipedAnim* biped;
};

struct RefObjA
{
    virtual void unk00();
    virtual void unk08();

    long refCount;
    uint32_t unk0c;
    uint8_t unk10[0x20];
    uint64_t unk30;
};

struct RefObjB
{
    virtual void unk00(uint32_t flags);

    long refCount;
};

struct LocalState
{
    void* unk00;
    RefObjB* handle;
    void* unk10;
    uint32_t unk18;
    RefObjA* result;
};

struct Node
{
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
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual void unk250();
    virtual void unk258();
    virtual void unk260();
    virtual void unk268();
    virtual void unk270();
    virtual void unk278();
    virtual void unk280();
    virtual void unk288();
    virtual void unk290();
    virtual void unk298();
    virtual void unk2a0();
    virtual void unk2a8();
    virtual void unk2b0();
    virtual void unk2b8();
    virtual void unk2c0();
    virtual void unk2c8();
    virtual void unk2d0();
    virtual void unk2d8();
    virtual void unk2e0();
    virtual void unk2e8();
    virtual void unk2f0();
    virtual void unk2f8();
    virtual void unk300();
    virtual void unk308();
    virtual void unk310();
    virtual void unk318();
    virtual void unk320();
    virtual void unk328();
    virtual void unk330();
    virtual void unk338();
    virtual void unk340();
    virtual void unk348();
    virtual void unk350();
    virtual void unk358();
    virtual void unk360();
    virtual void unk368();
    virtual void unk370();
    virtual void unk378();
    virtual void unk380();
    virtual void unk388();
    virtual void unk390();
    virtual void unk398();
    virtual void unk3a0();
    virtual void unk3a8();
    virtual void unk3b0();
    virtual void unk3b8();
    virtual void unk3c0();
    virtual void unk3c8();
    virtual void unk3d0();
    virtual void unk3d8();
    virtual void unk3e0();
    virtual void unk3e8();
    virtual void unk3f0();
    virtual void unk3f8();
    virtual void unk400();
    virtual void unk408();
    virtual void unk410();
    virtual void unk418();
    virtual void unk420();
    virtual void unk428();
    virtual void unk430();
    virtual void unk438();
    virtual void unk440();
    virtual void unk448();
    virtual void unk450();
    virtual void unk458();
    virtual void unk460();
    virtual void unk468();
    virtual void unk470();
    virtual void unk478();
    virtual void unk480();
    virtual void unk488();
    virtual void unk490();
    virtual void unk498();
    virtual void unk4a0();
    virtual void unk4a8();
    virtual void unk4b0();
    virtual void unk4b8();
    virtual void unk4c0();
    virtual void unk4c8();
    virtual void unk4d0();
    virtual void unk4d8();
    virtual void unk4e0();
    virtual void unk4e8();
    virtual void unk4f0();
    virtual void unk4f8();
    virtual void unk500();
};

struct Slot : Node
{
    virtual BipedHandle* unk508(uint32_t mode);
    virtual void unk510();
    virtual void unk518();
    virtual void unk520();
    virtual void unk528();
    virtual void unk530();
    virtual void unk538();
    virtual void unk540();
    virtual void unk548();
    virtual void unk550();
    virtual void unk558();
    virtual void unk560();
    virtual void unk568();
    virtual void unk570();
    virtual void unk578();
    virtual void unk580();
    virtual void unk588();
    virtual void unk590();
    virtual void unk598();
    virtual void unk5a0();
    virtual void unk5a8();
    virtual void unk5b0();
    virtual void unk5b8();
    virtual void unk5c0();
    virtual void unk5c8();
    virtual void unk5d0();
    virtual void unk5d8();
    virtual void unk5e0();
    virtual void unk5e8();
    virtual void unk5f0();
    virtual void unk5f8();
    virtual void unk600();
    virtual void unk608();
    virtual void unk610();
    virtual void unk618();
    virtual void unk620();
    virtual void unk628();
    virtual void unk630();
    virtual void unk638();
    virtual void unk640();
    virtual void unk648();
    virtual void unk650();
    virtual void unk658();
    virtual void unk660();
    virtual void unk668();
    virtual void unk670();
    virtual void unk678();
    virtual void unk680();
    virtual void unk688();
    virtual void unk690();
    virtual void unk698();
    virtual void unk6a0();
    virtual void unk6a8();
    virtual void unk6b0();
    virtual void unk6b8();
    virtual void unk6c0();
    virtual void unk6c8();
    virtual void unk6d0();
    virtual void unk6d8();
    virtual void unk6e0();
    virtual void unk6e8();
    virtual void unk6f0();
    virtual void unk6f8();
    virtual void unk700();
    virtual void unk708();
    virtual void unk710();
    virtual void unk718();
    virtual void unk720();
    virtual void unk728();
    virtual void unk730();
    virtual void unk738();
    virtual void unk740();
    virtual void unk748();
    virtual void unk750();
    virtual void unk758();
    virtual void unk760();
    virtual void unk768();
    virtual void unk770(BipedHandle* biped, uint32_t equipIndex);

    uint8_t unk08[0x2f8];
    Process* pCurrentProcess;
};

extern void* TaskQueueInterface_pInstance;

Object* TESObjectREFR_Get3D_void(Slot* actor);
void TESObjectREFR_TESAudioAcousticSpaceAutoLocker_ctor(Locker* locker);
void TESObjectREFR_TESAudioAcousticSpaceAutoLocker_dtor(Locker* locker);
int BipedAnim_GetBipedObject(Slot* actor, Block* form, uint32_t equipIndex);
void BipedAnim_RemoveBipedWeapon(BipedAnim* biped, int object, bool queue);
Record* AIProcess_GetWeaponBone(Process* process, Slot* actor, BipedHandle* biped, uint32_t equipIndex);
const Part& WeaponUtils_GetWeaponBoneName(int weaponType);
Record* BSUtilities_GetObjectByName(Object* root, const Part& name, bool recursive, bool includeHidden);
void BGSObjectInstance_ctor_TESForm_TBO_InstanceData(LocalState* state, uint32_t mode, void* tag);
bool AIProcess_GetEquippedWeapon(Process* process, uint32_t equipIndex, LocalState* state);
void TaskQueueInterface_QueueNodeRemoveAllChildren(TaskQueue* queue, Record* node);
void NiNode_DetachAllChildren(Record* node);

static inline void RemoveChildren(Record* node, bool queue)
{
    if (queue)
        TaskQueueInterface_QueueNodeRemoveAllChildren((*reinterpret_cast<TaskQueue**>(&TaskQueueInterface_pInstance)), node);
    else
        NiNode_DetachAllChildren(node);
}

static inline void ReleaseRefObjA(RefObjA* object)
{
    if (object)
    {
        long remaining = _InterlockedDecrement(&object->refCount);
        if (remaining == 0)
            object->unk08();
    }
}

static inline void ReleaseRefObjB(RefObjB* object)
{
    if (object)
    {
        long remaining = _InterlockedDecrement(&object->refCount);
        if (remaining == 0)
            object->unk00(1);
    }
}

// src: PC_PDB_2019 0x140d779b0
void Actor_RemoveWeapon(Slot* actor, WeaponRef* weapon, EquipIndex equipIndex, bool abQueue3DTasks)
{
    bool queue = abQueue3DTasks;

    Object* threeD = TESObjectREFR_Get3D_void(actor);
    if (!threeD)
        return;

    BipedHandle* biped = actor->unk508(0);
    Process* process = actor->pCurrentProcess;
    int bipedObject = BipedAnim_GetBipedObject(actor, weapon->form, equipIndex.value);

    if (biped->biped)
    {
        Locker locker;
        TESObjectREFR_TESAudioAcousticSpaceAutoLocker_ctor(&locker);
        BipedAnim_RemoveBipedWeapon(biped->biped, bipedObject, queue);
        TESObjectREFR_TESAudioAcousticSpaceAutoLocker_dtor(&locker);
    }

    if (!process)
        return;

    if (bipedObject >= 0x20)
    {
        uint32_t formFlags = weapon->form->flags >> 0x13;
        uint8_t flagBit = static_cast<uint8_t>(formFlags);
        if (!(flagBit & 1))
        {
            int boneIndex = bipedObject - 0x20;
            if (bipedObject >= 0x26)
                ++boneIndex;

            Record* weaponBone = AIProcess_GetWeaponBone(actor->pCurrentProcess, actor, biped, equipIndex.value);
            if (weaponBone)
            {
                RemoveChildren(weaponBone, queue);
                if (bipedObject == 0x26)
                    actor->unk770(biped, equipIndex.value);
            }

            const Part& boneName = WeaponUtils_GetWeaponBoneName(boneIndex);
            Record* named = BSUtilities_GetObjectByName(threeD, boneName, true, true);
            if (named)
                RemoveChildren(named, queue);
        }
    }

    LocalState state;
    BGSObjectInstance_ctor_TESForm_TBO_InstanceData(&state, 0, 0);
    (&state.unk10)[0] = reinterpret_cast<void*>(0ull);
    (&state.unk18)[0] = 0xffffffffu;
    (&state.result)[0] = reinterpret_cast<RefObjA*>(0ull);
    if (AIProcess_GetEquippedWeapon(process, equipIndex.value, &state))
        state.result->unk30 = 0ull;
    ReleaseRefObjA(state.result);
    ReleaseRefObjB(state.handle);
}
}   // namespace ns_Actor_RemoveWeapon

// @f4 0x140d77bb0
namespace ns_Actor_OnAddCellPerformQueueReference {
struct Arg1;

struct Arg1
{
	char pad00[0x44];
	unsigned char u44;
};

extern unsigned __int64 pPlayer_2;
unsigned char PlayerCharacter_IsSleepingorResting(unsigned __int64);

unsigned char Actor_OnAddCellPerformQueueReference(void*, Arg1* apArg1)
{
	unsigned char r0 = PlayerCharacter_IsSleepingorResting(pPlayer_2);
	unsigned __int64 v0 = r0;
	if (!(unsigned char)v0)
	{
	if (apArg1->u44 != 3)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_Actor_OnAddCellPerformQueueReference

// @f4 0x140d77bf0
namespace ns_Actor_IsInPlayerFollowerWarpRestrictedArea {
extern "C" bool TESObjectCELL_PlayerFollowersCantWarpHere(void* self);
extern "C" void* TESObjectREFR_GetWorldSpace(void* self);
extern "C" bool TESWorldSpace_PlayerFollowersCantWarpHere(void* self);

struct Cls {
    uint8_t unk00[0xb8];
    void* ptr0b8;
};

extern "C" bool Actor_IsInPlayerFollowerWarpRestrictedArea(Cls* self)
{
    bool flag = false;
    void* p = self->ptr0b8;
    if (p != nullptr) {
        flag = TESObjectCELL_PlayerFollowersCantWarpHere(p);
    }
    void* q = TESObjectREFR_GetWorldSpace(self);
    if (q != nullptr && !flag) {
        return TESWorldSpace_PlayerFollowersCantWarpHere(q);
    }
    return flag;
}
}   // namespace ns_Actor_IsInPlayerFollowerWarpRestrictedArea

// @f4 0x140d78200
namespace ns_Actor_Update3DPosition {
class __declspec(align(16)) NiPoint3A : public NiPoint3 {};

class __declspec(align(16)) NiMatrix3 {
public:
    void FromEulerAnglesZXY(float z, float x, float y);

private:
    float m_pEntry[3][4];
};

class NiQuaternion {
public:
    void FromRotation(const NiMatrix3& rotation);

    float m_fW, m_fX, m_fY, m_fZ;
};

class __declspec(align(16)) hkQuaternionf {
public:
    hkQuaternionf(float x, float y, float z, float w)
    {
        components[0] = x;
        components[1] = y;
        components[2] = z;
        components[3] = w;
    }

private:
    float components[4];
};

class bhkCharacterController {
public:
    enum { kApplyFullRotation = 1u << 17 };

    void SetPosition(const NiPoint3A& position);
    void ApplyRotation(const hkQuaternionf& rotation, bool update);

    bool GetApplyFullRotation() const { return (iFlags & kApplyFullRotation) != 0; }
    void SetApplyFullRotation(bool enable)
    {
        if (enable)
            iFlags |= kApplyFullRotation;
        else
            iFlags &= ~kApplyFullRotation;
    }

private:
    char beforeFlags[0x300];
    unsigned int iFlags;
};

class AIProcess {
public:
    bhkCharacterController* GetCharController();
};

class TESObjectREFR {
public:
    virtual void Update3DPosition(bool update);

protected:
    struct OBJ_REFR {
        NiPoint3A angle;
        NiPoint3A location;
        class TESBoundObject* objectReference;
    };

    char beforeData[0xc0 - sizeof(void*)];
    OBJ_REFR data;
    char afterData[0x20];
};

class Actor : public TESObjectREFR {
public:
    virtual void Update3DPosition(bool update);
    NiPoint3& GetActorRotation(NiPoint3& result) const;

private:
    char beforeCurrentProcess[0x300 - 0x110];
    AIProcess* pCurrentProcess;
};

// src: PC_PDB_2019 0x140d78200
void Actor::Update3DPosition(bool update)
{
    if (pCurrentProcess) {
        if (bhkCharacterController* controller = pCurrentProcess->GetCharController()) {
            controller->SetPosition(data.location);
            const bool applyFullRotation = controller->GetApplyFullRotation();
            controller->SetApplyFullRotation(true);

            NiPoint3 rotation;
            const NiPoint3& angles = GetActorRotation(rotation);
            NiMatrix3 matrix;
            matrix.FromEulerAnglesZXY(angles.z, angles.x, angles.y);
            NiQuaternion orientation;
            orientation.FromRotation(matrix);
            const hkQuaternionf hkRotation(orientation.m_fX, orientation.m_fY, orientation.m_fZ, orientation.m_fW);
            controller->ApplyRotation(hkRotation, true);

            controller->SetApplyFullRotation(applyFullRotation);
        }
    }
    TESObjectREFR::Update3DPosition(update);
}
}   // namespace ns_Actor_Update3DPosition

// @f4 0x140d78330
namespace ns_Actor_Kill {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    template <class U>
    BSPointerHandle(const BSPointerHandle<U, Handle>& arOther) : kHandle(arOther.kHandle) {}

    bool operator==(const BSPointerHandle& arOther) const { return kHandle.uiBits == arOther.kHandle.uiBits; }

    Handle kHandle;
};

class BGSScene;
class AIProcess;
struct DISMEMBER_DATA;

bool HasOptionalByteAt8Offset4B3(const unsigned char* const* appProcess);   // whether the process blocks the kill

class Actor;
extern const BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;   // the invalid actor handle

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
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
    virtual void unresolved_vfunc_36();
    virtual void unresolved_vfunc_37();
    virtual void unresolved_vfunc_38();
    virtual void unresolved_vfunc_39();
    virtual void unresolved_vfunc_40();
    virtual void unresolved_vfunc_41();
    virtual void unresolved_vfunc_42();
    virtual void unresolved_vfunc_43();
    virtual void unresolved_vfunc_44();
    virtual void unresolved_vfunc_45();
    virtual void unresolved_vfunc_46();
    virtual void unresolved_vfunc_47();
    virtual void unresolved_vfunc_48();
    virtual void unresolved_vfunc_49();
    virtual void unresolved_vfunc_50();
    virtual void unresolved_vfunc_51();
    virtual void unresolved_vfunc_52();
    virtual void unresolved_vfunc_53();
    virtual void unresolved_vfunc_54();
    virtual void unresolved_vfunc_55();
    virtual void unresolved_vfunc_56();
    virtual void unresolved_vfunc_57();
    virtual void unresolved_vfunc_58();
    virtual void unresolved_vfunc_59();
    virtual void unresolved_vfunc_60();
    virtual void unresolved_vfunc_61();
    virtual void unresolved_vfunc_62();
    virtual void unresolved_vfunc_63();
    virtual void unresolved_vfunc_64();
    virtual void unresolved_vfunc_65();
    virtual void unresolved_vfunc_66();
    virtual void unresolved_vfunc_67();
    virtual void unresolved_vfunc_68();
    virtual void unresolved_vfunc_69();
    virtual void unresolved_vfunc_70();
    virtual void unresolved_vfunc_71();
    virtual void unresolved_vfunc_72();
    virtual void unresolved_vfunc_73();
    virtual void unresolved_vfunc_74();
    virtual void unresolved_vfunc_75();
    virtual void unresolved_vfunc_76();
    virtual void unresolved_vfunc_77();
    virtual void unresolved_vfunc_78();
    virtual void unresolved_vfunc_79();
    virtual void unresolved_vfunc_80();
    virtual void unresolved_vfunc_81();
    virtual void unresolved_vfunc_82();
    virtual void unresolved_vfunc_83();
    virtual void unresolved_vfunc_84();
    virtual void unresolved_vfunc_85();
    virtual void unresolved_vfunc_86();
    virtual void unresolved_vfunc_87();
    virtual void unresolved_vfunc_88();
    virtual void unresolved_vfunc_89();
    virtual void unresolved_vfunc_90();
    virtual void unresolved_vfunc_91();
    virtual BGSScene* GetCurrentScene() const;   // slot 92 (+0x2e0)

    BSPointerHandle<TESObjectREFR> GetHandle();
};

class Actor;

// src: PC_PDB_2019 (TaskQueueInterface)
class TaskQueueInterface
{
public:
    void QueueActorKill(Actor* __restrict apActor, float afDamage, DISMEMBER_DATA* apDismember, bool abSendEvent, bool abRagdollInstant);
};

// src: PC_PDB_2019 (MenuTopicManager: the speaker's handle at 0x14)
class MenuTopicManager
{
public:
    void SpeakerShutMenu(TESObjectREFR* apSpeaker, BGSScene* apScene, bool abForce);

    char cData00[0x14];
    BSPointerHandle<TESObjectREFR> hSpeaker;   // 0x14
};

extern TaskQueueInterface* TaskQueueInterface_pInstance;   // TaskQueueInterface singleton
extern MenuTopicManager* BSTSingletonSDMBase_pinstanceS_7;     // MenuTopicManager singleton

// src: PC_PDB_2019 (Actor: its process at 0x300, its killer at 0x384)
class Actor : public TESObjectREFR
{
public:
    void Kill(Actor* apAttacker, float afDamage, bool abSendEvent, bool abRagdollInstant);

    char cData08[0x300 - 8];
    AIProcess* pCurrentProcess;               // 0x300
    char cData308[0x384 - 0x308];
    BSPointerHandle<Actor> hKiller;           // 0x384
};

// Kills the actor (queued for the main thread) and closes the dialogue menu if it was speaking.
// src: PC_PDB_2019 0x140d78330
void Actor::Kill(Actor* apAttacker, float afDamage, bool abSendEvent, bool abRagdollInstant)
{
    if (pCurrentProcess && HasOptionalByteAt8Offset4B3(reinterpret_cast<const unsigned char* const*>(pCurrentProcess)))
        return;
    hKiller = apAttacker ? BSPointerHandle<Actor>(apAttacker->GetHandle()) : BSUntypedPointerHandle_21_5_hNull;
    TaskQueueInterface_pInstance->QueueActorKill(this, afDamage, 0, abSendEvent, abRagdollInstant);
    const BSPointerHandle<TESObjectREFR> hSpeaker = BSTSingletonSDMBase_pinstanceS_7->hSpeaker;
    if (hSpeaker == GetHandle())
    {
        MenuTopicManager* pMenuTopicManager = BSTSingletonSDMBase_pinstanceS_7;
        pMenuTopicManager->SpeakerShutMenu(this, GetCurrentScene(), true);
    }
}
}   // namespace ns_Actor_Kill

// @f4 0x140d78770
namespace ns_Actor_GetKillQueued {
struct Object
{
    uint8_t unknown000[0x300];
    void* unknown300;
};

extern bool AIProcess_GetKillQueued(void* pointer);

bool Actor_GetKillQueued(Object* object)
{
    void* pointer = object->unknown300;
    if (pointer != 0 && AIProcess_GetKillQueued(pointer))
        return true;
    return false;
}
}   // namespace ns_Actor_GetKillQueued

// @f4 0x140d787a0
namespace ns_Actor_SetKillQueued {
struct Part;

// An object holding an optional part at +0x300.  src: reasoned name
struct Owner {
    char unknown000[0x300];
    Part* part;
};

void AIProcess_SetKillQueued(Part* part);

// Passes the part on when there is one.
void Actor_SetKillQueued(Owner* owner)
{
    if (owner->part)
        AIProcess_SetKillQueued(owner->part);
}
}   // namespace ns_Actor_SetKillQueued

// @f4 0x140d787c0
namespace ns_Actor_GetRagdollInstant {
extern "C" {
    bool AIProcess_GetRagdollInstant(void* param_rcx);
}

bool Actor_GetRagdollInstant(void* param_rcx)
{

    void* ptr = *(void**)((uint8_t*)param_rcx + 0x300);

    if (ptr != nullptr)
    {
        if (AIProcess_GetRagdollInstant(ptr))
        {
            return true;
        }
    }

    return false;
}
}   // namespace ns_Actor_GetRagdollInstant

// @f4 0x140d787f0
namespace ns_Actor_SetRagdollInstant {
struct Part;

// An object holding an optional part at +0x300.  src: reasoned name
struct Owner {
    char unknown000[0x300];
    Part* part;
};

void AIProcess_SetRagdollInstant(Part* part);

// Passes the part on when there is one.
void Actor_SetRagdollInstant(Owner* owner)
{
    if (owner->part)
        AIProcess_SetRagdollInstant(owner->part);
}
}   // namespace ns_Actor_SetRagdollInstant

// @f4 0x140d78d50
namespace ns_Actor_Resurrect {
class Actor;
class BGSLocationRefType;
class TESObjectCELL;
class NiAVObject;
class ActorValueInfo;
class BGSLoadFormBuffer;
class NiPoint3A : public NiPoint3 { public: char alignment[4]; };
class ActorValue {
public:
    char values[0xa8];
    ActorValueInfo* pDAMAGE_RESISTANCE;
    char specialValues[0xd8 - 0xb0];
    ActorValueInfo* pHEALTH;
};
template<class T> class BSTSingletonImplicit { public: static T& QInstance(); };
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(ActorValueInfo const&) const;
    virtual float GetPermanentActorValue(ActorValueInfo const&) const;
    virtual float GetBaseActorValue(ActorValueInfo const&) const;
    virtual void SetBaseActorValue(ActorValueInfo const&, float);
    virtual void ModBaseActorValue(ActorValueInfo const&, float);
    virtual void ModActorValue(int, ActorValueInfo const&, float);
};
class TESBoundObject : public TESForm {};
class TESActorBase : public TESBoundObject {
public:
    char baseComponents[0x70 - sizeof(TESBoundObject)];
    unsigned iActorBaseFlags;
    bool Flag(unsigned bit) const { return (iActorBaseFlags >> bit) & 1; }
};
class ExtraDataList {
public:
    void RemoveSavedHavokData();
    void RemoveDismembermentExtra();
    void RemovePlayerCrimeListExtra(Actor*);
    TESActorBase* GetLevCreaOriginalBase() const;
};
class ReferenceBases : public TESForm { char referenceBases[0x58 - sizeof(TESForm)]; };
class TESObjectREFR : public ReferenceBases, public ActorValueOwner {
public:
    char eventSource[0xb8 - 0x60];
    TESObjectCELL* pParentCell;
    NiPoint3A Angle, Location;
    TESBoundObject* pObjectReference;
    char loadedData[0x100 - 0xe8];
    ExtraDataList* spExtraList;
    char referenceState[8];
    bool GetEditorDead() const;
    bool GetEditorUnconscious() const;
    bool HasLocationRefType(BGSLocationRefType*) const;
    bool Flag(unsigned bit) const { return (iFormFlags >> bit) & 1; }
};
class MagicTarget { public: char magicState[0x18]; void DispelAllSpells(bool); };
class ActorState { public: char state[0x10]; protected: void Revert(BGSLoadFormBuffer*); };
namespace SpecialRefMetaData { enum FLAG { Dead = 0 }; }
class BGSLocation {
public:
    char locationState[0x134];
    bool bCleared;
    static void SetRefMetaDataFlag(unsigned, SpecialRefMetaData::FLAG, bool);
    static bool IsBoss(TESObjectREFR const&);
    bool CheckLocationCleared(unsigned, bool);
};
class bhkCharacterController {
public:
    char movementState[0x328];
    float fFallStartHeight, fFallTime, fGravity, fPitchAngle, fRollAngle;
    void SetPosition(NiPoint3A const&);
};
extern void* operator_new(unsigned __int64);
class AIProcess {
public:
    char processData[0xe8];
    static void* operator new(unsigned __int64 size) throw() { return operator_new(size); }
    AIProcess() throw();
    void FadeIn(Actor*, bool);
    bhkCharacterController* GetCharController();
    void ClearDeathDialogue();
};
class ActorValueStorage { public: char storage[0x38]; void RemoveBaseActorValue(const ActorValueInfo&); };
class Actor : public TESObjectREFR, public MagicTarget, public ActorState {
public:
    char eventBases[0x2d0 - 0x138];
    volatile unsigned m_uFlags;
    char editorState[0x2f8 - 0x2d4];
    BGSLocation* pEditorLocation;
    AIProcess* pCurrentProcess;
    char processState[0x338 - 0x308];
    ActorValueStorage AVStorage;
    char dialogueState[8];
    int eCriticalStage;
    char actorState[0x47c - 0x37c];
    float fArmorRating, fArmorBaseFactorSum;
    char visibilityState[6];
    bool bTrespassing;
    struct Methods {
        void* formMethods[140];
        NiAVObject* (*Get3D)(Actor*);
        void* referenceMethods[177 - 141];
        void (*ResetInventory)(Actor*, bool);
        void* actorMethods[261 - 178];
        void (*SetLifeState)(Actor*, int);
    };
    Methods* methods() { return *reinterpret_cast<Methods**>(this); }
    NiAVObject* Get3D() { return methods()->Get3D(this); }
    void ClearDeathState();
    void ClearDismemberedLimbs();
    void RestoreFullHealthAndConditions();
    virtual void Resurrect(bool abResetInventory, bool abAttach3D);
};
namespace hknpMotionPropertiesId { enum Preset { STATIC, DYNAMIC, KEYFRAMED }; }
class TaskQueueInterface {
public:
    void QueueActorApplyCriticalStage(Actor*);
    void QueueHavokMotionChange(NiAVObject* __restrict, hknpMotionPropertiesId::Preset, bool);
};
class ProcessLists { public: void RemoveAllCrimesforAnActor(Actor*); };
enum IO_TASK_PRIORITY {};
class TES {
public:
    bool IsCellLoaded(TESObjectCELL*, bool);
    IO_TASK_PRIORITY GetCellPriority(TESObjectCELL const*, NiPoint3*);
    void ClearDeadCount(TESActorBase*);
};
class ModelLoader { public: void QueueReference(TESObjectREFR*, IO_TASK_PRIORITY, bool); };
namespace BGSAnimationSystemUtils { bool InitializeActorInstant(Actor&, bool); }
extern TaskQueueInterface* TaskQueueInterface_pInstance;
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_15;
extern Actor* TESObjectREFR_pPlayerRefr;
extern TES* tes_2;
extern ModelLoader* BSTSingletonSDMBase_pinstanceS_14;

// src: PC_PDB_2019 0x140d78d50
void Actor::Resurrect(bool abResetInventory, bool abAttach3D) {
    if (GetEditorDead())
        return;
    SetDelete(false);
    spExtraList->RemoveSavedHavokData();
    ClearDismemberedLimbs();
    spExtraList->RemoveDismembermentExtra();
    RemoveChange(0x20000);
    RestoreFullHealthAndConditions();
    DispelAllSpells(true);
    if (eCriticalStage) {
        eCriticalStage = 0;
        if (Get3D())
            TaskQueueInterface_pInstance->QueueActorApplyCriticalStage(this);
    }
    ActorState::Revert(0);
    m_uFlags &= ~(1u << 23);
    BSTSingletonSDMBase_pinstanceS_15->RemoveAllCrimesforAnActor(this);
    spExtraList->RemovePlayerCrimeListExtra(this);
    ActorValueInfo& currentHealthInfo = *BSTSingletonImplicit<ActorValue>::QInstance().pHEALTH;
    float health = GetActorValue(currentHealthInfo);
    ActorValueInfo& baseHealthInfo = *BSTSingletonImplicit<ActorValue>::QInstance().pHEALTH;
    float delta = GetBaseActorValue(baseHealthInfo) - health;
    ActorValueInfo& modifierHealthInfo = *BSTSingletonImplicit<ActorValue>::QInstance().pHEALTH;
    ModActorValue(2, modifierHealthInfo, delta);
    RemoveChange(4);
    m_uFlags &= ~(1u << 11);
    if (this != TESObjectREFR_pPlayerRefr) {
        if (NiAVObject* model = Get3D()) {
            TaskQueueInterface_pInstance->QueueHavokMotionChange(model, hknpMotionPropertiesId::KEYFRAMED, false);
            pCurrentProcess->FadeIn(this, true);
        }
    }
    if (abResetInventory)
        methods()->ResetInventory(this, false);
    if (GetEditorUnconscious())
        methods()->SetLifeState(this, 3);
    else
        methods()->SetLifeState(this, 0);
    if (this != TESObjectREFR_pPlayerRefr && !Get3D() && !Flag(11)) {
        TESObjectCELL* cell = pParentCell;
        if (cell && tes_2->IsCellLoaded(cell, false)) {
            if (!pCurrentProcess)
                pCurrentProcess = new AIProcess;
            ModelLoader* loader = BSTSingletonSDMBase_pinstanceS_14;
            loader->QueueReference(this, tes_2->GetCellPriority(cell, 0), false);
        }
    } else {
        ClearDeathState();
        if (pCurrentProcess) {
            if (bhkCharacterController* controller = pCurrentProcess->GetCharController()) {
                controller->SetPosition(Location);
                controller->fFallStartHeight = 0;
                controller->fPitchAngle = controller->fRollAngle = 0;
            }
        }
    }
    if (HasLocationRefType(0)) {
        BGSLocation::SetRefMetaDataFlag(iFormID, SpecialRefMetaData::Dead, false);
        if (pEditorLocation && pEditorLocation->bCleared && BGSLocation::IsBoss(*this))
            pEditorLocation->CheckLocationCleared(0, true);
    }
    if (static_cast<TESActorBase*>(pObjectReference)->Flag(5)) {
        TESActorBase* originalBase = spExtraList->GetLevCreaOriginalBase();
        if (!originalBase)
            originalBase = static_cast<TESActorBase*>(pObjectReference);
        tes_2->ClearDeadCount(originalBase);
    }
    if (pCurrentProcess)
        pCurrentProcess->ClearDeathDialogue();
    fArmorRating = -1.0f;
    fArmorBaseFactorSum = -1.0f;
    AVStorage.RemoveBaseActorValue(*BSTSingletonImplicit<ActorValue>::QInstance().pDAMAGE_RESISTANCE);
    bTrespassing = false;
    m_uFlags &= ~(1u << 30);
    BGSAnimationSystemUtils::InitializeActorInstant(*this, true);
}
}   // namespace ns_Actor_Resurrect

// @f4 0x140d79120
namespace ns_Actor_ResetInventory {
class AIProcess;
class Actor;
class ActorPackage;
class BGSKeyword;
class ExtraDataList;
enum RESET_3D_FLAGS {};
class TESObjectREFR;
namespace PowerArmor { void SwitchToPowerArmor(Actor &, TESObjectREFR *, bool); }
class AIProcess {
public:
    void ClearEquippedItems(Actor *);
    ActorPackage * GetActorPackageThatIsRunning();
    void Set3DUpdateFlag(RESET_3D_FLAGS);
};
class Actor {
public:
    void AddDeathItems();
    virtual void ResetInventory(bool abLeveledOnly);
};
class ExtraDataList {
public:
    TESObjectREFR * GetLinkedRef(BGSKeyword *, bool) const;
};
class TESObjectREFR {
public:
    bool GetEditorDead() const;
    void InitDefaultWorn(bool, bool);
    virtual void ResetInventory(bool);
};

uint64_t PowerArmor_GetLinkedFurnitureKeyword();
uint64_t PowerArmor_GetFrameKeyword();

uint32_t TESObjectREFR_GetKeywordItemCount(uint8_t *, uint8_t *, uint32_t, bool, uint8_t *);

inline bool bit_21(uint32_t f) { return (f >> 21) & 1; }

// src: PC_PDB_2019 0x140d79120
void Actor::ResetInventory(bool abLeveledOnly)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t *this_00;
    uint8_t *this_01;
    bool v1;
    uint32_t v2;
    int64_t v3;
    uint8_t *v4;
    uint8_t *v5;
    uint8_t *v6;

    this_00 = *(uint8_t **)(self + 0x300);
    if (!((this_00 == (uint8_t *)0x0) || (1 < (uint8_t)this_00[0xdf]))) {
        ((AIProcess *)(this_00))->Set3DUpdateFlag((RESET_3D_FLAGS)(1));
    }
    else {
        (*(void (**)(uint8_t *, uint64_t, bool))(*(int64_t *)self + 0x440))(self,0,true);
    }
    if (*(uint8_t **)(self + 0x300) != (uint8_t *)0x0) {
        ((AIProcess *)(*(uint8_t **)(self + 0x300)))->ClearEquippedItems((Actor *)(self));
    }
    ((TESObjectREFR *)((uint8_t *)self))->TESObjectREFR::ResetInventory(abLeveledOnly);
    v1 = ((TESObjectREFR *)((uint8_t *)self))->GetEditorDead();
    if (v1) {
        ((Actor *)(self))->AddDeathItems();
    }
    v3 = (*(int64_t (**)(uint8_t *))(*(int64_t *)self + 0x460))(self);
    if (v3 != 0) {
        v4 = ((uint8_t *)(((AIProcess *)(*(uint8_t **)(self + 0x300)))->GetActorPackageThatIsRunning()));
        ((TESObjectREFR *)((uint8_t *)self))->InitDefaultWorn(!(v4 != 0 && bit_21(*(uint32_t *)(v4 + 0x24))), true);
    }
    if ((*(int64_t *)(self + 0xe0) != 0) && (*(int64_t *)(*(int64_t *)(self + 0xe0) + 0x2a8) != 0)) {
        v5 = (uint8_t *)PowerArmor_GetFrameKeyword();
        v2 = TESObjectREFR_GetKeywordItemCount((uint8_t *)self,v5,0x1d,true, (uint8_t *)0x0);
        if (v2 == 0) {
            this_01 = *(uint8_t **)(self + 0x100);
            v5 = (uint8_t *)PowerArmor_GetLinkedFurnitureKeyword();
            v6 = ((uint8_t *)(((ExtraDataList *)(this_01))->GetLinkedRef((BGSKeyword *)(v5), true)));
            if (v6 == (uint8_t *)0x0) {
                PowerArmor::SwitchToPowerArmor(*(Actor *)(self), (TESObjectREFR *)((uint8_t *)0x0), false);
            }
        }
    }
    return;
}
}   // namespace ns_Actor_ResetInventory

// @f4 0x140d79250
namespace ns_Actor_RecalcLeveledActor {
__int64 ExtraDataList_GetLevCreaOriginalBase(__int64);
unsigned char TESActorBaseData_GetUsesLeveledTemplate(__int64, int);
unsigned char TESActorBaseData_CalcTemplateForRef(__int64, __int64, int);
unsigned char TESObjectREFR_Events_SendFormIDRemapEvent(int, int);
void TESObjectREFR_SetLeveledCreature(__int64, int, int);
unsigned char PowerArmor_QActorInPowerArmor(__int64);
void PowerArmor_ResetActorInPowerArmor(__int64, unsigned char);
void DeferredDeleter_Add_TESBoundObject(__int64);
unsigned char Actor_ShouldReset(__int64, int, unsigned char);
static __forceinline void Help_1(unsigned int& v1131, unsigned char& v1136, __int64& v1130, __int64& v1145, __int64& v1022, unsigned int& v1146, __int64& v1147, __int64& v1006, unsigned int& v1099, __int64& v1160, unsigned int& v1161, unsigned int& v1162)
{
    v1131 = (unsigned int)((int)(-1));
    v1136 = (unsigned char)TESActorBaseData_GetUsesLeveledTemplate((__int64)(v1130), (int)((int)(v1131)));
    if (v1136 != (unsigned char)0) {
        v1145 = (__int64)(v1022 + (__int64)104);
        v1146 = (unsigned int)((unsigned int)0);
        v1147 = (__int64)(v1006);
        v1136 = (unsigned char)TESActorBaseData_CalcTemplateForRef((__int64)(v1145), (__int64)(v1147), (int)((int)(v1146)));
        if (v1099 != (unsigned int)0) {
            v1160 = (__int64)(*(__int64*)((char*)(v1006) + 224));
            v1161 = (unsigned int)(v1099);
            v1162 = (unsigned int)(*(int*)((char*)(v1160) + 20));
            v1136 = (unsigned char)TESObjectREFR_Events_SendFormIDRemapEvent((int)((int)(v1161)), (int)((int)(v1162)));
        }
    }
}

unsigned char Actor_RecalcLeveledActor(__int64 a0, int a1)
{
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    unsigned int v1008;
    __int64 v1013;
    __int64 v1022;
    unsigned char v1023;
    unsigned int v1024;
    __int64 v1025;
    __int64 v1038;
    unsigned char v1043;
    unsigned char v1052;
    __int64 v1053;
    __int64 v1066;
    unsigned char v1067;
    unsigned int v1068;
    __int64 v1069;
    __int64 v1083;

    __int64 v1085;
    unsigned int v1099;
    unsigned int v1100;
    unsigned int v1101;
    __int64 v1102;
    __int64 v1116;
    __int64 v1130;
    unsigned int v1131;
    unsigned char v1136;
    __int64 v1145;
    unsigned int v1146;
    __int64 v1147;
    __int64 v1160;
    unsigned int v1161;
    unsigned int v1162;
    unsigned char v1175;
    v1005 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 224));
    v1006 = (__int64)((__int64)(a0));
    v1007 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 256));
    v1008 = (unsigned int)((unsigned int)(a1));
    v1013 = (__int64)ExtraDataList_GetLevCreaOriginalBase((__int64)(v1007));
    v1022 = (__int64)(v1013);
    if (v1013 != (__int64)0) {
        __int64 v1084;
        if (v1013 != v1005) {
            if (v1008 != (unsigned int)(-1)) {
                v1023 = (unsigned char)((unsigned char)1);
                v1024 = (unsigned int)(v1008);
                v1025 = (__int64)(v1006);
                v1013 = (unsigned char)Actor_ShouldReset((__int64)(v1025), (int)((int)(v1024)), (unsigned char)(v1023));
                if ((unsigned char)(v1013) == (unsigned char)0) goto L140d7933b;
            }
            *(int*)((char*)(v1006) + 1088) &= (int)(-4097);
            v1038 = (__int64)(v1006);
            v1043 = (unsigned char)PowerArmor_QActorInPowerArmor((__int64)(v1038));
            if (v1043 != (unsigned char)0) {
                v1052 = (unsigned char)((unsigned char)1);
                v1053 = (__int64)(v1006);
                PowerArmor_ResetActorInPowerArmor((__int64)(v1053), (unsigned char)(v1052));
            }
            v1066 = (__int64)(*(__int64*)((char*)(v1006)));
            v1067 = (unsigned char)((unsigned char)1);
            v1068 = (unsigned int)((unsigned int)0);
            v1069 = (__int64)(v1006);
            ((void (*)(__int64, int, unsigned char))(*(__int64*)((char*)(v1066) + 1088)))((__int64)(v1069), (int)((int)(v1068)), (unsigned char)(v1067));
            v1083 = (__int64)(*(__int64*)((char*)(v1006)));
            v1084 = (__int64)(v1022);
            v1085 = (__int64)(v1006);
            ((void (*)(__int64, __int64))(*(__int64*)((char*)(v1083) + 1360)))((__int64)(v1085), (__int64)(v1084));
            v1099 = (unsigned int)(*(int*)((char*)(v1005) + 20));
            v1100 = (unsigned int)((unsigned int)0);
            v1101 = (unsigned int)((unsigned int)0);
            v1102 = (__int64)(v1006);
            TESObjectREFR_SetLeveledCreature((__int64)(v1102), (int)((int)(v1101)), (int)((int)(v1100)));
            v1116 = (__int64)(v1005);
            DeferredDeleter_Add_TESBoundObject((__int64)(v1116));
            {
            v1130 = (__int64)(v1022 + (__int64)104);
            v1175 = (unsigned char)((unsigned char)1);
                Help_1(v1131, v1136, v1130, v1145, v1022, v1146, v1147, v1006, v1099, v1160, v1161, v1162);
                }

            goto L140d7933d;
        }
    }
    L140d7933b:;
    v1175 = (unsigned char)((unsigned char)0);
    L140d7933d:;
    return (unsigned char)(v1175);
}
}   // namespace ns_Actor_RecalcLeveledActor

// @f4 0x140d79360
namespace ns_Actor_PutActorInChairBedQuick {
class Actor;
enum SIT_SLEEP_STATE { SitSleepNormal };
enum QUICK_FURN_INIT { PositionSucceeded = 1 };
class AIProcess {
public:
    char processData[0xdf];
    unsigned char ucProcessLevel;
    void ClearFurniture(Actor &, SIT_SLEEP_STATE);
};
class ExtraDataList {
public:
    bool IsUsingAnimPreloadData() const;
    void SetCachedScale(float af3DScale, float afRefScale);
};
class BGSKeyword : public TESForm {};
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword*, const TBO_InstanceData*) const;
    bool HasKeyword(const BGSKeyword *keyword) const { return HasKeyword(keyword, 0); }
};
class TESObjectCELL : public TESForm {
public:
    char cellData[0x24];
    unsigned char cCellState;
};
class NiAVObject {
public:
    char objectState[0x30];
    struct Transform { float rotation[12], translation[3], scale; } m_kLocal;
};
class TESObjectREFR : public TESForm {
public:
    struct Methods {
        void *refMethods[140];
        NiAVObject *(*Get3D)(TESObjectREFR*);
    };
    char referenceBases[0x30];
    IKeywordFormBase keywords;
    char referenceState[0xb8-0x58];
    TESObjectCELL *pParentCell;
    char loadedState[0x100-0xc0];
    ExtraDataList *spExtraList;
    unsigned short usRefScale;
    unsigned char eModelState;
    bool HasFormFlag(unsigned bit) const { return (static_cast<unsigned char>(iFormFlags >> bit) & 1) != 0; }
    NiAVObject *Get3D() { return (*reinterpret_cast<Methods**>(this))->Get3D(this); }
    float GetScale() const { return usRefScale * 0.01f; }
    void SetScale(float);
    bool IsPerch() const;
};
class Actor : public TESObjectREFR {
public:
    char actorState[0x300-0x110];
    AIProcess *pCurrentProcess;
    int GetProcessLevel() const { return pCurrentProcess ? pCurrentProcess->ucProcessLevel : -1; }
    bool InitializeChairBedQuickAnim(TESObjectREFR &, unsigned, bool);
    QUICK_FURN_INIT InitializeChairBedQuickPosition();
    virtual bool PutActorInChairBedQuick(TESObjectREFR*, unsigned);
};
class PlayerCharacter : public Actor {
public:
    bool IsSleepingorResting();
};
template<class T> class BSTSingletonImplicit {
public:
    static T &QInstance();
};
class BGSDefaultObjectManager : public TESForm, public BSTSingletonImplicit<BGSDefaultObjectManager> {
public:
    TESForm *pObjectArray[394];
    static BGSKeyword *GetKeyword(unsigned id) {
        return static_cast<BGSKeyword*>(QInstance().pObjectArray[id]);
    }
};
extern PlayerCharacter *pPlayer_2;
extern BGSKeyword *PowerArmor_GetFurnitureKeyword();
namespace PowerArmor { void InitiatePowerArmorEnter(Actor&, TESObjectREFR&, bool); }

// src: PC_PDB_2019 0x140d79360
bool Actor::PutActorInChairBedQuick(TESObjectREFR *apFurniture, unsigned auiIndex) {
    bool initialized = false;
    if (!pPlayer_2->IsSleepingorResting() ||
        GetProcessLevel() == 0) {
        if (pCurrentProcess && !spExtraList->IsUsingAnimPreloadData())
            pCurrentProcess->ClearFurniture(*this, SitSleepNormal);
        if (apFurniture && !apFurniture->HasFormFlag(11) && !apFurniture->HasFormFlag(5)) {
            bool loaded = apFurniture->Get3D() && apFurniture->eModelState != 1;
            TESObjectCELL *cell = apFurniture->pParentCell;
            if (apFurniture->IsPerch() || loaded || (cell && cell->cCellState >= 2)) {
                initialized = InitializeChairBedQuickAnim(*apFurniture, auiIndex, !loaded);
                if (initialized) {
                    if (loaded || apFurniture->IsPerch())
                        initialized = InitializeChairBedQuickPosition() == PositionSucceeded;
                    if (initialized && apFurniture->keywords.HasKeyword(PowerArmor_GetFurnitureKeyword()))
                        PowerArmor::InitiatePowerArmorEnter(*this, *apFurniture, true);
                }
            }
            NiAVObject *root = Get3D();
            if (root && apFurniture->keywords.HasKeyword(BGSDefaultObjectManager::QInstance().GetKeyword(273))) {
                float scale = GetScale() / root->m_kLocal.scale;
                AddChange(0x80000000);
                spExtraList->SetCachedScale(root->m_kLocal.scale, GetScale());
                SetScale(scale);
            }
        }
    }
    return initialized;
}
}   // namespace ns_Actor_PutActorInChairBedQuick

// @f4 0x140d79b00
namespace ns_Actor_IsInSittingSleepingState {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class Nested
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
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual uint32_t unknown120();
};

class Actor
{
public:
    uint8_t unknown000[0x128];
    Nested unknown128;
    uint8_t unknown130[0x4];
    uint32_t flags134;

    bool IsOnMount(void) const;
    bool IsInSittingSleepingState(bool checkMount);
};

bool Actor::IsInSittingSleepingState(bool checkMount)
{
    bool result = false;
    if (checkMount || !IsOnMount())
    {
        uint32_t state = (flags134 >> 0x12) & 3;
        if (state != 1 && state != 3)
        {
            if (unknown128.unknown120())
                result = true;
        }
    }
    return result;
}
}   // namespace ns_Actor_IsInSittingSleepingState

// @f4 0x140d79c60
namespace ns_Actor_ClearFurniture {
void AIProcess_ClearFurniture(char*, char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void Actor_ClearFurniture(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x300));
    if (value1 != 0) {
        AIProcess_ClearFurniture(value1, arg0, 9);
    }
}
}   // namespace ns_Actor_ClearFurniture

// @f4 0x140d79d30
namespace ns_Actor_EnterFurniture {
struct Object;

struct Object
{
	char pad00[0x300];
	unsigned __int64 u300;
};

unsigned char AIProcess_SitOrSleep(unsigned __int64, Object*);

unsigned char Actor_EnterFurniture(Object* apThis)
{
	unsigned __int64 v0 = apThis->u300;
	if (v0)
	{
	unsigned char r0 = AIProcess_SitOrSleep(v0, apThis);
	unsigned __int64 v1 = r0;
	if ((unsigned char)v1)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_Actor_EnterFurniture

// @f4 0x140d79e90
namespace ns_Actor_GetLevel {
extern "C" {
    extern void TESActorBaseData_GetLevel(void* rcx);
}

void Actor_GetLevel(void* rcx) {
    void* rcx_ptr = *(void**)((uint8_t*)rcx + 0xe0);
    void* target_rcx = (void*)((uintptr_t)rcx_ptr + 0x68);

    TESActorBaseData_GetLevel(target_rcx);
}
}   // namespace ns_Actor_GetLevel

// @f4 0x140d79eb0
namespace ns_Actor_DoDamage {
class ActorValueInfo;
class CombatController;
class Actor;

// src: PC_PDB_2019 (BSTSingletonImplicit<T>)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// src: PC_PDB_2019 (ActorValue: the health's info at 0xd8)
class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:

    char cData00[0xd8];
    ActorValueInfo* pHealth;   // 0xd8
};

enum DifficultyLevel
{
};

enum ACTOR_VALUE_MODIFIER
{
    ACTOR_VALUE_MODIFIER_PERMANENT = 0,
    ACTOR_VALUE_MODIFIER_TEMPORARY = 1,
    ACTOR_VALUE_MODIFIER_DAMAGE = 2
};

namespace GamePlayFormulas
{
    float GetDifficultyMultiplier(DifficultyLevel aeLevel, const ActorValueInfo& arActorValue, bool abPlayerTarget);
}

// src: PC_PDB_2019 (CombatController)
class CombatController
{
public:
    void DamagedByAttacker(Actor* apSource, float afHealthDamage);
};

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    void ModTrackedDamage(Actor* apSource, float afHealthDamage);
};

class TESObjectREFR;

// src: PC_PDB_2019 (TaskQueueInterface)
class TaskQueueInterface
{
public:
    void QueueScriptFunctionCall(unsigned int auiFunction, TESObjectREFR* apRef, ...);
};

// src: PC_PDB_2019 (PlayerCharacter)
class PlayerCharacter
{
public:
    DifficultyLevel GetDifficultyLevel() const;
};

// src: PC_PDB_2019 (TESObjectREFR, 0x110 bytes)
class TESObjectREFR
{
public:
    virtual void unresolved_vfunc_000();
    virtual void unresolved_vfunc_001();
    virtual void unresolved_vfunc_002();
    virtual void unresolved_vfunc_003();
    virtual void unresolved_vfunc_004();
    virtual void unresolved_vfunc_005();
    virtual void unresolved_vfunc_006();
    virtual void unresolved_vfunc_007();
    virtual void unresolved_vfunc_008();
    virtual void unresolved_vfunc_009();
    virtual void unresolved_vfunc_010();
    virtual void unresolved_vfunc_011();
    virtual void unresolved_vfunc_012();
    virtual void unresolved_vfunc_013();
    virtual void unresolved_vfunc_014();
    virtual void unresolved_vfunc_015();
    virtual void unresolved_vfunc_016();
    virtual void unresolved_vfunc_017();
    virtual void unresolved_vfunc_018();
    virtual void unresolved_vfunc_019();
    virtual void unresolved_vfunc_020();
    virtual void unresolved_vfunc_021();
    virtual void unresolved_vfunc_022();
    virtual void unresolved_vfunc_023();
    virtual void unresolved_vfunc_024();
    virtual void unresolved_vfunc_025();
    virtual void unresolved_vfunc_026();
    virtual void unresolved_vfunc_027();
    virtual void unresolved_vfunc_028();
    virtual void unresolved_vfunc_029();
    virtual void unresolved_vfunc_030();
    virtual void unresolved_vfunc_031();
    virtual void unresolved_vfunc_032();
    virtual void unresolved_vfunc_033();
    virtual void unresolved_vfunc_034();
    virtual void unresolved_vfunc_035();
    virtual void unresolved_vfunc_036();
    virtual void unresolved_vfunc_037();
    virtual void unresolved_vfunc_038();
    virtual void unresolved_vfunc_039();
    virtual void unresolved_vfunc_040();
    virtual void unresolved_vfunc_041();
    virtual void unresolved_vfunc_042();
    virtual void unresolved_vfunc_043();
    virtual void unresolved_vfunc_044();
    virtual void unresolved_vfunc_045();
    virtual void unresolved_vfunc_046();
    virtual void unresolved_vfunc_047();
    virtual void unresolved_vfunc_048();
    virtual void unresolved_vfunc_049();
    virtual void unresolved_vfunc_050();
    virtual void unresolved_vfunc_051();
    virtual void unresolved_vfunc_052();
    virtual void unresolved_vfunc_053();
    virtual void unresolved_vfunc_054();
    virtual void unresolved_vfunc_055();
    virtual void unresolved_vfunc_056();
    virtual void unresolved_vfunc_057();
    virtual void unresolved_vfunc_058();
    virtual void unresolved_vfunc_059();
    virtual void unresolved_vfunc_060();
    virtual void unresolved_vfunc_061();
    virtual void unresolved_vfunc_062();
    virtual void unresolved_vfunc_063();
    virtual void unresolved_vfunc_064();
    virtual void unresolved_vfunc_065();
    virtual void unresolved_vfunc_066();
    virtual void unresolved_vfunc_067();
    virtual void unresolved_vfunc_068();
    virtual void unresolved_vfunc_069();
    virtual void unresolved_vfunc_070();
    virtual void unresolved_vfunc_071();
    virtual void unresolved_vfunc_072();
    virtual void unresolved_vfunc_073();
    virtual void unresolved_vfunc_074();
    virtual void unresolved_vfunc_075();
    virtual void unresolved_vfunc_076();
    virtual void unresolved_vfunc_077();
    virtual void unresolved_vfunc_078();
    virtual void unresolved_vfunc_079();
    virtual void unresolved_vfunc_080();
    virtual void unresolved_vfunc_081();
    virtual void unresolved_vfunc_082();
    virtual void unresolved_vfunc_083();
    virtual void unresolved_vfunc_084();
    virtual void unresolved_vfunc_085();
    virtual void unresolved_vfunc_086();
    virtual void unresolved_vfunc_087();
    virtual void unresolved_vfunc_088();
    virtual void unresolved_vfunc_089();
    virtual void unresolved_vfunc_090();
    virtual void unresolved_vfunc_091();
    virtual void unresolved_vfunc_092();
    virtual void unresolved_vfunc_093();
    virtual void unresolved_vfunc_094();
    virtual void unresolved_vfunc_095();
    virtual void unresolved_vfunc_096();
    virtual void unresolved_vfunc_097();
    virtual void unresolved_vfunc_098();
    virtual void unresolved_vfunc_099();
    virtual void unresolved_vfunc_100();
    virtual void unresolved_vfunc_101();
    virtual void unresolved_vfunc_102();
    virtual void unresolved_vfunc_103();
    virtual void unresolved_vfunc_104();
    virtual void unresolved_vfunc_105();
    virtual void unresolved_vfunc_106();
    virtual void unresolved_vfunc_107();
    virtual void unresolved_vfunc_108();
    virtual void unresolved_vfunc_109();
    virtual void unresolved_vfunc_110();
    virtual void unresolved_vfunc_111();
    virtual void unresolved_vfunc_112();
    virtual void unresolved_vfunc_113();
    virtual void unresolved_vfunc_114();
    virtual void unresolved_vfunc_115();
    virtual void unresolved_vfunc_116();
    virtual void unresolved_vfunc_117();
    virtual void unresolved_vfunc_118();
    virtual void unresolved_vfunc_119();
    virtual void unresolved_vfunc_120();
    virtual void unresolved_vfunc_121();
    virtual void unresolved_vfunc_122();
    virtual void unresolved_vfunc_123();
    virtual void unresolved_vfunc_124();
    virtual void unresolved_vfunc_125();
    virtual void unresolved_vfunc_126();
    virtual void unresolved_vfunc_127();
    virtual void unresolved_vfunc_128();
    virtual void unresolved_vfunc_129();
    virtual void unresolved_vfunc_130();
    virtual void unresolved_vfunc_131();
    virtual void unresolved_vfunc_132();
    virtual void unresolved_vfunc_133();
    virtual void unresolved_vfunc_134();
    virtual void unresolved_vfunc_135();
    virtual void unresolved_vfunc_136();
    virtual void unresolved_vfunc_137();
    virtual void unresolved_vfunc_138();
    virtual void unresolved_vfunc_139();
    virtual void unresolved_vfunc_140();
    virtual void unresolved_vfunc_141();
    virtual void unresolved_vfunc_142();
    virtual void unresolved_vfunc_143();
    virtual void unresolved_vfunc_144();
    virtual void unresolved_vfunc_145();
    virtual void unresolved_vfunc_146();
    virtual void unresolved_vfunc_147();
    virtual void unresolved_vfunc_148();
    virtual void unresolved_vfunc_149();
    virtual void unresolved_vfunc_150();
    virtual void unresolved_vfunc_151();
    virtual void unresolved_vfunc_152();
    virtual void unresolved_vfunc_153();
    virtual void unresolved_vfunc_154();
    virtual void unresolved_vfunc_155();
    virtual void unresolved_vfunc_156();
    virtual void unresolved_vfunc_157();
    virtual void unresolved_vfunc_158();
    virtual void unresolved_vfunc_159();
    virtual void unresolved_vfunc_160();
    virtual void unresolved_vfunc_161();
    virtual void unresolved_vfunc_162();
    virtual void unresolved_vfunc_163();
    virtual void unresolved_vfunc_164();
    virtual void unresolved_vfunc_165();
    virtual void unresolved_vfunc_166();
    virtual void unresolved_vfunc_167();
    virtual void unresolved_vfunc_168();
    virtual void unresolved_vfunc_169();
    virtual void unresolved_vfunc_170();
    virtual void unresolved_vfunc_171();
    virtual void unresolved_vfunc_172();
    virtual void unresolved_vfunc_173();
    virtual void unresolved_vfunc_174();
    virtual void unresolved_vfunc_175();
    virtual void unresolved_vfunc_176();
    virtual void unresolved_vfunc_177();
    virtual void unresolved_vfunc_178();
    virtual void unresolved_vfunc_179();
    virtual void unresolved_vfunc_180();
    virtual void unresolved_vfunc_181();
    virtual void unresolved_vfunc_182();
    virtual void unresolved_vfunc_183();
    virtual void unresolved_vfunc_184();
    virtual void unresolved_vfunc_185();
    virtual void unresolved_vfunc_186();
    virtual void unresolved_vfunc_187();
    virtual void unresolved_vfunc_188();
    virtual void unresolved_vfunc_189();
    virtual void unresolved_vfunc_190();
    virtual void unresolved_vfunc_191();
    virtual bool unresolved_vfunc_192(bool abArg);   // slot 192 (+0x600)

    char cData08[0x110 - 0x08];
};

// src: PC_PDB_2019 (MagicTarget: slot 4 tells whether the target ignores harm)
class MagicTarget
{
public:
    virtual ~MagicTarget();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual bool IsInvulnerable() const;   // slot 4 (+0x20): name assumed

    char cData08[0x18 - 0x08];
};

enum
{
    LIFE_STATE_ALIVE = 0,
    LIFE_STATE_ESSENTIAL_DOWN = 7   // name assumed
};

// src: PC_PDB_2019 (Actor: the actor state bits at 0x130, the process at 0x300, the combat controller at 0x328, the flags at 0x43c)
class Actor : public TESObjectREFR, public MagicTarget
{
public:
    bool DoDamage(float afHealthDamage, Actor* apSource);
    bool CanKillMe(Actor* apSource) const;
    void ModActorValue(ACTOR_VALUE_MODIFIER aeModifier, const ActorValueInfo& arActorValue, float afValue, Actor* apSource);
    void DamageActorValue(const ActorValueInfo& arActorValue, float afHealthDamage, Actor* apSource)
    {
        ModActorValue(ACTOR_VALUE_MODIFIER_DAMAGE, arActorValue, -afHealthDamage, apSource);
    }

    char cData128[0x130 - 0x128];
    unsigned int uiMoveMode : 14;       // 0x130
    unsigned int uiFlyState : 3;
    unsigned int uiLifeState : 4;
    unsigned int uiStateRest : 11;
    char cData134[0x300 - 0x134];
    AIProcess* pCurrentProcess;          // 0x300
    char cData308[0x328 - 0x308];
    CombatController* pCombatController; // 0x328
    char cData330[0x43c - 0x330];
    unsigned int uiFlags;                // 0x43c

    bool IsGodModeFlagSet() const
    {
        const bool bResult = (uiFlags >> 14) & 1;
        return bResult;
    }
    bool IsTrackedDamageBlocked() const
    {
        if (pCurrentProcess)
            return (uiFlags >> 18) & 1;
        return false;
    }
};

extern Actor* TESObjectREFR_pPlayerRefr;                    // the player as an actor
extern PlayerCharacter* pPlayer_2;          // the player
extern TaskQueueInterface* TaskQueueInterface_pInstance;       // the task queue

// Applies damage from the attacker (scaled by the difficulty when the player is involved) to the actor's health.
// src: PC_PDB_2019 0x140d79eb0
bool Actor::DoDamage(float afHealthDamage, Actor* apSource)
{
    if (IsInvulnerable() || IsGodModeFlagSet())
        return false;
    if (uiLifeState == LIFE_STATE_ESSENTIAL_DOWN && CanKillMe(apSource))
        uiLifeState = LIFE_STATE_ALIVE;
    float fDamage;
    if (this == TESObjectREFR_pPlayerRefr || (apSource && apSource == TESObjectREFR_pPlayerRefr))
    {
        const bool bPlayerTarget = this == TESObjectREFR_pPlayerRefr;
        const ActorValueInfo& rHealth = *ActorValue::QInstance().pHealth;
        fDamage = GamePlayFormulas::GetDifficultyMultiplier(pPlayer_2->GetDifficultyLevel(), rHealth, bPlayerTarget) * afHealthDamage;
    }
    else
        fDamage = afHealthDamage;
    if (fDamage > 0.0f)
    {
        if (pCombatController)
            pCombatController->DamagedByAttacker(apSource, fDamage);
        if (this != TESObjectREFR_pPlayerRefr && pCurrentProcess && !IsTrackedDamageBlocked() && CanKillMe(apSource))
            pCurrentProcess->ModTrackedDamage(apSource, fDamage);
        DamageActorValue(*ActorValue::QInstance().pHealth, fDamage, apSource);
        TaskQueueInterface_pInstance->QueueScriptFunctionCall(0x116c, this, static_cast<double>(afHealthDamage));
    }
    return unresolved_vfunc_192(false);
}
}   // namespace ns_Actor_DoDamage

// @f4 0x140d7a080
namespace ns_Actor_TakeRagdollFallDamage {
extern "C" void* AIProcess_GetCharController(void* self);
extern "C" float bhkCharacterController_GetFallDistance(void* self);
extern "C" float CalcFallingDamage(void* self, float a, float b);
extern "C" void Actor_DoDamage(void* self, float a, uint32_t b);
extern "C" void TESObjectREFR_Events_SendOnPlayerFallLongDistance(float value);
extern "C" float real_3e800000;
extern "C" void* TESObjectREFR_pPlayerRefr;

struct Cls {
    uint8_t unk00[0x300];
    void* unk300;
};

extern "C" void Actor_TakeRagdollFallDamage(Cls* self)
{
    void* p = self->unk300;
    if (p == nullptr) {
        return;
    }
    void* r = AIProcess_GetCharController(p);
    if (r == nullptr) {
        return;
    }
    float v = bhkCharacterController_GetFallDistance(r);
    float f = CalcFallingDamage(self, v, real_3e800000);
    if (f > 0.0f) {
        Actor_DoDamage(self, f, 0);
        if (self == TESObjectREFR_pPlayerRefr) {
            TESObjectREFR_Events_SendOnPlayerFallLongDistance(f);
        }
    }
}
}   // namespace ns_Actor_TakeRagdollFallDamage

// @f4 0x140d7a370
namespace ns_Actor_RestoreFullHealthAndConditions {
// Actor::RestoreFullHealthAndConditions: heals all health damage, the radiation of non-players and every
// damaged condition.

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++() { ++pItem; return *this; }
        T& operator*() const { return *pItem; }
        T* pItem;
    };

    iterator begin() { T* p = 0; if (size) p = static_cast<T*>(data); return iterator(p); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }

};

class ActorValueInfo;

enum ACTOR_VALUE_MODIFIER
{
    ACTOR_VALUE_MODIFIER_PERMANENT = 0,
    ACTOR_VALUE_MODIFIER_TEMPORARY = 1,
    ACTOR_VALUE_MODIFIER_DAMAGE = 2
};

// src: PC_PDB_2019 (ActorValue: health at 0xd8, rads at 0x1d0, the conditions at 0x438)
class ActorValue
{
public:
    char cPad00[0xd8];
    ActorValueInfo* pHEALTH;                                    // 0d8
    char cPadE0[0x1d0 - 0xe0];
    ActorValueInfo* pRADS;                                      // 1d0
    char cPad1D8[0x438 - 0x1d8];
    BSTArray<ActorValueInfo*, BSTArrayHeapAllocator> ConditionsA;   // 438
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// src: PC_PDB_2019 (ActorValueOwner virtuals: GetModifier at 0x38, RestoreActorValue at 0x40)
class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;
    virtual float GetPermanentActorValue(const ActorValueInfo& arInfo) const;
    virtual float GetBaseActorValue(const ActorValueInfo& arInfo) const;
    virtual void SetBaseActorValue(const ActorValueInfo& arInfo, float afValue);
    virtual void ModBaseActorValue(const ActorValueInfo& arInfo, float afDelta);
    virtual void ModActorValue(ACTOR_VALUE_MODIFIER aeModifier, const ActorValueInfo& arInfo, float afDelta);
    virtual float GetModifier(ACTOR_VALUE_MODIFIER aeModifier, const ActorValueInfo& arInfo) const;
    virtual void RestoreActorValue(const ActorValueInfo& arInfo, float afAmount);
};

// Stand-in for the bases before TESObjectREFR's ActorValueOwner (0x58 bytes).
class TESObjectREFRHead
{
public:
    virtual ~TESObjectREFRHead();
    char cPad08[0x58 - 8];
};

class Actor : public TESObjectREFRHead, public ActorValueOwner
{
public:
    void RestoreFullHealthAndConditions();
};

// src: PC_PDB_2019 (TESDataHandler: bClearingData at 0x100d)
class TESDataHandler
{
public:
    char cPad00[0x100d];
    bool bClearingData;     // 100d
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_17;   // the data handler
extern Actor* TESObjectREFR_pPlayerRefr;            // the player

// src: PC_PDB_2019 0x140d7a370
void Actor::RestoreFullHealthAndConditions()
{
    if (BSTSingletonSDMBase_pinstanceS_17->bClearingData)
        return;

    const ActorValueInfo& health = *BSTSingletonImplicit<ActorValue>::QInstance().pHEALTH;
    float fdamage = GetModifier(ACTOR_VALUE_MODIFIER_DAMAGE, health);
    if (!(fdamage >= 0.0f))
    {
        const ActorValueInfo& info = *BSTSingletonImplicit<ActorValue>::QInstance().pHEALTH;
        RestoreActorValue(info, 1.0f - fdamage);
    }

    if (this != TESObjectREFR_pPlayerRefr)
    {
        const ActorValueInfo& rads = *BSTSingletonImplicit<ActorValue>::QInstance().pRADS;
        fdamage = GetModifier(ACTOR_VALUE_MODIFIER_DAMAGE, rads);
        if (fdamage > 0.0f)
        {
            const ActorValueInfo& info = *BSTSingletonImplicit<ActorValue>::QInstance().pRADS;
            RestoreActorValue(info, fdamage + 1.0f);
        }
    }

    BSTArray<ActorValueInfo*, BSTArrayHeapAllocator>& conditions = BSTSingletonImplicit<ActorValue>::QInstance().ConditionsA;
    // Q14: begin and end taken into locals first (as arguments MSVC evaluates end() before begin())
    BSTArray<ActorValueInfo*, BSTArrayHeapAllocator>::iterator itBegin = conditions.begin();
    BSTArray<ActorValueInfo*, BSTArrayHeapAllocator>::iterator itEnd = conditions.end();
    std::for_each(itBegin, itEnd, [&](ActorValueInfo* apCondition)
    {
        if (apCondition)
        {
            fdamage = GetModifier(ACTOR_VALUE_MODIFIER_DAMAGE, *apCondition);
            if (!(fdamage >= 0.0f))
                RestoreActorValue(*apCondition, 1.0f - fdamage);
        }
    });
    // Q14: a loop that never runs; it compiles away, but its 16-byte aligned head stays as the padding before the shared epilogue
    for (int i = 0; i < 0; ++i)
    {
    }
}
}   // namespace ns_Actor_RestoreFullHealthAndConditions

// @f4 0x140d7a520
namespace ns_Actor_GetActorBaseAggression {
struct Object;

struct Object
{
	char pad00[0xe0];
	unsigned __int64 ue0;
};

unsigned char TESAIForm_GetAggression(unsigned __int64);

unsigned int Actor_GetActorBaseAggression(Object* apThis)
{
	unsigned char r0 = TESAIForm_GetAggression(apThis->ue0 + 0xf8);
	return (unsigned char)r0;
}
}   // namespace ns_Actor_GetActorBaseAggression

// @f4 0x140d7a550
namespace ns_Actor_GetActorBaseConfidence {
struct Object;

struct Object
{
	char pad00[0xe0];
	unsigned __int64 ue0;
};

unsigned char TESAIForm_GetConfidence(unsigned __int64);

unsigned int Actor_GetActorBaseConfidence(Object* apThis)
{
	unsigned char r0 = TESAIForm_GetConfidence(apThis->ue0 + 0xf8);
	return (unsigned char)r0;
}
}   // namespace ns_Actor_GetActorBaseConfidence

// @f4 0x140d7a580
namespace ns_Actor_GetActorBaseEnergyLevel {
struct Object;

struct Object
{
	char pad00[0xe0];
	unsigned __int64 ue0;
};

unsigned char TESAIForm_GetEnergy(unsigned __int64);

unsigned int Actor_GetActorBaseEnergyLevel(Object* apThis)
{
	unsigned char r0 = TESAIForm_GetEnergy(apThis->ue0 + 0xf8);
	return (unsigned char)r0;
}
}   // namespace ns_Actor_GetActorBaseEnergyLevel

// @f4 0x140d7a670
namespace ns_Actor_GetIntelligenceLevel {
struct Callable {
    virtual void unk00();
    virtual float unk08(void* context);
};

struct Owner {
    uint8_t unk00[0x58];
    Callable callable;
};

struct Engine {
    uint8_t unk00[0x100];
    void* context;
};

extern Owner* TESObjectREFR_pPlayerRefr;

Engine* BSTSingletonImplicit_ActorValue_QInstance();
int AiFormulas_GetIntelligenceLevel(int64_t value);

int Actor_GetIntelligenceLevel(Owner* owner)
{
    if (owner == TESObjectREFR_pPlayerRefr) {
        return 3;
    }
    Engine* engine = BSTSingletonImplicit_ActorValue_QInstance();
    return AiFormulas_GetIntelligenceLevel((int64_t)owner->callable.unk08(engine->context));
}
}   // namespace ns_Actor_GetIntelligenceLevel

// @f4 0x140d7c730
namespace ns_Actor_UpdateNoAI {
struct Object;

struct Object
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
    virtual void vf161();
    virtual void vf162();
    virtual void vf163();
    virtual void vf164();
    virtual void vf165();
    virtual void vf166();
    virtual void vf167();
    virtual void vf168();
    virtual void vf169();
    virtual void vf170();
    virtual void vf171();
    virtual void vf172();
    virtual void vf173();
    virtual void vf174();
    virtual void vf175();
    virtual void vf176();
    virtual void vf177();
    virtual void vf178();
    virtual void vf179();
    virtual void vf180();
    virtual void vf181();
    virtual void vf182();
    virtual void vf183();
    virtual void vf184();
    virtual void vf185();
    virtual void vf186();
    virtual void vf187();
    virtual void vf188();
    virtual void vf189();
    virtual void vf190();
    virtual void vf191();
    virtual void vf192();
    virtual void vf193();
    virtual void vf194();
    virtual void vf195();
    virtual void vf196();
    virtual void vf197();
    virtual void vf198();
    virtual void vf199();
    virtual void vf200();
    virtual void vf201();
    virtual void vf202();
    virtual void vf203();
    virtual void vf204();
    virtual void vf205();
    virtual void vf206();
    virtual void vf207();
    virtual void vf208();
    virtual void vf209();
    virtual void vf210();
    virtual void vf211();
    virtual void vf212();
    virtual void vf213();
    virtual void vf214();
    virtual void vf215();
    virtual void vf216();
    virtual void vf217();
    virtual void vf218();
    virtual void vf219();
    virtual void vf220();
    virtual void vf221();
    virtual void vf222();
    virtual void vf223();
    virtual void vf224();
    virtual void vf225();
    virtual void vf226();
    virtual void vf227();
    virtual void vf228();
    virtual void vf229();
    virtual void vf230();
    virtual void vf231();
    virtual void vf232();
    virtual void vf233();
    virtual void vf234();
    virtual void vf235();
    virtual void vf236();
    virtual void vf237();
    virtual void vf238();
    virtual void vf239();
    virtual void vf240();
    virtual void vf241();
    virtual void vf242();
    virtual void vf243();
    virtual void vf244();
    virtual void vf245();
    virtual void vf246();
    virtual void vf247();
    virtual void vf248();
    virtual void vf249();
    virtual void vf250();
    virtual void vf251();
    virtual void vf252();
    virtual void vf253();
    virtual void vf254();
    virtual void vf255();
    virtual void vf256();
    virtual void vf257();
    virtual void vf258();
    virtual void vf259();
    virtual void vf260();
    virtual void vf261();
    virtual void vf262();
    virtual void vf263();
    virtual void vf264();
    virtual void vf265();
    virtual void vf266();
    virtual void vf267();
    virtual void vf268();
    virtual void vf269();
    virtual void vf270();
    virtual void vf271();
    virtual void vf272();
    virtual void vf273();
    virtual void vf274();
    virtual void vf275();
    virtual void vf276();
    virtual void vf277();
    virtual void vf278();
    virtual void vf279();
    virtual void vf280();
    virtual void vf281();
    virtual void vf282();
    virtual void vf283();
    virtual void vf284();
    virtual void vf285();
    virtual void vf286();
    virtual void vf287();
    virtual void vf288();
    virtual void vf289();
    virtual void vf290();
    virtual void vf291();
    virtual void vf292();
    virtual void vf293();
    virtual void vf294();
    virtual void vf295();
    virtual void vf296();
    virtual void vf297();
    virtual void vf298();
};


void Actor_UpdateNoAI(Object* apArg1)
{
    apArg1->vf298();
}
}   // namespace ns_Actor_UpdateNoAI

// @f4 0x140d7ca90
namespace ns_Actor_CheckForCellChange {
// src: reasoned
struct Target
{
    bool IsQueued() const { return (flags10 >> 13) & 1; }

    uint8_t  unk00[0x10];
    uint32_t flags10; // 0x10
    uint8_t  unk14[0x2C];
    uint8_t  flags40; // 0x40, bit 0: detached
    uint8_t  unk41[0x87];
    void*    owner;   // 0xC8
};

bool TESObjectCELL_IsPointInCellExterior(Target* target, const NiPoint3* position);

extern void* TaskQueueInterface_pInstance; // the manager

// src: reasoned
struct Object
{
    void Actor_CheckForCellChange();
    void Actor_HandleSkyCellLoadedAreaChange();

    uint8_t           unk000[0xB8];
    Target* target;   // 0xB8
    uint8_t           unk0C0[0x10];
    NiPoint3          position; // 0xD0
};

void TaskQueueInterface_QueueMoveRefToNewSpace(void* manager, Object* object, void* unk, void* owner);

// Updates the object against its target: queued targets take the fast path; otherwise, when the target does not
// cover the position, the manager is told.
void Object::Actor_CheckForCellChange()
{
    NiPoint3 p;
    p.x = position.x;
    p.y = position.y;
    p.z = position.z;
    Target* t = target;
    if (t && !(t->flags40 & 1))
    {
        if (t->IsQueued())
        {
            Actor_HandleSkyCellLoadedAreaChange();
            return;
        }
        if (!TESObjectCELL_IsPointInCellExterior(t, &p))
        {
            TaskQueueInterface_QueueMoveRefToNewSpace(TaskQueueInterface_pInstance, this, NULL, (t->flags40 & 1) ? NULL : t->owner);
        }
    }
}
}   // namespace ns_Actor_CheckForCellChange

// @f4 0x140d7cb40
namespace ns_Actor_HandleSkyCellLoadedAreaChange {
struct Entity;

struct VTable {
    void* unk00[0x460 / sizeof(void*)];
    Entity* (*unk460)(Entity* object);
};

struct Object {
    Object(float aX, float aY, float aZ) : x(aX), y(aY), z(aZ) {}
    float x;
    float y;
    float z;
};

struct FlagHolder {
    uint8_t unk00[0x20];
    uint32_t flags;
};

struct FlagBlock {
    uint8_t unk00[0x1a0];
    uint32_t flags;
};

struct Entity {
    VTable* vtable;
    uint8_t unk08[0xc8];
    Object position;
    uint8_t unkdc[0x14];
    FlagHolder* holder;
    uint8_t unkf8[0x320];
    FlagBlock* flagsBlock;
};

extern void* TaskQueueInterface_pInstance;
extern "C" {
extern void* tes_2;
}

extern "C" bool TES_IsCoordInLoadedArea(void* manager, Object* point);
extern "C" void TaskQueueInterface_QueueHavokInit(void* manager, Entity* entity);
extern "C" void TaskQueueInterface_QueueHavokDetach(void* manager, Entity* entity);

void Actor_HandleSkyCellLoadedAreaChange(Entity* entity)
{
    Object point(entity->position.x, entity->position.y, entity->position.z);
    void* manager = tes_2;
    bool inside = TES_IsCoordInLoadedArea(manager, &point);

    if (inside)
    {
        FlagHolder* holder = entity->holder;
        bool flag = false;
        if (holder)
            flag = (uint8_t)holder->flags & 1;
        if (!flag)
        {
            if (!entity->vtable->unk460(entity))
                return;
            void* target = TaskQueueInterface_pInstance;
            TaskQueueInterface_QueueHavokInit(target, entity);
        }
    }
    else
    {
        FlagHolder* holder = entity->holder;
        bool flag = false;
        if (holder)
            flag = (uint8_t)holder->flags & 1;
        if (flag)
        {
            if (((uint8_t)(entity->flagsBlock->flags >> 7) & 1) && entity->vtable->unk460(entity))
                return;
            void* target = TaskQueueInterface_pInstance;
            TaskQueueInterface_QueueHavokDetach(target, entity);
        }
    }
}
}   // namespace ns_Actor_HandleSkyCellLoadedAreaChange

// @f4 0x140d7cc10
namespace ns_Actor_ProcessMovementControllerMessages {
void MovementControllerNPC_ProcessMessages(char*);
extern __declspec(thread) uint32_t etMemContextS_2;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void Actor_ProcessMovementControllerMessages(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x318));
    if (value1 != 0) {
        uint32_t value2 = etMemContextS_2;
        etMemContextS_2 = 0x4C;
        char* value3 = *reinterpret_cast<char**>((arg0 + 0x318));
        MovementControllerNPC_ProcessMessages(value3);
        etMemContextS_2 = value2;
    }
}
}   // namespace ns_Actor_ProcessMovementControllerMessages

// @f4 0x140d7d510
namespace ns_Actor_UpdateMovement_ResetBumpTimer {
uint32_t AIProcess_GetBumped(char*);
void AIProcess_EndBumpTimer(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void Actor_UpdateMovement_ResetBumpTimer(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x300));
    uint32_t result2 = AIProcess_GetBumped(value1);
    if (result2 == 0xFFFFFFFF) {
        char* value3 = *reinterpret_cast<char**>((arg0 + 0x300));
        AIProcess_EndBumpTimer(value3);
    }
}
}   // namespace ns_Actor_UpdateMovement_ResetBumpTimer

// @f4 0x140d7d550
namespace ns_Actor_UpdateCharacterControllerSimulationSettings {
extern uint32_t Main_iSceneIsComplex;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void Actor_UpdateCharacterControllerSimulationSettings(char* arg0, char* arg1)
{
    uint32_t value1 = Main_iSceneIsComplex;
    if (value1 != 0) {
        *reinterpret_cast<uint32_t*>((arg1 + 0x300)) |= 0x100000;
        return;
    }
    *reinterpret_cast<uint32_t*>((arg1 + 0x300)) &= 0xFFEFFFFF;
}
}   // namespace ns_Actor_UpdateCharacterControllerSimulationSettings

// @f4 0x140d7d780
namespace ns_Actor_IsGraphDriven {
extern bool bAllowGraphDrivenS_uValue_str;

class Actor
{
public:
    virtual ~Actor();
    virtual void Unk_001();
    virtual void Unk_002();
    virtual void Unk_003();
    virtual void Unk_004();
    virtual void Unk_005();
    virtual void Unk_006();
    virtual void Unk_007();
    virtual void Unk_008();
    virtual void Unk_009();
    virtual void Unk_00A();
    virtual void Unk_00B();
    virtual void Unk_00C();
    virtual void Unk_00D();
    virtual void Unk_00E();
    virtual void Unk_00F();
    virtual void Unk_010();
    virtual void Unk_011();
    virtual void Unk_012();
    virtual void Unk_013();
    virtual void Unk_014();
    virtual void Unk_015();
    virtual void Unk_016();
    virtual void Unk_017();
    virtual void Unk_018();
    virtual void Unk_019();
    virtual void Unk_01A();
    virtual void Unk_01B();
    virtual void Unk_01C();
    virtual void Unk_01D();
    virtual void Unk_01E();
    virtual void Unk_01F();
    virtual void Unk_020();
    virtual void Unk_021();
    virtual void Unk_022();
    virtual void Unk_023();
    virtual void Unk_024();
    virtual void Unk_025();
    virtual void Unk_026();
    virtual void Unk_027();
    virtual void Unk_028();
    virtual void Unk_029();
    virtual void Unk_02A();
    virtual void Unk_02B();
    virtual void Unk_02C();
    virtual void Unk_02D();
    virtual void Unk_02E();
    virtual void Unk_02F();
    virtual void Unk_030();
    virtual void Unk_031();
    virtual void Unk_032();
    virtual void Unk_033();
    virtual void Unk_034();
    virtual void Unk_035();
    virtual void Unk_036();
    virtual void Unk_037();
    virtual void Unk_038();
    virtual void Unk_039();
    virtual void Unk_03A();
    virtual void Unk_03B();
    virtual void Unk_03C();
    virtual void Unk_03D();
    virtual void Unk_03E();
    virtual void Unk_03F();
    virtual void Unk_040();
    virtual void Unk_041();
    virtual void Unk_042();
    virtual void Unk_043();
    virtual void Unk_044();
    virtual void Unk_045();
    virtual void Unk_046();
    virtual void Unk_047();
    virtual void Unk_048();
    virtual void Unk_049();
    virtual void Unk_04A();
    virtual void Unk_04B();
    virtual void Unk_04C();
    virtual void Unk_04D();
    virtual void Unk_04E();
    virtual void Unk_04F();
    virtual void Unk_050();
    virtual void Unk_051();
    virtual void Unk_052();
    virtual void Unk_053();
    virtual void Unk_054();
    virtual void Unk_055();
    virtual void Unk_056();
    virtual void Unk_057();
    virtual void Unk_058();
    virtual void Unk_059();
    virtual void Unk_05A();
    virtual void Unk_05B();
    virtual void Unk_05C();
    virtual void Unk_05D();
    virtual void Unk_05E();
    virtual void Unk_05F();
    virtual void Unk_060();
    virtual void Unk_061();
    virtual void Unk_062();
    virtual void Unk_063();
    virtual void Unk_064();
    virtual void Unk_065();
    virtual void Unk_066();
    virtual void Unk_067();
    virtual void Unk_068();
    virtual void Unk_069();
    virtual void Unk_06A();
    virtual void Unk_06B();
    virtual void Unk_06C();
    virtual void Unk_06D();
    virtual void Unk_06E();
    virtual void Unk_06F();
    virtual void Unk_070();
    virtual void Unk_071();
    virtual void Unk_072();
    virtual void Unk_073();
    virtual void Unk_074();
    virtual void Unk_075();
    virtual void Unk_076();
    virtual void Unk_077();
    virtual void Unk_078();
    virtual void Unk_079();
    virtual void Unk_07A();
    virtual void Unk_07B();
    virtual void Unk_07C();
    virtual void Unk_07D();
    virtual void Unk_07E();
    virtual void Unk_07F();
    virtual void Unk_080();
    virtual void Unk_081();
    virtual void Unk_082();
    virtual void Unk_083();
    virtual void Unk_084();
    virtual void Unk_085();
    virtual void Unk_086();
    virtual void Unk_087();
    virtual void Unk_088();
    virtual void Unk_089();
    virtual void Unk_08A();
    virtual void Unk_08B();
    virtual void Unk_08C();
    virtual void Unk_08D();
    virtual void Unk_08E();
    virtual void Unk_08F();
    virtual void Unk_090();
    virtual void Unk_091();
    virtual void Unk_092();
    virtual void Unk_093();
    virtual void Unk_094();
    virtual void Unk_095();
    virtual void Unk_096();
    virtual void Unk_097();
    virtual void Unk_098();
    virtual void Unk_099();
    virtual void Unk_09A();
    virtual void Unk_09B();
    virtual void Unk_09C();
    virtual void Unk_09D();
    virtual void Unk_09E();
    virtual void Unk_09F();
    virtual void Unk_0A0();
    virtual void Unk_0A1();
    virtual void Unk_0A2();
    virtual void Unk_0A3();
    virtual void Unk_0A4();
    virtual void Unk_0A5();
    virtual void Unk_0A6();
    virtual void Unk_0A7();
    virtual void Unk_0A8();
    virtual void Unk_0A9();
    virtual void Unk_0AA();
    virtual void Unk_0AB();
    virtual void Unk_0AC();
    virtual void Unk_0AD();
    virtual void Unk_0AE();
    virtual void Unk_0AF();
    virtual void Unk_0B0();
    virtual void Unk_0B1();
    virtual void Unk_0B2();
    virtual void Unk_0B3();
    virtual void Unk_0B4();
    virtual void Unk_0B5();
    virtual void Unk_0B6();
    virtual void Unk_0B7();
    virtual void Unk_0B8();
    virtual void Unk_0B9();
    virtual void Unk_0BA();
    virtual void Unk_0BB();
    virtual void Unk_0BC();
    virtual void Unk_0BD();
    virtual void Unk_0BE();
    virtual void Unk_0BF();
    virtual void Unk_0C0();
    virtual void Unk_0C1();
    virtual void Unk_0C2();
    virtual void Unk_0C3();
    virtual void Unk_0C4();
    virtual void Unk_0C5();
    virtual void Unk_0C6();
    virtual void Unk_0C7();
    virtual void Unk_0C8();
    virtual void Unk_0C9();
    virtual void Unk_0CA();
    virtual void Unk_0CB();
    virtual void Unk_0CC();
    virtual void Unk_0CD();
    virtual void Unk_0CE();
    virtual void Unk_0CF();
    virtual void Unk_0D0();
    virtual void Unk_0D1();
    virtual void Unk_0D2();
    virtual void Unk_0D3();
    virtual void Unk_0D4();
    virtual void Unk_0D5();
    virtual void Unk_0D6();
    virtual void Unk_0D7();
    virtual void Unk_0D8();
    virtual void Unk_0D9();
    virtual void Unk_0DA();
    virtual void Unk_0DB();
    virtual void Unk_0DC();
    virtual void Unk_0DD();
    virtual void Unk_0DE();
    virtual void Unk_0DF();
    virtual void Unk_0E0();
    virtual void Unk_0E1();
    virtual void Unk_0E2();
    virtual void Unk_0E3();
    virtual void Unk_0E4();
    virtual void Unk_0E5();
    virtual void Unk_0E6();
    virtual void Unk_0E7();
    virtual void Unk_0E8();
    virtual void Unk_0E9();
    virtual void Unk_0EA();
    virtual void Unk_0EB();
    virtual void Unk_0EC();
    virtual void Unk_0ED();
    virtual void Unk_0EE();
    virtual void Unk_0EF();
    virtual void Unk_0F0();
    virtual void Unk_0F1();
    virtual void Unk_0F2();
    virtual void Unk_0F3();
    virtual void Unk_0F4();
    virtual void Unk_0F5();
    virtual void Unk_0F6();
    virtual void Unk_0F7();
    virtual void Unk_0F8();
    virtual void Unk_0F9();
    virtual void Unk_0FA();
    virtual void Unk_0FB();
    virtual void Unk_0FC();
    virtual void Unk_0FD();
    virtual void Unk_0FE();
    virtual void Unk_0FF();
    virtual void Unk_100();
    virtual void Unk_101();
    virtual void Unk_102();
    virtual void Unk_103();
    virtual void Unk_104();
    virtual void Unk_105();
    virtual void Unk_106();
    virtual void Unk_107();
    virtual void Unk_108();
    virtual void Unk_109();
    virtual void Unk_10A();
    virtual void Unk_10B();
    virtual void Unk_10C();
    virtual void Unk_10D();
    virtual void Unk_10E();
    virtual void Unk_10F();
    virtual void Unk_110();
    virtual void Unk_111();
    virtual void Unk_112();
    virtual void Unk_113();
    virtual void Unk_114();
    virtual bool IsStateA();
    virtual void Unk_116();
    virtual void Unk_117();
    virtual void Unk_118();
    virtual void Unk_119();
    virtual void Unk_11A();
    virtual void Unk_11B();
    virtual void Unk_11C();
    virtual void Unk_11D();
    virtual void Unk_11E();
    virtual void Unk_11F();
    virtual void Unk_120();
    virtual void Unk_121();
    virtual void Unk_122();
    virtual bool IsStateB();

    bool Actor_IsGraphSetGraphDriven();
    bool IsGraphDriven();
};

bool Actor::IsGraphDriven()
{
    return Actor_IsGraphSetGraphDriven() && !IsStateA() && !IsStateB() && bAllowGraphDrivenS_uValue_str;
}
}   // namespace ns_Actor_IsGraphDriven

// @f4 0x140d7d7d0
namespace ns_Actor_IsGraphSetGraphDriven {
extern "C" bool IAnimationGraphManagerHolder_HasAnimationGraphManager(void* self);
extern "C" void AIProcess_GetLastGraphMotionVariables(void* self, void* a, void* b);
extern "C" void* pSaveLoadGame_2;

struct Cls {
    uint8_t unk00[0x48];
    uint8_t unk48[0xc2];
    uint8_t unk10a;
    uint8_t unk10b[0x1f5];
    void* unk300;
};

extern "C" bool Actor_IsGraphSetGraphDriven(Cls* self)
{
    bool b1 = IAnimationGraphManagerHolder_HasAnimationGraphManager(&self->unk48);
    uint8_t flag40;
    if (!b1 && self->unk10a == 2) {
        flag40 = 0;
    } else {
        flag40 = 1;
    }
    void* g = pSaveLoadGame_2;
    if (g != nullptr) {
        uint32_t v = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(g) + 0x360);
        bool bit = (v >> 1) & 1;
        if (bit != 0) {
            void* p = self->unk300;
            if (p != nullptr) {
                uint8_t local50 = 0;
                AIProcess_GetLastGraphMotionVariables(p, &local50, &flag40);
            }
        }
    }
    uint8_t local48 = 0;
    if (b1) {
        void** vtbl = *reinterpret_cast<void***>(self->unk48);
        reinterpret_cast<void(*)(void*, int, uint8_t*)>(vtbl[0x11])(self->unk48, 5, &flag40);
        void** vtbl2 = *reinterpret_cast<void***>(self->unk48);
        reinterpret_cast<void(*)(void*, int, uint8_t*)>(vtbl2[0x11])(self->unk48, 7, &local48);
    }
    if (flag40 != 0 || local48 != 0) {
        return true;
    }
    return false;
}
}   // namespace ns_Actor_IsGraphSetGraphDriven

// @f4 0x140d7d8a0
namespace ns_Actor_GetTransformFromGraph {
class BSFixedString;
struct IMovementInterface {
    virtual ~IMovementInterface();
};

class IMovementMotionDrivenControl : public IMovementInterface {
public:
    bool IsMotionDriven() const
    {
        return (*reinterpret_cast<const Dispatch* const*>(this))->isMotionDriven(this);
    }

private:
    struct Dispatch {
        const void* precedingEntries[4];
        bool (*isMotionDriven)(const IMovementMotionDrivenControl*);
    };
};

class IMovementControllerRegisterInterface {
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual bool RegisterInterface(const BSFixedString&, IMovementInterface*) = 0;
    virtual IMovementInterface* GetInterface(const BSFixedString&) = 0;
    virtual const IMovementInterface* GetInterface(const BSFixedString&) const = 0;
    virtual void UnregisterInterface(const BSFixedString&) = 0;
};

class MovementControllerNPC : public IMovementControllerRegisterInterface {};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> class BSTSmartPointer {
public:
    T* get() const { return pointer; }

private:
    T* pointer;
};

class AIProcess {
public:
    void GetLastGraphMotionVariables(bool& allowRotation, bool& graphDriven) const;
};

// Interface key initialized from "IMovementMotionDrivenControl".
extern "C" BSFixedString IMovementMotionDrivenControl_TypeString;

class Actor {
public:
    bool GetTransformFromGraph() const;

private:
    bool UsesGraphTransform() const { return ((uiFlags >> 8) & 1) != 0; }
    char beforeCurrentProcess[0x300];
    AIProcess* pCurrentProcess;
    char beforeMovementController[0x318 - 0x308];
    BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount> spMovementController;
    char beforeFlags[0x43c - 0x320];
    uint32_t uiFlags;
};

// src: PC_PDB_2019 0x140d7d8a0
bool Actor::GetTransformFromGraph() const
{
    MovementControllerNPC* controller = spMovementController.get();
    const IMovementMotionDrivenControl* control = controller ?
        static_cast<IMovementMotionDrivenControl*>(controller->GetInterface(IMovementMotionDrivenControl_TypeString)) : 0;
    bool graphDriven = false;
    bool allowRotation = false;
    if (pCurrentProcess)
        pCurrentProcess->GetLastGraphMotionVariables(allowRotation, graphDriven);
    return (graphDriven || (control && !control->IsMotionDriven())) && UsesGraphTransform();
}
}   // namespace ns_Actor_GetTransformFromGraph

// @f4 0x140d7d940
namespace ns_Actor_IsPlayingPathingInterruptibleIdle {
// src: reasoned name (asks the object embedded at offset 0x48, through its virtual slot 17, for item 0x8 and
// returns the bool it writes back, false if it writes nothing).
bool Actor_IsPlayingPathingInterruptibleIdle(void* object)
{
    void* member = static_cast<char*>(object) + 0x48;
    bool result = 0;
    typedef void (*Fn)(void*, uint32_t, bool*);
    (*reinterpret_cast<Fn**>(member))[17](member, 0x8, &result);
    return result;
}
}   // namespace ns_Actor_IsPlayingPathingInterruptibleIdle

// @f4 0x140d7dac0
namespace ns_Actor_UpdateNonRenderSafe {
// addr: 0x140d7dac0
// src: Fallout4 PC_PDB_2019 0x140d7dac0

extern float appTimer_fDelta;  // frame delta

class Actor;

float AIProcess_GetElevatorFadeTimer(const float* const* p);  // ReadOptionalFloatAt10Offset230

class AIProcess
{
public:
	enum FADE_STATE { kFadeOut = 2 };
	void AIProcess_Update3dModel(Actor* apActor, bool abForce);  // Update3dModel
	FADE_STATE AIProcess_GetFadeState() const;  // GetFadeState
	void AIProcess_FadeIn(Actor* apActor, bool abInstant);  // FadeIn
	void AIProcess_SetElevatorFadeTimer(float afTime);  // SetElevatorFadeTimer
	bool AIProcess_FadeUpdate(Actor* apActor, float afDelta);  // FadeUpdate
	enum PROCESS_TYPE { PROCESS_HIGH = 0, PROCESS_NONE = 4 };
	uint8_t unk00[0xDF];
	unsigned char cProcessLevel;
	PROCESS_TYPE GetProcessLevel() const { return static_cast<PROCESS_TYPE>(cProcessLevel); }
};

class TESObjectCELL
{
public:
	uint8_t unk00[0x10];
	unsigned int cellFlags;
	bool IsInterior() const { return (cellFlags >> 4) & 1; }
};

class Actor
{
public:
	virtual void Actor_UpdateNonRenderSafe(float afDelta);  // UpdateNonRenderSafe
	bool IsFlag21() const { return (uiFlags >> 21) & 1; }
	void Actor_CheckForCellChange();  // CheckForCellChange
	uint8_t unk08[8];
	unsigned int uiFlags;
	uint8_t unk14[0xA4];
	TESObjectCELL* parentCell;
	uint8_t unkC0[0x20];
	void* pObjectReference;
	uint8_t unkE8[0x218];
	AIProcess* currentProcess;
};

void Actor::Actor_UpdateNonRenderSafe(float)
{
	if (IsFlag21())
		return;
	if (currentProcess) {
		currentProcess->AIProcess_Update3dModel(this, false);
		if (parentCell && parentCell->IsInterior() && currentProcess->AIProcess_GetFadeState() == AIProcess::kFadeOut) {
			const float fTimer = AIProcess_GetElevatorFadeTimer(reinterpret_cast<const float* const*>(currentProcess));
			if (!(fTimer > 0.0f))
				currentProcess->AIProcess_FadeIn(this, false);
			else
				currentProcess->AIProcess_SetElevatorFadeTimer(fTimer - appTimer_fDelta);
		}
		if ((currentProcess ? currentProcess->GetProcessLevel() : AIProcess::PROCESS_NONE) == AIProcess::PROCESS_HIGH)
			currentProcess->AIProcess_FadeUpdate(this, 0.0f);
	}
	if (pObjectReference)
		Actor_CheckForCellChange();
}
}   // namespace ns_Actor_UpdateNonRenderSafe

// @f4 0x140d7dd80
namespace ns_Actor_ShouldSaveAnimationData {
class BGSSaveLoadGame {
public:
    char precedingFlags[0x360];
    uint32_t flags;

    bool IsSaving() const { return ((flags >> 2) & 1) != 0; }
};
extern BGSSaveLoadGame* pSaveLoadGame_2;

class Actor {
public:
    bool ShouldSaveAnimationData() const;
    typedef bool (*AnimationSaveQuery)(const Actor*);
    struct Dispatch {
        void* precedingSaveQueries[0x4e0 / sizeof(void*)];
        AnimationSaveQuery shouldSaveOutsideSaveGame;
        AnimationSaveQuery shouldSaveAnimationOnSaving;
    };
    const Dispatch* dispatch;
};

// src: PC_PDB_2019 0x140d7dd80
bool Actor::ShouldSaveAnimationData() const
{
    return pSaveLoadGame_2 &&
        ((pSaveLoadGame_2->IsSaving() && dispatch->shouldSaveAnimationOnSaving(this)) ||
         (!pSaveLoadGame_2->IsSaving() && dispatch->shouldSaveOutsideSaveGame(this)));
}
}   // namespace ns_Actor_ShouldSaveAnimationData

// @f4 0x140d7dfe0
namespace ns_Actor_ClearAnimationStates {
// Callees of Actor::ClearAnimationStates.
extern "C" void Actor_SetGunState(void* actor, int gunState, bool notify);
extern "C" void AIProcess_ResetCullWeapons(void* process);

// Stand-in for the ActorState subobject; the vtable slot used below is 0x108 / 8 = 33.
struct ActorStateStub
{
    virtual void v00() {}
    virtual void v01() {}
    virtual void v02() {}
    virtual void v03() {}
    virtual void v04() {}
    virtual void v05() {}
    virtual void v06() {}
    virtual void v07() {}
    virtual void v08() {}
    virtual void v09() {}
    virtual void v10() {}
    virtual void v11() {}
    virtual void v12() {}
    virtual void v13() {}
    virtual void v14() {}
    virtual void v15() {}
    virtual void v16() {}
    virtual void v17() {}
    virtual void v18() {}
    virtual void v19() {}
    virtual void v20() {}
    virtual void v21() {}
    virtual void v22() {}
    virtual void v23() {}
    virtual void v24() {}
    virtual void v25() {}
    virtual void v26() {}
    virtual void v27() {}
    virtual void v28() {}
    virtual void v29() {}
    virtual void v30() {}
    virtual void v31() {}
    virtual void v32() {}
    virtual void SetWeaponMagicDrawn(bool drawn) {}

    unsigned int meleeAttackState; // +0x08
    unsigned int stanceBits;       // +0x0c
};

struct ActorStub
{
    char pad000[0x128];
    ActorStateStub actorState;          // +0x128
    char pad138[0x2d0 - 0x138];
    unsigned int flags;                 // +0x2d0
    char pad2d4[0x300 - 0x2d4];
    void* pCurrentProcess;              // +0x300
    char pad308[0x43c - 0x308];
    unsigned int uiFlags;               // +0x43c
};

// Actor::ClearAnimationStates  // src: PDB 1.10.155
void Actor_ClearAnimationStates(ActorStub* actor)
{
    ActorStateStub* state = &actor->actorState;
    state->meleeAttackState &= 0xf1ffffffu;
    Actor_SetGunState(actor, 0, true);
    state->SetWeaponMagicDrawn(false);
    actor->uiFlags &= ~0x4000u;
    actor->flags &= ~0x10u;

    unsigned int packed = state->stanceBits;
    unsigned int stance;
    if ((((packed >> 11) & 7) - 2) <= 3)
        stance = 0;
    else
        stance = (actor->actorState.stanceBits >> 11) & 7;
    state->stanceBits = (packed & 0xffdfc7ffu) | ((stance & 7) << 11);

    void* process = actor->pCurrentProcess;
    if (process != nullptr)
        AIProcess_ResetCullWeapons(process);
}
}   // namespace ns_Actor_ClearAnimationStates

// @f4 0x140d7e080
namespace ns_Actor_ClearAttackStates {
// Actor::ClearAttackStates  // src: PDB 1.10.155

class AIProcess;

// Callback object the per-item iteration hands to each equipped item.
struct AttackFunctor
{
	char dummy;
};

// Reference wrapper the iteration stores the address of the callback in.
struct EquippedItemFunctor
{
	const AttackFunctor* arFunctor;
};

class Actor
{
public:
	char pad_0000[0x130];
	unsigned int nMoveMode : 14;        // src: PDB 1.10.155
	unsigned int nFlyState : 3;         // src: PDB 1.10.155
	unsigned int nLifeState : 4;        // src: PDB 1.10.155
	unsigned int nKnockState : 4;       // src: PDB 1.10.155
	unsigned int nMeleeAttackState : 3; // src: PDB 1.10.155
	char pad_0134[0x300 - 0x134];
	AIProcess* pCurrentProcess;         // src: PDB 1.10.155

	void ClearAttackStates();
};

void AIProcess_ForEachEquippedItem_lambda_78a1ec2e(AIProcess* pProcess, unsigned char eFormType, EquippedItemFunctor* pFunctor);
void Actor_SetGunState(Actor* pActor, int eGunState, bool bEquip);

void Actor::ClearAttackStates()
{
	if ( pCurrentProcess != nullptr )
	{
		AttackFunctor functor = {};
		EquippedItemFunctor wrapper;
		wrapper.arFunctor = &functor;
		AIProcess_ForEachEquippedItem_lambda_78a1ec2e(pCurrentProcess, 0x2B, &wrapper);
	}
	nMeleeAttackState = 0;
	Actor_SetGunState(this, 0, true);
}
}   // namespace ns_Actor_ClearAttackStates

// @f4 0x140d7e5d0
namespace ns_Actor_ResetGreetingTimer {
void AIProcess_SetGreetingTimer(char*, float, void*, void*);
extern float fAIGreetingTimer_uValue_str;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void Actor_ResetGreetingTimer(char* arg0, void* arg1, void* arg2, void* arg3)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x300));
    float value2 = fAIGreetingTimer_uValue_str;
    AIProcess_SetGreetingTimer(value1, value2, arg2, arg3);
}
}   // namespace ns_Actor_ResetGreetingTimer

// @f4 0x140d7e5f0
namespace ns_Actor_SayCrimeDialogue {
class AIProcess;
class Actor;
class BGSDialogueBranch;
class TESFaction;
class TESObjectREFR;

namespace PackageNS {
enum CRIME_TYPE { CRIME_NONE = -1 };
}
enum DIALOGUE_TYPE { DIALOGUE_TYPE_NONE = -1 };
enum DIALOGUE_SUBTYPE { DIALOGUE_SUBTYPE_NONE = -1 };

class TESForm {
public:
    virtual void FormMethod0();
    virtual void FormMethod1();
    virtual void FormMethod2();
    virtual void FormMethod3();
    virtual void FormMethod4();
    virtual void FormMethod5();
    virtual void FormMethod6();
    virtual void FormMethod7();
    virtual void FormMethod8();
    virtual void FormMethod9();
    virtual void FormMethod10();
    virtual void FormMethod11();
    virtual void FormMethod12();
    virtual void FormMethod13();
    virtual void FormMethod14();
    virtual void FormMethod15();
    virtual void FormMethod16();
    virtual void FormMethod17();
    virtual void FormMethod18();
    virtual void FormMethod19();
    virtual void FormMethod20();
    virtual void FormMethod21();
    virtual void FormMethod22();
    virtual void FormMethod23();
    virtual void FormMethod24();
    virtual void FormMethod25();
    virtual void FormMethod26();
    virtual void FormMethod27();
    virtual void FormMethod28();
    virtual void FormMethod29();
    virtual void FormMethod30();
    virtual void FormMethod31();
    virtual void FormMethod32();
    virtual void FormMethod33();
    virtual void FormMethod34();
    virtual void FormMethod35();
    virtual void FormMethod36();
    virtual void FormMethod37();
    virtual void FormMethod38();
    virtual void FormMethod39();
    virtual void FormMethod40();
    virtual void FormMethod41();
    virtual void FormMethod42();
    virtual void FormMethod43();
    virtual void FormMethod44();
    virtual void FormMethod45();
    virtual void FormMethod46();
    virtual void FormMethod47();
    virtual void FormMethod48();
    virtual void FormMethod49();
    virtual void FormMethod50();
    virtual void FormMethod51();
    virtual void FormMethod52();
    virtual void FormMethod53();
    virtual void FormMethod54();
    virtual void FormMethod55();
    virtual void FormMethod56();
    virtual void FormMethod57();
    virtual void FormMethod58();
    virtual void FormMethod59();
    virtual void FormMethod60();
    virtual void FormMethod61();
    virtual void FormMethod62();
    virtual void FormMethod63();
    virtual void FormMethod64();
    virtual void FormMethod65();
    virtual void FormMethod66();
    virtual void FormMethod67();
    virtual void FormMethod68();
    virtual void FormMethod69();
    virtual void FormMethod70();
    virtual void FormMethod71();
    virtual void FormMethod72();
    virtual void FormMethod73();
    void* sourceFiles;
    unsigned int formFlags;
    unsigned int formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};

class TESBoundObject : public TESForm {
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    unsigned int uiRefCount;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    virtual void RefMethod74();
    virtual void RefMethod75();
    virtual void RefMethod76();
    virtual void RefMethod77();
    virtual void RefMethod78();
    virtual void RefMethod79();
    virtual void RefMethod80();
    virtual void RefMethod81();
    virtual void RefMethod82();
    virtual void RefMethod83();
    virtual void RefMethod84();
    virtual void RefMethod85();
    virtual void RefMethod86();
    virtual void RefMethod87();
    virtual void RefMethod88();
    virtual void RefMethod89();
    virtual void RefMethod90();
    virtual void RefMethod91();
    virtual void RefMethod92();
    virtual void RefMethod93();
    virtual void RefMethod94();
    virtual void RefMethod95();
    virtual void RefMethod96();
    virtual void StopCurrentDialogue(bool abForce);
    virtual void RefMethod98();
    virtual void RefMethod99();
    virtual void RefMethod100();
    virtual void RefMethod101();
    virtual void RefMethod102();
    virtual void RefMethod103();
    virtual void RefMethod104();
    virtual void RefMethod105();
    virtual void RefMethod106();
    virtual void RefMethod107();
    virtual void RefMethod108();
    virtual void RefMethod109();
    virtual void RefMethod110();
    virtual void RefMethod111();
    virtual void RefMethod112();
    virtual void RefMethod113();
    virtual void RefMethod114();
    virtual void RefMethod115();
    virtual void RefMethod116();
    virtual void RefMethod117();
    virtual void RefMethod118();
    virtual void RefMethod119();
    virtual void RefMethod120();
    virtual void RefMethod121();
    virtual void RefMethod122();
    virtual void RefMethod123();
    virtual void RefMethod124();
    virtual void RefMethod125();
    virtual void RefMethod126();
    virtual void RefMethod127();
    virtual void RefMethod128();
    virtual void RefMethod129();
    virtual void RefMethod130();
    virtual void RefMethod131();
    virtual void RefMethod132();
    virtual void RefMethod133();
    virtual void RefMethod134();
    virtual void RefMethod135();
    virtual void RefMethod136();
    virtual void RefMethod137();
    virtual void RefMethod138();
    virtual void RefMethod139();
    virtual void RefMethod140();
    virtual void RefMethod141();
    virtual void RefMethod142();
    virtual void RefMethod143();
    virtual void RefMethod144();
    virtual void RefMethod145();
    virtual void RefMethod146();
    virtual void RefMethod147();
    virtual void RefMethod148();
    virtual void RefMethod149();
    virtual void RefMethod150();
    virtual void RefMethod151();
    virtual void RefMethod152();
    virtual void RefMethod153();
    virtual void RefMethod154();
    virtual void RefMethod155();
    virtual void RefMethod156();
    virtual void RefMethod157();
    virtual void RefMethod158();
    virtual void RefMethod159();
    virtual void RefMethod160();
    virtual void RefMethod161();
    virtual void RefMethod162();
    virtual void RefMethod163();
    virtual void RefMethod164();
    virtual void RefMethod165();
    virtual void RefMethod166();
    virtual void RefMethod167();
    virtual void RefMethod168();
    virtual void RefMethod169();
    virtual void RefMethod170();
    virtual void RefMethod171();
    virtual void RefMethod172();
    virtual void RefMethod173();
    virtual void RefMethod174();
    virtual void RefMethod175();
    virtual void RefMethod176();
    virtual void RefMethod177();
    virtual void RefMethod178();
    virtual void RefMethod179();
    virtual void RefMethod180();
    virtual void RefMethod181();
    virtual void RefMethod182();
    virtual void RefMethod183();
    virtual void RefMethod184();
    virtual void RefMethod185();
    virtual void RefMethod186();
    virtual void RefMethod187();
    virtual void RefMethod188();
    virtual void RefMethod189();
    virtual void RefMethod190();
    virtual void RefMethod191();
    virtual bool IsDead(bool abNotEssential) const;
    virtual void RefMethod193();
    virtual void RefMethod194();
    virtual void RefMethod195();
    virtual void RefMethod196();
    virtual void RefMethod197();
    TESForm* GetOwner() const;
    char refData[0xe0 - 0x30];
    TESBoundObject* pObjectReference;
    char refTail[0x110 - 0xe8];
};

template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle();
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}
    unsigned int iBits;
};

extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;
template <int I, int J>
BSUntypedPointerHandle<I, J>::BSUntypedPointerHandle() : iBits(BSUntypedPointerHandle_21_5_hNull.iBits) {}

template <class T, class Handle>
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    template <class U>
    BSPointerHandle(const BSPointerHandle<U, Handle>& aRhs) : Handle(aRhs) {}
    template <class U>
    BSPointerHandle& operator=(const BSPointerHandle<U, Handle>& aRhs)
    {
        this->iBits = aRhs.iBits;
        return *this;
    }
};

class HandleManager;
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > HandleType;
    static HandleType CreateHandle(T* apPtr);
    static HandleType GetHandle(T* apPtr)
    {
        if (apPtr && (apPtr->uiRefCount & 0x3ff) == 0)
            return HandleType();
        return CreateHandle(apPtr);
    }
};

class AIProcess {
public:
    bool ProcessGreet(Actor* apActor, DIALOGUE_TYPE aeType, DIALOGUE_SUBTYPE aeSubtype, TESObjectREFR* apTarget, BGSDialogueBranch* apBranch, bool abForceSub, bool abStop, bool abQue, bool abSayCallBack);
};

class Actor : public TESObjectREFR {
public:
    TESFaction* GetCrimeTrackingFaction() const;
    void SayCrimeDialogue(PackageNS::CRIME_TYPE aeType, Actor* apCriminal, TESObjectREFR* apTarget, DIALOGUE_SUBTYPE eSubType);
    bool GetFlag13() const { return (uiFlags >> 13) & 1; }
    char actorData[0x300 - 0x110];
    AIProcess* pCurrentProcess;
    char actorData2[0x37c - 0x308];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hDialogueItemTarget;
    char actorData3[0x43c - 0x380];
    unsigned int uiFlags;
    unsigned int uiMoreFlags;
};

typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;

extern __declspec(thread) TESForm* Script_pCrimeVictim;

static inline TESForm*& GetSpeaker() { return Script_pCrimeVictim; }
// src: PC_PDB_2019 0x140d7e5f0
void Actor::SayCrimeDialogue(PackageNS::CRIME_TYPE aeType, Actor* apCriminal, TESObjectREFR* apTarget, DIALOGUE_SUBTYPE eSubType)
{
    if (IsDead(true) || !GetFlag13() || !GetCrimeTrackingFaction())
        return;
    if (apTarget) {
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hcriminal = ActorManager::GetHandle(apCriminal);
        Actor* ptarget = apTarget->formType == 0x41 ? static_cast<Actor*>(apTarget) : 0;
        if (ptarget)
            Script_pCrimeVictim = ptarget->pObjectReference;
        else
            Script_pCrimeVictim = apTarget->GetOwner();
        if (aeType == 3 || aeType == 4) {
            if (ptarget) {
                Script_pCrimeVictim = ptarget->pObjectReference;
                hDialogueItemTarget = ActorManager::GetHandle(ptarget);
            }
        } else {
            hDialogueItemTarget = hcriminal;
        }
    }
    StopCurrentDialogue(true);
    pCurrentProcess->ProcessGreet(this, static_cast<DIALOGUE_TYPE>(3), eSubType, apTarget, 0, false, false, true, false);
    Script_pCrimeVictim = 0;
}
}   // namespace ns_Actor_SayCrimeDialogue

// @f4 0x140d7e7a0
namespace ns_Actor_CheckRelationshipValueforCrime {
struct Object;
struct Type1_e0;
struct Arg2;

struct Object
{
	char pad00[0xe0];
	Type1_e0* pe0;
};

struct Type1_e0
{
	char pad00[0x70];
	unsigned int u70;
};

struct Arg2
{
	char pad00[0x100];
	unsigned __int64 u100;
};

extern unsigned __int64 pPlayer_2;
float ExtraDataList_GetFavorCost(unsigned __int64);
unsigned char PlayerCharacter_CalculateRelationshipShouldIgnoreCrime(unsigned __int64, Object*, unsigned int);

unsigned char Actor_CheckRelationshipValueforCrime(Object* apThis, unsigned int auiArg1, Arg2* apArg2)
{
	Type1_e0* v0 = apThis->pe0;
	if (v0)
	{
	if (((unsigned char)(v0->u70 >> 5) & 1))
	{
	unsigned int v1;
	v1 = (unsigned int)auiArg1;
	if (apArg2)
	{
	float r0 = ExtraDataList_GetFavorCost(apArg2->u100);
	v1 = (unsigned int)auiArg1 + (int)(r0);
	}
	unsigned char r1 = PlayerCharacter_CalculateRelationshipShouldIgnoreCrime(pPlayer_2, apThis, (int)v1 < 1 ? 1 : v1);
	return !(unsigned char)r1;
	}
	}
	return 0;
}
}   // namespace ns_Actor_CheckRelationshipValueforCrime

// @f4 0x140d7e820
namespace ns_Actor_UpdateQueuedScenegraph {
uint64_t Actor_UpdateSceneGraph(uint64_t, uint8_t);

uint8_t Actor_UpdateQueuedScenegraph(uint64_t arg1)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x2d0);
    if (!((value1 & 1) == 0)) {
        Actor_UpdateSceneGraph(arg1, 1);
        *reinterpret_cast<uint32_t*>(arg1 + 0x2d0) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x2d0) & 0xfffffffeu);
        return 1;
    }
    return 0;
}
}   // namespace ns_Actor_UpdateQueuedScenegraph

// @f4 0x140d7e860
namespace ns_Actor_ClearFromEquippedItems {
void AIProcess_ClearEquippedItem(char*, char*, char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void Actor_ClearFromEquippedItems(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x300));
    if (value1 != 0) {
        AIProcess_ClearEquippedItem(value1, arg0, arg1, 0);
    }
}
}   // namespace ns_Actor_ClearFromEquippedItems

// @f4 0x140d7ec20
namespace ns_Actor_ReparentWeapon {
void TaskQueueInterface_QueueReparentWeapon(char*, char*, char*, uint32_t, uint8_t);
extern char* TaskQueueInterface_pInstance;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void Actor_ReparentWeapon(char* arg0, char* arg1, uint32_t arg2, uint8_t arg3)
{
    if (arg1 != 0) {
        char* value1 = TaskQueueInterface_pInstance;
        TaskQueueInterface_QueueReparentWeapon(value1, arg0, arg1, arg2, arg3);
    }
}
}   // namespace ns_Actor_ReparentWeapon

// @f4 0x140d7ec50
namespace ns_Actor_SetCrimeGoldValue {
void TESFaction_SetCrimeGoldValue(char*, char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void Actor_SetCrimeGoldValue(char* arg0, char* arg1, char* arg2, uint32_t arg3)
{
    if (arg1 != 0) {
        char* value1 = *reinterpret_cast<char**>((arg0 + 0xE0));
        TESFaction_SetCrimeGoldValue(arg1, value1, arg3);
    }
}
}   // namespace ns_Actor_SetCrimeGoldValue

// @f4 0x140d7ec80
namespace ns_Actor_ModCrimeGoldValue {
void TESFaction_ModCrimeGoldValue(char*, char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t Actor_ModCrimeGoldValue(char* arg0, char* arg1, char* arg2, uint32_t arg3)
{
    if (arg1 != 0) {
        char* value1 = *reinterpret_cast<char**>((arg0 + 0xE0));
        TESFaction_ModCrimeGoldValue(arg1, value1, arg3);
    }
    return arg3;
}
}   // namespace ns_Actor_ModCrimeGoldValue

// @f4 0x140d7ecc0
namespace ns_Actor_RemoveCrimeGoldValue {
void TESFaction_ModCrimeGoldValue(char*, char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void Actor_RemoveCrimeGoldValue(char* arg0, char* arg1, char* arg2, uint32_t arg3)
{
    if (arg1 != 0) {
        char* value1 = *reinterpret_cast<char**>((arg0 + 0xE0));
        TESFaction_ModCrimeGoldValue(arg1, value1, arg3);
    }
}
}   // namespace ns_Actor_RemoveCrimeGoldValue

// @f4 0x140d7ecf0
namespace ns_Actor_GetCrimeGoldValue {
struct Item;
struct Data;
uint32_t TESFaction_GetCrimeGoldValue(Item* item, Data* data);

// src: reasoned name
struct Object {
    char unknown000[0xe0];
    Data* data;

    uint32_t Actor_GetCrimeGoldValue(Item* item);
};

// Checks the item against the object's data; false for no item.
uint32_t Object::Actor_GetCrimeGoldValue(Item* item)
{
    if (item) return TESFaction_GetCrimeGoldValue(item, data); return 0;
}
}   // namespace ns_Actor_GetCrimeGoldValue

// @f4 0x140d7ed10
namespace ns_Actor_GetCrimeTrackingFaction {
class ExtraDataList;
class TESFaction;

// src: RTTI (class name)
class BSExtraData
{
public:
    virtual ~BSExtraData() throw();
    char pad08[0x18 - 8];
    uint8_t flag;                   // 0x18
    char pad19[0x38 - 0x19];
    TESFaction* faction;            // 0x38
};

BSExtraData* GetFactionChangesExtraData(const ExtraDataList* list);

struct ActorProcess
{
    char pad00[0x2c8];
    TESFaction* faction;            // 0x2c8
};

class Actor
{
public:
    TESFaction* Actor_GetCrimeTrackingFaction();

    char pad00[0xe0];
    ActorProcess* process;    // 0xe0
    char padE8[0x100 - 0xe8];
    ExtraDataList* extraList;           // 0x100
    char pad108[0x43e - 0x108];
    uint8_t flags43e;                   // 0x43e
};

int Actor_GetFactionRank(Actor* actor, TESFaction* faction, void* extra);

TESFaction* Actor::Actor_GetCrimeTrackingFaction()
{
    TESFaction* result = 0;
    if (!(flags43e & 1))
    {
        BSExtraData* extra = GetFactionChangesExtraData(extraList);
        if (extra)
            result = extra->faction;
        if (!result && !(extra && extra->flag != 0))
        {
            ActorProcess* p = process;
            if (p)
                result = p->faction;
        }
        if (result && Actor_GetFactionRank(this, result, 0) < 0)
            result = 0;
    }
    return result;
}
}   // namespace ns_Actor_GetCrimeTrackingFaction

// @f4 0x140d7eda0
namespace ns_Actor_SetCrimeTrackingFaction {
// src: PC_PDB_2019 0x140d7eda0

struct TESFaction {
    char pad_0000[0x58];
    uint32_t flags58raw;
};

struct ExtraDataList;

struct Actor {
    virtual void vfunc_0000();
    virtual void vfunc_0001();
    virtual void vfunc_0002();
    virtual void vfunc_0003();
    virtual void vfunc_0004();
    virtual void vfunc_0005();
    virtual void vfunc_0006();
    virtual void vfunc_0007();
    virtual void vfunc_0008();
    virtual void vfunc_0009();
    virtual void vfunc_0010();
    virtual void vfunc_0011();
    virtual void vfunc_0012();
    virtual void vfunc_0013();
    virtual void vfunc_0014();
    virtual void vfunc_0015();
    virtual void vfunc_0016();
    virtual void vfunc_0017();
    virtual void vfunc_0018();
    virtual void vfunc_0019();
    virtual void vfunc_0020();
    virtual void vfunc_0021();
    virtual void vfunc_0022();
    virtual void vfunc_0023();
    virtual void vfunc_0024();
    virtual void vfunc_0025();
    virtual void vfunc_0026();
    virtual void vfunc_0027();
    virtual void vfunc_0028();
    virtual void vfunc_0029();
    virtual void vfunc_0030();
    virtual void vfunc_0031();
    virtual void vfunc_0032();
    virtual void vfunc_0033();
    virtual void vfunc_0034();
    virtual void vfunc_0035();
    virtual void vfunc_0036();
    virtual void vfunc_0037();
    virtual void vfunc_0038();
    virtual void vfunc_0039();
    virtual void vfunc_0040();
    virtual void vfunc_0041();
    virtual void vfunc_0042();
    virtual void vfunc_0043();
    virtual void vfunc_0044();
    virtual void vfunc_0045();
    virtual void vfunc_0046();
    virtual void vfunc_0047();
    virtual void vfunc_0048();
    virtual void vfunc_0049();
    virtual void vfunc_0050();
    virtual void vfunc_0051();
    virtual void vfunc_0052();
    virtual void vfunc_0053();
    virtual void vfunc_0054();
    virtual void vfunc_0055();
    virtual void vfunc_0056();
    virtual void vfunc_0057();
    virtual void vfunc_0058();
    virtual void vfunc_0059();
    virtual void vfunc_0060();
    virtual void vfunc_0061();
    virtual void vfunc_0062();
    virtual void vfunc_0063();
    virtual void vfunc_0064();
    virtual void vfunc_0065();
    virtual void vfunc_0066();
    virtual void vfunc_0067();
    virtual void vfunc_0068();
    virtual void vfunc_0069();
    virtual void vfunc_0070();
    virtual void vfunc_0071();
    virtual void vfunc_0072();
    virtual void vfunc_0073();
    virtual void vfunc_0074();
    virtual void vfunc_0075();
    virtual void vfunc_0076();
    virtual void vfunc_0077();
    virtual void vfunc_0078();
    virtual void vfunc_0079();
    virtual void vfunc_0080();
    virtual void vfunc_0081();
    virtual void vfunc_0082();
    virtual void vfunc_0083();
    virtual void vfunc_0084();
    virtual void vfunc_0085();
    virtual void vfunc_0086();
    virtual void vfunc_0087();
    virtual void vfunc_0088();
    virtual void vfunc_0089();
    virtual void vfunc_0090();
    virtual void vfunc_0091();
    virtual void vfunc_0092();
    virtual void vfunc_0093();
    virtual void vfunc_0094();
    virtual void vfunc_0095();
    virtual void vfunc_0096();
    virtual void vfunc_0097();
    virtual void vfunc_0098();
    virtual void vfunc_0099();
    virtual void vfunc_0100();
    virtual void vfunc_0101();
    virtual void vfunc_0102();
    virtual void vfunc_0103();
    virtual void vfunc_0104();
    virtual void vfunc_0105();
    virtual void vfunc_0106();
    virtual void vfunc_0107();
    virtual void vfunc_0108();
    virtual void vfunc_0109();
    virtual void vfunc_0110();
    virtual void vfunc_0111();
    virtual void vfunc_0112();
    virtual void vfunc_0113();
    virtual void vfunc_0114();
    virtual void vfunc_0115();
    virtual void vfunc_0116();
    virtual void vfunc_0117();
    virtual void vfunc_0118();
    virtual void vfunc_0119();
    virtual void vfunc_0120();
    virtual void vfunc_0121();
    virtual void vfunc_0122();
    virtual void vfunc_0123();
    virtual void vfunc_0124();
    virtual void vfunc_0125();
    virtual void vfunc_0126();
    virtual void vfunc_0127();
    virtual void vfunc_0128();
    virtual void vfunc_0129();
    virtual void vfunc_0130();
    virtual void vfunc_0131();
    virtual void vfunc_0132();
    virtual void vfunc_0133();
    virtual void vfunc_0134();
    virtual void vfunc_0135();
    virtual void vfunc_0136();
    virtual void vfunc_0137();
    virtual void vfunc_0138();
    virtual void vfunc_0139();
    virtual void vfunc_0140();
    virtual void vfunc_0141();
    virtual void vfunc_0142();
    virtual void vfunc_0143();
    virtual void vfunc_0144();
    virtual void vfunc_0145();
    virtual void vfunc_0146();
    virtual void vfunc_0147();
    virtual void vfunc_0148();
    virtual void vfunc_0149();
    virtual void vfunc_0150();
    virtual void vfunc_0151();
    virtual void vfunc_0152();
    virtual void vfunc_0153();
    virtual void vfunc_0154();
    virtual void vfunc_0155();
    virtual void vfunc_0156();
    virtual void vfunc_0157();
    virtual void vfunc_0158();
    virtual void vfunc_0159();
    virtual void vfunc_0160();
    virtual void vfunc_0161();
    virtual void vfunc_0162();
    virtual void vfunc_0163();
    virtual void vfunc_0164();
    virtual void vfunc_0165();
    virtual void vfunc_0166();
    virtual void vfunc_0167();
    virtual void vfunc_0168();
    virtual void vfunc_0169();
    virtual void vfunc_0170();
    virtual void vfunc_0171();
    virtual void vfunc_0172();
    virtual void vfunc_0173();
    virtual void vfunc_0174();
    virtual void vfunc_0175();
    virtual void vfunc_0176();
    virtual void vfunc_0177();
    virtual void vfunc_0178();
    virtual void vfunc_0179();
    virtual void vfunc_0180();
    virtual void vfunc_0181();
    virtual void vfunc_0182();
    virtual void vfunc_0183();
    virtual void vfunc_0184();
    virtual void vfunc_0185();
    virtual void vfunc_0186();
    virtual void vfunc_0187();
    virtual void vfunc_0188();
    virtual void vfunc_0189();
    virtual void vfunc_0190();
    virtual void vfunc_0191();
    virtual void vfunc_0192();
    virtual void vfunc_0193();
    virtual void vfunc_0194();
    virtual void vfunc_0195();
    virtual void vfunc_0196();
    virtual void vfunc_0197();
    virtual void vfunc_0198();
    virtual void vfunc_0199();
    virtual void vfunc_0200();
    virtual void vfunc_0201();
    virtual void vfunc_0202();
    virtual void vfunc_0203();
    virtual void vfunc_0204();
    virtual void vfunc_0205();
    virtual void vfunc_0206();
    virtual void vfunc_0207();
    virtual void vfunc_0208();
    virtual void vfunc_0209();
    virtual void vfunc_0210();
    virtual void vfunc_0211();
    virtual void vfunc_0212();
    virtual void vfunc_0213();
    virtual void vfunc_0214();
    virtual void vfunc_0215();
    virtual void vfunc_0216();
    virtual void vfunc_0217();
    virtual void vfunc_0218();
    virtual void vfunc_0219();
    virtual void vfunc_0220();
    virtual void vfunc_0221();
    virtual void vfunc_0222();
    virtual void vfunc_0223();
    virtual void vfunc_0224();
    virtual void vfunc_0225();
    virtual void vfunc_0226();
    virtual void vfunc_0227();
    virtual void vfunc_0228();
    virtual void vfunc_0229();
    virtual void vfunc_0230();
    virtual void vfunc_0231();
    virtual void vfunc_0232();
    virtual void vfunc_0233();
    virtual void vfunc_0234();
    virtual void vfunc_0235();
    virtual void vfunc_0236();
    virtual void vfunc_0237();
    virtual void vfunc_0238();
    virtual void vfunc_0239();
    virtual void vfunc_0240();
    virtual void vfunc_0241();
    virtual void vfunc_0242();
    virtual void vfunc_0243();
    virtual void vfunc_0244();
    virtual void vfunc_0245();
    virtual void vfunc_0246();
    virtual void vfunc_0247();
    virtual void vfunc_0248();
    virtual void vfunc_0249();
    virtual void vfunc_0250();
    virtual void vfunc_0251();
    virtual void vfunc_0252();
    virtual void vfunc_0253();
    virtual void vfunc_0254();
    virtual void vfunc_0255();
    virtual void vfunc_0256();
    virtual void vfunc_0257();
    virtual void vfunc_0258();
    virtual void vfunc_0259();
    virtual void vfunc_0260();
    virtual void vfunc_0261();
    virtual void vfunc_0262();
    virtual void vfunc_0263();
    virtual void vfunc_0264();
    virtual void vfunc_0265();
    virtual uint8_t IsCrimeFactionBlocked();
    char pad_0008[0x100 - 8];
    ExtraDataList* pExtraDataList;
    void SetCrimeTrackingFaction(TESFaction* apFaction);
};

void ExtraDataList_AddCrimeFaction(ExtraDataList* apList, TESFaction* apFaction);
void Actor_AddFaction(Actor* apActor, TESFaction* apFaction, uint32_t auFlag);

void Actor::SetCrimeTrackingFaction(TESFaction* apFaction)
{
    if (apFaction) {
        bool uShifted = ((apFaction->flags58raw >> 6) & 1) != 0;
        if (!uShifted) {
            return;
        }
        if (!IsCrimeFactionBlocked()) {
            Actor_AddFaction(this, apFaction, 1);
        }
    }
    ExtraDataList_AddCrimeFaction(pExtraDataList, apFaction);
}
}   // namespace ns_Actor_SetCrimeTrackingFaction

// @f4 0x140d7ee00
namespace ns_Actor_CalculateSellsBuysObject {
class BGSListForm;
class BGSComponent;
class Actor;
template <class T, class Allocator> class BSTArray;
class BSTArrayHeapAllocator;

class TESForm {
public:
    enum FormType : uint8_t { kMisc = 0x23, kVendorExcluded = 0x2f };
    virtual ~TESForm();
    unsigned char beforeFormType[0x12];
    FormType formType;
};

class TESBoundObject : public TESForm {};
struct ComponentCount {
    BGSComponent* component;
    uint64_t count;
};
class TESObjectMISC : public TESBoundObject {
    unsigned char beforeComponents[0x138];
public:
    BSTArray<ComponentCount, BSTArrayHeapAllocator>* components;
};

class BGSKeywordForm {
public:
    static BGSKeywordForm* GetFormAsKeywordForm(TESForm* form);
};

class TESFaction {
    unsigned char beforeVendorOptions[0xb0];
public:
    uint8_t buysStolen;
    uint8_t notBuySell;
    uint8_t sellsStolen;
private:
    unsigned char beforeBuySellList[0x15];
public:
    BGSListForm* vendorBuySellList;
};

struct VendorKeywordVisitor {
    bool& matches;
    Actor& vendor;
};
struct VendorComponentVisitor {
    Actor& vendor;
    bool& matches;
};
extern "C" void BGSKeywordForm_ForEachKeyword_lambda_3c5f421d(BGSKeywordForm* form, const VendorKeywordVisitor& visitor);
extern "C" void BGSTypedFormValuePair_ForEachPair_lambda_3c472706(const VendorComponentVisitor& visitor,
    BSTArray<ComponentCount, BSTArrayHeapAllocator>* components);

class Actor {
public:
    bool CalculateSellsBuysObject(TESBoundObject* object, bool stolen, bool buying,
        bool ignoreStolenRestrictions, bool ignoreKeywords);
    void CalculateCurrentVendorFaction();
private:
    unsigned char beforeVendorFaction[0x330];
    TESFaction* vendorFaction;
};

// src: PC_PDB_2019 0x140d7ee00
bool Actor::CalculateSellsBuysObject(TESBoundObject* object, bool stolen, bool buying,
    bool ignoreStolenRestrictions, bool ignoreKeywords) {
    bool eligible = false;
    if (object && object->formType != TESForm::kVendorExcluded) {
        bool checkComponents = true;
        CalculateCurrentVendorFaction();
        if (vendorFaction && (vendorFaction->vendorBuySellList || vendorFaction->notBuySell)) {
            if (BGSKeywordForm* keywords = BGSKeywordForm::GetFormAsKeywordForm(object)) {
                if (ignoreKeywords) {
                    eligible = true;
                    checkComponents = false;
                } else {
                    if (vendorFaction->vendorBuySellList) {
                        VendorKeywordVisitor visitor = {eligible, *this};
                        BGSKeywordForm_ForEachKeyword_lambda_3c5f421d(keywords, visitor);
                        checkComponents = !eligible;
                    }
                    if (vendorFaction->notBuySell)
                        eligible = !eligible;
                }
            }
            const bool hasBuySellList = vendorFaction->vendorBuySellList != 0;
            if ((checkComponents & hasBuySellList) && object->formType == TESForm::kMisc) {
                VendorComponentVisitor visitor = {*this, eligible};
                BGSTypedFormValuePair_ForEachPair_lambda_3c472706(visitor, static_cast<TESObjectMISC*>(object)->components);
            }
            if (eligible && stolen && !ignoreStolenRestrictions)
                eligible = (buying && vendorFaction->buysStolen) || (!buying && vendorFaction->sellsStolen);
        }
    }
    return eligible;
}
}   // namespace ns_Actor_CalculateSellsBuysObject

// @f4 0x140d80290
namespace ns_Actor_InitiateSummonCreatureDefendPackage {
struct Actor;
struct Entry;
struct Node;

struct Actor
{
    void InitiateSummonCreatureDefendPackage(void*);

    virtual void unknown000();
    virtual void unknownVirtual008();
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
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual void unknown1d8();
    virtual void unknown1e0();
    virtual void unknown1e8();
    virtual void unknown1f0();
    virtual void unknown1f8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void unknown248();
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2a0();
    virtual void unknown2a8();
    virtual void unknown2b0();
    virtual void unknown2b8();
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual int64_t unknown2d8();
    virtual int64_t unknown2e0();

    uint8_t unknown008[0x2f8];
    void* unknown300;
};

struct Entry
{
    uint8_t unknown000[0x28];
    uint16_t unknown028;
};

struct Node
{
    uint8_t unknown000[0x68];
    uint64_t unknown068;
};

extern float fSummonedCreatureMinFollowDist_uValue_str;
extern float fSummonedCreatureMaxFollowDist_uValue_str;
void TESPackage_SetScriptPackage(Node*, bool);  // TESPackage::SetScriptPackage (src: PDB 1.10.155)
Node* Actor_GetCurrentEditorPackage(void*);  // Actor::GetCurrentEditorPackage (src: PDB 1.10.155)
Node* Actor_InitiateEscortFollowerPackage(Actor*, void*, void*, Node*, float, float, bool, bool);  // Actor::InitiateEscortFollowerPackage (src: PDB 1.10.155)
Entry* AIProcess_GetActorPackageThatIsRunning(void*);  // AIProcess::GetActorPackageThatIsRunning (src: PDB 1.10.155)

// src: PDB 1.10.155 (function name, class names)
void Actor::InitiateSummonCreatureDefendPackage(void* object)
{
    int64_t value;
    Node* node;
    Entry* entry;

    if (object != NULL && (value = this->unknown2e0()) == 0 && (value = this->unknown2d8()) == 0)
    {
        node = Actor_GetCurrentEditorPackage(object);
        node = Actor_InitiateEscortFollowerPackage(this, object, NULL, node, fSummonedCreatureMinFollowDist_uValue_str, fSummonedCreatureMaxFollowDist_uValue_str, false, true);
        entry = AIProcess_GetActorPackageThatIsRunning(this->unknown300);
        if (entry != NULL && node != NULL)
        {
            TESPackage_SetScriptPackage(node, true);
            entry->unknown028 = entry->unknown028 & 0xfc80;
            node->unknown068 = 0;
        }
    }
}
}   // namespace ns_Actor_InitiateSummonCreatureDefendPackage

// @f4 0x140d81290
namespace ns_Actor_ClearMovementBlockedPackage {
extern "C" void* AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(void* self);
extern "C" void TESPackage_SetIsCreated(void* self, bool flag);
extern "C" void Actor_EndInterruptPackage(void* self, uint32_t flag);

struct Cls {
    uint8_t unk00[0x300];
    void* ptr300;
};

struct Node {
    uint8_t unk00[0x20];
    Node* ptr20;
    uint8_t unk28[0x24];
    uint8_t flag24;
};

extern "C" void Actor_ClearMovementBlockedPackage(Cls* self)
{
    void* p = self->ptr300;
    if (p == nullptr) {
        return;
    }
    void* rax = AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(p);
    Node* rdx = static_cast<Node*>(self->ptr300);
    Node* rcx = rdx->ptr20;
    if (rax != nullptr && *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(rax) + 0x24) == 0x24) {
        Actor_EndInterruptPackage(self, 0);
        return;
    }
    if (rcx == nullptr) {
        return;
    }
    if (*reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(rcx) + 0x24) != 0x24) {
        return;
    }
    TESPackage_SetIsCreated(rcx, true);
    Actor_EndInterruptPackage(self, 0);
}
}   // namespace ns_Actor_ClearMovementBlockedPackage

// @f4 0x140d816d0
namespace ns_Actor_InitiateWaitForDialoguePackage {
extern __declspec(thread) int etMemContextS_2;

class TESForm;
class Actor;

struct SavedContext {
    int value;
};

struct ActorHandle {
    uint32_t bits;

    ActorHandle() {}
    ActorHandle(const ActorHandle& other) : bits(other.bits) {}
};

extern ActorHandle BSUntypedPointerHandle_21_5_hNull;

struct PackageData;

void TESCustomPackageData_BuildWaitForDialogueProcedureTree(PackageData* data);
void TESCustomPackageData_InitWaitForDialoguePackageData(PackageData* data);

class TESPackage {
public:
    PackageData* GetData() { return GetCustomPackageData(this); }
    static PackageData* GetCustomPackageData(TESPackage* package);

    void* vtable;
    uint8_t unk08[0x18];
    uint32_t packFlags;
    uint8_t unk24[0x9c];
    uint32_t procedureType;
};

TESPackage* TESPackage_CreatePackage(int procedureType);

struct DefaultObjects {
    TESForm* FormAtF8() const { return *reinterpret_cast<TESForm* const*>(reinterpret_cast<const uint8_t*>(this) + 0xf8); }
};

DefaultObjects* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();

class AIProcess {
public:
    bool IsRunningRunOnce();
    ActorHandle GetTarget();
    void ComputeLastTimeProcessed();
    void SetTarget(Actor* actor, ActorHandle target);

    uint8_t GetProcessLevel() const { return *(reinterpret_cast<const uint8_t*>(this) + 0xdf); }
};

bool Actor_IsFleeing(Actor* actor);

class Actor {
public:
    virtual ~Actor();
    virtual void Unk001(); virtual void Unk002(); virtual void Unk003(); virtual void Unk004();
    virtual void Unk005(); virtual void Unk006(); virtual void Unk007(); virtual void Unk008();
    virtual void Unk009(); virtual void Unk00A(); virtual void Unk00B(); virtual void Unk00C();
    virtual void Unk00D(); virtual void Unk00E(); virtual void Unk00F(); virtual void Unk010();
    virtual void Unk011(); virtual void Unk012(); virtual void Unk013(); virtual void Unk014();
    virtual void Unk015(); virtual void Unk016(); virtual void Unk017(); virtual void Unk018();
    virtual void Unk019(); virtual void Unk01A(); virtual void Unk01B(); virtual void Unk01C();
    virtual void Unk01D(); virtual void Unk01E(); virtual void Unk01F(); virtual void Unk020();
    virtual void Unk021(); virtual void Unk022(); virtual void Unk023(); virtual void Unk024();
    virtual void Unk025(); virtual void Unk026(); virtual void Unk027(); virtual void Unk028();
    virtual void Unk029(); virtual void Unk02A(); virtual void Unk02B(); virtual void Unk02C();
    virtual void Unk02D(); virtual void Unk02E(); virtual void Unk02F(); virtual void Unk030();
    virtual void Unk031(); virtual void Unk032(); virtual void Unk033(); virtual void Unk034();
    virtual void Unk035(); virtual void Unk036(); virtual void Unk037(); virtual void Unk038();
    virtual void Unk039(); virtual void Unk03A(); virtual void Unk03B(); virtual void Unk03C();
    virtual void Unk03D(); virtual void Unk03E(); virtual void Unk03F(); virtual void Unk040();
    virtual void Unk041(); virtual void Unk042(); virtual void Unk043(); virtual void Unk044();
    virtual void Unk045(); virtual void Unk046(); virtual void Unk047(); virtual void Unk048();
    virtual void Unk049(); virtual void Unk04A(); virtual void Unk04B(); virtual void Unk04C();
    virtual void Unk04D(); virtual void Unk04E(); virtual void Unk04F(); virtual void Unk050();
    virtual void Unk051(); virtual void Unk052(); virtual void Unk053(); virtual void Unk054();
    virtual void Unk055(); virtual void Unk056(); virtual void Unk057(); virtual void Unk058();
    virtual void Unk059(); virtual void Unk05A(); virtual void Unk05B(); virtual void Unk05C();
    virtual void Unk05D(); virtual void Unk05E(); virtual void Unk05F(); virtual void Unk060();
    virtual void Unk061(); virtual void Unk062(); virtual void Unk063(); virtual void Unk064();
    virtual void Unk065(); virtual void Unk066(); virtual void Unk067(); virtual void Unk068();
    virtual void Unk069(); virtual void Unk06A(); virtual void Unk06B(); virtual void Unk06C();
    virtual void Unk06D(); virtual void Unk06E(); virtual void Unk06F(); virtual void Unk070();
    virtual void Unk071(); virtual void Unk072(); virtual void Unk073(); virtual void Unk074();
    virtual void Unk075(); virtual void Unk076(); virtual void Unk077(); virtual void Unk078();
    virtual void Unk079(); virtual void Unk07A(); virtual void Unk07B(); virtual void Unk07C();
    virtual void Unk07D(); virtual void Unk07E(); virtual void Unk07F(); virtual void Unk080();
    virtual void Unk081(); virtual void Unk082(); virtual void Unk083(); virtual void Unk084();
    virtual void Unk085(); virtual void Unk086(); virtual void Unk087(); virtual void Unk088();
    virtual void Unk089(); virtual void Unk08A(); virtual void Unk08B(); virtual void Unk08C();
    virtual void Unk08D(); virtual void Unk08E(); virtual void Unk08F(); virtual void Unk090();
    virtual void Unk091(); virtual void Unk092(); virtual void Unk093(); virtual void Unk094();
    virtual void Unk095(); virtual void Unk096(); virtual void Unk097(); virtual void Unk098();
    virtual void Unk099(); virtual void Unk09A(); virtual void Unk09B(); virtual void Unk09C();
    virtual void Unk09D(); virtual void Unk09E(); virtual void Unk09F(); virtual void Unk0A0();
    virtual void Unk0A1(); virtual void Unk0A2(); virtual void Unk0A3(); virtual void Unk0A4();
    virtual void Unk0A5(); virtual void Unk0A6(); virtual void Unk0A7(); virtual void Unk0A8();
    virtual void Unk0A9(); virtual void Unk0AA(); virtual void Unk0AB(); virtual void Unk0AC();
    virtual void Unk0AD(); virtual void Unk0AE(); virtual void Unk0AF(); virtual void Unk0B0();
    virtual void Unk0B1(); virtual void Unk0B2(); virtual void Unk0B3(); virtual void Unk0B4();
    virtual void Unk0B5(); virtual void Unk0B6(); virtual void Unk0B7(); virtual void Unk0B8();
    virtual void Unk0B9(); virtual void Unk0BA(); virtual void Unk0BB(); virtual void Unk0BC();
    virtual void Unk0BD(); virtual void Unk0BE(); virtual void Unk0BF(); virtual void Unk0C0();
    virtual void Unk0C1(); virtual void Unk0C2(); virtual void Unk0C3(); virtual void Unk0C4();
    virtual void Unk0C5(); virtual void Unk0C6(); virtual void Unk0C7(); virtual void Unk0C8();
    virtual void Unk0C9(); virtual void Unk0CA(); virtual void Unk0CB(); virtual void Unk0CC();
    virtual void Unk0CD(); virtual void Unk0CE(); virtual void Unk0CF(); virtual void Unk0D0();
    virtual void Unk0D1(); virtual void Unk0D2(); virtual void Unk0D3(); virtual void Unk0D4();
    virtual void Unk0D5(); virtual void Unk0D6(); virtual void Unk0D7(); virtual void Unk0D8();
    virtual void Unk0D9(); virtual void Unk0DA(); virtual void Unk0DB(); virtual void Unk0DC();
    virtual void Unk0DD(); virtual void Unk0DE(); virtual void Unk0DF(); virtual void Unk0E0();
    virtual void Unk0E1(); virtual void Unk0E2(); virtual void Unk0E3(); virtual void Unk0E4();
    virtual void Unk0E5(); virtual void Unk0E6(); virtual void Unk0E7(); virtual void Unk0E8();
    virtual void Unk0E9(); virtual void Unk0EA(); virtual void Unk0EB(); virtual void Unk0EC();
    virtual void Unk0ED(); virtual void Unk0EE(); virtual void Unk0EF(); virtual void Unk0F0();
    virtual void Unk0F1(); virtual void Unk0F2(); virtual void Unk0F3(); virtual void Unk0F4();
    virtual void Unk0F5(); virtual void Unk0F6(); virtual void Unk0F7(); virtual void Unk0F8();
    virtual void Unk0F9();
    virtual void PutCreatedPackage(TESPackage* package, bool tempPackage, bool createdPackage, bool allowFromFurniture);
    virtual void Unk0FB(); virtual void Unk0FC(); virtual void Unk0FD();
    virtual bool IsInCombat();

    AIProcess* GetProcess() const { return *reinterpret_cast<AIProcess* const*>(reinterpret_cast<const uint8_t*>(this) + 0x300); }
    const ActorHandle& GetCombatTarget() const { return *reinterpret_cast<const ActorHandle*>(reinterpret_cast<const uint8_t*>(this) + 0x380); }

    ActorHandle GetPackageTarget()
    {
        if (GetProcess()) {
            if (IsInCombat() && (!GetProcess()->IsRunningRunOnce() || Actor_IsFleeing(this)))
                return GetCombatTarget();
            return GetProcess()->GetTarget();
        }
        return BSUntypedPointerHandle_21_5_hNull;
    }
};

// Gives a high-process actor a freshly created procedure-type 18 package aimed at its current target.
void Actor_InitiateWaitForDialoguePackage(Actor* actor)
{
    SavedContext saved = { etMemContextS_2 };
    etMemContextS_2 = 0x6d;
    AIProcess* process = actor->GetProcess();
    if (process && process->GetProcessLevel() <= 1) {
    TESForm* form = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->FormAtF8();
    TESPackage* package = TESPackage_CreatePackage(0x12);
    ActorHandle target = actor->GetPackageTarget();
    if (form && package) {
        TESCustomPackageData_BuildWaitForDialogueProcedureTree(package->GetData());
        TESCustomPackageData_InitWaitForDialoguePackageData(package->GetData());
        (&package->packFlags)[0]= (package->packFlags & ~2u) | 0x24;;
        package->procedureType = 0x21;
        process->ComputeLastTimeProcessed();
        actor->PutCreatedPackage(package, true, true, false);
        process->SetTarget(actor, target);
    }
    }
    etMemContextS_2 = saved.value;
}
}   // namespace ns_Actor_InitiateWaitForDialoguePackage

// @f4 0x140d82860
namespace ns_Actor_IsinSpectator {
struct Object;
struct Result0;

struct Object
{
	char pad00[0x300];
	unsigned __int64 u300;
};

struct Result0
{
	char pad00[0x24];
	unsigned char u24;
};

Result0* AIProcess_GetPackageThatIsRunning_AIProcess_2(unsigned __int64);

unsigned char Actor_IsinSpectator(Object* apThis)
{
	unsigned __int64 v0 = apThis->u300;
	if (v0)
	{
	Result0* r0 = AIProcess_GetPackageThatIsRunning_AIProcess_2(v0);
	Result0* v1 = r0;
	if (v1)
	{
	if (v1->u24 == 0x18)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace ns_Actor_IsinSpectator

// @f4 0x140d828a0
namespace ns_Actor_IsAlarmed {
struct InnerStruct
{
    uint8_t unk00[0x20];
    InnerStruct* next;
};

struct TargetStruct
{
    uint8_t unk00[0x24];
    uint8_t unk24;
};

struct OuterStruct
{
    uint8_t unk00[0x300];
    InnerStruct* inner;
};

extern "C" bool Actor_IsAlarmed(OuterStruct* self)
{
    InnerStruct* inner = self->inner;
    if (inner != nullptr)
    {
        TargetStruct* target = (TargetStruct*)inner->next;
        if (target != nullptr)
        {
            if (target->unk24 == 0x15)
            {
                return true;
            }
        }
    }

    return false;
}
}   // namespace ns_Actor_IsAlarmed

// @f4 0x140d828d0
namespace ns_Actor_ClearProcessAcquireList {
struct Part;

// An object holding an optional part at +0x300.  src: reasoned name
struct Owner {
    char unknown000[0x300];
    Part* part;
};

void AIProcess_ClearAcquireList(Part* part);

// Passes the part on when there is one.
void Actor_ClearProcessAcquireList(Owner* owner)
{
    if (owner->part)
        AIProcess_ClearAcquireList(owner->part);
}
}   // namespace ns_Actor_ClearProcessAcquireList

// @f4 0x140d84fe0
namespace ns_Actor_IsPlayerResistingArrest {
void* Actor_GetCrimeTrackingFaction(void);
void TESFaction_IsPlayerResistingArrest(void*);

void Actor_IsPlayerResistingArrest(void)
{
    void* result = Actor_GetCrimeTrackingFaction();
    if (result != 0)
    {
        TESFaction_IsPlayerResistingArrest(result);
    }
}
}   // namespace ns_Actor_IsPlayerResistingArrest

// @f4 0x140d85010
namespace ns_Actor_SetPlayerResistingArrest {
struct Object;
struct Actor;

struct Object
{
    uint8_t unknown000[0x300];
    void* unknown300;
};

struct Actor
{
    void SetPlayerResistingArrest(bool, void*);

};

extern Object* pPlayer_2;
void TESFaction_SetPCAnEnemy(void*, bool, bool);  // TESFaction::SetPCAnEnemy (src: PDB 1.10.155)
void TESFaction_SetUpResistArrestTimeStamp(void*);  // TESFaction::SetUpResistArrestTimeStamp (src: PDB 1.10.155)
void TESFaction_RemoveResistArrestTimeStamp(void*);  // TESFaction::RemoveResistArrestTimeStamp (src: PDB 1.10.155)
void AIProcess_SetEndAlarm(void*, bool);  // AIProcess::SetEndAlarm (src: PDB 1.10.155)
void AIProcess_SetArrested(void*, bool);  // AIProcess::SetArrested (src: PDB 1.10.155)

// src: PDB 1.10.155 (function name, parameter names, class names)
void Actor::SetPlayerResistingArrest(bool chase, void* faction)
{
    if (faction != NULL)
    {
        if (chase)
        {
            TESFaction_SetPCAnEnemy(faction, true, true);
            AIProcess_SetEndAlarm(pPlayer_2->unknown300, false);
            AIProcess_SetArrested(pPlayer_2->unknown300, false);
            TESFaction_SetUpResistArrestTimeStamp(faction);
            return;
        }
        TESFaction_RemoveResistArrestTimeStamp(faction);
    }
}
}   // namespace ns_Actor_SetPlayerResistingArrest

// @f4 0x140d85160
namespace ns_Actor_WarpActorAndFollowers_Actor {
void Actor_WarpTo(void* self, void* a, float f2, float f3, void* p4, void* p5, bool b6, bool b7, bool b8) throw();
void Actor_WarpFollowers(void* self, void* a, float f2, float f3, void* p4, void* p5, bool b6, bool b7) throw();

struct Obj
{
    void Actor_WarpActorAndFollowers_Actor(void* a, float f2, float f3, void* p4, void* p5, bool b6, bool b7, bool b8);
};

void Obj::Actor_WarpActorAndFollowers_Actor(void* a, float f2, float f3, void* p4, void* p5, bool b6, bool b7, bool b8)
{
    if (p4 || p5)
    {
        Actor_WarpTo(this, a, f2, f3, p4, p5, b8, false, false);
        Actor_WarpFollowers(this, a, f2, f3, p4, p5, b6, b7);
    }
}
}   // namespace ns_Actor_WarpActorAndFollowers_Actor

// @f4 0x140d85230
namespace ns_Actor_WarpActorAndFollowers_TESObjectREFR_bool_bool_bool {
struct Arg1;

struct Memberd0_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0xb8];
	unsigned __int64 ub8;
	char padc0[0x8];
	float fc8;
	char padcc[0x4];
	Memberd0_Arg1 kd0;
};

unsigned __int64 TESObjectREFR_GetWorldSpace(Arg1*);
void Actor_WarpActorAndFollowers_Actor(unsigned __int64, void*, float, float, unsigned __int64, unsigned __int64, unsigned char, unsigned char, unsigned char);

void Actor_WarpActorAndFollowers_TESObjectREFR_bool_bool_bool(unsigned __int64 auiArg0, Arg1* apArg1, unsigned char auiArg2, unsigned char auiArg3, unsigned char auiArg4)
{
	unsigned __int64 v0 = apArg1->ub8;
	unsigned __int64 r0 = TESObjectREFR_GetWorldSpace(apArg1);
	unsigned __int64 v1 = r0;
	Actor_WarpActorAndFollowers_Actor(auiArg0, &apArg1->kd0, apArg1->fc8, 0.0f, v0, v1, (unsigned char)((unsigned char)auiArg2), (unsigned char)((unsigned char)auiArg3), (unsigned char)((unsigned char)auiArg4));
}
}   // namespace ns_Actor_WarpActorAndFollowers_TESObjectREFR_bool_bool_bool

// @f4 0x140d85d90
namespace ns_Actor_ComputeOffsetForFollowers_void {
// addr: 0x140d85d90
// src: reasoned from PC_PDB_2019 0x140d85d90

class BSScrapArrayAllocator;

extern float fFollowerTeleportOffsetFudgeSC_uValue_str;

void BSTArrayBase_ctor(void* array);
void BSTArrayBase_InitialReserve(void* array, void* functor, uint32_t capacity, uint32_t itemSize);
void BSTArrayBase_dtor(void* array);
void BSScrapArrayAllocator_Deallocate(void* allocator);
bool Actor_CollectFollowers(void* actor, void* followers);
float Actor_ComputeOffsetForFollowers_BSScrapArray_Actor_float(void* actor, void* followers, float spacing);

struct ScrapArray {
    void* heap;
    void* data;
    uint32_t capacity;
    uint32_t pad14;
    BSTArrayBase base;
};

float Actor_ComputeOffsetForFollowers_void(void* actor)
{
    float result = 0.0f;
    ScrapArray followers;
    followers.heap = 0;
    followers.data = 0;
    followers.capacity = 0;
    BSTArrayBase_ctor(&followers.base);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(reinterpret_cast<BSScrapArrayAllocator*>(&followers));
    BSTArrayBase_InitialReserve(&followers.base, &functor, 0x20, 8);
    if (Actor_CollectFollowers(actor, &followers))
        result = Actor_ComputeOffsetForFollowers_BSScrapArray_Actor_float(actor, &followers, fFollowerTeleportOffsetFudgeSC_uValue_str);
    if (followers.data) {
        BSScrapArrayAllocator_Deallocate(&followers);
        followers.base.size = 0;
    }
    BSTArrayBase_dtor(&followers.base);
    return result;
}
}   // namespace ns_Actor_ComputeOffsetForFollowers_void

// @f4 0x140d85e50
namespace ns_Actor_ComputeOffsetForFollowers_BSScrapArray_Actor_float {
class ScrapHeap;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    unsigned int GetSize() const { return this->size; }
    T GetAt(unsigned int index) const { return static_cast<const T*>(this->data)[index]; }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

class ActorMover
{
public:
    bool DidPathingFail() const;
};

class ActorState
{
public:
    float GetMovementRadius() const { return vtable->doGetMovementRadius(this); }

private:
    struct VTable
    {
        void* precedingMethods[0x58 / sizeof(void*)];
        float (*doGetMovementRadius)(const ActorState*);
    };

    const VTable* vtable;
};

class Actor
{
public:
    ActorMover* GetCurrentActorMover() const;
    float ComputeOffsetForFollowers(const BSScrapArray<Actor*>& followers, float spacing);

private:
    char precedingActorState[0x128];
    ActorState actorState;
};

// src: PC_PDB_2019 0x140d85e50
float Actor::ComputeOffsetForFollowers(const BSScrapArray<Actor*>& followers, float spacing)
{
    float offset = 0.0f;
    if (followers.GetSize()) {
        for (unsigned int index = 0; index < followers.GetSize(); ++index) {
            if (!followers.GetAt(index)->GetCurrentActorMover()->DidPathingFail())
                offset += followers.GetAt(index)->actorState.GetMovementRadius() * 2.0f + spacing;
        }
        offset -= followers.GetAt(0)->actorState.GetMovementRadius();
        offset += actorState.GetMovementRadius();
    }
    return offset;
}
}   // namespace ns_Actor_ComputeOffsetForFollowers_BSScrapArray_Actor_float

// @f4 0x140d864d0
namespace ns_Actor_GetRadius {
struct CachedValues {
    enum { kRadiusCached = 1 };

    float radius;
    char unknown04[0x28];
    unsigned int flags;
};

class AIProcess {
public:
    CachedValues* CachedState() const {
        return *reinterpret_cast<CachedValues* const*>(reinterpret_cast<const char*>(this) + 0x58);
    }
};

class Actor {
public:
    float GetRadius() const;
    float CalculateCachedRadius() const;

private:
    const AIProcess* CurrentProcess() const {
        return *reinterpret_cast<AIProcess* const*>(reinterpret_cast<const char*>(this) + 0x300);
    }
};

// src: PC_PDB_2019 0x140d864d0
float Actor::GetRadius() const {
    const AIProcess* process = CurrentProcess();
    const CachedValues* values = process ? process->CachedState() : nullptr;
    if (values && (static_cast<unsigned char>(~values->flags) & CachedValues::kRadiusCached) == 0) {
        return values->radius;
    }
    return CalculateCachedRadius();
}
}   // namespace ns_Actor_GetRadius

// @f4 0x140d86500
namespace ns_Actor_GetPathingRadius {
struct CachedValues {
    float radius;
    float width;
    char unknown08[0x24];
    enum { kWidthCachedBit = 1 };
    unsigned int flags;
};

class AIProcess {
public:
    const CachedValues* CachedState() const {
        return *reinterpret_cast<CachedValues* const*>(reinterpret_cast<const char*>(this) + 0x58);
    }
};

class Actor {
public:
    float GetPathingRadius() const;
    float CalculateCachedWidth() const;

private:
    const AIProcess* CurrentProcess() const {
        return *reinterpret_cast<AIProcess* const*>(reinterpret_cast<const char*>(this) + 0x300);
    }
};

// src: PC_PDB_2019 0x140d86500
float Actor::GetPathingRadius() const
{
    const AIProcess* process = CurrentProcess();
    const CachedValues* values = process ? process->CachedState() : nullptr;
    const bool widthCached = values && (static_cast<unsigned char>(~(values->flags >> CachedValues::kWidthCachedBit)) & 1) == 0;
    const float width = widthCached ? values->width : CalculateCachedWidth();
    return width * 0.5f + 5.0f;
}
}   // namespace ns_Actor_GetPathingRadius

// @f4 0x140d86550
namespace ns_Actor_GetFlightRadius {
extern "C" float TESObjectREFR_GetScale(void* self);

struct Actor_GetFlightRadius_Struct {
    uint8_t unk00[0x418];
    void* unk418;
};

extern "C" float Actor_GetFlightRadius(Actor_GetFlightRadius_Struct* self)
{
    void* p = self->unk418;
    if (p != nullptr) {
        float scale = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(p) + 0x1CC);
        return TESObjectREFR_GetScale(self) * scale;
    }
    return 0.0f;
}
}   // namespace ns_Actor_GetFlightRadius

// @f4 0x140d86590
namespace ns_Actor_GetWidth {
// src: PC_PDB_2019 0x140d86590 (declaration types; members are read and written at byte offsets)

float Actor_CalculateCachedWidth(uint8_t*);

struct Acc58_uint64_t {
    uint8_t pad[0x58];
    uint64_t f;
    uint64_t Get() const { return f; }
};

float Actor_GetWidth(uint8_t* a0)
{
    uint64_t v0;
        v0 = (*(uint64_t*)(a0 + 0x300) != (uint64_t)0) ? ((const Acc58_uint64_t*)(*(uint64_t*)(a0 + 0x300)))->Get() : (uint64_t)0;
    if ((v0 != (uint64_t)0)) {
        if (((uint8_t)((uint8_t)(~(uint8_t)(*(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0x2c) >> (uint8_t)0x1)) & (uint8_t)0x1) == (uint8_t)0x0)) {
            return *(float*)((uint8_t*)(uint8_t*)v0 + 0x4);
        } else {
            return Actor_CalculateCachedWidth(a0);
        }
    } else {
        return Actor_CalculateCachedWidth(a0);
    }
}
}   // namespace ns_Actor_GetWidth

// @f4 0x140d865d0
namespace ns_Actor_GetActorWidthOrRefDiameter {
// src: PC_PDB_2019 0x140d865d0 (declaration types; members are read and written at byte offsets)

float Actor_CalculateCachedWidth(uint8_t*);

struct Acc58_uint64_t {
    uint8_t pad[0x58];
    uint64_t f;
    uint64_t Get() const { return f; }
};

float Actor_GetActorWidthOrRefDiameter(uint8_t* a0)
{
    uint64_t v0;
        v0 = (*(uint64_t*)(a0 + 0x300) != (uint64_t)0) ? ((const Acc58_uint64_t*)(*(uint64_t*)(a0 + 0x300)))->Get() : (uint64_t)0;
    if ((v0 != (uint64_t)0)) {
        if (((uint8_t)((uint8_t)(~(uint8_t)(*(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0x2c) >> (uint8_t)0x1)) & (uint8_t)0x1) == (uint8_t)0x0)) {
            return *(float*)((uint8_t*)(uint8_t*)v0 + 0x4);
        } else {
            return Actor_CalculateCachedWidth(a0);
        }
    } else {
        return Actor_CalculateCachedWidth(a0);
    }
}
}   // namespace ns_Actor_GetActorWidthOrRefDiameter

// @f4 0x140d86610
namespace ns_Actor_GetActorHeightOrRefBound {
void Actor_GetHeight();

void Actor_GetActorHeightOrRefBound(void)
{
    Actor_GetHeight();
    return;
}
}   // namespace ns_Actor_GetActorHeightOrRefBound

// @f4 0x140d86620
namespace ns_Actor_GetLength {
// src: PC_PDB_2019 0x140d86620 0x140def560 0x140debe00
class CachedValues {
public:
    enum Flags { CVF_LENGTH = 4 };

    float fCachedRadius;
    float fCachedWidth;
    float fCachedLength;
    char pad[0x20];
    unsigned int iFlags;

    bool IsDirty(Flags which) const { return (iFlags & which) == 0; }
};

class AIProcess {
    char pad[0x58];
    CachedValues* pCachedValues;

public:
    CachedValues* QCachedValues() const { return pCachedValues; }
};

class Actor {
    char pad[0x300];
    AIProcess* pCurrentProcess;

public:
    float CalculateCachedLength() const;
    float GetLength() const;
};

float Actor::GetLength() const {
    const CachedValues* values = pCurrentProcess ? pCurrentProcess->QCachedValues() : 0;
    return values && !values->IsDirty(CachedValues::CVF_LENGTH)
        ? values->fCachedLength
        : CalculateCachedLength();
}
}   // namespace ns_Actor_GetLength

// @f4 0x140d86660
namespace ns_Actor_GetForwardLength {
struct CachedValues
{
    uint8_t pad0[0xc];
    float m0c; // +0xc
    uint8_t pad1[0x1c];
    uint32_t m2c; // +0x2c
};

struct AIProcess
{
    uint8_t pad0[0x58];
    CachedValues* pCachedValues; // +0x58

    CachedValues* QCachedValues() const; // src: PDB 1.10.155
};

inline CachedValues* AIProcess::QCachedValues() const
{
    return pCachedValues;
}

struct Actor
{
    uint8_t pad0[0x300];
    AIProcess* pCurrentProcess; // +0x300
};

float Actor_CalculateCachedForwardLength(const Actor* apThis);

float Actor_GetForwardLength(const Actor* apThis)
{
    CachedValues* values = apThis->pCurrentProcess ? apThis->pCurrentProcess->QCachedValues() : NULL;
    if (values != 0)
    {
        uint8_t flag = (uint8_t)(values->m2c >> 0xf);
        flag = ~flag;
        if ((flag & 1) == 0)
            return values->m0c;
    }
    return Actor_CalculateCachedForwardLength(apThis);
}
}   // namespace ns_Actor_GetForwardLength

// @f4 0x140d86820
namespace ns_Actor_GetFloatHeight {
// addr: 0x140d86820
// src: public symbol name, PC_PDB_2019 0x140d86820

extern "C" {
extern const float real_42c00000;
extern const float real_3dcccccd;
}

struct BSFixedString { void* pData; };

struct MovementTypeData
{
	BSFixedString TypeName;
	float Speeds[7][4];
	float fFloatHeight;
	float fFlightAngleGain;
};


struct AIProcess
{
	char pad0[0xdf];
	unsigned char ucProcessLevel;
};

struct Actor;

struct ActorVTable
{
	char pad0[0x2d0];
	bool (*DoesFloat)(const Actor* pActor);
};

struct Actor
{
	ActorVTable* vtbl;
	char pad1[0x300 - sizeof(void*)];
	AIProcess* pCurrentProcess;
	char pad2[0x418 - 0x308];
	void* pRace;

	float GetFloatHeight() const;
};

extern "C" {
void BSFixedString_ctor_void(void* pString);
void BSFixedString_dtor(void* pString);
bool AIProcess_GetCachedMovementType(AIProcess* pProcess, MovementTypeData* pData);
void* Actor_GetMovementType(const Actor* pActor);
bool TESRace_GetMovementTypeDataForMovementType(void* pRace, const void* pMovement, MovementTypeData* pData);
void Actor_ModifyMovementTypeBasedOnCurrentState(const Actor* pActor, MovementTypeData* pData);
}

float Actor_GetFloatHeight(const Actor* self)
{
	float height = 0.0f;
	if (self->vtbl->DoesFloat(self))
	{
		MovementTypeData movementType;
		BSFixedString_ctor_void(&movementType.TypeName);
		for (int i = 0; i < 7; ++i)
			for (int j = 0; j < 4; ++j)
				movementType.Speeds[i][j] = 0.0f;
		movementType.fFlightAngleGain = real_3dcccccd;
		movementType.fFloatHeight = 0.0f;

		AIProcess* process = self->pCurrentProcess;
		if (process && AIProcess_GetCachedMovementType(process, &movementType))
		{
			height = movementType.fFloatHeight;
		}
		else
		{
			process = self->pCurrentProcess;
			unsigned int level = 1;
			if (process)
				level = process->ucProcessLevel;
			if (process && level == 0)
			{
				const void* movement = Actor_GetMovementType(self);
				if (movement && self->pRace && TESRace_GetMovementTypeDataForMovementType(self->pRace, movement, &movementType))
					Actor_ModifyMovementTypeBasedOnCurrentState(self, &movementType);
				height = movementType.fFloatHeight;
			}
			else
				height = real_42c00000;
		}
		BSFixedString_dtor(&movementType.TypeName);
	}
	return height;
}
}   // namespace ns_Actor_GetFloatHeight

// @f4 0x140d86eb0
namespace ns_Actor_CanSneak {
struct Object;

struct Object
{
    uint8_t pad0[0x300];
    void* m300; // +0x300
};

struct StackObj30
{
    uint8_t m0;
    uint8_t m0_hi; // +0x0
    unsigned char m2; // +0x2
};

float AIProcess_GetStanceHeight(void*, void*);

bool Actor_CanSneak(Object* apArg1)
{
    StackObj30 tmp;
    if (apArg1->m300 != 0)
    {
        void* value = apArg1->m300;
        tmp.m0 = 0x1; tmp.m0_hi = 0x0;
        tmp.m2 = 0;
        if (AIProcess_GetStanceHeight(value, &tmp) > 0.0f)
        {
            return true;
        }
    }
    return false;
}
}   // namespace ns_Actor_CanSneak

// @f4 0x140d86f00
namespace ns_Actor_IsPointSubmergedMoreThan {
float Actor_IsPointDeepUnderWater(uint64_t, uint64_t, uint64_t, uint32_t);

bool Actor_IsPointSubmergedMoreThan(uint64_t arg1, uint64_t arg2, uint64_t arg3, float arg4)
{
    const float callResult151 = Actor_IsPointDeepUnderWater(arg1, arg2, arg3, 0);
    return callResult151 >= arg4;
}
}   // namespace ns_Actor_IsPointSubmergedMoreThan

// @f4 0x140d86fd0
namespace ns_Actor_GetTurningSpeed {
// addr: 0x140d86fd0

extern SettingT<GameSettingCollection> fActorDefaultTurningSpeed;
extern SettingT<GameSettingCollection> fFlyingActorDefaultTurningSpeed;

struct MaxSpeeds {
    float afSpeeds[7][4];
};

class ActorState {
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual bool DoGetCurrentMaxSpeeds(MaxSpeeds& arSpeeds) const;

    unsigned int uiFlags1;
};

class Actor_140d86fd0 {
public:
    char pad000[0x128];
    ActorState kState;
};

// src: public symbol name, PC_PDB_2019 0x140d86fd0
// Actor::GetTurningSpeed
float Actor_GetTurningSpeed(const Actor_140d86fd0& arActor) {
    MaxSpeeds maxSpeeds;
    for (int i = 0; i < 7; ++i) {
        for (int j = 0; j < 4; ++j) {
            maxSpeeds.afSpeeds[i][j] = 0.0f;
        }
    }
    const ActorState& rState = arActor.kState;
    if (rState.DoGetCurrentMaxSpeeds(maxSpeeds)) {
        return maxSpeeds.afSpeeds[6][1] > maxSpeeds.afSpeeds[6][2] ? maxSpeeds.afSpeeds[6][1] : maxSpeeds.afSpeeds[6][2];
    }
    unsigned int uiFlyState = (rState.uiFlags1 >> 14) & 7;
    if (uiFlyState == 0 || uiFlyState == 5) {
        return fActorDefaultTurningSpeed.uValue.f;
    }
    return fFlyingActorDefaultTurningSpeed.uValue.f;
}
}   // namespace ns_Actor_GetTurningSpeed

// @f4 0x140d87060
namespace ns_Actor_GetMoveModeSpeed {
// Actor::GetMoveModeSpeed (0x140d87060): the speed of the actor's current move mode (run or walk, sneaking or not),
// denormalised against the race's (or else the movement state's) maximum speeds.

namespace Movement
{
    struct MaxSpeeds
    {
        MaxSpeeds()
        {
            for (int i = 0; i < 7; ++i)
                for (int j = 0; j < 4; ++j)
                    fSpeeds[i][j] = 0.0f;
        }
        float fSpeeds[7][4];
    };
}

class BGSMovementType
{
public:
    enum BaseMoveType
    {
        BASE_MOVE_TYPE_WALK = 0
    };
};

namespace MovementUtils
{
    float DenormalizeSpeed(float afNormalizedSpeed, const Movement::MaxSpeeds& arMaxSpeeds, bool abUseRotation);
}

class TESRace
{
public:
    BGSMovementType* GetBaseMovementType(BGSMovementType::BaseMoveType aeType) const;
    bool GetMaxSpeedsForMovementType(const BGSMovementType* apType, Movement::MaxSpeeds& arSpeeds) const;
};

class AIProcess
{
public:
    char cPad00[0xdf];
    unsigned char cProcessLevel;    // df
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual void G001();
    virtual void G002();
    virtual void G003();
    virtual void G004();
    virtual void G005();
    virtual void G006();
    virtual void G007();
    virtual void G008();
    virtual void G009();
    virtual void G010();
    virtual void G011();
    virtual void G012();
    virtual void G013();
    virtual void G014();
    virtual void G015();
    virtual void G016();
    virtual bool GetGraphVariableImplBool(unsigned int auiVariable, bool& arbValue) const;   // 88

    bool GetGraphVariableBool(unsigned int auiVariable) const
    {
        bool bValue = false;
        GetGraphVariableImplBool(auiVariable, bValue);
        return bValue;
    }
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void A001();
    virtual void A002();
    virtual void A003();
    virtual void A004();
    virtual void A005();
    virtual void A006();
    virtual void A007();
    virtual void A008();
    virtual void A009();
    virtual void A010();
    virtual void A011();
    virtual void A012();
    virtual void A013();
    virtual void A014();
    virtual void A015();
    virtual void A016();
    virtual void A017();
    virtual void A018();
    virtual void A019();
    virtual void A020();
    virtual void A021();
    virtual void A022();
    virtual void A023();
    virtual void A024();
    virtual void A025();
    virtual void A026();
    virtual void A027();
    virtual void A028();
    virtual void A029();
    virtual void A030();
    virtual void A031();
    virtual void A032();
    virtual void A033();
    virtual void A034();
    virtual void A035();
    virtual void A036();
    virtual void A037();
    virtual void A038();
    virtual void A039();
    virtual void A040();
    virtual void A041();
    virtual void A042();
    virtual void A043();
    virtual void A044();
    virtual void A045();
    virtual void A046();
    virtual void A047();
    virtual void A048();
    virtual void A049();
    virtual void A050();
    virtual void A051();
    virtual void A052();
    virtual void A053();
    virtual void A054();
    virtual void A055();
    virtual void A056();
    virtual void A057();
    virtual void A058();
    virtual void A059();
    virtual void A060();
    virtual void A061();
    virtual void A062();
    virtual void A063();
    virtual void A064();
    virtual void A065();
    virtual void A066();
    virtual void A067();
    virtual void A068();
    virtual void A069();
    virtual void A070();
    virtual void A071();
    virtual void A072();
    virtual void A073();
    virtual void A074();
    virtual void A075();
    virtual void A076();
    virtual void A077();
    virtual void A078();
    virtual void A079();
    virtual void A080();
    virtual void A081();
    virtual void A082();
    virtual void A083();
    virtual void A084();
    virtual void A085();
    virtual void A086();
    virtual void A087();
    virtual void A088();
    virtual void A089();
    virtual void A090();
    virtual void A091();
    virtual void A092();
    virtual void A093();
    virtual void A094();
    virtual void A095();
    virtual void A096();
    virtual void A097();
    virtual void A098();
    virtual void A099();
    virtual void A100();
    virtual void A101();
    virtual void A102();
    virtual void A103();
    virtual void A104();
    virtual void A105();
    virtual void A106();
    virtual void A107();
    virtual void A108();
    virtual void A109();
    virtual void A110();
    virtual void A111();
    virtual void A112();
    virtual void A113();
    virtual void A114();
    virtual void A115();
    virtual void A116();
    virtual void A117();
    virtual void A118();
    virtual void A119();
    virtual void A120();
    virtual void A121();
    virtual void A122();
    virtual void A123();
    virtual void A124();
    virtual void A125();
    virtual void A126();
    virtual void A127();
    virtual void A128();
    virtual void A129();
    virtual void A130();
    virtual void A131();
    virtual void A132();
    virtual void A133();
    virtual void A134();
    virtual void A135();
    virtual void A136();
    virtual void A137();
    virtual void A138();
    virtual void A139();
    virtual void A140();
    virtual void A141();
    virtual void A142();
    virtual void A143();
    virtual void A144();
    virtual void A145();
    virtual void A146();
    virtual void A147();
    virtual void A148();
    virtual void A149();
    virtual void A150();
    virtual void A151();
    virtual void A152();
    virtual void A153();
    virtual void A154();
    virtual void A155();
    virtual void A156();
    virtual void A157();
    virtual void A158();
    virtual void A159();
    virtual void A160();
    virtual void A161();
    virtual void A162();
    virtual void A163();
    virtual void A164();
    virtual void A165();
    virtual void A166();
    virtual void A167();
    virtual void A168();
    virtual void A169();
    virtual void A170();
    virtual void A171();
    virtual void A172();
    virtual void A173();
    virtual void A174();
    virtual void A175();
    virtual void A176();
    virtual void A177();
    virtual void A178();
    virtual void A179();
    virtual void A180();
    virtual void A181();
    virtual void A182();
    virtual void A183();
    virtual void A184();
    virtual void A185();
    virtual void A186();
    virtual void A187();
    virtual void A188();
    virtual void A189();
    virtual void A190();
    virtual void A191();
    virtual void A192();
    virtual void A193();
    virtual void A194();
    virtual void A195();
    virtual void A196();
    virtual void A197();
    virtual void A198();
    virtual void A199();
    virtual void A200();
    virtual void A201();
    virtual void A202();
    virtual void A203();
    virtual void A204();
    virtual void A205();
    virtual void A206();
    virtual void A207();
    virtual void A208();
    virtual void A209();
    virtual void A210();
    virtual void A211();
    virtual void A212();
    virtual void A213();
    virtual void A214();
    virtual void A215();
    virtual void A216();
    virtual void A217();
    virtual void A218();
    virtual void A219();
    virtual void A220();
    virtual void A221();
    virtual void A222();
    virtual void A223();
    virtual void A224();
    virtual void A225();
    virtual void A226();
    virtual void A227();
    virtual void A228();
    virtual void A229();
    virtual void A230();
    virtual void A231();
    virtual void A232();
    virtual void A233();
    virtual void A234();
    virtual void A235();
    virtual void A236();
    virtual void A237();
    virtual void A238();
    virtual void A239();
    virtual void A240();
    virtual void A241();
    virtual void A242();
    virtual void A243();
    virtual void A244();
    virtual void A245();
    virtual void A246();
    virtual void A247();
    virtual void A248();
    virtual void A249();
    virtual void A250();
    virtual void A251();
    virtual void A252();
    virtual void A253();
    virtual bool IsRunAllowed() const;     // 7f0

    char cPad08[0x48 - 0x08];
};

class TESObjectREFR : public TESForm, public IAnimationGraphManagerHolder
{
public:
    char cPad50[0x110 - 0x50];
};

class MagicTarget
{
public:
    virtual ~MagicTarget();
    char cPad08[0x18 - 0x08];
};

class IMovementState
{
public:
    virtual ~IMovementState();
    virtual void M001();
    virtual void M002();
    virtual void M003();
    virtual void M004();
    virtual void M005();
    virtual void M006();
    virtual void M007();
    virtual void M008();
    virtual void M009();
    virtual bool GetMaxSpeeds(Movement::MaxSpeeds& arSpeeds) const;     // 50
};

class ActorState : public IMovementState
{
public:
    unsigned int uiFlags01;     // 08
    unsigned int uiFlags02;     // 0c
};

template <class T, class Owner>
class NiTFlags
{
public:
    bool GetBit(unsigned int auiBit) const { return ((m_flags >> auiBit) & 1) != 0; }
    T m_flags;
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    float GetMoveModeSpeed() const;
    BGSMovementType::BaseMoveType GetCurrentMovementType() const;
    float GetNormalizedSpeedFromMoveMode(bool abRunning, bool abSneaking) const;
    int GetProcessLevel() const { return pCurrentProcess ? pCurrentProcess->cProcessLevel : -1; }

    char cPad138[0x2d0 - 0x138];
    NiTFlags<unsigned int, Actor> m_uFlags;     // 2d0
    char cPad2d4[0x300 - 0x2d4];
    AIProcess* pCurrentProcess;     // 300
    char cPad308[0x418 - 0x308];
    TESRace* pRace;                 // 418
};

// src: PC_PDB_2019 0x140d87060
float Actor::GetMoveModeSpeed() const
{
    const bool bHighProcess = GetProcessLevel() == 0;
    const bool bRunning = !bHighProcess && IsRunAllowed() && !m_uFlags.GetBit(14);
    const bool bSneaking = bHighProcess && GetGraphVariableBool(0xc);
    Movement::MaxSpeeds kSpeeds;
    bool bFound = pRace != 0;
    if (bFound)
    {
        BGSMovementType* pType = pRace->GetBaseMovementType(GetCurrentMovementType());
        bFound = pType && pRace->GetMaxSpeedsForMovementType(pType, kSpeeds);
    }
    if (!bFound)
        bFound = GetMaxSpeeds(kSpeeds);
    float fSpeed = 0.0f;
    if (bFound)
        fSpeed = MovementUtils::DenormalizeSpeed(GetNormalizedSpeedFromMoveMode(bRunning, bSneaking), kSpeeds, false);
    return fSpeed;
}
}   // namespace ns_Actor_GetMoveModeSpeed

// @f4 0x140d871c0
namespace ns_Actor_GetPathGoalSpeed {
// The object whose value at +0x128 receives the computed float.  src: reasoned name
struct Object
{
    uint8_t pad000[0x128];
    float   field128;   // +0x128
};

// Computes the value.  src: reasoned name
extern "C" float Actor_GetNormalizedSpeedFromMoveMode(Object* self, uint8_t a, uint8_t b);
// Stores the value into the target.  src: reasoned name
extern "C" float IMovementState_DenormalizeSpeed(void* target, float value);

// Computes the value and stores it into the object's field.  src: reasoned name
float Actor_GetPathGoalSpeed(Object* self)
{
    return IMovementState_DenormalizeSpeed(&self->field128, Actor_GetNormalizedSpeedFromMoveMode(self, 0, 0));
}
}   // namespace ns_Actor_GetPathGoalSpeed

// @f4 0x140d871f0
namespace ns_Actor_GetMaxCarryWeight {
class ActorValueInfo;

// The actor value forms singleton: the carry weight value at 0x80.
class ActorValueList {
public:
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
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    ActorValueInfo* carryWeight;
};

ActorValueList* BSTSingletonImplicit_ActorValue_QInstance();
void BGSEntryPoint_HandleEntryPoint(uint32_t entryPoint, void* perkOwner, float* value);

// The actor value interface: slot 1 returns a value.  src: modding community (F4SE ActorValueOwner)
class ActorValueOwner {
public:
    virtual void v000();
    virtual float GetValue(ActorValueInfo* info);
};

// A placed object with its actor value interface at 0x58.  src: modding community (F4SE TESObjectREFR)
class TESObjectREFR {
public:
    float GetCarryWeight();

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
    ActorValueOwner actorValues;
};

// Carry weight: the actor value, adjusted by perk entry point 10.  src: modding community (F4SE 0.6.23)
float TESObjectREFR::GetCarryWeight()
{
    ActorValueInfo* info = BSTSingletonImplicit_ActorValue_QInstance()->carryWeight;
    float weight = actorValues.GetValue(info);
    BGSEntryPoint_HandleEntryPoint(10, this, &weight);
    return weight;
}
}   // namespace ns_Actor_GetMaxCarryWeight

// @f4 0x140d87240
namespace ns_Actor_IsOverEncumbered {
// addr: 0x140d87240
// src: reasoned name

typedef struct { float GetCarryWeight(); } TESObjectREFR;
extern void* TESObjectREFR_pPlayerRefr;
extern TESObjectREFR* pPlayer_2;
extern bool PlayerCharacter_IsGodMode(void);
extern bool Actor_IsOnMount(void*);
extern float TESObjectREFR_GetWeightInContainer(void*);

bool Actor_IsOverEncumbered(void* param)
{
    if (param == TESObjectREFR_pPlayerRefr && !PlayerCharacter_IsGodMode() && !Actor_IsOnMount(param))
    {
        TESObjectREFR* p = pPlayer_2;
        uint32_t a = (uint32_t)pPlayer_2->GetCarryWeight();
        uint32_t b = (uint32_t)TESObjectREFR_GetWeightInContainer(p);
        return (b > a) ? true : false;
    }
    return false;
}
}   // namespace ns_Actor_IsOverEncumbered

// @f4 0x140d87810
namespace ns_Actor_SetMountDismount {
// Sets or clears flag 0x8 of the actor's flags (+0x43c) and, when its AI process (+0x300) is a middle-high or high
// process, tells the process (AIProcess_StartMountDismountTimer when set, AIProcess_ClearMountDismountTimer when cleared). Real names unknown.

struct AIProcess
{
    int32_t GetProcessLevel() const { return processLevel; }
    void AIProcess_StartMountDismountTimer();
    void AIProcess_ClearMountDismountTimer();

    char unk00[0xdf];
    uint8_t processLevel;   // df
};

// The process level, or -1 without a process.
inline int32_t GetProcessLevel140d87810(const AIProcess* process)
{
    return process ? process->GetProcessLevel() : -1;
}

struct Actor
{
    void SetFlag8(bool value);

    char unk000[0x300];
    AIProcess* process;   // 300
    char unk308[0x43c - 0x308];
    uint32_t flags;                // 43c
};

void Actor::SetFlag8(bool value)
{
    if (value)
        flags |= 8;
    else
        flags &= ~8u;
    if (GetProcessLevel140d87810(process) <= 1 && GetProcessLevel140d87810(process) >= 0) {
        if (value)
            process->AIProcess_StartMountDismountTimer();
        else
            process->AIProcess_ClearMountDismountTimer();
    }
}
}   // namespace ns_Actor_SetMountDismount

// @f4 0x140d87870
namespace ns_Actor_SetAngryAtPlayer {
extern "C" void* pPlayer_2;
extern "C" void Actor_ClearCachedFactionFightReaction_bool(void* self, bool flag);

struct Cls {
    uint8_t unk00[0x43c];
    uint32_t flags43c;
};

extern "C" void Actor_SetAngryAtPlayer(Cls* self, uint8_t value)
{
    uint32_t bit = (self->flags43c >> 0xb) & 1;
    if (value != static_cast<uint8_t>(bit)) {
        Actor_ClearCachedFactionFightReaction_bool(pPlayer_2, true);
    }
    if (value != 0) {
        self->flags43c |= 0x800;
    } else {
        self->flags43c &= 0xfffff7ff;
    }
}
}   // namespace ns_Actor_SetAngryAtPlayer

// @f4 0x140d878e0
namespace ns_Actor_GetHasBeenEaten {
// When virtual slot 192 allows it, returns the flag (+0x1c) of the actor's extra data of type 0x5c (ExtraDataList at
// +0x100, looked up under its lock by BaseExtraList_GetExtraData); false otherwise or without it. Real names unknown.

// src: modding community (BSReadWriteLock)
struct BSReadWriteLock140d878e0
{
    uint32_t writerThread;   // 00
    uint32_t lockCount;      // 04
};

void BSReadWriteLock_LockForRead(BSReadWriteLock140d878e0* lock) throw();   // BSReadWriteLock::LockForWrite
void BSReadWriteLock_UnlockRead(BSReadWriteLock140d878e0* lock) throw();   // BSReadWriteLock::UnlockWrite

// src: modding community (BSAutoWriteLock)
struct BSAutoWriteLock140d878e0
{
    BSAutoWriteLock140d878e0(BSReadWriteLock140d878e0* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~BSAutoWriteLock140d878e0()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }

    BSReadWriteLock140d878e0* lock;
};

struct BSExtraData
{
    char unk00[0x1c];
    bool value;   // 1c
};

// src: modding community (BaseExtraList: the extra data chain)
struct BaseExtraList140d878e0
{
    BSExtraData* BaseExtraList_GetExtraData(uint8_t type) const throw();   // GetByType

    void* head;   // 00
};

// src: modding community (ExtraDataList)
struct ExtraDataList140d878e0
{
    BSExtraData* GetByType(uint8_t type)
    {
        BSAutoWriteLock140d878e0 locker(&lock);
        return list.BaseExtraList_GetExtraData(type);
    }

    void* vtable;                        // 00
    BaseExtraList140d878e0 list;         // 08
    char unk10[0x20 - 0x10];
    BSReadWriteLock140d878e0 lock;       // 20
};

class Actor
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
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual void Unk104();
    virtual void Unk105();
    virtual void Unk106();
    virtual void Unk107();
    virtual void Unk108();
    virtual void Unk109();
    virtual void Unk110();
    virtual void Unk111();
    virtual void Unk112();
    virtual void Unk113();
    virtual void Unk114();
    virtual void Unk115();
    virtual void Unk116();
    virtual void Unk117();
    virtual void Unk118();
    virtual void Unk119();
    virtual void Unk120();
    virtual void Unk121();
    virtual void Unk122();
    virtual void Unk123();
    virtual void Unk124();
    virtual void Unk125();
    virtual void Unk126();
    virtual void Unk127();
    virtual void Unk128();
    virtual void Unk129();
    virtual void Unk130();
    virtual void Unk131();
    virtual void Unk132();
    virtual void Unk133();
    virtual void Unk134();
    virtual void Unk135();
    virtual void Unk136();
    virtual void Unk137();
    virtual void Unk138();
    virtual void Unk139();
    virtual void Unk140();
    virtual void Unk141();
    virtual void Unk142();
    virtual void Unk143();
    virtual void Unk144();
    virtual void Unk145();
    virtual void Unk146();
    virtual void Unk147();
    virtual void Unk148();
    virtual void Unk149();
    virtual void Unk150();
    virtual void Unk151();
    virtual void Unk152();
    virtual void Unk153();
    virtual void Unk154();
    virtual void Unk155();
    virtual void Unk156();
    virtual void Unk157();
    virtual void Unk158();
    virtual void Unk159();
    virtual void Unk160();
    virtual void Unk161();
    virtual void Unk162();
    virtual void Unk163();
    virtual void Unk164();
    virtual void Unk165();
    virtual void Unk166();
    virtual void Unk167();
    virtual void Unk168();
    virtual void Unk169();
    virtual void Unk170();
    virtual void Unk171();
    virtual void Unk172();
    virtual void Unk173();
    virtual void Unk174();
    virtual void Unk175();
    virtual void Unk176();
    virtual void Unk177();
    virtual void Unk178();
    virtual void Unk179();
    virtual void Unk180();
    virtual void Unk181();
    virtual void Unk182();
    virtual void Unk183();
    virtual void Unk184();
    virtual void Unk185();
    virtual void Unk186();
    virtual void Unk187();
    virtual void Unk188();
    virtual void Unk189();
    virtual void Unk190();
    virtual void Unk191();
    virtual bool IsAllowed(uint32_t mode);   // slot 192

    bool GetExtraValue();

    char unk008[0x100 - 0x008];
    ExtraDataList140d878e0* extraList;   // 100
};

bool Actor::GetExtraValue()
{
    if (IsAllowed(0)) {
        BSExtraData* extra = extraList->GetByType(0x5c);
        if (extra)
            return extra->value;
    }
    return false;
}
}   // namespace ns_Actor_GetHasBeenEaten

// @f4 0x140d87a00
namespace ns_Actor_InitiateVampireFeedPackage {
typedef uint64_t vfunc_t(...);

class AIProcess;
class Actor;
enum PACK_LOC_TYPE {};
enum PACK_TARG_TYPE {};
enum PTYPE {};
class PackageLocation;
class PackageTarget;
class TESObjectREFR;
class TESPackage;
unsigned char * InitializeFields0And8And10(unsigned char *);
void Actor_InitiateVampireFeedPackage(uint8_t *self,uint8_t *a1,uint8_t *a2);
class AIProcess {
public:
    void ComputeLastTimeProcessed();
    bool GetCurrentActionComplete() const;
    int GetCurrentProcedureIndex() const;
    bool IsTargetActivated() const;
    bool IsPackageDoneOnce() const;
    void ClearActionHeadTrackTarget(Actor *, bool);
    void SetRunOncePackage(TESPackage *, Actor *);
};
class Actor {
public:
    void InitiateDoNothingPackage();
};
class PackageLocation {
public:
    void SetLocType(PACK_LOC_TYPE);
    void SetLocReference(TESObjectREFR *);
};
class PackageTarget {
public:
    void SetTargType(PACK_TARG_TYPE);
    void SetTargReference(TESObjectREFR *);
    void SetTargValue(int);
};
class TESPackage {
public:
    static TESPackage * CreatePackage(PTYPE);
    void SetPackageLocation(PackageLocation const *);
    void SetPackageTarget(PackageTarget *);
    bool IsInterruptPackage();
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;
uint8_t * BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(uint8_t *, uint8_t *);
void ExtraDataList_SetPackageExtra(uint8_t *, uint8_t *, int, uint64_t, bool, bool, bool);

uint8_t PackageLocation_ctor_void(uint8_t *);
void PackageLocation_dtor(uint8_t *);

void PackageTarget_dtor(uint8_t *);

uint64_t AIProcess_GetTarget(uint64_t, uint32_t *);

int64_t AIProcess_GetPackageThatIsRunning_AIProcess_2(int64_t);

void AIProcess_SetFurniture(uint8_t *, uint8_t *, uint32_t *);

void Actor_InitiateVampireFeedPackage(uint8_t *self,uint8_t *a1,uint8_t *a2)
{
    uint8_t *v1;
    char v2;
    bool v3;
    bool v4;
    bool v5;
    int v6;
    int64_t v7;
    uint8_t *v8;
    uint64_t v9;
    uint32_t home_8;
    uint8_t *home_10;
    uint8_t s78[24];
    uint8_t s60[40];

    home_10 = a1;
    v2 = (char)((*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)self + 0x7f0)))(self));
    if (v2 == '\0') {
        ((AIProcess *)(*(uint8_t **)(self + 0x300)))->SetRunOncePackage((TESPackage *)((uint8_t *)0x0), (Actor *)(self));
        ((AIProcess *)(*(uint8_t **)(self + 0x300)))->ClearActionHeadTrackTarget((Actor *)(self), false);
        if (*(int64_t *)(self + 0x300) != 0) {
            v7 = AIProcess_GetPackageThatIsRunning_AIProcess_2(*(int64_t *)(self + 0x300));
            if (v7 != 0) {
                v8 = (uint8_t *)0x0;
                if (*(int64_t *)(self + 0x300) != 0) {
                    v8 = (uint8_t *)AIProcess_GetPackageThatIsRunning_AIProcess_2(*(int64_t *)(self + 0x300));
                }
                v3 = ((TESPackage *)(v8))->IsInterruptPackage();
                if (v3) {
                    (*(void (**)(uint8_t *))(*(int64_t *)self + 0x7b0))(self);
                }
            }
        }
        v8 = ((uint8_t *)(TESPackage::CreatePackage((PTYPE)(0x25))));
        *(uint32_t *)(v8 + 0x20) = *(uint32_t *)(v8 + 0x20) | 6;
        PackageLocation_ctor_void(s60);
        ((PackageLocation *)(s60))->SetLocType((PACK_LOC_TYPE)(0));
        ((PackageLocation *)(s60))->SetLocReference((TESObjectREFR *)((uint8_t *)self));
        ((TESPackage *)(v8))->SetPackageLocation((PackageLocation const *)(s60));
        InitializeFields0And8And10((uint8_t *)s78);
        ((TESPackage *)(v8))->SetPackageTarget((PackageTarget *)(s78));
        *(uint32_t *)(v8 + 0xc0) = 0x1b;
        ((PackageTarget *)(*(uint8_t **)(v8 + 0x40)))->SetTargType((PACK_TARG_TYPE)(0));
        ((PackageTarget *)(*(uint8_t **)(v8 + 0x40)))->SetTargReference((TESObjectREFR *)((uint8_t *)a1));
        ((PackageTarget *)(*(uint8_t **)(v8 + 0x40)))->SetTargValue(0);
        ((AIProcess *)(*(uint8_t **)(self + 0x300)))->ComputeLastTimeProcessed();
        v7 = *(int64_t *)(*(uint8_t **)(self + 0x300) + 0x20);
        if (v7 != 0) {
            v1 = *(uint8_t **)(self + 0x100);
            v3 = ((AIProcess *)(*(uint8_t **)(self + 0x300)))->IsPackageDoneOnce();
            v5 = ((AIProcess *)(*(uint8_t **)(self + 0x300)))->IsTargetActivated();
            v4 = ((AIProcess *)(*(uint8_t **)(self + 0x300)))->GetCurrentActionComplete();
            v9 = AIProcess_GetTarget(*(uint64_t *)(self + 0x300),&home_8);
            v6 = ((AIProcess *)(*(uint8_t **)(self + 0x300)))->GetCurrentProcedureIndex();
            ExtraDataList_SetPackageExtra(v1,(uint8_t *)(v7),v6,v9,v4,v5,v3);
            a1 = home_10;
        }
        if (!((a2 == (uint8_t *)0x0) || ((*(uint32_t *)(a2 + 0x28) & 0x3ff) != 0))) {
            home_8 = BSUntypedPointerHandle_21_5_hNull;
        }
        else {
            BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle((uint8_t *)&home_8, a2);
        }
        AIProcess_SetFurniture(*(uint8_t **)(self + 0x300),self,&home_8);
        (*(void (**)(uint8_t *, uint8_t *, uint64_t, bool, uint8_t))(*(int64_t *)self + 2000))(self,v8,0,true,0);
        ((Actor *)(a1))->InitiateDoNothingPackage();
        PackageTarget_dtor(s78);
        PackageLocation_dtor(s60);
    }
    return;
}
}   // namespace ns_Actor_InitiateVampireFeedPackage

// @f4 0x140d88810
namespace ns_Actor_GetBiped {
struct Obj { char m_pad[1]; };
Obj* Actor_GetBiped(Obj* self) { return (Obj*)((char*)self + 0x428); }
}   // namespace ns_Actor_GetBiped

// @f4 0x140d88820
namespace ns_Actor_SetBiped {
struct ControlState;

struct ControlStatePointer
{
    ControlState* state;
};

struct Controller
{
    std::aligned_storage<0x428, 8>::type controllerData;
    ControlStatePointer activeState;
};

void BipedAnim_Revert(ControlState* state);
void DeferredDeleter_Add_BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount(ControlStatePointer* state);
ControlStatePointer* BSTSmartPointer_operator_assign_BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount(ControlStatePointer* target, const ControlStatePointer* source);

ControlStatePointer* Actor_SetBiped(Controller* controller, const ControlStatePointer* replacement)
{
    ControlStatePointer& active = controller->activeState;
    ControlState* previous = active.state;
    if (previous && previous != replacement->state)
    {
        BipedAnim_Revert(previous);
        DeferredDeleter_Add_BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount(&active);
    }
    return BSTSmartPointer_operator_assign_BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount(&active, replacement);
}
}   // namespace ns_Actor_SetBiped

// @f4 0x140d88870
namespace ns_Actor_SetObjectReference {
void TESObjectREFR_SetObjectReference(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void Actor_SetObjectReference(char* arg0)
{
    TESObjectREFR_SetObjectReference(arg0);
    char* value2 = *reinterpret_cast<char**>((arg0 + 0xE0));
    char* value3 = *reinterpret_cast<char**>((value2 + 0x1B8));
    *reinterpret_cast<char**>((arg0 + 0x418)) = value3;
}
}   // namespace ns_Actor_SetObjectReference

// @f4 0x140d888a0
namespace ns_Actor_GetClass {
// Actor_GetClass: returns the pointer at +0x240 of the object held at +0xE0.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    void*    value;  // 240
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    Inner* inner;  // E0

    void* Actor_GetClass();
};

void* Object::Actor_GetClass()
{
    return inner->value;
}
}   // namespace ns_Actor_GetClass

// @f4 0x140d889d0
namespace ns_Actor_CanTalk {
extern "C" void* ExtraDataList_GetTalkToPlayer(const void* extraDataList);

struct Actor {
    uint8_t unk000[0x100];
    void* extraDataList;
    uint8_t unk108[0x418 - 0x108];
    void* unk418;
};

extern "C" uint8_t Actor_CanTalk(Actor* self)
{
    void* extra = ExtraDataList_GetTalkToPlayer(self->extraDataList);
    if (extra != nullptr) {
        return *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(extra) + 0x18);
    }
    uint32_t flags = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self->unk418) + 0x1A0);
    uint8_t bit = static_cast<uint8_t>(flags >> 0x15);
    bit = static_cast<uint8_t>(bit & 1);
    std::atomic_signal_fence(std::memory_order_seq_cst);
    return bit;
}
}   // namespace ns_Actor_CanTalk

// @f4 0x140d88a40
namespace ns_Actor_InitPackageLocations_bool {
void Actor_InitPackageLocations_Actor(void*, void*, int);

void Actor_InitPackageLocations_bool(void* apArg1, void* apArg2)
{
    Actor_InitPackageLocations_Actor(apArg1, apArg2, 0);
}
}   // namespace ns_Actor_InitPackageLocations_bool

// @f4 0x140d8a0d0
namespace ns_Actor_SetRestrained {
uint32_t Actor_StopMoving(char*, float);
extern float real_3f800000;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t Actor_SetRestrained(char* arg0, uint8_t arg1)
{
    if (arg1 != 0) {
        char* value4 = *reinterpret_cast<char**>(arg0);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(arg0))[261](arg0, 6);
        float value6 = real_3f800000;
        return Actor_StopMoving(arg0, value6);
    }
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x130));
    uint32_t value2 = value1 & 0x1e0000;
    if (value2 == 0xC0000) {
        char* value3 = *reinterpret_cast<char**>(arg0);
        return (*reinterpret_cast<uint32_t (***)(char*, uint32_t)>(arg0))[261](arg0, 0);
    }
    return value2;
}
}   // namespace ns_Actor_SetRestrained

// @f4 0x140d8a130
namespace ns_Actor_SetReanimated {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t Actor_SetReanimated(char* arg0, uint8_t arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    if (arg1 != 0) {
        return (*reinterpret_cast<uint32_t (***)(char*, uint32_t)>(arg0))[261](arg0, 4);
    }
    return (*reinterpret_cast<uint32_t (***)(char*, uint32_t)>(arg0))[261](arg0, 0);
}
}   // namespace ns_Actor_SetReanimated

// @f4 0x140d8a160
namespace ns_Actor_ShouldBeRagdolled {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49();
    virtual void s50();
    virtual void s51();
    virtual void s52();
    virtual void s53();
    virtual void s54();
    virtual void s55();
    virtual void s56();
    virtual void s57();
    virtual void s58();
    virtual void s59();
    virtual void s60();
    virtual void s61();
    virtual void s62();
    virtual void s63();
    virtual void s64();
    virtual void s65();
    virtual void s66();
    virtual void s67();
    virtual void s68();
    virtual void s69();
    virtual void s70();
    virtual void s71();
    virtual void s72();
    virtual void s73();
    virtual void s74();
    virtual void s75();
    virtual void s76();
    virtual void s77();
    virtual void s78();
    virtual void s79();
    virtual void s80();
    virtual void s81();
    virtual void s82();
    virtual void s83();
    virtual void s84();
    virtual void s85();
    virtual void s86();
    virtual void s87();
    virtual void s88();
    virtual void s89();
    virtual void s90();
    virtual void s91();
    virtual void s92();
    virtual void s93();
    virtual void s94();
    virtual void s95();
    virtual void s96();
    virtual void s97();
    virtual void s98();
    virtual void s99();
    virtual void s100();
    virtual void s101();
    virtual void s102();
    virtual void s103();
    virtual void s104();
    virtual void s105();
    virtual void s106();
    virtual void s107();
    virtual void s108();
    virtual void s109();
    virtual void s110();
    virtual void s111();
    virtual void s112();
    virtual void s113();
    virtual void s114();
    virtual void s115();
    virtual void s116();
    virtual void s117();
    virtual void s118();
    virtual void s119();
    virtual void s120();
    virtual void s121();
    virtual void s122();
    virtual void s123();
    virtual void s124();
    virtual void s125();
    virtual void s126();
    virtual void s127();
    virtual void s128();
    virtual void s129();
    virtual void s130();
    virtual void s131();
    virtual void s132();
    virtual void s133();
    virtual void s134();
    virtual void s135();
    virtual void s136();
    virtual void s137();
    virtual void s138();
    virtual void s139();
    virtual void s140();
    virtual void s141();
    virtual void s142();
    virtual void s143();
    virtual void s144();
    virtual void s145();
    virtual void s146();
    virtual void s147();
    virtual void s148();
    virtual void s149();
    virtual void s150();
    virtual void s151();
    virtual void s152();
    virtual void s153();
    virtual void s154();
    virtual void s155();
    virtual void s156();
    virtual void s157();
    virtual void s158();
    virtual void s159();
    virtual void s160();
    virtual void s161();
    virtual void s162();
    virtual void s163();
    virtual void s164();
    virtual void s165();
    virtual void s166();
    virtual void s167();
    virtual void s168();
    virtual void s169();
    virtual void s170();
    virtual void s171();
    virtual void s172();
    virtual void s173();
    virtual void s174();
    virtual void s175();
    virtual void s176();
    virtual void s177();
    virtual void s178();
    virtual void s179();
    virtual void s180();
    virtual void s181();
    virtual void s182();
    virtual void s183();
    virtual void s184();
    virtual void s185();
    virtual void s186();
    virtual void s187();
    virtual void s188();
    virtual void s189();
    virtual void s190();
    virtual void s191();
    virtual unsigned char s192(unsigned char);
};

static inline bool IsRagdollState(unsigned int state)
{
    if (state == 7)
        return true;
    return state == 6;
}

unsigned char Actor_ShouldBeRagdolled(__int64 actor)
{
    unsigned char bgraphWantsRagdoll = 0;
    unsigned int actorFlags = *(unsigned int*)((char*)actor + 0x2d0);
    __int64 self = actor;
    unsigned int lethalValue = actorFlags >> 0x1f;
    unsigned char lethalBit = (unsigned char)((unsigned char)lethalValue & (unsigned char)1);
    if (lethalBit == 0)
    {
        unsigned char state = ((vc0*)actor)->s192(1);
        if (state != 0)
        {
            unsigned char animFlag = *(unsigned char*)((char*)self + 0x134);
            if ((animFlag & 1) == 0)
                goto fail;
        }
        unsigned int stateFlags = *(unsigned int*)((char*)self + 0x130);
        unsigned int ragdollState = (stateFlags >> 0x15) & 0xf;
        if (ragdollState == 0)
            goto doCall;
        if (IsRagdollState(ragdollState))
            goto doCall;
        goto fail;
    doCall:
        __int64 graph = *(__int64*)((char*)self + 0x48);
        __int64 graphThis = self + 0x48;
        __int64 outParam = (__int64)&bgraphWantsRagdoll;
        unsigned int request = 10;
        unsigned char graphResult = ((unsigned char (*)(__int64, int, __int64))(*(__int64*)((char*)graph + 0x88)))(graphThis, (int)request, outParam);
        if (graphResult != 0)
        {
            if (bgraphWantsRagdoll != 0)
                goto fail;
        }
        return 0;
    }
fail:
    return 1;
}
}   // namespace ns_Actor_ShouldBeRagdolled

// @f4 0x140d8a1f0
namespace ns_Actor_Reset3D {
// Reports the flags of the sub-object at +0x300.  src: traced callee
extern "C" uint32_t AIProcess_GetAll3DUpdateFlags(void* object);
// Routes the request through the global manager.  src: traced callee
extern "C" void TaskQueueInterface_QueueCharacterReset3D(void* manager, void* self, uint8_t arg2, uint32_t arg3,
                              uint32_t arg5);
// Routes the request directly through the object.  src: traced callee
extern "C" void Actor_DoReset3D(void* self, uint8_t arg2, uint32_t arg3, uint32_t arg5);

// The global manager used by the first route.  src: reasoned name
extern "C" void* TaskQueueInterface_pInstance;

// The object; only the sub-object pointer at +0x300 is read.  src: reasoned name
struct Owner {
    uint8_t m_pad000[0x300];
    void* m_pSub300;  // +0x300
};

// src: reasoned name — picks the routing path and forwards the request.
void Actor_Reset3D(Owner* self, uint8_t arg2, uint32_t arg3, uint8_t arg4, uint32_t arg5)
{
    uint8_t flag;

    if (self->m_pSub300 != NULL) {
        uint32_t subFlags = AIProcess_GetAll3DUpdateFlags(self->m_pSub300);
        if ((subFlags | arg3) & 0xC)
            goto no;
    }

    flag = 1;
    goto done;

no:
    flag = 0;

done:
    if (arg4 && (flag || arg2))
        TaskQueueInterface_QueueCharacterReset3D(TaskQueueInterface_pInstance, self, arg2, arg3, arg5);
    else
        Actor_DoReset3D(self, arg2, arg3, arg5);
}
}   // namespace ns_Actor_Reset3D

// @f4 0x140d8a370
namespace ns_Actor_SetActionComplete {
extern "C" void AIProcess_SetCurrentActionComplete(void* self);
extern "C" void AIProcess_ClearMovementStopped(void* self);

extern "C" void Actor_SetActionComplete(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void* obj = *reinterpret_cast<void**>(p + 0x300);
    if (obj != nullptr) {
        AIProcess_SetCurrentActionComplete(obj);
        void* obj2 = *reinterpret_cast<void**>(p + 0x300);
        AIProcess_ClearMovementStopped(obj2);
    }
}
}   // namespace ns_Actor_SetActionComplete

// @f4 0x140d8a610
namespace ns_Actor_GetCommandState {
struct Part;
bool AIProcess_GetCommandState(Part* part);

// An object with an optional part at +0x300.  src: reasoned name
struct Owner {
    char unknown000[0x300];
    Part* part;

    bool Actor_GetCommandState();
};

// Hands the part on when there is one.
bool Owner::Actor_GetCommandState()
{
    if (part)
        return AIProcess_GetCommandState(part);
    return false;
}
}   // namespace ns_Actor_GetCommandState

// @f4 0x140d8a630
namespace ns_Actor_GetCommandWorkshopState {
struct Part;
bool AIProcess_GetCommandWorkShopState(Part* part);

// An object with an optional part at +0x300.  src: reasoned name
struct Owner {
    char unknown000[0x300];
    Part* part;

    bool Actor_GetCommandWorkshopState();
};

// Hands the part on when there is one.
bool Owner::Actor_GetCommandWorkshopState()
{
    if (part)
        return AIProcess_GetCommandWorkShopState(part);
    return false;
}
}   // namespace ns_Actor_GetCommandWorkshopState

// @f4 0x140d8a650
namespace ns_Actor_WouldDoPlayerAFavor {
uint32_t TESObjectREFR_CalculateWouldDoFavor(void*, void*);

bool Actor_WouldDoPlayerAFavor(void* object, void* object2)
{
    if (object2 != 0) {
        if (TESObjectREFR_CalculateWouldDoFavor(object2, object) != 0) {
            return false;
        }
    }
    return true;
}
}   // namespace ns_Actor_WouldDoPlayerAFavor

// @f4 0x140d8a680
namespace ns_Actor_GetDogNose {
// The object BSUtilities_GetObjectByName finds; virtual slot 4 is called on it.
struct FoundObject
{
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
};

// The container searched (returned by the owner's virtual slot 0x8C).
struct SearchContainer
{
	void* unk00;
};

extern char FixedStrings_strDogNose;

FoundObject* BSUtilities_GetObjectByName(SearchContainer* a_container, void* a_key, bool a_arg3, bool a_arg4);

struct ContainerOwner
{
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Unk07();
	virtual void Unk08();
	virtual void Unk09();
	virtual void Unk0A();
	virtual void Unk0B();
	virtual void Unk0C();
	virtual void Unk0D();
	virtual void Unk0E();
	virtual void Unk0F();
	virtual void Unk10();
	virtual void Unk11();
	virtual void Unk12();
	virtual void Unk13();
	virtual void Unk14();
	virtual void Unk15();
	virtual void Unk16();
	virtual void Unk17();
	virtual void Unk18();
	virtual void Unk19();
	virtual void Unk1A();
	virtual void Unk1B();
	virtual void Unk1C();
	virtual void Unk1D();
	virtual void Unk1E();
	virtual void Unk1F();
	virtual void Unk20();
	virtual void Unk21();
	virtual void Unk22();
	virtual void Unk23();
	virtual void Unk24();
	virtual void Unk25();
	virtual void Unk26();
	virtual void Unk27();
	virtual void Unk28();
	virtual void Unk29();
	virtual void Unk2A();
	virtual void Unk2B();
	virtual void Unk2C();
	virtual void Unk2D();
	virtual void Unk2E();
	virtual void Unk2F();
	virtual void Unk30();
	virtual void Unk31();
	virtual void Unk32();
	virtual void Unk33();
	virtual void Unk34();
	virtual void Unk35();
	virtual void Unk36();
	virtual void Unk37();
	virtual void Unk38();
	virtual void Unk39();
	virtual void Unk3A();
	virtual void Unk3B();
	virtual void Unk3C();
	virtual void Unk3D();
	virtual void Unk3E();
	virtual void Unk3F();
	virtual void Unk40();
	virtual void Unk41();
	virtual void Unk42();
	virtual void Unk43();
	virtual void Unk44();
	virtual void Unk45();
	virtual void Unk46();
	virtual void Unk47();
	virtual void Unk48();
	virtual void Unk49();
	virtual void Unk4A();
	virtual void Unk4B();
	virtual void Unk4C();
	virtual void Unk4D();
	virtual void Unk4E();
	virtual void Unk4F();
	virtual void Unk50();
	virtual void Unk51();
	virtual void Unk52();
	virtual void Unk53();
	virtual void Unk54();
	virtual void Unk55();
	virtual void Unk56();
	virtual void Unk57();
	virtual void Unk58();
	virtual void Unk59();
	virtual void Unk5A();
	virtual void Unk5B();
	virtual void Unk5C();
	virtual void Unk5D();
	virtual void Unk5E();
	virtual void Unk5F();
	virtual void Unk60();
	virtual void Unk61();
	virtual void Unk62();
	virtual void Unk63();
	virtual void Unk64();
	virtual void Unk65();
	virtual void Unk66();
	virtual void Unk67();
	virtual void Unk68();
	virtual void Unk69();
	virtual void Unk6A();
	virtual void Unk6B();
	virtual void Unk6C();
	virtual void Unk6D();
	virtual void Unk6E();
	virtual void Unk6F();
	virtual void Unk70();
	virtual void Unk71();
	virtual void Unk72();
	virtual void Unk73();
	virtual void Unk74();
	virtual void Unk75();
	virtual void Unk76();
	virtual void Unk77();
	virtual void Unk78();
	virtual void Unk79();
	virtual void Unk7A();
	virtual void Unk7B();
	virtual void Unk7C();
	virtual void Unk7D();
	virtual void Unk7E();
	virtual void Unk7F();
	virtual void Unk80();
	virtual void Unk81();
	virtual void Unk82();
	virtual void Unk83();
	virtual void Unk84();
	virtual void Unk85();
	virtual void Unk86();
	virtual void Unk87();
	virtual void Unk88();
	virtual void Unk89();
	virtual void Unk8A();
	virtual void Unk8B();
	virtual SearchContainer* GetContainer();

	void Actor_GetDogNose();
};

// Looks FixedStrings_strDogNose up in the owner's container and, when something is found, calls its virtual slot 4.
void ContainerOwner::Actor_GetDogNose()
{
	FoundObject* found = BSUtilities_GetObjectByName(GetContainer(), &FixedStrings_strDogNose, true, true);
	if (found)
		found->Unk04();
}
}   // namespace ns_Actor_GetDogNose

// @f4 0x140d8bb70
namespace ns_Actor_UpdateCommandState {
class AIProcess;
class Actor;
enum COMMAND_TYPE {};
class TESPackage;
bool HasOptionalByteAt10Offset575(unsigned char const *const *);
class AIProcess {
public:
    bool CheckforNewPackage(Actor *, bool);
    void SetCurrentActionComplete(bool);
    void SetPCapLineFired(bool);
    float GetAwarePlayerTimer() const;
    void ModAwarePlayerTimer(float);
    void SetAwarePlayerTimer(float);
    TESPackage * GetCommandPackage() const;
    void SetCommandPackage(TESPackage *);
    COMMAND_TYPE QCommandType();
    void SetCommandType(COMMAND_TYPE);
    void SetProcedureEvalTimer(float);
    void ClearCurrentDataforProcess(Actor *);
};
class Actor {
public:
    void UpdateCommandState();
    bool IsFollowing(Actor *);
};

extern uint8_t * pPlayer_2;
extern float appTimer_fDelta;

// src: PC_PDB_2019 0x140d8bb70
void Actor::UpdateCommandState()
{
    uint8_t *self = (uint8_t *)this;
    bool v1;
    char v2;
    uint32_t CVar3;
    uint8_t *v4;
    uint64_t v5;
    float v6;

    if (((*(uint8_t ***)(self + 0x300) == (uint8_t **)0x0) || (v1 = HasOptionalByteAt10Offset575((unsigned char const *const *)(*(uint8_t ***)(self + 0x300))), !v1)) && (v4 = ((uint8_t *)(((AIProcess *)(*(uint8_t **)(self + 0x300)))->GetCommandPackage())), v4 == (uint8_t *)0x0)) {
        return;
    }
    v1 = ((Actor *)(self))->IsFollowing((Actor *)(pPlayer_2));
    if (v1) {
        *(float *)(pPlayer_2 + 0xcd8) = *(float *)(pPlayer_2 + 0xcd8) - appTimer_fDelta;
    }
    v6 = ((AIProcess *)(*(float ***)(self + 0x300)))->GetAwarePlayerTimer();
    if (v6 > 0.0f) {
        v2 = (*(char (**)(uint8_t *))(*(int64_t *)self + 0x7f0))(self);
        if (!((v2 == '\0') || (CVar3 = ((uint32_t)(((AIProcess *)(*(uint8_t **)(self + 0x300)))->QCommandType())), CVar3 == 0))) {
            ((AIProcess *)(*(uint8_t **)(self + 0x300)))->SetAwarePlayerTimer(0.0f);
        }
        else {
            ((AIProcess *)(*(uint8_t **)(self + 0x300)))->ModAwarePlayerTimer(appTimer_fDelta * -1.0f);
        }
        v6 = ((AIProcess *)(*(float ***)(self + 0x300)))->GetAwarePlayerTimer();
        if (!(0.0f < v6)) {
            ((AIProcess *)(*(uint8_t **)(self + 0x300)))->SetCommandPackage((TESPackage *)((uint8_t *)0x0));
            ((AIProcess *)(*(uint8_t **)(self + 0x300)))->SetCommandType((COMMAND_TYPE)(0));
            ((AIProcess *)(*(uint8_t **)(self + 0x300)))->SetPCapLineFired(false);
            ((AIProcess *)(*(uint8_t **)(self + 0x300)))->ClearCurrentDataforProcess((Actor *)(self));
            ((AIProcess *)(*(uint8_t **)(self + 0x300)))->SetCurrentActionComplete(true);
            v1 = ((AIProcess *)(*(uint8_t **)(self + 0x300)))->CheckforNewPackage((Actor *)(self), true);
            if (!v1) {
                ((AIProcess *)(*(uint8_t **)(self + 0x300)))->SetProcedureEvalTimer(0.0f);
            }
        }
    }
    CVar3 = ((uint32_t)(((AIProcess *)(*(uint8_t **)(self + 0x300)))->QCommandType()));
    if (((CVar3 == 4) && (v5 = (*(uint64_t (**)(uint8_t *))(*(int64_t *)pPlayer_2 + 0x7f0))(pPlayer_2), (char)v5 == '\0')) && (v2 = (*(char (**)(uint8_t *))(*(int64_t *)self + 0x7f0))(self), v2 == '\0')) {
        ((AIProcess *)(*(uint8_t **)(self + 0x300)))->SetCommandType((COMMAND_TYPE)(0));
        return;
    }
    return;
}
}   // namespace ns_Actor_UpdateCommandState

// @f4 0x140d8bd20
namespace ns_Actor_ComputenewRangeDistance {
extern "C" void* pPlayer_2;
extern "C" float fAIMaxRangeOverrideMod_uValue_str;
extern "C" float fAIMinRangeOverrideMod_uValue_str;
extern "C" float TESObjectREFR_GetDistanceFromReference(void* self, void* obj, int a3, int a4);
extern "C" void ExtraDataList_AddOverrideRangeExtra(void* self, float a2, float a3);

struct Cls {
    void* vtable;
    uint8_t unk08[0xf8];
    void* ptr100;
};

extern "C" void Actor_ComputenewRangeDistance(Cls* self)
{
    float f = TESObjectREFR_GetDistanceFromReference(pPlayer_2, self, 0, 0);
    ExtraDataList_AddOverrideRangeExtra(self->ptr100, fAIMinRangeOverrideMod_uValue_str * f, fAIMaxRangeOverrideMod_uValue_str * f);
    void** vt = *reinterpret_cast<void***>(self);
    typedef void (*Fn)(Cls*, uint32_t);
    Fn fn = reinterpret_cast<Fn>(vt[0x68 / 8]);
    fn(self, 0x80000000U);
}
}   // namespace ns_Actor_ComputenewRangeDistance

// @f4 0x140d8bd80
namespace ns_Actor_CalculateBribeSuccess {
extern "C" void* pPlayer_2;
extern "C" uint32_t TESObjectREFR_GetGoldAmount(void* self);
extern "C" uint32_t Actor_CalculateBribeAmount(void* self);

extern "C" bool Actor_CalculateBribeSuccess(void* self)
{
    uint32_t a = TESObjectREFR_GetGoldAmount(pPlayer_2);
    uint32_t b = Actor_CalculateBribeAmount(self);
    return a >= b;
}
}   // namespace ns_Actor_CalculateBribeSuccess

// @f4 0x140d8bee0
namespace ns_Actor_CalculateIntimidateSuccess {
extern "C" float powf(float base, float exponent);

struct SubObject
{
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
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
};

struct Context
{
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
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    SubObject* subObject;
};

extern Context* pPlayer_2;
extern float real_3f800000;
extern float fIntimidateSpeechcraftCurve_uValue_str;
extern float fIntimidateConfidenceMultCowardly_uValue_str;
extern float fIntimidateConfidenceMultCautious_uValue_str;
extern float fIntimidateConfidenceMultAverage_uValue_str;
extern float fIntimidateConfidenceMultBrave_uValue_str;
extern float fIntimidateConfidenceMultFoolhardy_uValue_str;

struct SharedObject
{
    virtual void Release(int flags) = 0;

    long refCount;
};

struct LocalResult
{
    void* unk00;
    SharedObject* object;
};

extern "C" uint16_t TESActorBaseData_GetLevel(void* source);
extern "C" uint8_t TESAIForm_GetConfidence(void* source);
extern "C" void BGSObjectInstance_ctor_TESForm_TBO_InstanceData(LocalResult* result, Context* context, bool flag);
extern "C" void BGSEntryPoint_HandleEntryPoint(int code, void* global, LocalResult* result, float* value);

// src: PC_PDB_2019 0x140d8bee0
bool Actor_CalculateIntimidateSuccess(Context* context)
{
    float famount = powf(real_3f800000, fIntimidateSpeechcraftCurve_uValue_str);
    uint16_t level = TESActorBaseData_GetLevel(&pPlayer_2->subObject->unk68);
    famount *= (float)level;

    LocalResult instance;
    BGSObjectInstance_ctor_TESForm_TBO_InstanceData(&instance, context, false);
    BGSEntryPoint_HandleEntryPoint(0x2b, pPlayer_2, &instance, &famount);

    uint16_t secondLevel = TESActorBaseData_GetLevel(&context->subObject->unk68);
    float threshold = (float)secondLevel;
    uint8_t confidence = TESAIForm_GetConfidence(&context->subObject->unkF8);
    switch (confidence)
    {
    case 0: threshold *= fIntimidateConfidenceMultCowardly_uValue_str; break;
    case 1: threshold *= fIntimidateConfidenceMultCautious_uValue_str; break;
    case 2: threshold *= fIntimidateConfidenceMultAverage_uValue_str; break;
    case 3: threshold *= fIntimidateConfidenceMultBrave_uValue_str; break;
    case 4: threshold *= fIntimidateConfidenceMultFoolhardy_uValue_str; break;
    }

    bool result = famount >= threshold;

    SharedObject* object = instance.object;
    if (object && _InterlockedDecrement(&object->refCount) == 0)
        object->Release(1);

    return result;
}
}   // namespace ns_Actor_CalculateIntimidateSuccess

// @f4 0x140d8c710
namespace ns_Actor_GetDesiredProcessLevel {
class Actor;
class ModelLoader;
class NiAVObject;
enum PROCESS_TYPE {};
class PlayerCharacter;
class TES;
class TESObjectCELL;
class TESObjectREFR;
class Actor {
public:
    bool OutsideSkyCellRange() const;
    PROCESS_TYPE GetDesiredProcessLevel() const;
};
class ModelLoader {
public:
    bool IsReferenceQueued(TESObjectREFR const *) const;
};
class PlayerCharacter {
public:
    bool IsSleepingorResting();
};
class TES {
public:
    bool IsCellLoaded(TESObjectCELL *, bool);
};
class TESObjectCELL {
public:
    bool GetLowestProcessMiddleLow();
};
class TESObjectREFR {
public:
    bool GetEditorDead() const;
    virtual NiAVObject * Get3D() const;
};

extern uint8_t * BSTSingletonSDMBase_pinstanceS_14;
extern int64_t pSaveLoadGame_2;
extern uint8_t * tes_2;
extern uint8_t * pPlayer_2;

inline bool bit_1(uint32_t f) { return (f >> 1) & 1; }
inline bool bit_13(uint32_t f) { return (f >> 13) & 1; }

// src: PC_PDB_2019 0x140d8c710
PROCESS_TYPE Actor::GetDesiredProcessLevel() const
{
    uint8_t *self = (uint8_t *)this;
    uint8_t *v1;
    bool v2;
    uint8_t *v3;

    v2 = ((PlayerCharacter *)(pPlayer_2))->IsSleepingorResting();
    if (v2) {
        if (*(int64_t *)(self + 0x300) != 0) {
            return (PROCESS_TYPE)((uint32_t)*(uint8_t *)(*(int64_t *)(self + 0x300) + 0xdf));
        }
        return (PROCESS_TYPE)(0xffffffff);
    }
    v2 = ((TESObjectREFR *)((uint8_t *)self))->GetEditorDead();
    if (!v2) {
        v1 = *(uint8_t **)(self + 0xb8);
        if (((bit_1(*(uint32_t *)(pSaveLoadGame_2 + 0x360))) || (v3 = ((uint8_t *)(((TESObjectREFR *)((uint8_t *)self))->TESObjectREFR::Get3D())), v3 != (uint8_t *)0x0)) || (v2 = ((ModelLoader *)(BSTSingletonSDMBase_pinstanceS_14))->IsReferenceQueued((TESObjectREFR const *)((uint8_t *)self)), v2)) {
            if (((!bit_1(*(uint32_t *)(pSaveLoadGame_2 + 0x360))) && (v1 != (uint8_t *)0x0)) && ((bit_13(*(uint32_t *)(v1 + 0x10)) && (v2 = ((Actor *)(self))->OutsideSkyCellRange(), v2)))) {
                return (PROCESS_TYPE)(2);
            }
            v2 = ((TES *)(tes_2))->IsCellLoaded((TESObjectCELL *)(v1), true);
            if (v2) {
                return (PROCESS_TYPE)(0);
            }
            v2 = ((TES *)(tes_2))->IsCellLoaded((TESObjectCELL *)(v1), false);
            if (v2) {
                return (PROCESS_TYPE)(1);
            }
        }
        if ((((v1 != (uint8_t *)0x0) && (v2 = ((TESObjectCELL *)(v1))->GetLowestProcessMiddleLow(), v2)) && (!bit_13(*(uint32_t *)(v1 + 0x10)))) || (v2 = ((TES *)(tes_2))->IsCellLoaded((TESObjectCELL *)(v1), false), v2)) {
            return (PROCESS_TYPE)(2);
        }
    }
    return (PROCESS_TYPE)(3);
}
}   // namespace ns_Actor_GetDesiredProcessLevel

// @f4 0x140d8cd20
namespace ns_Actor_DifficultyLevelAdjustHealthModifier {
extern "C" void* TESObjectREFR_pPlayerRefr;
extern "C" void* pPlayer_2;
extern "C" void* BSTSingletonImplicit_ActorValue_QInstance(void* self);
extern "C" int PlayerCharacter_GetDifficultyLevel(void* self);
extern "C" float GamePlayFormulas_GetDifficultyMultiplier(int a, void* b, uint32_t c);

extern "C" float Actor_DifficultyLevelAdjustHealthModifier(void* self, float scale)
{
    uint8_t flag = (self == TESObjectREFR_pPlayerRefr) ? 1 : 0;
    void* obj = BSTSingletonImplicit_ActorValue_QInstance(self);
    void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0xd8);
    int v = PlayerCharacter_GetDifficultyLevel(pPlayer_2);
    float result = GamePlayFormulas_GetDifficultyMultiplier(v, p, flag);
    return result * scale;
}
}   // namespace ns_Actor_DifficultyLevelAdjustHealthModifier

// @f4 0x140d8dd00
namespace ns_Actor_DoTrap_TrapData {
// A temporary description built from the source object, then applied to the target.
struct BuildData {
    uint64_t storage[0x1c];
};

void HitData_ctor_void(BuildData* data);
void HitData_InitializeHitData_TrapData_Actor(BuildData* data, void* source, void* target);
void Actor_HitMe(void* target, BuildData* data);
void HitData_dtor(BuildData* data);

// src: reasoned name (fills a temporary from the source and applies it to the target)
void ApplyBuildData(void* target, void* source)
{
    BuildData data;
    HitData_ctor_void(&data);
    HitData_InitializeHitData_TrapData_Actor(&data, source, target);
    Actor_HitMe(target, &data);
    HitData_dtor(&data);
}
}   // namespace ns_Actor_DoTrap_TrapData

// @f4 0x140d8e180
namespace ns_Actor_GetBestFoodItem {
// Engine reader/writer lock.
struct ReadWriteLock
{
    uint32_t owningThread;
    volatile long lockCount;
};

void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock) throw();

// Holds a read lock for the scope.
struct ReadLockGuard
{
    explicit ReadLockGuard(ReadWriteLock* l) : lock(l) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }

    ReadWriteLock* lock;
};

struct FoundItem;
struct ItemSource;
struct GlobalItemRegistry;

// Local item table guarded by its lock.
struct ItemTable
{
    uint8_t header[0x58];
    uint8_t entries[0x20];  // 0x58
    ReadWriteLock lock;     // 0x78
};

// Search request for the global registry.
struct ItemSearch
{
    ItemSource* source;
    FoundItem** result;
};

void BSTArray_ForEach_GetBestFoodItemFunctor(void* entries, FoundItem** result) throw();
GlobalItemRegistry* TESObjectREFR_HasContainer() throw();
ItemSource* BGSInventoryItem_GetScratchItem() throw();
void TESContainer_ForEachContainerObject_lambda_36dd7852(GlobalItemRegistry* registry, ItemSearch* search) throw();

// Object with an optional local item table at 0xf8.
struct ItemHolder
{
    uint8_t header[0xf8];
    ItemTable* table;  // 0xf8

    FoundItem* Actor_GetBestFoodItem();
};

// Looks the item up in the local table under its read lock, or else in the global registry.
FoundItem* ItemHolder::Actor_GetBestFoodItem()
{
    FoundItem* result = 0;
    ItemTable* local = table;
    if (local)
    {
        ReadLockGuard guard(&local->lock);
        BSTArray_ForEach_GetBestFoodItemFunctor(local->entries, &result);
    }
    else
    {
        GlobalItemRegistry* registry = TESObjectREFR_HasContainer();
        if (registry)
        {
            ItemSearch search = { BGSInventoryItem_GetScratchItem(), &result };
            TESContainer_ForEachContainerObject_lambda_36dd7852(registry, &search);
        }
    }
    return result;
}
}   // namespace ns_Actor_GetBestFoodItem

// @f4 0x140d8e220
namespace ns_Actor_Get3DUpdateFlag {
struct AIProcess;

bool AIProcess_Get3DUpdateFlag(AIProcess* process);

// Actor: the AI process is at 0x300.
struct Actor
{
    uint8_t pad000[0x300];
    AIProcess* currentProcess;  // 0x300

    bool Get3DUpdateFlag() const;
};

// Asks the actor's AI process, if it has one.
bool Actor::Get3DUpdateFlag() const
{
    return currentProcess && AIProcess_Get3DUpdateFlag(currentProcess);
}
}   // namespace ns_Actor_Get3DUpdateFlag

// @f4 0x140d8e250
namespace ns_Actor_Set3DUpdateFlag {
struct Part;

// An object holding an optional part at +0x300.  src: reasoned name
struct Owner {
    char unknown000[0x300];
    Part* part;
};

void AIProcess_Set3DUpdateFlag(Part* part);

// Passes the part on when there is one.
void Actor_Set3DUpdateFlag(Owner* owner)
{
    if (owner->part)
        AIProcess_Set3DUpdateFlag(owner->part);
}
}   // namespace ns_Actor_Set3DUpdateFlag

// @f4 0x140d8e270
namespace ns_Actor_ClearAll3DUpdateFlags {
struct Part;

// An object holding an optional part at +0x300.  src: reasoned name
struct Owner {
    char unknown000[0x300];
    Part* part;
};

void AIProcess_ClearAll3DUpdateFlags(Part* part);

// Passes the part on when there is one.
void Actor_ClearAll3DUpdateFlags(Owner* owner)
{
    if (owner->part)
        AIProcess_ClearAll3DUpdateFlags(owner->part);
}
}   // namespace ns_Actor_ClearAll3DUpdateFlags

// @f4 0x140d8e540
namespace ns_Actor_GetDesirability {
extern "C" void* TESObjectREFR_GetInventoryItem(void* self, void* arg);
extern "C" void ActorUtils_ArmorRatingVisitorBase_ctor(void* out, void* self, uint8_t flag);
extern "C" void ActorUtils_ArmorRatingVisitorBase_operator_call(void* self, void* arg, int32_t flag);

struct Cls {
    uint8_t unk00[0x170];
};

extern "C" float Actor_GetDesirability(Cls* self, void* arg2, void* arg3)
{
    if (arg3 != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(arg3);
        typedef bool (*Fn)(void*);
        if (reinterpret_cast<Fn>(vtbl[0x170 / 8])(arg3)) {
            void* rbx = TESObjectREFR_GetInventoryItem(self, arg3);
            if (rbx != nullptr) {
                uint8_t buf[0x10];
                ActorUtils_ArmorRatingVisitorBase_ctor(buf, self, 1);
                ActorUtils_ArmorRatingVisitorBase_operator_call(buf, rbx, -1);
                return *reinterpret_cast<float*>(buf + 0x10);
            }
        }
    }
    return 0.0f;
}
}   // namespace ns_Actor_GetDesirability

// @f4 0x140d8e930
namespace ns_Actor_AdjustItemWeight {
class Actor;
class TESForm;
class TESBoundObject;
class TBO_InstanceData;
class ExtraDataList;
class BGSKeyword;
class BGSObjectInstance;

class TBO_InstanceData
{
public:
    void** vptr;
    volatile long refCount;
    void Release(int b)
    {
        ((void(__cdecl*)(TBO_InstanceData*, int))vptr[0])(this, b);
    }
};

class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const;
};

unsigned int HasNonpositiveType25Value(void* data);

namespace PowerArmor
{
    bool QActorInPowerArmor(const Actor& actor);
}
BGSKeyword* PowerArmor_GetArmorKeyword();

struct MagicTargetSub
{
    virtual void unusedSlot();
    virtual bool HasKeyword(BGSKeyword* keyword, bool b);
};

class TESForm
{
public:
    virtual void unusedSlot();
};

class TESBoundObject : public TESForm
{
public:
    char unused08[0x1a - 8];
    unsigned char formType;
    char unused1b[0x210 - 0x1b];
    MagicTargetSub magicTarget;
};

class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        char unused00[16];
        void* spNextStack;
        ExtraDataList* spExtra;
        char unused20[4];
        unsigned short usFlags;
    };
};

class BGSObjectInstance
{
public:
    TESForm* form;
    TBO_InstanceData* data;
    BGSObjectInstance(TESForm* form, TBO_InstanceData* data);
};

class BGSEntryPoint
{
public:
    enum ENTRY_POINT { ModifyItemWeight = 0x20 };
    static bool HandleEntryPoint(ENTRY_POINT e, Actor* actor, ...);
};

class Actor
{
public:
    // src: PC_PDB_2019 0x140d8e930
    virtual float AdjustItemWeight(TESBoundObject& arObject, const BGSInventoryItem::Stack& arStack,
                                   float afWeight, bool* apShouldModifyWholeStack_OUT);
};

// src: PC_PDB_2019 0x140d8e930
float Actor::AdjustItemWeight(TESBoundObject& arObject, const BGSInventoryItem::Stack& arStack,
                              float afWeight, bool* apShouldModifyWholeStack_OUT)
{
    if (arObject.formType == 0x1d)
    {
        if (arObject.magicTarget.HasKeyword(PowerArmor_GetArmorKeyword(), false))
        {
            if (!PowerArmor::QActorInPowerArmor(*this) || !(arStack.usFlags & 7))
            {
                unsigned char b = (unsigned char)HasNonpositiveType25Value(arStack.spExtra);
                if (!b)
                    goto noModify;
            }
            afWeight = 0.0f;
            if (apShouldModifyWholeStack_OUT)
                *(unsigned char*)apShouldModifyWholeStack_OUT = (unsigned char)HasNonpositiveType25Value(arStack.spExtra);
        }
    noModify:
        if (arStack.usFlags & 7)
        {
            BGSObjectInstance armorInstance(&arObject, arStack.spExtra->GetInstanceData());
            BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::ModifyItemWeight, this, &armorInstance, &afWeight);
            TBO_InstanceData* owned = armorInstance.data;
            if (owned && _InterlockedDecrement(&owned->refCount) == 0)
                owned->Release(1);
        }
    }
    return afWeight;
}
}   // namespace ns_Actor_AdjustItemWeight

// @f4 0x140d8ea40
namespace ns_Actor_GetCurrentAmmoCount {
// Which hand or slot an item is equipped in.  src: modding community (Buffout 4 PDB)
struct BGSEquipIndex {
    uint32_t index;
};

class TESAmmo;
class BGSAimModel;

// An actor's AI state.  src: modding community (Buffout 4 PDB)
class AIProcess {
public:
    // AIProcess::SetCurrentAmmoCount  // src: modding community (Buffout 4 PDB)
    void SetCurrentAmmoCount(BGSEquipIndex equipIndex, uint32_t count);
    // AIProcess::GetCurrentAmmoCount  // src: modding community (Buffout 4 PDB)
    uint32_t GetCurrentAmmoCount(BGSEquipIndex equipIndex);
    // AIProcess::GetAimModel  // src: modding community (Buffout 4 PDB)
    BGSAimModel* AIProcess_GetAimModel(BGSEquipIndex equipIndex);
    TESAmmo* GetCurrentAmmo(BGSEquipIndex equipIndex) const;
};

// src: modding community (Buffout 4 PDB)
class Actor {
public:
    uint32_t GetCurrentAmmoCount(BGSEquipIndex equipIndex);

    uint8_t pad000[0x300];
    AIProcess* currentProcess;  // src: modding community
};

// The ammo count for one equip slot (0 without AI).  src: modding community (Buffout 4 PDB)
uint32_t Actor::GetCurrentAmmoCount(BGSEquipIndex equipIndex)
{
    if (currentProcess) {
        return currentProcess->GetCurrentAmmoCount(equipIndex);
    }
    return 0;
}
}   // namespace ns_Actor_GetCurrentAmmoCount

// @f4 0x140d8ea70
namespace ns_Actor_GetAmmoClipPercentage {
// The percentage reported when no loaded weapon is equipped there.
extern const float real_3f800000;

// src: PC_PDB_2019
class BGSEquipIndex
{
public:
    unsigned int uiIndex;
};

// src: PC_PDB_2019
class TESObjectWEAP
{
public:
    char m_pad[0x2c8];
    uint16_t usAmmoCapacity;  // +0x2c8 (WeaponData +0x130)
};

// src: RTTI
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData() throw();

    long uiRefCount;  // +0x8
};

// src: PC_PDB_2019
class TESObjectWEAPInstanceData : public TBO_InstanceData
{
public:
    char m_pad[0x120];
    uint16_t usAmmoCapacity;  // +0x130
};

// src: PC_PDB_2019
template <class T>
class BGSObjectInstanceT
{
public:
    ~BGSObjectInstanceT()
    {
        TESObjectWEAPInstanceData* data = spInstanceData;
        if (data && _InterlockedDecrement(&data->uiRefCount) == 0)
            delete data;
    }

    // src: reasoned name. The instance's ammo capacity, else the base weapon's.
    uint16_t GetAmmoCapacity() const
    {
        return spInstanceData ? spInstanceData->usAmmoCapacity : pObject->usAmmoCapacity;
    }

    T* pObject;                                  // +0x0
    TESObjectWEAPInstanceData* spInstanceData;   // +0x8
};

// src: PC_PDB_2019
class AIProcess
{
public:
    unsigned int GetCurrentAmmoCount(BGSEquipIndex aEquipIndex) const throw();
};

// src: PC_PDB_2019
class Actor
{
public:
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex aEquipIndex) const throw();
    float GetAmmoClipPercentage(BGSEquipIndex aEquipIndex) const;

    char m_pad[0x300];
    AIProcess* pCurrentProcess;  // +0x300
};

// src: PC_PDB_2019 0x140d8ea70
float Actor::GetAmmoClipPercentage(BGSEquipIndex aEquipIndex) const
{
    float fPercentage = real_3f800000;
    BGSObjectInstanceT<TESObjectWEAP> weapon = GetCurrentWeapon(aEquipIndex);
    if (weapon.pObject && weapon.GetAmmoCapacity())
    {
        unsigned int uiAmmoCount = pCurrentProcess ? pCurrentProcess->GetCurrentAmmoCount(aEquipIndex) : 0;
        fPercentage = (float)uiAmmoCount / (float)weapon.GetAmmoCapacity();
    }
    return fPercentage;
}
}   // namespace ns_Actor_GetAmmoClipPercentage

// @f4 0x140d8eb40
namespace ns_Actor_SetCurrentAmmoCount {
// Which hand or slot an item is equipped in.  src: modding community (Buffout 4 PDB)
struct BGSEquipIndex {
    uint32_t index;
};

class TESAmmo;
class BGSAimModel;

// An actor's AI state.  src: modding community (Buffout 4 PDB)
class AIProcess {
public:
    // AIProcess::SetCurrentAmmoCount  // src: modding community (Buffout 4 PDB)
    void SetCurrentAmmoCount(BGSEquipIndex equipIndex, uint32_t count);
    // AIProcess::GetCurrentAmmoCount  // src: modding community (Buffout 4 PDB)
    uint32_t GetCurrentAmmoCount(BGSEquipIndex equipIndex);
    // AIProcess::GetAimModel  // src: modding community (Buffout 4 PDB)
    BGSAimModel* AIProcess_GetAimModel(BGSEquipIndex equipIndex);
    TESAmmo* GetCurrentAmmo(BGSEquipIndex equipIndex) const;
};

// src: modding community (Buffout 4 PDB)
class Actor {
public:
    void SetCurrentAmmoCount(BGSEquipIndex equipIndex, uint32_t count);

    uint8_t pad000[0x300];
    AIProcess* currentProcess;  // src: modding community
};

// Sets the ammo count for one equip slot.  src: modding community (Buffout 4 PDB)
void Actor::SetCurrentAmmoCount(BGSEquipIndex equipIndex, uint32_t count)
{
    if (currentProcess) {
        currentProcess->SetCurrentAmmoCount(equipIndex, count);
    }
}
}   // namespace ns_Actor_SetCurrentAmmoCount

// @f4 0x140d8edd0
namespace ns_Actor_ResetArmorRating {
// Only the fields this function touches are named; the gaps are named filler fields.
struct ItemState {
    uint64_t field_0000;
    uint64_t field_0008;
    uint64_t field_0010;
    uint64_t field_0018;
    uint64_t field_0020;
    uint64_t field_0028;
    uint64_t field_0030;
    uint64_t field_0038;
    uint64_t field_0040;
    uint64_t field_0048;
    uint64_t field_0050;
    uint64_t field_0058;
    uint64_t field_0060;
    uint64_t field_0068;
    uint64_t field_0070;
    uint64_t field_0078;
    uint64_t field_0080;
    uint64_t field_0088;
    uint64_t field_0090;
    uint64_t field_0098;
    uint64_t field_00a0;
    uint64_t field_00a8;
    uint64_t field_00b0;
    uint64_t field_00b8;
    uint64_t field_00c0;
    uint64_t field_00c8;
    uint64_t field_00d0;
    uint64_t field_00d8;
    uint64_t field_00e0;
    uint64_t field_00e8;
    uint64_t field_00f0;
    uint64_t field_00f8;
    uint64_t field_0100;
    uint64_t field_0108;
    uint64_t field_0110;
    uint64_t field_0118;
    uint64_t field_0120;
    uint64_t field_0128;
    uint64_t field_0130;
    uint64_t field_0138;
    uint64_t field_0140;
    uint64_t field_0148;
    uint64_t field_0150;
    uint64_t field_0158;
    uint64_t field_0160;
    uint64_t field_0168;
    uint64_t field_0170;
    uint64_t field_0178;
    uint64_t field_0180;
    uint64_t field_0188;
    uint64_t field_0190;
    uint64_t field_0198;
    uint64_t field_01a0;
    uint64_t field_01a8;
    uint64_t field_01b0;
    uint64_t field_01b8;
    uint64_t field_01c0;
    uint64_t field_01c8;
    uint64_t field_01d0;
    uint64_t field_01d8;
    uint64_t field_01e0;
    uint64_t field_01e8;
    uint64_t field_01f0;
    uint64_t field_01f8;
    uint64_t field_0200;
    uint64_t field_0208;
    uint64_t field_0210;
    uint64_t field_0218;
    uint64_t field_0220;
    uint64_t field_0228;
    uint64_t field_0230;
    uint64_t field_0238;
    uint64_t field_0240;
    uint64_t field_0248;
    uint64_t field_0250;
    uint64_t field_0258;
    uint64_t field_0260;
    uint64_t field_0268;
    uint64_t field_0270;
    uint64_t field_0278;
    uint64_t field_0280;
    uint64_t field_0288;
    uint64_t field_0290;
    uint64_t field_0298;
    uint64_t field_02a0;
    uint64_t field_02a8;
    uint64_t field_02b0;
    uint64_t field_02b8;
    uint64_t field_02c0;
    uint64_t field_02c8;
    uint64_t field_02d0;
    uint64_t field_02d8;
    uint64_t field_02e0;
    uint64_t field_02e8;
    uint64_t field_02f0;
    uint64_t field_02f8;
    uint64_t field_0300;
    uint64_t field_0308;
    uint64_t field_0310;
    uint64_t field_0318;
    uint64_t field_0320;
    uint64_t field_0328;
    uint64_t field_0330;
    uint64_t field_0338;
    uint64_t field_0340;
    uint64_t field_0348;
    uint64_t field_0350;
    uint64_t field_0358;
    uint64_t field_0360;
    uint64_t field_0368;
    uint64_t field_0370;
    uint64_t field_0378;
    uint64_t field_0380;
    uint64_t field_0388;
    uint64_t field_0390;
    uint64_t field_0398;
    uint64_t field_03a0;
    uint64_t field_03a8;
    uint64_t field_03b0;
    uint64_t field_03b8;
    uint64_t field_03c0;
    uint64_t field_03c8;
    uint64_t field_03d0;
    uint64_t field_03d8;
    uint64_t field_03e0;
    uint64_t field_03e8;
    uint64_t field_03f0;
    uint64_t field_03f8;
    uint64_t field_0400;
    uint64_t field_0408;
    uint64_t field_0410;
    uint64_t field_0418;
    uint64_t field_0420;
    uint64_t field_0428;
    uint64_t field_0430;
    uint64_t field_0438;
    uint64_t field_0440;
    uint64_t field_0448;
    uint64_t field_0450;
    uint64_t field_0458;
    uint64_t field_0460;
    uint64_t field_0468;
    uint64_t field_0470;
    uint32_t field_0478;
    float field_047c;
    float field_0480;
};

struct ItemModel {
    uint64_t field_0000;
    uint64_t field_0008;
    uint64_t field_0010;
    uint64_t field_0018;
    uint64_t field_0020;
    uint64_t field_0028;
    uint64_t field_0030;
    uint64_t field_0038;
    uint64_t field_0040;
    uint64_t field_0048;
    uint64_t field_0050;
    uint64_t field_0058;
    uint64_t field_0060;
    uint64_t field_0068;
    uint64_t field_0070;
    uint64_t field_0078;
    uint64_t field_0080;
    uint64_t field_0088;
    uint64_t field_0090;
    uint64_t field_0098;
    uint64_t field_00a0;
    void* field_00a8;
};

ItemModel* BSTSingletonImplicit_ActorValue_QInstance(ItemState* object);
void* ActorValueStorage_RemoveBaseActorValue(void* target, void* value);

void* Actor_ResetArmorRating(ItemState* object)
{
    object->field_047c = -1.0f;
    object->field_0480 = -1.0f;
    ItemModel* model = BSTSingletonImplicit_ActorValue_QInstance(object);
    return ActorValueStorage_RemoveBaseActorValue(&object->field_0338, model->field_00a8);
}
}   // namespace ns_Actor_ResetArmorRating

// @f4 0x140d8fbb0
namespace ns_Actor_RemovePickedUpObjectFromWorld {
class TESObjectREFR;
class TESObjectCELL {
public:
    void RemoveReference(TESObjectREFR*);
};

template<int IndexBits, int AgeBits> class BSUntypedPointerHandle {};
template<class T, class Policy> class BSPointerHandle {
    unsigned handle;
public:
    BSPointerHandle(const BSPointerHandle&);
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > RefHandle;
namespace DeferredDeleter { void Add(const RefHandle&); }

struct ReferenceVTable {
    void* precedingMethods[132];
    void (*clearState)(TESObjectREFR*, void*);
    void* intermediateMethods[3];
    void (*detach)(TESObjectREFR*, void*, bool);
};
class TESObjectREFR {
public:
    ReferenceVTable* methods;
    char referenceState[0xb0];
    TESObjectCELL* parentCell;
    RefHandle GetHandle();
    void MarkAsPickedUp();
};
class Actor {
public:
    static void RemovePickedUpObjectFromWorld(TESObjectREFR* object, bool remove);
};
// src: PC_PDB_2019 0x140d8fbb0
void Actor::RemovePickedUpObjectFromWorld(TESObjectREFR* object, bool remove) {
    if (remove) {
        object->methods->clearState(object, 0);
        object->methods->detach(object, 0, true);
        if (object->parentCell)
            object->parentCell->RemoveReference(object);
        DeferredDeleter::Add(object->GetHandle());
    } else {
        object->MarkAsPickedUp();
    }
}
}   // namespace ns_Actor_RemovePickedUpObjectFromWorld

// @f4 0x140d90010
namespace ns_Actor_AddObjecttoContainer {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13(int);
};
struct vc1 {
    virtual void s0();
    virtual void s1();
};
struct vc2 {
    virtual void s0();
    virtual void s1();
};
struct vc3 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49();
    virtual void s50();
    virtual void s51();
    virtual void s52();
    virtual void s53();
    virtual void s54();
    virtual void s55();
    virtual void s56();
    virtual void s57();
    virtual void s58();
    virtual void s59();
    virtual void s60();
    virtual void s61();
    virtual void s62();
    virtual void s63();
    virtual void s64();
    virtual void s65();
    virtual void s66();
    virtual void s67();
    virtual void s68();
    virtual void s69();
    virtual void s70();
    virtual void s71();
    virtual void s72();
    virtual void s73();
    virtual void s74();
    virtual void s75();
    virtual void s76();
    virtual void s77();
    virtual void s78();
    virtual void s79();
    virtual void s80();
    virtual void s81();
    virtual void s82();
    virtual void s83();
    virtual void s84();
    virtual void s85();
    virtual void s86();
    virtual void s87();
    virtual void s88();
    virtual void s89();
    virtual void s90();
    virtual void s91();
    virtual void s92();
    virtual void s93();
    virtual void s94();
    virtual void s95();
    virtual void s96();
    virtual void s97();
    virtual void s98();
    virtual void s99();
    virtual void s100();
    virtual void s101();
    virtual void s102();
    virtual void s103();
    virtual void s104();
    virtual void s105();
    virtual void s106();
    virtual void s107();
    virtual void s108();
    virtual void s109();
    virtual void s110();
    virtual void s111();
    virtual void s112();
    virtual void s113();
    virtual void s114();
    virtual void s115();
    virtual void s116();
    virtual void s117();
    virtual void s118();
    virtual void s119();
    virtual void s120();
    virtual void s121();
    virtual void s122();
    virtual void s123();
    virtual void s124();
    virtual void s125();
    virtual void s126();
    virtual void s127();
    virtual void s128();
    virtual void s129();
    virtual void s130();
    virtual void s131();
    virtual void s132();
    virtual void s133();
    virtual void s134();
    virtual void s135();
    virtual void s136();
    virtual void s137();
    virtual void s138();
    virtual void s139();
    virtual void s140();
    virtual void s141();
    virtual void s142();
    virtual void s143();
    virtual void s144();
    virtual void s145();
    virtual void s146();
    virtual void s147();
    virtual void s148();
    virtual void s149();
    virtual void s150();
    virtual void s151();
    virtual void s152();
    virtual void s153();
    virtual void s154();
    virtual void s155();
    virtual void s156();
    virtual void s157();
    virtual void s158();
    virtual void s159();
    virtual void s160();
    virtual __int64 s161(int, __int64);
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char MemoryManager_Instance_uiinitFence[];
extern unsigned char BSUntypedPointerHandle_21_5_hNull[];
extern unsigned char BSTSingletonSDMBase_pinstanceS_15[];
extern unsigned char BGSEquipIndex_DEFAULT[];
extern unsigned char TESObjectREFR_pPlayerRefr[];
extern unsigned char pPlayer_2[];
void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(__int64, __int64, __int64);
void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(__int64, __int64);
void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(__int64, __int64);
void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(__int64, __int64);
void ExtraDataList_dtor(__int64);
void ExtraDataList_SetContainerReferenceHandle(__int64, __int64);
__int64 ExtraDataList_GetOwner(__int64);
__int64 ExtraDataList_GetOriginalReferenceHandle(__int64, __int64);
void ExtraDataList_RemoveOwnership(__int64);
void TESObjectREFR_AddBoundObjectItem(__int64, __int64, __int64, int, __int64);
void AIProcess_ForEachEquippedItem_lambda_407bcde5(__int64, unsigned char, __int64);
void Actor_AdjustArrowsInQuiver(__int64, __int64, int, int);
void AIProcess_SetTarget(__int64, __int64, __int64);
__int64 AIProcess_GetCurrentAmmo(__int64, int);
void AIProcess_Set3DUpdateFlag(__int64, int);
void ProcessLists_GetActorTargetinganObject(__int64, int, __int64, __int64);
void MemoryManager_Deallocate(__int64, __int64, int);
void MemoryManager_UpdateInitState(__int64, __int64);
void BSTArrayBase_ctor(__int64);
void BSTArrayBase_dtor(__int64);
void BSScrapArrayAllocator_Deallocate(__int64);

struct U_lframe { __int64 q[11]; U_lframe() {} }; struct U_v1065 { __int64 v; U_v1065() {} }; void Actor_AddObjecttoContainer(__int64 a0, __int64 a1, __int64 a2, int a3, __int64 a4, __int64 a5)
{
    U_lframe lframe;
    __int64 v1011;
    unsigned int v1012;
    __int64 v1013;
    __int64 v1014;
    unsigned int v1015;
    __int64 v1016;
    __int64 v1017;
    __int64 v1018;
    __int64 v1023;
    __int64 v1032;
    __int64 v1046;
    __int64 v1047;
    __int64 v1052;
    __int64 v1061;
    __int64 v1062;
    __int64 v1076;
    unsigned int v1077;
    unsigned int v1078;
    int v_lh0;
    __int64 v1079;
    __int64 v1080;
    U_v1065 v1065;
    __int64 v1094;
    __int64 v1095;
    __int64 v1109;
    unsigned int v1110;
    __int64 v1111;
    __int64 v1125;
    __int64 v1139;
    __int64 v1140;
    __int64 v1141;
    unsigned int v1142;
    unsigned int v1156;
    __int64 v1157;
    __int64 v1158;
    __int64 v1159;
    __int64 v1160;
    __int64 v1161;
    __int64 v1175;
    __int64 v1176;
    unsigned int v1177;
    unsigned int v1178;
    __int64 v1179;
    __int64 v1180;
    int v_lh2;
    __int64 v1181;
    __int64 v1195;
    __int64 v1196;
    __int64 v1197;
    __int64 v1211;
    unsigned int v1212;
    unsigned int v1214;
    __int64 v1215;
    __int64 v1230;
    __int64 v1244;
    __int64 v1258;
    unsigned int v1259;
    unsigned int v1261;
    __int64 v1262;
    __int64 v1276;
    __int64 v1277;
    __int64 v1278;
    __int64 v1279;
    unsigned int v1280;
    __int64 v1281;
    __int64 v1295;
    __int64 v1296;
    __int64 v1297;
    __int64 v1298;
    unsigned int v1299;
    __int64 v1304;
    __int64 v1313;
    unsigned int v1314;
    __int64 v1315;
    __int64 v1320;
    unsigned int v1329;
    unsigned int v1330;
    __int64 v1331;
    __int64 v1332;
    __int64 v1346;
    __int64 v1348;
    __int64 v1349;
    unsigned char v1350;
    __int64 v1351;
    unsigned int v1365;
    unsigned int v1366;
    __int64 v1367;
    unsigned int v1368;
    unsigned int v1369;
    unsigned int v1370;
    unsigned int v1371;
    unsigned int v1372;
    unsigned int v1373;
    unsigned int v1374;
    unsigned int v1375;
    unsigned int v1376;
    __int64 v1377;
    __int64 v1378;
    unsigned int v1379;
    __int64 v1393;
    __int64 v1397;
    __int64 v1411;
    __int64 v1412;
    __int64 v1426;
    unsigned int v1427;
    __int64 v1428;
    int t13;
    int t35;
    __int64 t43;
    unsigned int t45;
    __int64 t52;
    unsigned int t54;
    __int64 t58;
    int t60;
    unsigned char t86;
    unsigned char t90;
    unsigned char t94;
    unsigned char t98;
    unsigned char t100;
    __int64 t109;
    int t111;
    v1011 = (unsigned int)((unsigned int)0);
    v1012 = (unsigned int)((int)(-1));
    v1013 = (__int64)((__int64)(a2));
    v1014 = (__int64)((__int64)(a0));
    v1015 = (unsigned int)((unsigned int)(a3));
    if ((__int64)(a0) == (__int64)(*(__int64*)TESObjectREFR_pPlayerRefr)) {
        v1016 = (__int64)(*(__int64*)((char*)((__int64)(a2))));
        if (v1016 == (__int64)0) goto L140d90220;
        v1017 = (__int64)((__int64)(*(__int64*)pPlayer_2));
        v1018 = (__int64)(*(__int64*)((char*)(v1017) + 224));
        v1023 = (__int64)ExtraDataList_GetOwner((__int64)(v1016));
        if (v1023 == v1018) {
            v1032 = (__int64)(*(__int64*)((char*)(v1013)));
            ExtraDataList_RemoveOwnership((__int64)(v1032));
        }
    }
    v1046 = (__int64)(*(__int64*)((char*)(v1013)));
    if (v1046 != (__int64)0) {
        v1047 = (__int64)((__int64)&lframe);
        v1052 = (__int64)ExtraDataList_GetOriginalReferenceHandle((__int64)(v1046), (__int64)(v1047));
        v1061 = (__int64)((__int64)&lframe + (__int64)8);
        *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1011);
        v1062 = (__int64)(v1052);
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2((__int64)(v1062), (__int64)(v1061));
        v1076 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 8));
        if (v1076 != (__int64)0) {
            v1077 = (unsigned int)(*(int*)((char*)(v1076) + 20));
            if (v1014 != (__int64)0) {
                t13 = (int)((int)*(int*)((char*)(v1014) + 40) & (int)1023);
                if (t13 == (int)0) {
                    v1078 = (unsigned int)((int)(*(int*)BSUntypedPointerHandle_21_5_hNull));
                    v_lh0 = (int)(v1078);
                    goto L140d900db;
                }
            }
            v1079 = (__int64)((__int64)&v_lh0);
            v1080 = (__int64)(v1014);
            BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle((__int64)(v1079), (__int64)(v1080));
            L140d900db:;
            v1094 = (__int64)(*(__int64*)((char*)(v1076) + 256));
            v1095 = (__int64)((__int64)&v_lh0);
            ExtraDataList_SetContainerReferenceHandle((__int64)(v1094), (__int64)(v1095));
            v1109 = (__int64)(*(__int64*)((char*)(v1076)));
            v1110 = (unsigned int)((int)1024);
            v1111 = (__int64)(v1076);
            ((vc0*)(v1111))->s13((int)((int)(v1110)));
            v1125 = (__int64)((__int64)&lframe + (__int64)80);
            *(__int64*)((char*)((__int64)&lframe) + 56) = (__int64)(v1011);
            *(__int64*)((char*)((__int64)&lframe) + 64) = (__int64)(v1011);
            *(int*)((char*)((__int64)&lframe) + 72) = (int)((unsigned int)(v1011));
            BSTArrayBase_ctor((__int64)(v1125));
            v1139 = (__int64)((__int64)(*(__int64*)BSTSingletonSDMBase_pinstanceS_15));
            v1140 = (__int64)((__int64)&lframe + (__int64)56);
            v1141 = (__int64)(v1014);
            v1142 = (unsigned int)(v1077);
            ProcessLists_GetActorTargetinganObject((__int64)(v1139), (int)((int)(v1142)), (__int64)(v1141), (__int64)(v1140));
            v1156 = (unsigned int)(*(int*)((char*)((__int64)&lframe) + 80));
            if (v1156 != (unsigned int)0) {
                v1157 = (__int64)(v1011);
                v1158 = (unsigned int)(v1156);
                do {
                    v1159 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 64));
                    v1160 = (__int64)((__int64)&lframe + (__int64)16);
                    *(__int64*)((char*)((__int64)&lframe) + 16) = (__int64)(v1011);
                    v1161 = (__int64)(v1159 + v1157);
                    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange((__int64)(v1161), (__int64)(v1160));
                    v1175 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 16));
                    if (v1175 != (__int64)0) {
                        v1176 = (__int64)(*(__int64*)((char*)(v1175) + 768));
                        v1177 = (unsigned int)((int)(*(int*)BSUntypedPointerHandle_21_5_hNull));
                        v1178 = (unsigned int)(v1177);
                        if (v1176 != (__int64)0) {
                            v1178 = (unsigned int)(*(int*)((char*)(v1176) + 48));
                        }
                        v1179 = (__int64)(v1011);
                        v1180 = (__int64)((v1178 != (unsigned int)0) ? v1014 : v1179);
                        if (v1176 != (__int64)0) {
                            if (v1180 != (__int64)0) {
                                t35 = (int)((int)*(int*)((char*)(v1180) + 40) & (int)1023);
                                if (t35 == (int)0) {
                                    v_lh2 = (int)(v1177);
                                    goto L140d9019f;
                                }
                            }
                            v1181 = (__int64)((__int64)&v_lh2);
                            BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle((__int64)(v1181), (__int64)(v1180), (__int64)(v1176));
                            L140d9019f:;
                            v1195 = (__int64)(*(__int64*)((char*)(v1175) + 768));
                            v1196 = (__int64)((__int64)&v_lh2);
                            v1197 = (__int64)(v1175);
                            AIProcess_SetTarget((__int64)(v1195), (__int64)(v1197), (__int64)(v1196));
                        }
                        v1211 = (__int64)(v1175 + (__int64)32);
                        v1212 = (unsigned int)(v1012);
                        t43 = (__int64)((__int64)&*(int*)((char*)(v1211) + 8));
                        v1214 = (int)_InterlockedDecrement((long*)(t43));
                        t45 = (unsigned int)(v1214 & (unsigned int)1023);
                        if (t45 == (unsigned int)0) {
                            v1215 = (__int64)(*(__int64*)((char*)(v1211)));
                            ((vc1*)(v1211))->s1();
                        }
                    }
                    v1157 = (__int64)(v1157 + (__int64)4);
                    v1158 = (__int64)(v1158 - (__int64)1);
                } while (v1158 != (__int64)0);
                v1076 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 8));
            }
            if ((__int64)*(__int64*)((char*)((__int64)&lframe) + 64) != v1011) {
                v1230 = (__int64)((__int64)&lframe + (__int64)56);
                BSScrapArrayAllocator_Deallocate((__int64)(v1230));
                *(int*)((char*)((__int64)&lframe) + 80) = (int)((unsigned int)(v1011));
            }
            v1244 = (__int64)((__int64)&lframe + (__int64)80);
            BSTArrayBase_dtor((__int64)(v1244));
            v1258 = (__int64)(v1076 + (__int64)32);
            v1259 = (unsigned int)(v1012);
            t52 = (__int64)((__int64)&*(int*)((char*)(v1258) + 8));
            v1261 = (int)_InterlockedDecrement((long*)(t52));
            t54 = (unsigned int)(v1261 & (unsigned int)1023);
            if (t54 == (unsigned int)0) {
                v1262 = (__int64)(*(__int64*)((char*)(v1258)));
                ((vc2*)(v1258))->s1();
            }
            v1015 = (unsigned int)((int)(a3));
        }
    }
    L140d90220:;
    v1276 = (__int64)(*(__int64*)((char*)(v1013)));
    *(__int64*)((char*)((__int64)&lframe) + 24) = (__int64)(v1276);
    if (v1276 != (__int64)0) {
        t58 = (__int64)((__int64)&*(int*)((char*)(v1276)));
        t60 = (int)_InterlockedIncrement((long*)(t58));
    }
    v1277 = (__int64)((__int64)(a4));
    v1278 = (__int64)((__int64)(a1));
    v1279 = (__int64)((__int64)&lframe + (__int64)24);
    v1280 = (unsigned int)(v1015);
    v1281 = (__int64)(v1014);
    TESObjectREFR_AddBoundObjectItem((__int64)(v1281), (__int64)(v1278), (__int64)(v1279), (int)((int)(v1280)), (__int64)(v1277));
    v1295 = (__int64)((__int64)(*(__int64*)TESObjectREFR_pPlayerRefr));
    v1296 = (__int64)((__int64)(a1));
    if (v1014 == v1295) {
        if ((unsigned char)*(unsigned char*)((char*)(v1296) + 26) == (unsigned char)44) {
            std::atomic_signal_fence(std::memory_order_seq_cst); v1297 = (__int64)((__int64)(*(__int64*)pPlayer_2));
            v1298 = (__int64)(*(__int64*)((char*)(v1297) + 768));
            if (v1298 != (__int64)0) {
                v1299 = (unsigned int)((int)(*(int*)BGSEquipIndex_DEFAULT));
                v1304 = (__int64)AIProcess_GetCurrentAmmo((__int64)(v1298), (int)((int)(v1299)));
                v1296 = (__int64)((__int64)(a1));
                v1297 = (__int64)((__int64)(*(__int64*)pPlayer_2));
                v1295 = (__int64)((__int64)(*(__int64*)TESObjectREFR_pPlayerRefr));
            } else {
                v1304 = (__int64)(v1011);
            }
            if (v1304 == v1296) {
                v1313 = (__int64)(*(__int64*)((char*)(v1014)));
                v1314 = (unsigned int)((unsigned int)0);
                v1315 = (__int64)(v1014);
                v1320 = (__int64)((vc3*)(v1315))->s161((int)((int)(v1314)), (__int64)(v1295));
                v1329 = (unsigned int)((int)(*(int*)BGSEquipIndex_DEFAULT));
                v1330 = (unsigned int)((unsigned int)0);
                v1331 = (__int64)(v1320);
                v1332 = (__int64)(v1297);
                Actor_AdjustArrowsInQuiver((__int64)(v1332), (__int64)(v1331), (int)((int)(v1329)), (int)((int)(v1330)));
                v1296 = (__int64)((__int64)(a1));
                v1295 = (__int64)((__int64)(*(__int64*)TESObjectREFR_pPlayerRefr));
            }
        }
    }
    v1346 = (__int64)(*(__int64*)((char*)(v1014) + 768));
    if (v1346 != (__int64)0) {
        if ((unsigned char)*(unsigned char*)((char*)(v1296) + 26) == (unsigned char)44) {
            v1348 = (__int64)((__int64)&a1);
            v1349 = (__int64)((__int64)&lframe + (__int64)32);
            v1350 = (unsigned char)((unsigned char)43);
            *(__int64*)((char*)((__int64)&lframe) + 40) = (__int64)(v1348);
            v1351 = (__int64)((__int64)&lframe + (__int64)40);
            *(__int64*)((char*)((__int64)&lframe) + 48) = (__int64)(v1014);
            *(__int64*)((char*)((__int64)&lframe) + 32) = (__int64)(v1351);
            AIProcess_ForEachEquippedItem_lambda_407bcde5((__int64)(v1346), (unsigned char)(v1350), (__int64)(v1349));
            v1296 = (__int64)((__int64)(a1));
            v1295 = (__int64)((__int64)(*(__int64*)TESObjectREFR_pPlayerRefr));
        }
    }
    if (v1277 != (__int64)0) {
        v1365 = (unsigned int)(*(int*)((char*)(v1014) + 16));
        v1366 = (unsigned int)(v1365 >> (unsigned char)11);
        t86 = (unsigned char)((unsigned char)(v1366) & (unsigned char)1);
        if (t86 == (unsigned char)0) {
            v1367 = (__int64)(((unsigned char)*(unsigned char*)((char*)(v1277) + 26) == (unsigned char)65) ? v1277 : v1011);
            if (v1367 != (__int64)0) {
                v1368 = (unsigned int)(*(int*)((char*)(v1367) + 16));
                v1369 = (unsigned int)(v1368 >> (unsigned char)11);
                t90 = (unsigned char)((unsigned char)(v1369) & (unsigned char)1);
                if (t90 == (unsigned char)0) {
                    v1370 = (unsigned int)(*(unsigned char*)((char*)(v1296) + 26));
                    if (v1370 != (unsigned int)29) {
                        if (v1370 != (unsigned int)43) goto L140d9039d;
                        v1371 = (unsigned int)(*(int*)((char*)(v1296) + 680));
                        v1372 = (unsigned int)(v1371 >> (unsigned char)13);
                        t94 = (unsigned char)((unsigned char)(v1372) & (unsigned char)1);
                        if (t94 != (unsigned char)0) goto L140d9039d;
                    }
                    if (v1014 != v1295) {
                        if (v1277 != v1295) goto L140d9039d;
                    }
                    v1373 = (unsigned int)(*(int*)((char*)(v1014) + 720));
                    v1374 = (unsigned int)(v1373 >> (unsigned char)26);
                    t98 = (unsigned char)((unsigned char)(v1374) & (unsigned char)1);
                    if (t98 == (unsigned char)0) {
                        v1375 = (unsigned int)(*(int*)((char*)(v1367) + 720));
                        v1376 = (unsigned int)(v1375 >> (unsigned char)26);
                        t100 = (unsigned char)((unsigned char)(v1376) & (unsigned char)1);
                        if (t100 == (unsigned char)0) goto L140d9039d;
                    }
                    v1377 = (__int64)((v1014 != v1295) ? v1014 : v1367);
                    v1378 = (__int64)(*(__int64*)((char*)(v1377) + 768));
                    if (v1378 != (__int64)0) {
                        if ((unsigned char)*(unsigned char*)((char*)(v1378) + 223) <= (unsigned char)1) {
                            v1379 = (unsigned int)((int)577);
                            AIProcess_Set3DUpdateFlag((__int64)(v1378), (int)((int)(v1379)));
                        }
                    }
                }
            }
        }
    }
    L140d9039d:;
    v1393 = (__int64)(*(__int64*)((char*)(v1013)));
    if (v1393 != (__int64)0) {
        t109 = (__int64)((__int64)&*(int*)((char*)(v1393)));
        t111 = (int)_InterlockedDecrement((long*)(t109));
        if (t111 == (int)0) {
            v1397 = (__int64)(v1393);
            ExtraDataList_dtor((__int64)(v1397));
            if ((int)(*(int*)MemoryManager_Instance_uiinitFence) != (int)2) {
                v1411 = (__int64)((__int64)MemoryManager_Instance_uiinitFence);
                v1412 = (__int64)((__int64)MemoryManager_Instance_cbuffer);
                MemoryManager_UpdateInitState((__int64)(v1412), (__int64)(v1411));
            }
            v1426 = (__int64)((__int64)MemoryManager_Instance_cbuffer);
            v1427 = (unsigned int)((unsigned int)0);
            v1428 = (__int64)(v1393);
            MemoryManager_Deallocate((__int64)(v1426), (__int64)(v1428), (int)((int)(v1427)));
        }
    }
    return;
}
}   // namespace ns_Actor_AddObjecttoContainer

// @f4 0x140d90410
namespace ns_Actor_HasObjects {
void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);
void BSTArray_ForEach_HasObjectsFunctor(void* table, void* query);

struct PathQuery {
    void* object;
    int first;
    int second;
    void* fromSelf;
    int value;
    int result;
};

// Looks up a path under the object's lock and writes the value back.
// src: reasoned from the lock pair and the signed compare.
class PathingObject {
public:
    uint64_t unk00;
    bool Actor_HasObjects(void* object, int first, int second, int unused, int* value);
};

bool PathingObject::Actor_HasObjects(void* object, int first, int second, int unused, int* value) {
    (void)unused;
    void* fromSelf = *reinterpret_cast<void**>(reinterpret_cast<unsigned char*>(this) + 0x300);
    void* node = *reinterpret_cast<void**>(reinterpret_cast<unsigned char*>(this) + 0xf8);
    PathQuery query;
    query.object = object;
    query.first = first;
    query.second = second;
    query.fromSelf = fromSelf;
    query.value = *value;
    query.result = 0;
    if (node) {
        void* lock = reinterpret_cast<unsigned char*>(node) + 0x78;
        BSReadWriteLock_LockForRead(lock);
        BSTArray_ForEach_HasObjectsFunctor(reinterpret_cast<unsigned char*>(node) + 0x58, &query);
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
    *value = query.value;
    return query.result >= query.second;
}
}   // namespace ns_Actor_HasObjects

// @f4 0x140d905c0
namespace ns_Actor_CombatStateActiveChange {
extern "C" void BGSScene_EvaluateOutsideActorAction(void* self, void* obj, uint32_t a, uint32_t b);

extern "C" void Actor_CombatStateActiveChange(void* self, uint8_t flag)
{
    if (flag) {
        void** vtable = *reinterpret_cast<void***>(self);
        typedef void* (*GetFn)(void*);
        void* result = reinterpret_cast<GetFn>(vtable[0x2E0 / 8])(self);
        if (result != nullptr) {
            BGSScene_EvaluateOutsideActorAction(result, self, 1, 0);
        }
    }
}
}   // namespace ns_Actor_CombatStateActiveChange

// @f4 0x140d90600
namespace ns_Actor_CanAttackActor {
class Actor;
class CombatGroup;

extern Actor* pPlayer_2;
extern Actor* TESObjectREFR_pPlayerRefr;

struct ActorVTable
{
    uint8_t pad00[0x790];
    void* (*getCombatGroup)(Actor*);
};

struct Actor_140d90600
{
    void* vtable;
    uint8_t pad08[0x2c8];
    uint32_t flags;
};

bool Actor_IsInCombatantFaction(const Actor* object);
uint32_t CombatGroup_ForEachTargetT_lambda_ffaa2836(void* group, void* out, uint8_t arg);
bool Actor_GetShouldAttackActor(Actor* self, Actor* other, uint8_t flags);

class Actor
{
public:
    bool CanAttackActor(Actor* apActor);
};

// src: PC_PDB_2019 0x140d90600
bool Actor::CanAttackActor(Actor* apActor)
{
    if (apActor != 0 && apActor != this)
    {
        if (Actor_IsInCombatantFaction(this))
        {
            if (Actor_IsInCombatantFaction(apActor))
                goto return_true;
        }
        uint32_t flags = ((Actor_140d90600*)apActor)->flags;
        flags >>= 26;
        if ((uint8_t)flags & 1)
            goto return_true;
        if (apActor != pPlayer_2)
        {
            if (this != TESObjectREFR_pPlayerRefr)
            {
                uint32_t selfFlags = ((Actor_140d90600*)this)->flags;
                selfFlags >>= 26;
                if (!((uint8_t)selfFlags & 1))
                    goto tail;
            }
            ActorVTable* vt = *(ActorVTable**)apActor;
            void* group = vt->getCombatGroup(apActor);
            if (group != 0)
            {
                void* result;
                if (CombatGroup_ForEachTargetT_lambda_ffaa2836(group, &result, 0) == 0)
                    goto return_true;
            }
            if (Actor_GetShouldAttackActor(apActor, pPlayer_2, 255))
                goto return_true;
        }
    }
tail:
    if (!Actor_GetShouldAttackActor(this, apActor, 1))
        return false;
return_true:
    return true;
}
}   // namespace ns_Actor_CanAttackActor

// @f4 0x140d90bd0
namespace ns_Actor_ShouldAttackWithoutCrime {
struct ActorValueInfo;

struct ActorValue
{
    uint8_t pad00[0x10];
    const ActorValueInfo* pAggression;
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo* apInfo) const;
};

class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    uint8_t pad08[0x50];
};

class Actor;

extern "C" ActorValue& BSTSingletonImplicit_ActorValue_QInstance();
extern "C" bool ActorUtils_ShouldFrenziedAttack(Actor& arAttacker, const Actor& arTarget, bool& arShouldAttack);
extern "C" int32_t Actor_CalculateFactionFightReaction(Actor* apThis, Actor* apTarget, bool abIgnoreCrime);

class Actor : public TESObjectREFR, public ActorValueOwner
{
public:
    uint8_t pad60[0x3DC];
    uint32_t uiFlagsLow : 15;
    uint32_t bIsEssentialOrHostile : 1;
    uint32_t uiFlagsHigh : 16;

    bool IsHostileBit() const { return bIsEssentialOrHostile != 0; }
    bool ShouldAttackWithoutCrime(Actor* apActor);
};

// src: PC_PDB_2019 0x140d90bd0
bool Actor::ShouldAttackWithoutCrime(Actor* apActor)
{
    const ActorValueInfo* pAggression = BSTSingletonImplicit_ActorValue_QInstance().pAggression;
    int32_t iAggression = static_cast<int32_t>(GetActorValue(pAggression));
    if (iAggression == -1)
    {
        return false;
    }

    bool bShouldAttack = false;
    if (!ActorUtils_ShouldFrenziedAttack(*this, *apActor, bShouldAttack))
    {
        int32_t eReaction = Actor_CalculateFactionFightReaction(this, apActor, true);
        switch (iAggression)
        {
        case 0:
            if (eReaction == 1)
            {
                if (apActor->IsHostileBit())
                {
                    bShouldAttack = true;
                }
                return bShouldAttack;
            }
            break;
        case 1:
            if (eReaction == 1)
            {
                return true;
            }
            break;
        case 2:
            if (eReaction <= 1)
            {
                return true;
            }
            break;
        default:
            break;
        }
    }
    return bShouldAttack;
}
}   // namespace ns_Actor_ShouldAttackWithoutCrime

// @f4 0x140d90cc0
namespace ns_Actor_GetShouldHelp {
class HandleManager;
class BSHandleRefObject : public NiRefObject {
public:
  void Release() throw() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) &
          0x3ff))
      DeleteThis();
  }
};
template <class T> class NiPointer {
public:
  T *ptr;
  T *operator->() const { return ptr; }
  operator T *() const { return ptr; }
  NiPointer() throw() : ptr(0) {}

  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) throw() {
    if (ptr != value) {
      T *old = ptr;
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->Release();
    }
  }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) throw() { this->value = bits; }
  BSPointerHandle(const BSPointerHandle &h) throw() { this->value = h.value; }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

class Actor;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;

class ActorValueInfo;
class ActorValueOwner {
public:
  virtual ~ActorValueOwner();
  virtual float GetActorValue(const ActorValueInfo &) const throw();
};
class ActorValue {
public:
  ActorValueInfo *earlierValues[0x158 / 8];
  ActorValueInfo *pMORALITY;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char interfaces[0x58 - 0x30];
  ActorValueOwner actorValues;
};
class AIProcess {
public:
  ActorHandle GetCommandingActor() const throw();
};
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
class Actor : public TESObjectREFR {
public:
  char actorData[0x2d0 - 0x60];
  unsigned m_uFlags;
  char processState[0x300 - 0x2d4];
  AIProcess *pCurrentProcess;
  char references[0x384 - 0x308];
  ActorHandle hMyKiller;
  char controls[0x43c - 0x388];
  unsigned uiFlags;
  ActorHandle GetCommandingActor() const {
    if (pCurrentProcess)
      return pCurrentProcess->GetCommandingActor();
    return BSUntypedPointerHandle_21_5_hNull;
  }
  bool IsPlayerTeammate() const { return (m_uFlags >> 26) & 1; }
  bool IsCommanded() const { return (uiFlags & 0x10000) != 0; }
  struct Methods {
    void *formMethods[192];
    bool (*IsDead)(Actor *, bool) throw();
    void *actorMethods[254 - 193];
    bool (*IsInCombat)(Actor *) throw();
  };
  Methods *QMethods() { return *reinterpret_cast<Methods **>(this); }
  bool GetShouldHelp(Actor *apActor) throw();
};
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  // @f4-second-body 0x140023870
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->m_uiRefCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
class TESFaction;
class CombatManager;
extern Actor *pPlayer_2;
extern CombatManager *BSTSingletonSDMBase_pinstanceS_75;
extern class TESFaction *Actor_GetCrimeTrackingFaction(Actor const *self) throw();
extern bool TESFaction_IsPlayerResistingArrest(TESFaction *self) throw();
extern int AIProcess_GetNumberGuardsArresting(AIProcess const *self) throw();
extern bool AIProcess_GetIsAggressor(AIProcess const *self) throw();
extern bool CombatManager_GetHostileToActorsTargets(CombatManager *self, class Actor *apActor,
                          class Actor *apAttacker) throw();
extern class ActorValue &BSTSingletonImplicit_ActorValue_QInstance() throw();
extern bool Actor_GetHostileToActor(Actor *self, class Actor *apActor) throw();
extern bool Actor_IsInCombatWithActor(Actor const *self, class Actor *apActor) throw();
extern bool Actor_IsAngryWithPlayer(Actor *self) throw();
extern int Actor_GetActorAggression(Actor *self) throw();
extern int Actor_GetActorAssistance(Actor *self) throw();
extern int Actor_GetFactionFightReaction_Actor(Actor *self, class Actor *apActor) throw();

// src: PC_PDB_2019 0x140d90cc0
bool Actor::GetShouldHelp(Actor *apActor) throw() {
  bool bcrimecaused = false;
  if (!apActor)
    return false;
  if (apActor == this)
    return true;
  if (apActor->IsCommanded()) {
    const ActorHandle handle = apActor->GetCommandingActor();
    NiPointer<Actor> spowner;
    ActorManager::GetSmartPointer(handle, spowner);
    if (spowner.ptr)
      return GetShouldHelp(spowner.ptr);
  }
  if (IsCommanded()) {
    const ActorHandle handle = GetCommandingActor();
    NiPointer<Actor> spowner;
    ActorManager::GetSmartPointer(handle, spowner);
    if (spowner.ptr)
      return spowner->GetShouldHelp(apActor);
  }
  TESFaction *faction;
  if ((apActor == pPlayer_2 && (faction = Actor_GetCrimeTrackingFaction(this)) &&
       TESFaction_IsPlayerResistingArrest(faction)) ||
      (apActor->pCurrentProcess &&
       (AIProcess_GetNumberGuardsArresting(apActor->pCurrentProcess) > 0 ||
        (AIProcess_GetIsAggressor(apActor->pCurrentProcess) &&
         apActor->QMethods()->IsInCombat(apActor) &&
         !CombatManager_GetHostileToActorsTargets(BSTSingletonSDMBase_pinstanceS_75, this, apActor))))) {
    const ActorValueInfo *morality = BSTSingletonImplicit_ActorValue_QInstance().pMORALITY;
    if (actorValues.GetActorValue(*morality) > 0.0f)
      bcrimecaused = true;
  } else if (apActor->pCurrentProcess &&
             AIProcess_GetIsAggressor(apActor->pCurrentProcess) &&
             apActor->QMethods()->IsDead(apActor, false)) {
    const ActorValueInfo *morality = BSTSingletonImplicit_ActorValue_QInstance().pMORALITY;
    if (actorValues.GetActorValue(*morality) > 0.0f) {
      const ActorHandle handle = apActor->hMyKiller;
      NiPointer<Actor> spkiller;
      ActorManager::GetSmartPointer(handle, spkiller);
      bcrimecaused = spkiller.ptr && !Actor_GetHostileToActor(this, spkiller.ptr);
    }
  }
  if (!bcrimecaused && IsPlayerTeammate()) {
    if (apActor == pPlayer_2) {
      if (Actor_IsAngryWithPlayer(this))
        return false;
      else
        return true;
    }
    if (apActor->QMethods()->IsInCombat(apActor) &&
        (Actor_IsInCombatWithActor(apActor, pPlayer_2) || Actor_IsInCombatWithActor(apActor, this)))
      return false;
    return pPlayer_2->GetShouldHelp(apActor);
  }
  if (apActor->IsPlayerTeammate())
    return GetShouldHelp(pPlayer_2);
  bool bhelp = false;
  if (!bcrimecaused) {
    if (Actor_GetActorAggression(apActor) == 3)
      return false;
    int assistance = Actor_GetActorAssistance(this);
    int reaction = Actor_GetFactionFightReaction_Actor(this, apActor);
    switch (assistance) {
    case 1:
      if (reaction == 2)
        bhelp = true;
      break;
    case 2:
      if (reaction == 3 || reaction == 2)
        bhelp = true;
      break;
    }
  }
  return bhelp;
}
}   // namespace ns_Actor_GetShouldHelp

// @f4 0x140d91080
namespace ns_Actor_GetHostileToActor {
class TESAIForm {
public:
    bool HasAnAggroRadius() const;
    unsigned GetAggroRadius(unsigned aggression) const;
};

class TESNPC {
public:
    unsigned char unmodeledActorBase[0xf8];
    TESAIForm aiForm;
};

class TESPackage;

bool HasOptionalByteAt8Offset4B1(const unsigned char* const*);
bool HasOptionalByteAt10Offset575(const unsigned char* const*);

class ActorPackage {
public:
    BSSpinLock packageLock;
    TESPackage* package;
    unsigned char unmodeledPackageState[0x18];
    unsigned short modifiedInterruptFlag;
    bool AllowsAggro() const { return (modifiedInterruptFlag >> 6) & 1; }
};

class AIProcess {
public:
    ActorPackage* GetActorPackageThatIsRunning();

    ActorPackage* GetCurrentActorPackage() {
        return currentPackage.package ? &currentPackage : nullptr;
    }

    bool HasPlayerHostilityOverride() const { return HasOptionalByteAt8Offset4B1(processData); }
    bool HasAggroRadiusOverride() const { return HasOptionalByteAt10Offset575(processData); }

    const unsigned char* processData[3];
    ActorPackage currentPackage;
};

class ActorValueInfo;

class ActorValue {
public:
    ActorValueInfo* unmodeledValues[2];
    ActorValueInfo* aggression;
};

template <class T>
struct BSTSingletonImplicit {
    static T& QInstance();
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo&) const;
};

enum FIGHT_REACTION : int {
    kLastHostileReaction = 1
};

class ActorReferenceState {
public:
    virtual ~ActorReferenceState();
    unsigned char unmodeledReferenceState[0x50];
};

class Actor : public ActorReferenceState, public ActorValueOwner {
public:
    bool GetHostileToActor(Actor* other);
    bool IsInCombatWithActor(Actor* other) const;
    bool GetShouldAttackActor(Actor* other, char aggression);
    FIGHT_REACTION GetFactionFightReaction(Actor* other);

private:
    enum Flag : unsigned char { kCommanded = 1 };

    unsigned char unmodeledFormState[0x80];
    TESNPC* actorBase;
    unsigned char unmodeledActorState[0x218];
    AIProcess* currentProcess;
    unsigned char unmodeledProcessFlags[0x136];
    unsigned char actorFlags;
};

extern Actor* TESObjectREFR_pPlayerRefr;

// src: PC_PDB_2019 0x140d91080
bool Actor::GetHostileToActor(Actor* other) {
    bool hostile = false;
    if (IsInCombatWithActor(other) || GetShouldAttackActor(other, -1)) {
        hostile = true;
    } else if (other == TESObjectREFR_pPlayerRefr && currentProcess &&
               currentProcess->HasPlayerHostilityOverride()) {
        hostile = true;
    } else if (actorBase->aiForm.HasAnAggroRadius()) {
        const ActorValueInfo& aggression = *BSTSingletonImplicit<ActorValue>::QInstance().aggression;
        if (static_cast<int>(GetActorValue(aggression)) != -1 &&
            (actorBase->aiForm.GetAggroRadius(1) || actorBase->aiForm.GetAggroRadius(2)) &&
            static_cast<unsigned>(GetFactionFightReaction(other)) <= kLastHostileReaction &&
            (!currentProcess || !currentProcess->HasAggroRadiusOverride())) {
            ActorPackage* package = nullptr;
            if (currentProcess) {
                package = currentProcess->GetCurrentActorPackage();
                if (actorFlags & kCommanded) {
                    package = currentProcess->GetActorPackageThatIsRunning();
                }
            }
            if (!package || package->AllowsAggro()) {
                hostile = true;
            }
        }
    }
    return hostile;
}
}   // namespace ns_Actor_GetHostileToActor

// @f4 0x140d911d0
namespace ns_Actor_PopulateGraphProjectsToLoad {
char* BGSAnimationSystemUtils_GetProjectForActor();
void BSTArray_BSStaticStringT_260_BSScrapArrayAllocator_Add_char(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool Actor_PopulateGraphProjectsToLoad(char* arg0, char* arg1, char* arg2)
{
    char* result1 = BGSAnimationSystemUtils_GetProjectForActor();
    if (result1 != 0) {
        uint8_t value2 = *reinterpret_cast<uint8_t*>(result1);
        if (value2 != 0) {
            BSTArray_BSStaticStringT_260_BSScrapArrayAllocator_Add_char(arg2, result1);
            return true;
        }
        return false;
    }
    return false;
}
}   // namespace ns_Actor_PopulateGraphProjectsToLoad

// @f4 0x140d91210
namespace ns_Actor_InitiateTresPassPackage {
struct Actor;
struct TrespassPackage;
struct BGSScene;
struct AIProcess;
struct TESPackage;
struct ActorState;

inline bool bit3(unsigned int aFlags) { return ((aFlags >> 3) & 1) != 0; }
inline bool bit4(unsigned int aFlags) { return ((aFlags >> 4) & 1) != 0; }
inline bool bit12(unsigned int aFlags) { return ((aFlags >> 12) & 1) != 0; }

// Slots of the Actor virtual table used here. // src: PDB 1.10.155
struct ActorVTbl
{
	char pad0[0x2e0];
	BGSScene* (*GetCurrentScene)(Actor*);                                   // 0x2e0
	char pad1[0x600 - 0x2e0 - 8];
	bool (*IsDead)(Actor*, bool);                                           // 0x600
	char pad2[0x7d0 - 0x600 - 8];
	bool (*PutCreatedPackage)(Actor*, TrespassPackage*, bool, bool, bool);  // 0x7d0
	char pad3[0x7f0 - 0x7d0 - 8];
	bool (*IsInCombat)(Actor*);                                             // 0x7f0
};

struct ActorStateVTbl
{
	char pad0[0x120];
	int (*DoGetSitSleepState)(ActorState*); // 0x120
};

struct ActorState
{
	void* vtable;
};

struct AIProcess
{
	char pad0[0x20];
	TESPackage* pPackage; // 0x20
};

struct TESPackage
{
	char pad0[0x24];
	unsigned char cPackType; // 0x24
};

struct BGSScene
{
	char pad0[0x28];
	unsigned int Flags; // 0x28
	char pad1[0xb8 - 0x28 - 4];
	unsigned int uiFlags; // 0xb8
};

struct Actor
{
	bool InitiateTresPassPackage(TrespassPackage* apPack); // src: PC_PDB_2019 0x140d91210

	void* vtable; // 0x000
	char pad0[0xb8 - 8];
	void* pParentCell; // 0x0b8
	char pad1[0xe0 - 0xb8 - 8];
	void* pObjectReference; // 0x0e0
	char pad2[0x128 - 0xe0 - 8];
	ActorState actorState; // 0x128
	char pad3[0x2d0 - 0x128 - sizeof(ActorState)];
	unsigned int m_uFlags; // 0x2d0
	char pad4[0x300 - 0x2d0 - 4];
	AIProcess* pCurrentProcess; // 0x300
	char pad5[0x43c - 0x300 - 8];
	unsigned int uiFlags; // 0x43c
};

struct TESForm
{
	char pad0[0x1a];
	unsigned char cFormType; // 0x1a
};

struct TrespassPackage
{
	char pad0[0xd0];
	TESForm* pOwner; // 0x0d0
	char pad1[0xe0 - 0xd0 - 8];
	int iNumberActors; // 0x0e0
};

extern bool Actor_IsFleeing(Actor*);
extern bool TESObjectCELL_IsActorCellOwner(void* aCell, Actor* aRefr);
extern bool Actor_HasFactionThatCaresAboutCrime(Actor* aActor, TESForm* aFaction);
extern void AIProcess_ClearRunOncePackage(AIProcess* aProcess, Actor& aActor);
extern void AIProcess_ClearActionHeadTrackTarget(AIProcess* aProcess, Actor* aActor, bool aValue);
extern TESPackage* AIProcess_GetPackageThatIsRunning_AIProcess_2(AIProcess* aProcess);
extern void Actor_EndInterruptPackage(Actor* aActor, bool aValue);
extern void AIProcess_ComputeLastTimeProcessed(AIProcess* aProcess);
extern void AIProcess_SavePackageToExtraData(AIProcess* aProcess, Actor* aActor);
extern void AIProcess_SetProcedureIndexRunning(AIProcess* aProcess, int aIndex);
extern bool TESPackage_IsInterruptPackage(TESPackage* aPackage);

bool Actor::InitiateTresPassPackage(TrespassPackage* apPack) // src: PC_PDB_2019 0x140d91210
{
	Actor* aActor = this;
	if (((ActorVTbl*)aActor->vtable)->IsInCombat(aActor)
		|| ((ActorVTbl*)aActor->vtable)->IsDead(aActor, false)
		|| (aActor->pCurrentProcess != nullptr
			&& aActor->pCurrentProcess->pPackage != nullptr
			&& aActor->pCurrentProcess->pPackage->cPackType == 21)
		|| Actor_IsFleeing(aActor)
		|| bit12(aActor->uiFlags)
		|| (apPack != nullptr && apPack->iNumberActors > 1))
		return false;

	if (bit3(aActor->m_uFlags))
	{
		BGSScene* scene = ((ActorVTbl*)aActor->vtable)->GetCurrentScene(aActor);
		if (scene == nullptr || !bit4(scene->uiFlags))
			return false;
		scene->Flags |= 0x100000u;
	}

	ActorState* state = &aActor->actorState;
	int sitSleepState = ((ActorStateVTbl*)state->vtable)->DoGetSitSleepState(state);
	if ((unsigned int)sitSleepState > 7)
		return false;
	if ((sitSleepState != 0 && sitSleepState != 3 && sitSleepState != 7) || apPack == nullptr)
		return false;

	TESForm* owner = apPack->pOwner;
	bool result = false;
	if (owner->cFormType == 45 && owner == aActor->pObjectReference)
		result = true;
	else if (TESObjectCELL_IsActorCellOwner(aActor->pParentCell, aActor))
		result = true;
	else
		result = Actor_HasFactionThatCaresAboutCrime(aActor, owner);
	if (!result)
		return result;

	AIProcess_ClearRunOncePackage(aActor->pCurrentProcess, *aActor);
	AIProcess_ClearActionHeadTrackTarget(aActor->pCurrentProcess, aActor, true);

	AIProcess* process = aActor->pCurrentProcess;
	if (process != nullptr && AIProcess_GetPackageThatIsRunning_AIProcess_2(process) != nullptr)
	{
		TESPackage* running = nullptr;
		AIProcess* cur = aActor->pCurrentProcess;
		if (cur != nullptr)
			running = AIProcess_GetPackageThatIsRunning_AIProcess_2(cur);
		if (TESPackage_IsInterruptPackage(running))
			Actor_EndInterruptPackage(aActor, false);
	}

	AIProcess_ComputeLastTimeProcessed(aActor->pCurrentProcess);
	AIProcess_SavePackageToExtraData(aActor->pCurrentProcess, aActor);
	((ActorVTbl*)aActor->vtable)->PutCreatedPackage(aActor, apPack, false, false, false);
	++apPack->iNumberActors;
	AIProcess_SetProcedureIndexRunning(aActor->pCurrentProcess, 0);
	return true;
}
}   // namespace ns_Actor_InitiateTresPassPackage

// @f4 0x140d928f0
namespace ns_Actor_VoiceSoundFunctionEx {
class AIProcess;
class Actor;
class BGSScene;
class BGSSoundOutput;
class BSISoundOutputModel;
class BGSSoundDescriptorForm;
class DialogueItem;
class ExtraDataList;
class NiAVObject;
class TESTopic;
class TESTopicInfo;
class PlayerCamera;
class SubtitleManager;
class BSFixedStringCS : public BSFixedString {};
template<unsigned Bits, unsigned AgeBits> class BSUntypedPointerHandle { public: unsigned value; };
template<class T, class B> class BSPointerHandle : public B {
public:
    BSPointerHandle(const BSPointerHandle& other) { this->value = other.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > ObjectHandle;
class BSSoundHandle { public: unsigned uiID; bool bAssumeSuccess; char eState; };
class TESObjectREFR : public TESForm {
public:
    struct Methods {
        void* formAndReference[92];
        BGSScene* (*GetCurrentScene)(TESObjectREFR*);
        void* sceneAndDialogue[4];
        void (*SetDialogueWithPlayer)(TESObjectREFR*, bool);
        void* reference3D[42];
        NiAVObject* (*Get3D)(TESObjectREFR*);
    };
    const Methods& MethodsOf() { return **reinterpret_cast<const Methods* const*>(this); }
    ObjectHandle GetHandle();
    char referenceState[0xd0-sizeof(TESForm)];
    NiPoint3 position;
    char referenceData[0x100-0xdc];
    ExtraDataList* extraList;
};
class Actor : public TESObjectREFR {
public:
    char actorState[0x2d0-sizeof(TESObjectREFR)];
    unsigned m_uFlags;
    char processState[0x300-0x2d4];
    AIProcess* pCurrentProcess;
    char voiceState[0x38c-0x308];
    float fVoiceTimer, fVoiceLengthTotal;
    bool TestFlag(unsigned bit) const { return (m_uFlags >> bit) & 1; }
    void VoiceSoundFunctionEx(BSSoundHandle&, TESTopic*, Actor*, BGSSoundOutput*, bool, bool, bool);
    BSSoundHandle PlayASound(const BGSSoundDescriptorForm&, bool);
    static void SayToCallBack(void*, bool);
};
class TESTopicInfo : public TESForm {
public:
    TESTopic* pParentTopic;
    class TESGlobal* pResetGlobal;
    TESTopicInfo* pDataInfo;
    void* objConditions;
    unsigned short iInfoIndex;
    unsigned char ucSubtitlePriority;
    bool bSaidOnce;
    unsigned short infoFlags;
    bool HasFlag(unsigned bit) const { return (infoFlags >> bit) & 1; }
};
class DialogueResponse {
public:
    BSFixedStringCS cText;
    class BGSKeyword* pAnimFaceArchType;
    unsigned short uiPercent;
    BSFixedString strVoice;
    class TESIdleForm *pSpeakerIdle, *pListenIdle;
    BGSSoundDescriptorForm* pVoiceSound;
};
class DialogueItem {
public:
    struct Responses : BSTArrayHeapAllocator, BSTArrayBase {} lResponses;
    TESTopicInfo* pInfo;
    TESTopic* pTopic;
};
class BSISoundOutputModel { public: virtual ~BSISoundOutputModel(); };
class BGSSoundOutput : public TESForm, public BSISoundOutputModel {
public:
    char outputState[0x18];
    unsigned char outputFlags;
};
class BGSDefaultObjectManager : public TESForm { public: BGSSoundOutput* defaultObjects[194]; };
class BSAudioManager;
class BSAudio;
namespace BSResource { struct ID { unsigned file, extension, uiDir; ID(const char*); }; }
extern BSAudioManager& BSAudioManager_QInstance();
extern void TESObjectREFR_SetSayToTopicInfo(TESObjectREFR*, DialogueItem*, BGSSoundOutput*, bool);
extern BGSScene* TESTopicInfo_RunResult(TESTopicInfo*, int, ObjectHandle, bool);
extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_6;
extern SubtitleManager* BSTSingletonSDMBase_pinstanceS_38;
extern class DialogueItem * TESTopic_CreateDialogueItem(TESTopic *self, class TESObjectREFR * apSpeaker, class TESObjectREFR * apTarget, class TESTopicInfo * apInfo, class TESTopic * apPreviousTopic, void * apConversationList);
extern void TESObjectREFR_SetSayToTopic(TESObjectREFR *self, class TESTopic * apTopic);
extern class BGSSoundOutput * TESTopicInfo_GetSoundOutputModel(TESTopicInfo const *self);
extern class BGSSoundOutput * ExtraDataList_GetSoundOutputOverride(ExtraDataList *self);
extern bool DialogueItem_FirstResponse(DialogueItem *self);
extern class DialogueResponse * DialogueItem_GetCurrentResponse(DialogueItem const *self);
extern char const * BSFixedString_QString(BSFixedString const *self);
extern class BGSDefaultObjectManager & BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
extern char const * BSResource_PrepareName(char * apBuffer, unsigned int auiBufferSize, char const * apName, char const * apPrefix);
extern void BSAudioManager_GetSoundHandleByFile(BSAudioManager *self, class BSSoundHandle & arHandle, void * arFile, unsigned int auiUsageFlags, unsigned char aucPriority, char const * apDebugString);
extern void BSSoundHandle_SetOutputModel(BSSoundHandle *self, class BSISoundOutputModel const * apOutputModel);
extern bool BSSoundHandle_SetPosition(BSSoundHandle *self, class NiPoint3 const & arPos);
extern void BSSoundHandle_SetObjectToFollow(BSSoundHandle *self, class NiAVObject * apObj);
extern bool PlayerCamera_QCameraEquals(PlayerCamera const *self, unsigned int auiState);
extern void ActorSounds_ApplyVoiceEffects(class Actor const & arActor, class BSSoundHandle & arVoice, bool aFirstPerson);
extern void TESAudio_CategorizeVoice(class TESObjectREFR & arSpeaker, class BSSoundHandle & arVoiceHandle, class BGSScene * apScene, class TESTopic * apTopic, class BGSSoundOutput const * apOutputModel);
extern bool BSSoundHandle_Play(BSSoundHandle *self);
extern void AIProcess_SetSoundHandle(AIProcess *self, int aeType, class BSSoundHandle const & aSound);
extern unsigned __int64 BSSoundHandle_GetDuration(BSSoundHandle const *self);
extern void SubtitleManager_ShowSubtitle(SubtitleManager *self, class TESObjectREFR * apSpeaker, class BSFixedStringCS const & arSubtitleText, class TESTopicInfo * apTopicInfo, bool aSpokenToPlayer);
extern const char string_88[];
struct SoundPath {
    char buffer[260];
    const char* name;
    explicit SoundPath(const char* file) : name(BSResource_PrepareName(buffer, sizeof(buffer), file, string_88)) {}
};

// src: PC_PDB_2019 0x140d928f0
void Actor::VoiceSoundFunctionEx(BSSoundHandle& arOutHandle, TESTopic* apTopic, Actor* apTarget,
    BGSSoundOutput* apOutputModel, bool abNeverSubtitle, bool abForceCorrectDuration, bool abSayTo) {
    DialogueItem* item = TESTopic_CreateDialogueItem(apTopic, this, apTarget, 0, 0, 0);
    MethodsOf().SetDialogueWithPlayer(this, false);
    TESObjectREFR_SetSayToTopic(this, apTopic);
    if (!item) return;
    TESTopicInfo* info = item->pInfo;
    TESObjectREFR_SetSayToTopicInfo(this, item, apOutputModel, false);
    if (info) {
        TESTopicInfo_RunResult(info, 0, GetHandle(), false);
        if (!apOutputModel) {
            if (info->HasFlag(13) || (info->pDataInfo && info->pDataInfo->HasFlag(13)))
                apOutputModel = TESTopicInfo_GetSoundOutputModel(info);
            if (!apOutputModel) apOutputModel = ExtraDataList_GetSoundOutputOverride(extraList);
        }
    }
    DialogueItem_FirstResponse(item);
    DialogueResponse* response = DialogueItem_GetCurrentResponse(item);
    if (response) {
        if (response->pVoiceSound && TestFlag(7)) {
            PlayASound(*response->pVoiceSound, true);
            m_uFlags &= ~0x80u;
        } else if (TestFlag(7)) {
            if (BSFixedString_QString(&response->strVoice)) {
                if (!apOutputModel) {
                    int index = MethodsOf().Get3D(this) ? 192 : 193;
                    apOutputModel = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance().defaultObjects[index];
                }
                SoundPath path(BSFixedString_QString(&response->strVoice));
                BSResource::ID fileID(path.name);
                BSAudioManager_GetSoundHandleByFile(&BSAudioManager_QInstance(), arOutHandle, &fileID, 16, 128, BSFixedString_QString(&response->strVoice));
                BSSoundHandle_SetOutputModel(&arOutHandle, apOutputModel);
                if (apOutputModel->outputFlags & 1) {
                    BSSoundHandle_SetPosition(&arOutHandle, position);
                    BSSoundHandle_SetObjectToFollow(&arOutHandle, MethodsOf().Get3D(this));
                }
                ActorSounds_ApplyVoiceEffects(*this, arOutHandle, PlayerCamera_QCameraEquals(BSTSingletonSDMBase_pinstanceS_6, 0));
                TESTopic* topic = item->pTopic;
                TESAudio_CategorizeVoice(*this, arOutHandle, MethodsOf().GetCurrentScene(this), topic, apOutputModel);
                BSSoundHandle_Play(&arOutHandle);
                m_uFlags &= ~0x100u;
                AIProcess_SetSoundHandle((&pCurrentProcess)[0], 0, arOutHandle);
                fVoiceLengthTotal = fVoiceTimer = static_cast<float>(BSSoundHandle_GetDuration(&arOutHandle)) * 0.001f;
            } else if (info && abSayTo)
                SayToCallBack(reinterpret_cast<void*>(static_cast<size_t>(iFormID)), true);
        }
        if (!abNeverSubtitle)
            SubtitleManager_ShowSubtitle(BSTSingletonSDMBase_pinstanceS_38, this, response->cText, info, info && info->ucSubtitlePriority == 3);
    }
}
}   // namespace ns_Actor_VoiceSoundFunctionEx

// @f4 0x140d93bf0
namespace ns_Actor_PlayListenIdle {
class Actor;
class TESIdleForm;

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

protected:
    volatile long refCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount() {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

class TESForm {
public:
    virtual ~TESForm();

private:
    char formData[0x18];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

struct SmartPtr {
    SmartPtr() : object(nullptr) {}
    TESObjectREFR* object;
};

bool ResolveHandle(const uint32_t* handle, SmartPtr& result);

inline TESObjectREFR* ResolveTarget(const ObjectRefHandle& handle) {
    SmartPtr result;
    ResolveHandle(&handle.value, result);
    return result.object;
}

enum DEFAULT_OBJECT { kDefaultListenIdle = 0x54 };

class BGSIdleCollection;

class AIProcess {
public:
    enum HEAD_TRACK_TYPE { kHeadTrackDialogueListen = 1 };

    void SetPickNewIdle(bool pickNewIdle);
    ObjectRefHandle GetCurrentHeadTrackTarget(HEAD_TRACK_TYPE type) const;
    bool SetupSpecialIdle(Actor& actor, DEFAULT_OBJECT idleType, TESIdleForm* idle, bool force, TESObjectREFR* target);
};

class TESPackage {
public:
    char packageData[0x48];
    BGSIdleCollection* pIdleCollection;
};

extern "C" TESPackage* AIProcess_GetPackageThatIsRunning_AIProcess_2(const AIProcess* process);

class Actor {
public:
    void PlayListenIdle(TESIdleForm* idle);

private:
    char actorData[0x300];
    AIProcess* pCurrentProcess;
};

// src: PC_PDB_2019 0x140d93bf0
void Actor::PlayListenIdle(TESIdleForm* idle) {
    bool useDefaultIdle = true;
    if (pCurrentProcess) {
        const TESPackage* package = AIProcess_GetPackageThatIsRunning_AIProcess_2(pCurrentProcess);
        if (package && package->pIdleCollection)
            useDefaultIdle = false;
        if (idle || useDefaultIdle) {
            pCurrentProcess->SetPickNewIdle(true);
            TESObjectREFR* const target =
                ResolveTarget(pCurrentProcess->GetCurrentHeadTrackTarget(AIProcess::kHeadTrackDialogueListen));
            pCurrentProcess->SetupSpecialIdle(*this, kDefaultListenIdle, idle, true, target);
            if (target)
                target->DecRefCount();
        }
    }
}
}   // namespace ns_Actor_PlayListenIdle

// @f4 0x140d94090
namespace ns_Actor_HeavyBreath {
struct RelatedObject {
    uint8_t unk00[0xb0];
    void* unkB0;
    uint32_t flags;
};

struct FlagsObject {
    uint8_t unk00[0x28];
    uint32_t flags;
};

struct Object {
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
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual void unk250();
    virtual void unk258();
    virtual void unk260();
    virtual void unk268();
    virtual bool unk270();
    virtual void unk278();
    virtual void unk280();
    virtual void unk288();
    virtual void unk290();
    virtual void unk298();
    virtual void unk2a0();
    virtual void unk2a8();
    virtual void unk2b0();
    virtual void unk2b8();
    virtual void unk2c0();
    virtual void unk2c8();
    virtual void unk2d0();
    virtual void unk2d8();
    virtual RelatedObject* unk2e0();

    uint8_t unused08[0x2c8];
    uint32_t flags;
    uint8_t unused2d4[0x2c];
    void* target;
};

extern void* TESObjectREFR_pPlayerRefr;
extern void* pPlayer_2;

bool BGSScene_QPlayerDialogueScene(void* arg);
bool PlayerCharacter_IsHolotapePlaying(void* arg, uint32_t value);
FlagsObject* PlayerCharacter_QHoloTapeScene(void* arg);
void AIProcess_QueueDialogueToSay(void* target, Object* self, uint32_t a, uint32_t b, uint64_t c, uint64_t d);

void Actor_HeavyBreath(Object* self, uint32_t arg, bool flag)
{
    if (self->unk2e0() != 0)
    {
        RelatedObject* related = self->unk2e0();
        bool blocked;
        if (related->unkB0 != 0)
            blocked = BGSScene_QPlayerDialogueScene(related->unkB0);
        else
            blocked = ((uint8_t)(related->flags >> 5) & 1) != 0;
        if (blocked)
            return;
    }

    if (self == TESObjectREFR_pPlayerRefr)
    {
        if (PlayerCharacter_IsHolotapePlaying(pPlayer_2, 0))
        {
            FlagsObject* flagsObj = PlayerCharacter_QHoloTapeScene(pPlayer_2);
            if (((uint8_t)(flagsObj->flags >> 2) & 1) == 0)
                return;
        }
    }

    self->flags |= 0x1000000;
    if (self->target != 0)
    {
        if (!self->unk270() || flag)
            AIProcess_QueueDialogueToSay(self->target, self, 7, arg, 0, 0);
    }
}
}   // namespace ns_Actor_HeavyBreath

// @f4 0x140d94650
namespace ns_Actor_SetChaseBip {
extern "C" void* AIProcess_GetCharController(void* self);

extern "C" void Actor_SetChaseBip(void* self, uint8_t flag)
{
    void* obj = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x300);
    if (obj == nullptr) {
        return;
    }
    uint8_t* result = static_cast<uint8_t*>(AIProcess_GetCharController(obj));
    if (result == nullptr) {
        return;
    }
    uint32_t* field = reinterpret_cast<uint32_t*>(result + 0x300);
    if (flag != 0) {
        *field |= 0x800U;
    } else {
        *field &= 0xFFFFF7FFU;
    }
}
}   // namespace ns_Actor_SetChaseBip

// @f4 0x140d946a0
namespace ns_Actor_EndDialogue {
extern __declspec(thread) unsigned etMemContextS_2;
struct MemoryContext {
  unsigned saved;
  MemoryContext(unsigned id) : saved(etMemContextS_2) { etMemContextS_2 = id; }
  ~MemoryContext() { etMemContextS_2 = saved; }
};
class Actor;
class BSHandleRefObject : public NiRefObject {
public:
  void Release() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) &
          0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  template <class H>
  explicit NiPointer(
      const H &handle) throw(); // Q14: nonthrowing during dialogue cleanup
  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned I, unsigned A> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class H> class BSPointerHandle : public H {
public:
  BSPointerHandle(unsigned bits = 0) { value = bits; }
  BSPointerHandle(const BSPointerHandle &rhs) { value = rhs.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;
class HandleManager;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class M> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> H;
  static bool GetSmartPointer(H &handle, NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (out.ptr->m_uiRefCount >> 11) != index) {
        handle.value = 0;
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
  static bool GetSmartPointer(const H &handle, NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (out.ptr->m_uiRefCount >> 11) != index) {

        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
class TESPackage : public TESForm {
public:
  struct {
    unsigned iFlags;
    char cPackType;
  } PackData;
};
class DialoguePackage : public TESPackage {
public:
  ActorHandle
  GetActorStartedConversation() throw(); // Q14: nonthrowing during dialogue cleanup
  ActorHandle
  GetTargetOfConversation() throw(); // Q14: nonthrowing during dialogue cleanup
};
class AIProcess {
public:
  char state[0x18];
  struct {
    void *data;
    TESPackage *pPackage;
  } CurrentPackage;
  void ClearDialogHeadTrackTarget(
      Actor *, bool) throw(); // Q14: nonthrowing during dialogue cleanup
  void
  ClearLipAnim(Actor *) throw(); // Q14: nonthrowing during dialogue cleanup
  bool
  StopCurrentIdle(Actor &, bool,
                  bool) throw(); // Q14: nonthrowing during dialogue cleanup
  void ClearRunOncePackage(
      Actor &) throw(); // Q14: nonthrowing during dialogue cleanup
  void LoadPackageFromExtraData(
      Actor *) throw(); // Q14: nonthrowing during dialogue cleanup
  enum HEAD_TRACK_TYPE { DialogueTarget = 3 };
  ObjectRefHandle GetCurrentHeadTrackTarget(HEAD_TRACK_TYPE) const
      throw(); // Q14: nonthrowing during dialogue cleanup
  void SetDefaultHeadTrackTarget(
      Actor *,
      TESObjectREFR *) throw(); // Q14: nonthrowing during dialogue cleanup
};
extern TESPackage *
AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(AIProcess *) throw(); // Q14: nonthrowing during dialogue cleanup
class Actor : public TESObjectREFR {
public:
  char actorState[0x2d4 - sizeof(TESObjectREFR)];
  float fUpdateTargetTimer;
  char packageState[0x300 - 0x2d8];
  AIProcess *pCurrentProcess;
  char processState[0x43c - 0x308];
  unsigned uiFlags;
  bool TestBit(unsigned bit) const { return ((uiFlags >> bit) & 1) != 0; }
  virtual void EndDialogue();
};
class PlayerCharacter : public Actor {
public:
  char playerState[0x9f8 - sizeof(Actor)];
  DialoguePackage *pClosestConversation;
};
template <class T>
template <class H>
NiPointer<T>::NiPointer(const H &handle) throw() : ptr(0) {
  BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle,
                                                                     *this);
}
extern PlayerCharacter *pPlayer_2;
// src: PC_PDB_2019 0x140d946a0
void Actor::EndDialogue() {
  MemoryContext context(0x72);
  if (!pCurrentProcess)
    return;
  bool runOnce = true;
  TESPackage *package = AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(pCurrentProcess);
  if (!package || package->PackData.cPackType != 0x1c) {
    runOnce = false;
    package = pCurrentProcess->CurrentPackage.pPackage;
  }
  if (package && package->PackData.cPackType == 0x1c) {
    DialoguePackage *dialogue = static_cast<DialoguePackage *>(package);
    ActorHandle htaract = dialogue->GetActorStartedConversation();
    ActorHandle hconact = dialogue->GetTargetOfConversation();
    NiPointer<Actor> sptaract;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
        htaract, sptaract);
    NiPointer<Actor> spconact;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
        hconact, spconact);
    if (this == spconact.ptr && sptaract.ptr->pCurrentProcess &&
        sptaract.ptr->pCurrentProcess->CurrentPackage.pPackage == package)
      return;
    if (package == pPlayer_2->pClosestConversation)
      pPlayer_2->pClosestConversation = 0;
    pCurrentProcess->ClearDialogHeadTrackTarget(this, true);
    if (TestBit(4))
      uiFlags &= ~16u;
    fUpdateTargetTimer = 1.0f;
    pCurrentProcess->ClearLipAnim(this);
    pCurrentProcess->StopCurrentIdle(*this, false, true);
    if (runOnce)
      pCurrentProcess->ClearRunOncePackage(*this);
    else
      pCurrentProcess->LoadPackageFromExtraData(this);
  } else if (pCurrentProcess) {
    NiPointer<TESObjectREFR> spdialogHeadTarget(
        pCurrentProcess->GetCurrentHeadTrackTarget(AIProcess::DialogueTarget));
    pCurrentProcess->ClearDialogHeadTrackTarget(this, true);
    pCurrentProcess->SetDefaultHeadTrackTarget(this, spdialogHeadTarget.ptr);
    fUpdateTargetTimer = 1.0f;
  }
}
}   // namespace ns_Actor_EndDialogue

// @f4 0x140d94950
namespace ns_Actor_SetUpTalkingActivatorActor {
void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(uint32_t*, char*);
void AIProcess_SetTarget(char*, char*, uint32_t*);
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* Actor_SetUpTalkingActivatorActor(char* arg0, char* arg1)
{
    uint32_t out1;
    char* value1 = *reinterpret_cast<char**>(arg1);
    (*reinterpret_cast<void (***)(char*, uint32_t)>(arg1))[13](arg1, 0x80000000);
    uint32_t value3 = *reinterpret_cast<uint32_t*>((arg1 + 0x28));
    if ((value3 & 0x3FF) == 0) {
        uint32_t value5 = BSUntypedPointerHandle_21_5_hNull;
        out1 = value5;
    } else {
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&out1, arg1);
    }
    char* value7 = *reinterpret_cast<char**>((arg0 + 0x300));
    AIProcess_SetTarget(value7, arg0, &out1);
    return arg1;
}
}   // namespace ns_Actor_SetUpTalkingActivatorActor

// @f4 0x140d956f0
namespace ns_Actor_InitiateFlee {
class AIProcess;
class Actor;
class BGSScene;
class ExtraDataList;
class PackageLocation;
class PackageTarget;
class TESFaction;
class TESObjectCELL;
class TESObjectREFR;
class TESPackage;

extern __declspec(thread) unsigned etMemContextS_2;
class MemoryContext {
  unsigned previous;

public:
  MemoryContext(unsigned context) : previous(etMemContextS_2) {
    etMemContextS_2 = context;
  }
  ~MemoryContext() { etMemContextS_2 = previous; }
};

struct BSHandleRefObject : public NiRefObject {
  void ReleaseHandle() {
    unsigned count =
        _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(count & 0x3ff))
      DeleteThis();
  }
};
template <class T> class NiPointer {
public:
  NiPointer &operator=(T *obj) {
    T *old = m_pObject;
    if (old != obj) {
      if (obj)
        obj->IncRefCount();
      m_pObject = obj;
      if (old)
        old->ReleaseHandle();
    }
    return *this;
  }
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->ReleaseHandle();
  }
  operator T *() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle();
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned iBits;
};

extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;
template <int I, int J>
BSUntypedPointerHandle<I, J>::BSUntypedPointerHandle()
    : iBits(BSUntypedPointerHandle_21_5_hNull.iBits) {}

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle() {}
  template <class U>
  BSPointerHandle &operator=(const BSPointerHandle<U, Handle> &rhs) {
    this->iBits = rhs.iBits;
    return *this;
  }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager
    : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5>> {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef T ObjectType;
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> HandleType;
  static bool GetSmartPointer(const HandleType &, NiPointer<T> &) throw();
  static HandleType GetHandle(T *p) throw();
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned int)spSmartPointerOut.m_pObject->m_uiRefCount >> 11) !=
            iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

template <class Interface>
class BSPointerHandleSmartPointer
    : public NiPointer<typename Interface::ObjectType> {
public:
  BSPointerHandleSmartPointer(typename Interface::HandleType aHandle) {
    Interface::GetSmartPointer(aHandle, *this);
  }
};
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefManager;
typedef BSPointerHandleSmartPointer<RefManager> RefSmartPointer;

extern void PackageLocation_SetLocReference(PackageLocation *self, TESObjectREFR *apRef) throw();
extern void TESPackage_SetPackageLocation(TESPackage *self,
                          const PackageLocation *apPackLoc) throw();
extern void TESPackage_SetPackageTarget(TESPackage *self, PackageTarget *apPackTarg) throw();
extern void AIProcess_ComputeLastTimeProcessed(AIProcess *self) throw();
extern PackageLocation *PackageLocation_ctor_void(PackageLocation *self) throw();
extern PackageTarget *PackageTarget_ctor_void(PackageTarget *self) throw();
extern void PackageTarget_dtor(PackageTarget *self) throw();
extern void PackageLocation_dtor(PackageLocation *self) throw();

class PackageLocation {
public:
  void *vtable;
  char data[0x18];
  PackageLocation() { PackageLocation_ctor_void(this); }
  ~PackageLocation() { PackageLocation_dtor(this); }
};

class PackageTarget {
public:
  char data[0x18];
  PackageTarget() { PackageTarget_ctor_void(this); }
  ~PackageTarget() { PackageTarget_dtor(this); }
};

class TESPackage {
public:
  virtual ~TESPackage();
  char form[0x18];
  unsigned uiPackFlags;
  char cPackType;
  char packData[0x40 - 0x25];
  PackageTarget *pPackTarg;
  char more[0xc0 - 0x48];
  int eProcedureType;
  unsigned uiRefCount;
};

class AIProcess {
public:
  TESPackage *GetPackageThatIsRunning() throw();
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  virtual void RefMethod74();
  virtual void RefMethod75();
  virtual void RefMethod76();
  virtual void RefMethod77();
  virtual void RefMethod78();
  virtual void RefMethod79();
  virtual void RefMethod80();
  virtual void RefMethod81();
  virtual void RefMethod82();
  virtual void RefMethod83();
  virtual void RefMethod84();
  virtual void RefMethod85();
  virtual void RefMethod86();
  virtual void RefMethod87();
  virtual void RefMethod88();
  virtual void RefMethod89();
  virtual void RefMethod90();
  virtual void RefMethod91();
  virtual BGSScene *GetCurrentScene() const;
  virtual void RefMethod93();
  virtual void RefMethod94();
  virtual void RefMethod95();
  virtual void RefMethod96();
  virtual void RefMethod97();
  virtual void RefMethod98();
  virtual void RefMethod99();
  virtual void RefMethod100();
  virtual void RefMethod101();
  virtual void RefMethod102();
  virtual void RefMethod103();
  virtual void RefMethod104();
  virtual void RefMethod105();
  virtual void RefMethod106();
  virtual void RefMethod107();
  virtual void RefMethod108();
  virtual void RefMethod109();
  virtual void RefMethod110();
  virtual void RefMethod111();
  virtual void RefMethod112();
  virtual void RefMethod113();
  virtual void RefMethod114();
  virtual void RefMethod115();
  virtual void RefMethod116();
  virtual void RefMethod117();
  virtual void RefMethod118();
  virtual void RefMethod119();
  virtual void RefMethod120();
  virtual void RefMethod121();
  virtual void RefMethod122();
  virtual void RefMethod123();
  virtual void RefMethod124();
  virtual void RefMethod125();
  virtual void RefMethod126();
  virtual void RefMethod127();
  virtual void RefMethod128();
  virtual void RefMethod129();
  virtual void RefMethod130();
  virtual void RefMethod131();
  virtual void RefMethod132();
  virtual void RefMethod133();
  virtual void RefMethod134();
  virtual void RefMethod135();
  virtual void RefMethod136();
  virtual void RefMethod137();
  virtual void RefMethod138();
  virtual void RefMethod139();
  virtual void RefMethod140();
  virtual void RefMethod141();
  virtual void RefMethod142();
  virtual void RefMethod143();
  virtual void RefMethod144();
  virtual void RefMethod145();
  virtual void RefMethod146();
  virtual void RefMethod147();
  virtual void RefMethod148();
  virtual void RefMethod149();
  virtual void RefMethod150();
  virtual void RefMethod151();
  virtual void RefMethod152();
  virtual void RefMethod153();
  virtual void RefMethod154();
  virtual void RefMethod155();
  virtual void RefMethod156();
  virtual void RefMethod157();
  virtual void RefMethod158();
  virtual void RefMethod159();
  virtual void RefMethod160();
  virtual void RefMethod161();
  virtual void RefMethod162();
  virtual void RefMethod163();
  virtual void RefMethod164();
  virtual void RefMethod165();
  virtual void RefMethod166();
  virtual void RefMethod167();
  virtual void RefMethod168();
  virtual void RefMethod169();
  virtual void RefMethod170();
  virtual void RefMethod171();
  virtual void RefMethod172();
  virtual void RefMethod173();
  virtual void RefMethod174();
  virtual void RefMethod175();
  virtual void RefMethod176();
  virtual void RefMethod177();
  virtual void RefMethod178();
  virtual void RefMethod179();
  virtual void RefMethod180();
  virtual void RefMethod181();
  virtual void RefMethod182();
  virtual void RefMethod183();
  virtual void RefMethod184();
  virtual void RefMethod185();
  virtual void RefMethod186();
  virtual void RefMethod187();
  virtual void RefMethod188();
  virtual void RefMethod189();
  virtual void RefMethod190();
  virtual void RefMethod191();
  virtual bool IsDead(bool abNotEssential) const throw();
  virtual void RefMethod193();
  virtual void RefMethod194();
  virtual void RefMethod195();
  virtual void RefMethod196();
  virtual void RefMethod197();
  char referenceData[0x100 - 0x30];
  ExtraDataList *pExtraList;
  char tail[8];
};

class MagicTarget {
public:
  virtual ~MagicTarget();
  char data[0x10];
};

class ActorState {
public:
  virtual void StateMethod0();
  virtual void StateMethod1();
  virtual void StateMethod2();
  virtual void StateMethod3();
  virtual void StateMethod4();
  virtual void StateMethod5();
  virtual void StateMethod6();
  virtual void StateMethod7();
  virtual void StateMethod8();
  virtual void StateMethod9();
  virtual void StateMethod10();
  virtual void StateMethod11();
  virtual void StateMethod12();
  virtual void StateMethod13();
  virtual void StateMethod14();
  virtual void StateMethod15();
  virtual void StateMethod16();
  virtual void StateMethod17();
  virtual void StateMethod18();
  virtual void StateMethod19();
  virtual void StateMethod20();
  virtual void StateMethod21();
  virtual void StateMethod22();
  virtual void StateMethod23();
  virtual void StateMethod24();
  virtual void StateMethod25();
  virtual void StateMethod26();
  virtual void StateMethod27();
  virtual void StateMethod28();
  virtual void StateMethod29();
  virtual void StateMethod30();
  virtual void StateMethod31();
  virtual void StateMethod32();
  virtual void StateMethod33();
  virtual void StateMethod34();
  virtual void StateMethod35();
  virtual int DoGetSitSleepState() const throw();
  unsigned moveMode : 14;
  unsigned flyState : 3;
  unsigned lifeState : 4;
  unsigned knockState : 4;
  unsigned otherState : 7;
  unsigned moreState;
  unsigned GetLifeState() const { return lifeState; }
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState {
public:
  virtual void ActorMethod198();
  virtual void ActorMethod199();
  virtual void ActorMethod200();
  virtual void ActorMethod201();
  virtual void ActorMethod202();
  virtual void ActorMethod203();
  virtual void ActorMethod204();
  virtual void ActorMethod205();
  virtual void ActorMethod206();
  virtual void ActorMethod207();
  virtual void ActorMethod208();
  virtual void ActorMethod209();
  virtual void ActorMethod210();
  virtual void ActorMethod211();
  virtual void ActorMethod212();
  virtual void ActorMethod213();
  virtual void ActorMethod214();
  virtual unsigned ModCrimeGoldValue(TESFaction *apFaction, bool abViolent,
                                     int aiValue);
  virtual void RemoveCrimeGoldValue(TESFaction *apFaction, bool abViolent,
                                    int aiValue);
  virtual void ActorMethod217();
  virtual void ActorMethod218();
  virtual void ActorMethod219();
  virtual void ActorMethod220();
  virtual void ActorMethod221();
  virtual void ActorMethod222();
  virtual void ActorMethod223();
  virtual void ActorMethod224();
  virtual void ActorMethod225();
  virtual void ActorMethod226();
  virtual void ActorMethod227();
  virtual void ActorMethod228();
  virtual void ActorMethod229();
  virtual void ActorMethod230();
  virtual void ActorMethod231();
  virtual void ActorMethod232();
  virtual void ActorMethod233();
  virtual void ActorMethod234();
  virtual void ActorMethod235();
  virtual void ActorMethod236();
  virtual void ActorMethod237();
  virtual void ActorMethod238();
  virtual void ActorMethod239();
  virtual void ActorMethod240();
  virtual void ActorMethod241();
  virtual void ActorMethod242();
  virtual void ActorMethod243();
  virtual void ActorMethod244();
  virtual bool InitiateDialogue(Actor *, PackageLocation *, PackageLocation *);
  virtual void ActorMethod246();
  virtual void ActorMethod247();
  virtual void InitiateFlee(TESObjectREFR *apFleeRef, bool abRunOnce,
                            bool abKnows, bool abCombatMode,
                            TESObjectCELL *apCell, TESObjectREFR *apRef,
                            float afFleeFromDist, float afFleeToDist) throw();
  virtual void InitiateGetUpPackage();
  virtual void PutCreatedPackage(TESPackage *apPack, bool abTempPack,
                                 bool abIsACreatedPackage,
                                 bool abAllowFromFurniture) throw();
  char sinks[0x2d0 - 0x138];
  unsigned m_uFlags;
  char editorLoc[0x300 - 0x2d4];
  AIProcess *pCurrentProcess;
  char combatHandles[0x37c - 0x308];
  ObjectRefHandle hDialogueItemTarget;
  char moreData[0x43c - 0x380];
  unsigned uiFlags;
  bool TestActorFlag(unsigned index) const {
    return ((m_uFlags >> index) & 1) != 0;
  }
};

class FleePackage : public TESPackage {
public:
  char AvoidRefsA[0x18];
  NiPoint3 pFleePoint;
  float fFleeTimer;
  unsigned hTeleportDoor;
  ObjectRefHandle hRefFleeTo;
  bool bEvaluatePoint, bCombatMode, bFleeSucceeded, bknowstarget, busehorse;
  void AddAvoidedRef(ObjectRefHandle) throw();
};
extern FleePackage *FleePackage_ctor(void *, TESObjectREFR *, TESObjectCELL *,
                                  TESObjectREFR *) throw();
extern void *AllocateDefaultAlignedBytes(size_t) throw();
extern void PackageTarget_SetTargReference_TESObjectREFR(PackageTarget *, TESObjectREFR *) throw();
extern void PackageTarget_SetTargValue(PackageTarget *, int) throw();
extern void PackageLocation_SetRadius(PackageLocation *, unsigned) throw();
extern void FleePackage_SetRefFleeTo(FleePackage *, TESObjectREFR *) throw();
extern void PackageLocation_SetLocCell(PackageLocation *, TESObjectCELL *) throw();
extern float AIProcess_GetEssentialDownTimer(AIProcess *) throw();
extern void AIProcess_SetEssentialDownTimer(AIProcess *, float) throw();
extern bool FleePackage_FindTeleportDoor(FleePackage *, Actor *, TESObjectREFR *) throw();
extern void AIProcess_SavePackageToExtraData(AIProcess *, Actor *) throw();
extern float real_41a00000;

// src: PC_PDB_2019 0x140d956f0
void Actor::InitiateFlee(TESObjectREFR *apFleeRef, bool abrunonce, bool abknows,
                         bool abCombatMode, TESObjectCELL *apcell,
                         TESObjectREFR *apRef, float affleeFromDist,
                         float affleeToDist) throw() {
  MemoryContext context(0x6d);
  if (!pCurrentProcess || GetLifeState() == 6 || GetLifeState() == 3 ||
      IsDead(false) || TestActorFlag(11))
    return;
  if (DoGetSitSleepState())
    abrunonce = false;
  FleePackage *package = 0;
  if (pCurrentProcess) {
    package = static_cast<FleePackage *>(pCurrentProcess->GetPackageThatIsRunning());
    if (!package || package->cPackType != 0x16)
      package = 0;
  }
  if (!package) {
    void *memory = AllocateDefaultAlignedBytes(sizeof(FleePackage));
    package = memory ? FleePackage_ctor(memory, apFleeRef, 0, 0) : 0;
  }
  package->AddAvoidedRef(RefManager::GetHandle(apFleeRef));
  PackageTarget *currentTarget = package->pPackTarg;
  if (!currentTarget) {
    PackageTarget target;
    TESPackage_SetPackageTarget(package, &target);
    currentTarget = package->pPackTarg;
  }
  PackageTarget_SetTargReference_TESObjectREFR(currentTarget, apFleeRef);
  if (affleeFromDist >= 0)
    PackageTarget_SetTargValue(currentTarget, int(affleeFromDist));
  AIProcess_ComputeLastTimeProcessed(pCurrentProcess);
  PackageLocation loc;
  if (affleeToDist >= 0)
    PackageLocation_SetRadius(&loc, (unsigned)affleeToDist);
  if (apRef) {
    PackageLocation_SetLocReference(&loc, apRef);
    package->bEvaluatePoint = false;
    TESPackage_SetPackageLocation(package, &loc);
    FleePackage_SetRefFleeTo(package, apRef);
  } else if (apcell) {
    PackageLocation_SetLocCell(&loc, apcell);
    package->bEvaluatePoint = false;
    TESPackage_SetPackageLocation(package, &loc);
  } else {
    RefSmartPointer spfleeDest(package->hRefFleeTo);
    if (!spfleeDest) {
      if (!(AIProcess_GetEssentialDownTimer(pCurrentProcess) > 0))
        AIProcess_SetEssentialDownTimer(pCurrentProcess, real_41a00000);
      FleePackage_FindTeleportDoor(package, this, 0);
    }
  }
  if (!abrunonce)
    AIProcess_SavePackageToExtraData(pCurrentProcess, this);
  package->bknowstarget = abknows;
  package->eProcedureType = 0x11;
  package->bFleeSucceeded = false;
  package->bCombatMode = abCombatMode;
  package->fFleeTimer *= 0.0f;
  if (abCombatMode)
    package->uiPackFlags &= ~0x06000000;
  PutCreatedPackage(package, abrunonce, true, false);
}
}   // namespace ns_Actor_InitiateFlee

// @f4 0x140d96030
namespace ns_Actor_IsProcessingTresPassAlarm {
struct Object;
struct Result0;

struct Object
{
	char pad00[0x300];
	unsigned __int64 u300;
};

struct Result0
{
	char pad00[0x24];
	unsigned char u24;
};

Result0* AIProcess_GetPackageThatIsRunning_AIProcess_2(unsigned __int64);

unsigned char Actor_IsProcessingTresPassAlarm(Object* apThis)
{
	unsigned __int64 v0 = apThis->u300;
	if (v0)
	{
	Result0* r0 = AIProcess_GetPackageThatIsRunning_AIProcess_2(v0);
	Result0* v1 = r0;
	if (v1)
	{
	if (v1->u24 == 0x17)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace ns_Actor_IsProcessingTresPassAlarm

// @f4 0x140d961b0
namespace ns_Actor_GetCollisionFilter {
class CFilter
{
public:
    explicit CFilter(uint32_t filter = 0) : uiFilter(filter) {}

private:
    uint32_t uiFilter;
};

class bhkNPCollisionObject
{
public:
    CFilter GetCollisionFilterInfo() const;
};

class bhkCharacterController : public bhkNPCollisionObject {};

class AIProcess
{
public:
    bhkCharacterController* GetCharController();
};

class Actor
{
public:
    CFilter GetCollisionFilter() const;

private:
    char precedingCurrentProcess[0x300];
    AIProcess* pCurrentProcess;
};

// src: PC_PDB_2019 0x140d961b0
CFilter Actor::GetCollisionFilter() const
{
    const bhkCharacterController* controller = pCurrentProcess ? pCurrentProcess->GetCharController() : 0;
    return controller ? controller->GetCollisionFilterInfo() : CFilter();
}
}   // namespace ns_Actor_GetCollisionFilter

// @f4 0x140d96210
namespace ns_Actor_GetCollisionObjectFilter {
extern void *TESObjectREFR_Get3D_void(void *source);
extern void *bhkUtilFunctions_FindFirstCollisionObject(void *handle);
extern uint32_t *bhkNPCollisionObject_GetCollisionFilterInfo(void *provider, uint32_t *temporary);
inline uint32_t *ResolveProviderWordOrZero(void *provider,
                                           uint32_t *temporary) {
  if (provider)
    return bhkNPCollisionObject_GetCollisionFilterInfo(provider, temporary);
  *temporary = 0;
  return temporary;
}
// src: reasoned — copies a provider's word to the output, using zero when
// absent.
uint32_t *ResolveServiceWord(void *source, uint32_t *output) {
  void *provider = bhkUtilFunctions_FindFirstCollisionObject(TESObjectREFR_Get3D_void(source));
  uint32_t temporary;
  *output = *ResolveProviderWordOrZero(provider, &temporary);
  return output;
}
}   // namespace ns_Actor_GetCollisionObjectFilter

// @f4 0x140d96270
namespace ns_Actor_GetCurrentCollisionGroup {
unsigned char Actor_GetMount(__int64, __int64);
__int64 AIProcess_GetCharController(__int64);
__int64 bhkNPCollisionObject_GetCollisionFilterInfo(__int64, __int64);

int Actor_GetCurrentCollisionGroup(__int64 obj)
{
    struct Locals {
        __int64 first;
        __int64 second;
    } locals;
    __int64 value;
    __int64 value2;
    __int64 value3;
    __int64 ptr;
    int value4;
    __int64 value5;
    __int64 value6;
    int value7;
    __int64 ptr2;
    unsigned int result;
    __int64 ptr3;
    __int64 value8;
    value = (__int64)&locals.second;
    locals.second = 0;
    if (Actor_GetMount(obj, value) != 0) {
        value2 = *(__int64*)((char*)(__int64)locals.second + 0x300);
        if (value2 != 0) {
            value3 = AIProcess_GetCharController(value2);
            if (value3 != 0) {
                ptr = bhkNPCollisionObject_GetCollisionFilterInfo(value3, (__int64)&value8);
                goto done;
            }
        }
        value4 = 0;
        ptr = (__int64)&value4;
        goto done;
    }
    value5 = *(__int64*)((char*)obj + 0x300);
    if (value5 != 0) {
        value6 = AIProcess_GetCharController(value5);
        if (value6 != 0) {
            ptr = bhkNPCollisionObject_GetCollisionFilterInfo(value6, (__int64)&locals);
            goto done;
        }
    }
    value7 = 0;
    ptr = (__int64)&value7;
    done:
    ptr2 = locals.second;
    result = *(unsigned short*)((char*)ptr + 2);
    if (ptr2 != 0) {
        ptr3 = ptr2 + 32;
        if (((unsigned int)(int)_InterlockedDecrement((long*)((char*)ptr3 + 8)) & 1023) == 0) {
            typedef void (*VFunc)(void*);
            void** vtbl = *(void***)ptr3;
            ((VFunc)vtbl[1])((void*)ptr3);
        }
    }
    return result;
}
}   // namespace ns_Actor_GetCurrentCollisionGroup

// @f4 0x140d96440
namespace ns_Actor_DeleteCurrentProcess {
void Actor_PreDeleteCachedActorValues();
void AIProcess_dtor(char*);
void MemoryManager_UpdateInitState(char*, uint32_t*);
void MemoryManager_Deallocate(char*, char*, uint32_t);
extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void Actor_DeleteCurrentProcess(char* arg0)
{
    Actor_PreDeleteCachedActorValues();
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x300));
    if (value2 != 0) {
        AIProcess_dtor(value2);
        uint32_t value4 = MemoryManager_Instance_uiinitFence;
        if (value4 != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value2, 0);
    }
    *reinterpret_cast<char**>((arg0 + 0x300)) = 0;
}
}   // namespace ns_Actor_DeleteCurrentProcess

// @f4 0x140d964b0
namespace ns_Actor_SetDelete {
extern void* BSTSingletonSDMBase_pinstanceS_15;

void TESObjectREFR_SetDelete(void*);
void ProcessLists_AddActorToTempChangeList(void*, void*);

void Actor_SetDelete(void* object, uint8_t value)
{
    TESObjectREFR_SetDelete(object);
    if (value != 0) {
        ProcessLists_AddActorToTempChangeList(BSTSingletonSDMBase_pinstanceS_15, object);
    }
}
}   // namespace ns_Actor_SetDelete

// @f4 0x140d964f0
namespace ns_Actor_GetSequencer {
struct Part;
int AIProcess_GetAnimationSequencer(Part* part);

// An object with an optional part at +0x300.  src: reasoned name
struct Owner {
    char unknown000[0x300];
    Part* part;

    int Actor_GetSequencer();
};

// Hands the part on when there is one.
int Owner::Actor_GetSequencer()
{
    if (part)
        return AIProcess_GetAnimationSequencer(part);
    return 0;
}
}   // namespace ns_Actor_GetSequencer

// @f4 0x140d96510
namespace ns_Actor_IsAngryWithPlayer {
class Actor;
class Crime;
class TESFaction;
class TESObjectREFR;
class PlayerCharacter;

extern SettingT<GameSettingCollection> iAttackOnSightViolent;
extern SettingT<GameSettingCollection> iAttackOnSightNonViolent;
extern SettingT<GameSettingCollection> iCrimeValueAttackValue;
extern unsigned BSUntypedPointerHandle_21_5_hNull;

template <int I, int J> class BSUntypedPointerHandle {
public:
  unsigned iBits;
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
  BSPointerHandle() { this->iBits = BSUntypedPointerHandle_21_5_hNull; }
  BSPointerHandle(const BSPointerHandle &aRhs) { this->iBits = aRhs.iBits; }
};
typedef BSPointerHandle<Actor> ActorHandle;

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static BSPointerHandle<T> CreateHandle(T *apPtr) throw();
};

class TESFaction {
public:
  bool GetPCAnEnemy() throw();
};

class Crime {
public:
  bool DoesActorKnowaboutCrime(ActorHandle ahActor) const throw();
  unsigned int CalculateValueofStolenItem() const throw();
};

class ExtraDataList {
public:
  BSSimpleList<Crime *> *GetPlayerCrimeList() throw();
};

class TESPackage {
public:
  void *vtable;
  char form[0x18];
  unsigned uiPackFlags;
  unsigned char cPackType;
};

class AIProcess {
public:
  char data[0x20];
  TESPackage *pCurrentPackage;
};

struct ActorOps {
  void (*methods[0x134])();
  unsigned (*GetViolentCrimeGold)(PlayerCharacter *, TESFaction *);
  unsigned (*GetNonViolentCrimeGold)(PlayerCharacter *, TESFaction *);
};

class Actor {
public:
  ActorOps *ops;
  char formData[0x18];
  void *handleVtable;
  long uiRefCount;
  char referenceData[0x100 - 0x2c];
  ExtraDataList *pExtraList;
  char actorData[0x2d0 - 0x108];
  unsigned m_uFlags;
  char editorLoc[0x300 - 0x2d4];
  AIProcess *pCurrentProcess;
  char more[0x43c - 0x308];
  unsigned uiFlags;

  bool GetFlag(unsigned bit) const { return (m_uFlags >> bit) & 1; }
  bool GetFlag2(unsigned bit) const { return (uiFlags >> bit) & 1; }
  TESFaction *GetCrimeTrackingFaction() const throw();
  ActorHandle GetHandle() {
    if (!(uiRefCount & 0x3ff))
      return ActorHandle();
    return BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(
        this);
  }
  bool IsAngryWithPlayer();
};

class PlayerCharacter : public Actor {};
extern PlayerCharacter *pPlayer_2;

// src: PC_PDB_2019 0x140d96510
bool Actor::IsAngryWithPlayer() {
  bool bAngry = false;
  if (GetFlag2(11)) {
    bAngry = true;
  } else if (!GetFlag(30)) {
    TESFaction *pfaction = GetCrimeTrackingFaction();
    if (pfaction && pfaction->GetPCAnEnemy()) {
      bAngry = true;
    } else if (pCurrentProcess) {
      TESPackage *ppackage = pCurrentProcess->pCurrentPackage;
      if (!ppackage ||
          (ppackage->cPackType != 0x22 && ppackage->cPackType != 0x23)) {
        BSSimpleList<Crime *> *plist = pExtraList->GetPlayerCrimeList();
        int iValue = 0;
        ActorHandle hactor;
        hactor = GetHandle();
        for (; plist && plist->m_item; plist = plist->m_pkNext) {
          Crime *pcrime = plist->m_item;
          if (pcrime->DoesActorKnowaboutCrime(hactor)) {
            iValue += pcrime->CalculateValueofStolenItem();
            if (iValue >= iCrimeValueAttackValue.uValue.i) {
              bAngry = true;
              pPlayer_2->m_uFlags |= 0x8000;
              break;
            }
          }
        }
      }
    }
  } else {
    TESFaction *pfaction = GetCrimeTrackingFaction();
    if (pfaction) {
      unsigned uiViolent =
          pPlayer_2->ops->GetViolentCrimeGold(pPlayer_2, pfaction);
      unsigned uiNonViolent =
          pPlayer_2->ops->GetNonViolentCrimeGold(pPlayer_2, pfaction);
      if (iAttackOnSightViolent.uValue.i > 0 &&
          uiViolent > (unsigned)iAttackOnSightViolent.uValue.i)
        bAngry = true;
      else if (iAttackOnSightNonViolent.uValue.i > 0 &&
               (unsigned)iAttackOnSightNonViolent.uValue.i < uiNonViolent)
        bAngry = true;
    }
  }
  return bAngry;
}
}   // namespace ns_Actor_IsAngryWithPlayer

// @f4 0x140d96930
namespace ns_Actor_InitiateFindWeaponorArrow {
// src: PC_PDB_2019 0x140d96930

extern "C" __declspec(thread) unsigned int etMemContextS_2;

struct TESObjectREFR;
struct TESPackage;
struct AIProcess;
struct PackageLocation;
struct PackageTarget;

enum PTYPE : int;
enum PACK_TARG_TYPE : int;

extern "C" {
    TESPackage* TESPackage_CreatePackage(PTYPE type);
    void TESPackage_SetPackType(TESPackage* package, PTYPE type);
    void TESPackage_SetPackageLocation(TESPackage* package, const PackageLocation* loc);
    void TESPackage_SetPackageTarget(TESPackage* package, PackageTarget* target);
    void PackageLocation_ctor_void(PackageLocation* loc);
    void PackageLocation_dtor(PackageLocation* loc);
    void PackageLocation_SetLocReference(PackageLocation* loc, TESObjectREFR* ref);
    void PackageTarget_ctor_void(PackageTarget* target);
    void PackageTarget_dtor(PackageTarget* target);
    void PackageTarget_SetTargType(PackageTarget* target, PACK_TARG_TYPE type);
    void PackageTarget_SetTargObjectType(PackageTarget* target, int alias);
    void PackageTarget_SetTargValue(PackageTarget* target, int value);
    void AIProcess_ComputeLastTimeProcessed(AIProcess* process);
    void AIProcess_ResetSearchChatterTimer(AIProcess* process);
}

struct PackageLocation { unsigned char data[0x28]; };
struct PackageTarget { unsigned char data[0x18]; };

struct Actor {
    char pad00[0x300];
    AIProcess* pCurrentProcess;
    void InitiateFindWeaponorArrow(bool baArrow, int aiNumber) throw();
};

struct AutoAllocContext {
    unsigned int prev;
    AutoAllocContext() { prev = etMemContextS_2; etMemContextS_2 = 0x6d; }
    ~AutoAllocContext() throw() { etMemContextS_2 = prev; }
};

void Actor::InitiateFindWeaponorArrow(bool baArrow, int aiNumber) throw()
{
    AutoAllocContext ctx;

    TESPackage* package = TESPackage_CreatePackage((PTYPE)0);
    TESPackage_SetPackType(package, (PTYPE)0);
    *(unsigned int*)((char*)package + 0x20) &= 0xfffffff9;

    PackageLocation loc;
    PackageLocation_ctor_void(&loc);
    PackageLocation_SetLocReference(&loc, (TESObjectREFR*)this);
    TESPackage_SetPackageLocation(package, &loc);

    PackageTarget target;
    PackageTarget_ctor_void(&target);
    TESPackage_SetPackageTarget(package, &target);

    *(unsigned int*)((char*)package + 0xc0) = 3;
    PackageTarget_SetTargType(*(PackageTarget**)((char*)package + 0x40), (PACK_TARG_TYPE)2);
    PackageTarget_SetTargValue(*(PackageTarget**)((char*)package + 0x40), aiNumber);
    if (!baArrow)
        PackageTarget_SetTargObjectType(*(PackageTarget**)((char*)package + 0x40), 0xb);
    else
        PackageTarget_SetTargObjectType(*(PackageTarget**)((char*)package + 0x40), 0xc);

    AIProcess_ComputeLastTimeProcessed(pCurrentProcess);

    void** vtable = *(void***)this;
    ((void (__fastcall *)(Actor*, TESPackage*, unsigned char, unsigned char, unsigned char))vtable[0x7d0 / 8])(
        this, package, 1, 1, 0);

    AIProcess_ResetSearchChatterTimer(pCurrentProcess);

    PackageTarget_dtor(&target);
    PackageLocation_dtor(&loc);
}
}   // namespace ns_Actor_InitiateFindWeaponorArrow

// @f4 0x140d96c70
namespace ns_Actor_PutCreatedPackage {
class TESObjectREFR;
class BGSKeyword;
class AIProcess;
class Actor;
class ActorMover;

struct SitSleepMethods {
  void *before[36];
  int (*getSitSleepState)(void *);
};
struct ActorMethods {
  void *before[249];
  void (*slot249)(Actor *);
  void *mid[4];
  bool (*slot254)(Actor *);
};

class TESPackage {
public:
  char pad00[0x24];
  unsigned char type;
  char pad25[0xc0 - 0x25];
  int procedureType;
  void CalculateProcedureType(TESObjectREFR *apLinkedRef);
  void SetIsCreated(bool abVal);
};

class MovementControllerNPC {
public:
  virtual ~MovementControllerNPC();
  volatile long refCount;
  MovementControllerNPC *IncRef() { _InterlockedIncrement(&refCount); return this; }
  void SetSprinting(bool abSprinting);
};

class TESRace {
public:
  char pad[0x1a0];
  unsigned int flags;
};

class TESObjectREFR {
public:
  TESObjectREFR *GetLinkedRef(BGSKeyword *apKeyword);
};

class ActorMover {
public:
  void ClearLookAtTarget();
};

class AIProcess {
public:
  float GetAwarePlayerTimer() const;
  void ModAwarePlayerTimer(float afTimer);
  void ClearRunOncePackage(Actor &arActor);
  void SetActionHeadTrackTarget(Actor *apForActor, TESObjectREFR *apRef);
  void SetCurrentPackage(TESPackage *apNewPackage, Actor *apMob);
  void SetRunOncePackage(TESPackage *apPack, Actor *apActor);
  void SetProcedureIndexRunning(int ainumb);
  void ClearTarget();
  void SetupNewPackage();
};

extern TESObjectREFR *pPlayer_2;
extern const float real_bf800000;

class Actor {
public:
  ActorMethods *methods;
  char pad08[0x128 - 8];
  SitSleepMethods *sitSleep;
  char pad130[4];
  unsigned int stateFlags;
  char pad138[0x300 - 0x138];
  AIProcess *pCurrentProcess;
  char pad308[0x318 - 0x308];
  MovementControllerNPC *spMovementController;
  char pad320[0x418 - 0x320];
  TESRace *pRace;
  char pad420[0x43c - 0x420];
  unsigned int uiFlags;
  TESObjectREFR *GetLinkedRef(BGSKeyword *k) { return ((TESObjectREFR *)this)->GetLinkedRef(k); }
  static bool TestBit(unsigned f, unsigned b) { return (f >> b) & 1; }
  bool IsInSittingSleepingState(bool abIncludeMount);
  void StopInteractingQuick(bool abInstant, bool abMoveActor, bool abUpdate3d);
  ActorMover *GetCurrentActorMover() const;
  void AlertAccompanyToPackageChange();
  void PutCreatedPackage(TESPackage *apPack, bool abTempPack, bool abIsaCreatedPackage, bool abAllowFromFurniture);
};

// src: PC_PDB_2019 0x140d96c70
void Actor::PutCreatedPackage(TESPackage *apPack, bool abTempPack, bool abIsaCreatedPackage, bool abAllowFromFurniture) {
  if (pCurrentProcess && !TestBit(uiFlags, 3)) {
    if (apPack->procedureType == -1)
      apPack->CalculateProcedureType(GetLinkedRef(0));
    if (!abAllowFromFurniture && !abTempPack && (unsigned char)(apPack->type - 0x1a) > 2) {
      int state = sitSleep->getSitSleepState(&sitSleep);
      if (state && !((apPack->type == 0x15 || apPack->type == 0x1c) && state == 3)) {
        if (IsInSittingSleepingState(false))
          methods->slot249(this);
        else if (!(((stateFlags >> 0x12) & 3) - 1 & 0xfffffffd))
          StopInteractingQuick(true, true, true);
      }
    }
    MovementControllerNPC *sp = spMovementController ? spMovementController->IncRef() : 0;
    if (sp)
      sp->SetSprinting(false);
    if (abIsaCreatedPackage)
      apPack->SetIsCreated(true);
    if (!abTempPack) {
      if (pCurrentProcess->GetAwarePlayerTimer() > 0.0f) {
        pCurrentProcess->ModAwarePlayerTimer(pCurrentProcess->GetAwarePlayerTimer() * real_bf800000);
        pCurrentProcess->ClearRunOncePackage(*this);
        pCurrentProcess->SetActionHeadTrackTarget(this, pPlayer_2);
      }
      pCurrentProcess->SetCurrentPackage(apPack, this);
    } else {
      pCurrentProcess->SetRunOncePackage(apPack, this);
      pCurrentProcess->SetProcedureIndexRunning(0);
    }
    pCurrentProcess->ClearTarget();
    pCurrentProcess->SetupNewPackage();
    if (!methods->slot254(this)) {
      if (!(pRace ? TestBit(pRace->flags, 9) : false))
        GetCurrentActorMover()->ClearLookAtTarget();
    }
    AlertAccompanyToPackageChange();
    if (sp) {
      if (!_InterlockedDecrement(&sp->refCount))
        delete sp;
    }
  }
}
}   // namespace ns_Actor_PutCreatedPackage

// @f4 0x140d96f20
namespace ns_Actor_CalculateOffersServices {
extern "C" void Actor_CalculateCurrentVendorFaction(void* self);

struct Sub {
    uint8_t unk00[0xB1];
    uint8_t unkB1;
    uint8_t unkB2[0x16];
    void* unkC8;
};

struct Obj {
    uint8_t unk00[0x330];
    Sub* unk330;
};

extern "C" bool Actor_CalculateOffersServices(Obj* self)
{
    Actor_CalculateCurrentVendorFaction(self);
    Sub* p = self->unk330;
    bool result = false;
    if (p != nullptr) {
        if (p->unkC8 != nullptr || p->unkB1 != 0) {
            result = true;
        }
    }
    return result;
}
}   // namespace ns_Actor_CalculateOffersServices

// @f4 0x140d96f70
namespace ns_Actor_GetOfferBarter {
// Vendor block of a faction: the buy/sell form list and the "not buy/sell" flag.
struct VendorFaction
{
    char unk000[0xb1];
    bool notBuySell;
    char unk0B2[0x16];
    void* sellBuyList;

    bool HasItemsForSale() const { return sellBuyList != 0 || notBuySell; }
};

struct VendorActor
{
    char unk000[0x330];
    VendorFaction* vendorFaction;

    void Actor_CalculateCurrentVendorFaction();
    bool Actor_GetOfferBarter();
};

// Refreshes the vendor faction, then reports whether it has anything to trade.
bool VendorActor::Actor_GetOfferBarter()
{
    Actor_CalculateCurrentVendorFaction();
    bool result = false;
    if (vendorFaction && vendorFaction->HasItemsForSale())
        result = true;
    return result;
}
}   // namespace ns_Actor_GetOfferBarter

// @f4 0x140d96fc0
namespace ns_Actor_FadeIn {
void AIProcess_FadeIn(char*, char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void Actor_FadeIn(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x300));
    if (value1 != 0) {
        AIProcess_FadeIn(value1, arg0, 0);
    }
}
}   // namespace ns_Actor_FadeIn

// @f4 0x140d96ff0
namespace ns_Actor_FadeOut {
void AIProcess_FadeOut(char*, char*, uint32_t, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void Actor_FadeOut(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x300));
    if (value1 != 0) {
        AIProcess_FadeOut(value1, arg0, 0, 0);
    }
}
}   // namespace ns_Actor_FadeOut

// @f4 0x140d97020
namespace ns_Actor_GetFadePercent {
class Child;

float AIProcess_GetFadeAlpha(Child* child);

class Child {
public:
    uint8_t pad0[0xdf];
    uint8_t flag;
};

class Holder {
public:
    float GetFactor();

    uint8_t pad0[0x300];
    Child* child;
};

float Holder::GetFactor()
{
    Child* c = child;
    uint32_t flag = 1;
    if (c) {
        flag = c->flag;
    }
    if (flag == 0) {
        return AIProcess_GetFadeAlpha(c);
    }
    return 1.0f;
}
}   // namespace ns_Actor_GetFadePercent

// @f4 0x140d97160
namespace ns_Actor_CalcArmorRating_BGSInventoryItem_u_int {
extern "C" void ActorUtils_ArmorRatingVisitorBase_ctor(void* self, void* src, uint8_t flag);
extern "C" void ActorUtils_ArmorRatingVisitorBase_operator_call(void* self, void* src, uint32_t value);

extern "C" float Actor_CalcArmorRating_BGSInventoryItem_u_int(void* src, void* arg2, uint32_t value)
{
    uint8_t buffer[0x20];
    ActorUtils_ArmorRatingVisitorBase_ctor(buffer, src, 1);
    ActorUtils_ArmorRatingVisitorBase_operator_call(buffer, arg2, value);
    return *reinterpret_cast<float*>(buffer + 0x10);
}
}   // namespace ns_Actor_CalcArmorRating_BGSInventoryItem_u_int

// @f4 0x140d971b0
namespace ns_Actor_GetArmorBaseFactorSum {
extern "C" void* BSTSingletonImplicit_ActorValue_QInstance();
extern "C" void ActorValueStorage_RemoveBaseActorValue(void* self, void* arg);
extern "C" void Actor_CalcArmorRating_void(void* self);

struct Cls {
    uint8_t unk00[0x338];
    uint8_t unk338[0x144];
    float unk47c;
    float unk480;
};

extern "C" float Actor_GetArmorBaseFactorSum(Cls* self)
{
    if (0.0f > self->unk480) {
        self->unk47c = -1.0f;
        self->unk480 = -1.0f;
        void* rax = BSTSingletonImplicit_ActorValue_QInstance();
        ActorValueStorage_RemoveBaseActorValue(&self->unk338, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0xa8));
        Actor_CalcArmorRating_void(self);
    }
    return self->unk480;
}
}   // namespace ns_Actor_GetArmorBaseFactorSum

// @f4 0x140d97220
namespace ns_Actor_IsFleeing {
class AIProcess;
class Actor;
class CombatController;
class AIProcess {
public:
    bool GetFleeing() const;
};
class Actor {
public:
    bool IsFleeing();
};
class CombatController {
public:
    bool IsFleeing() const;
};

int64_t AIProcess_GetPackageThatIsRunning_AIProcess_2(int64_t);

// src: PC_PDB_2019 0x140d97220
bool Actor::IsFleeing()
{
    uint8_t *self = (uint8_t *)this;
    uint8_t *this_00;
    bool v1;
    struct { int64_t v; } w_v2;

    this_00 = *(uint8_t **)(self + 0x328);
    if (((this_00 != (uint8_t *)0x0) && (this_00[0x18c] == (uint8_t)0x0)) && (this_00[0x18b] == (uint8_t)0x0)) {
        v1 = ((CombatController *)(this_00))->IsFleeing();
        return v1;
    }
    if ((*(uint8_t ***)(self + 0x300) != (uint8_t **)0x0) && (v1 = ((AIProcess *)(*(uint8_t ***)(self + 0x300)))->GetFleeing(), v1)) {
        return true;
    }
    if (((*(int64_t *)(self + 0x300) != 0) && (w_v2.v = AIProcess_GetPackageThatIsRunning_AIProcess_2(*(int64_t *)(self + 0x300)), w_v2.v != 0)) && ((*(char *)(w_v2.v + 0x24) == '\x16' || (*(char *)(w_v2.v + 0x24) == '\n')))) {
        return true;
    }
    return false;
}
}   // namespace ns_Actor_IsFleeing

// @f4 0x140d97480
namespace ns_Actor_IsFollowing_void {
enum PACKAGE_TYPE : uint8_t { kFollow = 1 };

class TESPackage {
public:
    PACKAGE_TYPE GetType() const { return static_cast<PACKAGE_TYPE>(packageType); }
    bool GetIsCreated();

private:
    char precedingPackageData[0x24];
    uint8_t packageType;
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

protected:
    volatile uint32_t refCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    uint32_t HandleIndex() const { return refCount >> 11; }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    uint32_t value;
    uint32_t Index() const { return value & ((1u << IndexBits) - 1); }
    bool SameAge(const BSUntypedPointerHandle& other) const
    {
        return ((value ^ other.value) & (((1u << AgeBits) - 1) << IndexBits)) == 0;
    }
};

typedef BSUntypedPointerHandle<21, 5> UntypedHandle;

template <class T, class Handle = UntypedHandle> class BSPointerHandle : public Handle {};
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

struct HandleEntry {
    enum { kInUse = 1u << 26 };
    UntypedHandle handle;
    BSHandleRefObject* object;
};

extern "C" HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool IsValid(const BSPointerHandle<T>& handle)
    {
        const uint32_t index = handle.Index();
        const HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        if (!(entry.handle.value & HandleEntry::kInUse) || !entry.handle.SameAge(handle))
            return false;
        return entry.object->HandleIndex() == index;
    }
};

class AIProcess {
public:
    ObjectRefHandle GetFollowTarget();
};

extern "C" TESPackage* AIProcess_GetPackageThatIsRunning_AIProcess_2(const AIProcess* process); // Effective package.

class Actor {
public:
    bool IsFollowing();

private:
    char beforeCurrentProcess[0x300];
    AIProcess* pCurrentProcess;
};

// src: PC_PDB_2019 0x140d97480
bool Actor::IsFollowing()
{
    if (pCurrentProcess) {
        TESPackage* package = AIProcess_GetPackageThatIsRunning_AIProcess_2(pCurrentProcess);
        if (package && package->GetType() == kFollow && !package->GetIsCreated())
            return true;

        return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::IsValid(pCurrentProcess->GetFollowTarget());
    }
    return false;
}
}   // namespace ns_Actor_IsFollowing_void

// @f4 0x140d97900
namespace ns_Actor_HideShieldHelper {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

// Returns the memory manager, initialising it on first use.
inline MemoryManager* GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct SharedData;
void BipedAnim_dtor(SharedData* data);

struct SharedData {
    volatile long refCount;
};

struct SharedPtr {
    __forceinline ~SharedPtr() {
        SharedData* data = object;
        if (data && _InterlockedDecrement(&data->refCount) == 0) {
            BipedAnim_dtor(data);
            GetMemoryManager()->Deallocate(data, false);
        }
    }

    SharedData* object;
};

struct TESForm {
    uint8_t unk00[0x1a];
    uint8_t formType;
};

class Controller {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v2a();
    virtual void v2b();
    virtual void v2c();
    virtual void SetEnabled(bool enabled);
};

struct DataEntry {
    uint8_t unk00[0x10];
    TESForm* form;
    uint8_t unk18[0x28];
    Controller* controller;
    uint8_t unk48[0x10];
};

struct EntryIndex {
    uint8_t unk00[0x1c0];
    int32_t index;
};

struct DataUser {
    void Actor_HideShieldHelper(SharedPtr& data, bool enabled);

    uint8_t unk00[0x418];
    EntryIndex* entry;
};

// Toggles the controller of this user's entry in the shared data.
void DataUser::Actor_HideShieldHelper(SharedPtr& data, bool enabled) {
    EntryIndex* current = entry;
    DataEntry* entries = reinterpret_cast<DataEntry*>(data.object);
    if (entries && current) {
        int32_t index = current->index;
        if (index != -1 && entries[index].form && entries[index].form->formType == 0x1d && entries[index].controller) {
            entries[index].controller->SetEnabled(enabled);
        }
    }
    data.~SharedPtr();
}
}   // namespace ns_Actor_HideShieldHelper

// @f4 0x140d979b0
namespace ns_Actor_GetFireNode {
// Q14: statement order, temporaries and loop/condition forms in this function were chosen to reproduce the original code.
// src: PC_PDB_2019 0x140d979b0
// Actor::GetFireNode(BGSEquipIndex) const

class NiAVObject {};
class NiNode : public NiAVObject {};
class TESForm {};
class TBO_InstanceData {};
class BipedAnim {};
struct BSTSmartPointerIntrusiveRefCount {};

class BGSEquipIndex {
public:
    unsigned int uiIndex;
    BGSEquipIndex() : uiIndex(0) {}
    BGSEquipIndex(unsigned int v) : uiIndex(v) {}
};

struct RefCountedBase {
    void** vtbl;                       // +0x00
    volatile long refCount;            // +0x08  (engine atomic refcount)
};

template<class T, class U>
class BSTSmartPointer {
public:
    T* ptr;                            // +0x00
    BSTSmartPointer() : ptr(0) {}
    BSTSmartPointer(T* p) : ptr(p) {}
    ~BSTSmartPointer() throw() {
    T * p = ptr;
    RefCountedBase * r =(RefCountedBase *) p;
    if (p)
    {
        const auto t991 = _InterlockedDecrement(& r->refCount);
        if (0 == t991)
        {
            ((void(*)(RefCountedBase *, int)) r->vtbl[0])(r, 1);
        }
    }
}
};

typedef BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> BipedRef;

class BGSObjectInstance {
public:
    void* pObject;                                             // +0x00
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData; // +0x08
    BGSObjectInstance(TESForm*, TBO_InstanceData*) throw();
};

class TESObjectWEAP {
public:
    void** vtbl;                       // +0x00
    volatile long refCount;            // +0x08
    char pad0c[0x24];                  // +0x0c
    NiAVObject* cachedFireNode;        // +0x30
    NiAVObject* GetFireNode(NiAVObject*, NiAVObject*, bool) const throw();
};

template<class T>
class NiPointer {
public:
    T* ptr;                            // +0x00
    NiPointer() : ptr(0) {}
    ~NiPointer() throw() {
        T* p = ptr;
        RefCountedBase* r = (RefCountedBase*)p;
        if (p && _InterlockedDecrement(&r->refCount) == 0)
            ((void (*)(T*))r->vtbl[1])(p);
    }
};

class EquippedWeapon {
public:
    BGSObjectInstance instance;        // +0x00
    void* field10;                     // +0x10
    BGSEquipIndex equipIndex;          // +0x18
    char pad1c[4];                     // +0x1c
    NiPointer<TESObjectWEAP> weapon;   // +0x20
    EquippedWeapon() : instance(0,0), field10(0), equipIndex(0xffffffffu), weapon() {}
};

class Actor;

struct AIProcess {
    bool GetEquippedWeapon(BGSEquipIndex, EquippedWeapon&) const throw();
    NiNode* GetWeaponBone(Actor const&, BipedRef const&, BGSEquipIndex) throw();
};

class Actor {
public:
    virtual void vi0() const = 0;
    virtual void vi1() const = 0;
    virtual void vi2() const = 0;
    virtual void vi3() const = 0;
    virtual void vi4() const = 0;
    virtual void vi5() const = 0;
    virtual void vi6() const = 0;
    virtual void vi7() const = 0;
    virtual void vi8() const = 0;
    virtual void vi9() const = 0;
    virtual void vi10() const = 0;
    virtual void vi11() const = 0;
    virtual void vi12() const = 0;
    virtual void vi13() const = 0;
    virtual void vi14() const = 0;
    virtual void vi15() const = 0;
    virtual void vi16() const = 0;
    virtual void vi17() const = 0;
    virtual void vi18() const = 0;
    virtual void vi19() const = 0;
    virtual void vi20() const = 0;
    virtual void vi21() const = 0;
    virtual void vi22() const = 0;
    virtual void vi23() const = 0;
    virtual void vi24() const = 0;
    virtual void vi25() const = 0;
    virtual void vi26() const = 0;
    virtual void vi27() const = 0;
    virtual void vi28() const = 0;
    virtual void vi29() const = 0;
    virtual void vi30() const = 0;
    virtual void vi31() const = 0;
    virtual void vi32() const = 0;
    virtual void vi33() const = 0;
    virtual void vi34() const = 0;
    virtual void vi35() const = 0;
    virtual void vi36() const = 0;
    virtual void vi37() const = 0;
    virtual void vi38() const = 0;
    virtual void vi39() const = 0;
    virtual void vi40() const = 0;
    virtual void vi41() const = 0;
    virtual void vi42() const = 0;
    virtual void vi43() const = 0;
    virtual void vi44() const = 0;
    virtual void vi45() const = 0;
    virtual void vi46() const = 0;
    virtual void vi47() const = 0;
    virtual void vi48() const = 0;
    virtual void vi49() const = 0;
    virtual void vi50() const = 0;
    virtual void vi51() const = 0;
    virtual void vi52() const = 0;
    virtual void vi53() const = 0;
    virtual void vi54() const = 0;
    virtual void vi55() const = 0;
    virtual void vi56() const = 0;
    virtual void vi57() const = 0;
    virtual void vi58() const = 0;
    virtual void vi59() const = 0;
    virtual void vi60() const = 0;
    virtual void vi61() const = 0;
    virtual void vi62() const = 0;
    virtual void vi63() const = 0;
    virtual void vi64() const = 0;
    virtual void vi65() const = 0;
    virtual void vi66() const = 0;
    virtual void vi67() const = 0;
    virtual void vi68() const = 0;
    virtual void vi69() const = 0;
    virtual void vi70() const = 0;
    virtual void vi71() const = 0;
    virtual void vi72() const = 0;
    virtual void vi73() const = 0;
    virtual void vi74() const = 0;
    virtual void vi75() const = 0;
    virtual void vi76() const = 0;
    virtual void vi77() const = 0;
    virtual void vi78() const = 0;
    virtual void vi79() const = 0;
    virtual void vi80() const = 0;
    virtual void vi81() const = 0;
    virtual void vi82() const = 0;
    virtual void vi83() const = 0;
    virtual void vi84() const = 0;
    virtual void vi85() const = 0;
    virtual void vi86() const = 0;
    virtual void vi87() const = 0;
    virtual void vi88() const = 0;
    virtual void vi89() const = 0;
    virtual void vi90() const = 0;
    virtual void vi91() const = 0;
    virtual void vi92() const = 0;
    virtual void vi93() const = 0;
    virtual void vi94() const = 0;
    virtual void vi95() const = 0;
    virtual void vi96() const = 0;
    virtual void vi97() const = 0;
    virtual void vi98() const = 0;
    virtual void vi99() const = 0;
    virtual void vi100() const = 0;
    virtual void vi101() const = 0;
    virtual void vi102() const = 0;
    virtual void vi103() const = 0;
    virtual void vi104() const = 0;
    virtual void vi105() const = 0;
    virtual void vi106() const = 0;
    virtual void vi107() const = 0;
    virtual void vi108() const = 0;
    virtual void vi109() const = 0;
    virtual void vi110() const = 0;
    virtual void vi111() const = 0;
    virtual void vi112() const = 0;
    virtual void vi113() const = 0;
    virtual void vi114() const = 0;
    virtual void vi115() const = 0;
    virtual void vi116() const = 0;
    virtual void vi117() const = 0;
    virtual void vi118() const = 0;
    virtual void vi119() const = 0;
    virtual void vi120() const = 0;
    virtual void vi121() const = 0;
    virtual void vi122() const = 0;
    virtual void vi123() const = 0;
    virtual void vi124() const = 0;
    virtual void vi125() const = 0;
    virtual void vi126() const = 0;
    virtual void vi127() const = 0;
    virtual void vi128() const = 0;
    virtual void vi129() const = 0;
    virtual void vi130() const = 0;
    virtual void vi131() const = 0;
    virtual void vi132() const = 0;
    virtual void vi133() const = 0;
    virtual void vi134() const = 0;
    virtual void vi135() const = 0;
    virtual void vi136() const = 0;
    virtual void vi137() const = 0;
    virtual void vi138() const = 0;
    virtual void vi139() const = 0;
    virtual NiAVObject* getDefaultFireNode() const = 0;  // vtable +0x460
    virtual void vi141() const = 0;
    virtual void vi142() const = 0;
    virtual void vi143() const = 0;
    virtual void vi144() const = 0;
    virtual void vi145() const = 0;
    virtual void vi146() const = 0;
    virtual void vi147() const = 0;
    virtual void vi148() const = 0;
    virtual void vi149() const = 0;
    virtual void vi150() const = 0;
    virtual void vi151() const = 0;
    virtual void vi152() const = 0;
    virtual void vi153() const = 0;
    virtual void vi154() const = 0;
    virtual void vi155() const = 0;
    virtual void vi156() const = 0;
    virtual void vi157() const = 0;
    virtual void vi158() const = 0;
    virtual void vi159() const = 0;
    virtual void vi160() const = 0;
    virtual void vi161() const = 0;
    virtual BipedRef const& getBiped() const = 0;         // vtable +0x510
    char pad[0x2f8];                   // up to +0x300
    AIProcess* pCurrentProcess;        // +0x300
    NiAVObject* GetFireNode(BGSEquipIndex aEquipIndex) const throw();
};

NiAVObject* Actor::GetFireNode(BGSEquipIndex aEquipIndex) const throw()
{
    NiAVObject* result = 0;
    EquippedWeapon weapon;
    if (pCurrentProcess && pCurrentProcess->GetEquippedWeapon(aEquipIndex, weapon)) {
        result = weapon.weapon.ptr->cachedFireNode;
        if (!result) {
            BipedRef const& biped = getBiped();
            NiNode* bone = pCurrentProcess->GetWeaponBone(*this, biped, aEquipIndex);
            if (bone) {
                TESObjectWEAP* fireWeapon = (TESObjectWEAP*)weapon.instance.pObject;
                result = fireWeapon->GetFireNode(getDefaultFireNode(), bone, true);
            } else result = 0;
            weapon.weapon.ptr->cachedFireNode = result;
        }
    }
    return result;
}
}   // namespace ns_Actor_GetFireNode

// @f4 0x140d97ad0
namespace ns_Actor_GetRunSpeed {
struct ProbeResult {
    uint32_t unk00[0x1c];
};

struct ProbeSource {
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
    virtual bool unk50(ProbeResult* result);
};

struct ProbeOwner {
    char unk000[0x128];
    ProbeSource source;
};

float Actor_GetRunSpeed(ProbeOwner* owner)
{
    ProbeResult result;
    for (uint32_t i = 0; i < 0x1c; ++i)
        result.unk00[i] = 0;

    if (owner->source.unk50(&result))
        return *(float*)&result.unk00[0x0a];
    return 0.0f;
}
}   // namespace ns_Actor_GetRunSpeed

// @f4 0x140d97b30
namespace ns_Actor_GetWalkSpeed {
struct Cls {
    uint8_t unk00[0x128];
    void* unk128;
};

extern "C" float Actor_GetWalkSpeed(Cls* self)
{
    uint32_t buf[0x1c];
    for (int i = 0; i < 0x1c; ++i) {
        buf[i] = 0;
    }
    void* obj = reinterpret_cast<void*>(reinterpret_cast<uint8_t*>(self) + 0x128);
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef bool (__fastcall *Fn)(void*, void*);
    Fn* slot = reinterpret_cast<Fn*>(vtable + (0x50 / 8));
    if ((*slot)(obj, buf)) {
        return *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(buf) + 0x24);
    }
    return 0.0f;
}
}   // namespace ns_Actor_GetWalkSpeed

// @f4 0x140d97c90
namespace ns_Actor_AdjustSpeedForFollowing {
struct ActorCell {
  char formData[0x40];
  unsigned char flags;
  bool interior() const { return (flags & 1) != 0; }
};
struct MovementState;
struct MovementMethods {
  void *baseMethods[5];
  float (*speed)(MovementState *);
  void *movementMethods[22];
  void (*adjustDistance)(MovementState *, float, float &);
};
struct MovementState { const MovementMethods *methods; };
struct FollowingActor {
  char referenceData[0xb8];
  ActorCell *cell;
  char actorData[0x68];
  MovementState movement;
};
extern void *TESObjectREFR_GetWorldSpace(FollowingActor *);
extern float TESObjectREFR_GetScale(FollowingActor *);
extern unsigned short ActorState_DoGetMoveMode_void(MovementState *);
extern float fFollowRunMaxSpeedupMultiplier_uValue_str, fFollowWalkMaxSpeedupMultiplier_uValue_str, fFollowWalkMinSlowdownMultiplier_uValue_str, fFollowExtraCatchUpSpeedMult_uValue_str;
extern float fFollowRunMinSlowdownMultiplier_uValue_str;
void Actor_AdjustSpeedForFollowing(FollowingActor *actor, FollowingActor *leader,
                   float &speed, float nearDistance, float farDistance,
                   float separation) {
  if (leader == actor) return;
  ActorCell *leaderCell = leader->cell;
  ActorCell *actorCell = actor->cell;
  void *world = TESObjectREFR_GetWorldSpace(leader);
  bool sameSpace = (leaderCell && leaderCell->interior()) ||
                   (actorCell && actorCell->interior())
                 ? leaderCell == actorCell : world == TESObjectREFR_GetWorldSpace(actor);
  if (!sameSpace) return;
  float adjusted = nearDistance;
  float actorSpeed = actor->movement.methods->speed(&actor->movement);
  actor->movement.methods->adjustDistance(&actor->movement, actorSpeed, adjusted);
  if (adjusted > nearDistance) nearDistance = adjusted;
  farDistance = farDistance > nearDistance ? farDistance : nearDistance;
  float middle = (nearDistance + farDistance) * 0.5f;
  float leaderSpeed = leader->movement.methods->speed(&leader->movement);
  float leaderScale = TESObjectREFR_GetScale(leader);
  leaderSpeed *= leaderScale / TESObjectREFR_GetScale(actor);
  if (speed > leaderSpeed) leaderSpeed = speed;
  bool special = (ActorState_DoGetMoveMode_void(&actor->movement) & 0x80) != 0;
  float high = (special ? fFollowRunMaxSpeedupMultiplier_uValue_str : fFollowWalkMaxSpeedupMultiplier_uValue_str) * leaderSpeed;
  float low = (special ? fFollowRunMinSlowdownMultiplier_uValue_str : fFollowWalkMinSlowdownMultiplier_uValue_str) * leaderSpeed;
  if (!(separation >= middle)) {
    float delta = separation - nearDistance;
    if (!(delta >= 0.0f)) delta = 0.0f;
    float width = middle - nearDistance;
    if (width > 0.0f) {
      float base = speed;
      if (base >= leaderSpeed) base = leaderSpeed;
      speed = (delta / width) * base;
    }
    else speed = low;
  } else if (separation >= farDistance && special) {
    speed = leaderSpeed * 1.25f;
  } else {
    float width = farDistance - middle;
    if (width > 0.0f)
      speed = ((separation - middle) / width * fFollowExtraCatchUpSpeedMult_uValue_str + 1.0f) * leaderSpeed;
    else speed = leaderSpeed;
  }
  if (speed > high) speed = high;
  else if (!(speed >= low)) speed = low;
}
}   // namespace ns_Actor_AdjustSpeedForFollowing

// @f4 0x140d97fe0
namespace ns_Actor_GetLookingAtLocation {
// src: PC_PDB_2019 0x140d97fe0
// virtual NiPoint3 Actor::GetLookingAtLocation() const (Game/AI/Actor.cpp): the world position of the actor's eye,
// head or torso node (whichever its body part data names and its 3D has), else a point at 90% of its height above
// its location.

class NiAVObject;
class AIProcess;
class TESObjectREFR;
class PlayerCharacter;

// src: PC_PDB_2019 (NiPoint3)
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3& operator+=(const NiPoint3& arPoint) { x += arPoint.x; y += arPoint.y; z += arPoint.z; return *this; }
    NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) {}

    float x;   // 00
    float y;   // 04
    float z;   // 08
};

// src: PC_PDB_2019 (BSFixedString)
class BSFixedString {
public:
    const char* QString() const;

    const char* pString;   // 00
};

namespace BGSBodyPartDefs {
    // src: PC_PDB_2019 (BGSBodyPartDefs::LIMB_ENUM)
    enum LIMB_ENUM {
        LIMB_TORSO = 1,
        LIMB_HEAD1 = 2,
        LIMB_EYE1 = 3
    };
}

// src: PC_PDB_2019 (BGSBodyPart, reduced)
class BGSBodyPart {
public:
    BSFixedString PartNode;      // 00
    BSFixedString VATSTarget;    // 08
};

// src: PC_PDB_2019 (BGSBodyPartData)
class BGSBodyPartData {
public:
    BGSBodyPart* GetBodyPart(BGSBodyPartDefs::LIMB_ENUM aeLimb) const;
};

// src: PC_PDB_2019 (TESRace)
class TESRace {
public:
    BGSBodyPartData* GetBodyPartData() const;
};

// src: PC_PDB_2019 (BSUtilities)
class BSUtilities {
public:
    static NiAVObject* GetObjectByName(NiAVObject* apRoot, const BSFixedString& arName, bool abTryGetNodeAsSkinned, bool abDFS);
};

// src: PC_PDB_2019 (NiAVObject, reduced)
class NiAVObject {
public:
    char pad00[0xa0];
    NiPoint3 WorldTranslate;     // a0
};

// src: PC_PDB_2019 (AIProcess)
class AIProcess {
public:
    NiAVObject* GetHeadNode() const;   // AIProcess::GetTorsoNode (PC_PDB_2019; not in the shared symbol map yet)
};

extern NiPoint3 NiPoint3_ZERO_2;              // NiPoint3::ZERO
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;        // the player
extern BGSBodyPartData* BGSBodyPartData_pPlayerBodyPartData;      // the player's body part data
extern BGSBodyPartData* BGSBodyPartData_pDefaultBodyPartData;      // the default body part data

// src: PC_PDB_2019 (TESObjectREFR, reduced; slots 0-139 unnamed here)
class TESObjectREFR {
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual void VirtualSlot87();
    virtual void VirtualSlot88();
    virtual void VirtualSlot89();
    virtual void VirtualSlot90();
    virtual void VirtualSlot91();
    virtual void VirtualSlot92();
    virtual void VirtualSlot93();
    virtual void VirtualSlot94();
    virtual void VirtualSlot95();
    virtual void VirtualSlot96();
    virtual void VirtualSlot97();
    virtual void VirtualSlot98();
    virtual void VirtualSlot99();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    virtual void VirtualSlot121();
    virtual void VirtualSlot122();
    virtual void VirtualSlot123();
    virtual void VirtualSlot124();
    virtual void VirtualSlot125();
    virtual void VirtualSlot126();
    virtual void VirtualSlot127();
    virtual void VirtualSlot128();
    virtual void VirtualSlot129();
    virtual void VirtualSlot130();
    virtual void VirtualSlot131();
    virtual void VirtualSlot132();
    virtual void VirtualSlot133();
    virtual void VirtualSlot134();
    virtual void VirtualSlot135();
    virtual void VirtualSlot136();
    virtual void VirtualSlot137();
    virtual void VirtualSlot138();
    virtual void VirtualSlot139();
    virtual NiAVObject* Get3D() const;          // 140
    virtual void VirtualSlot141();
    virtual void VirtualSlot142();
    virtual void VirtualSlot143();
    virtual void VirtualSlot144();
    virtual TESRace* GetVisualsRace() const;    // 145  src: modding community

    char pad08[0xd0 - 0x08];
    NiPoint3 Location;           // d0
};

// src: PC_PDB_2019 (Actor, reduced)
class Actor : public TESObjectREFR {
public:
    virtual NiPoint3 GetLookingAtLocation() const;
    float GetHeight() const;

    char padE0[0x300 - 0xe0];
    AIProcess* pCurrentProcess;  // 300
};

NiPoint3 Actor::GetLookingAtLocation() const
{
    NiPoint3 kLookAt = NiPoint3_ZERO_2;

    BGSBodyPartData* pBodyPartData = 0;
    if (BGSBodyPartData_pPlayerBodyPartData && this == TESObjectREFR_pPlayerRefr)
        pBodyPartData = BGSBodyPartData_pPlayerBodyPartData;
    TESRace* pRace = GetVisualsRace();
    if (!pBodyPartData) {
        if (pRace)
            pBodyPartData = pRace->GetBodyPartData();
        if (!pBodyPartData)
            pBodyPartData = BGSBodyPartData_pDefaultBodyPartData;
    }

    NiAVObject* p3D = Get3D();
    if (pBodyPartData && p3D) {
        NiAVObject* pNode = 0;
        BGSBodyPart* pPart = pBodyPartData->GetBodyPart(BGSBodyPartDefs::LIMB_EYE1);
        if (pPart && pPart->PartNode.QString())
            pNode = BSUtilities::GetObjectByName(p3D, pPart->PartNode, true, true);
        if (!pNode) {
            pPart = pBodyPartData->GetBodyPart(BGSBodyPartDefs::LIMB_HEAD1);
            if (pPart && pPart->PartNode.QString())
                pNode = BSUtilities::GetObjectByName(p3D, pPart->PartNode, true, true);
        }
        if (!pNode && pCurrentProcess)
            pNode = pCurrentProcess->GetHeadNode();
        if (!pNode) {
            pPart = pBodyPartData->GetBodyPart(BGSBodyPartDefs::LIMB_TORSO);
            if (pPart && pPart->PartNode.QString())
                pNode = BSUtilities::GetObjectByName(p3D, pPart->VATSTarget, true, true);
        }
        if (pNode) {
            kLookAt = pNode->WorldTranslate;
            return kLookAt;
        }
    }

    kLookAt.z += GetHeight() * 0.9f;
    kLookAt += Location;
    return kLookAt;
}
}   // namespace ns_Actor_GetLookingAtLocation

// @f4 0x140d981e0
namespace ns_Actor_GetStartingAngle {
// Actor, virtual function slot 105: fills in the cell it is handed and gives it back. The cell's
// first field is left empty and its second is set from the dword this kind of actor carries at
// +0x2EC; nothing here says what that dword counts, so both fields are named by where they sit.
// src: RTTI (Actor, virtual function slot 105)
// The slot number was checked rather than taken: the vtable at 0x142d3f3b8 carries a complete
// object locator whose type descriptor reads ".?AVActor@@", and the entry 105 slots later is this
// address itself, not a jump thunk. A second vtable elsewhere in the image also holds this address,
// so a class built on Actor reaches the same entry without overriding it; that table's own anchor
// was not resolved.
// The cell written here: a pointer-width slot and a count beside it. Sizes are what the writes
// say - the first is cleared as eight bytes, the second is stored as four.
struct ValueCell
{
    void* field_00;      // +0x00: left empty
    uint32_t field_08;   // +0x08: the actor's dword
};

// Only the two things this function touches: the dword it reads and the slot it answers from.
struct Actor
{
    uint8_t unknown00[0x2EC];   // +0x00
    uint32_t field_2EC;         // +0x2EC

    ValueCell* GetStartingAngle(ValueCell* value);
};

// Starts the cell over: empty pointer, then the value this actor carries. The cell is what the
// caller asked to be filled, so it is what comes back.
ValueCell* Actor::GetStartingAngle(ValueCell* value)
{
    memset(&value->field_00, 0, sizeof(value->field_00));
    value->field_08 = field_2EC;
    return value;
}
}   // namespace ns_Actor_GetStartingAngle

// @f4 0x140d98200
namespace ns_Actor_GetStartingLocation {
// src: REASONED copies the observed fields in order.
uint32_t* CopyDword2D8To0And2DCTo4And2E0To8(const uint32_t* src, uint32_t* dest) {
    dest[0] = src[182];
    dest[1] = src[183];
    dest[2] = src[184];
    return dest;
}
}   // namespace ns_Actor_GetStartingLocation

// @f4 0x140d98230
namespace ns_Actor_SetActorStartingPosition {
void Actor_SetEditorLocation();

void Actor_SetActorStartingPosition(void)
{
    Actor_SetEditorLocation();
    return;
}
}   // namespace ns_Actor_SetActorStartingPosition

// @f4 0x140d98240
namespace ns_Actor_GetLooking {
struct FlagObject {
    uint8_t unk00[0x1a0];
    uint32_t flags;
};

struct TargetObject {
    uint8_t unk00[0x334];
    float value;
};

struct SelfObject {
    uint8_t unk00[0xc0];
    float offset;
    uint8_t unkC4[0x6c];
    uint32_t flags;
    uint8_t unk134[0x1cc];
    void* holder;
    uint8_t unk308[0x110];
    FlagObject* flagObject;
};

TargetObject* AIProcess_GetCharController(void* holder);

float Actor_GetLooking(SelfObject* self)
{
    void* holder = self->holder;
    if (holder != 0) {
        TargetObject* target = AIProcess_GetCharController(holder);
        if (target != 0) {
            uint32_t flags = (self->flags >> 14) & 7;
            if (flags == 0 || flags == 5) {
                FlagObject* flagObject = self->flagObject;
                bool blocked = false;
                if (flagObject != 0)
                    blocked = (flagObject->flags >> 9) & 1;
                if (!blocked)
                    return target->value + self->offset;
            }
        }
    }
    float zero = _mm_cvtss_f32(_mm_setzero_ps());
    return zero + self->offset;
}
}   // namespace ns_Actor_GetLooking

// @f4 0x140d984a0
namespace ns_Actor_ModLooking {
struct Object;

struct Object
{
	char pad00[0xc0];
	float fc0;
};

void Actor_SetLooking(Object*, float);

void Actor_ModLooking(Object* apThis, float afArg1)
{
	Actor_SetLooking(apThis, afArg1 + apThis->fc0);
}
}   // namespace ns_Actor_ModLooking

// @f4 0x140d984c0
namespace ns_Actor_GetBanking {
float Actor_GetBanking(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0xc4);
}
}   // namespace ns_Actor_GetBanking

// @f4 0x140d98c60
namespace ns_Actor_SetEssentialDown {
class bhkWorld;

class TESObjectCELL {
public:
    bhkWorld* GetHavokWorld();
};

struct Physics {
    uint8_t pad00[0x300];
    uint32_t flags;
};

struct Inner {
    void** vtable;
};

struct Reference {
    void** vtable;
    uint8_t pad08[0xb0];
    TESObjectCELL* cell;
    uint8_t padc0[0x70];
    uint32_t flags130;
    uint8_t pad134[0x1cc];
    Physics* physics;
    uint8_t pad308[0x134];
    uint32_t flags43c;
};

extern void* BSTSingletonSDMBase_pinstanceS_7;

void TESObjectREFR_SetSceneDialogueActionsComplete(Reference* self);
void* MenuTopicManager_GetActorIsInDialogue(void* manager);
void MenuTopicManager_SpeakerShutMenu(void* manager, Reference* self, void* value, bool flag);
Physics* AIProcess_GetCharController(Physics* physics);
void Bleedout_NotifyOfBleedout(Reference* self);
void Actor_RestoreFullHealthAndConditions(Reference* self);
Inner* AIProcess_GetPoseBound(Physics* physics);

void Actor_SetEssentialDown(Reference* self, bool enable)
{
    if (enable) {
        TESObjectREFR_SetSceneDialogueActionsComplete(self);
        ((void (*)(Reference*, int))self->vtable[261])(self, 7);
        if (MenuTopicManager_GetActorIsInDialogue(BSTSingletonSDMBase_pinstanceS_7) == self) {
            void* manager = BSTSingletonSDMBase_pinstanceS_7;
            void* value = ((void* (*)(Reference*))self->vtable[92])(self);
            MenuTopicManager_SpeakerShutMenu(manager, self, value, true);
        }
        if (self->physics) {
            Physics* p = AIProcess_GetCharController(self->physics);
            if (p)
                p->flags |= 0x8000000;
        }
        Bleedout_NotifyOfBleedout(self);
    } else if ((self->flags130 & 0x1e0000) == 0xe0000) {
        ((void (*)(Reference*, int))self->vtable[261])(self, 0);
        Actor_RestoreFullHealthAndConditions(self);
        self->flags43c &= 0xffffffbf;
        if (self->physics) {
            Physics* p = AIProcess_GetCharController(self->physics);
            if (p)
                p->flags &= 0xf7ffffff;
        }
        if (self->cell) {
            bhkWorld* world = self->cell->GetHavokWorld();
            if (world && self->physics) {
                Inner* inner = AIProcess_GetPoseBound(self->physics);
                if (inner)
                    ((void (*)(Inner*, bhkWorld*))inner->vtable[46])(inner, world);
            }
        }
    }
}
}   // namespace ns_Actor_SetEssentialDown

// @f4 0x140d98d90
namespace ns_Actor_SetCriticalStage {
struct Obj {
    char m_pad[0x378];
    int m_value;
};

void Actor_SetCriticalStage(Obj* self, int v) { self->m_value = v; }
}   // namespace ns_Actor_SetCriticalStage

// @f4 0x140d98da0
namespace ns_Actor_ApplyCriticalStage {
void TaskQueueInterface_QueueActorApplyCriticalStage(char*, char*);
extern char* TaskQueueInterface_pInstance;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void Actor_ApplyCriticalStage(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* result2 = (*reinterpret_cast<char* (***)(char*)>(arg0))[140](arg0);
    if (result2 != 0) {
        char* value3 = TaskQueueInterface_pInstance;
        TaskQueueInterface_QueueActorApplyCriticalStage(value3, arg0);
    }
}
}   // namespace ns_Actor_ApplyCriticalStage

// @f4 0x140d9a020
namespace ns_Actor_RemoveFleeTarget {
struct ActorProcess;
struct Actor;
struct ObjectReference;
struct ObjectHandle;

struct ActiveInteraction
{
    uint8_t interactionState[0x24];
    uint8_t type;
    uint8_t interactionData[0xb3];
    uint32_t participantCount;
};

struct ObjectReference
{
    uint8_t referenceState[0x28];
    uint32_t referenceCountAndFlags;
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;
ActiveInteraction* AIProcess_GetPackageThatIsRunning_AIProcess_2(ActorProcess* process);
void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(ObjectHandle* handle, ObjectReference* reference);
void FleePackage_RemoveAvoidedRef(ActiveInteraction* interaction, const ObjectHandle& handle);
void Actor_EndInterruptPackage(Actor* actor, ActiveInteraction* interaction);

struct ObjectHandle
{
    uint32_t value;

    explicit ObjectHandle(ObjectReference* reference)
    {
        if (reference && !(reference->referenceCountAndFlags & 0x3ff))
            value = BSUntypedPointerHandle_21_5_hNull;
        else
            BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(this, reference);
    }
};

struct ActorDispatch
{
    void (*baseMethods[0x100])();
    void (*endInteraction)(Actor*);
};

struct Actor
{
    ActorDispatch* methods;
    uint8_t actorState[0x2f8];
    ActorProcess* process;
    uint8_t processState[0x20];
    void* interactionController;

    ActiveInteraction* GetInteraction()
    {
        return process ? AIProcess_GetPackageThatIsRunning_AIProcess_2(process) : 0;
    }

    void RemoveFleeTarget(ObjectReference* reference);
};

void Actor::RemoveFleeTarget(ObjectReference* reference)
{
    ActiveInteraction* current = GetInteraction();
    if (!current || current->type != 0x16)
        return;

    ActiveInteraction* interaction = GetInteraction();
    if (!interaction || !interaction->participantCount)
        return;

    {
        ObjectHandle handle(reference);
        FleePackage_RemoveAvoidedRef(interaction, handle);
    }
    if (!interaction->participantCount)
    {
        if (interactionController)
            return methods->endInteraction(this);
        Actor_EndInterruptPackage(this, 0);
    }
}
}   // namespace ns_Actor_RemoveFleeTarget

// @f4 0x140d9a110
namespace ns_Actor_IsContinuingPackageforPC {
struct Part;
bool AIProcess_ContinuingPackageforPC(Part* part);

// An object with an optional part at +0x300.  src: reasoned name
struct Owner {
    char unknown000[0x300];
    Part* part;

    bool Actor_IsContinuingPackageforPC();
};

// Hands the part on when there is one.
bool Owner::Actor_IsContinuingPackageforPC()
{
    if (part)
        return AIProcess_ContinuingPackageforPC(part);
    return false;
}
}   // namespace ns_Actor_IsContinuingPackageforPC

// @f4 0x140d9a130
namespace ns_Actor_SetIsContinuingPackage {
struct Part;

// An object holding an optional part at +0x300.  src: reasoned name
struct Owner {
    char unknown000[0x300];
    Part* part;
};

void AIProcess_SetContinuingPackage(Part* part);

// Passes the part on when there is one.
void Actor_SetIsContinuingPackage(Owner* owner)
{
    if (owner->part)
        AIProcess_SetContinuingPackage(owner->part);
}
}   // namespace ns_Actor_SetIsContinuingPackage

// @f4 0x140d9a150
namespace ns_Actor_RemoveMiddleHighExtra {
void ExtraDataList_SetBoneScaleMap(void*, uint32_t);

// src: reasoned name (a forwarding stub: it rearranges its arguments and tail-calls ExtraDataList_SetBoneScaleMap).
void Actor_RemoveMiddleHighExtra(void* p0)
{
    ExtraDataList_SetBoneScaleMap(*reinterpret_cast<void**>(static_cast<char*>(p0) + 0x100), 0);
}
}   // namespace ns_Actor_RemoveMiddleHighExtra

// @f4 0x140d9e3b0
namespace ns_Actor_HideDismemberedLimb {
typedef __int64 (*Callback)(__int64);
__int64 TESObjectREFR_Get3D_void();
void BGSBodyPart_HideShowMeatcap(__int64, int, int, unsigned char, unsigned char);
__int64 BGSBodyPartData_GetBodyPart_BGSBodyPartDefs_LIMB_ENUM(__int64, int);
__int64 Actor_GetBodyPartData(__int64);
void NiNode_ForEachChild_lambda_b643950f(__int64, __int64);
void AIProcess_RefreshClothExtraDataCache(__int64, __int64);

void Actor_HideDismemberedLimb(__int64 obj, int value, __int64 value2, __int64 obj2, unsigned char flag)
{
    struct Locals {
        unsigned char first;
        unsigned char second;
        char third;
        char fourth;
        int fifth;
        __int64 sixth;
        __int64 seventh;
        __int64 eighth;
        __int64 ninth;
        __int64 tenth;
        __int64 eleventh;
        __int64 twelfth;
        __int64 item13;
        __int64 item14;
        __int64 item15;
        __int64 item16;
        __int64 item17;
    } locals;
    __int64 ptr;
    __int64 value3;
    __int64 ptr2;
    __int64 value4;
    __int64 value5;
    __int64 value6;
    __int64 value7;
    __int64 value8;
    if (obj2 == 0) {
        if (flag == (unsigned char)obj2) goto done;
    }
    if (value2 != 0) {
        locals.sixth = TESObjectREFR_Get3D_void();
        ptr = obj2;
        if (ptr != 0) {
            ptr = *(__int64*)((char*)ptr + 0x28);
        }
        locals.eighth = ptr;
        if (ptr == 0) {
            if (flag == (unsigned char)ptr) goto done;
        }
        value3 = Actor_GetBodyPartData(obj);
        if (value3 != 0) {
            ptr2 = BGSBodyPartData_GetBodyPart_BGSBodyPartDefs_LIMB_ENUM(value3, (unsigned int)value);
            locals.seventh = ptr2;
            if (ptr2 != 0) {
                locals.first = 0;
                locals.second = (unsigned char)((unsigned char)((unsigned char)(unsigned int)*(unsigned char*)((char*)ptr2 + 0x114) >> 4) & 1);
                value4 = ((Callback)*(__int64*)((char*)*(__int64*)obj + 0x408))(obj);
                value5 = locals.sixth;
                value6 = (__int64)&locals.ninth;
                value7 = value4;
                value8 = (__int64)&locals.eighth;
                locals.tenth = obj;
                locals.ninth = value8;
                locals.eleventh = (__int64)&locals.seventh;
                locals.twelfth = (__int64)&flag;
                locals.item13 = (__int64)&locals.second;
                locals.item14 = (__int64)&value;
                locals.item15 = (__int64)&locals.sixth;
                locals.item16 = (__int64)&obj2;
                locals.item17 = (__int64)&locals;
                NiNode_ForEachChild_lambda_b643950f(value5, value6);
                if (value7 != 0) {
                    if (value == 1) {
                        BGSBodyPart_HideShowMeatcap(value7, (unsigned int)*(unsigned char*)((char*)(__int64)locals.seventh + 0x120), 101, 1, 0);
                    }
                }
                if (locals.first != 0) {
                    AIProcess_RefreshClothExtraDataCache(*(__int64*)((char*)obj + 0x300), obj);
                }
            }
        }
    }
    done:
    return;
}
}   // namespace ns_Actor_HideDismemberedLimb

// @f4 0x140d9e8f0
namespace ns_Actor_ClearDismemberedLimbs {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49();
    virtual void s50();
    virtual void s51();
    virtual void s52();
    virtual void s53();
    virtual void s54();
    virtual void s55();
    virtual void s56();
    virtual void s57();
    virtual void s58();
    virtual void s59();
    virtual void s60();
    virtual void s61();
    virtual void s62();
    virtual void s63();
    virtual void s64();
    virtual void s65();
    virtual void s66();
    virtual void s67();
    virtual void s68();
    virtual void s69();
    virtual void s70();
    virtual void s71();
    virtual void s72();
    virtual void s73();
    virtual void s74();
    virtual void s75();
    virtual void s76();
    virtual void s77();
    virtual void s78();
    virtual void s79();
    virtual void s80();
    virtual void s81();
    virtual void s82();
    virtual void s83();
    virtual void s84();
    virtual void s85();
    virtual void s86();
    virtual void s87();
    virtual void s88();
    virtual void s89();
    virtual void s90();
    virtual void s91();
    virtual void s92();
    virtual void s93();
    virtual void s94();
    virtual void s95();
    virtual void s96();
    virtual void s97();
    virtual void s98();
    virtual void s99();
    virtual void s100();
    virtual void s101();
    virtual void s102();
    virtual void s103();
    virtual void s104();
    virtual void s105();
    virtual void s106();
    virtual void s107();
    virtual void s108();
    virtual void s109();
    virtual void s110();
    virtual void s111();
    virtual void s112();
    virtual void s113();
    virtual void s114();
    virtual void s115();
    virtual void s116();
    virtual void s117();
    virtual void s118();
    virtual void s119();
    virtual void s120();
    virtual void s121();
    virtual void s122();
    virtual void s123();
    virtual void s124();
    virtual void s125();
    virtual void s126();
    virtual void s127();
    virtual void s128();
    virtual __int64 s129();
    virtual void s130();
    virtual void s131();
    virtual void s132();
    virtual void s133();
    virtual void s134();
    virtual void s135();
    virtual void s136();
    virtual void s137();
    virtual void s138();
    virtual void s139();
    virtual void s140();
    virtual void s141();
    virtual void s142();
    virtual void s143();
    virtual void s144();
    virtual __int64 s145();
};
struct vc1 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual __int64 s4();
};
struct vc3 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49();
    virtual void s50();
    virtual void s51();
    virtual void s52();
    virtual void s53();
    virtual void s54();
    virtual void s55();
    virtual void s56();
    virtual void s57();
    virtual void s58(__int64, unsigned char);
};

extern unsigned char FixedStrings_strLimbNodeName[];
extern unsigned char BSDismembermentLimbExtraData_sTag[];
extern void* TESObjectREFR_pPlayerRefr;
extern void* BGSBodyPartData_pDefaultBodyPartData;
extern void* BGSBodyPartData_pPlayerBodyPartData;
__int64 ExtraDataList_GetDismembermentExtra(__int64);
void BipedAnim_AttachToSkeleton(__int64, __int64, int, int);
__int64 TESObjectREFR_Get3D_void();
__int64 TESRace_GetBodyPartData(__int64);
void BSVisit_TraverseScenegraphGeometries_lambda_770c739d(__int64, void*);
__int64 NiObjectNET_GetExtraData(__int64, __int64);
__int64 BSUtilities_GetObjectByName(__int64, __int64, unsigned char, bool);

struct Flag {
    uint8_t v;
};

void Actor_ClearDismemberedLimbs(__int64 a0)
{
    __int64 v1012 = TESObjectREFR_Get3D_void();
    void* v1021 = BGSBodyPartData_pPlayerBodyPartData;
    void* v1024 = 0;
    if (v1021 != 0) {
        v1024 = ((void*)a0 == TESObjectREFR_pPlayerRefr) ? v1021 : 0;
    }
    __int64 v1031 = ((vc0*)a0)->s145();
    if (v1024 == 0) {
        if (v1031 == 0 || (v1024 = (void*)TESRace_GetBodyPartData(v1031)) == 0) {
            v1024 = BGSBodyPartData_pDefaultBodyPartData;
        }
    }
    if (v1012 != 0 && *(__int64*)((char*)a0 + 0x300) != 0 && v1024 != 0) {
        __int64 v1061 = BSUtilities_GetObjectByName(v1012, (__int64)FixedStrings_strLimbNodeName, 1, true);
        if (v1061 != 0) {
            __int64 v1076 = ((vc1*)v1061)->s4();
            if (v1076 != 0) {
                unsigned short count = *(unsigned short*)((char*)v1076 + 0x132);
                for (unsigned int i = 0; i < count; ++i) {
                    __int64 elem = *(__int64*)(*(__int64*)((char*)v1076 + 0x128) + (size_t)i * 8);
                    if (elem != 0 && NiObjectNET_GetExtraData(elem, (__int64)BSDismembermentLimbExtraData_sTag) != 0) {
                        Flag flag;
                        memset(&flag, 0, sizeof(flag));
                        BSVisit_TraverseScenegraphGeometries_lambda_770c739d(elem, &flag);
                    }
                }
                __int64 v1129 = ((vc0*)a0)->s129();
                if (v1129 != 0) {
                    ((vc3*)v1076)->s58(v1129, 1);
                    BipedAnim_AttachToSkeleton(v1076, v1129, 0, 0);
                }
                __int64 v1178 = ExtraDataList_GetDismembermentExtra(*(__int64*)((char*)a0 + 0x100));
                if (v1178 != 0) {
                    *(unsigned short*)((char*)v1178 + 0x1a) = 0;
                }
            }
        }
    }
}
}   // namespace ns_Actor_ClearDismemberedLimbs

// @f4 0x140d9ea70
namespace ns_Actor_CreateDismemberedLimbs {
struct Actor_140d9ea70;
struct ExtraDataList_140d9ea70;
struct LimbData_140d9ea70;
struct DismemberedLimbs_140d9ea70;
struct E78500Result_140d9ea70;
struct B97A10Result_140d9ea70;

struct ActorVTable_140d9ea70
{
    uint8_t unk00[0x460];
    void* (*unk460)(Actor_140d9ea70* actor);
    uint8_t unk468[0x20];
    void* (*unk488)(Actor_140d9ea70* actor);
};

struct Actor_140d9ea70
{
    ActorVTable_140d9ea70* vtable;
    uint8_t unk08[0x40];
    uint8_t unk48;
    uint8_t unk49[0xb7];
    ExtraDataList_140d9ea70* extraDataList;
    uint8_t unk108[0x1f8];
    void* unk300;
};

struct LimbData_140d9ea70
{
    uint8_t unk00[0x24];
    uint8_t limbType;
    uint8_t flag25;
    uint8_t unk26;
    uint8_t flag27;
};

struct DismemberedLimbs_140d9ea70
{
    uint8_t unk00[0x18];
    uint16_t limbCount;
    uint8_t unk1a[6];
    LimbData_140d9ea70** limbs;
    uint8_t unk28[8];
    uint32_t count;
};

struct E78500Result_140d9ea70
{
    uint8_t unk00[0x28];
    void* unk28;
};

struct B97A10Result_140d9ea70
{
    uint8_t unk00[0x18];
    uint32_t unk18;
};

extern void* BGSBodyPartData_pPlayerBodyPartData;
extern Actor_140d9ea70* TESObjectREFR_pPlayerRefr;
extern void* BGSBodyPartData_pDefaultBodyPartData;
extern uint8_t BSDismembermentLimbExtraData_sTag;

DismemberedLimbs_140d9ea70* ExtraDataList_GetDismembermentExtra(const ExtraDataList_140d9ea70* list);
void* TESRace_GetBodyPartData(void* source);
void* BGSBodyPartData_GetBodyPart_BGSBodyPartDefs_LIMB_ENUM(void* race, uint32_t limbType);
E78500Result_140d9ea70* AIProcess_GetDamageNode(void* container, uint32_t limbType);
B97A10Result_140d9ea70* NiObjectNET_GetExtraData(void* data, const void* tag);
bool Actor_RemoveDismemberedLimb(Actor_140d9ea70* actor, uint32_t limbType, uint32_t flags);
void IAnimationGraphManagerHolder_Retarget3D(void* target, uint32_t value);

void Actor_CreateDismemberedLimbs(Actor_140d9ea70* actor)
{
    DismemberedLimbs_140d9ea70* limbs = ExtraDataList_GetDismembermentExtra(actor->extraDataList);
    if (!limbs)
        return;

    void* target = actor->vtable->unk460(actor);

    void* race = 0;
    if (BGSBodyPartData_pPlayerBodyPartData && actor == TESObjectREFR_pPlayerRefr)
        race = BGSBodyPartData_pPlayerBodyPartData;

    void* source = actor->vtable->unk488(actor);
    if (!race)
    {
        if (source != 0)
            race = TESRace_GetBodyPartData(source);
        if (!race)
            race = BGSBodyPartData_pDefaultBodyPartData;
    }

    if (!target || !actor->unk300 || !race || !limbs->limbCount)
        return;

    bool changed = false;
    uint32_t count = limbs->count;
    for (unsigned i = 0; i < count; ++i)
    {
        LimbData_140d9ea70* limb = limbs->limbs[i];
        uint32_t limbType = limb->limbType;
        if (!BGSBodyPartData_GetBodyPart_BGSBodyPartDefs_LIMB_ENUM(race, limbType))
            continue;

        void* unk300 = actor->unk300;
        E78500Result_140d9ea70* result = AIProcess_GetDamageNode(unk300, limbType);
        bool alreadyPresent = false;
        if (result && result->unk28)
        {
            B97A10Result_140d9ea70* match = NiObjectNET_GetExtraData(result->unk28, &BSDismembermentLimbExtraData_sTag);
            if (match && match->unk18 == limbType)
                alreadyPresent = true;
        }
        if (alreadyPresent)
            continue;

        if (limb->flag27 || limb->flag25)
            changed |= Actor_RemoveDismemberedLimb(actor, limbType, 0);
    }

    if (changed)
        IAnimationGraphManagerHolder_Retarget3D(&actor->unk48, 0);
}
}   // namespace ns_Actor_CreateDismemberedLimbs

// @f4 0x140d9ec00
namespace ns_Actor_RemoveDismemberedLimb {
class bhkWorld;

class TESObjectCELL {
public:
    bhkWorld* GetHavokWorld();
};

class Actor_RemoveDismemberedLimb_Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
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
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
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
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void SetEnabled(bool enabled);
};

struct Actor_RemoveDismemberedLimb_Options {
    char unknown0[0x20];
    uint8_t flags;
};

class Actor_RemoveDismemberedLimb_Owner {
public:
    bool Actor_RemoveDismemberedLimb(uint32_t id, bool notify);

    char unknown0[0x48];
    char notifier[0x70];
    TESObjectCELL* cell;
    char unknownC0[0x30];
    Actor_RemoveDismemberedLimb_Options* options;
    char unknownF8[0x208];
    void* container;
};

void TESObjectREFR_SetLimbRemoved(void* owner, uint32_t id, bool flag);
Actor_RemoveDismemberedLimb_Target* AIProcess_GetDamageNode(void* container, uint32_t id);
void RemoveCollisionFromChildren_bhkWorld_NiNode_BGSBodyPartDefs_LIMB_ENUM(bhkWorld* world, Actor_RemoveDismemberedLimb_Target* target, uint32_t id);
void ProcessLists_RemoveParticleTempEffectsFor3D(void* manager, Actor_RemoveDismemberedLimb_Target* target);
void IAnimationGraphManagerHolder_Retarget3D(void* notifier, int value);

extern void* BSTSingletonSDMBase_pinstanceS_15;

// Enables the entry with the given id, registers it with the cell's havok world when options allow, and optionally notifies.
bool Actor_RemoveDismemberedLimb_Owner::Actor_RemoveDismemberedLimb(uint32_t id, bool notify)
{
    TESObjectREFR_SetLimbRemoved(this, id, true);
    Actor_RemoveDismemberedLimb_Target* target = AIProcess_GetDamageNode(container, id);
    if (!target) {
        return false;
    }
    target->SetEnabled(true);
    uint8_t registered = options ? (options->flags & 1) : 0;
    if (registered) {
        bhkWorld* world = cell ? cell->GetHavokWorld() : 0;
        RemoveCollisionFromChildren_bhkWorld_NiNode_BGSBodyPartDefs_LIMB_ENUM(world, target, id);
    }
    ProcessLists_RemoveParticleTempEffectsFor3D(BSTSingletonSDMBase_pinstanceS_15, target);
    if (notify) {
        IAnimationGraphManagerHolder_Retarget3D(notifier, 0);
    }
    return true;
}
}   // namespace ns_Actor_RemoveDismemberedLimb

// @f4 0x140d9ecc0
namespace ns_Actor_RestoreDismemberedLimb {
namespace BGSBodyPartDefs {
enum LIMB_ENUM { LIMB_DUMMY };
}

class NiAVObject {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void SetSomething(bool abFlag);
};

class NiNode : public NiAVObject {
};

struct bhkIAddToWorld;

class bhkWorld {
public:
    bool AddObjects(NiAVObject* apObject, bool abA, bool abB, uint32_t auiC, bool abD, const bhkIAddToWorld* apE);
};

class TESObjectCELL {
public:
    bhkWorld* GetHavokWorld();
};

class AIProcess {
public:
    NiNode* GetDamageNode(BGSBodyPartDefs::LIMB_ENUM aeLimb) const;
};

class TESObjectREFR {
public:
    void SetLimbRemoved(BGSBodyPartDefs::LIMB_ENUM aeLimb, bool abRemoved);

    char pad000[0xb8];
    TESObjectCELL* parentCell;      // 0xb8
    char pad0c0[0x300 - 0xc0];
    AIProcess* pCurrentProcess;     // 0x300
};

class Actor : public TESObjectREFR {
public:
    bool RestoreDismemberedLimb(BGSBodyPartDefs::LIMB_ENUM aeLimb);
};

// src: PC_PDB_2019 0x140d9ecc0
bool Actor::RestoreDismemberedLimb(BGSBodyPartDefs::LIMB_ENUM aeLimb)
{
    SetLimbRemoved(aeLimb, false);
    bool result = false;
    NiNode* node = pCurrentProcess->GetDamageNode(aeLimb);
    if (node) {
        node->SetSomething(false);
        bhkWorld* world = parentCell->GetHavokWorld();
        if (world)
            world->AddObjects(node, true, false, 0, true, 0);
        result = true;
    }
    return result;
}
}   // namespace ns_Actor_RestoreDismemberedLimb

// @f4 0x140d9ee50
namespace ns_Actor_UseSkill {
// Does nothing (an empty override or callback).
void Actor_UseSkill()
{
}
}   // namespace ns_Actor_UseSkill

// @f4 0x140da2170
namespace ns_Actor_AddDynamicIdleCRC {
struct Part;

// An object holding an optional part at +0x300.  src: reasoned name
struct Owner {
    char unknown000[0x300];
    Part* part;
};

void AIProcess_AddDynamicIdleCRCImpl(Part* part);

// Passes the part on when there is one.
void Actor_AddDynamicIdleCRC(Owner* owner)
{
    if (owner->part)
        AIProcess_AddDynamicIdleCRCImpl(owner->part);
}
}   // namespace ns_Actor_AddDynamicIdleCRC

// @f4 0x140da2190
namespace ns_Actor_GetPreviousDynamicIdleCRCS {
struct Part;

// An object holding an optional part at +0x300.  src: reasoned name
struct Owner {
    char unknown000[0x300];
    Part* part;
};

void AIProcess_GetPreviousDynamicIdleCRCSImpl(Part* part);

// Passes the part on when there is one.
void Actor_GetPreviousDynamicIdleCRCS(Owner* owner)
{
    if (owner->part)
        AIProcess_GetPreviousDynamicIdleCRCSImpl(owner->part);
}
}   // namespace ns_Actor_GetPreviousDynamicIdleCRCS

// @f4 0x140da21b0
namespace ns_Actor_ClearProcessItems {
extern "C" void AIProcess_ClearEquippedItems(void* obj, void* param);

struct Actor_ClearProcessItems_Class
{
    uint64_t unk_field_1;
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
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint64_t unk_field_31;
    uint64_t unk_field_32;
    uint64_t unk_field_33;
    uint64_t unk_field_34;
    uint64_t unk_field_35;
    uint64_t unk_field_36;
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
    uint64_t unk_field_80;
    uint64_t unk_field_81;
    uint64_t unk_field_82;
    uint64_t unk_field_83;
    uint64_t unk_field_84;
    uint64_t unk_field_85;
    uint64_t unk_field_86;
    uint64_t unk_field_87;
    uint64_t unk_field_88;
    uint64_t unk_field_89;
    uint64_t unk_field_90;
    uint64_t unk_field_91;
    uint64_t unk_field_92;
    uint64_t unk_field_93;
    uint64_t unk_field_94;
    uint64_t unk_field_95;
    uint64_t unk_field_96;
    void* unk_300;
};

extern "C" void Actor_ClearProcessItems(Actor_ClearProcessItems_Class* instance)
{
    void* target = instance->unk_300;

    if (target != nullptr)
    {
        AIProcess_ClearEquippedItems(target, instance);
    }
}
}   // namespace ns_Actor_ClearProcessItems

// @f4 0x140da21d0
namespace ns_Actor_GetFaceNodeSkinned {
class NiAVObject;
class BSFaceGenNiNode;

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    BSFaceGenNiNode* GetFaceSkinnedNode() throw();
};

// src: PC_PDB_2019 (TESRace: its data flags at 0x1a0; bit 1 = FaceGen head)
class TESRace
{
public:
    bool UsesFaceGenHead() const { return (uiDataFlags >> 1) & 1; }

    char cRaceData[0x1a0];
    unsigned int uiDataFlags;   // 0x1a0
};

// src: PC_PDB_2019 (BSUtilities)
class BSUtilities
{
public:
    static NiAVObject* GetObjectByName(NiAVObject* apRoot, const BSFixedString& arName, bool abTryInternal, bool abDontAttach) throw();
};

extern const BSFixedString FixedStrings_strRaceHeadSkinned;   // the name of the skinned face node

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR
{
public:
    virtual NiAVObject* Get3D() const throw();
};

// src: PC_PDB_2019 (Actor: the current process at 0x300, the race at 0x418)
class Actor : public TESObjectREFR
{
public:
    virtual BSFaceGenNiNode* GetFaceNodeSkinned();

    void StoreHeadNodes(NiAVObject* apHead, BSFaceGenNiNode* apFaceNode) throw();

    char cActorData[0x300 - 0x08];
    AIProcess* pCurrentProcess;     // 0x300
    char cActorData2[0x418 - 0x308];
    TESRace* pRace;                 // 0x418
};

// The skinned face node: the process's, else (for a race with a FaceGen head) the one found by name in the 3D,
// which is then stored with the head nodes.
// src: PC_PDB_2019 0x140da21d0
BSFaceGenNiNode* Actor::GetFaceNodeSkinned()
{
    BSFaceGenNiNode* pFaceNode = pCurrentProcess ? pCurrentProcess->GetFaceSkinnedNode() : 0;
    if (!pFaceNode && pRace && pRace->UsesFaceGenHead())
    {
        pFaceNode = reinterpret_cast<BSFaceGenNiNode*>(BSUtilities::GetObjectByName(TESObjectREFR::Get3D(), FixedStrings_strRaceHeadSkinned, true, true));
        if (pFaceNode)
            StoreHeadNodes(0, pFaceNode);
    }
    return pFaceNode;
}
}   // namespace ns_Actor_GetFaceNodeSkinned

// @f4 0x140da2270
namespace ns_Actor_StoreHeadNodes {
class NiRTTI;
class BSFixedString;
class NiObject { public: static NiObject* DynamicCast(const NiRTTI* apRTTI, const NiObject* apObject) throw(); };
class NiAVObject : public NiObject {};
class NiNode : public NiAVObject {};
class BSFaceGenNiNode : public NiNode {};
extern NiRTTI BSFaceGenNiNode_ms_RTTI;
extern BSFixedString FixedStrings_strRaceHeadSkinned;
class BSUtilities { public: static NiAVObject* GetObjectByName(NiAVObject* apRoot, const BSFixedString& arName, bool abStoreInCache, bool abCheckExact) throw(); };
class AIProcess
{
public:
    char unk00[0xdf];
    unsigned char ucFaceFlag;
    void SetFaceSkinnedNode(BSFaceGenNiNode* apNode) throw();
    BSFaceGenNiNode* GetFaceSkinnedNode() throw();
};
struct ActorSub { char unk00[0x1a0]; unsigned int uiFlags; };
class TESObjectREFR { public: virtual void v00(); virtual NiAVObject* Get3D() const throw(); };
inline bool GetFlag(unsigned int auiFlags, unsigned int auiBit) { return ((auiFlags >> auiBit) & 1) != 0; }
class Actor : public TESObjectREFR
{
public:
    char unk08[0x2f8];
    AIProcess* pCurrentProcess;
    char unk308[0x110];
    ActorSub* pSub;
    void StoreHeadNodes(NiAVObject* apRoot, BSFaceGenNiNode* apOutNodeSkinned);
};
// src: PC_PDB_2019 0x140da2270
void Actor::StoreHeadNodes(NiAVObject* apRoot, BSFaceGenNiNode* apOutNodeSkinned)
{
    NiAVObject* pRoot = apRoot;
    if (!pRoot)
        pRoot = TESObjectREFR::Get3D();
    unsigned int uiF = pSub->uiFlags;
    bool bF = ((uiF >> 1) & 1) != 0;
    if (bF && pRoot && pCurrentProcess && pCurrentProcess->ucFaceFlag <= 1)
    {
        if (!apOutNodeSkinned)
        {
            const bool bTrue = true;
            apOutNodeSkinned = (BSFaceGenNiNode*)NiObject::DynamicCast(&BSFaceGenNiNode_ms_RTTI, BSUtilities::GetObjectByName(pRoot, FixedStrings_strRaceHeadSkinned, bTrue, bTrue));
        }
        pCurrentProcess->SetFaceSkinnedNode(apOutNodeSkinned);
        pCurrentProcess->GetFaceSkinnedNode();
    }
}
}   // namespace ns_Actor_StoreHeadNodes

// @f4 0x140da2320
namespace ns_Actor_OnArchetypeChanged {
struct Actor_OnArchetypeChanged_Object
{
    uint64_t unk_field_1;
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
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint64_t unk_field_31;
    uint64_t unk_field_32;
    uint64_t unk_field_33;
    uint64_t unk_field_34;
    uint64_t unk_field_35;
    uint64_t unk_field_36;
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
    uint64_t unk_field_80;
    uint64_t unk_field_81;
    uint64_t unk_field_82;
    uint64_t unk_field_83;
    uint64_t unk_field_84;
    uint64_t unk_field_85;
    uint64_t unk_field_86;
    uint64_t unk_field_87;
    uint64_t unk_field_88;
    uint64_t unk_field_89;
    uint64_t unk_field_90;
    uint64_t unk_field_91;
    uint64_t unk_field_92;
    uint64_t unk_field_93;
    uint64_t unk_field_94;
    uint64_t unk_field_95;
    uint64_t unk_field_96;
    void* unk300;
};

extern "C" void AIProcess_TransitionToExpression(void* rcx, Actor_OnArchetypeChanged_Object* rdx, void* r8);

extern "C" void Actor_OnArchetypeChanged(Actor_OnArchetypeChanged_Object* rcx, void* rdx)
{
    void* target = rcx->unk300;

    if (target != nullptr)
    {
        AIProcess_TransitionToExpression(target, rcx, rdx);
    }
}
}   // namespace ns_Actor_OnArchetypeChanged

// @f4 0x140da2350
namespace ns_Actor_TriggerPain {
extern void* TaskQueueInterface_pInstance;

void TaskQueueInterface_QueueActorTriggerPain(void*, void*, uint32_t, uint32_t);

void Actor_TriggerPain(void* object, uint8_t value, uint8_t value2)
{
    TaskQueueInterface_QueueActorTriggerPain(TaskQueueInterface_pInstance, object, value, value2);
}
}   // namespace ns_Actor_TriggerPain

// @f4 0x140da2610
namespace ns_Actor_GetCommandingActor {
extern "C" void AIProcess_GetCommandingActor(void* self, void* out);
extern "C" uint32_t BSUntypedPointerHandle_21_5_hNull;

struct Actor_GetCommandingActor_Struct {
    uint8_t unk000[0x300];
    void* unk300;
};

extern "C" uint32_t* Actor_GetCommandingActor(Actor_GetCommandingActor_Struct* self, uint32_t* out)
{
    void* p = self->unk300;
    if (p != nullptr) {
        AIProcess_GetCommandingActor(p, out);
    } else {
        *out = BSUntypedPointerHandle_21_5_hNull;
    }
    return out;
}
}   // namespace ns_Actor_GetCommandingActor

// @f4 0x140da2b30
namespace ns_Actor_GetFactionMinorCrime {
// addr: 0x140da2b30
// src: public symbol Actor::GetFactionMinorCrime, PC_PDB_2019 0x140da2b30

struct BSExtraData;
struct ExtraDataList;

// A faction record; the minor-crime reaction is at +0xf4.
struct TESFaction {
    char reserved[0xf4];
    int minorCrime;
};

BSExtraData* ExtraDataList_GetFactionChangesExtra(const ExtraDataList*);
void FactionUtil_IntegrateFactionArrays(void* out, const void* base, const void* changes);
void FactionUtil_CopyFactionArray(void* out, const void* base);
void BSTArrayBase_ctor(BSTArrayBase* self);
void BSTArrayBase_dtor(BSTArrayBase* self);

class BSTSmallArrayHeapAllocatorCore {
public:
    void BSTSmallArrayHeapAllocatorCore_Deallocate();

    uint32_t capacity : 31;
    uint32_t isLocal : 1;
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    BSTSmallArrayHeapAllocator() { capacity = 0; isLocal = 1; }
    union {
        void* heap;
        char local[N];
    };
};

template <class T, class Allocator>
class BSTArray_140da2b30 : public Allocator, public BSTArrayBase {
public:
    BSTArray_140da2b30() { BSTArrayBase_ctor(this); }
    void Clear()
    {
        if (this->isLocal || this->heap) {
            this->BSTSmallArrayHeapAllocatorCore_Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    struct iterator {
        iterator(T* p) : ptr(p) {}
        T& operator*() const { return *ptr; }
        iterator& operator++() { ++ptr; return *this; }
        bool operator!=(const iterator& rhs) const { return ptr != rhs.ptr; }
        T* ptr;
    };
    T* data() { return (*(uint32_t*)this & 0x80000000u) ? (T*)this->local : (T*)this->heap; }
    iterator begin() { return iterator(this->size == 0 ? 0 : data()); }
    iterator end() { return iterator(this->size == 0 ? 0 : data() + this->size); }
};

template <class T, uint32_t N>
class BSTSmallArray : public BSTArray_140da2b30<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {
};

class Actor_140da2b30 {
public:
    int Actor_GetFactionMinorCrime();
private:
    char reserved0[0xe0];
    char* baseForm;
    char reserved1[0x18];
    ExtraDataList* extraDataList;
};

int Actor_140da2b30::Actor_GetFactionMinorCrime()
{
    int result = 0;
    BSTSmallArray<TESFaction*, 128> factionsA;
    char* npc = baseForm;
    BSExtraData* changes = ExtraDataList_GetFactionChangesExtra(extraDataList);
    if (changes) {
        FactionUtil_IntegrateFactionArrays(&factionsA, npc + 0xb8, (char*)changes + 0x20);
    } else {
        FactionUtil_CopyFactionArray(&factionsA, npc + 0xb8);
    }
    BSTSmallArray<TESFaction*, 128>::iterator it = factionsA.begin();
    BSTSmallArray<TESFaction*, 128>::iterator last = factionsA.end();
    for (; it != last; ++it) {
        if (*it) {
            result += (*it)->minorCrime;
        }
    }
    factionsA.Clear();
    return result;
}
}   // namespace ns_Actor_GetFactionMinorCrime

// @f4 0x140da2c40
namespace ns_Actor_GetFactionMajorCrime {
// addr: 0x140da2c40
// src: public symbol Actor::GetFactionMajorCrime, PC_PDB_2019 0x140da2c40

struct BSExtraData;
struct ExtraDataList;

// A faction record; the major-crime value is at +0xf0.
struct TESFaction {
    char reserved[0xf0];
    int majorCrime;
};

BSExtraData* ExtraDataList_GetFactionChangesExtra(const ExtraDataList*);
void FactionUtil_IntegrateFactionArrays(void* out, const void* base, const void* changes);
void FactionUtil_CopyFactionArray(void* out, const void* base);
void BSTArrayBase_ctor(BSTArrayBase* self);
void BSTArrayBase_dtor(BSTArrayBase* self);

class BSTSmallArrayHeapAllocatorCore {
public:
    void BSTSmallArrayHeapAllocatorCore_Deallocate();

    uint32_t capacity : 31;
    uint32_t isLocal : 1;
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    BSTSmallArrayHeapAllocator() { capacity = 0; isLocal = 1; }
    union {
        void* heap;
        char local[N];
    };
};

template <class T, class Allocator>
class BSTArray_140da2c40 : public Allocator, public BSTArrayBase {
public:
    BSTArray_140da2c40() { BSTArrayBase_ctor(this); }
    void Clear()
    {
        if (this->isLocal || this->heap) {
            this->BSTSmallArrayHeapAllocatorCore_Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    struct iterator {
        iterator(T* p) : ptr(p) {}
        T& operator*() const { return *ptr; }
        iterator& operator++() { ++ptr; return *this; }
        bool operator!=(const iterator& rhs) const { return ptr != rhs.ptr; }
        T* ptr;
    };
    T* data() { return (*(uint32_t*)this & 0x80000000u) ? (T*)this->local : (T*)this->heap; }
    iterator begin() { return iterator(this->size == 0 ? 0 : data()); }
    iterator end() { return iterator(this->size == 0 ? 0 : data() + this->size); }
};

template <class T, uint32_t N>
class BSTSmallArray : public BSTArray_140da2c40<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {
};

class Actor_140da2c40 {
public:
    int Actor_GetFactionMajorCrime();
private:
    char reserved0[0xe0];
    char* baseForm;
    char reserved1[0x18];
    ExtraDataList* extraDataList;
};

int Actor_140da2c40::Actor_GetFactionMajorCrime()
{
    int result = 0;
    BSTSmallArray<TESFaction*, 128> factionsA;
    char* npc = baseForm;
    BSExtraData* changes = ExtraDataList_GetFactionChangesExtra(extraDataList);
    if (changes) {
        FactionUtil_IntegrateFactionArrays(&factionsA, npc + 0xb8, (char*)changes + 0x20);
    } else {
        FactionUtil_CopyFactionArray(&factionsA, npc + 0xb8);
    }
    BSTSmallArray<TESFaction*, 128>::iterator it = factionsA.begin();
    BSTSmallArray<TESFaction*, 128>::iterator last = factionsA.end();
    for (; it != last; ++it) {
        if (*it) {
            result += (*it)->majorCrime;
        }
    }
    factionsA.Clear();
    return result;
}
}   // namespace ns_Actor_GetFactionMajorCrime

// @f4 0x140da2fb0
namespace ns_Actor_GetFactionFightReaction_Actor {
__int64 Actor_CalculateFactionFightReaction(__int64, __int64, int) throw();
__int64 AIProcess_CreateActorKnowledge(__int64, __int64, __int64);
extern "C" __int64 ActorKnowledge_CalculateFightReaction(__int64);

struct ProcessInfo
{
    uint8_t pad0[0xdf];
    volatile uint8_t flagDF; // +0xdf
};

static __forceinline void StoreFallback(__int64& out, __int64 actorValue, int& zero, __int64& selfValue, __int64 self, __int64& result)
{
    out = actorValue;
    zero = 0;
    selfValue = self;
    result = (__int64)Actor_CalculateFactionFightReaction((__int64)selfValue, (__int64)out, (int)((int)zero));
}

static __forceinline bool IsNotReady(__int64 state)
{
    return (unsigned int)(state) != (int)4;
}

__int64 Actor_GetFactionFightReaction_Actor(__int64 a0, __int64 a1)
{
    __int64 result;
    __int64 actorCopy = a1;
    __int64 selfCopy = a0;
    unsigned int flag;
    __int64 process;
    __int64 selfProcess;
    __int64 knowledge;
    __int64 knowledgeResult;
    __int64 sharedResult;
    __int64 out;
    __int64 selfLocal;
    int zero;
    {
        if (a1 != 0)
        {
            process = *(__int64*)((uint8_t*)a1 + 0x300);
            if (process != 0)
            {
                ProcessInfo* __restrict info = (ProcessInfo*)process;
                flag = (unsigned int)(info->flagDF);
                if (flag == 0)
                {
                    selfProcess = *(__int64*)((uint8_t*)a0 + 0x300);
                    if (selfProcess != 0)
                    {
                        knowledge = AIProcess_CreateActorKnowledge(selfProcess, a0, a1);
                        knowledgeResult = knowledge;
                        if (knowledge != 0)
                        {
                            sharedResult = (unsigned int)(*(int*)((uint8_t*)knowledge + 0x18));
                            if (IsNotReady(sharedResult))
                                goto fallbackLabel;
                            __int64 tailResult = (__int64)ActorKnowledge_CalculateFightReaction((__int64)knowledgeResult);
                            result = (__int64)(tailResult);
                            return result;
                        }
                    }
                }
            }
        }
        StoreFallback(out, actorCopy, zero, selfLocal, selfCopy, sharedResult);
fallbackLabel:;
    }
    result = (__int64)(sharedResult);
    return result;
}
}   // namespace ns_Actor_GetFactionFightReaction_Actor

// @f4 0x140da36e0
namespace ns_Actor_ClearCachedFactionFightReaction_Actor {
extern "C" void* AIProcess_GetActorKnowledge(void* self);
extern "C" void AIProcess_ForceDetectionUpdate(void* self);
extern "C" float real_ff7fffff;

struct Cls {
    uint8_t unk00[0x300];
    void* ptr300;
};

extern "C" void Actor_ClearCachedFactionFightReaction_Actor(Cls* self)
{
    void* p = self->ptr300;
    if (p == nullptr) {
        return;
    }
    void* result = AIProcess_GetActorKnowledge(p);
    if (result == nullptr) {
        return;
    }
    float value = real_ff7fffff;
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(result) + 0x18) = 4;
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(result) + 0x1c) = *reinterpret_cast<uint32_t*>(&value);
    AIProcess_ForceDetectionUpdate(self->ptr300);
}
}   // namespace ns_Actor_ClearCachedFactionFightReaction_Actor

// @f4 0x140da3740
namespace ns_Actor_UpdateCachedFactionData {
// Refreshes the object (Actor_ClearCachedFactionFightReaction_bool with true), then sets flag bit 30 (+0x2d0) when the singleton's (BSTSingletonImplicit_BGSDefaultObjectManager_QInstance)
// object at +0x58 passes the virtual check (slot 266) and Actor_GetCrimeTrackingFaction found something, and finally clears bit 27
// (+0x2c) on the object behind +0x300 -> +0x58. Real names unknown.

struct Singleton
{
    char unk00[0x58];
    void* object;   // 58
};

Singleton* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();

struct Node
{
    char unk00[0x2c];
    uint32_t flags;   // 2c
};

struct Link
{
    char unk00[0x58];
    Node* node;   // 58
};

class Object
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
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual void Unk104();
    virtual void Unk105();
    virtual void Unk106();
    virtual void Unk107();
    virtual void Unk108();
    virtual void Unk109();
    virtual void Unk110();
    virtual void Unk111();
    virtual void Unk112();
    virtual void Unk113();
    virtual void Unk114();
    virtual void Unk115();
    virtual void Unk116();
    virtual void Unk117();
    virtual void Unk118();
    virtual void Unk119();
    virtual void Unk120();
    virtual void Unk121();
    virtual void Unk122();
    virtual void Unk123();
    virtual void Unk124();
    virtual void Unk125();
    virtual void Unk126();
    virtual void Unk127();
    virtual void Unk128();
    virtual void Unk129();
    virtual void Unk130();
    virtual void Unk131();
    virtual void Unk132();
    virtual void Unk133();
    virtual void Unk134();
    virtual void Unk135();
    virtual void Unk136();
    virtual void Unk137();
    virtual void Unk138();
    virtual void Unk139();
    virtual void Unk140();
    virtual void Unk141();
    virtual void Unk142();
    virtual void Unk143();
    virtual void Unk144();
    virtual void Unk145();
    virtual void Unk146();
    virtual void Unk147();
    virtual void Unk148();
    virtual void Unk149();
    virtual void Unk150();
    virtual void Unk151();
    virtual void Unk152();
    virtual void Unk153();
    virtual void Unk154();
    virtual void Unk155();
    virtual void Unk156();
    virtual void Unk157();
    virtual void Unk158();
    virtual void Unk159();
    virtual void Unk160();
    virtual void Unk161();
    virtual void Unk162();
    virtual void Unk163();
    virtual void Unk164();
    virtual void Unk165();
    virtual void Unk166();
    virtual void Unk167();
    virtual void Unk168();
    virtual void Unk169();
    virtual void Unk170();
    virtual void Unk171();
    virtual void Unk172();
    virtual void Unk173();
    virtual void Unk174();
    virtual void Unk175();
    virtual void Unk176();
    virtual void Unk177();
    virtual void Unk178();
    virtual void Unk179();
    virtual void Unk180();
    virtual void Unk181();
    virtual void Unk182();
    virtual void Unk183();
    virtual void Unk184();
    virtual void Unk185();
    virtual void Unk186();
    virtual void Unk187();
    virtual void Unk188();
    virtual void Unk189();
    virtual void Unk190();
    virtual void Unk191();
    virtual void Unk192();
    virtual void Unk193();
    virtual void Unk194();
    virtual void Unk195();
    virtual void Unk196();
    virtual void Unk197();
    virtual void Unk198();
    virtual void Unk199();
    virtual void Unk200();
    virtual void Unk201();
    virtual void Unk202();
    virtual void Unk203();
    virtual void Unk204();
    virtual void Unk205();
    virtual void Unk206();
    virtual void Unk207();
    virtual void Unk208();
    virtual void Unk209();
    virtual void Unk210();
    virtual void Unk211();
    virtual void Unk212();
    virtual void Unk213();
    virtual void Unk214();
    virtual void Unk215();
    virtual void Unk216();
    virtual void Unk217();
    virtual void Unk218();
    virtual void Unk219();
    virtual void Unk220();
    virtual void Unk221();
    virtual void Unk222();
    virtual void Unk223();
    virtual void Unk224();
    virtual void Unk225();
    virtual void Unk226();
    virtual void Unk227();
    virtual void Unk228();
    virtual void Unk229();
    virtual void Unk230();
    virtual void Unk231();
    virtual void Unk232();
    virtual void Unk233();
    virtual void Unk234();
    virtual void Unk235();
    virtual void Unk236();
    virtual void Unk237();
    virtual void Unk238();
    virtual void Unk239();
    virtual void Unk240();
    virtual void Unk241();
    virtual void Unk242();
    virtual void Unk243();
    virtual void Unk244();
    virtual void Unk245();
    virtual void Unk246();
    virtual void Unk247();
    virtual void Unk248();
    virtual void Unk249();
    virtual void Unk250();
    virtual void Unk251();
    virtual void Unk252();
    virtual void Unk253();
    virtual void Unk254();
    virtual void Unk255();
    virtual void Unk256();
    virtual void Unk257();
    virtual void Unk258();
    virtual void Unk259();
    virtual void Unk260();
    virtual void Unk261();
    virtual void Unk262();
    virtual void Unk263();
    virtual void Unk264();
    virtual void Unk265();
    virtual bool CheckObject(void* object);   // slot 266

    void Refresh();
    void Actor_ClearCachedFactionFightReaction_bool(bool force);
    void* Actor_GetCrimeTrackingFaction();

    char unk008[0x2d0 - 0x008];
    uint32_t flags;          // 2d0
    char unk2d4[0x300 - 0x2d4];
    Link* link;     // 300
};

void Object::Refresh()
{
    Actor_ClearCachedFactionFightReaction_bool(true);
    void* found = Actor_GetCrimeTrackingFaction();
    void* object = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->object;
    if (object && CheckObject(object) && found)
        flags |= 0x40000000;
    if (link && link->node)
        link->node->flags &= ~0x08000000;
}
}   // namespace ns_Actor_UpdateCachedFactionData

// @f4 0x140da37c0
namespace ns_Actor_GetActorAggression {
struct SingletonData
{
    void* unk00;
    void* unk08;
    void* unk10;
};

SingletonData* BSTSingletonImplicit_ActorValue_QInstance();

struct ValueSource
{
    virtual ~ValueSource();
    virtual float GetValue(void* context);
};

struct ValueOwner
{
    ValueSource& GetSource() { return *reinterpret_cast<ValueSource*>(reinterpret_cast<uint8_t*>(this) + 0x58); }

    int Actor_GetActorAggression();
};

int ValueOwner::Actor_GetActorAggression()
{
    SingletonData* data = BSTSingletonImplicit_ActorValue_QInstance();
    return static_cast<int>(GetSource().GetValue(data->unk10));
}
}   // namespace ns_Actor_GetActorAggression

// @f4 0x140da37f0
namespace ns_Actor_GetActorAssistance {
// Returns the object owning the argument.  src: reasoned name
extern "C" void* BSTSingletonImplicit_ActorValue_QInstance(void* aSelf);

// The part of the inner object's virtual table this routine reaches.  src: reasoned name
struct InnerVtbl
{
    char pad000[0x08];
    float (*m_pfn8)(void* aSelf, void* aArg);  // 0x08
};

// The inner object at 0x58.  src: reasoned name
struct Inner
{
    InnerVtbl* m_pVtbl;  // 0x00
};

// The object holding the inner object.  src: reasoned name
struct Self
{
    char pad000[0x58];
    Inner m_inner;  // 0x58
};

// The object returned by the lookup.  src: reasoned name
struct Object
{
    char pad000[0x40];
    void* m_p40;  // 0x40
};

// Computes the inner object's value for the looked-up argument.
// src: reasoned name
int Actor_GetActorAssistance(Self* self)
{
    Object* obj = (Object*)BSTSingletonImplicit_ActorValue_QInstance(self);
    float value = self->m_inner.m_pVtbl->m_pfn8(&self->m_inner, obj->m_p40);
    return (int)value;
}
}   // namespace ns_Actor_GetActorAssistance

// @f4 0x140da3820
namespace ns_Actor_GetActorConfidence {
// The sub-object's vtable: slot 1 returns a float.  src: reasoned name
struct SubVtbl {
    void* m_pad00;                                    // +0x00
    float (*slot1)(void* self, void* pPayload);       // +0x08
};

// The sub-object at +0x58.  src: reasoned name
struct SubObject {
    SubVtbl* m_pVtable;   // +0x00
};

// The object that owns the sub-object.  src: reasoned name
struct Self {
    uint8_t m_pad00[0x58];
    SubObject m_kSub58;   // +0x58
};

// The world object returned by the lookup.  src: reasoned name
struct Target {
    uint8_t m_pad000[0x98];
    void* m_pField98;     // +0x98
};

// Looks the world object up.  src: traced callee
extern "C" Target* BSTSingletonImplicit_ActorValue_QInstance(void* self);

// Returns the sub-object's float value as an integer.  src: reasoned name
int Actor_GetActorConfidence(Self* self)
{
    Target* pTarget = BSTSingletonImplicit_ActorValue_QInstance(self);

    SubObject* pSub = &self->m_kSub58;
    float fValue = pSub->m_pVtable->slot1(pSub, pTarget->m_pField98);

    return (int)fValue;
}
}   // namespace ns_Actor_GetActorConfidence

// @f4 0x140da39b0
namespace ns_Actor_RemoveEnemyFlagFromAllFactions {
struct Object {
    uint8_t unk00[0x100];
    void* listRoot;
    uint8_t unk108[0x334];
    uint32_t flags;
};

struct Data {
    uint8_t unk00[0x60];
    void* unk60;
};

struct Node {
    Data* data;
    Node* next;
};

extern void* pPlayer_2;

Node* ExtraDataList_GetPlayerCrimeList(void* arg);
void TESFaction_SetPCAnEnemy(void* p, uint32_t a, uint32_t b);
void Actor_ClearCachedFactionFightReaction_bool(void* arg, bool flag);

void Actor_RemoveEnemyFlagFromAllFactions(Object* object)
{
    Node* node = ExtraDataList_GetPlayerCrimeList(object->listRoot);
    while (node != 0) {
        Data* data = node->data;
        if (data == 0)
            break;
        void* p = data->unk60;
        if (p != 0)
            TESFaction_SetPCAnEnemy(p, 0, 0);
        node = node->next;
    }
    uint32_t flags = object->flags;
    if (((uint8_t)(flags >> 11) & 1) != 0)
        Actor_ClearCachedFactionFightReaction_bool(pPlayer_2, true);
    object->flags &= 0xfffff7ff;
}
}   // namespace ns_Actor_RemoveEnemyFlagFromAllFactions

// @f4 0x140da3a30
namespace ns_Actor_GetFactionRank {
uint64_t ExtraDataList_GetFactionChangesExtra(uint64_t);
uint64_t ExtraFactionChanges_GetFactionRank(uint64_t, uint64_t, uint64_t);
uint64_t TESActorBaseData_GetFactionRank(uint64_t, uint64_t, uint64_t);

int Actor_GetFactionRank(int64_t argument1,uint64_t argument2,uint8_t argument3)

{
  char value1;
  int64_t value2;
  int aiStackX_8 [2];

  aiStackX_8[0] = -1;
  value2 = ExtraDataList_GetFactionChangesExtra((uint64_t)(*(uint64_t *)(argument1 + 0x100)));
  if (value2 != 0) {
    value1 = (char)(ExtraFactionChanges_GetFactionRank((uint64_t)(value2),(uint64_t)(argument2),(uint64_t)(aiStackX_8)));
    if (value1 != '\0') {
      return aiStackX_8[0];
    }
  }
  value1 = (char)(TESActorBaseData_GetFactionRank((uint64_t)(*(int64_t *)(argument1 + 0xe0) + 0x68),(uint64_t)(argument2),(uint64_t)(argument3)));
  return (int)value1;
}
}   // namespace ns_Actor_GetFactionRank

// @f4 0x140da3ac0
namespace ns_Actor_SetFactionRank {
class TESFaction;
struct FACTION_RANK;
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};
typedef BSTArray<FACTION_RANK, BSTArrayHeapAllocator> FactionRanks;
class ExtraDataList {
public:
  void AddFactionChangesExtra() throw();
};
class BSExtraData {
  char linksAndFlags[24];
};
class ExtraFactionChanges : public BSExtraData {
public:
  void AddToFaction(TESFaction *, int) throw();
  void ExpelFromFaction(TESFaction *) throw();
  bool SetFactionRank(TESFaction *, int) throw();
  bool bRemoveCrimeFaction;
  FactionRanks FactionChangesA;
  TESFaction *pCrimeFaction;
};
BSExtraData *GetFactionChangesExtraData(const ExtraDataList *) throw();
struct TESActorBaseData {
  void *vtable;
  unsigned flags;
  char data[0x44];
  bool TestFlag(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
  bool GetUsesLeveledTemplate(unsigned) const;
  void SetFactionRank(TESFaction *, char);
};
struct ActorBase {
  char form[0x68];
  TESActorBaseData actorData;
  FactionRanks FactionsA;
  char npcState[0x2c8 - 0xb8 - sizeof(FactionRanks)];
  TESFaction *pCrimeFaction;
};
template <class T, unsigned N> class BSTSmallArrayHeapAllocator {
  unsigned capacity : 31;
  unsigned local : 1;
  union {
    T storage[N];
    T *heap;
  };

public:
  BSTSmallArrayHeapAllocator() {
    capacity = 0;
    local = 1;
  }
  T *data() { return local ? storage : heap; }
  void BSTSmallArrayHeapAllocatorCore_Deallocate() throw();
};
void BSTArrayBase_ctor(BSTArrayBase *) throw();
void BSTArrayBase_dtor(BSTArrayBase *) throw();
template <class T, unsigned N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<T, N>,
                      public BSTArrayBase {
public:
  BSTSmallArray() { BSTArrayBase_ctor(this); }
  ~BSTSmallArray() {
    if (this->data()) {
      this->BSTSmallArrayHeapAllocatorCore_Deallocate();
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  class iterator {
    T *item;

  public:
    iterator(T *p) : item(p) {}
    bool operator!=(const iterator &other) const { return item != other.item; }
    iterator &operator++() {
      ++item;
      return *this;
    }
    T &operator*() const { return *item; }
  };
  iterator begin() { return size == 0 ? 0 : this->data(); }
  iterator end() { return size == 0 ? 0 : this->data() + size; }
};
typedef BSTSmallArray<TESFaction *, 128> FactionArray;
void FactionUtil_IntegrateFactionArrays(FactionArray &, const FactionRanks &,
                   const FactionRanks &) throw();

struct MiddleHighProcessData {
  char processData[0x2c];
  unsigned flags;
};
struct AIProcess {
  char processData[0x58];
  MiddleHighProcessData *middleHigh;
};
class Actor;
class TESObjectREFR {
public:
  struct Dispatch {
    void *formMethods[13];
    bool (*AddChange)(Actor *, unsigned);
    void *actorMethods[0x850 / 8 - 14];
    bool (*IsInFaction)(Actor *, TESFaction *);
  } *table;
  char formState[0x12];
  unsigned char formType;
};
class Actor : public TESObjectREFR {
  char formAndComponents[0xe0 - sizeof(TESObjectREFR)];
  ActorBase *objectReference;
  char referenceState[0x18];
  ExtraDataList *spExtraList;
  char actorState[0x2d0 - 0x108];
  unsigned m_uFlags;
  char runtimeData[0x300 - 0x2d4];
  AIProcess *currentProcess;
  char runtimeTimers[0x43c - 0x308];
  union {
    unsigned uiFlags;
    unsigned char flagBytes[4];
  };

public:
  void ClearCachedFactionFightReaction(bool);
  int GetFactionRank(const TESFaction *, bool) const;
  void SetFactionRank(TESFaction *, char);
  TESFaction *GetCrimeFaction() {
    TESFaction *f = 0;
    if (!(flagBytes[2] & 1)) {
      ExtraFactionChanges *changes = static_cast<ExtraFactionChanges *>(
          GetFactionChangesExtraData(spExtraList));
      if (changes)
        f = changes->pCrimeFaction;
      if (!f && (!changes || !changes->bRemoveCrimeFaction) && objectReference)
        f = objectReference->pCrimeFaction;
      if (f && GetFactionRank(f, false) < 0)
        f = 0;
    }
    return f;
  }
};

extern Actor *TESObjectREFR_pPlayerRefr;
struct BGSDefaultObjectManager {
  char formAndObjects[0x58];
  TESFaction *playerFaction;
};
extern BGSDefaultObjectManager &BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
namespace FactionRankChange {
struct Event {
  Actor *actor;
  TESFaction *faction;
  char rank;
};
} // namespace FactionRankChange
extern void *FactionRankChange_QEventSource() throw();
extern void BSTEventSource_FactionRankChange_Event_Notify(void *, const FactionRankChange::Event &) throw();

// src: PC_PDB_2019 0x140da3ac0
void Actor::SetFactionRank(TESFaction *apFaction, char acRank) {
  if (!apFaction)
    return;
  ActorBase *base = objectReference;
  if (base->actorData.TestFlag(5) &&
      !base->actorData.GetUsesLeveledTemplate(~0u)) {
    base->actorData.SetFactionRank(apFaction, acRank);
  } else {
    table->AddChange(this, 0x80000000u);
    FactionArray factionsA;
    ExtraFactionChanges *changes = static_cast<ExtraFactionChanges *>(
        GetFactionChangesExtraData(spExtraList));
    if (changes) {
      FactionUtil_IntegrateFactionArrays(factionsA, base->FactionsA, changes->FactionChangesA);
    } else {
      spExtraList->AddFactionChangesExtra();
      changes = static_cast<ExtraFactionChanges *>(
          GetFactionChangesExtraData(spExtraList));
    }
    bool found = false;
    for (TESFaction *faction : factionsA) {
      found = faction == apFaction;
      if (found)
        break;
    }
    if (found) {
      if (acRank == -1)
        changes->ExpelFromFaction(apFaction);
      else
        changes->SetFactionRank(apFaction, acRank);
    } else {
      changes->AddToFaction(apFaction, acRank);
    }
    if (this == TESObjectREFR_pPlayerRefr) {
      FactionRankChange::Event event = {this, apFaction, acRank};
      BSTEventSource_FactionRankChange_Event_Notify(FactionRankChange_QEventSource(), event);
    }
  }
  ClearCachedFactionFightReaction(true);
  TESFaction *crime = GetCrimeFaction();
  TESFaction *playerFaction = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance().playerFaction;
  if (playerFaction && table->IsInFaction(this, playerFaction) && crime)
    m_uFlags |= 0x40000000;
  if (currentProcess && currentProcess->middleHigh)
    currentProcess->middleHigh->flags &= ~0x08000000u;
}
}   // namespace ns_Actor_SetFactionRank

// @f4 0x140da3d60
namespace ns_Actor_ModFactionRank {
extern uint32_t Actor_GetFactionRank(uint64_t, uint64_t, uint64_t);
extern void Actor_SetFactionRank(uint64_t, uint64_t, uint32_t);

void Actor_ModFactionRank(uint64_t argument1,int64_t argument2,char argument3,uint8_t argument4)
{
  int value1;

  if ((argument2 != 0) && (value1 = Actor_GetFactionRank((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(argument4)), -1 < value1)) {
    value1 = value1 + argument3;
    if (value1 < 0) {
      value1 = 0;
    }
    Actor_SetFactionRank((uint64_t)(argument1), (uint64_t)(argument2), (uint32_t)(value1));
  }
  return;
}
}   // namespace ns_Actor_ModFactionRank

// @f4 0x140da5e20
namespace ns_Actor_CreateBloodOnWeapon {
extern "C" const float real_3f800000;
extern "C" const float real_3dcccccd;
extern "C" const float real_3ecccccd;
extern "C" float fMinBloodDamage_uValue_str;
extern "C" unsigned char bDisableAllGore_uValue_str;
extern "C" unsigned char MemoryManager_Instance_cbuffer[];
extern "C" unsigned MemoryManager_Instance_uiinitFence;
extern "C" void* TESObjectREFR_pPlayerRefr;
extern "C" void* pPlayer_2;

struct HitData;
struct Actor;
struct NiAVObject;
struct AIProcess;

struct BGSEquipIndex {
    unsigned int uiIndex;      // src: PDB 1.10.155
};

struct HitData {
    char pad0[0xc4];
    unsigned int uiFlags;      // src: PDB 1.10.155
    BGSEquipIndex equipIndex;  // src: PDB 1.10.155
};

struct TBO_InstanceData {
    void* vtable;
    volatile long refCount;    // src: PDB 1.10.155
};

struct WeaponInstance {
    void* pObject;                    // src: PDB 1.10.155
    TBO_InstanceData* spInstanceData; // src: PDB 1.10.155
};

struct BipedAnim {
    volatile long refCount;    // src: PDB 1.10.155
};

struct BipedPtr {
    BipedAnim* pPtr;           // src: PDB 1.10.155
};

struct NiChildEntry {
    NiAVObject* m_pObject;     // src: PDB 1.10.155
};

struct NiNode {
    char pad0[0x128];
    NiChildEntry* m_pBase;     // src: PDB 1.10.155
    unsigned short pad130;
    unsigned short m_usSize;   // src: PDB 1.10.155
};

struct VTable {
    char pad0[0x508];
    BipedPtr* (__fastcall* getBipedWithFlag)(void* self, bool flag);
    BipedPtr* (__fastcall* getBiped)(void* self);
};

struct TESRace {
    char pad0[0x1a0];
    unsigned int iFlags;       // src: PDB 1.10.155
};

struct Actor {
    void* vtable;
    char pad0[0x2f8];
    void* pCurrentProcess;     // src: PDB 1.10.155
    char pad308[0x110];
    TESRace* pRace;            // src: PDB 1.10.155

    void CreateBloodOnWeapon(float afDamage, const HitData& arHitData, Actor* apTarget); // src: PC_PDB_2019 0x140da5e20
};

extern "C" WeaponInstance* Actor_GetCurrentWeapon(Actor* self, WeaponInstance* out, unsigned int index);
extern "C" void* AIProcess_GetWeaponBone(void* process, const Actor* actor, const BipedPtr* biped, unsigned int index);
extern "C" void* BSTempEffectWeaponBlood_GetEffectForWeapon(NiAVObject* object);
extern "C" void BSTempEffectWeaponBlood_AddBlood(void* effect, float amount);
extern "C" float BSRandom_Float(float minValue, float maxValue);
extern "C" void BSTSmartPointer_operator_assign_BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount(BipedPtr* self, const BipedPtr* other);
extern "C" void BipedAnim_dtor(BipedAnim* self);
extern "C" void MemoryManager_UpdateInitState(unsigned char* buffer, unsigned* fence);
extern "C" void MemoryManager_Deallocate(unsigned char* buffer, BipedAnim* ptr, bool clear);

void Actor::CreateBloodOnWeapon(float afDamage, const HitData& arHitData, Actor* apTarget)
{
    if (bDisableAllGore_uValue_str != 0)
        return;

    AIProcess* pCurrentProcess = (AIProcess*)this->pCurrentProcess;
    BGSEquipIndex equipIndex = arHitData.equipIndex;
    if (apTarget == nullptr)
        return;

    TESRace* pRace = apTarget->pRace;
    if (pRace == nullptr || ((unsigned char)(pRace->iFlags >> 0x19) & 1) != 0 || pCurrentProcess == nullptr ||
        ((unsigned char)(arHitData.uiFlags >> 0xf) & 1) != 0)
        return;

    WeaponInstance weapon;
    WeaponInstance* currentWeapon = Actor_GetCurrentWeapon(this, &weapon, equipIndex.uiIndex);
    TBO_InstanceData* instanceData = weapon.spInstanceData;
    void* weaponObject = currentWeapon->pObject;
    if (instanceData != nullptr && _InterlockedDecrement(&instanceData->refCount) == 0) {
        void** vtable = (void**)instanceData->vtable;
        ((void (__fastcall*)(TBO_InstanceData*, int))vtable[0])(instanceData, 1);
    }
    if (weaponObject == nullptr || ((unsigned char)(arHitData.uiFlags >> 0x12) & 1) == 0)
        return;

    BipedPtr* bipedResult;
    if (this == TESObjectREFR_pPlayerRefr) {
        void* playerObject = pPlayer_2;
        VTable* vt = *(VTable**)playerObject;
        bipedResult = vt->getBipedWithFlag(playerObject, false);
    } else {
        VTable* vt = *(VTable**)this;
        bipedResult = vt->getBiped(this);
    }

    BipedPtr spbiped;
    spbiped.pPtr = bipedResult->pPtr;
    if (bipedResult->pPtr != nullptr)
        _InterlockedIncrement(&bipedResult->pPtr->refCount);

    {
        NiNode* weaponBone = (NiNode*)AIProcess_GetWeaponBone(pCurrentProcess, this, &spbiped, equipIndex.uiIndex);
        if (weaponBone == nullptr || weaponBone->m_usSize == 0)
            goto release;
        NiAVObject* boneObject = weaponBone->m_pBase->m_pObject;
        if (boneObject == nullptr)
            goto release;

        float minBloodDamage = fMinBloodDamage_uValue_str;
        float minDamage = real_3f800000;
        if (minBloodDamage >= minDamage)
            minDamage = minBloodDamage;
        if (!(afDamage > minDamage))
            goto release;

        void* effect = BSTempEffectWeaponBlood_GetEffectForWeapon(boneObject);
        float bloodSize = BSRandom_Float(real_3dcccccd, real_3ecccccd);
        BSTempEffectWeaponBlood_AddBlood(effect, bloodSize);

        if (this == TESObjectREFR_pPlayerRefr) {
            void* playerObject = pPlayer_2;
            VTable* vt = *(VTable**)playerObject;
            BipedPtr* playerBiped = vt->getBipedWithFlag(playerObject, true);
            BSTSmartPointer_operator_assign_BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount(&spbiped, playerBiped);
            NiNode* playerBone = (NiNode*)AIProcess_GetWeaponBone(pCurrentProcess, this, &spbiped, equipIndex.uiIndex);
            if (playerBone != nullptr && playerBone->m_usSize != 0) {
                NiAVObject* playerBoneObject = playerBone->m_pBase->m_pObject;
                if (playerBoneObject != nullptr) {
                    void* playerEffect = BSTempEffectWeaponBlood_GetEffectForWeapon(playerBoneObject);
                    BSTempEffectWeaponBlood_AddBlood(playerEffect, bloodSize);
                }
            }
        }
    }

release:
    BipedAnim* owned = spbiped.pPtr;
    if (owned != nullptr && _InterlockedDecrement(&owned->refCount) == 0) {
        BipedAnim_dtor(owned);
        if (MemoryManager_Instance_uiinitFence != 2u)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, owned, false);
    }
}
}   // namespace ns_Actor_CreateBloodOnWeapon

// @f4 0x140da7170
namespace ns_Actor_SetPlayerTeammate {
// src: PC_PDB_2019 0x140da7170

class Actor;
class TESPackage;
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

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& aInfo); // +0x08
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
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

class Calendar {
public:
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
    virtual void vf001(); virtual void vf002(); virtual void vf003(); virtual void vf004();
    virtual void vf005(); virtual void vf006(); virtual void vf007(); virtual void vf008();
    virtual void vf009(); virtual void vf010(); virtual void vf011(); virtual void vf012();
    virtual void vf013(); virtual void vf014(); virtual void vf015(); virtual void vf016();
    virtual void vf017(); virtual void vf018(); virtual void vf019(); virtual void vf020();
    virtual void vf021(); virtual void vf022(); virtual void vf023(); virtual void vf024();
    virtual void vf025(); virtual void vf026(); virtual void vf027(); virtual void vf028();
    virtual void vf029(); virtual void vf030(); virtual void vf031(); virtual void vf032();
    virtual void vf033(); virtual void vf034(); virtual void vf035(); virtual void vf036();
    virtual void vf037(); virtual void vf038(); virtual void vf039(); virtual void vf040();
    virtual void vf041(); virtual void vf042(); virtual void vf043(); virtual void vf044();
    virtual void vf045(); virtual void vf046(); virtual void vf047(); virtual void vf048();
    virtual void vf049(); virtual void vf050(); virtual void vf051(); virtual void vf052();
    virtual void vf053(); virtual void vf054(); virtual void vf055(); virtual void vf056();
    virtual void vf057(); virtual void vf058(); virtual void vf059(); virtual void vf060();
    virtual void vf061(); virtual void vf062(); virtual void vf063(); virtual void vf064();
    virtual void vf065(); virtual void vf066(); virtual void vf067(); virtual void vf068();
    virtual void vf069(); virtual void vf070(); virtual void vf071(); virtual void vf072();
    virtual void vf073(); virtual void vf074(); virtual void vf075(); virtual void vf076();
    virtual void vf077(); virtual void vf078(); virtual void vf079(); virtual void vf080();
    virtual void vf081(); virtual void vf082(); virtual void vf083(); virtual void vf084();
    virtual void vf085(); virtual void vf086(); virtual void vf087(); virtual void vf088();
    virtual void vf089(); virtual void vf090(); virtual void vf091(); virtual void vf092();
    virtual void vf093(); virtual void vf094(); virtual void vf095(); virtual void vf096();
    virtual void vf097(); virtual void vf098(); virtual void vf099(); virtual void vf100();
    virtual void vf101(); virtual void vf102(); virtual void vf103(); virtual void vf104();
    virtual void vf105(); virtual void vf106(); virtual void vf107(); virtual void vf108();
    virtual void vf109(); virtual void vf110(); virtual void vf111(); virtual void vf112();
    virtual void vf113(); virtual void vf114(); virtual void vf115(); virtual void vf116();
    virtual void vf117(); virtual void vf118(); virtual void vf119(); virtual void vf120();
    virtual void vf121(); virtual void vf122(); virtual void vf123(); virtual void vf124();
    virtual void vf125(); virtual void vf126(); virtual void vf127(); virtual void vf128();
    virtual void vf129(); virtual void vf130(); virtual void vf131(); virtual void vf132();
    virtual void vf133(); virtual void vf134(); virtual void vf135(); virtual void vf136();
    virtual void vf137(); virtual void vf138(); virtual void vf139(); virtual void vf140();
    virtual void vf141(); virtual void vf142(); virtual void vf143(); virtual void vf144();
    virtual void vf145(); virtual void vf146(); virtual void vf147(); virtual void vf148();
    virtual void vf149(); virtual void vf150(); virtual void vf151(); virtual void vf152();
    virtual void vf153(); virtual void vf154(); virtual void vf155(); virtual void vf156();
    virtual void vf157(); virtual void vf158(); virtual void vf159(); virtual void vf160();
    virtual void vf161(); virtual void vf162(); virtual void vf163(); virtual void vf164();
    virtual void vf165(); virtual void vf166(); virtual void vf167(); virtual void vf168();
    virtual void vf169(); virtual void vf170(); virtual void vf171(); virtual void vf172();
    virtual void vf173(); virtual void vf174(); virtual void vf175(); virtual void vf176();
    virtual void vf177(); virtual void vf178(); virtual void vf179(); virtual void vf180();
    virtual void vf181(); virtual void vf182(); virtual void vf183(); virtual void vf184();
    virtual void vf185(); virtual void vf186(); virtual void vf187(); virtual void vf188();
    virtual void vf189(); virtual void vf190(); virtual void vf191();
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
extern Calendar* BSTSingletonSDMBase_pinstanceS_34;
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
        float fHour = Calendar_GetHour(BSTSingletonSDMBase_pinstanceS_34);
        pCurrentProcess->SetLastTimeProcessed(fHour - 1.0f, false);
    }
}
}   // namespace ns_Actor_SetPlayerTeammate

// @f4 0x140da73d0
namespace ns_Actor_SetAttackOnSight {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt43CMask8000(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[271] |= 0x8000;
    } else {
        fields[271] &= ~0x8000;
    }
}
}   // namespace ns_Actor_SetAttackOnSight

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
namespace ns_Actor_SetProtected {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt43CMask80000(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[271] |= 0x80000;
    } else {
        fields[271] &= ~0x80000;
    }
}
}   // namespace ns_Actor_SetProtected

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
namespace ns_Actor_SetCrimeSearch {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt43CMask1000000(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[271] |= 0x1000000;
    } else {
        fields[271] &= ~0x1000000;
    }
}
}   // namespace ns_Actor_SetCrimeSearch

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
namespace ns_Actor_SetNotShowOnStealthMeter {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt43CMask4000000(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[271] |= 0x4000000;
    } else {
        fields[271] &= ~0x4000000;
    }
}
}   // namespace ns_Actor_SetNotShowOnStealthMeter

// @f4 0x140da74b0
namespace ns_Actor_GetCanDoFavor {
struct Object;

struct Object
{
	char pad00[0x130];
	unsigned int u130;
	char pad134[0x308];
	unsigned int u43c;
	unsigned int u440;
};

extern unsigned __int64 pPlayer_2;
unsigned char Actor_IsInCombatWithActor(Object*, unsigned __int64);

unsigned char Actor_GetCanDoFavor(Object* apThis, unsigned char auiArg1)
{
	if (((unsigned char)(apThis->u43c >> 7) & 1))
	{
	unsigned char r0 = Actor_IsInCombatWithActor(apThis, pPlayer_2);
	if (!(unsigned char)r0)
	{
	if (!((unsigned char)(apThis->u440 >> 0xd) & 1))
	{
	unsigned int v0 = apThis->u130 & 0x1e0000;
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
char* PlayerCharacter_GetActorDoingPlayerCommand_PlayerCharacter(char*);
void Actor_SetCommandState(char*, uint32_t, uint32_t);
void PlayerCharacter_SetActorDoingPlayerCommand(char*, uint32_t);
extern char* pPlayer_2;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void Actor_SetCanDoFavor(char* arg0, uint8_t arg1)
{
    if (arg1 != 0) {
        *reinterpret_cast<uint32_t*>((arg0 + 0x43C)) |= 0x80;
        return;
    }
    *reinterpret_cast<uint32_t*>((arg0 + 0x43C)) &= 0xFFFFFF7F;
    char* value1 = pPlayer_2;
    char* result2 = PlayerCharacter_GetActorDoingPlayerCommand_PlayerCharacter(value1);
    if (result2 == arg0) {
        Actor_SetCommandState(arg0, 0, 0);
        char* value4 = pPlayer_2;
        PlayerCharacter_SetActorDoingPlayerCommand(value4, 0);
    }
}
}   // namespace ns_Actor_SetCanDoFavor

// @f4 0x140da75a0
namespace ns_Actor_IsImmobile {
struct Actor_IsImmobile_Struct {
    uint8_t unk00[0x418];
    void* unk418;
};

struct Actor_IsImmobile_Data {
    uint8_t unk00[0x1a0];
    uint32_t unk1a0;
};

extern "C" uint32_t Actor_IsImmobile(Actor_IsImmobile_Struct* self)
{
    void* data_ptr = self->unk418;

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

struct NiPoint3 {
    float x;
    float y;
    float z;
};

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
namespace ns_Actor_IsChild {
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
}   // namespace ns_Actor_IsChild

// @f4 0x140da7680
namespace ns_Actor_CanChildUseObject {
struct Form
{
    char pad00[0x10];
    uint32_t flags;             // 0x10
    char pad14[6];
    uint8_t type;               // 0x1a

    uint8_t IsFlagged() const
    {
        uint32_t t = flags;
        t >>= 29;
        t &= 1;
        return (uint8_t)t;
    }
};

struct Object
{
    char pad00[0xe0];
    Form* form;       // 0xe0
};

class Handler
{
public:
    uint8_t Actor_CanChildUseObject(Object* object);
};

uint8_t Handler::Actor_CanChildUseObject(Object* object)
{
    Form* form = object->form;
    uint32_t type = form->type;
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

struct ActorLocation
{
    void* vtable;
    uint8_t locationState[0x2a];
    uint8_t flags;
};

extern GameClock* BSTSingletonSDMBase_pinstanceS_34;

int32_t Calendar_GetHoursPassed(GameClock* clock);
bool TESObjectREFR_HasLocationRefType(Actor* actor, void* location);
ActorLocation* TESObjectREFR_GetEncounterZone(Actor* actor);
bool TESObjectREFR_GetRefRespawns(Actor* actor);
void BGSLocation_SetRefMetaDataSeenTime(uint32_t formId, int32_t updateTime);

void Actor_SetLastSeenTime(Actor* actor, int32_t updateTime)
{
    if (updateTime == -1)
    {
        actor->iLastSeenTime = Calendar_GetHoursPassed(BSTSingletonSDMBase_pinstanceS_34);
    }
    else
    {
        actor->iLastSeenTime = updateTime;
    }

    if (TESObjectREFR_HasLocationRefType(actor, 0))
    {
        int32_t recordedTime = actor->iLastSeenTime;
        ActorLocation* location = TESObjectREFR_GetEncounterZone(actor);
        if ((location && (location->flags & 1)) || !TESObjectREFR_GetRefRespawns(actor))
        {
            recordedTime = -1;
        }
        BGSLocation_SetRefMetaDataSeenTime(actor->iFormID, recordedTime);
    }
}
}   // namespace ns_Actor_SetLastSeenTime

// @f4 0x140da8850
namespace ns_Actor_IsTryingToEnterFurniture {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool Actor_IsTryingToEnterFurniture(char* arg0)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x134));
    uint32_t value2 = value1 >> 0x12;
    uint32_t value3 = value2 & 3;
    uint32_t value4 = value3 - 1;
    bool value5 = (value4 & 0xFFFFFFFD) == 0;
    return value5;
}
}   // namespace ns_Actor_IsTryingToEnterFurniture

// @f4 0x140da8ad0
namespace ns_Actor_IsInAir {
extern "C" void* AIProcess_GetCharController(void* self);
extern "C" int hknpCharacterContext_getState(void* self);
extern "C" void* hknpCharacterStateManager_getState(void* self, uint32_t id);

struct Cls {
    uint8_t unk00[0x300];
    void* unk300;
};

struct Cls_inner {
    uint8_t unk00[0x2a0];
    uint8_t unk2a0[0x18];
    void* unk2b8;
};

extern "C" bool Actor_IsInAir(Cls* self)
{
    void* p = self->unk300;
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
                void* r2 = hknpCharacterStateManager_getState(b, static_cast<uint32_t>(id2));
                void** vtbl = *reinterpret_cast<void***>(r2);
                int v = reinterpret_cast<int(*)(void*)>(vtbl[4])(r2);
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
int AIProcess_GetPackageThatIsRunning_AIProcess_2(Part* part);

// An object with an optional part at +0x300.  src: reasoned name
struct Owner {
    char unknown000[0x300];
    Part* part;

    int Actor_GetCurrentPackage();
};

// Hands the part on when there is one.
int Owner::Actor_GetCurrentPackage()
{
    if (part)
        return AIProcess_GetPackageThatIsRunning_AIProcess_2(part);
    return 0;
}
}   // namespace ns_Actor_GetCurrentPackage

// @f4 0x140da8e80
namespace ns_Actor_IsinDialogue {
struct Object;
struct Result0;

struct Object
{
	char pad00[0x300];
	unsigned __int64 u300;
};

struct Result0
{
	char pad00[0x24];
	unsigned char u24;
};

Result0* AIProcess_GetPackageThatIsRunning_AIProcess_2(unsigned __int64);

unsigned char Actor_IsinDialogue(Object* apThis)
{
	unsigned __int64 v0 = apThis->u300;
	if (v0)
	{
	Result0* r0 = AIProcess_GetPackageThatIsRunning_AIProcess_2(v0);
	Result0* v1 = r0;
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

struct Cls_140da9580 {
    uint8_t unk00[0x300];
    void* ptr300;
    uint8_t unk308[0x84];
    float f38c;
};

extern "C" void Actor_PauseCurrentDialogue(Cls_140da9580* self)
{
    void* p = self->ptr300;
    if (p == nullptr) {
        return;
    }
    void* q = AIProcess_GetSoundHandle(p, 0);
    uint64_t v = *reinterpret_cast<uint64_t*>(q);
    uint64_t local = v;
    if (!BSSoundHandle_IsValid(&local)) {
        if (0.0f >= self->f38c) {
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

struct Cls_140da9580 {
    uint8_t unk00[0x300];
    void* ptr300;
    uint8_t unk308[0x84];
    float f38c;
};

extern "C" void Actor_ResumeCurrentDialogue(Cls_140da9580* self)
{
    void* p = self->ptr300;
    if (p == nullptr) {
        return;
    }
    void* q = AIProcess_GetSoundHandle(p, 0);
    uint64_t v = *reinterpret_cast<uint64_t*>(q);
    uint64_t local = v;
    if (!BSSoundHandle_IsValid(&local)) {
        if (0.0f >= self->f38c) {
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
class BaseFormComponent;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BGSScene;
class BSFaceGenNiNode;
class BSFixedString;
class DialogueResponse;
class MagicCaster;
class NiAVObject;
class TargetEntry;
class TESFile;
class TESTopicInfo;
class TrapEntry;
struct FORM;

namespace MagicSystem
{
	enum CastingSource : int;
}

class TESForm
{
public:
	virtual ~TESForm();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void CopyComponent(BaseFormComponent* source);
	virtual void InitializeData();
	virtual void ClearData();
	virtual bool Load(TESFile* file);
	virtual void Unk0A();
	virtual bool LoadEdit(TESFile* file);
	virtual void Unk0C();
	virtual bool AddChange(int flags);
	virtual void Unk0E();
	virtual void Unk0F();
	virtual bool CheckSaveGame(BGSSaveFormBuffer* buffer) const;
	virtual void SaveGame(BGSSaveFormBuffer* buffer);
	virtual void LoadGame(BGSLoadFormBuffer* buffer);
	virtual void InitLoadGame(BGSLoadFormBuffer* buffer);
	virtual void FinishLoadGame(BGSLoadFormBuffer* buffer);
	virtual void Revert(BGSLoadFormBuffer* buffer);
	virtual void Unk16();
	virtual void Unk17();
	virtual void Unk18();
	virtual void Unk19();
	virtual void GetFormDetailedString(char* buffer, unsigned int size) const;
	virtual void Unk1B();
	virtual void Unk1C();
	virtual void Unk1D();
	virtual void Unk1E();
	virtual void Unk1F();
	virtual void Unk20();
	virtual void Unk21();
	virtual bool GetObstacle() const;
	virtual void Unk23();
	virtual void Unk24();
	virtual void Unk25();
	virtual void Unk26();
	virtual void Unk27();
	virtual void Unk28();
	virtual void SetAltered(bool altered);
	virtual void Unk2A();
	virtual void Unk2B();
	virtual void Unk2C();
	virtual void Unk2D();
	virtual void Unk2E();
	virtual void Unk2F();
	virtual void Unk30();
	virtual void Unk31();
	virtual void Unk32();
	virtual void Unk33();
	virtual void Unk34();
	virtual const char* GetTextForParsedSubTag(const BSFixedString& tag) const;
	virtual void Copy(TESForm* source);
	virtual bool BelongsInGroup(FORM* group, bool allowParent, bool allowCurrent);
	virtual void Unk38();
	virtual void Unk39();
	virtual void Unk3A();
	virtual void Unk3B();
	virtual void Unk3C();
	virtual void Unk3D();
	virtual void Unk3E();
	virtual void Unk3F();
	virtual void Unk40();
	virtual void SetFormID(unsigned int formID, bool updateFile);
	virtual void Unk42();
	virtual void Unk43();
	virtual void Unk44();
	virtual void Unk45();
	virtual void Unk46();
	virtual void Unk47();
	virtual void Unk48();
	virtual void Unk49();

private:
	unsigned char formData[0x18];
};

class TESObjectREFR : public TESForm
{
public:
	virtual void Predestroy();
	virtual void Unk4B();
	virtual void Unk4C();
	virtual bool GetEditorLocation(NiPoint3& location, NiPoint3& rotation, TESForm*& cell, TESForm* reference);
	virtual void Unk4E();
	virtual void Unk4F();
	virtual void Update3DPosition(bool updateHavok);
	virtual void UpdateSoundCallBack(bool reset);
	virtual bool SetDialoguewithPlayer(bool inDialogue, bool force, TESTopicInfo* topic);
	virtual void Unk53();
	virtual void Unk54();
	virtual void Unk55();
	virtual void Unk56();
	virtual void Unk57();
	virtual void Unk58();
	virtual void Unk59();
	virtual void Unk5A();
	virtual void Unk5B();
	virtual void Unk5C();
	virtual void SetCurrentScene(BGSScene* scene);
	virtual bool UpdateInDialogue(DialogueResponse* response, bool interrupted);
	virtual void Unk5F();
	virtual void Unk60();
	virtual void StopCurrentDialogue(bool force);
	virtual void FadeCurrentDialogue();
	virtual void Unk63();
	virtual void Unk64();
	virtual void SetActorCause(ActorCause* cause);
	virtual void Unk66();
	virtual void Unk67();
	virtual float GetActorHeightOrRefBound() const;
	virtual void Unk69();
	virtual void Unk6A();
	virtual void SetStartingPosition(const NiPoint3& position);
	virtual void UpdateRefLight(float delta);
	virtual void Unk6D();
	virtual void Unk6E();
	virtual void Unk6F();
	virtual void Unk70();
	virtual void DoTrap(TrapEntry* trap, TargetEntry* target);
	virtual void Unk72();
	virtual void Unk73();
	virtual void Unk74();
	virtual void RemoveAllObjectsWorn();
	virtual void Unk76();
	virtual void Unk77();
	virtual void Unk78();
	virtual void Unk79();
	virtual void Unk7A();
	virtual NiPoint3 GetLookingAtLocation() const;
	virtual MagicCaster* GetMagicCaster(MagicSystem::CastingSource source);
	virtual void Unk7D();
	virtual void Unk7E();
	virtual void Unk7F();
	virtual void Unk80();
	virtual BSFaceGenNiNode* GetFaceNodeSkinned();
	virtual void Unk82();
	virtual void Unk83();
	virtual bool DetachHavok(NiAVObject* object);
	virtual void InitHavok();
	virtual NiAVObject* Load3D(bool background);
	virtual void Release3DRelatedData();
	virtual void Set3D(NiAVObject* object, bool queue);
	virtual bool ShouldBackgroundClone() const;
	virtual void Unk8A();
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
namespace ns_Actor_ChangeDialogueAnimation {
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
}   // namespace ns_Actor_ChangeDialogueAnimation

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
Target_140da99e0* AIProcess_GetPackageThatIsRunning_AIProcess_2(void* linked);

void Actor_SoundFileCallBack(Owner_140da99e0* owner, uint8_t enable)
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
        Target_140da99e0* target = AIProcess_GetPackageThatIsRunning_AIProcess_2(linked);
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
class TESObjectCELL;

struct BGSPackageDataList
{
    bool QUsesCurrLoc() const;
};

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

struct AIProcess;
TESPackage* AIProcess_GetPackageThatIsRunning_AIProcess_2(AIProcess* process) throw();   // AIProcess::GetPackageThatIsRunning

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
        TESPackage* package = AIProcess_GetPackageThatIsRunning_AIProcess_2(pCurrentProcess);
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
struct Object;

struct Object
{
    uint8_t pad0[0xb8];
    void* mb8; // +0xb8
    uint8_t padc0[0x8];
    float mc8; // +0xc8
    uint8_t padcc[0x4];
    unsigned char md0; // +0xd0
    uint8_t padd1[0x2f];
    void* m100; // +0x100
    uint8_t pad108[0x1f8];
    void* m300; // +0x300
};

void* ExtraDataList_GetPackageStartLocation(void*);
void* TESObjectREFR_GetWorldSpace(void*);
void* TESObjectREFR_SetPackageStartLocation(void*, void*, void*, void*, float);
void* AIProcess_GetPackageThatIsRunning_AIProcess_2(void*);

void Actor_UpdatePackageStartLocation(Object* apArg1)
{
    void* result = ExtraDataList_GetPackageStartLocation(apArg1->m100);
    if (result != 0 && apArg1->m300 != 0)
    {
        void* result2 = AIProcess_GetPackageThatIsRunning_AIProcess_2(apArg1->m300);
        if (0 != result2)
        {
            void* value3 = apArg1->mb8;
            TESObjectREFR_SetPackageStartLocation(apArg1, (TESObjectREFR_GetWorldSpace(apArg1)), value3, &apArg1->md0, apArg1->mc8);
        }
    }
}
}   // namespace ns_Actor_UpdatePackageStartLocation

// @f4 0x140daa2c0
namespace ns_Actor_GetActorKnowledge {
struct Part;
int AIProcess_GetActorKnowledge(Part* part);

// An object with an optional part at +0x300.  src: reasoned name
struct Owner {
    char unknown000[0x300];
    Part* part;

    int Actor_GetActorKnowledge();
};

// Hands the part on when there is one.
int Owner::Actor_GetActorKnowledge()
{
    if (part)
        return AIProcess_GetActorKnowledge(part);
    return 0;
}
}   // namespace ns_Actor_GetActorKnowledge

// @f4 0x140daa2e0
namespace ns_Actor_CreateActorKnowledge {
struct Actor_OnArchetypeChanged_Object
{
    uint64_t unk_field_1;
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
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint64_t unk_field_31;
    uint64_t unk_field_32;
    uint64_t unk_field_33;
    uint64_t unk_field_34;
    uint64_t unk_field_35;
    uint64_t unk_field_36;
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
    uint64_t unk_field_80;
    uint64_t unk_field_81;
    uint64_t unk_field_82;
    uint64_t unk_field_83;
    uint64_t unk_field_84;
    uint64_t unk_field_85;
    uint64_t unk_field_86;
    uint64_t unk_field_87;
    uint64_t unk_field_88;
    uint64_t unk_field_89;
    uint64_t unk_field_90;
    uint64_t unk_field_91;
    uint64_t unk_field_92;
    uint64_t unk_field_93;
    uint64_t unk_field_94;
    uint64_t unk_field_95;
    uint64_t unk_field_96;
    void* unk300;
};

extern "C" void AIProcess_CreateActorKnowledge(void* rcx, Actor_OnArchetypeChanged_Object* rdx, void* r8);

extern "C" void Actor_CreateActorKnowledge(Actor_OnArchetypeChanged_Object* rcx, void* rdx)
{
    void* target = rcx->unk300;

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
char* Actor_GetDetectionState(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x300));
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
extern "C" void* AIProcess_CreateActorKnowledge(void* self, void* a, void* b);
extern "C" void ActorKnowledge_AddDetectionListener(void* self, void* a, uint32_t b);

struct Cls {
    uint8_t unk00[0x300];
    void* unk300;
};

extern "C" bool Actor_AddDetectionListener(Cls* self, void* a, void* b, uint32_t c)
{
    void* rax = self->unk300;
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
void Actor_RemoveDetectionListener(char* arg0, char* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x300));
    if (value1 != 0) {
        char* result2 = AIProcess_GetActorKnowledge(value1);
        if (result2 != 0) {
            ActorKnowledge_RemoveDetectionListener(result2, arg2);
        }
        return;
    }
}
}   // namespace ns_Actor_RemoveDetectionListener

// @f4 0x140daa460
namespace ns_Actor_RequestLOS {
// Owner of the data looked up here; the flag at +0xdf marks a disallowed mode.
// src: reasoned name
struct DataOwner {
    uint8_t pad000[0xdf];
    uint8_t m_blocked;      // 0x0df
};

struct Context {
    uint8_t pad000[0x300];
    DataOwner* m_owner;     // 0x300
};

// The record selected by index; bit 2 of its flags is the answer.
// src: reasoned name
struct LookupRecord {
    uint8_t pad000[0x50];
    uint32_t m_flags;       // 0x050
};

extern "C" void* AIProcess_CreateActorKnowledge(DataOwner* owner, Context* context, void* source);
extern "C" LookupRecord* ActorKnowledge_RequestDetectionState(void* table, uint32_t index);

// Reports whether the record selected for the given source has bit 2 set.
// src: reasoned name
bool Actor_RequestLOS(Context* context, void* source, uint32_t index)
{
    DataOwner* owner;
    LookupRecord* record;
    if (!(source != 0
          && (owner = context->m_owner) != 0
          && owner->m_blocked == 0
          && (record = (LookupRecord*)AIProcess_CreateActorKnowledge(owner, context, source)) != 0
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
struct AIOwner
{
    char pad0[0x300];
    AIState* m_pState;  // +0x300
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
bool Actor_Request360LOS(AIOwner* aOwner, void* aTarget, int aMode)
{
    if (aTarget)
    {
        AIState* state = aOwner->m_pState;
        if (state && !state->m_bFlagDF)
        {
            void* process = AIProcess_CreateActorKnowledge(state, aOwner, aTarget);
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
uint32_t Actor_RequestLOSLocation(char* arg0, char* arg1, uint32_t arg2)
{
    if (arg1 != 0) {
        char* value1 = *reinterpret_cast<char**>((arg0 + 0x300));
        if (value1 != 0) {
            uint8_t value2 = *reinterpret_cast<uint8_t*>((value1 + 0xDF));
            if (value2 == 0) {
                char* result3 = AIProcess_CreateActorKnowledge(value1, arg0, arg1);
                if (result3 != 0) {
                    char* result4 = ActorKnowledge_RequestDetectionState(result3, arg2);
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
    uint8_t unkDF;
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
    if (apTarget && pCurrentProcess && !pCurrentProcess->unkDF) {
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
uint32_t Actor_RequestVisualDetectionLevel(char* arg0, char* arg1, uint32_t arg2)
{
    if (arg1 != 0) {
        char* value1 = *reinterpret_cast<char**>((arg0 + 0x300));
        if (value1 != 0) {
            uint8_t value2 = *reinterpret_cast<uint8_t*>((value1 + 0xDF));
            if (value2 == 0) {
                char* result3 = AIProcess_CreateActorKnowledge(value1, arg0, arg1);
                if (result3 != 0) {
                    char* result4 = ActorKnowledge_RequestDetectionState(result3, arg2);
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
uint32_t Actor_RequestSoundDetectionLevel(char* arg0, char* arg1, uint32_t arg2)
{
    if (arg1 != 0) {
        char* value1 = *reinterpret_cast<char**>((arg0 + 0x300));
        if (value1 != 0) {
            uint8_t value2 = *reinterpret_cast<uint8_t*>((value1 + 0xDF));
            if (value2 == 0) {
                char* result3 = AIProcess_CreateActorKnowledge(value1, arg0, arg1);
                if (result3 != 0) {
                    char* result4 = ActorKnowledge_RequestDetectionState(result3, arg2);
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
class MemoryManager;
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
  virtual void Slot142();
  virtual void Slot143();
  virtual void Slot144();
  virtual void Slot145();
  virtual void Slot146();
  virtual void Slot147();
  virtual void Slot148();
  virtual void Slot149();
  virtual void Slot150();
  virtual void Slot151();
  virtual void Slot152();
  virtual void Slot153();
  virtual void Slot154();
  virtual void Slot155();
  virtual void Slot156();
  virtual void Slot157();
  virtual void Slot158();
  virtual void Slot159();
  virtual void Slot160();
  virtual void Slot161();
  virtual void Slot162();
  virtual void Slot163();
  virtual void Slot164();
  virtual void Slot165();
  virtual void Slot166();
  virtual void Slot167();
  virtual void Slot168();
  virtual void Slot169();
  virtual void Slot170();
  virtual void Slot171();
  virtual void Slot172();
  virtual void Slot173();
  virtual void Slot174();
  virtual void Slot175();
  virtual void Slot176();
  virtual void Slot177();
  virtual void Slot178();
  virtual void Slot179();
  virtual void Slot180();
  virtual void Slot181();
  virtual void Slot182();
  virtual void Slot183();
  virtual void Slot184();
  virtual void Slot185();
  virtual void Slot186();
  virtual void Slot187();
  virtual void Slot188();
  virtual void Slot189();
  virtual void Slot190();
  virtual void Slot191();
  virtual void Slot192();
  virtual void Slot193();
  virtual void Slot194();
  virtual void Slot195();
  virtual void Slot196();
  virtual void Slot197();
  virtual void Slot198();
  virtual void Slot199();
  virtual void Slot200();
  virtual void Slot201();
  virtual void Slot202();
  virtual void Slot203();
  virtual void Slot204();
  virtual void Slot205();
  virtual void Slot206();
  virtual void Slot207();
  virtual void Slot208();
  virtual void Slot209();
  virtual void Slot210();
  virtual void Slot211();
  virtual void Slot212();
  virtual void Slot213();
  virtual void Slot214();
  virtual void Slot215();
  virtual void Slot216();
  virtual void Slot217();
  virtual void Slot218();
  virtual void Slot219();
  virtual void Slot220();
  virtual void Slot221();
  virtual void Slot222();
  virtual void Slot223();
  virtual void Slot224();
  virtual void Slot225();
  virtual void Slot226();
  virtual void Slot227();
  virtual void Slot228();
  virtual void Slot229();
  virtual void Slot230();
  virtual void Slot231();
  virtual void Slot232();
  virtual void Slot233();
  virtual void Slot234();
  virtual void Slot235();
  virtual void Slot236();
  virtual void Slot237();
  virtual void Slot238();
  virtual void Slot239();
  virtual void Slot240();
  virtual void Slot241();
  virtual void Slot242();
  virtual void Slot243();
  virtual void Slot244();
  virtual void Slot245();
  virtual void Slot246();
  virtual void Slot247();
  virtual void Slot248();
  virtual void Slot249();
  virtual void Slot250();
  virtual void Slot251();
  virtual void Slot252();
  virtual void Slot253();
  virtual void Slot254();
  virtual void Slot255();
  virtual void Slot256();
  virtual void Slot257();
  virtual void Slot258();
  virtual void Slot259();
  virtual void Slot260();
  virtual void Slot261();
  virtual void Slot262();
  virtual void Slot263();
  virtual void Slot264();
  virtual void Slot265();
  virtual void Slot266();
  virtual void Slot267();
  virtual void Slot268();
  virtual void Slot269();
  virtual void Slot270();
  virtual void Slot271();
  virtual void Slot272();
  virtual void Slot273();
  virtual void Slot274();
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
namespace ns_Actor_CalculateLOS_TESObjectREFR_float {
class NiAVObject;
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
}   // namespace ns_Actor_CalculateLOS_TESObjectREFR_float

// @f4 0x140daab90
namespace ns_Actor_CalculateLOS_TESObjectREFR_NiPoint3_float {
class NiAVObject;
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
}   // namespace ns_Actor_CalculateLOS_TESObjectREFR_NiPoint3_float

// @f4 0x140dae3f0
namespace ns_Actor_SetPathfindingGoal_Actor_2 {
extern "C" void* Actor_GetCurrentActorMover(void* a1, void* a2, void* a3, void* a4);
extern "C" void ActorMover_SetGoal_ActorMover_2(void* handle, void* a2, void* a3, void* a4, float a5, uint64_t a6);

// The per-thread flag at TLS offset 0x9c0.  src: reasoned name
extern "C" __declspec(thread) int32_t etMemContextS_2;

// src: reasoned name — runs the operation with the thread flag set.
void Actor_SetPathfindingGoal_Actor_2(void* a1, void* a2, void* a3, void* a4, float a5, uint64_t a6)
{
    int32_t saved = etMemContextS_2;
    etMemContextS_2 = 0x4a;

    ActorMover_SetGoal_ActorMover_2(Actor_GetCurrentActorMover(a1, a2, a3, a4), a2, a3, a4, a5, a6);

    etMemContextS_2 = saved;
}
}   // namespace ns_Actor_SetPathfindingGoal_Actor_2

// @f4 0x140dae490
namespace ns_Actor_SetPathfindingGoal_TESObjectREFR_float_BSPathingAvoidNodeArray {
extern __declspec(thread) int etMemContextS_2;
void* Actor_GetCurrentActorMover(void*, void*, float, void*);
void* ActorMover_SetGoal_TESObjectREFR_float_BSPathingAvoidNodeArray(void*, void*, float, void*);

void Actor_SetPathfindingGoal_TESObjectREFR_float_BSPathingAvoidNodeArray(void* apArg1, void* apArg2, float apArg3, void* apArg4)
{
    int value = etMemContextS_2;
    etMemContextS_2 = 0x4a;
    void* result = Actor_GetCurrentActorMover(apArg1, apArg2, apArg3, apArg4);
    ActorMover_SetGoal_TESObjectREFR_float_BSPathingAvoidNodeArray(result, apArg2, apArg3, apArg4);
    etMemContextS_2 = value;
}
}   // namespace ns_Actor_SetPathfindingGoal_TESObjectREFR_float_BSPathingAvoidNodeArray

// @f4 0x140dae520
namespace ns_Actor_SetPathfindingGoalAndAngle_Actor {
extern __declspec(thread) int etMemContextS_2;
void* Actor_GetCurrentActorMover(void*, void*, void*, void*);
void* ActorMover_SetGoalAndAngle_ActorMover(void*, void*, void*, void*, float, float, float, void*);

void Actor_SetPathfindingGoalAndAngle_Actor(void* apArg1, void* apArg2, void* apArg3, void* apArg4, float apArg5, float apArg6, float apArg7, void* apArg8)
{
    int value = etMemContextS_2;
    etMemContextS_2 = 0x4a;
    ActorMover_SetGoalAndAngle_ActorMover((Actor_GetCurrentActorMover(apArg1, apArg2, apArg3, apArg4)), apArg2, apArg3, apArg4, apArg5, apArg6, apArg7, apArg8);
    etMemContextS_2 = value;
}
}   // namespace ns_Actor_SetPathfindingGoalAndAngle_Actor

// @f4 0x140dae5e0
namespace ns_Actor_SetPathfindingGoalAndAngle_TESObjectREFR_float_float_BSPathingAvoidNodeArray {
extern __declspec(thread) int etMemContextS_2;
void* Actor_GetCurrentActorMover(void*, void*);
void* ActorMover_SetGoalAndAngle_TESObjectREFR_float_float_BSPathingAvoidNodeArray(void*, void*, float, float, void*);

void Actor_SetPathfindingGoalAndAngle_TESObjectREFR_float_float_BSPathingAvoidNodeArray(void* apArg1, void* apArg2, float apArg3, float apArg4, void* apArg5)
{
    int value = etMemContextS_2;
    etMemContextS_2 = 0x4a;
    ActorMover_SetGoalAndAngle_TESObjectREFR_float_float_BSPathingAvoidNodeArray((Actor_GetCurrentActorMover(apArg1, apArg2)), apArg2, apArg3, apArg4, apArg5);
    etMemContextS_2 = value;
}
}   // namespace ns_Actor_SetPathfindingGoalAndAngle_TESObjectREFR_float_float_BSPathingAvoidNodeArray

// @f4 0x140dae680
namespace ns_Actor_SetPathfindingFlee {
void ActorMover_SetFlee(void*, void*);
void* Actor_GetCurrentActorMover(void*, void*);

void Actor_SetPathfindingFlee(void* apArg1, void* apArg2)
{
    void* result = Actor_GetCurrentActorMover(apArg1, apArg2);
    ActorMover_SetFlee(result, apArg2);
}
}   // namespace ns_Actor_SetPathfindingFlee

// @f4 0x140dae6b0
namespace ns_Actor_SetPathfindingLOSGoal {
void ActorMover_SetGoalFromLOSRequest(void*, void*);
void* Actor_GetCurrentActorMover(void*, void*);

void Actor_SetPathfindingLOSGoal(void* apArg1, void* apArg2)
{
    void* result = Actor_GetCurrentActorMover(apArg1, apArg2);
    ActorMover_SetGoalFromLOSRequest(result, apArg2);
}
}   // namespace ns_Actor_SetPathfindingLOSGoal

// @f4 0x140dae6e0
namespace ns_Actor_SetPathfindingHide {
void ActorMover_SetHide(void*, void*);
void* Actor_GetCurrentActorMover(void*, void*);

void Actor_SetPathfindingHide(void* apArg1, void* apArg2)
{
    void* result = Actor_GetCurrentActorMover(apArg1, apArg2);
    ActorMover_SetHide(result, apArg2);
}
}   // namespace ns_Actor_SetPathfindingHide

// @f4 0x140dae710
namespace ns_Actor_SetPathfindingSafeStraightLine {
void ActorMover_SetSafeStraightLine(void*, void*);
void* Actor_GetCurrentActorMover(void*, void*);

void Actor_SetPathfindingSafeStraightLine(void* apArg1, void* apArg2)
{
    void* result = Actor_GetCurrentActorMover(apArg1, apArg2);
    ActorMover_SetSafeStraightLine(result, apArg2);
}
}   // namespace ns_Actor_SetPathfindingSafeStraightLine

// @f4 0x140dae8e0
namespace ns_Actor_GetCurrentPathingRequest {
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
void ActorMover_GetCurrentSolution(void*, void*);
void* Actor_GetCurrentActorMover(void*, void*);

void Actor_GetCurrentPathingSolution(void* apArg1, void* apArg2)
{
    void* result = Actor_GetCurrentActorMover(apArg1, apArg2);
    ActorMover_GetCurrentSolution(result, apArg2);
}
}   // namespace ns_Actor_GetCurrentPathingSolution

// @f4 0x140dae940
namespace ns_Actor_RequestRotate_NiPoint3_float {
// addr: 0x140dae940

class NiPoint3
{
public:
    NiPoint3(const NiPoint3& o) throw() : x(o.x), y(o.y), z(o.z) {}
    float x, y, z;
};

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

class TESObjectREFR;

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
    bool ActorMover_RequestRotateActor_NiPoint3_float(NiPoint3 aTargetPoint, float afAngleTolerance);
};

class Actor
{
public:
    bool Actor_IsMobile() const;
    ActorMover* Actor_GetCurrentActorMover() const;
    bool Actor_RequestRotate_NiPoint3_float(NiPoint3 aTargetPoint, float afAngleTolerance);

    char pad00[0x130];
    unsigned int pad130 : 14;
    unsigned int moveMode : 3;
    unsigned int pad131 : 15;
    char pad134[0x300 - 0x134];
    AIProcess* pCurrentProcess;         // 0x300

    unsigned int GetMoveState() const { return moveMode; }
};

// src: reasoned from PC_PDB_2019 0x140dae940 names
bool Actor::Actor_RequestRotate_NiPoint3_float(NiPoint3 aTargetPoint, float afAngleTolerance)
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
                bResult = Actor_GetCurrentActorMover()->ActorMover_RequestRotateActor_NiPoint3_float(aTargetPoint, afAngleTolerance);
        }
    }
    return bResult;
}
}   // namespace ns_Actor_RequestRotate_NiPoint3_float

// @f4 0x140daea10
namespace ns_Actor_RequestRotate_float_float {
// src: PC_PDB_2019 0x140daea10
// Actor::RequestRotate(float afTargetAngle, float afAngleTolerance)

class TESObjectREFR;
class ActorMover;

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

class ActorMover
{
public:
	bool RequestRotateActor(float afTargetAngle, float afAngleTolerance);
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
}   // namespace ns_Actor_RequestRotate_float_float

// @f4 0x140daeab0
namespace ns_Actor_RequestRotate_Actor {
struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
};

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
    bool ActorMover_RequestRotateActor_ActorMover(NiPoint3 position, void* target, float speed);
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
                result = Actor_GetCurrentActorMover()->ActorMover_RequestRotateActor_ActorMover(position, target, speed);
        }
    }
    return result;
}
}   // namespace ns_Actor_RequestRotate_Actor

// @f4 0x140daeb70
namespace ns_Actor_RequestRotate_Actor_2 {
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    uint32_t value;
};

template <class T, class Handle> class BSPointerHandle : public Handle {};

class TESObjectREFR;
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

class BSPathingRequest;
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
}   // namespace ns_Actor_RequestRotate_Actor_2

// @f4 0x140daec10
namespace ns_Actor_RotateActor {
extern __declspec(thread) int etMemContextS_2;

extern "C" void* TESObjectREFR_pPlayerRefr;
extern "C" bool Actor_IsMobile(void* self);
extern "C" bool Actor_IsOnMovingObject(void* self, bool flag);
extern "C" void* Actor_GetCurrentActorMover(void* self);
extern "C" bool ActorMover_RequestRotateActor_float_float(void* mover, float angle, float tolerance);

struct StateGuard
{
    int saved;
    StateGuard() : saved(etMemContextS_2) { etMemContextS_2 = 0x4a; }
    ~StateGuard() { etMemContextS_2 = saved; }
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
    return ActorMover_RequestRotateActor_float_float(mover, afTargetAngle, afAngleTolerance);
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
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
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
    virtual bool v192(bool flag);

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
        if (v192(false) && flag)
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
extern "C" __declspec(thread) long etMemContextS_2_global;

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

class Actor
{
public:
    char pad00[0xb8];
    void* unkB8;
    char padC0[0x130 - 0xc0];
    unsigned int uiFlags;

    void StopMoving(float afDecelerationMult);
    bool GetMount(NiPointer<Actor>& aMount) const;
    ActorMover* GetCurrentActorMover() const;
};

extern "C" void IAnimationGraphManagerHolder_SetGraphVariable_BSFixedString_bool(void* aHolder, const void* aName, bool aValue);

// src: PC_PDB_2019 0x140daeda0
void Actor::StopMoving(float afDecelerationMult)
{
    struct { long old; } tlsState;
    tlsState.old = etMemContextS_2_global;
    etMemContextS_2_global = 0x4a;

    if (unkB8)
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

    IAnimationGraphManagerHolder_SetGraphVariable_BSFixedString_bool(reinterpret_cast<char*>(this) + 0x48, &FixedStrings_strWantSprint, false);
    etMemContextS_2_global = tlsState.old;
}
}   // namespace ns_Actor_StopMoving

// @f4 0x140daeec0
namespace ns_Actor_ClearPath {
// The thread-local state (TLS offset 0x9c0).  src: reasoned name
extern "C" __declspec(thread) int32_t etMemContextS_2;

// Runs the guarded operation.  src: reasoned name
extern "C" void* Actor_GetCurrentActorMover(void* a1);

// Consumes the result.  src: reasoned name
extern "C" void ActorMover_ClearPath(void* a1);

// Runs the operation with the thread-local state set to 0x4a.
// src: reasoned name
void Actor_ClearPath(void* self)
{
    int32_t old = etMemContextS_2;
    etMemContextS_2 = 0x4a;
    ActorMover_ClearPath(Actor_GetCurrentActorMover(self));
    etMemContextS_2 = old;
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

struct Provider
{
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual Result* Find(void* key);    // slot 3 (0x18)
};

struct Target
{
    bool ActorMover_IsPathValid() throw();
    bool ActorMover_IsStopping() throw();
};

class Owner
{
public:
    void Actor_ForceRepath();
    Target* Actor_GetCurrentActorMover() throw();

    char pad[0x318];
    Provider* provider;   // 0x318
};

void Owner::Actor_ForceRepath()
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
namespace ns_Actor_BuildRequest_Actor {
extern "C" unsigned int tls_index; // _tls_index
// Thread-local marker at .tls + 0x9c0
extern "C" __declspec(thread) int etMemContextS_2;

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

struct ActorBase // src: PDB 1.10.155
{
  void *__vftable;
  volatile long m_uiRefCount;
  char pad[0x10];
  BSHandleRefObjectBase BSHandleRefObject; // offset 0x18
};

struct NiPointerActorType // src: PDB 1.10.155
{
  ActorBase *m_pObject;
};

extern "C" void Actor_GetControllingActor_NiPointer_Actor(ActorBase *thisActor, NiPointerActorType *spActor); // Actor::GetControllingActor
extern "C" void ActorMover_BuildRequest_ActorMover_2(ActorBase *pActor, void *aspRequest, void *aGoalLocation, float afTargetRadius, void *apAvoidNodes, bool abWalkingExitsOnly); // ActorMover::BuildRequest

// Saves the thread-local marker on construction.
struct TlsMarker
{
  int saved;
  TlsMarker() : saved(etMemContextS_2) { etMemContextS_2 = 0x4a; }
};

// Actor::BuildRequest  // src: PDB 1.10.155
void Actor_BuildRequest_Actor(
    ActorBase *thisActor,
    BSTSmartPointerReq *aspRequest,
    BSPathingLocation *aGoalLocation,
    float afTargetRadius,
    BSPathingAvoidNodeArray *apAvoidNodes,
    bool abWalkingExitsOnly)
{
  TlsMarker marker;
  NiPointerActorType spActor;
  spActor.m_pObject = nullptr;
  Actor_GetControllingActor_NiPointer_Actor(thisActor, &spActor);

  ActorMover_BuildRequest_ActorMover_2(
      spActor.m_pObject,
      aspRequest,
      aGoalLocation,
      afTargetRadius,
      apAvoidNodes,
      abWalkingExitsOnly);

  ActorBase *pControllingActor = spActor.m_pObject;
  if (pControllingActor != nullptr)
  {
    BSHandleRefObjectBase *pHandleRef = &pControllingActor->BSHandleRefObject;
    long newRefCount = _InterlockedDecrement(&pHandleRef->m_uiRefCount);
    if ((newRefCount & 0x3FF) == 0)
    {
      ((void (__fastcall *)(BSHandleRefObjectBase *))((void **)pHandleRef->__vftable)[1])(pHandleRef);
    }
  }
  etMemContextS_2 = marker.saved;
}
}   // namespace ns_Actor_BuildRequest_Actor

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

class Actor_140db01c0
{
public:
    uint32_t Actor_GetCurrentMovementType();

    char pad000[0x128];
    ActorState state;     // 0x128
};

// 2 when not alive (life state other than 0 or 5), 1 when state flag 0x400 is set, 3 when sit/sleep state is 1, else 0.
uint32_t Actor_140db01c0::Actor_GetCurrentMovementType()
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
extern void* BSTSingletonSDMBase_pinstanceS_6;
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
    if (PlayerCamera_IsInFurnitureMode(BSTSingletonSDMBase_pinstanceS_6)) {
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
namespace ns_Actor_ComputeDistanceFromPathAndGoal_BSPathingLocation_DistanceFromPointToPathInfo {
extern __declspec(thread) uint32_t etMemContextS_2;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~ScopedMemoryContext() throw() { etMemContextS_2 = saved; }

    uint32_t saved;
};

void* Actor_GetCurrentActorMover(void* owner) throw();
void ActorMover_ComputeDistanceFromPathAndGoal(void* self, void* a, void* b) throw();

void Actor_ComputeDistanceFromPathAndGoal_BSPathingLocation_DistanceFromPointToPathInfo(void* owner, void* a, void* b)
{
    ScopedMemoryContext scope(0x4a);
    ActorMover_ComputeDistanceFromPathAndGoal(Actor_GetCurrentActorMover(owner), a, b);
}
}   // namespace ns_Actor_ComputeDistanceFromPathAndGoal_BSPathingLocation_DistanceFromPointToPathInfo

// @f4 0x140db0320
namespace ns_Actor_ComputeDistanceFromPathAndGoal_Actor {
// Actor::ComputeDistanceFromPathAndGoal  // src: PDB 1.10.155

extern unsigned int tls_index;            // _tls_index  // src: PDB 1.10.155
extern __declspec(thread) int etMemContextS_2;  // dynamic-initialization guard  // src: PDB 1.10.155
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_3;

void Pathing_MakePathingLocation_NiPoint3_TESObjectCELL_TESWorldSpace(unsigned __int64 pathing, void* loc, const void* locCoord, void* cell, void* worldSpace) throw();
void* Actor_GetCurrentActorMover(void* actor) throw();
bool ActorMover_ComputeDistanceFromPathAndGoal(void* mover, void* loc, void* retInfo) throw();
void BSPathingLocation_dtor(void* loc) throw();

struct AllocationTagScope
{
    int saved;
    AllocationTagScope(int tag) throw() : saved(etMemContextS_2) { etMemContextS_2 = tag; }
    ~AllocationTagScope() throw() { etMemContextS_2 = saved; }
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
        void* apCell,
        void* apWorldSpace,
        DistanceFromPointToPathInfo* arRetDistanceInfo);
};

bool Actor::ComputeDistanceFromPathAndGoal(
    const void* arLocation,
    void* apCell,
    void* apWorldSpace,
    DistanceFromPointToPathInfo* arRetDistanceInfo)
{
    AllocationTagScope scopeOuter(74);

    BSPathingLocation loc;
    Pathing_MakePathingLocation_NiPoint3_TESObjectCELL_TESWorldSpace(BSTSingletonSDMBase_pinstanceS_3, &loc, arLocation, apCell, apWorldSpace);

    bool result;
    {
        AllocationTagScope scopeInner(74);
        void* mover = Actor_GetCurrentActorMover(this);
        result = ActorMover_ComputeDistanceFromPathAndGoal(mover, &loc, arRetDistanceInfo);
    }

    return result;
}
}   // namespace ns_Actor_ComputeDistanceFromPathAndGoal_Actor
