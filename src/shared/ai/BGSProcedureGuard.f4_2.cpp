// Functions of shared/ai/BGSProcedureGuard in the original source (src: PDB 1.10.155): what the procedure classes get from the shared definition.
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTCreateFactoryManager.h"
#include "IBSTCreator.inl"
#include "types/BGSProcedureDone.h"
#include "types/BGSProcedureGuard.h"
#include "types/BGSProcedureGuardArea.h"

// @f4 0x1406e1b90  shared/ai/BGSProcedureGuard.cpp:101
unsigned int BGSProcedureGuard::GetNumParamsExpected() const
{
    return 5;
}

// @f4 0x1406e1ea0  shared/ai/BGSProcedureGuard.cpp:108
void BGSProcedureGuard::InitSDM()
{
    ProcedureTypeName = BSFixedString("Guard");
    static AutoRegisterCreator<BGSProcedureGuard, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>> autoRegBGSProcedureGuard(ProcedureTypeName);
}

// @f4 0x1406e2030  shared/ai/BGSProcedureGuard.cpp:283
unsigned int BGSProcedureGuardArea::GetNumParamsExpected() const
{
    return 5;
}

// @f4 0x1406e2290  shared/ai/BGSProcedureGuard.cpp:290
void BGSProcedureGuardArea::InitSDM()
{
    ProcedureTypeName = BSFixedString("GuardArea");
    static AutoRegisterCreator<BGSProcedureGuardArea, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>> autoRegBGSProcedureGuardArea(ProcedureTypeName);
}

// @f4 0x1406e3320  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BGSProcedureGuard, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x1406e3370  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BGSProcedureGuardArea, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x1406e33c0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureGuard, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x1406e3410  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureGuardArea, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x1406e3460
template BGSProcedureTyped<BGSProcedureBase, kProcedureGuardAreaParamTypes>::BGSProcedureTyped();

// @f4 0x1406e34b0
template BGSProcedureTyped<BGSProcedureBase, kProcedureGuardParamTypes>::BGSProcedureTyped();

// @f4 0x1406e3530  shared/ai/BGSProcedureGuard.h:53
BGSProcedureGuard::BGSProcedureGuard()
{
}

// @f4 0x1406e3580  shared/ai/BGSProcedureGuard.h:81
BGSProcedureGuardArea::BGSProcedureGuardArea()
{
}

// @f4 0x1406e3680
// The scalar deleting destructor of AutoRegisterCreator<BGSProcedureGuard, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>: made by the compiler.

// @f4 0x1406e36d0
// The scalar deleting destructor of AutoRegisterCreator<BGSProcedureGuardArea, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>: made by the compiler.

// @f4 0x1406e3720
// The scalar deleting destructor of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureGuard, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>: made by the compiler.

// @f4 0x1406e3770
// The scalar deleting destructor of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureGuardArea, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>: made by the compiler.

// @f4 0x1406e37c0
// The scalar deleting destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureGuardAreaParamTypes>: made by the compiler.

// @f4 0x1406e3820
// The scalar deleting destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureGuardParamTypes>: made by the compiler.

// @f4 0x1406e38d0
// The scalar deleting destructor of BSTDerivedCreator<BGSProcedureGuard, IProcedure>: made by the compiler.

// @f4 0x1406e3920
// The scalar deleting destructor of BSTDerivedCreator<BGSProcedureGuardArea, IProcedure>: made by the compiler.

// @f4 0x1406e3970
// The scalar deleting destructor of BGSProcedureGuard: made by the compiler.

// @f4 0x1406e39d0
// The scalar deleting destructor of BGSProcedureGuardArea: made by the compiler.

// @f4 0x1406e3aa0  bssystem/bstcreatefactory.h:110
template IProcedure* BSTDerivedCreator<BGSProcedureGuard, IProcedure>::Create() const;

// @f4 0x1406e3b40  bssystem/bstcreatefactory.h:110
template IProcedure* BSTDerivedCreator<BGSProcedureGuardArea, IProcedure>::Create() const;

// @f4 0x1406e3be0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<BGSProcedureGuard, IProcedure>::Destroy(const IProcedure*) const;

// @f4 0x1406e3c00  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<BGSProcedureGuardArea, IProcedure>::Destroy(const IProcedure*) const;

// @f4 0x1406e3c20  shared/ai/BGSProcedureGuard.h:62
bool BGSProcedureGuard::GetMentalOnly() const
{
    return true;
}

// @f4 0x1406e3c30  shared/ai/BGSProcedureGuard.h:90
bool BGSProcedureGuardArea::GetMentalOnly() const
{
    return true;
}

// @f4 0x1406e3c40  shared/ai/BGSProcedure.h:354
template bool BGSProcedureTyped<BGSProcedureBase, kProcedureGuardAreaParamTypes>::GetParamRequired(unsigned int) const;

// @f4 0x1406e3c60  shared/ai/BGSProcedure.h:354
template bool BGSProcedureTyped<BGSProcedureBase, kProcedureGuardParamTypes>::GetParamRequired(unsigned int) const;

// @f4 0x1406e3ca0  shared/ai/BGSProcedure.h:342
template const char* BGSProcedureTyped<BGSProcedureBase, kProcedureGuardAreaParamTypes>::QExpectedParamName(unsigned int) const;

// @f4 0x1406e3cc0  shared/ai/BGSProcedure.h:342
template const char* BGSProcedureTyped<BGSProcedureBase, kProcedureGuardParamTypes>::QExpectedParamName(unsigned int) const;

// @f4 0x1406e3ce0  shared/ai/BGSProcedure.h:336
template const IPackageDataTypeCheck& BGSProcedureTyped<BGSProcedureBase, kProcedureGuardAreaParamTypes>::QExpectedParamType(unsigned int) const;

// @f4 0x1406e3d00  shared/ai/BGSProcedure.h:336
template const IPackageDataTypeCheck& BGSProcedureTyped<BGSProcedureBase, kProcedureGuardParamTypes>::QExpectedParamType(unsigned int) const;

// @f4 0x1406e3d20  shared/ai/BGSProcedure.h:348
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureGuardAreaParamTypes>::QExpectedParamTypeName(unsigned int) const;

// @f4 0x1406e3d40  shared/ai/BGSProcedure.h:348
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureGuardParamTypes>::QExpectedParamTypeName(unsigned int) const;

// @f4 0x1406e3d60  shared/ai/BGSProcedure.h:313
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureGuardAreaParamTypes>::QType() const;

// @f4 0x1406e3d70  shared/ai/BGSProcedure.h:313
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureGuardParamTypes>::QType() const;

// @f4 0x1406e3d90  shared/ai/BGSProcedure.h:314
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureGuardAreaParamTypes>::QTypeS();

// @f4 0x1406e3da0  shared/ai/BGSProcedure.h:314
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureGuardParamTypes>::QTypeS();

// @f4 0x142a5c0e0  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::ProcedureTypeName;

// @f4 0x142a5c100  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureGuardAreaParamTypes>::ProcedureTypeName;

// @f4 0x142a5c120  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureGuardParamTypes>::ProcedureTypeName;

// @f4 0x142bba890
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bba8a0
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureGuardAreaParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bba8b0
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureGuardParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bba980
// The destructor of the static object in BGSProcedureGuard::InitSDM: made by the compiler.

// @f4 0x142bba990
// The destructor of the static object in BGSProcedureGuardArea::InitSDM: made by the compiler.
