// Functions of game/ai/movement/StaticAvoidNodeManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142ab16e0  game/ai/movement/StaticAvoidNodeManager.cpp:34
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fNodeDistanceThresholdSC();
extern "C" uint8_t fNodeDistanceThresholdSC[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// Original: dynamic initializer for '(anonymous namespace)::fNodeDistanceThresholdSC'. src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((INISettingCollection *)SettingT_INISettingCollection_pCollection)->Add((Setting *)&fNodeDistanceThresholdSC);
    etMemContextS = prev;
    atexit_atonexit(atexit_fNodeDistanceThresholdSC);
}
