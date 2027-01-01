#include "shared/bnet_authentication.h"
#include "shared/bnet_http_transport.h"

// src: PC_PDB_2019 0x142655650
bnet::SessionQuickCreateFlow::SessionQuickCreateFlow(const GlobalInfo& arInfo, const IHttpConnectionProvider* apProvider,
    const AccountQuickCreationInfo& arAccount, Platform aPlatform, IJobCollection& arJobs, const OnOperationCompleted& arOnCompleted,
    const AccountCallback& arCallback)
    : AuthenticationFlow(arInfo, apProvider, aPlatform, arJobs, arOnCompleted, arCallback)
{
    if (!apProvider->IsSystemActive(BNetServer::Session))
    {
        SetError(static_cast<unsigned __int64>(BNetError::SystemInactive));
        return;
    }
    if (apProvider->IsSystemActive(BNetServer::Beam) && arInfo.GetProduct().ShouldUseBeamAuth())
    {
        SetError(static_cast<unsigned __int64>(BNetError::CannotUseWithBeamAuth));
        return;
    }

    _detail::Composite::Push(_impl::UniquePtrFactory::StaticCast<Job>(TransportFactory::Create(
        _impl::UniquePtrFactory::Create<BaseHttpRequest>(_impl::Memory::New<SessionQuickCreateRequest>(arInfo, arAccount, GetCurrentPlatform(),
            CallbackBind<SessionCallback, SessionQuickCreateFlow>(*this, &SessionQuickCreateFlow::OnSessionAuthenticated))),
        OnOperationCompleted())));
}
