// Functions of gamebryo/corelibs/nimain/NiTexture in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <stddef.h>
#include <intrin.h>
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x141ba4af0
namespace ns_NiTexture_dtor {
extern "C" void NiTexture_RemoveTextureFromList(void* self);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void* NiTexture_vftable;
extern "C" void* NiRefObject_vftable;
extern "C" void* IRendererResourceManager_pInstance;
extern "C" volatile long NiRefObject_ms_uiObjects;

struct Cls_141ba4af0 {
    void* vtable;
    uint8_t unk08[8];
    uint8_t unk10[0x20];
    void* unk30;
    void* unk38;
};

struct RefCounted_141ba4af0 {
    uint8_t unk00[0xc];
    volatile long refCount;
};

extern "C" void NiTexture_dtor(Cls_141ba4af0* self)
{
    void* rdx = self->unk38;
    self->vtable = &NiTexture_vftable;
    if (rdx != nullptr) {
        void* rcx = IRendererResourceManager_pInstance;
        void** vtbl = *reinterpret_cast<void***>(rcx);
        reinterpret_cast<void(*)(void*, void*)>(vtbl[0x21])(rcx, rdx);
        self->unk38 = nullptr;
    }
    NiTexture_RemoveTextureFromList(self);
    void* rcx = self->unk30;
    if (rcx != nullptr) {
        RefCounted_141ba4af0* rc = reinterpret_cast<RefCounted_141ba4af0*>(rcx);
        long eax = rc->refCount;
        long edx;
        long r8d;
        do {
            edx = eax;
            r8d = eax - 0x1000;
            eax = _InterlockedCompareExchange(&rc->refCount, r8d, eax);
        } while (eax != edx);
        if ((r8d & 0xfffff000) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rcx);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rcx, 1);
        }
    }
    BSFixedString_dtor(&self->unk10);
    self->vtable = &NiRefObject_vftable;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
}
}   // namespace ns_NiTexture_dtor

// @f4 0x142bfe030
namespace ns_atexit_NiTexture_ms_kTextureListCriticalSection {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION*);
extern _RTL_CRITICAL_SECTION NiTexture_ms_kTextureListCriticalSection;

void atexit_NiTexture_ms_kTextureListCriticalSection()
{
    DeleteCriticalSection(&NiTexture_ms_kTextureListCriticalSection);
}
}   // namespace ns_atexit_NiTexture_ms_kTextureListCriticalSection
