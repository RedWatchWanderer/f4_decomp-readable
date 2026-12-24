// Functions of Havok/physics/physics/dynamics/simulation/multithreaded/hknpMultithreadedSimulation in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <cstdint>

// @f4 0x14177a1f0
namespace ns_hknpMultithreadedSimulation_collideStage3 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
};

struct Object2
{
    const char* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    const char* m10; // +0x10
    unsigned char m18; // +0x18
};

struct Object3
{
    Object5* m0; // +0x0
    uint8_t pad8[0x270];
    void* m278; // +0x278
};

struct Object4
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x104];
    unsigned char m110; // +0x110
    uint8_t pad111[0x17];
    void* m128; // +0x128
    int m130; // +0x130
    int m134; // +0x134
    void* m138; // +0x138
    int m140; // +0x140
    int m144; // +0x144
    uint8_t pad148[0x8];
    void* m150; // +0x150
};

struct Object5
{
    uint8_t pad0[0x1f0];
    Object6* m1f0; // +0x1f0
    uint8_t pad1f8[0x498];
    unsigned char m690; // +0x690
};

struct Object6
{
    uint8_t pad0[0x400];
    unsigned char m400; // +0x400
    uint8_t pad401[0xff];
    unsigned char m500; // +0x500
    uint8_t pad501[0x4ff];
    unsigned char ma00; // +0xa00
    uint8_t pada01[0x7];
    int ma08; // +0xa08
    uint8_t pada0c[0xf4];
    unsigned char mb00; // +0xb00
};

struct Object7
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*, int);
};


extern int hkMonitorStream_m_instance;
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void* hknpThreadSafetyCheck_acquireReadAccess(void*);
void* hknpThreadSafetyCheck_releaseReadAccess(void*);
void* hkBlockStreamBase_Stream_reset(void*, void*);
void* hkBlockStreamBase_Stream_append(void*, void*, void*);
void* hknpMultithreadedSimulation_processNarrowPhaseResults(void*, void*, void*, void*);
void* hknpMultithreadedSimulation_process2ndRoundNarrowPhaseResults(void*, void*, void*, void*);
void* hknpConstraintAtomSolverSetup_ConstraintStates_clearAndDeallocate(void*);
extern "C" __declspec(dllimport) Object* __stdcall TlsGetValue(int);

void* hknpMultithreadedSimulation_collideStage3(Object4* apArg1, Object3* apArg2, void* apArg3)
{
    Object* result = (Object*)TlsGetValue(hkMonitorStream_m_instance);
    if ((void*)result->m8 < (void*)result->m18)
    {
        Object2* value2 = result->m8;
        result->m8->m0 = "LtPostCollide";
        value2->m10 = "StCopyCacheStreams";
        value2->m8 = (int)__rdtsc();
        result->m8 = (Object2*)&value2->m18;
    }
    Object5* value3 = apArg2->m0;
    Object6* value4 = apArg2->m0->m1f0;
    hknpMultithreadedSimulation_processNarrowPhaseResults(apArg1, apArg3, apArg2->m0->m1f0, apArg1->m150);
    hknpMultithreadedSimulation_process2ndRoundNarrowPhaseResults(apArg1, apArg3, value4, apArg1->m150);
    hknpThreadSafetyCheck_acquireReadAccess(&value3->m690);
    hknpThreadSafetyCheck_releaseReadAccess(&value3->m690);
    if (value4->ma08 != 0)
    {
        hkBlockStreamBase_Stream_append(&value4->m400, apArg2->m278, &value4->ma00);
        hkBlockStreamBase_Stream_append(&value4->m500, apArg2->m278, &value4->mb00);
        hkBlockStreamBase_Stream_reset(&value4->ma00, apArg2->m278);
        hkBlockStreamBase_Stream_reset(&value4->mb00, apArg2->m278);
    }
    hknpConstraintAtomSolverSetup_ConstraintStates_clearAndDeallocate(&apArg1->m110);
    int value14 = apArg1->m134;
    apArg1->m130 = 0;
    if (value14 >= 0)
    {
        ((Object7*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m128, ((value14 & 0x3fffffff) + (value14 & 0x3fffffff) * 2) * 4);
    }
    apArg1->m128 = 0;
    apArg1->m134 = 0x80000000;
    int value16 = (&apArg1->m144)[0];
    apArg1->m140 = 0;
    if (value16 >= 0)
    {
        ((Object7*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m138, ((value16 & 0x3fffffff) + (value16 & 0x3fffffff) * 2) * 4);
    }
    apArg1->m138 = 0;
    apArg1->m144 = 0x80000000;
    apArg1->m8 = 3;
    if ((void*)result->m8 < (void*)result->m18)
    {
        Object2* value18 = result->m8;
        result->m8->m0 = "lt";
        value18->m8 = (int)__rdtsc();
        result->m8 = (Object2*)&value18->m10;
    }
    return apArg1->m150;
}
}   // namespace ns_hknpMultithreadedSimulation_collideStage3

// @f4 0x14177af40
namespace ns_hknpMultithreadedSimulation_solveStage1 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
    uint8_t pad20[0x38];
    Object3* m58; // +0x58
};

struct Object2
{
    const char* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1(int);
};

struct Object4
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x184];
    void* m190; // +0x190
};


extern int hkMemoryRouter_s_memoryRouter;
extern int hkMonitorStream_m_instance;
void* hknpSolverTask_ctor(void*, void*, void*);
extern "C" __declspec(dllimport) Object* __stdcall TlsGetValue(int);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void hknpMultithreadedSimulation_solveStage1(Object4* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    Object* result = (Object*)TlsGetValue(hkMonitorStream_m_instance);
    if ((void*)result->m8 < (void*)result->m18)
    {
        Object2* value2 = result->m8;
        result->m8->m0 = "TtPreSolve";
        value2->m8 = (int)__rdtsc();
        result->m8 = (Object2*)&value2->m10;
    }
    Object* result2 = (Object*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* result3 = result2->m58->vf1(0xc0);
    void* value7;
    if (result3 != 0)
    {
        void* result4 = hknpSolverTask_ctor(result3, apArg3, apArg4);
        value7 = result4;
    }
    else
    {
        value7 = 0;
    }
    if (apArg1->m190 != 0 && (void*)apArg1->m190 != (void*)value7)
    {
        HkRemoveReference(apArg1->m190);
    }
    apArg1->m190 = value7;
    apArg1->m8 = 4;
    if ((void*)result->m8 < (void*)result->m18)
    {
        Object2* value8 = result->m8;
        result->m8->m0 = "Et";
        value8->m8 = (int)__rdtsc();
        result->m8 = (Object2*)&value8->m10;
    }
}
}   // namespace ns_hknpMultithreadedSimulation_solveStage1

// @f4 0x14177bab0
namespace ns_hknpMultithreadedSimulation_checkConsistencyOfCollisionCaches {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x1f0];
    Object2* m1f0; // +0x1f0
};

struct Object2
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
    uint8_t pad101[0xff];
    unsigned char m200; // +0x200
    uint8_t pad201[0xff];
    unsigned char m300; // +0x300
    uint8_t pad301[0xff];
    unsigned char m400; // +0x400
    uint8_t pad401[0xff];
    unsigned char m500; // +0x500
    uint8_t pad501[0x70f];
    unsigned char mc10; // +0xc10
    uint8_t padc11[0xf];
    unsigned char mc20; // +0xc20
};

void hknpSimulation_checkConsistencyOfCacheGrids(Object*, int, void*, void*, void*, __int64, unsigned char);
void hknpSimulation_checkConsistencyOfCacheStream(Object*, int, void*, void*, unsigned char);

class hknpMultithreadedSimulation
{
public:
    static void checkConsistencyOfCollisionCaches(Object* world, int checkFlags, unsigned char allowNewGridsToBeInvalid);
};

// src: PC_PDB_2019 0x14177bab0
void hknpMultithreadedSimulation::checkConsistencyOfCollisionCaches(Object* world, int checkFlags, unsigned char allowNewGridsToBeInvalid)
{
    hknpSimulation_checkConsistencyOfCacheGrids(world, checkFlags, world->m1f0, &world->m1f0->m100, &world->m1f0->mc10, 0, 0);
    hknpSimulation_checkConsistencyOfCacheStream(world, checkFlags, &world->m1f0->m400, &world->m1f0->m500, 0);
    if (allowNewGridsToBeInvalid != 0)
    {
        hknpSimulation_checkConsistencyOfCacheStream(world, checkFlags, &world->m1f0->m200, &world->m1f0->m300, 1);
        return;
    }
    hknpSimulation_checkConsistencyOfCacheGrids(world, checkFlags, &world->m1f0->m200, &world->m1f0->m300, &world->m1f0->mc20, 0, 1);
}
}   // namespace ns_hknpMultithreadedSimulation_checkConsistencyOfCollisionCaches

// @f4 0x14177bcc0
namespace ns_hkArrayUtil_destruct_hknpNarrowPhaseTask_ThreadOutput {
namespace hkTrait { template <int N> struct TraitBool {}; }

struct hknpNarrowPhaseTask
{
    struct ThreadOutput
    {
        ~ThreadOutput();
        char data[0x710];
    };
};

class hkArrayUtil
{
public:
    template <typename T>
    static void destruct(T* t, int n, hkTrait::TraitBool<0>);
};

// src: PC_PDB_2019 0x14177bcc0
template <typename T>
void hkArrayUtil::destruct(T* t, int n, hkTrait::TraitBool<0>)
{
    for (int i = n - 1; i >= 0; i--)
        t[i].~T();
}

template void hkArrayUtil::destruct<hknpNarrowPhaseTask::ThreadOutput>(hknpNarrowPhaseTask::ThreadOutput*, int, hkTrait::TraitBool<0>);
}   // namespace ns_hkArrayUtil_destruct_hknpNarrowPhaseTask_ThreadOutput

// @f4 0x14177bd00
namespace ns_hkAllocateStack_hkBlockStreamBase_Range {
// src: PC_PDB_2019 0x14159bb20 (twin 0x14177bd00)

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

void* hkAllocateStack_hkBlockStreamBase_Range(int n, const char*) {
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
}   // namespace ns_hkAllocateStack_hkBlockStreamBase_Range

// @f4 0x14177bd50
namespace ns_hkAllocateStack_hknpCsContactJacRange {
// src: PC_PDB_2019 0x14159bb20 (twin 0x14177bd50)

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

void* hkAllocateStack_hknpCsContactJacRange(int n, const char*) {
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
}   // namespace ns_hkAllocateStack_hknpCsContactJacRange

// @f4 0x14177bda0
namespace ns_hkDeallocateStack_hkBlockStreamBase_Range {
// src: PC_PDB_2019 0x14159bc10 (twin 0x14177bda0)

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

void hkDeallocateStack_hkBlockStreamBase_Range(void* ptr, int n) {
    int sz = (n * 8 + 0x7f) & ~0x7f;
    StackAlloc* s = reinterpret_cast<StackAlloc*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->maxSize && (static_cast<char*>(ptr) + aligned) == s->cur && s->base != ptr) {
        s->cur = static_cast<char*>(ptr);
        return;
    }
    hkLifoAllocator_slowBlockFree(s, ptr, aligned);
}
}   // namespace ns_hkDeallocateStack_hkBlockStreamBase_Range

// @f4 0x14177be10
namespace ns_hkDeallocateStack_hknpCsContactJacRange {
// src: PC_PDB_2019 0x14159bc10 (twin 0x14177be10)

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

void hkDeallocateStack_hknpCsContactJacRange(void* ptr, int n) {
    int sz = (n * 8 + 0x7f) & ~0x7f;
    StackAlloc* s = reinterpret_cast<StackAlloc*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->maxSize && (static_cast<char*>(ptr) + aligned) == s->cur && s->base != ptr) {
        s->cur = static_cast<char*>(ptr);
        return;
    }
    hkLifoAllocator_slowBlockFree(s, ptr, aligned);
}
}   // namespace ns_hkDeallocateStack_hknpCsContactJacRange

// @f4 0x14177c0a0
namespace ns_hkLocalArray_hknpCsContactJacRange_ctor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

template <class T>
class hkLocalArray;

class hknpCsContactJacRange;

class hkLifoAllocator
{

public:
    void* unk00;
    void* unk08;
    int m_slabSize;
    char* m_cur;
    char* m_end;

    void* fastBlockAlloc(int numBytes)
    {
        char* memory = m_cur;
        char* next = memory + numBytes;
        if (numBytes > m_slabSize || next > m_end)
            return allocateFromNewSlab(numBytes);
        m_cur = next;
        return memory;
    }

protected:
    void* allocateFromNewSlab(int numBytes);
};

template <class T>
inline T* hkAllocateStack(int n)
{
    hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    return static_cast<T*>(lifo->fastBlockAlloc((n * static_cast<int>(sizeof(T)) + 127) & ~127));
}

class hkContainerHeapAllocator
{
};

template <class T, class Allocator>
class hkArray
{
public:
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
    hkLocalArray(int capacity);

    T* m_localMemory;
    int m_initialCapacity;
};

// src: PC_PDB_2019 0x14177c0a0
template <>
hkLocalArray<const hknpCsContactJacRange*>::hkLocalArray(int capacity) : m_initialCapacity(capacity)
{
    m_data = capacity ? hkAllocateStack<const hknpCsContactJacRange*>(capacity) : 0;
    m_localMemory = m_data;
    m_capacityAndFlags = capacity | 0x80000000;
}
}   // namespace ns_hkLocalArray_hknpCsContactJacRange_ctor

// @f4 0x14177c260
namespace ns_hkTimeFunctionHelper_ctor {
extern uint32_t hkMonitorStream_m_instance;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hkTimeFunctionHelper_ctor(uint64_t *argument1)
{
  uint64_t value1;

  value1 = (uint64_t)TlsGetValue((uint32_t)(hkMonitorStream_m_instance));
  *argument1 = value1;
  return argument1;
}
}   // namespace ns_hkTimeFunctionHelper_ctor

// @f4 0x14177c340
namespace ns_hkArray_hkBlockStreamBase_Range_hkContainerHeapAllocator_dtor_hknpMultithreadedSimulation {
// src: PC_PDB_2019 0x140060630 (twin 0x14177c340)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkBlockStreamBase_Range_hkContainerHeapAllocator_dtor_hknpMultithreadedSimulation

// @f4 0x14177c3a0
namespace ns_hkArray_hknpCsContactJacRange_hkContainerHeapAllocator_dtor_hknpMultithreadedSimulation {
// src: PC_PDB_2019 0x140060630 (twin 0x14177c3a0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hknpCsContactJacRange_hkContainerHeapAllocator_dtor_hknpMultithreadedSimulation

// @f4 0x14177c400
namespace ns_hkArray_dtor_hknpMultithreadedSimulation {
// src: PC_PDB_2019 0x1400653a0 (twin 0x14177c400)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f[3];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_dtor_hknpMultithreadedSimulation

// @f4 0x14177c460
namespace ns_hkArray_dtor_hknpMultithreadedSimulation_2 {
// src: PC_PDB_2019 0x140060630 (twin 0x14177c460)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_dtor_hknpMultithreadedSimulation_2

// @f4 0x14177c4c0
namespace ns_hkArray_dtor_hknpMultithreadedSimulation_3 {
// src: PC_PDB_2019 0x140060630 (twin 0x14177c4c0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_dtor_hknpMultithreadedSimulation_3

// @f4 0x14177c520
namespace ns_hkArray_hknpNarrowPhaseTask_NewPairSubTask_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x14177c520)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[16];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hknpNarrowPhaseTask_NewPairSubTask_hkContainerHeapAllocator_dtor

// @f4 0x14177c580
namespace ns_hkArray_hknpNarrowPhaseTask_ThreadOutput_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x14177c580
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

namespace hknpNarrowPhaseTask
{
	class ThreadOutput
	{
	public:
		~ThreadOutput();

		char m_pad[1808];
	};
}

template <typename T, typename A>
class hkArrayOut
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayOut();
};

// src: PC_PDB_2019 0x14177c580
template <typename T, typename A>
hkArrayOut<T, A>::~hkArrayOut()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArrayOut<hknpNarrowPhaseTask::ThreadOutput, hkContainerHeapAllocator>::~hkArrayOut();
}   // namespace ns_hkArray_hknpNarrowPhaseTask_ThreadOutput_hkContainerHeapAllocator_dtor

// @f4 0x14177c680
namespace ns_hkBlockStream_unsigned_char_dtor {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
    int m28; // +0x28
    int m2c; // +0x2c
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

void hkBlockStream_unsigned_char_dtor(Object* apArg1)
{
    int value = apArg1->m2c;
    apArg1->m28 = 0;
    if (value >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m20, (value & 0x3fffffff) * 8);
        apArg1->m20 = 0;
        apArg1->m2c = 0x80000000;
        return;
    }
    apArg1->m20 = 0;
    apArg1->m2c = 0x80000000;
}
}   // namespace ns_hkBlockStream_unsigned_char_dtor

// @f4 0x14177c870
namespace ns_hkRefPtr_hknpBuildConstraintJacobiansTask_dtor {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr {
    hkReferencedObject* m_pntr;
    ~hkRefPtr();
};

hkRefPtr::~hkRefPtr() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace ns_hkRefPtr_hknpBuildConstraintJacobiansTask_dtor

// @f4 0x14177c8d0
namespace ns_hkRefPtr_hknpNarrowPhaseTask_dtor {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr {
    hkReferencedObject* m_pntr;
    ~hkRefPtr();
};

hkRefPtr::~hkRefPtr() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace ns_hkRefPtr_hknpNarrowPhaseTask_dtor

// @f4 0x14177c930
namespace ns_hkRefPtr_hknpPrepare2ndRoundNarrowPhaseTask_dtor {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr {
    hkReferencedObject* m_pntr;
    ~hkRefPtr();
};

hkRefPtr::~hkRefPtr() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace ns_hkRefPtr_hknpPrepare2ndRoundNarrowPhaseTask_dtor

// @f4 0x14177c990
namespace ns_hkRefPtr_hknpPrepareConstraintsTask_dtor {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr {
    hkReferencedObject* m_pntr;
    ~hkRefPtr();
};

hkRefPtr::~hkRefPtr() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace ns_hkRefPtr_hknpPrepareConstraintsTask_dtor

// @f4 0x14177c9f0
namespace ns_hkRefPtr_hknpPrepareNarrowPhaseTask_dtor {
class hknpPrepareNarrowPhaseTask {
public:
    virtual void Slot0() {}
    virtual void Slot1() {}
    virtual void Slot2() {}
    // Called when the last reference is dropped.
    virtual void OnLastRelease() {}

    union {
        long refCountAndFlags;
        struct {
            uint16_t refCount;
            uint16_t flags;
        };
    };
};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;

    ~hkRefPtr();
};

// src: PC_PDB_2019 0x14177c9f0
template <typename T>
hkRefPtr<T>::~hkRefPtr()
{
    T* obj = m_pntr;
    if (obj && obj->flags != 0) {
        long expected;
        long desired;
        do {
            expected = obj->refCountAndFlags;
            desired = static_cast<long>(
                (static_cast<uint32_t>(expected) & 0xffff0000u) |
                (static_cast<uint32_t>(expected - 1) & 0xffffu));
        } while (_InterlockedCompareExchange(&obj->refCountAndFlags, desired, expected) != expected);
        if ((desired & 0xffff) == 0) {
            obj->OnLastRelease();
        }
    }
    m_pntr = nullptr;
}

template class hkRefPtr<hknpPrepareNarrowPhaseTask>;
}   // namespace ns_hkRefPtr_hknpPrepareNarrowPhaseTask_dtor

// @f4 0x14177ca50
namespace ns_hkRefPtr_hknpSolverTask_dtor {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void v1();
    virtual void v2();
    virtual void deleteThisReferencedObject() const;   // 18
    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long lOld, lNew;
            do {
                lOld = m_refCountWord;
                lNew = (((lOld - 1) ^ lOld) & 0xffff) ^ lOld;
            } while (_InterlockedCompareExchange(&m_refCountWord, lNew, lOld) != lOld);
            if (static_cast<uint16_t>(lNew) == 0)
                deleteThisReferencedObject();
        }
    }
    union {
        mutable volatile long m_refCountWord;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

template <class T>
class hkRefPtr {
public:
    ~hkRefPtr();
    T* m_pntr;
};

class hknpSolverTask : public hkReferencedObject {};

// src: PC_PDB_2019 0x14177ca50
template <>
hkRefPtr<hknpSolverTask>::~hkRefPtr() {
    if (m_pntr)
        m_pntr->removeReference();
    m_pntr = 0;
}
}   // namespace ns_hkRefPtr_hknpSolverTask_dtor

// @f4 0x14177cab0
namespace ns_hknpConstraintAtomSolverSetup_ConstraintGroups_dtor {
// src: PC_PDB_2019 0x1400653a0 (twin 0x14177cab0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f[3];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hknpConstraintAtomSolverSetup_ConstraintGroups_dtor

// @f4 0x14177cb10
namespace ns_hknpConstraintAtomSolverSetup_ConstraintStates_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x14177cb10)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hknpConstraintAtomSolverSetup_ConstraintStates_dtor
