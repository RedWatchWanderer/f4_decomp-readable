// Functions of Havok/common/scenedata/attributes/hkxAttributeGroup in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>

// @f4 0x141a99350
namespace ns_hkxAttributeGroup_getBoolValue {
struct MessageBuilder;

struct AttributeGroup;

struct BoolAttribute {
    uint64_t unk00;
    uint64_t unk08;
    bool* value;
};

struct IntegerAttribute {
    uint64_t unk00;
    uint64_t unk08;
    int* value;
};

BoolAttribute* hkxAttributeGroup_findBoolAttributeByName(AttributeGroup* group, const char* name);
IntegerAttribute* hkxAttributeGroup_findIntAttributeByName(AttributeGroup* group, const char* name);
void hkErrStream_ctor(MessageBuilder*, char*, uint32_t);
void* hkOstream_operator_shl_hkOStream_2(void*, const char*);
MessageBuilder* hkOstream_operator_shl_hkStringPtr(MessageBuilder*, void*);
void hkError_messageWarning(uint32_t, const char*, const char*, uint32_t);
void hkErrStream_dtor(MessageBuilder*);

int* hkxAttributeGroup_getBoolValue(AttributeGroup* group, int* status, const char* name, bool reportError, bool* result)
{
    BoolAttribute* boolAttribute = hkxAttributeGroup_findBoolAttributeByName(group, name);
    if (boolAttribute != 0)
    {
        bool* boolValue = boolAttribute->value;
        *status = 0;
        *result = *boolValue;
        return status;
    }

    IntegerAttribute* intAttribute = hkxAttributeGroup_findIntAttributeByName(group, name);
    if (intAttribute != 0)
    {
        int* intValue = intAttribute->value;
        *status = 0;
        *result = *intValue != 0;
        return status;
    }

    if (reportError)
    {
        char message[0x20];
        char textBuffer[0x200];
        hkErrStream_ctor(reinterpret_cast<MessageBuilder*>(message), textBuffer, 0x200);
        char* text = reinterpret_cast<char*>(hkOstream_operator_shl_hkOStream_2(message, "Bool attribute "));
        text = reinterpret_cast<char*>(hkOstream_operator_shl_hkOStream_2(text, name));
        text = reinterpret_cast<char*>(hkOstream_operator_shl_hkOStream_2(text, " not found in "));
        text = reinterpret_cast<char*>(hkOstream_operator_shl_hkStringPtr(reinterpret_cast<MessageBuilder*>(text), group));
        text = reinterpret_cast<char*>(hkOstream_operator_shl_hkOStream_2(text, " attribute group"));
        hkError_messageWarning(0xabbaab81, reinterpret_cast<const char*>(textBuffer), "Attributes\\hkxAttributeGroup.cpp", 47);
        hkErrStream_dtor(reinterpret_cast<MessageBuilder*>(message));
    }

    *status = 1;
    return status;
}
}   // namespace ns_hkxAttributeGroup_getBoolValue

// @f4 0x141a995c0
namespace ns_hkxAttributeGroup_getIntValue_char_bool_u_int {
struct hkResult {
  int m_enum;
};

// src: PC_PDB_2019 0x141a995c0
struct hkxAttributeGroup {
  void* unk00;
  void* unk08;
  void* unk10;
  hkResult getIntValue(char const* name, bool warnIfNotFound, unsigned int& intOut) const;
};

extern "C" hkResult hkxAttributeGroup_getIntValue(hkxAttributeGroup const* a_group, hkResult* a_result, char const* a_name, bool a_warn, unsigned int& a_out);

hkResult hkxAttributeGroup::getIntValue(char const* name, bool warnIfNotFound, unsigned int& intOut) const
{
  hkResult result;
  hkxAttributeGroup_getIntValue(this, &result, name, warnIfNotFound, intOut);
  return result;
}
}   // namespace ns_hkxAttributeGroup_getIntValue_char_bool_u_int

// @f4 0x141a99a30
namespace ns_hkxAttributeGroup_getMatrixValue {
struct FoundAttribute
{
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

struct MessageBuilder
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct LocalFrame
{
    MessageBuilder message;
    char buffer[0x200];
};

extern const char string_1885[];
extern const char string_1882[];
extern const char string_1883[];
extern const char string_1884[];

FoundAttribute* hkxAttributeGroup_findMatrixAttributeByName(void* group, const char* name);
void hkMatrix4f_set4x4ColumnMajor(void* context, void* value);
void hkErrStream_ctor(MessageBuilder* builder, char* buffer, uint32_t size);
void* hkOstream_operator_shl_hkOStream_2(void*, const char*);
MessageBuilder* hkOstream_operator_shl_hkStringPtr(MessageBuilder* builder, void* group);
void hkError_messageWarning(uint32_t code, const char* message, const char* file, uint32_t line);
void hkErrStream_dtor(MessageBuilder* builder);

int* hkxAttributeGroup_getMatrixValue(void* group, int* result, const char* name, bool warn, void* context)
{
    FoundAttribute* found = hkxAttributeGroup_findMatrixAttributeByName(group, name);
    if (found != 0)
    {
        hkMatrix4f_set4x4ColumnMajor(context, found->unk10);
        *result = 0;
    }
    else
    {
        if (warn)
        {
            LocalFrame frame;
            hkErrStream_ctor(&frame.message, frame.buffer, 0x200);

            MessageBuilder* builder = reinterpret_cast<MessageBuilder*>(hkOstream_operator_shl_hkOStream_2(&frame.message, string_1885));
            builder = reinterpret_cast<MessageBuilder*>(hkOstream_operator_shl_hkOStream_2(builder, name));
            builder = reinterpret_cast<MessageBuilder*>(hkOstream_operator_shl_hkOStream_2(builder, string_1882));
            builder = hkOstream_operator_shl_hkStringPtr(builder, group);
            reinterpret_cast<MessageBuilder*>(hkOstream_operator_shl_hkOStream_2(builder, string_1883));

            hkError_messageWarning(0xabbaab81, frame.buffer, string_1884, 0xc1);
            hkErrStream_dtor(&frame.message);
        }
        *result = 1;
    }
    return result;
}
}   // namespace ns_hkxAttributeGroup_getMatrixValue

// @f4 0x141a99b30
namespace ns_hkxAttributeGroup_findBoolAttributeByName {
extern unsigned char hkxSparselyAnimatedBoolClass[];
void hkxAttributeGroup_findAttributeObjectByName(void*, void*, void*);

void hkxAttributeGroup_findBoolAttributeByName(void* apArg1, void* apArg2)
{
    hkxAttributeGroup_findAttributeObjectByName(apArg1, apArg2, hkxSparselyAnimatedBoolClass);
}
}   // namespace ns_hkxAttributeGroup_findBoolAttributeByName

// @f4 0x141a99b50
namespace ns_hkxAttributeGroup_findIntAttributeByName {
extern unsigned char hkxSparselyAnimatedIntClass[];
void hkxAttributeGroup_findAttributeObjectByName(void*, void*, void*);

void hkxAttributeGroup_findIntAttributeByName(void* apArg1, void* apArg2)
{
    hkxAttributeGroup_findAttributeObjectByName(apArg1, apArg2, hkxSparselyAnimatedIntClass);
}
}   // namespace ns_hkxAttributeGroup_findIntAttributeByName

// @f4 0x141a99b70
namespace ns_hkxAttributeGroup_findEnumAttributeByName {
extern unsigned char hkxSparselyAnimatedEnumClass_2[];
void hkxAttributeGroup_findAttributeObjectByName(void*, void*, void*);

void hkxAttributeGroup_findEnumAttributeByName(void* apArg1, void* apArg2)
{
    hkxAttributeGroup_findAttributeObjectByName(apArg1, apArg2, hkxSparselyAnimatedEnumClass_2);
}
}   // namespace ns_hkxAttributeGroup_findEnumAttributeByName

// @f4 0x141a99b90
namespace ns_hkxAttributeGroup_findStringAttributeByName {
extern unsigned char hkxSparselyAnimatedStringClass[];
void hkxAttributeGroup_findAttributeObjectByName(void*, void*, void*);

void hkxAttributeGroup_findStringAttributeByName(void* apArg1, void* apArg2)
{
    hkxAttributeGroup_findAttributeObjectByName(apArg1, apArg2, hkxSparselyAnimatedStringClass);
}
}   // namespace ns_hkxAttributeGroup_findStringAttributeByName

// @f4 0x141a99bb0
namespace ns_hkxAttributeGroup_findFloatAttributeByName {
extern unsigned char hkxAnimatedFloatClass[];
void hkxAttributeGroup_findAttributeObjectByName(void*, void*, void*);

void hkxAttributeGroup_findFloatAttributeByName(void* apArg1, void* apArg2)
{
    hkxAttributeGroup_findAttributeObjectByName(apArg1, apArg2, hkxAnimatedFloatClass);
}
}   // namespace ns_hkxAttributeGroup_findFloatAttributeByName

// @f4 0x141a99bd0
namespace ns_hkxAttributeGroup_findVectorAttributeByName {
extern unsigned char hkxAnimatedVectorClass[];
void hkxAttributeGroup_findAttributeObjectByName(void*, void*, void*);

void hkxAttributeGroup_findVectorAttributeByName(void* apArg1, void* apArg2)
{
    hkxAttributeGroup_findAttributeObjectByName(apArg1, apArg2, hkxAnimatedVectorClass);
}
}   // namespace ns_hkxAttributeGroup_findVectorAttributeByName

// @f4 0x141a99bf0
namespace ns_hkxAttributeGroup_findQuaternionAttributeByName {
extern unsigned char hkxAnimatedQuaternionClass[];
void hkxAttributeGroup_findAttributeObjectByName(void*, void*, void*);

void hkxAttributeGroup_findQuaternionAttributeByName(void* apArg1, void* apArg2)
{
    hkxAttributeGroup_findAttributeObjectByName(apArg1, apArg2, hkxAnimatedQuaternionClass);
}
}   // namespace ns_hkxAttributeGroup_findQuaternionAttributeByName

// @f4 0x141a99c10
namespace ns_hkxAttributeGroup_findMatrixAttributeByName {
extern unsigned char hkxAnimatedMatrixClass[];
void hkxAttributeGroup_findAttributeObjectByName(void*, void*, void*);

void hkxAttributeGroup_findMatrixAttributeByName(void* apArg1, void* apArg2)
{
    hkxAttributeGroup_findAttributeObjectByName(apArg1, apArg2, hkxAnimatedMatrixClass);
}
}   // namespace ns_hkxAttributeGroup_findMatrixAttributeByName

// @f4 0x141a99c30
namespace ns_hkxAttributeGroup_findAttributeIndexByName {
extern uint64_t hkString_strCasecmp(uint64_t, uint64_t);

int hkxAttributeGroup_findAttributeIndexByName(int64_t argument1,uint64_t argument2)
{
  int value1;
  int value2;
  int64_t value3;

  value2 = 0;
  if (0 < *(int *)(argument1 + 0x10)) {
    value3 = 0;
    do {
      value1 = (int)hkString_strCasecmp((uint64_t)(*(uint64_t *)(value3 + *(int64_t *)(argument1 + 8)) & 0xfffffffffffffffe), (uint64_t)(argument2));
      if (value1 == 0) {
        return value2;
      }
      value2 = value2 + 1;
      value3 = value3 + 0x10;
    } while (value2 < *(int *)(argument1 + 0x10));
  }
  return -1;
}
}   // namespace ns_hkxAttributeGroup_findAttributeIndexByName

// @f4 0x141a99ef0
namespace ns_hkArrayUtil_construct_hkxAttribute {
struct Item16
{
    uint8_t unk00[0x10];
};

void hkxAttribute_ctor_void(Item16* item);

void hkArrayUtil_construct_hkxAttribute(Item16* items, int count)
{
    if (count <= 0)
        return;

    uint64_t remaining = (uint32_t)count;
    Item16* current = items;
    do
    {
        if (current != 0)
            hkxAttribute_ctor_void(current);
        current = (Item16*)((uint8_t*)current + 0x10);
        --remaining;
    } while (remaining != 0);
}
}   // namespace ns_hkArrayUtil_construct_hkxAttribute

// @f4 0x141a99fc0
namespace ns_hkxAttribute_ctor_hkxAttribute {
struct RefTarget
{
    uint32_t unk00;
    uint32_t unk04;
    union
    {
        uint32_t refCount;
        struct
        {
            uint16_t unk08;
            uint16_t flag;
        };
    };
    uint16_t unk0c;
    uint16_t unk0e;
};

struct Source
{
    uint64_t unk00;
    RefTarget* target;
};

struct Result
{
    uint64_t unk00;
    RefTarget* target;
};

void hkStringPtr_ctor_hkStringPtr(Result* result);

Result* hkxAttribute_ctor_hkxAttribute(Result* result, Source* source)
{
    hkStringPtr_ctor_hkStringPtr(result);

    RefTarget* target = source->target;
    if (target != 0 && target->flag != 0)
    {
        for (;;)
        {
            uint32_t old = target->refCount;
            uint32_t next = old + 1;
            uint32_t delta = (next ^ old) & 0xffff;
            uint32_t desired = delta ^ old;
            if (_InterlockedCompareExchange((long*)&target->refCount, (long)desired, (long)old) == (long)old)
                break;
        }
    }

    result->target = source->target;
    return result;
}
}   // namespace ns_hkxAttribute_ctor_hkxAttribute
