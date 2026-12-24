// Functions of Havok/behavior/utilities/generator/customtest/hkbCustomTestGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x141f4b280
namespace ns_hkbCustomTestGeneratorBoneTypes_ctor_hkFinishLoadedObjectFlag {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkbCustomTestGeneratorBoneTypes_vftable[];
void hkbCustomTestGeneratorNestedTypes_ctor(void*);

void* hkbCustomTestGeneratorBoneTypes_ctor_hkFinishLoadedObjectFlag(Object* apArg1)
{
    hkbCustomTestGeneratorNestedTypes_ctor(apArg1);
    apArg1->m0 = hkbCustomTestGeneratorBoneTypes_vftable;
    return apArg1;
}
}   // namespace ns_hkbCustomTestGeneratorBoneTypes_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f4b2b0
namespace ns_hkbCustomTestGeneratorAnnotatedTypes_ctor_hkbCustomTestGeneratorAnnotatedTypes {
extern uint8_t hkbCustomTestGeneratorAnnotatedTypes_vftable[];
extern void hkStringPtr_ctor_void(uint64_t);
extern void hkStringPtr_ctor_hkStringPtr(uint64_t, uint64_t);
extern void hkStringPtr_operator_assign_hkStringPtr(uint64_t, uint64_t);
extern void hkString_memCpy(uint64_t, uint64_t, uint64_t);
extern void hkbCustomTestGeneratorBoneTypes_ctor_hkbCustomTestGeneratorBoneTypes(void);

uint64_t * hkbCustomTestGeneratorAnnotatedTypes_ctor_hkbCustomTestGeneratorAnnotatedTypes(uint64_t *argument1,int64_t argument2)
{
  hkbCustomTestGeneratorBoneTypes_ctor_hkbCustomTestGeneratorBoneTypes();
  *argument1 = reinterpret_cast<uint64_t>(hkbCustomTestGeneratorAnnotatedTypes_vftable);
  argument1[0xb8] = *(uint64_t *)(argument2 + 0x5c0);
  hkStringPtr_ctor_hkStringPtr((uint64_t)(argument1 + 0xb9), (uint64_t)(argument2 + 0x5c8));
  argument1[0xba] = *(uint64_t *)(argument2 + 0x5d0);
  hkStringPtr_ctor_hkStringPtr((uint64_t)(argument1 + 0xbb), (uint64_t)(argument2 + 0x5d8));
  argument1[0xbc] = *(uint64_t *)(argument2 + 0x5e0);
  hkStringPtr_ctor_hkStringPtr((uint64_t)(argument1 + 0xbd), (uint64_t)(argument2 + 0x5e8));
  argument1[0xbe] = *(uint64_t *)(argument2 + 0x5f0);
  hkStringPtr_ctor_hkStringPtr((uint64_t)(argument1 + 0xbf), (uint64_t)(argument2 + 0x5f8));
  hkStringPtr_ctor_void((uint64_t)(argument1 + 0xca));
  hkStringPtr_ctor_void((uint64_t)(argument1 + 0xcc));
  hkString_memCpy((uint64_t)(argument1 + 0xc0), (uint64_t)(argument2 + 0x600), (uint64_t)(0x79));
  argument1[0xc9] = *(uint64_t *)(argument2 + 0x648);
  hkStringPtr_operator_assign_hkStringPtr((uint64_t)(argument1 + 0xca), (uint64_t)(argument2 + 0x650));
  argument1[0xcb] = *(uint64_t *)(argument2 + 0x658);
  hkStringPtr_operator_assign_hkStringPtr((uint64_t)(argument1 + 0xcc), (uint64_t)(argument2 + 0x660));
  return argument1;
}
}   // namespace ns_hkbCustomTestGeneratorAnnotatedTypes_ctor_hkbCustomTestGeneratorAnnotatedTypes

// @f4 0x141f4b480
namespace ns_hkbCustomTestGenerator_ctor_hkbCustomTestGenerator {
struct hkbCustomTestGeneratorAnnotatedTypes {
    virtual ~hkbCustomTestGeneratorAnnotatedTypes();
    hkbCustomTestGeneratorAnnotatedTypes(const hkbCustomTestGeneratorAnnotatedTypes& other);
};

class hkbCustomTestGenerator : public hkbCustomTestGeneratorAnnotatedTypes {
public:
    hkbCustomTestGenerator(const hkbCustomTestGenerator& other);
};

// src: RTTI (copy constructor of hkbCustomTestGenerator; base call targets 0x141f4b2b0)
hkbCustomTestGenerator::hkbCustomTestGenerator(const hkbCustomTestGenerator& other)
    : hkbCustomTestGeneratorAnnotatedTypes(other) {}
}   // namespace ns_hkbCustomTestGenerator_ctor_hkbCustomTestGenerator

// @f4 0x141f4b4b0
namespace ns_hkbCustomTestGenerator_ctor_hkFinishLoadedObjectFlag {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkbCustomTestGenerator_vftable[];
void hkbCustomTestGeneratorAnnotatedTypes_ctor_hkFinishLoadedObjectFlag(void*);

void* hkbCustomTestGenerator_ctor_hkFinishLoadedObjectFlag(Object* apArg1)
{
    hkbCustomTestGeneratorAnnotatedTypes_ctor_hkFinishLoadedObjectFlag(apArg1);
    apArg1->m0 = hkbCustomTestGenerator_vftable;
    return apArg1;
}
}   // namespace ns_hkbCustomTestGenerator_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f4b4e0
namespace ns_hkbCustomTestGenerator_collectBindables {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    virtual void vf0(void*);
};

struct Object2
{
    uint8_t pad0[0x5a8];
    Object4* m5a8; // +0x5a8
    Object3* m5b0; // +0x5b0
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(Object*);
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(Object*);
};


void hkbCustomTestGenerator_collectBindables(Object2* apArg1, Object* apArg2)
{
    apArg2->vf0(apArg1);
    if (apArg1->m5b0 != 0)
    {
        apArg1->m5b0->vf4(apArg2);
    }
    if (apArg1->m5a8 != 0)
    {
        apArg1->m5a8->vf4(apArg2);
    }
}
}   // namespace ns_hkbCustomTestGenerator_collectBindables

// @f4 0x141f4b540
namespace ns_hkbCustomTestGenerator_cloneNode {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbCustomTestGenerator_ctor_hkbCustomTestGenerator(uint64_t, uint64_t);

void hkbCustomTestGenerator_cloneNode(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x690));
  if (value1 == 0) {
    return;
  }
  hkbCustomTestGenerator_ctor_hkbCustomTestGenerator((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace ns_hkbCustomTestGenerator_cloneNode

// @f4 0x141f4b580
namespace ns_hkMemoryAllocator_bufAlloc_hkbBindable {
struct Allocator {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* allocate(uint32_t* size);
};

void* hkMemoryAllocator_bufAlloc_hkbBindable(Allocator* allocator, uint32_t* size)
{
    uint32_t bytes = *size << 3;
    void* result = allocator->allocate(&bytes);
    *size = (int)bytes / 8;
    return result;
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_hkbBindable

// @f4 0x141f4b5c0
namespace ns_hkMemoryAllocator_bufAlloc_hkbCustomIdSelector {
struct Allocator {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* allocate(uint32_t* size);
};

void* hkMemoryAllocator_bufAlloc_hkbCustomIdSelector(Allocator* allocator, uint32_t* size)
{
    uint32_t bytes = *size << 3;
    void* result = allocator->allocate(&bytes);
    *size = (int)bytes / 8;
    return result;
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_hkbCustomIdSelector

// @f4 0x141f4b600
namespace ns_hkMemoryAllocator_bufAlloc_bool {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hkMemoryAllocator {
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual signed char* unknown018(int& count);
};

signed char* hkMemoryAllocator_bufAlloc_bool(hkMemoryAllocator* object, int& size)
{
    int count = size;
    signed char* result = object->unknown018(count);
    size = count;
    return result;
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_bool

// @f4 0x141f4b680
namespace ns_hkArrayUtil_constructWithArray_hkbCustomTestGeneratorNestedTypesBase {
void hkbCustomTestGeneratorNestedTypesBase_ctor_hkbCustomTestGeneratorNestedTypesBase(unsigned __int64, unsigned __int64);

void hkArrayUtil_constructWithArray_hkbCustomTestGeneratorNestedTypesBase(unsigned __int64 apArg1, int apArg2, unsigned __int64 apArg3)
{
    if (apArg2 > 0)
    {
        unsigned __int64 cur = apArg1;
        unsigned __int64 cur2 = (unsigned int)apArg2;
        do
        {
            if (cur != 0)
            {
                hkbCustomTestGeneratorNestedTypesBase_ctor_hkbCustomTestGeneratorNestedTypesBase(cur, (apArg3 - apArg1) + cur);
            }
            cur = cur + 0x2c0;
            cur2 = cur2 - 1;
        } while ((cur2) != 0);
    }
}
}   // namespace ns_hkArrayUtil_constructWithArray_hkbCustomTestGeneratorNestedTypesBase

// @f4 0x141f4b6d0
namespace ns_hkArrayUtil_constructWithArray_hkRefPtr_hkbCustomIdSelector {
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    void addReference()
    {
        if (m_memSizeAndFlags)
        {
            long expected;
            long updated;
            do
            {
                expected = m_refAndSize;
                updated = (((expected + 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange(&m_refAndSize, updated, expected) != expected);
        }
    }

    union
    {
        volatile long m_refAndSize;
        struct
        {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

class hkbCustomIdSelector : public hkReferencedObject
{
};

template <class T>
class hkRefPtr
{
public:
    hkRefPtr(const hkRefPtr<T>& rp) throw()
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        m_pntr = rp.m_pntr;
    }
    T* m_pntr;
};

namespace hkTrait { template <int N> struct TraitBool {}; }

struct hkArrayUtil
{
    template <class T>
    static void constructWithArray(T* t, int n, const T* tcopy, hkTrait::TraitBool<0>);
};

// src: PC_PDB_2019 0x141f4b6d0
template <class T>
void hkArrayUtil::constructWithArray(T* t, int n, const T* tcopy, hkTrait::TraitBool<0>)
{
    for (int i = 0; i < n; i++)
        new (t + i) T(tcopy[i]);
}

template void hkArrayUtil::constructWithArray<hkRefPtr<hkbCustomIdSelector> >(hkRefPtr<hkbCustomIdSelector>*, int, const hkRefPtr<hkbCustomIdSelector>*, hkTrait::TraitBool<0>);
}   // namespace ns_hkArrayUtil_constructWithArray_hkRefPtr_hkbCustomIdSelector

// @f4 0x141f4b730
namespace ns_hkArrayUtil_constructWithArray_hkRefPtr_hkbModifier {
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    void addReference() const
    {
        if (m_memSizeAndFlags != 0)
        {
            long oldValue;
            long newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                const unsigned long value = static_cast<unsigned long>(oldValue);
                newValue = static_cast<long>((value & 0xffff0000UL) | ((value + 1) & 0xffffUL));
            } while (_InterlockedCompareExchange(
                         &m_memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

private:
    union
    {
        struct
        {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        mutable volatile long m_memSizeAndRefCount;
    };
};

class hkbModifier : public hkReferencedObject
{
};

template <class T>
class hkRefPtr
{
public:
    hkRefPtr(const hkRefPtr& other)
    {
        if (other.m_pntr)
            other.m_pntr->addReference();
        m_pntr = other.m_pntr;
    }

private:
    T* m_pntr;
};

namespace hkTrait
{
template <int Value>
struct TraitBool {};
}

class hkArrayUtil
{
public:
    template <class T>
    static void constructWithArray(T* t, int n, const T* tcopy, hkTrait::TraitBool<0>);
};

// src: PC_PDB_2019 0x141f4b730
template <>
void hkArrayUtil::constructWithArray<hkRefPtr<hkbModifier>>(
    hkRefPtr<hkbModifier>* t, int n,
    const hkRefPtr<hkbModifier>* tcopy, hkTrait::TraitBool<0>)
{
    for (int i = 0; i < n; ++i)
        new (t + i) hkRefPtr<hkbModifier>(tcopy[i]);
}
}   // namespace ns_hkArrayUtil_constructWithArray_hkRefPtr_hkbModifier

// @f4 0x141f4b7a0
namespace ns_hkArrayUtil_destruct_hkbCustomTestGeneratorNestedTypesBase {
struct Element {
    virtual void unk00(int flags);
    char unk08[0x2c0 - 8];
};

void hkArrayUtil_destruct_hkbCustomTestGeneratorNestedTypesBase(Element* elements, int count)
{
    for (int index = count - 1; index >= 0; --index)
    {
        elements[index].unk00(0);
    }
}
}   // namespace ns_hkArrayUtil_destruct_hkbCustomTestGeneratorNestedTypesBase

// @f4 0x141f4b800
namespace ns_hkArrayUtil_destruct_hkRefPtr_hkbCustomIdSelector {
// hkArrayUtil_destruct_hkRefPtr_hkbCustomIdSelector: destroys a run of reference-counted object pointers from the last to the first, releasing each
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
    static void hkArrayUtil_destruct_hkRefPtr_hkbCustomIdSelector(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            static_cast<T*>(t)[i].~T();
    }
};

template void hkArrayUtil::hkArrayUtil_destruct_hkRefPtr_hkbCustomIdSelector<hkRefPtr<hkReferencedObject> >(hkRefPtr<hkReferencedObject>* t, int n);
}   // namespace ns_hkArrayUtil_destruct_hkRefPtr_hkbCustomIdSelector

// @f4 0x141f4b880
namespace ns_hkArrayUtil_destruct_hkRefPtr_hkbModifier {
// hkArrayUtil_destruct_hkRefPtr_hkbModifier: destroys a run of reference-counted object pointers from the last to the first, releasing each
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
    static void hkArrayUtil_destruct_hkRefPtr_hkbModifier(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            static_cast<T*>(t)[i].~T();
    }
};

template void hkArrayUtil::hkArrayUtil_destruct_hkRefPtr_hkbModifier<hkRefPtr<hkReferencedObject> >(hkRefPtr<hkReferencedObject>* t, int n);
}   // namespace ns_hkArrayUtil_destruct_hkRefPtr_hkbModifier

// @f4 0x141f4bc80
namespace ns_hkbCustomTestGeneratorComplexTypes_ctor_void {
extern const __m128 g_vectorfConstants_32_m128_f32_0;

template <class T> struct hkVal { T v; hkVal(T x) throw() : v(x) {} };

class hkbCustomTestGeneratorSimpleTypes
{
public:
    hkbCustomTestGeneratorSimpleTypes() throw();
    virtual ~hkbCustomTestGeneratorSimpleTypes();
    uint8_t pad08[0xf8];
};

class hkbCustomTestGeneratorComplexTypes : public hkbCustomTestGeneratorSimpleTypes
{
public:
    hkbCustomTestGeneratorComplexTypes();
    virtual ~hkbCustomTestGeneratorComplexTypes();

    hkVal<void*> m_complexTypeHkObjectPtr;       // 0x100
    bool m_complexHiddenTypeCopyStart;     // 0x108
    __m128 m_complexTypeHkQuaternion;      // 0x110
    __m128 m_complexTypeHkVector4;         // 0x120
    hkVal<int8_t> enumInt8;                       // 0x130
    hkVal<int16_t> enumInt16;
    hkVal<int32_t> enumInt32;
    hkVal<uint8_t> enumUint8;
    hkVal<uint16_t> enumUint16;
    hkVal<uint32_t> enumUint32;
    hkVal<int8_t> enumInt8Invalid;
    hkVal<int16_t> enumInt16Invalid;
    hkVal<int32_t> enumInt32Invalid;
    hkVal<uint8_t> enumUint8Invalid;
    hkVal<uint16_t> enumUint16Invalid;
    hkVal<uint32_t> enumUint32Invalid;
    hkVal<int8_t> flagsInt8;
    hkVal<int16_t> flagsInt16;
    hkVal<int32_t> flagsInt32;
    hkVal<uint8_t> flagsUint8;
    hkVal<uint16_t> flagsUint16;
    hkVal<uint32_t> flagsUint32;
    hkVal<int8_t> flagsInt8Invalid;
    hkVal<int16_t> flagsInt16Invalid;
    hkVal<int32_t> flagsInt32Invalid;
    hkVal<uint8_t> flagsUint8Invalid;
    hkVal<uint16_t> flagsUint16Invalid;
    hkVal<uint32_t> flagsUint32Invalid;
    bool m_complexHiddenTypeCopyEnd;       // 0x170
};

// src: PC_PDB_2019 0x141f4bc80
hkbCustomTestGeneratorComplexTypes::hkbCustomTestGeneratorComplexTypes()
    : m_complexTypeHkObjectPtr(0),
      enumInt8(0), enumInt16(0), enumInt32(0), enumUint8(0), enumUint16(0), enumUint32(0),
      enumInt8Invalid(7), enumInt16Invalid(7), enumInt32Invalid(7),
      enumUint8Invalid(7), enumUint16Invalid(7), enumUint32Invalid(7),
      flagsInt8(0), flagsInt16(0), flagsInt32(0), flagsUint8(0), flagsUint16(0), flagsUint32(0),
      flagsInt8Invalid(-1), flagsInt16Invalid(-1), flagsInt32Invalid(-1),
      flagsUint8Invalid(0xff), flagsUint16Invalid(0xffff), flagsUint32Invalid(0xffffffff)
{
    m_complexTypeHkQuaternion = g_vectorfConstants_32_m128_f32_0;
    m_complexTypeHkVector4 = _mm_setzero_ps();
}
}   // namespace ns_hkbCustomTestGeneratorComplexTypes_ctor_void

// @f4 0x141f4bd70
namespace ns_hkbCustomTestGeneratorHiddenTypes_ctor_void {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkbCustomTestGeneratorHiddenTypes_vftable[];
void hkbReferencePoseGenerator_ctor_void(void*);

void* hkbCustomTestGeneratorHiddenTypes_ctor_void(Object* apArg1)
{
    hkbReferencePoseGenerator_ctor_void(apArg1);
    apArg1->m0 = hkbCustomTestGeneratorHiddenTypes_vftable;
    return apArg1;
}
}   // namespace ns_hkbCustomTestGeneratorHiddenTypes_ctor_void

// @f4 0x141f4bda0
namespace ns_hkbCustomTestGeneratorNestedTypesBase_ctor_void {
// src: PC_PDB_2019 0x141f4bda0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkbCustomIdSelector;
class hkbGenerator;
class hkbModifier;

struct hkbCustomTestGeneratorComplexTypes
{
public:
    hkbCustomTestGeneratorComplexTypes();
    virtual ~hkbCustomTestGeneratorComplexTypes();
    uint8_t pad08[0x178];
};

struct hkRefPtr_hkbGenerator
{
    hkRefPtr_hkbGenerator() : unk00(0) {}

    uint64_t unk00;   // 00
};

struct hkRefPtr_hkbModifier
{
    hkRefPtr_hkbModifier() : unk00(0) {}

    uint64_t unk00;   // 00
};

struct hkRefPtr_hkbCustomIdSelector
{
    hkRefPtr_hkbCustomIdSelector() : unk00(0) {}

    uint64_t unk00;   // 00
};

struct hkArray_bool_hkContainerHeapAllocator
{
    hkArray_bool_hkContainerHeapAllocator() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_hkBool_hkContainerHeapAllocator
{
    hkArray_hkBool_hkContainerHeapAllocator() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_char_const_hkContainerHeapAllocator
{
    hkArray_char_const_hkContainerHeapAllocator() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_hkStringPtr_hkContainerHeapAllocator
{
    hkArray_hkStringPtr_hkContainerHeapAllocator() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_signed_char_hkContainerHeapAllocator
{
    hkArray_signed_char_hkContainerHeapAllocator() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_short_hkContainerHeapAllocator
{
    hkArray_short_hkContainerHeapAllocator() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_int_hkContainerHeapAllocator
{
    hkArray_int_hkContainerHeapAllocator() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_unsigned_char_hkContainerHeapAllocator
{
    hkArray_unsigned_char_hkContainerHeapAllocator() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_unsigned_short_hkContainerHeapAllocator
{
    hkArray_unsigned_short_hkContainerHeapAllocator() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_unsigned_int_hkContainerHeapAllocator
{
    hkArray_unsigned_int_hkContainerHeapAllocator() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_float_hkContainerHeapAllocator
{
    hkArray_float_hkContainerHeapAllocator() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_hkbGenerator_hkContainerHeapAllocator
{
    hkArray_hkbGenerator_hkContainerHeapAllocator() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_hkRefPtr_hkbGenerator_hkContainerHeapAll_b575
{
    hkArray_hkRefPtr_hkbGenerator_hkContainerHeapAll_b575() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_hkbModifier_hkContainerHeapAllocator
{
    hkArray_hkbModifier_hkContainerHeapAllocator() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_hkRefPtr_hkbModifier_hkContainerHeapAllo_204a
{
    hkArray_hkRefPtr_hkbModifier_hkContainerHeapAllo_204a() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_hkbCustomIdSelector_hkContainerHeapAlloc_b2f2
{
    hkArray_hkbCustomIdSelector_hkContainerHeapAlloc_b2f2() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_hkRefPtr_hkbCustomIdSelector_hkContainer_b4ed
{
    hkArray_hkRefPtr_hkbCustomIdSelector_hkContainer_b4ed() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

class hkbCustomTestGeneratorNestedTypesBase : public hkbCustomTestGeneratorComplexTypes
{
public:
    hkbCustomTestGeneratorNestedTypesBase();

    hkbGenerator* m_nestedTypeHkbGeneratorPtr;   // 180
    hkRefPtr_hkbGenerator m_nestedTypeHkbGeneratorRefPtr;   // 188 hkRefPtr<hkbGenerator>
    hkbModifier* m_nestedTypeHkbModifierPtr;   // 190
    hkRefPtr_hkbModifier m_nestedTypeHkbModifierRefPtr;   // 198 hkRefPtr<hkbModifier>
    hkbCustomIdSelector* m_nestedTypeHkbCustomIdSelectorPtr;   // 1A0
    hkRefPtr_hkbCustomIdSelector m_nestedTypeHkbCustomIdSelectorRefPtr;   // 1A8 hkRefPtr<hkbCustomIdSelector>
    hkArray_bool_hkContainerHeapAllocator m_nestedTypeArrayBool;   // 1B0 hkArray<bool,hkContainerHeapAllocator>
    hkArray_hkBool_hkContainerHeapAllocator m_nestedTypeArrayHkBool;   // 1C0 hkArray<hkBool,hkContainerHeapAllocator>
    hkArray_char_const_hkContainerHeapAllocator m_nestedTypeArrayCString;   // 1D0 hkArray<char const *,hkContainerHeapAllocator>
    hkArray_hkStringPtr_hkContainerHeapAllocator m_nestedTypeArrayHkStringPtr;   // 1E0 hkArray<hkStringPtr,hkContainerHeapAllocator>
    hkArray_signed_char_hkContainerHeapAllocator m_nestedTypeArrayHkInt8;   // 1F0 hkArray<signed char,hkContainerHeapAllocator>
    hkArray_short_hkContainerHeapAllocator m_nestedTypeArrayHkInt16;   // 200 hkArray<short,hkContainerHeapAllocator>
    hkArray_int_hkContainerHeapAllocator m_nestedTypeArrayHkInt32;   // 210 hkArray<int,hkContainerHeapAllocator>
    hkArray_unsigned_char_hkContainerHeapAllocator m_nestedTypeArrayHkUint8;   // 220 hkArray<unsigned char,hkContainerHeapAllocator>
    hkArray_unsigned_short_hkContainerHeapAllocator m_nestedTypeArrayHkUint16;   // 230 hkArray<unsigned short,hkContainerHeapAllocator>
    hkArray_unsigned_int_hkContainerHeapAllocator m_nestedTypeArrayHkUint32;   // 240 hkArray<unsigned int,hkContainerHeapAllocator>
    hkArray_float_hkContainerHeapAllocator m_nestedTypeArrayHkReal;   // 250 hkArray<float,hkContainerHeapAllocator>
    hkArray_hkbGenerator_hkContainerHeapAllocator m_nestedTypeArrayHkbGeneratorPtr;   // 260 hkArray<hkbGenerator *,hkContainerHeapAllocator>
    hkArray_hkRefPtr_hkbGenerator_hkContainerHeapAll_b575 m_nestedTypeArrayHkbGeneratorRefPtr;   // 270 hkArray<hkRefPtr<hkbGenerator>,hkContainerHeapAllocator>
    hkArray_hkbModifier_hkContainerHeapAllocator m_nestedTypeArrayHkbModifierPtr;   // 280 hkArray<hkbModifier *,hkContainerHeapAllocator>
    hkArray_hkRefPtr_hkbModifier_hkContainerHeapAllo_204a m_nestedTypeArrayHkbModifierRefPtr;   // 290 hkArray<hkRefPtr<hkbModifier>,hkContainerHeapAllocator>
    hkArray_hkbCustomIdSelector_hkContainerHeapAlloc_b2f2 m_nestedTypeArrayHkbCustomIdSelectorPtr;   // 2A0 hkArray<hkbCustomIdSelector *,hkContainerHeapAllocator>
    hkArray_hkRefPtr_hkbCustomIdSelector_hkContainer_b4ed m_nestedTypeArrayHkbCustomIdSelectorRefPtr;   // 2B0 hkArray<hkRefPtr<hkbCustomIdSelector>,hkContainerHeapAllocator>
};

hkbCustomTestGeneratorNestedTypesBase::hkbCustomTestGeneratorNestedTypesBase()
    : hkbCustomTestGeneratorComplexTypes(), m_nestedTypeHkbGeneratorPtr(0), m_nestedTypeHkbGeneratorRefPtr(), m_nestedTypeHkbModifierPtr(0), m_nestedTypeHkbModifierRefPtr(), m_nestedTypeHkbCustomIdSelectorPtr(0), m_nestedTypeHkbCustomIdSelectorRefPtr(), m_nestedTypeArrayBool(), m_nestedTypeArrayHkBool(), m_nestedTypeArrayCString(), m_nestedTypeArrayHkStringPtr(), m_nestedTypeArrayHkInt8(), m_nestedTypeArrayHkInt16(), m_nestedTypeArrayHkInt32(), m_nestedTypeArrayHkUint8(), m_nestedTypeArrayHkUint16(), m_nestedTypeArrayHkUint32(), m_nestedTypeArrayHkReal(), m_nestedTypeArrayHkbGeneratorPtr(), m_nestedTypeArrayHkbGeneratorRefPtr(), m_nestedTypeArrayHkbModifierPtr(), m_nestedTypeArrayHkbModifierRefPtr(), m_nestedTypeArrayHkbCustomIdSelectorPtr(), m_nestedTypeArrayHkbCustomIdSelectorRefPtr()
{
}
}   // namespace ns_hkbCustomTestGeneratorNestedTypesBase_ctor_void

// @f4 0x141f4bf80
namespace ns_hkbCustomTestGeneratorSimpleTypes_ctor_void {
extern uint8_t hkbCustomTestGeneratorSimpleTypes_vftable[];
extern void hkStringPtr_ctor_void(uint64_t);
extern void hkbReferencePoseGenerator_ctor_void(void);

uint64_t * hkbCustomTestGeneratorSimpleTypes_ctor_void(uint64_t *argument1)
{
  hkbReferencePoseGenerator_ctor_void();
  argument1[0x13] = 0;
  argument1[0x14] = 0;
  *(uint16_t *)((int64_t)argument1 + 0xa9) = 0;
  argument1[0x16] = 0;
  *argument1 = reinterpret_cast<uint64_t>(hkbCustomTestGeneratorSimpleTypes_vftable);
  hkStringPtr_ctor_void((uint64_t)(argument1 + 0x17));
  *(uint8_t *)(argument1 + 0x18) = 0;
  *(uint16_t *)((int64_t)argument1 + 0xc2) = 0;
  *(uint32_t *)((int64_t)argument1 + 0xc4) = 0;
  *(uint8_t *)(argument1 + 0x19) = 0;
  *(uint16_t *)((int64_t)argument1 + 0xca) = 0;
  *(uint64_t *)((int64_t)argument1 + 0xcc) = 0;
  *(uint8_t *)(argument1 + 0x1d) = 0;
  *(uint16_t *)((int64_t)argument1 + 0xea) = 0;
  *(uint32_t *)((int64_t)argument1 + 0xec) = 0;
  *(uint8_t *)(argument1 + 0x1e) = 0;
  *(uint16_t *)((int64_t)argument1 + 0xf2) = 0;
  *(uint64_t *)((int64_t)argument1 + 0xf4) = 0;
  return argument1;
}
}   // namespace ns_hkbCustomTestGeneratorSimpleTypes_ctor_void
