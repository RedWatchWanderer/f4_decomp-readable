// Functions of Havok/common/base/container/string/hkStringBuf in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x14175c030
namespace ns_hkStringBuf_split {
// src: Havok (hkMemoryAllocator)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

// src: Havok (hkContainerTempAllocator::s_alloc)
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;

// src: Havok (hkContainerTempAllocator)
struct hkContainerTempAllocator
{
    static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; }
};

// src: Havok (hkArrayUtil)
struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

// src: Havok (hkArray<T, Allocator>)
template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T* begin() { return m_data; }
    T& operator[](int i) { return m_data[i]; }

    void pushBack(const T& e)
    {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(Allocator::get(), this, sizeof(T));
        m_data[m_size++] = e;
    }

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkInplaceArray<T, N, Allocator>)
template <class T, unsigned int N, class Allocator>
class hkInplaceArray : public hkArray<T, Allocator>
{
public:
    T m_storage[N];
};

// src: PC_PDB_2019 (hkStringBuf)
class hkStringBuf
{
public:
    int indexOf(char c, int startIndex = 0, int endIndex = 0x7fffffff) const;
    int split(int sep, hkArray<const char*, hkContainerTempAllocator>& bits);

    hkInplaceArray<char, 128, hkContainerTempAllocator> m_string;   // 00
};

// src: PC_PDB_2019 0x14175c030
int hkStringBuf::split(int sep, hkArray<const char*, hkContainerTempAllocator>& bits)
{
    bits.pushBack(m_string.begin());
    int numBits = bits.getSize();
    int cur = 0;
    int i;
    while ((i = indexOf(char(sep), cur)) >= 0)
    {
        m_string[i] = 0;
        cur = i + 1;
        bits.pushBack(m_string.begin() + cur);
        numBits = bits.getSize();
    }
    return numBits;
}
}   // namespace ns_hkStringBuf_split

// @f4 0x14175c140
namespace ns_hkStringBuf_clear {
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
};

struct hkContainerTempAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

extern hkContainerTempAllocator::Allocator hkContainerTempAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerTempAllocator::get(const void*)
{
    return hkContainerTempAllocator_s_alloc;
}

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    T& operator[](int i) { return m_data[i]; }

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

    void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void setSize(int n) { this->_setSize(Allocator::get(this), n); }
};

template<typename T, unsigned N, typename Allocator>
class hkInplaceArray : public hkArray<T, Allocator>
{
public:
    T m_storage[N];
};

class hkStringBuf
{
public:
    void clear();

    hkInplaceArray<char, 128, hkContainerTempAllocator> m_string;
};

// Leaves just the terminator.
// src: PC_PDB_2019 0x14175c140
void hkStringBuf::clear()
{
    m_string.setSize(1);
    m_string[0] = 0;
}
}   // namespace ns_hkStringBuf_clear

// @f4 0x14175c4a0
namespace ns_hkStringBuf_operator_add_assign {
extern uint8_t hkContainerTempAllocator_s_alloc;

uint32_t hkString_strLen(const void* key);
void hkArrayBase_char_insertAt(void* self, const void* table, uint32_t index, const void* key, uint32_t hint);

struct Context
{
    void* unk00;
    uint32_t count;
};

void* hkStringBuf_operator_add_assign(Context* self, const void* key)
{
    if (key != 0)
    {
        uint32_t hint = hkString_strLen(key);
        hkArrayBase_char_insertAt(self, &hkContainerTempAllocator_s_alloc, self->count - 1, key, hint);
    }
    return self;
}
}   // namespace ns_hkStringBuf_operator_add_assign

// @f4 0x14175c630
namespace ns_hkStringBuf_setJoin {
extern void hkStringBuf_clear(void);
extern void hkStringBuf_appendJoin(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t hkStringBuf_setJoin(uint64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4, uint64_t argument5,uint64_t argument6,uint64_t argument7)
{
  hkStringBuf_clear();
  hkStringBuf_appendJoin((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(argument4), (uint64_t)(argument5), (uint64_t)(argument6), (uint64_t)(argument7));
  return argument1;
}
}   // namespace ns_hkStringBuf_setJoin

// @f4 0x14175c6b0
namespace ns_hkStringBuf_chompStart {
namespace hkMath
{
    template<typename T>
    inline T min2(T a, T b)
    {
        return (a < b) ? a : b;
    }
}

namespace hkMemUtil
{
    inline void memMove(void* dst, const void* src, int nbytes)
    {
        char* d = static_cast<char*>(dst);
        const char* s = static_cast<const char*>(src);
        if (nbytes > 0)
        {
            for (unsigned i = 0; i < unsigned(nbytes); ++i)
            {
                d[i] = s[i];
            }
        }
    }
}

struct hkContainerTempAllocator;

template<typename T>
class hkArrayBase
{
public:
    int getSize() const { return m_size; }

    void removeAtAndCopy(int index, int numToRemove)
    {
        m_size -= numToRemove;
        hkMemUtil::memMove(m_data + index, m_data + index + numToRemove, (m_size - index) * int(sizeof(T)));
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
};

template<typename T, unsigned N, typename Allocator>
class hkInplaceArray : public hkArray<T, Allocator>
{
public:
    T m_storage[N];
};

class hkStringBuf
{
public:
    int getLength() const { return m_string.getSize() - 1; }

    void chompStart(int n);

    hkInplaceArray<char, 128, hkContainerTempAllocator> m_string;
};

// Removes the first n characters (at most the whole string).
// src: PC_PDB_2019 0x14175c6b0
void hkStringBuf::chompStart(int n)
{
    n = hkMath::min2(n, getLength());
    if (n > 0)
    {
        m_string.removeAtAndCopy(0, n);
    }
}
}   // namespace ns_hkStringBuf_chompStart

// @f4 0x14175c700
namespace ns_hkStringBuf_chompEnd {
// src: PC_PDB_2019 0x14175c700

// The Havok in-place array and the string built on it are not part of the shared headers, so
// the part of them this member needs is declared here.

// The allocator the array would use once it grows past the in-place storage.
class hkContainerTempAllocator
{
};

// An array whose first N elements live inside the object itself. The top bit of the capacity
// word says the storage is still the in-place one.
template <class T, int N, class Alloc>
class hkInplaceArray
{
public:
    hkInplaceArray(int aSize, const T& aFill)
    {
        m_capacityAndFlags = (int)(N | 0x80000000u);
        m_size = aSize;
        m_data = m_localStore;
        for (int i = 0; i < aSize; ++i)
            m_localStore[i] = aFill;
    }

    int getSize() const
    {
        return m_size;
    }

    T* m_data;                  // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0c
    T m_localStore[N];          // 0x10
};

// A string that keeps short contents in the object and moves to the heap once it outgrows it.
class hkStringBuf
{
public:
    hkStringBuf();

    // Drops the last characters, keeping the string terminated.
    void chompEnd(int aNumChars);

private:
    void setLength(int aLength);

    hkInplaceArray<char, 128, hkContainerTempAllocator> m_string;   // 0x00
};

// Cuts the length back by the given number of characters, never below the terminator.
void hkStringBuf::chompEnd(int aNumChars)
{
    if (aNumChars > 0)
    {
        int iNewLength = m_string.getSize() - aNumChars - 1;
        setLength(iNewLength < 0 ? 0 : iNewLength);
    }
}
}   // namespace ns_hkStringBuf_chompEnd

// @f4 0x14175c730
namespace ns_hkStringBuf_slice {
struct hkResult { int m_enum; hkResult(int value) : m_enum(value) {} };
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
class hkArrayUtil {
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
};
namespace hkMemUtil { void memMove(void* dest, const void* src, int bytes); }
namespace hkMath { template <class T> T max2(T a, T b) { return b < a ? a : b; } }
struct hkArrayChar {
    char* m_data;
    int m_size;
    int m_capacityAndFlags;
    void setSize(int size) {
        int capacity = m_capacityAndFlags & 0x3fffffff;
        if (capacity < size) {
            int newCapacity = hkMath::max2(capacity * 2, size);
            hkArrayUtil::_reserve(hkContainerTempAllocator_s_alloc, this, newCapacity, 1);
        }
        m_size = size;
    }
    char& operator[](int index) { return m_data[index]; }
};
class hkStringBuf {
public:
    hkArrayChar m_string;
    void slice(int startOffset, int length);
};

// src: PC_PDB_2019 0x14175c730
void hkStringBuf::slice(int startOffset, int length)
{
    if (startOffset != 0)
        hkMemUtil::memMove(m_string.m_data, m_string.m_data + startOffset, length);
    m_string.setSize(length + 1);
    m_string[length] = 0;
}
}   // namespace ns_hkStringBuf_slice

// @f4 0x14175c7b0
namespace ns_hkStringBuf_set {
// src: PC_PDB_2019 0x14175c7b0
// hkStringBuf::set (Havok/Common/Base/Container/String/hkStringBuf.cpp): copies len characters of s (the whole string
// when len is negative) into the buffer and terminates it.

class hkMemoryAllocator;

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;   // hkContainerTempAllocator::s_alloc (src: Havok)

// src: Havok (hkResult)
struct hkResult
{
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;
};

// src: Havok (hkArrayUtil)
struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

// src: Havok (hkString)
namespace hkString
{
    int strLen(const char* s);
}

// src: Havok (hkMemUtil)
namespace hkMemUtil
{
    void memCpy(void* dst, const void* src, int nbytes);
}

// src: Havok (hkInplaceArray<char, 128, hkContainerTempAllocator>, reduced)
class hkInplaceArrayChar128
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

    void setSize(int n)
    {
        if (getCapacity() < n) {
            int capacity2 = 2 * getCapacity();
            int newCapacity = (n < capacity2) ? capacity2 : n;
            hkArrayUtil::_reserve(hkContainerTempAllocator_s_alloc, this, newCapacity, sizeof(char));
        }
        m_size = n;
    }

    char& operator[](int i) { return m_data[i]; }
    char* begin() { return m_data; }

    char* m_data;                 // 00
    int m_size;                   // 08
    int m_capacityAndFlags;       // 0c
    char m_storage[128];          // 10
};

// src: PC_PDB_2019 (hkStringBuf)
class hkStringBuf
{
public:
    void set(const char* s, int len);

    hkInplaceArrayChar128 m_string;   // 00
};

void hkStringBuf::set(const char* s, int len)
{
    if (len < 0) {
        len = hkString::strLen(s);
    }
    m_string.setSize(len + 1);
    m_string[len] = 0;
    hkMemUtil::memCpy(m_string.begin(), s, len);
}
}   // namespace ns_hkStringBuf_set

// @f4 0x14175c850
namespace ns_hkStringBuf_append {
extern void hkStringBuf_setLength(uint64_t, uint32_t);
extern uint32_t hkString_strLen(uint64_t);
extern void hkMemUtil_memCpy_void_void_int(uint64_t, uint64_t, uint32_t);

void hkStringBuf_append(int64_t *argument1,int64_t argument2,int argument3)
{
  int value1;

  if (argument2 != 0) {
    if (argument3 < 0) {
      argument3 = hkString_strLen((uint64_t)(argument2));
    }
    value1 = (int)argument1[1] + -1;
    hkStringBuf_setLength((uint64_t)(argument1), (uint32_t)(value1 + argument3));
    hkMemUtil_memCpy_void_void_int((uint64_t)((int64_t)value1 + *argument1), (uint64_t)(argument2), (uint32_t)(argument3));
  }
  return;
}
}   // namespace ns_hkStringBuf_append

// @f4 0x14175c8e0
namespace ns_hkStringBuf_insert {
extern uint8_t hkContainerTempAllocator_s_alloc;
uint32_t hkString_strLen(const void*);
void hkArrayBase_char_insertAt(void*,const void*,uint32_t,const void*,uint32_t);

void hkStringBuf_insert(void* a, int b, void* c, int d)
{
    if (c == 0)
        return;

    int value = d;
    if (value < 0)
        value = hkString_strLen((const void*)c);

    hkArrayBase_char_insertAt(a, (const void*)&hkContainerTempAllocator_s_alloc, b, (const void*)c, value);
}
}   // namespace ns_hkStringBuf_insert

// @f4 0x14175c940
namespace ns_hkStringBuf_pathBasename {
struct Parser;
int hkStringBuf_lastIndexOf(Parser*,uint8_t,uint32_t,int);
void hkStringBuf_chompStart(Parser*,int);

void hkStringBuf_pathBasename(char* path)
{
    char* current = path;
    int backward = hkStringBuf_lastIndexOf((Parser*)current, 0x2f, 0, 0x7fffffff);
    int forward = hkStringBuf_lastIndexOf((Parser*)current, 0x5c, 0, 0x7fffffff);
    int longest = backward;
    if (forward > longest)
        longest = forward;
    if (longest >= 0)
        hkStringBuf_chompStart((Parser*)current, (uint32_t)(longest + 1));
}
}   // namespace ns_hkStringBuf_pathBasename

// @f4 0x14175c9a0
namespace ns_hkStringBuf_pathDirname {
struct Parser;
int hkStringBuf_lastIndexOf(Parser*,uint8_t,uint32_t,int);
void hkStringBuf_slice(void* object, int start, int count);
void hkStringBuf_clear(Parser*);

void hkStringBuf_pathDirname(void* object)
{
    int slash = hkStringBuf_lastIndexOf((Parser*)object, '/', 0, 0x7fffffff);
    int backslash = hkStringBuf_lastIndexOf((Parser*)object, '\\', 0, 0x7fffffff);
    int pos = slash;
    if (backslash > pos)
        pos = backslash;
    if (pos >= 0)
    {
        hkStringBuf_slice(object, 0, pos);
        return;
    }
    hkStringBuf_clear((Parser*)object);
}
}   // namespace ns_hkStringBuf_pathDirname

// @f4 0x14175ccf0
namespace ns_hkStringBuf_pathExtension {
struct Parser;

int hkStringBuf_lastIndexOf(Parser* parser, uint8_t delimiter, uint32_t flags, int maxCount);
void hkStringBuf_chompStart(Parser* parser, int value);
void hkStringBuf_clear(Parser* parser);

void hkStringBuf_pathExtension(Parser* parser)
{
    int value = hkStringBuf_lastIndexOf(parser, 0x2e, 0, 0x7fffffff);
    if (value != -1)
        hkStringBuf_chompStart(parser, value);
    else
        hkStringBuf_clear(parser);
}
}   // namespace ns_hkStringBuf_pathExtension

// @f4 0x14175ce90
namespace ns_hkStringBuf_replace_hkStringBuf {
typedef unsigned int hkBool32;

struct hkContainerTempAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, unsigned N, typename Allocator>
class hkInplaceArray : public hkArray<T, Allocator>
{
public:
    T m_storage[N];
};

class hkStringBuf
{
public:
    int getLength() const { return m_string.getSize() - 1; }

    enum ReplaceType
    {
        REPLACE_ONE,
        REPLACE_ALL
    };

    hkBool32 replace(char from, char to, ReplaceType rt);

    hkInplaceArray<char, 128, hkContainerTempAllocator> m_string;
};

// src: PC_PDB_2019 0x14175ce90
hkBool32 hkStringBuf::replace(char from, char to, ReplaceType rt)
{
    hkBool32 replaced = false;
    for (int i = 0; i < getLength(); ++i)
    {
        if (m_string[i] == from)
        {
            m_string[i] = to;
            replaced = true;
            if (rt == REPLACE_ONE)
            {
                break;
            }
        }
    }
    return replaced;
}
}   // namespace ns_hkStringBuf_replace_hkStringBuf
