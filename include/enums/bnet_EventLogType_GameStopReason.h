// bnet::EventLogType::GameStopReason
// src: PC_PDB_2019
#pragma once

namespace bnet
{
    namespace EventLogType
    {
        enum GameStopReason : unsigned __int64
        {
            GameShutdown = 1,
            GameSuspended,
        };
    }
}
