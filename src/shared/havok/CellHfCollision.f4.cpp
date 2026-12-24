// Functions of shared/havok/CellHfCollision in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <new>

// @f4 0x14005c1d0
#pragma push_macro("NIOBJ_VSLOT")
namespace ns_CellHfCollision_Kill {
class NiAVObject;
class bhkWorld;

template <class T>
class NiPointer
{
public:
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

#define NIOBJ_VSLOT(n) virtual void VirtualSlot##n();

// NiObject: slots 2..39 (0x10..0x138) are not modelled by name here.
class NiCollisionObject : public NiObject
{
public:
    virtual void SetSceneGraphObject(NiAVObject* apSceneObject);   // slot 40 (+0x140)
    NIOBJ_VSLOT(41) NIOBJ_VSLOT(42) NIOBJ_VSLOT(43) NIOBJ_VSLOT(44) NIOBJ_VSLOT(45)

    NiAVObject* pSceneObject;   // 10
};

class bhkNPCollisionObject : public NiCollisionObject
{
public:
    virtual void AddToWorld(bhkWorld& arWorld);   // slot 46 (+0x170)
    virtual void RemoveFromWorld();               // slot 47 (+0x178)
};

extern __declspec(thread) int etMemContextS_2;

struct AutoMemContext
{
    AutoMemContext(int aiContext) : iOld(etMemContextS_2) { etMemContextS_2 = aiContext; }
    ~AutoMemContext() { etMemContextS_2 = iOld; }
    int iOld;
};

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };

    template <class Container, class Functor>
    ForEachResult ForEach(Container& arContainer, Functor& arFunctor)
    {
        ForEachResult eResult = kContinue;
        typename Container::iterator itBegin = arContainer.begin();
        typename Container::iterator& it = itBegin;
        for (typename Container::iterator itEnd = arContainer.end(); it != itEnd; ++it)
        {
            eResult = arFunctor(*it);
            if (eResult != kContinue)
                break;
        }
        return eResult;
    }
}

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apItem) : pItem(apItem) {}
    BSTArrayIterator(const BSTArrayIterator& arOther) : pItem(arOther.pItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arOther) const { return pItem != arOther.pItem; }
    T& operator*() const { return *pItem; }
    BSTArrayIterator& operator++() { ++pItem; return *this; }

    T* pItem;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() { return iterator(!size ? 0 : (T*)this->data); }
    iterator end() { return iterator(!size ? 0 : (T*)this->data + size); }
    void clear()
    {
        if (this->data)
        {
            T* p = (T*)this->data;
            const uint32_t uiCount = size;
            for (uint32_t i = 0; i < uiCount; ++i, ++p)
                p->~T();
            size = 0;
        }
    }
};

typedef BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator> CollisionArray;

struct RemoveFunctor
{
    BSContainer::ForEachResult operator()(NiPointer<bhkNPCollisionObject>& arspObject) const
    {
        arspObject->RemoveFromWorld();
        return BSContainer::kContinue;
    }
};

// the second per-element lambda (detaches the scene object); its ForEach instance is out of line
struct DetachFunctor
{
};

BSContainer::ForEachResult BSTArray_ForEach_lambda_99ec5571(CollisionArray& arArray, DetachFunctor& arFunctor);

class CellHfCollision : public NiRefObject
{
public:
    void Kill();

    CollisionArray CollisionA;   // 10
};

// src: PC_PDB_2019 0x14005c1d0
void CellHfCollision::Kill()
{
    RemoveFunctor kRemove;
    BSContainer::ForEach(CollisionA, kRemove);
    AutoMemContext kMemContext(0x36);
    DetachFunctor kDetach;
    BSTArray_ForEach_lambda_99ec5571(CollisionA, kDetach);
    CollisionA.clear();
}
}   // namespace ns_CellHfCollision_Kill
#pragma pop_macro("NIOBJ_VSLOT")

// @f4 0x14005d190
#pragma push_macro("NIOBJ_VSLOT")
namespace ns_BSTArray_ForEach_lambda_99ec5571 {
class bhkWorld;

template <class T>
class NiPointer
{
public:
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

#define NIOBJ_VSLOT(n) virtual void VirtualSlot##n();

// NiObject: slots 2..39 (0x10..0x138) are not modelled by name here.
class NiAVObject;
class NiCollisionObject : public NiObject
{
public:
    virtual void SetSceneGraphObject(NiAVObject* apSceneObject);   // slot 40 (+0x140)
    NIOBJ_VSLOT(41) NIOBJ_VSLOT(42) NIOBJ_VSLOT(43) NIOBJ_VSLOT(44) NIOBJ_VSLOT(45)

    NiAVObject* pSceneObject;   // 10
};

class NiAVObject : public NiObject
{
public:
    void SetCollisionObject(NiCollisionObject* apCollisionObject)
    {
        spCollisionObject = apCollisionObject;
        if (spCollisionObject && spCollisionObject->pSceneObject != this)
            spCollisionObject->SetSceneGraphObject(this);
    }

    char pad010[0x100 - 0x10];
    NiPointer<NiCollisionObject> spCollisionObject;   // 100
};

class bhkNPCollisionObject : public NiCollisionObject
{
public:
    virtual void AddToWorld(bhkWorld& arWorld);   // slot 46 (+0x170)
    virtual void RemoveFromWorld();               // slot 47 (+0x178)
};

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };

    template <class Container, class Functor>
    ForEachResult ForEach(Container& arContainer, Functor& arFunctor)
    {
        ForEachResult eResult = kContinue;
        typename Container::iterator itBegin = arContainer.begin();
        typename Container::iterator& it = itBegin;
        for (typename Container::iterator itEnd = arContainer.end(); it != itEnd; ++it)
        {
            eResult = arFunctor(*it);
            if (eResult != kContinue)
                break;
        }
        return eResult;
    }
}

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apItem) : pItem(apItem) {}
    BSTArrayIterator(const BSTArrayIterator& arOther) : pItem(arOther.pItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arOther) const { return pItem != arOther.pItem; }
    T& operator*() const { return *pItem; }
    BSTArrayIterator& operator++() { ++pItem; return *this; }

    T* pItem;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() { return iterator(!size ? 0 : (T*)this->data); }
    iterator end() { return iterator(!size ? 0 : (T*)this->data + size); }
    void clear()
    {
        if (this->data)
        {
            T* p = (T*)this->data;
            const uint32_t uiCount = size;
            for (uint32_t i = 0; i < uiCount; ++i, ++p)
                p->~T();
            size = 0;
        }
    }
};

typedef BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator> CollisionArray;

// <lambda_99ec5571844cefe39206f0680e2ecd46> (CellHfCollision::Kill's second pass): unlink each scene object from its
// collision object
struct Lambda
{
    BSContainer::ForEachResult operator()(NiPointer<bhkNPCollisionObject>& arspObject) const
    {
        NiAVObject* pSceneObject = arspObject->pSceneObject;
        if (pSceneObject)
            pSceneObject->SetCollisionObject(0);
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x14005d190
// BSTArray<NiPointer<bhkNPCollisionObject>,BSTArrayHeapAllocator>::ForEach<<lambda_99ec5571844cefe39206f0680e2ecd46> >
BSContainer::ForEachResult BSTArray_ForEach_lambda_99ec5571(CollisionArray& arArray, const Lambda& arFunctor)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    CollisionArray::iterator itBegin = arArray.begin();
    CollisionArray::iterator& it = itBegin;
    for (CollisionArray::iterator itEnd = arArray.end(); it != itEnd; ++it)
    {
        eResult = arFunctor(*it);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace ns_BSTArray_ForEach_lambda_99ec5571
#pragma pop_macro("NIOBJ_VSLOT")

// @f4 0x14005d5b0
namespace ns_hkArrayUtil_destruct_hknpBodyCinfo {
// src: PC_PDB_2019 0x14005d5b0
class hkContainerHeapAllocator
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

class hkReferencedObject
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void DeleteThis() const;

	union
	{
		mutable volatile long m_memSizeAndRefCount;
		struct
		{
			unsigned short m_refCount;
			unsigned short m_memSize;
		};
	};

	void removeReference() const
	{
		if (m_memSize == 0)
			return;
		for (;;)
		{
			long old = m_memSizeAndRefCount;
			long value = (long)((((unsigned int)old - 1) ^ (unsigned int)old) & 0xFFFF) ^ old;
			if (_InterlockedCompareExchange(&m_memSizeAndRefCount, value, old) == old)
			{
				if ((unsigned short)value == 0)
					DeleteThis();
				break;
			}
		}
	}
};

namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

// src: PC_PDB_2019 0x14005d5b0
template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~T();
}

class RefHolder
{
public:
	hkReferencedObject* m_p;

	~RefHolder()
	{
		if (m_p != 0)
			m_p->removeReference();
		m_p = 0;
	}
};

struct Elem
{
	char m_head[0x20];
	hkStringPtr m_str;
	char m_mid[0x30];
	RefHolder m_ref;
};

template void hkArrayUtil::destruct<Elem>(Elem* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace ns_hkArrayUtil_destruct_hknpBodyCinfo

// @f4 0x14005e140
namespace ns_hkArray_hknpBodyCinfo_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x14005e140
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

class hkReferencedObject
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void DeleteThis() const;

	union
	{
		mutable volatile long m_memSizeAndRefCount;
		struct
		{
			unsigned short m_refCount;
			unsigned short m_memSize;
		};
	};

	void removeReference() const
	{
		if (m_memSize == 0)
			return;
		for (;;)
		{
			long old = m_memSizeAndRefCount;
			long value = (long)((((unsigned int)old - 1) ^ (unsigned int)old) & 0xFFFF) ^ old;
			if (_InterlockedCompareExchange(&m_memSizeAndRefCount, value, old) == old)
			{
				if ((unsigned short)value == 0)
					DeleteThis();
				break;
			}
		}
	}
};

struct Elem
{
	char m_head[0x20];
	hkStringPtr m_str;
	char m_mid[0x30];
	hkReferencedObject* m_ref;

	~Elem()
	{
		if (m_ref != 0)
			m_ref->removeReference();
		m_ref = 0;
	}
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x14005e140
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
template hkArray<Elem, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_hknpBodyCinfo_hkContainerHeapAllocator_dtor

// @f4 0x1400602c0
namespace ns_hkArray_hknpBodyCinfo_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x1400602c0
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

class hkReferencedObject
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void DeleteThis() const;

	union
	{
		mutable volatile long m_memSizeAndRefCount;
		struct
		{
			unsigned short m_refCount;
			unsigned short m_memSize;
		};
	};

	void removeReference() const
	{
		if (m_memSize == 0)
			return;
		for (;;)
		{
			long old = m_memSizeAndRefCount;
			long value = (long)((((unsigned int)old - 1) ^ (unsigned int)old) & 0xFFFF) ^ old;
			if (_InterlockedCompareExchange(&m_memSizeAndRefCount, value, old) == old)
			{
				if ((unsigned short)value == 0)
					DeleteThis();
				break;
			}
		}
	}
};

struct Elem
{
	char m_head[0x20];
	hkStringPtr m_str;
	char m_mid[0x30];
	hkReferencedObject* m_ref;

	~Elem()
	{
		if (m_ref != 0)
			m_ref->removeReference();
		m_ref = 0;
	}
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x1400602c0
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
template hkArray<Elem, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_hknpBodyCinfo_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1400606f0
namespace ns_hkArray_hknpMaterial_hkContainerHeapAllocator_expandOne {
// src: PC_PDB_2019 0x1400606f0
// Grows a Havok array of physics materials by one default-constructed element
// and returns a reference to the new element.

class hkMemoryAllocator;

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int numElems);
};

// The container heap allocator instance the array template grows from.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkStringPtr
{
    const char* m_string;
};

struct hknpCollisionFlags
{
    unsigned int m_storage;
};

struct hkHalf
{
    unsigned short m_value;
};

struct hkBool
{
    unsigned char m_value;
};

struct hknpSurfaceVelocity;

class hknpMaterial
{
public:
    hkStringPtr m_name;                            // 0
    unsigned int m_isExclusive;                    // 8
    hknpCollisionFlags m_flags;                    // 12
    unsigned char m_triggerType;                   // 16
    unsigned char m_triggerManifoldTolerance;      // 17
    hkHalf m_dynamicFriction;                      // 18
    hkHalf m_staticFriction;                       // 20
    hkHalf m_restitution;                          // 22
    unsigned char m_frictionCombinePolicy;         // 24
    unsigned char m_restitutionCombinePolicy;      // 25
    hkHalf m_weldingTolerance;                     // 26
    float m_maxContactImpulse;                     // 28
    float m_fractionOfClippedImpulseToApply;       // 32
    unsigned char m_massChangerCategory;           // 36
    hkHalf m_massChangerHeavyObjectFactor;         // 38
    hkHalf m_softContactForceFactor;               // 40
    hkHalf m_softContactDampFactor;                // 42
    unsigned char m_softContactSeperationVelocity; // 44
    hknpSurfaceVelocity* m_surfaceVelocity;        // 48
    hkHalf m_disablingCollisionsBetweenCvxCvDynamicObjectsDistance;  // 56
    unsigned __int64 m_userData;                   // 64
    hkBool m_isShared;                             // 72

    hknpMaterial();
};

template <typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff
    };

    T* m_data;                        // 0
    int m_size;                       // 8
    unsigned int m_capacityAndFlags;  // 12
};

struct hkContainerHeapAllocator;

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    T& expandOne();
};

template <>
hknpMaterial& hkArray<hknpMaterial, hkContainerHeapAllocator>::expandOne()
{
    if (this->m_size == (this->m_capacityAndFlags & hkArrayBase<hknpMaterial>::CAPACITY_MASK))
    {
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hknpMaterial));
    }
    new (&this->m_data[this->m_size]) hknpMaterial();
    return this->m_data[this->m_size++];
}
}   // namespace ns_hkArray_hknpMaterial_hkContainerHeapAllocator_expandOne

// @f4 0x140060b00
namespace ns_hkArray_hknpBodyCinfo_hkContainerHeapAllocator_pushBack {
// src: PC_PDB_2019 0x140060b00
// Appends a body descriptor to a Havok array, growing the storage first when
// the array is full, and copy-constructs the new element in place.

class hkMemoryAllocator;

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int numElems);
};

// The container heap allocator instance the array template grows from.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hknpShape;

struct hknpBodyId
{
    unsigned int m_value;
};

struct hknpMotionId
{
    unsigned int m_value;
};

struct hknpBodyQualityId
{
    unsigned short m_value;
};

struct hknpMaterialId
{
    unsigned short m_value;
};

struct hkCollisionFlags
{
    unsigned int m_storage;
};

struct hkStringPtr
{
    const char* m_string;
};

struct hkVector4f
{
    float m_quad[4];
};

struct hkQuaternionf
{
    float m_vec[4];
};

struct hknpBodySpuFlags
{
    unsigned char m_storage;
};

struct hkLocalFrame;

template <typename T>
struct hkRefPtr
{
    T* m_ptr;
};

struct hknpBodyCinfo
{
    const hknpShape* m_shape;             // 0
    hknpBodyId m_reservedBodyId;          // 8
    hknpMotionId m_motionId;              // 12
    hknpBodyQualityId m_qualityId;        // 16
    hknpMaterialId m_materialId;          // 18
    unsigned int m_collisionFilterInfo;   // 20
    hkCollisionFlags m_flags;             // 24
    float m_collisionLookAheadDistance;   // 28
    hkStringPtr m_name;                   // 32
    unsigned __int64 m_userData;          // 40
    hkVector4f m_position;                // 48
    hkQuaternionf m_orientation;          // 64
    hknpBodySpuFlags m_spuFlags;          // 80
    hkRefPtr<hkLocalFrame> m_localFrame;  // 88

    hknpBodyCinfo(const hknpBodyCinfo& other);
};

template <typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff
    };

    T* m_data;                        // 0
    int m_size;                       // 8
    unsigned int m_capacityAndFlags;  // 12
};

struct hkContainerHeapAllocator;

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& e);
};

template <>
void hkArray<hknpBodyCinfo, hkContainerHeapAllocator>::pushBack(const hknpBodyCinfo& e)
{
    if (this->m_size == (this->m_capacityAndFlags & hkArrayBase<hknpBodyCinfo>::CAPACITY_MASK))
    {
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hknpBodyCinfo));
    }
    new (&this->m_data[this->m_size]) hknpBodyCinfo(e);
    this->m_size++;
}
}   // namespace ns_hkArray_hknpBodyCinfo_hkContainerHeapAllocator_pushBack
