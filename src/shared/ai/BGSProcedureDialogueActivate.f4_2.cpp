// Functions of shared/ai/BGSProcedureDialogueActivate in the original source (src: PDB 1.10.155): what the procedure classes get from the shared definition.
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTCreateFactoryManager.h"
#include "IBSTCreator.inl"
#include "types/BGSProcedureDialogue.h"
#include "types/BGSProcedureDialogueActivate.h"
#include "types/BGSProcedureDone.h"

// @f4 0x1406c9570  shared/ai/BGSProcedureDialogueActivate.cpp:81
unsigned int BGSProcedureDialogueActivate::GetNumParamsExpected() const
{
    return 3;
}

// @f4 0x1406c99d0  shared/ai/BGSProcedureDialogueActivate.cpp:88
void BGSProcedureDialogueActivate::InitSDM()
{
    ProcedureTypeName = BSFixedString("DialogueActivate");
    static AutoRegisterCreator<BGSProcedureDialogueActivate, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>> autoRegBGSProcedureDialogueActivate(ProcedureTypeName);
}

// @f4 0x1406cb360  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BGSProcedureDialogueActivate, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x1406cb3b0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureDialogueActivate, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x1406cb410
template BGSProcedureTyped<BGSProcedureBase, kProcedureDialogueActivateParamTypes>::BGSProcedureTyped();

// @f4 0x1406cb4a0  shared/ai/BGSProcedureDialogueActivate.h:54
BGSProcedureDialogueActivate::BGSProcedureDialogueActivate()
{
}

// @f4 0x1406cb560
// The scalar deleting destructor of AutoRegisterCreator<BGSProcedureDialogueActivate, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>: made by the compiler.

// @f4 0x1406cb5b0
// The scalar deleting destructor of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureDialogueActivate, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>: made by the compiler.

// @f4 0x1406cb650
// The scalar deleting destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureDialogueActivateParamTypes>: made by the compiler.

// @f4 0x1406cb700
// The scalar deleting destructor of BSTDerivedCreator<BGSProcedureDialogueActivate, IProcedure>: made by the compiler.

// @f4 0x1406cb750
// The scalar deleting destructor of BGSProcedureDialogueActivate: made by the compiler.

// @f4 0x1406cb840  bssystem/bstcreatefactory.h:110
template IProcedure* BSTDerivedCreator<BGSProcedureDialogueActivate, IProcedure>::Create() const;

// @f4 0x1406cb8e0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<BGSProcedureDialogueActivate, IProcedure>::Destroy(const IProcedure*) const;

// @f4 0x1406cb930  shared/ai/BGSProcedure.h:354
template bool BGSProcedureTyped<BGSProcedureBase, kProcedureDialogueActivateParamTypes>::GetParamRequired(unsigned int) const;

// @f4 0x1406cb9b0  shared/ai/BGSProcedure.h:342
template const char* BGSProcedureTyped<BGSProcedureBase, kProcedureDialogueActivateParamTypes>::QExpectedParamName(unsigned int) const;

// @f4 0x1406cb9d0  shared/ai/BGSProcedure.h:336
template const IPackageDataTypeCheck& BGSProcedureTyped<BGSProcedureBase, kProcedureDialogueActivateParamTypes>::QExpectedParamType(unsigned int) const;

// @f4 0x1406cb9f0  shared/ai/BGSProcedure.h:348
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureDialogueActivateParamTypes>::QExpectedParamTypeName(unsigned int) const;

// @f4 0x1406cba70  shared/ai/BGSProcedure.h:313
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureDialogueActivateParamTypes>::QType() const;

// @f4 0x1406cba90  shared/ai/BGSProcedure.h:314
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureDialogueActivateParamTypes>::QTypeS();

// @f4 0x142a58c20  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureDialogueActivateParamTypes>::ProcedureTypeName;

// @f4 0x142a58c40  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureDialogueParamTypes>::ProcedureTypeName;

// @f4 0x142a58c60  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::ProcedureTypeName;

// @f4 0x142bb9760
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureDialogueActivateParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bb9770
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureDialogueParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bb9780
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bb9870
// The destructor of the static object in BGSProcedureDialogueActivate::InitSDM: made by the compiler.
