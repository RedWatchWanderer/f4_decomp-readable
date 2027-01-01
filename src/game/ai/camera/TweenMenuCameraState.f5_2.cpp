// Functions of game/ai/camera/TweenMenuCameraState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint2.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "NiExtraData.h"
#include "types/NiTimeController.h"

// @f4 0x141255de0  game/ai/camera/TweenMenuCameraState.cpp:58
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer;


class NiMatrix3 {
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

void NiQuaternion_ToRotation(const NiQuaternion* apQuat, NiMatrix3& arMatrix)
{
    const float fX2 = apQuat->m_fX + apQuat->m_fX;
    const float fY2 = apQuat->m_fY + apQuat->m_fY;
    const float fZ2 = apQuat->m_fZ + apQuat->m_fZ;
    const float fWX = apQuat->m_fW * fX2;
    const float fWY = apQuat->m_fW * fY2;
    const float fWZ = apQuat->m_fW * fZ2;
    const float fXX = apQuat->m_fX * fX2;
    const float fXY = apQuat->m_fX * fY2;
    const float fXZ = apQuat->m_fX * fZ2;
    const float fYY = apQuat->m_fY * fY2;
    const float fYZ = apQuat->m_fY * fZ2;
    const float fZZ = apQuat->m_fZ * fZ2;
    arMatrix.m_pEntry[0].x = 1.0f - (fYY + fZZ);
    arMatrix.m_pEntry[0].y = fXY - fWZ;
    arMatrix.m_pEntry[0].z = fXZ + fWY;
    arMatrix.m_pEntry[1].x = fXY + fWZ;
    arMatrix.m_pEntry[1].y = 1.0f - (fXX + fZZ);
    arMatrix.m_pEntry[1].z = fYZ - fWX;
    arMatrix.m_pEntry[2].x = fXZ - fWY;
    arMatrix.m_pEntry[2].y = fYZ + fWX;
    arMatrix.m_pEntry[2].z = 1.0f - (fXX + fYY);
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

    BSFixedString m_kName;
    NiTimeController* m_spControllers;
    NiExtraData** pExtra;
    NiNode* m_pkParent;
    NiMatrix3 localRotate;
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

class PlayerCamera : public TESCamera {
public:
    void StopTweenMenuMode();
    void SetWorldFOV(const float& fov) { worldFOV = fov; }

private:
    uint64_t uiUnk38[38];   // 0x38
    float worldFOV;         // 0x168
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

protected:
    bool inputEventHandlingEnabled;
    uint32_t refCount;
    uint64_t uiUnk10;
    TESCamera* camera;
    uint32_t stateID;
};

class TweenMenuCameraState : public TESCameraState {
public:
    virtual void Update(BSTSmartPointer<TESCameraState>& nextState);

protected:
    void UpdateInterpolation();

private:
    NiQuaternion InitialRotation;
    float fInitialFOV;
    NiPoint2 CurrentAddedRot;
    NiPoint2 TargetAddedRot;
    float fCurrentAddedFOV;
    float fTargetAddedFOV;
    bool bEndingState;
};

// src: PC_PDB_2019 0x141255de0
void TweenMenuCameraState::Update(BSTSmartPointer<TESCameraState>&)
{
    UpdateInterpolation();
    static_cast<PlayerCamera*>(camera)->SetWorldFOV(fInitialFOV + fCurrentAddedFOV);

    NiQuaternion newRotation;
    GetRotation(newRotation);

    NiPointer<NiNode> spcameraRoot;
    if (camera->GetCameraRoot(spcameraRoot)) {
        NiMatrix3 newRotMatrix;
        newRotation.ToRotation(newRotMatrix);
        spcameraRoot->localRotate = newRotMatrix;

        NiUpdateData update;
        spcameraRoot->Update(update);
    }

    if (bEndingState && fCurrentAddedFOV == fTargetAddedFOV) {
        bEndingState = false;
        static_cast<PlayerCamera*>(camera)->StopTweenMenuMode();
    }
}
