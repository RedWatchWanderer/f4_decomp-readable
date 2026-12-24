// Functions of bssystem/BSSocket in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <winsock2.h>
#include <ws2tcpip.h>
#include <stdint.h>
#include <stdlib.h>

// @f4 0x141b670b0
namespace ns_BSSocket_InitSDM {
extern "C" __declspec(dllimport) int __stdcall WSAStartup(unsigned short version, void* data);

// src: reasoned; the 408-byte WSADATA block
struct WSAData {
    char data[0x198];
};

// src: Windows import (WSAStartup); starts Winsock 2.2. Name unknown.
int BSSocket_InitSDM()
{
    WSAData data;
    return WSAStartup(0x202, &data);
}
}   // namespace ns_BSSocket_InitSDM

// @f4 0x141b670e0
namespace ns_BSSocket_KillSDM {
extern void (*imp_WSACleanup)(void);

void BSSocket_KillSDM(void)
{
    imp_WSACleanup();
    return;
}
}   // namespace ns_BSSocket_KillSDM

// @f4 0x141b670f0
namespace ns_BSSocket_QValid {
// src: REASONED compares an unsigned field with the requested or fixed value.
bool QwordAt8DiffersWithFFFFFFFFFFFFFFFF(const uint64_t* fields) {
    return fields[1] != 0xffffffffffffffff;
}
}   // namespace ns_BSSocket_QValid

// @f4 0x141b67100
namespace ns_BSSocket_Disconnect_void {
extern "C" __declspec(dllimport) int __stdcall shutdown(unsigned long long socket, int how);
extern "C" __declspec(dllimport) int __stdcall WSAGetLastError();

class Socket {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    unsigned long long socket;  // 08
};

// src: Windows import (shutdown with SD_BOTH, WSAGetLastError); shuts the socket down, then vtable slot 2. Name unknown.
void BSSocket_Disconnect_void(Socket* s)
{
    shutdown(s->socket, 2);
    WSAGetLastError();
    s->Slot02();
}
}   // namespace ns_BSSocket_Disconnect_void

// @f4 0x141b67140
namespace ns_BSSocket_Close {
extern "C" __declspec(dllimport) int __stdcall closesocket(unsigned long long socket);

class Socket {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    unsigned long long socket;  // 08
};

// src: Windows import (closesocket); closes the socket, marks it invalid and runs vtable slot 3. Name unknown.
void BSSocket_Close(Socket* s)
{
    closesocket(s->socket);
    s->socket = (unsigned long long)-1;
    s->Slot03();
}
}   // namespace ns_BSSocket_Close

// @f4 0x141b67170
namespace ns_BSSocket_Send {
extern "C" __declspec(dllimport) int __stdcall send(void* s, const char* buf, int len, int flags);
extern "C" void BSSocketError_FromPlatformCode(void* self, int result);

extern "C" void* BSSocket_Send(void* self, void* a2, const char* buf, uint64_t len)
{
    void* s = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 8);
    int result = send(s, buf, static_cast<int>(len), 0);
    BSSocketError_FromPlatformCode(a2, result);
    return a2;
}
}   // namespace ns_BSSocket_Send

// @f4 0x141b671b0
namespace ns_BSSocket_Receive {
// Socket handle of the connection.  src: reasoned name
extern "C" uint32_t BSSocketError_NONE;

// Receives data on a socket.  src: reasoned name
extern "C" __declspec(dllimport) int __stdcall recv(uint64_t socket, char* buffer, int length, int flags);

// Records the receive result.  src: reasoned name
void BSSocketError_FromPlatformCode(int* result, int value);

// Connection object handled here.  src: reasoned name
struct Connection {
    char pad000[8];
    uint64_t socket;    // +8
};

// Receives a packet and reports the received length.  src: reasoned name
int* BSSocket_Receive(Connection* self, int* result, char* buffer, size_t length, int64_t* received)
{
    int count = recv(self->socket, buffer, (int)length, 0);
    BSSocketError_FromPlatformCode(result, count);

    *received = ((int32_t)BSSocketError_NONE == *result) ? count : 0;
    return result;
}
}   // namespace ns_BSSocket_Receive

// @f4 0x141b67210
namespace ns_BSSocket_Disconnect_u_int64 {
extern "C" __declspec(dllimport) int __stdcall shutdown(unsigned long long socket, int how);
extern "C" __declspec(dllimport) int __stdcall WSAGetLastError();

// src: Windows import (shutdown with SD_BOTH, then WSAGetLastError); shuts the socket down both ways. Name unknown.
int BSSocket_Disconnect_u_int64(unsigned long long socket)
{
    shutdown(socket, 2);
    return WSAGetLastError();
}
}   // namespace ns_BSSocket_Disconnect_u_int64

// @f4 0x141b67230
namespace ns_BSSocket_ctor {
struct Object
{
	void** pVtable;
	unsigned __int64 u8;
};
extern void* BSSocket_vftable[];

Object* BSSocket_ctor(Object* apThis)
{
	apThis->u8 = 0xffffffffffffffff;
	apThis->pVtable = BSSocket_vftable;
	return apThis;
}
}   // namespace ns_BSSocket_ctor
