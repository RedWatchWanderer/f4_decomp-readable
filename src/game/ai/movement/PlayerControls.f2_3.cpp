// Functions of game/ai/movement/PlayerControls in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "NiPoint2.h"
#include "NiPoint3A.h"
#include <math.h>

// @f4 0x140f45a90
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_PlayerControls_CalculateScreenSpaceMovement {
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140ec1700 (the MovementData prefix)
struct __declspec(align(16)) MovementData
{
    NiPoint3A MovementRotation;
    NiPoint3A RotationSpeed;
    float fMovementSpeed;
};

struct PlayerControlsMovementData : public MovementData
{
    __declspec(align(16)) NiPoint3A TargetAngle_WS;
};

class PlayerCamera
{
public:
    float Yaw() const
    {
        return *reinterpret_cast<const float*>(reinterpret_cast<const char*>(this) + 0x194);
    }
};

class BSInputDeviceManager;
extern bool BSInputDeviceManager_IsGamepadConnected(BSInputDeviceManager*);


class PlayerCharacter : public Actor
{
public:
    bool UseWalkGraph() const
    {
        typedef bool (*WalkTest)(const PlayerCharacter*);
        WalkTest const* methods = *reinterpret_cast<WalkTest const* const*>(this);
        return methods[142](this);
    }
};

namespace MovementUtils
{
    void WrapEulerAngleVector(NiPoint3A& arAngles);
}

class PlayerControls
{
public:
    enum LERP_GRAPH
    {
        LG_WALK = 0,
        LG_RUN = 1
    };
    float GetLerpGraphValue(LERP_GRAPH aeGraph, float afValue) const;
    void CalculateScreenSpaceMovement(const Actor& arActor, PlayerControlsMovementData& arNormalizedOutputData);


private:
    const NiPoint2& MoveInput() const
    {
        return *reinterpret_cast<const NiPoint2*>(reinterpret_cast<const char*>(this) + 0x44);
    }
    bool UsingGamepadSpeed() const
    {
        return reinterpret_cast<const unsigned char*>(this)[0x89] != 0;
    }
};

extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_6;   // PlayerCamera::pinstanceS
extern BSInputDeviceManager* BSTSingletonSDMBase_pinstanceS_116;   // BSInputDeviceManager::pinstanceS
extern PlayerCharacter* pPlayer_2;
extern Actor* TESObjectREFR_pPlayerRefr;   // the player
extern bool bForceFirstPersonLerpGraph_G_uValue_str;
extern const float DEG_TO_RAD_PlayerControls;   // DEG_TO_RAD
extern const float fSmallAngleS_PlayerControls;   // fSmallAngleS
extern float MaxAngleToConsiderFullInputSC_uValue_str;
extern float FirstToThirdPersonAngularScalarSC_uValue_str;
extern float real_358637bd;
extern float real_3c23d70a;
extern float real_40000000;
extern const float real_3f800000;


// src: PC_PDB_2019 0x140f45a90
void PlayerControls::CalculateScreenSpaceMovement(const Actor& arActor, PlayerControlsMovementData& arNormalizedOutputData)
{
    __declspec(align(16)) NiPoint3A currentOrientation_WS;
    // IMovementState slot 4 has no signature in the shared declaration.
    const ActorState& state = *reinterpret_cast<const ActorState*>(reinterpret_cast<const char*>(&arActor) + 0x128);
    typedef void (*GetOrientation)(const ActorState&, NiPoint3A&);
    GetOrientation const* methods = *reinterpret_cast<GetOrientation const* const*>(&state);
    methods[4](state, currentOrientation_WS);
    NiPoint2 moveInputVec = MoveInput();
    float inputLimit = real_3f800000; // Q14: retain the input limit across the heading branch
    arNormalizedOutputData.TargetAngle_WS = currentOrientation_WS;

    float fLength = sqrtf(moveInputVec.y * moveInputVec.y + moveInputVec.x * moveInputVec.x);
    if (fLength > real_358637bd)
    {
        float fInv = inputLimit / fLength;
        moveInputVec.x *= fInv;
        moveInputVec.y *= fInv;
    }
    else
    {
        moveInputVec.x = 0.0f;
        moveInputVec.y = 0.0f;
        fLength = 0.0f;
    }

    if (fLength >= real_3c23d70a)
    {
        arNormalizedOutputData.TargetAngle_WS.z = BSTSingletonSDMBase_pinstanceS_6->Yaw();
        NiPoint3 moveInputVec3;
        moveInputVec3.x = moveInputVec.x;
        moveInputVec3.y = moveInputVec.y;
        moveInputVec3.z = 0.0f;
        if (moveInputVec3.x != 0.0f || moveInputVec3.y != 0.0f)
        {
            const float heading = moveInputVec3.GetZAngleFromVector();
            inputLimit = real_3f800000; // Q14: refresh after computing the heading
            arNormalizedOutputData.TargetAngle_WS.z += heading;
        }
        MovementUtils::WrapEulerAngleVector(arNormalizedOutputData.TargetAngle_WS);
    }

    if (fLength > inputLimit)
        fLength = inputLimit;
    else if (fLength < 0.0f)
        fLength = 0.0f;

    bool bRun = bForceFirstPersonLerpGraph_G_uValue_str || (&arActor == TESObjectREFR_pPlayerRefr && !pPlayer_2->UseWalkGraph());
    float fSpeed = GetLerpGraphValue(bRun ? LG_RUN : LG_WALK, fLength);
    const float speedScale = (!BSInputDeviceManager_IsGamepadConnected(BSTSingletonSDMBase_pinstanceS_116) && !UsingGamepadSpeed())
        ? real_3f800000 : real_40000000;
    arNormalizedOutputData.fMovementSpeed = speedScale * fSpeed;
    arNormalizedOutputData.MovementRotation.x = NiPoint3::ZERO.x;
    arNormalizedOutputData.MovementRotation.y = NiPoint3::ZERO.y;
    // Q14: retain the third scalar store before the vector subtraction.
    (&arNormalizedOutputData.MovementRotation.z)[0] = NiPoint3::ZERO.z;

    {
    __declspec(align(16)) NiPoint3A desiredOrientation_BS = arNormalizedOutputData.TargetAngle_WS - currentOrientation_WS;
    MovementUtils::WrapEulerAngleVector(desiredOrientation_BS);
    float fTurn = desiredOrientation_BS.z;
    if (fabsf(fTurn) < fSmallAngleS_PlayerControls)
        fTurn = 0.0f;
    const float fMaxTurn = DEG_TO_RAD_PlayerControls * MaxAngleToConsiderFullInputSC_uValue_str;
    const float fMinTurn = -fMaxTurn;
    if (fTurn > fMaxTurn)
        fTurn = fMaxTurn;
    else if (fTurn < fMinTurn)
        fTurn = fMinTurn;
    fTurn /= fMaxTurn;
    desiredOrientation_BS.z = fabsf(fTurn) * fTurn * FirstToThirdPersonAngularScalarSC_uValue_str;
    desiredOrientation_BS.x *= fLength;
    arNormalizedOutputData.RotationSpeed = desiredOrientation_BS;
    }
}

}   // namespace ns_PlayerControls_CalculateScreenSpaceMovement
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
