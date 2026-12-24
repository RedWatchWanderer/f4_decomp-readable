// Functions of bssystem/BSUDPSocket in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <winsock2.h>
#include <ws2tcpip.h>
#include <stdint.h>
#include <stdlib.h>

// @f4 0x141b67400
namespace ns_BSUDPSocket_ctor {
extern "C" __declspec(dllimport) uintptr_t __stdcall socket(int af, int type, int protocol);
extern "C" void BSUDPSocket_SetOptions(void* self);
extern "C" void BSUDPSocket_Bind(void* self);

struct Cls {
    uintptr_t sock;
};

extern "C" Cls* BSUDPSocket_ctor(Cls* self)
{
    self->sock = socket(2, 2, 17);
    BSUDPSocket_SetOptions(self);
    BSUDPSocket_Bind(self);
    return self;
}
}   // namespace ns_BSUDPSocket_ctor

// @f4 0x141b67440
namespace ns_BSUDPSocket_Receive {
extern "C" __declspec(dllimport) int __stdcall recvfrom(uintptr_t s, char* buf, int len, int flags, void* from, int* fromlen);

extern int BSSocketError_NONE;

struct Socket
{
    uintptr_t handle;
};

int* BSSocketError_FromPlatformCode(int* result, int socketResult);

int* BSUDPSocket_Receive(Socket* socket, int* result, char* buffer, int length, int64_t* received, void* from)
{
    int fromLength = 0x10;
    int count = recvfrom(socket->handle, buffer, length, 0, from, &fromLength);
    BSSocketError_FromPlatformCode(result, count);
    int value = 0;
    if (BSSocketError_NONE == *result)
        value = count;
    *received = value;
    return result;
}
}   // namespace ns_BSUDPSocket_Receive

// @f4 0x141b674c0
namespace ns_BSUDPSocket_Send {
extern "C" __declspec(dllimport) int __stdcall sendto(uintptr_t s, const char* buf, int len, int flags, const void* to, int tolen);

// The send result.
struct Result
{
    Result() {}
    int32_t value;
};

void BSSocketError_FromPlatformCode(Result* result, int sent); // build from sendto's return

struct Socket
{
    Result BSUDPSocket_Send(const char* buffer, int length, const void* address); // send to

    uintptr_t socket; // 0x00
};

Result Socket::BSUDPSocket_Send(const char* buffer, int length, const void* address)
{
    Result result;
    BSSocketError_FromPlatformCode(&result, sendto(socket, buffer, length, 0, address, 16));
    return result;
}
}   // namespace ns_BSUDPSocket_Send

// @f4 0x141b67510
namespace ns_BSUDPSocket_Initialize {
extern "C" void BSUDPSocket_SetOptions(void* self);
extern "C" void BSUDPSocket_Bind(void* self);
extern "C" __declspec(dllimport) uintptr_t __stdcall socket(int af, int type, int protocol);

struct Socket {
    uintptr_t handle;
};

extern "C" void BSUDPSocket_Initialize(Socket* self)
{
    self->handle = socket(2, 2, 17);
    BSUDPSocket_SetOptions(self);
    BSUDPSocket_Bind(self);
}
}   // namespace ns_BSUDPSocket_Initialize

// @f4 0x141b67550
namespace ns_BSUDPSocket_Create {
// BSUDPSocket_Create
//
// Makes an internet socket and hands the handle back through the caller's
// storage.  Whatever the call gives back is stored as it is: nothing here
// compares it against the value that marks a failed socket, so deciding whether
// the socket came out usable is left to the caller.

// Winsock's socket(), reached through the import table.  Its handle is a
// pointer-sized value, which is how wide the caller's storage for it is.
extern "C" __declspec(dllimport) uintptr_t __stdcall socket(int family, int type,
                                                            int protocol);

// The socket asked for: an IPv4 internet socket, of stream type, for the UDP
// protocol.
enum
{
    internetFamily = 2,  // an IPv4 internet address
    streamType     = 2,  // a connected byte stream
    udpProtocol    = 17  // the user datagram protocol
};

void BSUDPSocket_Create(uintptr_t* handle)
{
    *handle = socket(internetFamily, streamType, udpProtocol);
}
}   // namespace ns_BSUDPSocket_Create

// @f4 0x141b67580
namespace ns_BSUDPSocket_SetOptions {
class BSUDPSocket
{
private:
    unsigned __int64 Socket;

    void SetOptions() const;
};

// src: PC_PDB_2019 0x141b67580
void BSUDPSocket::SetOptions() const
{
    int iv6only = 0;
    setsockopt((SOCKET)Socket, IPPROTO_IPV6, IPV6_V6ONLY, (const char*)&iv6only, sizeof(iv6only));

    int ioptVal = 1;
    setsockopt((SOCKET)Socket, SOL_SOCKET, SO_REUSEADDR, (const char*)&ioptVal, sizeof(ioptVal));

    ioptVal = 0;
    setsockopt((SOCKET)Socket, SOL_SOCKET, 0x1006, (const char*)&ioptVal, sizeof(ioptVal));
    setsockopt((SOCKET)Socket, SOL_SOCKET, 0x1005, (const char*)&ioptVal, sizeof(ioptVal));
}
}   // namespace ns_BSUDPSocket_SetOptions

// @f4 0x141b67630
namespace ns_BSUDPSocket_Bind {
// BSUDPSocket_Bind: binds the socket handle stored at this+0x00 to UDP port 28000 on the
// wildcard address. The port is formatted as wide text with _itow_s, resolved to a
// passive IPv4 datagram endpoint with GetAddrInfoW, passed to bind, and the result list
// is released with FreeAddrInfoW. All failures are ignored by the caller.

struct sockaddr; // opaque here; only its pointer crosses the interface

struct SockUser {
    unsigned __int64 socket; // 0x00: the handle to bind
    void BSUDPSocket_Bind();
};

struct ADDRINFOW {               // stand-in for the Windows SDK type (Q5 debt)
    int ai_flags;                // 0x00: AI_PASSIVE
    int ai_family;               // 0x04: AF_INET
    int ai_socktype;             // 0x08: SOCK_DGRAM
    int ai_protocol;             // 0x0C: IPPROTO_UDP
    unsigned __int64 ai_addrlen; // 0x10: length of the resolved address
    wchar_t* ai_canonname;       // 0x18
    sockaddr* ai_addr;           // 0x20
    ADDRINFOW* ai_next;          // 0x28
};

extern "C" {
    __declspec(dllimport) int __cdecl GetAddrInfoW(const wchar_t* node, const wchar_t* service, const ADDRINFOW* hints, ADDRINFOW** result);
    __declspec(dllimport) void __cdecl FreeAddrInfoW(ADDRINFOW* info);
    __declspec(dllimport) int __cdecl bind(unsigned __int64 s, const sockaddr* name, int namelen);
    __declspec(dllimport) int __cdecl _itow_s(int value, wchar_t* str, unsigned __int64 sizeInCharacters, int radix);
}

void SockUser::BSUDPSocket_Bind()
{
    wchar_t portStr[10];
    ADDRINFOW hints;
    ADDRINFOW* result;
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = 2;      // AF_INET
    hints.ai_socktype = 2;    // SOCK_DGRAM
    hints.ai_protocol = 0x11; // IPPROTO_UDP
    hints.ai_flags = 1;       // AI_PASSIVE
    _itow_s(28000, portStr, 10, 10);
    GetAddrInfoW(nullptr, portStr, &hints, &result);
    bind(socket, result->ai_addr, static_cast<int>(result->ai_addrlen));
    FreeAddrInfoW(result);
}
}   // namespace ns_BSUDPSocket_Bind
