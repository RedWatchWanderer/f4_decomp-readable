// Functions of bsanimation/BShkbHkxDB in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <windows.h>

// @f4 0x142adf6f0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BShkbHkxDB {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BShkbHkxDB();

void init_BSResource_StreamerTraits_MaxKeyValue_BShkbHkxDB()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BShkbHkxDB);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BShkbHkxDB

// @f4 0x142adf700
namespace ns_init_DEG_15_BShkbHkxDB {
extern float DEG_1_BShkbHkxDB;
extern float DEG_15_BShkbHkxDB;

// Derives one global setting from another at startup.
void init_DEG_15_BShkbHkxDB()
{
    DEG_15_BShkbHkxDB = DEG_1_BShkbHkxDB * 15.0f;
}
}   // namespace ns_init_DEG_15_BShkbHkxDB

// @f4 0x142adf720
namespace ns_init_DEG_1_BShkbHkxDB {
extern float DEG_TO_RAD_BShkbHkxDB;
extern float DEG_1_BShkbHkxDB;

void init_DEG_1_BShkbHkxDB()
{
    DEG_1_BShkbHkxDB = DEG_TO_RAD_BShkbHkxDB;
}
}   // namespace ns_init_DEG_1_BShkbHkxDB

// @f4 0x142adf740
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BShkbHkxDB {
extern unsigned char EmptyIdentifierSC_BShkbHkxDB[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BShkbHkxDB()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_BShkbHkxDB, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BShkbHkxDB

// @f4 0x142adf750
namespace ns_init_HktExtensionSC {
class BSFixedString;

extern BSFixedString HktExtensionSC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_HktExtensionSC();
extern int atexit_atonexit(void (*cleanup)());

void init_HktExtensionSC()
{
    BSFixedString_ctor_char(&HktExtensionSC, ".hkt");
    atexit_atonexit(atexit_HktExtensionSC);
}
}   // namespace ns_init_HktExtensionSC

// @f4 0x142adf780
namespace ns_init_BShkbHkxDB_HktID {
extern unsigned char HktExtensionSC[];
extern unsigned char HktID_BShkbHkxDB[];

void* BSFixedString_QString(void*);
void BSResource_ID_ctor_char(void*, void*);

void init_BShkbHkxDB_HktID()
{
    BSResource_ID_ctor_char(HktID_BShkbHkxDB, BSFixedString_QString(HktExtensionSC));
}
}   // namespace ns_init_BShkbHkxDB_HktID

// @f4 0x142adf7b0
namespace ns_init_HkxExtensionSC {
class BSFixedString;

extern BSFixedString HkxExtensionSC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_HkxExtensionSC();
extern int atexit_atonexit(void (*cleanup)());

void init_HkxExtensionSC()
{
    BSFixedString_ctor_char(&HkxExtensionSC, ".hkx");
    atexit_atonexit(atexit_HkxExtensionSC);
}
}   // namespace ns_init_HkxExtensionSC

// @f4 0x142adf7e0
namespace ns_init_BShkbHkxDB_HkxID {
extern unsigned char HkxExtensionSC[];
extern unsigned char HkxID_BShkbHkxDB[];

void* BSFixedString_QString(void*);
void BSResource_ID_ctor_char(void*, void*);

void init_BShkbHkxDB_HkxID()
{
    BSResource_ID_ctor_char(HkxID_BShkbHkxDB, BSFixedString_QString(HkxExtensionSC));
}
}   // namespace ns_init_BShkbHkxDB_HkxID

// @f4 0x142adf810
namespace ns_init_ProjecthkxDBDataName {
class BSFixedString;
extern BSFixedString ProjecthkxDBDataName_BShkbHkxDB;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_ProjecthkxDBDataName();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "ProjecthkxDBData" string literal.
void InitializeProjecthkxDBDataFixedString()
{
    BSFixedString_ctor_char(&ProjecthkxDBDataName_BShkbHkxDB, "ProjecthkxDBData");
    atexit_atonexit(atexit_ProjecthkxDBDataName);
}
}   // namespace ns_init_ProjecthkxDBDataName

// @f4 0x142adf840
namespace ns_init_TxtExtensionSC {
class BSFixedString;

extern BSFixedString TxtExtensionSC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_TxtExtensionSC();
extern int atexit_atonexit(void (*cleanup)());

void init_TxtExtensionSC()
{
    BSFixedString_ctor_char(&TxtExtensionSC, ".txt");
    atexit_atonexit(atexit_TxtExtensionSC);
}
}   // namespace ns_init_TxtExtensionSC

// @f4 0x142adf870
namespace ns_init_BShkbHkxDB_TxtID {
extern unsigned char TxtExtensionSC[];
extern unsigned char TxtID[];

void* BSFixedString_QString(void*);
void BSResource_ID_ctor_char(void*, void*);

void init_BShkbHkxDB_TxtID()
{
    BSResource_ID_ctor_char(TxtID, BSFixedString_QString(TxtExtensionSC));
}
}   // namespace ns_init_BShkbHkxDB_TxtID

// @f4 0x142adf8a0
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BShkbHkxDB {
extern float DEG_15_BShkbHkxDB;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BShkbHkxDB;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BShkbHkxDB()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BShkbHkxDB = DEG_15_BShkbHkxDB;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BShkbHkxDB

// @f4 0x142adf8c0
namespace ns_init_hkxDBDataName {
class BSFixedString;
extern BSFixedString hkxDBDataName_BShkbHkxDB;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_hkxDBDataName();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "hkxDBData" string literal.
void InitializeHkxDBDataFixedString()
{
    BSFixedString_ctor_char(&hkxDBDataName_BShkbHkxDB, "hkxDBData");
    atexit_atonexit(atexit_hkxDBDataName);
}
}   // namespace ns_init_hkxDBDataName

// @f4 0x142adf8f0
namespace ns_init_registerProjectDBData {
extern unsigned char atexit_registerProjectDBData[];
extern unsigned char AutoRegisterCreator_vftable_240[];
extern unsigned char registerProjectDBData[];
extern unsigned char ProjecthkxDBDataName_BShkbHkxDB[];
unsigned char BSTScatterTableKernel_SetAt_BShkbHkxDB(__int64, __int64, int, __int64, __int64, __int64);
__int64 BSTSingletonImplicit_QInstance_BShkbHkxDB();
void BSTScatterTableBase_Rehash_BShkbHkxDB(__int64);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(__int64, __int64, int);

void init_registerProjectDBData(void)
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
        v1003 = (__int64)((__int64)registerProjectDBData);
        v_lh2 = (__int64)(v1003);
        v1008 = (__int64)BSTSingletonImplicit_QInstance_BShkbHkxDB();
        v1017 = (__int64)((__int64)(*(__int64*)ProjecthkxDBDataName_BShkbHkxDB));
        v1018 = (__int64)((__int64)&v_lh1);
        v1019 = (unsigned int)((unsigned int)0);
        v1020 = (__int64)(v1008 + (__int64)8);
        BSCRC32_GenerateCRC_u_int_u_int64_u_int((__int64)(v1018), (__int64)(v1017), (int)((int)(v1019)));
        v1034 = (unsigned int)(v_lh1);
        v1035 = (__int64)(*(__int64*)((char*)(v1020) + 792));
        v1036 = (__int64)((__int64)&v_lh0);
        v1037 = (__int64)((__int64)ProjecthkxDBDataName_BShkbHkxDB);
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
                v1071 = (__int64)((__int64)ProjecthkxDBDataName_BShkbHkxDB);
                v1072 = (unsigned int)(v1034);
                v1073 = (__int64)(v1020);
                v1078 = (unsigned char)BSTScatterTableKernel_SetAt_BShkbHkxDB((__int64)(v1073), (__int64)(v1068), (int)((int)(v1072)), (__int64)(v1071), (__int64)(v1070), (__int64)(v1069));
            } while (v1078 == (unsigned char)0);
        }
    }
    __int64 v1087 = (__int64)((__int64)AutoRegisterCreator_vftable_240);
    __int64 v1088 = (__int64)((__int64)atexit_registerProjectDBData);
    *(__int64*)registerProjectDBData = (__int64)(v1087);
    atexit((void (*)())v1088);
}
}   // namespace ns_init_registerProjectDBData

// @f4 0x142adf9c0
namespace ns_init_registerhkxDBData {
extern unsigned char atexit_registerhkxDBData[];
extern unsigned char AutoRegisterCreator_vftable_239[];
extern unsigned char registerhkxDBData[];
extern unsigned char hkxDBDataName_BShkbHkxDB[];
unsigned char BSTScatterTableKernel_SetAt_BShkbHkxDB(__int64, __int64, int, __int64, __int64, __int64);
__int64 BSTSingletonImplicit_QInstance_BShkbHkxDB();
void BSTScatterTableBase_Rehash_BShkbHkxDB(__int64);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(__int64, __int64, int);

void init_registerhkxDBData(void)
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
        v1003 = (__int64)((__int64)registerhkxDBData);
        v_lh2 = (__int64)(v1003);
        v1008 = (__int64)BSTSingletonImplicit_QInstance_BShkbHkxDB();
        v1017 = (__int64)((__int64)(*(__int64*)hkxDBDataName_BShkbHkxDB));
        v1018 = (__int64)((__int64)&v_lh1);
        v1019 = (unsigned int)((unsigned int)0);
        v1020 = (__int64)(v1008 + (__int64)8);
        BSCRC32_GenerateCRC_u_int_u_int64_u_int((__int64)(v1018), (__int64)(v1017), (int)((int)(v1019)));
        v1034 = (unsigned int)(v_lh1);
        v1035 = (__int64)(*(__int64*)((char*)(v1020) + 792));
        v1036 = (__int64)((__int64)&v_lh0);
        v1037 = (__int64)((__int64)hkxDBDataName_BShkbHkxDB);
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
                v1071 = (__int64)((__int64)hkxDBDataName_BShkbHkxDB);
                v1072 = (unsigned int)(v1034);
                v1073 = (__int64)(v1020);
                v1078 = (unsigned char)BSTScatterTableKernel_SetAt_BShkbHkxDB((__int64)(v1073), (__int64)(v1068), (int)((int)(v1072)), (__int64)(v1071), (__int64)(v1070), (__int64)(v1069));
            } while (v1078 == (unsigned char)0);
        }
    }
    __int64 v1087 = (__int64)((__int64)AutoRegisterCreator_vftable_239);
    __int64 v1088 = (__int64)((__int64)atexit_registerhkxDBData);
    *(__int64*)registerhkxDBData = (__int64)(v1087);
    atexit((void (*)())v1088);
}
}   // namespace ns_init_registerhkxDBData
