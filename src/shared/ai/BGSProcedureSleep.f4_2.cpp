// Functions of shared/ai/BGSProcedureSleep in the original source (src: PDB 1.10.155): what the procedure classes get from the shared definition.
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTCreateFactoryManager.h"
#include "IBSTCreator.inl"
#include "types/BGSProcedureActivate.h"
#include "types/BGSProcedureDone.h"
#include "types/BGSProcedureSit.h"
#include "types/BGSProcedureSleep.h"

// @f4 0x1406fed00  shared/ai/BGSProcedureSleep.cpp:67
unsigned int BGSProcedureSit::GetNumParamsExpected() const
{
    return 1;
}

// @f4 0x1406fed10  shared/ai/BGSProcedureSleep.cpp:74
bool BGSProcedureSit::GetCanSucceed() const
{
    return true;
}

// @f4 0x1406ff450  shared/ai/BGSProcedureSleep.cpp:207
bool BGSProcedureSit::GetContinueWhenDone() const
{
    return true;
}

// @f4 0x1406ff4f0  shared/ai/BGSProcedureSleep.cpp:83
void BGSProcedureSit::InitSDM()
{
    ProcedureTypeName = BSFixedString("Sit");
    static AutoRegisterCreator<BGSProcedureSit, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>> autoRegBGSProcedureSit(ProcedureTypeName);
}

// @f4 0x1406ff620  shared/ai/BGSProcedureSleep.cpp:401
unsigned int BGSProcedureSleep::GetNumParamsExpected() const
{
    return 1;
}

// @f4 0x1406ff630  shared/ai/BGSProcedureSleep.cpp:408
bool BGSProcedureSleep::GetCanSucceed() const
{
    return true;
}

// @f4 0x1406ffbd0  shared/ai/BGSProcedureSleep.cpp:496
bool BGSProcedureSleep::GetContinueWhenDone() const
{
    return true;
}

// @f4 0x1406ffc70  shared/ai/BGSProcedureSleep.cpp:417
void BGSProcedureSleep::InitSDM()
{
    ProcedureTypeName = BSFixedString("Sleep");
    static AutoRegisterCreator<BGSProcedureSleep, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>> autoRegBGSProcedureSleep(ProcedureTypeName);
}

// @f4 0x140701530  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BGSProcedureSit, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140701580  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BGSProcedureSleep, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x1407015d0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSit, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140701620  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSleep, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140701670
template BGSProcedureTyped<BGSProcedureBase, kProcedureSitParamTypes>::BGSProcedureTyped();

// @f4 0x1407016c0
template BGSProcedureTyped<BGSProcedureBase, kProcedureSleepParamTypes>::BGSProcedureTyped();

// @f4 0x140701760  shared/ai/BGSProcedureSleep.h:49
BGSProcedureSit::BGSProcedureSit()
{
}

// @f4 0x1407017b0  shared/ai/BGSProcedureSleep.h:74
BGSProcedureSleep::BGSProcedureSleep()
{
}

// @f4 0x1407018e0
// The scalar deleting destructor of AutoRegisterCreator<BGSProcedureSit, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>: made by the compiler.

// @f4 0x140701930
// The scalar deleting destructor of AutoRegisterCreator<BGSProcedureSleep, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>: made by the compiler.

// @f4 0x140701980
// The scalar deleting destructor of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSit, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>: made by the compiler.

// @f4 0x1407019d0
// The scalar deleting destructor of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSleep, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>: made by the compiler.

// @f4 0x140701a20
// The scalar deleting destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureSitParamTypes>: made by the compiler.

// @f4 0x140701a80
// The scalar deleting destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureSleepParamTypes>: made by the compiler.

// @f4 0x140701b30
// The scalar deleting destructor of BSTDerivedCreator<BGSProcedureSit, IProcedure>: made by the compiler.

// @f4 0x140701b80
// The scalar deleting destructor of BSTDerivedCreator<BGSProcedureSleep, IProcedure>: made by the compiler.

// @f4 0x140701bd0
// The scalar deleting destructor of BGSProcedureSit: made by the compiler.

// @f4 0x140701cc0
// The scalar deleting destructor of BGSProcedureSleep: made by the compiler.

// @f4 0x140701d30  bssystem/bstcreatefactory.h:110
template IProcedure* BSTDerivedCreator<BGSProcedureSit, IProcedure>::Create() const;

// @f4 0x140701dd0  bssystem/bstcreatefactory.h:110
template IProcedure* BSTDerivedCreator<BGSProcedureSleep, IProcedure>::Create() const;

// @f4 0x140701e70  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<BGSProcedureSit, IProcedure>::Destroy(const IProcedure*) const;

// @f4 0x140701e90  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<BGSProcedureSleep, IProcedure>::Destroy(const IProcedure*) const;

// @f4 0x140701eb0  shared/ai/BGSProcedure.h:354
template bool BGSProcedureTyped<BGSProcedureBase, kProcedureSitParamTypes>::GetParamRequired(unsigned int) const;

// @f4 0x140701ed0  shared/ai/BGSProcedure.h:354
template bool BGSProcedureTyped<BGSProcedureBase, kProcedureSleepParamTypes>::GetParamRequired(unsigned int) const;

// @f4 0x140701ef0  shared/ai/BGSProcedure.h:342
template const char* BGSProcedureTyped<BGSProcedureBase, kProcedureSitParamTypes>::QExpectedParamName(unsigned int) const;

// @f4 0x140701f10  shared/ai/BGSProcedure.h:342
template const char* BGSProcedureTyped<BGSProcedureBase, kProcedureSleepParamTypes>::QExpectedParamName(unsigned int) const;

// @f4 0x140701f30  shared/ai/BGSProcedure.h:336
template const IPackageDataTypeCheck& BGSProcedureTyped<BGSProcedureBase, kProcedureSitParamTypes>::QExpectedParamType(unsigned int) const;

// @f4 0x140701f50  shared/ai/BGSProcedure.h:336
template const IPackageDataTypeCheck& BGSProcedureTyped<BGSProcedureBase, kProcedureSleepParamTypes>::QExpectedParamType(unsigned int) const;

// @f4 0x140701f70  shared/ai/BGSProcedure.h:348
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureSitParamTypes>::QExpectedParamTypeName(unsigned int) const;

// @f4 0x140701f90  shared/ai/BGSProcedure.h:348
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureSleepParamTypes>::QExpectedParamTypeName(unsigned int) const;

// @f4 0x140701fb0  shared/ai/BGSProcedure.h:313
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureSitParamTypes>::QType() const;

// @f4 0x140701fc0  shared/ai/BGSProcedure.h:313
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureSleepParamTypes>::QType() const;

// @f4 0x140701fe0  shared/ai/BGSProcedure.h:314
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureSitParamTypes>::QTypeS();

// @f4 0x140701ff0  shared/ai/BGSProcedure.h:314
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureSleepParamTypes>::QTypeS();

// @f4 0x142a5fa40  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureActivateParamTypes>::ProcedureTypeName;

// @f4 0x142a5fa60  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::ProcedureTypeName;

// @f4 0x142a5fa80  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureSitParamTypes>::ProcedureTypeName;

// @f4 0x142a5faa0  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureSleepParamTypes>::ProcedureTypeName;

// @f4 0x142bbbad0
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureActivateParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bbbae0
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bbbaf0
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureSitParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bbbb00
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureSleepParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bbbbe0
// The destructor of the static object in BGSProcedureSit::InitSDM: made by the compiler.

// @f4 0x142bbbbf0
// The destructor of the static object in BGSProcedureSleep::InitSDM: made by the compiler.
