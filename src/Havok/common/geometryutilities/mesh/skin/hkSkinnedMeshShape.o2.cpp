// Functions of Havok/common/geometryutilities/mesh/skin/hkSkinnedMeshShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <stdint.h>
#include <emmintrin.h>
#include <cstdint>

// @f4 0x141f57e40
namespace ns_hkStorageSkinnedMeshShape_ctor_hkFinishLoadedObjectFlag {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    unsigned char m50; // +0x50
};

extern unsigned char hkStorageSkinnedMeshShape_vftable[];
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void*, int);
void hkSkinnedMeshShape_ctor_hkFinishLoadedObjectFlag(void*, int);

void* hkStorageSkinnedMeshShape_ctor(Object* apArg1, int apArg2)
{
    hkSkinnedMeshShape_ctor_hkFinishLoadedObjectFlag(apArg1, apArg2);
    apArg1->m0 = hkStorageSkinnedMeshShape_vftable;
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(&apArg1->m50, apArg2);
    return apArg1;
}
}   // namespace ns_hkStorageSkinnedMeshShape_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f57e80
namespace ns_hkStorageSkinnedMeshShape_getNumBoneSections {
// src: PC_PDB_2019 0x141f57e80
class hkStorageSkinnedMeshShape {
public:
    virtual int getNumBoneSections() const;
};

int hkStorageSkinnedMeshShape::getNumBoneSections() const
{
    return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 0x38);
}
}   // namespace ns_hkStorageSkinnedMeshShape_getNumBoneSections

// @f4 0x141f57e90
namespace ns_hkStorageSkinnedMeshShape_getBoneSection {
extern void hkSkinnedMeshShape_BoneSection_operator_assign(uint64_t, uint64_t);

void hkStorageSkinnedMeshShape_getBoneSection(int64_t argument1,int argument2,uint64_t argument3)
{
  hkSkinnedMeshShape_BoneSection_operator_assign((uint64_t)(argument3), (uint64_t)((int64_t)argument2 * 0x10 + *(int64_t *)(argument1 + 0x30)));
  return;
}
}   // namespace ns_hkStorageSkinnedMeshShape_getBoneSection

// @f4 0x141f57eb0
namespace ns_hkStorageSkinnedMeshShape_getBoneSet {
// src: PC_PDB_2019 0x141f57eb0

class hkStringPtr
{
public:
    void* m_stringAndFlag;
};

template <typename T>
class hkArray
{
public:
    T& operator[](int index) const { return m_data[index]; }

private:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, int MaxValue, typename Discriminant>
struct hkHandle
{
    T m_value;
};

class hkSkinnedMeshShape
{
public:
    struct BoneSet
    {
        unsigned short m_boneBufferOffset;
        unsigned short m_numBones;
    };

    struct BoneSetIdDiscriminant
    {
    };

    struct BoneSection
    {
    };

    struct Part
    {
    };

    virtual ~hkSkinnedMeshShape();

private:
    unsigned __int64 m_reserved;
};

class hkStorageSkinnedMeshShape : public hkSkinnedMeshShape
{
public:
    virtual void getBoneSet(hkHandle<unsigned short, 65535, BoneSetIdDiscriminant> boneSetId,
                            BoneSet& boneSetOut) const;

private:
    hkArray<short> m_bonesBuffer;
    hkArray<BoneSet> m_boneSets;
    hkArray<BoneSection> m_boneSections;
    hkArray<Part> m_parts;
    hkStringPtr m_name;
};

void hkStorageSkinnedMeshShape::getBoneSet(hkHandle<unsigned short, 65535, BoneSetIdDiscriminant> boneSetId,
                                           BoneSet& boneSetOut) const
{
    boneSetOut = m_boneSets[boneSetId.m_value];
}
}   // namespace ns_hkStorageSkinnedMeshShape_getBoneSet

// @f4 0x141f57ed0
namespace ns_hkStorageSkinnedMeshShape_getBoneSetBones {
class hkMeshShape;

// Havok 2014.1 hkSkinnedMeshShape.h
class hkSkinnedMeshShape : public hkReferencedObject
{
	public:

		struct BoneSetIdDiscriminant;
		typedef hkHandle<hkUint16, 0xFFFF, BoneSetIdDiscriminant> BoneSetId;

		struct BoneSet
		{
			hkUint16 m_boneBufferOffset;
			hkUint16 m_numBones;
		};

		struct BoneSection
		{
			hkRefPtr<hkMeshShape> m_meshBuffer;
			BoneSetId m_startBoneSetId;
			hkInt16 m_numBoneSets;
		};

		struct Part
		{
			int m_startVertex;
			int m_numVertices;
			int m_startIndex;
			int m_numIndices;
			BoneSetId m_boneSetId;
			hkUint16 m_meshSectionIndex;
			hkVector4 m_boundingSphere;
		};

		virtual void getBoneSetBones(BoneSetId boneSetId, hkArray<hkInt16>& bonesOut) const = 0;
};

// Havok 2014.1 hkSkinnedMeshShape.h
class hkStorageSkinnedMeshShape : public hkSkinnedMeshShape
{
	public:

		virtual void getBoneSetBones(BoneSetId boneSetId, hkArray<hkInt16>& bonesOut) const;

	protected:

		hkArray<hkInt16> m_bonesBuffer;
		hkArray<BoneSet> m_boneSets;
		hkArray<BoneSection> m_boneSections;
		hkArray<Part> m_parts;
};

// src: PC_PDB_2019 0x141f57ed0
void hkStorageSkinnedMeshShape::getBoneSetBones(BoneSetId boneSetId, hkArray<hkInt16>& bonesOut) const
{
	const BoneSet& boneSet = m_boneSets[boneSetId.value()];
	bonesOut.setSize(0);
	bonesOut.append(&m_bonesBuffer[boneSet.m_boneBufferOffset], boneSet.m_numBones);
}
}   // namespace ns_hkStorageSkinnedMeshShape_getBoneSetBones

// @f4 0x141f57f60
namespace ns_hkStorageSkinnedMeshShape_getNumParts {
// src: PC_PDB_2019 0x141f57f60
class hkStorageSkinnedMeshShape {
public:
    virtual int getNumParts() const;
};

int hkStorageSkinnedMeshShape::getNumParts() const
{
    return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 0x48);
}
}   // namespace ns_hkStorageSkinnedMeshShape_getNumParts

// @f4 0x141f57f70
namespace ns_hkStorageSkinnedMeshShape_getPart {
struct Object
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint16_t unk10;
    uint16_t unk12;
    uint8_t unk14;
    uint8_t unk15;
    uint8_t unk16;
    uint8_t unk17;
    uint8_t unk18;
    uint8_t unk19;
    uint8_t unk1a;
    uint8_t unk1b;
    uint8_t unk1c;
    uint8_t unk1d;
    uint8_t unk1e;
    uint8_t unk1f;
    uint8_t unk20[16];
};

struct Container
{
    uint8_t unk00[0x40];
    Object* entries;
};

void hkStorageSkinnedMeshShape_getPart(Container* container, int index, Object* out)
{
    Object* entry = &container->entries[index];
    out->unk00 = entry->unk00;
    out->unk04 = entry->unk04;
    out->unk08 = entry->unk08;
    out->unk0c = entry->unk0c;
    out->unk10 = entry->unk10;
    out->unk12 = entry->unk12;
    __m128 vec = _mm_load_ps((const float*)&entry->unk20[0]);
    _mm_store_ps((float*)&out->unk20[0], vec);
}
}   // namespace ns_hkStorageSkinnedMeshShape_getPart

// @f4 0x141f57fc0
namespace ns_hkStorageSkinnedMeshShape_sortParts {
struct Container
{
    uint8_t unk00[0x40];
    void* items;
    int32_t count;
};

void hkAlgorithm_quickSortRecursive_hkSkinnedMeshShape(void* items, int32_t index, int32_t count, void* callback);

void hkSkinnedMeshShape_Part_less();

void hkStorageSkinnedMeshShape_sortParts(Container* container)
{
    int32_t count = container->count;
    if (count <= 1)
        return;

    hkAlgorithm_quickSortRecursive_hkSkinnedMeshShape(container->items, 0, count - 1, (void*)&hkSkinnedMeshShape_Part_less);
}
}   // namespace ns_hkStorageSkinnedMeshShape_sortParts

// @f4 0x141f57ff0
namespace ns_hkStorageSkinnedMeshShape_addBoneSection {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int numBytes);
};

extern char hkContainerHeapAllocator_s_alloc;

class hkContainerHeapAllocator
{
public:
    static hkMemoryAllocator& getInstance()
    {
        return *reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc);
    }
};

template <class T, class Allocator>
class hkArray
{
public:
    int getCapacity() const
    {
        return m_capacityAndFlags & 0x3fffffff;
    }

    T* data() const
    {
        return m_data;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkMeshShape
{
public:
    virtual ~hkMeshShape();

    void addReference() const
    {
        if (m_memSize != 0)
        {
            long oldValue;
            long newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (oldValue & 0xffff0000) | ((oldValue + 1) & 0xffff);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference() const
    {
        if (m_memSize != 0)
        {
            long oldValue;
            long newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (oldValue & 0xffff0000) | ((oldValue - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if (static_cast<uint16_t>(newValue) == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        mutable long m_memSizeAndRefCount;
        struct
        {
            uint16_t m_refCount;
            uint16_t m_memSize;
        };
    };

    void deleteThisReferencedObject() const
    {
        void** vtbl = *(void***)this;
        ((void(__cdecl*)(const hkMeshShape*))vtbl[3])(this);
    }
};

struct hkHandle
{
    uint16_t m_value;
};

struct BoneSection
{
    hkMeshShape* m_shape;
    uint16_t m_startBoneSetId;
    uint16_t m_numBoneSets;
};

void hkSkinnedMeshShape_BoneSection_ctor_void(BoneSection* section);

class hkStorageSkinnedMeshShape
{
public:
    char pad00[0x28];
    hkArray<BoneSection, hkContainerHeapAllocator> m_boneSections;
    char pad3c[4];

    // src: PC_PDB_2019 0x141f57ff0
    virtual void addBoneSection(hkMeshShape* meshShape, hkHandle startBoneSetId, short numBoneSets);
};

// src: PC_PDB_2019 0x141f57ff0
void hkStorageSkinnedMeshShape::addBoneSection(hkMeshShape* meshShape, hkHandle startBoneSetId, short numBoneSets)
{
    hkArray<BoneSection, hkContainerHeapAllocator>& sections = m_boneSections;
    int capacity = sections.getCapacity();

    if (sections.m_size == capacity)
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator::getInstance(), &sections, sizeof(BoneSection));

    if (sections.data() + sections.m_size)
        hkSkinnedMeshShape_BoneSection_ctor_void(sections.data() + sections.m_size);
    BoneSection* section = sections.data() + sections.m_size;
    sections.m_size = sections.m_size + 1;

    if (meshShape)
        meshShape->addReference();

    hkMeshShape* previous = section->m_shape;
    if (previous)
        previous->removeReference();

    section->m_shape = meshShape;
    uint16_t* p = &section->m_startBoneSetId;
    *p++ = startBoneSetId.m_value;
    *p = (uint16_t)numBoneSets;
}
}   // namespace ns_hkStorageSkinnedMeshShape_addBoneSection

// @f4 0x141f58100
namespace ns_hkStorageSkinnedMeshShape_addPart {
struct IntArray;

struct Object
{
    __m128 unk00;
    __m128 unk10;
    __m128 unk20;
};

struct EntryArray
{
    Object* data;
    int32_t size;
    uint32_t capacityBits;
};

struct Owner
{
    uint8_t unk00[0x40];
    EntryArray array;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,IntArray*,uint32_t);

void hkStorageSkinnedMeshShape_addPart(Owner* owner, const Object* entry)
{
    EntryArray* array = &owner->array;

    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (IntArray*)array, 0x30);

    Object* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->unk00 = entry->unk00;
        slot->unk10 = entry->unk10;
        slot->unk20 = entry->unk20;
    }

    array->size++;
}
}   // namespace ns_hkStorageSkinnedMeshShape_addPart

// @f4 0x141f58170
namespace ns_hkStorageSkinnedMeshShape_getClassType {
extern unsigned char hkStorageSkinnedMeshShapeClass[];

void* hkStorageSkinnedMeshShape_getClassType()
{
    return hkStorageSkinnedMeshShapeClass;
}
}   // namespace ns_hkStorageSkinnedMeshShape_getClassType

// @f4 0x141f58180
namespace ns_hkStorageSkinnedMeshShape_getName {
// src: RTTI 0x141f58180 (hkStorageSkinnedMeshShape, vtable slot 11)

// A Havok string handle: the low bit of the pointer marks the copy that the
// handle itself owns. The shared headers do not describe it.
struct hkStringPtr
{
    const char* c_str() const
    {
        return (const char*)(m_stringAndFlag & ~(unsigned long long)1);
    }

    unsigned long long m_stringAndFlag;
};

class hkStorageSkinnedMeshShape
{
public:
    virtual const char* getName() const;
};

// The shape keeps its name string at this offset; the class layout itself is not
// part of the shared headers.
const char* hkStorageSkinnedMeshShape::getName() const
{
    const hkStringPtr* name = (const hkStringPtr*)((const char*)this + 0x50);
    return name->c_str();
}
}   // namespace ns_hkStorageSkinnedMeshShape_getName

// @f4 0x141f58190
namespace ns_hkStorageSkinnedMeshShape_setName {
struct Object;

struct Object
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
};

void hkStringPtr_operator_assign_char(void*);

void hkStorageSkinnedMeshShape_setName(Object* apArg1)
{
    hkStringPtr_operator_assign_char(&apArg1->m50);
}
}   // namespace ns_hkStorageSkinnedMeshShape_setName

// @f4 0x141f581a0
namespace ns_hkStorageSkinnedMeshShape_addBoneSet {
// src: Havok (hkMemoryAllocator)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

// src: Havok (hkContainerHeapAllocator::s_alloc)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// src: Havok (hkContainerHeapAllocator)
struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// src: Havok (hkArrayUtil)
struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff
    };

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        return m_data[m_size++];
    }

    void _append(hkMemoryAllocator& alloc, const T* a, int numElem);

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkArray<T, Allocator>)
template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    T& expandOne() { return this->_expandOne(Allocator::get()); }
    void append(const T* a, int numElem) { this->_append(Allocator::get(), a, numElem); }
};

// src: PC_PDB_2019 (hkSkinnedMeshShape)
class hkSkinnedMeshShape
{
public:
    struct BoneSetIdDiscriminant;

    struct BoneSet
    {
        unsigned short m_boneBufferOffset;   // 00
        unsigned short m_numBones;           // 02
    };

    struct BoneSection;
    struct Part;

    virtual ~hkSkinnedMeshShape();

    unsigned int m_memSizeAndRefCount;   // 08
};

// src: Havok (hkHandle)
template <class T, T INVALID, class Discriminant>
struct hkHandle
{
    hkHandle(T v) : m_value(v) {}
    T m_value;
};

// src: PC_PDB_2019 (hkStorageSkinnedMeshShape)
class hkStorageSkinnedMeshShape : public hkSkinnedMeshShape
{
public:
    typedef hkHandle<unsigned short, 65535, hkSkinnedMeshShape::BoneSetIdDiscriminant> BoneSetId;

    BoneSetId addBoneSet(const short* boneIndices, int numBones);

    hkArray<short, hkContainerHeapAllocator> m_bonesBuffer;      // 10
    hkArray<BoneSet, hkContainerHeapAllocator> m_boneSets;       // 20
};

// src: PC_PDB_2019 0x141f581a0
hkStorageSkinnedMeshShape::BoneSetId hkStorageSkinnedMeshShape::addBoneSet(const short* boneIndices, int numBones)
{
    const BoneSetId boneSetId((unsigned short)m_boneSets.getSize());
    BoneSet& boneSet = m_boneSets.expandOne();
    boneSet.m_boneBufferOffset = (unsigned short)m_bonesBuffer.getSize();
    boneSet.m_numBones = (unsigned short)numBones;
    m_bonesBuffer.append(boneIndices, numBones);
    return boneSetId;
}
}   // namespace ns_hkStorageSkinnedMeshShape_addBoneSet

// @f4 0x141f58290
namespace ns_hkArrayUtil_construct_hkSkinnedMeshShape_BoneSection {
struct Item16
{
    uint8_t unk00[0x10];
};

void hkSkinnedMeshShape_BoneSection_ctor_void(Item16* item);

void hkArrayUtil_construct_hkSkinnedMeshShape_BoneSection(Item16* items, int count)
{
    if (count <= 0)
        return;

    uint64_t remaining = (uint32_t)count;
    Item16* current = items;
    do
    {
        if (current != 0)
            hkSkinnedMeshShape_BoneSection_ctor_void(current);
        current = (Item16*)((uint8_t*)current + 0x10);
        --remaining;
    } while (remaining != 0);
}
}   // namespace ns_hkArrayUtil_construct_hkSkinnedMeshShape_BoneSection

// @f4 0x141f58320
namespace ns_hkArrayUtil_destruct_hkSkinnedMeshShape_BoneSection {
// hkArrayUtil_destruct_hkSkinnedMeshShape_BoneSection: destroys a run of 16-byte entries that each hold a reference-counted object pointer, from the last
// to the first, releasing each reference (the out-of-line copy of the SDK's hkArrayUtil::destruct for such entries).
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
    static void hkArrayUtil_destruct_hkSkinnedMeshShape_BoneSection(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            static_cast<T*>(t)[i].~T();
    }
};

struct Entry
{
    hkRefPtr<hkReferencedObject> object;
    uint8_t unknown008[0x8];
};

template void hkArrayUtil::hkArrayUtil_destruct_hkSkinnedMeshShape_BoneSection<Entry>(Entry* t, int n);
}   // namespace ns_hkArrayUtil_destruct_hkSkinnedMeshShape_BoneSection

// @f4 0x141f583f0
namespace ns_hkAlgorithm_quickSortRecursive_hkSkinnedMeshShape {
// src: PC_PDB_2019 0x141f583f0

class hkBool {
    char m_bool;
public:
    __forceinline hkBool() {}
    __forceinline hkBool(bool b) : m_bool(static_cast<char>(b)) {}
    __forceinline operator bool() const { return m_bool != 0; }
};

template <typename TYPE, uint32_t INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle {
    TYPE m_value;
    __forceinline hkHandle() {}
    __forceinline hkHandle& operator=(hkHandle other) {
        m_value = other.m_value;
        return *this;
    }
};

template <typename T>
struct hkPadSpu {
    T m_storage;
    __forceinline hkPadSpu() {}
    __forceinline void operator=(T val) { m_storage = val; }
    __forceinline operator T() const { return m_storage; }
};

struct __declspec(align(16)) hkVector4f {
    __m128 m_quad;
    __forceinline void operator=(const hkVector4f& v) {
        m_quad = v.m_quad;
    }
};

class hkSkinnedMeshShape { public: struct BoneSetIdDiscriminant {};
struct Part { int m_startVertex; int m_numVertices; int m_startIndex; int m_numIndices; hkHandle<uint16_t, 65535, BoneSetIdDiscriminant> m_boneSetId; uint16_t m_meshSectionIndex; hkVector4f m_boundingSphere; }; };

namespace hkAlgorithm {
template <typename T> class less { public: __forceinline int operator()(const T& a, const T& b) const { return (a < b); } };
template <typename T, typename L> void quickSortRecursive(T* pArr, int d, int h, L cmpLess);
}
typedef bool (*CmpFn_t)(const hkSkinnedMeshShape::Part&, const hkSkinnedMeshShape::Part&);
template <>
void hkAlgorithm::quickSortRecursive<hkSkinnedMeshShape::Part, CmpFn_t>(hkSkinnedMeshShape::Part* pArr, int d, int h, CmpFn_t cmpLess) {
    int i, j;
    __declspec(align(16)) hkSkinnedMeshShape::Part str;
begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];
    do {
        while (cmpLess(pArr[j], str)) { j++; }
        while (cmpLess(str, pArr[i])) { i--; }
        if (i >= j) {
            if (i != j) {
                hkSkinnedMeshShape::Part* pi = pArr + i;
                hkSkinnedMeshShape::Part* pj = pArr + j;
                __declspec(align(16)) hkSkinnedMeshShape::Part zal;
                zal = *pi; *pi = *pj; *pj = zal;
            }
            i--;
            j++;
        }
    } while (j <= i);
    if (d < i) { quickSortRecursive(pArr, d, i, cmpLess); }
    if (j < h) { d = j; goto begin; }
}
}   // namespace ns_hkAlgorithm_quickSortRecursive_hkSkinnedMeshShape

// @f4 0x141f58890
namespace ns_hkArray_hkMeshShape_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141f58890)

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
}   // namespace ns_hkArray_hkMeshShape_hkContainerHeapAllocator_dtor

// @f4 0x141f588f0
namespace ns_hkArray_hkSkinnedMeshShape_BoneSection_hkContainerHeapAllocator_dtor {
class hkMemoryAllocator
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void bufFree(void* p, int numBytes);   // 0x20
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
inline hkMemoryAllocator& hkContainerHeapAllocator_get() { return hkContainerHeapAllocator_s_alloc; }

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Slot1();
    virtual void Slot2();
    virtual void deleteThisReferencedObject();   // 0x18

    void removeReference()
    {
        if (m_memSizeAndFlags)
        {
            long expected;
            long updated;
            do
            {
                expected = m_refAndSize;
                updated = (((expected - 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange(&m_refAndSize, updated, expected) != expected);
            if ((updated & 0xffff) == 0)
                deleteThisReferencedObject();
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

struct hkContainerHeapAllocator {};

struct hkSkinnedMeshShape
{
    struct BoneSection
    {
        hkReferencedObject* m_startBoneIndex;   // 0x00
        int m_numBones;                         // 0x08
        int m_pad;

        ~BoneSection()
        {
            if (m_startBoneIndex)
                m_startBoneIndex->removeReference();
            m_startBoneIndex = 0;
        }
    };
};

template <typename T, typename A>
class hkArray
{
public:
    ~hkArray();
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141f588f0
template <>
hkArray<hkSkinnedMeshShape::BoneSection, hkContainerHeapAllocator>::~hkArray()
{
    hkSkinnedMeshShape::BoneSection* data = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        data[i].~BoneSection();
    m_size = 0;
    if (m_capacityAndFlags >= 0)
        hkContainerHeapAllocator_get().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(hkSkinnedMeshShape::BoneSection));
    m_data = 0;
    m_capacityAndFlags = (int)0x80000000;
}
}   // namespace ns_hkArray_hkSkinnedMeshShape_BoneSection_hkContainerHeapAllocator_dtor

// @f4 0x141f589c0
namespace ns_hkArray_hkSkinnedMeshShape_BoneSet_hkContainerHeapAllocator_dtor {
// The heap every buffer's block comes from: an object with a virtual free entry.
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

// A block of values with the count of them and the flags that count carries.
struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

// Frees the buffer's block and marks the buffer empty.
void hkArray_hkSkinnedMeshShape_BoneSet_hkContainerHeapAllocator_dtor(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_hkSkinnedMeshShape_BoneSet_hkContainerHeapAllocator_dtor

// @f4 0x141f58a20
namespace ns_hkArray_hkSkinnedMeshShape_Part_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141f58a20)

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
}   // namespace ns_hkArray_hkSkinnedMeshShape_Part_hkContainerHeapAllocator_dtor

// @f4 0x141f58ac0
namespace ns_hkStorageSkinnedMeshShape_dtor {
// Reference-counted mesh object: the low half of m_memSizeAndRefCount is the count.
class MeshReferenced
{
public:
    virtual ~MeshReferenced();
    virtual void firstVirtual();
    virtual void secondVirtual();
    virtual void deleteThisReferencedObject();

    unsigned int m_memSizeAndRefCount; // +8
};

// A bone section owns a reference to the mesh buffer it points at.
struct BoneSection
{
    ~BoneSection()
    {
        MeshReferenced* mesh = m_meshBuffer;
        if (mesh != nullptr && (unsigned short)(mesh->m_memSizeAndRefCount >> 16) != 0) {
            unsigned int oldCount;
            unsigned int newCount;
            do {
                oldCount = mesh->m_memSizeAndRefCount;
                newCount = (oldCount & 0xffff0000u) | (((oldCount & 0xffffu) - 1u) & 0xffffu);
            } while (!hkAtomic::compareAndSwap<hkUint32>(&mesh->m_memSizeAndRefCount, oldCount, newCount));
            if ((unsigned short)newCount == 0)
                mesh->deleteThisReferencedObject();
        }
        m_meshBuffer = nullptr;
    }

    MeshReferenced* m_meshBuffer; // +0
    unsigned __int64 m_reserved;  // +8
};

struct BoneSet
{
    unsigned int m_id;
};

struct Part
{
    unsigned __int64 m_data[6];
};

struct StorageMeshShape
{
    unsigned __int64 m_baseData[2];                              // +0x00
    hkArray<short, hkContainerHeapAllocator> m_bonesBuffer;       // +0x10
    hkArray<BoneSet, hkContainerHeapAllocator> m_boneSets;        // +0x20
    hkArray<BoneSection, hkContainerHeapAllocator> m_boneSections;// +0x30
    hkArray<Part, hkContainerHeapAllocator> m_parts;              // +0x40
    hkStringPtr m_name;                                           // +0x50
};

void hkStringPtr_dtor(hkStringPtr* name);
void hkSkinnedMeshShape_dtor(StorageMeshShape* shape);

void hkStorageSkinnedMeshShape_dtor(StorageMeshShape* shape) // src: PC_PDB_2019 0x141f58ac0
{
    hkStringPtr_dtor(&shape->m_name);
    shape->m_parts.clearAndDeallocate();
    shape->m_boneSections.clearAndDeallocate();
    shape->m_boneSets.clearAndDeallocate();
    shape->m_bonesBuffer.clearAndDeallocate();
    hkSkinnedMeshShape_dtor(shape);
}
}   // namespace ns_hkStorageSkinnedMeshShape_dtor

// @f4 0x141f58c40
namespace ns_hkSkinnedMeshShape_operator_delete {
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

void hkSkinnedMeshShape_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkSkinnedMeshShape_operator_delete

// @f4 0x141f58c90
namespace ns_hkStorageSkinnedMeshShape_operator_delete {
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

void hkStorageSkinnedMeshShape_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkStorageSkinnedMeshShape_operator_delete

// @f4 0x141f58cf0
namespace ns_hkRefPtr_hkMeshShape_operator_assign_hkRefPtr_hkMeshShape {
// src: PC_PDB_2019 0x14165cd30 (twin 0x141f58cf0)

struct hkRefObj {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal + 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct hkRefPtr {
    const hkRefObj* m_pntr;

    void hkRefPtr_hkMeshShape_operator_assign(const hkRefPtr& rp) {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }
};

void call(hkRefPtr* a, const hkRefPtr& b) {
    a->hkRefPtr_hkMeshShape_operator_assign(b);
}
}   // namespace ns_hkRefPtr_hkMeshShape_operator_assign_hkRefPtr_hkMeshShape

// @f4 0x141f58d90
namespace ns_hkRefPtr_hkMeshShape_operator_assign_hkSkinnedMeshShape {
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

// src: PC_PDB_2019 0x141f58d90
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
}   // namespace ns_hkRefPtr_hkMeshShape_operator_assign_hkSkinnedMeshShape

// @f4 0x141f58e20
namespace ns_hkSkinnedMeshShape_BoneSection_operator_assign {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    unsigned short m8; // +0x8
    unsigned short ma; // +0xa
};

struct Object2
{
    void* m0; // +0x0
    unsigned short m8; // +0x8
    unsigned short ma; // +0xa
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

void* hkSkinnedMeshShape_BoneSection_operator_assign(Object2* apArg1, Object* apArg2)
{
    if (apArg2->m0 != 0)
    {
        HkAddReference(apArg2->m0);
    }
    if (apArg1->m0 != 0)
    {
        HkRemoveReference(apArg1->m0);
    }
    apArg1->m0 = apArg2->m0;
    apArg1->m8 = apArg2->m8;
    apArg1->ma = apArg2->ma;
    return apArg1;
}
}   // namespace ns_hkSkinnedMeshShape_BoneSection_operator_assign

// @f4 0x141f58f90
namespace ns_hkSkinnedMeshShape_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkSkinnedMeshShape_dtor(void* self);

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
    hkSkinnedMeshShape_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkSkinnedMeshShape_scalar_deleting_dtor

// @f4 0x141f58ff0
namespace ns_hkStorageSkinnedMeshShape_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkStorageSkinnedMeshShape_dtor(void* self);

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
    hkStorageSkinnedMeshShape_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x58 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkStorageSkinnedMeshShape_scalar_deleting_dtor
