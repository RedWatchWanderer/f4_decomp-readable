// Functions of bscore/BSStringUtilities in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <random>
#include <string.h>
#include "MemoryManager.h"
#include "shared/bscoremath.h"

// @f4 0x141b13b50  bscore/BSStringUtilities.cpp:15
bool BSStringUtilities_IsWhitespace(char acTestChar)
{
    switch (acTestChar)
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

// @f4 0x141b13b80  bscore/BSStringUtilities.cpp:24
// True when the text is null, empty or only spaces, tabs and line breaks.
bool BSStringUtilities_IsWhitespaceString(const char* apcTestString)
{
    bool bonlyWS = true;
    while (bonlyWS)
    {
        if (!apcTestString || !*apcTestString)
        {
            break;
        }
        char c = *apcTestString;
        bonlyWS = c == ' ' || c == '\t' || c == '\n' || c == '\r';
        ++apcTestString;
    }
    return bonlyWS;
}

// @f4 0x141b13bc0  bscore/BSStringUtilities.cpp:39
// Checks that a string is a plain number: digits, at most one decimal point,
// and an optional leading minus sign.
// src: PDB 1.10.155 name BSStringUtilities::IsNumericString.
bool BSStringUtilities_IsNumericString(const char* apTestString)
{
    bool bonlyNumeric = true;
    bool bfoundPeriod = false;
    bool bfirstChar = true;

    while (bonlyNumeric) {
        if (apTestString == NULL || *apTestString == '\0')
            break;

        char ctest = *apTestString;
        if (ctest == '.') {
            bonlyNumeric = !bfoundPeriod;
            bfoundPeriod = true;
        } else {
            bonlyNumeric = (ctest >= '0' && ctest <= '9') || (bfirstChar && ctest == '-');
        }

        ++apTestString;
        bfirstChar = false;
    }

    return bonlyNumeric;
}

// @f4 0x141b13c20  bscore/BSStringUtilities.cpp:65
// Removes trailing whitespace from a null-terminated string in place.
char* BSStringUtilities_Rstrip(char* apString)
{
    size_t ilength = strlen(apString);
    while (ilength >= 1)
    {
        char c = apString[ilength - 1];
        if (c != ' ' && c != '\t' && c != '\n' && c != '\r')
            break;
        --ilength;
    }
    apString[ilength] = 0;
    return apString;
}

// @f4 0x141b13c80  bscore/BSStringUtilities.cpp:78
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

// @f4 0x141b13cf0  bscore/BSStringUtilities.cpp:95
// src: PDB 1.10.155 name BSStringUtilities::FindStrippedEnds; description (ours): finds inclusive bounds after trimming ASCII whitespace.
bool BSStringUtilities_FindStrippedEnds(const char* apString, size_t* aruiStart, size_t* aruiEnd)
{
    bool found = false;
    if (apString) {
        size_t length = strlen(apString);
        size_t end = 0;
        size_t uistart = length;
        for (size_t uipos = 0; uipos < length; ++uipos) {
            switch (apString[uipos]) {
            case '\t':
            case '\n':
            case '\r':
            case ' ':
                break;
            default:
                uistart = BSMIN(uistart, uipos);
                end = BSMAX(end, uipos);
                break;
            }
        }
        if (uistart <= end && uistart < length) {
            *aruiStart = uistart;
            *aruiEnd = end;
            found = true;
        }
    }
    return found;
}
