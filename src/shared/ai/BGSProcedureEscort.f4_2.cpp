// Functions of shared/ai/BGSProcedureEscort in the original source (src: PDB 1.10.155): what the procedure classes get from the shared definition.
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTCreateFactoryManager.h"
#include "IBSTCreator.inl"
#include "types/BGSProcedureDone.h"
#include "types/BGSProcedureEscort.h"

// @f4 0x1406cd400  shared/ai/BGSProcedureEscort.cpp:110
unsigned int BGSProcedureEscort::GetNumParamsExpected() const
{
    return 17;
}

// @f4 0x1406cd690  shared/ai/BGSProcedureEscort.cpp:117
void BGSProcedureEscort::InitSDM()
{
    ProcedureTypeName = BSFixedString("Escort");
    static AutoRegisterCreator<BGSProcedureEscort, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>> autoRegBGSProcedureEscort(ProcedureTypeName);
}

// @f4 0x1406d1120  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BGSProcedureEscort, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x1406d1170  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureEscort, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x1406d11c0
template BGSProcedureTyped<BGSProcedureBase, kProcedureEscortParamTypes>::BGSProcedureTyped();

// @f4 0x1406d1280  shared/ai/BGSProcedureEscort.h:67
BGSProcedureEscort::BGSProcedureEscort()
{
}

// @f4 0x1406d1450
// The scalar deleting destructor of AutoRegisterCreator<BGSProcedureEscort, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>: made by the compiler.

// @f4 0x1406d14a0
// The scalar deleting destructor of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureEscort, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>: made by the compiler.

// @f4 0x1406d14f0
// The scalar deleting destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureEscortParamTypes>: made by the compiler.

// @f4 0x1406d15a0
// The scalar deleting destructor of BSTDerivedCreator<BGSProcedureEscort, IProcedure>: made by the compiler.

// @f4 0x1406d15f0
// The scalar deleting destructor of BGSProcedureEscort: made by the compiler.

// @f4 0x1406d1740  bssystem/bstcreatefactory.h:110
template IProcedure* BSTDerivedCreator<BGSProcedureEscort, IProcedure>::Create() const;

// @f4 0x1406d17e0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<BGSProcedureEscort, IProcedure>::Destroy(const IProcedure*) const;

// @f4 0x1406d1800  shared/ai/BGSProcedure.h:354
template bool BGSProcedureTyped<BGSProcedureBase, kProcedureEscortParamTypes>::GetParamRequired(unsigned int) const;

// @f4 0x1406d1850  shared/ai/BGSProcedure.h:342
template const char* BGSProcedureTyped<BGSProcedureBase, kProcedureEscortParamTypes>::QExpectedParamName(unsigned int) const;

// @f4 0x1406d1870  shared/ai/BGSProcedure.h:336
template const IPackageDataTypeCheck& BGSProcedureTyped<BGSProcedureBase, kProcedureEscortParamTypes>::QExpectedParamType(unsigned int) const;

// @f4 0x1406d1890  shared/ai/BGSProcedure.h:348
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureEscortParamTypes>::QExpectedParamTypeName(unsigned int) const;

// @f4 0x1406d18d0  shared/ai/BGSProcedure.h:313
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureEscortParamTypes>::QType() const;

// @f4 0x1406d18f0  shared/ai/BGSProcedure.h:314
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureEscortParamTypes>::QTypeS();

// @f4 0x142a59570  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::ProcedureTypeName;

// @f4 0x142a59590  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureEscortParamTypes>::ProcedureTypeName;

// @f4 0x142bb9b00
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bb9b10
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureEscortParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bb9be0
// The destructor of the static object in BGSProcedureEscort::InitSDM: made by the compiler.
