// hkbInternal::hks::netTransport::Status
// src: PC_PDB_2019
#pragma once

namespace hkbInternal
{
    namespace hks
    {
        namespace netTransport_Status
        {
            enum Status
            {
                NOT_SETUP,
                SETUP_FAILED,
                NO_CLIENT,
                NEW_CLIENT,
                HAVE_CLIENT,
            };
        }
    }
}
