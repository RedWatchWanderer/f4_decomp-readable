// Functions of bsanimation/AnimationSpeedInformationSingleton in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <locale.h>
#include <windows.h>

// @f4 0x142ae07c0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AnimationSpeedInformationSingleton {
void atexit_BSResource_StreamerTraits_MaxKeyValue_AnimationSpeedInformationSingleton();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_AnimationSpeedInformationSingleton()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_AnimationSpeedInformationSingleton);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AnimationSpeedInformationSingleton

// @f4 0x142ae07d0
namespace ns_init_AnimationSpeedInformationDBDataNameSC {
class BSFixedString;
extern BSFixedString AnimationSpeedInformationDBDataNameSC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_AnimationSpeedInformationDBDataNameSC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "AnimationSpeedInformationDBData" string literal.
void InitializeAnimationSpeedInformationDBDataFixedString()
{
    BSFixedString_ctor_char(&AnimationSpeedInformationDBDataNameSC, "AnimationSpeedInformationDBData");
    atexit_atonexit(atexit_AnimationSpeedInformationDBDataNameSC);
}
}   // namespace ns_init_AnimationSpeedInformationDBDataNameSC

// @f4 0x142ae0800
namespace ns_init_DEG_15_AnimationSpeedInformationSingleton {
extern float DEG_1_AnimationSpeedInformationSingleton;
extern float DEG_15_AnimationSpeedInformationSingleton;

// Derives one global setting from another at startup.
void init_DEG_15_AnimationSpeedInformationSingleton()
{
    DEG_15_AnimationSpeedInformationSingleton = DEG_1_AnimationSpeedInformationSingleton * 15.0f;
}
}   // namespace ns_init_DEG_15_AnimationSpeedInformationSingleton

// @f4 0x142ae0820
namespace ns_init_DEG_1_AnimationSpeedInformationSingleton {
extern float DEG_TO_RAD_AnimationSpeedInformationSingleton;
extern float DEG_1_AnimationSpeedInformationSingleton;

void init_DEG_1_AnimationSpeedInformationSingleton()
{
    DEG_1_AnimationSpeedInformationSingleton = DEG_TO_RAD_AnimationSpeedInformationSingleton;
}
}   // namespace ns_init_DEG_1_AnimationSpeedInformationSingleton

// @f4 0x142ae0840
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_AnimationSpeedInformationSingleton {
extern unsigned char EmptyIdentifierSC_AnimationSpeedInformationSingleton[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_AnimationSpeedInformationSingleton()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_AnimationSpeedInformationSingleton, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_AnimationSpeedInformationSingleton

// @f4 0x142ae0850
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_AnimationSpeedInformationSingleton {
extern float DEG_15_AnimationSpeedInformationSingleton;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_AnimationSpeedInformationSingleton;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_AnimationSpeedInformationSingleton()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_AnimationSpeedInformationSingleton = DEG_15_AnimationSpeedInformationSingleton;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_AnimationSpeedInformationSingleton

// @f4 0x142ae0870
namespace ns_init_registerAnimationSpeedInformationDBData {
extern unsigned char atexit_registerAnimationSpeedInformationDBData[];
extern unsigned char AutoRegisterCreator_vftable_242[];
extern unsigned char registerAnimationSpeedInformationDBData[];
extern unsigned char AnimationSpeedInformationDBDataNameSC[];
unsigned char BSTScatterTableKernel_SetAt_BShkbHkxDB(__int64, __int64, int, __int64, __int64, __int64);
__int64 BSTSingletonImplicit_QInstance_BShkbHkxDB();
void BSTScatterTableBase_Rehash_BShkbHkxDB(__int64);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(__int64, __int64, int);

void init_registerAnimationSpeedInformationDBData(void)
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
        v1003 = (__int64)((__int64)registerAnimationSpeedInformationDBData);
        v_lh2 = (__int64)(v1003);
        v1008 = (__int64)BSTSingletonImplicit_QInstance_BShkbHkxDB();
        v1017 = (__int64)((__int64)(*(__int64*)AnimationSpeedInformationDBDataNameSC));
        v1018 = (__int64)((__int64)&v_lh1);
        v1019 = (unsigned int)((unsigned int)0);
        v1020 = (__int64)(v1008 + (__int64)8);
        BSCRC32_GenerateCRC_u_int_u_int64_u_int((__int64)(v1018), (__int64)(v1017), (int)((int)(v1019)));
        v1034 = (unsigned int)(v_lh1);
        v1035 = (__int64)(*(__int64*)((char*)(v1020) + 792));
        v1036 = (__int64)((__int64)&v_lh0);
        v1037 = (__int64)((__int64)AnimationSpeedInformationDBDataNameSC);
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
                v1071 = (__int64)((__int64)AnimationSpeedInformationDBDataNameSC);
                v1072 = (unsigned int)(v1034);
                v1073 = (__int64)(v1020);
                v1078 = (unsigned char)BSTScatterTableKernel_SetAt_BShkbHkxDB((__int64)(v1073), (__int64)(v1068), (int)((int)(v1072)), (__int64)(v1071), (__int64)(v1070), (__int64)(v1069));
            } while (v1078 == (unsigned char)0);
        }
    }
    __int64 v1087 = (__int64)((__int64)AutoRegisterCreator_vftable_242);
    __int64 v1088 = (__int64)((__int64)atexit_registerAnimationSpeedInformationDBData);
    *(__int64*)registerAnimationSpeedInformationDBData = (__int64)(v1087);
    atexit((void (*)())v1088);
}
}   // namespace ns_init_registerAnimationSpeedInformationDBData
