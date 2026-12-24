// Functions of bsplatform/BSBNetEnvironment in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include "Setting.h"
#include <stdlib.h>

// @f4 0x1425b1cf0
namespace ns_BSPlatform_BSBNetEnvironment_ctor {
// src: REASONED initializes the selected object fields to their observed default values.
uint8_t* InitializeFields0And8And10And18And20And28And30And38And40And44And48And4CAnd50And58And60And68(uint8_t* fields) {
    *reinterpret_cast<uint32_t*>(fields + 0) = 0;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint32_t*>(fields + 16) = 0;
    *reinterpret_cast<uint64_t*>(fields + 24) = 0;
    *reinterpret_cast<uint32_t*>(fields + 32) = 0;
    *reinterpret_cast<uint64_t*>(fields + 40) = 0;
    *reinterpret_cast<uint64_t*>(fields + 48) = 0;
    *reinterpret_cast<uint32_t*>(fields + 56) = 0;
    *reinterpret_cast<uint32_t*>(fields + 64) = 0;
    fields[68] = 0;
    *reinterpret_cast<uint32_t*>(fields + 72) = 0;
    *reinterpret_cast<uint16_t*>(fields + 76) = 0;
    *reinterpret_cast<uint64_t*>(fields + 80) = 0;
    *reinterpret_cast<uint32_t*>(fields + 88) = 0;
    *reinterpret_cast<uint64_t*>(fields + 96) = 0;
    *reinterpret_cast<uint32_t*>(fields + 104) = 0;
    return fields;
}
}   // namespace ns_BSPlatform_BSBNetEnvironment_ctor

// @f4 0x1425b1d40
namespace ns_BSPlatform_BSBNetEnvironment_SetEnvironment {
struct ServiceConfiguration;
void BSPlatform_BSBNetEnvironment_SetToProduction(ServiceConfiguration *, bool);
void BSPlatform_BSBNetEnvironment_SetToDevelopment(ServiceConfiguration *, bool);
void BSPlatform_BSBNetEnvironment_SetToTesting(ServiceConfiguration *, bool);
void BSPlatform_BSBNetEnvironment_SetToIntegration(ServiceConfiguration *, bool);
void BSPlatform_BSBNetEnvironment_SetToStaging(ServiceConfiguration *, bool);
void BSPlatform_BSBNetEnvironment_SetToCertification(ServiceConfiguration *, bool);
void BSPlatform_BSBNetEnvironment_ApplyINIOverrides(ServiceConfiguration *);

void BSPlatform_BSBNetEnvironment_SetEnvironment(ServiceConfiguration *configuration, const char *name,
                   bool refresh, bool save) {
  if (_stricmp(name, "Auto") == 0)
    BSPlatform_BSBNetEnvironment_SetToProduction(configuration, save);
  else if (_stricmp(name, "Dev") == 0 || _stricmp(name, "Development") == 0 ||
           _stricmp(name, "Sandbox") == 0)
    BSPlatform_BSBNetEnvironment_SetToDevelopment(configuration, save);
  else if (_stricmp(name, "Test") == 0 || _stricmp(name, "Testing") == 0 ||
           _stricmp(name, "QA") == 0)
    BSPlatform_BSBNetEnvironment_SetToTesting(configuration, save);
  else if (_stricmp(name, "Int") == 0 || _stricmp(name, "Integration") == 0 ||
           _stricmp(name, "BGS") == 0)
    BSPlatform_BSBNetEnvironment_SetToIntegration(configuration, save);
  else if (_stricmp(name, "Stage") == 0 || _stricmp(name, "Staging") == 0)
    BSPlatform_BSBNetEnvironment_SetToStaging(configuration, save);
  else if (_stricmp(name, "Cert") == 0 || _stricmp(name, "CertB") == 0 ||
           _stricmp(name, "Certification") == 0)
    BSPlatform_BSBNetEnvironment_SetToCertification(configuration, save);
  else if (_stricmp(name, "Prod") == 0 || _stricmp(name, "Production") == 0 ||
           _stricmp(name, "Live") == 0)
    BSPlatform_BSBNetEnvironment_SetToProduction(configuration, save);
  if (refresh)
    BSPlatform_BSBNetEnvironment_ApplyINIOverrides(configuration);
}
}   // namespace ns_BSPlatform_BSBNetEnvironment_SetEnvironment

// @f4 0x1425b1f90
namespace ns_BSPlatform_BSBNetEnvironment_QMinHttpResonseStatusToLog {
// Returns the fixed value 0x190; what the value means is not known yet.
int BSPlatform_BSBNetEnvironment_QMinHttpResonseStatusToLog()
{
    return 0x190;
}
}   // namespace ns_BSPlatform_BSBNetEnvironment_QMinHttpResonseStatusToLog

// @f4 0x1425b1fa0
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
struct BSPlatform_BSBNetEnvironment_SetToDevelopment_Settings
{
    void BSPlatform_BSBNetEnvironment_SetToDevelopment(bool alternate);

    uint32_t             version;  // 0x00
    uint32_t             unk04;
    BSPlatform_BSBNetEnvironment_SetToDevelopment_String name;     // 0x08
    BSPlatform_BSBNetEnvironment_SetToDevelopment_String path;     // 0x18
    uint32_t             unk28;    // 0x28
    uint32_t             unk2C;    // 0x2c
    BSPlatform_BSBNetEnvironment_SetToDevelopment_String format;   // 0x30
    uint32_t             unk40;    // 0x40
    bool                 unk44;    // 0x44
    uint8_t              unk45[3];
    uint32_t             unk48;    // 0x48
    bool                 unk4C;    // 0x4c
    bool                 unk4D;    // 0x4d
    uint8_t              unk4E[2];
    BSPlatform_BSBNetEnvironment_SetToDevelopment_String extra1;   // 0x50
    BSPlatform_BSBNetEnvironment_SetToDevelopment_String extra2;   // 0x60
};

void BSPlatform_BSBNetEnvironment_SetToDevelopment_Settings::BSPlatform_BSBNetEnvironment_SetToDevelopment(bool alternate)
{
    version = 1;
    name.BSStringT_char_1_DynamicMemoryManagementPol_Set(alternate ? szDevelopmentEditorKey : szDevelopmentClientKey, 0);
    path.BSStringT_char_1_DynamicMemoryManagementPol_Set(szDevelopmentOAuthId, 0);
    unk28 = 5;
    unk2C = 6;
    format.BSStringT_char_1_DynamicMemoryManagementPol_Set(szDevelopmentLoggingKey, 0);
    unk40 = 1;
    unk44 = bDevelopmentEnableLogging;
    unk48 = iDevelopmentMinHttpResonseStatusToLog;
    unk4C = bDevelopmentEnableEventLogging;
    unk4D = bDevelopmentIsLiveEventLogging;
    extra1.BSStringT_char_1_DynamicMemoryManagementPol_Set(szDevelopmentAccountsURL, 0);
    extra2.BSStringT_char_1_DynamicMemoryManagementPol_Set(szDevelopmentModsURL, 0);
}
}   // namespace ns_BSPlatform_BSBNetEnvironment_SetToDevelopment

// @f4 0x142b421b0
namespace ns_init_DEG_10_BSBNetEnvironment {
extern float DEG_1_BSBNetEnvironment;
extern float real_41200000;
extern float DEG_10_BSBNetEnvironment;

void init_DEG_10_BSBNetEnvironment()
{
	DEG_10_BSBNetEnvironment = real_41200000 * DEG_1_BSBNetEnvironment;
}
}   // namespace ns_init_DEG_10_BSBNetEnvironment

// @f4 0x142b421d0
namespace ns_init_DEG_120_BSBNetEnvironment {
extern float DEG_1_BSBNetEnvironment;
extern float real_42f00000;
extern float DEG_120_BSBNetEnvironment;

void init_DEG_120_BSBNetEnvironment()
{
	DEG_120_BSBNetEnvironment = real_42f00000 * DEG_1_BSBNetEnvironment;
}
}   // namespace ns_init_DEG_120_BSBNetEnvironment

// @f4 0x142b421f0
namespace ns_init_DEG_135_BSBNetEnvironment {
extern float DEG_1_BSBNetEnvironment;
extern float real_43070000;
extern float DEG_135_BSBNetEnvironment;

void init_DEG_135_BSBNetEnvironment()
{
	DEG_135_BSBNetEnvironment = real_43070000 * DEG_1_BSBNetEnvironment;
}
}   // namespace ns_init_DEG_135_BSBNetEnvironment

// @f4 0x142b42210
namespace ns_init_DEG_150_BSBNetEnvironment {
extern float DEG_1_BSBNetEnvironment;
extern float real_43160000;
extern float DEG_150_BSBNetEnvironment;

void init_DEG_150_BSBNetEnvironment()
{
	DEG_150_BSBNetEnvironment = real_43160000 * DEG_1_BSBNetEnvironment;
}
}   // namespace ns_init_DEG_150_BSBNetEnvironment

// @f4 0x142b42230
namespace ns_init_DEG_15_BSBNetEnvironment {
extern float DEG_1_BSBNetEnvironment;
extern float real_41700000;
extern float DEG_15_BSBNetEnvironment;

void init_DEG_15_BSBNetEnvironment()
{
	DEG_15_BSBNetEnvironment = real_41700000 * DEG_1_BSBNetEnvironment;
}
}   // namespace ns_init_DEG_15_BSBNetEnvironment

// @f4 0x142b42250
namespace ns_init_DEG_180_BSBNetEnvironment {
extern float DEG_1_BSBNetEnvironment;
extern float real_43340000;
extern float DEG_180_BSBNetEnvironment;

void init_DEG_180_BSBNetEnvironment()
{
	DEG_180_BSBNetEnvironment = real_43340000 * DEG_1_BSBNetEnvironment;
}
}   // namespace ns_init_DEG_180_BSBNetEnvironment

// @f4 0x142b42270
namespace ns_init_DEG_1_BSBNetEnvironment {
extern float DEG_TO_RAD_BSBNetEnvironment;
extern float DEG_1_BSBNetEnvironment;

void init_DEG_1_BSBNetEnvironment()
{
    DEG_1_BSBNetEnvironment = DEG_TO_RAD_BSBNetEnvironment;
}
}   // namespace ns_init_DEG_1_BSBNetEnvironment

// @f4 0x142b42290
namespace ns_init_DEG_270_BSBNetEnvironment {
extern float DEG_1_BSBNetEnvironment;
extern float real_43870000;
extern float DEG_270_BSBNetEnvironment;

void init_DEG_270_BSBNetEnvironment()
{
	DEG_270_BSBNetEnvironment = real_43870000 * DEG_1_BSBNetEnvironment;
}
}   // namespace ns_init_DEG_270_BSBNetEnvironment

// @f4 0x142b422b0
namespace ns_init_DEG_30_BSBNetEnvironment {
extern float DEG_1_BSBNetEnvironment;
extern float real_41f00000;
extern float DEG_30_BSBNetEnvironment;

void init_DEG_30_BSBNetEnvironment()
{
	DEG_30_BSBNetEnvironment = real_41f00000 * DEG_1_BSBNetEnvironment;
}
}   // namespace ns_init_DEG_30_BSBNetEnvironment

// @f4 0x142b422d0
namespace ns_init_DEG_360_BSBNetEnvironment {
extern float DEG_1_BSBNetEnvironment;
extern float real_43b40000;
extern float DEG_360_BSBNetEnvironment;

void init_DEG_360_BSBNetEnvironment()
{
	DEG_360_BSBNetEnvironment = real_43b40000 * DEG_1_BSBNetEnvironment;
}
}   // namespace ns_init_DEG_360_BSBNetEnvironment

// @f4 0x142b422f0
namespace ns_init_DEG_45_BSBNetEnvironment {
extern float DEG_1_BSBNetEnvironment;
extern float real_42340000;
extern float DEG_45_BSBNetEnvironment;

void init_DEG_45_BSBNetEnvironment()
{
	DEG_45_BSBNetEnvironment = real_42340000 * DEG_1_BSBNetEnvironment;
}
}   // namespace ns_init_DEG_45_BSBNetEnvironment

// @f4 0x142b42310
namespace ns_init_DEG_5_BSBNetEnvironment {
extern float DEG_1_BSBNetEnvironment;
extern float real_40a00000;
extern float DEG_5_BSBNetEnvironment;

void init_DEG_5_BSBNetEnvironment()
{
	DEG_5_BSBNetEnvironment = real_40a00000 * DEG_1_BSBNetEnvironment;
}
}   // namespace ns_init_DEG_5_BSBNetEnvironment

// @f4 0x142b42330
namespace ns_init_DEG_60_BSBNetEnvironment {
extern float DEG_1_BSBNetEnvironment;
extern float real_42700000;
extern float DEG_60_BSBNetEnvironment;

void init_DEG_60_BSBNetEnvironment()
{
	DEG_60_BSBNetEnvironment = real_42700000 * DEG_1_BSBNetEnvironment;
}
}   // namespace ns_init_DEG_60_BSBNetEnvironment

// @f4 0x142b42350
namespace ns_init_DEG_75_BSBNetEnvironment {
extern float DEG_1_BSBNetEnvironment;
extern float real_42960000;
extern float DEG_75_BSBNetEnvironment;

void init_DEG_75_BSBNetEnvironment()
{
	DEG_75_BSBNetEnvironment = real_42960000 * DEG_1_BSBNetEnvironment;
}
}   // namespace ns_init_DEG_75_BSBNetEnvironment

// @f4 0x142b42370
namespace ns_init_DEG_90_BSBNetEnvironment {
extern float DEG_1_BSBNetEnvironment;
extern float real_42b40000;
extern float DEG_90_BSBNetEnvironment;

void init_DEG_90_BSBNetEnvironment()
{
	DEG_90_BSBNetEnvironment = real_42b40000 * DEG_1_BSBNetEnvironment;
}
}   // namespace ns_init_DEG_90_BSBNetEnvironment

// @f4 0x142b42390
namespace ns_init_iBethesdaEntitlementsProductId {
// src: placeholder name init_iBethesdaEntitlementsProductId (dynamic initializer for 'bEnableBNetPlatform', PC_PDB_2019 0x142b42390)

extern SettingT<INISettingCollection> iBethesdaEntitlementsProductId_2;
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
    ContextScope(uint32_t value) : previous(etMemContextS_2) { etMemContextS_2 = value; }
    ~ContextScope() { etMemContextS_2 = previous; }
};

struct SettingLifetime {
    ~SettingLifetime();   // Setting::~Setting
};

struct SettingInit : SettingLifetime {
    __forceinline SettingInit()
    {
        ContextScope scope(99);
        IniSettingAccess::AddToCollection(&iBethesdaEntitlementsProductId_2);
    }
};

int init_iBethesdaEntitlementsProductId()
{
    reinterpret_cast<SettingInit &>(iBethesdaEntitlementsProductId_2).SettingInit::SettingInit();
    return atexit(atexit_iBethesdaEntitlementsProductId);
}
}   // namespace ns_init_iBethesdaEntitlementsProductId

// @f4 0x142b42400
namespace ns_init_iBethesdaLoggingProductId {
// src: placeholder name init_iBethesdaLoggingProductId (dynamic initializer for 'bEnableBNetPlatform', PC_PDB_2019 0x142b42400)

extern SettingT<INISettingCollection> iBethesdaLoggingProductId_2;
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
    ContextScope(uint32_t value) : previous(etMemContextS_2) { etMemContextS_2 = value; }
    ~ContextScope() { etMemContextS_2 = previous; }
};

struct SettingLifetime {
    ~SettingLifetime();   // Setting::~Setting
};

struct SettingInit : SettingLifetime {
    __forceinline SettingInit()
    {
        ContextScope scope(99);
        IniSettingAccess::AddToCollection(&iBethesdaLoggingProductId_2);
    }
};

int init_iBethesdaLoggingProductId()
{
    reinterpret_cast<SettingInit &>(iBethesdaLoggingProductId_2).SettingInit::SettingInit();
    return atexit(atexit_iBethesdaLoggingProductId);
}
}   // namespace ns_init_iBethesdaLoggingProductId

// @f4 0x142b42470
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
    ContextScope(uint32_t value) : previous(etMemContextS_2) { etMemContextS_2 = value; }
    ~ContextScope() { etMemContextS_2 = previous; }
};

struct SettingLifetime {
    ~SettingLifetime();   // Setting::~Setting
};

struct SettingInit : SettingLifetime {
    __forceinline SettingInit()
    {
        ContextScope scope(99);
        IniSettingAccess::AddToCollection(&iBethesdaMotdProductId);
    }
};

int init_iBethesdaMotdProductId()
{
    reinterpret_cast<SettingInit &>(iBethesdaMotdProductId).SettingInit::SettingInit();
    return atexit(atexit_iBethesdaMotdProductId);
}
}   // namespace ns_init_iBethesdaMotdProductId

// @f4 0x142b424e0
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
    ContextScope(uint32_t value) : previous(etMemContextS_2) { etMemContextS_2 = value; }
    ~ContextScope() { etMemContextS_2 = previous; }
};

struct SettingLifetime {
    ~SettingLifetime();   // Setting::~Setting
};

struct SettingInit : SettingLifetime {
    __forceinline SettingInit()
    {
        ContextScope scope(99);
        IniSettingAccess::AddToCollection(&iEnableEventLogging);
    }
};

int init_iEnableEventLogging()
{
    reinterpret_cast<SettingInit &>(iEnableEventLogging).SettingInit::SettingInit();
    return atexit(atexit_iEnableEventLogging);
}
}   // namespace ns_init_iEnableEventLogging

// @f4 0x142b42550
namespace ns_init_iEnableLogging {
// src: placeholder name init_iEnableLogging (dynamic initializer for 'bEnableBNetPlatform', PC_PDB_2019 0x142b42550)

extern SettingT<INISettingCollection> iEnableLogging_2;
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
    ContextScope(uint32_t value) : previous(etMemContextS_2) { etMemContextS_2 = value; }
    ~ContextScope() { etMemContextS_2 = previous; }
};

struct SettingLifetime {
    ~SettingLifetime();   // Setting::~Setting
};

struct SettingInit : SettingLifetime {
    __forceinline SettingInit()
    {
        ContextScope scope(99);
        IniSettingAccess::AddToCollection(&iEnableLogging_2);
    }
};

int init_iEnableLogging()
{
    reinterpret_cast<SettingInit &>(iEnableLogging_2).SettingInit::SettingInit();
    return atexit(atexit_iEnableLogging);
}
}   // namespace ns_init_iEnableLogging

// @f4 0x142b425c0
namespace ns_init_iIsLiveEventLogging {
// src: placeholder name init_iIsLiveEventLogging (dynamic initializer for 'bEnableBNetPlatform', PC_PDB_2019 0x142b425c0)

extern SettingT<INISettingCollection> iIsLiveEventLogging_2;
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
    ContextScope(uint32_t value) : previous(etMemContextS_2) { etMemContextS_2 = value; }
    ~ContextScope() { etMemContextS_2 = previous; }
};

struct SettingLifetime {
    ~SettingLifetime();   // Setting::~Setting
};

struct SettingInit : SettingLifetime {
    __forceinline SettingInit()
    {
        ContextScope scope(99);
        IniSettingAccess::AddToCollection(&iIsLiveEventLogging_2);
    }
};

int init_iIsLiveEventLogging()
{
    reinterpret_cast<SettingInit &>(iIsLiveEventLogging_2).SettingInit::SettingInit();
    return atexit(atexit_iIsLiveEventLogging);
}
}   // namespace ns_init_iIsLiveEventLogging

// @f4 0x142b42630
namespace ns_init_iMinHttpResonseStatusToLog {
// src: placeholder name init_iMinHttpResonseStatusToLog (dynamic initializer for 'bEnableBNetPlatform', PC_PDB_2019 0x142b42630)

extern SettingT<INISettingCollection> iMinHttpResonseStatusToLog_2;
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
    ContextScope(uint32_t value) : previous(etMemContextS_2) { etMemContextS_2 = value; }
    ~ContextScope() { etMemContextS_2 = previous; }
};

struct SettingLifetime {
    ~SettingLifetime();   // Setting::~Setting
};

struct SettingInit : SettingLifetime {
    __forceinline SettingInit()
    {
        ContextScope scope(99);
        IniSettingAccess::AddToCollection(&iMinHttpResonseStatusToLog_2);
    }
};

int init_iMinHttpResonseStatusToLog()
{
    reinterpret_cast<SettingInit &>(iMinHttpResonseStatusToLog_2).SettingInit::SettingInit();
    return atexit(atexit_iMinHttpResonseStatusToLog);
}
}   // namespace ns_init_iMinHttpResonseStatusToLog

// @f4 0x142b426a0
namespace ns_init_sAccountsURL {
// src: placeholder name init_sAccountsURL (dynamic initializer for 'bEnableBNetPlatform', PC_PDB_2019 0x142b426a0)

extern SettingT<INISettingCollection> sAccountsURL_2;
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
    ContextScope(uint32_t value) : previous(etMemContextS_2) { etMemContextS_2 = value; }
    ~ContextScope() { etMemContextS_2 = previous; }
};

struct SettingLifetime {
    ~SettingLifetime();   // Setting::~Setting
};

struct SettingInit : SettingLifetime {
    __forceinline SettingInit()
    {
        ContextScope scope(99);
        IniSettingAccess::AddToCollection(&sAccountsURL_2);
    }
};

int init_sAccountsURL()
{
    reinterpret_cast<SettingInit &>(sAccountsURL_2).SettingInit::SettingInit();
    return atexit(atexit_sAccountsURL);
}
}   // namespace ns_init_sAccountsURL

// @f4 0x142b42710
namespace ns_init_sBethesdaBeamKey {
// src: placeholder name init_sBethesdaBeamKey (dynamic initializer for 'bEnableBNetPlatform', PC_PDB_2019 0x142b42710)

extern SettingT<INISettingCollection> sBethesdaBeamKey_2;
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
    ContextScope(uint32_t value) : previous(etMemContextS_2) { etMemContextS_2 = value; }
    ~ContextScope() { etMemContextS_2 = previous; }
};

struct SettingLifetime {
    ~SettingLifetime();   // Setting::~Setting
};

struct SettingInit : SettingLifetime {
    __forceinline SettingInit()
    {
        ContextScope scope(99);
        IniSettingAccess::AddToCollection(&sBethesdaBeamKey_2);
    }
};

int init_sBethesdaBeamKey()
{
    reinterpret_cast<SettingInit &>(sBethesdaBeamKey_2).SettingInit::SettingInit();
    return atexit(atexit_sBethesdaBeamKey);
}
}   // namespace ns_init_sBethesdaBeamKey

// @f4 0x142b42780
namespace ns_init_sBethesdaLoggingKey {
// src: placeholder name init_sBethesdaLoggingKey (dynamic initializer for 'sBethesdaLoggingKey', PC_PDB_2019 0x142b42780)

extern SettingT<INISettingCollection> sBethesdaLoggingKey_2;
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
    ContextScope(uint32_t value) : previous(etMemContextS_2) { etMemContextS_2 = value; }
    ~ContextScope() { etMemContextS_2 = previous; }
};

struct SettingLifetime {
    ~SettingLifetime();   // Setting::~Setting
};

struct SettingInit : SettingLifetime {
    __forceinline SettingInit()
    {
        ContextScope scope(99);
        IniSettingAccess::AddToCollection(&sBethesdaLoggingKey_2);
    }
};

int init_sBethesdaLoggingKey()
{
    reinterpret_cast<SettingInit &>(sBethesdaLoggingKey_2).SettingInit::SettingInit();
    return atexit(atexit_sBethesdaLoggingKey);
}
}   // namespace ns_init_sBethesdaLoggingKey

// @f4 0x142b427f0
namespace ns_init_sBethesdaOAuthId {
// src: placeholder name init_sBethesdaOAuthId (dynamic initializer for 'bEnableBNetPlatform', PC_PDB_2019 0x142b427f0)

extern SettingT<INISettingCollection> sBethesdaOAuthId_2;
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
    ContextScope(uint32_t value) : previous(etMemContextS_2) { etMemContextS_2 = value; }
    ~ContextScope() { etMemContextS_2 = previous; }
};

struct SettingLifetime {
    ~SettingLifetime();   // Setting::~Setting
};

struct SettingInit : SettingLifetime {
    __forceinline SettingInit()
    {
        ContextScope scope(99);
        IniSettingAccess::AddToCollection(&sBethesdaOAuthId_2);
    }
};

int init_sBethesdaOAuthId()
{
    reinterpret_cast<SettingInit &>(sBethesdaOAuthId_2).SettingInit::SettingInit();
    return atexit(atexit_sBethesdaOAuthId);
}
}   // namespace ns_init_sBethesdaOAuthId

// @f4 0x142b42860
namespace ns_init_sModsURL {
// src: placeholder name init_sModsURL (dynamic initializer for 'bEnableBNetPlatform', PC_PDB_2019 0x142b42860)

extern SettingT<INISettingCollection> sModsURL_2;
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
    ContextScope(uint32_t value) : previous(etMemContextS_2) { etMemContextS_2 = value; }
    ~ContextScope() { etMemContextS_2 = previous; }
};

struct SettingLifetime {
    ~SettingLifetime();   // Setting::~Setting
};

struct SettingInit : SettingLifetime {
    __forceinline SettingInit()
    {
        ContextScope scope(99);
        IniSettingAccess::AddToCollection(&sModsURL_2);
    }
};

int init_sModsURL()
{
    reinterpret_cast<SettingInit &>(sModsURL_2).SettingInit::SettingInit();
    return atexit(atexit_sModsURL);
}
}   // namespace ns_init_sModsURL

// @f4 0x142c04750
namespace ns_atexit_iBethesdaEntitlementsProductId {
// `dynamic atexit destructor for 'iBethesdaEntitlementsProductId'' (BSModsManager.cpp)
// src: PC_PDB_2019 0x142c04750
// The object (key "iBethesdaEntitlementsProductId:Bethesda.net") is not in the shared symbol map yet, so it is referenced by address.
extern SettingT<INISettingCollection> iBethesdaEntitlementsProductId_2;

void atexit_iBethesdaEntitlementsProductId()
{
    iBethesdaEntitlementsProductId_2.~SettingT<INISettingCollection>();
}
}   // namespace ns_atexit_iBethesdaEntitlementsProductId

// @f4 0x142c047a0
namespace ns_atexit_iBethesdaLoggingProductId {
// `dynamic atexit destructor for 'iBethesdaLoggingProductId'' (BSModsManager.cpp)
// src: PC_PDB_2019 0x142c047a0
// The object (key "iBethesdaLoggingProductId:Bethesda.net") is not in the shared symbol map yet, so it is referenced by address.
extern SettingT<INISettingCollection> iBethesdaLoggingProductId_2;

void atexit_iBethesdaLoggingProductId()
{
    iBethesdaLoggingProductId_2.~SettingT<INISettingCollection>();
}
}   // namespace ns_atexit_iBethesdaLoggingProductId

// @f4 0x142c047f0
namespace ns_atexit_iBethesdaMotdProductId {
extern SettingT<INISettingCollection> iBethesdaMotdProductId;

void atexit_iBethesdaMotdProductId()
{
    iBethesdaMotdProductId.~SettingT();
}
}   // namespace ns_atexit_iBethesdaMotdProductId

// @f4 0x142c04840
namespace ns_atexit_iEnableEventLogging {
extern SettingT<INISettingCollection> iEnableEventLogging;

// src: PC_PDB_2019 0x142c04840
void atexit_iEnableEventLogging() {
    iEnableEventLogging.SettingT<INISettingCollection>::~SettingT();
}
}   // namespace ns_atexit_iEnableEventLogging

// @f4 0x142c04890
namespace ns_atexit_iEnableLogging {
// `dynamic atexit destructor for 'iEnableLogging'' (BSModsManager.cpp)
// src: PC_PDB_2019 0x142c04890
// The object (key "iEnableLogging:Bethesda.net") is not in the shared symbol map yet, so it is referenced by address.
extern SettingT<INISettingCollection> iEnableLogging_2;

void atexit_iEnableLogging()
{
    iEnableLogging_2.~SettingT<INISettingCollection>();
}
}   // namespace ns_atexit_iEnableLogging

// @f4 0x142c048e0
namespace ns_atexit_iIsLiveEventLogging {
// `dynamic atexit destructor for 'iIsLiveEventLogging'' (BSModsManager.cpp)
// src: PC_PDB_2019 0x142c048e0
// The object (key "iIsLiveEventLogging:Bethesda.net") is not in the shared symbol map yet, so it is referenced by address.
extern SettingT<INISettingCollection> iIsLiveEventLogging_2;

void atexit_iIsLiveEventLogging()
{
    iIsLiveEventLogging_2.~SettingT<INISettingCollection>();
}
}   // namespace ns_atexit_iIsLiveEventLogging

// @f4 0x142c04930
namespace ns_atexit_iMinHttpResonseStatusToLog {
extern SettingT<INISettingCollection> iMinHttpResonseStatusToLog_2;

// Atexit destructor of the INI setting iMinHttpResonseStatusToLog (BSBNetEnvironment.cpp).
// src: PC_PDB_2019 0x142c04930
void atexit_iMinHttpResonseStatusToLog()
{
    iMinHttpResonseStatusToLog_2.~SettingT();
}
}   // namespace ns_atexit_iMinHttpResonseStatusToLog

// @f4 0x142c04980
namespace ns_atexit_sAccountsURL {
// `dynamic atexit destructor for 'sAccountsURL'' (BSModsManager.cpp)
// src: PC_PDB_2019 0x142c04980
// The object (key "sAccountsURL:Bethesda.net") is not in the shared symbol map yet, so it is referenced by address.
extern SettingT<INISettingCollection> sAccountsURL_2;

void atexit_sAccountsURL()
{
    sAccountsURL_2.~SettingT<INISettingCollection>();
}
}   // namespace ns_atexit_sAccountsURL

// @f4 0x142c049d0
namespace ns_atexit_sBethesdaBeamKey {
// `dynamic atexit destructor for 'sBethesdaBeamKey'' (BSModsManager.cpp)
// src: PC_PDB_2019 0x142c049d0
// The object (key "sBethesdaBeamKey:Bethesda.net") is not in the shared symbol map yet, so it is referenced by address.
extern SettingT<INISettingCollection> sBethesdaBeamKey_2;

void atexit_sBethesdaBeamKey()
{
    sBethesdaBeamKey_2.~SettingT<INISettingCollection>();
}
}   // namespace ns_atexit_sBethesdaBeamKey

// @f4 0x142c04a20
namespace ns_atexit_sBethesdaLoggingKey {
// `dynamic atexit destructor for 'sBethesdaLoggingKey'' (BSModsManager.cpp)
// src: PC_PDB_2019 0x142c04a20
// The object (key "sBethesdaLoggingKey:Bethesda.net") is not in the shared symbol map yet, so it is referenced by address.
extern SettingT<INISettingCollection> sBethesdaLoggingKey_2;

void atexit_sBethesdaLoggingKey()
{
    sBethesdaLoggingKey_2.~SettingT<INISettingCollection>();
}
}   // namespace ns_atexit_sBethesdaLoggingKey

// @f4 0x142c04a70
namespace ns_atexit_sBethesdaOAuthId {
// `dynamic atexit destructor for 'sBethesdaOAuthId'' (BSModsManager.cpp)
// src: PC_PDB_2019 0x142c04a70
// The object (key "sBethesdaOAuthId:Bethesda.net") is not in the shared symbol map yet, so it is referenced by address.
extern SettingT<INISettingCollection> sBethesdaOAuthId_2;

void atexit_sBethesdaOAuthId()
{
    sBethesdaOAuthId_2.~SettingT<INISettingCollection>();
}
}   // namespace ns_atexit_sBethesdaOAuthId

// @f4 0x142c04ac0
namespace ns_atexit_sModsURL {
// `dynamic atexit destructor for 'sModsURL'' (BSModsManager.cpp)
// src: PC_PDB_2019 0x142c04ac0
// The object (key "sModsURL:Bethesda.net") is not in the shared symbol map yet, so it is referenced by address.
extern SettingT<INISettingCollection> sModsURL_2;

void atexit_sModsURL()
{
    sModsURL_2.~SettingT<INISettingCollection>();
}
}   // namespace ns_atexit_sModsURL
