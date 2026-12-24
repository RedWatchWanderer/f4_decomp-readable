// Functions of bscore/BSStringUtilities in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <random>
#include <string.h>
#include "MemoryManager.h"

// @f4 0x141b13b50
namespace ns_BSStringUtilities_IsWhitespace {
bool BSStringUtilities_IsWhitespace(char character)
{
    switch (character)
    {
    case '\t':
    case '\n':
    case '\r':
    case ' ':
        return true;
    default:
        return false;
    }
}
}   // namespace ns_BSStringUtilities_IsWhitespace

// @f4 0x141b13b80
namespace ns_BSStringUtilities_IsWhitespaceString {
// True when the text is null, empty or only spaces, tabs and line breaks.
bool BSStringUtilities_IsWhitespaceString(const char* text)
{
    bool blank = true;
    while (blank)
    {
        if (!text || !*text)
        {
            break;
        }
        char c = *text;
        blank = c == ' ' || c == '\t' || c == '\n' || c == '\r';
        ++text;
    }
    return blank;
}
}   // namespace ns_BSStringUtilities_IsWhitespaceString

// @f4 0x141b13bc0
namespace ns_BSStringUtilities_IsNumericString {
// Checks that a string is a plain number: digits, at most one decimal point,
// and an optional leading minus sign.
// src: reasoned name
bool IsValidNumberString(const char* text)
{
    bool valid = true;
    bool seenDot = false;
    bool allowSign = true;

    while (valid) {
        if (text == NULL || *text == '\0')
            break;

        char c = *text;
        if (c == '.') {
            valid = !seenDot;
            seenDot = true;
        } else {
            valid = (c >= '0' && c <= '9') || (allowSign && c == '-');
        }

        ++text;
        allowSign = false;
    }

    return valid;
}
}   // namespace ns_BSStringUtilities_IsNumericString

// @f4 0x141b13c20
namespace ns_BSStringUtilities_Rstrip {
// Removes trailing whitespace from a null-terminated string in place.
char* BSStringUtilities_Rstrip(char* text)
{
    size_t length = strlen(text);
    while (length >= 1)
    {
        char c = text[length - 1];
        if (c != ' ' && c != '\t' && c != '\n' && c != '\r')
            break;
        --length;
    }
    text[length] = 0;
    return text;
}
}   // namespace ns_BSStringUtilities_Rstrip

// @f4 0x141b13c80
namespace ns_BSStringUtilities_Strip {
inline bool IsSpace(char c)
{
    switch (c)
    {
    case ' ':
    case '\t':
    case '\n':
    case '\r':
        return true;
    }
    return false;
}

namespace BSStringUtilities
{
    char* Strip(char* apString);
}

// src: PC_PDB_2019 0x141b13c80
char* BSStringUtilities::Strip(char* apString)
{
    size_t len = strlen(apString);
    while (len >= 1 && IsSpace(apString[len - 1]))
        --len;
    apString[len] = 0;
    while (IsSpace(*apString))
        ++apString;
    return apString;
}
}   // namespace ns_BSStringUtilities_Strip

// @f4 0x141b13cf0
namespace ns_BSStringUtilities_FindStrippedEnds {
// src: reasoned name; finds inclusive bounds after trimming ASCII whitespace.
bool FindTrimmedStringBounds(const char* text, size_t* first, size_t* last)
{
    bool found = false;
    if (text) {
        size_t length = strlen(text);
        size_t end = 0;
        size_t begin = length;
        for (size_t index = 0; index < length; ++index) {
            switch (text[index]) {
            case '\t':
            case '\n':
            case '\r':
            case ' ':
                break;
            default:
                begin = begin < index ? begin : index;
                end = end > index ? end : index;
                break;
            }
        }
        if (begin <= end && begin < length) {
            *first = begin;
            *last = end;
            found = true;
        }
    }
    return found;
}
}   // namespace ns_BSStringUtilities_FindStrippedEnds
