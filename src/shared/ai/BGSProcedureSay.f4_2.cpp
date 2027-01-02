// Functions of shared/ai/BGSProcedureSay in the original source (src: PDB 1.10.155): what the procedure classes get from the shared definition.
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTCreateFactoryManager.h"
#include "IBSTCreator.inl"
#include "types/BGSProcedureDone.h"
#include "types/BGSProcedureSay.h"

// @f4 0x1406fdcf0  shared/ai/BGSProcedureSay.cpp:54
unsigned int BGSProcedureSay::GetNumParamsExpected() const
{
    return 5;
}

// @f4 0x1406fe100  shared/ai/BGSProcedureSay.cpp:61
void BGSProcedureSay::InitSDM()
{
    ProcedureTypeName = BSFixedString("Say");
    static AutoRegisterCreator<BGSProcedureSay, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>> autoRegBGSProcedureSay(ProcedureTypeName);
}

// @f4 0x1406fe720  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BGSProcedureSay, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x1406fe770  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSay, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x1406fe7c0
template BGSProcedureTyped<BGSProcedureBase, kProcedureSayParamTypes>::BGSProcedureTyped();

// @f4 0x1406fe820  shared/ai/BGSProcedureSay.h:49
BGSProcedureSay::BGSProcedureSay()
{
}

// @f4 0x1406fe8c0
// The scalar deleting destructor of AutoRegisterCreator<BGSProcedureSay, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>: made by the compiler.

// @f4 0x1406fe910
// The scalar deleting destructor of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSay, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>: made by the compiler.

// @f4 0x1406fe960
// The scalar deleting destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureSayParamTypes>: made by the compiler.

// @f4 0x1406fe9c0
// The scalar deleting destructor of BSTDerivedCreator<BGSProcedureSay, IProcedure>: made by the compiler.

// @f4 0x1406fea10
// The scalar deleting destructor of BGSProcedureSay: made by the compiler.

// @f4 0x1406fea70  bssystem/bstcreatefactory.h:110
template IProcedure* BSTDerivedCreator<BGSProcedureSay, IProcedure>::Create() const;

// @f4 0x1406feb10  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<BGSProcedureSay, IProcedure>::Destroy(const IProcedure*) const;

// @f4 0x1406feb30  shared/ai/BGSProcedureSay.h:56
bool BGSProcedureSay::GetMentalOnly() const
{
    return true;
}

// @f4 0x1406feb40  shared/ai/BGSProcedure.h:354
template bool BGSProcedureTyped<BGSProcedureBase, kProcedureSayParamTypes>::GetParamRequired(unsigned int) const;

// @f4 0x1406feb70  shared/ai/BGSProcedure.h:342
template const char* BGSProcedureTyped<BGSProcedureBase, kProcedureSayParamTypes>::QExpectedParamName(unsigned int) const;

// @f4 0x1406feb90  shared/ai/BGSProcedure.h:336
template const IPackageDataTypeCheck& BGSProcedureTyped<BGSProcedureBase, kProcedureSayParamTypes>::QExpectedParamType(unsigned int) const;

// @f4 0x1406febb0  shared/ai/BGSProcedure.h:348
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureSayParamTypes>::QExpectedParamTypeName(unsigned int) const;

// @f4 0x1406febd0  shared/ai/BGSProcedure.h:313
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureSayParamTypes>::QType() const;

// @f4 0x1406febe0  shared/ai/BGSProcedure.h:314
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureSayParamTypes>::QTypeS();

// @f4 0x142a5f530  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::ProcedureTypeName;

// @f4 0x142a5f550  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureSayParamTypes>::ProcedureTypeName;

// @f4 0x142bbb930
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bbb940
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureSayParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bbba00
// The destructor of the static object in BGSProcedureSay::InitSDM: made by the compiler.
