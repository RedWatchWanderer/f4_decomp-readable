// Functions of bsscript/BSScriptObjectBindPolicy in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <thr/xtimec.h>
#include <random>
#include <stdint.h>
#include <stdexcept>
#include <new>
#include <stdlib.h>
#include <windows.h>
#include <stdio.h>
#include <ctype.h>

// @f4 0x14267fa60
namespace ns_std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Buy {
// A vector of pointers whose storage comes from an allocation hook held in a global function pointer.
typedef void* (*AllocateHook)(unsigned long long a_size);
extern AllocateHook bnet_impl_Memory_s_allocator;

struct PointerVector
{
	void** m_first;
	void** m_last;
	void** m_end;

	bool std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Buy(unsigned long long a_capacity);
};

// Buys fresh storage for a_capacity pointers (the vector starts empty); false when the capacity is zero.
bool PointerVector::std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Buy(unsigned long long a_capacity)
{
	m_first = 0;
	m_last = 0;
	m_end = 0;
	if (a_capacity == 0)
		return false;
	if (a_capacity > 0x1fffffffffffffffULL)
		std::_Xlength_error("vector<T> too long");
	m_first = static_cast<void**>(bnet_impl_Memory_s_allocator(a_capacity * sizeof(void*)));
	m_last = m_first;
	m_end = m_first + a_capacity;
	return true;
}
}   // namespace ns_std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Buy

// @f4 0x1426caa30
namespace ns_std_Find_if_char_lambda_6e86f4d7_char_char_lambda_6e86f4d7 {
extern "C" __declspec(dllimport) int __cdecl isspace(int c);

const char* std_Find_if_char_lambda_6e86f4d7_char_char_lambda_6e86f4d7(const char* first, const char* last)
{
    const char* p = first;
    if (p != last)
    {
        do
        {
            char c = *p;
            if (isspace(c) || c == ',')
                break;
            ++p;
        } while (p != last);
    }
    return p;
}
}   // namespace ns_std_Find_if_char_lambda_6e86f4d7_char_char_lambda_6e86f4d7

// @f4 0x1426caab0
namespace ns_std_find_if_char_lambda_6e86f4d7 {
extern "C" __declspec(dllimport) int __cdecl isspace(int c);

const char* std_find_if_char_lambda_6e86f4d7(const char* first, const char* last)
{
    const char* p = first;
    if (p != last)
    {
        do
        {
            char c = *p;
            if (isspace(c) || c == ',')
                break;
            ++p;
        } while (p != last);
    }
    return p;
}
}   // namespace ns_std_find_if_char_lambda_6e86f4d7

// @f4 0x1426cadc0
namespace ns_IsSpaceOrBracketPredicate {
// True for white space or a square bracket.
bool IsSpaceOrBracketPredicate(void* unused, char c)
{
    return isspace(c) || c == '[' || c == ']';
}
}   // namespace ns_IsSpaceOrBracketPredicate

// @f4 0x1426cadf0
namespace ns_FindTokenEnd {
// Returns the first whitespace or ',' character of the referenced text (or its end).
struct TextRange
{
    const char* data;
    unsigned __int64 length;
    const char* begin() const { return data; }
    const char* end() const { return length + data; }
};

struct Tokenizer
{
    const char* FindTokenEnd() const;
    TextRange* text;
};

const char* Tokenizer::FindTokenEnd() const
{
    const char* end = text->end();
    const char* p = text->begin();
    for (; p != end; ++p)
    {
        char c = *p;
        if (isspace(c) || c == ',')
            break;
    }
    return p;
}
}   // namespace ns_FindTokenEnd

// @f4 0x1426cae50
namespace ns_IsSpaceOrQuotePredicate {
// True for white space, a backslash or a double quote.
bool IsSpaceOrQuotePredicate(void* unused, char c)
{
    return isspace(c) || c == '\\' || c == '"';
}
}   // namespace ns_IsSpaceOrQuotePredicate

// @f4 0x1426cae80
namespace ns_IsSpaceOrCommaPredicate {
// True for white space or a comma.
bool IsSpaceOrCommaPredicate(void* unused, char c)
{
    return isspace(c) || c == ',';
}
}   // namespace ns_IsSpaceOrCommaPredicate

// @f4 0x1426caeb0
namespace ns_IsSpaceOrEscapedQuotePredicate {
// True for white space, a backslash or a double quote.
bool IsSpaceOrEscapedQuotePredicate(void* unused, char c)
{
    return isspace(c) || c == '\\' || c == '"';
}
}   // namespace ns_IsSpaceOrEscapedQuotePredicate

// @f4 0x1426caee0
namespace ns_bnet_Entitlements_Converter_ConvertItem_helper {
namespace bnet {
namespace _impl {

// A string with a fixed buffer.
template <size_t Capacity>
class TextBuffer {
public:
    uint64_t m_uiUnused;
    size_t m_uiSize;
    char m_acBuffer[Capacity];
};

}  // namespace _impl

class ElementNode;

typedef _impl::TextBuffer<0x200> ErrorText;

// A value that may be unset.  src: f4decomp_symbols.json (mangled names)
template <class T, int N>
class __declspec(align(16)) Optional {
public:
    Optional() : m_bSet(false) {}
    Optional(const T& arValue)
    {
        m_bSet = true;
        new (m_acStorage) T(arValue);
    }

private:
    char m_acStorage[sizeof(T)];
    bool m_bSet;
};
}  // namespace bnet

// Reads a bool child, reporting a missing required one in the caller's name.
struct Unknown_ConvertBool {
    bool bnet_ConversionUtil_ConvertBoolT_operator_call_char_bool_bool(const char* apName, bool& arValue, bool abOptional) const;

    const char* pFunction;
    const bnet::ElementNode* pNode;
    uint64_t* pError;
    bnet::ErrorText* pErrorText;
};

// A flag read from the reply, with a count that starts at zero.
struct Unknown_Flag {
    Unknown_Flag() : iCount(0) {}

    bool bValue;
    int iCount;
};

// "both flags set" message.
extern const char string_3118[];

// Formats into the error text.
void bnet_impl_detail_FixedString_format_8(bnet::ErrorText* apText, const char* apFormat, ...);

// Reads the not-yet-valid and expired flags into a validity state.
struct Unknown_ConvertValidity {
    bnet::Optional<int, 1> bnet_Entitlements_Converter_ConvertItem_helper(const char* apNotYetValid, const char* apExpired) const;

    Unknown_ConvertBool kConvert;
    uint64_t* pError;
    bnet::ErrorText* pErrorText;
};

// Reads the two optional flags: neither = valid (1); not yet valid = 2, or 3 when also expired;
// expired alone is reported as an error.  src: reasoned from the code (bnet SDK entitlement parser)
bnet::Optional<int, 1> Unknown_ConvertValidity::bnet_Entitlements_Converter_ConvertItem_helper(const char* apNotYetValid,
    const char* apExpired) const
{
    Unknown_Flag kExpired;
    bool bNotYetValid;
    if (!kConvert.bnet_ConversionUtil_ConvertBoolT_operator_call_char_bool_bool(apNotYetValid, bNotYetValid, true)) {
        bNotYetValid = false;
    }
    if (!kConvert.bnet_ConversionUtil_ConvertBoolT_operator_call_char_bool_bool(apExpired, kExpired.bValue, true)) {
        kExpired.bValue = false;
    }
    bool bExpired = kExpired.bValue;
    if (bNotYetValid) {
        if (bExpired) {
            *pError = 0x0002000000000006ull;
            bnet_impl_detail_FixedString_format_8(pErrorText, string_3118, bNotYetValid, apExpired);
            return bnet::Optional<int, 1>();
        }
        return 1;
    }
    if (bExpired) {
        return 3;
    }
    return 2;
}
}   // namespace ns_bnet_Entitlements_Converter_ConvertItem_helper
