// Functions of Havok/common/base/container/string/hkStringBuf in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include "hkPlanarPrelude.h"

// @f4 0x14175b850
namespace ns_hkStringBuf_ctor_char {
struct String
{
    char* data;
    uint32_t size;
    uint32_t capacity;
    char inlineBuffer[8];
};
uint32_t hkString_strLen(const void*);
void hkStringBuf_setLength(String* str, int length);
void hkString_memCpy(char* dest, const void* source, int length);

String* hkStringBuf_ctor_char(String* str, const void* source)
{
    str->data = str->inlineBuffer;
    str->size = 0;
    str->capacity = 0x80000080;

    if (source != 0)
    {
        int length = hkString_strLen(source);
        hkStringBuf_setLength(str, length);
        hkString_memCpy(str->data, source, length);
    }
    else
    {
        str->size = 1;
        str->inlineBuffer[0] = 0;
    }

    return str;
}
}   // namespace ns_hkStringBuf_ctor_char

// @f4 0x14175b8e0
namespace ns_hkStringBuf_ctor_hkStringPtr {
struct Node {
    Node* link;
    uint32_t unk08;
    uint32_t unk0c;
};

void hkStringBuf_operator_assign_char(Node* self, uint64_t flags);

Node* hkStringBuf_ctor_hkStringPtr(Node* self, uint64_t* source)
{
    self->link = self + 1;
    self->unk08 = 0;
    self->unk0c = 0x80000080;
    uint64_t flags = *source & 0xfffffffffffffffe;
    hkStringBuf_operator_assign_char(self, flags);
    return self;
}
}   // namespace ns_hkStringBuf_ctor_hkStringPtr

// @f4 0x14175b920
namespace ns_hkStringBuf_ctor_char_char_char_char_char_char {
struct StringState
{
    char* data;
    uint32_t refCount;
    uint32_t capacity;
    char buffer[0x10];
};

void hkStringBuf_appendJoin(StringState* self, void* arg2, void* arg3, void* arg4, uint64_t arg5, uint64_t arg6, uint64_t arg7);

StringState* hkStringBuf_ctor_char_char_char_char_char_char(StringState* self, void* arg2, void* arg3, void* arg4, uint64_t arg5, uint64_t arg6, uint64_t arg7)
{
    char* buffer = self->buffer;
    self->refCount = 0;
    self->capacity = 0x80000080;
    self->data = buffer;
    *buffer = 0;
    ++self->refCount;
    hkStringBuf_appendJoin(self, arg2, arg3, arg4, arg5, arg6, arg7);
    return self;
}
}   // namespace ns_hkStringBuf_ctor_char_char_char_char_char_char

// @f4 0x14175b980
namespace ns_hkStringBuf_ctor_char_int {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
    unsigned char m10; // +0x10
};

extern unsigned char hkContainerTempAllocator_s_alloc[];
void* hkArrayUtil_reserve(void*, void*, Object*, int, int);
void* hkString_memCpy(void*, void*, int);

Object* hkStringBuf_ctor_char_int(Object* apArg1, void* apArg2, int apArg3)
{
    int tmp;
    apArg1->m8 = 0;
    apArg1->m0 = &apArg1->m10;
    apArg1->mc = 0x80000080;
    if ((apArg3 + 1) > 0x80)
    {
        hkArrayUtil_reserve(&tmp, hkContainerTempAllocator_s_alloc, apArg1, ((apArg3 + 1) < 0x100 ? 0x100 : apArg3 + 1), 1);
    }
    (&apArg1->m8)[0] = apArg3 + 1;
    ((unsigned char*)apArg1->m0)[(__int64)apArg3] = 0;
    hkString_memCpy(apArg1->m0, apArg2, apArg3);
    return apArg1;
}
}   // namespace ns_hkStringBuf_ctor_char_int

// @f4 0x14175ba20
namespace ns_hkStringBuf_ctor_hkStringBuf {
struct StringSource
{
    char* data;
    int length;
};

struct StringDest
{
    char* data;
    int length;
    int capacity;
};

struct AllocatorVtbl
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* (*unk18)(void* self, int* requested);
};

extern uint8_t hkContainerTempAllocator_s_alloc;

StringDest* hkStringBuf_ctor_hkStringBuf(StringDest* dest, StringSource* source)
{
    dest->data = (char*)(dest + 1);
    dest->length = 0;
    dest->capacity = 0x80000080;

    int length = source->length;
    if (length > 0x80)
    {
        int requested = length;
        dest->data = (char*)(*reinterpret_cast<AllocatorVtbl**>(&hkContainerTempAllocator_s_alloc))->unk18(reinterpret_cast<AllocatorVtbl**>(&hkContainerTempAllocator_s_alloc), &requested);
        dest->capacity = requested;
    }

    int count = source->length;
    dest->length = count;
    char* src = source->data;
    char* dst = dest->data;
    for (int i = 0; i < count; ++i)
        dst[i] = src[i];

    return dest;
}
}   // namespace ns_hkStringBuf_ctor_hkStringBuf

// @f4 0x14175bac0
namespace ns_hkStringBuf_operator_assign_hkStringBuf {
// Havok's memory allocator interface, as used by the string buffer. The game reaches it
// through the vtable of the global temp allocator.
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& numBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The allocator object is only known by address here.
extern char hkContainerTempAllocator_s_alloc[];

// hkString: the shared string header (pointer, size, capacity and flags).
struct hkString {
    char* m_string;
    int m_size;
    int m_capacityAndFlags;
};

struct hkStringBuf : hkString {
};

// src: PDB 1.10.155 (hkStringBuf::operator=)
hkStringBuf* hkStringBuf_operator_assign_hkStringBuf(hkStringBuf* self, const hkString* rhs)
{
    hkMemoryAllocator* const allocator = (hkMemoryAllocator*)hkContainerTempAllocator_s_alloc;
    const int capacityAndFlags = self->m_capacityAndFlags;
    if ((capacityAndFlags & 0x3fffffff) < rhs->m_size) {
        if (capacityAndFlags >= 0) {
            allocator->bufFree(self->m_string, capacityAndFlags & 0x3fffffff);
        }
        int newCapacity = rhs->m_size;
        self->m_string = (char*)allocator->bufAlloc(newCapacity);
        self->m_capacityAndFlags = newCapacity;
    }

    const int size = rhs->m_size;
    self->m_size = size;

    char* dst = self->m_string;
    const char* src = rhs->m_string;
    for (int i = 0; i < size; ++i) {
        dst[i] = src[i];
    }
    return self;
}
}   // namespace ns_hkStringBuf_operator_assign_hkStringBuf

// @f4 0x14175bb70
namespace ns_hkStringBuf_operator_assign_char {
struct HashSlot;
struct HashTable;
struct String;
uint32_t hkString_strLen(const void*);
void hkStringBuf_setLength(String*,int);
void hkString_memCpy(char*,const void*,int);
void hkArrayUtil_reserve(HashSlot*,void*,HashTable*,int,int);

extern uint8_t hkContainerTempAllocator_s_alloc;

struct Object {
    uint8_t* buffer;
    uint32_t field08;
    int32_t flags;
};

Object* hkStringBuf_operator_assign_char(Object* object, void* argument)
{
    if (argument != 0)
    {
        uint32_t index = hkString_strLen((const void*)argument);
        hkStringBuf_setLength((String*)object, index);
        hkString_memCpy((char*)object->buffer, (const void*)argument, index);
    }
    else
    {
        int32_t state = object->flags & 0x3fffffff;
        if (state < 1)
        {
            int32_t count = state * 2;
            uint32_t result;
            hkArrayUtil_reserve((HashSlot*)&result, (void*)&hkContainerTempAllocator_s_alloc, (HashTable*)object, count > 1 ? count : 1, 1);
        }
        (&object->field08)[0] = 1;
        *object->buffer = 0;
    }
    return object;
}
}   // namespace ns_hkStringBuf_operator_assign_char

// @f4 0x14175bc20
namespace ns_hkStringBuf_indexOf_hkStringBuf {
struct ByteBuffer {
    uint8_t* data;
    int32_t count;
};

int32_t hkStringBuf_indexOf_hkStringBuf(ByteBuffer* buffer, uint8_t value, int32_t start, int32_t end)
{
    int32_t last = buffer->count - 1;
    int32_t limit = end < last ? end : last;
    for (int32_t i = start; i < limit; ++i) {
        if (buffer->data[i] == value)
            return i;
    }
    return -1;
}
}   // namespace ns_hkStringBuf_indexOf_hkStringBuf

// @f4 0x14175bc60
namespace ns_hkStringBuf_indexOf_hkStringBuf_2 {
struct Object
{
    char* data;
};

void* hkString_strStr(char* ptr);

int hkStringBuf_indexOf_hkStringBuf_2(Object* buffer, int unused, int offset)
{
    char* result = (char*)hkString_strStr(buffer->data + offset);
    if (result != 0)
        return (int)(result - buffer->data);
    return -1;
}
}   // namespace ns_hkStringBuf_indexOf_hkStringBuf_2

// @f4 0x14175bd50
namespace ns_hkStringBuf_lastIndexOf_hkStringBuf {
struct hkContainerTempAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }
    const T& operator[](int i) const { return m_data[i]; }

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

    int lastIndexOf(char c, int start, int end) const;

    hkInplaceArray<char, 128, hkContainerTempAllocator> m_string;
};

// src: PC_PDB_2019 0x14175bd50
int hkStringBuf::lastIndexOf(char c, int start, int end) const
{
    if (end > getLength())
    {
        end = getLength();
    }
    for (int i = end - 1; i >= start; --i)
    {
        if (m_string[i] == c)
        {
            return i;
        }
    }
    return -1;
}
}   // namespace ns_hkStringBuf_lastIndexOf_hkStringBuf

// @f4 0x14175bd90
namespace ns_hkStringBuf_lastIndexOf_hkStringBuf_2 {
namespace hkString
{
    const char* strStr(const char* haystack, const char* needle);
}

class hkStringBuf
{
public:
    int lastIndexOf(const char* needle, int startIndex, int endIndex) const;

    char* m_data;       // hkInplaceArray<char,128>::m_data
    char pad08[0x88];
};

// src: PC_PDB_2019 0x14175bd90
int hkStringBuf::lastIndexOf(const char* needle, int startIndex, int endIndex) const
{
    int result = -1;
    const char* found = hkString::strStr(m_data, needle);
    while (found)
    {
        result = (int)(found - m_data);
        found = hkString::strStr(found + 1, needle);
    }
    return result;
}
}   // namespace ns_hkStringBuf_lastIndexOf_hkStringBuf_2

// @f4 0x14175be00
namespace ns_hkStringBuf_compareTo {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void hkString_strCmp(void*);

void hkStringBuf_compareTo(Object* apArg1)
{
    hkString_strCmp(apArg1->m0);
}
}   // namespace ns_hkStringBuf_compareTo

// @f4 0x14175be10
namespace ns_hkStringBuf_compareToIgnoreCase {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void hkString_strCasecmp(void*);

void hkStringBuf_compareToIgnoreCase(Object* apArg1)
{
    hkString_strCasecmp(apArg1->m0);
}
}   // namespace ns_hkStringBuf_compareToIgnoreCase

// @f4 0x14175be20
namespace ns_hkStringBuf_operator_lt {
class hkBool {
public:
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

namespace hkString {
int strCmp(const char* a, const char* b);
}

class hkStringBuf {
public:
    const char* cString() const { return m_string; }
    hkBool operator<(const char* other) const;
    char* m_string;   // 00 (hkInplaceArray<char,128> data)
};

// src: PC_PDB_2019 0x14175be20
hkBool hkStringBuf::operator<(const char* other) const {
    return hkString::strCmp(cString(), other) < 0;
}
}   // namespace ns_hkStringBuf_operator_lt

// @f4 0x14175be50
namespace ns_hkStringBuf_operator_eq {
int hkStringBuf_compareTo(const void* apThis, const char* apOther);

// src: PC_PDB_2019 0x14175be50
unsigned int hkStringBuf_operator_eq(const void* apThis, const char* apOther)
{
    return hkStringBuf_compareTo(apThis, apOther) == 0;
}
}   // namespace ns_hkStringBuf_operator_eq

// @f4 0x14175be70
namespace ns_hkStringBuf_startsWith {
typedef unsigned int hkBool32;

namespace hkString
{
    int strLen(const char* s);
}

struct hkContainerTempAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }
    const T* begin() const { return m_data; }
    const T& operator[](int i) const { return m_data[i]; }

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

    hkBool32 startsWith(const char* s) const;

    hkInplaceArray<char, 128, hkContainerTempAllocator> m_string;
};

// src: PC_PDB_2019 0x14175be70
// src: PC_PDB_2019 0x14175be70
hkBool32 hkStringBuf::startsWith(const char* s) const
{
    int i = 0;
    for (; m_string[i] != 0 && s[i] != 0; ++i)
    {
        if (m_string[i] != s[i])
        {
            return false;
        }
    }
    return s[i] == 0;
}
}   // namespace ns_hkStringBuf_startsWith

// @f4 0x14175bec0
namespace ns_hkStringBuf_startsWithCase {
typedef unsigned int hkBool32;

namespace hkString
{
    int strLen(const char* s);

    inline char toLower(char c)
    {
        return static_cast<char>((c >= 'A' && c <= 'Z') ? c + ('a' - 'A') : c);
    }
}

struct hkContainerTempAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }
    const T* begin() const { return m_data; }
    const T& operator[](int i) const { return m_data[i]; }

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

    hkBool32 startsWithCase(const char* s) const;

    hkInplaceArray<char, 128, hkContainerTempAllocator> m_string;
};

// src: PC_PDB_2019 0x14175bec0
hkBool32 hkStringBuf::startsWithCase(const char* s) const
{
    for (int i = 0; m_string[i] != 0 && s[i] != 0; ++i)
    {
        if (hkString::toLower(m_string[i]) != hkString::toLower(s[i]))
        {
            return false;
        }
    }
    return true;
}
}   // namespace ns_hkStringBuf_startsWithCase

// @f4 0x14175bf20
namespace ns_hkStringBuf_endsWith {
typedef unsigned int hkBool32;

namespace hkString
{
    int strLen(const char* s);
}

struct hkContainerTempAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }
    const T* begin() const { return m_data; }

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

    hkBool32 endsWith(const char* s) const;

    hkInplaceArray<char, 128, hkContainerTempAllocator> m_string;
};

// src: PC_PDB_2019 0x14175bf20
hkBool32 hkStringBuf::endsWith(const char* s) const
{
    int len = hkString::strLen(s);
    if (len > getLength())
    {
        return false;
    }
    int offset = getLength() - len;
    for (int i = 0; i < len; ++i)
    {
        if (m_string.begin()[offset + i] != s[i])
        {
            return false;
        }
    }
    return true;
}
}   // namespace ns_hkStringBuf_endsWith

// @f4 0x14175bf90
namespace ns_hkStringBuf_endsWithCase {
struct String {
    char* data;
    int32_t length;
};
uint32_t hkString_strLen(const void*);

static inline int lower(char c)
{
    if ((uint8_t)(c - 0x41) <= 0x19)
        return (int)(int8_t)c + 0x20;
    return (int)(int8_t)c;
}

int hkStringBuf_endsWithCase(String* str, const char* text)
{
    int start = hkString_strLen((const void*)text);
    int length = str->length;
    if (start > length - 1)
        return 0;

    int tail = length - start - 1;
    int64_t skip = (int64_t)tail;
    int64_t limit = (int64_t)start;

    for (int64_t i = 0; i < limit; ++i)
    {
        if ((char)lower(str->data[skip + i]) != (char)lower(text[i]))
            return 0;
    }
    return 1;
}
}   // namespace ns_hkStringBuf_endsWithCase
