// Functions of game/interface/menus/PromptMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <cstdint>

// @f4 0x140ba90c0
namespace ns_PromptMenu_AdvanceMovie {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct Sub {
    virtual void v0();
    virtual void v8();
    virtual bool v10();
};

extern "C" {
    void __fastcall PromptMenu_UpdateVisibility(void* self);
    void __fastcall IMenu_AdvanceMovie(void* self, float dt, uint64_t flags);
    void* __fastcall InterfaceStrings_QPromptMenu();
    void __fastcall UIMessageQueue_AddMessage(void* q, void* msg, uint32_t type);
    extern float appTimer_fRealTimeDelta;
    extern void* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
}

struct PromptMenu {
    uint8_t unk0[0x61];
    uint8_t bMenuCanBeVisible;
    uint8_t unk1[0x9e];
    Sub* spRequestObj_pPtr;
    float DisplayTimer_TimeRemaining;
    uint8_t unk2[4];
    uint8_t DisplayTimer_IsActive;
    uint8_t unk3[0x27];
    uint8_t SaveLoadMessage_EventDataStruct_EventReceived;
    uint8_t unk4[7];
    BSSpinLock m_140;

    void AdvanceMovie(float dt, uint64_t flags);
};

// src: PC_PDB_2019 0x140ba90c0
void PromptMenu::AdvanceMovie(float dt, uint64_t flags) {
    uint8_t changed;
    {
        LockGuard guard(&m_140);
        changed = SaveLoadMessage_EventDataStruct_EventReceived;
        SaveLoadMessage_EventDataStruct_EventReceived = 0;
    }
    if (changed) {
        PromptMenu_UpdateVisibility(this);
    }
    IMenu_AdvanceMovie(this, dt, flags);
    if (bMenuCanBeVisible) {
        DisplayTimer_TimeRemaining -= appTimer_fRealTimeDelta;
        if (DisplayTimer_TimeRemaining < 0.0f) {
            DisplayTimer_TimeRemaining = 0.0f;
        }
        if (!spRequestObj_pPtr->v10() || (DisplayTimer_IsActive && DisplayTimer_TimeRemaining == 0.0f)) {
            DisplayTimer_IsActive = 0;
            void* q = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
            UIMessageQueue_AddMessage(q, InterfaceStrings_QPromptMenu(), 3);
        }
    }
}
}   // namespace ns_PromptMenu_AdvanceMovie

// @f4 0x140ba9360
namespace ns_PromptMenu_HandleEvent {
class BSFixedString;

// src: modding community (UIMessageQueue; UIMessageQueue_AddMessage is AddMessage)
class UIMessageQueue {
public:
    void UIMessageQueue_AddMessage(const BSFixedString& menu, uint32_t type);
};

extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;  // the UI message queue (modding community: UIMessageQueue::GetSingleton)

// src: modding community (ButtonEvent: the value at +0x38, the held time at +0x3C; +0x24 marks it handled)
struct PromptButtonEvent {
    uint8_t unk00[0x24];
    uint32_t handled;   // 24
    uint8_t unk28[0x10];
    float value;        // 38
    float heldDown;     // 3C
};

// src: reasoned layout from this function: the prompt's callback (slot 1 answers it; +0x24 waits for a release)
class PromptCallback {
public:
    virtual void v00();
    virtual void v01();

    uint8_t unk08[0x1c];
    bool onRelease;   // 24
};

// src: RTTI (.?AVPromptMenu@@); fields from this function
struct PromptMenuView {
    uint8_t unk00[0x51];
    bool active;               // 51
    uint8_t unk52[0x9e];
    PromptCallback* callback;  // F0
};

extern float fPrompt_HoldDownSecs_uValue_str;            // the hold time a press needs
const BSFixedString& InterfaceStrings_QPromptMenu();  // the prompt menu's name

// src: RTTI (slot 8 of PromptMenu's vtable); the function's name is not known. When active, answers the prompt on a
// long enough press (or on the release, by the callback's +0x24), hides the menu (message 3) and marks the event
// handled.
void PromptMenu_HandleEvent(PromptMenuView* menu, PromptButtonEvent* event)
{
    if (!menu->active) {
        return;
    }
    PromptCallback* callback = menu->callback;
    if (callback->onRelease) {
        if (event->value == 0.0f || fPrompt_HoldDownSecs_uValue_str > event->heldDown) {
            return;
        }
    } else if (event->value != 0.0f || 0.0f > event->heldDown) {
        return;
    }
    callback->v01();
    UIMessageQueue* queue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
    queue->UIMessageQueue_AddMessage(InterfaceStrings_QPromptMenu(), 3);
    event->handled = 2;
}
}   // namespace ns_PromptMenu_HandleEvent
