// Functions of bspathfinding/BSPathingSearchParameters in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b40410
namespace ns_init_fDefaultPreferredFactorC {
// InitINISetting_fDefaultPreferredFactor_Pathfinding: start-up: registers the INI setting fDefaultPreferredFactor_Pathfinding with its collection and queues its exit handler.
// src: reasoned (its exit handler is the registry's DestroyINISetting_fDefaultPreferredFactor_Pathfinding; the registry names its siblings InitINISetting_*)

struct Setting_142b40410;

struct SettingCollection
{
	virtual void Unk00();
	virtual void AddSetting(Setting_142b40410* a_setting);  // 08
};

extern __declspec(thread) uint32_t etMemContextS_2;  // per-thread memory context id
extern SettingCollection* SettingT_INISettingCollection_pCollection;  // the setting collection
extern Setting_142b40410 fDefaultPreferredFactorC;          // the setting

void SettingT_INISettingCollection_InitCollection();
int atexit_atonexit(void (*a_func)());  // atexit
void DestroyINISetting_fDefaultPreferredFactor_Pathfinding();

void InitINISetting_fDefaultPreferredFactor_Pathfinding()
{
	uint32_t saved = etMemContextS_2;
	etMemContextS_2 = 0x63;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->AddSetting(&fDefaultPreferredFactorC);
	etMemContextS_2 = saved;
	atexit_atonexit(DestroyINISetting_fDefaultPreferredFactor_Pathfinding);
}
}   // namespace ns_init_fDefaultPreferredFactorC

// @f4 0x142b40480
namespace ns_init_fDefaultTangentSmoothingFactorC {
// src: PC_PDB_2019 0x142b40480: fDefaultTangentSmoothingFactorC. One definition, two functions: its dynamic initializer 0x142b40480 and its atexit
// destructor 0x142c04040.
SettingT<INISettingCollection> fDefaultTangentSmoothingFactorC("fDefaultTangentSmoothingFactor:Pathfinding", 1.0f);
}   // namespace ns_init_fDefaultTangentSmoothingFactorC
