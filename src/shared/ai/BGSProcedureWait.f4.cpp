// Functions of shared/ai/BGSProcedureWait in the original source (src: PDB 1.10.155): what the procedure classes get from the shared definition.
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTCreateFactoryManager.h"
#include "IBSTCreator.inl"
#include "types/BGSProcedureDone.h"
#include "types/BGSProcedureWait.h"

// @f4 0x140713ff0  shared/ai/BGSProcedureWait.cpp:45
unsigned int BGSProcedureWait::GetNumParamsExpected() const
{
    return 2;
}

// @f4 0x140714120  shared/ai/BGSProcedureWait.cpp:52
void BGSProcedureWait::InitSDM()
{
    ProcedureTypeName = BSFixedString("Wait");
    static AutoRegisterCreator<BGSProcedureWait, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>> autoRegBGSProcedureWait(ProcedureTypeName);
}

// @f4 0x140714750  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BGSProcedureWait, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x1407147a0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureWait, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x1407147f0
template BGSProcedureTyped<BGSProcedureBase, kProcedureWaitParamTypes>::BGSProcedureTyped();

// @f4 0x140714850  shared/ai/BGSProcedureWait.h:47
BGSProcedureWait::BGSProcedureWait()
{
}

// @f4 0x1407148f0
// The scalar deleting destructor of AutoRegisterCreator<BGSProcedureWait, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>: made by the compiler.

// @f4 0x140714940
// The scalar deleting destructor of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureWait, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>: made by the compiler.

// @f4 0x140714990
// The scalar deleting destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureWaitParamTypes>: made by the compiler.

// @f4 0x1407149f0
// The scalar deleting destructor of BSTDerivedCreator<BGSProcedureWait, IProcedure>: made by the compiler.

// @f4 0x140714a40
// The scalar deleting destructor of BGSProcedureWait: made by the compiler.

// @f4 0x140714aa0  bssystem/bstcreatefactory.h:110
template IProcedure* BSTDerivedCreator<BGSProcedureWait, IProcedure>::Create() const;

// @f4 0x140714b40  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<BGSProcedureWait, IProcedure>::Destroy(const IProcedure*) const;

// @f4 0x140714b60  shared/ai/BGSProcedureWait.h:54
bool BGSProcedureWait::GetMentalOnly() const
{
    return true;
}

// @f4 0x140714b70  shared/ai/BGSProcedure.h:354
template bool BGSProcedureTyped<BGSProcedureBase, kProcedureWaitParamTypes>::GetParamRequired(unsigned int) const;

// @f4 0x140714b90  shared/ai/BGSProcedure.h:342
template const char* BGSProcedureTyped<BGSProcedureBase, kProcedureWaitParamTypes>::QExpectedParamName(unsigned int) const;

// @f4 0x140714bb0  shared/ai/BGSProcedure.h:336
template const IPackageDataTypeCheck& BGSProcedureTyped<BGSProcedureBase, kProcedureWaitParamTypes>::QExpectedParamType(unsigned int) const;

// @f4 0x140714bd0  shared/ai/BGSProcedure.h:348
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureWaitParamTypes>::QExpectedParamTypeName(unsigned int) const;

// @f4 0x140714bf0  shared/ai/BGSProcedure.h:313
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureWaitParamTypes>::QType() const;

// @f4 0x140714c00  shared/ai/BGSProcedure.h:314
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureWaitParamTypes>::QTypeS();

// @f4 0x142a61c30  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::ProcedureTypeName;

// @f4 0x142a61c50  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureWaitParamTypes>::ProcedureTypeName;

// @f4 0x142bbc450
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bbc460
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureWaitParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bbc520
// The destructor of the static object in BGSProcedureWait::InitSDM: made by the compiler.
