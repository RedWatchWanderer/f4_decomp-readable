// Functions of bssteam/BSSteamSystemUtility in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <new>
#include <windows.h>
#include "types/GameOverlayActivated_t.h"
#include "types/ISteamApps.h"
#include "types/BSSystemUtility.h"
#include "enums/EResult.h"

// @f4 0x1414816b0  bssteam/BSSteamSystemUtility.cpp:54
namespace ns_BSSteamSystemUtility_ctor {
extern "C" {
extern const void* const CCallback_BSSteamSystemUtility_GameOverlayActivated_t_0_vftable[];
extern const void* const CCallback_BSSteamSystemUtility_DlcInstalled_t_0_vftable[];
extern const void* const CCallResult_BSSteamSystemUtility_EncryptedAppTicketResponse_t_vftable[];
extern const void* const BSSteamSystemUtility_vftable[];
extern unsigned char UserAuthID[];
extern void BSSteamSystemUtility_OnOverlayActivated();
extern void BSSteamSystemUtility_OnDLCInstalled_address();
void BSSystemUtility_ctor(void* object);
void memset_2(__int64 destination, int value, unsigned __int64 count);
__declspec(dllimport) void SteamAPI_RegisterCallback(void* callback, int id);
}

// Steam callback object layout (PDB 1.10.155).
struct SteamCallback
{
    const void* vftable;        // 0x00
    uint8_t m_nCallbackFlags;              // 0x08
    uint8_t pad09[3];           // 0x09
    uint32_t m_iCallback;        // 0x0c
    void* m_pObj;                  // 0x10
    void (*m_Func)();             // 0x18
};

// Steam call-result object layout (PDB 1.10.155).
struct CCallResult_BSSteamSystemUtility_EncryptedAppTicketResponse_t
{
    const void* vftable;        // 0x00
    uint8_t m_nCallbackFlags;              // 0x08
    uint8_t pad09[3];           // 0x09
    uint32_t m_iCallback;        // 0x0c
    __int64 m_hAPICall;            // 0x10
    void* m_pObj;                  // 0x18
    void (*m_Func)();             // 0x20
};

struct BSSteamSystemUtility
{
    const void* vftable;        // 0x000
    uint8_t basePad[0xe8 - 8];  // 0x008
    SteamCallback overlay;      // 0x0e8
    SteamCallback dlc;          // 0x108
    bool bSteamInitialized;           // 0x128
    uint8_t pad129[7];          // 0x129
    CCallResult_BSSteamSystemUtility_EncryptedAppTicketResponse_t UserAuthenticatedCallback;       // 0x130

    // src: PC_PDB_2019 0x1414816b0
    BSSteamSystemUtility();
};

BSSteamSystemUtility::BSSteamSystemUtility()
{
    BSSystemUtility_ctor(this);

    SteamCallback* overlay = &this->overlay;
    this->vftable = BSSteamSystemUtility_vftable;
    uint32_t zero = 0;
    overlay->m_nCallbackFlags = 0;
    overlay->vftable = CCallback_BSSteamSystemUtility_GameOverlayActivated_t_0_vftable;
    overlay->m_iCallback = zero;
    overlay->m_pObj = this;
    overlay->m_Func = BSSteamSystemUtility_OnOverlayActivated;
    if (BSSteamSystemUtility_OnOverlayActivated != nullptr)
    {
        overlay->m_pObj = this;
        overlay->m_Func = BSSteamSystemUtility_OnOverlayActivated;
        SteamAPI_RegisterCallback(overlay, 331);
    }

    SteamCallback* dlc = &this->dlc;
    dlc->vftable = CCallback_BSSteamSystemUtility_DlcInstalled_t_0_vftable;
    dlc->m_nCallbackFlags = static_cast<uint8_t>(zero);
    dlc->m_iCallback = zero;
    dlc->m_pObj = this;
    dlc->m_Func = BSSteamSystemUtility_OnDLCInstalled_address;
    if (BSSteamSystemUtility_OnDLCInstalled_address != nullptr)
    {
        dlc->m_pObj = this;
        dlc->m_Func = BSSteamSystemUtility_OnDLCInstalled_address;
        SteamAPI_RegisterCallback(dlc, 1005);
    }

    bool* initField = &this->bSteamInitialized;
    *initField = false;
    this->UserAuthenticatedCallback.m_nCallbackFlags = static_cast<uint8_t>(zero);
    this->UserAuthenticatedCallback.vftable = CCallResult_BSSteamSystemUtility_EncryptedAppTicketResponse_t_vftable;
    this->UserAuthenticatedCallback.m_hAPICall = zero;
    this->UserAuthenticatedCallback.m_pObj = nullptr;
    this->UserAuthenticatedCallback.m_Func = nullptr;
    this->UserAuthenticatedCallback.m_iCallback = 154;
    memset_2(reinterpret_cast<__int64>(UserAuthID), 0, 0x104);
}
}   // namespace ns_BSSteamSystemUtility_ctor

// @f4 0x1414817b0  bssteam/BSSteamSystemUtility.cpp:127
namespace ns_BSSteamSystemUtility_OnOverlayActivated {

class BSSystemUtility
{
public:
    enum EVENT_NOTIFICATION
    {
        EVENT_OVERLAY_OPENED = 5,
        EVENT_OVERLAY_CLOSED = 6
    };
    typedef void (*EventNotificationCallback)(EVENT_NOTIFICATION aeEvent);

    virtual ~BSSystemUtility();
    void NotifyEvent(EVENT_NOTIFICATION aeEvent) { if (pEventCallback) pEventCallback(aeEvent); }

    uint64_t unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40;
    uint64_t unk48, unk50, unk58, unk60, unk68, unk70, unk78, unk80;
    uint64_t unk88, unk90;
    EventNotificationCallback pEventCallback;   // 0x98: told about system events
};

class BSSteamSystemUtility : public BSSystemUtility
{
public:
    void OnGameOverlayActivated(GameOverlayActivated_t* apParam);
};

// src: reasoned name (the handler the constructor registers for the Steam callback GameOverlayActivated_t)
void BSSteamSystemUtility::OnGameOverlayActivated(GameOverlayActivated_t* apCallback)
{
    EVENT_NOTIFICATION event;
    if (apCallback->m_bActive)
        event = EVENT_OVERLAY_OPENED;
    else
        event = EVENT_OVERLAY_CLOSED;
    NotifyEvent(event);
}
}   // namespace ns_BSSteamSystemUtility_OnOverlayActivated

// @f4 0x1414817e0  bssteam/BSSteamSystemUtility.cpp:169
struct Record
{
    unsigned char unknown[0xe5];
    unsigned char value;
};

void BSSteamSystemUtility_OnDLCInstalled(Record* self)
{
    self->value = 1;
}

// @f4 0x1414817f0  bssteam/BSSteamSystemUtility.cpp:143
namespace ns_BSSteamSystemUtility_OnUserAuthenticated {
class ISteamUser
{
public:
    virtual void GetHSteamUser(); virtual void BLoggedOn(); virtual void GetSteamID(); virtual void InitiateGameConnection();
    virtual void TerminateGameConnection(); virtual void TrackAppUsageEvent(); virtual void GetUserDataFolder(); virtual void StartVoiceRecording();
    virtual void StopVoiceRecording(); virtual void GetAvailableVoice(); virtual void GetVoice(); virtual void DecompressVoice();
    virtual void GetVoiceOptimalSampleRate(); virtual void GetAuthSessionTicket(); virtual void BeginAuthSession(); virtual void EndAuthSession();
    virtual void CancelAuthTicket(); virtual void UserHasLicenseForApp(); virtual void BIsBehindNAT(); virtual void AdvertiseGame();
    virtual void RequestEncryptedAppTicket();
    virtual bool GetEncryptedAppTicket(void* pTicket, int cbMaxTicket, uint32_t* pcbTicket);
};

extern "C" __declspec(dllimport) ISteamUser* SteamUser();

struct EncryptedAppTicketResponse_t
{
    int m_eResult;
};

extern unsigned char UserAuthID[0x104];      // _UserAuthID
extern uint32_t UserAuthIDSize;                  // _UserAuthIDSize

class BSSystemUtility
{
public:
    char pad00[0xa8];
    void (*pAuthCallback)(void*);   // 0xa8
};

class BSSteamSystemUtility : public BSSystemUtility
{
public:
    void OnUserAuthenticated(EncryptedAppTicketResponse_t* pParam, bool aIOFailure);

    char pad00b[0x128 - 0xb0];
    bool bSteamInitialized;         // 0x128
};

// src: PC_PDB_2019 0x1414817f0
void BSSteamSystemUtility::OnUserAuthenticated(EncryptedAppTicketResponse_t* pParam, bool aIOFailure)
{
    if (bSteamInitialized && SteamUser())
    {
        if (!aIOFailure && pParam && pParam->m_eResult == k_EResultOK)
            SteamUser()->GetEncryptedAppTicket(UserAuthID, 0x104, &UserAuthIDSize);
        if (pAuthCallback)
            pAuthCallback(0);
    }
}
}   // namespace ns_BSSteamSystemUtility_OnUserAuthenticated

// @f4 0x141481880  bssteam/BSSteamSystemUtility.cpp:161
extern char UserAuthID;
extern unsigned int UserAuthIDSize;

// src: reasoned; hands out a global buffer and its 32-bit length through two out parameters. Name unknown.
void BSSteamSystemUtility_GetAuthenticationInfo(void* unused, void** astrAuthID, unsigned long long* aAuthIDSize)
{
    *astrAuthID = &UserAuthID;
    *aAuthIDSize = UserAuthIDSize;
}

// @f4 0x1414818a0  bssteam/BSSteamSystemUtility.cpp:64
namespace ns_BSSteamSystemUtility_DoInitialize {
extern "C" __declspec(dllimport) bool SteamAPI_Init();

// src: reasoned layout: the Steam wrapper keeps the SteamAPI_Init result at +0x128
struct BSSteamSystemUtility {
    char unk000[0x128];
    bool bSteamInitialized;  // 128
};

// src: Steamworks import (SteamAPI_Init); stores whether Steam started. Name unknown.
void BSSteamSystemUtility_DoInitialize(BSSteamSystemUtility* wrapper)
{
    wrapper->bSteamInitialized = SteamAPI_Init();
}
}   // namespace ns_BSSteamSystemUtility_DoInitialize

// @f4 0x1414818d0  bssteam/BSSteamSystemUtility.cpp:87
class BSSteamSystemUtility;

void BSSteamSystemUtility_DoDestroy(BSSteamSystemUtility*)
{
}

// @f4 0x1414818e0  bssteam/BSSteamSystemUtility.cpp:94
namespace ns_BSSteamSystemUtility_DoUpdate {
extern "C" __declspec(dllimport) void SteamAPI_RunCallbacks();

// src: reasoned layout: the Steam wrapper keeps the SteamAPI_Init result at +0x128
struct BSSteamSystemUtility {
    char unk000[0x128];
    bool bSteamInitialized;  // 128
};

// src: Steamworks import (SteamAPI_RunCallbacks); pumps Steam callbacks once Steam started. Name unknown.
void BSSteamSystemUtility_DoUpdate(BSSteamSystemUtility* wrapper)
{
    if (wrapper->bSteamInitialized) {
        SteamAPI_RunCallbacks();
    }
}
}   // namespace ns_BSSteamSystemUtility_DoUpdate

// @f4 0x141481900  bssteam/BSSteamSystemUtility.cpp:107
namespace ns_BSSteamSystemUtility_DoAuthenticateUser {
extern "C" __declspec(dllimport) void* __cdecl SteamUser();
extern "C" __declspec(dllimport) void __cdecl SteamAPI_RegisterCallResult(void* callback, uint64_t apiCall);
extern "C" __declspec(dllimport) void __cdecl SteamAPI_UnregisterCallResult(void* callback, uint64_t apiCall);

extern uint8_t UserAuthID;
void BSSteamSystemUtility_OnUserAuthenticated();

// Steam call-result record: registration state plus the owner and handler.
struct CCallResult_BSSteamSystemUtility_EncryptedAppTicketResponse_t {
    uint8_t unk00[0x10];
    uint64_t m_hAPICall;
    void* m_pObj;
    void* m_Func;
};

// src: RTTI
class BSSteamSystemUtility {
public:
    void DoAuthenticateUser();

    uint8_t unk00[0xa8];
    void (*pUserAuthNotificationCallback)(int);
    uint8_t unkB0[0x78];
    bool bSteamInitialized;
    uint8_t unk129[7];
    CCallResult_BSSteamSystemUtility_EncryptedAppTicketResponse_t authResult;
};

void BSSteamSystemUtility::DoAuthenticateUser()
{
    if (bSteamInitialized && SteamUser() && !UserAuthID) {
        uint32_t includedData = 0;
        void* user = SteamUser();
        typedef uint64_t (*RequestTicketFn)(void*, uint32_t*, int);
        uint64_t apiCall = (*(RequestTicketFn**)user)[20](user, &includedData, 4);

        CCallResult_BSSteamSystemUtility_EncryptedAppTicketResponse_t* result = &authResult;
        if (result->m_hAPICall)
            SteamAPI_UnregisterCallResult(result, result->m_hAPICall);
        result->m_hAPICall = apiCall;
        result->m_pObj = this;
        result->m_Func = BSSteamSystemUtility_OnUserAuthenticated;
        if (apiCall)
            SteamAPI_RegisterCallResult(result, apiCall);
    } else if (pUserAuthNotificationCallback) {
        pUserAuthNotificationCallback(0);
    }
}
}   // namespace ns_BSSteamSystemUtility_DoAuthenticateUser

// @f4 0x1414819d0  bssteam/BSSteamSystemUtility.cpp:175
namespace ns_BSSteamSystemUtility_DoDisplayMarketplaceDialog {

extern "C" __declspec(dllimport) ISteamApps* __cdecl SteamApps();   // Steamworks SDK

// src: Steamworks SDK (ISteamFriends: slot 31 ActivateGameOverlayToStore)
class ISteamFriends {
public:
    virtual void GetPersonaName();
    virtual void SetPersonaName();
    virtual void GetPersonaState();
    virtual void GetFriendCount();
    virtual void GetFriendByIndex();
    virtual void GetFriendRelationship();
    virtual void GetFriendPersonaState();
    virtual void GetFriendPersonaName();
    virtual void GetFriendGamePlayed();
    virtual void GetFriendPersonaNameHistory();
    virtual void GetFriendSteamLevel();
    virtual void GetPlayerNickname();
    virtual void GetFriendsGroupCount();
    virtual void GetFriendsGroupIDByIndex();
    virtual void GetFriendsGroupName();
    virtual void GetFriendsGroupMembersCount();
    virtual void GetFriendsGroupMembersList();
    virtual void HasFriend();
    virtual void GetClanCount();
    virtual void GetClanByIndex();
    virtual void GetClanName();
    virtual void GetClanTag();
    virtual void GetClanActivityCounts();
    virtual void DownloadClanActivityCounts();
    virtual void GetFriendCountFromSource();
    virtual void GetFriendFromSourceByIndex();
    virtual void IsUserInSource();
    virtual void SetInGameVoiceSpeaking();
    virtual void ActivateGameOverlay();
    virtual void ActivateGameOverlayToUser();
    virtual void ActivateGameOverlayToWebPage();
    virtual void ActivateGameOverlayToStore(uint32_t appID, int32_t flag);
};

extern "C" __declspec(dllimport) ISteamFriends* __cdecl SteamFriends();   // Steamworks SDK

class BSSteamSystemUtility;

// src: RTTI (slot 12 of BSSteamSystemUtility's vtable); the function's name is not known. Opens the Steam overlay's
// store page for the DLC at the index (its app ID from Steam; the base store page without one).
void BSSteamSystemUtility_DoDisplayMarketplaceDialog(BSSteamSystemUtility* utility, uint32_t aDLCIndex)
{
    ISteamFriends* pfriends = SteamFriends();
    if (pfriends) {
        uint32_t appID = 0;
        if (aDLCIndex < 0xFFFFFFFF && SteamApps()) {
            bool available = false;
            char szname[0x104];
            memset(szname, 0, sizeof(szname));
            SteamApps()->BGetDLCDataByIndex(aDLCIndex, &appID, &available, szname, sizeof(szname));
        }
        pfriends->ActivateGameOverlayToStore(appID, 0);
    }
}
}   // namespace ns_BSSteamSystemUtility_DoDisplayMarketplaceDialog

// @f4 0x141481a90  bssteam/BSSteamSystemUtility.cpp:193
namespace ns_BSSteamSystemUtility_DoGetAdditionalContentIsOwned {
// Minimal Steam API surface used by this function (steam_api interface layout).
class ISteamApps {
public:
    virtual bool BIsSubscribed() = 0;
    virtual bool BIsLowViolence() = 0;
    virtual bool BIsCybercafe() = 0;
    virtual bool BIsVACBanned() = 0;
    virtual const char* GetCurrentGameLanguage() = 0;
    virtual const char* GetAvailableGameLanguages() = 0;
    virtual bool BIsDlcInstalled(unsigned int appID) = 0;
    virtual unsigned int GetEarliestPurchaseUnixTime(unsigned int appID) = 0;
    virtual bool BIsSubscribedFromFreeWeekend() = 0;
    virtual int GetDLCCount() = 0;
    virtual bool BIsAppInstalledReserved() = 0;
    virtual bool BGetDLCDataByIndex(int iDLC, unsigned int* pAppID, bool* pbAvailable, char* pchName, int cchNameBufferSize) = 0;
};
class ISteamUser;
extern "C" {
__declspec(dllimport) ISteamApps* SteamApps();
__declspec(dllimport) ISteamUser* SteamUser();
}


class BSSteamSystemUtility : public BSSystemUtility {
public:
    virtual bool DoGetAdditionalContentIsOwned(unsigned int aDLCIndex) const;
};

// src: PC_PDB_2019 0x141481a90
bool BSSteamSystemUtility::DoGetAdditionalContentIsOwned(unsigned int aDLCIndex) const
{
    bool owned = (aDLCIndex == 0);
    ISteamApps* papps = SteamApps();
    ISteamUser* puser = SteamUser();
    if (papps != 0 && puser != 0 && aDLCIndex != 0) {
        unsigned int appID = 0;
        bool available = false;
        char szname[260];
        memset(szname, 0, sizeof(szname));
        papps->BGetDLCDataByIndex(aDLCIndex, &appID, &available, szname, sizeof(szname));
        owned = papps->BIsDlcInstalled(appID);
    }
    return owned;
}
}   // namespace ns_BSSteamSystemUtility_DoGetAdditionalContentIsOwned

// @f4 0x141481b50  bssteam/BSSteamSystemUtility.cpp:210
namespace ns_BSSteamSystemUtility_DoGetAdditionalContentIsInstalled {
// src: PC_PDB_2019 0x141481b50

typedef uint32_t AppId_t;


class ISteamUser;

extern "C" __declspec(dllimport) ISteamApps* SteamApps();
extern "C" __declspec(dllimport) ISteamUser* SteamUser();

class BSSteamSystemUtility
{
public:
    virtual bool DoGetAdditionalContentIsInstalled(unsigned int aDLCIndex) const;
};

bool BSSteamSystemUtility::DoGetAdditionalContentIsInstalled(unsigned int aDLCIndex) const
{
    bool installed = aDLCIndex == 0;
    ISteamApps* papps = SteamApps();
    ISteamUser* puser = SteamUser();
    if (papps && puser && aDLCIndex)
    {
        AppId_t appID = 0;
        bool available = false;
        char szname[260];
        memset(szname, 0, sizeof(szname));
        papps->BGetDLCDataByIndex(aDLCIndex, &appID, &available, szname, sizeof(szname));
        installed = papps->BIsDlcInstalled(appID);
    }
    return installed;
}
}   // namespace ns_BSSteamSystemUtility_DoGetAdditionalContentIsInstalled

// @f4 0x141481c10  bssteam/BSSteamSystemUtility.cpp:227
namespace ns_BSSteamSystemUtility_DoGetAdditionalContentIsAvailable {

extern "C" __declspec(dllimport) ISteamApps* __cdecl SteamApps();   // Steamworks SDK

class BSSteamSystemUtility;

// src: RTTI (slot 15 of BSSteamSystemUtility's vtable); the function's name is not known. Says whether the DLC at the
// index is available (index 0, the base game, always is) through Steam.
bool BSSteamSystemUtility_DoGetAdditionalContentIsAvailable(const BSSteamSystemUtility* utility, uint32_t aDLCIndex)
{
    bool available = aDLCIndex == 0;
    ISteamApps* papps = SteamApps();
    if (papps && aDLCIndex) {
        uint32_t appID = 0;
        char szname[0x104];
        memset(szname, 0, sizeof(szname));
        papps->BGetDLCDataByIndex(aDLCIndex, &appID, &available, szname, sizeof(szname));
    }
    return available;
}
}   // namespace ns_BSSteamSystemUtility_DoGetAdditionalContentIsAvailable

// @f4 0x141481cb0  bssteam/BSSteamSystemUtility.cpp:241
struct _iobuf;
extern "C" __declspec(dllimport) _iobuf* __cdecl fopen(const char* name, const char* mode);
extern "C" __declspec(dllimport) int __cdecl fclose(_iobuf* file);

int32_t BSsprintf_char_uint64(char* buffer, uint32_t size, const char* format, ...);  // formats into the buffer
const char* BSGameDataSystemUtility_GetDLCMasterFile(uint32_t index);                                    // the content file's name

class BSSteamSystemUtility;

// src: RTTI (slot 16 of BSSteamSystemUtility's vtable); the function's name is not known. Says whether the content
// file for the index is present (index 0, the base game, always is) by opening Data\<name>.
bool BSSteamSystemUtility_DoGetAdditionalContentIsDownloaded(BSSteamSystemUtility* utility, uint32_t aDLCIndex)
{
    bool isDownloaded = aDLCIndex == 0;
    if (aDLCIndex != 0) {
        char filename[0x104];
        BSsprintf_char_uint64(filename, sizeof(filename), "Data\\%s", BSGameDataSystemUtility_GetDLCMasterFile(aDLCIndex - 1));
        _iobuf* pfile = fopen(filename, "r");
        isDownloaded = pfile != 0;
        if (pfile) {
            fclose(pfile);
        }
    }
    return isDownloaded;
}

// @f4 0x141481d60  sdk/steamworks/public/steam/steam_api.h:280
namespace ns_CCallback_BSSteamSystemUtility_DlcInstalled_t_0_ctor {
extern "C" void* CCallback_BSSteamSystemUtility_DlcInstalled_t_0_vftable;
extern "C" void* imp_SteamAPI_RegisterCallback;

struct CCallback {
    void* vtable;
    uint8_t m_nCallbackFlags;
    uint8_t unk_field_1[3];
    uint32_t m_iCallback;
    void* m_pObj;
    void* m_Func;
};

extern "C" CCallback* CCallback_BSSteamSystemUtility_DlcInstalled_t_0_ctor(CCallback* self, void* pObj, void* func)
{
    self->vtable = &CCallback_BSSteamSystemUtility_DlcInstalled_t_0_vftable;
    self->m_nCallbackFlags = 0;
    self->m_iCallback = 0;
    self->m_pObj = pObj;
    self->m_Func = func;
    if (pObj != nullptr && func != nullptr) {
        self->m_pObj = pObj;
        self->m_Func = func;
        reinterpret_cast<void(__fastcall*)(void*, int)>(imp_SteamAPI_RegisterCallback)(self, 0x3ed);
    }
    return self;
}
}   // namespace ns_CCallback_BSSteamSystemUtility_DlcInstalled_t_0_ctor

// @f4 0x141481db0  sdk/steamworks/public/steam/steam_api.h:280
namespace ns_CCallback_BSSteamSystemUtility_GameOverlayActivated_t_0_ctor {
class CCallbackBase
{
public:
    CCallbackBase() : m_nCallbackFlags(0), m_iCallback(0) {}
    virtual void Run(void* pvParam) = 0;
    virtual void Run(void* pvParam, bool bIOFailure, uint64_t hSteamAPICall) = 0;
    virtual int GetCallbackSizeBytes() = 0;

    uint8_t m_nCallbackFlags;
    int m_iCallback;
};

extern "C" __declspec(dllimport) void __cdecl SteamAPI_RegisterCallback(CCallbackBase* pCallback, int iCallback);

class BSSteamSystemUtility;
struct GameOverlayActivated_t
{
    enum { k_iCallback = 331 };
};

template <class T, class P, bool bGameServer = false>
class CCallback : public CCallbackBase
{
public:
    typedef void (T::*func_t)(P*);

    CCallback(T* pObj, func_t func) : m_pObj(pObj), m_Func(func)
    {
        if (pObj && func)
            Register(pObj, func);
    }

    void Register(T* pObj, func_t func)
    {
        m_pObj = pObj;
        m_Func = func;
        SteamAPI_RegisterCallback(this, P::k_iCallback);
    }

    virtual void Run(void* pvParam);
    virtual void Run(void* pvParam, bool bIOFailure, uint64_t hSteamAPICall);
    virtual int GetCallbackSizeBytes();

    T* m_pObj;
    func_t m_Func;
};

class BSSteamSystemUtility {};

typedef CCallback<BSSteamSystemUtility, GameOverlayActivated_t, false> OverlayCallback;

OverlayCallback* CCallback_BSSteamSystemUtility_GameOverlayActivated_t_0_ctor(OverlayCallback* self, BSSteamSystemUtility* pObj, void (BSSteamSystemUtility::*func)(GameOverlayActivated_t*))
{
    self->OverlayCallback::CCallback(pObj, func);
    return self;
}
}   // namespace ns_CCallback_BSSteamSystemUtility_GameOverlayActivated_t_0_ctor

// @f4 0x141481e20
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSSteamSystemUtility_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSSteamSystemUtility_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSSteamSystemUtility_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}

// @f4 0x141481e80  bssystemutilities/BSSystemUtility.h:316
class BSSteamSystemUtility;

bool BSSystemUtility_DoDeleteAdditionalContent(const BSSteamSystemUtility*)
{
    return false;
}

// @f4 0x141481e90  bssystemutilities/BSSystemUtility.h:293
class BSSteamSystemUtility;

void BSSystemUtility_DoDisplayNoUserWarningDialog(BSSteamSystemUtility*)
{
}

// @f4 0x141481ea0  bssystemutilities/BSSystemUtility.h:291
class BSSteamSystemUtility;

void BSSystemUtility_DoDisplaySelectUserDialog(BSSteamSystemUtility*)
{
}

// @f4 0x141481eb0  bssystemutilities/BSSystemUtility.h:295
// src: reasoned layout: a one-shot flag at +0xe4
struct OnceView {
    char unk000[0xe4];
    bool UserEngaged;  // e4
};

// src: reasoned; marks the flag set and calls the callback with its previous value. Name unknown.
void BSSystemUtility_DoDisplaySelectUserDialogAsync(OnceView* object, void (*apfnValidateCB)(bool wasDone))
{
    bool userAlreadyEngagedC = object->UserEngaged;
    object->UserEngaged = true;
    apfnValidateCB(userAlreadyEngagedC);
}

// @f4 0x141481ed0  bssystemutilities/BSSystemUtility.h:319

class BGSProcedureRangeExecState
{
public:
    const void* BSSystemUtility_DoGetAdditionalContentDataPrefix() const;
};

const void* BGSProcedureRangeExecState::BSSystemUtility_DoGetAdditionalContentDataPrefix() const
{
    return "";
}

// @f4 0x141481ee0  bssystemutilities/BSSystemUtility.h:289
class BSSteamSystemUtility;

bool BSSystemUtility_DoGetUserIcon(const BSSteamSystemUtility*)
{
    return false;
}

// @f4 0x141481ef0  bssystemutilities/BSSystemUtility.h:287
// src: reasoned; clears *apBuffer when both pointers are given. Name unknown.
void BSSystemUtility_DoGetUserName(void* unused, bool* apBuffer, void* auiBufferSize)
{
    if (apBuffer && auiBufferSize) {
        *apBuffer = false;
    }
}

// @f4 0x141481f00  bssystemutilities/BSSystemUtility.h:283
class BSSteamSystemUtility;

bool BSSystemUtility_DoGetUserSignedIn(const BSSteamSystemUtility*)
{
    return true;
}

// @f4 0x141481f10  bssystemutilities/BSSystemUtility.h:322
class BSSteamSystemUtility;

void BSSystemUtility_DoRequireMinimumProcessorResources(BSSteamSystemUtility*)
{
}

// @f4 0x141481f20  bssystemutilities/BSSystemUtility.h:328
class BSSteamSystemUtility;

void BSSystemUtility_DoResumeDeferredSignOut(BSSteamSystemUtility*)
{
}

// @f4 0x141481f30  bssystemutilities/BSSystemUtility.h:325
class BSSteamSystemUtility;

bool BSSystemUtility_DoSetUserFromController(const BSSteamSystemUtility*)
{
    return false;
}

// @f4 0x141481f40  bssystemutilities/BSSystemUtility.h:229
class BSSteamSystemUtility;

bool BSSystemUtility_QHardwareDipSwitch(const BSSteamSystemUtility*)
{
    return false;
}

// @f4 0x141481f50  sdk/steamworks/public/steam/steam_api.h:293
namespace ns_CCallback_BSSteamSystemUtility_DlcInstalled_t_0_Register {
extern "C" void* imp_SteamAPI_UnregisterCallback;
extern "C" void* imp_SteamAPI_RegisterCallback;

struct CCallback_BSSteamSystemUtility_DlcInstalled_t_0 {
    uint8_t unk00[8];
    uint8_t m_nCallbackFlags;
    uint8_t unk09[7];
    void* m_pObj;
    void* m_Func;
};

extern "C" void CCallback_BSSteamSystemUtility_DlcInstalled_t_0_Register(CCallback_BSSteamSystemUtility_DlcInstalled_t_0* self, void* pObj, void* func)
{
    if (pObj == nullptr) {
        return;
    }
    if (func != nullptr) {
        if (self->m_nCallbackFlags & 1) {
            reinterpret_cast<void(__cdecl*)(CCallback_BSSteamSystemUtility_DlcInstalled_t_0*)>(imp_SteamAPI_UnregisterCallback)(self);
        }
        self->m_pObj = pObj;
        self->m_Func = func;
        reinterpret_cast<void(__cdecl*)(CCallback_BSSteamSystemUtility_DlcInstalled_t_0*, int)>(imp_SteamAPI_RegisterCallback)(self, 0x3ed);
    }
}
}   // namespace ns_CCallback_BSSteamSystemUtility_DlcInstalled_t_0_Register

// @f4 0x141481fb0  sdk/steamworks/public/steam/steam_api.h:293
namespace ns_CCallback_BSSteamSystemUtility_GameOverlayActivated_t_0_Register {
// A Steam callback registration node.  src: reasoned name
struct CCallback_BSSteamSystemUtility_GameOverlayActivated_t_0 {
    char pad00[0x08];
    uint8_t m_nCallbackFlags;    // +0x08
    char pad09[0x07];
    void* m_pObj;    // +0x10
    void* m_Func;    // +0x18
};

// Steamworks callback API.  src: import name
extern "C" __declspec(dllimport) void SteamAPI_UnregisterCallback(CCallback_BSSteamSystemUtility_GameOverlayActivated_t_0* node);
extern "C" __declspec(dllimport) void SteamAPI_RegisterCallback(CCallback_BSSteamSystemUtility_GameOverlayActivated_t_0* node, int id);

// Registers the callback unless it is already registered.  src: reasoned name
void CCallback_BSSteamSystemUtility_GameOverlayActivated_t_0_Register(CCallback_BSSteamSystemUtility_GameOverlayActivated_t_0* self, void* pObj, void* func)
{
    if (pObj == NULL)
        return;

    if (func != NULL) {
        if ((self->m_nCallbackFlags & 1) != 0)
            SteamAPI_UnregisterCallback(self);

        self->m_pObj = pObj;
        self->m_Func = func;

        SteamAPI_RegisterCallback(self, 0x14b);
    }
}
}   // namespace ns_CCallback_BSSteamSystemUtility_GameOverlayActivated_t_0_Register

// @f4 0x141482010  sdk/steamworks/public/steam/steam_api.h:203
namespace ns_CCallResult_BSSteamSystemUtility_EncryptedAppTicketResponse_t_Set {
struct CCallResult_BSSteamSystemUtility_EncryptedAppTicketResponse_t;

struct CCallResult_BSSteamSystemUtility_EncryptedAppTicketResponse_t
{
    uint8_t pad0[0x10];
    void* m_hAPICall; // +0x10
    void* m_pObj; // +0x18
    void* m_Func; // +0x20
};

extern "C" __declspec(dllimport) void __stdcall SteamAPI_RegisterCallResult(CCallResult_BSSteamSystemUtility_EncryptedAppTicketResponse_t*, void*);
extern "C" __declspec(dllimport) void __stdcall SteamAPI_UnregisterCallResult(CCallResult_BSSteamSystemUtility_EncryptedAppTicketResponse_t*, void*, void*, void*);

void CCallResult_BSSteamSystemUtility_EncryptedAppTicketResponse_t_Set(CCallResult_BSSteamSystemUtility_EncryptedAppTicketResponse_t* apArg1, void* hAPICall, void* p, void* func)
{
    if (apArg1->m_hAPICall != 0)
    {
        SteamAPI_UnregisterCallResult(apArg1, apArg1->m_hAPICall, p, func);
    }
    apArg1->m_hAPICall = hAPICall;
    apArg1->m_pObj = p;
    apArg1->m_Func = func;
    if (hAPICall != 0)
    {
        SteamAPI_RegisterCallResult(apArg1, hAPICall);
    }
}
}   // namespace ns_CCallResult_BSSteamSystemUtility_EncryptedAppTicketResponse_t_Set
