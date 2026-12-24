// Functions of bsaudio/xaudio2/BSXAudio2GameSound in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <string.h>
#include <windows.h>

// @f4 0x142aec1c0
namespace ns_init_bShowMissingAudioWarnings {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bShowMissingAudioWarnings_2;   // INISetting "bShowMissingAudioWarnings:MESSAGES"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bShowMissingAudioWarnings();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bShowMissingAudioWarnings:MESSAGES": registers it with the INISettingCollection.
// src: STRING "bShowMissingAudioWarnings:MESSAGES" (the key of the setting at bShowMissingAudioWarnings_2)
void InitINISetting_bShowMissingAudioWarnings_MESSAGES()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bShowMissingAudioWarnings_2);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_bShowMissingAudioWarnings);
}
}   // namespace ns_init_bShowMissingAudioWarnings
