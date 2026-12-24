// Functions of bsplatform/BSBethesdaPlatform in the original source (src: PDB 1.10.155).
#define _VARIADIC_MAX 10
#include "f4_common.h"
#include <stdlib.h>
#include <intrin.h>
#include "MemoryManager.h"
#include <functional>
#include <utility>
#include "BSTArray.h"
#include <stddef.h>

// @f4 0x142572260
namespace ns_BSPlatform_BSBethesdaPlatform_Initialize {
// ---- globals of the unit -------------------------------------------------
extern bool bEnableBNetPlatform_uValue_str;                 // bEnableBNetPlatform
extern const char string_2714[];         // "FALLOUT4"
extern const char* sLanguage_uValue_str;          // sLanguage.uValue.str
extern const char* sBNetEnvironment_uValue_str;          // sBNetEnvironment.uValue.str
extern const char string_2[];         // empty text used as the default value
extern unsigned int uBdkJobThreadCount_2;         // uBdkJobThreadCount

// ---- helpers of the platform --------------------------------------------
void BSPlatform_BSBethesdaPlatform_SetCountryCode(void* platform, const char* countryCode);
void BSPlatform_BSBethesdaPlatform_SetLanguageCode(void* platform, const char* languageCode);
void BSPlatform_BSBNetEnvironment_SetEnvironment(void* environment, const char* name, bool a, bool b, int issuerId);
unsigned __int64 bnet_impl_StringUtil_CodePointLength_char(const char* text);
void bnet_impl_detail_FixedString_Append_BSBethesdaPlatform(void* destination, const char* text);
void bnet_impl_detail_FixedString_Append_BSBethesdaPlatform_5(void* destination, const char* text, unsigned __int64 length);
void bnet_impl_detail_FixedString_Append_BSBethesdaPlatform_6(void* destination, const char* text);
void OnBDKError();
void bnet_ServerInfo_UrlPort_dtor(void* serverInfo);
void bnet_impl_StringUtil_SafeCopy_char_char_u_int64(const char* source, char* destination, unsigned __int64 size);
void bnet_ServerInfo_ctor_bnet_Gateway(void* serverInfo, unsigned char target);
void bnet_BNetOption_SetSystemEnabled(void* option, int server, bool enabled);
void bnet_BNetOption_SetJobThreadCount(void* option, unsigned int count);
int bnet_LanguageStringToEnum(const char* language);
void BSPlatform_BSCreationClubManager_Initialize(void* manager);
void BSPlatform_BSBizIntEventManager_HandleBNetInitialize(void* eventManager);

// ---- bnet value types ---------------------------------------------------
template <int N> struct FixedString {
    unsigned __int64 m_reserved;
    unsigned __int64 m_length;
    char m_buffer[N];

    void Clear() { m_length = 0; m_buffer[0] = 0; }
};

namespace bnet {
class Allocator {
public:
    void* m_allocate;
    void* m_release;
    void* m_context;
};

struct _bnet_Allocator_ctor_void_u_int64_void_void : Allocator {
    _bnet_Allocator_ctor_void_u_int64_void_void(void* (*allocate)(unsigned __int64), void (*release)(void*));
};

enum LoggerSeverity {};
enum LoggerChannel {};

struct Product {
    char m_name[128];                          // 0x00
    char m_version[32];                        // 0x80
    FixedString<256> m_beamKey;                // 0xa0
    FixedString<33> m_webPurifyKey;            // 0x1b0
    FixedString<256> m_oauthClientId;          // 0x1e8
    FixedString<33> m_applicationId;           // 0x2f8
    FixedString<256> m_notificationsProductId; // 0x330
    FixedString<33> m_gspApiKey;               // 0x440
    FixedString<256> m_bnetKey;                // 0x478
    bool m_shouldUseBeamAuth;                  // 0x588
    __int64 m_loggingProductId;                // 0x590
    FixedString<129> m_loggingSecretKey;       // 0x598
    int m_BILoggingPlatform;                   // 0x630
    bool m_automatedMetricsLogging;            // 0x634
};

struct BNetOption {
    unsigned char m_data[0x360];
    ~BNetOption();
};

struct _bnet_BNetOption_ctor : BNetOption {
    _bnet_BNetOption_ctor(const Allocator& allocator, void (*logger)(LoggerSeverity, LoggerChannel, const char*), unsigned int count, bool flag);
};

struct _bnet_MakeCallback_BSBethesdaPlatform {
    unsigned char m_data[0x150];
    _bnet_MakeCallback_BSBethesdaPlatform(void (*handler)());
    ~_bnet_MakeCallback_BSBethesdaPlatform() { m_data[0] = 0; }
};

class Gateway {
public:
    enum Environment {};
    unsigned char m_target;
};

class ServerInfo {
public:
    struct UrlPort {
        unsigned char m_data[0x230];
        ~UrlPort();
    };
    UrlPort m_ports[20];
    unsigned char m_tail[0x10];
};

struct _bnet_ServerInfo_ctor_bnet_Gateway : ServerInfo {
    _bnet_ServerInfo_ctor_bnet_Gateway(Gateway gateway);
};
}

unsigned char BSPlatform_ConvertBdk(int environment);
bnet::Gateway* bnet_Gateway_ctor_bnet_Gateway_Environment(bnet::Gateway* gateway, unsigned char environment);

// ---- platform classes ---------------------------------------------------
int bnet_BNet_Initialize(void* product, int language, void* servers, void* terminatedCallback, const bnet::_bnet_MakeCallback_BSBethesdaPlatform& callback, void* option);

namespace BSPlatform {
class BSBethesdaPlatform;

class BSBNetAccountManager {
public:
    void* m_unused0;
    void* m_unused1;
    void* m_unused2;
    void* m_unused3;
    BSBNetAccountManager(BSBethesdaPlatform* platform);
    void Initialize(int productId);
};

class BSModsManager {
public:
    void* m_unused0;
    void* m_unused1;
    void* m_unused2;
    void* m_unused3;
    void* m_unused4;
    void* m_unused5;
    void* m_unused6;
    BSModsManager(BSBethesdaPlatform* platform, BSBNetAccountManager* accountManager);
    void Initialize();
};

class BSCreationClubManager {
public:
    void* m_unused0;
    void* m_unused1;
    void* m_unused2;
    void* m_unused3;
    void* m_unused4;
    BSCreationClubManager(BSBethesdaPlatform* platform, BSBNetAccountManager* accountManager);
};

class BSCoreServicesManager {
public:
    void* m_unused0;
    void* m_unused1;
    void* m_unused2;
    void* m_unused3;
    BSCoreServicesManager(BSBethesdaPlatform* platform);
    void Initialize(int productId);
};

struct BSBNetEnvironment {
    int eEnvironment;                     // 0x00
    unsigned char m_pad04[4];
    const char* sBeamKey;                 // 0x08
    unsigned char m_pad10[8];
    const char* sOAuthId;                 // 0x18
    unsigned char m_pad20[8];
    int iEntitlementsProductId;           // 0x28
    int iMotdProductId;                   // 0x2c
    const char* sLoggingKey;              // 0x30
    unsigned char m_pad38[8];
    int iLoggingProductId;                // 0x40
    unsigned char m_pad44[0x2c];
};

struct BSString {
    const char* pString;
    void* pAllocationInfo;

    const char* c_str() const { return pString != 0 ? pString : string_2; }
};

class BSBethesdaPlatform {
public:
    unsigned char m_pad00[9];
    bool bEnablePlatform;                                  // 0x09
    bool bInitialized;                                     // 0x0a
    bool bEditor;                                          // 0x0b
    unsigned char m_pad0c[4];
    BSBNetEnvironment Environment;                         // 0x10
    BSString sCountryCode;                                 // 0x80
    BSString sLanguageCode;                                // 0x90
    BSBNetAccountManager* pAccountManager;                 // 0xa0
    BSModsManager* pModsManager;                           // 0xa8
    BSCreationClubManager* pCreationClubManager;           // 0xb0
    BSCoreServicesManager* pCoreServicesManager;           // 0xb8
    unsigned char BizIntEventManager[0x88];                // 0xc0
    unsigned char AsyncRequests[0x38];                     // 0x148
    void* pTerminatedCallback;                             // 0x180

    void Initialize(bool abEditor, int aiIssuerId);        // src: PC_PDB_2019 0x142572260
};
}

// Starts the platform services: the Bethesda.net gateway, the account, mods, Creation Club and core services managers.
void BSPlatform::BSBethesdaPlatform::Initialize(bool abEditor, int aiIssuerId)
{
    this->bEnablePlatform = bEnableBNetPlatform_uValue_str;
    this->bEditor = abEditor;

    if (this->bEnablePlatform && !this->bInitialized)
    {
        bnet::Product product;

        BSPlatform_BSBethesdaPlatform_SetCountryCode(this, 0);
        BSPlatform_BSBethesdaPlatform_SetLanguageCode(this, sLanguage_uValue_str);

        BSPlatform_BSBNetEnvironment_SetEnvironment(&this->Environment, sBNetEnvironment_uValue_str, true, this->bEditor, aiIssuerId);

        const char* pString = this->Environment.sBeamKey != 0 ? this->Environment.sBeamKey : string_2;

        product.m_beamKey.Clear();
        bnet_impl_detail_FixedString_Append_BSBethesdaPlatform(&product.m_beamKey, pString);

        product.m_webPurifyKey.Clear();
        bnet_impl_detail_FixedString_Append_BSBethesdaPlatform_5(&product.m_webPurifyKey, string_2, bnet_impl_StringUtil_CodePointLength_char(string_2));

        product.m_oauthClientId.Clear();
        product.m_applicationId.Clear();
        product.m_notificationsProductId.Clear();
        product.m_gspApiKey.Clear();
        bnet_impl_detail_FixedString_Append_BSBethesdaPlatform_5(&product.m_gspApiKey, string_2, bnet_impl_StringUtil_CodePointLength_char(string_2));

        product.m_bnetKey.Clear();
        product.m_shouldUseBeamAuth = true;
        product.m_loggingProductId = 0;
        product.m_loggingSecretKey.Clear();
        product.m_BILoggingPlatform = 0;
        product.m_automatedMetricsLogging = true;

        bnet_impl_StringUtil_SafeCopy_char_char_u_int64(string_2, product.m_name, 0x80);
        bnet_impl_StringUtil_SafeCopy_char_char_u_int64(string_2, product.m_version, 0x20);
        bnet_impl_StringUtil_SafeCopy_char_char_u_int64(string_2714, product.m_name, 0x80);

        product.m_shouldUseBeamAuth = true;

        const char* pOAuthId = this->Environment.sOAuthId != 0 ? this->Environment.sOAuthId : string_2;
        product.m_oauthClientId.Clear();
        bnet_impl_detail_FixedString_Append_BSBethesdaPlatform(&product.m_oauthClientId, pOAuthId);

        const char* pLoggingKey = this->Environment.sLoggingKey != 0 ? this->Environment.sLoggingKey : string_2;
        product.m_loggingSecretKey.Clear();
        bnet_impl_detail_FixedString_Append_BSBethesdaPlatform_6(&product.m_loggingSecretKey, pLoggingKey);

        product.m_loggingProductId = this->Environment.iLoggingProductId;
        product.m_automatedMetricsLogging = false;

        bnet::Gateway gateway;
        bnet::_bnet_ServerInfo_ctor_bnet_Gateway servers(*bnet_Gateway_ctor_bnet_Gateway_Environment(&gateway, BSPlatform_ConvertBdk(this->Environment.eEnvironment)));

        bnet::_bnet_BNetOption_ctor options(bnet::_bnet_Allocator_ctor_void_u_int64_void_void(malloc, free), 0, 4, false);
        bnet_BNetOption_SetSystemEnabled(&options, 5, true);
        bnet_BNetOption_SetSystemEnabled(&options, 15, true);
        bnet_BNetOption_SetSystemEnabled(&options, 4, true);
        bnet_BNetOption_SetSystemEnabled(&options, 14, true);
        bnet_BNetOption_SetSystemEnabled(&options, 2, true);
        bnet_BNetOption_SetSystemEnabled(&options, 6, true);
        bnet_BNetOption_SetSystemEnabled(&options, 10, true);
        bnet_BNetOption_SetJobThreadCount(&options, uBdkJobThreadCount_2);


        int bnetResult = bnet_BNet_Initialize(&product,
                                       bnet_LanguageStringToEnum(this->sLanguageCode.c_str()),
                                       &servers,
                                       this->pTerminatedCallback, bnet::_bnet_MakeCallback_BSBethesdaPlatform(OnBDKError), &options);

        if (bnetResult == 0)
        {
            this->bInitialized = true;

            if (this->pAccountManager == 0)
            {
                BSBNetAccountManager* pManager = new BSBNetAccountManager(this);
                this->pAccountManager = pManager;
                if (pManager != 0)
                    pManager->Initialize(this->Environment.iEntitlementsProductId);
            }

            if (this->pModsManager == 0)
            {
                this->pModsManager = new BSModsManager(this, this->pAccountManager);
                if (this->pModsManager != 0)
                    this->pModsManager->Initialize();
            }

            if (this->pCreationClubManager == 0)
            {
                this->pCreationClubManager = new BSCreationClubManager(this, this->pAccountManager);
                if (this->pCreationClubManager != 0)
                    BSPlatform_BSCreationClubManager_Initialize(this->pCreationClubManager);
            }

            if (this->pCoreServicesManager == 0)
            {
                this->pCoreServicesManager = new BSCoreServicesManager(this);
                if (this->pCoreServicesManager != 0)
                    this->pCoreServicesManager->Initialize(this->Environment.iMotdProductId);
            }

            BSPlatform_BSBizIntEventManager_HandleBNetInitialize(this->BizIntEventManager);
        }
    }
}
}   // namespace ns_BSPlatform_BSBethesdaPlatform_Initialize

// @f4 0x142572740
namespace ns_BSPlatform_BSBethesdaPlatform_Shutdown {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* manager, void* state);

struct PlatformServices {
    uint8_t unk00[0xa0];
    void* accountManager;
    void* modsManager;
    void* contentManager;
    void* coreServices;
    uint8_t eventManager[8];
};

void BSPlatform_BSBizIntEventManager_HandleBNetShutdown(void* eventManager);
void BSPlatform_BSCoreServicesManager_Shutdown(void* manager);
void BSPlatform_BSCreationClubManager_Shutdown(void* manager);
void BSPlatform_BSModsManager_Shutdown(void* manager);
void BSPlatform_BSBNetAccountManager_Shutdown(void* manager);
void bnet_BNet_Terminate();
void BSPlatform_BSCoreServicesManager_dtor(void* manager);
void BSPlatform_BSCreationClubManager_dtor(void* manager);
void BSPlatform_BSModsManager_dtor(void* manager);
void BSPlatform_BSBNetAccountManager_dtor(void* manager);

// Shuts down the platform services, then destroys and frees each manager.
void BSPlatform_BSBethesdaPlatform_Shutdown(PlatformServices* services)
{
    BSPlatform_BSBizIntEventManager_HandleBNetShutdown(services->eventManager);
    if (services->coreServices) {
        BSPlatform_BSCoreServicesManager_Shutdown(services->coreServices);
    }
    if (services->contentManager) {
        BSPlatform_BSCreationClubManager_Shutdown(services->contentManager);
    }
    if (services->modsManager) {
        BSPlatform_BSModsManager_Shutdown(services->modsManager);
    }
    if (services->accountManager) {
        BSPlatform_BSBNetAccountManager_Shutdown(services->accountManager);
    }
    bnet_BNet_Terminate();

    void* coreServices = services->coreServices;
    if (coreServices) {
        BSPlatform_BSCoreServicesManager_dtor(coreServices);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(coreServices, false);
    }
    void* contentManager = services->contentManager;
    services->coreServices = 0;
    if (contentManager) {
        BSPlatform_BSCreationClubManager_dtor(contentManager);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(contentManager, false);
    }
    void* modsManager = services->modsManager;
    services->contentManager = 0;
    if (modsManager) {
        BSPlatform_BSModsManager_dtor(modsManager);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(modsManager, false);
    }
    void* accountManager = services->accountManager;
    services->modsManager = 0;
    if (accountManager) {
        BSPlatform_BSBNetAccountManager_dtor(accountManager);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(accountManager, false);
    }
    services->accountManager = 0;
}
}   // namespace ns_BSPlatform_BSBethesdaPlatform_Shutdown

// @f4 0x1425728f0
namespace ns_BSPlatform_BSBethesdaPlatform_Update {
struct Object;

struct Object
{
	char pad00[0x9];
	unsigned char u9;
	unsigned char ua;
	char pad0b[0x95];
	unsigned __int64 ua0;
	unsigned __int64 ua8;
	unsigned __int64 ub0;
	unsigned __int64 ub8;
};

void bnet_BNet_Pump();
void BSPlatform_BSBNetAccountManager_Update(unsigned __int64);
void BSPlatform_BSModsManager_Update(unsigned __int64);
void BSPlatform_BSCreationClubManager_Update(unsigned __int64);
void BSPlatform_BSCoreServicesManager_Update(unsigned __int64);

void BSPlatform_BSBethesdaPlatform_Update(Object* apThis)
{
	if (apThis->u9)
	{
	if (apThis->ua)
	{
	bnet_BNet_Pump();
	unsigned __int64 v0 = apThis->ua0;
	if (v0)
	{
	BSPlatform_BSBNetAccountManager_Update(v0);
	}
	unsigned __int64 v1 = apThis->ua8;
	if (v1)
	{
	BSPlatform_BSModsManager_Update(v1);
	}
	unsigned __int64 v2 = apThis->ub0;
	if (v2)
	{
	BSPlatform_BSCreationClubManager_Update(v2);
	}
	unsigned __int64 v3 = apThis->ub8;
	if (v3)
	{
	BSPlatform_BSCoreServicesManager_Update(v3);
	return;
	}
	}
	}
}
}   // namespace ns_BSPlatform_BSBethesdaPlatform_Update

// @f4 0x142572960
namespace ns_BSPlatform_BSBethesdaPlatform_IsLoggedIn {
struct UpdateHandler;

struct UpdateState
{
    void* dispatch;
    bool active;
    bool attached;
    bool ready;
    uint8_t instanceData[0x95];
    UpdateHandler* handler;
};

bool BSPlatform_BSBNetAccountManager_IsLoggedIn(UpdateHandler* handler, bool advance);

bool BSPlatform_BSBethesdaPlatform_IsLoggedIn(const UpdateState* state, bool advance)
{
    if (state->attached && state->ready)
    {
        UpdateHandler* handler = state->handler;
        if (handler)
        {
            return BSPlatform_BSBNetAccountManager_IsLoggedIn(handler, advance);
        }
    }
    return false;
}
}   // namespace ns_BSPlatform_BSBethesdaPlatform_IsLoggedIn

// @f4 0x142572990
namespace ns_BSPlatform_BSBethesdaPlatform_Login {
extern int BSPlatform_BSBNetAccountManager_Login(void* object);

class Object
{
public:
    int BSPlatform_BSBethesdaPlatform_Login();

    uint8_t unknown000[0x9];
    uint8_t unknown009;
    uint8_t unknown00a[0x96];
    void* unknown0a0;
};

int Object::BSPlatform_BSBethesdaPlatform_Login()
{
    if (unknown009 != 0) {
        if (unknown0a0 != NULL)
            return BSPlatform_BSBNetAccountManager_Login(unknown0a0);
        return 6;
    }
    return 5;
}
}   // namespace ns_BSPlatform_BSBethesdaPlatform_Login

// @f4 0x1425729c0
namespace ns_BSPlatform_BSBethesdaPlatform_LoginAsync {
namespace BSPlatform
{
    enum BNetResult { BNET_OK = 0 };

    typedef std::function<void (BNetResult, uint64_t)> LoginCallback;

    class BSBNetAccountManager
    {
    public:
        uint64_t LoginAsync(const char* apUsername, const char* apPassword, LoginCallback aCallback);
    };

    class BSBethesdaPlatform
    {
    public:
        virtual ~BSBethesdaPlatform();
        uint64_t LoginAsync(const char* apUsername, const char* apPassword, LoginCallback aCallback);

        char pad08[1];
        bool bEnablePlatform;                   // 0x09
        char pad0a[0xa0 - 0x0a];
        BSBNetAccountManager* pAccountManager;  // 0xa0
    };

    // src: PC_PDB_2019 0x1425729c0
    uint64_t BSBethesdaPlatform::LoginAsync(const char* apUsername, const char* apPassword, LoginCallback aCallback)
    {
        uint64_t result = (uint64_t)-1;
        if (bEnablePlatform && pAccountManager)
            result = pAccountManager->LoginAsync(apUsername, apPassword, aCallback);
        return result;
    }
}
}   // namespace ns_BSPlatform_BSBethesdaPlatform_LoginAsync

// @f4 0x142572ae0
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBethesdaPlatform_LoginSteamAsync {
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(int32_t, uint64_t)> Fn_142572ae0;

} // namespace BSPlatform

typedef BSPlatform::Fn_142572ae0 Fn_t;
extern uint64_t BSPlatform_BSBNetAccountManager_LoginSteamAsync(void* apMgr, void*, uint64_t, Fn_t);

namespace BSPlatform {

struct SubMgr {
    uint8_t dummy;
};

struct Platform {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x96];
    SubMgr* pMgr;

    uint64_t LoginSteamAsync(void* apData, uint64_t uSize, Fn_t cb);
};

// Forwards LoginSteamAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142572ae0
uint64_t Platform::LoginSteamAsync(void* apData, uint64_t uSize, Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSBNetAccountManager_LoginSteamAsync(pMgr, apData, uSize, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBethesdaPlatform_LoginSteamAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142572c00
namespace ns_BSPlatform_BSBethesdaPlatform_LoginPS4Async {
// src: PDB 1.10.155


namespace BSPlatform
{
enum BNetResult
{
    BNET_RESULT_OK = 0
};

class BSBNetAccountManager;

class BSBethesdaPlatform
{
public:
    uint64_t LoginPS4Async(std::function<void(BNetResult, uint64_t)> callback);

private:
    uint8_t m_unk00[0x09];                    // 0x000
    bool m_bReady;                            // 0x009
    uint8_t m_unk0A[0x96];                    // 0x00A
    BSBNetAccountManager* m_pAccountManager;  // 0x0A0
};

class BSBNetAccountManager
{
public:
    uint64_t LoginPS4Async(std::function<void(BNetResult, uint64_t)> callback);
};

uint64_t BSBethesdaPlatform::LoginPS4Async(std::function<void(BNetResult, uint64_t)> callback)
{
    uint64_t result = (uint64_t)-1;
    if (m_bReady && m_pAccountManager)
        result = m_pAccountManager->LoginPS4Async(callback);
    return result;
}
}  // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBethesdaPlatform_LoginPS4Async

// @f4 0x142572d00
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBethesdaPlatform_LoginXboxOneAsync {
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(int32_t, uint64_t)> Fn_142572d00;

} // namespace BSPlatform

typedef BSPlatform::Fn_142572d00 Fn_t;
extern uint64_t BSPlatform_BSBNetAccountManager_LoginXboxOneAsync(void* apMgr, Fn_t);

namespace BSPlatform {

struct SubMgr {
    uint8_t dummy;
};

struct Platform {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x96];
    SubMgr* pMgr;

    uint64_t LoginXboxOneAsync(Fn_t cb);
};

// Forwards LoginXboxOneAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142572d00
uint64_t Platform::LoginXboxOneAsync(Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSBNetAccountManager_LoginXboxOneAsync(pMgr, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBethesdaPlatform_LoginXboxOneAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142572dd0
namespace ns_BSPlatform_BSBethesdaPlatform_Logout {
struct BSPlatform_BSBethesdaPlatform_Logout_Target
{
    uint8_t unk00[0x9];
    uint8_t flag;
    uint8_t unk0a[0x90];
    void* unk0a0;
};

extern "C" int32_t BSPlatform_BSBNetAccountManager_Logout(void* self);

extern "C" int32_t BSPlatform_BSBethesdaPlatform_Logout(BSPlatform_BSBethesdaPlatform_Logout_Target* self)
{
    if (self->flag != 0)
    {
        if (self->unk0a0 != nullptr)
        {
            return BSPlatform_BSBNetAccountManager_Logout(self->unk0a0);
        }

        return 6;
    }

    return 5;
}
}   // namespace ns_BSPlatform_BSBethesdaPlatform_Logout

// @f4 0x142572e00
namespace ns_BSPlatform_BSBethesdaPlatform_GetDefaultNewsOptIn {
extern const char string_2;
extern const char* bnet_CountryEnumToString(uint32_t id);

struct LocalizedForm
{
    uint8_t unk00[0x80];
    const char* name;
    uint16_t nameLength;
};

static inline const char* nameOf(LocalizedForm* form)
{
    return form->name != 0 ? form->name : &string_2;
}

bool BSPlatform_BSBethesdaPlatform_GetDefaultNewsOptIn(LocalizedForm* form)
{
    bool result = false;
    if (form->nameLength != 0) {
        if (_stricmp(nameOf(form), bnet_CountryEnumToString(0xe2)) == 0 || _stricmp(nameOf(form), bnet_CountryEnumToString(0x1d)) == 0 || _stricmp(nameOf(form), bnet_CountryEnumToString(0xaf)) == 0 || _stricmp(nameOf(form), bnet_CountryEnumToString(0xd9)) == 0)
            result = true;
    }
    return result;
}
}   // namespace ns_BSPlatform_BSBethesdaPlatform_GetDefaultNewsOptIn

// @f4 0x142572f40
namespace ns_BSPlatform_BSBethesdaPlatform_CreateQuickAccountAsync {
namespace BSPlatform
{
    enum BNetResult { BNetResult_None };

    class BSBNetAccountInfo;

    class BSBNetAccountManager
    {
    public:
        unsigned __int64 CreateQuickAccountAsync(const BSBNetAccountInfo& arAccountInfo, std::function<void (BNetResult, unsigned __int64)> aCallback);
    };

    class BSBethesdaPlatform
    {
    public:
        virtual ~BSBethesdaPlatform();

        // src: PC_PDB_2019 0x142572f40
        unsigned __int64 CreateQuickAccountAsync(const BSBNetAccountInfo& arAccountInfo, std::function<void (BNetResult, unsigned __int64)> aCallback);

        char pad08;
        bool bEnablePlatform;               // 0x09
        char pad0a[0xa0 - 0x0a];
        BSBNetAccountManager* pAccountManager;        // 0xa0
    };

    unsigned __int64 BSBethesdaPlatform::CreateQuickAccountAsync(const BSBNetAccountInfo& arAccountInfo, std::function<void (BNetResult, unsigned __int64)> aCallback)
    {
        unsigned __int64 id = (unsigned __int64)-1;
        if (bEnablePlatform && pAccountManager)
            id = pAccountManager->CreateQuickAccountAsync(arAccountInfo, aCallback);
        return id;
    }
}
}   // namespace ns_BSPlatform_BSBethesdaPlatform_CreateQuickAccountAsync

// @f4 0x142573050
namespace ns_BSPlatform_BSBethesdaPlatform_IsAccountLinkableAsync {
template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
};

template <class T, template <class> class Buffer>
struct BSTSDMTraits
{
};

// Two empty bases: the Visual C++ layout gives the singleton base one byte (members start at +0x09).
template <class Traits>
struct BSTSingletonSDMBase : public Traits, public BSTSingletonSDMOpStaticBuffer<Traits>
{
};

template <class T, template <class> class Buffer>
class BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T, Buffer> >
{
};

namespace BSPlatform
{
enum BNetResult
{
};

class BSBNetAccountManager
{
public:
    unsigned __int64 IsAccountLinkableAsync(std::function<void(BNetResult, unsigned __int64)> aCallback);
};

class BSBethesdaPlatform : public BSTSingletonSDM<BSBethesdaPlatform, BSTSingletonSDMOpStaticBuffer>
{
public:
    virtual ~BSBethesdaPlatform();

    unsigned __int64 IsAccountLinkableAsync(std::function<void(BNetResult, unsigned __int64)> aCallback);

    bool bEnablePlatform;  // +0x09
    bool bInitialized;     // +0x0a
    bool bEditor;          // +0x0b
    char m_pad0c[0xa0 - 0x0c];
    BSBNetAccountManager* pAccountManager;  // +0xa0
};

// src: PC_PDB_2019 0x142573050 (BSPlatform/BSBethesdaPlatform.cpp)
// BSBethesdaPlatform::IsAccountLinkableAsync: forwards the request to the account manager when the platform is on.
unsigned __int64 BSBethesdaPlatform::IsAccountLinkableAsync(std::function<void(BNetResult, unsigned __int64)> aCallback)
{
    unsigned __int64 uiRequestID = (unsigned __int64)-1;
    if (bEnablePlatform && pAccountManager)
    {
        uiRequestID = pAccountManager->IsAccountLinkableAsync(aCallback);
    }
    return uiRequestID;
}

}  // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBethesdaPlatform_IsAccountLinkableAsync

// @f4 0x142573150
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBethesdaPlatform_LinkSteamAsync {
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(int32_t, uint64_t)> Fn_142573150;

} // namespace BSPlatform

typedef BSPlatform::Fn_142573150 Fn_t;
extern uint64_t BSPlatform_BSBNetAccountManager_LinkSteamAsync(void* apMgr, void*, uint64_t, Fn_t);

namespace BSPlatform {

struct SubMgr {
    uint8_t dummy;
};

struct Platform {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x96];
    SubMgr* pMgr;

    uint64_t LinkSteamAsync(void* apData, uint64_t uSize, Fn_t cb);
};

// Forwards LinkSteamAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142573150
uint64_t Platform::LinkSteamAsync(void* apData, uint64_t uSize, Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSBNetAccountManager_LinkSteamAsync(pMgr, apData, uSize, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBethesdaPlatform_LinkSteamAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142573270
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBethesdaPlatform_LinkPS4Async {
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(int32_t, uint64_t)> Fn_142573270;

} // namespace BSPlatform

typedef BSPlatform::Fn_142573270 Fn_t;
extern uint64_t BSPlatform_BSBNetAccountManager_LinkPS4Async(void* apMgr, Fn_t);

namespace BSPlatform {

struct SubMgr {
    uint8_t dummy;
};

struct Platform {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x96];
    SubMgr* pMgr;

    uint64_t LinkPS4Async(Fn_t cb);
};

// Forwards LinkPS4Async request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142573270
uint64_t Platform::LinkPS4Async(Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSBNetAccountManager_LinkPS4Async(pMgr, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBethesdaPlatform_LinkPS4Async
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142573370
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBethesdaPlatform_LinkXboxOneAsync {
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(int32_t, uint64_t)> Fn_142573370;

} // namespace BSPlatform

typedef BSPlatform::Fn_142573370 Fn_t;
extern uint64_t BSPlatform_BSBNetAccountManager_LinkXboxOneAsync(void* apMgr, Fn_t);

namespace BSPlatform {

struct SubMgr {
    uint8_t dummy;
};

struct Platform {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x96];
    SubMgr* pMgr;

    uint64_t LinkXboxOneAsync(Fn_t cb);
};

// Forwards LinkXboxOneAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142573370
uint64_t Platform::LinkXboxOneAsync(Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSBNetAccountManager_LinkXboxOneAsync(pMgr, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBethesdaPlatform_LinkXboxOneAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142573470
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBethesdaPlatform_UnlinkSteamAsync {
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(int32_t, uint64_t)> Fn_142573470;

} // namespace BSPlatform

typedef BSPlatform::Fn_142573470 Fn_t;
extern uint64_t BSPlatform_BSBNetAccountManager_UnlinkSteamAsync(void* apMgr, const void*, Fn_t);

namespace BSPlatform {

struct SubMgr {
    uint8_t dummy;
};

struct Platform {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x96];
    SubMgr* pMgr;

    uint64_t UnlinkSteamAsync(const void* apArg, Fn_t cb);
};

// Forwards UnlinkSteamAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142573470
uint64_t Platform::UnlinkSteamAsync(const void* apArg, Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSBNetAccountManager_UnlinkSteamAsync(pMgr, apArg, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBethesdaPlatform_UnlinkSteamAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142573580
namespace ns_BSPlatform_BSBethesdaPlatform_UnlinkPS4Async {
namespace BSPlatform {

enum BNetResult {
    BNET_RESULT_OK = 0
};

class BSBNetAccountManager {
public:
    unsigned long long UnlinkPS4Async(char const* apPassword, std::function<void(BNetResult, unsigned long long)> aCallback);
};

class BSBethesdaPlatform {
public:
    unsigned long long UnlinkPS4Async(char const* apPassword, std::function<void(BNetResult, unsigned long long)> aCallback);

private:
    char m_pad0[9];
    bool bEnablePlatform;
    char m_pad1[0x96];
    BSBNetAccountManager* pAccountManager;
    char m_pad2[0x188 - 0xa8];
};

}

// src: PC_PDB_2019 0x142573580
unsigned long long BSPlatform::BSBethesdaPlatform::UnlinkPS4Async(char const* apPassword, std::function<void (BSPlatform::BNetResult, unsigned long long)> aCallback)
{
    unsigned long long result = (unsigned long long)-1;
    if (bEnablePlatform && pAccountManager != 0)
        result = pAccountManager->UnlinkPS4Async(apPassword, aCallback);
    return result;
}
}   // namespace ns_BSPlatform_BSBethesdaPlatform_UnlinkPS4Async

// @f4 0x142573690
namespace ns_BSPlatform_BSBethesdaPlatform_UnlinkXboxOneAsync {
namespace BSPlatform
{
    enum BNetResult { BNetResult_None };

    class BSBNetAccountManager
    {
    public:
        unsigned __int64 UnlinkXboxOneAsync(const char* apPassword, std::function<void (BNetResult, unsigned __int64)> aCallback);
    };

    class BSBethesdaPlatform
    {
    public:
        virtual ~BSBethesdaPlatform();

        // src: PC_PDB_2019 0x142573690
        unsigned __int64 UnlinkXboxOneAsync(const char* apPassword, std::function<void (BNetResult, unsigned __int64)> aCallback);

        char pad08;
        bool bEnablePlatform;               // 0x09
        char pad0a[0xa0 - 0x0a];
        BSBNetAccountManager* pAccountManager;        // 0xa0
    };

    unsigned __int64 BSBethesdaPlatform::UnlinkXboxOneAsync(const char* apPassword, std::function<void (BNetResult, unsigned __int64)> aCallback)
    {
        unsigned __int64 id = (unsigned __int64)-1;
        if (bEnablePlatform && pAccountManager)
            id = pAccountManager->UnlinkXboxOneAsync(apPassword, aCallback);
        return id;
    }
}
}   // namespace ns_BSPlatform_BSBethesdaPlatform_UnlinkXboxOneAsync

// @f4 0x1425737a0
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBethesdaPlatform_VerifyLinkAsync {
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(int32_t, uint64_t)> Fn_1425737a0;

} // namespace BSPlatform

typedef BSPlatform::Fn_1425737a0 Fn_t;
extern uint64_t BSPlatform_BSBNetAccountManager_VerifyLinkAsync(void* apMgr, int32_t, Fn_t);

namespace BSPlatform {

struct SubMgr {
    uint8_t dummy;
};

struct Platform {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x96];
    SubMgr* pMgr;

    uint64_t VerifyLinkAsync(int32_t ePlatform, Fn_t cb);
};

// Forwards VerifyLinkAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x1425737a0
uint64_t Platform::VerifyLinkAsync(int32_t ePlatform, Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSBNetAccountManager_VerifyLinkAsync(pMgr, ePlatform, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBethesdaPlatform_VerifyLinkAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425738a0
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBethesdaPlatform_RequestCodeAsync {
#define _VARIADIC_MAX 10

// src: PC_PDB_2019 0x1425738a0
//
// BSBethesdaPlatform::RequestCodeAsync forwards the caller's completion handler to the
// account manager and reports its request id; an uninitialised platform answers with an
// invalid id.

namespace BSPlatform
{
enum BNetResult
{
	BNetResult_None
};

class BSBNetAccountManager
{
public:
	unsigned __int64 RequestCodeAsync(std::function<void(BNetResult, unsigned __int64)> aCallback);
};

class BSBethesdaPlatform
{
public:
	virtual ~BSBethesdaPlatform();

	char pad_0008[1];
	bool bEnablePlatform;
	bool bInitialized;
	bool bEditor;
	char pad_000c[4];
	char pad_0010[0x90];
	BSBNetAccountManager* pAccountManager;

	unsigned __int64 RequestCodeAsync(std::function<void(BNetResult, unsigned __int64)> aCallback);
};

unsigned __int64 BSBethesdaPlatform::RequestCodeAsync(std::function<void(BNetResult, unsigned __int64)> aCallback)
{
	unsigned __int64 uiRequest = (unsigned __int64)-1;
	if (bEnablePlatform && pAccountManager)
		uiRequest = pAccountManager->RequestCodeAsync(aCallback);
	return uiRequest;
}
}
}   // namespace ns_BSPlatform_BSBethesdaPlatform_RequestCodeAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425739a0
namespace ns_BSPlatform_BSBethesdaPlatform_VerifyCodeAsync {
// The singleton base holds one byte of its own state (not used here).
template <class T, class Policy> struct BSTSingletonSDM
{
	char state;
};

struct BSTSingletonSDMOpStaticBuffer
{
};

namespace BSPlatform
{
	enum BNetResult
	{
	};

	class BSBNetAccountManager
	{
	public:
		unsigned __int64 VerifyCodeAsync(const char* apOTPCode, std::function<void(BNetResult, unsigned __int64)> aCallback);
	};

	class BSBethesdaPlatform : public BSTSingletonSDM<BSBethesdaPlatform, BSTSingletonSDMOpStaticBuffer>
	{
	public:
		virtual ~BSBethesdaPlatform();

		bool bEnablePlatform;
		bool bInitialized;
		bool bEditor;

		BSBNetAccountManager* AccountManager() const { return *(BSBNetAccountManager* const*)((const char*)this + 0xa0); }

		unsigned __int64 VerifyCodeAsync(const char* apOTPCode, std::function<void(BNetResult, unsigned __int64)> aCallback);
	};

	// src: PC_PDB_2019 0x1425739a0
	unsigned __int64 BSBethesdaPlatform::VerifyCodeAsync(const char* apOTPCode, std::function<void(BNetResult, unsigned __int64)> aCallback)
	{
		unsigned __int64 requestID = (unsigned __int64)-1;
		if (bEnablePlatform && AccountManager())
			requestID = AccountManager()->VerifyCodeAsync(apOTPCode, aCallback);
		return requestID;
	}
}
}   // namespace ns_BSPlatform_BSBethesdaPlatform_VerifyCodeAsync

// @f4 0x142573ab0
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBethesdaPlatform_GetLegalDocumentsListAsync {
enum BNetResult {};
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(BNetResult, uint64_t)> Fn_142573ab0;

} // namespace BSPlatform

typedef BSPlatform::Fn_142573ab0 Fn_t;
extern uint64_t BSPlatform_BSBNetAccountManager_GetLegalDocumentsListAsync(void* apMgr, bool, Fn_t);

namespace BSPlatform {

struct SubMgr {
    uint8_t dummy;
};

struct Platform {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x96];
    SubMgr* pMgr;

    uint64_t GetLegalDocumentsListAsync(bool bArg, Fn_t cb);
};

// Forwards GetLegalDocumentsListAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142573ab0
uint64_t Platform::GetLegalDocumentsListAsync(bool bArg, Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSBNetAccountManager_GetLegalDocumentsListAsync(pMgr, bArg, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBethesdaPlatform_GetLegalDocumentsListAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142573bc0
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBethesdaPlatform_GetUnacceptedLegalDocumentsListAsync {
enum BNetResult {};
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(BNetResult, uint64_t)> Fn_142573bc0;

} // namespace BSPlatform

typedef BSPlatform::Fn_142573bc0 Fn_t;
extern uint64_t BSPlatform_BSBNetAccountManager_GetUnacceptedLegalDocumentsListAsync(void* apMgr, Fn_t);

namespace BSPlatform {

struct SubMgr {
    uint8_t dummy;
};

struct Platform {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x96];
    SubMgr* pMgr;

    uint64_t GetUnacceptedLegalDocumentsListAsync(Fn_t cb);
};

// Forwards GetUnacceptedLegalDocumentsListAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142573bc0
uint64_t Platform::GetUnacceptedLegalDocumentsListAsync(Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSBNetAccountManager_GetUnacceptedLegalDocumentsListAsync(pMgr, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBethesdaPlatform_GetUnacceptedLegalDocumentsListAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142573cc0
namespace ns_BSPlatform_BSBethesdaPlatform_AcceptLegalDocumentAsync {
// src: PC_PDB_2019 0x142573cc0
namespace BSPlatform
{
    enum BNetResult { };

    class BSBNetAccountManager
    {
    public:
        unsigned __int64 AcceptLegalDocumentAsync(int aiDocumentId, std::function<void (BNetResult, unsigned __int64)> aCallback);
    };

    class BSBethesdaPlatform
    {
    public:
        unsigned __int64 AcceptLegalDocumentAsync(int aiDocumentId, std::function<void (BNetResult, unsigned __int64)> aCallback);

        uint8_t pad00[9];
        bool bInitialized;                         // 0x09
        uint8_t pad0a[0xa0 - 0x0a];
        BSBNetAccountManager* pAccountManager;     // 0xa0
    };

    // Forwards the request to the account manager once the platform is ready; otherwise returns an invalid id.
    unsigned __int64 BSBethesdaPlatform::AcceptLegalDocumentAsync(int aiDocumentId, std::function<void (BNetResult, unsigned __int64)> aCallback)
    {
        unsigned __int64 requestId = (unsigned __int64)-1;
        if (bInitialized && pAccountManager)
            requestId = pAccountManager->AcceptLegalDocumentAsync(aiDocumentId, aCallback);
        return requestId;
    }
}
}   // namespace ns_BSPlatform_BSBethesdaPlatform_AcceptLegalDocumentAsync

// @f4 0x142573dc0
namespace ns_BSPlatform_BSBethesdaPlatform_GetEntitlementsListAsync {
template <class T, class A> class BSTArray;

namespace BSPlatform
{
    enum BNetResult { BNET_OK = 0 };
    class BSEntitlement;

    typedef std::function<void (BNetResult, uint64_t, const BSTArray<BSEntitlement, BSTArrayHeapAllocator>&)> EntitlementsCallback;

    class BSBNetAccountManager
    {
    public:
        uint64_t GetEntitlementsListAsync(EntitlementsCallback aCallback);
    };

    class BSBethesdaPlatform
    {
    public:
        virtual ~BSBethesdaPlatform();
        uint64_t GetEntitlementsListAsync(EntitlementsCallback aCallback);

        char pad08[1];
        bool bEnablePlatform;                   // 0x09
        char pad0a[0xa0 - 0x0a];
        BSBNetAccountManager* pAccountManager;  // 0xa0
    };

    // src: PC_PDB_2019 0x142573dc0
    uint64_t BSBethesdaPlatform::GetEntitlementsListAsync(EntitlementsCallback aCallback)
    {
        uint64_t result = (uint64_t)-1;
        if (bEnablePlatform && pAccountManager)
            result = pAccountManager->GetEntitlementsListAsync(aCallback);
        return result;
    }
}
}   // namespace ns_BSPlatform_BSBethesdaPlatform_GetEntitlementsListAsync

// @f4 0x142573ec0
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBethesdaPlatform_CreateUGCAsync {
enum BNetResult {};
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(BNetResult, uint64_t)> Fn_142573ec0;

} // namespace BSPlatform

typedef BSPlatform::Fn_142573ec0 Fn_t;
extern uint64_t BSPlatform_BSModsManager_CreateUGCAsync(void* apMgr, const void*, Fn_t);

namespace BSPlatform {

struct SubMgr {
    uint8_t dummy;
};

struct Platform {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x9e];
    SubMgr* pMgr;

    uint64_t CreateUGCAsync(const void* apArg, Fn_t cb);
};

// Forwards CreateUGCAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142573ec0
uint64_t Platform::CreateUGCAsync(const void* apArg, Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSModsManager_CreateUGCAsync(pMgr, apArg, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBethesdaPlatform_CreateUGCAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142573fd0
namespace ns_BSPlatform_BSBethesdaPlatform_UpdateUGCAsync {
// src: PC_PDB_2019 0x142573fd0

namespace BSPlatform
{
enum BNetResult
{
    BNETRESULT_OK = 0,
    BNETRESULT_FAIL = 1
};

class BSUserContent;
class BSNetAccountManager;

class DynamicMemoryManagementPol
{
};

class BSModsManager
{
public:
    unsigned __int64 UpdateUGCAsync(const BSUserContent& arContent,
                                    std::function<void(BNetResult, unsigned __int64)> aCallback);
};

class BSBNetEnvironment
{
public:
    // Engine environment state; the pack fixes its 112-byte footprint, not its internals.
    unsigned __int64 m_state[14];
};

template <typename T, int N, typename Alloc>
class BSStringT
{
public:
    T* m_data;
    int m_length;
    int m_capacity;
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

class BSBethesdaPlatform
{
public:
    virtual ~BSBethesdaPlatform();

    unsigned __int64 UpdateUGCAsync(const BSUserContent& arContent,
                                    std::function<void(BNetResult, unsigned __int64)> aCallback);

private:
    unsigned char m_singletonBase;

public:
    bool bEnablePlatform;
    bool bInitialized;
    bool bEditor;
    BSBNetEnvironment Environment;
    BSString sCountryCode;
    BSString sLanguageCode;
    BSNetAccountManager* pAccountManager;
    BSModsManager* pModsManager;
};

unsigned __int64 BSBethesdaPlatform::UpdateUGCAsync(const BSUserContent& arContent,
                                                    std::function<void(BNetResult, unsigned __int64)> aCallback)
{
    unsigned __int64 uiRequestId = (unsigned __int64)-1;
    if (bEnablePlatform && pModsManager)
        uiRequestId = pModsManager->UpdateUGCAsync(arContent, aCallback);
    return uiRequestId;
}
}
}   // namespace ns_BSPlatform_BSBethesdaPlatform_UpdateUGCAsync

// @f4 0x1425740e0
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBethesdaPlatform_GetUGCAsync {
enum BNetResult {};
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(BNetResult, uint64_t)> Fn_1425740e0;

} // namespace BSPlatform

typedef BSPlatform::Fn_1425740e0 Fn_t;
extern uint64_t BSPlatform_BSModsManager_GetUGCAsync(void* apMgr, const void*, Fn_t);

namespace BSPlatform {

struct SubMgr {
    uint8_t dummy;
};

struct Platform {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x9e];
    SubMgr* pMgr;

    uint64_t GetUGCAsync(const void* apArg, Fn_t cb);
};

// Forwards GetUGCAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x1425740e0
uint64_t Platform::GetUGCAsync(const void* apArg, Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSModsManager_GetUGCAsync(pMgr, apArg, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBethesdaPlatform_GetUGCAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425741f0
namespace ns_BSPlatform_BSBethesdaPlatform_DeleteUGCAsync {
namespace BSPlatform
{
    enum BNetResult { BNetResult_None };

    class BSModsManager
    {
    public:
        unsigned __int64 DeleteUGCAsync(const char* apContentId, std::function<void (BNetResult, unsigned __int64)> aCallback);
    };

    class BSBethesdaPlatform
    {
    public:
        virtual ~BSBethesdaPlatform();

        // src: PC_PDB_2019 0x1425741f0
        unsigned __int64 DeleteUGCAsync(const char* apContentId, std::function<void (BNetResult, unsigned __int64)> aCallback);

        char pad08;
        bool bEnablePlatform;               // 0x09
        char pad0a[0xa8 - 0x0a];
        BSModsManager* pModsManager;        // 0xa8
    };

    unsigned __int64 BSBethesdaPlatform::DeleteUGCAsync(const char* apContentId, std::function<void (BNetResult, unsigned __int64)> aCallback)
    {
        unsigned __int64 id = (unsigned __int64)-1;
        if (bEnablePlatform && pModsManager)
            id = pModsManager->DeleteUGCAsync(apContentId, aCallback);
        return id;
    }
}
}   // namespace ns_BSPlatform_BSBethesdaPlatform_DeleteUGCAsync

// @f4 0x142574300
namespace ns_BSPlatform_BSBethesdaPlatform_SubscribeAsync {
namespace BSPlatform
{
    enum BNetResult { BNetResult_None };

    class BSModsManager
    {
    public:
        unsigned __int64 SubscribeAsync(const char* apContentId, std::function<void (BNetResult, unsigned __int64)> aCallback);
    };

    class BSBethesdaPlatform
    {
    public:
        virtual ~BSBethesdaPlatform();

        // src: PC_PDB_2019 0x142574300
        unsigned __int64 SubscribeAsync(const char* apContentId, std::function<void (BNetResult, unsigned __int64)> aCallback);

        char pad08;
        bool bEnablePlatform;               // 0x09
        char pad0a[0xa8 - 0x0a];
        BSModsManager* pModsManager;        // 0xa8
    };

    unsigned __int64 BSBethesdaPlatform::SubscribeAsync(const char* apContentId, std::function<void (BNetResult, unsigned __int64)> aCallback)
    {
        unsigned __int64 id = (unsigned __int64)-1;
        if (bEnablePlatform && pModsManager)
            id = pModsManager->SubscribeAsync(apContentId, aCallback);
        return id;
    }
}
}   // namespace ns_BSPlatform_BSBethesdaPlatform_SubscribeAsync

// @f4 0x142574410
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBethesdaPlatform_UnsubscribeAsync {
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(int32_t, uint64_t)> Fn_142574410;

} // namespace BSPlatform

typedef BSPlatform::Fn_142574410 Fn_t;
extern uint64_t BSPlatform_BSModsManager_UnsubscribeAsync(void* apMgr, const void*, Fn_t);

namespace BSPlatform {

struct SubMgr {
    uint8_t dummy;
};

struct Platform {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x9e];
    SubMgr* pMgr;

    uint64_t UnsubscribeAsync(const void* apArg, Fn_t cb);
};

// Forwards UnsubscribeAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142574410
uint64_t Platform::UnsubscribeAsync(const void* apArg, Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSModsManager_UnsubscribeAsync(pMgr, apArg, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBethesdaPlatform_UnsubscribeAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142574520
namespace ns_BSPlatform_BSBethesdaPlatform_FollowAsync {
namespace BSPlatform
{
    enum BNetResult { BNetResult_None };

    class BSModsManager
    {
    public:
        unsigned __int64 FollowAsync(const char* apContentId, std::function<void (BNetResult, unsigned __int64)> aCallback);
    };

    class BSBethesdaPlatform
    {
    public:
        virtual ~BSBethesdaPlatform();

        // src: PC_PDB_2019 0x142574520
        unsigned __int64 FollowAsync(const char* apContentId, std::function<void (BNetResult, unsigned __int64)> aCallback);

        char pad08;
        bool bEnablePlatform;               // 0x09
        char pad0a[0xa8 - 0x0a];
        BSModsManager* pModsManager;        // 0xa8
    };

    unsigned __int64 BSBethesdaPlatform::FollowAsync(const char* apContentId, std::function<void (BNetResult, unsigned __int64)> aCallback)
    {
        unsigned __int64 id = (unsigned __int64)-1;
        if (bEnablePlatform && pModsManager)
            id = pModsManager->FollowAsync(apContentId, aCallback);
        return id;
    }
}
}   // namespace ns_BSPlatform_BSBethesdaPlatform_FollowAsync

// @f4 0x142574630
namespace ns_BSPlatform_BSBethesdaPlatform_UnfollowAsync {
template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
};

template <class T, template <class> class Buffer>
struct BSTSDMTraits
{
};

// Two empty bases: the Visual C++ layout gives the singleton base one byte (members start at +0x09).
template <class Traits>
struct BSTSingletonSDMBase : public Traits, public BSTSingletonSDMOpStaticBuffer<Traits>
{
};

template <class T, template <class> class Buffer>
class BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T, Buffer> >
{
};

namespace BSPlatform
{
enum BNetResult
{
};

class BSModsManager
{
public:
    unsigned __int64 UnfollowAsync(const char* apContentId, std::function<void(BNetResult, unsigned __int64)> aCallback);
};

class BSBethesdaPlatform : public BSTSingletonSDM<BSBethesdaPlatform, BSTSingletonSDMOpStaticBuffer>
{
public:
    virtual ~BSBethesdaPlatform();

    unsigned __int64 UnfollowAsync(const char* apContentId, std::function<void(BNetResult, unsigned __int64)> aCallback);

    bool bEnablePlatform;  // +0x09
    bool bInitialized;     // +0x0a
    bool bEditor;          // +0x0b
    char m_pad0c[0xa8 - 0x0c];
    BSModsManager* pModsManager;  // +0xa8
};

// src: PC_PDB_2019 0x142574630
unsigned __int64 BSBethesdaPlatform::UnfollowAsync(const char* apContentId, std::function<void(BNetResult, unsigned __int64)> aCallback)
{
    unsigned __int64 uiRequestID = (unsigned __int64)-1;
    if (bEnablePlatform && pModsManager)
    {
        uiRequestID = pModsManager->UnfollowAsync(apContentId, aCallback);
    }
    return uiRequestID;
}

}  // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBethesdaPlatform_UnfollowAsync

// @f4 0x142574740
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBethesdaPlatform_RateContentAsync {
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(int32_t, uint64_t)> Fn_142574740;

} // namespace BSPlatform

typedef BSPlatform::Fn_142574740 Fn_t;
extern uint64_t BSPlatform_BSModsManager_RateContentAsync(void* apMgr, const char*, int32_t, Fn_t);

namespace BSPlatform {

struct SubMgr {
    uint8_t dummy;
};

struct Platform {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x9e];
    SubMgr* pMgr;

    uint64_t RateContentAsync(const char* apStr, int32_t iVal, Fn_t cb);
};

// Forwards RateContentAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142574740
uint64_t Platform::RateContentAsync(const char* apStr, int32_t iVal, Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSModsManager_RateContentAsync(pMgr, apStr, iVal, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBethesdaPlatform_RateContentAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142574860
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBethesdaPlatform_FlagContentAsync {
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(int32_t, uint64_t)> Fn_142574860;

} // namespace BSPlatform

typedef BSPlatform::Fn_142574860 Fn_t;
extern uint64_t BSPlatform_BSModsManager_FlagContentAsync(void* apMgr, const char*, int32_t, const char*, Fn_t);

namespace BSPlatform {

struct SubMgr {
    uint8_t dummy;
};

struct Platform {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x9e];
    SubMgr* pMgr;

    uint64_t FlagContentAsync(const char* apStr, int32_t eType, const char* apReason, Fn_t cb);
};

// Forwards FlagContentAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142574860
uint64_t Platform::FlagContentAsync(const char* apStr, int32_t eType, const char* apReason, Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSModsManager_FlagContentAsync(pMgr, apStr, eType, apReason, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBethesdaPlatform_FlagContentAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142574990
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBethesdaPlatform_GetAuthoredContentListAsync {
enum BNetResult {};
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(BNetResult, uint64_t)> Fn_142574990;

} // namespace BSPlatform

typedef BSPlatform::Fn_142574990 Fn_t;
extern uint64_t BSPlatform_BSModsManager_GetAuthoredContentListAsync(void* apMgr, Fn_t);

namespace BSPlatform {

struct SubMgr {
    uint8_t dummy;
};

struct Platform {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x9e];
    SubMgr* pMgr;

    uint64_t GetAuthoredContentListAsync(Fn_t cb);
};

// Forwards GetAuthoredContentListAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142574990
uint64_t Platform::GetAuthoredContentListAsync(Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSModsManager_GetAuthoredContentListAsync(pMgr, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBethesdaPlatform_GetAuthoredContentListAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142574a90
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBethesdaPlatform_GetSubscribedContentListAsync {
enum BNetResult {};
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(BNetResult, uint64_t)> Fn_142574a90;

} // namespace BSPlatform

typedef BSPlatform::Fn_142574a90 Fn_t;
extern uint64_t BSPlatform_BSModsManager_GetSubscribedContentListAsync(void* apMgr, Fn_t);

namespace BSPlatform {

struct SubMgr {
    uint8_t dummy;
};

struct Platform {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x9e];
    SubMgr* pMgr;

    uint64_t GetSubscribedContentListAsync(Fn_t cb);
};

// Forwards GetSubscribedContentListAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142574a90
uint64_t Platform::GetSubscribedContentListAsync(Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSModsManager_GetSubscribedContentListAsync(pMgr, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBethesdaPlatform_GetSubscribedContentListAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142574b90
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBethesdaPlatform_GetFollowedContentListAsync {
enum BNetResult {};
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(BNetResult, uint64_t)> Fn_142574b90;

} // namespace BSPlatform

typedef BSPlatform::Fn_142574b90 Fn_t;
extern uint64_t BSPlatform_BSModsManager_GetFollowedContentListAsync(void* apMgr, Fn_t);

namespace BSPlatform {

struct SubMgr {
    uint8_t dummy;
};

struct Platform {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x9e];
    SubMgr* pMgr;

    uint64_t GetFollowedContentListAsync(Fn_t cb);
};

// Forwards GetFollowedContentListAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142574b90
uint64_t Platform::GetFollowedContentListAsync(Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSModsManager_GetFollowedContentListAsync(pMgr, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBethesdaPlatform_GetFollowedContentListAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142574c90
namespace ns_BSPlatform_BSBethesdaPlatform_GetFeaturedContentListAsync {
// src: PC_PDB_2019 0x142574c90
// unsigned __int64 BSPlatform::BSBethesdaPlatform::GetFeaturedContentListAsync(std::function<...> aCallback):
// hands the request to the mods manager when the platform is enabled; returns the request id, or -1.

class BSTArrayHeapAllocator;
template <class T, class Allocator>
class BSTArray;

namespace BSPlatform
{
    // src: PC_PDB_2019 (BSPlatform::BNetResult)
    enum BNetResult
    {
        kSuccess = 0
    };

    class BSUserContent;

    typedef std::function<void(BNetResult, unsigned __int64, const BSTArray<BSUserContent, BSTArrayHeapAllocator>&)>
        FeaturedContentCallback;

    // src: PC_PDB_2019 (BSPlatform::BSModsManager)
    class BSModsManager
    {
    public:
        unsigned __int64 GetFeaturedContentListAsync(FeaturedContentCallback aCallback);
    };

    // src: PC_PDB_2019 (BSPlatform::BSBethesdaPlatform, reduced)
    class BSBethesdaPlatform
    {
    public:
        virtual ~BSBethesdaPlatform();

        unsigned __int64 GetFeaturedContentListAsync(FeaturedContentCallback aCallback);

        char unk08;                      // 08 (BSTSingletonSDM base)
        bool bEnablePlatform;            // 09
        bool bInitialized;               // 0A
        bool bEditor;                    // 0B
        char unk0C[0xA8 - 0x0C];
        BSModsManager* pModsManager;     // A8
    };

    unsigned __int64 BSBethesdaPlatform::GetFeaturedContentListAsync(FeaturedContentCallback aCallback)
    {
        unsigned __int64 uiRequestID = (unsigned __int64)-1;
        if (bEnablePlatform && pModsManager)
            uiRequestID = pModsManager->GetFeaturedContentListAsync(aCallback);
        return uiRequestID;
    }
}
}   // namespace ns_BSPlatform_BSBethesdaPlatform_GetFeaturedContentListAsync

// @f4 0x142574d90
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBethesdaPlatform_SearchContentAsync {
enum BNetResult {};
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(BNetResult, uint64_t)> Fn_142574d90;

} // namespace BSPlatform

typedef BSPlatform::Fn_142574d90 Fn_t;
extern uint64_t BSPlatform_BSModsManager_SearchContentAsync(void* apMgr, const void*, Fn_t);

namespace BSPlatform {

struct SubMgr {
    uint8_t dummy;
};

struct Platform {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x9e];
    SubMgr* pMgr;

    uint64_t SearchContentAsync(const void* apArg, Fn_t cb);
};

// Forwards SearchContentAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142574d90
uint64_t Platform::SearchContentAsync(const void* apArg, Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSModsManager_SearchContentAsync(pMgr, apArg, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBethesdaPlatform_SearchContentAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142574e70
namespace ns_BSPlatform_BSBethesdaPlatform_GetCategoriesList {
struct BSPlatform_BSBethesdaPlatform_GetCategoriesList_Part;
int32_t BSPlatform_BSModsManager_GetCategoriesList(BSPlatform_BSBethesdaPlatform_GetCategoriesList_Part* part);

// Reasoned: state: 5 when inactive (0x09), else from the part (0xa8), 6 without one.
struct BSPlatform_BSBethesdaPlatform_GetCategoriesList_Object
{
    int32_t BSPlatform_BSBethesdaPlatform_GetCategoriesList() const;

    uint8_t        unk00[9];
    bool           active; // 0x09
    uint8_t        unk0a[0xa8 - 0xa];
    BSPlatform_BSBethesdaPlatform_GetCategoriesList_Part*   part;   // 0xa8
};

int32_t BSPlatform_BSBethesdaPlatform_GetCategoriesList_Object::BSPlatform_BSBethesdaPlatform_GetCategoriesList() const
{
    if (active)
    {
        if (part)
            return BSPlatform_BSModsManager_GetCategoriesList(part);
        return 6;
    }
    return 5;
}
}   // namespace ns_BSPlatform_BSBethesdaPlatform_GetCategoriesList

// @f4 0x142574ea0
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBethesdaPlatform_GetCategoriesListAsync {
enum BNetResult {};
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(BNetResult, uint64_t)> Fn_142574ea0;

} // namespace BSPlatform

typedef BSPlatform::Fn_142574ea0 Fn_t;
extern uint64_t BSPlatform_BSModsManager_GetCategoriesListAsync(void* apMgr, Fn_t);

namespace BSPlatform {

struct SubMgr {
    uint8_t dummy;
};

struct Platform {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x9e];
    SubMgr* pMgr;

    uint64_t GetCategoriesListAsync(Fn_t cb);
};

// Forwards GetCategoriesListAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142574ea0
uint64_t Platform::GetCategoriesListAsync(Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSModsManager_GetCategoriesListAsync(pMgr, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBethesdaPlatform_GetCategoriesListAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142574ff0
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBethesdaPlatform_GetBlacklistAsync {
enum BNetResult {};
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(BNetResult, uint64_t)> Fn_142574ff0;

} // namespace BSPlatform

typedef BSPlatform::Fn_142574ff0 Fn_t;
extern uint64_t BSPlatform_BSModsManager_GetBlacklistAsync(void* apMgr, Fn_t);

namespace BSPlatform {

struct SubMgr {
    uint8_t dummy;
};

struct Platform {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x9e];
    SubMgr* pMgr;

    uint64_t GetBlacklistAsync(Fn_t cb);
};

// Forwards GetBlacklistAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142574ff0
uint64_t Platform::GetBlacklistAsync(Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSModsManager_GetBlacklistAsync(pMgr, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBethesdaPlatform_GetBlacklistAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425750c0
namespace ns_BSPlatform_BSBethesdaPlatform_GetCreation {
extern int BSPlatform_BSCreationClubManager_GetCreation(void* object);

class Object
{
public:
    int BSPlatform_BSBethesdaPlatform_GetCreation();

    uint8_t unknown000[0x9];
    uint8_t unknown009;
    uint8_t unknown00a[0xa6];
    void* unknown0b0;
};

int Object::BSPlatform_BSBethesdaPlatform_GetCreation()
{
    if (unknown009 != 0) {
        if (unknown0b0 != NULL)
            return BSPlatform_BSCreationClubManager_GetCreation(unknown0b0);
        return 6;
    }
    return 5;
}
}   // namespace ns_BSPlatform_BSBethesdaPlatform_GetCreation

// @f4 0x1425750f0
namespace ns_BSPlatform_BSBethesdaPlatform_GetCreationAsync {
// BSPlatform::BSBethesdaPlatform::GetCreationAsync
// src: PDB 1.10.155 (name only; the body is reconstructed from the listing)


namespace BSPlatform
{
    enum BNetResult
    {
    };

    class BSCreation;

    class BSCreationClubManager
    {
    public:
        uint64_t GetCreationAsync(
            const char* name,
            std::function<void(BNetResult, uint64_t, const BSCreation&)> callback);
    };
}

// Stand-in for the platform object: only the two fields the function reads.
struct BSBethesdaPlatform
{
    uint8_t gap0000[9];                                  // +0x00
    uint8_t creationClubReady;                           // +0x09
    uint8_t gap000a[0xa6];                               // +0x0a
    BSPlatform::BSCreationClubManager* creationManager;  // +0xb0
};

uint64_t BSPlatform_BSBethesdaPlatform_GetCreationAsync(
    BSBethesdaPlatform* platform,
    const char* name,
    std::function<void(BSPlatform::BNetResult, uint64_t, const BSPlatform::BSCreation&)> callback)
{
    uint64_t result = static_cast<uint64_t>(-1);
    if (platform->creationClubReady && platform->creationManager)
        result = platform->creationManager->GetCreationAsync(name, callback);
    return result;
}
}   // namespace ns_BSPlatform_BSBethesdaPlatform_GetCreationAsync

// @f4 0x142575200
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBethesdaPlatform_PurchaseCreationAsync {
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(int32_t, uint64_t)> Fn_142575200;

} // namespace BSPlatform

typedef BSPlatform::Fn_142575200 Fn_t;
extern uint64_t BSPlatform_BSCreationClubManager_PurchaseCreationAsync(void* apMgr, const void*, Fn_t);

namespace BSPlatform {

struct SubMgr {
    uint8_t dummy;
};

struct Platform {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0xa6];
    SubMgr* pMgr;

    uint64_t PurchaseCreationAsync(const void* apArg, Fn_t cb);
};

// Forwards PurchaseCreationAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142575200
uint64_t Platform::PurchaseCreationAsync(const void* apArg, Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSCreationClubManager_PurchaseCreationAsync(pMgr, apArg, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBethesdaPlatform_PurchaseCreationAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142575310
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBethesdaPlatform_GetWalletBalanceAsync {
enum BNetResult {};
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(BNetResult, uint64_t)> Fn_142575310;

} // namespace BSPlatform

typedef BSPlatform::Fn_142575310 Fn_t;
extern uint64_t BSPlatform_BSCreationClubManager_GetWalletBalanceAsync(void* apMgr, Fn_t);

namespace BSPlatform {

struct SubMgr {
    uint8_t dummy;
};

struct Platform {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0xa6];
    SubMgr* pMgr;

    uint64_t GetWalletBalanceAsync(Fn_t cb);
};

// Forwards GetWalletBalanceAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142575310
uint64_t Platform::GetWalletBalanceAsync(Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSCreationClubManager_GetWalletBalanceAsync(pMgr, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBethesdaPlatform_GetWalletBalanceAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142575410
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBethesdaPlatform_RefreshBNetEntitlementsAsync {
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(int32_t, uint64_t)> Fn_142575410;

} // namespace BSPlatform

typedef BSPlatform::Fn_142575410 Fn_t;
extern uint64_t BSPlatform_BSCreationClubManager_RefreshBNetEntitlementsAsync(void* apMgr, Fn_t);

namespace BSPlatform {

struct SubMgr {
    uint8_t dummy;
};

struct Platform {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0xa6];
    SubMgr* pMgr;

    uint64_t RefreshBNetEntitlementsAsync(Fn_t cb);
};

// Forwards RefreshBNetEntitlementsAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142575410
uint64_t Platform::RefreshBNetEntitlementsAsync(Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSCreationClubManager_RefreshBNetEntitlementsAsync(pMgr, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBethesdaPlatform_RefreshBNetEntitlementsAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142575510
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBethesdaPlatform_RefreshFirstPartyEntitlementsAsync {
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(int32_t, uint64_t)> Fn_142575510;

} // namespace BSPlatform

typedef BSPlatform::Fn_142575510 Fn_t;
extern uint64_t BSPlatform_BSCreationClubManager_RefreshSteamEntitlementsAsync_function_void_BSPlatform_BNetResult_u_int64(void* apMgr, Fn_t);

namespace BSPlatform {

struct SubMgr {
    uint8_t dummy;
};

struct Platform {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0xa6];
    SubMgr* pMgr;

    uint64_t RefreshFirstPartyEntitlementsAsync(Fn_t cb);
};

// Forwards RefreshFirstPartyEntitlementsAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142575510
uint64_t Platform::RefreshFirstPartyEntitlementsAsync(Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSCreationClubManager_RefreshSteamEntitlementsAsync_function_void_BSPlatform_BNetResult_u_int64(pMgr, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBethesdaPlatform_RefreshFirstPartyEntitlementsAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142575610
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBethesdaPlatform_RefreshSteamEntitlementsAsync {
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(int32_t, uint64_t)> Fn_142575610;

} // namespace BSPlatform

typedef BSPlatform::Fn_142575610 Fn_t;
extern uint64_t BSPlatform_BSCreationClubManager_RefreshSteamEntitlementsAsync_u_char_u_int64_function_void_BSPlatform_BNetResult_u_int64(void* apMgr, void*, uint64_t, Fn_t);

namespace BSPlatform {

struct SubMgr {
    uint8_t dummy;
};

struct Platform {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0xa6];
    SubMgr* pMgr;

    uint64_t RefreshSteamEntitlementsAsync(void* apData, uint64_t uSize, Fn_t cb);
};

// Forwards RefreshSteamEntitlementsAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142575610
uint64_t Platform::RefreshSteamEntitlementsAsync(void* apData, uint64_t uSize, Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSCreationClubManager_RefreshSteamEntitlementsAsync_u_char_u_int64_function_void_BSPlatform_BNetResult_u_int64(pMgr, apData, uSize, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBethesdaPlatform_RefreshSteamEntitlementsAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142575730
namespace ns_BSPlatform_BSBethesdaPlatform_GetPurchasedCreationsListAsync {
template <class T, class Allocator>
class BSTArray;

namespace BSPlatform {

enum BNetResult {};

class BSCreation;
class BSSearchParams;

typedef std::function<void(BNetResult, unsigned __int64, const BSTArray<BSCreation, BSTArrayHeapAllocator>&)> PurchasedCreationsCallback;

// src: PC_PDB_2019
class BSCreationClubManager {
public:
    unsigned __int64 GetPurchasedCreationsListAsync(const BSSearchParams& arSearchParams, PurchasedCreationsCallback aCallback);
};

// src: PC_PDB_2019
class BSBethesdaPlatform {
public:
    virtual ~BSBethesdaPlatform();

    unsigned __int64 GetPurchasedCreationsListAsync(const BSSearchParams& arSearchParams, PurchasedCreationsCallback aCallback);

    char cSingleton;                                // 08
    bool bEnablePlatform;                           // 09
    bool bInitialized;                              // 0a
    bool bEditor;                                   // 0b
    char pad0C[0xb0 - 0x0c];
    BSCreationClubManager* pCreationClubManager;    // b0
};

// src: PC_PDB_2019 0x142575730
unsigned __int64 BSBethesdaPlatform::GetPurchasedCreationsListAsync(const BSSearchParams& arSearchParams, PurchasedCreationsCallback aCallback)
{
    unsigned __int64 uiRequestID = (unsigned __int64)-1;
    if (bEnablePlatform && pCreationClubManager)
        uiRequestID = pCreationClubManager->GetPurchasedCreationsListAsync(arSearchParams, aCallback);
    return uiRequestID;
}

}
}   // namespace ns_BSPlatform_BSBethesdaPlatform_GetPurchasedCreationsListAsync

// @f4 0x142575840
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBethesdaPlatform_GetFeaturedCreationsListAsync {
enum BNetResult {};
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(BNetResult, uint64_t)> Fn_142575840;

} // namespace BSPlatform

typedef BSPlatform::Fn_142575840 Fn_t;
extern uint64_t BSPlatform_BSCreationClubManager_GetFeaturedCreationsListAsync(void* apMgr, Fn_t);

namespace BSPlatform {

struct SubMgr {
    uint8_t dummy;
};

struct Platform {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0xa6];
    SubMgr* pMgr;

    uint64_t GetFeaturedCreationsListAsync(Fn_t cb);
};

// Forwards GetFeaturedCreationsListAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142575840
uint64_t Platform::GetFeaturedCreationsListAsync(Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSCreationClubManager_GetFeaturedCreationsListAsync(pMgr, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBethesdaPlatform_GetFeaturedCreationsListAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142575940
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBethesdaPlatform_SearchCreationsAsync {
enum BNetResult {};
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(BNetResult, uint64_t)> Fn_142575940;

} // namespace BSPlatform

typedef BSPlatform::Fn_142575940 Fn_t;
extern uint64_t BSPlatform_BSCreationClubManager_SearchCreationsAsync(void* apMgr, const void*, Fn_t);

namespace BSPlatform {

struct SubMgr {
    uint8_t dummy;
};

struct Platform {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0xa6];
    SubMgr* pMgr;

    uint64_t SearchCreationsAsync(const void* apArg, Fn_t cb);
};

// Forwards SearchCreationsAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142575940
uint64_t Platform::SearchCreationsAsync(const void* apArg, Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSCreationClubManager_SearchCreationsAsync(pMgr, apArg, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBethesdaPlatform_SearchCreationsAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142575a50
namespace ns_BSPlatform_BSBethesdaPlatform_GetCreationClubCategoriesListAsync {
// src: PC_PDB_2019 0x142575a50

class DynamicMemoryManagementPol;

template <class T, int DELTA, class POLICY>
class BSStringT
{
public:
	T* pData;
	unsigned int uiSize;
	unsigned int uiCapacity;
};

template <class T, class ALLOCATOR>
class BSTArray;

namespace BSPlatform
{
	enum BNetResult
	{
		BNET_RESULT_OK = 0,
		BNET_RESULT_FAILED = 1,
		BNET_RESULT_ABORTED = 2,
		BNET_RESULT_TIMED_OUT = 3,
		BNET_RESULT_PENDING = 4,
		BNET_RESULT_INVALID_ARGUMENT = 5,
		BNET_RESULT_SERVICE_UNAVAILABLE = 6,
		BNET_RESULT_NOT_LOGGED_IN = 7,
	};

	enum BSBNetEnvironment
	{
		BNET_ENV_UNKNOWN = 0,
	};

	typedef std::function<void (BNetResult, unsigned __int64,
		BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> const&)> CategoriesListCallback;

	class BSCreationClubManager
	{
	public:
		unsigned __int64 GetCategoriesListAsync(CategoriesListCallback aCallback);
	};

	class BSBethesdaPlatform
	{
	public:
		virtual ~BSBethesdaPlatform();

		unsigned __int64 GetCreationClubCategoriesListAsync(CategoriesListCallback aCallback);

	private:
		bool bUnused08;
		bool bEnablePlatform;
		bool bInitialized;
		bool bEditor;
		char cUnused0C[4];
		BSBNetEnvironment Environment;
		char cUnused14[0x6C];
		BSStringT<char, -1, DynamicMemoryManagementPol> sCountryCode;
		BSStringT<char, -1, DynamicMemoryManagementPol> sLanguageCode;
		class BSBNetAccountManager* pAccountManager;
		class BSModsManager* pModsManager;
		BSCreationClubManager* pCreationClubManager;
	};
}

unsigned __int64 BSPlatform::BSBethesdaPlatform::GetCreationClubCategoriesListAsync(
	BSPlatform::CategoriesListCallback aCallback)
{
	unsigned __int64 uiRequestId = (unsigned __int64)-1;

	if (bEnablePlatform && pCreationClubManager)
		uiRequestId = pCreationClubManager->GetCategoriesListAsync(aCallback);

	return uiRequestId;
}
}   // namespace ns_BSPlatform_BSBethesdaPlatform_GetCreationClubCategoriesListAsync

// @f4 0x142575b40
namespace ns_BSPlatform_BSBethesdaPlatform_GetCreationClubCategoriesListCached {
struct TargetStruct
{
    uint8_t unk00[0x09];
    uint8_t flag;
    uint8_t unk0a[0xa1];
    void* unk0b0;
};

extern "C" uint32_t BSPlatform_BSCreationClubManager_GetCategoriesListCached(void* self);

extern "C" uint32_t BSPlatform_BSBethesdaPlatform_GetCreationClubCategoriesListCached(TargetStruct* self)
{
    if (self->flag != 0)
    {
        if (self->unk0b0 != nullptr)
        {
            return BSPlatform_BSCreationClubManager_GetCategoriesListCached(self->unk0b0);
        }

        return 6;
    }

    return 5;
}
}   // namespace ns_BSPlatform_BSBethesdaPlatform_GetCreationClubCategoriesListCached

// @f4 0x142575b70
namespace ns_BSPlatform_BSBethesdaPlatform_GetCreationsListFromVccsEntitlements {
struct BSPlatform_BSBethesdaPlatform_GetCreationsListFromVccsEntitlements_Part;
int32_t BSPlatform_BSCreationClubManager_GetCreationsListFromVccsEntitlements(BSPlatform_BSBethesdaPlatform_GetCreationsListFromVccsEntitlements_Part* part);

// Reasoned: state: 5 when inactive (0x09), else from the part (0xb0), 6 without one.
struct BSPlatform_BSBethesdaPlatform_GetCreationsListFromVccsEntitlements_Object
{
    int32_t BSPlatform_BSBethesdaPlatform_GetCreationsListFromVccsEntitlements() const;

    uint8_t        unk00[9];
    bool           active; // 0x09
    uint8_t        unk0a[0xb0 - 0xa];
    BSPlatform_BSBethesdaPlatform_GetCreationsListFromVccsEntitlements_Part*   part;   // 0xb0
};

int32_t BSPlatform_BSBethesdaPlatform_GetCreationsListFromVccsEntitlements_Object::BSPlatform_BSBethesdaPlatform_GetCreationsListFromVccsEntitlements() const
{
    if (active)
    {
        if (part)
            return BSPlatform_BSCreationClubManager_GetCreationsListFromVccsEntitlements(part);
        return 6;
    }
    return 5;
}
}   // namespace ns_BSPlatform_BSBethesdaPlatform_GetCreationsListFromVccsEntitlements

// @f4 0x142575ba0
namespace ns_BSPlatform_BSBethesdaPlatform_GetCreationsListFromVccsEntitlementsAsync {
template <class T, class Allocator> class BSTArray;

namespace BSPlatform
{
	enum BNetResult {};
	class BSCreation;

	typedef std::function<void(BNetResult, unsigned __int64, const BSTArray<BSCreation, BSTArrayHeapAllocator>&)> CreationsCallback;

	class BSCreationClubManager
	{
	public:
		unsigned __int64 GetCreationsListFromVccsEntitlementsAsync(const BSTArray<unsigned int, BSTArrayHeapAllocator>& arEntitlementIdList, CreationsCallback aCallback);
	};

	class BSBethesdaPlatform
	{
	public:
		unsigned __int64 GetCreationsListFromVccsEntitlementsAsync(const BSTArray<unsigned int, BSTArrayHeapAllocator>& arEntitlementIdList, CreationsCallback aCallback);

		uint8_t unk00[9];
		bool bInitialized;                       // 09
		uint8_t unk0A[0xA6];
		BSCreationClubManager* pCreationClub;    // B0
	};

	// src: PC_PDB_2019 0x142575ba0
	unsigned __int64 BSBethesdaPlatform::GetCreationsListFromVccsEntitlementsAsync(const BSTArray<unsigned int, BSTArrayHeapAllocator>& arEntitlementIdList, CreationsCallback aCallback)
	{
		unsigned __int64 requestId = static_cast<unsigned __int64>(-1);
		if (bInitialized && pCreationClub)
			requestId = pCreationClub->GetCreationsListFromVccsEntitlementsAsync(arEntitlementIdList, aCallback);
		return requestId;
	}
}
}   // namespace ns_BSPlatform_BSBethesdaPlatform_GetCreationsListFromVccsEntitlementsAsync

// @f4 0x142575cb0
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBethesdaPlatform_GetVccsCatalogItemEntitlementListAsync {
enum BNetResult {};
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(BNetResult, uint64_t)> Fn_142575cb0;

} // namespace BSPlatform

typedef BSPlatform::Fn_142575cb0 Fn_t;
extern uint64_t BSPlatform_BSCreationClubManager_GetVccsCatalogItemEntitlementListAsync(void* apMgr, const void*, Fn_t);

namespace BSPlatform {

struct SubMgr {
    uint8_t dummy;
};

struct Platform {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0xa6];
    SubMgr* pMgr;

    uint64_t GetVccsCatalogItemEntitlementListAsync(const void* apArg, Fn_t cb);
};

// Forwards GetVccsCatalogItemEntitlementListAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142575cb0
uint64_t Platform::GetVccsCatalogItemEntitlementListAsync(const void* apArg, Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSCreationClubManager_GetVccsCatalogItemEntitlementListAsync(pMgr, apArg, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBethesdaPlatform_GetVccsCatalogItemEntitlementListAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142575dc0
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBethesdaPlatform_GetBundleChildCreationsAsync {
enum BNetResult {};
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(BNetResult, uint64_t)> Fn_142575dc0;

} // namespace BSPlatform

typedef BSPlatform::Fn_142575dc0 Fn_t;
extern uint64_t BSPlatform_BSCreationClubManager_GetBundleChildCreationsAsync(void* apMgr, const void*, Fn_t);

namespace BSPlatform {

struct SubMgr {
    uint8_t dummy;
};

struct Platform {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0xa6];
    SubMgr* pMgr;

    uint64_t GetBundleChildCreationsAsync(const void* apArg, Fn_t cb);
};

// Forwards GetBundleChildCreationsAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142575dc0
uint64_t Platform::GetBundleChildCreationsAsync(const void* apArg, Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSCreationClubManager_GetBundleChildCreationsAsync(pMgr, apArg, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBethesdaPlatform_GetBundleChildCreationsAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142575ed0
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBethesdaPlatform_CreateCreationAsync {
enum BNetResult {};
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(BNetResult, uint64_t)> Fn_142575ed0;

} // namespace BSPlatform

typedef BSPlatform::Fn_142575ed0 Fn_t;
extern uint64_t BSPlatform_BSCreationClubManager_CreateCreationAsync(void* apMgr, const void*, Fn_t);

namespace BSPlatform {

struct SubMgr {
    uint8_t dummy;
};

struct Platform {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0xa6];
    SubMgr* pMgr;

    uint64_t CreateCreationAsync(const void* apArg, Fn_t cb);
};

// Forwards CreateCreationAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142575ed0
uint64_t Platform::CreateCreationAsync(const void* apArg, Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSCreationClubManager_CreateCreationAsync(pMgr, apArg, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBethesdaPlatform_CreateCreationAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142575fe0
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBethesdaPlatform_UpdateCreationAsync {
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(int32_t, uint64_t)> Fn_142575fe0;

} // namespace BSPlatform

typedef BSPlatform::Fn_142575fe0 Fn_t;
extern uint64_t BSPlatform_BSCreationClubManager_UpdateCreationAsync(void* apMgr, const void*, Fn_t);

namespace BSPlatform {

struct SubMgr {
    uint8_t dummy;
};

struct Platform {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0xa6];
    SubMgr* pMgr;

    uint64_t UpdateCreationAsync(const void* apArg, Fn_t cb);
};

// Forwards UpdateCreationAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142575fe0
uint64_t Platform::UpdateCreationAsync(const void* apArg, Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSCreationClubManager_UpdateCreationAsync(pMgr, apArg, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBethesdaPlatform_UpdateCreationAsync
#pragma pop_macro("_VARIADIC_MAX")
