// Functions of Havok/behavior/behavior/classes/reflections/hkbExtrapolatingTransitionEffectReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>
#include <cstdint>
#include "hkPlanarPrelude.h"

// @f4 0x141de3590
namespace ns_finishLoadedObjecthkbExtrapolatingTransitionEffect {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbExtrapolatingTransitionEffect_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkbExtrapolatingTransitionEffect(void* apThis)
{
	if (apThis)
		hkbExtrapolatingTransitionEffect_ctor_hkFinishLoadedObjectFlag(apThis);
}
}   // namespace ns_finishLoadedObjecthkbExtrapolatingTransitionEffect

// @f4 0x141de35b0
namespace ns_cleanupLoadedObjecthkbExtrapolatingTransitionEffect {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbExtrapolatingTransitionEffect(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbExtrapolatingTransitionEffect

// @f4 0x141de35c0
namespace ns_getVtablehkbExtrapolatingTransitionEffect {
void hkbExtrapolatingTransitionEffect_ctor_hkFinishLoadedObjectFlag(void* pObject, int flag);

void* getVtablehkbExtrapolatingTransitionEffect()
{
    char object[0x2b0];
    hkbExtrapolatingTransitionEffect_ctor_hkFinishLoadedObjectFlag(object, 0);
    return *(void**)object;
}
}   // namespace ns_getVtablehkbExtrapolatingTransitionEffect

// @f4 0x141de35e0
namespace ns_hkbExtrapolatingTransitionEffect_ctor_hkFinishLoadedObjectFlag {
extern uint8_t hkbExtrapolatingTransitionEffect_vftable[];
extern void hkbGeneratorPartitionInfo_ctor(uint64_t);
extern void hkbGeneratorSyncInfo_ctor(uint64_t);
extern void hkbBlendingTransitionEffect_ctor_hkFinishLoadedObjectFlag(void);

uint64_t * hkbExtrapolatingTransitionEffect_ctor_hkFinishLoadedObjectFlag(uint64_t *argument1)
{
  hkbBlendingTransitionEffect_ctor_hkFinishLoadedObjectFlag();
  *argument1 = reinterpret_cast<uint64_t>(hkbExtrapolatingTransitionEffect_vftable);
  hkbGeneratorSyncInfo_ctor((uint64_t)(argument1 + 0x28));
  hkbGeneratorPartitionInfo_ctor((uint64_t)(argument1 + 0x3d));
  *(uint32_t *)((int64_t)argument1 + 0x27c) = 0x80000000;
  argument1[0x4e] = 0;
  *(uint32_t *)(argument1 + 0x4f) = 0;
  argument1[0x50] = 0;
  *(uint32_t *)(argument1 + 0x51) = 0;
  *(uint32_t *)((int64_t)argument1 + 0x28c) = 0x80000000;
  argument1[0x52] = 0;
  *(uint32_t *)(argument1 + 0x53) = 0;
  *(uint32_t *)((int64_t)argument1 + 0x29c) = 0x80000000;
  return argument1;
}
}   // namespace ns_hkbExtrapolatingTransitionEffect_ctor_hkFinishLoadedObjectFlag

// @f4 0x141de3710
namespace ns_hkbExtrapolatingTransitionEffect_dtor {
class hkMemoryAllocator {
public:
    virtual void* allocate(int numBytes);
    virtual void* allocateAligned(int numBytes, int alignment);
    virtual void* blockAllocate(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void deallocate(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkQsTransformf {
    float m_elems[12];
};

struct hkArrayQsTransform {
    hkQsTransformf* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArrayQsTransform()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
            allocator.deallocate(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(hkQsTransformf));
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArrayFloat {
    float* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArrayFloat()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
            allocator.deallocate(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(float));
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
};

class hkbBlendingTransitionEffect {
public:
    virtual ~hkbBlendingTransitionEffect();
    char m_padding[616];
};

class hkbExtrapolatingTransitionEffect : public hkbBlendingTransitionEffect {
public:
    hkArrayQsTransform m_pose;
    hkArrayQsTransform m_additivePose;
    hkArrayFloat m_boneWeights;
    float m_toGeneratorDuration;
};

void hkbBlendingTransitionEffect_dtor(hkbExtrapolatingTransitionEffect* p);

// src: PC_PDB_2019 0x141de3710
void hkbExtrapolatingTransitionEffect_dtor(hkbExtrapolatingTransitionEffect* p)
{
    p->m_boneWeights.~hkArrayFloat();
    p->m_additivePose.~hkArrayQsTransform();
    p->m_pose.~hkArrayQsTransform();
    hkbBlendingTransitionEffect_dtor(p);
}
}   // namespace ns_hkbExtrapolatingTransitionEffect_dtor

// @f4 0x141de3820
namespace ns_hkbExtrapolatingTransitionEffect_operator_delete {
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

void hkbExtrapolatingTransitionEffect_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbExtrapolatingTransitionEffect_operator_delete

// @f4 0x141de3870
namespace ns_hkbExtrapolatingTransitionEffect_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbExtrapolatingTransitionEffect_dtor(void* self);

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
    hkbExtrapolatingTransitionEffect_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x2b0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbExtrapolatingTransitionEffect_scalar_deleting_dtor

// @f4 0x142afc240
namespace ns_init_hkbExtrapolatingTransitionEffectClass {
extern unsigned char hkbExtrapolatingTransitionEffect_Members[];
extern unsigned char hkbBlendingTransitionEffectClass[];
extern unsigned char hkbExtrapolatingTransitionEffectClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbExtrapolatingTransitionEffectClass()
{
    hkClass_ctor(hkbExtrapolatingTransitionEffectClass, "hkbExtrapolatingTransitionEffect", hkbBlendingTransitionEffectClass, 688, 0, 0, 0, 0, hkbExtrapolatingTransitionEffect_Members, 11, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbExtrapolatingTransitionEffectClass

// @f4 0x142afc2b0
namespace ns_init_hkbExtrapolatingTransitionEffectTypeInfo {
extern const char* hkbExtrapolatingTransitionEffectTypeInfo;
extern const char* hkbExtrapolatingTransitionEffectTypeInfo_m_scopedName;
extern void* hkbExtrapolatingTransitionEffectTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbExtrapolatingTransitionEffectTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbExtrapolatingTransitionEffectTypeInfo_m_vtable;
extern unsigned __int64 hkbExtrapolatingTransitionEffectTypeInfo_m_size;
void* getVtablehkbExtrapolatingTransitionEffect();
void finishLoadedObjecthkbExtrapolatingTransitionEffect(void* apObject);
void cleanupLoadedObjecthkbExtrapolatingTransitionEffect(void* apObject);

void init_hkbExtrapolatingTransitionEffectTypeInfo()
{
	void* pType = getVtablehkbExtrapolatingTransitionEffect();
	hkbExtrapolatingTransitionEffectTypeInfo = "hkbExtrapolatingTransitionEffect";
	hkbExtrapolatingTransitionEffectTypeInfo_m_scopedName = "!hkbExtrapolatingTransitionEffect";
	hkbExtrapolatingTransitionEffectTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbExtrapolatingTransitionEffect;
	hkbExtrapolatingTransitionEffectTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbExtrapolatingTransitionEffect;
	hkbExtrapolatingTransitionEffectTypeInfo_m_vtable = pType;
	hkbExtrapolatingTransitionEffectTypeInfo_m_size = 0x2b0;
}
}   // namespace ns_init_hkbExtrapolatingTransitionEffectTypeInfo
