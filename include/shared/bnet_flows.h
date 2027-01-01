#pragma once
// Work of the bnet library that needs several requests one after the other: the upload and the download of a file in pieces
// (src: PC_PDB_2019: bases, methods, types of the members; the members' names are not known).
#include "shared/bnet_file_downloader.h"
#include "shared/bnet_http_request.h"

struct symmetric_CTR    // state of LibTomCrypt's counter mode
{
    void* unk0000[0x237];
};

namespace CryptLibrary {
enum class EEncryptorErrorCode
{
    Success    // name guessed
};

class Encryptor
{
public:
    static EEncryptorErrorCode StartDecrypt(const unsigned char* apKey, unsigned __int64 auiKeySize, const unsigned char* apIV, symmetric_CTR& arState);
};

struct CompressorStream
{
    CompressorStream();
    ~CompressorStream();

    unsigned char unk00[0x40];
};
}

namespace bnet_std {
struct void_t;
}

namespace bnet {
enum class Platform;
class CdpFileInfoResult;
class UgcChunkUploadResult;

// A block for the library's work that the caller provides.
template <size_t Size> class FixedWorkMemory
{
public:
    void Release() { m_acquired = false; }    // name guessed

private:
    unsigned char m_memory[Size];    // names guessed
    bool m_acquired;
};

class IUgcUploader
{
public:
    virtual BNetError UploadNextChunk(const unsigned char* apData, unsigned __int64 auiSize) = 0;
    virtual void OnResultDestruction(const UgcChunkUploadResult* apResult) = 0;

protected:
    ~IUgcUploader() {}
};

// The server's answer to a piece of a file; by way of it the next piece is sent.
class UgcChunkUploadResult
{
public:
    enum Status
    {
        Completed,
        WaitingForNextChunk,
        Cancelled
    };

    UgcChunkUploadResult(Status aStatus, unsigned __int64 auiLastChunkId, unsigned __int64 auiUploadId, IUgcUploader* apUploader,
        _impl::SharedMutex* apUploaderMutex)
        : m_uploader(apUploader)
        , m_status(aStatus)
        , m_lastChunkId(auiLastChunkId)
        , m_uploadId(auiUploadId)
        , m_uploaderMutex(apUploaderMutex)
    {
        m_uploaderMutex->AddRef();
    }

    void DetachUploader() { m_uploader = nullptr; }

private:
    IUgcUploader* m_uploader;                // 0x00
    Status m_status;                         // 0x08
    unsigned __int64 m_lastChunkId;          // 0x10
    unsigned __int64 m_uploadId;             // 0x18
    _impl::SharedMutex* m_uploaderMutex;     // 0x20
};

class ChunkedUploadFlow : public Sequence<ta::ThreadSafe, ta::ErrorPropagation>,
                          public _impl::Observable<_impl::AsyncOperation, BNetError>,
                          public IUgcUploader
{
public:
    virtual ~ChunkedUploadFlow();

    virtual void Cancel();
    virtual float GetProgress() const;
    virtual BNetError UploadNextChunk(const unsigned char* apData, unsigned __int64 auiSize);
    virtual void OnResultDestruction(const UgcChunkUploadResult* apResult);

protected:
    virtual bool DoIsCompleted() const;

private:
    void OnFileCompleted(unsigned __int64 auiOperationId, bnet_std::void_t&& aResult, BNetError aError, const HttpResponseInfo& arStatus);
    void CompleteWithError(BNetError aError, const HttpResponseInfo& arStatus);
    void DetachResult();

    void* unk1a8;
    UserProvider m_user;                                                                  // 0x1b0, the names are guessed
    _impl::FixedString<10, true, true, _impl::StdAllocator<char> > m_contentId;           // 0x1c0
    Optional<Platform, true> m_platform;                                                  // 0x1f0
    _impl::FixedString<96, true, true, _impl::StdAllocator<char> > m_fileName;            // 0x1f8
    unsigned char unk278[8];
    unsigned __int64 m_lastChunkId;                                                       // 0x280
    unsigned __int64 m_uploadId;                                                          // 0x288
    void* unk290[2];
    AsyncOperationProxy m_currentOperation;                                               // 0x2a0
    void* unk2c0[2];
    OnOperationCompleted m_onCompleted;                                                   // 0x2d0
    void* unk2d8[13];
    UniquePtr<Callback<UniquePtr<UgcChunkUploadResult>, HttpResponseInfo> > m_callback;    // 0x340
    UgcChunkUploadResult* m_result;                                                       // 0x350
    _impl::SharedMutex* m_resultMutex;                                                    // 0x358
    bool unk360;
    bool m_completed;                                                                     // 0x361
    BNetError m_finalState;                                                               // 0x368
};

// Where a file lies on the server.
class CdpFileLocation
{
public:
    CdpFileLocation(CdpFileLocation&& aOther);
    ~CdpFileLocation();

private:
    _impl::FixedString<10, true, true, _impl::StdAllocator<char> > m_contentId;    // 0x00, names guessed
    _impl::FixedString<32, true, true, _impl::StdAllocator<char> > m_projectId;    // 0x30
    _impl::FixedString<32, true, true, _impl::StdAllocator<char> > m_branchId;     // 0x70
};

// The key and the start value that decrypt a file.
class CdpKeyResult
{
public:
    typedef _impl::FixedVector<unsigned char, 32, true, _impl::StdAllocator<unsigned char> > Bytes;    // name guessed

    const Bytes& GetKey() const { return m_key; }
    const Bytes& GetIV() const { return m_iv; }

private:
    Bytes m_key;    // 0x00, names follow the methods
    Bytes m_iv;     // 0x40
};

class DownloadFlow : public Sequence<ta::ThreadSafe, ta::ErrorPropagation>,
                     public _impl::Observable<_impl::AsyncOperation, BNetError>,
                     public IDownloader
{
public:
    static const size_t ZLIB_CHUNK_SIZE = 0x100400;    // value from the types of the members

    DownloadFlow(const GlobalInfo& arInfo, FixedWorkMemory<ZLIB_CHUNK_SIZE>* apWorkMemory, const IHttpConnectionProvider* apProvider,
        const User& arUser, CdpFileLocation&& aLocation, Platform aPlatform, unsigned char* apBuffer, unsigned __int64 auiBufferSize,
        unsigned __int64 auiUnk2d8, const OnOperationCompleted& arOnCompleted, const FileChunkCallback& arCallback);
    virtual ~DownloadFlow();

    virtual void Cancel();
    virtual float GetProgress() const;
    virtual BNetError GetNextChunk(unsigned char* apBuffer, unsigned __int64 auiSize);
    virtual void OnChunkDestruction(const FileChunk* apChunk);

protected:
    virtual void DoPump();
    virtual bool DoIsCompleted() const;

private:
    void OnFileInfo(unsigned __int64 auiOperationId, UniquePtr<CdpFileInfoResult>&& aResult, BNetError aError, const HttpResponseInfo& arStatus);
    void CompleteWithError(BNetError aError, const HttpResponseInfo& arStatus);
    BNetError StartDecrypt();

    void* unk1a8;
    FixedWorkMemory<ZLIB_CHUNK_SIZE>* m_workMemory;           // 0x1b0, the names are guessed
    bool m_workMemoryAcquired;                                // 0x1b8
    bool unk1b9;
    const IHttpConnectionProvider* m_connectionProvider;      // 0x1c0
    UserProvider m_user;                                      // 0x1c8
    CdpFileLocation m_location;                               // 0x1d8
    Platform m_platform;                                      // 0x288
    unsigned char* m_buffer;                                  // 0x290
    unsigned __int64 m_bufferSize;                            // 0x298
    unsigned __int64 unk2a0;
    OnOperationCompleted m_onCompleted;                       // 0x2a8
    UniquePtr<FileChunkCallback> m_callback;                  // 0x2b0
    int unk2c0;
    UniquePtr<CdpFileInfoResult> m_fileInfo;                  // 0x2c8
    unsigned __int64 unk2d8;
    UniquePtr<CdpKeyResult> m_key;                            // 0x2e0
    symmetric_CTR m_decryption;                               // 0x2f0
    unsigned __int64 unk14a8;
    UniquePtr<FileChunk> m_cdpChunk;                          // 0x14b0
    CryptLibrary::CompressorStream m_compressorStream;        // 0x14c0
    FileChunk* m_lastChunkSent;                               // 0x1500
    _impl::FixedVector<unsigned char, ZLIB_CHUNK_SIZE, true, _impl::StdAllocator<unsigned char> > m_overflow;    // 0x1508
    unsigned __int64 unk101928;
    _impl::SharedMutex* m_lastChunkMutex;                     // 0x101930
    bool unk101938;
};

namespace VCCS {
namespace Wallet {
class PurchaseResult;
}
}

// Buys content and then reads the player's content again.
class UgcMtxPurchaseFlow : public Sequence<ta::NonThreadSafe, ta::ErrorPropagation>,
                           public _impl::Observable<_impl::AsyncOperation, BNetError>
{
public:
    virtual ~UgcMtxPurchaseFlow();

    virtual void Cancel();
    virtual float GetProgress() const;

protected:
    virtual void DoPump();

private:
    static const size_t PRODUCTS_SIZE = 4;    // value from the types of the members

    typedef _impl::FixedString<32, true, false, _impl::StdAllocator<char> > ProductId;

    OnOperationCompleted m_onCompleted;                                                                    // 0x148, the names are guessed
    UniquePtr<Callback<UniquePtr<VCCS::Wallet::PurchaseResult>, HttpResponseInfo> > m_callback;            // 0x150
    UserProvider m_user;                                                                                   // 0x160
    unsigned __int64 unk170;
    _impl::FixedVector<ProductId, PRODUCTS_SIZE, true, _impl::StdAllocator<ProductId> > m_products;        // 0x178
    _impl::FixedVector<const char*, PRODUCTS_SIZE, true, _impl::StdAllocator<const char*> > m_productTexts;    // 0x298
    bool m_shouldAbort;                                                                                    // 0x2d8
};
}   // namespace bnet
