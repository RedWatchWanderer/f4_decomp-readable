// Functions of bsplatform/BSBNetEnvironment in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include "Setting.h"
#include <stdlib.h>
#include "shared/SettingLifetime.h"
#include "layout/BSPlatform_BSBNetEnvironment.h"
#include "layout/BSStringT_char_DynamicMemoryManagementPol.h"

// @f4 0x1425b1cf0  bsplatform/BSBNetEnvironment.cpp:227
// src: REASONED initializes the selected object fields to their observed default values.
layout::BSPlatform_BSBNetEnvironment* InitializeFields0And8And10And18And20And28And30And38And40And44And48And4CAnd50And58And60And68(layout::BSPlatform_BSBNetEnvironment* fields) {
    fields->eEnvironment = 0;
    fields->sBeamKey.pString = 0;
    fields->sBeamKey.sLen = 0;
    fields->sBeamKey.sMaxLen = 0;
    fields->sOAuthId.pString = 0;
    fields->sOAuthId.sLen = 0;
    fields->sOAuthId.sMaxLen = 0;
    fields->iEntitlementsProductId = 0;
    fields->iMotdProductId = 0;
    fields->sLoggingKey.pString = 0;
    fields->sLoggingKey.sLen = 0;
    fields->sLoggingKey.sMaxLen = 0;
    fields->iLoggingProductId = 0;
    fields->bEnableLogging = false;
    fields->iMinHttpResonseStatusToLog = 0;
    fields->bEnableEventLogging = false;
    fields->bIsLiveEventLogging = false;
    fields->sAccountsURL.pString = 0;
    fields->sAccountsURL.sLen = 0;
    fields->sAccountsURL.sMaxLen = 0;
    fields->sModsURL.pString = 0;
    fields->sModsURL.sLen = 0;
    fields->sModsURL.sMaxLen = 0;
    return fields;
}

// @f4 0x1425b1d40  bsplatform/BSBNetEnvironment.cpp:238
namespace BSPlatform {
struct BSBNetEnvironment;
}
void BSPlatform_BSBNetEnvironment_SetToProduction(BSPlatform::BSBNetEnvironment *, bool);
void BSPlatform_BSBNetEnvironment_SetToDevelopment(BSPlatform::BSBNetEnvironment *, bool);
void BSPlatform_BSBNetEnvironment_SetToTesting(BSPlatform::BSBNetEnvironment *, bool);
void BSPlatform_BSBNetEnvironment_SetToIntegration(BSPlatform::BSBNetEnvironment *, bool);
void BSPlatform_BSBNetEnvironment_SetToStaging(BSPlatform::BSBNetEnvironment *, bool);
void BSPlatform_BSBNetEnvironment_SetToCertification(BSPlatform::BSBNetEnvironment *, bool);
void BSPlatform_BSBNetEnvironment_ApplyINIOverrides(BSPlatform::BSBNetEnvironment *);

void BSPlatform_BSBNetEnvironment_SetEnvironment(BSPlatform::BSBNetEnvironment *configuration, const char *apEnvironment,
                   bool abAllowINIOverrides, bool abEditor, int aiIssuerId) {
  if (_stricmp(apEnvironment, "Auto") == 0)
    BSPlatform_BSBNetEnvironment_SetToProduction(configuration, abEditor);
  else if (_stricmp(apEnvironment, "Dev") == 0 || _stricmp(apEnvironment, "Development") == 0 ||
           _stricmp(apEnvironment, "Sandbox") == 0)
    BSPlatform_BSBNetEnvironment_SetToDevelopment(configuration, abEditor);
  else if (_stricmp(apEnvironment, "Test") == 0 || _stricmp(apEnvironment, "Testing") == 0 ||
           _stricmp(apEnvironment, "QA") == 0)
    BSPlatform_BSBNetEnvironment_SetToTesting(configuration, abEditor);
  else if (_stricmp(apEnvironment, "Int") == 0 || _stricmp(apEnvironment, "Integration") == 0 ||
           _stricmp(apEnvironment, "BGS") == 0)
    BSPlatform_BSBNetEnvironment_SetToIntegration(configuration, abEditor);
  else if (_stricmp(apEnvironment, "Stage") == 0 || _stricmp(apEnvironment, "Staging") == 0)
    BSPlatform_BSBNetEnvironment_SetToStaging(configuration, abEditor);
  else if (_stricmp(apEnvironment, "Cert") == 0 || _stricmp(apEnvironment, "CertB") == 0 ||
           _stricmp(apEnvironment, "Certification") == 0)
    BSPlatform_BSBNetEnvironment_SetToCertification(configuration, abEditor);
  else if (_stricmp(apEnvironment, "Prod") == 0 || _stricmp(apEnvironment, "Production") == 0 ||
           _stricmp(apEnvironment, "Live") == 0)
    BSPlatform_BSBNetEnvironment_SetToProduction(configuration, abEditor);
  if (abAllowINIOverrides)
    BSPlatform_BSBNetEnvironment_ApplyINIOverrides(configuration);
}

// @f4 0x1425b1f90  bsplatform/BSBNetEnvironment.cpp:298
// Returns the fixed value 0x190; what the value means is not known yet.
int BSPlatform_BSBNetEnvironment_QMinHttpResonseStatusToLog()
{
    return 0x190;
}

// @f4 0x1425b1fa0  bsplatform/BSBNetEnvironment.cpp:311
namespace ns_BSPlatform_BSBNetEnvironment_SetToDevelopment {
// A string member (16 bytes), set from a C string.
struct BSPlatform_BSBNetEnvironment_SetToDevelopment_String
{
    void BSStringT_char_1_DynamicMemoryManagementPol_Set(const char* text, uint32_t length); // assigns (length 0: measure it)
    uint8_t data[0x10];
};

extern const char* szDevelopmentClientKey;
extern const char* szDevelopmentEditorKey;
extern const char* szDevelopmentOAuthId;
extern const char* szDevelopmentLoggingKey;
extern const char* szDevelopmentAccountsURL;
extern const char* szDevelopmentModsURL;
extern bool        bDevelopmentEnableLogging;
extern bool        bDevelopmentEnableEventLogging;
extern uint32_t    iDevelopmentMinHttpResonseStatusToLog;
extern bool        bDevelopmentIsLiveEventLogging;

// Reasoned: a block of default settings, filled from the global defaults.
struct BSBNetEnvironment
{
    void BSPlatform_BSBNetEnvironment_SetToDevelopment(bool alternate);

    uint32_t             eEnvironment;  // 0x00
    uint32_t             unk04;
    BSPlatform_BSBNetEnvironment_SetToDevelopment_String sBeamKey;     // 0x08
    BSPlatform_BSBNetEnvironment_SetToDevelopment_String sOAuthId;     // 0x18
    uint32_t             iEntitlementsProductId;    // 0x28
    uint32_t             iMotdProductId;    // 0x2c
    BSPlatform_BSBNetEnvironment_SetToDevelopment_String sLoggingKey;   // 0x30
    uint32_t             iLoggingProductId;    // 0x40
    bool                 bEnableLogging;    // 0x44
    uint8_t              unk45[3];
    uint32_t             iMinHttpResonseStatusToLog;    // 0x48
    bool                 bEnableEventLogging;    // 0x4c
    bool                 bIsLiveEventLogging;    // 0x4d
    uint8_t              unk4E[2];
    BSPlatform_BSBNetEnvironment_SetToDevelopment_String sAccountsURL;   // 0x50
    BSPlatform_BSBNetEnvironment_SetToDevelopment_String sModsURL;   // 0x60
};

void BSBNetEnvironment::BSPlatform_BSBNetEnvironment_SetToDevelopment(bool abEditor)
{
    eEnvironment = 1;
    sBeamKey.BSStringT_char_1_DynamicMemoryManagementPol_Set(abEditor ? szDevelopmentEditorKey : szDevelopmentClientKey, 0);
    sOAuthId.BSStringT_char_1_DynamicMemoryManagementPol_Set(szDevelopmentOAuthId, 0);
    iEntitlementsProductId = 5;
    iMotdProductId = 6;
    sLoggingKey.BSStringT_char_1_DynamicMemoryManagementPol_Set(szDevelopmentLoggingKey, 0);
    iLoggingProductId = 1;
    bEnableLogging = bDevelopmentEnableLogging;
    iMinHttpResonseStatusToLog = iDevelopmentMinHttpResonseStatusToLog;
    bEnableEventLogging = bDevelopmentEnableEventLogging;
    bIsLiveEventLogging = bDevelopmentIsLiveEventLogging;
    sAccountsURL.BSStringT_char_1_DynamicMemoryManagementPol_Set(szDevelopmentAccountsURL, 0);
    sModsURL.BSStringT_char_1_DynamicMemoryManagementPol_Set(szDevelopmentModsURL, 0);
}
}   // namespace ns_BSPlatform_BSBNetEnvironment_SetToDevelopment

// @f4 0x142b421b0  bscore/bscoremath.h:46
extern float DEG_1_BSBNetEnvironment;
extern float DEG_10_BSBNetEnvironment;

void init_DEG_10_BSBNetEnvironment()
{
	DEG_10_BSBNetEnvironment = 10.0f * DEG_1_BSBNetEnvironment;
}

// @f4 0x142b421d0  bscore/bscoremath.h:53
extern float DEG_1_BSBNetEnvironment;
extern float DEG_120_BSBNetEnvironment;

void init_DEG_120_BSBNetEnvironment()
{
	DEG_120_BSBNetEnvironment = 120.0f * DEG_1_BSBNetEnvironment;
}

// @f4 0x142b421f0  bscore/bscoremath.h:54
extern float DEG_1_BSBNetEnvironment;
extern float DEG_135_BSBNetEnvironment;

void init_DEG_135_BSBNetEnvironment()
{
	DEG_135_BSBNetEnvironment = 135.0f * DEG_1_BSBNetEnvironment;
}

// @f4 0x142b42210  bscore/bscoremath.h:55
extern float DEG_1_BSBNetEnvironment;
extern float DEG_150_BSBNetEnvironment;

void init_DEG_150_BSBNetEnvironment()
{
	DEG_150_BSBNetEnvironment = 150.0f * DEG_1_BSBNetEnvironment;
}

// @f4 0x142b42230  bscore/bscoremath.h:47
extern float DEG_1_BSBNetEnvironment;
extern float DEG_15_BSBNetEnvironment;

void init_DEG_15_BSBNetEnvironment()
{
	DEG_15_BSBNetEnvironment = 15.0f * DEG_1_BSBNetEnvironment;
}

// @f4 0x142b42250  bscore/bscoremath.h:56
extern float DEG_1_BSBNetEnvironment;
extern float DEG_180_BSBNetEnvironment;

void init_DEG_180_BSBNetEnvironment()
{
	DEG_180_BSBNetEnvironment = 180.0f * DEG_1_BSBNetEnvironment;
}

// @f4 0x142b42270  bscore/bscoremath.h:44
extern float DEG_TO_RAD_BSBNetEnvironment;
extern float DEG_1_BSBNetEnvironment;

void init_DEG_1_BSBNetEnvironment()
{
    DEG_1_BSBNetEnvironment = DEG_TO_RAD_BSBNetEnvironment;
}

// @f4 0x142b42290  bscore/bscoremath.h:57
extern float DEG_1_BSBNetEnvironment;
extern float DEG_270_BSBNetEnvironment;

void init_DEG_270_BSBNetEnvironment()
{
	DEG_270_BSBNetEnvironment = 270.0f * DEG_1_BSBNetEnvironment;
}

// @f4 0x142b422b0  bscore/bscoremath.h:48
extern float DEG_1_BSBNetEnvironment;
extern float DEG_30_BSBNetEnvironment;

void init_DEG_30_BSBNetEnvironment()
{
	DEG_30_BSBNetEnvironment = 30.0f * DEG_1_BSBNetEnvironment;
}

// @f4 0x142b422d0  bscore/bscoremath.h:58
extern float DEG_1_BSBNetEnvironment;
extern float DEG_360_BSBNetEnvironment;

void init_DEG_360_BSBNetEnvironment()
{
	DEG_360_BSBNetEnvironment = 360.0f * DEG_1_BSBNetEnvironment;
}

// @f4 0x142b422f0  bscore/bscoremath.h:49
extern float DEG_1_BSBNetEnvironment;
extern float DEG_45_BSBNetEnvironment;

void init_DEG_45_BSBNetEnvironment()
{
	DEG_45_BSBNetEnvironment = 45.0f * DEG_1_BSBNetEnvironment;
}

// @f4 0x142b42310  bscore/bscoremath.h:45
extern float DEG_1_BSBNetEnvironment;
extern float DEG_5_BSBNetEnvironment;

void init_DEG_5_BSBNetEnvironment()
{
	DEG_5_BSBNetEnvironment = 5.0f * DEG_1_BSBNetEnvironment;
}

// @f4 0x142b42330  bscore/bscoremath.h:50
extern float DEG_1_BSBNetEnvironment;
extern float DEG_60_BSBNetEnvironment;

void init_DEG_60_BSBNetEnvironment()
{
	DEG_60_BSBNetEnvironment = 60.0f * DEG_1_BSBNetEnvironment;
}

// @f4 0x142b42350  bscore/bscoremath.h:51
extern float DEG_1_BSBNetEnvironment;
extern float DEG_75_BSBNetEnvironment;

void init_DEG_75_BSBNetEnvironment()
{
	DEG_75_BSBNetEnvironment = 75.0f * DEG_1_BSBNetEnvironment;
}

// @f4 0x142b42370  bscore/bscoremath.h:52
extern float DEG_1_BSBNetEnvironment;
extern float DEG_90_BSBNetEnvironment;

void init_DEG_90_BSBNetEnvironment()
{
	DEG_90_BSBNetEnvironment = 90.0f * DEG_1_BSBNetEnvironment;
}

// @f4 0x142b42390  bsplatform/BSBNetEnvironment.cpp:30
namespace ns_init_iBethesdaEntitlementsProductId {
// src: placeholder name init_iBethesdaEntitlementsProductId (dynamic initializer for 'bEnableBNetPlatform', PC_PDB_2019 0x142b42390)

extern SettingT<INISettingCollection> iBethesdaEntitlementsProductId;
extern void atexit_iBethesdaEntitlementsProductId();

struct IniSettingAccess : SettingT<INISettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = previous; }
};


struct SettingInit : SettingLifetime {
    __forceinline SettingInit()
    {
        ContextScope scope(99);
        IniSettingAccess::AddToCollection(&iBethesdaEntitlementsProductId);
    }
};

void init_iBethesdaEntitlementsProductId()
{
    reinterpret_cast<SettingInit &>(iBethesdaEntitlementsProductId).SettingInit::SettingInit();
    atexit(atexit_iBethesdaEntitlementsProductId);
}
}   // namespace ns_init_iBethesdaEntitlementsProductId

// @f4 0x142b42400  bsplatform/BSBNetEnvironment.cpp:35
namespace ns_init_iBethesdaLoggingProductId {
// src: placeholder name init_iBethesdaLoggingProductId (dynamic initializer for 'bEnableBNetPlatform', PC_PDB_2019 0x142b42400)

extern SettingT<INISettingCollection> iBethesdaLoggingProductId;
extern void atexit_iBethesdaLoggingProductId();

struct IniSettingAccess : SettingT<INISettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = previous; }
};


struct SettingInit : SettingLifetime {
    __forceinline SettingInit()
    {
        ContextScope scope(99);
        IniSettingAccess::AddToCollection(&iBethesdaLoggingProductId);
    }
};

void init_iBethesdaLoggingProductId()
{
    reinterpret_cast<SettingInit &>(iBethesdaLoggingProductId).SettingInit::SettingInit();
    atexit(atexit_iBethesdaLoggingProductId);
}
}   // namespace ns_init_iBethesdaLoggingProductId

// @f4 0x142b42470  bsplatform/BSBNetEnvironment.cpp:32
namespace ns_init_iBethesdaMotdProductId {
// src: placeholder name init_iBethesdaMotdProductId (dynamic initializer for 'bEnableBNetPlatform', PC_PDB_2019 0x142b42470)

extern SettingT<INISettingCollection> iBethesdaMotdProductId;
extern void atexit_iBethesdaMotdProductId();

struct IniSettingAccess : SettingT<INISettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = previous; }
};


struct SettingInit : SettingLifetime {
    __forceinline SettingInit()
    {
        ContextScope scope(99);
        IniSettingAccess::AddToCollection(&iBethesdaMotdProductId);
    }
};

void init_iBethesdaMotdProductId()
{
    reinterpret_cast<SettingInit &>(iBethesdaMotdProductId).SettingInit::SettingInit();
    atexit(atexit_iBethesdaMotdProductId);
}
}   // namespace ns_init_iBethesdaMotdProductId

// @f4 0x142b424e0  bsplatform/BSBNetEnvironment.cpp:38
namespace ns_init_iEnableEventLogging {
// src: placeholder name init_iEnableEventLogging (dynamic initializer for 'bEnableBNetPlatform', PC_PDB_2019 0x142b424e0)

extern SettingT<INISettingCollection> iEnableEventLogging;
extern void atexit_iEnableEventLogging();

struct IniSettingAccess : SettingT<INISettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = previous; }
};


struct SettingInit : SettingLifetime {
    __forceinline SettingInit()
    {
        ContextScope scope(99);
        IniSettingAccess::AddToCollection(&iEnableEventLogging);
    }
};

void init_iEnableEventLogging()
{
    reinterpret_cast<SettingInit &>(iEnableEventLogging).SettingInit::SettingInit();
    atexit(atexit_iEnableEventLogging);
}
}   // namespace ns_init_iEnableEventLogging

// @f4 0x142b42550  bsplatform/BSBNetEnvironment.cpp:36
namespace ns_init_iEnableLogging {
// src: placeholder name init_iEnableLogging (dynamic initializer for 'bEnableBNetPlatform', PC_PDB_2019 0x142b42550)

extern SettingT<INISettingCollection> iEnableLogging;
extern void atexit_iEnableLogging();

struct IniSettingAccess : SettingT<INISettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = previous; }
};


struct SettingInit : SettingLifetime {
    __forceinline SettingInit()
    {
        ContextScope scope(99);
        IniSettingAccess::AddToCollection(&iEnableLogging);
    }
};

void init_iEnableLogging()
{
    reinterpret_cast<SettingInit &>(iEnableLogging).SettingInit::SettingInit();
    atexit(atexit_iEnableLogging);
}
}   // namespace ns_init_iEnableLogging

// @f4 0x142b425c0  bsplatform/BSBNetEnvironment.cpp:39
namespace ns_init_iIsLiveEventLogging {
// src: placeholder name init_iIsLiveEventLogging (dynamic initializer for 'bEnableBNetPlatform', PC_PDB_2019 0x142b425c0)

extern SettingT<INISettingCollection> iIsLiveEventLogging;
extern void atexit_iIsLiveEventLogging();

struct IniSettingAccess : SettingT<INISettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = previous; }
};


struct SettingInit : SettingLifetime {
    __forceinline SettingInit()
    {
        ContextScope scope(99);
        IniSettingAccess::AddToCollection(&iIsLiveEventLogging);
    }
};

void init_iIsLiveEventLogging()
{
    reinterpret_cast<SettingInit &>(iIsLiveEventLogging).SettingInit::SettingInit();
    atexit(atexit_iIsLiveEventLogging);
}
}   // namespace ns_init_iIsLiveEventLogging

// @f4 0x142b42630  bsplatform/BSBNetEnvironment.cpp:37
namespace ns_init_iMinHttpResonseStatusToLog {
// src: placeholder name init_iMinHttpResonseStatusToLog (dynamic initializer for 'bEnableBNetPlatform', PC_PDB_2019 0x142b42630)

extern SettingT<INISettingCollection> iMinHttpResonseStatusToLog;
extern void atexit_iMinHttpResonseStatusToLog();

struct IniSettingAccess : SettingT<INISettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = previous; }
};


struct SettingInit : SettingLifetime {
    __forceinline SettingInit()
    {
        ContextScope scope(99);
        IniSettingAccess::AddToCollection(&iMinHttpResonseStatusToLog);
    }
};

void init_iMinHttpResonseStatusToLog()
{
    reinterpret_cast<SettingInit &>(iMinHttpResonseStatusToLog).SettingInit::SettingInit();
    atexit(atexit_iMinHttpResonseStatusToLog);
}
}   // namespace ns_init_iMinHttpResonseStatusToLog

// @f4 0x142b426a0  bsplatform/BSBNetEnvironment.cpp:41
namespace ns_init_sAccountsURL {
// src: placeholder name init_sAccountsURL (dynamic initializer for 'bEnableBNetPlatform', PC_PDB_2019 0x142b426a0)

extern SettingT<INISettingCollection> sAccountsURL;
extern void atexit_sAccountsURL();

struct IniSettingAccess : SettingT<INISettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = previous; }
};


struct SettingInit : SettingLifetime {
    __forceinline SettingInit()
    {
        ContextScope scope(99);
        IniSettingAccess::AddToCollection(&sAccountsURL);
    }
};

void init_sAccountsURL()
{
    reinterpret_cast<SettingInit &>(sAccountsURL).SettingInit::SettingInit();
    atexit(atexit_sAccountsURL);
}
}   // namespace ns_init_sAccountsURL

// @f4 0x142b42710  bsplatform/BSBNetEnvironment.cpp:28
namespace ns_init_sBethesdaBeamKey {
// src: placeholder name init_sBethesdaBeamKey (dynamic initializer for 'bEnableBNetPlatform', PC_PDB_2019 0x142b42710)

extern SettingT<INISettingCollection> sBethesdaBeamKey;
extern void atexit_sBethesdaBeamKey();

struct IniSettingAccess : SettingT<INISettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = previous; }
};


struct SettingInit : SettingLifetime {
    __forceinline SettingInit()
    {
        ContextScope scope(99);
        IniSettingAccess::AddToCollection(&sBethesdaBeamKey);
    }
};

void init_sBethesdaBeamKey()
{
    reinterpret_cast<SettingInit &>(sBethesdaBeamKey).SettingInit::SettingInit();
    atexit(atexit_sBethesdaBeamKey);
}
}   // namespace ns_init_sBethesdaBeamKey

// @f4 0x142b42780  bsplatform/BSBNetEnvironment.cpp:34
namespace ns_init_sBethesdaLoggingKey {
// src: placeholder name init_sBethesdaLoggingKey (dynamic initializer for 'sBethesdaLoggingKey', PC_PDB_2019 0x142b42780)

extern SettingT<INISettingCollection> sBethesdaLoggingKey;
extern void atexit_sBethesdaLoggingKey();

struct IniSettingAccess : SettingT<INISettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = previous; }
};


struct SettingInit : SettingLifetime {
    __forceinline SettingInit()
    {
        ContextScope scope(99);
        IniSettingAccess::AddToCollection(&sBethesdaLoggingKey);
    }
};

void init_sBethesdaLoggingKey()
{
    reinterpret_cast<SettingInit &>(sBethesdaLoggingKey).SettingInit::SettingInit();
    atexit(atexit_sBethesdaLoggingKey);
}
}   // namespace ns_init_sBethesdaLoggingKey

// @f4 0x142b427f0  bsplatform/BSBNetEnvironment.cpp:29
namespace ns_init_sBethesdaOAuthId {
// src: placeholder name init_sBethesdaOAuthId (dynamic initializer for 'bEnableBNetPlatform', PC_PDB_2019 0x142b427f0)

extern SettingT<INISettingCollection> sBethesdaOAuthId;
extern void atexit_sBethesdaOAuthId();

struct IniSettingAccess : SettingT<INISettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = previous; }
};


struct SettingInit : SettingLifetime {
    __forceinline SettingInit()
    {
        ContextScope scope(99);
        IniSettingAccess::AddToCollection(&sBethesdaOAuthId);
    }
};

void init_sBethesdaOAuthId()
{
    reinterpret_cast<SettingInit &>(sBethesdaOAuthId).SettingInit::SettingInit();
    atexit(atexit_sBethesdaOAuthId);
}
}   // namespace ns_init_sBethesdaOAuthId

// @f4 0x142b42860  bsplatform/BSBNetEnvironment.cpp:42
namespace ns_init_sModsURL {
// src: placeholder name init_sModsURL (dynamic initializer for 'bEnableBNetPlatform', PC_PDB_2019 0x142b42860)

extern SettingT<INISettingCollection> sModsURL;
extern void atexit_sModsURL();

struct IniSettingAccess : SettingT<INISettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = previous; }
};


struct SettingInit : SettingLifetime {
    __forceinline SettingInit()
    {
        ContextScope scope(99);
        IniSettingAccess::AddToCollection(&sModsURL);
    }
};

void init_sModsURL()
{
    reinterpret_cast<SettingInit &>(sModsURL).SettingInit::SettingInit();
    atexit(atexit_sModsURL);
}
}   // namespace ns_init_sModsURL

// @f4 0x142c04750
// `dynamic atexit destructor for 'iBethesdaEntitlementsProductId'' (BSModsManager.cpp)
// src: PC_PDB_2019 0x142c04750
// The object (key "iBethesdaEntitlementsProductId:Bethesda.net") is not in the shared symbol map yet, so it is referenced by address.
extern SettingT<INISettingCollection> iBethesdaEntitlementsProductId;

void atexit_iBethesdaEntitlementsProductId()
{
    iBethesdaEntitlementsProductId.~SettingT<INISettingCollection>();
}

// @f4 0x142c047a0
// `dynamic atexit destructor for 'iBethesdaLoggingProductId'' (BSModsManager.cpp)
// src: PC_PDB_2019 0x142c047a0
// The object (key "iBethesdaLoggingProductId:Bethesda.net") is not in the shared symbol map yet, so it is referenced by address.
extern SettingT<INISettingCollection> iBethesdaLoggingProductId;

void atexit_iBethesdaLoggingProductId()
{
    iBethesdaLoggingProductId.~SettingT<INISettingCollection>();
}

// @f4 0x142c047f0
extern SettingT<INISettingCollection> iBethesdaMotdProductId;

void atexit_iBethesdaMotdProductId()
{
    iBethesdaMotdProductId.~SettingT();
}

// @f4 0x142c04840
extern SettingT<INISettingCollection> iEnableEventLogging;

// src: PC_PDB_2019 0x142c04840
void atexit_iEnableEventLogging() {
    iEnableEventLogging.SettingT<INISettingCollection>::~SettingT();
}

// @f4 0x142c04890
// `dynamic atexit destructor for 'iEnableLogging'' (BSModsManager.cpp)
// src: PC_PDB_2019 0x142c04890
// The object (key "iEnableLogging:Bethesda.net") is not in the shared symbol map yet, so it is referenced by address.
extern SettingT<INISettingCollection> iEnableLogging;

void atexit_iEnableLogging()
{
    iEnableLogging.~SettingT<INISettingCollection>();
}

// @f4 0x142c048e0
// `dynamic atexit destructor for 'iIsLiveEventLogging'' (BSModsManager.cpp)
// src: PC_PDB_2019 0x142c048e0
// The object (key "iIsLiveEventLogging:Bethesda.net") is not in the shared symbol map yet, so it is referenced by address.
extern SettingT<INISettingCollection> iIsLiveEventLogging;

void atexit_iIsLiveEventLogging()
{
    iIsLiveEventLogging.~SettingT<INISettingCollection>();
}

// @f4 0x142c04930
extern SettingT<INISettingCollection> iMinHttpResonseStatusToLog;

// Atexit destructor of the INI setting iMinHttpResonseStatusToLog (BSBNetEnvironment.cpp).
// src: PC_PDB_2019 0x142c04930
void atexit_iMinHttpResonseStatusToLog()
{
    iMinHttpResonseStatusToLog.~SettingT();
}

// @f4 0x142c04980
// `dynamic atexit destructor for 'sAccountsURL'' (BSModsManager.cpp)
// src: PC_PDB_2019 0x142c04980
// The object (key "sAccountsURL:Bethesda.net") is not in the shared symbol map yet, so it is referenced by address.
extern SettingT<INISettingCollection> sAccountsURL;

void atexit_sAccountsURL()
{
    sAccountsURL.~SettingT<INISettingCollection>();
}

// @f4 0x142c049d0
// `dynamic atexit destructor for 'sBethesdaBeamKey'' (BSModsManager.cpp)
// src: PC_PDB_2019 0x142c049d0
// The object (key "sBethesdaBeamKey:Bethesda.net") is not in the shared symbol map yet, so it is referenced by address.
extern SettingT<INISettingCollection> sBethesdaBeamKey;

void atexit_sBethesdaBeamKey()
{
    sBethesdaBeamKey.~SettingT<INISettingCollection>();
}

// @f4 0x142c04a20
// `dynamic atexit destructor for 'sBethesdaLoggingKey'' (BSModsManager.cpp)
// src: PC_PDB_2019 0x142c04a20
// The object (key "sBethesdaLoggingKey:Bethesda.net") is not in the shared symbol map yet, so it is referenced by address.
extern SettingT<INISettingCollection> sBethesdaLoggingKey;

void atexit_sBethesdaLoggingKey()
{
    sBethesdaLoggingKey.~SettingT<INISettingCollection>();
}

// @f4 0x142c04a70
// `dynamic atexit destructor for 'sBethesdaOAuthId'' (BSModsManager.cpp)
// src: PC_PDB_2019 0x142c04a70
// The object (key "sBethesdaOAuthId:Bethesda.net") is not in the shared symbol map yet, so it is referenced by address.
extern SettingT<INISettingCollection> sBethesdaOAuthId;

void atexit_sBethesdaOAuthId()
{
    sBethesdaOAuthId.~SettingT<INISettingCollection>();
}

// @f4 0x142c04ac0
// `dynamic atexit destructor for 'sModsURL'' (BSModsManager.cpp)
// src: PC_PDB_2019 0x142c04ac0
// The object (key "sModsURL:Bethesda.net") is not in the shared symbol map yet, so it is referenced by address.
extern SettingT<INISettingCollection> sModsURL;

void atexit_sModsURL()
{
    sModsURL.~SettingT<INISettingCollection>();
}
