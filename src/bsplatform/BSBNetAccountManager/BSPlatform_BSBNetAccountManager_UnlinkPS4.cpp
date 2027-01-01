#define _VARIADIC_MAX 10
#include "f4_common.h"
#include <functional>
#include "MemoryManager.h"

// src: PC_PDB_2019 0x1425b47a0 (BSPlatform/BSBNetAccountManager.cpp)

// The game's global operator new (src: PC_PDB_2019, MemoryManager.h)
inline void* operator new(size_t aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

namespace BSPlatform
{
    // src: PC_PDB_2019 (BSPlatform::BNetResult, reduced)
    enum BNetResult
    {
        BNET_UNKNOWN_ERROR = 4,
        BNET_NOT_LOGGED_IN = 7
    };

    // src: PC_PDB_2019 (BSPlatform::BSBethesdaPlatform, reduced)
    class BSBethesdaPlatform
    {
    private:
        friend class BSBNetAccountManager;
        BNetResult FlushRequest(unsigned __int64 auiRequestID);
    };

    // src: PC_PDB_2019 (BSPlatform::BSBNetAccountManager, reduced)
    class BSBNetAccountManager
    {
    public:
        bool IsLoggedIn(bool abCheckServer) const;
        BNetResult UnlinkPS4(const char* apPassword);
        unsigned __int64 UnlinkPS4Async(const char* apPassword, std::function<void(BNetResult, unsigned __int64)> aCallback);

    private:
        // the unlink request's completion callback (stores the result)
        void UnlinkSyncCallback(BNetResult aeResult, unsigned __int64 auiRequestID, BNetResult* apResult);

        BSBethesdaPlatform* pParent;   // 00
    };
}

BSPlatform::BNetResult BSPlatform::BSBNetAccountManager::UnlinkPS4(const char* apPassword)
{
    BNetResult eresult = BNET_UNKNOWN_ERROR;
    if (IsLoggedIn(false))
    {
        unsigned __int64 uirequestId = UnlinkPS4Async(apPassword,
            std::bind(&BSBNetAccountManager::UnlinkSyncCallback, this, std::placeholders::_1, std::placeholders::_2, &eresult));
        pParent->FlushRequest(uirequestId);
        return eresult;
    }
    return BNET_NOT_LOGGED_IN;
}
