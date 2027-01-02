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

enum UI_MESSAGE_TYPE { UIMT_SHOW = 1 };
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
    enum FAVORITE_SLOT { FS_LEFT_1 = 2, FS_RIGHT_1 = 3, FS_UP_1 = 8, FS_DOWN_1 = 9, FS_COUNT = 12 };
    FAVORITE_SLOT GetQuickkeyIndexFromString(const BSFixedString& userEvent);
};

// src: PC_PDB_2019 0x14126f930
void FavoritesManager::HandleEvent(const ButtonEvent* apEvent)
{
    if (apEvent->IsUp()) {
        if (GetQuickkeyIndexFromString(apEvent->QUserEvent()) != FS_COUNT) {
            if (!UseQuickkeyItem(GetQuickkeyIndexFromString(apEvent->QUserEvent())))
                UIUtils::PlayMenuSound("UIMenuCancel");
        } else {
            FAVORITE_SLOT queuedQuickkey = FS_COUNT;
            if (apEvent->QUserEvent() == UserEvents::QQuickkeyUp())
                queuedQuickkey = FS_UP_1;
            else if (apEvent->QUserEvent() == UserEvents::QQuickkeyDown())
                queuedQuickkey = FS_DOWN_1;
            else if (apEvent->QUserEvent() == UserEvents::QQuickkeyLeft())
                queuedQuickkey = FS_LEFT_1;
            else if (apEvent->QUserEvent() == UserEvents::QQuickkeyRight())
                queuedQuickkey = FS_RIGHT_1;
            BSUIMessageData::SendUIMessage(InterfaceStrings::QFavoritesMenu(), UIMT_SHOW, queuedQuickkey);
        }
    }
    apEvent->SetHandled();
}
