// Functions of Havok/common/base/system/io/platform/stdio/hkStdioStreamReader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <new>
#include <stdio.h>
#include <windows.h>

// @f4 0x141896c80
namespace ns_hkStdioStreamReader_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    unsigned char m18; // +0x18
};

extern unsigned char hkStdioStreamReader_vftable[];

Object* hkStdioStreamReader_ctor(Object* apArg1, void* apArg2)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = hkStdioStreamReader_vftable;
    apArg1->m10 = apArg2;
    apArg1->m18 = (apArg2 != 0);
    return apArg1;
}
}   // namespace ns_hkStdioStreamReader_ctor

// @f4 0x141896cb0
namespace ns_hkStdioStreamReader_dtor {
extern void* hkStdioStreamReader_vftable;
extern void* hkBaseObject_vftable;
extern void (*imp_fclose)(void* stream);

struct StreamReader {
    void* vftable;
    void* unk08;
    void* file;
};

void hkStdioStreamReader_dtor(StreamReader* reader)
{
    reader->vftable = &hkStdioStreamReader_vftable;
    if (reader->file != 0)
        imp_fclose(reader->file);
    reader->vftable = &hkBaseObject_vftable;
}
}   // namespace ns_hkStdioStreamReader_dtor

// @f4 0x141896cf0
namespace ns_hkStdioStreamReader_read {
// hkStdioStreamReader (Havok): stream reader over a stdio file handle.
class hkStdioStreamReader
{
public:
    virtual int read(void* buf, int nbytes);

    int unk08;
    int unk0c;
    void* m_handle;
    char m_isOk;
};

// src: PC_PDB_2019 0x141896cf0
int hkStdioStreamReader::read(void* buf, int nbytes)
{
    int nread = (int)fread(buf, 1, nbytes, (FILE*)m_handle);
    if (nread <= 0)
    {
        m_isOk = false;
    }
    return nread;
}
}   // namespace ns_hkStdioStreamReader_read

// @f4 0x141896d30
namespace ns_hkStdioStreamReader_isOk {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

struct Object2
{
    unsigned char m0; // +0x0
};


Object2* hkStdioStreamReader_isOk(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->m18;
    return apArg2;
}
}   // namespace ns_hkStdioStreamReader_isOk

// @f4 0x141896d40
namespace ns_hkStdioStreamReader_peek {
struct Stream
{
    char unk00[0x10];
    FILE* file;
    bool ok;
};

int hkStdioStreamReader_peek(Stream* stream, void* buffer, int count)
{
    FILE* file = stream->file;
    int read = (int)fread(buffer, 1, (size_t)count, file);
    if (fseek(file, -read, 1) < 0 || read == 0)
        stream->ok = false;
    return read;
}
}   // namespace ns_hkStdioStreamReader_peek

// @f4 0x141896db0
namespace ns_hkStdioStreamReader_seek {
struct FileHandle
{
    uint64_t unk00;
    uint64_t unk08;
    void* stream;
    uint8_t succeeded;
};

int* hkStdioStreamReader_seek(FileHandle* handle, int* result, int offset, int origin)
{
    if (fseek((FILE*)handle->stream, offset, origin) == 0) {
        handle->succeeded = 1;
        *result = 0;
    } else {
        *result = 1;
        handle->succeeded = 0;
    }
    return result;
}
}   // namespace ns_hkStdioStreamReader_seek

// @f4 0x141896e10
namespace ns_hkStdioStreamReader_tell {
struct StreamHolder
{
    uint64_t unk00;
    uint64_t unk08;
    FILE* file;
};

long hkStdioStreamReader_tell(StreamHolder* holder)
{
    return ftell(holder->file);
}
}   // namespace ns_hkStdioStreamReader_tell

// @f4 0x141896e20
namespace ns_hkSeekableStreamReader_operator_new {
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

void hkSeekableStreamReader_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkSeekableStreamReader_operator_new

// @f4 0x141896e50
namespace ns_hkStdioStreamReader_scalar_deleting_dtor {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

extern void hkStdioStreamReader_dtor(hkReferencedObject* self);

void* hkStdioStreamReader_scalar_deleting_dtor(hkReferencedObject* self, unsigned int flags)
{
    hkStdioStreamReader_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x20);
    }
    return self;
}
}   // namespace ns_hkStdioStreamReader_scalar_deleting_dtor
