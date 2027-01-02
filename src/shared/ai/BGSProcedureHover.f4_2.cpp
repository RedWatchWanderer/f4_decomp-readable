// Functions of shared/ai/BGSProcedureHover in the original source (src: PDB 1.10.155): what the procedure classes get from the shared definition.
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTCreateFactoryManager.h"
#include "IBSTCreator.inl"
#include "types/BGSProcedureDone.h"
#include "types/BGSProcedureHover.h"

// @f4 0x1406e5170  shared/ai/BGSProcedureHover.cpp:83
unsigned int BGSProcedureHover::GetNumParamsExpected() const
{
    return 2;
}

// @f4 0x1406e5440  shared/ai/BGSProcedureHover.cpp:238
bool BGSProcedureHover::GetContinueWhenDone() const
{
    return true;
}

// @f4 0x1406e5520  shared/ai/BGSProcedureHover.cpp:88
void BGSProcedureHover::InitSDM()
{
    ProcedureTypeName = BSFixedString("Hover");
    static AutoRegisterCreator<BGSProcedureHover, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>> autoRegBGSProcedureHover(ProcedureTypeName);
}

// @f4 0x1406e67c0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BGSProcedureHover, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x1406e6810  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureHover, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x1406e6860
template BGSProcedureTyped<BGSProcedureBase, kProcedureHoverParamTypes>::BGSProcedureTyped();

// @f4 0x1406e68f0  shared/ai/BGSProcedureHover.h:50
BGSProcedureHover::BGSProcedureHover()
{
}

// @f4 0x1406e6a20
// The scalar deleting destructor of AutoRegisterCreator<BGSProcedureHover, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>: made by the compiler.

// @f4 0x1406e6a70
// The scalar deleting destructor of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureHover, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>: made by the compiler.

// @f4 0x1406e6ac0
// The scalar deleting destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureHoverParamTypes>: made by the compiler.

// @f4 0x1406e6b70
// The scalar deleting destructor of BSTDerivedCreator<BGSProcedureHover, IProcedure>: made by the compiler.

// @f4 0x1406e6bc0
// The scalar deleting destructor of BGSProcedureHover: made by the compiler.

// @f4 0x1406e6cc0  bssystem/bstcreatefactory.h:110
template IProcedure* BSTDerivedCreator<BGSProcedureHover, IProcedure>::Create() const;

// @f4 0x1406e6d60  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<BGSProcedureHover, IProcedure>::Destroy(const IProcedure*) const;

// @f4 0x1406e6d80  shared/ai/BGSProcedure.h:354
template bool BGSProcedureTyped<BGSProcedureBase, kProcedureHoverParamTypes>::GetParamRequired(unsigned int) const;

// @f4 0x1406e6db0  shared/ai/BGSProcedure.h:342
template const char* BGSProcedureTyped<BGSProcedureBase, kProcedureHoverParamTypes>::QExpectedParamName(unsigned int) const;

// @f4 0x1406e6dd0  shared/ai/BGSProcedure.h:336
template const IPackageDataTypeCheck& BGSProcedureTyped<BGSProcedureBase, kProcedureHoverParamTypes>::QExpectedParamType(unsigned int) const;

// @f4 0x1406e6df0  shared/ai/BGSProcedure.h:348
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureHoverParamTypes>::QExpectedParamTypeName(unsigned int) const;

// @f4 0x1406e6e10  shared/ai/BGSProcedure.h:313
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureHoverParamTypes>::QType() const;

// @f4 0x1406e6e30  shared/ai/BGSProcedure.h:314
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureHoverParamTypes>::QTypeS();

// @f4 0x142a5cbf0  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::ProcedureTypeName;

// @f4 0x142a5cc10  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureHoverParamTypes>::ProcedureTypeName;

// @f4 0x142bbabc0
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bbabd0
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureHoverParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bbaca0
// The destructor of the static object in BGSProcedureHover::InitSDM: made by the compiler.
