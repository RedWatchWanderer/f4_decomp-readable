// Functions of shared/facegen/BGShkPhonemeController in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_COMPARE_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "types/BGShkPhonemeController.h"
#include "BSFixedString.h"
#include "types/BShkNonTransformController.h"
#include "BSTCreateFactoryManager.h"
#include "BSTCreateFactory.h"

// @f4 0x140666db0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BGShkPhonemeController, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140666e00  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BGShkPhonemeController, BShkNonTransformController>, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x1406676e0  bssystem/bstcreatefactory.h:111
class BGShkPhonemeController;
template void BSTDerivedCreator<BGShkPhonemeController, BShkNonTransformController>::Destroy(const BShkNonTransformController*) const;
