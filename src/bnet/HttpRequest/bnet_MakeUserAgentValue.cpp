#include "shared/bnet_http_request.h"

namespace bnet {
enum Platform;

const char* GetBDKName();
const char* GetBDKVersion();
Platform GetCurrentPlatform();
const char* PlatformEnumToString(Platform aPlatform);

// The value of the header "User-Agent": the game, its version, the library, its version and the platform.
template <class String> String MakeUserAgentValue(const GlobalInfo& arInfo)
{
    typedef _impl::FixedWString<150, true, true, _impl::StdAllocator<wchar_t> > WideText;

    String value;
    value += WideText(arInfo.GetProduct().GetName()).c_str();
    value += L";";
    value += WideText(arInfo.GetProduct().GetVersion()).c_str();
    value += L";";
    value += WideText(GetBDKName()).c_str();
    value += L";";
    value += WideText(GetBDKVersion()).c_str();
    value += L";";
    value += WideText(PlatformEnumToString(GetCurrentPlatform())).c_str();
    return value;
}
}

// src: PC_PDB_2019 0x1426088d0
template bnet::NetString<4048, true, true> bnet::MakeUserAgentValue<bnet::NetString<4048, true, true> >(const GlobalInfo& arInfo);
