// Functions of Havok/physics/physics/classes/reflections/hknpShapeInstanceReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141a5e740
namespace ns_hknpShapeInstance_staticClass {
extern unsigned char hknpShapeInstanceClass[];

void* hknpShapeInstance_staticClass()
{
    return hknpShapeInstanceClass;
}
}   // namespace ns_hknpShapeInstance_staticClass

// @f4 0x141a5e750
namespace ns_finishLoadedObjecthknpShapeInstance {
void finishLoadedObjecthknpShapeInstance()
{
}
}   // namespace ns_finishLoadedObjecthknpShapeInstance

// @f4 0x141a5e760
namespace ns_cleanupLoadedObjecthknpShapeInstance {
// src: PC_PDB_2019 0x141a5e760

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
    uint8_t unk00[0x50];
    hkRefObj* m_pntr;
};

void target(hkbClipTrigger* self) {
    if (self->m_pntr) {
        self->m_pntr->removeReference();
    }
    self->m_pntr = nullptr;
}
}   // namespace ns_cleanupLoadedObjecthknpShapeInstance

// @f4 0x142ae7680
namespace ns_init_hknpShapeInstanceClass {
extern unsigned char hknpShapeInstance_Members[];
extern unsigned char hknpShapeInstanceEnums[];
extern unsigned char hknpShapeInstanceClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hknpShapeInstanceClass()
{
    hkClass_ctor(hknpShapeInstanceClass, "hknpShapeInstance", 0, 128, 0, 0, hknpShapeInstanceEnums, 1, hknpShapeInstance_Members, 6, 0, 0, 0, 1);
}
}   // namespace ns_init_hknpShapeInstanceClass
