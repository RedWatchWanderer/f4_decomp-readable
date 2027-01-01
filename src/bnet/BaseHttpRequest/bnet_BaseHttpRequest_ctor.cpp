#include "shared/bnet_http_request.h"

// For a server that is given by its host and port.
// src: PC_PDB_2019 0x14267e080
bnet::BaseHttpRequest::BaseHttpRequest(const GlobalInfo& arInfo, const char* apHost, unsigned short ausPort, const char* apEndpoint,
    HttpMethod aMethod, bool abIgnoreSslCertificate)
    : m_host(apHost)
    , m_port(ausPort)
    , m_connectionProvider(nullptr)
    , m_platformInfo(arInfo.GetNetworkPlatformInfo())
    , m_connectionError(static_cast<BNetError>(0))
    , m_method(aMethod)
    , m_endpoint(apEndpoint)
    , m_ignoreSslCertificate(abIgnoreSslCertificate)
    , m_globalInfo(&arInfo)
    , m_shouldFail(false)
    , m_shouldBeDelayed(false)
    , m_releaseDelayTime(0)
{
    CheckForFailureOrDelay();
}

// For one of the library's own servers.
// src: PC_PDB_2019 0x14267e1f0
bnet::BaseHttpRequest::BaseHttpRequest(const GlobalInfo& arInfo, BNetServer aServer, const char* apEndpoint, HttpMethod aMethod,
    const MediaVector& arSupportedMedias, bool abIgnoreSslCertificate)
    : m_server(aServer)
    , m_port(0)
    , m_connectionProvider(&arInfo.GetConnectionProvider())
    , m_platformInfo(arInfo.GetNetworkPlatformInfo())
    , m_connectionError(static_cast<BNetError>(0))
    , m_method(aMethod)
    , m_endpoint(FullEndpointPath(&arInfo.GetConnectionProvider(), aServer, apEndpoint))
    , m_supportedMedias(arSupportedMedias)
    , m_ignoreSslCertificate(abIgnoreSslCertificate)
    , m_globalInfo(&arInfo)
    , m_shouldFail(false)
    , m_shouldBeDelayed(false)
    , m_releaseDelayTime(0)
{
    CheckForFailureOrDelay();
}
