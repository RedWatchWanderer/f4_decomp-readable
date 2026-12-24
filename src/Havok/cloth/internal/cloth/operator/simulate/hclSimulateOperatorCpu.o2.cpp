// Functions of Havok/cloth/internal/cloth/operator/simulate/hclSimulateOperatorCpu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <emmintrin.h>

// @f4 0x141ebcdc0
namespace ns_hclSimulateOperator_ctor_void {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    int m18; // +0x18
    uint8_t pad1c[0x4];
    int m20; // +0x20
    int m24; // +0x24
    int m28; // +0x28
    uint8_t pad2c[0x4];
    void* m30; // +0x30
    int m38; // +0x38
    unsigned int m3c; // +0x3c
    unsigned char m40; // +0x40
};

extern unsigned char hclOperator_vftable[];
extern unsigned char hclSimulateOperator_vftable[];
void hkStringPtr_ctor_char(void*, int);
void hkStringPtr_operator_assign_char(void*, const char*);

void* hclSimulateOperator_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = hclOperator_vftable;
    hkStringPtr_ctor_char(&apArg1->m10, 0);
    apArg1->m18 = 1;
    apArg1->m24 = 1;
    (&apArg1->m28)[0] = 2;
    apArg1->m0 = hclSimulateOperator_vftable;
    apArg1->m20 = 0;
    apArg1->m30 = 0;
    apArg1->m38 = 0;
    (&apArg1->m3c)[0] = 0x80000000;
    apArg1->m40 = 0;
    hkStringPtr_operator_assign_char(&apArg1->m10, "Simulate");
    return apArg1;
}
}   // namespace ns_hclSimulateOperator_ctor_void

// @f4 0x141ec0000
namespace ns_hkAllocate_hclCollidable {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread's memory router

void* hkMemoryRouter_easyAlloc(void* allocator, int size);

// Allocates `count` 0x90-byte blocks from the current thread's allocator (hkMemoryRouter_easyAlloc).
void* hkAllocate_hclCollidable(int count)
{
    char* router = static_cast<char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    return hkMemoryRouter_easyAlloc(*reinterpret_cast<void**>(router + 0x58), count * 0x90);
}
}   // namespace ns_hkAllocate_hclCollidable

// @f4 0x141ec0030
namespace ns_hkAllocateStack_hclSimulateOperator_ParticleInterpolation {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkLifoAllocator_allocateFromNewSlab(void* stack, int bytes);

struct hkLifoAllocator {
    uint64_t unk00[2];
    int32_t m_maxAllocSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkMemoryRouter {
    hkLifoAllocator m_stack;
};

struct Elem { uint64_t d[4]; };

Elem* hkAllocateStack_hclSimulateOperator_ParticleInterpolation(int numElems) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int bytes = ((numElems * (int)sizeof(Elem)) + 0x7f) & ~0x7f;
    uint8_t* cur = r->m_stack.m_cur;
    uint8_t* next = cur + bytes;
    if (bytes <= r->m_stack.m_maxAllocSize && next <= r->m_stack.m_end) {
        r->m_stack.m_cur = next;
        return (Elem*)cur;
    }
    return (Elem*)hkLifoAllocator_allocateFromNewSlab(&r->m_stack, bytes);
}
}   // namespace ns_hkAllocateStack_hclSimulateOperator_ParticleInterpolation

// @f4 0x141ec0080
namespace ns_hkDeallocateStack_hclSimulateOperator_ParticleInterpolation {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// The TLS slot holding this thread's scrap heap.  src: reasoned name
extern unsigned long hkMemoryRouter_s_memoryRouter;

// A per-thread bump allocator: blocks grow up from base; top is the next free byte.  src: reasoned name
struct ScrapHeap {
    char pad0[0x10];
    int limit;
    char pad14[0x4];
    char* top;
    char pad20[0x8];
    char* base;
};

void hkLifoAllocator_slowBlockFree(ScrapHeap* heap, void* block, int size);

// An entry of 0x20 bytes.  src: reasoned name
struct Entry20 {
    char data[0x20];
};

// Frees a block of count entries: pops it off the scrap heap when it is the last block, else hands it back.
void hkDeallocateStack_hclSimulateOperator_ParticleInterpolation(Entry20* block, int count)
{
    int size = (count * (int)sizeof(Entry20) + 0x7f) & ~0x7f;
    ScrapHeap* heap = (ScrapHeap*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int aligned = (size + 0xf) & ~0xf;
    if (size <= heap->limit && (char*)block + aligned == heap->top && heap->base != (char*)block)
        heap->top = (char*)block;
    else
        hkLifoAllocator_slowBlockFree(heap, block, aligned);
}
}   // namespace ns_hkDeallocateStack_hclSimulateOperator_ParticleInterpolation

// @f4 0x141ec0100
namespace ns_hkLocalBuffer_hclSimulateOperator_ParticleInterpolation_ctor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void hkLifoAllocator_slowBlockFree(void* block, int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            hkLifoAllocator_slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

inline hkLifoAllocator& hkStackAllocator()
{
    return *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
T* hkAllocateStack(int numElements, const char* what);

template <class T>
inline T* hkAllocateStackInline(int numElements)
{
    hkLifoAllocator& allocator = hkStackAllocator();
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// Frees numElements Ts taken from the thread's Havok stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
inline void hkDeallocateStackInline(T* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    hkStackAllocator().blockFree(elements, numBytes);
}

// src: RTTI (class key)
class hclSimulateOperator {
public:
    // class key unknown (no RTTI)
    struct ParticleInterpolation {
        uint8_t data[0x20];  // src: reasoned (the size the code uses)
    };
};

// A block of Ts on the thread's Havok stack for the lifetime of the object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalBuffer {
public:
    hkLocalBuffer(int numElements, const char* what);
    ~hkLocalBuffer();

    T* m_p;
    int m_size;
};

template <>
hkLocalBuffer<hclSimulateOperator::ParticleInterpolation>::hkLocalBuffer(int numElements, const char* what)
{
    m_p = hkAllocateStackInline<hclSimulateOperator::ParticleInterpolation>(numElements);
    m_size = numElements;
}
}   // namespace ns_hkLocalBuffer_hclSimulateOperator_ParticleInterpolation_ctor

// @f4 0x141ec0170
namespace ns_hkLocalBuffer_hclSimulateOperator_ParticleInterpolation_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void hkLifoAllocator_slowBlockFree(void* block, int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            hkLifoAllocator_slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

inline hkLifoAllocator& hkStackAllocator()
{
    return *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
T* hkAllocateStack(int numElements, const char* what);

template <class T>
inline T* hkAllocateStackInline(int numElements)
{
    hkLifoAllocator& allocator = hkStackAllocator();
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// Frees numElements Ts taken from the thread's Havok stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
inline void hkDeallocateStackInline(T* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    hkStackAllocator().blockFree(elements, numBytes);
}

// src: RTTI (class key)
class hclSimulateOperator {
public:
    // class key unknown (no RTTI)
    struct ParticleInterpolation {
        uint8_t data[0x20];  // src: reasoned (the size the code uses)
    };
};

// A block of Ts on the thread's Havok stack for the lifetime of the object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalBuffer {
public:
    hkLocalBuffer(int numElements, const char* what);
    ~hkLocalBuffer();

    T* m_p;
    int m_size;
};

template <>
hkLocalBuffer<hclSimulateOperator::ParticleInterpolation>::~hkLocalBuffer()
{
    hkDeallocateStackInline(m_p, m_size);
}
}   // namespace ns_hkLocalBuffer_hclSimulateOperator_ParticleInterpolation_dtor

// @f4 0x141ec0250
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hclCollidable_stepForward {
// hclCollidable_stepForward: 390 bytes.
// Real name (PC_PDB_2019): hclCollidable::_stepForward
// Declaration: void hclCollidable::_stepForward(float step)
// Decorated: ?_stepForward@hclCollidable@@QEAAXM@Z
// Locals: rotation, dq
// Original source file: Havok/Cloth/Internal/Cloth/Operator/Simulate/hclSimulateOperatorCpu.cpp
// Tag it: // src: PC_PDB_2019 0x141ec0250   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x141ec0250` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`

#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

// src: PC_PDB_2019 0x141ec0250

class hclShape;

class hclCollidable : public hkReferencedObject
{
public:
    void _stepForward(float step);

    hkStringPtr m_name;                 // 10
    hkTransformf m_transform;           // 20
    hkVector4f m_linearVelocity;        // 60
    hkVector4f m_angularVelocity;       // 70
    hkBool m_pinchDetectionEnabled;     // 80
    char m_pinchDetectionPriority;      // 81
    float m_pinchDetectionRadius;       // 84
    const hclShape* m_shape;            // 88
};

void hclCollidable::_stepForward(float step)
{
    m_transform.getTranslation().addMul(hkSimdFloat32(step), m_linearVelocity);

    hkQuaternionf rotation;
    rotation.set(m_transform.getRotation());

    // small-angle approximation of the half-angle rotation
    hkQuaternionf dq;
    dq.m_vec.setMul(hkSimdFloat32(step * 0.5f), m_angularVelocity);
    const float x = dq.m_vec.lengthSquared<3>().getReal() * 0.4052847f;
    const float x2 = x * x;
    dq.m_vec(3) = 1.0f - x * 0.822948f - x2 * 0.130529f - x * 0.044408f * x2;

    rotation.setMul(dq, rotation);
    rotation.m_vec.normalize<4, HK_ACC_23_BIT, HK_SQRT_IGNORE>();
    m_transform.getRotation().set(rotation);
}
}   // namespace ns_hclCollidable_stepForward
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141ec0430
namespace ns_getExpiryValueFromStr_hclSimulateOperatorCpu {
// Parses a "YYYY-MM-DD" date string (stopping at '.' or 10 characters) into a day count since 1970-01-01.
// src: PC_PDB_2019 0x141ec0430
__int64 getExpiryValueFromStr(const char* s)
{
    int date[3] = { 0, 0, 0 };
    int* cur = date;
    for (int64_t i = 0; i < 10; ++i)
    {
        if (s[i] == '.')
        {
            break;
        }
        if (s[i] == '-')
        {
            ++cur;
            ++i;
        }
        *cur = *cur * 10 + s[i] - '0';
    }

    date[0] -= 1970;
    int cumulative[12] = { 0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334 };
    int days = date[0] * 365 + date[0] / 400 - date[0] / 100 + date[0] / 4;
    return static_cast<__int64>(days) + cumulative[date[1] - 1] + (date[2] - 1);
}
}   // namespace ns_getExpiryValueFromStr_hclSimulateOperatorCpu
