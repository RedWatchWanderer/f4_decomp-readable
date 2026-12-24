// Functions of Havok/common/visualize/shape/hkDisplayTaperedCapsule in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141aac060
namespace ns_hkDisplayTaperedCapsule_getWireframeGeometry {
// Empty stub: returns immediately without touching any state.
void hkDisplayTaperedCapsule_getWireframeGeometry() {
}
}   // namespace ns_hkDisplayTaperedCapsule_getWireframeGeometry

// @f4 0x141aac070
namespace ns_hkDisplayTaperedCapsule_dtor {
void hkDisplayGeometry_dtor();

void hkDisplayTaperedCapsule_dtor(void)
{
    hkDisplayGeometry_dtor();
    return;
}
}   // namespace ns_hkDisplayTaperedCapsule_dtor

// @f4 0x141aac080
namespace ns_hkDisplayTaperedCapsule_operator_delete {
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

void hkDisplayTaperedCapsule_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkDisplayTaperedCapsule_operator_delete

// @f4 0x141aac0d0
namespace ns_hkDisplayTaperedCapsule_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0xa0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkDisplayTaperedCapsule_scalar_deleting_dtor
