// Functions of bspathfinding/IMovementState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>

// @f4 0x1424cb880  bspathfinding/IMovementState.cpp:172

extern float real_407b53d2;
extern float real_40afede0;
extern float real_bf490fdb;
extern float real_40c90fdb;
extern float real_3f490fdb;
extern float real_4016cbe4;
extern float real_bf800000;
extern float real_3f800000;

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

        if (movementEuler.z > real_40afede0) {
            movementEuler.z = fmodf(movementEuler.z - real_bf490fdb, real_40c90fdb) - real_3f490fdb;
        } else if (movementEuler.z < real_bf490fdb) {
            movementEuler.z = fmodf(movementEuler.z - real_bf490fdb, real_40c90fdb) + real_40afede0;
        }

        float speed = GetMovementSpeed();
        int dir;
        if (movementEuler.z < real_3f490fdb) {
            dir = 2;
            speed *= cosf(movementEuler.z);
        } else if (movementEuler.z < real_4016cbe4) {
            dir = 1;
            speed *= sinf(movementEuler.z);
        } else if (movementEuler.z < real_407b53d2) {
            dir = 3;
            speed = cosf(movementEuler.z) * speed * real_bf800000;
        } else {
            dir = 0;
            speed = sinf(movementEuler.z) * speed * real_bf800000;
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
                float w = real_3f800000 - t;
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
