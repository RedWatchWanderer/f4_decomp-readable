// Functions of shared/ai/BGSProcedureEat in the original source (src: PDB 1.10.155): what the procedure classes get from the shared definition.
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTCreateFactoryManager.h"
#include "IBSTCreator.inl"
#include "types/BGSProcedureActivate.h"
#include "types/BGSProcedureDone.h"
#include "types/BGSProcedureEat.h"

// @f4 0x1406cbc10  shared/ai/BGSProcedureEat.cpp:82
unsigned int BGSProcedureEat::GetNumParamsExpected() const
{
    return 2;
}

// @f4 0x1406cbdf0  shared/ai/BGSProcedureEat.cpp:91
void BGSProcedureEat::InitSDM()
{
    ProcedureTypeName = BSFixedString("Eat");
    static AutoRegisterCreator<BGSProcedureEat, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>> autoRegBGSProcedureEat(ProcedureTypeName);
}

// @f4 0x1406cce20  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BGSProcedureEat, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x1406cce70  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureEat, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x1406ccec0
template BGSProcedureTyped<BGSProcedureBase, kProcedureEatParamTypes>::BGSProcedureTyped();

// @f4 0x1406ccf20  shared/ai/BGSProcedureEat.h:50
BGSProcedureEat::BGSProcedureEat()
{
}

// @f4 0x1406ccfc0
// The scalar deleting destructor of AutoRegisterCreator<BGSProcedureEat, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>: made by the compiler.

// @f4 0x1406cd010
// The scalar deleting destructor of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureEat, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>: made by the compiler.

// @f4 0x1406cd060
// The scalar deleting destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureEatParamTypes>: made by the compiler.

// @f4 0x1406cd0c0
// The scalar deleting destructor of BSTDerivedCreator<BGSProcedureEat, IProcedure>: made by the compiler.

// @f4 0x1406cd110
// The scalar deleting destructor of BGSProcedureEat: made by the compiler.

// @f4 0x1406cd170  bssystem/bstcreatefactory.h:110
template IProcedure* BSTDerivedCreator<BGSProcedureEat, IProcedure>::Create() const;

// @f4 0x1406cd210  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<BGSProcedureEat, IProcedure>::Destroy(const IProcedure*) const;

// @f4 0x1406cd230  shared/ai/BGSProcedureEat.h:54
bool BGSProcedureEat::GetCanSucceed() const
{
    return false;
}

// @f4 0x1406cd250  shared/ai/BGSProcedure.h:354
template bool BGSProcedureTyped<BGSProcedureBase, kProcedureEatParamTypes>::GetParamRequired(unsigned int) const;

// @f4 0x1406cd270  shared/ai/BGSProcedure.h:342
template const char* BGSProcedureTyped<BGSProcedureBase, kProcedureEatParamTypes>::QExpectedParamName(unsigned int) const;

// @f4 0x1406cd290  shared/ai/BGSProcedure.h:336
template const IPackageDataTypeCheck& BGSProcedureTyped<BGSProcedureBase, kProcedureEatParamTypes>::QExpectedParamType(unsigned int) const;

// @f4 0x1406cd2b0  shared/ai/BGSProcedure.h:348
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureEatParamTypes>::QExpectedParamTypeName(unsigned int) const;

// @f4 0x1406cd2d0  shared/ai/BGSProcedure.h:313
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureEatParamTypes>::QType() const;

// @f4 0x1406cd2e0  shared/ai/BGSProcedure.h:314
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureEatParamTypes>::QTypeS();

// @f4 0x142a590e0  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureActivateParamTypes>::ProcedureTypeName;

// @f4 0x142a59100  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::ProcedureTypeName;

// @f4 0x142a59120  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureEatParamTypes>::ProcedureTypeName;

// @f4 0x142bb9930
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureActivateParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bb9940
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bb9950
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureEatParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bb9a30
// The destructor of the static object in BGSProcedureEat::InitSDM: made by the compiler.
