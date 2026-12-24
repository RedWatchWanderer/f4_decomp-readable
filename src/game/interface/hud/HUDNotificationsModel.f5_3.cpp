// Functions of game/interface/hud/HUDNotificationsModel in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "BSTArray_inst.h"
#include <functional>
#include <new>
#include <utility>

// @f4 0x140a65430
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_HUDNotificationsModel_UpdateHUDModel {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

namespace nsHUDTypes { struct NotificationInfo; }

struct OptionalString {
  __declspec(align(8)) char storage[8];
  bool valid;
  OptionalString() : valid(false) {}
  BSFixedString &value() { return *reinterpret_cast<BSFixedString *>(storage); }
  void Set(BSFixedString &&s) {
    if (valid)
      value() = std::move(s);
    else {
      new (storage) BSFixedString(std::move(s));
      valid = true;
    }
  }
  ~OptionalString() {
    if (valid) {
      value().~BSFixedString();
      valid = false;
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
  Flag *tutorialMode, *vaultBoy, *questMode, *vignette, *messageMode, *messages;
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
  OptionalString result;
  OptionalString *message;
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
extern bool lambda_00dd95b4_operator_call(TutorialCheck *), lambda_3d999aff_operator_call(NotificationCheck *),
    lambda_7e4df549_operator_call(ReminderCheck *);
class BSInputEventReceiver {};
class BSInputEventQueue {
public:
  void StartInputProcessing(BSInputEventReceiver &);
};
class HelpMessageManager : public BSInputEventReceiver {};
extern HelpMessageManager *BSTSingletonSDMBase_pinstanceS_78;
extern BSInputEventQueue *BSTSingletonSDMBase_pinstanceS_120;
extern float appTimer_fRealTimeDelta;
// The queue takes the manager at its base address. The manager fills an
// optional string by reference.
extern void HelpMessageManager_UpdateHelpMessages(HelpMessageManager *, OptionalString &);
// Both calls receive the tutorial event source as their first argument.
extern bool BSTValueEventSource_HUDTutorialTextEvent_SetValueIfDifferent(void *, const BSFixedString &);
extern void BSTValueEventSource_HUDTutorialTextEvent_ClearValue(void *);

// The broadcast takes the source object alone.
extern void BSTValueEventSource_ShowingExperienceEvent_BroadcastEvent(void *);
namespace nsLevelUpMenu {
void TickLevelUpReminder();
}
struct StringSource {
  void *source;
  struct {
    const char *text;
    bool valid;
  } optional;
  BSSpinLock lock;
};
struct OptionalBool {
  bool value, hasValue;
  bool operator==(bool other) const { return hasValue && value == other; }
  bool Update(bool v) {
    const bool changed = !(*this == v);
    if (changed)
      *this = v;
    return changed;
  }
  void operator=(bool other) {
    if (hasValue)
      value = other;
    else {
      new (&value) bool(other);
      hasValue = true;
    }
  }
};
struct BoolSource {
  void *source;
  OptionalBool optional;
  BSSpinLock lock;
  __forceinline bool SetValueIfDifferent(const bool &v) {
    BSAutoLock<BSSpinLock> guard(lock);
    const bool changed = optional.Update(v);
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
    void *modeStorage;
    unsigned modeData[5];
    bool bCanBeVisible;
  };
  char eventSinks[24];
  HUDModes QuestUpdateModes, ExperienceMeterModes, TutorialTextModes,
      MessagesModes;
  BSTArray<nsHUDTypes::NotificationInfo, BSTArrayHeapAllocator> NotificationsA;
  BSSpinLock NotificationsArrayLock;
  StringSource TutorialText;
  char CurrentObjective[40];
  StringSource CurrentQuestVaultBoy;
  char CurrentNotification[40];
  BoolSource ShowingExperience;
  char CanShowNextObjective[24], HasHUDMessages[24],
      ShowingFeaturedItemVaultBoy[24];
  struct ManualCountdownTimer {
    float remaining, original;
    bool active;
    void Update() {
      remaining -= appTimer_fRealTimeDelta;
      if (remaining < 0)
        remaining = 0;
    }
    bool Done() const { return active && remaining == 0; }
  } DisplayTimer, PostDisplayCooldownTimer;

public:
  void UpdateHUDModel();
};
// src: PC_PDB_2019 0x140a65430
void HUDNotificationsModel::UpdateHUDModel() {
  BSAutoLock<BSSpinLock> guard(NotificationsArrayLock);
  if (QuestUpdateModes.bCanBeVisible && PostDisplayCooldownTimer.active) {
    PostDisplayCooldownTimer.Update();
    if (PostDisplayCooldownTimer.Done())
      PostDisplayCooldownTimer.active = false;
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

  OptionalString nextHelpMessage;
  if (lambda_00dd95b4_operator_call(&canShowTutorialText.fn)) {
    BSTSingletonSDMBase_pinstanceS_120->StartInputProcessing(*BSTSingletonSDMBase_pinstanceS_78);
    HelpMessageManager_UpdateHelpMessages(BSTSingletonSDMBase_pinstanceS_78, nextHelpMessage);
  }

  CachedTutorial text;
  text.message = &nextHelpMessage;
  OptionalString &nextTutorialText = text.result;
  if (text.message->valid) {
    {
      BSFixedString message(text.message->value());
      nextTutorialText.Set(std::move(message));
    }
    BSTValueEventSource_HUDTutorialTextEvent_SetValueIfDifferent(&TutorialText, nextTutorialText.value());
  } else {
    bool valid;
    {
      BSAutoLock<BSSpinLock> lock(TutorialText.lock);
      valid = TutorialText.optional.valid;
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
    if (lambda_3d999aff_operator_call(&canShowNotification.fn))
      UpdateNotificationVignette();
  }
  UpdateExperienceMeter();
  ShowingExperience.SetValueIfDifferent(IsShowingXP());
  {
    ReminderCheck ticklevelUpReminderFn = {
        this, &showingTutorial, &hasHUDMessages, &isValidMessageMode};
    Deferred<bool, ReminderCheck> ticklevelUpReminder(ticklevelUpReminderFn);
    if (lambda_7e4df549_operator_call(&ticklevelUpReminder.fn))
      nsLevelUpMenu::TickLevelUpReminder();
  }
}
}   // namespace ns_HUDNotificationsModel_UpdateHUDModel
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
