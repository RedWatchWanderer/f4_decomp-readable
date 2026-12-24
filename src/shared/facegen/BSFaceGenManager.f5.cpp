// Functions of shared/facegen/BSFaceGenManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142a53680
namespace ns_init_BSFaceGenManager_fLodDistance {
extern __declspec(thread) int32_t etMemContextS_2;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_INISettingCollection_pCollection;
extern uint8_t BSFaceGenManager_fLodDistance;

void SettingT_INISettingCollection_InitCollection();
void DestroyINISetting_fLodDistance_LOD();  // src: symbol name
int atexit_atonexit(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_BSFaceGenManager_fLodDistance()
{
	int32_t saved = etMemContextS_2;
	etMemContextS_2 = 99;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Register(&BSFaceGenManager_fLodDistance);
	etMemContextS_2 = saved;
	return atexit_atonexit(DestroyINISetting_fLodDistance_LOD);
}
}   // namespace ns_init_BSFaceGenManager_fLodDistance

// @f4 0x142a536f0
namespace ns_init_BSFaceGenManager_fTalkingDistance {
extern "C" __declspec(thread) uint32_t etMemContextS_2;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_BSFaceGenManager_fTalkingDistance();
extern "C" uint8_t BSFaceGenManager_fTalkingDistance[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &BSFaceGenManager_fTalkingDistance);
    etMemContextS_2 = prev;
    atexit_atonexit(atexit_BSFaceGenManager_fTalkingDistance);
}
}   // namespace ns_init_BSFaceGenManager_fTalkingDistance
