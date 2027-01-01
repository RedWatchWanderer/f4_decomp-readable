#include "shared/bnet_authentication.h"
#include "shared/bnet_http_transport.h"

// src: PC_PDB_2019 0x142654c40
bnet::SessionAnonymousCreateFlow::SessionAnonymousCreateFlow(const GlobalInfo& arInfo, const IHttpConnectionProvider* apProvider,
    IJobCollection& arJobs, const OnOperationCompleted& arOnCompleted, const AccountCallback& arCallback)
    : AuthenticationFlow(arInfo, apProvider, GetCurrentPlatform(), arJobs, arOnCompleted, arCallback)
{
    if (!apProvider->IsSystemActive(BNetServer::Session))
    {
        SetError(static_cast<unsigned __int64>(BNetError::SystemInactive));
        return;
    }

    _detail::Composite::Push(_impl::UniquePtrFactory::StaticCast<Job>(TransportFactory::Create(
        _impl::UniquePtrFactory::Create<BaseHttpRequest>(_impl::Memory::New<SessionAnonymousAccountCreateRequest>(arInfo,
            CallbackBind<SessionCallback, SessionAnonymousCreateFlow>(*this, &SessionAnonymousCreateFlow::OnSessionAuthenticated))),
        OnOperationCompleted())));
}
