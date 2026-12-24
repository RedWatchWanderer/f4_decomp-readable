// Functions of shared/distantterrain/BGSTerrainNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a67920
namespace ns_init_fBlockLevel0Distance {
// src: PC_PDB_2019 0x142a67920: fBlockLevel0Distance. One definition, two functions: its dynamic initializer 0x142a67920 and its atexit
// destructor 0x142bbef70.
SettingT<INIPrefSettingCollection> fBlockLevel0Distance("fBlockLevel0Distance:TerrainManager", 14336.0f);
}   // namespace ns_init_fBlockLevel0Distance

// @f4 0x142a67990
namespace ns_init_fBlockLevel1Distance {
// src: PC_PDB_2019 0x142a67990: fBlockLevel1Distance. One definition, two functions: its dynamic initializer 0x142a67990 and its atexit
// destructor 0x142bbefb0.
SettingT<INIPrefSettingCollection> fBlockLevel1Distance("fBlockLevel1Distance:TerrainManager", 27876.0f);
}   // namespace ns_init_fBlockLevel1Distance

// @f4 0x142a67a00
namespace ns_init_fBlockLevel2Distance {
// src: PC_PDB_2019 0x142a67a00: fBlockLevel2Distance. One definition, two functions: its dynamic initializer 0x142a67a00 and its atexit
// destructor 0x142bbeff0.
SettingT<INIPrefSettingCollection> fBlockLevel2Distance("fBlockLevel2Distance:TerrainManager", 83232.0f);
}   // namespace ns_init_fBlockLevel2Distance

// @f4 0x142a67a70
namespace ns_init_fBlockMaximumDistance {
// src: PC_PDB_2019 0x142a67a70: fBlockMaximumDistance. One definition, two functions: its dynamic initializer 0x142a67a70 and its atexit
// destructor 0x142bbf030.
SettingT<INIPrefSettingCollection> fBlockMaximumDistance("fBlockMaximumDistance:TerrainManager", 161232.0f);
}   // namespace ns_init_fBlockMaximumDistance

// @f4 0x142a67ae0
namespace ns_init_fFadeSeconds {
extern "C" __declspec(thread) uint32_t etMemContextS_2;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fFadeSeconds();
extern "C" uint8_t fFadeSeconds_2[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &fFadeSeconds_2);
    etMemContextS_2 = prev;
    atexit_atonexit(atexit_fFadeSeconds);
}
}   // namespace ns_init_fFadeSeconds

// @f4 0x142a67b50
namespace ns_init_fSplitDistanceMult {
// src: PC_PDB_2019 0x142a67b50: fSplitDistanceMult. One definition, two functions: its dynamic initializer 0x142a67b50 and its atexit
// destructor 0x142bbf0b0.
SettingT<INIPrefSettingCollection> fSplitDistanceMult("fSplitDistanceMult:TerrainManager", 0.75f);
}   // namespace ns_init_fSplitDistanceMult

// @f4 0x142a67bc0
namespace ns_init_fTreeLoadDistance {
extern __declspec(thread) int32_t etMemContextS_2;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_INIPrefSettingCollection_pCollection;
extern uint8_t fTreeLoadDistance_2;

void SettingT_INIPrefSettingCollection_InitCollection();
void SettingDestructor_fTreeLoadDistance_TerrainManager();  // src: symbol name
int atexit_atonexit(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fTreeLoadDistance()
{
	int32_t saved = etMemContextS_2;
	etMemContextS_2 = 99;
	SettingT_INIPrefSettingCollection_InitCollection();
	SettingT_INIPrefSettingCollection_pCollection->Register(&fTreeLoadDistance_2);
	etMemContextS_2 = saved;
	return atexit_atonexit(SettingDestructor_fTreeLoadDistance_TerrainManager);
}
}   // namespace ns_init_fTreeLoadDistance
