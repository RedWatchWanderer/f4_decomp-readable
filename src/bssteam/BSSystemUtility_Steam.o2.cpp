// Functions of bssteam/BSSystemUtility_Steam in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x142bfbde0
namespace ns_atexit_BSSystemUtility_QInstance_stutility {
extern unsigned char CCallback_BSSteamSystemUtility_GameOverlayActivated_t_0_vftable[];
extern unsigned char CCallback_BSSteamSystemUtility_DlcInstalled_t_0_vftable[];
extern unsigned char CCallResult_BSSteamSystemUtility_EncryptedAppTicketResponse_t_vftable[];
extern unsigned char stutility[];
extern unsigned char stutility_OverlayActivatedCallback_m_nCallbackFlags;
extern unsigned char stutility_DlcInstalledCallback_m_nCallbackFlags;
extern void* stutility_at_e8;
extern void* stutility_at_108;
extern void* stutility_at_130;
extern void* stutility_UserAuthenticatedCallback_m_hAPICall;
void BSSystemUtility_dtor(void*);
extern "C" __declspec(dllimport) void __stdcall SteamAPI_UnregisterCallResult(void*, void*);
extern "C" __declspec(dllimport) void __stdcall SteamAPI_UnregisterCallback(void*);

void atexit_BSSystemUtility_QInstance_stutility()
{
    stutility_at_130 = CCallResult_BSSteamSystemUtility_EncryptedAppTicketResponse_t_vftable;
    if (stutility_UserAuthenticatedCallback_m_hAPICall != 0)
    {
        SteamAPI_UnregisterCallResult(&stutility_at_130, stutility_UserAuthenticatedCallback_m_hAPICall);
        stutility_UserAuthenticatedCallback_m_hAPICall = 0;
    }
    stutility_at_108 = CCallback_BSSteamSystemUtility_DlcInstalled_t_0_vftable;
    if ((stutility_DlcInstalledCallback_m_nCallbackFlags & 1) != 0)
    {
        SteamAPI_UnregisterCallback(&stutility_at_108);
    }
    stutility_at_e8 = CCallback_BSSteamSystemUtility_GameOverlayActivated_t_0_vftable;
    if ((stutility_OverlayActivatedCallback_m_nCallbackFlags & 1) != 0)
    {
        SteamAPI_UnregisterCallback(&stutility_at_e8);
    }
    BSSystemUtility_dtor(stutility);
}
}   // namespace ns_atexit_BSSystemUtility_QInstance_stutility
