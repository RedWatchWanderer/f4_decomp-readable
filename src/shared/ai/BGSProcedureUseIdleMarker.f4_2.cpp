// Functions of shared/ai/BGSProcedureUseIdleMarker in the original source (src: PDB 1.10.155): what the procedure classes get from the shared definition.
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTCreateFactoryManager.h"
#include "IBSTCreator.inl"
#include "types/BGSProcedureDone.h"
#include "types/BGSProcedureUseIdleMarker.h"

// @f4 0x1407094f0  shared/ai/BGSProcedureUseIdleMarker.cpp:69
unsigned int BGSProcedureUseIdleMarker::GetNumParamsExpected() const
{
    return 1;
}

// @f4 0x140709700  shared/ai/BGSProcedureUseIdleMarker.cpp:74
void BGSProcedureUseIdleMarker::InitSDM()
{
    ProcedureTypeName = BSFixedString("UseIdleMarker");
    static AutoRegisterCreator<BGSProcedureUseIdleMarker, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>> autoRegBGSProcedureUseIdleMarker(ProcedureTypeName);
}

// @f4 0x14070af30  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BGSProcedureUseIdleMarker, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x14070af80  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUseIdleMarker, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x14070afd0
template BGSProcedureTyped<BGSProcedureBase, kProcedureUseIdleMarkerParamTypes>::BGSProcedureTyped();

// @f4 0x14070b0f0  shared/ai/BGSProcedureUseIdleMarker.h:59
BGSProcedureUseIdleMarker::BGSProcedureUseIdleMarker()
{
}

// @f4 0x14070b220
// The scalar deleting destructor of AutoRegisterCreator<BGSProcedureUseIdleMarker, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>: made by the compiler.

// @f4 0x14070b270
// The scalar deleting destructor of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUseIdleMarker, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>: made by the compiler.

// @f4 0x14070b2c0
// The scalar deleting destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureUseIdleMarkerParamTypes>: made by the compiler.

// @f4 0x14070b370
// The scalar deleting destructor of BSTDerivedCreator<BGSProcedureUseIdleMarker, IProcedure>: made by the compiler.

// @f4 0x14070b3c0
// The scalar deleting destructor of BGSProcedureUseIdleMarker: made by the compiler.

// @f4 0x14070b5e0  bssystem/bstcreatefactory.h:110
template IProcedure* BSTDerivedCreator<BGSProcedureUseIdleMarker, IProcedure>::Create() const;

// @f4 0x14070b680  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<BGSProcedureUseIdleMarker, IProcedure>::Destroy(const IProcedure*) const;

// @f4 0x14070b6c0  shared/ai/BGSProcedure.h:354
template bool BGSProcedureTyped<BGSProcedureBase, kProcedureUseIdleMarkerParamTypes>::GetParamRequired(unsigned int) const;

// @f4 0x14070b790  shared/ai/BGSProcedure.h:342
template const char* BGSProcedureTyped<BGSProcedureBase, kProcedureUseIdleMarkerParamTypes>::QExpectedParamName(unsigned int) const;

// @f4 0x14070b7b0  shared/ai/BGSProcedure.h:336
template const IPackageDataTypeCheck& BGSProcedureTyped<BGSProcedureBase, kProcedureUseIdleMarkerParamTypes>::QExpectedParamType(unsigned int) const;

// @f4 0x14070b7d0  shared/ai/BGSProcedure.h:348
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureUseIdleMarkerParamTypes>::QExpectedParamTypeName(unsigned int) const;

// @f4 0x14070b800  shared/ai/BGSProcedure.h:313
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureUseIdleMarkerParamTypes>::QType() const;

// @f4 0x142a607d0  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::ProcedureTypeName;

// @f4 0x142a607f0  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureUseIdleMarkerParamTypes>::ProcedureTypeName;

// @f4 0x142bbbf80
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bbbf90
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureUseIdleMarkerParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bbc050
// The destructor of the static object in BGSProcedureUseIdleMarker::InitSDM: made by the compiler.
