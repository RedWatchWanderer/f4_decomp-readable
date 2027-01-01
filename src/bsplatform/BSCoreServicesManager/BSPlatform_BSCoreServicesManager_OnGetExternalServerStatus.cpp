#include "shared/bs_platform_requests.h"

#include <string.h>

// The original was built with precompiled headers: only then the compiler calls std::_Container_base0::_Orphan_all in the DLL.
#pragma hdrstop("engine_headers.pch")

namespace bnet {
namespace Status {
class ExtServerStatusResult
{
public:
    class StatusEntry
    {
    public:
        enum class Value
        {
            Up = 0,
            Down = 1,
            Unknown = 2,
        };

        const char* GetName() const { return m_name.c_str(); }
        Value GetValue() const { return m_value; }

    private:
        _impl::FixedString<50, true, true, _impl::StdAllocator<char> > m_name;                   // 0x00
        Value m_value;                                                                           // 0x58
        _impl::FixedString<64, true, true, _impl::StdAllocator<char> > m_valueRepresentation;    // 0x60
    };

    ArrayView<StatusEntry> GetStatuses() const { return ArrayView<StatusEntry>(m_statuses.data(), m_statuses.size()); }

private:
    _impl::FixedVector<StatusEntry, 4, true, _impl::StdAllocator<StatusEntry> > m_statuses;    // 0x00
};
}
}

namespace BSPlatform {
struct BSExternalServerStatusInfo
{
    enum Status : unsigned int
    {
        Up = 0,
        Down = 1,
        Unknown = 2,
    };

    BSExternalServerStatusInfo() { Reset(); }
    void Reset()
    {
        eCreationClubStatus = Unknown;
        eModsStatus = Unknown;
    }

    Status eCreationClubStatus;    // 0x0
    Status eModsStatus;            // 0x4
};

BSExternalServerStatusInfo::Status GetBNetExtServerStatus(bnet::Status::ExtServerStatusResult::StatusEntry::Value aeStatus);

class BSCoreServicesManager
{
private:
    void OnGetExternalServerStatus(unsigned __int64 aOperationId, bnet::UniquePtr<bnet::Status::ExtServerStatusResult>&& aupResult,
        bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo);

    BSBethesdaPlatform* pParent;    // 0x0
    int iMotdProductId;             // 0x8
    BSString sCachedMotdMessage;    // 0x10
};
}

// Passes the state of the Creation Club and of the mods on to the one who asked.
// src: PC_PDB_2019 0x1425da9a0
void BSPlatform::BSCoreServicesManager::OnGetExternalServerStatus(unsigned __int64 aOperationId,
    bnet::UniquePtr<bnet::Status::ExtServerStatusResult>&& aupResult, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo)
{
    typedef std::function<void(BNetResult, unsigned __int64, const BSExternalServerStatusInfo&)> Callback;

    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);
    BSAsyncRequestBase* pPequestBase = pParent->GetRequest(aOperationId);
    if (pPequestBase)
    {
        BSAsyncRequest<Callback>* pRequest = dynamic_cast<BSAsyncRequest<Callback>*>(pPequestBase);
        if (pRequest)
        {
            const BNetResult eResult = GetBNetResult(aeErrorCode);
            BSExternalServerStatusInfo statusInfo;
            if (aupResult.get() && eResult == BNET_SUCCESS)
            {
                for (const bnet::Status::ExtServerStatusResult::StatusEntry status : aupResult->GetStatuses())
                {
                    if (_stricmp("CreationClub", status.GetName()) == 0)
                        statusInfo.eCreationClubStatus = GetBNetExtServerStatus(status.GetValue());
                    else if (_stricmp("Mods", status.GetName()) == 0)
                        statusInfo.eModsStatus = GetBNetExtServerStatus(status.GetValue());
                }
            }
            if (pRequest->callback)
                pRequest->callback(eResult, aOperationId, statusInfo);
        }
        pParent->DeleteRequest(aOperationId);
    }
}
