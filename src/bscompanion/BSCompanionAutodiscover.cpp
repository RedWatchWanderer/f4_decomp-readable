// Functions of bscompanion/BSCompanionAutodiscover in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <cstring>
#include <stdint.h>
#include "BSFixedString.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x141b09d40
namespace ns_BSCompanionAutodiscover_ctor {
extern "C" void* BSCompanionAutodiscover_vftable;
extern "C" void* BSTSingletonSDMBase_pinstanceS_283;
extern "C" void BSUDPSocket_ctor(void* self);
extern "C" void BSCompanionThread_ctor(void* self);

struct BSCompanionAutodiscover {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18[12];
    uint8_t unk78;
};

extern "C" BSCompanionAutodiscover* BSCompanionAutodiscover_ctor(BSCompanionAutodiscover* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 8;
    if (p != nullptr) {
        BSTSingletonSDMBase_pinstanceS_283 = p - 8;
    } else {
        BSTSingletonSDMBase_pinstanceS_283 = nullptr;
    }
    self->vtable = &BSCompanionAutodiscover_vftable;
    BSUDPSocket_ctor(reinterpret_cast<uint8_t*>(self) + 0x10);
    BSCompanionThread_ctor(reinterpret_cast<uint8_t*>(self) + 0x18);
    self->unk78 = 0;
    return self;
}
}   // namespace ns_BSCompanionAutodiscover_ctor

// @f4 0x141b09da0
namespace ns_BSCompanionAutodiscover_dtor {
struct Object;

struct Member18_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x10];
	Member18_Object k18;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_283;
extern void* BSCompanionAutodiscover_vftable[];
unsigned __int64 BSThread_dtor(void*);

void BSCompanionAutodiscover_dtor(Object* apThis)
{
	apThis->pVtable = BSCompanionAutodiscover_vftable;
	unsigned __int64 r0 = BSThread_dtor(&apThis->k18);
	unsigned __int64 v0 = r0;
	BSTSingletonSDMBase_pinstanceS_283 = 0;
}
}   // namespace ns_BSCompanionAutodiscover_dtor

// @f4 0x141b09dd0
namespace ns_BSCompanionAutodiscover_InitSDM {
struct Object
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    uint8_t unk78;
};

extern Object* BSTSingletonSDMBase_pinstanceS_283;
extern Object BSTSingletonSDMOpStaticBuffer_BSCompanionAutodiscover_QBuffer_cBuffer;
extern void* cBuffer_16_BSCompanionAutodiscover;
extern void* cBuffer_24_BSCompanionAutodiscover;
extern uint8_t cBuffer_120;
extern void* BSCompanionAutodiscover_vftable;
extern const char string_1902;

void BSUDPSocket_ctor(void* arg);
void* BSCompanionThread_ctor(uint8_t* arg);
void BSCompanionAutodiscover_sRun();
void BSCompanionThread_Start(void* a, void* b, void* c, const char* name);

void BSCompanionAutodiscover_InitSDM()
{
    Object* obj = BSTSingletonSDMBase_pinstanceS_283;
    if (obj == 0)
    {
        void* vtable = &BSCompanionAutodiscover_vftable;
        obj = &BSTSingletonSDMOpStaticBuffer_BSCompanionAutodiscover_QBuffer_cBuffer;
        void* p80 = &cBuffer_16_BSCompanionAutodiscover;
        BSTSingletonSDMBase_pinstanceS_283 = obj;
        BSTSingletonSDMOpStaticBuffer_BSCompanionAutodiscover_QBuffer_cBuffer.unk00 = vtable;
        BSUDPSocket_ctor(p80);
        BSCompanionThread_ctor((uint8_t*)&cBuffer_24_BSCompanionAutodiscover);
        cBuffer_120 = 0;
        BSTSingletonSDMBase_pinstanceS_283 = obj;
    }
    obj->unk78 = 1;
    BSCompanionThread_Start((char*)obj + 0x18, (void*)&BSCompanionAutodiscover_sRun, obj, &string_1902);
}
}   // namespace ns_BSCompanionAutodiscover_InitSDM

// @f4 0x141b09e50
namespace ns_BSCompanionAutodiscover_KillSDM {
uint64_t BSCompanionThread_Close(uint64_t);
class DispatchInterface_29 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern uint64_t BSTSingletonSDMBase_pinstanceS_283;

uint64_t BSCompanionAutodiscover_KillSDM()
{
    const uint64_t value1 = BSTSingletonSDMBase_pinstanceS_283;
    *reinterpret_cast<uint8_t*>((value1 + 0x18) + 0x60) = 0;
    const uint64_t callResult1 = BSCompanionThread_Close((value1 + 0x18));
    const uint64_t value4 = BSTSingletonSDMBase_pinstanceS_283;
    if (value4 == 0) {
        return callResult1;
    }
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface_29*>(value4)->Invoke(0);
    BSTSingletonSDMBase_pinstanceS_283 = 0;
    return callResult2;
}
}   // namespace ns_BSCompanionAutodiscover_KillSDM

// @f4 0x141b09ea0
namespace ns_BSCompanionAutodiscover_SetIsBusy {
// src: reasoned; the global at 0x145aa46f0 keeps a flag byte at +0x79
struct Manager {
    char unk00[0x79];
    char flag;  // 79
};

extern Manager* BSTSingletonSDMBase_pinstanceS_283;

// src: reasoned; sets the global manager flag byte when the manager exists. Name unknown.
void BSCompanionAutodiscover_SetIsBusy(char value)
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_283;
    if (manager) {
        manager->flag = value;
    }
}
}   // namespace ns_BSCompanionAutodiscover_SetIsBusy

// @f4 0x141b09ec0
namespace ns_BSCompanionAutodiscover_Initialize {
void* BSCompanionThread_Start(void* thread, void* function, void* context, const char* name);
void BSCompanionAutodiscover_sRun();

// src: reasoned layout: the discovery object (thread at +0x18, running flag at +0x78)
struct Discovery {
    char unk00[0x18];
    char thread[0x60];  // 18
    bool running;       // 78
};

// src: a string in the executable ("Auto-discover"); starts the discovery thread. Name unknown.
void* BSCompanionAutodiscover_Initialize(Discovery* discovery)
{
    discovery->running = true;
    return BSCompanionThread_Start(discovery->thread, (void*)BSCompanionAutodiscover_sRun, discovery, "Auto-discover");
}
}   // namespace ns_BSCompanionAutodiscover_Initialize

// @f4 0x141b09ef0
namespace ns_BSCompanionAutodiscover_Shutdown {
void BSCompanionThread_Close(void* thread);

// src: reasoned layout: the discovery object (thread at +0x18, running flag at +0x78)
struct Discovery {
    char unk00[0x18];
    char thread[0x60];  // 18
    bool running;       // 78
};

// src: reasoned; clears the running flag and stops the discovery thread. Name unknown.
void BSCompanionAutodiscover_Shutdown(Discovery* discovery)
{
    discovery->running = false;
    BSCompanionThread_Close(discovery->thread);
}
}   // namespace ns_BSCompanionAutodiscover_Shutdown

// @f4 0x141b09f10
namespace ns_BSCompanionAutodiscover_WaitForRequest {
struct Message {
    uint64_t data[2];
};

extern uint32_t BSSocketError_NONE;  // the message that is always handled
extern uint32_t BSSocketError_WOULDBLOCK;  // ignored messages
extern uint32_t BSSocketError_TIMEDOUT;
extern uint32_t BSSocketError_CONNRESET;

// Wait for the next message on a queue; returns the message id.
uint32_t* BSUDPSocket_Receive(void* queue, uint32_t* key, void* buffer, uint32_t bufferSize, uint64_t* timeout, Message* message);

struct MessageThread {
    void* vftable;     // 00
    char pad08[8];
    char queue[0x68];  // 10
    bool running;      // 78

    void BSCompanionAutodiscover_WaitForRequest();
};
// Handle one message.
void BSCompanionAutodiscover_RespondToRequest(MessageThread* thread, Message* message);

// Wait for the next message, skipping the ignored ones, and handle it while the thread runs.
void MessageThread::BSCompanionAutodiscover_WaitForRequest()
{
    uint32_t key;
    uint64_t timeout = 0;
    for (;;)
    {
        char buffer[0x80];
        Message message;
        uint32_t id = *BSUDPSocket_Receive(queue, &key, buffer, sizeof(buffer), &timeout, &message);
        if (!running)
        {
            return;
        }
        if (BSSocketError_NONE != id && (BSSocketError_WOULDBLOCK == id || BSSocketError_TIMEDOUT == id || BSSocketError_CONNRESET == id))
        {
            continue;
        }
        if (running)
        {
            BSCompanionAutodiscover_RespondToRequest(this, &message);
        }
        return;
    }
}
}   // namespace ns_BSCompanionAutodiscover_WaitForRequest

// @f4 0x141b09fc0
namespace ns_BSCompanionAutodiscover_RespondToRequest {
// src: PDB 1.10.155 - the reply is built as a JSON object and written to a string
struct JsonValue
{
    unsigned __int64 data[5];
};

struct JsonWriter;

// src: PDB 1.10.155
struct JsonStyledWriter
{
    void* vtable;
    unsigned __int64 data[13];
};

// src: PDB 1.10.155
struct sockaddr_in
{
    unsigned short sin_family;
    unsigned short sin_port;
    unsigned int sin_addr;
    char sin_zero[8];
};

// src: PDB 1.10.155
struct BSSocketError
{
    int PlatformCode;
};

extern BSFixedString BSCompanionAutodiscover_IS_BUSY_KEY;   // IS_BUSY_KEY  // src: PDB 1.10.155
extern BSFixedString BSCompanionAutodiscover_MACHINE_TYPE_KEY;   // MACHINE_TYPE_KEY  // src: PDB 1.10.155
extern const char string_1903[];    // "PC"
extern unsigned char MemoryManager_Instance_cbuffer[]; // MemoryManager buffer  // src: PDB 1.10.155
extern unsigned MemoryManager_Instance_uiinitFence;        // MemoryManager init fence  // src: PDB 1.10.155

extern "C" void* Json_Value_ctor_Json_ValueType(void* value, int type);
extern "C" void* Json_Value_ctor_bool(void* value, bool valueBool);
extern "C" void* Json_Value_ctor_char(void* value, const char* text);
extern "C" void* Json_Value_operator_index_jsoncpp_2(void* value, const char* key);
extern "C" void* Json_Value_operator_assign(void* destination, void* source);
extern "C" void Json_Value_dtor(void* value);
extern "C" void* Json_StyledWriter_ctor(void* writer);
extern "C" void Json_StyledWriter_dtor(void* writer);
extern "C" const char* BSFixedString_QString(const void* key);
extern "C" void MemoryManager_Deallocate(void* manager, void* block, bool clear);
extern "C" void MemoryManager_UpdateInitState(void* buffer, unsigned* fence);
extern "C" void BSUDPSocket_Send(const void* socket, void* error, const char* data, int length, sockaddr_in address);

// Short replies live inline; long ones come from the game heap.
struct ReplyString
{
    union
    {
        char buffer[16];
        char* ptr;
    };
    unsigned __int64 length;
    unsigned __int64 capacity;
};

// src: PDB 1.10.155
struct BSUDPSocket
{
    void* vtable;
};

// src: PDB 1.10.155
class BSCompanionAutodiscover
{
public:
    void RespondToRequest(const sockaddr_in& clientAddr) const; // src: PC_PDB_2019 0x141b09fc0

private:
    char reserved0[0x10];
    BSUDPSocket Socket;
    char reserved1[0x60];
    bool bShouldRun;
    bool bIsBusy;
};

void BSCompanionAutodiscover::RespondToRequest(const sockaddr_in& clientAddr) const
{
    JsonValue jsonReply;
    ReplyString reply;
    JsonValue busyValue;
    JsonValue machineValue;
    sockaddr_in remoteAddr;
    JsonStyledWriter writer;
    BSSocketError error;

    Json_Value_ctor_Json_ValueType(&jsonReply, 0);
    bool isBusy = bIsBusy;
    const char* busyKey = BSFixedString_QString(&BSCompanionAutodiscover_IS_BUSY_KEY);
    void* busy = Json_Value_ctor_bool(&busyValue, isBusy);
    Json_Value_operator_assign(Json_Value_operator_index_jsoncpp_2(&jsonReply, busyKey), busy);

    const char* machineKey = BSFixedString_QString(&BSCompanionAutodiscover_MACHINE_TYPE_KEY);
    void* machine = Json_Value_ctor_char(&machineValue, string_1903);
    Json_Value_operator_assign(Json_Value_operator_index_jsoncpp_2(&jsonReply, machineKey), machine);

    void* writerThis = Json_StyledWriter_ctor(&writer);
    void* vtable = *reinterpret_cast<void**>(writerThis);
    typedef void (__fastcall *WriteFn)(void*, char*, const void*);
    WriteFn writeFn = (reinterpret_cast<WriteFn*>(vtable))[1];
    writeFn(writerThis, reply.buffer, &jsonReply);
    Json_StyledWriter_dtor(&writer);

    remoteAddr = clientAddr;
    char* data = reply.capacity >= 16 ? reply.ptr : reply.buffer;
    BSUDPSocket_Send(&Socket, &error, data, static_cast<int>(reply.length), remoteAddr);

    if (reply.capacity >= 16)
    {
        char* block = reply.ptr;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, block, false);
    }
    reply.capacity = 15;
    reply.length = 0;
    reply.buffer[0] = 0;

    Json_Value_dtor(&jsonReply);
}
}   // namespace ns_BSCompanionAutodiscover_RespondToRequest

// @f4 0x142bfd130
namespace ns_atexit_BSCompanionAutodiscover_IS_BUSY_KEY {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSCompanionAutodiscover_IS_BUSY_KEY;
void BSFixedString_dtor(void *object);

void atexit_BSCompanionAutodiscover_IS_BUSY_KEY() { BSFixedString_dtor(&BSCompanionAutodiscover_IS_BUSY_KEY); }
}   // namespace ns_atexit_BSCompanionAutodiscover_IS_BUSY_KEY

// @f4 0x142bfd140
namespace ns_atexit_BSCompanionAutodiscover_MACHINE_TYPE_KEY {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSCompanionAutodiscover_MACHINE_TYPE_KEY;
void BSFixedString_dtor(void *object);

void atexit_BSCompanionAutodiscover_MACHINE_TYPE_KEY() { BSFixedString_dtor(&BSCompanionAutodiscover_MACHINE_TYPE_KEY); }
}   // namespace ns_atexit_BSCompanionAutodiscover_MACHINE_TYPE_KEY
