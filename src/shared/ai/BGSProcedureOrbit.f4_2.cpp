// Functions of shared/ai/BGSProcedureOrbit in the original source (src: PDB 1.10.155): what the procedure classes get from the shared definition.
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTCreateFactoryManager.h"
#include "IBSTCreator.inl"
#include "types/BGSProcedureDone.h"
#include "types/BGSProcedureOrbit.h"

// @f4 0x1406ea210  shared/ai/BGSProcedureOrbit.cpp:69
unsigned int BGSProcedureOrbit::GetNumParamsExpected() const
{
    return 5;
}

// @f4 0x1406ea4f0  shared/ai/BGSProcedureOrbit.cpp:244
bool BGSProcedureOrbit::GetContinueWhenDone() const
{
    return true;
}

// @f4 0x1406ea5a0  shared/ai/BGSProcedureOrbit.cpp:74
void BGSProcedureOrbit::InitSDM()
{
    ProcedureTypeName = BSFixedString("Orbit");
    static AutoRegisterCreator<BGSProcedureOrbit, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>> autoRegBGSProcedureOrbit(ProcedureTypeName);
}

// @f4 0x1406eb840  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BGSProcedureOrbit, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x1406eb890  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureOrbit, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x1406eb8e0
template BGSProcedureTyped<BGSProcedureBase, kProcedureOrbitParamTypes>::BGSProcedureTyped();

// @f4 0x1406eb970  shared/ai/BGSProcedureOrbit.h:50
BGSProcedureOrbit::BGSProcedureOrbit()
{
}

// @f4 0x1406eba60
// The scalar deleting destructor of AutoRegisterCreator<BGSProcedureOrbit, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>: made by the compiler.

// @f4 0x1406ebab0
// The scalar deleting destructor of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureOrbit, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>: made by the compiler.

// @f4 0x1406ebb00
// The scalar deleting destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureOrbitParamTypes>: made by the compiler.

// @f4 0x1406ebbb0
// The scalar deleting destructor of BSTDerivedCreator<BGSProcedureOrbit, IProcedure>: made by the compiler.

// @f4 0x1406ebc00
// The scalar deleting destructor of BGSProcedureOrbit: made by the compiler.

// @f4 0x1406ebd00  bssystem/bstcreatefactory.h:110
template IProcedure* BSTDerivedCreator<BGSProcedureOrbit, IProcedure>::Create() const;

// @f4 0x1406ebda0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<BGSProcedureOrbit, IProcedure>::Destroy(const IProcedure*) const;

// @f4 0x1406ebdc0  shared/ai/BGSProcedure.h:354
template bool BGSProcedureTyped<BGSProcedureBase, kProcedureOrbitParamTypes>::GetParamRequired(unsigned int) const;

// @f4 0x1406ebde0  shared/ai/BGSProcedure.h:342
template const char* BGSProcedureTyped<BGSProcedureBase, kProcedureOrbitParamTypes>::QExpectedParamName(unsigned int) const;

// @f4 0x1406ebe00  shared/ai/BGSProcedure.h:336
template const IPackageDataTypeCheck& BGSProcedureTyped<BGSProcedureBase, kProcedureOrbitParamTypes>::QExpectedParamType(unsigned int) const;

// @f4 0x1406ebe20  shared/ai/BGSProcedure.h:348
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureOrbitParamTypes>::QExpectedParamTypeName(unsigned int) const;

// @f4 0x1406ebe40  shared/ai/BGSProcedure.h:313
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureOrbitParamTypes>::QType() const;

// @f4 0x1406ebe60  shared/ai/BGSProcedure.h:314
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureOrbitParamTypes>::QTypeS();

// @f4 0x142a5d960  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::ProcedureTypeName;

// @f4 0x142a5d980  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureOrbitParamTypes>::ProcedureTypeName;

// @f4 0x142bbb0b0
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bbb0c0
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureOrbitParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bbb190
// The destructor of the static object in BGSProcedureOrbit::InitSDM: made by the compiler.
