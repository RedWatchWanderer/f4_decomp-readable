// Functions of Havok/common/base/system/io/platform/bsd/hkBsdSocket in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <winsock2.h>
#include <windows.h>
#include <cstdint>
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x141a604e0
namespace ns_hkBsdSocket_ctor {
extern uint8_t hkBsdSocket_vftable[];
extern void hkSocket_ctor(void);
extern void hkBsdSocket_createSocket(uint64_t, uint64_t);

uint64_t * hkBsdSocket_ctor(uint64_t *argument1,int64_t argument2)
{
  uint8_t buffer8 [8];

  hkSocket_ctor();
  argument1[8] = argument2;
  *argument1 = reinterpret_cast<uint64_t>(hkBsdSocket_vftable);
  if (argument2 == -1) {
    hkBsdSocket_createSocket((uint64_t)(argument1), (uint64_t)(buffer8));
  }
  return argument1;
}
}   // namespace ns_hkBsdSocket_ctor

// @f4 0x141a60530
namespace ns_hkBsdSocket_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    uint8_t pad18[0x10];
    void* m28; // +0x28
};

extern unsigned char hkBaseObject_vftable[];
extern unsigned char hkBsdSocket_vftable[];
void hkBsdSocket_close(Object*);

void* hkBsdSocket_dtor(Object* apArg1)
{
    apArg1->m0 = hkBsdSocket_vftable;
    hkBsdSocket_close(apArg1);
    apArg1->m28 = hkBaseObject_vftable;
    apArg1->m10 = hkBaseObject_vftable;
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkBsdSocket_dtor

// @f4 0x141a60570
namespace ns_hkBsdSocket_isOk {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
};

struct Object2
{
    unsigned char m0; // +0x0
};


Object2* hkBsdSocket_isOk(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = ((unsigned __int64)apArg1->m40 != -1);
    return apArg2;
}
}   // namespace ns_hkBsdSocket_isOk

// @f4 0x141a60590
namespace ns_hkBsdSocket_close {
extern void* imp_closesocket;

struct SocketHolder {
    uint8_t unk00[0x40];
    uint64_t socket;
};

void hkBsdSocket_close(SocketHolder* self)
{
    uint64_t s = self->socket;
    if (s != (uint64_t)-1) {
        ((void(__stdcall*)(void*))imp_closesocket)((void*)s);
        self->socket = (uint64_t)-1;
    }
}
}   // namespace ns_hkBsdSocket_close

// @f4 0x141a605c0
namespace ns_hkBsdSocket_read {
class hkClass;

struct hkBool
{
    char m_bool;
};

class hkBaseObject
{
public:
    virtual void __first_virtual_table_function__();
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual const hkClass* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    uint32_t m_memSizeAndRefCount;
};

class hkSocket : public hkReferencedObject
{
public:
    virtual hkBool isOk() const = 0;
    virtual void close() = 0;
    virtual int read(void* buf, int nbytes) = 0;
    virtual int write(const void* buf, int nbytes) = 0;

    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

class hkBsdSocket : public hkSocket
{
public:
    virtual hkBool isOk() const;
    virtual void close();
    virtual int read(void* buf, int nbytes);
    virtual int write(const void* buf, int nbytes);

    SOCKET m_socket;
};

// A receive that would block reads nothing; any other failure closes the socket.
// src: PC_PDB_2019 0x141a605c0
int hkBsdSocket::read(void* buf, int nbytes)
{
    if (m_socket != INVALID_SOCKET)
    {
        int n = ::recv(m_socket, static_cast<char*>(buf), nbytes, 0);
        if (n < 1)
        {
            if (WSAGetLastError() != WSAEWOULDBLOCK)
            {
                close();
            }
            return 0;
        }
        return n;
    }
    return 0;
}
}   // namespace ns_hkBsdSocket_read

// @f4 0x141a60610
namespace ns_hkBsdSocket_write {
class hkClass;

struct hkBool
{
    char m_bool;
};

class hkBaseObject
{
public:
    virtual void __first_virtual_table_function__();
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual const hkClass* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    uint32_t m_memSizeAndRefCount;
};

class hkSocket : public hkReferencedObject
{
public:
    virtual hkBool isOk() const = 0;
    virtual void close() = 0;
    virtual int read(void* buf, int nbytes) = 0;
    virtual int write(const void* buf, int nbytes) = 0;

    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

class hkBsdSocket : public hkSocket
{
public:
    virtual hkBool isOk() const;
    virtual void close();
    virtual int read(void* buf, int nbytes);
    virtual int write(const void* buf, int nbytes);

    SOCKET m_socket;
};

// A send that would block writes nothing; any other failure closes the socket.
// src: PC_PDB_2019 0x141a60610
int hkBsdSocket::write(const void* buf, int nbytes)
{
    if (m_socket != INVALID_SOCKET)
    {
        int n = ::send(m_socket, static_cast<const char*>(buf), nbytes, 0);
        if (n < 1)
        {
            if (WSAGetLastError() != WSAEWOULDBLOCK)
            {
                close();
            }
            return 0;
        }
        return n;
    }
    return 0;
}
}   // namespace ns_hkBsdSocket_write

// @f4 0x141a60660
namespace ns_hkBsdSocket_connect {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    signed char m0;
};

struct Object2
{
    unsigned char m0;
};

struct Object3
{
    int m0;
};

struct Object4
{
    uint8_t pad0[0x12];
    short m12;
    uint8_t pad14[0x4];
    Object5* m18;
};

struct Object5
{
    void* m0;
};

struct Object6
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    uint8_t pad8[0x38];
    unsigned long long m40;
};

struct Object7
{
    int m0;
};

struct SockAddrIn
{
    unsigned short sin_family;
    unsigned short sin_port;
    unsigned int sin_addr;
    unsigned int sin_zero0;
    unsigned int sin_zero1;
};

extern "C" void hkString_memSet(void*, int, int);
void hkString_memCpy(void*, void*, int);
extern "C" Object7* hkBsdSocket_createSocket(void*, void*);
Object2* hkIsDigit(void*, int);

extern "C" __declspec(dllimport) unsigned short __stdcall htons(unsigned short);
extern "C" __declspec(dllimport) unsigned int __stdcall inet_addr(const char*);
extern "C" __declspec(dllimport) Object4* __stdcall gethostbyname(const char*);
extern "C" __declspec(dllimport) int __stdcall connect(unsigned long long, void*, int);
extern "C" __declspec(dllimport) int __stdcall WSAGetLastError();

void* hkBsdSocket_connect(Object6* self, Object3* ret, Object* servername, int portNumber)
{
    SockAddrIn server;
    char scratch;
    Object7* cr;
    Object2* rr;
    Object4* host;
    Object5* hp;
    unsigned short port;
    signed char first;
    int cres;
    int cerr;

    hkString_memSet(&server, 0, 0 + 0x10);
    server.sin_family = 2;
    port = htons((unsigned short)portNumber);
    first = servername->m0;
    (&server.sin_port)[0] = port;
    rr = hkIsDigit(&scratch, first);
    if (rr->m0 != 0)
    {
        server.sin_addr = inet_addr((const char*)servername);
    }
    else
    {
        host = gethostbyname((const char*)servername);
        if (host == 0)
        {
            goto tail_p2;
        }
        hp = host->m18;
        hkString_memCpy(&server.sin_addr, hp->m0, host->m12);
    }
    if (self->m40 != ~(unsigned long long)0)
    {
        goto doconnect;
    }
    cr = (Object7*)hkBsdSocket_createSocket(self, &scratch);
    if (cr->m0 != 0)
    {
        ret->m0 = 1;
        return ret;
    }
doconnect:
    cres = connect(self->m40, &server, 0x10);
    if (cres < 0)
    {
        cerr = WSAGetLastError();
        if (cerr == 0x2733)
        {
            ret->m0 = 0;
            return ret;
        }
        self->vf5();
        tail_p2:
        ret->m0 = 1;
    return ret;
}
    (*(decltype(ret->m0)*)((char*)ret + 0x0)) = 0;
    return ret;
}
}   // namespace ns_hkBsdSocket_connect

// @f4 0x141a60760
namespace ns_hkBsdSocket_asyncSelect {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
};

struct Object2
{
    int m0; // +0x0
};

extern "C" __declspec(dllimport) int __stdcall WSAAsyncSelect(void*, void*, int, int);

void* hkBsdSocket_asyncSelect(Object* apArg1, Object2* apArg2, void* apArg3, int apArg4, int apArg5)
{
    if ((WSAAsyncSelect(apArg1->m40, apArg3, apArg4, ((apArg5 & 0xc) * 4) | (apArg5 & 3))) != 0)
    {
        apArg2->m0 = 1;
        return apArg2;
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace ns_hkBsdSocket_asyncSelect

// @f4 0x141a607c0
namespace ns_hkBsdSocket_canRead {
class hkSocket {
public:
    virtual ~hkSocket();
    char m_pad[56];
};

class hkBsdSocket : public hkSocket {
public:
    unsigned __int64 m_socket;

    virtual bool canRead();
};

// src: PC_PDB_2019 0x141a607c0
bool hkBsdSocket::canRead()
{
    if (m_socket != (unsigned __int64)-1) {
        fd_set readFds;
        FD_ZERO(&readFds);
        FD_SET(m_socket, &readFds);

        timeval t;
        t.tv_sec = 0;
        t.tv_usec = 0;

        return select((int)(m_socket + 1), &readFds, NULL, NULL, &t) > 0;
    }

    return false;
}
}   // namespace ns_hkBsdSocket_canRead

// @f4 0x141a60c40
namespace ns_hkBsdSocket_getAddress {
extern void* hkSocket_s_platformGetAddressString;
extern void* imp_getsockname;
extern void* imp_ntohs;

struct SocketInfo
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t socket28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t socket40;
};

void hkBsdSocket_getAddress(SocketInfo* info, void* arg, uint32_t* outPort)
{
    ((void (*)(void*))hkSocket_s_platformGetAddressString)(arg);

    struct sockaddr_in addr;
    int addrLen = 16;
    if (((int (*)(uint64_t, struct sockaddr*, int*))imp_getsockname)(info->socket40, (struct sockaddr*)&addr, &addrLen) != -1)
    {
        uint16_t port = ((uint16_t (*)(uint16_t))imp_ntohs)(*(uint16_t*)((char*)&addr + 2));
        *outPort = port;
    }
}
}   // namespace ns_hkBsdSocket_getAddress

// @f4 0x141a60ca0
namespace ns_hkBsdSocket_setBlocking {
enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult { hkResultEnum m_enum; hkResult() : m_enum(HK_SUCCESS) {} hkResult(hkResultEnum e) : m_enum(e) {} };
struct hkBool { char m_bool; operator bool() const { return m_bool != 0; } };
struct hkSocket { char pad[64]; };
extern "C" __declspec(dllimport) int __stdcall ioctlsocket(unsigned __int64 s, long cmd, unsigned long* argp);

struct hkBsdSocket : hkSocket {
    unsigned __int64 m_socket;
    hkResult setBlocking(hkBool blocking);
};

// src: PC_PDB_2019 0x141a60ca0
hkResult hkBsdSocket::setBlocking(hkBool blocking)
{
    unsigned long iMode = blocking ? 0 : 1;
    int r = ioctlsocket(m_socket, (long)0x8004667e, &iMode);
    return r != 0 ? HK_FAILURE : HK_SUCCESS;
}
}   // namespace ns_hkBsdSocket_setBlocking

// @f4 0x141a60cf0
namespace ns_hkBsdSocket_createSocket {
// src: PC_PDB_2019 0x141a60cf0
class hkSocket {
public:
    virtual ~hkSocket();
    char m_pad[56];
};

class hkBsdSocket : public hkSocket {
public:
    unsigned __int64 m_socket;
protected:
    hkResult createSocket();
};

hkResult hkBsdSocket::createSocket()
{
    void** vt = *(void***)this;
    ((void (__fastcall*)(void*))vt[5])(this);

    OSVERSIONINFOEXW osvi = { sizeof(OSVERSIONINFOEXW), 0, 0, 0, 0, {0}, 0, 0, 0, 0, 0 };

    DWORDLONG mask = 0;
    mask = VerSetConditionMask(mask, VER_MAJORVERSION, VER_GREATER_EQUAL);
    mask = VerSetConditionMask(mask, VER_MINORVERSION, VER_GREATER_EQUAL);
    mask = VerSetConditionMask(mask, VER_SERVICEPACKMAJOR, VER_GREATER_EQUAL);
    osvi.dwMajorVersion = 6;
    osvi.dwMinorVersion = 1;
    osvi.wServicePackMajor = 1;

    bool modern = VerifyVersionInfoW(&osvi,
        VER_MAJORVERSION | VER_MINORVERSION | VER_SERVICEPACKMAJOR, mask);

    DWORD flags = modern ? WSA_FLAG_NO_HANDLE_INHERIT : 0;
    SOCKET s = WSASocketW(AF_INET, SOCK_STREAM, 0, NULL, 0, flags);
    m_socket = (unsigned __int64)s;

    hkResult r;
    if (s == INVALID_SOCKET) { r = HK_FAILURE; }
    else { if (!modern) SetHandleInformation((HANDLE)s, HANDLE_FLAG_INHERIT, 0); r = HK_SUCCESS; }
    return r;
}
}   // namespace ns_hkBsdSocket_createSocket

// @f4 0x141a60e20
namespace ns_hkBsdNetworkInit {
extern "C" {
__declspec(dllimport) int WSAStartup(unsigned short version, void* data);
extern unsigned char g_defaultPlatformInitOnce;
extern const char str_Windows_WSAStartup_failed_with_error[];
extern const char str_System_Io_Platform_Bsd_hkBsdSocket_cpp[];
void hkErrStream_ctor(void* stream, char* buffer, unsigned int capacity);
void hkOstream_operator_shl_char_2(void* stream, const char* text);
int hkError_messageError(unsigned int code, char* buffer, const char* file, int line);
void hkErrStream_dtor(void* stream);
}

void hkBsdNetworkInit()  // src: PC_PDB_2019 0x141a60e20
{
    unsigned char stream[32];
    char assertBuffer[512];
    unsigned char startupData[408];

    if (g_defaultPlatformInitOnce == 0)
    {
        if (WSAStartup(0x202, startupData) == -1)
        {
            hkErrStream_ctor(stream, assertBuffer, 512);
            hkOstream_operator_shl_char_2(stream, str_Windows_WSAStartup_failed_with_error);
            if (hkError_messageError(0x321825f8, assertBuffer, str_System_Io_Platform_Bsd_hkBsdSocket_cpp, 0x53) != 0)
                __debugbreak();
            hkErrStream_dtor(stream);
        }
        g_defaultPlatformInitOnce = 1;
    }
}
}   // namespace ns_hkBsdNetworkInit

// @f4 0x141a60eb0
namespace ns_hkBsdNetworkQuit {
void hkBsdNetworkQuit()
{
}
}   // namespace ns_hkBsdNetworkQuit

// @f4 0x141a60ec0
namespace ns_hkBsdGetAddressString {
extern void* imp_gethostname;

void hkStringBuf_operator_assign_char(void* object, const char* hostname);

void hkBsdGetAddressString(void* object)
{
    char hostname[0x100];
    typedef int (*GethostnameFn)(char*, int);
    ((GethostnameFn)imp_gethostname)(hostname, 0x100);
    hkStringBuf_operator_assign_char(object, hostname);
}
}   // namespace ns_hkBsdGetAddressString

// @f4 0x141a60f00
namespace ns_hkIsDigit {
struct CharClass {
    bool isDigit;
};

CharClass* hkIsDigit(CharClass* self, uint32_t ch)
{
    self->isDigit = (uint32_t)(ch - 0x30) <= 9;
    return self;
}
}   // namespace ns_hkIsDigit

// @f4 0x141a60f10
namespace ns_hkBsdSocket_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkBsdSocket_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkBsdSocket_operator_delete

// @f4 0x141a60f60
namespace ns_hkBsdSocket_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkBsdSocket_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkBsdSocket_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x48 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkBsdSocket_scalar_deleting_dtor

// @f4 0x141a60fc0
namespace ns_IsWindows7SP1OrGreater {
struct OSVERSIONINFOEXW {
    uint32_t dwOSVersionInfoSize;
    uint32_t dwMajorVersion;
    uint32_t dwMinorVersion;
    uint32_t dwBuildNumber;
    uint32_t dwPlatformId;
    uint16_t szCSDVersion[128];
    uint16_t wServicePackMajor;
    uint16_t wServicePackMinor;
    uint16_t wSuiteMask;
    uint8_t wProductType;
    uint8_t wReserved;
};

extern "C" __declspec(dllimport) uint64_t __stdcall VerSetConditionMask(uint64_t, uint32_t, uint8_t);
extern "C" __declspec(dllimport) int __stdcall VerifyVersionInfoW(OSVERSIONINFOEXW*, uint32_t, uint64_t);
extern "C" void* __cdecl memset(void*, int, uint64_t);

bool IsWindows7SP1OrGreater(void)
{
    OSVERSIONINFOEXW osvi;

    *(uint64_t*)((uint8_t*)&osvi + 0x00) = 0x11c;
    *(uint64_t*)((uint8_t*)&osvi + 0x08) = 0;
    *(uint32_t*)((uint8_t*)&osvi + 0x10) = 0;
    *(uint16_t*)((uint8_t*)&osvi + 0x14) = 0;
    memset((uint8_t*)&osvi + 0x16, 0, 0xfe);
    *(uint64_t*)((uint8_t*)&osvi + 0x114) = 0;

    uint64_t mask = 0;
    mask = VerSetConditionMask(mask, 2, 3);
    mask = VerSetConditionMask(mask, 1, 3);
    mask = VerSetConditionMask(mask, 0x20, 3);

    osvi.dwMajorVersion = 6;
    osvi.dwMinorVersion = 1;
    osvi.wServicePackMajor = 1;

    return VerifyVersionInfoW(&osvi, 0x23, mask) != 0;
}
}   // namespace ns_IsWindows7SP1OrGreater

// @f4 0x141a61070
namespace ns_IsWindowsVersionOrGreater {
typedef unsigned long DWORD;
typedef unsigned short WORD;
typedef unsigned char BYTE;
typedef unsigned long long ULONGLONG;
typedef int BOOL;

struct OSVERSIONINFOEXW
{
    DWORD dwOSVersionInfoSize;
    DWORD dwMajorVersion;
    DWORD dwMinorVersion;
    DWORD dwBuildNumber;
    DWORD dwPlatformId;
    wchar_t szCSDVersion[128];
    WORD wServicePackMajor;
    WORD wServicePackMinor;
    WORD wSuiteMask;
    BYTE wProductType;
    BYTE wReserved;
};

extern "C" __declspec(dllimport) ULONGLONG __stdcall VerSetConditionMask(ULONGLONG ConditionMask, DWORD TypeMask, BYTE Condition);
extern "C" __declspec(dllimport) BOOL __stdcall VerifyVersionInfoW(OSVERSIONINFOEXW* lpVersionInformation, DWORD dwTypeMask, ULONGLONG dwlConditionMask);

namespace {
// src: PC_PDB_2019 0x141a61070
bool IsWindowsVersionOrGreater(unsigned short wMajorVersion, unsigned short wMinorVersion, unsigned short wServicePackMajor)
{
    OSVERSIONINFOEXW osvi = { sizeof(osvi), 0, 0, 0, 0, { 0 }, 0, 0 };
    ULONGLONG const dwlConditionMask = VerSetConditionMask(
        VerSetConditionMask(
            VerSetConditionMask(0, 2, 3), 1, 3), 0x20, 3);
    osvi.dwMajorVersion = wMajorVersion;
    osvi.dwMinorVersion = wMinorVersion;
    osvi.wServicePackMajor = wServicePackMajor;
    return VerifyVersionInfoW(&osvi, 0x23, dwlConditionMask) != 0;
}
}
}   // namespace ns_IsWindowsVersionOrGreater
