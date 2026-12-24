// Functions of bspathfinding/MovementPlannerAgentNavmeshBounds in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b3e9c0
namespace ns_init_fNavmeshBoundsActorRadiusMultiplierSC {
extern __declspec(thread) int32_t etMemContextS_2;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_INISettingCollection_pCollection;
extern uint8_t fNavmeshBoundsActorRadiusMultiplierSC;

void SettingT_INISettingCollection_InitCollection();
void DestroyINISetting_fNavmeshBoundsActorRadiusMultiplier_Pathfinding();  // src: symbol name
int atexit_atonexit(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fNavmeshBoundsActorRadiusMultiplierSC()
{
	int32_t saved = etMemContextS_2;
	etMemContextS_2 = 99;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Register(&fNavmeshBoundsActorRadiusMultiplierSC);
	etMemContextS_2 = saved;
	return atexit_atonexit(DestroyINISetting_fNavmeshBoundsActorRadiusMultiplier_Pathfinding);
}
}   // namespace ns_init_fNavmeshBoundsActorRadiusMultiplierSC

// @f4 0x142b3ea30
namespace ns_init_fNavmeshBoundsMinTimeOfImpactSC {
// src: PC_PDB_2019 0x142b3ea30: fNavmeshBoundsMinTimeOfImpactSC. One definition, two functions: its dynamic initializer 0x142b3ea30 and its atexit
// destructor 0x142c03ab0.
SettingT<INISettingCollection> fNavmeshBoundsMinTimeOfImpactSC("fNavmeshBoundsMinTimeOfImpact:Pathfinding", 0.0333f);
}   // namespace ns_init_fNavmeshBoundsMinTimeOfImpactSC
