// Functions of Havok/physics/physics/dynamics/simulation/multithreaded/hknpPrepareNarrowPhaseTask in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <new>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418f9630
namespace ns_hknpPrepareNarrowPhaseTask_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    void* m18; // +0x18
};

extern unsigned char hknpPrepareNarrowPhaseTask_vftable[];

Object* hknpPrepareNarrowPhaseTask_ctor(Object* apArg1, void* apArg2, void* apArg3)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m10 = apArg2;
    apArg1->m0 = hknpPrepareNarrowPhaseTask_vftable;
    apArg1->m18 = apArg3;
    return apArg1;
}
}   // namespace ns_hknpPrepareNarrowPhaseTask_ctor

// @f4 0x1418f9a60
namespace ns_hknpPrepareNarrowPhaseTask_getName {
void hkStringBuf_operator_assign_char(void*, const char*);

void hknpPrepareNarrowPhaseTask_getName(void* apArg1, void* apArg2)
{
    hkStringBuf_operator_assign_char(apArg2, "Prepare Narrow Phase 1");
}
}   // namespace ns_hknpPrepareNarrowPhaseTask_getName

// @f4 0x1418f9a70
namespace ns_hknpCollideTaskContext_ctor {
extern unsigned long hkThreadNumber_2, hkMonitorStream_m_instance;
extern "C" void* (__stdcall *imp_TlsGetValue)(unsigned long);

class hkMonitorStream
{
    struct TimerCommand {const char* command;unsigned int time0,time1;};
public:
    hkPadSpu<char*> m_start;
    hkPadSpu<char*> m_end;
    hkPadSpu<char*> m_capacity;
    hkPadSpu<char*> m_capacityMinus16;
    bool m_isBufferAllocatedOnTheHeap;
    bool memoryAvailable() const {return m_end.val()<m_capacityMinus16.val();}
    char* getEnd() const {return m_end.val();}
    void setEnd(char* end) {m_end=end;}
    void TimerBegin(const char* name)
    {
        {
            TimerCommand* timer=reinterpret_cast<TimerCommand*>(getEnd());
            timer->command=name;
            timer->time0=static_cast<unsigned int>(__rdtsc());
            setEnd(reinterpret_cast<char*>(timer+1));
        }
    }
};

struct hknpSolveTaskContext
{
    const int m_threadIndex;
    hkMonitorStream& m_monitorStream;
    hknpSolveTaskContext();
};

hknpSolveTaskContext::hknpSolveTaskContext()
    : m_threadIndex(static_cast<int>(reinterpret_cast<intptr_t>(imp_TlsGetValue(hkThreadNumber_2)))),
      m_monitorStream(*static_cast<hkMonitorStream*>(imp_TlsGetValue(hkMonitorStream_m_instance)))
{
    if(m_threadIndex>0) {
        if(m_monitorStream.memoryAvailable()) m_monitorStream.TimerBegin("TtPhysics");
        if(m_monitorStream.memoryAvailable()) m_monitorStream.TimerBegin("TtCollide");
    }
}
}   // namespace ns_hknpCollideTaskContext_ctor

// @f4 0x1418f9b90
namespace ns_hknpSolverData_operator_new {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hknpSolverData_operator_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x160));
  return;
}
}   // namespace ns_hknpSolverData_operator_new

// @f4 0x1418f9bc0
namespace ns_hknpPrepareNarrowPhaseTask_operator_delete {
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

void hknpPrepareNarrowPhaseTask_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hknpPrepareNarrowPhaseTask_operator_delete

// @f4 0x1418f9c10
namespace ns_hknpPrepareNarrowPhaseTask_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0x20 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpPrepareNarrowPhaseTask_scalar_deleting_dtor
