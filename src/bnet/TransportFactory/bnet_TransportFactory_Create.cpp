#include "shared/bnet_http_transport.h"

namespace bnet {
class Network
{
public:
    const OptionalDuration GetHttpRequestTimeout() const;
};

// The state of the library.
class InternalBNet
{
public:
    Network& GetNetwork() { return m_network; }

private:
    Network m_network;
};

extern InternalBNet* g_bnet;
}

// The limit is the time the network allows for a request.
// src: PC_PDB_2019 0x142647d80
bnet::UniquePtr<bnet::HttpTransport> bnet::TransportFactory::Create(UniquePtr<BaseHttpRequest>&& arRequest, OnOperationCompleted aOnCompleted)
{
    const OptionalDuration timeout = g_bnet->GetNetwork().GetHttpRequestTimeout();
    return Create(std::move(arRequest), aOnCompleted, timeout);
}
