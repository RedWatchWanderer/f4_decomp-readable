// src: PC_PDB_2019 0x1425b4dc0
#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <functional>
#include "MemoryManager.h"

inline void* operator new(size_t auiSize) {
    return MemoryManager::Instance().Allocate(auiSize, 0, false);
}

namespace BSPlatform {

enum BNetResult {
    BNET_UNKNOWN_ERROR = 4,
    BNET_NOT_LOGGED_IN = 7
};

enum BNetPlatform {
    BNET_WINDOWS = 0
};

class BSBethesdaPlatform {
private:
    BNetResult FlushRequest(uint64_t auiRequestId);
    friend class BSBNetAccountManager;
};

class BSBNetAccountManager {
public:
    BSBethesdaPlatform* pParent;

    bool IsLoggedIn(bool abCheckSession) const;
    uint64_t VerifyLinkAsync(BNetPlatform aePlatform, std::function<void(BNetResult, uint64_t)> aCallback);
    void VerifyLinkSyncCallback(BNetResult aeResult, uint64_t auiRequestId, BNetResult* apeOutResult);

    BNetResult VerifyLink(BNetPlatform aePlatform);
};

BNetResult BSBNetAccountManager::VerifyLink(BNetPlatform aePlatform) {
    BNetResult eresult = BNET_UNKNOWN_ERROR;
    if (IsLoggedIn(false)) {
        uint64_t uirequestId = VerifyLinkAsync(
            aePlatform,
            std::bind(&BSBNetAccountManager::VerifyLinkSyncCallback, this, std::placeholders::_1, std::placeholders::_2, &eresult));
        pParent->FlushRequest(uirequestId);
        return eresult;
    }
    return BNET_NOT_LOGGED_IN;
}

}
