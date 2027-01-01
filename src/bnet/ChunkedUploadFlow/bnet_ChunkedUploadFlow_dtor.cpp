#include "shared/bnet_flows.h"

// src: PC_PDB_2019 0x142616c70
bnet::ChunkedUploadFlow::~ChunkedUploadFlow()
{
    SetTerminationState(m_finalState);
    StartDestruction();
    DetachResult();
    m_resultMutex->Release();
}

// Takes the upload away from the answer that was handed out last.
// src: PC_PDB_2019 0x142617520
void bnet::ChunkedUploadFlow::DetachResult()
{
    _impl::ScopedMutex<_impl::SharedMutex> lock(m_resultMutex);
    if (m_result)
    {
        m_result->DetachUploader();
        m_result = nullptr;
    }
}

// src: PC_PDB_2019 0x142618280
void bnet::ChunkedUploadFlow::OnFileCompleted(unsigned __int64, bnet_std::void_t&&, BNetError aError, const HttpResponseInfo& arStatus)
{
    if (aError != BNetError::Success)
    {
        CompleteWithError(aError, arStatus);
    }
    else
    {
        UniquePtr<Callback<UniquePtr<UgcChunkUploadResult>, HttpResponseInfo> > callback = m_callback->Clone();
        callback->SetStatus(arStatus);

        DetachResult();
        m_result = _impl::Memory::New<UgcChunkUploadResult>(
            UgcChunkUploadResult::Completed, m_lastChunkId, m_uploadId, this, m_resultMutex);
        callback->SetData(_impl::UniquePtrFactory::Create<UgcChunkUploadResult>(m_result));
        m_onCompleted.Complete(_impl::UniquePtrFactory::StaticCast<BaseCallback>(std::move(callback)));
    }
    m_completed = true;
}
