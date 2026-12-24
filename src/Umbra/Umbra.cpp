// Functions of Umbra/Umbra in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdlib.h>
#include <stdint.h>
#include <emmintrin.h>
#include <string.h>
#include <float.h>
#include <stddef.h>
#include <intrin.h>
#include <cstring>
#include <math.h>

// @f4 0x1428a32a0
namespace ns_Umbra_Allocator_scalar_deleting_dtor {
void operator_delete_void(void *object);

extern void *Umbra_Allocator_vftable;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *Umbra_Allocator_scalar_deleting_dtor(UnkObject *object, unsigned char flags)
{
    object->vftable = &Umbra_Allocator_vftable;
    if (flags & 1)
        operator_delete_void(object);
    return object;
}
}   // namespace ns_Umbra_Allocator_scalar_deleting_dtor

// @f4 0x1428a32d0
namespace ns_Umbra_ImpTomeCollection_scalar_deleting_dtor {
void Umbra_RuntimeTomeGenerator_Result_clear(void* arg, unsigned char value);
extern "C" void operator_delete_void(void* ptr);
extern const void* const Umbra_Allocator_vftable[];

namespace Umbra
{

class AllocatorBase
{
public:
    ~AllocatorBase()
    {
        m_vtable = Umbra_Allocator_vftable;
    }

    const void* const* m_vtable;
};

class ForwardingAllocator : public AllocatorBase
{
public:
    void* m_parent;
};

class FixedBufferAllocator : public AllocatorBase
{
public:
    void* m_buffer;
    size_t m_size;
};

class RuntimeTomeGenerator
{
public:
    class Result
    {
    public:
        ~Result()
        {
            Umbra_RuntimeTomeGenerator_Result_clear(this, false);
        }

        static void Umbra_RuntimeTomeGenerator_Result_clear(Result* result, bool keepTome);

        void* m_data[4];
    };
};

class ImpTomeCollection
{
public:
    ~ImpTomeCollection();

private:
    ForwardingAllocator m_allocator;
    FixedBufferAllocator m_bufferAllocator;
    bool m_initialized;
    unsigned char m_pad29[7];
    bool m_ownsResult;
    RuntimeTomeGenerator::Result m_result;
};

// Umbra::ImpTomeCollection::~ImpTomeCollection
inline ImpTomeCollection::~ImpTomeCollection()
{
    ns_Umbra_ImpTomeCollection_scalar_deleting_dtor::Umbra_RuntimeTomeGenerator_Result_clear(&m_result, m_ownsResult);
    m_ownsResult = false;
}

}

// src: PC_PDB_2019 0x1428a32d0
Umbra::ImpTomeCollection* Umbra_ImpTomeCollection_scalar_deleting_dtor(Umbra::ImpTomeCollection* obj, int flags)
{
    obj->~ImpTomeCollection();
    if (flags & 1)
        operator_delete_void(obj);
    return obj;
}
}   // namespace ns_Umbra_ImpTomeCollection_scalar_deleting_dtor

// @f4 0x1428a3340
namespace ns_Umbra_InputStream_scalar_deleting_dtor {
extern void* Umbra_InputStream_vftable[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Umbra_InputStream_scalar_deleting_dtor(void** apThis, unsigned int auiFlags)
{
	*apThis = Umbra_InputStream_vftable;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace ns_Umbra_InputStream_scalar_deleting_dtor

// @f4 0x1428a3370
namespace ns_Umbra_MemInputStream_scalar_deleting_dtor {
extern void* Umbra_InputStream_vftable[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Umbra_MemInputStream_scalar_deleting_dtor(void** apThis, unsigned int auiFlags)
{
	*apThis = Umbra_InputStream_vftable;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace ns_Umbra_MemInputStream_scalar_deleting_dtor

// @f4 0x1428a33a0
namespace ns_Umbra_SingleBlockAllocator_scalar_deleting_dtor {
extern void* Umbra_Allocator_vftable[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Umbra_SingleBlockAllocator_scalar_deleting_dtor(void** apThis, unsigned int auiFlags)
{
	*apThis = Umbra_Allocator_vftable;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace ns_Umbra_SingleBlockAllocator_scalar_deleting_dtor

// @f4 0x1428a33d0
namespace ns_Umbra_UserCallbackAllocator_scalar_deleting_dtor {
extern void* Umbra_Allocator_vftable[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Umbra_UserCallbackAllocator_scalar_deleting_dtor(void** apThis, unsigned int auiFlags)
{
	*apThis = Umbra_Allocator_vftable;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace ns_Umbra_UserCallbackAllocator_scalar_deleting_dtor

// @f4 0x1428a3430
namespace ns_Umbra_allocTome {
struct Allocator;
struct AllocatorVTable {
    void* (*reserved)(Allocator*);
    void* (*allocate)(Allocator*, size_t, unsigned int);
};
struct Allocator {
    AllocatorVTable* vtable;
};

// Allocates size bytes plus a header, returns a 16-byte aligned pointer whose
// preceding word records the adjustment.
void* Umbra_allocTome(size_t size, Allocator* alloc)
{
    size_t total = size + 0x14;
    void* base;
    if (alloc)
        base = alloc->vtable->allocate(alloc, total, 0);
    else
        base = malloc(total);
    if (!base)
        return base;
    char* aligned = (char*)(((uintptr_t)base + 0x14) & ~(uintptr_t)0xF);
    *(unsigned int*)(aligned - 4) = (unsigned int)(aligned - (char*)base);
    return aligned;
}
}   // namespace ns_Umbra_allocTome

// @f4 0x1428a3670
namespace ns_Umbra_checkStatus {
uint32_t Umbra_ImpTome_computeCRC32();

int Umbra_checkStatus(const uint32_t* header, uint8_t checkHash)
{
    if (header == 0)
        return 1;

    uint32_t word = *header;
    if ((word & 0xFFFF0000) != 0xD6000000) {
        uint32_t swapped = ((word >> 8) & 0xFF) | ((word & 0xFF) << 8);
        return swapped == 0xD600 ? 5 : 2;
    }

    uint32_t low = word & 0xFFFF;
    if (low > 0x12)
        return 4;
    if (low < 0x12)
        return 3;
    if (((uintptr_t)header & 0xF) != 0)
        return 6;

    if (checkHash) {
        uint32_t stored = header[1];
        if (stored != 0xD15AB1ED) {
            if (Umbra_ImpTome_computeCRC32() != stored)
                return 2;
        }
    }
    return 0;
}
}   // namespace ns_Umbra_checkStatus

// @f4 0x1428a5a50
namespace ns_Umbra_allocThrowAligned_Umbra_StackAlloc {
struct LinearAllocator;

void* Umbra_StackAlloc_allocate(LinearAllocator* allocator, size_t size, void* context);

void* Umbra_allocThrowAligned_Umbra_StackAlloc(LinearAllocator* allocator, size_t size, uint32_t alignment, void* context)
{
    const uintptr_t boundary = alignment;
    void* allocation = Umbra_StackAlloc_allocate(allocator, size + sizeof(uint32_t) + boundary, context);
    if (!allocation)
        return allocation;

    const uintptr_t start = reinterpret_cast<uintptr_t>(allocation);
    const uintptr_t aligned = (start + (boundary + sizeof(uint32_t) - 1)) & ~(boundary - 1);
    uint32_t* header = reinterpret_cast<uint32_t*>(aligned) - 1;
    *header = static_cast<uint32_t>(aligned - start);
    return reinterpret_cast<void*>(aligned);
}
}   // namespace ns_Umbra_allocThrowAligned_Umbra_StackAlloc

// @f4 0x1428a5ac0
namespace ns_Umbra_callDestructor_Umbra_DepthFirstRegionFinder {
// src: Umbra member destructor and allocator symbols
namespace Umbra {
class ArrayMapper {
    char mappingState[0x38];
public:
    ~ArrayMapper();
};
class StackAlloc { public: void deallocate(void* block); };
struct QueryContext { void* services; StackAlloc allocator; };
struct QueryStorage {
    QueryContext* context;
    void* mappedData;
    ArrayMapper firstMapper, secondMapper;
    char queryState[0x138b8];
    char* allocation;
    ~QueryStorage();
};
QueryStorage::~QueryStorage() {
    if (allocation)
        context->allocator.deallocate(allocation - 16);
}
}
}   // namespace ns_Umbra_callDestructor_Umbra_DepthFirstRegionFinder

// @f4 0x1428a5b10
namespace ns_Umbra_callDestructor_Umbra_LineSegmentFinder {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

namespace Umbra
{
class StackAlloc
{
 public:
    void deallocate(void* memory);

 private:
    unsigned char m_data[0x28];
};

class ArrayMapper
{
 public:
    ~ArrayMapper();

 private:
    unsigned char m_data[0x38];
};

class QueryContext
{
 public:
    StackAlloc* getAllocator()
    {
        return &m_allocator;
    }

 private:
    void* m_state;
    StackAlloc m_allocator;
};

class LineSegmentFinder
{
 public:
    ~LineSegmentFinder();

 private:
    QueryContext* m_query;
    unsigned char m_pad8[0x1040 - 8];
    void* m_buffer;
    ArrayMapper m_mapperA;
    ArrayMapper m_mapperB;
    unsigned char m_pad10b8[0x10e0 - 0x10b8];
    ArrayMapper m_mapperC;
};

// src: PDB 1.10.155 0x1428a8a10 (Umbra::LineSegmentFinder::~LineSegmentFinder)
LineSegmentFinder::~LineSegmentFinder()
{
    m_query->getAllocator()->deallocate(m_buffer);
}
}
}   // namespace ns_Umbra_callDestructor_Umbra_LineSegmentFinder

// @f4 0x1428aa720
namespace ns_Umbra_calculateTaskRange {
namespace Umbra {

template <class T>
static inline const T& minRef(const T& a, const T& b)
{
    return a <= b ? a : b;
}

// Divides `itemCount` items across `taskCount` workers in chunks of `granularity`,
// writing the starting item index and item count for `taskIndex`.
// src: reasoned from Umbra callers (0x1428a6be0, 0x1428b2b90, 0x1428b3560, 0x1428b5920) and alphabetical link order between ReceiverMaskCuller::addAABB (0x1428aa260) and OcclusionBuffer::combine (0x1428abff0)
void calculateTaskRange(int taskIndex, int taskCount, int itemCount, int granularity, int* outStart, int* outCount)
{
    if (itemCount == 0 || taskCount == 0) {
        *outStart = 0;
        *outCount = 0;
        return;
    }

    int tail = itemCount % granularity;
    int alignedTotal = itemCount - tail;
    int rawPerTask = alignedTotal / taskCount;
    int rem = rawPerTask % granularity;
    int basePerTask = rem ? rawPerTask - rem : rawPerTask;
    int leftover = alignedTotal - basePerTask * taskCount;
    int extraTasks = leftover / granularity;

    *outStart = basePerTask * taskIndex;
    *outCount = basePerTask;
    *outStart += minRef(taskIndex, extraTasks) * granularity;
    if (taskIndex < extraTasks)
        *outCount += granularity;

    if (basePerTask == 0) {
        if (taskIndex == minRef(extraTasks, taskCount - 1))
            *outCount += tail;
    } else if (taskIndex == taskCount - 1) {
        *outCount += tail;
    }

    if (*outCount == 0)
        *outStart = 0;
}

}  // namespace Umbra
}   // namespace ns_Umbra_calculateTaskRange

// @f4 0x1428e3950
namespace ns_Umbra_SystemAllocator_scalar_deleting_dtor {
// src: PC_PDB_2019 0x1428e3950

void FreeDefaultAlignedAllocation(void* p);

namespace Umbra {

class Thread {
public:
    static void freeTls(int slot);
};

class Allocator {
public:
    virtual ~Allocator() {}

    static void operator delete(void* p)
    {
        FreeDefaultAlignedAllocation(p);
    }
};

class SystemAllocator : public Allocator {
public:
    int tlsSlot;

    virtual ~SystemAllocator()
    {
        Thread::freeTls(tlsSlot);
    }
};

}  // namespace Umbra

void* Umbra_SystemAllocator_scalar_deleting_dtor(Umbra::SystemAllocator* object, unsigned int flags)
{
    object->Umbra::SystemAllocator::~SystemAllocator();
    if (flags & 1)
    {
        FreeDefaultAlignedAllocation(object);
    }
    return object;
}
}   // namespace ns_Umbra_SystemAllocator_scalar_deleting_dtor

// @f4 0x1428e39d0
namespace ns_Umbra_getAllocator {
// src: REASONED -- lazy one-time setup of Umbra's system-allocator TLS slot.
extern const void* Umbra_getAllocator_data;
extern uint32_t Umbra_getAllocator_data_2;
extern uint32_t Umbra_getAllocator_data_3;
extern const void* const Umbra_SystemAllocator_vftable[];   // ??_7SystemAllocator@Umbra@@6B@
uint32_t Umbra_Thread_allocTls();

struct AllocatorState
{
    AllocatorState() {}
    ~AllocatorState();
};
struct AllocatorInit : AllocatorState
{
    int reserved;
    AllocatorInit()
    {
        Umbra_getAllocator_data = Umbra_SystemAllocator_vftable;
        Umbra_getAllocator_data_2 = Umbra_Thread_allocTls();
    }
};

const void* Umbra_getAllocator()
{
    const void* state = &Umbra_getAllocator_data;
    if (Umbra_getAllocator_data_3 == 0)
    {
        new ((void*)state) AllocatorInit;
        Umbra_getAllocator_data_3 = 1;
    }
    return state;
}
}   // namespace ns_Umbra_getAllocator

// @f4 0x1428e3be0
namespace ns_Umbra_fixedLerp {
extern float real_3f800000;
extern float real_37800080;

float Umbra_fixedLerp(int value, float scale, float factor)
{
    float result = real_3f800000;
    float converted = (float)value * real_37800080;
    result = (result - converted) * scale + converted * factor;
    return result;
}
}   // namespace ns_Umbra_fixedLerp

// @f4 0x1428e46a0
namespace ns_Umbra_allocThrow_Umbra_Allocator {
namespace Umbra
{
    class OutOfMemoryException
    {
    };
}

class Allocator
{
public:
    virtual void unknown000();
    virtual void* unknown008();
};

void* Umbra_allocThrow_Umbra_Allocator(Allocator* allocator)
{
    void* result = allocator->unknown008();
    if (result == nullptr)
        throw Umbra::OutOfMemoryException();
    return result;
}
}   // namespace ns_Umbra_allocThrow_Umbra_Allocator

// @f4 0x1428e46e0
namespace ns_Umbra_allocThrowAligned_Umbra_Allocator {
extern "C" void* Umbra_allocThrowAligned_Umbra_Allocator(void* self, uint64_t offset, uint32_t align, void* arg)
{
    void** vtable = *reinterpret_cast<void***>(self);
    void* result = reinterpret_cast<void*(*)(void*, uint64_t, void*)>(vtable[1])(self, offset + 4 + align, arg);
    if (result == nullptr) {
        return nullptr;
    }
    uint64_t aligned = (reinterpret_cast<uint64_t>(result) + align + 3) & ~(static_cast<uint64_t>(align) - 1);
    *reinterpret_cast<uint32_t*>(aligned - 4) = static_cast<uint32_t>(aligned - reinterpret_cast<uint64_t>(result));
    return reinterpret_cast<void*>(aligned);
}
}   // namespace ns_Umbra_allocThrowAligned_Umbra_Allocator

// @f4 0x1428f6040
namespace ns_Umbra_allocThrowAligned_Umbra_UserCallbackAllocator {
extern "C" void* Umbra_allocThrowAligned_Umbra_UserCallbackAllocator(void* self, uint64_t offset, uint32_t align, void* arg)
{
    void** vtable = *reinterpret_cast<void***>(self);
    void* result = reinterpret_cast<void*(*)(void*, uint64_t, void*)>(vtable[1])(self, offset + 4 + align, arg);
    if (result == nullptr) {
        return nullptr;
    }
    uint64_t aligned = (reinterpret_cast<uint64_t>(result) + align + 3) & ~(static_cast<uint64_t>(align) - 1);
    *reinterpret_cast<uint32_t*>(aligned - 4) = static_cast<uint32_t>(aligned - reinterpret_cast<uint64_t>(result));
    return reinterpret_cast<void*>(aligned);
}
}   // namespace ns_Umbra_allocThrowAligned_Umbra_UserCallbackAllocator

// @f4 0x1428f61c0
namespace ns_Umbra_RuntimeTomeGenerator_scalar_deleting_dtor {
void Umbra_RuntimeTomeGenerator_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* Umbra_RuntimeTomeGenerator_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Umbra_RuntimeTomeGenerator_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Umbra_RuntimeTomeGenerator_scalar_deleting_dtor

// @f4 0x1428f6c90
namespace ns_Umbra_MemOutputStream_scalar_deleting_dtor {
extern const unsigned char Umbra_OutputStream_vftable[];
extern const unsigned char Umbra_MemOutputStream_vftable[];

extern "C" void operator_delete_void(void*);

namespace Umbra
{
struct MemOutputStreamAllocator
{
    virtual void unused0() = 0;
    virtual void unused1() = 0;
    virtual void release(void* buffer) = 0;
};

struct MemOutputStream
{
    const unsigned char* vftable;
    MemOutputStreamAllocator* allocator;
    void* buffer;

    MemOutputStream* scalar_deleting_destructor(unsigned int flags);
};

// Umbra::MemOutputStream::`scalar_deleting_destructor'(uint)  // src: PDB 1.10.155
MemOutputStream* MemOutputStream::scalar_deleting_destructor(unsigned int flags)
{
    try {
        vftable = Umbra_MemOutputStream_vftable;
        if (buffer != nullptr) {
            allocator->release(buffer);
            __nop();
        }
        vftable = Umbra_OutputStream_vftable;
        if ((flags & 1) != 0)
            operator_delete_void(this);
        return this;
    } catch (...) {
        operator_delete_void(this);
        throw;
    }
}
}
}   // namespace ns_Umbra_MemOutputStream_scalar_deleting_dtor

// @f4 0x1428f6d00
namespace ns_Umbra_OutputStream_scalar_deleting_dtor {
void operator_delete_void(void *object);

extern void *Umbra_OutputStream_vftable;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *Umbra_OutputStream_scalar_deleting_dtor(UnkObject *object, unsigned char flags)
{
    object->vftable = &Umbra_OutputStream_vftable;
    if (flags & 1)
        operator_delete_void(object);
    return object;
}
}   // namespace ns_Umbra_OutputStream_scalar_deleting_dtor

// @f4 0x1428f76a0
namespace ns_Umbra_operator_mul_Umbra_Matrix2x2_Umbra_Matrix2x2 {
// src: reasoned name. Umbra 2x2 matrix product (neighbours are the Umbra Matrix4 helpers): returns b * a.

struct Matrix2
{
    float m[2][2];
};

Matrix2 MultiplyMatrix2(const Matrix2& a, const Matrix2& b)
{
    Matrix2 r = a;
    for (int j = 0; j < 2; j++) {
        float x = r.m[0][j];
        float y = r.m[1][j];
        r.m[0][j] = x * b.m[0][0] + y * b.m[0][1];
        r.m[1][j] = x * b.m[1][0] + y * b.m[1][1];
    }
    return r;
}
}   // namespace ns_Umbra_operator_mul_Umbra_Matrix2x2_Umbra_Matrix2x2

// @f4 0x1428f7750
namespace ns_Umbra_operator_mul_Umbra_Matrix3x3_Umbra_Matrix3x3 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
};

struct Object
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
};

void Umbra_Matrix3x3_operator_mul_assign(Object*, unsigned __int64);

Object* Umbra_operator_mul_Umbra_Matrix3x3_Umbra_Matrix3x3(Object* apThis, Arg1* apArg1, unsigned __int64 auiArg2)
{
	apThis->u0 = apArg1->u0;
	apThis->u4 = apArg1->u4;
	apThis->u8 = apArg1->u8;
	apThis->uc = apArg1->uc;
	apThis->u10 = apArg1->u10;
	apThis->u14 = apArg1->u14;
	apThis->u18 = apArg1->u18;
	apThis->u1c = apArg1->u1c;
	apThis->u20 = apArg1->u20;
	Umbra_Matrix3x3_operator_mul_assign(apThis, auiArg2);
	return apThis;
}
}   // namespace ns_Umbra_operator_mul_Umbra_Matrix3x3_Umbra_Matrix3x3

// @f4 0x1428f77a0
namespace ns_Umbra_operator_mul_Umbra_Matrix4x4_Umbra_Matrix4x4 {
struct Matrix4 { float m[4][4]; };

Matrix4& PremultiplyMatrix4(Matrix4& dst, const Matrix4& src);

Matrix4* Umbra_operator_mul_Umbra_Matrix4x4_Umbra_Matrix4x4(Matrix4* result, const Matrix4* a, const Matrix4* b)
{
    float* d = &result->m[0][0];
    const float* s = &a->m[0][0];
    for (int i = 0; i < 16; ++i)
        d[i] = s[i];
    PremultiplyMatrix4(*result, *b);
    return result;
}
}   // namespace ns_Umbra_operator_mul_Umbra_Matrix4x4_Umbra_Matrix4x4

// @f4 0x1428f7830
namespace ns_Umbra_operator_mul_Umbra_Matrix4x4_Umbra_Matrix4x3 {
namespace Umbra
{
class Matrix4x3;
class Matrix4x4;
void Umbra_Matrix4x4_operator_mul_assign_Umbra_Matrix4x3(Matrix4x4* m, const Matrix4x3& o);

class Matrix4x3
{
 public:
    float m[3][4];
};

class Matrix4x4
{
 public:
    Matrix4x4(const Matrix4x4& o)
    {
        for (int i = 0; i < 16; i++)
            (&m[0][0])[i] = (&o.m[0][0])[i];
    }

    Matrix4x4& operator*=(const Matrix4x3& o)
    {
        Umbra_Matrix4x4_operator_mul_assign_Umbra_Matrix4x3(this, o);
        return *this;
    }

    float m[4][4];
};

// src: PDB 1.10.155 0x1428f7830 (Umbra::operator*(const Matrix4x4&, const Matrix4x3&))
Matrix4x4 operator*(const Matrix4x4& a, const Matrix4x3& b)
{
    Matrix4x4 result(a);
    result *= b;
    return result;
}
}
}   // namespace ns_Umbra_operator_mul_Umbra_Matrix4x4_Umbra_Matrix4x3

// @f4 0x1428f78c0
namespace ns_Umbra_operator_mul_Umbra_Matrix4x3_Umbra_Matrix4x3 {
struct Object;
struct Object2;

struct Object
{
    float m0;
    float m4;
    float m8;
    float mc;
    float m10;
    float m14;
    float m18;
    float m1c;
    float m20;
    float m24;
    float m28;
    float m2c;
};

struct Object2
{
    float m0;
    float m4;
    float m8;
    float mc;
    float m10;
    float m14;
    float m18;
    float m1c;
    float m20;
    float m24;
    float m28;
    float m2c;
    void* m30;
    int m38;
    int m3c;
};

struct StackObj20
{
    float m0;
    float m4;
    float m8;
    float mc;
    float m10;
    float m14;
    float m18;
    float m1c;
    float m20;
    float m24;
    float m28;
    float m2c;
};

void Umbra_Matrix4x3_operator_mul_assign(void*, void*);

Object2 Umbra_operator_mul_Umbra_Matrix4x3_Umbra_Matrix4x3(Object* apArg1, void* apArg2)
{
    StackObj20 tmp;
    float value = apArg1->m4;
    tmp.m0 = apArg1->m0;
    float value2 = apArg1->m8;
    tmp.m4 = value;
    float value3 = apArg1->mc;
    tmp.m8 = value2;
    float value4 = apArg1->m10;
    tmp.mc = value3;
    float value5 = apArg1->m14;
    tmp.m10 = value4;
    float value6 = apArg1->m18;
    tmp.m14 = value5;
    float value7 = apArg1->m1c;
    tmp.m18 = value6;
    float value8 = apArg1->m20;
    tmp.m1c = value7;
    float value9 = apArg1->m24;
    tmp.m20 = value8;
    float value10 = apArg1->m28;
    tmp.m24 = value9;
    float value11 = apArg1->m2c;
    tmp.m28 = value10;
    tmp.m2c = value11;
    Umbra_Matrix4x3_operator_mul_assign(&tmp, apArg2);
    Object2 result;
    result.m0 = tmp.m0;
    result.m4 = tmp.m4;
    result.m8 = tmp.m8;
    result.mc = tmp.mc;
    result.m10 = tmp.m10;
    result.m14 = tmp.m14;
    result.m18 = tmp.m18;
    result.m1c = tmp.m1c;
    result.m20 = tmp.m20;
    result.m24 = tmp.m24;
    result.m28 = tmp.m28;
    result.m2c = tmp.m2c;
    (&result.m30)[0] = 0;
    result.m38 = 0;
    ((float*)(&result.m3c))[0] = 1.0f;
    return result;
}
}   // namespace ns_Umbra_operator_mul_Umbra_Matrix4x3_Umbra_Matrix4x3

// @f4 0x1428f79f0
namespace ns_Umbra_operator_mul_Umbra_Matrix4x3_Umbra_Matrix4x4 {
uint64_t Umbra_Matrix4x4_operator_mul_assign_Umbra_Matrix4x4(uint64_t, uint64_t);

uint64_t Umbra_operator_mul_Umbra_Matrix4x3_Umbra_Matrix4x4(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    *reinterpret_cast<uint32_t*>(arg1) = value1;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg2 + 0x4);
    *reinterpret_cast<uint32_t*>(arg1 + 0x4) = value3;
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = value5;
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arg2 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = value7;
    const uint32_t value9 = *reinterpret_cast<const uint32_t*>(arg2 + 0x10);
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = value9;
    const uint32_t value11 = *reinterpret_cast<const uint32_t*>(arg2 + 0x14);
    *reinterpret_cast<uint32_t*>(arg1 + 0x14) = value11;
    const uint32_t value13 = *reinterpret_cast<const uint32_t*>(arg2 + 0x18);
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = value13;
    const uint32_t value15 = *reinterpret_cast<const uint32_t*>(arg2 + 0x1c);
    *reinterpret_cast<uint32_t*>(arg1 + 0x1c) = value15;
    const uint32_t value17 = *reinterpret_cast<const uint32_t*>(arg2 + 0x20);
    *reinterpret_cast<uint32_t*>(arg1 + 0x20) = value17;
    const uint32_t value19 = *reinterpret_cast<const uint32_t*>(arg2 + 0x24);
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = value19;
    const uint32_t value21 = *reinterpret_cast<const uint32_t*>(arg2 + 0x28);
    *reinterpret_cast<uint32_t*>(arg1 + 0x28) = value21;
    const uint32_t value23 = *reinterpret_cast<const uint32_t*>(arg2 + 0x2c);
    *reinterpret_cast<uint32_t*>(arg1 + 0x2c) = value23;
    *reinterpret_cast<uint32_t*>(arg1 + 0x3c) = 0x3f800000;
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x38) = 0;
    Umbra_Matrix4x4_operator_mul_assign_Umbra_Matrix4x4(arg1, arg3);
    return arg1;
}
}   // namespace ns_Umbra_operator_mul_Umbra_Matrix4x3_Umbra_Matrix4x4

// @f4 0x1428f7aa0
namespace ns_Umbra_operator_mul_Umbra_Vector3_Umbra_Matrix3x3 {
struct Point{float x,y,z;Point(){}};struct Matrix{float m[9];};Point Umbra_operator_mul_Umbra_Vector3_Umbra_Matrix3x3(const Point& p,const Matrix& m){Point r;r.x=(p.y*m.m[1]+p.x*m.m[0])+p.z*m.m[2];r.y=(p.x*m.m[3]+p.y*m.m[4])+p.z*m.m[5];r.z=(p.x*m.m[6]+p.y*m.m[7])+p.z*m.m[8];return r;}
}   // namespace ns_Umbra_operator_mul_Umbra_Vector3_Umbra_Matrix3x3

// @f4 0x1428f7b30
namespace ns_Umbra_operator_mul_Umbra_Vector3_Umbra_Matrix4x3 {
struct Point{float x,y,z;Point(){}};struct Matrix{float m[12];};
Point Umbra_operator_mul_Umbra_Vector3_Umbra_Matrix4x3(const Point& p,const Matrix& m){Point r;r.x=m.m[3]+(m.m[2]*p.z+(m.m[1]*p.y+m.m[0]*p.x));r.y=m.m[7]+(m.m[6]*p.z+(m.m[5]*p.y+m.m[4]*p.x));r.z=m.m[11]+(m.m[10]*p.z+(m.m[9]*p.y+m.m[8]*p.x));return r;}
}   // namespace ns_Umbra_operator_mul_Umbra_Vector3_Umbra_Matrix4x3

// @f4 0x1428f7be0
namespace ns_Umbra_operator_mul_Umbra_Vector4_Umbra_Matrix4x4 {
namespace Umbra
{
class Vector4
{
 public:
    Vector4(float ax, float ay, float az, float aw) : x(ax), y(ay), z(az), w(aw)
    {
    }

    float x;
    float y;
    float z;
    float w;
};

class Matrix4x4
{
 public:
    float m[4][4];
};

// src: PDB 1.10.155 0x1428f7be0 (Umbra::operator*(const Vector4&, const Matrix4x4&))
Vector4 operator*(const Vector4& v, const Matrix4x4& m)
{
    return Vector4(m.m[0][0] * v.x + m.m[0][1] * v.y + m.m[0][2] * v.z + m.m[0][3] * v.w,
                   m.m[1][0] * v.x + m.m[1][1] * v.y + m.m[1][2] * v.z + m.m[1][3] * v.w,
                   m.m[2][0] * v.x + m.m[2][1] * v.y + m.m[2][2] * v.z + m.m[2][3] * v.w,
                   m.m[3][0] * v.x + m.m[3][1] * v.y + m.m[3][2] * v.z + m.m[3][3] * v.w);
}
}
}   // namespace ns_Umbra_operator_mul_Umbra_Vector4_Umbra_Matrix4x4

// @f4 0x1429058e0
namespace ns_Umbra_unmapArray {
// Does nothing (an empty override or callback).
void Umbra_unmapArray()
{
}
}   // namespace ns_Umbra_unmapArray

// @f4 0x142907a00
namespace ns_Umbra_getBounds {
extern "C" __declspec(align(16)) const float xmm_37800080378000803780008037800080[4];

// src: PDB 1.10.155
struct UmbraVector3 { float x, y, z; };
// src: PDB 1.10.155
struct UmbraPortalBounds { __m128 plane[6]; };

// src: PDB 1.10.155  (Umbra::getBounds)
void Umbra_getBounds(const UmbraVector3& from, const UmbraVector3& to, UmbraPortalBounds& bounds)
{
    __m128 v;
    v.m128_u32[3] = 0x3f800000;
    v.m128_f32[0] = from.x;
    v.m128_f32[1] = from.y;
    v.m128_f32[2] = from.z;
    __m128 start = v;

    v.m128_u32[3] = 0x3f800000;
    v.m128_f32[0] = to.x;
    v.m128_f32[1] = to.y;
    v.m128_f32[2] = to.z;
    __m128 end = v;

    __m128 delta = _mm_mul_ps(_mm_sub_ps(end, start), *(__m128*)xmm_37800080378000803780008037800080);

    bounds.plane[3] = _mm_shuffle_ps(delta, delta, 0);
    bounds.plane[4] = _mm_shuffle_ps(delta, delta, 0x55);
    bounds.plane[5] = _mm_shuffle_ps(delta, delta, 0xaa);
    bounds.plane[0] = _mm_shuffle_ps(start, start, 0);
    bounds.plane[1] = _mm_shuffle_ps(start, start, 0x55);
    bounds.plane[2] = _mm_shuffle_ps(start, start, 0xaa);
}
}   // namespace ns_Umbra_getBounds

// @f4 0x14291da60
namespace ns_Umbra_absv {
struct Vec3
{
    Vec3(float x, float y, float z) : x(x), y(y), z(z) {}

    float x, y, z;
};

// Component-wise absolute value.
Vec3 Umbra_absv(const Vec3& v)
{
    return Vec3((float)fabs(v.x), (float)fabs(v.y), (float)fabs(v.z));
}
}   // namespace ns_Umbra_absv

// @f4 0x14291dc40
namespace ns_Umbra_intersect_Umbra_LineSegment_Umbra_Quad {
namespace Umbra {
class Vector3 {
public:
    float x, y, z;

    Vector3 operator-(const Vector3& rhs) const {
        Vector3 result;
        result.x = x - rhs.x;
        result.y = y - rhs.y;
        result.z = z - rhs.z;
        return result;
    }
};

struct LineSegment {
    Vector3 start, end;
};

struct Quad { Vector3 a, b, c, d; };

static __forceinline float signedVolume(const Vector3& a, const Vector3& b, const Vector3& c, const Vector3& origin) {
    Vector3 u = a - origin;
    Vector3 v = b - origin;
    Vector3 w = c - origin;
    return u.x * (v.y * w.z - v.z * w.y)
         + v.x * (u.z * w.y - u.y * w.z)
         + w.x * (u.y * v.z - u.z * v.y);
}

// The sign bit distinguishes the two signed zeros on the boundary.
static __forceinline unsigned nonnegative(float value) {
    union { float volume; unsigned bits; } sign;
    sign.volume = value;
    return ~(sign.bits >> 31) & 1;
}

// src: PDB 1.10.155 0x14291dc40
bool intersect(const LineSegment& segment, const Quad& quad) {
    float startSideVolume = signedVolume(quad.a, quad.b, quad.c, segment.start);
    float endSideVolume = signedVolume(quad.a, quad.b, quad.c, segment.end);
    unsigned startSide = nonnegative(startSideVolume);
    unsigned endSide = nonnegative(endSideVolume);

    if (startSide != endSide) {
        bool first = nonnegative(signedVolume(segment.start, segment.end, quad.a, quad.b)) != 0;
        bool second = nonnegative(signedVolume(segment.start, segment.end, quad.b, quad.c)) != 0;
        bool third = nonnegative(signedVolume(segment.start, segment.end, quad.c, quad.d)) != 0;
        bool fourth = nonnegative(signedVolume(segment.start, segment.end, quad.d, quad.a)) != 0;
        if (first == second && first == third && first == fourth)
            return true;
    }
    return false;
}

}
}   // namespace ns_Umbra_intersect_Umbra_LineSegment_Umbra_Quad

// @f4 0x14291e200
namespace ns_Umbra_intersect_Umbra_Sphere_Umbra_Triangle {
struct Point3 {
    float x, y, z;
    Point3(float xx, float yy, float zz) : x(xx), y(yy), z(zz) {}
    Point3(const Point3& rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}

    Point3 operator-(const Point3& rhs) const {
        return Point3(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    Point3 operator*(float scale) const {
        Point3 result = *this;
        result.x *= scale;
        result.y *= scale;
        result.z *= scale;
        return result;
    }


    Point3 cross(const Point3& rhs) const {
        return Point3(y * rhs.z - z * rhs.y, z * rhs.x - x * rhs.z, x * rhs.y - y * rhs.x);
    }
};

static inline float dot(const Point3& lhs, const Point3& rhs) {
        return lhs.x * rhs.x + lhs.y * rhs.y + lhs.z * rhs.z;
}

struct Sphere3 {
    Point3 center;
    float radius;
};

struct Triangle3 {
    Point3 vertices[3];
};

bool Umbra_intersect_Umbra_Sphere_Umbra_Triangle(const Sphere3& sphere, const Triangle3& triangle) {
    const Point3 a = triangle.vertices[0] - sphere.center;
    const Point3 b = triangle.vertices[1] - sphere.center;
    const Point3 c = triangle.vertices[2] - sphere.center;
    const float radiusSquared = sphere.radius * sphere.radius;
    const Point3 normal = (b - a).cross(c - a);
    const float distance = dot(a, normal);
    if (distance * distance > radiusSquared * dot(normal, normal))
        return false;

    // Reject a separating plane through a vertex.
    const float aa = dot(a, a);
    const float ab = dot(a, b);
    const float ac = dot(a, c);
    const float bb = dot(b, b);
    const float bc = dot(b, c);
    const float cc = dot(c, c);
    if (aa > radiusSquared && ab > aa && ac > aa)
        return false;
    if (bb > radiusSquared && ab > bb && bc > bb)
        return false;
    if (cc > radiusSquared && ac > cc && bc > cc)
        return false;

    // Scaled projections avoid division by the squared edge lengths.
    const Point3 edgeAB = b - a;
    const Point3 edgeBC = c - b;
    const Point3 edgeCA = a - c;
    const float d1 = ab - aa;
    const float d2 = bc - bb;
    const float d3 = ac - cc;
    const float e1 = dot(edgeAB, edgeAB);
    const float e2 = dot(edgeBC, edgeBC);
    const float e3 = dot(edgeCA, edgeCA);
    const Point3 q1 = a * e1 - edgeAB * d1;
    const Point3 q2 = b * e2 - edgeBC * d2;
    const Point3 q3 = c * e3 - edgeCA * d3;
    const Point3 qc = c * e1 - q1;
    const Point3 qa = a * e2 - q2;
    const Point3 qb = b * e3 - q3;

    if (dot(q1, q1) > radiusSquared * e1 * e1 && dot(q1, qc) > 0)
        return false;
    if (dot(q2, q2) > radiusSquared * e2 * e2 && dot(q2, qa) > 0)
        return false;
    if (dot(q3, q3) > radiusSquared * e3 * e3 && dot(q3, qb) > 0)
        return false;
    return true;
}
}   // namespace ns_Umbra_intersect_Umbra_Sphere_Umbra_Triangle

// @f4 0x14291e940
namespace ns_Umbra_intersect_Umbra_AABB_Umbra_AABB {
// src: reasoned name (Umbra visibility library): true when two axis-aligned boxes,
// each stored as {min.x, min.y, min.z, max.x, max.y, max.z}, overlap or touch.
bool UmbraAABBOverlaps(const float* boxA, const float* boxB)
{
    if (boxA[0] <= boxB[3] && boxA[1] <= boxB[4] && boxA[2] <= boxB[5] &&
        boxB[0] <= boxA[3] && boxB[1] <= boxA[4] && boxB[2] <= boxA[5]) {
        return true;
    }
    return false;
}
}   // namespace ns_Umbra_intersect_Umbra_AABB_Umbra_AABB

// @f4 0x14291e990
namespace ns_Umbra_intersect_Umbra_AABB_Umbra_LineSegment {
struct Point3 {
    float x, y, z;
    Point3() {}
    Point3(const Point3& rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
    Point3 operator+(const Point3& rhs) const {
        Point3 result = *this;
        result.x += rhs.x;
        result.y += rhs.y;
        result.z += rhs.z;
        return result;
    }
    Point3 operator-(const Point3& rhs) const {
        Point3 result = *this;
        result.z -= rhs.z;
        result.y -= rhs.y;
        result.x -= rhs.x;
        return result;
    }
    Point3 operator*(float scale) const {
        Point3 result = *this;
        result.z *= scale;
        result.y *= scale;
        result.x *= scale;
        return result;
    }
};

struct Bounds3 {
    Point3 minimum, maximum;
};
struct Segment3 {
    Point3 start, end;
};

bool Umbra_intersect_Umbra_AABB_Umbra_LineSegment(const Bounds3& bounds, const Segment3& segment) {
    Point3 extent;
    extent.x = (bounds.maximum.x - bounds.minimum.x) * 0.5f;
    extent.y = (bounds.maximum.y - bounds.minimum.y) * 0.5f;
    extent.z = (bounds.maximum.z - bounds.minimum.z) * 0.5f;
    Point3 center = (bounds.minimum + bounds.maximum) * 0.5f;
    Point3 half = (segment.end - segment.start) * 0.5f;
    Point3 offset = (segment.start + half) - center;
    Point3 magnitude;
    magnitude.x = fabsf(half.x);
    magnitude.y = fabsf(half.y);
    magnitude.z = fabsf(half.z);
    if (fabsf(offset.x) > extent.x + magnitude.x)
        return false;
    if (fabsf(offset.y) > extent.y + magnitude.y)
        return false;
    if (fabsf(offset.z) > extent.z + magnitude.z)
        return false;
    if (fabsf(half.y * offset.z - half.z * offset.y) > extent.z * magnitude.y + extent.y * magnitude.z)
        return false;
    if (fabsf(half.z * offset.x - half.x * offset.z) > extent.z * magnitude.x + extent.x * magnitude.z)
        return false;
    if (fabsf(half.x * offset.y - half.y * offset.x) > extent.y * magnitude.x + extent.x * magnitude.y)
        return false;
    return true;
}
}   // namespace ns_Umbra_intersect_Umbra_AABB_Umbra_LineSegment

// @f4 0x14291ebf0
namespace ns_Umbra_intersect_Umbra_AABB_Umbra_Quad {
namespace Umbra {

class Vector3 {
public:
  float v[3];
  Vector3() {}
  Vector3(float x, float y, float z) {
    v[0] = x;
    v[1] = y;
    v[2] = z;
  }
  Vector3(const Vector3 &rhs) {
    v[0] = rhs.v[0];
    v[1] = rhs.v[1];
    v[2] = rhs.v[2];
  }
  Vector3 operator+(const Vector3 &rhs) const {
    Vector3 result = *this;
    result.v[0] += rhs.v[0];
    result.v[1] += rhs.v[1];
    result.v[2] += rhs.v[2];
    return result;
  }
  Vector3 operator-(const Vector3 &rhs) const {
    Vector3 result = *this;
    result.v[2] -= rhs.v[2];
    result.v[1] -= rhs.v[1];
    result.v[0] -= rhs.v[0];
    return result;
  }
  Vector3 cross(const Vector3 &b) const {
    return Vector3(v[1] * b.v[2] - v[2] * b.v[1], v[2] * b.v[0] - v[0] * b.v[2],
                   v[0] * b.v[1] - v[1] * b.v[0]);
  }
  Vector3 operator*(float scale) const {
    Vector3 result = *this;
    result.v[2] *= scale;
    result.v[1] *= scale;
    result.v[0] *= scale;
    return result;
  }
};

class AABB {
public:
  Vector3 minimum, maximum;
};
struct LineSegment {
  Vector3 start, end;
  LineSegment(const Vector3 &a, const Vector3 &b) : start(a), end(b) {}
};

// @f4-second-body 0x14291e990
bool Umbra_intersect_Umbra_AABB_Umbra_LineSegment(const AABB &bounds, const LineSegment &segment) {
  Vector3 extent;
  extent.v[0] = (bounds.maximum.v[0] - bounds.minimum.v[0]) * 0.5f;
  extent.v[1] = (bounds.maximum.v[1] - bounds.minimum.v[1]) * 0.5f;
  extent.v[2] = (bounds.maximum.v[2] - bounds.minimum.v[2]) * 0.5f;
  Vector3 center = (bounds.minimum + bounds.maximum) * 0.5f;
  Vector3 half = (segment.end - segment.start) * 0.5f;
  Vector3 offset = (segment.start + half) - center;
  Vector3 magnitude;
  magnitude.v[0] = fabsf(half.v[0]);
  magnitude.v[1] = fabsf(half.v[1]);
  magnitude.v[2] = fabsf(half.v[2]);
  if (fabsf(offset.v[0]) > extent.v[0] + magnitude.v[0])
    return false;
  if (fabsf(offset.v[1]) > extent.v[1] + magnitude.v[1])
    return false;
  if (fabsf(offset.v[2]) > extent.v[2] + magnitude.v[2])
    return false;
  if (fabsf(half.v[1] * offset.v[2] - half.v[2] * offset.v[1]) >
      extent.v[2] * magnitude.v[1] + extent.v[1] * magnitude.v[2])
    return false;
  if (fabsf(half.v[2] * offset.v[0] - half.v[0] * offset.v[2]) >
      extent.v[2] * magnitude.v[0] + extent.v[0] * magnitude.v[2])
    return false;
  if (fabsf(half.v[0] * offset.v[1] - half.v[1] * offset.v[0]) >
      extent.v[1] * magnitude.v[0] + extent.v[0] * magnitude.v[1])
    return false;
  return true;
}
struct Quad {
  Vector3 vertices[4];
};

extern bool intersect(const LineSegment &, const Quad &);

static inline int floatBits(float value) {
  union {
    float value;
    int bits;
  } number;
  number.value = value;
  return number.bits;
}
static __forceinline unsigned getClipMask(const AABB &box,
                                          const Vector3 &point) {

  return ((floatBits(box.maximum.v[0] - point.v[0]) >> 31) & 1) |
         ((floatBits(box.maximum.v[1] - point.v[1]) >> 31) & 2) |
         ((floatBits(box.maximum.v[2] - point.v[2]) >> 31) & 4) |
         ((floatBits(point.v[0] - box.minimum.v[0]) >> 31) & 8) |
         ((floatBits(point.v[1] - box.minimum.v[1]) >> 31) & 16) |
         ((floatBits(point.v[2] - box.minimum.v[2]) >> 31) & 32);
}
// src: PC_PDB_2019 0x14291ebf0
bool intersect(const AABB &box, const Quad &quad) {
  const Vector3 *p = quad.vertices;
  const Vector3 &corner0 = p[0];
  unsigned a = getClipMask(box, corner0);
  if (!a)
    return true;
  const Vector3 &corner1 = p[1];
  unsigned b = getClipMask(box, corner1);
  if (!b)
    return true;
  const Vector3 &corner2 = p[2];
  unsigned c = getClipMask(box, corner2);
  if (!c)
    return true;
  const Vector3 &corner3 = p[3];
  unsigned d = getClipMask(box, corner3);
  if (!d)
    return true;
  if (a & b & c & d)
    return false;
  if (Umbra_intersect_Umbra_AABB_Umbra_LineSegment(box, LineSegment(corner0, corner1)) ||
      Umbra_intersect_Umbra_AABB_Umbra_LineSegment(box, LineSegment(corner1, corner2)) ||
      Umbra_intersect_Umbra_AABB_Umbra_LineSegment(box, LineSegment(corner2, corner3)) ||
      Umbra_intersect_Umbra_AABB_Umbra_LineSegment(box, LineSegment(corner3, corner0)))
    return true;
  Vector3 ac;
  ac.v[0] = corner2.v[0] - corner0.v[0];
  ac.v[1] = corner2.v[1] - corner0.v[1];
  ac.v[2] = corner2.v[2] - corner0.v[2];
  Vector3 ab = corner1 - corner0;
  Vector3 normal = ab.cross(ac);
  Vector3 nearCorner(0, 0, 0), farCorner(0, 0, 0);
  for (int axis = 0; axis < 3; ++axis) {
    if (!(unsigned(floatBits(normal.v[axis])) & 0x80000000u)) {
      nearCorner.v[axis] = box.minimum.v[axis];
      farCorner.v[axis] = box.maximum.v[axis];
    } else {
      farCorner.v[axis] = box.minimum.v[axis];
      nearCorner.v[axis] = box.maximum.v[axis];
    }
  }
  return intersect(LineSegment(nearCorner, farCorner), quad);
}
} // namespace Umbra
}   // namespace ns_Umbra_intersect_Umbra_AABB_Umbra_Quad
