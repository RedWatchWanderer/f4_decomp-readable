// Functions of shared/ai/BGSProcedureStayAway in the original source (src: PDB 1.10.155): what the procedure classes get from the shared definition.
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTCreateFactoryManager.h"
#include "IBSTCreator.inl"
#include "types/BGSProcedureDone.h"
#include "types/BGSProcedureStayAway.h"
#include "types/BGSProcedureTravel.h"

// @f4 0x140027690  shared/ai/BGSProcedureStayAway.cpp:93
unsigned int BGSProcedureStayAway::GetNumParamsExpected() const
{
    return 6;
}

// @f4 0x1400276a0  shared/ai/BGSProcedureStayAway.cpp:100
bool BGSProcedureStayAway::GetCanSucceed() const
{
    return false;
}

// @f4 0x1400276b0  shared/ai/BGSProcedureStayAway.cpp:107
bool BGSProcedureStayAway::GetMentalOnly() const
{
    return true;
}

// @f4 0x140027730  shared/ai/BGSProcedureStayAway.cpp:114
void BGSProcedureStayAway::InitSDM()
{
    ProcedureTypeName = BSFixedString("StayAway");
    static AutoRegisterCreator<BGSProcedureStayAway, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>> autoRegBGSProcedureStayAway(ProcedureTypeName);
}

// @f4 0x140028f00  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BGSProcedureStayAway, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140028f50  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureStayAway, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140028fb0
template BGSProcedureTyped<BGSProcedureBase, kProcedureStayAwayParamTypes>::BGSProcedureTyped();

// @f4 0x140029110  shared/ai/BGSProcedureStayAway.h:57
BGSProcedureStayAway::BGSProcedureStayAway()
{
}

// @f4 0x140029410
// The scalar deleting destructor of AutoRegisterCreator<BGSProcedureStayAway, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>: made by the compiler.

// @f4 0x140029460
// The scalar deleting destructor of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureStayAway, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>: made by the compiler.

// @f4 0x140029500
// The scalar deleting destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureStayAwayParamTypes>: made by the compiler.

// @f4 0x1400295b0
// The scalar deleting destructor of BSTDerivedCreator<BGSProcedureStayAway, IProcedure>: made by the compiler.

// @f4 0x140029600
// The scalar deleting destructor of BGSProcedureStayAway: made by the compiler.

// @f4 0x1400298d0  bssystem/bstcreatefactory.h:110
template IProcedure* BSTDerivedCreator<BGSProcedureStayAway, IProcedure>::Create() const;

// @f4 0x140029970  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<BGSProcedureStayAway, IProcedure>::Destroy(const IProcedure*) const;

// @f4 0x1400299c0  shared/ai/BGSProcedure.h:354
template bool BGSProcedureTyped<BGSProcedureBase, kProcedureStayAwayParamTypes>::GetParamRequired(unsigned int) const;

// @f4 0x140029ac0  shared/ai/BGSProcedure.h:342
template const char* BGSProcedureTyped<BGSProcedureBase, kProcedureStayAwayParamTypes>::QExpectedParamName(unsigned int) const;

// @f4 0x140029ae0  shared/ai/BGSProcedure.h:336
template const IPackageDataTypeCheck& BGSProcedureTyped<BGSProcedureBase, kProcedureStayAwayParamTypes>::QExpectedParamType(unsigned int) const;

// @f4 0x140029b00  shared/ai/BGSProcedure.h:348
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureStayAwayParamTypes>::QExpectedParamTypeName(unsigned int) const;

// @f4 0x140029b60  shared/ai/BGSProcedure.h:313
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureStayAwayParamTypes>::QType() const;

// @f4 0x140029b80  shared/ai/BGSProcedure.h:314
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureStayAwayParamTypes>::QTypeS();

// @f4 0x1429a1bb0  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::ProcedureTypeName;

// @f4 0x1429a1bd0  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureStayAwayParamTypes>::ProcedureTypeName;

// @f4 0x1429a1bf0  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureTravelParamTypes>::ProcedureTypeName;

// @f4 0x142b52340
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142b52350
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureStayAwayParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142b52360
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureTravelParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142b52440
// The destructor of the static object in BGSProcedureStayAway::InitSDM: made by the compiler.
