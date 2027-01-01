#pragma once
// Creating a session with the server for a player
// (src: PC_PDB_2019: bases, methods and sizes).
#include "shared/bnet_http_request.h"
#include "shared/bnet_jobs.h"
#include <chrono>

namespace bnet {
enum class Platform;
class AccountResult;
class AccountAuthenticationStatus;
class AccountQuickCreationInfo;

Platform GetCurrentPlatform();

enum class SessionAuthType;

class Session
{
public:
    // The server's key for a session.
    class Token
    {
    private:
        _impl::FixedString<2000, true, true, _impl::StdAllocator<char> > m_sessionId;    // 0x000
        std::chrono::system_clock::time_point m_expirationTime;                          // 0x7f0
        std::chrono::system_clock::time_point m_refreshTime;                             // 0x7f8
    };
};

// The player's account on the platform.
class SessionExternalAccountInfo
{
private:
    _impl::FixedString<64, true, true, _impl::StdAllocator<char> > m_externalUserName;              // 0x00
    _impl::FixedString<32, true, true, _impl::StdAllocator<char> > m_externalPlatform;              // 0x60
    _impl::FixedString<40, true, true, _impl::StdAllocator<char> > m_externalAccountId;             // 0xa0
    _impl::FixedString<40, true, true, _impl::StdAllocator<char> > m_externalSecondaryAccountId;    // 0xe8
};

class SessionAuthResult
{
private:
    Session::Token m_sessionToken;                                                    // 0x000, the names follow the methods
    SessionExternalAccountInfo m_sessionExternalAccountInfo;                          // 0x800
    Optional<SessionAuthType, true> m_sessionType;                                    // 0x930
    _impl::FixedString<40, true, true, _impl::StdAllocator<char> > m_buid;               // 0x938
    _impl::FixedString<40, true, true, _impl::StdAllocator<char> > m_masterAccountId;    // 0x980
    _impl::FixedString<64, true, true, _impl::StdAllocator<char> > m_username;           // 0x9c8
};

typedef Callback<SessionAuthResult, HttpResponseInfo> SessionCallback;    // names of the two types guessed
typedef Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus> AccountCallback;

class AuthenticationFlow : public Sequence<ta::NonThreadSafe, ta::ErrorPropagation>,
                           public _impl::Observable<_impl::AsyncOperation, BNetError>
{
public:
    virtual ~AuthenticationFlow();

    virtual void Cancel();
    virtual float GetProgress() const;

protected:
    AuthenticationFlow(const GlobalInfo& arInfo, const IHttpConnectionProvider* apProvider, Platform aPlatform, IJobCollection& arJobs,
        const OnOperationCompleted& arOnCompleted, const AccountCallback& arCallback);

    virtual void DoPump();
    virtual void DoSetError(unsigned __int64 auiError);

    void OnSessionAuthenticated(unsigned __int64 auiOperationId, SessionAuthResult&& aResult, BNetError aError, const HttpResponseInfo& arStatus);
};

class SessionQuickCreateRequest : public HttpRequest<SessionCallback>
{
public:
    SessionQuickCreateRequest(const GlobalInfo& arInfo, const AccountQuickCreationInfo& arAccount, Platform aPlatform,
        const SessionCallback& arCallback);
    virtual ~SessionQuickCreateRequest();

    virtual UniquePtr<BaseCallback> ApplyResponse(HttpResponse&& aResponse);

private:
    void* unk22668;
};

class SessionAnonymousAccountCreateRequest : public HttpRequest<SessionCallback>
{
public:
    SessionAnonymousAccountCreateRequest(const GlobalInfo& arInfo, const SessionCallback& arCallback);

    virtual UniquePtr<BaseCallback> ApplyResponse(HttpResponse&& aResponse);

private:
    void* unk22668;
};

class SessionQuickCreateFlow : public AuthenticationFlow
{
public:
    SessionQuickCreateFlow(const GlobalInfo& arInfo, const IHttpConnectionProvider* apProvider, const AccountQuickCreationInfo& arAccount,
        Platform aPlatform, IJobCollection& arJobs, const OnOperationCompleted& arOnCompleted, const AccountCallback& arCallback);
};

class SessionAnonymousCreateFlow : public AuthenticationFlow
{
public:
    SessionAnonymousCreateFlow(const GlobalInfo& arInfo, const IHttpConnectionProvider* apProvider, IJobCollection& arJobs,
        const OnOperationCompleted& arOnCompleted, const AccountCallback& arCallback);
};
}   // namespace bnet
