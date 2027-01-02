// Functions of Havok/physics/constraint/data/ragdolllimits/hkpRagdollLimitsData in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x14192c8b0  Havok/physics/constraint/data/ragdolllimits/hkpRagdollLimitsData.cpp:107
extern unsigned char real_40490fdb[];
extern unsigned char real_c2c80000[];
extern unsigned char real_3727c5ac[];
unsigned char hkRotationf_isOrthonormal(void*, float);

char* hkpRagdollLimitsData_isValid(__int64 a0, char* a1)
{
    float v1003;
    unsigned char isOrthonormal;
    unsigned char v1020;
    unsigned char v1035;
    unsigned char v1037;
    unsigned char v1039;
    unsigned char v1041;
    unsigned char v1043;
    float v1047;
    float v1051;

    v1003 = *(float*)real_3727c5ac;
    *(unsigned char*)((char*)((__int64)(a1))) = (unsigned char)1;
    isOrthonormal = hkRotationf_isOrthonormal((void*)(a0 + (__int64)48), v1003);
    v1020 = (unsigned char)(isOrthonormal != (unsigned char)0);
    *(unsigned char*)((char*)(a1)) = v1020;
    if (v1020 != (unsigned char)0) {
        v1020 = hkRotationf_isOrthonormal((void*)(a0 + (__int64)96), *(float*)real_3727c5ac);
        if (v1020 != (unsigned char)0) {
            v1035 = (unsigned char)1;
            goto LocalL;
        }
    }
    v1035 = (unsigned char)0;
    LocalL:;
    *(unsigned char*)((char*)(a1)) = v1035;
    if (v1035 != (unsigned char)0) {
        if (*(float*)real_c2c80000 == *(float*)((char*)(a0) + 184)) {
            v1037 = (unsigned char)1;
            goto LCopy;
        }
    }
    v1037 = (unsigned char)0;
    LCopy:;
    *(unsigned char*)((char*)(a1)) = v1037;
    if (v1037 != (unsigned char)0) {
        if (!((float)0 > *(float*)((char*)(a0) + 188))) {
            v1039 = (unsigned char)1;
            goto LType;
        }
    }
    v1039 = (unsigned char)0;
    LType:;
    *(unsigned char*)((char*)(a1)) = v1039;
    if (v1039 != (unsigned char)0) {
        if (!(*(float*)real_40490fdb <= *(float*)((char*)(a0) + 188))) {
            v1041 = (unsigned char)1;
            goto L14192c94c;
        }
    }
    v1041 = (unsigned char)0;
    L14192c94c:;
    *(unsigned char*)((char*)(a1)) = v1041;
    if (v1041 != (unsigned char)0) {
        v1047 = *(float*)((char*)(a0) + 216);
        if (v1047 <= *(float*)((char*)(a0) + 220)) {
            v1043 = (unsigned char)1;
            goto L14192c969;
        }
    }
    v1043 = (unsigned char)0;
    L14192c969:;
    *(unsigned char*)((char*)(a1)) = v1043;
    if (v1043 != (unsigned char)0) {
        v1051 = *(float*)((char*)(a0) + 152);
        if (v1051 <= *(float*)((char*)(a0) + 156)) {
            *(unsigned char*)((char*)(a1)) = (unsigned char)1;
            return (char*)(a1);
        }
    }
    *(unsigned char*)((char*)(a1)) = (unsigned char)0;
    return (char*)(a1);
}
