// Functions of shared/ai/BGSPackageDataRef in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "shared/IPackageData.h"
#include "BSTCreateFactory.h"

// @f4 0x1406b2290  bssystem/bstcreatefactory.h:111
class BGSPackageDataRef;
template void BSTDerivedCreator<BGSPackageDataRef, IPackageData>::Destroy(const IPackageData*) const;
