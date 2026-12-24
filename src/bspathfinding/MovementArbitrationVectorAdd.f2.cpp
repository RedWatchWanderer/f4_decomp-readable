// Functions of bspathfinding/MovementArbitrationVectorAdd in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include "NiPoint3.h"

// @f4 0x14256a320
namespace ns_MovementArbitrationVectorAdd_Arbitrate {
// src: PDB 1.10.155
struct __declspec(align(16)) NiPoint3A
{
    float x;
    float y;
    float z;
};

// src: PDB 1.10.155
struct __declspec(align(16)) MovementVector
{
    NiPoint3A EulerAngles;
    float fSpeed;
};

// src: PDB 1.10.155
struct WeightedModifier
{
    float fWeight;
    MovementVector Value;
};

// src: PDB 1.10.155
struct WeightedModifierVisitorVtbl
{
    void* Destructor;
    bool (*GetFirst)(void* aVisitor, WeightedModifier* aModifier);
    bool (*GetNext)(void* aVisitor, WeightedModifier* aModifier);
};

// src: PDB 1.10.155
struct WeightedModifierVisitor
{
    WeightedModifierVisitorVtbl* vtable;
};

// src: PDB 1.10.155
struct MovementArbitrationVectorAdd
{
    bool Arbitrate(WeightedModifierVisitor* aVisitor, MovementVector* aRetValue);
};

extern "C"
{
extern float NiPoint3_ZERO_2;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
float atan2f_2(float aY, float aX);
void MovementUtils_ComputeDirectionFromEulerAngles(const NiPoint3A* aEulerAngles, NiPoint3A* aDirection);
bool MovementArbitrationMaxWeight_MovementVector_DoArbitrate(WeightedModifierVisitor* aVisitor, MovementVector* aRetValue);
}

bool MovementArbitrationVectorAdd::Arbitrate(WeightedModifierVisitor* aVisitor, MovementVector* aRetValue)
{
    NiPoint3A direction;
    WeightedModifier modifier;

    float z = NiPoint3_ZERO_z;
    modifier.fWeight = 0.0f;
    modifier.Value.fSpeed = 0.0f;
    modifier.Value.EulerAngles.z = z;
    float x = NiPoint3_ZERO_2;
    float y = NiPoint3_ZERO_y;
    modifier.Value.EulerAngles.y = y;
    modifier.Value.EulerAngles.x = x;

    if (aVisitor->vtable->GetFirst(aVisitor, &modifier))
    {
        do
        {
            if (modifier.fWeight != 0.0f)
            {
                float dx, dy, dz;
                if (modifier.Value.fSpeed > 0.0f)
                {
                    MovementUtils_ComputeDirectionFromEulerAngles(&modifier.Value.EulerAngles, &direction);
                    dx = direction.x * modifier.Value.fSpeed;
                    dy = direction.y * modifier.Value.fSpeed;
                    dz = direction.z * modifier.Value.fSpeed;
                }
                else
                {
                    dx = NiPoint3_ZERO_2;
                    dy = NiPoint3_ZERO_y;
                    dz = NiPoint3_ZERO_z;
                }
                direction.z = dz;
                direction.y = dy;
                direction.x = dx;
                x += dx;
                y += dy;
                z += dz;
            }
        } while (aVisitor->vtable->GetNext(aVisitor, &modifier));
    }

    if (x == NiPoint3_ZERO_2 && y == NiPoint3_ZERO_y && z == NiPoint3_ZERO_z)
        return MovementArbitrationMaxWeight_MovementVector_DoArbitrate(aVisitor, aRetValue);

    float horizontal = x * x;
    horizontal += y * y;
    float pitch = atan2f_2(z, sqrtf(horizontal));
    aRetValue->EulerAngles.y = 0.0f;
    aRetValue->EulerAngles.x = -pitch;
    aRetValue->EulerAngles.z = atan2f_2(x, y);
    aRetValue->fSpeed = sqrtf(z * z + horizontal);
    return true;
}
}   // namespace ns_MovementArbitrationVectorAdd_Arbitrate
