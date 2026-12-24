// Functions of Havok/common/base/reflection/hkClassMember in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x1417c4720
namespace ns_hkClassMember_getArrayType {
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned char unk18;
    unsigned char value;
};
unsigned char hkClassMember_getArrayType(const Record* record)
{
    return record->value;
}
}   // namespace ns_hkClassMember_getArrayType

// @f4 0x1417c4c40
namespace ns_hkClassMember_getArrayMemberSize {
// src: PC_PDB_2019 0x1417c4c40

class hkClass {
public:
    int getObjectSize() const;
};

class hkClassMember {
public:
    enum Type {
        TYPE_VOID = 0,
        TYPE_BOOL = 1,
        TYPE_CHAR = 2,
        TYPE_INT8 = 3,
        TYPE_UINT8 = 4,
        TYPE_INT16 = 5,
        TYPE_UINT16 = 6,
        TYPE_INT32 = 7,
        TYPE_UINT32 = 8,
        TYPE_INT64 = 9,
        TYPE_UINT64 = 10,
        TYPE_REAL = 11,
        TYPE_VECTOR4 = 12,
        TYPE_QUATERNION = 13,
        TYPE_MATRIX3 = 14,
        TYPE_ROTATION = 15,
        TYPE_QSTRANSFORM = 16,
        TYPE_MATRIX4 = 17,
        TYPE_TRANSFORM = 18,
        TYPE_ZERO = 19,
        TYPE_POINTER = 20,
        TYPE_FUNCTIONPOINTER = 21,
        TYPE_ARRAY = 22,
        TYPE_INPLACEARRAY = 23,
        TYPE_ENUM = 24,
        TYPE_STRUCT = 25,
        TYPE_SIMPLEARRAY = 26,
        TYPE_HOMOGENEOUSARRAY = 27,
        TYPE_VARIANT = 28,
        TYPE_CSTRING = 29,
        TYPE_ULONG = 30,
        TYPE_FLAGS = 31,
        TYPE_HALF = 32,
        TYPE_STRINGPTR = 33,
        TYPE_RELARRAY = 34,
        TYPE_MAX = 35
    };

    Type getArrayType() const;
    int getArrayMemberSize() const;
};

extern "C" const hkClass* hkClassMember_getStructClass(const hkClassMember* member);

typedef struct {
    short m_size;
    char m_pad[22];
} TypePropertyEntry;

extern "C" const TypePropertyEntry ClassMemberProperties_0_m_size[];

int hkClassMember::getArrayMemberSize() const
{
    if (getArrayType() == TYPE_ENUM || getArrayType() == TYPE_FLAGS) {
        return -1;
    }
    if (getArrayType() != TYPE_STRUCT) {
        return ClassMemberProperties_0_m_size[getArrayType()].m_size;
    }
    return hkClassMember_getStructClass(this)->getObjectSize();
}
}   // namespace ns_hkClassMember_getArrayMemberSize

// @f4 0x1417c4cb0
namespace ns_hkClassMember_getStructClass {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *hkClassMember_getStructClass();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::hkClassMember_getStructClass()
{
    return form;
}
}   // namespace ns_hkClassMember_getStructClass

// @f4 0x1417c4cc0
namespace ns_hkClassMember_getClass {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *hkClassMember_getClass();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::hkClassMember_getClass()
{
    return form;
}
}   // namespace ns_hkClassMember_getClass

// @f4 0x1417c4cd0
namespace ns_hkClassMember_getEnumClass {
// hkClassMember_getEnumClass: returns the 64-bit value stored at offset 0x10 of its object.
struct Scaleform_ArrayDataBase_GetCapacity_GFx_ButtonDef_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t hkClassMember_getEnumClass(Scaleform_ArrayDataBase_GetCapacity_GFx_ButtonDef_Object *object)
{
    return object->unk10;
}
}   // namespace ns_hkClassMember_getEnumClass

// @f4 0x1417c4ce0
namespace ns_hkClassMember_getCstyleArraySize {
class hkClass;
class hkClassEnum;
class hkCustomAttributes;

// Layout from the PDB: hkClassMember, 40 bytes.
class hkClassMember {
public:
    // src: PC_PDB_2019 0x1417c4ce0
    int getCstyleArraySize() const;

    const char* m_name;                      // 0x00
    const hkClass* m_class;                  // 0x08
    const hkClassEnum* m_enum;               // 0x10
    unsigned char m_type;                    // 0x18
    unsigned char m_subtype;                 // 0x19
    short m_cArraySize;                      // 0x1a
    unsigned short m_flags;                  // 0x1c
    unsigned short m_offset;                 // 0x1e
    const hkCustomAttributes* m_attributes;  // 0x20
};

int hkClassMember::getCstyleArraySize() const { return m_cArraySize; }
}   // namespace ns_hkClassMember_getCstyleArraySize

// @f4 0x1417c4cf0
namespace ns_hkClassMember_getEnumType {
// hkClassMember_getEnumType: returns the 64-bit value stored at offset 0x10 of its object.
struct Scaleform_ArrayDataBase_GetCapacity_GFx_ButtonDef_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t hkClassMember_getEnumType(Scaleform_ArrayDataBase_GetCapacity_GFx_ButtonDef_Object *object)
{
    return object->unk10;
}
}   // namespace ns_hkClassMember_getEnumType

// @f4 0x1417c4d00
namespace ns_hkClassMember_getEnumValue {
struct FlagPair
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t unk02;
    uint8_t unk03;
    uint8_t unk04;
    uint8_t unk05;
    uint8_t unk06;
    uint8_t unk07;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0a;
    uint8_t unk0b;
    uint8_t unk0c;
    uint8_t unk0d;
    uint8_t unk0e;
    uint8_t unk0f;
    uint8_t unk10;
    uint8_t unk11;
    uint8_t unk12;
    uint8_t unk13;
    uint8_t unk14;
    uint8_t unk15;
    uint8_t unk16;
    uint8_t unk17;
    uint8_t first;
    uint8_t second;
};

void hkVariantDataUtil_getInt(uint8_t first, uint8_t second, void* arg);

void hkClassMember_getEnumValue(FlagPair* self, void* arg)
{
    hkVariantDataUtil_getInt(self->first, self->second, arg);
}
}   // namespace ns_hkClassMember_getEnumValue

// @f4 0x1417c4d20
namespace ns_hkClassMember_setEnumValue {
extern void hkVariantDataUtil_setInt_hkClassMember_Type_hkClassMember_Type_void_int64(uint64_t, uint64_t, uint64_t, uint64_t);

void hkClassMember_setEnumValue(int64_t argument1,uint64_t argument2,int argument3)
{
  hkVariantDataUtil_setInt_hkClassMember_Type_hkClassMember_Type_void_int64((uint64_t)(*(uint8_t *)(argument1 + 0x18)), (uint64_t)(*(uint8_t *)(argument1 + 0x19)), (uint64_t)(argument2), (uint64_t)((int64_t)argument3));
  return;
}
}   // namespace ns_hkClassMember_setEnumValue

// @f4 0x1417c4d40
namespace ns_hkClassMember_getAttribute {
struct Holder
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* target;
};

int hkCustomAttributes_getAttribute(void* target);

int hkClassMember_getAttribute(Holder* holder)
{
    void* target = holder->target;
    if (target != 0)
        return hkCustomAttributes_getAttribute(target);
    return 0;
}
}   // namespace ns_hkClassMember_getAttribute
