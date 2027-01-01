// hkbInternal::hks::Preprocessor::StrippableAssertMatcher::State
// src: PC_PDB_2019
#pragma once

namespace hkbInternal
{
    namespace hks
    {
        namespace Preprocessor_StrippableAssertMatcher_State
        {
            enum State
            {
                STATE_START,
                STATE_FOUND_IDENT,
                STATE_MATCHED_PREFIX,
                STATE_NO_MATCH,
                STATE_MATCH,
            };
        }
    }
}
