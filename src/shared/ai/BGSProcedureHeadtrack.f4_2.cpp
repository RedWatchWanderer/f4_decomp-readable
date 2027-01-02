// Functions of shared/ai/BGSProcedureHeadtrack in the original source (src: PDB 1.10.155): what the procedure classes get from the shared definition.
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTCreateFactoryManager.h"
#include "IBSTCreator.inl"
#include "types/BGSProcedureBase.h"
#include "types/BGSProcedureDone.h"
#include "types/BGSProcedureHeadtrack.h"
#include "shared/IProcedure.h"

// @f4 0x14000f4b0  shared/ai/BGSProcedureHeadtrack.cpp:64
unsigned int BGSProcedureHeadtrack::GetNumParamsExpected() const
{
    return 5;
}

// @f4 0x14000f870  shared/ai/BGSProcedureHeadtrack.cpp:71
void BGSProcedureHeadtrack::InitSDM()
{
    ProcedureTypeName = BSFixedString("Headtrack");
    static AutoRegisterCreator<BGSProcedureHeadtrack, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>> autoRegBGSProcedureHeadtrack(ProcedureTypeName);
}

// @f4 0x140010530  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BGSProcedureHeadtrack, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140010580  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureHeadtrack, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140010600
template BGSProcedureTyped<BGSProcedureBase, kProcedureHeadtrackParamTypes>::BGSProcedureTyped();

// @f4 0x1400108d0  shared/ai/BGSProcedureHeadtrack.h:53
BGSProcedureHeadtrack::BGSProcedureHeadtrack()
{
}

// @f4 0x140010eb0
// The scalar deleting destructor of AutoRegisterCreator<BGSProcedureHeadtrack, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>: made by the compiler.

// @f4 0x140010f00
// The scalar deleting destructor of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureHeadtrack, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>: made by the compiler.

// @f4 0x140011040
// The scalar deleting destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureHeadtrackParamTypes>: made by the compiler.

// @f4 0x140011140
// The scalar deleting destructor of BSTDerivedCreator<BGSProcedureHeadtrack, IProcedure>: made by the compiler.

// @f4 0x140011300
// The scalar deleting destructor of BGSProcedureHeadtrack: made by the compiler.

// @f4 0x140011720  shared/ai/BGSProcedure.h:203
bool BGSProcedureBase::CanHaveFlagOverrides() const
{
    return true;
}

// @f4 0x140011730  shared/ai/BGSProcedure.h:158
bool BGSProcedureBase::CheckGuardWarnTargets(BGSProcessContext&, BGSListForm&) const
{
    return false;
}

// @f4 0x140011780  shared/ai/IProcedure.h:50
bool IProcedure::Compare(IProcedure*)
{
    return true;
}

// @f4 0x1400117e0  shared/ai/IProcedure.h:49
void IProcedure::Copy(IProcedure*)
{
}

// @f4 0x140011830  bssystem/bstcreatefactory.h:110
template IProcedure* BSTDerivedCreator<BGSProcedureHeadtrack, IProcedure>::Create() const;

// @f4 0x140011910  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<BGSProcedureHeadtrack, IProcedure>::Destroy(const IProcedure*) const;

// @f4 0x1400119a0  shared/ai/BGSProcedure.h:170
bool BGSProcedureBase::GetAllowPreferredSpeed() const
{
    return true;
}

// @f4 0x140011b30  shared/ai/BGSProcedure.h:163
bool BGSProcedureBase::GetCanSucceed() const
{
    return true;
}

// @f4 0x140011b40  shared/ai/BGSProcedure.h:168
bool BGSProcedureBase::GetCombatProcedure() const
{
    return false;
}

// @f4 0x140011b50  shared/ai/BGSProcedure.h:166
bool BGSProcedureBase::GetContinueWhenDone() const
{
    return false;
}

// @f4 0x140011bb0  shared/ai/BGSProcedure.h:157
const BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>* BGSProcedureBase::GetEscortTargets(BGSProcessContext&) const
{
    return nullptr;
}

// @f4 0x140011c50  shared/ai/BGSProcedure.h:201
const BGSPackageFlagOverrides* BGSProcedureBase::GetFlagOverrides() const
{
    return pFlagOverrides;
}

// @f4 0x140011c80  shared/ai/BGSProcedure.h:165
bool BGSProcedureBase::GetMentalOnly() const
{
    return false;
}

// @f4 0x140011c90  shared/ai/BGSProcedureHeadtrack.h:60
bool BGSProcedureHeadtrack::GetMentalOnly() const
{
    return true;
}

// @f4 0x140011d00  shared/ai/BGSProcedure.h:354
template bool BGSProcedureTyped<BGSProcedureBase, kProcedureHeadtrackParamTypes>::GetParamRequired(unsigned int) const;

// @f4 0x140011d20  shared/ai/BGSProcedure.h:167
bool BGSProcedureBase::GetSandbox() const
{
    return false;
}

// @f4 0x140011d30  shared/ai/BGSProcedure.h:164
bool BGSProcedureBase::GetSuccessCompletesPackage() const
{
    return (uiFlags & 1) != 0;
}

// @f4 0x140011dc0  shared/ai/BGSProcedure.h:159
bool BGSProcedureBase::GetWarningToLeave(BGSProcessContext&) const
{
    return false;
}

// @f4 0x140011e20  shared/ai/BGSProcedure.h:155
void BGSProcedureBase::InitActorAnimPose(BGSProcessContext&) const
{
}

// @f4 0x140011e30  shared/ai/BGSProcedure.h:154
void BGSProcedureBase::InitActorLocation(BGSProcessContext& arContext, BGSVisitProceduresInitActorLocation&) const
{
    InitExecState(arContext);
}

// @f4 0x140011e40  shared/ai/BGSProcedure.h:153
void BGSProcedureBase::InitExecState(BGSProcessContext&) const
{
}

// @f4 0x140011e50  shared/ai/IProcedure.h:58
void IProcedure::InitExecState(BGSProcessContext&) const
{
}

// @f4 0x140011e90  shared/ai/BGSProcedure.h:169
bool BGSProcedureBase::IsForceGreet() const
{
    return false;
}

// @f4 0x140011ea0  shared/ai/IProcedure.h:52
void IProcedure::Load(TESFile*)
{
}

// @f4 0x140012020  shared/ai/BGSProcedure.h:342
template const char* BGSProcedureTyped<BGSProcedureBase, kProcedureHeadtrackParamTypes>::QExpectedParamName(unsigned int) const;

// @f4 0x140012040  shared/ai/BGSProcedure.h:336
template const IPackageDataTypeCheck& BGSProcedureTyped<BGSProcedureBase, kProcedureHeadtrackParamTypes>::QExpectedParamType(unsigned int) const;

// @f4 0x140012060  shared/ai/BGSProcedure.h:348
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureHeadtrackParamTypes>::QExpectedParamTypeName(unsigned int) const;

// @f4 0x1400122d0  shared/ai/BGSProcedure.h:313
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureHeadtrackParamTypes>::QType() const;

// @f4 0x140012310  shared/ai/BGSProcedure.h:314
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureHeadtrackParamTypes>::QTypeS();

// @f4 0x1400126a0  shared/ai/IProcedure.h:51
void IProcedure::Save()
{
}

// @f4 0x140012920  shared/ai/BGSProcedure.h:207
void BGSProcedureBase::SetSuccessCompletesPackage(bool abVal)
{
    if (abVal)
        uiFlags |= 1;
    else
        uiFlags &= ~1;
}

// @f4 0x1429a0230  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::ProcedureTypeName;

// @f4 0x1429a0250  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureHeadtrackParamTypes>::ProcedureTypeName;

// @f4 0x142b51900
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142b51910
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureHeadtrackParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142b51a00
// The destructor of the static object in BGSProcedureHeadtrack::InitSDM: made by the compiler.
