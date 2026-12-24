// Functions of Havok/animation/animation/classes/reflections/hkaInterleavedUncompressedAnimationReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>

// @f4 0x141e131c0
namespace ns_finishLoadedObjecthkaInterleavedUncompressedAnimation {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkaInterleavedUncompressedAnimation_vftable;

void finishLoadedObjecthkaInterleavedUncompressedAnimation(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkaInterleavedUncompressedAnimation_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkaInterleavedUncompressedAnimation

// @f4 0x141e131e0
namespace ns_cleanupLoadedObjecthkaInterleavedUncompressedAnimation {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkaInterleavedUncompressedAnimation(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkaInterleavedUncompressedAnimation

// @f4 0x141e131f0
namespace ns_getVtablehkaInterleavedUncompressedAnimation {
extern unsigned char hkaInterleavedUncompressedAnimation_vftable[];

void* getVtablehkaInterleavedUncompressedAnimation()
{
    return hkaInterleavedUncompressedAnimation_vftable;
}
}   // namespace ns_getVtablehkaInterleavedUncompressedAnimation

// @f4 0x141e13200
namespace ns_hkaInterleavedUncompressedAnimation_ctor_hkFinishLoadedObjectFlag {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkaInterleavedUncompressedAnimation_vftable[];

Object* hkaInterleavedUncompressedAnimation_ctor(Object* apArg1)
{
    apArg1->m0 = hkaInterleavedUncompressedAnimation_vftable;
    return apArg1;
}
}   // namespace ns_hkaInterleavedUncompressedAnimation_ctor_hkFinishLoadedObjectFlag

// @f4 0x141e13210
namespace ns_hkaInterleavedUncompressedAnimation_dtor {
class Allocator;

class LocalAllocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

struct Object2 {
    void* data;
    uint32_t field;
    int32_t count;
};

struct Object {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    Object2 first;
    Object2 second;
};

static inline void releaseBuffer(LocalAllocator* allocator, Object2* buffer, uint32_t elementSize)
{
    int32_t count = buffer->count;
    buffer->field = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * elementSize;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}

void hkaAnimation_dtor(Object* object);

void hkaInterleavedUncompressedAnimation_dtor(Object* object)
{
    LocalAllocator* allocator = reinterpret_cast<LocalAllocator*>(&hkContainerHeapAllocator_s_alloc);
    releaseBuffer(allocator, &object->second, 4);
    releaseBuffer(allocator, &object->first, 48);
    return hkaAnimation_dtor(object);
}
}   // namespace ns_hkaInterleavedUncompressedAnimation_dtor

// @f4 0x141e132b0
namespace ns_hkaInterleavedUncompressedAnimation_operator_delete {
// src: PC_PDB_2019 0x141e132b0
// Havok's memory router keeps its heap allocator in a thread-local router; the allocator hands
// out and takes back raw blocks of memory. The object records the size it was allocated with in
// its header, so delete can return the right number of bytes.

extern unsigned int hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter's thread-local slot index
extern void* (__stdcall* imp_TlsGetValue)(unsigned long tlsSlot);   // the imported TlsGetValue

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(unsigned int numBytes);               // +0x08
    virtual void blockFree(void* memory, unsigned int numBytes);    // +0x10
};

struct hkMemoryRouter
{
    static hkMemoryRouter& getInstance()
    {
        return *static_cast<hkMemoryRouter*>(imp_TlsGetValue(hkMemoryRouter_s_memoryRouter));
    }

    hkMemoryAllocator& heap() { return *m_heap; }

    char m_stack[0x58];
    hkMemoryAllocator* m_heap;   // +0x58
};

class hkaInterleavedUncompressedAnimation
{
public:
    static void operator delete(void* p, unsigned __int64 nbytes);

    void* m_vtable;             // +0x00
    unsigned short m_refCount;  // +0x08
    unsigned short m_memSize;   // +0x0a
};

void hkaInterleavedUncompressedAnimation::operator delete(void* p, unsigned __int64 nbytes)
{
    unsigned int numBytes = (unsigned int)nbytes;
    unsigned short recorded = ((hkaInterleavedUncompressedAnimation*)p)->m_memSize;
    if (recorded != 0xFFFF)
        numBytes = recorded;
    hkMemoryRouter::getInstance().heap().blockFree(p, numBytes);
}
}   // namespace ns_hkaInterleavedUncompressedAnimation_operator_delete

// @f4 0x141e13300
namespace ns_hkaInterleavedUncompressedAnimation_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkaInterleavedUncompressedAnimation_dtor(void* self);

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
    hkaInterleavedUncompressedAnimation_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x58 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkaInterleavedUncompressedAnimation_scalar_deleting_dtor

// @f4 0x142b14120
namespace ns_init_hkaInterleavedUncompressedAnimationClass {
extern unsigned char hkaInterleavedUncompressedAnimationClass_Members[];
extern unsigned char hkaAnimationClass[];
extern unsigned char hkaInterleavedUncompressedAnimationClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkaInterleavedUncompressedAnimationClass()
{
    hkClass_ctor(hkaInterleavedUncompressedAnimationClass, "hkaInterleavedUncompressedAnimation", hkaAnimationClass, 88, 0, 0, 0, 0, hkaInterleavedUncompressedAnimationClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hkaInterleavedUncompressedAnimationClass

// @f4 0x142b14190
namespace ns_init_hkaInterleavedUncompressedAnimationTypeInfo {
extern const void* hkaInterleavedUncompressedAnimationTypeInfo;
extern const void* hkaInterleavedUncompressedAnimationTypeInfo_m_scopedName;
extern void (*hkaInterleavedUncompressedAnimationTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkaInterleavedUncompressedAnimationTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkaInterleavedUncompressedAnimationTypeInfo_m_vtable;
extern unsigned __int64 hkaInterleavedUncompressedAnimationTypeInfo_m_size;
extern char str_hkaInterleavedUncompressedAnimation[];
extern char str_hkaInterleavedUncompressedAnimation_2[];
void* getVtablehkaInterleavedUncompressedAnimation();
void finishLoadedObjecthkaInterleavedUncompressedAnimation();
void cleanupLoadedObjecthkaInterleavedUncompressedAnimation();

void init_hkaInterleavedUncompressedAnimationTypeInfo()
{
	void* pResult = getVtablehkaInterleavedUncompressedAnimation();
	hkaInterleavedUncompressedAnimationTypeInfo = str_hkaInterleavedUncompressedAnimation;
	hkaInterleavedUncompressedAnimationTypeInfo_m_scopedName = str_hkaInterleavedUncompressedAnimation_2;
	hkaInterleavedUncompressedAnimationTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkaInterleavedUncompressedAnimation;
	hkaInterleavedUncompressedAnimationTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkaInterleavedUncompressedAnimation;
	hkaInterleavedUncompressedAnimationTypeInfo_m_vtable = pResult;
	hkaInterleavedUncompressedAnimationTypeInfo_m_size = 0x58;
}
}   // namespace ns_init_hkaInterleavedUncompressedAnimationTypeInfo
