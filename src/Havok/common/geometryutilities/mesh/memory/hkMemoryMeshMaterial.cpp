// Functions of Havok/common/geometryutilities/mesh/memory/hkMemoryMeshMaterial in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <cstdint>
#include <new>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>

// @f4 0x141f59970
namespace ns_hkMemoryMeshMaterial_ctor_char {
extern __m128 g_vectorfConstants_3_m128_f32_0;
extern __m128 g_vectorfConstants_32_m128_f32_0;
extern "C" {
    extern void* hkMemoryMeshMaterial_vftable[];
}

void hkStringPtr_ctor_char(void* base);

struct BaseSubobject
{
    uint64_t unk00;
};

struct MeshMaterial
{
    void* vtable;
    uint32_t unk08;
    uint32_t unk0c;
    BaseSubobject base;
    uint64_t unk18;
    uint32_t unk20;
    uint32_t unk24;
    uint64_t unk28;
    __m128 unk30;
    __m128 unk40;
    __m128 unk50;
    __m128 unk60;
    uint64_t unk70;
    uint64_t unk78;
};

MeshMaterial* hkMemoryMeshMaterial_ctor_char(MeshMaterial* material)
{
    material->vtable = hkMemoryMeshMaterial_vftable;
    material->unk08 = 0xffff0001;
    hkStringPtr_ctor_char(&material->base);
    material->unk24 = 0x80000000;
    memset(&material->unk18, 0, 8);
    material->unk20 = 0;
    memset(&material->unk70, 0, 8);
    memset(&material->unk78, 0, 8);
    material->unk30 = g_vectorfConstants_3_m128_f32_0;
    material->unk40 = g_vectorfConstants_32_m128_f32_0;
    material->unk50 = g_vectorfConstants_32_m128_f32_0;
    material->unk60 = _mm_setzero_ps();
    return material;
}
}   // namespace ns_hkMemoryMeshMaterial_ctor_char

// @f4 0x141f59b10
namespace ns_hkMemoryMeshMaterial_operator_assign {
// Assigning a memory mesh material: name, colors, displacement and tessellation settings, then the texture list
// is emptied and refilled with the source's textures.

// The container heap allocator's static instance (hkContainerHeapAllocator::s_alloc) is not in the symbol map, so the
// arrays reach it through its placeholder. The allocator only decides where memory comes from; the arrays are the
// SDK's hkArray.
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct ContainerHeap
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

class hkMeshTexture : public hkReferencedObject
{
};

class hkMeshMaterial : public hkReferencedObject
{
};

class hkMemoryMeshMaterial : public hkMeshMaterial
{
public:
    hkMemoryMeshMaterial& operator=(const hkMemoryMeshMaterial& other);

    hkStringPtr m_materialName;
    hkArray<hkRefPtr<hkMeshTexture>, ContainerHeap> m_textures;
    hkVector4f m_diffuseColor;
    hkVector4f m_ambientColor;
    hkVector4f m_specularColor;
    hkVector4f m_emissiveColor;
    hkUlong m_userData;
    hkReal m_tesselationFactor;
    hkReal m_displacementAmount;
};

// src: PC_PDB_2019 0x141f59b10
hkMemoryMeshMaterial& hkMemoryMeshMaterial::operator=(const hkMemoryMeshMaterial& other)
{
    m_materialName = other.m_materialName;
    m_diffuseColor = other.m_diffuseColor;
    m_ambientColor = other.m_ambientColor;
    m_specularColor = other.m_specularColor;
    m_emissiveColor = other.m_emissiveColor;
    m_displacementAmount = other.m_displacementAmount;
    m_tesselationFactor = other.m_tesselationFactor;

    m_textures.setSize(0);
    m_textures.append(other.m_textures);
    return *this;
}
}   // namespace ns_hkMemoryMeshMaterial_operator_assign

// @f4 0x141f59c70
namespace ns_hkMemoryMeshMaterial_createCompatibleVertexFormat {
struct Object;

struct Object
{
    int m0; // +0x0
};

void hkVertexFormat_operator_assign(void*, void*, void*, void*);

void* hkMemoryMeshMaterial_createCompatibleVertexFormat(void* apArg1, Object* apArg2, void* apArg3, void* apArg4)
{
    hkVertexFormat_operator_assign(apArg4, apArg3, apArg3, apArg4);
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace ns_hkMemoryMeshMaterial_createCompatibleVertexFormat

// @f4 0x141f59ca0
namespace ns_hkMemoryMeshMaterial_createCompatibleVertexBuffer {
struct Obj
{
    unsigned __int64 m_data;
    unsigned short m_low;
    unsigned short m_state;
};

// src: PC_PDB_2019 0x141f59ca0
Obj* hkMemoryMeshMaterial_createCompatibleVertexBuffer(void* self, Obj* value)
{
    if (value->m_state != 0)
    {
        long* counter = (long*)&value->m_low;
        unsigned long expected;
        unsigned long desired;
        do
        {
            expected = *(unsigned long*)counter;
            unsigned long mixed = (expected + 1) ^ expected;
            desired = (mixed & 0xffff) ^ expected;
        } while (_InterlockedCompareExchange(counter, (long)desired, (long)expected) != (long)expected);
    }
    return value;
}
}   // namespace ns_hkMemoryMeshMaterial_createCompatibleVertexBuffer

// @f4 0x141f59ce0
namespace ns_hkMemoryMeshMaterial_isCompatible {
typedef uint64_t (*Callback1R)(uint64_t);
extern uint8_t hkMemoryMeshVertexBufferClass[];
extern void hkClass_equals(uint64_t, uint64_t);

void hkMemoryMeshMaterial_isCompatible(uint64_t argument1,int64_t *argument2)
{
  uint64_t value1;

  value1 = ((Callback1R)(*(uint64_t *)(*argument2 + 0x10)))((uint64_t)(argument2));
  hkClass_equals((uint64_t)(hkMemoryMeshVertexBufferClass), (uint64_t)(value1));
  return;
}
}   // namespace ns_hkMemoryMeshMaterial_isCompatible

// @f4 0x141f59e50
namespace ns_hkMemoryMeshMaterial_setName {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void hkStringPtr_operator_assign_char(void*);

void hkMemoryMeshMaterial_setName(Object* apArg1)
{
    hkStringPtr_operator_assign_char(&apArg1->m10);
}
}   // namespace ns_hkMemoryMeshMaterial_setName

// @f4 0x141f59e60
namespace ns_hkMemoryMeshMaterial_getName {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

uint64_t hkMemoryMeshMaterial_getName(UnkObject* obj)
{
    return obj->unk10 & ~(uint64_t)1;
}
}   // namespace ns_hkMemoryMeshMaterial_getName

// @f4 0x141f59e70
namespace ns_hkMemoryMeshMaterial_getNumTextures {
// src: PC_PDB_2019 0x141f59e70
class hkMemoryMeshMaterial {
public:
    virtual int getNumTextures() const;
};

int hkMemoryMeshMaterial::getNumTextures() const
{
    return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 0x20);
}
}   // namespace ns_hkMemoryMeshMaterial_getNumTextures

// @f4 0x141f59e80
namespace ns_hkMemoryMeshMaterial_getTexture {
struct TableHolder
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void** items;
};

void* hkMemoryMeshMaterial_getTexture(TableHolder* holder, int index)
{
    return holder->items[index];
}
}   // namespace ns_hkMemoryMeshMaterial_getTexture

// @f4 0x141f59ea0
namespace ns_hkMemoryMeshMaterial_addTexture {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint64_t hkMemoryMeshMaterial_reserveTextureSlot(void);

void hkMemoryMeshMaterial_addTexture(int64_t *argument1,uint64_t argument2)
{
  uint32_t value1;

  value1 = (uint32_t)hkMemoryMeshMaterial_reserveTextureSlot();
                     ((Callback3V)(*(uint64_t *)(*argument1 + 0x68)))((uint64_t)(argument1), (uint64_t)(value1), (uint64_t)(argument2));
  return;
}
}   // namespace ns_hkMemoryMeshMaterial_addTexture

// @f4 0x141f59ee0
namespace ns_hkMemoryMeshMaterial_setTexture {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

struct Object2
{
    void* m0; // +0x0
};

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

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

void hkMemoryMeshMaterial_setTexture(Object* apArg1, int apArg2, void* apArg3)
{
    Object2* value3 = (Object2*)((uint8_t*)apArg1->m18 + (__int64)apArg2 * 8);
    if (apArg3 != 0)
    {
        void* value2 = (uint8_t*)apArg1->m18 + (__int64)apArg2 * 8;
        HkAddReference(apArg3);
        value3 = (Object2*)value2;
    }
    if (value3->m0 != 0)
    {
        HkRemoveReference(value3->m0);
    }
    value3->m0 = apArg3;
}
}   // namespace ns_hkMemoryMeshMaterial_setTexture

// @f4 0x141f59f80
namespace ns_hkMemoryMeshMaterial_getColors {
struct Matrix
{
    uint8_t unk00[0x30];
    __m128 row0;
    __m128 row1;
    __m128 row2;
    __m128 row3;
};

void hkMemoryMeshMaterial_getColors(const Matrix* src, __m128* out0, __m128* out1, __m128* out2, __m128* out3)
{
    *out0 = src->row0;
    *out1 = src->row1;
    *out2 = src->row2;
    *out3 = src->row3;
}
}   // namespace ns_hkMemoryMeshMaterial_getColors

// @f4 0x141f59fb0
namespace ns_hkMemoryMeshMaterial_setColors {
struct Target {
    uint8_t unk00[0x30];
    __m128 a;
    __m128 b;
    __m128 c;
    __m128 d;
};

void hkMemoryMeshMaterial_setColors(Target* target, const __m128* a, const __m128* b,
                   const __m128* c, const __m128* d)
{
    target->a = *a;
    target->b = *b;
    target->c = *c;
    target->d = *d;
}
}   // namespace ns_hkMemoryMeshMaterial_setColors

// @f4 0x141f5a1f0
namespace ns_hkArrayUtil_constructWithArray_hkRefPtr_hkMeshTexture {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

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

class hkBool
{
public:
    char m_bool;
};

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
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
        {
            rp.m_pntr->addReference();
        }
        m_pntr = rp.m_pntr;
    }

    T* m_pntr;
};

class hkMeshTexture : public hkReferencedObject
{
};

class hkArrayUtil
{
public:
    // Copy-constructs n objects in place from tcopy[0..n).
    // src: PC_PDB_2019 0x141f5a1f0
    template<typename T>
    static void constructWithArray(T* t, int n, const T* tcopy, hkTrait::TraitBool<false>)
    {
        for (int i = 0; i < n; ++i)
        {
            new (reinterpret_cast<hkPlacementNewArg*>(t + i)) T(tcopy[i]);
        }
    }
};

template void hkArrayUtil::constructWithArray<hkRefPtr<hkMeshTexture>>(hkRefPtr<hkMeshTexture>* t, int n, const hkRefPtr<hkMeshTexture>* tcopy, hkTrait::TraitBool<false>);
}   // namespace ns_hkArrayUtil_constructWithArray_hkRefPtr_hkMeshTexture

// @f4 0x141f5a2b0
namespace ns_hkArrayUtil_destruct_hkRefPtr_hkMeshTexture {
// hkArrayUtil_destruct_hkRefPtr_hkMeshTexture: destroys a run of reference-counted object pointers from the last to the first, releasing each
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
    static void hkArrayUtil_destruct_hkRefPtr_hkMeshTexture(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            static_cast<T*>(t)[i].~T();
    }
};

template void hkArrayUtil::hkArrayUtil_destruct_hkRefPtr_hkMeshTexture<hkRefPtr<hkReferencedObject> >(hkRefPtr<hkReferencedObject>* t, int n);
}   // namespace ns_hkArrayUtil_destruct_hkRefPtr_hkMeshTexture

// @f4 0x141f5a480
namespace ns_hkArray_hkRefPtr_hkMeshTexture_hkContainerHeapAllocator_dtor {
// Havok array of reference-counted pointers: releases every element, newest first, then frees the
// buffer unless the array does not own it.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject() const;

    void removeReference() const
    {
        if ((m_memSizeAndRefCount >> 16) & 0xffff)
        {
            long expected;
            long desired;
            do
            {
                expected = m_memSizeAndRefCount;
                desired = (expected & ~0xffff) | ((expected - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, desired, expected) != expected);
            if ((desired & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    mutable long m_memSizeAndRefCount;
};

template <class T>
class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

// A reference to any referenced object (it also keeps its class, not used here).
class hkRefVariant : public hkRefPtr<hkReferencedObject>
{
};

namespace hkArrayUtil
{
// Destroys n elements, last first.
template <class T>
__forceinline void destruct(T* ptr, int numElements)
{
    for (int i = numElements - 1; i >= 0; --i)
        ptr[i].~T();
}
}

template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray();

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void clearAndDeallocate();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

class hkMeshTexture : public hkReferencedObject
{
};

// src: PC_PDB_2019 0x141f5a480
template <>
hkArray<hkRefPtr<hkMeshTexture>, hkContainerHeapAllocator>::~hkArray()
{
    clearAndDeallocate();
}
}   // namespace ns_hkArray_hkRefPtr_hkMeshTexture_hkContainerHeapAllocator_dtor

// @f4 0x141f5a560
namespace ns_hkRefPtr_hkMeshTexture_dtor {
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
}   // namespace ns_hkRefPtr_hkMeshTexture_dtor

// @f4 0x141f5a5e0
namespace ns_hkMemoryMeshMaterial_operator_delete {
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

void hkMemoryMeshMaterial_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkMemoryMeshMaterial_operator_delete

// @f4 0x141f5a630
namespace ns_hkMeshMaterial_operator_delete {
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

void hkMeshMaterial_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkMeshMaterial_operator_delete

// @f4 0x141f5a680
namespace ns_hkRefPtr_hkMeshTexture_operator_assign {
class hkReferencedObject {
public:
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

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141f5a680
template <>
void hkRefPtr<Obj>::operator=(Obj* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkMeshTexture_operator_assign

// @f4 0x141f5a750
namespace ns_hkRefPtr_hkMeshTexture_scalar_deleting_dtor {
// src: PC_PDB_2019 0x141f5a750

struct hkRefObj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void destroy();
    union {
        struct {
            uint16_t refCount;
            uint16_t memSizeAndFlags;
        };
        long combined;
    };

    void removeReference() {
        if (memSizeAndFlags != 0) {
            for (;;) {
                long oldVal = combined;
                long newVal = (oldVal & 0xFFFF0000) | ((oldVal - 1) & 0xFFFF);
                if (_InterlockedCompareExchange(&combined, newVal, oldVal) == oldVal) {
                    if (static_cast<uint16_t>(newVal) == 0) {
                        destroy();
                    }
                    break;
                }
            }
        }
    }
};

struct hkRefPtr {
    hkRefObj* m_pntr;
};

hkRefPtr* target(hkRefPtr* self) {
    if (self->m_pntr) {
        self->m_pntr->removeReference();
    }
    self->m_pntr = nullptr;
    return self;
}
}   // namespace ns_hkRefPtr_hkMeshTexture_scalar_deleting_dtor

// @f4 0x141f5a7c0
namespace ns_hkMemoryMeshMaterial_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkMemoryMeshMaterial_dtor(void* self);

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
    hkMemoryMeshMaterial_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x80 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkMemoryMeshMaterial_scalar_deleting_dtor

// @f4 0x141f5a820
namespace ns_hkMeshMaterial_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

struct hkMemoryRouter {
    uint8_t pad00[0x58];
    hkMemoryAllocator* m_heap;
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class hkMeshMaterial : public hkReferencedObject {};

// src: PC_PDB_2019 0x141f5a820
void* hkMeshMaterial_scalar_deleting_dtor(hkMeshMaterial* self, unsigned int flags) {
    self->hkBaseObject::~hkBaseObject();
    if (flags & 1) {
        int size = (self->m_memSizeAndFlags == 0xFFFF)
                       ? static_cast<int>(sizeof(hkMeshMaterial))
                       : static_cast<int>(self->m_memSizeAndFlags);
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->m_heap->blockFree(self, size);
    }
    return self;
}
}   // namespace ns_hkMeshMaterial_scalar_deleting_dtor

// @f4 0x141f5a950
namespace ns_hkArrayBase_hkRefPtr_hkMeshTexture_clearAndDeallocate {
struct hkReferencedObject {
    virtual void dtor() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void deleteThis() const = 0;
    union {
        long m_refCountAndSize;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

struct hkRefPtr {
    const hkReferencedObject* m_pntr;
    ~hkRefPtr() {
        const hkReferencedObject* p = m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((short)nextVal == 0) {
                p->deleteThis();
            }
        }
        m_pntr = 0;
    }
};

struct hkMemoryAllocator {
    virtual void f00() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void f18() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct hkArrayBase {
    hkRefPtr* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141f5a950
void hkArrayBase::_clearAndDeallocate(hkMemoryAllocator& alloc) {
    hkRefPtr* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr();
    }
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        alloc.bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(hkRefPtr));
    }
    m_data = 0;
    m_capacityAndFlags = (int)0x80000000;
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkMeshTexture_clearAndDeallocate

// @f4 0x141f5aa20
namespace ns_hkArrayBase_hkRefPtr_hkMeshTexture_insertAt_hkMemoryMeshMaterial {
// src: PC_PDB_2019 0x141f5aa20

class hkMemoryAllocator;
class hkMeshTexture;

// A counted reference to an engine object.
template <class T>
class hkRefPtr
{
public:
    T* m_pntr; // 0x00
};

// The engine's dynamic array base: the storage, its size and its capacity with
// flags.
template <class T>
class hkArrayBase
{
public:
    void _insertAt(hkMemoryAllocator& alloc, int i, T const& t);
    void _insertAt(hkMemoryAllocator& alloc, int i, T const* t, int count);

private:
    T* m_data;              // 0x00
    int m_size;             // 0x08
    int m_capacityAndFlags; // 0x0c
};

// Inserts one element: the reference overload forwards to the counted one.
template <class T>
void hkArrayBase<T>::_insertAt(hkMemoryAllocator& alloc, int i, T const& t)
{
    _insertAt(alloc, i, &t, 1);
}

template void hkArrayBase<hkRefPtr<hkMeshTexture> >::_insertAt(hkMemoryAllocator& alloc, int i,
                                                               hkRefPtr<hkMeshTexture> const& t);
}   // namespace ns_hkArrayBase_hkRefPtr_hkMeshTexture_insertAt_hkMemoryMeshMaterial

// @f4 0x141f5aa40
namespace ns_hkArrayBase_hkRefPtr_hkMeshTexture_insertAt_hkMemoryMeshMaterial_2 {
// src: PC_PDB_2019 0x141f5aa40
// hkArrayBase<hkRefPtr<hkMeshTexture>>::_insertAt
// Inserts count elements at the given index through the splice path.

class hkMemoryAllocator
{
};

class hkMeshTexture;

template <class T>
class hkRefPtr
{
};

template <class T>
class hkArrayBase
{
public:
	void _insertAt(hkMemoryAllocator& alloc, int i, T const* t, int count);
	void _spliceInto(hkMemoryAllocator& alloc, int i, int front, T const* t, int count);
};

template <class T>
void hkArrayBase<T>::_insertAt(hkMemoryAllocator& alloc, int i, T const* t, int count)
{
	_spliceInto(alloc, i, 0, t, count);
}

template void hkArrayBase<hkRefPtr<hkMeshTexture>>::_insertAt(hkMemoryAllocator& alloc, int i, hkRefPtr<hkMeshTexture> const* t, int count);
}   // namespace ns_hkArrayBase_hkRefPtr_hkMeshTexture_insertAt_hkMemoryMeshMaterial_2

// @f4 0x141f5aa60
namespace ns_hkArrayBase_hkRefPtr_hkMeshTexture_reserve {
struct HashSlot;
struct HashTable;

struct LocalHashSlot
{
    uint32_t value;
};

struct LocalHashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot*,void*,HashTable*,int,int);

LocalHashSlot* hkArrayBase_hkRefPtr_hkMeshTexture_reserve(LocalHashTable* table, LocalHashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot*)slot, key, (HashTable*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkMeshTexture_reserve

// @f4 0x141f5aab0
namespace ns_hkArrayBase_hkRefPtr_hkMeshTexture_setSize_hkMemoryMeshMaterial {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares this HK_FORCE_INLINE.)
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

    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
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

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Resizes to n elements, destroying removed ones and default-constructing new ones.
    // src: PC_PDB_2019 0x141f5aab0
    void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkVector4f
{
public:
    __m128 m_quad;
};

struct hkBool
{
    char m_bool;
};

class hkbEventPayload : public hkReferencedObject
{
};

class hkbEventBase
{
public:
    int                       m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
};

class hkMeshTexture : public hkReferencedObject
{
};

template void hkArrayBase<hkRefPtr<hkMeshTexture> >::_setSize(hkMemoryAllocator& alloc, int n);
}   // namespace ns_hkArrayBase_hkRefPtr_hkMeshTexture_setSize_hkMemoryMeshMaterial

// @f4 0x141f5aba0
namespace ns_hkArrayBase_hkRefPtr_hkMeshTexture_setSize_hkMemoryMeshMaterial_2 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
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

    hkRefPtr(const hkRefPtr& rp)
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

    T* m_pntr;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T(tcopy);
        }
    }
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

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Resizes to n elements, destroying removed ones and copy-constructing new ones from fill.
    // src: PC_PDB_2019 0x141f5aba0
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::constructWithCopy(m_data + m_size, n - m_size, fill);
        m_size = n;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkVector4f
{
public:
    __m128 m_quad;
};

struct hkBool
{
    char m_bool;
};

class hkbEventPayload : public hkReferencedObject
{
};

class hkbEventBase
{
public:
    int                       m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
};

class hkMeshTexture : public hkReferencedObject
{
};

template void hkArrayBase<hkRefPtr<hkMeshTexture> >::_setSize(hkMemoryAllocator& alloc, int n, const hkRefPtr<hkMeshTexture>& fill);
}   // namespace ns_hkArrayBase_hkRefPtr_hkMeshTexture_setSize_hkMemoryMeshMaterial_2

// @f4 0x141f5ae90
namespace ns_hkArrayBase_hkRefPtr_hkMeshTexture_clear {
struct hkReferencedObject {
    virtual void dtor() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void deleteThis() const = 0;
    union {
        long m_refCountAndSize;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

struct hkRefPtr {
    const hkReferencedObject* m_pntr;
    ~hkRefPtr() {
        const hkReferencedObject* p = m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((short)nextVal == 0) {
                p->deleteThis();
            }
        }
        m_pntr = 0;
    }
};

struct hkArrayBase {
    hkRefPtr* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clear();
};

// src: PC_PDB_2019 0x141f5ae90
void hkArrayBase::clear() {
    hkRefPtr* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr();
    }
    m_size = 0;
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkMeshTexture_clear

// @f4 0x141f5af40
namespace ns_hkArray_clearAndDeallocate_hkMeshTexture {
// Havok array of reference-counted pointers: releases every element, newest first, then frees the
// buffer unless the array does not own it.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject() const;

    void removeReference() const
    {
        if ((m_memSizeAndRefCount >> 16) & 0xffff)
        {
            long expected;
            long desired;
            do
            {
                expected = m_memSizeAndRefCount;
                desired = (expected & ~0xffff) | ((expected - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, desired, expected) != expected);
            if ((desired & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    mutable long m_memSizeAndRefCount;
};

template <class T>
class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

// A reference to any referenced object (it also keeps its class, not used here).
class hkRefVariant : public hkRefPtr<hkReferencedObject>
{
};

namespace hkArrayUtil
{
// Destroys n elements, last first.
template <class T>
__forceinline void destruct(T* ptr, int numElements)
{
    for (int i = numElements - 1; i >= 0; --i)
        ptr[i].~T();
}
}

template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray();

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void clearAndDeallocate();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

class hkMeshTexture : public hkReferencedObject
{
};

// src: PC_PDB_2019 0x141f5af40
template <>
void hkArray<hkRefPtr<hkMeshTexture>, hkContainerHeapAllocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(hkRefPtr<hkMeshTexture>));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkMeshTexture

// @f4 0x141f5b020
namespace ns_hkMemoryMeshMaterial_getClassType {
extern unsigned char hkMemoryMeshMaterialClass[];

void* hkMemoryMeshMaterial_getClassType()
{
    return hkMemoryMeshMaterialClass;
}
}   // namespace ns_hkMemoryMeshMaterial_getClassType

// @f4 0x141f5b030
namespace ns_hkMemoryMeshMaterial_getDisplacementAmount {
struct hkMemoryMeshMaterial {
    float f00, f04, f08, f0c, f10, f14, f18, f1c;
    float f20, f24, f28, f2c, f30, f34, f38, f3c;
    float f40, f44, f48, f4c, f50, f54, f58, f5c;
    float f60, f64, f68, f6c, f70, f74, f78;
    float f7c;
};

float hkMemoryMeshMaterial_getDisplacementAmount(hkMemoryMeshMaterial* p) {
    return p->f7c;
}
}   // namespace ns_hkMemoryMeshMaterial_getDisplacementAmount

// @f4 0x141f5b040
namespace ns_hkMeshMaterial_getDisplacementAmount {
// src: PC_PDB_2019 0x141f5b040
class hkMeshMaterial {
public:
    virtual float getDisplacementAmount() const;
};

float hkMeshMaterial::getDisplacementAmount() const
{
    return 0.0f;
}
}   // namespace ns_hkMeshMaterial_getDisplacementAmount

// @f4 0x141f5b050
namespace ns_hkArrayBase_hkRefPtr_hkMeshTexture_getSize {
struct Obj
{
    char pad[8];
    int f;
};

int hkArrayBase_hkRefPtr_hkMeshTexture_getSize(Obj* p)
{
    return p->f;
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkMeshTexture_getSize

// @f4 0x141f5b060
namespace ns_hkMemoryMeshMaterial_getTesselationFactor {
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    float value;
};
float hkMemoryMeshMaterial_getTesselationFactor(const Record* record)
{
    return record->value;
}
}   // namespace ns_hkMemoryMeshMaterial_getTesselationFactor

// @f4 0x141f5b070
namespace ns_hkMeshMaterial_getTesselationFactor {
// src: PC_PDB_2019 0x141f5b070
class hkMeshMaterial {
public:
    virtual float getTesselationFactor() const;
};

float hkMeshMaterial::getTesselationFactor() const
{
    return 0.0f;
}
}   // namespace ns_hkMeshMaterial_getTesselationFactor

// @f4 0x141f5b080
namespace ns_hkMemoryMeshMaterial_getUserData {
class hkMemoryMeshMaterial {
public:
    virtual unsigned __int64 getUserData() const;
};

unsigned __int64 hkMemoryMeshMaterial::getUserData() const
{
    return *reinterpret_cast<const unsigned __int64*>(reinterpret_cast<const char*>(this) + 0x70);
}
}   // namespace ns_hkMemoryMeshMaterial_getUserData

// @f4 0x141f5b090
namespace ns_hkMeshMaterial_getUserData {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int hkMeshMaterial_getUserData();
};

int BGSActionData::hkMeshMaterial_getUserData() {
    return 0;
}
}   // namespace ns_hkMeshMaterial_getUserData

// @f4 0x141f5b0a0
namespace ns_hkArray_hkRefPtr_hkMeshTexture_hkContainerHeapAllocator_insertAt {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkArrayBase_hkRefPtr_hkMeshTexture_insertAt(void*, void*, int, void*);

void hkArray_hkRefPtr_hkMeshTexture_hkContainerHeapAllocator_insertAt(void* apArg1, int apArg2, void* apArg3)
{
    hkArrayBase_hkRefPtr_hkMeshTexture_insertAt(apArg1, hkContainerHeapAllocator_s_alloc, apArg2, apArg3);
}
}   // namespace ns_hkArray_hkRefPtr_hkMeshTexture_hkContainerHeapAllocator_insertAt

// @f4 0x141f5b0c0
namespace ns_hkMemoryMeshMaterial_setDisplacementAmount {
class hkMemoryMeshMaterial { public: unsigned int prefix[29]; float displacementAmount; virtual void setDisplacementAmount(float f); };
// src: PC_PDB_2019 0x141f5b0c0
void hkMemoryMeshMaterial::setDisplacementAmount(float f) { displacementAmount = f; }
}   // namespace ns_hkMemoryMeshMaterial_setDisplacementAmount

// @f4 0x141f5b0d0
namespace ns_hkMeshMaterial_setDisplacementAmount {
// Empty stub: returns immediately without touching any state.
void hkMeshMaterial_setDisplacementAmount() {
}
}   // namespace ns_hkMeshMaterial_setDisplacementAmount

// @f4 0x141f5b0e0
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkArray_hkRefPtr_hkMeshTexture_hkContainerHeapAllocator_setSize_hkMemoryMeshMaterial {
// src: PC_PDB_2019 0x141f5b0e0 (hkArray<hkRefPtr<hkMeshTexture>,hkContainerHeapAllocator>::setSize,
// Havok/Common/GeometryUtilities/Mesh/Memory/hkMemoryMeshMaterial.cpp)

#define HK_FORCE_INLINE __forceinline

class hkMemoryAllocator;

// src: Havok (hkResult)
struct hkResult
{
    hkResult() {}

    int m_enum;
};

// src: Havok (hkArrayUtil)
struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

    template <class T>
    HK_FORCE_INLINE static void construct(T* t, int numElements)
    {
        for (int i = 0; i < numElements; ++i)
        {
            ::new (static_cast<void*>(t + i)) T();
        }
    }

    template <class T>
    HK_FORCE_INLINE static void destruct(T* t, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
};

// hkContainerHeapAllocator::s_alloc
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// src: Havok (hkContainerHeapAllocator)
struct hkContainerHeapAllocator
{
    hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// src: Havok (hkReferencedObject: 16-bit reference count in the low half of the word at +8, memory size
// and flags in the high half; a size of 0 marks an object that is never freed)
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void deleteThisReferencedObject() const throw();   // slot 3

    HK_FORCE_INLINE void removeReference() const
    {
        if (m_memSizeAndFlags != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_countAndSize;
                newValue = ((oldValue - 1) ^ oldValue) & 0xffff ^ oldValue;
            } while (_InterlockedCompareExchange(&m_countAndSize, newValue, oldValue) != oldValue);
            if ((short)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        mutable volatile long m_countAndSize;   // 08
        struct
        {
            short m_referenceCount;             // 08
            unsigned short m_memSizeAndFlags;   // 0a
        };
    };
};

// src: Havok (hkMeshTexture)
class hkMeshTexture : public hkReferencedObject
{
};

// src: Havok (hkRefPtr<T>)
template <class T>
class hkRefPtr
{
public:
    HK_FORCE_INLINE hkRefPtr() : m_pntr(0) {}
    HK_FORCE_INLINE ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

    T* m_data;                  // 00
    int m_size;                 // 08
    int m_capacityAndFlags;     // 0c
};

// src: PC_PDB_2019 0x141f5b0e0
template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void setSize(int n)
    {
        int cap = this->getCapacity();
        if (cap < n)
        {
            int cap2 = 2 * cap;
            int newCap = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(Allocator().get(), this, newCap, sizeof(T));
        }
        hkArrayUtil::destruct<T>(this->m_data + n, this->m_size - n);
        hkArrayUtil::construct<T>(this->m_data + this->m_size, n - this->m_size);
        this->m_size = n;
    }
};

template void hkArray<hkRefPtr<hkMeshTexture>, hkContainerHeapAllocator>::setSize(int);
}   // namespace ns_hkArray_hkRefPtr_hkMeshTexture_hkContainerHeapAllocator_setSize_hkMemoryMeshMaterial
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141f5b320
namespace ns_hkMemoryMeshMaterial_setTesselationFactor {
// Stand-in layout for hkMemoryMeshMaterial (size 128). Only the field written by
// this method is given its real name; the rest keep their offsets.
class hkMemoryMeshMaterial {
public:
    virtual void setTesselationFactor(float f);

    unsigned __int64 unk08;          //  8
    unsigned __int64 m_materialName; // 16
    unsigned __int64 unk18;          // 24
    unsigned __int64 unk20;          // 32
    unsigned __int64 unk28;          // 40
    unsigned __int64 unk30;          // 48
    unsigned __int64 unk38;          // 56
    unsigned __int64 unk40;          // 64
    unsigned __int64 unk48;          // 72
    unsigned __int64 unk50;          // 80
    unsigned __int64 unk58;          // 88
    unsigned __int64 unk60;          // 96
    unsigned __int64 unk68;          //104
    unsigned __int64 m_userData;     //112
    float m_tesselationFactor;       //120
    float m_displacementAmount;      //124
};

// src: PC_PDB_2019 0x141f5b320
void hkMemoryMeshMaterial::setTesselationFactor(float f)
{
    m_tesselationFactor = f;
}
}   // namespace ns_hkMemoryMeshMaterial_setTesselationFactor

// @f4 0x141f5b330
namespace ns_hkMeshMaterial_setTesselationFactor {
// Empty stub: returns immediately without touching any state.
void hkMeshMaterial_setTesselationFactor() {
}
}   // namespace ns_hkMeshMaterial_setTesselationFactor

// @f4 0x141f5b340
namespace ns_hkMemoryMeshMaterial_setUserData {
class hkMemoryMeshMaterial {
public:
    virtual void setUserData(unsigned __int64);
};

void hkMemoryMeshMaterial::setUserData(unsigned __int64 value)
{
    *reinterpret_cast<unsigned __int64*>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x70) = value;
}
}   // namespace ns_hkMemoryMeshMaterial_setUserData

// @f4 0x141f5b350
namespace ns_hkMeshMaterial_setUserData {
// Empty stub: returns immediately without touching any state.
void hkMeshMaterial_setUserData() {
}
}   // namespace ns_hkMeshMaterial_setUserData

// @f4 0x141f5b360
namespace ns_hkRefPtr_hkMeshTexture_val {
__int64 hkRefPtr_hkMeshTexture_val(const __int64* value)
{
    return *value;
}
}   // namespace ns_hkRefPtr_hkMeshTexture_val
