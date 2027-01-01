#pragma once
// The requests the bnet library sends over HTTP
// (src: PC_PDB_2019: methods, the virtual functions in the order of the tables, types of the members; the members' names are
// not known).
#include "shared/bnet_callback.h"
#include <memory>

namespace bnet {
class HttpResponse;
class HttpConnection;
class InternalUser;

class User
{
public:
    User(const User& arOther);
    ~User();

private:
    std::shared_ptr<InternalUser> m_userData;
};

// Remembers a user without keeping the user's data alive.
class UserProvider
{
public:
    explicit UserProvider(const User& arUser);

private:
    std::weak_ptr<InternalUser> m_user;    // name guessed
};

enum class BNetServer
{
    Main,
    Beam,
    Session,
    Presence,
    Entitlements,
    Cdp,
    Ugc,
    Notification_REST,
    Notification,
    Friends,
    VCCS,
    OAuth,
    TitleStorage,
    Services,
    EventLogging,
    CMS,
    ProfanityFilter,
    CloudSave,
    Gsp,
    CDS,
    Count,
    WebPurify = 16,
};

enum class HttpMethod
{
    Get,
    Post,
    Put,
    Delete,
    Count,
};

class ConnectionInfo
{
public:
    struct PlatformInfo    // nothing on this platform
    {
    };

    struct Server
    {
        Server();

        const NetString<128, true, true>& GetUrl() const { return m_url; }
        const NetString<128, true, true>& GetRootPath() const { return m_rootPath; }
        bool IsSecure() const { return m_secure; }

        NetString<128, true, true> m_url;         // 0x000, names guessed
        NetString<128, true, true> m_rootPath;    // 0x120
        unsigned short m_port;                    // 0x240
        bool m_secure;                            // 0x242
        int m_protocol;                           // 0x244
        _impl::FixedString<2048, true, true, _impl::StdAllocator<char> > unk248;
    };

    static void SetServer(const char* apUrl, unsigned short ausPort, const char* apRootPath, Server& arServer);

    static const char* HTTPS_PREFIX;
    static const int HTTPS_PREFIX_SIZE;
    static const int HTTP_DEFAULT_PORT = 80;
    static const int HTTPS_DEFAULT_PORT = 443;
};

class IHttpConnectionProvider
{
public:
    virtual bool IsSystemActive(BNetServer aServer) const = 0;
    virtual const HttpConnection& GetConnection(unsigned long aThreadId, BNetServer aServer) const = 0;
    virtual const ConnectionInfo::Server& GetServerInfo(BNetServer aServer) const = 0;
    virtual const ConnectionInfo::PlatformInfo& GetPlatformInfo() const = 0;
    virtual BNetError OnConnectionFailure(unsigned long aThreadId, BNetServer aServer) const = 0;
    virtual ~IHttpConnectionProvider();
};

// The game that uses the library (src: PC_PDB_2019: members).
class Product
{
public:
    enum class BILoggingPlatform : int;

    const char* GetName() const { return m_name; }
    const char* GetVersion() const { return m_version; }
    bool ShouldUseBeamAuth() const { return m_shouldUseBeamAuth; }    // name guessed from the original's SetShouldUseBeamAuth
    bool HasEventLoggingSecretKey() const { return m_loggingSecretKey.length() != 0; }
    bool IsAutomaticMetricsLoggingEnabled() const { return m_automatedMetricsLogging; }

private:
    static const size_t NAME_SIZE = 128;      // value from the distance of the members
    static const size_t VERSION_SIZE = 32;    // value from SetVersion

    typedef _impl::FixedString<256, false, true, _impl::StdAllocator<char> > Key;    // name guessed

    char m_name[NAME_SIZE];                                                                     // 0x000
    char m_version[VERSION_SIZE];                                                               // 0x080
    Key m_beamKey;                                                                              // 0x0a0
    _impl::FixedString<33, false, true, _impl::StdAllocator<char> > m_webPurifyKey;             // 0x1b0
    Key m_oauthClientId;                                                                        // 0x1e8
    _impl::FixedString<37, false, true, _impl::StdAllocator<char> > m_applicationId;            // 0x2f8
    Key m_notificationsProductId;                                                               // 0x330
    _impl::FixedString<33, false, true, _impl::StdAllocator<char> > m_gspApiKey;                // 0x440
    Key m_bnetKey;                                                                              // 0x478
    bool m_shouldUseBeamAuth;                                                                   // 0x588
    unsigned __int64 m_loggingProductId;                                                        // 0x590
    _impl::FixedString<129, false, true, _impl::StdAllocator<char> > m_loggingSecretKey;        // 0x598
    BILoggingPlatform m_BILoggingPlatform;                                                      // 0x630
    bool m_automatedMetricsLogging;                                                             // 0x634
};

class GlobalInfo
{
public:
    const Product& GetProduct() const;
    bool IsSslCertificateIgnored() const;
    const IHttpConnectionProvider& GetConnectionProvider() const;
    const ConnectionInfo::PlatformInfo& GetNetworkPlatformInfo() const;
};

class HttpConnection
{
public:
    HttpConnection();
    ~HttpConnection();

    BNetError Connect(const ConnectionInfo::Server& arServer, const ConnectionInfo::PlatformInfo& arPlatformInfo);
    void* GetConnection() const { return m_connection; }
    bool IsSecure() const { return m_secure; }

private:
    void* m_session;       // 0x00, names guessed
    void* m_connection;    // 0x08
    bool m_secure;         // 0x10
};

// The values of the header "Accept".
class MediaTypes
{
public:
    static const wchar_t APPLICATION_JSON[];
};

template <class Key, class Value> class HttpHeader
{
public:
    const Key& GetKey() const { return m_key; }
    const Value& GetValue() const { return m_value; }

private:
    Key m_key;
    Value m_value;
};

class BaseHttpRequest
{
public:
    typedef _impl::FixedVector<const wchar_t*, 3, true, _impl::StdAllocator<const wchar_t*> > MediaVector;

    BaseHttpRequest(const GlobalInfo& arInfo, BNetServer aServer, const char* apEndpoint, HttpMethod aMethod, bool abIgnoreSslCertificate);
    BaseHttpRequest(const GlobalInfo& arInfo, BNetServer aServer, const char* apEndpoint, HttpMethod aMethod, const MediaVector& arSupportedMedias,
        bool abIgnoreSslCertificate);
    BaseHttpRequest(const GlobalInfo& arInfo, const char* apHost, unsigned short ausPort, const char* apEndpoint, HttpMethod aMethod,
        bool abIgnoreSslCertificate);
    virtual ~BaseHttpRequest();

    virtual BNetError GetSetupError() const;
    virtual void LateSetup();
    virtual UniquePtr<BaseCallback> ApplyResponse(HttpResponse&& aResponse) = 0;
    virtual UniquePtr<BaseCallback> SetError(BNetError aError) = 0;
    virtual const char* GetAdditionalInfo(int aiStatus, int aiCode) const;
    virtual void SetAdditionalInfo(const char* apInfo) = 0;
    virtual unsigned __int64 GetOperationId() const;
    virtual void SetOperationId(unsigned __int64 auiOperationId) = 0;
    virtual const unsigned char* GetBody() const = 0;
    virtual size_t GetBodySize() const = 0;
    virtual const wchar_t* GetEndpoint() const;

    void AddSupportedMedia(const wchar_t* apMedia) { m_supportedMedias.push_back(apMedia); }
    void AddBNETKey();
    void AddFingerprint();
    void AddUserToken(const User& arUser);
    void AddUserToken(const User& arUser, bool abFlag);
    void AddUserToken(const InternalUser& arUser);
    void AddContentType(const char* apType);
    void AddJSONContentType() { AddContentType("application/json"); }
    template <class Key, class Value> void AddHeader(Key&& aKey, Value&& aValue);

protected:
    virtual bool IsSslCertificateIgnored() const = 0;
    virtual void SetSetupError(BNetError aError);

    static const int ENDPOINT_SIZE = 2000;    // values from the types of the members
    static const int HOST_SIZE = 128;

    static NetString<ENDPOINT_SIZE, true, true> FullEndpointPath(const IHttpConnectionProvider* apProvider, BNetServer aServer, const char* apEndpoint);

private:
    typedef _impl::FixedString<HOST_SIZE, true, true, _impl::StdAllocator<char> > HostString;
    typedef HttpHeader<NetString<48, true, true>, NetString<4048, true, true> > Header;

    void CheckForFailureOrDelay();

    Optional<BNetServer, true> m_server;                     // 0x8
    Optional<HostString, true> m_host;                       // 0x10
    unsigned short m_port;                                   // 0xb8
    Optional<HostString, true> m_proxy;                      // 0xc0, meaning not known
    const IHttpConnectionProvider* m_connectionProvider;     // 0x168
    ConnectionInfo::PlatformInfo m_platformInfo;             // 0x170
    HttpConnection m_connection;                             // 0x178
    BNetError m_connectionError;                             // 0x190
    HttpMethod m_method;                                     // 0x198
    NetString<ENDPOINT_SIZE, true, true> m_endpoint;         // 0x1a0
    MediaVector m_supportedMedias;                           // 0x1160
    _impl::FixedVector<Header, 16, true, _impl::StdAllocator<Header> > m_headers;    // 0x1198
    bool m_ignoreSslCertificate;                             // 0x215b8, meaning not known
    const GlobalInfo* m_globalInfo;                          // 0x215c0
    bool m_shouldFail;                                       // 0x215c8
    bool m_shouldBeDelayed;                                  // 0x215c9
    unsigned __int64 m_releaseDelayTime;                     // 0x215d0
};

namespace _impl {
namespace _detail {
// The text of a value as it is written in JSON.
class ToValue
{
public:
    explicit ToValue(const char* apText);

    const char* c_str() const { return m_str.c_str(); }

    static const size_t STRING_SIZE = 1800;    // value from the type of the member

private:
    _impl::FixedString<STRING_SIZE, true, false, StdAllocator<char> > m_str;
};
}

class JsonBuilder
{
public:
    JsonBuilder();
    ~JsonBuilder();

    void ObjectBegin();
    void ObjectEnd();
    void ArrayBegin(const char* apKey);
    void ArrayEnd();
    template <class Value> void AddKeyValue(const char* apKey, Value aValue);
    template <class Value> void AddValue(Value aValue)
    {
        AddSeparator();
        m_json.append(_detail::ToValue(aValue).c_str());
    }

private:
    enum Mode
    {
        EditingObject = 0,
        EditingArray = 1
    };
    struct LevelData
    {
        Mode mode;             // 0x0
        bool needSeparator;    // 0x4
    };

    static const size_t JSON_SIZE = 4096;       // values from the types of the members
    static const size_t JSON_DEEPNESS = 6;

    void AddSeparator();

    FixedString<JSON_SIZE, true, true, StdAllocator<char> > m_json;                          // 0x0000
    FixedVector<LevelData, JSON_DEEPNESS, true, StdAllocator<LevelData> > m_editionStack;    // 0x1020
};
}

// A request that hands its answer to a callback.
template <class CallbackType> class HttpRequest : public BaseHttpRequest
{
public:
    HttpRequest(BNetServer aServer, const GlobalInfo& arInfo, const char* apEndpoint, HttpMethod aMethod, const CallbackType& arCallback,
        bool abIgnoreSslCertificate)
        : BaseHttpRequest(arInfo, aServer, apEndpoint, aMethod, abIgnoreSslCertificate)
        , m_callback(arCallback.Clone())
        , m_setupError(BNetError::Success)
    {
        AddUserAgentHeader(arInfo);
        AddSupportedMedia(MediaTypes::APPLICATION_JSON);
    }
    virtual ~HttpRequest() {}

    virtual BNetError GetSetupError() const;
    virtual UniquePtr<BaseCallback> SetError(BNetError aError);
    virtual const char* GetAdditionalInfo(int aiStatus, int aiCode) const;
    virtual void SetAdditionalInfo(const char* apInfo);
    virtual unsigned __int64 GetOperationId() const;
    virtual void SetOperationId(unsigned __int64 auiOperationId);
    virtual const unsigned char* GetBody() const;
    virtual size_t GetBodySize() const;

protected:
    virtual bool IsSslCertificateIgnored() const;
    virtual void SetSetupError(BNetError aError);

    void AddUserAgentHeader(const GlobalInfo& arInfo);
    void SetResponseInfo(const HttpResponse& arResponse);

    _impl::JsonBuilder m_jsonBuilder;      // 0x215d8
    UniquePtr<CallbackType> m_callback;    // 0x22648
    unsigned __int64 unk22658;
    BNetError m_setupError;                // 0x22660
};
}   // namespace bnet
