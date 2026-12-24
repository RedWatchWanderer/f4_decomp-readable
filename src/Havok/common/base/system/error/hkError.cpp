// Functions of Havok/common/base/system/error/hkError in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x1416de030
namespace ns_hkError_messageError {
class Type;

class Type
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4(unsigned int, unsigned int, unsigned __int64, unsigned __int64, unsigned int);
};

extern Type* hkSingleton_hkError_s_instance;

void hkError_messageError(unsigned int auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned int auiArg3)
{
	Type* v0 = hkSingleton_hkError_s_instance;
	v0->V4(3, (unsigned int)auiArg0, auiArg1, auiArg2, (unsigned int)auiArg3);
}
}   // namespace ns_hkError_messageError

// @f4 0x1416de070
namespace ns_hkErrStream_ctor {
class hkClass;

// src: Havok 2014.1.0 SDK (Common/Base/Object/hkBaseObject.h)
class hkBaseObject {
public:
    virtual ~hkBaseObject();
    virtual void __first_virtual_table_function__();
};

// src: Havok 2014.1.0 SDK (Common/Base/Object/hkReferencedObject.h and .inl)
class hkReferencedObject : public hkBaseObject {
public:
    virtual const hkClass* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    void removeReference() const {
        if ((memSizeAndRefCount >> 16 & 0xFFFF) != 0) {
            uint32_t oldVal;
            uint32_t newVal;
            do {
                oldVal = memSizeAndRefCount;
                newVal = (oldVal & 0xFFFF0000) | (((oldVal & 0xFFFF) - 1) & 0xFFFF);
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(const_cast<uint32_t*>(&memSizeAndRefCount)), newVal, oldVal) != oldVal);
            if ((newVal & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    uint32_t memSizeAndRefCount;
};

// src: Havok 2014.1.0 SDK (Common/Base/System/Io/Writer/hkStreamWriter.h)
class hkStreamWriter : public hkReferencedObject {
};

// Stand-in for the error stream: a ref-counted object whose writer sits at offset 0x10.
// src: Havok 2014.1.0 SDK (Common/Base/System/Error/hkError.h, hkErrStream; Common/Base/System/Io/OStream/hkOStream.h, hkOstream)
struct hkErrStream {
    void* vtable;
    uint32_t memSizeAndRefCount;
    uint32_t field_0c;
    hkStreamWriter* writer;
};

extern char hkErrStream_vftable;

hkErrStream* hkOstream_ctor_hkStreamWriter(hkErrStream* stream, int flag);
// A boolean wrapped in a class so that its size is fixed.  src: Havok 2014.1.0 SDK
class hkBool {
public:
    hkBool(bool b) { m_bool = static_cast<char>(b); }

    char m_bool;
};

hkStreamWriter* hkBufferedStreamWriter_ctor(void* memory, void* buf, int bufSize, hkBool isString);

// Builds a writer in the buffer's tail over the rest of the buffer and installs it as the stream's writer.
hkErrStream* hkErrStream_ctor(hkErrStream* stream, void* buf, int bufSize)
{
    hkOstream_ctor_hkStreamWriter(stream, 0);
    stream->vtable = &hkErrStream_vftable;
    char* memory = static_cast<char*>(buf) - 0x30 + bufSize;
    hkStreamWriter* newWriter = memory ? hkBufferedStreamWriter_ctor(memory, buf, bufSize - 0x30, true) : 0;
    if (stream->writer && stream->writer != newWriter) {
        stream->writer->removeReference();
    }
    stream->writer = newWriter;
    return stream;
}
}   // namespace ns_hkErrStream_ctor

// @f4 0x1416de130
namespace ns_hkErrStream_dtor {
struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned __int64 u10;
};
extern void* hkErrStream_vftable[];
void hkOstream_dtor(Object* apThis);

void hkErrStream_dtor(Object* apThis)
{
	apThis->u10 = 0;
	apThis->pVtable = hkErrStream_vftable;
	hkOstream_dtor(apThis);
}
}   // namespace ns_hkErrStream_dtor

// @f4 0x1416de150
namespace ns_hkReferenceCountError {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned short m8;
    void hkReferenceCountError(void* apArg2);
};

extern unsigned char string_1415[];
extern unsigned char string_1416[];
extern unsigned char string_1417[];
extern unsigned char string_1418[];
extern unsigned char string_1419[];
extern unsigned char string_1420[];
extern unsigned char string_1421[];
extern unsigned char string_1422[];
extern unsigned char string_1423[];
extern unsigned char string_1424[];

int hkError_messageError(int, void*, const char*, int) throw();
void* hkErrStream_ctor(void*, void*, int);
void hkErrStream_dtor(void*);
void* hkOstream_operator_shl_void(void*, void*);
void* hkOstream_operator_shl_hkOStream_2(void*, void*);
void* hkOstream_operator_shl_int(void*, int);
template<class T> inline T QLoad(const T& v) { return v; }

void Object::hkReferenceCountError(void* apArg2)
{
    unsigned char tmp[512];
    Object& self = *this;
    unsigned char tmp2[32];
    hkErrStream_ctor(tmp2, tmp, 0x200);
    int32_t value2 = QLoad(self.m8);
    void* result2 = hkOstream_operator_shl_hkOStream_2(tmp2, string_1415);

    void* result3 = hkOstream_operator_shl_void(result2, this);
    void* result5 = hkOstream_operator_shl_int((hkOstream_operator_shl_hkOStream_2(result3, string_1416)), value2);
    void* result6 = hkOstream_operator_shl_hkOStream_2(result5, string_1417);
    void* result7 = hkOstream_operator_shl_hkOStream_2(result6, apArg2);
    void* __restrict result8 = hkOstream_operator_shl_hkOStream_2(result7, string_1418);
    void* result9 = hkOstream_operator_shl_hkOStream_2(result8, string_1419);
    void* result10 = hkOstream_operator_shl_hkOStream_2(result9, string_1420);
    void* result11 = hkOstream_operator_shl_hkOStream_2(result10, string_1421);
    void* result12 = hkOstream_operator_shl_hkOStream_2(result11, string_1422);
    hkOstream_operator_shl_hkOStream_2(result12, string_1423);
    int result14 = hkError_messageError(0x2c66f2d8, tmp, (const char *)(string_1424), 0x26);
    if (result14)
    {
        __debugbreak();
    }
    hkErrStream_dtor(tmp2);
}
}   // namespace ns_hkReferenceCountError

// @f4 0x1416de270
namespace ns_hkErrorMessage {
extern "C" void hkErrStream_ctor(void* self, void* buf, uint32_t size);
extern "C" void hkOstream_operator_shl_hkOStream_2(void* self, void* out);
extern "C" int hkError_messageError(uint32_t id, void* buf, const char* file, uint32_t line);
extern "C" void hkErrStream_dtor(void* self);

extern "C" const char string_1424[];

extern "C" void hkErrorMessage_hkError(void* self)
{
    uint8_t buf40[0x200];
    uint8_t buf20[0x20];
    hkErrStream_ctor(buf20, buf40, 0x200);
    hkOstream_operator_shl_hkOStream_2(buf20, self);
    if (hkError_messageError(0x2636fe25U, buf40, string_1424, 0x2d) != 0) {
        __debugbreak();
    }
    hkErrStream_dtor(buf20);
}
}   // namespace ns_hkErrorMessage

// @f4 0x1416de2f0
namespace ns_hkErrStream_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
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
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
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

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hkErrStream_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hkErrStream_operator_delete

// @f4 0x1416de340
namespace ns_hkErrStream_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkErrStream_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkErrStream_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkErrStream_scalar_deleting_dtor

// @f4 0x1416de3c0
namespace ns_hkRefPtr_hkStreamWriter_setAndDontIncrementRefCount {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

struct Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x1416de3c0
template <>
void hkRefPtr<Obj>::setAndDontIncrementRefCount(Obj* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkStreamWriter_setAndDontIncrementRefCount
