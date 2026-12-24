// Functions of bnet/SessionType in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <algorithm>
#include <utility>

// @f4 0x1426de660
namespace ns_bnet_SessionType_AccountScopeStringToEnum {
extern "C" int bnet_impl_StringUtil_AsciiCaseCompare_char_char(void* self, const char* name);

extern "C" const char string_2908[];
extern "C" const char string_2910[];
extern "C" const char string_3161[];
extern "C" const char string_3082[];
extern "C" const char string_3083[];
extern "C" const char string_3162[];
extern "C" const char string_3163[];
extern "C" const char string_2909[];

extern "C" int bnet_SessionType_AccountScopeStringToEnum(void* self)
{
    if (bnet_impl_StringUtil_AsciiCaseCompare_char_char(self, string_2908) == 0) {
        return 0;
    }
    if (bnet_impl_StringUtil_AsciiCaseCompare_char_char(self, string_2910) == 0) {
        return 1;
    }
    if (bnet_impl_StringUtil_AsciiCaseCompare_char_char(self, string_3161) == 0) {
        return 2;
    }
    if (bnet_impl_StringUtil_AsciiCaseCompare_char_char(self, string_3082) == 0) {
        return 2;
    }
    if (bnet_impl_StringUtil_AsciiCaseCompare_char_char(self, string_3083) == 0) {
        return 4;
    }
    if (bnet_impl_StringUtil_AsciiCaseCompare_char_char(self, string_3162) == 0) {
        return 5;
    }
    if (bnet_impl_StringUtil_AsciiCaseCompare_char_char(self, string_3163) == 0) {
        return 6;
    }
    int r = bnet_impl_StringUtil_AsciiCaseCompare_char_char(self, string_2909) != 0;
    return r + 7;
}
}   // namespace ns_bnet_SessionType_AccountScopeStringToEnum
