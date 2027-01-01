#include "shared/bnet_internal.h"

namespace bnet_std {
struct void_t
{
};
}

namespace bnet {
namespace EventLogInternal {
enum HeartbeatType : unsigned __int64
{
    Active = 1,    // names guessed
    Suspended = 2
};
}

namespace EventLog {
AsyncOperationProxy LogHeartbeat(
    EventLogInternal::HeartbeatType aType, const char* apBuid, const Callback<bnet_std::void_t, HttpResponseInfo>& arCallback);
}
}

// Tells the server from time to time that the game still runs.
// src: PC_PDB_2019 0x1425f38a0
void bnet::Network::CheckSendHeartbeat()
{
    const std::chrono::system_clock::time_point now = std::chrono::system_clock::now();
    if (g_bnet->GetProduct().IsAutomaticMetricsLoggingEnabled() && g_bnet->GetProduct().HasEventLoggingSecretKey())
    {
        if (now > m_lastHeartbeat + g_bnet->GetHeartbeatInterval())
        {
            EventLog::LogHeartbeat(g_bnet->IsSuspended() ? EventLogInternal::Suspended : EventLogInternal::Active, g_bnet->GetUserBUID(),
                MakeCallback<Callback<bnet_std::void_t, HttpResponseInfo> >(
                    [](unsigned __int64, bnet_std::void_t&&, BNetError, const HttpResponseInfo&) {}));
            m_lastHeartbeat = now;
        }
    }
    g_bnet->SetSuspendTimePoint();
}
