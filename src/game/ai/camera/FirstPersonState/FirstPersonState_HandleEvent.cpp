#include "f4_common.h"

// src: PC_PDB_2019 0x141243ea0 -- FirstPersonState::HandleEvent
// Virtual slot 8. Decorated target: ?HandleEvent@FirstPersonState@@UEAAXPEBVButtonEvent@@@Z

inline void* operator new(size_t, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}
extern "C" int atexit(void (*)());

class BSFixedString
{
public:
    BSFixedString(char const* text) throw();
    BSFixedString(BSFixedString const& other) throw();
    ~BSFixedString() throw();

    void* unk00;
};

class ButtonEvent
{
public:
    virtual void unk00();
    virtual void unk01();
    virtual BSFixedString const* getName() const;

    uint8_t unk08[0x1c];
    mutable uint32_t result;
    uint8_t unk28[0x10];
    float fValue;
    float fHeldDownSecs;
};

class PlayerCamera
{
public:
    void Force3rdPerson();
    void Set3rdPerson();
    void SetDialogueCameraAllow1stP(bool allow);
};

class FirstPersonState
{
public:
    virtual void HandleEvent(ButtonEvent const* event) throw();

protected:
    void Set3rdPersonSittingValues();

public:
    uint8_t unk00[0x10];
    PlayerCamera* camera;
    uint8_t unk20[0x63];
    bool povFlag;
};

extern int UserEvents_QZoomOut_local_static_guard;
extern BSFixedString UserEvents_QZoomOut_ZoomOutStr;
extern char string_650[];
extern void atexit_UserEvents_QZoomOut_ZoomOutStr();
extern int UserEvents_QTogglePOV_local_static_guard;
extern BSFixedString UserEvents_QTogglePOV_TogglePOVStr;
extern char string_511[];
extern void atexit_UserEvents_QTogglePOV_TogglePOVStr();

class TutorialEvent
{
public:
    TutorialEvent(BSFixedString const& eventName) throw() : name(eventName), unk08(0) {}

    BSFixedString name;
    uint64_t unk08;
};

template <class T>
class BSTEventSource
{
public:
    void Notify(T const& event);
};

class PlayerControls
{
public:
    uint8_t unk00[0x8b];
    bool unk8b;
};

class PipboyManager
{
public:
    uint8_t unk00[0x1a8];
    uint32_t unk1a8;
    uint8_t unk1ac[0x1a];
    bool unk1c6;
    bool unk1c7;
};

class UI
{
public:
    bool GetMenuOpen(BSFixedString const& name);

    uint8_t unk00[0x120];
    BSTEventSource<TutorialEvent> tutorialSource;
};

namespace InterfaceStrings {
    BSFixedString const& QScopeMenu();
}

extern UI* BSTSingletonSDMBase_pinstanceS_26;
extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_6;
extern PlayerControls* BSTSingletonSDMBase_pinstanceS_85;
extern PipboyManager* BSTSingletonSDMBase_pinstanceS_76;
extern char string_997[];
extern float fTogglePOVDelay_uValue_str;
extern float f1st3rdSwitchDelay_G_uValue_str;

__forceinline static void NotifyThirdPerson(BSFixedString const& name)
{
    TutorialEvent event(name);
    BSTSingletonSDMBase_pinstanceS_26->tutorialSource.Notify(event);
}

// src: PC_PDB_2019 0x141243ea0
void FirstPersonState::HandleEvent(ButtonEvent const* event) throw()
{
    if (0.0f != event->fValue && 0.0f == event->fHeldDownSecs)
    {
        if (!(UserEvents_QZoomOut_local_static_guard & 1))
        {
            UserEvents_QZoomOut_local_static_guard |= 1;
            new (&UserEvents_QZoomOut_ZoomOutStr) BSFixedString(string_650);
            atexit(&atexit_UserEvents_QZoomOut_ZoomOutStr);
        }
        if (event->getName()->unk00 == UserEvents_QZoomOut_ZoomOutStr.unk00)
        {
            camera->Force3rdPerson();
            Set3rdPersonSittingValues();
            NotifyThirdPerson(BSFixedString(string_997));
            goto done;
        }
    }

    if (!(UserEvents_QTogglePOV_local_static_guard & 1))
    {
        UserEvents_QTogglePOV_local_static_guard |= 1;
        new (&UserEvents_QTogglePOV_TogglePOVStr) BSFixedString(string_511);
        atexit(&atexit_UserEvents_QTogglePOV_TogglePOVStr);
    }
    if (event->getName()->unk00 != UserEvents_QTogglePOV_TogglePOVStr.unk00)
        goto done;

    if (!BSTSingletonSDMBase_pinstanceS_85->unk8b)
        goto done;

    if ((0.0f != event->fValue && 0.0f == event->fHeldDownSecs) || !povFlag)
        povFlag = true;
    if (!povFlag)
        goto checkFlag;

    UI* ui = BSTSingletonSDMBase_pinstanceS_26;
    if (ui->GetMenuOpen(InterfaceStrings::QScopeMenu()))
        goto checkFlag;

    if (BSTSingletonSDMBase_pinstanceS_76->unk1c6 || BSTSingletonSDMBase_pinstanceS_76->unk1c7 || BSTSingletonSDMBase_pinstanceS_76->unk1a8 != 0)
        goto checkFlag;

    if (0.0f == event->fValue && fTogglePOVDelay_uValue_str <= event->fHeldDownSecs)
    {
        BSTSingletonSDMBase_pinstanceS_6->SetDialogueCameraAllow1stP(true);
        camera->Set3rdPerson();
    }
    else if (0.0f != event->fValue && f1st3rdSwitchDelay_G_uValue_str <= event->fHeldDownSecs)
    {
        camera->Force3rdPerson();
    }
    else
    {
        goto checkFlag;
    }

    Set3rdPersonSittingValues();
    NotifyThirdPerson(BSFixedString(string_997));

checkFlag:
    if (0.0f == event->fValue && 0.0f <= event->fHeldDownSecs)
        povFlag = false;

done:
    event->result = 2;
}
