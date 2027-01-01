#include "shared/bnet_http_request.h"

namespace bnet_std {
struct void_t
{
};
}

namespace bnet {
namespace ConversionUtil {
int ToInt(const char* apText);
}

typedef Callback<bnet_std::void_t, HttpResponseInfo> VoidCallback;

class UgcUpdateReleaseNoteRequest : public HttpRequest<VoidCallback>
{
public:
    UgcUpdateReleaseNoteRequest(const User& arUser, const GlobalInfo& arInfo, const char* apContentId, const char* apNoteId, const char* apNote,
        Optional<const char*, true> aVersionName, const VoidCallback& arCallback);

    virtual UniquePtr<BaseCallback> ApplyResponse(HttpResponse&& aResponse);
};
}

// src: PC_PDB_2019 0x14263f580
bnet::UgcUpdateReleaseNoteRequest::UgcUpdateReleaseNoteRequest(const User& arUser, const GlobalInfo& arInfo, const char* apContentId,
    const char* apNoteId, const char* apNote, Optional<const char*, true> aVersionName, const VoidCallback& arCallback)
    : HttpRequest<VoidCallback>(BNetServer::Ugc, arInfo, "/ugc-content/update-release-note", HttpMethod::Put, arCallback, false)
{
    AddBNETKey();
    AddFingerprint();
    AddJSONContentType();
    AddUserToken(arUser, true);

    m_jsonBuilder.ObjectBegin();
    m_jsonBuilder.AddKeyValue("content_id", apContentId);
    m_jsonBuilder.AddKeyValue("note_id", ConversionUtil::ToInt(apNoteId));
    m_jsonBuilder.AddKeyValue("note", apNote);
    if (aVersionName.HasData())
        m_jsonBuilder.AddKeyValue("version_name", aVersionName.GetData());
    m_jsonBuilder.ObjectEnd();
}
