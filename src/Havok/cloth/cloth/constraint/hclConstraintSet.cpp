// Functions of Havok/cloth/cloth/constraint/hclConstraintSet in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141f78270
namespace ns_hclConstraintSet_ctor_hclConstraintSetType {
extern "C" void* hclConstraintSet_vftable;
extern "C" const char str_Unnamed[];
extern "C" void hkStringPtr_ctor_char(void* self, const char* name);

struct hclConstraintSet_141f78270 {
    void* vtable;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint32_t unk18;
};

extern "C" hclConstraintSet_141f78270* hclConstraintSet_ctor_hclConstraintSetType(hclConstraintSet_141f78270* self, uint32_t value)
{
    self->unk08 = 0xFFFF0001;
    self->vtable = &hclConstraintSet_vftable;
    hkStringPtr_ctor_char(reinterpret_cast<uint8_t*>(self) + 0x10, str_Unnamed);
    self->unk18 = value;
    return self;
}
}   // namespace ns_hclConstraintSet_ctor_hclConstraintSetType

// @f4 0x141f782c0
namespace ns_hclConstraintSet_dtor {
struct Member10
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	Member10 k10;
};
extern void* hclConstraintSet_vftable[];
void hkStringPtr_dtor(void* apThis);
extern void* hkBaseObject_vftable[];

void hclConstraintSet_dtor(Object* apThis)
{
	apThis->pVtable = hclConstraintSet_vftable;
	hkStringPtr_dtor(&apThis->k10);
	apThis->pVtable = hkBaseObject_vftable;
}
}   // namespace ns_hclConstraintSet_dtor

// @f4 0x141f78300
namespace ns_hclConstraintSet_createInstanceData {
class hclConstraintSet;

int hclConstraintSet_createInstanceData(const hclConstraintSet*)
{
    return 0;
}
}   // namespace ns_hclConstraintSet_createInstanceData

// @f4 0x141f78310
namespace ns_hclConstraintSet_spuSupported {
unsigned char* hclConstraintSet_spuSupported(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}
}   // namespace ns_hclConstraintSet_spuSupported

// @f4 0x141f78320
namespace ns_hclConstraintSet_spuElfsSupported {
class hclConstraintSet;

int hclConstraintSet_spuElfsSupported(const hclConstraintSet*)
{
    return 0;
}
}   // namespace ns_hclConstraintSet_spuElfsSupported

// @f4 0x141f78330
namespace ns_hclConstraintSet_getBufferUsage {
class hclConstraintSet;

// src: RTTI (slot 7 of hclConstraintSet's vtable, shared with 13 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void hclConstraintSet_getBufferUsage(hclConstraintSet* object)
{
}
}   // namespace ns_hclConstraintSet_getBufferUsage

// @f4 0x141f78340
namespace ns_hclConstraintSet_getTransformSetUsage {
class hclConstraintSet;

// src: RTTI (slot 8 of hclConstraintSet's vtable, shared with 15 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void hclConstraintSet_getTransformSetUsage(hclConstraintSet* object)
{
}
}   // namespace ns_hclConstraintSet_getTransformSetUsage

// @f4 0x141f78350
namespace ns_hkEnum_hclConstraintSetType_unsigned_int_ctor {
struct Self141f78350 {
    int value;
};

// src: reasoned - stores a dword and returns the object
Self141f78350* hkEnum_hclConstraintSetType_unsigned_int_ctor(Self141f78350* self, int value)
{
    self->value = value;
    return self;
}
}   // namespace ns_hkEnum_hclConstraintSetType_unsigned_int_ctor
