// Functions of Havok/cloth/cloth/transformset/usage/hclTransformSetUsageTracker in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x141fb13c0
namespace ns_hclTransformSetUsageTracker_trackClothDataTransformSetUsage {
// The container heap allocator's static instance is not in the symbol map, so the arrays reach it through its placeholder.
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct ContainerHeap
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

class hclTransformSetUsageTracker;
struct hclTransformSetUsage;

class hclOperator
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void fillUsage(hclTransformSetUsageTracker& tracker) const;
};

struct hclTransformSetUsage
{
    struct TransformTracker
    {
        ~TransformTracker();
        uint64_t unk0;
        uint64_t unk8;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
        uint64_t unk40;
    };
};

struct hclUsedTransformSet
{
    int transformSetIndex;
    int pad04;
    hclTransformSetUsage usage;
    uint8_t tail00;
    uint8_t tail01;
    uint8_t tail02;
    uint8_t tail03;
    uint8_t tail04;
    uint8_t tail05;
    uint8_t tail06;
    uint8_t tail07;
    uint8_t tail08;
    uint8_t tail09;
    uint8_t tail0a;
    uint8_t tail0b;
    uint8_t tail0c;
    uint8_t tail0d;
    uint8_t tail0e;
    uint8_t tail0f;
    uint8_t tail10;
    uint8_t tail11;
    uint8_t tail12;
    uint8_t tail13;
    uint8_t tail14;
    uint8_t tail15;
    uint8_t tail16;
};

struct hclClothState
{
    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    hkArray<int, ContainerHeap> m_usedOperators;
    uint64_t unk28;
    uint64_t unk30;
    hkArray<hclUsedTransformSet, ContainerHeap> m_usedTransformSets;
};

class hclClothData
{
public:
    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    hkArray<hclOperator*, ContainerHeap> m_operators;
    hkArray<hclClothState*, ContainerHeap> m_clothStateDatas;
};

class hclTransformSetUsageTracker
{
public:
    struct ComponentTransformTrackers
    {
        hclTransformSetUsage::TransformTracker m_trackers[2];
    };

    static void trackClothDataTransformSetUsage(hclClothData* clothData);

protected:
    hclTransformSetUsageTracker(const hclClothData* clothData);
    void getTransformSetUsageResult(unsigned int transformSetIndex, hclTransformSetUsage& usage) const;

    const hclClothData* m_clothData;
    hkArray<ComponentTransformTrackers, ContainerHeap> m_transformSetTransformUsage;
};

// src: PC_PDB_2019 0x141fb13c0
void hclTransformSetUsageTracker::trackClothDataTransformSetUsage(hclClothData* clothData)
{
    for (int s = 0; s < clothData->m_clothStateDatas.getSize(); ++s)
    {
        hclClothState* state = clothData->m_clothStateDatas[s];
        hclTransformSetUsageTracker tracker(clothData);
        for (int i = 0; i < state->m_usedOperators.getSize(); ++i)
        {
            clothData->m_operators[state->m_usedOperators[i]]->fillUsage(tracker);
        }
        for (int i = 0; i < state->m_usedTransformSets.getSize(); ++i)
        {
            hclUsedTransformSet& u = state->m_usedTransformSets[i];
            tracker.getTransformSetUsageResult(u.transformSetIndex, u.usage);
        }
    }
}
}   // namespace ns_hclTransformSetUsageTracker_trackClothDataTransformSetUsage

// @f4 0x141fb1c20
namespace ns_hkArrayUtil_destruct_hclTransformSetUsageTracker {
struct Half_hclTransformSetUsage_TransformTracker_dtor
{
    ~Half_hclTransformSetUsage_TransformTracker_dtor();
    char data[0x48];
};

// An element holding two halves, destroyed last to first.
struct Pair
{
    Half_hclTransformSetUsage_TransformTracker_dtor halves[2];
};

// Destroys count elements in reverse order.
void hkArrayUtil_destruct_hclTransformSetUsageTracker(Pair* elements, int32_t count)
{
    for (int32_t i = count - 1; i >= 0; --i)
        elements[i].~Pair();
}
}   // namespace ns_hkArrayUtil_destruct_hclTransformSetUsageTracker

// @f4 0x141fb1e40
namespace ns_hclTransformSetUsageTracker_dtor {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* BlockAlloc(int size);
    virtual void BlockFree(void* block, int size);
    virtual void* BufAlloc(int& size);
    virtual void BufFree(void* buffer, int size);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct Part
{
    uint8_t unk00[0x48];

    ~Part() { hclTransformSetUsage_TransformTracker_dtor(); }
    void hclTransformSetUsage_TransformTracker_dtor();
};

struct PartPair
{
    Part parts[2];

};

struct PartPairArray
{
    PartPair* data;
    int size;
    int capacityAndFlags;
};

struct PartOwner
{
    void* unk00;
    PartPairArray pairs;

    void hclTransformSetUsageTracker_dtor();
};

void PartOwner::hclTransformSetUsageTracker_dtor()
{
    PartPair* items = pairs.data;
    for (int i = pairs.size - 1; i >= 0; --i)
        items[i].~PartPair();
    pairs.size = 0;
    if (pairs.capacityAndFlags >= 0)
    {
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->BufFree(pairs.data, (pairs.capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(PartPair)));
    }
    pairs.data = 0;
    pairs.capacityAndFlags = 0x80000000;
}
}   // namespace ns_hclTransformSetUsageTracker_dtor

// @f4 0x141fb2010
namespace ns_hkArrayBase_clearAndDeallocate_hclTransformSetUsageTracker {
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

namespace hkArrayUtil
{
    // (Havok declares this HK_FORCE_INLINE.)
    template<typename T>
    __forceinline void destruct(T* t, int n)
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

    // Destroys the elements and frees the buffer (unless it is not owned).
    // src: PC_PDB_2019 0x141fb2010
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

class hkBitField
{
public:
    unsigned int* m_words;
    int           m_size;
    int           m_capacityAndFlags;
    int           m_numBits;
};

class hclTransformSetUsage
{
public:
    struct TransformTracker
    {
        ~TransformTracker();

        hkBitField m_read;
        hkBitField m_readBeforeWrite;
        hkBitField m_written;
    };
};

class hclTransformSetUsageTracker
{
public:
    struct ComponentTransformTrackers
    {
        hclTransformSetUsage::TransformTracker m_trackers[2];
    };
};

template void hkArrayBase<hclTransformSetUsageTracker::ComponentTransformTrackers>::_clearAndDeallocate(hkMemoryAllocator& alloc);
}   // namespace ns_hkArrayBase_clearAndDeallocate_hclTransformSetUsageTracker

// @f4 0x141fb2270
namespace ns_hkArrayBase_hclTransformSetUsageTracker_ComponentTransformTrackers_clear {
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

namespace hkArrayUtil
{
    // (Havok declares this HK_FORCE_INLINE.)
    template<typename T>
    __forceinline void destruct(T* t, int n)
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
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Destroys the elements.
    // src: PC_PDB_2019 0x141fb2270
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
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

class hkBitField
{
public:
    unsigned int* m_words;
    int           m_size;
    int           m_capacityAndFlags;
    int           m_numBits;
};

class hclTransformSetUsage
{
public:
    struct TransformTracker
    {
        ~TransformTracker();

        hkBitField m_read;
        hkBitField m_readBeforeWrite;
        hkBitField m_written;
    };
};

class hclTransformSetUsageTracker
{
public:
    struct ComponentTransformTrackers
    {
        hclTransformSetUsage::TransformTracker m_trackers[2];
    };
};

template void hkArrayBase<hclTransformSetUsageTracker::ComponentTransformTrackers>::clear();
}   // namespace ns_hkArrayBase_hclTransformSetUsageTracker_ComponentTransformTrackers_clear

// @f4 0x141fb2300
namespace ns_hkArray_clearAndDeallocate_hclTransformSetUsageTracker {
// src: PC_PDB_2019 0x141fb2300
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

class hclTransformSetUsage
{
public:
	class TransformTracker
	{
	public:
		~TransformTracker() throw();

		char m_pad[0x48];
	};
};

struct Elem
{
	hclTransformSetUsage::TransformTracker m_trackers[2];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x141fb2300
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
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
template void hkArray<Elem, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace ns_hkArray_clearAndDeallocate_hclTransformSetUsageTracker
