// Functions of shared/ai/BGSProcedurePatrol in the original source (src: PDB 1.10.155): what the procedure classes get from the shared definition.
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTCreateFactoryManager.h"
#include "IBSTCreator.inl"
#include "types/BGSProcedureDone.h"
#include "types/BGSProcedurePatrol.h"
#include "types/BGSProcedureSit.h"
#include "types/BGSProcedureSleep.h"
#include "types/BGSProcedureUseIdleMarker.h"

// @f4 0x1406ec000  shared/ai/BGSProcedurePatrol.cpp:159
unsigned int BGSProcedurePatrol::GetNumParamsExpected() const
{
    return 7;
}

// @f4 0x1406ec650  shared/ai/BGSProcedurePatrol.cpp:164
void BGSProcedurePatrol::InitSDM()
{
    ProcedureTypeName = BSFixedString("Patrol");
    static AutoRegisterCreator<BGSProcedurePatrol, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>> autoRegBGSProcedurePatrol(ProcedureTypeName);
}

// @f4 0x1406f1540  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BGSProcedurePatrol, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x1406f1590  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedurePatrol, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x1406f15e0
template BGSProcedureTyped<BGSProcedureBase, kProcedurePatrolParamTypes>::BGSProcedureTyped();

// @f4 0x1406f1730  shared/ai/BGSProcedurePatrol.h:59
BGSProcedurePatrol::BGSProcedurePatrol()
{
}

// @f4 0x1406f19e0
// The scalar deleting destructor of AutoRegisterCreator<BGSProcedurePatrol, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>: made by the compiler.

// @f4 0x1406f1a30
// The scalar deleting destructor of AutoRegisterFactory<BSTDerivedCreator<BGSProcedurePatrol, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>: made by the compiler.

// @f4 0x1406f1a80
// The scalar deleting destructor of BGSProcedureTyped<BGSProcedureBase, kProcedurePatrolParamTypes>: made by the compiler.

// @f4 0x1406f1b30
// The scalar deleting destructor of BSTDerivedCreator<BGSProcedurePatrol, IProcedure>: made by the compiler.

// @f4 0x1406f1b80
// The scalar deleting destructor of BGSProcedurePatrol: made by the compiler.

// @f4 0x1406f1e80  bssystem/bstcreatefactory.h:110
template IProcedure* BSTDerivedCreator<BGSProcedurePatrol, IProcedure>::Create() const;

// @f4 0x1406f1f20  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<BGSProcedurePatrol, IProcedure>::Destroy(const IProcedure*) const;

// @f4 0x1406f1fb0  shared/ai/BGSProcedure.h:354
template bool BGSProcedureTyped<BGSProcedureBase, kProcedurePatrolParamTypes>::GetParamRequired(unsigned int) const;

// @f4 0x1406f2030  shared/ai/BGSProcedure.h:342
template const char* BGSProcedureTyped<BGSProcedureBase, kProcedurePatrolParamTypes>::QExpectedParamName(unsigned int) const;

// @f4 0x1406f2050  shared/ai/BGSProcedure.h:336
template const IPackageDataTypeCheck& BGSProcedureTyped<BGSProcedureBase, kProcedurePatrolParamTypes>::QExpectedParamType(unsigned int) const;

// @f4 0x1406f2070  shared/ai/BGSProcedure.h:348
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedurePatrolParamTypes>::QExpectedParamTypeName(unsigned int) const;

// @f4 0x1406f20b0  shared/ai/BGSProcedure.h:313
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedurePatrolParamTypes>::QType() const;

// @f4 0x1406f20d0  shared/ai/BGSProcedure.h:314
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedurePatrolParamTypes>::QTypeS();

// @f4 0x1406f20e0  shared/ai/BGSProcedure.h:314
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureUseIdleMarkerParamTypes>::QTypeS();

// @f4 0x142a5de80  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::ProcedureTypeName;

// @f4 0x142a5dea0  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedurePatrolParamTypes>::ProcedureTypeName;

// @f4 0x142a5dec0  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureSitParamTypes>::ProcedureTypeName;

// @f4 0x142a5dee0  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureSleepParamTypes>::ProcedureTypeName;

// @f4 0x142a5df00  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureUseIdleMarkerParamTypes>::ProcedureTypeName;

// @f4 0x142bbb260
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bbb270
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedurePatrolParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bbb280
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureSitParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bbb290
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureSleepParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bbb2a0
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureUseIdleMarkerParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bbb390
// The destructor of the static object in BGSProcedurePatrol::InitSDM: made by the compiler.
