// HUDNotificationEvent: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BSFixedString.h"
#include "layout/BSFixedStringCS.h"
#include "layout/BSTOptional_XPChangeData.h"

class BGSQuestObjective;

namespace layout {
struct HUDNotificationEvent
{
    BSFixedString MessageType;   // 0x00
    BSFixedStringCS MessageTitle;   // 0x08
    char pad10[0x8];
    ::BGSQuestObjective* pObjective;   // 0x18
    char pad20[0x8];
    BSTOptional_XPChangeData XPChange;   // 0x28
    bool SuppressNotification;   // 0x3c
    char pad3d[0x3];
};   // 0x40
}
