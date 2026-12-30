// Functions of Havok/behavior/utilities/physics/interface/hkbCharacterController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

class hkbCharacterController;
// @f4 0x141a8a000
struct VirtualObject
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48(__m128* out) = 0;
};

VirtualObject* hkbContext_getPhysicsInterface(void* arg);

void hkbCharacterController_applyVelocityModifiers(hkbCharacterController* unused, void* context, void* currentOutput, __m128* desiredVelocity,
                   float gravityBlendFactor, float timestep, __m128* newVelocityOut)
{
    VirtualObject* object = hkbContext_getPhysicsInterface(context);
    __m128 gravity;
    object->unk48(&gravity);
    gravityBlendFactor *= timestep;
    __m128 scale = _mm_load_ss(&gravityBlendFactor);
    scale = _mm_shuffle_ps(scale, scale, 0);
    *newVelocityOut =_mm_add_ps(_mm_mul_ps(scale, gravity), *desiredVelocity);
}
