// Functions of jsoncpp/lib_json/jsoncpp in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string>
#include <vector>

// @f4 0x1414a2410
namespace ns_Json_valueToString_int {
void Json_valueToString_int64(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int);

unsigned __int64 Json_valueToString_int(unsigned __int64 auiArg0, unsigned int auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	Json_valueToString_int64(auiArg0, (int)((unsigned int)auiArg1), auiArg2, auiArg3, 0);
	return auiArg0;
}
}   // namespace ns_Json_valueToString_int

// @f4 0x1414a2440
namespace ns_Json_valueToString_uint {
struct Object1414a2440 {
    Object1414a2440* Json_valueToString_uint(uint32_t value, void* c, void* d);
};
void Json_valueToString_uint64(Object1414a2440* object, uint64_t value, void* c, void* d, uint32_t e);

Object1414a2440* Object1414a2440::Json_valueToString_uint(uint32_t value, void* c, void* d)
{
    Json_valueToString_uint64(this, value, c, d, 0);
    return this;
}
}   // namespace ns_Json_valueToString_uint

// @f4 0x1414a2740
namespace ns_Json_valueToString_bool {
// src: PC_PDB_2019 0x1414a2740
// src: jsoncpp 1.6.2 src/lib_json/json_writer.cpp (valueToString(bool))

namespace Json {
std::string valueToString(bool value) { return value ? "true" : "false"; }
}
}   // namespace ns_Json_valueToString_bool

// @f4 0x1414a27a0
namespace ns_Json_Exception_what {
struct StandInStruct {
    uint8_t pad0[0x18];
    void* field18;
    uint8_t pad20[0x10];
    uint64_t field30;
};

void* Json_Exception_what(StandInStruct* obj)
{
    void* result = reinterpret_cast<void*>(&obj->field18);
    if (obj->field30 >= 0x10) {
        result = *reinterpret_cast<void**>(result);
    }
    return result;
}
}   // namespace ns_Json_Exception_what

// @f4 0x1414a27b0
namespace ns_Json_BuiltStyledStreamWriter_write {
struct Object;

struct Member28_Object
{
	char data[0x38];
};

struct Memberb8_Object
{
	char data[0x20];
};

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	char pad10[0x18];
	Member28_Object k28;
	unsigned __int64 u60;
	char pad68[0x50];
	Memberb8_Object kb8;
	unsigned char ud8;
};

extern char str_empty[];
void std_basic_string_char_std_char_traits_char_std_allocator_char_assign_Debris(void*, void*, unsigned int);
void Json_BuiltStyledStreamWriter_writeCommentBeforeValue(Object*, unsigned __int64);
unsigned __int64 std_operator_cast_std_char_traits_char_jsoncpp(unsigned __int64, unsigned char);
void std_operator_cast_char_std_char_traits_char_std_allocator_char(unsigned __int64, void*);
void Json_BuiltStyledStreamWriter_writeValue(Object*, unsigned __int64);
void Json_BuiltStyledStreamWriter_writeCommentAfterValueOnSameLine(Object*, unsigned __int64);

unsigned int Json_BuiltStyledStreamWriter_write(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	apThis->ud8 = apThis->ud8 & 0xfe;
	apThis->ud8 = apThis->ud8 | 2;
	apThis->u8 = auiArg2;
	std_basic_string_char_std_char_traits_char_std_allocator_char_assign_Debris(&apThis->k28, str_empty, 0);
	Json_BuiltStyledStreamWriter_writeCommentBeforeValue(apThis, auiArg1);
	if (!(apThis->ud8 & 2))
	{
	if (apThis->u60)
	{
	unsigned __int64 jsoncpp = std_operator_cast_std_char_traits_char_jsoncpp(apThis->u8, 0xa);
	std_operator_cast_char_std_char_traits_char_std_allocator_char(jsoncpp, &apThis->k28);
	}
	}
	apThis->ud8 = apThis->ud8 | 2;
	Json_BuiltStyledStreamWriter_writeValue(apThis, auiArg1);
	Json_BuiltStyledStreamWriter_writeCommentAfterValueOnSameLine(apThis, auiArg1);
	std_operator_cast_char_std_char_traits_char_std_allocator_char(apThis->u8, &apThis->kb8);
	apThis->u8 = 0;
	return 0;
}
}   // namespace ns_Json_BuiltStyledStreamWriter_write

// @f4 0x1414a2870
namespace ns_Json_FastWriter_write {
struct String_1414a2870
{
    union { char buf[16]; char* ptr; };
    uint64_t size;
    uint64_t cap;
};

void std_basic_string_char_std_char_traits_char_std_allocator_char_assign_Debris(String_1414a2870* self, const char* s, uint64_t n, uint64_t extra, int zero);
void std_basic_string_char_std_char_traits_char_std_allocator_char_assign_basic_string(String_1414a2870* self, const String_1414a2870* src, uint64_t pos, uint64_t n);
void std_basic_string_char_std_char_traits_char_std_allocator_char_append_jsoncpp(String_1414a2870* self, const char* s, int flag);

class FastWriter_1414a2870
{
public:
    virtual void v00();
    virtual String_1414a2870* Json_FastWriter_write(String_1414a2870* result, void* root, uint64_t extra);   // slot 1

    void Json_FastWriter_writeValue(void* root);

    String_1414a2870 document;      // 0x08
    char pad28[2];
    bool omitEndingLineFeed;        // 0x2a
};

extern const char str_empty[];
extern const char str_empty_12[];

String_1414a2870* FastWriter_1414a2870::Json_FastWriter_write(String_1414a2870* result, void* root, uint64_t extra)
{
    std_basic_string_char_std_char_traits_char_std_allocator_char_assign_Debris(&document, str_empty, 0, extra, 0);
    Json_FastWriter_writeValue(root);
    if (!omitEndingLineFeed)
        std_basic_string_char_std_char_traits_char_std_allocator_char_append_jsoncpp(&document, str_empty_12, 1);
    result->cap = 15;
    result->size = 0;
    result->buf[0] = 0;
    std_basic_string_char_std_char_traits_char_std_allocator_char_assign_basic_string(result, &document, 0, (uint64_t)-1);
    return result;
}
}   // namespace ns_Json_FastWriter_write

// @f4 0x1414a2910
namespace ns_Json_StyledStreamWriter_write {
struct Object;

struct Member20_Object
{
	char data[0x48];
};

struct Object
{
	char pad00[0x18];
	unsigned __int64 u18;
	Member20_Object k20;
	unsigned char u68;
};

extern char str_empty[];
extern char str_empty_12[];
void std_basic_string_char_std_char_traits_char_std_allocator_char_assign_Debris(void*, void*, unsigned int);
void Json_StyledStreamWriter_writeCommentBeforeValue(Object*, unsigned __int64);
unsigned __int64 std_operator_cast_std_char_traits_char_jsoncpp(unsigned __int64, unsigned char);
void std_operator_cast_char_std_char_traits_char_std_allocator_char(unsigned __int64, void*);
void Json_StyledStreamWriter_writeValue(Object*, unsigned __int64);
void Json_StyledStreamWriter_writeCommentAfterValueOnSameLine(Object*, unsigned __int64);
unsigned __int64 std_operator_cast_std_char_traits_char_Debris(unsigned __int64, void*);

void Json_StyledStreamWriter_write(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	apThis->u68 = apThis->u68 & 0xfe;
	apThis->u18 = auiArg1;
	std_basic_string_char_std_char_traits_char_std_allocator_char_assign_Debris(&apThis->k20, str_empty, 0);
	apThis->u68 = apThis->u68 | 2;
	Json_StyledStreamWriter_writeCommentBeforeValue(apThis, auiArg2);
	if (!(apThis->u68 & 2))
	{
	unsigned __int64 jsoncpp = std_operator_cast_std_char_traits_char_jsoncpp(apThis->u18, 0xa);
	std_operator_cast_char_std_char_traits_char_std_allocator_char(jsoncpp, &apThis->k20);
	}
	apThis->u68 = apThis->u68 | 2;
	Json_StyledStreamWriter_writeValue(apThis, auiArg2);
	Json_StyledStreamWriter_writeCommentAfterValueOnSameLine(apThis, auiArg2);
	unsigned __int64 debris = std_operator_cast_std_char_traits_char_Debris(apThis->u18, str_empty_12);
	unsigned __int64 v0 = debris;
	apThis->u18 = 0;
}
}   // namespace ns_Json_StyledStreamWriter_write

// @f4 0x1414a29b0
namespace ns_Json_StyledWriter_write {
// src: PC_PDB_2019 0x1414a29b0
// src: jsoncpp 1.6.2 src/lib_json/json_writer.cpp (StyledWriter::write)

namespace Json {
class Value {
private:
  char opaque_[0x28];
};
class Writer {
public:
  virtual ~Writer();
};
class StyledWriter : public Writer {
public:
  std::string write(const Value& root);
private:
  void writeValue(const Value& value);
  void writeCommentBeforeValue(const Value& root);
  void writeCommentAfterValueOnSameLine(const Value& root);
  std::vector<std::string> childValues_;
  std::string document_;
  std::string indentString_;
  int rightMargin_;
  int indentSize_;
  bool addChildValues_;
};

std::string StyledWriter::write(const Value& root) {
  document_ = "";
  addChildValues_ = false;
  indentString_ = "";
  writeCommentBeforeValue(root);
  writeValue(root);
  writeCommentAfterValueOnSameLine(root);
  document_ += "\n";
  return document_;
}
}
}   // namespace ns_Json_StyledWriter_write
