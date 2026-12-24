// Functions of game/interface/menus/StartMenu_Settings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a8b3b0
namespace ns_init_fActorLODMax {
// src: PC_PDB_2019 0x142a8b3b0: fActorLODMax. One definition, two functions: its dynamic initializer 0x142a8b3b0 and its atexit
// destructor 0x142bd0670.
SettingT<INISettingCollection> fActorLODMax("fActorLODMax:LOD", 15.0f);
}   // namespace ns_init_fActorLODMax

// @f4 0x142a8b420
namespace ns_init_fActorLODMin {
// src: PC_PDB_2019 0x142a8b420: fActorLODMin. One definition, two functions: its dynamic initializer 0x142a8b420 and its atexit
// destructor 0x142bd06b0.
SettingT<INISettingCollection> fActorLODMin("fActorLODMin:LOD", 5.0f);
}   // namespace ns_init_fActorLODMin

// @f4 0x142a8b4b0
namespace ns_init_fGamepadHeadingSensitivityMax {
// src: PC_PDB_2019 0x142a8b4b0: fGamepadHeadingSensitivityMax. One definition, two functions: its dynamic initializer 0x142a8b4b0 and its atexit
// destructor 0x142bd06f0.
SettingT<INISettingCollection> fGamepadHeadingSensitivityMax("fGamepadHeadingSensitivityMax:Controls", 1.5556f);
}   // namespace ns_init_fGamepadHeadingSensitivityMax

// @f4 0x142a8b520
namespace ns_init_fGamepadHeadingSensitivityMin {
// src: PC_PDB_2019 0x142a8b520: fGamepadHeadingSensitivityMin. One definition, two functions: its dynamic initializer 0x142a8b520 and its atexit
// destructor 0x142bd0730.
SettingT<INISettingCollection> fGamepadHeadingSensitivityMin("fGamepadHeadingSensitivityMin:Controls", 0.4445f);
}   // namespace ns_init_fGamepadHeadingSensitivityMin

// @f4 0x142a8b590
namespace ns_init_fHUDOpacity {
extern __declspec(thread) int32_t etMemContextS_2;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_INIPrefSettingCollection_pCollection;
extern uint8_t fHUDOpacity_2;

void SettingT_INIPrefSettingCollection_InitCollection();
void SettingDestructor_fHUDOpacity();  // src: symbol name
int atexit_atonexit(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fHUDOpacity()
{
	int32_t saved = etMemContextS_2;
	etMemContextS_2 = 99;
	SettingT_INIPrefSettingCollection_InitCollection();
	SettingT_INIPrefSettingCollection_pCollection->Register(&fHUDOpacity_2);
	etMemContextS_2 = saved;
	return atexit_atonexit(SettingDestructor_fHUDOpacity);
}
}   // namespace ns_init_fHUDOpacity

// @f4 0x142a8b600
namespace ns_init_fItemLODMax {
// src: PC_PDB_2019 0x142a8b600: fItemLODMax. One definition, two functions: its dynamic initializer 0x142a8b600 and its atexit
// destructor 0x142bd07b0.
SettingT<INISettingCollection> fItemLODMax("fItemLODMax:LOD", 10.0f);
}   // namespace ns_init_fItemLODMax

// @f4 0x142a8b670
namespace ns_init_fItemLODMin {
// src: PC_PDB_2019 0x142a8b670: fItemLODMin. One definition, two functions: its dynamic initializer 0x142a8b670 and its atexit
// destructor 0x142bd07f0.
SettingT<INISettingCollection> fItemLODMin("fItemLODMin:LOD", 1.5f);
}   // namespace ns_init_fItemLODMin

// @f4 0x142a8b6e0
namespace ns_init_fLightLODFadeMax {
// src: PC_PDB_2019 0x142a8b6e0: fLightLODFadeMax. One definition, two functions: its dynamic initializer 0x142a8b6e0 and its atexit
// destructor 0x142bd0830.
SettingT<INISettingCollection> fLightLODFadeMax("fLightLODFadeMax:LOD", 3000.0f);
}   // namespace ns_init_fLightLODFadeMax

// @f4 0x142a8b750
namespace ns_init_fLightLODFadeMin {
// src: PC_PDB_2019 0x142a8b750: fLightLODFadeMin. One definition, two functions: its dynamic initializer 0x142a8b750 and its atexit
// destructor 0x142bd0870.
SettingT<INISettingCollection> fLightLODFadeMin("fLightLODFadeMin:LOD", 0.0f);
}   // namespace ns_init_fLightLODFadeMin

// @f4 0x142a8b7e0
namespace ns_init_fMeshLODFadeScalarMax {
// src: PC_PDB_2019 0x142a8b7e0: fMeshLODFadeScalarMax. One definition, two functions: its dynamic initializer 0x142a8b7e0 and its atexit
// destructor 0x142bd08b0.
SettingT<INISettingCollection> fMeshLODFadeScalarMax("fMeshLODFadeScalarMax:LOD", 3.0f);
}   // namespace ns_init_fMeshLODFadeScalarMax

// @f4 0x142a8b850
namespace ns_init_fMeshLODFadeScalarMin {
// src: PC_PDB_2019 0x142a8b850: fMeshLODFadeScalarMin. One definition, two functions: its dynamic initializer 0x142a8b850 and its atexit
// destructor 0x142bd08f0.
SettingT<INISettingCollection> fMeshLODFadeScalarMin("fMeshLODFadeScalarMin:LOD", 1.0f);
}   // namespace ns_init_fMeshLODFadeScalarMin

// @f4 0x142a8b8c0
namespace ns_init_fMouseHeadingSensitivityMax {
// src: PC_PDB_2019 0x142a8b8c0: fMouseHeadingSensitivityMax. One definition, two functions: its dynamic initializer 0x142a8b8c0 and its atexit
// destructor 0x142bd0930.
SettingT<INISettingCollection> fMouseHeadingSensitivityMax("fMouseHeadingSensitivityMax:Controls", 0.06f);
}   // namespace ns_init_fMouseHeadingSensitivityMax

// @f4 0x142a8b930
namespace ns_init_fMouseHeadingSensitivityMin {
// src: PC_PDB_2019 0x142a8b930: fMouseHeadingSensitivityMin. One definition, two functions: its dynamic initializer 0x142a8b930 and its atexit
// destructor 0x142bd0970.
SettingT<INISettingCollection> fMouseHeadingSensitivityMin("fMouseHeadingSensitivityMin:Controls", 0.01f);
}   // namespace ns_init_fMouseHeadingSensitivityMin

// @f4 0x142a8b9a0
namespace ns_init_fObjectLODMax {
// src: PC_PDB_2019 0x142a8b9a0: fObjectLODMax. One definition, two functions: its dynamic initializer 0x142a8b9a0 and its atexit
// destructor 0x142bd09b0.
SettingT<INISettingCollection> fObjectLODMax("fObjectLODMax:LOD", 30.0f);
}   // namespace ns_init_fObjectLODMax

// @f4 0x142a8ba10
namespace ns_init_fObjectLODMin {
// src: PC_PDB_2019 0x142a8ba10: fObjectLODMin. One definition, two functions: its dynamic initializer 0x142a8ba10 and its atexit
// destructor 0x142bd09f0.
SettingT<INISettingCollection> fObjectLODMin("fObjectLODMin:LOD", 5.0f);
}   // namespace ns_init_fObjectLODMin

// @f4 0x142a8bac0
namespace ns_init_fSpecularLODFadeMax {
// src: PC_PDB_2019 0x142a8bac0: fSpecularLODFadeMax. One definition, two functions: its dynamic initializer 0x142a8bac0 and its atexit
// destructor 0x142bd0a30.
SettingT<INISettingCollection> fSpecularLODFadeMax("fSpecularLODFadeMax:LOD", 0.2f);
}   // namespace ns_init_fSpecularLODFadeMax
