// Functions of bnet/Network in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <assert.h>
#include <intrin.h>
#include <type_traits>
#include <winsock2.h>
#include <memory>
#include <vector>
#include <string.h>
#include <algorithm>
#include <cstring>
#include <stdint.h>
#include <atomic>
#include "BSSpinLock.h"
#include <bitset>
#include <utility>
#include <stdexcept>
#include "BSTArray.h"

// @f4 0x1425b0330
namespace ns_bnet_Network_GetOnCompleteFonctor {
// src: REASONED writes the address of the selected field and returns the output pointer.
const uint8_t** WriteFieldAddressAt3B0ToOutput0(const uint8_t* fields, const uint8_t** output) {
    output[0] = fields + 944;
    return output;
}
}   // namespace ns_bnet_Network_GetOnCompleteFonctor

// @f4 0x1425f22b0
namespace ns_bnet_Network_dtor {
// bnet_Network_dtor: destructor of bnet::Network.
// src: RTTI ??_R0?AVNetwork@bnet@@@8 0x1438b66b0 (vtables bound in the symbol map)

extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void*);

void bnet_Network_ThreadContainer_Join(void* pObj);
void bnet_impl_Mutex_dtor(void* pCriticalSection);
void bnet_ConnectionInfo_Server_dtor(void* pItem);
void bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor(void* pItem);
void bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor_2(void* pItem);
void bnet_impl_Array_dtor(void* pObj);
void eh_vector_destructor_iterator(void* pArray, size_t uiSize, int iCount, void (*pDtor)(void*));

struct Holder
{
    uint8_t data[0xa0];
    ~Holder();
};

struct HolderOwner : Holder
{
    ~HolderOwner() { bnet_Network_ThreadContainer_Join(this); }
};

struct CriticalSectionBox
{
    CRITICAL_SECTION cs;
    ~CriticalSectionBox() { bnet_impl_Mutex_dtor(this); }
};

struct RefCountedObject
{
    virtual void Unk0();
    virtual void DeleteThis();
    uint32_t uiUnk08;
    long lRefCount;

    long DecRefCount()
    {
        long lNew = _InterlockedDecrement(&lRefCount);
        if (lNew == 0)
            DeleteThis();
        return lNew;
    }
};

struct RefPtr
{
    void* pObject;
    RefCountedObject* p;
    ~RefPtr()
    {
        if (p)
            p->DecRefCount();
    }
};

struct CallbackSlot
{
    void* pArg;
    void (*pFunc)(void*);
    ~CallbackSlot()
    {
        if (pFunc)
            pFunc(pArg);
        pArg = 0;
    }
};

struct PtrVector
{
    void* pBegin;
    void* pEnd;
    void* pCap;
    uint64_t uiUnk30;
    ~PtrVector()
    {
        if (pBegin != pEnd)
            pEnd = pBegin;
        uiUnk30 = 0;
        if (pBegin) {
            bnet_impl_detail_ToValue_ctor_helper_address(pBegin);
            pBegin = 0;
            pEnd = 0;
            pCap = 0;
        }
    }
};

struct WsaGuard
{
    uint8_t bInitialized;
    ~WsaGuard()
    {
        if (bInitialized) {
            WSACleanup();
            bInitialized = 0;
        }
    }
};

struct Flag448
{
    uint64_t uiValue;
    uint8_t bFlag;
    ~Flag448()
    {
        if (bFlag)
            bFlag = 0;
    }
};

namespace bnet
{
    namespace _impl
    {
        template <class T> struct OneToManyObserver
        {
            virtual ~OneToManyObserver();
            uint8_t data[0x178];
        };
    }
    class ConfigurationEntry;
    class Job;
    class BaseCallback;
    template <class T> class UniquePtr { };

    struct IHeap { virtual void unk0(); ~IHeap() {} };
    struct FreeLessHeap : IHeap { virtual ~FreeLessHeap(); uint8_t data[0x20]; };

    struct HeapOwner : IHeap
    {
        FreeLessHeap m_heap;
    };

    template <class T> struct IDispenser { virtual void unk0(); ~IDispenser() {} };
    struct IHttpConnectionProvider { virtual void unk0(); ~IHttpConnectionProvider() {} };
    struct IJobCollection { virtual void unk0(); ~IJobCollection() {} };

    template <class T> struct IProducerConsumerQueue
    {
        virtual void unk0();
        uint64_t uiUnk08;
        ~IProducerConsumerQueue() {}
    };

    struct JobSlots
    {
        uint8_t data[0x80];
        ~JobSlots() { eh_vector_destructor_iterator(data, 0x40, 2, bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor); }
    };

    struct CallbackSlots
    {
        uint8_t data[0x80];
        ~CallbackSlots() { eh_vector_destructor_iterator(data, 0x40, 2, bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor_2); }
    };

    struct JobQueue : IProducerConsumerQueue<UniquePtr<Job> >
    {
        JobSlots m_slots;
        uint64_t uiUnk90;
    };

    struct CallbackQueue : IProducerConsumerQueue<UniquePtr<BaseCallback> >
    {
        CallbackSlots m_slots;
    };

    struct ItemArray
    {
        uint8_t data[0xd020];
        ~ItemArray() { eh_vector_destructor_iterator(data, 0xa68, 20, bnet_ConnectionInfo_Server_dtor); }
    };

    struct UnkD558
    {
        uint8_t data[0xd058];
        ~UnkD558() { bnet_impl_Array_dtor(this); }
    };

    // The observer of the configuration.
    struct ConfigurationObserver
    {
        _impl::OneToManyObserver<ConfigurationEntry> m_base;
        ~ConfigurationObserver() {}
    };

    struct Network : IDispenser<Job>, IHttpConnectionProvider, IJobCollection
    {
        ~Network();
        PtrVector m_vec;                          // 0x18
        uint8_t unk38[0x348];                     // 0x38
        CriticalSectionBox m_cs380;               // 0x380
        WsaGuard m_wsa;                           // 0x3a8
        uint8_t pad3a9[7];
        CallbackQueue m_callbackQueue;            // 0x3b0
        Flag448 m_flag448;                        // 0x448
        JobQueue m_jobQueue;                      // 0x450
        CriticalSectionBox m_cs4e8;               // 0x4e8
        ItemArray m_items;                        // 0x510
        uint8_t unkD530[0x28];
        UnkD558 m_unkD558;                        // 0xd558
        CallbackSlot m_callback;                  // 0x1a5b0
        uint8_t unk1a5c0[0x10];
        HolderOwner m_holder;                     // 0x1a5d0
        HeapOwner m_heap;                         // 0x1a670
        ConfigurationObserver m_observer; // 0x1a6a0
        RefPtr m_ref;                             // 0x1a828
        uint8_t unk1a830[0xf0];
        CriticalSectionBox m_cs1a920;             // 0x1a920
    };
    Network::~Network() { bnet_Network_ThreadContainer_Join(&m_holder); }
}
}   // namespace ns_bnet_Network_dtor

// @f4 0x1425fae40
namespace ns_bnet_Network_HasOpenJobs {
struct Node
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct SubObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual Node* unknown010();
    virtual void unknown018();
    virtual bool unknown020();
};

struct BigObject
{
    uint8_t unknown000[0x450];
    SubObject unknown450;
};

bool bnet_Network_HasOpenJobs(BigObject* object)
{
    SubObject* sub = &object->unknown450;
    if (sub->unknown020())
    {
        Node* node = sub->unknown010();
        if (node->unknown000 == node->unknown008)
            return false;
    }
    return true;
}
}   // namespace ns_bnet_Network_HasOpenJobs

// @f4 0x1425fcbc0
namespace ns_bnet_Network_IsTerminationRequested {
// Reasoned: atomically reads the flag (0x1a5cc) and returns whether it is set.
struct bnet_Network_IsTerminationRequested_Object
{
    bool bnet_Network_IsTerminationRequested();

    uint8_t       unk00[0x1a5cc];
    volatile long flag; // 0x1a5cc
};

bool bnet_Network_IsTerminationRequested_Object::bnet_Network_IsTerminationRequested()
{
    return _InterlockedOr(&flag, 0) != 0;
}
}   // namespace ns_bnet_Network_IsTerminationRequested

// @f4 0x142647ee0
namespace ns_bnet_Network_GetHttpRequestTimeout {
struct SettingValueResult
{
    unsigned __int64 value;
    unsigned char flag;
    unsigned char pad[7];
};

struct SettingValueSource
{
    unsigned char pad[0x440];
    unsigned __int64 value;
    unsigned char flag;
};

struct ZeroCell
{
    volatile int value;
    int a;
    int b;
};

// src: bnet_Network_GetHttpRequestTimeout
SettingValueResult* bnet_Network_GetHttpRequestTimeout(SettingValueSource* source, SettingValueResult* result)
{
    ZeroCell cell;
    cell.value = 0;
    result->flag = source->flag;
    if (source->flag != 0)
        result->value = source->value;
    return result;
}
}   // namespace ns_bnet_Network_GetHttpRequestTimeout

// @f4 0x14264bd60
namespace ns_bnet_Network_IsSslCertificateIgnored {
uint32_t bnet_Network_IsSslCertificateIgnored(const void* self)
{
    return *reinterpret_cast<const uint8_t*>(static_cast<const unsigned char*>(self) + 0x1a6d0);
}
}   // namespace ns_bnet_Network_IsSslCertificateIgnored

// @f4 0x1426b6520
namespace ns_bnet_Network_OnLoopTerminated {
struct Manager
{
    uint8_t unknown000[0x1a5c8];
    std::atomic<uint32_t> flag;
    uint8_t unknown1a5cc[0x8c];
    uint64_t limit;
    uint8_t unknown1a660[8];
    std::atomic<uint32_t> counter;
};

void bnet_Network_OnLoopTerminated(Manager* manager)
{
    manager->counter.fetch_add(1);
    if (manager->counter.load() >= manager->limit)
        manager->flag.store(1);
}
}   // namespace ns_bnet_Network_OnLoopTerminated
