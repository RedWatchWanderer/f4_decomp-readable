// Functions of Havok/common/geometryutilities/classes/reflections/hkMemoryMeshTextureReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141df0690
namespace ns_finishLoadedObjecthkMemoryMeshTexture {
// Same code as 0x141df8ec0 (matched). Original name unknown.

uint64_t hkStringPtr_ctor_hkFinishLoadedObjectFlag(uint64_t);

extern unsigned char hkMemoryMeshTexture_vftable[];

void finishLoadedObjecthkMemoryMeshTexture(uint64_t arg1)
{
    if (!(arg1 == 0)) {
        *reinterpret_cast<uint64_t*>((arg1 + 16) - 0x10) = reinterpret_cast<uintptr_t>(hkMemoryMeshTexture_vftable);
        hkStringPtr_ctor_hkFinishLoadedObjectFlag((arg1 + 16));
    }
}
}   // namespace ns_finishLoadedObjecthkMemoryMeshTexture

// @f4 0x141df06c0
namespace ns_cleanupLoadedObjecthkMemoryMeshTexture {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkMemoryMeshTexture(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkMemoryMeshTexture

// @f4 0x141df06d0
namespace ns_getVtablehkMemoryMeshTexture {
class hkFinishLoadedObjectFlag
{
public:
    int m_flag;
};

struct Target
{
    void* m_vtable;
    __int64 m_pad0;
    unsigned __int64 m_base[3];
};

extern "C" char hkMemoryMeshTexture_vftable;
extern "C" void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void*, hkFinishLoadedObjectFlag);

// src: PC_PDB_2019 0x141df06d0
void* getVtablehkMemoryMeshTexture()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    Target u;
    u.m_vtable = &hkMemoryMeshTexture_vftable;
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(u.m_base, flag);
    return u.m_vtable;
}
}   // namespace ns_getVtablehkMemoryMeshTexture

// @f4 0x141df0770
namespace ns_hkMemoryMeshTexture_dtor {
class Allocator;

class Allocator_141df0770 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;
extern const void* const hkBaseObject_vftable[];
extern void hkStringPtr_dtor(void* subObject);

struct SubObject {
    uint64_t unk00;
};

struct BufferEntry {
    const void* const* vtable;
    uint64_t unk08;
    SubObject subObject;
    void* data;
    uint32_t unk20;
    int32_t count;
};

void hkMemoryMeshTexture_dtor(BufferEntry* object)
{
    int32_t count = object->count;
    object->unk20 = 0;
    if (count >= 0)
    {
        uint32_t size = static_cast<uint32_t>(count) & 0x3fffffffu;
        Allocator_141df0770* allocator = reinterpret_cast<Allocator_141df0770*>(&hkContainerHeapAllocator_s_alloc);
        allocator->unk20(object->data, size);
    }
    object->data = 0;
    object->count = static_cast<int32_t>(0x80000000u);
    hkStringPtr_dtor(&object->subObject);
    object->vtable = hkBaseObject_vftable;
}
}   // namespace ns_hkMemoryMeshTexture_dtor

// @f4 0x141df07f0
namespace ns_hkMemoryMeshTexture_operator_delete {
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

void hkMemoryMeshTexture_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkMemoryMeshTexture_operator_delete

// @f4 0x141df0840
namespace ns_hkMeshTexture_operator_delete {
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

void hkMeshTexture_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkMeshTexture_operator_delete

// @f4 0x141df0940
namespace ns_hkMeshTexture_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkMeshTexture_scalar_deleting_dtor

// @f4 0x141df09a0
namespace ns_hkMemoryMeshTexture_isReadOnly {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool hkMemoryMeshTexture_isReadOnly()
{
    return false;
}
}   // namespace ns_hkMemoryMeshTexture_isReadOnly

// @f4 0x142b06120
namespace ns_init_hkMemoryMeshTexture_Members {
extern void* hkMeshTextureFormatEnum;
extern void* hkMeshTextureFilterModeEnum;
extern void* hkMeshTextureTextureUsageTypeEnum;
extern void* hkMemoryMeshTexture_Members_2_m_enum;
extern void* hkMemoryMeshTexture_Members_4_m_enum;
extern void* hkMemoryMeshTexture_Members_5_m_enum;

void* init_hkMemoryMeshTexture_Members()
{
    hkMemoryMeshTexture_Members_2_m_enum = hkMeshTextureFormatEnum;
    hkMemoryMeshTexture_Members_4_m_enum = hkMeshTextureFilterModeEnum;
    hkMemoryMeshTexture_Members_5_m_enum = hkMeshTextureTextureUsageTypeEnum;
    return hkMeshTextureTextureUsageTypeEnum;
}
}   // namespace ns_init_hkMemoryMeshTexture_Members

// @f4 0x142b06150
namespace ns_init_hkMemoryMeshTextureClass {
extern unsigned char hkMemoryMeshTexture_Members[];
extern unsigned char hkMeshTextureClass[];
extern unsigned char hkMemoryMeshTextureClass_2[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkMemoryMeshTextureClass()
{
    hkClass_ctor(hkMemoryMeshTextureClass_2, "hkMemoryMeshTexture", hkMeshTextureClass, 48, 0, 0, 0, 0, hkMemoryMeshTexture_Members, 7, 0, 0, 0, 2);
}
}   // namespace ns_init_hkMemoryMeshTextureClass

// @f4 0x142b061c0
namespace ns_init_hkMemoryMeshTextureTypeInfo {
void finishLoadedObjecthkMemoryMeshTexture(void* object);
void cleanupLoadedObjecthkMemoryMeshTexture(void* object);
void* getVtablehkMemoryMeshTexture_hkMemoryMeshTextureReflection();

struct TypeInfo
{
    const char* name;                     // 0x00
    const char* scopedName;               // 0x08
    void (*finishLoaded)(void* object);   // 0x10
    void (*cleanupLoaded)(void* object);  // 0x18
    void* classInfo;                      // 0x20
    uint64_t size;                        // 0x28
};

extern TypeInfo hkMemoryMeshTextureTypeInfo;

void init_hkMemoryMeshTextureTypeInfo()
{
    void* classInfo = getVtablehkMemoryMeshTexture_hkMemoryMeshTextureReflection();
    hkMemoryMeshTextureTypeInfo.name = "hkMemoryMeshTexture";
    hkMemoryMeshTextureTypeInfo.scopedName = "!hkMemoryMeshTexture";
    hkMemoryMeshTextureTypeInfo.finishLoaded = finishLoadedObjecthkMemoryMeshTexture;
    hkMemoryMeshTextureTypeInfo.cleanupLoaded = cleanupLoadedObjecthkMemoryMeshTexture;
    hkMemoryMeshTextureTypeInfo.classInfo = classInfo;
    hkMemoryMeshTextureTypeInfo.size = 0x30;
}
}   // namespace ns_init_hkMemoryMeshTextureTypeInfo
