// Functions of bnet/WindowsToSDKError in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include <stdint.h>
#include <vector>
#include <assert.h>
#include <string.h>
#include <stddef.h>

// @f4 0x142643170
namespace ns_bnet_WindowsToSDKError_GetLastError {
void bnet_WindowsToSDKError_GetError(uint32_t error);

void bnet_WindowsToSDKError_GetLastError()
{
    uint32_t error = GetLastError();
    bnet_WindowsToSDKError_GetError(error);
}
}   // namespace ns_bnet_WindowsToSDKError_GetLastError

// @f4 0x142643190
namespace ns_bnet_WindowsToSDKError_GetLastWSAError {
extern "C" __declspec(dllimport) int __stdcall WSAGetLastError();
int bnet_WindowsToSDKError_GetWSAError(int socketError);

int bnet_WindowsToSDKError_GetLastWSAError()
{
    return bnet_WindowsToSDKError_GetWSAError(WSAGetLastError());
}
}   // namespace ns_bnet_WindowsToSDKError_GetLastWSAError

// @f4 0x142643380
namespace ns_bnet_WindowsToSDKError_GetWSAError {
unsigned __int64 bnet_WindowsToSDKError_GetWSAError(int error) {
    const unsigned __int64 socketError = 0x1c000000000000ULL;
    switch (error) {
    case 0: return 0;
    case 6: // WSA_INVALID_HANDLE
        return socketError;
    case 8: // WSA_NOT_ENOUGH_MEMORY
        return socketError + 1;
    case 87: // WSA_INVALID_PARAMETER
        return socketError + 2;
    case 10004: // WSAEINTR
        return socketError + 3;
    case 10013: // WSAEACCES
        return socketError + 4;
    case 10014: // WSAEFAULT
        return socketError + 5;
    case 10022: // WSAEINVAL
        return socketError + 6;
    case 10024: // WSAEMFILE
        return socketError + 7;
    case 10035: // WSAEWOULDBLOCK
        return socketError + 8;
    case 10036: // WSAEINPROGRESS
        return socketError + 9;
    case 10037: // WSAEALREADY
        return socketError + 10;
    case 10038: // WSAENOTSOCK
        return socketError + 11;
    case 10040: // WSAEMSGSIZE
        return socketError + 12;
    case 10041: // WSAEPROTOTYPE
        return socketError + 13;
    case 10043: // WSAEPROTONOSUPPORT
        return socketError + 14;
    case 10044: // WSAESOCKTNOSUPPORT
        return socketError + 15;
    case 10047: // WSAEAFNOSUPPORT
        return socketError + 16;
    case 10048: // WSAEADDRINUSE
        return socketError + 17;
    case 10049: // WSAEADDRNOTAVAIL
        return socketError + 18;
    case 10050: // WSAENETDOWN
        return socketError + 19;
    case 10051: // WSAENETUNREACH
        return socketError + 20;
    case 10053: // WSAECONNABORTED
        return socketError + 21;
    case 10054: // WSAECONNRESET
        return socketError + 22;
    case 10055: // WSAENOBUFS
        return socketError + 23;
    case 10056: // WSAEISCONN
        return socketError + 24;
    case 10060: // WSAETIMEDOUT
        return socketError + 25;
    case 10061: // WSAECONNREFUSED
        return socketError + 26;
    case 10093: // WSANOTINITIALISED
        return socketError + 27;
    case 10104: // WSAEINVALIDPROCTABLE
        return socketError + 28;
    case 10105: // WSAEINVALIDPROVIDER
        return socketError + 29;
    case 10106: // WSAEPROVIDERFAILEDINIT
        return socketError + 30;
    case 10109: // WSATYPE_NOT_FOUND
        return socketError + 31;
    case 11001: // WSAHOST_NOT_FOUND
        return socketError + 32;
    case 11002: // WSATRY_AGAIN
        return socketError + 33;
    case 11003: // WSANO_RECOVERY
        return socketError + 34;
    case 11004: // WSANO_DATA
        return socketError + 35;
    default: return 0x1000000000000ULL;
    }
}
}   // namespace ns_bnet_WindowsToSDKError_GetWSAError
