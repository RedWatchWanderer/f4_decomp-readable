#include "f4_common.h"
#include "MemoryManager.h"
#include "shared/bnet_callback.h"

// The game's operator delete.
inline void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

namespace bnet
{
namespace VCCS
{
namespace Wallet { class Balance; class PurchaseResult; }
namespace Catalog { class Item; }
}
}

// The deleting destructors of three callbacks of the store.
// src: PC_PDB_2019 0x1425d46f0
template class bnet::Callback<bnet::UniquePtr<bnet::VCCS::Wallet::Balance>, bnet::HttpResponseInfo>;
// src: PC_PDB_2019 0x1425d4780
template class bnet::Callback<bnet::UniquePtr<bnet::VCCS::Catalog::Item>, bnet::HttpResponseInfo>;
// src: PC_PDB_2019 0x1425d4810
template class bnet::Callback<bnet::UniquePtr<bnet::VCCS::Wallet::PurchaseResult>, bnet::HttpResponseInfo>;
