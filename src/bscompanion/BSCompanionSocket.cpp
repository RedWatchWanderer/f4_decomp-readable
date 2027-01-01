// Functions of bscompanion/BSCompanionSocket in the original source (src: PDB 1.10.155).
#define BSSPINLOCK_SPECIAL_MEMBERS
#define BSTARRAYCTORS_SPECIAL_MEMBERS
#define BSTARRAYITERATORS_SPECIAL_MEMBERS
#define BSTARRAYNOTHROW_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTEVENTSOURCE_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include "shared/BSTArrayIterator.h"
#include "types/BSSocketError.h"
#include "BSTArray.inl"
#include "BSTEventSource.inl"

template <class L, class R> struct ArrayEqualFunctor;
template <class T0> class BSTEventSink;
namespace OnCompanionDisconnected { struct Event; }

// @f4 0x141b0d020  bscompanion/BSCompanionSocket.cpp:26
namespace ns_BSCompanionSocket_dtor {
// The class vtable.  src: symbol (??_7BSCompanionSocket@@6B@)
extern "C" char BSCompanionSocket_vftable[];

// Closes the socket.  src: traced callee
extern "C" void BSSocket_Disconnect(void* self);

// Destroys the array sub-object at +0x10.  src: traced callee
extern "C" void BSTEventSource_OnCompanionDisconnected_Event_dtor(void* pBase);

// The companion socket.  src: RTTI (BSCompanionSocket)
struct BSCompanionSocket {
    void* m_pVTable;               // +0x00
    uint8_t m_pad08[0x08];         // +0x08
    uint8_t onDisconnectedEventSource[0x58];       // +0x10
    volatile bool bisConnected;       // +0x68
};

// Destroys the companion socket.  src: RTTI (BSCompanionSocket)
//
// The flag is volatile so cl materializes the bool with `movzx eax, byte ptr
// [rcx+0x68]; test al, al` after the vtable store, instead of hoisting a
// `cmp byte ptr [rcx+0x68], 0` above it.
void BSCompanionSocket_dtor(BSCompanionSocket* self)
{
    self->m_pVTable = BSCompanionSocket_vftable;

    if (self->bisConnected)
        BSSocket_Disconnect(self);

    BSTEventSource_OnCompanionDisconnected_Event_dtor(&self->onDisconnectedEventSource);
}
}   // namespace ns_BSCompanionSocket_dtor

// @f4 0x141b0d060  bscompanion/BSCompanionSocket.cpp:36
namespace ns_BSCompanionSocket_RegisterOnDisconnect {
struct BSCompanionSocket;

struct BSCompanionSocket
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    void RegisterOnDisconnect();
};

void BSTEventSource_OnCompanionDisconnected_Event_RegisterSink(void*);

void BSCompanionSocket::RegisterOnDisconnect()
{
    BSTEventSource_OnCompanionDisconnected_Event_RegisterSink(&m10);
}
}   // namespace ns_BSCompanionSocket_RegisterOnDisconnect

// @f4 0x141b0d070  bscompanion/BSCompanionSocket.cpp:43
namespace ns_BSCompanionSocket_UnregisterOnDisconnect {
struct BSCompanionSocket;

struct BSCompanionSocket
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    void UnregisterOnDisconnect();
};

void BSTEventSource_OnCompanionDisconnected_Event_UnregisterSink(void*);

void BSCompanionSocket::UnregisterOnDisconnect()
{
    BSTEventSource_OnCompanionDisconnected_Event_UnregisterSink(&m10);
}
}   // namespace ns_BSCompanionSocket_UnregisterOnDisconnect

// @f4 0x141b0d080  bscompanion/BSCompanionSocket.cpp:95
extern uint32_t BSSocketError_NOTCONN;
extern uint32_t BSSocketError_CONNRESET;
extern uint32_t BSSocketError_TIMEDOUT;

bool BSCompanionSocket_IsDisconnectionError(uint32_t asocketError, bool abDisconnectOnTimeout)
{
    if (BSSocketError_NOTCONN == asocketError || BSSocketError_CONNRESET == asocketError || (BSSocketError_TIMEDOUT == asocketError && abDisconnectOnTimeout))
        return true;
    return false;
}

// @f4 0x141b0d0b0  bscompanion/BSCompanionSocket.cpp:64
namespace ns_BSCompanionSocket_Send {

// The base socket.  src: PC_PDB_2019
class BSSocket
{
public:
    char pad008[8];
    virtual BSSocketError Send(const unsigned char* apBufferC, unsigned long long auiBufferSize);
};

// The disconnected event.  src: reasoned
struct OnCompanionDisconnectedEvent
{
    bool m_bFlag;
};

// The disconnect event source.  src: reasoned
class EventSource
{
public:
    char pad000[0x58];
};
extern "C" void BSTEventSource_OnCompanionDisconnected_Event_Notify(EventSource* self, const OnCompanionDisconnectedEvent* ev);

// The companion socket.  src: PC_PDB_2019
class BSCompanionSocket : public BSSocket
{
public:
    EventSource onDisconnectedEventSource;   // 0x10 (size 0x58)
    volatile bool bisConnected;              // 0x68

    virtual BSSocketError Send(const unsigned char* apBufferC, unsigned long long auiBufferSize);
};

// The disconnect error codes.  src: reasoned
extern "C" int BSSocketError_NOTCONN;
extern "C" int BSSocketError_CONNRESET;
extern "C" int BSSocketError_TIMEDOUT;

// src: PC_PDB_2019 0x141b0d0b0
BSSocketError BSCompanionSocket::Send(const unsigned char* apBufferC, unsigned long long auiBufferSize)
{
    BSSocketError err = BSSocket::Send(apBufferC, auiBufferSize);
    if (BSSocketError_NOTCONN == err.PlatformCode
        || BSSocketError_CONNRESET == err.PlatformCode
        || BSSocketError_TIMEDOUT == err.PlatformCode)
    {
        bisConnected = false;
        OnCompanionDisconnectedEvent ev;
        memset(&ev, 0, sizeof(ev));
        BSTEventSource_OnCompanionDisconnected_Event_Notify(&onDisconnectedEventSource, &ev);
    }
    return err;
}
}   // namespace ns_BSCompanionSocket_Send

// @f4 0x141b0d110  bscompanion/BSCompanionSocket.cpp:78
namespace ns_BSCompanionSocket_Receive {
// src: modding community (BSResource::ErrorCode-style result: a 32-bit code, returned through the caller's buffer)
struct BSSocketError {
    uint32_t PlatformCode;

    BSSocketError(const BSSocketError& other) : PlatformCode(other.PlatformCode) {}
};

extern uint32_t BSSocketError_NONE;  // the codes that mean the companion lost its connection
extern uint32_t BSSocketError_NOTCONN;
extern uint32_t BSSocketError_CONNRESET;

// src: reasoned layout: the connection-state event (one bool)
struct CompanionConnectionEvent {
    bool connected;

};

void BSTEventSource_OnCompanionDisconnected_Event_Notify(void* connection, const CompanionConnectionEvent& event);  // sends the connection-state event

// src: RTTI (.?AVBSCompanionSocket@@); fields from this function
class BSCompanionSocket {
public:
    BSSocketError BSCompanionSocket_Receive(void* buffer, void* size, uint64_t* transferred);
    BSSocketError BSSocket_Receive(void* buffer, void* size, uint64_t* transferred);  // the base socket's slot 1

    void* vtable;
    void* Socket;
    uint8_t onDisconnectedEventSource[0x58];  // 10
    bool bisConnected;            // 68
};

// src: RTTI (slot 1 of BSCompanionSocket's vtable). Runs the base socket's
// transfer and, when nothing moved and the result is one of the disconnect codes, marks the companion disconnected.
BSSocketError BSCompanionSocket::BSCompanionSocket_Receive(void* apBuffer, void* auiBufferSize, uint64_t* aruiBytesReceived)
{
    BSSocketError result = BSSocket_Receive(apBuffer, auiBufferSize, aruiBytesReceived);
    if (*aruiBytesReceived == 0 && (BSSocketError_NONE == result.PlatformCode || BSSocketError_NOTCONN == result.PlatformCode || BSSocketError_CONNRESET == result.PlatformCode)) {
        bisConnected = false;
        CompanionConnectionEvent event = CompanionConnectionEvent();
        BSTEventSource_OnCompanionDisconnected_Event_Notify(onDisconnectedEventSource, event);
    }
    return result;
}
}   // namespace ns_BSCompanionSocket_Receive

// @f4 0x141b0d190  bscompanion/BSCompanionSocket.cpp:55
namespace ns_BSCompanionSocket_DoDisconnect {
struct OnCompanionDisconnected
{
    struct Event
    {
        uint8_t dummy;
    };
};

struct BSTEventSourceOnCompanionDisconnected
{
    void* listener0;
    void* pSinksA_pBuffer;
    void* listener10;
    void* listener18;
    void* pPendingRegistersA_pBuffer;
    void* listener28;
    void* listener30;
    void* pPendingUnregistersA_pBuffer;
    void* listener40;
    void* listener48;
    void* listener50;
};

void BSTEventSource_OnCompanionDisconnected_Event_Notify(BSTEventSourceOnCompanionDisconnected*, const OnCompanionDisconnected::Event&);

struct BSSocket
{
    void* vtable;
    void* socketData;
};

struct BSCompanionSocket : BSSocket
{
    BSTEventSourceOnCompanionDisconnected onDisconnectedEventSource;
    volatile bool bisConnected;

    void DoDisconnect();
};

void BSCompanionSocket::DoDisconnect()
{
    bisConnected = false;
    BSTEventSource_OnCompanionDisconnected_Event_Notify(&onDisconnectedEventSource, OnCompanionDisconnected::Event());
}
}   // namespace ns_BSCompanionSocket_DoDisconnect

// @f4 0x141b0d1c0  bscompanion/BSCompanionSocket.cpp:49
namespace ns_BSCompanionSocket_NotifyOnDisconnect {
// An empty tag object.
struct Tag {
};
struct Member {
    uint64_t value;
};
struct BSCompanionSocket {
    uint8_t pad00[0x10];
    Member onDisconnectedEventSource;   // 10
    void NotifyOnDisconnect();
};
void BSTEventSource_OnCompanionDisconnected_Event_Notify(Member* member, const Tag& tag);

void BSCompanionSocket::NotifyOnDisconnect()
{
    BSTEventSource_OnCompanionDisconnected_Event_Notify(&onDisconnectedEventSource, Tag());
}
}   // namespace ns_BSCompanionSocket_NotifyOnDisconnect

// @f4 0x141b0d210  bscore/bstarrayalg.h:197
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_OnCompanionDisconnected_Event_ArrayEqualFunctor(BSTPointerArray* array, void* const* key, uint32_t startIndex,
    const ArrayEqualFunctor<BSTEventSink<OnCompanionDisconnected::Event>*,BSTEventSink<OnCompanionDisconnected::Event>*>& arFunctor) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}

// @f4 0x141b0d260  bscore/bstarrayalg.h:220
struct PointerArray {
    void** pBuffer;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_OnCompanionDisconnected_Event(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->pBuffer[i] == item) {
            index = i;
        }
    }
    return index;
}

// @f4 0x141b0d2b0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_OnCompanionDisconnected_Event_ArrayEqualFunctor {
struct BSTEventSinkOnCompanionDisconnected_Event;  // BSTEventSink<OnCompanionDisconnected::Event>

// BSTArray<BSTEventSink<OnCompanionDisconnected::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkOnCompanionDisconnected_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<OnCompanionDisconnected::Event>*, BSTEventSink<OnCompanionDisconnected::Event>*>: tells whether two items are the same.
struct BSTEventSinkOnCompanionDisconnected_EventEqualFunctor {
    bool operator()(const BSTEventSinkOnCompanionDisconnected_Event* a, const BSTEventSinkOnCompanionDisconnected_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkOnCompanionDisconnected_EventPtrArray& arArray, BSTEventSinkOnCompanionDisconnected_Event*& arValue, BSTEventSinkOnCompanionDisconnected_EventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkOnCompanionDisconnected_Event**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_OnCompanionDisconnected_Event_ArrayEqualFunctor

// @f4 0x141b0d310  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_OnCompanionDisconnected_Event {
struct BSTEventSinkOnCompanionDisconnected_Event;  // BSTEventSink<OnCompanionDisconnected::Event>

// BSTArray<BSTEventSink<OnCompanionDisconnected::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkOnCompanionDisconnected_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkOnCompanionDisconnected_EventPtrArray& arArray, BSTEventSinkOnCompanionDisconnected_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkOnCompanionDisconnected_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_OnCompanionDisconnected_Event

// @f4 0x141b0d370  bscore/BSTArray.inl:43
namespace OnCompanionDisconnected { struct Event; }
template BSTArray<BSTEventSink<OnCompanionDisconnected::Event>*, BSTArrayHeapAllocator>::BSTArray();

// @f4 0x141b0d3b0  bscore/bstevent.h:126
// The array halves' constructors.  src: BSTArray.h note
namespace OnCompanionDisconnected { struct Event; }
template BSTEventSource<OnCompanionDisconnected::Event>::BSTEventSource();

// @f4 0x141b0d420  bscore/BSTArray.inl:155
namespace OnCompanionDisconnected { struct Event; }
template BSTArray<BSTEventSink<OnCompanionDisconnected::Event>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x141b0d480
namespace OnCompanionDisconnected { struct Event; }
template BSTEventSource<OnCompanionDisconnected::Event>::~BSTEventSource();

// @f4 0x141b0d570
namespace ns_BSCompanionSocket_scalar_deleting_dtor {
struct BSCompanionSocket;

struct BSCompanionSocket
{
    void* m0;
    uint8_t pad8[0x8];
    uint32_t onDisconnectedEventSource_mLock_OwningThread;
    uint8_t pad14[0x54];
    volatile unsigned char bisConnected;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char BSCompanionSocket_vftable[];
void BSTEventSource_OnCompanionDisconnected_Event_dtor(void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSSocket_Disconnect(void*);

void* BSCompanionSocket_scalar_deleting_dtor(BSCompanionSocket* apArg1, uint32_t apArg2)
{
    apArg1->m0 = BSCompanionSocket_vftable;
    if (apArg1->bisConnected != 0)
    {
        BSSocket_Disconnect(apArg1);
    }
    BSTEventSource_OnCompanionDisconnected_Event_dtor((uint8_t*)apArg1 + 0x10);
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
}   // namespace ns_BSCompanionSocket_scalar_deleting_dtor

// @f4 0x141b0d5f0  bscore/BSTArray.inl:584
template<class T0> class BSTEventSink;
namespace OnCompanionDisconnected { struct Event; }
template unsigned int BSTArray<BSTEventSink<OnCompanionDisconnected::Event>*, BSTArrayHeapAllocator>::Add(BSTEventSink<OnCompanionDisconnected::Event>* const&);

// @f4 0x141b0d650  bscore/BSTArray.inl:731
template<class T0> class BSTEventSink;
namespace OnCompanionDisconnected { struct Event; }
template unsigned int BSTArray<BSTEventSink<OnCompanionDisconnected::Event>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x141b0d690  bscore/BSTArray.inl:1188
template<class T0> class BSTEventSink;
namespace OnCompanionDisconnected { struct Event; }
template void BSTArray<BSTEventSink<OnCompanionDisconnected::Event>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x141b0d6d0  bssystem/BSSocket.h:49
class BSCompanionSocket;

void BSSocket_DoClose(BSCompanionSocket*)
{
}

// @f4 0x141b0d6e0  bssystem/BSSocket.h:48
class BSSocket;

void BSSocket_DoDisconnect(BSSocket*)
{
}

// @f4 0x141b0d6f0  bscore/BSTArray.inl:1478
template<class T0> class BSTEventSink;
namespace OnCompanionDisconnected { struct Event; }
template void BSTArray<BSTEventSink<OnCompanionDisconnected::Event>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x141b0d720  bscore/bstevent.h:207
namespace OnCompanionDisconnected { struct Event; }
template void BSTEventSource<OnCompanionDisconnected::Event>::Notify(const OnCompanionDisconnected::Event&);

// @f4 0x141b0da20  bscore/bstevent.h:131
namespace OnCompanionDisconnected { struct Event; }
template void BSTEventSource<OnCompanionDisconnected::Event>::RegisterSink(BSTEventSink<OnCompanionDisconnected::Event>*);

// @f4 0x141b0dbd0  bscore/BSTArray.inl:1146
template<class T0> class BSTEventSink;
namespace OnCompanionDisconnected { struct Event; }
template void BSTArray<BSTEventSink<OnCompanionDisconnected::Event>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x141b0dc30  bscore/bstevent.h:166
namespace OnCompanionDisconnected { struct Event; }
template void BSTEventSource<OnCompanionDisconnected::Event>::UnregisterSink(BSTEventSink<OnCompanionDisconnected::Event>*);
