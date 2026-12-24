// Functions of Havok/animation/animation/deform/skinning/hkaMeshBinding in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>

// @f4 0x141a69aa0
namespace ns_hkaMeshBinding_ctor_void {
// src: PC_PDB_2019 0x141a69aa0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkReferencedObject
{
public:
    hkReferencedObject() : unk08((uint32_t)0xffff0001) {}
    virtual ~hkReferencedObject();

    uint32_t unk08;   // 08
    uint8_t pad0C[0x4];
};

struct hkRefPtr_hkxMesh
{
    hkRefPtr_hkxMesh() : unk00(0) {}

    uint64_t unk00;   // 00
};

class hkStringPtr
{
public:
    hkStringPtr();
    ~hkStringPtr();

    uint8_t data[0x8];
};

struct hkRefPtr_hkaSkeleton
{
    hkRefPtr_hkaSkeleton() : unk00(0) {}

    uint64_t unk00;   // 00
};

struct hkArray_hkaMeshBinding_Mapping_hkContainerHeapAl_5bd9
{
    hkArray_hkaMeshBinding_Mapping_hkContainerHeapAl_5bd9() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_hkTransformf_hkContainerHeapAllocator
{
    hkArray_hkTransformf_hkContainerHeapAllocator() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

class hkaMeshBinding : public hkReferencedObject
{
public:
    hkaMeshBinding();

    hkRefPtr_hkxMesh m_mesh;   // 10 hkRefPtr<hkxMesh>
    hkStringPtr m_originalSkeletonName;   // 18
    hkStringPtr m_name;   // 20
    hkRefPtr_hkaSkeleton m_skeleton;   // 28 hkRefPtr<hkaSkeleton>
    hkArray_hkaMeshBinding_Mapping_hkContainerHeapAl_5bd9 m_mappings;   // 30 hkArray<hkaMeshBinding::Mapping,hkContainerHeapAllocator>
    hkArray_hkTransformf_hkContainerHeapAllocator m_boneFromSkinMeshTransforms;   // 40 hkArray<hkTransformf,hkContainerHeapAllocator>
};

hkaMeshBinding::hkaMeshBinding()
    : m_mesh(), m_originalSkeletonName(), m_name(), m_skeleton(), m_mappings(), m_boneFromSkinMeshTransforms()
{
}
}   // namespace ns_hkaMeshBinding_ctor_void

// @f4 0x141a69b10
namespace ns_hkaMeshBinding_dtor {
// src: PC_PDB_2019 0x141a69b10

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

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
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

class hkStringPtr {
public:
    const char* m_stringAndFlag;
    ~hkStringPtr();
};

struct Elem64 {
    uint8_t b[64];
};

class hkaMeshBinding : public hkReferencedObject {
public:
    virtual ~hkaMeshBinding();
    hkRefPtr<hkReferencedObject> m_unk10; // +0x10
    hkStringPtr m_unk18;                  // +0x18
    hkStringPtr m_unk20;                  // +0x20
    hkRefPtr<hkReferencedObject> m_unk28; // +0x28
    hkObjArray<hkPodArray<uint16_t> > m_unk30; // +0x30
    hkPodArray<Elem64> m_unk40;           // +0x40
};

hkaMeshBinding::~hkaMeshBinding() {
}
}   // namespace ns_hkaMeshBinding_dtor

// @f4 0x141a69cc0
namespace ns_hkaMeshBinding_ctor_hkFinishLoadedObjectFlag {
// Passed to constructors that fix up objects loaded from packfiles.
class hkFinishLoadedObjectFlag {
public:
    int m_finishing;
};

// The base of Havok's reference-counted objects.
class hkReferencedObject {
public:
    hkReferencedObject(hkFinishLoadedObjectFlag) {}
    virtual ~hkReferencedObject();

    uint16_t m_memSizeAndFlags;
    uint16_t m_referenceCount;
};

template <class T>
class hkRefPtr {
public:
    T* m_pntr;
};

// A string owned when the low bit of the pointer is set.
class hkStringPtr {
public:
    hkStringPtr(hkFinishLoadedObjectFlag f);

    const char* m_stringAndFlag;
};

template <class T>
class hkArray {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkxMesh;
class hkaSkeleton;

// Binds a skinned mesh to a skeleton.
class hkaMeshBinding : public hkReferencedObject {
public:
    struct Mapping {
        hkArray<short> m_mapping;
    };

    hkaMeshBinding(hkFinishLoadedObjectFlag f);
    virtual ~hkaMeshBinding();

    hkRefPtr<hkxMesh> m_mesh;
    hkStringPtr m_originalSkeletonName;
    hkStringPtr m_name;
    hkRefPtr<hkaSkeleton> m_skeleton;
    hkArray<Mapping> m_mappings;
    hkArray<char[64]> m_boneFromSkinMeshTransforms;
};

// src: PC_PDB_2019 0x141a69cc0
hkaMeshBinding::hkaMeshBinding(hkFinishLoadedObjectFlag f)
    : hkReferencedObject(f), m_originalSkeletonName(f), m_name(f)
{
}
}   // namespace ns_hkaMeshBinding_ctor_hkFinishLoadedObjectFlag
