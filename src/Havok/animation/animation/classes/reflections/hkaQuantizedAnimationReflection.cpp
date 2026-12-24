// Functions of Havok/animation/animation/classes/reflections/hkaQuantizedAnimationReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>

// @f4 0x141e139f0
namespace ns_cleanupLoadedObjecthkaQuantizedAnimationTrackCompressionParams {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkaQuantizedAnimationTrackCompressionParams() {
}
}   // namespace ns_cleanupLoadedObjecthkaQuantizedAnimationTrackCompressionParams

// @f4 0x141e13a00
namespace ns_finishLoadedObjecthkaQuantizedAnimation {
extern void* hkaQuantizedAnimation_vftable;

void hkaQuantizedAnimation_handleEndian(void* object);

void finishLoadedObjecthkaQuantizedAnimation(void* object, int flags)
{
    if (!object)
        return;

    *(void**)object = &hkaQuantizedAnimation_vftable;

    if (flags != 0)
        hkaQuantizedAnimation_handleEndian(object);
}
}   // namespace ns_finishLoadedObjecthkaQuantizedAnimation

// @f4 0x141e13a20
namespace ns_cleanupLoadedObjecthkaQuantizedAnimation {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkaQuantizedAnimation(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkaQuantizedAnimation

// @f4 0x141e13a30
namespace ns_getVtablehkaQuantizedAnimation {
extern unsigned char hkaQuantizedAnimation_vftable[];

void* getVtablehkaQuantizedAnimation()
{
    return hkaQuantizedAnimation_vftable;
}
}   // namespace ns_getVtablehkaQuantizedAnimation

// @f4 0x141e13a40
namespace ns_hkaQuantizedAnimation_ctor_hkFinishLoadedObjectFlag {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkaQuantizedAnimation_vftable[];
void hkaQuantizedAnimation_handleEndian(Object*, int);

void* hkaQuantizedAnimation_ctor(Object* apArg1, int apArg2)
{
    apArg1->m0 = hkaQuantizedAnimation_vftable;
    if (apArg2 != 0)
    {
        hkaQuantizedAnimation_handleEndian(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_hkaQuantizedAnimation_ctor_hkFinishLoadedObjectFlag

// @f4 0x141e13a80
namespace ns_hkaQuantizedAnimation_operator_delete {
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

void hkaQuantizedAnimation_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkaQuantizedAnimation_operator_delete

// @f4 0x141e13ad0
namespace ns_hkaQuantizedAnimation_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkaQuantizedAnimation_dtor(void* self);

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
    hkaQuantizedAnimation_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x58 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkaQuantizedAnimation_scalar_deleting_dtor

// @f4 0x142b144d0
namespace ns_init_hkaQuantizedAnimationClass {
extern unsigned char hkaQuantizedAnimation_Members[];
extern unsigned char hkaAnimationClass[];
extern unsigned char hkaQuantizedAnimationClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkaQuantizedAnimationClass()
{
    hkClass_ctor(hkaQuantizedAnimationClass, "hkaQuantizedAnimation", hkaAnimationClass, 88, 0, 0, 0, 0, hkaQuantizedAnimation_Members, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hkaQuantizedAnimationClass

// @f4 0x142b14540
namespace ns_init_hkaQuantizedAnimationTrackCompressionParamsClass {
extern unsigned char hkaQuantizedAnimation_TrackCompressionParamsClass_Members[];
extern unsigned char hkaQuantizedAnimationTrackCompressionParamsClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkaQuantizedAnimationTrackCompressionParamsClass()
{
    hkClass_ctor(hkaQuantizedAnimationTrackCompressionParamsClass, "hkaQuantizedAnimationTrackCompressionParams", 0, 16, 0, 0, 0, 0, hkaQuantizedAnimation_TrackCompressionParamsClass_Members, 4, 0, 0, 0, 0);
}
}   // namespace ns_init_hkaQuantizedAnimationTrackCompressionParamsClass

// @f4 0x142b145a0
namespace ns_init_hkaQuantizedAnimationTypeInfo {
extern const void* hkaQuantizedAnimationTypeInfo;
extern const void* hkaQuantizedAnimationTypeInfo_m_scopedName;
extern void (*hkaQuantizedAnimationTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkaQuantizedAnimationTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkaQuantizedAnimationTypeInfo_m_vtable;
extern unsigned __int64 hkaQuantizedAnimationTypeInfo_m_size;
extern char str_hkaQuantizedAnimation[];
extern char str_hkaQuantizedAnimation_2[];
void* getVtablehkaQuantizedAnimation();
void finishLoadedObjecthkaQuantizedAnimation();
void cleanupLoadedObjecthkaQuantizedAnimation();

void init_hkaQuantizedAnimationTypeInfo()
{
	void* pResult = getVtablehkaQuantizedAnimation();
	hkaQuantizedAnimationTypeInfo = str_hkaQuantizedAnimation;
	hkaQuantizedAnimationTypeInfo_m_scopedName = str_hkaQuantizedAnimation_2;
	hkaQuantizedAnimationTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkaQuantizedAnimation;
	hkaQuantizedAnimationTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkaQuantizedAnimation;
	hkaQuantizedAnimationTypeInfo_m_vtable = pResult;
	hkaQuantizedAnimationTypeInfo_m_size = 0x58;
}
}   // namespace ns_init_hkaQuantizedAnimationTypeInfo
