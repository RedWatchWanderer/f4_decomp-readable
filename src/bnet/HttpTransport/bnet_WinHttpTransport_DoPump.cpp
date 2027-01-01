#include "shared/bnet_http_response.h"
#include "shared/bnet_http_transport.h"
#include <windows.h>

namespace bnet {
class WindowsToSDKError
{
public:
    static BNetError GetError(unsigned long auiError);
};
}

// src: PC_PDB_2019 0x1426b6ce0
bnet::HttpTransport::~HttpTransport()
{
    ReleaseDataMapHeap();
}

// Gives the block back, if this transport has it.
// src: PC_PDB_2019 0x1426b8390
void bnet::HttpTransport::ReleaseDataMapHeap()
{
    if (m_dataMapHeapAcquired)
    {
        GetDataMapHeap()->Release();
        m_dataMapHeapAcquired = false;
    }
}

// Gets the block, if this transport does not have it yet.
// src: PC_PDB_2019 0x1426b7200
bool bnet::HttpTransport::CheckAcquireDataMapHeap()
{
    if (!m_dataMapHeapAcquired)
    {
        m_dataMapHeapAcquired = GetDataMapHeap()->Acquire();
        if (m_dataMapHeapAcquired)
            GetDataMapHeap()->Reset();
    }
    return m_dataMapHeapAcquired;
}

// Hands the server's answer, or the error, to the request.
// src: PC_PDB_2019 0x1426b7590
void bnet::WinHttpTransport::DoPump()
{
    if (m_aborted != 0 || !IsReady())
        return;
    if (!CheckAcquireDataMapHeap())
        return;

    if (m_requestError != 0)
        SetError(static_cast<unsigned __int64>(WindowsToSDKError::GetError(m_requestError)));

    _impl::FixedVector<char, HEADERS_SIZE, true, _impl::StdAllocator<char> > headers;    // as UTF-8
    headers.push_back('\0');
    if (m_headers.size() != 0)
    {
        const wchar_t* text = reinterpret_cast<const wchar_t*>(m_headers.data());
        if (text && *text)
        {
            const int size = WideCharToMultiByte(CP_UTF8, 0, text, -1, nullptr, 0, nullptr, nullptr);
            if (size > 0)
            {
                headers.resize(size);
                if (headers.data() && WideCharToMultiByte(CP_UTF8, 0, text, -1, headers.data(), size, nullptr, nullptr) == 0)
                    SetRequestErrorCode(GetLastError());
            }
        }
    }

    HttpResponse response(headers.data(), m_body.data(), m_body.size(), CustomArrayAllocator<ElementNode>(GetDataMapHeap()));
    LogResponse<BODY_SIZE>(response, headers.data(), m_body);

    if (GetErrorCode() == 0)
        OnCompleted(GetRequest()->ApplyResponse(std::move(response)));
    else
        OnCompleted(GetRequest()->SetError(static_cast<BNetError>(GetErrorCode())));

    ReleaseDataMapHeap();
    m_completed = true;
    m_sending = 0;
}
