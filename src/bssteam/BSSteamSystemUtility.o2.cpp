// Functions of bssteam/BSSteamSystemUtility in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>

// @f4 0x141482010
namespace ns_CCallResult_BSSteamSystemUtility_EncryptedAppTicketResponse_t_Set {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
};

extern "C" __declspec(dllimport) void __stdcall SteamAPI_RegisterCallResult(Object*, void*);
extern "C" __declspec(dllimport) void __stdcall SteamAPI_UnregisterCallResult(Object*, void*, void*, void*);

void CCallResult_BSSteamSystemUtility_EncryptedAppTicketResponse_t_Set(Object* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    if (apArg1->m10 != 0)
    {
        SteamAPI_UnregisterCallResult(apArg1, apArg1->m10, apArg3, apArg4);
    }
    apArg1->m10 = apArg2;
    apArg1->m18 = apArg3;
    apArg1->m20 = apArg4;
    if (apArg2 != 0)
    {
        SteamAPI_RegisterCallResult(apArg1, apArg2);
    }
}
}   // namespace ns_CCallResult_BSSteamSystemUtility_EncryptedAppTicketResponse_t_Set
