// Functions of game/ai/animation/BGShkMatFadeController in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_COMPARE_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "types/BGShkMatFadeController.h"
#include "BSFixedString.h"
#include "types/BShkNonTransformController.h"
#include "BSTCreateFactoryManager.h"
#include "BSTCreateFactory.h"

// @f4 0x140f9a690  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BGShkMatFadeController, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f9a6e0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BGShkMatFadeController, BShkNonTransformController>, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f9a990  bssystem/bstcreatefactory.h:111
class BGShkMatFadeController;
template void BSTDerivedCreator<BGShkMatFadeController, BShkNonTransformController>::Destroy(const BShkNonTransformController*) const;
