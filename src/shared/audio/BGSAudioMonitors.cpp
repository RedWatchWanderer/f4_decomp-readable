// Functions of shared/audio/BGSAudioMonitors in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include "Setting.h"
#include <stdlib.h>
#include <math.h>
#include <new>
#include <stdint.h>
#include <intrin.h>

// @f4 0x140832260
namespace ns_BGSAudioMonitors_InitSDM {
extern "C" void* BSAudioManager_QInstance();
extern "C" void* BSAudioManager_QPlatformInstance();
extern "C" int Rumble_AddContinuousRumble(int a, float b);

extern "C" uint8_t bAudioRumbleEnabled_uValue_str;
extern "C" float fSmallRumbleDecayHalflife_uValue_str;
extern "C" float fBigRumbleDecayHalflife_uValue_str;
extern "C" float fSidechainDecayHalflife_uValue_str;
extern "C" int uiSmallRumbleMonitorID;
extern "C" int uiBigRumbleMonitorID;
extern "C" int uiBigRumbleID;
extern "C" int uiSmallRumbleID;
extern "C" int uiSidechainMonitorID;
extern "C" uint8_t bInitialized_2;
extern "C" char smallAmp;
extern "C" char bigAmp;
extern "C" char SidechainMR;

extern "C" void BGSAudioMonitors_InitSDM()
{
    BSAudioManager_QInstance();
    void* obj = BSAudioManager_QPlatformInstance();
    if (bAudioRumbleEnabled_uValue_str != 0) {
        void** vtbl = *reinterpret_cast<void***>(obj);
        int v1 = reinterpret_cast<int(*)(void*, float)>(vtbl[9])(obj, fSmallRumbleDecayHalflife_uValue_str);
        uiSmallRumbleMonitorID = v1;
        void** vtbl2 = *reinterpret_cast<void***>(obj);
        int v2 = reinterpret_cast<int(*)(void*, float)>(vtbl2[9])(obj, fBigRumbleDecayHalflife_uValue_str);
        uiBigRumbleMonitorID = v2;
        uiBigRumbleID = Rumble_AddContinuousRumble(0, 0.0f);
        uiSmallRumbleID = Rumble_AddContinuousRumble(1, 0.0f);
        void** vtbl3 = *reinterpret_cast<void***>(obj);
        reinterpret_cast<void(*)(void*, char*, int)>(vtbl3[11])(obj, &smallAmp, uiSmallRumbleMonitorID);
        void** vtbl4 = *reinterpret_cast<void***>(obj);
        reinterpret_cast<void(*)(void*, char*, int)>(vtbl4[11])(obj, &bigAmp, uiBigRumbleMonitorID);
    }
    void** vtbl5 = *reinterpret_cast<void***>(obj);
    int v3 = reinterpret_cast<int(*)(void*, float)>(vtbl5[9])(obj, fSidechainDecayHalflife_uValue_str);
    uiSidechainMonitorID = v3;
    void** vtbl6 = *reinterpret_cast<void***>(obj);
    reinterpret_cast<void(*)(void*, char*, int)>(vtbl6[11])(obj, &SidechainMR, v3);
    bInitialized_2 = 1;
}
}   // namespace ns_BGSAudioMonitors_InitSDM

// @f4 0x140832340
namespace ns_BGSAudioMonitors_KillSDM {
struct RegistrationContext;
struct ResourceRegistry;

struct RegistryDispatch
{
    void (*otherOperations[10])();
    void (*update)(ResourceRegistry* registry, uint32_t id);
};

struct ResourceRegistry
{
    const RegistryDispatch* dispatch;

    void Update(uint32_t id)
    {
        dispatch->update(this, id);
    }
};

extern bool bInitialized_2;
extern bool bAudioRumbleEnabled_uValue_str;
extern uint32_t uiSmallRumbleMonitorID;
extern uint32_t uiBigRumbleMonitorID;
extern uint32_t uiSidechainMonitorID;

RegistrationContext* BSAudioManager_QInstance();
ResourceRegistry* BSAudioManager_QPlatformInstance();

void BGSAudioMonitors_KillSDM()
{
    if (bInitialized_2)
    {
        BSAudioManager_QInstance();
        ResourceRegistry* registry = BSAudioManager_QPlatformInstance();
        if (bAudioRumbleEnabled_uValue_str)
        {
            registry->Update(uiSmallRumbleMonitorID);
            registry->Update(uiBigRumbleMonitorID);
        }
        registry->Update(uiSidechainMonitorID);
        bInitialized_2 = false;
    }
}
}   // namespace ns_BGSAudioMonitors_KillSDM

// @f4 0x1408323b0
namespace ns_BGSAudioMonitors_Update {
extern bool bInitialized_2;
extern bool bAudioRumbleEnabled_uValue_str;
extern float fAudioRumbleSmallExponent_uValue_str;
extern float fAudioRumbleBigExponent_uValue_str;
extern const float real_3c23d70a;
extern float* smallAmp;
extern float* bigAmp;
extern float* SidechainMR;
extern uint32_t uiSmallRumbleID;
extern uint32_t uiBigRumbleID;

void Rumble_ModifyContinuous(uint32_t category, float volume);
void BGSAudio_UpdateSidechainCompression(float volume);

// Applies the faded volumes for the two categories and the master volume.
void BGSAudioMonitors_Update(float fade) {
    if (bInitialized_2) {
        if (bAudioRumbleEnabled_uValue_str) {
            float first = fAudioRumbleSmallExponent_uValue_str + fade;
            if (!(first > real_3c23d70a)) {
                first = real_3c23d70a;
            }
            float second = fAudioRumbleBigExponent_uValue_str + fade;
            if (!(second > real_3c23d70a)) {
                second = real_3c23d70a;
            }
            Rumble_ModifyContinuous(uiSmallRumbleID, powf(*smallAmp, first));
            Rumble_ModifyContinuous(uiBigRumbleID, powf(*bigAmp, second));
        }
        BGSAudio_UpdateSidechainCompression(*SidechainMR);
    }
}
}   // namespace ns_BGSAudioMonitors_Update

// @f4 0x140832470
namespace ns_BGSAudioMonitors_QAudioRumbleEnabled {
extern uint8_t bAudioRumbleEnabled_uValue_str;

uint32_t BGSAudioMonitors_QAudioRumbleEnabled()
{
    return bAudioRumbleEnabled_uValue_str;
}
}   // namespace ns_BGSAudioMonitors_QAudioRumbleEnabled

// @f4 0x140832480
namespace ns_BGSAudioMonitors_QSmallRumbleMonitor {
extern uint32_t uiSmallRumbleMonitorID;  // a 32-bit setting or counter

// src: reasoned name (one instance of a value getter). Returns the value.
uint32_t BGSAudioMonitors_QSmallRumbleMonitor()
{
    return uiSmallRumbleMonitorID;
}
}   // namespace ns_BGSAudioMonitors_QSmallRumbleMonitor

// @f4 0x140832490
namespace ns_BGSAudioMonitors_QBigRumbleMonitor {
extern uint32_t uiBigRumbleMonitorID;  // a 32-bit setting or counter

// src: reasoned name (one instance of a value getter). Returns the value.
uint32_t BGSAudioMonitors_QBigRumbleMonitor()
{
    return uiBigRumbleMonitorID;
}
}   // namespace ns_BGSAudioMonitors_QBigRumbleMonitor

// @f4 0x1408324a0
namespace ns_BGSAudioMonitors_QSidechainMonitor {
extern uint32_t uiSidechainMonitorID;  // a 32-bit setting or counter

// src: reasoned name (one instance of a value getter). Returns the value.
uint32_t BGSAudioMonitors_QSidechainMonitor()
{
    return uiSidechainMonitorID;
}
}   // namespace ns_BGSAudioMonitors_QSidechainMonitor

// @f4 0x1408324b0
namespace ns_BGSAudioMonitors_QSmallRumbleLevel {
struct Settings
{
    float value; // 0x00
};

extern Settings* smallAmp;

// Returns the setting.
float BGSAudioMonitors_QSmallRumbleLevel()
{
    return smallAmp->value;
}
}   // namespace ns_BGSAudioMonitors_QSmallRumbleLevel

// @f4 0x1408324d0
namespace ns_BGSAudioMonitors_QBigRumbleLevel {
struct Settings
{
    float value; // 0x00
};

extern Settings* bigAmp;

// Returns the setting.
float BGSAudioMonitors_QBigRumbleLevel()
{
    return bigAmp->value;
}
}   // namespace ns_BGSAudioMonitors_QBigRumbleLevel

// @f4 0x1408324f0
namespace ns_BGSAudioMonitors_QSidechainLevel {
struct Settings
{
    float value; // 0x00
};

extern Settings* SidechainMR;

// Returns the setting.
float BGSAudioMonitors_QSidechainLevel()
{
    return SidechainMR->value;
}
}   // namespace ns_BGSAudioMonitors_QSidechainLevel

// @f4 0x140832500
namespace ns_BSAudioMonitor_Receiver_QAmplitude {
struct PointerAtStart {
  float *pointer;
};

float BSAudioMonitor_Receiver_QAmplitude(const PointerAtStart *object) { return *object->pointer; }
}   // namespace ns_BSAudioMonitor_Receiver_QAmplitude

// @f4 0x142a6dc20
namespace ns_init_SidechainMR {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern uint64_t BSAudioMonitor_Receiver_NoMonitor;
extern uint64_t SidechainMR;

void init_SidechainMR()
{
    SidechainMR = BSAudioMonitor_Receiver_NoMonitor;
}
}   // namespace ns_init_SidechainMR

// @f4 0x142a6dc30
namespace ns_init_bAudioRumbleEnabled {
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
extern Setting bAudioRumbleEnabled_2;   // INISetting "bAudioRumbleEnabled:Audio"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bAudioRumbleEnabled();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bAudioRumbleEnabled:Audio": registers it with the INISettingCollection.
// src: STRING "bAudioRumbleEnabled:Audio" (the key of the setting at bAudioRumbleEnabled_2)
void InitINISetting_bAudioRumbleEnabled_Audio()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bAudioRumbleEnabled_2);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_bAudioRumbleEnabled);
}
}   // namespace ns_init_bAudioRumbleEnabled

// @f4 0x142a6dc90
namespace ns_init_bigAmp {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern void* BSAudioMonitor_Receiver_NoMonitor;
extern void* bigAmp;

void init_bigAmp()
{
    bigAmp = BSAudioMonitor_Receiver_NoMonitor;
}
}   // namespace ns_init_bigAmp

// @f4 0x142a6ded0
namespace ns_init_smallAmp {
extern uint64_t BSAudioMonitor_Receiver_NoMonitor;
extern uint64_t smallAmp;

void init_smallAmp()
{
    smallAmp = BSAudioMonitor_Receiver_NoMonitor;
}
}   // namespace ns_init_smallAmp

// @f4 0x142bc3340
namespace ns_atexit_bAudioRumbleEnabled {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "bAudioRumbleEnabled:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *bAudioRumbleEnabled_2;

void SettingDestructor_bAudioRumbleEnabled_Audio()
{
    bAudioRumbleEnabled_2 = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&bAudioRumbleEnabled_2);

    Setting_dtor(&bAudioRumbleEnabled_2);
}
}   // namespace ns_atexit_bAudioRumbleEnabled

// @f4 0x142bc3380
namespace ns_atexit_fAudioRumbleBigExponent {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "fAudioRumbleBigExponent:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *fAudioRumbleBigExponent_2;

void SettingDestructor_fAudioRumbleBigExponent_Audio()
{
    fAudioRumbleBigExponent_2 = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&fAudioRumbleBigExponent_2);

    Setting_dtor(&fAudioRumbleBigExponent_2);
}
}   // namespace ns_atexit_fAudioRumbleBigExponent

// @f4 0x142bc33c0
namespace ns_atexit_fAudioRumbleSmallExponent {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "fAudioRumbleSmallExponent:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *fAudioRumbleSmallExponent_2;

void SettingDestructor_fAudioRumbleSmallExponent_Audio()
{
    fAudioRumbleSmallExponent_2 = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&fAudioRumbleSmallExponent_2);

    Setting_dtor(&fAudioRumbleSmallExponent_2);
}
}   // namespace ns_atexit_fAudioRumbleSmallExponent

// @f4 0x142bc3400
namespace ns_atexit_fBigRumbleDecayHalflife {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "fBigRumbleDecayHalflife:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *fBigRumbleDecayHalflife_2;

void SettingDestructor_fBigRumbleDecayHalflife_Audio()
{
    fBigRumbleDecayHalflife_2 = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&fBigRumbleDecayHalflife_2);

    Setting_dtor(&fBigRumbleDecayHalflife_2);
}
}   // namespace ns_atexit_fBigRumbleDecayHalflife

// @f4 0x142bc3440
namespace ns_atexit_fSidechainDecayHalflife {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "fSidechainDecayHalflife:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *fSidechainDecayHalflife_2;

void SettingDestructor_fSidechainDecayHalflife_Audio()
{
    fSidechainDecayHalflife_2 = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&fSidechainDecayHalflife_2);

    Setting_dtor(&fSidechainDecayHalflife_2);
}
}   // namespace ns_atexit_fSidechainDecayHalflife

// @f4 0x142bc3480
namespace ns_atexit_fSmallRumbleDecayHalflife {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "fSmallRumbleDecayHalflife:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *fSmallRumbleDecayHalflife_2;

void SettingDestructor_fSmallRumbleDecayHalflife_Audio()
{
    fSmallRumbleDecayHalflife_2 = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&fSmallRumbleDecayHalflife_2);

    Setting_dtor(&fSmallRumbleDecayHalflife_2);
}
}   // namespace ns_atexit_fSmallRumbleDecayHalflife
