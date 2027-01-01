#include "shared/bnet_http_request.h"

namespace bnet {
namespace VCCS {
namespace Wallet {
class PurchaseResult;
}
}
}

// src: PC_PDB_2019 0x142685de0 (the constructor)
template class bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::VCCS::Wallet::PurchaseResult>, bnet::HttpResponseInfo> >;
