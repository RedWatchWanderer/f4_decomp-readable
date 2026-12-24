// Functions of Havok/animation/animation/animation/referencepose/hkaReferencePoseAnimation in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <cstdint>

// @f4 0x1419af010
namespace ns_hkaAnnotationTrack_Annotation_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x58];
    Object3* m58; // +0x58
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(void*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
void hkStringPtr_dtor(void*, int);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

void* hkaAnnotationTrack_Annotation_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    hkStringPtr_dtor(&apArg1->m8, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (apArg1 != 0)
        {
            TlsGetValue(hkMemoryRouter_s_memoryRouter)->m58->vf2(apArg1, 0x10);
        }
    }
    return apArg1;
}
}   // namespace ns_hkaAnnotationTrack_Annotation_scalar_deleting_dtor

// @f4 0x1419af060
namespace ns_hkaAnimation_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkaAnimation_dtor(void* self);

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
    hkaAnimation_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x38 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkaAnimation_scalar_deleting_dtor

// @f4 0x1419af0c0
namespace ns_hkaAnnotationTrack_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkaAnnotationTrack_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target(void* self, uint32_t flags) {
    hkaAnnotationTrack_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace ns_hkaAnnotationTrack_scalar_deleting_dtor

// @f4 0x1419af110
namespace ns_hkaReferencePoseAnimation_scalar_deleting_dtor {
// A Havok reference-counted object whose release runs the class's destroy slot.
// src: Havok SDK (hkReferencedObject shape); layout src: the release loop
struct SharedObject {
    void** methods;
    union {
        volatile long count;
        struct { uint16_t refs, allocationFlags; };
    };

    void Release() {
        if (!allocationFlags)
            return;
        long expected;
        long updated;
        do {
            expected = count;
            updated = expected ^ (((expected - 1) ^ expected) & 0xffff);
        } while (_InterlockedCompareExchange(&count, updated, expected) != expected);
        if ((updated & 0xffff) == 0) {
            typedef void (*Destroy)(SharedObject*);
            reinterpret_cast<Destroy>(methods[3])(this);
        }
    }
};

// The Havok animation base: a reference count and the size/flags its allocator recorded.
// src: Havok SDK (name); layout src: the deleting destructor
class hkaAnimation {
public:
    virtual ~hkaAnimation() throw();

    uint16_t m_referenceCount;      // 08
    uint16_t m_memSizeAndFlags;     // 0A
};

// The reference pose animation: releases its shared object, then tears itself down.
// src: Havok SDK (name)
class hkaReferencePoseAnimation : public hkaAnimation {
public:
    // HK_DECLARE_CLASS_ALLOCATOR: frees through the thread's Havok heap.
    void operator delete(void* p, size_t nbytes)
    {
        hkaReferencePoseAnimation* object = static_cast<hkaReferencePoseAnimation*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(
            p, object->m_memSizeAndFlags == 0xFFFF ? (int)nbytes : object->m_memSizeAndFlags);
    }

    void* hkaReferencePoseAnimation_scalar_deleting_dtor(uint32_t flags);

    char pad10[0x38 - 0x10];
    SharedObject* member;     // 38
};

// src: PC_PDB_2019 0x1419af110
void* hkaReferencePoseAnimation::hkaReferencePoseAnimation_scalar_deleting_dtor(uint32_t flags)
{
    if (member)
        member->Release();
    member = 0;
    this->hkaAnimation::~hkaAnimation();
    if (flags & 1)
        operator delete(this, 0x40);
    return this;
}
}   // namespace ns_hkaReferencePoseAnimation_scalar_deleting_dtor

// @f4 0x1419af1c0
namespace ns_hkArrayBase_hkaAnnotationTrack_Annotation_clearAndDeallocate {
// src: PC_PDB_2019 0x1419af1c0
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkSignal
{
public:
	void destroy();
};

namespace hkaAnnotationTrack
{
	struct Annotation
	{
	public:
		char m_head[8];
		hkStringPtr m_name;
		};
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x1419af1c0
template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template class hkArrayBase<hkaAnnotationTrack::Annotation>;
}   // namespace ns_hkArrayBase_hkaAnnotationTrack_Annotation_clearAndDeallocate

// @f4 0x1419af250
namespace ns_hkArrayBase_hkaAnnotationTrack_clearAndDeallocate {
// src: PC_PDB_2019 0x1419af250
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkSignal
{
public:
	void destroy();
};

class hkaAnnotationTrack
{
public:
	~hkaAnnotationTrack();

	char m_pad[24];
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x1419af250
template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template class hkArrayBase<hkaAnnotationTrack>;
}   // namespace ns_hkArrayBase_hkaAnnotationTrack_clearAndDeallocate

// @f4 0x1419af2e0
namespace ns_hkArrayBase_hkaAnnotationTrack_Annotation_clear {
class hkStringPtr
{
public:
    ~hkStringPtr();

    const char* m_stringAndFlag;
};

namespace hkArrayUtil
{
    template<typename T>
    inline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    // src: PC_PDB_2019 0x1419af2e0
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkaAnnotationTrack { struct Annotation
{
    uint64_t unk00;
    hkStringPtr m_string08;
};
}

template void hkArrayBase<hkaAnnotationTrack::Annotation>::clear();
}   // namespace ns_hkArrayBase_hkaAnnotationTrack_Annotation_clear

// @f4 0x1419af340
namespace ns_hkArrayBase_hkaAnnotationTrack_clear {
class hkStringPtr
{
public:
    ~hkStringPtr();

    const char* m_stringAndFlag;
};

namespace hkArrayUtil
{
    template<typename T>
    inline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    // src: PC_PDB_2019 0x1419af340
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkaAnnotationTrack
{
public:
    ~hkaAnnotationTrack();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};


template void hkArrayBase<hkaAnnotationTrack>::clear();
}   // namespace ns_hkArrayBase_hkaAnnotationTrack_clear

// @f4 0x1419af390
namespace ns_hkArray_clearAndDeallocate_hkaReferencePoseAnimation {
// src: PC_PDB_2019 0x1419af390
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkSignal
{
public:
	void* m_pThis;

	void destroy();
};

namespace hkaAnnotationTrack
{
	struct Annotation
	{
	public:
		char m_head[8];
		hkStringPtr m_member;

		~Annotation() {}
	};
}

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x1419af390
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template hkArray<hkaAnnotationTrack::Annotation, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_clearAndDeallocate_hkaReferencePoseAnimation

// @f4 0x1419af420
namespace ns_hkArray_hkaAnnotationTrack_hkContainerHeapAllocator_clearAndDeallocate {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <class T>
    void _bufFree(T* p, int numElements) { bufFree(p, numElements * int(sizeof(T))); }

    // Allocates room for at least numInOut elements and returns how many fit.
    template <class T>
    T* _bufAlloc(int& numInOut)
    {
        int numBytes = numInOut * int(sizeof(T));
        T* p = static_cast<T*>(bufAlloc(numBytes));
        numInOut = numBytes / int(sizeof(T));
        return p;
    }
};

namespace hkTrait
{
template <bool B>
struct TraitBool
{
    enum
    {
        result = B
    };
};
}

struct hkResult
{
    enum hkResultEnum
    {
        HK_SUCCESS,
        HK_FAILURE
    };

    hkResult(hkResultEnum e) : m_enum(e) {}

    hkResultEnum m_enum;
};

struct hkArrayUtil
{
    // Destroys n elements, last first.
    template <class T>
    static __forceinline void destruct(T* ptr, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
            ptr[i].~T();
    }

    // Copy-constructs n plain-data elements from one value.
    template <class T>
    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }

    // Copies n plain-data elements.
    template <class T>
    static __forceinline void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }

    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>);

public:

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template <class T>
__forceinline void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(T)));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template <class T>
__forceinline void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n, const T& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(T)));
    }
    hkArrayUtil::destruct<T>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, n - m_size, fill);
    m_size = n;
}

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& t);
    void clearAndDeallocate();
    T* expandBy(int n);
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::pushBack(const T& t)
{
    this->_pushBack(Allocator::get(), t);
}

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    this->_clearAndDeallocate(Allocator::get());
}

template <class T, class Allocator>
__forceinline T* hkArray<T, Allocator>::expandBy(int n)
{
    const int oldSize = this->m_size;
    const int newSize = oldSize + n;
    const int cap = this->getCapacity();
    if (cap < newSize)
    {
        int cap2 = 2 * cap;
        hkArrayUtil::_reserve(Allocator::get(), this, (newSize < cap2) ? cap2 : newSize, int(sizeof(T)));
    }
    this->m_size += n;
    return this->m_data + oldSize;
}

class hkaAnnotationTrack
{
public:
    ~hkaAnnotationTrack();

    void* unk00;
    void* unk08;
    void* unk10;
};

// src: PC_PDB_2019 0x1419af420
template <>
void hkArray<hkaAnnotationTrack, hkContainerHeapAllocator>::clearAndDeallocate()
{
    this->_clearAndDeallocate(hkContainerHeapAllocator::get());
}
}   // namespace ns_hkArray_hkaAnnotationTrack_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1419af4c0
namespace ns_hkaAnimation_getExtractedMotionDeltaReferenceFrame {
// src: Havok 2014.1.0 SDK, Animation/Animation/Animation/hkaAnimation.h and hkaAnimation.inl,
// Animation/Animation/Motion/hkaAnimatedReferenceFrame.h, Common/Base/Object/hkBaseObject.h,
// Common/Base/Object/hkReferencedObject.h, Common/Base/Types/hkRefPtr.h and hkRefPtr.inl,
// Common/Base/Math/Header/hkMathHeaderAliases1.h, Common/Base/Types/hkBaseTypes.h

typedef float hkFloat32;
typedef hkFloat32 hkReal;
typedef unsigned int hkUint32;

class hkClass;
class hkQsTransformf;
typedef hkQsTransformf hkQsTransform;

template <class TYPE>
class hkRefPtr
{
public:
    TYPE* operator->() const { return m_pntr; }

private:
    TYPE* m_pntr;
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
    virtual ~hkReferencedObject() {}

    virtual const hkClass* getClassType() const;

protected:
    virtual void deleteThisReferencedObject() const;

private:
    hkUint32 m_memSizeAndRefCount;
};

class hkaAnimatedReferenceFrame : public hkReferencedObject
{
public:
    virtual void getReferenceFrame(hkReal time, hkQsTransform& motionOut) const = 0;
    virtual void getDeltaReferenceFrame(hkReal time, hkReal nextTime, int loops, hkQsTransform& deltaMotionOut,
                                        hkReal cropStartAmount, hkReal cropEndAmount) const = 0;
};

class hkaAnimation : public hkReferencedObject
{
public:
    // src: PC_PDB_2019 0x1419af4c0
    void getExtractedMotionDeltaReferenceFrame(hkReal time, hkReal nextTime, int loops, hkQsTransform& deltaMotionOut,
                                               hkReal cropStartAmount, hkReal cropEndAmount) const;

    uint8_t unknown010[0x10];
    hkRefPtr<const hkaAnimatedReferenceFrame> m_extractedMotion;
};

// src: PC_PDB_2019 0x1419af4c0 (function name)
void hkaAnimation::getExtractedMotionDeltaReferenceFrame(hkReal time, hkReal nextTime, int loops,
                                                         hkQsTransform& deltaMotionOut, hkReal cropStartAmount,
                                                         hkReal cropEndAmount) const
{
    return m_extractedMotion->getDeltaReferenceFrame(time, nextTime, loops, deltaMotionOut, cropStartAmount,
                                                     cropEndAmount);
}
}   // namespace ns_hkaAnimation_getExtractedMotionDeltaReferenceFrame

// @f4 0x1419af4d0
namespace ns_hkaAnimation_getExtractedMotionReferenceFrame {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
};


void hkaAnimation_getExtractedMotionReferenceFrame(Object* apArg1)
{
    apArg1->m20->vf4();
}
}   // namespace ns_hkaAnimation_getExtractedMotionReferenceFrame

// @f4 0x1419af4e0
namespace ns_hkaReferencePoseAnimation_getNumOriginalFrames {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int hkaReferencePoseAnimation_getNumOriginalFrames()
{
    return 1;
}
}   // namespace ns_hkaReferencePoseAnimation_getNumOriginalFrames

// @f4 0x1419af4f0
namespace ns_hkaReferencePoseAnimation_getSizeInBytes {
class hkaAnimation
{
public:
    virtual ~hkaAnimation();
};

class hkaReferencePoseAnimation : public hkaAnimation
{
public:
    // src: PC_PDB_2019 0x1419af4f0
    virtual int getSizeInBytes() const;
};

int hkaReferencePoseAnimation::getSizeInBytes() const
{
    return 64;
}
}   // namespace ns_hkaReferencePoseAnimation_getSizeInBytes

// @f4 0x1419af500
namespace ns_hkaReferencePoseAnimation_getSkeleton {
class hkaSkeleton;

class hkaReferencePoseAnimation
{
public:
    // src: PC_PDB_2019 0x1419af500
    virtual hkaSkeleton const* getSkeleton() const;
private:
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    hkaSkeleton const* m_skeleton;
};

hkaSkeleton const* hkaReferencePoseAnimation::getSkeleton() const
{
    return m_skeleton;
}
}   // namespace ns_hkaReferencePoseAnimation_getSkeleton

// @f4 0x1419af510
namespace ns_hkaReferencePoseAnimation_requiresSkeleton {
struct Obj
{
    bool hkaReferencePoseAnimation_requiresSkeleton();
};

bool Obj::hkaReferencePoseAnimation_requiresSkeleton()
{
    return true;
}
}   // namespace ns_hkaReferencePoseAnimation_requiresSkeleton

// @f4 0x1419af520
namespace ns_hkaReferencePoseAnimation_setSkeleton {
struct Object;

struct Object
{
    uint8_t pad0[0x38];
    void* m38; // +0x38
};

struct HkReferencedObject
{
    virtual void vf0() throw();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word;
        word = (long*)&o->m8;
        int oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (0xffff & (oldVal + 1)) | (oldVal & 0xffff0000);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        int32_t oldVal, newVal;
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

void hkaReferencePoseAnimation_setSkeleton(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        HkAddReference(apArg2);
    }
    if ((&apArg1->m38)[0])
    {
        HkRemoveReference((&apArg1->m38)[0]);
    }
    (&apArg1->m38)[0] = apArg2;
}
}   // namespace ns_hkaReferencePoseAnimation_setSkeleton
