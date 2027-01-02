// Functions of shared/ai/BGSProcedureKeepAnEyeOn in the original source (src: PDB 1.10.155): what the procedure classes get from the shared definition.
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTCreateFactoryManager.h"
#include "IBSTCreator.inl"
#include "types/BGSProcedureDone.h"
#include "types/BGSProcedureKeepAnEyeOn.h"

// @f4 0x1406e6f80  shared/ai/BGSProcedureKeepAnEyeOn.cpp:68
unsigned int BGSProcedureKeepAnEyeOn::GetNumParamsExpected() const
{
    return 3;
}

// @f4 0x1406e7040  shared/ai/BGSProcedureKeepAnEyeOn.cpp:75
void BGSProcedureKeepAnEyeOn::InitSDM()
{
    ProcedureTypeName = BSFixedString("KeepAnEyeOn");
    static AutoRegisterCreator<BGSProcedureKeepAnEyeOn, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>> autoRegBGSProcedureKeepAnEyeOn(ProcedureTypeName);
}

// @f4 0x1406e7d60  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BGSProcedureKeepAnEyeOn, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x1406e7db0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureKeepAnEyeOn, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x1406e7e00
template BGSProcedureTyped<BGSProcedureBase, kProcedureKeepAnEyeOnParamTypes>::BGSProcedureTyped();

// @f4 0x1406e7e60  shared/ai/BGSProcedureKeepAnEyeOn.h:50
BGSProcedureKeepAnEyeOn::BGSProcedureKeepAnEyeOn()
{
}

// @f4 0x1406e7f20
// The scalar deleting destructor of AutoRegisterCreator<BGSProcedureKeepAnEyeOn, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>: made by the compiler.

// @f4 0x1406e7f70
// The scalar deleting destructor of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureKeepAnEyeOn, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>: made by the compiler.

// @f4 0x1406e7fc0
// The scalar deleting destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureKeepAnEyeOnParamTypes>: made by the compiler.

// @f4 0x1406e8020
// The scalar deleting destructor of BSTDerivedCreator<BGSProcedureKeepAnEyeOn, IProcedure>: made by the compiler.

// @f4 0x1406e8070
// The scalar deleting destructor of BGSProcedureKeepAnEyeOn: made by the compiler.

// @f4 0x1406e80d0  bssystem/bstcreatefactory.h:110
template IProcedure* BSTDerivedCreator<BGSProcedureKeepAnEyeOn, IProcedure>::Create() const;

// @f4 0x1406e8170  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<BGSProcedureKeepAnEyeOn, IProcedure>::Destroy(const IProcedure*) const;

// @f4 0x1406e8190  shared/ai/BGSProcedureKeepAnEyeOn.h:57
bool BGSProcedureKeepAnEyeOn::GetMentalOnly() const
{
    return true;
}

// @f4 0x1406e81a0  shared/ai/BGSProcedure.h:354
template bool BGSProcedureTyped<BGSProcedureBase, kProcedureKeepAnEyeOnParamTypes>::GetParamRequired(unsigned int) const;

// @f4 0x1406e81d0  shared/ai/BGSProcedure.h:342
template const char* BGSProcedureTyped<BGSProcedureBase, kProcedureKeepAnEyeOnParamTypes>::QExpectedParamName(unsigned int) const;

// @f4 0x1406e81f0  shared/ai/BGSProcedure.h:336
template const IPackageDataTypeCheck& BGSProcedureTyped<BGSProcedureBase, kProcedureKeepAnEyeOnParamTypes>::QExpectedParamType(unsigned int) const;

// @f4 0x1406e8210  shared/ai/BGSProcedure.h:348
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureKeepAnEyeOnParamTypes>::QExpectedParamTypeName(unsigned int) const;

// @f4 0x1406e8230  shared/ai/BGSProcedure.h:313
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureKeepAnEyeOnParamTypes>::QType() const;

// @f4 0x1406e8240  shared/ai/BGSProcedure.h:314
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureKeepAnEyeOnParamTypes>::QTypeS();

// @f4 0x142a5d020  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::ProcedureTypeName;

// @f4 0x142a5d040  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureKeepAnEyeOnParamTypes>::ProcedureTypeName;

// @f4 0x142bbad50
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bbad60
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureKeepAnEyeOnParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bbae30
// The destructor of the static object in BGSProcedureKeepAnEyeOn::InitSDM: made by the compiler.
