#include "shared/bnet_types.h"

namespace bnet {
class Url
{
public:
    explicit Url(const char* apUrl);

    void AppendPath(const char* apPath);

private:
    static const size_t URL_SIZE = 4000;    // value from the type of the member

    _impl::FixedString<URL_SIZE, true, false, _impl::StdAllocator<char> > m_url;    // 0x000
    bool m_queryStarted;                                                            // 0xfc0
    char m_querySeparator;                                                          // 0xfc1
};

class AccountUtil
{
public:
    static Url GenerateVerifyFingerprintUrl(const char* apUrl, const wchar_t* apFingerprint);
};
}

// src: PC_PDB_2019 0x1426bc800
bnet::Url bnet::AccountUtil::GenerateVerifyFingerprintUrl(const char* apUrl, const wchar_t* apFingerprint)
{
    Url url(apUrl);
    const _impl::FixedString<128, true, true, _impl::StdAllocator<char> > fingerprint(apFingerprint);
    url.AppendPath(fingerprint.c_str());
    url.AppendPath("verify");
    return url;
}
