// Functions of bsanimation/BShkVisibilityController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSTArray.h"

// @f4 0x142bfc9c0
namespace ns_atexit_registerVisController {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_BShkNonTransformController_vftable;
extern void* registerVisController;

void atexit_registerVisController()
{
    registerVisController = &IBSTCreator_BShkNonTransformController_vftable;
}
}   // namespace ns_atexit_registerVisController
