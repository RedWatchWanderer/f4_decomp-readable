// Functions of Havok/behavior/behavior/event/hkbEventPayload in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x1418720f0
namespace ns_hkbEventPayloadList_dtor {
// Havok: destroys a list of event payloads, releasing the reference held on each one.

// src: Havok (class name)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// src: Havok (class name)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// src: Havok (class name)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF,          // src: Havok
        DONT_DEALLOCATE_FLAG = 0x80000000    // src: Havok
    };

    ~hkArray() { clearAndDeallocate(); }

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T& operator[](int i) { return m_data[i]; }

    void clearAndDeallocate()
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
            Allocator::get().bufFree(m_data, getCapacity() * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: Havok (class name)
class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
    virtual void unk08();
};

// src: Havok (class name)
class hkReferencedObject : public hkBaseObject {
public:
    virtual ~hkReferencedObject() {}
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    // Size of the object in the upper half; zero marks an object that is not reference counted.
    uint16_t getMemorySizeAndFlags() const { return m_counts.m_memSizeAndFlags; }

    void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if (static_cast<uint16_t>(newValue) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    // src: reasoned name
    struct Counts {
        uint16_t m_referenceCount;   // src: Havok
        uint16_t m_memSizeAndFlags;  // src: Havok
    };

    union {
        mutable long m_memSizeAndRefCount;  // src: Havok
        Counts m_counts;                    // src: reasoned name
    };
};

// src: RTTI
class hkbEventPayload : public hkReferencedObject {
public:
};

// src: RTTI
class hkbEventPayloadList : public hkbEventPayload {
public:
    virtual ~hkbEventPayloadList();

    hkArray<hkbEventPayload*> m_payloads;  // src: Havok
};

// src: RTTI
hkbEventPayloadList::~hkbEventPayloadList()
{
    int numPayloads = m_payloads.getSize();
    for (int i = 0; i < numPayloads; i++) {
        if (m_payloads[i]) {
            m_payloads[i]->removeReference();
        }
    }
}
}   // namespace ns_hkbEventPayloadList_dtor
