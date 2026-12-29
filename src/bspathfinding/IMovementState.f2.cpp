// Functions of bspathfinding/IMovementState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>

// @f4 0x1424cb880
namespace ns_IMovementState_GetCurrentWalkRunPercent {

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
};

bool IMovementState_GetCurrentWalkRunPercent(IMovementState* self, float& walkPercent, float& runPercent)
{
    MaxSpeeds speeds;
    if (self->GetCurrentMaxSpeeds(speeds)) {
        NiPoint3 euler;
        self->GetEulerAngles(euler);

        if (euler.z > real_40afede0) {
            euler.z = fmodf(euler.z - real_bf490fdb, real_40c90fdb) - real_3f490fdb;
        } else if (euler.z < real_bf490fdb) {
            euler.z = fmodf(euler.z - real_bf490fdb, real_40c90fdb) + real_40afede0;
        }

        float speed = self->GetMovementSpeed();
        int index;
        if (euler.z < real_3f490fdb) {
            index = 2;
            speed *= cosf(euler.z);
        } else if (euler.z < real_4016cbe4) {
            index = 1;
            speed *= sinf(euler.z);
        } else if (euler.z < real_407b53d2) {
            index = 3;
            speed = cosf(euler.z) * speed * real_bf800000;
        } else {
            index = 0;
            speed = sinf(euler.z) * speed * real_bf800000;
        }

        float low = speeds.speed[index][1];
        float high = speeds.speed[index][2];
        if (low < high) {
            if (speed < low) {
                walkPercent = speed / low;
                runPercent = 0.0f;
            } else if (speed > high) {
                walkPercent = 0.0f;
                runPercent = speed / high;
            } else {
                float t = (speed - low) / (high - low);
                float w = real_3f800000 - t;
                runPercent = t;
                walkPercent = w;
            }
        } else {
            walkPercent = 0.5f;
            runPercent = 0.5f;
        }
        return true;
    }
    return false;
}
}   // namespace ns_IMovementState_GetCurrentWalkRunPercent
