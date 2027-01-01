#include "shared/bnet_callback.h"
#include "shared/bs_operator_new.h"
#include "shared/bs_platform_requests.h"

namespace bnet {
class AccountResult;
class User;

// What each system says about a login.
class AccountAuthenticationStatus
{
public:
    class System
    {
    public:
        System();
        ~System();

    private:
        static const size_t AUTH_MESSAGE_SIZE = 256;    // value from the type of the members

        enum class Status;

        Status m_systemStatus;                                                                             // 0x000
        BNetError m_error;                                                                                 // 0x008
        int m_httpStatus;                                                                                  // 0x010
        int m_httpCode;                                                                                    // 0x014
        _impl::FixedString<AUTH_MESSAGE_SIZE, true, true, _impl::StdAllocator<char> > m_serverMessage;            // 0x018
        _impl::FixedString<AUTH_MESSAGE_SIZE, true, true, _impl::StdAllocator<char> > m_additionalInformation;    // 0x138
    };

    AccountAuthenticationStatus() {}

private:
    System m_systems[5];    // 0x0
};

class Account
{
public:
    typedef Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus> AuthenticationCallback;    // name guessed

    static AsyncOperationProxy CredentialsAuthenticate(const char* apUsername, const char* apPassword, const AuthenticationCallback& arCallback);
};
}

namespace BSPlatform {
class BSBNetAccountManager
{
public:
    unsigned __int64 LoginAsync(const char* apUsername, const char* apPassword, std::function<void(BNetResult, unsigned __int64)> aCallback);

private:
    bool IsPlatformInitialized() const { return pParent && pParent->IsInitialized(); }
    bool IsValidUsernameCharacters(const char* apUsername) const;
    bool IsValidPasswordCharacters(const char* apPassword) const;
    void OnAuthenticate(unsigned __int64 aOperationId, bnet::UniquePtr<bnet::AccountResult>&& aupResult, bnet::BNetError aeErrorCode,
        const bnet::AccountAuthenticationStatus& arStatus);

    BSBethesdaPlatform* pParent;           // 0x00
    int iEntitlementsProductId;            // 0x08
    bnet::UniquePtr<bnet::User> upUser;    // 0x10
};
}

// Starts a login; aCallback is called when the answer is there, or at once when a character is not allowed.
// Returns the number of the request, or -1.
// src: PC_PDB_2019 0x1425b2ac0
unsigned __int64 BSPlatform::BSBNetAccountManager::LoginAsync(
    const char* apUsername, const char* apPassword, std::function<void(BNetResult, unsigned __int64)> aCallback)
{
    typedef BSAsyncRequest<std::function<void(BNetResult, unsigned __int64)> > Request;
    typedef bnet::CallbackBind<bnet::Account::AuthenticationCallback, BSBNetAccountManager> Callback;

    unsigned __int64 uirequestId = static_cast<unsigned __int64>(-1);
    upUser.reset();
    if (IsPlatformInitialized())
    {
        if (IsValidUsernameCharacters(apUsername) && IsValidPasswordCharacters(apPassword))
        {
            bnet::AsyncOperationProxy asyncProxy =
                bnet::Account::CredentialsAuthenticate(apUsername, apPassword, Callback(*this, &BSBNetAccountManager::OnAuthenticate));
            uirequestId = asyncProxy.GetOperationId();
            if (uirequestId != static_cast<unsigned __int64>(-1))
            {
                pParent->AddRequest(uirequestId, new Request(std::move(asyncProxy), std::move(aCallback)));
                BSBNetLogger::SubmitRequestForLogging(uirequestId, "bnet::Account::CredentialsAuthenticate");
            }
        }
        else if (aCallback)
        {
            aCallback(BNET_INVALID_CREDENTIALS, uirequestId);
        }
    }
    return uirequestId;
}
