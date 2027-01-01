#include "shared/bnet_flows.h"

// src: PC_PDB_2019 0x142688dc0
bnet::UgcMtxPurchaseFlow::~UgcMtxPurchaseFlow()
{
    SetTerminationState(static_cast<BNetError>(GetErrorCode()));
    StartDestruction();
}
