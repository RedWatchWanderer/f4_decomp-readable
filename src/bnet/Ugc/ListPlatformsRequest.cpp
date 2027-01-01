// Functions of bnet/Ugc/ListPlatformsRequest in the original source (src: PDB 1.10.155).

#include "shared/bnet_http_request.h"

namespace bnet
{
enum Platform;

namespace Ugc
{
typedef Callback<UniquePtr<_impl::FixedVector<Platform, 10, true, _impl::StdAllocator<Platform> > >, HttpResponseInfo> ListPlatformsCallback;

class ListPlatformsRequest : public HttpRequest<ListPlatformsCallback>
{
public:
    ListPlatformsRequest(const GlobalInfo& arInfo, const ListPlatformsCallback& arCallback);
    virtual ~ListPlatformsRequest();

    virtual UniquePtr<BaseCallback> ApplyResponse(HttpResponse&& aResponse);
};
}
}

// @f4 0x142633a70
bnet::Ugc::ListPlatformsRequest::ListPlatformsRequest(const GlobalInfo& arInfo, const ListPlatformsCallback& arCallback)
    : HttpRequest<ListPlatformsCallback>(BNetServer::Ugc, arInfo, "/ugc-static/list/platforms", HttpMethod::Get, arCallback, false)
{
    AddBNETKey();
    AddFingerprint();
}

// @f4 0x142633c10 (the deleting destructor: 0x142633e80)
bnet::Ugc::ListPlatformsRequest::~ListPlatformsRequest()
{
}
