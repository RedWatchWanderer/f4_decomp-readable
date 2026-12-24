// Functions of Havok/common/geometryutilities/mesh/hkMeshVertexBuffer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <limits.h>
#include <stdint.h>

// @f4 0x141ac7990
namespace ns_hkVertexFormat_Element_getText {
uint64_t hkStringBuf_printf(uint64_t, uint64_t, uint64_t, uint32_t, uint64_t, uint32_t);

extern unsigned char lambda_1472f570_operator_call_helper[];
extern unsigned char string_1896[];

void hkVertexFormat_Element_getText(uint64_t arg1, uint64_t arg2)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x1);
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(arg1);
    const uint8_t value3 = *reinterpret_cast<const uint8_t*>(arg1 + 0x2);
    const uint8_t value4 = *reinterpret_cast<const uint8_t*>(arg1 + 0x3);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(reinterpret_cast<uintptr_t>(lambda_1472f570_operator_call_helper) + (static_cast<uint64_t>(static_cast<uint32_t>(value3)) * 8) + 0x2e08f60);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(reinterpret_cast<uintptr_t>(lambda_1472f570_operator_call_helper) + (static_cast<uint64_t>(static_cast<uint32_t>(value2)) * 8) + 0x2e08f00);
    hkStringBuf_printf(arg2, reinterpret_cast<uintptr_t>(string_1896), value5, static_cast<uint32_t>(value4), value6, static_cast<uint32_t>(value1));
}
}   // namespace ns_hkVertexFormat_Element_getText

// @f4 0x141ac79f0
namespace ns_hkVertexFormat_ctor_void {
struct Object {
    char unk000[0x100];
    unsigned int count;  // 100
};

// src: reasoned; clears the +0x100 counter and returns the object. Name unknown.
Object* hkVertexFormat_ctor_void(Object* object)
{
    object->count = 0;
    return object;
}
}   // namespace ns_hkVertexFormat_ctor_void

// @f4 0x141ac7a10
namespace ns_hkVertexFormat_ctor_hkVertexFormat {
void hkVertexFormat_set(void* apThis);

void* hkVertexFormat_ctor_hkVertexFormat(void* apThis)
{
	hkVertexFormat_set(apThis);
	return apThis;
}
}   // namespace ns_hkVertexFormat_ctor_hkVertexFormat

// @f4 0x141ac7a30
namespace ns_hkVertexFormat_operator_eq {
typedef unsigned char hkUint8;

template<typename ENUM, typename STORAGE>
class hkEnum
{
public:
    bool operator==(ENUM e) const { return m_storage == static_cast<STORAGE>(e); }
    bool operator!=(ENUM e) const { return m_storage != static_cast<STORAGE>(e); }
    operator ENUM() const { return static_cast<ENUM>(m_storage); }

    STORAGE m_storage;
};

template<typename BITS, typename STORAGE>
class hkFlags
{
public:
    STORAGE get() const { return m_storage; }
    bool operator==(const hkFlags& f) const { return f.m_storage == m_storage; }

    STORAGE m_storage;
};

struct hkVertexFormat
{
    enum ComponentType {};
    enum ComponentUsage {};
    enum HintFlags {};

    struct Element
    {
        bool operator==(const Element& rhs) const
        {
            return m_dataType == rhs.m_dataType && m_numValues == rhs.m_numValues && m_usage == rhs.m_usage &&
                   m_subUsage == rhs.m_subUsage && m_flags == rhs.m_flags;
        }

        hkEnum<ComponentType, hkUint8> m_dataType;
        hkUint8 m_numValues;
        hkEnum<ComponentUsage, hkUint8> m_usage;
        hkUint8 m_subUsage;
        hkFlags<HintFlags, hkUint8> m_flags;
        hkUint8 m_pad[3]; // the Havok header's own member (Element is 8 bytes)
    };

    bool operator==(const hkVertexFormat& rhs) const;

    Element m_elements[32];
    int m_numElements;
};

// src: PC_PDB_2019 0x141ac7a30
bool hkVertexFormat::operator==(const hkVertexFormat& rhs) const
{
    if (m_numElements != rhs.m_numElements)
        return false;
    for (int i = 0; i < m_numElements; i++)
    {
        if (!(m_elements[i] == rhs.m_elements[i]))
            return false;
    }
    return true;
}
}   // namespace ns_hkVertexFormat_operator_eq

// @f4 0x141ac7aa0
namespace ns_hkVertexFormat_set {
extern "C" void hkVertexFormat_set(void* dst, void* src)
{
    uint8_t* d = reinterpret_cast<uint8_t*>(dst);
    uint8_t* s = reinterpret_cast<uint8_t*>(src);
    *reinterpret_cast<uint32_t*>(d + 0x100) = *reinterpret_cast<uint32_t*>(s + 0x100);
    int64_t count = *reinterpret_cast<int32_t*>(s + 0x100);
    if (count > 0) {
        uint64_t* dp = reinterpret_cast<uint64_t*>(d);
        uint64_t* sp = reinterpret_cast<uint64_t*>(s);
        do {
            *dp++ = *sp++;
        } while (--count);
    }
}
}   // namespace ns_hkVertexFormat_set

// @f4 0x141ac7ae0
namespace ns_hkVertexFormat_operator_assign {
void hkVertexFormat_set();

void hkVertexFormat_operator_assign(void)
{
    hkVertexFormat_set();
    return;
}
}   // namespace ns_hkVertexFormat_operator_assign

// @f4 0x141ac7af0
namespace ns_hkVertexFormat_makeCanonicalOrder {
extern "C" bool hkVertexFormat_isCanonicalOrder(void* self);
extern "C" void hkVertexFormat_orderComponents(void);
extern "C" void hkAlgorithm_quickSortRecursive_hkMeshVertexBuffer(void* self, int index, int count, void* fn);

struct Obj {
    uint8_t unk00[0x100];
    int32_t count;
};

extern "C" void hkVertexFormat_makeCanonicalOrder(Obj* self)
{
    if (hkVertexFormat_isCanonicalOrder(self)) {
        return;
    }
    int32_t n = self->count;
    if (n <= 1) {
        return;
    }
    hkAlgorithm_quickSortRecursive_hkMeshVertexBuffer(self, 0, n - 1, reinterpret_cast<void*>(&hkVertexFormat_orderComponents));
}
}   // namespace ns_hkVertexFormat_makeCanonicalOrder

// @f4 0x141ac7b40
namespace ns_hkVertexFormat_isCanonicalOrder {
// src: PC_PDB_2019 0x141ac7b40
class hkVertexFormat {
public:
    struct Element {
        uint8_t m_dataType;     // src: reasoned
        uint8_t m_numValues;    // src: reasoned
        uint8_t m_usage;        // src: reasoned
        uint8_t m_subUsage;     // src: reasoned
        uint8_t m_flags;        // src: reasoned
        uint8_t pad05[3];       // src: reasoned
    };

    Element m_elements[32];     // src: PC_PDB_2019 0x141ac7b40
    int32_t m_numElements;      // src: PC_PDB_2019 0x141ac7b40

    bool isCanonicalOrder() const;
};

// src: PC_PDB_2019 0x141ac7b40
bool hkVertexFormat::isCanonicalOrder() const {
    for (int32_t i = 1; i < m_numElements; i++) {
        const Element& prev = m_elements[i - 1];
        const Element& cur = m_elements[i];
        if (prev.m_usage > cur.m_usage) {
            return false;
        }
        if (prev.m_usage >= cur.m_usage) {
            if (prev.m_subUsage > cur.m_subUsage) {
                return false;
            }
            if (prev.m_subUsage == cur.m_subUsage) {
                return false;
            }
        }
    }
    return true;
}
}   // namespace ns_hkVertexFormat_isCanonicalOrder

// @f4 0x141ac7ba0
namespace ns_hkVertexFormat_findElementIndex {
struct hkVertexFormat_findElementIndex_Struct {
    uint8_t unk00[0x100];
    int32_t count;
};

extern "C" int32_t hkVertexFormat_findElementIndex(hkVertexFormat_findElementIndex_Struct* self, uint8_t key, uint32_t value)
{
    int64_t count = self->count;
    int32_t index = 0;
    int64_t i = 0;
    if (count > 0) {
        uint8_t* p = reinterpret_cast<uint8_t*>(self) + 3;
        do {
            if (p[-1] == key && *p == value) {
                return index;
            }
            ++i;
            ++index;
            p += 8;
        } while (i < count);
    }
    return -1;
}
}   // namespace ns_hkVertexFormat_findElementIndex

// @f4 0x141ac7be0
namespace ns_hkVertexFormat_findNextSubUsage {
// One 8-byte table entry.  src: reasoned name
struct Entry
{
    uint16_t m_uId;       // 0x00
    uint8_t m_uKey;       // 0x02
    uint8_t m_uValue;     // 0x03
    uint32_t m_uField04;  // 0x04
};

// src: reasoned name — a fixed table of entries.
struct Table
{
    Entry m_kEntries[32];  // 0x000
    int32_t m_iCount;      // 0x100
};

// src: reasoned name — returns the largest value stored for the key, plus one.
int hkVertexFormat_findNextSubUsage(Table* self, int key)
{
    int result = 0;
    int64_t count = self->m_iCount;
    if (count > 0)
    {
        Entry* entry = self->m_kEntries;
        do
        {
            if (entry->m_uKey == (uint8_t)key)
            {
                int value = entry->m_uValue + 1;
                if (value > result)
                    result = value;
            }
            ++entry;
        } while (--count);
    }
    return result;
}
}   // namespace ns_hkVertexFormat_findNextSubUsage

// @f4 0x141ac7c20
namespace ns_hkVertexFormat_addElement_hkMeshVertexBuffer {
// src: PC_PDB_2019 0x141ac7c20
class hkVertexFormat {
public:
    enum ComponentType { TYPE_NONE };
    enum ComponentUsage { USAGE_NONE };
    struct Element {
        unsigned char m_dataType, m_numValues, m_usage, m_subUsage, m_flags;
        unsigned char m_padding[3];
    };
    Element m_elements[32];
    int m_numElements;
    int findNextSubUsage(ComponentUsage usage) const;
    void addElement(ComponentUsage usage, ComponentType type, int numValues, int flags);
};
void hkVertexFormat::addElement(ComponentUsage usage, ComponentType type, int numValues, int flags)
{
    int index = m_numElements;
    if (index >= 32)
        return;
    int subUsage = findNextSubUsage(usage);
    Element& element = m_elements[index];
    m_numElements = index + 1;
    element.m_subUsage = static_cast<unsigned char>(subUsage);
    element.m_dataType = static_cast<unsigned char>(type);
    element.m_numValues = static_cast<unsigned char>(numValues);
    element.m_usage = static_cast<unsigned char>(usage);
    element.m_flags = static_cast<unsigned char>(flags);
}
}   // namespace ns_hkVertexFormat_addElement_hkMeshVertexBuffer

// @f4 0x141ac7ca0
namespace ns_hkVertexFormat_addElement_hkVertexFormat_Element {
extern "C" int hkVertexFormat_findElementIndex(void* self, uint32_t a, uint32_t b);

struct Cls {
    uint8_t unk00[0x100];
    int32_t count;
};

extern "C" void hkVertexFormat_addElement(Cls* self, uint8_t* data)
{
    if (self->count < 0x20) {
        uint32_t b = data[3];
        uint32_t a = data[2];
        if (hkVertexFormat_findElementIndex(self, a, b) < 0) {
            int64_t idx = self->count;
            uint64_t value = *reinterpret_cast<uint64_t*>(data);
            *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + idx * 8) = value;
            self->count++;
        }
    }
}
}   // namespace ns_hkVertexFormat_addElement_hkVertexFormat_Element

// @f4 0x141ac7cf0
namespace ns_hkVertexFormat_calculateSharingType {
extern "C" int32_t hkVertexFormat_calculateSharingType(uint8_t* self)
{
    int32_t count = *reinterpret_cast<int32_t*>(self + 0x100);
    int32_t result = 0;
    int32_t flagged = result;
    int64_t remaining = count;
    if (count > 0) {
        uint8_t* p = self + 4;
        do {
            if ((*p & 8) != 0) {
                ++flagged;
            }
            p += 8;
            --remaining;
        } while (remaining != 0);
        if (flagged != 0) {
            result = (flagged != count) ? 2 : 1;
        }
    }
    return result;
}
}   // namespace ns_hkVertexFormat_calculateSharingType

// @f4 0x141ac7d30
namespace ns_hkMeshVertexBuffer_LockedVertices_findBufferIndex {
struct Cls {
    uint8_t unk00[0x300];
    int32_t count;
};

extern "C" int32_t hkMeshVertexBuffer_LockedVertices_findBufferIndex(Cls* self, uint8_t key, uint32_t value)
{
    int64_t n = self->count;
    uint32_t idx = 0;
    int64_t i = 0;
    if (n > 0) {
        uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0xF;
        do {
            if (p[-1] == key && *p == value) {
                return static_cast<int32_t>(idx);
            }
            ++i;
            ++idx;
            p += 0x18;
        } while (i < n);
    }
    return -1;
}
}   // namespace ns_hkMeshVertexBuffer_LockedVertices_findBufferIndex

// @f4 0x141ac7d70
namespace ns_hkVertexFormat_orderComponents {
// src: reasoned; a key compared by its bytes at +2, then +3
struct Key {
    unsigned char unk00[2];
    unsigned char major;  // 02
    unsigned char minor;  // 03
};

// src: reasoned; true when a orders before b (major byte, then minor byte). Name unknown.
bool hkVertexFormat_orderComponents(const Key* a, const Key* b)
{
    return a->major < b->major || (a->major == b->major && a->minor < b->minor);
}
}   // namespace ns_hkVertexFormat_orderComponents

// @f4 0x141ac7d90
namespace ns_hkAlgorithm_quickSort_hkMeshVertexBuffer {
typedef bool (*Comparator)(const void*, const void*);
void hkAlgorithm_quickSortRecursive_hkMeshVertexBuffer(const void**, int, int, Comparator);
void hkAlgorithm_quickSort_hkMeshVertexBuffer(const void** values, int count, Comparator compare)
{
    if (count > 1)
        hkAlgorithm_quickSortRecursive_hkMeshVertexBuffer(values, 0, count - 1, compare);
}
}   // namespace ns_hkAlgorithm_quickSort_hkMeshVertexBuffer

// @f4 0x141ac7db0
namespace ns_hkAlgorithm_quickSortRecursive_hkMeshVertexBuffer {
// src: PDB 1.10.155

struct Elem { uint64_t raw; };

void quickSortRecursive(
    Elem* pArr,
    int d,
    int h,
    bool (*cmpLess)(const Elem&, const Elem&))
{
    int i, j;
    __declspec(align(16)) Elem str;

begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];

    do {
        while (cmpLess(pArr[j], str)) j++;
        while (cmpLess(str, pArr[i])) i--;

        if (i >= j) {
            if (i != j) {
                Elem zal = pArr[i];
                pArr[i] = pArr[j];
                pArr[j] = zal;
            }
            i--;
            j++;
        }
    } while (j <= i);

    if (d < i) {
        quickSortRecursive(pArr, d, i, cmpLess);
    }
    if (j < h) {
        d = j;
        goto begin;
    }
}
}   // namespace ns_hkAlgorithm_quickSortRecursive_hkMeshVertexBuffer
