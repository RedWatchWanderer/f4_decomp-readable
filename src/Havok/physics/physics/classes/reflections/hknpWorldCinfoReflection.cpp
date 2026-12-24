// Functions of Havok/physics/physics/classes/reflections/hknpWorldCinfoReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141e0a490
namespace ns_finishLoadedObjecthknpWorldCinfo {
void hknpWorldCinfo_ctor_hkFinishLoadedObjectFlag(void* object);

void finishLoadedObjecthknpWorldCinfo(void* object)
{
    if (object != 0)
        hknpWorldCinfo_ctor_hkFinishLoadedObjectFlag(object);
}
}   // namespace ns_finishLoadedObjecthknpWorldCinfo

// @f4 0x141e0a4b0
namespace ns_cleanupLoadedObjecthknpWorldCinfo {
void hknpWorldCinfo_dtor();

void cleanupLoadedObjecthknpWorldCinfo(void)
{
    hknpWorldCinfo_dtor();
    return;
}
}   // namespace ns_cleanupLoadedObjecthknpWorldCinfo

// @f4 0x141e0a4c0
namespace ns_hknpWorldCinfo_operator_delete {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern void* imp_TlsGetValue;

struct TaskContext
{
    uint8_t unk00[0x58];
    void* dispatcher;
};

struct TaskDispatcher
{
    virtual void unk00();
    virtual void unk08();
    virtual void submit(void* task, uint32_t flags) = 0;
};

void hknpWorldCinfo_operator_delete(void* task)
{
    if (task == 0)
        return;

    void* tls = ((void* (*)(uint32_t))imp_TlsGetValue)(hkMemoryRouter_s_memoryRouter);
    TaskContext* context = (TaskContext*)tls;
    TaskDispatcher* dispatcher = (TaskDispatcher*)context->dispatcher;
    dispatcher->submit(task, 0x100);
}
}   // namespace ns_hknpWorldCinfo_operator_delete

// @f4 0x141e0a500
namespace ns_hknpWorldCinfo_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpWorldCinfo_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target(void* self, uint32_t flags) {
    hknpWorldCinfo_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x100);
    }
    return self;
}
}   // namespace ns_hknpWorldCinfo_scalar_deleting_dtor
