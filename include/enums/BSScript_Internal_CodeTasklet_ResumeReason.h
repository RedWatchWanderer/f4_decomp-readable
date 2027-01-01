// BSScript::Internal::CodeTasklet::ResumeReason
// src: PC_PDB_2019
#pragma once

namespace BSScript
{
    namespace Internal
    {
        namespace CodeTasklet_ResumeReason
        {
            enum ResumeReason
            {
                NOT_RESUMING,
                NOT_RESUMING_NO_INCREMENT,
                INITIAL_START,
                FUNCTION_RETURN,
                RETRY_INSTRUCTION,
                FUNCTION_CALL,
                REASON_MAX,
            };
        }
    }
}
