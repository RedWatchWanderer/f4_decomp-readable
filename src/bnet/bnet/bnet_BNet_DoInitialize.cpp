#include "shared/bnet_library.h"

extern "C" __declspec(dllimport) void __cdecl _wassert(const wchar_t* apMessage, const wchar_t* apFile, unsigned int auiLine);

namespace bnet {
namespace Assert {
void Initialize(BNetOption::AssertFct apAssertFct);
}

class Configuration
{
public:
    static void Initialize();
};

class TomCryptLibrary
{
public:
    static void Initialize();
};

extern SDKTerminatedCB s_terminatedCallback;    // name guessed
}

// src: PC_PDB_2019 0x1425b0050
bnet::BNet::ErrorCode bnet::BNet::DoInitialize(const Product& arProduct, Language aLanguage, const ServerInfo& arServers,
    const Callback<BNetError, HttpResponseInfo>& arTerminated, const Callback<BNetErrorResult, EmptyStatus>* apInternalError,
    const BNetOption& arOption, const BNetServerOption& arServerOption)
{
    if (s_initialized)
        return ErrorCode::ErrorAlreadyInitialized;
    if (!arOption.IsAnySystemEnabled())
        return ErrorCode::ErrorNoServersActivated;
    s_initialized = true;

    Logger::Initialize(arOption.GetLogFct(), arOption.GetLogMinSeverity());
    Assert::Initialize(arOption.GetAssertFct());
    if (arOption.GetAllocator().IsSet())
    {
        const bool isEqual = _impl::Memory::Initialize(arOption.GetAllocator()) == _impl::Memory::ErrorCode::Success;
        if (!isEqual)
            _wassert(L"isEqual", L"src\\BNet.cpp", 110);
    }

    Configuration::Initialize();
    InitializeCryptLibrary();
    TomCryptLibrary::Initialize();

    s_terminatedCallback.Set(arTerminated);
    g_bnet = _impl::Memory::New<InternalBNet>(
        arProduct, aLanguage, arServers, arOption, arServerOption, SDKInternalErrorCB(apInternalError), &s_terminatedCallback);
    return ErrorCode::Success;
}
