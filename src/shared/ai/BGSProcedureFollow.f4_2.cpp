// Functions of shared/ai/BGSProcedureFollow in the original source (src: PDB 1.10.155): what the procedure classes get from the shared definition.
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTCreateFactoryManager.h"
#include "IBSTCreator.inl"
#include "types/BGSProcedureDone.h"
#include "types/BGSProcedureFollow.h"
#include "types/BGSProcedureFollowTo.h"

// @f4 0x1406da4d0  shared/ai/BGSProcedureFollow.cpp:115
unsigned int BGSProcedureFollow::GetNumParamsExpected() const
{
    return 6;
}

// @f4 0x1406daa00  shared/ai/BGSProcedureFollow.cpp:120
void BGSProcedureFollow::InitSDM()
{
    ProcedureTypeName = BSFixedString("Follow");
    static AutoRegisterCreator<BGSProcedureFollow, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>> autoRegBGSProcedureFollow(ProcedureTypeName);
}

// @f4 0x1406dab30  shared/ai/BGSProcedureFollow.cpp:156
unsigned int BGSProcedureFollowTo::GetNumParamsExpected() const
{
    return 7;
}

// @f4 0x1406db000  shared/ai/BGSProcedureFollow.cpp:161
void BGSProcedureFollowTo::InitSDM()
{
    ProcedureTypeName = BSFixedString("FollowTo");
    static AutoRegisterCreator<BGSProcedureFollowTo, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>> autoRegBGSProcedureFollowTo(ProcedureTypeName);
}

// @f4 0x1406dfce0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BGSProcedureFollow, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x1406dfd30  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BGSProcedureFollowTo, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x1406dfd80  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFollow, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x1406dfdd0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFollowTo, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x1406dfe30
template BGSProcedureTyped<BGSProcedureBase, kProcedureFollowParamTypes>::BGSProcedureTyped();

// @f4 0x1406dfe80
template BGSProcedureTyped<BGSProcedureBase, kProcedureFollowToParamTypes>::BGSProcedureTyped();

// @f4 0x1406dff40  shared/ai/BGSProcedureFollow.h:67
BGSProcedureFollow::BGSProcedureFollow()
{
}

// @f4 0x1406dff90  shared/ai/BGSProcedureFollow.h:95
BGSProcedureFollowTo::BGSProcedureFollowTo()
    : bProtectLeader(false)
{
}

// @f4 0x1406e0280
// The scalar deleting destructor of AutoRegisterCreator<BGSProcedureFollow, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>: made by the compiler.

// @f4 0x1406e02d0
// The scalar deleting destructor of AutoRegisterCreator<BGSProcedureFollowTo, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>: made by the compiler.

// @f4 0x1406e0320
// The scalar deleting destructor of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFollow, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>: made by the compiler.

// @f4 0x1406e0370
// The scalar deleting destructor of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFollowTo, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>: made by the compiler.

// @f4 0x1406e0410
// The scalar deleting destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureFollowParamTypes>: made by the compiler.

// @f4 0x1406e0470
// The scalar deleting destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureFollowToParamTypes>: made by the compiler.

// @f4 0x1406e0520
// The scalar deleting destructor of BSTDerivedCreator<BGSProcedureFollow, IProcedure>: made by the compiler.

// @f4 0x1406e0570
// The scalar deleting destructor of BSTDerivedCreator<BGSProcedureFollowTo, IProcedure>: made by the compiler.

// @f4 0x1406e05c0
// The scalar deleting destructor of BGSProcedureFollow: made by the compiler.

// @f4 0x1406e0680
// The scalar deleting destructor of BGSProcedureFollowTo: made by the compiler.

// @f4 0x1406e06e0  bssystem/bstcreatefactory.h:110
template IProcedure* BSTDerivedCreator<BGSProcedureFollow, IProcedure>::Create() const;

// @f4 0x1406e0780  bssystem/bstcreatefactory.h:110
template IProcedure* BSTDerivedCreator<BGSProcedureFollowTo, IProcedure>::Create() const;

// @f4 0x1406e0820  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<BGSProcedureFollow, IProcedure>::Destroy(const IProcedure*) const;

// @f4 0x1406e0840  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<BGSProcedureFollowTo, IProcedure>::Destroy(const IProcedure*) const;

// @f4 0x1406e0860  shared/ai/BGSProcedureFollow.h:80
bool BGSProcedureFollow::GetAllowPreferredSpeed() const
{
    return false;
}

// @f4 0x1406e0890  shared/ai/BGSProcedureFollow.h:79
bool BGSProcedureFollow::GetCanSucceed() const
{
    return false;
}

// @f4 0x1406e0910  shared/ai/BGSProcedure.h:354
template bool BGSProcedureTyped<BGSProcedureBase, kProcedureFollowParamTypes>::GetParamRequired(unsigned int) const;

// @f4 0x1406e0930  shared/ai/BGSProcedure.h:354
template bool BGSProcedureTyped<BGSProcedureBase, kProcedureFollowToParamTypes>::GetParamRequired(unsigned int) const;

// @f4 0x1406e0a30  shared/ai/BGSProcedure.h:342
template const char* BGSProcedureTyped<BGSProcedureBase, kProcedureFollowParamTypes>::QExpectedParamName(unsigned int) const;

// @f4 0x1406e0a50  shared/ai/BGSProcedure.h:342
template const char* BGSProcedureTyped<BGSProcedureBase, kProcedureFollowToParamTypes>::QExpectedParamName(unsigned int) const;

// @f4 0x1406e0a70  shared/ai/BGSProcedure.h:336
template const IPackageDataTypeCheck& BGSProcedureTyped<BGSProcedureBase, kProcedureFollowParamTypes>::QExpectedParamType(unsigned int) const;

// @f4 0x1406e0a90  shared/ai/BGSProcedure.h:336
template const IPackageDataTypeCheck& BGSProcedureTyped<BGSProcedureBase, kProcedureFollowToParamTypes>::QExpectedParamType(unsigned int) const;

// @f4 0x1406e0ab0  shared/ai/BGSProcedure.h:348
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureFollowParamTypes>::QExpectedParamTypeName(unsigned int) const;

// @f4 0x1406e0ad0  shared/ai/BGSProcedure.h:348
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureFollowToParamTypes>::QExpectedParamTypeName(unsigned int) const;

// @f4 0x1406e0b60  shared/ai/BGSProcedure.h:313
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureFollowParamTypes>::QType() const;

// @f4 0x1406e0b70  shared/ai/BGSProcedure.h:313
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureFollowToParamTypes>::QType() const;

// @f4 0x1406e0b90  shared/ai/BGSProcedure.h:314
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureFollowParamTypes>::QTypeS();

// @f4 0x1406e0ba0  shared/ai/BGSProcedure.h:314
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureFollowToParamTypes>::QTypeS();

// @f4 0x142a5af20  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::ProcedureTypeName;

// @f4 0x142a5af40  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureFollowParamTypes>::ProcedureTypeName;

// @f4 0x142a5af60  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureFollowToParamTypes>::ProcedureTypeName;

// @f4 0x142bba1e0
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bba1f0
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureFollowParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bba200
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureFollowToParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bba2e0
// The destructor of the static object in BGSProcedureFollow::InitSDM: made by the compiler.

// @f4 0x142bba2f0
// The destructor of the static object in BGSProcedureFollowTo::InitSDM: made by the compiler.
