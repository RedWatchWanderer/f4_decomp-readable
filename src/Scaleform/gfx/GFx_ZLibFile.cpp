// Functions of Scaleform/gfx/GFx_ZLibFile in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <new>
#include <stdint.h>

// @f4 0x1423ffbc0
namespace ns_Scaleform_GFx_ZLibFile_ctor {
// rewrite: vol (insights L0646)

// src: PC_PDB_2019 0x1423ffbc0 (declaration types; members are read and written at byte offsets)

extern uint64_t Scaleform_Memory_pGlobalHeap;
extern uint8_t Scaleform_RefCountImplCore_vftable[];
extern uint8_t Scaleform_GFx_ZLibFile_vftable[];
uint8_t* Scaleform_GFx_ZLibFileImpl_ctor(uint8_t*, uint8_t*);

struct Vol_0_uint64_t
{
    uint64_t volatile f;
};

uint64_t Scaleform_GFx_ZLibFile_ctor(uint8_t* self, uint8_t* psourceFile)
{
    uint32_t h8;
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* v2;
    uint8_t* v3;
    uint8_t* v4;
    uint8_t* v5;
    uint8_t* v6;
    uint64_t t0;
    uint64_t r1;
    uint64_t t2;
    uint64_t t3;
    uint64_t r4;
    uint8_t* t5;
    uint8_t* r6;
    ((Vol_0_uint64_t*)(self))->f = (uint64_t)Scaleform_RefCountImplCore_vftable;
    *(uint32_t*)(self + 0x8) = 1;
    *(uint64_t*)(self + 0x10) = (uint64_t)0;
    *(uint64_t*)(self) = (uint64_t)Scaleform_GFx_ZLibFile_vftable;
    if (((uint64_t)psourceFile != (uint64_t)0)) {
        t0 = *(uint64_t*)(psourceFile);
        r1 = ((uint64_t (*)(uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t0 + 0x10))(psourceFile);
        if (((uint8_t)r1 != (uint8_t)0x0)) {
            t2 = Scaleform_Memory_pGlobalHeap;
            h8 = 2;
            t3 = *(uint64_t*)((uint8_t*)(uint8_t*)t2);
            r4 = ((uint64_t (*)(uint64_t, uint8_t*, uint32_t, uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t3 + 0x70))(t2, self, 0x2080, (uint8_t*)&h8);
            t5 = *(uint8_t**)((uint8_t*)(uint8_t*)t3 + 0x70);
            if ((r4 != (uint64_t)0)) {
                r6 = Scaleform_GFx_ZLibFileImpl_ctor((uint8_t*)r4, psourceFile);
                v0 = r6;
                v1 = r6;
            } else {
                v0 = 0;
                v1 = 0;
            }
            *(uint64_t*)(self + 0x10) = (uint64_t)v0;
            v2 = v0;
            v3 = v1;
        } else {
            v2 = 0;
            v3 = 0;
        }
        v4 = psourceFile;
        v5 = v2;
        v6 = v3;
    } else {
        v4 = 0;
        v5 = 0;
        v6 = Scaleform_GFx_ZLibFile_vftable;
    }
    return (uint64_t)self;
}
}   // namespace ns_Scaleform_GFx_ZLibFile_ctor

// @f4 0x1423ffc60
namespace ns_Scaleform_GFx_ZLibFileImpl_ctor {
// The zlib stream state (Windows x64 layout: uLong is 32 bits).  src: zlib 1.2.7 (z_stream)
struct z_stream {
    const uint8_t* next_in;
    uint32_t avail_in;
    uint32_t total_in;
    uint8_t* next_out;
    uint32_t avail_out;
    uint32_t total_out;
    const char* msg;
    void* state;
    void* (*zalloc)(void* opaque, uint32_t items, uint32_t size);
    void (*zfree)(void* opaque, void* address);
    void* opaque;
    int32_t data_type;
    uint32_t adler;
    uint32_t reserved;
};

int32_t inflateInit_2(z_stream* stream, const char* version, int32_t streamSize);

// The zlib version string the stream is checked against ("1.2.7").
extern const char str_1_2_7[];

void* Scaleform_GFx_ZLibAllocFunc(void* opaque, uint32_t items, uint32_t size);
void Scaleform_GFx_ZLibFreeFunc(void* opaque, void* address);

// The stream compressed data is read from.
class SourceStream {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual uint32_t GetSize();
};

void Scaleform_RefCountImpl_AddRef(SourceStream* source);
void Scaleform_RefCountImpl_Release(SourceStream* source);

// A counted pointer to a source stream.  src: modding community (BSTSmartPointer)
class SourcePointer {
public:
    SourcePointer() : object(0) {}
    SourcePointer& operator=(SourceStream* incoming) {
        if (incoming) {
            Scaleform_RefCountImpl_AddRef(incoming);
        }
        if (object) {
            Scaleform_RefCountImpl_Release(object);
        }
        object = incoming;
        return *this;
    }
    SourceStream* operator->() const { return object; }

    SourceStream* object;
};

// The part of the inflated output not handed out yet.
struct PendingRange {
    uint32_t offset;
    uint32_t size;
};

// Inflates data read from a source stream.  src: reasoned name (wraps zlib inflate)
struct InflateReader {
    InflateReader(SourceStream* source);

    SourcePointer source;
    z_stream stream;
    uint32_t sourceSize;
    uint32_t sourceRead;
    bool finished;
    uint32_t failed;
    uint32_t pending;
    PendingRange range;
};

// Takes source (holding a reference) and starts inflating it.
InflateReader::InflateReader(SourceStream* newSource) {
    source = newSource;
    sourceSize = newSource->GetSize();
    sourceRead = 0;
    finished = false;
    failed = 0;
    z_stream* zs = &stream;
    zs->zalloc = Scaleform_GFx_ZLibAllocFunc;
    zs->opaque = this;
    zs->next_in = 0;
    zs->avail_in = 0;
    zs->next_out = 0;
    zs->zfree = Scaleform_GFx_ZLibFreeFunc;
    zs->avail_out = 0;
    zs->data_type = 0;
    zs->adler = 0;
    zs->reserved = 0;
    if (inflateInit_2(zs, str_1_2_7, sizeof(z_stream)) != 0) {
        failed = 1;
    } else {
        range.offset = 0;
        range.size = 0;
        pending = 0;
    }
}
}   // namespace ns_Scaleform_GFx_ZLibFileImpl_ctor

// @f4 0x1423ffd30
namespace ns_Scaleform_GFx_ZLibFile_dtor {
extern "C" void inflateEnd_2(void* self);
extern "C" void Scaleform_RefCountImpl_Release(void* self);
extern "C" void Scaleform_RefCountImplCore_dtor(void* self);

struct Vtbl {
    uint8_t unk_field_1[32];
    int (__fastcall* getSize)(void*);
    uint8_t unk_field_2[72];
    void (__fastcall* setRange)(void*, uint32_t, void*);
};

struct Vtbl2 {
    uint8_t unk_field_3[96];
    void (__fastcall* release)(void*, void*);
};

struct Cls {
    void* vtbl;
    uint8_t unk08[8];
    void* owner;
};

extern "C" void* Scaleform_GFx_ZLibFile_vftable;
extern "C" void* Scaleform_Memory_pGlobalHeap;

extern "C" void Scaleform_GFx_ZLibFile_dtor(Cls* self)
{
    void* rdi = self->owner;
    self->vtbl = &Scaleform_GFx_ZLibFile_vftable;
    if (rdi != nullptr) {
        if (*reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rdi) + 0x10) > 0) {
            void** obj = *reinterpret_cast<void***>(rdi);
            Vtbl* vtbl = *reinterpret_cast<Vtbl**>(obj);
            int sz = vtbl->getSize(obj);
            uint32_t count = static_cast<uint32_t>(sz) - *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rdi) + 0x10);
            void** obj2 = *reinterpret_cast<void***>(rdi);
            Vtbl* vtbl2 = *reinterpret_cast<Vtbl**>(obj2);
            vtbl2->setRange(obj2, count, nullptr);
        }
        inflateEnd_2(reinterpret_cast<uint8_t*>(self->owner) + 8);
        rdi = self->owner;
        if (rdi != nullptr) {
            void* inner = *reinterpret_cast<void**>(rdi);
            if (inner != nullptr) {
                Scaleform_RefCountImpl_Release(inner);
            }
            void* mgr = Scaleform_Memory_pGlobalHeap;
            Vtbl2* vtbl3 = *reinterpret_cast<Vtbl2**>(mgr);
            vtbl3->release(mgr, rdi);
        }
    }
    Scaleform_RefCountImplCore_dtor(self);
}
}   // namespace ns_Scaleform_GFx_ZLibFile_dtor

// @f4 0x1423ffdd0
namespace ns_Scaleform_GFx_ZLibFile_scalar_deleting_dtor {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_ZLibFile_dtor(void* apThis);

void* Scaleform_GFx_ZLibFile_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_GFx_ZLibFile_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_ZLibFile_scalar_deleting_dtor

// @f4 0x1423ffe10
namespace ns_Scaleform_GFx_ZLibFileImpl_scalar_deleting_dtor {
extern "C" void Scaleform_RefCountImpl_Release(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct Cls {
    void* ptr;
};

extern "C" Cls* Scaleform_GFx_ZLibFileImpl_scalar_deleting_dtor(Cls* self, uint32_t flags)
{
    if (self->ptr != nullptr) {
        Scaleform_RefCountImpl_Release(self->ptr);
    }
    if (flags & 1) {
        void* obj = Scaleform_Memory_pGlobalHeap;
        void** vtbl = *reinterpret_cast<void***>(obj);
        reinterpret_cast<void(*)(void*, void*)>(vtbl[0xC])(obj, self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_ZLibFileImpl_scalar_deleting_dtor

// @f4 0x1423ffe50
namespace ns_Scaleform_GFx_ZLibFile_BytesAvailable {
struct Cls;

struct Vtbl {
    uint8_t unk00[0x70];
    int32_t (__fastcall* fn70)(Cls*, int32_t, int32_t);
};

struct Cls {
    Vtbl* vtable;
    uint8_t unk08[8];
    void* ptr10;
};

struct Sub {
    uint8_t unk00[0x6c];
    int32_t field6c;
    int32_t field70;
};

extern "C" int32_t Scaleform_GFx_ZLibFile_BytesAvailable(Cls* self)
{
    Sub* sub = static_cast<Sub*>(self->ptr10);
    if (sub == nullptr) {
        return 0;
    }
    if (sub->field6c != 0) {
        return 0;
    }
    int32_t saved = sub->field70;
    int32_t a = self->vtable->fn70(self, 0, 2);
    int32_t b = self->vtable->fn70(self, saved, 0);
    return a - saved;
}
}   // namespace ns_Scaleform_GFx_ZLibFile_BytesAvailable

// @f4 0x1423ffeb0
namespace ns_Scaleform_GFx_ZLibFile_ChangeSize {
// Always false (a trivial override).
bool Scaleform_GFx_ZLibFile_ChangeSize()
{
    return false;
}
}   // namespace ns_Scaleform_GFx_ZLibFile_ChangeSize

// @f4 0x1423ffec0
namespace ns_Scaleform_GFx_ZLibFile_Close {
extern "C" int inflateEnd_2(void* self);
extern "C" void Scaleform_RefCountImpl_Release(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct Cls {
    uint8_t unk00[0x10];
    void* unk10;
};

struct Inner {
    uint8_t unk00[0x10];
    uint32_t unk10;
};

extern "C" bool Scaleform_GFx_ZLibFile_Close(Cls* self)
{
    void* rdi = self->unk10;
    if (rdi == nullptr) {
        return false;
    }
    if (reinterpret_cast<Inner*>(rdi)->unk10 > 0) {
        void** vtbl = *reinterpret_cast<void***>(*reinterpret_cast<void**>(rdi));
        int eax = reinterpret_cast<int(*)(void*)>(vtbl[4])(*reinterpret_cast<void**>(rdi));
        void* obj = *reinterpret_cast<void**>(rdi);
        void** vtbl2 = *reinterpret_cast<void***>(obj);
        uint32_t edx = static_cast<uint32_t>(eax - reinterpret_cast<Inner*>(rdi)->unk10);
        reinterpret_cast<void(*)(void*, uint32_t, uint32_t)>(vtbl2[0xe])(obj, edx, 0);
    }
    int esi = inflateEnd_2(reinterpret_cast<uint8_t*>(self->unk10) + 8);
    void* obj2 = *reinterpret_cast<void**>(self->unk10);
    void** vtbl3 = *reinterpret_cast<void***>(obj2);
    reinterpret_cast<void(*)(void*)>(vtbl3[0x13])(obj2);
    void* rdi2 = self->unk10;
    if (rdi2 != nullptr) {
        void* inner = *reinterpret_cast<void**>(rdi2);
        if (inner != nullptr) {
            Scaleform_RefCountImpl_Release(inner);
        }
        void* mgr = Scaleform_Memory_pGlobalHeap;
        void** vtbl4 = *reinterpret_cast<void***>(mgr);
        reinterpret_cast<void(*)(void*, void*)>(vtbl4[0xc])(mgr, rdi2);
    }
    self->unk10 = nullptr;
    return esi == 0;
}
}   // namespace ns_Scaleform_GFx_ZLibFile_Close

// @f4 0x1423fff70
namespace ns_Scaleform_GFx_ZLibFile_CopyFromStream {
// Returns zero.
int Scaleform_GFx_ZLibFile_CopyFromStream() { return 0; }
}   // namespace ns_Scaleform_GFx_ZLibFile_CopyFromStream

// @f4 0x1423fff80
namespace ns_Scaleform_GFx_ZLibFile_Flush {
// Always true (a trivial override).
bool Scaleform_GFx_ZLibFile_Flush()
{
    return true;
}
}   // namespace ns_Scaleform_GFx_ZLibFile_Flush

// @f4 0x1423fff90
namespace ns_Scaleform_GFx_ZLibFile_GetErrorCode {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

int Scaleform_GFx_ZLibFile_GetErrorCode(Obj* self) { return self->m_value ? *(int*)(self->m_value + 0x6c) : 0; }
}   // namespace ns_Scaleform_GFx_ZLibFile_GetErrorCode

// @f4 0x1423fffa0
namespace ns_Scaleform_GFx_ZLibFile_GetFilePath {
class Scaleform_GFx_ZLibFile_GetFilePath_Object
{
public:
    virtual void  Unk00();
    virtual void* Get(); // 0x08
};

// Reasoned: Get of the object behind the handle at 0x10, or NULL.
struct Scaleform_GFx_ZLibFile_GetFilePath_Owner
{
    void* Scaleform_GFx_ZLibFile_GetFilePath();

    uint8_t                 unk00[0x10];
    Scaleform_GFx_ZLibFile_GetFilePath_Object** handle; // 0x10
};

void* Scaleform_GFx_ZLibFile_GetFilePath_Owner::Scaleform_GFx_ZLibFile_GetFilePath()
{
    if (handle)
        return (*handle)->Get();
    return NULL;
}
}   // namespace ns_Scaleform_GFx_ZLibFile_GetFilePath

// @f4 0x1423fffc0
namespace ns_Scaleform_GFx_ZLibFile_GetLength {
struct Cls;

struct Vtbl {
    uint8_t unk00[0x70];
    int (__fastcall* fn70)(Cls*, int, int);
};

struct Cls {
    Vtbl* vtable;
    uint8_t unk08[8];
    void* ptr10;
};

struct Sub {
    uint8_t unk00[0x6c];
    int f6c;
    int f70;
};

extern "C" int Scaleform_GFx_ZLibFile_GetLength(Cls* self)
{
    Sub* sub = static_cast<Sub*>(self->ptr10);
    if (sub == nullptr) {
        return 0;
    }
    if (sub->f6c != 0) {
        return 0;
    }
    int saved = sub->f70;
    int result = self->vtable->fn70(self, 0, 2);
    self->vtable->fn70(self, saved, 0);
    return result;
}
}   // namespace ns_Scaleform_GFx_ZLibFile_GetLength

// @f4 0x142400020
namespace ns_Scaleform_GFx_ZLibFileImpl_Inflate {
// Reading decompressed data: serve the part still available in the backtrack
// buffer first, then pull the rest from the zlib stream and update the circular
// backtrack window with what was just produced.

namespace Scaleform {
namespace GFx {

typedef unsigned char UByte;

class ZLibFileImpl
{
public:
    enum ZLibConstants
    {
        ZLib_BuffSize      = 4096,
        ZLib_BacktrackSize = 4096
    };

    int Inflate(void* dst, int bytes);
    int InflateFromStream(void* dst, int bytes);

private:
    void* pIn;
    unsigned char ZStream[0x58];
    int   InitialStreamPos;
    int   LogicalStreamPos;
    bool  AtEofFlag;
    int   ErrorCode;
    int   UserPos;
    int   BacktrackTail;
    int   BacktrackSize;
    UByte BacktrackBuffer[ZLib_BacktrackSize];
    UByte DataBuffer[ZLib_BuffSize];
};

// src: PC_PDB_2019 0x142400020
int ZLibFileImpl::Inflate(void* dst, int bytes)
{
    int bytesOutput = 0;

    // Check the backtrack part of the stream and read/copy it.
    if (UserPos < LogicalStreamPos)
    {
        int backtrackDataPos = LogicalStreamPos - UserPos;
        int backtrackData    = (backtrackDataPos > bytes) ? bytes : backtrackDataPos;
        int backtrackDataSave= backtrackData;

        if (backtrackDataPos > BacktrackTail)
        {
            // Wrap-around can only happen once we have full buffer.
            int copyOffset = BacktrackSize - (backtrackDataPos - BacktrackTail);
            int copySize   = BacktrackSize - copyOffset;
            if (copySize > backtrackData)
                copySize = backtrackData;

            memcpy(dst, BacktrackBuffer + copyOffset, copySize);
            backtrackData -= copySize;
            backtrackDataPos -= copySize;
            dst = ((UByte*)dst) + copySize;
        }

        // The rest of the data comes from the first part before the start.
        if (backtrackData > 0)
        {
            memcpy(dst, BacktrackBuffer + (BacktrackTail - backtrackDataPos), backtrackData);
            dst = ((UByte*)dst) + backtrackData;
        }

        bytes       -= backtrackDataSave;
        bytesOutput += backtrackDataSave;
        UserPos     += backtrackDataSave;
    }

    // Read the data from ZLib.
    if (bytes > 0)
    {
        int bytesRead = InflateFromStream(dst, bytes);

        // If the request would not fit in its entirety in backtrack
        // buffer, remember its last chunk.
        if (bytesRead >= ZLib_BacktrackSize)
        {
            BacktrackTail = ZLib_BacktrackSize;
            BacktrackSize = ZLib_BacktrackSize;
            memcpy(BacktrackBuffer, ((UByte*)dst) + (bytesRead - BacktrackSize), BacktrackSize);
        }
        else if (bytesRead > 0)
        {
            UByte* psrc = (UByte*)dst;

            // Read the piece into the tail of the buffer.
            int tailSpace = ZLib_BacktrackSize - BacktrackTail;
            int copySize  = (tailSpace < bytesRead) ? tailSpace : bytesRead;

            if (copySize > 0)
            {
                memcpy(BacktrackBuffer + BacktrackTail, psrc, copySize);
                psrc += copySize;
                BacktrackTail += copySize;
            }

            // If there is more data, do wrap-around to the beginning of the buffer.
            if (bytesRead > copySize)
            {
                BacktrackTail = bytesRead - copySize;
                memcpy(BacktrackBuffer, psrc, BacktrackTail);
            }

            // Once maximum backtrack size is reached, it doesn't change.
            if (BacktrackSize < ZLib_BacktrackSize)
            {
                BacktrackSize += bytesRead;
                if (BacktrackSize > ZLib_BacktrackSize)
                    BacktrackSize = ZLib_BacktrackSize;
            }
        }

        UserPos = LogicalStreamPos;
        bytesOutput += bytesRead;
    }

    return bytesOutput;
}

}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_ZLibFileImpl_Inflate

// @f4 0x142400230
namespace ns_Scaleform_GFx_ZLibFileImpl_InflateFromStream {
// src: reasoned name unknown; kept as the placeholder.
// Reads up to `size` decompressed bytes from a zlib-compressed stream, refilling the input buffer as needed.

struct ZStream
{
    const uint8_t* next_in;
    uint32_t avail_in;
    uint32_t total_in;
    uint8_t* next_out;
    uint32_t avail_out;
};

int inflate(ZStream* stream, int flush);

class Source
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual int Read(uint8_t* buffer, uint32_t size);
};

struct Reader
{
    Source* source;
    ZStream stream;
    uint8_t unk28[0x64 - 0x28];
    uint32_t totalOut;
    uint8_t atEnd;
    uint8_t unk69[3];
    uint32_t failed;
    uint8_t unk70[0x107c - 0x70];
    uint8_t input[0x1000];

    uint32_t Scaleform_GFx_ZLibFileImpl_InflateFromStream(uint8_t* buffer, uint32_t size);
};

uint32_t Reader::Scaleform_GFx_ZLibFileImpl_InflateFromStream(uint8_t* buffer, uint32_t size)
{
    if (failed)
        return 0;
    stream.next_out = buffer;
    stream.avail_out = size;
    do
    {
        if (stream.avail_in == 0)
        {
            int read = source->Read(input, 0x1000);
            if (read == 0)
                break;
            stream.next_in = input;
            stream.avail_in = read;
        }
        int result = inflate(&stream, 2);
        if (result == 1)
        {
            atEnd = 1;
            break;
        }
        if (result != 0)
        {
            failed = 1;
            break;
        }
    } while (stream.avail_out != 0);
    size -= stream.avail_out;
    totalOut += size;
    return size;
}
}   // namespace ns_Scaleform_GFx_ZLibFileImpl_InflateFromStream

// @f4 0x1424002d0
namespace ns_Scaleform_GFx_ZLibFile_IsValid {
struct Object
{
    bool Scaleform_GFx_ZLibFile_IsValid() const;

    uint8_t unk00[0x10];
    void* value; // 0x10
};

// Compares the field with zero.
bool Object::Scaleform_GFx_ZLibFile_IsValid() const
{
    return value != NULL;
}
}   // namespace ns_Scaleform_GFx_ZLibFile_IsValid

// @f4 0x1424002e0
namespace ns_Scaleform_GFx_ZLibFile_IsWritable {
// Always false (a trivial override).
bool Scaleform_GFx_ZLibFile_IsWritable()
{
    return false;
}
}   // namespace ns_Scaleform_GFx_ZLibFile_IsWritable

// @f4 0x1424002f0
namespace ns_Scaleform_GFx_ZLibFile_LGetLength {
// Scaleform_GFx_ZLibFile_LGetLength: returns the object's 32-bit value from virtual slot 6, widened to 64 bits.
// src: reasoned (name unknown)

class Object {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual int32_t Unk06();  // 30

    int64_t Scaleform_GFx_ZLibFile_LGetLength();
};

int64_t Object::Scaleform_GFx_ZLibFile_LGetLength()
{
    return Unk06();
}
}   // namespace ns_Scaleform_GFx_ZLibFile_LGetLength

// @f4 0x142400310
namespace ns_Scaleform_GFx_ZLibFile_LSeek {
// Reasoned: virtual 0x70 widened to 64 bits.
class Scaleform_GFx_ZLibFile_LSeek_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();    virtual int32_t GetValue();

    int64_t Scaleform_GFx_ZLibFile_LSeek();
};

int64_t Scaleform_GFx_ZLibFile_LSeek_Object::Scaleform_GFx_ZLibFile_LSeek()
{
    return GetValue();
}
}   // namespace ns_Scaleform_GFx_ZLibFile_LSeek

// @f4 0x142400330
namespace ns_Scaleform_GFx_ZLibFile_LTell {
// Reasoned: virtual 0x20 widened to 64 bits.
class Scaleform_GFx_ZLibFile_LTell_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();    virtual int32_t GetValue();

    int64_t Scaleform_GFx_ZLibFile_LTell();
};

int64_t Scaleform_GFx_ZLibFile_LTell_Object::Scaleform_GFx_ZLibFile_LTell()
{
    return GetValue();
}
}   // namespace ns_Scaleform_GFx_ZLibFile_LTell

// @f4 0x142400350
namespace ns_Scaleform_GFx_ZLibFile_Read {
struct Scaleform_GFx_ZLibFile_Read_Object;
int32_t Scaleform_GFx_ZLibFileImpl_Inflate(Scaleform_GFx_ZLibFile_Read_Object* object);

// Reasoned: Scaleform_GFx_ZLibFileImpl_Inflate of the object at 0x10, or -1.
struct Scaleform_GFx_ZLibFile_Read_Owner
{
    int32_t Scaleform_GFx_ZLibFile_Read() const;

    uint8_t               unk00[0x10];
    Scaleform_GFx_ZLibFile_Read_Object* object; // 0x10
};

int32_t Scaleform_GFx_ZLibFile_Read_Owner::Scaleform_GFx_ZLibFile_Read() const
{
    if (!object)
        return -1;
    return Scaleform_GFx_ZLibFileImpl_Inflate(object);
}
}   // namespace ns_Scaleform_GFx_ZLibFile_Read

// @f4 0x142400370
namespace ns_Scaleform_GFx_ZLibFileImpl_Reset {
uint64_t inflateReset_2(uint64_t);
class DispatchInterface_59 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual uint64_t Invoke(uint32_t, uint32_t) = 0;
};

uint64_t Scaleform_GFx_ZLibFileImpl_Reset(uint64_t self)
{
    *reinterpret_cast<uint32_t*>((self + 8) + 0x64) = 0;
    *reinterpret_cast<uint8_t*>((self + 8) + 0x60) = static_cast<uint8_t>(0);
    const uint64_t callResult1 = inflateReset_2((self + 8));
    if (!(static_cast<uint32_t>(callResult1) == 0)) {
        *reinterpret_cast<uint32_t*>(self + 0x6c) = 1;
        return callResult1;
    }
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(self);
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(self + 0x60);
    *reinterpret_cast<uint64_t*>(self + 0x8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(self + 0x10) = 0;
    *reinterpret_cast<uint64_t*>(self + 0x18) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(self + 0x20) = 0;
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface_59*>(value4)->Invoke(value5, 0);
    *reinterpret_cast<uint32_t*>(self + 0x64) = 0;
    *reinterpret_cast<uint64_t*>(self + 0x74) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(self + 0x70) = 0;
    return callResult2;
}
}   // namespace ns_Scaleform_GFx_ZLibFileImpl_Reset

// @f4 0x1424003f0
namespace ns_Scaleform_GFx_ZLibFileImpl_RewindUnusedBytes {
struct Scaleform_GFx_ZLibFileImpl_RewindUnusedBytes_Struct {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
};

extern "C" void Scaleform_GFx_ZLibFileImpl_RewindUnusedBytes(Scaleform_GFx_ZLibFileImpl_RewindUnusedBytes_Struct* self)
{
    if (self->unk10 > 0) {
        void* obj = self->unk00;
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef uint32_t (*Func20)(void*);
        uint32_t result = reinterpret_cast<Func20>(vtable[4])(obj);
        void* obj2 = self->unk00;
        void** vtable2 = *reinterpret_cast<void***>(obj2);
        uint32_t arg = result - self->unk10;
        typedef void (*Func70)(void*, uint32_t, uint32_t);
        reinterpret_cast<Func70>(vtable2[14])(obj2, arg, 0);
    }
}
}   // namespace ns_Scaleform_GFx_ZLibFileImpl_RewindUnusedBytes

// @f4 0x142400430
namespace ns_Scaleform_GFx_ZLibFile_Seek {
struct Inner {
    uint8_t unk00[0x6c];
    int32_t flag6c;
    int32_t value70;
};

struct Object {
    void* unk00;
    void* unk08;
    Inner* inner;
};

extern "C" void Scaleform_GFx_ZLibFileImpl_SetPosition(Inner* inner, int32_t value);

int32_t Scaleform_GFx_ZLibFile_Seek(Object* object, int32_t value, uint32_t mode)
{
    Inner* inner = object->inner;
    if (inner == 0)
        return -1;
    if (inner->flag6c != 0)
        return inner->value70;

    switch (mode) {
    case 2:
        Scaleform_GFx_ZLibFileImpl_SetPosition(inner, 0x7fffffff);
        if (value == 0)
            break;
        inner = object->inner;
    case 1:
        value += inner->value70;
    case 0:
        Scaleform_GFx_ZLibFileImpl_SetPosition(inner, value);
        break;
    }
    return object->inner->value70;
}
}   // namespace ns_Scaleform_GFx_ZLibFile_Seek

// @f4 0x142400560
namespace ns_Scaleform_GFx_ZLibFile_SkipBytes {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14(unsigned __int64, unsigned int);
};

void Scaleform_GFx_ZLibFile_SkipBytes(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->V14(auiArg1, 1);
}
}   // namespace ns_Scaleform_GFx_ZLibFile_SkipBytes

// @f4 0x142400570
namespace ns_Scaleform_GFx_ZLibFile_Tell {
struct Target
{
    char pad00[0x70];
    int value;                  // 0x70
};

struct Holder
{
    char pad00[0x10];
    Target* target;   // 0x10

    int Scaleform_GFx_ZLibFile_Tell();
};

int Holder::Scaleform_GFx_ZLibFile_Tell()
{
    if (!target)
        return -1;
    return target->value;
}
}   // namespace ns_Scaleform_GFx_ZLibFile_Tell

// @f4 0x142400590
namespace ns_Scaleform_GFx_ZLibFile_Write {
// Returns zero.
int Scaleform_GFx_ZLibFile_Write() { return 0; }
}   // namespace ns_Scaleform_GFx_ZLibFile_Write

// @f4 0x1424005a0
namespace ns_Scaleform_GFx_ZLibAllocFunc {
struct Dispatcher {
    virtual void slot00() {}
    virtual void slot01() {}
    virtual void slot02() {}
    virtual void slot03() {}
    virtual void slot04() {}
    virtual void slot05() {}
    virtual void slot06() {}
    virtual void slot07() {}
    virtual void slot08() {}
    virtual void slot09() {}
    virtual void slot10() {}
    virtual void slot11() {}
    virtual void slot12() {}
    virtual void slot13() {}
    virtual void dispatch(void* target, int factor, int count) {}
};

extern Dispatcher* Scaleform_Memory_pGlobalHeap;

void Scaleform_GFx_ZLibAllocFunc(void* target, int factor, int count)
{
    Scaleform_Memory_pGlobalHeap->dispatch(target, count * factor, 0);
}
}   // namespace ns_Scaleform_GFx_ZLibAllocFunc

// @f4 0x1424005c0
namespace ns_Scaleform_GFx_ZLibFreeFunc {
class Type;

class Type
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
};

extern Type* Scaleform_Memory_pGlobalHeap;

void Scaleform_GFx_ZLibFreeFunc()
{
	Scaleform_Memory_pGlobalHeap->V12();
}
}   // namespace ns_Scaleform_GFx_ZLibFreeFunc

// @f4 0x1424005d0
namespace ns_Scaleform_GFx_ZLibFile_ZLib_InitStream {
extern "C" void Scaleform_GFx_ZLibAllocFunc();
extern "C" void Scaleform_GFx_ZLibFreeFunc();
extern "C" void inflateInit_2(void* self, const char* version, uint32_t size);

struct Scaleform_GFx_ZLibFile_ZLib_InitStream_Struct {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint32_t unk50;
    uint32_t unk54;
};

extern "C" void Scaleform_GFx_ZLibFile_ZLib_InitStream(Scaleform_GFx_ZLibFile_ZLib_InitStream_Struct* self, uint64_t pallocowner, uint64_t pbuffer, uint32_t bufferSize)
{
    self->unk40 = pallocowner;
    self->unk10 = pbuffer;
    self->unk30 = reinterpret_cast<uint64_t>(&Scaleform_GFx_ZLibAllocFunc);
    self->unk38 = reinterpret_cast<uint64_t>(&Scaleform_GFx_ZLibFreeFunc);
    self->unk18 = bufferSize;
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk48 = 0;
    self->unk50 = 0;
    inflateInit_2(self, "1.2.7", 0x58);
}
}   // namespace ns_Scaleform_GFx_ZLibFile_ZLib_InitStream
