// Functions of shared/ai/BGSPackageData in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_COMPARE_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "types/BGSPackageDataBool.h"
#include "BSFixedString.h"
#include "shared/IPackageData.h"
#include "BSTCreateFactoryManager.h"
#include "types/BGSPackageDataLocationWrapper.h"
#include "BSTCreateFactory.h"

// @f4 0x1406aaba0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BGSPackageDataBool, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x1406aace0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BGSPackageDataLocationWrapper, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x1406aadd0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataBool, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x1406aaf10  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataLocationWrapper, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x1406ad8f0  bssystem/bstcreatefactory.h:111
class BGSPackageDataBool;
template void BSTDerivedCreator<BGSPackageDataBool, IPackageData>::Destroy(const IPackageData*) const;

// @f4 0x1406ad970  bssystem/bstcreatefactory.h:111
class BGSPackageDataLocationWrapper;
template void BSTDerivedCreator<BGSPackageDataLocationWrapper, IPackageData>::Destroy(const IPackageData*) const;
