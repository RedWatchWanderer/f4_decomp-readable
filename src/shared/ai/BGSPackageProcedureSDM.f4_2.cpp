// Functions of shared/ai/BGSPackageProcedureSDM in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_COMPARE_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "types/BGSProcedureAcquireExecState.h"
#include "BSFixedString.h"
#include "shared/IProcedureTreeExecState.h"
#include "BGSProcedureTreeExecStateFactory.h"
#include "types/BGSProcedureDialogueActivateExecState.h"
#include "types/BGSProcedureDialogueExecState.h"
#include "types/BGSProcedureDoneExecState.h"
#include "types/BGSProcedureEatExecState.h"
#include "types/BGSProcedureEscortExecState.h"
#include "types/BGSProcedureFindExecState.h"
#include "types/BGSProcedureFleeExecState.h"
#include "types/BGSProcedureFlightGrabExecState.h"
#include "types/BGSProcedureFollowExecState.h"
#include "types/BGSProcedureGuardExecState.h"
#include "types/BGSProcedureHoldPositionExecState.h"
#include "types/BGSProcedureHoverExecState.h"
#include "types/BGSProcedureKeepAnEyeOnExecState.h"
#include "types/BGSProcedureLockUnlockExecState.h"
#include "types/BGSProcedureOrbitExecState.h"
#include "types/BGSProcedurePatrolExecState.h"
#include "types/BGSProcedurePlayIdleExecState.h"
#include "types/BGSProcedureRangeExecState.h"
#include "types/BGSProcedureSandboxExecState.h"
#include "types/BGSProcedureSayExecState.h"
#include "types/BGSProcedureSitSleepExecState.h"
#include "types/BGSProcedureStayAwayExecState.h"
#include "types/BGSProcedureTravelExecState.h"
#include "types/BGSProcedureTreeProcedure.h"
#include "shared/IProcedureTreeItem.h"
#include "BSTCreateFactoryManager.h"
#include "types/BGSProcedureTreeSimultaneousExecState.h"
#include "types/BGSProcedureUseIdleMarkerExecState.h"
#include "types/BGSProcedureUseMagicExecState.h"
#include "types/BGSProcedureUseWeaponExecState.h"
#include "types/BGSProcedureWaitExecState.h"
#include "types/BGSProcedureWanderExecState.h"
#include "BSTCreateFactory.h"
#include "BSTCreateFactory.inl"

// @f4 0x1406b61a0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BGSProcedureAcquireExecState, BGSProcedureTreeExecStateFactory>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x1406b6240  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BGSProcedureDialogueActivateExecState, BGSProcedureTreeExecStateFactory>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x1406b6290  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BGSProcedureDialogueExecState, BGSProcedureTreeExecStateFactory>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x1406b62e0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BGSProcedureDoneExecState, BGSProcedureTreeExecStateFactory>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x1406b6330  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BGSProcedureEatExecState, BGSProcedureTreeExecStateFactory>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x1406b6380  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BGSProcedureEscortExecState, BGSProcedureTreeExecStateFactory>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x1406b63d0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BGSProcedureFindExecState, BGSProcedureTreeExecStateFactory>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x1406b6420  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BGSProcedureFleeExecState, BGSProcedureTreeExecStateFactory>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x1406b6470  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BGSProcedureFlightGrabExecState, BGSProcedureTreeExecStateFactory>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x1406b64c0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BGSProcedureFollowExecState, BGSProcedureTreeExecStateFactory>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x1406b6510  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BGSProcedureGuardExecState, BGSProcedureTreeExecStateFactory>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x1406b65b0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BGSProcedureHoldPositionExecState, BGSProcedureTreeExecStateFactory>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x1406b6600  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BGSProcedureHoverExecState, BGSProcedureTreeExecStateFactory>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x1406b6650  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BGSProcedureKeepAnEyeOnExecState, BGSProcedureTreeExecStateFactory>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x1406b66a0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BGSProcedureLockUnlockExecState, BGSProcedureTreeExecStateFactory>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x1406b66f0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BGSProcedureOrbitExecState, BGSProcedureTreeExecStateFactory>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x1406b6740  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BGSProcedurePatrolExecState, BGSProcedureTreeExecStateFactory>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x1406b6790  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BGSProcedurePlayIdleExecState, BGSProcedureTreeExecStateFactory>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x1406b67e0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BGSProcedureRangeExecState, BGSProcedureTreeExecStateFactory>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x1406b6830  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BGSProcedureSandboxExecState, BGSProcedureTreeExecStateFactory>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x1406b6880  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BGSProcedureSayExecState, BGSProcedureTreeExecStateFactory>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x1406b68d0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BGSProcedureSitSleepExecState, BGSProcedureTreeExecStateFactory>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x1406b6920  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BGSProcedureStayAwayExecState, BGSProcedureTreeExecStateFactory>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x1406b6970  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BGSProcedureTravelExecState, BGSProcedureTreeExecStateFactory>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x1406b69c0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BGSProcedureTreeProcedure, BSTCreateFactoryManager<BSFixedString, IProcedureTreeItem, 32>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x1406b6ba0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BGSProcedureTreeSimultaneousExecState, BGSProcedureTreeExecStateFactory>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x1406b6c90  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BGSProcedureUseIdleMarkerExecState, BGSProcedureTreeExecStateFactory>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x1406b6ce0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BGSProcedureUseMagicExecState, BGSProcedureTreeExecStateFactory>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x1406b6d30  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BGSProcedureUseWeaponExecState, BGSProcedureTreeExecStateFactory>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x1406b6d80  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BGSProcedureWaitExecState, BGSProcedureTreeExecStateFactory>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x1406b6dd0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BGSProcedureWanderExecState, BGSProcedureTreeExecStateFactory>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x1406b6f60  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureAcquireExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x1406b7000  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureDialogueActivateExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x1406b7050  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureDialogueExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x1406b70a0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureDoneExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x1406b70f0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureEatExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x1406b7140  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureEscortExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x1406b7190  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFindExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x1406b71e0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFleeExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x1406b7230  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFlightGrabExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x1406b7280  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFollowExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x1406b72d0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureGuardExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x1406b7370  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureHoldPositionExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x1406b73c0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureHoverExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x1406b7410  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureKeepAnEyeOnExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x1406b7460  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureLockUnlockExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x1406b74b0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureOrbitExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x1406b7500  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedurePatrolExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x1406b7550  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedurePlayIdleExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x1406b75a0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureRangeExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x1406b75f0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSandboxExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x1406b7640  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSayExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x1406b7690  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSitSleepExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x1406b76e0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureStayAwayExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x1406b7730  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureTravelExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x1406b7780  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureTreeProcedure, IProcedureTreeItem>, BSTCreateFactoryManager<BSFixedString, IProcedureTreeItem, 32>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x1406b7960  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureTreeSimultaneousExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x1406b7a50  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUseIdleMarkerExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x1406b7aa0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUseMagicExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x1406b7af0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUseWeaponExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x1406b7b40  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureWaitExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x1406b7b90  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureWanderExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x1406bd520  bssystem/bstcreatefactory.h:110
template IProcedureTreeExecState* BSTDerivedCreator<BGSProcedureAcquireExecState, IProcedureTreeExecState>::Create() const;

// @f4 0x1406bd5c0  bssystem/bstcreatefactory.h:110
template IProcedureTreeExecState* BSTDerivedCreator<BGSProcedureDialogueActivateExecState, IProcedureTreeExecState>::Create() const;

// @f4 0x1406bd690  bssystem/bstcreatefactory.h:110
template IProcedureTreeExecState* BSTDerivedCreator<BGSProcedureDoneExecState, IProcedureTreeExecState>::Create() const;

// @f4 0x1406bd750  bssystem/bstcreatefactory.h:110
template IProcedureTreeExecState* BSTDerivedCreator<BGSProcedureEscortExecState, IProcedureTreeExecState>::Create() const;

// @f4 0x1406bd810  bssystem/bstcreatefactory.h:110
template IProcedureTreeExecState* BSTDerivedCreator<BGSProcedureFleeExecState, IProcedureTreeExecState>::Create() const;

// @f4 0x1406bd860  bssystem/bstcreatefactory.h:110
template IProcedureTreeExecState* BSTDerivedCreator<BGSProcedureFlightGrabExecState, IProcedureTreeExecState>::Create() const;

// @f4 0x1406bd8b0  bssystem/bstcreatefactory.h:110
template IProcedureTreeExecState* BSTDerivedCreator<BGSProcedureFollowExecState, IProcedureTreeExecState>::Create() const;

// @f4 0x1406bd900  bssystem/bstcreatefactory.h:110
template IProcedureTreeExecState* BSTDerivedCreator<BGSProcedureGuardExecState, IProcedureTreeExecState>::Create() const;

// @f4 0x1406bda10  bssystem/bstcreatefactory.h:110
template IProcedureTreeExecState* BSTDerivedCreator<BGSProcedureHoverExecState, IProcedureTreeExecState>::Create() const;

// @f4 0x1406bdac0  bssystem/bstcreatefactory.h:110
template IProcedureTreeExecState* BSTDerivedCreator<BGSProcedureLockUnlockExecState, IProcedureTreeExecState>::Create() const;

// @f4 0x1406bdb10  bssystem/bstcreatefactory.h:110
template IProcedureTreeExecState* BSTDerivedCreator<BGSProcedureOrbitExecState, IProcedureTreeExecState>::Create() const;

// @f4 0x1406bdb60  bssystem/bstcreatefactory.h:110
template IProcedureTreeExecState* BSTDerivedCreator<BGSProcedurePatrolExecState, IProcedureTreeExecState>::Create() const;

// @f4 0x1406bdc00  bssystem/bstcreatefactory.h:110
template IProcedureTreeExecState* BSTDerivedCreator<BGSProcedureRangeExecState, IProcedureTreeExecState>::Create() const;

// @f4 0x1406bdc50  bssystem/bstcreatefactory.h:110
template IProcedureTreeExecState* BSTDerivedCreator<BGSProcedureSandboxExecState, IProcedureTreeExecState>::Create() const;

// @f4 0x1406bdd00  bssystem/bstcreatefactory.h:110
template IProcedureTreeExecState* BSTDerivedCreator<BGSProcedureSitSleepExecState, IProcedureTreeExecState>::Create() const;

// @f4 0x1406bdd50  bssystem/bstcreatefactory.h:110
template IProcedureTreeExecState* BSTDerivedCreator<BGSProcedureStayAwayExecState, IProcedureTreeExecState>::Create() const;

// @f4 0x1406bdda0  bssystem/bstcreatefactory.h:110
template IProcedureTreeExecState* BSTDerivedCreator<BGSProcedureTravelExecState, IProcedureTreeExecState>::Create() const;

// @f4 0x1406bddf0  bssystem/bstcreatefactory.h:110
template IProcedureTreeItem* BSTDerivedCreator<BGSProcedureTreeProcedure, IProcedureTreeItem>::Create() const;

// @f4 0x1406be110  bssystem/bstcreatefactory.h:110
template IProcedureTreeExecState* BSTDerivedCreator<BGSProcedureUseIdleMarkerExecState, IProcedureTreeExecState>::Create() const;

// @f4 0x1406be160  bssystem/bstcreatefactory.h:110
template IProcedureTreeExecState* BSTDerivedCreator<BGSProcedureUseMagicExecState, IProcedureTreeExecState>::Create() const;

// @f4 0x1406be1b0  bssystem/bstcreatefactory.h:110
template IProcedureTreeExecState* BSTDerivedCreator<BGSProcedureUseWeaponExecState, IProcedureTreeExecState>::Create() const;

// @f4 0x1406be260  bssystem/bstcreatefactory.h:110
template IProcedureTreeExecState* BSTDerivedCreator<BGSProcedureWanderExecState, IProcedureTreeExecState>::Create() const;

// @f4 0x1406be390  bssystem/bstcreatefactory.h:111
class BGSProcedureAcquireExecState;
template void BSTDerivedCreator<BGSProcedureAcquireExecState, IProcedureTreeExecState>::Destroy(const IProcedureTreeExecState*) const;

// @f4 0x1406be3d0  bssystem/bstcreatefactory.h:111
class BGSProcedureDialogueActivateExecState;
template void BSTDerivedCreator<BGSProcedureDialogueActivateExecState, IProcedureTreeExecState>::Destroy(const IProcedureTreeExecState*) const;

// @f4 0x1406be3f0  bssystem/bstcreatefactory.h:111
class BGSProcedureDialogueExecState;
template void BSTDerivedCreator<BGSProcedureDialogueExecState, IProcedureTreeExecState>::Destroy(const IProcedureTreeExecState*) const;

// @f4 0x1406be410  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<BGSProcedureDoneExecState, IProcedureTreeExecState>::Destroy(const IProcedureTreeExecState*) const;

// @f4 0x1406be430  bssystem/bstcreatefactory.h:111
class BGSProcedureEatExecState;
template void BSTDerivedCreator<BGSProcedureEatExecState, IProcedureTreeExecState>::Destroy(const IProcedureTreeExecState*) const;

// @f4 0x1406be450  bssystem/bstcreatefactory.h:111
class BGSProcedureEscortExecState;
template void BSTDerivedCreator<BGSProcedureEscortExecState, IProcedureTreeExecState>::Destroy(const IProcedureTreeExecState*) const;

// @f4 0x1406be470  bssystem/bstcreatefactory.h:111
class BGSProcedureFindExecState;
template void BSTDerivedCreator<BGSProcedureFindExecState, IProcedureTreeExecState>::Destroy(const IProcedureTreeExecState*) const;

// @f4 0x1406be490  bssystem/bstcreatefactory.h:111
class BGSProcedureFleeExecState;
template void BSTDerivedCreator<BGSProcedureFleeExecState, IProcedureTreeExecState>::Destroy(const IProcedureTreeExecState*) const;

// @f4 0x1406be4b0  bssystem/bstcreatefactory.h:111
class BGSProcedureFlightGrabExecState;
template void BSTDerivedCreator<BGSProcedureFlightGrabExecState, IProcedureTreeExecState>::Destroy(const IProcedureTreeExecState*) const;

// @f4 0x1406be4d0  bssystem/bstcreatefactory.h:111
class BGSProcedureFollowExecState;
template void BSTDerivedCreator<BGSProcedureFollowExecState, IProcedureTreeExecState>::Destroy(const IProcedureTreeExecState*) const;

// @f4 0x1406be4f0  bssystem/bstcreatefactory.h:111
class BGSProcedureGuardExecState;
template void BSTDerivedCreator<BGSProcedureGuardExecState, IProcedureTreeExecState>::Destroy(const IProcedureTreeExecState*) const;

// @f4 0x1406be530  bssystem/bstcreatefactory.h:111
class BGSProcedureHoldPositionExecState;
template void BSTDerivedCreator<BGSProcedureHoldPositionExecState, IProcedureTreeExecState>::Destroy(const IProcedureTreeExecState*) const;

// @f4 0x1406be550  bssystem/bstcreatefactory.h:111
class BGSProcedureHoverExecState;
template void BSTDerivedCreator<BGSProcedureHoverExecState, IProcedureTreeExecState>::Destroy(const IProcedureTreeExecState*) const;

// @f4 0x1406be570  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<BGSProcedureKeepAnEyeOnExecState, IProcedureTreeExecState>::Destroy(const IProcedureTreeExecState*) const;

// @f4 0x1406be590  bssystem/bstcreatefactory.h:111
class BGSProcedureLockUnlockExecState;
template void BSTDerivedCreator<BGSProcedureLockUnlockExecState, IProcedureTreeExecState>::Destroy(const IProcedureTreeExecState*) const;

// @f4 0x1406be5b0  bssystem/bstcreatefactory.h:111
class BGSProcedureOrbitExecState;
template void BSTDerivedCreator<BGSProcedureOrbitExecState, IProcedureTreeExecState>::Destroy(const IProcedureTreeExecState*) const;

// @f4 0x1406be5d0  bssystem/bstcreatefactory.h:111
class BGSProcedurePatrolExecState;
template void BSTDerivedCreator<BGSProcedurePatrolExecState, IProcedureTreeExecState>::Destroy(const IProcedureTreeExecState*) const;

// @f4 0x1406be5f0  bssystem/bstcreatefactory.h:111
class BGSProcedurePlayIdleExecState;
template void BSTDerivedCreator<BGSProcedurePlayIdleExecState, IProcedureTreeExecState>::Destroy(const IProcedureTreeExecState*) const;

// @f4 0x1406be610  bssystem/bstcreatefactory.h:111
class BGSProcedureRangeExecState;
template void BSTDerivedCreator<BGSProcedureRangeExecState, IProcedureTreeExecState>::Destroy(const IProcedureTreeExecState*) const;

// @f4 0x1406be630  bssystem/bstcreatefactory.h:111
class BGSProcedureSandboxExecState;
template void BSTDerivedCreator<BGSProcedureSandboxExecState, IProcedureTreeExecState>::Destroy(const IProcedureTreeExecState*) const;

// @f4 0x1406be650  bssystem/bstcreatefactory.h:111
class BGSProcedureSayExecState;
template void BSTDerivedCreator<BGSProcedureSayExecState, IProcedureTreeExecState>::Destroy(const IProcedureTreeExecState*) const;

// @f4 0x1406be670  bssystem/bstcreatefactory.h:111
class BGSProcedureSitSleepExecState;
template void BSTDerivedCreator<BGSProcedureSitSleepExecState, IProcedureTreeExecState>::Destroy(const IProcedureTreeExecState*) const;

// @f4 0x1406be690  bssystem/bstcreatefactory.h:111
class BGSProcedureStayAwayExecState;
template void BSTDerivedCreator<BGSProcedureStayAwayExecState, IProcedureTreeExecState>::Destroy(const IProcedureTreeExecState*) const;
