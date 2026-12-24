// Functions of bsanimation/AnimationStanceDataSingleton in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <locale.h>
#include <windows.h>

// @f4 0x142ae0a70
namespace ns_init_AnimationStanceDBDataNameSC {
class BSFixedString;
extern BSFixedString AnimationStanceDBDataNameSC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_AnimationStanceDBDataNameSC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "AnimationStanceDBData" string literal.
void InitializeAnimationStanceDBDataFixedString()
{
    BSFixedString_ctor_char(&AnimationStanceDBDataNameSC, "AnimationStanceDBData");
    atexit_atonexit(atexit_AnimationStanceDBDataNameSC);
}
}   // namespace ns_init_AnimationStanceDBDataNameSC

// @f4 0x142ae0aa0
namespace ns_init_DEG_15_AnimationStanceDataSingleton {
extern float DEG_1_AnimationStanceDataSingleton;
extern float DEG_15_AnimationStanceDataSingleton;

// Derives one global setting from another at startup.
void init_DEG_15_AnimationStanceDataSingleton()
{
    DEG_15_AnimationStanceDataSingleton = DEG_1_AnimationStanceDataSingleton * 15.0f;
}
}   // namespace ns_init_DEG_15_AnimationStanceDataSingleton

// @f4 0x142ae0ac0
namespace ns_init_DEG_1_AnimationStanceDataSingleton {
extern float DEG_TO_RAD_AnimationStanceDataSingleton;
extern float DEG_1_AnimationStanceDataSingleton;

void init_DEG_1_AnimationStanceDataSingleton()
{
    DEG_1_AnimationStanceDataSingleton = DEG_TO_RAD_AnimationStanceDataSingleton;
}
}   // namespace ns_init_DEG_1_AnimationStanceDataSingleton

// @f4 0x142ae0ae0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_AnimationStanceDataSingleton {
extern unsigned char EmptyIdentifierSC_AnimationStanceDataSingleton[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_AnimationStanceDataSingleton()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_AnimationStanceDataSingleton, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_AnimationStanceDataSingleton

// @f4 0x142ae0af0
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_AnimationStanceDataSingleton {
extern float DEG_15_AnimationStanceDataSingleton;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_AnimationStanceDataSingleton;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_AnimationStanceDataSingleton()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_AnimationStanceDataSingleton = DEG_15_AnimationStanceDataSingleton;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_AnimationStanceDataSingleton

// @f4 0x142ae0b10
namespace ns_init_registerAnimationStanceDataSingletonDBData {
extern unsigned char atexit_registerAnimationStanceDataSingletonDBData[];
extern unsigned char AutoRegisterCreator_vftable_243[];
extern unsigned char registerAnimationStanceDataSingletonDBData[];
extern unsigned char AnimationStanceDBDataNameSC[];
unsigned char BSTScatterTableKernel_SetAt_BShkbHkxDB(__int64, __int64, int, __int64, __int64, __int64);
__int64 BSTSingletonImplicit_QInstance_BShkbHkxDB();
void BSTScatterTableBase_Rehash_BShkbHkxDB(__int64);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(__int64, __int64, int);

void init_registerAnimationStanceDataSingletonDBData(void)
{
    {
        __int64 v1003;
        __int64 v_lh2;
        __int64 v1008;
        __int64 v1017;
        __int64 v1018;
        unsigned int v1019;
        __int64 v1020;
        unsigned int v1034;
        int v_lh1;
        __int64 v1035;
        __int64 v1036;
        __int64 v1037;
        unsigned int v1038;
        __int64 v1039;
        __int64 v1040;
        unsigned char v1045;
        __int64 v1054;
        __int64 v1068;
        __int64 v1069;
        __int64 v1070;
        __int64 v1071;
        unsigned int v1072;
        __int64 v1073;
        unsigned char v1078;
        char v_lh0;
        v1003 = (__int64)((__int64)registerAnimationStanceDataSingletonDBData);
        v_lh2 = (__int64)(v1003);
        v1008 = (__int64)BSTSingletonImplicit_QInstance_BShkbHkxDB();
        v1017 = (__int64)((__int64)(*(__int64*)AnimationStanceDBDataNameSC));
        v1018 = (__int64)((__int64)&v_lh1);
        v1019 = (unsigned int)((unsigned int)0);
        v1020 = (__int64)(v1008 + (__int64)8);
        BSCRC32_GenerateCRC_u_int_u_int64_u_int((__int64)(v1018), (__int64)(v1017), (int)((int)(v1019)));
        v1034 = (unsigned int)(v_lh1);
        v1035 = (__int64)(*(__int64*)((char*)(v1020) + 792));
        v1036 = (__int64)((__int64)&v_lh0);
        v1037 = (__int64)((__int64)AnimationStanceDBDataNameSC);
        v1038 = (unsigned int)(v1034);
        v1039 = (__int64)((__int64)&v_lh2);
        v1040 = (__int64)(v1020);
        v1045 = (unsigned char)BSTScatterTableKernel_SetAt_BShkbHkxDB((__int64)(v1040), (__int64)(v1035), (int)((int)(v1038)), (__int64)(v1037), (__int64)(v1039), (__int64)(v1036));
        if (v1045 == (unsigned char)0) {
            do {
                v1054 = (__int64)(v1020);
                BSTScatterTableBase_Rehash_BShkbHkxDB((__int64)(v1054));
                v1068 = (__int64)(*(__int64*)((char*)(v1020) + 792));
                v1069 = (__int64)((__int64)&v_lh0);
                v1070 = (__int64)((__int64)&v_lh2);
                v1071 = (__int64)((__int64)AnimationStanceDBDataNameSC);
                v1072 = (unsigned int)(v1034);
                v1073 = (__int64)(v1020);
                v1078 = (unsigned char)BSTScatterTableKernel_SetAt_BShkbHkxDB((__int64)(v1073), (__int64)(v1068), (int)((int)(v1072)), (__int64)(v1071), (__int64)(v1070), (__int64)(v1069));
            } while (v1078 == (unsigned char)0);
        }
    }
    __int64 v1087 = (__int64)((__int64)AutoRegisterCreator_vftable_243);
    __int64 v1088 = (__int64)((__int64)atexit_registerAnimationStanceDataSingletonDBData);
    *(__int64*)registerAnimationStanceDataSingletonDBData = (__int64)(v1087);
    atexit((void (*)())v1088);
}
}   // namespace ns_init_registerAnimationStanceDataSingletonDBData
