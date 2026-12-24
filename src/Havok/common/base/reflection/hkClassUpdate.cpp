// Functions of Havok/common/base/reflection/hkClassUpdate in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141943830
namespace ns_hkClass_updateMetadataInplace_hkClassUpdate {
void walkMembers(void*, void*, int, void (*)());
void updatePointerCharToCString();
void updateClassVersion1Inplace_hkClassUpdate(void*, void*, int);
void updateConstraintInstance300(void*, void*);
void updateEnumSizeAndTypeZero();

void hkClass_updateMetadataInplace(void* apArg1, void* apArg2, int apArg3)
{
    if (apArg3 == 1)
    {
        updateClassVersion1Inplace_hkClassUpdate(apArg1, apArg2, apArg3);
        updateConstraintInstance300(apArg1, apArg2);
    }
    else
    {
        if (apArg3 >= 4)
        {
            goto L_4d;
        }
    }
    walkMembers(apArg1, apArg2, 2, updatePointerCharToCString);
    L_4d: ;
    if (apArg3 < 5)
    {
        walkMembers(apArg1, apArg2, 8, updateEnumSizeAndTypeZero);
    }
}
}   // namespace ns_hkClass_updateMetadataInplace_hkClassUpdate

// @f4 0x1419438b0
namespace ns_walkMembers {
typedef void (*Callback1V)(uint64_t);
extern uint8_t hkContainerHeapAllocator_s_alloc[];
extern uint64_t hkClass_getParent_hkClass_2(uint64_t);
extern uint64_t hkClass_getDeclaredMember(uint64_t, uint32_t);
extern uint64_t hkClass_getNumDeclaredMembers(uint64_t);
extern uint64_t hkMapBase_getWithDefault_u_int64_u_int64(uint64_t, uint64_t, uint64_t);
extern void hkMapBase_insert_hkMemoryAllocator_u_int64_u_int64(uint64_t, uint64_t, uint64_t, uint64_t);
extern uint64_t hkClassMember_getClass(uint64_t);

void walkMembers(uint64_t argument1,uint64_t argument2,uint32_t argument3,Callback1V argument4)
{
  uint32_t value1;
  int value2;
  uint64_t value3;
  int64_t value4;
  int value5;

  value1 = (uint32_t)hkMapBase_getWithDefault_u_int64_u_int64((uint64_t)(argument2), (uint64_t)(argument1), (uint64_t)(0));
  if ((argument3 & value1) == 0) {
    do {
      hkMapBase_insert_hkMemoryAllocator_u_int64_u_int64((uint64_t)(argument2), (uint64_t)(hkContainerHeapAllocator_s_alloc), (uint64_t)(argument1), (uint64_t)((int64_t)(int)(value1 | argument3)));
      value5 = 0;
      value2 = (int)hkClass_getNumDeclaredMembers((uint64_t)(argument1));
      if (0 < value2) {
        do {
          value3 = hkClass_getDeclaredMember((uint64_t)(argument1), (uint32_t)(value5));
          value4 = hkClassMember_getClass((uint64_t)(value3));
          if (value4 != 0) {
            walkMembers(value4,argument2,argument3,argument4);
          }
          (*argument4)((uint64_t)(value3));
          value5 = value5 + 1;
          value2 = (int)hkClass_getNumDeclaredMembers((uint64_t)(argument1));
        } while (value5 < value2);
      }
      value4 = hkClass_getParent_hkClass_2((uint64_t)(argument1));
      if (value4 == 0) {
        return;
      }
      argument1 = hkClass_getParent_hkClass_2((uint64_t)(argument1));
      value1 = (uint32_t)hkMapBase_getWithDefault_u_int64_u_int64((uint64_t)(argument2), (uint64_t)(argument1), (uint64_t)(0));
    } while ((argument3 & value1) == 0);
  }
  return;
}
}   // namespace ns_walkMembers

// @f4 0x1419439c0
namespace ns_updatePointerCharToCString {
struct Record { unsigned char unknown[0x18]; unsigned char kind, version; };

void updatePointerCharToCString(Record* self)
{
    if (self->kind == 20 && self->version == 2)
    {
        self->kind = 29;
        self->version = 0;
    };
}
}   // namespace ns_updatePointerCharToCString

// @f4 0x1419439e0
namespace ns_updateClassVersion1Inplace {
// src: PC_PDB_2019 0x1419439e0
// `anonymous namespace'::updateClassVersion1Inplace

extern "C" char hkContainerHeapAllocator_s_alloc[];             // hkContainerHeapAllocator::s_alloc
extern const class hkClass hkClassVersion1Class;    // hkClass::staticClass()
extern "C" const char string_1612[];       // string_1612
extern "C" const char string_1567[];       // string_1567

extern "C" hkUint64 hkMapBase_getWithDefault_u_int64_u_int64(const void* map, hkUint64 key, hkUint64 defaultValue);
extern "C" void hkMapBase_insert_hkMemoryAllocator_u_int64_u_int64(void* map, void* allocator, hkUint64 key, hkUint64 value);
extern "C" const hkClassMember* hkClass_getMemberByName(const hkClass* cls, const char* name);
extern "C" const hkClass* hkClass_getParent_hkClass_2(const hkClass* cls);
extern "C" int hkClass_getNumDeclaredMembers(const hkClass* cls);
extern "C" const hkClassMember& hkClass_getDeclaredMember(const hkClass* cls, int index);
extern "C" void* hkClassMember_getStructClass(const hkClassMember* member);

namespace
{
void updateClassVersion1Inplace(const hkClass* classInOut, void* updateFlagFromClass)
{
    int status = (int)hkMapBase_getWithDefault_u_int64_u_int64(updateFlagFromClass, (hkUint64)classInOut, 0);
    if ((status & 1) != 0)
        return;

    do
    {
        hkMapBase_insert_hkMemoryAllocator_u_int64_u_int64(updateFlagFromClass, hkContainerHeapAllocator_s_alloc, (hkUint64)classInOut, (hkUint64)(hkLong)status | 1);

        int offset = hkClass_getMemberByName(&hkClassVersion1Class, string_1612)->getOffset();

        const hkClass* cur = classInOut;
        while (hkClass_getParent_hkClass_2(cur))
        {
            *(void**)((char*)cur + offset) = 0;
            cur = hkClass_getParent_hkClass_2(cur);
        }

        if (*(const char*)((const char*)cur + offset))
        {
            int ifaceOffset = hkClass_getMemberByName(&hkClassVersion1Class, string_1567)->getOffset();
            ++*(int*)((char*)cur + ifaceOffset);
        }
        *(void**)((char*)cur + offset) = 0;

        for (int i = 0; i < hkClass_getNumDeclaredMembers(classInOut); ++i)
        {
            const hkClassMember& member = hkClass_getDeclaredMember(classInOut, i);
            if (member.hasClass())
                updateClassVersion1Inplace((const hkClass*)hkClassMember_getStructClass(&member), updateFlagFromClass);
        }

        if (hkClass_getParent_hkClass_2(classInOut) == 0)
            break;

        classInOut = hkClass_getParent_hkClass_2(classInOut);
        status = (int)hkMapBase_getWithDefault_u_int64_u_int64(updateFlagFromClass, (hkUint64)classInOut, 0);
    } while ((status & 1) == 0);
}
}
}   // namespace ns_updateClassVersion1Inplace

// @f4 0x141943b30
namespace ns_updateConstraintInstance300 {
extern uint8_t hkContainerHeapAllocator_s_alloc[];
extern uint8_t hkClassMemberClass_2[];
extern uint64_t hkClass_getName(uint64_t);
extern uint64_t hkClass_getMember_hkClass(uint64_t, uint64_t);
extern uint64_t hkClass_getDeclaredMember(uint64_t, uint64_t);
extern uint64_t hkString_strCmp(uint64_t, uint64_t);
extern uint64_t hkMapBase_getWithDefault_u_int64_u_int64(uint64_t, uint64_t, uint64_t);
extern void hkMapBase_insert_hkMemoryAllocator_u_int64_u_int64(uint64_t, uint64_t, uint64_t, uint64_t);

void updateConstraintInstance300(uint64_t argument1,uint64_t argument2)
{
  uint64_t value1;
  int64_t value2;
  int64_t value3;
  uint32_t value4;
  int value5;

  value4 = (uint32_t)hkMapBase_getWithDefault_u_int64_u_int64((uint64_t)(argument2), (uint64_t)(argument1), (uint64_t)(0));
  if ((value4 & 4) == 0) {
    hkMapBase_insert_hkMemoryAllocator_u_int64_u_int64((uint64_t)(argument2), (uint64_t)(hkContainerHeapAllocator_s_alloc), (uint64_t)(argument1), (uint64_t)((int64_t)(int)value4 | 4));
    value1 = hkClass_getName((uint64_t)(argument1));
    value5 = (int)hkString_strCmp((uint64_t)(value1), (uint64_t)("hkpConstraintInstance"));
    if (value5 == 0) {
      value2 = hkClass_getDeclaredMember((uint64_t)(argument1), (uint64_t)(2));
      value3 = hkClass_getMember_hkClass((uint64_t)(hkClassMemberClass_2), (uint64_t)(4));
      *(uint8_t *)((uint64_t)*(uint16_t *)(value3 + 0x1e) + value2) = 0x19;
    }
  }
  return;
}
}   // namespace ns_updateConstraintInstance300

// @f4 0x141943bc0
namespace ns_updateEnumSizeAndTypeZero {
// Values of hkClassMember::Type that take part here.
enum MemberType
{
    TYPE_UINT8 = 4,
    TYPE_UINT16 = 6,
    TYPE_UINT32 = 8,
    TYPE_ZERO = 19,
    TYPE_ENUM = 24,
    TYPE_FLAGS = 31
};

// Values of hkClassMember::FlagValues that take part here.
enum MemberFlags
{
    ENUM_8 = 8,
    ENUM_16 = 16,
    ENUM_32 = 32,
    SERIALIZE_IGNORED = 0x400
};

struct ClassMemberData
{
    uint64_t unk00, unk08, unk10;
    unsigned char type;         // 0x18: hkClassMember::Type
    unsigned char subType;      // 0x19
    uint16_t unk1a;
    unsigned short flags;       // 0x1c
};

// Update step of hkClass::updateMetadataInplace: replaces the old zero type and the old size flags of enumerations.
void updateEnumSizeAndTypeZero(ClassMemberData& member)
{
    if (member.type == TYPE_ZERO)
    {
        member.type = member.subType;
        member.subType = 0;
        member.flags |= SERIALIZE_IGNORED;
    }
    if (member.type == TYPE_ENUM || member.type == TYPE_FLAGS)
    {
        if (member.flags & ENUM_8)
        {
            member.subType = TYPE_UINT8;
            member.flags &= ~ENUM_8;
        }
        if (member.flags & ENUM_16)
        {
            member.subType = TYPE_UINT16;
            member.flags &= ~ENUM_16;
        }
        if (member.flags & ENUM_32)
        {
            member.subType = TYPE_UINT32;
            member.flags &= ~ENUM_32;
        }
    }
}
}   // namespace ns_updateEnumSizeAndTypeZero
