// Functions of bsanimation/BShkVisibilityController in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_COMPARE_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "types/BShkVisibilityController.h"
#include "BSFixedString.h"
#include "types/BShkNonTransformController.h"
#include "BSTCreateFactoryManager.h"
#include "BSTCreateFactory.h"

// @f4 0x14171c1c0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BShkVisibilityController, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x14171c210  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BShkVisibilityController, BShkNonTransformController>, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x14171c4b0  bssystem/bstcreatefactory.h:111
class BShkVisibilityController;
template void BSTDerivedCreator<BShkVisibilityController, BShkNonTransformController>::Destroy(const BShkNonTransformController*) const;
