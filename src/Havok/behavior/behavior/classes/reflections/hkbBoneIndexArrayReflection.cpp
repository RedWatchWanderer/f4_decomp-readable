// Functions of Havok/behavior/behavior/classes/reflections/hkbBoneIndexArrayReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141de0790
namespace ns_finishLoadedObjecthkbBoneIndexArray {
// Same code as 0x141de4830 (matched). Original name unknown.

extern uint8_t hkbBoneIndexArray_vftable[];

void finishLoadedObjecthkbBoneIndexArray(uint64_t *argument1)
{
  if (argument1 != (uint64_t *)0x0) {
    *(uint32_t *)((int64_t)argument1 + 0x24) = 0x80000000;
    argument1[3] = 0;
    *(uint32_t *)(argument1 + 4) = 0;
    *argument1 = reinterpret_cast<uint64_t>(hkbBoneIndexArray_vftable);
  }
  return;
}
}   // namespace ns_finishLoadedObjecthkbBoneIndexArray

// @f4 0x141de07c0
namespace ns_cleanupLoadedObjecthkbBoneIndexArray {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbBoneIndexArray(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbBoneIndexArray

// @f4 0x141de07d0
namespace ns_getVtablehkbBoneIndexArray {
extern unsigned char hkbBoneIndexArray_vftable[];

void* getVtablehkbBoneIndexArray()
{
    return hkbBoneIndexArray_vftable;
}
}   // namespace ns_getVtablehkbBoneIndexArray

// @f4 0x141de07e0
namespace ns_hkbBoneIndexArray_ctor_hkFinishLoadedObjectFlag {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    int m20; // +0x20
    unsigned int m24; // +0x24
};

extern unsigned char hkbBoneIndexArray_vftable[];

Object* hkbBoneIndexArray_ctor(Object* apArg1)
{
    apArg1->m24 = 0x80000000;
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    apArg1->m0 = hkbBoneIndexArray_vftable;
    return apArg1;
}
}   // namespace ns_hkbBoneIndexArray_ctor_hkFinishLoadedObjectFlag

// @f4 0x141de0800
namespace ns_hkbBoneIndexArray_dtor {
class Object_141de0800 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Object_141de0800 hkContainerHeapAllocator_s_alloc;

void hkbBindable_dtor(void* object);

struct Object2 {
    uint8_t field00[0x30];
    void* data;
    uint32_t unk38;
    int32_t count;
};

void hkbBoneIndexArray_dtor(Object2* object)
{
    int32_t count = object->count;
    object->unk38 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 2;
        Object_141de0800* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(object->data, bytes);
    }
    object->data = 0;
    object->count = static_cast<int32_t>(0x80000000u);
    return hkbBindable_dtor(object);
}
}   // namespace ns_hkbBoneIndexArray_dtor

// @f4 0x141de0870
namespace ns_hkbBoneIndexArray_operator_delete {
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

void hkbBoneIndexArray_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbBoneIndexArray_operator_delete

// @f4 0x142afa050
namespace ns_init_hkbBoneIndexArrayClass {
extern unsigned char hkbBoneIndexArrayClass_Members[];
extern unsigned char hkbBindableClass[];
extern unsigned char hkbBoneIndexArrayClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbBoneIndexArrayClass()
{
    hkClass_ctor(hkbBoneIndexArrayClass, "hkbBoneIndexArray", hkbBindableClass, 64, 0, 0, 0, 0, hkbBoneIndexArrayClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbBoneIndexArrayClass

// @f4 0x142afa0c0
namespace ns_init_hkbBoneIndexArrayTypeInfo {
extern const char* hkbBoneIndexArrayTypeInfo;
extern const char* hkbBoneIndexArrayTypeInfo_m_scopedName;
extern void* hkbBoneIndexArrayTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbBoneIndexArrayTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbBoneIndexArrayTypeInfo_m_vtable;
extern unsigned __int64 hkbBoneIndexArrayTypeInfo_m_size;
void* getVtablehkbBoneIndexArray();
void finishLoadedObjecthkbBoneIndexArray(void* apObject);
void cleanupLoadedObjecthkbBoneIndexArray(void* apObject);

void init_hkbBoneIndexArrayTypeInfo()
{
	void* pType = getVtablehkbBoneIndexArray();
	hkbBoneIndexArrayTypeInfo = "hkbBoneIndexArray";
	hkbBoneIndexArrayTypeInfo_m_scopedName = "!hkbBoneIndexArray";
	hkbBoneIndexArrayTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbBoneIndexArray;
	hkbBoneIndexArrayTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbBoneIndexArray;
	hkbBoneIndexArrayTypeInfo_m_vtable = pType;
	hkbBoneIndexArrayTypeInfo_m_size = 0x40;
}
}   // namespace ns_init_hkbBoneIndexArrayTypeInfo
