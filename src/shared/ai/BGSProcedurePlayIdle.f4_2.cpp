// Functions of shared/ai/BGSProcedurePlayIdle in the original source (src: PDB 1.10.155): what the procedure classes get from the shared definition.
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTCreateFactoryManager.h"
#include "IBSTCreator.inl"
#include "types/BGSProcedureDone.h"
#include "types/BGSProcedurePlayIdle.h"

// @f4 0x140012a90  shared/ai/BGSProcedurePlayIdle.cpp:69
unsigned int BGSProcedurePlayIdle::GetNumParamsExpected() const
{
    return 1;
}

// @f4 0x140012aa0  shared/ai/BGSProcedurePlayIdle.cpp:87
void BGSProcedurePlayIdle::InitExecState(BGSProcessContext&) const
{
}

// @f4 0x140012ab0  shared/ai/BGSProcedurePlayIdle.cpp:95
void BGSProcedurePlayIdle::InitActorLocation(BGSProcessContext&, BGSVisitProceduresInitActorLocation&) const
{
}

// @f4 0x140012b40  shared/ai/BGSProcedurePlayIdle.cpp:75
void BGSProcedurePlayIdle::InitSDM()
{
    ProcedureTypeName = BSFixedString("PlayIdle");
    static AutoRegisterCreator<BGSProcedurePlayIdle, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>> autoRegBGSProcedurePlayIdle(ProcedureTypeName);
}

// @f4 0x1400139c0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BGSProcedurePlayIdle, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140013a10  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedurePlayIdle, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140013a70
template BGSProcedureTyped<BGSProcedureBase, kProcedurePlayIdleParamTypes>::BGSProcedureTyped();

// @f4 0x140013ce0  shared/ai/BGSProcedurePlayIdle.h:55
BGSProcedurePlayIdle::BGSProcedurePlayIdle()
{
}

// @f4 0x140013fd0
// The scalar deleting destructor of AutoRegisterCreator<BGSProcedurePlayIdle, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>: made by the compiler.

// @f4 0x140014020
// The scalar deleting destructor of AutoRegisterFactory<BSTDerivedCreator<BGSProcedurePlayIdle, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>: made by the compiler.

// @f4 0x1400140c0
// The scalar deleting destructor of BGSProcedureTyped<BGSProcedureBase, kProcedurePlayIdleParamTypes>: made by the compiler.

// @f4 0x140014170
// The scalar deleting destructor of BSTDerivedCreator<BGSProcedurePlayIdle, IProcedure>: made by the compiler.

// @f4 0x140014290
// The scalar deleting destructor of BGSProcedurePlayIdle: made by the compiler.

// @f4 0x1400144e0  bssystem/bstcreatefactory.h:110
template IProcedure* BSTDerivedCreator<BGSProcedurePlayIdle, IProcedure>::Create() const;

// @f4 0x140014630  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<BGSProcedurePlayIdle, IProcedure>::Destroy(const IProcedure*) const;

// @f4 0x1400146d0  shared/ai/BGSProcedure.h:354
template bool BGSProcedureTyped<BGSProcedureBase, kProcedurePlayIdleParamTypes>::GetParamRequired(unsigned int) const;

// @f4 0x140014820  shared/ai/BGSProcedure.h:342
template const char* BGSProcedureTyped<BGSProcedureBase, kProcedurePlayIdleParamTypes>::QExpectedParamName(unsigned int) const;

// @f4 0x140014840  shared/ai/BGSProcedure.h:336
template const IPackageDataTypeCheck& BGSProcedureTyped<BGSProcedureBase, kProcedurePlayIdleParamTypes>::QExpectedParamType(unsigned int) const;

// @f4 0x140014860  shared/ai/BGSProcedure.h:348
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedurePlayIdleParamTypes>::QExpectedParamTypeName(unsigned int) const;

// @f4 0x140014900  shared/ai/BGSProcedure.h:313
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedurePlayIdleParamTypes>::QType() const;

// @f4 0x140014930  shared/ai/BGSProcedure.h:314
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedurePlayIdleParamTypes>::QTypeS();

// @f4 0x1429a0740  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::ProcedureTypeName;

// @f4 0x1429a0760  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedurePlayIdleParamTypes>::ProcedureTypeName;

// @f4 0x142b51ad0
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142b51ae0
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedurePlayIdleParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142b51bb0
// The destructor of the static object in BGSProcedurePlayIdle::InitSDM: made by the compiler.
