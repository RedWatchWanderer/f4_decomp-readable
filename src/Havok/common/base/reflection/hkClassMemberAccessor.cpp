// Functions of Havok/common/base/reflection/hkClassMemberAccessor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "hkPlanarPrelude.h"

// @f4 0x141938920
namespace ns_hkClassMemberAccessor_ctor_void_hkClassMember {
void hkClassMemberAccessor_connect_void_hkClassMember(void*);

void* hkClassMemberAccessor_ctor_void_hkClassMember(void* apArg1)
{
    hkClassMemberAccessor_connect_void_hkClassMember(apArg1);
    return apArg1;
}
}   // namespace ns_hkClassMemberAccessor_ctor_void_hkClassMember

// @f4 0x141938940
namespace ns_hkClassMemberAccessor_ctor_hkVariant_char {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void hkClassMemberAccessor_connect_void_hkClass_char(void*, void*, void*, void*);

void* hkClassMemberAccessor_ctor_hkVariant_char(void* apArg1, Object* apArg2, void* apArg3)
{
    hkClassMemberAccessor_connect_void_hkClass_char(apArg1, apArg2->m0, apArg2->m8, apArg3);
    return apArg1;
}
}   // namespace ns_hkClassMemberAccessor_ctor_hkVariant_char

// @f4 0x141938970
namespace ns_hkClassMemberAccessor_ctor_void_hkClass_char {
void hkClassMemberAccessor_connect_void_hkClass_char(void*);

void* hkClassMemberAccessor_ctor_void_hkClass_char(void* apArg1)
{
    hkClassMemberAccessor_connect_void_hkClass_char(apArg1);
    return apArg1;
}
}   // namespace ns_hkClassMemberAccessor_ctor_void_hkClass_char

// @f4 0x141938990
namespace ns_hkClassMemberAccessor_isOk {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    unsigned char m0; // +0x0
};


Object2* hkClassMemberAccessor_isOk(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = (apArg1->m0 != 0);
    return apArg2;
}
}   // namespace ns_hkClassMemberAccessor_isOk

// @f4 0x1419389b0
namespace ns_hkClassMemberAccessor_getClassMember {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *hkClassMemberAccessor_getClassMember();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::hkClassMemberAccessor_getClassMember()
{
    return form;
}
}   // namespace ns_hkClassMemberAccessor_getClassMember

// @f4 0x1419389c0
namespace ns_hkClassMemberAccessor_asRaw {
// src: PC_PDB_2019 0x1419389c0  void* hkClassMemberAccessor::getAddress() const
struct hkClassMemberAccessor_asRaw
{
    void* ptr;                // 0x00
    void* getPtr() const;
};

void* hkClassMemberAccessor_asRaw::getPtr() const
{
    return ptr;
}
}   // namespace ns_hkClassMemberAccessor_asRaw

// @f4 0x1419389d0
namespace ns_hkClassMemberAccessor_getAddress {
// src: PC_PDB_2019 0x1419389d0  void* hkClassMemberAccessor::getAddress() const
struct hkClassMemberAccessor_getAddress
{
    void* ptr;                // 0x00
    void* getPtr() const;
};

void* hkClassMemberAccessor_getAddress::getPtr() const
{
    return ptr;
}
}   // namespace ns_hkClassMemberAccessor_getAddress

// @f4 0x1419389e0
namespace ns_hkClassMemberAccessor_asPointer {
struct PointerArray {
    void** data;
};

void** hkClassMemberAccessor_asPointer(const PointerArray* array, int index)
{
    return array->data + index;
}
}   // namespace ns_hkClassMemberAccessor_asPointer

// @f4 0x141938a00
namespace ns_hkClassMemberAccessor_asCstring {
struct PointerArray {
    void** data;
};

void** hkClassMemberAccessor_asCstring(const PointerArray* array, int index)
{
    return array->data + index;
}
}   // namespace ns_hkClassMemberAccessor_asCstring

// @f4 0x141938a20
namespace ns_hkClassMemberAccessor_asStringPtr {
struct PointerArray {
    void** data;
};

void** hkClassMemberAccessor_asStringPtr(const PointerArray* array, int index)
{
    return array->data + index;
}
}   // namespace ns_hkClassMemberAccessor_asStringPtr

// @f4 0x141938a40
namespace ns_hkClassMemberAccessor_asBool {
class hkBool { public: unsigned char value; };
class hkClassMemberAccessor { public: hkBool* address; hkBool& asBool(int index) const; };
// src: PC_PDB_2019 0x141938a40
hkBool& hkClassMemberAccessor::asBool(int index) const { return address[index]; }
}   // namespace ns_hkClassMemberAccessor_asBool

// @f4 0x141938a50
namespace ns_hkClassMemberAccessor_asReal {
// An array of 32-bit elements: the block pointer comes first.
struct IntArray {
    int* m_data;   // +0x00
};

// src: no development-build name is bound to this address
int* hkClassMemberAccessor_asReal(const IntArray* self, int index)
{
    return self->m_data + index;
}
}   // namespace ns_hkClassMemberAccessor_asReal

// @f4 0x141938a70
namespace ns_hkClassMemberAccessor_asHalf {
// src: PC_PDB_2019 0x141938a70

// A 16-bit float as the engine's classes store it.
class hkHalf
{
public:
    unsigned short m_value;  // 0x00
};

class hkClassMemberAccessor
{
public:
    hkHalf& asHalf(int index) const;

    void* m_data;                  // 0x00: the member's storage
    unsigned char m_unk008[0x08];  // 0x08
};

hkHalf& hkClassMemberAccessor::asHalf(int index) const
{
    return static_cast<hkHalf*>(m_data)[index];
}
}   // namespace ns_hkClassMemberAccessor_asHalf

// @f4 0x141938a90
namespace ns_hkClassMemberAccessor_asInt32 {
// src: PC_PDB_2019 0x141938a90
// hkClassMemberAccessor::asUint32

class hkClassMember;

class hkClassMemberAccessor
{
public:
    unsigned int& asUint32(int index) const;

private:
    void* m_address;                    // 0x00
    const hkClassMember* m_member;      // 0x08
};

unsigned int& hkClassMemberAccessor::asUint32(int index) const
{
    return reinterpret_cast<unsigned int*>(m_address)[index];
}
}   // namespace ns_hkClassMemberAccessor_asInt32

// @f4 0x141938ab0
namespace ns_hkClassMemberAccessor_asUint32 {
// src: PC_PDB_2019 0x141938ab0

class hkClassMember;

class hkClassMemberAccessor
{
public:
    unsigned int& asUint32(int index) const;

    void* m_address;
    const hkClassMember* m_member;
};

unsigned int& hkClassMemberAccessor::asUint32(int index) const
{
    return ((unsigned int*)m_address)[index];
}
}   // namespace ns_hkClassMemberAccessor_asUint32

// @f4 0x141938ad0
namespace ns_hkClassMemberAccessor_asInt64 {
struct PointerArray {
    void** data;
};

void** hkClassMemberAccessor_asInt64(const PointerArray* array, int index)
{
    return array->data + index;
}
}   // namespace ns_hkClassMemberAccessor_asInt64

// @f4 0x141938af0
namespace ns_hkClassMemberAccessor_asUint64 {
struct PointerArray {
    void** data;
};

void** hkClassMemberAccessor_asUint64(const PointerArray* array, int index)
{
    return array->data + index;
}
}   // namespace ns_hkClassMemberAccessor_asUint64

// @f4 0x141938b10
namespace ns_hkClassMemberAccessor_asUlong {
struct PointerArray {
    void** data;
};

void** hkClassMemberAccessor_asUlong(const PointerArray* array, int index)
{
    return array->data + index;
}
}   // namespace ns_hkClassMemberAccessor_asUlong

// @f4 0x141938b30
namespace ns_hkClassMemberAccessor_asInt16 {
class hkClassMember;

// An accessor that reads one element of a reflected class member as a primitive.
class hkClassMemberAccessor {
public:
    short& asInt16(int index) const;

private:
    void* m_address;                  // +0x00
    const hkClassMember* m_member;    // +0x08
};

// src: PC_PDB_2019 0x141938b30
short& hkClassMemberAccessor::asInt16(int index) const
{
    return ((short*)m_address)[index];
}
}   // namespace ns_hkClassMemberAccessor_asInt16

// @f4 0x141938b50
namespace ns_hkClassMemberAccessor_asUint16 {
struct StrView16 {
    uint16_t* data;
};

uint16_t* hkClassMemberAccessor_asUint16(StrView16* self, int32_t index) {
    return self->data + index;
}
}   // namespace ns_hkClassMemberAccessor_asUint16

// @f4 0x141938b70
namespace ns_hkClassMemberAccessor_asInt8 {
// hkClassMemberAccessor_asInt8: hkClassMemberAccessor::asInt8(int index) const.
// m_address holds the base of the member data; index selects a signed byte in it.
// Returns a reference to that byte (base + index), without reading its value.
signed char& hkClassMemberAccessor_asInt8(void* self, int index)
{
    return ((signed char*)(*(void**)self))[index];
}
}   // namespace ns_hkClassMemberAccessor_asInt8

// @f4 0x141938b80
namespace ns_hkClassMemberAccessor_asUint8 {
// src: PC_PDB_2019 0x141938b80
// The first argument points at the accessor; its first field is the base
// address of the reflected member's storage. Index it as bytes.
unsigned char& hkClassMemberAccessor_asUint8(void* self, int index)
{
    return (*static_cast<unsigned char**>(self))[index];
}
}   // namespace ns_hkClassMemberAccessor_asUint8

// @f4 0x141938b90
namespace ns_hkClassMemberAccessor_asSimpleArray {
struct Table
{
    void* data;
};

void* hkClassMemberAccessor_asSimpleArray(Table* table, int32_t index)
{
    return (uint8_t*)table->data + (int64_t)index * 16;
}
}   // namespace ns_hkClassMemberAccessor_asSimpleArray

// @f4 0x141938bb0
namespace ns_hkClassMemberAccessor_asHomogeneousArray {
struct Container {
    void* data;
};

void* hkClassMemberAccessor_asHomogeneousArray(const Container* container, int index)
{
    return (char*)container->data + (int64_t)index * 3 * 8;
}
}   // namespace ns_hkClassMemberAccessor_asHomogeneousArray

// @f4 0x141938bd0
namespace ns_hkClassMemberAccessor_asVariant {
struct Table
{
    void* data;
};

void* hkClassMemberAccessor_asVariant(Table* table, int32_t index)
{
    return (uint8_t*)table->data + (int64_t)index * 16;
}
}   // namespace ns_hkClassMemberAccessor_asVariant

// @f4 0x141938bf0
namespace ns_hkClassMemberAccessor_asVector4 {
struct Table
{
    void* data;
};

void* hkClassMemberAccessor_asVector4(Table* table, int32_t index)
{
    return (uint8_t*)table->data + (int64_t)index * 16;
}
}   // namespace ns_hkClassMemberAccessor_asVector4

// @f4 0x141938c10
namespace ns_hkClassMemberAccessor_asMatrix3 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct Matrix3
{
    uint8_t unknown000[0x30];
};

struct hkClassMemberAccessor
{
    void* m_address;
    uint8_t unknown008[0x8];
};

Matrix3& hkClassMemberAccessor_asMatrix3(const hkClassMemberAccessor* object, int index)
{
    return ((Matrix3*)object->m_address)[index];
}
}   // namespace ns_hkClassMemberAccessor_asMatrix3

// @f4 0x141938c30
namespace ns_hkClassMemberAccessor_asTransform {
// src: PC_PDB_2019 0x141938c30
//
// Returns the transform stored at the given index in the member's array.

class hkClassMemberAccessor {
public:
    struct Vector4 {
        float m_x, m_y, m_z, m_w;   // +0x00
    };

    struct Transform {
        Vector4 r[3];   // +0x00
        Vector4 t;      // +0x30
    };

    void* m_address;          // +0x00
    const void* m_member;     // +0x08

    Transform& asTransform(int index) const;
};

hkClassMemberAccessor::Transform& hkClassMemberAccessor::asTransform(int index) const
{
    return ((Transform*)m_address)[index];
}
}   // namespace ns_hkClassMemberAccessor_asTransform

// @f4 0x141938c50
namespace ns_hkClassMemberAccessor_asRotation {
// src: PC_PDB_2019 0x141938c50

struct hkVector4
{
    float m_x;   // 0x00
    float m_y;   // 0x04
    float m_z;   // 0x08
    float m_w;   // 0x0c
};

class hkClassMember;

class hkClassMemberAccessor
{
public:
    struct Matrix3
    {
        hkVector4 v[3];   // 0x00
    };

    Matrix3 &asRotation(int index) const;

private:
    void *m_address;                // 0x00
    const hkClassMember *m_member;  // 0x08
};

hkClassMemberAccessor::Matrix3 &hkClassMemberAccessor::asRotation(int index) const
{
    return ((Matrix3 *)m_address)[index];
}
}   // namespace ns_hkClassMemberAccessor_asRotation

// @f4 0x141938c70
namespace ns_hkClassMemberAccessor_member {
// addr: 0x141938c70
// src: FUN

struct ClassMemberAccessor {
    void* address;
    const void* member;
};

const void* hkClassMember_getStructClass(const void* member);
void hkClassMemberAccessor_ctor_void_hkClass_char(ClassMemberAccessor* out, void* address, const void* structClass, const char* name);

ClassMemberAccessor* hkClassMemberAccessor_member(
    const ClassMemberAccessor* self,
    ClassMemberAccessor* out,
    const char* name)
{
    hkClassMemberAccessor_ctor_void_hkClass_char(out, self->address, hkClassMember_getStructClass(self->member), name);
    return out;
}
}   // namespace ns_hkClassMemberAccessor_member

// @f4 0x141938cc0
namespace ns_hkClassMemberAccessor_object {
struct SourceObject {
    void* unk00;
    void* source;
};

void* hkClassMember_getStructClass(void* arg);

void hkClassAccessor_ctor_void_hkClass(void* dest, void* first, void* second);

void* hkClassMemberAccessor_object(SourceObject* holder, void* dest)
{
    void* computed = hkClassMember_getStructClass(holder->source);
    hkClassAccessor_ctor_void_hkClass(dest, holder->unk00, computed);
    return dest;
}
}   // namespace ns_hkClassMemberAccessor_object

// @f4 0x141938d00
namespace ns_hkClassMemberAccessor_connect_void_hkClassMember {
struct Holder
{
    void* data;
    void* owner;
};

struct Owner
{
    uint8_t unk00[0x1e];
    uint16_t offset;
};

void hkClassMemberAccessor_connect_void_hkClassMember(Holder* holder, uint64_t base, Owner* owner)
{
    uint64_t offset = owner->offset;
    holder->owner = owner;
    holder->data = (void*)(base + offset);
}
}   // namespace ns_hkClassMemberAccessor_connect_void_hkClassMember

// @f4 0x141938d20
namespace ns_hkClassMemberAccessor_connect_void_hkClass_char {
struct Result
{
    void* data;
    void* object;
};

struct SourceObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint16_t unk1c;
    uint16_t offset;
};

SourceObject* hkClass_getMemberByName(void* arg3, void* arg4);

void hkClassMemberAccessor_connect_void_hkClass_char(Result* result, uint8_t* base, void* arg3, void* arg4)
{
    result->data = 0;
    SourceObject* source = hkClass_getMemberByName(arg3, arg4);
    result->object = source;
    if (source != 0)
        result->data = base + source->offset;
}
}   // namespace ns_hkClassMemberAccessor_connect_void_hkClass_char

// @f4 0x141938d70
namespace ns_hkClassAccessor_ctor_void_hkClass {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object* hkClassAccessor_ctor_void_hkClass(Object* apArg1, void* apArg2, void* apArg3)
{
    apArg1->m0 = apArg2;
    apArg1->m8 = apArg3;
    return apArg1;
}
}   // namespace ns_hkClassAccessor_ctor_void_hkClass

// @f4 0x141938d90
namespace ns_hkClassAccessor_ctor_hkVariant {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object2* hkClassAccessor_ctor_hkVariant(Object2* apArg1, Object* apArg2)
{
    apArg1->m0 = apArg2->m0;
    apArg1->m8 = apArg2->m8;
    return apArg1;
}
}   // namespace ns_hkClassAccessor_ctor_hkVariant
