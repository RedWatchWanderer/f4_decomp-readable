// Functions of bssystem/BSListenSocket in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <winsock2.h>
#include <ws2tcpip.h>
#include <stdint.h>
#include <stdlib.h>

// @f4 0x141b677a0
namespace ns_BSListenSocket_ctor_u_short_int_int_int {
struct Object;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	Member10_Object k10;
	unsigned short u18;
	char pad1a[0x2];
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
};

extern void* BSListenSocket_vftable[];
void BSSocket_ctor();
void BSFixedString_ctor_void(void*);
void BSListenSocket_Initialize(Object*);

Object* BSListenSocket_ctor_u_short_int_int_int(Object* apThis, unsigned short auiArg1, unsigned int auiArg2, unsigned int auiArg3, unsigned int auiArg4)
{
	BSSocket_ctor();
	apThis->pVtable = BSListenSocket_vftable;
	BSFixedString_ctor_void(&apThis->k10);
	apThis->u18 = (unsigned short)((unsigned short)auiArg1);
	apThis->u1c = (unsigned int)auiArg2;
	apThis->u20 = (unsigned int)auiArg3;
	apThis->u24 = (unsigned int)auiArg4;
	BSListenSocket_Initialize(apThis);
	return apThis;
}
}   // namespace ns_BSListenSocket_ctor_u_short_int_int_int

// @f4 0x141b67820
namespace ns_BSListenSocket_ctor_BSFixedString_u_short_int_int_int {
uint64_t BSSocket_ctor();
uint64_t BSFixedString_ctor_BSFixedString(uint64_t, uint64_t);
uint64_t BSListenSocket_Initialize(uint64_t);

extern unsigned char BSListenSocket_vftable[];

uint64_t BSListenSocket_ctor_BSFixedString_u_short_int_int_int(uint64_t arg1, uint64_t arg2, uint16_t arg3, uint32_t arg4, uint32_t arg5, uint32_t arg6)
{
    BSSocket_ctor();
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(BSListenSocket_vftable);
    BSFixedString_ctor_BSFixedString(arg1 + 0x10, arg2);
    *reinterpret_cast<uint32_t*>(arg1 + 0x20) = arg5;
    *reinterpret_cast<uint16_t*>(arg1 + 0x18) = static_cast<uint16_t>(static_cast<uint32_t>(arg3));
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = arg6;
    *reinterpret_cast<uint32_t*>(arg1 + 0x1c) = arg4;
    BSListenSocket_Initialize(arg1);
    return arg1;
}
}   // namespace ns_BSListenSocket_ctor_BSFixedString_u_short_int_int_int

// @f4 0x141b678a0
namespace ns_BSListenSocket_Renew {
void BSSocket_Disconnect_void(void*);
void BSListenSocket_Initialize(void*);
void BSSocket_Close(void*);

void BSListenSocket_Renew(void* object)
{
    BSSocket_Disconnect_void(object);
    BSSocket_Close(object);
    BSListenSocket_Initialize(object);
}
}   // namespace ns_BSListenSocket_Renew

// @f4 0x141b678d0
namespace ns_BSListenSocket_Accept {
extern "C" __declspec(dllimport) int __stdcall select(int nfds, void* readfds, void* writefds, void* exceptfds, const void* timeout);
extern "C" __declspec(dllimport) unsigned __int64 __stdcall accept(unsigned __int64 s, void* addr, int* addrlen);

class BSSocketError
{
public:
    BSSocketError() : PlatformCode(0) {}
    BSSocketError(const BSSocketError& o) : PlatformCode(o.PlatformCode) {}
    BSSocketError& operator=(const BSSocketError& o) { PlatformCode = o.PlatformCode; return *this; }
    static BSSocketError FromPlatformCode(int code);
    int PlatformCode;
};

extern BSSocketError BSSocketError_NONE;

class BSSocket
{
public:
    char pad[8];
    unsigned __int64 Socket;
};

struct SocketFdSet
{
    unsigned int fd_count;
    unsigned __int64 fd_array[64];
};

struct SocketTimeVal
{
    long tv_sec;
    long tv_usec;
};

class BSListenSocket : public BSSocket
{
public:
    BSSocketError Accept(unsigned __int64& arSocket) const;

    char pad2[0x1c - 0x10];
    int AcceptTimeoutMs;
};

// src: PC_PDB_2019 0x141b678d0
BSSocketError BSListenSocket::Accept(unsigned __int64& arSocket) const
{
    BSSocketError err = BSSocketError_NONE;
    SocketFdSet fds;
    SocketTimeVal tv;
    tv.tv_sec = 0;
    tv.tv_usec = AcceptTimeoutMs * 1000;
    fds.fd_count = 1;
    fds.fd_array[0] = Socket;
    if (select(1, &fds, 0, 0, &tv) > 0)
    {
        unsigned __int64 s = accept(Socket, 0, 0);
        if (s != (unsigned __int64)-1)
        {
            arSocket = s;
            err = BSSocketError_NONE;
            return err;
        }
    }
    arSocket = (unsigned __int64)-1;
    err = BSSocketError::FromPlatformCode(-1);
    return err;
}
}   // namespace ns_BSListenSocket_Accept

// @f4 0x141b679a0
namespace ns_BSListenSocket_Initialize {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* __restrict m8;
    uint8_t pad10[0x10];
    int m20;
    int m24;
};

extern "C" __declspec(dllimport) void* __stdcall socket(int, int, int);
extern "C" __declspec(dllimport) void* __stdcall setsockopt(void*, int, int, void*, int);
extern "C" __declspec(dllimport) void* __stdcall listen(void*, int) throw();
void BSListenSocket_Bind(Object*) throw();
void BSListenSocket_Initialize(Object* apArg1)
{
    void* result = socket(1 + 1, 1, 5 + 1);
    {
      int value = 1;
      apArg1->m8 = result;
      setsockopt(result, 0xffff, 4, &value, 4);
      {
        value = (&apArg1->m24)[0];
        setsockopt((apArg1->m8), 0xffff, 0x1006, &value, 4);
      }
      value = apArg1->m20;
      setsockopt(apArg1->m8, 0xffff, 0x1005, &value, 4);
    }
    BSListenSocket_Bind(apArg1);
    listen((&apArg1->m8)[0], 1);
}
}   // namespace ns_BSListenSocket_Initialize

// @f4 0x141b67a60
namespace ns_BSListenSocket_Create {
extern "C" __declspec(dllimport) uint64_t __stdcall socket(int af, int type, int protocol);

// Reasoned: creates the TCP socket (0x08).
struct BSListenSocket_Create_Connection
{
    void BSListenSocket_Create();

    uint64_t unk00;
    uint64_t sock; // 0x08
};

void BSListenSocket_Create_Connection::BSListenSocket_Create()
{
    sock = socket(2, 1, 6);
}
}   // namespace ns_BSListenSocket_Create

// @f4 0x141b67a90
namespace ns_BSListenSocket_SetOptions {
extern "C" __declspec(dllimport) int __stdcall setsockopt(uintptr_t s, int level, int optname, const char* optval, int optlen);

struct Cls {
    uint8_t unk00[8];
    uintptr_t sock;
    uint8_t unk10[0x10];
    int unk20;
    int unk24;
};

extern "C" void BSListenSocket_SetOptions(Cls* self)
{
    int optval = 1;
    int optlen = 4;
    setsockopt(self->sock, 0xffff, 4, reinterpret_cast<const char*>(&optval), optlen);
    optval = self->unk24;
    optlen = 4;
    setsockopt(self->sock, 0xffff, 0x1006, reinterpret_cast<const char*>(&optval), optlen);
    optval = self->unk20;
    optlen = 4;
    setsockopt(self->sock, 0xffff, 0x1005, reinterpret_cast<const char*>(&optval), optlen);
}
}   // namespace ns_BSListenSocket_SetOptions

// @f4 0x141b67b30
namespace ns_BSListenSocket_Bind {
// src: reasoned name unknown; kept as the placeholder.
// Binds a listening socket to its port on any local address (TCP over IPv4).

struct AddrInfoW
{
    int ai_flags;
    int ai_family;
    int ai_socktype;
    int ai_protocol;
    size_t ai_addrlen;
    wchar_t* ai_canonname;
    void* ai_addr;
    AddrInfoW* ai_next;
};

extern "C" __declspec(dllimport) int __stdcall GetAddrInfoW(const wchar_t* nodeName, const wchar_t* serviceName,
                                                            const AddrInfoW* hints,
                                                            AddrInfoW** result);
extern "C" __declspec(dllimport) void __stdcall FreeAddrInfoW(AddrInfoW* addrInfo);
extern "C" __declspec(dllimport) int __stdcall bind(uint64_t s, const void* name, int nameLength);

struct ListenSocket
{
    void* vtbl;
    uint64_t socket;
    void* name;
    uint16_t port;

    void BSListenSocket_Bind();
};

void ListenSocket::BSListenSocket_Bind()
{
    wchar_t service[10];
    AddrInfoW hints;
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = 2;     // AF_INET
    hints.ai_socktype = 1;   // SOCK_STREAM
    hints.ai_protocol = 6;   // IPPROTO_TCP
    hints.ai_flags = 1;      // AI_PASSIVE
    _itow_s(port, service, 10, 10);
    AddrInfoW* result;
    GetAddrInfoW(0, service, &hints, &result);
    bind(socket, result->ai_addr, (int)result->ai_addrlen);
    FreeAddrInfoW(result);
}
}   // namespace ns_BSListenSocket_Bind
