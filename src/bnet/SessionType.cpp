// Functions of bnet/SessionType in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <algorithm>
#include <utility>
#include "enums/bnet_SessionType_AccountScope.h"

// @f4 0x1426de660
extern "C" int bnet_impl_StringUtil_AsciiCaseCompare(void* self, const char* name);


extern "C" int bnet_SessionType_AccountScopeStringToEnum(void* self)
{
    if (bnet_impl_StringUtil_AsciiCaseCompare(self, "basic") == 0) {
        return bnet::SessionType::Basic;
    }
    if (bnet_impl_StringUtil_AsciiCaseCompare(self, "legal-docs") == 0) {
        return bnet::SessionType::LegalDocs;
    }
    if (bnet_impl_StringUtil_AsciiCaseCompare(self, "device-verification") == 0) {
        return bnet::SessionType::DeviceVerification;
    }
    if (bnet_impl_StringUtil_AsciiCaseCompare(self, "high-security") == 0) {
        return bnet::SessionType::DeviceVerification;
    }
    if (bnet_impl_StringUtil_AsciiCaseCompare(self, "grace-period") == 0) {
        return bnet::SessionType::GracePeriod;
    }
    if (bnet_impl_StringUtil_AsciiCaseCompare(self, "billing-details") == 0) {
        return bnet::SessionType::BillingDetails;
    }
    if (bnet_impl_StringUtil_AsciiCaseCompare(self, "security-question") == 0) {
        return bnet::SessionType::SecurityQuestions;
    }
    int r = bnet_impl_StringUtil_AsciiCaseCompare(self, "anonymous-account") != 0;
    return r + 7;
}
