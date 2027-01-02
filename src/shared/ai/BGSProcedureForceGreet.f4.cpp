// Functions of shared/ai/BGSProcedureForceGreet in the original source (src: PDB 1.10.155): what the procedure classes get from the shared definition.
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTCreateFactoryManager.h"
#include "IBSTCreator.inl"
#include "types/BGSProcedureDialogueActivate.h"
#include "types/BGSProcedureDone.h"
#include "types/BGSProcedureForceGreet.h"

// @f4 0x1406e0d20  shared/ai/BGSProcedureForceGreet.cpp:62
unsigned int BGSProcedureForceGreet::GetNumParamsExpected() const
{
    return 3;
}

// @f4 0x1406e1020  shared/ai/BGSProcedureForceGreet.cpp:69
void BGSProcedureForceGreet::InitSDM()
{
    ProcedureTypeName = BSFixedString("ForceGreet");
    static AutoRegisterCreator<BGSProcedureForceGreet, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>> autoRegBGSProcedureForceGreet(ProcedureTypeName);
}

// @f4 0x1406e15a0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BGSProcedureForceGreet, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x1406e15f0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureForceGreet, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x1406e1640
template BGSProcedureTyped<BGSProcedureBase, kProcedureForceGreetParamTypes>::BGSProcedureTyped();

// @f4 0x1406e16a0  shared/ai/BGSProcedureForceGreet.h:49
BGSProcedureForceGreet::BGSProcedureForceGreet()
{
}

// @f4 0x1406e1740
// The scalar deleting destructor of AutoRegisterCreator<BGSProcedureForceGreet, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>: made by the compiler.

// @f4 0x1406e1790
// The scalar deleting destructor of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureForceGreet, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>: made by the compiler.

// @f4 0x1406e17e0
// The scalar deleting destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureForceGreetParamTypes>: made by the compiler.

// @f4 0x1406e1840
// The scalar deleting destructor of BSTDerivedCreator<BGSProcedureForceGreet, IProcedure>: made by the compiler.

// @f4 0x1406e1890
// The scalar deleting destructor of BGSProcedureForceGreet: made by the compiler.

// @f4 0x1406e18f0  bssystem/bstcreatefactory.h:110
template IProcedure* BSTDerivedCreator<BGSProcedureForceGreet, IProcedure>::Create() const;

// @f4 0x1406e19b0  shared/ai/BGSProcedure.h:354
template bool BGSProcedureTyped<BGSProcedureBase, kProcedureForceGreetParamTypes>::GetParamRequired(unsigned int) const;

// @f4 0x1406e19d0  shared/ai/BGSProcedureForceGreet.h:59
bool BGSProcedureForceGreet::IsForceGreet() const
{
    return true;
}

// @f4 0x1406e19f0  shared/ai/BGSProcedure.h:342
template const char* BGSProcedureTyped<BGSProcedureBase, kProcedureForceGreetParamTypes>::QExpectedParamName(unsigned int) const;

// @f4 0x1406e1a10  shared/ai/BGSProcedure.h:336
template const IPackageDataTypeCheck& BGSProcedureTyped<BGSProcedureBase, kProcedureForceGreetParamTypes>::QExpectedParamType(unsigned int) const;

// @f4 0x1406e1a30  shared/ai/BGSProcedure.h:348
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureForceGreetParamTypes>::QExpectedParamTypeName(unsigned int) const;

// @f4 0x1406e1a50  shared/ai/BGSProcedure.h:313
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureForceGreetParamTypes>::QType() const;

// @f4 0x1406e1a60  shared/ai/BGSProcedure.h:314
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureForceGreetParamTypes>::QTypeS();

// @f4 0x142a5bc40  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureDialogueActivateParamTypes>::ProcedureTypeName;

// @f4 0x142a5bc60  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::ProcedureTypeName;

// @f4 0x142a5bc80  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureForceGreetParamTypes>::ProcedureTypeName;

// @f4 0x142bba6e0
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureDialogueActivateParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bba6f0
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bba700
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureForceGreetParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bba7c0
// The destructor of the static object in BGSProcedureForceGreet::InitSDM: made by the compiler.
