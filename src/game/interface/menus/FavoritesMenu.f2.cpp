// Functions of game/interface/menus/FavoritesMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x14126f930  game/interface/menus/FavoritesMenu.cpp:113
class BSFixedString {
public:
    bool operator==(const BSFixedString& other) const { return pData == other.pData; }

private:
    const char* pData;
};

class InputEvent {
public:
    virtual ~InputEvent();
    virtual bool HasIDCode() const;
    virtual const BSFixedString& QUserEvent() const;

    enum HandledState { kHandled = 2 };
    void SetHandled() const { handled = kHandled; }

private:
    unsigned char eventState[0x1c];
    mutable HandledState handled;
};

class IDInputEvent : public InputEvent {
    BSFixedString userEvent;
    unsigned idCode;
    unsigned char idState[4];
};

class ButtonEvent : public IDInputEvent {
public:
    bool IsUp() const { return 0.0f == fValue && 0.0f <= fHeldDownSecs; }

private:
    float fValue;
    float fHeldDownSecs;
};

namespace UserEvents {
const BSFixedString& QQuickkeyUp();
const BSFixedString& QQuickkeyDown();
const BSFixedString& QQuickkeyLeft();
const BSFixedString& QQuickkeyRight();
}
namespace InterfaceStrings { const BSFixedString& QFavoritesMenu(); }
namespace UIUtils { void PlayMenuSound(const char* sound); }

enum UI_MESSAGE_TYPE { kShow = 1 };
class BSUIMessageData {
public:
    static void SendUIMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type, unsigned data);
};

class BSInputEventReceiver {
public:
    virtual void PerformInputProcessing(const InputEvent* queueHead) = 0;

private:
    unsigned currInputTimeCount;
};

class BSInputEventUser {
public:
    virtual ~BSInputEventUser();
    virtual void HandleEvent(const ButtonEvent* event);

private:
    bool inputEventHandlingEnabled;
};
class BSInputEventSingleUser : public BSInputEventReceiver, public BSInputEventUser {};

class FavoritesManager : public BSInputEventSingleUser {
public:
    void HandleEvent(const ButtonEvent* event) override;
    bool UseQuickkeyItem(int index);

private:
    enum FAVORITE_SLOT { kLeft = 2, kRight = 3, kUp = 8, kDown = 9, kInvalidSlot = 12 };
    FAVORITE_SLOT GetQuickkeyIndexFromString(const BSFixedString& userEvent);
};

// src: PC_PDB_2019 0x14126f930
void FavoritesManager::HandleEvent(const ButtonEvent* apEvent)
{
    if (apEvent->IsUp()) {
        if (GetQuickkeyIndexFromString(apEvent->QUserEvent()) != kInvalidSlot) {
            if (!UseQuickkeyItem(GetQuickkeyIndexFromString(apEvent->QUserEvent())))
                UIUtils::PlayMenuSound("UIMenuCancel");
        } else {
            FAVORITE_SLOT queuedQuickkey = kInvalidSlot;
            if (apEvent->QUserEvent() == UserEvents::QQuickkeyUp())
                queuedQuickkey = kUp;
            else if (apEvent->QUserEvent() == UserEvents::QQuickkeyDown())
                queuedQuickkey = kDown;
            else if (apEvent->QUserEvent() == UserEvents::QQuickkeyLeft())
                queuedQuickkey = kLeft;
            else if (apEvent->QUserEvent() == UserEvents::QQuickkeyRight())
                queuedQuickkey = kRight;
            BSUIMessageData::SendUIMessage(InterfaceStrings::QFavoritesMenu(), kShow, queuedQuickkey);
        }
    }
    apEvent->SetHandled();
}
