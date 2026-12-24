// Functions of Scaleform/kernel/SF_SysFile in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <atomic>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <xmmintrin.h>

// @f4 0x14235a2a0
namespace f4m_14235a2a0 {
// src: expat 2.1.0 xmlparse.c (the version string "expat_2.1.0" is in the executable)

struct BLOCK;
struct ENCODING;
struct XML_Memory_Handling_Suite;

struct STRING_POOL {
  BLOCK *blocks;
  BLOCK *freeBlocks;
  const char *end;
  char *ptr;
  char *start;
  const XML_Memory_Handling_Suite *mem;
};

enum XML_Error {
  XML_ERROR_NONE = 0,
  XML_ERROR_NO_MEMORY = 1
};

unsigned int appendAttributeValue(void *parser, const ENCODING *enc, unsigned char isCdata, const char *ptr, const char *end, STRING_POOL *pool);
unsigned char poolGrow(STRING_POOL *pool);

int storeAttributeValue(void *parser, const ENCODING *enc, unsigned char isCdata, const char *ptr, const char *end, STRING_POOL *pool)
{
  XML_Error result = (XML_Error)appendAttributeValue(parser, enc, isCdata, ptr, end, pool);
  if (result)
    return result;
  if (!isCdata && pool->ptr - pool->start != 0 && pool->ptr[-1] == 0x20)
    --pool->ptr;
  if (pool->ptr == pool->end && !poolGrow(pool))
    return XML_ERROR_NO_MEMORY;
  *pool->ptr++ = 0;
  return XML_ERROR_NONE;
}
}   // namespace f4m_14235a2a0

// @f4 0x14235e7f0
namespace ns_Scaleform_SysFile_ctor_String {
extern "C" {
    extern void* Scaleform_RefCountImplCore_vftable;
    extern float Scaleform_SysFile_vftable;
    extern void Scaleform_SysFile_Open(void* a);
}

struct RefCountImplCore_Scaleform {
    void* vtable;
    uint32_t unk08;
    uint32_t unk0c;
    void* unk10;
};

extern "C" RefCountImplCore_Scaleform* Scaleform_SysFile_ctor_String(RefCountImplCore_Scaleform* self)
{
    self->vtable = &Scaleform_RefCountImplCore_vftable;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->unk08 = 1;
    self->unk10 = nullptr;
    void* v = (void*)&Scaleform_SysFile_vftable;
    self->vtable = v;
    Scaleform_SysFile_Open(self);
    return self;
}
}   // namespace ns_Scaleform_SysFile_ctor_String

// @f4 0x14235e8f0
namespace ns_Scaleform_DelegatedFile_scalar_deleting_dtor {
extern "C" void Scaleform_RefCountImpl_Release(void* self);
extern "C" void Scaleform_RefCountImplCore_dtor(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct Scaleform_DelegatedFile_scalar_deleting_dtor_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

extern "C" Scaleform_DelegatedFile_scalar_deleting_dtor_Struct* Scaleform_DelegatedFile_scalar_deleting_dtor(Scaleform_DelegatedFile_scalar_deleting_dtor_Struct* self, uint32_t flags)
{
    void* ptr = self->unk10;
    if (ptr != nullptr) {
        Scaleform_RefCountImpl_Release(ptr);
    }
    Scaleform_RefCountImplCore_dtor(self);
    if ((flags & 1) != 0) {
        void** mgr = *reinterpret_cast<void***>(&Scaleform_Memory_pGlobalHeap);
        void** vtable = *reinterpret_cast<void***>(mgr);
        typedef void (*FreeFunc)(void*, void*);
        FreeFunc func = reinterpret_cast<FreeFunc>(vtable[0xc]);
        func(mgr, self);
    }
    return self;
}
}   // namespace ns_Scaleform_DelegatedFile_scalar_deleting_dtor

// @f4 0x14235e940
namespace ns_Scaleform_SysFile_scalar_deleting_dtor {
extern "C" void Scaleform_RefCountImpl_Release(void* self);
extern "C" void Scaleform_RefCountImplCore_dtor(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct Scaleform_DelegatedFile_scalar_deleting_dtor_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

extern "C" Scaleform_DelegatedFile_scalar_deleting_dtor_Struct* Scaleform_SysFile_scalar_deleting_dtor(Scaleform_DelegatedFile_scalar_deleting_dtor_Struct* self, uint32_t flags)
{
    void* ptr = self->unk10;
    if (ptr != nullptr) {
        Scaleform_RefCountImpl_Release(ptr);
    }
    Scaleform_RefCountImplCore_dtor(self);
    if ((flags & 1) != 0) {
        void** mgr = *reinterpret_cast<void***>(&Scaleform_Memory_pGlobalHeap);
        void** vtable = *reinterpret_cast<void***>(mgr);
        typedef void (*FreeFunc)(void*, void*);
        FreeFunc func = reinterpret_cast<FreeFunc>(vtable[0xc]);
        func(mgr, self);
    }
    return self;
}
}   // namespace ns_Scaleform_SysFile_scalar_deleting_dtor

// @f4 0x14235e990
namespace ns_Scaleform_UnopenedFile_scalar_deleting_dtor {
extern "C" void Scaleform_RefCountImplCore_dtor(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;
extern "C" void* Scaleform_UnopenedFile_vftable;

struct Cls {
    void* vtable;
};

extern "C" Cls* Scaleform_UnopenedFile_scalar_deleting_dtor(Cls* self, uint32_t flags)
{
    self->vtable = &Scaleform_UnopenedFile_vftable;
    Scaleform_RefCountImplCore_dtor(self);
    if (flags & 1) {
        void* mgr = Scaleform_Memory_pGlobalHeap;
        void** vt = *reinterpret_cast<void***>(mgr);
        typedef void (*FreeFn)(void*, void*);
        FreeFn fn = reinterpret_cast<FreeFn>(vt[0x60 / 8]);
        fn(mgr, self);
    }
    return self;
}
}   // namespace ns_Scaleform_UnopenedFile_scalar_deleting_dtor

// @f4 0x14235e9e0
namespace ns_Scaleform_DelegatedFile_BytesAvailable {
// Scaleform_DelegatedFile_BytesAvailable: calls virtual function 12 of the object held at +0x10.
// src: reasoned (name unknown)
class Inner {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();  // 60
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner* inner;  // 10

    void Scaleform_DelegatedFile_BytesAvailable();
};

void Object::Scaleform_DelegatedFile_BytesAvailable()
{
    inner->Unk0C();
}
}   // namespace ns_Scaleform_DelegatedFile_BytesAvailable

// @f4 0x14235e9f0
namespace ns_Scaleform_UnopenedFile_BytesAvailable {
// Returns zero.
int Scaleform_UnopenedFile_BytesAvailable() { return 0; }
}   // namespace ns_Scaleform_UnopenedFile_BytesAvailable

// @f4 0x14235ea00
namespace ns_Scaleform_DelegatedFile_ChangeSize {
struct Base {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void a7();
    virtual void a8();
    virtual void a9();
    virtual void a10();
    virtual void a11();
    virtual void a12();
    virtual void a13();
    virtual void a14();
    virtual void a15();
    virtual void a16();
    virtual void target();
};
struct Obj {
    char m_pad[0x10];
    Base* m_obj;
};

void Scaleform_DelegatedFile_ChangeSize(Obj* self) { self->m_obj->target(); }
}   // namespace ns_Scaleform_DelegatedFile_ChangeSize

// @f4 0x14235ea10
namespace ns_Scaleform_UnopenedFile_ChangeSize {
// Always false (a trivial override).
bool Scaleform_UnopenedFile_ChangeSize()
{
    return false;
}
}   // namespace ns_Scaleform_UnopenedFile_ChangeSize

// @f4 0x14235ea20
namespace ns_Scaleform_DelegatedFile_Close {
// The object reached through the field at 0x10 is polymorphic; the call is made
// through vtable slot 0x98 (index 19).
struct ForwardTarget {
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void slot03();
    virtual void slot04();
    virtual void slot05();
    virtual void slot06();
    virtual void slot07();
    virtual void slot08();
    virtual void slot09();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void forward();
};

struct ForwardHolder {
    void* unused0;
    void* unused8;
    ForwardTarget* target;
};

void Scaleform_DelegatedFile_Close(ForwardHolder* holder)
{
    holder->target->forward();
}
}   // namespace ns_Scaleform_DelegatedFile_Close

// @f4 0x14235ea30
namespace ns_Scaleform_SysFile_Close {
extern const void* const Scaleform_UnopenedFile_vftable[];   // Scaleform::UnopenedFile vtable

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    struct AllocInfo;

    // src: Scaleform (MemoryHeap, slots up to Alloc)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void CreateArena(UPInt arena, void* sysAlloc);
        virtual void DestroyArena(UPInt arena);
        virtual bool ArenaIsEmpty(UPInt arena);
        virtual MemoryHeap* CreateHeap(const char* name, const void* desc);
        virtual void SetLimitHandler(void* handler);
        virtual void SetLimit(UPInt newLimit);
        virtual void AddRef();
        virtual void Release();
        virtual void* Alloc(UPInt size, const AllocInfo* info);
        virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info);
    };
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Scaleform::Memory::pGlobalHeap

namespace Scaleform
{
    // src: Scaleform (RefCountImplCore)
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;   // 08
    };

    // src: Scaleform (RefCountVImpl)
    class RefCountVImpl : public RefCountImplCore
    {
    public:
        void Release();
    };

    // src: Scaleform (File interface)
    class File : public RefCountVImpl
    {
    public:
        virtual const char* GetFilePath();
        virtual bool IsValid();
        virtual bool IsWritable();
        virtual int Tell();
        virtual __int64 LTell();
        virtual int GetLength();
        virtual __int64 LGetLength();
        virtual int GetErrorCode();
        virtual int Write(const unsigned char* pbuffer, int numBytes);
        virtual int Read(unsigned char* pbuffer, int numBytes);
        virtual int SkipBytes(int numBytes);
        virtual int BytesAvailable();
        virtual bool Flush();
        virtual int Seek(int offset, int origin);
        virtual int SeekToBegin();
        virtual __int64 LSeek(__int64 offset, int origin);
        virtual bool ChangeSize(int newSize);
        virtual int CopyFromStream(File* pstream, int byteSize);
        virtual bool Close();

        void* operator new(size_t size) { return Scaleform_Memory_pGlobalHeap->Alloc(size, 0); }
        void operator delete(void*) {}
    };

    // src: Scaleform (UnopenedFile: placeholder file that is never valid)
    class __declspec(novtable) UnopenedFile : public RefCountImplCore
    {
    public:
        UnopenedFile() { *reinterpret_cast<const void* const**>(this) = Scaleform_UnopenedFile_vftable; }

        void* operator new(size_t size) { return Scaleform_Memory_pGlobalHeap->Alloc(size, 0); }
        void operator delete(void*) {}
    };

    // src: Scaleform (DelegatedFile)
    class DelegatedFile : public File
    {
    public:
        File* pFile;   // 10  (Ptr<File>)
    };

    // src: PC_PDB_2019 0x14235ea30
    class SysFile : public DelegatedFile
    {
    public:
        virtual bool Close();
    };

    bool SysFile::Close()
    {
        if (IsValid())
        {
            pFile->Close();
            File* punopened = reinterpret_cast<File*>(new UnopenedFile);
            if (pFile)
                static_cast<RefCountVImpl*>(pFile)->Release();
            pFile = punopened;
            return true;
        }
        return false;
    }
}
}   // namespace ns_Scaleform_SysFile_Close

// @f4 0x14235eac0
namespace ns_Scaleform_UnopenedFile_Close {
// Always false (a trivial override).
bool Scaleform_UnopenedFile_Close()
{
    return false;
}
}   // namespace ns_Scaleform_UnopenedFile_Close

// @f4 0x14235ead0
namespace ns_Scaleform_UnopenedFile_CloseCancel {
// Always false (a trivial override).
bool Scaleform_UnopenedFile_CloseCancel()
{
    return false;
}
}   // namespace ns_Scaleform_UnopenedFile_CloseCancel

// @f4 0x14235eae0
namespace ns_Scaleform_DelegatedFile_CopyFromStream {
struct Base {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void a7();
    virtual void a8();
    virtual void a9();
    virtual void a10();
    virtual void a11();
    virtual void a12();
    virtual void a13();
    virtual void a14();
    virtual void a15();
    virtual void a16();
    virtual void a17();
    virtual void target();
};
struct Obj {
    char m_pad[0x10];
    Base* m_obj;
};

void Scaleform_DelegatedFile_CopyFromStream(Obj* self) { self->m_obj->target(); }
}   // namespace ns_Scaleform_DelegatedFile_CopyFromStream

// @f4 0x14235eaf0
namespace ns_Scaleform_UnopenedFile_CopyFromStream {
int Scaleform_UnopenedFile_CopyFromStream()
{
    return -1;
}
}   // namespace ns_Scaleform_UnopenedFile_CopyFromStream

// @f4 0x14235eb00
namespace ns_Scaleform_DelegatedFile_Flush {
// Scaleform_DelegatedFile_Flush: calls virtual function 13 of the object held at +0x10.
// src: reasoned (name unknown)
class Inner {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();  // 68
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner* inner;  // 10

    void Scaleform_DelegatedFile_Flush();
};

void Object::Scaleform_DelegatedFile_Flush()
{
    inner->Unk0D();
}
}   // namespace ns_Scaleform_DelegatedFile_Flush

// @f4 0x14235eb10
namespace ns_Scaleform_UnopenedFile_Flush {
// Always false (a trivial override).
bool Scaleform_UnopenedFile_Flush()
{
    return false;
}
}   // namespace ns_Scaleform_UnopenedFile_Flush

// @f4 0x14235eb20
namespace ns_Scaleform_DelegatedFile_GetErrorCode {
// Scaleform_DelegatedFile_GetErrorCode: calls virtual function 8 of the object held at +0x10.
// src: reasoned (name unknown)
class Inner {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();  // 40
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner* inner;  // 10

    void Scaleform_DelegatedFile_GetErrorCode();
};

void Object::Scaleform_DelegatedFile_GetErrorCode()
{
    inner->Unk08();
}
}   // namespace ns_Scaleform_DelegatedFile_GetErrorCode

// @f4 0x14235eb30
namespace ns_Scaleform_SysFile_GetErrorCode {
struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual uint32_t unknown040();
};

struct Container
{
    uint8_t unknown000[0x10];
    VirtualObject* object;
};

uint32_t Scaleform_SysFile_GetErrorCode(Container* container)
{
    VirtualObject* object = container->object;
    if (object != NULL)
        return object->unknown040();
    return 0x1001;
}
}   // namespace ns_Scaleform_SysFile_GetErrorCode

// @f4 0x14235eb50
namespace ns_Scaleform_UnopenedFile_GetErrorCode {
// Returns the fixed value 0x1001; what the value means is not known yet.
int Scaleform_UnopenedFile_GetErrorCode()
{
    return 0x1001;
}
}   // namespace ns_Scaleform_UnopenedFile_GetErrorCode

// @f4 0x14235eb60
namespace ns_Scaleform_DelegatedFile_GetFilePath {
// Scaleform_DelegatedFile_GetFilePath: calls virtual function 1 of the object held at +0x10.
// src: reasoned (name unknown)
class Inner {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner* inner;  // 10

    void Scaleform_DelegatedFile_GetFilePath();
};

void Object::Scaleform_DelegatedFile_GetFilePath()
{
    inner->Unk01();
}
}   // namespace ns_Scaleform_DelegatedFile_GetFilePath

// @f4 0x14235eb70
namespace ns_Scaleform_UnopenedFile_GetFilePath {
// Returns zero.
int Scaleform_UnopenedFile_GetFilePath() { return 0; }
}   // namespace ns_Scaleform_UnopenedFile_GetFilePath

// @f4 0x14235eb80
namespace ns_Scaleform_UnopenedFile_GetLength {
// Returns zero.
int Scaleform_UnopenedFile_GetLength() { return 0; }
}   // namespace ns_Scaleform_UnopenedFile_GetLength

// @f4 0x14235eb90
namespace ns_Scaleform_DelegatedFile_IsValid {
// Answers a yes/no question.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual bool Check() = 0;  // vtable +0x10
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    bool Scaleform_DelegatedFile_IsValid() const;
};

// True when there is a part and it says yes.
bool Owner::Scaleform_DelegatedFile_IsValid() const
{
    return part && part->Check();
}
}   // namespace ns_Scaleform_DelegatedFile_IsValid

// @f4 0x14235ebc0
namespace ns_Scaleform_SysFile_IsValid {
// Answers a yes/no question.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual bool Check() = 0;  // vtable +0x10
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    bool Scaleform_SysFile_IsValid() const;
};

// True when there is a part and it says yes.
bool Owner::Scaleform_SysFile_IsValid() const
{
    return part && part->Check();
}
}   // namespace ns_Scaleform_SysFile_IsValid

// @f4 0x14235ebf0
namespace ns_Scaleform_UnopenedFile_IsValid {
// Always false (a trivial override).
bool Scaleform_UnopenedFile_IsValid()
{
    return false;
}
}   // namespace ns_Scaleform_UnopenedFile_IsValid

// @f4 0x14235ec00
namespace ns_Scaleform_DelegatedFile_IsWritable {
// Scaleform_DelegatedFile_IsWritable: calls virtual function 3 of the object held at +0x10.
// src: reasoned (name unknown)
class Inner {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();  // 18
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner* inner;  // 10

    void Scaleform_DelegatedFile_IsWritable();
};

void Object::Scaleform_DelegatedFile_IsWritable()
{
    inner->Unk03();
}
}   // namespace ns_Scaleform_DelegatedFile_IsWritable

// @f4 0x14235ec10
namespace ns_Scaleform_UnopenedFile_IsWritable {
// Always false (a trivial override).
bool Scaleform_UnopenedFile_IsWritable()
{
    return false;
}
}   // namespace ns_Scaleform_UnopenedFile_IsWritable

// @f4 0x14235ec20
namespace ns_Scaleform_UnopenedFile_LGetLength {
// Returns zero.
int Scaleform_UnopenedFile_LGetLength() { return 0; }
}   // namespace ns_Scaleform_UnopenedFile_LGetLength

// @f4 0x14235ec30
namespace ns_Scaleform_DelegatedFile_LSeek {
// Scaleform_DelegatedFile_LSeek: calls virtual function 15 of the object held at +0x10.
// src: reasoned (name unknown)
class Inner {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();  // 78
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner* inner;  // 10

    void Scaleform_DelegatedFile_LSeek();
};

void Object::Scaleform_DelegatedFile_LSeek()
{
    inner->Unk0F();
}
}   // namespace ns_Scaleform_DelegatedFile_LSeek

// @f4 0x14235ec40
namespace ns_Scaleform_UnopenedFile_LSeek {
// Returns the not-found marker used by the lookups of this file.
int64_t Scaleform_UnopenedFile_LSeek(void)
{
    return -1;
}
}   // namespace ns_Scaleform_UnopenedFile_LSeek

// @f4 0x14235ec50
namespace ns_Scaleform_DelegatedFile_LTell {
// Scaleform_DelegatedFile_LTell: calls virtual function 5 of the object held at +0x10.
// src: reasoned (name unknown)
class Inner {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();  // 28
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner* inner;  // 10

    void Scaleform_DelegatedFile_LTell();
};

void Object::Scaleform_DelegatedFile_LTell()
{
    inner->Unk05();
}
}   // namespace ns_Scaleform_DelegatedFile_LTell

// @f4 0x14235ec60
namespace ns_Scaleform_UnopenedFile_LTell {
// Returns zero.
int Scaleform_UnopenedFile_LTell() { return 0; }
}   // namespace ns_Scaleform_UnopenedFile_LTell

// @f4 0x14235ec70
namespace ns_Scaleform_SysFile_Open {
// Scaleform's global heap: slot 10 allocates.  src: modding community (Scaleform::MemoryHeap)
class MemoryHeap {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void* Alloc(size_t size, void* info);
};
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
// src: RTTI
class RefCountImplCore {
public:
    RefCountImplCore() : refCount(1) {}
    virtual ~RefCountImplCore();
    volatile int refCount;  // updated atomically by AddRef/Release
};
}

// Vtable of the placeholder object stored when loading fails (0x142f00060, no RTTI of its own).
extern void* Scaleform_UnopenedFile_vftable[];

// The placeholder: a bare reference count whose constructor installs the placeholder vtable.
class EmptyRefCounted : public Scaleform::RefCountImplCore {
public:
    EmptyRefCounted() { *(void***)this = Scaleform_UnopenedFile_vftable; }
};

// A loaded object: slot 2 reports whether it is usable.
class Loaded {
public:
    virtual void v00();
    virtual void v01();
    virtual bool IsValid();
};

Loaded* Scaleform_FileFILEOpen(void* source, uint32_t flags, int mode);
void Scaleform_RefCountImpl_Release(Loaded* object);
Loaded* Scaleform_BufferedFile_ctor_File(void* memory, Loaded* inner);

struct Loader {
    uint8_t pad[0x10];
    Loaded* object;

    void Set(Loaded* value)
    {
        if (object)
            Scaleform_RefCountImpl_Release(object);
        object = value;
    }
};

// Loads the object; with flag 0x20 the result is wrapped in a 0x38-byte holder. On failure an empty
// placeholder is stored and false returned.
bool Scaleform_SysFile_Open(Loader* self, void* source, uint32_t flags, int mode)
{
    self->Set(Scaleform_FileFILEOpen(source, flags, mode));
    if (self->object && self->object->IsValid()) {
        if (flags & 0x20) {
            void* memory = Scaleform_Memory_pGlobalHeap->Alloc(0x38, 0);
            self->Set(memory ? Scaleform_BufferedFile_ctor_File(memory, self->object) : 0);
        }
        return true;
    }
    void* memory = Scaleform_Memory_pGlobalHeap->Alloc(0x10, 0);
    self->Set(memory ? (Loaded*)new (memory) EmptyRefCounted : 0);
    return false;
}
}   // namespace ns_Scaleform_SysFile_Open

// @f4 0x14235ed80
namespace ns_Scaleform_UnopenedFile_Read {
int Scaleform_UnopenedFile_Read()
{
    return -1;
}
}   // namespace ns_Scaleform_UnopenedFile_Read

// @f4 0x14235ed90
namespace ns_Scaleform_DelegatedFile_Seek {
// Scaleform_DelegatedFile_Seek: calls virtual function 14 of the object held at +0x10.
// src: reasoned (name unknown)
class Inner {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();  // 70
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner* inner;  // 10

    void Scaleform_DelegatedFile_Seek();
};

void Object::Scaleform_DelegatedFile_Seek()
{
    inner->Unk0E();
}
}   // namespace ns_Scaleform_DelegatedFile_Seek

// @f4 0x14235eda0
namespace ns_Scaleform_UnopenedFile_Seek {
// Always returns -1.
int32_t Scaleform_UnopenedFile_Seek()
{
    return -1;
}
}   // namespace ns_Scaleform_UnopenedFile_Seek

// @f4 0x14235edb0
namespace ns_Scaleform_DelegatedFile_SkipBytes {
// Scaleform_DelegatedFile_SkipBytes: calls virtual function 11 of the object held at +0x10.
// src: reasoned (name unknown)
class Inner {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();  // 58
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner* inner;  // 10

    void Scaleform_DelegatedFile_SkipBytes();
};

void Object::Scaleform_DelegatedFile_SkipBytes()
{
    inner->Unk0B();
}
}   // namespace ns_Scaleform_DelegatedFile_SkipBytes

// @f4 0x14235edc0
namespace ns_Scaleform_UnopenedFile_SkipBytes {
// Returns zero.
int Scaleform_UnopenedFile_SkipBytes() { return 0; }
}   // namespace ns_Scaleform_UnopenedFile_SkipBytes

// @f4 0x14235edd0
namespace ns_Scaleform_DelegatedFile_Tell {
// Scaleform_DelegatedFile_Tell: calls virtual function 4 of the object held at +0x10.
// src: reasoned (name unknown)
class Inner {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();  // 20
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner* inner;  // 10

    void Scaleform_DelegatedFile_Tell();
};

void Object::Scaleform_DelegatedFile_Tell()
{
    inner->Unk04();
}
}   // namespace ns_Scaleform_DelegatedFile_Tell

// @f4 0x14235ede0
namespace ns_Scaleform_UnopenedFile_Tell {
// Returns zero.
int Scaleform_UnopenedFile_Tell() { return 0; }
}   // namespace ns_Scaleform_UnopenedFile_Tell

// @f4 0x14235edf0
namespace ns_Scaleform_UnopenedFile_Write {
int Scaleform_UnopenedFile_Write()
{
    return -1;
}
}   // namespace ns_Scaleform_UnopenedFile_Write

// @f4 0x14235ee00
namespace ns_j_malloc {
void malloc_2();

void j_malloc(void)
{
    malloc_2();
    return;
}
}   // namespace ns_j_malloc
