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
#include <emmintrin.h>
#include <type_traits>
#include <atomic>
#include <vector>
#include <memory>
#include "shared/CopyableBlock.h"
#include "shared/BSSemaphore.h"
#include "shared/BSPrecisionTimer.h"
#include "types/BSByteBuffer.h"
#include "enums/Json.h"

// @f4 0x141b0ab70  bscompanion/BSCompanionConnection.cpp:38
namespace ns_BSCompanionConnection_ctor {
extern "C" __declspec(dllimport) void* __stdcall CreateSemaphoreA(void* apAttributes, long aiInitialCount,
                                                                  long aiMaximumCount, const char* apName);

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
    BSPrecisionTimer() : iStartTime(0), iTargetTime(0) {}

    __int64 iStartTime;
    __int64 iTargetTime;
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
extern const void* std_Func_impl_vftable_uchar[];

struct ReceiveCoreCallable {
    explicit ReceiveCoreCallable(BSCompanionConnection* apOwner) : pOwner(apOwner) {}

    BSCompanionConnection* pOwner;
};

// The start of every stored callable: its dispatch table.
struct ReceiveCoreImplementationBase {
    ReceiveCoreImplementationBase() : pDispatch(std_Func_impl_vftable_uchar) {}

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
class std_function {
public:
    std_function() : _Impl(0) {}

    template <class Callable>
    std_function& operator=(Callable&& arCallable)
    {
        Tidy();
        Reset(std::forward<Callable>(arCallable));
        return *this;
    }

private:
    bool IsLocal() const { return _Impl == static_cast<const void*>(&_Space); }

    void Tidy()
    {
        if (_Impl) {
            _Impl->DeleteThis(!IsLocal());
            _Impl = 0;
        }
    }

    void Reset(ReceiveCoreCallable&& arCallable)
    {
        void* pWhere = &_Space;
        ReceiveCoreImplementation* pNew = ::new (pWhere) ReceiveCoreImplementation(std::forward<ReceiveCoreCallable>(arCallable));
        _Impl = reinterpret_cast<ReceiveCallbackBase*>(pNew);
    }

    uint64_t _Space[3];
    ReceiveCallbackBase* _Impl;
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
    std_function ReceiveCoreFunc;
};

// src: PC_PDB_2019 0x141b0ab70
BSCompanionConnection::BSCompanionConnection()
    : ReceiveBuffer(iReceiveBufferInitialSize.uValue.u, BSByteBuffer_EXPAND_BY_MIN_REQUIRED, BSByteBuffer_DEFAULT_NAME)
{
    pSendMessageHeader = static_cast<unsigned char*>(GameHeapAllocate(5));
    ReceiveCoreFunc = ReceiveCoreCallable(this);
}
}   // namespace ns_BSCompanionConnection_ctor

// @f4 0x141b0ac70  bscompanion/BSCompanionConnection.cpp:52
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

struct BSTListNode_BSCompanionConnection_BSCompanionMessage  // src: PDB 1.10.155
{
    BSTListNode_BSCompanionConnection_BSCompanionMessage* pNext;
    BSTListNode_BSCompanionConnection_BSCompanionMessage* pPrev;
    BSCompanionMessage Data;
};

struct BSTListNode_Json_Value  // src: PDB 1.10.155
{
    BSTListNode_Json_Value* pNext;
    BSTListNode_Json_Value* pPrev;
    unsigned char Data[0x10];
};

struct CallbackVtbl  // src: PDB 1.10.155
{
    void* copied[4];
    void (*_Delete_this)(void* impl, bool local);
};

struct std_function  // src: PDB 1.10.155
{
    unsigned char _Space[0x18];
    void* _Impl;
};

struct BSTList  // src: PDB 1.10.155
{
    BSTListNode_BSCompanionConnection_BSCompanionMessage* pList;
};

struct BSTList_Json_Value_BSTListHeapAllocator  // src: PDB 1.10.155
{
    BSTListNode_Json_Value* pList;
};

struct BSCompanionConnection  // src: PDB 1.10.155
{
    const unsigned char* __vftable;          // 0x00
    BSPrecisionTimer KeepAliveReceiveTimer;  // 0x08
    BSSpinLock SendQueueLock;                // 0x18
    BSTList SendQueue;                   // 0x20
    BSSpinLock ReceptionQueueLock;           // 0x28
    BSTList_Json_Value_BSTListHeapAllocator ReceptionQueue;                 // 0x30
    BSSemaphore SendSemaphore;               // 0x38
    unsigned char* pSendMessageHeader;       // 0x40
    BSByteBuffer ReceiveBuffer;              // 0x48
    std_function ReceiveCoreFunc;          // 0x78

    ~BSCompanionConnection();
};

// First node of a list, or null when the list has no sentinel.  // src: PDB 1.10.155
static inline BSTListNode_BSCompanionConnection_BSCompanionMessage* ListFirst(BSTList* list)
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
    BSTListNode_BSCompanionConnection_BSCompanionMessage* sendList = self->SendQueue.pList;
    BSTListNode_BSCompanionConnection_BSCompanionMessage* node = ListFirst(&self->SendQueue);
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
    std_function* callback = &self->ReceiveCoreFunc;
    void* impl = callback->_Impl;
    if (impl != nullptr)
    {
        CallbackVtbl* vtbl = *(CallbackVtbl**)impl;
        bool local = (impl != callback);
        vtbl->_Delete_this(impl, local);
        callback->_Impl = nullptr;
    }
    impl = callback->_Impl;
    if (impl != nullptr)
    {
        CallbackVtbl* vtbl = *(CallbackVtbl**)impl;
        bool local = (impl != callback);
        vtbl->_Delete_this(impl, local);
        callback->_Impl = nullptr;
    }

    BSByteBuffer_dtor(&self->ReceiveBuffer);
    CloseHandle(self->SendSemaphore.hSemaphore);

    // Destroy the received JSON values and free their nodes.
    BSTListNode_Json_Value* receiveList = self->ReceptionQueue.pList;
    if (receiveList != nullptr)
    {
        BSTListNode_Json_Value* receiveNode = receiveList->pNext;
        if (receiveNode != receiveList)
        {
            BSTListNode_Json_Value* next;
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
        BSTListNode_Json_Value* receiveHead = self->ReceptionQueue.pList;
        if (receiveHead != nullptr)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, receiveHead, false);
            self->ReceptionQueue.pList = nullptr;
        }
    }

    // Free the send queue nodes and its sentinel.
    BSTListNode_BSCompanionConnection_BSCompanionMessage* sendHeadList = self->SendQueue.pList;
    if (sendHeadList != nullptr)
    {
        BSTListNode_BSCompanionConnection_BSCompanionMessage* sendNode = sendHeadList->pNext;
        if (sendNode != sendHeadList)
        {
            BSTListNode_BSCompanionConnection_BSCompanionMessage* next;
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
        BSTListNode_BSCompanionConnection_BSCompanionMessage* sendHead = self->SendQueue.pList;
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

// @f4 0x141b0aee0  bscompanion/BSCompanionConnection.cpp:72
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* semaphore, long count, long* previous);

// src: reasoned layout: a semaphore handle at +0x38
struct BSCompanionConnection {
    char unk00[0x38];
    void* SendSemaphore;  // 38
    int End() const;
};

// src: Windows import (ReleaseSemaphore); releases the semaphore once. Name unknown.
int BSCompanionConnection::End() const
{
    return ReleaseSemaphore(SendSemaphore, 1, 0);
}

// @f4 0x141b0af00  bscompanion/BSCompanionConnection.cpp:81
namespace ns_BSCompanionConnection_ReceiveRoutine {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

extern float fKeepAliveReceiveTimeoutMs_uValue_str;
extern float BSPrecisionTimer_fFrequencyMS;

struct BSPrecisionTimer
{
    static long long GetTimer();
};

struct BSSafeSleep { unsigned int uiCounter; };

class BSCompanionConnection
{
public:
    virtual void Unk00();
    virtual bool IsRunning();
    virtual void OnTimeout();
    virtual void RegisterOnDisconnect();
    virtual void UnregisterOnDisconnect();
    virtual void SendCore();
    virtual void ReceiveCore();
    virtual bool IsConnected();

    void ReceiveRoutine();

private:
    void Receive();

public:

    long long KeepAliveReceiveTimer_iStartTime;
    long long KeepAliveReceiveTimer_iTargetTime;
};

// src: PC_PDB_2019 0x141b0af00
void BSCompanionConnection::ReceiveRoutine()
{
    float scale = fKeepAliveReceiveTimeoutMs_uValue_str;
    KeepAliveReceiveTimer_iStartTime = BSPrecisionTimer::GetTimer();
    KeepAliveReceiveTimer_iTargetTime = static_cast<long long>(BSPrecisionTimer_fFrequencyMS * scale);
    BSSafeSleep sleeper = { 0 };
    while (IsRunning())
    {
        Receive();
        if (sleeper.uiCounter < 10000)
        {
            ++sleeper.uiCounter;
            Sleep(0);
        }
        else
            Sleep(1);
        if (IsConnected())
        {
            if (BSPrecisionTimer::GetTimer() - KeepAliveReceiveTimer_iStartTime > KeepAliveReceiveTimer_iTargetTime)
                OnTimeout();
        }
    }
}
}   // namespace ns_BSCompanionConnection_ReceiveRoutine

// @f4 0x141b0afb0  bscompanion/BSCompanionConnection.cpp:106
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
    virtual void Disconnect();
    virtual void RegisterOnDisconnect();
    virtual void UnregisterOnDisconnect();
    virtual void Post(unsigned char* data, uint64_t size);
    virtual void ReceiveCore();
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

// @f4 0x141b0b220  bscompanion/BSCompanionConnection.cpp:163
namespace ns_BSCompanionConnection_QueueMessageNoCopy {
extern "C" __declspec(dllimport) int ReleaseSemaphore(void* semaphore, long releaseCount,
                                                     long* previousCount);

struct BSSpinLock
{
    long OwningThread;
    long uiLockCount;
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinCount);

struct QueueGuard
{
    BSSpinLock* lock;

    void Enter(BSSpinLock* queueLock)
    {
        lock = queueLock;
        BSSpinLock_Lock(lock, 0);
    }

    void Leave()
    {
        if (lock)
        {
            long current = lock->uiLockCount;
            long remaining = current - 1;
            if (!remaining)
            {
                lock->OwningThread = remaining;
                _mm_mfence();
                _InterlockedCompareExchange(&lock->uiLockCount, remaining, current);
            }
            else
            {
                _InterlockedDecrement(&lock->uiLockCount);
            }
        }
    }
};

struct Request;
struct RequestContext;
struct RequestNode;

struct BSCompanionMessage
{
    Request* pData;
    RequestContext* Length;
    bool Type;
    bool DeleteOnConsume;
};

struct BSCompanionConnection
{
    void* vtable;
    void* KeepAliveReceiveTimer_iStartTime;
    void* KeepAliveReceiveTimer_iTargetTime;
    BSSpinLock SendQueueLock;
    RequestNode* SendQueue;
    RequestNode* ReceptionQueueLock;
    void* ReceptionQueue;
    void* SendSemaphore;
    int QueueMessageNoCopy(Request* request, RequestContext* context, bool highPriority);
};

bool BSTList_AddBack_BSCompanionConnection(RequestNode** pending, const BSCompanionMessage* request);

int BSCompanionConnection::QueueMessageNoCopy(Request* apMessage, RequestContext* aSize,
                  bool aType)
{
    QueueGuard guard;
    guard.Enter(&SendQueueLock);
    {
        BSCompanionMessage entry = {apMessage, aSize, aType, false};
        BSTList_AddBack_BSCompanionConnection(&SendQueue, &entry);
    }
    guard.Leave();
    return ReleaseSemaphore(SendSemaphore, 1, 0);
}
}   // namespace ns_BSCompanionConnection_QueueMessageNoCopy

// @f4 0x141b0b2d0  bscompanion/BSCompanionConnection.cpp:186
namespace ns_BSCompanionConnection_SyncSendMessage {
struct ItemBuffer
{
    uint32_t unk00;
    uint8_t unk04;
};

struct AutoScrapBuffer
{
    ItemBuffer* pPtr;
};

struct BSCompanionConnection
{
    virtual void unk00();
    virtual void IsConnected();
    virtual void Disconnect();
    virtual void RegisterOnDisconnect();
    virtual void UnregisterOnDisconnect();
    virtual void SendCore(void* data, uint64_t size);
    void SyncSendMessage(void* data, uint64_t size, uint8_t flag);
};

void MemoryManager_AutoScrapBuffer_ctor_uint64(AutoScrapBuffer* holder, uint32_t count, uint32_t itemSize);
void MemoryManager_AutoScrapBuffer_dtor(AutoScrapBuffer* holder);

void BSCompanionConnection::SyncSendMessage(void* apMessage, uint64_t aSize, uint8_t flag)
{
    AutoScrapBuffer temporaryHeader;
    MemoryManager_AutoScrapBuffer_ctor_uint64(&temporaryHeader, 5, 8);
    ItemBuffer* __restrict buffer = temporaryHeader.pPtr;
    uint32_t packed;
    buffer->unk04 = flag;
    packed = (uint32_t)aSize;
    memcpy_s(buffer, 5, &packed, 4);
    SendCore(buffer, 5);
    if (aSize != 0 && apMessage != 0)
        SendCore(apMessage, aSize);
    MemoryManager_AutoScrapBuffer_dtor(&temporaryHeader);
}
}   // namespace ns_BSCompanionConnection_SyncSendMessage

// @f4 0x141b0b380  bscompanion/BSCompanionConnection.cpp:324
namespace ns_BSCompanionConnection_IsReceptionQueueEmpty {
// Takes the spin lock (spins, then sleeps, until this thread owns it).
void BSSpinLock_Lock(BSSpinLock* a_lock, int a_unused);

// Holds a spin lock for its lifetime.
struct SpinLockGuardb0b380
{
	BSSpinLock* m_lock;

	explicit SpinLockGuardb0b380(BSSpinLock* a_lock) : m_lock(a_lock) { BSSpinLock_Lock(a_lock, 0); }
	~SpinLockGuardb0b380()
	{
		if (m_lock) {
			uint32_t count = m_lock->lockCount;
			uint32_t next = count - 1;
			if (next == 0) {
				m_lock->owningThread = 0;
				_mm_mfence();
				_InterlockedCompareExchange((long*)&m_lock->lockCount, next, count);
			} else {
				_InterlockedDecrement((long*)&m_lock->lockCount);
			}
		}
	}
};

// A node of a circular list: the next node first.
struct BSTListNode_Json_Value
{
	BSTListNode_Json_Value* pNext;  // 00
};

// An object with a spin lock at +0x28 and a circular list at +0x30.
struct BSCompanionConnection
{
	void*            unk00;   // 00
	void*            KeepAliveReceiveTimer_iStartTime;   // 08
	void*            KeepAliveReceiveTimer_iTargetTime;   // 10
	void*            SendQueueLock;   // 18
	void*            SendQueue;   // 20
	BSSpinLock       ReceptionQueueLock;  // 28
	BSTListNode_Json_Value*  ReceptionQueue;  // 30

	bool BSCompanionConnection_IsReceptionQueueEmpty();
};

// Under the lock: true when the list has no node or only the head that points back at itself.
bool BSCompanionConnection::BSCompanionConnection_IsReceptionQueueEmpty()
{
	SpinLockGuardb0b380 guard(&ReceptionQueueLock);
	return !ReceptionQueue || ReceptionQueue->pNext == ReceptionQueue;
}
}   // namespace ns_BSCompanionConnection_IsReceptionQueueEmpty

// @f4 0x141b0b3f0  bscompanion/BSCompanionConnection.cpp:206
namespace ns_BSCompanionConnection_UnqueueReceivedMessage {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock
void Json_Value_ctor_jsoncpp(void* dst, void* src) throw();
void BSTList_Json_Value_BSTListHeapAllocator_RemoveFirst(void* p) throw();

struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct Holder
{
    char* pNext;
};

struct BSCompanionConnection
{
    void* BSCompanionConnection_UnqueueReceivedMessage(void* out);

    char pad[0x28];
    BSSpinLock ReceptionQueueLock;            // 0x28
    Holder* ReceptionQueue;   // 0x30
};

void* BSCompanionConnection::BSCompanionConnection_UnqueueReceivedMessage(void* out)
{
    BSAutoLock guard(&ReceptionQueueLock);
    Json_Value_ctor_jsoncpp(out, *(char**)ReceptionQueue + 0x10);
    BSTList_Json_Value_BSTListHeapAllocator_RemoveFirst(&ReceptionQueue);
    return out;
}
}   // namespace ns_BSCompanionConnection_UnqueueReceivedMessage

// @f4 0x141b0b480  bscompanion/BSCompanionConnection.cpp:333
namespace ns_BSCompanionConnection_ClearReceptionQueue {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock
void BSTList_Json_Value_BSTListHeapAllocator_Clear(void* member) throw();

// Holds the spin lock for its scope.
struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct BSCompanionConnection
{
    char pad00[0x28];
    BSSpinLock ReceptionQueueLock;        // 0x28
    char ReceptionQueue[8];         // 0x30

    void BSCompanionConnection_ClearReceptionQueue();
};

void BSCompanionConnection::BSCompanionConnection_ClearReceptionQueue()
{
    BSAutoLock guard(&ReceptionQueueLock);
    BSTList_Json_Value_BSTListHeapAllocator_Clear(ReceptionQueue);
}
}   // namespace ns_BSCompanionConnection_ClearReceptionQueue

// @f4 0x141b0b4e0  bscompanion/BSCompanionConnection.cpp:367
namespace ns_BSCompanionConnection_PrepareHeader {
class BSCompanionConnection;
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* destination, unsigned long long size, const void* source, unsigned long long count);

// src: reasoned; a 32-bit value followed by a tag byte
struct Tagged {
    unsigned char value[4];  // 00
    unsigned char tag;       // 04
};

// src: CRT import (memcpy_s); writes the tag and copies the 32-bit value in front of it. Name unknown.
int BSCompanionConnection_PrepareHeader(BSCompanionConnection* unused, unsigned char tag, unsigned int aMessageSize, Tagged* apHeaderArray)
{
    apHeaderArray->tag = tag;
    unsigned int local = aMessageSize;
    return memcpy_s(apHeaderArray, 5, &local, 4);
}
}   // namespace ns_BSCompanionConnection_PrepareHeader

// @f4 0x141b0b510  bscompanion/BSCompanionConnection.cpp:382
namespace ns_BSCompanionConnection_ParseHeader {
class BSCompanionConnection;
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);

extern "C" void BSCompanionConnection_ParseHeader(const BSCompanionConnection* unused, const unsigned char* src, uint64_t* arLength, uint8_t* arMessageFormat)
{
    *arMessageFormat = src[4];
    uint32_t value;
    memcpy_s(&value, 8, src, 4);
    *arLength = value;
}
}   // namespace ns_BSCompanionConnection_ParseHeader

// @f4 0x141b0b550  bscompanion/BSCompanionConnection.cpp:340
namespace ns_BSCompanionConnection_QueueReceivedMessage {
struct Value
{
    uint64_t value_;
    uint32_t typeAndFlags;
    void* comments_;
    int64_t start_;
    int64_t limit_;
};

struct Reader
{
    std::aligned_storage<0xc0, 8>::type parserState;
};

struct BSSpinLock
{
    uint32_t OwningThread;
    long uiLockCount;

    void Release()
    {
        const long previous = uiLockCount;
        const long remaining = previous - 1;
        if (!remaining)
        {
            OwningThread = remaining;
            _mm_mfence();
            _InterlockedCompareExchange(&uiLockCount, remaining, previous);
        }
        else
        {
            _InterlockedDecrement(&uiLockCount);
        }
    }
};

struct SettingsTree
{
    void* pList;
};

struct BSCompanionConnection
{
    std::aligned_storage<0x28, 8>::type settingsState;
    BSSpinLock ReceptionQueueLock;
    SettingsTree ReceptionQueue;
    void QueueReceivedMessage(const char* begin, const char* end);
};

void Json_Value_ctor_ValueType(Value* value, uint32_t type);
Reader* Json_Reader_ctor(Reader* reader);
bool Json_Reader_parse_jsoncpp(Reader* reader, const char* begin, const char* end,
                   Value* root, bool collectComments);
void Json_Reader_dtor(Reader* reader);
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinCount);
void BSTList_Json_Value_BSTListHeapAllocator_AddBack(SettingsTree* tree, const Value* root);
void Json_Value_dtor(Value* value);

void BSCompanionConnection::QueueReceivedMessage(const char* apMessageStart, const char* apMessageEnd)
{
    struct ParseState
    {
        Value root;
        Reader reader;
    };
    ParseState json;
    Json_Value_ctor_ValueType(&json.root, Json::nullValue);
    const bool parseSuccessful = Json_Reader_parse_jsoncpp(Json_Reader_ctor(&json.reader), apMessageStart, apMessageEnd, &json.root, true);
    Json_Reader_dtor(&json.reader);
    if (parseSuccessful)
    {
        BSSpinLock* lock = &ReceptionQueueLock;
        BSSpinLock_Lock(lock, 0);
        BSTList_Json_Value_BSTListHeapAllocator_AddBack(&ReceptionQueue, &json.root);
        if (lock)
        {
            lock->Release();
        }
    }
    Json_Value_dtor(&json.root);
}
}   // namespace ns_BSCompanionConnection_QueueReceivedMessage

// @f4 0x141b0b610  bscompanion/BSCompanionConnection.cpp:218
namespace ns_BSCompanionConnection_Receive {
extern float fKeepAliveReceiveTimeoutMs_uValue_str;
extern unsigned iMaxIncomingMessageSize_uValue_str;
extern float BSPrecisionTimer_fFrequencyMS;

extern "C" {
bool BSByteBuffer_Write_function(void* aBuffer, void* aFunction, uint64_t aSize);       // BSByteBuffer::Write  // src: PDB 1.10.155
void BSByteBuffer_Clear(void* aBuffer);                                        // BSByteBuffer::Clear  // src: PDB 1.10.155
void BSCompanionConnection_QueueReceivedMessage(void* aConnection, const unsigned char* aBegin, const unsigned char* aEnd); // QueueReceivedMessage  // src: PDB 1.10.155
void* std_function_void_cdecl_unsigned_char_unsigned_int64_unsigned_int64_ctor(void* aDestination, void* aSource);                   // std::function copy  // src: PDB 1.10.155
int64_t BSPrecisionTimer_GetTimer();                                                  // BSPrecisionTimer::GetTimer  // src: PDB 1.10.155
}

struct FuncCopyVTable
{
    void* (*Copy)(void* aSelf, void* aDestination);
};

struct FuncImpl
{
    FuncCopyVTable* VTable; // 0x00
};

struct std_function // src: PDB 1.10.155
{
    char _Space[0x18]; // 0x00
    void* _Impl;         // 0x18
};

union MessageSizeStorage
{
    uint64_t Full;
    uint32_t Low;
};


struct BSCompanionConnection // src: PDB 1.10.155
{
    void** VTable;                    // 0x00
    int64_t KeepAliveReceiveTimer_iStartTime;                // 0x08
    int64_t KeepAliveReceiveTimer_iTargetTime;               // 0x10
    char Pad18[0x30];                 // 0x18
    BSByteBuffer ReceiveBuffer;       // 0x48
    std_function ReceiveCoreFunc;   // 0x78
    void Receive();
};

void BSCompanionConnection::Receive() // src: PC_PDB_2019 0x141b0b610
{
    BSByteBuffer_Clear(&ReceiveBuffer);

    std_function* coreFunc = &ReceiveCoreFunc;
    FuncImpl* impl = (FuncImpl*)coreFunc->_Impl;
    std_function source;
    if (impl == nullptr)
    {
        source._Impl = nullptr;
    }
    else if (impl == (FuncImpl*)coreFunc)
    {
        source._Impl = impl->VTable->Copy(impl, &source);
    }
    else
    {
        source._Impl = impl->VTable->Copy(impl, nullptr);
    }

    if (!BSByteBuffer_Write_function(&ReceiveBuffer, &source, 5))
        return;

    unsigned char* pData = ReceiveBuffer.pData;
    unsigned char messageType = pData[4];
    MessageSizeStorage sizeStorage;
    memcpy_s(&sizeStorage, sizeof(sizeStorage), pData, 4);
    size_t messageSize = sizeStorage.Low;

    if (messageSize > iMaxIncomingMessageSize_uValue_str)
    {
        ((void (**)(BSCompanionConnection*))VTable)[2](this);
        return;
    }

    float timeout = fKeepAliveReceiveTimeoutMs_uValue_str;
    KeepAliveReceiveTimer_iStartTime = BSPrecisionTimer_GetTimer();
    KeepAliveReceiveTimer_iTargetTime = (int64_t)(float)(BSPrecisionTimer_fFrequencyMS * timeout);

    if (messageType == 0)
        return;

    if (messageType == 5)
    {
        BSByteBuffer_Clear(&ReceiveBuffer);
        void* copied = std_function_void_cdecl_unsigned_char_unsigned_int64_unsigned_int64_ctor(&source, &ReceiveCoreFunc);
        if (BSByteBuffer_Write_function(&ReceiveBuffer, copied, messageSize))
        {
            BSCompanionConnection_QueueReceivedMessage(this, ReceiveBuffer.pData,
                          ReceiveBuffer.pData + ReceiveBuffer.Offset);
            return;
        }
    }

    ((void (**)(BSCompanionConnection*))VTable)[2](this);
}
}   // namespace ns_BSCompanionConnection_Receive

// @f4 0x141b0b870  bscompanion/BSCompanionConnection.cpp:314
namespace ns_BSCompanionConnection_IsSendQueueEmpty {
// Takes the spin lock (spins, then sleeps, until this thread owns it).
void BSSpinLock_Lock(BSSpinLock* a_lock, int a_unused);

// Holds a spin lock for its lifetime.
struct SpinLockGuardb0b870
{
	BSSpinLock* m_lock;

	explicit SpinLockGuardb0b870(BSSpinLock* a_lock) : m_lock(a_lock) { BSSpinLock_Lock(a_lock, 0); }
	~SpinLockGuardb0b870()
	{
		if (m_lock) {
			uint32_t count = m_lock->lockCount;
			uint32_t next = count - 1;
			if (next == 0) {
				m_lock->owningThread = 0;
				_mm_mfence();
				_InterlockedCompareExchange((long*)&m_lock->lockCount, next, count);
			} else {
				_InterlockedDecrement((long*)&m_lock->lockCount);
			}
		}
	}
};

// A node of a circular list: the next node first.
struct BSTListNode_BSCompanionConnection_BSCompanionMessage
{
	BSTListNode_BSCompanionConnection_BSCompanionMessage* pNext;  // 00
};

// An object with a spin lock at +0x18 and a circular list at +0x20.
struct BSCompanionConnection
{
	void*            unk00;   // 00
	void*            KeepAliveReceiveTimer_iStartTime;   // 08
	void*            KeepAliveReceiveTimer_iTargetTime;   // 10
	BSSpinLock       SendQueueLock;  // 18
	BSTListNode_BSCompanionConnection_BSCompanionMessage*  SendQueue;  // 20

	bool BSCompanionConnection_IsSendQueueEmpty();
};

// Under the lock: true when the list has no node or only the head that points back at itself.
bool BSCompanionConnection::BSCompanionConnection_IsSendQueueEmpty()
{
	SpinLockGuardb0b870 guard(&SendQueueLock);
	return !SendQueue || SendQueue->pNext == SendQueue;
}
}   // namespace ns_BSCompanionConnection_IsSendQueueEmpty

// @f4 0x141b0b980  VC/functional:689
namespace ns_std_function_operator_assign_uchar {
extern "C" void* std_Func_impl_vftable_uchar;

struct std_function {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    void* _Impl;
};

extern "C" std_function* std_function_operator_assign_uchar(std_function* self, void** _Func)
{
    void* p = self->_Impl;
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(p);
        bool flag = (p != self) ? true : false;
        reinterpret_cast<void(*)(void*, bool)>(vt[4])(p, flag);
        self->_Impl = nullptr;
    }
    self->vtable = &std_Func_impl_vftable_uchar;
    self->unk08 = *reinterpret_cast<uint64_t*>(_Func);
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->_Impl = self;
    return self;
}
}   // namespace ns_std_function_operator_assign_uchar

// @f4 0x141b0b9d0  VC/xmemory0:22
namespace ns_std_Allocate_uchar {
// std_Allocate_uchar: allocates room for a_count 24-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

Item* std_Allocate_uchar(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_Allocate_uchar

// @f4 0x141b0bc30  VC/functional:575
namespace ns_std_function_void_cdecl_unsigned_char_unsigned_int64_unsigned_int64_ctor {
// A reference-counted object with a cloning virtual.  src: reasoned name
class SharedObject
{
public:
    virtual SharedObject* _Copy(SharedObject* pDst);  // 0x00

    uint8_t m_auUnk008[0x10];                          // 0x08
    SharedObject* m_pObject;                           // 0x18
};

// Clones the source object into a fresh holder.  src: reasoned name
SharedObject* std_function_void_cdecl_unsigned_char_unsigned_int64_unsigned_int64_ctor(SharedObject* pDst, SharedObject* _Right)
{
    SharedObject* pObject = _Right->m_pObject;
    if (pObject == NULL)
    {
        pDst->m_pObject = NULL;
        return pDst;
    }
    if (pObject == _Right)
    {
        pDst->m_pObject = pObject->_Copy(pDst);
        return pDst;
    }
    pDst->m_pObject = pObject->_Copy(NULL);
    return pDst;
}
}   // namespace ns_std_function_void_cdecl_unsigned_char_unsigned_int64_unsigned_int64_ctor

// @f4 0x141b0bc90  bscore/bstlist.inl:138
namespace ns_BSTList_dtor_BSCompanionConnection {
class BSTListNode_BSCompanionMessage;
struct BSTList { BSTListNode_BSCompanionMessage* pList; };   // the members used here

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTList_Clear_BSCompanionConnection(void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSTList_dtor_BSCompanionConnection(BSTList* apArg1)
{
    BSTList_Clear_BSCompanionConnection(apArg1);
    void* obj = apArg1->pList;
    if (obj != nullptr)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, obj, 0);
        apArg1->pList = nullptr;
    }
}
}   // namespace ns_BSTList_dtor_BSCompanionConnection

// @f4 0x141b0bcf0  bscore/bstlist.inl:138
namespace ns_BSTList_Json_Value_BSTListHeapAllocator_dtor {
class BSTListNode_Value;
struct BSTList_Json_Value_BSTListHeapAllocator { BSTListNode_Value* pList; };   // the members used here

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTList_Json_Value_BSTListHeapAllocator_Clear(void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSTList_Json_Value_BSTListHeapAllocator_dtor(BSTList_Json_Value_BSTListHeapAllocator* apArg1)
{
    BSTList_Json_Value_BSTListHeapAllocator_Clear(apArg1);
    void* obj = apArg1->pList;
    if (obj != nullptr)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, obj, 0);
        apArg1->pList = nullptr;
    }
}
}   // namespace ns_BSTList_Json_Value_BSTListHeapAllocator_dtor

// @f4 0x141b0bdc0
namespace ns_std_Func_base_scalar_deleting_dtor_uchar {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_uchar[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_base_scalar_deleting_dtor_uchar(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_uchar;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_base_scalar_deleting_dtor_uchar

// @f4 0x141b0be10
namespace ns_std_Func_impl_scalar_deleting_dtor_uchar {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_uchar[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_uchar(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_uchar;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_uchar

// @f4 0x141b0be60
namespace ns_BSCompanionConnection_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BSCompanionConnection;

void BSCompanionConnection_dtor(BSCompanionConnection* object);  // BSCompanionConnection's destructor

// src: RTTI (slot 0 of BSCompanionConnection's vtable, .?AVBSCompanionConnection@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSCompanionConnection* object, unsigned int flags)
{
    BSCompanionConnection_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSCompanionConnection_scalar_deleting_dtor

// @f4 0x141b0bec0
namespace ns_Json_Value_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void Json_Value_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* Json_Value_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Json_Value_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_Json_Value_scalar_deleting_dtor

// @f4 0x141b0bf50  bscore/bstlist.inl:311
namespace ns_BSTList_AddBack_BSCompanionConnection {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void*, void*);
void* MemoryManager_Allocate(void*, int, int, int);

struct BSCompanionMessage
{
    uint64_t pData;
    uint64_t Length;
    uint64_t field10;
};

struct BSTListNode
{
    BSTListNode* pNext;
    BSTListNode* pPrev;
    BSCompanionMessage Data;
};

static inline void* AllocateListNode()
{
    uint32_t alignment = 0;
    void* allocator = MemoryManager_Instance_cbuffer;
    uint32_t flags = 0;
    uint32_t size = alignment + 0x28;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(allocator, size, flags, alignment);
}

struct BSTList
{
    BSTListNode* pList;

    bool BSTList_AddBack_BSCompanionConnection(const BSCompanionMessage& aValue);
};

bool BSTList::BSTList_AddBack_BSCompanionConnection(const BSCompanionMessage& aValue)
{
    bool result = false;
    if (pList == 0)
    {
        pList = (BSTListNode*)AllocateListNode();
        if (pList != 0)
        {
            pList->pNext = pList;
            pList->pPrev = pList;
        }
    }
    if (pList != 0)
    {
        BSTListNode* node = (BSTListNode*)AllocateListNode();
        if (node != 0)
        {
            BSCompanionMessage* value = (BSCompanionMessage*)((uint8_t*)node + 0x10);
            if (value != 0)
                *value = aValue;
            node->pNext = pList;
            node->pPrev = pList->pPrev;
            pList->pPrev->pNext = node;
            (&pList->pPrev)[0] = node;
            result = true;
        }
    }
    return result;
}
}   // namespace ns_BSTList_AddBack_BSCompanionConnection

// @f4 0x141b0c190  bscore/bstlist.inl:1306
namespace ns_BSTListHeapAllocator_BSCompanionConnection_BSCompanionMessage_Allocate {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTListHeapAllocator_BSCompanionConnection_BSCompanionMessage_Allocate()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 40, 0, false);
}
}   // namespace ns_BSTListHeapAllocator_BSCompanionConnection_BSCompanionMessage_Allocate

// @f4 0x141b0c1d0  bscore/bstlist.inl:1306
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTListHeapAllocator_Json_Value_Allocate()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 56, 0, false);
}

// @f4 0x141b0c230  bscore/bstlist.inl:970
namespace ns_BSTList_Clear_BSCompanionConnection {
struct MemoryPool;

struct BSTListNode_BSCompanionConnection_BSCompanionMessage
{
    BSTListNode_BSCompanionConnection_BSCompanionMessage* pNext;
    BSTListNode_BSCompanionConnection_BSCompanionMessage* pPrev;
};

struct BSTList
{
    BSTListNode_BSCompanionConnection_BSCompanionMessage* pList;
};

void MemoryManager_UpdateInitState(MemoryPool* pool, int* initState);
void MemoryManager_Deallocate(MemoryPool* pool, void* memory, int flags);

extern MemoryPool MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSTList_Clear_BSCompanionConnection(BSTList* owner)
{
    if (owner->pList != NULL)
    {
        BSTListNode_BSCompanionConnection_BSCompanionMessage* pcurrent = owner->pList->pNext;
        while (pcurrent != owner->pList)
        {
            BSTListNode_BSCompanionConnection_BSCompanionMessage* pnext = pcurrent->pNext;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, pcurrent, 0);
            pcurrent = pnext;
        }
        owner->pList->pPrev = owner->pList;
        owner->pList->pNext = owner->pList;
    }
}
}   // namespace ns_BSTList_Clear_BSCompanionConnection

// @f4 0x141b0c2b0  bscore/bstlist.inl:970
namespace ns_BSTList_Json_Value_BSTListHeapAllocator_Clear {
extern "C" void Json_Value_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

struct BSTListNode_Json_Value {
    BSTListNode_Json_Value* pNext;
    BSTListNode_Json_Value* pPrev;
    uint64_t Data_value_;
    uint64_t unk18;
};

struct BSTList_Json_Value_BSTListHeapAllocator {
    BSTListNode_Json_Value* pList;
};

extern "C" void BSTList_Json_Value_BSTListHeapAllocator_Clear(BSTList_Json_Value_BSTListHeapAllocator* self)
{
    BSTListNode_Json_Value* head = self->pList;
    if (head != nullptr) {
        BSTListNode_Json_Value* pcurrent = head->pNext;
        if (pcurrent != head) {
            do {
                BSTListNode_Json_Value* pnext = pcurrent->pNext;
                Json_Value_dtor(&pcurrent->Data_value_);
                if (MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, pcurrent, false);
                pcurrent = pnext;
            } while (pcurrent != self->pList);
        }
        BSTListNode_Json_Value* h = self->pList;
        h->pPrev = h;
        BSTListNode_Json_Value* h2 = self->pList;
        h2->pNext = h2;
    }
}
}   // namespace ns_BSTList_Json_Value_BSTListHeapAllocator_Clear

// @f4 0x141b0c370  bscore/bstlist.inl:1057
namespace ns_BSTList_CreateList_BSCompanionConnection {
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint32_t size, uint32_t a, uint32_t b);

struct BSTListNode_BSCompanionConnection_BSCompanionMessage {
    BSTListNode_BSCompanionConnection_BSCompanionMessage* pNext;
    BSTListNode_BSCompanionConnection_BSCompanionMessage* pPrev;
};

struct BSTList {
    BSTListNode_BSCompanionConnection_BSCompanionMessage* pList;
};

extern "C" bool BSTList_CreateList_BSCompanionConnection(BSTList* self)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    BSTListNode_BSCompanionConnection_BSCompanionMessage* node = static_cast<BSTListNode_BSCompanionConnection_BSCompanionMessage*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x28, 0, 0));
    self->pList = node;
    if (node != nullptr) {
        node->pNext = node;
        BSTListNode_BSCompanionConnection_BSCompanionMessage* head = self->pList;
        head->pPrev = head;
    }
    return self->pList != nullptr;
}
}   // namespace ns_BSTList_CreateList_BSCompanionConnection

// @f4 0x141b0c3d0  bscore/bstlist.inl:1057
namespace ns_BSTList_Json_Value_BSTListHeapAllocator_CreateList {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct BSTListNode_Json_Value
{
    BSTListNode_Json_Value* pNext;
    BSTListNode_Json_Value* pPrev;
};

struct BSTList_Json_Value_BSTListHeapAllocator
{
    BSTListNode_Json_Value* pList;

    int32_t BSTList_Json_Value_BSTListHeapAllocator_CreateList();
};

int32_t BSTList_Json_Value_BSTListHeapAllocator::BSTList_Json_Value_BSTListHeapAllocator_CreateList()
{
    const size_t nodeSize = 56;
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    pList = static_cast<BSTListNode_Json_Value*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, nodeSize, 0, false));
    if (pList)
    {
        pList->pNext = pList;
        pList->pPrev = pList;
    }
    return pList != 0 ? 1 : 0;
}
}   // namespace ns_BSTList_Json_Value_BSTListHeapAllocator_CreateList

// @f4 0x141b0c430  bscore/bstlist.inl:1095
namespace ns_BSTList_CreateNode_BSCompanionConnection {
// src: reasoned name (std::list _Buynode shape with the engine allocator): allocates a list node from the
// MemoryManager and copy-constructs the 24-byte value into it; the links are set by the caller.

extern int MemoryManager_Instance_uiinitFence;               // MemoryManager singleton init state
extern MemoryManager MemoryManager_Instance_cbuffer;     // MemoryManager singleton
void MemoryManager_UpdateInitState(MemoryManager* singleton, int* state);

struct Value
{
    void* pData;    // 00
    void* Length;   // 08
    void* third;    // 10
};

struct BSTListNode_BSCompanionConnection_BSCompanionMessage
{
    BSTListNode_BSCompanionConnection_BSCompanionMessage* pNext;    // 00
    BSTListNode_BSCompanionConnection_BSCompanionMessage* pPrev;    // 08
    Value Data;   // 10
};

class List
{
public:
    BSTListNode_BSCompanionConnection_BSCompanionMessage* BuyNode(const Value& value);
};

BSTListNode_BSCompanionConnection_BSCompanionMessage* List::BuyNode(const Value& aP0)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    BSTListNode_BSCompanionConnection_BSCompanionMessage* node = (BSTListNode_BSCompanionConnection_BSCompanionMessage*)MemoryManager_Instance_cbuffer.Allocate(sizeof(BSTListNode_BSCompanionConnection_BSCompanionMessage), 0, false);
    if (node)
        ::new ((void*)&node->Data) Value(aP0);
    return node;
}
}   // namespace ns_BSTList_CreateNode_BSCompanionConnection

// @f4 0x141b0c4a0  bscore/bstlist.inl:1095
namespace ns_BSTList_Json_Value_BSTListHeapAllocator_CreateNode {
struct Result1;

struct Value
{
	char value_[0x8];
};

struct Result1
{
	char pad00[0x10];
	Value k10;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void*, void*);
void Json_Value_ctor_jsoncpp(void*, unsigned __int64);

Result1* BSTList_Json_Value_BSTListHeapAllocator_CreateNode(void*, unsigned __int64 aP0)
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	Result1* r1 = static_cast<Result1*>(MemoryManager_Instance_cbuffer.Allocate(0x38, 0, false));
	if (r1)
	{
	if (&r1->k10)
	{
	Json_Value_ctor_jsoncpp(&r1->k10, aP0);
	}
	}
	return r1;
}
}   // namespace ns_BSTList_Json_Value_BSTListHeapAllocator_CreateNode

// @f4 0x141b0c510  bscore/bstlist.inl:1314
namespace ns_BSTListHeapAllocator_BSCompanionConnection_BSCompanionMessage_Deallocate {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTListHeapAllocator_BSCompanionConnection_BSCompanionMessage_Deallocate(void*, void* apNode)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apNode, false);
}
}   // namespace ns_BSTListHeapAllocator_BSCompanionConnection_BSCompanionMessage_Deallocate

// @f4 0x141b0c550  bscore/bstlist.inl:1314
namespace ns_BSTListHeapAllocator_Json_Value_Deallocate {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTListHeapAllocator_Json_Value_Deallocate(void*, void* apNode)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apNode, false);
}
}   // namespace ns_BSTListHeapAllocator_Json_Value_Deallocate

// @f4 0x141b0c590  bscore/bstlist.inl:1077
namespace ns_BSTList_DestroyList_BSCompanionConnection {
class BSTListNode_BSCompanionMessage;
struct BSTList { BSTListNode_BSCompanionMessage* pList; };   // the members used here

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSTList_DestroyList_BSCompanionConnection(BSTList* apArg1)
{
    void* lValue = apArg1->pList;
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, lValue, 0);
    apArg1->pList = nullptr;
}
}   // namespace ns_BSTList_DestroyList_BSCompanionConnection

// @f4 0x141b0c5e0  bscore/bstlist.inl:1077
namespace ns_BSTList_Json_Value_BSTListHeapAllocator_DestroyList {
class BSTListNode_Value;
struct BSTList_Json_Value_BSTListHeapAllocator { BSTListNode_Value* pList; };   // the members used here

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSTList_Json_Value_BSTListHeapAllocator_DestroyList(BSTList_Json_Value_BSTListHeapAllocator* apArg1)
{
    void* lValue = apArg1->pList;
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, lValue, 0);
    apArg1->pList = nullptr;
}
}   // namespace ns_BSTList_Json_Value_BSTListHeapAllocator_DestroyList

// @f4 0x141b0c740  bscore/bstlist.inl:921
namespace ns_BSTList_RemoveFirst {
struct BSTListNode_BSCompanionConnection_BSCompanionMessage
{
    BSTListNode_BSCompanionConnection_BSCompanionMessage* pNext;
    BSTListNode_BSCompanionConnection_BSCompanionMessage* pPrev;
};

struct NodeList
{
    BSTListNode_BSCompanionConnection_BSCompanionMessage* pNext;
};

struct BSTList
{
    NodeList* pList;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* pool, int* state);

void BSTList_RemoveFirst(BSTList* object)
{
    NodeList* list = object->pList;
    BSTListNode_BSCompanionConnection_BSCompanionMessage* pnode = list->pNext;

    pnode->pPrev->pNext = pnode->pNext;
    pnode->pNext->pPrev = pnode->pPrev;
    pnode->pPrev = NULL;
    pnode->pNext = NULL;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Instance_cbuffer.Deallocate(pnode, false);
}
}   // namespace ns_BSTList_RemoveFirst

// @f4 0x141b0c7a0  bscore/bstlist.inl:921
namespace ns_BSTList_Json_Value_BSTListHeapAllocator_RemoveFirst {
extern "C" void Json_Value_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

struct BSTListNode_Json_Value {
    BSTListNode_Json_Value* pNext;
    BSTListNode_Json_Value* pPrev;
    uint8_t unk10[0x10];
};

struct BSTList_Json_Value_BSTListHeapAllocator {
    BSTListNode_Json_Value* pList;
};

extern "C" void BSTList_Json_Value_BSTListHeapAllocator_RemoveFirst(BSTList_Json_Value_BSTListHeapAllocator* self)
{
    BSTListNode_Json_Value* pnode = self->pList->pNext;
    pnode->pPrev->pNext = pnode->pNext;
    pnode->pNext->pPrev = pnode->pPrev;
    pnode->pPrev = nullptr;
    pnode->pNext = nullptr;
    Json_Value_dtor(&pnode->unk10);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, pnode, false);
}
}   // namespace ns_BSTList_Json_Value_BSTListHeapAllocator_RemoveFirst

// @f4 0x141b0c810  VC/functional:239
namespace ns_std_Func_impl_Copy_uchar {
extern char std_Func_impl_vftable_uchar;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Copy_uchar(CopyableBlock* source, CopyableBlock* _Where) {
    if (_Where == nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        _Where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, false));
        if (_Where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    _Where->vtable = &std_Func_impl_vftable_uchar;
    _Where->payload = source->payload;
    return _Where;
}
}   // namespace ns_std_Func_impl_Copy_uchar

// @f4 0x141b0c880  VC/functional:239
namespace ns_std_Func_impl_Delete_this_uchar {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_6bb2d850...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }
};

struct Lambda6bb2d850FuncImpl
{
    virtual Lambda6bb2d850FuncImpl* _Copy(void* where) = 0;
    virtual Lambda6bb2d850FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda6bb2d850FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambda6bb2d850FuncImpl::_Delete_this(bool _Deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_uchar

// @f4 0x141b0c8e0  VC/functional:239
namespace ns_std_Func_impl_Do_call_uchar {
class BSCompanionConnection {
public:
    virtual void Slot00();
    virtual void IsConnected();
    virtual void Disconnect();
    virtual void RegisterOnDisconnect();
    virtual void UnregisterOnDisconnect();
    virtual void SendCore();
    virtual void* ReceiveCore(void* a, void* b);
};

struct Holder {
    void* unk00;               // 00
    BSCompanionConnection* target;  // 08
};

// src: reasoned; slot 6 of the held target with the two values the arguments point to. Name unknown.
void* std_Func_impl_Do_call_uchar(const Holder* holder, void* const* _V0, void* const* _V1)
{
    return holder->target->ReceiveCore(*_V0, *_V1);
}
}   // namespace ns_std_Func_impl_Do_call_uchar

// @f4 0x141b0c900  VC/xrefwrap:326
void* std_Callable_base_lambda_6bb2d850_0_Get_BSCompanionConnection(void* value)
{
    return value;
}

// @f4 0x141b0c910  VC/xrefwrap:321
void* std_Callable_base_lambda_6bb2d850_0_Get_BSCompanionConnection_2(void* value)
{
    return value;
}

// @f4 0x141b0c920  VC/functional:239
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_uchar(UnkObject* self) {
    return &self->unk08;
}

// @f4 0x141b0c930  VC/functional:239
namespace ns_std_Func_impl_Move_uchar {
extern char std_Func_impl_vftable_uchar;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Move_uchar(CopyableBlock* source, CopyableBlock* _Where) {
    if (_Where == nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        _Where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, false));
        if (_Where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    _Where->vtable = &std_Func_impl_vftable_uchar;
    _Where->payload = source->payload;
    return _Where;
}
}   // namespace ns_std_Func_impl_Move_uchar

// @f4 0x141b0c9a0  VC/functional:516
namespace ns_std_Func_class_Reset_uchar_Func_class {
struct Node
{
    virtual Node* _Copy(Node* other) = 0;
    uint8_t unknown008[0x10];
    Node* unknown018;
};

void std_Func_class_Reset_uchar_Func_class(Node* object, Node* _Right)
{
    Node* owner = _Right->unknown018;
    if (owner == NULL)
    {
        object->unknown018 = NULL;
        return;
    }
    if (owner == _Right)
        object->unknown018 = owner->_Copy(object);
    else
        object->unknown018 = owner->_Copy(NULL);
}
}   // namespace ns_std_Func_class_Reset_uchar_Func_class

// @f4 0x141b0ca10  VC/functional:239
// src: reasoned name

extern unsigned char lambda_6bb2d850_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_uchar()
{
    return lambda_6bb2d850_RTTI_Type_Descriptor;
}

// @f4 0x141b0ca20  VC/xmemory0:590
class MemoryManager;
class GameAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// src: reasoned name from the element size and bad_alloc on overflow or allocation failure.
void* Allocate24ByteElements(GameAllocator*, size_t count)
{
    const size_t elementSize = 24;
    void* memory = nullptr;
    if (count != 0) {
        if (count <= SIZE_MAX / elementSize) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
        }
        if (!memory) {
            std::_Xbad_alloc();
        }
    }
    return memory;
}

// @f4 0x141b0ca90  VC/xmemory0:585
namespace ns_std_allocator_deallocate_uchar {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_uchar(void*, void* _Ptr, unsigned __int64)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_allocator_deallocate_uchar
