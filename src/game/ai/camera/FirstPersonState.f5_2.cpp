// Functions of game/ai/camera/FirstPersonState in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "Setting.h"
#include <intrin.h>
#include <math.h>
#include "NiPointer.h"
#include "NiExtraData.h"
#include "shared/BGSEquipIndex.h"
#include "types/NiTimeController.h"
#include "types/VATS.h"

// @f4 0x141243220  game/ai/camera/FirstPersonState.cpp:121
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_FirstPersonState_Update {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};


class __declspec(align(16)) NiMatrix3 {
public:
    struct Row {
        Row& operator=(const Row& other)
        {
            x = other.x;
            y = other.y;
            z = other.z;
            w = other.w;
            return *this;
        }

        float x, y, z, w;
    };
    Row m_pEntry[3];
};

class NiQuaternion;
// NiQuaternion::ToRotation
void NiQuaternion_ToRotation(const NiQuaternion* apQuat, NiMatrix3& arMatrix);

class NiQuaternion {
public:
    void ToRotation(NiMatrix3& matrix) const { NiQuaternion_ToRotation(this, matrix); }

    float m_fW, m_fX, m_fY, m_fZ;
};

inline void SetEntry(NiMatrix3& arMatrix, unsigned int auiEntry, float afX, float afY, float afZ)
{
    auto& rEntry = arMatrix.m_pEntry[auiEntry];
    rEntry.x = afX;
    rEntry.y = afY;
    rEntry.z = afZ;
    rEntry.w = 0.0f;
}

void NiQuaternion_ToRotation(const NiQuaternion* apQuat, NiMatrix3& arMatrix)
{
    const float fX2 = 2.0f * apQuat->m_fX;
    const float fY2 = 2.0f * apQuat->m_fY;
    const float fZ2 = 2.0f * apQuat->m_fZ;
    const float fWX = fX2 * apQuat->m_fW;
    const float fWY = fY2 * apQuat->m_fW;
    const float fWZ = fZ2 * apQuat->m_fW;
    const float fXX = fX2 * apQuat->m_fX;
    const float fXY = fY2 * apQuat->m_fX;
    const float fXZ = fZ2 * apQuat->m_fX;
    const float fYY = fY2 * apQuat->m_fY;
    const float fYZ = fZ2 * apQuat->m_fY;
    const float fZZ = fZ2 * apQuat->m_fZ;

    // every entry of the matrix holds one column
    SetEntry(arMatrix, 0, 1.0f - (fYY + fZZ), fXY + fWZ, fXZ - fWY);
    SetEntry(arMatrix, 1, fXY - fWZ, 1.0f - (fXX + fZZ), fYZ + fWX);
    SetEntry(arMatrix, 2, fXZ + fWY, fYZ - fWX, 1.0f - (fXX + fYY));
}

class NiNode;
class NiAVObject;

class NiUpdateData {
public:
    NiUpdateData() : fTime(0.0f), pCamera(0), context(0), FadeNodeDepth(0) {}

private:
    float fTime;
    const NiAVObject* pCamera;
    void* context;
    uint32_t FadeNodeDepth;
};

class NiAVObject : public NiRefObject {
public:
    void Update(NiUpdateData& update);

    void* m_kName;
    NiTimeController* m_spControllers;
    NiExtraData** pExtra;
    NiNode* m_pkParent;
    NiMatrix3 localRotate;     // 0x30
    NiPoint3 localTranslate;   // 0x60
    float m_kLocal_m_fScale;          // 0x6c
};

class NiNode : public NiAVObject {};

// ---- weapons ----
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long iRefCount;   // 0x8
};

// the object at TESObjectWEAP::InstanceData+0x98 (not the zoom data, which GetIronSightFOV reads at +0x90): its float at
// +0x20 is a sighted-transition time that falls back to fIronSightsAnimSec (name reasoned, not from the PDB)
class WeaponSightsData {
public:
    char cPad000[0x20];
    float fSightedTransitionSec;   // 0x20
};

class TESObjectWEAP {
public:
    struct InstanceData : public TBO_InstanceData {
    public:
        char cPad010[0x88];
        WeaponSightsData* pSightsData;   // 0x98
    };

    float GetIronSightFOV(const InstanceData* apInstance) const;
    float CalcSightsAdjustedFOV(float afFOV, const InstanceData* apInstance) const;
    static float QDefaultFOVMult();

    char cPad000[0x198];
    InstanceData weaponData;   // 0x198
};

template <class T>
class BGSObjectInstanceT {
public:
    ~BGSObjectInstanceT()
    {
        TBO_InstanceData* pData = spInstanceData;
        if (pData && !_InterlockedDecrement(&pData->iRefCount))
            delete pData;
    }

    T* pObject;                                   // 0x0
    typename T::InstanceData* spInstanceData;     // 0x8
};


// ---- actors ----
class MagicItem;
class MovementControllerNPC {
public:
    bool GetControlsDriven() const;
};

class Actor {
public:
    bool IsAttacking(BGSEquipIndex aIndex) const;
    bool GetBlocking() const;
    bool IsCasting(MagicItem* apItem);
    const BSTSmartPointer<MovementControllerNPC>& QMovementControllerNPC() const;
    bool IsOnMovingObject(bool abCheckParent) const;
    bool IsOnMount() const;
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex aIndex) const;

    bool IsInIronSights() const { return nGunState == 6 || nGunState == 8; }

    char cPad000[0xd0];
    NiPoint3 kLocation;      // 0xd0
    char cPad0DC[0x54];
    unsigned int uiState0;   // 0x130
    unsigned int bReanimating : 1;   // 0x134
    unsigned int nWeaponState : 3;
    unsigned int bWantBlocking : 1;
    unsigned int bFlightBlocked : 1;
    unsigned int nRecoil : 2;
    unsigned int bAllowFlying : 1;
    unsigned int bStaggered : 1;
    unsigned int bInWrongProcessLevel : 1;
    unsigned int nStance : 3;
    unsigned int nGunState : 4;
};

class PlayerCharacter : public Actor {
public:
    void Update1stPersonLights(NiPoint3& arOffset);
    void UpdateISM(unsigned short ausIndex, float afStrength);
};


class TESCameraState;

class TESCamera {
public:
    virtual ~TESCamera();
    bool GetCameraRoot(NiPointer<NiNode>& root);
};

class PlayerCamera : public TESCamera {
public:
    void UpdateTargetLooking();
    NiQuaternion ApplyCameraShake(const NiQuaternion& arRotation);
    float GetDefaultFOV() const;
    void SetFOVAdjust(float afTarget, float afSpeed);

    char cPad008[0x160];
    float fWorldFOV;           // 0x168
    float f1stPersonFOV;       // 0x16c
    float fFOVAdjustCurrent;   // 0x170
    float fFOVAdjustTarget;    // 0x174
    float fFOVAdjustPerSec;    // 0x178
    float fFOVAnimatorAdjust;  // 0x17c
};

class TESCameraState {
public:
    virtual ~TESCameraState();
    virtual void UnresolvedSlot01();
    virtual void UnresolvedSlot02();
    virtual void UnresolvedSlot03();
    virtual void UnresolvedSlot04();
    virtual void UnresolvedSlot05();
    virtual void UnresolvedSlot06();
    virtual void UnresolvedSlot07();
    virtual void UnresolvedSlot08();
    virtual void Begin();
    virtual void End();
    virtual void Update(BSTSmartPointer<TESCameraState>& nextState);
    virtual void GetRotation(NiQuaternion& rotation);
    virtual void GetTranslation(NiPoint3& translation);

protected:
    bool inputEventHandlingEnabled;
    uint32_t refCount;
    uint64_t uiUnk10;
    TESCamera* camera;
    uint32_t stateID;
};

extern VATS* BSTSingletonSDMBase_pinstanceS_VATS;              // VATS::pinstanceS
extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;      // PlayerCamera::pinstanceS
// the player singleton: an 8-byte pointer wrapper (as in the matched PlayerCamera functions)
struct PlayerPointer {
    operator PlayerCharacter*() const { return pPlayer; }
    PlayerCharacter* operator->() const { return pPlayer; }
    PlayerCharacter* pPlayer;   // 0x0
};
extern PlayerPointer pPlayer_2;
extern float appTimer_fDelta;              // the frame delta
extern const BGSEquipIndex BGSEquipIndex_INVALID;
extern BGSEquipIndex BGSEquipIndex_DEFAULT;
extern float BSSceneGraph_fDefault1stPersonFOV_uValue_str;              // fDefault1stPersonFOV:Display
extern const NiPoint3 NiPoint3_ZERO;     // NiPoint3::ZERO
extern float f1stDampeningResetValue;              // f1stDampeningResetValue
extern float fMaxMovementVelocityToDampen;              // fMaxMovementVelocityToDampen
extern float fDampeningRampSpeed;              // fDampeningRampSpeed
extern const float TESObjectWEAP_fDefaultSightedTransitionSeconds;        // a const float (0.25) in TESObjectWEAP.cpp's data, next to its vftables: the sighted-transition default

extern SettingT<INISettingCollection> f1stPitchOffsetTarget_G;
extern SettingT<INISettingCollection> f1stHorzDampeningSpringConstant_G;
extern SettingT<INISettingCollection> f1stHorzDampeningVelocityDampening_G;
extern SettingT<INISettingCollection> f1stVertDampeningSpringConstant_G;
extern SettingT<INISettingCollection> f1stVertDampeningVelocityDampening_G;
extern SettingT<GameSettingCollection> fIronSightsAnimSec;

template <class T>
inline T NiClamp(T tValue, T tLow, T tHigh)
{
    if (tValue > tHigh)
        return tHigh;
    if (tValue < tLow)
        return tLow;
    return tValue;
}

class FirstPersonState : public TESCameraState {
public:
    virtual void Update(BSTSmartPointer<TESCameraState>& nextState);

protected:
    void UpdateSittingRotation();
    float GetInitialPitchOffsetMult();
    void CalculatePitchOffsetMult(float afTarget);
    void UpdatePitchOffset();

    NiPoint3 LastPosition;             // 0x28
    NiPoint3 LastFrameSpringVelocity;  // 0x34
    NiPoint3 DampeningOffset;          // 0x40
    NiAVObject* p1stPersonCameraObj;   // 0x50
    NiNode* p1stPersonFOVControl;      // 0x58
    float fSittingRotation;            // 0x60
    float fSittingPitch;               // 0x64
    float fCurrPitchOffsetMult;        // 0x68
    float fPrevPitchOffsetMult;        // 0x6c
    float fCurrentPitchOffset;         // 0x70
    float fTargetPitchOffset;          // 0x74
    float fIronSightsAnim;             // 0x78
    float DampeningWeight;             // 0x7c
    bool bCameraOverride;              // 0x80
    bool bCameraPitchOverride;         // 0x81
    bool bIsOffsettingPitch;           // 0x82
    bool bTogglePOVPressRegistered;    // 0x83
    bool bPrevInIronSights;            // 0x84
};

// src: PC_PDB_2019 0x141243220
void FirstPersonState::Update(BSTSmartPointer<TESCameraState>&)
{
    static_cast<PlayerCamera*>(camera)->UpdateTargetLooking();
    UpdateSittingRotation();

    if (BSTSingletonSDMBase_pinstanceS_VATS->eMode == 0) {
        if (!bCameraPitchOverride && !pPlayer_2->IsAttacking(BGSEquipIndex_INVALID) && !pPlayer_2->GetBlocking() && !pPlayer_2->IsCasting(0)) {
            if (!bIsOffsettingPitch) {
                bIsOffsettingPitch = true;
                fPrevPitchOffsetMult = fCurrPitchOffsetMult = GetInitialPitchOffsetMult();
            }
            const float ftargetOffset = f1stPitchOffsetTarget_G.uValue.f;
            if (fCurrPitchOffsetMult < ftargetOffset * 0.99f || fCurrPitchOffsetMult > ftargetOffset * 1.01f)
                CalculatePitchOffsetMult(ftargetOffset);
        } else {
            if (bIsOffsettingPitch) {
                bIsOffsettingPitch = false;
                fPrevPitchOffsetMult = fCurrPitchOffsetMult = GetInitialPitchOffsetMult();
            }
            if (fCurrPitchOffsetMult < 0.99f || fCurrPitchOffsetMult > 1.01f)
                CalculatePitchOffsetMult(1.0f);
        }
    }

    BSTSingletonSDMBase_pinstanceS_PlayerCamera->fWorldFOV = BSSceneGraph_fDefault1stPersonFOV_uValue_str;
    UpdatePitchOffset();

    NiPoint3 newPosition;
    GetTranslation(newPosition);
    NiQuaternion newRotation;
    GetRotation(newRotation);

    float fHorzSpring = 0.0f;
    const NiPoint3 kPlayerPos = pPlayer_2->kLocation;
    const NiPoint3 kDelta = LastPosition - kPlayerPos;
    const bool doReset = sqrtf(kDelta.x * kDelta.x + kDelta.y * kDelta.y + kDelta.z * kDelta.z) > f1stDampeningResetValue;
    const bool bControlsDriven = pPlayer_2->QMovementControllerNPC() && pPlayer_2->QMovementControllerNPC()->GetControlsDriven();
    const float fdeltaSeconds = appTimer_fDelta;

    float fWeight;
    if (!pPlayer_2->IsOnMovingObject(false) && !pPlayer_2->IsOnMount() && LastFrameSpringVelocity.Length() <= fMaxMovementVelocityToDampen && !bCameraOverride && bControlsDriven) {
        fWeight = DampeningWeight + fDampeningRampSpeed * fdeltaSeconds;
        if (fWeight >= 1.0f)
            fWeight = 1.0f;
    } else {
        fWeight = DampeningWeight - fDampeningRampSpeed * fdeltaSeconds;
        if (fWeight <= 0.0f)
            fWeight = 0.0f;
    }
    DampeningWeight = fWeight;

    NiPoint3 kOffset;
    if (doReset) {
        kOffset = NiPoint3_ZERO;
    } else {
        fHorzSpring = powf(f1stHorzDampeningSpringConstant_G.uValue.f, fdeltaSeconds);
        kOffset = (kDelta * fHorzSpring + LastFrameSpringVelocity * (f1stHorzDampeningVelocityDampening_G.uValue.f * fdeltaSeconds)) * fWeight;
        kOffset.z = (kDelta.z * powf(f1stVertDampeningSpringConstant_G.uValue.f, fdeltaSeconds) + f1stVertDampeningVelocityDampening_G.uValue.f * fdeltaSeconds * LastFrameSpringVelocity.z) * fWeight;
    }
    newPosition += kOffset;
    DampeningOffset = kOffset;
    LastPosition = NiPoint3(kPlayerPos.x + kOffset.x, kPlayerPos.y + kOffset.y, kPlayerPos.z + kOffset.z);
    LastFrameSpringVelocity = (!doReset && fdeltaSeconds != 0.0f) ? NiPoint3((kOffset.x - kDelta.x) / fdeltaSeconds, (kOffset.y - kDelta.y) / fdeltaSeconds, (kOffset.z - kDelta.z) / fdeltaSeconds) : NiPoint3_ZERO;

    pPlayer_2->Update1stPersonLights(DampeningOffset);
    newRotation = static_cast<PlayerCamera*>(camera)->ApplyCameraShake(newRotation);
    static_cast<PlayerCamera*>(camera)->fFOVAnimatorAdjust = 0.0f;

    BGSObjectInstanceT<TESObjectWEAP> weapon = pPlayer_2->GetCurrentWeapon(BGSEquipIndex_DEFAULT);
    const float fFOVMult = weapon.pObject ? weapon.pObject->GetIronSightFOV(weapon.spInstanceData) : TESObjectWEAP::QDefaultFOVMult();
    float ftransitionSec = 0.0f;
    if (weapon.pObject)
        ftransitionSec = (weapon.spInstanceData && weapon.spInstanceData->pSightsData) ? weapon.spInstanceData->pSightsData->fSightedTransitionSec
                 : (weapon.pObject->weaponData.pSightsData ? weapon.pObject->weaponData.pSightsData->fSightedTransitionSec : TESObjectWEAP_fDefaultSightedTransitionSeconds);
    if (ftransitionSec <= 0.0f)
        ftransitionSec = fIronSightsAnimSec.uValue.f;

    const bool bDefaultFOV = fFOVMult == TESObjectWEAP::QDefaultFOVMult() || fFOVMult == 0.0f;
    const bool bweaponAdjustedFOV = fIronSightsAnim > 0.0f && fabs(static_cast<PlayerCamera*>(camera)->fFOVAdjustCurrent) > 0.0f;

    if (!bDefaultFOV && pPlayer_2->IsInIronSights()) {
        const float fDefaultFOV = BSTSingletonSDMBase_pinstanceS_PlayerCamera->GetDefaultFOV();
        static_cast<PlayerCamera*>(camera)->SetFOVAdjust(weapon.pObject->CalcSightsAdjustedFOV(fDefaultFOV, weapon.spInstanceData) - fDefaultFOV, ftransitionSec);
    } else if (!pPlayer_2->IsInIronSights() && bPrevInIronSights && bweaponAdjustedFOV) {
        static_cast<PlayerCamera*>(camera)->SetFOVAdjust(0.0f, ftransitionSec);
    }
    bPrevInIronSights = pPlayer_2->IsInIronSights();

    const float fFrame = appTimer_fDelta;
    const float ftimeDelta = fFrame * BSTSingletonSDMBase_pinstanceS_VATS->GetPlayerUpdateMult();
    float fAnim = fIronSightsAnim + (bPrevInIronSights ? ftimeDelta / ftransitionSec : -ftimeDelta / ftransitionSec);
    fIronSightsAnim = NiClamp(fAnim, 0.0f, 1.0f);

    if (p1stPersonFOVControl && !bweaponAdjustedFOV) {
        const float fISMIndex = p1stPersonFOVControl->localTranslate.x;
        const float fISMStrength = p1stPersonFOVControl->localTranslate.y;
        static_cast<PlayerCamera*>(camera)->fFOVAnimatorAdjust = p1stPersonFOVControl->localTranslate.z;
        pPlayer_2->UpdateISM((unsigned short)fISMIndex, fISMStrength);
    }

    NiPointer<NiNode> spcameraRoot;
    if (camera->GetCameraRoot(spcameraRoot)) {
        NiMatrix3 rot;
        newRotation.ToRotation(rot);
        spcameraRoot->localRotate = rot;
        spcameraRoot->localTranslate = newPosition + pPlayer_2->kLocation;

        NiUpdateData update;
        spcameraRoot->Update(update);
    }
}
}   // namespace ns_FirstPersonState_Update
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
