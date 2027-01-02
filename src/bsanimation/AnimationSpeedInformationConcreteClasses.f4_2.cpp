// Functions of bsanimation/AnimationSpeedInformationConcreteClasses in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_COMPARE_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "types/CollectionAnimationSpeedContour.h"
#include "BSFixedString.h"
#include "types/AnimationSpeedContour.h"
#include "BSTCreateFactoryManager.h"
#include "types/IndividualClipAnimationSpeedContour.h"
#include "types/SpeedSampledAnimationSpeedContour.h"
#include "BSTCreateFactory.h"

// @f4 0x1416f18b0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<CollectionAnimationSpeedContour, BSTCreateFactoryManager<BSFixedString, AnimationSpeedContour, 32>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x1416f1900  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<IndividualClipAnimationSpeedContour, BSTCreateFactoryManager<BSFixedString, AnimationSpeedContour, 32>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x1416f1950  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<SpeedSampledAnimationSpeedContour, BSTCreateFactoryManager<BSFixedString, AnimationSpeedContour, 32>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x1416f19a0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<CollectionAnimationSpeedContour, AnimationSpeedContour>, BSTCreateFactoryManager<BSFixedString, AnimationSpeedContour, 32>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x1416f19f0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<IndividualClipAnimationSpeedContour, AnimationSpeedContour>, BSTCreateFactoryManager<BSFixedString, AnimationSpeedContour, 32>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x1416f1a40  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<SpeedSampledAnimationSpeedContour, AnimationSpeedContour>, BSTCreateFactoryManager<BSFixedString, AnimationSpeedContour, 32>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x1416f29d0  bssystem/bstcreatefactory.h:111
class CollectionAnimationSpeedContour;
template void BSTDerivedCreator<CollectionAnimationSpeedContour, AnimationSpeedContour>::Destroy(const AnimationSpeedContour*) const;

// @f4 0x1416f29f0  bssystem/bstcreatefactory.h:111
class IndividualClipAnimationSpeedContour;
template void BSTDerivedCreator<IndividualClipAnimationSpeedContour, AnimationSpeedContour>::Destroy(const AnimationSpeedContour*) const;

// @f4 0x1416f2a10  bssystem/bstcreatefactory.h:111
class SpeedSampledAnimationSpeedContour;
template void BSTDerivedCreator<SpeedSampledAnimationSpeedContour, AnimationSpeedContour>::Destroy(const AnimationSpeedContour*) const;
