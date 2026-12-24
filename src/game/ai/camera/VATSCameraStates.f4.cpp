// Functions of game/ai/camera/VATSCameraStates in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142bc4130
namespace ns_atexit_fVATSFOVSpring {
// src: PC_PDB_2019 0x142a6f890: fVATSFOVSpring. One definition, two functions: its dynamic initializer 0x142a6f890 and its atexit
// destructor 0x142bc4130.
SettingT<INISettingCollection> fVATSFOVSpring("fVATSFOVSpring:VATS", 50.0f);
}   // namespace ns_atexit_fVATSFOVSpring

// @f4 0x142bc4170
namespace ns_atexit_fVATSLookAtExtentSpring {
// src: PC_PDB_2019 0x142a6f900: fVATSLookAtExtentSpring. One definition, two functions: its dynamic initializer 0x142a6f900 and its atexit
// destructor 0x142bc4170.
SettingT<INISettingCollection> fVATSLookAtExtentSpring("fVATSLookAtExtentSpring:VATS", 10.0f);
}   // namespace ns_atexit_fVATSLookAtExtentSpring

// @f4 0x142bc41b0
namespace ns_atexit_fVATSLookAtPositionSpring {
// src: PC_PDB_2019 0x142a6f970: fVATSLookAtPositionSpring. One definition, two functions: its dynamic initializer 0x142a6f970 and its atexit
// destructor 0x142bc41b0.
SettingT<INISettingCollection> fVATSLookAtPositionSpring("fVATSLookAtPositionSpring:VATS", 10.0f);
}   // namespace ns_atexit_fVATSLookAtPositionSpring

// @f4 0x142bc41f0
namespace ns_atexit_fVATSRotationSpring {
// src: PC_PDB_2019 0x142a6f9e0: fVATSRotationSpring. One definition, two functions: its dynamic initializer 0x142a6f9e0 and its atexit
// destructor 0x142bc41f0.
SettingT<INISettingCollection> fVATSRotationSpring("fVATSRotationSpring:VATS", 120.0f);
}   // namespace ns_atexit_fVATSRotationSpring

// @f4 0x142bc4230
namespace ns_atexit_fVATSTargetSelectBorder {
// src: PC_PDB_2019 0x142a6fa50: fVATSTargetSelectBorder. One definition, two functions: its dynamic initializer 0x142a6fa50 and its atexit
// destructor 0x142bc4230.
SettingT<INISettingCollection> fVATSTargetSelectBorder("fVATSTargetSelectBorder:VATS", 30.0f);
}   // namespace ns_atexit_fVATSTargetSelectBorder

// @f4 0x142bc4270
namespace ns_atexit_fVATSTargetSelectMinFOVDegrees {
// src: PC_PDB_2019 0x142a6fac0: fVATSTargetSelectMinFOVDegrees. One definition, two functions: its dynamic initializer 0x142a6fac0 and its atexit
// destructor 0x142bc4270.
SettingT<INISettingCollection> fVATSTargetSelectMinFOVDegrees("fVATSTargetSelectMinFOVDegrees:VATS", 5.0f);
}   // namespace ns_atexit_fVATSTargetSelectMinFOVDegrees
