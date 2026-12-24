// Functions of Havok/common/serialize/tagfile/binary/hkBinaryTagfileWriter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417eb030
namespace ns_hkArray_Writer_TodoItem_hkContainerTempAllocator_reserve {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerTempAllocator_s_alloc;
struct Alloc_1417eb030 {
    static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[24];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x1417eb030
template <>
hkResult hkArray<Elem, Alloc_1417eb030>::reserve(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(Alloc_1417eb030::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArray_Writer_TodoItem_hkContainerTempAllocator_reserve

// @f4 0x1417eb0a0
namespace ns_hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_reserve {
void hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_resizeTable(void* owner, uint32_t* result, void* arg, int32_t capacity);

void hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_reserve(void* owner, void* arg, int32_t count)
{
    int32_t doubled = count + count;
    int32_t capacity = 8;
    while (capacity < doubled)
        capacity += capacity;

    uint32_t result;
    hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_resizeTable(owner, &result, arg, capacity);
}
}   // namespace ns_hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_reserve

// @f4 0x1417ebea0
namespace ns_hkArray_unsigned_char_hkContainerTempAllocator_setSize_int_u_char {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Resizes to n elements, filling new ones with a copy of fill.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void _setSize(hkMemoryAllocator& alloc, int n, const T& fill)
    {
        _reserve(alloc, n);
        const int numToAdd = n - m_size;
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, numToAdd, fill);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};


struct hkContainerTempAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerTempAllocator::s_alloc
extern hkContainerTempAllocator::Allocator hkContainerTempAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerTempAllocator::get(const void*)
{
    return hkContainerTempAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x1417ebea0
    void setSize(int n, const T& fill)
    {
        this->_setSize(Allocator::get(this), n, fill);
    }
};

template void hkArray<unsigned char, hkContainerTempAllocator>::setSize(int n, unsigned char const& fill);
}   // namespace ns_hkArray_unsigned_char_hkContainerTempAllocator_setSize_int_u_char

// @f4 0x1417ebf70
namespace ns_Writer_MemberWriteFlags_toBytes {
// src: PC_PDB_2019 0x1417ebf70
extern "C" hkContainerHeapAllocator::Allocator hkContainerTempAllocator_s_alloc;
namespace {
class Writer { public: class MemberWriteFlags : public hkArray<unsigned char> {
public: void toBytes(unsigned char* out); }; };
static __forceinline void zfill(unsigned char* d, int n) {
    for (int k = 0; k < n; ++k) d[k] = 0;
}
void Writer::MemberWriteFlags::toBytes(unsigned char* out)
{
    const int numFlags = m_size;
    const int numPadded = (numFlags + 7) & ~7;
    if (getCapacity() < numPadded) {
        int cap2 = getCapacity() + getCapacity();
        int newSize = (numPadded < cap2) ? cap2 : numPadded;
        hkArrayUtil::_reserve(hkContainerTempAllocator_s_alloc, this, newSize, 1);
    }
    int extra = numPadded - m_size;
    zfill(m_data + m_size, extra);
    m_size = numPadded;
    for (int i = 0; i < m_size; i += 8) {
        unsigned char* d = m_data + i;
        unsigned char packed = d[7];
        packed = (unsigned char)((packed << 1) | d[6]);
        packed = (unsigned char)((packed << 1) | d[5]);
        packed = (unsigned char)((packed << 1) | d[4]);
        packed = (unsigned char)((packed << 1) | d[3]);
        packed = (unsigned char)((packed << 1) | d[2]);
        packed = (unsigned char)((packed << 1) | d[1]);
        packed = (unsigned char)((packed << 1) | d[0]);
        *out++ = packed;
    }
    if (getCapacity() < numFlags) {
        int cap2 = getCapacity() + getCapacity();
        int newSize = (numFlags < cap2) ? cap2 : numFlags;
        hkArrayUtil::_reserve(hkContainerTempAllocator_s_alloc, this, newSize, 1);
    }
    m_size = numFlags;
}
}
}   // namespace ns_Writer_MemberWriteFlags_toBytes
