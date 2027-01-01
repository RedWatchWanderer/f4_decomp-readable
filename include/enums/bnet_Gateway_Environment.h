// bnet::Gateway::Environment
// src: PC_PDB_2019
#pragma once

namespace bnet
{
    namespace Gateway_Environment
    {
        enum Environment : unsigned char
        {
            Dev,
            Testing,
            Integration,
            Staging,
            CertB,
            Live,
            LoadTest,
            LoadTest2,
            Count,
        };
    }
}
