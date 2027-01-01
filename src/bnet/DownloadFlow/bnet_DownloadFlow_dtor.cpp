#include "shared/bnet_flows.h"

// src: PC_PDB_2019 0x14261b9e0
bnet::DownloadFlow::~DownloadFlow()
{
    SetTerminationState(static_cast<BNetError>(GetErrorCode()));
    StartDestruction();
    {
        _impl::ScopedMutex<_impl::SharedMutex> lock(m_lastChunkMutex);
        if (m_lastChunkSent)
            m_lastChunkSent->UnsetDownloader();
    }
    m_lastChunkMutex->Release();

    if (m_workMemoryAcquired)
        m_workMemory->Release();
}
