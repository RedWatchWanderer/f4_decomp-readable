// Functions of shared/ai/BGSProcedureUseMagic in the original source (src: PDB 1.10.155): what the procedure classes get from the shared definition.
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTCreateFactoryManager.h"
#include "IBSTCreator.inl"
#include "types/BGSProcedureDone.h"
#include "types/BGSProcedureTravel.h"
#include "types/BGSProcedureUseMagic.h"

// @f4 0x14070b930  shared/ai/BGSProcedureUseMagic.cpp:136
unsigned int BGSProcedureUseMagic::GetNumParamsExpected() const
{
    return 11;
}

// @f4 0x14070bb60  shared/ai/BGSProcedureUseMagic.cpp:143
void BGSProcedureUseMagic::InitSDM()
{
    ProcedureTypeName = BSFixedString("UseMagic");
    static AutoRegisterCreator<BGSProcedureUseMagic, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>> autoRegBGSProcedureUseMagic(ProcedureTypeName);
}

// @f4 0x14070e5f0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BGSProcedureUseMagic, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x14070e640  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUseMagic, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x14070e690
template BGSProcedureTyped<BGSProcedureBase, kProcedureUseMagicParamTypes>::BGSProcedureTyped();

// @f4 0x14070e710  shared/ai/BGSProcedureUseMagic.h:66
BGSProcedureUseMagic::BGSProcedureUseMagic()
{
}

// @f4 0x14070e7f0
// The scalar deleting destructor of AutoRegisterCreator<BGSProcedureUseMagic, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>: made by the compiler.

// @f4 0x14070e840
// The scalar deleting destructor of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUseMagic, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>: made by the compiler.

// @f4 0x14070e890
// The scalar deleting destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureUseMagicParamTypes>: made by the compiler.

// @f4 0x14070e940
// The scalar deleting destructor of BSTDerivedCreator<BGSProcedureUseMagic, IProcedure>: made by the compiler.

// @f4 0x14070e9e0
// The scalar deleting destructor of BGSProcedureUseMagic: made by the compiler.

// @f4 0x14070eae0  bssystem/bstcreatefactory.h:110
template IProcedure* BSTDerivedCreator<BGSProcedureUseMagic, IProcedure>::Create() const;

// @f4 0x14070eb80  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<BGSProcedureUseMagic, IProcedure>::Destroy(const IProcedure*) const;

// @f4 0x14070ebd0  shared/ai/BGSProcedure.h:354
template bool BGSProcedureTyped<BGSProcedureBase, kProcedureUseMagicParamTypes>::GetParamRequired(unsigned int) const;

// @f4 0x14070ebf0  shared/ai/BGSProcedure.h:342
template const char* BGSProcedureTyped<BGSProcedureBase, kProcedureUseMagicParamTypes>::QExpectedParamName(unsigned int) const;

// @f4 0x14070ec10  shared/ai/BGSProcedure.h:336
template const IPackageDataTypeCheck& BGSProcedureTyped<BGSProcedureBase, kProcedureUseMagicParamTypes>::QExpectedParamType(unsigned int) const;

// @f4 0x14070ec30  shared/ai/BGSProcedure.h:348
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureUseMagicParamTypes>::QExpectedParamTypeName(unsigned int) const;

// @f4 0x14070ec90  shared/ai/BGSProcedure.h:313
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureUseMagicParamTypes>::QType() const;

// @f4 0x14070ecb0  shared/ai/BGSProcedure.h:314
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureUseMagicParamTypes>::QTypeS();

// @f4 0x142a60b90  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::ProcedureTypeName;

// @f4 0x142a60bb0  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureTravelParamTypes>::ProcedureTypeName;

// @f4 0x142a60bd0  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureUseMagicParamTypes>::ProcedureTypeName;

// @f4 0x142bbc100
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bbc110
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureTravelParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bbc120
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureUseMagicParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bbc200
// The destructor of the static object in BGSProcedureUseMagic::InitSDM: made by the compiler.
