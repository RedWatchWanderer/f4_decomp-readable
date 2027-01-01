// Functions of shared/ai/BGSProcedureRange in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1429a0e50  shared/ai/BGSProcedureRange.cpp:277
namespace ns_init_fMinDistToJogC {
struct SettingMgr {
    virtual void v0();
    virtual void Add(void* setting);
};

extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
extern SettingMgr* SettingT_INISettingCollection_pCollection;
extern uint8_t fMinDistToJogC;
void SettingT_INISettingCollection_InitCollection();
void atexit_fMinDistToJogC();
int atexit_atonexit(void (*fn)());
}

// Initializes and registers the fMinDistToJog:Pathing INI setting under TLS context 0x63.
// Original: dynamic initializer for '(anonymous namespace)::fMinDistToJogC'. src: reasoned name
void init_fMinDistToJogC() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&fMinDistToJogC);
    etMemContextS = prev;
    atexit_atonexit(atexit_fMinDistToJogC);
}
}   // namespace ns_init_fMinDistToJogC

// @f4 0x1429a1320  shared/ai/BGSProcedureRange.cpp:173
namespace ns_init_fRangingRetainCurrentWaypointTimeoutSC {
struct SettingMgr {
    virtual void v0();
    virtual void Add(void* setting);
};

extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
extern SettingMgr* SettingT_GameSettingCollection_pCollection;
extern uint8_t fRangingRetainCurrentWaypointTimeoutSC;
void SettingT_GameSettingCollection_InitCollection();
void atexit_fRangingRetainCurrentWaypointTimeoutSC();
int atexit_atonexit(void (*fn)());
}

// Initializes and registers an INI setting under TLS context 0x63.
// Original: dynamic initializer for '(anonymous namespace)::fRangingRetainCurrentWaypointTimeoutSC'. src: reasoned name
void init_fRangingRetainCurrentWaypointTimeoutSC() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(&fRangingRetainCurrentWaypointTimeoutSC);
    etMemContextS = prev;
    atexit_atonexit(atexit_fRangingRetainCurrentWaypointTimeoutSC);
}
}   // namespace ns_init_fRangingRetainCurrentWaypointTimeoutSC
