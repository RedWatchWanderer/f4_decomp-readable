// Functions of Havok/behavior/utilities/generator/customtest/hkbCustomTestGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <new>

// @f4 0x141f49a00
namespace ns_hkbCustomTestGeneratorSimpleTypes_ctor_hkFinishLoadedObjectFlag {
class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag flag);
    const char* m_stringAndFlag;
};

class hkbCustomTestGeneratorHiddenTypes_ctor_hkFinishLoadedObjectFlag_
{
public:
    hkbCustomTestGeneratorHiddenTypes_ctor_hkFinishLoadedObjectFlag_(hkFinishLoadedObjectFlag flag);
    virtual ~hkbCustomTestGeneratorHiddenTypes_ctor_hkFinishLoadedObjectFlag_();
    char pad08[0x98 - 8];
};

// src: RTTI
class hkbCustomTestGeneratorSimpleTypes : public hkbCustomTestGeneratorHiddenTypes_ctor_hkFinishLoadedObjectFlag_
{
public:
    hkbCustomTestGeneratorSimpleTypes(hkFinishLoadedObjectFlag flag);
    virtual ~hkbCustomTestGeneratorSimpleTypes();
    char pad98[0xb8 - 0x98];
    hkStringPtr m_simpleTypeHkStringPtr;    // 0xb8
    char padc0[0x100 - 0xc0];
};

// src: PC_PDB_2019 0x141f49a00
hkbCustomTestGeneratorSimpleTypes::hkbCustomTestGeneratorSimpleTypes(hkFinishLoadedObjectFlag flag)
    : hkbCustomTestGeneratorHiddenTypes_ctor_hkFinishLoadedObjectFlag_(flag), m_simpleTypeHkStringPtr(flag)
{
}
}   // namespace ns_hkbCustomTestGeneratorSimpleTypes_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f49b10
namespace ns_hkbCustomTestGeneratorNestedTypesBase_ctor_hkbCustomTestGeneratorNestedTypesBase {
// A behavior graph node that produces a pose.  src: PC_PDB_2019 (class name)
class hkbGenerator : public hkReferencedObject {
};
// A behavior graph node that changes a pose.  src: PC_PDB_2019 (class name)
class hkbModifier : public hkReferencedObject {
};
// A custom id selector of the behavior tools.  src: PC_PDB_2019 (class name)
class hkbCustomIdSelector : public hkReferencedObject {
};
// A test generator with members of many Havok types.  src: PC_PDB_2019 (class name)
struct hkbCustomTestGeneratorComplexTypes : public hkReferencedObject {
    // src: PC_PDB_2019 (bound name)
    hkbCustomTestGeneratorComplexTypes(const hkbCustomTestGeneratorComplexTypes& gen);
    virtual ~hkbCustomTestGeneratorComplexTypes();
    hkUint8 m_complexTypes[0x170];
};

// A test generator with pointer, counted-pointer and array members.  src: PC_PDB_2019 (class name, field names and types of 0x141f49b10)
struct hkbCustomTestGeneratorNestedTypesBase : public hkbCustomTestGeneratorComplexTypes {
    // src: PC_PDB_2019 0x141f49b10
    hkbCustomTestGeneratorNestedTypesBase(const hkbCustomTestGeneratorNestedTypesBase& gen);

    hkbGenerator* m_nestedTypeHkbGeneratorPtr;                                                            // +180
    hkRefPtr<hkbGenerator> m_nestedTypeHkbGeneratorRefPtr;                                                // +188
    hkbModifier* m_nestedTypeHkbModifierPtr;                                                              // +190
    hkRefPtr<hkbModifier> m_nestedTypeHkbModifierRefPtr;                                                  // +198
    hkbCustomIdSelector* m_nestedTypeHkbCustomIdSelectorPtr;                                              // +1A0
    hkRefPtr<hkbCustomIdSelector> m_nestedTypeHkbCustomIdSelectorRefPtr;                                  // +1A8
    hkArray<bool, hkContainerHeapAllocator> m_nestedTypeArrayBool;                                        // +1B0
    hkArray<hkBool, hkContainerHeapAllocator> m_nestedTypeArrayHkBool;                                    // +1C0
    hkArray<const char*, hkContainerHeapAllocator> m_nestedTypeArrayCString;                              // +1D0
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_nestedTypeArrayHkStringPtr;                          // +1E0
    hkArray<signed char, hkContainerHeapAllocator> m_nestedTypeArrayHkInt8;                               // +1F0
    hkArray<short, hkContainerHeapAllocator> m_nestedTypeArrayHkInt16;                                    // +200
    hkArray<int, hkContainerHeapAllocator> m_nestedTypeArrayHkInt32;                                      // +210
    hkArray<unsigned char, hkContainerHeapAllocator> m_nestedTypeArrayHkUint8;                            // +220
    hkArray<unsigned short, hkContainerHeapAllocator> m_nestedTypeArrayHkUint16;                          // +230
    hkArray<unsigned int, hkContainerHeapAllocator> m_nestedTypeArrayHkUint32;                            // +240
    hkArray<float, hkContainerHeapAllocator> m_nestedTypeArrayHkReal;                                     // +250
    hkArray<hkbGenerator*, hkContainerHeapAllocator> m_nestedTypeArrayHkbGeneratorPtr;                    // +260
    hkArray<hkRefPtr<hkbGenerator>, hkContainerHeapAllocator> m_nestedTypeArrayHkbGeneratorRefPtr;        // +270
    hkArray<hkbModifier*, hkContainerHeapAllocator> m_nestedTypeArrayHkbModifierPtr;                      // +280
    hkArray<hkRefPtr<hkbModifier>, hkContainerHeapAllocator> m_nestedTypeArrayHkbModifierRefPtr;          // +290
    hkArray<hkbCustomIdSelector*, hkContainerHeapAllocator> m_nestedTypeArrayHkbCustomIdSelectorPtr;      // +2A0
    hkArray<hkRefPtr<hkbCustomIdSelector>, hkContainerHeapAllocator> m_nestedTypeArrayHkbCustomIdSelectorRefPtr;  // +2B0
};

// src: PC_PDB_2019 0x141f49b10
hkbCustomTestGeneratorNestedTypesBase::hkbCustomTestGeneratorNestedTypesBase(
    const hkbCustomTestGeneratorNestedTypesBase& gen) :
    hkbCustomTestGeneratorComplexTypes(gen), m_nestedTypeHkbGeneratorPtr(gen.m_nestedTypeHkbGeneratorPtr),
    m_nestedTypeHkbGeneratorRefPtr(gen.m_nestedTypeHkbGeneratorRefPtr),
    m_nestedTypeHkbModifierPtr(gen.m_nestedTypeHkbModifierPtr),
    m_nestedTypeHkbModifierRefPtr(gen.m_nestedTypeHkbModifierRefPtr),
    m_nestedTypeHkbCustomIdSelectorPtr(gen.m_nestedTypeHkbCustomIdSelectorPtr),
    m_nestedTypeHkbCustomIdSelectorRefPtr(gen.m_nestedTypeHkbCustomIdSelectorRefPtr)
{
    m_nestedTypeArrayBool = gen.m_nestedTypeArrayBool;
    m_nestedTypeArrayHkBool = gen.m_nestedTypeArrayHkBool;
    m_nestedTypeArrayCString = gen.m_nestedTypeArrayCString;
    m_nestedTypeArrayHkStringPtr = gen.m_nestedTypeArrayHkStringPtr;
    m_nestedTypeArrayHkInt8 = gen.m_nestedTypeArrayHkInt8;
    m_nestedTypeArrayHkInt16 = gen.m_nestedTypeArrayHkInt16;
    m_nestedTypeArrayHkInt32 = gen.m_nestedTypeArrayHkInt32;
    m_nestedTypeArrayHkUint8 = gen.m_nestedTypeArrayHkUint8;
    m_nestedTypeArrayHkUint16 = gen.m_nestedTypeArrayHkUint16;
    m_nestedTypeArrayHkUint32 = gen.m_nestedTypeArrayHkUint32;
    m_nestedTypeArrayHkReal = gen.m_nestedTypeArrayHkReal;
    m_nestedTypeArrayHkbGeneratorPtr = gen.m_nestedTypeArrayHkbGeneratorPtr;
    m_nestedTypeArrayHkbGeneratorRefPtr = gen.m_nestedTypeArrayHkbGeneratorRefPtr;
    m_nestedTypeArrayHkbModifierPtr = gen.m_nestedTypeArrayHkbModifierPtr;
    m_nestedTypeArrayHkbModifierRefPtr = gen.m_nestedTypeArrayHkbModifierRefPtr;
    m_nestedTypeArrayHkbCustomIdSelectorPtr = gen.m_nestedTypeArrayHkbCustomIdSelectorPtr;
    m_nestedTypeArrayHkbCustomIdSelectorRefPtr = gen.m_nestedTypeArrayHkbCustomIdSelectorRefPtr;
}
}   // namespace ns_hkbCustomTestGeneratorNestedTypesBase_ctor_hkbCustomTestGeneratorNestedTypesBase

// @f4 0x141f4c490
namespace ns_hkbCustomTestGeneratorComplexTypes_dtor {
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
    ~hkRefPtr() {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }
    T* m_pntr;
};

class hkStringPtr { public: ~hkStringPtr(); const char* m_stringAndFlag; };
class hkbGenerator : public hkReferencedObject {
public:
    virtual ~hkbGenerator();
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
};
class __declspec(novtable) hkbCustomTestGeneratorComplexTypes : public hkbGenerator {
public:
    virtual ~hkbCustomTestGeneratorComplexTypes();
    hkStringPtr m_complexTypeHkStringPtr;                        // b8
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    hkRefPtr<hkReferencedObject> m_complexHkReferencedObject;   // 100
};

// src: PC_PDB_2019 0x141f4c490
hkbCustomTestGeneratorComplexTypes::~hkbCustomTestGeneratorComplexTypes() {
}
}   // namespace ns_hkbCustomTestGeneratorComplexTypes_dtor

// @f4 0x141f4c510
namespace ns_hkbCustomTestGeneratorNestedTypes_dtor {
class hkbCustomTestGeneratorNestedTypesBase {
public:
    virtual ~hkbCustomTestGeneratorNestedTypesBase();
    char pad[0x2c0 - 8];
};

class __declspec(novtable) Derived : public hkbCustomTestGeneratorNestedTypesBase {
public:
    hkbCustomTestGeneratorNestedTypesBase m_member;
    hkArray<hkbCustomTestGeneratorNestedTypesBase> m_arr;

    ~Derived();
};

Derived::~Derived() {}
}   // namespace ns_hkbCustomTestGeneratorNestedTypes_dtor

// @f4 0x141f4c5e0
namespace ns_hkbCustomTestGeneratorNestedTypesBase_dtor {
class hkMemoryAllocator {
public:
    virtual void f00();
    virtual void f08();
    virtual void f10();
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc[];

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
    }
};

class hkStringPtr {
public:
    ~hkStringPtr();
    const char* m_stringAndFlag;
};

struct hkBool {
    char m_bool;
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void vfn08();
    virtual void vfn10();
    virtual void deleteThis() const;

    union {
        long m_refCountAndSize;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };

    __forceinline void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refCountAndSize), nextVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(nextVal) == 0) {
                deleteThis();
            }
        }
    }
};

class hkbGenerator : public hkReferencedObject {};
class hkbModifier : public hkReferencedObject {};
class hkbCustomIdSelector : public hkReferencedObject {};

template <class T>
struct hkRefPtr {
    T* m_pntr;

    __forceinline ~hkRefPtr() {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }
};

template <class T>
struct hkPodArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkPodArray() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

template <class T>
struct hkObjArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkObjArray() {
        T* data = m_data;
        for (int32_t i = m_size - 1; i >= 0; --i) {
            data[i].~T();
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

struct hkbCustomTestGeneratorComplexTypes {
    virtual ~hkbCustomTestGeneratorComplexTypes();
    uint8_t unk08[0x178];
};

struct hkbCustomTestGeneratorNestedTypesBase : public hkbCustomTestGeneratorComplexTypes {

    hkbGenerator* m_nestedTypeHkbGeneratorPtr;
    hkRefPtr<hkbGenerator> m_nestedTypeHkbGeneratorRefPtr;
    hkbModifier* m_nestedTypeHkbModifierPtr;
    hkRefPtr<hkbModifier> m_nestedTypeHkbModifierRefPtr;
    hkbCustomIdSelector* m_nestedTypeHkbCustomIdSelectorPtr;
    hkRefPtr<hkbCustomIdSelector> m_nestedTypeHkbCustomIdSelectorRefPtr;
    hkPodArray<bool> m_nestedTypeArrayBool;
    hkPodArray<hkBool> m_nestedTypeArrayHkBool;
    hkPodArray<const char*> m_nestedTypeArrayCString;
    hkObjArray<hkStringPtr> m_nestedTypeArrayHkStringPtr;
    hkPodArray<signed char> m_nestedTypeArrayHkInt8;
    hkPodArray<short> m_nestedTypeArrayHkInt16;
    hkPodArray<int> m_nestedTypeArrayHkInt32;
    hkPodArray<unsigned char> m_nestedTypeArrayHkUint8;
    hkPodArray<unsigned short> m_nestedTypeArrayHkUint16;
    hkPodArray<unsigned int> m_nestedTypeArrayHkUint32;
    hkPodArray<float> m_nestedTypeArrayHkReal;
    hkPodArray<hkbGenerator*> m_nestedTypeArrayHkbGeneratorPtr;
    hkObjArray<hkRefPtr<hkbGenerator> > m_nestedTypeArrayHkbGeneratorRefPtr;
    hkPodArray<hkbModifier*> m_nestedTypeArrayHkbModifierPtr;
    hkObjArray<hkRefPtr<hkbModifier> > m_nestedTypeArrayHkbModifierRefPtr;
    hkPodArray<hkbCustomIdSelector*> m_nestedTypeArrayHkbCustomIdSelectorPtr;
    hkObjArray<hkRefPtr<hkbCustomIdSelector> > m_nestedTypeArrayHkbCustomIdSelectorRefPtr;
};

// src: PC_PDB_2019 0x141f4c5e0
template <class T>
void instantiateDestructor(T* p) { p->T::~T(); }
template void instantiateDestructor<hkbCustomTestGeneratorNestedTypesBase>(hkbCustomTestGeneratorNestedTypesBase*);
}   // namespace ns_hkbCustomTestGeneratorNestedTypesBase_dtor

// @f4 0x141f4d1f0
#pragma push_macro("s_alloc")
namespace ns_hkArray_operator_assign_hkbCustomTestGenerator {
extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];
#define s_alloc hkContainerHeapAllocator_s_alloc

struct hkbCustomTestGeneratorNestedTypesBase
{
	virtual ~hkbCustomTestGeneratorNestedTypesBase();
	hkbCustomTestGeneratorNestedTypesBase(hkbCustomTestGeneratorNestedTypesBase const&);
	hkbCustomTestGeneratorNestedTypesBase& operator=(hkbCustomTestGeneratorNestedTypesBase const&);
	double m_data[87];
};

// src: PC_PDB_2019 0x141f4d1f0
hkArray<hkbCustomTestGeneratorNestedTypesBase,hkContainerHeapAllocator>& hkArray_operator_assign_hkbCustomTestGenerator(hkArray<hkbCustomTestGeneratorNestedTypesBase,hkContainerHeapAllocator>* self, hkArray<hkbCustomTestGeneratorNestedTypesBase,hkContainerHeapAllocator> const* a)
{
	*self = *a;
	return *self;
}
}   // namespace ns_hkArray_operator_assign_hkbCustomTestGenerator
#pragma pop_macro("s_alloc")

// @f4 0x141f4dd80
namespace ns_hkbCustomTestGeneratorNestedTypesBase_operator_assign {
struct hkResult {
    hkResult() {}
    int32_t m_enum;
};

class hkMemoryAllocator {
public:
    virtual void f00();
    virtual void f08();
    virtual void f10();
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc[];

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
    }
};

struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};

class hkStringPtr {
public:
    hkStringPtr(const hkStringPtr& other);
    ~hkStringPtr();
    hkStringPtr& operator=(const hkStringPtr& other);

    const char* m_stringAndFlag;
};

struct hkBool {
    char m_bool;
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void vfn08();
    virtual void vfn10();
    virtual void deleteThis() const;

    union {
        long m_refCountAndSize;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };

    __forceinline void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal + 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refCountAndSize), nextVal, oldVal) != oldVal);
        }
    }

    __forceinline void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refCountAndSize), nextVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(nextVal) == 0) {
                deleteThis();
            }
        }
    }
};

class hkbGenerator : public hkReferencedObject {};
class hkbModifier : public hkReferencedObject {};
class hkbCustomIdSelector : public hkReferencedObject {};

template <class T>
struct hkRefPtr {
    T* m_pntr;

    __forceinline hkRefPtr(const hkRefPtr& rp) {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        m_pntr = rp.m_pntr;
    }

    __forceinline ~hkRefPtr() {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    __forceinline hkRefPtr& operator=(const hkRefPtr& rp) {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
        return *this;
    }
};

template <class T>
struct hkPodArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline hkPodArray& operator=(const hkPodArray& a) {
        int32_t cap = m_capacityAndFlags & 0x3fffffff;
        if (cap < a.m_size) {
            if ((m_capacityAndFlags & 0x80000000) == 0) {
                hkContainerHeapAllocator::get().bufFree(m_data, cap * static_cast<int32_t>(sizeof(T)));
            }
            int32_t req = a.m_size * static_cast<int32_t>(sizeof(T));
            m_data = static_cast<T*>(hkContainerHeapAllocator::get().bufAlloc(req));
            m_capacityAndFlags = req / static_cast<int32_t>(sizeof(T));
        }
        int32_t n = a.m_size;
        m_size = n;
        T* dst = m_data;
        const T* src = a.m_data;
        for (int32_t i = 0; i < n; ++i) {
            dst[i] = src[i];
        }
        return *this;
    }
};

template <class T>
struct hkObjArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline hkObjArray& operator=(const hkObjArray& other) {
        int32_t oldSize = m_size;
        int32_t newSize = other.m_size;
        int32_t minSize = (newSize > oldSize) ? oldSize : newSize;
        int32_t cap = m_capacityAndFlags & 0x3fffffff;
        if (cap < newSize) {
            int32_t doubled = cap + cap;
            int32_t req = (newSize < doubled) ? doubled : newSize;
            hkArrayUtil::_reserve(hkContainerHeapAllocator::get(), this, req, static_cast<int32_t>(sizeof(T)));
        }
        T* destroyBase = m_data + newSize;
        for (int32_t i = oldSize - newSize - 1; i >= 0; --i) {
            destroyBase[i].~T();
        }
        const T* srcAssign = other.m_data;
        T* dstAssign = m_data;
        for (int32_t i = 0; i < minSize; ++i) {
            dstAssign[i] = srcAssign[i];
        }
        const T* src = other.m_data + minSize;
        T* dst = m_data + minSize;
        int32_t extra = newSize - minSize;
        for (int32_t i = 0; i < extra; ++i) {
            new (dst + i) T(src[i]);
        }
        m_size = newSize;
        return *this;
    }
};

struct hkbCustomTestGeneratorComplexTypes {
    virtual ~hkbCustomTestGeneratorComplexTypes();
    hkbCustomTestGeneratorComplexTypes& operator=(const hkbCustomTestGeneratorComplexTypes& rhs);

    uint8_t unk08[0x178];
};

struct hkbCustomTestGeneratorNestedTypesBase : public hkbCustomTestGeneratorComplexTypes {
    virtual ~hkbCustomTestGeneratorNestedTypesBase();
    hkbCustomTestGeneratorNestedTypesBase& operator=(const hkbCustomTestGeneratorNestedTypesBase& __that);

    hkbGenerator* m_nestedTypeHkbGeneratorPtr;
    hkRefPtr<hkbGenerator> m_nestedTypeHkbGeneratorRefPtr;
    hkbModifier* m_nestedTypeHkbModifierPtr;
    hkRefPtr<hkbModifier> m_nestedTypeHkbModifierRefPtr;
    hkbCustomIdSelector* m_nestedTypeHkbCustomIdSelectorPtr;
    hkRefPtr<hkbCustomIdSelector> m_nestedTypeHkbCustomIdSelectorRefPtr;
    hkPodArray<bool> m_nestedTypeArrayBool;
    hkPodArray<hkBool> m_nestedTypeArrayHkBool;
    hkPodArray<const char*> m_nestedTypeArrayCString;
    hkObjArray<hkStringPtr> m_nestedTypeArrayHkStringPtr;
    hkPodArray<signed char> m_nestedTypeArrayHkInt8;
    hkPodArray<short> m_nestedTypeArrayHkInt16;
    hkPodArray<int> m_nestedTypeArrayHkInt32;
    hkPodArray<unsigned char> m_nestedTypeArrayHkUint8;
    hkPodArray<unsigned short> m_nestedTypeArrayHkUint16;
    hkPodArray<unsigned int> m_nestedTypeArrayHkUint32;
    hkPodArray<float> m_nestedTypeArrayHkReal;
    hkPodArray<hkbGenerator*> m_nestedTypeArrayHkbGeneratorPtr;
    hkObjArray<hkRefPtr<hkbGenerator> > m_nestedTypeArrayHkbGeneratorRefPtr;
    hkPodArray<hkbModifier*> m_nestedTypeArrayHkbModifierPtr;
    hkObjArray<hkRefPtr<hkbModifier> > m_nestedTypeArrayHkbModifierRefPtr;
    hkPodArray<hkbCustomIdSelector*> m_nestedTypeArrayHkbCustomIdSelectorPtr;
    hkObjArray<hkRefPtr<hkbCustomIdSelector> > m_nestedTypeArrayHkbCustomIdSelectorRefPtr;
};

// src: PC_PDB_2019 0x141f4dd80
hkbCustomTestGeneratorNestedTypesBase& hkbCustomTestGeneratorNestedTypesBase::operator=(
    const hkbCustomTestGeneratorNestedTypesBase& __that) {
    hkbCustomTestGeneratorComplexTypes::operator=(__that);
    m_nestedTypeHkbGeneratorPtr = __that.m_nestedTypeHkbGeneratorPtr;
    m_nestedTypeHkbGeneratorRefPtr = __that.m_nestedTypeHkbGeneratorRefPtr;
    m_nestedTypeHkbModifierPtr = __that.m_nestedTypeHkbModifierPtr;
    m_nestedTypeHkbModifierRefPtr = __that.m_nestedTypeHkbModifierRefPtr;
    m_nestedTypeHkbCustomIdSelectorPtr = __that.m_nestedTypeHkbCustomIdSelectorPtr;
    m_nestedTypeHkbCustomIdSelectorRefPtr = __that.m_nestedTypeHkbCustomIdSelectorRefPtr;
    m_nestedTypeArrayBool = __that.m_nestedTypeArrayBool;
    m_nestedTypeArrayHkBool = __that.m_nestedTypeArrayHkBool;
    m_nestedTypeArrayCString = __that.m_nestedTypeArrayCString;
    m_nestedTypeArrayHkStringPtr = __that.m_nestedTypeArrayHkStringPtr;
    m_nestedTypeArrayHkInt8 = __that.m_nestedTypeArrayHkInt8;
    m_nestedTypeArrayHkInt16 = __that.m_nestedTypeArrayHkInt16;
    m_nestedTypeArrayHkInt32 = __that.m_nestedTypeArrayHkInt32;
    m_nestedTypeArrayHkUint8 = __that.m_nestedTypeArrayHkUint8;
    m_nestedTypeArrayHkUint16 = __that.m_nestedTypeArrayHkUint16;
    m_nestedTypeArrayHkUint32 = __that.m_nestedTypeArrayHkUint32;
    m_nestedTypeArrayHkReal = __that.m_nestedTypeArrayHkReal;
    m_nestedTypeArrayHkbGeneratorPtr = __that.m_nestedTypeArrayHkbGeneratorPtr;
    m_nestedTypeArrayHkbGeneratorRefPtr = __that.m_nestedTypeArrayHkbGeneratorRefPtr;
    m_nestedTypeArrayHkbModifierPtr = __that.m_nestedTypeArrayHkbModifierPtr;
    m_nestedTypeArrayHkbModifierRefPtr = __that.m_nestedTypeArrayHkbModifierRefPtr;
    m_nestedTypeArrayHkbCustomIdSelectorPtr = __that.m_nestedTypeArrayHkbCustomIdSelectorPtr;
    m_nestedTypeArrayHkbCustomIdSelectorRefPtr = __that.m_nestedTypeArrayHkbCustomIdSelectorRefPtr;
    return *this;
}
}   // namespace ns_hkbCustomTestGeneratorNestedTypesBase_operator_assign
