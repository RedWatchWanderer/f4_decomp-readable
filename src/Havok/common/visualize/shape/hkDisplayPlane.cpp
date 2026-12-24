// Functions of Havok/common/visualize/shape/hkDisplayPlane in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>
#include <windows.h>

// @f4 0x141aaa700
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkDisplayPlane_ctor {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkGeometry;
class hkDisplayGeometry : public hkReferencedObject {
public:
    hkDisplayGeometry(int type) : m_geometry(0), m_type(type) { m_transform.setIdentity(); }
    virtual void buildGeometry() = 0;
    hkGeometry* m_geometry;
    hkTransformf m_transform;
    int m_type;
};

class hkDisplayPlane : public hkDisplayGeometry {
public:
    hkDisplayPlane(const hkVector4f& normal, const hkVector4f& perpToNormal,
        const hkVector4f& center, const hkVector4f& extent);
    virtual void buildGeometry();
    hkVector4f m_normal;
    hkVector4f m_center;
    hkVector4f m_perpToNormal;
    hkVector4f m_extent;
};

// src: PC_PDB_2019 0x141aaa700
hkDisplayPlane::hkDisplayPlane(const hkVector4f& normal, const hkVector4f& perpToNormal,
    const hkVector4f& center, const hkVector4f& extent)
    : hkDisplayGeometry(7), m_normal(normal), m_center(center), m_perpToNormal(perpToNormal), m_extent(extent) {}

}   // namespace ns_hkDisplayPlane_ctor
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141aaa790
namespace ns_hkDisplayPlane_buildGeometry {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x58];
    Object2* m58; // +0x58
};

struct Object2
{
    virtual void vf0();
    virtual Object3* vf1(int);
};

struct Object3
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    int m18; // +0x18
    unsigned int m1c; // +0x1c
    void* m20; // +0x20
    int m28; // +0x28
    unsigned int m2c; // +0x2c
};

struct Object4
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    uint8_t pad18[0x58];
    unsigned char m70; // +0x70
    uint8_t pad71[0xf];
    unsigned char m80; // +0x80
    uint8_t pad81[0xf];
    unsigned char m90; // +0x90
    uint8_t pad91[0xf];
    unsigned char ma0; // +0xa0
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkGeometry_vftable[];
void hkGeometryUtils_createPlaneGeometry(void*, void*, void*, void*, Object3*);
extern "C" __declspec(dllimport) Object* __stdcall TlsGetValue(int);

void hkDisplayPlane_buildGeometry(Object4* apArg1)
{
    Object* result = (Object*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Object3* result2 = (Object3*)result->m58->vf1(0x30);
    Object3* value3;
    if (result2 != 0)
    {
        result2->m8 = 0xffff0001;
        result2->m0 = hkGeometry_vftable;
        (&result2->m1c)[0] = 0x80000000;
        (&result2->m10)[0] = 0;
        result2->m18 = 0;
        result2->m20 = 0;
        result2->m28 = 0;
        (&result2->m2c)[0] = 0x80000000;
        value3 = result2;
    }
    else
    {
        value3 = 0;
    }
    apArg1->m10 = value3;
    hkGeometryUtils_createPlaneGeometry(&apArg1->m70, &apArg1->m90, &apArg1->m80, &apArg1->ma0, value3);
}
}   // namespace ns_hkDisplayPlane_buildGeometry

// @f4 0x141aaaa60
namespace ns_hkDisplayPlane_getNormal {
struct UnkContainer {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* field70;
};

void** hkDisplayPlane_getNormal(UnkContainer* p) { return &p->field70; }
}   // namespace ns_hkDisplayPlane_getNormal

// @f4 0x141aaaa70
namespace ns_hkDisplayPlane_getCenter {
struct Object;

struct Object
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
};


void* hkDisplayPlane_getCenter(Object* apArg1)
{
    return &apArg1->m80;
}
}   // namespace ns_hkDisplayPlane_getCenter

// @f4 0x141aaaa80
namespace ns_hkDisplayPlane_getPerpToNormal {
struct Object;

struct Object
{
    uint8_t pad0[0x90];
    unsigned char m90; // +0x90
};


void* hkDisplayPlane_getPerpToNormal(Object* apArg1)
{
    return &apArg1->m90;
}
}   // namespace ns_hkDisplayPlane_getPerpToNormal

// @f4 0x141aaaa90
namespace ns_hkDisplayPlane_getExtents {
struct Object;

struct Object
{
    uint8_t pad0[0xa0];
    unsigned char ma0; // +0xa0
};


void* hkDisplayPlane_getExtents(Object* apArg1)
{
    return &apArg1->ma0;
}
}   // namespace ns_hkDisplayPlane_getExtents

// @f4 0x141aaaaa0
namespace ns_hkDisplayPlane_dtor {
void hkDisplayGeometry_dtor();

void hkDisplayPlane_dtor(void)
{
    hkDisplayGeometry_dtor();
    return;
}
}   // namespace ns_hkDisplayPlane_dtor

// @f4 0x141aaaab0
namespace ns_hkDisplayPlane_operator_delete {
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

void hkDisplayPlane_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkDisplayPlane_operator_delete

// @f4 0x141aaab00
namespace ns_hkDisplayPlane_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkDisplayGeometry_dtor(void* self);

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
    hkDisplayGeometry_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xb0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkDisplayPlane_scalar_deleting_dtor
