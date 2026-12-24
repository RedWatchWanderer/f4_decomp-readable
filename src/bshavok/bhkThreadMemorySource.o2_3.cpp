// Functions of bshavok/bhkThreadMemorySource in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>

// @f4 0x141e21cd0
namespace ns_bhkThreadMemorySource_dtor {
extern "C" void MemoryManager_UpdateInitState(void* self, void* other);
extern "C" void* MemoryManager_QExternalHavokAllocator(void* self);
extern "C" void MemoryManager_SetExternalHavokAllocator(void* self, void* arg);
extern "C" void IMemoryHeap_dtor(void* self);
extern "C" void hkMemoryAllocator_dtor(void* self);
extern "C" void* imp_VirtualFree;
extern "C" void* imp_DeleteCriticalSection;
extern "C" uint8_t bhkThreadMemorySource_vftable[];
extern "C" uint8_t bhkThreadMemorySource_vftable_2[];
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer[];

struct Cls {
    void* vtbl0;
    void* vtbl8;
    uint8_t unk10[0x60];
    void* unk70;
};

extern "C" void bhkThreadMemorySource_dtor(Cls* self)
{
    self->vtbl0 = bhkThreadMemorySource_vftable;
    self->vtbl8 = bhkThreadMemorySource_vftable_2;
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* rax = MemoryManager_QExternalHavokAllocator(MemoryManager_Instance_cbuffer);
    if (rax == &self->vtbl8) {
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_SetExternalHavokAllocator(MemoryManager_Instance_cbuffer, nullptr);
    }
    if (self->unk70 != nullptr) {
        reinterpret_cast<void(*)(void*, void*, uint32_t)>(imp_VirtualFree)(self->unk70, nullptr, 0x8000U);
    }
    reinterpret_cast<void(*)(void*)>(imp_DeleteCriticalSection)(&self->unk10);
    IMemoryHeap_dtor(&self->vtbl8);
    hkMemoryAllocator_dtor(self);
}
}   // namespace ns_bhkThreadMemorySource_dtor

// @f4 0x141e21d90
namespace ns_bhkThreadMemorySource_blockAlloc {
class bhkThreadMemorySource;

void bhkThreadMemorySource_bufAlloc(bhkThreadMemorySource* object, const uint32_t* value);

// src: RTTI (slot 1 of bhkThreadMemorySource's vtable); the function's name is not known. Hands the 32-bit value it is
// given, by address, to bhkThreadMemorySource_bufAlloc.
void bhkThreadMemorySource_blockAlloc(bhkThreadMemorySource* object, uint32_t value)
{
    bhkThreadMemorySource_bufAlloc(object, &value);
}
}   // namespace ns_bhkThreadMemorySource_blockAlloc

// @f4 0x141e21db0
namespace ns_bhkThreadMemorySource_blockFree {
extern "C" void bhkThreadMemorySource_BaseFree(void* self, void* ptr, int64_t index);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Cls {
    uint8_t unk00[0x78];
    void* begin;
    uint8_t unk80[0x20];
    void* end;
};

extern "C" void bhkThreadMemorySource_blockFree(Cls* self, void* ptr, uint32_t index)
{
    if (ptr >= self->begin && ptr < self->end) {
        bhkThreadMemorySource_BaseFree(self, ptr, static_cast<int64_t>(static_cast<int32_t>(index)));
        return;
    }
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, true);
}
}   // namespace ns_bhkThreadMemorySource_blockFree

// @f4 0x141e21f70
namespace ns_bhkThreadMemorySource_bufFree {
extern "C" void bhkThreadMemorySource_BaseFree(void* self, void* ptr, int64_t index);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Cls {
    uint8_t unk00[0x78];
    void* begin;
    uint8_t unk80[0x20];
    void* end;
};

extern "C" void bhkThreadMemorySource_bufFree(Cls* self, void* ptr, uint32_t index)
{
    if (ptr >= self->begin && ptr < self->end) {
        bhkThreadMemorySource_BaseFree(self, ptr, static_cast<int64_t>(static_cast<int32_t>(index)));
        return;
    }
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, true);
}
}   // namespace ns_bhkThreadMemorySource_bufFree

// @f4 0x141e21fd0
namespace ns_bhkThreadMemorySource_bufRealloc {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dst, size_t dstSize, const void* src, size_t count);
extern "C" void bhkThreadMemorySource_BaseFree(void* self, void* ptr, int64_t size);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct Cls {
    uint8_t unk00[0x78];
    void* unk78;
    uint8_t unk80[0x20];
    void* unka0;
};

extern "C" void* bhkThreadMemorySource_bufRealloc(Cls* self, void* dst, int32_t size, int32_t* srcLen)
{
    void** vtbl = *reinterpret_cast<void***>(self);
    void* buf = reinterpret_cast<void*(*)(void*, int32_t*)>(vtbl[3])(self, srcLen);
    int32_t n = *srcLen;
    if (size < n) {
        n = size;
    }
    memcpy_s(buf, static_cast<size_t>(n), dst, static_cast<size_t>(n));
    if (dst >= self->unk78 && dst < self->unka0) {
        bhkThreadMemorySource_BaseFree(self, dst, static_cast<int64_t>(size));
    } else {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, dst, true);
    }
    return buf;
}
}   // namespace ns_bhkThreadMemorySource_bufRealloc
