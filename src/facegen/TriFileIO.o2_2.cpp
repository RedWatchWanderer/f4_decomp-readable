// Functions of facegen/TriFileIO in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x142935a50
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTArray_char_BSScrapArrayAllocator_ctor_u_int_u_int {
// The shared header's own switch: it declares the array base's constructor and destructor and the functor's const
// members, which the game's code uses.
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x142935a50 (function name, parameter names)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts)

class ScrapHeap;

// src: PDB 1.10.155 (members, the constructor, the destructor and QBuffer, with the bodies of the game's own copies
// 0x140013d30, 0x140013f20 and 0x140011fd0); a private stand-in until include/ has it
class BSScrapArrayAllocator
{
public:
    BSScrapArrayAllocator() : pScrapHeap(0), pBuffer(0), uiAllocSize(0) {}
    ~BSScrapArrayAllocator() {}

    void* QBuffer() { return pBuffer; }

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned int uiAllocSize;
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: the constructor, InitialReserve, InitialSetup
// and ConstructDefaultItems and their parameters); the private members with their bodies as the template defines them
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    BSTArray(unsigned int aiReserveSize, unsigned int aiInitialSize);

private:
    void ConstructDefaultItems(unsigned int aiStartIndex, unsigned int aiCount)
    {
        T* item = static_cast<T*>(this->QBuffer()) + aiStartIndex;
        for (unsigned int i = 0; i < aiCount; ++i)
        {
            new (item) T;
            ++item;
        }
    }

    bool InitialReserve(unsigned int aiReserveSize)
    {
        return BSTArrayBase::InitialReserve(BSTArrayAllocatorFunctor<BlockAllocator>(this), aiReserveSize, sizeof(T));
    }

    bool InitialSetup(unsigned int aiReserveSize, unsigned int aiInitialSize)
    {
        size = 0;
        unsigned int reserveSize = aiReserveSize > aiInitialSize ? aiReserveSize : aiInitialSize;
        bool result = InitialReserve(reserveSize);
        if (result && aiInitialSize)
        {
            ConstructDefaultItems(0, aiInitialSize);
            size = aiInitialSize;
        }
        return result;
    }
};

// The instance is written as its explicit specialization, because the checker binds no explicit instantiation of a
// class template's member; the body is the template's for this element and allocator. An empty array with a block
// for the larger of the two sizes, holding the initial size's items.
template <>
BSTArray<char, BSScrapArrayAllocator>::BSTArray(unsigned int aiReserveSize, unsigned int aiInitialSize)
{
    InitialSetup(aiReserveSize, aiInitialSize);
}
}   // namespace ns_BSTArray_char_BSScrapArrayAllocator_ctor_u_int_u_int
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x142935b10
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTArray_ShortVert_BSScrapArrayAllocator_ctor {
// The shared header's own switch: it declares the array base's constructor and destructor and the functor's const
// members, which the game's code uses.
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x142935b10 (function name, parameter names)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts)

class ScrapHeap;

// src: PDB 1.10.155 (the size, 6, and the alignment of its three shorts; its members are not used here); a private
// stand-in until include/ has it
struct ShortVert
{
    short unknown000[0x3];
};

// src: PDB 1.10.155 (members, the constructor, the destructor and QBuffer, with the bodies of the game's own copies
// 0x140013d30, 0x140013f20 and 0x140011fd0); a private stand-in until include/ has it
class BSScrapArrayAllocator
{
public:
    BSScrapArrayAllocator() : pScrapHeap(0), pBuffer(0), uiAllocSize(0) {}
    ~BSScrapArrayAllocator() {}

    void* QBuffer() { return pBuffer; }

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned int uiAllocSize;
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: the constructor, InitialReserve, InitialSetup
// and ConstructDefaultItems and their parameters); the private members with their bodies as the template defines them
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    BSTArray(unsigned int aiReserveSize, unsigned int aiInitialSize);

private:
    void ConstructDefaultItems(unsigned int aiStartIndex, unsigned int aiCount)
    {
        T* item = static_cast<T*>(this->QBuffer()) + aiStartIndex;
        for (unsigned int i = 0; i < aiCount; ++i)
        {
            new (item) T;
            ++item;
        }
    }

    bool InitialReserve(unsigned int aiReserveSize)
    {
        return BSTArrayBase::InitialReserve(BSTArrayAllocatorFunctor<BlockAllocator>(this), aiReserveSize, sizeof(T));
    }

    bool InitialSetup(unsigned int aiReserveSize, unsigned int aiInitialSize)
    {
        size = 0;
        unsigned int reserveSize = aiReserveSize > aiInitialSize ? aiReserveSize : aiInitialSize;
        bool result = InitialReserve(reserveSize);
        if (result && aiInitialSize)
        {
            ConstructDefaultItems(0, aiInitialSize);
            size = aiInitialSize;
        }
        return result;
    }
};

// The instance is written as its explicit specialization, because the checker binds no explicit instantiation of a
// class template's member; the body is the template's for this element and allocator. An empty array with a block
// for the larger of the two sizes, holding the initial size's items.
template <>
BSTArray<ShortVert, BSScrapArrayAllocator>::BSTArray(unsigned int aiReserveSize, unsigned int aiInitialSize)
{
    InitialSetup(aiReserveSize, aiInitialSize);
}
}   // namespace ns_BSTArray_ShortVert_BSScrapArrayAllocator_ctor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x142936000
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTArray_FffTriStatMorphS_BSTArrayHeapAllocator_ConstructDefaultItems {
#define BSTARRAY_SPECIAL_MEMBERS

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    const char* pString;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
private:
    void ConstructDefaultItems(uint32_t auiIndex, uint32_t auiCount)
    {
        T* pItem = static_cast<T*>(this->data) + auiIndex;
        for (uint32_t i = 0; i < auiCount; ++i, ++pItem)
            new (pItem) T();
    }
};

struct FffMorphS
{
    FffMorphS() : cType(2) {}
    BSFixedString kName;
    unsigned char cType;
};

struct FffTriStatMorphS : public FffMorphS
{
    FffTriStatMorphS() { cType = 1; }
    void* pUnk10;
    BSTArray<unsigned int, BSTArrayHeapAllocator> kVertices;
};

// src: PC_PDB_2019 0x142936000
template class BSTArray<FffTriStatMorphS, BSTArrayHeapAllocator>;
}   // namespace ns_BSTArray_FffTriStatMorphS_BSTArrayHeapAllocator_ConstructDefaultItems
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
