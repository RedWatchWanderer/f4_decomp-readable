// Functions of Havok/common/base/container/hkContainerAllocators in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141505020
namespace ns_hkContainerHeapAllocator_Allocator_getAllocatedSize {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkContainerHeapAllocator_Allocator_getAllocatedSize(uint64_t argument1,uint64_t argument2,uint32_t argument3)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x48)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument2), (uint64_t)(argument3));
  return;
}
}   // namespace ns_hkContainerHeapAllocator_Allocator_getAllocatedSize

// @f4 0x141505060
namespace ns_hkContainerDebugAllocator_Allocator_blockAlloc {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkContainerDebugAllocator_Allocator_blockAlloc(uint64_t argument1,uint32_t argument2)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x60) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x60)), (uint64_t)(argument2));
  return;
}
}   // namespace ns_hkContainerDebugAllocator_Allocator_blockAlloc

// @f4 0x141505090
namespace ns_hkContainerDebugAllocator_Allocator_blockFree {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkContainerDebugAllocator_Allocator_blockFree(uint64_t argument1,uint64_t argument2,uint32_t argument3)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x60) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x60)), (uint64_t)(argument2), (uint64_t)(argument3));
  return;
}
}   // namespace ns_hkContainerDebugAllocator_Allocator_blockFree

// @f4 0x1415050d0
namespace ns_hkContainerDebugAllocator_Allocator_bufAlloc {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkContainerDebugAllocator_Allocator_bufAlloc(uint64_t argument1,uint64_t argument2)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x60) + 0x18)))((uint64_t)(*(int64_t **)(value1 + 0x60)), (uint64_t)(argument2));
  return;
}
}   // namespace ns_hkContainerDebugAllocator_Allocator_bufAlloc

// @f4 0x141505100
namespace ns_hkContainerDebugAllocator_Allocator_bufFree {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkContainerDebugAllocator_Allocator_bufFree(uint64_t argument1,uint64_t argument2,uint32_t argument3)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x60) + 0x20)))((uint64_t)(*(int64_t **)(value1 + 0x60)), (uint64_t)(argument2), (uint64_t)(argument3));
  return;
}
}   // namespace ns_hkContainerDebugAllocator_Allocator_bufFree

// @f4 0x141505140
namespace ns_hkContainerDebugAllocator_Allocator_bufRealloc {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x60];
    Object2* m60; // +0x60
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5(void*, int, void*);
};

extern int hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) Object* __stdcall TlsGetValue(int, void*, int, void*);

void hkContainerDebugAllocator_Allocator_bufRealloc(void* apArg1, void* apArg2, int apArg3, void* apArg4)
{
    ((TlsGetValue(hkMemoryRouter_s_memoryRouter, apArg2, apArg3, apArg4))->m60)->vf5(apArg2, apArg3, apArg4);
}
}   // namespace ns_hkContainerDebugAllocator_Allocator_bufRealloc

// @f4 0x141505190
namespace ns_hkContainerDebugAllocator_Allocator_getMemoryStatistics {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkContainerDebugAllocator_Allocator_getMemoryStatistics(uint64_t argument1,uint64_t argument2)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x60) + 0x40)))((uint64_t)(*(int64_t **)(value1 + 0x60)), (uint64_t)(argument2));
  return;
}
}   // namespace ns_hkContainerDebugAllocator_Allocator_getMemoryStatistics

// @f4 0x1415051c0
namespace ns_hkContainerDebugAllocator_Allocator_getAllocatedSize {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkContainerDebugAllocator_Allocator_getAllocatedSize(uint64_t argument1,uint64_t argument2,uint32_t argument3)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x60) + 0x48)))((uint64_t)(*(int64_t **)(value1 + 0x60)), (uint64_t)(argument2), (uint64_t)(argument3));
  return;
}
}   // namespace ns_hkContainerDebugAllocator_Allocator_getAllocatedSize

// @f4 0x141505280
namespace ns_hkContainerDebugAllocator_Allocator_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkContainerDebugAllocator_Allocator_operator_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return;
}
}   // namespace ns_hkContainerDebugAllocator_Allocator_operator_delete

// @f4 0x1415052c0
namespace ns_hkContainerHeapAllocator_Allocator_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkContainerHeapAllocator_Allocator_operator_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return;
}
}   // namespace ns_hkContainerHeapAllocator_Allocator_operator_delete

// @f4 0x141505300
namespace ns_hkContainerTempAllocator_Allocator_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkContainerTempAllocator_Allocator_operator_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return;
}
}   // namespace ns_hkContainerTempAllocator_Allocator_operator_delete

// @f4 0x141505350
namespace ns_hkContainerDebugAllocator_Allocator_scalar_deleting_dtor {
extern uint32_t hkMemoryRouter_s_memoryRouter;

void hkMemoryAllocator_dtor();

struct Reporter {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10(void* object, uint32_t size) = 0;
};

struct ThreadData {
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
    Reporter* reporter;
};

void* hkContainerDebugAllocator_Allocator_scalar_deleting_dtor(void* object, uint32_t flags)
{
    hkMemoryAllocator_dtor();
    if ((flags & 1) != 0 && object != 0) {
        ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        data->reporter->unk10(object, 8);
    }
    return object;
}
}   // namespace ns_hkContainerDebugAllocator_Allocator_scalar_deleting_dtor

// @f4 0x1415053a0
namespace ns_hkContainerHeapAllocator_Allocator_scalar_deleting_dtor {
extern uint32_t hkMemoryRouter_s_memoryRouter;

void hkMemoryAllocator_dtor();

struct Reporter {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10(void* object, uint32_t size) = 0;
};

struct ThreadData {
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
    Reporter* reporter;
};

void* hkContainerHeapAllocator_Allocator_scalar_deleting_dtor(void* object, uint32_t flags)
{
    hkMemoryAllocator_dtor();
    if ((flags & 1) != 0 && object != 0) {
        ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        data->reporter->unk10(object, 8);
    }
    return object;
}
}   // namespace ns_hkContainerHeapAllocator_Allocator_scalar_deleting_dtor

// @f4 0x1415053f0
namespace ns_hkContainerTempAllocator_Allocator_scalar_deleting_dtor {
extern uint32_t hkMemoryRouter_s_memoryRouter;

void hkMemoryAllocator_dtor();

struct Reporter {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10(void* object, uint32_t size) = 0;
};

struct ThreadData {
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
    Reporter* reporter;
};

void* hkContainerTempAllocator_Allocator_scalar_deleting_dtor(void* object, uint32_t flags)
{
    hkMemoryAllocator_dtor();
    if ((flags & 1) != 0 && object != 0) {
        ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        data->reporter->unk10(object, 8);
    }
    return object;
}
}   // namespace ns_hkContainerTempAllocator_Allocator_scalar_deleting_dtor

// @f4 0x141505440
namespace ns_hkMemoryAllocator_scalar_deleting_dtor {
void hkMemoryAllocator_dtor(void*);

void* hkMemoryAllocator_scalar_deleting_dtor(void* apArg1)
{
    hkMemoryAllocator_dtor(apArg1);
    return apArg1;
}
}   // namespace ns_hkMemoryAllocator_scalar_deleting_dtor

// @f4 0x141505470
namespace ns_hkMemoryAllocator_getExtendedInterface {
int hkMemoryAllocator_getExtendedInterface()
{
    return 0;
}
}   // namespace ns_hkMemoryAllocator_getExtendedInterface

// @f4 0x141505480
namespace ns_hkMemoryAllocator_resetPeakMemoryStatistics {
// src: PC_PDB_2019 (hkMemoryAllocator), 8 bytes
class hkMemoryAllocator {
public:
    virtual void resetPeakMemoryStatistics();
};

// src: PC_PDB_2019 0x141505480
void hkMemoryAllocator::resetPeakMemoryStatistics()
{
}
}   // namespace ns_hkMemoryAllocator_resetPeakMemoryStatistics

// @f4 0x141505490
namespace ns_hkMemoryRouter_temp {
// src: PC_PDB_2019 0x141505490
class hkMemoryAllocator;
class hkMemoryRouter {
public:
    class hkMemoryAllocator & temp();
};

class hkMemoryAllocator & hkMemoryRouter::temp()
{
    return **reinterpret_cast<class hkMemoryAllocator* const*>(reinterpret_cast<const char*>(this) + 0x50);
}
}   // namespace ns_hkMemoryRouter_temp

// @f4 0x142adfe60
namespace ns_init_hkContainerDebugAllocator_s_alloc {
void atexit_atonexit(void (*)());
void atexit_hkContainerDebugAllocator_s_alloc();

void init_hkContainerDebugAllocator_s_alloc()
{
    atexit_atonexit(atexit_hkContainerDebugAllocator_s_alloc);
}
}   // namespace ns_init_hkContainerDebugAllocator_s_alloc

// @f4 0x142adfe70
namespace ns_init_hkContainerHeapAllocator_s_alloc {
void atexit_atonexit(void (*)());
void atexit_hkContainerHeapAllocator_s_alloc();

void init_hkContainerHeapAllocator_s_alloc()
{
    atexit_atonexit(atexit_hkContainerHeapAllocator_s_alloc);
}
}   // namespace ns_init_hkContainerHeapAllocator_s_alloc

// @f4 0x142adfe80
namespace ns_init_hkContainerTempAllocator_s_alloc {
void atexit_atonexit(void (*)());
void atexit_hkContainerTempAllocator_s_alloc();

void init_hkContainerTempAllocator_s_alloc()
{
    atexit_atonexit(atexit_hkContainerTempAllocator_s_alloc);
}
}   // namespace ns_init_hkContainerTempAllocator_s_alloc
