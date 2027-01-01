// Functions of game/misc/AppDebugContexts in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include "havok_base.h"
#include <intrin.h>
#include "enums/DEBUG_CONTEXT.h"

// @f4 0x140d0b100  game/misc/AppDebugContexts.cpp:20
struct ProfilerCategory
{
    const char* pcName;
    uint32_t iId;
    uint32_t iParentId;
};

ProfilerCategory* DebugContextTracker_GetUserContextInfo(ProfilerCategory* category, uint32_t aeUserContext)
{
    category->iId = aeUserContext;

    switch (aeUserContext)
    {
    case DEBUG_CONTEXT_USER_0:
        category->pcName = "Artificial Intelligence";
        category->iParentId = 0;
        break;
    case 13:
        category->pcName = "Pathfinding";
        category->iParentId = 12;
        break;
    case 14:
        category->pcName = "Combat AI";
        category->iParentId = 12;
        break;
    default:
        category->pcName = 0;
        category->iParentId = 0;
        break;
    }

    return category;
}
