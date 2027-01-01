// Functions of bsdevices/pc/BSPCOrbisGamePadDevice in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "types/ThumbstickDirectionHandler.h"
#include "types/BSInputEventQueue.h"
#include "enums/DIRECTION_VAL.h"

// @f4 0x141b33890  bsdevices/pc/BSPCOrbisGamepadDevice.cpp:83
namespace ns_BSPCOrbisGamepadDevice_Poll {
class BSInputDevice { public: virtual void Poll(float) = 0; };
class BSGamepadDevice : public BSInputDevice {};
extern void BSInputDevice_CreateButtonEvent_bool(BSInputDevice *self, int aiButtonID, float afDelta, bool abPrevPressed, bool abCurrPressed);
extern float BSGamepadDevice_NormalizeTriggerValue(BSGamepadDevice const *self, int aiValue, float afDeadZoneThreshold);
extern void BSGamepadDevice_ProcessThumbstickValue(BSGamepadDevice *self, int aiXHardware, int aiYHardware, float afMinDeadzone, float afMaxDeadzone, float & arfXOut, float & arfYOut);
extern void BSInputDevice_CreateButtonEvent(BSInputDevice *self, int aiButtonID, float afDelta, float afPrevValue, float afCurrValue);
extern void ThumbstickDirectionHandler_HandleThumbstickEvent(ThumbstickDirectionHandler *self, float afPollDelta, float afX, float afY, void * arPrevDir, void * arCurrDir);
extern void BSInputEventQueue_AddThumbstickEvent(BSInputEventQueue *self, int aDeviceID, int aeID, float afXValue, float afYValue, int aePrevDir, int aeCurrDir);
struct BSGamepadDevice_GamepadState_ScePadData {
    unsigned buttons;
    unsigned char HWState_leftStick_x, HWState_leftStick_y, HWState_rightStick_x, HWState_rightStick_y, HWState_analogButtons_l2, HWState_analogButtons_r2;
    char sensorData[66];
    bool connected;
    char deviceData[43];
    float fLTriggerNormVal, fRTriggerNormVal, fLXAxisNormVal, fLYAxisNormVal, fRXAxisNormVal, fRYAxisNormVal;
};
extern int scePadReadState(int, BSGamepadDevice_GamepadState_ScePadData*);
extern void scePadClose(int);
extern bool bGamepadEnable_G_uValue_str;
extern int buttonMapA[14];
extern float fTriggerDeadzone_G_uValue_str, fLThumbDeadzone_G_uValue_str, fLThumbDeadzoneMax_G_uValue_str, fRThumbDeadzone_G_uValue_str, fRThumbDeadzoneMax_G_uValue_str;
extern BSInputEventQueue *BSTSingletonSDMBase_pinstanceS_BSInputEventQueue;
struct Delegate;
struct DelegateMethods {
    void (*deviceFunctions[14])();
    void (*Disconnect)(Delegate*);
};
struct Delegate { DelegateMethods *methods; };
class BSPCOrbisGamepadDevice : public BSGamepadDevice {
public:
    char eDeviceType[4];
    int _DeviceID;
    char inputState[96];
    ThumbstickDirectionHandler LTDirectionHandler, RTDirectionHandler;
    unsigned iForceGamepadID;
    bool connected;
    Delegate *pGamepadDeviceHandler;
    BSGamepadDevice_GamepadState_ScePadData PrevState, CurrState;
    virtual void Poll(float);
};

// src: PC_PDB_2019 0x141b33890
void BSPCOrbisGamepadDevice::Poll(float afPollDelta) {
    memcpy_s(&PrevState, sizeof(PrevState), &CurrState, sizeof(CurrState));
    if (_DeviceID <= 0 || !bGamepadEnable_G_uValue_str || scePadReadState(_DeviceID, &CurrState)) return;
    connected = CurrState.connected;
    if (connected) {
        for (unsigned i = 0; i < 14; ++i)
            BSInputDevice_CreateButtonEvent_bool(this, buttonMapA[i], afPollDelta, (PrevState.buttons & buttonMapA[i]) != 0, (CurrState.buttons & buttonMapA[i]) != 0);
        int leftTrigger = CurrState.HWState_analogButtons_l2, rightTrigger = CurrState.HWState_analogButtons_r2;
        CurrState.fLTriggerNormVal = BSGamepadDevice_NormalizeTriggerValue(this, leftTrigger, fTriggerDeadzone_G_uValue_str);
        CurrState.fRTriggerNormVal = BSGamepadDevice_NormalizeTriggerValue(this, rightTrigger, fTriggerDeadzone_G_uValue_str);
        {
            int x = CurrState.HWState_leftStick_x, y = CurrState.HWState_leftStick_y;
            if (y >= 111 && y <= 145) y = 128;
            if (x > 110 && x < 146) x = 128;
            BSGamepadDevice_ProcessThumbstickValue(this, x, y, fLThumbDeadzone_G_uValue_str, fLThumbDeadzoneMax_G_uValue_str, CurrState.fLXAxisNormVal, CurrState.fLYAxisNormVal);
        }
        {
            int x = CurrState.HWState_rightStick_x, y = CurrState.HWState_rightStick_y;
            if (y >= 111 && y <= 145) y = 128;
            if (x > 110 && x < 146) x = 128;
            BSGamepadDevice_ProcessThumbstickValue(this, x, y, fRThumbDeadzone_G_uValue_str, fRThumbDeadzoneMax_G_uValue_str, CurrState.fRXAxisNormVal, CurrState.fRYAxisNormVal);
        }
        BSInputDevice_CreateButtonEvent(this, 9, afPollDelta, PrevState.fLTriggerNormVal, CurrState.fLTriggerNormVal);
        BSInputDevice_CreateButtonEvent(this, 10, afPollDelta, PrevState.fRTriggerNormVal, CurrState.fRTriggerNormVal);
        if (PrevState.fLXAxisNormVal != 0 || PrevState.fLYAxisNormVal != 0 || CurrState.fLXAxisNormVal != 0 || CurrState.fLYAxisNormVal != 0) {
            int eprevDir = DV_NONE, ecurrDir = DV_NONE;
            ThumbstickDirectionHandler_HandleThumbstickEvent(&LTDirectionHandler, afPollDelta, CurrState.fLXAxisNormVal, CurrState.fLYAxisNormVal, &eprevDir, &ecurrDir);
            BSInputEventQueue_AddThumbstickEvent(BSTSingletonSDMBase_pinstanceS_BSInputEventQueue, _DeviceID, ThumbstickEvent::TI_LEFT, CurrState.fLXAxisNormVal, CurrState.fLYAxisNormVal, eprevDir, ecurrDir);
        }
        if (PrevState.fRXAxisNormVal != 0 || PrevState.fRYAxisNormVal != 0 || CurrState.fRXAxisNormVal != 0 || CurrState.fRYAxisNormVal != 0) {
            int eprevDir = DV_NONE, ecurrDir = DV_NONE;
            ThumbstickDirectionHandler_HandleThumbstickEvent(&RTDirectionHandler, afPollDelta, CurrState.fRXAxisNormVal, CurrState.fRYAxisNormVal, &eprevDir, &ecurrDir);
            BSInputEventQueue_AddThumbstickEvent(BSTSingletonSDMBase_pinstanceS_BSInputEventQueue, _DeviceID, ThumbstickEvent::TI_RIGHT, CurrState.fRXAxisNormVal, CurrState.fRYAxisNormVal, eprevDir, ecurrDir);
        }
    } else {
        memset(&CurrState, 0, sizeof(CurrState));
        if (_DeviceID > 0) scePadClose(_DeviceID);
        pGamepadDeviceHandler->methods->Disconnect(pGamepadDeviceHandler);
    }
}
}   // namespace ns_BSPCOrbisGamepadDevice_Poll

// @f4 0x141b33ca0  bsdevices/pc/BSPCOrbisGamepadDevice.cpp:170

// src: reasoned (the rumble strengths, one byte each)
struct Rumble
{
    uint8_t largeMotor;
    uint8_t smallMotor;
};

void scePadSetVibration(uint32_t handle, Rumble* rumble);

// src: RTTI
class BSPCOrbisGamepadDevice
{
public:
    void SetVibration(float afBigMotor, float afSmallMotor);

    uint8_t  unk00[0xC];
    uint32_t _DeviceID; // 0x0C
};

// Virtual slot 6: sets the rumble (each strength 0..1, scaled to a byte and clamped).
void BSPCOrbisGamepadDevice::SetVibration(float afBigMotor, float afSmallMotor)
{
    afBigMotor *= 255.0f;
    afSmallMotor *= 255.0f;
    if (afBigMotor > 255.0f)
        afBigMotor = 255.0f;
    else if (afBigMotor < 0.0f)
        afBigMotor = 0.0f;
    if (afSmallMotor > 255.0f)
        afSmallMotor = 255.0f;
    else if (afSmallMotor < 0.0f)
        afSmallMotor = 0.0f;
    Rumble param;
    param.largeMotor = (uint8_t)afBigMotor;
    param.smallMotor = (uint8_t)afSmallMotor;
    scePadSetVibration(_DeviceID, &param);
}
