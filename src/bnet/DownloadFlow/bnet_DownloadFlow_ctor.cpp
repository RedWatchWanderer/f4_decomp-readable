#include "shared/bnet_flows.h"
#include "shared/bnet_http_transport.h"

namespace bnet {
// Asks the server for the pieces a file is made of.
class CdpFileInfoRequest : public HttpRequest<Callback<UniquePtr<CdpFileInfoResult>, HttpResponseInfo> >
{
public:
    typedef Callback<UniquePtr<CdpFileInfoResult>, HttpResponseInfo> CallbackType;

    CdpFileInfoRequest(const GlobalInfo& arInfo, const User& arUser, const CdpFileLocation& arLocation, Platform aPlatform,
        const CallbackType& arCallback);

    virtual UniquePtr<BaseCallback> ApplyResponse(HttpResponse&& aResponse);
};
}

// src: PC_PDB_2019 0x14261b160
bnet::DownloadFlow::DownloadFlow(const GlobalInfo& arInfo, FixedWorkMemory<ZLIB_CHUNK_SIZE>* apWorkMemory,
    const IHttpConnectionProvider* apProvider, const User& arUser, CdpFileLocation&& aLocation, Platform aPlatform, unsigned char* apBuffer,
    unsigned __int64 auiBufferSize, unsigned __int64 auiUnk2d8, const OnOperationCompleted& arOnCompleted, const FileChunkCallback& arCallback)
    : m_workMemory(apWorkMemory)
    , m_workMemoryAcquired(false)
    , unk1b9(false)
    , m_connectionProvider(apProvider)
    , m_user(arUser)
    , m_location(std::move(aLocation))
    , m_platform(aPlatform)
    , m_buffer(apBuffer)
    , m_bufferSize(auiBufferSize)
    , unk2a0(0)
    , m_onCompleted(arOnCompleted)
    , m_callback(arCallback.Clone())
    , unk2c0(0)
    , unk2d8(auiUnk2d8)
    , unk14a8(0)
    , m_lastChunkSent(nullptr)
    , unk101928(0)
    , m_lastChunkMutex(_impl::SharedMutex::Create())
    , unk101938(false)
{
    m_callback->SetOperationId(GetOperationId());

    if (auiBufferSize == 0)
    {
        CompleteWithError(static_cast<BNetError>(0x17000000000006), HttpResponseInfo());
        return;
    }

    _detail::Composite::Push(_impl::UniquePtrFactory::StaticCast<Job>(TransportFactory::Create(
        _impl::UniquePtrFactory::Create<BaseHttpRequest>(_impl::Memory::New<CdpFileInfoRequest>(arInfo, arUser, m_location, aPlatform,
            CallbackBind<CdpFileInfoRequest::CallbackType, DownloadFlow>(*this, &DownloadFlow::OnFileInfo))),
        OnOperationCompleted())));
}
