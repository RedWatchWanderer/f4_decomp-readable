// Functions of bshavok/BSClothExtraData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>

// @f4 0x141da7c30
namespace ns_lambda_044ceb00_operator_call {
extern void* hkContainerHeapAllocator_s_alloc;

void* hclClothData_staticClass(void* obj);
void hkArrayUtil_reserveMore(void* alloc, void* arr, int32_t elemSize);
void hkStringPtr_ctor_hkStringPtr(void* dst, const void* src);
void hkStringPtr_dtor(void* str);

struct RefObj {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void DeleteThis(); // +0x18

    volatile long m_refAndFlags; // +0x08 (low 16 = refcount, high 16 = memSizeAndFlags)

    __forceinline void addReference() {
        if (*((uint16_t*)&m_refAndFlags + 1) != 0) {
            long cur, next;
            do {
                cur = m_refAndFlags;
                next = cur ^ (((cur + 1) ^ cur) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_refAndFlags, next, cur) != cur);
        }
    }

    __forceinline void removeReference() {
        if (*((uint16_t*)&m_refAndFlags + 1) != 0) {
            long cur, next;
            do {
                cur = m_refAndFlags;
                next = cur ^ (((cur - 1) ^ cur) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_refAndFlags, next, cur) != cur);
            if ((uint16_t)next == 0) {
                DeleteThis();
            }
        }
    }
};

struct Str {
    void* ptr;
    __forceinline Str() {}
    __forceinline Str(const Str& o) { hkStringPtr_ctor_hkStringPtr(this, &o); }
    __forceinline ~Str() { hkStringPtr_dtor(this); }
};

struct RefPtr {
    RefObj* ptr;
    __forceinline RefPtr() {}
    __forceinline RefPtr(const RefPtr& o) {
        if (o.ptr) o.ptr->addReference();
        ptr = o.ptr;
    }
    __forceinline ~RefPtr() {
        if (ptr) ptr->removeReference();
        ptr = 0;
    }
};

struct Entry {
    Str a;
    Str b;
    RefPtr ref;
    __forceinline Entry() {}
    __forceinline Entry(const Entry& o) : a(o.a), b(o.b), ref(o.ref) {}
    __forceinline ~Entry() {}
};

Entry* hkRootLevelContainer_NamedVariant_ctor_char_void_hkClass(Entry* dst, void* p1, void* p2, void* p3);

struct Arr {
    Entry* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

struct Ctx {
    Arr* arr;
};

int32_t lambda_044ceb00_operator_call(Ctx* ctx, void* arg)
{
    void* name = hclClothData_staticClass(ctx);
    Entry tmp;
    Entry* src = hkRootLevelContainer_NamedVariant_ctor_char_void_hkClass(&tmp, 0, arg, name);
    Arr* arr = ctx->arr;
    if (arr->m_size == (arr->m_capacityAndFlags & 0x3FFFFFFF)) {
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, arr, sizeof(Entry));
    }
    Entry* dst = &arr->m_data[arr->m_size];
    if (dst) {
        new (dst) Entry(*src);
    }
    arr->m_size++;
    return 1;
}
}   // namespace ns_lambda_044ceb00_operator_call

// @f4 0x141da7d80
namespace ns_lambda_aad48b3b_operator_call {
extern void* hkContainerHeapAllocator_s_alloc;

void* hkaSkeleton_staticClass(void* obj);
void hkArrayUtil_reserveMore(void* alloc, void* arr, int32_t elemSize);
void hkStringPtr_ctor_hkStringPtr(void* dst, const void* src);
void hkStringPtr_dtor(void* str);

struct RefObj {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void DeleteThis(); // +0x18

    volatile long m_refAndFlags; // +0x08 (low 16 = refcount, high 16 = memSizeAndFlags)

    __forceinline void addReference() {
        if (*((uint16_t*)&m_refAndFlags + 1) != 0) {
            long cur, next;
            do {
                cur = m_refAndFlags;
                next = cur ^ (((cur + 1) ^ cur) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_refAndFlags, next, cur) != cur);
        }
    }

    __forceinline void removeReference() {
        if (*((uint16_t*)&m_refAndFlags + 1) != 0) {
            long cur, next;
            do {
                cur = m_refAndFlags;
                next = cur ^ (((cur - 1) ^ cur) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_refAndFlags, next, cur) != cur);
            if ((uint16_t)next == 0) {
                DeleteThis();
            }
        }
    }
};

struct Str {
    void* ptr;
    __forceinline Str() {}
    __forceinline Str(const Str& o) { hkStringPtr_ctor_hkStringPtr(this, &o); }
    __forceinline ~Str() { hkStringPtr_dtor(this); }
};

struct RefPtr {
    RefObj* ptr;
    __forceinline RefPtr() {}
    __forceinline RefPtr(const RefPtr& o) {
        if (o.ptr) o.ptr->addReference();
        ptr = o.ptr;
    }
    __forceinline ~RefPtr() {
        if (ptr) ptr->removeReference();
        ptr = 0;
    }
};

struct Entry {
    Str a;
    Str b;
    RefPtr ref;
    __forceinline Entry() {}
    __forceinline Entry(const Entry& o) : a(o.a), b(o.b), ref(o.ref) {}
    __forceinline ~Entry() {}
};

Entry* hkRootLevelContainer_NamedVariant_ctor_char_void_hkClass(Entry* dst, void* p1, void* p2, void* p3);

struct Arr {
    Entry* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

struct Ctx {
    Arr* arr;
};

int32_t lambda_aad48b3b_operator_call(Ctx* ctx, void* arg)
{
    void* name = hkaSkeleton_staticClass(ctx);
    Entry tmp;
    Entry* src = hkRootLevelContainer_NamedVariant_ctor_char_void_hkClass(&tmp, 0, arg, name);
    Arr* arr = ctx->arr;
    if (arr->m_size == (arr->m_capacityAndFlags & 0x3FFFFFFF)) {
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, arr, sizeof(Entry));
    }
    Entry* dst = &arr->m_data[arr->m_size];
    if (dst) {
        new (dst) Entry(*src);
    }
    arr->m_size++;
    return 1;
}
}   // namespace ns_lambda_aad48b3b_operator_call

// @f4 0x141daaa60
namespace ns_hkArrayBase_hkRootLevelContainer_NamedVariant_pushBack {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    __forceinline void addReference() const
    {
        if (m_memSizeAndFlags != 0)
        {
            long oldValue;
            long newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (oldValue & 0xffff0000) | ((oldValue + 1) & 0x0000ffff);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    union
    {
        mutable volatile long m_memSizeAndRefCount;
        struct
        {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

template <class TYPE>
class hkRefPtr
{
public:
    __forceinline hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        m_pntr = rp.m_pntr;
    }

    TYPE* m_pntr;
};

class hkRefVariant : public hkRefPtr<hkReferencedObject>
{
};

class hkStringPtr
{
public:
    hkStringPtr(const hkStringPtr& strRef);

    const char* m_stringAndFlag;
};

class hkRootLevelContainer
{
public:
    class NamedVariant
    {
    public:
        __forceinline NamedVariant(const NamedVariant& other)
            : m_name(other.m_name), m_className(other.m_className), m_variant(other.m_variant)
        {
        }

        hkStringPtr m_name;
        hkStringPtr m_className;
        hkRefVariant m_variant;
    };
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template <typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff
    };

    int getCapacity() const { return m_capacityAndFlags & static_cast<int>(CAPACITY_MASK); }
    void _pushBack(hkMemoryAllocator& alloc, const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141daaa60
template <>
void hkArrayBase<hkRootLevelContainer::NamedVariant>::_pushBack(hkMemoryAllocator& alloc,
                                                               const hkRootLevelContainer::NamedVariant& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, sizeof(hkRootLevelContainer::NamedVariant));
    new (&m_data[m_size]) hkRootLevelContainer::NamedVariant(t);
    m_size++;
}
}   // namespace ns_hkArrayBase_hkRootLevelContainer_NamedVariant_pushBack
