// Functions of Havok/common/serialize/util/xml/hkParserBuffer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>

// @f4 0x141941900
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkParserBuffer_ctor {
// src: PC_PDB_2019 0x141941900

#define HK_FORCE_INLINE __forceinline

typedef unsigned short hkUint16;
typedef unsigned int hkUint32;

enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };

struct hkResult {
    hkResult(hkResultEnum b) : m_enum(b) {}
    hkResultEnum m_enum;
};

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
};

// hkContainerHeapAllocator::s_alloc
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator {
    HK_FORCE_INLINE hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElements, int sizeElem);
};

template <class T, class Allocator>
class hkArray {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000,
    };

    HK_FORCE_INLINE hkArray() : m_data(nullptr), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    HK_FORCE_INLINE int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    HK_FORCE_INLINE hkResult reserve(int n) {
        const int capacity = getCapacity();
        if (capacity < n) {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::_reserve(Allocator().get(this), this, newSize, sizeof(T));
        }
        return HK_SUCCESS;
    }

    HK_FORCE_INLINE void setSize(int n) {
        reserve(n);
        m_size = n;
    }

    HK_FORCE_INLINE void setSizeUnchecked(int n) { m_size = n; }
    HK_FORCE_INLINE T& operator[](int i) { return m_data[i]; }
    HK_FORCE_INLINE T* begin() { return m_data; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkBaseObject {
public:
    virtual ~hkBaseObject();
};

class hkReferencedObject : public hkBaseObject {
public:
    HK_FORCE_INLINE hkReferencedObject() : m_memSizeAndRefCount(0xFFFF0001) {}

    HK_FORCE_INLINE hkUint16 getMemorySizeAndFlags() const {
        return reinterpret_cast<const hkUint16*>(&m_memSizeAndRefCount)[1];
    }

    HK_FORCE_INLINE void addReference() const {
        if (getMemorySizeAndFlags() != 0) {
            hkUint32 oldVal;
            hkUint32 newVal;
            do {
                oldVal = m_memSizeAndRefCount;
                newVal = oldVal ^ (((oldVal + 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount), newVal, oldVal) !=
                     static_cast<long>(oldVal));
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

class hkStreamReader : public hkReferencedObject {};

class hkParserBuffer : public hkReferencedObject {
public:
    hkParserBuffer(hkStreamReader* reader);
    virtual ~hkParserBuffer();

    int m_bufferStart;
    int m_lexemeStart;
    char* m_pos;
    hkArray<char, hkContainerHeapAllocator> m_buffer;
    hkStreamReader* m_reader;
    int m_row;
    int m_col;
};

hkParserBuffer::hkParserBuffer(hkStreamReader* reader) : m_reader(reader)
{
    m_reader->addReference();
    m_buffer.setSize(1);
    m_buffer[0] = 0;
    m_buffer.setSizeUnchecked(0);
    m_pos = m_buffer.begin();
    m_bufferStart = 0;
    m_lexemeStart = 0;
    m_row = 0;
    m_col = 0;
}
}   // namespace ns_hkParserBuffer_ctor
#pragma pop_macro("HK_FORCE_INLINE")
