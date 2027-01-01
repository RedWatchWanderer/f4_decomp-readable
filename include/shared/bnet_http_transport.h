#pragma once
// The jobs that carry out a request over HTTP
// (src: PC_PDB_2019: names of the methods and types of the members; the members' own names are not known).
#include "shared/bnet_jobs.h"
#include <chrono>
#include <intrin.h>

namespace bnet {
class BaseHttpRequest;
class HttpResponse;

typedef Optional<std::chrono::milliseconds, true> OptionalDuration;

// A large block that one request at a time may use.
class AcquirableFreeLessHeap : public IHeap
{
public:
    virtual void* Allocate(size_t auiSize);
    virtual void Deallocate(void* apMemory);

    bool Acquire() { return _InterlockedExchange(&m_acquired, 1) == 0; }
    void Release() { _InterlockedExchange(&m_acquired, 0); }
    void Reset() { m_current = m_begin; }

private:
    void* unk08;
    unsigned char* m_begin;      // 0x10, names guessed
    void* unk18;
    unsigned char* m_current;    // 0x20
    long m_acquired;             // 0x28
};

class HttpTransport : public Job, public _impl::Observable<_impl::AsyncOperation, BNetError>
{
public:
    virtual ~HttpTransport();

    virtual void Cancel();
    virtual float GetProgress() const;

protected:
    virtual void DoStart();
    virtual bool DoIsCompleted() const = 0;

    bool IsReady();
    BaseHttpRequest* GetRequest() { return m_request.get(); }
    bool CheckAcquireDataMapHeap();
    void ReleaseDataMapHeap();
    void LogResponse(const HttpResponse& arResponse, const char* apHeaders, ArrayView<unsigned char> aBody);
    template <size_t Capacity, size_t Size>
    void LogResponse(
        const HttpResponse& arResponse, const char* apHeaders, const _impl::FixedVector<unsigned char, Size, true, _impl::StdAllocator<unsigned char> >& arBody)
    {
        LogResponse(arResponse, apHeaders, ArrayView<unsigned char>(arBody.data(), arBody.size()));
    }
    void OnCompleted(UniquePtr<BaseCallback>&& aCallback);
    static AcquirableFreeLessHeap* GetDataMapHeap();

private:
    Optional<unsigned long, true> m_retryCount;    // 0x40, name guessed
    UniquePtr<BaseHttpRequest> m_request;          // 0x48, name guessed
    OnOperationCompleted m_onCompleted;            // 0x58, name guessed
    bool m_dataMapHeapAcquired;                    // 0x60, name guessed
    OptionalDuration m_timeout;                    // 0x68, name guessed
};

// HTTP by way of the WinHTTP library of Windows.
class WinHttpTransport : public HttpTransport
{
public:
    virtual ~WinHttpTransport();

    virtual float GetProgress() const;

protected:
    virtual void DoStart();
    virtual void DoPump();
    virtual void DoAbort();
    virtual bool DoIsCompleted() const;

private:
    void AbortRequest();

    static const size_t HEADERS_SIZE = 4000;    // value from the type of the member
    static const size_t BODY_SIZE = 8096;       // value from the type of the member

    void SetRequestErrorCode(unsigned long auiError)
    {
        if (m_requestError == 0 && auiError != 0)
        {
            m_requestError = auiError;
            AbortRequest();
        }
    }

    void* unk078;
    int unk080;
    bool m_completed;                  // 0x84, the names are guessed
    std::atomic<int> m_sending;        // 0x88
    std::atomic<int> m_aborted;        // 0x8c
    unsigned long m_requestError;      // 0x90, an error code of Windows
    _impl::FixedVector<unsigned char, HEADERS_SIZE, true, _impl::StdAllocator<unsigned char> > m_headers;    // 0x98, name guessed
    _impl::FixedVector<unsigned char, BODY_SIZE, true, _impl::StdAllocator<unsigned char> > m_body;          // 0x1058, name guessed
};

class TransportFactory
{
public:
    static UniquePtr<HttpTransport> Create(UniquePtr<BaseHttpRequest>&& arRequest, OnOperationCompleted aOnCompleted);
    static UniquePtr<HttpTransport> Create(UniquePtr<BaseHttpRequest>&& arRequest, OnOperationCompleted aOnCompleted, const OptionalDuration& arTimeout);
};
}   // namespace bnet
