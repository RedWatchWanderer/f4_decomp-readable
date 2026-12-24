// Functions of bsshader/BSTreeNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b4ac80
namespace ns_init_BSTreeNode_fLeafAnimDampenDistEnd {
extern __declspec(thread) int32_t etMemContextS_2;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_INIPrefSettingCollection_pCollection;
extern uint8_t BSTreeNode_fLeafAnimDampenDistEnd;

void SettingT_INIPrefSettingCollection_InitCollection();
void DestroyINIPrefSetting_fLeafAnimDampenDistEnd_Display();  // src: symbol name
int atexit_atonexit(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_BSTreeNode_fLeafAnimDampenDistEnd()
{
	int32_t saved = etMemContextS_2;
	etMemContextS_2 = 99;
	SettingT_INIPrefSettingCollection_InitCollection();
	SettingT_INIPrefSettingCollection_pCollection->Register(&BSTreeNode_fLeafAnimDampenDistEnd);
	etMemContextS_2 = saved;
	return atexit_atonexit(DestroyINIPrefSetting_fLeafAnimDampenDistEnd_Display);
}
}   // namespace ns_init_BSTreeNode_fLeafAnimDampenDistEnd

// @f4 0x142b4acf0
namespace ns_init_BSTreeNode_fLeafAnimDampenDistStart {
extern "C" __declspec(thread) uint32_t etMemContextS_2;
extern "C" void SettingT_INIPrefSettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_BSTreeNode_fLeafAnimDampenDistStart();
extern "C" uint8_t BSTreeNode_fLeafAnimDampenDistStart[];
extern "C" void** SettingT_INIPrefSettingCollection_pCollection;

// Initializes and registers the static INIPrefSetting entry.
// src: reasoned name
void RegisterINIPrefSetting() {
    uint32_t prev = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INIPrefSettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INIPrefSettingCollection_pCollection[0])[1])(SettingT_INIPrefSettingCollection_pCollection, &BSTreeNode_fLeafAnimDampenDistStart);
    etMemContextS_2 = prev;
    atexit_atonexit(atexit_BSTreeNode_fLeafAnimDampenDistStart);
}
}   // namespace ns_init_BSTreeNode_fLeafAnimDampenDistStart
