#include "f4_common.h"
#include "shared/BSStorage.h"
#include "shared/BSTMessageQueue.h"


namespace BSContainer
{
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

namespace BSScript
{
    class IVMSaveLoadInterface;

    namespace Internal
    {
        struct SuspendedStack
        {
            bool WriteStack(BSStorage& arStorage, const IVMSaveLoadInterface& arInterface) const;

            uint64_t pStack;   // meaning unknown
            uint64_t pFuncCallQuery;   // meaning unknown
        };
    }
}

namespace BSTLocklessQueue
{
    template <class T, unsigned int N, unsigned int M>
    class PtrMultiProdCons
    {
    public:
        T* Next();
        void Add(T* apItem);

        T* apItems[N];
        __declspec(align(128)) volatile unsigned int uiReadIndex;      // guess: advanced by Next
        __declspec(align(128)) volatile unsigned int uiUnknown880;     // meaning unknown
        __declspec(align(128)) volatile unsigned int uiWriteIndex;     // guess: advanced by Add once a slot is filled
        __declspec(align(128)) volatile unsigned int uiUnknown980;     // meaning unknown
    };

    template <class Ptr, class T, unsigned int N, unsigned int M>
    class ObjQueueBase
    {
    public:
        T aEntries[N];
        Ptr kUsed;   // guess: filled by Produce
        Ptr kFree;   // guess: the unused entries
    };

    template <class T, unsigned int N, unsigned int M>
    class ObjMultiProdCons : public ObjQueueBase<PtrMultiProdCons<T, 2 * N, M>, T, N, M>
    {
    };
}


template <class T, unsigned int N>
class BSTCommonStaticMessageQueue : public BSTMessageQueue<T>
{
public:
    template <class F>
    void ForEach(F& akFunctor) const;

    // Storage the lockless queue object is constructed into (real pdb field, a raw buffer in the source).
    __declspec(align(128)) char QueueBuffer[7168];
    BSTLocklessQueue::ObjMultiProdCons<T, N, 0>* pLLQueue;
};

template <class T, unsigned int N>
template <class F>
void BSTCommonStaticMessageQueue<T, N>::ForEach(F& akFunctor) const
{
    BSTLocklessQueue::ObjMultiProdCons<T, N, 0>* pQueue = pLLQueue;
    unsigned int uiWrite = pQueue->kUsed.uiWriteIndex;
    unsigned int uiRead = pQueue->kUsed.uiReadIndex;
    int iRead = (unsigned char)uiRead;
    int iWrite = (unsigned char)uiWrite;
    unsigned int uiCount;
    if (iWrite >= iRead)
        uiCount = iWrite - iRead;
    else
        uiCount = iWrite - iRead + 2 * N;

    if (uiCount == 0)
        return;

    // Hand each item to the functor and put it back, until the functor stops.
    bool bContinue = true;

    do
    {
        T* pmessage = pLLQueue->kUsed.Next();
        if (pmessage)
        {
            bContinue = akFunctor(*pmessage) == BSContainer::kContinue;
            pLLQueue->kUsed.Add(pmessage);
        }
        else
        {
            bContinue = false;
        }
        --uiCount;
    } while (uiCount && bContinue);

    // Cycle the rest through so the queue keeps its order.
    bContinue = true;
    while (uiCount-- && bContinue)
    {
        T* pmessage = pLLQueue->kUsed.Next();
        if (pmessage)
            pLLQueue->kUsed.Add(pmessage);
        else
            bContinue = false;
    }
}

namespace BSScript
{
    namespace Internal
    {
        namespace
        {
            struct WriteSuspendedStackFunctor
            {
                BSContainer::ForEachResult operator()(const SuspendedStack& arStack)
                {
                    bSuccess = bSuccess && arStack.WriteStack(rkStorage, kSaveLoadInterface);
                    return bSuccess ? BSContainer::kContinue : BSContainer::kStop;
                }

                BSStorage& rkStorage;
                const IVMSaveLoadInterface& kSaveLoadInterface;
                bool bSuccess;
            };
        }
    }
}

// src: PC_PDB_2019 0x1427514e0
template void BSTCommonStaticMessageQueue<BSScript::Internal::SuspendedStack, 128>::ForEach<BSScript::Internal::WriteSuspendedStackFunctor>(BSScript::Internal::WriteSuspendedStackFunctor& akFunctor) const;
