#define NIPOINT3_SPECIAL_MEMBERS
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "BSSimpleList.h"
#include "BSTEventSink.h"
#include "shared/BSTValueRequestEvent.h"
#include "types/BGSQuestObjective.h"
#include "types/BGSInstancedQuestObjective.h"
#include "enums/PLAYER_ACTION.h"
template <class T> struct BSTOptional {
    T AlignedBuffer;
    bool hasValue;
};
class Actor;
template <unsigned int IndexBits, unsigned int GenerationBits>
class BSUntypedPointerHandle {
public:
    uint32_t nativeHandle;
};

template <class T, class Storage = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& other) : storage(other.storage) {}
    Storage storage;
};
class PlayerAutoAimActorEvent {
public:
    typedef BSPointerHandle<Actor> value_type;
};
template <class Event> class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event> > {
public:
    BSTOptional<typename Event::value_type> optionalValue;
    BSSpinLock dataLock;
};
typedef BSTValueEventSource<PlayerAutoAimActorEvent> PlayerAutoAimEventSource;
static_assert(offsetof(PlayerAutoAimEventSource, optionalValue) == 8, "event payload");
static_assert(offsetof(PlayerAutoAimEventSource, dataLock) == 0x10, "event lock");

#include <intrin.h>
#include <string.h>

class __declspec(align(16)) NiPoint3A : public NiPoint3 {};
static_assert(sizeof(NiPoint3A) == 16, "aligned point");
class BGSSaveGameBuffer;
class AITimeStamp {
public:
    void SaveGame(BGSSaveGameBuffer*) const;
    float fTimeStamp;
};

struct VelocitySample { NiPoint3 velocity; AITimeStamp time; };
struct VelocityHistory { BSTArrayHeapAllocator heap; BSTArrayBase base; };
class TESWorldSpace;
class TESObjectCELL;
class TESObjectREFR;
class DoorTeleportData;
struct PLAYER_TARGET_LOC {
    void SaveData(BGSSaveFormBuffer*) const;
    TESWorldSpace *pWorld;
    TESObjectCELL *pInterior;
    DoorTeleportData *pTransitionTel;
    NiPoint3 Location, Angle;
    TESObjectREFR *pWalkThroughDoor;
    void (*pfnArrivalFunc)(void *);
    int64_t  iArrivalFuncData;
    uint32_t hFurnitureRef, hFastTravelMarker;
    float fFastTravelDist;
    bool bResetWeather, bAllowAutoSave, bPreventLoadMenu, bSkyTransition, bIsValid;
};
static_assert(sizeof(PLAYER_TARGET_LOC) == 0x60, "queued target");

class BSHandleRefObject : public NiRefObject {
public:
    void AddRef() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    uint32_t HandleIndex() const { return m_uiRefCount >> 11; }
    void Release() {
        if (((_InterlockedExchangeAdd(reinterpret_cast<long*>(&m_uiRefCount), -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};
class TESObjectCELL;
class TESBoundObject;
class ExtraDataList;
class BGSInventoryList;
struct LOADED_REF_DATA;
struct OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    uint8_t animationAndEventInterfaces[0x88];
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    ExtraDataList* spExtraList;
    uint16_t usRefScale;
    int8_t eModelState;
    bool bPredestroyed;
    const NiPoint3& GetPosition() const { return data.Location; }
    TESWorldSpace* GetWorldspace();
    void SaveInventory(BGSSaveFormBuffer*);
};
static_assert(sizeof(TESObjectREFR) == 0x110 && offsetof(TESObjectREFR, data) == 0xc0, "reference data");
class TESNPC;
enum SEX : int32_t;
class Actor : public TESObjectREFR {
public:
    virtual void SaveGame(BGSSaveFormBuffer*) override;
    TESNPC* GetNPC() const;
    SEX GetSex() const;
};

template <class T> class NiPointer {
public:
    NiPointer() : object(nullptr) {}
    ~NiPointer() { if (object) object->Release(); }
    NiPointer& operator=(T* newObject) {
        if (object != newObject) {
            T* oldObject = object;
            if (newObject)
                newObject->AddRef();
            object = newObject;
            if (oldObject)
                oldObject->Release();
        }
        return *this;
    }
    T* operator->() const { return object; }
    T* get() const { return object; }

private:
    T* object;
};

class HandleManager;
// One slot of the handle table: the age and in-use bits of its handle, and the object.
struct HandleEntry {
    enum { IndexMask = 0x1FFFFF, AgeMask = 0x3E00000, InUse = 0x4000000 };
    uint32_t bits;
    BSHandleRefObject* object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& result) {
        const uint32_t bits = handle.storage.nativeHandle;
        if (bits != 0) {
            const uint32_t index = bits & HandleEntry::IndexMask;
            const uint32_t age = bits & HandleEntry::AgeMask;
            const HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
            result = static_cast<T*>(entry.object);
            if (!(entry.bits & HandleEntry::InUse) || (entry.bits & HandleEntry::AgeMask) != age
                || result->HandleIndex() != index) {
                handle.storage.nativeHandle = 0;
                result = 0;
            }
        } else {
            result = 0;
        }
        return result.get() != 0;
    }
};

namespace BGSCharacterTint {
    namespace Template { class Groups; }
    class Entries : public BSTArrayHeapAllocator, public BSTArrayBase {
    public:
        void SaveGame(const Template::Groups&, BGSSaveFormBuffer*) const;
    };
}

class TESRace : public TESForm {
public:
    struct FaceRelatedData { BGSCharacterTint::Template::Groups* pTintingTemplate; };
    uint8_t raceComponentsAndMorphData[0x678];
    FaceRelatedData* pFaceRelatedData[2];
};
class TESNPC {
public:
    SEX GetSex();
    uint8_t actorBaseFields[0x268];
    TESRace* pOriginalRace;
};
struct Crime { uint32_t iRefCount, ecrime; };
class TESFaction;
struct CrimeGoldStruct { uint32_t iViolent, iNonViolent, iTotalNonViolentAccumulated, iTotalViolentAccumulated; };
struct CrimeEntry { const TESFaction* faction; CrimeGoldStruct gold; CrimeEntry* next; };
struct StolenItemValueStruct { uint32_t stolenItemValueNoCrime, stolenItemValueCrime; };
struct StolenEntry { const TESFaction* faction; StolenItemValueStruct value; StolenEntry* next; };
struct SayOnceTimeStampStruct { uint32_t date; float hour; };
struct SpeechEntry { uint32_t formID; SayOnceTimeStampStruct stamp; SpeechEntry* next; };
static_assert(sizeof(SpeechEntry) == 0x18 && offsetof(SpeechEntry, next) == 0x10, "speech map slot");
static_assert(offsetof(SpeechEntry, stamp) == 4, "speech timestamp");
struct FriendshipFactionsStruct { uint16_t friendCounts[4]; };
struct FactionEntry { const TESFaction* faction; FriendshipFactionsStruct value; FactionEntry* next; };
typedef BGSInstancedQuestObjective Objective;
class EquippedItem {
public:
    void SaveGame(BGSSaveFormBuffer*) const;
    uint8_t equipmentData[0x28];
};
struct Terminal { uint32_t First; float Second; };
class TESQuestStageItem;
class TESQuest : public TESForm {
public:
    uint16_t GetStageIndexForStageItem(TESQuestStageItem*);
};
class TESQuestStageItem {
public:
    uint8_t stageState[0x15];
    uint8_t ucIndex;
    TESQuest* m_pOwner;
};
typedef BSSimpleList<TESQuestStageItem*> QuestLog;
class IteratorBase {
public:
    ~IteratorBase() {}
};
template<class T> class ArrayIterator : public IteratorBase {
public:
    ArrayIterator(T* item) : current(item) {}
    T& operator*() const { return *current; }
    ArrayIterator& operator++() { ++current; return *this; }
    bool operator!=(const ArrayIterator& other) const { return current != other.current; }

private:
    T* current;
};
template<class T> struct PlayerArray {
    BSTArrayHeapAllocator heap; BSTArrayBase base;
    T* data() const { return static_cast<T*>(heap.data); }
    ArrayIterator<T> begin() const { return ArrayIterator<T>(base.size == 0 ? 0 : data()); }
    ArrayIterator<T> end() const { return ArrayIterator<T>(base.size == 0 ? 0 : data() + base.size); }
    template<class F> void ForEach(const F& visitor) {
        for (ArrayIterator<T> it = begin(), last = end(); it != last; ++it) {
            if (visitor(*it) != 1)
                break;
        }
    }
};
struct SaveVisitor;
template<class T> struct ScatterTable {
    void BSTScatterTableBase_ForEachImpl_FriendshipFactionsStruct(const SaveVisitor& visitor);
    void BSTScatterTableBase_ForEachImpl_lambda_4ea82291(const SaveVisitor& visitor);
    uint32_t allocationFlags, capacity, freeCount, freeHint;
    const void* sentinel;
    void* allocation;
    T* entries;
    uint32_t size() const { return capacity - freeCount; }
    struct Iterator {
        T* current;
        T* limit;
        void advance() {
            do {
                ++current;
            } while (current < limit && !current->next);
        }
    };
    T* end() const { return entries ? entries + capacity : 0; }
    Iterator beginOccupied() const {
        Iterator result;
        result.current = 0;
        result.limit = 0;
        if (entries) {
            result.current = entries;
            result.limit = entries + capacity;
            bool done = false;
            while (!done) {
                if (result.current >= result.limit || result.current->next)
                    done = true;
                else
                    ++result.current;
            }
        }
        return result;
    }
    template<class F>
    void ForEach(const F& visitor) const {
        Iterator it = beginOccupied();
        T* const last = end();
        int result = 1;
        for (; it.current != last && result == 1; it.advance())
            result = visitor(it.current);
    }
};
struct PlayerActionObject { float fTimer; BSPointerHandle<TESObjectREFR> hRefObj; int32_t eNext; };
struct MapHeader { void* allocator; };
template<class T> struct PlayerMap : public MapHeader, public ScatterTable<T> {};
class DialoguePackage;
class TESClass;
class BSLight;
class BGSTextureSet;
class BGSScene;
class TESObjectWEAP;
class PlayerCharacter : public Actor {
public:
    virtual void SaveGame(BGSSaveFormBuffer *);
    uint32_t GetCombatGroupID() const { if (pCombatGroup) return *pCombatGroup; return 0; }
    uint8_t actorBaseData[0x308];
    TESRace* pRace;
    uint8_t actorToDisplayOnHUDLockData[0x218];
    PlayerMap<CrimeEntry> CrimeGoldMap;
    PlayerMap<StolenEntry> StolenItemValueMap;
    uint8_t CoverData[0x2c];
    BSPointerHandle<TESObjectREFR> hCommandWaitMarker;
    PlayerMap<FactionEntry> FactionOwnerFriendsMap;
    uint8_t lastKnownGoodPositionData[0x18];
    NiPoint3A lastKnownGoodNavmeshPosition;
    uint8_t BulletAutoAim[0xc];
    NiPoint3 CachedVelocity;
    uint8_t CurrentMapMarkers[0x18];
    VelocityHistory VelocityArray;
    uint8_t runesCastData[0x60];
    QuestLog listQuestLog;
    PlayerArray<Objective> listObjectives;
    uint8_t QuestTargets[0x30];
    PlayerMap<SpeechEntry> CurrentSayOnceInfosMap;
    PlayerMap<SpeechEntry> CurrentSpeechRepeatMap;
    uint8_t droppedRefListData[0x30];
    TESWorldSpace* pCachedWorldspace;
    NiPoint3 ExteriorPosition;
    uint8_t pipboyAnimSubGraphData[0x84];
    PLAYER_TARGET_LOC QueuedFlightLoc;
    NiPoint3A flightGridCenter;
    uint8_t flightMountPathingSolutionData[0x18];
    PlayerArray<uint32_t> RumorTopicInfoList;
    uint32_t TestChallangeInfoID;
    uint8_t closestConversationAlignmentData[0x4];
    DialoguePackage* pClosestConversation;
    DialoguePackage* pAIConversationRunning;
    int32_t iNumberofStealWarnings;
    float fStealWarningTimer;
    int32_t iNumberofPickpocketWarnings;
    float fPickPocketWarningTimer;
    AITimeStamp WarnToLeaveTimeStamp;
    uint8_t usingTeleportDoorTimeStampData[0xc];
    TESFaction* pCurrentPrisonFaction;
    uint32_t iJailSentence;
    uint8_t autoAimDebugSphereData[0x1c];
    int32_t iVampireFeedDetection;
    uint8_t mapMarkerIteratorData[0x8];
    BSPointerHandle<TESObjectREFR> hLoopingActivateRef;
    uint8_t uiDialogueCameraLastSceneID[0x4];
    PlayerActionObject PlayerActionObjectsA[15];
    int32_t eMostRecentAction;
    BSPointerHandle<Actor> hActorDoingPlayerCommand;
    uint8_t playerCurrentCommandTypeData[0x3c];
    BSPointerHandle<TESObjectREFR> hGrabbedObject;
    float fGrabObjectWeight;
    float fGrabDistance;
    uint8_t uiSecondsToSleepPerUpdate[0x4];
    uint32_t uiSleepSeconds;
    uint8_t firstPersonBipedAnimData[0x20];
    float fEyeHeight;
    float fGreetTimer;
    uint8_t fEncumberedTimer[0x4];
    float fPowerAttackTimer;
    uint8_t autoReloadTimerData[0x8];
    int32_t ihourstosleep;
    int32_t iAmountStolenSold;
    uint8_t uiValueStolen[0x4];
    BSPointerHandle<Actor> hLastRiddenMount;
    BSPointerHandle<Actor> hLightTarget;
    uint8_t fSortActorDistanceTimer[0x4];
    float fSitHeadingDelta;
    BSPointerHandle<TESObjectREFR> hPlayerMapMarker;
    uint8_t pPlayerMarkerPath[0x8];
    uint32_t uiSkillTrainingsThisLevel;
    uint8_t defaultClassAlignmentData[0x4];
    TESClass* pDefaultClass;
    uint32_t pCrimeCounts[7];
    uint8_t pendingPoisonData[0x14];
    int64_t iTotalPlayingTime;
    uint32_t iCharacterSeed;
    uint8_t lastKnownGoodLocationData[0x1c];
    BSLight* spPipboyLight;
    uint8_t niPipboyLightData[0x10];
    PlayerAutoAimEventSource hAutoAimActor;
    uint8_t homingTargetData[0x10];
    uint32_t* pCombatGroup;
    uint8_t ActorsToDisplayOnTheHUDArray[0x18];
    PlayerArray<EquippedItem> LastOneHandItemArray;
    uint8_t iTeammateCount[0x4];
    float fCombatTimer;
    float fYieldTimer;
    uint8_t chaseTimerData[0x14];
    AITimeStamp fCachedVelocityTimeStamp;
    float fTelekinesisDistance;
    float fCommandTimer;
    uint8_t fDialogueCameraChangeRate[0x4];
    float fFireWeaponEventTimer;
    uint8_t aeAnimationObjectAction[0x4];
    int32_t eGrabType;
    uint8_t hAssumedIdentity[0x4];
    int8_t cMurder;
    uint8_t _PerkCount;
    int8_t byCharGenFlag;
    uint8_t resistArrestCrimeAlignmentData[0x5];
    Crime* pResistArrestCrime;
    BGSCharacterTint::Entries* pTintingData;
    BGSTextureSet* pComplexion;
    TESRace* pCharGenRace;
    uint8_t currentAlchemyEffectData[0x10];
    TESObjectREFR* pCommandTarget;
    uint8_t walkThroughDoorData[0x18];
    float fVATSCriticalCharge;
    uint32_t uiVATSCriticalCount;
    uint32_t uiMaxVATSCriticalCount;
    float fTimeBlendingOutFirstPersonOffset;
    uint8_t lastMagnetismActorData[0x10];
    BSPointerHandle<TESObjectREFR> hWorkstationBeingLeft;
    BSPointerHandle<Actor> hActorLeavingWorkstation;
    BGSScene* pAllowDialogueCameraScene;
    BSPointerHandle<Actor> hHelloActor;
    uint8_t weaponAmmoRefAlignmentData[0x4];
    TESObjectREFR* pWeaponAmmoRef;
    uint8_t equippingAmmoCountData[0x8];
    BSPointerHandle<TESObjectREFR> hLastUsedPowerArmor;
    uint8_t lastUsedPowerArmorMarkerPathData[0xc];
    TESObjectWEAP* pLastUsedThrownWeapon;
    uint8_t hPowerArmorInteriorSoundHandle[0x8];
    PlayerArray<Terminal> LockedTerminalsA;
    uint8_t boneMapping1stTo3rdData[0x2c];
    int8_t eQueuedSwitch;
    uint8_t charGenHUDModeAlignmentData[0x3];
    uint32_t CharGenHUDMode;
    bool insideMemoryHUDMode : 1;
    bool xpSyncedWithHUDNotification : 1;
    bool travelUseDoor : 1;
    bool transporting : 1;
    bool overAutoAimTarget : 1;
    bool showQuestItemsInInventory : 1;
    bool hostileDetection : 1;
    bool escaping : 1;
    bool forceQuestTargetRepath : 1;
    bool speaking : 1;
    bool isSleeping : 1;
    bool actorinSneakRange : 1;
    bool greetingPlayer : 1;
    bool beenAttacked : 1;
    bool allowEGMCacheClear : 1;
    bool aiControlledToPos : 1;
    bool aiControlledFromPos : 1;
    bool aiControlledPackage : 1;
    bool returnToLastKnownGoodPosition : 1;
    bool beingChased : 1;
    bool is3rdPersonModelShown : 1;
    bool hideFirstPersonGeometry : 1;
    bool insufficientChargeMessageShownL : 1;
    bool insufficientChargeMessageShownR : 1;
    bool target3DDistant : 1;
    bool playerInCombat : 1;
    bool attemptedYieldInCurrentCombat : 1;
    bool currentAlchemyIsPoison : 1;
    bool positioning : 1;
    bool crimeReporting : 1;
    bool healthTutorialShown : 1;
    bool magickaTutorialShown : 1;
    bool staminaTutorialShown : 1;
    bool goToJailQueued : 1;
    bool doorAutosaveQueued : 1;
    bool sprintToggled : 1;
    bool useHighSpeedLoading : 1;
    bool sceneActionActive : 1;
    bool sayingHello : 1;
    bool disabledRadio : 1;
    bool updateAutoAimActor : 1;
    bool autoReload : 1;
    bool usingScopeWithOverlay : 1;
    bool steadyingWeapon : 1;
    bool speechChallengeReward : 1;
    bool blendOutFirstPersonOffset : 1;
    bool dialogueCameraConsiderResume : 1;
    bool shouldFollowerSupressIdleChatter : 1;
    bool idleChatter : 1;
    bool switchingPerspectives : 1;
    bool onElevator : 1;
    bool sayCommandResponse : 1;
    bool inLooksMenu : 1;
    bool playingTimeFrozen : 1;
    bool everModded : 1;
};
class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();
    virtual TESForm* GetForm();
    virtual TESObjectREFR* GetReference();
    virtual Actor* GetActor();
    uint8_t* Buffer;
    uint32_t iBufferSize, iBufferPosition;

    void SaveDataEndian(const void*, uint32_t, uint32_t, uint32_t);
    void SaveData(const NiPoint3A*, uint32_t, uint32_t);
    void SaveFormID(const TESForm*, uint32_t);
    void SaveFormID(uint32_t, uint32_t);
    uint32_t StartVariableSizedValue();
    void SaveVariableSizedValue(uint32_t);
    void SaveVariableSizedValue(uint32_t, uint32_t);

protected:
    void ExpandBuffer(uint32_t);

public:

    template<class T>
    void SaveData(const T* apData, uint32_t auiCount = 1, uint32_t auiFlags = 0) {
        if (auiCount == 1) {
            const uint32_t end = iBufferPosition + sizeof(T);
            const T val = *apData;
            if (end > iBufferSize)
                ExpandBuffer(end);
            *reinterpret_cast<T*>(Buffer + iBufferPosition) = val;
            iBufferPosition = end;
        } else {
            SaveDataEndian(apData, auiCount * sizeof(T), sizeof(T), auiFlags);
        }
    }

    // The point is copied before a buffer expansion can invalidate the input.
    __forceinline void SavePoint(const NiPoint3& point) {
        const NiPoint3 copy(point.x, point.y, point.z);
        if (sizeof(NiPoint3) > 12) {
            SaveDataEndian(&copy, sizeof(NiPoint3), sizeof(float), 0);
            return;
        }
        const uint32_t end = iBufferPosition + sizeof(NiPoint3);
        if (end > iBufferSize)
            ExpandBuffer(end);
        NiPoint3* target = reinterpret_cast<NiPoint3*>(Buffer + iBufferPosition);
        target->x = point.x;
        target->y = point.y;
        target->z = point.z;
        iBufferPosition = end;
    }
    __forceinline void SaveData(const NiPoint3* point, uint32_t size, uint32_t flags) {
        if (size == sizeof(NiPoint3))
            SavePoint(NiPoint3(point->x, point->y, point->z));
        else
            SaveDataEndian(point, size, sizeof(float), flags);
    }
    void Write(const NiPoint3& input) {
        SaveData(&input, sizeof(NiPoint3), 0);
    }
    void Write(const bool& value) {
        SaveData(&value);
    }
    template<class T> void Write(const T& input) {
        SaveData(&input);
    }
    template<class T> void SaveFormID(BSPointerHandle<T> aHandle, uint32_t auiFlags = 0) {
        NiPointer<T> resolved;
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(aHandle, resolved);
        SaveFormID(resolved.get(), auiFlags);
    }
};
class BGSSaveFormBuffer : public BGSSaveGameBuffer {};
inline void BGSSaveGameBuffer_SaveFormID_TESForm(BGSSaveGameBuffer* buffer, const void* form, uint32_t flags) {
    buffer->SaveFormID(static_cast<const TESForm*>(form), flags);
}
extern NiPoint3 NiPoint3_ZERO;
class PlayerRegionState {
public:
    void SaveGame(BGSSaveFormBuffer*);
};
extern "C" PlayerRegionState* BSTSingletonSDMBase_pinstanceS_PlayerRegionState;

struct SaveVisitor {
    explicit SaveVisitor(BGSSaveFormBuffer*& target) : buffer(target) {}
    BGSSaveFormBuffer*& buffer;
};
float GetCameraShakeMult();
float GetCameraShakeCurrentTime();
class PlayerCamera {
public:
    void SaveGame(BGSSaveFormBuffer*);
};
extern "C" PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
struct CrimeGoldVisitor {
    explicit CrimeGoldVisitor(BGSSaveFormBuffer*& target) : buffer(target) {}
    int PlayerCharacter_lambda_6b9492dc_operator_call(const TESFaction* const& faction, const CrimeGoldStruct& gold) const;
    int operator()(const CrimeEntry* entry) const { return PlayerCharacter_lambda_6b9492dc_operator_call(entry->faction, entry->gold); }
    BGSSaveFormBuffer*& buffer;
};
struct StolenItemVisitor {
    explicit StolenItemVisitor(BGSSaveFormBuffer*& target) : buffer(target) {}
    int operator()(const StolenEntry* entry) const {
        BGSSaveGameBuffer_SaveFormID_TESForm(buffer, entry->faction, 0);
        buffer->Write(entry->value.stolenItemValueNoCrime);
        buffer->Write(entry->value.stolenItemValueCrime);
        return 1;
    }
    BGSSaveFormBuffer*& buffer;
};
struct SayOnceVisitor {
    explicit SayOnceVisitor(BGSSaveFormBuffer*& target) : buffer(target) {}
    int operator()(const SpeechEntry* entry) const {
        buffer->SaveFormID(entry->formID, 0);
        buffer->Write(entry->stamp.date);
        buffer->Write(entry->stamp.hour);
        return 1;
    }
    BGSSaveFormBuffer*& buffer;
};
extern void* BSTSingletonSDMBase_pinstanceS_ProcessLists;
uint16_t ProcessLists_GetCrimeIndex(void*, uint32_t, Crime*);
void ActorMagicCaster_SaveReticuleController(BGSSaveFormBuffer*);
namespace RadioManager {
    bool QPlayerRadioEnabled();
    float QCurrentPlayerFreq();
}
struct TerminalVisitor {
    explicit TerminalVisitor(BGSSaveFormBuffer*& target) : buffer(target) {}
    int PlayerCharacter_lambda_9c36b870_operator_call(Terminal& terminal) const;
    int operator()(Terminal& terminal) const { return PlayerCharacter_lambda_9c36b870_operator_call(terminal); }
    BGSSaveFormBuffer*& buffer;
};
class TESDataHandler {
public:
    bool CheckModsLoaded(bool);
};
extern "C" TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

static_assert(offsetof(TESNPC, pOriginalRace) == 0x268, "base race");
static_assert(offsetof(TESRace, pFaceRelatedData) == 0x698, "race face data");
static_assert(offsetof(BGSSaveGameBuffer, iBufferPosition) == 0x14 && sizeof(BGSSaveGameBuffer) == 0x18, "writer cursor");
static_assert(offsetof(PlayerCharacter, CurrentSayOnceInfosMap) == 0x820 && offsetof(PlayerCharacter, CurrentSpeechRepeatMap) == 0x850, "speech map owners");
static_assert(sizeof(CrimeEntry) == 0x20 && sizeof(StolenEntry) == 0x18 && sizeof(FactionEntry) == 0x18, "faction map slots");
static_assert(offsetof(PlayerCharacter, CachedVelocity) == 0x72C && offsetof(PlayerCharacter, ExteriorPosition) == 0x8B8, "packed points");
static_assert(offsetof(PlayerCharacter, QueuedFlightLoc) == 0x948 && offsetof(PlayerCharacter, flightGridCenter) == 0x9B0, "flight fields");
static_assert(offsetof(PlayerCharacter, uiSleepSeconds) == 0xB6C && offsetof(PlayerCharacter, hAutoAimActor) == 0xC50 && sizeof(PlayerAutoAimEventSource) == 0x18, "player scalar fields");
static_assert(offsetof(PlayerCharacter, LockedTerminalsA) == 0xDB0 && offsetof(PlayerCharacter, CharGenHUDMode) == 0xDF8, "tail fields");
// src: PC_PDB_2019 0x140ea75b0
void PlayerCharacter::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) {
    Actor::SaveGame(apSaveGameBuffer);
    bool btemp;
    btemp = this->is3rdPersonModelShown;
    apSaveGameBuffer->SaveData(&btemp);
    apSaveGameBuffer->Write(this->uiSleepSeconds);
    btemp = this->actorinSneakRange;
    apSaveGameBuffer->SaveData(&btemp);
    btemp = this->greetingPlayer;
    apSaveGameBuffer->SaveData(&btemp);
    apSaveGameBuffer->Write(this->fGreetTimer);
    apSaveGameBuffer->Write(this->ihourstosleep);
    apSaveGameBuffer->Write(this->cMurder);
    apSaveGameBuffer->Write(this->iAmountStolenSold);
    btemp = this->beenAttacked;
    apSaveGameBuffer->SaveData(&btemp);
    NiPointer<TESObjectREFR> spplayerMapMarker;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(this->hPlayerMapMarker, spplayerMapMarker);
    const NiPoint3& markerLocation = spplayerMapMarker.get() ? spplayerMapMarker.get()->GetPosition() : NiPoint3_ZERO;
    // Q14: Capture each marker coordinate before writing the heading, as the save format does.
    NiPoint3 playerMarkerLoc;
    playerMarkerLoc.x = markerLocation.x;
    playerMarkerLoc.y = markerLocation.y;
    playerMarkerLoc.z = markerLocation.z;
    apSaveGameBuffer->Write(this->fSitHeadingDelta);
    apSaveGameBuffer->Write(playerMarkerLoc);
    apSaveGameBuffer->Write(this->fEyeHeight);
    apSaveGameBuffer->Write(this->uiSkillTrainingsThisLevel);
    btemp = this->isSleeping;
    apSaveGameBuffer->SaveData(&btemp);
    apSaveGameBuffer->Write(this->byCharGenFlag);
    apSaveGameBuffer->Write(this->iTotalPlayingTime);
    btemp = this->beingChased;
    apSaveGameBuffer->SaveData(&btemp);
    apSaveGameBuffer->SaveDataEndian(&this->eGrabType, sizeof(this->eGrabType), sizeof(this->eGrabType), 0);
    apSaveGameBuffer->Write(this->fGrabObjectWeight);
    apSaveGameBuffer->Write(this->fGrabDistance);
    btemp = this->showQuestItemsInInventory;
    apSaveGameBuffer->SaveData(&btemp);
    apSaveGameBuffer->Write(this->iCharacterSeed);
    apSaveGameBuffer->Write(this->fCombatTimer);
    apSaveGameBuffer->Write(this->fYieldTimer);
    apSaveGameBuffer->Write(this->iNumberofStealWarnings);
    apSaveGameBuffer->Write(this->fStealWarningTimer);
    apSaveGameBuffer->Write(this->iNumberofPickpocketWarnings);
    apSaveGameBuffer->Write(this->fPickPocketWarningTimer);
    this->WarnToLeaveTimeStamp.SaveGame(apSaveGameBuffer);
    btemp = this->speaking;
    apSaveGameBuffer->SaveData(&btemp);
    btemp = this->hostileDetection;
    apSaveGameBuffer->SaveData(&btemp);
    apSaveGameBuffer->Write(this->iVampireFeedDetection);
    for (int i = 0; i < 7; ++i)
        apSaveGameBuffer->Write(this->pCrimeCounts[i]);
    apSaveGameBuffer->SaveData(&this->lastKnownGoodNavmeshPosition, sizeof(NiPoint3A), 0);
    apSaveGameBuffer->Write(this->CachedVelocity);
    this->fCachedVelocityTimeStamp.SaveGame(apSaveGameBuffer);
    VelocityHistory* history = &this->VelocityArray;
    uint32_t count = history ? this->VelocityArray.base.size : 0;
    apSaveGameBuffer->SaveVariableSizedValue(count);
    for (uint32_t i = 0; i < count; ++i) {
        VelocitySample& sample = static_cast<VelocitySample*>(history->heap.data)[i];
        apSaveGameBuffer->Write(sample.velocity);
        sample.time.SaveGame(apSaveGameBuffer);
    }
    this->QueuedFlightLoc.SaveData(apSaveGameBuffer);
    void* location = 0;
    TESObjectREFR* markerPtr = spplayerMapMarker.get();
    if (markerPtr) {
        location = markerPtr->GetWorldspace();
        if (!location) location = markerPtr->pParentCell;
    }
    BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, this->pDefaultClass, 0);
    BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, location, 0);
    BSTSingletonSDMBase_pinstanceS_PlayerRegionState->SaveGame(apSaveGameBuffer);
    BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, this->pClosestConversation, 0);
    BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, this->pAIConversationRunning, 0);
    apSaveGameBuffer->SaveFormID(this->hGrabbedObject);
    apSaveGameBuffer->SaveFormID(this->hAutoAimActor.optionalValue.AlignedBuffer);

    uint32_t countOffset = apSaveGameBuffer->StartVariableSizedValue();
    uint32_t actions = 0;
    int32_t ecurr = this->eMostRecentAction;
    while (ecurr > PLAYER_ACTION_NONE && ecurr < PLAYER_ACTION_TOTAL) {
        ++actions;
        apSaveGameBuffer->SaveDataEndian(&ecurr, sizeof(ecurr), sizeof(ecurr), 0);
        apSaveGameBuffer->Write(this->PlayerActionObjectsA[ecurr].fTimer);
        apSaveGameBuffer->SaveFormID(this->PlayerActionObjectsA[ecurr].hRefObj);
        ecurr = this->PlayerActionObjectsA[ecurr].eNext;
    }
    apSaveGameBuffer->SaveVariableSizedValue(actions, countOffset);
    uint32_t quests = 0;
    uint32_t questCountOffset = apSaveGameBuffer->StartVariableSizedValue();
    for (QuestLog* link = &this->listQuestLog; link; link = link->m_pkNext) {
        TESQuestStageItem* stage = link->m_item;
        if (stage) {
            TESQuest* quest = stage->m_pOwner;
            uint16_t sstageIndex = quest->GetStageIndexForStageItem(stage);
            uint8_t cstageitemIndex = stage->ucIndex;
            apSaveGameBuffer->SaveFormID(quest, 0);
            apSaveGameBuffer->Write(sstageIndex);
            apSaveGameBuffer->Write(cstageitemIndex);
            ++quests;
        }
    }
    apSaveGameBuffer->SaveVariableSizedValue(quests, questCountOffset);
    PlayerArray<Objective>* objectives = &this->listObjectives;
    count = objectives ? this->listObjectives.base.size : 0;
    apSaveGameBuffer->SaveVariableSizedValue(count);
    for (uint32_t i = 0; i < count; ++i)
        objectives->data()[i].SaveGame(apSaveGameBuffer);
    uint32_t igroupID = GetCombatGroupID();
    apSaveGameBuffer->Write(igroupID);
    float fcameraShakeMult = GetCameraShakeMult();
    float fcameraShakeCurrentTime = GetCameraShakeCurrentTime();
    apSaveGameBuffer->Write(fcameraShakeMult);
    apSaveGameBuffer->Write(fcameraShakeCurrentTime);
    BSTSingletonSDMBase_pinstanceS_PlayerCamera->SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveVariableSizedValue(this->CrimeGoldMap.size());
    this->CrimeGoldMap.ForEach(CrimeGoldVisitor(apSaveGameBuffer));
    apSaveGameBuffer->SaveFormID(this->hActorDoingPlayerCommand);
    apSaveGameBuffer->Write(this->fTelekinesisDistance);
    apSaveGameBuffer->SaveVariableSizedValue(this->StolenItemValueMap.size());
    this->StolenItemValueMap.ForEach(StolenItemVisitor(apSaveGameBuffer));
    btemp = this->attemptedYieldInCurrentCombat;
    apSaveGameBuffer->SaveData(&btemp);
    Crime* crime = this->pResistArrestCrime;
    uint8_t ccrimeType = 0xff;
    if (crime) {
        ccrimeType = static_cast<uint8_t>(crime->ecrime);
        uint16_t icrimeIndex = ProcessLists_GetCrimeIndex(BSTSingletonSDMBase_pinstanceS_ProcessLists, crime->ecrime, crime);
        apSaveGameBuffer->Write(ccrimeType);
        apSaveGameBuffer->Write(icrimeIndex);
    } else {
        apSaveGameBuffer->Write(ccrimeType);
    }
    BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, this->pCachedWorldspace, 0);
    apSaveGameBuffer->Write(this->ExteriorPosition);
    apSaveGameBuffer->SaveData(&this->flightGridCenter, sizeof(NiPoint3A), 0);
    apSaveGameBuffer->Write(this->fCommandTimer);
    apSaveGameBuffer->SaveFormID(this->hLastRiddenMount);
    apSaveGameBuffer->SaveFormID(this->hCommandWaitMarker);
    apSaveGameBuffer->SaveFormID(this->hLightTarget);
    TESRace* race = GetNPC()->pOriginalRace;
    BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, race, 0);
    if (this->pCharGenRace) race = this->pCharGenRace;
    BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, race, 0);
    BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, this->pRace, 0);
    SEX uisaveSex = GetNPC()->GetSex();
    apSaveGameBuffer->Write(uisaveSex);
    uint32_t zero = 0;
    const BGSCharacterTint::Template::Groups* faceTemplate = nullptr;
    if (this->pTintingData && this->pTintingData->size && race) {
        TESRace::FaceRelatedData* face = race->pFaceRelatedData[GetSex()];
        if (face) faceTemplate = face->pTintingTemplate;
    }
    if (faceTemplate)
        this->pTintingData->SaveGame(*faceTemplate, apSaveGameBuffer);
    else
        apSaveGameBuffer->SaveData(&zero);
    BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, this->pComplexion, 0);
    apSaveGameBuffer->Write(this->iJailSentence);
    BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, this->pCurrentPrisonFaction, 0);
    apSaveGameBuffer->SaveVariableSizedValue(this->FactionOwnerFriendsMap.size());
    this->FactionOwnerFriendsMap.BSTScatterTableBase_ForEachImpl_FriendshipFactionsStruct(SaveVisitor(apSaveGameBuffer));
    apSaveGameBuffer->Write(this->escaping);
    apSaveGameBuffer->Write(this->crimeReporting);
    apSaveGameBuffer->Write(this->hideFirstPersonGeometry);
    apSaveGameBuffer->Write(this->aiControlledToPos);
    apSaveGameBuffer->Write(this->aiControlledFromPos);
    apSaveGameBuffer->Write(this->aiControlledPackage);
    ActorMagicCaster_SaveReticuleController(apSaveGameBuffer);
    PlayerArray<EquippedItem>* items = &this->LastOneHandItemArray;
    count = items ? this->LastOneHandItemArray.base.size : 0;
    apSaveGameBuffer->SaveVariableSizedValue(count);
    for (uint32_t i = 0; i < count; ++i)
        items->data()[i].SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->Write(this->_PerkCount);
    apSaveGameBuffer->SaveVariableSizedValue(this->CurrentSayOnceInfosMap.size());
    this->CurrentSayOnceInfosMap.ForEach(SayOnceVisitor(apSaveGameBuffer));
    apSaveGameBuffer->Write(this->fPowerAttackTimer);
    apSaveGameBuffer->Write(this->healthTutorialShown);
    apSaveGameBuffer->Write(this->magickaTutorialShown);
    apSaveGameBuffer->Write(this->staminaTutorialShown);
    apSaveGameBuffer->Write(this->updateAutoAimActor);
    apSaveGameBuffer->Write(this->autoReload);
    apSaveGameBuffer->Write(this->usingScopeWithOverlay);
    apSaveGameBuffer->Write(this->fVATSCriticalCharge);
    apSaveGameBuffer->Write(this->uiVATSCriticalCount);
    apSaveGameBuffer->Write(this->uiMaxVATSCriticalCount);
    uint32_t uisize = this->RumorTopicInfoList.base.size;
    apSaveGameBuffer->SaveData(&uisize);
    if (uisize) {
        uint32_t i = 0;
        while (i < uisize) {
            const uint32_t sstageIndex = i;
            apSaveGameBuffer->SaveFormID(this->RumorTopicInfoList.data()[sstageIndex], 0);
            i = sstageIndex + 1;
        }
    }
    apSaveGameBuffer->SaveFormID(this->TestChallangeInfoID, 0);
    apSaveGameBuffer->Write(this->speechChallengeReward);
    apSaveGameBuffer->Write(this->fTimeBlendingOutFirstPersonOffset);
    apSaveGameBuffer->Write(this->blendOutFirstPersonOffset);
    BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, this->pCommandTarget, 0);
    bool savedMode = RadioManager::QPlayerRadioEnabled();
    apSaveGameBuffer->Write(savedMode);
    float ftemp = RadioManager::QCurrentPlayerFreq();
    apSaveGameBuffer->Write(ftemp);
    bool hasLight = this->spPipboyLight != 0;
    apSaveGameBuffer->Write(hasLight);
    BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, this->pAllowDialogueCameraScene, 0);
    apSaveGameBuffer->SaveFormID(this->hActorLeavingWorkstation);
    apSaveGameBuffer->SaveFormID(this->hWorkstationBeingLeft);
    apSaveGameBuffer->SaveFormID(this->hLoopingActivateRef);
    apSaveGameBuffer->SaveFormID(this->hHelloActor);
    this->pWeaponAmmoRef->SaveInventory(apSaveGameBuffer);
    btemp = this->shouldFollowerSupressIdleChatter;
    apSaveGameBuffer->SaveData(&btemp);
    apSaveGameBuffer->Write(this->fFireWeaponEventTimer);
    apSaveGameBuffer->Write(this->idleChatter);
    apSaveGameBuffer->SaveVariableSizedValue(this->CurrentSpeechRepeatMap.size());
    this->CurrentSpeechRepeatMap.BSTScatterTableBase_ForEachImpl_lambda_4ea82291(SaveVisitor(apSaveGameBuffer));
    uint32_t isize = this->LockedTerminalsA.base.size;
    apSaveGameBuffer->SaveData(&isize);
    this->LockedTerminalsA.ForEach(TerminalVisitor(apSaveGameBuffer));
    apSaveGameBuffer->SaveFormID(this->hLastUsedPowerArmor);
    BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, this->pLastUsedThrownWeapon, 0);
    apSaveGameBuffer->Write(this->onElevator);
    apSaveGameBuffer->Write(this->sayCommandResponse);
    int8_t queuedSwitchValue = this->eQueuedSwitch;
    apSaveGameBuffer->Write(queuedSwitchValue);
    apSaveGameBuffer->Write(this->CharGenHUDMode);
    apSaveGameBuffer->Write(this->insideMemoryHUDMode);
    bool everModded = BSTSingletonSDMBase_pinstanceS_TESDataHandler->CheckModsLoaded(true);
    this->everModded = everModded;
    apSaveGameBuffer->Write(this->everModded);
}
