// Functions of bspathfinding/MovementMessageAnimationGraphControl in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142b3a010
namespace ns_init_autoRegisterMovementMessageFreezeDirection {
struct MovementMessageRegistration;

extern MovementMessageRegistration autoRegisterMovementMessageFreezeDirection;
extern uint32_t icrc_MovementMessageAnimationGraphControl;

void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(uint32_t* type, const char* name, uint32_t seed, bool reserved);
void AutoRegisterPathing_ctor_MovementMessageAnimationGraphControl(MovementMessageRegistration* registration, uint32_t type);
int atexit_atonexit(void (*cleanup)());
void atexit_autoRegisterMovementMessageFreezeDirection();

void init_autoRegisterMovementMessageFreezeDirection()
{
    uint32_t type = icrc_MovementMessageAnimationGraphControl;
    if (!type)
    {
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&icrc_MovementMessageAnimationGraphControl, "MovementMessageFreezeDirection", 0, false);
        type = icrc_MovementMessageAnimationGraphControl;
    }
    AutoRegisterPathing_ctor_MovementMessageAnimationGraphControl(&autoRegisterMovementMessageFreezeDirection, type);
    atexit_atonexit(atexit_autoRegisterMovementMessageFreezeDirection);
}
}   // namespace ns_init_autoRegisterMovementMessageFreezeDirection

// @f4 0x142c025a0
namespace ns_atexit_autoRegisterMovementMessageFreezeDirection {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_MovementMessage_vftable;
extern void* autoRegisterMovementMessageFreezeDirection;

void atexit_autoRegisterMovementMessageFreezeDirection()
{
    autoRegisterMovementMessageFreezeDirection = &IBSTCreator_MovementMessage_vftable;
}
}   // namespace ns_atexit_autoRegisterMovementMessageFreezeDirection
