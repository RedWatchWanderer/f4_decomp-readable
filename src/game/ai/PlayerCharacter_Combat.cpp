// Functions of game/ai/PlayerCharacter_Combat in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSSimpleList.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <type_traits>
#include <new>
#include <stdint.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x140efd190
namespace ns_PlayerCharacter_GetNumberActorsInCombat {
struct Obj {
    char m_pad_0x0[0xc78];
    char* m_value;
};

int PlayerCharacter_GetNumberActorsInCombat(Obj* self) { return self->m_value ? *(int*)(self->m_value + 0x18) : 0; }
}   // namespace ns_PlayerCharacter_GetNumberActorsInCombat

// @f4 0x140efe5b0
namespace ns_PlayerCharacter_GetAutoAimActor {
class Actor;
class NiAVObject;
class TESObjectREFR;

// src: RTTI
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis(); // src: modding community

    void IncRefCount() { _InterlockedIncrement(&refCount); }

    void DecRefCount()
    {
        const long refCountMask = 0x3ff; // src: reference count bits in the handle object
        if ((_InterlockedDecrement(&refCount) & refCountMask) == 0)
            DeleteThis();
    }

private:
    volatile long refCount; // src: modding community
};

// src: reasoned names for virtual methods preceding the scene object query
template <size_t Count, class Base>
class ReferenceVirtualSlots : public ReferenceVirtualSlots<Count - 1, Base> {
    virtual void UnmappedMethod(ReferenceVirtualSlots<Count, Base>*);
};

template <class Base>
class ReferenceVirtualSlots<0, Base> : public Base {};

class BaseFormVirtuals {
protected:
    virtual ~BaseFormVirtuals();
};

// src: RTTI
class TESForm : public ReferenceVirtualSlots<73, BaseFormVirtuals> {
    void* sourceFiles; // src: modding community
    uint32_t formFlags; // src: modding community
    uint32_t formID; // src: modding community
    uint16_t inGameFlags; // src: modding community
    uint8_t formType; // src: modding community
};

// src: RTTI
class TESObjectREFR : public ReferenceVirtualSlots<66, TESForm>, public BSHandleRefObject {
public:
    virtual NiAVObject* Get3D() const; // src: modding community

private:
    std::aligned_storage<0xe0, 8>::type referenceData; // src: reference state following the handle base
};

// src: RTTI
class Actor : public TESObjectREFR {
    std::aligned_storage<0x380, 8>::type actorData; // src: Actor extent in PlayerCharacter base layout
};

// src: PC_PDB_2019 0x140efe5b0
template <class T>
class NiPointer {
    friend class PlayerCharacter;

public:
    NiPointer() : m_pObject(nullptr) {}

    NiPointer& operator=(const NiPointer& other)
    {
        T* previous = m_pObject;
        if (previous != other.m_pObject) {
            if (other.m_pObject)
                other.m_pObject->IncRefCount();
            m_pObject = other.m_pObject;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

    NiPointer& operator=(T* object)
    {
        T* previous = m_pObject;
        if (previous != object) {
            if (object)
                object->IncRefCount();
            m_pObject = object;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

private:
    T* m_pObject;
};

// src: PC_PDB_2019 0x140023870
template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle {
    Handle handle;
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& result);
};

// src: PC_PDB_2019 0x140efe5b0
class PlayerAutoAimActorEvent {
public:
    BSPointerHandle<Actor> actor; // src: actor handle stored in the event payload
};

template <class Event>
class BSTValueEventSource {
public:
    virtual ~BSTValueEventSource();

    Event value; // src: current event payload

private:
    BSSpinLock valueLock; // src: modding community
};

// src: PC_PDB_2019 0x140efe5b0
class AlchemyItem;
class BGSActorCellEvent;
class BGSActorDeathEvent;
class BGSNote;
class BSPathingSolution;
class DialoguePackage;
class MenuModeChangeEvent;
class MenuOpenCloseEvent;
class OtherEventEnabledEvent;
class PickRefUpdateEvent;
class PositionPlayerEvent;
class TESClass;
class TESFaction;
class TESForm;
class TESHitEvent;
class TESObjectCELL;
class TESQuestStageItem;
class TESWorldSpace;
class TeleportPath;
class UserEventEnabledEvent;
namespace PerkValueEvents {
struct PerkEntryUpdatedEvent;
}

// src: RTTI
template <class Event>
class BSTEventSink {
protected:
    virtual ~BSTEventSink();
};

// src: RTTI
template <class Event>
class BSTEventSource {
    std::aligned_storage<88, 8>::type eventSourceData;
};

// src: RTTI
class IMovementPlayerControlsFilter {
protected:
    virtual ~IMovementPlayerControlsFilter();
};

// src: PC_PDB_2019 0x140efe5b0
struct __declspec(align(16)) NiPoint3A {
    float x;
    float y;
    float z;
};
struct HeapArrayLayout : BSTArrayHeapAllocator, BSTArrayBase {};
typedef std::aligned_storage<48, 8>::type HashMapLayout;
typedef std::aligned_storage<24, 8>::type PlayerCommandEventSourceLayout;
typedef std::aligned_storage<96, 8>::type PlayerTargetLocationLayout;
typedef std::aligned_storage<8, 4>::type BSSoundHandle;

// src: PC_PDB_2019 0x140efe5b0
class PlayerCharacter
    : public Actor
    , public BSTEventSink<MenuOpenCloseEvent>
    , public BSTEventSink<MenuModeChangeEvent>
    , public BSTEventSink<UserEventEnabledEvent>
    , public BSTEventSink<OtherEventEnabledEvent>
    , public BSTEventSink<TESHitEvent>
    , public BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>
    , public IMovementPlayerControlsFilter
    , public BSTEventSource<BGSActorCellEvent>
    , public BSTEventSource<BGSActorDeathEvent>
    , public BSTEventSource<PositionPlayerEvent>
    , public BSTEventSource<PickRefUpdateEvent>
{
public:
    void GetAutoAimActor(NiPointer<Actor>& arAutoAimActor) const;

private:
    BSSpinLock ActorToDisplayOnHUDLock;
    BSSpinLock QuestTargetLock;
    HashMapLayout CrimeGoldMap;
    HashMapLayout StolenItemValueMap;
    std::aligned_storage<44, 4>::type CoverData;
    BSPointerHandle<TESObjectREFR> hCommandWaitMarker;
    HashMapLayout FactionOwnerFriendsMap;
    NiPoint3A LastKnownGoodPosition;
    NiPoint3A LastKnownGoodNavmeshPosition;
    NiPoint3 BulletAutoAim;
    NiPoint3 CachedVelocity;
    HeapArrayLayout CurrentMapMarkers;
    HeapArrayLayout VelocityArray;
    HeapArrayLayout RunesCast;
    HeapArrayLayout pAnimationImageSpaceModifierA;
    HeapArrayLayout pAnimationImageSpaceInstanceA;
    HeapArrayLayout PlayerLights;
    BSSimpleList<TESQuestStageItem *> listQuestLog;
    HeapArrayLayout listObjectives;
    HashMapLayout QuestTargets;
    HashMapLayout CurrentSayOnceInfosMap;
    HashMapLayout CurrentSpeechRepeatMap;
    BSSimpleList<BSPointerHandle<TESObjectREFR>> DroppedRefList;
    std::aligned_storage<32, 8>::type RandomDoorSpaceMap;
    TESWorldSpace* pCachedWorldspace;
    NiPoint3 ExteriorPosition;
    std::aligned_storage<32, 8>::type PipboyAnimSubGraph;
    PlayerTargetLocationLayout kQueuedTargetLoc;
    PlayerTargetLocationLayout QueuedFlightLoc;
    NiPoint3A FlightGridCenter;
    BSPathingSolution* pFlightMountPathingSolution;
    const TESObjectCELL* pFlightMountPreloadCell;
    BSSoundHandle MagicFailureSound;
    HeapArrayLayout RumorTopicInfoList;
    unsigned int TestChallangeInfoID;
    DialoguePackage* pClosestConversation;
    DialoguePackage* pAIConversationRunning;
    int iNumberofStealWarnings;
    float fStealWarningTimer;
    int iNumberofPickpocketWarnings;
    float fPickPocketWarningTimer;
    uint32_t WarnToLeaveTimeStamp;
    uint32_t UsingTeleportDoorTimeStamp;
    std::aligned_storage<8, 8>::type spIronsightsDOFInstance;
    TESFaction* pCurrentPrisonFaction;
    unsigned int iJailSentence;
    std::aligned_storage<8, 8>::type spAutoAimDebugSphere;
    BGSNote* pCurrHolotape;
    BSSoundHandle soundHand;
    int iVampireFeedDetection;
    unsigned int uiMapMarkerIterator;
    BSPointerHandle<TESObjectREFR> hForceActivateRef;
    BSPointerHandle<TESObjectREFR> hLoopingActivateRef;
    unsigned int uiDialogueCameraLastSceneID;
    std::aligned_storage<180, 4>::type PlayerActionObjectsA;
    unsigned int eMostRecentAction;
    BSPointerHandle<Actor> hActorDoingPlayerCommand;
    PlayerCommandEventSourceLayout PlayerCurrentCommandType;
    HeapArrayLayout GrabSpringA;
    NiPoint3 GrabUserRotation;
    BSPointerHandle<TESObjectREFR> hGrabbedObject;
    float fGrabObjectWeight;
    float fGrabDistance;
    unsigned int uiSecondsToSleepPerUpdate;
    unsigned int uiSleepSeconds;
    std::aligned_storage<8, 8>::type sp1stPersonBipedAnim;
    std::aligned_storage<8, 8>::type sp1stPerson3D;
    NiAVObject* p1stPersonTorso;
    NiAVObject* p1stPersonEye;
    float fEyeHeight;
    float fGreetTimer;
    float fEncumberedTimer;
    float fPowerAttackTimer;
    float fAutoReloadTimer;
    float fPivotToFaceCamera;
    int ihourstosleep;
    int iAmountStolenSold;
    unsigned int uiValueStolen;
    BSPointerHandle<Actor> hLastRiddenMount;
    BSPointerHandle<Actor> hLightTarget;
    float fSortActorDistanceTimer;
    float fSitHeadingDelta;
    BSPointerHandle<TESObjectREFR> hPlayerMapMarker;
    TeleportPath* pPlayerMarkerPath;
    unsigned int uiSkillTrainingsThisLevel;
    TESClass* pDefaultClass;
    unsigned int pCrimeCounts[7];
    AlchemyItem* pPendingPoison;
    unsigned __int64 iLastPlayingTimeUpdate;
    unsigned __int64 iTotalPlayingTime;
    unsigned int iCharacterSeed;
    TESForm* pLastKnownGoodLocation;
    std::aligned_storage<8, 8>::type sp1stPersonLight;
    std::aligned_storage<8, 8>::type sp3rdPersonLight;
    std::aligned_storage<8, 8>::type spPipboyLight;
    std::aligned_storage<8, 8>::type spNiPipboyLight;
    float fDropAngleMod;
    float fLastDropAngleMod;
    BSTValueEventSource<PlayerAutoAimActorEvent> hAutoAimActor;
};

// src: PC_PDB_2019 0x140efe5b0
void PlayerCharacter::GetAutoAimActor(NiPointer<Actor>& arAutoAimActor) const
{
    static_assert(sizeof(Actor) == 1168, "Actor layout");
    static_assert(offsetof(PlayerCharacter, hAutoAimActor) == 3152, "Player auto-aim event layout");

    NiPointer<Actor> spautoAim;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
        hAutoAimActor.value.actor, spautoAim);
    Actor* autoAimActor = spautoAim;
    if (autoAimActor && autoAimActor->Get3D()) {
        Actor* previous = arAutoAimActor.m_pObject;
        if (previous != autoAimActor) {
            autoAimActor->IncRefCount();
            autoAimActor = spautoAim.m_pObject;
            arAutoAimActor.m_pObject = autoAimActor;
            if (previous) {
                previous->DecRefCount();
                autoAimActor = spautoAim.m_pObject;
            }
        }
    } else {
        Actor* previous = arAutoAimActor.m_pObject;
        if (previous) {
            arAutoAimActor.m_pObject = nullptr;
            previous->DecRefCount();
            autoAimActor = spautoAim.m_pObject;
        }
    }
    if (autoAimActor)
        autoAimActor->DecRefCount();
}
}   // namespace ns_PlayerCharacter_GetAutoAimActor

// @f4 0x140f00060
namespace ns_CheckLineOfFire {
extern "C" {
    float CalculatePickHitFraction_NiPoint3_NiPoint3_bool(void* param_rcx, void* param_rdx, uint8_t param_r8);
    extern float real_3f800000;
}

extern "C" bool CheckLineOfFire(void* param_rcx, void* param_rdx)
{
    float result = CalculatePickHitFraction_NiPoint3_NiPoint3_bool(param_rcx, param_rdx, 1);
    return (result >= real_3f800000) != 0;
}
}   // namespace ns_CheckLineOfFire

// @f4 0x140f00090
namespace ns_PlayCoverSound {
extern "C" void Actor_GetCurrentWeapon(void* a, void** out, uint32_t c);
extern "C" void UIUtils_PlayMenuSound_BGSSoundDescriptorForm_bool(void* a, uint8_t b);
extern "C" uint32_t BGSEquipIndex_DEFAULT;
extern "C" void* pPlayer_2;
extern "C" void* PlayerCoverSoundWeaponAKeyword_pForm;
extern "C" uint8_t PlayerCoverSoundWeaponAIn_2;
extern "C" uint8_t PlayerCoverSoundWeaponAOut_2;
extern "C" uint8_t PlayerCoverSoundWeaponDefaultIn_2;
extern "C" uint8_t PlayerCoverSoundWeaponDefaultOut_2;

struct RefCounted {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void PlayCoverSound(uint8_t flag)
{
    void* out[2];
    Actor_GetCurrentWeapon(pPlayer_2, out, BGSEquipIndex_DEFAULT);
    void* ptr = out[0];
    if (ptr != nullptr) {
        void* r8 = out[1];
        void** vtbl = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(ptr) + 0x158);
        bool r = reinterpret_cast<bool(*)(void*, void*, void*)>(vtbl[1])(reinterpret_cast<uint8_t*>(ptr) + 0x158, PlayerCoverSoundWeaponAKeyword_pForm, r8);
        uint8_t* rax;
        uint8_t* rcx;
        if (r) {
            rax = &PlayerCoverSoundWeaponAIn_2;
            rcx = &PlayerCoverSoundWeaponAOut_2;
        } else {
            rax = &PlayerCoverSoundWeaponDefaultIn_2;
            rcx = &PlayerCoverSoundWeaponDefaultOut_2;
        }
        if (flag != 0) {
            rcx = rax;
        }
        void* target = *reinterpret_cast<void**>(rcx + 0x20);
        UIUtils_PlayMenuSound_BGSSoundDescriptorForm_bool(target, 1);
    }
    RefCounted* rc = static_cast<RefCounted*>(out[1]);
    if (rc != nullptr) {
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rc, 1);
        }
    }
}
}   // namespace ns_PlayCoverSound

// @f4 0x140f00140
namespace ns_lambda_14007028_operator_call {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_14007028_operator_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation((char*)BSTSingletonSDMBase_pinstanceS_2 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_lambda_14007028_operator_call

// @f4 0x140f001c0
namespace ns_lambda_81eb0dc5_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_81eb0dc5_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(BSTSingletonSDMBase_pinstanceS + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_81eb0dc5_operator_call

// @f4 0x140f00250
namespace ns_lambda_1eb3a4ea_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_1eb3a4ea_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_1eb3a4ea_operator_call

// @f4 0x140f00270
namespace ns_lambda_1eb3a4ea_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool lambda_1eb3a4ea_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_1eb3a4ea_helper_func_cdecl

// @f4 0x140f002c0
namespace ns_lambda_cefb49e7_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_cefb49e7_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_cefb49e7_operator_call

// @f4 0x140f00310
namespace ns_lambda_cefb49e7_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_cefb49e7_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_cefb49e7_helper_func_cdecl

// @f4 0x140f003f0
namespace ns_lambda_356736ee_operator_call {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_356736ee_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, slot);
    return 1;
}
}   // namespace ns_lambda_356736ee_operator_call

// @f4 0x140f00430
namespace ns_lambda_8db5473b_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int lambda_8db5473b_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}
}   // namespace ns_lambda_8db5473b_operator_call

// @f4 0x140f004c0
namespace ns_lambda_a7ff9e04_operator_call {
struct Form
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector
{
    void* unk00;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* collector, Form** form);

struct Functor
{
    const uint8_t* formType;
    Collector** collector;

    uint32_t operator()(Form** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_a7ff9e04_operator_call(Functor* self, Form** form)
{
    return (*self)(form);
}
}   // namespace ns_lambda_a7ff9e04_operator_call

// @f4 0x140f00560
namespace ns_BSTArray_ForEach_lambda_33a1f69a {
// What a visitor tells the iteration.  src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class Actor;

// An untyped handle.  src: PC_PDB_2019 BSUntypedPointerHandle<21,5>
class Unknown_UntypedHandle {
public:
    Unknown_UntypedHandle(const Unknown_UntypedHandle& aRhs) : uiHandle(aRhs.uiHandle) {}

    uint32_t uiHandle;
};

// A handle to an actor.  src: PC_PDB_2019 BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >
class Unknown_Handle : public Unknown_UntypedHandle {
};

// ShouldDisplayHUDMarker (anonymous namespace).  src: PC_PDB_2019 0x140effb60
bool ShouldDisplayHUDMarker_PlayerCharacter_Combat(Unknown_Handle ahActor, const NiPoint3& arPlayerPos, float aCompassDistSquare);

// A position in the array.
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(Unknown_Handle* item) : item(item) {}
    Unknown_Handle*& Get() { return item; }
    Unknown_Handle& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    Unknown_Handle* item;
};

// A BSTArray<BSPointerHandle<Actor> > on the heap allocator.  src: PC_PDB_2019 0x140f00560
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown_Iterator begin()
    {
        Unknown_Handle* first = nullptr;
        if (size) {
            first = static_cast<Unknown_Handle*>(data);
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end()
    {
        Unknown_Handle* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown_Handle*>(data) + size;
        }
        return Unknown_Iterator(last);
    }

    void Add(const Unknown_Handle& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown_Handle));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<Unknown_Handle*>(data) + index) Unknown_Handle(item);
        }
    }

    struct Lambda;
    // Visits every handle with the HUD marker lambda.  src: PC_PDB_2019 0x140f00560
    BSContainer::ForEachResult BSTArray_ForEach_lambda_33a1f69a(const Lambda& functor);
};

// The player.  src: PC_PDB_2019 PlayerCharacter (ActorsToDisplayOnTheHUDArray at 0xc80)
class PlayerCharacter {
public:
    void* vtable;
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
    void* unka0;
    void* unka8;
    void* unkb0;
    void* unkb8;
    void* unkc0;
    void* unkc8;
    void* unkd0;
    void* unkd8;
    void* unke0;
    void* unke8;
    void* unkf0;
    void* unkf8;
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
    void* unk1a0;
    void* unk1a8;
    void* unk1b0;
    void* unk1b8;
    void* unk1c0;
    void* unk1c8;
    void* unk1d0;
    void* unk1d8;
    void* unk1e0;
    void* unk1e8;
    void* unk1f0;
    void* unk1f8;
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
    void* unk2a0;
    void* unk2a8;
    void* unk2b0;
    void* unk2b8;
    void* unk2c0;
    void* unk2c8;
    void* unk2d0;
    void* unk2d8;
    void* unk2e0;
    void* unk2e8;
    void* unk2f0;
    void* unk2f8;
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
    void* unk3a0;
    void* unk3a8;
    void* unk3b0;
    void* unk3b8;
    void* unk3c0;
    void* unk3c8;
    void* unk3d0;
    void* unk3d8;
    void* unk3e0;
    void* unk3e8;
    void* unk3f0;
    void* unk3f8;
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
    void* unk4a0;
    void* unk4a8;
    void* unk4b0;
    void* unk4b8;
    void* unk4c0;
    void* unk4c8;
    void* unk4d0;
    void* unk4d8;
    void* unk4e0;
    void* unk4e8;
    void* unk4f0;
    void* unk4f8;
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
    void* unk5a0;
    void* unk5a8;
    void* unk5b0;
    void* unk5b8;
    void* unk5c0;
    void* unk5c8;
    void* unk5d0;
    void* unk5d8;
    void* unk5e0;
    void* unk5e8;
    void* unk5f0;
    void* unk5f8;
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
    void* unk670;
    void* unk678;
    void* unk680;
    void* unk688;
    void* unk690;
    void* unk698;
    void* unk6a0;
    void* unk6a8;
    void* unk6b0;
    void* unk6b8;
    void* unk6c0;
    void* unk6c8;
    void* unk6d0;
    void* unk6d8;
    void* unk6e0;
    void* unk6e8;
    void* unk6f0;
    void* unk6f8;
    void* unk700;
    void* unk708;
    void* unk710;
    void* unk718;
    void* unk720;
    void* unk728;
    void* unk730;
    void* unk738;
    void* unk740;
    void* unk748;
    void* unk750;
    void* unk758;
    void* unk760;
    void* unk768;
    void* unk770;
    void* unk778;
    void* unk780;
    void* unk788;
    void* unk790;
    void* unk798;
    void* unk7a0;
    void* unk7a8;
    void* unk7b0;
    void* unk7b8;
    void* unk7c0;
    void* unk7c8;
    void* unk7d0;
    void* unk7d8;
    void* unk7e0;
    void* unk7e8;
    void* unk7f0;
    void* unk7f8;
    void* unk800;
    void* unk808;
    void* unk810;
    void* unk818;
    void* unk820;
    void* unk828;
    void* unk830;
    void* unk838;
    void* unk840;
    void* unk848;
    void* unk850;
    void* unk858;
    void* unk860;
    void* unk868;
    void* unk870;
    void* unk878;
    void* unk880;
    void* unk888;
    void* unk890;
    void* unk898;
    void* unk8a0;
    void* unk8a8;
    void* unk8b0;
    void* unk8b8;
    void* unk8c0;
    void* unk8c8;
    void* unk8d0;
    void* unk8d8;
    void* unk8e0;
    void* unk8e8;
    void* unk8f0;
    void* unk8f8;
    void* unk900;
    void* unk908;
    void* unk910;
    void* unk918;
    void* unk920;
    void* unk928;
    void* unk930;
    void* unk938;
    void* unk940;
    void* unk948;
    void* unk950;
    void* unk958;
    void* unk960;
    void* unk968;
    void* unk970;
    void* unk978;
    void* unk980;
    void* unk988;
    void* unk990;
    void* unk998;
    void* unk9a0;
    void* unk9a8;
    void* unk9b0;
    void* unk9b8;
    void* unk9c0;
    void* unk9c8;
    void* unk9d0;
    void* unk9d8;
    void* unk9e0;
    void* unk9e8;
    void* unk9f0;
    void* unk9f8;
    void* unka00;
    void* unka08;
    void* unka10;
    void* unka18;
    void* unka20;
    void* unka28;
    void* unka30;
    void* unka38;
    void* unka40;
    void* unka48;
    void* unka50;
    void* unka58;
    void* unka60;
    void* unka68;
    void* unka70;
    void* unka78;
    void* unka80;
    void* unka88;
    void* unka90;
    void* unka98;
    void* unkaa0;
    void* unkaa8;
    void* unkab0;
    void* unkab8;
    void* unkac0;
    void* unkac8;
    void* unkad0;
    void* unkad8;
    void* unkae0;
    void* unkae8;
    void* unkaf0;
    void* unkaf8;
    void* unkb00;
    void* unkb08;
    void* unkb10;
    void* unkb18;
    void* unkb20;
    void* unkb28;
    void* unkb30;
    void* unkb38;
    void* unkb40;
    void* unkb48;
    void* unkb50;
    void* unkb58;
    void* unkb60;
    void* unkb68;
    void* unkb70;
    void* unkb78;
    void* unkb80;
    void* unkb88;
    void* unkb90;
    void* unkb98;
    void* unkba0;
    void* unkba8;
    void* unkbb0;
    void* unkbb8;
    void* unkbc0;
    void* unkbc8;
    void* unkbd0;
    void* unkbd8;
    void* unkbe0;
    void* unkbe8;
    void* unkbf0;
    void* unkbf8;
    void* unkc00;
    void* unkc08;
    void* unkc10;
    void* unkc18;
    void* unkc20;
    void* unkc28;
    void* unkc30;
    void* unkc38;
    void* unkc40;
    void* unkc48;
    void* unkc50;
    void* unkc58;
    void* unkc60;
    void* unkc68;
    void* unkc70;
    void* unkc78;
    Unknown_Array ActorsToDisplayOnTheHUDArray;
};

// The lambda's captures: the player position, the compass distance and the player.
struct Unknown_Array::Lambda {
    const NiPoint3* pPlayerPos;
    const float* pCompassDistSquare;
    PlayerCharacter* pPlayer;

    BSContainer::ForEachResult operator()(Unknown_Handle hActor) const
    {
        const float& fDist = *pCompassDistSquare;
        if (ShouldDisplayHUDMarker_PlayerCharacter_Combat(hActor, *pPlayerPos, fDist)) {
            pPlayer->ActorsToDisplayOnTheHUDArray.Add(hActor);
        }
        return BSContainer::kContinue;
    }
};

BSContainer::ForEachResult Unknown_Array::BSTArray_ForEach_lambda_33a1f69a(const Lambda& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (Unknown_Handle& item : *this) {
        if (functor(item) == BSContainer::kStop) {
            result = BSContainer::kStop;
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_33a1f69a

// @f4 0x140f00650
namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_5cd76efe {
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot_lambda_0d2081ef_lambda_968d5fc9(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_5cd76efe(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot_lambda_0d2081ef_lambda_968d5fc9(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_5cd76efe

// @f4 0x140f006d0
namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_0d2081ef_lambda_968d5fc9 {
struct ItemList;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ItemList** begin() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data); }
    ItemList** end() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data) + base.size; }
};

struct ItemList {
    void* field_00[4];
    ItemArray entries;
    uint32_t flags;
    uint32_t field_3c;
    Key* key;

    bool IsNotFlagged() const { return ((~(flags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t BGSEquipSlot_ForEachBaseSlot_lambda_0d2081ef_lambda_968d5fc9(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = BGSEquipSlot_ForEachBaseSlot_lambda_0d2081ef_lambda_968d5fc9(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_0d2081ef_lambda_968d5fc9

// @f4 0x140f007a0
namespace ns_CombatManager_ForEachCombatGroupMember_PlayerEvaluateCombatFunctor {
struct vc0 {
    virtual void s0();
    virtual void s1();
};

struct PairHolder
{
    __int64 found;
    __int64 copy;
};

extern void* pPlayer_2;
void* BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(void*, void*);
void PlayerEvaluateCombatFunctor_operator_call_Actor(void*, void*);
bool CombatGroup_IsTarget(void*, void*);

static inline int64_t GetSmartPointer(uint32_t handle)
{
    PairHolder holder;
    holder.found = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&handle, &holder.found);
    int64_t spmember = holder.found;
    holder.copy = spmember;
    return spmember;
}

static inline bool AcceptGroup(__int64 a1, __int64 group)
{
    if (!CombatGroup_IsTarget((void*)group, pPlayer_2)) {
        return false;
    }
    *(int*)((char*)a1 + 4) += *(int*)((char*)group + 0x30);
    return *(uint32_t*)((char*)group + 0x98) <= 0;
}

void CombatManager_ForEachCombatGroupMember_PlayerEvaluateCombatFunctor(__int64 a0, __int64 a1)
{
    uint32_t i = 0;
    if (0 < *(uint16_t*)((char*)a0 + 0x1a)) {
        do {
            __int64* arr = *(__int64**)((char*)a0 + 0x10);
            __int64 group = arr[i];
            if (group != 0) {
                if (AcceptGroup(a1, group)) {
                    uint32_t j = 0;
                    if (*(uint32_t*)((char*)group + 0x30) > j) {
                        do {
                            __int64 members = *(__int64*)((char*)group + 0x20);
                            uint32_t handle = *(uint32_t*)((char*)members + (__int64)j * 0x18);
                            int64_t spmember = GetSmartPointer(handle);
                            if (spmember != 0) {
                                PlayerEvaluateCombatFunctor_operator_call_Actor((void*)a1, (void*)spmember);
                                __int64 ref = spmember + 0x20;
                                long n = _InterlockedDecrement((long*)((char*)ref + 8));
                                if ((n & 0x3ff) == 0) {
                                    ((vc0*)ref)->s1();
                                }
                            }
                            j++;
                        } while (j < *(uint32_t*)((char*)group + 0x30));
                    }
                }
            }
            i++;
        } while (i < *(uint16_t*)((char*)a0 + 0x1a));
    }
}
}   // namespace ns_CombatManager_ForEachCombatGroupMember_PlayerEvaluateCombatFunctor

// @f4 0x140f008b0
namespace ns_ProcessLists_ForHighProcessArray_PlayerMagnetismUtil_ActorTargetFinder {
struct Object
{
    uint8_t unknown000[0x40];
    uint32_t* items;
    uint8_t unknown048[0x8];
    uint32_t count;
};

bool PlayerMagnetismUtil_ActorTargetFinder_operator_call(void* destination, uint32_t* element, uint32_t* items);

void ProcessLists_ForHighProcessArray_PlayerMagnetismUtil_ActorTargetFinder(Object* object, void* destination)
{
    bool keepGoing = true;
    for (uint32_t index = 0; index < object->count && keepGoing; ++index)
        keepGoing = PlayerMagnetismUtil_ActorTargetFinder_operator_call(destination, &object->items[index], object->items);
}
}   // namespace ns_ProcessLists_ForHighProcessArray_PlayerMagnetismUtil_ActorTargetFinder

// @f4 0x140f00b10
namespace ns_PlayerMagnetismUtil_ActorTargetFinder_dtor {
struct Ref {
    virtual ~Ref();
    virtual void Destroy();
    volatile long refCount;
};
struct Sub {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Ref r;
};
struct Pair {
    Sub* a;
    Sub* b;
};
static inline void DecRef(Sub* s) {
    if (s) {
        Ref* r = &s->r;
        if (((_InterlockedExchangeAdd(&r->refCount, -1) - 1) & 0x3ff) == 0) {
            r->Destroy();
        }
    }
}
void PlayerMagnetismUtil_ActorTargetFinder_dtor(Pair* p) {
    DecRef(p->b);
    DecRef(p->a);
}
}   // namespace ns_PlayerMagnetismUtil_ActorTargetFinder_dtor

// @f4 0x140f00b70
namespace ns_NiPointer_ImageSpaceModifierInstanceDOF_operator_assign {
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
RefCell42a* NiPointer_ImageSpaceModifierInstanceDOF_operator_assign(RefCell42a* self, RefCounted42a* next)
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
}   // namespace ns_NiPointer_ImageSpaceModifierInstanceDOF_operator_assign

// @f4 0x140f013a0
namespace ns_PlayerEvaluateCombatFunctor_operator_call_CombatGroup {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x30];
	unsigned int u30;
	char pad34[0x64];
	unsigned int u98;
};

struct Object
{
	char pad00[0x4];
	unsigned int u4;
};

extern unsigned __int64 pPlayer_2;
unsigned char CombatGroup_IsTarget(Arg1*, unsigned __int64);

unsigned char PlayerEvaluateCombatFunctor_operator_call_CombatGroup(Object* apThis, Arg1* apArg1)
{
	unsigned char r0 = CombatGroup_IsTarget(apArg1, pPlayer_2);
	if ((unsigned char)r0)
	{
	unsigned int v0 = apArg1->u30;
	apThis->u4 = apThis->u4 + v0;
	return apArg1->u98 <= 0;
	}
	return 0;
}
}   // namespace ns_PlayerEvaluateCombatFunctor_operator_call_CombatGroup

// @f4 0x140f01400
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_Add {
extern void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
extern void* BSTArrayBase_IAllocatorFunctor_vftable;

extern "C" uint32_t BSTArrayBase_AddUninitialized(void* a1, void* a2, uint32_t a3, uint32_t a4);
extern "C" void BGSObjectInstance_ctor_BGSObjectInstance(void* a1, const void* a2);

struct Functor {
    void* vftable;
    void* m_o8;
    Functor(void* a) : vftable(&BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable), m_o8(a) {}
    ~Functor() { vftable = &BSTArrayBase_IAllocatorFunctor_vftable; }
};

struct Ref {
    uint64_t m_o0;
    long m_o8;
};

struct Elem {
    uint64_t m_o0;
    uint64_t m_o8;
    uint64_t m_o10;
    uint32_t m_o18;
    uint32_t m_o1c;
    Ref* m_o20;
};

struct Obj {
    Elem* m_o0;
    uint32_t m_o8;

    uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_Add(const Elem* src);
};

uint32_t Obj::BSTArray_EquippedItem_BSTArrayHeapAllocator_Add(const Elem* src) {
    uint32_t idx;
    {
        Functor f(this);
        idx = BSTArrayBase_AddUninitialized(reinterpret_cast<char*>(this) + 0x10, &f, m_o8, 0x28);
    }
    if (idx != 0xFFFFFFFF) {
        Elem* dst = reinterpret_cast<Elem*>(reinterpret_cast<char*>(m_o0) + static_cast<uint64_t>(idx) * 0x28);
        if (dst) {
            BGSObjectInstance_ctor_BGSObjectInstance(dst, src);
            dst->m_o10 = src->m_o10;
            dst->m_o18 = src->m_o18;
            dst->m_o20 = src->m_o20;
            Ref* p = src->m_o20;
            if (p) {
                _InterlockedIncrement(&p->m_o8);
            }
            dst->m_o20 = p;
        }
    }
    return idx;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_Add

// @f4 0x140f014b0
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_AddUninitialized {
struct EquippedItem;  // EquippedItem

// BSTArray<EquippedItem, BSTArrayHeapAllocator>
struct EquippedItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t EquippedItemArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(EquippedItem) */);
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x142aabd40
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PlayerCharacter_Combat {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PlayerCharacter_Combat();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PlayerCharacter_Combat() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PlayerCharacter_Combat);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PlayerCharacter_Combat

// @f4 0x142aabd70
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_PlayerCharacter_Combat {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_PlayerCharacter_Combat()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_PlayerCharacter_Combat

// @f4 0x142aabd80
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_PlayerCharacter_Combat {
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
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_PlayerCharacter_Combat

// @f4 0x142aabdd0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_Combat {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_Combat();

void init_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_Combat()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_Combat);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_Combat

// @f4 0x142aabde0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_Combat_2 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_Combat_2();

void init_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_Combat_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_Combat_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_Combat_2

// @f4 0x142aabdf0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_Combat_3 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_Combat_3();

void init_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_Combat_3()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_Combat_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_Combat_3

// @f4 0x142aabe00
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_Combat_4 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_Combat_4();

void init_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_Combat_4()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_Combat_4);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_Combat_4

// @f4 0x142aabe10
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_Combat_5 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_Combat_5();

void init_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_Combat_5()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_Combat_5);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_Combat_5

// @f4 0x142aabe20
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_Combat_6 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_Combat_6();

void init_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_Combat_6()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_Combat_6);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_Combat_6

// @f4 0x142aabe30
namespace ns_init_DEG_15_PlayerCharacter_Combat {
extern float DEG_1_PlayerCharacter_Combat;
extern float real_41700000;
extern float DEG_15_PlayerCharacter_Combat;

void init_DEG_15_PlayerCharacter_Combat()
{
	DEG_15_PlayerCharacter_Combat = real_41700000 * DEG_1_PlayerCharacter_Combat;
}
}   // namespace ns_init_DEG_15_PlayerCharacter_Combat

// @f4 0x142aabe50
namespace ns_init_DEG_180_PlayerCharacter_Combat {
extern float DEG_1_PlayerCharacter_Combat;
extern float real_43340000;
extern float DEG_180_PlayerCharacter_Combat;

void init_DEG_180_PlayerCharacter_Combat()
{
	DEG_180_PlayerCharacter_Combat = real_43340000 * DEG_1_PlayerCharacter_Combat;
}
}   // namespace ns_init_DEG_180_PlayerCharacter_Combat

// @f4 0x142aabe70
namespace ns_init_DEG_1_PlayerCharacter_Combat {
extern float DEG_TO_RAD_PlayerCharacter_Combat;
extern float DEG_1_PlayerCharacter_Combat;

void init_DEG_1_PlayerCharacter_Combat()
{
    DEG_1_PlayerCharacter_Combat = DEG_TO_RAD_PlayerCharacter_Combat;
}
}   // namespace ns_init_DEG_1_PlayerCharacter_Combat

// @f4 0x142aabe90
namespace ns_init_DEG_360_PlayerCharacter_Combat {
extern float DEG_1_PlayerCharacter_Combat;
extern float real_43b40000;
extern float DEG_360_PlayerCharacter_Combat;

void init_DEG_360_PlayerCharacter_Combat()
{
	DEG_360_PlayerCharacter_Combat = real_43b40000 * DEG_1_PlayerCharacter_Combat;
}
}   // namespace ns_init_DEG_360_PlayerCharacter_Combat

// @f4 0x142aabeb0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_PlayerCharacter_Combat {
extern unsigned char EmptyIdentifierSC_PlayerCharacter_Combat[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_PlayerCharacter_Combat()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_PlayerCharacter_Combat, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_PlayerCharacter_Combat

// @f4 0x142aabf80
namespace ns_init_bhkConvert_fBS2HkScaleSC_PlayerCharacter_Combat {
extern float fHk2BSScaleSC_PlayerCharacter_Combat;
extern float fBS2HkScaleSC_PlayerCharacter_Combat;

float init_bhkConvert_fBS2HkScaleSC_PlayerCharacter_Combat()
{
    fBS2HkScaleSC_PlayerCharacter_Combat = 1.0f / fHk2BSScaleSC_PlayerCharacter_Combat;
    return 1.0f / fHk2BSScaleSC_PlayerCharacter_Combat;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_PlayerCharacter_Combat

// @f4 0x142aacda0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PlayerCharacter_Combat {
extern float DEG_15_PlayerCharacter_Combat;
extern float fMaxAngleToConsiderForwardC_PlayerCharacter_Combat;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_PlayerCharacter_Combat()
{
    fMaxAngleToConsiderForwardC_PlayerCharacter_Combat = DEG_15_PlayerCharacter_Combat;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PlayerCharacter_Combat

// @f4 0x142aacdc0
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_PlayerCharacter_Combat {
extern float DEG_15_PlayerCharacter_Combat;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_PlayerCharacter_Combat;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_PlayerCharacter_Combat()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_PlayerCharacter_Combat = DEG_15_PlayerCharacter_Combat;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_PlayerCharacter_Combat

// @f4 0x142aace50
namespace ns_init_Movement_Constants_fSmallAngleS_PlayerCharacter_Combat {
extern float DEG_1_PlayerCharacter_Combat;
extern float fSmallAngleS_PlayerCharacter_Combat;

void init_Movement_Constants_fSmallAngleS_PlayerCharacter_Combat()
{
    fSmallAngleS_PlayerCharacter_Combat = DEG_1_PlayerCharacter_Combat;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_PlayerCharacter_Combat

// @f4 0x142aace70
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PlayerCharacter_Combat {
extern float DEG_1_PlayerCharacter_Combat;
extern float fSmallAngleSpeedS_PlayerCharacter_Combat;

void init_Movement_Constants_fSmallAngleSpeedS_PlayerCharacter_Combat()
{
    fSmallAngleSpeedS_PlayerCharacter_Combat = DEG_1_PlayerCharacter_Combat;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PlayerCharacter_Combat

// @f4 0x142aacf00
namespace ns_init_bhkConvert_vBS2HkScaleSC_PlayerCharacter_Combat {
extern float fBS2HkScaleSC_PlayerCharacter_Combat;
extern float vBS2HkScaleSC_PlayerCharacter_Combat;
extern float vBS2HkScaleSC_m128_f32_1_PlayerCharacter_Combat;
extern float vBS2HkScaleSC_m128_f32_2_PlayerCharacter_Combat;

void init_bhkConvert_vBS2HkScaleSC_PlayerCharacter_Combat()
{
	vBS2HkScaleSC_PlayerCharacter_Combat = fBS2HkScaleSC_PlayerCharacter_Combat;
	vBS2HkScaleSC_m128_f32_1_PlayerCharacter_Combat = fBS2HkScaleSC_PlayerCharacter_Combat;
	vBS2HkScaleSC_m128_f32_2_PlayerCharacter_Combat = fBS2HkScaleSC_PlayerCharacter_Combat;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_PlayerCharacter_Combat

// @f4 0x142aacf30
namespace ns_init_bhkConvert_vHk2BSScaleSC_PlayerCharacter_Combat {
extern float fHk2BSScaleSC_PlayerCharacter_Combat;
extern float vHk2BSScaleSC_PlayerCharacter_Combat;
extern float vHk2BSScaleSC_m128_f32_1_PlayerCharacter_Combat;
extern float vHk2BSScaleSC_m128_f32_2_PlayerCharacter_Combat;

void init_bhkConvert_vHk2BSScaleSC_PlayerCharacter_Combat()
{
	vHk2BSScaleSC_PlayerCharacter_Combat = fHk2BSScaleSC_PlayerCharacter_Combat;
	vHk2BSScaleSC_m128_f32_1_PlayerCharacter_Combat = fHk2BSScaleSC_PlayerCharacter_Combat;
	vHk2BSScaleSC_m128_f32_2_PlayerCharacter_Combat = fHk2BSScaleSC_PlayerCharacter_Combat;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_PlayerCharacter_Combat

// @f4 0x142be3a40
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PlayerCharacter_Combat {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_3[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_3;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PlayerCharacter_Combat

// @f4 0x142be3aa0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_Combat {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_Combat()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_Combat

// @f4 0x142be3ab0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_Combat_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_Combat_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_Combat_2

// @f4 0x142be3ac0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_Combat_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_Combat_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_Combat_3

// @f4 0x142be3ad0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_Combat_4 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_Combat_4()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_Combat_4

// @f4 0x142be3ae0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_Combat_5 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_Combat_5()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_Combat_5

// @f4 0x142be3af0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_Combat_6 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_Combat_6()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_Combat_6
