// Functions of Havok/common/serialize/data/util/hkDataObjectToNative in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include "hkPlanarPrelude.h"

// @f4 0x141939870
namespace ns_hkDataObjectToNative_findClassOf {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class hkClass;

class hkDataObjectImpl
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual const hkClass* unknown010();
};

class hkDataObject
{
public:
    hkDataObjectImpl* unknown000;
};

class hkClass
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual const char* unknown010() const;
};

class hkClassNameRegistry
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual const hkClass* unknown028(const char* name) const;
};

class hkDataObjectToNative
{
public:
    const hkClassNameRegistry* classReg;
    uint32_t allocatedOnHeap;
    uint8_t unknown00c[0x4];

    const hkClass* findClassOf(const hkDataObject& obj);
};

const hkClass* hkDataObjectToNative_findClassOf(hkDataObjectToNative* object, const hkDataObject& obj)
{
    const hkClass* dataClass = obj.unknown000->unknown010();
    const char* className = dataClass->unknown010();
    return object->classReg->unknown028(className);
}
}   // namespace ns_hkDataObjectToNative_findClassOf

// @f4 0x14193b260
namespace ns_hkDataObjectToNative_fillNativeEnumMember {
struct hkResult
{
    int m_enum;
};

struct hkClassEnum;
struct hkCustomAttributes;
struct hkDataObjectImpl;
struct _hkDataObject_MemberHandle;

struct hkClass
{
    uint8_t pad0[0x50];
    unsigned int m_flags;
    int m_describedVersion;
};

struct hkClassMember
{
    const char* m_name;
    const hkClass* m_class;
    const hkClassEnum* m_enum;
    uint8_t m_type;
    uint8_t m_subtype;
    uint16_t m_cArraySize;
    uint16_t m_flags;
    uint16_t m_offset;
    const hkCustomAttributes* m_attributes;
};

struct hkDataObject_Value
{
    hkDataObjectImpl* m_impl;
    const _hkDataObject_MemberHandle* m_handle;
};

struct hkDataObjectImplVtbl
{
    uint8_t pad0[0x60];
    int (*vf60)(const hkDataObjectImpl* impl, const _hkDataObject_MemberHandle* handle);
};

struct hkDataObjectImpl
{
    const hkDataObjectImplVtbl* m_vtbl;
};

void hkClassMember_setEnumValue(const hkClassMember* member, void* address, int value);

class hkDataObjectToNative
{
public:
    hkResult fillNativeEnumMember(void* address, hkClassMember const& member, hkDataObject_Value const& value, hkClass const& klass);
};

// src: PC_PDB_2019 0x14193b260
hkResult hkDataObjectToNative::fillNativeEnumMember(void* address, hkClassMember const& member, hkDataObject_Value const& value, hkClass const& klass)
{
    unsigned int type = member.m_type;
    if (type != 0x18 && type != 0x1f)
    {
        hkResult result;
        result.m_enum = 1;
        return result;
    }
    if (member.m_enum != 0)
    {
        int enumValue = value.m_impl->m_vtbl->vf60(value.m_impl, value.m_handle);
        hkClassMember_setEnumValue(&member, address, enumValue);
    }
    hkResult result;
    result.m_enum = 0;
    return result;
}
}   // namespace ns_hkDataObjectToNative_fillNativeEnumMember

// @f4 0x14193b3f0
namespace ns_canFastCopy {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

uint32_t canFastCopy(uint32_t type)
{
    uint32_t value = type - 1;
    if (value <= 0x11 || type == 0x1e)
        return 1;
    return 0;
}
}   // namespace ns_canFastCopy

// @f4 0x14193b410
namespace ns_hkMemoryAllocator_blockAlloc_char {
struct vc0 {
    virtual void s0();
    virtual void s1();
};


void hkMemoryAllocator_blockAlloc_char(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s1();
    return;
}
}   // namespace ns_hkMemoryAllocator_blockAlloc_char

// @f4 0x14193b420
namespace ns_hkMemoryAllocator_bufAlloc_signed_char {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hkMemoryAllocator {
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual signed char* unknown018(int& count);
};

signed char* hkMemoryAllocator_bufAlloc_signed_char(hkMemoryAllocator* object, int& size)
{
    int count = size;
    signed char* result = object->unknown018(count);
    size = count;
    return result;
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_signed_char

// @f4 0x14193b450
namespace ns_hkMemoryAllocator_bufAlloc_char_hkDataObjectToNative {
struct Allocator {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* allocate(uint32_t* size);
};

void* hkMemoryAllocator_bufAlloc_char_hkDataObjectToNative(Allocator* allocator, uint32_t* size)
{
    uint32_t bytes = *size << 3;
    void* result = allocator->allocate(&bytes);
    *size = (int)bytes / 8;
    return result;
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_char_hkDataObjectToNative

// @f4 0x14193b490
namespace ns_hkMemoryAllocator_bufAlloc_void {
struct Allocator {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* allocate(uint32_t* size);
};

void* hkMemoryAllocator_bufAlloc_void(Allocator* allocator, uint32_t* size)
{
    uint32_t bytes = *size << 3;
    void* result = allocator->allocate(&bytes);
    *size = (int)bytes / 8;
    return result;
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_void

// @f4 0x14193b4d0
namespace ns_hkMemoryAllocator_bufAlloc_hkVariant {
// src: PC_PDB_2019 0x14193b4d0
// hkMemoryAllocator::_bufAlloc<hkVariant>: asks the allocator's virtual slot 3 for room for the requested number of
// 16-byte elements and writes back how many fit.
void* hkMemoryAllocator_bufAlloc_hkVariant(void* self, int& reqNumInOut)
{
    int n = reqNumInOut * 16;
    void** vtbl = *(void***)self;
    void* p = ((void* (*)(void*, int&))vtbl[3])(self, n);
    reqNumInOut = n / 16;
    return p;
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_hkVariant

// @f4 0x14193b510
namespace ns_hkMemoryAllocator_bufAlloc_hkBool {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hkMemoryAllocator {
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual signed char* unknown018(int& count);
};

signed char* hkMemoryAllocator_bufAlloc_hkBool(hkMemoryAllocator* object, int& size)
{
    int count = size;
    signed char* result = object->unknown018(count);
    size = count;
    return result;
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_hkBool

// @f4 0x14193b540
namespace ns_hkMemoryAllocator_bufAlloc_hkHalf {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkMemoryAllocator
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void* unknown018(int& n);
};

unsigned short* hkMemoryAllocator_bufAlloc_hkHalf(hkMemoryAllocator* object, int& reqNumInOut)
{
    int n = reqNumInOut + reqNumInOut;
    void* result = object->unknown018(n);
    reqNumInOut = n / 2;
    return (unsigned short*)result;
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_hkHalf

// @f4 0x14193b580
namespace ns_hkMemoryAllocator_bufAlloc_hkMatrix3f {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hkMatrix3f
{
    uint8_t unknown000[0x30];
};

struct hkMemoryAllocator
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void* unknown018(int& size);
};

hkMatrix3f* hkMemoryAllocator_bufAlloc_hkMatrix3f(hkMemoryAllocator* object, int& size)
{
    int bytes = size * 3;
    bytes <<= 4;
    void* memory = object->unknown018(bytes);
    int divisor = 0x2aaaaaab;
    int count = bytes / divisor;
    count = (count >> 3) + ((count >> 3) >> 31);
    size = bytes / 48;
    return static_cast<hkMatrix3f*>(memory);
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_hkMatrix3f

// @f4 0x14193b5d0
namespace ns_hkMemoryAllocator_bufAlloc_hkMatrix4f {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkaSkeletonMapperData {
    struct SimpleMapping {
        uint8_t unknown000[1];
    };
};

struct hkMemoryAllocator {
    virtual void* unknown000(unsigned int);
    virtual void* unknown008(int);
    virtual void unknown010(void*, int);
    virtual void* unknown018(int&);
    virtual void unknown020(void*, int);
    virtual void* unknown028(void*, int, int&);
    virtual void unknown030(void**, int, int);
    virtual void unknown038(void**, int, int);
    virtual void unknown040(void*);
    virtual int unknown048(const void*, int);
    virtual void unknown050();
    virtual void* unknown058();
};

hkaSkeletonMapperData::SimpleMapping* hkMemoryAllocator_bufAlloc_hkMatrix4f(hkMemoryAllocator* object, int& reqNumInOut)
{
    int n = reqNumInOut * 64;
    void* memory = object->unknown018(n);
    reqNumInOut = n / 64;
    return (hkaSkeletonMapperData::SimpleMapping*)memory;
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_hkMatrix4f

// @f4 0x14193b610
namespace ns_hkMemoryAllocator_bufAlloc_hkQuaternionf {
class hkMemoryAllocator {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void* bufAlloc(int& reqNumBytesInOut);   // src: reasoned (slot 3)

    template <class T> T* _bufAlloc(int& numElemsInOut);
};

struct hkQuaternionf {
    float v[4];
};

// src: PC_PDB_2019 0x14193b610
template <class T>
T* hkMemoryAllocator::_bufAlloc(int& numElemsInOut)
{
    int numBytes = numElemsInOut * (int)sizeof(T);
    T* p = (T*)bufAlloc(numBytes);
    numElemsInOut = numBytes / (int)sizeof(T);
    return p;
}

template hkQuaternionf* hkMemoryAllocator::_bufAlloc<hkQuaternionf>(int&);
}   // namespace ns_hkMemoryAllocator_bufAlloc_hkQuaternionf

// @f4 0x14193b650
namespace ns_hkMemoryAllocator_bufAlloc_hkRotationf {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hkMatrix3f
{
    uint8_t unknown000[0x30];
};

struct hkMemoryAllocator
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void* unknown018(int& size);
};

hkMatrix3f* hkMemoryAllocator_bufAlloc_hkRotationf(hkMemoryAllocator* object, int& size)
{
    int bytes = size * 3;
    bytes <<= 4;
    void* memory = object->unknown018(bytes);
    int divisor = 0x2aaaaaab;
    int count = bytes / divisor;
    count = (count >> 3) + ((count >> 3) >> 31);
    size = bytes / 48;
    return static_cast<hkMatrix3f*>(memory);
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_hkRotationf

// @f4 0x14193b6a0
namespace ns_hkMemoryAllocator_bufAlloc_hkStringPtr {
struct Allocator {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* allocate(uint32_t* size);
};

void* hkMemoryAllocator_bufAlloc_hkStringPtr(Allocator* allocator, uint32_t* size)
{
    uint32_t bytes = *size << 3;
    void* result = allocator->allocate(&bytes);
    *size = (int)bytes / 8;
    return result;
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_hkStringPtr

// @f4 0x14193b6e0
namespace ns_hkMemoryAllocator_bufAlloc_hkTransformf {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkaSkeletonMapperData {
    struct SimpleMapping {
        uint8_t unknown000[1];
    };
};

struct hkMemoryAllocator {
    virtual void* unknown000(unsigned int);
    virtual void* unknown008(int);
    virtual void unknown010(void*, int);
    virtual void* unknown018(int&);
    virtual void unknown020(void*, int);
    virtual void* unknown028(void*, int, int&);
    virtual void unknown030(void**, int, int);
    virtual void unknown038(void**, int, int);
    virtual void unknown040(void*);
    virtual int unknown048(const void*, int);
    virtual void unknown050();
    virtual void* unknown058();
};

hkaSkeletonMapperData::SimpleMapping* hkMemoryAllocator_bufAlloc_hkTransformf(hkMemoryAllocator* object, int& reqNumInOut)
{
    int n = reqNumInOut * 64;
    void* memory = object->unknown018(n);
    reqNumInOut = n / 64;
    return (hkaSkeletonMapperData::SimpleMapping*)memory;
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_hkTransformf

// @f4 0x14193b720
namespace ns_hkMemoryAllocator_bufAlloc_int64 {
struct Allocator {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* allocate(uint32_t* size);
};

void* hkMemoryAllocator_bufAlloc_int64(Allocator* allocator, uint32_t* size)
{
    uint32_t bytes = *size << 3;
    void* result = allocator->allocate(&bytes);
    *size = (int)bytes / 8;
    return result;
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_int64

// @f4 0x14193c090
namespace ns_hkMemHeapBlockAlloc_char {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkMemHeapBlockAlloc_char(uint32_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1));
  return;
}
}   // namespace ns_hkMemHeapBlockAlloc_char

// @f4 0x14193c0c0
namespace ns_hkMemHeapBufAlloc_signed_char {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern void* (*imp_TlsGetValue)(uint32_t index);

struct ThreadContext
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual uint32_t unk18(uint32_t* value) = 0;
};

struct ThreadLocalData
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    ThreadContext* context;
};

uint32_t hkMemHeapBufAlloc_signed_char(uint32_t* value)
{
    ThreadLocalData* tls = (ThreadLocalData*)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
    ThreadContext* context = tls->context;

    uint32_t local = *value;
    uint32_t result = context->unk18(&local);
    *value = local;
    return result;
}
}   // namespace ns_hkMemHeapBufAlloc_signed_char

// @f4 0x14193c100
namespace ns_hkMemHeapBufAlloc_char_hkDataObjectToNative {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern void* (*imp_TlsGetValue)(uint32_t index);

struct ThreadContext
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual uint32_t unk18(uint32_t* value) = 0;
};

struct ThreadLocalData
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    ThreadContext* context;
};

uint32_t hkMemHeapBufAlloc_char_hkDataObjectToNative(uint32_t* value)
{
    ThreadLocalData* tls = (ThreadLocalData*)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
    ThreadContext* context = tls->context;

    uint32_t local = *value;
    uint32_t result = context->unk18(&local);
    *value = local;
    return result;
}
}   // namespace ns_hkMemHeapBufAlloc_char_hkDataObjectToNative

// @f4 0x14193c140
namespace ns_hkMemHeapBufAlloc_unsigned_char {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern void* (*imp_TlsGetValue)(uint32_t index);

struct ThreadContext
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual uint32_t unk18(uint32_t* value) = 0;
};

struct ThreadLocalData
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    ThreadContext* context;
};

uint32_t hkMemHeapBufAlloc_unsigned_char(uint32_t* value)
{
    ThreadLocalData* tls = (ThreadLocalData*)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
    ThreadContext* context = tls->context;

    uint32_t local = *value;
    uint32_t result = context->unk18(&local);
    *value = local;
    return result;
}
}   // namespace ns_hkMemHeapBufAlloc_unsigned_char

// @f4 0x14193c180
namespace ns_hkMemHeapBufAlloc_short {
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

class MemHeap
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void* unknown018(int* size);
};

struct ThreadData
{
    uint8_t unknown000[0x58];
    MemHeap* heap;
};

short* hkMemHeapBufAlloc_short(int& count)
{
    int size;
    ThreadData* threadData = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int* sizePtr = &size;
    MemHeap* heap = threadData->heap;
    size = count + count;
    void* result = heap->unknown018(sizePtr);
    count = size / 2;
    return (short*)result;
}
}   // namespace ns_hkMemHeapBufAlloc_short

// @f4 0x14193c1d0
namespace ns_hkMemHeapBufAlloc_unsigned_short {
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

class MemHeap
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void* unknown018(int* size);
};

struct ThreadData
{
    uint8_t unknown000[0x58];
    MemHeap* heap;
};

short* hkMemHeapBufAlloc_unsigned_short(int& count)
{
    int size;
    ThreadData* threadData = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int* sizePtr = &size;
    MemHeap* heap = threadData->heap;
    size = count + count;
    void* result = heap->unknown018(sizePtr);
    count = size / 2;
    return (short*)result;
}
}   // namespace ns_hkMemHeapBufAlloc_unsigned_short

// @f4 0x14193c220
namespace ns_hkMemHeapBufAlloc_int {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern void* (*imp_TlsGetValue)(uint32_t index);

struct Object
{
    int32_t count;
};

struct Allocator
{
    virtual void* unk00() = 0;
    virtual void* unk08() = 0;
    virtual void* unk10() = 0;
    virtual void* unk18(int32_t& size) = 0;
};

struct ThreadStorage
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    Allocator* allocator;
};

void* hkMemHeapBufAlloc_int(Object* buffer)
{
    ThreadStorage* storage = (ThreadStorage*)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t byteSize;
    int32_t* sizePtr = &byteSize;
    Allocator* allocator = storage->allocator;
    *sizePtr = buffer->count * 4;
    void* memory = allocator->unk18(byteSize);
    buffer->count = byteSize / 4;
    return memory;
}
}   // namespace ns_hkMemHeapBufAlloc_int

// @f4 0x14193c270
namespace ns_hkMemHeapBufAlloc_unsigned_int {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern int hkMemoryRouter_s_memoryRouter;

class hkLifoAllocator
{
public:
    void* m_unknown00;
    void* m_unknown08;
    int m_slabSize;
    char m_pad14[4];
    char* m_cur;
    char* m_end;
};

class hkMemoryAllocator
{
public:
    virtual void* allocatorFn0();
    virtual void* allocatorFn1();
    virtual void* allocatorFn2();
    virtual void* bufAlloc(int& numBytes);
};

class hkThreadMemory
{
public:
    hkLifoAllocator m_stack;
    void* m_unknown28;
    void* m_unknown30;
    void* m_unknown38;
    void* m_unknown40;
    void* m_unknown48;
    void* m_unknown50;
    hkMemoryAllocator* m_heapAllocator;
};

template <typename T>
T* hkMemHeapBufAlloc(int& reqInOut);

// src: PC_PDB_2019 0x14193c270
template <>
unsigned int* hkMemHeapBufAlloc<unsigned int>(int& reqInOut)
{
    hkThreadMemory* threadMemory = (hkThreadMemory*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    hkMemoryAllocator* allocator = threadMemory->m_heapAllocator;
    int numBytes = reqInOut * (int)sizeof(unsigned int);
    unsigned int* buffer = (unsigned int*)allocator->bufAlloc(numBytes);
    reqInOut = numBytes / (int)sizeof(unsigned int);
    return buffer;
}
}   // namespace ns_hkMemHeapBufAlloc_unsigned_int

// @f4 0x14193c2c0
namespace ns_hkMemHeapBufAlloc_float {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter::s_memoryRouter (TLS index)

// src: Havok SDK (hkMemoryAllocator virtual order)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

// src: PC_PDB_2019 0x14193c2c0
template <typename T>
T* hkMemHeapBufAlloc(int& reqInOut);

template <>
float* hkMemHeapBufAlloc<float>(int& reqInOut)
{
    hkMemoryAllocator& heap = hkMemoryRouter::getInstance().heap();
    int numBytes = reqInOut * (int)sizeof(float);
    void* p = heap.bufAlloc(numBytes);
    reqInOut = numBytes / (int)sizeof(float);
    return (float*)p;
}
}   // namespace ns_hkMemHeapBufAlloc_float

// @f4 0x14193c310
namespace ns_hkMemHeapBufAlloc_char_hkDataObjectToNative_2 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ThreadData {
    uint8_t unknown000[0x58];
    void* heap;
};

struct Allocator {
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void* unknown018(int* size);
};

char** hkMemHeapBufAlloc_char_hkDataObjectToNative_2(int& reqInOut)
{
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Allocator* allocator = (Allocator*)data->heap;
    int bytes = reqInOut << 3;
    void* block = allocator->unknown018(&bytes);
    reqInOut = bytes / 8;
    return (char**)block;
}
}   // namespace ns_hkMemHeapBufAlloc_char_hkDataObjectToNative_2

// @f4 0x14193c360
namespace ns_hkMemHeapBufAlloc_void {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ThreadData {
    uint8_t unknown000[0x58];
    void* heap;
};

struct Allocator {
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void* unknown018(int* size);
};

char** hkMemHeapBufAlloc_void(int& reqInOut)
{
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Allocator* allocator = (Allocator*)data->heap;
    int bytes = reqInOut << 3;
    void* block = allocator->unknown018(&bytes);
    reqInOut = bytes / 8;
    return (char**)block;
}
}   // namespace ns_hkMemHeapBufAlloc_void

// @f4 0x14193c3b0
namespace ns_hkMemHeapBufAlloc_hkVariant {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct Object
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* unk18(int& size);
};

struct TlsData
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    Object* allocator;
};

struct CountHolder
{
    int count;
};

void* hkMemHeapBufAlloc_hkVariant(CountHolder* holder)
{
    TlsData* tls = (TlsData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Object* allocator = tls->allocator;
    int size = holder->count * 16;
    void* result = allocator->unk18(size);
    holder->count = size / 16;
    return result;
}
}   // namespace ns_hkMemHeapBufAlloc_hkVariant

// @f4 0x14193c400
namespace ns_hkMemHeapBufAlloc_hkBool {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern void* (*imp_TlsGetValue)(uint32_t index);

struct ThreadContext
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual uint32_t unk18(uint32_t* value) = 0;
};

struct ThreadLocalData
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    ThreadContext* context;
};

uint32_t hkMemHeapBufAlloc_hkBool(uint32_t* value)
{
    ThreadLocalData* tls = (ThreadLocalData*)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
    ThreadContext* context = tls->context;

    uint32_t local = *value;
    uint32_t result = context->unk18(&local);
    *value = local;
    return result;
}
}   // namespace ns_hkMemHeapBufAlloc_hkBool

// @f4 0x14193c440
namespace ns_hkMemHeapBufAlloc_hkHalf {
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

class MemHeap
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void* unknown018(int* size);
};

struct ThreadData
{
    uint8_t unknown000[0x58];
    MemHeap* heap;
};

short* hkMemHeapBufAlloc_hkHalf(int& count)
{
    int size;
    ThreadData* threadData = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int* sizePtr = &size;
    MemHeap* heap = threadData->heap;
    size = count + count;
    void* result = heap->unknown018(sizePtr);
    count = size / 2;
    return (short*)result;
}
}   // namespace ns_hkMemHeapBufAlloc_hkHalf

// @f4 0x14193c490
namespace ns_hkMemHeapBufAlloc_hkMatrix3f {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern void* (*imp_TlsGetValue)(uint32_t index);

struct Manager
{
    virtual void* unk00();
    virtual void* unk08();
    virtual void* unk10();
    virtual void* unk18(int* count);
};

struct ThreadLocalData
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    Manager* manager;
};

void* hkMemHeapBufAlloc_hkMatrix3f(int* value)
{
    void* tls = imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
    ThreadLocalData* data = static_cast<ThreadLocalData*>(tls);
    Manager* __restrict manager = data->manager;
    int count = *value * 48;
    void* result = manager->unk18(&count);
    *value = count / 48;
    return result;
}
}   // namespace ns_hkMemHeapBufAlloc_hkMatrix3f

// @f4 0x14193c4f0
namespace ns_hkMemHeapBufAlloc_hkMatrix4f {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

extern uint32_t hkMemoryRouter_s_memoryRouter;

class hkMatrix4f;

class Allocator
{
public:
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual hkMatrix4f* unknown018(int* bytes) = 0;
};

struct ThreadData
{
    uint8_t unknown000[0x58];
    Allocator* allocator;
};

hkMatrix4f* hkMemHeapBufAlloc_hkMatrix4f(int& reqInOut)
{
    ThreadData* threadData = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int bytes;
    int* size = &bytes;
    Allocator* allocator = threadData->allocator;
    bytes = reqInOut * 64;
    hkMatrix4f* result = allocator->unknown018(size);
    reqInOut = bytes / 64;
    return result;
}
}   // namespace ns_hkMemHeapBufAlloc_hkMatrix4f

// @f4 0x14193c540
namespace ns_hkMemHeapBufAlloc_hkQsTransformf {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern void* (*imp_TlsGetValue)(uint32_t index);

struct Manager
{
    virtual void* unk00();
    virtual void* unk08();
    virtual void* unk10();
    virtual void* unk18(int* count);
};

struct ThreadLocalData
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    Manager* manager;
};

void* hkMemHeapBufAlloc_hkQsTransformf(int* value)
{
    void* tls = imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
    ThreadLocalData* data = static_cast<ThreadLocalData*>(tls);
    Manager* __restrict manager = data->manager;
    int count = *value * 48;
    void* result = manager->unk18(&count);
    *value = count / 48;
    return result;
}
}   // namespace ns_hkMemHeapBufAlloc_hkQsTransformf

// @f4 0x14193c5a0
namespace ns_hkMemHeapBufAlloc_hkQuaternionf {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct Object
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* Allocate(int& size);
};

struct TlsData
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    Object* allocator;
};

struct CountHolder
{
    int count;
};

void* hkMemHeapBufAlloc_hkQuaternionf(CountHolder* holder)
{
    TlsData* tls = (TlsData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Object* allocator = tls->allocator;
    int size = holder->count * 16;
    void* result = allocator->Allocate(size);
    holder->count = size / 16;
    return result;
}
}   // namespace ns_hkMemHeapBufAlloc_hkQuaternionf

// @f4 0x14193c5f0
namespace ns_hkMemHeapBufAlloc_hkRotationf {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern void* (*imp_TlsGetValue)(uint32_t index);

struct Manager
{
    virtual void* unk00();
    virtual void* unk08();
    virtual void* unk10();
    virtual void* unk18(int* count);
};

struct ThreadLocalData
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    Manager* manager;
};

void* hkMemHeapBufAlloc_hkRotationf(int* value)
{
    void* tls = imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
    ThreadLocalData* data = static_cast<ThreadLocalData*>(tls);
    Manager* __restrict manager = data->manager;
    int count = *value * 48;
    void* result = manager->unk18(&count);
    *value = count / 48;
    return result;
}
}   // namespace ns_hkMemHeapBufAlloc_hkRotationf

// @f4 0x14193c650
namespace ns_hkMemHeapBufAlloc_hkStringPtr {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ThreadData {
    uint8_t unknown000[0x58];
    void* heap;
};

struct Allocator {
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void* unknown018(int* size);
};

char** hkMemHeapBufAlloc_hkStringPtr(int& reqInOut)
{
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Allocator* allocator = (Allocator*)data->heap;
    int bytes = reqInOut << 3;
    void* block = allocator->unknown018(&bytes);
    reqInOut = bytes / 8;
    return (char**)block;
}
}   // namespace ns_hkMemHeapBufAlloc_hkStringPtr

// @f4 0x14193c6a0
namespace ns_hkMemHeapBufAlloc_hkTransformf {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

extern uint32_t hkMemoryRouter_s_memoryRouter;

class hkMatrix4f;

class Allocator
{
public:
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual hkMatrix4f* unknown018(int* bytes) = 0;
};

struct ThreadData
{
    uint8_t unknown000[0x58];
    Allocator* allocator;
};

hkMatrix4f* hkMemHeapBufAlloc_hkTransformf(int& reqInOut)
{
    ThreadData* threadData = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int bytes;
    int* size = &bytes;
    Allocator* allocator = threadData->allocator;
    bytes = reqInOut * 64;
    hkMatrix4f* result = allocator->unknown018(size);
    reqInOut = bytes / 64;
    return result;
}
}   // namespace ns_hkMemHeapBufAlloc_hkTransformf

// @f4 0x14193c6f0
namespace ns_hkMemHeapBufAlloc_hkVector4f {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct Object
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* Allocate(int& size);
};

struct TlsData
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    Object* allocator;
};

struct CountHolder
{
    int count;
};

void* hkMemHeapBufAlloc_hkVector4f(CountHolder* holder)
{
    TlsData* tls = (TlsData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Object* allocator = tls->allocator;
    int size = holder->count * 16;
    void* result = allocator->Allocate(size);
    holder->count = size / 16;
    return result;
}
}   // namespace ns_hkMemHeapBufAlloc_hkVector4f

// @f4 0x14193c740
namespace ns_hkMemHeapBufAlloc_int64 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ThreadData {
    uint8_t unknown000[0x58];
    void* heap;
};

struct Allocator {
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void* unknown018(int* size);
};

char** hkMemHeapBufAlloc_int64(int& reqInOut)
{
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Allocator* allocator = (Allocator*)data->heap;
    int bytes = reqInOut << 3;
    void* block = allocator->unknown018(&bytes);
    reqInOut = bytes / 8;
    return (char**)block;
}
}   // namespace ns_hkMemHeapBufAlloc_int64

// @f4 0x14193c790
namespace ns_hkMemHeapBufAlloc_unsigned_int64 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ThreadData {
    uint8_t unknown000[0x58];
    void* heap;
};

struct Allocator {
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void* unknown018(int* size);
};

char** hkMemHeapBufAlloc_unsigned_int64(int& reqInOut)
{
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Allocator* allocator = (Allocator*)data->heap;
    int bytes = reqInOut << 3;
    void* block = allocator->unknown018(&bytes);
    reqInOut = bytes / 8;
    return (char**)block;
}
}   // namespace ns_hkMemHeapBufAlloc_unsigned_int64

// @f4 0x14193c810
namespace ns_hkArrayBase_hkDataObjectToNative_Alloc_expandOne {
// addr: 0x1414f8f70
// src: reasoned name -- Havok array expand-by-one for a 16-byte element type

class hkMemoryAllocator;

// Grows the array storage when it is full.
void hkArrayUtil_reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);

struct hkVector4f {
    float x;
    float y;
    float z;
    float w;
};

struct hkArrayBase {
    hkVector4f* m_data;
    int m_size;
    int m_capacityAndFlags;
};

hkVector4f& hkArrayBase_hkDataObjectToNative_Alloc_expandOne(hkArrayBase* array, hkMemoryAllocator& allocator)
{
    if (array->m_size == (array->m_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil_reserveMore(allocator, array, sizeof(hkVector4f));
    }
    return array->m_data[array->m_size++];
}
}   // namespace ns_hkArrayBase_hkDataObjectToNative_Alloc_expandOne

// @f4 0x14193c860
namespace ns_hkArrayBase_hkDataObjectToNative_PointerInfo_expandOne {
struct Object
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct EntryArray
{
    Object* data;
    int32_t size;
    uint32_t flags;
};

void hkArrayUtil_reserveMore(void* lock, EntryArray* array, uint32_t itemSize);

Object* hkArrayBase_hkDataObjectToNative_PointerInfo_expandOne(EntryArray* array, void* lock)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, array, 0x20);

    return array->data + array->size++;
}
}   // namespace ns_hkArrayBase_hkDataObjectToNative_PointerInfo_expandOne

// @f4 0x14193c8b0
namespace ns_hkDataObjectToNative_CopyInfoOut_addAlloc {
struct EntryArray;

struct Object
{
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

struct LocalEntryArray
{
    Object* data;
    int32_t size;
    uint32_t flags;
};

struct Owner
{
    uint64_t unk00;
    uint64_t unk08;
    LocalEntryArray array;
};

extern uint8_t hkContainerTempAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*, EntryArray*, uint32_t);

void hkDataObjectToNative_CopyInfoOut_addAlloc(Owner* owner, void* ptr, uint32_t value)
{
    LocalEntryArray* array = &owner->array;

    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerTempAllocator_s_alloc, reinterpret_cast<EntryArray*>(array), 0x10);

    Object* entry = array->data + array->size;
    array->size++;
    entry->unk00 = ptr;
    entry->unk08 = value;
}
}   // namespace ns_hkDataObjectToNative_CopyInfoOut_addAlloc

// @f4 0x14193c920
namespace ns_hkDataObjectToNative_CopyInfoOut_addPointer {
// Reflected-data types from the Havok serialization runtime, laid out as in the game
// (src: PDB 1.10.155, Havok 2013 hkDataObject.h / hkDataObjectImpl.h / hkArray).

typedef unsigned int hkUint32;
typedef hkUint32 hkBool32;

struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};

class hkDataObjectImpl
{
public:
    virtual ~hkDataObjectImpl() {}
    virtual hkDataObject_Handle getHandle() const = 0;
};

class hkDataObject
{
public:
    typedef hkDataObject_Handle Handle;

    Handle getHandle() const
    {
        Handle h = {0, 0};
        return m_impl ? m_impl->getHandle() : h;
    }

private:
    hkDataObjectImpl* m_impl;
};

// One-byte truth value used by the reflected containers (src: Havok 2013 hkBaseTypes.h).
class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = (char)b; }
    hkBool& operator=(bool b)
    {
        m_bool = (char)b;
        return *this;
    }
    hkBool& operator=(hkUint32 b)
    {
        m_bool = b != 0;
        return *this;
    }
    operator bool() const { return m_bool != 0; }

private:
    char m_bool;
};

class hkMemoryAllocator
{
};

extern "C" hkMemoryAllocator hkContainerTempAllocator_s_alloc;  // hkContainerTempAllocator::Allocator::s_alloc  // src: PDB 1.10.155

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template <typename T>
class hkArrayBase
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

    T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        return m_data[m_size++];
    }
};

template <typename T>
class hkArray : public hkArrayBase<T>
{
public:
    T& expandOne() { return _expandOne(hkContainerTempAllocator_s_alloc); }
};

class hkDataObjectToNative
{
public:
    struct PointerInfo
    {
        hkDataObject::Handle m_handle;
        void* m_addr;
        hkBool m_isVariant;
        hkBool m_isOwning;
    };

    struct Alloc
    {
        void* m_addr;
        int m_size;

        void set(void* addr, int size)
        {
            m_addr = addr;
            m_size = size;
        }
    };

    struct CopyInfoOut
    {
        void addPointer(const hkDataObject& obj, void* addr, hkBool32 isOwning);

        hkArray<PointerInfo> pointersOut;
        hkArray<Alloc> allocs;
    };
};

void hkDataObjectToNative::CopyInfoOut::addPointer(const hkDataObject& obj, void* addr, hkBool32 isOwning)  // src: PC_PDB_2019 0x14193c920
{
    hkDataObject::Handle handle = obj.getHandle();
    if (handle.p0 || handle.p1)
    {
        PointerInfo& info = pointersOut.expandOne();
        info.m_handle = handle;
        info.m_addr = addr;
        info.m_isOwning = isOwning;
        info.m_isVariant = false;
    }
}
}   // namespace ns_hkDataObjectToNative_CopyInfoOut_addPointer

// @f4 0x14193c9f0
namespace ns_hkDataObjectToNative_CopyInfoOut_addVariant {
struct Object;

extern unsigned char hkContainerTempAllocator_s_alloc[];
void hkArrayUtil_reserveMore(void*, Object*, int);

struct Variant
{
    void* m_object;
    void* m_class;
};

struct DataObjectImpl
{
    virtual void vf0();
    virtual Variant getVariant();
};

struct hkDataObject
{
    DataObjectImpl* m_impl;
};

struct PointerInfo
{
    Variant var;
    void* addr;
    hkBool isVariant;
    hkBool isOwning;
};

struct CopyInfoOut
{
    PointerInfo* m_data;
    int m_size;
    int m_capacityAndFlags;

    void addVariant(const hkDataObject& obj, void* addr, unsigned int isOwning);
};

void CopyInfoOut::addVariant(const hkDataObject& obj, void* addr, unsigned int isOwning)
{
    Variant v = { 0, 0 };
    Variant res = (obj.m_impl != 0) ? obj.m_impl->getVariant() : v;
    if (res.m_object != 0 || res.m_class != 0)
    {
        if (m_size == (m_capacityAndFlags & 0x3fffffff))
        {
            hkArrayUtil_reserveMore(hkContainerTempAllocator_s_alloc, (Object*)this, 0x20);
        }
        PointerInfo& info = m_data[m_size++];
        info.var = res;
        info.addr = addr;
        info.isOwning = (isOwning != 0);
        info.isVariant = true;
    }
}
}   // namespace ns_hkDataObjectToNative_CopyInfoOut_addVariant

// @f4 0x14193cc10
namespace ns_hkArray_hkDataObjectToNative_Alloc_hkContainerTempAllocator_expandOne {
class hkMemoryAllocator;
struct hkContainerTempAllocator { char pad; };
extern hkContainerTempAllocator hkContainerTempAllocator_s_alloc;

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

struct hkDataObjectToNative
{
    struct Alloc
    {
        void* m_addr;
        int m_size;
    };
};

template <typename T, typename A>
class hkArray
{
public:
    T& expandOne();
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x14193cc10
template <>
hkDataObjectToNative::Alloc& hkArray<hkDataObjectToNative::Alloc, hkContainerTempAllocator>::expandOne()
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(*(hkMemoryAllocator*)&hkContainerTempAllocator_s_alloc, this, sizeof(hkDataObjectToNative::Alloc));
    return m_data[m_size++];
}
}   // namespace ns_hkArray_hkDataObjectToNative_Alloc_hkContainerTempAllocator_expandOne

// @f4 0x14193cc60
namespace ns_hkArray_expandOne_hkDataObjectToNative {
struct EntryArray;

struct Object
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct LocalEntryArray
{
    Object* data;
    int32_t size;
    uint32_t flags;
};

extern uint8_t hkContainerTempAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,EntryArray*,uint32_t);

Object* hkArray_expandOne_hkDataObjectToNative(LocalEntryArray* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerTempAllocator_s_alloc, (EntryArray*)array, 0x20);

    return array->data + array->size++;
}
}   // namespace ns_hkArray_expandOne_hkDataObjectToNative

// @f4 0x14193cce0
namespace ns_hkDataObject_Value_isSet {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual int vf26(void*);
};


int hkDataObject_Value_isSet(Object* apArg1)
{
    if (apArg1->m0 != 0)
    {
        if (apArg1->m0->vf26(apArg1->m8) != 0)
        {
            return 1;
        }
    }
    return 0;
}
}   // namespace ns_hkDataObject_Value_isSet
