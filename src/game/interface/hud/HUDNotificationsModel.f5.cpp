// Functions of game/interface/hud/HUDNotificationsModel in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "BSTArray_inst.h"
#include <functional>
#include <new>
#include <utility>
#include "BSTArray.h"
#include "shared/CanDisplayNextHUDObjective.h"
#include "types/BSInputEventReceiver.h"
#include "types/BSInputEventQueue.h"
#include "types/HelpMessageManager.h"
#include "types/HUDQuestVaultBoySwfName.h"
#include "types/HUDNotificationDisplayEvent.h"

// @f4 0x140a65430  game/interface/hud/HUDNotificationsModel.cpp:118
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_HUDNotificationsModel_UpdateHUDModel {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

namespace nsHUDTypes { struct NotificationInfo; }

struct BSTOptional_BSFixedString {
  __declspec(align(8)) char AlignedBuffer[8];
  bool hasValue;
  BSTOptional_BSFixedString() : hasValue(false) {}
  BSFixedString &value() { return *reinterpret_cast<BSFixedString *>(AlignedBuffer); }
  void Set(BSFixedString &&s) {
    if (hasValue)
      value() = std::move(s);
    else {
      new (AlignedBuffer) BSFixedString(std::move(s));
      hasValue = true;
    }
  }
  ~BSTOptional_BSFixedString() {
    if (hasValue) {
      value().~BSFixedString();
      hasValue = false;
    }
  }
};
template <class T, class F> struct Deferred {
  T value;
  bool valid;
  F fn;
  Deferred(F f) : valid(false), fn(f) {}
  ~Deferred() { valid = false; }
};
class HUDNotificationsModel;
// Each of the simple predicates captures only the model.
struct ModelQuery {
  HUDNotificationsModel *model;
  ModelQuery(HUDNotificationsModel *owner) : model(owner) {}
};
typedef Deferred<bool, ModelQuery> Flag;
typedef Deferred<unsigned, ModelQuery> Count;
struct TutorialCheck {
  Flag *isValidTutorialHUDMode, *showingFeaturedItemVaultBoy, *isValidQuestUpdateMode, *currentlyShowingQuestVaultBoy, *isValidMessageMode, *hasHUDMessages;
};
// The tutorial check runs once before the queue is read.
struct TutorialPredicate {
  bool value, valid;
  TutorialCheck fn;
  explicit TutorialPredicate(TutorialCheck f) : valid(false), fn(f) {}
};
struct CountCheck {
  Count *count;
};
struct CachedTutorial {
  BSTOptional_BSFixedString result;
  BSTOptional_BSFixedString *message;
};
struct Pending {
  Deferred<bool, CountCheck> *notifications;
  HUDNotificationsModel *model;
};
struct TutorialBlock {
  Flag *tutorial;
  Deferred<bool, Pending> *notifications;
};
struct NotificationCheck {
  Deferred<bool, CountCheck> *notifications;
  Flag *cooldown, *questMode;
  Deferred<bool, TutorialBlock> *blocked;
};
struct ReminderCheck {
  HUDNotificationsModel *model;
  Flag *tutorial, *messages, *messageMode;
};
// Each predicate receives its own capture block.
extern bool HUDNotificationsModel_lambda_00dd95b4_operator_call(TutorialCheck *), HUDNotificationsModel_lambda_3d999aff_operator_call(NotificationCheck *),
    HUDNotificationsModel_lambda_7e4df549_operator_call(ReminderCheck *);
extern HelpMessageManager *BSTSingletonSDMBase_pinstanceS_HelpMessageManager;
extern BSInputEventQueue *BSTSingletonSDMBase_pinstanceS_BSInputEventQueue;
extern float appTimer_fRealTimeDelta;
// The queue takes the manager at its base address. The manager fills an
// optional string by reference.
extern void HelpMessageManager_UpdateHelpMessages(HelpMessageManager *, BSTOptional_BSFixedString &);
// Both calls receive the tutorial event source as their first argument.
extern bool BSTValueEventSource_HUDTutorialTextEvent_SetValueIfDifferent(void *, const BSFixedString &);
extern void BSTValueEventSource_HUDTutorialTextEvent_ClearValue(void *);

// The broadcast takes the source object alone.
extern void BSTValueEventSource_ShowingExperienceEvent_BroadcastEvent(void *);
namespace nsLevelUpMenu {
void TickLevelUpReminder();
}
struct BSTValueEventSource_HUDTutorialTextEvent {
  void *source;
  struct {
    const char *text;
    bool valid;
  } OptionalValue;
  BSSpinLock DataLock;
};
struct BSTOptional_bool {
  bool AlignedBuffer, hasValue;
  bool operator==(bool other) const { return hasValue && AlignedBuffer == other; }
  bool Update(bool v) {
    const bool changed = !(*this == v);
    if (changed)
      *this = v;
    return changed;
  }
  void operator=(bool other) {
    if (hasValue)
      AlignedBuffer = other;
    else {
      new (&AlignedBuffer) bool(other);
      hasValue = true;
    }
  }
};
struct BSTValueEventSource_ShowingExperienceEvent {
  void *source;
  BSTOptional_bool OptionalValue;
  BSSpinLock DataLock;
  __forceinline bool SetValueIfDifferent(const bool &v) {
    BSAutoLock<BSSpinLock> guard(DataLock);
    const bool changed = OptionalValue.Update(v);
    if (changed)
      BSTValueEventSource_ShowingExperienceEvent_BroadcastEvent(this);
    return changed;
  }
};
class HUDNotificationsModel {
  void UpdateNotificationVignette();
  void UpdateExperienceMeter();
  bool IsShowingXP() const;
  struct HUDModes {
    void *ValidHUDModesA_pBuffer;
    unsigned modeData[5];
    bool bCanBeVisible;
  };
  char eventSinks[24];
  HUDModes QuestUpdateModes, ExperienceMeterModes, TutorialTextModes,
      MessagesModes;
  BSTArray<nsHUDTypes::NotificationInfo, BSTArrayHeapAllocator> NotificationsA;
  BSSpinLock NotificationsArrayLock;
  BSTValueEventSource_HUDTutorialTextEvent TutorialText;
  char CurrentObjective[40];
  BSTValueEventSource_HUDTutorialTextEvent CurrentQuestVaultBoy;
  char CurrentNotification[40];
  BSTValueEventSource_ShowingExperienceEvent ShowingExperience;
  char CanShowNextObjective[24], HasHUDMessages[24],
      ShowingFeaturedItemVaultBoy[24];
  struct ManualCountdownTimer {
    float TimeRemaining, CountdownDuration;
    bool IsActive;
    void Update() {
      TimeRemaining -= appTimer_fRealTimeDelta;
      if (TimeRemaining < 0)
        TimeRemaining = 0;
    }
    bool Done() const { return IsActive && TimeRemaining == 0; }
  } DisplayTimer, PostDisplayCooldownTimer;

public:
  void UpdateHUDModel();
};
// src: PC_PDB_2019 0x140a65430
void HUDNotificationsModel::UpdateHUDModel() {
  BSAutoLock<BSSpinLock> guard(NotificationsArrayLock);
  if (QuestUpdateModes.bCanBeVisible && PostDisplayCooldownTimer.IsActive) {
    PostDisplayCooldownTimer.Update();
    if (PostDisplayCooldownTimer.Done())
      PostDisplayCooldownTimer.IsActive = false;
  }
  ModelQuery currentlyShowingQuestVaultBoy(this);
  Flag postDisplayCooldown(this);
  Flag showingQuestVignette(currentlyShowingQuestVaultBoy);
  const ModelQuery modeQuery(this);
  const auto modes = std::cref(modeQuery);
  Flag isValidTutorialHUDMode(modes), isValidQuestUpdateMode(modes),
      isValidMessageMode(modes), hasHUDMessages(this),
      showingFeaturedItemVaultBoy(this);
  TutorialCheck canShowTutorialTextFn = {
      &isValidTutorialHUDMode, &showingFeaturedItemVaultBoy,
      &isValidQuestUpdateMode, &showingQuestVignette,
      &isValidMessageMode,     &hasHUDMessages};
  TutorialPredicate canShowTutorialText(canShowTutorialTextFn);

  BSTOptional_BSFixedString nextHelpMessage;
  if (HUDNotificationsModel_lambda_00dd95b4_operator_call(&canShowTutorialText.fn)) {
    BSTSingletonSDMBase_pinstanceS_BSInputEventQueue->StartInputProcessing(*BSTSingletonSDMBase_pinstanceS_HelpMessageManager);
    HelpMessageManager_UpdateHelpMessages(BSTSingletonSDMBase_pinstanceS_HelpMessageManager, nextHelpMessage);
  }

  CachedTutorial text;
  text.message = &nextHelpMessage;
  BSTOptional_BSFixedString &nextTutorialText = text.result;
  if (text.message->hasValue) {
    {
      BSFixedString message(text.message->value());
      nextTutorialText.Set(std::move(message));
    }
    BSTValueEventSource_HUDTutorialTextEvent_SetValueIfDifferent(&TutorialText, nextTutorialText.value());
  } else {
    bool valid;
    {
      BSAutoLock<BSSpinLock> lock(TutorialText.DataLock);
      valid = TutorialText.OptionalValue.valid;
    }
    if (valid)
      BSTValueEventSource_HUDTutorialTextEvent_ClearValue(&TutorialText);
  }
  Count numNotifications(this);
  Flag showingTutorial(this);
  CountCheck countCapture = {&numNotifications};
  Deferred<bool, CountCheck> hasNotifications(countCapture);

  Pending pending = {&hasNotifications, this};
  Deferred<bool, Pending> getHasPendingQuestNotifications(pending);
  TutorialBlock block = {&showingTutorial, &getHasPendingQuestNotifications};
  Deferred<bool, TutorialBlock> tutorialBlockingQuestNotification(block);
  {
    NotificationCheck canShowNotificationFn = {
        &hasNotifications, &postDisplayCooldown, &isValidQuestUpdateMode,
        &tutorialBlockingQuestNotification};
    Deferred<bool, NotificationCheck> canShowNotification(
        canShowNotificationFn);
    if (HUDNotificationsModel_lambda_3d999aff_operator_call(&canShowNotification.fn))
      UpdateNotificationVignette();
  }
  UpdateExperienceMeter();
  ShowingExperience.SetValueIfDifferent(IsShowingXP());
  {
    ReminderCheck ticklevelUpReminderFn = {
        this, &showingTutorial, &hasHUDMessages, &isValidMessageMode};
    Deferred<bool, ReminderCheck> ticklevelUpReminder(ticklevelUpReminderFn);
    if (HUDNotificationsModel_lambda_7e4df549_operator_call(&ticklevelUpReminder.fn))
      nsLevelUpMenu::TickLevelUpReminder();
  }
}
}   // namespace ns_HUDNotificationsModel_UpdateHUDModel
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")

// @f4 0x140a65c20  game/interface/hud/HUDNotificationsModel.cpp:367
namespace ns_HUDNotificationsModel_UpdateQuestVignette_QuestAdded {
// src: PC_PDB_2019 0x140a65c20

class BSFixedStringCS
{
public:
    BSFixedStringCS();
    BSFixedStringCS(const BSFixedStringCS& arOther);
    ~BSFixedStringCS();
    BSFixedStringCS& operator=(const BSFixedStringCS& arOther);
    const char* pData;
};

namespace UIUtils
{
    void PlayMenuSound(const char* apSoundName);
}

extern "C" unsigned int uNotificationSyncedXPStartDelayMS_uValue_str;   // display time of a quest notification, in milliseconds
extern "C" unsigned int uLocationTextDisplayTime_uValue_str;
extern "C" float appTimer_fRealTimeDelta;         // frame time

namespace nsHUDTypes
{
    class ObjectiveData
    {
    public:
        char pad00[0x10];
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }
    void Remove(uint32_t auiIndex, uint32_t auiCount);
};

struct TESQuest
{
    char pad00[0xe8];
    BSFixedString cSWFFile;   // +E8
};

namespace nsHUDTypes
{
    struct NotificationInfo
    {
        BSFixedStringCS Title;                          // +00
        BSFixedStringCS Prefix;                         // +08
        BSFixedString strSoundName;                           // +10
        BSTArray<ObjectiveData, BSTArrayHeapAllocator> ObjectivesA;      // +18
        char pad30[0x38 - 0x30];
        TESQuest* pQuest;                   // +38
    };
}

class HUDNotificationDisplayEvent
{
public:
    BSFixedStringCS sTitle;   // +00
    BSFixedStringCS sText;    // +08
};

template <class T>
class BSTOptional
{
public:
    BSTOptional& operator=(const T& arValue)
    {
        if (bHasValue) {
            kValue = arValue;
        }
        else {
            new (&kValue) T(arValue);
            bHasValue = true;
        }
        return *this;
    }
    bool HasValue() const { return bHasValue; }
    T kValue;        // +00
    bool bHasValue;  // +10
};

template <class Event>
class BSTValueEventSource
{
public:
    bool HasValue()
    {
        BSAutoLock<BSSpinLock> kLock(kLock_);
        return kOptional.HasValue();
    }
    __forceinline void SetValue(const Event& arValue)
    {
        BSAutoLock<BSSpinLock> kLock(kLock_);
        kOptional = arValue;
        BroadcastEvent();
    }
    void BroadcastEvent();
    void* pSinks;                  // +00
    BSTOptional<Event> kOptional;  // +08
    BSSpinLock kLock_;             // +20
};

class HUDObjectiveDisplayEvent;

template <>
class BSTValueEventSource<HUDQuestVaultBoySwfName>
{
public:
    void SetValue(const BSFixedString& arValue);
    char pad00[0x20];
};

template <>
class BSTValueEventSource<HUDObjectiveDisplayEvent>
{
public:
    void SetValue(const nsHUDTypes::ObjectiveData& arValue);
    char pad00[0x28];
};


template <class Event>
class BSTValueEventSink
{
public:
    bool HasValueAndValueIs(const bool& arValue) const;
    char pad00[0x18];
};

struct ManualCountdownTimer
{
    void Start(float afDuration)
    {
        IsActive = true;
        TimeRemaining = afDuration;
        CountdownDuration = afDuration;
    }
    float TimeRemaining;   // +00
    float CountdownDuration;    // +04
    bool IsActive;      // +08
};


class HUDNotificationsModel
{
public:
    void UpdateQuestVignette_QuestAdded();
private:
    void UpdateDisplayTimers(unsigned int auiDisplayTime, unsigned int auiCooldownTime);

    char pad00[0x98];
    nsHUDTypes::NotificationInfo* NotificationsA_pBuffer;                           // +98 (NotificationsA)
    char padA0[0xd8 - 0xa0];
    BSTValueEventSource<HUDObjectiveDisplayEvent> CurrentObjective;         // +D8
    BSTValueEventSource<HUDQuestVaultBoySwfName> CurrentQuestVaultBoy;      // +100
    BSTValueEventSource<HUDNotificationDisplayEvent> CurrentNotification;   // +120
    char pad148[0x160 - 0x148];
    BSTValueEventSink<CanDisplayNextHUDObjective> CanShowNextObjective;     // +160
    char pad178[0x1a8 - 0x178];
    ManualCountdownTimer DisplayTimer;                                      // +1A8
    ManualCountdownTimer PostDisplayCooldownTimer;                          // +1B4
    ManualCountdownTimer SyncedEventTimer;                                  // +1C0
};

void HUDNotificationsModel::UpdateQuestVignette_QuestAdded()
{
    if (!CurrentNotification.HasValue()) {
        HUDNotificationDisplayEvent newData;
        newData.sText = NotificationsA_pBuffer[0].Title;
        newData.sTitle = NotificationsA_pBuffer[0].Prefix;
        CurrentNotification.SetValue(newData);
        CurrentQuestVaultBoy.SetValue(NotificationsA_pBuffer[0].pQuest->cSWFFile);
        UIUtils::PlayMenuSound(NotificationsA_pBuffer[0].strSoundName.QString());
        SyncedEventTimer.Start(uNotificationSyncedXPStartDelayMS_uValue_str * 0.001f);
    }
    else if (SyncedEventTimer.IsActive && SyncedEventTimer.TimeRemaining > 0.0f) {
        SyncedEventTimer.TimeRemaining -= appTimer_fRealTimeDelta;
        if (SyncedEventTimer.TimeRemaining < 0.0f)
            SyncedEventTimer.TimeRemaining = 0.0f;
    }
    else if (SyncedEventTimer.IsActive && SyncedEventTimer.TimeRemaining == 0.0f) {
        if (NotificationsA_pBuffer[0].ObjectivesA.size != 0) {
            DisplayTimer.IsActive = false;
            if (CanShowNextObjective.HasValueAndValueIs(true)) {
                CurrentObjective.SetValue(NotificationsA_pBuffer[0].ObjectivesA[0]);
                NotificationsA_pBuffer[0].ObjectivesA.Remove(0, 1);
            }
        }
        else {
            UpdateDisplayTimers(uLocationTextDisplayTime_uValue_str, uLocationTextDisplayTime_uValue_str);
        }
    }
}
}   // namespace ns_HUDNotificationsModel_UpdateQuestVignette_QuestAdded

// @f4 0x140a65ea0  game/interface/hud/HUDNotificationsModel.cpp:402
namespace ns_HUDNotificationsModel_UpdateQuestVignette_QuestFailed {
// src: PC_PDB_2019 0x140a65ea0

class BSFixedStringCS
{
public:
    BSFixedStringCS();
    BSFixedStringCS(const BSFixedStringCS& arOther);
    ~BSFixedStringCS();
    BSFixedStringCS& operator=(const BSFixedStringCS& arOther);
    const char* pData;
};

namespace UIUtils
{
    void PlayMenuSound(const char* apSoundName);
}

extern "C" unsigned int uDelayBetweenLastObjectiveAndQuestCompleteOrFailed_uValue_str;   // display time of a failed quest notification, in milliseconds
extern "C" unsigned int uQuestVignetteDisplayTime_Min_uValue_str;
extern "C" unsigned int uQuestVignetteDisplayTime_Max_uValue_str;
extern "C" float appTimer_fRealTimeDelta;         // frame time

namespace nsHUDTypes
{
    class ObjectiveData
    {
    public:
        char pad00[0x10];
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }
    void Remove(uint32_t auiIndex, uint32_t auiCount);
};

struct TESQuest
{
    char pad00[0xe8];
    BSFixedString cSWFFile;   // +E8
};

namespace nsHUDTypes
{
    struct NotificationInfo
    {
        BSFixedStringCS Title;                          // +00
        BSFixedStringCS Prefix;                         // +08
        BSFixedString strSoundName;                           // +10
        BSTArray<ObjectiveData, BSTArrayHeapAllocator> ObjectivesA;      // +18
        char pad30[0x38 - 0x30];
        TESQuest* pQuest;                   // +38
    };
}

struct HUDNotificationDisplayData
{
    BSFixedStringCS PrefixText;   // +00
    BSFixedStringCS MessageText;    // +08
};


template <class Event>
class BSTValueEventSource;

template <>
class BSTValueEventSource<HUDNotificationDisplayEvent>
{
public:
    bool QHasValue() const;
    void SetValue(HUDNotificationDisplayData& arValue);
    char pad00[0x28];
};

class HUDObjectiveDisplayEvent;

template <>
class BSTValueEventSource<HUDQuestVaultBoySwfName>
{
public:
    void SetValue(const BSFixedString& arValue);
    char pad00[0x20];
};

template <>
class BSTValueEventSource<HUDObjectiveDisplayEvent>
{
public:
    void SetValue(const nsHUDTypes::ObjectiveData& arValue);
    char pad00[0x28];
};


template <class Event>
class BSTValueEventSink
{
public:
    bool HasValueAndValueIs(const bool& arValue)
    {
        BSAutoLock<BSSpinLock> kLock(DataLock);
        bool bResult = false;
        if (EventDataStruct_OptionalValue_hasValue)
            bResult = EventDataStruct_OptionalValue_AlignedBuffer == arValue;
        return bResult;
    }
    char pad00[8];
    bool EventDataStruct_OptionalValue_AlignedBuffer;         // +08
    bool EventDataStruct_OptionalValue_hasValue;      // +09
    char pad0a[2];
    BSSpinLock DataLock;   // +0C
    char pad14[4];
};

struct ManualCountdownTimer
{
    void Start(float afDuration)
    {
        IsActive = true;
        TimeRemaining = afDuration;
        CountdownDuration = afDuration;
    }
    bool IsCounting() const { return IsActive && TimeRemaining > 0.0f; }
    bool IsDone() const { return IsActive && TimeRemaining == 0.0f; }
    void Tick(float afDelta)
    {
        TimeRemaining -= afDelta;
        if (TimeRemaining < 0.0f)
            TimeRemaining = 0.0f;
    }
    float TimeRemaining;   // +00
    float CountdownDuration;    // +04
    bool IsActive;      // +08
};


class HUDNotificationsModel
{
public:
    void UpdateQuestVignette_QuestFailed();
private:
    void UpdateDisplayTimers(unsigned int auiDisplayTime, unsigned int auiCooldownTime);

    char pad00[0x98];
    nsHUDTypes::NotificationInfo* NotificationsA_pBuffer;                           // +98 (NotificationsA)
    char padA0[0xd8 - 0xa0];
    BSTValueEventSource<HUDObjectiveDisplayEvent> CurrentObjective;         // +D8
    BSTValueEventSource<HUDQuestVaultBoySwfName> CurrentQuestVaultBoy;      // +100
    BSTValueEventSource<HUDNotificationDisplayEvent> CurrentNotification;   // +120
    char pad148[0x160 - 0x148];
    BSTValueEventSink<CanDisplayNextHUDObjective> CanShowNextObjective;     // +160
    char pad178[0x1a8 - 0x178];
    ManualCountdownTimer DisplayTimer;                                      // +1A8
    ManualCountdownTimer PostDisplayCooldownTimer;                          // +1B4
    ManualCountdownTimer SyncedEventTimer;                                  // +1C0
};

void HUDNotificationsModel::UpdateQuestVignette_QuestFailed()
{
    if (NotificationsA_pBuffer[0].ObjectivesA.size != 0) {
        DisplayTimer.IsActive = false;
        SyncedEventTimer.IsActive = false;
        if (CanShowNextObjective.HasValueAndValueIs(true)) {
            CurrentObjective.SetValue(NotificationsA_pBuffer[0].ObjectivesA[0]);
            NotificationsA_pBuffer[0].ObjectivesA.Remove(0, 1);
        }
        if (NotificationsA_pBuffer[0].ObjectivesA.size == 0)
            SyncedEventTimer.Start(uDelayBetweenLastObjectiveAndQuestCompleteOrFailed_uValue_str * 0.001f);
    }
    else if (!SyncedEventTimer.IsActive) {
        SyncedEventTimer.TimeRemaining = 0.0f;
        SyncedEventTimer.IsActive = true;
    }
    else if (SyncedEventTimer.IsCounting()) {
        SyncedEventTimer.Tick(appTimer_fRealTimeDelta);
    }
    else if (SyncedEventTimer.IsDone()) {
        if (!CurrentNotification.QHasValue()) {
            HUDNotificationDisplayData newData;
            newData.MessageText = NotificationsA_pBuffer[0].Title;
            newData.PrefixText = NotificationsA_pBuffer[0].Prefix;
            CurrentNotification.SetValue(newData);
            CurrentQuestVaultBoy.SetValue(NotificationsA_pBuffer[0].pQuest->cSWFFile);
            UIUtils::PlayMenuSound(NotificationsA_pBuffer[0].strSoundName.QString());
        }
        else {
            UpdateDisplayTimers(uQuestVignetteDisplayTime_Min_uValue_str, uQuestVignetteDisplayTime_Max_uValue_str);
        }
    }
}
}   // namespace ns_HUDNotificationsModel_UpdateQuestVignette_QuestFailed
