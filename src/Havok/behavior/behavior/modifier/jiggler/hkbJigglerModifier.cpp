// Functions of Havok/behavior/behavior/modifier/jiggler/hkbJigglerModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <cstdint>
#include <stdint.h>
#include <intrin.h>

// @f4 0x141ee8080
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkbJigglerModifier_computeRotation {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2

class hkbJigglerModifier {
    void computeRotation(const hkVector4f &a, const hkVector4f &b, const hkVector4f &c,
                         hkQuaternionf &rotation);
};
// src: PC_PDB_2019 0x141ee8080
void hkbJigglerModifier::computeRotation(const hkVector4f &a, const hkVector4f &b,
                                         const hkVector4f &c, hkQuaternionf &rotation) {
    hkVector4f aTob, aToc;
    aTob.setSub(b, a);
    aTob.normalize<3>();
    aToc.setSub(c, a);
    aToc.normalize<3>();
    hkQuaternionUtilImpl<float>::_computeShortestRotation(aTob, aToc, rotation);
}
}   // namespace ns_hkbJigglerModifier_computeRotation
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141ee8350
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hkbJigglerModifier_rotateModelFromBone {
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatTwo hkMath_hkSse_floatTwo

class hkbJigglerModifier {
    void rotateModelFromBone(const hkQuaternionf& rotation, const hkQsTransformf& modelFromParent,
                             hkQsTransformf& parentFromBone);
};

// src: PC_PDB_2019 0x141ee8350
void hkbJigglerModifier::rotateModelFromBone(const hkQuaternionf& rotation, const hkQsTransformf& modelFromParent,
                                           hkQsTransformf& parentFromBone) {
    hkQsTransformf modelFromBone;
    modelFromBone.setMul(modelFromParent, parentFromBone);
    hkQuaternionf rotated;
    rotated.setMul(rotation, modelFromBone.m_rotation);
    modelFromBone.m_rotation = rotated;
    parentFromBone.setMulInverseMul(modelFromParent, modelFromBone);
}
}   // namespace ns_hkbJigglerModifier_rotateModelFromBone
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141ee8640
namespace ns_hkbJigglerModifier_ctor_hkFinishLoadedObjectFlag {
// src: PC_PDB_2019 0x141ee8640

// Passed by value to constructors of Havok objects that are being read from a
// file, so that they can tell loading from ordinary construction.
class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

// Tells the behavior graph which kind of node this is.
enum hkbNodeType : unsigned char
{
    HKB_NODE_TYPE_LOOK_AT_MODIFIER = 0x50,
    HKB_NODE_TYPE_JIGGLER_MODIFIER = 0x60
};

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag flag);

    void* m_data;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void getClassType();

    unsigned int m_referenceCount;    // 0x08
    unsigned int m_memSizeAndFlags;   // 0x0c
};

class hkbBindable : public hkReferencedObject
{
public:
    void* m_variableBindingSet;        // 0x10
    void* m_bindingData;               // 0x18
    int m_numBindings;                 // 0x20
    int m_bindingCapacityAndFlags;     // 0x24
    bool m_areBindingsFinalized;       // 0x28
};

class hkbNode : public hkbBindable
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag);

    unsigned __int64 m_userData;       // 0x30
    hkStringPtr m_name;                // 0x38
    unsigned short m_id;               // 0x40
    signed char m_cloneState;          // 0x42
    hkbNodeType m_type;                // 0x43
    void* m_nodeInfo;                  // 0x48
};

class hkbModifier : public hkbNode
{
public:
    hkbModifier(hkFinishLoadedObjectFlag flag) : hkbNode(flag) {}

    bool m_enable;                     // 0x50
};

class hkbJigglerModifier : public hkbModifier
{
public:
    hkbJigglerModifier(hkFinishLoadedObjectFlag flag);

    void* m_jigglerGroupsData;         // 0x58
    int m_jigglerGroupsSize;           // 0x60
    int m_jigglerGroupsCapacity;       // 0x64
    signed char m_jiggleCoordinates;   // 0x68
    void* m_currentVelocitiesData;     // 0x70
    int m_currentVelocitiesSize;       // 0x78
    int m_currentVelocitiesCapacity;   // 0x7c
    void* m_currentPositionsData;      // 0x80
    int m_currentPositionsSize;        // 0x88
    int m_currentPositionsCapacity;    // 0x8c
    float m_timeStep;                  // 0x90
    bool m_initNextModify;             // 0x94
};

hkbJigglerModifier::hkbJigglerModifier(hkFinishLoadedObjectFlag flag)
    : hkbModifier(flag)
{
    // A loaded modifier has to be tagged with its type again.
    if (flag.m_finishing)
        m_type = HKB_NODE_TYPE_JIGGLER_MODIFIER;
}
}   // namespace ns_hkbJigglerModifier_ctor_hkFinishLoadedObjectFlag

// @f4 0x141ee8730
namespace ns_hkArray_hkbJigglerGroup_hkContainerHeapAllocator_dtor {
// The heap every array's block comes from: an object with a virtual free entry.
class Object {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Object hkContainerHeapAllocator_s_alloc;

// An array of pointers: its block, the number in use, and the capacity with its flag bits.
struct PointerArray {
    void** data;
    uint32_t size;
    int32_t capacityAndFlags;
};

// Empties the array, frees its block when the array owns it, and marks it as owning nothing.
void hkArray_hkbJigglerGroup_hkContainerHeapAllocator_dtor(PointerArray* array)
{
    int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(capacityAndFlags & 0x3fffffff) * sizeof(void*);
        Object* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(array->data, bytes);
    }
    array->data = 0;
    array->capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_hkbJigglerGroup_hkContainerHeapAllocator_dtor

// @f4 0x141ee87a0
namespace ns_hkbJigglerGroup_operator_new {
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

void hkbJigglerGroup_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkbJigglerGroup_operator_new

// @f4 0x141ee87d0
namespace ns_hkbJigglerModifier_operator_new {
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

void hkbJigglerModifier_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkbJigglerModifier_operator_new

// @f4 0x141ee8800
namespace ns_hkbJigglerModifier_operator_delete {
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

void hkbJigglerModifier_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbJigglerModifier_operator_delete

// @f4 0x141ee8870
namespace ns_hkbJigglerModifier_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbJigglerModifier_dtor(void* self);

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
    hkbJigglerModifier_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x98 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbJigglerModifier_scalar_deleting_dtor

// @f4 0x141ee88d0
namespace ns_hkArrayBase_hkbJigglerGroup_clearAndDeallocate {
// addr: 0x141505ed0
// src: reasoned name

class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkArrayBase_hkbJigglerGroup_clearAndDeallocate(ValueBuffer* buffer, Allocator* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_hkbJigglerGroup_clearAndDeallocate

// @f4 0x141ee8930
namespace ns_hkArrayBase_hkbJigglerGroup_pushBack {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

class hkbJigglerGroup;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141ee8930
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkbJigglerGroup*>::_pushBack(hkMemoryAllocator& alloc, hkbJigglerGroup* const& t);
}   // namespace ns_hkArrayBase_hkbJigglerGroup_pushBack

// @f4 0x141ee8980
namespace ns_hkArrayBase_hkQsTransformf_pushBack {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

class hkVector4f
{
public:
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

class hkQuaternionf
{
public:
    hkVector4f m_vec;
};

class hkQsTransformf
{
public:
    hkVector4f    m_translation;
    hkQuaternionf m_rotation;
    hkVector4f    m_scale;
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141ee8980
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        m_data[m_size] = t;
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkQsTransformf>::_pushBack(hkMemoryAllocator& alloc, const hkQsTransformf& t);
}   // namespace ns_hkArrayBase_hkQsTransformf_pushBack

// @f4 0x141ee8a00
namespace ns_hkArray_hkbJigglerGroup_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x141ee8a00)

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
}   // namespace ns_hkArray_hkbJigglerGroup_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141ee8a80
namespace ns_hkArray_hkbJigglerGroup_hkContainerHeapAllocator_pushBack {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_hkbJigglerGroup_hkContainerHeapAllocator_pushBack

// @f4 0x141ee8ae0
namespace ns_hkArray_hkQsTransformf_hkContainerHeapAllocator_pushBack {
struct Object;

struct Object
{
    void* m0;
    int m8;
    int mc;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserveMore(void*, Object*, int);

void hkArray_hkQsTransformf_hkContainerHeapAllocator_pushBack(Object* apArg1, const __m128* apArg2)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, apArg1, 0x30);
    }
    __int64 index = (__int64)apArg1->m8 * 48;
    void* target = (uint8_t*)apArg1->m0 + index;
    _mm_store_ps((float*)target, *apArg2);
    _mm_store_ps((float*)((uint8_t*)target + 0x10), *(apArg2 + 1));
    _mm_store_ps((float*)((uint8_t*)target + 0x20), *(apArg2 + 2));
    apArg1->m8 = apArg1->m8 + 1;
}
}   // namespace ns_hkArray_hkQsTransformf_hkContainerHeapAllocator_pushBack
