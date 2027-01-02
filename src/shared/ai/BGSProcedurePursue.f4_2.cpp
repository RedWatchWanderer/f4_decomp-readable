// Functions of shared/ai/BGSProcedurePursue in the original source (src: PDB 1.10.155): what the procedure classes get from the shared definition.
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTCreateFactoryManager.h"
#include "IBSTCreator.inl"
#include "types/BGSProcedureDone.h"
#include "types/BGSProcedureFollow.h"
#include "types/BGSProcedureFollowTo.h"
#include "types/BGSProcedurePursue.h"

// @f4 0x1406f2230  shared/ai/BGSProcedurePursue.cpp:66
unsigned int BGSProcedurePursue::GetNumParamsExpected() const
{
    return 4;
}

// @f4 0x1406f25b0  shared/ai/BGSProcedurePursue.cpp:73
void BGSProcedurePursue::InitSDM()
{
    ProcedureTypeName = BSFixedString("Pursue");
    static AutoRegisterCreator<BGSProcedurePursue, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>> autoRegBGSProcedurePursue(ProcedureTypeName);
}

// @f4 0x1406f2b20  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BGSProcedurePursue, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x1406f2b70  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedurePursue, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x1406f2bc0
template BGSProcedureTyped<BGSProcedureBase, kProcedurePursueParamTypes>::BGSProcedureTyped();

// @f4 0x1406f2c20
// The constructor of BGSProcedurePursue: made by the compiler, the original has none of its own.

// @f4 0x1406f2cc0
// The scalar deleting destructor of AutoRegisterCreator<BGSProcedurePursue, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>: made by the compiler.

// @f4 0x1406f2d10
// The scalar deleting destructor of AutoRegisterFactory<BSTDerivedCreator<BGSProcedurePursue, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>: made by the compiler.

// @f4 0x1406f2d60
// The scalar deleting destructor of BGSProcedureTyped<BGSProcedureBase, kProcedurePursueParamTypes>: made by the compiler.

// @f4 0x1406f2dc0
// The scalar deleting destructor of BSTDerivedCreator<BGSProcedurePursue, IProcedure>: made by the compiler.

// @f4 0x1406f2e10
// The scalar deleting destructor of BGSProcedurePursue: made by the compiler.

// @f4 0x1406f2e70  bssystem/bstcreatefactory.h:110
template IProcedure* BSTDerivedCreator<BGSProcedurePursue, IProcedure>::Create() const;

// @f4 0x1406f2f10  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<BGSProcedurePursue, IProcedure>::Destroy(const IProcedure*) const;

// @f4 0x1406f2f30  shared/ai/BGSProcedure.h:354
template bool BGSProcedureTyped<BGSProcedureBase, kProcedurePursueParamTypes>::GetParamRequired(unsigned int) const;

// @f4 0x1406f2f50  shared/ai/BGSProcedure.h:342
template const char* BGSProcedureTyped<BGSProcedureBase, kProcedurePursueParamTypes>::QExpectedParamName(unsigned int) const;

// @f4 0x1406f2f70  shared/ai/BGSProcedure.h:336
template const IPackageDataTypeCheck& BGSProcedureTyped<BGSProcedureBase, kProcedurePursueParamTypes>::QExpectedParamType(unsigned int) const;

// @f4 0x1406f2f90  shared/ai/BGSProcedure.h:348
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedurePursueParamTypes>::QExpectedParamTypeName(unsigned int) const;

// @f4 0x1406f2fb0  shared/ai/BGSProcedure.h:313
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedurePursueParamTypes>::QType() const;

// @f4 0x1406f2fc0  shared/ai/BGSProcedure.h:314
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedurePursueParamTypes>::QTypeS();

// @f4 0x142a5e4e0  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::ProcedureTypeName;

// @f4 0x142a5e500  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureFollowParamTypes>::ProcedureTypeName;

// @f4 0x142a5e520  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureFollowToParamTypes>::ProcedureTypeName;

// @f4 0x142a5e540  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedurePursueParamTypes>::ProcedureTypeName;

// @f4 0x142bbb440
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bbb450
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureFollowParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bbb460
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureFollowToParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bbb470
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedurePursueParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bbb530
// The destructor of the static object in BGSProcedurePursue::InitSDM: made by the compiler.
