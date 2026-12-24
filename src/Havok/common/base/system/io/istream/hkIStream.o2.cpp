// Functions of Havok/common/base/system/io/istream/hkIStream in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1417ca070
namespace ns_readFloat {
class hkStreamReader {
public:
    virtual ~hkStreamReader();
    virtual void vfunc08() = 0;
    virtual void vfunc10() = 0;
    virtual void vfunc18() = 0;
    virtual void vfunc20() = 0;
    virtual void vfunc28() = 0;
    virtual int skip(int nbytes) = 0;
    virtual int peek(void* buf, int nbytes) = 0;
};

// Note: vtable offsets:
// +0x00: dtor
// +0x08..+0x28: 5 virtuals
// +0x30: skip(int)
// +0x38: peek(void*, int)

namespace hkString {
    float atof(const char* s);
}

void eatWhiteSpace(hkStreamReader& reader);

extern float real_bf800000;

// src: PC_PDB_2019 0x1417ca070
float readFloat(hkStreamReader& reader)
{
    eatWhiteSpace(reader);

    char storage[256];
    int len = 0;
    int nread = reader.peek(storage, 255);
    if (nread != 0 && ((storage[0] >= '0' && storage[0] <= '9') || storage[0] == '+' || storage[0] == '-' || storage[0] == '.' || storage[0] == ',')) {
        for (len = 1; len < nread; ++len) {
            char ch = storage[len];
            if ((ch >= '0' && ch <= '9') || ch == '+' || ch == '-' || ch == 'e' || ch == 'E' || ch == '.' || ch == ',') {
                if (ch == '.' || ch == ',') {
                    storage[len] = '.';
                }
            } else {
                break;
            }
        }
        reader.skip(len);
    } else {
        reader.skip(1);
    }

    storage[len] = '\0';

    if (len > 0) {
        return hkString::atof(storage);
    }
    return real_bf800000;
}
}   // namespace ns_readFloat

// @f4 0x1417ca160
namespace ns_readInteger_short {
uint16_t readInteger64_hkIStream(uint64_t address, bool* negative);

void readInteger_short(uint64_t address, uint16_t* out)
{
    bool negative;
    uint16_t value = readInteger64_hkIStream(address, &negative);
    if (negative)
        value = -value;
    *out = value;
}
}   // namespace ns_readInteger_short

// @f4 0x1417ca190
namespace ns_readInteger_unsigned_short {
uint16_t readInteger64_hkIStream(uint64_t address, bool* negative);

void readInteger_unsigned_short(uint64_t address, uint16_t* out)
{
    bool negative;
    uint16_t value = readInteger64_hkIStream(address, &negative);
    if (negative)
        value = -value;
    *out = value;
}
}   // namespace ns_readInteger_unsigned_short

// @f4 0x1417ca1c0
namespace ns_readInteger_int {
struct ResultSlot;
int readInteger64_hkIStream(void*,ResultSlot*);

void readInteger_int(void* self, int* result)
{
    uint8_t flag;
    int value = readInteger64_hkIStream(self, (ResultSlot*)&flag);
    if (flag != 0)
        value = -value;
    *result = value;
}
}   // namespace ns_readInteger_int

// @f4 0x1417ca1f0
namespace ns_readInteger_unsigned_int {
struct ResultSlot;
int readInteger64_hkIStream(void*,ResultSlot*);

void readInteger_unsigned_int(void* self, int* result)
{
    uint8_t flag;
    int value = readInteger64_hkIStream(self, (ResultSlot*)&flag);
    if (flag != 0)
        value = -value;
    *result = value;
}
}   // namespace ns_readInteger_unsigned_int

// @f4 0x1417ca220
namespace ns_readInteger_int64 {
struct Object;

int64_t readInteger64_hkIStream(Object* object, bool* flag);

void readInteger_int64(Object* object, int64_t* result)
{
    bool flag;
    int64_t value = readInteger64_hkIStream(object, &flag);
    if (flag)
        value = -value;
    *result = value;
}
}   // namespace ns_readInteger_int64

// @f4 0x1417ca250
namespace ns_readInteger_unsigned_int64 {
struct Object;

int64_t readInteger64_hkIStream(Object* object, bool* flag);

void readInteger_unsigned_int64(Object* object, int64_t* result)
{
    bool flag;
    int64_t value = readInteger64_hkIStream(object, &flag);
    if (flag)
        value = -value;
    *result = value;
}
}   // namespace ns_readInteger_unsigned_int64

// @f4 0x1417ca2e0
namespace ns_hkRefPtr_hkStreamReader_dtor {
class hkBaseObject
{
public:
    virtual ~hkBaseObject() throw() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void Slot1();
    virtual void Slot2();
    virtual void deleteThisReferencedObject();   // 0x18

    void removeReference()
    {
        if (m_memSizeAndFlags)
        {
            long expected;
            long updated;
            do
            {
                expected = *(long*)&m_referenceCount;
                updated = (((expected - 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange((long*)&m_referenceCount, updated, expected) != expected);
            if ((updated & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class hkStreamReader : public hkReferencedObject
{
};

template <class T>
class hkRefPtr
{
public:
    ~hkRefPtr() throw();
    T* m_pntr;
};

// src: PC_PDB_2019 0x1417ca2e0
template <class T>
hkRefPtr<T>::~hkRefPtr() throw()
{
    if (m_pntr)
        m_pntr->removeReference();
    m_pntr = 0;
}

template class hkRefPtr<hkStreamReader>;
}   // namespace ns_hkRefPtr_hkStreamReader_dtor

// @f4 0x1417ca340
namespace ns_hkMemoryStreamReader_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkMemoryStreamReader_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkMemoryStreamReader_operator_new

// @f4 0x1417ca370
namespace ns_hkMemoryTrackStreamReader_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkMemoryTrackStreamReader_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkMemoryTrackStreamReader_operator_new

// @f4 0x1417ca3a0
namespace ns_hkIstream_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkIstream_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkIstream_operator_delete

// @f4 0x1417ca3f0
namespace ns_hkRefPtr_hkStreamReader_operator_assign_hkStreamReader {
class hkBaseObject
{
public:
    virtual ~hkBaseObject() throw() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void Slot1();
    virtual void Slot2();
    virtual void deleteThisReferencedObject();   // 0x18

    void addReference()
    {
        if (m_memSizeAndFlags)
        {
            long expected;
            long updated;
            do
            {
                expected = *(long*)&m_referenceCount;
                updated = (((expected + 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange((long*)&m_referenceCount, updated, expected) != expected);
        }
    }

    void removeReference()
    {
        if (m_memSizeAndFlags)
        {
            long expected;
            long updated;
            do
            {
                expected = *(long*)&m_referenceCount;
                updated = (((expected - 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange((long*)&m_referenceCount, updated, expected) != expected);
            if ((updated & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class hkStreamReader : public hkReferencedObject
{
};

template <class T>
class hkRefPtr
{
public:
    void operator=(T* e);
    T* m_pntr;
};

// src: PC_PDB_2019 0x1417ca3f0
template <class T>
void hkRefPtr<T>::operator=(T* e)
{
    if (e)
        e->addReference();
    if (m_pntr)
        m_pntr->removeReference();
    m_pntr = e;
}

template void hkRefPtr<hkStreamReader>::operator=(hkStreamReader* e);
}   // namespace ns_hkRefPtr_hkStreamReader_operator_assign_hkStreamReader

// @f4 0x1417ca480
namespace ns_hkRefPtr_hkStreamReader_operator_assign_hkRefNew_hkStreamReader {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void pad1();
    virtual void pad2();
    virtual void deleteThisReferencedObject() const;

    union {
        struct {
            short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void removeReference() {
        if (m_memSizeAndFlags != 0) {
            long oldVal;
            long newVal;
            do {
                oldVal = m_memSizeAndRefCount;
                newVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newVal, oldVal) != oldVal);
            if ((newVal & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }
};

class hkStreamReader : public hkReferencedObject {};

template <typename T>
class hkRefNew {
public:
    T* m_pntr;
};

template <typename T>
class hkRefPtr {
public:
    void operator=(hkRefNew<T> e);
    T* m_pntr;
};

// src: PC_PDB_2019 0x1417ca480
template <>
void hkRefPtr<hkStreamReader>::operator=(hkRefNew<hkStreamReader> e) {
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e.m_pntr;
}
}   // namespace ns_hkRefPtr_hkStreamReader_operator_assign_hkRefNew_hkStreamReader

// @f4 0x1417ca4f0
namespace ns_hkIstream_scalar_deleting_dtor {
// src: PC_PDB_2019 0x1417ca4f0
// hkIstream's scalar deleting destructor: runs the destructor, then (when asked) returns the object to the thread's
// Havok heap using its recorded allocation size (or the class size when none was recorded).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance();
    hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;
};

extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS index)

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class __declspec(novtable) hkIstream : public hkReferencedObject
{
public:
    virtual ~hkIstream();

    void operator delete(void* p)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        int size = (b->m_memSizeAndFlags == 0xffff) ? (int)sizeof(hkIstream) : b->m_memSizeAndFlags;
        hkMemoryRouter::getInstance().heap().blockFree(p, size);
    }

    void* hkIstream_scalar_deleting_dtor(unsigned int auiFlags);

    uint8_t unk10[0x18 - 0x10];
};

// The compiler-generated scalar deleting destructor, written out under the placeholder name.
void* hkIstream::hkIstream_scalar_deleting_dtor(unsigned int auiFlags)
{
    this->hkIstream::~hkIstream();
    if (auiFlags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_hkIstream_scalar_deleting_dtor

// @f4 0x1417ca550
namespace ns_hkRefPtr_hkStreamReader_setAndDontIncrementRefCount {
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void getClassType();
    virtual void calcContentStatistics();
    virtual void deleteThisReferencedObject();

    void removeReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((short)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            short m_referenceCount;
            unsigned short m_memSize;
        };
    };
};

class hkStreamReader : public hkReferencedObject
{
};

template <class T> class hkRefPtr;

template <> class hkRefPtr<hkStreamReader>
{
public:
    void setAndDontIncrementRefCount(hkStreamReader* e);

    hkStreamReader* m_pntr;
};

// src: PC_PDB_2019 0x1417ca550
void hkRefPtr<hkStreamReader>::setAndDontIncrementRefCount(hkStreamReader* e)
{
    hkStreamReader* old = m_pntr;
    if (old && old != e && old->m_memSize != 0)
        old->removeReference();
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkStreamReader_setAndDontIncrementRefCount
