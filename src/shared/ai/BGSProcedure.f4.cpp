// Functions of shared/ai/BGSProcedure in the original source (src: PDB 1.10.155): what the procedure classes get from the shared definition.
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTCreateFactoryManager.h"
#include "IBSTCreator.inl"
#include "types/BGSProcedureBase.h"
#include "types/BGSProcedureDone.h"

// @f4 0x1406c0600  shared/ai/BGSProcedure.cpp:179
void BGSProcedureBase::InitItem(TESForm*)
{
}

// @f4 0x1406c0d50  shared/ai/BGSProcedure.cpp:33
unsigned int BGSProcedureDone::GetNumParamsExpected() const
{
    return 0;
}

// @f4 0x1406c0d90  shared/ai/BGSProcedure.cpp:38
void BGSProcedureDone::InitSDM()
{
    ProcedureTypeName = BSFixedString("Done");
    static AutoRegisterCreator<BGSProcedureDone, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>> autoRegBGSProcedureDone(ProcedureTypeName);
}

// @f4 0x1406c1340  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BGSProcedureDone, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x1406c1390  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureDone, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x1406c13e0
template BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::BGSProcedureTyped();

// @f4 0x1406c1470  shared/ai/BGSProcedure.h:386
BGSProcedureDone::BGSProcedureDone()
{
}

// @f4 0x1406c1580
// The scalar deleting destructor of AutoRegisterCreator<BGSProcedureDone, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>: made by the compiler.

// @f4 0x1406c15d0
// The scalar deleting destructor of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureDone, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>: made by the compiler.

// @f4 0x1406c1620
// The scalar deleting destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>: made by the compiler.

// @f4 0x1406c1680
// The scalar deleting destructor of BSTDerivedCreator<BGSProcedureDone, IProcedure>: made by the compiler.

// @f4 0x1406c16d0
// The scalar deleting destructor of BGSProcedureDone: made by the compiler.

// @f4 0x1406c1780  bssystem/bstcreatefactory.h:110
template IProcedure* BSTDerivedCreator<BGSProcedureDone, IProcedure>::Create() const;

// @f4 0x1406c1840  shared/ai/BGSProcedure.h:354
template bool BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::GetParamRequired(unsigned int) const;

// @f4 0x1406c1860  shared/ai/BGSProcedure.h:342
template const char* BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::QExpectedParamName(unsigned int) const;

// @f4 0x1406c1880  shared/ai/BGSProcedure.h:336
template const IPackageDataTypeCheck& BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::QExpectedParamType(unsigned int) const;

// @f4 0x1406c18a0  shared/ai/BGSProcedure.h:348
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::QExpectedParamTypeName(unsigned int) const;

// @f4 0x1406c18c0  shared/ai/BGSProcedure.h:313
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::QType() const;

// @f4 0x1406c18d0  shared/ai/BGSProcedure.h:314
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::QTypeS();

// @f4 0x142a57a60  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::ProcedureTypeName;

// @f4 0x142bb9120
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bb91d0
// The destructor of the static object in BGSProcedureDone::InitSDM: made by the compiler.
