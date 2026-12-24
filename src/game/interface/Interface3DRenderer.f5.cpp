// Functions of game/interface/Interface3DRenderer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a82090
namespace ns_init_fLongRangeUICameraFarDistance {
// src: PC_PDB_2019 0x142a82090: fLongRangeUICameraFarDistance. One definition, two functions: its dynamic initializer 0x142a82090 and its atexit
// destructor 0x142bcb5b0.
SettingT<INISettingCollection> fLongRangeUICameraFarDistance("fLongRangeUICameraFarDistance:Interface", 25000.0f);
}   // namespace ns_init_fLongRangeUICameraFarDistance

// @f4 0x142a82100
namespace ns_init_fLongRangeUICameraNearDistance {
// src: PC_PDB_2019 0x142a82100: fLongRangeUICameraNearDistance. One definition, two functions: its dynamic initializer 0x142a82100 and its atexit
// destructor 0x142bcb5f0.
SettingT<INISettingCollection> fLongRangeUICameraNearDistance("fLongRangeUICameraNearDistance:Interface", 100.0f);
}   // namespace ns_init_fLongRangeUICameraNearDistance

// @f4 0x142a82170
namespace ns_init_fUICameraFarDistance {
// src: PC_PDB_2019 0x142a82170: fUICameraFarDistance. One definition, two functions: its dynamic initializer 0x142a82170 and its atexit
// destructor 0x142bcb630.
SettingT<INISettingCollection> fUICameraFarDistance("fUICameraFarDistance:Interface", 15000.0f);
}   // namespace ns_init_fUICameraFarDistance

// @f4 0x142a821e0
namespace ns_init_fUICameraNearDistance {
// src: PC_PDB_2019 0x142a821e0: fUICameraNearDistance. One definition, two functions: its dynamic initializer 0x142a821e0 and its atexit
// destructor 0x142bcb670.
SettingT<INISettingCollection> fUICameraNearDistance("fUICameraNearDistance:Interface", 15.0f);
}   // namespace ns_init_fUICameraNearDistance

// @f4 0x142a82250
namespace ns_init_Interface3D_fUIMaskRectEdgeSharpness {
extern "C" __declspec(thread) uint32_t etMemContextS_2;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_Interface3D_fUIMaskRectEdgeSharpness();
extern "C" uint8_t Interface3D_fUIMaskRectEdgeSharpness[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &Interface3D_fUIMaskRectEdgeSharpness);
    etMemContextS_2 = prev;
    atexit_atonexit(atexit_Interface3D_fUIMaskRectEdgeSharpness);
}
}   // namespace ns_init_Interface3D_fUIMaskRectEdgeSharpness
