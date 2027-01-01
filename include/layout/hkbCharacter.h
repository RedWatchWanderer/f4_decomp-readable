// hkbCharacter: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/hkRefPtr_hkbBehaviorGraph.h"
#include "layout/hkRefPtr_hkbCharacterSetup.h"
#include "layout/hkRefPtr_hkbFootIkDriver.h"
#include "layout/hkRefPtr_hkbProjectData.h"

class hkbGeneratorOutput;
class hkbWorld;

namespace layout {
struct hkbCharacter
{
    char pad00[0x30];
    ::hkbGeneratorOutput* m_generatorOutput;   // 0x30
    char pad38[0x20];
    hkRefPtr_hkbFootIkDriver m_footIkDriver;   // 0x58
    char pad60[0x18];
    hkRefPtr_hkbCharacterSetup m_setup;   // 0x78
    hkRefPtr_hkbBehaviorGraph m_behaviorGraph;   // 0x80
    hkRefPtr_hkbProjectData m_projectData;   // 0x88
    char pad90[0x10];
    ::hkbWorld* m_world;   // 0xa0
    char pada8[0x18];
    void* m_characterLuaState;   // 0xc0
    char padc8[0x10];
};   // 0xd8
}
