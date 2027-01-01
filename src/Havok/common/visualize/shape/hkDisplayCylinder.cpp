// Functions of Havok/common/visualize/shape/hkDisplayCylinder in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <xmmintrin.h>
#include <new>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "types/hkGeometry.h"
#include "enums/hkDisplayGeometryType.h"

// @f4 0x141aabd00  Havok/common/visualize/shape/hkDisplayCylinder.cpp:17
namespace ns_hkDisplayCylinder_ctor {
struct hkDisplayCylinder;
struct hkVector4f;
struct Object3;

struct hkDisplayCylinder
{
    void* m0; // +0x0
    unsigned int m_memSizeAndRefCount; // +0x8
    uint8_t padc[0x4];
    hkGeometry* m_geometry; // +0x10
    uint8_t pad18[0x8];
    __m128 m_transform_m_rotation_m_col0; // +0x20
    __m128 m_transform_m_rotation_m_col1; // +0x30
    __m128 m_transform_m_rotation_m_col2; // +0x40
    __m128 m_transform_m_translation; // +0x50
    int m_type; // +0x60
    uint8_t pad64[0xc];
    __m128 m_top; // +0x70
    __m128 m_bottom; // +0x80
    float m_radius; // +0x90
    int m_numSides; // +0x94
    int m_numHeightSegments; // +0x98
};

struct hkVector4f
{
    __m128 m_quad; // +0x0
};

struct Object3
{
    __m128 m_quad; // +0x0
};


extern __m128 g_vectorfConstants_29_m128_f32_0;
extern __m128 g_vectorfConstants_30_m128_f32_0;
extern __m128 g_vectorfConstants_31_m128_f32_0;
extern unsigned char hkDisplayGeometry_vftable[];
extern unsigned char hkDisplayCylinder_vftable[];

hkDisplayCylinder* hkDisplayCylinder_ctor(hkDisplayCylinder* apThis, const hkVector4f& top, Object3* bottom, float radius, int numSides, int numHeightSegments)
{
    apThis->m_memSizeAndRefCount = 0xffff0001;
    apThis->m_geometry = 0;
    apThis->m_type = HK_DISPLAY_CYLINDER;
    (&apThis->m0)[0] = hkDisplayGeometry_vftable;
    apThis->m_transform_m_rotation_m_col0 = g_vectorfConstants_29_m128_f32_0;
    apThis->m_transform_m_rotation_m_col1 = g_vectorfConstants_30_m128_f32_0;
    apThis->m_transform_m_rotation_m_col2 = g_vectorfConstants_31_m128_f32_0;
    apThis->m_transform_m_translation = _mm_setzero_ps();
    (&apThis->m0)[0] = hkDisplayCylinder_vftable;
    apThis->m_numSides = numSides;
    apThis->m_numHeightSegments = numHeightSegments;
    apThis->m_top = (&top.m_quad)[0];
    __m128 value2 = (&bottom->m_quad)[0];
    apThis->m_radius = radius;
    apThis->m_bottom = value2;
    return apThis;
}
}   // namespace ns_hkDisplayCylinder_ctor

// @f4 0x141aabd90  Havok/common/visualize/shape/hkDisplayCylinder.cpp:33
namespace ns_hkDisplayCylinder_buildGeometry {
struct Object;
struct hkMemoryAllocator;
struct hkGeometry;
struct hkDisplayCylinder;

struct Object
{
    uint8_t pad0[0x58];
    hkMemoryAllocator* m58; // +0x58
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual hkGeometry* blockAlloc(int);
};

struct hkGeometry
{
    void* m0; // +0x0
    unsigned int m_memSizeAndRefCount; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    int m_vertices_m_size; // +0x18
    unsigned int m_vertices_m_capacityAndFlags; // +0x1c
    void* m_triangles_m_data; // +0x20
    int m_triangles_m_size; // +0x28
    unsigned int m_triangles_m_capacityAndFlags; // +0x2c
};

struct hkDisplayCylinder
{
    uint8_t pad0[0x10];
    void* m_geometry; // +0x10
    uint8_t pad18[0x58];
    unsigned char m70; // +0x70
    uint8_t pad71[0xf];
    unsigned char m80; // +0x80
    uint8_t pad81[0xf];
    float m_radius; // +0x90
    int m_numSides; // +0x94
    int m_numHeightSegments; // +0x98
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkGeometry_vftable[];
void hkGeometryUtils_createCylinderGeometry(void*, void*, float, int, int, hkGeometry*);
extern "C" __declspec(dllimport) Object* __stdcall TlsGetValue(int);

void hkDisplayCylinder_buildGeometry(hkDisplayCylinder* apArg1)
{
    Object* result = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    hkGeometry* result2 = result->m58->blockAlloc(0x30);
    hkGeometry* value3;
    if (result2 != 0)
    {
        result2->m_memSizeAndRefCount = 0xffff0001;
        result2->m0 = hkGeometry_vftable;
        (&result2->m_vertices_m_capacityAndFlags)[0] = 0x80000000;
        (&result2->m10)[0] = 0;
        result2->m_vertices_m_size = 0;
        result2->m_triangles_m_data = 0;
        result2->m_triangles_m_size = 0;
        (&result2->m_triangles_m_capacityAndFlags)[0] = 0x80000000;
        value3 = result2;
    }
    else
    {
        value3 = 0;
    }
    int numSides = apArg1->m_numSides;
    float radius = apArg1->m_radius;
    apArg1->m_geometry = value3;
    hkGeometryUtils_createCylinderGeometry(&apArg1->m70, &apArg1->m80, radius, numSides, apArg1->m_numHeightSegments, value3);
}
}   // namespace ns_hkDisplayCylinder_buildGeometry

// @f4 0x141aabe30  Havok/common/visualize/shape/hkDisplayCylinder.cpp:39
// Empty stub: returns immediately without touching any state.
void hkDisplayCylinder_getWireframeGeometry() {
}

// @f4 0x141aabe40
void hkDisplayGeometry_dtor();

void hkDisplayCylinder_dtor(void)
{
    hkDisplayGeometry_dtor();
    return;
}

// @f4 0x141aabe50  Havok/common/visualize/shape/hkDisplayCylinder.h:17
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkDisplayCylinder_operator_delete(GameObject* object, uint64_t nbytes)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->blockFree(object, (unsigned int)nbytes);
}

// @f4 0x141aabea0
namespace ns_hkDisplayCylinder_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkDisplayGeometry_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void blockFree(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkDisplayGeometry_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xa0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->blockFree(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkDisplayCylinder_scalar_deleting_dtor
