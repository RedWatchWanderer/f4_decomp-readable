// Functions of Havok/common/base/memory/router/hkMemoryRouter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <intrin.h>
#include <limits.h>
#include <stdint.h>
#include <xmmintrin.h>
#include <windows.h>
#include <new>
#include "hkPlanarPrelude.h"

// @f4 0x1414ae8c0
namespace ns_hkMemoryRouter_replaceInstance {
extern unsigned long hkMemoryRouter_s_memoryRouter;

extern "C" __declspec(dllimport) int __stdcall TlsSetValue(unsigned long, void*);

int hkMemoryRouter_replaceInstance(void* object)
{
    return TlsSetValue(hkMemoryRouter_s_memoryRouter, object);
}
}   // namespace ns_hkMemoryRouter_replaceInstance

// @f4 0x1414ae8e0
namespace ns_hkMemoryRouter_ctor {
struct Object;

struct Object
{
	char pad00[0x50];
	unsigned __int64 u50;
	unsigned __int64 u58;
	unsigned __int64 u60;
	unsigned __int64 u68;
	char pad70[0x8];
	unsigned int u78;
};

void hkLifoAllocator_ctor(Object*, unsigned int);

Object* hkMemoryRouter_ctor(Object* apThis)
{
	hkLifoAllocator_ctor(apThis, 0x8000);
	apThis->u50 = 0;
	apThis->u58 = 0;
	apThis->u60 = 0;
	apThis->u68 = 0;
	apThis->u78 = 0;
	return apThis;
}
}   // namespace ns_hkMemoryRouter_ctor

// @f4 0x1414ae920
namespace ns_hkMemoryRouter_resetPeakMemoryStatistics {
struct Object;
class Type1_60;
class Type2_58;
class Type3_68;
class Type4_50;

struct Object
{
	char pad00[0x50];
	Type4_50* p50;
	Type2_58* p58;
	Type1_60* p60;
	Type3_68* p68;
};

class Type1_60
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
};

class Type2_58
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
};

class Type3_68
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
};

class Type4_50
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
};

void hkMemoryRouter_resetPeakMemoryStatistics(Object* apThis)
{
	apThis->p60->V10();
	apThis->p58->V10();
	apThis->p68->V10();
	apThis->p50->V10();
}
}   // namespace ns_hkMemoryRouter_resetPeakMemoryStatistics

// @f4 0x1414ae960
namespace ns_hkMemoryRouter_alignedAlloc {
struct Allocator
{
    virtual void unk00();
    virtual void* unk08(uint32_t size);
};

struct BlockHeader
{
    void* allocator;
    uint32_t totalSize;
    uint32_t offset;
};

void* hkMemoryRouter_alignedAlloc(Allocator* allocator, uint64_t count, int alignment)
{
    uint32_t totalSize = (uint32_t)(count + alignment);
    void* base = allocator->unk08(totalSize + 16);

    uint8_t* data = (uint8_t*)(((uint64_t)base + 16 + (uint64_t)(alignment - 1)) & ~(uint64_t)((int64_t)alignment - 1));
    BlockHeader* header = ((BlockHeader*)data) - 1;

    header->allocator = allocator;
    header->totalSize = totalSize;
    header->offset = (uint32_t)(data - (uint8_t*)base);

    return data;
}
}   // namespace ns_hkMemoryRouter_alignedAlloc

// @f4 0x1414ae9c0
namespace ns_hkMemoryRouter_alignedFree {
class Allocator
{
public:
    virtual void v0();
    virtual void v1();
    virtual void Free(void* block, uint32_t size);
};

// Header stored just before the user pointer.
struct BlockHeader
{
    void* reserved;     // 0x00
    uint32_t size;      // 0x08
    int32_t offset;     // 0x0C
};

void hkMemoryRouter_alignedFree(Allocator* allocator, char* block)
{
    if (block)
    {
        BlockHeader* header = (BlockHeader*)(block - sizeof(BlockHeader));
        uint32_t size = header->size;
        int32_t offset = header->offset;
        header->reserved = 0;
        allocator->Free(block - offset, size + sizeof(BlockHeader));
    }
}
}   // namespace ns_hkMemoryRouter_alignedFree

// @f4 0x1414ae9f0
namespace ns_hkMemoryRouter_easyAlloc {
class Object;
struct Result0;

class Object
{

public:
	virtual void V0();
	virtual Result0* V1(unsigned int);
};

struct Member10_Result0
{
	char data[0x8];
};

struct Result0
{
	Object* p0;
	unsigned int u8;
	char pad0c[0x4];
	Member10_Result0 k10;
};

void* hkMemoryRouter_easyAlloc(Object* apThis, unsigned int auiArg1)
{
	Result0* r0 = apThis->V1((unsigned int)auiArg1 + 0x10);
	r0->p0 = apThis;
	r0->u8 = (unsigned int)auiArg1;
	return &r0->k10;
}
}   // namespace ns_hkMemoryRouter_easyAlloc

// @f4 0x1414aea30
namespace ns_hkMemoryRouter_getEasyAllocSize {
__int64 hkMemoryRouter_getEasyAllocSize(int a, int *p)
{
    return p[-2];
}
}   // namespace ns_hkMemoryRouter_getEasyAllocSize

// @f4 0x1414aea40
namespace ns_hkMemoryRouter_getEasyAllocStartAddress {
// Returns the second argument shifted back by sixteen bytes.
void* hkMemoryRouter_getEasyAllocStartAddress(void* unused, void* p)
{
    return (char*)p - 16;
}
}   // namespace ns_hkMemoryRouter_getEasyAllocStartAddress

// @f4 0x1414aea50
namespace ns_hkMemoryRouter_easyFree {
struct hkMemoryAllocator {
    void* vtable;
};

struct hkMemoryRouter {
    static void easyFree(hkMemoryAllocator& b, void* p);
};

// src: PC_PDB_2019 0x1414aea50
void hkMemoryRouter::easyFree(hkMemoryAllocator& b, void* p) {
    if (!p) return;
    unsigned int n = *(unsigned int*)((char*)p - 8);
    void* q = (char*)p - 0x10;
    *(void**)q = 0;
    typedef void (*Fn)(hkMemoryAllocator*, void*, int);
    Fn f = (Fn)((void**)*(void**)(&b))[2];
    f(&b, q, (int)(n + 0x10));
}
}   // namespace ns_hkMemoryRouter_easyFree

// @f4 0x1414aea80
namespace ns_hkThreadLocalData_hkMemoryRouter_ctor {
uint32_t* hkThreadLocalData_hkMemoryRouter_ctor(uint32_t* index)
{
    *index = TlsAlloc();
    return index;
}
}   // namespace ns_hkThreadLocalData_hkMemoryRouter_ctor

// @f4 0x142adfaf0
namespace ns_init_hkMemoryRouter_s_memoryRouter {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern uint32_t atexit_hkMemoryRouter_s_memoryRouter;

void atexit_atonexit(uint32_t* key);

void init_hkMemoryRouter_s_memoryRouter()
{
    uint32_t key = TlsAlloc();
    hkMemoryRouter_s_memoryRouter = key;
    atexit_atonexit(&atexit_hkMemoryRouter_s_memoryRouter);
}
}   // namespace ns_init_hkMemoryRouter_s_memoryRouter

// @f4 0x142bfbfb0
namespace ns_atexit_hkMemoryRouter_s_memoryRouter {
struct RouterCleanup : hkMemoryRouter
{
    static void ReleaseSlot()
    {
        s_memoryRouter.~hkThreadLocalData();
    }
};

void atexit_hkMemoryRouter_s_memoryRouter()
{
    RouterCleanup::ReleaseSlot();
}
}   // namespace ns_atexit_hkMemoryRouter_s_memoryRouter
