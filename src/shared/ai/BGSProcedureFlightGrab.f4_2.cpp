// Functions of shared/ai/BGSProcedureFlightGrab in the original source (src: PDB 1.10.155): what the procedure classes get from the shared definition.
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTCreateFactoryManager.h"
#include "IBSTCreator.inl"
#include "types/BGSProcedureDone.h"
#include "types/BGSProcedureFlightGrab.h"

// @f4 0x1406d8870  shared/ai/BGSProcedureFlightGrab.cpp:65
unsigned int BGSProcedureFlightGrab::GetNumParamsExpected() const
{
    return 2;
}

// @f4 0x1406d8a70  shared/ai/BGSProcedureFlightGrab.cpp:70
void BGSProcedureFlightGrab::InitSDM()
{
    ProcedureTypeName = BSFixedString("FlightGrab");
    static AutoRegisterCreator<BGSProcedureFlightGrab, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>> autoRegBGSProcedureFlightGrab(ProcedureTypeName);
}

// @f4 0x1406d9cb0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BGSProcedureFlightGrab, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x1406d9d00  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFlightGrab, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x1406d9d50
template BGSProcedureTyped<BGSProcedureBase, kProcedureFlightGrabParamTypes>::BGSProcedureTyped();

// @f4 0x1406d9e00  shared/ai/BGSProcedureFlightGrab.h:50
BGSProcedureFlightGrab::BGSProcedureFlightGrab()
{
}

// @f4 0x1406d9f10
// The scalar deleting destructor of AutoRegisterCreator<BGSProcedureFlightGrab, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>: made by the compiler.

// @f4 0x1406d9f60
// The scalar deleting destructor of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFlightGrab, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>: made by the compiler.

// @f4 0x1406d9fb0
// The scalar deleting destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureFlightGrabParamTypes>: made by the compiler.

// @f4 0x1406da060
// The scalar deleting destructor of BSTDerivedCreator<BGSProcedureFlightGrab, IProcedure>: made by the compiler.

// @f4 0x1406da0b0
// The scalar deleting destructor of BGSProcedureFlightGrab: made by the compiler.

// @f4 0x1406da1b0  bssystem/bstcreatefactory.h:110
template IProcedure* BSTDerivedCreator<BGSProcedureFlightGrab, IProcedure>::Create() const;

// @f4 0x1406da250  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<BGSProcedureFlightGrab, IProcedure>::Destroy(const IProcedure*) const;

// @f4 0x1406da270  shared/ai/BGSProcedure.h:354
template bool BGSProcedureTyped<BGSProcedureBase, kProcedureFlightGrabParamTypes>::GetParamRequired(unsigned int) const;

// @f4 0x1406da290  shared/ai/BGSProcedure.h:342
template const char* BGSProcedureTyped<BGSProcedureBase, kProcedureFlightGrabParamTypes>::QExpectedParamName(unsigned int) const;

// @f4 0x1406da2b0  shared/ai/BGSProcedure.h:336
template const IPackageDataTypeCheck& BGSProcedureTyped<BGSProcedureBase, kProcedureFlightGrabParamTypes>::QExpectedParamType(unsigned int) const;

// @f4 0x1406da2d0  shared/ai/BGSProcedure.h:348
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureFlightGrabParamTypes>::QExpectedParamTypeName(unsigned int) const;

// @f4 0x1406da300  shared/ai/BGSProcedure.h:313
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureFlightGrabParamTypes>::QType() const;

// @f4 0x1406da320  shared/ai/BGSProcedure.h:314
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureFlightGrabParamTypes>::QTypeS();

// @f4 0x142a5aaf0  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::ProcedureTypeName;

// @f4 0x142a5ab10  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureFlightGrabParamTypes>::ProcedureTypeName;

// @f4 0x142bba040
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bba050
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureFlightGrabParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bba110
// The destructor of the static object in BGSProcedureFlightGrab::InitSDM: made by the compiler.
