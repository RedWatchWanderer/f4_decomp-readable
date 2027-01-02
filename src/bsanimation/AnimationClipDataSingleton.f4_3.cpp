// Functions of bsanimation/AnimationClipDataSingleton in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_COMPARE_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "types/SubgraphAndOffsetDBData.h"
#include "BSFixedString.h"
#include "shared/BSAnimationDBData.h"
#include "BSTCreateFactoryManager.h"
#include "BSTCreateFactory.h"

// @f4 0x1416150c0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<SubgraphAndOffsetDBData, BSTCreateFactoryManager<BSFixedString, BSAnimationDBData, 32>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x141615110  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<SubgraphAndOffsetDBData, BSAnimationDBData>, BSTCreateFactoryManager<BSFixedString, BSAnimationDBData, 32>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x1416185a0  bssystem/bstcreatefactory.h:111
class SubgraphAndOffsetDBData;
template void BSTDerivedCreator<SubgraphAndOffsetDBData, BSAnimationDBData>::Destroy(const BSAnimationDBData*) const;
