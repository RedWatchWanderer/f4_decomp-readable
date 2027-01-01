// bnet::EventLogType::GameStartReason
// src: PC_PDB_2019
#pragma once

namespace bnet
{
    namespace EventLogType
    {
        enum GameStartReason : unsigned __int64
        {
            GameStarted = 1,
            GameResumed,
        };
    }
}
