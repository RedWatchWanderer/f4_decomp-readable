// Functions of game/misc/DeferredDeleter in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140d2ae40
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_DDQueueCollection_dtor {
#define BSTARRAY_SPECIAL_MEMBERS

struct PositionPlayerEvent;

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

namespace DeferredDeleter
{
    class QueueStatusEvent;
}

template <class Event>
class BSTEventSource
{
public:
    ~BSTEventSource();

    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
    unsigned long long unk40;
    unsigned long long unk48;
    unsigned long long unk50;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear()
    {
        if (data)
        {
            Allocator::Deallocate();
            size = 0;
        }
    }

    ~BSTArray()
    {
        if (data)
        {
            Allocator::Deallocate();
            size = 0;
        }
    }
};

class IDDQueueCollection;
extern IDDQueueCollection* BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS;

template <class T>
class BSTSingletonExplicit
{
public:
    ~BSTSingletonExplicit()
    {
        BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS = 0;
    }
};

class IDDQueueCollection : public BSTSingletonExplicit<IDDQueueCollection>
{
public:
    virtual ~IDDQueueCollection()
    {
        aQueues.Clear();
    }

    BSTArray<void*> aQueues;
};

extern void* BSTSingletonSDMBase_pinstanceS_272;

template <class T>
class BSTSingletonSDM
{
public:
    ~BSTSingletonSDM()
    {
        BSTSingletonSDMBase_pinstanceS_272 = 0;
    }

    static void KillSDM(T* apInstance)
    {
        apInstance->T::~T();
    }

    unsigned char unk00;
};

namespace
{
    // src: PC_PDB_2019 0x140d2ae40
    class DDQueueCollection
        : public BSTSingletonSDM<DDQueueCollection>
        , public BSTEventSink<PositionPlayerEvent>
        , public BSTEventSource<DeferredDeleter::QueueStatusEvent>
        , public IDDQueueCollection
    {
    public:
        bool bEnabled;
    };
}

template void BSTSingletonSDM<DDQueueCollection>::KillSDM(DDQueueCollection* apInstance);
}   // namespace ns_DDQueueCollection_dtor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
