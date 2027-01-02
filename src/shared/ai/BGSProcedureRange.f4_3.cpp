// Functions of shared/ai/BGSProcedureRange in the original source (src: PDB 1.10.155): what the procedure classes get from the shared definition.
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTCreateFactoryManager.h"
#include "IBSTCreator.inl"
#include "types/BGSProcedureDone.h"
#include "types/BGSProcedureRange.h"

// @f4 0x140014bf0  shared/ai/BGSProcedureRange.cpp:438
BGSProcedureRange::BGSProcedureRange()
{
}

// @f4 0x140014c70  shared/ai/BGSProcedureRange.cpp:457
unsigned int BGSProcedureRange::GetNumParamsExpected() const
{
    return 15;
}

// @f4 0x140014c80  shared/ai/BGSProcedureRange.cpp:448
bool BGSProcedureRange::GetCanSucceed() const
{
    return true;
}

// @f4 0x140017a80  shared/ai/BGSProcedureRange.cpp:466
void BGSProcedureRange::InitSDM()
{
    ProcedureTypeName = BSFixedString("Range");
    static AutoRegisterCreator<BGSProcedureRange, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>> autoRegBGSProcedureRange(ProcedureTypeName);
}

// @f4 0x14001e880  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BGSProcedureRange, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x14001e8d0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureRange, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x14001e930
template BGSProcedureTyped<BGSProcedureBase, kProcedureRangeParamTypes>::BGSProcedureTyped();

// @f4 0x140021180
// The scalar deleting destructor of AutoRegisterCreator<BGSProcedureRange, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>: made by the compiler.

// @f4 0x1400211d0
// The scalar deleting destructor of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureRange, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>: made by the compiler.

// @f4 0x140021270
// The scalar deleting destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureRangeParamTypes>: made by the compiler.

// @f4 0x1400213d0
// The scalar deleting destructor of BSTDerivedCreator<BGSProcedureRange, IProcedure>: made by the compiler.

// @f4 0x1400217b0
// The scalar deleting destructor of BGSProcedureRange: made by the compiler.

// @f4 0x140022920  bssystem/bstcreatefactory.h:110
template IProcedure* BSTDerivedCreator<BGSProcedureRange, IProcedure>::Create() const;

// @f4 0x140022cb0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<BGSProcedureRange, IProcedure>::Destroy(const IProcedure*) const;

// @f4 0x140022f20  shared/ai/BGSProcedureRange.h:82
bool BGSProcedureRange::GetAllowPreferredSpeed() const
{
    return false;
}

// @f4 0x1400236c0  shared/ai/BGSProcedure.h:354
template bool BGSProcedureTyped<BGSProcedureBase, kProcedureRangeParamTypes>::GetParamRequired(unsigned int) const;

// @f4 0x1400249a0  shared/ai/BGSProcedure.h:342
template const char* BGSProcedureTyped<BGSProcedureBase, kProcedureRangeParamTypes>::QExpectedParamName(unsigned int) const;

// @f4 0x1400249c0  shared/ai/BGSProcedure.h:336
template const IPackageDataTypeCheck& BGSProcedureTyped<BGSProcedureBase, kProcedureRangeParamTypes>::QExpectedParamType(unsigned int) const;

// @f4 0x1400249e0  shared/ai/BGSProcedure.h:348
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureRangeParamTypes>::QExpectedParamTypeName(unsigned int) const;

// @f4 0x140024ce0  shared/ai/BGSProcedure.h:313
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureRangeParamTypes>::QType() const;

// @f4 0x140024d10  shared/ai/BGSProcedure.h:314
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureRangeParamTypes>::QTypeS();

// @f4 0x1429a0b20  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::ProcedureTypeName;

// @f4 0x1429a0b40  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureRangeParamTypes>::ProcedureTypeName;

// @f4 0x142b51c80
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142b51c90
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureRangeParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142b51d70
// The destructor of the static object in BGSProcedureRange::InitSDM: made by the compiler.
