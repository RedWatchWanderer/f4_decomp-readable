// Functions of shared/ai/BGSProcedureDialogue in the original source (src: PDB 1.10.155): what the procedure classes get from the shared definition.
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTCreateFactoryManager.h"
#include "IBSTCreator.inl"
#include "types/BGSProcedureDialogue.h"
#include "types/BGSProcedureDone.h"

// @f4 0x1406c82c0  shared/ai/BGSProcedureDialogue.cpp:56
unsigned int BGSProcedureDialogue::GetNumParamsExpected() const
{
    return 5;
}

// @f4 0x1406c8330  shared/ai/BGSProcedureDialogue.cpp:63
void BGSProcedureDialogue::InitSDM()
{
    ProcedureTypeName = BSFixedString("Dialogue");
    static AutoRegisterCreator<BGSProcedureDialogue, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>> autoRegBGSProcedureDialogue(ProcedureTypeName);
}

// @f4 0x1406c8e90  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BGSProcedureDialogue, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x1406c8ee0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureDialogue, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x1406c8f40
template BGSProcedureTyped<BGSProcedureBase, kProcedureDialogueParamTypes>::BGSProcedureTyped();

// @f4 0x1406c8fa0  shared/ai/BGSProcedureDialogue.h:51
BGSProcedureDialogue::BGSProcedureDialogue()
{
}

// @f4 0x1406c9050
// The scalar deleting destructor of AutoRegisterCreator<BGSProcedureDialogue, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>: made by the compiler.

// @f4 0x1406c90a0
// The scalar deleting destructor of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureDialogue, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>: made by the compiler.

// @f4 0x1406c9140
// The scalar deleting destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureDialogueParamTypes>: made by the compiler.

// @f4 0x1406c91a0
// The scalar deleting destructor of BSTDerivedCreator<BGSProcedureDialogue, IProcedure>: made by the compiler.

// @f4 0x1406c91f0
// The scalar deleting destructor of BGSProcedureDialogue: made by the compiler.

// @f4 0x1406c9250  bssystem/bstcreatefactory.h:110
template IProcedure* BSTDerivedCreator<BGSProcedureDialogue, IProcedure>::Create() const;

// @f4 0x1406c92f0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<BGSProcedureDialogue, IProcedure>::Destroy(const IProcedure*) const;

// @f4 0x1406c9320  shared/ai/BGSProcedure.h:354
template bool BGSProcedureTyped<BGSProcedureBase, kProcedureDialogueParamTypes>::GetParamRequired(unsigned int) const;

// @f4 0x1406c9390  shared/ai/BGSProcedure.h:342
template const char* BGSProcedureTyped<BGSProcedureBase, kProcedureDialogueParamTypes>::QExpectedParamName(unsigned int) const;

// @f4 0x1406c93b0  shared/ai/BGSProcedure.h:336
template const IPackageDataTypeCheck& BGSProcedureTyped<BGSProcedureBase, kProcedureDialogueParamTypes>::QExpectedParamType(unsigned int) const;

// @f4 0x1406c93d0  shared/ai/BGSProcedure.h:348
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureDialogueParamTypes>::QExpectedParamTypeName(unsigned int) const;

// @f4 0x1406c9440  shared/ai/BGSProcedure.h:313
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureDialogueParamTypes>::QType() const;

// @f4 0x1406c9450  shared/ai/BGSProcedure.h:314
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureDialogueParamTypes>::QTypeS();

// @f4 0x142a58730  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureDialogueParamTypes>::ProcedureTypeName;

// @f4 0x142a58750  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::ProcedureTypeName;

// @f4 0x142bb95d0
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureDialogueParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bb95e0
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bb96b0
// The destructor of the static object in BGSProcedureDialogue::InitSDM: made by the compiler.
