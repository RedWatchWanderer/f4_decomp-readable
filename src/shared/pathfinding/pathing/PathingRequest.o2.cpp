// Functions of shared/pathfinding/pathing/PathingRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>

// @f4 0x142a65a80
namespace ns_init_autoRegisterPathingRequest {
struct PathingTypeRegistration;

extern uint32_t icrc_PathingRequest;
extern PathingTypeRegistration autoRegisterPathingRequest;
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(uint32_t* hash, const char* name, uint32_t length, uint32_t seed);
void AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequest(PathingTypeRegistration* registration, uint32_t typeHash);
void atexit_autoRegisterPathingRequest();
int atexit_atonexit(void (*cleanup)());

void init_autoRegisterPathingRequest()
{
    if (icrc_PathingRequest == 0)
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&icrc_PathingRequest, "PathingRequest", 0, 0);

    AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequest(&autoRegisterPathingRequest, icrc_PathingRequest);
    atexit_atonexit(atexit_autoRegisterPathingRequest);
}
}   // namespace ns_init_autoRegisterPathingRequest

// @f4 0x142bbe230
namespace ns_atexit_autoRegisterPathingRequest {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_BSPathingRequest_vftable;
extern void* autoRegisterPathingRequest;

void atexit_autoRegisterPathingRequest()
{
    autoRegisterPathingRequest = &IBSTCreator_BSPathingRequest_vftable;
}
}   // namespace ns_atexit_autoRegisterPathingRequest
