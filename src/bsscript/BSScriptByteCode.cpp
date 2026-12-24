// Functions of bsscript/BSScriptByteCode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <string.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <stdlib.h>
#include <algorithm>
#include <intrin.h>

// @f4 0x142788cb0
namespace ns_BSScript_ByteCode_Argument_operator_assign_BSScriptByteCode {
class BSFixedString;
void BSFixedString_operator_assign_BSFixedString(BSFixedString* string, const BSFixedString* source) throw();

// A pooled, shared string.  src: modding community
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other) throw();
    ~BSFixedString() throw();

    BSFixedString& operator=(const BSFixedString& other) throw()
    {
        BSFixedString_operator_assign_BSFixedString(this, &other);
        return *this;
    }

    void* data;
};

#pragma pack(push, 4)
// A value that is either a string (types 1, 2 and 8) or a plain 32-bit value (types 0 and 3 to 7).
struct TaggedValue {
    static bool IsString(int32_t type) throw() { return type == 1 || type == 2 || type == 8; }

    BSFixedString& Text() throw() { return *reinterpret_cast<BSFixedString*>(storage); }
    const BSFixedString& Text() const throw() { return *reinterpret_cast<const BSFixedString*>(storage); }
    uint32_t& Raw() throw() { return *reinterpret_cast<uint32_t*>(storage); }
    const uint32_t& Raw() const throw() { return *reinterpret_cast<const uint32_t*>(storage); }

    TaggedValue& BSScript_ByteCode_Argument_operator_assign_BSScriptByteCode(const TaggedValue& other) throw();

    int32_t type;
    uint8_t storage[8];
};
#pragma pack(pop)

// Takes over the other value, ending or starting the string as the old and new types require.
TaggedValue& TaggedValue::BSScript_ByteCode_Argument_operator_assign_BSScriptByteCode(const TaggedValue& other) throw()
{
    int32_t oldType = type;
    type = other.type;
    switch (type) {
    case 1:
    case 2:
    case 8:
        if (IsString(oldType)) {
            Text() = other.Text();
        } else {
            new (&Text()) BSFixedString(other.Text());
        }
        break;
    case 0:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        if (IsString(oldType)) {
            Text().~BSFixedString();
        }
        Raw() = other.Raw();
        break;
    }
    return *this;
}
}   // namespace ns_BSScript_ByteCode_Argument_operator_assign_BSScriptByteCode

// @f4 0x142788d80
namespace ns_BSScript_ByteCode_Argument_Swap {
extern "C" void* imp_memcpy_s;

extern "C" void BSScript_ByteCode_Argument_Swap(void* a, void* b)
{
    if (b == a) {
        return;
    }
    void* rbx = a;
    uint32_t r8d = *static_cast<uint32_t*>(b);
    uint32_t eax = *static_cast<uint32_t*>(a);
    *static_cast<uint32_t*>(b) = eax;
    *static_cast<uint32_t*>(a) = r8d;
    void* rdi = static_cast<uint8_t*>(b) + 4;
    uint8_t buf[8];
    reinterpret_cast<void(*)(void*, size_t, const void*, size_t)>(imp_memcpy_s)(buf, 8, rdi, 8);
    reinterpret_cast<void(*)(void*, size_t, const void*, size_t)>(imp_memcpy_s)(rdi, 8, static_cast<uint8_t*>(rbx) + 4, 8);
    reinterpret_cast<void(*)(void*, size_t, const void*, size_t)>(imp_memcpy_s)(static_cast<uint8_t*>(rbx) + 4, 8, buf, 8);
}
}   // namespace ns_BSScript_ByteCode_Argument_Swap

// @f4 0x142788e00
namespace ns_BSScript_ByteCode_Argument_GetVarName {
struct Object;

struct Object
{
    int m0; // +0x0
    unsigned char m4; // +0x4
};

extern int BSFixedString_QEmptyString_local_static_guard;
extern unsigned char string_2[];
extern unsigned char BSFixedString_QEmptyString_empty[];
void* BSFixedString_ctor_char(void*, void*);
void BSFixedString_operator_assign_BSFixedString(void*, void*);
void* atexit_atonexit(void (*)());
void atexit_BSFixedString_QEmptyString_empty();

void BSScript_ByteCode_Argument_GetVarName(Object* apArg1, void* apArg2)
{
    if (apArg1->m0 != 1)
    {
        if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
        {
            BSFixedString_QEmptyString_local_static_guard = BSFixedString_QEmptyString_local_static_guard | 1;
            BSFixedString_ctor_char(BSFixedString_QEmptyString_empty, string_2);
            atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
        }
        BSFixedString_operator_assign_BSFixedString(apArg2, BSFixedString_QEmptyString_empty);
        return;
    }
    BSFixedString_operator_assign_BSFixedString(apArg2, &apArg1->m4);
}
}   // namespace ns_BSScript_ByteCode_Argument_GetVarName

// @f4 0x142788e70
namespace ns_BSScript_ByteCode_Argument_GetStringLiteral {
extern "C" void BSFixedString_ctor_char(void* a, void* b);
extern "C" void atexit_atonexit(void* a);
extern "C" void BSFixedString_operator_assign_BSFixedString(void* a, void* b);
extern "C" int BSFixedString_QEmptyString_local_static_guard;
extern "C" char BSFixedString_QEmptyString_empty;
extern "C" char string_2;
extern "C" char atexit_BSFixedString_QEmptyString_empty_address;

extern "C" void BSScript_ByteCode_Argument_GetStringLiteral(void* self, void* out)
{
    if (*reinterpret_cast<int*>(self) != 2) {
        int flags = BSFixedString_QEmptyString_local_static_guard;
        if ((flags & 1) == 0) {
            BSFixedString_QEmptyString_local_static_guard = flags | 1;
            BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &string_2);
            atexit_atonexit(&atexit_BSFixedString_QEmptyString_empty_address);
        }
        BSFixedString_operator_assign_BSFixedString(out, &BSFixedString_QEmptyString_empty);
    } else {
        BSFixedString_operator_assign_BSFixedString(out, reinterpret_cast<char*>(self) + 4);
    }
}
}   // namespace ns_BSScript_ByteCode_Argument_GetStringLiteral

// @f4 0x142788ee0
namespace ns_BSScript_ByteCode_Argument_GetTypeName {
struct Object;

struct Object
{
    int m0; // +0x0
    unsigned char m4; // +0x4
};

extern int BSFixedString_QEmptyString_local_static_guard;
extern unsigned char string_2[];
extern unsigned char BSFixedString_QEmptyString_empty[];
void* BSFixedString_ctor_char(void*, void*);
void BSFixedString_operator_assign_BSFixedString(void*, void*);
void* atexit_atonexit(void (*)());
void atexit_BSFixedString_QEmptyString_empty();

void BSScript_ByteCode_Argument_GetTypeName(Object* apArg1, void* apArg2)
{
    if (apArg1->m0 != 8)
    {
        if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
        {
            BSFixedString_QEmptyString_local_static_guard = BSFixedString_QEmptyString_local_static_guard | 1;
            BSFixedString_ctor_char(BSFixedString_QEmptyString_empty, string_2);
            atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
        }
        BSFixedString_operator_assign_BSFixedString(apArg2, BSFixedString_QEmptyString_empty);
        return;
    }
    BSFixedString_operator_assign_BSFixedString(apArg2, &apArg1->m4);
}
}   // namespace ns_BSScript_ByteCode_Argument_GetTypeName

// @f4 0x142788f50
namespace ns_BSScript_ByteCode_Argument_GetIntLiteral {
struct Variant {
    uint32_t type;   // 00
    uint32_t value;  // 04
};

// The value when the variant holds type 3, otherwise 0.
void BSScript_ByteCode_Argument_GetIntLiteral(const Variant* variant, uint32_t* result)
{
    if (variant->type != 3) {
        *result = 0;
    } else {
        *result = variant->value;
    }
}
}   // namespace ns_BSScript_ByteCode_Argument_GetIntLiteral

// @f4 0x142788f70
namespace ns_BSScript_ByteCode_Argument_GetFloatLiteral {
struct Variant {
    uint32_t type;   // 00
    uint32_t value;  // 04
};

// The value when the variant holds type 4, otherwise 0.
void BSScript_ByteCode_Argument_GetFloatLiteral(const Variant* variant, uint32_t* result)
{
    if (variant->type != 4) {
        *result = 0;
    } else {
        *result = variant->value;
    }
}
}   // namespace ns_BSScript_ByteCode_Argument_GetFloatLiteral

// @f4 0x142788f90
namespace ns_BSScript_ByteCode_Argument_GetBoolLiteral {
struct Variant {
    uint32_t type;   // 00
    uint32_t value;  // 04
};

// True when the variant holds type 5 with a non-zero value.
void BSScript_ByteCode_Argument_GetBoolLiteral(const Variant* variant, bool* result)
{
    if (variant->type == 5 && variant->value) {
        *result = true;
        return;
    }
    *result = false;
}
}   // namespace ns_BSScript_ByteCode_Argument_GetBoolLiteral

// @f4 0x142788fb0
namespace ns_BSScript_ByteCode_Argument_GetLocalVarIndex {
struct Variant {
    uint32_t type;   // 00
    uint32_t value;  // 04
};

// The value when the variant holds type 6, otherwise -1.
void BSScript_ByteCode_Argument_GetLocalVarIndex(const Variant* variant, uint32_t* result)
{
    if (variant->type == 6) {
        *result = variant->value;
        return;
    }
    *result = 0xFFFFFFFF;
}
}   // namespace ns_BSScript_ByteCode_Argument_GetLocalVarIndex

// @f4 0x142788fd0
namespace ns_BSScript_ByteCode_Argument_GetMemberVarIndex {
struct Variant {
    uint32_t type;   // 00
    uint32_t value;  // 04
};

// The value when the variant holds type 7, otherwise -1.
void BSScript_ByteCode_Argument_GetMemberVarIndex(const Variant* variant, uint32_t* result)
{
    if (variant->type == 7) {
        *result = variant->value;
        return;
    }
    *result = 0xFFFFFFFF;
}
}   // namespace ns_BSScript_ByteCode_Argument_GetMemberVarIndex

// @f4 0x142788ff0
namespace ns_BSScript_ByteCode_Argument_CreateVariable {
struct Value {
    uint32_t type;   // 00
    uint32_t data;   // 04
    uint32_t extra;  // 08
};
void BSFixedString_operator_assign_BSFixedString(void* data);

// Initializes to type 1 and runs BSFixedString_operator_assign_BSFixedString on the payload.
Value* BSScript_ByteCode_Argument_CreateVariable(Value* value)
{
    uint32_t* data = &value->data;
    *reinterpret_cast<uint64_t*>(data) = 0;
    *data = 0;
    value->type = 1;
    BSFixedString_operator_assign_BSFixedString(data);
    return value;
}
}   // namespace ns_BSScript_ByteCode_Argument_CreateVariable

// @f4 0x142789020
namespace ns_BSScript_ByteCode_Argument_CreateStringLiteral {
uint64_t BSFixedString_operator_assign_BSFixedString(uint64_t);

uint64_t BSScript_ByteCode_Argument_CreateStringLiteral(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>((arg1 + 4)) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>((arg1 + 4)) = 0;
    *reinterpret_cast<uint32_t*>(arg1) = 2;
    BSFixedString_operator_assign_BSFixedString((arg1 + 4));
    return arg1;
}
}   // namespace ns_BSScript_ByteCode_Argument_CreateStringLiteral

// @f4 0x142789050
namespace ns_BSScript_ByteCode_Argument_CreateTypeName {
uint64_t BSFixedString_operator_assign_BSFixedString(uint64_t);

uint64_t BSScript_ByteCode_Argument_CreateTypeName(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>((arg1 + 4)) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>((arg1 + 4)) = 0;
    *reinterpret_cast<uint32_t*>(arg1) = 8;
    BSFixedString_operator_assign_BSFixedString((arg1 + 4));
    return arg1;
}
}   // namespace ns_BSScript_ByteCode_Argument_CreateTypeName

// @f4 0x142789080
namespace ns_BSScript_ByteCode_Argument_CreateIntLiteral {
struct Object
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint32_t unknown008;
};

Object* BSScript_ByteCode_Argument_CreateIntLiteral(Object* object, uint32_t value)
{
    memset(&object->unknown004, 0, 8);
    object->unknown000 = 3;
    object->unknown004 = value;
    return object;
}
}   // namespace ns_BSScript_ByteCode_Argument_CreateIntLiteral

// @f4 0x1427890a0
namespace ns_BSScript_ByteCode_Argument_CreateFloatLiteral {
struct Argument
{
    uint32_t kType;
    char cValBuffer[8];
};

Argument BSScript_ByteCode_Argument_CreateFloatLiteral(float afValue)
{
    Argument result;
    memset(result.cValBuffer, 0, sizeof(result.cValBuffer));
    *(uint64_t*)&result.kType = 4;
    *(float*)result.cValBuffer = afValue;
    return result;
}
}   // namespace ns_BSScript_ByteCode_Argument_CreateFloatLiteral

// @f4 0x1427890c0
namespace ns_BSScript_ByteCode_Argument_CreateBoolLiteral {
#pragma pack(push, 4)
// Reasoned: a typed value (type word, then an 8-byte payload); built as type 5 from a bool.
struct BSScript_ByteCode_Argument_CreateBoolLiteral_Value
{
    BSScript_ByteCode_Argument_CreateBoolLiteral_Value* BSScript_ByteCode_Argument_CreateBoolLiteral(bool value);

    uint32_t type; // 0x00
    union
    {
        uint64_t raw; // 0x04 (the struct is 4-byte packed)
        uint32_t u32;
    };
};
#pragma pack(pop)

BSScript_ByteCode_Argument_CreateBoolLiteral_Value* BSScript_ByteCode_Argument_CreateBoolLiteral_Value::BSScript_ByteCode_Argument_CreateBoolLiteral(bool value)
{
    raw = 0;
    new (&type) uint32_t(5);
    u32 = value ? 1 : 0;
    return this;
}
}   // namespace ns_BSScript_ByteCode_Argument_CreateBoolLiteral

// @f4 0x1427890e0
namespace ns_BSScript_ByteCode_Argument_CreateLocalVariable {
struct Object
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint32_t unknown008;
};

Object* BSScript_ByteCode_Argument_CreateLocalVariable(Object* object, uint32_t value)
{
    memset(&object->unknown004, 0, 8);
    object->unknown000 = 6;
    object->unknown004 = value;
    return object;
}
}   // namespace ns_BSScript_ByteCode_Argument_CreateLocalVariable

// @f4 0x142789100
namespace ns_BSScript_ByteCode_Argument_CreateMemberVariable {
struct Object
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint32_t unknown008;
};

Object* BSScript_ByteCode_Argument_CreateMemberVariable(Object* object, uint32_t value)
{
    memset(&object->unknown004, 0, 8);
    object->unknown000 = 7;
    object->unknown004 = value;
    return object;
}
}   // namespace ns_BSScript_ByteCode_Argument_CreateMemberVariable

// @f4 0x142789360
namespace ns_BSScript_ByteCode_Argument_WriteBitStream {
class BSBitWriter;

struct FixedString
{
    uint64_t handle;
};

extern "C" void BSBitWriter_Write(void* writer, int64_t value, int64_t bits);
extern "C" void BSFixedString_ctor_BSFixedString(FixedString* dest, const FixedString* src);

extern uint8_t lambda_1472f570_operator_call_helper[];

// src: PC_PDB_2019 0x142789360
namespace BSScript {
namespace ByteCode {

class Argument {
public:
    int kType;
    char cValBuffer[8];
    static void WriteBitStream(BSBitWriter& arDest, Argument const& arArgument, unsigned int auiLocalVarBits, unsigned int auiMemberVarBits);
};

void Argument::WriteBitStream(BSBitWriter& arDest, Argument const& arArgument, unsigned int auiLocalVarBits, unsigned int auiMemberVarBits)
{
    BSBitWriter_Write(&arDest, arArgument.kType, 4);

    switch (arArgument.kType)
    {
    case 1:
    case 2:
    case 8:
    {
        FixedString uitempFixedStringStorage;
        BSFixedString_ctor_BSFixedString(&uitempFixedStringStorage, (const FixedString*)arArgument.cValBuffer);
        BSBitWriter_Write(&arDest, uitempFixedStringStorage.handle >> 2, 0x3e);
        break;
    }
    case 3:
    {
        int32_t raw = *(int32_t const*)arArgument.cValBuffer;
        uint32_t zipped;
        if (raw >= 0)
            zipped = (uint32_t)raw * 2;
        else
            zipped = 0xffffffffu - (uint32_t)raw * 2;

        if (zipped < 0x20)
        {
            BSBitWriter_Write(&arDest, zipped | 0x20, 6);
        }
        else
        {
            BSBitWriter_Write(&arDest, zipped & 0x1f, 6);
            uint32_t rest = zipped >> 5;
            if (rest < 0x100)
            {
                BSBitWriter_Write(&arDest, rest | 0x100, 9);
            }
            else
            {
                BSBitWriter_Write(&arDest, rest & 0xff, 9);
                BSBitWriter_Write(&arDest, rest >> 8, 0x13);
            }
        }
        break;
    }
    case 4:
        BSBitWriter_Write(&arDest, *(uint32_t const*)arArgument.cValBuffer, 0x20);
        break;
    case 5:
        BSBitWriter_Write(&arDest, *(int32_t const*)arArgument.cValBuffer != 0, 1);
        break;
    case 6:
        BSBitWriter_Write(&arDest, *(int32_t const*)arArgument.cValBuffer, auiLocalVarBits);
        break;
    case 7:
        BSBitWriter_Write(&arDest, *(int32_t const*)arArgument.cValBuffer, auiMemberVarBits);
        break;
    default:
        break;
    }
}

}
}
}   // namespace ns_BSScript_ByteCode_Argument_WriteBitStream

// @f4 0x1427894b0
namespace ns_BSScript_ByteCode_Argument_ReleaseBitStream {
// BSScript::ByteCode::Argument::ReleaseBitStream: steps a bit reader over one packed instruction argument, releasing the
// pool reference of a string payload.

namespace BSStringPool
{
    class Entry;
}

class BSFixedString
{
public:
    ~BSFixedString();

    BSStringPool::Entry* pData;    // 00
};

class BSBitReader
{
public:
    unsigned __int64 Read(unsigned __int64 auiBits);

    // Reads up to 64 - 7 bits without a call.
    __forceinline unsigned __int64 ReadInline(unsigned __int64 auiBits)
    {
        unsigned __int64* pData = pPtr;
        unsigned __int64 uiEnd = uiBitOffset + auiBits;
        unsigned __int64 uiValue = *pData >> uiBitOffset;
        if (uiEnd > 64)
            uiValue += pData[1] << (64 - uiBitOffset);
        uiBitOffset = uiEnd & 63;
        pPtr = pData + (uiEnd >> 6);
        return uiValue & ((1ui64 << auiBits) - 1);
    }

    void Skip(__int64 aiBits)
    {
        __int64 iEnd = uiBitOffset + aiBits;
        pPtr += iEnd >> 6;
        uiBitOffset = iEnd & 63;
    }

    unsigned __int64* pPtr;          // 00
    unsigned __int64 uiBitOffset;    // 08
};

namespace BSScript
{
    namespace ByteCode
    {
        class Argument
        {
        public:
            enum Type
            {
                kNone = 0,
                kNullType = 1,
                kObject = 2,
                kIdentifier = 3,
                kInt = 4,
                kBool = 5,
                kLocalVar = 6,
                kMemberVar = 7,
                kFloat = 8
            };

            static void ReleaseBitStream(BSBitReader& arStream, unsigned int auiLocalVarBits, unsigned int auiMemberVarBits);

            Type kType;            // 00
            char cValBuffer[8];    // 04
        };
    }
}

// src: PC_PDB_2019 0x1427894b0
void BSScript::ByteCode::Argument::ReleaseBitStream(BSBitReader& arStream, unsigned int auiLocalVarBits, unsigned int auiMemberVarBits)
{
    switch ((Type)arStream.ReadInline(4))
    {
    case kNullType:
    case kObject:
    case kFloat:
    {
        BSFixedString kString;
        kString.pData = reinterpret_cast<BSStringPool::Entry*>(arStream.ReadInline(62) << 2);
        break;
    }
    case kIdentifier:
    {
        unsigned int uiLow = (unsigned int)arStream.Read(6);
        if (uiLow & 0x20)
            break;
        unsigned int uiIndex = ((unsigned int)arStream.Read(9) << 5) + uiLow;
        if (uiIndex & 0x2000)
            break;
        arStream.Skip(19);
        break;
    }
    case kInt:
        arStream.Skip(32);
        break;
    case kBool:
        arStream.Skip(1);
        break;
    case kLocalVar:
        arStream.Skip(auiLocalVarBits);
        break;
    case kMemberVar:
        arStream.Skip(auiMemberVarBits);
        break;
    }
}
}   // namespace ns_BSScript_ByteCode_Argument_ReleaseBitStream

// @f4 0x142789640
namespace ns_BSScript_ByteCode_Argument_SkipBitStream {
// BSScript::ByteCode::Argument::SkipBitStream: steps a bit reader over one packed instruction argument (a 4-bit type,
// then the type's payload) without decoding it.

class BSBitReader
{
public:
    unsigned __int64 Read(unsigned __int64 auiBits);

    // Reads up to 64 - 7 bits without a call.
    unsigned __int64 ReadInline(unsigned __int64 auiBits)
    {
        unsigned __int64* pData = pPtr;
        unsigned __int64 uiEnd = uiBitOffset + auiBits;
        unsigned __int64 uiValue = *pData >> uiBitOffset;
        if (uiEnd > 64)
            uiValue += pData[1] << (64 - uiBitOffset);
        uiBitOffset = uiEnd & 63;
        pPtr = pData + (uiEnd >> 6);
        return uiValue & ((1ui64 << auiBits) - 1);
    }

    void Skip(__int64 aiBits)
    {
        __int64 iEnd = uiBitOffset + aiBits;
        pPtr += iEnd >> 6;
        uiBitOffset = iEnd & 63;
    }

    unsigned __int64* pPtr;          // 00
    unsigned __int64 uiBitOffset;    // 08
};

namespace BSScript
{
    namespace ByteCode
    {
        class Argument
        {
        public:
            enum Type
            {
                kNone = 0,
                kNullType = 1,
                kObject = 2,
                kIdentifier = 3,
                kInt = 4,
                kBool = 5,
                kLocalVar = 6,
                kMemberVar = 7,
                kFloat = 8
            };

            static void SkipBitStream(BSBitReader& arStream, unsigned int auiLocalVarBits, unsigned int auiMemberVarBits);

            Type kType;            // 00
            char cValBuffer[8];    // 04
        };
    }
}

// src: PC_PDB_2019 0x142789640
void BSScript::ByteCode::Argument::SkipBitStream(BSBitReader& arStream, unsigned int auiLocalVarBits, unsigned int auiMemberVarBits)
{
    switch ((Type)arStream.ReadInline(4))
    {
    case kNullType:
    case kObject:
    case kFloat:
        arStream.Skip(62);
        break;
    case kIdentifier:
    {
        unsigned int uiLow = (unsigned int)arStream.Read(6);
        if (uiLow & 0x20)
            break;
        unsigned int uiIndex = (unsigned int)((arStream.Read(9) << 5) + uiLow);
        if (uiIndex & 0x2000)
            break;
        arStream.Skip(19);
        break;
    }
    case kInt:
        arStream.Skip(32);
        break;
    case kBool:
        arStream.Skip(1);
        break;
    case kLocalVar:
        arStream.Skip(auiLocalVarBits);
        break;
    case kMemberVar:
        arStream.Skip(auiMemberVarBits);
        break;
    }
}
}   // namespace ns_BSScript_ByteCode_Argument_SkipBitStream

// @f4 0x142789770
namespace ns_BSScript_ByteCode_Argument_GetBitStreamSize {
// src: PC_PDB_2019 0x142789770
// BSScript::ByteCode::Argument::GetBitStreamSize

namespace BSScript
{
namespace ByteCode
{

class Argument
{
public:
    int32_t type;
    int32_t value;

    uint32_t GetBitStreamSize(uint32_t auiLocalVarBits, uint32_t auiMemberVarBits) const;
};

uint32_t Argument::GetBitStreamSize(uint32_t auiLocalVarBits, uint32_t auiMemberVarBits) const
{
    uint32_t uiSize = 4;
    switch (type)
    {
    case 1:
    case 2:
    case 8:
        uiSize = 0x42;
        break;
    case 3:
        {
            int32_t iValue = value;
            uint32_t uiValue;
            if (iValue >= 0)
                uiValue = static_cast<uint32_t>(iValue) * 2;
            else
                uiValue = 0xFFFFFFFE - static_cast<uint32_t>(iValue) * 2;
            uiSize = 0xA;
            if (uiValue >= 0x20)
            {
                uiValue &= 0xFFFFFFE0;
                uiSize = 0x13;
                if (uiValue >= 0x2000)
                    uiSize = 0x26;
            }
        }
        break;
    case 4:
        uiSize = 0x24;
        break;
    case 5:
        uiSize = 5;
        break;
    case 6:
        uiSize = auiLocalVarBits + 4;
        break;
    case 7:
        uiSize = auiMemberVarBits + 4;
        break;
    }
    return uiSize;
}

} // namespace ByteCode
} // namespace BSScript
}   // namespace ns_BSScript_ByteCode_Argument_GetBitStreamSize

// @f4 0x1427898e0
namespace ns_BSScript_ByteCode_Argument_WriteToStorage {
namespace BSStorageDefs {
enum ErrorCode { kNone = 0 };
struct StreamBuffer {
  size_t Capacity;
  MemoryManager::AutoScrapBuffer Buffer;
  unsigned char *pHead;
};
} // namespace BSStorageDefs

class BSStorage {
public:
  virtual ~BSStorage();
  virtual unsigned __int64 GetSize() const = 0;
  virtual unsigned __int64 GetPosition() const = 0;
  virtual int Seek(unsigned __int64, int) const = 0;
  virtual int Read(unsigned __int64, unsigned char *) const = 0;
  virtual int Write(unsigned __int64, const unsigned char *) = 0;
  unsigned references;

  BSStorageDefs::StreamBuffer *upStreamBuffer;
  bool UseStreamBuffer;

protected:
  BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 aSize);

public:
  template <class T> BSStorageDefs::ErrorCode Write(T akValue);
  template <class T> int WriteData(T value) {
    int error;
    if (UseStreamBuffer && upStreamBuffer) {
      error = PrepareStreamBuffer(sizeof(T));
      if (!error) {
        BSStorageDefs::StreamBuffer *active = upStreamBuffer;
        *reinterpret_cast<T *>(active->pHead) = value;
        active->pHead += sizeof(T);
      }
    } else {
      error = Write(sizeof(T), reinterpret_cast<const unsigned char *>(&value));
    }
    return error;
  }
};

namespace BSScript {
namespace Internal {
class WritableStringTable {
public:
  bool WriteString(BSStorage &arOutput, const BSFixedString &aString) const;
};
} // namespace Internal

} // namespace BSScript

extern void BSFixedString_ctor_void(BSFixedString *);
extern void BSFixedString_ctor_char(BSFixedString *, const char *);
extern void BSFixedString_dtor(BSFixedString *);
extern BSFixedString &BSFixedString_operator_assign_BSFixedString(BSFixedString *, const BSFixedString &);
extern void atexit_BSFixedString_QEmptyString_empty();
extern unsigned BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;

namespace BSScript {
namespace ByteCode {
struct ScopedString : BSFixedString {
  ScopedString() { BSFixedString_ctor_void(this); }
  ~ScopedString() { BSFixedString_dtor(this); }
};

class Argument {
  enum Type {
    None,
    Identifier,
    String,
    Integer,
    Float,
    Boolean,
    Local,
    Member,
    Property
  };
  Type kType;
  char cValBuffer[8];
  template <Type T> __forceinline void GetString(BSFixedString &out) const {
    if (kType != T) {
      if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
        atexit(atexit_BSFixedString_QEmptyString_empty);
      }
      BSFixedString_operator_assign_BSFixedString(&out, BSFixedString_QEmptyString_empty);
    } else
      BSFixedString_operator_assign_BSFixedString(&out, *reinterpret_cast<const BSFixedString *>(cValBuffer));
  }

public:
  bool WriteToStorage(const Internal::WritableStringTable &, BSStorage &) const
      throw(); // Q14: serialization has no unwind frame
};

// src: PC_PDB_2019 0x1427898e0
bool Argument::WriteToStorage(
    const Internal::WritableStringTable &akStringTable,
    BSStorage &arkOutput) const throw() {
  bool success = arkOutput.WriteData(static_cast<unsigned char>(kType)) == 0;
  switch (kType) {
  case None:
    break;
  case Identifier: {
    ScopedString sstring;
    GetString<Identifier>(sstring);
    success = success && akStringTable.WriteString(arkOutput, sstring);
    break;
  }
  case String: {
    ScopedString sstring;
    GetString<String>(sstring);
    success = success && akStringTable.WriteString(arkOutput, sstring);
    break;
  }
  case Property: {
    ScopedString sstring;
    GetString<Property>(sstring);
    success = success && akStringTable.WriteString(arkOutput, sstring);
    break;
  }
  case Integer:
    success =
        success && !arkOutput.Write(*reinterpret_cast<const int *>(cValBuffer));
    break;
  case Float:
    success = success &&
              !arkOutput.Write(*reinterpret_cast<const float *>(cValBuffer));
    break;
  case Boolean: {
    bool value = *reinterpret_cast<const int *>(cValBuffer) != 0;
    success =
        success && !arkOutput.Write(static_cast<unsigned char>(value ? 1 : 0));
    break;
  }
  default:
    success = false;
  }
  return success;
}
} // namespace ByteCode
} // namespace BSScript
}   // namespace ns_BSScript_ByteCode_Argument_WriteToStorage

// @f4 0x14278a040
namespace ns_BSScript_ByteCode_PackedInstructionStream_ctor_void {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* BSScript_ByteCode_PackedInstructionStream_ctor_void(TwoPointers* ptr)
{
    ptr->first = nullptr;
    ptr->second = nullptr;
    return ptr;
}
}   // namespace ns_BSScript_ByteCode_PackedInstructionStream_ctor_void

// @f4 0x14278a060
namespace ns_BSScript_ByteCode_PackedInstructionStream_dtor {
void BSScript_ByteCode_PackedInstructionStream_RemoveInstructions();

void BSScript_ByteCode_PackedInstructionStream_dtor(void)
{
    BSScript_ByteCode_PackedInstructionStream_RemoveInstructions();
    return;
}
}   // namespace ns_BSScript_ByteCode_PackedInstructionStream_dtor

// @f4 0x14278a070
namespace ns_BSScript_ByteCode_PackedInstructionStream_Adopt {
extern "C" void BSScript_ByteCode_PackedInstructionStream_RemoveInstructions(void* self);

struct Cls {
    uint32_t f00;
    uint16_t f04;
    uint8_t f06;
    uint8_t f07;
    void* f08;
};

extern "C" uint32_t BSScript_ByteCode_PackedInstructionStream_Adopt(Cls* self, Cls* src)
{
    BSScript_ByteCode_PackedInstructionStream_RemoveInstructions(self);
    self->f00 = src->f00;
    self->f04 = src->f04;
    self->f06 = src->f06;
    self->f07 = src->f07;
    self->f08 = src->f08;
    src->f00 = 0;
    src->f04 = 0;
    src->f06 = 0;
    src->f07 = 0;
    src->f08 = nullptr;
    return 0;
}
}   // namespace ns_BSScript_ByteCode_PackedInstructionStream_Adopt

// @f4 0x14278a0d0
namespace ns_BSScript_ByteCode_PackedInstructionStream_GetInstructionCount {
extern void BSScript_ByteCode_PackedInstructionStream_GetInstructionNumberForOffset(void* context, unsigned int value);
void BSScript_ByteCode_PackedInstructionStream_GetInstructionCount(unsigned int* value)
{
    BSScript_ByteCode_PackedInstructionStream_GetInstructionNumberForOffset(value, *value);
}
}   // namespace ns_BSScript_ByteCode_PackedInstructionStream_GetInstructionCount

// @f4 0x14278a0e0
namespace ns_BSScript_ByteCode_PackedInstructionStream_GetOffsetForInstructionNumber {
// src: PC_PDB_2019 0x14278a0e0 (BSScript::ByteCode::PackedInstructionStream::GetOffsetForInstructionNumber, BSScript/BSScriptByteCode.cpp)
// Walks the packed instruction bits and returns the bit offset where the given instruction starts
// (the end of the stream if it is past the end or the stream is malformed).

// src: PC_PDB_2019 (BSBitReader: reads a bit stream a 64-bit word at a time)
class BSBitReader
{
public:
    BSBitReader(const void* apData, unsigned int auiBitOffset)
        : pCurrent((const uint64_t*)apData + (auiBitOffset >> 6)), uiBit(auiBitOffset & 63)
    {
    }

    unsigned int GetBitOffset(const void* apStart) const
    {
        return (unsigned int)(((const char*)pCurrent - (const char*)apStart) * 8 + uiBit);
    }

    const uint64_t* pCurrent;   // 00
    uint64_t uiBit;             // 08
};

namespace BSScript
{
namespace ByteCode
{
    // src: PC_PDB_2019 (BSScript::ByteCode::Argument)
    class Argument
    {
    public:
        static void SkipBitStream(BSBitReader& arStream, unsigned int auiA, unsigned int auiB);
    };

    // src: PC_PDB_2019 (BSScript::ByteCode::PackedInstructionStream)
    class PackedInstructionStream
    {
    public:
        unsigned int GetOffsetForInstructionNumber(unsigned int auiInstructionNumber) const;

    private:
        bool ScanInstruction(BSBitReader& arStream, void (*apArgumentFunc)(BSBitReader&, unsigned int, unsigned int)) const;

        unsigned int uiNumInstructionBits;      // 00
        unsigned short usJumpTargetBitCount;    // 04
        unsigned char ubLocalVariableBitCount;  // 06
        unsigned char ubMemberVariableBitCount; // 07
        void* pkInstructions;                   // 08
    };

    unsigned int PackedInstructionStream::GetOffsetForInstructionNumber(unsigned int auiInstructionNumber) const
    {
        unsigned int uiInstruction = 0;
        const void* pStart = pkInstructions;
        BSBitReader stream(pStart, 0);
        bool bValid = true;
        while (bValid && stream.GetBitOffset(pStart) < uiNumInstructionBits && uiInstruction < auiInstructionNumber)
        {
            ++uiInstruction;
            bValid = ScanInstruction(stream, Argument::SkipBitStream);
        }

        if (!bValid || stream.GetBitOffset(pStart) >= uiNumInstructionBits)
            stream = BSBitReader(pStart, uiNumInstructionBits);

        return stream.GetBitOffset(pStart);
    }
}
}
}   // namespace ns_BSScript_ByteCode_PackedInstructionStream_GetOffsetForInstructionNumber

// @f4 0x14278a1b0
namespace ns_BSScript_ByteCode_PackedInstructionStream_GetInstructionNumberForOffset {
// src: PDB 1.10.155

class BSBitReader
{
public:
    const uint8_t* m_pData;
    uint64_t m_uiBit;
};

namespace BSScript
{
namespace ByteCode
{
class Argument
{
public:
    static void SkipBitStream(BSBitReader& reader, uint32_t arg1, uint32_t arg2);
};

class PackedInstructionStream
{
public:
    int32_t GetInstructionNumberForOffset(uint32_t offset) const;

private:
    bool ScanInstruction(BSBitReader& reader, void (*skipBitStream)(BSBitReader&, uint32_t, uint32_t)) const;

    uint8_t m_reserved[8];
    const uint8_t* m_pData;
};

int32_t PackedInstructionStream::GetInstructionNumberForOffset(uint32_t offset) const
{
    const uint8_t* data = m_pData;
    uint32_t number = 0;
    bool ok = true;
    BSBitReader reader = { data, 0 };

    while (ok && static_cast<uint32_t>(static_cast<uint32_t>(reader.m_pData - data) * 8 + reader.m_uiBit) < offset)
    {
        ++number;
        ok = ScanInstruction(reader, &Argument::SkipBitStream);
    }

    if (ok && static_cast<uint32_t>(static_cast<uint32_t>(reader.m_pData - data) * 8 + reader.m_uiBit) == offset)
        return number;

    return -1;
}
}
}
}   // namespace ns_BSScript_ByteCode_PackedInstructionStream_GetInstructionNumberForOffset

// @f4 0x14278a250
namespace ns_BSScript_ByteCode_PackedInstructionStream_InstructionFunctor_dtor {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char BSScript_ByteCode_PackedInstructionStream_InstructionFunctor_vftable[];
}

void BSScript_ByteCode_PackedInstructionStream_InstructionFunctor_dtor(void* self)
{
    *(void**)self = BSScript_ByteCode_PackedInstructionStream_InstructionFunctor_vftable;
}
}   // namespace ns_BSScript_ByteCode_PackedInstructionStream_InstructionFunctor_dtor

// @f4 0x14278a5f0
namespace ns_BSScript_ByteCode_PackedInstructionStream_GetChecksum {
struct BitArrayView
{
    uint32_t bitCount;
    const uint32_t* words;

    uint32_t BSScript_ByteCode_PackedInstructionStream_GetChecksum() const;
};

void BSCRC32_GenerateCRC_u_int_void_u_int_u_int(uint32_t* checksum, const void* data, uint32_t bytes, uint32_t seed);

uint32_t BitArrayView::BSScript_ByteCode_PackedInstructionStream_GetChecksum() const
{
    const uint32_t* data = words;
    uint32_t checksum = 0;
    if (data && bitCount)
    {
        const uint32_t bytes = ((bitCount + 31) >> 3) & ~3u;
        BSCRC32_GenerateCRC_u_int_void_u_int_u_int(&checksum, data, bytes, 0);
        return checksum;
    }
    return 0;
}
}   // namespace ns_BSScript_ByteCode_PackedInstructionStream_GetChecksum

// @f4 0x14278a640
namespace ns_BSScript_ByteCode_PackedInstructionStream_ctor_void_u_int_u_int_u_int_u_int {
struct Key {
    uint32_t id;     // 00
    uint16_t index;  // 04
    uint8_t a;       // 06
    uint8_t b;       // 07
    void* object;    // 08
};

// Fills in all the fields.
Key* BSScript_ByteCode_PackedInstructionStream_ctor_void_u_int_u_int_u_int_u_int(Key* key, void* object, uint32_t id, uint16_t index, uint8_t a, uint8_t b)
{
    key->id = id;
    key->index = index;
    key->a = a;
    key->object = object;
    key->b = b;
    return key;
}
}   // namespace ns_BSScript_ByteCode_PackedInstructionStream_ctor_void_u_int_u_int_u_int_u_int

// @f4 0x14278a670
namespace ns_BSScript_ByteCode_PackedInstructionStream_ScanInstruction {
class BSBitReader {
public:
    unsigned __int64* pPtr;
    unsigned __int64 uiBitOffset;

    unsigned __int64 Read(unsigned __int64 auiBits);

    unsigned __int64 ReadBits(unsigned __int64 auiBits)
    {
        unsigned __int64 end = uiBitOffset + auiBits;
        unsigned __int64 bits = *pPtr >> uiBitOffset;
        if (end > 64)
            bits += pPtr[1] << (64 - uiBitOffset);
        unsigned __int64* next = pPtr + (end >> 6);
        uiBitOffset = end & 0x3f;
        pPtr = next;
        return bits & 0x3f;
    }
};

namespace BSScript {
namespace ByteCode {

class PackedInstructionStream {
public:
    unsigned int uiNumInstructionBits;
    unsigned short usJumpTargetBitCount;
    unsigned char ubLocalVariableBitCount;
    unsigned char ubMemberVariableBitCount;
    void* pkInstructions;

    bool ScanInstruction(BSBitReader& arStream, void (*apFunc)(BSBitReader&, unsigned int, unsigned int)) const;
};

// src: PC_PDB_2019 0x14278a670
bool PackedInstructionStream::ScanInstruction(BSBitReader& arStream, void (*apFunc)(BSBitReader&, unsigned int, unsigned int)) const
{
    bool ok = true;
    int opcode = (int)arStream.ReadBits(6);

    switch (opcode) {
    case 40:
    case 41:
        apFunc(arStream, ubLocalVariableBitCount, ubMemberVariableBitCount);
    case 34:
    case 35:
        apFunc(arStream, ubLocalVariableBitCount, ubMemberVariableBitCount);
    case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9:
    case 15: case 16: case 17: case 18: case 19:
    case 27: case 28: case 29: case 32: case 33: case 36: case 38: case 39:
    case 42: case 43: case 45:
        apFunc(arStream, ubLocalVariableBitCount, ubMemberVariableBitCount);
    case 10: case 11: case 12: case 13: case 14: case 30: case 31:
        apFunc(arStream, ubLocalVariableBitCount, ubMemberVariableBitCount);
    case 26: case 37: case 44: case 46:
        apFunc(arStream, ubLocalVariableBitCount, ubMemberVariableBitCount);
    case 0:
        break;
    case 20: {
        unsigned __int64 off = arStream.uiBitOffset + usJumpTargetBitCount;
        arStream.pPtr += (__int64)off >> 6;
        arStream.uiBitOffset = off & 0x3f;
        break;
    }
    case 21:
    case 22: {
        apFunc(arStream, ubLocalVariableBitCount, ubMemberVariableBitCount);
        unsigned __int64 off = arStream.uiBitOffset + usJumpTargetBitCount;
        arStream.pPtr += (__int64)off >> 6;
        arStream.uiBitOffset = off & 0x3f;
        break;
    }
    case 23:
    case 24:
    case 25: {
        unsigned __int64 count = arStream.Read(9);
        if (opcode != 24)
            apFunc(arStream, ubLocalVariableBitCount, ubMemberVariableBitCount);
        apFunc(arStream, ubLocalVariableBitCount, ubMemberVariableBitCount);
        apFunc(arStream, ubLocalVariableBitCount, ubMemberVariableBitCount);
        for (unsigned int i = 0; i < count; ++i)
            apFunc(arStream, ubLocalVariableBitCount, ubMemberVariableBitCount);
        break;
    }
    default:
        ok = false;
        break;
    }
    return ok;
}

} // namespace ByteCode
} // namespace BSScript
}   // namespace ns_BSScript_ByteCode_PackedInstructionStream_ScanInstruction

// @f4 0x14278a880
namespace ns_BSScript_ByteCode_PackedInstructionStream_RemoveInstructions {
typedef uint64_t code_t(...);


extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_Deallocate(uint64_t, uint64_t, int);
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void BSScript_ByteCode_Argument_ReleaseBitStream(int64_t *a1,uint32_t a2,uint64_t a3);
uint64_t BSScript_ByteCode_PackedInstructionStream_ScanInstruction(int64_t a1,int64_t *a2,code_t *a3);

void BSScript_ByteCode_PackedInstructionStream_RemoveInstructions(uint32_t *a1)
{
  uint64_t u1;
  char c2;
  uint64_t s18[2];

  u1 = *(uint64_t *)(a1 + 2);
  s18[1] = 0;
  s18[0] = u1;
  do {
    if ((uint32_t)((int)s18[1] + ((int)s18[0] - (int)u1) * 8) >= *a1) break;
    c2 = (char)(BSScript_ByteCode_PackedInstructionStream_ScanInstruction((int64_t)(a1),(int64_t *)(s18),(code_t (__cdecl *))(BSScript_ByteCode_Argument_ReleaseBitStream)));
  } while (c2 != '\0');
  u1 = *(uint64_t *)(a1 + 2);
  if (MemoryManager_Instance_uiinitFence != 2) {
    MemoryManager_UpdateInitState((uint64_t)(&MemoryManager_Instance_cbuffer),(uint64_t)(&MemoryManager_Instance_uiinitFence));
  }
  MemoryManager_Deallocate((uint64_t)(&MemoryManager_Instance_cbuffer),u1,0);
  a1[2] = 0;
  a1[3] = 0;
  a1[0] = 0;
  a1[1] = 0;
  return;
}
}   // namespace ns_BSScript_ByteCode_PackedInstructionStream_RemoveInstructions

// @f4 0x14278a940
namespace ns_BSScript_ByteCode_Argument_ctor_BSScriptByteCode {
namespace BSScript
{
namespace ByteCode
{
class Argument
{
public:
    enum Type
    {
        kNone = 0
    };

    Argument(Argument&& arOther);
    void Swap(Argument& arOther);

    Type kType;                                             // +0x00
    char cValBuffer[8];                                     // +0x04
};
}
}

// src: PC_PDB_2019 0x14278a940
BSScript::ByteCode::Argument::Argument(BSScript::ByteCode::Argument&& arOther)
    : kType(kNone)
{
    memset(cValBuffer, 0, sizeof(cValBuffer));
    Swap(arOther);
}
}   // namespace ns_BSScript_ByteCode_Argument_ctor_BSScriptByteCode

// @f4 0x14278a970
namespace ns_BSScript_ByteCode_Argument_operator_assign_BSScriptByteCode_2 {
void BSScript_ByteCode_Argument_Swap(void* apThis);

void* BSScript_ByteCode_Argument_operator_assign_BSScriptByteCode_2(void* apThis)
{
	BSScript_ByteCode_Argument_Swap(apThis);
	return apThis;
}
}   // namespace ns_BSScript_ByteCode_Argument_operator_assign_BSScriptByteCode_2

// @f4 0x14278a990
namespace ns_BSScript_ByteCode_PackedInstructionStream_InstructionFunctor_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSScript_ByteCode_PackedInstructionStream_InstructionFunctor_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSScript_ByteCode_PackedInstructionStream_InstructionFunctor_scalar_deleting_dtor(void** self, uint32_t flags) {
    *self = BSScript_ByteCode_PackedInstructionStream_InstructionFunctor_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSScript_ByteCode_PackedInstructionStream_InstructionFunctor_scalar_deleting_dtor

// @f4 0x142b490e0
namespace ns_init_BSScript_ByteCode_Argument_NoneArgument {
struct GlobalState {
    union {
        uint64_t qwordValue;
        uint32_t dwordValue;
    };
};

extern GlobalState BSScript_ByteCode_Argument_NoneArgument_cValBuffer_0;
extern uint8_t atexit_BSScript_ByteCode_Argument_NoneArgument;

void atexit_atonexit(void* state);

void init_BSScript_ByteCode_Argument_NoneArgument() {
    BSScript_ByteCode_Argument_NoneArgument_cValBuffer_0.qwordValue = 0;
    BSScript_ByteCode_Argument_NoneArgument_cValBuffer_0.dwordValue = 0;
    atexit_atonexit(&atexit_BSScript_ByteCode_Argument_NoneArgument);
}
}   // namespace ns_init_BSScript_ByteCode_Argument_NoneArgument

// @f4 0x142b49100
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BSScriptByteCode {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BSScriptByteCode;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BSScriptByteCode();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BSScriptByteCode()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BSScriptByteCode, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BSScriptByteCode);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BSScriptByteCode

// @f4 0x142b49130
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BSScriptByteCode {
extern unsigned char string_2[];
extern unsigned char sEmptyStateNameC_BSScriptByteCode[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BSScriptByteCode();

void init_BSScript_Constants_sEmptyStateNameC_BSScriptByteCode()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BSScriptByteCode, string_2);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BSScriptByteCode);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BSScriptByteCode

// @f4 0x142b49160
namespace ns_init_BSScript_Constants_sSelfVarNameC_BSScriptByteCode {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BSScriptByteCode;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BSScriptByteCode();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BSScriptByteCode()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BSScriptByteCode, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BSScriptByteCode);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BSScriptByteCode

// @f4 0x142b49190
namespace ns_init_BSScript_Constants_sStateVarNameC_BSScriptByteCode {
class BSFixedString;

extern BSFixedString sStateVarNameC_BSScriptByteCode;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BSScriptByteCode();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BSScriptByteCode()
{
    BSFixedString_ctor_char(&sStateVarNameC_BSScriptByteCode, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BSScriptByteCode);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BSScriptByteCode

// @f4 0x142b491c0
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptByteCode {
extern unsigned char string_2[];
extern unsigned char sUngroupedPropertyGroupNameC_BSScriptByteCode[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptByteCode();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptByteCode()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BSScriptByteCode, string_2);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptByteCode);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptByteCode

// @f4 0x142c07b90
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BSScriptByteCode {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BSScriptByteCode;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BSScriptByteCode() { BSFixedString_dtor(&sBaseObjectNameC_BSScriptByteCode); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BSScriptByteCode

// @f4 0x142c07ba0
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BSScriptByteCode {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BSScriptByteCode;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BSScriptByteCode() { BSFixedString_dtor(&sEmptyStateNameC_BSScriptByteCode); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BSScriptByteCode

// @f4 0x142c07bb0
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BSScriptByteCode {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BSScriptByteCode;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BSScriptByteCode() { BSFixedString_dtor(&sSelfVarNameC_BSScriptByteCode); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BSScriptByteCode

// @f4 0x142c07bc0
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BSScriptByteCode {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BSScriptByteCode;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BSScriptByteCode() { BSFixedString_dtor(&sStateVarNameC_BSScriptByteCode); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BSScriptByteCode

// @f4 0x142c07bd0
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptByteCode {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BSScriptByteCode;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptByteCode() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BSScriptByteCode); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptByteCode
