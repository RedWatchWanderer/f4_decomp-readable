// Functions of shared/ai/BGSPackageProcedureSDM in the original source (src: PDB 1.10.155): what the procedure classes get from the shared definition.
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "types/BGSProcedureAcquire.h"
#include "types/BGSProcedureActivate.h"
#include "types/BGSProcedureDialogue.h"
#include "types/BGSProcedureDialogueActivate.h"
#include "types/BGSProcedureDone.h"
#include "types/BGSProcedureEat.h"
#include "types/BGSProcedureEscort.h"
#include "types/BGSProcedureFind.h"
#include "types/BGSProcedureFlee.h"
#include "types/BGSProcedureFlightGrab.h"
#include "types/BGSProcedureFollow.h"
#include "types/BGSProcedureFollowTo.h"
#include "types/BGSProcedureForceGreet.h"
#include "types/BGSProcedureGuard.h"
#include "types/BGSProcedureGuardArea.h"
#include "types/BGSProcedureHeadtrack.h"
#include "types/BGSProcedureHoldPosition.h"
#include "types/BGSProcedureHover.h"
#include "types/BGSProcedureKeepAnEyeOn.h"
#include "types/BGSProcedureLock.h"
#include "types/BGSProcedureOrbit.h"
#include "types/BGSProcedurePatrol.h"
#include "types/BGSProcedurePlayIdle.h"
#include "types/BGSProcedurePursue.h"
#include "types/BGSProcedureRange.h"
#include "types/BGSProcedureSandbox.h"
#include "types/BGSProcedureSay.h"
#include "types/BGSProcedureSit.h"
#include "types/BGSProcedureSleep.h"
#include "types/BGSProcedureStayAway.h"
#include "types/BGSProcedureTravel.h"
#include "types/BGSProcedureUnlock.h"
#include "types/BGSProcedureUseIdleMarker.h"
#include "types/BGSProcedureUseMagic.h"
#include "types/BGSProcedureUseWeapon.h"
#include "types/BGSProcedureWait.h"
#include "types/BGSProcedureWander.h"

// @f4 0x142a56e70  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureAcquireParamTypes>::ProcedureTypeName;

// @f4 0x142a56e90  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureActivateParamTypes>::ProcedureTypeName;

// @f4 0x142a56eb0  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureDialogueActivateParamTypes>::ProcedureTypeName;

// @f4 0x142a56ed0  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureDialogueParamTypes>::ProcedureTypeName;

// @f4 0x142a56ef0  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::ProcedureTypeName;

// @f4 0x142a56f10  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureEatParamTypes>::ProcedureTypeName;

// @f4 0x142a56f30  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureEscortParamTypes>::ProcedureTypeName;

// @f4 0x142a56f50  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureFindParamTypes>::ProcedureTypeName;

// @f4 0x142a56f70  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureFleeParamTypes>::ProcedureTypeName;

// @f4 0x142a56f90  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureFlightGrabParamTypes>::ProcedureTypeName;

// @f4 0x142a56fb0  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureFollowParamTypes>::ProcedureTypeName;

// @f4 0x142a56fd0  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureFollowToParamTypes>::ProcedureTypeName;

// @f4 0x142a56ff0  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureForceGreetParamTypes>::ProcedureTypeName;

// @f4 0x142a57010  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureGuardAreaParamTypes>::ProcedureTypeName;

// @f4 0x142a57030  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureGuardParamTypes>::ProcedureTypeName;

// @f4 0x142a57050  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureHeadtrackParamTypes>::ProcedureTypeName;

// @f4 0x142a57070  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureHoldPositionParamTypes>::ProcedureTypeName;

// @f4 0x142a57090  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureHoverParamTypes>::ProcedureTypeName;

// @f4 0x142a570b0  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureKeepAnEyeOnParamTypes>::ProcedureTypeName;

// @f4 0x142a570d0  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureLockParamTypes>::ProcedureTypeName;

// @f4 0x142a570f0  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureOrbitParamTypes>::ProcedureTypeName;

// @f4 0x142a57110  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedurePatrolParamTypes>::ProcedureTypeName;

// @f4 0x142a57130  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedurePlayIdleParamTypes>::ProcedureTypeName;

// @f4 0x142a57150  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedurePursueParamTypes>::ProcedureTypeName;

// @f4 0x142a57170  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureRangeParamTypes>::ProcedureTypeName;

// @f4 0x142a57190  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureSandboxParamTypes>::ProcedureTypeName;

// @f4 0x142a571b0  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureSayParamTypes>::ProcedureTypeName;

// @f4 0x142a571d0  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureSitParamTypes>::ProcedureTypeName;

// @f4 0x142a571f0  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureSleepParamTypes>::ProcedureTypeName;

// @f4 0x142a57210  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureStayAwayParamTypes>::ProcedureTypeName;

// @f4 0x142a57230  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureTravelParamTypes>::ProcedureTypeName;

// @f4 0x142a57250  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureUnlockParamTypes>::ProcedureTypeName;

// @f4 0x142a57270  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureUseIdleMarkerParamTypes>::ProcedureTypeName;

// @f4 0x142a57290  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureUseMagicParamTypes>::ProcedureTypeName;

// @f4 0x142a572b0  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureUseWeaponParamTypes>::ProcedureTypeName;

// @f4 0x142a572d0  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureWaitParamTypes>::ProcedureTypeName;

// @f4 0x142a572f0  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureWanderParamTypes>::ProcedureTypeName;

// @f4 0x142bb8890
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureAcquireParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bb88a0
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureActivateParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bb88b0
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureDialogueActivateParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bb88c0
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureDialogueParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bb88d0
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bb88e0
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureEatParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bb88f0
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureEscortParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bb8900
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureFindParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bb8910
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureFleeParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bb8920
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureFlightGrabParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bb8930
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureFollowParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bb8940
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureFollowToParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bb8950
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureForceGreetParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bb8960
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureGuardAreaParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bb8970
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureGuardParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bb8980
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureHeadtrackParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bb8990
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureHoldPositionParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bb89a0
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureHoverParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bb89b0
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureKeepAnEyeOnParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bb89c0
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureLockParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bb89d0
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureOrbitParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bb89e0
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedurePatrolParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bb89f0
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedurePlayIdleParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bb8a00
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedurePursueParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bb8a10
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureRangeParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bb8a20
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureSandboxParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bb8a30
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureSayParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bb8a40
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureSitParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bb8a50
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureSleepParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bb8a60
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureStayAwayParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bb8a70
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureTravelParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bb8a80
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureUnlockParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bb8a90
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureUseIdleMarkerParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bb8aa0
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureUseMagicParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bb8ab0
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureUseWeaponParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bb8ac0
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureWaitParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bb8ad0
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureWanderParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.
