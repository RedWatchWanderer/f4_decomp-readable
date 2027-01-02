// Functions of shared/ai/BGSProcedureActivate in the original source (src: PDB 1.10.155): what the procedure classes get from the shared definition.
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTCreateFactoryManager.h"
#include "IBSTCreator.inl"
#include "types/BGSProcedureActivate.h"
#include "types/BGSProcedureDone.h"

// @f4 0x1406c39b0  shared/ai/BGSProcedureActivate.cpp:135
unsigned int BGSProcedureActivate::GetNumParamsExpected() const
{
    return 2;
}

// @f4 0x1406c3b90  shared/ai/BGSProcedureActivate.cpp:140
void BGSProcedureActivate::InitSDM()
{
    ProcedureTypeName = BSFixedString("Activate");
    static AutoRegisterCreator<BGSProcedureActivate, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>> autoRegBGSProcedureActivate(ProcedureTypeName);
}

// @f4 0x1406c7700  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BGSProcedureActivate, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x1406c7750  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureActivate, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x1406c77a0
template BGSProcedureTyped<BGSProcedureBase, kProcedureActivateParamTypes>::BGSProcedureTyped();

// @f4 0x1406c7880  shared/ai/BGSProcedureActivate.h:67
BGSProcedureActivate::BGSProcedureActivate()
{
}

// @f4 0x1406c79d0
// The scalar deleting destructor of AutoRegisterCreator<BGSProcedureActivate, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>: made by the compiler.

// @f4 0x1406c7a20
// The scalar deleting destructor of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureActivate, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>: made by the compiler.

// @f4 0x1406c7a70
// The scalar deleting destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureActivateParamTypes>: made by the compiler.

// @f4 0x1406c7b20
// The scalar deleting destructor of BSTDerivedCreator<BGSProcedureActivate, IProcedure>: made by the compiler.

// @f4 0x1406c7c10
// The scalar deleting destructor of BGSProcedureActivate: made by the compiler.

// @f4 0x1406c7cd0  bssystem/bstcreatefactory.h:110
template IProcedure* BSTDerivedCreator<BGSProcedureActivate, IProcedure>::Create() const;

// @f4 0x1406c7d70  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<BGSProcedureActivate, IProcedure>::Destroy(const IProcedure*) const;

// @f4 0x1406c7e40  shared/ai/BGSProcedure.h:354
template bool BGSProcedureTyped<BGSProcedureBase, kProcedureActivateParamTypes>::GetParamRequired(unsigned int) const;

// @f4 0x1406c7fb0  shared/ai/BGSProcedure.h:342
template const char* BGSProcedureTyped<BGSProcedureBase, kProcedureActivateParamTypes>::QExpectedParamName(unsigned int) const;

// @f4 0x1406c7fd0  shared/ai/BGSProcedure.h:336
template const IPackageDataTypeCheck& BGSProcedureTyped<BGSProcedureBase, kProcedureActivateParamTypes>::QExpectedParamType(unsigned int) const;

// @f4 0x1406c7ff0  shared/ai/BGSProcedure.h:348
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureActivateParamTypes>::QExpectedParamTypeName(unsigned int) const;

// @f4 0x1406c8030  shared/ai/BGSProcedure.h:313
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureActivateParamTypes>::QType() const;

// @f4 0x1406c8050  shared/ai/BGSProcedure.h:314
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureActivateParamTypes>::QTypeS();

// @f4 0x142a582e0  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureActivateParamTypes>::ProcedureTypeName;

// @f4 0x142a58300  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::ProcedureTypeName;

// @f4 0x142bb9430
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureActivateParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bb9440
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bb9520
// The destructor of the static object in BGSProcedureActivate::InitSDM: made by the compiler.
