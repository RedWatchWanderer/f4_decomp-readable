// Functions of game/interface/menus/StartMenu_Settings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a8b3b0
// src: PC_PDB_2019 0x142a8b3b0: fActorLODMax. One definition, two functions: its dynamic initializer 0x142a8b3b0 and its atexit
// destructor 0x142bd0670.
SettingT<INISettingCollection> fActorLODMax("fActorLODMax:LOD", 15.0f);

// @f4 0x142a8b420
// src: PC_PDB_2019 0x142a8b420: fActorLODMin. One definition, two functions: its dynamic initializer 0x142a8b420 and its atexit
// destructor 0x142bd06b0.
SettingT<INISettingCollection> fActorLODMin("fActorLODMin:LOD", 5.0f);

// @f4 0x142a8b4b0
// src: PC_PDB_2019 0x142a8b4b0: fGamepadHeadingSensitivityMax. One definition, two functions: its dynamic initializer 0x142a8b4b0 and its atexit
// destructor 0x142bd06f0.
SettingT<INISettingCollection> fGamepadHeadingSensitivityMax("fGamepadHeadingSensitivityMax:Controls", 1.5556f);

// @f4 0x142a8b520
// src: PC_PDB_2019 0x142a8b520: fGamepadHeadingSensitivityMin. One definition, two functions: its dynamic initializer 0x142a8b520 and its atexit
// destructor 0x142bd0730.
SettingT<INISettingCollection> fGamepadHeadingSensitivityMin("fGamepadHeadingSensitivityMin:Controls", 0.4445f);

// @f4 0x142a8b590
namespace ns_init_fHUDOpacity {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_INIPrefSettingCollection_pCollection;
extern uint8_t fHUDOpacity;

void SettingT_INIPrefSettingCollection_InitCollection();
void SettingDestructor_fHUDOpacity();  // src: symbol name
int atexit_atonexit(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fHUDOpacity()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_INIPrefSettingCollection_InitCollection();
	SettingT_INIPrefSettingCollection_pCollection->Register(&fHUDOpacity);
	etMemContextS = saved;
	return atexit_atonexit(SettingDestructor_fHUDOpacity);
}
}   // namespace ns_init_fHUDOpacity

// @f4 0x142a8b600
// src: PC_PDB_2019 0x142a8b600: fItemLODMax. One definition, two functions: its dynamic initializer 0x142a8b600 and its atexit
// destructor 0x142bd07b0.
SettingT<INISettingCollection> fItemLODMax("fItemLODMax:LOD", 10.0f);

// @f4 0x142a8b670
// src: PC_PDB_2019 0x142a8b670: fItemLODMin. One definition, two functions: its dynamic initializer 0x142a8b670 and its atexit
// destructor 0x142bd07f0.
SettingT<INISettingCollection> fItemLODMin("fItemLODMin:LOD", 1.5f);

// @f4 0x142a8b6e0
// src: PC_PDB_2019 0x142a8b6e0: fLightLODFadeMax. One definition, two functions: its dynamic initializer 0x142a8b6e0 and its atexit
// destructor 0x142bd0830.
SettingT<INISettingCollection> fLightLODFadeMax("fLightLODFadeMax:LOD", 3000.0f);

// @f4 0x142a8b750
// src: PC_PDB_2019 0x142a8b750: fLightLODFadeMin. One definition, two functions: its dynamic initializer 0x142a8b750 and its atexit
// destructor 0x142bd0870.
SettingT<INISettingCollection> fLightLODFadeMin("fLightLODFadeMin:LOD", 0.0f);

// @f4 0x142a8b7e0
// src: PC_PDB_2019 0x142a8b7e0: fMeshLODFadeScalarMax. One definition, two functions: its dynamic initializer 0x142a8b7e0 and its atexit
// destructor 0x142bd08b0.
SettingT<INISettingCollection> fMeshLODFadeScalarMax("fMeshLODFadeScalarMax:LOD", 3.0f);

// @f4 0x142a8b850
// src: PC_PDB_2019 0x142a8b850: fMeshLODFadeScalarMin. One definition, two functions: its dynamic initializer 0x142a8b850 and its atexit
// destructor 0x142bd08f0.
SettingT<INISettingCollection> fMeshLODFadeScalarMin("fMeshLODFadeScalarMin:LOD", 1.0f);

// @f4 0x142a8b8c0
// src: PC_PDB_2019 0x142a8b8c0: fMouseHeadingSensitivityMax. One definition, two functions: its dynamic initializer 0x142a8b8c0 and its atexit
// destructor 0x142bd0930.
SettingT<INISettingCollection> fMouseHeadingSensitivityMax("fMouseHeadingSensitivityMax:Controls", 0.06f);

// @f4 0x142a8b930
// src: PC_PDB_2019 0x142a8b930: fMouseHeadingSensitivityMin. One definition, two functions: its dynamic initializer 0x142a8b930 and its atexit
// destructor 0x142bd0970.
SettingT<INISettingCollection> fMouseHeadingSensitivityMin("fMouseHeadingSensitivityMin:Controls", 0.01f);

// @f4 0x142a8b9a0
// src: PC_PDB_2019 0x142a8b9a0: fObjectLODMax. One definition, two functions: its dynamic initializer 0x142a8b9a0 and its atexit
// destructor 0x142bd09b0.
SettingT<INISettingCollection> fObjectLODMax("fObjectLODMax:LOD", 30.0f);

// @f4 0x142a8ba10
// src: PC_PDB_2019 0x142a8ba10: fObjectLODMin. One definition, two functions: its dynamic initializer 0x142a8ba10 and its atexit
// destructor 0x142bd09f0.
SettingT<INISettingCollection> fObjectLODMin("fObjectLODMin:LOD", 5.0f);

// @f4 0x142a8bac0
// src: PC_PDB_2019 0x142a8bac0: fSpecularLODFadeMax. One definition, two functions: its dynamic initializer 0x142a8bac0 and its atexit
// destructor 0x142bd0a30.
SettingT<INISettingCollection> fSpecularLODFadeMax("fSpecularLODFadeMax:LOD", 0.2f);
