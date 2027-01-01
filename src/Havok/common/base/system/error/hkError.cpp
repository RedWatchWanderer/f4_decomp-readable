// Functions of Havok/common/base/system/error/hkError in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <locale.h>
#include "shared/hkObj.h"
#include "havok_base.h"
#include "types/hkClass.h"

// @f4 0x1416ddf70  Havok/common/base/system/error/hkError.cpp:49
namespace ns_hkError_messageReport {
class hkError;

class hkError
{

public:
	virtual void V0();
	virtual void V1();
	virtual void getClassType();
	virtual void deleteThisReferencedObject();
	virtual void message(unsigned int, unsigned int, unsigned __int64, unsigned __int64, unsigned int);
};

extern hkError* hkSingleton_hkError_s_instance;

void hkError_messageReport(int id, unsigned __int64 description, unsigned __int64 file, int line)
{
	hkError* v0 = hkSingleton_hkError_s_instance;
	v0->message(0, (unsigned int)id, description, file, (unsigned int)line);
}
}   // namespace ns_hkError_messageReport

// @f4 0x1416ddfb0  Havok/common/base/system/error/hkError.cpp:54
namespace ns_hkError_messageWarning {
class hkError;

class hkError
{

public:
	virtual void V0();
	virtual void V1();
	virtual void getClassType();
	virtual void deleteThisReferencedObject();
	virtual void message(unsigned int, unsigned int, unsigned __int64, unsigned __int64, unsigned int);
};

extern hkError* hkSingleton_hkError_s_instance;

void hkError_messageWarning(int id, unsigned __int64 description, unsigned __int64 file, int line)
{
	hkError* v0 = hkSingleton_hkError_s_instance;
	v0->message(1, (unsigned int)id, description, file, (unsigned int)line);
}
}   // namespace ns_hkError_messageWarning

// @f4 0x1416ddff0  Havok/common/base/system/error/hkError.cpp:59
namespace ns_hkError_messageAssert {
// Minimal stand-in for the global object's vtable. The dispatch method lives at
// vtable offset 0x20 (fifth slot).  src: hkError_messageAssert (virtual call layout)
struct Vtbl {
    void* slot0;
    void* slot1;
    void* slot2;
    void* slot3;
    void (*dispatch)(void* self, int, int, int64_t, void*, int);
};

struct Obj {
    Vtbl* vtbl;
};

extern Obj* hkSingleton_hkError_s_instance;

void hkError_messageAssert(int id, int64_t description, void* file, int line) // src: hkError_messageAssert
{
    Obj* obj = hkSingleton_hkError_s_instance;
    obj->vtbl->dispatch(obj, 2, id, description, file, line);
}
}   // namespace ns_hkError_messageAssert

// @f4 0x1416de030  Havok/common/base/system/error/hkError.cpp:64
namespace ns_hkError_messageError {
class hkError;

class hkError
{

public:
	virtual void V0();
	virtual void V1();
	virtual void getClassType();
	virtual void deleteThisReferencedObject();
	virtual void message(unsigned int, unsigned int, unsigned __int64, unsigned __int64, unsigned int);
};

extern hkError* hkSingleton_hkError_s_instance;

void hkError_messageError(int id, unsigned __int64 description, unsigned __int64 file, int line)
{
	hkError* v0 = hkSingleton_hkError_s_instance;
	v0->message(3, (unsigned int)id, description, file, (unsigned int)line);
}
}   // namespace ns_hkError_messageError

// @f4 0x1416de070  Havok/common/base/system/error/hkError.cpp:15
namespace ns_hkErrStream_ctor {




// Stand-in for the error stream: a ref-counted object whose writer sits at offset 0x10.
// src: Havok 2014.1.0 SDK (Common/Base/System/Error/hkError.h, hkErrStream; Common/Base/System/Io/OStream/hkOStream.h, hkOstream)
struct hkErrStream {
    void* vtable;
    uint32_t m_memSizeAndRefCount;
    uint32_t field_0c;
    hkStreamWriter* m_writer;
};

extern char hkErrStream_vftable;

hkErrStream* hkOstream_ctor_hkStreamWriter(hkErrStream* stream, int flag);

hkStreamWriter* hkBufferedStreamWriter_ctor(void* memory, void* buf, int bufSize, hkBool isString);

// Builds a writer in the buffer's tail over the rest of the buffer and installs it as the stream's writer.
hkErrStream* hkErrStream_ctor(hkErrStream* stream, void* buf, int bufSize)
{
    hkOstream_ctor_hkStreamWriter(stream, 0);
    stream->vtable = &hkErrStream_vftable;
    char* memory = static_cast<char*>(buf) - 0x30 + bufSize;
    hkStreamWriter* newWriter = memory ? hkBufferedStreamWriter_ctor(memory, buf, bufSize - 0x30, true) : 0;
    if (stream->m_writer && stream->m_writer != newWriter) {
        stream->m_writer->removeReference();
    }
    stream->m_writer = newWriter;
    return stream;
}
}   // namespace ns_hkErrStream_ctor

// @f4 0x1416de130  Havok/common/base/system/error/hkError.cpp:23
namespace ns_hkErrStream_dtor {
struct hkErrStream
{
	void** pVtable;
	char pad08[0x8];
	unsigned __int64 m_writer;
};
extern void* hkErrStream_vftable[];
void hkOstream_dtor(hkErrStream* apThis);

void hkErrStream_dtor(hkErrStream* apThis)
{
	apThis->m_writer = 0;
	apThis->pVtable = hkErrStream_vftable;
	hkOstream_dtor(apThis);
}
}   // namespace ns_hkErrStream_dtor

// @f4 0x1416de150  Havok/common/base/system/error/hkError.cpp:30
namespace ns_hkReferenceCountError {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned short m_memSizeAndRefCount;
    void hkReferenceCountError(void* apArg2);
};


int hkError_messageError(int, void*, const char*, int) throw();
void* hkErrStream_ctor(void*, void*, int);
void hkErrStream_dtor(void*);
void* hkOstream_operator_shl(void*, void*);
void* hkOstream_operator_shl_char_2(void*, void*);
void* hkOstream_operator_shl_int(void*, int);
template<class T> inline T QLoad(const T& v) { return v; }

void Object::hkReferenceCountError(void* why)
{
    unsigned char assertBuf[512];
    Object& self = *this;
    unsigned char ostr[32];
    hkErrStream_ctor(ostr, assertBuf, 0x200);
    int32_t value2 = QLoad(self.m_memSizeAndRefCount);
    void* result2 = hkOstream_operator_shl_char_2(ostr, "Reference count error on object ");

    void* result3 = hkOstream_operator_shl(result2, this);
    void* result5 = hkOstream_operator_shl_int((hkOstream_operator_shl_char_2(result3, " with ref count of ")), value2);
    void* result6 = hkOstream_operator_shl_char_2(result5, " in ");
    void* result7 = hkOstream_operator_shl_char_2(result6, why);
    void* __restrict result8 = hkOstream_operator_shl_char_2(result7, ".\n");
    void* result9 = hkOstream_operator_shl_char_2(result8, " * Are you calling delete instead of removeReference?\n");
    void* result10 = hkOstream_operator_shl_char_2(result9, " * Have you called removeReference too many times?\n");
    void* result11 = hkOstream_operator_shl_char_2(result10, " * In a multithreaded environment, what is the hkReferencedObject lock mode you use (see setLockMode())?\n");
    void* result12 = hkOstream_operator_shl_char_2(result11, " * Is this a valid object?\n");
    hkOstream_operator_shl_char_2(result12, " * Do you have more than 32768 references? (unlikely)\n");
    int result14 = hkError_messageError(0x2c66f2d8, assertBuf, (const char *)("System\\Error\\hkError.cpp"), 0x26);
    if (result14)
    {
        __debugbreak();
    }
    hkErrStream_dtor(ostr);
}
}   // namespace ns_hkReferenceCountError

// @f4 0x1416de270  Havok/common/base/system/error/hkError.cpp:44
namespace ns_hkErrorMessage {
extern "C" void hkErrStream_ctor(void* self, void* buf, uint32_t size);
extern "C" void hkOstream_operator_shl_char_2(void* self, void* out);
extern "C" int hkError_messageError(uint32_t id, void* buf, const char* file, uint32_t line);
extern "C" void hkErrStream_dtor(void* self);


extern "C" void hkErrorMessage(void* c)
{
    uint8_t assertBuf[0x200];
    uint8_t ostr[0x20];
    hkErrStream_ctor(ostr, assertBuf, 0x200);
    hkOstream_operator_shl_char_2(ostr, c);
    if (hkError_messageError(0x2636fe25U, assertBuf, "System\\Error\\hkError.cpp", 0x2d) != 0) {
        __debugbreak();
    }
    hkErrStream_dtor(ostr);
}
}   // namespace ns_hkErrorMessage

// @f4 0x1416de2f0  Havok/common/base/system/error/hkError.h:103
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




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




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

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void blockFree(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkErrStream_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->blockFree(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkErrStream_scalar_deleting_dtor

// @f4 0x1416de3c0  Havok/common/base/types/hkrefptr.inl:139
namespace ns_hkRefPtr_hkStreamWriter_setAndDontIncrementRefCount {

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

// @f4 0x142ae0c40  Havok/common/base/system/error/hkError.cpp:11
extern "C" {
    extern void* hkSingletonInitList_2;
    extern void* hkSingletonRegisterhkError_m_next;
    extern float hkSingletonRegisterhkError;
}

void init_hkSingletonRegisterhkError() {
    void* temp = hkSingletonInitList_2;
    hkSingletonRegisterhkError_m_next = temp;
    hkSingletonInitList_2 = (void*)&hkSingletonRegisterhkError;
}
