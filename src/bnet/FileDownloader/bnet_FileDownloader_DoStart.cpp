#include "shared/bnet_file_downloader.h"
#include <winhttp.h>

namespace bnet {
class BdkNetworkLogT;

class WindowsToSDKError
{
public:
    static BNetError GetLastError();
};

// Downloads with the functions of winhttp.
class FileDownloader : public BaseFileDownloader
{
public:
    virtual void Cancel();

protected:
    virtual void DoStart();
    virtual void DoPump();
    virtual void DoAbort();
    virtual bool DoIsCompleted() const;
    virtual BNetError DoGetNextChunk();
    virtual Status GetStatus();

private:
    static void CALLBACK StatusCallback(
        HINTERNET apHandle, DWORD_PTR auiContext, DWORD auiStatus, LPVOID apInformation, DWORD auiInformationLength);

    void AbortRequest();

    std::atomic<int> m_status;                       // 0x3c0, the names are guessed
    HttpConnection m_connection;                     // 0x3c8
    HINTERNET m_request;                             // 0x3e0
    void* unk3e8;
    bool m_started;                                  // 0x3f0
    std::atomic<int> m_receiving;                    // 0x3f4
    std::atomic<int> m_requestSent;                  // 0x3f8
    std::atomic<int> m_completed;                    // 0x3fc
    ConnectionInfo::PlatformInfo m_platformInfo;     // 0x400
};
}

// src: PC_PDB_2019 0x14261fce0
void bnet::FileDownloader::DoStart()
{
    Job::DoStart();
    m_started = true;
    if (m_status == 2)
        return;
    if (GetBytesToRead() == 0)
    {
        m_completed = 1;
        return;
    }

    ConnectionInfo::Server server;
    int port = ConnectionInfo::HTTP_DEFAULT_PORT;
    const _impl::FixedString<256, true, true, _impl::StdAllocator<char> > url(GetUrl());
    if (_impl::StringUtil::Compare(url.c_str(), ConnectionInfo::HTTPS_PREFIX, ConnectionInfo::HTTPS_PREFIX_SIZE) == 0)
        port = ConnectionInfo::HTTPS_DEFAULT_PORT;
    ConnectionInfo::SetServer(url.c_str(), static_cast<unsigned short>(port), "", server);

    const BNetError connectError = m_connection.Connect(server, m_platformInfo);
    if (connectError != BNetError::Success)
    {
        SetError(static_cast<unsigned __int64>(connectError));
        return;
    }

    // The path starts behind "https://" or "http://", the server's name and the slash.
    size_t pathStart = server.GetUrl().length() + 1;
    pathStart += server.IsSecure() ? 8 : 7;
    DWORD flags = 0;
    if (m_connection.IsSecure())
        flags = WINHTTP_FLAG_SECURE;
    if (Logger::HasLogFct() && Logger::s_minSeverity <= LoggerSeverity::Debug && Logger::s_maxDetail >= Logger::Detail::High)
        Logger::Log<BdkNetworkLogT>(LoggerSeverity::Debug, L"Start downloading file: %ls", GetUrl());

    m_request = WinHttpOpenRequest(
        m_connection.GetConnection(), L"GET", GetUrl() + pathStart, nullptr, WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES, flags);
    if (!m_request)
    {
        SetError(static_cast<unsigned __int64>(WindowsToSDKError::GetLastError()));
        return;
    }
    if (WinHttpSetStatusCallback(m_request, &FileDownloader::StatusCallback, WINHTTP_CALLBACK_FLAG_ALL_NOTIFICATIONS, 0) ==
        WINHTTP_INVALID_STATUS_CALLBACK)
    {
        SetError(static_cast<unsigned __int64>(WindowsToSDKError::GetLastError()));
        AbortRequest();
        return;
    }
    if (!WinHttpSetTimeouts(m_request, -1, -1, -1, -1))
    {
        SetError(static_cast<unsigned __int64>(WindowsToSDKError::GetLastError()));
        return;
    }

    if (IsSslCertificateIgnored())
    {
        DWORD ignored = SECURITY_FLAG_IGNORE_UNKNOWN_CA | SECURITY_FLAG_IGNORE_CERT_DATE_INVALID | SECURITY_FLAG_IGNORE_CERT_CN_INVALID |
            SECURITY_FLAG_IGNORE_CERT_WRONG_USAGE;
        WinHttpSetOption(m_request, WINHTTP_OPTION_SECURITY_FLAGS, &ignored, sizeof(ignored));
    }
    DWORD protocols = WINHTTP_FLAG_SECURE_PROTOCOL_TLS1 | 0xa00;    // and TLS 1.1 and 1.2
    WinHttpSetOption(m_request, WINHTTP_OPTION_SECURE_PROTOCOLS, &protocols, sizeof(protocols));

    if (!WinHttpSendRequest(m_request, WINHTTP_NO_ADDITIONAL_HEADERS, 0, WINHTTP_NO_REQUEST_DATA, 0, 0, reinterpret_cast<DWORD_PTR>(this)))
    {
        SetError(static_cast<unsigned __int64>(WindowsToSDKError::GetLastError()));
        return;
    }
    if (m_request)
        m_requestSent = 1;
}
