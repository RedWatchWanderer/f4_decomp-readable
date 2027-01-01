#include "shared/bnet_http_response.h"

#include <algorithm>

namespace bnet {
// An account and its name at an external service.
class ExternalIdAccountInfo
{
public:
    const char* GetExternalId() const;

    _impl::FixedString<40, true, true, _impl::StdAllocator<char> > m_accountId;      // 0x00
    _impl::FixedString<64, true, false, _impl::StdAllocator<char> > m_externalId;    // 0x48
};

bool operator<(const ExternalIdAccountInfo& arFirst, const ExternalIdAccountInfo& arSecond);

typedef _impl::FixedVector<ExternalIdAccountInfo, 4, true, _impl::StdAllocator<ExternalIdAccountInfo> > ExternalIdAccountInfos;

class ExternalServiceRetrieveAccountRequest : public HttpRequest<Callback<UniquePtr<ExternalIdAccountInfos>, HttpResponseInfo> >
{
public:
    virtual UniquePtr<BaseCallback> ApplyResponse(HttpResponse&& aResponse);
};

BNetError StatusCodeToUslError(int aiStatusCode, int aiCode);
}

// Reads the accounts out of the server's answer and sorts them.
// src: PC_PDB_2019 0x142665cf0
bnet::UniquePtr<bnet::BaseCallback> bnet::ExternalServiceRetrieveAccountRequest::ApplyResponse(HttpResponse&& aResponse)
{
    SetResponseInfo(aResponse);
    const BNetError error = StatusCodeToUslError(aResponse.GetStatusCode(), aResponse.GetCode());
    if (aResponse.HasError())
        return SetError(error);

    _impl::FixedVector<const ElementNode*, 32, true, _impl::StdAllocator<const ElementNode*> > nodes;
    if (aResponse.GetData().GetElementNodeArray("accounts", nodes) != ElementNode::Success)
    {
        SetAdditionalInfo("\"accounts\" not found in response");
        return SetError(BNetError::DataNotFound);
    }

    UniquePtr<ExternalIdAccountInfos> accounts = _impl::UniquePtrFactory::Create(_impl::Memory::New<ExternalIdAccountInfos>(nodes.size()));
    for (size_t i = 0; i < nodes.size(); ++i)
    {
        const ElementNode* node = nodes[i];
        JsonSubString accountId;
        if (node->GetString("account_id", accountId) != ElementNode::Success)
        {
            SetAdditionalInfo("\"account_id\" not found in \"accounts\"");
            return SetError(BNetError::DataNotFound);
        }
        JsonSubString externalId;
        if (node->GetString("external_id", externalId) != ElementNode::Success)
        {
            SetAdditionalInfo("\"external_id\" not found in \"accounts\"");
            return SetError(BNetError::DataNotFound);
        }
        accountId.CopyTo((*accounts)[i].m_accountId);
        externalId.CopyTo((*accounts)[i].m_externalId);
    }
    std::sort(accounts->begin(), accounts->end());

    m_callback->SetData(std::move(accounts));
    m_callback->SetError(error);
    return std::move(m_callback);
}
