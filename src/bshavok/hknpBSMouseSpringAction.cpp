// Functions of bshavok/hknpBSMouseSpringAction in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <new>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "hkPlanarPrelude.h"

// @f4 0x141dc1f50
namespace ns_hknpBSMouseSpringAction_ctor {
struct Object;
struct Object2;

struct Object
{
    __m128 m0; // +0x0
    __m128 m10; // +0x10
    __m128 m20; // +0x20
    __m128 m30; // +0x30
    __m128 m40; // +0x40
    __m128 m50; // +0x50
    __m128 m60; // +0x60
    __m128 m70; // +0x70
    __m128 m80; // +0x80
    int m90; // +0x90
    int m94; // +0x94
    int m98; // +0x98
    int m9c; // +0x9c
    int ma0; // +0xa0
    int ma4; // +0xa4
};

struct Object2
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    int m18; // +0x18
    uint8_t pad1c[0x4];
    __m128 m20; // +0x20
    __m128 m30; // +0x30
    __m128 m40; // +0x40
    __m128 m50; // +0x50
    __m128 m60; // +0x60
    __m128 m70; // +0x70
    __m128 m80; // +0x80
    __m128 m90; // +0x90
    __m128 ma0; // +0xa0
    __m128 mb0; // +0xb0
    int mc0; // +0xc0
    int mc4; // +0xc4
    int mc8; // +0xc8
    int mcc; // +0xcc
    int md0; // +0xd0
};


extern __m128 g_vectorfConstants_34_m128_f32_0;
extern unsigned char hknpBSMouseSpringAction_vftable[];

Object2* hknpBSMouseSpringAction_ctor(Object2* apArg1, Object* apArg2)
{
    int value = apArg2->m90;
    apArg1->m8 = 0xffff0001;
    apArg1->m10 = 0;
    apArg1->m18 = value;
    apArg1->m0 = hknpBSMouseSpringAction_vftable;
    __m128 value2 = apArg2->m10;
    __m128 value3 = apArg2->m20;
    __m128 value4 = apArg2->m30;
    apArg1->m20 = apArg2->m0;
    apArg1->m30 = value2;
    apArg1->m40 = value3;
    apArg1->m50 = value4;
    apArg1->m60 = apArg2->m40;
    apArg1->m70 = apArg2->m50;
    apArg1->m80 = apArg2->m60;
    apArg1->m90 = apArg2->m70;
    apArg1->ma0 = apArg2->m80;
    apArg1->mc0 = apArg2->m94;
    apArg1->mc4 = apArg2->m98;
    apArg1->mc8 = apArg2->m9c;
    apArg1->mcc = apArg2->ma0;
    apArg1->md0 = apArg2->ma4;
    apArg1->mb0 = g_vectorfConstants_34_m128_f32_0;
    return apArg1;
}
}   // namespace ns_hknpBSMouseSpringAction_ctor

// @f4 0x141dc2020
namespace ns_hknpBSMouseSpringAction_applyAction {
void hknpBSMouseSpringAction_applyAction_bool(void*, void*, void*, unsigned char);

int hknpBSMouseSpringAction_applyAction(void* apArg1, void* apArg2, void* apArg3)
{
    hknpBSMouseSpringAction_applyAction_bool(apArg1, apArg2, apArg3, 1);
    return 0;
}
}   // namespace ns_hknpBSMouseSpringAction_applyAction

// @f4 0x141dc2040
namespace ns_hknpBSMouseSpringAction_applyActionForPhysicsUpdate {
void hknpBSMouseSpringAction_applyAction_bool(void*, void*, void*, int);

int hknpBSMouseSpringAction_applyActionForPhysicsUpdate(void* apArg1, void* apArg2, void* apArg3)
{
    hknpBSMouseSpringAction_applyAction_bool(apArg1, apArg2, apArg3, 0);
    return 0;
}
}   // namespace ns_hknpBSMouseSpringAction_applyActionForPhysicsUpdate

// @f4 0x141dc2060
namespace ns_hknpBSMouseSpringAction_setWorldPosition {
struct Object
{
    uint8_t unk00[0x90];
    __m128 value;
};

void hknpBSMouseSpringAction_setWorldPosition(Object* object, const __m128* value)
{
    object->value = *value;
}
}   // namespace ns_hknpBSMouseSpringAction_setWorldPosition

// @f4 0x141dc2080
namespace ns_hknpBSMouseSpringAction_setGoalRotation {
struct Float4
{
    __m128 v;
};

struct Float3x4
{
    Float4 r0;
    Float4 r1;
    Float4 r2;
};

struct Float4x4
{
    Float3x4 rows;
    Float4 r3;
};

struct OutputObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Float4x4 source;
    Float3x4 result;
};

void hkTransformf_setMul(Float4x4* out, void* third, Float4x4* source);
void hkMatrix3f_mul(Float4x4* out, void* second);

void hknpBSMouseSpringAction_setGoalRotation(OutputObject* output, void* second, void* third)
{
    Float4x4 local;
    hkTransformf_setMul(&local, third, &output->source);
    hkMatrix3f_mul(&local, second);
    output->result = local.rows;
}
}   // namespace ns_hknpBSMouseSpringAction_setGoalRotation

// @f4 0x141dc20e0
namespace ns_hknpBSMouseSpringAction_getWorldPosition {
struct Object;

struct Object
{
    uint8_t pad0[0x90];
    unsigned char m90; // +0x90
};


void* hknpBSMouseSpringAction_getWorldPosition(Object* apArg1)
{
    return &apArg1->m90;
}
}   // namespace ns_hknpBSMouseSpringAction_getWorldPosition

// @f4 0x141dc20f0
namespace ns_hknpBSMouseSpringAction_getLocalPosition {
struct Object;

struct Object
{
    uint8_t pad0[0xa0];
    unsigned char ma0; // +0xa0
};


void* hknpBSMouseSpringAction_getLocalPosition(Object* apArg1)
{
    return &apArg1->ma0;
}
}   // namespace ns_hknpBSMouseSpringAction_getLocalPosition

// @f4 0x141dc2640
namespace ns_hknpBSMouseSpringAction_operator_delete {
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

void hknpBSMouseSpringAction_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hknpBSMouseSpringAction_operator_delete

// @f4 0x141dc2690
namespace ns_hknpBSMouseSpringAction_scalar_deleting_dtor {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct hknpBSMouseSpringAction;
struct hkMemoryRouter;
struct hkMemoryAllocator;

struct hknpBSMouseSpringAction
{
    void* m0; // +0x0
    uint8_t pad8[0x2];
    unsigned short m_memSize; // +0xa, upper half of m_memSizeAndRefCount
};

struct hkMemoryRouter
{
    uint8_t pad0[0x58];
    hkMemoryAllocator* m_heap; // +0x58
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void vf1();
    virtual void* blockFree(void*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
// hkBaseObject's vtable
extern unsigned char hkBaseObject_vftable[];
extern "C" __declspec(dllimport) hkMemoryRouter* __stdcall TlsGetValue(int);

// src: PC_PDB_2019 0x141dc2690 (hknpBSMouseSpringAction scalar deleting destructor)
void* hknpBSMouseSpringAction_ScalarDeletingDestructor(hknpBSMouseSpringAction* self, unsigned char flags)
{
    self->m0 = hkBaseObject_vftable;
    if ((flags & 1) != 0)
    {
        int value = 0xe0;
        if (self->m_memSize != 0xffff)
        {
            value = self->m_memSize;
        }
        hkMemoryRouter* result = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result->m_heap->blockFree(self, value);
    }
    return self;
}
}   // namespace ns_hknpBSMouseSpringAction_scalar_deleting_dtor

// @f4 0x142af8bc0
namespace ns_init_bhkConvert_fBS2HkScaleSC_hknpBSMouseSpringAction {
extern float fHk2BSScaleSC_hknpBSMouseSpringAction;
extern float fBS2HkScaleSC_hknpBSMouseSpringAction;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_hknpBSMouseSpringAction()
{
    fBS2HkScaleSC_hknpBSMouseSpringAction = 1.0f / fHk2BSScaleSC_hknpBSMouseSpringAction;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_hknpBSMouseSpringAction

// @f4 0x142af8be0
namespace ns_init_bhkConvert_vBS2HkScaleSC_hknpBSMouseSpringAction {
extern float fBS2HkScaleSC_hknpBSMouseSpringAction;
extern float vBS2HkScaleSC_hknpBSMouseSpringAction;
extern float vBS2HkScaleSC_m128_f32_1_hknpBSMouseSpringAction;
extern float vBS2HkScaleSC_m128_f32_2_hknpBSMouseSpringAction;

void init_bhkConvert_vBS2HkScaleSC_hknpBSMouseSpringAction()
{
	vBS2HkScaleSC_hknpBSMouseSpringAction = fBS2HkScaleSC_hknpBSMouseSpringAction;
	vBS2HkScaleSC_m128_f32_1_hknpBSMouseSpringAction = fBS2HkScaleSC_hknpBSMouseSpringAction;
	vBS2HkScaleSC_m128_f32_2_hknpBSMouseSpringAction = fBS2HkScaleSC_hknpBSMouseSpringAction;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_hknpBSMouseSpringAction
