// bnet::AccessToken::Type
// src: PC_PDB_2019
#pragma once

namespace bnet
{
    namespace AccessToken_Type
    {
        enum Type
        {
            Basic,
            HighSecurity,
            SecurityQuestion,
            GracePeriod,
            LegalDocument,
            OTP,
            Undefined,
        };
    }
}
