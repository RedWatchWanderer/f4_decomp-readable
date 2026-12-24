// Functions of bnet/ConnectionInfo in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include <stdint.h>
#include <vector>
#include <assert.h>
#include <string.h>
#include <stddef.h>

// @f4 0x142643cf0
namespace ns_bnet_ConnectionInfo_ctor {
void bnet_ConnectionInfo_Server_operator_assign(__int64, __int64);

// A server entry of the connection info: 0xa68 bytes whose members are opaque
// here, because the function only constructs and tears the array down.
struct bnet_ConnectionInfo_Server_ctor_void_
{
    unsigned char bytes[0xa68];

    bnet_ConnectionInfo_Server_ctor_void_();
    ~bnet_ConnectionInfo_Server_ctor_void_();
};

// The array element adds no members to the server entry, so the array
// construction runs the entry constructor and the teardown runs the element
// destructor.
struct ServerElem_bnet_ConnectionInfo_Server_dtor : bnet_ConnectionInfo_Server_ctor_void_
{
    using bnet_ConnectionInfo_Server_ctor_void_::bnet_ConnectionInfo_Server_ctor_void_;
    ~ServerElem_bnet_ConnectionInfo_Server_dtor();
};

// src: reasoned - the owner of a 20-entry server array
struct C_142643cf0
{
    ServerElem_bnet_ConnectionInfo_Server_dtor m_servers[20];

    C_142643cf0(__int64 source);
};

C_142643cf0::C_142643cf0(__int64 source) : m_servers()
{
    __int64 self = (__int64)this;
    __int64 index = self;
    __int64 count = 20;
    __int64 sourceOffset = source - self;
    do
    {
        bnet_ConnectionInfo_Server_operator_assign(index, sourceOffset + index);
        index += 2664;
        --count;
    } while (count != 0);
}
}   // namespace ns_bnet_ConnectionInfo_ctor

// @f4 0x142643d80
namespace ns_bnet_ConnectionInfo_ctor_2 {
void bnet_ConnectionInfo_Server_operator_assign_2(__int64, __int64);

// A server entry of the connection info: 0xa68 bytes whose members are opaque
// here, because the function only constructs and tears the array down.
struct bnet_ConnectionInfo_Server_ctor_void_
{
    unsigned char bytes[0xa68];

    bnet_ConnectionInfo_Server_ctor_void_();
    ~bnet_ConnectionInfo_Server_ctor_void_();
};

// The array element adds no members to the server entry, so the array
// construction runs the entry constructor and the teardown runs the element
// destructor.
struct ServerElem_bnet_ConnectionInfo_Server_dtor : bnet_ConnectionInfo_Server_ctor_void_
{
    using bnet_ConnectionInfo_Server_ctor_void_::bnet_ConnectionInfo_Server_ctor_void_;
    ~ServerElem_bnet_ConnectionInfo_Server_dtor();
};

// src: reasoned - the owner of a 20-entry server array
struct C_142643d80
{
    ServerElem_bnet_ConnectionInfo_Server_dtor m_servers[20];

    C_142643d80(__int64 source);
};

C_142643d80::C_142643d80(__int64 source) : m_servers()
{
    __int64 self = (__int64)this;
    __int64 index = self;
    __int64 count = 20;
    __int64 sourceOffset = source - self;
    do
    {
        bnet_ConnectionInfo_Server_operator_assign_2(index, sourceOffset + index);
        index += 2664;
        --count;
    } while (count != 0);
}
}   // namespace ns_bnet_ConnectionInfo_ctor_2

// @f4 0x142643e10
namespace ns_bnet_ConnectionInfo_ctor_bnet_ServerInfo {
extern const char string_2[];   // empty string

unsigned __int64 bnet_impl_StringUtil_CodePointLength_char(const char* apText);   // strlen
void bnet_ConnectionInfo_Server_ctor_void(void* apInfo);   // ConnectionInfo::ConnectionInfo
void bnet_ConnectionInfo_Server_dtor(void* apInfo);   // ConnectionInfo::~ConnectionInfo
void eh_vector_constructor_iterator(void* apArray, unsigned __int64 auiSize, int aiCount, void (*apConstructor)(void*), void (*apDestructor)(void*));   // eh vector constructor iterator
void eh_vector_destructor_iterator(void* apArray, unsigned __int64 auiSize, int aiCount, void (*apDestructor)(void*));   // eh vector destructor iterator

// The server's name as wide text.
class FixedWString {
public:
    void AssignChar(const char* apText, unsigned __int64 auiLength);
};

// The game's unnamed ConnectionInfo constructor is at 0x142644180 and its unnamed destructor is at
// 0x1425f24f0; the namespace names make the compiler's constructor and destructor symbols resolve to them.
namespace _bnet_ConnectionInfo_Server_ctor_void {
    struct ConnectionInfoBase {
        ConnectionInfoBase();
        unsigned char m_000[0x120];             // 0x000
        FixedWString m_name;          // 0x120
        unsigned char m_121[0xa68 - 0x121];
    };
}

namespace _bnet_ConnectionInfo_Server_dtor {
    struct ConnectionInfo : public _bnet_ConnectionInfo_Server_ctor_void::ConnectionInfoBase {
        using _bnet_ConnectionInfo_Server_ctor_void::ConnectionInfoBase::ConnectionInfoBase;
        ~ConnectionInfo();
    };
}

namespace bnet {

// The services the library talks to.
enum class BNetServer {
    Count = 20
};

// src: PDB 1.10.155
// How to reach one server (0xa68 bytes).
typedef _bnet_ConnectionInfo_Server_dtor::ConnectionInfo ConnectionInfo;

void bnet_ConnectionInfo_SetServer_2(const char* apHost, unsigned short ausProtocol, unsigned int auiPort, const char* apPath, ConnectionInfo* apInfo);
void bnet_ConnectionInfo_SetServer_char_u_short_char_bnet_ConnectionInfo_Server(const char* apHost, unsigned short ausProtocol, const char* apPath, ConnectionInfo* apInfo);

// One server as the configuration gives it (0x230 bytes).
struct ServerInfoEntry {
    char acHost[0x110];                     // 0x000
    char acName[0x100];                     // 0x110
    unsigned short usProtocol;              // 0x210
    unsigned int uiPort;                    // 0x214
    bool bHasPort;                          // 0x218
    unsigned char m_219[0x230 - 0x219];
};

// src: PDB 1.10.155
struct ServerInfo {
    unsigned char m_00[0x10];               // 0x00
    ServerInfoEntry kServers[20];           // 0x10
};

// The connection of every server, made from the configuration.
class ServerConnections {
public:
    explicit ServerConnections(const ServerInfo& arInfo);

private:
    ConnectionInfo m_kServers[20];
};

}   // namespace bnet

using namespace bnet;

// src: reasoned name 0x142643e10: makes the connection of every server from the configuration (ConnectionInfo.cpp).
ServerConnections::ServerConnections(const ServerInfo& arInfo)
{
    for (unsigned __int64 i = 0; i < static_cast<unsigned __int64>(BNetServer::Count); ++i) {
        const ServerInfoEntry& kEntry = arInfo.kServers[i];
        BNetServer server = static_cast<BNetServer>(i);
        if (kEntry.bHasPort) {
            unsigned int uiPort = kEntry.uiPort;
            unsigned short usProtocol = kEntry.usProtocol;
#line 200 "src\\network\\ConnectionInfo.cpp"
            assert(static_cast< int >( server ) >= 0 && server < BNetServer::Count);
            ConnectionInfo& kInfo = m_kServers[static_cast<int>(server)];
            FixedWString* pName = &kInfo.m_name;
            pName->AssignChar(kEntry.acName, bnet_impl_StringUtil_CodePointLength_char(kEntry.acName) + 1);
            bnet_ConnectionInfo_SetServer_2(kEntry.acHost, usProtocol, uiPort, string_2, &kInfo);
        } else {
            unsigned short usProtocol = kEntry.usProtocol;
#line 195 "src\\network\\ConnectionInfo.cpp"
            assert(static_cast< int >( server ) >= 0 && server < BNetServer::Count);
            ConnectionInfo& kInfo = m_kServers[static_cast<int>(server)];
            FixedWString* pName = &kInfo.m_name;
            pName->AssignChar(kEntry.acName, bnet_impl_StringUtil_CodePointLength_char(kEntry.acName) + 1);
            bnet_ConnectionInfo_SetServer_char_u_short_char_bnet_ConnectionInfo_Server(kEntry.acHost, usProtocol, string_2, &kInfo);
        }
    }
}
}   // namespace ns_bnet_ConnectionInfo_ctor_bnet_ServerInfo
