// Functions of Havok/behavior/behavior/modifier/ragdoll/hkbKeyframeBonesModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <cstdint>
#include <stdint.h>
#include <intrin.h>
#include <new>

// @f4 0x141ee8e70
namespace ns_hkbKeyframeBonesModifier_collectBindables {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    virtual void vf0(void*);
};

struct Object2
{
    uint8_t pad0[0x68];
    Object3* m68; // +0x68
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(Object*);
};


void hkbKeyframeBonesModifier_collectBindables(Object2* apArg1, Object* apArg2)
{
    apArg2->vf0(apArg1);
    if (apArg1->m68 != 0)
    {
        apArg1->m68->vf4(apArg2);
    }
}
}   // namespace ns_hkbKeyframeBonesModifier_collectBindables

// @f4 0x141ee8eb0
namespace ns_hkbKeyframeBonesModifier_activate {
struct Object
{
    uint8_t unk00[0x22];
    uint8_t flag;
    uint8_t unk23[0x30 - 0x23];
};

struct Owner
{
    uint8_t unk00[0x58];
    Object* items;
    int count;
};

void hkbKeyframeBonesModifier_activate(Owner* owner)
{
    for (int i = 0; i < owner->count; ++i)
        owner->items[i].flag = 0;
}
}   // namespace ns_hkbKeyframeBonesModifier_activate

// @f4 0x141ee93a0
namespace ns_hkbKeyframeBonesModifier_cloneNode {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbKeyframeBonesModifier_ctor(uint64_t, uint64_t);

void hkbKeyframeBonesModifier_cloneNode(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x70));
  if (value1 == 0) {
    return;
  }
  hkbKeyframeBonesModifier_ctor((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace ns_hkbKeyframeBonesModifier_cloneNode

// @f4 0x141ee93f0
namespace ns_hkbKeyframeBonesModifier_modify {
void hkbRagdollModifierUtils_keyframeBonesModifierModify(void*, void*, void*);

void hkbKeyframeBonesModifier_modify(void* apArg1, void* apArg2, void* apArg3)
{
    hkbRagdollModifierUtils_keyframeBonesModifierModify(apArg1, apArg3, apArg3);
}
}   // namespace ns_hkbKeyframeBonesModifier_modify

// @f4 0x141ee9400
namespace ns_hkbKeyframeBonesModifier_setKeyframedBone {
// src: PC_PDB_2019 0x141ee9400
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long idx);
extern unsigned long hkMemoryRouter_s_memoryRouter;
extern char hkContainerHeapAllocator_s_alloc[];
class hkMemoryAllocator;
extern "C" void hkArrayUtil_reserveMore(char* alloc, void* arr, int elem);

class hkBlockHeap {
public:
    virtual void v0();
    virtual void* blockAlloc(int bytes);
};
struct hkMemRouter { char pad[0x58]; hkBlockHeap* heap; };

struct hkArr { void* data; int size; unsigned int cap; hkArr() : data(0), size(0), cap(0x80000000) {} };
class hkRefBase {
public:
    virtual ~hkRefBase();
    virtual void v1();
    virtual void v2();
    virtual void deleteThisReferencedObject();
    unsigned int refDword;
    int pad0;
    void* a;
    hkArr arrA;
    short e;
    hkRefBase() : refDword(0xffff0001), a(0), e(0) {}
};
class hkbBoneIndexArray : public hkRefBase {
public:
    hkbBoneIndexArray();
    virtual ~hkbBoneIndexArray();
    hkArr arr;
};
hkbBoneIndexArray::hkbBoneIndexArray() {}

class hkbKeyframeBonesModifier {
public:
    char pad[0x68];
    hkbBoneIndexArray* m_keyframedBonesList;
    void setKeyframedBone(int boneIndex);
};

void hkbKeyframeBonesModifier::setKeyframedBone(int boneIndex)
{
    if (!m_keyframedBonesList) {
        hkMemRouter* r = (hkMemRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* mem = r->heap->blockAlloc(0x40);
        hkbBoneIndexArray* arr = mem ? new (mem) hkbBoneIndexArray() : (hkbBoneIndexArray*)mem;
        hkbBoneIndexArray* old = m_keyframedBonesList;
        if (old && old != arr && (short)(old->refDword >> 16)) {
            long cur, nxt;
            do {
                cur = old->refDword;
                nxt = cur ^ (((cur - 1) ^ cur) & 0xffff);
            } while (_InterlockedCompareExchange((long*)&old->refDword, nxt, cur) != cur);
            if ((short)nxt == 0) old->deleteThisReferencedObject();
        }
        m_keyframedBonesList = arr;
    }
    hkbBoneIndexArray* l = m_keyframedBonesList;
    if (l->arr.size == (int)(l->arr.cap & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, &l->arr, 2);
    ((short*)l->arr.data)[l->arr.size] = (short)boneIndex;
    ++l->arr.size;
}
}   // namespace ns_hkbKeyframeBonesModifier_setKeyframedBone

// @f4 0x141ee9520
namespace ns_hkbKeyframeBonesModifier_ctor_hkFinishLoadedObjectFlag {
// addr: 0x141ee9520
// src: RTTI (hkbKeyframeBonesModifier constructor)

struct hkFinishLoadedObjectFlag
{
    int flag;
};

extern "C" {
    void hkbNode_ctor_hkFinishLoadedObjectFlag(void* self, hkFinishLoadedObjectFlag flag);
    extern const void* const hkbKeyframeBonesModifier_vftable[];
}

struct KeyframeBonesModifier
{
    const void* vtable;
    char unk08[0x28];
    uint64_t unk30;
    char unk38[0x0b];
    uint8_t flags43;
};

KeyframeBonesModifier* hkbKeyframeBonesModifier_ctor_hkFinishLoadedObjectFlag(KeyframeBonesModifier* self, hkFinishLoadedObjectFlag flag)
{
    hkbNode_ctor_hkFinishLoadedObjectFlag(self, flag);
    self->vtable = hkbKeyframeBonesModifier_vftable;
    if (flag.flag != 0)
        self->flags43 = 0x4f;
    self->unk30 |= 1;
    return self;
}
}   // namespace ns_hkbKeyframeBonesModifier_ctor_hkFinishLoadedObjectFlag

// @f4 0x141ee9690
namespace ns_hkArray_dtor_hkbKeyframeBonesModifier {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141ee9690)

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
}   // namespace ns_hkArray_dtor_hkbKeyframeBonesModifier

// @f4 0x141ee9700
namespace ns_hkbKeyframeBonesModifier_operator_new {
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

void hkbKeyframeBonesModifier_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkbKeyframeBonesModifier_operator_new

// @f4 0x141ee9730
namespace ns_hkbKeyframeBonesModifier_operator_delete {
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

void hkbKeyframeBonesModifier_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbKeyframeBonesModifier_operator_delete

// @f4 0x141ee9780
namespace ns_hkArray_operator_assign_hkbKeyframeBonesModifier {
typedef uint8_t hkUint8;
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template<typename T>
    T* _bufAlloc(int& reqNumInOut)
    {
        const int SIZE_ELEM = sizeof(T);
        int n = reqNumInOut * SIZE_ELEM;
        void* p = bufAlloc(n);
        reqNumInOut = n / SIZE_ELEM;
        return static_cast<T*>(p);
    }
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }

    // hkContainerHeapAllocator::s_alloc
    static Allocator hkContainerHeapAllocator_s_alloc;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int elemSize);
};

class hkPlacementNewArg;
inline void* operator new(size_t, hkPlacementNewArg* p) throw() { return p; }
inline void operator delete(void*, hkPlacementNewArg*) throw() {}

namespace hkTrait
{
    template<bool B>
    struct TraitBool
    {
    };
}

class hkStringPtr
{
public:
    hkStringPtr();
    hkStringPtr(const hkStringPtr& strRef);
    ~hkStringPtr();
    hkStringPtr& operator=(const hkStringPtr& string);

    const char* m_stringAndFlag;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void addReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue + 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
        }
    }

    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    hkRefPtr() : m_pntr(0) {}

    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
        {
            rp.m_pntr->addReference();
        }
        m_pntr = rp.m_pntr;
    }

    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    __forceinline void operator=(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
        {
            rp.m_pntr->addReference();
        }
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }

    T* m_pntr;
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }

    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline hkResult _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            const int cap2 = 2 * capacity;
            const int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
        return HK_SUCCESS;
    }

    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            t[i].~T();
    }

    static __forceinline void constructWithArray(T* t, int n, const T* tcopy)
    {
        for (int i = 0; i < n; ++i)
            new (reinterpret_cast<hkPlacementNewArg*>(t + i)) T(tcopy[i]);
    }

protected:
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<false>)
    {
        const int oldSize = m_size;
        const int newSize = a.getSize();
        const int copiedSize = newSize > oldSize ? oldSize : newSize;
        _reserve(alloc, newSize);
        destruct(m_data + newSize, oldSize - newSize);
        copy(m_data, a.m_data, copiedSize);
        constructWithArray(m_data + copiedSize, newSize - copiedSize, a.m_data + copiedSize);
        m_size = newSize;
        return *this;
    }

public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline hkArray() {}

    __forceinline hkArray(const hkArray& a) : hkArrayBase<T>()
    {
        int n = a.getSize();
        const int size = n;
        T* p = n ? Allocator::get(this).template _bufAlloc<T>(n) : 0;
        this->m_data = p;
        this->m_size = size;
        this->m_capacityAndFlags = n ? n : int(hkArrayBase<T>::DONT_DEALLOCATE_FLAG);
        hkArrayBase<T>::constructWithArray(p, size, a.m_data);
    }

    __forceinline ~hkArray()
    {
        hkArrayBase<T>::destruct(this->m_data, this->m_size);
        this->m_size = 0;
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get(this).bufFree(this->m_data, this->getCapacity() * int(sizeof(T)));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    // Assigns a's elements (see hkArrayBase::copyFromArray).
    // src: PC_PDB_2019 0x141ee9780
    hkArray& operator=(const hkArray& a)
    {
        this->copyFromArray(Allocator::get(this), a, hkTrait::TraitBool<false>());
        return *this;
    }
};

class hkVector4f
{
public:
    hkVector4f() {}
    hkVector4f(const hkVector4f& v) { m_quad = v.m_quad; }
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

class hkQuaternionf
{
public:
    hkQuaternionf() {}
    hkQuaternionf(const hkQuaternionf& q) : m_vec(q.m_vec) {}
    void operator=(const hkQuaternionf& q) { m_vec = q.m_vec; }

    hkVector4f m_vec;
};

class hkBool
{
public:
    char m_bool;
};

class hkbKeyframeBonesModifier
{
public:
    struct KeyframeInfo
    {
        hkVector4f m_keyframedPosition;
        hkQuaternionf m_keyframedRotation;
        short m_boneIndex;
        hkBool m_isValid;
    };
};

template hkArray<hkbKeyframeBonesModifier::KeyframeInfo, hkContainerHeapAllocator>& hkArray<hkbKeyframeBonesModifier::KeyframeInfo, hkContainerHeapAllocator>::operator=(const hkArray<hkbKeyframeBonesModifier::KeyframeInfo, hkContainerHeapAllocator>& a);
}   // namespace ns_hkArray_operator_assign_hkbKeyframeBonesModifier

// @f4 0x141ee98f0
namespace ns_hkbKeyframeBonesModifier_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbKeyframeBonesModifier_dtor(void* self);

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
    hkbKeyframeBonesModifier_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x70 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbKeyframeBonesModifier_scalar_deleting_dtor

// @f4 0x141ee9950
namespace ns_hkArrayBase_hkbKeyframeBonesModifier_KeyframeInfo_clearAndDeallocate {
// src: PC_PDB_2019 0x141ee9950

struct hkMemoryAllocator {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target(hkArrayBase* self, hkMemoryAllocator* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 48u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace ns_hkArrayBase_hkbKeyframeBonesModifier_KeyframeInfo_clearAndDeallocate

// @f4 0x141ee99a0
namespace ns_hkArrayBase_hkbKeyframeBonesModifier_KeyframeInfo_reserve {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[48];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141ee99a0
template <>
hkResult hkArrayBase<Elem>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_hkbKeyframeBonesModifier_KeyframeInfo_reserve

// @f4 0x141ee9a00
namespace ns_hkArray_clearAndDeallocate_hkbKeyframeBonesModifier {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141ee9a00)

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
}   // namespace ns_hkArray_clearAndDeallocate_hkbKeyframeBonesModifier

// @f4 0x141ee9aa0
namespace ns_hkArrayBase_hkbKeyframeBonesModifier_KeyframeInfo_copyFromArray {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int32_t numBytes) = 0;
    virtual void blockFree(void* p, int32_t numBytes) = 0;
    virtual void* bufAlloc(int32_t& reqNumBytesInOut) = 0;
    virtual void bufFree(void* p, int32_t numBytes) = 0;
};

struct hkResult {
    int32_t m_enum;
    hkResult() {}
};

struct hkArrayUtil {
    static hkResult __cdecl _reserve(hkMemoryAllocator& a, void* array, int32_t reqElem, int32_t sizeElem);
};

class hkStringPtr {
public:
    const char* m_stringAndFlag;
    hkStringPtr();
    hkStringPtr(const hkStringPtr& other);
    ~hkStringPtr();
    hkStringPtr& operator=(const hkStringPtr& other);
};

namespace hkTrait {
template <bool B>
struct TraitBool {};
}

template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    static __forceinline void destruct(T* p, int32_t n)
    {
        for (int32_t i = n - 1; i >= 0; --i) {
            p[i].~T();
        }
    }

    static __forceinline void copy(T* dst, const T* src, int32_t n)
    {
        for (int32_t i = 0; i < n; ++i) {
            dst[i] = src[i];
        }
    }

    static __forceinline void construct(T* dst, const T* src, int32_t n)
    {
        for (int32_t i = 0; i < n; ++i) {
            new (&dst[i]) T(src[i]);
        }
    }

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& a, const hkArrayBase& other, hkTrait::TraitBool<false>);
    hkArrayBase& copyFromArray(hkMemoryAllocator& a, const hkArrayBase& other, hkTrait::TraitBool<true>);
};

struct __declspec(align(16)) hkVector4f {
    __m128 m_quad;
    __forceinline hkVector4f() {}
    __forceinline hkVector4f(const hkVector4f& r) : m_quad(r.m_quad) {}
    __forceinline hkVector4f& operator=(const hkVector4f& r) { m_quad = r.m_quad; return *this; }
};
class hkbKeyframeBonesModifier {
public:
    struct __declspec(align(16)) KeyframeInfo {
        hkVector4f m_keyframedPosition;
        hkVector4f m_keyframedRotation;
        int16_t m_boneIndex;
        uint8_t m_isValid;
    };
};

// src: PC_PDB_2019 0x141ee9aa0
template <>
hkArrayBase<hkbKeyframeBonesModifier::KeyframeInfo>&
hkArrayBase<hkbKeyframeBonesModifier::KeyframeInfo>::copyFromArray(
    hkMemoryAllocator& a,
    const hkArrayBase<hkbKeyframeBonesModifier::KeyframeInfo>& other,
    hkTrait::TraitBool<false>)
{
    int32_t oldSize = m_size;
    int32_t newSize = other.m_size;
    int32_t common = (newSize > oldSize) ? oldSize : newSize;
    int32_t cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int32_t cap2 = 2 * cap;
        int32_t nextCap = (newSize < cap2) ? cap2 : newSize;
        hkArrayUtil::_reserve(a, this, nextCap, sizeof(hkbKeyframeBonesModifier::KeyframeInfo));
    }
    destruct(m_data + newSize, oldSize - newSize);
    copy(m_data, other.m_data, common);
    construct(m_data + common, other.m_data + common, newSize - common);
    m_size = newSize;
    return *this;
}
}   // namespace ns_hkArrayBase_hkbKeyframeBonesModifier_KeyframeInfo_copyFromArray
