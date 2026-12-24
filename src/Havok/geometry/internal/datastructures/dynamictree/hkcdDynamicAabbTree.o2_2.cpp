// Functions of Havok/geometry/internal/datastructures/dynamictree/hkcdDynamicAabbTree in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x141f3b100
namespace ns_hkcdDynamicTree_DefaultTree48Storage_operator_new {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkcdDynamicTree_DefaultTree48Storage_operator_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x28));
  return;
}
}   // namespace ns_hkcdDynamicTree_DefaultTree48Storage_operator_new

// @f4 0x141f3b130
namespace ns_hkcdDynamicAabbTree_operator_delete {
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

void hkcdDynamicAabbTree_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkcdDynamicAabbTree_operator_delete

// @f4 0x141f3b190
namespace ns_hkcdDynamicAabbTree_scalar_deleting_dtor {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

extern void hkcdDynamicAabbTree_dtor(hkReferencedObject* self);

void* hkcdDynamicAabbTree_scalar_deleting_dtor(hkReferencedObject* self, unsigned int flags)
{
    hkcdDynamicAabbTree_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x20);
    }
    return self;
}
}   // namespace ns_hkcdDynamicAabbTree_scalar_deleting_dtor

// @f4 0x141f3b1f0
namespace ns_hkArrayBase_clearAndDeallocate_hkcdDynamicAabbTree {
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

void hkArrayBase_clearAndDeallocate_hkcdDynamicAabbTree(ValueBuffer* buffer, Allocator* allocator)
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
}   // namespace ns_hkArrayBase_clearAndDeallocate_hkcdDynamicAabbTree

// @f4 0x141f3b250
namespace ns_hkArrayBase_expandOne_hkcdDynamicAabbTree {
// src: PC_PDB_2019 0x141f3b250
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

struct Unnamed
{
	char m_pad[8];
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& _expandOne(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141f3b250
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<Unnamed>;
}   // namespace ns_hkArrayBase_expandOne_hkcdDynamicAabbTree

// @f4 0x141f3b2b0
namespace ns_hkArray_clearAndDeallocate_hkcdDynamicAabbTree {
// src: PC_PDB_2019 0x140060630 (twin 0x141f3b2b0)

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
}   // namespace ns_hkArray_clearAndDeallocate_hkcdDynamicAabbTree

// @f4 0x141f3b360
namespace ns_hkArray_expandOne_hkcdDynamicAabbTree {
struct QwordArray {
    uint64_t* data;
    int32_t size;
    uint32_t flags;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lockBase, QwordArray* array, uint32_t itemSize);

uint64_t* hkArray_expandOne_hkcdDynamicAabbTree(QwordArray* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 8);

    uint64_t* slot = &array->data[array->size];
    array->size++;
    return slot;
}
}   // namespace ns_hkArray_expandOne_hkcdDynamicAabbTree

// @f4 0x141f3be30
namespace ns_WrappedAabbHitsQuery_hkcdDynamicTree_DefaultTree48Storage_processLeaf {
struct Sub20 {
    char pad[0x28];
    int m_28;
};

struct Arg {
    char pad[0x20];
    Sub20* m_20;
};

struct Obj {
    hkArray<int, hkContainerTempAllocator>* m_arr;
    hkResult* m_res;

    void WrappedAabbHitsQuery_hkcdDynamicTree_DefaultTree48Storage_processLeaf(const Arg* arg);
};

void Obj::WrappedAabbHitsQuery_hkcdDynamicTree_DefaultTree48Storage_processLeaf(const Arg* arg) {
    if (*m_res == HK_SUCCESS) {
        hkResult res = m_arr->reserve(m_arr->getSize() + 1);
        if (res != HK_SUCCESS) {
            *m_res = HK_FAILURE;
            return;
        }
        int val = arg->m_20->m_28;
        m_arr->pushBackUnchecked(val);
    }
}
}   // namespace ns_WrappedAabbHitsQuery_hkcdDynamicTree_DefaultTree48Storage_processLeaf

// @f4 0x141f3bef0
namespace ns_WrappedClosestPointQuery_processLeaf {
// src: PC_PDB_2019 0x141f3bef0
// WrappedClosestPointQuery<hkcdDynamicTree::DefaultTree48Storage>::processLeaf

class hkSimdFloat32;

class hkVector4f {
public:
    __m128 m_quad;

    inline void operator=(const hkVector4f& v) { m_quad = v.m_quad; }
    inline void setMax(const hkVector4f& v) { m_quad = _mm_max_ps(m_quad, v.m_quad); }
    inline void setMin(const hkVector4f& v) { m_quad = _mm_min_ps(m_quad, v.m_quad); }
    inline void setSub(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_sub_ps(a.m_quad, b.m_quad); }
    inline hkSimdFloat32 distanceToSquared(const hkVector4f& v) const;
};

class hkSimdFloat32 {
public:
    __m128 m_real;
    inline void operator=(const hkSimdFloat32& v) { m_real = v.m_real; }
    inline bool operator<(const hkSimdFloat32& v) const {
        return _mm_ucomilt_ss(m_real, v.m_real) != 0;
    }
};

inline hkSimdFloat32 hkVector4f::distanceToSquared(const hkVector4f& v) const {
    hkVector4f d;
    d.setSub(*this, v);
    hkSimdFloat32 r;
    __m128 s = _mm_mul_ps(d.m_quad, d.m_quad);
    __m128 a = _mm_shuffle_ps(s, s, 0x55);
    __m128 b = _mm_shuffle_ps(s, s, 0x00);
    __m128 c = _mm_shuffle_ps(s, s, 0xaa);
    a = _mm_add_ps(a, b);
    a = _mm_add_ps(a, c);
    r.m_real = a;
    return r;
}

namespace hkcdAabbTreeQueries {
struct ClosestPointCollector {
    virtual ~ClosestPointCollector();
    virtual hkSimdFloat32* process(
        hkSimdFloat32& scratch, unsigned int key, const void* leaf,
        const hkVector4f* point, hkVector4f* cp, hkSimdFloat32* distance);
};
}

namespace hkcdDynamicTree {
struct CodecRawUint { char pad[0x28]; unsigned int m_index; };
struct DynamicStorage32;
template <typename Storage> class Tree;
template <> class Tree<DynamicStorage32> {
public:
    struct NodeContext {
        hkVector4f m_aabbMin;
        hkVector4f m_aabbMax;
        const CodecRawUint* m_node;
        unsigned int m_index;
    };
};
}

struct WrappedClosestPointQuery {
    unsigned int m_bestIndex;
    char pad0[12];
    hkVector4f m_closestPoint;
    hkcdAabbTreeQueries::ClosestPointCollector* m_collector;
};

typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext NodeContext;

extern "C" unsigned int WrappedClosestPointQuery_processLeaf(
    WrappedClosestPointQuery* this_,
    const NodeContext& leaf,
    const hkVector4f& point,
    hkSimdFloat32& distanceSquared)
{
    hkVector4f cp = point;
    hkSimdFloat32 dsq;

    if (this_->m_collector) {
        const hkcdDynamicTree::CodecRawUint* node = leaf.m_node;
        unsigned int key = node->m_index;
        hkcdAabbTreeQueries::ClosestPointCollector* c = this_->m_collector;
        hkSimdFloat32 scratch;
        dsq = *c->process(scratch, key, &leaf, &point, &cp, &distanceSquared);
    } else {
        cp.setMax(leaf.m_aabbMin);
        cp.setMin(leaf.m_aabbMax);
        dsq = cp.distanceToSquared(point);
    }

    if (dsq < distanceSquared) {
        distanceSquared = dsq;
        this_->m_closestPoint = cp;
        this_->m_bestIndex = leaf.m_node->m_index;
    }
    return 1;
}
}   // namespace ns_WrappedClosestPointQuery_processLeaf

// @f4 0x141f3bfb0
namespace ns_WrappedRaycastQuery_hkcdDynamicTree_DefaultTree48Storage_processLeaf_hkcdDynamicAabbTree {
struct State;
struct Source;

struct Object {
    virtual void unk00();
    virtual uint32_t unk08(uint32_t value, Source* source, __m128* output);
};

struct State {
    Object* object;
    uint32_t flags;
};

struct SubObject {
    uint8_t unk00[0x28];
    uint32_t value;
};

struct Source {
    uint8_t unk00[0x20];
    SubObject* subObject;
};

struct Data {
    uint8_t unk00[0x10];
    __m128 vector;
};

uint32_t WrappedRaycastQuery_hkcdDynamicTree_DefaultTree48Storage_processLeaf(State* state, Source* source, Data* data)
{
    __m128 original = data->vector;
    __m128 broadcast = _mm_shuffle_ps(original, original, 0xff);
    __m128 output;
    _mm_store_ps(reinterpret_cast<float*>(&output), broadcast);

    Object* object = state->object;
    uint32_t result = object->unk08(source->subObject->value, source, &output);
    state->flags |= result;

    __m128 current = data->vector;
    __m128 unpacked = _mm_unpackhi_ps(current, output);
    current = _mm_shuffle_ps(current, unpacked, 0xc4);
    data->vector = current;

    return result;
}
}   // namespace ns_WrappedRaycastQuery_hkcdDynamicTree_DefaultTree48Storage_processLeaf_hkcdDynamicAabbTree
