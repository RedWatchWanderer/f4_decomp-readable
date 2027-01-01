#include "f4_common.h"
#include <map>
#include <windows.h>
#include "shared/DynamicMemoryManagementPol.h"
#include "MemoryManager.h"

// The game routes the global delete to its own heap.
inline void __cdecl operator delete(void* pMemory)
{
    MemoryManager::Instance().Deallocate(pMemory, false);
}

class BSCriticalSection
{
public:
    ~BSCriticalSection() { DeleteCriticalSection(&kSection); }

    CRITICAL_SECTION kSection;
};


// Heap-backed string: the buffer is released with the game heap.
template <class T, int N, class MemoryPolicy>
class BSStringT
{
public:
    ~BSStringT()
    {
        T* pOld = pString;
        if (pOld) {
            MemoryManager::Instance().Deallocate(pOld, false);
            pString = 0;
        }
    }

    T* pString;
    unsigned int uiLength;   // meaning unknown
    unsigned int uiCapacity; // meaning unknown
};

namespace BSPlatform {

class BSAsyncRequestBase;
class BSBNetAccountManager;
class BSModsManager;
class BSCreationClubManager;
class BSCoreServicesManager;

class BSTerminatedCallback
{
public:
    virtual ~BSTerminatedCallback();
};

enum EnvironmentType { ENV_UNKNOWN };

class BSBNetEnvironment
{
public:
    ~BSBNetEnvironment();

    EnvironmentType eEnvironment;
    BSStringT<char, -1, DynamicMemoryManagementPol> sBeamKey;
    BSStringT<char, -1, DynamicMemoryManagementPol> sOAuthId;
    int iEntitlementsProductId;
    int iMotdProductId;
    BSStringT<char, -1, DynamicMemoryManagementPol> sLoggingKey;
    int iLoggingProductId;
    bool bEnableLogging;
    int iMinHttpResonseStatusToLog;
    bool bEnableEventLogging;
    bool bIsLiveEventLogging;
    BSStringT<char, -1, DynamicMemoryManagementPol> sAccountsURL;
    BSStringT<char, -1, DynamicMemoryManagementPol> sModsURL;
};

// Layout not known: 136 bytes, meaning unknown.
class BSBizIntEventManager
{
public:
    ~BSBizIntEventManager();

    unsigned __int64 uiUnknown00;
    unsigned __int64 uiUnknown08;
    unsigned __int64 uiUnknown10;
    unsigned __int64 uiUnknown18;
    unsigned __int64 uiUnknown20;
    unsigned __int64 uiUnknown28;
    unsigned __int64 uiUnknown30;
    unsigned __int64 uiUnknown38;
    unsigned __int64 uiUnknown40;
    unsigned __int64 uiUnknown48;
    unsigned __int64 uiUnknown50;
    unsigned __int64 uiUnknown58;
    unsigned __int64 uiUnknown60;
    unsigned __int64 uiUnknown68;
    unsigned __int64 uiUnknown70;
    unsigned __int64 uiUnknown78;
    unsigned __int64 uiUnknown80;
};

class BSBethesdaPlatform;
extern BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_BSPlatform;   // pinstanceS

struct BSTSingletonSDMOpStaticBuffer {};

template <class T, class Policy>
class BSTSingletonSDM
{
public:
    ~BSTSingletonSDM() { BSTSingletonSDMBase_pinstanceS_BSPlatform = 0; }
};

class BSBethesdaPlatform : public BSTSingletonSDM<BSBethesdaPlatform, BSTSingletonSDMOpStaticBuffer>
{
public:
    virtual ~BSBethesdaPlatform();
    void Shutdown();

    bool bEnablePlatform;
    bool bInitialized;
    bool bEditor;
    BSBNetEnvironment Environment;
    BSStringT<char, -1, DynamicMemoryManagementPol> sCountryCode;
    BSStringT<char, -1, DynamicMemoryManagementPol> sLanguageCode;
    BSBNetAccountManager* pAccountManager;
    BSModsManager* pModsManager;
    BSCreationClubManager* pCreationClubManager;
    BSCoreServicesManager* pCoreServicesManager;
    BSBizIntEventManager BizIntEventManager;
    std::map<unsigned __int64, BSAsyncRequestBase*> AsyncRequests;
    BSCriticalSection AsyncRequestsCS;
    BSTerminatedCallback* pTerminatedCallback;
};

// src: PC_PDB_2019 0x142572100
BSBethesdaPlatform::~BSBethesdaPlatform()
{
    Shutdown();
    delete pTerminatedCallback;
}

}
