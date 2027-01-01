// Functions of bsmain/BSPSysSubTexModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "types/NiParticleSystem.h"

// @f4 0x141cfddb0  bsmain/BSPSysSubTexModifier.cpp:156
// src: RTTI (.?AVBSPSysSubTexModifier@@); fields from this function, names from the modding community (nif format)
class BSPSysSubTexModifier {
public:
    virtual ~BSPSysSubTexModifier();

    void* unk08;
    void* m_kName_pData;
    void* unk18;
    NiParticleSystem* m_pkTarget;
    void* unk28;
    float fStartFrame;  // 30
    float fStartFrameFudge;  // 34
    float fEndFrame;  // 38
    float fLoopStartFrame;  // 3C
    float fLoopStartFrameFudge;  // 40
    float fFrameCount;  // 44
    float fFrameCountFudge;  // 48
};

bool NiPSysModifier_IsEqual(BSPSysSubTexModifier* modifier, BSPSysSubTexModifier* other);  // NiPSysModifier::IsEqual

// src: modding community (NiObject::IsEqual, slot 31, overridden by BSPSysSubTexModifier) and RTTI. Equal when the
// modifier base is equal and all sub-texture frame settings match.
bool IsEqual(BSPSysSubTexModifier* modifier, BSPSysSubTexModifier* pkObject)
{
    if (!NiPSysModifier_IsEqual(modifier, pkObject)) {
        return false;
    }
    if (pkObject->fStartFrame != modifier->fStartFrame ||
        pkObject->fStartFrameFudge != modifier->fStartFrameFudge ||
        pkObject->fEndFrame != modifier->fEndFrame ||
        pkObject->fLoopStartFrame != modifier->fLoopStartFrame ||
        pkObject->fLoopStartFrameFudge != modifier->fLoopStartFrameFudge ||
        pkObject->fFrameCount != modifier->fFrameCount ||
        pkObject->fFrameCountFudge != modifier->fFrameCountFudge) {
        return false;
    }
    return true;
}

// @f4 0x141cfdfa0  bsmain/BSPSysSubTexModifier.cpp:55
struct Elem141cf {
    char pad0[0xc];
    float m0c;
    float m10;
    char pad14[8];
    short m1c;
    unsigned short m1e;
};
float BSRandom_Float(float, float);

unsigned char BSPSysSubTexModifier_Update(__int64 self, __int64 a1, __int64 pkData)
{
    __int64 v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v1004;
    int v1012;
    __int64 v1013;
    Elem141cf* particleInfo;
    unsigned int ipreviousFrame;
    float v1016;
    float v1017;
    float v1025;
    float v1031;
    int v1032;
    unsigned int v1033;
    float v1034;
    float v1035;
    float v1039;
    float v1040;
    float v1048;
    float v1054;
    unsigned int v1055;
    float v1058;
    float v1059;
    float v1067;
    float v1073;
    unsigned char v1074;
    unsigned char v1079;
    v1009 = *(__int64*)((char*)(pkData) + 112);
    v1010 = pkData;
    v1011 = self;
    if (v1009 != (__int64)0) {
        v1004 = (unsigned int)(*(unsigned short*)((char*)(pkData) + 20));
        if ((unsigned int)(v1004) != (unsigned int)0) {
            v1012 = (unsigned int)0;
            v1013 = (unsigned int)(v1004);
            do {
                particleInfo = *(Elem141cf**)((char*)(v1010) + 144);
                ipreviousFrame = (unsigned int)(particleInfo[v1012].m1c);
                if (ipreviousFrame == (unsigned int)(-1)) {
                    v1016 = *(float*)((char*)(v1011) + 72);
                    v1017 = (float)0;
                    v1025 = BSRandom_Float(v1017, v1016);
                    v1031 = v1025 + *(float*)((char*)(v1011) + 68);
                    v1032 = (int)(v1031);
                    particleInfo[v1012].m1e = (unsigned short)(v1032);
                }
                v1033 = (unsigned int)(particleInfo[v1012].m1e);
                v1034 = particleInfo[v1012].m0c;
                v1035 = v1034 / particleInfo[v1012].m10;
                v1004 = (__int64)((float)(int)v1033 * v1035);
                if ((int)((unsigned int)(v1004)) > (int)(ipreviousFrame)) {
                    particleInfo[v1012].m1c = (unsigned short)(v1004);
                    if (ipreviousFrame == (unsigned int)(-1)) {
                        v1039 = *(float*)((char*)(v1011) + 52);
                        v1040 = (float)0;
                        v1048 = BSRandom_Float(v1040, v1039);
                        v1054 = v1048 + *(float*)((char*)(v1011) + 48);
                        v1004 = (__int64)(v1054);
                        *(unsigned char*)((char*)(v1009)) = (unsigned char)(v1004);
                    } else {
                        v1055 = (unsigned int)(*(unsigned char*)((char*)(v1009)));
                        v1004 = v1055 + (unsigned int)1;
                        if (!((float)(int)v1004 <= *(float*)((char*)(v1011) + 56))) {
                            v1058 = *(float*)((char*)(v1011) + 64);
                            v1059 = (float)0;
                            v1067 = BSRandom_Float(v1059, v1058);
                            v1073 = v1067 + *(float*)((char*)(v1011) + 60);
                            v1004 = (__int64)(v1073);
                            *(unsigned char*)((char*)(v1009)) = (unsigned char)(v1004);
                        } else {
                            v1074 = (unsigned char)((unsigned char)(v1055) + (unsigned char)1);
                            *(unsigned char*)((char*)(v1009)) = v1074;
                        }
                    }
                }
                v1012 = v1012 + 1;
                v1009 = v1009 + (__int64)1;
                v1013 = v1013 - (__int64)1;
            } while (v1013 != (__int64)0);
        }
    }
    v1079 = (unsigned char)1;
    return v1079;
}

