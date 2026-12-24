// Functions of gamebryo/corelibs/nimain/NiBinaryExtraData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include "Setting.h"

// @f4 0x141bd0040
namespace ns_NiBinaryExtraData_IsEqual {
extern "C" int memcmp_2(const void* lhs, const void* rhs, size_t count);

struct NiBinaryExtraData_IsEqual_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    const void* data;
    uint32_t size;
};

extern "C" bool NiBinaryExtraData_IsEqual(NiBinaryExtraData_IsEqual_Struct* self, NiBinaryExtraData_IsEqual_Struct* other)
{
    if (other == nullptr) {
        return false;
    }
    uint32_t size = self->size;
    if (size != other->size) {
        return false;
    }
    return memcmp_2(self->data, other->data, size) == 0;
}
}   // namespace ns_NiBinaryExtraData_IsEqual

// @f4 0x141bd0150
namespace ns_NiBinaryExtraData_ctor_void {
struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned __int64 u18;
	unsigned int u20;
};
extern void* NiBinaryExtraData_vftable[];
void NiExtraData_ctor_void(Object* apThis);

Object* NiBinaryExtraData_ctor_void(Object* apThis)
{
	NiExtraData_ctor_void(apThis);
	apThis->pVtable = NiBinaryExtraData_vftable;
	apThis->u20 = 0;
	apThis->u18 = 0;
	return apThis;
}
}   // namespace ns_NiBinaryExtraData_ctor_void

// @f4 0x141bd0180
namespace ns_NiBinaryExtraData_dtor {
extern "C" void* NiBinaryExtraData_vftable;
extern "C" void NiFree_void(void* ptr);
extern "C" void NiExtraData_dtor(void* self);

struct NiBinaryExtraData_141bd0180 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

extern "C" void NiBinaryExtraData_dtor(NiBinaryExtraData_141bd0180* self)
{
    self->vtable = &NiBinaryExtraData_vftable;
    NiFree_void(self->unk18);
    self->unk18 = nullptr;
    NiExtraData_dtor(self);
}
}   // namespace ns_NiBinaryExtraData_dtor

// @f4 0x141bd01c0
namespace ns_NiBinaryExtraData_scalar_deleting_dtor {
extern "C" void* NiBinaryExtraData_vftable;
extern "C" void NiFree_void(void* self);
extern "C" void NiExtraData_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

struct NiBinaryExtraData_141bd01c0 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    void* ptr18;
};

extern "C" NiBinaryExtraData_141bd01c0* NiBinaryExtraData_scalar_deleting_dtor(NiBinaryExtraData_141bd01c0* self, uint32_t flags)
{
    self->vtable = &NiBinaryExtraData_vftable;
    NiFree_void(self->ptr18);
    self->ptr18 = nullptr;
    NiExtraData_dtor(self);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_NiBinaryExtraData_scalar_deleting_dtor

// @f4 0x141bd0240
namespace ns_NiBinaryExtraData_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiBinaryExtraData_ms_RTTI;

class NiBinaryExtraData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBinaryExtraData::GetRTTI() const
{
    return &NiBinaryExtraData_ms_RTTI;
}
}   // namespace ns_NiBinaryExtraData_GetRTTI
