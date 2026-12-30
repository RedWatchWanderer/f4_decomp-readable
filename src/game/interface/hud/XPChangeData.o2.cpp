// Functions of game/interface/hud/XPChangeData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include "NiPoint3.h"

// @f4 0x140ae5770
struct XPChangeData
{
    uint32_t PlayerLevel;
    float InitialExperiencePoints;
    float ExperiencePointsAdded;
    uint8_t SyncedXP;
};

XPChangeData* XPChangeData_ctor(XPChangeData* self, uint32_t id, float a, float b, uint8_t flag)
{
    self->PlayerLevel = id;
    self->InitialExperiencePoints = a;
    self->ExperiencePointsAdded = b;
    self->SyncedXP = flag;
    return self;
}
