// Functions of Havok/common/base/container/hkContainerAllocators in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <windows.h>

// @f4 0x141504d20
namespace ns_hkContainerTempAllocator_Allocator_blockAlloc {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkContainerTempAllocator_Allocator_blockAlloc(uint64_t argument1,uint32_t argument2)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x50) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x50)), (uint64_t)(argument2));
  return;
}
}   // namespace ns_hkContainerTempAllocator_Allocator_blockAlloc

// @f4 0x141504d50
namespace ns_hkContainerTempAllocator_Allocator_blockFree {
extern "C" unsigned int hkMemoryRouter_s_memoryRouter;                                    // the TLS index
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// Havok's memory allocator interface.  src: reasoned
class hkMemoryAllocator
{
public:
    virtual void v0();
    virtual void v1();
    virtual void blockFree(void* p, int numBytes);                        // slot 2 (0x10)
    virtual void v3();
    virtual void bufFree(void* p, int numBytes);                          // slot 4 (0x20)
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual int getAllocatedSize(void const* obj, int numBytes) const;    // slot 9 (0x48)
};

// The per-thread Havok context.  src: reasoned
struct ThreadContext
{
    char m_pad000[0x50];
    hkMemoryAllocator* m_p0050;    // 0x50
};

// src: PC_PDB_2019 0x141504d50
extern "C" void hkContainerTempAllocator_Allocator_blockFree(void* pThis, void* p, int numBytes)
{
    ThreadContext* pContext = (ThreadContext*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    pContext->m_p0050->blockFree(p, numBytes);
}
}   // namespace ns_hkContainerTempAllocator_Allocator_blockFree

// @f4 0x141504d90
namespace ns_hkContainerTempAllocator_Allocator_bufAlloc {
extern uint32_t hkMemoryRouter_s_memoryRouter;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

// Thread-local holder: slot +0x50 points at the allocator reached through a
// four-entry virtual interface (the call uses vtable slot 3).
class ThreadHolder {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void* v03(int& reqNumBytesInOut);
};

class hkMemoryAllocator {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
};

namespace hkContainerTempAllocator {
class Allocator : public hkMemoryAllocator {
public:
    virtual void* bufAlloc(int& reqNumBytesInOut);
};
}

// src: PC_PDB_2019 0x141504d90
void* hkContainerTempAllocator::Allocator::bufAlloc(int& reqNumBytesInOut)
{
    void* block = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    ThreadHolder** holder = (ThreadHolder**)((char*)block + 0x50);
    return (*holder)->v03(reqNumBytesInOut);
}
}   // namespace ns_hkContainerTempAllocator_Allocator_bufAlloc

// @f4 0x141504dc0
namespace ns_hkContainerTempAllocator_Allocator_bufFree {
extern "C" unsigned int hkMemoryRouter_s_memoryRouter;                                    // the TLS index
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// Havok's memory allocator interface.  src: reasoned
class hkMemoryAllocator
{
public:
    virtual void v0();
    virtual void v1();
    virtual void blockFree(void* p, int numBytes);                        // slot 2 (0x10)
    virtual void v3();
    virtual void bufFree(void* p, int numBytes);                          // slot 4 (0x20)
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual int getAllocatedSize(void const* obj, int numBytes) const;    // slot 9 (0x48)
};

// The per-thread Havok context.  src: reasoned
struct ThreadContext
{
    char m_pad000[0x50];
    hkMemoryAllocator* m_p0050;    // 0x50
};

// src: PC_PDB_2019 0x141504dc0
extern "C" void hkContainerTempAllocator_Allocator_bufFree(void* pThis, void* p, int numBytes)
{
    ThreadContext* pContext = (ThreadContext*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    pContext->m_p0050->bufFree(p, numBytes);
}
}   // namespace ns_hkContainerTempAllocator_Allocator_bufFree

// @f4 0x141504e00
namespace ns_hkContainerTempAllocator_Allocator_bufRealloc {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ThreadContext
{
    uint8_t unk00[0x50];
    void* dispatcher;
};

struct DispatchVtbl
{
    uint8_t unk00[0x28];
    void* (*dispatch)(void* self, void* arg1, uint32_t arg2, void* arg3);
};

struct DispatchObject
{
    DispatchVtbl* vtbl;
};

void* hkContainerTempAllocator_Allocator_bufRealloc(void* arg1, void* arg2, uint32_t arg3, void* arg4)
{
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    ThreadContext* context = (ThreadContext*)tls;
    DispatchObject* object = (DispatchObject*)context->dispatcher;
    return object->vtbl->dispatch(object, arg2, arg3, arg4);
}
}   // namespace ns_hkContainerTempAllocator_Allocator_bufRealloc

// @f4 0x141504e50
namespace ns_hkContainerTempAllocator_Allocator_getMemoryStatistics {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkContainerTempAllocator_Allocator_getMemoryStatistics(uint64_t argument1,uint64_t argument2)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x50) + 0x40)))((uint64_t)(*(int64_t **)(value1 + 0x50)), (uint64_t)(argument2));
  return;
}
}   // namespace ns_hkContainerTempAllocator_Allocator_getMemoryStatistics

// @f4 0x141504e80
namespace ns_hkContainerTempAllocator_Allocator_getAllocatedSize {
extern "C" unsigned int hkMemoryRouter_s_memoryRouter;                                    // the TLS index
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// Havok's memory allocator interface.  src: reasoned
class hkMemoryAllocator
{
public:
    virtual void v0();
    virtual void v1();
    virtual void blockFree(void* p, int numBytes);                        // slot 2 (0x10)
    virtual void v3();
    virtual void bufFree(void* p, int numBytes);                          // slot 4 (0x20)
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual int getAllocatedSize(void const* obj, int numBytes) const;    // slot 9 (0x48)
};

// The per-thread Havok context.  src: reasoned
struct ThreadContext
{
    char m_pad000[0x50];
    hkMemoryAllocator* m_p0050;    // 0x50
};

// src: PC_PDB_2019 0x141504e80
extern "C" int hkContainerTempAllocator_Allocator_getAllocatedSize(void* pThis, void const* obj, int nbytes)
{
    ThreadContext* pContext = (ThreadContext*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    return pContext->m_p0050->getAllocatedSize(obj, nbytes);
}
}   // namespace ns_hkContainerTempAllocator_Allocator_getAllocatedSize

// @f4 0x141504ec0
namespace ns_hkContainerHeapAllocator_Allocator_blockAlloc {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkContainerHeapAllocator_Allocator_blockAlloc(uint64_t argument1,uint32_t argument2)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument2));
  return;
}
}   // namespace ns_hkContainerHeapAllocator_Allocator_blockAlloc

// @f4 0x141504ef0
namespace ns_hkContainerHeapAllocator_Allocator_blockFree {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkContainerHeapAllocator_Allocator_blockFree(uint64_t argument1,uint64_t argument2,uint32_t argument3)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument2), (uint64_t)(argument3));
  return;
}
}   // namespace ns_hkContainerHeapAllocator_Allocator_blockFree

// @f4 0x141504f30
namespace ns_hkContainerHeapAllocator_Allocator_bufAlloc {
extern uint32_t hkMemoryRouter_s_memoryRouter;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

// Thread-local holder: slot +0x58 points at the allocator reached through a
// four-entry virtual interface (the call uses vtable slot 3).
class ThreadHolder {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void* v03(int& reqNumBytesInOut);
};

class hkMemoryAllocator {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
};

namespace hkContainerHeapAllocator {
class Allocator : public hkMemoryAllocator {
public:
    virtual void* bufAlloc(int& reqNumBytesInOut);
};
}

// src: PC_PDB_2019 0x141504f30
void* hkContainerHeapAllocator::Allocator::bufAlloc(int& reqNumBytesInOut)
{
    void* block = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    ThreadHolder** holder = (ThreadHolder**)((char*)block + 0x58);
    return (*holder)->v03(reqNumBytesInOut);
}
}   // namespace ns_hkContainerHeapAllocator_Allocator_bufAlloc

// @f4 0x141504f60
namespace ns_hkContainerHeapAllocator_Allocator_bufFree {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkContainerHeapAllocator_Allocator_bufFree(uint64_t argument1,uint64_t argument2,uint32_t argument3)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x20)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument2), (uint64_t)(argument3));
  return;
}
}   // namespace ns_hkContainerHeapAllocator_Allocator_bufFree

// @f4 0x141504fa0
namespace ns_hkContainerHeapAllocator_Allocator_bufRealloc {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ThreadData
{
    uint8_t unk00[0x58];
    void* object;
};

struct ForwardVtbl
{
    uint8_t unk00[0x28];
    void* (*dispatch)(void* self, void* arg2, uint32_t arg3, void* arg4);
};

struct ForwardObject
{
    ForwardVtbl* vtbl;
};

void* hkContainerHeapAllocator_Allocator_bufRealloc(void* unused, void* arg2, uint32_t arg3, void* arg4)
{
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    ForwardObject* object = (ForwardObject*)((ThreadData*)tls)->object;
    return object->vtbl->dispatch(object, arg2, arg3, arg4);
}
}   // namespace ns_hkContainerHeapAllocator_Allocator_bufRealloc

// @f4 0x141504ff0
namespace ns_hkContainerHeapAllocator_Allocator_getMemoryStatistics {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkContainerHeapAllocator_Allocator_getMemoryStatistics(uint64_t argument1,uint64_t argument2)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x40)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument2));
  return;
}
}   // namespace ns_hkContainerHeapAllocator_Allocator_getMemoryStatistics
