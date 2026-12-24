// Functions of Havok/common/scenedata/classes/reflections/hkxAnimatedFloatReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>

// @f4 0x141ab9340
namespace ns_finishLoadedObjecthkxAnimatedFloat {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkxAnimatedFloat_vftable;

void finishLoadedObjecthkxAnimatedFloat(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkxAnimatedFloat_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkxAnimatedFloat

// @f4 0x141ab9360
namespace ns_cleanupLoadedObjecthkxAnimatedFloat {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkxAnimatedFloat(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkxAnimatedFloat

// @f4 0x141ab9370
namespace ns_getVtablehkxAnimatedFloat {
extern unsigned char hkxAnimatedFloat_vftable[];

void* getVtablehkxAnimatedFloat()
{
    return hkxAnimatedFloat_vftable;
}
}   // namespace ns_getVtablehkxAnimatedFloat

// @f4 0x141ab9380
namespace ns_hkEnum_hkxAttribute_Hint_unsigned_char_ctor {
// src: PC_PDB_2019 0x141ab9380  hkEnum<hkxAttribute::Hint,unsigned char>::hkEnum<hkxAttribute::Hint,unsigned char>()
struct hkEnum_hkxAttribute_Hint_unsigned_char_ctor
{
    hkEnum_hkxAttribute_Hint_unsigned_char_ctor();
};

hkEnum_hkxAttribute_Hint_unsigned_char_ctor::hkEnum_hkxAttribute_Hint_unsigned_char_ctor()
{
}
}   // namespace ns_hkEnum_hkxAttribute_Hint_unsigned_char_ctor

// @f4 0x141ab9390
namespace ns_hkxAnimatedFloat_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkxAnimatedFloat_vftable[];

Object* hkxAnimatedFloat_ctor(Object* apArg1)
{
    apArg1->m0 = hkxAnimatedFloat_vftable;
    return apArg1;
}
}   // namespace ns_hkxAnimatedFloat_ctor

// @f4 0x141ab93a0
namespace ns_hkxAnimatedFloat_dtor {
// addr: 0x1415d86a0
// src: reasoned from RTTI (hkBaseObject-derived array holder destructor)

class Allocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;
extern const void* const hkBaseObject_vftable[];

struct IntBuffer {
    const void* const* vtable;
    uint64_t unk08;
    void* data;
    uint32_t unk18;
    int32_t count;
};

void hkxAnimatedFloat_dtor(IntBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk18 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
    buffer->vtable = hkBaseObject_vftable;
}
}   // namespace ns_hkxAnimatedFloat_dtor

// @f4 0x141ab9410
namespace ns_hkxAnimatedFloat_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkxAnimatedFloat_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkxAnimatedFloat_operator_delete

// @f4 0x141ab9460
namespace ns_hkxAnimatedFloat_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x2];
    unsigned short ma; // +0xa
    uint8_t padc[0x4];
    void* m10; // +0x10
    int m18; // +0x18
    int m1c; // +0x1c
};

struct Object2
{
    virtual void unk0();
    virtual void unk8();
    virtual void unk10();
    virtual void unk18();
    virtual void* unk20(void*, int);
};

struct Object3
{
    uint8_t pad0[0x58];
    Object4* m58; // +0x58
};

struct Object4
{
    virtual void unk0();
    virtual void unk8();
    virtual void* unk10(Object*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkBaseObject_vftable[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];

Object* hkxAnimatedFloat_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    int value = apArg1->m1c;
    apArg1->m18 = 0;
    if (value >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->unk20(apArg1->m10, (value & 0x3fffffff) * 4);
    }
    apArg1->m10 = 0;
    apArg1->m1c = 0x80000000;
    apArg1->m0 = hkBaseObject_vftable;
    int value6 = apArg2;
    if ((apArg2 & 1) != 0)
    {
        int value3 = 0x28;
        if (apArg1->ma != 0xffff)
        {
            value3 = apArg1->ma;
        }
        Object3* result2 = (Object3*)((Object3*)TlsGetValue(hkMemoryRouter_s_memoryRouter));
        result2->m58->unk10(apArg1, value3);
        value6 = value3;
    }
    return apArg1;
}
}   // namespace ns_hkxAnimatedFloat_scalar_deleting_dtor

// @f4 0x141ab9500
namespace ns_hkxAnimatedFloat_getClassType {
extern unsigned char hkxAnimatedFloatClass[];

void* hkxAnimatedFloat_getClassType()
{
    return hkxAnimatedFloatClass;
}
}   // namespace ns_hkxAnimatedFloat_getClassType

// @f4 0x142aeaaf0
namespace ns_init_hkxAnimatedFloatClass {
extern unsigned char hkxAnimatedFloatClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkxAnimatedFloatClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkxAnimatedFloatClass()
{
    hkClass_ctor(hkxAnimatedFloatClass, "hkxAnimatedFloat", hkReferencedObjectClass_2, 40, 0, 0, 0, 0, hkxAnimatedFloatClass_Members, 2, 0, 0, 0, 1);
}
}   // namespace ns_init_hkxAnimatedFloatClass

// @f4 0x142aeab60
namespace ns_init_hkxAnimatedFloatClass_Members {
extern uint64_t hkxAttributeHintEnum;
extern uint64_t hkxAnimatedFloatClass_Members_1_m_enum;

void init_hkxAnimatedFloatClass_Members()
{
    hkxAnimatedFloatClass_Members_1_m_enum = hkxAttributeHintEnum;
}
}   // namespace ns_init_hkxAnimatedFloatClass_Members

// @f4 0x142aeab70
namespace ns_init_hkxAnimatedFloatTypeInfo {

extern uint64_t hkxAnimatedFloatTypeInfo_m_size;
extern const char* hkxAnimatedFloatTypeInfo;
extern void* hkxAnimatedFloatTypeInfo_m_vtable;
extern const char* hkxAnimatedFloatTypeInfo_m_scopedName;
extern void (*hkxAnimatedFloatTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkxAnimatedFloatTypeInfo_m_cleanupLoadedObjectFunction)();

void* getVtablehkxAnimatedFloat();
void finishLoadedObjecthkxAnimatedFloat();
void cleanupLoadedObjecthkxAnimatedFloat();

// Fills a global class descriptor record.
void init_hkxAnimatedFloatTypeInfo()
{
    void* parent = getVtablehkxAnimatedFloat();
    hkxAnimatedFloatTypeInfo_m_size = 0x28;
    hkxAnimatedFloatTypeInfo = "hkxAnimatedFloat";
    hkxAnimatedFloatTypeInfo_m_scopedName = "!hkxAnimatedFloat";
    hkxAnimatedFloatTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkxAnimatedFloat;
    hkxAnimatedFloatTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkxAnimatedFloat;
    hkxAnimatedFloatTypeInfo_m_vtable = parent;
}

}   // namespace ns_init_hkxAnimatedFloatTypeInfo
