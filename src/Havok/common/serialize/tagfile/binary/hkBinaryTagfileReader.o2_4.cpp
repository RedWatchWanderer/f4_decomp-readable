// Functions of Havok/common/serialize/tagfile/binary/hkBinaryTagfileReader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417e7c80
namespace ns_Reader_readString {
class hkIArchive {
public:
    char pad[0x40];
    void readArrayGeneric(void* array, int elemSize, int count);
    int readRaw(void* buf, int nbytes);
};

struct Obj {
    char pad[8];
    hkIArchive m_ar;
    hkArray<char*> m_strings;

    const char* Reader_readString();
};

const char* Obj::Reader_readString() {
    hkUint8 b;
    m_ar.readArrayGeneric(&b, 1, 1);
    int neg = b & 1;
    hkUint32 uval = ((hkUint32)b & ~0x80u) >> 1;
    int shift = 6;
    if (b & 0x80) {
        hkUint8 b2;
        do {
            m_ar.readArrayGeneric(&b2, 1, 1);
            uval |= ((hkUint32)b2 & ~0x80u) << shift;
            shift += 7;
        } while (b2 & 0x80);
    }
    int val = neg ? -(int)uval : (int)uval;
    if (val > 0) {
        char* s = (char*)hkMemoryRouter::easyAlloc(hkMemoryRouter::getInstance().heap(), val + 1);
        m_ar.readRaw(s, val);
        s[val] = 0;
        m_strings.pushBack(s);
        return s;
    } else {
        return m_strings[-val];
    }
}
}   // namespace ns_Reader_readString

// @f4 0x1417e7da0
namespace ns_IntReader_readUint8 {
class hkIArchive {
public:
    void readArrayGeneric(void* buffer, int count, int size);
};

struct hkByteArray {
    uint8_t* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    uint8_t* begin() {
        return m_data;
    }

    uint8_t* end() {
        return m_data + m_size;
    }

    void setSizeUnchecked(int32_t size) {
        m_size = size;
    }
};

struct IntReader {
    int32_t blockSize;
    hkIArchive* archive;
    uint8_t* current;
    uint8_t* end;
    hkByteArray buf;

    uint8_t readUint8();
};

uint8_t IntReader::readUint8() {
    if (current < end) {
        return *current++;
    }
    buf.setSizeUnchecked(blockSize);
    archive->readArrayGeneric(buf.begin(), 1, blockSize);
    current = buf.begin();
    end = buf.end();
    return *current++;
}
}   // namespace ns_IntReader_readUint8

// @f4 0x1417e7e10
namespace ns_Reader_ForwardReferences_remember_hkDataArray_Value {
struct Entry
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct Array
{
    Entry* entries;
    int32_t count;
    int32_t capacityAndFlags;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

void hkArrayUtil_reserveMore(unsigned char* allocator, Array* array, int entrySize);

void Reader_ForwardReferences_remember_hkDataArray_Value(Array* array, const Entry* source)
{
    if (array->count == (array->capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, array, sizeof(Entry));
    Entry* entry = array->entries + array->count;
    if (entry != nullptr)
    {
        entry->unknown000 = source->unknown000;
        entry->unknown008 = source->unknown008;
    }
    array->count++;
}
}   // namespace ns_Reader_ForwardReferences_remember_hkDataArray_Value

// @f4 0x1417e7e70
namespace ns_Reader_ForwardReferences_remember_hkDataObject_Value {
struct QwordArray;

struct PairEntry
{
    uint64_t unk00;
    uint64_t unk08;
};

struct PairArray
{
    PairEntry* data;
    int32_t size;
    uint32_t capacityBits;
};

struct PairArrayOwner
{
    uint64_t unk00;
    uint64_t unk08;
    PairArray array;
};

extern char hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,QwordArray*,uint32_t);

void Reader_ForwardReferences_remember_hkDataObject_Value(PairArrayOwner* owner, const PairEntry* entry)
{
    PairArray* array = &owner->array;

    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (QwordArray*)array, 0x10);

    PairEntry* slot = array->data + array->size;
    if (slot != 0)
        *slot = *entry;

    array->size++;
}
}   // namespace ns_Reader_ForwardReferences_remember_hkDataObject_Value

// @f4 0x1417e7ee0
namespace ns_hkArray_unsigned_char_hkContainerTempAllocator_reserve {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerTempAllocator_s_alloc;
struct Alloc_1417e7ee0 {
    static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[1];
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

// src: PC_PDB_2019 0x1417e7ee0
template <>
hkResult hkArray<Elem, Alloc_1417e7ee0>::reserve(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(Alloc_1417e7ee0::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArray_unsigned_char_hkContainerTempAllocator_reserve

// @f4 0x1417e7f70
namespace ns_hkArray_unsigned_char_hkContainerTempAllocator_setSize_int {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerTempAllocator_s_alloc;
struct Alloc_1417e7f70 {
    static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[1];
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
    void setSize(int n);
};

// src: PC_PDB_2019 0x1417e7f70
template <>
void hkArray<Elem, Alloc_1417e7f70>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_1417e7f70::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArray_unsigned_char_hkContainerTempAllocator_setSize_int

// @f4 0x1417e7fd0
namespace ns_hkArray_float_hkContainerTempAllocator_setSize {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerTempAllocator_s_alloc;
struct Alloc_1417e7fd0 {
    static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[4];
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
    void setSize(int n);
};

// src: PC_PDB_2019 0x1417e7fd0
template <>
void hkArray<Elem, Alloc_1417e7fd0>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_1417e7fd0::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArray_float_hkContainerTempAllocator_setSize
