#include "shared/bnet_http_transport.h"

// src: PC_PDB_2019 0x1426b6d90
bnet::WinHttpTransport::~WinHttpTransport()
{
    StartDestruction();
}
