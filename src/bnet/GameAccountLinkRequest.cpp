// Functions of bnet/GameAccountLinkRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <type_traits>

// @f4 0x1426c74f0
namespace ns_bnet_GameAccountLinkRequest_ctor {
struct CbBase { virtual ~CbBase(); };
struct JsonWriter { void BeginObject(); };

namespace bnet {
class GlobalInfo; class User;
enum AuthScheme { AUTH_UNKNOWN = 0, AUTH_1, AUTH_2, AUTH_3 };
class SessionAuthResult; class HttpResponseInfo;
template<class T, class U> class Callback : public CbBase {};
struct SessionTokenRequest {
    SessionTokenRequest(void const*, void const*, CbBase const&);
    virtual ~SessionTokenRequest();
};
struct ErrorDetail { char pad0[8]; unsigned __int64 errorCode; unsigned char flag; };
struct ErrBox { ErrorDetail* p; };
struct ErrorState { char pad0[0xc60]; ErrorDetail detail; };
struct Account { char pad0[0x1f0]; unsigned __int64 clientIdLen; char clientId[8]; };

extern "C" char const string_2[];
extern "C" char const string_2930[];
extern "C" char const string_2931[];
extern "C" bool bnet_BaseHttpRequest_HasBNETKey(void*);
extern "C" Account* bnet_GlobalInfo_GetProduct(void const*);
extern "C" char const* bnet_impl_StringUtil_CodePointLength_char(char const*);
extern "C" void bnet_impl_detail_FixedString_Append_14(ErrorDetail*, char const*, char const*);
extern "C" void bnet_BaseHttpRequest_AddBEAMKey(void*);
extern "C" void bnet_BaseHttpRequest_AddPlatform_void(void*);
extern "C" void bnet_BaseHttpRequest_AddUserToken_char_bool(void*, void const*, int);
extern "C" void bnet_impl_JsonBuilder_AddKeyValue_char(JsonWriter*, char const*, void const*);
extern "C" char const* bnet_User_GetSessionId(void const*);
extern "C" void bnet_impl_JsonBuilder_ObjectEnd(JsonWriter*);

class GameAccountLinkRequest : public SessionTokenRequest {
public:
    GameAccountLinkRequest(GlobalInfo const&, User const&, AuthScheme const&, char const*, Callback<SessionAuthResult, HttpResponseInfo> const&);
    virtual ~GameAccountLinkRequest();
private:
    char pad0[0x215d0];
    JsonWriter writer;
    char pad1[0x1068];
    ErrorState* errorState;
    char pad2[0x10];
    unsigned __int64 status;
    unsigned char flag;
};

// src: PDB 1.10.155
GameAccountLinkRequest::GameAccountLinkRequest(GlobalInfo const& info, User const& user, AuthScheme const& scheme, char const* token, Callback<SessionAuthResult, HttpResponseInfo> const& cb)
    : SessionTokenRequest(&info, "/game-account/link", cb)
{
    if (!bnet_BaseHttpRequest_HasBNETKey(this) && bnet_GlobalInfo_GetProduct(&info)->clientIdLen == 0)
    {
        status = 0x1000000000002ull;
        ErrBox eb = { &errorState->detail };
        if (eb.p->errorCode == 0)
        {
            eb.p->errorCode = 0;
            eb.p->flag = 0;
            bnet_impl_detail_FixedString_Append_14(eb.p, "Missing OAuth client id", bnet_impl_StringUtil_CodePointLength_char("Missing OAuth client id"));
        }
    }
    else
    {
        flag = 1;
        if (!bnet_BaseHttpRequest_HasBNETKey(this))
            bnet_BaseHttpRequest_AddBEAMKey(this);
        bnet_BaseHttpRequest_AddPlatform_void(this);
        bnet_BaseHttpRequest_AddUserToken_char_bool(this, token, 0);
        writer.BeginObject();
        char const* s;
        switch (scheme) {
            case AUTH_UNKNOWN: s = string_2930; break;
            case AUTH_1: s = string_2931; break;
            case AUTH_2: s = "steam"; break;
            case AUTH_3: s = "google"; break;
            default: s = string_2; break;
        }
        bnet_impl_JsonBuilder_AddKeyValue_char(&writer, "scheme", s);
        bnet_impl_JsonBuilder_AddKeyValue_char(&writer, "target_session_token", bnet_User_GetSessionId(&user));
        if (bnet_GlobalInfo_GetProduct(&info)->clientIdLen != 0)
            bnet_impl_JsonBuilder_AddKeyValue_char(&writer, "client_id", &bnet_GlobalInfo_GetProduct(&info)->clientId);
        bnet_impl_JsonBuilder_ObjectEnd(&writer);
    }
}

} // namespace bnet
}   // namespace ns_bnet_GameAccountLinkRequest_ctor

// @f4 0x1426c76c0
namespace ns_bnet_GameAccountLinkRequest_dtor {
struct Member {
    ~Member();   // 0x14260c2a0
};

struct Base {
    virtual ~Base();   // 0x14260c030
};

struct HttpRequest : public Base {
    char unk08[0x215d0];
    Member m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest();
};

// src: PDB 1.10.155
HttpRequest::~HttpRequest() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace ns_bnet_GameAccountLinkRequest_dtor
