// Functions of bnet/JsonSubString in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <vector>
#include <memory>
#include <stdarg.h>
#include <cstdarg>
#include <stdexcept>
#include <xutility>
#include <utility>
#include <intrin.h>
#include <atomic>
#include <cstdint>
#include <stddef.h>
#include <type_traits>
#include <algorithm>
#include <ctype.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <xmemory>

// @f4 0x14260a550
namespace ns_bnet_JsonSubString_str {
extern void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(void);

int64_t bnet_JsonSubString_str(uint64_t argument1,int64_t argument2)
{
  uint64_t *length = (uint64_t *)(argument2 + 8);
  *length = 0;
  int64_t result = argument2;
  *(uint8_t *)(argument2 + 0x10) = 0;
  bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char();
  return result;
}
}   // namespace ns_bnet_JsonSubString_str

// @f4 0x14260e980
namespace ns_bnet_JsonSubString_GetSpecialChar {
// src: Reasoned name, decodes the character following an escape marker.
unsigned char bnet_JsonSubString_GetSpecialChar(char escapedCharacter)
{
    unsigned char decodedCharacter = ' ';
    switch (escapedCharacter)
    {
    case '"':
        decodedCharacter = '"';
        break;
    case '\\':
        decodedCharacter = '\\';
        break;
    case '/':
        decodedCharacter = '/';
        break;
    case 'n':
        decodedCharacter = '\n';
        break;
    case 'r':
        decodedCharacter = '\r';
        break;
    case 't':
        decodedCharacter = '\t';
        break;
    }
    return decodedCharacter;
}
}   // namespace ns_bnet_JsonSubString_GetSpecialChar

// @f4 0x142624c00
namespace ns_bnet_JsonSubString_CopyTo_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char {
struct CharRange
{
    const char* data;
    size_t      length;
};

struct OutputBuffer;

size_t bnet_impl_StringUtil_UTF16toUTF8_2(const char* text, uint32_t length, OutputBuffer* output); // decodes "\uXXXX", returns chars used
char   bnet_JsonSubString_GetSpecialChar(unsigned char escaped);                                      // maps an escape letter to its char
void   bnet_impl_detail_FixedString_Append_BSModsManager_10(OutputBuffer* output, const char* text, size_t length);

inline void AppendChar(OutputBuffer* output, char character)
{
    bnet_impl_detail_FixedString_Append_BSModsManager_10(output, &character, 1);
}

// Copies the text to the output, resolving backslash escapes.
void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char(const CharRange* text, OutputBuffer* output)
{
    bool escaped = false;
    const char* current = text->data;
    const char* end = current + text->length;
    for (; current != end; ++current)
    {
        char character;
        if (escaped)
        {
            if (*current == 'u')
            {
                current += bnet_impl_StringUtil_UTF16toUTF8_2(current - 1, 6, output) - 2;
                escaped = false;
                continue;
            }
            escaped = false;
            character = bnet_JsonSubString_GetSpecialChar(*current);
        }
        else
        {
            character = *current;
            if (character == '\\')
            {
                escaped = true;
                continue;
            }
        }
        AppendChar(output, character);
    }
}
}   // namespace ns_bnet_JsonSubString_CopyTo_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char

// @f4 0x14262b5d0
namespace ns_bnet_JsonSubString_CopyTo_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char {
// bnet_JsonSubString_CopyTo_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char: copies a text into an output buffer, resolving backslash escapes: "\u" escapes (six characters with
// the backslash) are decoded by bnet_impl_StringUtil_UTF16toUTF8_3, any other escaped character is mapped by bnet_JsonSubString_GetSpecialChar. The text
// and the buffer are private stand-ins.

struct TextSpan
{
    const char* data;
    uint64_t length;
};

class TextBuffer;

uint64_t bnet_impl_StringUtil_UTF16toUTF8_3(const char* escape, uint64_t length, TextBuffer& output);
char bnet_JsonSubString_GetSpecialChar(char escaped);
void bnet_impl_detail_FixedString_Append_BSModsManager_2(TextBuffer& output, const char* text, uint64_t length);

void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char(const TextSpan& text, TextBuffer& output)
{
    bool escaped = false;
    const char* end = text.data + text.length;
    for (const char* p = text.data; p != end; ++p)
    {
        char c;
        if (escaped)
        {
            if (*p == 'u')
            {
                p += bnet_impl_StringUtil_UTF16toUTF8_3(p - 1, 6, output) - 2;
                escaped = false;
                continue;
            }
            escaped = false;
            c = bnet_JsonSubString_GetSpecialChar(*p);
        }
        else if (*p == '\\')
        {
            escaped = true;
            continue;
        }
        else
        {
            c = *p;
        }
        bnet_impl_detail_FixedString_Append_BSModsManager_2(output, &c, 1);
    }
}
}   // namespace ns_bnet_JsonSubString_CopyTo_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char

// @f4 0x14262bbb0
namespace ns_bnet_JsonSubString_str_2 {
// bnet-style fixed string: std::vector storage + length + inline buffer (neutral stand-in names,
// same shape as the matched work/0x14269a960)
struct bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char_dtor
{
    bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char_dtor() : m_length(0)
    {
        m_buffer[0] = 0;
        m_data.clear();
    }
    ~bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char_dtor();

    std::vector<char> m_data;
    size_t m_length;
    char m_buffer[1];
};

typedef bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char_dtor String;

class Object
{
public:
    String bnet_JsonSubString_str_2() const;
    void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char(String& out) const;
};

String Object::bnet_JsonSubString_str_2() const
{
    String result;
    bnet_JsonSubString_CopyTo_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char(result);
    return result;
}
}   // namespace ns_bnet_JsonSubString_str_2

// @f4 0x1426303a0
namespace ns_bnet_JsonSubString_Set {
struct Object
{
    void bnet_JsonSubString_Set(void* first, void* second);

    void* first; // 0x00
    void* second; // 0x08
};

// Sets both values.
void Object::bnet_JsonSubString_Set(void* first, void* second)
{
    this->first = first;
    this->second = second;
}
}   // namespace ns_bnet_JsonSubString_Set

// @f4 0x142630f30
namespace ns_bnet_JsonSubString_CopyTo_bnet_impl_FixedString_32_1_1_bnet_impl_StdAllocator_char {
// A borrowed run of characters.
struct EscapedStringView {
    const char* data;
    size_t length;
};

size_t bnet_impl_StringUtil_UTF16toUTF8_4(const char* sequence, size_t length, void* out);
char bnet_JsonSubString_GetSpecialChar(char escape);
void bnet_impl_detail_FixedString_Append_BSBNetAccountManager_2(void* out, const char* chars, size_t count);

// src: reasoned name (copies text into out, resolving backslash escapes; \u sequences decode as six characters)
void UnescapeString(const EscapedStringView* text, void* out)
{
    const char* cur = text->data;
    const char* end = cur + text->length;
    bool escaped = false;
    for (; cur != end; ++cur) {
        char ch;
        if (escaped) {
            if (*cur == 'u') {
                size_t consumed = bnet_impl_StringUtil_UTF16toUTF8_4(cur - 1, 6, out);
                cur += consumed - 2;
                escaped = false;
                continue;
            }
            escaped = false;
            ch = bnet_JsonSubString_GetSpecialChar(*cur);
        } else {
            if (*cur == '\\') {
                escaped = true;
                continue;
            }
            ch = *cur;
        }
        bnet_impl_detail_FixedString_Append_BSBNetAccountManager_2(out, &ch, 1);
    }
}
}   // namespace ns_bnet_JsonSubString_CopyTo_bnet_impl_FixedString_32_1_1_bnet_impl_StdAllocator_char

// @f4 0x142634be0
namespace ns_bnet_JsonSubString_str_3 {
// A bnet string value (bnet::_impl::_detail::FixedString storage), built from a pointer and a length and returned by value.
struct Buffer
{
    void* first;
    void* last;
    void* end;
    Buffer() : first(0), last(0), end(0) {}
    ~Buffer();
};

struct String
{
    Buffer buffer;
    void* extra;
    char flags;
    String(const char* text, unsigned __int64 length) : extra(0), flags(0)
    {
        buffer.last = buffer.first;
        bnet_impl_detail_FixedString_Append_BSModsManager_12(text, length);
    }
    void bnet_impl_detail_FixedString_Append_BSModsManager_12(const char* text, unsigned __int64 length); // FixedString::Append
};

struct View
{
    const char* text;
    unsigned __int64 length;
    String bnet_JsonSubString_str_3() const;
};

String View::bnet_JsonSubString_str_3() const
{
    return String(text, length);
}
}   // namespace ns_bnet_JsonSubString_str_3

// @f4 0x142634ca0
namespace ns_bnet_JsonSubString_CopyTo_bnet_impl_FixedString_128_1_1_bnet_impl_StdAllocator_char {
struct TextSpan {
    char* data;
    size_t size;
};

char bnet_JsonSubString_GetSpecialChar(char value);
void bnet_impl_detail_FixedString_Append_BSModsManager_12(void* output, const char* bytes, unsigned int count);
size_t bnet_impl_StringUtil_UTF16toUTF8_5(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_128_1_1_bnet_impl_StdAllocator_char(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + bnet_impl_StringUtil_UTF16toUTF8_5(current - 1, 6, output);
                escaped = false;
                continue;
            }
            escaped = false;
            value = bnet_JsonSubString_GetSpecialChar(*current);
        } else {
            if (*current == '\\') {
                escaped = true;
                continue;
            }
            value = *current;
        }
        bnet_impl_detail_FixedString_Append_BSModsManager_12(output, &value, 1);
    }
}
}   // namespace ns_bnet_JsonSubString_CopyTo_bnet_impl_FixedString_128_1_1_bnet_impl_StdAllocator_char

// @f4 0x142635630
namespace ns_bnet_JsonSubString_str_4 {
// bnet-style fixed string: std::vector storage + length + inline buffer (neutral stand-in names,
// same shape as the matched work/0x14269a960)
struct bnet_impl_FixedString_128_1_1_bnet_impl_StdAllocator_char_dtor
{
    bnet_impl_FixedString_128_1_1_bnet_impl_StdAllocator_char_dtor() : m_length(0)
    {
        m_buffer[0] = 0;
        m_data.clear();
    }
    ~bnet_impl_FixedString_128_1_1_bnet_impl_StdAllocator_char_dtor();

    std::vector<char> m_data;
    size_t m_length;
    char m_buffer[1];
};

typedef bnet_impl_FixedString_128_1_1_bnet_impl_StdAllocator_char_dtor String;

class Object
{
public:
    String bnet_JsonSubString_str_4() const;
    void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_128_1_1_bnet_impl_StdAllocator_char(String& out) const;
};

String Object::bnet_JsonSubString_str_4() const
{
    String result;
    bnet_JsonSubString_CopyTo_bnet_impl_FixedString_128_1_1_bnet_impl_StdAllocator_char(result);
    return result;
}
}   // namespace ns_bnet_JsonSubString_str_4

// @f4 0x14264fa50
namespace ns_bnet_JsonSubString_CopyTo_bnet_impl_FixedString_1024_1_1_bnet_impl_StdAllocator_char {
struct TextSpan {
    char* data;
    size_t size;
};

char bnet_JsonSubString_GetSpecialChar(char value);
void bnet_impl_detail_FixedString_Append_BSBNetAccountManager_4(void* output, const char* bytes, unsigned int count);
size_t bnet_impl_StringUtil_UTF16toUTF8_6(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_1024_1_1_bnet_impl_StdAllocator_char(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + bnet_impl_StringUtil_UTF16toUTF8_6(current - 1, 6, output);
                escaped = false;
                continue;
            }
            escaped = false;
            value = bnet_JsonSubString_GetSpecialChar(*current);
        } else {
            if (*current == '\\') {
                escaped = true;
                continue;
            }
            value = *current;
        }
        bnet_impl_detail_FixedString_Append_BSBNetAccountManager_4(output, &value, 1);
    }
}
}   // namespace ns_bnet_JsonSubString_CopyTo_bnet_impl_FixedString_1024_1_1_bnet_impl_StdAllocator_char

// @f4 0x14264fb00
namespace ns_bnet_JsonSubString_CopyTo_bnet_impl_FixedString_1100_1_1_bnet_impl_StdAllocator_char {
struct TextSpan {
    char* data;
    size_t size;
};

char bnet_JsonSubString_GetSpecialChar(char value);
void bnet_impl_detail_FixedString_Append_46(void* output, const char* bytes, unsigned int count);
size_t bnet_impl_StringUtil_UTF16toUTF8_7(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_1100_1_1_bnet_impl_StdAllocator_char(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + bnet_impl_StringUtil_UTF16toUTF8_7(current - 1, 6, output);
                escaped = false;
                continue;
            }
            escaped = false;
            value = bnet_JsonSubString_GetSpecialChar(*current);
        } else {
            if (*current == '\\') {
                escaped = true;
                continue;
            }
            value = *current;
        }
        bnet_impl_detail_FixedString_Append_46(output, &value, 1);
    }
}
}   // namespace ns_bnet_JsonSubString_CopyTo_bnet_impl_FixedString_1100_1_1_bnet_impl_StdAllocator_char

// @f4 0x1426500f0
namespace ns_bnet_JsonSubString_str_5 {
// The pointers of a string's storage.
struct TextStorage
{
    char* first;
    char* last;
    char* limit;
    TextStorage() : first(0), last(0), limit(0) {}
};

// bnet::_impl::FixedString<1024, 1, 1, StdAllocator<char>>, named after its destructor.
class bnet_impl_FixedString_1024_1_1_bnet_impl_StdAllocator_char_dtor
{
public:
    bnet_impl_FixedString_1024_1_1_bnet_impl_StdAllocator_char_dtor() : length(0)
    {
        local[0] = 0;
        storage.last = storage.first;
    }
    ~bnet_impl_FixedString_1024_1_1_bnet_impl_StdAllocator_char_dtor();

    TextStorage storage;
    uint64_t length;
    char local[1024];
};
typedef bnet_impl_FixedString_1024_1_1_bnet_impl_StdAllocator_char_dtor FixedString1024;

namespace bnet
{
class JsonSubString
{
public:
    void CopyTo(FixedString1024& out) const;

    template <class String>
    String str() const;
};
}

// src: PDB 1.10.155 0x1426500f0
template <>
FixedString1024 bnet::JsonSubString::str<FixedString1024>() const
{
    FixedString1024 result;
    CopyTo(result);
    return result;
}
}   // namespace ns_bnet_JsonSubString_str_5

// @f4 0x142650140
namespace ns_bnet_JsonSubString_str_6 {
// The pointers of a string's storage.
struct TextStorage
{
    char* first;
    char* last;
    char* limit;
    TextStorage() : first(0), last(0), limit(0) {}
};

// bnet::_impl::FixedString<1100, 1, 1, StdAllocator<char>>, named after its destructor.
class bnet_impl_FixedString_1100_1_1_bnet_impl_StdAllocator_char_dtor
{
public:
    bnet_impl_FixedString_1100_1_1_bnet_impl_StdAllocator_char_dtor() : length(0)
    {
        local[0] = 0;
        storage.last = storage.first;
    }
    ~bnet_impl_FixedString_1100_1_1_bnet_impl_StdAllocator_char_dtor();

    TextStorage storage;
    uint64_t length;
    char local[1100];
};
typedef bnet_impl_FixedString_1100_1_1_bnet_impl_StdAllocator_char_dtor FixedString1100;

namespace bnet
{
class JsonSubString
{
public:
    void CopyTo(FixedString1100& out) const;

    template <class String>
    String str() const;
};
}

// src: PDB 1.10.155 0x142650140
template <>
FixedString1100 bnet::JsonSubString::str<FixedString1100>() const
{
    FixedString1100 result;
    CopyTo(result);
    return result;
}
}   // namespace ns_bnet_JsonSubString_str_6

// @f4 0x14265d760
namespace ns_bnet_JsonSubString_length {
// Answers the block's secondary link.
void* bnet_JsonSubString_length(void** block)
{
    return block[1];
}
}   // namespace ns_bnet_JsonSubString_length

// @f4 0x14265d770
namespace ns_bnet_JsonSubString_size {
// Answers the block's secondary link.
void* bnet_JsonSubString_size(void** block)
{
    return block[1];
}
}   // namespace ns_bnet_JsonSubString_size

// @f4 0x1426629d0
namespace ns_bnet_JsonSubString_CopyTo_bnet_impl_FixedString_40_1_1_bnet_impl_StdAllocator_char {
struct TextSpan {
    char* data;
    size_t size;
};

char bnet_JsonSubString_GetSpecialChar(char value);
void bnet_impl_detail_FixedString_Append_3(void* output, const char* bytes, unsigned int count);
size_t bnet_impl_StringUtil_UTF16toUTF8_8(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_40_1_1_bnet_impl_StdAllocator_char(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + bnet_impl_StringUtil_UTF16toUTF8_8(current - 1, 6, output);
                escaped = false;
                continue;
            }
            escaped = false;
            value = bnet_JsonSubString_GetSpecialChar(*current);
        } else {
            if (*current == '\\') {
                escaped = true;
                continue;
            }
            value = *current;
        }
        bnet_impl_detail_FixedString_Append_3(output, &value, 1);
    }
}
}   // namespace ns_bnet_JsonSubString_CopyTo_bnet_impl_FixedString_40_1_1_bnet_impl_StdAllocator_char

// @f4 0x142662a80
namespace ns_bnet_JsonSubString_CopyTo_bnet_impl_FixedString_64_1_0_bnet_impl_StdAllocator_char {
struct TextSpan {
    char* data;
    size_t size;
};

char bnet_JsonSubString_GetSpecialChar(char value);
void bnet_impl_detail_FixedString_Append_48(void* output, const char* bytes, unsigned int count);
size_t bnet_impl_StringUtil_UTF16toUTF8_9(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_64_1_0_bnet_impl_StdAllocator_char(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + bnet_impl_StringUtil_UTF16toUTF8_9(current - 1, 6, output);
                escaped = false;
                continue;
            }
            escaped = false;
            value = bnet_JsonSubString_GetSpecialChar(*current);
        } else {
            if (*current == '\\') {
                escaped = true;
                continue;
            }
            value = *current;
        }
        bnet_impl_detail_FixedString_Append_48(output, &value, 1);
    }
}
}   // namespace ns_bnet_JsonSubString_CopyTo_bnet_impl_FixedString_64_1_0_bnet_impl_StdAllocator_char

// @f4 0x142667550
namespace ns_bnet_JsonSubString_CopyTo_bnet_impl_FixedString_2000_1_1_bnet_impl_StdAllocator_char {
struct TextSpan {
    char* data;
    size_t size;
};

char bnet_JsonSubString_GetSpecialChar(char value);
void bnet_impl_detail_FixedString_Append_15(void* output, const char* bytes, unsigned int count);
size_t bnet_impl_StringUtil_UTF16toUTF8_10(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_2000_1_1_bnet_impl_StdAllocator_char(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + bnet_impl_StringUtil_UTF16toUTF8_10(current - 1, 6, output);
                escaped = false;
                continue;
            }
            escaped = false;
            value = bnet_JsonSubString_GetSpecialChar(*current);
        } else {
            if (*current == '\\') {
                escaped = true;
                continue;
            }
            value = *current;
        }
        bnet_impl_detail_FixedString_Append_15(output, &value, 1);
    }
}
}   // namespace ns_bnet_JsonSubString_CopyTo_bnet_impl_FixedString_2000_1_1_bnet_impl_StdAllocator_char

// @f4 0x142667920
namespace ns_bnet_JsonSubString_str_7 {
// The pointers of a string's storage.
struct TextStorage
{
    char* first;
    char* last;
    char* limit;
    TextStorage() : first(0), last(0), limit(0) {}
};

// bnet::_impl::FixedString<2000, 1, 1, StdAllocator<char>>, named after its destructor.
class bnet_impl_FixedString_2000_1_1_bnet_impl_StdAllocator_char_dtor
{
public:
    bnet_impl_FixedString_2000_1_1_bnet_impl_StdAllocator_char_dtor() : length(0)
    {
        local[0] = 0;
        storage.last = storage.first;
    }
    ~bnet_impl_FixedString_2000_1_1_bnet_impl_StdAllocator_char_dtor();

    TextStorage storage;
    uint64_t length;
    char local[2000];
};
typedef bnet_impl_FixedString_2000_1_1_bnet_impl_StdAllocator_char_dtor FixedString2000;

namespace bnet
{
class JsonSubString
{
public:
    void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_2000_1_1_bnet_impl_StdAllocator_char(FixedString2000& out) const;

    template <class String>
    String str() const;
};
}

// src: PDB 1.10.155 0x142667920
template <>
FixedString2000 bnet::JsonSubString::str<FixedString2000>() const
{
    FixedString2000 result;
    bnet_JsonSubString_CopyTo_bnet_impl_FixedString_2000_1_1_bnet_impl_StdAllocator_char(result);
    return result;
}
}   // namespace ns_bnet_JsonSubString_str_7

// @f4 0x142699720
namespace ns_bnet_JsonSubString_CopyTo_bnet_impl_FixedString_96_1_1_bnet_impl_StdAllocator_char {
struct TextSpan {
    char* data;
    size_t size;
};

char bnet_JsonSubString_GetSpecialChar(char value);
void bnet_impl_detail_FixedString_Append_BSBNetAccountManager_6(void* output, const char* bytes, unsigned int count);
size_t bnet_impl_StringUtil_UTF16toUTF8_11(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_96_1_1_bnet_impl_StdAllocator_char(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + bnet_impl_StringUtil_UTF16toUTF8_11(current - 1, 6, output);
                escaped = false;
                continue;
            }
            escaped = false;
            value = bnet_JsonSubString_GetSpecialChar(*current);
        } else {
            if (*current == '\\') {
                escaped = true;
                continue;
            }
            value = *current;
        }
        bnet_impl_detail_FixedString_Append_BSBNetAccountManager_6(output, &value, 1);
    }
}
}   // namespace ns_bnet_JsonSubString_CopyTo_bnet_impl_FixedString_96_1_1_bnet_impl_StdAllocator_char

// @f4 0x1426a0e60
namespace ns_bnet_JsonSubString_CopyTo_bnet_impl_FixedString_256_1_1_bnet_impl_StdAllocator_char {
struct TextSpan {
    char* data;
    size_t size;
};

char bnet_JsonSubString_GetSpecialChar(char value);
void bnet_impl_detail_FixedString_Append_BSModsManager_4(void* output, const char* bytes, unsigned int count);
size_t bnet_impl_StringUtil_UTF16toUTF8_12(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_256_1_1_bnet_impl_StdAllocator_char(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + bnet_impl_StringUtil_UTF16toUTF8_12(current - 1, 6, output);
                escaped = false;
                continue;
            }
            escaped = false;
            value = bnet_JsonSubString_GetSpecialChar(*current);
        } else {
            if (*current == '\\') {
                escaped = true;
                continue;
            }
            value = *current;
        }
        bnet_impl_detail_FixedString_Append_BSModsManager_4(output, &value, 1);
    }
}
}   // namespace ns_bnet_JsonSubString_CopyTo_bnet_impl_FixedString_256_1_1_bnet_impl_StdAllocator_char

// @f4 0x1426a0f10
namespace ns_bnet_JsonSubString_CopyTo_bnet_impl_FixedString_20_1_1_bnet_impl_StdAllocator_char {
struct TextSpan {
    char* data;
    size_t size;
};

char bnet_JsonSubString_GetSpecialChar(char value);
void bnet_impl_detail_FixedString_Append_76(void* output, const char* bytes, unsigned int count);
size_t bnet_impl_StringUtil_UTF16toUTF8_13(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_20_1_1_bnet_impl_StdAllocator_char(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + bnet_impl_StringUtil_UTF16toUTF8_13(current - 1, 6, output);
                escaped = false;
                continue;
            }
            escaped = false;
            value = bnet_JsonSubString_GetSpecialChar(*current);
        } else {
            if (*current == '\\') {
                escaped = true;
                continue;
            }
            value = *current;
        }
        bnet_impl_detail_FixedString_Append_76(output, &value, 1);
    }
}
}   // namespace ns_bnet_JsonSubString_CopyTo_bnet_impl_FixedString_20_1_1_bnet_impl_StdAllocator_char

// @f4 0x1426a0fc0
namespace ns_bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_1_0_bnet_impl_StdAllocator_char {
struct TextSpan {
    char* data;
    size_t size;
};

char bnet_JsonSubString_GetSpecialChar(char value);
void bnet_impl_detail_FixedString_Append_BSModsManager_6(void* output, const char* bytes, unsigned int count);
size_t bnet_impl_StringUtil_UTF16toUTF8_14(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_1_0_bnet_impl_StdAllocator_char(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + bnet_impl_StringUtil_UTF16toUTF8_14(current - 1, 6, output);
                escaped = false;
                continue;
            }
            escaped = false;
            value = bnet_JsonSubString_GetSpecialChar(*current);
        } else {
            if (*current == '\\') {
                escaped = true;
                continue;
            }
            value = *current;
        }
        bnet_impl_detail_FixedString_Append_BSModsManager_6(output, &value, 1);
    }
}
}   // namespace ns_bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_1_0_bnet_impl_StdAllocator_char

// @f4 0x1426a1070
namespace ns_bnet_JsonSubString_CopyTo_bnet_impl_FixedString_33_1_1_bnet_impl_StdAllocator_char {
struct TextSpan {
    char* data;
    size_t size;
};

char bnet_JsonSubString_GetSpecialChar(char value);
void bnet_impl_detail_FixedString_Append_39(void* output, const char* bytes, unsigned int count);
size_t bnet_impl_StringUtil_UTF16toUTF8_15(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_33_1_1_bnet_impl_StdAllocator_char(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + bnet_impl_StringUtil_UTF16toUTF8_15(current - 1, 6, output);
                escaped = false;
                continue;
            }
            escaped = false;
            value = bnet_JsonSubString_GetSpecialChar(*current);
        } else {
            if (*current == '\\') {
                escaped = true;
                continue;
            }
            value = *current;
        }
        bnet_impl_detail_FixedString_Append_39(output, &value, 1);
    }
}
}   // namespace ns_bnet_JsonSubString_CopyTo_bnet_impl_FixedString_33_1_1_bnet_impl_StdAllocator_char

// @f4 0x1426a1120
namespace ns_bnet_JsonSubString_CopyTo_bnet_impl_FixedString_50_1_1_bnet_impl_StdAllocator_char {
struct TextSpan {
    char* data;
    size_t size;
};

char bnet_JsonSubString_GetSpecialChar(char value);
void bnet_impl_detail_FixedString_Append_BSModsManager_8(void* output, const char* bytes, unsigned int count);
size_t bnet_impl_StringUtil_UTF16toUTF8_16(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_50_1_1_bnet_impl_StdAllocator_char(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + bnet_impl_StringUtil_UTF16toUTF8_16(current - 1, 6, output);
                escaped = false;
                continue;
            }
            escaped = false;
            value = bnet_JsonSubString_GetSpecialChar(*current);
        } else {
            if (*current == '\\') {
                escaped = true;
                continue;
            }
            value = *current;
        }
        bnet_impl_detail_FixedString_Append_BSModsManager_8(output, &value, 1);
    }
}
}   // namespace ns_bnet_JsonSubString_CopyTo_bnet_impl_FixedString_50_1_1_bnet_impl_StdAllocator_char

// @f4 0x1426a11d0
namespace ns_bnet_JsonSubString_CopyTo_bnet_impl_FixedString_65_1_1_bnet_impl_StdAllocator_char {
struct TextSpan {
    char* data;
    size_t size;
};

char bnet_JsonSubString_GetSpecialChar(char value);
void bnet_impl_detail_FixedString_Append_13(void* output, const char* bytes, unsigned int count);
size_t bnet_impl_StringUtil_UTF16toUTF8_17(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_65_1_1_bnet_impl_StdAllocator_char(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + bnet_impl_StringUtil_UTF16toUTF8_17(current - 1, 6, output);
                escaped = false;
                continue;
            }
            escaped = false;
            value = bnet_JsonSubString_GetSpecialChar(*current);
        } else {
            if (*current == '\\') {
                escaped = true;
                continue;
            }
            value = *current;
        }
        bnet_impl_detail_FixedString_Append_13(output, &value, 1);
    }
}
}   // namespace ns_bnet_JsonSubString_CopyTo_bnet_impl_FixedString_65_1_1_bnet_impl_StdAllocator_char

// @f4 0x1426a1280
namespace ns_bnet_JsonSubString_CopyTo_bnet_impl_FixedString_14_1_1_bnet_impl_StdAllocator_char {
struct TextSpan {
    char* data;
    size_t size;
};

char bnet_JsonSubString_GetSpecialChar(char value);
void bnet_impl_detail_FixedString_Append_78(void* output, const char* bytes, unsigned int count);
size_t bnet_impl_StringUtil_UTF16toUTF8_18(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_14_1_1_bnet_impl_StdAllocator_char(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + bnet_impl_StringUtil_UTF16toUTF8_18(current - 1, 6, output);
                escaped = false;
                continue;
            }
            escaped = false;
            value = bnet_JsonSubString_GetSpecialChar(*current);
        } else {
            if (*current == '\\') {
                escaped = true;
                continue;
            }
            value = *current;
        }
        bnet_impl_detail_FixedString_Append_78(output, &value, 1);
    }
}
}   // namespace ns_bnet_JsonSubString_CopyTo_bnet_impl_FixedString_14_1_1_bnet_impl_StdAllocator_char

// @f4 0x1426a8430
namespace ns_bnet_JsonSubString_str_8 {
// The pointers of a string's storage.
struct TextStorage
{
    char* first;
    char* last;
    char* limit;
    TextStorage() : first(0), last(0), limit(0) {}
};

// bnet::_impl::FixedString<64, 1, 1, StdAllocator<char>>, named after its destructor.
class bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_dtor
{
public:
    bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_dtor() : length(0)
    {
        local[0] = 0;
        storage.last = storage.first;
    }
    ~bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_dtor();

    TextStorage storage;
    uint64_t length;
    char local[64];
};
typedef bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_dtor FixedString64;

namespace bnet
{
class JsonSubString
{
public:
    void CopyTo(FixedString64& out) const;

    template <class String>
    String str() const;
};
}

// src: PDB 1.10.155 0x1426a8430
template <>
FixedString64 bnet::JsonSubString::str<FixedString64>() const
{
    FixedString64 result;
    CopyTo(result);
    return result;
}
}   // namespace ns_bnet_JsonSubString_str_8

// @f4 0x1426a97b0
namespace ns_bnet_JsonSubString_ctor {
extern "C" {
    void* bnet_impl_StringUtil_CodePointLength_char(void* param);
}

struct TargetObject {
    void* member_0;
    void* member_8;
};

TargetObject* bnet_JsonSubString_ctor(TargetObject* self, void* value) {
    self->member_0 = value;
    self->member_8 = bnet_impl_StringUtil_CodePointLength_char(value);
    return self;
}
}   // namespace ns_bnet_JsonSubString_ctor

// @f4 0x1426abc10
namespace ns_bnet_JsonSubString_operator_eq_bnet_JsonSubString {
int bnet_impl_StringUtil_Compare_char_char_u_int64(const void* a, const void* b, size_t n);

struct Span {
    const void* data;
    size_t count;
    size_t size() const { return count; }
};

bool bnet_JsonSubString_operator_eq_bnet_JsonSubString(const Span* a, const Span* b)
{
    if (a->size() == b->size()) {
        if (bnet_impl_StringUtil_Compare_char_char_u_int64(a->data, b->data, std::min(a->size(), b->size())) == 0)
            return true;
    }
    return false;
}
}   // namespace ns_bnet_JsonSubString_operator_eq_bnet_JsonSubString

// @f4 0x1426b09c0
namespace ns_bnet_JsonSubString_GetSmallestSize {
// src: reasoned name
struct Range {
    void* unknown000;
    uint64_t size;
};

template <class T> inline const T& Smaller(const T& left, const T& right)
{
    return right < left ? right : left;
}

// The smaller of the two sizes.
uint64_t bnet_JsonSubString_GetSmallestSize(const Range* first, const Range* second)
{
    uint64_t b = second->size; uint64_t a = first->size; return Smaller(a, b);
}

}   // namespace ns_bnet_JsonSubString_GetSmallestSize

// @f4 0x1426b2650
namespace ns_bnet_JsonSubString_begin {
struct Object
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t bnet_JsonSubString_begin(const Object* object)
{
    return object->value;
}
}   // namespace ns_bnet_JsonSubString_begin

// @f4 0x1426c5240
namespace ns_bnet_JsonSubString_str_9 {
// The pointers of a string's storage.
struct TextStorage
{
    char* first;
    char* last;
    char* limit;
    TextStorage() : first(0), last(0), limit(0) {}
};

// bnet::_impl::FixedString<32, 1, 1, StdAllocator<char>>, named after its destructor.
class bnet_impl_FixedString_32_1_1_bnet_impl_StdAllocator_char_dtor
{
public:
    bnet_impl_FixedString_32_1_1_bnet_impl_StdAllocator_char_dtor() : length(0)
    {
        local[0] = 0;
        storage.last = storage.first;
    }
    ~bnet_impl_FixedString_32_1_1_bnet_impl_StdAllocator_char_dtor();

    TextStorage storage;
    uint64_t length;
    char local[32];
};
typedef bnet_impl_FixedString_32_1_1_bnet_impl_StdAllocator_char_dtor FixedString32;

namespace bnet
{
class JsonSubString
{
public:
    void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_32_1_1_bnet_impl_StdAllocator_char(FixedString32& out) const;

    template <class String>
    String str() const;
};
}

// src: PDB 1.10.155 0x1426c5240
template <>
FixedString32 bnet::JsonSubString::str<FixedString32>() const
{
    FixedString32 result;
    bnet_JsonSubString_CopyTo_bnet_impl_FixedString_32_1_1_bnet_impl_StdAllocator_char(result);
    return result;
}
}   // namespace ns_bnet_JsonSubString_str_9

// @f4 0x1426c5290
namespace ns_bnet_JsonSubString_str_10 {
// The pointers of a string's storage.
struct TextStorage
{
    char* first;
    char* last;
    char* limit;
    TextStorage() : first(0), last(0), limit(0) {}
};

// bnet::_impl::FixedString<40, 1, 1, StdAllocator<char>>, named after its destructor.
class bnet_impl_FixedString_40_1_1_bnet_impl_StdAllocator_char_dtor
{
public:
    bnet_impl_FixedString_40_1_1_bnet_impl_StdAllocator_char_dtor() : length(0)
    {
        local[0] = 0;
        storage.last = storage.first;
    }
    ~bnet_impl_FixedString_40_1_1_bnet_impl_StdAllocator_char_dtor();

    TextStorage storage;
    uint64_t length;
    char local[40];
};
typedef bnet_impl_FixedString_40_1_1_bnet_impl_StdAllocator_char_dtor FixedString40;

namespace bnet
{
class JsonSubString
{
public:
    void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_40_1_1_bnet_impl_StdAllocator_char(FixedString40& out) const;

    template <class String>
    String str() const;
};
}

// src: PDB 1.10.155 0x1426c5290
template <>
FixedString40 bnet::JsonSubString::str<FixedString40>() const
{
    FixedString40 result;
    bnet_JsonSubString_CopyTo_bnet_impl_FixedString_40_1_1_bnet_impl_StdAllocator_char(result);
    return result;
}
}   // namespace ns_bnet_JsonSubString_str_10

// @f4 0x1426c9530
namespace ns_bnet_JsonSubString_CopyTo_bnet_impl_FixedString_256_0_1_bnet_impl_StdAllocator_char {
// src: string in the executable ("Source is bigger than available space on buffer")

struct SourceText
{
    const char* text;
    uint64_t length;
};

struct OutputBuffer
{
    uint64_t unk00;
    uint64_t length;
    char data[256];
};

namespace bnet
{
enum LoggerSeverity
{
    LOG_SEV_NONE = 0,
    LOG_SEV_ERROR = 4
};

class BdkMemoryLogT;

class Logger
{
public:
    template <class T>
    static void Log(LoggerSeverity severity, const char* format, ...);
};
}

extern uint64_t bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern "C" char string_2710[];

extern "C" uint64_t bnet_impl_StringUtil_UTF16toUTF8_19(const char* text, int count, OutputBuffer* output);
extern "C" uint8_t bnet_JsonSubString_GetSpecialChar(uint8_t ch);

void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_256_0_1_bnet_impl_StdAllocator_char(const SourceText* source, OutputBuffer* output)
{
    const char* current = source->text;
    const char* end = source->text + source->length;
    bool escaped = false;

    for (; current != end; ++current)
    {
        uint8_t ch;

        if (escaped)
        {
            ch = *current;
            if (ch == 'u')
            {
                uint64_t consumed = bnet_impl_StringUtil_UTF16toUTF8_19(current - 1, 6, output);
                current -= 2;
                current += consumed;
                escaped = false;
                continue;
            }
            escaped = false;
            ch = bnet_JsonSubString_GetSpecialChar(ch);
        }
        else
        {
            if (*current == '\\')
            {
                escaped = true;
                continue;
            }
            ch = *current;
        }

        uint64_t one = 1;

        if (output->length + 1 > 255)
        {
            if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0)
                bnet::Logger::Log<bnet::BdkMemoryLogT>(bnet::LOG_SEV_ERROR, string_2710,
                    "Source is bigger than available space on buffer");
        }

        uint64_t available = 255 - output->length;
        uint64_t& count = (available > 1) ? one : available;
        memcpy(output->data + output->length, &ch, count);
        output->length += count;
        output->data[output->length] = 0;
    }
}
}   // namespace ns_bnet_JsonSubString_CopyTo_bnet_impl_FixedString_256_0_1_bnet_impl_StdAllocator_char

// @f4 0x1426c9660
namespace ns_bnet_JsonSubString_CopyTo_bnet_impl_FixedString_50_1_0_bnet_impl_StdAllocator_char {
struct TextSpan {
    char* data;
    size_t size;
};

char bnet_JsonSubString_GetSpecialChar(char value);
void bnet_impl_detail_FixedString_Append_53(void* output, const char* bytes, unsigned int count);
size_t bnet_impl_StringUtil_UTF16toUTF8_20(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_50_1_0_bnet_impl_StdAllocator_char(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + bnet_impl_StringUtil_UTF16toUTF8_20(current - 1, 6, output);
                escaped = false;
                continue;
            }
            escaped = false;
            value = bnet_JsonSubString_GetSpecialChar(*current);
        } else {
            if (*current == '\\') {
                escaped = true;
                continue;
            }
            value = *current;
        }
        bnet_impl_detail_FixedString_Append_53(output, &value, 1);
    }
}
}   // namespace ns_bnet_JsonSubString_CopyTo_bnet_impl_FixedString_50_1_0_bnet_impl_StdAllocator_char

// @f4 0x1426c9710
namespace ns_bnet_JsonSubString_CopyTo_bnet_impl_FixedString_80_1_1_bnet_impl_StdAllocator_char {
struct TextSpan {
    char* data;
    size_t size;
};

char bnet_JsonSubString_GetSpecialChar(char value);
void bnet_impl_detail_FixedString_Append_29(void* output, const char* bytes, unsigned int count);
size_t bnet_impl_StringUtil_UTF16toUTF8_21(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_80_1_1_bnet_impl_StdAllocator_char(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + bnet_impl_StringUtil_UTF16toUTF8_21(current - 1, 6, output);
                escaped = false;
                continue;
            }
            escaped = false;
            value = bnet_JsonSubString_GetSpecialChar(*current);
        } else {
            if (*current == '\\') {
                escaped = true;
                continue;
            }
            value = *current;
        }
        bnet_impl_detail_FixedString_Append_29(output, &value, 1);
    }
}
}   // namespace ns_bnet_JsonSubString_CopyTo_bnet_impl_FixedString_80_1_1_bnet_impl_StdAllocator_char

// @f4 0x1426c97c0
namespace ns_bnet_JsonSubString_CopyTo_bnet_impl_FixedString_200_1_1_bnet_impl_StdAllocator_char {
struct TextView
{
    const char* data;
    size_t length;
};

struct TextBuffer;

char bnet_JsonSubString_GetSpecialChar(char escape);
void bnet_impl_detail_FixedString_Append_52(TextBuffer* output, const char* text, size_t length);
ptrdiff_t bnet_impl_StringUtil_UTF16toUTF8_22(const char* text, size_t length, TextBuffer* output);

void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_200_1_1_bnet_impl_StdAllocator_char(const TextView& input, TextBuffer& output)
{
    const char* cursor = input.data;
    const char* end = cursor + input.length;
    bool escaping = false;
    for (; cursor != end; ++cursor)
    {
        char character;
        if (escaping)
        {
            character = *cursor;
            if (character == 'u')
            {
                cursor += bnet_impl_StringUtil_UTF16toUTF8_22(cursor - 1, 6, &output) - 2;
                escaping = false;
                continue;
            }
            escaping = false;
            character = bnet_JsonSubString_GetSpecialChar(character);
        }
        else
        {
            character = *cursor;
            if (character == '\\')
            {
                escaping = true;
                continue;
            }
        }
        const char appended = character;
        bnet_impl_detail_FixedString_Append_52(&output, &appended, 1);
    }
}
}   // namespace ns_bnet_JsonSubString_CopyTo_bnet_impl_FixedString_200_1_1_bnet_impl_StdAllocator_char

// @f4 0x1426ce450
namespace ns_bnet_JsonSubString_CopyTo_bnet_impl_FixedString_37_1_1_bnet_impl_StdAllocator_char {
struct TextSpan {
    char* data;
    size_t size;
};

char bnet_JsonSubString_GetSpecialChar(char value);
void bnet_impl_detail_FixedString_Append_91(void* output, const char* bytes, unsigned int count);
size_t bnet_impl_StringUtil_UTF16toUTF8_23(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_37_1_1_bnet_impl_StdAllocator_char(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + bnet_impl_StringUtil_UTF16toUTF8_23(current - 1, 6, output);
                escaped = false;
                continue;
            }
            escaped = false;
            value = bnet_JsonSubString_GetSpecialChar(*current);
        } else {
            if (*current == '\\') {
                escaped = true;
                continue;
            }
            value = *current;
        }
        bnet_impl_detail_FixedString_Append_91(output, &value, 1);
    }
}
}   // namespace ns_bnet_JsonSubString_CopyTo_bnet_impl_FixedString_37_1_1_bnet_impl_StdAllocator_char

// @f4 0x1426d0e70
namespace ns_bnet_JsonSubString_CopyTo_bnet_impl_FixedString_300_1_1_bnet_impl_StdAllocator_char {
struct TextSpan {
    char* data;
    size_t size;
};

char bnet_JsonSubString_GetSpecialChar(char value);
void bnet_impl_detail_FixedString_Append_67(void* output, const char* bytes, unsigned int count);
size_t bnet_impl_StringUtil_UTF16toUTF8_24(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_300_1_1_bnet_impl_StdAllocator_char(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + bnet_impl_StringUtil_UTF16toUTF8_24(current - 1, 6, output);
                escaped = false;
                continue;
            }
            escaped = false;
            value = bnet_JsonSubString_GetSpecialChar(*current);
        } else {
            if (*current == '\\') {
                escaped = true;
                continue;
            }
            value = *current;
        }
        bnet_impl_detail_FixedString_Append_67(output, &value, 1);
    }
}
}   // namespace ns_bnet_JsonSubString_CopyTo_bnet_impl_FixedString_300_1_1_bnet_impl_StdAllocator_char

// @f4 0x1426d39b0
namespace ns_bnet_JsonSubString_CopyTo_bnet_impl_FixedString_500_1_1_bnet_impl_StdAllocator_char {
struct TextSpan {
    char* data;
    size_t size;
};

char bnet_JsonSubString_GetSpecialChar(char value);
void bnet_impl_detail_FixedString_Append_38(void* output, const char* bytes, unsigned int count);
size_t bnet_impl_StringUtil_UTF16toUTF8_25(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_500_1_1_bnet_impl_StdAllocator_char(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + bnet_impl_StringUtil_UTF16toUTF8_25(current - 1, 6, output);
                escaped = false;
                continue;
            }
            escaped = false;
            value = bnet_JsonSubString_GetSpecialChar(*current);
        } else {
            if (*current == '\\') {
                escaped = true;
                continue;
            }
            value = *current;
        }
        bnet_impl_detail_FixedString_Append_38(output, &value, 1);
    }
}
}   // namespace ns_bnet_JsonSubString_CopyTo_bnet_impl_FixedString_500_1_1_bnet_impl_StdAllocator_char

// @f4 0x1426d6280
namespace ns_bnet_JsonSubString_operator_eq_char {
__int64 bnet_impl_StringUtil_CodePointLength_char(__int64);
int bnet_impl_StringUtil_Compare_char_char_u_int64(__int64, __int64, __int64, __int64);

unsigned char bnet_JsonSubString_operator_eq_char(__int64 a0, __int64 a1)
{
    __int64 selfPtr;
    __int64 textPtr;
    __int64 textCopy;
    __int64 value;
    __int64 fieldValue;
    __int64 firstPtr;
    __int64 firstValue;
    __int64 secondValue;
    __int64 secondPtr;
    __int64 textValue;
    __int64 chosenPtr;
    __int64 firstField;
    __int64 chosenValue;
    unsigned char returnTrue;
    unsigned char returnFalse;
    selfPtr = (__int64)((__int64)(a0));
    textPtr = (__int64)((__int64)(a1));
    textCopy = (__int64)((__int64)(a1));
    value = (__int64)bnet_impl_StringUtil_CodePointLength_char((__int64)(textPtr));
    fieldValue = (__int64)(*(__int64*)((char*)(selfPtr) + 8));
    if (fieldValue == value) {
        firstPtr = (__int64)((__int64)&firstValue);
        firstValue = (__int64)(value);
        secondValue = (__int64)(fieldValue);
        secondPtr = (__int64)((__int64)&secondValue);
        textValue = (__int64)(textCopy);
        chosenPtr = (__int64)(((unsigned __int64)(value) < (unsigned __int64)(fieldValue)) ? firstPtr : secondPtr);
        firstField = (__int64)(*(__int64*)((char*)(selfPtr)));
        chosenValue = (__int64)(*(__int64*)((char*)(chosenPtr)));
        value = (int)bnet_impl_StringUtil_Compare_char_char_u_int64((__int64)(firstField), (__int64)(textValue), (__int64)(chosenValue), (__int64)(fieldValue));
        if ((unsigned int)(value) == (unsigned int)0) {
            returnTrue = (unsigned char)((unsigned char)1);
            return (unsigned char)(returnTrue);
        }
    }
    returnFalse = (unsigned char)((unsigned char)0);
    return (unsigned char)(returnFalse);
}
}   // namespace ns_bnet_JsonSubString_operator_eq_char

// @f4 0x1426d7da0
namespace ns_bnet_JsonSubString_CopyTo_bnet_impl_FixedString_16_1_0_bnet_impl_StdAllocator_char {
struct TextSpan {
    char* data;
    size_t size;
};

char bnet_JsonSubString_GetSpecialChar(char value);
void bnet_impl_detail_FixedString_Append_28(void* output, const char* bytes, unsigned int count);
size_t bnet_impl_StringUtil_UTF16toUTF8_26(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_16_1_0_bnet_impl_StdAllocator_char(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + bnet_impl_StringUtil_UTF16toUTF8_26(current - 1, 6, output);
                escaped = false;
                continue;
            }
            escaped = false;
            value = bnet_JsonSubString_GetSpecialChar(*current);
        } else {
            if (*current == '\\') {
                escaped = true;
                continue;
            }
            value = *current;
        }
        bnet_impl_detail_FixedString_Append_28(output, &value, 1);
    }
}
}   // namespace ns_bnet_JsonSubString_CopyTo_bnet_impl_FixedString_16_1_0_bnet_impl_StdAllocator_char

// @f4 0x1426d7e50
namespace ns_bnet_JsonSubString_CopyTo_bnet_impl_FixedString_1000_1_0_bnet_impl_StdAllocator_char {
struct TextSpan {
    char* data;
    size_t size;
};

char bnet_JsonSubString_GetSpecialChar(char value);
void bnet_impl_detail_FixedString_Append_68(void* output, const char* bytes, unsigned int count);
size_t bnet_impl_StringUtil_UTF16toUTF8_27(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_1000_1_0_bnet_impl_StdAllocator_char(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + bnet_impl_StringUtil_UTF16toUTF8_27(current - 1, 6, output);
                escaped = false;
                continue;
            }
            escaped = false;
            value = bnet_JsonSubString_GetSpecialChar(*current);
        } else {
            if (*current == '\\') {
                escaped = true;
                continue;
            }
            value = *current;
        }
        bnet_impl_detail_FixedString_Append_68(output, &value, 1);
    }
}
}   // namespace ns_bnet_JsonSubString_CopyTo_bnet_impl_FixedString_1000_1_0_bnet_impl_StdAllocator_char

// @f4 0x1426dac90
namespace ns_bnet_JsonSubString_CopyTo_bnet_impl_FixedString_70_1_1_bnet_impl_StdAllocator_char {
struct TextSpan {
    char* data;
    size_t size;
};

char bnet_JsonSubString_GetSpecialChar(char value);
void bnet_impl_detail_FixedString_Append_77(void* output, const char* bytes, unsigned int count);
size_t bnet_impl_StringUtil_UTF16toUTF8_28(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_70_1_1_bnet_impl_StdAllocator_char(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + bnet_impl_StringUtil_UTF16toUTF8_28(current - 1, 6, output);
                escaped = false;
                continue;
            }
            escaped = false;
            value = bnet_JsonSubString_GetSpecialChar(*current);
        } else {
            if (*current == '\\') {
                escaped = true;
                continue;
            }
            value = *current;
        }
        bnet_impl_detail_FixedString_Append_77(output, &value, 1);
    }
}
}   // namespace ns_bnet_JsonSubString_CopyTo_bnet_impl_FixedString_70_1_1_bnet_impl_StdAllocator_char

// @f4 0x1426db0a0
namespace ns_bnet_JsonSubString_str_11 {
// The pointers of a string's storage.
struct TextStorage
{
    char* first;
    char* last;
    char* limit;
    TextStorage() : first(0), last(0), limit(0) {}
};

// bnet::_impl::FixedString<70, 1, 1, StdAllocator<char>>, named after its destructor.
class bnet_impl_FixedString_70_1_1_bnet_impl_StdAllocator_char_dtor
{
public:
    bnet_impl_FixedString_70_1_1_bnet_impl_StdAllocator_char_dtor() : length(0)
    {
        local[0] = 0;
        storage.last = storage.first;
    }
    ~bnet_impl_FixedString_70_1_1_bnet_impl_StdAllocator_char_dtor();

    TextStorage storage;
    uint64_t length;
    char local[70];
};
typedef bnet_impl_FixedString_70_1_1_bnet_impl_StdAllocator_char_dtor FixedString70;

namespace bnet
{
class JsonSubString
{
public:
    void CopyTo(FixedString70& out) const;

    template <class String>
    String str() const;
};
}

// src: PDB 1.10.155 0x1426db0a0
template <>
FixedString70 bnet::JsonSubString::str<FixedString70>() const
{
    FixedString70 result;
    CopyTo(result);
    return result;
}
}   // namespace ns_bnet_JsonSubString_str_11

// @f4 0x1426dbd40
namespace ns_bnet_JsonSubString_CopyTo_bnet_impl_FixedString_1800_1_1_bnet_impl_StdAllocator_char {
struct TextSpan {
    char* data;
    size_t size;
};

char bnet_JsonSubString_GetSpecialChar(char value);
void bnet_impl_detail_FixedString_Append_85(void* output, const char* bytes, unsigned int count);
size_t bnet_impl_StringUtil_UTF16toUTF8_29(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_1800_1_1_bnet_impl_StdAllocator_char(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + bnet_impl_StringUtil_UTF16toUTF8_29(current - 1, 6, output);
                escaped = false;
                continue;
            }
            escaped = false;
            value = bnet_JsonSubString_GetSpecialChar(*current);
        } else {
            if (*current == '\\') {
                escaped = true;
                continue;
            }
            value = *current;
        }
        bnet_impl_detail_FixedString_Append_85(output, &value, 1);
    }
}
}   // namespace ns_bnet_JsonSubString_CopyTo_bnet_impl_FixedString_1800_1_1_bnet_impl_StdAllocator_char

// @f4 0x1426dc160
namespace ns_bnet_JsonSubString_str_12 {
// The pointers of a string's storage.
struct TextStorage
{
    char* first;
    char* last;
    char* limit;
    TextStorage() : first(0), last(0), limit(0) {}
};

// bnet::_impl::FixedString<1800, 1, 1, StdAllocator<char>>, named after its destructor.
class bnet_impl_FixedString_1800_1_1_bnet_impl_StdAllocator_char_dtor
{
public:
    bnet_impl_FixedString_1800_1_1_bnet_impl_StdAllocator_char_dtor() : length(0)
    {
        local[0] = 0;
        storage.last = storage.first;
    }
    ~bnet_impl_FixedString_1800_1_1_bnet_impl_StdAllocator_char_dtor();

    TextStorage storage;
    uint64_t length;
    char local[1800];
};
typedef bnet_impl_FixedString_1800_1_1_bnet_impl_StdAllocator_char_dtor FixedString1800;

namespace bnet
{
class JsonSubString
{
public:
    void CopyTo(FixedString1800& out) const;

    template <class String>
    String str() const;
};
}

// src: PDB 1.10.155 0x1426dc160
template <>
FixedString1800 bnet::JsonSubString::str<FixedString1800>() const
{
    FixedString1800 result;
    CopyTo(result);
    return result;
}
}   // namespace ns_bnet_JsonSubString_str_12
