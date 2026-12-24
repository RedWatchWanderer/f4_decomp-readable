// Functions of bsplatform/BSBDKHelpers in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <vector>
#include <new>
#include <stdint.h>
#include <stdarg.h>
#include <string.h>
#include <string>
#include <algorithm>
#include <wchar.h>
#include <stdio.h>
#include <assert.h>
#include <ctype.h>
#include <windows.h>
#include <intrin.h>
#include <utility>

// @f4 0x14259bba0
namespace ns_FormatWideStringV {
extern "C" __declspec(dllimport) int __cdecl _vswprintf_c_l(wchar_t* buffer, size_t count, const wchar_t* format, void* locale, va_list arguments);

// Formats into the wide buffer with the current locale (_vswprintf_c_l without a locale).
int FormatWideStringV(wchar_t* buffer, size_t count, const wchar_t* format, va_list arguments)
{
    return _vswprintf_c_l(buffer, count, format, 0, arguments);
}
}   // namespace ns_FormatWideStringV

// @f4 0x14259bdb0
namespace ns_BSPlatform_ConvertBdk {
uint8_t BSPlatform_ConvertBdk(int value)
{
    switch (value)
    {
    case 1: return 0;
    case 2: return 1;
    case 3: return 2;
    case 4: return 6;
    case 5: return 3;
    case 6: return 4;
    case 7: return 5;
    default: return 8;
    }
}
}   // namespace ns_BSPlatform_ConvertBdk

// @f4 0x14259be10
namespace ns_BSPlatform_GetBDKPlatform {
// Maps 0 to 3, 1 to 2 and 2 to 1; anything else gives 3.  src: reasoned name
int ReverseThreeWayIndex(int value)
{
    switch (value) {
    case 0:
        return 3;
    case 1:
        return 2;
    case 2:
        return 1;
    default:
        return 3;
    }
}
}   // namespace ns_BSPlatform_GetBDKPlatform

// @f4 0x14259be40
namespace ns_BSPlatform_GetBDKAbuseType {
// src: reasoned name. The only caller passes the result as the reason of a "bnet::Ugc::Flag" request from BSModsManager;
// reasons 1..7 carry over unchanged and anything else becomes 0.
int ToBNetUgcFlagReason(int reason)
{
    switch (reason) {
    case 0: return 0;
    case 1: return 1;
    case 2: return 2;
    case 3: return 3;
    case 4: return 4;
    case 5: return 5;
    case 6: return 6;
    case 7: return 7;
    default: return 0;
    }
}
}   // namespace ns_BSPlatform_GetBDKAbuseType

// @f4 0x14259beb0
namespace ns_BSPlatform_GetBDKSortType {
// Maps a kind to a value (1 -> 1; 2 -> 2; 3 -> 3; 4 -> 4; 5 -> 5; 6 -> 6; 7 -> 7; 8 -> 8; 9 -> 9; 10 -> 10; 11 ->
// 11; 12 -> 12; 13 -> 13; 14 -> 14; 15 -> 15; 16 -> 16; anything else -> 0). Real names unknown.

int32_t BSPlatform_GetBDKSortType(int32_t kind)
{
    switch (kind) {
    case 1:
        return 1;
    case 2:
        return 2;
    case 3:
        return 3;
    case 4:
        return 4;
    case 5:
        return 5;
    case 6:
        return 6;
    case 7:
        return 7;
    case 8:
        return 8;
    case 9:
        return 9;
    case 10:
        return 10;
    case 11:
        return 11;
    case 12:
        return 12;
    case 13:
        return 13;
    case 14:
        return 14;
    case 15:
        return 15;
    case 16:
        return 16;
    case 0:
        return 0;
    default:
        return 0;
    }
}
}   // namespace ns_BSPlatform_GetBDKSortType

// @f4 0x14259bf80
namespace ns_BSPlatform_GetBDKSortOrder {
// Is the value 0x10?
int BSPlatform_GetBDKSortOrder(int a_value)
{
	return a_value == 0x10;
}
}   // namespace ns_BSPlatform_GetBDKSortOrder

// @f4 0x14259bf90
namespace ns_BSPlatform_GetBDKLanguageFromBGSLanguage {
extern "C" __declspec(dllimport) int __stdcall _stricmp(const char*, const char*);
extern "C" const char string_2753;
extern "C" const char string_2754;
extern "C" const char string_2755;
extern "C" const char string_2756;

extern "C" const char* BSPlatform_GetBDKLanguageFromBGSLanguage(const char* name)
{
    if (_stricmp(name, &string_2753) == 0) {
        return &string_2754;
    }
    if (_stricmp(name, &string_2755) == 0) {
        return &string_2756;
    }
    return name;
}
}   // namespace ns_BSPlatform_GetBDKLanguageFromBGSLanguage

// @f4 0x14259bff0
namespace ns_BSPlatform_GetBNetPlatform {
// Maps 1 to 2 and 2 to 1; anything else gives 0.  src: reasoned name
// What the values stand for is not known yet.
int SwapOneAndTwo(int value)
{
    switch (value) {
    case 1:
        return 2;
    case 2:
        return 1;
    default:
        return 0;
    }
}
}   // namespace ns_BSPlatform_GetBNetPlatform
