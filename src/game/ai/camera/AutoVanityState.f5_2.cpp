// Functions of game/ai/camera/AutoVanityState in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint2.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <math.h>
#include "NiPointer.h"
#include "NiExtraData.h"
#include "types/NiTimeController.h"

// @f4 0x141241c90  game/ai/camera/AutoVanityState.cpp:80
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#define NIPOINT3COPY_SPECIAL_MEMBERS

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer;


class NiMatrix3 {
public:
    struct Row {
        float x, y, z, w;
    };
    NiMatrix3& operator=(const NiMatrix3& other)
    {
        m_pEntry[0].x = other.m_pEntry[0].x; m_pEntry[0].y = other.m_pEntry[0].y; m_pEntry[0].z = other.m_pEntry[0].z; m_pEntry[0].w = other.m_pEntry[0].w;
        m_pEntry[1].x = other.m_pEntry[1].x; m_pEntry[1].y = other.m_pEntry[1].y; m_pEntry[1].z = other.m_pEntry[1].z; m_pEntry[1].w = other.m_pEntry[1].w;
        m_pEntry[2].x = other.m_pEntry[2].x; m_pEntry[2].y = other.m_pEntry[2].y; m_pEntry[2].z = other.m_pEntry[2].z; m_pEntry[2].w = other.m_pEntry[2].w;
        return *this;
    }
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
    NiUpdateData() : fTime(0.0f), camera(0), context(0), FadeNodeDepth(0) {}

private:
    float fTime;
    const NiAVObject* camera;
    void* context;
    uint32_t FadeNodeDepth;
};

class NiAVObject : public NiRefObject {
public:
    void Update(NiUpdateData& update);

    BSFixedString m_kName;
    NiTimeController* m_spControllers;
    NiExtraData** pExtra;
    NiNode* m_pkParent;
    NiMatrix3 localRotate;     // 0x30
    NiPoint3 localTranslate;   // 0x60
    float m_kLocal_m_fScale;          // 0x6c
    NiMatrix3 m_kWorld_m_Rotate;     // 0x70
    NiPoint3 worldTranslate;   // 0xa0
};

class NiNode : public NiAVObject {};

class TESCameraState;

class TESCamera {
public:
    virtual ~TESCamera();
    bool GetCameraRoot(NiPointer<NiNode>& root);

protected:
    NiPoint2 rotation;
    NiPoint3 translation;
    float fZoomInput;
    NiNode* spCameraRoot;
    TESCameraState* spCurrentState;
    bool bEnabled;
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

public:
    bool inputEventHandlingEnabled;
    uint32_t refCount;
    uint64_t uiUnk10;
    TESCamera* camera;
    uint32_t stateID;
    uint32_t uiUnk24;
};


extern float fAutoVanityIncrement_G_uValue_str;
extern float appTimer_fDelta;
extern const float TWOPI_AutoVanityState;

class AutoVanityState;

class Actor {
public:
    NiAVObject* Get3D(bool abBackOnly) const;   // TESObjectREFR::Get3D (virtual, +0x458 in the game)
    float GetEyeLevel() const;
    void DecRefCount();                         // BSHandleRefObject (at +0x20)
};

class PlayerCamera : public TESCamera {
public:
    bool GetCameraTarget(NiPointer<Actor>& arTarget) const;
    bool ApplyCameraCaster(const NiPoint3& arOrigin, NiPoint3& arPosition, Actor*& arpHitActor, NiPoint3* apHitNormal);
    void CollideAndFadeOutActor(NiPoint3& arPosition, Actor*& arpActor, bool abFade);
};

extern NiPoint3 NiPoint3_ZERO;   // NiPoint3::ZERO
extern Actor* TESObjectREFR_pPlayerRefr;     // the player
extern float fDefaultAutoVanityZoom_G_uValue_str;
extern float fVertibirdAutoVanityZoom_G_uValue_str;

// AutoVanityState::GetTranslation (out of line in the game). Defined here so the compiler sees its body:
// it reads the rotation and passes the translation on to the PlayerCamera.
void AutoVanityState_GetTranslation_NiMatrix3(const TESCameraState* apState, NiPoint3& arTranslation, const NiMatrix3& arRotation)
{
    PlayerCamera* pCamera = static_cast<PlayerCamera*>(apState->camera);
    NiPointer<Actor> spTarget;
    if (!pCamera->GetCameraTarget(spTarget)) {
        arTranslation = NiPoint3_ZERO;
        return;
    }

    NiPointer<NiAVObject> sp3D = spTarget->Get3D(false);
    if (!sp3D)
        return;

    arTranslation = sp3D->worldTranslate;
    arTranslation.z += spTarget->GetEyeLevel();
    const NiPoint3 kOrigin = arTranslation;

    NiPoint3 kOffset = NiPoint3_ZERO;
    if (spTarget == TESObjectREFR_pPlayerRefr)
        kOffset.y -= fDefaultAutoVanityZoom_G_uValue_str;
    else
        kOffset.y -= fVertibirdAutoVanityZoom_G_uValue_str;

    arTranslation.x = kOrigin.x + (arRotation.m_pEntry[0].x * kOffset.x + arRotation.m_pEntry[1].x * kOffset.y + arRotation.m_pEntry[2].x * kOffset.z);
    arTranslation.y = kOrigin.y + (arRotation.m_pEntry[0].y * kOffset.x + arRotation.m_pEntry[1].y * kOffset.y + arRotation.m_pEntry[2].y * kOffset.z);
    arTranslation.z = kOrigin.z + (arRotation.m_pEntry[0].z * kOffset.x + arRotation.m_pEntry[1].z * kOffset.y + arRotation.m_pEntry[2].z * kOffset.z);

    Actor* pHitActor = 0;
    pCamera->ApplyCameraCaster(kOrigin, arTranslation, pHitActor, 0);
    pCamera->CollideAndFadeOutActor(arTranslation, pHitActor, true);
}

class AutoVanityState : public TESCameraState {
public:
    virtual void Update(BSTSmartPointer<TESCameraState>& nextState);

protected:
    void GetTranslation(NiPoint3& arTranslation, const NiMatrix3& arRotation) const { AutoVanityState_GetTranslation_NiMatrix3(this, arTranslation, arRotation); }

    float fAutoVanityRot;   // 0x28
};

// src: PC_PDB_2019 0x141241c90
void AutoVanityState::Update(BSTSmartPointer<TESCameraState>&)
{
    NiQuaternion newRotation;
    GetRotation(newRotation);
    NiMatrix3 newRotMatrix;
    newRotation.ToRotation(newRotMatrix);
    NiPoint3 newPosition;
    GetTranslation(newPosition, newRotMatrix);

    NiPointer<NiNode> spcameraRoot;
    if (camera->GetCameraRoot(spcameraRoot)) {
        spcameraRoot->localRotate = newRotMatrix;
        spcameraRoot->localTranslate = newPosition;

        NiUpdateData update;
        spcameraRoot->Update(update);
    }

    const float fMax = TWOPI_AutoVanityState;
    const float fDelta = appTimer_fDelta * fAutoVanityIncrement_G_uValue_str;
    if (fMax >= 0.0f) {
        fAutoVanityRot -= fDelta;
        if (fAutoVanityRot > fMax)
            fAutoVanityRot = fmodf(fAutoVanityRot, fMax);
        else if (fAutoVanityRot < 0.0f)
            fAutoVanityRot = fmodf(fAutoVanityRot, fMax) + fMax;
    } else {
        fAutoVanityRot -= fDelta;
    }
}
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
