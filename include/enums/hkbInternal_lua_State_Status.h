// hkbInternal::lua_State::Status
// src: PC_PDB_2019
#pragma once

namespace hkbInternal
{
    namespace lua_State_Status
    {
        enum Status
        {
            NEW = 1,
            RUNNING,
            YIELDED,
            DEAD_ERROR,
        };
    }
}
