// Functions of shared/facegen/BSFaceGenBinaryFile in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include "Setting.h"
#include <stdint.h>
#include <intrin.h>
#include <string>
#include <stddef.h>
#include <new>
#include "MemoryManager.h"
#include <stdexcept>
#include <vector>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BaseFormComponent.h"

// @f4 0x140669d20
namespace ns_BSFaceGenBinaryFile_lambda_3917b636_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BSFaceGenBinaryFile_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_BSFaceGenBinaryFile_lambda_3917b636_ctor

// @f4 0x140669d30
namespace ns_BSFaceGenBinaryFile_lambda_3917b636_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BSFaceGenBinaryFile_lambda_3917b636_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_BSFaceGenBinaryFile_lambda_3917b636_operator_call

// @f4 0x140669d80
namespace ns_BSFaceGenBinaryFile_lambda_4b841932_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool BSFaceGenBinaryFile_lambda_4b841932_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BSFaceGenBinaryFile_lambda_4b841932_operator_call

// @f4 0x140669dd0
namespace ns_BSResourceFaceGenBinaryFile_ctor {
extern const void* const BSResourceFaceGenBinaryFile_vftable[];
extern uint8_t* FutBinaryFileC_ctor(uint8_t*, const void* path);

// src: REASONED invokes the base constructor, installs the class dispatch identified by RTTI, and clears the state.
uint8_t* InitializeBSResourceFaceGenBinaryFile(uint8_t* fields, const void* path) {
    FutBinaryFileC_ctor(fields, path);
    *reinterpret_cast<const void* const**>(fields) = BSResourceFaceGenBinaryFile_vftable;
    *reinterpret_cast<uint64_t*>(fields + 0x50) = 0;
    return fields;
}
}   // namespace ns_BSResourceFaceGenBinaryFile_ctor

// @f4 0x14066a1a0
namespace ns_BSResourceFaceGenBinaryFile_openForRead_BSFaceGenBinaryFile {
extern "C" int BSResource_GetOrCreateStream(void* a, void* b, int c, int d);
extern "C" bool BSResourceFaceGenBinaryFile_openForRead_BSTSmartPointer(void* self, void* a, void* b);

struct Cls {
    uint8_t unk00[0x18];
    uint64_t unk18;
};

struct Ref {
    void** vtbl;
    uint8_t unk08[4];
    volatile long refCount;
};

extern "C" bool BSResourceFaceGenBinaryFile_openForRead_BSFaceGenBinaryFile(Cls* self, Cls* other)
{
    bool result = false;
    void* local = nullptr;
    void* ptr;
    if (other->unk18 >= 0x10) {
        ptr = *reinterpret_cast<void**>(other);
    } else {
        ptr = other;
    }
    if (BSResource_GetOrCreateStream(ptr, &local, 0, 0) == 0) {
        result = BSResourceFaceGenBinaryFile_openForRead_BSTSmartPointer(self, other, &local);
    }
    Ref* rc = static_cast<Ref*>(local);
    if (rc != nullptr) {
        long eax = rc->refCount;
        long edx;
        long r8d;
        do {
            edx = eax;
            r8d = eax - 0x1000;
            eax = _InterlockedCompareExchange(&rc->refCount, r8d, eax);
        } while (eax != edx);
        if ((r8d & 0xfffff000) == 0) {
            void** vtbl = rc->vtbl;
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rc, 1);
        }
    }
    return result;
}
}   // namespace ns_BSResourceFaceGenBinaryFile_openForRead_BSFaceGenBinaryFile

// @f4 0x14066a250
namespace ns_BSResourceFaceGenBinaryFile_read {
class BSResourceNiBinaryStream
{
public:
    virtual ~BSResourceNiBinaryStream();
    virtual bool IsValid() const;
    virtual void Seek(unsigned __int64 auiOffset);
    virtual unsigned __int64 GetPosition() const;
    virtual void GetBufferInfo(void* apBufferInfo);
    virtual unsigned __int64 DoRead(void* apData, unsigned __int64 auiSize);
    unsigned __int64 bytesTransferred;
    bool Read(void* apData, unsigned int auiSize, unsigned int auiNum)
    {
        unsigned int uiBytes = auiSize * auiNum;
        unsigned __int64 uiRead;
        switch (auiSize)
        {
            case 1:
            case 2:
            case 4:
                uiRead = DoRead(apData, uiBytes);
                break;
            default:
                uiRead = DoRead(apData, uiBytes);
                break;
        }
        bytesTransferred += uiRead;
        return uiBytes == (unsigned int)uiRead;
    }
};

class FutBinaryFileC
{
public:
    virtual ~FutBinaryFileC();
    std::string fileName;
    std::string fileId;
    void* pFile;
};

class BSResourceFaceGenBinaryFile : public FutBinaryFileC
{
    BSResourceNiBinaryStream* pStream;
public:
    virtual bool read(void* apData, unsigned int auiSize, unsigned int auiNum);
};

// src: PC_PDB_2019 0x14066a250
bool BSResourceFaceGenBinaryFile::read(void* apData, unsigned int auiSize, unsigned int auiNum)
{
    bool bResult = false;
    BSResourceNiBinaryStream* pStream = this->pStream;
    if (pStream)
    {
        bResult = pStream->Read(apData, auiSize, auiNum);
    }
    return bResult;
}
}   // namespace ns_BSResourceFaceGenBinaryFile_read

// @f4 0x14066a2a0
namespace ns_BSResourceFaceGenBinaryFile_readHeader {
struct Str
{
    char buf[16];
    uint64_t size;
    uint64_t cap;
};

void std_basic_string_char_std_char_traits_char_std_allocator_char_assign_basic_string(Str* dst, const void* src, uint64_t off, uint64_t count);
void futSetLastError(int code, Str* s);

class BSResourceFaceGenBinaryFile
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual bool readHeader(void* buffer, uint32_t a, uint32_t b);
    virtual void v7();
    virtual bool Read(void* buffer, uint32_t flag, uint32_t size);
    virtual void v9();
    virtual void Fail();

    char fileName[0x50 - 0x8];   // 0x08
    void* handle;       // 0x50
};

bool BSResourceFaceGenBinaryFile::readHeader(void* buffer, uint32_t a, uint32_t b)
{
    if (handle)
    {
        bool ok = Read(buffer, 1, a * b);
        if (!ok)
        {
            Str s;
            s.cap = 0xf;
            s.size = 0;
            s.buf[0] = ok;
            std_basic_string_char_std_char_traits_char_std_allocator_char_assign_basic_string(&s, fileName, 0, (uint64_t)-1);
            futSetLastError(1, &s);
            Fail();
        }
        return ok;
    }
    return false;
}
}   // namespace ns_BSResourceFaceGenBinaryFile_readHeader

// @f4 0x14066a330
namespace ns_BSResourceFaceGenBinaryFile_seek {
class DispatchInterface_13 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke(int64_t) = 0;
};

uint8_t BSResourceFaceGenBinaryFile_seek(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x50);
    if (!(value1 == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1);
        reinterpret_cast<DispatchInterface_13*>(value1)->Invoke(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg2))));
        return 1;
    }
    return 0;
}
}   // namespace ns_BSResourceFaceGenBinaryFile_seek

// @f4 0x14066a360
namespace ns_BSResourceFaceGenBinaryFile_close {
class DispatchInterface_1a {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

void BSResourceFaceGenBinaryFile_close(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x50);
    if (value1 == 0) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x50) = 0;
        return;
    }
    reinterpret_cast<DispatchInterface_1a*>(value1)->Invoke(1);
    *reinterpret_cast<uint64_t*>(arg1 + 0x50) = 0;
    return;
}
}   // namespace ns_BSResourceFaceGenBinaryFile_close

// @f4 0x14066a390
namespace ns_BSResourceFaceGenBinaryFile_valid {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSResourceFaceGenBinaryFile_valid(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSResourceFaceGenBinaryFile_valid

// @f4 0x14066a3a0
namespace ns_BSResourceFaceGenBinaryFile_GetFileSize {
struct InnerData
{
    uint8_t unk00[0x8];
    int32_t value;
};

struct OuterData
{
    uint8_t unk00[0x10];
    InnerData* inner;
};

struct TargetStruct
{
    uint8_t unk00[0x50];
    OuterData* outer;
};

extern "C" int32_t BSResourceFaceGenBinaryFile_GetFileSize(TargetStruct* self)
{
    if (self->outer != nullptr)
    {
        if (self->outer->inner != nullptr)
        {
            return self->outer->inner->value;
        }
    }

    return 0;
}
}   // namespace ns_BSResourceFaceGenBinaryFile_GetFileSize

// @f4 0x14066a3c0
namespace ns_BSFaceGenBinaryFile_lambda_0a8b590b_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BSFaceGenBinaryFile_lambda_0a8b590b_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_BSFaceGenBinaryFile_lambda_0a8b590b_ctor

// @f4 0x14066a3d0
namespace ns_BSFaceGenBinaryFile_lambda_0a8b590b_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BSFaceGenBinaryFile_lambda_0a8b590b_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_BSFaceGenBinaryFile_lambda_0a8b590b_operator_call

// @f4 0x14066a460
namespace ns_BSFaceGenBinaryFile_lambda_c1c98d0b_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool BSFaceGenBinaryFile_lambda_c1c98d0b_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BSFaceGenBinaryFile_lambda_c1c98d0b_operator_call

// @f4 0x14066a4b0
namespace ns_BSFaceGenBinaryFile_lambda_c1c98d0b_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSFaceGenBinaryFile_lambda_c1c98d0b_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BSFaceGenBinaryFile_lambda_c1c98d0b_helper_func_cdecl

// @f4 0x14066a520
namespace ns_std_operator_eq_char {
extern uint32_t std_basic_string_char_std_char_traits_char_std_allocator_char_compare_uint64(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

bool std_operator_eq_char(int64_t argument1,char *argument2)
{
  int value1;
  int64_t value2;

  if (*argument2 == '\0') {
    value2 = 0;
  }
  else {
    value2 = strlen(argument2);
  }
  value1 = std_basic_string_char_std_char_traits_char_std_allocator_char_compare_uint64((uint64_t)(argument1), (uint64_t)(0), (uint64_t)(*(uint64_t *)(argument1 + 0x10)), (uint64_t)(argument2), (uint64_t)(value2));
  return value1 == 0;
}
}   // namespace ns_std_operator_eq_char

// @f4 0x14066a570
namespace ns_std_operator_ne {
// A std::string-like value (VS2012 layout: buffer, then size at 0x10).
struct String
{
    bool std_operator_ne(const char* text) const; // operator!=

    char   buffer[0x10]; // 0x00
    size_t size;         // 0x10
    size_t capacity;     // 0x18
};

int std_basic_string_char_std_char_traits_char_std_allocator_char_compare_uint64(const String* string, size_t offset, size_t count, const char* text, size_t length); // compare

bool String::std_operator_ne(const char* text) const
{
    size_t length = *text == 0 ? 0 : strlen(text);
    return std_basic_string_char_std_char_traits_char_std_allocator_char_compare_uint64(this, 0, size, text, length) != 0;
}
}   // namespace ns_std_operator_ne

// @f4 0x14066a5e0
namespace ns_std_Move_char_char_BSFaceGenBinaryFile {
extern "C" void* imp_memmove;

extern "C" void* std_Move_char_char_BSFaceGenBinaryFile(void* dst, void* src, void* end)
{
    size_t count = reinterpret_cast<uint8_t*>(src) - reinterpret_cast<uint8_t*>(dst);
    void* result = reinterpret_cast<uint8_t*>(end) + count;
    memmove(end, dst, count);
    return result;
}
}   // namespace ns_std_Move_char_char_BSFaceGenBinaryFile

// @f4 0x14066a620
namespace ns_std_Move_char_char_Scalar_ptr_iterator_tag {
extern "C" void* imp_memmove;

extern "C" void* std_Move_char_char_Scalar_ptr_iterator_tag(void* dst, void* src, void* end)
{
    size_t count = reinterpret_cast<uint8_t*>(src) - reinterpret_cast<uint8_t*>(dst);
    void* result = reinterpret_cast<uint8_t*>(end) + count;
    memmove(end, dst, count);
    return result;
}
}   // namespace ns_std_Move_char_char_Scalar_ptr_iterator_tag

// @f4 0x14066a6b0
namespace ns_std_vector_char_std_allocator_char_Umove_char_BSFaceGenBinaryFile {
void* std_vector_char_std_allocator_char_Umove_char(void* unused, char* first, char* last, char* dest)
{
    size_t n = last - first;
    return (char*)memmove(dest, first, n) + n;
}
}   // namespace ns_std_vector_char_std_allocator_char_Umove_char_BSFaceGenBinaryFile

// @f4 0x14066a720
namespace ns_std_Uninit_move_char_char_char_BSFaceGenBinaryFile {
char* std_Uninit_move_char_char_char(const char* begin, const char* end, char* destination) {
    size_t count = end - begin;
    return (char*)memmove(destination, begin, count) + count;
}
}   // namespace ns_std_Uninit_move_char_char_char_BSFaceGenBinaryFile

// @f4 0x14066a790
namespace ns_std_Uninitialized_move_char_char_std_Wrap_alloc_std_allocator_char_BSFaceGenBinaryFile {
char* std_Uninitialized_move_char_char_std_Wrap_alloc_std_allocator_char(const char* begin, const char* end, char* destination) {
    size_t count = end - begin;
    return (char*)memmove(destination, begin, count) + count;
}
}   // namespace ns_std_Uninitialized_move_char_char_std_Wrap_alloc_std_allocator_char_BSFaceGenBinaryFile

// @f4 0x14066a8b0
namespace ns_std_basic_string_char_std_char_traits_char_std_allocator_char_ctor_BSFaceGenBinaryFile {
struct StringStorage
{
    enum { InlineCapacity = 15 };
    union
    {
        char inlineText[InlineCapacity + 1];
        char* heapText;
    };
    size_t length;
    size_t capacity;
};

StringStorage& std_basic_string_char_std_char_traits_char_std_allocator_char_assign_basic_string(StringStorage* destination, const StringStorage& source,
                            size_t offset, size_t count);

StringStorage* std_basic_string_char_std_char_traits_char_std_allocator_char_ctor_BSFaceGenBinaryFile(StringStorage* destination, const StringStorage& source)
{
    destination->capacity = StringStorage::InlineCapacity;
    destination->length = 0;
    destination->inlineText[0] = '\0';
    std_basic_string_char_std_char_traits_char_std_allocator_char_assign_basic_string(destination, source, 0, static_cast<size_t>(-1));
    return destination;
}
}   // namespace ns_std_basic_string_char_std_char_traits_char_std_allocator_char_ctor_BSFaceGenBinaryFile

// @f4 0x14066a8f0
namespace ns_std_vector_char_std_allocator_char_ctor_BSFaceGenBinaryFile {
struct ByteVector
{
    ByteVector* std_vector_char_std_allocator_char_ctor_BSFaceGenBinaryFile(const ByteVector* other);
    bool std_vector_char_std_allocator_char_Buy(uint64_t count) throw();

    char* first;        // 0x00
    char* last;         // 0x08
    char* end;          // 0x10
};

struct ConstIterator
{
    explicit ConstIterator(const char* p) : ptr(p) {}
    const char& operator*() const { return *ptr; }
    ConstIterator& operator++() { ++ptr; return *this; }
    bool operator!=(const ConstIterator& o) const { return ptr != o.ptr; }
    const char* ptr;
};

static char* UninitializedCopy(ConstIterator src, ConstIterator srcEnd, char* dest)
{
    for (; src != srcEnd; ++dest, ++src)
        new (dest) char(*src);
    return dest;
}

ByteVector* ByteVector::std_vector_char_std_allocator_char_ctor_BSFaceGenBinaryFile(const ByteVector* other)
{
    first = 0;
    last = 0;
    end = 0;
    if (std_vector_char_std_allocator_char_Buy(other->last - other->first))
    {
        last = UninitializedCopy(ConstIterator(other->first), ConstIterator(other->last), first);
    }
    return this;
}
}   // namespace ns_std_vector_char_std_allocator_char_ctor_BSFaceGenBinaryFile

// @f4 0x14066a960
namespace ns_std_vector_char_std_allocator_char_ctor_uint64 {
struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
};
void std_vector_char_std_allocator_char_resize(Object* apThis);

Object* std_vector_char_std_allocator_char_ctor_uint64(Object* apThis)
{
	apThis->u0 = 0;
	apThis->u8 = 0;
	apThis->u10 = 0;
	std_vector_char_std_allocator_char_resize(apThis);
	return apThis;
}
}   // namespace ns_std_vector_char_std_allocator_char_ctor_uint64

// @f4 0x14066a990
namespace ns_std_vector_char_std_allocator_char_dtor_BSFaceGenBinaryFile {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);

namespace std {
struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};
}

struct VectorHolder : public std::_Container_base0 {
    void* first;
    void* last;
    void* end;

    void std_vector_char_std_allocator_char_dtor_BSFaceGenBinaryFile();
};

void VectorHolder::std_vector_char_std_allocator_char_dtor_BSFaceGenBinaryFile()
{
    if (first)
    {
        _Orphan_all();
        void* block = first;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(block, false);
        first = 0;
        last = 0;
        end = 0;
    }
}
}   // namespace ns_std_vector_char_std_allocator_char_dtor_BSFaceGenBinaryFile

// @f4 0x14066aa00
namespace ns_BSResourceFaceGenBinaryFile_dtor {
extern "C" void* BSResourceFaceGenBinaryFile_vftable;
extern "C" void FutBinaryFileC_dtor(void* self);

struct BSResourceFaceGenBinaryFile {
    void* vtable;
    uint8_t unk08[0x48];
    void* ptr50;
};

extern "C" void BSResourceFaceGenBinaryFile_dtor(BSResourceFaceGenBinaryFile* self)
{
    self->vtable = &BSResourceFaceGenBinaryFile_vftable;
    void* p = self->ptr50;
    if (p != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(p);
        typedef void (*Fn)(void*, int);
        reinterpret_cast<Fn>(vtbl[0])(p, 1);
    }
    self->ptr50 = nullptr;
    FutBinaryFileC_dtor(self);
}
}   // namespace ns_BSResourceFaceGenBinaryFile_dtor

// @f4 0x14066aa40
namespace ns_FutBinaryFileC_dtor {
struct FutBinaryFileC_dtor_String {
    union {
        char buffer[16];
        char* pointer;
    };
    uint64_t size;
    uint64_t capacity;
};

struct FutBinaryFileC_dtor_Object {
    void** vtable;
    FutBinaryFileC_dtor_String first;
    FutBinaryFileC_dtor_String second;
};

void FutBinaryFileC_close(FutBinaryFileC_dtor_Object* object);
void MemoryManager_UpdateInitState(void* pool, void* flag);
void MemoryManager_Deallocate(void* pool, void* block, int alignment);

extern void* FutBinaryFileC_vftable[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

// Destructor: runs the base destructor body, then releases and empties both string members.
void FutBinaryFileC_dtor(FutBinaryFileC_dtor_Object* object)
{
    object->vtable = FutBinaryFileC_vftable;
    FutBinaryFileC_close(object);
    if (object->second.capacity >= 0x10) {
        char* heap = object->second.pointer;
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, heap, 0);
    }
    object->second.capacity = 0xf;
    object->second.size = 0;
    object->second.buffer[0] = 0;
    if (object->first.capacity >= 0x10) {
        char* heap = object->first.pointer;
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, heap, 0);
    }
    object->first.capacity = 0xf;
    object->first.size = 0;
    object->first.buffer[0] = 0;
}
}   // namespace ns_FutBinaryFileC_dtor

// @f4 0x14066ab10
namespace ns_std_basic_string_operator_assign_BSFaceGenBinaryFile {
uint64_t std_basic_string_char_std_char_traits_char_std_allocator_char_assign_basic_string(uint64_t, uint64_t, uint32_t, uint64_t);

uint64_t std_basic_string_operator_assign_BSFaceGenBinaryFile(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    if (arg1 == arg2) {
        return arg1;
    }
    std_basic_string_char_std_char_traits_char_std_allocator_char_assign_basic_string(arg1, arg2, 0, (arg4 | 0xffffffffffffffffULL));
    return arg1;
}
}   // namespace ns_std_basic_string_operator_assign_BSFaceGenBinaryFile

// @f4 0x14066ac00
namespace ns_BSResourceFaceGenBinaryFile_scalar_deleting_dtor {
extern "C" {
void FutBinaryFileC_dtor(void* self);
void MemoryManager_Deallocate(void* pool, void* obj, void* zero);
void MemoryManager_UpdateInitState(void* pool, void* global);
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
}

struct ReleasedResource {
    virtual void Release(int) = 0;
};

struct BSResourceFaceGenBinaryFile {
    virtual void vfn0();
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    ReleasedResource* resource;

    BSResourceFaceGenBinaryFile(int flags);
};

// src: RTTI vtable and type descriptor for BSResourceFaceGenBinaryFile in the executable
BSResourceFaceGenBinaryFile::BSResourceFaceGenBinaryFile(int flags) {
    if (resource) {
        resource->Release(1);
    }
    resource = nullptr;
    FutBinaryFileC_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, nullptr);
    }
}
}   // namespace ns_BSResourceFaceGenBinaryFile_scalar_deleting_dtor

// @f4 0x14066ac80
namespace ns_FutBinaryFileC_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void FutBinaryFileC_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FutBinaryFileC_scalar_deleting_dtor(void* object, uint32_t flags)
{
    FutBinaryFileC_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_FutBinaryFileC_scalar_deleting_dtor

// @f4 0x14066acf0
namespace ns_BSFaceGenUtils_Read {
struct ObjectInterface
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual uint64_t unknown028(void* source, uint32_t expected);
};

struct Object : ObjectInterface
{
    uint64_t unknown008;
};

bool BSFaceGenUtils_Read(Object* object, void* source, uint32_t size, uint32_t count)
{
    uint32_t expected = size * count;
    uint64_t added;
    uint64_t compared;
    if (size == 1 || size == 2 || size == 4)
    {
        added = object->unknown028(source, expected);
        compared = added;
    }
    else
    {
        added = object->unknown028(source, expected);
        compared = (uint32_t)added;
    }
    object->unknown008 += added;
    return expected == (uint32_t)compared;
}
}   // namespace ns_BSFaceGenUtils_Read

// @f4 0x14066ad50
namespace ns_std_vector_char_std_allocator_char_Buy {
struct Object
{
    void* begin;
    void* end;
    void* endCap;
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern char str_vector_T_too_long[];

extern "C" void MemoryManager_UpdateInitState(void* allocator, int* lockState);
extern "C" void* MemoryManager_Allocate(void* manager, size_t count, unsigned int itemSize, bool aligned);

namespace std {
    __declspec(dllimport, noreturn) void _Xlength_error(const char* message);
    __declspec(dllimport, noreturn) void _Xbad_alloc();
}

bool std_vector_char_std_allocator_char_Buy(Object* vector, size_t count)
{
    vector->begin = 0;
    vector->end = 0;
    vector->endCap = 0;

    if (count == 0)
        return false;

    if (count > (size_t)-1)
        std::_Xlength_error(str_vector_T_too_long);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count, 0, false);
    if (memory != 0)
    {
        vector->begin = memory;
        vector->end = memory;
        vector->endCap = (char*)memory + count;
        return true;
    }

    std::_Xbad_alloc();
}
}   // namespace ns_std_vector_char_std_allocator_char_Buy

// @f4 0x14066ae10
namespace ns_std_Fill_n_char {
uint64_t memset_2(uint64_t, int32_t, uint64_t);

uint64_t std_Fill_n_char(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    memset_2(arg1, static_cast<int32_t>(static_cast<int8_t>(static_cast<uint8_t>(arg3))), arg2);
    return arg1 + arg2;
}
}   // namespace ns_std_Fill_n_char

// @f4 0x14066afa0
namespace ns_std_vector_char_std_allocator_char_Reserve_BSFaceGenBinaryFile {
// std::vector<char>::_Reserve(unsigned___int64)  // src: modding community (Buffout 4 PDB)
struct char_Vector {
    // char: 1 bytes (from max_size()).  src: modding community (Buffout 4 PDB)
    struct Item {
        uint8_t bytes[1];
    };

    size_t size() const { return _Mylast - _Myfirst; }
    size_t max_size() const { return (size_t)-1 / sizeof(Item); }
    size_t _Unused_capacity() const { return _Myend - _Mylast; }
    size_t capacity() const { return _Myend - _Myfirst; }

    void _Reserve(size_t count);
    // Grows by half, or at least to count.  src: modding community (Buffout 4 PDB)
    size_t _Grow_to(size_t count) const
    {
        size_t newCapacity = capacity();
        newCapacity = max_size() - newCapacity / 2 < newCapacity ? 0 : newCapacity + newCapacity / 2;
        if (newCapacity < count)
            newCapacity = count;
        return newCapacity;
    }
    // std::vector::_Reallocate  // src: modding community (Buffout 4 PDB)
    void std_vector_char_std_allocator_char_Reallocate_BSFaceGenBinaryFile(size_t count);

    Item* _Myfirst;
    Item* _Mylast;
    Item* _Myend;
};

// Makes room for count more elements, growing the block exponentially.  src: modding community (Buffout 4 PDB)
void char_Vector::_Reserve(size_t count)
{
    if (_Unused_capacity() < count) {
        if (max_size() - size() < count)
            std::_Xlength_error("vector<T> too long");
        std_vector_char_std_allocator_char_Reallocate_BSFaceGenBinaryFile(_Grow_to(size() + count));
    }
}
}   // namespace ns_std_vector_char_std_allocator_char_Reserve_BSFaceGenBinaryFile

// @f4 0x14066b020
namespace ns_std_vector_char_std_allocator_char_Tidy_BSFaceGenBinaryFile {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);

extern "C" void* imp_Orphan_all_Container_base0_std_QEAAXXZ;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Container {
    void* data;
    void* unk08;
    void* unk10;
};

extern "C" void std_vector_char_std_allocator_char_Tidy_BSFaceGenBinaryFile(Container* self)
{
    if (self->data == nullptr) {
        return;
    }
    ((void(*)(void*))imp_Orphan_all_Container_base0_std_QEAAXXZ)(self);
    void* ptr = self->data;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, false);
    self->data = nullptr;
    self->unk08 = nullptr;
    self->unk10 = nullptr;
}
}   // namespace ns_std_vector_char_std_allocator_char_Tidy_BSFaceGenBinaryFile

// @f4 0x14066b0a0
namespace ns_std_vector_char_std_allocator_char_Xlen_BSFaceGenBinaryFile {
// std_vector_char_std_allocator_char_Xlen: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_char_std_allocator_char_Xlen()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace ns_std_vector_char_std_allocator_char_Xlen_BSFaceGenBinaryFile

// @f4 0x14066b110
namespace ns_std_vector_char_std_allocator_char_clear {
// The C++ runtime's container base, as the game's DLL runtime exports it (iterator debugging off: no state).
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}

// A vector laid out as the runtime's vector: first, last, end of storage.
struct Vector : std::_Container_base0
{
	void** m_first;  // 00
	void** m_last;   // 08
	void** m_end;    // 10

	void std_vector_char_std_allocator_char_clear();
};

// Empties the vector the way the runtime's vector::clear does: orphans the iterators, then last = first.
void Vector::std_vector_char_std_allocator_char_clear()
{
	_Orphan_all();
	m_last = m_first;
}
}   // namespace ns_std_vector_char_std_allocator_char_clear

// @f4 0x14066b130
namespace ns_std_basic_string_char_std_char_traits_char_std_allocator_char_compare_BSFaceGenBinaryFile {
// Forwards the string and its length.  src: traced callee
extern "C" void std_basic_string_char_std_char_traits_char_std_allocator_char_compare_uint64(void* self, int iMode, void* pField10,
                              const char* pString, size_t uLength);

// The object holding the target field.  src: reasoned name
struct Self {
    uint8_t m_pad00[0x10];
    void* m_pField10;   // +0x10
};

// Forwards the string with its length.  src: reasoned name
void std_basic_string_char_std_char_traits_char_std_allocator_char_compare_BSFaceGenBinaryFile(Self* self, const char* pString)
{
    size_t uLength;

    if (pString[0] == 0)
        uLength = 0;
    else
        uLength = strlen(pString);

    std_basic_string_char_std_char_traits_char_std_allocator_char_compare_uint64(self, 0, self->m_pField10, pString, uLength);
}
}   // namespace ns_std_basic_string_char_std_char_traits_char_std_allocator_char_compare_BSFaceGenBinaryFile

// @f4 0x14066b170
namespace ns_std_basic_string_char_std_char_traits_char_std_allocator_char_compare_uint64 {
extern const char str_invalid_string_position[];  // "invalid string position"

extern "C" int memcmp_2(const char* a, const char* b, size_t n);

namespace std
{
    __declspec(dllimport) __declspec(noreturn) void _Xout_of_range(const char* message);

    template<class T> struct char_traits;
    template<class T> class allocator;

    template<class _Elem, class _Traits, class _Ax>
    class basic_string
    {
    public:
        int compare(size_t off, size_t n0, const _Elem* ptr, size_t count) const;
    private:
        char buffer[16];
        size_t size;
        size_t capacity;
    };
}

// src: PC_PDB_2019 0x14066b170
int std::basic_string<char, std::char_traits<char>, std::allocator<char> >::compare(
    size_t offset, size_t length, const char* other, size_t count) const
{
    size_t mysize = this->size;
    if (mysize < offset)
        std::_Xout_of_range(str_invalid_string_position);

    if (mysize - offset < length)
        length = mysize - offset;

    const char* data = this->capacity < 16 ? this->buffer : *reinterpret_cast<char* const*>(this->buffer);
    size_t n = length < count ? length : count;

    size_t ans = n == 0 ? 0 : memcmp_2(data + offset, other, n);
    return ans != 0 ? static_cast<int>(ans) : (length < count ? -1 : (length == count ? 0 : 1));
}
}   // namespace ns_std_basic_string_char_std_char_traits_char_std_allocator_char_compare_uint64

// @f4 0x14066b250
namespace ns_std_vector_char_std_allocator_char_erase {
// std::_Container_base0 is the empty base of MSVC's non-debug STL containers.
// Declaring it dllimport keeps the _Orphan_all call that invalidates iterators.
namespace std {
    struct __declspec(dllimport) _Container_base0 {
        void _Orphan_all();
    };
}

// A one-pointer iterator, as returned by vector::erase.
struct Iter { char* p; };

// The two live pointers of the byte vector: first element and one-past-the-last.
struct ByteVec : std::_Container_base0 {
    char* first;
    char* last;
};

// src: reasoned name; this is the release-mode std::vector<char>::erase(first, last)
// body: erase everything, else copy the tail down over the hole, and hand the
// returned iterator back through ret.
Iter* std_vector_char_std_allocator_char_erase(ByteVec* v, Iter* ret, Iter first, Iter last)
{
    char* f = first.p;
    char* l = last.p;
    if (f == v->first && l == v->last) {
        v->_Orphan_all();
        v->last = v->first;
    } else if (f != l) {
        size_t count = (size_t)(v->last - l);
        memmove(f, l, count);
        v->last = f + count;
    }
    ret->p = first.p;
    return ret;
}
}   // namespace ns_std_vector_char_std_allocator_char_erase

// @f4 0x14066b430
namespace ns_FutBinaryFileC_valid {
// FutBinaryFileC_valid: whether the pointer at +0x48 is set.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    void*    value;  // 48

    bool FutBinaryFileC_valid();
};

bool Object::FutBinaryFileC_valid()
{
    return value != 0;
}
}   // namespace ns_FutBinaryFileC_valid

// @f4 0x142a53220
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSFaceGenBinaryFile {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSFaceGenBinaryFile;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSFaceGenBinaryFile(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSFaceGenBinaryFile);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSFaceGenBinaryFile

// @f4 0x142a53230
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSFaceGenBinaryFile {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSFaceGenBinaryFile;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSFaceGenBinaryFile(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSFaceGenBinaryFile);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSFaceGenBinaryFile

// @f4 0x142a53240
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BSFaceGenBinaryFile {
extern unsigned char EmptyIdentifierSC_BSFaceGenBinaryFile[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BSFaceGenBinaryFile()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BSFaceGenBinaryFile, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BSFaceGenBinaryFile

// @f4 0x142bb6f20
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSFaceGenBinaryFile {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSFaceGenBinaryFile()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSFaceGenBinaryFile

// @f4 0x142bb6f30
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSFaceGenBinaryFile {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSFaceGenBinaryFile()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSFaceGenBinaryFile
