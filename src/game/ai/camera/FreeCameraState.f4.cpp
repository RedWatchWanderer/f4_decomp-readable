// Functions of game/ai/camera/FreeCameraState in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint2.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "Setting.h"
#include "NiPointer.h"
#include "NiExtraData.h"
#include "types/NiTimeController.h"

// @f4 0x1412453d0  game/ai/camera/FreeCameraState.cpp:84
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#define NIPOINT3COPY_SPECIAL_MEMBERS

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
    NiMatrix3 localRotate;     // 0x30
    NiPoint3 localTranslate;   // 0x60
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

protected:
    bool inputEventHandlingEnabled;
    uint32_t refCount;
    uint64_t uiUnk10;
    TESCamera* camera;
    uint32_t stateID;
    uint32_t uiUnk24;
};


template <class T>
class BSTPoint2 {
public:
    BSTPoint2& operator=(const BSTPoint2& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        return *this;
    }

    T x, y;
};

extern BSTPoint2<float> BSTPoint2_float_BSTPointDefaultOps_float_ZERO;

class UI;
extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;

class UI {
public:
    static UI* GetSingleton() { return BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer; }
    bool GetMenuOpen(const BSFixedString& arName);
};

namespace InterfaceStrings {
    const BSFixedString& QConsole();
}

class FreeCameraState : public TESCameraState {
public:
    virtual void Update(BSTSmartPointer<TESCameraState>& nextState);

protected:
    void UpdateMovement();

    NiPoint3 Translation;                 // 0x28
    BSTPoint2<float> Rotation;            // 0x34
    BSTPoint2<float> UpDown;              // 0x3c
    BSTPoint2<float> LeftThumbstick;      // 0x44
    BSTPoint2<float> RightThumbstick;     // 0x4c
    short iWorldZDirection;               // 0x54
    bool bRunInput;                       // 0x56
    bool bLockToZPlane;                   // 0x57
};

// src: PC_PDB_2019 0x1412453d0
void FreeCameraState::Update(BSTSmartPointer<TESCameraState>&)
{
    if (UI::GetSingleton()->GetMenuOpen(InterfaceStrings::QConsole())) {
        iWorldZDirection = 0;
        UpDown = BSTPoint2_float_BSTPointDefaultOps_float_ZERO;
    }
    UpdateMovement();

    NiQuaternion newRotation;
    GetRotation(newRotation);
    NiPoint3 newPosition;
    GetTranslation(newPosition);

    NiPointer<NiNode> spcameraRoot;
    if (camera->GetCameraRoot(spcameraRoot)) {
        NiMatrix3 newRotMatrix;
        newRotation.ToRotation(newRotMatrix);
        spcameraRoot->localRotate = newRotMatrix;
        spcameraRoot->localTranslate = newPosition;

        NiUpdateData update;
        spcameraRoot->Update(update);
    }
}
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x142beebc0
// src: PC_PDB_2019 0x142ac3630: fFreeCameraRotationSpeed_G. One definition, two functions: its dynamic initializer 0x142ac3630 and its atexit
// destructor 0x142beebc0.
SettingT<INISettingCollection> fFreeCameraRotationSpeed_G("fFreeCameraRotationSpeed:Camera", 3.0f);

// @f4 0x142beec00
// src: PC_PDB_2019 0x142ac36a0: fFreeCameraRunSpeed_G. One definition, two functions: its dynamic initializer 0x142ac36a0 and its atexit
// destructor 0x142beec00.
SettingT<INISettingCollection> fFreeCameraRunSpeed_G("fFreeCameraRunSpeed:Camera", 2.0f);

// @f4 0x142beec40
// src: PC_PDB_2019 0x142ac3710: fFreeCameraTranslationSpeed_G. One definition, two functions: its dynamic initializer 0x142ac3710 and its atexit
// destructor 0x142beec40.
SettingT<INISettingCollection> fFreeCameraTranslationSpeed_G("fFreeCameraTranslationSpeed:Camera", 20.0f);

// @f4 0x142beec80
// src: PC_PDB_2019 0x142ac3780: fFreeCameraTriggerDeadzone_G. One definition, two functions: its dynamic initializer 0x142ac3780 and its atexit
// destructor 0x142beec80.
SettingT<INISettingCollection> fFreeCameraTriggerDeadzone_G("fFreeCameraTriggerDeadzone:Camera", 0.1f);
