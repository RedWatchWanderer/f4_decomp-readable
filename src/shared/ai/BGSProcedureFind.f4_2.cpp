// Functions of shared/ai/BGSProcedureFind in the original source (src: PDB 1.10.155): what the procedure classes get from the shared definition.
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTCreateFactoryManager.h"
#include "IBSTCreator.inl"
#include "types/BGSProcedureDone.h"
#include "types/BGSProcedureFind.h"

// @f4 0x1406d1b60  shared/ai/BGSProcedureFind.cpp:114
unsigned int BGSProcedureFind::GetNumParamsExpected() const
{
    return 6;
}

// @f4 0x1406d2260  shared/ai/BGSProcedureFind.cpp:123
void BGSProcedureFind::InitSDM()
{
    ProcedureTypeName = BSFixedString("Find");
    static AutoRegisterCreator<BGSProcedureFind, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>> autoRegBGSProcedureFind(ProcedureTypeName);
}

// @f4 0x1406d3550  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BGSProcedureFind, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x1406d35a0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFind, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x1406d3600
template BGSProcedureTyped<BGSProcedureBase, kProcedureFindParamTypes>::BGSProcedureTyped();

// @f4 0x1406d3660  shared/ai/BGSProcedureFind.h:62
BGSProcedureFind::BGSProcedureFind()
{
}

// @f4 0x1406d37f0
// The scalar deleting destructor of AutoRegisterCreator<BGSProcedureFind, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>: made by the compiler.

// @f4 0x1406d3840
// The scalar deleting destructor of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFind, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>: made by the compiler.

// @f4 0x1406d38e0
// The scalar deleting destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureFindParamTypes>: made by the compiler.

// @f4 0x1406d3940
// The scalar deleting destructor of BSTDerivedCreator<BGSProcedureFind, IProcedure>: made by the compiler.

// @f4 0x1406d3990
// The scalar deleting destructor of BGSProcedureFind: made by the compiler.

// @f4 0x1406d39f0  bssystem/bstcreatefactory.h:110
template IProcedure* BSTDerivedCreator<BGSProcedureFind, IProcedure>::Create() const;

// @f4 0x1406d3a90  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<BGSProcedureFind, IProcedure>::Destroy(const IProcedure*) const;

// @f4 0x1406d3ac0  shared/ai/BGSProcedureFind.h:72
bool BGSProcedureFind::GetMentalOnly() const
{
    return true;
}

// @f4 0x1406d3ad0  shared/ai/BGSProcedure.h:354
template bool BGSProcedureTyped<BGSProcedureBase, kProcedureFindParamTypes>::GetParamRequired(unsigned int) const;

// @f4 0x1406d3b00  shared/ai/BGSProcedure.h:342
template const char* BGSProcedureTyped<BGSProcedureBase, kProcedureFindParamTypes>::QExpectedParamName(unsigned int) const;

// @f4 0x1406d3b20  shared/ai/BGSProcedure.h:336
template const IPackageDataTypeCheck& BGSProcedureTyped<BGSProcedureBase, kProcedureFindParamTypes>::QExpectedParamType(unsigned int) const;

// @f4 0x1406d3b40  shared/ai/BGSProcedure.h:348
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureFindParamTypes>::QExpectedParamTypeName(unsigned int) const;

// @f4 0x1406d3bc0  shared/ai/BGSProcedure.h:313
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureFindParamTypes>::QType() const;

// @f4 0x1406d3bd0  shared/ai/BGSProcedure.h:314
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureFindParamTypes>::QTypeS();

// @f4 0x142a59e70  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::ProcedureTypeName;

// @f4 0x142a59e90  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureFindParamTypes>::ProcedureTypeName;

// @f4 0x142bb9cb0
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bb9cc0
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureFindParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bb9da0
// The destructor of the static object in BGSProcedureFind::InitSDM: made by the compiler.
