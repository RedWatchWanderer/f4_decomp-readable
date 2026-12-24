// Functions of game/script/BGSGameVM in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142ad5630
namespace ns_init_fVMExtraTaskletBudgetMS {
// src: PC_PDB_2019 0x142ad5630: fVMExtraTaskletBudgetMS. One definition, two functions: its dynamic initializer 0x142ad5630 and its atexit
// destructor 0x142bf8030.
SettingT<INISettingCollection> fVMExtraTaskletBudgetMS("fExtraTaskletBudgetMS:Papyrus", 1.2f);
}   // namespace ns_init_fVMExtraTaskletBudgetMS

// @f4 0x142ad56a0
namespace ns_init_fVMPostLoadUpdateTimeMS {
// src: PC_PDB_2019 0x142ad56a0: fVMPostLoadUpdateTimeMS. One definition, two functions: its dynamic initializer 0x142ad56a0 and its atexit
// destructor 0x142bf8070.
SettingT<INISettingCollection> fVMPostLoadUpdateTimeMS("fPostLoadUpdateTimeMS:Papyrus", 500.0f);
}   // namespace ns_init_fVMPostLoadUpdateTimeMS

// @f4 0x142ad5710
namespace ns_init_fVMUpdateBudgetMS {
// src: PC_PDB_2019 0x142ad5710: fVMUpdateBudgetMS. One definition, two functions: its dynamic initializer 0x142ad5710 and its atexit
// destructor 0x142bf80b0.
SettingT<INISettingCollection> fVMUpdateBudgetMS("fUpdateBudgetMS:Papyrus", 1.2f);
}   // namespace ns_init_fVMUpdateBudgetMS
