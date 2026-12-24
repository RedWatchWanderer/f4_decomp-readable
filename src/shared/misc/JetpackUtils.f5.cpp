// Functions of shared/misc/JetpackUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429b2520
namespace ns_init_fJetpackDrainIntial {
// src: PC_PDB_2019 0x1429b2520: fJetpackDrainIntial. One definition, two functions: its dynamic initializer 0x1429b2520 and its atexit
// destructor 0x142b5ab20.
SettingT<GameSettingCollection> fJetpackDrainIntial("fJetpackDrainInital", 45.0f);
}   // namespace ns_init_fJetpackDrainIntial

// @f4 0x1429b2590
namespace ns_init_fJetpackDrainSustained {
// src: PC_PDB_2019 0x1429b2590: fJetpackDrainSustained. One definition, two functions: its dynamic initializer 0x1429b2590 and its atexit
// destructor 0x142b5ab60.
SettingT<GameSettingCollection> fJetpackDrainSustained("fJetpackDrainSustained", 16.0f);
}   // namespace ns_init_fJetpackDrainSustained

// @f4 0x1429b2600
namespace ns_init_fJetpackMinFuelRequired {
// src: PC_PDB_2019 0x1429b2600: fJetpackMinFuelRequired. One definition, two functions: its dynamic initializer 0x1429b2600 and its atexit
// destructor 0x142b5aba0.
SettingT<GameSettingCollection> fJetpackMinFuelRequired("fJetpackMinFuelRequired", 3.0f);
}   // namespace ns_init_fJetpackMinFuelRequired

// @f4 0x1429b2670
namespace ns_init_fJetpackThrustInital {
// src: PC_PDB_2019 0x1429b2670: fJetpackThrustInital. One definition, two functions: its dynamic initializer 0x1429b2670 and its atexit
// destructor 0x142b5abe0.
SettingT<GameSettingCollection> fJetpackThrustInital("fJetpackThrustInitial", 350.0f);
}   // namespace ns_init_fJetpackThrustInital

// @f4 0x1429b26e0
namespace ns_init_fJetpackThrustSustained {
// src: PC_PDB_2019 0x1429b26e0: fJetpackThrustSustained. One definition, two functions: its dynamic initializer 0x1429b26e0 and its atexit
// destructor 0x142b5ac20.
SettingT<GameSettingCollection> fJetpackThrustSustained("fJetpackThrustSustained", 85.0f);
}   // namespace ns_init_fJetpackThrustSustained

// @f4 0x1429b2750
namespace ns_init_fJetpackTimeToSustained {
// src: PC_PDB_2019 0x1429b2750: fJetpackTimeToSustained. One definition, two functions: its dynamic initializer 0x1429b2750 and its atexit
// destructor 0x142b5ac60.
SettingT<GameSettingCollection> fJetpackTimeToSustained("fJetpackTimeToSustained", 0.6f);
}   // namespace ns_init_fJetpackTimeToSustained
