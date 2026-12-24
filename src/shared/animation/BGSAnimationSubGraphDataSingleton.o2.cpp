// Functions of shared/animation/BGSAnimationSubGraphDataSingleton in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSFixedString.h"

// @f4 0x1400333c0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_ArrayPartitionRecursive_BGSAnimationSubGraphDataSingleton {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class BGSKeyword;

template <class T, int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<8> >
{
};

struct SubgraphIdentifier
{
    uint64_t uiIdentifier;
};

struct SubGraphData
{
    SubgraphIdentifier Identifier;
    BSTSmallArray<const BGSKeyword*, 1> ActorKeywordA;
    BSTSmallArray<const BGSKeyword*, 1> TargetKeywordA;
    BSTSmallArray<BSFixedString, 1> AnimationPathA;
    int eRole;
    BSFixedString GraphName;
    uint32_t uiRank;
    uint32_t uiOrder;
    uint16_t OwnedRaceIndex;
    bool bFirst;
};

namespace BSTArrayInternal
{
    void SwapElements(void* apFirst, void* apSecond, void* apBuffer, unsigned int auiSize);
}

// The sort order BGSAnimationSubGraphDataSingleton.cpp hands to the array sort (the map names this lambda's type
// lambda_7168b5c1b6bf54d35bfd6a7f6a447466): more actor keywords first, then more target keywords, then rank, then order.
struct lambda_7168b5c1b6bf54d35bfd6a7f6a447466
{
    int operator()(const SubGraphData& arA, const SubGraphData& arB) const
    {
        if (arA.ActorKeywordA.size > arB.ActorKeywordA.size)
            return -1;
        if (arA.ActorKeywordA.size < arB.ActorKeywordA.size)
            return 1;
        if (arA.TargetKeywordA.size > arB.TargetKeywordA.size)
            return -1;
        if (arA.TargetKeywordA.size < arB.TargetKeywordA.size)
            return 1;
        if (arA.uiRank > arB.uiRank)
            return 1;
        if (arA.uiRank < arB.uiRank)
            return -1;
        return arA.uiOrder > arB.uiOrder ? 1 : (arA.uiOrder < arB.uiOrder ? -1 : 0);
    }
};

// One partition step of the array quicksort: the item at aiLowIndex is the pivot; gives the pivot's final index.
template <class T, class F, class A>
unsigned int ArrayPartitionRecursive(BSTArray<T, A>& arArray, const F& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
    char aSwapBuffer[sizeof(T)];
    unsigned int uiLow = aiLowIndex;
    unsigned int uiHigh = aiHighIndex;
    const T& rPivot = static_cast<T*>(arArray.QBuffer())[aiLowIndex];
    while (uiLow < uiHigh)
    {
        while (uiLow < uiHigh && arFunctor(static_cast<T*>(arArray.QBuffer())[uiHigh], rPivot) > 0)
            --uiHigh;
        while (uiLow < uiHigh && arFunctor(static_cast<T*>(arArray.QBuffer())[uiLow], rPivot) <= 0)
            ++uiLow;
        if (uiLow < uiHigh)
            BSTArrayInternal::SwapElements(&static_cast<T*>(arArray.QBuffer())[uiLow], &static_cast<T*>(arArray.QBuffer())[uiHigh],
                                           aSwapBuffer, sizeof(T));
    }
    BSTArrayInternal::SwapElements(&static_cast<T*>(arArray.QBuffer())[aiLowIndex], &static_cast<T*>(arArray.QBuffer())[uiHigh],
                                   aSwapBuffer, sizeof(T));
    return uiHigh;
}

// src: PC_PDB_2019 0x1400333c0
template unsigned int ArrayPartitionRecursive<SubGraphData, lambda_7168b5c1b6bf54d35bfd6a7f6a447466, BSTArrayHeapAllocator>(
    BSTArray<SubGraphData, BSTArrayHeapAllocator>& arArray, const lambda_7168b5c1b6bf54d35bfd6a7f6a447466& arFunctor,
    unsigned int aiLowIndex, unsigned int aiHighIndex);
}   // namespace ns_ArrayPartitionRecursive_BGSAnimationSubGraphDataSingleton
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x1400342a0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_RaceSubGraphData_ForEachSubGraphData_lambda_2b465da3 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class BGSKeyword;

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    const void* QBuffer() const
    {
        return ExtendedBuffer.Core.uiUsingInternalBuffer ? ExtendedBuffer.Core.Buffer.InternalA
                                                         : ExtendedBuffer.Core.Buffer.pExternal;
    }

    union
    {
        struct
        {
            unsigned int uiAllocSize : 31;
            unsigned int uiUsingInternalBuffer : 1;
            union
            {
                unsigned char InternalA[8];
                void* pExternal;
            } Buffer;
        } Core;
        uint8_t RawBuffer[BufferBytes + 0x8];
    } ExtendedBuffer;
};

template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    unsigned int QSize() const { return size; }
    const T& operator[](unsigned int aiIndex) const { return static_cast<const T*>(this->QBuffer())[aiIndex]; }
};

template <class T, unsigned int ItemCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ItemCount> >
{
};

template <class T, class TAllocator, class TValue>
unsigned int Find(const BSTArray<T, TAllocator>& arArray, const TValue& arValue, unsigned int aiStartIndex)
{
    unsigned int uiFoundIndex = 0xFFFFFFFFu;
    const unsigned int uiCount = arArray.QSize();
    for (unsigned int uiIndex = aiStartIndex; uiIndex < uiCount; ++uiIndex)
    {
        if (uiFoundIndex != 0xFFFFFFFFu)
            break;
        if (arArray[uiIndex] == arValue)
            uiFoundIndex = uiIndex;
    }
    return uiFoundIndex;
}

struct SubGraphData
{
    uint64_t ulIdentifier;
    BSTSmallArray<BGSKeyword const*, 1> ActorKeywordA;
    BSTSmallArray<BGSKeyword const*, 1> TargetKeywordA;
    BSTSmallArray<BSFixedString, 1> AnimationPathA;
    int eRole;
    BSFixedString GraphName;
    unsigned int uiRank;
    unsigned int uiOrder;
    unsigned short OwnedRaceIndex;
    bool bFirst;
};

class SubGraphDataArray : public BSTArray<SubGraphData, BSTArrayHeapAllocator>
{
public:
    BSTArray<unsigned int, BSTArrayHeapAllocator> ActorKeywordCountStartIndexA;
};

class IRaceSubGraphDataFunctor
{
public:
    BSContainer::ForEachResult operator()(const SubGraphData& arSubGraphData)
    {
        return ForEachOperator(arSubGraphData);
    }

    virtual BSContainer::ForEachResult ForEachOperator(const SubGraphData& arSubGraphData) = 0;
};

class lambda_2b465da35de771582277d6dc3c22fb0e
{
public:
    IRaceSubGraphDataFunctor& arFunctor;

    BSContainer::ForEachResult operator()(const SubGraphData& arData) const { return arFunctor(arData); }
};

class RaceSubGraphData
{
public:
    template <class TFunctor>
    void ForEachSubGraphData(unsigned int aAddedRaceFilterID, const TFunctor& arFunctor) const;

    SubGraphDataArray SubGraphDataArrayA[10];
    BSTSmallArray<unsigned int, 2> OwnedRaceA;
    unsigned char ucUseCount;
};

// src: PC_PDB_2019 0x1400342a0
template <>
void RaceSubGraphData::ForEachSubGraphData<lambda_2b465da35de771582277d6dc3c22fb0e>(
    unsigned int aAddedRaceFilterID, const lambda_2b465da35de771582277d6dc3c22fb0e& arFunctor) const
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    const unsigned int uiRaceIndex = Find(OwnedRaceA, aAddedRaceFilterID, 0);
    for (unsigned int uiIndex = 0; uiRaceIndex < OwnedRaceA.QSize() && uiIndex < 10 && eResult == BSContainer::Continue;
         ++uiIndex)
    {
        const SubGraphDataArray& arSubGraphDataArray = SubGraphDataArrayA[uiIndex];
        for (unsigned int uiSubGraphIndex = 0;
             uiSubGraphIndex < arSubGraphDataArray.QSize() && eResult == BSContainer::Continue; ++uiSubGraphIndex)
        {
            if (arSubGraphDataArray[uiSubGraphIndex].OwnedRaceIndex == uiRaceIndex)
                eResult = arFunctor(arSubGraphDataArray[uiSubGraphIndex]);
        }
    }
}
}   // namespace ns_RaceSubGraphData_ForEachSubGraphData_lambda_2b465da3
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
