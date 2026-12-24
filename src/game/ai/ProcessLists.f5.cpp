// Functions of game/ai/ProcessLists in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142aad7a0
namespace ns_init_fClothLODDistanceSqr {
extern "C" __declspec(thread) uint32_t etMemContextS_2;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fClothLODDistanceSqr();
extern "C" uint8_t fClothLODDistanceSqr_2[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &fClothLODDistanceSqr_2);
    etMemContextS_2 = prev;
    atexit_atonexit(atexit_fClothLODDistanceSqr);
}
}   // namespace ns_init_fClothLODDistanceSqr

// @f4 0x142aad810
namespace ns_init_fClothTimingBudget {
extern __declspec(thread) int32_t etMemContextS_2;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_INISettingCollection_pCollection;
extern uint8_t fClothTimingBudget_2;

void SettingT_INISettingCollection_InitCollection();
void DestroyINISetting_fClothTimingBudget_Cloth();  // src: symbol name
int atexit_atonexit(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fClothTimingBudget()
{
	int32_t saved = etMemContextS_2;
	etMemContextS_2 = 99;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Register(&fClothTimingBudget_2);
	etMemContextS_2 = saved;
	return atexit_atonexit(DestroyINISetting_fClothTimingBudget_Cloth);
}
}   // namespace ns_init_fClothTimingBudget

// @f4 0x142aad8c0
namespace ns_init_fProcessListsUpdateHighFrameRate {
// src: PC_PDB_2019 0x142aad8c0: fProcessListsUpdateHighFrameRate. One definition, two functions: its dynamic initializer 0x142aad8c0 and its atexit
// destructor 0x142be4a30.
SettingT<INISettingCollection> fProcessListsUpdateHighFrameRate("fProcessListsUpdateHighFrameRate:General", 30.0f);
}   // namespace ns_init_fProcessListsUpdateHighFrameRate

// @f4 0x142aad930
namespace ns_init_fProcessListsUpdateLowFrameRate {
// src: PC_PDB_2019 0x142aad930: fProcessListsUpdateLowFrameRate. One definition, two functions: its dynamic initializer 0x142aad930 and its atexit
// destructor 0x142be4a70.
SettingT<INISettingCollection> fProcessListsUpdateLowFrameRate("fProcessListsUpdateLowFrameRate:General", 20.0f);
}   // namespace ns_init_fProcessListsUpdateLowFrameRate

// @f4 0x142aad9a0
namespace ns_init_fProcessListsUpdateTimeMax {
// src: PC_PDB_2019 0x142aad9a0: fProcessListsUpdateTimeMax. One definition, two functions: its dynamic initializer 0x142aad9a0 and its atexit
// destructor 0x142be4ab0.
SettingT<INISettingCollection> fProcessListsUpdateTimeMax("fProcessListsUpdateTimeMax:General", 2.0f);
}   // namespace ns_init_fProcessListsUpdateTimeMax

// @f4 0x142aada10
namespace ns_init_fProcessListsUpdateTimeMin {
// src: PC_PDB_2019 0x142aada10: fProcessListsUpdateTimeMin. One definition, two functions: its dynamic initializer 0x142aada10 and its atexit
// destructor 0x142be4af0.
SettingT<INISettingCollection> fProcessListsUpdateTimeMin("fProcessListsUpdateTimeMin:General", 0.5f);
}   // namespace ns_init_fProcessListsUpdateTimeMin
