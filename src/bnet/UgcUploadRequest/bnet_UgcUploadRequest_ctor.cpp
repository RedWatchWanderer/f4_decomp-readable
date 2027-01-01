#include "shared/bnet_http_request.h"

namespace bnet {
namespace UgcType {
enum UploadStatus;
}

// Sends a file, or a piece of one, to the server for the players' own content.
template <class CallbackType> class UgcUploadRequest : public HttpRequest<CallbackType>
{
protected:
    UgcUploadRequest(const User& arUser, const GlobalInfo& arInfo, const char* apContentId, const char* apFileName, const unsigned char* apData,
        size_t auiSize, const char* apEndpoint, const CallbackType& arCallback)
        : HttpRequest<CallbackType>(BNetServer::Ugc, arInfo, apEndpoint, HttpMethod::Post, arCallback, true)
    {
        AddBNETKey();
        AddFingerprint();
        AddUserToken(arUser, true);
        AddHeader(L"x-ugc-content-id", apContentId);
        AddHeader(L"X-Filename", apFileName);
        AddContentType("application/octet-stream");

        m_data.resize(auiSize);
        memcpy(m_data.data(), apData, auiSize);
    }

private:
    _impl::Vector<unsigned char> m_data;    // 0x22668, name guessed
};
}

// src: PC_PDB_2019 0x142627d20 (the constructor)
template class bnet::UgcUploadRequest<bnet::Callback<bnet::UgcType::UploadStatus, bnet::HttpResponseInfo> >;
