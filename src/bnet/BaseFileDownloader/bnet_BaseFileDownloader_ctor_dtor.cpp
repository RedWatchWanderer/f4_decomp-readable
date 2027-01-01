#include "shared/bnet_file_downloader.h"

// src: PC_PDB_2019 0x14269e430
bnet::BaseFileDownloader::BaseFileDownloader(const char* apUrl, unsigned char* apBuffer, unsigned __int64 auiChunkSize,
    unsigned __int64 auiBytesToRead, const FileChunkCallback& arCallback, const OnOperationCompleted& arOnCompleted)
    : m_chunk(nullptr)
    , m_mutex(_impl::SharedMutex::Create())
    , m_url(apUrl)
    , m_buffer(apBuffer)
    , m_chunkSize(auiChunkSize)
    , m_totalSize(auiBytesToRead)
    , m_bytesToRead(auiBytesToRead)
    , m_callback(arCallback.Clone())
    , m_onCompleted(arOnCompleted)
{
    m_callback->SetOperationId(GetOperationId());
}

// src: PC_PDB_2019 0x14269e660
bnet::BaseFileDownloader::~BaseFileDownloader()
{
    UnsetFromChunk();
    m_mutex->Release();
}

// Takes the downloader away from the piece that was handed out last.
// src: PC_PDB_2019 0x14269ec30
void bnet::BaseFileDownloader::UnsetFromChunk()
{
    _impl::ScopedMutex<_impl::SharedMutex> lock(m_mutex);
    if (m_chunk)
        m_chunk->UnsetDownloader();
}
