// Functions of game/ai/movement/PlayerControls in the original source (src: PDB 1.10.155).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x140f46000
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_PlayerControlsUtils_ProcessLookControls {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
class NiPoint2 {
public:
    float x, y;
    NiPoint2() {}
    NiPoint2(float ax, float ay) : x(ax), y(ay) {}
    NiPoint2 operator*(const NiPoint2 &p) const { return NiPoint2(x * p.x, y * p.y); }
};
namespace Movement {
struct MaxSpeeds {
    MaxSpeeds() {
        for (int i = 0; i < 7; ++i)
            for (int j = 0; j < 4; ++j)
                speeds[i][j] = 0.0f;
    }
    float speeds[7][4];
};
}
class IMovementState {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual bool GetMaxSpeeds(Movement::MaxSpeeds &) const;
    void GetMaxRotationSpeed(const Movement::MaxSpeeds &, NiPoint3 &) const;
};
class PlayerCharacter {
public:
    char pad[0x128];
    IMovementState movementState;
};
class PlayerControls {
public:
    char pad[0x254];
    NiPoint2 lookInputOffset;
    void ProcessLookInput(NiPoint2 &arInput, NiPoint2 *apLookNormalized);
};
class BSInputDeviceManager;
extern bool BSInputDeviceManager_QUsingGamepad(const BSInputDeviceManager *self);
namespace BSSpring {
template <class T> class SpringState {
public:
    T Position, Velocity;
    float fSpringConstant;
    void Simulate(float afTimeDeltaSec, const T &arTarget);
};
}
struct PlayerControlsData {
    void *unk00;
    NiPoint2 lookInput;
    NiPoint2 lookNormalized;
    char pad18[0x10];
    BSSpring::SpringState<NiPoint3> lookSpring;
};
extern PlayerControls *BSTSingletonSDMBase_pinstanceS_85;
extern BSInputDeviceManager *BSTSingletonSDMBase_pinstanceS_116;
extern PlayerCharacter *pPlayer_2;
extern NiPoint3 NiPoint3_INFINITY_POINT3;
extern float fGamepadLookMaxRotationSpring_uValue_str;
extern float appTimer_fRealTimeDelta;

static inline void CopyPoint(NiPoint3 &arTo, const NiPoint3 &arFrom) {
  arTo.x = arFrom.x;
  arTo.y = arFrom.y;
  arTo.z = arFrom.z;
}
namespace PlayerControlsUtils {
// src: PC_PDB_2019 0x140f46000
void ProcessLookControls(PlayerControlsData &arData)
{
    float offsetX = BSTSingletonSDMBase_pinstanceS_85->lookInputOffset.x;
    float offsetY = BSTSingletonSDMBase_pinstanceS_85->lookInputOffset.y;
    arData.lookInput.x += offsetX;
    arData.lookInput.y += offsetY;
    BSTSingletonSDMBase_pinstanceS_85->ProcessLookInput(arData.lookInput, &arData.lookNormalized);
    if (BSInputDeviceManager_QUsingGamepad(BSTSingletonSDMBase_pinstanceS_116)) {
        Movement::MaxSpeeds maxSpeeds;
        pPlayer_2->movementState.GetMaxSpeeds(maxSpeeds);
        NiPoint3 rotationSpeeds;
        pPlayer_2->movementState.GetMaxRotationSpeed(maxSpeeds, rotationSpeeds);
        if (rotationSpeeds.x > 0.0f && rotationSpeeds.z > 0.0f) {
            if (NiPoint3_INFINITY_POINT3 == arData.lookSpring.Position)
                CopyPoint(arData.lookSpring.Position, rotationSpeeds);
            arData.lookSpring.fSpringConstant = fGamepadLookMaxRotationSpring_uValue_str;
            arData.lookSpring.Simulate(appTimer_fRealTimeDelta, rotationSpeeds);
            float pitch = arData.lookSpring.Position.z / rotationSpeeds.z;
            float yaw = arData.lookSpring.Position.x / rotationSpeeds.x;
            if (pitch > 1.0f)
                pitch = 1.0f;
            if (yaw > 1.0f)
                yaw = 1.0f;
            arData.lookInput = arData.lookInput * NiPoint2(pitch, yaw);
        }
    }
}
}
}   // namespace ns_PlayerControlsUtils_ProcessLookControls
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
