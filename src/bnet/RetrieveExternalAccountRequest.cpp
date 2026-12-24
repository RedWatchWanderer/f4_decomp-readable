// Functions of bnet/RetrieveExternalAccountRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <memory>
#include <new>
#include <type_traits>

// @f4 0x1426c6ba0
namespace ns_bnet_RetrieveExternalAccountRequest_ctor {
// src: RTTI (??_7RetrieveExternalAccountRequest@bnet@@6B@; an HttpRequest<Callback<UniquePtr<ExternalAccountInfo>,
// HttpResponseInfo>> over BaseHttpRequest). Hands the "/accounts/retrieve_external_account" path to the HttpRequest
// base (request kind 1), sets the JSON content type, then writes the request body.

struct CbBase;

namespace bnet
{
    class ExternalAccountInfo;
    class HttpResponseInfo;
    template <class T> class UniquePtr;
    template <class TResult, class TInfo> class Callback;

    class BaseHttpRequest;
    void bnet_BaseHttpRequest_AddBNETorBEAMKey(BaseHttpRequest* apThis);
    void bnet_BaseHttpRequest_AddFingerprint(BaseHttpRequest* apThis);
    void bnet_BaseHttpRequest_AddContentType(BaseHttpRequest* apThis, const char* apContentType);
    void bnet_BaseHttpRequest_AddPlatform_void(BaseHttpRequest* apThis);

    class __declspec(novtable) BaseHttpRequest
    {
    public:
        virtual ~BaseHttpRequest();
    };

    template <class TCallback>
    class __declspec(novtable) HttpRequest : public BaseHttpRequest
    {
    public:
        HttpRequest(unsigned int auiKind, const void* apSession, const void* apPath, unsigned int auiFlags,
            const CbBase& akCallback, bool abFlag);
    };

    class RetrieveExternalAccountRequest : public HttpRequest<Callback<UniquePtr<ExternalAccountInfo>, HttpResponseInfo> >
    {
    public:
        RetrieveExternalAccountRequest(const void* apSession, const void* apAccount, const CbBase& akCallback);
        virtual ~RetrieveExternalAccountRequest();
    };

    void bnet_RetrieveExternalAccountRequest_DoBody(RetrieveExternalAccountRequest* apThis, const void* apAccount);

    RetrieveExternalAccountRequest::RetrieveExternalAccountRequest(const void* apSession, const void* apAccount,
        const CbBase& akCallback) :
        HttpRequest<Callback<UniquePtr<ExternalAccountInfo>, HttpResponseInfo> >(1, apSession, "/accounts/retrieve_external_account", 1, akCallback, false)
    {
        bnet_BaseHttpRequest_AddBNETorBEAMKey(this);
        bnet_BaseHttpRequest_AddFingerprint(this);
        bnet_BaseHttpRequest_AddContentType(this, "application/json");
        bnet_BaseHttpRequest_AddPlatform_void(this);
        bnet_RetrieveExternalAccountRequest_DoBody(this, apAccount);
    }
}
}   // namespace ns_bnet_RetrieveExternalAccountRequest_ctor

// @f4 0x1426c6d40
namespace ns_bnet_RetrieveExternalAccountRequest_dtor {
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
}   // namespace ns_bnet_RetrieveExternalAccountRequest_dtor

// @f4 0x1426c71d0
namespace ns_bnet_RetrieveExternalAccountRequest_DoBody {
extern const char string_2[];
extern const char string_2931[];
extern const char string_2930[];

void bnet_impl_JsonBuilder_ObjectBegin_void(void* writer);
void bnet_impl_JsonBuilder_AddKeyValue_char(void* writer, const char* key, const char* value);
void bnet_impl_JsonBuilder_ObjectBegin_char(void* writer, const char* key);
void bnet_impl_JsonBuilder_ObjectEnd(void* writer);

struct Payload
{
    uint8_t unk00[0x8];
    int scheme;
    uint8_t unk0c[0x4];
    const char* tokenPtr;
    uint8_t unk18[0x8];
    const char* tokenEnd;
    uint8_t unk28[0x8];
    char tokenInline[0x10];
};

void bnet_RetrieveExternalAccountRequest_DoBody(uint8_t* base, Payload* payload)
{
    uint8_t* writer = base + 0x215d8;
    bnet_impl_JsonBuilder_ObjectBegin_void(writer);

    const char* schemeName;
    switch (payload->scheme)
    {
    case 0: schemeName = string_2930; break;
    case 1: schemeName = string_2931; break;
    case 2: schemeName = "steam"; break;
    case 3: schemeName = "google"; break;
    default: schemeName = string_2; break;
    }
    bnet_impl_JsonBuilder_AddKeyValue_char(writer, "scheme", schemeName);

    bnet_impl_JsonBuilder_ObjectBegin_char(writer, "payload");

    const char* token = payload->tokenPtr;
    if (payload->tokenEnd == token)
        token = payload->tokenInline;
    bnet_impl_JsonBuilder_AddKeyValue_char(writer, "token", token);

    bnet_impl_JsonBuilder_ObjectEnd(writer);
    bnet_impl_JsonBuilder_ObjectEnd(writer);
}
}   // namespace ns_bnet_RetrieveExternalAccountRequest_DoBody

// @f4 0x1426c7300
namespace ns_bnet_RetrieveExternalAccountRequest_OnBodyDone {
// Does nothing (an empty override or callback).
void bnet_RetrieveExternalAccountRequest_OnBodyDone()
{
}
}   // namespace ns_bnet_RetrieveExternalAccountRequest_OnBodyDone
