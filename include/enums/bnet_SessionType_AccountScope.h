// bnet::SessionType::AccountScope
// src: PC_PDB_2019
#pragma once

namespace bnet
{
    namespace SessionType
    {
        enum AccountScope
        {
            Basic,
            LegalDocs,
            DeviceVerification,
            HighSecurity,
            GracePeriod,
            BillingDetails,
            SecurityQuestions,
            AnonymousAccount,
            UnknownScope,
            Count,
        };
    }
}
