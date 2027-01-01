// PlayerCharacter: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BSTSmartPointer_ExtraDataList.h"
#include "layout/NiPointer_BSLight.h"

class CombatGroup;
class TESClass;

namespace layout {
struct PlayerCharacter
{
    char pad00[0x100];
    BSTSmartPointer_ExtraDataList spExtraList;   // 0x100
    char pad108[0x900];
    int iNumberofStealWarnings;   // 0xa08
    float fStealWarningTimer;   // 0xa0c
    int iNumberofPickpocketWarnings;   // 0xa10
    float fPickPocketWarningTimer;   // 0xa14
    char pada18[0x17c];
    float fGreetTimer;   // 0xb94
    char padb98[0x40];
    ::TESClass* pDefaultClass;   // 0xbd8
    char padbe0[0x28];
    unsigned __int64 iLastPlayingTimeUpdate;   // 0xc08
    char padc10[0x28];
    NiPointer_BSLight spPipboyLight;   // 0xc38
    char padc40[0x38];
    ::CombatGroup* pCombatGroup;   // 0xc78
    char padc80[0x70];
    char cMurder;   // 0xcf0
    char padcf1[0x11f];
};   // 0xe10
}
