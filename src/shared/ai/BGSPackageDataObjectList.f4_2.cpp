// Functions of shared/ai/BGSPackageDataObjectList in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_COMPARE_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "types/BGSPackageDataObjectList.h"
#include "BSFixedString.h"
#include "shared/IPackageData.h"
#include "BSTCreateFactoryManager.h"
#include "BSTCreateFactory.h"
#include "BSTCreateFactory.inl"

// @f4 0x1406b0370  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BGSPackageDataObjectList, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x1406b03c0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataObjectList, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x1406b0b90  bssystem/bstcreatefactory.h:110
template IPackageData* BSTDerivedCreator<BGSPackageDataObjectList, IPackageData>::Create() const;

// @f4 0x1406b0bf0  bssystem/bstcreatefactory.h:111
class BGSPackageDataObjectList;
template void BSTDerivedCreator<BGSPackageDataObjectList, IPackageData>::Destroy(const IPackageData*) const;
