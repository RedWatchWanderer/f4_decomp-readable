#pragma once
// The one object that holds the whole bnet library: network, queues of work, the description of the game
// (src: PC_PDB_2019: types of the members from the constructor and the destructor, methods; the members' names are guessed).
#include "shared/bnet_http_request.h"
#include "shared/bnet_jobs.h"
#include <chrono>

namespace CryptLibrary {
template <unsigned int Bits> class Hasher
{
public:
    Hasher();
    ~Hasher();

private:
    void* unk00[4];
};
}

namespace bnet {
enum class Country;
enum class Language;

class ServerInfo;

class Thread
{
public:
    ~Thread();

private:
    void* unk00[4];
};

class Network
{
public:
    virtual ~Network();

private:
    void CheckSendHeartbeat();

    void* unk00008[0x34da];
    std::chrono::system_clock::time_point m_lastHeartbeat;    // 0x1a6d8, name guessed
    void* unk1a6e0[0x4e];
};

// A text that tells one computer from another.
class Fingerprint
{
public:
    Fingerprint();

private:
    CryptLibrary::Hasher<160> m_hasher;                                                     // 0x0000
    _impl::FixedString<40, true, true, _impl::StdAllocator<wchar_t> > m_text;                // 0x0020
    unsigned char unk0068[0x13c8];
};

class UserProcessorCollection : public Parallel<ta::ThreadSafe, ta::NoErrorPropagation>
{
protected:
    virtual bool DoIsCompleted() const;
};

class JobProcessorCollection : public Parallel<ta::ThreadSafe, ta::NoErrorPropagation>
{
public:
    bool HasOpenJobs();

protected:
    virtual bool DoIsCompleted() const;

private:
    bool unk178;
    bool unk179;
};

class BNetErrorResult;
struct EmptyStatus;
class BNetOption;
class BNetServerOption;

// The game's callback for errors inside the library.
class SDKInternalErrorCB
{
public:
    explicit SDKInternalErrorCB(const Callback<BNetErrorResult, EmptyStatus>* apCallback);

private:
    UniquePtr<Callback<BNetErrorResult, EmptyStatus> > m_callback;
};

// The game's callback for the end of the library.
class SDKTerminatedCB
{
public:
    void Set(const Callback<BNetError, HttpResponseInfo>& arCallback) { m_callback = arCallback.Clone(); }
    void Call();

private:
    UniquePtr<Callback<BNetError, HttpResponseInfo> > m_callback;
};

class InternalBNet
{
public:
    InternalBNet(const Product& arProduct, Language aLanguage, const ServerInfo& arServers, const BNetOption& arOption,
        const BNetServerOption& arServerOption, SDKInternalErrorCB&& aInternalError, SDKTerminatedCB* apTerminated);
    ~InternalBNet();

    const Product& GetProduct() const { return m_product; }
    const char* GetUserBUID() const { return m_userBuid.c_str(); }
    std::chrono::duration<double> GetHeartbeatInterval();
    bool IsSuspended() const { return m_suspended != 0; }
    void SetSuspendTimePoint() { m_suspendTimePoint = std::chrono::system_clock::now(); }

private:
    Network m_network;                                                                       // 0x00000
    UserProcessorCollection m_userProcessors;                                                // 0x1a950
    Thread m_userThread;                                                                     // 0x1aac8
    Product m_product;                                                                       // 0x1aae8
    Language m_language;                                                                     // 0x1b120
    Country m_country;                                                                       // 0x1b124
    _impl::FixedString<4, true, true, _impl::StdAllocator<char> > m_legalDocumentFormat;     // 0x1b128
    _impl::FixedString<65, true, true, _impl::StdAllocator<char> > m_beamKey;                // 0x1b150
    Fingerprint m_fingerprint;                                                               // 0x1b1b8
    unsigned long m_pumpThreadId;                                                            // 0x1c5e8
    unsigned short unk1c5ec;
    JobProcessorCollection m_jobProcessors;                                                  // 0x1c5f0
    _impl::FixedString<40, true, true, _impl::StdAllocator<char> > m_sessionId;              // 0x1c770
    std::chrono::system_clock::time_point m_suspendTimePoint;                                // 0x1c7b8
    std::atomic<int> m_suspended;                                                            // 0x1c7c0
    __int64 unk1c7c8;
    int unk1c7d0;
    _impl::FixedString<40, true, true, _impl::StdAllocator<char> > m_userBuid;               // 0x1c7d8
};

extern InternalBNet* g_bnet;
}   // namespace bnet
