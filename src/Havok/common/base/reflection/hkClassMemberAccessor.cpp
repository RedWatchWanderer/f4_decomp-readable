// Functions of Havok/common/base/reflection/hkClassMemberAccessor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "types/hkClassMemberAccessor.h"

// @f4 0x141938920
void hkClassMemberAccessor_connect_hkClassMember(void*);

void* hkClassMemberAccessor_ctor_hkClassMember(void* apArg1)
{
    hkClassMemberAccessor_connect_hkClassMember(apArg1);
    return apArg1;
}

// @f4 0x141938940
namespace ns_hkClassMemberAccessor_ctor_hkVariant {
class hkClassMemberAccessor;
struct hkVariant;

class hkClass;
struct hkVariant
{
    void* m_object; // +0x0
    hkClass* m_class; // +0x8
};

void hkClassMemberAccessor_connect_hkClass(void*, void*, void*, void*);

void* hkClassMemberAccessor_ctor_hkVariant(hkClassMemberAccessor* apArg1, const hkVariant& apArg2, void* apArg3)
{
    hkClassMemberAccessor_connect_hkClass(apArg1, apArg2.m_object, apArg2.m_class, apArg3);
    return apArg1;
}
}   // namespace ns_hkClassMemberAccessor_ctor_hkVariant

// @f4 0x141938970
void hkClassMemberAccessor_connect_hkClass(void*);

void* hkClassMemberAccessor_ctor_hkClass(void* apArg1)
{
    hkClassMemberAccessor_connect_hkClass(apArg1);
    return apArg1;
}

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
struct hkClassMemberAccessor {
    void** m_address;
    void** asPointer(int index) const;
};

void** hkClassMemberAccessor::asPointer(int index) const
{
    return m_address + index;
}
}   // namespace ns_hkClassMemberAccessor_asPointer

// @f4 0x141938a00
namespace ns_hkClassMemberAccessor_asCstring {
struct hkClassMemberAccessor {
    void** m_address;
    void** asCstring(int index) const;
};

void** hkClassMemberAccessor::asCstring(int index) const
{
    return m_address + index;
}
}   // namespace ns_hkClassMemberAccessor_asCstring

// @f4 0x141938a20
namespace ns_hkClassMemberAccessor_asStringPtr {
struct hkClassMemberAccessor {
    void** m_address;
    void** asStringPtr(int index) const;
};

void** hkClassMemberAccessor::asStringPtr(int index) const
{
    return m_address + index;
}
}   // namespace ns_hkClassMemberAccessor_asStringPtr

// @f4 0x141938a40
namespace ns_hkClassMemberAccessor_asBool {
class hkClassMemberAccessor { public: hkBool* address; hkBool& asBool(int index) const; };
// src: PC_PDB_2019 0x141938a40
hkBool& hkClassMemberAccessor::asBool(int index) const { return address[index]; }
}   // namespace ns_hkClassMemberAccessor_asBool

// @f4 0x141938a50
// An array of 32-bit elements: the block pointer comes first.
struct IntArray {
    int* m_data;   // +0x00
};

// src: no development-build name is bound to this address
int* hkClassMemberAccessor_asReal(const IntArray* self, int index)
{
    return self->m_data + index;
}

// @f4 0x141938a70
namespace ns_hkClassMemberAccessor_asHalf {
// src: PC_PDB_2019 0x141938a70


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
// src: PC_PDB_2019 0x141938a90
// hkClassMemberAccessor::asUint32

class hkClassMember;


unsigned int& hkClassMemberAccessor::asUint32(int index) const
{
    return reinterpret_cast<unsigned int*>(m_address)[index];
}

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
struct hkClassMemberAccessor {
    void** m_address;
    void** asInt64(int index) const;
};

void** hkClassMemberAccessor::asInt64(int index) const
{
    return m_address + index;
}
}   // namespace ns_hkClassMemberAccessor_asInt64

// @f4 0x141938af0
namespace ns_hkClassMemberAccessor_asUint64 {
struct hkClassMemberAccessor {
    void** m_address;
    void** asUint64(int index) const;
};

void** hkClassMemberAccessor::asUint64(int index) const
{
    return m_address + index;
}
}   // namespace ns_hkClassMemberAccessor_asUint64

// @f4 0x141938b10
namespace ns_hkClassMemberAccessor_asUlong {
struct hkClassMemberAccessor {
    void** m_address;
    void** asUlong(int index) const;
};

void** hkClassMemberAccessor::asUlong(int index) const
{
    return m_address + index;
}
}   // namespace ns_hkClassMemberAccessor_asUlong

// @f4 0x141938b30
class hkClassMember;


// src: PC_PDB_2019 0x141938b30
short& hkClassMemberAccessor::asInt16(int index) const
{
    return ((short*)m_address)[index];
}

// @f4 0x141938b50
struct StrView16 {
    uint16_t* data;
};

uint16_t* hkClassMemberAccessor_asUint16(StrView16* self, int32_t index) {
    return self->data + index;
}

// @f4 0x141938b70
// hkClassMemberAccessor_asInt8: hkClassMemberAccessor::asInt8(int index) const.
// m_address holds the base of the member data; index selects a signed byte in it.
// Returns a reference to that byte (base + index), without reading its value.
signed char& hkClassMemberAccessor_asInt8(void* self, int index)
{
    return ((signed char*)(*(void**)self))[index];
}

// @f4 0x141938b80
// src: PC_PDB_2019 0x141938b80
// The first argument points at the accessor; its first field is the base
// address of the reflected member's storage. Index it as bytes.
unsigned char& hkClassMemberAccessor_asUint8(void* self, int index)
{
    return (*static_cast<unsigned char**>(self))[index];
}

// @f4 0x141938b90
namespace ns_hkClassMemberAccessor_asSimpleArray {
struct hkClassMemberAccessor
{
    void* m_address;
    void* asSimpleArray(int32_t index);
};

void* hkClassMemberAccessor::asSimpleArray(int32_t index)
{
    return (uint8_t*)m_address + (int64_t)index * 16;
}
}   // namespace ns_hkClassMemberAccessor_asSimpleArray

// @f4 0x141938bb0
struct Container {
    void* data;
};

void* hkClassMemberAccessor_asHomogeneousArray(const Container* container, int index)
{
    return (char*)container->data + (int64_t)index * 3 * 8;
}

// @f4 0x141938bd0
namespace ns_hkClassMemberAccessor_asVariant {
struct hkClassMemberAccessor
{
    void* m_address;
    void* asVariant(int32_t index);
};

void* hkClassMemberAccessor::asVariant(int32_t index)
{
    return (uint8_t*)m_address + (int64_t)index * 16;
}
}   // namespace ns_hkClassMemberAccessor_asVariant

// @f4 0x141938bf0
namespace ns_hkClassMemberAccessor_asVector4 {
struct hkClassMemberAccessor
{
    void* m_address;
    void* asVector4(int32_t index);
};

void* hkClassMemberAccessor::asVector4(int32_t index)
{
    return (uint8_t*)m_address + (int64_t)index * 16;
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
    Matrix3& asMatrix3(int index) const;
};

Matrix3& hkClassMemberAccessor::asMatrix3(int index) const
{
    return ((Matrix3*)m_address)[index];
}
}   // namespace ns_hkClassMemberAccessor_asMatrix3

// @f4 0x141938c30
namespace ns_hkClassMemberAccessor_asTransform {
// src: PC_PDB_2019 0x141938c30
//
// Returns the transform stored at the given index in the member's array.

class hkClassMember;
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
    const hkClassMember* m_member;     // +0x08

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

class hkClassMember;
struct hkClassMemberAccessor {
    void* m_address;
    const hkClassMember* m_member;
    hkClassMemberAccessor* member(hkClassMemberAccessor* out, const char* name) const;
};

const void* hkClassMember_getStructClass(const void* member);
void hkClassMemberAccessor_ctor_hkClass(hkClassMemberAccessor* out, void* address, const void* structClass, const char* name);

hkClassMemberAccessor* hkClassMemberAccessor::member(

    hkClassMemberAccessor* out,
    const char* name) const
{
    hkClassMemberAccessor_ctor_hkClass(out, m_address, hkClassMember_getStructClass(m_member), name);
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

void hkClassAccessor_ctor_hkClass(void* dest, void* first, void* second);

void* hkClassMemberAccessor_object(SourceObject* holder, void* dest)
{
    void* computed = hkClassMember_getStructClass(holder->source);
    hkClassAccessor_ctor_hkClass(dest, holder->unk00, computed);
    return dest;
}
}   // namespace ns_hkClassMemberAccessor_object

// @f4 0x141938d00
namespace ns_hkClassMemberAccessor_connect_hkClassMember {
struct hkClassMemberAccessor
{
    void* m_address;
    void* m_member;
};

struct hkClassMember
{
    uint8_t unk00[0x1e];
    uint16_t m_offset;
};

void hkClassMemberAccessor_connect_hkClassMember(hkClassMemberAccessor* holder, uint64_t base, hkClassMember* owner)
{
    uint64_t offset = owner->m_offset;
    holder->m_member = owner;
    holder->m_address = (void*)(base + offset);
}
}   // namespace ns_hkClassMemberAccessor_connect_hkClassMember

// @f4 0x141938d20
namespace ns_hkClassMemberAccessor_connect_hkClass {
struct hkClassMemberAccessor
{
    void* m_address;
    void* m_member;
    void connect(uint8_t* base, void* klass, void* memberName);
};

struct hkClassMember
{
    uint64_t m_name;
    uint64_t m_class;
    uint64_t m_enum;
    uint32_t unk18;
    uint16_t m_flags;
    uint16_t m_offset;
};

hkClassMember* hkClass_getMemberByName(void* arg3, void* arg4);

void hkClassMemberAccessor::connect(uint8_t* base, void* klass, void* memberName)
{
    m_address = 0;
    hkClassMember* source = hkClass_getMemberByName(klass, memberName);
    m_member = source;
    if (source != 0)
        m_address = base + source->m_offset;
}
}   // namespace ns_hkClassMemberAccessor_connect_hkClass

// @f4 0x141938d70
namespace ns_hkClassAccessor_ctor_hkClass {
struct hkClassAccessor;

class hkClass;
struct hkClassAccessor
{
    void* m_variant_m_object; // +0x0
    void* m_variant_m_class; // +0x8
};


hkClassAccessor* hkClassAccessor_ctor_hkClass(hkClassAccessor* apArg1, void* apArg2, void* apArg3)
{
    apArg1->m_variant_m_object = apArg2;
    apArg1->m_variant_m_class = apArg3;
    return apArg1;
}
}   // namespace ns_hkClassAccessor_ctor_hkClass

// @f4 0x141938d90
namespace ns_hkClassAccessor_ctor_hkVariant {
struct hkVariant;
struct hkClassAccessor;

class hkClass;
struct hkVariant
{
    void* m_object; // +0x0
    hkClass* m_class; // +0x8
};

struct hkClassAccessor
{
    void* m_variant_m_object; // +0x0
    hkClass* m_variant_m_class; // +0x8
};


hkClassAccessor* hkClassAccessor_ctor_hkVariant(hkClassAccessor* apArg1, hkVariant& apArg2)
{
    apArg1->m_variant_m_object = apArg2.m_object;
    apArg1->m_variant_m_class = apArg2.m_class;
    return apArg1;
}
}   // namespace ns_hkClassAccessor_ctor_hkVariant
