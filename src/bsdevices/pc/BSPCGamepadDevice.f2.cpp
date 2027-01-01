// Functions of bsdevices/pc/BSPCGamepadDevice in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include "types/ThumbstickDirectionHandler.h"
#include "types/BSInputEventQueue.h"
#include "enums/DIRECTION_VAL.h"

// @f4 0x141b32580  bsdevices/pc/BSPCGamepadDevice.cpp:36
struct __declspec(align(8)) GamepadState {
    unsigned HWState_dwPacketNumber;
    unsigned short HWState_Gamepad_wButtons;
    unsigned char HWState_Gamepad_bLeftTrigger, HWState_Gamepad_bRightTrigger;
    short HWState_Gamepad_sThumbLX, HWState_Gamepad_sThumbLY, HWState_Gamepad_sThumbRX, HWState_Gamepad_sThumbRY;
    float fLTriggerNormVal, fRTriggerNormVal, fLXAxisNormVal, fLYAxisNormVal, fRXAxisNormVal, fRYAxisNormVal;
};


struct BSPCGamepadDeviceHandler {
    struct Methods {
        void *deviceMethods[14];
        void (*FindConnectedGamepadID)(BSPCGamepadDeviceHandler *);
    } *methods;
};
struct BSPCGamepadDevice {
    virtual void Poll(float afPollDelta);
    int eDeviceType, _DeviceID;
    char DeviceButtons[48], ButtonNameIDMap[48];
    ThumbstickDirectionHandler LTDirectionHandler, RTDirectionHandler;
    int iForceGamepadID;
    bool bConnected, bListeningForInput;
    BSPCGamepadDeviceHandler *pGamepadDeviceHandler;
    GamepadState PrevState, CurrState;
};

extern bool bGamepadEnable_G_uValue_str;
extern const unsigned short buttonEnumsA[14];
extern float fTriggerDeadzone_G_uValue_str, fLThumbDeadzoneMax_G_uValue_str, fLThumbDeadzone_G_uValue_str, fRThumbDeadzoneMax_G_uValue_str, fRThumbDeadzone_G_uValue_str;
extern BSInputEventQueue *BSTSingletonSDMBase_pinstanceS_BSInputEventQueue;
extern unsigned XInputGetState(int, GamepadState *);
extern void BSInputDevice_CreateButtonEvent_bool(BSPCGamepadDevice *, int, float, bool, bool);
extern float BSGamepadDevice_NormalizeTriggerValue(const BSPCGamepadDevice *, int, float);
extern void BSGamepadDevice_ProcessThumbstickValue(BSPCGamepadDevice *, int, int, float, float, float &, float &);
extern void BSInputDevice_CreateButtonEvent(BSPCGamepadDevice *, int, float, float, float);
extern void ThumbstickDirectionHandler_HandleThumbstickEvent(ThumbstickDirectionHandler *, float, float, float, int &, int &);
extern void BSInputEventQueue_AddThumbstickEvent(BSInputEventQueue *, int, int, float, float, int, int);

// src: PC_PDB_2019 0x141b32580
void BSPCGamepadDevice::Poll(float afPollDelta)
{
    memcpy(&PrevState, &CurrState, sizeof(PrevState));
    unsigned dwresult = 1167;
    if (_DeviceID != -1 && bGamepadEnable_G_uValue_str)
        dwresult = XInputGetState(_DeviceID, &CurrState);
    if (dwresult == 0) {
        for (unsigned i = 0; i < 14; ++i) {
            BSInputDevice_CreateButtonEvent_bool(this, buttonEnumsA[i], afPollDelta,
                (PrevState.HWState_Gamepad_wButtons & buttonEnumsA[i]) != 0, (CurrState.HWState_Gamepad_wButtons & buttonEnumsA[i]) != 0);
        }
        CurrState.fLTriggerNormVal = BSGamepadDevice_NormalizeTriggerValue(this, CurrState.HWState_Gamepad_bLeftTrigger, fTriggerDeadzone_G_uValue_str);
        CurrState.fRTriggerNormVal = BSGamepadDevice_NormalizeTriggerValue(this, CurrState.HWState_Gamepad_bRightTrigger, fTriggerDeadzone_G_uValue_str);
        BSGamepadDevice_ProcessThumbstickValue(this, CurrState.HWState_Gamepad_sThumbLX, CurrState.HWState_Gamepad_sThumbLY, fLThumbDeadzone_G_uValue_str,
            fLThumbDeadzoneMax_G_uValue_str, CurrState.fLXAxisNormVal, CurrState.fLYAxisNormVal);
        BSGamepadDevice_ProcessThumbstickValue(this, CurrState.HWState_Gamepad_sThumbRX, CurrState.HWState_Gamepad_sThumbRY, fRThumbDeadzone_G_uValue_str,
            fRThumbDeadzoneMax_G_uValue_str, CurrState.fRXAxisNormVal, CurrState.fRYAxisNormVal);
        BSInputDevice_CreateButtonEvent(this, 9, afPollDelta, PrevState.fLTriggerNormVal, CurrState.fLTriggerNormVal);
        BSInputDevice_CreateButtonEvent(this, 10, afPollDelta, PrevState.fRTriggerNormVal, CurrState.fRTriggerNormVal);
        if (PrevState.fLXAxisNormVal || PrevState.fLYAxisNormVal || CurrState.fLXAxisNormVal || CurrState.fLYAxisNormVal) {
            int eprevDir = DV_NONE, ecurrDir = DV_NONE;
            ThumbstickDirectionHandler_HandleThumbstickEvent(&LTDirectionHandler, afPollDelta, CurrState.fLXAxisNormVal, CurrState.fLYAxisNormVal, eprevDir, ecurrDir);
            BSInputEventQueue_AddThumbstickEvent(BSTSingletonSDMBase_pinstanceS_BSInputEventQueue, _DeviceID, ThumbstickEvent::TI_LEFT, CurrState.fLXAxisNormVal, CurrState.fLYAxisNormVal, eprevDir, ecurrDir);
        }
        if (PrevState.fRXAxisNormVal || PrevState.fRYAxisNormVal || CurrState.fRXAxisNormVal || CurrState.fRYAxisNormVal) {
            int eprevDir = DV_NONE, ecurrDir = DV_NONE;
            ThumbstickDirectionHandler_HandleThumbstickEvent(&RTDirectionHandler, afPollDelta, CurrState.fRXAxisNormVal, CurrState.fRYAxisNormVal, eprevDir, ecurrDir);
            BSInputEventQueue_AddThumbstickEvent(BSTSingletonSDMBase_pinstanceS_BSInputEventQueue, _DeviceID, ThumbstickEvent::TI_RIGHT, CurrState.fRXAxisNormVal, CurrState.fRYAxisNormVal, eprevDir, ecurrDir);
        }
    } else if (dwresult == 1167) {
        memset(&CurrState, 0, sizeof(CurrState));
        pGamepadDeviceHandler->methods->FindConnectedGamepadID(pGamepadDeviceHandler);
    }
}
