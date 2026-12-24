// Functions of game/interface/hud/HUDNotificationsModel in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <cstdint>
#include <xmmintrin.h>
#include <stdint.h>

// @f4 0x140a658d0
namespace ns_HUDNotificationsModel_ProcessEvent_HUDNotificationsModel {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct Vec4 {
    __m128 m;
};

extern "C" {
    void* __fastcall BSTObjectArena_ExperienceModelData_BSTObjectArenaHeapAlloc_32_Reserve(void* p);
    void __fastcall ExperienceModelData_ctor(void* p, __m128* v);
}

struct Obj {
    uint8_t unk0[0x1d0];
    uint8_t m_1d0[0x38];
    BSSpinLock m_208;

    uint32_t target(const float* v);
};

uint32_t Obj::target(const float* v) {
    LockGuard guard(&m_208);
    __m128 tmp = _mm_loadu_ps(v);
    void* p = BSTObjectArena_ExperienceModelData_BSTObjectArenaHeapAlloc_32_Reserve(m_1d0);
    if (p) {
        ExperienceModelData_ctor(p, &tmp);
    }
    return 0;
}
}   // namespace ns_HUDNotificationsModel_ProcessEvent_HUDNotificationsModel

// @f4 0x140a65970
namespace ns_HUDNotificationsModel_ProcessEvent_HUDModeEvent_BSTEventSource_HUDModeEvent {
extern "C" void HUDModes_OnHUDModesChanged(void* self, void* arg);

struct Cls {
    uint8_t unk00[0x28];
    uint8_t field28[0x20];
    uint8_t field48[0x20];
    uint8_t field68[0x20];
};

extern "C" uint32_t HUDNotificationsModel_ProcessEvent(Cls* self, void** arg)
{
    void* value = *arg;
    HUDModes_OnHUDModesChanged(self->field28, value);
    value = *arg;
    HUDModes_OnHUDModesChanged(self->field68, value);
    value = *arg;
    HUDModes_OnHUDModesChanged(reinterpret_cast<uint8_t*>(self) + 8, value);
    value = *arg;
    HUDModes_OnHUDModesChanged(self->field48, value);
    return 0;
}
}   // namespace ns_HUDNotificationsModel_ProcessEvent_HUDModeEvent_BSTEventSource_HUDModeEvent

// @f4 0x140a659d0
namespace ns_HUDNotificationsModel_UpdateNotificationVignette {
extern "C" void BSFixedString_ctor_BSFixedString(void* self, const void* other);
extern "C" void BSFixedString_dtor(void* self);
extern "C" bool nsHUDNotifications_IsObjectiveNotification(void* self);
extern "C" bool nsHUDNotifications_IsQuestNotification(void* self);
extern "C" bool nsHUDNotifications_IsLocationDiscoveredNotification(void* self);
extern "C" void HUDNotificationsModel_UpdateObjectivesVignette(void* self);
extern "C" void HUDNotificationsModel_UpdateQuestVignette(void* self);
extern "C" void HUDNotificationsModel_UpdateLocationVignette(void* self);
extern "C" uint64_t appTimer_uiLastTime;

struct Cls {
    uint8_t unk00[0x98];
    uint8_t* unk98;
};

struct Sub {
    uint8_t unk00[0x30];
    uint8_t unk30[0x18];
    uint64_t unk48;
    uint8_t unk50;
};

extern "C" void HUDNotificationsModel_UpdateNotificationVignette(Cls* self)
{
    uint8_t buf[8];
    BSFixedString_ctor_BSFixedString(buf, self->unk98 + 0x30);
    Sub* sub = reinterpret_cast<Sub*>(self->unk98);
    bool bl;
    if (sub->unk50 != 0 && appTimer_uiLastTime >= sub->unk48) {
        bl = true;
    } else {
        bl = false;
    }
    if (nsHUDNotifications_IsObjectiveNotification(buf)) {
        if (bl) {
            HUDNotificationsModel_UpdateObjectivesVignette(self);
        }
    } else if (nsHUDNotifications_IsQuestNotification(buf)) {
        if (bl) {
            HUDNotificationsModel_UpdateQuestVignette(self);
        }
    } else if (nsHUDNotifications_IsLocationDiscoveredNotification(buf)) {
        if (bl) {
            HUDNotificationsModel_UpdateLocationVignette(self);
        }
    }
    BSFixedString_dtor(buf);
}
}   // namespace ns_HUDNotificationsModel_UpdateNotificationVignette

// @f4 0x140a65a80
namespace ns_HUDNotificationsModel_UpdateObjectivesVignette {
namespace nsHUDTypes {
struct ObjectiveData;
}
class HUDObjectiveDisplayEvent;

template <class T>
struct BSTValueEventSource {
    void* slot000;
    void* slot008;
    void* slot010;
    void* slot018;
    void* slot020;
    void* slot028;
    void* slot030;
    void* slot038;
    void* slot040;
    void* slot048;
    void* slot050;
    void* slot058;
    void* slot060;
    void* slot068;
    void* slot070;
    void* slot078;
    void* slot080;
    void* slot088;
    void SetValue(nsHUDTypes::ObjectiveData& value);
};

struct ObjectiveHolder {
    void* unk000;
    void* unk008;
    void* unk010;
    nsHUDTypes::ObjectiveData* data;
    void* unk020;
    uint32_t state;
    uint32_t unk02C;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* list;
};

struct LockGuard {
    BSSpinLock* lock;
    LockGuard(BSSpinLock* l) : lock(l) { lock->Lock(0); }
    void Release() { if (lock) lock->Unlock(); }
};

void BSTArray_nsHUDTypes_ObjectiveData_BSTArrayHeapAllocator_Remove(void* slot, int a, int b);
bool nsHUDNotifications_IsObjectiveNotification(void* p);
void BSTArray_nsHUDTypes_NotificationInfo_BSTArrayHeapAllocator_Remove(void* slot, int a, int b);
void HUDNotificationsModel_UpdateDisplayTimers(void* self, uint32_t a, uint32_t b);
extern uint32_t uObjectiveVignetteDisplayTime_Min_uValue_str;
extern uint32_t uObjectiveVignetteDisplayTime_Max_uValue_str;

struct ObjectiveDisplay_HUDNotificationsModel_UpdateObjectivesVignette {
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    ObjectiveHolder* holder;
    void* unkA0;
    uint32_t count;
    uint32_t unkAC;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    BSTValueEventSource<HUDObjectiveDisplayEvent> events;
    uint8_t flagA;
    uint8_t flagB;
    uint16_t unk16A;
    BSSpinLock lock;
    uint32_t unk174;
    uint32_t unk178;
    uint32_t unk17C;
    uint32_t unk180;
    uint32_t unk184;
    uint32_t unk188;
    uint32_t unk18C;
    uint32_t unk190;
    uint32_t unk194;
    uint32_t unk198;
    uint32_t unk19C;
    uint32_t unk1A0;
    uint32_t unk1A4;
    uint32_t unk1A8;
    uint32_t unk1AC;
    uint8_t dirty;
};

void HUDNotificationsModel_UpdateObjectivesVignette(ObjectiveDisplay_HUDNotificationsModel_UpdateObjectivesVignette* self)
{
    if (self->holder->state != 0) {
        LockGuard guard(&self->lock);
        bool pending = false;
        if (self->flagB != 0)
            pending = self->flagA == 1;
        guard.Release();
        if (pending) {
            self->events.SetValue(*self->holder->data);
            BSTArray_nsHUDTypes_ObjectiveData_BSTArrayHeapAllocator_Remove(&self->holder->data, 0, 1);
            self->dirty = 0;
        }
    }
    if (self->holder->state == 0) {
        if (self->count > 1 && nsHUDNotifications_IsObjectiveNotification(&self->holder->list)) {
            BSTArray_nsHUDTypes_NotificationInfo_BSTArrayHeapAllocator_Remove(&self->holder, 0, 1);
            return;
        }
        HUDNotificationsModel_UpdateDisplayTimers(self, uObjectiveVignetteDisplayTime_Min_uValue_str, uObjectiveVignetteDisplayTime_Max_uValue_str);
    }
}
}   // namespace ns_HUDNotificationsModel_UpdateObjectivesVignette

// @f4 0x140a65b90
namespace ns_HUDNotificationsModel_UpdateQuestVignette {
uint64_t BSFixedString_ctor_BSFixedString(uint64_t, uint64_t);
uint64_t BSFixedString_dtor(uint64_t);
uint64_t HUDNotificationsModel_UpdateQuestVignette_QuestFailed(uint64_t);
uint64_t HUDNotificationsModel_UpdateQuestVignette_QuestCompleted(uint64_t);
uint64_t HUDNotificationsModel_UpdateQuestVignette_QuestAdded(uint64_t);

extern uint64_t HUDCRC32_HDT_QUEST_ADDED;
extern uint64_t HUDCRC32_HDT_QUEST_COMPLETED;
extern uint64_t HUDCRC32_HDT_QUEST_FAILED;

uint64_t HUDNotificationsModel_UpdateQuestVignette(uint64_t arg1)
{
    uint64_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x98);
    BSFixedString_ctor_BSFixedString(reinterpret_cast<uintptr_t>(&outputValue1), (value1 + 0x30));
    const uint64_t value3 = outputValue1;
    const uint64_t value4 = HUDCRC32_HDT_QUEST_ADDED;
    if (!(value3 != value4)) {
        const uint64_t callResult2 = HUDNotificationsModel_UpdateQuestVignette_QuestAdded(arg1);
        const uint64_t callResult3 = BSFixedString_dtor(reinterpret_cast<uintptr_t>(&outputValue1));
        return callResult3;
    }
    const uint64_t value5 = HUDCRC32_HDT_QUEST_COMPLETED;
    if (!(value3 != value5)) {
        const uint64_t callResult2 = HUDNotificationsModel_UpdateQuestVignette_QuestCompleted(arg1);
        const uint64_t callResult3 = BSFixedString_dtor(reinterpret_cast<uintptr_t>(&outputValue1));
        return callResult3;
    }
    const uint64_t value6 = HUDCRC32_HDT_QUEST_FAILED;
    if (!(value3 != value6)) {
        const uint64_t callResult2 = HUDNotificationsModel_UpdateQuestVignette_QuestFailed(arg1);
        const uint64_t callResult3 = BSFixedString_dtor(reinterpret_cast<uintptr_t>(&outputValue1));
        return callResult3;
    }
    const uint64_t callResult2 = BSFixedString_dtor(reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult2;
}
}   // namespace ns_HUDNotificationsModel_UpdateQuestVignette
