// Functions of shared/radiant story/BGSStoryTeller in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "types/INISettingCollection.h"

// @f4 0x142a6b590  shared/radiant story/BGSStoryTeller.cpp:56
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fStoryTellerQuestFindTime();
extern "C" uint8_t fStoryTellerQuestFindTime[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// Original: dynamic initializer for '(anonymous namespace)::fStoryTellerQuestFindTime'. src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((INISettingCollection *)SettingT_INISettingCollection_pCollection)->Add((Setting *)&fStoryTellerQuestFindTime);
    etMemContextS = prev;
    atexit_atonexit(atexit_fStoryTellerQuestFindTime);
}
