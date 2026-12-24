// Functions of Havok/common/serialize/data/util/hkDataObjectToNative in the original source (src: PDB 1.10.155).
#include "f4_common.h"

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

uint32_t canFastCopy_hkDataObjectToNative(uint32_t type)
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
