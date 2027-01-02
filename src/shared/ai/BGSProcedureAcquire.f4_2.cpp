// Functions of shared/ai/BGSProcedureAcquire in the original source (src: PDB 1.10.155): what the procedure classes get from the shared definition.
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTCreateFactoryManager.h"
#include "IBSTCreator.inl"
#include "types/BGSProcedureAcquire.h"
#include "types/BGSProcedureActivate.h"
#include "types/BGSProcedureDone.h"

// @f4 0x1406c1b50  shared/ai/BGSProcedureAcquire.cpp:68
unsigned int BGSProcedureAcquire::GetNumParamsExpected() const
{
    return 5;
}

// @f4 0x1406c1df0  shared/ai/BGSProcedureAcquire.cpp:76
void BGSProcedureAcquire::InitSDM()
{
    ProcedureTypeName = BSFixedString("Acquire");
    static AutoRegisterCreator<BGSProcedureAcquire, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>> autoRegBGSProcedureAcquire(ProcedureTypeName);
}

// @f4 0x1406c3170  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BGSProcedureAcquire, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x1406c31c0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureAcquire, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x1406c3210
template BGSProcedureTyped<BGSProcedureBase, kProcedureAcquireParamTypes>::BGSProcedureTyped();

// @f4 0x1406c3360  shared/ai/BGSProcedureAcquire.h:56
BGSProcedureAcquire::BGSProcedureAcquire()
{
}

// @f4 0x1406c3440
// The scalar deleting destructor of AutoRegisterCreator<BGSProcedureAcquire, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>: made by the compiler.

// @f4 0x1406c3490
// The scalar deleting destructor of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureAcquire, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>: made by the compiler.

// @f4 0x1406c34e0
// The scalar deleting destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureAcquireParamTypes>: made by the compiler.

// @f4 0x1406c3590
// The scalar deleting destructor of BSTDerivedCreator<BGSProcedureAcquire, IProcedure>: made by the compiler.

// @f4 0x1406c35e0
// The scalar deleting destructor of BGSProcedureAcquire: made by the compiler.

// @f4 0x1406c36c0  bssystem/bstcreatefactory.h:110
template IProcedure* BSTDerivedCreator<BGSProcedureAcquire, IProcedure>::Create() const;

// @f4 0x1406c3760  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<BGSProcedureAcquire, IProcedure>::Destroy(const IProcedure*) const;

// @f4 0x1406c3780  shared/ai/BGSProcedure.h:354
template bool BGSProcedureTyped<BGSProcedureBase, kProcedureAcquireParamTypes>::GetParamRequired(unsigned int) const;

// @f4 0x1406c37e0  shared/ai/BGSProcedure.h:342
template const char* BGSProcedureTyped<BGSProcedureBase, kProcedureAcquireParamTypes>::QExpectedParamName(unsigned int) const;

// @f4 0x1406c3800  shared/ai/BGSProcedure.h:336
template const IPackageDataTypeCheck& BGSProcedureTyped<BGSProcedureBase, kProcedureAcquireParamTypes>::QExpectedParamType(unsigned int) const;

// @f4 0x1406c3820  shared/ai/BGSProcedure.h:348
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureAcquireParamTypes>::QExpectedParamTypeName(unsigned int) const;

// @f4 0x1406c3860  shared/ai/BGSProcedure.h:313
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureAcquireParamTypes>::QType() const;

// @f4 0x1406c3880  shared/ai/BGSProcedure.h:314
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureAcquireParamTypes>::QTypeS();

// @f4 0x142a57d90  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureAcquireParamTypes>::ProcedureTypeName;

// @f4 0x142a57db0  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureActivateParamTypes>::ProcedureTypeName;

// @f4 0x142a57dd0  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::ProcedureTypeName;

// @f4 0x142bb9280
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureAcquireParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bb9290
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureActivateParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bb92a0
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bb9380
// The destructor of the static object in BGSProcedureAcquire::InitSDM: made by the compiler.
