// Functions of bsaudio/xaudio2/BSXAudio2GameSound in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSTArray.h"

// @f4 0x142bfcfe0
namespace ns_atexit_bShowMissingAudioWarnings {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* bShowMissingAudioWarnings_2;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bShowMissingAudioWarnings:MESSAGES" (the key of the setting at bShowMissingAudioWarnings_2)
void DestroyINISetting_bShowMissingAudioWarnings_MESSAGES()
{
	bShowMissingAudioWarnings_2 = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bShowMissingAudioWarnings_2));
	Setting_dtor(&bShowMissingAudioWarnings_2);
}
}   // namespace ns_atexit_bShowMissingAudioWarnings
