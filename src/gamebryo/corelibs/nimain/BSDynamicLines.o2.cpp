// Functions of gamebryo/corelibs/nimain/BSDynamicLines in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include "NiPoint3.h"

// @f4 0x142976d50
namespace ns_BSDynamicLines_dtor {
extern "C" void* BSDynamicLines_vftable;
extern "C" void* IRendererResourceManager_pInstance;
extern "C" void NiFree_NiMemoryDefines(void* p);
extern "C" void BSGeometry_SetRendererData(void* self, void* p);
extern "C" void BSLines_dtor(void* self);

struct BSDynamicLines_142976d50 {
    void* vtable;
    uint8_t unk08[0x140];
    void* ptr148;
    uint8_t unk150[0x30];
    void* ptr180;
};

extern "C" void BSDynamicLines_dtor(BSDynamicLines_142976d50* self)
{
    self->vtable = &BSDynamicLines_vftable;
    if (self->ptr180 != nullptr) {
        NiFree_NiMemoryDefines(self->ptr180);
    }
    if (self->ptr148 != nullptr) {
        void* obj = IRendererResourceManager_pInstance;
        void** vtbl = *reinterpret_cast<void***>(obj);
        typedef void (*Fn)(void*, void*);
        Fn fn = reinterpret_cast<Fn>(vtbl[0x19]);
        fn(obj, self->ptr148);
        BSGeometry_SetRendererData(self, nullptr);
    }
    BSLines_dtor(self);
}
}   // namespace ns_BSDynamicLines_dtor
