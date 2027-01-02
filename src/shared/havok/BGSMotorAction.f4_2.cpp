// Functions of shared/havok/BGSMotorAction in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "types/InitActionI.h"
#include "BSTCreateFactory.h"

// @f4 0x14005ab30  bssystem/bstcreatefactory.h:111
namespace BGSMotorAction { class FanMotor; }
template void BSTDerivedCreator<BGSMotorAction::FanMotor, InitActionI>::Destroy(const InitActionI*) const;
