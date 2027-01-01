// Scaleform::GFx::MovieImpl: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/ArrayLH_ASIntervalTimerIntf.h"
#include "layout/ArrayLH_FontDesc.h"
#include "layout/ArrayLH_InteractiveObject.h"
#include "layout/MovieImpl_DragState.h"
#include "layout/Ptr_TreeContainer.h"

namespace layout {
struct InteractiveObject;

struct MovieImpl
{
    char pad00[0x98];
    Ptr_TreeContainer pTopMostRoot;   // 0x98
    char pada0[0x2828];
    MovieImpl_DragState CurrentDragStates[1];   // 0x28c8
    char pad28f8[0x8];
    ArrayLH_InteractiveObject TopmostLevelCharacters;   // 0x2900
    char pad2918[0x10];
    ArrayLH_ASIntervalTimerIntf IntervalTimers;   // 0x2928
    int LastIntervalTimerId;   // 0x2940
    char pad2944[0x60c];
    unsigned int FocusGroupsCnt;   // 0x2f50
    char pad2f54[0x14];
    InteractiveObject* pPlayListHead;   // 0x2f68
    InteractiveObject* pPlayListOptHead;   // 0x2f70
    char pad2f78[0x8];
    unsigned long Flags;   // 0x2f80
    unsigned long Flags2;   // 0x2f84
    char pad2f88[0x10];
    ArrayLH_FontDesc RegisteredFonts;   // 0x2f98
    char pad2fb0[0x190];
};   // 0x3140
}
