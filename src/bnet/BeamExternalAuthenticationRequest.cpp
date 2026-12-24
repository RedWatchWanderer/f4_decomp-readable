// Functions of bnet/BeamExternalAuthenticationRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <memory>
#include <new>
#include <stdint.h>

// @f4 0x1426c3410
namespace ns_bnet_BeamExternalAuthenticationRequest_ctor {
struct ExternalCredentials {
    void* provider;
    unsigned scheme;
    const char* token;
    size_t length;
    const char* inlineMarker;
    size_t capacity;
    char inlineToken[16];
};
extern void* bnet_ENDPOINT_13;
extern const char string_2930[], string_2931[], string_2[];
void bnet_BaseHttpRequest_AddPlatform_void(void*);
int bnet_GlobalInfo_GetLanguage(void*);
int RemapCodes8And11(int);
void bnet_impl_JsonBuilder_ObjectBegin_void(void*);
void bnet_impl_JsonBuilder_AddKeyValue_char(void*,const char*,const char*);
void bnet_impl_JsonBuilder_ObjectBegin_char(void*,const char*);
void bnet_impl_JsonBuilder_ObjectEnd(void*);
const char* bnet_LanguageEnumToString(int);
bool bnet_GlobalInfo_HasDefaultLegalDocumentFormat(void*);
const char* bnet_GlobalInfo_GetDefaultLegalDocumentFormat(void*);
namespace bnet {
class BeamAuthenticationRequest {
public:
    BeamAuthenticationRequest(void*,void*,void*);
    virtual ~BeamAuthenticationRequest();
protected:
    char requestState[0x215d0];
    char payload;
};
class BeamExternalAuthenticationRequest : public BeamAuthenticationRequest {
public:
    BeamExternalAuthenticationRequest(void*, const ExternalCredentials&, void*, void*);
};
// src: RTTI BeamExternalAuthenticationRequest
BeamExternalAuthenticationRequest::BeamExternalAuthenticationRequest(void* session, const ExternalCredentials& credentials, void*, void* context)
 : BeamAuthenticationRequest(session,bnet_ENDPOINT_13,context) {
    bnet_BaseHttpRequest_AddPlatform_void(this);
    int language = RemapCodes8And11(bnet_GlobalInfo_GetLanguage(session));
    bnet_impl_JsonBuilder_ObjectBegin_void(&payload);
    const char* scheme;
    switch(credentials.scheme) {
    case 0: scheme = string_2930; break;
    case 1: scheme = string_2931; break;
    case 2: scheme = "steam"; break;
    case 3: scheme = "google"; break;
    default: scheme = string_2; break;
    }
    bnet_impl_JsonBuilder_AddKeyValue_char(&payload,"scheme",scheme);
    bnet_impl_JsonBuilder_ObjectBegin_char(&payload,"payload");
    bnet_impl_JsonBuilder_AddKeyValue_char(&payload,"token",credentials.inlineMarker == credentials.token ? credentials.inlineToken : credentials.token);
    bnet_impl_JsonBuilder_ObjectEnd(&payload);
    bnet_impl_JsonBuilder_AddKeyValue_char(&payload,"language",bnet_LanguageEnumToString(RemapCodes8And11(language)));
    if (bnet_GlobalInfo_HasDefaultLegalDocumentFormat(session)) bnet_impl_JsonBuilder_AddKeyValue_char(&payload,"format",bnet_GlobalInfo_GetDefaultLegalDocumentFormat(session));
    bnet_impl_JsonBuilder_ObjectEnd(&payload);
}
}
}   // namespace ns_bnet_BeamExternalAuthenticationRequest_ctor

// @f4 0x1426c3570
namespace ns_bnet_BeamExternalAuthenticationRequest_dtor {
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
}   // namespace ns_bnet_BeamExternalAuthenticationRequest_dtor
