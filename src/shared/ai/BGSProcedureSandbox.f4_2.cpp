// Functions of shared/ai/BGSProcedureSandbox in the original source (src: PDB 1.10.155): what the procedure classes get from the shared definition.
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTCreateFactoryManager.h"
#include "IBSTCreator.inl"
#include "types/BGSProcedureDone.h"
#include "types/BGSProcedureEat.h"
#include "types/BGSProcedureSandbox.h"
#include "types/BGSProcedureSit.h"
#include "types/BGSProcedureSleep.h"
#include "types/BGSProcedureUseIdleMarker.h"
#include "types/BGSProcedureWander.h"

// @f4 0x1406f3460  shared/ai/BGSProcedureSandbox.cpp:259
unsigned int BGSProcedureSandbox::GetNumParamsExpected() const
{
    return 16;
}

// @f4 0x1406f40b0  shared/ai/BGSProcedureSandbox.cpp:266
void BGSProcedureSandbox::InitSDM()
{
    ProcedureTypeName = BSFixedString("Sandbox");
    static AutoRegisterCreator<BGSProcedureSandbox, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>> autoRegBGSProcedureSandbox(ProcedureTypeName);
}

// @f4 0x1406fbeb0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BGSProcedureSandbox, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x1406fbf00  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSandbox, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x1406fbf50
template BGSProcedureTyped<BGSProcedureBase, kProcedureSandboxParamTypes>::BGSProcedureTyped();

// @f4 0x1406fc2c0  shared/ai/BGSProcedureSandbox.h:206
BGSProcedureSandbox::BGSProcedureSandbox()
{
}

// @f4 0x1406fc7b0
// The scalar deleting destructor of AutoRegisterCreator<BGSProcedureSandbox, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>: made by the compiler.

// @f4 0x1406fc800
// The scalar deleting destructor of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSandbox, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>: made by the compiler.

// @f4 0x1406fc850
// The scalar deleting destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureSandboxParamTypes>: made by the compiler.

// @f4 0x1406fc900
// The scalar deleting destructor of BSTDerivedCreator<BGSProcedureSandbox, IProcedure>: made by the compiler.

// @f4 0x1406fc950
// The scalar deleting destructor of BGSProcedureSandbox: made by the compiler.

// @f4 0x1406fcf00  bssystem/bstcreatefactory.h:110
template IProcedure* BSTDerivedCreator<BGSProcedureSandbox, IProcedure>::Create() const;

// @f4 0x1406fcfa0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<BGSProcedureSandbox, IProcedure>::Destroy(const IProcedure*) const;

// @f4 0x1406fd120  shared/ai/BGSProcedure.h:354
template bool BGSProcedureTyped<BGSProcedureBase, kProcedureSandboxParamTypes>::GetParamRequired(unsigned int) const;

// @f4 0x1406fd1c0  shared/ai/BGSProcedureSandbox.h:215
bool BGSProcedureSandbox::GetSandbox() const
{
    return true;
}

// @f4 0x1406fd6e0  shared/ai/BGSProcedure.h:342
template const char* BGSProcedureTyped<BGSProcedureBase, kProcedureSandboxParamTypes>::QExpectedParamName(unsigned int) const;

// @f4 0x1406fd700  shared/ai/BGSProcedure.h:336
template const IPackageDataTypeCheck& BGSProcedureTyped<BGSProcedureBase, kProcedureSandboxParamTypes>::QExpectedParamType(unsigned int) const;

// @f4 0x1406fd720  shared/ai/BGSProcedure.h:348
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureSandboxParamTypes>::QExpectedParamTypeName(unsigned int) const;

// @f4 0x1406fd7d0  shared/ai/BGSProcedure.h:313
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureSandboxParamTypes>::QType() const;

// @f4 0x1406fd7f0  shared/ai/BGSProcedure.h:314
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureSandboxParamTypes>::QTypeS();

// @f4 0x142a5ea30  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::ProcedureTypeName;

// @f4 0x142a5ea50  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureEatParamTypes>::ProcedureTypeName;

// @f4 0x142a5ea70  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureSandboxParamTypes>::ProcedureTypeName;

// @f4 0x142a5ea90  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureSitParamTypes>::ProcedureTypeName;

// @f4 0x142a5eab0  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureSleepParamTypes>::ProcedureTypeName;

// @f4 0x142a5ead0  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureUseIdleMarkerParamTypes>::ProcedureTypeName;

// @f4 0x142a5eaf0  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureWanderParamTypes>::ProcedureTypeName;

// @f4 0x142bbb600
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bbb610
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureEatParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bbb620
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureSandboxParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bbb630
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureSitParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bbb640
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureSleepParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bbb650
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureUseIdleMarkerParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bbb660
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureWanderParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bbb780
// The destructor of the static object in BGSProcedureSandbox::InitSDM: made by the compiler.
