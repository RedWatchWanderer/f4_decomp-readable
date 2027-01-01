#include "shared/bnet_json.h"
#include <algorithm>

namespace bnet {
typedef _impl::FixedString<128, true, true, _impl::StdAllocator<char> > ProductText;    // name guessed

// In the original this stands inside Ugc::ListProductsRequest::ApplyResponse.
static const auto s_toProductText = [](JsonSubString aText) { return aText.str<ProductText>(); };    // name guessed
}

// src: PC_PDB_2019 0x142635280
template bnet::ProductText* std::_Transform(
    bnet::JsonSubString*, bnet::JsonSubString*, bnet::ProductText*, std::remove_const<decltype(bnet::s_toProductText)>::type);
