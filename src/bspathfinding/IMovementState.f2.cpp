// Functions of bspathfinding/IMovementState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>
#include "enums/Movement_SPEED_DIRECTION.h"

// @f4 0x1424cb880  bspathfinding/IMovementState.cpp:172


struct MaxSpeeds {
    float speed[7][4];
    MaxSpeeds()
    {
        for (int i = 0; i < 28; ++i)
            (&speed[0][0])[i] = 0.0f;
    }
};

class IMovementState {
public:
    virtual void Slot0();
    virtual void DoGetNumericID();
    virtual void DoGetPathingLocation();
    virtual void DoGetLocation();
    virtual void DoGetEulerAngles();
    virtual float GetMovementSpeed();
    virtual void DoGetAnimationSpeed();
    virtual void DoGetCurrentSpeed();
    virtual void DoGetRotationSpeed();
    virtual void GetEulerAngles(NiPoint3& angles);
    virtual bool GetCurrentMaxSpeeds(MaxSpeeds& speeds);
public:
    bool GetCurrentWalkRunPercent(float& walkPercent, float& runPercent);
};

bool IMovementState::GetCurrentWalkRunPercent(float& arfRetWalkPercent, float& arfRetRunPercent)
{
    MaxSpeeds speeds;
    if (GetCurrentMaxSpeeds(speeds)) {
        NiPoint3 movementEuler;
        GetEulerAngles(movementEuler);

        if (movementEuler.z > 5.4977875f) {
            movementEuler.z = fmodf(movementEuler.z - -0.7853982f, 6.2831855f) - 0.7853982f;
        } else if (movementEuler.z < -0.7853982f) {
            movementEuler.z = fmodf(movementEuler.z - -0.7853982f, 6.2831855f) + 5.4977875f;
        }

        float speed = GetMovementSpeed();
        Movement::SPEED_DIRECTION dir;
        if (movementEuler.z < 0.7853982f) {
            dir = Movement::FORWARD;
            speed *= cosf(movementEuler.z);
        } else if (movementEuler.z < 2.3561945f) {
            dir = Movement::RIGHT;
            speed *= sinf(movementEuler.z);
        } else if (movementEuler.z < 3.926991f) {
            dir = Movement::BACK;
            speed = cosf(movementEuler.z) * speed * -1.0f;
        } else {
            dir = Movement::TRANSLATION;
            speed = sinf(movementEuler.z) * speed * -1.0f;
        }

        float fwalkSpeed = speeds.speed[dir][1];
        float frunSpeed = speeds.speed[dir][2];
        if (fwalkSpeed < frunSpeed) {
            if (speed < fwalkSpeed) {
                arfRetWalkPercent = speed / fwalkSpeed;
                arfRetRunPercent = 0.0f;
            } else if (speed > frunSpeed) {
                arfRetWalkPercent = 0.0f;
                arfRetRunPercent = speed / frunSpeed;
            } else {
                float t = (speed - fwalkSpeed) / (frunSpeed - fwalkSpeed);
                float w = 1.0f - t;
                arfRetRunPercent = t;
                arfRetWalkPercent = w;
            }
        } else {
            arfRetWalkPercent = 0.5f;
            arfRetRunPercent = 0.5f;
        }
        return true;
    }
    return false;
}
