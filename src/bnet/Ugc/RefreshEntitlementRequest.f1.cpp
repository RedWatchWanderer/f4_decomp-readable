#include "shared/bnet_http_request.h"

namespace bnet_std {
struct void_t
{
};
}

namespace bnet {
typedef Callback<bnet_std::void_t, HttpResponseInfo> VoidCallback;

namespace Ugc {
class RefreshEntitlementRequest : public HttpRequest<VoidCallback>
{
public:
    RefreshEntitlementRequest(const InternalUser& arUser, const GlobalInfo& arInfo, ArrayView<const char*> aProducts, const VoidCallback& arCallback);

    virtual UniquePtr<BaseCallback> ApplyResponse(HttpResponse&& aResponse);
};
}
}

// src: PC_PDB_2019 0x14263fab0
bnet::Ugc::RefreshEntitlementRequest::RefreshEntitlementRequest(const InternalUser& arUser, const GlobalInfo& arInfo,
    ArrayView<const char*> aProducts, const VoidCallback& arCallback)
    : HttpRequest<VoidCallback>(BNetServer::Ugc, arInfo, "/ugc-content/refresh-entitlement", HttpMethod::Put, arCallback, false)
{
    AddBNETKey();
    AddFingerprint();
    AddUserToken(arUser);
    AddJSONContentType();

    m_jsonBuilder.ObjectBegin();
    m_jsonBuilder.ArrayBegin("products");
    for (const char* pproduct : aProducts)
        m_jsonBuilder.AddValue(pproduct);
    m_jsonBuilder.ArrayEnd();
    m_jsonBuilder.ObjectEnd();
}
