// BSPlatform::BSBNetEnvironment: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BSStringT_char_DynamicMemoryManagementPol.h"

namespace layout {
struct BSPlatform_BSBNetEnvironment
{
    int eEnvironment;   // 0x00
    char pad04[0x4];
    BSStringT_char_DynamicMemoryManagementPol sBeamKey;   // 0x08
    BSStringT_char_DynamicMemoryManagementPol sOAuthId;   // 0x18
    int iEntitlementsProductId;   // 0x28
    int iMotdProductId;   // 0x2c
    BSStringT_char_DynamicMemoryManagementPol sLoggingKey;   // 0x30
    int iLoggingProductId;   // 0x40
    bool bEnableLogging;   // 0x44
    char pad45[0x3];
    int iMinHttpResonseStatusToLog;   // 0x48
    bool bEnableEventLogging;   // 0x4c
    bool bIsLiveEventLogging;   // 0x4d
    char pad4e[0x2];
    BSStringT_char_DynamicMemoryManagementPol sAccountsURL;   // 0x50
    BSStringT_char_DynamicMemoryManagementPol sModsURL;   // 0x60
};   // 0x70
}
