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
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/ManagedObject.h"
#include "shared/OwnerStandIn.h"
#include "types/FutBinaryFileC.h"
#include "enums/FutErrorCodeE.h"
#include "types/BSResource_Stream.h"
#include "enums/BSResource.h"
#include "types/BSResourceFaceGenBinaryFile.h"
#include "layout/BSResource_RHandleType_Entry_BSAnimationDBData.h"
#include "layout/BSResource_RHandleType_Entry_NiNode.h"

// @f4 0x140669d20  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BSFaceGenBinaryFile_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x140669d30  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSFaceGenBinaryFile_lambda_3917b636_operator_call {
struct lambda_3917b636 { int aeNewPriority; };   // the members used here

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, layout::BSResource_Entry_NiNode* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BSFaceGenBinaryFile_lambda_3917b636_operator_call(lambda_3917b636* key, layout::BSResource_RHandleType_Entry_NiNode* value) {
    if (value->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, value->pEntry, key->aeNewPriority);
    }
    return false;
}
}   // namespace ns_BSFaceGenBinaryFile_lambda_3917b636_operator_call

// @f4 0x140669d80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSFaceGenBinaryFile_lambda_4b841932_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t NameID_uiFile;
    uint32_t NameID_uiExt;
    uint32_t NameID_uiDir;
    volatile uint32_t Ctrl;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool BSFaceGenBinaryFile_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->Ctrl & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->Ctrl;
    }
    return true;
}
}   // namespace ns_BSFaceGenBinaryFile_lambda_4b841932_operator_call

// @f4 0x140669dd0  shared/facegen/BSFaceGenBinaryFile.cpp:91
namespace ns_BSResourceFaceGenBinaryFile_ctor {
extern const void* const BSResourceFaceGenBinaryFile_vftable[];
extern uint8_t* FutBinaryFileC_ctor(uint8_t*, const void* path);

// src: REASONED invokes the base constructor, installs the class dispatch identified by RTTI, and clears the state.
BSResourceFaceGenBinaryFile* InitializeBSResourceFaceGenBinaryFile(BSResourceFaceGenBinaryFile* fields, const void* aFileType) {
    FutBinaryFileC_ctor(reinterpret_cast<uint8_t*>(fields), aFileType);
    *reinterpret_cast<const void* const**>(fields) = BSResourceFaceGenBinaryFile_vftable;
    fields->pStream = nullptr;
    return fields;
}
}   // namespace ns_BSResourceFaceGenBinaryFile_ctor

// @f4 0x14066a1a0  shared/facegen/BSFaceGenBinaryFile.cpp:157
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
    bool bresult = false;
    void* local = nullptr;
    void* ptr;
    if (other->unk18 >= 0x10) {
        ptr = *reinterpret_cast<void**>(other);
    } else {
        ptr = other;
    }
    if (BSResource_GetOrCreateStream(ptr, &local, 0, 0) == BSResource::EC_NONE) {
        bresult = BSResourceFaceGenBinaryFile_openForRead_BSTSmartPointer(self, other, &local);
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
            delete reinterpret_cast<BSResource::Stream*>(rc);
        }
    }
    return bresult;
}

// @f4 0x14066a250  shared/facegen/BSFaceGenBinaryFile.cpp:173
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
    unsigned __int64 m_uiAbsoluteCurrentPos;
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
        m_uiAbsoluteCurrentPos += uiRead;
        return uiBytes == (unsigned int)uiRead;
    }
};

class _iobuf;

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

// @f4 0x14066a2a0  shared/facegen/BSFaceGenBinaryFile.cpp:187
namespace ns_BSResourceFaceGenBinaryFile_readHeader {
struct std_basic_string_char
{
    char _Bx[16];
    uint64_t _Mysize;
    uint64_t _Myres;
};

void std_basic_string_char_std_char_traits_char_std_allocator_char_assign_basic_string(std_basic_string_char* dst, const void* src, uint64_t off, uint64_t count);
void futSetLastError(int code, std_basic_string_char* s);

class BSResourceNiBinaryStream;
class BSResourceFaceGenBinaryFile
{
public:
    virtual void v0();
    virtual void openForRead();
    virtual void openForOverwrite();
    virtual void openForUpdate();
    virtual void openForAppend();
    virtual void writeHeader();
    virtual bool readHeader(void* buffer, uint32_t a, uint32_t b);
    virtual void write();
    virtual bool Read(void* buffer, uint32_t flag, uint32_t size);
    virtual void seek();
    virtual void Fail();

    char fileName[0x50 - 0x8];   // 0x08
    BSResourceNiBinaryStream* pStream;       // 0x50
};

bool BSResourceFaceGenBinaryFile::readHeader(void* apData, uint32_t auiSize, uint32_t auiNum)
{
    if (pStream)
    {
        bool bresult = Read(apData, 1, auiSize * auiNum);
        if (!bresult)
        {
            std_basic_string_char s;
            s._Myres = 0xf;
            s._Mysize = 0;
            s._Bx[0] = bresult;
            std_basic_string_char_std_char_traits_char_std_allocator_char_assign_basic_string(&s, fileName, 0, (uint64_t)-1);
            futSetLastError(FUTERR_FILE_CORRUPT, &s);
            Fail();
        }
        return bresult;
    }
    return false;
}
}   // namespace ns_BSResourceFaceGenBinaryFile_readHeader

// @f4 0x14066a330  shared/facegen/BSFaceGenBinaryFile.cpp:205
class DispatchInterface_13 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void Seek(int64_t) = 0;
};

uint8_t BSResourceFaceGenBinaryFile_seek(BSResourceFaceGenBinaryFile* self, uint64_t offsetFromBeginning)
{
    const uint64_t value1 = reinterpret_cast<const uint64_t&>(self->pStream);
    if (value1 != 0) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1);
        reinterpret_cast<DispatchInterface_13*>(value1)->Seek(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(offsetFromBeginning))));
        return 1;
    }
    return 0;
}

// @f4 0x14066a360  shared/facegen/BSFaceGenBinaryFile.cpp:216
class DispatchInterface_1a {
public:

    virtual ~DispatchInterface_1a();
};

void BSResourceFaceGenBinaryFile_close(BSResourceFaceGenBinaryFile* self)
{
    const uint64_t value1 = reinterpret_cast<const uint64_t&>(self->pStream);
    if (value1 == 0) {
        reinterpret_cast<uint64_t&>(self->pStream) = 0;
        return;
    }
    delete reinterpret_cast<DispatchInterface_1a*>(value1);
    reinterpret_cast<uint64_t&>(self->pStream) = 0;
}

// @f4 0x14066a390  shared/facegen/BSFaceGenBinaryFile.cpp:225
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* pStream;              // 0x50
};

// True while the attached resource is live.
bool BSResourceFaceGenBinaryFile_valid(Attached12ed* self)
{
    return self->pStream != NULL;
}

// @f4 0x14066a3a0  shared/facegen/BSFaceGenBinaryFile.cpp:230
struct InnerData
{
    uint8_t unk00[0x8];
    int32_t uiTotalSize;
};

struct OuterData
{
    uint8_t unk00[0x10];
    InnerData* spStream;
};

struct TargetStruct
{
    uint8_t unk00[0x50];
    OuterData* pStream;
};

extern "C" int32_t BSResourceFaceGenBinaryFile_GetFileSize(TargetStruct* self)
{
    if (self->pStream != nullptr)
    {
        if (self->pStream->spStream != nullptr)
        {
            return self->pStream->spStream->uiTotalSize;
        }
    }

    return 0;
}

// @f4 0x14066a3c0  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BSFaceGenBinaryFile_lambda_0a8b590b_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x14066a3d0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSFaceGenBinaryFile_lambda_0a8b590b_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, layout::BSResource_Entry_BSAnimationDBData* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BSFaceGenBinaryFile_lambda_0a8b590b_operator_call(uint32_t* key, layout::BSResource_RHandleType_Entry_BSAnimationDBData* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, aHandle->pEntry, *key);
    }
    return false;
}
}   // namespace ns_BSFaceGenBinaryFile_lambda_0a8b590b_operator_call

// @f4 0x14066a460  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSFaceGenBinaryFile_lambda_c1c98d0b_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t NameID_uiFile;
    uint32_t NameID_uiExt;
    uint32_t NameID_uiDir;
    volatile uint32_t Ctrl;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool BSFaceGenBinaryFile_lambda_c1c98d0b_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->Ctrl & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->Ctrl;
    }
    return true;
}
}   // namespace ns_BSFaceGenBinaryFile_lambda_c1c98d0b_operator_call

// @f4 0x14066a4b0  bsmain/BSQueuedResourceCollection.h:251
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

// @f4 0x14066a520  VC/string:188
namespace ns_std_operator_eq_char {
struct std_basic_string_char { char pad00[0x10]; unsigned __int64 _Mysize; };   // the members used here

extern uint32_t std_basic_string_char_std_char_traits_char_std_allocator_char_compare_uint64(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

bool std_operator_eq_char(std_basic_string_char* _Left,char *_Right)
{
  int64_t value2;

  if (*_Right == '\0') {
    value2 = 0;
  }
  else {
    value2 = strlen(_Right);
  }
  int uint = std_basic_string_char_std_char_traits_char_std_allocator_char_compare_uint64((uint64_t)(_Left), (uint64_t)(0), _Left->_Mysize, (uint64_t)(_Right), (uint64_t)(value2));
  return uint == 0;
}
}   // namespace ns_std_operator_eq_char

// @f4 0x14066a570  VC/string:218
namespace ns_std_operator_ne {
// A std::string-like value (VS2012 layout: buffer, then size at 0x10).
struct std_basic_string_char
{
    bool std_operator_ne(const char* text) const; // operator!=

    char   _Bx[0x10]; // 0x00
    size_t _Mysize;         // 0x10
    size_t _Myres;     // 0x18
};

int std_basic_string_char_std_char_traits_char_std_allocator_char_compare_uint64(const std_basic_string_char* string, size_t offset, size_t count, const char* text, size_t length); // compare

bool std_basic_string_char::std_operator_ne(const char* _Right) const
{
    size_t length = *_Right == 0 ? 0 : strlen(_Right);
    return std_basic_string_char_std_char_traits_char_std_allocator_char_compare_uint64(this, 0, _Mysize, _Right, length) != 0;
}
}   // namespace ns_std_operator_ne

// @f4 0x14066a5e0  VC/xutility:2485
extern "C" void* imp_memmove;

extern "C" void* std_Move_char_char_BSFaceGenBinaryFile(void* dst, void* src, void* end)
{
    size_t count = reinterpret_cast<uint8_t*>(src) - reinterpret_cast<uint8_t*>(dst);
    void* result = reinterpret_cast<uint8_t*>(end) + count;
    memmove(end, dst, count);
    return result;
}

// @f4 0x14066a620  VC/xutility:2474
namespace ns_std_Move_char_char_Scalar_ptr_iterator_tag {
extern "C" void* imp_memmove;

extern "C" void* std_Move_char_char_Scalar_ptr_iterator_tag(void* _First, void* _Last, void* _Dest)
{
    size_t count = reinterpret_cast<uint8_t*>(_Last) - reinterpret_cast<uint8_t*>(_First);
    void* result = reinterpret_cast<uint8_t*>(_Dest) + count;
    memmove(_Dest, _First, count);
    return result;
}
}   // namespace ns_std_Move_char_char_Scalar_ptr_iterator_tag

// @f4 0x14066a6b0  VC/vector:1557
void* std_vector_char_std_allocator_char_Umove_char(void* unused, char* first, char* last, char* dest)
{
    size_t n = last - first;
    return (char*)memmove(dest, first, n) + n;
}

// @f4 0x14066a720  VC/xmemory:458
char* std_Uninit_move_char_char_char(const char* begin, const char* end, char* destination) {
    size_t count = end - begin;
    return (char*)memmove(destination, begin, count) + count;
}

// @f4 0x14066a790  VC/xmemory:471
char* std_Uninitialized_move_char_char_std_Wrap_alloc_std_allocator_char(const char* begin, const char* end, char* destination) {
    size_t count = end - begin;
    return (char*)memmove(destination, begin, count) + count;
}

// @f4 0x14066a8b0  VC/xstring:733
namespace ns_std_basic_string_char_std_char_traits_char_std_allocator_char_ctor_BSFaceGenBinaryFile {
struct std_basic_string_char
{
    enum { InlineCapacity = 15 };
    union
    {
        char inlineText[InlineCapacity + 1];
        char* heapText;
    };
    size_t _Mysize;
    size_t _Myres;
};

std_basic_string_char& std_basic_string_char_std_char_traits_char_std_allocator_char_assign_basic_string(std_basic_string_char* destination, const std_basic_string_char& source,
                            size_t offset, size_t count);

std_basic_string_char* std_basic_string_char_std_char_traits_char_std_allocator_char_ctor_BSFaceGenBinaryFile(std_basic_string_char* destination, const std_basic_string_char& _Right)
{
    destination->_Myres = std_basic_string_char::InlineCapacity;
    destination->_Mysize = 0;
    destination->inlineText[0] = '\0';
    std_basic_string_char_std_char_traits_char_std_allocator_char_assign_basic_string(destination, _Right, 0, static_cast<size_t>(-1));
    return destination;
}
}   // namespace ns_std_basic_string_char_std_char_traits_char_std_allocator_char_ctor_BSFaceGenBinaryFile

// @f4 0x14066a8f0  VC/vector:720
struct ByteVector
{
    ByteVector* std_vector_char_std_allocator_char_ctor_BSFaceGenBinaryFile(const ByteVector* other);
    bool std_vector_char_std_allocator_char_Buy(uint64_t count) throw();

    char* _Myfirst;        // 0x00
    char* _Mylast;         // 0x08
    char* _Myend;          // 0x10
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
    _Myfirst = 0;
    _Mylast = 0;
    _Myend = 0;
    if (std_vector_char_std_allocator_char_Buy(other->_Mylast - other->_Myfirst))
    {
        _Mylast = UninitializedCopy(ConstIterator(other->_Myfirst), ConstIterator(other->_Mylast), _Myfirst);
    }
    return this;
}

// @f4 0x14066a960  VC/vector:695
namespace ns_std_vector_char_std_allocator_char_ctor_uint64 {
struct Object
{
	char* _Myfirst;
	char* _Mylast;
	char* _Myend;
};
void std_vector_char_std_allocator_char_resize(Object* apThis, unsigned __int64);

Object* std_vector_char_std_allocator_char_ctor_uint64(Object* apThis, unsigned __int64 _Count)
{
	apThis->_Myfirst = 0;
	apThis->_Mylast = 0;
	apThis->_Myend = 0;
	std_vector_char_std_allocator_char_resize(apThis, _Count);
	return apThis;
}
}   // namespace ns_std_vector_char_std_allocator_char_ctor_uint64

// @f4 0x14066a990  VC/vector:899
namespace ns_std_vector_char_std_allocator_char_dtor_BSFaceGenBinaryFile {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);

namespace std {
struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};
}

struct std_vector_char : public std::_Container_base0 {
    void* _Myfirst;
    void* _Mylast;
    void* _Myend;

    void std_vector_char_std_allocator_char_dtor_BSFaceGenBinaryFile();
};

void std_vector_char::std_vector_char_std_allocator_char_dtor_BSFaceGenBinaryFile()
{
    if (_Myfirst)
    {
        _Orphan_all();
        void* block = _Myfirst;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(block, false);
        _Myfirst = 0;
        _Mylast = 0;
        _Myend = 0;
    }
}
}   // namespace ns_std_vector_char_std_allocator_char_dtor_BSFaceGenBinaryFile

// @f4 0x14066aa00  shared/facegen/BSFaceGenBinaryFile.h:31
namespace ns_BSResourceFaceGenBinaryFile_dtor {
extern "C" void* BSResourceFaceGenBinaryFile_vftable;
extern "C" void FutBinaryFileC_dtor(void* self);

class BSResourceNiBinaryStream;
struct BSResourceFaceGenBinaryFile {
    void* vtable;
    uint8_t unk08[0x48];
    BSResourceNiBinaryStream* pStream;
};

extern "C" void BSResourceFaceGenBinaryFile_dtor(BSResourceFaceGenBinaryFile* self)
{
    self->vtable = &BSResourceFaceGenBinaryFile_vftable;
    void* p = self->pStream;
    if (p != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(p);
        typedef void (*Fn)(void*, int);
        reinterpret_cast<Fn>(vtbl[0])(p, 1);
    }
    self->pStream = nullptr;
    FutBinaryFileC_dtor(self);
}
}   // namespace ns_BSResourceFaceGenBinaryFile_dtor

// @f4 0x14066aa40  facegen/binaryFile.hpp:55
namespace ns_FutBinaryFileC_dtor {
struct std_basic_string_char {
    union {
        char buffer[16];
        char* pointer;
    };
    uint64_t _Mysize;
    uint64_t _Myres;
};

struct FutBinaryFileC {
    void** vtable;
    std_basic_string_char m_fname;
    std_basic_string_char fileId;
};

void FutBinaryFileC_close(FutBinaryFileC* object);
void MemoryManager_UpdateInitState(void* pool, void* flag);
void MemoryManager_Deallocate(void* pool, void* block, int alignment);

extern void* FutBinaryFileC_vftable[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

// Destructor: runs the base destructor body, then releases and empties both string members.
void FutBinaryFileC_dtor(FutBinaryFileC* object)
{
    object->vtable = FutBinaryFileC_vftable;
    FutBinaryFileC_close(object);
    if (object->fileId._Myres >= 0x10) {
        char* heap = object->fileId.pointer;
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, heap, 0);
    }
    object->fileId._Myres = 0xf;
    object->fileId._Mysize = 0;
    object->fileId.buffer[0] = 0;
    if (object->m_fname._Myres >= 0x10) {
        char* heap = object->m_fname.pointer;
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, heap, 0);
    }
    object->m_fname._Myres = 0xf;
    object->m_fname._Mysize = 0;
    object->m_fname.buffer[0] = 0;
}
}   // namespace ns_FutBinaryFileC_dtor

// @f4 0x14066ab10  VC/xstring:970
namespace ns_std_basic_string_operator_assign_BSFaceGenBinaryFile {
uint64_t std_basic_string_char_std_char_traits_char_std_allocator_char_assign_basic_string(uint64_t, uint64_t, uint32_t, uint64_t);

uint64_t std_basic_string_operator_assign_BSFaceGenBinaryFile(uint64_t self, uint64_t _Right, uint64_t arg3, uint64_t arg4)
{
    if (self == _Right) {
        return self;
    }
    std_basic_string_char_std_char_traits_char_std_allocator_char_assign_basic_string(self, _Right, 0, (arg4 | 0xffffffffffffffffULL));
    return self;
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

struct BSResourceNiBinaryStream {
    virtual ~BSResourceNiBinaryStream();
};

class _iobuf;
struct BSResourceFaceGenBinaryFile {
    virtual void vfn0();
    void* unk08;
    void* unk10;
    void* m_fname__Mysize;
    void* m_fname__Myres;
    void* unk28;
    void* unk30;
    void* fileId__Mysize;
    void* fileId__Myres;
    _iobuf* fptr;
    BSResourceNiBinaryStream* pStream;

    BSResourceFaceGenBinaryFile(int flags);
};

// src: RTTI vtable and type descriptor for BSResourceFaceGenBinaryFile in the executable
BSResourceFaceGenBinaryFile::BSResourceFaceGenBinaryFile(int flags) {
    if (pStream) {
        delete pStream;
    }
    pStream = nullptr;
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

// @f4 0x14066acf0  shared/facegen/BSFaceGenBinaryFile.cpp:40
struct ObjectInterface
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual uint64_t DoRead(void* source, uint32_t expected);
};

struct NiBinaryStream : ObjectInterface
{
    uint64_t m_uiAbsoluteCurrentPos;
};

bool BSFaceGenUtils_Read(NiBinaryStream& object, void* source, uint32_t size, uint32_t count)
{
    uint32_t itoRead = size * count;
    uint64_t added;
    uint64_t compared;
    if (size == 1 || size == 2 || size == 4)
    {
        added = object.DoRead(source, itoRead);
        compared = added;
    }
    else
    {
        added = object.DoRead(source, itoRead);
        compared = (uint32_t)added;
    }
    object.m_uiAbsoluteCurrentPos += added;
    return itoRead == (uint32_t)compared;
}

// @f4 0x14066ad50  VC/vector:1459
namespace ns_std_vector_char_std_allocator_char_Buy {
struct std_vector_char
{
    void* _Myfirst;
    void* _Mylast;
    void* _Myend;
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

extern "C" void MemoryManager_UpdateInitState(void* allocator, int* lockState);
extern "C" void* MemoryManager_Allocate(void* manager, size_t count, unsigned int itemSize, bool aligned);

namespace std {
    __declspec(dllimport, noreturn) void _Xlength_error(const char* message);
    __declspec(dllimport, noreturn) void _Xbad_alloc();
}

bool std_vector_char_std_allocator_char_Buy(std_vector_char* vector, size_t _Capacity)
{
    vector->_Myfirst = 0;
    vector->_Mylast = 0;
    vector->_Myend = 0;

    if (_Capacity == 0)
        return false;

    if (_Capacity > (size_t)-1)
        std::_Xlength_error("vector<T> too long");

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, _Capacity, 0, false);
    if (memory != 0)
    {
        vector->_Myfirst = memory;
        vector->_Mylast = memory;
        vector->_Myend = (char*)memory + _Capacity;
        return true;
    }

    std::_Xbad_alloc();
}
}   // namespace ns_std_vector_char_std_allocator_char_Buy

// @f4 0x14066ae10  VC/xutility:2684
uint64_t memset_2(uint64_t, int32_t, uint64_t);

uint64_t std_Fill_n_char(uint64_t _Dest, uint64_t _Count, uint64_t _Val)
{
    memset_2(_Dest, static_cast<int32_t>(static_cast<int8_t>(static_cast<uint8_t>(_Val))), _Count);
    return _Dest + _Count;
}

// @f4 0x14066afa0  VC/vector:1525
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

// @f4 0x14066b020  VC/vector:1535
namespace ns_std_vector_char_std_allocator_char_Tidy_BSFaceGenBinaryFile {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);

extern "C" void* imp_Orphan_all_Container_base0_std_QEAAXXZ;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct std_vector_char {
    void* _Myfirst;
    void* _Mylast;
    void* _Myend;
};

extern "C" void std_vector_char_std_allocator_char_Tidy_BSFaceGenBinaryFile(std_vector_char* self)
{
    if (self->_Myfirst == nullptr) {
        return;
    }
    ((void(*)(void*))imp_Orphan_all_Container_base0_std_QEAAXXZ)(self);
    void* ptr = self->_Myfirst;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, false);
    self->_Myfirst = nullptr;
    self->_Mylast = nullptr;
    self->_Myend = nullptr;
}
}   // namespace ns_std_vector_char_std_allocator_char_Tidy_BSFaceGenBinaryFile

// @f4 0x14066b0a0  VC/vector:1666
// std_vector_char_std_allocator_char_Xlen: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_char_std_allocator_char_Xlen()
{
    std::_Xlength_error("vector<T> too long");
}

// @f4 0x14066b110  VC/vector:1413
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
struct std_vector_char : std::_Container_base0
{
	void** _Myfirst;  // 00
	void** _Mylast;   // 08
	void** _Myend;    // 10

	void std_vector_char_std_allocator_char_clear();
};

// Empties the vector the way the runtime's vector::clear does: orphans the iterators, then last = first.
void std_vector_char::std_vector_char_std_allocator_char_clear()
{
	_Orphan_all();
	_Mylast = _Myfirst;
}
}   // namespace ns_std_vector_char_std_allocator_char_clear

// @f4 0x14066b130  VC/xstring:2138
namespace ns_std_basic_string_char_std_char_traits_char_std_allocator_char_compare_BSFaceGenBinaryFile {
// Forwards the string and its length.  src: traced callee
extern "C" void std_basic_string_char_std_char_traits_char_std_allocator_char_compare_uint64(void* self, int iMode, void* pField10,
                              const char* pString, size_t uLength);

// The object holding the target field.  src: reasoned name
struct Self {
    uint8_t m_pad00[0x10];
    void* _Mysize;   // +0x10
};

// Forwards the string with its length.  src: reasoned name
void std_basic_string_char_std_char_traits_char_std_allocator_char_compare_BSFaceGenBinaryFile(Self* self, const char* _Ptr)
{
    size_t uLength;

    if (_Ptr[0] == 0)
        uLength = 0;
    else
        uLength = strlen(_Ptr);

    std_basic_string_char_std_char_traits_char_std_allocator_char_compare_uint64(self, 0, self->_Mysize, _Ptr, uLength);
}
}   // namespace ns_std_basic_string_char_std_char_traits_char_std_allocator_char_compare_BSFaceGenBinaryFile

// @f4 0x14066b170  VC/xstring:2151
namespace ns_std_basic_string_char_std_char_traits_char_std_allocator_char_compare_uint64 {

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
        char _Bx[16];
        size_t _Mysize;
        size_t _Myres;
    };
}

// src: PC_PDB_2019 0x14066b170
int std::basic_string<char, std::char_traits<char>, std::allocator<char> >::compare(
    size_t _Off, size_t _N0, const char* _Ptr, size_t _Count) const
{
    size_t mysize = this->_Mysize;
    if (mysize < _Off)
        std::_Xout_of_range("invalid string position");

    if (mysize - _Off < _N0)
        _N0 = mysize - _Off;

    const char* data = this->_Myres < 16 ? this->_Bx : *reinterpret_cast<char* const*>(this->_Bx);
    size_t n = _N0 < _Count ? _N0 : _Count;

    size_t ans = n == 0 ? 0 : memcmp_2(data + _Off, _Ptr, n);
    return ans != 0 ? static_cast<int>(ans) : (_N0 < _Count ? -1 : (_N0 == _Count ? 0 : 1));
}
}   // namespace ns_std_basic_string_char_std_char_traits_char_std_allocator_char_compare_uint64

// @f4 0x14066b250  VC/vector:1381
namespace ns_std_vector_char_std_allocator_char_erase {
// std::_Container_base0 is the empty base of MSVC's non-debug STL containers.
// Declaring it dllimport keeps the _Orphan_all call that invalidates iterators.
namespace std {
    struct __declspec(dllimport) _Container_base0 {
        void _Orphan_all();
    };
}

// A one-pointer iterator, as returned by vector::erase.
struct Iter { char* _Ptr; };

// The two live pointers of the byte vector: first element and one-past-the-last.
struct std_vector_char : std::_Container_base0 {
    char* _Myfirst;
    char* _Mylast;
};

// src: reasoned name; this is the release-mode std::vector<char>::erase(first, last)
// body: erase everything, else copy the tail down over the hole, and hand the
// returned iterator back through ret.
Iter* std_vector_char_std_allocator_char_erase(std_vector_char* v, Iter* ret, Iter _First_arg, Iter _Last_arg)
{
    char* f = _First_arg._Ptr;
    char* l = _Last_arg._Ptr;
    if (f == v->_Myfirst && l == v->_Mylast) {
        v->_Orphan_all();
        v->_Mylast = v->_Myfirst;
    } else if (f != l) {
        size_t count = (size_t)(v->_Mylast - l);
        memmove(f, l, count);
        v->_Mylast = f + count;
    }
    ret->_Ptr = _First_arg._Ptr;
    return ret;
}
}   // namespace ns_std_vector_char_std_allocator_char_erase

// @f4 0x14066b430  facegen/binaryFile.hpp:76
namespace ns_FutBinaryFileC_valid {
// FutBinaryFileC_valid: whether the pointer at +0x48 is set.
// src: reasoned (name unknown)
class _iobuf;
struct FutBinaryFileC {
    uint64_t unk00;  // 00
    uint64_t m_fname__Bx__Ptr;  // 08
    uint64_t unk10;  // 10
    uint64_t m_fname__Mysize;  // 18
    uint64_t m_fname__Myres;  // 20
    uint64_t fileId__Bx__Ptr;  // 28
    uint64_t unk30;  // 30
    uint64_t fileId__Mysize;  // 38
    uint64_t fileId__Myres;  // 40
    _iobuf*    fptr;  // 48

    bool FutBinaryFileC_valid();
};

bool FutBinaryFileC::FutBinaryFileC_valid()
{
    return fptr != 0;
}
}   // namespace ns_FutBinaryFileC_valid

// @f4 0x142a53220  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSFaceGenBinaryFile {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSFaceGenBinaryFile;
void* atexit_atonexit(void*);

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSFaceGenBinaryFile(void) {
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSFaceGenBinaryFile);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSFaceGenBinaryFile

// @f4 0x142a53230  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSFaceGenBinaryFile;
void* atexit_atonexit(void*);

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSFaceGenBinaryFile(void) {
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSFaceGenBinaryFile);
}

// @f4 0x142a53240  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BSFaceGenBinaryFile[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BSFaceGenBinaryFile()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BSFaceGenBinaryFile, 0);
}

// @f4 0x142bb6f20
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BS...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSFaceGenBinaryFile()
{
}

// @f4 0x142bb6f30
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSFaceGenBinaryFile {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSMo...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSFaceGenBinaryFile()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSFaceGenBinaryFile
