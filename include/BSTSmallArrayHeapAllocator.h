// BSTSmallArrayHeapAllocator.h: the allocator of BSTSmallArray: InternalBufferSize bytes in the array itself, and memory of the heap for more.
// The sizes that have a header of their own (BSTSmallArrayHeapAllocator_24.h ...) are plain bytes there: #define BSTSMALLARRAY_SPECIAL_MEMBERS
// before the first #include gives this class for them too.
// src: PC_PDB_2019 (the type records: members and methods)
#pragma once
#include "f4_common.h"

class BSTSmallArrayHeapAllocatorCore
{
public:
    void Initialize()
    {
        uiAllocSize = 0;
        uiUsingInternalBuffer = 1;
    }
    unsigned int QAllocSize() const { return uiAllocSize; }
    bool Allocate(unsigned int auiMinNewSize, unsigned int auiElemSize, unsigned int auiActualInternalBufferSize);
    bool Reallocate(unsigned int auiMinNewSizeInItems, unsigned int auiFrontCopyCount, unsigned int auiShiftCount, unsigned int auiBackCopyCount, unsigned int auiElemSize, unsigned int auiActualInternalBufferSize);
    void Deallocate();
    const void* QBuffer() const { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }
    void* QBuffer() { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }
    void Adopt(BSTSmallArrayHeapAllocatorCore& arOther, unsigned int auiOtherItemCount, unsigned int auiElemSize, unsigned int auiActualInternalBufferSize);

private:
    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

template<int InternalBufferSize> class BSTSmallArrayHeapAllocator
{
public:
    BSTSmallArrayHeapAllocator() { ExtendedBuffer.Core.Initialize(); }
    unsigned int QAllocSize() const { return ExtendedBuffer.Core.QAllocSize(); }
    bool Allocate(unsigned int auiMinNewSize, unsigned int auiElemSize) { return ExtendedBuffer.Core.Allocate(auiMinNewSize, auiElemSize, InternalBufferSize); }
    bool Reallocate(unsigned int auiMinNewSizeInItems, unsigned int auiFrontCopyCount, unsigned int auiShiftCount, unsigned int auiBackCopyCount, unsigned int auiElemSize)
    {
        return ExtendedBuffer.Core.Reallocate(auiMinNewSizeInItems, auiFrontCopyCount, auiShiftCount, auiBackCopyCount, auiElemSize, InternalBufferSize);
    }
    void Deallocate() { ExtendedBuffer.Core.Deallocate(); }
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }
    const void* QBuffer() const { return ExtendedBuffer.Core.QBuffer(); }

private:
    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        unsigned char BufferSpaceExtension[InternalBufferSize + 8];
    } ExtendedBuffer;
};
