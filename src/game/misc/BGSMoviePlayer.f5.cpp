// Functions of game/misc/BGSMoviePlayer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a9e800
namespace ns_init_BGSMoviePlayer_fChancesToPlayAlternateIntro {
extern __declspec(thread) int32_t etMemContextS_2;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_INISettingCollection_pCollection;
extern uint8_t BGSMoviePlayer_fChancesToPlayAlternateIntro;

void SettingT_INISettingCollection_InitCollection();
void SettingDestructor_fChancesToPlayAlternateIntro_General();  // src: symbol name
int atexit_atonexit(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_BGSMoviePlayer_fChancesToPlayAlternateIntro()
{
	int32_t saved = etMemContextS_2;
	etMemContextS_2 = 99;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Register(&BGSMoviePlayer_fChancesToPlayAlternateIntro);
	etMemContextS_2 = saved;
	return atexit_atonexit(SettingDestructor_fChancesToPlayAlternateIntro_General);
}
}   // namespace ns_init_BGSMoviePlayer_fChancesToPlayAlternateIntro
