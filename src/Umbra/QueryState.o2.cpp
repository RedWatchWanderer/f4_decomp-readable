// Functions of Umbra/QueryState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>

// @f4 0x142905060
namespace ns_Umbra_QueryState_mapTome {
namespace Umbra
{
    // Private stand-ins until include/ has the types; field names below are
    // ours, gaps are named by offset.
    struct Tome
    {
        uint8_t unknown000[0xb4];
        unsigned int unknown0b4;
        unsigned int unknown0b8;
    };

    struct Table
    {
        uint8_t unknown000[0x40];
        uint64_t base;
        uint8_t unknown048[4];
        unsigned int unknown04c;

        // src: reasoned
        void* getEntry(int i) const { return (void*)(base + (unknown04c + i * 32)); }
    };

    class MappedTome
    {
    public:
        int index;
        int unknown004;
        void* entry;
        uint64_t entryValue;
        Tome* tome;
        int start;
        int nextStart;
        int length;
        int unknown02c;

        // src: reasoned (constructors: the default record, and one filled from the tome tables)
        MappedTome() {}
        explicit MappedTome(Tome* t) : index(0), entry(0), entryValue((uint64_t)t), tome(t), start(0), nextStart(0), length(0) {}
        MappedTome(int i, void* e, Tome* t, int ns)
        {
            index = i;
            entry = e;
            entryValue = *(uint64_t*)e;
            this->tome = t;
            nextStart = ns;
            start = ((int*)((char*)t + t->unknown0b4))[i];
            length = ((int*)((char*)t + t->unknown0b8))[i + 1] - ns;
        }
    };

    // src: PDB 1.10.155 (class and method names)
    class QueryState
    {
    public:
        void mapTome(MappedTome& mappedTome, int index);

    private:
        Tome* tome;
        Table* pTable;
        uint8_t unknown010[0xa0];
        MappedTome mappedTome;
    };

    // src: PDB 1.10.155 (class and method names)
    void QueryState::mapTome(MappedTome& mappedTome, int index)
    {
        MappedTome result;
        void* entry = (pTable != 0 && index != -1) ? pTable->getEntry(index) : 0;
        if (entry != 0)
        {
            result = MappedTome(index, entry, tome, ((int*)((char*)tome + tome->unknown0b8))[index]);
            mappedTome = result;
            this->mappedTome = result;
            return;
        }
        result = MappedTome(tome);
        mappedTome = result;
        this->mappedTome = result;
    }
}
}   // namespace ns_Umbra_QueryState_mapTome

// @f4 0x1429055a0
namespace ns_Umbra_QueryState_setQueryData {
// Umbra runtime: sets up the per-tome state of a query. It frees the two mappers of the
// previous tome, resets the stack allocator, and maps two bit arrays of the new tome.
// src: symbol map for QueryState (getTagManager reads the tag manager at A0), ImpTomeCollection (its
// constructor fills 30 and the result at 38), ImpTome, StackAlloc, TagManager, ArrayMapper, DataArray.
// The other class names, the method name and the field names are reasoned guesses.

namespace Umbra
{

class StackAlloc
{
public:
    void* allocate(size_t size, const char* info)
    {
        uint8_t* p = pCurrent;
        uint8_t* next = p + ((size + 15) & ~(size_t)15);
        if (next > pEnd)
            return NULL;
        pCurrent = next;
        return p;
    }
    void deallocate(void* ptr)
    {
        if (ptr)
            pCurrent = (uint8_t*)ptr;
    }
    void reset()
    {
        uiSize = pEnd - pStart;
        pCurrent = pStart;
    }

    StackAlloc* pParent;
    uint8_t* pStart;
    uint8_t* pEnd;
    uint8_t* pCurrent;
    size_t uiSize;
};

class TagManager
{
public:
    uint32_t uiUnknown00;   // meaning unknown
    int iTag;
};

// Saves the current tag and restores it on destruction.
struct ScopedTag
{
    ScopedTag(TagManager* pManager) : pManager(pManager)
    {
        int iTag = pManager->iTag;
        pManager->iTag = iTag + 1;
        iSavedTag = iTag;
    }
    ~ScopedTag()
    {
        if (pManager)
            pManager->iTag = iSavedTag;
    }

    TagManager* pManager;
    int iSavedTag;
};

// An array stored as an offset from a base pointer.
class DataArray
{
public:
    DataArray(const void* pBase, uint32_t uiOffset, int iElemSize, int iCount)
        : pBase(pBase), uiOffset(uiOffset), iElemSize(iElemSize), iCount(iCount) {}

    const void* getPtr() const
    {
        if (!uiOffset)
            return NULL;
        return (const uint8_t*)pBase + uiOffset;
    }

    const void* pBase;
    uint32_t uiOffset;
    int iElemSize;
    int iCount;
};

// Gives access to an array of a tome. With no cache it points straight at the data.
class ArrayMapper
{
public:
    ArrayMapper(StackAlloc* pAlloc, TagManager* pTags, int iElemSize)
        : pAllocator(pAlloc), kTag(pTags)
    {
        iElementSize = iElemSize;
    }

    void setArray(const DataArray& kArray)
    {
        pData = kArray.getPtr();
        iCount = kArray.iCount;
    }

    StackAlloc* pAllocator;     // 00
    const void* pData;          // 08
    const void* pSource;        // 10
    ScopedTag kTag;             // 18
    int iElementSize;           // 28
    int iUnknown2C;             // meaning unknown
    int iUnknown30;             // meaning unknown
    int iCount;                 // 34
};

// Tome data. Only the fields used here are named.
class ImpTome
{
public:
    enum { kVersion = 0x12 };   // name is a guess

    DataArray getFirstArray() const { return DataArray(this, uiFirstArrayOffset, 4, uiPackedCount >> 5); }
    DataArray getMatrix() const { return DataArray(this, uiMatrixOffset, 4, (iCellCount * iBitsPerCell + 31) >> 5); }

    uint16_t usVersion;         // 00
    uint16_t usUnknown02;       // meaning unknown
    uint32_t uiUnknown04;       // meaning unknown
    uint64_t uiUnknown08;       // meaning unknown
    uint64_t uiUnknown10;       // meaning unknown
    uint64_t uiUnknown18;       // meaning unknown
    uint64_t uiUnknown20;       // meaning unknown
    uint32_t uiUnknown28;       // meaning unknown
    uint32_t uiPackedCount;     // 2C: element count of the first array in the high 27 bits (name is a guess)
    uint64_t uiUnknown30;       // meaning unknown
    uint64_t uiUnknown38;       // meaning unknown
    uint64_t uiUnknown40;       // meaning unknown
    uint64_t uiUnknown48;       // meaning unknown
    uint64_t uiUnknown50;       // meaning unknown
    uint64_t uiUnknown58;       // meaning unknown
    uint64_t uiUnknown60;       // meaning unknown
    uint64_t uiUnknown68;       // meaning unknown
    uint64_t uiUnknown70;       // meaning unknown
    uint64_t uiUnknown78;       // meaning unknown
    uint64_t uiUnknown80;       // meaning unknown
    uint64_t uiUnknown88;       // meaning unknown
    int iCellCount;             // 90
    int iBitsPerCell;           // 94
    uint32_t uiMatrixOffset;    // 98: bit matrix, one row per cell (name is a guess)
    uint32_t uiUnknown9C;       // meaning unknown
    uint32_t uiFirstArrayOffset; // A0 (name is a guess)
};

// Tome collection data; the built tome sits at 40.
struct ImpTomeCollection
{
    uint64_t uiUnknown00;       // meaning unknown
    uint64_t uiUnknown08;       // meaning unknown
    uint64_t uiUnknown10;       // meaning unknown
    uint64_t uiUnknown18;       // meaning unknown
    uint64_t uiUnknown20;       // meaning unknown
    uint64_t uiUnknown28;       // meaning unknown
    bool bWideElements;         // 30: 8-byte elements in the first array (name is a guess)
    uint8_t ucUnknown31;        // meaning unknown
    uint16_t usUnknown32;       // meaning unknown
    uint32_t uiUnknown34;       // meaning unknown
    uint64_t uiUnknown38;       // meaning unknown
    const ImpTome* pTome;       // 40
};

// Set to the start of each new tome. Field meanings are unknown; the name is a guess.
struct TomeCursor
{
    TomeCursor(const ImpTome* pTome)
        : iUnknown00(0), pUnknown08(NULL), pTome10(pTome), pTome18(pTome),
          iUnknown20(0), iUnknown24(0), iUnknown28(0)
    {
    }

    int iUnknown00;             // meaning unknown
    const void* pUnknown08;     // meaning unknown
    const ImpTome* pTome10;     // set to the tome; meaning unknown
    const ImpTome* pTome18;     // set to the tome; meaning unknown
    int iUnknown20;             // meaning unknown
    int iUnknown24;             // meaning unknown
    int iUnknown28;             // meaning unknown
};

// Query state over one tome.
struct QueryState
{
    void setTome(const ImpTome* pTome, const ImpTomeCollection* pHolder);

    const ImpTome* pTome;       // 00
    const ImpTomeCollection* pHolder;  // 08
    ArrayMapper* pFirstMapper;  // 10
    uint64_t uiUnknown18;       // meaning unknown
    uint64_t uiUnknown20;       // meaning unknown
    uint64_t uiUnknown28;       // meaning unknown
    ArrayMapper* pMatrixMapper; // 30
    int iBitsPerCell;           // 38
    uint32_t uiUnknown3C;       // meaning unknown
    uint64_t uiUnknown40;       // meaning unknown
    StackAlloc kAllocator;      // 48
    uint64_t uiUnknown70;       // meaning unknown
    uint64_t uiUnknown78;       // meaning unknown
    uint64_t uiUnknown80;       // meaning unknown
    uint64_t uiUnknown88;       // meaning unknown
    uint64_t uiUnknown90;       // meaning unknown
    uint64_t uiUnknown98;       // meaning unknown
    TagManager kTagManager;     // A0
    uint64_t uiUnknownA8;       // meaning unknown
    TomeCursor kCursor;         // B0
};

}

using namespace Umbra;

// src: reasoned name (frees the mappers of the old tome, then maps the arrays of the new one)
void QueryState::setTome(const ImpTome* pNewTome, const ImpTomeCollection* pNewHolder)
{
    if (pMatrixMapper)
    {
        pMatrixMapper->~ArrayMapper();
        kAllocator.deallocate(pMatrixMapper);
    }
    if (pFirstMapper)
    {
        pFirstMapper->~ArrayMapper();
        kAllocator.deallocate(pFirstMapper);
    }
    kAllocator.reset();

    pTome = NULL;
    pHolder = NULL;
    pMatrixMapper = NULL;
    pFirstMapper = NULL;

    if (pNewHolder)
    {
        pHolder = pNewHolder;
        pNewTome = pNewHolder->pTome;
    }
    if (!pNewTome || pNewTome->usVersion != ImpTome::kVersion)
        return;
    pTome = pNewTome;

    pFirstMapper = new (kAllocator.allocate(sizeof(ArrayMapper), NULL))
        ArrayMapper(&kAllocator, &kTagManager, (pHolder ? pHolder->bWideElements : false) ? 8 : 4);
    pFirstMapper->setArray(pTome->getFirstArray());

    pMatrixMapper = new (kAllocator.allocate(sizeof(ArrayMapper), NULL)) ArrayMapper(&kAllocator, &kTagManager, 4);
    pMatrixMapper->setArray(pTome->getMatrix());

    iBitsPerCell = pTome->iBitsPerCell;
    kCursor = TomeCursor(pTome);
}
}   // namespace ns_Umbra_QueryState_setQueryData

// @f4 0x142905790
namespace ns_Umbra_QueryState_setWorkMem {
struct Arena {
    void* owner;   // 00
    char* begin;   // 08
    char* end;     // 10
    char* cursor;  // 18
    size_t left;   // 20
};
struct Object {
    char pad00[0x48];
    char fallback[0x28];    // 48
    Arena arena;  // 70
    void* current;          // 98
};

// Sets up the arena over the buffer (16-aligned start), making it current; the fallback when there is no buffer.
void Umbra_QueryState_setWorkMem(Object* object, char* buffer, size_t size)
{
    Arena* arena = &object->arena;
    char* begin = reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(buffer) + 0xF) & ~static_cast<uintptr_t>(0xF));
    char* end = buffer + size;
    arena->end = end;
    arena->owner = 0;
    arena->begin = begin;
    arena->cursor = begin;
    arena->left = end - begin;
    if (buffer) {
        object->current = arena;
    } else {
        object->current = object->fallback;
    }
}
}   // namespace ns_Umbra_QueryState_setWorkMem
