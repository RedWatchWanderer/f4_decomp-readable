// Functions of shared/ai/BGSProcedureTravel in the original source (src: PDB 1.10.155): what the procedure classes get from the shared definition.
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTCreateFactoryManager.h"
#include "IBSTCreator.inl"
#include "types/BGSProcedureDone.h"
#include "types/BGSProcedureTravel.h"

// @f4 0x140702150  shared/ai/BGSProcedureTravel.cpp:88
unsigned int BGSProcedureTravel::GetNumParamsExpected() const
{
    return 8;
}

// @f4 0x140702500  shared/ai/BGSProcedureTravel.cpp:208
bool BGSProcedureTravel::GetContinueWhenDone() const
{
    return true;
}

// @f4 0x140702510  shared/ai/BGSProcedureTravel.cpp:95
void BGSProcedureTravel::InitSDM()
{
    ProcedureTypeName = BSFixedString("Travel");
    static AutoRegisterCreator<BGSProcedureTravel, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>> autoRegBGSProcedureTravel(ProcedureTypeName);
}

// @f4 0x1407050f0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BGSProcedureTravel, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140705140  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureTravel, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140705190
template BGSProcedureTyped<BGSProcedureBase, kProcedureTravelParamTypes>::BGSProcedureTyped();

// @f4 0x140705200  shared/ai/BGSProcedureTravel.h:48
BGSProcedureTravel::BGSProcedureTravel()
{
}

// @f4 0x1407052b0
// The scalar deleting destructor of AutoRegisterCreator<BGSProcedureTravel, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>: made by the compiler.

// @f4 0x140705300
// The scalar deleting destructor of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureTravel, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>: made by the compiler.

// @f4 0x140705350
// The scalar deleting destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureTravelParamTypes>: made by the compiler.

// @f4 0x140705400
// The scalar deleting destructor of BSTDerivedCreator<BGSProcedureTravel, IProcedure>: made by the compiler.

// @f4 0x140705450
// The scalar deleting destructor of BGSProcedureTravel: made by the compiler.

// @f4 0x140705540  bssystem/bstcreatefactory.h:110
template IProcedure* BSTDerivedCreator<BGSProcedureTravel, IProcedure>::Create() const;

// @f4 0x1407055e0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<BGSProcedureTravel, IProcedure>::Destroy(const IProcedure*) const;

// @f4 0x140705610  shared/ai/BGSProcedure.h:354
template bool BGSProcedureTyped<BGSProcedureBase, kProcedureTravelParamTypes>::GetParamRequired(unsigned int) const;

// @f4 0x140705630  shared/ai/BGSProcedure.h:342
template const char* BGSProcedureTyped<BGSProcedureBase, kProcedureTravelParamTypes>::QExpectedParamName(unsigned int) const;

// @f4 0x140705650  shared/ai/BGSProcedure.h:336
template const IPackageDataTypeCheck& BGSProcedureTyped<BGSProcedureBase, kProcedureTravelParamTypes>::QExpectedParamType(unsigned int) const;

// @f4 0x140705670  shared/ai/BGSProcedure.h:348
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureTravelParamTypes>::QExpectedParamTypeName(unsigned int) const;

// @f4 0x140705690  shared/ai/BGSProcedure.h:313
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureTravelParamTypes>::QType() const;

// @f4 0x1407056b0  shared/ai/BGSProcedure.h:314
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureTravelParamTypes>::QTypeS();

// @f4 0x142a5fed0  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::ProcedureTypeName;

// @f4 0x142a5fef0  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureTravelParamTypes>::ProcedureTypeName;

// @f4 0x142bbbca0
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bbbcb0
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureTravelParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bbbd80
// The destructor of the static object in BGSProcedureTravel::InitSDM: made by the compiler.
