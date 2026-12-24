// Functions of Havok/behavior/behavior/classes/reflections/hkbEventReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <string.h>
#include <new>
#include <windows.h>
#include <cstdint>
#include <intrin.h>

// @f4 0x1419cbef0
namespace ns_finishLoadedObjecthkbEvent {
void finishLoadedObjecthkbEvent()
{
}
}   // namespace ns_finishLoadedObjecthkbEvent

// @f4 0x1419cbf00
namespace ns_cleanupLoadedObjecthkbEvent {
// Nothing to unload for an event.
// src: PC_PDB_2019 0x1419cbf00
void cleanupLoadedObjecthkbEvent()
{
}
}   // namespace ns_cleanupLoadedObjecthkbEvent

// @f4 0x1419cbf10
namespace ns_finishLoadedObjecthkbEventBase {
// Nothing to finish for an event property.  The generated name is shared with
// 0x1419cbf30, so both copies keep their own placeholder names.
// src: PC_PDB_2019 0x1419cbf10
extern "C" void finishLoadedObjecthkbEventBase()
{
}
}   // namespace ns_finishLoadedObjecthkbEventBase

// @f4 0x1419cbf20
namespace ns_cleanupLoadedObjecthkbEventBase {
// Nothing to unload for an event base.
// src: PC_PDB_2019 0x1419cbf20
void cleanupLoadedObjecthkbEventBase()
{
}
}   // namespace ns_cleanupLoadedObjecthkbEventBase

// @f4 0x1419cbf30
namespace ns_finishLoadedObjecthkbEventProperty {
// Nothing to finish for an event property (duplicate generated name; own
// placeholder so the two copies never collide).
// src: PC_PDB_2019 0x1419cbf30
extern "C" void finishLoadedObjecthkbEventProperty()
{
}
}   // namespace ns_finishLoadedObjecthkbEventProperty

// @f4 0x1419cbf40
namespace ns_cleanupLoadedObjecthkbEventProperty {
// src: PC_PDB_2019 0x1419cbf40

struct hkRefObj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void destroy();
    union {
        struct {
            uint16_t refCount;
            uint16_t memSizeAndFlags;
        };
        long combined;
    };

    void removeReference() {
        if (memSizeAndFlags != 0) {
            for (;;) {
                long oldVal = combined;
                long newVal = (oldVal & 0xFFFF0000) | ((oldVal - 1) & 0xFFFF);
                if (_InterlockedCompareExchange(&combined, newVal, oldVal) == oldVal) {
                    if (static_cast<uint16_t>(newVal) == 0) {
                        destroy();
                    }
                    break;
                }
            }
        }
    }
};

struct hkbClipTrigger {
    uint8_t unk00[0x8];
    hkRefObj* m_pntr;
};

void target(hkbClipTrigger* self) {
    if (self->m_pntr) {
        self->m_pntr->removeReference();
    }
    self->m_pntr = nullptr;
}
}   // namespace ns_cleanupLoadedObjecthkbEventProperty
