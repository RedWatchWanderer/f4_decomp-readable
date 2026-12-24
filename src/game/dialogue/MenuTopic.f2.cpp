// Functions of game/dialogue/MenuTopic in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x140ca3090
namespace ns_MenuTopicManager_StopRotation {
extern "C" {
    extern float real_c0000000;
}

struct TargetStruct
{
    uint8_t unk00[0x28];
    float field_28;
};

extern "C" bool MenuTopicManager_StopRotation(TargetStruct* self)
{
    if (self->field_28 == real_c0000000)
    {
        return true;
    }
    self->field_28 = -1.0f;
    return false;
}
}   // namespace ns_MenuTopicManager_StopRotation
