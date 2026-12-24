// Functions of Havok/behavior/behavior/driver/footik/hkbFootIkDriver in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <Windows.h>
#include <cstdint>
#include <xmmintrin.h>
#include <new>
#include "hkPlanarPrelude.h"

// @f4 0x1417290e0
namespace ns_hkAllocateStack_bool {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct StackAllocator
{
    uint64_t unk00;
    uint64_t unk08;
    int32_t maxAllocation;
    uint32_t unk14;
    uint8_t* current;
    uint8_t* limit;
};

void* hkLifoAllocator_allocateFromNewSlab(StackAllocator* allocator, int32_t alignedSize);

void* hkAllocateStack_bool(uint32_t size)
{
    StackAllocator* allocator = (StackAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t aligned = (size + 0x7f) & ~0x7f;
    uint8_t* current = allocator->current;
    uint8_t* next = current + aligned;
    if (aligned > allocator->maxAllocation || next > allocator->limit)
        return hkLifoAllocator_allocateFromNewSlab(allocator, aligned);
    allocator->current = next;
    return current;
}
}   // namespace ns_hkAllocateStack_bool

// @f4 0x141729130
namespace ns_hkDeallocateStack_bool {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct hkLifoAllocatorState {
    void* vtable;
    void* m_impl;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;
};

void hkLifoAllocator_slowBlockFree(hkLifoAllocatorState* allocator, void* p, int numBytes);

// src: PC_PDB_2019 0x141729130
void hkDeallocateStack_bool(bool* ptr, int n)
{
    int numBytes = (n + 127) & ~127;
    hkLifoAllocatorState* lifo = static_cast<hkLifoAllocatorState*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int alignedBytes = (numBytes + 15) & ~15;
    if (numBytes <= lifo->m_slabSize && ptr + alignedBytes == lifo->m_cur && lifo->m_firstNonLifoEnd != ptr) {
        lifo->m_cur = ptr;
    } else {
        hkLifoAllocator_slowBlockFree(lifo, ptr, alignedBytes);
    }
}
}   // namespace ns_hkDeallocateStack_bool

// @f4 0x1417292c0
namespace ns_hkLocalBuffer_bool_ctor {
extern DWORD hkMemoryRouter_s_memoryRouter;

class hkLifoAllocator
{
public:
    class Implementation;
    Implementation* m_impl;
    void* m_slabAllocator;
    int m_slabSize;
    char* m_cur;
    char* m_end;

protected:
    void* allocateFromNewSlab(int numBytes);

public:
    char* blockAlloc(int numBytes)
    {
        char* p = m_cur;
        char* end = p + numBytes;
        if (numBytes > m_slabSize || end > m_end)
            return static_cast<char*>(allocateFromNewSlab(numBytes));
        m_cur = end;
        return p;
    }
};

template <typename T>
class hkFixedArray
{
protected:
    T* m_data;
    int m_size;
};

template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
    hkLocalBuffer(int capacity, const char* what);
};
// src: PC_PDB_2019 0x1417292c0
template <>
hkLocalBuffer<bool>::hkLocalBuffer(int capacity, const char*)
{
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (capacity * static_cast<int>(sizeof(bool)) + 127) & ~127;
    m_data = reinterpret_cast<bool*>(allocator->blockAlloc(numBytes));
    m_size = capacity;
}
}   // namespace ns_hkLocalBuffer_bool_ctor

// @f4 0x141729380
namespace ns_hkMatrixfNm_ctor_int_int {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
};

void hkMatrixfNm_setSize_hkMatrixfNm_2(Object*);

void* hkMatrixfNm_ctor(Object* apArg1)
{
    apArg1->mc = 0x80000000;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    hkMatrixfNm_setSize_hkMatrixfNm_2(apArg1);
    return apArg1;
}
}   // namespace ns_hkMatrixfNm_ctor_int_int

// @f4 0x1417293d0
namespace ns_hkQuaternionf_ctor_hkVector4f_float {
void hkQuaternionf_setAxisAngle_hkVector4f_float(void*);

void* hkQuaternionf_ctor_hkVector4f_float(void* apArg1)
{
    hkQuaternionf_setAxisAngle_hkVector4f_float(apArg1);
    return apArg1;
}
}   // namespace ns_hkQuaternionf_ctor_hkVector4f_float

// @f4 0x1417294d0
namespace ns_hkArray_hkbFootIkDriver_InternalLegData_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1417294d0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[6];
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
}   // namespace ns_hkArray_hkbFootIkDriver_InternalLegData_hkContainerHeapAllocator_dtor

// @f4 0x141729530
namespace ns_hkArray_hkQuaternionf_hkContainerHeapAllocator_dtor {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    ~hkArray();
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
class hkQuaternionf { public: __m128 m_vec; };

// src: PC_PDB_2019 0x141729530
template <>
hkArray<hkQuaternionf, hkContainerHeapAllocator>::~hkArray() {
    this->m_size = 0;
    releaseMemory();
}
}   // namespace ns_hkArray_hkQuaternionf_hkContainerHeapAllocator_dtor

// @f4 0x1417295b0
namespace ns_hkLocalBuffer_bool_dtor {
// Release the buffer held by a hkLocalBuffer back to the per-thread LIFO allocator. The
// allocator's fast path is inlined here: a block that exactly completes the region already
// marked as freed, and that is not the block still handed out, simply becomes the new tail of
// the freed region; every other block goes to the out-of-line slow path.
// src: PC_PDB_2019 0x1417295b0

template<class T>
class hkFixedArray {
public:
    T* m_data;
    int m_size;
};

class hkLifoAllocator {
public:
    void* vtbl;
    void* unk08;
    int m_maxSize;
    void* m_lastFreedBlock;
    void* unk20;
    void* m_lastAllocedBlock;
};

// hkLifoAllocator::slowBlockFree is protected, so this toolchain mangles it under a name the
// symbol map does not bind; it is called through its placeholder name.
extern void hkLifoAllocator_slowBlockFree(hkLifoAllocator* pAllocator, void* pBlock, unsigned int iSize);

extern unsigned int hkMemoryRouter_s_memoryRouter;

template<class T>
class hkLocalBuffer : public hkFixedArray<T> {
};

extern "C" void hkLocalBuffer_bool_dtor(hkLocalBuffer<bool>* pBuffer) {
    bool* pData = pBuffer->m_data;
    const int iSize = (pBuffer->m_size + 0x7F) & ~0x7F;
    hkLifoAllocator* pAllocator = reinterpret_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    const int iAligned = (iSize + 0x0F) & ~0x0F;

    if (iSize <= pAllocator->m_maxSize &&
        reinterpret_cast<char*>(pData) + iAligned == pAllocator->m_lastFreedBlock &&
        pAllocator->m_lastAllocedBlock != pData) {
        pAllocator->m_lastFreedBlock = pData;
    } else {
        hkLifoAllocator_slowBlockFree(pAllocator, pData, iAligned);
    }
}
}   // namespace ns_hkLocalBuffer_bool_dtor

// @f4 0x141729620
namespace ns_hkMatrixfNm_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141729620)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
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
}   // namespace ns_hkMatrixfNm_dtor

// @f4 0x141729780
namespace ns_hkaFootPlacementIkSolver_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkaFootPlacementIkSolver_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkaFootPlacementIkSolver_operator_new

// @f4 0x1417297b0
namespace ns_hkbFootIkDriver_operator_delete {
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

void hkbFootIkDriver_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbFootIkDriver_operator_delete

// @f4 0x141729890
namespace ns_hkbFootIkDriver_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbFootIkDriver_dtor(void* self);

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
    hkbFootIkDriver_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x80 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbFootIkDriver_scalar_deleting_dtor

// @f4 0x141729930
namespace ns_hkArrayBase_hkbFootIkDriver_InternalLegData_clearAndDeallocate {
struct Element { unsigned int values[12]; };
struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_hkbFootIkDriver_InternalLegData_clearAndDeallocate(Allocator& allocator);
};

// src: New Vegas Havok array release reference.
void Array::hkArrayBase_hkbFootIkDriver_InternalLegData_clearAndDeallocate(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hkbFootIkDriver_InternalLegData_clearAndDeallocate

// @f4 0x141729980
namespace ns_hkArrayBase_hkQuaternionf_clearAndDeallocate {
struct Element { void* agent; void* collidable; };

struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_hkQuaternionf_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_hkQuaternionf_clearAndDeallocate(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hkQuaternionf_clearAndDeallocate

// @f4 0x1417299e0
namespace ns_hkArrayBase_hkbFootIkDriver_InternalLegData_reserve {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_hkbFootIkDriver_InternalLegData_reserve(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x30);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_hkbFootIkDriver_InternalLegData_reserve

// @f4 0x141729a30
namespace ns_hkArrayBase_hkQuaternionf_reserve {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_hkQuaternionf_reserve(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x10);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_hkQuaternionf_reserve

// @f4 0x141729a80
namespace ns_hkArrayBase_hkbFootIkDriver_InternalLegData_setSize {
struct Allocator;
extern __m128 g_vectorfConstants_2_m128_f32_0;
struct Vector{__m128 value;Vector(){value=g_vectorfConstants_2_m128_f32_0;}};struct Element{Vector first,second;void* data;unsigned count;unsigned short flags,unknown2e;Element():data(0),count(0),flags(0){}};
struct Array;void hkArrayUtil_reserve(int*,Allocator*,Array*,int,int);
struct Array{Element* data;int count,capacity;void hkArrayBase_hkbFootIkDriver_InternalLegData_setSize(Allocator&,int);};
void Array::hkArrayBase_hkbFootIkDriver_InternalLegData_setSize(Allocator& alloc,int n){int cap=capacity&0x3fffffff;if(cap<n){int twice=cap*2;int status;hkArrayUtil_reserve(&status,&alloc,this,n<twice?twice:n,48);}int added=n-count;Element* first=data+count;for(int i=0;i<added;++i)new(first+i)Element;count=n;}
}   // namespace ns_hkArrayBase_hkbFootIkDriver_InternalLegData_setSize

// @f4 0x141729b30
namespace ns_hkArrayBase_hkQuaternionf_setSize {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);
struct hkArray16 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void hkArrayBase_hkQuaternionf_setSize(hkArray16* self, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int32_t res;
        int cap2 = cap + cap;
        hkArrayUtil_reserve(&res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x10);
    }
    self->m_size = numElem;
}
}   // namespace ns_hkArrayBase_hkQuaternionf_setSize

// @f4 0x141729be0
namespace ns_hkArray_clearAndDeallocate_hkbFootIkDriver {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_clearAndDeallocate_hkbFootIkDriver(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 48);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkbFootIkDriver

// @f4 0x141729c40
namespace ns_hkArray_hkQuaternionf_hkContainerHeapAllocator_clearAndDeallocate {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hkQuaternionf_hkContainerHeapAllocator_clearAndDeallocate(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 16);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hkQuaternionf_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141729cc0
namespace ns_hkaPose_getBoneLocalSpace {
extern const hkQuadFloat32 hkMath_hkSse_floatTwo; // 2.0f in each lane
extern const hkQuadFloat32 g_vectorfConstants_18_m128_f32_0; // 0.5f in each lane

class hkaSkeleton : public hkReferencedObject
{
public:
    hkStringPtr m_name;
    hkArray<hkInt16> m_parentIndices;
};

class hkaPose
{
    enum BoneFlag
    {
        LOCAL_DIRTY = 1,
        MODEL_DIRTY = 2
    };

    const hkQsTransformf& calculateBoneModelSpace(int boneIdx) const;
    const hkQsTransformf& getBoneModelSpace(int boneIdx) const;
public:
    const hkQsTransformf& getBoneLocalSpace(int boneIdx) const;

private:
    const hkaSkeleton* m_skeleton;
    mutable hkArray<hkQsTransformf> m_localPose;
    mutable hkArray<hkQsTransformf> m_modelPose;
    mutable hkArray<hkUint32> m_boneFlags;
    mutable hkBool m_modelInSync;
    mutable hkBool m_localInSync;
    hkArray<float> m_floatSlotValues;
};

inline const hkQsTransformf& hkaPose::getBoneModelSpace(int boneIdx) const
{
    if (!(m_boneFlags[boneIdx] & MODEL_DIRTY)) {
        return m_modelPose[boneIdx];
    }
    return calculateBoneModelSpace(boneIdx);
}

static __forceinline hkQuadFloat32 reciprocal(const hkQuadFloat32& scale)
{
    const hkQuadFloat32 estimate = _mm_rcp_ps(scale);
    const hkQuadFloat32 scaledEstimate = _mm_mul_ps(scale, estimate);
    const hkQuadFloat32 correction = _mm_sub_ps(hkMath_hkSse_floatTwo, scaledEstimate);
    return _mm_mul_ps(estimate, correction);
}

static __forceinline void invertTransform(hkQsTransformf& inverse, const hkQsTransformf& transform)
{
    inverse.m_translation.setRotatedInverseDir(transform.m_rotation, transform.m_translation);
    inverse.m_translation.setNeg<4>(inverse.m_translation);
    inverse.m_rotation.setInverse(transform.m_rotation);
    inverse.m_scale.m_quad = reciprocal(transform.m_scale.m_quad);
    inverse.m_scale.zeroComponent<3>();
}

static __forceinline void rotateDirection(hkVector4f& result, const hkQuaternionf& rotation, const hkVector4f& direction)
{
    const hkSimdFloat32 real = rotation.m_vec.getComponent<3>();
    const hkSimdFloat32 realTerm = real * real - hkSimdFloat32::convert(g_vectorfConstants_18_m128_f32_0);
    hkVector4f rotated;
    rotated.setMul(direction, realTerm);
    const hkSimdFloat32 imaginaryDot = rotation.getImag().dot<3>(direction);
    rotated.addMul(rotation.getImag(), imaginaryDot);
    hkVector4f cross;
    cross.setCross(rotation.getImag(), direction);
    rotated.addMul(cross, real);
    result.setAdd(rotated, rotated);
}

static __forceinline void multiplyTransforms(hkQsTransformf& result, const hkQsTransformf& a, const hkQsTransformf& b)
{
    hkVector4f extraTranslation;
    rotateDirection(extraTranslation, a.m_rotation, b.m_translation);
    result.m_translation.setAdd(a.m_translation, extraTranslation);
    result.m_rotation.setMul(a.m_rotation, b.m_rotation);
    result.m_scale.setMul(a.m_scale, b.m_scale);
}

static __forceinline void setRelativeTransform(hkQsTransformf& result, const hkQsTransformf& parent, const hkQsTransformf& child)
{
    hkQsTransformf inverse;
    invertTransform(inverse, parent);
    multiplyTransforms(result, inverse, child);
}

// src: PC_PDB_2019 0x141729cc0
const hkQsTransformf& hkaPose::getBoneLocalSpace(int boneIdx) const
{
    if (!(m_boneFlags[boneIdx] & LOCAL_DIRTY)) {
        return m_localPose[boneIdx];
    }

    const hkQsTransformf& modelFromBone = m_modelPose[boneIdx];
    const hkInt16 parentIdx = m_skeleton->m_parentIndices[boneIdx];
    if (parentIdx != -1) {
        const hkQsTransformf& modelFromParent = getBoneModelSpace(parentIdx);
        setRelativeTransform(m_localPose[boneIdx], modelFromParent, modelFromBone);
    } else {
        m_localPose[boneIdx] = modelFromBone;
    }

    m_boneFlags[boneIdx] &= ~LOCAL_DIRTY;
    return m_localPose[boneIdx];
}
}   // namespace ns_hkaPose_getBoneLocalSpace

// @f4 0x141729f60
namespace ns_hkbCharacter_getCapabilities {
void hkbCharacter_clearUnsupportedBits(void* object, unsigned int* flags, void* extra);

struct Object {
    char unk00[0xd4];
    unsigned int flags;  // d4
};

// src: reasoned; the flags after hkbCharacter_clearUnsupportedBits updates a copy. Name unknown.
unsigned int hkbCharacter_getCapabilities(Object* object)
{
    unsigned int flags = object->flags;
    hkbCharacter_clearUnsupportedBits(object, &flags, 0);
    return flags;
}
}   // namespace ns_hkbCharacter_getCapabilities
