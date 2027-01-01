#include "havok_base.h"
#include "shared/hkBlockStreamBase.h"


namespace BSTLocklessQueue
{
    template <class T, unsigned int Capacity, unsigned int SpinCount>
    class PtrMultiProdCons
    {
    public:
        unsigned int GetSize() const
        {
            const int write = uiQueueEnd & (Capacity - 1);
            const int read = uiQueueStart & (Capacity - 1);
            if (write >= read) {
                return write - read;
            }
            return write - read + Capacity;
        }

    private:
        T* QueueA[Capacity];
        __declspec(align(128)) volatile unsigned int uiQueueStart;
        __declspec(align(128)) volatile unsigned int uiQueueFetched;
        __declspec(align(128)) volatile unsigned int uiQueueEnd;
        __declspec(align(128)) volatile unsigned int uiQueueAlloced;
    };
}

template <int NumBlocks>
class bhkBlockStreamAllocator : public hkReferencedObject
{
public:
    virtual int getCapacity() const;

private:
    typedef hkBlockStreamBase::Block Block;
    BSTLocklessQueue::PtrMultiProdCons<Block, 2 * NumBlocks, 0>* pBlockQueue;
    Block* pRootBlocks;
    Block* pFreeRootBlocks;
    volatile unsigned int FreeRootBlocksProtect;
    volatile unsigned int iAllocatedBytes;
};

// src: PC_PDB_2019 0x141d7d800
template <>
int bhkBlockStreamAllocator<2048>::getCapacity() const
{
    return static_cast<int>(iAllocatedBytes + pBlockQueue->GetSize() * static_cast<hk_size_t>(4096));
}

