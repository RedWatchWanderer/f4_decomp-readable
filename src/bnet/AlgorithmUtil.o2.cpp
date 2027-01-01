// Functions of bnet/AlgorithmUtil in the original source (src: PDB 1.10.155).
#define _VARIADIC_MAX 10
#include "f4_common.h"
#include <algorithm>
#include <stdarg.h>
#include <string.h>

// @f4 0x1425a7fd0
int bnet_impl_StringUtil_Compare_char(__int64, __int64);
__int64 std_Lower_bound_StringCountryPair(__int64, __int64, __int64, int, __int64);

__int64 bnet_impl_AlgorithmUtil_BinaryFind(__int64 a0, __int64 a1, __int64 a2)
{
    __int64 v1005;
    unsigned int v1006;
    __int64 v1012;
    __int64 v1013;
    __int64 v1014;
    __int64 v1019;

    __int64 v1033;
    __int64 v1034;
    unsigned int v1040;
    __int64 v1049;
    __int64 result;
    v1005 = *(__int64*)((char*)(a0));
    v1006 = (unsigned int)(*(int*)((char*)(a2)));
    {
        __int64& v1012_in1 = v1012;
        __int64 v1008_in1 = a0 + (__int64)8;
        __int64 v1009_in1 = v1005 << (unsigned char)4;
        __int64& v1013_in1 = v1013;
        __int64 a0_in1 = a0;
        __int64& v1014_in1 = v1014;
        __int64& v1019_in1 = v1019;
        unsigned int v1006_in1 = v1006;
        v1012_in1 = v1008_in1 + v1009_in1;
        v1013_in1 = a0_in1 + (__int64)8;
        v1014_in1 = (a1);
        v1019_in1 = std_Lower_bound_StringCountryPair(v1013_in1, v1012_in1, v1014_in1, (int)(v1006_in1), (__int64)0);
    }
    __int64 v1028 = *(__int64*)((char*)(a0));
    if (v1019 != ((a0 + (__int64)8) + (v1028 << (unsigned char)4))) {
        v1033 = (__int64)(*(int*)((char*)(a2)));
        v1034 = *(__int64*)((char*)(a1));
        v1040 = bnet_impl_StringUtil_Compare_char(v1034, *(__int64*)((char*)(v1033) + v1019));
        if ((int)(v1040) < 0) {
            v1049 = *(__int64*)((char*)(a0));
            result = ((v1049 << (unsigned char)4) + (__int64)8) + a0;
            return result;
        }
    }
    result = v1019;
    return result;
}
