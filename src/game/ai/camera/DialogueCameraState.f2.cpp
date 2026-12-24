// Functions of game/ai/camera/DialogueCameraState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>

// @f4 0x14083a850
namespace ns_DialogueCameraState_HandleEvent_ButtonEvent {
extern unsigned char atexit_UserEvents_QForward_ForwardStr[];
extern unsigned char atexit_UserEvents_QTogglePOV_TogglePOVStr[];
extern unsigned char fDialogueCameraPlayerControlsTimer_uValue_str[];
extern unsigned char BSTSingletonSDMBase_pinstanceS_85[];
extern unsigned char bPlayerInputThisFrame_2[];
extern unsigned char fPlayerControlsTimer_2[];
extern unsigned char UserEvents_QForward_ForwardStr[];
extern unsigned char UserEvents_QForward_local_static_guard[];
extern unsigned char UserEvents_QTogglePOV_TogglePOVStr[];
extern unsigned char UserEvents_QTogglePOV_local_static_guard[];
extern void* pPlayer_2;
extern unsigned char appTimer_fRealTimeDelta[];
extern unsigned char NiPoint2_ZERO[];
void DialogueCameraState_UpdatePlayerInput(__int64);
__int64 UserEvents_QBack(__int64);
__int64 UserEvents_QStrafeLeft(__int64);
__int64 UserEvents_QStrafeRight(__int64);
void PlayerCharacter_StopDialogueCamera(void*, bool, bool);
void ThirdPersonState_HandleEvent(__int64, __int64);
void BSFixedString_ctor_char(__int64, const char*);

void DialogueCameraState_HandleEvent_ButtonEvent(__int64 a0, __int64 a1)
{
    __int64 v1004;
    __int64 v1005;
    unsigned int v1006;
    unsigned int v1007;
    __int64 v1009;
    __int64 v1023;
    __int64 v1037;
    __int64 v1038;
    __int64 v1043;
    __int64 v1052;
    float v1053;
    __int64 v1054;
    bool v1055;
    bool v1056;
    unsigned int v1072;
    unsigned int v1073;
    __int64 v1075;
    __int64 v1089;
    __int64 v1103;
    __int64 v1104;
    __int64 v1109;
    __int64 v1118;
    __int64 v1123;
    __int64 v1132;
    __int64 v1133;
    __int64 v1134;
    __int64 v1139;
    __int64 v1148;
    __int64 v1153;
    __int64 v1162;
    __int64 v1163;
    __int64 v1164;
    __int64 v1169;
    __int64 v1178;
    __int64 v1183;
    __int64 v1192;
    __int64 v1193;
    __int64 v1194;
    __int64 v1199;
    __int64 v1208;
    float v1209;
    float v1210;
    __int64 v1211;
    __int64 v1212;
    __int64 v1213;
    __int64 v1217;
    bool v1218;
    bool v1219;
    __int64 v1233;
    __int64 v1237;
    __int64 v1238;
    unsigned char t2;
    unsigned char t15;
    v1004 = (__int64)((__int64)(a1));
    v1005 = (__int64)((__int64)(a0));
    if ((unsigned char)*(unsigned char*)((char*)((__int64)(a0)) + 302) != (unsigned char)0) {
        v1006 = (unsigned int)((int)(*(int*)UserEvents_QTogglePOV_local_static_guard));
        t2 = (unsigned char)((unsigned char)(v1006) & (unsigned char)1);
        if (t2 == (unsigned char)0) {
            v1007 = (unsigned int)(v1006 | (unsigned int)1);
            v1009 = (__int64)((__int64)UserEvents_QTogglePOV_TogglePOVStr);
            *(int*)UserEvents_QTogglePOV_local_static_guard = (int)(v1007);
            BSFixedString_ctor_char((__int64)(v1009), "TogglePOV");
            v1023 = (__int64)((__int64)atexit_UserEvents_QTogglePOV_TogglePOVStr);
            atexit((void (*)())v1023);
        }
        v1037 = (__int64)(*(__int64*)((char*)(v1004)));
        v1038 = (__int64)(v1004);
        v1043 = (__int64)((__int64 (*)(__int64))(*(__int64*)((char*)(v1037) + 16)))((__int64)(v1038));
        v1052 = (__int64)((__int64)(*(__int64*)UserEvents_QTogglePOV_TogglePOVStr));
        if ((__int64)*(__int64*)((char*)(v1043)) == v1052) {
            v1053 = (float)((float)0);
            if (!(v1053 != (float)*(float*)((char*)(v1004) + 56))) {
                if (!(v1053 > (float)*(float*)((char*)(v1004) + 60))) {
                    v1054 = (__int64)((__int64)(pPlayer_2));
                    v1055 = false;
                    v1056 = false;
                    *(unsigned char*)bPlayerInputThisFrame_2 = (unsigned char)((unsigned char)1);
                    PlayerCharacter_StopDialogueCamera((void*)(v1054), (bool)(v1055), (bool)(v1056));
                    *(unsigned char*)((char*)(v1005) + 302) = (unsigned char)((unsigned char)0);
                    return;
                }
            }
        }
    }
    if ((unsigned char)*(unsigned char*)((char*)(v1005) + 536) != (unsigned char)0) {
        v1072 = (unsigned int)((int)(*(int*)UserEvents_QForward_local_static_guard));
        t15 = (unsigned char)((unsigned char)(v1072) & (unsigned char)1);
        if (t15 == (unsigned char)0) {
            v1073 = (unsigned int)(v1072 | (unsigned int)1);
            v1075 = (__int64)((__int64)UserEvents_QForward_ForwardStr);
            *(int*)UserEvents_QForward_local_static_guard = (int)(v1073);
            BSFixedString_ctor_char((__int64)(v1075), "Forward");
            v1089 = (__int64)((__int64)atexit_UserEvents_QForward_ForwardStr);
            atexit((void (*)())v1089);
        }
        v1103 = (__int64)(*(__int64*)((char*)(v1004)));
        v1104 = (__int64)(v1004);
        v1109 = (__int64)((__int64 (*)(__int64))(*(__int64*)((char*)(v1103) + 16)))((__int64)(v1104));
        v1118 = (__int64)((__int64)(*(__int64*)UserEvents_QForward_ForwardStr));
        if ((__int64)*(__int64*)((char*)(v1109)) != v1118) {
            v1123 = (__int64)UserEvents_QBack((__int64)(v1118));
            v1132 = (__int64)(*(__int64*)((char*)(v1004)));
            v1133 = (__int64)(v1004);
            v1134 = (__int64)(v1123);
            v1139 = (__int64)((__int64 (*)(__int64))(*(__int64*)((char*)(v1132) + 16)))((__int64)(v1133));
            v1148 = (__int64)(*(__int64*)((char*)(v1134)));
            if ((__int64)*(__int64*)((char*)(v1139)) != v1148) {
                v1153 = (__int64)UserEvents_QStrafeLeft((__int64)(v1148));
                v1162 = (__int64)(*(__int64*)((char*)(v1004)));
                v1163 = (__int64)(v1004);
                v1164 = (__int64)(v1153);
                v1169 = (__int64)((__int64 (*)(__int64))(*(__int64*)((char*)(v1162) + 16)))((__int64)(v1163));
                v1178 = (__int64)(*(__int64*)((char*)(v1164)));
                if ((__int64)*(__int64*)((char*)(v1169)) != v1178) {
                    v1183 = (__int64)UserEvents_QStrafeRight((__int64)(v1178));
                    v1192 = (__int64)(*(__int64*)((char*)(v1004)));
                    v1193 = (__int64)(v1004);
                    v1194 = (__int64)(v1183);
                    v1199 = (__int64)((__int64 (*)(__int64))(*(__int64*)((char*)(v1192) + 16)))((__int64)(v1193));
                    v1208 = (__int64)(*(__int64*)((char*)(v1194)));
                    if ((__int64)*(__int64*)((char*)(v1199)) != v1208) goto L14083aa0a;
                }
            }
        }
        v1209 = (float)((float)(*(float*)appTimer_fRealTimeDelta));
        *(unsigned char*)bPlayerInputThisFrame_2 = (unsigned char)((unsigned char)1);
        v1210 = (float)(v1209 + (float)(*(float*)fPlayerControlsTimer_2));
        *(float*)fPlayerControlsTimer_2 = (float)(v1210);
        if (!(v1210 > (float)(*(float*)fDialogueCameraPlayerControlsTimer_uValue_str))) {
            v1211 = (__int64)((__int64)(*(__int64*)BSTSingletonSDMBase_pinstanceS_85));
            v1212 = (__int64)((__int64)(*(__int64*)NiPoint2_ZERO));
            *(__int64*)((char*)(v1211) + 68) = (__int64)(v1212);
            v1213 = (__int64)(v1005);
            DialogueCameraState_UpdatePlayerInput((__int64)(v1213));
            return;
        }
        v1217 = (__int64)((__int64)(pPlayer_2));
        v1218 = false;
        v1219 = false;
        PlayerCharacter_StopDialogueCamera((void*)(v1217), (bool)(v1218), (bool)(v1219));
        v1233 = (__int64)(v1005);
        DialogueCameraState_UpdatePlayerInput((__int64)(v1233));
        return;
    }
    L14083aa0a:;
    v1237 = (__int64)(v1004);
    v1238 = (__int64)(v1005);
    ThirdPersonState_HandleEvent((__int64)(v1238), (__int64)(v1237));
    return;
}
}   // namespace ns_DialogueCameraState_HandleEvent_ButtonEvent

// @f4 0x14083aa30
namespace ns_DialogueCameraState_HandleEvent_ThumbstickEvent {
// src: PC_PDB_2019 (class name)
class PlayerCharacter {
public:
    void StopDialogueCamera(bool abPlayerInput, bool abForce);
};

// src: PC_PDB_2019 (class name)
// A time stamp of the input system: two 32-bit halves.  Reasoned layout.
struct InputTimeStamp {
    uint32_t uiLow;
    uint32_t uiHigh;
};

class PlayerControls {
public:
    uint8_t unk00[0x44];
    InputTimeStamp kLastInputTime;
};

// src: PC_PDB_2019 (class name and the stick fields)
class ThumbstickEvent {
public:
    uint8_t unk00[0x30];
    int iID;
    uint8_t unk34[0x38 - 0x34];
    float fXValue;
    float fYValue;
    int ePrevDir;
    int eCurrDir;
};

// src: PC_PDB_2019 (class name)
class DialogueCameraState {
public:
    virtual void HandleEvent(const ThumbstickEvent* apEvent);

    uint8_t unk008[0xc0 - 0x08];
    float fRotX;
    float fRotY;
    uint8_t unk0C8[0x218 - 0xc8];
    bool bPlayerControlsReenabled;
};

extern PlayerControls* BSTSingletonSDMBase_pinstanceS_85;     // PlayerControls::pinstanceS
extern PlayerCharacter* pPlayer_2;
extern bool bPlayerInputThisFrame_2;                // bPlayerInputThisFrame
extern float fPlayerControlsTimer_2;               // fPlayerControlsTimer
extern float fBlendOutRotationCurrentTime_2;               // fBlendOutRotationCurrentTime
extern InputTimeStamp NiPoint2_ZERO;      // current input time
extern float appTimer_fRealTimeDelta;               // frame time
extern const float DEG_TO_RAD_DialogueCameraState;         // DEG_TO_RAD
extern float fDialogueCameraLeftThumbstickExit_uValue_str;               // thumbstick threshold setting
extern float fDialogueCameraPlayerControlsTimer_uValue_str;               // move-stick timer setting
extern float fDialogueCameraPlayerRotBlendOutTime_uValue_str;               // blend-out rotation time setting
extern float fDialogueCameraPlayerRotDeltaExit_uValue_str;               // max rotation setting (degrees)
extern float fDialogueCameraPlayerControlsRightStickTimer_uValue_str;               // look-stick timer setting

// Clamps a value into [fMin, fMax].
inline void ClampValue(float& fValue, float fMin, float fMax)
{
    if (fValue > fMax) {
        fValue = fMax;
    } else if (fValue < fMin) {
        fValue = fMin;
    }
}

// src: PC_PDB_2019 0x14083aa30
void DialogueCameraState::HandleEvent(const ThumbstickEvent* apEvent)
{
    if (!apEvent || !bPlayerControlsReenabled) {
        return;
    }
    if (apEvent->iID == 11) {
        const float fThreshold = fDialogueCameraLeftThumbstickExit_uValue_str;
        bPlayerInputThisFrame_2 = true;
        BSTSingletonSDMBase_pinstanceS_85->kLastInputTime = NiPoint2_ZERO;
        if (fabsf(apEvent->fXValue) > fThreshold || fabsf(apEvent->fYValue) > fThreshold) {
            fPlayerControlsTimer_2 += appTimer_fRealTimeDelta;
            if (fPlayerControlsTimer_2 > fDialogueCameraPlayerControlsTimer_uValue_str) {
                pPlayer_2->StopDialogueCamera(false, false);
            }
        }
    } else if (apEvent->iID == 12) {
        bPlayerInputThisFrame_2 = true;
        fBlendOutRotationCurrentTime_2 = fDialogueCameraPlayerRotBlendOutTime_uValue_str;
        const float fMaxRotation = DEG_TO_RAD_DialogueCameraState * fDialogueCameraPlayerRotDeltaExit_uValue_str;
        if (fabsf(fRotY) > fMaxRotation || fabsf(fRotX) > fMaxRotation) {
            ClampValue(fRotX, -fMaxRotation, fMaxRotation);
            ClampValue(fRotY, -fMaxRotation, fMaxRotation);
            fPlayerControlsTimer_2 += appTimer_fRealTimeDelta;
            if (fPlayerControlsTimer_2 > fDialogueCameraPlayerControlsRightStickTimer_uValue_str) {
                pPlayer_2->StopDialogueCamera(!bPlayerInputThisFrame_2, false);
            }
        }
    }
}
}   // namespace ns_DialogueCameraState_HandleEvent_ThumbstickEvent
