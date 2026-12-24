// Functions of Havok/animation/animation/classes/reflections/hkaLosslessAnimationReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>

// @f4 0x141e13370
namespace ns_finishLoadedObjecthkaLosslessCompressedAnimation {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkaLosslessCompressedAnimation_vftable;

void finishLoadedObjecthkaLosslessCompressedAnimation(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkaLosslessCompressedAnimation_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkaLosslessCompressedAnimation

// @f4 0x141e13390
namespace ns_cleanupLoadedObjecthkaLosslessCompressedAnimation {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkaLosslessCompressedAnimation(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkaLosslessCompressedAnimation

// @f4 0x141e133a0
namespace ns_getVtablehkaLosslessCompressedAnimation {
extern unsigned char hkaLosslessCompressedAnimation_vftable[];

void* getVtablehkaLosslessCompressedAnimation()
{
    return hkaLosslessCompressedAnimation_vftable;
}
}   // namespace ns_getVtablehkaLosslessCompressedAnimation

// @f4 0x141e133b0
namespace ns_hkArray_hkQuaternionf_hkContainerHeapAllocator_ctor {
struct Obj
{
    void* hkArray_hkQuaternionf_hkContainerHeapAllocator_ctor();
};

void* Obj::hkArray_hkQuaternionf_hkContainerHeapAllocator_ctor()
{
    return this;
}
}   // namespace ns_hkArray_hkQuaternionf_hkContainerHeapAllocator_ctor

// @f4 0x141e133c0
namespace ns_hkArrayBase_hkQuaternionf_ctor {
struct Obj
{
    void* hkArrayBase_hkQuaternionf_ctor();
};

void* Obj::hkArrayBase_hkQuaternionf_ctor()
{
    return this;
}
}   // namespace ns_hkArrayBase_hkQuaternionf_ctor

// @f4 0x141e133d0
namespace ns_hkaLosslessCompressedAnimation_ctor_hkFinishLoadedObjectFlag {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkaLosslessCompressedAnimation_vftable[];

Object* hkaLosslessCompressedAnimation_ctor(Object* apArg1)
{
    apArg1->m0 = hkaLosslessCompressedAnimation_vftable;
    return apArg1;
}
}   // namespace ns_hkaLosslessCompressedAnimation_ctor_hkFinishLoadedObjectFlag

// @f4 0x141e13690
namespace ns_hkaLosslessCompressedAnimation_operator_delete {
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

void hkaLosslessCompressedAnimation_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkaLosslessCompressedAnimation_operator_delete

// @f4 0x141e136e0
namespace ns_hkaLosslessCompressedAnimation_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    hkMemoryAllocator* m_heap;   // 58
};
class hkBaseObject { public: virtual ~hkBaseObject() {} };
class hkReferencedObject : public hkBaseObject {
public:
    virtual ~hkReferencedObject() {}
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;   // 0a
    uint32_t pad0c;
};
class hkaLosslessCompressedAnimation : public hkReferencedObject {
public:
    virtual ~hkaLosslessCompressedAnimation();
    uint8_t m_state[0xd0];
    static void operator delete(void* p, size_t nbytes) {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, b->m_memSizeAndFlags == 0xffff ? static_cast<int>(nbytes) : b->m_memSizeAndFlags);
    }
    void* hkaLosslessCompressedAnimation_scalar_deleting_dtor(unsigned int flags);   // scalar deleting destructor (unnamed)
};

// unnamed vector deleting destructor of hkaLosslessCompressedAnimation (sizeof == 0xe0)
void* hkaLosslessCompressedAnimation::hkaLosslessCompressedAnimation_scalar_deleting_dtor(unsigned int flags) {
    this->hkaLosslessCompressedAnimation::~hkaLosslessCompressedAnimation();
    if (flags & 1)
        hkaLosslessCompressedAnimation::operator delete(this, sizeof(hkaLosslessCompressedAnimation));
    return this;
}
}   // namespace ns_hkaLosslessCompressedAnimation_scalar_deleting_dtor

// @f4 0x142b141f0
namespace ns_init_hkaLosslessCompressedAnimationClass {
extern unsigned char hkaLosslessCompressedAnimationEnums[];
extern unsigned char hkaLosslessCompressedAnimationClass_Members[];
extern unsigned char hkaAnimationClass[];
extern unsigned char hkaLosslessCompressedAnimationClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkaLosslessCompressedAnimationClass()
{
    hkClass_ctor(hkaLosslessCompressedAnimationClass, "hkaLosslessCompressedAnimation", hkaAnimationClass, 224, 0, 0, hkaLosslessCompressedAnimationEnums, 1, hkaLosslessCompressedAnimationClass_Members, 11, 0, 0, 0, 0);
}
}   // namespace ns_init_hkaLosslessCompressedAnimationClass

// @f4 0x142b14260
namespace ns_init_hkaLosslessCompressedAnimationTypeInfo {
extern const void* hkaLosslessCompressedAnimationTypeInfo;
extern const void* hkaLosslessCompressedAnimationTypeInfo_m_scopedName;
extern void (*hkaLosslessCompressedAnimationTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkaLosslessCompressedAnimationTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkaLosslessCompressedAnimationTypeInfo_m_vtable;
extern unsigned __int64 hkaLosslessCompressedAnimationTypeInfo_m_size;
extern char str_hkaLosslessCompressedAnimation[];
extern char str_hkaLosslessCompressedAnimation_2[];
void* getVtablehkaLosslessCompressedAnimation();
void finishLoadedObjecthkaLosslessCompressedAnimation();
void cleanupLoadedObjecthkaLosslessCompressedAnimation();

void init_hkaLosslessCompressedAnimationTypeInfo()
{
	void* pResult = getVtablehkaLosslessCompressedAnimation();
	hkaLosslessCompressedAnimationTypeInfo = str_hkaLosslessCompressedAnimation;
	hkaLosslessCompressedAnimationTypeInfo_m_scopedName = str_hkaLosslessCompressedAnimation_2;
	hkaLosslessCompressedAnimationTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkaLosslessCompressedAnimation;
	hkaLosslessCompressedAnimationTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkaLosslessCompressedAnimation;
	hkaLosslessCompressedAnimationTypeInfo_m_vtable = pResult;
	hkaLosslessCompressedAnimationTypeInfo_m_size = 0xe0;
}
}   // namespace ns_init_hkaLosslessCompressedAnimationTypeInfo
