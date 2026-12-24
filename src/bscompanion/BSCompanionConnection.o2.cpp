// Functions of bscompanion/BSCompanionConnection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <winsock2.h>
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include <functional>
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include <new>
#include <utility>
#include <intrin.h>
#include <windows.h>

// @f4 0x141b0ab70
namespace ns_BSCompanionConnection_ctor {
extern "C" __declspec(dllimport) void* __stdcall CreateSemaphoreA(void* apAttributes, long aiInitialCount,
                                                                  long aiMaximumCount, const char* apName);

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int32_t* apState);
void* MemoryManager_Allocate(MemoryManager* apManager, size_t auiSize, uint32_t auiAlignment, bool abAligned);

inline void* GameHeapAllocate(size_t auiSize)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiSize, 0, false);
}

extern SettingT<INISettingCollection> iReceiveBufferInitialSize;
extern const float BSByteBuffer_EXPAND_BY_MIN_REQUIRED;
extern const BSFixedString BSByteBuffer_DEFAULT_NAME;

// A spin lock that starts out unowned.
struct BSSpinLockInit : public BSSpinLock {
    BSSpinLockInit()
    {
        owningThread = 0;
        lockCount = 0;
    }
};

class BSPrecisionTimer {
public:
    BSPrecisionTimer() : iStartTime(0), iLastTime(0) {}

    __int64 iStartTime;
    __int64 iLastTime;
};

class BSSemaphore {
public:
    BSSemaphore() : hSemaphore(CreateSemaphoreA(0, 0, 0x400, 0)) {}

    void* hSemaphore;
};

template <class T>
class BSTList {
public:
    BSTList() : pHead(0) {}

    void* pHead;
};

class BSByteBuffer {
public:
    BSByteBuffer(unsigned __int64 auiInitialSize, float afGrowFactor, const BSFixedString& arName);

    uint64_t unk00[6];
};

// The interface of a stored callable, in the order the standard library lays it out.
class ReceiveCallbackBase {
public:
    virtual ReceiveCallbackBase* Copy(void* apWhere) = 0;
    virtual ReceiveCallbackBase* Move(void* apWhere) = 0;
    virtual void Call(unsigned char*& arData, unsigned __int64& arSize, unsigned __int64& arConsumed) = 0;
    virtual const void* TargetType() const = 0;
    virtual void DeleteThis(bool abDeallocate) = 0;
};

class BSCompanionConnection;

// The dispatch table of the callable that forwards received bytes to its connection.
extern const void* std_Func_impl_vftable_158[];

struct ReceiveCoreCallable {
    explicit ReceiveCoreCallable(BSCompanionConnection* apOwner) : pOwner(apOwner) {}

    BSCompanionConnection* pOwner;
};

// The start of every stored callable: its dispatch table.
struct ReceiveCoreImplementationBase {
    ReceiveCoreImplementationBase() : pDispatch(std_Func_impl_vftable_158) {}

    const void* pDispatch;
};

// Holds the callable object itself.
template <class Callable>
struct ReceiveCallableObject {
    template <class Other>
    ReceiveCallableObject(Other&& arValue) : Object(std::forward<Other>(arValue)) {}

    Callable Object;
};

struct ReceiveCoreImplementation : ReceiveCoreImplementationBase {
    explicit ReceiveCoreImplementation(ReceiveCoreCallable&& arCallable)
        : Callee(std::forward<ReceiveCoreCallable>(arCallable))
    {
    }

    ReceiveCallableObject<ReceiveCoreCallable> Callee;
};
// Type-erased receive callback with room for a small callable in place.
class ReceiveFunction {
public:
    ReceiveFunction() : pImplementation(0) {}

    template <class Callable>
    ReceiveFunction& operator=(Callable&& arCallable)
    {
        Tidy();
        Reset(std::forward<Callable>(arCallable));
        return *this;
    }

private:
    bool IsLocal() const { return static_cast<const void*>(pImplementation) == static_cast<const void*>(&Space); }

    void Tidy()
    {
        if (pImplementation) {
            pImplementation->DeleteThis(!IsLocal());
            pImplementation = 0;
        }
    }

    void Reset(ReceiveCoreCallable&& arCallable)
    {
        void* pWhere = &Space;
        ReceiveCoreImplementation* pNew = ::new (pWhere) ReceiveCoreImplementation(std::forward<ReceiveCoreCallable>(arCallable));
        pImplementation = reinterpret_cast<ReceiveCallbackBase*>(pNew);
    }

    uint64_t Space[3];
    ReceiveCallbackBase* pImplementation;
};

namespace Json {
class Value;
}

class BSCompanionConnection {
public:
    struct BSCompanionMessage;

    BSCompanionConnection();
    virtual ~BSCompanionConnection();

    BSPrecisionTimer KeepAliveReceiveTimer;
    BSSpinLockInit SendQueueLock;
    BSTList<BSCompanionMessage> SendQueue;
    BSSpinLockInit ReceptionQueueLock;
    BSTList<Json::Value> ReceptionQueue;
    BSSemaphore SendSemaphore;
    unsigned char* pSendMessageHeader;
    BSByteBuffer ReceiveBuffer;
    ReceiveFunction ReceiveCoreFunc;
};

// src: PC_PDB_2019 0x141b0ab70
BSCompanionConnection::BSCompanionConnection()
    : ReceiveBuffer(iReceiveBufferInitialSize.uValue.u, BSByteBuffer_EXPAND_BY_MIN_REQUIRED, BSByteBuffer_DEFAULT_NAME)
{
    pSendMessageHeader = static_cast<unsigned char*>(GameHeapAllocate(5));
    ReceiveCoreFunc = ReceiveCoreCallable(this);
}
}   // namespace ns_BSCompanionConnection_ctor

// @f4 0x141b0ac70
namespace ns_BSCompanionConnection_dtor {
// BSCompanionConnection vftable  // src: PDB 1.10.155
extern "C" const unsigned char BSCompanionConnection_vftable[];
// MemoryManager::cbuffer  // src: PDB 1.10.155
extern "C" unsigned char MemoryManager_Instance_cbuffer[];
// MemoryManager::uiinitFence  // src: PDB 1.10.155
extern "C" unsigned int MemoryManager_Instance_uiinitFence;

// MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern "C" void MemoryManager_UpdateInitState(void* cbuffer, unsigned int* fence);
// MemoryManager::Deallocate  // src: PDB 1.10.155
extern "C" void MemoryManager_Deallocate(void* cbuffer, void* memory, bool zero);
// BSByteBuffer::~BSByteBuffer  // src: PDB 1.10.155
extern "C" void BSByteBuffer_dtor(void* buffer);
// Json::Value::~Value  // src: PDB 1.10.155
extern "C" void Json_Value_dtor(void* value);

extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* hSemaphore, int count, void* previous);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);

struct BSSemaphore  // src: PDB 1.10.155
{
    void* hSemaphore;
};

struct BSPrecisionTimer  // src: PDB 1.10.155
{
    __int64 iStartTime;
    __int64 iTargetTime;
};

struct BSByteBuffer  // src: PDB 1.10.155
{
    unsigned char opaque[0x30];
};

struct BSCompanionMessage  // src: PDB 1.10.155
{
    unsigned char* pData;
    unsigned __int64 Length;
    signed char Type;
    bool DeleteOnConsume;
};

struct MessageNode  // src: PDB 1.10.155
{
    MessageNode* pNext;
    MessageNode* pPrev;
    BSCompanionMessage Data;
};

struct JsonNode  // src: PDB 1.10.155
{
    JsonNode* pNext;
    JsonNode* pPrev;
    unsigned char Data[0x10];
};

struct CallbackVtbl  // src: PDB 1.10.155
{
    void* copied[4];
    void (*DeleteThis)(void* impl, bool local);
};

struct StoredCallback  // src: PDB 1.10.155
{
    unsigned char opaque[0x18];
    void* _Impl;
};

struct MessageList  // src: PDB 1.10.155
{
    MessageNode* pList;
};

struct JsonList  // src: PDB 1.10.155
{
    JsonNode* pList;
};

struct BSCompanionConnection  // src: PDB 1.10.155
{
    const unsigned char* __vftable;          // 0x00
    BSPrecisionTimer KeepAliveReceiveTimer;  // 0x08
    BSSpinLock SendQueueLock;                // 0x18
    MessageList SendQueue;                   // 0x20
    BSSpinLock ReceptionQueueLock;           // 0x28
    JsonList ReceptionQueue;                 // 0x30
    BSSemaphore SendSemaphore;               // 0x38
    unsigned char* pSendMessageHeader;       // 0x40
    BSByteBuffer ReceiveBuffer;              // 0x48
    StoredCallback ReceiveCoreFunc;          // 0x78

    ~BSCompanionConnection();
};

// First node of a list, or null when the list has no sentinel.  // src: PDB 1.10.155
static inline MessageNode* ListFirst(MessageList* list)
{
    if (list->pList != nullptr)
        return list->pList->pNext;
    return nullptr;
}

// BSCompanionConnection::~BSCompanionConnection  // src: PDB 1.10.155
BSCompanionConnection::~BSCompanionConnection()
{
    BSCompanionConnection* self = this;
    self->__vftable = BSCompanionConnection_vftable;
    ReleaseSemaphore(self->SendSemaphore.hSemaphore, 1, nullptr);

    // Free the payload of every sent message that owns its data.
    unsigned char* pData;
    MessageNode* sendList = self->SendQueue.pList;
    MessageNode* node = ListFirst(&self->SendQueue);
    if (node != sendList)
    {
        do
        {
            if (node->Data.DeleteOnConsume)
            {
                pData = node->Data.pData;
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pData, false);
            }
            node = node->pNext;
        } while (node != self->SendQueue.pList);
    }

    unsigned char* header = self->pSendMessageHeader;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, header, false);

    // Release the stored receive callback.
    StoredCallback* callback = &self->ReceiveCoreFunc;
    void* impl = callback->_Impl;
    if (impl != nullptr)
    {
        CallbackVtbl* vtbl = *(CallbackVtbl**)impl;
        bool local = (impl != (void*)callback);
        vtbl->DeleteThis(impl, local);
        callback->_Impl = nullptr;
    }
    impl = callback->_Impl;
    if (impl != nullptr)
    {
        CallbackVtbl* vtbl = *(CallbackVtbl**)impl;
        bool local = (impl != (void*)callback);
        vtbl->DeleteThis(impl, local);
        callback->_Impl = nullptr;
    }

    BSByteBuffer_dtor(&self->ReceiveBuffer);
    CloseHandle(self->SendSemaphore.hSemaphore);

    // Destroy the received JSON values and free their nodes.
    JsonNode* receiveList = self->ReceptionQueue.pList;
    if (receiveList != nullptr)
    {
        JsonNode* receiveNode = receiveList->pNext;
        if (receiveNode != receiveList)
        {
            JsonNode* next;
            do
            {
                next = receiveNode->pNext;
                Json_Value_dtor(&receiveNode->Data);
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, receiveNode, false);
                receiveNode = next;
            } while (next != self->ReceptionQueue.pList);
        }
        self->ReceptionQueue.pList->pPrev = self->ReceptionQueue.pList;
        self->ReceptionQueue.pList->pNext = self->ReceptionQueue.pList;
        JsonNode* receiveHead = self->ReceptionQueue.pList;
        if (receiveHead != nullptr)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, receiveHead, false);
            self->ReceptionQueue.pList = nullptr;
        }
    }

    // Free the send queue nodes and its sentinel.
    MessageNode* sendHeadList = self->SendQueue.pList;
    if (sendHeadList != nullptr)
    {
        MessageNode* sendNode = sendHeadList->pNext;
        if (sendNode != sendHeadList)
        {
            MessageNode* next;
            do
            {
                next = sendNode->pNext;
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, sendNode, false);
                sendNode = next;
            } while (next != self->SendQueue.pList);
        }
        self->SendQueue.pList->pPrev = self->SendQueue.pList;
        self->SendQueue.pList->pNext = self->SendQueue.pList;
        MessageNode* sendHead = self->SendQueue.pList;
        if (sendHead != nullptr)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, sendHead, false);
            self->SendQueue.pList = nullptr;
        }
    }
}
}   // namespace ns_BSCompanionConnection_dtor

// @f4 0x141b0aee0
namespace ns_BSCompanionConnection_End {
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* semaphore, long count, long* previous);

// src: reasoned layout: a semaphore handle at +0x38
struct Object {
    char unk00[0x38];
    void* semaphore;  // 38
};

// src: Windows import (ReleaseSemaphore); releases the semaphore once. Name unknown.
int BSCompanionConnection_End(const Object* object)
{
    return ReleaseSemaphore(object->semaphore, 1, 0);
}
}   // namespace ns_BSCompanionConnection_End

// @f4 0x141b0af00
namespace ns_BSCompanionConnection_ReceiveRoutine {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

extern float fKeepAliveReceiveTimeoutMs_uValue_str;
extern float BSPrecisionTimer_fFrequencyMS;

struct BSPrecisionTimer
{
    static long long GetTimer();
};

struct SpinCount { unsigned int count; };

class BSCompanionConnection
{
public:
    virtual void Unk00();
    virtual bool IsRunning();
    virtual void OnTimeout();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual bool IsConnected();

    void ReceiveRoutine();

private:
    void Receive();

public:

    long long startTime;
    long long timeout;
};

// src: PC_PDB_2019 0x141b0af00
void BSCompanionConnection::ReceiveRoutine()
{
    float scale = fKeepAliveReceiveTimeoutMs_uValue_str;
    startTime = BSPrecisionTimer::GetTimer();
    timeout = static_cast<long long>(BSPrecisionTimer_fFrequencyMS * scale);
    SpinCount spins = { 0 };
    while (IsRunning())
    {
        Receive();
        if (spins.count < 10000)
        {
            ++spins.count;
            Sleep(0);
        }
        else
            Sleep(1);
        if (IsConnected())
        {
            if (BSPrecisionTimer::GetTimer() - startTime > timeout)
                OnTimeout();
        }
    }
}
}   // namespace ns_BSCompanionConnection_ReceiveRoutine

// @f4 0x141b0afb0
namespace ns_BSCompanionConnection_SendRoutine {
// src: PC_PDB_2019 0x141b0afb0

extern int iKeepAliveSendDelayMs_uValue_str;

extern "C" void* const imp_WaitForSingleObject;   // WaitForSingleObject
extern "C" void* const imp_GetCurrentThreadId;   // GetCurrentThreadId
extern "C" void* const imp_Sleep;   // Sleep
extern "C" void* const imp_memcpy_s;   // memcpy_s

typedef uint32_t (__stdcall *WaitForSingleObject_fn)(void*, uint32_t);
typedef uint32_t (__stdcall *GetCurrentThreadId_fn)();
typedef void (__stdcall *Sleep_fn)(uint32_t);
typedef int (__cdecl *memcpy_s_fn)(void*, size_t, const void*, size_t);

namespace MemoryManager {
class AutoScrapBuffer {
public:
    AutoScrapBuffer(uint64_t size, uint64_t capacity);
    ~AutoScrapBuffer() throw();
    unsigned char* data;
};
}

struct SpinCounter { uint32_t value; };

class BSCompanionConnection {
public:
    virtual ~BSCompanionConnection();
    virtual bool HasWork();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Post(unsigned char* data, uint64_t size);
    virtual void Unk30();
    virtual bool Ready();
    void SendRoutine() throw();

private:
    void Send();

    uint8_t pad08[0x10];
    BSSpinLock SendQueueLock;
    void* SendQueue;
    uint8_t pad28[0x10];
    void* SendSemaphore;
    uint8_t pad40[0x68];
};

void BSCompanionConnection::SendRoutine() throw()
{
    while (HasWork())
    {
        Send();

        uint32_t timeout = 0xffffffffu;
        if (iKeepAliveSendDelayMs_uValue_str != -1)
            timeout = static_cast<uint32_t>(iKeepAliveSendDelayMs_uValue_str);
        ((WaitForSingleObject_fn)imp_WaitForSingleObject)(SendSemaphore, timeout);

        if (Ready())
        {
            uint32_t threadId = ((GetCurrentThreadId_fn)imp_GetCurrentThreadId)();
            if (SendQueueLock.owningThread == threadId)
            {
                _InterlockedIncrement(&SendQueueLock.lockCount);
            }
            else
            {
                SpinCounter spins = { 0 };
                const uint32_t owner = 1;
                while (_InterlockedCompareExchange(&SendQueueLock.lockCount, owner, 0) != 0)
                {
                    if (spins.value < 10000)
                    {
                        ++spins.value;
                        ((Sleep_fn)imp_Sleep)(0);
                    }
                    else
                        ((Sleep_fn)imp_Sleep)(owner);
                }
                SendQueueLock.owningThread = threadId;
                _mm_mfence();
            }

            void* head = SendQueue;
            bool notify;
            if (head != 0 && *((void**)head) != head)
                notify = false;
            else
                notify = true;

            SendQueueLock.Unlock();

            if (notify)
            {
                MemoryManager::AutoScrapBuffer buffer(5, 8);
                unsigned char* data = buffer.data;
                data[4] = 0;
                { uint32_t zero = 0;
                  ((memcpy_s_fn)imp_memcpy_s)(data, 5, &zero, 4); }
                Post(data, 5);
            }
        }
    }
}
}   // namespace ns_BSCompanionConnection_SendRoutine
