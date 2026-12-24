// Functions of game/ai/PlayerCharacter in the original source (src: PDB 1.10.155).
#define NIPOINT2_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint2.h"
#include "Actor.h"

// @f4 0x140ea2710
#pragma push_macro("NIPOINT2_SPECIAL_MEMBERS")
namespace ns_PlayerCharacter_UpdateDialogueRotation {
#define NIPOINT2_SPECIAL_MEMBERS

inline NiPoint2 operator-(const NiPoint2& l, const NiPoint2& r)
{
    NiPoint2 v(l);
    v -= r;
    return v;
}
inline NiPoint2 operator*(const NiPoint2& p, float scale)
{
    NiPoint2 v(p);
    v.x *= scale;
    v.y *= scale;
    return v;
}
inline NiPoint2 operator+(const NiPoint2& l, const NiPoint2& r)
{
    NiPoint2 v(l);
    v.x += r.x;
    v.y += r.y;
    return v;
}

class EaseOutInterpolator;
class GetCurrentPositionFunctor;
template <class T, class Ease, class Position>
class BSTInterpolator
{
    friend class PlayerCharacter;
protected:
    float GetInterpolationValue();
};

// DialogueRotationInterp: the instance, endpoints, and completion flag.
extern BSTInterpolator<NiPoint2, EaseOutInterpolator, GetCurrentPositionFunctor> DialogueRotationInterp_2;
extern NiPoint2 DialogueRotationInterp_Start_x;
extern NiPoint2 DialogueRotationInterp_Finish_x;
extern bool DialogueRotationInterp_bFinished;

class TESCameraState
{
public:
    unsigned int QID() const
    {
        return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x20);
    }
};
class PlayerCamera
{
    friend class PlayerCharacter;
    bool QCameraEquals(unsigned int state) const;
public:
    void ModFreeRotation(const NiPoint2& delta);
    void SetSittingRotation(float angle);
    float GetCameraHeading() const
    {
        return *reinterpret_cast<const float*>(reinterpret_cast<const char*>(this) + 0x194);
    }
    bool IsFreeRotation() const
    {
        const TESCameraState* state = CurrentState();
        return state ? state->QID() >= 8 : false;
    }
    const TESCameraState* CurrentState() const
    {
        return *reinterpret_cast<TESCameraState* const*>(reinterpret_cast<const char*>(this) + 0x28);
    }
};
class MenuTopicManager
{
public:
    void ResetInputLayer();
};
extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_6;
extern MenuTopicManager* BSTSingletonSDMBase_pinstanceS_7;

// Shared Actor layout; the following members are not declared in it yet.
extern float Actor_GetLooking(const Actor* actor);  // Actor::GetLooking
extern void Actor_SetHeading_float(Actor* actor, float heading);  // Actor::SetHeading
extern void Actor_SetLooking(Actor* actor, float looking);  // Actor::SetLooking

class PlayerCharacter : public Actor
{
public:
    void UpdateDialogueRotation();
    unsigned GetSitSleepState() const
    {
        typedef unsigned (*QueryState)(const ActorState*);
        // The sit/sleep query belongs to the movement base, whose slot 36
        // is unresolved in the shared declaration.
        const ActorState& state = *reinterpret_cast<const ActorState*>(
            reinterpret_cast<const char*>(this) + 0x128);
        return (*reinterpret_cast<QueryState* const*>(&state))[36](&state);
    }
    float GetHeading() const
    {
        typedef float (*QueryAngle)(const Actor*);
        return (*reinterpret_cast<QueryAngle* const*>(this))[199](this);
    }
};

// src: PC_PDB_2019 0x140ea2710
void PlayerCharacter::UpdateDialogueRotation()
{
    if (!DialogueRotationInterp_bFinished)
    {
        float fHeading = BSTSingletonSDMBase_pinstanceS_6->GetCameraHeading();
        Actor_GetLooking(this);

        float fInterpolation = DialogueRotationInterp_2.GetInterpolationValue();
        NiPoint2 diff;
        NiPoint2 start;
        diff = DialogueRotationInterp_Finish_x;
        start = DialogueRotationInterp_Start_x;
        diff = diff - start;
        diff = diff * fInterpolation;
        diff = diff + start;
        NiPoint2 newRotation = diff;

        if (GetSitSleepState() == 0)
        {
            Actor_SetHeading_float(this, diff.x);
            Actor_SetLooking(this, diff.y);
        }
        else if (BSTSingletonSDMBase_pinstanceS_6->QCameraEquals(0))
        {
            PlayerCamera* camera = BSTSingletonSDMBase_pinstanceS_6;
            camera->SetSittingRotation(diff.x - GetHeading());
            Actor_SetLooking(this, diff.y);
        }
        else
        {
            PlayerCamera* camera = BSTSingletonSDMBase_pinstanceS_6;
            if (camera->IsFreeRotation())
            {
                diff = newRotation;
                diff.x -= fHeading;
                diff.y = 0.0f;
                camera->ModFreeRotation(diff);
            }
        }
    }
    else
    {
        BSTSingletonSDMBase_pinstanceS_7->ResetInputLayer();
    }
}
}   // namespace ns_PlayerCharacter_UpdateDialogueRotation
#pragma pop_macro("NIPOINT2_SPECIAL_MEMBERS")
