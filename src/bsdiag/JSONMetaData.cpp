// Functions of bsdiag/JSONMetaData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>

// @f4 0x14296ecf0
namespace ns_BGSJSONUtil_CreateRangedType_Json_Value_float_u_int {
extern "C" void* Json_Value_ctor_char(void* self, const char* str);
extern "C" void* Json_Value_operator_index_jsoncpp_2(void* self, const char* str);
extern "C" void* Json_Value_operator_assign(void* self, void* token);
extern "C" void Json_Value_ctor_Json_ValueType(void* self, int a);
extern "C" void CreateRangeT_float_Json_Value_Json_Value_float_u_int(void* self, void* token, float f, int i);
extern "C" void Json_Value_dtor(void* self);
extern "C" void* TYPE_FLOAT_JSON_VALUE;
extern "C" void* BGSJSONUtil_TYPE_JSON_NAME;

struct Cls {
    uint8_t unk00[0x20];
};

extern "C" Cls* BGSJSONUtil_CreateRangedType_Json_Value_float_u_int(Cls* self, float f, int i)
{
    uint8_t token[0x30];
    void* t = Json_Value_ctor_char(token, static_cast<const char*>(TYPE_FLOAT_JSON_VALUE));
    void* a = Json_Value_operator_index_jsoncpp_2(self, static_cast<const char*>(BGSJSONUtil_TYPE_JSON_NAME));
    Json_Value_operator_assign(a, t);
    Json_Value_ctor_Json_ValueType(token, 0);
    CreateRangeT_float_Json_Value_Json_Value_float_u_int(self, token, f, i);
    Json_Value_dtor(token);
    return self;
}
}   // namespace ns_BGSJSONUtil_CreateRangedType_Json_Value_float_u_int

// @f4 0x14296ed90
namespace ns_BGSJSONUtil_CreateRangedType_Json_Value_float_float_u_int {
struct StringToken {
    StringToken* InitFromString(const char* text);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

extern const char* TYPE_FLOAT_JSON_VALUE;
extern const char* BGSJSONUtil_TYPE_JSON_NAME;

struct ShaderNode;
struct ShaderParam;
ShaderParam* Json_Value_operator_index_jsoncpp_2(ShaderNode* node, const char* name);
void Json_Value_operator_assign(ShaderParam* param, StringToken* token);
void Json_Value_ctor_Json_ValueType(StringToken* token, void* value);
void CreateRangeT_float_Json_Value_Json_Value_float_float_u_int(ShaderNode* node, StringToken* token, float a, float b, int32_t c);
void Json_Value_dtor(StringToken* token);

// Binds the default parameter token and forwards the values.
ShaderNode* BGSJSONUtil_CreateRangedType_Json_Value_float_float_u_int(ShaderNode* node, float a, float b, int32_t c) {
    StringToken token;
    StringToken* initialized = token.InitFromString(TYPE_FLOAT_JSON_VALUE);
    Json_Value_operator_assign(Json_Value_operator_index_jsoncpp_2(node, BGSJSONUtil_TYPE_JSON_NAME), initialized);
    Json_Value_ctor_Json_ValueType(&token, 0);
    CreateRangeT_float_Json_Value_Json_Value_float_float_u_int(node, &token, a, b, c);
    Json_Value_dtor(&token);
    return node;
}
}   // namespace ns_BGSJSONUtil_CreateRangedType_Json_Value_float_float_u_int

// @f4 0x14296ee40
namespace ns_BGSJSONUtil_CreateRangedByteType_Json_Value_u_char_u_int {
struct StringToken
{
    StringToken* InitFromString(const char* text);

    char data[0x30];
};

struct Table;
struct Entry;

extern const char* TYPE_BYTE_JSON_VALUE;
extern void* BGSJSONUtil_TYPE_JSON_NAME;

void Json_Value_ctor_Json_ValueType(StringToken* token, int flag);
void Json_Value_dtor(StringToken* token);
Entry* Json_Value_operator_index_jsoncpp_2(Table* table, void* key);
void* Json_Value_operator_assign(Entry* entry, StringToken* token);
void CreateRangeT_unsigned_int_Json_Value_Json_Value_u_int_u_int(Table* table, StringToken* token, uint32_t flag, uint32_t value);

Table* BGSJSONUtil_CreateRangedByteType_Json_Value_u_char_u_int(Table* table, uint8_t flag, uint32_t value)
{
    StringToken token;
    StringToken* name = token.InitFromString(TYPE_BYTE_JSON_VALUE);
    Json_Value_operator_assign(Json_Value_operator_index_jsoncpp_2(table, BGSJSONUtil_TYPE_JSON_NAME), name);
    Json_Value_ctor_Json_ValueType(&token, 0);
    CreateRangeT_unsigned_int_Json_Value_Json_Value_u_int_u_int(table, &token, flag, value);
    Json_Value_dtor(&token);
    return table;
}
}   // namespace ns_BGSJSONUtil_CreateRangedByteType_Json_Value_u_char_u_int

// @f4 0x14296eee0
namespace ns_BGSJSONUtil_CreateRangedByteType_Json_Value_u_char_u_char_u_int {
extern "C" void* Json_Value_ctor_char(void* self, const char* str);
extern "C" void* Json_Value_operator_index_jsoncpp_2(void* self, const char* str);
extern "C" void* Json_Value_operator_assign(void* self, void* token);
extern "C" void Json_Value_ctor_Json_ValueType(void* self, int a);
extern "C" void CreateRangeT_unsigned_int_Json_Value_Json_Value_u_int_u_int_u_int(void* self, void* token, uint32_t a, uint32_t b, uint32_t c);
extern "C" void Json_Value_dtor(void* self);
extern "C" const char* TYPE_BYTE_JSON_VALUE;
extern "C" const char* BGSJSONUtil_TYPE_JSON_NAME;

struct Token {
    uint8_t unk00[0x30];
};

extern "C" void* BGSJSONUtil_CreateRangedByteType_Json_Value_u_char_u_char_u_int(void* self, uint8_t b, uint8_t a, uint32_t c)
{
    Token token;
    uint8_t edi = a;
    uint32_t ebp = c;
    uint8_t esi = b;
    void* rbx = Json_Value_ctor_char(&token, TYPE_BYTE_JSON_VALUE);
    void* r = Json_Value_operator_index_jsoncpp_2(self, BGSJSONUtil_TYPE_JSON_NAME);
    void* r2 = Json_Value_operator_assign(r, rbx);
    Json_Value_ctor_Json_ValueType(&token, 0);
    CreateRangeT_unsigned_int_Json_Value_Json_Value_u_int_u_int_u_int(self, &token, (uint32_t)esi, (uint32_t)edi, ebp);
    Json_Value_dtor(&token);
    return self;
}
}   // namespace ns_BGSJSONUtil_CreateRangedByteType_Json_Value_u_char_u_char_u_int

// @f4 0x14296ef90
namespace ns_BGSJSONUtil_CreateRangedUnsignedType_Json_Value_u_int_u_int {
extern uint64_t TYPE_UNSIGNED_JSON_VALUE;
extern uint64_t BGSJSONUtil_TYPE_JSON_NAME;
uint64_t Json_Value_ctor_char(uint64_t, uint64_t);
uint64_t Json_Value_operator_index_jsoncpp_2(uint64_t, uint64_t);
void Json_Value_operator_assign(uint64_t, uint64_t);
void Json_Value_ctor_Json_ValueType(uint64_t, uint64_t);
void CreateRangeT_unsigned_int_Json_Value_Json_Value_u_int_u_int(uint64_t, uint64_t, uint64_t, uint64_t);
void Json_Value_dtor(uint64_t);

uint64_t BGSJSONUtil_CreateRangedUnsignedType_Json_Value_u_int_u_int(uint64_t argument1,uint32_t argument2,uint32_t argument3)

{
  uint64_t value1;
  uint64_t value2;
  uint8_t value3 [48];

  value1 = Json_Value_ctor_char((uint64_t)(value3),(uint64_t)(TYPE_UNSIGNED_JSON_VALUE));
  value2 = Json_Value_operator_index_jsoncpp_2((uint64_t)(argument1),(uint64_t)(BGSJSONUtil_TYPE_JSON_NAME));
  Json_Value_operator_assign((uint64_t)(value2),(uint64_t)(value1));
  Json_Value_ctor_Json_ValueType((uint64_t)(value3),(uint64_t)(0));
  CreateRangeT_unsigned_int_Json_Value_Json_Value_u_int_u_int((uint64_t)(argument1),(uint64_t)(value3),(uint64_t)(argument2),(uint64_t)(argument3));
  Json_Value_dtor((uint64_t)(value3));
  return argument1;
}
}   // namespace ns_BGSJSONUtil_CreateRangedUnsignedType_Json_Value_u_int_u_int

// @f4 0x14296f030
namespace ns_BGSJSONUtil_CreateRangedUnsignedType_Json_Value_u_int_u_int_u_int {
struct StringToken_14296f030 {
    uint8_t unk00[0x30];
};

extern const char* TYPE_UNSIGNED_JSON_VALUE;
extern const char* BGSJSONUtil_TYPE_JSON_NAME;

StringToken_14296f030* Json_Value_ctor_char(StringToken_14296f030* self, const char* str);
void* Json_Value_operator_index_jsoncpp_2(void* self, const char* str);
void Json_Value_operator_assign(void* a, void* b);
void Json_Value_ctor_Json_ValueType(StringToken_14296f030* self, int mode);
void CreateRangeT_unsigned_int_Json_Value_Json_Value_u_int_u_int_u_int(void* self, StringToken_14296f030* token, int a, int b, int c);
void Json_Value_dtor(StringToken_14296f030* self);

void* BGSJSONUtil_CreateRangedUnsignedType_Json_Value_u_int_u_int_u_int(void* self, int arg2, int arg3, int arg4)
{
    StringToken_14296f030 token;
    StringToken_14296f030* result = Json_Value_ctor_char(&token, TYPE_UNSIGNED_JSON_VALUE);
    void* a = Json_Value_operator_index_jsoncpp_2(self, BGSJSONUtil_TYPE_JSON_NAME);
    Json_Value_operator_assign(a, result);
    Json_Value_ctor_Json_ValueType(&token, 0);
    CreateRangeT_unsigned_int_Json_Value_Json_Value_u_int_u_int_u_int(self, &token, arg2, arg3, arg4);
    Json_Value_dtor(&token);
    return self;
}
}   // namespace ns_BGSJSONUtil_CreateRangedUnsignedType_Json_Value_u_int_u_int_u_int

// @f4 0x14296f0e0
namespace ns_BGSJSONUtil_AttachHelpData {
struct StringToken {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct StringHolder {
    uint8_t unk00[0x100];
};

extern uint64_t FRIENDLY_NAME_JSON_NAME;
extern uint64_t DESCRIPTION_JSON_NAME;

extern "C" StringToken* Json_Value_ctor_char(StringToken* token, const char* text);
extern "C" void* Json_Value_operator_index_jsoncpp_2(StringHolder* holder, uint64_t key);
extern "C" void Json_Value_operator_assign(void* object, StringToken* token);

StringHolder* BGSJSONUtil_AttachHelpData(StringHolder* holder, const char* first, const char* second)
{
    if (first)
    {
        StringToken token;
        StringToken* firstToken = Json_Value_ctor_char(&token, first);
        void* firstObject = Json_Value_operator_index_jsoncpp_2(holder, FRIENDLY_NAME_JSON_NAME);
        Json_Value_operator_assign(firstObject, firstToken);
    }

    if (second)
    {
        StringToken token;
        StringToken* secondToken = Json_Value_ctor_char(&token, second);
        void* secondObject = Json_Value_operator_index_jsoncpp_2(holder, DESCRIPTION_JSON_NAME);
        Json_Value_operator_assign(secondObject, secondToken);
    }

    return holder;
}
}   // namespace ns_BGSJSONUtil_AttachHelpData

// @f4 0x14296f170
namespace ns_BGSJSONUtil_CreateBoolType {
extern "C" void* Json_Value_ctor_char(void* self, const char* str);
extern "C" void* Json_Value_operator_index_jsoncpp_2(void* self, const char* str);
extern "C" void* Json_Value_operator_assign(void* self, void* token);

extern "C" void* TYPE_BOOLEAN_JSON_VALUE;
extern "C" void* BGSJSONUtil_TYPE_JSON_NAME;

extern "C" void* BGSJSONUtil_CreateBoolType(void* self)
{
    uint8_t token[0x30];
    void* result = Json_Value_ctor_char(token, (const char*)TYPE_BOOLEAN_JSON_VALUE);
    void* obj = Json_Value_operator_index_jsoncpp_2(self, (const char*)BGSJSONUtil_TYPE_JSON_NAME);
    Json_Value_operator_assign(obj, result);
    return self;
}
}   // namespace ns_BGSJSONUtil_CreateBoolType

// @f4 0x14296f1c0
namespace ns_BGSJSONUtil_CreateFloatType {
// BGSJSONUtil_CreateFloatType: builds a token from the first registered string and adds it to the list
// selected by the second registered string.

struct StringToken141489d30
{
    StringToken141489d30* InitFromString(const char* a_text);

    unsigned char data[0x30];
};

struct TokenList
{
    void Json_Value_operator_assign(StringToken141489d30* a_token);
};

extern const char* TYPE_FLOAT_JSON_VALUE;
extern const char* BGSJSONUtil_TYPE_JSON_NAME;

struct TokenRegistry
{
    TokenRegistry* BGSJSONUtil_CreateFloatType();
    TokenList* Json_Value_operator_index_jsoncpp_2(const char* a_name);
};

TokenRegistry* TokenRegistry::BGSJSONUtil_CreateFloatType()
{
    StringToken141489d30 token;
    StringToken141489d30* initialised = token.InitFromString(TYPE_FLOAT_JSON_VALUE);
    Json_Value_operator_index_jsoncpp_2(BGSJSONUtil_TYPE_JSON_NAME)->Json_Value_operator_assign(initialised);
    return this;
}
}   // namespace ns_BGSJSONUtil_CreateFloatType

// @f4 0x14296f210
namespace ns_BGSJSONUtil_CreateStringType {
extern "C" void* Json_Value_ctor_char(void* self, const char* str);
extern "C" void* Json_Value_operator_index_jsoncpp_2(void* self, const char* str);
extern "C" void* Json_Value_operator_assign(void* self, void* token);

extern "C" void* TYPE_STRING_JSON_VALUE;
extern "C" void* BGSJSONUtil_TYPE_JSON_NAME;

extern "C" void* BGSJSONUtil_CreateStringType(void* self)
{
    uint8_t token[0x30];
    void* result = Json_Value_ctor_char(token, (const char*)TYPE_STRING_JSON_VALUE);
    void* obj = Json_Value_operator_index_jsoncpp_2(self, (const char*)BGSJSONUtil_TYPE_JSON_NAME);
    Json_Value_operator_assign(obj, result);
    return self;
}
}   // namespace ns_BGSJSONUtil_CreateStringType

// @f4 0x14296f260
namespace ns_BGSJSONUtil_CreateSignedIntType {
extern "C" void* Json_Value_ctor_char(void* self, const char* str);
extern "C" void* Json_Value_operator_index_jsoncpp_2(void* self, const char* str);
extern "C" void* Json_Value_operator_assign(void* self, void* token);

extern "C" void* TYPE_INT_JSON_VALUE;
extern "C" void* BGSJSONUtil_TYPE_JSON_NAME;

extern "C" void* BGSJSONUtil_CreateSignedIntType(void* self)
{
    uint8_t token[0x30];
    void* result = Json_Value_ctor_char(token, (const char*)TYPE_INT_JSON_VALUE);
    void* obj = Json_Value_operator_index_jsoncpp_2(self, (const char*)BGSJSONUtil_TYPE_JSON_NAME);
    Json_Value_operator_assign(obj, result);
    return self;
}
}   // namespace ns_BGSJSONUtil_CreateSignedIntType

// @f4 0x14296f2b0
namespace ns_BGSJSONUtil_CreateUnsignedIntType {
extern "C" void* Json_Value_ctor_char(void* self, const char* str);
extern "C" void* Json_Value_operator_index_jsoncpp_2(void* self, const char* str);
extern "C" void* Json_Value_operator_assign(void* self, void* token);

extern "C" void* TYPE_UNSIGNED_JSON_VALUE;
extern "C" void* BGSJSONUtil_TYPE_JSON_NAME;

extern "C" void* BGSJSONUtil_CreateUnsignedIntType(void* self)
{
    uint8_t token[0x30];
    void* result = Json_Value_ctor_char(token, (const char*)TYPE_UNSIGNED_JSON_VALUE);
    void* obj = Json_Value_operator_index_jsoncpp_2(self, (const char*)BGSJSONUtil_TYPE_JSON_NAME);
    Json_Value_operator_assign(obj, result);
    return self;
}
}   // namespace ns_BGSJSONUtil_CreateUnsignedIntType

// @f4 0x14296f300
namespace ns_BGSJSONUtil_CreateColorType {
extern "C" void* Json_Value_ctor_char(void* self, const char* str);
extern "C" void* Json_Value_operator_index_jsoncpp_2(void* self, const char* str);
extern "C" void* Json_Value_operator_assign(void* self, void* token);

extern "C" void* TYPE_COLOR_JSON_VALUE;
extern "C" void* BGSJSONUtil_TYPE_JSON_NAME;

extern "C" void* BGSJSONUtil_CreateColorType(void* self)
{
    uint8_t token[0x30];
    void* result = Json_Value_ctor_char(token, (const char*)TYPE_COLOR_JSON_VALUE);
    void* obj = Json_Value_operator_index_jsoncpp_2(self, (const char*)BGSJSONUtil_TYPE_JSON_NAME);
    Json_Value_operator_assign(obj, result);
    return self;
}
}   // namespace ns_BGSJSONUtil_CreateColorType

// @f4 0x14296f350
namespace ns_BGSJSONUtil_CreateFilenameType {
extern uint64_t TYPE_FILENAME_JSON_VALUE;
extern uint64_t FILEEXT_JSON_NAME;
extern uint64_t BGSJSONUtil_TYPE_JSON_NAME;
uint64_t Json_Value_ctor_char(uint64_t, uint64_t);
uint64_t Json_Value_operator_index_jsoncpp_2(uint64_t, uint64_t);
void Json_Value_operator_assign(uint64_t, uint64_t);

uint64_t BGSJSONUtil_CreateFilenameType(uint64_t argument1,int64_t argument2)

{
  uint64_t value1;
  uint64_t value2;
  uint8_t value3 [48];

  value1 = Json_Value_ctor_char((uint64_t)(value3),(uint64_t)(TYPE_FILENAME_JSON_VALUE));
  value2 = Json_Value_operator_index_jsoncpp_2((uint64_t)(argument1),(uint64_t)(BGSJSONUtil_TYPE_JSON_NAME));
  Json_Value_operator_assign((uint64_t)(value2),(uint64_t)(value1));
  if (argument2 != 0) {
    value1 = Json_Value_ctor_char((uint64_t)(value3),(uint64_t)(argument2));
    value2 = Json_Value_operator_index_jsoncpp_2((uint64_t)(argument1),(uint64_t)(FILEEXT_JSON_NAME));
    Json_Value_operator_assign((uint64_t)(value2),(uint64_t)(value1));
  }
  return argument1;
}
}   // namespace ns_BGSJSONUtil_CreateFilenameType

// @f4 0x14296f3e0
namespace ns_BGSJSONUtil_AddToEnumeratedType {
struct StringToken_14296f030;

struct StringToken141489d30
{
    StringToken141489d30* InitFromString(const char* text);
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

extern const char* BGSJSONUtil_TYPE_JSON_NAME;
extern const char* BGSJSONUtil_ENUMERATION_JSON_NAME;
extern const char* BGSJSONUtil_TYPE_ENUMERATION_JSON_VALUE;

void* Json_Value_operator_index_jsoncpp_2(void* object, const char* name);
void Json_Value_append(void* target, StringToken141489d30* token);
void Json_Value_dtor(StringToken_14296f030*);
void Json_Value_operator_assign(void*, void*);

void* BGSJSONUtil_AddToEnumeratedType(void* object, const char* text)
{
    StringToken141489d30 token;
    token.InitFromString(text);
    void* first = Json_Value_operator_index_jsoncpp_2(object, BGSJSONUtil_ENUMERATION_JSON_NAME);
    Json_Value_append(first, &token);
    Json_Value_dtor(reinterpret_cast<StringToken_14296f030*>(&token));
    StringToken141489d30* parsed = token.InitFromString(BGSJSONUtil_TYPE_ENUMERATION_JSON_VALUE);
    void* second = Json_Value_operator_index_jsoncpp_2(object, BGSJSONUtil_TYPE_JSON_NAME);
    Json_Value_operator_assign(second, parsed);
    return object;
}
}   // namespace ns_BGSJSONUtil_AddToEnumeratedType

// @f4 0x14296f460
namespace ns_BGSJSONUtil_Deprecate {
// A string token: an interned string with a type tag.  src: reasoned name
struct StringToken
{
    uint8_t m_auData[0x28];
};

// Initialises a token of the given kind.  src: reasoned name
extern "C" StringToken* Json_Value_ctor_bool(StringToken* pToken, char cKind);

// Finds or adds the entry for a string key.  src: reasoned name
extern "C" StringToken* Json_Value_operator_index_jsoncpp_2(void* pTable, const char* pKey);

// Assigns one token to another.  src: reasoned name
extern "C" StringToken* Json_Value_operator_assign(StringToken* pDst, const StringToken* pSrc);

// Re-initialises a token from a string.  src: reasoned name
extern "C" StringToken* Json_Value_ctor_char(StringToken* pToken, const char* pString);

// The two global key strings and the literal.  src: reasoned name
extern "C" const char* DEPRECATED_JSON_NAME;
extern "C" const char* DESCRIPTION_JSON_NAME;
extern "C" char string_3635[];  // "Deprecated."

// Registers the deprecation token in two string tables.  src: reasoned name
void* BGSJSONUtil_Deprecate(void* pTable)
{
    StringToken kToken;
    StringToken* pToken = Json_Value_ctor_bool(&kToken, 1);

    StringToken* pFirst = Json_Value_operator_index_jsoncpp_2(pTable, DEPRECATED_JSON_NAME);
    Json_Value_operator_assign(pFirst, pToken);

    pToken = Json_Value_ctor_char(&kToken, string_3635);

    StringToken* pSecond = Json_Value_operator_index_jsoncpp_2(pTable, DESCRIPTION_JSON_NAME);
    Json_Value_operator_assign(pSecond, pToken);

    return pTable;
}
}   // namespace ns_BGSJSONUtil_Deprecate

// @f4 0x14296f4e0
namespace ns_BGSJSONUtil_DisplayOnly {
extern "C" void* Json_Value_ctor_bool(void* self, uint8_t flag);
extern "C" void* Json_Value_operator_index_jsoncpp_2(void* self, void* arg);
extern "C" void* Json_Value_operator_assign(void* self, void* arg);
extern "C" void* DISPLAY_ONLY_JSON_NAME;

extern "C" void* BGSJSONUtil_DisplayOnly(void* self)
{
    uint8_t buf[0x28];
    void* tmp = Json_Value_ctor_bool(buf, 1);
    void* a = Json_Value_operator_index_jsoncpp_2(self, DISPLAY_ONLY_JSON_NAME);
    Json_Value_operator_assign(a, tmp);
    return self;
}
}   // namespace ns_BGSJSONUtil_DisplayOnly

// @f4 0x14296f530
namespace ns_BGSJSONUtil_DisplayInHex {
extern "C" void* Json_Value_ctor_bool(void* self, uint8_t flag);
extern "C" void* Json_Value_operator_index_jsoncpp_2(void* self, void* arg);
extern "C" void* Json_Value_operator_assign(void* self, void* arg);
extern "C" void* DISPLAY_IN_HEX_JSON_NAME;

extern "C" void* BGSJSONUtil_DisplayInHex(void* self)
{
    uint8_t buf[0x28];
    void* tmp = Json_Value_ctor_bool(buf, 1);
    void* a = Json_Value_operator_index_jsoncpp_2(self, DISPLAY_IN_HEX_JSON_NAME);
    Json_Value_operator_assign(a, tmp);
    return self;
}
}   // namespace ns_BGSJSONUtil_DisplayInHex

// @f4 0x14296f580
namespace ns_BGSJSONUtil_AddGroup {
extern "C" void* Json_Value_ctor_char(void* self, const char* str);
extern "C" void* Json_Value_operator_index_jsoncpp_2(void* self, void* param);
extern "C" void* Json_Value_operator_assign(void* self, void* param);
extern "C" void* GROUPING_JSON_NAME;

extern "C" void* BGSJSONUtil_AddGroup(void* self, const char* str)
{
    uint8_t token[0x30];
    void* result = Json_Value_ctor_char(token, str);
    void* a = Json_Value_operator_index_jsoncpp_2(self, GROUPING_JSON_NAME);
    Json_Value_operator_assign(a, result);
    return self;
}
}   // namespace ns_BGSJSONUtil_AddGroup

// @f4 0x14296f5d0
namespace ns_BGSJSONUtil_AddDependency {
extern uint64_t DEPENDENCY_JSON_NAME_2;
extern uint64_t DEPENDENCY_INVERSE_JSON_NAME;
uint64_t Json_Value_ctor_char(uint64_t);
uint64_t Json_Value_operator_index_jsoncpp_2(uint64_t, uint64_t);
void Json_Value_operator_assign(uint64_t, uint64_t);
uint64_t Json_Value_ctor_bool(uint64_t, uint8_t);

uint64_t BGSJSONUtil_AddDependency(uint64_t argument1,uint64_t argument2,char argument3)

{
  uint64_t value1;
  uint64_t value2;
  uint8_t value3 [48];

  value1 = Json_Value_ctor_char((uint64_t)(value3));
  value2 = Json_Value_operator_index_jsoncpp_2((uint64_t)(argument1),(uint64_t)(DEPENDENCY_JSON_NAME_2));
  Json_Value_operator_assign((uint64_t)(value2),(uint64_t)(value1));
  if (argument3 != '\0') {
    value1 = Json_Value_ctor_bool((uint64_t)(value3),(uint8_t)(1));
    value2 = Json_Value_operator_index_jsoncpp_2((uint64_t)(argument1),(uint64_t)(DEPENDENCY_INVERSE_JSON_NAME));
    Json_Value_operator_assign((uint64_t)(value2),(uint64_t)(value1));
  }
  return argument1;
}
}   // namespace ns_BGSJSONUtil_AddDependency

// @f4 0x14296f660
namespace ns_BGSJSONUtil_CreateFloatArrayType {
extern uint64_t TYPE_FLOAT_JSON_VALUE;
extern uint64_t BGSJSONUtil_TYPE_JSON_NAME;
extern uint64_t BGSJSONUtil_TYPE_ARRAY_JSON_VALUE;
extern uint64_t BGSJSONUtil_TYPE_ARRAYTYPE_JSON_VALUE;
uint64_t Json_Value_ctor_char(uint64_t, uint64_t);
uint64_t Json_Value_operator_index_jsoncpp_2(uint64_t, uint64_t);
void Json_Value_operator_assign(uint64_t, uint64_t);

uint64_t BGSJSONUtil_CreateFloatArrayType(uint64_t argument1)

{
  uint64_t value1;
  uint64_t value2;
  uint8_t value3 [48];

  value1 = Json_Value_ctor_char((uint64_t)(value3),(uint64_t)(BGSJSONUtil_TYPE_ARRAY_JSON_VALUE));
  value2 = Json_Value_operator_index_jsoncpp_2((uint64_t)(argument1),(uint64_t)(BGSJSONUtil_TYPE_JSON_NAME));
  Json_Value_operator_assign((uint64_t)(value2),(uint64_t)(value1));
  value1 = Json_Value_ctor_char((uint64_t)(value3),(uint64_t)(TYPE_FLOAT_JSON_VALUE));
  value2 = Json_Value_operator_index_jsoncpp_2((uint64_t)(argument1),(uint64_t)(BGSJSONUtil_TYPE_ARRAYTYPE_JSON_VALUE));
  Json_Value_operator_assign((uint64_t)(value2),(uint64_t)(value1));
  return argument1;
}
}   // namespace ns_BGSJSONUtil_CreateFloatArrayType

// @f4 0x14296f6e0
namespace ns_BGSJSONUtil_CreateStringArrayType {
// src: decorated symbol name in the executable
struct StringToken141489d30 {
public:
    StringToken141489d30* InitFromString(const char* text);

    char storage[48];
};

extern "C" const char* BGSJSONUtil_TYPE_ARRAY_JSON_VALUE;
extern "C" const char* BGSJSONUtil_TYPE_JSON_NAME;
extern "C" const char* TYPE_STRING_JSON_VALUE;
extern "C" const char* BGSJSONUtil_TYPE_ARRAYTYPE_JSON_VALUE;

extern "C" void* Json_Value_operator_index_jsoncpp_2(void* owner, const char* text);
extern "C" void Json_Value_operator_assign(void* target, StringToken141489d30* token);

void* BGSJSONUtil_CreateStringArrayType(void* owner) {
    StringToken141489d30 token;

    StringToken141489d30* first = token.InitFromString(BGSJSONUtil_TYPE_ARRAY_JSON_VALUE);
    void* firstTarget = Json_Value_operator_index_jsoncpp_2(owner, BGSJSONUtil_TYPE_JSON_NAME);
    Json_Value_operator_assign(firstTarget, first);

    StringToken141489d30* second = token.InitFromString(TYPE_STRING_JSON_VALUE);
    void* secondTarget = Json_Value_operator_index_jsoncpp_2(owner, BGSJSONUtil_TYPE_ARRAYTYPE_JSON_VALUE);
    Json_Value_operator_assign(secondTarget, second);

    return owner;
}
}   // namespace ns_BGSJSONUtil_CreateStringArrayType

// @f4 0x14296f760
namespace ns_BGSJSONUtil_CreateUnsignedIntArrayType {
struct Value
{
    uint64_t payload;
    uint32_t typeAndFlags;
    void* comments;
    int64_t startOffset;
    int64_t endOffset;
};

extern const char* BGSJSONUtil_TYPE_ARRAY_JSON_VALUE;
extern const char* BGSJSONUtil_TYPE_JSON_NAME;
extern const char* TYPE_UNSIGNED_JSON_VALUE;
extern const char* BGSJSONUtil_TYPE_ARRAYTYPE_JSON_VALUE;

Value* Json_Value_ctor_char(Value* output, const char* text);
Value* Json_Value_operator_index_jsoncpp_2(Value* object, const char* key);
void Json_Value_operator_assign(Value* target, Value* replacement);

Value* BGSJSONUtil_CreateUnsignedIntArrayType(Value* object)
{
    Value temporary;
    Value* text = Json_Value_ctor_char(&temporary, BGSJSONUtil_TYPE_ARRAY_JSON_VALUE);
    Json_Value_operator_assign(Json_Value_operator_index_jsoncpp_2(object, BGSJSONUtil_TYPE_JSON_NAME), text);

    text = Json_Value_ctor_char(&temporary, TYPE_UNSIGNED_JSON_VALUE);
    Json_Value_operator_assign(Json_Value_operator_index_jsoncpp_2(object, BGSJSONUtil_TYPE_ARRAYTYPE_JSON_VALUE), text);
    return object;
}
}   // namespace ns_BGSJSONUtil_CreateUnsignedIntArrayType

// @f4 0x14296f7e0
namespace ns_BGSJSONUtil_CreateTupleArrayType {
extern uint64_t TYPE_TUPLE_JSON_VALUE;
extern uint64_t BGSJSONUtil_TYPE_JSON_NAME;
extern uint64_t BGSJSONUtil_TYPE_ARRAY_JSON_VALUE;
extern uint64_t BGSJSONUtil_TYPE_ARRAYTYPE_JSON_VALUE;
extern uint64_t BGSJSONUtil_TUPLE_FIRST_JSON_NAME;
extern uint64_t BGSJSONUtil_TUPLE_SECOND_JSON_NAME;
uint64_t Json_Value_ctor_char(uint64_t, uint64_t);
uint64_t Json_Value_operator_index_jsoncpp_2(uint64_t, uint64_t);
void Json_Value_operator_assign(uint64_t, uint64_t);
uint64_t Json_Value_ctor_Json_Value(uint64_t, uint64_t);

uint64_t BGSJSONUtil_CreateTupleArrayType(uint64_t argument1,uint64_t argument2,uint64_t argument3)

{
  uint64_t value1;
  uint64_t value2;
  uint8_t value3 [48];

  value1 = Json_Value_ctor_char((uint64_t)(value3),(uint64_t)(BGSJSONUtil_TYPE_ARRAY_JSON_VALUE));
  value2 = Json_Value_operator_index_jsoncpp_2((uint64_t)(argument1),(uint64_t)(BGSJSONUtil_TYPE_JSON_NAME));
  Json_Value_operator_assign((uint64_t)(value2),(uint64_t)(value1));
  value1 = Json_Value_ctor_char((uint64_t)(value3),(uint64_t)(TYPE_TUPLE_JSON_VALUE));
  value2 = Json_Value_operator_index_jsoncpp_2((uint64_t)(argument1),(uint64_t)(BGSJSONUtil_TYPE_ARRAYTYPE_JSON_VALUE));
  Json_Value_operator_assign((uint64_t)(value2),(uint64_t)(value1));
  value1 = Json_Value_ctor_Json_Value((uint64_t)(value3),(uint64_t)(argument2));
  value2 = Json_Value_operator_index_jsoncpp_2((uint64_t)(argument1),(uint64_t)(BGSJSONUtil_TUPLE_FIRST_JSON_NAME));
  Json_Value_operator_assign((uint64_t)(value2),(uint64_t)(value1));
  value1 = Json_Value_ctor_Json_Value((uint64_t)(value3),(uint64_t)(argument3));
  value2 = Json_Value_operator_index_jsoncpp_2((uint64_t)(argument1),(uint64_t)(BGSJSONUtil_TUPLE_SECOND_JSON_NAME));
  Json_Value_operator_assign((uint64_t)(value2),(uint64_t)(value1));
  return argument1;
}
}   // namespace ns_BGSJSONUtil_CreateTupleArrayType

// @f4 0x14296f8d0
namespace ns_BGSJSONUtil_GetIsTupleArrayType {
namespace Json
{
    class Value;
}

extern const char* BGSJSONUtil_TYPE_JSON_NAME;
extern const char* BGSJSONUtil_TYPE_ARRAY_JSON_VALUE;
extern const char* BGSJSONUtil_TYPE_ARRAYTYPE_JSON_VALUE;
extern const char* TYPE_TUPLE_JSON_VALUE;

bool Json_Value_isMember_char(const Json::Value* self, const char* key);
Json::Value& Json_Value_operator_index_jsoncpp_2(Json::Value* self, const char* key);
const char* Json_Value_asCString(const Json::Value* self);

extern "C" __declspec(dllimport) int __stdcall _stricmp(const char*, const char*);

class BGSJSONUtil
{
public:
    static bool GetIsTupleArrayType(Json::Value& arHelpData);
};

// src: PC_PDB_2019 0x14296f8d0
bool BGSJSONUtil::GetIsTupleArrayType(Json::Value& arHelpData)
{
    bool isTuple = false;
    if (Json_Value_isMember_char(&arHelpData, BGSJSONUtil_TYPE_JSON_NAME))
    {
        const char* type = Json_Value_asCString(&Json_Value_operator_index_jsoncpp_2(&arHelpData, BGSJSONUtil_TYPE_JSON_NAME));
        if (type)
        {
            isTuple = _stricmp(type, BGSJSONUtil_TYPE_ARRAY_JSON_VALUE) == 0;
            if (isTuple)
            {
                if (Json_Value_isMember_char(&arHelpData, BGSJSONUtil_TYPE_ARRAYTYPE_JSON_VALUE))
                {
                    type = Json_Value_asCString(&Json_Value_operator_index_jsoncpp_2(&arHelpData, BGSJSONUtil_TYPE_ARRAYTYPE_JSON_VALUE));
                }
                if (type)
                {
                    isTuple = _stricmp(type, TYPE_TUPLE_JSON_VALUE) == 0;
                }
            }
        }
    }
    return isTuple;
}
}   // namespace ns_BGSJSONUtil_GetIsTupleArrayType

// @f4 0x14296fa00
namespace ns_BGSJSONUtil_GetEnumerationCount {
extern void* BGSJSONUtil_ENUMERATION_JSON_NAME;
void* Json_Value_operator_index_jsoncpp_4(void* object, void* key);
void Json_Value_size(void* entry);

// Looks the global key at 0x1438cc798 up for the object and passes the result to Json_Value_size.
void BGSJSONUtil_GetEnumerationCount(void* object)
{
    Json_Value_size(Json_Value_operator_index_jsoncpp_4(object, BGSJSONUtil_ENUMERATION_JSON_NAME));
}
}   // namespace ns_BGSJSONUtil_GetEnumerationCount

// @f4 0x14296fa30
namespace ns_BGSJSONUtil_GetEnumeratedValue {
extern void* BGSJSONUtil_ENUMERATION_JSON_NAME;
void* Json_Value_operator_index_jsoncpp_4(void* object, void* key);
void* Json_Value_operator_index_jsoncpp_3(void* entry, uint32_t index);
void Json_Value_asCString(void* entry);

// Looks up the global key, then entry index of it, and passes that to Json_Value_asCString.
void BGSJSONUtil_GetEnumeratedValue(void* object, uint32_t index)
{
    Json_Value_asCString(Json_Value_operator_index_jsoncpp_3(Json_Value_operator_index_jsoncpp_4(object, BGSJSONUtil_ENUMERATION_JSON_NAME), index));
}
}   // namespace ns_BGSJSONUtil_GetEnumeratedValue

// @f4 0x14296fa70
namespace ns_BGSJSONUtil_AddSpinnerData {
extern void* MIN_JSON_NAME;
extern void* MAX_JSON_NAME;
extern void* STEP_JSON_NAME;
extern void* SPINNER_JSON_NAME;
extern void* PRECISION_JSON_NAME;
void* Json_Value_ctor_Json_Value(void*, void*);
void* Json_Value_ctor_u_int(void*, int);
void* Json_Value_ctor_double(void*, double);
void* Json_Value_ctor_Json_ValueType(void*, int);
void* Json_Value_dtor(void*);
void* Json_Value_operator_assign(void*, void*);
void* Json_Value_operator_index_jsoncpp_2(void*, void*);

struct JsonValue
{
    unsigned char data[40];
};

struct JsonTemp
{
    unsigned char data[40];
};

void* BGSJSONUtil_AddSpinnerData(void* apArg1, float apArg2, float apArg3, float apArg4, int apArg5)
{
    JsonValue root;
    JsonTemp temp;
    Json_Value_ctor_Json_ValueType(&root, 0);
    void* result2 = Json_Value_ctor_double(&temp, (double)apArg2);
    void* result3 = Json_Value_operator_index_jsoncpp_2(&root, MIN_JSON_NAME);
    Json_Value_operator_assign(result3, result2);
    void* result5 = Json_Value_ctor_double(&temp, (double)apArg3);
    void* result6 = Json_Value_operator_index_jsoncpp_2(&root, MAX_JSON_NAME);
    Json_Value_operator_assign(result6, result5);
    void* result8 = Json_Value_ctor_double(&temp, (double)apArg4);
    void* result9 = Json_Value_operator_index_jsoncpp_2(&root, STEP_JSON_NAME);
    Json_Value_operator_assign(result9, result8);
    void* result11 = Json_Value_ctor_u_int(&temp, apArg5);
    void* result12 = Json_Value_operator_index_jsoncpp_2(&root, PRECISION_JSON_NAME);
    Json_Value_operator_assign(result12, result11);
    void* result14 = Json_Value_ctor_Json_Value(&temp, &root);
    void* result15 = Json_Value_operator_index_jsoncpp_2(apArg1, SPINNER_JSON_NAME);
    Json_Value_operator_assign(result15, result14);
    Json_Value_dtor(&root);
    return apArg1;
}
}   // namespace ns_BGSJSONUtil_AddSpinnerData

// @f4 0x14296fcf0
namespace ns_BGSJSONUtil_CreateEnumeratedType {
extern uint64_t BGSJSONUtil_TYPE_JSON_NAME;
extern uint64_t BGSJSONUtil_ENUMERATION_JSON_NAME;
extern uint64_t BGSJSONUtil_TYPE_ENUMERATION_JSON_VALUE;
uint64_t Json_Value_ctor_char(uint64_t, uint64_t);
uint64_t Json_Value_operator_index_jsoncpp_2(uint64_t, uint64_t);
void Json_Value_operator_assign(uint64_t, uint64_t);
void Json_Value_ctor_Json_ValueType(uint64_t, uint64_t);
void Json_Value_resize(uint64_t, uint64_t);
uint64_t Json_Value_operator_index_jsoncpp(uint64_t, uint64_t);
uint64_t Json_Value_ctor_Json_Value(uint64_t, uint64_t);
void Json_Value_dtor(uint64_t);

uint64_t BGSJSONUtil_CreateEnumeratedType(uint64_t argument1,uint64_t *argument2,uint32_t argument3)

{
  uint64_t value1;
  uint64_t value2;
  uint32_t value3;
  uint8_t value4 [40];
  uint8_t value5 [40];

  value1 = Json_Value_ctor_char((uint64_t)(value5),(uint64_t)(BGSJSONUtil_TYPE_ENUMERATION_JSON_VALUE));
  value2 = Json_Value_operator_index_jsoncpp_2((uint64_t)(argument1),(uint64_t)(BGSJSONUtil_TYPE_JSON_NAME));
  Json_Value_operator_assign((uint64_t)(value2),(uint64_t)(value1));
  Json_Value_ctor_Json_ValueType((uint64_t)(value4),(uint64_t)(6));
  Json_Value_resize((uint64_t)(value4),(uint64_t)(argument3));
  value3 = 0;
  if (argument3 != 0) {
    do {
      value1 = Json_Value_ctor_char((uint64_t)(value5),(uint64_t)(*argument2));
      value2 = Json_Value_operator_index_jsoncpp((uint64_t)(value4),(uint64_t)(value3));
      Json_Value_operator_assign((uint64_t)(value2),(uint64_t)(value1));
      value3 = value3 + 1;
      argument2 = argument2 + 1;
    } while (value3 < argument3);
  }
  value1 = Json_Value_ctor_Json_Value((uint64_t)(value5),(uint64_t)(value4));
  value2 = Json_Value_operator_index_jsoncpp_2((uint64_t)(argument1),(uint64_t)(BGSJSONUtil_ENUMERATION_JSON_NAME));
  Json_Value_operator_assign((uint64_t)(value2),(uint64_t)(value1));
  Json_Value_dtor((uint64_t)(value4));
  return argument1;
}
}   // namespace ns_BGSJSONUtil_CreateEnumeratedType

// @f4 0x14296fe00
namespace ns_BGSJSONUtil_GetGroupName {
extern void* GROUPING_JSON_NAME;

bool Json_Value_isMember_char(void* object, void* data);
void* Json_Value_operator_index_jsoncpp_2(void* object, void* data);
void* Json_Value_asCString(void* result);

void* BGSJSONUtil_GetGroupName(void* object)
{
    if (Json_Value_isMember_char(object, GROUPING_JSON_NAME))
    {
        void* result = Json_Value_operator_index_jsoncpp_2(object, GROUPING_JSON_NAME);
        return Json_Value_asCString(result);
    }
    return NULL;
}
}   // namespace ns_BGSJSONUtil_GetGroupName

// @f4 0x14296fe50
namespace ns_BGSJSONUtil_GetDependencyName {
// `anonymous namespace'::DEPENDENCY_JSON_NAME, the JSON key "dependencyName". // src: PDB 1.10.155
extern const char* DEPENDENCY_JSON_NAME_2;

// Json::Value::isMember(Json::Value* self, const char* key) -> bool // src: PDB 1.10.155
extern bool Json_Value_isMember_char(void* self, const char* key);
// Json::Value::operator[](Json::Value* self, const char* key) -> Json::Value* // src: PDB 1.10.155
extern void* Json_Value_operator_index_jsoncpp_2(void* self, const char* key);
// Json::Value::asCString(Json::Value* self) -> const char* // src: PDB 1.10.155
extern const char* Json_Value_asCString(void* self);

// BGSJSONUtil::GetDependencyName // src: PDB 1.10.155
const char* BGSJSONUtil_GetDependencyName(void* arGroup)
{
    if (Json_Value_isMember_char(arGroup, DEPENDENCY_JSON_NAME_2))
        return Json_Value_asCString(Json_Value_operator_index_jsoncpp_2(arGroup, DEPENDENCY_JSON_NAME_2));
    return nullptr;
}
}   // namespace ns_BGSJSONUtil_GetDependencyName

// @f4 0x14296fec0
namespace ns_BGSJSONUtil_GetNameFromHelpData {
extern void* FRIENDLY_NAME_JSON_NAME;

bool Json_Value_isMember_char(void* object, void* data);
void* Json_Value_operator_index_jsoncpp_2(void* object, void* data);
void* Json_Value_asCString(void* result);

void* BGSJSONUtil_GetNameFromHelpData(void* object)
{
    if (Json_Value_isMember_char(object, FRIENDLY_NAME_JSON_NAME))
    {
        void* result = Json_Value_operator_index_jsoncpp_2(object, FRIENDLY_NAME_JSON_NAME);
        return Json_Value_asCString(result);
    }
    return NULL;
}
}   // namespace ns_BGSJSONUtil_GetNameFromHelpData

// @f4 0x14296ff10
namespace ns_BGSJSONUtil_GetDescriptionFromHelpData {
extern void* DESCRIPTION_JSON_NAME;

bool Json_Value_isMember_char(void* object, void* data);
void* Json_Value_operator_index_jsoncpp_2(void* object, void* data);
void* Json_Value_asCString(void* result);

void* BGSJSONUtil_GetDescriptionFromHelpData(void* object)
{
    if (Json_Value_isMember_char(object, DESCRIPTION_JSON_NAME))
    {
        void* result = Json_Value_operator_index_jsoncpp_2(object, DESCRIPTION_JSON_NAME);
        return Json_Value_asCString(result);
    }
    return NULL;
}
}   // namespace ns_BGSJSONUtil_GetDescriptionFromHelpData

// @f4 0x14296ff60
#pragma push_macro("P")
namespace ns_BGSJSONUtil_GetTypeFromHelpData {
extern "C"
{
extern unsigned char BGSJSONUtil_TYPE_JSON_NAME[];
extern unsigned char TYPE_BOOLEAN_JSON_VALUE[];
extern unsigned char TYPE_FLOAT_JSON_VALUE[];
extern unsigned char TYPE_STRING_JSON_VALUE[];
extern unsigned char TYPE_INT_JSON_VALUE[];
extern unsigned char TYPE_UNSIGNED_JSON_VALUE[];
extern unsigned char TYPE_COLOR_JSON_VALUE[];
extern unsigned char TYPE_FILENAME_JSON_VALUE[];
extern unsigned char BGSJSONUtil_TYPE_ENUMERATION_JSON_VALUE[];
}

#define P(p) (*(char const* const*)(p))

namespace Json
{
class Value
{
public:
	bool isMember(char const*) const;
	Value& operator[](char const*);
	char const* asCString() const;
};
}

enum DataType
{
	TYPE_NONE = 0
};

// src: PC_PDB_2019 0x14296ff60
DataType BGSJSONUtil_GetTypeFromHelpData(Json::Value& help)
{
	int result = 0;
	if (help.isMember(P(BGSJSONUtil_TYPE_JSON_NAME)))
	{
		char const* s = help[P(BGSJSONUtil_TYPE_JSON_NAME)].asCString();
		if (s)
		{
			if (!_stricmp(s, P(TYPE_BOOLEAN_JSON_VALUE))) result = 1;
			else if (!_stricmp(s, P(TYPE_FLOAT_JSON_VALUE))) result = 2;
			else if (!_stricmp(s, P(TYPE_STRING_JSON_VALUE))) result = 3;
			else if (!_stricmp(s, P(TYPE_INT_JSON_VALUE))) result = 4;
			else if (!_stricmp(s, P(TYPE_UNSIGNED_JSON_VALUE))) result = 5;
			else if (!_stricmp(s, P(TYPE_COLOR_JSON_VALUE))) result = 6;
			else if (!_stricmp(s, P(TYPE_FILENAME_JSON_VALUE))) result = 7;
			else if (!_stricmp(s, P(BGSJSONUtil_TYPE_ENUMERATION_JSON_VALUE))) result = 8;
		}
	}
	return (DataType)result;
}
}   // namespace ns_BGSJSONUtil_GetTypeFromHelpData
#pragma pop_macro("P")

// @f4 0x1429700e0
namespace ns_BGSJSONUtil_GetPropertyEnabled {
struct ScrapHeap;

// A scratch buffer that draws a block from the thread scrap heap and frees it
// again when it goes out of scope.  src: reasoned name
struct ScratchBuffer {
    ScrapHeap* heap;    // +0x00
    uint32_t reserved;  // +0x08
    uint32_t count;     // +0x0c
    void* storage;      // +0x10
    void* extra;        // +0x18
};

// The block allocated for the scratch buffer: an element array at +0x30 with
// its count at +0x68.  src: reasoned name
struct ScratchBlock {
    char pad00[0x30];
    void* first;       // +0x30
    char pad38[0x30];
    uint32_t count;    // +0x68
};

extern "C" void BSTObjectArenaScrapAllocBase_ctor(ScratchBuffer* buffer);
extern "C" ScratchBlock* BSTObjectArenaScrapAlloc_Allocate(ScratchBuffer* buffer, uint32_t size);
extern "C" bool GetPropertyEnabledHelper_char_Json_Value_Json_Value_BSTScrapSet_Json_Value(void* self, void* arg2, void* arg3, ScratchBuffer* buffer);
extern "C" void BSTBTreePolicy_dtor_JSONMetaData(ScratchBuffer* buffer);

// Runs a query against a scratch block and releases the block afterwards.
// src: reasoned name
extern "C" bool BGSJSONUtil_GetPropertyEnabled(void* self, void* arg2, void* arg3)
{
    ScratchBuffer buffer;
    BSTObjectArenaScrapAllocBase_ctor(&buffer);

    buffer.count = 6;
    buffer.reserved = 0;
    buffer.storage = NULL;
    buffer.extra = NULL;

    ScratchBlock* block = BSTObjectArenaScrapAlloc_Allocate(&buffer, 0x80);
    block->count = 0;
    block->first = NULL;
    buffer.storage = block;

    bool result = GetPropertyEnabledHelper_char_Json_Value_Json_Value_BSTScrapSet_Json_Value(self, arg2, arg3, &buffer);
    BSTBTreePolicy_dtor_JSONMetaData(&buffer);
    return result;
}
}   // namespace ns_BGSJSONUtil_GetPropertyEnabled

// @f4 0x142970180
namespace ns_BGSJSONUtil_Add64BitValue {
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

struct StringToken
{
    StringToken* InitFromString(const char* text);

    char data[0x20];
};

struct Table;
struct Entry;

Entry* Json_Value_operator_index_jsoncpp_2(Table* table, void* key);
void* Json_Value_operator_assign(Entry* entry, StringToken* token);

void* BGSJSONUtil_Add64BitValue(Table* table, void* key, uint64_t id)
{
    StringToken token;
    char text[0x15];
    FormatTextBuffer(text, sizeof(text), "%llu", id);
    StringToken* name = token.InitFromString(text);
    return Json_Value_operator_assign(Json_Value_operator_index_jsoncpp_2(table, key), name);
}
}   // namespace ns_BGSJSONUtil_Add64BitValue

// @f4 0x1429701f0
namespace ns_GetPropertyEnabledHelper {
namespace Json {
class Value {
public:
  Value &operator[](const char *key);
  bool isMember(const char *key) const;
  const char *asCString() const;
  bool asBool() const;
  unsigned int asUInt() const;
};
} // namespace Json
namespace BGSJSONUtil {
enum DataType { kBool = 1, kString = 3, kForm = 7 };
DataType GetTypeFromHelpData(Json::Value &arHelpData);
} // namespace BGSJSONUtil

template <class T> class BSTScrapSet;
// SetAtImpl receives the set through its B-tree policy base at offset zero.
extern bool BSTBTreePolicy_SetAtImpl_Json_Value_Json_Value(BSTScrapSet<Json::Value *> *self, Json::Value *const &arKey,
                          Json::Value *const &arValue);
template <class T> class BSTScrapSet {
public:
  struct Node {
    T keys[6];
    Node *children[7];
    unsigned int size;
  };
  void *allocator[2];
  Node *root;
  bool Contains(const T &key) const {
    for (const Node *node = root; node;) {
      unsigned int size = node->size;
      unsigned int lo = 0, hi = size;
      while (lo < hi) {
        unsigned int mid = (lo + hi) >> 1;
        if (key <= node->keys[mid])
          hi = mid;
        else
          lo = mid + 1;
      }
      if (hi < size && node->keys[hi] == key)
        return true;
      node = node->children[hi];
    }
    return false;
  }
  bool Insert(const T &key) {
    if (Contains(key))
      return false;
    BSTBTreePolicy_SetAtImpl_Json_Value_Json_Value(this, key, key);
    return true;
  }
};
extern const char *DEPENDENCY_JSON_NAME_2;
extern const char *DEPENDENCY_INVERSE_JSON_NAME;

namespace {

// src: PC_PDB_2019 0x1429701f0
bool GetPropertyEnabledHelper(const char *apPropertyName, Json::Value &arMetadata, Json::Value &arProperties,
                              BSTScrapSet<Json::Value *> &arVisitedMetadata) {
  bool bResult = true;
  Json::Value *rproperty = &arMetadata[apPropertyName];
  if (arVisitedMetadata.Insert(rproperty)) {
    Json::Value *const pProperty = rproperty;
    if (pProperty->isMember(DEPENDENCY_JSON_NAME_2)) {
      const char *pEnabledBy = (*pProperty)[DEPENDENCY_JSON_NAME_2].asCString();
      if (pEnabledBy) {
        const bool bInvert = rproperty->isMember(DEPENDENCY_INVERSE_JSON_NAME);
        bResult =
            bInvert != GetPropertyEnabledHelper(pEnabledBy, arMetadata, arProperties, arVisitedMetadata);
        if (bResult) {
          Json::Value &rValue = arProperties[pEnabledBy];
          switch (BGSJSONUtil::GetTypeFromHelpData(arMetadata[pEnabledBy])) {
          case BGSJSONUtil::kBool:
            rValue.asBool();
            // Fall through to the unsigned test.
          default:
            bResult = bInvert == (rValue.asUInt() == 0);
            break;
          case BGSJSONUtil::kString:
          case BGSJSONUtil::kForm: {
            const char *pValue = rValue.asCString();
            const int empty = !pValue || !*pValue;
            bResult = static_cast<unsigned char>(bInvert) == static_cast<unsigned char>(empty);
            break;
          }
          }
        }
      }
    }
  }
  return bResult;
}
}
}   // namespace ns_GetPropertyEnabledHelper

// @f4 0x1429703a0
namespace ns_BSTBTreePolicy_ClearEachImpl_JSONMetaData {
extern void BSTBTreePolicy_ClearNode_JSONMetaData(void* self, void* a2, void* arg, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearEachImpl_JSONMetaData(void* self, void* arg, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    BSTBTreePolicy_ClearNode_JSONMetaData(self, base + 0x10, arg, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearEachImpl_JSONMetaData

// @f4 0x142970400
namespace ns_BSTBTreePolicy_ClearNode_JSONMetaData {
struct TreeNode;

struct TreeOwner {
    char field_00[0xc];
    int total;
    char field_10[8];
    TreeNode* free_list;
};

struct TreeNode {
    char field_00[0x30];
    TreeNode* children[7];
    unsigned int count;
};

extern void BSTObjectArenaScrapAlloc_Deallocate(TreeOwner* owner, TreeNode* node);

// Recursively releases a node and its children, either freeing or recycling it.
void BSTBTreePolicy_ClearNode_JSONMetaData(TreeOwner* owner, TreeNode** slot, void* context, bool release)
{
    TreeNode* node = *slot;
    if (node != 0) {
        unsigned int count = node->count;
        if (count != 0) {
            TreeNode** child = node->children;
            do {
                BSTBTreePolicy_ClearNode_JSONMetaData(owner, child, context, release);
                ++child;
                --count;
            } while (count != 0);
            BSTBTreePolicy_ClearNode_JSONMetaData(owner, child, context, release);
        }
        if (release) {
            BSTObjectArenaScrapAlloc_Deallocate(owner, node);
            owner->total -= 6;
        } else {
            node->children[0] = owner->free_list;
            node->count = 0;
            owner->free_list = node;
        }
    }
    *slot = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearNode_JSONMetaData

// @f4 0x1429704e0
namespace ns_CreateRangeT_unsigned_int_Json_Value_Json_Value_u_int_u_int {
// Builds a JSON range object and attaches it to the output object.
namespace Json {

class Value {
public:
    Value(unsigned int value);
    Value(bool value);
    Value(const Value& other);
    Value& operator=(Value other);
    Value& operator[](const char* key);

private:
    union ValueHolder {
        bool boolValue;
        int intValue;
        unsigned int uintValue;
        double realValue;
        void* pointerValue;
        unsigned char bytes[40];
    } holder;
    unsigned int type;
};

} // namespace Json

extern const char* MIN_JSON_NAME;
extern const char* INCLUSIVE_MINIMUM_JSON_NAME;
extern const char* RANGE_JSON_NAME;

Json::Value& CreateRangeT_unsigned_int_Json_Value_Json_Value_u_int_u_int(Json::Value& out, Json::Value& range, unsigned int value, unsigned int flag)
{
    range[MIN_JSON_NAME] = value;
    bool enabled = flag & 1;
    range[INCLUSIVE_MINIMUM_JSON_NAME] = enabled;
    out[RANGE_JSON_NAME] = range;
    return out;
}
}   // namespace ns_CreateRangeT_unsigned_int_Json_Value_Json_Value_u_int_u_int

// @f4 0x1429705a0
namespace ns_CreateRangeT_unsigned_int_Json_Value_Json_Value_u_int_u_int_u_int {
extern uint64_t MIN_JSON_NAME;
extern uint64_t MAX_JSON_NAME;
extern uint64_t INCLUSIVE_MINIMUM_JSON_NAME;
extern uint64_t INCLUSIVE_MAXIMUM_JSON_NAME;
extern uint64_t RANGE_JSON_NAME;
uint64_t Json_Value_ctor_bool(uint64_t, uint8_t);
uint64_t Json_Value_operator_index_jsoncpp_2(uint64_t, uint64_t);
void Json_Value_operator_assign(uint64_t, uint64_t);
uint64_t Json_Value_ctor_u_int(uint64_t, uint32_t);
uint64_t Json_Value_ctor_Json_Value(uint64_t, uint64_t);

uint64_t
CreateRangeT_unsigned_int_Json_Value_Json_Value_u_int_u_int_u_int(uint64_t argument1,uint64_t argument2,uint32_t argument3,uint32_t argument4,
             uint32_t argument5)

{
  uint64_t value1;
  uint64_t value2;
  uint8_t value3 [48];

  value1 = Json_Value_ctor_bool((uint64_t)(value3),(uint8_t)((uint8_t)argument5 & 1));
  value2 = Json_Value_operator_index_jsoncpp_2((uint64_t)(argument2),(uint64_t)(INCLUSIVE_MINIMUM_JSON_NAME));
  Json_Value_operator_assign((uint64_t)(value2),(uint64_t)(value1));
  value1 = Json_Value_ctor_u_int((uint64_t)(value3),(uint32_t)(argument3));
  value2 = Json_Value_operator_index_jsoncpp_2((uint64_t)(argument2),(uint64_t)(MIN_JSON_NAME));
  Json_Value_operator_assign((uint64_t)(value2),(uint64_t)(value1));
  value1 = Json_Value_ctor_bool((uint64_t)(value3),(uint8_t)((uint8_t)(argument5 >> 1) & 1));
  value2 = Json_Value_operator_index_jsoncpp_2((uint64_t)(argument2),(uint64_t)(INCLUSIVE_MAXIMUM_JSON_NAME));
  Json_Value_operator_assign((uint64_t)(value2),(uint64_t)(value1));
  value1 = Json_Value_ctor_u_int((uint64_t)(value3),(uint32_t)(argument4));
  value2 = Json_Value_operator_index_jsoncpp_2((uint64_t)(argument2),(uint64_t)(MAX_JSON_NAME));
  Json_Value_operator_assign((uint64_t)(value2),(uint64_t)(value1));
  value1 = Json_Value_ctor_Json_Value((uint64_t)(value3),(uint64_t)(argument2));
  value2 = Json_Value_operator_index_jsoncpp_2((uint64_t)(argument1),(uint64_t)(RANGE_JSON_NAME));
  Json_Value_operator_assign((uint64_t)(value2),(uint64_t)(value1));
  return argument1;
}
}   // namespace ns_CreateRangeT_unsigned_int_Json_Value_Json_Value_u_int_u_int_u_int

// @f4 0x1429706d0
namespace ns_CreateRangeT_float_Json_Value_Json_Value_float_u_int {
struct Local {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct Context;
struct Value;
struct Text;

extern uint64_t MIN_JSON_NAME;
extern uint64_t INCLUSIVE_MINIMUM_JSON_NAME;
extern uint64_t RANGE_JSON_NAME;

Value* Json_Value_ctor_double(Local* local, double value);
Value* Json_Value_ctor_bool(Local* local, bool value);
Value* Json_Value_ctor_Json_Value(Local* local, void* value);
Text* Json_Value_operator_index_jsoncpp_2(Context* context, uint64_t key);
Text* Json_Value_operator_assign(Text* text, Value* value);

Context* CreateRangeT_float_Json_Value_Json_Value_float_u_int(Context* arg1, Context* arg2, float value, uint32_t flag)
{
    Local local;
    Value* boxed = Json_Value_ctor_double(&local, (double)value);
    Json_Value_operator_assign(Json_Value_operator_index_jsoncpp_2(arg2, MIN_JSON_NAME), boxed);
    boxed = Json_Value_ctor_bool(&local, (bool)(flag & 1));
    Json_Value_operator_assign(Json_Value_operator_index_jsoncpp_2(arg2, INCLUSIVE_MINIMUM_JSON_NAME), boxed);
    boxed = Json_Value_ctor_Json_Value(&local, arg2);
    Json_Value_operator_assign(Json_Value_operator_index_jsoncpp_2(arg1, RANGE_JSON_NAME), boxed);
    return arg1;
}
}   // namespace ns_CreateRangeT_float_Json_Value_Json_Value_float_u_int

// @f4 0x142970790
namespace ns_CreateRangeT_float_Json_Value_Json_Value_float_float_u_int {
extern void* MIN_JSON_NAME;
extern void* MAX_JSON_NAME;
extern void* INCLUSIVE_MINIMUM_JSON_NAME;
extern void* INCLUSIVE_MAXIMUM_JSON_NAME;
extern void* RANGE_JSON_NAME;
void* Json_Value_ctor_Json_Value(void*, void*);
void* Json_Value_ctor_double(void*, double);
void* Json_Value_ctor_bool(void*, uint8_t);
void* Json_Value_operator_assign(void*, void*);
void* Json_Value_operator_index_jsoncpp_2(void*, void*);

void* CreateRangeT_float_Json_Value_Json_Value_float_float_u_int(void* apArg1, void* apArg2, float apArg3, float apArg4, uint32_t apArg5)
{
    unsigned char tmp[40];
    void* result = Json_Value_ctor_bool(tmp, (uint8_t)(apArg5 & 1));
    void* result2 = Json_Value_operator_index_jsoncpp_2(apArg2, INCLUSIVE_MINIMUM_JSON_NAME);
    Json_Value_operator_assign(result2, result);
    void* result4 = Json_Value_ctor_double(tmp, (double)apArg3);
    void* result5 = Json_Value_operator_index_jsoncpp_2(apArg2, MIN_JSON_NAME);
    Json_Value_operator_assign(result5, result4);
    void* result7 = Json_Value_ctor_bool(tmp, (uint8_t)((apArg5 >> 1) & 1));
    void* result8 = Json_Value_operator_index_jsoncpp_2(apArg2, INCLUSIVE_MAXIMUM_JSON_NAME);
    Json_Value_operator_assign(result8, result7);
    void* result10 = Json_Value_ctor_double(tmp, (double)apArg4);
    void* result11 = Json_Value_operator_index_jsoncpp_2(apArg2, MAX_JSON_NAME);
    Json_Value_operator_assign(result11, result10);
    void* result13 = Json_Value_ctor_Json_Value(tmp, apArg2);
    void* result14 = Json_Value_operator_index_jsoncpp_2(apArg1, RANGE_JSON_NAME);
    Json_Value_operator_assign(result14, result13);
    return apArg1;
}
}   // namespace ns_CreateRangeT_float_Json_Value_Json_Value_float_float_u_int

// @f4 0x1429708d0
namespace ns_CreateRangedTypeT_unsigned_int_Json_Value_u_int_u_int {
struct Local {
    char data[0x30];
};
void Json_Value_ctor_Json_ValueType(Local* local, void* source);
void CreateRangeT_unsigned_int_Json_Value_Json_Value_u_int_u_int(void* object, Local* local, uint32_t a, uint32_t b);
void Json_Value_dtor(Local* local);

// Runs CreateRangeT_unsigned_int_Json_Value_Json_Value_u_int_u_int with a fresh local object (built by Json_Value_ctor_Json_ValueType, destroyed by Json_Value_dtor).
void* CreateRangedTypeT_unsigned_int_Json_Value_u_int_u_int(void* object, uint32_t a, uint32_t b)
{
    Local local;
    Json_Value_ctor_Json_ValueType(&local, 0);
    CreateRangeT_unsigned_int_Json_Value_Json_Value_u_int_u_int(object, &local, a, b);
    Json_Value_dtor(&local);
    return object;
}
}   // namespace ns_CreateRangedTypeT_unsigned_int_Json_Value_u_int_u_int

// @f4 0x142970930
namespace ns_CreateRangedTypeT_unsigned_int_Json_Value_u_int_u_int_u_int {
struct Localm38;

struct Localm38
{
	char pad00[0x30];
};

void Json_Value_ctor_Json_ValueType(void*, unsigned int);
void CreateRangeT_unsigned_int_Json_Value_Json_Value_u_int_u_int_u_int(unsigned __int64, void*, unsigned int, unsigned int, unsigned int);
void Json_Value_dtor(void*);

unsigned __int64 CreateRangedTypeT_unsigned_int_Json_Value_u_int_u_int_u_int(unsigned __int64 auiArg0, unsigned int auiArg1, unsigned int auiArg2, unsigned int auiArg3)
{
	Localm38 kLocalm38;
	Json_Value_ctor_Json_ValueType(&kLocalm38, 0);
	CreateRangeT_unsigned_int_Json_Value_Json_Value_u_int_u_int_u_int(auiArg0, &kLocalm38, (unsigned int)auiArg1, (unsigned int)auiArg2, (unsigned int)auiArg3);
	Json_Value_dtor(&kLocalm38);
	return auiArg0;
}
}   // namespace ns_CreateRangedTypeT_unsigned_int_Json_Value_u_int_u_int_u_int

// @f4 0x1429709a0
namespace ns_CreateRangedTypeT_float_Json_Value_float_u_int {
struct Localm48;

struct Localm48
{
	char pad00[0x30];
};

void Json_Value_ctor_Json_ValueType(void*, unsigned int);
void CreateRangeT_float_Json_Value_Json_Value_float_u_int(unsigned __int64, void*, float, unsigned int);
void Json_Value_dtor(void*);

unsigned __int64 CreateRangedTypeT_float_Json_Value_float_u_int(unsigned __int64 auiArg0, float afArg1, unsigned int auiArg2)
{
	Localm48 kLocalm48;
	Json_Value_ctor_Json_ValueType(&kLocalm48, 0);
	CreateRangeT_float_Json_Value_Json_Value_float_u_int(auiArg0, &kLocalm48, afArg1, (unsigned int)auiArg2);
	Json_Value_dtor(&kLocalm48);
	return auiArg0;
}
}   // namespace ns_CreateRangedTypeT_float_Json_Value_float_u_int

// @f4 0x142970a00
namespace ns_CreateRangedTypeT_float_Json_Value_float_float_u_int {
struct Temp
{
    char data[0x30];
};

struct Result;

Temp* Json_Value_ctor_Json_ValueType(Temp* self, void* arg) throw();
void Json_Value_dtor(Temp* self) throw();
void CreateRangeT_float_Json_Value_Json_Value_float_float_u_int(Result* self, Temp* temp, float a, float b, uint32_t c) throw();

Result* CreateRangedTypeT_float_Json_Value_float_float_u_int(Result* self, float a, float b, uint32_t c)
{
    Temp temp;
    Json_Value_ctor_Json_ValueType(&temp, 0);
    CreateRangeT_float_Json_Value_Json_Value_float_float_u_int(self, &temp, a, b, c);
    Json_Value_dtor(&temp);
    return self;
}
}   // namespace ns_CreateRangedTypeT_float_Json_Value_float_float_u_int

// @f4 0x142970a70
namespace ns_BSTBTreePolicy_InsertEntry_JSONMetaData {
namespace Json {
class Value;
}
struct BSTObjectArenaScrapAlloc;
template <class Key> struct BSTScrapSet {
  struct Entry {
    Key key;
    Entry() {}
    Entry(const Entry &other) : key(other.key) {}
  };
};
template <class Key, class Value, class Entry, class Allocator,
          unsigned PageBytes, bool IsMap>
class BSTBTreePolicy;

typedef BSTBTreePolicy<Json::Value *, Json::Value *,
                       BSTScrapSet<Json::Value *>::Entry,
                       BSTObjectArenaScrapAlloc, 128, false>
    JsonValueScrapTree;

template <>
class BSTBTreePolicy<Json::Value *, Json::Value *,
                     BSTScrapSet<Json::Value *>::Entry,
                     BSTObjectArenaScrapAlloc, 128, false> {
  typedef Json::Value *Key;
  typedef BSTScrapSet<Key>::Entry Entry;
  enum { Half = 3, Capacity = 2 * Half };
  struct Node {
    Entry keys[Capacity];
    Node *children[Capacity + 1];
    unsigned size;
    void BSTBTreePolicy_ShiftRight_JSONMetaData(unsigned, unsigned);
    void BSTBTreePolicy_MoveToNode_JSONMetaData(unsigned, Node *, unsigned, unsigned);
  };
  struct EntryAccum {
    Entry entry;
    Node *right;
    void AdoptNodeEntry(Node *, unsigned);
  };
  struct NoOpFunctor {};
  template <class Functor> struct PreviousValueInvokedDetect {
    Functor *visitor;
    unsigned countAdded;
  };
  Node *NewNode();
  template <class Visitor>
  bool InsertEntry(Node *, unsigned &, EntryAccum &, const Key &, const Key &,
                   Visitor &, bool);
};

// src: PDB, BSTBTreePolicy::InsertEntry for the Json::Value * scrap set.
template <>
bool JsonValueScrapTree::InsertEntry(
    Node *node, unsigned &split, EntryAccum &result, const Key &key,
    const Key &value, PreviousValueInvokedDetect<NoOpFunctor> &existing,
    bool unique) {
  const unsigned size = node->size;
  unsigned lo = 0, hi = size;
  while (lo < hi) {
    const unsigned mid = (lo + hi) >> 1;
    if (key <= node->keys[mid].key)
      hi = mid;
    else
      lo = mid + 1;
  }
  if (hi < size && node->keys[hi].key == key) {
    if (!unique) {
      existing.countAdded = 0;
      return true;
    }
    existing.countAdded = 0;
    return false;
  }
  EntryAccum incoming;
  incoming.right = 0;
  Node *child = node->children[hi];
  if (child) {
    bool ok = InsertEntry(child, split, incoming, key, value, existing, unique);
    if (!split)
      return ok;
  } else {
    incoming.entry.key = key;
    split = 1;
  }
  if (size < Capacity) {
    node->BSTBTreePolicy_ShiftRight_JSONMetaData(hi, size);
    new (node->keys + hi) Entry(incoming.entry);
    node->children[hi + 1] = incoming.right;
    node->size = size + 1;
    split = 0;
    return true;
  }
  Node *right = NewNode();
  if (hi < Half) {
    result.AdoptNodeEntry(node, Half - 1);
    const unsigned moveCount = Half - 1 - hi;
    if (moveCount) {
      size_t bytes = moveCount * sizeof(Entry);
      memmove_s(node->keys + hi + 1, bytes, node->keys + hi, bytes);
      bytes = moveCount * sizeof(Node *);
      memmove_s(node->children + 2 + hi, bytes, node->children + 1 + hi, bytes);
    }
    new (node->keys + hi) Entry(incoming.entry);
    node->children[hi + 1] = incoming.right;
    memcpy_s(right->keys, Half * sizeof(Entry), node->keys + Half,
             Half * sizeof(Entry));
    memcpy_s(right->children + 1, Half * sizeof(Node *),
             node->children + Half + 1, Half * sizeof(Node *));
  } else {
    unsigned dest = 0;
    const unsigned shift = hi - Half;
    if (shift) {
      result.AdoptNodeEntry(node, Half);
      const unsigned prefix = shift - 1;
      right->BSTBTreePolicy_MoveToNode_JSONMetaData(0, node, Half + 1, prefix);
      new (right->keys + prefix) Entry(incoming.entry);
      right->children[prefix + 1] = incoming.right;
      dest = shift;
    } else {
      result.entry.key = incoming.entry.key;
      result.right = incoming.right;
    }
    if (dest < Half)
      right->BSTBTreePolicy_MoveToNode_JSONMetaData(dest, node, Half + dest, Half - dest);
  }
  node->size = Half;
  right->size = Half;
  right->children[0] = result.right;
  result.right = right;
  return true;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_JSONMetaData

// @f4 0x142970d50
namespace ns_BSTBTreePolicy_InsertEntry_JSONMetaData_2 {
// Stand-ins (Q5 flagged until include/ has these).
struct Node {
    void* f00;            // +0x00
    char pad08[0x28];     // +0x08 .. +0x2f (Q4 debt)
    Node* f30;    // +0x30
    void* f38;            // +0x38
    char pad40[0x28];     // +0x40 .. +0x67 (Q4 debt)
    int f68;              // +0x68
};

struct Cls {
    char pad00[0x08];     // Q4 debt
    int f8;               // +0x08
    int fc;               // +0x0c
    char pad10[0x08];     // Q4 debt
    Node* f18;   // +0x18
};

struct A142970d50 {
    void* f0;
    void* f8;
};

struct S142970d50 {
    uint64_t f0;
    int f8;
};

extern bool BSTBTreePolicy_InsertEntry_JSONMetaData(Cls*, Node*, int*, A142970d50*, void*, void*, S142970d50*, bool);
extern void* BSTObjectArenaScrapAlloc_Allocate(Cls*, int);

bool BSTBTreePolicy_InsertEntry_JSONMetaData_2(Cls* self, Node** pp, void* p3, void* p4, uint64_t p5, bool p6)
{
    Node* cur = *pp;
    A142970d50 a;
    a.f8 = 0;
    int status = 0;
    S142970d50 s;
    s.f0 = p5;
    s.f8 = 1;
    bool ok = BSTBTreePolicy_InsertEntry_JSONMetaData(self, cur, &status, &a, p3, p4, &s, p6);
    if (status != 0) {
        Node* n = self->f18;
        if (n != 0) {
            self->f18 = n->f30;
        } else {
            n = (Node*)BSTObjectArenaScrapAlloc_Allocate(self, 0x80);
            self->fc += 6;
        }
        n->f68 = 1;
        n->f30 = cur;
        n->f00 = a.f0;
        n->f38 = a.f8;
        *pp = n;
    }
    self->f8 += s.f8;
    return ok;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_JSONMetaData_2

// @f4 0x142970e30
namespace ns_BSTBTreePolicy_InsertEntryAtRoot_JSONMetaData {
struct Node {
    char field_00[0x30];
    Node* next;
    char field_38[0x30];
    uint32_t field_68;
};

struct Pool {
    char field_00[0xc];
    uint32_t count;
    Node* root;
    Node* freeList;
};

Node* BSTObjectArenaScrapAlloc_Allocate(Pool* pool, uint32_t size);
bool BSTBTreePolicy_InsertEntry_JSONMetaData_2(Pool* pool, Node** slot, void* first, void* second, void* third, bool flag);

// Creates the root node from the free list (or a fresh allocation) when absent, then forwards the arguments.
bool BSTBTreePolicy_InsertEntryAtRoot_JSONMetaData(Pool* pool, void* first, void* second, void* third, bool flag)
{
    if (!pool->root) {
        Node* node = pool->freeList;
        if (node) {
            pool->freeList = node->next;
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(pool, 0x80);
            pool->count += 6;
        }
        node->field_68 = 0;
        pool->root = node;
        node->next = 0;
    }
    return BSTBTreePolicy_InsertEntry_JSONMetaData_2(pool, &pool->root, first, second, third, flag);
}
}   // namespace ns_BSTBTreePolicy_InsertEntryAtRoot_JSONMetaData

// @f4 0x142970ed0
namespace ns_BSTBTreePolicy_Search_JSONMetaData {
// addr: 0x140063c60
// src: reasoned from disassembly
class TESObjectREFR;

struct NoOpSearchFunctor
{
};

// Node of the b-tree: up to 6 keys and 7 child pointers, the key count at the end.
struct BTreeSearchNode
{
    TESObjectREFR * m_keys[6];
    BTreeSearchNode * m_children[7];
    unsigned int m_uiCount;
};

// Descends the tree from apNode following the key arKey refers to, binary
// searching each level; true if a key compares equal, false at a null child.
bool BSTBTreePolicy_Search_JSONMetaData(BTreeSearchNode const * apNode, TESObjectREFR * const & arKey, NoOpSearchFunctor & arFunctor)
{
    BTreeSearchNode const * pNode = apNode;
    bool bResult = false;
    for (;;)
    {
        unsigned int uiCount = pNode->m_uiCount;
        unsigned int uiLow = 0;
        unsigned int uiHigh = uiCount;
        if (uiCount)
        {
            TESObjectREFR * pKey = arKey;
            while (uiLow < uiHigh)
            {
                unsigned int uiMid = (uiLow + uiHigh) >> 1;
                if (pKey <= pNode->m_keys[uiMid])
                    uiHigh = uiMid;
                else
                    uiLow = uiMid + 1;
            }
            if (uiHigh < uiCount && pNode->m_keys[uiHigh] == pKey)
            {
                bResult = true;
                break;
            }
        }
        pNode = pNode->m_children[uiHigh];
        if (!pNode)
            break;
    }
    return bResult;
}
}   // namespace ns_BSTBTreePolicy_Search_JSONMetaData

// @f4 0x142970f50
namespace ns_BSTBTreePolicy_SetAtImpl_JSONMetaData {
struct Arg;
void BSTBTreePolicy_InsertEntryAtRoot_JSONMetaData(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void BSTBTreePolicy_SetAtImpl_JSONMetaData(Arg* a, Arg* b, Arg* c, Arg* d)
{
    BSTBTreePolicy_InsertEntryAtRoot_JSONMetaData(a, b, c, d, false);
}
}   // namespace ns_BSTBTreePolicy_SetAtImpl_JSONMetaData

// @f4 0x142970f70
namespace ns_BSTBTree_ctor_JSONMetaData {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTree_ctor_JSONMetaData(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTBTree_ctor_JSONMetaData

// @f4 0x142970fc0
namespace ns_BSTBTreePolicy_ctor_JSONMetaData {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTreePolicy_ctor_JSONMetaData(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTBTreePolicy_ctor_JSONMetaData
