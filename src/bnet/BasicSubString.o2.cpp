// Functions of bnet/BasicSubString in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include <stdint.h>
#include <vector>
#include <assert.h>
#include <string.h>
#include <stddef.h>
#include <ctype.h>
#include <new>

// @f4 0x142643940
namespace ns_bnet_BasicSubString_char_ctor {
struct Holder
{
    void* first;        // 0x00
    void* second;       // 0x08
};

void* bnet_impl_StringUtil_CodePointLength_char(void* p);

Holder* bnet_BasicSubString_char_ctor(Holder* self, void* p)
{
    self->first = p;
    self->second = bnet_impl_StringUtil_CodePointLength_char(p);
    return self;
}
}   // namespace ns_bnet_BasicSubString_char_ctor

// @f4 0x1426ca010
namespace ns_bnet_BasicSubString_char_RTrim_lambda_0c139dae {
struct TrimmedString
{
    char* data;
    int64_t length;
};

TrimmedString* bnet_BasicSubString_char_RTrim_lambda_0c139dae(TrimmedString* str)
{
    int64_t index = str->length - 1;
    if (index >= 0)
    {
        do
        {
            char ch = str->data[index];
            if (!isspace((int)ch))
            {
                char shifted = (char)(ch - 0x5b);
                if ((shifted & 0xfd) != 0)
                    break;
            }
            --index;
        } while (index >= 0);
    }
    ++index;
    str->length = index;
    return str;
}
}   // namespace ns_bnet_BasicSubString_char_RTrim_lambda_0c139dae

// @f4 0x1426ca070
namespace ns_bnet_BasicSubString_char_RTrim_lambda_5e995de1 {
struct StringView
{
    const char* data;
    int64_t length;
};

StringView* bnet_BasicSubString_char_RTrim_lambda_5e995de1(StringView* text)
{
    int64_t index = text->length - 1;
    while (index >= 0)
    {
        char character = text->data[index];
        if (isspace(character) || character == '\\' || character == '"')
            --index;
        else
            break;
    }
    text->length = index + 1;
    return text;
}
}   // namespace ns_bnet_BasicSubString_char_RTrim_lambda_5e995de1

// @f4 0x1426ca0d0
namespace ns_bnet_BasicSubString_char_RTrim_lambda_7322c27f {
struct StringView
{
    const char* data;
    int64_t length;
};

StringView* bnet_BasicSubString_char_RTrim_lambda_7322c27f(StringView* text)
{
    int64_t index = text->length - 1;
    while (index >= 0)
    {
        char character = text->data[index];
        if (isspace(character) || character == '\\' || character == '"')
            --index;
        else
            break;
    }
    text->length = index + 1;
    return text;
}
}   // namespace ns_bnet_BasicSubString_char_RTrim_lambda_7322c27f

// @f4 0x1426ca130
namespace ns_bnet_BasicSubString_char_Trim_lambda_0c139dae {
// A string view the trim works on.  src: reasoned name
struct TextView {
    const char* data;  // +0x00
    size_t length;     // +0x08
};

// Trims whitespace and brackets from both ends of the view.  src: reasoned name
TextView* bnet_BasicSubString_char_Trim_lambda_0c139dae(TextView* self)
{
    while (self->length > 0)
    {
        char value = self->data[0];
        if (!isspace(value) && value != '[' && value != ']')
            break;

        ++self->data;
        --self->length;
    }

    intptr_t index = static_cast<intptr_t>(self->length) - 1;
    while (index >= 0)
    {
        char value = self->data[index];
        if (!isspace(value) && value != '[' && value != ']')
            break;

        --index;
    }

    self->length = static_cast<size_t>(index + 1);
    return self;
}
}   // namespace ns_bnet_BasicSubString_char_Trim_lambda_0c139dae

// @f4 0x1426ca1d0
namespace ns_bnet_BasicSubString_char_Trim_lambda_5e995de1 {
extern "C" void* imp_isspace;

struct Cls {
    const char* data;
    uint64_t size;
};

extern "C" Cls* bnet_BasicSubString_char_Trim_lambda_5e995de1(Cls* self)
{
    while (self->size > 0) {
        char c = *self->data;
        if ((reinterpret_cast<int(__cdecl*)(int)>(imp_isspace))(static_cast<int>(c)) == 0 && c != '\\' && c != '"') {
            break;
        }
        ++self->data;
        --self->size;
    }
    int64_t i = static_cast<int64_t>(self->size) - 1;
    if (i >= 0) {
        do {
            char c = self->data[i];
            if ((reinterpret_cast<int(__cdecl*)(int)>(imp_isspace))(static_cast<int>(c)) == 0 && c != '\\' && c != '"') {
                break;
            }
            --i;
        } while (i >= 0);
    }
    self->size = static_cast<uint64_t>(i + 1);
    return self;
}
}   // namespace ns_bnet_BasicSubString_char_Trim_lambda_5e995de1

// @f4 0x1426ca270
namespace ns_bnet_BasicSubString_char_Trim_lambda_7322c27f {
extern "C" void* imp_isspace;

struct Cls {
    const char* data;
    uint64_t size;
};

extern "C" Cls* bnet_BasicSubString_char_Trim_lambda_7322c27f(Cls* self)
{
    while (self->size > 0) {
        char c = *self->data;
        if ((reinterpret_cast<int(__cdecl*)(int)>(imp_isspace))(static_cast<int>(c)) == 0 && c != '\\' && c != '"') {
            break;
        }
        ++self->data;
        --self->size;
    }
    int64_t i = static_cast<int64_t>(self->size) - 1;
    if (i >= 0) {
        do {
            char c = self->data[i];
            if ((reinterpret_cast<int(__cdecl*)(int)>(imp_isspace))(static_cast<int>(c)) == 0 && c != '\\' && c != '"') {
                break;
            }
            --i;
        } while (i >= 0);
    }
    self->size = static_cast<uint64_t>(i + 1);
    return self;
}
}   // namespace ns_bnet_BasicSubString_char_Trim_lambda_7322c27f
