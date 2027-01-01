#pragma once
// How the game starts the bnet library: servers and options
// (src: PC_PDB_2019: layouts, names and signatures).
#include "shared/bnet_internal.h"
#include <bitset>

namespace CryptLibrary {
class Allocator
{
public:
    Allocator(void* (*apAllocate)(size_t), void (*apDeallocate)(void*)) : m_allocate(apAllocate), m_deallocate(apDeallocate) {}

private:
    void* (*m_allocate)(size_t);    // names guessed
    void (*m_deallocate)(void*);
};

struct CompressionConfig
{
    CompressionConfig() : unk0(8) {}

    int unk0;
};

class CryptLibrary
{
public:
    static void Initialize(const Allocator& arAllocator, const CompressionConfig& arConfig, void (*apLogFct)(const char*));
};
}

namespace bnet {
enum class Platform;

// Where the servers are; 20 of them.
class ServerInfo
{
public:
    enum class Protocol;

    struct UrlPort
    {
        ~UrlPort();

        void* url[0x22];                      // 0x000, two texts that never use the heap
        void* rootPath[0x22];                 // 0x110
        unsigned short port;                  // 0x220
        Optional<Protocol, true> protocol;    // 0x224
    };

    ServerInfo(const char* apUrl, unsigned short ausPort);

private:
    UrlPort m_servers[20];
    int m_environment;    // 0x2bc0
};

class BNetOption
{
public:
    typedef void (*LogFct)(LoggerSeverity, LoggerChannel, const char*);
    typedef bool (*AssertFct)(const char*, const char*, const char*, int);

    static const unsigned int DEFAULT_JOB_THREAD_COUNT = 4;    // value from BNet::Initialize

    BNetOption(const Allocator& arAllocator, LogFct apLogFct, unsigned int auiJobThreadCount, bool aIgnoreSslCertificate);

    const Allocator& GetAllocator() const { return m_allocator; }
    LogFct GetLogFct() const { return m_logFct; }
    LoggerSeverity GetLogMinSeverity() const { return m_logMinSeverity; }
    AssertFct GetAssertFct() const { return m_assertFct; }
    BNetOption& SetAssertFct(AssertFct apAssertFct)
    {
        m_assertFct = apAssertFct;
        return *this;
    }
    bool IsAnySystemEnabled() const;

private:
    Allocator m_allocator;                                             // 0x000
    std::bitset<20> m_userActivationSettings;                          // 0x010
    std::bitset<20> m_systemActivationSettings;                        // 0x014
    LogFct m_logFct;                                                   // 0x018
    LoggerSeverity m_logMinSeverity;                                   // 0x020
    AssertFct m_assertFct;                                             // 0x028
    unsigned int m_jobThreadCount;                                     // 0x030
    void* unk038[0x38];
    Optional<std::chrono::milliseconds, true> m_timeout;               // 0x1f8
    void* unk208[0x29];
    Platform m_platform;                                               // 0x350
};

class BNetServerOption
{
};

bool DefaultAssertHandler(const char* apExpression, const char* apMessage, const char* apFile, int aiLine);

// Does nothing when the library ends.
class EmptyTerminationCB : public Callback<BNetError, HttpResponseInfo>
{
public:
    virtual void Call();
    virtual UniquePtr<Callback<BNetError, HttpResponseInfo> > Clone() const;
    virtual UniquePtr<Callback<BNetError, HttpResponseInfo> > MakePtr();
};

class BNet
{
public:
    enum class ErrorCode
    {
        Success,
        ErrorAlreadyInitialized,
        ErrorNoServersActivated
    };

    static ErrorCode Initialize(const Product& arProduct, Language aLanguage, const char* apUrl, unsigned short ausPort);
    static ErrorCode Initialize(const Product& arProduct, Language aLanguage, const ServerInfo& arServers,
        const Callback<BNetError, HttpResponseInfo>& arTerminated, const Callback<BNetErrorResult, EmptyStatus>* apInternalError,
        const BNetOption& arOption)
    {
        return DoInitialize(arProduct, aLanguage, arServers, arTerminated, apInternalError, arOption, BNetServerOption());
    }
    static ErrorCode Initialize(const Product& arProduct, Language aLanguage, const ServerInfo& arServers, const Allocator& arAllocator,
        const Callback<BNetError, HttpResponseInfo>& arTerminated, const Callback<BNetErrorResult, EmptyStatus>* apInternalError,
        BNetOption::LogFct apLogFct, BNetOption::AssertFct apAssertFct, unsigned int auiJobThreadCount, bool aIgnoreSslCertificate)
    {
        BNetOption option(arAllocator, apLogFct, auiJobThreadCount, aIgnoreSslCertificate);
        option.SetAssertFct(apAssertFct);
        return Initialize(arProduct, aLanguage, arServers, arTerminated, apInternalError, option);
    }

private:
    static ErrorCode DoInitialize(const Product& arProduct, Language aLanguage, const ServerInfo& arServers,
        const Callback<BNetError, HttpResponseInfo>& arTerminated, const Callback<BNetErrorResult, EmptyStatus>* apInternalError,
        const BNetOption& arOption, const BNetServerOption& arServerOption);
    static void InitializeCryptLibrary()
    {
        const CryptLibrary::Allocator allocator(&_impl::Memory::Allocate, &_impl::Memory::Deallocate);
        const CryptLibrary::CompressionConfig compression;
        CryptLibrary::CryptLibrary::Initialize(allocator, compression, &BNet::Log);
    }
    static void Log(const char* apText);

    static bool s_initialized;
};
}   // namespace bnet
