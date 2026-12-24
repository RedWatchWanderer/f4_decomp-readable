// Functions of bshavok/bhkCharacterStateClimbing in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>

// @f4 0x141e14a70
namespace ns_bhkCharacterStateClimbing_getType {
class bhkCharacterStateClimbing;

unsigned int bhkCharacterStateClimbing_getType(const bhkCharacterStateClimbing*)
{
    return 0x3u;
}
}   // namespace ns_bhkCharacterStateClimbing_getType

// @f4 0x141e14a80
namespace ns_bhkCharacterStateClimbing_Update {
struct bhkCharacterController
{
    char pad000[0x160];
    __m128 velocity;            // 0x160
    char pad170[0x24];
    float verticalSpeed;        // 0x194
    char pad198[0x168];
    uint32_t flags;             // 0x300
    int32_t state;              // 0x304
};

void bhkCharacterController_UpdateState(bhkCharacterController* controller);

class bhkCharacterStateClimbing
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void Update(bhkCharacterController* controller);
};

void bhkCharacterStateClimbing::Update(bhkCharacterController* controller)
{
    if (controller->state != 0xb)
    {
        bhkCharacterController_UpdateState(controller);
        return;
    }
    uint32_t* flags = &controller->flags;
    *flags |= 0x400;
    controller->velocity = _mm_set_ps(0.0f, controller->verticalSpeed, 0.0f, 0.0f);
}
}   // namespace ns_bhkCharacterStateClimbing_Update
