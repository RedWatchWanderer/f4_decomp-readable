// Functions of bsanimation/BShkbAnimationGraph in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <locale.h>
#include <windows.h>

// @f4 0x142ae00c0
namespace ns_init_BShkbAnimationGraph_GraphTypeName {
class BSFixedString;
extern BSFixedString BShkbAnimationGraph_GraphTypeName;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BShkbAnimationGraph_GraphTypeName();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "BShkbAnimationGraph" string literal.
void InitializeBShkbAnimationGraphFixedString()
{
    BSFixedString_ctor_char(&BShkbAnimationGraph_GraphTypeName, "BShkbAnimationGraph");
    atexit_atonexit(atexit_BShkbAnimationGraph_GraphTypeName);
}
}   // namespace ns_init_BShkbAnimationGraph_GraphTypeName

// @f4 0x142ae0100
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BShkbAnimationGraph {
extern unsigned char EmptyIdentifierSC_BShkbAnimationGraph[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BShkbAnimationGraph()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_BShkbAnimationGraph, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BShkbAnimationGraph

// @f4 0x142ae0110
namespace ns_init_NoMoreVariablesNameSC {
class BSFixedString;

extern BSFixedString NoMoreVariablesNameSC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_NoMoreVariablesNameSC();
extern int atexit_atonexit(void (*cleanup)());

void init_NoMoreVariablesNameSC()
{
    BSFixedString_ctor_char(&NoMoreVariablesNameSC, "$-NoMoreVariables-$");
    atexit_atonexit(atexit_NoMoreVariablesNameSC);
}
}   // namespace ns_init_NoMoreVariablesNameSC

// @f4 0x142ae0140
namespace ns_init_StateIDVariableNameSC {
class BSFixedString;
extern BSFixedString StateIDVariableNameSC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_StateIDVariableNameSC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "iState" string literal.
void InitializeIStateFixedString()
{
    BSFixedString_ctor_char(&StateIDVariableNameSC, "iState");
    atexit_atonexit(atexit_StateIDVariableNameSC);
}
}   // namespace ns_init_StateIDVariableNameSC

// @f4 0x142ae0170
namespace ns_init_bAlwaysSaveAllInfoS {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bAlwaysSaveAllInfoS;   // INISetting "bAlwaysSaveAllInfo:Animation"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bAlwaysSaveAllInfoS();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bAlwaysSaveAllInfo:Animation": registers it with the INISettingCollection.
// src: STRING "bAlwaysSaveAllInfo:Animation" (the key of the setting at bAlwaysSaveAllInfoS)
void InitINISetting_bAlwaysSaveAllInfo_Animation()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bAlwaysSaveAllInfoS);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_bAlwaysSaveAllInfoS);
}
}   // namespace ns_init_bAlwaysSaveAllInfoS

// @f4 0x142ae01d0
namespace ns_init_bDrawAnimPoseInVDB {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bDrawAnimPoseInVDB_2;   // INISetting "bDrawAnimPoseInVDB:Animation"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bDrawAnimPoseInVDB();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDrawAnimPoseInVDB:Animation": registers it with the INISettingCollection.
// src: STRING "bDrawAnimPoseInVDB:Animation" (the key of the setting at bDrawAnimPoseInVDB_2)
void InitINISetting_bDrawAnimPoseInVDB_Animation()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bDrawAnimPoseInVDB_2);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_bDrawAnimPoseInVDB);
}
}   // namespace ns_init_bDrawAnimPoseInVDB

// @f4 0x142ae0230
namespace ns_init_bDrawRagdollPoseInVDB {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bDrawRagdollPoseInVDB_2;   // INISetting "bDrawRagdollPoseInVDB:Animation"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bDrawRagdollPoseInVDB();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDrawRagdollPoseInVDB:Animation": registers it with the INISettingCollection.
// src: STRING "bDrawRagdollPoseInVDB:Animation" (the key of the setting at bDrawRagdollPoseInVDB_2)
void InitINISetting_bDrawRagdollPoseInVDB_Animation()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bDrawRagdollPoseInVDB_2);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_bDrawRagdollPoseInVDB);
}
}   // namespace ns_init_bDrawRagdollPoseInVDB

// @f4 0x142ae0290
namespace ns_init_bDriveRagdollWithGraphS {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bDriveRagdollWithGraphS;   // INISetting "bDriveRagdollWithGraph:Animation"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bDriveRagdollWithGraphS();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDriveRagdollWithGraph:Animation": registers it with the INISettingCollection.
// src: STRING "bDriveRagdollWithGraph:Animation" (the key of the setting at bDriveRagdollWithGraphS)
void InitINISetting_bDriveRagdollWithGraph_Animation()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bDriveRagdollWithGraphS);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_bDriveRagdollWithGraphS);
}
}   // namespace ns_init_bDriveRagdollWithGraphS

// @f4 0x142ae02f0
namespace ns_init_bFootIKS {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bFootIKS;   // INISetting "bFootIK:Animation"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bFootIKS();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bFootIK:Animation": registers it with the INISettingCollection.
// src: STRING "bFootIK:Animation" (the key of the setting at bFootIKS)
void InitINISetting_bFootIK_Animation()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bFootIKS);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_bFootIKS);
}
}   // namespace ns_init_bFootIKS

// @f4 0x142ae0350
namespace ns_init_bHandIKS {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bHandIKS;   // INISetting "bHandIK:Animation"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bHandIKS();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bHandIK:Animation": registers it with the INISettingCollection.
// src: STRING "bHandIK:Animation" (the key of the setting at bHandIKS)
void InitINISetting_bHandIK_Animation()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bHandIKS);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_bHandIKS);
}
}   // namespace ns_init_bHandIKS

// @f4 0x142ae05e0
namespace ns_init_bhkConvert_fBS2HkScaleSC_BShkbAnimationGraph {
extern float fHk2BSScaleSC_BShkbAnimationGraph;
extern float fBS2HkScaleSC_BShkbAnimationGraph;

void init_bhkConvert_fBS2HkScaleSC_BShkbAnimationGraph()
{
    fBS2HkScaleSC_BShkbAnimationGraph = 1.0f / fHk2BSScaleSC_BShkbAnimationGraph;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BShkbAnimationGraph

// @f4 0x142ae0670
namespace ns_init_fminDynamicMotionLinVelSqrSC {
extern __m128 minDynamicMotionLinVelSC;
extern float fminDynamicMotionLinVelSqrSC;

// Stores the squared length of the xyz part of the vector at 0x145b02e60.
void init_fminDynamicMotionLinVelSqrSC()
{
    __m128 v = minDynamicMotionLinVelSC;
    v = _mm_mul_ps(v, v);
    __m128 sum = _mm_add_ps(_mm_shuffle_ps(v, v, 0x55), _mm_shuffle_ps(v, v, 0));
    sum = _mm_add_ps(sum, _mm_shuffle_ps(v, v, 0xAA));
    _mm_store_ss(&fminDynamicMotionLinVelSqrSC, sum);
}
}   // namespace ns_init_fminDynamicMotionLinVelSqrSC

// @f4 0x142ae06a0
namespace ns_init_minDynamicMotionLinVelSC {
extern __m128 xmm_000000003f0000000000000000000000;
extern __m128 minDynamicMotionLinVelSC;

// src: REASONED; Copies the static scalar value.
void init_minDynamicMotionLinVelSC() {
    minDynamicMotionLinVelSC = xmm_000000003f0000000000000000000000;
}
}   // namespace ns_init_minDynamicMotionLinVelSC

// @f4 0x142ae06b0
namespace ns_init_registerBShkbAnimationGraphLoadScrapper {
extern unsigned char atexit_registerBShkbAnimationGraphLoadScrapper[];
extern unsigned char registerBShkbAnimationGraphLoadScrapper[];
extern unsigned char BShkbAnimationGraph_GraphTypeName[];
__int64 BSTSingletonImplicit_QInstance_BSAnimationGraphManager();
unsigned char BSTScatterTableKernel_SetAt_BShkbAnimationGraph_4(__int64, __int64, int, __int64, __int64, __int64);
void BSTScatterTableBase_Rehash_BShkbAnimationGraph_4(__int64);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(__int64, __int64, int);
void atexit_atonexit(__int64);

void init_registerBShkbAnimationGraphLoadScrapper(void)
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
        v1003 = (__int64)((__int64)registerBShkbAnimationGraphLoadScrapper);
        v_lh2 = (__int64)(v1003);
        v1008 = (__int64)BSTSingletonImplicit_QInstance_BSAnimationGraphManager();
        v1017 = (__int64)((__int64)(*(__int64*)BShkbAnimationGraph_GraphTypeName));
        v1018 = (__int64)((__int64)&v_lh1);
        v1019 = (unsigned int)((unsigned int)0);
        v1020 = (__int64)(v1008 + (__int64)8);
        BSCRC32_GenerateCRC_u_int_u_int64_u_int((__int64)(v1018), (__int64)(v1017), (int)((int)(v1019)));
        v1034 = (unsigned int)(v_lh1);
        v1035 = (__int64)(*(__int64*)((char*)(v1020) + 216));
        v1036 = (__int64)((__int64)&v_lh0);
        v1037 = (__int64)((__int64)BShkbAnimationGraph_GraphTypeName);
        v1038 = (unsigned int)(v1034);
        v1039 = (__int64)((__int64)&v_lh2);
        v1040 = (__int64)(v1020);
        v1045 = (unsigned char)BSTScatterTableKernel_SetAt_BShkbAnimationGraph_4((__int64)(v1040), (__int64)(v1035), (int)((int)(v1038)), (__int64)(v1037), (__int64)(v1039), (__int64)(v1036));
        if (v1045 == (unsigned char)0) {
            do {
                v1054 = (__int64)(v1020);
                BSTScatterTableBase_Rehash_BShkbAnimationGraph_4((__int64)(v1054));
                v1068 = (__int64)(*(__int64*)((char*)(v1020) + 216));
                v1069 = (__int64)((__int64)&v_lh0);
                v1070 = (__int64)((__int64)&v_lh2);
                v1071 = (__int64)((__int64)BShkbAnimationGraph_GraphTypeName);
                v1072 = (unsigned int)(v1034);
                v1073 = (__int64)(v1020);
                v1078 = (unsigned char)BSTScatterTableKernel_SetAt_BShkbAnimationGraph_4((__int64)(v1073), (__int64)(v1068), (int)((int)(v1072)), (__int64)(v1071), (__int64)(v1070), (__int64)(v1069));
            } while (v1078 == (unsigned char)0);
        }
    }
    __int64 v1087 = (__int64)((__int64)atexit_registerBShkbAnimationGraphLoadScrapper);
    return atexit_atonexit((__int64)(v1087));
}
}   // namespace ns_init_registerBShkbAnimationGraphLoadScrapper

// @f4 0x142ae0770
namespace ns_init_s_stepListener {
struct GlobalObject;
extern GlobalObject s_stepListener;
void GraphPhysicsStepListener_ctor(GlobalObject* object);
void atexit_s_stepListener();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_s_stepListener()
{
    GraphPhysicsStepListener_ctor(&s_stepListener);
    return atexit_atonexit(atexit_s_stepListener);
}
}   // namespace ns_init_s_stepListener

// @f4 0x142ae0790
namespace ns_init_bhkConvert_vBS2HkScaleSC_BShkbAnimationGraph {
extern float fBS2HkScaleSC_BShkbAnimationGraph;
extern float vBS2HkScaleSC_BShkbAnimationGraph;
extern float vBS2HkScaleSC_m128_f32_1_BShkbAnimationGraph;
extern float vBS2HkScaleSC_m128_f32_2_BShkbAnimationGraph;

void init_bhkConvert_vBS2HkScaleSC_BShkbAnimationGraph()
{
	vBS2HkScaleSC_BShkbAnimationGraph = fBS2HkScaleSC_BShkbAnimationGraph;
	vBS2HkScaleSC_m128_f32_1_BShkbAnimationGraph = fBS2HkScaleSC_BShkbAnimationGraph;
	vBS2HkScaleSC_m128_f32_2_BShkbAnimationGraph = fBS2HkScaleSC_BShkbAnimationGraph;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BShkbAnimationGraph
