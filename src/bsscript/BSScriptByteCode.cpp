// Functions of bsscript/BSScriptByteCode in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <string.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <stdlib.h>
#include <algorithm>
#include <intrin.h>
#include "shared/TwoPointers.h"
#include "types/BSBitWriter.h"
#include "enums/BSScript_ByteCode_Argument_Type.h"
#include "layout/ByteCode_Argument.h"

// @f4 0x142788cb0  bsscript/BSScriptByteCode.cpp:79
namespace ns_BSScript_ByteCode_Argument_operator_assign_BSScriptByteCode {
void BSFixedString_operator_assign(BSFixedString* string, const BSFixedString* source) throw();


#pragma pack(push, 4)
// A value that is either a string (types 1, 2 and 8) or a plain 32-bit value (types 0 and 3 to 7).
struct BSScript_ByteCode_Argument {
    static bool IsString(int32_t type) throw() { return type == 1 || type == 2 || type == 8; }

    BSFixedString& Text() throw() { return *reinterpret_cast<BSFixedString*>(cValBuffer); }
    const BSFixedString& Text() const throw() { return *reinterpret_cast<const BSFixedString*>(cValBuffer); }
    uint32_t& Raw() throw() { return *reinterpret_cast<uint32_t*>(cValBuffer); }
    const uint32_t& Raw() const throw() { return *reinterpret_cast<const uint32_t*>(cValBuffer); }

    BSScript_ByteCode_Argument& BSScript_ByteCode_Argument_operator_assign_BSScriptByteCode(const BSScript_ByteCode_Argument& other) throw();

    int32_t kType;
    uint8_t cValBuffer[8];
};
#pragma pack(pop)

// Takes over the other value, ending or starting the string as the old and new types require.
BSScript_ByteCode_Argument& BSScript_ByteCode_Argument::BSScript_ByteCode_Argument_operator_assign_BSScriptByteCode(const BSScript_ByteCode_Argument& arOther) throw()
{
    int32_t kprevType = kType;
    kType = arOther.kType;
    switch (kType) {
    case 1:
    case 2:
    case 8:
        if (IsString(kprevType)) {
            Text() = arOther.Text();
        } else {
            new (&Text()) BSFixedString(arOther.Text());
        }
        break;
    case 0:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        if (IsString(kprevType)) {
            Text().~BSFixedString();
        }
        Raw() = arOther.Raw();
        break;
    }
    return *this;
}
}   // namespace ns_BSScript_ByteCode_Argument_operator_assign_BSScriptByteCode

// @f4 0x142788d80  bsscript/BSScriptByteCode.cpp:131
namespace ns_BSScript_ByteCode_Argument_Swap {
extern "C" void* imp_memcpy_s;

extern "C" void BSScript_ByteCode_Argument_Swap(layout::ByteCode_Argument* a, layout::ByteCode_Argument* arOther)
{
    if (arOther == a) {
        return;
    }
    void* rbx = a;
    uint32_t r8d = arOther->kType;
    uint32_t eax = a->kType;
    arOther->kType = eax;
    a->kType = r8d;
    void* rdi = reinterpret_cast<uint8_t*>(&arOther->cValBuffer);
    uint8_t ptempBufferA[8];
    reinterpret_cast<void(*)(void*, size_t, const void*, size_t)>(imp_memcpy_s)(ptempBufferA, 8, rdi, 8);
    reinterpret_cast<void(*)(void*, size_t, const void*, size_t)>(imp_memcpy_s)(rdi, 8, static_cast<uint8_t*>(rbx) + 4, 8);
    reinterpret_cast<void(*)(void*, size_t, const void*, size_t)>(imp_memcpy_s)(static_cast<uint8_t*>(rbx) + 4, 8, ptempBufferA, 8);
}
}   // namespace ns_BSScript_ByteCode_Argument_Swap

// @f4 0x142788e00  bsscript/BSScriptByteCode.cpp:146
namespace ns_BSScript_ByteCode_Argument_GetVarName {
struct Argument;

struct Argument
{
    int kType; // +0x0
    unsigned char cValBuffer[0x8]; // +0x4
    void GetVarName(void* apArg2);
};

extern int BSFixedString_QEmptyString_local_static_guard;
extern unsigned char BSFixedString_QEmptyString_empty[];
void* BSFixedString_ctor_char(void*, void*);
void BSFixedString_operator_assign(void*, void*);
void* atexit_atonexit(void (*)());
void atexit_BSFixedString_QEmptyString_empty();

void Argument::GetVarName(void* arsVar)
{
    if (kType != 1)
    {
        if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
        {
            BSFixedString_QEmptyString_local_static_guard = BSFixedString_QEmptyString_local_static_guard | 1;
            BSFixedString_ctor_char(BSFixedString_QEmptyString_empty, "");
            atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
        }
        BSFixedString_operator_assign(arsVar, BSFixedString_QEmptyString_empty);
        return;
    }
    BSFixedString_operator_assign(arsVar, cValBuffer);
}
}   // namespace ns_BSScript_ByteCode_Argument_GetVarName

// @f4 0x142788e70  bsscript/BSScriptByteCode.cpp:156
namespace ns_BSScript_ByteCode_Argument_GetStringLiteral {
extern "C" void BSFixedString_ctor_char(void* a, void* b);
extern "C" void atexit_atonexit(void* a);
extern "C" void BSFixedString_operator_assign(void* a, void* b);
extern "C" int BSFixedString_QEmptyString_local_static_guard;
extern "C" char BSFixedString_QEmptyString_empty;
extern "C" char atexit_BSFixedString_QEmptyString_empty_address;

extern "C" void BSScript_ByteCode_Argument_GetStringLiteral(layout::ByteCode_Argument* self, void* arsString)
{
    if (self->kType != 2) {
        int flags = BSFixedString_QEmptyString_local_static_guard;
        if ((flags & 1) == 0) {
            BSFixedString_QEmptyString_local_static_guard = flags | 1;
            BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
            atexit_atonexit(&atexit_BSFixedString_QEmptyString_empty_address);
        }
        BSFixedString_operator_assign(arsString, &BSFixedString_QEmptyString_empty);
    } else {
        BSFixedString_operator_assign(arsString, reinterpret_cast<char*>(self) + 4);
    }
}
}   // namespace ns_BSScript_ByteCode_Argument_GetStringLiteral

// @f4 0x142788ee0  bsscript/BSScriptByteCode.cpp:166
namespace ns_BSScript_ByteCode_Argument_GetTypeName {
struct Argument;

struct Argument
{
    int kType; // +0x0
    unsigned char cValBuffer[0x8]; // +0x4
    void GetTypeName(void* apArg2);
};

extern int BSFixedString_QEmptyString_local_static_guard;
extern unsigned char BSFixedString_QEmptyString_empty[];
void* BSFixedString_ctor_char(void*, void*);
void BSFixedString_operator_assign(void*, void*);
void* atexit_atonexit(void (*)());
void atexit_BSFixedString_QEmptyString_empty();

void Argument::GetTypeName(void* arsTypeName)
{
    if (kType != 8)
    {
        if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
        {
            BSFixedString_QEmptyString_local_static_guard = BSFixedString_QEmptyString_local_static_guard | 1;
            BSFixedString_ctor_char(BSFixedString_QEmptyString_empty, "");
            atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
        }
        BSFixedString_operator_assign(arsTypeName, BSFixedString_QEmptyString_empty);
        return;
    }
    BSFixedString_operator_assign(arsTypeName, cValBuffer);
}
}   // namespace ns_BSScript_ByteCode_Argument_GetTypeName

// @f4 0x142788f50  bsscript/BSScriptByteCode.cpp:176
namespace ns_BSScript_ByteCode_Argument_GetIntLiteral {
struct Argument {
    uint32_t kType;   // 00
    uint32_t value;  // 04
    void GetIntLiteral(uint32_t* result) const;
};

// The value when the variant holds type 3, otherwise 0.
void Argument::GetIntLiteral(uint32_t* aiVal) const
{
    if (kType != 3) {
        *aiVal = 0;
    } else {
        *aiVal = value;
    }
}
}   // namespace ns_BSScript_ByteCode_Argument_GetIntLiteral

// @f4 0x142788f70  bsscript/BSScriptByteCode.cpp:186
namespace ns_BSScript_ByteCode_Argument_GetFloatLiteral {
struct Argument {
    uint32_t kType;   // 00
    uint32_t value;  // 04
    void GetFloatLiteral(uint32_t* result) const;
};

// The value when the variant holds type 4, otherwise 0.
void Argument::GetFloatLiteral(uint32_t* afVal) const
{
    if (kType != 4) {
        *afVal = 0;
    } else {
        *afVal = value;
    }
}
}   // namespace ns_BSScript_ByteCode_Argument_GetFloatLiteral

// @f4 0x142788f90  bsscript/BSScriptByteCode.cpp:196
namespace ns_BSScript_ByteCode_Argument_GetBoolLiteral {
struct Argument {
    uint32_t kType;   // 00
    uint32_t value;  // 04
    void GetBoolLiteral(bool* result) const;
};

// True when the variant holds type 5 with a non-zero value.
void Argument::GetBoolLiteral(bool* abVal) const
{
    if (kType == 5 && value) {
        *abVal = true;
        return;
    }
    *abVal = false;
}
}   // namespace ns_BSScript_ByteCode_Argument_GetBoolLiteral

// @f4 0x142788fb0  bsscript/BSScriptByteCode.cpp:203
namespace ns_BSScript_ByteCode_Argument_GetLocalVarIndex {
struct Argument {
    uint32_t kType;   // 00
    uint32_t value;  // 04
    void GetLocalVarIndex(uint32_t* result) const;
};

// The value when the variant holds type 6, otherwise -1.
void Argument::GetLocalVarIndex(uint32_t* auiIndex) const
{
    if (kType == 6) {
        *auiIndex = value;
        return;
    }
    *auiIndex = 0xFFFFFFFF;
}
}   // namespace ns_BSScript_ByteCode_Argument_GetLocalVarIndex

// @f4 0x142788fd0  bsscript/BSScriptByteCode.cpp:210
namespace ns_BSScript_ByteCode_Argument_GetMemberVarIndex {
struct Argument {
    uint32_t kType;   // 00
    uint32_t value;  // 04
    void GetMemberVarIndex(uint32_t* result) const;
};

// The value when the variant holds type 7, otherwise -1.
void Argument::GetMemberVarIndex(uint32_t* auiIndex) const
{
    if (kType == 7) {
        *auiIndex = value;
        return;
    }
    *auiIndex = 0xFFFFFFFF;
}
}   // namespace ns_BSScript_ByteCode_Argument_GetMemberVarIndex

// @f4 0x142788ff0  bsscript/BSScriptByteCode.cpp:218
namespace ns_BSScript_ByteCode_Argument_CreateVariable {
struct Value {
    uint32_t type;   // 00
    uint32_t data;   // 04
    uint32_t extra;  // 08
};
void BSFixedString_operator_assign(void* data);

// Initializes to type 1 and runs BSFixedString_operator_assign on the payload.
Value* BSScript_ByteCode_Argument_CreateVariable(Value* value)
{
    uint32_t* data = &value->data;
    *reinterpret_cast<uint64_t*>(data) = 0;
    *data = 0;
    value->type = 1;
    BSFixedString_operator_assign(data);
    return value;
}
}   // namespace ns_BSScript_ByteCode_Argument_CreateVariable

// @f4 0x142789020  bsscript/BSScriptByteCode.cpp:229
namespace ns_BSScript_ByteCode_Argument_CreateStringLiteral {
uint64_t BSFixedString_operator_assign(uint64_t);

uint64_t BSScript_ByteCode_Argument_CreateStringLiteral(uint64_t asString)
{
    *reinterpret_cast<uint64_t*>((asString + 4)) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>((asString + 4)) = 0;
    *reinterpret_cast<uint32_t*>(asString) = 2;
    BSFixedString_operator_assign((asString + 4));
    return asString;
}
}   // namespace ns_BSScript_ByteCode_Argument_CreateStringLiteral

// @f4 0x142789050  bsscript/BSScriptByteCode.cpp:240
uint64_t BSFixedString_operator_assign(uint64_t);

uint64_t BSScript_ByteCode_Argument_CreateTypeName(uint64_t asTypeName)
{
    *reinterpret_cast<uint64_t*>((asTypeName + 4)) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>((asTypeName + 4)) = 0;
    *reinterpret_cast<uint32_t*>(asTypeName) = 8;
    BSFixedString_operator_assign((asTypeName + 4));
    return asTypeName;
}

// @f4 0x142789080  bsscript/BSScriptByteCode.cpp:251
namespace ns_BSScript_ByteCode_Argument_CreateIntLiteral {
struct BSScript_ByteCode_Argument
{
    uint32_t kType;
    uint32_t unknown004;
    uint32_t unknown008;
};

BSScript_ByteCode_Argument* BSScript_ByteCode_Argument_CreateIntLiteral(BSScript_ByteCode_Argument* object, uint32_t aiValue)
{
    memset(&object->unknown004, 0, 8);
    object->kType = 3;
    object->unknown004 = aiValue;
    return object;
}
}   // namespace ns_BSScript_ByteCode_Argument_CreateIntLiteral

// @f4 0x1427890a0  bsscript/BSScriptByteCode.cpp:262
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

// @f4 0x1427890c0  bsscript/BSScriptByteCode.cpp:273
namespace ns_BSScript_ByteCode_Argument_CreateBoolLiteral {
#pragma pack(push, 4)
// Reasoned: a typed value (type word, then an 8-byte payload); built as type 5 from a bool.
struct BSScript_ByteCode_Argument
{
    BSScript_ByteCode_Argument* BSScript_ByteCode_Argument_CreateBoolLiteral(bool value);

    uint32_t kType; // 0x00
    union
    {
        uint64_t raw; // 0x04 (the struct is 4-byte packed)
        uint32_t u32;
    };
};
#pragma pack(pop)

BSScript_ByteCode_Argument* BSScript_ByteCode_Argument::BSScript_ByteCode_Argument_CreateBoolLiteral(bool abValue)
{
    raw = 0;
    new (&kType) uint32_t(5);
    u32 = abValue ? 1 : 0;
    return this;
}
}   // namespace ns_BSScript_ByteCode_Argument_CreateBoolLiteral

// @f4 0x1427890e0  bsscript/BSScriptByteCode.cpp:284
namespace ns_BSScript_ByteCode_Argument_CreateLocalVariable {
struct BSScript_ByteCode_Argument
{
    uint32_t kType;
    uint32_t unknown004;
    uint32_t unknown008;
};

BSScript_ByteCode_Argument* BSScript_ByteCode_Argument_CreateLocalVariable(BSScript_ByteCode_Argument* object, uint32_t auiIndex)
{
    memset(&object->unknown004, 0, 8);
    object->kType = 6;
    object->unknown004 = auiIndex;
    return object;
}
}   // namespace ns_BSScript_ByteCode_Argument_CreateLocalVariable

// @f4 0x142789100  bsscript/BSScriptByteCode.cpp:295
namespace ns_BSScript_ByteCode_Argument_CreateMemberVariable {
struct BSScript_ByteCode_Argument
{
    uint32_t kType;
    uint32_t unknown004;
    uint32_t unknown008;
};

BSScript_ByteCode_Argument* BSScript_ByteCode_Argument_CreateMemberVariable(BSScript_ByteCode_Argument* object, uint32_t auiIndex)
{
    memset(&object->unknown004, 0, 8);
    object->kType = 7;
    object->unknown004 = auiIndex;
    return object;
}
}   // namespace ns_BSScript_ByteCode_Argument_CreateMemberVariable

// @f4 0x142789360  bsscript/BSScriptByteCode.cpp:407
namespace ns_BSScript_ByteCode_Argument_WriteBitStream {

struct BSFixedString
{
    uint64_t pData;
};

extern "C" void BSBitWriter_Write(void* writer, int64_t value, int64_t bits);
extern "C" void BSFixedString_ctor_2(BSFixedString* dest, const BSFixedString* src);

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
    case ::BSScript::ByteCode::Argument_Type::Var:
    case ::BSScript::ByteCode::Argument_Type::StringLit:
    case ::BSScript::ByteCode::Argument_Type::TypeName:
    {
        BSFixedString uitempFixedStringStorage;
        BSFixedString_ctor_2(&uitempFixedStringStorage, (const BSFixedString*)arArgument.cValBuffer);
        BSBitWriter_Write(&arDest, uitempFixedStringStorage.pData >> 2, 0x3e);
        break;
    }
    case ::BSScript::ByteCode::Argument_Type::IntLit:
    {
        int32_t ival = *(int32_t const*)arArgument.cValBuffer;
        uint32_t zipped;
        if (ival >= 0)
            zipped = (uint32_t)ival * 2;
        else
            zipped = 0xffffffffu - (uint32_t)ival * 2;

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
    case ::BSScript::ByteCode::Argument_Type::BoolLit:
        BSBitWriter_Write(&arDest, *(int32_t const*)arArgument.cValBuffer != 0, 1);
        break;
    case ::BSScript::ByteCode::Argument_Type::LocalVar:
        BSBitWriter_Write(&arDest, *(int32_t const*)arArgument.cValBuffer, auiLocalVarBits);
        break;
    case ::BSScript::ByteCode::Argument_Type::MemberVar:
        BSBitWriter_Write(&arDest, *(int32_t const*)arArgument.cValBuffer, auiMemberVarBits);
        break;
    default:
        break;
    }
}

}
}
}   // namespace ns_BSScript_ByteCode_Argument_WriteBitStream

// @f4 0x1427894b0  bsscript/BSScriptByteCode.cpp:502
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
        BSFixedString uitempFixedStringStorage;
        uitempFixedStringStorage.pData = reinterpret_cast<BSStringPool::Entry*>(arStream.ReadInline(62) << 2);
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

// @f4 0x142789640  bsscript/BSScriptByteCode.cpp:622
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

// @f4 0x142789770  bsscript/BSScriptByteCode.cpp:568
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
    int32_t kType;
    int32_t value;

    uint32_t GetBitStreamSize(uint32_t auiLocalVarBits, uint32_t auiMemberVarBits) const;
};

uint32_t Argument::GetBitStreamSize(uint32_t auiLocalVarBits, uint32_t auiMemberVarBits) const
{
    uint32_t uinumBits = 4;
    switch (kType)
    {
    case 1:
    case 2:
    case 8:
        uinumBits = 0x42;
        break;
    case 3:
        {
            int32_t ival = value;
            uint32_t uiValue;
            if (ival >= 0)
                uiValue = static_cast<uint32_t>(ival) * 2;
            else
                uiValue = 0xFFFFFFFE - static_cast<uint32_t>(ival) * 2;
            uinumBits = 0xA;
            if (uiValue >= 0x20)
            {
                uiValue &= 0xFFFFFFE0;
                uinumBits = 0x13;
                if (uiValue >= 0x2000)
                    uinumBits = 0x26;
            }
        }
        break;
    case 4:
        uinumBits = 0x24;
        break;
    case 5:
        uinumBits = 5;
        break;
    case 6:
        uinumBits = auiLocalVarBits + 4;
        break;
    case 7:
        uinumBits = auiMemberVarBits + 4;
        break;
    }
    return uinumBits;
}

} // namespace ByteCode
} // namespace BSScript
}   // namespace ns_BSScript_ByteCode_Argument_GetBitStreamSize

// @f4 0x14278a040  bsscript/BSScriptByteCode.cpp:867
namespace ns_BSScript_ByteCode_PackedInstructionStream_ctor_BSScriptByteCode {
TwoPointers* BSScript_ByteCode_PackedInstructionStream_ctor_BSScriptByteCode(TwoPointers* ptr)
{
    ptr->first = nullptr;
    ptr->second = nullptr;
    return ptr;
}
}   // namespace ns_BSScript_ByteCode_PackedInstructionStream_ctor_BSScriptByteCode

// @f4 0x14278a060  bsscript/BSScriptByteCode.cpp:871
namespace ns_BSScript_ByteCode_PackedInstructionStream_dtor {
void BSScript_ByteCode_PackedInstructionStream_RemoveInstructions();

void BSScript_ByteCode_PackedInstructionStream_dtor(void)
{
    BSScript_ByteCode_PackedInstructionStream_RemoveInstructions();
    return;
}
}   // namespace ns_BSScript_ByteCode_PackedInstructionStream_dtor

// @f4 0x14278a070  bsscript/BSScriptByteCode.cpp:879
namespace ns_BSScript_ByteCode_PackedInstructionStream_Adopt {
extern "C" void BSScript_ByteCode_PackedInstructionStream_RemoveInstructions(void* self);

struct PackedInstructionStream {
    uint32_t uiNumInstructionBits;
    uint16_t usJumpTargetBitCount;
    uint8_t ubLocalVariableBitCount;
    uint8_t ubMemberVariableBitCount;
    void* pkInstructions;
};

extern "C" uint32_t BSScript_ByteCode_PackedInstructionStream_Adopt(PackedInstructionStream* self, PackedInstructionStream* arSource)
{
    BSScript_ByteCode_PackedInstructionStream_RemoveInstructions(self);
    self->uiNumInstructionBits = arSource->uiNumInstructionBits;
    self->usJumpTargetBitCount = arSource->usJumpTargetBitCount;
    self->ubLocalVariableBitCount = arSource->ubLocalVariableBitCount;
    self->ubMemberVariableBitCount = arSource->ubMemberVariableBitCount;
    self->pkInstructions = arSource->pkInstructions;
    arSource->uiNumInstructionBits = 0;
    arSource->usJumpTargetBitCount = 0;
    arSource->ubLocalVariableBitCount = 0;
    arSource->ubMemberVariableBitCount = 0;
    arSource->pkInstructions = nullptr;
    return 0;
}
}   // namespace ns_BSScript_ByteCode_PackedInstructionStream_Adopt

// @f4 0x14278a0d0  bsscript/BSScriptByteCode.cpp:920
namespace ns_BSScript_ByteCode_PackedInstructionStream_GetInstructionCount {
struct PackedInstructionStream { unsigned int uiNumInstructionBits; };   // the members used here

extern void BSScript_ByteCode_PackedInstructionStream_GetInstructionNumberForOffset(void* context, unsigned int value);
void BSScript_ByteCode_PackedInstructionStream_GetInstructionCount(PackedInstructionStream* value)
{
    BSScript_ByteCode_PackedInstructionStream_GetInstructionNumberForOffset(value, value->uiNumInstructionBits);
}
}   // namespace ns_BSScript_ByteCode_PackedInstructionStream_GetInstructionCount

// @f4 0x14278a0e0  bsscript/BSScriptByteCode.cpp:962
namespace ns_BSScript_ByteCode_PackedInstructionStream_GetOffsetForInstructionNumber {
// src: PC_PDB_2019 0x14278a0e0 (BSScript::ByteCode::PackedInstructionStream::GetOffsetForInstructionNumber, BSScript/BSScriptByteCode.cpp)
// Walks the packed instruction bits and returns the bit offset where the given instruction starts
// (the end of the stream if it is past the end or the stream is malformed).

// src: PC_PDB_2019 (BSBitReader: reads a bit stream a 64-bit word at a time)
class BSBitReader
{
public:
    BSBitReader(const void* apData, unsigned int auiBitOffset)
        : pPtr((const uint64_t*)apData + (auiBitOffset >> 6)), uiBitOffset(auiBitOffset & 63)
    {
    }

    unsigned int GetBitOffset(const void* apStart) const
    {
        return (unsigned int)(((const char*)pPtr - (const char*)apStart) * 8 + uiBitOffset);
    }

    const uint64_t* pPtr;   // 00
    uint64_t uiBitOffset;             // 08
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
        unsigned int uiinstructionNumber = 0;
        const void* pstreamStart = pkInstructions;
        BSBitReader stream(pstreamStart, 0);
        bool bValid = true;
        while (bValid && stream.GetBitOffset(pstreamStart) < uiNumInstructionBits && uiinstructionNumber < auiInstructionNumber)
        {
            ++uiinstructionNumber;
            bValid = ScanInstruction(stream, Argument::SkipBitStream);
        }

        if (!bValid || stream.GetBitOffset(pstreamStart) >= uiNumInstructionBits)
            stream = BSBitReader(pstreamStart, uiNumInstructionBits);

        return stream.GetBitOffset(pstreamStart);
    }
}
}
}   // namespace ns_BSScript_ByteCode_PackedInstructionStream_GetOffsetForInstructionNumber

// @f4 0x14278a1b0  bsscript/BSScriptByteCode.cpp:932
namespace ns_BSScript_ByteCode_PackedInstructionStream_GetInstructionNumberForOffset {
// src: PDB 1.10.155

class BSBitReader
{
public:
    const uint8_t* pPtr;
    uint64_t uiBitOffset;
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
    const uint8_t* pkInstructions;
};

int32_t PackedInstructionStream::GetInstructionNumberForOffset(uint32_t auiInstructionOffset) const
{
    const uint8_t* pstreamStart = pkInstructions;
    uint32_t uiinstructionNumber = 0;
    bool ok = true;
    BSBitReader stream = { pstreamStart, 0 };

    while (ok && static_cast<uint32_t>(static_cast<uint32_t>(stream.pPtr - pstreamStart) * 8 + stream.uiBitOffset) < auiInstructionOffset)
    {
        ++uiinstructionNumber;
        ok = ScanInstruction(stream, &Argument::SkipBitStream);
    }

    if (ok && static_cast<uint32_t>(static_cast<uint32_t>(stream.pPtr - pstreamStart) * 8 + stream.uiBitOffset) == auiInstructionOffset)
        return uiinstructionNumber;

    return -1;
}
}
}
}   // namespace ns_BSScript_ByteCode_PackedInstructionStream_GetInstructionNumberForOffset

// @f4 0x14278a250  bsscript/BSScriptByteCode.cpp:1106
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char BSScript_ByteCode_PackedInstructionStream_InstructionFunctor_vftable[];
}

void BSScript_ByteCode_PackedInstructionStream_InstructionFunctor_dtor(void* self)
{
    *(void**)self = BSScript_ByteCode_PackedInstructionStream_InstructionFunctor_vftable;
}

// @f4 0x14278a5f0  bsscript/BSScriptByteCode.cpp:1251
struct BitArrayView
{
    uint32_t uiNumInstructionBits;
    const uint32_t* pkInstructions;

    uint32_t BSScript_ByteCode_PackedInstructionStream_GetChecksum() const;
};

void BSCRC32_GenerateCRC(uint32_t* checksum, const void* data, uint32_t bytes, uint32_t seed);

uint32_t BitArrayView::BSScript_ByteCode_PackedInstructionStream_GetChecksum() const
{
    const uint32_t* data = pkInstructions;
    uint32_t checksum = 0;
    if (data && uiNumInstructionBits)
    {
        const uint32_t uinumInstructionBytes = ((uiNumInstructionBits + 31) >> 3) & ~3u;
        BSCRC32_GenerateCRC(&checksum, data, uinumInstructionBytes, 0);
        return checksum;
    }
    return 0;
}

// @f4 0x14278a640  bsscript/BSScriptByteCode.cpp:861
namespace ns_BSScript_ByteCode_PackedInstructionStream_ctor_uint {
struct PackedInstructionStream {
    uint32_t uiNumInstructionBits;     // 00
    uint16_t usJumpTargetBitCount;  // 04
    uint8_t ubLocalVariableBitCount;       // 06
    uint8_t ubMemberVariableBitCount;       // 07
    void* pkInstructions;    // 08
};

// Fills in all the fields.
PackedInstructionStream* BSScript_ByteCode_PackedInstructionStream_ctor_uint(PackedInstructionStream* key, void* apInstructionData, uint32_t auiNumInstructionBits, uint16_t auiJumpTargetBitCount, uint8_t auiLocalVariableBitCount, uint8_t auiMemberVariableBitCount)
{
    key->uiNumInstructionBits = auiNumInstructionBits;
    key->usJumpTargetBitCount = auiJumpTargetBitCount;
    key->ubLocalVariableBitCount = auiLocalVariableBitCount;
    key->pkInstructions = apInstructionData;
    key->ubMemberVariableBitCount = auiMemberVariableBitCount;
    return key;
}
}   // namespace ns_BSScript_ByteCode_PackedInstructionStream_ctor_uint

// @f4 0x14278a670  bsscript/BSScriptByteCode.cpp:994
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

// @f4 0x14278a880  bsscript/BSScriptByteCode.cpp:898
namespace ns_BSScript_ByteCode_PackedInstructionStream_RemoveInstructions {
struct PackedInstructionStream   // the members used here
{
    unsigned int uiNumInstructionBits;   // 0x00
    unsigned short usJumpTargetBitCount;   // 0x04
    unsigned char ubLocalVariableBitCount;   // 0x06
    unsigned char ubMemberVariableBitCount;   // 0x07
    void* pkInstructions;   // 0x08
};

typedef uint64_t code_t(...);


extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_Deallocate(uint64_t, uint64_t, int);
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void BSScript_ByteCode_Argument_ReleaseBitStream(int64_t *a1,uint32_t a2,uint64_t a3);
uint64_t BSScript_ByteCode_PackedInstructionStream_ScanInstruction(int64_t a1,int64_t *a2,code_t *a3);

void BSScript_ByteCode_PackedInstructionStream_RemoveInstructions(PackedInstructionStream* self)
{
  uint64_t u1;
  char c2;
  uint64_t stream[2];

  u1 = reinterpret_cast<uint64_t>(self->pkInstructions);
  stream[1] = 0;
  stream[0] = u1;
  do {
    if ((uint32_t)((int)stream[1] + ((int)stream[0] - (int)u1) * 8) >= self->uiNumInstructionBits) break;
    c2 = (char)(BSScript_ByteCode_PackedInstructionStream_ScanInstruction((int64_t)(self),(int64_t *)(stream),(code_t (__cdecl *))(BSScript_ByteCode_Argument_ReleaseBitStream)));
  } while (c2 != '\0');
  u1 = reinterpret_cast<uint64_t>(self->pkInstructions);
  if (MemoryManager_Instance_uiinitFence != 2) {
    MemoryManager_UpdateInitState((uint64_t)(&MemoryManager_Instance_cbuffer),(uint64_t)(&MemoryManager_Instance_uiinitFence));
  }
  MemoryManager_Deallocate((uint64_t)(&MemoryManager_Instance_cbuffer),u1,0);
  *reinterpret_cast<uint32_t*>(&self->pkInstructions) = 0;
  reinterpret_cast<uint32_t*>(self)[3] = 0;
  self->uiNumInstructionBits = 0;
  self->usJumpTargetBitCount = 0;
  self->ubLocalVariableBitCount = 0;
  self->ubMemberVariableBitCount = 0;
  return;
}
}   // namespace ns_BSScript_ByteCode_PackedInstructionStream_RemoveInstructions

// @f4 0x14278a940  bsscript/BSScriptByteCode.h:223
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

// @f4 0x14278a970  bsscript/BSScriptByteCode.h:243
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

// @f4 0x142b490e0  bsscript/BSScriptByteCode.cpp:21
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

// @f4 0x142b49100  bsscript/bsscriptconstants.h:46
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

// @f4 0x142b49130  bsscript/bsscriptconstants.h:42
extern unsigned char sEmptyStateNameC_BSScriptByteCode[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BSScriptByteCode();

void init_BSScript_Constants_sEmptyStateNameC_BSScriptByteCode()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BSScriptByteCode, "");
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BSScriptByteCode);
}

// @f4 0x142b49160  bsscript/bsscriptconstants.h:45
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

// @f4 0x142b49190  bsscript/bsscriptconstants.h:44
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

// @f4 0x142b491c0  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptByteCode {
extern unsigned char sUngroupedPropertyGroupNameC_BSScriptByteCode[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptByteCode();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptByteCode()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BSScriptByteCode, "");
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptByteCode);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptByteCode

// @f4 0x142c07b60
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_atexit_BSScript_ByteCode_Argument_NoneArgument {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

// A value with its kind; three of the kinds keep a string.
#pragma pack(push, 4)
struct TypedValue
{
    enum { Kind_String1 = 1, Kind_String2 = 2, Kind_String8 = 8 };

    ~TypedValue()
    {
        switch (kind)
        {
        case Kind_String1:
        case Kind_String2:
        case Kind_String8:
            AsString().~BSFixedString();
            break;
        }
    }

    uint32_t kind;
    uint64_t data;

    BSFixedString& AsString() { return *reinterpret_cast<BSFixedString*>(&data); }
};
#pragma pack(pop)
extern TypedValue BSScript_ByteCode_Argument_NoneArgument;

// Exit-time destructor of the global value.
void atexit_BSScript_ByteCode_Argument_NoneArgument()
{
    BSScript_ByteCode_Argument_NoneArgument.~TypedValue();
}
}   // namespace ns_atexit_BSScript_ByteCode_Argument_NoneArgument
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")

// @f4 0x142c07b90
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSScript::Constants::sBaseObjectNameC'

extern char sBaseObjectNameC_BSScriptByteCode;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BSScriptByteCode() { BSFixedString_dtor(&sBaseObjectNameC_BSScriptByteCode); }

// @f4 0x142c07ba0
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BSScriptByteCode {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSScript::Constants::sEmptyStateNameC'

extern char sEmptyStateNameC_BSScriptByteCode;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BSScriptByteCode() { BSFixedString_dtor(&sEmptyStateNameC_BSScriptByteCode); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BSScriptByteCode

// @f4 0x142c07bb0
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BSScriptByteCode {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSScript::Constants::sSelfVarNameC'

extern char sSelfVarNameC_BSScriptByteCode;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BSScriptByteCode() { BSFixedString_dtor(&sSelfVarNameC_BSScriptByteCode); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BSScriptByteCode

// @f4 0x142c07bc0
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BSScriptByteCode {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSScript::Constants::sStateVarNameC'

extern char sStateVarNameC_BSScriptByteCode;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BSScriptByteCode() { BSFixedString_dtor(&sStateVarNameC_BSScriptByteCode); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BSScriptByteCode

// @f4 0x142c07bd0
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSScript::Constants::sUngroupedPropertyGroupNameC'

extern char sUngroupedPropertyGroupNameC_BSScriptByteCode;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptByteCode() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BSScriptByteCode); }
