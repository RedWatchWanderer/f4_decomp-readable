// Functions of shared/ai/BGSProcedureFlee in the original source (src: PDB 1.10.155): what the procedure classes get from the shared definition.
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTCreateFactoryManager.h"
#include "IBSTCreator.inl"
#include "types/BGSProcedureDone.h"
#include "types/BGSProcedureFlee.h"
#include "types/BGSProcedureTravel.h"

// @f4 0x1406d3d20  shared/ai/BGSProcedureFlee.cpp:106
unsigned int BGSProcedureFlee::GetNumParamsExpected() const
{
    return 11;
}

// @f4 0x1406d3dd0  shared/ai/BGSProcedureFlee.cpp:113
void BGSProcedureFlee::InitSDM()
{
    ProcedureTypeName = BSFixedString("Flee");
    static AutoRegisterCreator<BGSProcedureFlee, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>> autoRegBGSProcedureFlee(ProcedureTypeName);
}

// @f4 0x1406d7e50  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BGSProcedureFlee, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x1406d7ea0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFlee, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x1406d7ef0
template BGSProcedureTyped<BGSProcedureBase, kProcedureFleeParamTypes>::BGSProcedureTyped();

// @f4 0x1406d7fa0  shared/ai/BGSProcedureFlee.h:54
BGSProcedureFlee::BGSProcedureFlee()
{
}

// @f4 0x1406d8120
// The scalar deleting destructor of AutoRegisterCreator<BGSProcedureFlee, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>: made by the compiler.

// @f4 0x1406d8170
// The scalar deleting destructor of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFlee, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>: made by the compiler.

// @f4 0x1406d81c0
// The scalar deleting destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureFleeParamTypes>: made by the compiler.

// @f4 0x1406d8300
// The scalar deleting destructor of BSTDerivedCreator<BGSProcedureFlee, IProcedure>: made by the compiler.

// @f4 0x1406d8350
// The scalar deleting destructor of BGSProcedureFlee: made by the compiler.

// @f4 0x1406d8430  bssystem/bstcreatefactory.h:110
template IProcedure* BSTDerivedCreator<BGSProcedureFlee, IProcedure>::Create() const;

// @f4 0x1406d8560  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<BGSProcedureFlee, IProcedure>::Destroy(const IProcedure*) const;

// @f4 0x1406d85a0  shared/ai/BGSProcedure.h:354
template bool BGSProcedureTyped<BGSProcedureBase, kProcedureFleeParamTypes>::GetParamRequired(unsigned int) const;

// @f4 0x1406d85e0  shared/ai/BGSProcedure.h:342
template const char* BGSProcedureTyped<BGSProcedureBase, kProcedureFleeParamTypes>::QExpectedParamName(unsigned int) const;

// @f4 0x1406d8600  shared/ai/BGSProcedure.h:336
template const IPackageDataTypeCheck& BGSProcedureTyped<BGSProcedureBase, kProcedureFleeParamTypes>::QExpectedParamType(unsigned int) const;

// @f4 0x1406d8620  shared/ai/BGSProcedure.h:348
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureFleeParamTypes>::QExpectedParamTypeName(unsigned int) const;

// @f4 0x1406d8660  shared/ai/BGSProcedure.h:313
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureFleeParamTypes>::QType() const;

// @f4 0x1406d8680  shared/ai/BGSProcedure.h:314
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureFleeParamTypes>::QTypeS();

// @f4 0x142a5a3f0  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::ProcedureTypeName;

// @f4 0x142a5a410  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureFleeParamTypes>::ProcedureTypeName;

// @f4 0x142a5a430  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureTravelParamTypes>::ProcedureTypeName;

// @f4 0x142bb9e70
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bb9e80
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureFleeParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bb9e90
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureTravelParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bb9f60
// The destructor of the static object in BGSProcedureFlee::InitSDM: made by the compiler.
