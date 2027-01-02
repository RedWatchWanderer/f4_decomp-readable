// Functions of shared/ai/BGSProcedureUseWeapon in the original source (src: PDB 1.10.155): what the procedure classes get from the shared definition.
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTCreateFactoryManager.h"
#include "IBSTCreator.inl"
#include "types/BGSProcedureDone.h"
#include "types/BGSProcedureTravel.h"
#include "types/BGSProcedureUseWeapon.h"

// @f4 0x14070edd0  shared/ai/BGSProcedureUseWeapon.cpp:215
unsigned int BGSProcedureUseWeapon::GetNumParamsExpected() const
{
    return 20;
}

// @f4 0x14070f1d0  shared/ai/BGSProcedureUseWeapon.cpp:222
void BGSProcedureUseWeapon::InitSDM()
{
    ProcedureTypeName = BSFixedString("UseWeapon");
    static AutoRegisterCreator<BGSProcedureUseWeapon, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>> autoRegBGSProcedureUseWeapon(ProcedureTypeName);
}

// @f4 0x140713140  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BGSProcedureUseWeapon, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140713190  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUseWeapon, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x1407131e0
template BGSProcedureTyped<BGSProcedureBase, kProcedureUseWeaponParamTypes>::BGSProcedureTyped();

// @f4 0x140713370  shared/ai/BGSProcedureUseWeapon.h:54
BGSProcedureUseWeapon::BGSProcedureUseWeapon()
{
}

// @f4 0x1407136c0
// The scalar deleting destructor of AutoRegisterCreator<BGSProcedureUseWeapon, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>: made by the compiler.

// @f4 0x140713710
// The scalar deleting destructor of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUseWeapon, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>: made by the compiler.

// @f4 0x140713760
// The scalar deleting destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureUseWeaponParamTypes>: made by the compiler.

// @f4 0x140713810
// The scalar deleting destructor of BSTDerivedCreator<BGSProcedureUseWeapon, IProcedure>: made by the compiler.

// @f4 0x140713920
// The scalar deleting destructor of BGSProcedureUseWeapon: made by the compiler.

// @f4 0x140713ae0  bssystem/bstcreatefactory.h:110
template IProcedure* BSTDerivedCreator<BGSProcedureUseWeapon, IProcedure>::Create() const;

// @f4 0x140713b80  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<BGSProcedureUseWeapon, IProcedure>::Destroy(const IProcedure*) const;

// @f4 0x140713ce0  shared/ai/BGSProcedure.h:354
template bool BGSProcedureTyped<BGSProcedureBase, kProcedureUseWeaponParamTypes>::GetParamRequired(unsigned int) const;

// @f4 0x140713d70  shared/ai/BGSProcedure.h:342
template const char* BGSProcedureTyped<BGSProcedureBase, kProcedureUseWeaponParamTypes>::QExpectedParamName(unsigned int) const;

// @f4 0x140713d90  shared/ai/BGSProcedure.h:336
template const IPackageDataTypeCheck& BGSProcedureTyped<BGSProcedureBase, kProcedureUseWeaponParamTypes>::QExpectedParamType(unsigned int) const;

// @f4 0x140713db0  shared/ai/BGSProcedure.h:348
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureUseWeaponParamTypes>::QExpectedParamTypeName(unsigned int) const;

// @f4 0x140713df0  shared/ai/BGSProcedure.h:313
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureUseWeaponParamTypes>::QType() const;

// @f4 0x140713e10  shared/ai/BGSProcedure.h:314
template const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureUseWeaponParamTypes>::QTypeS();

// @f4 0x142a612a0  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::ProcedureTypeName;

// @f4 0x142a612c0  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureTravelParamTypes>::ProcedureTypeName;

// @f4 0x142a612e0  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureUseWeaponParamTypes>::ProcedureTypeName;

// @f4 0x142bbc2b0
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bbc2c0
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureTravelParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bbc2d0
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureUseWeaponParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bbc3a0
// The destructor of the static object in BGSProcedureUseWeapon::InitSDM: made by the compiler.
