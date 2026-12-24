// Functions of bsmenu/IMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x14210f6f0
namespace ns_IMenu_ShouldHandleEvent {
// src: RTTI (IMenu, ButtonEvent); name from the reconstructed 1.10.984 PDB (modding community), paired by vtable slot
struct ButtonEvent
{
    unsigned char unknown000[0x10];
    uint32_t handled;          // 10
    uint32_t unknown014;
    unsigned char unknown018[0xc];
    uint32_t eventType;        // 24
    unsigned char unknown028[0x10];
    float value;               // 38
    float heldDownSecs;        // 3c

    bool IsDown() const { return value != 0.0f && heldDownSecs == 0.0f; }
    bool IsUp() const { return value == 0.0f && heldDownSecs >= 0.0f; }
};

class IMenu
{
public:
    virtual ~IMenu();
    virtual bool ShouldHandleEvent(const ButtonEvent* event);
};

bool IMenu::ShouldHandleEvent(const ButtonEvent* event)
{
    return event->eventType != 2 && event->handled == 0 && (event->IsDown() || event->IsUp());
}
}   // namespace ns_IMenu_ShouldHandleEvent
