// Functions of bsanimation/BShkbAnimationGraph in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <xmmintrin.h>
#include "BSTArray.h"

// @f4 0x141634190
namespace ns_hkaSkeleton_ctor_hkaSkeleton {
// hkaSkeleton copy constructor (src: RTTI vtable ??_7hkaSkeleton@@6B@).
// Havok container code written out from the game: every hkArray member is
// copied with the POD or non-POD hkArray copy rules.

class hkMemoryAllocator
{
public:
	virtual ~hkMemoryAllocator();
	virtual void* blockAlloc(int numBytes);
	virtual void blockFree(void* p, int numBytes);
	virtual void* bufAlloc(int& reqNumBytesInOut);
	virtual void bufFree(void* p, int numBytes);
};

// hkContainerHeapAllocator::s_alloc
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

static inline hkMemoryAllocator& ContainerHeap() { return hkContainerHeapAllocator_s_alloc; }

struct hkResult { int m_enum; };

void hkArrayUtil_reserve(hkResult* out, hkMemoryAllocator* alloc, void* array, int numElements, int sizeElem);

class hkStringPtr
{
public:
	hkStringPtr() { hkStringPtr_ctor_void(); }
	hkStringPtr(const hkStringPtr& s) { hkStringPtr_ctor_hkStringPtr(s); }
	~hkStringPtr() { hkStringPtr_dtor(); }
	hkStringPtr& operator=(const hkStringPtr& s) { hkStringPtr_operator_assign_hkStringPtr(s); return *this; }

	void hkStringPtr_ctor_void();
	void hkStringPtr_ctor_hkStringPtr(const hkStringPtr& s);
	void hkStringPtr_dtor();
	void hkStringPtr_operator_assign_hkStringPtr(const hkStringPtr& s);

	const char* m_stringAndFlag;
};

class hkReferencedObject
{
public:
	hkReferencedObject(const hkReferencedObject&) { m_memSizeAndRefCount = 0xffff0001; }
	virtual ~hkReferencedObject();
	virtual void unk08();
	virtual void unk10();
	virtual void deleteThisReferencedObject();

	void addReference()
	{
		if (m_memSize != 0)
		{
			long oldValue;
			long newValue;
			do
			{
				oldValue = m_refCountValue;
				newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
			} while (_InterlockedCompareExchange(&m_refCountValue, newValue, oldValue) != oldValue);
		}
	}

	void removeReference()
	{
		if (m_memSize != 0)
		{
			long oldValue;
			long newValue;
			do
			{
				oldValue = m_refCountValue;
				newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
			} while (_InterlockedCompareExchange(&m_refCountValue, newValue, oldValue) != oldValue);
			if ((uint16_t)newValue == 0)
				deleteThisReferencedObject();
		}
	}

	union
	{
		uint32_t m_memSizeAndRefCount;
		long m_refCountValue;
		struct
		{
			uint16_t m_refCount;
			uint16_t m_memSize;
		};
	};
};

template <class T>
class hkRefPtr
{
public:
	hkRefPtr(const hkRefPtr& rp)
	{
		if (rp.m_pntr)
			rp.m_pntr->addReference();
		m_pntr = rp.m_pntr;
	}
	~hkRefPtr()
	{
		if (m_pntr)
			m_pntr->removeReference();
		m_pntr = 0;
	}
	T* m_pntr;
};

class hkLocalFrame : public hkReferencedObject
{
};

class hkVector4
{
public:
	hkVector4& operator=(const hkVector4& v) { m_quad = v.m_quad; return *this; }
	__m128 m_quad;
};

class hkQuaternion
{
public:
	hkQuaternion& operator=(const hkQuaternion& q) { m_vec = q.m_vec; return *this; }
	hkVector4 m_vec;
};

struct hkQsTransform
{
	hkVector4 m_translation;
	hkQuaternion m_rotation;
	hkVector4 m_scale;
};

struct hkaBone
{
	hkaBone(const hkaBone& b) { *this = b; }
	hkaBone& operator=(const hkaBone& b)
	{
		if (this != &b)
		{
			m_name = b.m_name;
			m_lockTranslation = b.m_lockTranslation;
		}
		return *this;
	}
	hkStringPtr m_name;
	bool m_lockTranslation;
};

struct hkaSkeletonLocalFrameOnBone
{
	hkaSkeletonLocalFrameOnBone& operator=(const hkaSkeletonLocalFrameOnBone& o) { hkaSkeleton_LocalFrameOnBone_operator_assign(o); return *this; }
	void hkaSkeleton_LocalFrameOnBone_operator_assign(const hkaSkeletonLocalFrameOnBone& o);

	hkRefPtr<hkLocalFrame> m_localFrame;
	int16_t m_boneIndex;
};

struct hkaSkeletonPartition
{
	hkStringPtr m_name;
	int16_t m_startBoneIndex;
	int16_t m_numBones;
};

template <class T>
class hkArray
{
public:
	enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };

	hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

	int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

class hkaSkeleton : public hkReferencedObject
{
public:
	hkaSkeleton(const hkaSkeleton& skel);
	virtual ~hkaSkeleton();

	hkStringPtr m_name;
	hkArray<int16_t> m_parentIndices;
	hkArray<hkaBone> m_bones;
	hkArray<hkQsTransform> m_referencePose;
	hkArray<float> m_referenceFloats;
	hkArray<hkStringPtr> m_floatSlots;
	hkArray<hkaSkeletonLocalFrameOnBone> m_localFrames;
	hkArray<hkaSkeletonPartition> m_partitions;
};


hkaSkeleton::hkaSkeleton(const hkaSkeleton& skel) : hkReferencedObject(skel)
{
	m_name = skel.m_name;

	// parent indices (plain data)
	{
		hkArray<int16_t>& a = m_parentIndices;
		const hkArray<int16_t>& s = skel.m_parentIndices;
		int capacity = a.getCapacity();
		if (capacity < s.m_size)
		{
			if ((a.m_capacityAndFlags & 0x80000000) == 0)
				ContainerHeap().bufFree(a.m_data, capacity * int(sizeof(int16_t)));
			int numBytes = s.m_size * int(sizeof(int16_t));
			a.m_data = (int16_t*)ContainerHeap().bufAlloc(numBytes);
			a.m_capacityAndFlags = numBytes / int(sizeof(int16_t));
		}
		a.m_size = s.m_size;
		{
			int n = a.m_size;
			const int16_t* src = s.m_data;
			int16_t* dst = a.m_data;
			for (int i = 0; i < n; ++i)
				dst[i] = src[i];
		}
	}

	// bones
	{
		hkArray<hkaBone>& a = m_bones;
		const hkArray<hkaBone>& s = skel.m_bones;
		int oldSize = a.m_size;
		int newSize = s.m_size;
		int copiedSize = newSize;
		if (newSize > oldSize)
			copiedSize = oldSize;
		int capacity = a.getCapacity();
		if (capacity < newSize)
		{
			int cap2 = 2 * capacity;
			hkResult res;
			hkArrayUtil_reserve(&res, &ContainerHeap(), &a, newSize < cap2 ? cap2 : newSize, sizeof(hkaBone));
		}
		{
			hkaBone* p = a.m_data + newSize;
			int n = oldSize - newSize;
			for (int i = n - 1; i >= 0; --i)
				p[i].~hkaBone();
		}
		{
			int n = copiedSize;
			const hkaBone* src = s.m_data;
			hkaBone* dst = a.m_data;
			for (int i = 0; i < n; ++i)
				dst[i] = src[i];
		}
		{
			const hkaBone* src = s.m_data + copiedSize;
			int n = newSize - copiedSize;
			hkaBone* p = a.m_data + copiedSize;
			for (int i = 0; i < n; ++i)
				new (&p[i]) hkaBone(src[i]);
		}
		a.m_size = newSize;
	}

	// reference pose (plain data)
	{
		hkArray<hkQsTransform>& a = m_referencePose;
		const hkArray<hkQsTransform>& s = skel.m_referencePose;
		int capacity = a.getCapacity();
		if (capacity < s.m_size)
		{
			if ((a.m_capacityAndFlags & 0x80000000) == 0)
				ContainerHeap().bufFree(a.m_data, capacity * int(sizeof(hkQsTransform)));
			int numBytes = s.m_size * int(sizeof(hkQsTransform));
			a.m_data = (hkQsTransform*)ContainerHeap().bufAlloc(numBytes);
			a.m_capacityAndFlags = numBytes / int(sizeof(hkQsTransform));
		}
		a.m_size = s.m_size;
		{
			int n = a.m_size;
			const hkQsTransform* src = s.m_data;
			hkQsTransform* dst = a.m_data;
			for (int i = 0; i < n; ++i)
				dst[i] = src[i];
		}
	}

	// reference floats (plain data)
	{
		hkArray<float>& a = m_referenceFloats;
		const hkArray<float>& s = skel.m_referenceFloats;
		int capacity = a.getCapacity();
		if (capacity < s.m_size)
		{
			if ((a.m_capacityAndFlags & 0x80000000) == 0)
				ContainerHeap().bufFree(a.m_data, capacity * int(sizeof(float)));
			int numBytes = s.m_size * int(sizeof(float));
			a.m_data = (float*)ContainerHeap().bufAlloc(numBytes);
			a.m_capacityAndFlags = numBytes / int(sizeof(float));
		}
		a.m_size = s.m_size;
		{
			int n = a.m_size;
			const float* src = s.m_data;
			float* dst = a.m_data;
			for (int i = 0; i < n; ++i)
				dst[i] = src[i];
		}
	}

	// float slot names
	{
		hkArray<hkStringPtr>& a = m_floatSlots;
		const hkArray<hkStringPtr>& s = skel.m_floatSlots;
		int oldSize = a.m_size;
		int newSize = s.m_size;
		int copiedSize = newSize > oldSize ? oldSize : newSize;
		int capacity = a.getCapacity();
		if (capacity < newSize)
		{
			int cap2 = 2 * capacity;
			hkResult res;
			hkArrayUtil_reserve(&res, &ContainerHeap(), &a, newSize < cap2 ? cap2 : newSize, sizeof(hkStringPtr));
		}
		{
			hkStringPtr* p = a.m_data + newSize;
			int n = oldSize - newSize;
			for (int i = n - 1; i >= 0; --i)
				p[i].~hkStringPtr();
		}
		{
			int n = copiedSize;
			const hkStringPtr* src = s.m_data;
			hkStringPtr* dst = a.m_data;
			for (int i = 0; i < n; ++i)
				dst[i] = src[i];
		}
		{
			const hkStringPtr* src = s.m_data + copiedSize;
			hkStringPtr* p = a.m_data + copiedSize;
			int n = newSize - copiedSize;
			for (int i = 0; i < n; ++i)
				new (&p[i]) hkStringPtr(src[i]);
		}
		a.m_size = newSize;
	}

	// local frames
	{
		hkArray<hkaSkeletonLocalFrameOnBone>& a = m_localFrames;
		const hkArray<hkaSkeletonLocalFrameOnBone>& s = skel.m_localFrames;
		int oldSize = a.m_size;
		int newSize = s.m_size;
		int copiedSize = newSize > oldSize ? oldSize : newSize;
		int capacity = a.getCapacity();
		if (capacity < newSize)
		{
			int cap2 = 2 * capacity;
			hkResult res;
			hkArrayUtil_reserve(&res, &ContainerHeap(), &a, newSize < cap2 ? cap2 : newSize, sizeof(hkaSkeletonLocalFrameOnBone));
		}
		{
			hkaSkeletonLocalFrameOnBone* p = a.m_data + newSize;
			int n = oldSize - newSize;
			for (int i = n - 1; i >= 0; --i)
				p[i].~hkaSkeletonLocalFrameOnBone();
		}
		{
			int n = copiedSize;
			const hkaSkeletonLocalFrameOnBone* src = s.m_data;
			hkaSkeletonLocalFrameOnBone* dst = a.m_data;
			for (int i = 0; i < n; ++i)
				dst[i] = src[i];
		}
		{
			const hkaSkeletonLocalFrameOnBone* src = s.m_data + copiedSize;
			int n = newSize - copiedSize;
			hkaSkeletonLocalFrameOnBone* p = a.m_data + copiedSize;
			for (int i = 0; i < n; ++i)
				new (&p[i]) hkaSkeletonLocalFrameOnBone(src[i]);
		}
		a.m_size = newSize;
	}

	// partitions
	{
		hkArray<hkaSkeletonPartition>& a = m_partitions;
		const hkArray<hkaSkeletonPartition>& s = skel.m_partitions;
		int oldSize = a.m_size;
		int newSize = s.m_size;
		int copiedSize = newSize > oldSize ? oldSize : newSize;
		int capacity = a.getCapacity();
		if (capacity < newSize)
		{
			int cap2 = 2 * capacity;
			hkResult res;
			hkArrayUtil_reserve(&res, &ContainerHeap(), &a, newSize < cap2 ? cap2 : newSize, sizeof(hkaSkeletonPartition));
		}
		{
			hkaSkeletonPartition* p = a.m_data + newSize;
			int n = oldSize - newSize;
			for (int i = n - 1; i >= 0; --i)
				p[i].~hkaSkeletonPartition();
		}
		{
			int n = copiedSize;
			const hkaSkeletonPartition* src = s.m_data;
			hkaSkeletonPartition* dst = a.m_data;
			for (int i = 0; i < n; ++i)
				dst[i] = src[i];
		}
		{
			const hkaSkeletonPartition* src = s.m_data + copiedSize;
			int n = newSize - copiedSize;
			hkaSkeletonPartition* p = a.m_data + copiedSize;
			for (int i = 0; i < n; ++i)
				new (&p[i]) hkaSkeletonPartition(src[i]);
		}
		a.m_size = newSize;
	}
}
}   // namespace ns_hkaSkeleton_ctor_hkaSkeleton

// @f4 0x141634e60
namespace ns_BSTArray_BShkbUtils_SavedActiveTransitionInfo_BSScrapArrayAllocator_dtor {
// An interned string.  src: RTTI / modding community
class BSFixedString {
public:
    ~BSFixedString();

    const char* data;
};

// A 72-byte record with four strings.
struct StringRecord {
    uint64_t unk00;
    BSFixedString unk08;
    uint64_t unk10;
    BSFixedString unk18;
    uint64_t unk20;
    BSFixedString unk28;
    BSFixedString unk30;
    uint64_t unk38;
    uint64_t unk40;
};

// The block of a BSScrapArray, taken from a scrap heap.  src: modding community
struct BSScrapArrayAllocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* allocator);
void BSTArrayBase_dtor(BSTArrayBase* base);

// A scrap-heap array of string records.  src: modding community (BSScrapArray)
struct StringRecordArray : BSScrapArrayAllocator, BSTArrayBase {
    ~StringRecordArray();
};

// src: reasoned name (the destructor of a BSScrapArray of these records)
// Destroys every record, returns the block to the scrap heap and empties the array.
StringRecordArray::~StringRecordArray()
{
    if (data) {
        StringRecord* records = static_cast<StringRecord*>(data);
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i) {
            records[i].~StringRecord();
        }
        BSScrapArrayAllocator_Deallocate(this);
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSTArray_BShkbUtils_SavedActiveTransitionInfo_BSScrapArrayAllocator_dtor

// @f4 0x141634ef0
namespace ns_BSTArray_dtor_BShkbAnimationGraph_6 {
class BSFixedString {
public:
    ~BSFixedString();

    const char* data;
};

struct NamePair {
    BSFixedString first;
    BSFixedString second;
    uint64_t unk10;
};

struct ScrapAllocator;
void BSScrapArrayAllocator_Deallocate(ScrapAllocator* allocator);
void BSTArrayBase_dtor(BSTArrayBase* base);

struct NamePairArray {
    void BSTArray_dtor_BShkbAnimationGraph_6();

    void* heap;
    NamePair* data;
    uint32_t capacity;
    uint32_t unk14;
    BSTArrayBase base;
};

// Destroys every pair and releases the storage.
void NamePairArray::BSTArray_dtor_BShkbAnimationGraph_6() {
    NamePair* items = data;
    if (items) {
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count; ++i) {
            items[i].~NamePair();
        }
        BSScrapArrayAllocator_Deallocate(reinterpret_cast<ScrapAllocator*>(this));
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTArray_dtor_BShkbAnimationGraph_6

// @f4 0x1416498b0
namespace ns_hkArrayBase_hkaSkeleton_Partition_copyFromArray {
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

class hkaSkeleton {
public:
    struct Partition {
        hkStringPtr m_name;
        int16_t m_startBoneIndex;
        int16_t m_numBones;
    };
};

// src: PC_PDB_2019 0x1416498b0
template <>
hkArrayBase<hkaSkeleton::Partition>&
hkArrayBase<hkaSkeleton::Partition>::copyFromArray(
    hkMemoryAllocator& a,
    const hkArrayBase<hkaSkeleton::Partition>& other,
    hkTrait::TraitBool<false>)
{
    int32_t oldSize = m_size;
    int32_t newSize = other.m_size;
    int32_t common = (newSize > oldSize) ? oldSize : newSize;
    int32_t cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int32_t cap2 = 2 * cap;
        int32_t nextCap = (newSize < cap2) ? cap2 : newSize;
        hkArrayUtil::_reserve(a, this, nextCap, sizeof(hkaSkeleton::Partition));
    }
    destruct(m_data + newSize, oldSize - newSize);
    copy(m_data, other.m_data, common);
    construct(m_data + common, other.m_data + common, newSize - common);
    m_size = newSize;
    return *this;
}
}   // namespace ns_hkArrayBase_hkaSkeleton_Partition_copyFromArray

// @f4 0x141649ae0
namespace ns_hkArrayBase_hkStringPtr_copyFromArray {
// Allocator interface used by the array below.
class IMemoryAllocator {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void* Allocate(uint32_t* size);
    virtual void Free(void* data, uint32_t size);
    virtual void* Reallocate(void* data, uint32_t oldSize, uint32_t* size);
};

// Status returned by the array growth helper.
struct ArrayResult {
    ArrayResult() : failed(0) {}
    int32_t failed;
};

struct ArrayStorage {
    void* data;
    int32_t size;
    int32_t capacity;
};

ArrayResult hkArrayUtil_reserve(IMemoryAllocator* allocator, ArrayStorage* array, int32_t capacity, int32_t itemSize);

// Reference-counted string handle; the low bit of the stored pointer is a tag.
// The out-of-line bodies live at the FUN_ addresses below.
struct StringHandle {
    StringHandle(const StringHandle& other) { hkStringPtr_ctor_hkStringPtr(other); }
    ~StringHandle() { hkStringPtr_dtor(); }
    StringHandle& operator=(const StringHandle& other) { return hkStringPtr_operator_assign_hkStringPtr(other); }

    StringHandle* hkStringPtr_ctor_hkStringPtr(const StringHandle& other);
    void hkStringPtr_dtor();
    StringHandle& hkStringPtr_operator_assign_hkStringPtr(const StringHandle& other);

    void* data;
};

template <class T>
void DestroyRange(T* items, int32_t count)
{
    for (int32_t i = count - 1; i >= 0; --i) {
        items[i].~T();
    }
}

template <class T>
void AssignRange(T* dst, const T* src, int32_t count)
{
    for (int32_t i = 0; i < count; ++i) {
        dst[i] = src[i];
    }
}

template <class T>
void CopyConstructRange(T* dst, const T* src, int32_t count)
{
    for (int32_t i = 0; i < count; ++i) {
        new (&dst[i]) T(src[i]);
    }
}

// Array whose capacity carries flags in its top bits.
template <class T>
struct FlaggedArray {
    int32_t GetCapacity() const { return storage.capacity & 0x3FFFFFFF; }
    T* GetData() const { return static_cast<T*>(storage.data); }

    void Reserve(IMemoryAllocator* allocator, int32_t count)
    {
        int32_t current = GetCapacity();
        if (current < count) {
            int32_t grown = current * 2;
            hkArrayUtil_reserve(allocator, &storage, count < grown ? grown : count, sizeof(T));
        }
    }

    ArrayStorage storage;
};

struct StringHandleArray : FlaggedArray<StringHandle> {
    StringHandleArray& hkArrayBase_hkStringPtr_copyFromArray(IMemoryAllocator* allocator, const StringHandleArray& other);
};

StringHandleArray& StringHandleArray::hkArrayBase_hkStringPtr_copyFromArray(IMemoryAllocator* allocator, const StringHandleArray& other)
{
    int32_t newSize = other.storage.size;
    int32_t oldSize = storage.size;
    int32_t common = newSize > oldSize ? oldSize : newSize;
    Reserve(allocator, newSize);
    StringHandle* tail = GetData() + newSize;
    DestroyRange(tail, oldSize - newSize);
    AssignRange(GetData(), other.GetData(), common);
    const StringHandle* src = other.GetData() + common;
    StringHandle* dst = GetData() + common;
    CopyConstructRange(dst, src, newSize - common);
    storage.size = newSize;
    return *this;
}
}   // namespace ns_hkArrayBase_hkStringPtr_copyFromArray

// @f4 0x141649bf0
namespace ns_hkArrayBase_hkaBone_copyFromArray {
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

class hkaBone {
public:
    hkStringPtr m_name;
    uint8_t m_lockTranslation;
    __forceinline hkaBone(const hkaBone& other) { *this = other; }
    __forceinline hkaBone& operator=(const hkaBone& other)
    {
        if (this != &other) {
            m_name = other.m_name;
            m_lockTranslation = other.m_lockTranslation;
        }
        return *this;
    }
};

// src: PC_PDB_2019 0x141649bf0
template <>
hkArrayBase<hkaBone>&
hkArrayBase<hkaBone>::copyFromArray(
    hkMemoryAllocator& a,
    const hkArrayBase<hkaBone>& other,
    hkTrait::TraitBool<false>)
{
    int32_t oldSize = m_size;
    int32_t newSize = other.m_size;
    int32_t common = (newSize > oldSize) ? oldSize : newSize;
    int32_t cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int32_t cap2 = 2 * cap;
        int32_t nextCap = (newSize < cap2) ? cap2 : newSize;
        hkArrayUtil::_reserve(a, this, nextCap, sizeof(hkaBone));
    }
    destruct(m_data + newSize, oldSize - newSize);
    copy(m_data, other.m_data, common);
    construct(m_data + common, other.m_data + common, newSize - common);
    m_size = newSize;
    return *this;
}
}   // namespace ns_hkArrayBase_hkaBone_copyFromArray
