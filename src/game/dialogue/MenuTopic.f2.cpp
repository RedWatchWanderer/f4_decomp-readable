// Functions of game/dialogue/MenuTopic in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x140ca3090
extern "C" {
    extern float real_c0000000;
}

struct MenuTopicManager
{
    uint8_t unk00[0x28];
    float fReLookTimer;
};

extern "C" bool MenuTopicManager_StopRotation(MenuTopicManager* self)
{
    if (self->fReLookTimer == real_c0000000)
    {
        return true;
    }
    self->fReLookTimer = -1.0f;
    return false;
}
