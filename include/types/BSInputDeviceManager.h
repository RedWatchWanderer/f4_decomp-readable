// BSInputDeviceManager: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTSingletonSDM.h"

class BSFixedStringCS;
class BSInputDevice;
class BSVirtualKeyboardDevice;

class BSInputDeviceManager : public BSTSingletonSDM<BSInputDeviceManager,BSTSingletonSDMOpStaticBuffer>
{
public:
    void PollInputDevices(float);
    bool GetButtonNameFromID(int, int, BSFixedStringCS &) const;
    unsigned int GetButtonIDFromName(int, const BSFixedStringCS &) const;
    bool GetKeyCodeFromID(int, int, unsigned int &) const;
    bool QUsingGamepad() const;
    bool IsGamepadConnected() const;
    BSVirtualKeyboardDevice *QVkeyboard();
    void ProcessGamepadEnabledChange();
    void SetInputDeviceLightState(const int, const bool);

    BSInputDevice *pDevicesA[5];   // 0x8
    bool bDeviceLightStatesA[3];   // 0x30
    bool bQueuedGamepadEnableValue;   // 0x33
    bool bValueQueued;   // 0x34
    bool bPollingEnabled;   // 0x35
};   // 0x38
