// Functions of game/ai/PlayerCharacter in the original source (src: PDB 1.10.155).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "ActorState.h"
#include "NiPoint2.h"
#include "NiPoint3.h"
#include "TESObjectREFR.h"
#include <float.h>
#include <math.h>
#include <xmmintrin.h>

// @f4 0x140ea2360
#pragma push_macro("F4_PSLOT")
#pragma push_macro("F4_SSLOT")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_PlayerCharacter_StartDialogueRotation {
#define NIPOINT3_SPECIAL_MEMBERS

// ---- callees ----------------------------------------------------------------
void MenuTopicManager_ResetLookTimer(void* pMenuTopicManager);
void* MenuTopicManager_GetActorIsInDialogue(void* pMenuTopicManager);
float Actor_GetLooking(void* pActor);
bool Actor_IsPointInAimCone(void* pActor, NiPoint3A* pkLocation, float fAngle);
float NiPoint3_GetZAngleFromVector(NiPoint3* pkVector);
float asinf_2(float fValue);   // arc sine

// ---- data -------------------------------------------------------------------
class MenuTopicManager;

extern MenuTopicManager* BSTSingletonSDMBase_pinstanceS_7;   // MenuTopicManager::pinstanceS
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;       // TESObjectREFR::pPlayerRefr
extern TESObjectREFR* pPlayer_2;       // pPlayer.m_pObject
extern bool bPlayDialogueRotationsS_uValue_str;                 // bPlayDialogueRotations
extern const float fDialogueRotationSecs_uValue_str;          // fDialogueRotationSecs
extern const float fDialogueRotationPitchOffset_uValue_str;          // fDialogueRotationPitchOffset
extern const float fDialogueRotationPitchOffsetFurniture_uValue_str;          // fDialogueRotationPitchOffsetFurniture
extern const float DEG_180_PlayerCharacter;          // DEG_180
extern const float DEG_360_PlayerCharacter;          // DEG_360
extern const float DEG_45_PlayerCharacter;          // DEG_45
extern const __m128 DirectX_g_XMInfinity;         // g_XMInfinity
extern const float xmm_80000000800000008000000080000000;          // sign mask (-0.0f)
extern unsigned __int64 appTimer_uiLastTime;     // appTimer.uiLastTime
extern NiPoint2 DialogueRotationInterp_Start_x;             // DialogueRotationInterp.Start
extern NiPoint2 DialogueRotationInterp_Finish_x;             // DialogueRotationInterp.Finish
extern float DialogueRotationInterp_fDuration;                // DialogueRotationInterp.fDuration
extern float DialogueRotationInterp_fStartTime;                // DialogueRotationInterp.fStartTime
extern bool DialogueRotationInterp_bFinished;                 // DialogueRotationInterp.bFinished
extern const NiPoint2 NiPoint2_ZERO;       // NiPoint2::ZERO

// ---- types ------------------------------------------------------------------
class MenuTopicManager {
public:
    unsigned char pad_0000[0x4c];
    bool bMenuOpen;   // 0x4c
};

// ActorState.h leaves slot 36 (+0x120), the sit/sleep query, without a signature; it returns the
// SIT_SLEEP_STATE as a 32-bit value.
class ActorStateSitQuery {
public:
#define F4_SSLOT(n) virtual void q##n() = 0;
    F4_SSLOT(0) F4_SSLOT(1) F4_SSLOT(2) F4_SSLOT(3) F4_SSLOT(4) F4_SSLOT(5) F4_SSLOT(6) F4_SSLOT(7)
    F4_SSLOT(8) F4_SSLOT(9) F4_SSLOT(10) F4_SSLOT(11) F4_SSLOT(12) F4_SSLOT(13) F4_SSLOT(14) F4_SSLOT(15)
    F4_SSLOT(16) F4_SSLOT(17) F4_SSLOT(18) F4_SSLOT(19) F4_SSLOT(20) F4_SSLOT(21) F4_SSLOT(22) F4_SSLOT(23)
    F4_SSLOT(24) F4_SSLOT(25) F4_SSLOT(26) F4_SSLOT(27) F4_SSLOT(28) F4_SSLOT(29) F4_SSLOT(30) F4_SSLOT(31)
    F4_SSLOT(32) F4_SSLOT(33) F4_SSLOT(34) F4_SSLOT(35)
#undef F4_SSLOT
    virtual int DoGetSitSleepState() = 0;   // slot 36 (+0x120)
};

inline int GetSitSleepState(ActorState* pkState)
{
    return reinterpret_cast<ActorStateSitQuery*>(pkState)->DoGetSitSleepState();
}

class PlayerCharacter : public TESObjectREFR {
public:
#define F4_PSLOT(n) virtual void p##n() = 0;
    F4_PSLOT(74) F4_PSLOT(75) F4_PSLOT(76) F4_PSLOT(77) F4_PSLOT(78) F4_PSLOT(79) F4_PSLOT(80) F4_PSLOT(81)
    F4_PSLOT(82) F4_PSLOT(83) F4_PSLOT(84) F4_PSLOT(85) F4_PSLOT(86) F4_PSLOT(87) F4_PSLOT(88) F4_PSLOT(89)
    F4_PSLOT(90) F4_PSLOT(91) F4_PSLOT(92) F4_PSLOT(93) F4_PSLOT(94) F4_PSLOT(95) F4_PSLOT(96) F4_PSLOT(97)
    F4_PSLOT(98) F4_PSLOT(99) F4_PSLOT(100) F4_PSLOT(101) F4_PSLOT(102) F4_PSLOT(103) F4_PSLOT(104) F4_PSLOT(105)
    F4_PSLOT(106) F4_PSLOT(107) F4_PSLOT(108) F4_PSLOT(109) F4_PSLOT(110) F4_PSLOT(111) F4_PSLOT(112) F4_PSLOT(113)
    F4_PSLOT(114) F4_PSLOT(115) F4_PSLOT(116) F4_PSLOT(117) F4_PSLOT(118) F4_PSLOT(119) F4_PSLOT(120) F4_PSLOT(121)
    F4_PSLOT(122)
#undef F4_PSLOT
    virtual NiPoint3* GetLookingAtLocation(NiPoint3* pkOut) = 0;   // slot 123 (+0x3d8)
#define F4_PSLOT(n) virtual void p##n() = 0;
    F4_PSLOT(124) F4_PSLOT(125) F4_PSLOT(126) F4_PSLOT(127) F4_PSLOT(128) F4_PSLOT(129) F4_PSLOT(130) F4_PSLOT(131)
    F4_PSLOT(132) F4_PSLOT(133) F4_PSLOT(134) F4_PSLOT(135) F4_PSLOT(136) F4_PSLOT(137) F4_PSLOT(138) F4_PSLOT(139)
    F4_PSLOT(140) F4_PSLOT(141) F4_PSLOT(142) F4_PSLOT(143) F4_PSLOT(144) F4_PSLOT(145) F4_PSLOT(146) F4_PSLOT(147)
    F4_PSLOT(148) F4_PSLOT(149) F4_PSLOT(150) F4_PSLOT(151) F4_PSLOT(152) F4_PSLOT(153) F4_PSLOT(154) F4_PSLOT(155)
    F4_PSLOT(156) F4_PSLOT(157) F4_PSLOT(158) F4_PSLOT(159) F4_PSLOT(160) F4_PSLOT(161) F4_PSLOT(162) F4_PSLOT(163)
    F4_PSLOT(164) F4_PSLOT(165) F4_PSLOT(166) F4_PSLOT(167) F4_PSLOT(168) F4_PSLOT(169) F4_PSLOT(170) F4_PSLOT(171)
    F4_PSLOT(172) F4_PSLOT(173) F4_PSLOT(174) F4_PSLOT(175) F4_PSLOT(176) F4_PSLOT(177) F4_PSLOT(178) F4_PSLOT(179)
    F4_PSLOT(180) F4_PSLOT(181) F4_PSLOT(182) F4_PSLOT(183) F4_PSLOT(184) F4_PSLOT(185) F4_PSLOT(186) F4_PSLOT(187)
    F4_PSLOT(188) F4_PSLOT(189) F4_PSLOT(190) F4_PSLOT(191) F4_PSLOT(192) F4_PSLOT(193) F4_PSLOT(194) F4_PSLOT(195)
    F4_PSLOT(196) F4_PSLOT(197) F4_PSLOT(198)
#undef F4_PSLOT
    virtual float GetHeading() = 0;   // slot 199 (+0x638)

    void StartDialogueRotation(TESObjectREFR* apRef, bool abForce);

    unsigned char pad_0110[0x18];
    ActorState kActorState;   // 0x128
};

// src: PC_PDB_2019 0x140ea2360
void PlayerCharacter::StartDialogueRotation(TESObjectREFR* apRef, bool abForce)
{
    TESObjectREFR* pSpeaker = apRef;
    if (pSpeaker == nullptr)
        pSpeaker = (TESObjectREFR*)MenuTopicManager_GetActorIsInDialogue(BSTSingletonSDMBase_pinstanceS_7);

    if (!bPlayDialogueRotationsS_uValue_str || pSpeaker == nullptr || pSpeaker == TESObjectREFR_pPlayerRefr)
        return;

    TESObjectREFR* pDialogueActor = pSpeaker->cFormType == 0x41 ? pSpeaker : nullptr;

    if (pDialogueActor == nullptr && BSTSingletonSDMBase_pinstanceS_7->bMenuOpen)
        return;

    if (GetSitSleepState(&this->kActorState) != 0)
        return;

    if (!abForce && BSTSingletonSDMBase_pinstanceS_7->bMenuOpen
        && Actor_IsPointInAimCone(pPlayer_2, &pSpeaker->data.Location, DEG_45_PlayerCharacter))
        return;

    NiPoint3 kLookAt;
    NiPoint3* pLookAt = this->GetLookingAtLocation(&kLookAt);
    float fX = pLookAt->x;
    float fY = pLookAt->y;
    float fZ = pLookAt->z;
    fY = BSTSingletonSDMBase_pinstanceS_7->bMenuOpen ? this->data.Location.y : fY;
    fX = BSTSingletonSDMBase_pinstanceS_7->bMenuOpen ? this->data.Location.x : fX;

    NiPoint3* pSpeakerLookAt = ((PlayerCharacter*)pSpeaker)->GetLookingAtLocation(&kLookAt);
    __declspec(align(16)) NiPoint3 speakerToPlayerVec(pSpeakerLookAt->x - fX, pSpeakerLookAt->y - fY, pSpeakerLookAt->z - fZ);

    float fLooking = Actor_GetLooking(this);
    float fHeading = this->GetHeading();

    NiPoint2 targetRotation;
    NiPoint2 currRotation;
    currRotation.x = fHeading;
    currRotation.y = fLooking;

    if (speakerToPlayerVec.x != 0.0f || speakerToPlayerVec.y != 0.0f)
    {
        __m128 kVec = _mm_load_ps(&speakerToPlayerVec.x);
        __m128 kSq = _mm_mul_ps(kVec, kVec);
        __m128 kTmp = _mm_shuffle_ps(kSq, kSq, _MM_SHUFFLE(1, 2, 1, 2));
        kSq = _mm_add_ss(kSq, kTmp);
        kTmp = _mm_shuffle_ps(kTmp, kTmp, _MM_SHUFFLE(1, 1, 1, 1));
        kSq = _mm_add_ss(kSq, kTmp);
        kSq = _mm_shuffle_ps(kSq, kSq, _MM_SHUFFLE(0, 0, 0, 0));
        __m128 kLen = _mm_sqrt_ps(kSq);
        __m128 kDivisor = _mm_and_ps(_mm_cmpneq_ps(kLen, DirectX_g_XMInfinity), kLen);
        float fSinPitch = _mm_cvtss_f32(_mm_div_ss(_mm_shuffle_ps(kVec, kVec, _MM_SHUFFLE(2, 2, 2, 2)), kDivisor));
        float fAsin = asinf_2(fSinPitch);
        float fZAngle = NiPoint3_GetZAngleFromVector(&speakerToPlayerVec);
        float fPitch = -fAsin;

        targetRotation.x = fZAngle;
        if (fZAngle - fHeading > DEG_180_PlayerCharacter)
        {
            do
                fZAngle -= DEG_360_PlayerCharacter;
            while (fZAngle - fHeading > DEG_180_PlayerCharacter);
            targetRotation.x = fZAngle;
        }
        if (fZAngle - fHeading < -DEG_180_PlayerCharacter)
        {
            do
                fZAngle += DEG_360_PlayerCharacter;
            while (fZAngle - fHeading < -DEG_180_PlayerCharacter);
            targetRotation.x = fZAngle;
        }

        TESObjectREFR* pFurniture = pSpeaker->cFormType == 0x41 ? pSpeaker : nullptr;
        if (pFurniture != nullptr && GetSitSleepState(&((PlayerCharacter*)pFurniture)->kActorState) != 0)
            fPitch += fDialogueRotationPitchOffsetFurniture_uValue_str;
        else
            fPitch += fDialogueRotationPitchOffset_uValue_str;
        targetRotation.y = fPitch;

        if (!_finite(fZAngle) || !_finite(fPitch) || _isnan(fZAngle) || _isnan(fPitch))
            targetRotation = NiPoint2_ZERO;

        float fDuration = fDialogueRotationSecs_uValue_str * 1000.0f;
        DialogueRotationInterp_Start_x = currRotation;
        DialogueRotationInterp_Finish_x = targetRotation;
        DialogueRotationInterp_fStartTime = (float)appTimer_uiLastTime - fDuration * 0.0f;
        DialogueRotationInterp_fDuration = fDuration;
        DialogueRotationInterp_bFinished = false;
        MenuTopicManager_ResetLookTimer(BSTSingletonSDMBase_pinstanceS_7);
    }
}
}   // namespace ns_PlayerCharacter_StartDialogueRotation
#pragma pop_macro("F4_PSLOT")
#pragma pop_macro("F4_SSLOT")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
