#pragma once
// The game's side of the bnet library: its requests and the object that keeps them
// (src: PC_PDB_2019: bases, members, enumerators; of the methods and the enumerators, those that the source uses).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTSingletonSDM.h"
#include "shared/bnet_types.h"
#include "shared/bs_containers.h"

#include <chrono>
#include <functional>

namespace bnet {
class HttpResponseInfo;
}

namespace BSPlatform {
class BSBNetAccountManager;
class BSCoreServicesManager;
class BSCreationClubManager;

enum BNetResult : int
{
    BNET_SUCCESS = 0,
    BNET_UNKNOWN_ERROR = 4,
    BNET_INVALID_CREDENTIALS = 0x6a,
};

BNetResult GetBNetResult(bnet::BNetError aeError);

class BSAsyncRequestBase
{
public:
    BSAsyncRequestBase(bnet::AsyncOperationProxy&& arrAsyncProxy) : asyncProxy(std::move(arrAsyncProxy)), iCreateTime(0), uNameCrc32(0)
    {
        iCreateTime = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch()).count();
    }
    virtual ~BSAsyncRequestBase() {}

private:
    bnet::AsyncOperationProxy asyncProxy;    // 0x08
    __int64 iCreateTime;                     // 0x28, in milliseconds
    BSFixedString sName;                     // 0x30
    unsigned int uNameCrc32;                 // 0x38
};

// A request that calls a function when the answer is there.
template <class Callback> class BSAsyncRequest : public BSAsyncRequestBase
{
public:
    BSAsyncRequest(bnet::AsyncOperationProxy&& arrAsyncProxy, Callback&& arrCallback)
        : BSAsyncRequestBase(std::move(arrAsyncProxy)), callback(std::move(arrCallback))
    {
    }

    Callback callback;    // 0x40
};

class BSBethesdaPlatform : public BSTSingletonSDM<BSBethesdaPlatform, BSTSingletonSDMOpStaticBuffer>
{
public:
    virtual ~BSBethesdaPlatform();

    bool IsInitialized() const { return bInitialized; }

private:
    friend class BSBNetAccountManager;
    friend class BSCoreServicesManager;
    friend class BSCreationClubManager;

    bool AddRequest(unsigned __int64 auiRequestId, BSAsyncRequestBase* apRequest);
    BSAsyncRequestBase* GetRequest(unsigned __int64 auiRequestId) const;
    bool DeleteRequest(unsigned __int64 auiRequestId);

    bool bEnablePlatform;                       // 0x09
    bool bInitialized;                          // 0x0a
    bool bEditor;                               // 0x0b
    __int64 Environment[14];                    // 0x10, a BSBNetEnvironment
    BSString sCountryCode;               // 0x80
    BSString sLanguageCode;              // 0x90
    BSBNetAccountManager* pAccountManager;      // 0xa0
    // more members follow: not used here
};

class BSBNetLogger
{
public:
    static void SubmitRequestForLogging(unsigned __int64 auiRequestId, const char* apName);
    static void SubmitResponseForLogging(unsigned __int64 auiRequestId, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo);
};
}
