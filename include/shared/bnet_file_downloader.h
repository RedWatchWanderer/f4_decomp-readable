#pragma once
// The download of a file in pieces
// (src: PC_PDB_2019: bases, methods and FileChunk's members; the members of the downloader have no names there).
#include "shared/bnet_callback.h"
#include "shared/bnet_http_request.h"
#include "shared/bnet_jobs.h"

namespace bnet {
class FileChunk;

class IDownloader
{
public:
    virtual BNetError GetNextChunk(unsigned char* apBuffer, unsigned __int64 auiSize) = 0;
    virtual void OnChunkDestruction(const FileChunk* apChunk) = 0;

protected:
    ~IDownloader() {}
};

// A piece of a file that was downloaded; by way of it the next piece is asked for.
class FileChunk
{
public:
    void UnsetDownloader() { m_fileDownloader = nullptr; }

private:
    IDownloader* m_fileDownloader;                 // 0x00
    _impl::SharedMutex* m_fileDownloaderMutex;     // 0x08
    unsigned char* m_buffer;                       // 0x10
    unsigned __int64 m_bytesRead;                  // 0x18
    unsigned __int64 m_bytesToRead;                // 0x20
    bool m_chunkRequested;                         // 0x28
};

typedef Callback<UniquePtr<FileChunk>, HttpResponseInfo> FileChunkCallback;

class BaseFileDownloader : public Parallel<ta::NonThreadSafe, ta::ErrorPropagation>,
                           public _impl::Observable<_impl::AsyncOperation, BNetError>,
                           public IDownloader
{
public:
    BaseFileDownloader(const char* apUrl, unsigned char* apBuffer, unsigned __int64 auiChunkSize, unsigned __int64 auiBytesToRead,
        const FileChunkCallback& arCallback, const OnOperationCompleted& arOnCompleted);
    virtual ~BaseFileDownloader();

    virtual void Cancel();
    virtual float GetProgress() const;
    virtual BNetError GetNextChunk(unsigned char* apBuffer, unsigned __int64 auiSize);
    virtual void OnChunkDestruction(const FileChunk* apChunk);

protected:
    enum Status {};

    virtual BNetError DoGetNextChunk() = 0;
    virtual Status GetStatus() = 0;    // 0: the next piece may be asked for

    const wchar_t* GetUrl() const { return m_url.c_str(); }
    unsigned __int64 GetBytesToRead() const { return m_bytesToRead; }
    bool IsSslCertificateIgnored() const
    {
        GlobalInfo info;
        return info.IsSslCertificateIgnored();
    }
    void UnsetFromChunk();

private:
    static const size_t URL_SIZE = 256;    // value from the type of the member

    FileChunk* m_chunk;                     // 0x150, the names from here on are guessed
    _impl::SharedMutex* m_mutex;            // 0x158
    std::atomic<int> m_ended;               // 0x160, set when the callback was called
    NetString<URL_SIZE, true, true> m_url;    // 0x168
    unsigned char* m_buffer;                // 0x388
    unsigned __int64 m_chunkSize;           // 0x390
    unsigned __int64 m_totalSize;           // 0x398
    unsigned __int64 m_bytesToRead;         // 0x3a0
    UniquePtr<FileChunkCallback> m_callback;    // 0x3a8
    OnOperationCompleted m_onCompleted;     // 0x3b8
};
}   // namespace bnet
