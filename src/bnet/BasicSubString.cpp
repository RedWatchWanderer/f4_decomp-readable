// Functions of bnet/BasicSubString in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <memory>
#include <stdexcept>
#include <algorithm>
#include <cstring>
#include <type_traits>
#include <stdlib.h>
#include <string.h>
#include <vector>
#include <cstdarg>
#include <atomic>
#include <intrin.h>
#include <ctype.h>
#include <utility>

// @f4 0x14262ed60
namespace ns_bnet_BasicSubString_char_CopyTo_bnet_JsonSubString {
struct Object;
struct Arg1;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

void bnet_BasicSubString_char_CopyTo_bnet_JsonSubString(Object* apThis, Arg1* apArg1)
{
	unsigned __int64 v0 = apThis->u8;
	unsigned __int64 v1 = apThis->u0;
	apArg1->u0 = v1;
	apArg1->u8 = v0;
}
}   // namespace ns_bnet_BasicSubString_char_CopyTo_bnet_JsonSubString

// @f4 0x1426820a0
namespace ns_bnet_BasicSubString_char_operator_eq_bnet_BasicSubString_char {
// Character compare over `count` characters (memcmp-like); not named in the map yet.
extern int bnet_impl_StringUtil_Compare_char_char_u_int64(const char* lhs, const char* rhs, unsigned __int64 count);

namespace bnet
{
    // Non-owning view of a character range (data pointer + length), as used by bnet::HttpHeader.
    template <class T>
    class BasicSubString
    {
    public:
        const T*         m_data;    // 00
        unsigned __int64 m_length;  // 08

        unsigned __int64 Length() const { return m_length; }

        int Compare(const BasicSubString& rhs) const
        {
            int result = bnet_impl_StringUtil_Compare_char_char_u_int64(m_data, rhs.m_data, std::min(Length(), rhs.Length()));
            if (result == 0 && Length() != rhs.Length())
                return Length() > rhs.Length() ? 1 : -1;
            return result;
        }
    };
}

// Equality of two bnet::BasicSubString<char>: same length and same characters.
bool bnet_BasicSubString_char_operator_eq_bnet_BasicSubString_char(const bnet::BasicSubString<char>& lhs, const bnet::BasicSubString<char>& rhs)
{
    return lhs.Length() == rhs.Length() && lhs.Compare(rhs) == 0;
}
}   // namespace ns_bnet_BasicSubString_char_operator_eq_bnet_BasicSubString_char

// @f4 0x142682130
namespace ns_bnet_BasicSubString_char_operator_eq_char {
size_t bnet_impl_StringUtil_CodePointLength_char(const char* str);
int bnet_impl_StringUtil_Compare_char_char_u_int64(const char* lhs, const char* rhs, size_t count);

struct StringView
{
    const char* data;
    size_t length;

    StringView(const char* str) : data(str), length(bnet_impl_StringUtil_CodePointLength_char(str)) {}

    size_t size() const { return length; }

    int compare(const StringView& other) const
    {
        size_t cmpLen = (std::min)(size(), other.size());
        int cmp = bnet_impl_StringUtil_Compare_char_char_u_int64(data, other.data, cmpLen);
        if (cmp != 0) {
            return cmp;
        }
        int res = 0;
        if (length != other.length) {
            res = (length > other.length) ? 1 : -1;
        }
        return res;
    }

    bool bnet_BasicSubString_char_operator_eq_char(const char* str) const;
};

bool StringView::bnet_BasicSubString_char_operator_eq_char(const char* str) const
{
    StringView other(str);
    return length == other.length && compare(other) == 0;
}
}   // namespace ns_bnet_BasicSubString_char_operator_eq_char

// @f4 0x1426821f0
namespace ns_bnet_BasicSubString_char_operator_lt_bnet_BasicSubString_char {
int32_t bnet_BasicSubString_char_Compare(void* a, void* b, void* c, void* d);

// True when bnet_BasicSubString_char_Compare returns a negative value.
bool bnet_BasicSubString_char_operator_lt_bnet_BasicSubString_char(void* a, void* b, void* c, void* d)
{
    return bnet_BasicSubString_char_Compare(a, b, c, d) < 0;
}
}   // namespace ns_bnet_BasicSubString_char_operator_lt_bnet_BasicSubString_char

// @f4 0x142682210
namespace ns_bnet_BasicSubString_char_operator_lt_char {
extern "C" uint64_t bnet_impl_StringUtil_CodePointLength_char(uint64_t);
extern "C" uint32_t bnet_impl_StringUtil_Compare_char_char_u_int64(void*, void*, uint64_t);

struct SubString
{
    char* m0;
    uint64_t m8;
};

bool bnet_BasicSubString_char_operator_lt_char(const SubString* a1, const char* a2)
{
    uint64_t u2 = bnet_impl_StringUtil_CodePointLength_char((uint64_t)a2);
    uint64_t rdi = u2;
    uint64_t r9 = a1->m8;
    uint64_t h30 = rdi;
    uint64_t h38 = r9;
    uint64_t* r8 = (rdi < r9) ? &h30 : &h38;
    auto t1 = (void*)a2;
    int ecx = bnet_impl_StringUtil_Compare_char_char_u_int64(a1->m0, t1, *r8);
    if (ecx == 0)
    {
        uint64_t rax = a1->m8;
        if (rax != rdi)
        {
            ecx |= -1;
            if (rax > rdi)
                ecx = 1;
        }
    }
    return ecx < 0;
}
}   // namespace ns_bnet_BasicSubString_char_operator_lt_char

// @f4 0x142682470
namespace ns_bnet_BasicSubString_char_Compare {
int bnet_impl_StringUtil_Compare_char_char_u_int64(const void* a, const void* b, size_t count);

struct StringView
{
    const char* data;   // 0x00
    size_t length;      // 0x08
};

static const size_t& Min(const size_t& a, const size_t& b)
{
    return b < a ? b : a;
}

int bnet_BasicSubString_char_Compare(const StringView* a, const StringView* b)
{
    size_t lengthB = b->length;
    size_t lengthA = a->length;
    int result = bnet_impl_StringUtil_Compare_char_char_u_int64(a->data, b->data, Min(lengthA, lengthB));
    if (result == 0 && a->length != b->length)
        result = a->length > b->length ? 1 : -1;
    return result;
}
}   // namespace ns_bnet_BasicSubString_char_Compare

// @f4 0x142682e90
namespace ns_bnet_BasicSubString_char_LTrim {
struct SourceStruct
{
    char* ptr;
    uint64_t size;
};

extern "C" SourceStruct* bnet_BasicSubString_char_LTrim(SourceStruct* self)
{
    SourceStruct* pSelf = self;

    while (pSelf->size > 0)
    {
        if (pSelf->ptr[0] == 0x20)
        {
            pSelf->ptr++;
            pSelf->size--;
        }
        else
        {
            break;
        }
    }

    return pSelf;
}
}   // namespace ns_bnet_BasicSubString_char_LTrim

// @f4 0x142683610
namespace ns_bnet_BasicSubString_char_Trim {
struct View {
    const char* text;  // 00
    size_t length;     // 08
};

// Trims the spaces from both ends of the text view.
View* bnet_BasicSubString_char_Trim(View* view)
{
    while (view->length > 0 && *view->text == ' ') {
        ++view->text;
        --view->length;
    }
    int64_t last = view->length - 1;
    while (last >= 0 && view->text[last] == ' ') {
        --last;
    }
    view->length = last + 1;
    return view;
}
}   // namespace ns_bnet_BasicSubString_char_Trim

// @f4 0x142697170
namespace ns_bnet_BasicSubString_char_str {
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
    String bnet_BasicSubString_char_str() const;
};

String View::bnet_BasicSubString_char_str() const
{
    return String(text, length);
}
}   // namespace ns_bnet_BasicSubString_char_str

// @f4 0x14269f0a0
namespace ns_bnet_BasicSubString_str {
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
        bnet_impl_detail_FixedString_Append_BSBNetAccountManager_2(text, length);
    }
    void bnet_impl_detail_FixedString_Append_BSBNetAccountManager_2(const char* text, unsigned __int64 length); // FixedString::Append
};

struct View
{
    const char* text;
    unsigned __int64 length;
    String bnet_BasicSubString_str() const;
};

String View::bnet_BasicSubString_str() const
{
    return String(text, length);
}
}   // namespace ns_bnet_BasicSubString_str

// @f4 0x1426b6220
namespace ns_bnet_BasicSubString_wchar_t_ctor {
extern "C" {
    void* bnet_impl_StringUtil_CodePointLength_wchar_t(void* param);
}

struct TargetObject {
    void* member_0;
    void* member_8;
};

TargetObject* bnet_BasicSubString_wchar_t_ctor(TargetObject* self, void* value) {
    self->member_0 = value;
    self->member_8 = bnet_impl_StringUtil_CodePointLength_wchar_t(value);
    return self;
}
}   // namespace ns_bnet_BasicSubString_wchar_t_ctor

// @f4 0x1426c9a40
namespace ns_bnet_BasicSubString_char_LTrim_lambda_0c139dae {
struct TextCursor
{
    const char* text;
    size_t length;

    TextCursor* bnet_BasicSubString_char_LTrim_lambda_0c139dae();
};

TextCursor* TextCursor::bnet_BasicSubString_char_LTrim_lambda_0c139dae()
{
    while (length > 0)
    {
        const char character = *text;
        if (!isspace(character) && character != '[' && character != ']')
            break;

        ++text;
        --length;
    }
    return this;
}
}   // namespace ns_bnet_BasicSubString_char_LTrim_lambda_0c139dae

// @f4 0x1426c9aa0
namespace ns_bnet_BasicSubString_char_LTrim_lambda_5e995de1 {
extern "C" __declspec(dllimport) int __cdecl isspace(int c);

struct StrSlice {
    const char* ptr;
    size_t len;
};

StrSlice* target(StrSlice* self) {
    if (self->len > 0) {
        do {
            char ch = *self->ptr;
            if (!isspace(ch) && ch != '\\' && ch != '"') {
                break;
            }
            ++self->ptr;
            --self->len;
        } while (self->len != 0);
    }
    return self;
}
}   // namespace ns_bnet_BasicSubString_char_LTrim_lambda_5e995de1

// @f4 0x1426c9b00
namespace ns_bnet_BasicSubString_char_LTrim_lambda_7322c27f {
extern "C" __declspec(dllimport) int __cdecl isspace(int c);

struct StrSlice {
    const char* ptr;
    size_t len;
};

StrSlice* bnet_BasicSubString_char_LTrim_lambda_7322c27f(StrSlice* self) {
    if (self->len > 0) {
        do {
            char ch = *self->ptr;
            if (!isspace(ch) && ch != '\\' && ch != '"') {
                break;
            }
            ++self->ptr;
            --self->len;
        } while (self->len != 0);
    }
    return self;
}
}   // namespace ns_bnet_BasicSubString_char_LTrim_lambda_7322c27f

// @f4 0x1426d1940
namespace ns_bnet_BasicSubString_str_2 {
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
        bnet_impl_detail_FixedString_Append_3(text, length);
    }
    void bnet_impl_detail_FixedString_Append_3(const char* text, unsigned __int64 length); // FixedString::Append
};

struct View
{
    const char* text;
    unsigned __int64 length;
    String bnet_BasicSubString_str_2() const;
};

String View::bnet_BasicSubString_str_2() const
{
    return String(text, length);
}
}   // namespace ns_bnet_BasicSubString_str_2
