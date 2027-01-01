#include "shared/bnet_http_request.h"

// The path of the server in front of the endpoint.
// src: PC_PDB_2019 0x14267f250
bnet::NetString<bnet::BaseHttpRequest::ENDPOINT_SIZE, true, true> bnet::BaseHttpRequest::FullEndpointPath(
    const IHttpConnectionProvider* apProvider, BNetServer aServer, const char* apEndpoint)
{
    if (apProvider)
    {
        NetString<ENDPOINT_SIZE, true, true> path(apProvider->GetServerInfo(aServer).GetRootPath().c_str());
        path += NetString<ENDPOINT_SIZE, true, true>(apEndpoint);
        return path;
    }
    return NetString<ENDPOINT_SIZE, true, true>(apEndpoint);
}
