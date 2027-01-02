// Functions of shared/ai/BGSProcedureWander in the original source (src: PDB 1.10.155): what the procedure classes get from the shared definition.
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTCreateFactoryManager.h"
#include "IBSTCreator.inl"
#include "types/BGSProcedureDone.h"
#include "types/BGSProcedureTravel.h"
#include "types/BGSProcedureWander.h"

// @f4 0x140714d20  shared/ai/BGSProcedureWander.cpp:75
unsigned int BGSProcedureWander::GetNumParamsExpected() const
{
    return 4;
}

// @f4 0x140714f60  shared/ai/BGSProcedureWander.cpp:82
void BGSProcedureWander::InitSDM()
{
    ProcedureTypeName = BSFixedString("Wander");
    static AutoRegisterCreator<BGSProcedureWander, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>> autoRegBGSProcedureWander(ProcedureTypeName);
}

// @f4 0x1407165d0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BGSProcedureWander, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140716620  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureWander, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140716670
template BGSProcedureTyped<BGSProcedureBase, kProcedureWanderParamTypes>::BGSProcedureTyped();

// @f4 0x140716700  shared/ai/BGSProcedureWander.h:56
BGSProcedureWander::BGSProcedureWander()
{
}

// @f4 0x1407167e0
// The scalar deleting destructor of AutoRegisterCreator<BGSProcedureWander, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>: made by the compiler.

// @f4 0x140716830
// The scalar deleting destructor of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureWander, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>: made by the compiler.

// @f4 0x140716880
// The scalar deleting destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureWanderParamTypes>: made by the compiler.

// @f4 0x140716930
// The scalar deleting destructor of BSTDerivedCreator<BGSProcedureWander, IProcedure>: made by the compiler.

// @f4 0x140716980
// The scalar deleting destructor of BGSProcedureWander: made by the compiler.

// @f4 0x140716a80  bssystem/bstcreatefactory.h:110
template IProcedure* BSTDerivedCreator<BGSProcedureWander, IProcedure>::Create() const;

// @f4 0x140716b20  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<BGSProcedureWander, IProcedure>::Destroy(const IProcedure*) const;

// @f4 0x140716b40  shared/ai/BGSProcedure.h:354
template bool BGSProcedureTyped<BGSProcedureBase, kProcedureWanderParamTypes>::GetParamRequired(unsigned int) const;

// @f4 0x140716b60  shared/ai/BGSProcedure.h:342
template const char* BGSProcedureTyped<BGSProcedureBase, kProcedureWanderParamTypes>::QExpectedParamName(unsigned int) const;

// @f4 0x140716b80  shared/ai/BGSProcedure.h:336
template const IPackageDataTypeCheck& BGSProcedureTyped<BGSProcedureBase, kProcedureWanderParamTypes>::QExpectedParamType(unsigned int) const;

// @f4 0x140716ba0  shared/ai/BGSProcedure.h:348
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureWanderParamTypes>::QExpectedParamTypeName(unsigned int) const;

// @f4 0x140716bd0  shared/ai/BGSProcedure.h:313
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureWanderParamTypes>::QType() const;

// @f4 0x140716bf0  shared/ai/BGSProcedure.h:314
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureWanderParamTypes>::QTypeS();

// @f4 0x142a62040  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::ProcedureTypeName;

// @f4 0x142a62060  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureTravelParamTypes>::ProcedureTypeName;

// @f4 0x142a62080  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureWanderParamTypes>::ProcedureTypeName;

// @f4 0x142bbc5d0
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bbc5e0
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureTravelParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bbc5f0
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureWanderParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bbc6d0
// The destructor of the static object in BGSProcedureWander::InitSDM: made by the compiler.
