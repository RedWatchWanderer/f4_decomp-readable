// Functions of bsanimation/AnimationStanceDataSingleton in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_COMPARE_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "types/AnimationStanceDataSingletonDBData.h"
#include "BSFixedString.h"
#include "shared/BSAnimationDBData.h"
#include "BSTCreateFactoryManager.h"
#include "BSTCreateFactory.h"

// @f4 0x1416abec0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<AnimationStanceDataSingletonDBData, BSTCreateFactoryManager<BSFixedString, BSAnimationDBData, 32>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x1416abf10  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<AnimationStanceDataSingletonDBData, BSAnimationDBData>, BSTCreateFactoryManager<BSFixedString, BSAnimationDBData, 32>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x1416acd10  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<AnimationStanceDataSingletonDBData, BSAnimationDBData>::Destroy(const BSAnimationDBData*) const;
