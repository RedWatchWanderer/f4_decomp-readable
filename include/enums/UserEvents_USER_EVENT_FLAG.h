// UserEvents::USER_EVENT_FLAG
// src: PDB
#pragma once

namespace UserEvents {
enum USER_EVENT_FLAG
{
    UEF_MOVEMENT = 1,
    UEF_LOOKING = 2,
    UEF_ACTIVATE = 4,
    UEF_MENU = 8,
    UEF_CONSOLE = 16,
    UEF_POV_SWITCH = 32,
    UEF_FIGHTING = 64,
    UEF_SNEAKING = 128,
    UEF_MAIN_FOUR = 256,
    UEF_WHEEL_ZOOM = 512,
    UEF_JUMPING = 1024,
    UEF_VATS = 2048,
    UEF_ALL = -1,
};
}
