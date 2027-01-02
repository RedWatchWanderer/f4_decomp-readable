// Functions of shared/ai/BGSProcedureHoldPosition in the original source (src: PDB 1.10.155): what the procedure classes get from the shared definition.
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTCreateFactoryManager.h"
#include "IBSTCreator.inl"
#include "types/BGSProcedureDone.h"
#include "types/BGSProcedureHoldPosition.h"

// @f4 0x1406e3ee0  shared/ai/BGSProcedureHoldPosition.cpp:58
unsigned int BGSProcedureHoldPosition::GetNumParamsExpected() const
{
    return 3;
}

// @f4 0x1406e4040  shared/ai/BGSProcedureHoldPosition.cpp:65
void BGSProcedureHoldPosition::InitSDM()
{
    ProcedureTypeName = BSFixedString("HoldPosition");
    static AutoRegisterCreator<BGSProcedureHoldPosition, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>> autoRegBGSProcedureHoldPosition(ProcedureTypeName);
}

// @f4 0x1406e4b80  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BGSProcedureHoldPosition, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x1406e4bd0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureHoldPosition, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x1406e4c20
template BGSProcedureTyped<BGSProcedureBase, kProcedureHoldPositionParamTypes>::BGSProcedureTyped();

// @f4 0x1406e4c80  shared/ai/BGSProcedureHoldPosition.h:49
BGSProcedureHoldPosition::BGSProcedureHoldPosition()
{
}

// @f4 0x1406e4d20
// The scalar deleting destructor of AutoRegisterCreator<BGSProcedureHoldPosition, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>: made by the compiler.

// @f4 0x1406e4d70
// The scalar deleting destructor of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureHoldPosition, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>: made by the compiler.

// @f4 0x1406e4dc0
// The scalar deleting destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureHoldPositionParamTypes>: made by the compiler.

// @f4 0x1406e4e20
// The scalar deleting destructor of BSTDerivedCreator<BGSProcedureHoldPosition, IProcedure>: made by the compiler.

// @f4 0x1406e4e70
// The scalar deleting destructor of BGSProcedureHoldPosition: made by the compiler.

// @f4 0x1406e4ed0  bssystem/bstcreatefactory.h:110
template IProcedure* BSTDerivedCreator<BGSProcedureHoldPosition, IProcedure>::Create() const;

// @f4 0x1406e4f70  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<BGSProcedureHoldPosition, IProcedure>::Destroy(const IProcedure*) const;

// @f4 0x1406e4f90  shared/ai/BGSProcedureHoldPosition.h:57
bool BGSProcedureHoldPosition::GetCombatProcedure() const
{
    return true;
}

// @f4 0x1406e4fa0  shared/ai/BGSProcedureHoldPosition.h:56
bool BGSProcedureHoldPosition::GetMentalOnly() const
{
    return true;
}

// @f4 0x1406e4fb0  shared/ai/BGSProcedure.h:354
template bool BGSProcedureTyped<BGSProcedureBase, kProcedureHoldPositionParamTypes>::GetParamRequired(unsigned int) const;

// @f4 0x1406e4fe0  shared/ai/BGSProcedure.h:342
template const char* BGSProcedureTyped<BGSProcedureBase, kProcedureHoldPositionParamTypes>::QExpectedParamName(unsigned int) const;

// @f4 0x1406e5000  shared/ai/BGSProcedure.h:336
template const IPackageDataTypeCheck& BGSProcedureTyped<BGSProcedureBase, kProcedureHoldPositionParamTypes>::QExpectedParamType(unsigned int) const;

// @f4 0x1406e5020  shared/ai/BGSProcedure.h:348
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureHoldPositionParamTypes>::QExpectedParamTypeName(unsigned int) const;

// @f4 0x1406e5040  shared/ai/BGSProcedure.h:313
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureHoldPositionParamTypes>::QType() const;

// @f4 0x1406e5050  shared/ai/BGSProcedure.h:314
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureHoldPositionParamTypes>::QTypeS();

// @f4 0x142a5c7a0  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::ProcedureTypeName;

// @f4 0x142a5c7c0  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureHoldPositionParamTypes>::ProcedureTypeName;

// @f4 0x142bbaa40
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bbaa50
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureHoldPositionParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bbab10
// The destructor of the static object in BGSProcedureHoldPosition::InitSDM: made by the compiler.
