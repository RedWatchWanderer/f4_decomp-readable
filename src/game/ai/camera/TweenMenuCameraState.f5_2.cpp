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
