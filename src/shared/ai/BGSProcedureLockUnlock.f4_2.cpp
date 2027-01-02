// Functions of shared/ai/BGSProcedureLockUnlock in the original source (src: PDB 1.10.155): what the procedure classes get from the shared definition.
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTCreateFactoryManager.h"
#include "IBSTCreator.inl"
#include "types/BGSProcedureDone.h"
#include "types/BGSProcedureLock.h"
#include "types/BGSProcedureUnlock.h"

// @f4 0x1406e8360  shared/ai/BGSProcedureLockUnlock.cpp:68
unsigned int BGSProcedureLock::GetNumParamsExpected() const
{
    return 2;
}

// @f4 0x1406e85a0  shared/ai/BGSProcedureLockUnlock.cpp:75
void BGSProcedureLock::InitSDM()
{
    ProcedureTypeName = BSFixedString("LockDoors");
    static AutoRegisterCreator<BGSProcedureLock, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>> autoRegBGSProcedureLock(ProcedureTypeName);
}

// @f4 0x1406e86d0  shared/ai/BGSProcedureLockUnlock.cpp:212
unsigned int BGSProcedureUnlock::GetNumParamsExpected() const
{
    return 1;
}

// @f4 0x1406e8830  shared/ai/BGSProcedureLockUnlock.cpp:219
void BGSProcedureUnlock::InitSDM()
{
    ProcedureTypeName = BSFixedString("UnlockDoors");
    static AutoRegisterCreator<BGSProcedureUnlock, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>> autoRegBGSProcedureUnlock(ProcedureTypeName);
}

// @f4 0x1406e9490  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BGSProcedureLock, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x1406e94e0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BGSProcedureUnlock, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x1406e9530  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureLock, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x1406e9580  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUnlock, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x1406e95d0
template BGSProcedureTyped<BGSProcedureBase, kProcedureLockParamTypes>::BGSProcedureTyped();

// @f4 0x1406e9620
template BGSProcedureTyped<BGSProcedureBase, kProcedureUnlockParamTypes>::BGSProcedureTyped();

// @f4 0x1406e96a0  shared/ai/BGSProcedureLockUnlock.h:50
BGSProcedureLock::BGSProcedureLock()
{
}

// @f4 0x1406e96f0  shared/ai/BGSProcedureLockUnlock.h:74
BGSProcedureUnlock::BGSProcedureUnlock()
{
}

// @f4 0x1406e99c0
// The scalar deleting destructor of AutoRegisterCreator<BGSProcedureLock, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>: made by the compiler.

// @f4 0x1406e9a10
// The scalar deleting destructor of AutoRegisterCreator<BGSProcedureUnlock, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>: made by the compiler.

// @f4 0x1406e9a60
// The scalar deleting destructor of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureLock, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>: made by the compiler.

// @f4 0x1406e9ab0
// The scalar deleting destructor of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUnlock, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>: made by the compiler.

// @f4 0x1406e9b00
// The scalar deleting destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureLockParamTypes>: made by the compiler.

// @f4 0x1406e9b60
// The scalar deleting destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureUnlockParamTypes>: made by the compiler.

// @f4 0x1406e9c10
// The scalar deleting destructor of BSTDerivedCreator<BGSProcedureLock, IProcedure>: made by the compiler.

// @f4 0x1406e9c60
// The scalar deleting destructor of BSTDerivedCreator<BGSProcedureUnlock, IProcedure>: made by the compiler.

// @f4 0x1406e9cb0
// The scalar deleting destructor of BGSProcedureLock: made by the compiler.

// @f4 0x1406e9d80
// The scalar deleting destructor of BGSProcedureUnlock: made by the compiler.

// @f4 0x1406e9de0  bssystem/bstcreatefactory.h:110
template IProcedure* BSTDerivedCreator<BGSProcedureLock, IProcedure>::Create() const;

// @f4 0x1406e9e80  bssystem/bstcreatefactory.h:110
template IProcedure* BSTDerivedCreator<BGSProcedureUnlock, IProcedure>::Create() const;

// @f4 0x1406e9f20  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<BGSProcedureLock, IProcedure>::Destroy(const IProcedure*) const;

// @f4 0x1406e9f40  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<BGSProcedureUnlock, IProcedure>::Destroy(const IProcedure*) const;

// @f4 0x1406e9f60  shared/ai/BGSProcedureLockUnlock.h:59
bool BGSProcedureLock::GetMentalOnly() const
{
    return true;
}

// @f4 0x1406e9f70  shared/ai/BGSProcedureLockUnlock.h:82
bool BGSProcedureUnlock::GetMentalOnly() const
{
    return true;
}

// @f4 0x1406e9f80  shared/ai/BGSProcedure.h:354
template bool BGSProcedureTyped<BGSProcedureBase, kProcedureLockParamTypes>::GetParamRequired(unsigned int) const;

// @f4 0x1406e9fa0  shared/ai/BGSProcedure.h:354
template bool BGSProcedureTyped<BGSProcedureBase, kProcedureUnlockParamTypes>::GetParamRequired(unsigned int) const;

// @f4 0x1406e9fd0  shared/ai/BGSProcedure.h:342
template const char* BGSProcedureTyped<BGSProcedureBase, kProcedureLockParamTypes>::QExpectedParamName(unsigned int) const;

// @f4 0x1406e9ff0  shared/ai/BGSProcedure.h:342
template const char* BGSProcedureTyped<BGSProcedureBase, kProcedureUnlockParamTypes>::QExpectedParamName(unsigned int) const;

// @f4 0x1406ea010  shared/ai/BGSProcedure.h:336
template const IPackageDataTypeCheck& BGSProcedureTyped<BGSProcedureBase, kProcedureLockParamTypes>::QExpectedParamType(unsigned int) const;

// @f4 0x1406ea030  shared/ai/BGSProcedure.h:336
template const IPackageDataTypeCheck& BGSProcedureTyped<BGSProcedureBase, kProcedureUnlockParamTypes>::QExpectedParamType(unsigned int) const;

// @f4 0x1406ea050  shared/ai/BGSProcedure.h:348
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureLockParamTypes>::QExpectedParamTypeName(unsigned int) const;

// @f4 0x1406ea070  shared/ai/BGSProcedure.h:348
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureUnlockParamTypes>::QExpectedParamTypeName(unsigned int) const;

// @f4 0x1406ea0a0  shared/ai/BGSProcedure.h:313
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureLockParamTypes>::QType() const;

// @f4 0x1406ea0b0  shared/ai/BGSProcedure.h:313
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureUnlockParamTypes>::QType() const;

// @f4 0x1406ea0d0  shared/ai/BGSProcedure.h:314
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureLockParamTypes>::QTypeS();

// @f4 0x1406ea0e0  shared/ai/BGSProcedure.h:314
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureUnlockParamTypes>::QTypeS();

// @f4 0x142a5d4c0  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::ProcedureTypeName;

// @f4 0x142a5d4e0  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureLockParamTypes>::ProcedureTypeName;

// @f4 0x142a5d500  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureUnlockParamTypes>::ProcedureTypeName;

// @f4 0x142bbaf00
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bbaf10
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureLockParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bbaf20
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureUnlockParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bbaff0
// The destructor of the static object in BGSProcedureLock::InitSDM: made by the compiler.

// @f4 0x142bbb000
// The destructor of the static object in BGSProcedureUnlock::InitSDM: made by the compiler.
