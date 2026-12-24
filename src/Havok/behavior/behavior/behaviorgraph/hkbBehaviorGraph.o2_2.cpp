// Functions of Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraph in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <cstdint>
#include <windows.h>

// @f4 0x141743750
namespace ns_hkArrayUtil_destruct_hkRefVariant {
// hkArrayUtil_destruct_hkRefVariant: destroys a run of reference-counted object pointers from the last to the first, releasing each
// reference (the out-of-line copy of the SDK's hkArrayUtil::destruct for hkRefPtr elements).
// Written after the Havok 2014.1.0 SDK headers (hkArrayUtil, hkRefPtr, hkReferencedObject, hkBaseObject), whose
// HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkBaseObject.h
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;

class hkReferencedObject : public hkBaseObject
{
public:
    virtual const hkClass* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }

    void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            long* addr = reinterpret_cast<long*>(const_cast<uint32_t*>(&m_memSizeAndRefCount));
            uint32_t oldVal, newVal;
            do
            {
                oldVal = *addr;
                newVal = (oldVal & 0xFFFF0000) | (((oldVal & 0xFFFF) - 1) & 0xFFFF);
            } while (_InterlockedCompareExchange(addr, newVal, oldVal) != (long)oldVal);

            if ((newVal & 0xFFFF) == 0)
                deleteThisReferencedObject();
        }
    }

    uint32_t m_memSizeAndRefCount;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkRefPtr.h and .inl
template <class TYPE>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    TYPE* m_pntr;
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the class-type overload)
struct hkArrayUtil
{
    template <class T>
    static void hkArrayUtil_destruct_hkRefVariant(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            static_cast<T*>(t)[i].~T();
    }
};

template void hkArrayUtil::hkArrayUtil_destruct_hkRefVariant<hkRefPtr<hkReferencedObject> >(hkRefPtr<hkReferencedObject>* t, int n);
}   // namespace ns_hkArrayUtil_destruct_hkRefVariant

// @f4 0x141743800
namespace ns_hkAllocate_float {
// src: PC_PDB_2019 0x141743800

// The per-thread allocator index, the router and the allocator it hands out.
extern unsigned long hkMemoryRouter_s_memoryRouter;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkMemoryAllocator
{
};

class hkMemoryRouter
{
public:
    static void* easyAlloc(hkMemoryAllocator& allocator, int numBytes);
};

struct hkThreadLocalAllocator
{
    unsigned char m_unk000[0x58];      // 0x00
    hkMemoryAllocator* m_allocator;    // 0x58
};

template <typename T>
T* hkAllocate(int numberOfObjects, int alignment)
{
    hkThreadLocalAllocator* tls = (hkThreadLocalAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    return (T*)hkMemoryRouter::easyAlloc(*tls->m_allocator, numberOfObjects * (int)sizeof(T));
}

template float* hkAllocate<float>(int numberOfObjects, int alignment);
}   // namespace ns_hkAllocate_float

// @f4 0x141743830
namespace ns_hkAllocateStack_hkbNodeInfo {
// src: PC_PDB_2019 0x14159bb20 (twin 0x141743830)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct StackAlloc {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
};

extern "C" void* hkLifoAllocator_allocateFromNewSlab(StackAlloc* self, int size);

void* hkAllocateStack_hkbNodeInfo(int n, const char*) {
    StackAlloc* s = reinterpret_cast<StackAlloc*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int sz = (n * 8 + 0x7f) & ~0x7f;
    char* p = s->cur;
    char* next = p + sz;
    if (sz <= s->maxSize && next <= s->end) {
        s->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(s, sz);
}
}   // namespace ns_hkAllocateStack_hkbNodeInfo

// @f4 0x141743880
namespace ns_hkAllocateStack_hkbGeneratorOutput_hkbBehaviorGraph {
// src: PC_PDB_2019 0x14159bb20 (twin 0x141743880)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct StackAlloc {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
};

extern "C" void* hkLifoAllocator_allocateFromNewSlab(StackAlloc* self, int size);

void* hkAllocateStack_hkbGeneratorOutput_hkbBehaviorGraph(int n, const char*) {
    StackAlloc* s = reinterpret_cast<StackAlloc*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int sz = (n * 8 + 0x7f) & ~0x7f;
    char* p = s->cur;
    char* next = p + sz;
    if (sz <= s->maxSize && next <= s->end) {
        s->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(s, sz);
}
}   // namespace ns_hkAllocateStack_hkbGeneratorOutput_hkbBehaviorGraph

// @f4 0x1417438d0
namespace ns_hkAllocateStack_hkbNode {
// src: PC_PDB_2019 0x14159bb20 (twin 0x1417438d0)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct StackAlloc {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
};

extern "C" void* hkLifoAllocator_allocateFromNewSlab(StackAlloc* self, int size);

void* hkAllocateStack_hkbNode(int n, const char*) {
    StackAlloc* s = reinterpret_cast<StackAlloc*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int sz = (n * 8 + 0x7f) & ~0x7f;
    char* p = s->cur;
    char* next = p + sz;
    if (sz <= s->maxSize && next <= s->end) {
        s->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(s, sz);
}
}   // namespace ns_hkAllocateStack_hkbNode

// @f4 0x141743920
namespace ns_hkAllocateStack_hkbStateListener {
// src: PC_PDB_2019 0x14159bb20 (twin 0x141743920)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct StackAlloc {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
};

extern "C" void* hkLifoAllocator_allocateFromNewSlab(StackAlloc* self, int size);

void* hkAllocateStack_hkbStateListener(int n, const char*) {
    StackAlloc* s = reinterpret_cast<StackAlloc*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int sz = (n * 8 + 0x7f) & ~0x7f;
    char* p = s->cur;
    char* next = p + sz;
    if (sz <= s->maxSize && next <= s->end) {
        s->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(s, sz);
}
}   // namespace ns_hkAllocateStack_hkbStateListener

// @f4 0x141743970
namespace ns_hkAllocateStack_hkbGeneratorOutput_hkbBehaviorGraph_2 {
// src: PC_PDB_2019 0x14159bb20 (twin 0x141743970)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct StackAlloc {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
};

extern "C" void* hkLifoAllocator_allocateFromNewSlab(StackAlloc* self, int size);

void* hkAllocateStack_hkbGeneratorOutput_hkbBehaviorGraph_2(int n, const char*) {
    StackAlloc* s = reinterpret_cast<StackAlloc*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int sz = (n * 8 + 0x7f) & ~0x7f;
    char* p = s->cur;
    char* next = p + sz;
    if (sz <= s->maxSize && next <= s->end) {
        s->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(s, sz);
}
}   // namespace ns_hkAllocateStack_hkbGeneratorOutput_hkbBehaviorGraph_2

// @f4 0x1417439c0
namespace ns_hkAllocateStack_hkbGeneratorOutput_hkbBehaviorGraph_3 {
// Havok's per-thread LIFO (stack) allocator, the first member of the memory router.  src: reasoned
struct hkLifoAllocator {
    void* vtable;      // src: reasoned
    void* m_impl;      // src: reasoned
    int m_slabSize;    // src: reasoned
    char* m_cur;       // src: reasoned
    char* m_end;       // src: reasoned

    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);  // slowBlockAlloc  src: reasoned

    void* fastBlockAlloc(int numBytesIn) {
        int numBytes = (numBytesIn + 127) & ~127;
        void* result = m_cur;
        char* nextPtr = m_cur + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }
};

extern DWORD hkMemoryRouter_s_memoryRouter;  // TLS slot of the memory router  src: reasoned

void* hkAllocateStack_hkbGeneratorOutput_hkbBehaviorGraph_3(int count)
{
    hkLifoAllocator* stack = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    return stack->fastBlockAlloc(count * 16);
}
}   // namespace ns_hkAllocateStack_hkbGeneratorOutput_hkbBehaviorGraph_3

// @f4 0x141743a10
namespace ns_hkDeallocate_float {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkMemoryRouter_easyFree(uint64_t, uint64_t);

void hkDeallocate_float(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  hkMemoryRouter_easyFree((uint64_t)(*(uint64_t *)(value1 + 0x58)), (uint64_t)(argument1));
  return;
}
}   // namespace ns_hkDeallocate_float

// @f4 0x141743a40
namespace ns_hkDeallocateStack_hkbNodeInfo {
// src: PC_PDB_2019 0x14159bc10 (twin 0x141743a40)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct StackAlloc {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
    void* base;
};

extern "C" void hkLifoAllocator_slowBlockFree(StackAlloc* self, void* ptr, int size);

void hkDeallocateStack_hkbNodeInfo(void* ptr, int n) {
    int sz = (n * 8 + 0x7f) & ~0x7f;
    StackAlloc* s = reinterpret_cast<StackAlloc*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->maxSize && (static_cast<char*>(ptr) + aligned) == s->cur && s->base != ptr) {
        s->cur = static_cast<char*>(ptr);
        return;
    }
    hkLifoAllocator_slowBlockFree(s, ptr, aligned);
}
}   // namespace ns_hkDeallocateStack_hkbNodeInfo

// @f4 0x141743ab0
namespace ns_hkDeallocateStack_hkbGeneratorOutput_hkbBehaviorGraph {
// src: PC_PDB_2019 0x14159bc10 (twin 0x141743ab0)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct StackAlloc {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
    void* base;
};

extern "C" void hkLifoAllocator_slowBlockFree(StackAlloc* self, void* ptr, int size);

void hkDeallocateStack_hkbGeneratorOutput_hkbBehaviorGraph(void* ptr, int n) {
    int sz = (n * 8 + 0x7f) & ~0x7f;
    StackAlloc* s = reinterpret_cast<StackAlloc*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->maxSize && (static_cast<char*>(ptr) + aligned) == s->cur && s->base != ptr) {
        s->cur = static_cast<char*>(ptr);
        return;
    }
    hkLifoAllocator_slowBlockFree(s, ptr, aligned);
}
}   // namespace ns_hkDeallocateStack_hkbGeneratorOutput_hkbBehaviorGraph

// @f4 0x141743b20
namespace ns_hkDeallocateStack_hkbNode {
// src: PC_PDB_2019 0x14159bc10 (twin 0x141743b20)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct StackAlloc {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
    void* base;
};

extern "C" void hkLifoAllocator_slowBlockFree(StackAlloc* self, void* ptr, int size);

void hkDeallocateStack_hkbNode(void* ptr, int n) {
    int sz = (n * 8 + 0x7f) & ~0x7f;
    StackAlloc* s = reinterpret_cast<StackAlloc*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->maxSize && (static_cast<char*>(ptr) + aligned) == s->cur && s->base != ptr) {
        s->cur = static_cast<char*>(ptr);
        return;
    }
    hkLifoAllocator_slowBlockFree(s, ptr, aligned);
}
}   // namespace ns_hkDeallocateStack_hkbNode

// @f4 0x141743b90
namespace ns_hkDeallocateStack_hkbStateListener {
// src: PC_PDB_2019 0x14159bc10 (twin 0x141743b90)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct StackAlloc {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
    void* base;
};

extern "C" void hkLifoAllocator_slowBlockFree(StackAlloc* self, void* ptr, int size);

void hkDeallocateStack_hkbStateListener(void* ptr, int n) {
    int sz = (n * 8 + 0x7f) & ~0x7f;
    StackAlloc* s = reinterpret_cast<StackAlloc*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->maxSize && (static_cast<char*>(ptr) + aligned) == s->cur && s->base != ptr) {
        s->cur = static_cast<char*>(ptr);
        return;
    }
    hkLifoAllocator_slowBlockFree(s, ptr, aligned);
}
}   // namespace ns_hkDeallocateStack_hkbStateListener

// @f4 0x141743c00
namespace ns_hkDeallocateStack_hkbGeneratorOutput_hkbBehaviorGraph_2 {
// src: PC_PDB_2019 0x14159bc10 (twin 0x141743c00)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct StackAlloc {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
    void* base;
};

extern "C" void hkLifoAllocator_slowBlockFree(StackAlloc* self, void* ptr, int size);

void hkDeallocateStack_hkbGeneratorOutput_hkbBehaviorGraph_2(void* ptr, int n) {
    int sz = (n * 8 + 0x7f) & ~0x7f;
    StackAlloc* s = reinterpret_cast<StackAlloc*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->maxSize && (static_cast<char*>(ptr) + aligned) == s->cur && s->base != ptr) {
        s->cur = static_cast<char*>(ptr);
        return;
    }
    hkLifoAllocator_slowBlockFree(s, ptr, aligned);
}
}   // namespace ns_hkDeallocateStack_hkbGeneratorOutput_hkbBehaviorGraph_2

// @f4 0x141743c70
namespace ns_hkDeallocateStack_hkbGeneratorOutput_hkbBehaviorGraph_3 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;  // hkMemoryRouter::s_memoryRouter (the TLS slot)

void hkLifoAllocator_slowBlockFree(void* allocator, void* p, int numBytes);  // hkLifoAllocator::slowBlockFree

struct hkLifoAllocator {
    void* vtable;              // 00
    void* m_impl;              // 08
    int m_slabSize;            // 10
    char unk14[4];
    void* m_cur;               // 18
    void* m_end;               // 20
    void* m_firstNonLifoEnd;   // 28

    void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (char*)p + numBytes == m_cur && m_firstNonLifoEnd != p) {
            m_cur = p;
        } else {
            hkLifoAllocator_slowBlockFree(this, p, numBytes);
        }
    }
};

struct Element {
    char bytes[0x10];
};

// src: PC_PDB_2019 0x141743c70 (hkDeallocateStack<hkbGeneratorOutput>)
// Frees a stack (LIFO) allocation of n elements: pops it when it is the top block, otherwise the slow path.
void hkDeallocateStack_hkbGeneratorOutput_hkbBehaviorGraph_3(Element* ptr, int n)
{
    int numBytes = (n * (int)sizeof(Element) + 127) & ~127;
    ((hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter))->fastBlockFree(ptr, numBytes);
}
}   // namespace ns_hkDeallocateStack_hkbGeneratorOutput_hkbBehaviorGraph_3

// @f4 0x141743ce0
namespace ns_hkbBehaviorGraph_updateSyncOnActiveNodesImplementation_1 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;

struct Object
{
    uint8_t pad0[0xe0];
    Object2* me0;
};

struct Object2
{
    void* m0;
    int m8;
};

struct Object3
{
    uint8_t pad0[0x8];
    Object5* m8;
    void* m10;
    uint8_t pad18[0x24];
    int8_t m3c;
};

struct Object4
{
    void* m0;
    uint8_t pad8[0x8];
    void* m10;
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual unsigned char vf13(void*, void*);
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void* vf25(void*);
    uint8_t pad8[0x70];
    Object8* m78;
};

struct Object6
{
    uint8_t pad0[0x58];
    Object7* m58;
};

struct Object7
{
    virtual void vf0();
    virtual void* vf1(int);
};

struct Object8
{
    uint8_t pad0[0x80];
    void* m80;
    int m88;
    unsigned char m8c;
    uint8_t pad8d[0x13];
    unsigned int ma0;
    int ma4;
};

extern int hkMemoryRouter_s_memoryRouter;
extern void* (*imp_TlsGetValue)(int);
void hkStringPtr_ctor_void(void*);
void hkStringPtr_dtor(void*);
void* hkbGeneratorSyncInfo_ctor_void(void*);

void hkbBehaviorGraph_updateSyncOnActiveNodesImplementation_1(Object* apArg1, Object4* apArg2)
{
    __int64 errorString;
    hkStringPtr_ctor_void(&errorString);
    int count = apArg1->me0->m8;
    int index = 0;
    if (count > 0)
    {
        do
        {
            Object3* node = (Object3*)((void**)apArg1->me0->m0)[index];
            if (((uint8_t)(((uint32_t)node->m3c) >> 1) & 1) != 0)
            {
                Object5* clone = node->m8;
                if (clone->vf13(apArg2->m0, &errorString) != 0)
                {
                    apArg2->m10 = node->m10;
                    clone->vf25(apArg2);
                }
                else
                {
                    if (clone->m78 == 0)
                    {
                        Object6* tls = (Object6*)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
                        void* allocated = tls->m58->vf1(0xa8);
                        void* syncInfo = allocated;
                        if (allocated != 0)
                        {
                            syncInfo = hkbGeneratorSyncInfo_ctor_void(allocated);
                        }
                        else
                        {
                            syncInfo = 0;
                        }
                        clone->m78 = (Object8*)syncInfo;
                    }
                    Object8* syncInfo2 = clone->m78;
                    syncInfo2->m8c = 0;
                    syncInfo2->m80 = 0;
                    syncInfo2->m88 = 0x3f800000;
                    syncInfo2->ma4 = 0x3f800000;
                    syncInfo2->ma0 = 0xbf800000;
                }
            }
            index++;
        } while (index < count);
    }
    hkStringPtr_dtor(&errorString);
}
}   // namespace ns_hkbBehaviorGraph_updateSyncOnActiveNodesImplementation_1

// @f4 0x141743e10
namespace ns_hkbBehaviorGraph_updateSyncOnActiveNodesImplementation_0 {
uint8_t hkStringPtr_ctor_void(uint8_t *);
void hkStringPtr_dtor(uint8_t *);
inline bool bit_1(uint32_t f) { return (f >> 1) & 1; }

void hkbBehaviorGraph_updateSyncOnActiveNodesImplementation_0(uint8_t *self,uint8_t *a1)
{
    int v1;
    int64_t v2;
    int64_t *v3;
    int64_t v4;
    uint64_t home_8;

    hkStringPtr_ctor_void((uint8_t *)(&home_8));
    v1 = *(int *)(*(int64_t *)(self + 0xe0) + 8);
    for (v4 = 0; v4 < v1; v4 = v4 + 1) {
        v2 = *(int64_t *)(**(int64_t **)(self + 0xe0) + v4 * 8);
        if (bit_1((uint32_t)(int)*(char *)(v2 + 0x3c))) {
            v3 = *(int64_t **)(v2 + 8);
            *(uint64_t *)(a1 + 0x10) = *(uint64_t *)(v2 + 0x10);
            (*(void (**)(int64_t *, uint8_t *))(*v3 + 200))(v3,a1);
        }
    }
    hkStringPtr_dtor((uint8_t *)(&home_8));
    return;
}
}   // namespace ns_hkbBehaviorGraph_updateSyncOnActiveNodesImplementation_0
